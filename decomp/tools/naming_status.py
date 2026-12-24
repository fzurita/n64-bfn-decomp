#!/usr/bin/env python3
"""Compute live naming campaign metrics and persist config/naming_progress.json."""
import argparse
import json
import os
import pathlib
import re
import sys

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(DECOMP_DIR, "tools"))
sys.path.insert(0, os.path.join(DECOMP_DIR, "tools", "matching_kit"))
import port_from_ijim as pfi
import decomp_audit

HEX_FUNC_RE = re.compile(r"^func_[0-9a-fA-F]{8}$")
HEX_D_RE = re.compile(r"^D_[0-9a-fA-F]{8}$")
HEX_GRO_RE = re.compile(r"\bg_ro_[0-9a-fA-F]{8}\b")
ANON_FILE_RE = re.compile(r"(?:410[0-9a-f]{5}|400[0-9a-f]{5})")
UNK_TYPEDEF_RE = re.compile(
    r"^(?:Unk|M2cAuto|Struct|Sub|Arg|Sp|Entry|Pad|Global|Ctx|State|Obj|Rec|Tbl|Node|Elem|Item|Buf)[0-9_]|_[0-9a-fA-F]{5,8}$"
)
UNK_FIELD_RE = re.compile(r"\b(?:unk_?[0-9a-fA-F]+|f_0x[0-9a-fA-F]+|field_0x[0-9a-fA-F]+)\b")


