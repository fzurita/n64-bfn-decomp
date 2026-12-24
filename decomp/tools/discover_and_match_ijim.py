#!/usr/bin/env python3
"""discover_and_match_ijim.py — Discover all functions in BFN64 (NNAE, USA)
and cross-match them against all 2,439 matched C functions + symbols in n64-ijim-decomp!

Produces:
  - config/bfn_functions.json  (complete function table for main_pre, main_post, ovl_text)
  - config/ijim_matches.json   (exact & high-similarity matches to IJIM functions/TUs)
"""
import collections
import hashlib
import json
import os
import struct
import sys

BFN_ROM = "../rom_orig.z64"
IJIM_REPO = os.environ.get("IJIM_DECOMP_REPO", os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "..", "n64-ijim-decomp"))
IJIM_ELF = os.path.join(IJIM_REPO, "decomp", "build", "ijim_game.elf")
IJIM_SRC_ROOT = os.path.join(IJIM_REPO, "decomp", "src", "matching")


def mask_word(w):
    """Mask relocation-sensitive immediate/target bits while preserving opcode,
    registers, and non-relocated immediates for cross-ROM binary matching."""
    op = w >> 26
    if op in (2, 3):  # j / jal
        return w & 0xFC000000
    if op == 0x0F:  # lui
        imm = w & 0xFFFF
        # Mask segment-looking upper halves (0x40xx, 0x41xx, 0x80xx)
        if (imm >> 8) in (0x40, 0x41, 0x80):
            return w & 0xFFFF0000
        return w
    if op in (0x09, 0x0D, 0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2B, 0x31, 0x35, 0x39, 0x3D):
        # addiu / ori / loads / stores: keep $sp/$fp/small struct offsets, mask if base!=sp and offset looks like %lo?
        # Even simpler: keep a second "loose" mask that masks imm16 on non-$sp/$zero ops, and a "strict" mask that only masks j/jal/lui(seg).
        rs = (w >> 21) & 31
        if rs != 29 and rs != 0:
            # Could be %lo(sym) or struct offset; mask only in loose fingerprint
            return w
    return w


def loose_mask_word(w):
    op = w >> 26
    if op in (2, 3):
        return w & 0xFC000000
    if op == 0x0F:
        imm = w & 0xFFFF
        if (imm >> 8) in (0x40, 0x41, 0x80):
            return w & 0xFFFF0000
        return w
    if op in (0x09, 0x0D, 0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2B, 0x31, 0x35, 0x39, 0x3D):
        rs = (w >> 21) & 31
        if rs != 29 and rs != 0:
            return w & 0xFFFF0000
    return w


def op_only_word(w):
    """Opcode + funct only (ignores registers & immediates) for near-match discovery."""
    op = w >> 26
    if op == 0:
        return (op << 6) | (w & 0x3F)
    if op == 0x11:  # COP1
        fmt = (w >> 21) & 31
        return (op << 11) | (fmt << 6) | (w & 0x3F)
    return op << 6


def strip_trailing_nops(words):
    end = len(words)
    while end > 1 and words[end - 1] == 0:
        # Keep delay-slot NOP after jr $ra / j / b / eret
        prev = words[end - 2]
        if prev == 0x03E00008 or (prev >> 26) in (2, 4, 5, 6, 7) or prev == 0x42000018:
            break
        end -= 1
    return words[:end]


def fingerprint(words):
    w = strip_trailing_nops(words)
    loose = b"".join(struct.pack(">I", loose_mask_word(x)) for x in w)
    ops = b"".join(struct.pack(">H", op_only_word(x)) for x in w)
    return (
        len(w),
        hashlib.sha1(loose).hexdigest()[:16],
        hashlib.sha1(ops).hexdigest()[:16],
    )


