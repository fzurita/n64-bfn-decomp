#!/usr/bin/env python3
"""Safe, C-lexer-aware, atomic cross-repo symbol & TU renamer for BFN64 decomp.

Features:
- Tokenizes C/H files properly: skips comments (// and /* */), string literals, and char literals.
- Validates every new identifier (valid C ident, not a C keyword, collision checks).
- Handles collapsing duplicate hex aliases (e.g., func_4000193c -> heap_alloc) by removing
  redundant extern declarations in files that already declare the canonical symbol, and
  removing dead aliases from linker/symbol_addrs.ld.
- Supports renaming a TU file + updating config/tu_map.json via --rename-tu old_id new_id.
"""
import argparse
import json
import os
import pathlib
import re
import sys

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

C_KEYWORDS = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "inline", "__inline__", "int", "long", "register", "return", "short",
    "signed", "sizeof", "static", "struct", "switch", "typedef", "union",
    "unsigned", "void", "volatile", "while",
    "u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "f32", "f64",
    "NULL",
}

IDENT_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")

# Single-pass C lexer that preserves exact source text outside identifiers.
TOKEN_RE = re.compile(
    r"""
    (?P<comment>//[^\n]*|/\*[\s\S]*?\*/)
  | (?P<string>"(?:\\.|[^"\\])*")
  | (?P<char>'(?:\\.|[^'\\])*')
  | (?P<ident>[A-Za-z_][A-Za-z0-9_]*)
    """,
    re.VERBOSE,
)


def rewrite_c_text(text, mapping, skip_member_after_dot=False):
    """Replace identifier tokens according to mapping while preserving comments/strings."""
    changed = 0
    out = []
    pos = 0
    n = len(text)
    for m in TOKEN_RE.finditer(text):
        s, e = m.span()
        if s > pos:
            out.append(text[pos:s])
        tok = m.group(0)
        if m.lastgroup == "ident" and tok in mapping:
            # Optional guard: don't replace struct member accesses (.foo or ->foo) when renaming globals/funcs
            is_member = False
            if skip_member_after_dot:
                k = s - 1
                while k >= 0 and text[k] in " \t":
                    k -= 1
                if k >= 0 and (text[k] == "." or (k >= 1 and text[k - 1 : k + 1] == "->")):
                    is_member = True
            if not is_member:
                out.append(mapping[tok])
                changed += 1
            else:
                out.append(tok)
        else:
            out.append(tok)
        pos = e
    if pos < n:
        out.append(text[pos:])
    return "".join(out), changed


def dedup_extern_decls(text, target_names):
    """Remove duplicate file-scope and redundant block-scope extern function decls for target_names."""
    if not target_names:
        return text
    lines = text.splitlines(keepends=True)
    ext_fn_re = re.compile(
        r"^extern\s+(?:const\s+)?[A-Za-z_][A-Za-z0-9_\s\*]*?\b([A-Za-z_][A-Za-z0-9_]*)\s*\(([^;]*)\)\s*;\s*$"
    )
    ext_var_re = re.compile(
        r"^extern\s+(?:const\s+)?[A-Za-z_][A-Za-z0-9_\s\*]*?\b([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[[^\]]*\])?\s*;\s*$"
    )

    fn_decls = {}       # name -> list of (line_idx, has_proto, ret_rank, norm_line)
    block_fn_decls = {} # name -> list of (line_idx, has_proto, ret_rank, norm_line)
    var_decls = {}      # name -> list of (line_idx, norm_line)

    def ret_rank(s):
        # Prefer f32/f64 and pointer return types over void, and void over generic m2c s32
        head = s.split("(", 1)[0]
        if re.search(r"\b(f32|f64)\b", head):
            return 4
        if "*" in head:
            return 3
        if re.search(r"\bvoid\b", head):
            return 2
        return 1

    for i, ln in enumerate(lines):
        st = ln.strip()
        is_indented = ln.startswith(" ") or ln.startswith("\t")
        mf = ext_fn_re.match(st)
        if mf and mf.group(1) in target_names:
            nm = mf.group(1)
            params = mf.group(2).strip()
            has_proto = len(params) > 0
            rec = (i, has_proto, ret_rank(st), " ".join(st.split()))
            if is_indented:
                block_fn_decls.setdefault(nm, []).append(rec)
            else:
                fn_decls.setdefault(nm, []).append(rec)
            continue
        if not is_indented:
            mv = ext_var_re.match(st)
            if mv and mv.group(1) in target_names:
                nm = mv.group(1)
                var_decls.setdefault(nm, []).append((i, " ".join(st.split())))

    drop = set()
    for nm, lst in fn_decls.items():
        if len(lst) > 1:
            # Pick best single file-scope declaration (highest (has_proto, ret_rank), earliest index)
            best = max(lst, key=lambda r: (r[1], r[2], -r[0]))
            for r in lst:
                if r[0] != best[0]:
                    drop.add(r[0])

    # Drop any block-scope extern function decl when a file-scope extern decl already exists!
    for nm, blst in block_fn_decls.items():
        if nm in fn_decls:
            for r in blst:
                drop.add(r[0])

    for nm, lst in var_decls.items():
        if len(lst) <= 1:
            continue
        seen_norm = set()
        for idx, nrm in lst:
            if nrm in seen_norm:
                drop.add(idx)
            else:
                seen_norm.add(nrm)

    if not drop:
        return text
    return "".join(ln for i, ln in enumerate(lines) if i not in drop)


