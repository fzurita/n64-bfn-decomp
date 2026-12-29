#!/usr/bin/env python3
"""exact_dw.py — Exact reloc-masked comparator (CLI + fast in-process library).

Usage:
  exact_dw.py <vma_hex> <size> <cand.c> [--dis] [--aligned] [--profile=P]
              [--sec=.ovl.text|.main.text] [--rodata-vma=0x...] [--strict]
"""
import difflib
import os
import pathlib
import struct
import subprocess
import sys
import tempfile

DECOMP = pathlib.Path(__file__).resolve().parents[2] / "decomp"
TOOLS_DIR = DECOMP / "tools"
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

import port_from_ijim as pfi
import sn64_cc_wrap as scw

_SEG_CACHE = {}


def _load_seg(sec_name):
    if sec_name not in _SEG_CACHE:
        if sec_name == ".main.text":
            _SEG_CACHE[sec_name] = ((DECOMP / "build" / "main_seg.bin").read_bytes(), 0x40000400)
        else:
            _SEG_CACHE[sec_name] = ((DECOMP / "build" / "ovl_seg.bin").read_bytes(), 0x41000000)
    return _SEG_CACHE[sec_name]


def _load_main_seg():
    return _load_seg(".main.text")


def mask_mips_regs(w):
    """Mask out register operand fields while preserving opcode, funct, fmt, shamt, and imm."""
    op = (w >> 26) & 0x3F
    if op == 0:
        # SPECIAL: mask rs (25:21), rt (20:16), rd (15:11); keep shamt (10:6) & funct (5:0)
        return w & 0xFC0007FF
    if op == 1:
        # REGIMM: rt is sub-opcode; mask rs (25:21); keep rt & imm
        return w & 0xFC1FFFFF
    if op in (2, 3):
        # J / JAL: target is already masked by reloc mask
        return w & 0xFC000000
    if op == 0x11:
        fmt = (w >> 21) & 0x1F
        if fmt == 8:
            # BC1F / BC1T / BC1FL / BC1TL
            return w
        if fmt in (0, 2, 4, 6):
            # MFC1 / CFC1 / MTC1 / CTC1: mask rt (20:16) & fs (15:11)
            return w & 0xFFE007FF
        # FP arithmetic / cmp / mov / cvt: mask ft, fs, fd (20:6); keep op, fmt, funct
        return w & 0xFFE0003F
    # I-type (loads/stores/ALU-imm/branches): mask rs (25:21) & rt (20:16); keep op & imm
    return w & 0xFC00FFFF


