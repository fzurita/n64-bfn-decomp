#!/usr/bin/env python3
"""merge_tus.py — Deterministic, verified C Translation Unit (TU) merger for BFN64.

Merges a contiguous ordered list of matched Pure-C TUs belonging to the same original .c file,
reconciling includes, typedefs/structs/unions, #pragma/#define, extern prototypes/variables
(preserving exact GCC 2.95.1 alias-set / Lever 18/39 behavior), and verifies:
  - exact .text size & reloc-masked dw == 0 against retail ROM
  - exact .rodata match (including jump-table relocs)
  - zero symbol address conflicts
  - strict Pure-C hygiene (tools/asm_hygiene_check.py --strict)

Usage:
  python3 tools/merge_tus.py --target <new_tu_id> --profile <prof> --section <.main.text|.ovl.text> \\
      [--out <path.c>] [--apply] <src_tu_id_1> <src_tu_id_2> ...
"""
import argparse
import collections
import json
import os
import pathlib
import re
import struct
import subprocess
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
DECOMP_DIR = os.path.dirname(SCRIPT_DIR)
ROM_PATH = os.path.join(os.path.dirname(DECOMP_DIR), "rom_orig.z64")
sys.path.insert(0, SCRIPT_DIR)
import port_from_ijim as pfi
import asm_hygiene_check as ahc

M2C_STD_TYPEDEFS = {
    "u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "f32", "f64",
}


def strip_comments(s):
    out = []
    i, n = 0, len(s)
    while i < n:
        c = s[i]
        if c == '"' or c == "'":
            q = c
            out.append(c)
            i += 1
            while i < n:
                ch = s[i]
                out.append(ch)
                i += 1
                if ch == "\\" and i < n:
                    out.append(s[i])
                    i += 1
                elif ch == q:
                    break
        elif c == "/" and i + 1 < n and s[i + 1] == "/":
            i += 2
            while i < n and s[i] != "\n":
                i += 1
        elif c == "/" and i + 1 < n and s[i + 1] == "*":
            i += 2
            while i + 1 < n and not (s[i] == "*" and s[i + 1] == "/"):
                if s[i] == "\n":
                    out.append("\n")
                i += 1
            i += 2
            out.append(" ")
        else:
            out.append(c)
            i += 1
    return "".join(out)


def norm_ws(s):
    return re.sub(r"\s+", " ", strip_comments(s)).strip()


def split_top_level(src):
    items = []
    i, n = 0, len(src)

    def skip_ws_and_comments(pos):
        while pos < n:
            if src[pos] in " \t\r\n":
                pos += 1
            elif src[pos : pos + 2] == "//":
                nl = src.find("\n", pos)
                pos = n if nl < 0 else nl + 1
            elif src[pos : pos + 2] == "/*":
                end = src.find("*/", pos + 2)
                pos = n if end < 0 else end + 2
            else:
                break
        return pos

    while True:
        i = skip_ws_and_comments(i)
        if i >= n:
            break
        start = i
        if src[i] == "#":
            def read_pp_line(pos):
                while pos < n:
                    nl = src.find("\n", pos)
                    if nl < 0:
                        return n
                    if nl > 0 and src[nl - 1] == "\\":
                        pos = nl + 1
                    else:
                        return nl + 1
                return n

            end = read_pp_line(i)
            first = src[start:end].strip()
            if re.match(r"^#\s*(if|ifdef|ifndef)\b", first):
                depth = 1
                pos = end
                while pos < n and depth > 0:
                    nxt = read_pp_line(pos)
                    ln = src[pos:nxt].strip()
                    if re.match(r"^#\s*(if|ifdef|ifndef)\b", ln):
                        depth += 1
                    elif re.match(r"^#\s*endif\b", ln):
                        depth -= 1
                    pos = nxt
                end = pos
            items.append(src[start:end].strip())
            i = end
            continue

        brace_depth = 0
        seen_brace = False
        while i < n:
            c = src[i]
            if c == '"' or c == "'":
                q = c
                i += 1
                while i < n:
                    if src[i] == "\\" and i + 1 < n:
                        i += 2
                    elif src[i] == q:
                        i += 1
                        break
                    else:
                        i += 1
            elif c == "/" and i + 1 < n and src[i + 1] == "/":
                nl = src.find("\n", i)
                i = n if nl < 0 else nl + 1
            elif c == "/" and i + 1 < n and src[i + 1] == "*":
                end_c = src.find("*/", i + 2)
                i = n if end_c < 0 else end_c + 2
            elif c == "#" and (i == 0 or src[i - 1] == "\n") and brace_depth == 0:
                break
            elif c == "{":
                brace_depth += 1
                seen_brace = True
                i += 1
            elif c == "}":
                brace_depth = max(0, brace_depth - 1)
                i += 1
                if brace_depth == 0 and seen_brace:
                    head = strip_comments(src[start:i])
                    first_brace = head.find("{")
                    prefix = head[:first_brace].strip() if first_brace >= 0 else ""
                    is_type_or_init = (
                        prefix.startswith("typedef")
                        or "=" in prefix
                        or re.match(r"^(struct|union|enum)\b", prefix) is not None
                    )
                    if not is_type_or_init and prefix.endswith(")"):
                        break
            elif c == ";" and brace_depth == 0:
                i += 1
                break
            else:
                i += 1

        chunk = src[start:i].strip()
        if chunk:
            items.append(chunk)
    return items


def extract_enum_constants(clean_enum_decl):
    """Extract enumerator identifier names from an enum { ... } declaration."""
    b0 = clean_enum_decl.find("{")
    b1 = clean_enum_decl.rfind("}")
    if b0 < 0 or b1 < 0 or b1 <= b0:
        return []
    body = clean_enum_decl[b0 + 1 : b1]
    names = []
    for part in body.split(","):
        part = part.strip()
        if not part:
            continue
        m = re.match(r"^([A-Za-z_][A-Za-z0-9_]*)", part)
        if m:
            names.append(m.group(1))
    return names