def collect_elf_and_asm_symbols():
    """Return dict name -> vma for all symbols defined in compiled .o files and manifest ASM."""
    sys.path.insert(0, os.path.join(DECOMP_DIR, "tools"))
    import port_from_ijim as pfi

    defs = {}
    tu_map = json.load(open(os.path.join(DECOMP_DIR, "config", "tu_map.json")))["tus"]
    for t in tu_map:
        obj = os.path.join(DECOMP_DIR, "build", "matching", t["id"] + ".o")
        if not os.path.exists(obj):
            continue
        shdrs, _, syms, _ = pfi.parse_elf32_obj(obj)
        tv = int(t["text_vma"], 16)
        rv = int(t["rodata_vma"], 16) if t.get("rodata_vma") else None
        for s in syms:
            if s["bind"] == 1 and 0 < s["shndx"] < len(shdrs) and s["name"]:
                sn = shdrs[s["shndx"]]["name"]
                if sn == t["section"]:
                    defs[s["name"]] = tv + s["value"]
                elif sn in (".rodata", ".rdata") and rv is not None:
                    defs[s["name"]] = rv + s["value"]

    man = json.load(open(os.path.join(DECOMP_DIR, "config", "rom_extract_manifest.json")))
    for m in man["modules"]:
        if m.get("kind") == "asm":
            mv = int(m["vma"], 16)
            for off, sname, stype, ssz in m.get("symbols", []):
                defs[sname] = mv + off
    return defs


def load_symbol_addrs():
    path = os.path.join(DECOMP_DIR, "linker", "symbol_addrs.ld")
    header = []
    syms = {}
    for ln in open(path):
        m = re.match(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+)\s*;", ln)
        if m:
            syms[m.group(1)] = int(m.group(2), 16)
        elif not syms:
            header.append(ln)
    return header, syms


def save_symbol_addrs(header, syms):
    path = os.path.join(DECOMP_DIR, "linker", "symbol_addrs.ld")
    lines = list(header)
    for nm, v in sorted(syms.items(), key=lambda kv: (kv[1], kv[0])):
        lines.append(f"{nm} = 0x{v:08X};\n")
    pathlib.Path(path).write_text("".join(lines))


