#!/usr/bin/env python3
"""promote_tus.py — Compile, verify (dw=0 + rodata=0), resolve symbols, and promote
local `src/matching/<tu_id>.c` files into config/tu_map.json + linker/symbol_addrs.ld.

Usage:
  python3 tools/promote_tus.py [--apply] [--profile=...] [--section=...] <tu_id> [<tu_id> ...]
"""
import argparse
import collections
import json
import os
import re
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import port_from_ijim as p

BFN_DECOMP = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BFN_ROM = os.path.join(os.path.dirname(BFN_DECOMP), "rom_orig.z64")
TMP_DIR = "/tmp/opencode/bfn_promote"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("tu_ids", nargs="+", help="TU IDs relative to src/matching/ without .c")
    ap.add_argument("--profile", default="gcc2951_w32_o2_r4k_asn64")
    ap.add_argument("--section", default=".main.text")
    ap.add_argument("--vma", default=None, help="Optional explicit hex VMA to disambiguate duplicate ROM hits")
    ap.add_argument("--apply", action="store_true")
    args = ap.parse_args()

    rom = open(BFN_ROM, "rb").read()
    segs = json.load(open(os.path.join(BFN_DECOMP, "config", "segments.json")))["segments"]
    tu_map_path = os.path.join(BFN_DECOMP, "config", "tu_map.json")
    tu_map = json.load(open(tu_map_path))
    already = {t["id"] for t in tu_map["tus"]}

    sym_ld_path = os.path.join(BFN_DECOMP, "linker", "symbol_addrs.ld")
    existing_syms = {}
    for line in open(sym_ld_path):
        m = re.match(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+)\s*;", line)
        if m:
            existing_syms[m.group(1)] = int(m.group(2), 16)

    # All symbols currently defined by promoted TUs (from bfn_game.elf or build/matching/*.o)
    all_defs = {}
    for t in tu_map["tus"]:
        obj = os.path.join(BFN_DECOMP, "build", "matching", t["id"] + ".o")
        if os.path.exists(obj):
            shdrs, by_name, syms, _ = p.parse_elf32_obj(obj)
            tvma = int(t["text_vma"], 0)
            for s in syms:
                if s["bind"] == 1 and s["shndx"] != 0 and s["name"]:
                    sn = shdrs[s["shndx"]]["name"]
                    if sn == t["section"]:
                        all_defs[s["name"]] = tvma + s["value"]
                    elif sn in (".rodata", ".rdata") and t.get("rodata_vma"):
                        all_defs[s["name"]] = int(t["rodata_vma"], 0) + s["value"]
                    elif sn == ".data" and t.get("data_vma"):
                        all_defs[s["name"]] = int(t["data_vma"], 0) + s["value"]
                    elif sn == ".bss" and t.get("bss_vma"):
                        all_defs[s["name"]] = int(t["bss_vma"], 0) + s["value"]

    env = dict(os.environ)
    env["IJIM_TOOLCHAIN_DIR"] = os.path.join(os.path.dirname(BFN_DECOMP), ".toolchain")
    os.makedirs(TMP_DIR, exist_ok=True)

    mdata_vma = int(segs["main_data"]["vma"], 16)
    mdata_rom = segs["main_data"]["rom_off"]
    mdata_sz = segs["main_data"]["size"]
    odata_vma = int(segs["ovl_data"]["vma"], 16)
    odata_rom = segs["ovl_data"]["rom_off"]
    odata_sz = segs["ovl_data"]["size"]

    promoted = []
    new_exts = {}
    new_defs = {}

    for tid in args.tu_ids:
        if tid in already:
            print(f"SKIP {tid}: already in tu_map.json")
            continue
        src_c = os.path.join(BFN_DECOMP, "src", "matching", tid + ".c")
        out_o = os.path.join(TMP_DIR, tid.replace("/", "_") + ".o")
        cmd = [
            sys.executable, os.path.join(BFN_DECOMP, "tools", "sn64_cc_wrap.py"),
            f"--profile={args.profile}",
            "-I", os.path.join(BFN_DECOMP, "include"),
            "-I", BFN_DECOMP,
            f"--section={args.section}",
            src_c, "-o", out_o,
        ]
        r = subprocess.run(cmd, env=env, capture_output=True, text=True)
        if r.returncode != 0:
            print(f"COMPILE_FAIL {tid}:\n{r.stderr}")
            continue

        shdrs, by_name, syms, rels = p.parse_elf32_obj(out_o)
        tb = by_name[args.section]["data"]
        rlist = rels.get(args.section, [])
        masks = p.build_reloc_mask(len(tb), rlist)

        search_segs = ["main_pre", "main_post"] if args.section == ".main.text" else ["ovl_text"]
        found = None
        for sname in search_segs:
            sc = segs[sname]
            hits = p.find_text_match(rom, sc["rom_off"], sc["size"], tb, masks)
            if hits:
                found = (sname, sc, hits)
                break
        if not found:
            print(f"NO_MATCH {tid} ({len(tb)} B)")
            continue
        sname, sc, hits = found
        seg_vma = int(sc["vma"], 16)
        if len(hits) != 1:
            target_vma = None
            if args.vma is not None:
                target_vma = int(args.vma, 0)
            else:
                m_vma = re.search(r"_([0-9a-fA-F]{8})$", tid)
                if m_vma:
                    target_vma = int(m_vma.group(1), 16)
            if target_vma is not None and (target_vma - seg_vma) in hits:
                hits = [target_vma - seg_vma]
            else:
                print(f"AMBIGUOUS {tid}: {len(hits)} hits {[hex(seg_vma+h) for h in hits[:5]]}")
                continue

        tvma = seg_vma + hits[0]
        trom = sc["rom_off"] + hits[0]
        ok, sym_addrs, sec_addrs, err = p.solve_relocs(rom, trom, tvma, tb, rlist, syms, args.section)
        if not ok:
            print(f"RELOC_ERR {tid} @ {tvma:#x}: {err}")
            continue

        ro_vma = None; ro_size = 0; ro_seg = None
        for rn in (".rodata", ".rdata"):
            if rn in by_name and by_name[rn]["sh_size"] > 0:
                ro_bytes = by_name[rn]["data"]
                ro_size = len(ro_bytes)
                ro_vma = sec_addrs.get(rn)
                if ro_vma is None:
                    print(f"RODATA_UNREF {tid}: {rn} ({ro_size} B)")
                    ro_size = -1; break
                if mdata_vma <= ro_vma and ro_vma + ro_size <= mdata_vma + mdata_sz:
                    ro_rom = mdata_rom + (ro_vma - mdata_vma); ro_seg = "main_data"
                elif odata_vma <= ro_vma and ro_vma + ro_size <= odata_vma + odata_sz:
                    ro_rom = odata_rom + (ro_vma - odata_vma); ro_seg = "ovl_data"
                else:
                    print(f"RODATA_OOB {tid}: {ro_vma:#x}")
                    ro_size = -1; break
                # Verify rodata
                ro_rels = rels.get(rn, [])
                bfn_ro = rom[ro_rom : ro_rom + ro_size]
                if not ro_rels:
                    if bfn_ro != ro_bytes:
                        print(f"RODATA_DIFF {tid} @ {ro_vma:#x} ({ro_size} B)")
                        ro_size = -1; break
                else:
                    rel_offs = {r[0]: r for r in ro_rels}
                    ro_ok = True
                    for off in range(0, ro_size, 4):
                        bw = struct.unpack_from(">I", bfn_ro, off)[0]
                        ow = struct.unpack_from(">I", ro_bytes, off)[0]
                        if off in rel_offs:
                            _, sidx, rtype = rel_offs[off]
                            if rtype == 2 and syms[sidx]["name"] == args.section:
                                if bw != (tvma + ow): ro_ok = False; break
                            elif rtype == 2 and syms[sidx]["shndx"] != 0 and shdrs[syms[sidx]["shndx"]]["name"] == rn:
                                if bw != ((ro_vma + syms[sidx]["value"] + ow) & 0xFFFFFFFF): ro_ok = False; break
                            elif rtype == 2 and syms[sidx]["shndx"] == 0:
                                sym_addrs[syms[sidx]["name"]] = (bw - ow) & 0xFFFFFFFF
                            else:
                                ro_ok = False; break
                        elif bw != ow:
                            ro_ok = False; break
                    if not ro_ok:
                        print(f"RODATA_JTBL_DIFF {tid} @ {ro_vma:#x}")
                        ro_size = -1; break
        if ro_size < 0:
            continue

        # Collect defs
        tu_defs = {}
        for s in syms:
            if s["bind"] == 1 and s["shndx"] != 0 and s["name"]:
                if shdrs[s["shndx"]]["name"] == args.section:
                    tu_defs[s["name"]] = tvma + s["value"]

        # Check conflicts
        bad = False
        for sn, sv in list(tu_defs.items()) + list(sym_addrs.items()):
            prev = all_defs.get(sn)
            if prev is None: prev = existing_syms.get(sn)
            if prev is None: prev = new_defs.get(sn)
            if prev is None: prev = new_exts.get(sn)
            if prev is not None and prev != sv:
                print(f"SYM_CONFLICT {tid}: {sn} {sv:#x} vs prev {prev:#x}")
                bad = True; break
        if bad:
            continue

        new_defs.update(tu_defs)
        new_exts.update(sym_addrs)
        entry = {
            "id": tid,
            "src": f"src/matching/{tid}.c",
            "profile": args.profile,
            "section": args.section,
            "text_vma": f"0x{tvma:08x}",
            "text_size": len(tb),
        }
        if ro_size > 0:
            entry["rodata_vma"] = f"0x{ro_vma:08x}"
            entry["rodata_size"] = ro_size
            entry["rodata_seg"] = ro_seg
        promoted.append(entry)
        ro_s = f" +rodata {ro_vma:#x}({ro_size}B)" if ro_size else ""
        print(f"MATCH {tvma:#010x} ({len(tb):5d} B){ro_s}  {tid}  (defs={len(tu_defs)}, ext={len(sym_addrs)})")

    if args.apply and promoted:
        tu_map["tus"].extend(promoted)
        tu_map["tus"].sort(key=lambda t: (t["section"], int(t["text_vma"], 0)))
        json.dump(tu_map, open(tu_map_path, "w"), indent=1)

        merged = dict(existing_syms)
        merged.update(new_exts)
        for sn in list(all_defs.keys()) + list(new_defs.keys()):
            merged.pop(sn, None)
        lines = [
            "/* BFN64 (NNAE, USA) — Global Symbol Addresses */",
            "/* Verified by exact MIPS relocation alignment against retail ROM */",
            "",
        ]
        for sn, sv in sorted(merged.items(), key=lambda kv: (kv[1], kv[0])):
            lines.append(f"{sn} = 0x{sv:08X};")
        open(sym_ld_path, "w").write("\n".join(lines) + "\n")
        print(f"\nPromoted {len(promoted)} TUs! Total TUs: {len(tu_map['tus'])}, ext syms: {len(merged)}")


if __name__ == "__main__":
    main()