def load_ijim_functions():
    """Extract every FUNC symbol and its machine words from IJIM ELF32 (pure stdlib)."""
    data = open(IJIM_ELF, "rb").read()
    e_shoff, = struct.unpack_from(">I", data, 32)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from(">HHH", data, 46)

    shdrs = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size, sh_link, sh_info, sh_addralign, sh_entsize = (
            struct.unpack_from(">IIIIIIIIII", data, off)
        )
        shdrs.append((sh_name, sh_type, sh_addr, sh_offset, sh_size, sh_link, sh_entsize))

    shstr_off = shdrs[e_shstrndx][3]
    def cstr(base, off):
        end = data.index(b"\x00", base + off)
        return data[base + off : end].decode("ascii", "replace")

    secs = {}
    symtab_idx = None
    for idx, sh in enumerate(shdrs):
        name = cstr(shstr_off, sh[0])
        if name in (".main.text", ".ovl.text"):
            secs[idx] = (name, sh[2], data[sh[3] : sh[3] + sh[4]])
        elif name == ".symtab":
            symtab_idx = idx

    _, _, _, sym_off, sym_size, strtab_idx, sym_entsize = shdrs[symtab_idx]
    str_off = shdrs[strtab_idx][3]

    cur_file = ""
    sym_entries = []
    for pos in range(sym_off, sym_off + sym_size, sym_entsize):
        st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from(">IIIBBH", data, pos)
        st_type = st_info & 0xF
        sname = cstr(str_off, st_name)
        if st_type == 4:  # STT_FILE
            cur_file = sname
            continue
        if st_type != 2:  # STT_FUNC
            continue
        if st_shndx not in secs:
            continue
        sec_name, sec_vma, sec_data = secs[st_shndx]
        off = st_value - sec_vma
        if off < 0 or off >= len(sec_data):
            continue
        sym_entries.append((sec_name, st_value, st_size, sname, cur_file, off, st_shndx))

    sym_entries.sort(key=lambda x: (x[0], x[1]))
    funcs = []
    for i, (sec_name, val, sz, name, src_file, off, shndx) in enumerate(sym_entries):
        _, sec_vma, sec_data = secs[shndx]
        if sz == 0:
            if i + 1 < len(sym_entries) and sym_entries[i + 1][0] == sec_name:
                sz = sym_entries[i + 1][1] - val
            else:
                sz = len(sec_data) - off
        if sz < 4 or off + sz > len(sec_data):
            continue
        words = list(struct.unpack_from(f">{sz // 4}I", sec_data, off))
        n_insns, h_loose, h_ops = fingerprint(words)
        funcs.append({
            "name": name,
            "section": sec_name,
            "vma": val,
            "size": sz,
            "n_insns": n_insns,
            "src_file": src_file,
            "h_loose": h_loose,
            "h_ops": h_ops,
            "words": words,
        })
    return funcs