def eval_candidate(
    vma,
    size,
    c_path,
    o_path=None,
    profile="gcc2951_w32_o2_4300_asn64",
    sec=".ovl.text",
    rodata_vma=None,
    rodata_size=None,
    compute_aligned=False,
    check_hygiene=False,
):
    """Compile c_path in-process and compute exact/op/aligned diffs against retail."""
    c_path = os.path.abspath(c_path)
    if o_path is None:
        o_path = c_path[:-2] + ".o" if c_path.endswith(".c") else c_path + ".o"

    ok, err = scw.compile_c_with_profile(
        c_path,
        o_path,
        profile=profile,
        include_dirs=[str(DECOMP / "include")],
    )
    if not ok:
        return {"ok": False, "error": err}

    seg_bytes, seg_base = _load_seg(sec)
    ref_bytes = seg_bytes[vma - seg_base : vma - seg_base + size]
    ref = struct.unpack(f">{size // 4}I", ref_bytes)

    shdrs, secs, syms, relocs = pfi.parse_elf32_obj(o_path)
    tname = ".text" if ".text" in secs else sec
    if tname not in secs:
        return {"ok": False, "error": f"missing text section {tname}"}
    text = secs[tname]["data"]
    mask = pfi.build_reloc_mask(len(text), relocs.get(tname, []))
    n = len(text) // 4
    cw = struct.unpack(f">{n}I", text)

    m = min(n, len(ref))
    diffs = [i for i in range(m) if (ref[i] & mask[i]) != (cw[i] & mask[i])]
    op_diffs = [
        i
        for i in range(m)
        if (mask_mips_regs(ref[i]) & mask[i]) != (mask_mips_regs(cw[i]) & mask[i])
    ]
    size_diff = abs(len(text) - size)
    exact_dw = len(diffs) + abs(n - len(ref))
    op_dw = len(op_diffs) + abs(n - len(ref))

    aligned_dw = exact_dw
    aligned_op_dw = op_dw
    if compute_aligned and (exact_dw > 0):
        # Mask ref words at aligned indices using candidate reloc mask only where equal;
        # for sequence alignment, canonicalize reloc-bearing words (J/JAL/HI16/LO16).
        def _canon(words, masks=None):
            out = []
            for idx, w in enumerate(words):
                if masks is not None:
                    out.append(w & masks[idx])
                else:
                    op = (w >> 26) & 0x3F
                    if op in (2, 3):
                        out.append(w & 0xFC000000)
                    elif op == 0x0F:  # lui (frequently reloc HI16)
                        out.append(w & 0xFFFF0000)
                    else:
                        out.append(w)
            return out

        # Symmetric canonicalizer for LCS alignment ONLY (exact_dw always uses exact ELF relocs).
        # Masks J/JAL targets, lui immediates, and likely LO16 reloc immediates (|s16(imm)| > 0x400)
        # while keeping stack spill offsets and struct field offsets exact.
        def _sym_canon(w, rel_mask=0xFFFFFFFF):
            w = w & rel_mask
            op = (w >> 26) & 0x3F
            if op in (2, 3):
                return w & 0xFC000000
            if op == 0x0F:
                return w & 0xFFFF0000
            if op in (9, 32, 33, 35, 36, 37, 40, 41, 43, 49, 57):
                imm = w & 0xFFFF
                simm = imm - 0x10000 if imm >= 0x8000 else imm
                if abs(simm) > 0x400 or (rel_mask & 0xFFFF) == 0:
                    return w & 0xFFFF0000
            return w

        ref_c = [_sym_canon(w) for w in ref]
        cw_c = [_sym_canon(w, mask[i]) for i, w in enumerate(cw)]
        sm = difflib.SequenceMatcher(None, ref_c, cw_c, autojunk=False)
        matched = sum(b.size for b in sm.get_matching_blocks())
        exact_hits = m - len(diffs)
        aligned_dw = min(exact_dw, max(len(ref), n) - max(matched, exact_hits))

        ref_op = [mask_mips_regs(_sym_canon(w)) for w in ref]
        cw_op = [mask_mips_regs(_sym_canon(w, mask[i])) for i, w in enumerate(cw)]
        sm_op = difflib.SequenceMatcher(None, ref_op, cw_op, autojunk=False)
        matched_op = sum(b.size for b in sm_op.get_matching_blocks())
        op_hits = m - len(op_diffs)
        aligned_op_dw = min(op_dw, max(len(ref), n) - max(matched_op, op_hits))

    ro = secs.get(".rodata", {}).get("data", b"")
    rodata_ok = True
    if rodata_size is not None and len(ro) != rodata_size:
        rodata_ok = False
    if rodata_vma is not None:
        main_bytes, main_base = _load_main_seg()
        ref_ro = main_bytes[rodata_vma - main_base : rodata_vma - main_base + len(ro)]
        # Mask R_MIPS_32 relocs in .rodata (e.g. jump tables)
        ro_relocs = relocs.get(".rodata", [])
        if ro_relocs:
            ro_mask = pfi.build_reloc_mask(len(ro), ro_relocs)
            rn = len(ro) // 4
            rw_ref = struct.unpack(f">{rn}I", ref_ro)
            rw_cand = struct.unpack(f">{rn}I", ro)
            rodata_ok = rodata_ok and all((a & mk) == (b & mk) for a, b, mk in zip(rw_ref, rw_cand, ro_mask))
        else:
            rodata_ok = rodata_ok and (ro == ref_ro)

    hygiene_ok = None
    if check_hygiene:
        rh = subprocess.run(
            ["python3", str(TOOLS_DIR / "asm_hygiene_check.py"), "--strict", c_path],
            capture_output=True,
            text=True,
        )
        hygiene_ok = (rh.returncode == 0)

    return {
        "ok": True,
        "size": len(text),
        "target_size": size,
        "size_diff": size_diff,
        "dw": exact_dw,
        "op_dw": op_dw,
        "aligned_dw": aligned_dw,
        "aligned_op_dw": aligned_op_dw,
        "diffs": diffs,
        "rodata_len": len(ro),
        "rodata_ok": rodata_ok,
        "hygiene_ok": hygiene_ok,
        "ref_bytes": ref_bytes,
        "text_bytes": text,
    }