def compute_status():
    tu_map = json.load(open(os.path.join(DECOMP_DIR, "config", "tu_map.json")))["tus"]
    segs = json.load(open(os.path.join(DECOMP_DIR, "config", "segments.json")))["segments"]
    mp_end = int(segs["main_pre"]["vma"], 16) + segs["main_pre"]["size"]

    # symbol_addrs.ld stats
    ld_d = 0
    ld_func = 0
    ld_named = 0
    for ln in open(os.path.join(DECOMP_DIR, "linker", "symbol_addrs.ld")):
        m = re.match(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+)\s*;", ln)
        if not m:
            continue
        nm = m.group(1)
        if HEX_D_RE.match(nm):
            ld_d += 1
        elif HEX_FUNC_RE.match(nm):
            ld_func += 1
        else:
            ld_named += 1

    funcs_by_seg = {
        "main_pre": {"named": 0, "unnamed": 0},
        "main_post": {"named": 0, "unnamed": 0},
        "ovl_text": {"named": 0, "unnamed": 0},
    }
    tot_gro = 0
    tot_unk_typedefs = 0
    tot_unk_fields = 0
    anon_files = []
    ovl_tus = []

    for t in tu_map:
        v = int(t["text_vma"], 16)
        seg = ("main_pre" if v < mp_end else "main_post") if t["section"] == ".main.text" else "ovl_text"
        obj = os.path.join(DECOMP_DIR, "build", "matching", t["id"] + ".o")
        named_f = 0
        unnamed_f = 0
        if os.path.exists(obj):
            shdrs, _, elf_syms, _ = pfi.parse_elf32_obj(obj)
            for s in elf_syms:
                if s["type"] == 2 and 0 < s["shndx"] < len(shdrs) and shdrs[s["shndx"]]["name"] == t["section"]:
                    if HEX_FUNC_RE.match(s["name"]):
                        unnamed_f += 1
                    else:
                        named_f += 1
        funcs_by_seg[seg]["named"] += named_f
        funcs_by_seg[seg]["unnamed"] += unnamed_f

        txt = pathlib.Path(os.path.join(DECOMP_DIR, t["src"])).read_text(errors="replace")
        n_gro = len(set(HEX_GRO_RE.findall(txt)))
        n_d_refs = len(set(re.findall(r"\bD_[0-9a-fA-F]{8}\b", txt)))
        n_f_refs = len(set(re.findall(r"\bfunc_[0-9a-fA-F]{8}\b", txt)))
        td_set = {m.group(1) for m in re.finditer(r"\}\s*([A-Za-z_][A-Za-z0-9_]*)\s*;", txt)}
        n_unk_td = sum(1 for tn in td_set if UNK_TYPEDEF_RE.search(tn))
        n_unk_fld = len(UNK_FIELD_RE.findall(txt))
        is_anon = bool(ANON_FILE_RE.search(t["id"]))
        if is_anon:
            anon_files.append(t["id"])

        tot_gro += n_gro
        tot_unk_typedefs += n_unk_td
        tot_unk_fields += n_unk_fld

        if seg == "ovl_text":
            if unnamed_f == 0 and n_unk_td == 0 and n_unk_fld == 0 and n_gro == 0 and not is_anon:
                state = "complete"
            elif unnamed_f == 0 and not is_anon:
                state = "funcs_done"
            else:
                state = "pending"
            ovl_tus.append({
                "id": t["id"],
                "vma": t["text_vma"],
                "size": t["text_size"],
                "funcs_named": named_f,
                "funcs_unnamed": unnamed_f,
                "d_refs": n_d_refs,
                "func_refs": n_f_refs,
                "g_ro": n_gro,
                "unk_typedefs": n_unk_td,
                "unk_fields": n_unk_fld,
                "anon_filename": is_anon,
                "status": state,
            })

    tot_fn_named = sum(v["named"] for v in funcs_by_seg.values())
    tot_fn_unnamed = sum(v["unnamed"] for v in funcs_by_seg.values())

    # The original TU metrics above are intentionally retained for compatibility,
    # but they do not cover headers or source-level naming residuals.  Run the
    # token-aware audit over both trees and expose those residuals separately.
    source_audits = {}
    for source_root in ("src/matching", "include"):
        source_audits[source_root] = decomp_audit.audit_tree(
            os.path.join(DECOMP_DIR, source_root), details=True
        )
    audit_switches = {"cases_total": 0, "cases_raw_int": 0, "cases_named": 0, "cases_char": 0, "cases_expression": 0}
    audit_patterns = {k: 0 for k in decomp_audit.PATTERNS}
    audit_naming = {"generic_typedef_aliases": 0, "address_based_identifiers": 0, "address_based_identifier_files": 0}
    address_names = set()
    raw_case_files = set()
    for audit in source_audits.values():
        for key in audit_switches:
            audit_switches[key] += audit["switches"][key]
        for key in audit_patterns:
            audit_patterns[key] += audit["patterns"][key]
        for key in audit_naming:
            audit_naming[key] += audit["naming"][key]
        for row in audit["details"]["address_identifiers"]:
            address_names.add(row["name"])
        raw_case_files.update(row["file"] for row in audit["details"]["cases"] if row["category"] == "raw_int")
    audit_naming["address_based_identifier_names"] = len(address_names)
    audit_naming["raw_int_switch_case_files"] = len(raw_case_files)

    return {
        "summary": {
            "functions_named": tot_fn_named,
            "functions_unnamed": tot_fn_unnamed,
            "functions_total": tot_fn_named + tot_fn_unnamed,
            "functions_by_segment": funcs_by_seg,
            "symbol_addrs_named": ld_named,
            "symbol_addrs_D_unnamed": ld_d,
            "symbol_addrs_func_unnamed": ld_func,
            "inline_g_ro_unnamed": tot_gro,
            "unk_typedefs_total": tot_unk_typedefs,
            "unk_field_tokens_total": tot_unk_fields,
            "anon_tu_filenames": len(anon_files),
            "ovl_tus_complete": sum(1 for x in ovl_tus if x["status"] == "complete"),
            "ovl_tus_funcs_done": sum(1 for x in ovl_tus if x["status"] == "funcs_done"),
            "ovl_tus_pending": sum(1 for x in ovl_tus if x["status"] == "pending"),
            "source_files_scanned": sum(x["files_scanned"] for x in source_audits.values()),
            "source_undefined_type_tokens": audit_patterns["undefined_types"],
            "source_generic_typedef_aliases": audit_naming["generic_typedef_aliases"],
            "source_address_based_identifiers": audit_naming["address_based_identifiers"],
            "source_address_based_identifier_names": audit_naming["address_based_identifier_names"],
            "source_address_based_identifier_files": audit_naming["address_based_identifier_files"],
            "source_raw_int_switch_cases": audit_switches["cases_raw_int"],
            "source_named_switch_cases": audit_switches["cases_named"],
            "source_char_switch_cases": audit_switches["cases_char"],
            "source_expression_switch_cases": audit_switches["cases_expression"],
            "source_raw_int_switch_case_files": audit_naming["raw_int_switch_case_files"],
            "source_switch_cases_total": audit_switches["cases_total"],
        },
        "anon_filenames": anon_files,
        "ovl_tus": ovl_tus,
        "source_audits": {
            root: {k: v for k, v in audit.items() if k != "details"}
            for root, audit in source_audits.items()
        },
        "source_audit_residual_names": sorted(address_names),
    }


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--write", action="store_true", help="Write config/naming_progress.json")
    ap.add_argument("--subsys", help="Filter per-TU summary by prefix (e.g., overlay/sys)")
    args = ap.parse_args()

    st = compute_status()
    s = st["summary"]
    pct_fn = 100.0 * s["functions_named"] / max(1, s["functions_total"])
    print(f"=== BFN64 Naming Campaign Status ===")
    print(f"Functions     : {s['functions_named']:4d} / {s['functions_total']:4d} named ({pct_fn:5.2f}%), {s['functions_unnamed']} unnamed")
    for seg, d in s["functions_by_segment"].items():
        print(f"  {seg:10s}  : {d['named']:4d} named, {d['unnamed']:4d} unnamed")
    print(f"symbol_addrs  : {s['symbol_addrs_named']:4d} named, {s['symbol_addrs_D_unnamed']:4d} D_*, {s['symbol_addrs_func_unnamed']:4d} func_*")
    print(f"Inline g_ro_* : {s['inline_g_ro_unnamed']:4d}")
    print(f"Unk typedefs  : {s['unk_typedefs_total']:4d} | unk*/f_0x* field tokens: {s['unk_field_tokens_total']}")
    print(f"Anon TU files : {s['anon_tu_filenames']:4d} / 130 overlay TUs")
    print(f"Overlay TUs   : {s['ovl_tus_complete']} complete, {s['ovl_tus_funcs_done']} funcs_done, {s['ovl_tus_pending']} pending")
    print(f"Source audit  : {s['source_files_scanned']} C/H files, {s['source_generic_typedef_aliases']} generic typedefs, "
          f"{s['source_address_based_identifier_names']} address-based names "
          f"({s['source_address_based_identifiers']} occurrences)")
    print(f"Switch audit  : {s['source_raw_int_switch_cases']} raw-int, {s['source_named_switch_cases']} named, "
          f"{s['source_char_switch_cases']} char, {s['source_expression_switch_cases']} expression "
          f"across {s['source_raw_int_switch_case_files']} raw-int files")

    if args.subsys:
        print(f"\nTUs matching '{args.subsys}':")
        for x in st["ovl_tus"]:
            if x["id"].startswith(args.subsys):
                print(
                    f"  {x['id']:38s} {x['vma']} {x['size']:6d}B "
                    f"fn={x['funcs_named']}/{x['funcs_named']+x['funcs_unnamed']} "
                    f"D={x['d_refs']:2d} ro={x['g_ro']:2d} td={x['unk_typedefs']:2d} unk={x['unk_fields']:3d} [{x['status']}]"
                )

    if args.write:
        out_p = os.path.join(DECOMP_DIR, "config", "naming_progress.json")
        json.dump(st, open(out_p, "w"), indent=2)
        print(f"\nWrote {out_p}")


if __name__ == "__main__":
    main()