def discover_bfn_functions(rom, seg_name, section, vma0, rom0, size):
    """Discover function starts & extents in a BFN text segment using:
      1. All JAL targets inside this segment (scanned across BOTH main_text and ovl_text)
      2. Function-start prologues (`addiu $sp, $sp, -N`)
      3. Pointer table references in `.main.data` & `.ovl.data`
      4. Post-epilogue starts right after `jr $ra; <delay>; [nop pad]`
    """
    vma_end = vma0 + size
    n_words = size // 4
    words = list(struct.unpack_from(f">{n_words}I", rom, rom0))

    starts = set()
    if seg_name in ("main_pre", "main_post", "ovl_text"):
        starts.add(vma0)

    # 1. Scan all text segments for JAL targets landing in [vma0, vma_end)
    scan_ranges = [
        (0x1000, 0x3B4C0, 0x40000000),   # main_pre
        (0x3F230, 0x4C2D0, 0x40000000),  # main_post
        (0x6F370, 0x1496A0, 0x41000000), # ovl_text
    ]
    seg_hi = vma0 & 0xF0000000
    for f0, f1, pc_hi in scan_ranges:
        for f in range(f0, f1, 4):
            w = struct.unpack_from(">I", rom, f)[0]
            if (w >> 26) == 3:  # jal
                # MIPS JAL uses upper 4 bits of PC (0x40000000 for both 0x40xxxxxx and 0x41xxxxxx!)
                t = pc_hi | ((w & 0x3FFFFFF) << 2)
                # Note: cross-segment calls (0x40 <-> 0x41) both share top 4 bits = 0x4!
                t = 0x40000000 | ((w & 0x3FFFFFF) << 2)
                if vma0 <= t < vma_end:
                    starts.add(t)

    # 2. Scan .main.data (0x4C2D0..0x6F370) and .ovl.data (0x1496A0..0x149720) for code pointers
    # Check if they look like function starts (not jump table mid-function labels: exclude if inside branch range?
    # Better: accept data pointers that point to a prologue OR follow a jr $ra+delay+nop boundary!)
    data_ptrs = set()
    for df0, df1 in [(0x4C2D0, 0x6F370), (0x1496A0, 0x149720)]:
        for f in range(df0, df1, 4):
            val = struct.unpack_from(">I", rom, f)[0]
            if vma0 <= val < vma_end and (val & 3) == 0:
                data_ptrs.add(val)

    # 3. Also detect `jr $ra` + delay + optional NOP padding boundaries
    after_epilogue = set()
    for i in range(n_words - 2):
        if words[i] == 0x03E00008:  # jr $ra
            # delay slot is i+1
            j = i + 2
            while j < n_words and words[j] == 0:
                j += 1
            if j < n_words:
                after_epilogue.add(vma0 + j * 4)

    # Add prologues (`addiu $sp, $sp, -N` with N multiple of 8, 8 <= N <= 0x2000)
    # Exclude instructions inside RSPBOOT / TLB boot area (main_pre < 0x40001150)
    min_auto = 0x40001150 if seg_name == "main_pre" else vma0
    for i in range(n_words):
        va = vma0 + i * 4
        if va < min_auto:
            continue
        w = words[i]
        if (w >> 16) == 0x27BD:
            imm = w & 0xFFFF
            if imm >= 0xE000 and ((0x10000 - imm) % 8 == 0):
                # Verify it's after a return/nop or is a known start (or preceded by jr/j/nop)
                if i == 0 or va in after_epilogue or words[i - 1] == 0 or (i >= 2 and words[i - 2] == 0x03E00008):
                    starts.add(va)

    # Add data_ptrs that land right after an epilogue (function pointers in vtables/callbacks, not switch cases!)
    for p in data_ptrs:
        if p >= min_auto and p in after_epilogue:
            starts.add(p)

    # For libultra (main_post), also split at 16-byte aligned starts right after 2+ NOPs or jr $ra + delay + nop
    if seg_name == "main_post":
        for va in after_epilogue:
            if (va & 0xF) == 0:
                starts.add(va)

    sorted_starts = sorted(starts)
    funcs = []
    for idx, s in enumerate(sorted_starts):
        e = sorted_starts[idx + 1] if idx + 1 < len(sorted_starts) else vma_end
        i0 = (s - vma0) // 4
        i1 = (e - vma0) // 4
        fw = words[i0:i1]
        n_insns, h_loose, h_ops = fingerprint(fw)
        funcs.append({
            "vma": s,
            "rom_off": rom0 + (s - vma0),
            "size": e - s,
            "section": section,
            "seg": seg_name,
            "n_insns": n_insns,
            "h_loose": h_loose,
            "h_ops": h_ops,
            "words": fw,
        })
    return funcs