def classify_item(raw):
    clean = strip_comments(raw).strip()
    if clean.startswith("#"):
        m_inc = re.match(r'^#\s*include\s+([<"][^>"]+[>"])', clean)
        if m_inc:
            return ("include", {"hdr": m_inc.group(1)}, raw)
        if re.match(r"^#\s*ifndef\s+NULL\b", clean) and "#define NULL" in clean:
            return ("null_guard", {}, raw)
        m_def = re.match(r"^#\s*define\s+([A-Za-z_][A-Za-z0-9_]*)", clean)
        if m_def:
            return ("define", {"name": m_def.group(1)}, raw)
        m_undef = re.match(r"^#\s*undef\s+([A-Za-z_][A-Za-z0-9_]*)", clean)
        if m_undef:
            return ("undef", {"name": m_undef.group(1)}, raw)
        if re.match(r"^#\s*pragma\b", clean):
            return ("pragma", {}, raw)
        return ("pp_other", {}, raw)

    if re.match(r"^typedef\b", clean):
        tag = None
        m_tag = re.match(r"^typedef\s+(?:struct|union|enum)\s+([A-Za-z_][A-Za-z0-9_]*)\b", clean)
        if m_tag:
            tag = m_tag.group(1)
        body = clean.rstrip(";").strip()
        body_no_arr = re.sub(r"(\[[^\]]*\])+$", "", body).strip()
        m_fp = re.search(r"\(\s*\*\s*([A-Za-z_][A-Za-z0-9_]*)\s*\)\s*\([^)]*\)$", body_no_arr)
        if m_fp:
            tname = m_fp.group(1)
        else:
            m_end = re.search(r"([A-Za-z_][A-Za-z0-9_]*)$", body_no_arr)
            tname = m_end.group(1) if m_end else None
        is_std = (tname in M2C_STD_TYPEDEFS and "{" not in clean and "struct" not in clean)
        enums = extract_enum_constants(clean) if re.match(r"^typedef\s+enum\b", clean) else []
        return ("typedef", {"name": tname, "tag": tag, "is_std": is_std, "enums": enums}, raw)

    m_sue = re.match(r"^(struct|union|enum)\s+([A-Za-z_][A-Za-z0-9_]*)?\s*(\{.*\})?\s*;$", clean, re.S)
    if m_sue:
        enums = extract_enum_constants(clean) if m_sue.group(1) == "enum" and m_sue.group(3) else []
        return ("tag_decl", {"kw": m_sue.group(1), "tag": m_sue.group(2), "has_body": bool(m_sue.group(3)), "enums": enums}, raw)

    # Find first '{' at paren_depth == 0 (skip inline `struct { ... }` inside parameter lists!)
    first_brace = -1
    pdepth = 0
    for idx, ch in enumerate(clean):
        if ch == "(":
            pdepth += 1
        elif ch == ")":
            pdepth = max(0, pdepth - 1)
        elif ch == "{" and pdepth == 0:
            first_brace = idx
            break
    if first_brace > 0 and "=" not in clean[:first_brace]:
        sig = clean[:first_brace].strip()
        depth = 0
        param_start = -1
        for idx in range(len(sig) - 1, -1, -1):
            if sig[idx] == ")":
                depth += 1
            elif sig[idx] == "(":
                depth -= 1
                if depth == 0:
                    param_start = idx
                    break
        fname = None
        if param_start > 0:
            before = sig[:param_start].strip()
            m_id = re.search(r"([A-Za-z_][A-Za-z0-9_]*)$", before)
            if m_id:
                fname = m_id.group(1)
        is_static = bool(re.search(r"\bstatic\b", sig))
        is_inline = bool(re.search(r"\b(__inline__|inline)\b", sig))
        return ("func_def", {"name": fname, "sig": sig, "static": is_static, "inline": is_inline}, raw)

    if re.match(r"^extern\b", clean):
        decl = clean.rstrip(";").strip()
        if decl.endswith(")"):
            depth = 0
            pstart = -1
            for idx in range(len(decl) - 1, -1, -1):
                if decl[idx] == ")":
                    depth += 1
                elif decl[idx] == "(":
                    depth -= 1
                    if depth == 0:
                        pstart = idx
                        break
            if pstart > 0 and not decl[:pstart].strip().endswith(")"):
                before = decl[:pstart].strip()
                m_id = re.search(r"([A-Za-z_][A-Za-z0-9_]*)$", before)
                if m_id:
                    return ("extern_func", {"name": m_id.group(1), "ret": before[: m_id.start()].strip(), "params": decl[pstart:]}, raw)
        m_fpv = re.search(r"\(\s*\*\s*([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[[^\]]*\])?\s*\)", decl)
        if m_fpv:
            return ("extern_var", {"name": m_fpv.group(1)}, raw)
        d_no_arr = re.sub(r"(\[[^\]]*\])+$", "", decl).strip()
        if "," in decl and "(" not in decl:
            names = []
            for part in decl.split(","):
                p2 = re.sub(r"(\[[^\]]*\])+$", "", part.strip()).strip()
                mv = re.search(r"([A-Za-z_][A-Za-z0-9_]*)$", p2)
                if mv:
                    names.append(mv.group(1))
            return ("extern_var_multi", {"names": names}, raw)
        m_v = re.search(r"([A-Za-z_][A-Za-z0-9_]*)$", d_no_arr)
        return ("extern_var", {"name": m_v.group(1) if m_v else None}, raw)

    if clean.endswith(";") and "(" in clean and "=" not in clean and "{" not in clean:
        decl = clean.rstrip(";").strip()
        if decl.endswith(")"):
            depth = 0
            pstart = -1
            for idx in range(len(decl) - 1, -1, -1):
                if decl[idx] == ")":
                    depth += 1
                elif decl[idx] == "(":
                    depth -= 1
                    if depth == 0:
                        pstart = idx
                        break
            if pstart > 0 and not decl[:pstart].strip().endswith(")"):
                before = decl[:pstart].strip()
                m_id = re.search(r"([A-Za-z_][A-Za-z0-9_]*)$", before)
                if m_id:
                    is_static = bool(re.search(r"\bstatic\b", before))
                    return ("proto_func", {"name": m_id.group(1), "ret": before[: m_id.start()].strip(),
                                           "params": decl[pstart:], "static": is_static}, raw)

    lhs = clean.split("=")[0].rstrip(";").strip()
    lhs_no_arr = re.sub(r"(\[[^\]]*\])+$", "", lhs).strip()
    m_gv = re.search(r"([A-Za-z_][A-Za-z0-9_]*)$", lhs_no_arr)
    gname = m_gv.group(1) if m_gv else None
    is_static = bool(re.search(r"\bstatic\b", clean))
    return ("global_var", {"name": gname, "static": is_static}, raw)


