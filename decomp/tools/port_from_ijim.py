#!/usr/bin/env python3
"""port_from_ijim.py — Exact relocation-verified TU porter from n64-ijim-decomp to BFN64.

Compiles candidate TUs from n64-ijim-decomp using the exact authentic compiler profile,
locates exact relocation-masked byte matches (dw=0) in BFN64's retail ROM,
derives exact BFN symbol addresses from MIPS relocations, verifies .rodata byte-identity,
and optionally promotes verified TUs into config/tu_map.json + linker/symbol_addrs.ld.
"""
import argparse
import collections
import concurrent.futures
import json
import os
import re
import shutil
import struct
import subprocess
import sys

BFN_DECOMP = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IJIM_DECOMP = os.path.join(os.environ.get("IJIM_DECOMP_REPO", os.path.join(os.path.dirname(BFN_DECOMP), "..", "n64-ijim-decomp")), "decomp")
BFN_ROM = os.path.join(os.path.dirname(BFN_DECOMP), "rom_orig.z64")
TMP_OBJS = "/tmp/opencode/bfn_port_objs"

R_MIPS_NONE = 0
R_MIPS_32 = 2
R_MIPS_26 = 4
R_MIPS_HI16 = 5
R_MIPS_LO16 = 6


def s16(x):
    x &= 0xFFFF
    return x - 0x10000 if x & 0x8000 else x


def parse_ijim_makefile(prefixes):
    mk = open(os.path.join(IJIM_DECOMP, "Makefile")).read()
    pat = re.compile(
        r"^\$\(BUILD\)/matching/([^\s]+)\.o:\s+src/matching/([^\s]+\.c)\n"
        r"\t@mkdir -p \$\(dir \$@\)\n"
        r"\t\$\(CC_WRAP\)\s+--profile=([^\s]+)\s+-I include -I \.\s+--section=([^\s]+)\s+\$<\s+-o\s+\$@",
        re.M,
    )
    out = []
    for m in pat.finditer(mk):
        tu_id, rel_c, prof, sec = m.group(1), m.group(2), m.group(3), m.group(4)
        if not prefixes or any(tu_id.startswith(p) for p in prefixes):
            out.append({
                "id": tu_id,
                "ijim_src": os.path.join(IJIM_DECOMP, "src", "matching", rel_c),
                "rel_c": rel_c,
                "profile": prof,
                "section": sec,
            })
    return out


def parse_elf32_obj(path):
    """Parse MIPS32 big-endian relocatable .o file (pure stdlib)."""
    data = open(path, "rb").read()
    e_shoff, = struct.unpack_from(">I", data, 32)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from(">HHH", data, 46)

    shdrs = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        fields = struct.unpack_from(">IIIIIIIIII", data, off)
        shdrs.append({
            "idx": i,
            "sh_name": fields[0], "sh_type": fields[1], "sh_flags": fields[2],
            "sh_addr": fields[3], "sh_offset": fields[4], "sh_size": fields[5],
            "sh_link": fields[6], "sh_info": fields[7], "sh_addralign": fields[8],
            "sh_entsize": fields[9],
        })

    shstr_off = shdrs[e_shstrndx]["sh_offset"]
    def cstr(base, off):
        end = data.index(b"\x00", base + off)
        return data[base + off : end].decode("ascii", "replace")

    by_name = {}
    for sh in shdrs:
        sh["name"] = cstr(shstr_off, sh["sh_name"])
        sh["data"] = data[sh["sh_offset"] : sh["sh_offset"] + sh["sh_size"]] if sh["sh_type"] != 8 else b""
        by_name[sh["name"]] = sh

    # Parse symtab
    symtab = by_name[".symtab"]
    str_off = shdrs[symtab["sh_link"]]["sh_offset"]
    syms = []
    for pos in range(0, symtab["sh_size"], symtab["sh_entsize"]):
        st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from(">IIIBBH", symtab["data"], pos)
        st_bind = st_info >> 4
        st_type = st_info & 0xF
        name = cstr(str_off, st_name) if st_name else ""
        if st_type == 3 and st_shndx < len(shdrs):  # STT_SECTION
            name = shdrs[st_shndx]["name"]
        syms.append({
            "name": name, "value": st_value, "size": st_size,
            "bind": st_bind, "type": st_type, "shndx": st_shndx,
        })

    # Parse REL sections
    rels = {}
    for sh in shdrs:
        if sh["sh_type"] == 9:  # SHT_REL
            target_sec = shdrs[sh["sh_info"]]["name"]
            rlist = []
            for pos in range(0, sh["sh_size"], 8):
                r_offset, r_info = struct.unpack_from(">II", sh["data"], pos)
                rlist.append((r_offset, r_info >> 8, r_info & 0xFF))
            rels[target_sec] = rlist

    return shdrs, by_name, syms, rels