def main():
    rom = open(BFN_ROM, "rb").read()
    segs = json.load(open("config/segments.json"))["segments"]

    print("Loading IJIM ELF functions...")
    ijim_funcs = load_ijim_functions()
    print(f"  Loaded {len(ijim_funcs)} IJIM functions")

    by_loose = collections.defaultdict(list)
    by_ops = collections.defaultdict(list)
    for jf in ijim_funcs:
        if jf["n_insns"] >= 4:
            by_loose[(jf["n_insns"], jf["h_loose"])].append(jf)
            by_ops[(jf["n_insns"], jf["h_ops"])].append(jf)

    all_bfn = []
    for seg_name in ("main_pre", "main_post", "ovl_text"):
        sc = segs[seg_name]
        vma0 = int(sc["vma"], 16)
        rom0 = sc["rom_off"]
        sz = sc["size"]
        bf = discover_bfn_functions(rom, seg_name, sc["section"], vma0, rom0, sz)
        print(f"Discovered {len(bf)} functions in {seg_name} ({sc['section']} {sc['vma']}, {sz:#x} B)")
        all_bfn.extend(bf)

    # Cross-match!
    exact_matches = []
    op_matches = []
    by_seg_exact = collections.Counter()
    by_seg_op = collections.Counter()
    by_src_file = collections.Counter()

    for bf in all_bfn:
        key_l = (bf["n_insns"], bf["h_loose"])
        key_o = (bf["n_insns"], bf["h_ops"])
        if key_l in by_loose:
            cands = by_loose[key_l]
            exact_matches.append({
                "bfn_vma": f"0x{bf['vma']:08x}",
                "bfn_rom_off": bf["rom_off"],
                "bfn_size": bf["size"],
                "bfn_seg": bf["seg"],
                "n_insns": bf["n_insns"],
                "match_kind": "exact_masked",
                "ijim_cands": [
                    {"name": c["name"], "vma": f"0x{c['vma']:08x}", "src_file": c["src_file"], "size": c["size"]}
                    for c in cands[:5]
                ],
            })
            by_seg_exact[bf["seg"]] += 1
            if len(cands) == 1:
                by_src_file[cands[0]["src_file"]] += 1
        elif bf["n_insns"] >= 8 and key_o in by_ops:
            cands = by_ops[key_o]
            op_matches.append({
                "bfn_vma": f"0x{bf['vma']:08x}",
                "bfn_rom_off": bf["rom_off"],
                "bfn_size": bf["size"],
                "bfn_seg": bf["seg"],
                "n_insns": bf["n_insns"],
                "match_kind": "exact_opcodes",
                "ijim_cands": [
                    {"name": c["name"], "vma": f"0x{c['vma']:08x}", "src_file": c["src_file"], "size": c["size"]}
                    for c in cands[:5]
                ],
            })
            by_seg_op[bf["seg"]] += 1

    print(f"\n=== CROSS-ROM MATCH SUMMARY (BFN vs IJIM) ===")
    print(f"Total BFN functions discovered: {len(all_bfn)}")
    print(f"  EXACT masked-instruction matches (>=4 insns): {len(exact_matches)}  by seg: {dict(by_seg_exact)}")
    print(f"  EXACT opcode-sequence matches    (>=8 insns): {len(op_matches)}  by seg: {dict(by_seg_op)}")
    print(f"  Total immediate IJIM matches: {len(exact_matches) + len(op_matches)}")
    print("\nTop IJIM source files with unique exact matches in BFN:")
    for sf, cnt in by_src_file.most_common(40):
        print(f"  {cnt:3d}  {sf}")

    # Save stripped tables (no raw words)
    bfn_out = [
        {k: v for k, v in bf.items() if k != "words"}
        for bf in all_bfn
    ]
    with open("config/bfn_functions.json", "w") as f:
        json.dump(bfn_out, f, indent=1)
    with open("config/ijim_matches.json", "w") as f:
        json.dump({"exact_masked": exact_matches, "exact_opcodes": op_matches}, f, indent=1)
    print("\nWrote config/bfn_functions.json and config/ijim_matches.json")


if __name__ == "__main__":
    main()