def replace_identifiers(code, rename_map, skip_member_access=True):
    if not rename_map:
        return code
    out = []
    i, n = 0, len(code)
    prev_nonws = ""
    while i < n:
        c = code[i]
        if c == '"' or c == "'":
            q = c
            start = i
            i += 1
            while i < n:
                if code[i] == "\\" and i + 1 < n:
                    i += 2
                elif code[i] == q:
                    i += 1
                    break
                else:
                    i += 1
            out.append(code[start:i])
            prev_nonws = q
        elif c == "/" and i + 1 < n and code[i + 1] == "/":
            nl = code.find("\n", i)
            end = n if nl < 0 else nl
            out.append(code[i:end])
            i = end
        elif c == "/" and i + 1 < n and code[i + 1] == "*":
            end = code.find("*/", i + 2)
            end = n if end < 0 else end + 2
            out.append(code[i:end])
            i = end
        elif c.isalpha() or c == "_":
            start = i
            i += 1
            while i < n and (code[i].isalnum() or code[i] == "_"):
                i += 1
            tok = code[start:i]
            if tok in rename_map and not (skip_member_access and prev_nonws in (".", ">")):
                out.append(rename_map[tok])
            else:
                out.append(tok)
            prev_nonws = tok
        else:
            out.append(c)
            if c not in " \t\r\n":
                prev_nonws = c
            i += 1
    return "".join(out)


def inject_block_externs(func_raw, extern_decls):
    if not extern_decls:
        return func_raw
    i, n = 0, len(func_raw)
    brace_pos = -1
    while i < n:
        c = func_raw[i]
        if c == "/" and i + 1 < n and func_raw[i + 1] == "/":
            nl = func_raw.find("\n", i)
            i = n if nl < 0 else nl + 1
        elif c == "/" and i + 1 < n and func_raw[i + 1] == "*":
            end = func_raw.find("*/", i + 2)
            i = n if end < 0 else end + 2
        elif c == "{":
            brace_pos = i
            break
        else:
            i += 1
    if brace_pos < 0:
        return func_raw
    ins = "\n" + "\n".join("    " + d.strip() for d in extern_decls) + "\n"
    return func_raw[: brace_pos + 1] + ins + func_raw[brace_pos + 1 :]