def rename_tu(old_id, new_id, dry_run=False):
    tu_map_path = os.path.join(DECOMP_DIR, "config", "tu_map.json")
    tu_map = json.load(open(tu_map_path))
    hit = None
    for t in tu_map["tus"]:
        if t["id"] == new_id:
            sys.exit(f"ERROR: target TU id already exists: {new_id}")
        if t["id"] == old_id:
            hit = t
    if hit is None:
        sys.exit(f"ERROR: source TU id not found: {old_id}")
    old_src = os.path.join(DECOMP_DIR, hit["src"])
    new_src_rel = f"src/matching/{new_id}.c"
    new_src = os.path.join(DECOMP_DIR, new_src_rel)
    if os.path.exists(new_src):
        sys.exit(f"ERROR: target file already exists: {new_src}")
    print(f"RENAME TU: {old_id} -> {new_id} ({hit['src']} -> {new_src_rel})")
    if dry_run:
        return
    os.makedirs(os.path.dirname(new_src), exist_ok=True)
    os.rename(old_src, new_src)
    hit["id"] = new_id
    hit["src"] = new_src_rel
    json.dump(tu_map, open(tu_map_path, "w"), indent=1)
    old_o = os.path.join(DECOMP_DIR, "build", "matching", old_id + ".o")
    if os.path.exists(old_o):
        os.remove(old_o)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--map", help="JSON file mapping old_name -> new_name")
    ap.add_argument("--files", nargs="*", help="Limit C/H rewrites to specific files (default: all src/matching + include)")
    ap.add_argument("--allow-alias", action="store_true", help="Allow new_name to already exist at the same VMA (alias collapse)")
    ap.add_argument("--skip-member-dot", action="store_true", help="Do not replace tokens immediately following . or ->")
    ap.add_argument("--no-dedup-externs", action="store_true", help="Disable deduplication of duplicate extern declarations")
    ap.add_argument("--no-ld", action="store_true", help="Do not touch linker/symbol_addrs.ld (for local/struct-only renames)")
    ap.add_argument("--rename-tu", nargs=2, metavar=("OLD_ID", "NEW_ID"), action="append", help="Rename a TU id and source file")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    if args.rename_tu:
        for old_id, new_id in args.rename_tu:
            rename_tu(old_id, new_id, dry_run=args.dry_run)

    if not args.map:
        return

    mapping = json.load(open(args.map))
    # Remove no-ops
    mapping = {k: v for k, v in mapping.items() if k != v}
    if not mapping:
        print("No non-trivial renames in mapping.")
        return

    # Validate identifiers
    for old, new in mapping.items():
        if not IDENT_RE.match(old) or not IDENT_RE.match(new):
            sys.exit(f"ERROR: invalid identifier in mapping: {old!r} -> {new!r}")
        if new in C_KEYWORDS:
            sys.exit(f"ERROR: target name is a C keyword: {old} -> {new}")

    # Check duplicate targets (only valid if --allow-alias)
    by_new = {}
    for old, new in mapping.items():
        by_new.setdefault(new, []).append(old)
    if not args.allow_alias:
        dups = {k: v for k, v in by_new.items() if len(v) > 1}
        if dups:
            sys.exit(f"ERROR: multiple sources map to same target (pass --allow-alias if intentional): {dups}")

    elf_defs = collect_elf_and_asm_symbols() if not args.no_ld else {}
    ld_hdr, ld_syms = load_symbol_addrs() if not args.no_ld else ([], {})

    if not args.no_ld:
        all_existing = dict(ld_syms)
        all_existing.update(elf_defs)
        for old, new in mapping.items():
            old_vma = all_existing.get(old)
            new_vma = all_existing.get(new)
            if new_vma is not None and new not in mapping:
                if not args.allow_alias or (old_vma is not None and old_vma != new_vma):
                    sys.exit(
                        f"ERROR: collision: {old} ({hex(old_vma) if old_vma else 'local'}) -> "
                        f"{new} (already exists at {hex(new_vma)})"
                    )

    # Collect target C/H files
    if args.files:
        c_files = [pathlib.Path(f) for f in args.files]
    else:
        c_files = sorted(pathlib.Path(DECOMP_DIR, "src", "matching").rglob("*.c")) + sorted(
            pathlib.Path(DECOMP_DIR, "include").rglob("*.h")
        )

    target_names = set(mapping.values())
    touched_files = 0
    total_repls = 0
    for p in c_files:
        orig = p.read_text(errors="replace")
        # Fast prefilter before regex lexing
        if not any(old in orig for old in mapping):
            continue
        rewritten, nrepl = rewrite_c_text(orig, mapping, skip_member_after_dot=args.skip_member_dot)
        if nrepl == 0:
            continue
        if not args.no_dedup_externs:
            rewritten = dedup_extern_decls(rewritten, target_names)
        touched_files += 1
        total_repls += nrepl
        if not args.dry_run:
            p.write_text(rewritten)

    ld_renamed = 0
    ld_removed = 0
    if not args.no_ld:
        # Also track symbols that WILL be defined in ELF after this rename
        future_elf_defs = dict(elf_defs)
        for old, new in mapping.items():
            if old in elf_defs:
                future_elf_defs[new] = elf_defs[old]
        new_ld = dict(ld_syms)
        for old, new in mapping.items():
            if old not in new_ld:
                continue
            v = new_ld.pop(old)
            if new in future_elf_defs:
                # Canonical symbol is (or will be) defined in an ELF .o or ASM module -> drop ld alias!
                if future_elf_defs[new] != v:
                    sys.exit(f"ERROR: VMA mismatch for alias {old}={hex(v)} vs ELF {new}={hex(future_elf_defs[new])}")
                ld_removed += 1
            elif new in new_ld:
                if new_ld[new] != v:
                    sys.exit(f"ERROR: VMA mismatch for ld alias {old}={hex(v)} vs {new}={hex(new_ld[new])}")
                ld_removed += 1
            else:
                new_ld[new] = v
                ld_renamed += 1
        if not args.dry_run and (ld_renamed or ld_removed):
            save_symbol_addrs(ld_hdr, new_ld)

    tag = "[DRY-RUN] " if args.dry_run else ""
    print(
        f"{tag}Renamed {len(mapping)} symbols: {total_repls} token replacements across "
        f"{touched_files} files (symbol_addrs.ld: {ld_renamed} renamed, {ld_removed} aliases removed)."
    )


if __name__ == "__main__":
    main()