def _print_dis(ref_bytes, text_bytes, diffs):
    od = [
        "env",
        f"LD_LIBRARY_PATH={DECOMP.parent / '.toolchain' / 'binutils' / 'usr' / 'lib' / 'x86_64-linux-gnu'}",
        str(DECOMP.parent / ".toolchain" / "binutils" / "usr" / "bin" / "mips-linux-gnu-objdump"),
        "-D",
        "-b",
        "binary",
        "-m",
        "mips:4300",
        "-EB",
    ]
    diff_set = set(diffs)
    with tempfile.TemporaryDirectory(prefix="exact_dw_") as td:
        tmp_ref = os.path.join(td, "ref.bin")
        tmp_cand = os.path.join(td, "cand.bin")
        pathlib.Path(tmp_ref).write_bytes(ref_bytes)
        pathlib.Path(tmp_cand).write_bytes(text_bytes)
        a = [
            l.split("\t", 2)[-1]
            for l in subprocess.run(od + [tmp_ref], capture_output=True, text=True).stdout.splitlines()
            if ":\t" in l
        ]
        b = [
            l.split("\t", 2)[-1]
            for l in subprocess.run(od + [tmp_cand], capture_output=True, text=True).stdout.splitlines()
            if ":\t" in l
        ]
    for i in range(max(len(a), len(b))):
        x = a[i] if i < len(a) else ""
        y = b[i] if i < len(b) else ""
        mark = "*" if i in diff_set else " "
        print(f"{mark}{i*4:04x}  {x:<34} | {y}")


def main():
    args = sys.argv[1:]
    if len(args) < 3:
        print(__doc__.strip())
        sys.exit(2)
    pos = [a for a in args if not a.startswith("--")]
    flags = [a for a in args if a.startswith("--")]
    vma = int(pos[0], 16)
    size = int(pos[1])
    c_path = pos[2]

    dis = "--dis" in flags
    aligned = "--aligned" in flags
    strict = "--strict" in flags
    profile = "gcc2951_w32_o2_4300_asn64"
    sec = ".ovl.text"
    rodata_vma = None
    for f in flags:
        if f.startswith("--profile="):
            profile = f.split("=", 1)[1]
        elif f.startswith("--sec="):
            sec = f.split("=", 1)[1]
        elif f.startswith("--rodata-vma="):
            rodata_vma = int(f.split("=", 1)[1], 16)

    res = eval_candidate(
        vma,
        size,
        c_path,
        profile=profile,
        sec=sec,
        rodata_vma=rodata_vma,
        compute_aligned=aligned,
        check_hygiene=strict,
    )
    if not res["ok"]:
        print("COMPILE ERR", res["error"][-800:])
        sys.exit(1)

    extra = ""
    if aligned:
        extra += f" op_dw={res['op_dw']} aligned_dw={res['aligned_dw']} aligned_op_dw={res['aligned_op_dw']}"
    if rodata_vma is not None:
        extra += f" ro_ok={res['rodata_ok']}"
    if strict:
        extra += f" hygiene={'PASS' if res['hygiene_ok'] else 'FAIL'}"
    print(
        f"size={res['size']} (target {res['target_size']}) rodata={res['rodata_len']} "
        f"dw={res['dw']} at {[hex(i * 4) for i in res['diffs'][:12]]}{extra}"
    )
    if dis:
        _print_dis(res["ref_bytes"], res["text_bytes"], res["diffs"])


if __name__ == "__main__":
    main()