def referenced_idents(code):
    return set(re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", strip_comments(code)))


def collect_header_symbols(hdr_list):
    """Scan included local headers in include/ (recursively) for typedefs, tags, enums, and functions."""
    hdr_typedefs = {}
    hdr_tags = {}
    hdr_enums = set()
    hdr_funcs = {}
    visited = set()

    def scan_hdr(hname):
        rel = hname.strip('"<>')
        if rel in visited:
            return
        visited.add(rel)
        for base in (os.path.join(DECOMP_DIR, "include"), DECOMP_DIR):
            p = os.path.join(base, rel)
            if os.path.isfile(p):
                src = pathlib.Path(p).read_text(errors="replace")
                clean_src = strip_comments(src)
                # Strip all conditional preprocessor lines (#if/#ifdef/#ifndef/#else/#elif/#endif) so
                # nested guarded typedefs (e.g. InstRec inside #ifndef IJIM_F5_OVL_TYPES_H) are discovered!
                unwrapped_lines = []
                for ln in clean_src.splitlines():
                    if re.match(r"^\s*#\s*(if|ifdef|ifndef|else|elif|endif)\b", ln):
                        continue
                    unwrapped_lines.append(ln)
                clean_src = "\n".join(unwrapped_lines)
                for raw in split_top_level(clean_src):
                    kind, meta, _ = classify_item(raw)
                    if kind == "include":
                        scan_hdr(meta["hdr"])
                    elif kind == "typedef":
                        nm = norm_ws(raw)
                        if meta["name"]:
                            hdr_typedefs[meta["name"]] = nm
                        if meta["tag"]:
                            hdr_tags[meta["tag"]] = nm
                        for ec in meta.get("enums", []):
                            hdr_enums.add(ec)
                    elif kind == "tag_decl":
                        if meta["tag"] and meta["has_body"]:
                            hdr_tags[meta["tag"]] = norm_ws(raw)
                        for ec in meta.get("enums", []):
                            hdr_enums.add(ec)
                    elif kind in ("extern_func", "proto_func", "func_def") and meta.get("name"):
                        hdr_funcs[meta["name"]] = norm_ws(raw)
                break

    for h in hdr_list:
        scan_hdr(h)
    return hdr_typedefs, hdr_tags, hdr_enums, hdr_funcs


def merge_c_sources(tu_paths, tu_ids, target_id, profile, inject_before=None, inject_after=None):
    inject_before = inject_before or {}
    inject_after = inject_after or {}
    parsed = []
    for path, tid in zip(tu_paths, tu_ids):
        src = pathlib.Path(path).read_text()
        items = [classify_item(it) for it in split_top_level(src)]
        parsed.append({"id": tid, "path": path, "items": items})

    # 1. Collect includes
    includes = []
    inc_set = set()
    need_types_h = False
    for p in parsed:
        for kind, meta, raw in p["items"]:
            if kind == "include":
                hdr = meta["hdr"]
                if hdr not in inc_set:
                    inc_set.add(hdr)
                    includes.append(hdr)
            elif kind == "typedef" and meta["is_std"]:
                need_types_h = True
    if need_types_h and '"types.h"' not in inc_set:
        includes.insert(0, '"types.h"')
        inc_set.add('"types.h"')

    # Pre-seed header-defined types/tags/enums/functions so inline copies don't redefine header types!
    hdr_typedefs, hdr_tags, hdr_enums, hdr_funcs = collect_header_symbols(includes)

    # 2. Resolve colliding typedef / struct / union / enum / static names per TU
    canon_typedefs = dict(hdr_typedefs)
    canon_tags = dict(hdr_tags)
    canon_enums = set(hdr_enums)
    canon_static_funcs = {}  # name -> norm_ws(raw)
    canon_static_vars = {}   # name -> norm_ws(raw)
    tu_renames = [{} for _ in parsed]
    used_names = set(hdr_typedefs) | set(hdr_tags) | set(hdr_enums) | set(hdr_funcs)

    nonstatic_funcs = set()
    for p in parsed:
        for kind, meta, raw in p["items"]:
            if kind == "func_def" and meta["name"]:
                used_names.add(meta["name"])
                if not meta["static"]:
                    nonstatic_funcs.add(meta["name"])
            elif kind == "extern_func" and meta["name"]:
                # Never let a static / static inline helper in another TU shadow an extern function!
                nonstatic_funcs.add(meta["name"])

    def alloc_unique(base, ti):
        cand = f"{base}_u{ti}"
        k = 1
        while cand in used_names:
            k += 1
            cand = f"{base}_u{ti}_{k}"
        used_names.add(cand)
        return cand

    # Track items that are exact duplicates of header definitions (drop completely)
    drop_item_flags = [set() for _ in parsed]

    for ti, p in enumerate(parsed):
        rmap = tu_renames[ti]
        for idx, (kind, meta, raw) in enumerate(p["items"]):
            # Apply already-decided renames within this TU before checking canonical equality!
            raw_cur = replace_identifiers(raw, rmap, skip_member_access=True) if rmap else raw
            if kind == "typedef":
                if meta["is_std"]:
                    drop_item_flags[ti].add(idx)
                    continue
                nm = norm_ws(raw_cur)
                tname = meta["name"]
                tag = meta["tag"]
                # If already defined identically in an included header (or same enum constants in header), drop it!
                if tname and tname in hdr_typedefs:
                    if hdr_typedefs[tname] == nm or (meta["enums"] and set(meta["enums"]) <= hdr_enums):
                        drop_item_flags[ti].add(idx)
                        continue
                if tname:
                    if tname not in canon_typedefs:
                        canon_typedefs[tname] = nm
                        used_names.add(tname)
                    elif canon_typedefs[tname] != nm:
                        rmap[tname] = alloc_unique(tname, ti)
                if tag and tag != tname and "{" in strip_comments(raw_cur):
                    if tag not in canon_tags:
                        canon_tags[tag] = nm
                        used_names.add(tag)
                    elif canon_tags[tag] != nm and tag not in rmap:
                        rmap[tag] = alloc_unique(tag, ti)
                for ec in meta.get("enums", []):
                    if ec in canon_enums and tname in rmap:
                        rmap[ec] = alloc_unique(ec, ti)
                    else:
                        canon_enums.add(ec)
            elif kind == "tag_decl":
                nm = norm_ws(raw_cur)
                tag = meta["tag"]
                if meta["enums"] and set(meta["enums"]) <= hdr_enums:
                    drop_item_flags[ti].add(idx)
                    continue
                if meta["has_body"] and tag:
                    if tag in hdr_tags and hdr_tags[tag] == nm:
                        drop_item_flags[ti].add(idx)
                        continue
                    if tag not in canon_tags:
                        canon_tags[tag] = nm
                        used_names.add(tag)
                    elif canon_tags[tag] != nm:
                        rmap[tag] = alloc_unique(tag, ti)
                for ec in meta.get("enums", []):
                    if ec in canon_enums and (not tag or tag in rmap):
                        rmap[ec] = alloc_unique(ec, ti)
                    else:
                        canon_enums.add(ec)
            elif kind == "func_def" and meta["static"] and meta["name"]:
                fn = meta["name"]
                nm = norm_ws(raw_cur)
                if fn in nonstatic_funcs:
                    rmap[fn] = alloc_unique(fn, ti)
                elif fn in canon_static_funcs:
                    if canon_static_funcs[fn] == nm and meta["inline"]:
                        # Identical static inline helper -> drop duplicate!
                        drop_item_flags[ti].add(idx)
                    else:
                        rmap[fn] = alloc_unique(fn, ti)
                else:
                    canon_static_funcs[fn] = nm
            elif kind == "global_var" and meta["static"] and meta["name"]:
                gn = meta["name"]
                nm = norm_ws(raw_cur)
                if gn in canon_static_vars:
                    rmap[gn] = alloc_unique(gn, ti)
                else:
                    canon_static_vars[gn] = nm

    # Apply renames and drops
    renamed_parsed = []
    for ti, p in enumerate(parsed):
        rmap = tu_renames[ti]
        new_items = []
        for idx, (kind, meta, raw) in enumerate(p["items"]):
            if idx in drop_item_flags[ti] or kind in ("include", "null_guard"):
                continue
            r2 = replace_identifiers(raw, rmap, skip_member_access=True) if rmap else raw
            k2, m2, _ = classify_item(r2)
            new_items.append((k2, m2, r2))
        renamed_parsed.append({"id": p["id"], "items": new_items})

    # Pass B: collect ALL defined functions with their global order (ti, item_idx)
    defined_funcs = {}  # name -> (ti, item_idx, sig, is_static, is_inline)
    for ti, p in enumerate(renamed_parsed):
        for ii, (kind, meta, raw) in enumerate(p["items"]):
            if kind == "func_def" and meta["name"]:
                defined_funcs[meta["name"]] = (ti, ii, meta["sig"], meta["static"], meta["inline"])

    # Pass C: collect extern_var & extern_func declarations across TUs, separating internal vs external!
    ext_var_decls = collections.defaultdict(list)
    ext_func_decls = collections.defaultdict(list)
    # Also remember original caller-TU prototypes for internal functions (in case a TU declared K&R `extern void f();`!)
    internal_orig_protos = collections.defaultdict(list)  # name -> list of (ti, meta, raw)

    for ti, p in enumerate(renamed_parsed):
        for kind, meta, raw in p["items"]:
            if kind == "extern_var" and meta["name"]:
                ext_var_decls[meta["name"]].append((ti, norm_ws(raw), raw))
            elif kind == "extern_var_multi":
                for nm in meta["names"]:
                    ext_var_decls[nm].append((ti, norm_ws(raw), raw))
            elif kind in ("extern_func", "proto_func") and meta["name"]:
                fn = meta["name"]
                if fn in defined_funcs:
                    internal_orig_protos[fn].append((ti, meta, raw))
                else:
                    ext_func_decls[fn].append((ti, norm_ws(raw), meta, raw))

    file_scope_ext_vars = {}
    block_scope_ext_vars = {}
    for name, lst in ext_var_decls.items():
        uniq = collections.OrderedDict()
        for ti, nm, raw in lst:
            uniq.setdefault(nm, raw)
        if len(uniq) == 1:
            file_scope_ext_vars[name] = next(iter(uniq.values()))
        else:
            for ti, nm, raw in lst:
                block_scope_ext_vars[(ti, name)] = raw

    file_scope_ext_funcs = {}
    block_scope_ext_funcs = {}
    for name, lst in ext_func_decls.items():
        uniq = collections.OrderedDict()
        for ti, nm, meta, raw in lst:
            nm_e = nm if nm.startswith("extern ") else ("extern " + nm)
            uniq.setdefault(nm_e, (meta, raw))
        if len(uniq) == 1:
            file_scope_ext_funcs[name] = next(iter(uniq.values()))[1]
        else:
            rets = {norm_ws(m["ret"].replace("extern", "").strip()) for _, _, m, _ in lst}
            params_set = {norm_ws(m["params"]) for _, _, m, _ in lst}
            if len(rets) == 1 and params_set <= {"()", "(void)"}:
                chosen = next((r for _, _, m, r in lst if norm_ws(m["params"]) == "(void)"), lst[0][3])
                file_scope_ext_funcs[name] = chosen
            else:
                for ti, nm, meta, raw in lst:
                    r_ext = raw.strip()
                    if not r_ext.startswith("extern"):
                        r_ext = "extern " + r_ext
                    block_scope_ext_funcs[(ti, name)] = r_ext

    # Compute which internal functions need a forward declaration (referenced BEFORE their definition,
    # whether in an earlier TU OR earlier in the SAME TU!!).
    internal_fwd_needed = set()
    for ti, p in enumerate(renamed_parsed):
        for ii, (kind, meta, raw) in enumerate(p["items"]):
            if kind in ("func_def", "global_var"):
                ids = referenced_idents(raw)
                for fn, (def_ti, def_ii, def_sig, is_static, is_inline) in defined_funcs.items():
                    if fn in ids and (def_ti, def_ii) > (ti, ii):
                        internal_fwd_needed.add(fn)

    # Check whether any TU uses `#pragma pack` (if so, keep pragmas & typedefs inside that TU in-place!)
    tu_has_pragma = [
        any(kind == "pragma" for kind, _, _ in p["items"])
        for p in renamed_parsed
    ]

    # Pass D: assemble clean merged C file!
    out_lines = []
    out_lines.append(f"/* Merged Pure-C TU: {target_id} ({len(tu_ids)} TUs, profile={profile}) */")
    for hdr in includes:
        out_lines.append(f"#include {hdr}")
    out_lines.append("")

    emitted_types = set()
    emitted_tags = set()
    emitted_ext_vars = set()
    emitted_ext_funcs = set()
    emitted_pp_other = set()

    # 1. Hoist non-pragma-TU typedefs and tag_decls so forward declarations & file-scope externs see all types!
    type_lines = []
    for ti, p in enumerate(renamed_parsed):
        if tu_has_pragma[ti]:
            continue
        for kind, meta, raw in p["items"]:
            if kind == "typedef":
                key = norm_ws(raw)
                if key not in emitted_types:
                    emitted_types.add(key)
                    type_lines.append(raw)
            elif kind == "tag_decl":
                key = norm_ws(raw)
                if key not in emitted_tags:
                    emitted_tags.add(key)
                    type_lines.append(raw)
    if type_lines:
        out_lines.extend(type_lines)
        out_lines.append("")

    # 2. File-scope non-conflicting extern variables (skip ones referencing types from a pragma TU — keep those in-place!)
    pragma_tu_types = set()
    for ti, p in enumerate(renamed_parsed):
        if not tu_has_pragma[ti]:
            continue
        for kind, meta, raw in p["items"]:
            if kind == "typedef" and meta["name"]:
                pragma_tu_types.add(meta["name"])
            if kind in ("typedef", "tag_decl") and meta.get("tag"):
                pragma_tu_types.add(meta["tag"])

    ev_lines = []
    for ti, p in enumerate(renamed_parsed):
        for kind, meta, raw in p["items"]:
            if kind == "extern_var" and meta["name"] in file_scope_ext_vars:
                if pragma_tu_types and (referenced_idents(raw) & pragma_tu_types):
                    continue
                nm = meta["name"]
                if nm not in emitted_ext_vars:
                    emitted_ext_vars.add(nm)
                    ev_lines.append(file_scope_ext_vars[nm])
            elif kind == "extern_var_multi":
                if all(nm in file_scope_ext_vars for nm in meta["names"]):
                    if pragma_tu_types and (referenced_idents(raw) & pragma_tu_types):
                        continue
                    key = norm_ws(raw)
                    if key not in emitted_ext_vars:
                        emitted_ext_vars.add(key)
                        ev_lines.append(raw)
    if ev_lines:
        out_lines.extend(ev_lines)
        out_lines.append("")

    # 3. File-scope non-conflicting external function prototypes + internal forward decls
    ef_lines = []
    for ti, p in enumerate(renamed_parsed):
        for kind, meta, raw in p["items"]:
            if kind in ("extern_func", "proto_func") and meta["name"] in file_scope_ext_funcs:
                if pragma_tu_types and (referenced_idents(raw) & pragma_tu_types):
                    continue
                nm = meta["name"]
                if nm not in emitted_ext_funcs:
                    emitted_ext_funcs.add(nm)
                    ef_lines.append(file_scope_ext_funcs[nm])
    # Internal forward declarations in definition order!
    for fn, (def_ti, def_ii, def_sig, is_static, is_inline) in sorted(defined_funcs.items(), key=lambda kv: (kv[1][0], kv[1][1])):
        if fn in internal_fwd_needed and not is_inline:
            if pragma_tu_types and (referenced_idents(def_sig) & pragma_tu_types):
                continue
            ef_lines.append(def_sig.strip() + ";")
    if ef_lines:
        out_lines.extend(ef_lines)
        out_lines.append("")

    # 4. Emit TU bodies in exact original order, preserving #define/#undef/#pragma in-place!
    active_macros = {}  # macro_name -> norm_ws(raw)
    for ti, p in enumerate(renamed_parsed):
        if ti in inject_before:
            out_lines.append(inject_before[ti].rstrip())
            out_lines.append("")
        tu_block_vars = {nm: raw for (t_i, nm), raw in block_scope_ext_vars.items() if t_i == ti}
        tu_block_funcs = {nm: raw for (t_i, nm), raw in block_scope_ext_funcs.items() if t_i == ti}
        # Collect TU-local macro bodies so block-scope externs referenced via #define macros are injected!
        tu_macro_idents = {}
        for k2, m2, r2 in p["items"]:
            if k2 == "define" and m2.get("name"):
                tu_macro_idents[m2["name"]] = referenced_idents(r2)

        for kind, meta, raw in p["items"]:
            if kind == "pragma":
                out_lines.append(raw)
            elif kind == "pp_other":
                key = norm_ws(raw)
                if key not in emitted_pp_other:
                    emitted_pp_other.add(key)
                    out_lines.append(raw)
            elif kind == "define":
                mname = meta["name"]
                nraw = norm_ws(raw)
                if mname in active_macros:
                    if active_macros[mname] == nraw:
                        continue
                    out_lines.append(f"#undef {mname}")
                active_macros[mname] = nraw
                out_lines.append(raw)
            elif kind == "undef":
                mname = meta["name"]
                active_macros.pop(mname, None)
                out_lines.append(raw)
            elif kind in ("typedef", "tag_decl") and tu_has_pragma[ti]:
                key = norm_ws(raw)
                target_set = emitted_types if kind == "typedef" else emitted_tags
                if key not in target_set:
                    target_set.add(key)
                    out_lines.append(raw)
                    out_lines.append("")
            elif kind in ("extern_var", "extern_var_multi", "extern_func", "proto_func"):
                # Only emit in-place if skipped at top due to pragma_tu_types
                if pragma_tu_types and (referenced_idents(raw) & pragma_tu_types):
                    if kind == "extern_var" and meta["name"] in file_scope_ext_vars and meta["name"] not in emitted_ext_vars:
                        emitted_ext_vars.add(meta["name"])
                        out_lines.append(file_scope_ext_vars[meta["name"]])
                    elif kind in ("extern_func", "proto_func") and meta["name"] in file_scope_ext_funcs and meta["name"] not in emitted_ext_funcs:
                        emitted_ext_funcs.add(meta["name"])
                        out_lines.append(file_scope_ext_funcs[meta["name"]])
                    elif kind in ("extern_func", "proto_func") and meta["name"] in defined_funcs:
                        out_lines.append(raw)
            elif kind == "global_var":
                out_lines.append(raw)
                out_lines.append("")
            elif kind == "func_def":
                idents = referenced_idents(raw)
                # Transitive macro expansion (2 hops) for identifier detection
                for _ in range(3):
                    added = set()
                    for mid, mbody in tu_macro_idents.items():
                        if mid in idents:
                            added |= mbody
                    if added <= idents:
                        break
                    idents |= added
                inject = []
                seen_inj = set()
                for k2, m2, r2 in p["items"]:
                    if k2 == "extern_var" and m2["name"] in tu_block_vars and m2["name"] in idents and m2["name"] not in seen_inj:
                        seen_inj.add(m2["name"])
                        inject.append(tu_block_vars[m2["name"]])
                    elif k2 == "extern_var_multi":
                        if any(nm in tu_block_vars and nm in idents for nm in m2["names"]):
                            key = norm_ws(r2)
                            if key not in seen_inj:
                                seen_inj.add(key)
                                inject.append(r2)
                    elif k2 in ("extern_func", "proto_func") and m2["name"] in tu_block_funcs and m2["name"] in idents and m2["name"] not in seen_inj:
                        seen_inj.add(m2["name"])
                        inject.append(tu_block_funcs[m2["name"]])
                fcode = inject_block_externs(raw, inject) if inject else raw
                out_lines.append(fcode)
                out_lines.append("")
        if ti in inject_after:
            out_lines.append(inject_after[ti].rstrip())
            out_lines.append("")

    return "\n".join(out_lines).rstrip() + "\n"


def verify_merged_tu(c_path, target_id, profile, section, exp_vma, exp_size, exp_ro_vma, exp_ro_size,
                     exp_ro_seg, absorbed_ids, rom, segs, tu_map, existing_syms, all_other_defs):
    tmp_dir = "/tmp/opencode/bfn_merge"
    os.makedirs(tmp_dir, exist_ok=True)
    out_o = os.path.join(tmp_dir, target_id.replace("/", "_") + ".o")

    env = dict(os.environ)
    env["IJIM_TOOLCHAIN_DIR"] = os.path.join(os.path.dirname(DECOMP_DIR), ".toolchain")
    cmd = [
        sys.executable, os.path.join(DECOMP_DIR, "tools", "sn64_cc_wrap.py"),
        f"--profile={profile}",
        "-I", os.path.join(DECOMP_DIR, "include"),
        "-I", DECOMP_DIR,
        f"--section={section}",
        c_path, "-o", out_o,
    ]
    r = subprocess.run(cmd, env=env, capture_output=True, text=True)
    if r.returncode != 0:
        errs = [ln for ln in r.stderr.splitlines() if "warning:" not in ln and "In function " not in ln and "At top level:" not in ln]
        return False, "COMPILE_FAIL: " + "\n".join(errs[:10]), None

    h_err = [x for x in ahc.scan(c_path) if x[0].startswith("K")]
    if h_err:
        return False, f"HYGIENE_FAIL: {h_err[:3]}", None

    shdrs, by_name, syms, rels = pfi.parse_elf32_obj(out_o)
    tb = by_name[section]["data"]
    if len(tb) != exp_size:
        return False, f"SIZE_DIFF: got {len(tb)}B != exp {exp_size}B", None

    if section == ".main.text":
        mp_end = int(segs["main_pre"]["vma"], 16) + segs["main_pre"]["size"]
        sc = segs["main_pre"] if exp_vma < mp_end else segs["main_post"]
    else:
        sc = segs["ovl_text"]
    seg_vma = int(sc["vma"], 16)
    trom = sc["rom_off"] + (exp_vma - seg_vma)
    ref_tb = rom[trom : trom + exp_size]

    rlist = rels.get(section, [])
    masks = pfi.build_reloc_mask(len(tb), rlist)
    ref_w = struct.unpack(f">{exp_size // 4}I", ref_tb)
    cand_w = struct.unpack(f">{exp_size // 4}I", tb)
    diffs = [(i * 4, rw, cw) for i, (rw, cw, m) in enumerate(zip(ref_w, cand_w, masks)) if (rw & m) != (cw & m)]
    if diffs:
        sample = [(hex(exp_vma + o), hex(rw), hex(cw)) for o, rw, cw in diffs[:5]]
        return False, f"TEXT_DW={len(diffs)} first={sample}", None

    ok, sym_addrs, sec_addrs, err = pfi.solve_relocs(rom, trom, exp_vma, tb, rlist, syms, section)
    if not ok:
        return False, f"RELOC_ERR: {err}", None

    mdata_vma = int(segs["main_data"]["vma"], 16)
    mdata_rom = segs["main_data"]["rom_off"]
    mdata_sz = segs["main_data"]["size"]
    odata_vma = int(segs["ovl_data"]["vma"], 16)
    odata_rom = segs["ovl_data"]["rom_off"]
    odata_sz = segs["ovl_data"]["size"]

    ro_vma = None
    ro_size = 0
    ro_seg = None
    for rn in (".rodata", ".rdata"):
        if rn in by_name and by_name[rn]["sh_size"] > 0:
            ro_bytes = by_name[rn]["data"]
            ro_size = len(ro_bytes)
            ro_vma = sec_addrs.get(rn)
            if ro_vma is None:
                return False, f"RODATA_UNREF ({ro_size}B)", None
            if mdata_vma <= ro_vma and ro_vma + ro_size <= mdata_vma + mdata_sz:
                ro_rom = mdata_rom + (ro_vma - mdata_vma)
                ro_seg = "main_data"
            elif odata_vma <= ro_vma and ro_vma + ro_size <= odata_vma + odata_sz:
                ro_rom = odata_rom + (ro_vma - odata_vma)
                ro_seg = "ovl_data"
            else:
                return False, f"RODATA_OOB {hex(ro_vma)}", None
            ro_rels = rels.get(rn, [])
            bfn_ro = rom[ro_rom : ro_rom + ro_size]
            if not ro_rels:
                if bfn_ro != ro_bytes:
                    doff = next(k for k in range(ro_size) if bfn_ro[k] != ro_bytes[k])
                    return False, f"RODATA_DIFF @ {hex(ro_vma)}+{doff} (size {ro_size}B)", None
            else:
                rel_offs = {r[0]: r for r in ro_rels}
                for off in range(0, ro_size, 4):
                    bw = struct.unpack_from(">I", bfn_ro, off)[0]
                    ow = struct.unpack_from(">I", ro_bytes, off)[0]
                    if off in rel_offs:
                        _, sidx, rtype = rel_offs[off]
                        if rtype == 2 and syms[sidx]["name"] == section:
                            if bw != (exp_vma + ow):
                                return False, f"RODATA_JTBL_DIFF @ {hex(ro_vma)}+{off}", None
                        elif rtype == 2 and syms[sidx]["shndx"] != 0 and shdrs[syms[sidx]["shndx"]]["name"] == rn:
                            if bw != ((ro_vma + syms[sidx]["value"] + ow) & 0xFFFFFFFF):
                                return False, f"RODATA_RO_REL_DIFF @ {hex(ro_vma)}+{off}", None
                        elif rtype == 2 and syms[sidx]["shndx"] == 0:
                            sym_addrs[syms[sidx]["name"]] = (bw - ow) & 0xFFFFFFFF
                        else:
                            return False, f"RODATA_REL_UNSUPPORTED @ {hex(ro_vma)}+{off}", None
                    elif bw != ow:
                        return False, f"RODATA_WORD_DIFF @ {hex(ro_vma)}+{off}", None

    if exp_ro_vma is not None and (ro_vma != exp_ro_vma or ro_size != exp_ro_size):
        return False, f"RODATA_SPAN_MISMATCH: got {hex(ro_vma) if ro_vma else None}({ro_size}B) vs exp {hex(exp_ro_vma)}({exp_ro_size}B)", None
    if exp_ro_vma is None and ro_size > 0:
        return False, f"UNEXPECTED_RODATA: {hex(ro_vma)}({ro_size}B)", None

    tu_defs = {}
    for s in syms:
        if s["bind"] == 1 and 0 < s["shndx"] < len(shdrs) and s["name"]:
            sn = shdrs[s["shndx"]]["name"]
            if sn == section:
                tu_defs[s["name"]] = exp_vma + s["value"]
            elif sn in (".rodata", ".rdata") and ro_vma is not None:
                tu_defs[s["name"]] = ro_vma + s["value"]

    for sn, sv in list(tu_defs.items()) + list(sym_addrs.items()):
        prev = all_other_defs.get(sn)
        if prev is None:
            prev = existing_syms.get(sn)
        if prev is not None and prev != sv:
            return False, f"SYM_CONFLICT: {sn} {hex(sv)} vs {hex(prev)}", None

    entry = {
        "id": target_id,
        "src": f"src/matching/{target_id}.c",
        "profile": profile,
        "section": section,
        "text_vma": f"0x{exp_vma:08x}",
        "text_size": len(tb),
    }
    if ro_size > 0:
        entry["rodata_vma"] = f"0x{ro_vma:08x}"
        entry["rodata_size"] = ro_size
        entry["rodata_seg"] = ro_seg
    return True, "OK", {"entry": entry, "defs": tu_defs, "exts": sym_addrs}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--target", required=True)
    ap.add_argument("--profile", required=True)
    ap.add_argument("--section", required=True)
    ap.add_argument("--out", default=None)
    ap.add_argument("--inject-json", default=None, help="Optional JSON with inject_before/inject_after C snippets and ro_vma_override")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("src_tus", nargs="+")
    args = ap.parse_args()

    inj = json.load(open(args.inject_json)) if args.inject_json else {}
    inject_before = {int(k): v for k, v in inj.get("inject_before", {}).items()}
    inject_after = {int(k): v for k, v in inj.get("inject_after", {}).items()}

    rom = pathlib.Path(ROM_PATH).read_bytes()
    segs = json.load(open(os.path.join(DECOMP_DIR, "config", "segments.json")))["segments"]
    tu_map_path = os.path.join(DECOMP_DIR, "config", "tu_map.json")
    tu_map = json.load(open(tu_map_path))
    by_id = {t["id"]: t for t in tu_map["tus"]}

    src_entries = [by_id[tid] for tid in args.src_tus]
    src_paths = [os.path.join(DECOMP_DIR, t["src"]) for t in src_entries]

    exp_vma = int(inj["vma_override"], 16) if "vma_override" in inj else int(src_entries[0]["text_vma"], 16)
    exp_end = int(inj["end_override"], 16) if "end_override" in inj else (int(src_entries[-1]["text_vma"], 16) + src_entries[-1]["text_size"])
    exp_size = exp_end - exp_vma

    ro_entries = [t for t in src_entries if t.get("rodata_vma")]
    if ro_entries:
        exp_ro_vma = int(inj["ro_vma_override"], 16) if "ro_vma_override" in inj else int(ro_entries[0]["rodata_vma"], 16)
        exp_ro_end = int(inj["ro_end_override"], 16) if "ro_end_override" in inj else (int(ro_entries[-1]["rodata_vma"], 16) + ro_entries[-1]["rodata_size"])
        exp_ro_size = exp_ro_end - exp_ro_vma
        exp_ro_seg = ro_entries[0]["rodata_seg"]
    else:
        exp_ro_vma, exp_ro_size, exp_ro_seg = None, 0, None

    merged_code = merge_c_sources(src_paths, args.src_tus, args.target, args.profile, inject_before=inject_before, inject_after=inject_after)

    if args.out:
        out_c = args.out
    elif args.apply:
        out_c = os.path.join(DECOMP_DIR, "src", "matching", args.target + ".c")
    else:
        os.makedirs("/tmp/opencode/bfn_merge", exist_ok=True)
        out_c = os.path.join("/tmp/opencode/bfn_merge", args.target.replace("/", "_") + ".c")

    os.makedirs(os.path.dirname(out_c), exist_ok=True)
    pathlib.Path(out_c).write_text(merged_code)

    sym_ld_path = os.path.join(DECOMP_DIR, "linker", "symbol_addrs.ld")
    existing_syms = {}
    for line in open(sym_ld_path):
        m = re.match(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+)\s*;", line)
        if m:
            existing_syms[m.group(1)] = int(m.group(2), 16)

    absorbed = set(args.src_tus)
    all_other_defs = {}
    for t in tu_map["tus"]:
        if t["id"] in absorbed:
            continue
        obj = os.path.join(DECOMP_DIR, "build", "matching", t["id"] + ".o")
        if os.path.exists(obj):
            shdrs, _, syms, _ = pfi.parse_elf32_obj(obj)
            tv = int(t["text_vma"], 0)
            for s in syms:
                if s["bind"] == 1 and 0 < s["shndx"] < len(shdrs) and s["name"]:
                    sn = shdrs[s["shndx"]]["name"]
                    if sn == t["section"]:
                        all_other_defs[s["name"]] = tv + s["value"]
                    elif sn in (".rodata", ".rdata") and t.get("rodata_vma"):
                        all_other_defs[s["name"]] = int(t["rodata_vma"], 0) + s["value"]

    ok, msg, res = verify_merged_tu(
        out_c, args.target, args.profile, args.section,
        exp_vma, exp_size, exp_ro_vma, exp_ro_size, exp_ro_seg,
        absorbed, rom, segs, tu_map, existing_syms, all_other_defs,
    )
    if not ok:
        print(f"FAIL {args.target} ({len(args.src_tus)} TUs, {exp_size}B): {msg}")
        sys.exit(1)

    ro_s = f" +ro={hex(exp_ro_vma)}({exp_ro_size}B)" if exp_ro_vma else ""
    print(f"PASS {args.target} ({len(args.src_tus)} TUs -> 1, {hex(exp_vma)} {exp_size}B{ro_s}, dw=0, hygiene=PASS)")

    if args.apply:
        target_c_abs = os.path.abspath(out_c)
        for p in src_paths:
            if os.path.abspath(p) != target_c_abs and os.path.exists(p):
                os.remove(p)
        tu_map["tus"] = [t for t in tu_map["tus"] if t["id"] not in absorbed and t["id"] != args.target]
        tu_map["tus"].append(res["entry"])
        tu_map["tus"].sort(key=lambda t: (t["section"], int(t["text_vma"], 0)))
        json.dump(tu_map, open(tu_map_path, "w"), indent=1)
        merged_syms = dict(existing_syms)
        merged_syms.update(res["exts"])
        for sn in list(all_other_defs.keys()) + list(res["defs"].keys()):
            merged_syms.pop(sn, None)
        lines = [
            "/* BFN64 (NNAE, USA) — Global Symbol Addresses */",
            "/* Verified by exact MIPS relocation alignment against retail ROM */",
            "",
        ]
        for sn, sv in sorted(merged_syms.items(), key=lambda kv: (kv[1], kv[0])):
            lines.append(f"{sn} = 0x{sv:08X};")
        open(sym_ld_path, "w").write("\n".join(lines) + "\n")


if __name__ == "__main__":
    main()