def build_reloc_mask(text_len, rlist):
    """Return list of bitmasks (1 bit = must match exactly, 0 = relocation field) per 32-bit word."""
    n = text_len // 4
    masks = [0xFFFFFFFF] * n
    for r_off, sym_idx, r_type in rlist:
        wi = r_off // 4
        if wi >= n:
            continue
        if r_type == R_MIPS_26:
            masks[wi] &= 0xFC000000
        elif r_type in (R_MIPS_HI16, R_MIPS_LO16):
            masks[wi] &= 0xFFFF0000
        elif r_type == R_MIPS_32:
            masks[wi] &= 0x00000000
    return masks


def find_text_match(rom, seg_rom0, seg_size, obj_bytes, masks):
    """Find all 4-byte-aligned positions in rom[seg_rom0 : seg_rom0+seg_size] matching obj_bytes under masks."""
    n_words = len(obj_bytes) // 4
    if n_words == 0:
        return []
    obj_words = struct.unpack_from(f">{n_words}I", obj_bytes, 0)
    # Trim trailing NOPs only? No: for exact TU placement, match full obj_words first!
    # Pick best anchor word (mask == 0xFFFFFFFF and non-zero, ideally non-common)
    anchor_idx = -1
    for i in range(n_words):
        if masks[i] == 0xFFFFFFFF and obj_words[i] not in (0, 0x03E00008):
            anchor_idx = i
            break
    if anchor_idx < 0:
        # Fallback: first non-zero masked word
        for i in range(n_words):
            if masks[i] != 0:
                anchor_idx = i
                break
    if anchor_idx < 0:
        return []

    seg_blob = rom[seg_rom0 : seg_rom0 + seg_size]
    seg_words = struct.unpack_from(f">{seg_size // 4}I", seg_blob, 0)
    seg_n = len(seg_words)

    hits = []
    if masks[anchor_idx] == 0xFFFFFFFF:
        needle = struct.pack(">I", obj_words[anchor_idx])
        pos = 0
        while True:
            idx = seg_blob.find(needle, pos)
            if idx < 0:
                break
            pos = idx + 4
            if (idx & 3) != 0:
                pos = (idx + 4) & ~3
                continue
            start_w = (idx // 4) - anchor_idx
            if start_w < 0 or start_w + n_words > seg_n:
                continue
            ok = True
            for j in range(n_words):
                if (seg_words[start_w + j] & masks[j]) != (obj_words[j] & masks[j]):
                    ok = False
                    break
            if ok:
                hits.append(start_w * 4)
    else:
        am = masks[anchor_idx]
        av = obj_words[anchor_idx] & am
        for start_w in range(seg_n - n_words + 1):
            if (seg_words[start_w + anchor_idx] & am) != av:
                continue
            ok = True
            for j in range(n_words):
                if (seg_words[start_w + j] & masks[j]) != (obj_words[j] & masks[j]):
                    ok = False
                    break
            if ok:
                hits.append(start_w * 4)
    return hits


def solve_relocs(bfn_rom, text_rom0, text_vma, obj_bytes, rlist, syms, text_sec_name):
    """Derive exact BFN VAs for every relocated symbol in .text using exact GNU ld MIPS ABI pairing.
    Returns (ok, sym_addrs_dict, sec_addrs_dict, error_msg).
    """
    sym_addrs = {}
    sec_addrs = {}
    pending_hi = collections.defaultdict(list)  # sym_idx -> list of (r_off, bfn_hi, obj_hi)
    orphan_lo = []  # (r_off, sym_idx, bfn_lo, obj_lo) checked in pass 2

    # Pass 1: R_MIPS_26, R_MIPS_32, and HI16->LO16 pairs in reloc-table order
    for r_off, sym_idx, r_type in rlist:
        sym = syms[sym_idx]
        bfn_w = struct.unpack_from(">I", bfn_rom, text_rom0 + r_off)[0]
        obj_w = struct.unpack_from(">I", obj_bytes, r_off)[0]
        pc = text_vma + r_off

        if r_type == R_MIPS_26:
            bfn_tgt = (pc & 0xF0000000) | ((bfn_w & 0x03FFFFFF) << 2)
            obj_add = (obj_w & 0x03FFFFFF) << 2
            val = (bfn_tgt - obj_add) & 0xFFFFFFFF
            if sym["type"] == 3:
                sec_name = sym["name"]
                if sec_name == text_sec_name:
                    if ((text_vma + obj_add) & 0x0FFFFFFF) != (bfn_tgt & 0x0FFFFFFF):
                        return False, {}, {}, f"local R_MIPS_26 mismatch at +{r_off:#x}"
                else:
                    if sec_name in sec_addrs and sec_addrs[sec_name] != val:
                        return False, {}, {}, f"sec {sec_name} conflict"
                    sec_addrs[sec_name] = val
            else:
                sname = sym["name"]
                if sym["shndx"] == 0:
                    if sname in sym_addrs and sym_addrs[sname] != val:
                        return False, {}, {}, f"sym {sname} conflict {sym_addrs[sname]:#x} vs {val:#x}"
                    sym_addrs[sname] = val
                else:
                    expect = (text_vma + sym["value"] + obj_add) & 0x0FFFFFFF
                    if (bfn_tgt & 0x0FFFFFFF) != expect:
                        return False, {}, {}, f"defined sym {sname} R_MIPS_26 mismatch"

        elif r_type == R_MIPS_HI16:
            pending_hi[sym_idx].append((r_off, bfn_w & 0xFFFF, obj_w & 0xFFFF))

        elif r_type == R_MIPS_LO16:
            bfn_lo = s16(bfn_w & 0xFFFF)
            obj_lo = s16(obj_w & 0xFFFF)
            his = pending_hi.get(sym_idx, [])
            if not his:
                orphan_lo.append((r_off, sym_idx, bfn_lo, obj_lo))
                continue
            for _, bfn_hi, obj_hi in his:
                bfn_val = ((bfn_hi << 16) + bfn_lo) & 0xFFFFFFFF
                obj_add = ((obj_hi << 16) + obj_lo) & 0xFFFFFFFF
                val = (bfn_val - obj_add) & 0xFFFFFFFF
                if sym["type"] == 3:
                    sec_name = sym["name"]
                    if sec_name in sec_addrs and sec_addrs[sec_name] != val:
                        return False, {}, {}, f"sec {sec_name} HI/LO conflict {sec_addrs[sec_name]:#x} vs {val:#x}"
                    sec_addrs[sec_name] = val
                elif sym["shndx"] == 0:
                    sname = sym["name"]
                    if sname in sym_addrs and sym_addrs[sname] != val:
                        return False, {}, {}, f"sym {sname} HI/LO conflict {sym_addrs[sname]:#x} vs {val:#x}"
                    sym_addrs[sname] = val
            pending_hi[sym_idx] = []

        elif r_type == R_MIPS_32:
            val = (bfn_w - obj_w) & 0xFFFFFFFF
            if sym["shndx"] == 0:
                sname = sym["name"]
                if sname in sym_addrs and sym_addrs[sname] != val:
                    return False, {}, {}, f"sym {sname} R_MIPS_32 conflict"
                sym_addrs[sname] = val

    for sym_idx, his in pending_hi.items():
        if his:
            return False, {}, {}, f"unpaired R_MIPS_HI16 for {syms[sym_idx]['name']}"

    # Pass 2: verify standalone LO16s (whose HI16 appeared later in GNU gas reloc-table order)
    for r_off, sym_idx, bfn_lo, obj_lo in orphan_lo:
        sym = syms[sym_idx]
        if sym["type"] == 3:
            base = sec_addrs.get(sym["name"])
        elif sym["shndx"] == 0:
            base = sym_addrs.get(sym["name"])
        else:
            base = text_vma + sym["value"]
        if base is None:
            return False, {}, {}, f"unresolved standalone R_MIPS_LO16 for {sym['name']} at +{r_off:#x}"
        expect_lo = s16((base + obj_lo) & 0xFFFF)
        if bfn_lo != expect_lo:
            return False, {}, {}, f"standalone LO16 mismatch for {sym['name']} at +{r_off:#x}: {bfn_lo:#x} vs {expect_lo:#x}"

    return True, sym_addrs, sec_addrs, ""


def compile_one(tu):
    out_o = os.path.join(TMP_OBJS, tu["id"] + ".o")
    os.makedirs(os.path.dirname(out_o), exist_ok=True)
    env = dict(os.environ)
    env["IJIM_TOOLCHAIN_DIR"] = os.path.join(os.path.dirname(BFN_DECOMP), ".toolchain")
    cmd = [
        sys.executable,
        os.path.join(BFN_DECOMP, "tools", "sn64_cc_wrap.py"),
        f"--profile={tu['profile']}",
        "-I", os.path.join(BFN_DECOMP, "include"),
        "-I", BFN_DECOMP,
        f"--section={tu['section']}",
        tu["ijim_src"],
        "-o", out_o,
    ]
    r = subprocess.run(cmd, env=env, capture_output=True, text=True)
    return tu, out_o, r.returncode, r.stderr


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("prefixes", nargs="*", help="TU prefixes e.g. libultra/ zlib/ musyx/ main/")
    ap.add_argument("--apply", action="store_true", help="Promote verified 0-diff TUs into decomp/")
    ap.add_argument("-j", "--jobs", type=int, default=3)
    args = ap.parse_args()

    tus = parse_ijim_makefile(args.prefixes)
    print(f"Candidate IJIM TUs matching {args.prefixes or ['ALL']}: {len(tus)}")

    rom = open(BFN_ROM, "rb").read()
    segs = json.load(open(os.path.join(BFN_DECOMP, "config", "segments.json")))["segments"]
    tu_map = json.load(open(os.path.join(BFN_DECOMP, "config", "tu_map.json")))
    already = {t["id"] for t in tu_map["tus"]}

    # Existing symbol_addrs.ld
    sym_ld_path = os.path.join(BFN_DECOMP, "linker", "symbol_addrs.ld")
    existing_syms = {}
    for line in open(sym_ld_path):
        m = re.match(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+)\s*;", line)
        if m:
            existing_syms[m.group(1)] = int(m.group(2), 16)

    # Compile in parallel
    os.makedirs(TMP_OBJS, exist_ok=True)
    compiled = []
    comp_fail = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as ex:
        for tu, out_o, rc, err in ex.map(compile_one, tus):
            if rc == 0:
                compiled.append((tu, out_o))
            else:
                comp_fail.append((tu["id"], err.strip().splitlines()[-1] if err.strip() else f"rc={rc}"))

    print(f"Compiled OK: {len(compiled)}, Compile failed: {len(comp_fail)}")
    for tid, e in comp_fail[:10]:
        print(f"  COMPILE_FAIL {tid}: {e}")

    # Segment lookup table for data/rodata checking
    mdata_vma = int(segs["main_data"]["vma"], 16)
    mdata_rom = segs["main_data"]["rom_off"]
    mdata_sz = segs["main_data"]["size"]
    odata_vma = int(segs["ovl_data"]["vma"], 16)
    odata_rom = segs["ovl_data"]["rom_off"]
    odata_sz = segs["ovl_data"]["size"]

    matched_results = []
    unmatched = []

    for tu, out_o in compiled:
        if tu["id"] in already:
            continue
        shdrs, by_name, syms, rels = parse_elf32_obj(out_o)
        sec_name = tu["section"]
        if sec_name not in by_name:
            unmatched.append((tu["id"], "no text section"))
            continue
        text_sec = by_name[sec_name]
        obj_text = text_sec["data"]
        text_rels = rels.get(sec_name, [])
        masks = build_reloc_mask(len(obj_text), text_rels)

        # Pick BFN target segment(s)
        if sec_name == ".main.text":
            search_segs = ["main_post"] if tu["id"].startswith("libultra/") else ["main_pre"]
        else:
            search_segs = ["ovl_text"]

        found = None
        for sname in search_segs:
            sc = segs[sname]
            hits = find_text_match(rom, sc["rom_off"], sc["size"], obj_text, masks)
            if len(hits) == 1:
                found = (sname, sc, hits[0])
                break
            elif len(hits) > 1:
                found = (sname, sc, hits)
                break

        if not found:
            unmatched.append((tu["id"], f"no exact dw=0 text match ({len(obj_text)} B)"))
            continue
        sname, sc, hit = found
        if isinstance(hit, list):
            unmatched.append((tu["id"], f"ambiguous ({len(hit)} hits)"))
            continue

        bfn_text_vma = int(sc["vma"], 16) + hit
        bfn_text_rom = sc["rom_off"] + hit

        ok, sym_addrs, sec_addrs, err = solve_relocs(
            rom, bfn_text_rom, bfn_text_vma, obj_text, text_rels, syms, sec_name
        )
        if not ok:
            unmatched.append((tu["id"], f"reloc solve err: {err}"))
            continue

        # Check .rodata / .rdata
        rodata_sec = None
        for rn in (".rodata", ".rdata"):
            if rn in by_name and by_name[rn]["sh_size"] > 0:
                rodata_sec = by_name[rn]
                break

        # Skip TUs that define their own .bss symbols (need explicit extern or BSS placement)
        bss_sec = by_name.get(".bss")
        if bss_sec and bss_sec["sh_size"] > 0:
            unmatched.append((tu["id"], f"has .bss ({bss_sec['sh_size']} B) - inspect manually"))
            continue

        # Check .data (non-zero initialized data)
        data_sec = by_name.get(".data")
        if data_sec and data_sec["sh_size"] > 0:
            unmatched.append((tu["id"], f"has .data ({data_sec['sh_size']} B) - inspect manually"))
            continue

        ro_vma = None
        ro_size = 0
        ro_seg = None
        if rodata_sec is not None:
            rn = rodata_sec["name"]
            ro_bytes = rodata_sec["data"]
            ro_size = len(ro_bytes)
            ro_rels = rels.get(rn, [])
            if rn in sec_addrs:
                ro_vma = sec_addrs[rn]
                # Locate ro_vma in main_data or ovl_data
                if mdata_vma <= ro_vma and ro_vma + ro_size <= mdata_vma + mdata_sz:
                    ro_rom = mdata_rom + (ro_vma - mdata_vma)
                    ro_seg = "main_data"
                elif odata_vma <= ro_vma and ro_vma + ro_size <= odata_vma + odata_sz:
                    ro_rom = odata_rom + (ro_vma - odata_vma)
                    ro_seg = "ovl_data"
                else:
                    unmatched.append((tu["id"], f"rodata VMA {ro_vma:#x} outside data segs"))
                    continue
                # Verify rodata bytes (masking R_MIPS_32 relocs in jump tables, verifying those point into text!)
                ro_masks = build_reloc_mask(ro_size, ro_rels) if (ro_size % 4 == 0) else None
                bfn_ro = rom[ro_rom : ro_rom + ro_size]
                if not ro_rels:
                    if bfn_ro != ro_bytes:
                        unmatched.append((tu["id"], f"rodata byte mismatch at {ro_vma:#x} ({ro_size} B)"))
                        continue
                else:
                    # Verify non-relocated words match and relocated R_MIPS_32 jump-table entries match
                    ro_ok = True
                    rel_offs = {r[0]: r for r in ro_rels}
                    for off in range(0, ro_size, 4):
                        bw = struct.unpack_from(">I", bfn_ro, off)[0]
                        ow = struct.unpack_from(">I", ro_bytes, off)[0]
                        if off in rel_offs:
                            _, sidx, rtype = rel_offs[off]
                            if rtype == R_MIPS_32:
                                rsym = syms[sidx]
                                if rsym["name"] == sec_name:
                                    if bw != (bfn_text_vma + ow):
                                        ro_ok = False; break
                                elif rsym["shndx"] == 0:
                                    sn = rsym["name"]
                                    v = (bw - ow) & 0xFFFFFFFF
                                    if sn in sym_addrs and sym_addrs[sn] != v:
                                        ro_ok = False; break
                                    sym_addrs[sn] = v
                            else:
                                ro_ok = False; break
                        else:
                            if bw != ow:
                                ro_ok = False; break
                    if not ro_ok:
                        unmatched.append((tu["id"], f"rodata/jtbl mismatch at {ro_vma:#x} ({ro_size} B)"))
                        continue
            else:
                unmatched.append((tu["id"], f"has {rn} ({ro_size} B) but not referenced via section reloc"))
                continue

        # Collect global defined symbols in this TU (to avoid putting them in symbol_addrs.ld)
        def_syms = {}
        for s in syms:
            if s["bind"] == 1 and s["shndx"] != 0 and s["name"]:
                if shdrs[s["shndx"]]["name"] == sec_name:
                    def_syms[s["name"]] = bfn_text_vma + s["value"]

        matched_results.append({
            "tu": tu,
            "text_vma": bfn_text_vma,
            "text_size": len(obj_text),
            "rodata_vma": ro_vma,
            "rodata_size": ro_size,
            "rodata_seg": ro_seg,
            "ext_syms": sym_addrs,
            "def_syms": def_syms,
        })

    print(f"\nExact dw=0 + rodata=0 TU matches: {len(matched_results)} / {len(compiled)}")
    for m in matched_results:
        ro_str = f" +rodata {m['rodata_vma']:#x}({m['rodata_size']}B)" if m["rodata_size"] else ""
        print(f"  MATCH {m['text_vma']:#010x} ({m['text_size']:5d} B){ro_str:28s}  {m['tu']['id']}  [{m['tu']['profile']}]")

    if unmatched:
        print(f"\nNot auto-matched ({len(unmatched)}):")
        for tid, reason in unmatched[:40]:
            print(f"  SKIP  {tid:45s}  {reason}")
        if len(unmatched) > 40:
            print(f"  ... and {len(unmatched) - 40} more")

    # Check cross-TU overlaps & symbol conflicts
    all_defs = {}
    all_exts = {}
    conflicts = set()

    # Check overlaps with existing tu_map
    used_spans = collections.defaultdict(list)
    for t in tu_map["tus"]:
        tv = int(t["text_vma"], 0)
        used_spans[t["section"]].append((tv, tv + int(t["text_size"]), t["id"]))
        if t.get("rodata_size", 0):
            rv = int(t["rodata_vma"], 0)
            used_spans[t.get("rodata_seg", "main_data")].append((rv, rv + int(t["rodata_size"]), t["id"]))

    safe_promote = []
    for m in matched_results:
        tid = m["tu"]["id"]
        sec = m["tu"]["section"]
        ts, te = m["text_vma"], m["text_vma"] + m["text_size"]
        ov = False
        for a, b, who in used_spans[sec]:
            if not (te <= a or ts >= b):
                print(f"  CONFLICT_OVERLAP {tid} text [{ts:#x}..{te:#x}) overlaps {who} [{a:#x}..{b:#x})")
                ov = True; break
        if not ov and m["rodata_size"]:
            rs, re_ = m["rodata_vma"], m["rodata_vma"] + m["rodata_size"]
            for a, b, who in used_spans[m["rodata_seg"]]:
                if not (re_ <= a or rs >= b):
                    print(f"  CONFLICT_RODATA_OVERLAP {tid} rodata [{rs:#x}..{re_:#x}) overlaps {who} [{a:#x}..{b:#x})")
                    ov = True; break
        if ov:
            continue

        # Symbol address consistency check
        sym_bad = False
        for sn, sv in list(m["def_syms"].items()) + list(m["ext_syms"].items()):
            prev = existing_syms.get(sn)
            if prev is None:
                prev = all_defs.get(sn)
            if prev is None:
                prev = all_exts.get(sn)
            if prev is not None and prev != sv:
                print(f"  CONFLICT_SYM {tid}: {sn} resolves to {sv:#x} vs previous {prev:#x}")
                sym_bad = True; break
        if sym_bad:
            continue

        # Accept!
        used_spans[sec].append((ts, te, tid))
        if m["rodata_size"]:
            used_spans[m["rodata_seg"]].append((m["rodata_vma"], m["rodata_vma"] + m["rodata_size"], tid))
        all_defs.update(m["def_syms"])
        all_exts.update(m["ext_syms"])
        safe_promote.append(m)

    print(f"\nConflict-free promotable TUs: {len(safe_promote)} (new defs={len(all_defs)}, ext refs={len(all_exts)})")

    if args.apply and safe_promote:
        for m in safe_promote:
            tu = m["tu"]
            dst_c = os.path.join(BFN_DECOMP, "src", "matching", tu["rel_c"])
            os.makedirs(os.path.dirname(dst_c), exist_ok=True)
            shutil.copy2(tu["ijim_src"], dst_c)
            entry = {
                "id": tu["id"],
                "src": f"src/matching/{tu['rel_c']}",
                "profile": tu["profile"],
                "section": tu["section"],
                "text_vma": f"0x{m['text_vma']:08x}",
                "text_size": m["text_size"],
            }
            if m["rodata_size"]:
                entry["rodata_vma"] = f"0x{m['rodata_vma']:08x}"
                entry["rodata_size"] = m["rodata_size"]
                entry["rodata_seg"] = m["rodata_seg"]
            tu_map["tus"].append(entry)

        # Write updated tu_map.json
        tu_map["tus"].sort(key=lambda t: (t["section"], int(t["text_vma"], 0)))
        with open(os.path.join(BFN_DECOMP, "config", "tu_map.json"), "w") as f:
            json.dump(tu_map, f, indent=1)

        # Merge symbol_addrs.ld: remove any symbol that is now defined by a matched TU, add new external refs
        # First collect ALL symbols defined by ALL promoted TUs (existing + new)
        merged_syms = dict(existing_syms)
        merged_syms.update(all_exts)
        for sn in all_defs:
            merged_syms.pop(sn, None)

        lines = [
            "/* BFN64 (NNAE, USA) — Global Symbol Addresses */",
            "/* Verified by exact MIPS relocation alignment against retail ROM */",
            "",
        ]
        for sn, sv in sorted(merged_syms.items(), key=lambda kv: (kv[1], kv[0])):
            lines.append(f"{sn} = 0x{sv:08X};")
        with open(sym_ld_path, "w") as f:
            f.write("\n".join(lines) + "\n")

        print(f"Promoted {len(safe_promote)} TUs! Updated config/tu_map.json and linker/symbol_addrs.ld ({len(merged_syms)} external symbols).")


if __name__ == "__main__":
    main()
