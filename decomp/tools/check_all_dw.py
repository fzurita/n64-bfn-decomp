#!/usr/bin/env python3
"""Fast checker across all 263 compiled .o files: reports exact size/rodata/reloc-masked dw diffs per function."""
import json
import os
import pathlib
import struct
import sys

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(DECOMP_DIR, "tools"))
import port_from_ijim as pfi


def main():
    rom = pathlib.Path(os.path.join(DECOMP_DIR, "..", "rom_orig.z64")).read_bytes()
    segs = json.load(open(os.path.join(DECOMP_DIR, "config", "segments.json")))["segments"]
    mp_end = int(segs["main_pre"]["vma"], 16) + segs["main_pre"]["size"]
    tu_map = json.load(open(os.path.join(DECOMP_DIR, "config", "tu_map.json")))["tus"]

    bad = 0
    for t in tu_map:
        obj = os.path.join(DECOMP_DIR, "build", "matching", t["id"] + ".o")
        if not os.path.exists(obj):
            print(f"MISSING_O: {t['id']}")
            bad += 1
            continue
        shdrs, by_name, syms, rels = pfi.parse_elf32_obj(obj)
        tb = by_name[t["section"]]["data"]
        ev, es = int(t["text_vma"], 16), t["text_size"]
        ro = by_name.get(".rodata", {}).get("sh_size", 0) or by_name.get(".rdata", {}).get("sh_size", 0)
        if len(tb) != es or ro != t.get("rodata_size", 0):
            print(f"SIZE_DIFF: {t['id']} text={len(tb)}/{es} ro={ro}/{t.get('rodata_size', 0)}")
            bad += 1
            continue
        sc = (segs["main_pre"] if ev < mp_end else segs["main_post"]) if t["section"] == ".main.text" else segs["ovl_text"]
        trom = sc["rom_off"] + (ev - int(sc["vma"], 16))
        ref = rom[trom : trom + es]
        masks = pfi.build_reloc_mask(len(tb), rels.get(t["section"], []))
        diffs = [
            i * 4
            for i, (a, b, m) in enumerate(
                zip(struct.unpack(f">{es // 4}I", ref), struct.unpack(f">{es // 4}I", tb), masks)
            )
            if (a & m) != (b & m)
        ]
        if diffs:
            fns = sorted(
                (s["value"], s["size"], s["name"])
                for s in syms
                if s["type"] == 2 and s["shndx"] > 0 and shdrs[s["shndx"]]["name"] == t["section"]
            )
            hit_fns = sorted({nm for val, sz, nm in fns for d in diffs if val <= d < val + sz})
            print(f"DW={len(diffs):3d} in {t['id']}: fns={hit_fns}")
            bad += 1
    if bad == 0:
        print(f"ALL {len(tu_map)} TUs: 0 diffs (100% exact match!)")
    else:
        print(f"Total mismatched TUs: {bad}")
        sys.exit(1)


if __name__ == "__main__":
    main()
