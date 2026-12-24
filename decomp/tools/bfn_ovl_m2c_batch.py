#!/usr/bin/env python3
"""bfn_ovl_m2c_batch.py — Two-stage CSE-Symbolized m2c Batch Synthesizer + Harvester for BFN.

Stage 1 (`--prep`, run under ~/opt/rabbitizer-venv/bin/python3):
  - Reads retail ROM + config/bfn_functions.json + linker/symbol_addrs.ld + build/bfn_game.map
  - Emits CSE-paired ABI-register `.s` files (`lui` base tracked across basic blocks)
  - Emits self-contained `.rodata` `jtbl_*` switch jump tables and RO float/double constants
  - Infers ROM global scalar types, global pointer structs, and O32 ABI signatures -> globals_ctx*.c

Stage 2 (`--decompile`, run under your m2c Python venv):
  - Imports `m2c` in-process across <= 3 workers
  - Runs m2c baseline + `--stack-structs --globals used` + `--synth-structs` (+ `--void` when proven)
  - Saves `m2c_synthesized.json`

Stage 3 (`--harvest`, run under ~/opt/rabbitizer-venv/bin/python3):
  - Converts each synthesized function into clean standalone C variants
  - Compiles with `gcc2951_w32_o2_r4k_asn64` (or `kmc_o3_asn64` for >= 0x410d8250)
  - Scores relocation-masked `.text` & `.rodata` against retail `../rom_orig.z64`
  - Banks `dw=0` exact matches in `<out_dir>/matched/*.c` + `exact_matches.json`
  - Saves `near_misses.json` sorted by diff_words (`dw`) for `bfn_micro_permuter.py`
"""
import argparse
import bisect
import concurrent.futures
import contextlib
import io
import json
import os
import re
import signal
import struct
import sys
import tempfile
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
BFN_DECOMP = os.path.dirname(HERE)
if HERE not in sys.path:
    sys.path.insert(0, HERE)

from bfn_symdb import (
    BFN_ROM,
    BFNSymDB,
    MAIN_DATA_END,
    MAIN_DATA_START,
    MAIN_RSP_END,
    MAIN_RSP_START,
    MAIN_TEXT_END,
    MAIN_VMA_END,
    MAIN_VMA_START,
    OVL_DATA_START,
    OVL_TEXT_END,
    OVL_VMA_END,
    OVL_VMA_START,
    infer_all_abi_signatures,
    infer_global_types_from_rom,
    insn_gpr_effects,
    to_canonical_vma,
    vma_to_foff,
)

GPR_ABI = [
    "$zero", "$at", "$v0", "$v1", "$a0", "$a1", "$a2", "$a3",
    "$t0", "$t1", "$t2", "$t3", "$t4", "$t5", "$t6", "$t7",
    "$s0", "$s1", "$s2", "$s3", "$s4", "$s5", "$s6", "$s7",
    "$t8", "$t9", "$k0", "$k1", "$gp", "$sp", "$fp", "$ra",
]

SIGNED_LO_OPS = {
    0x09: ("addiu", "imm"),
    0x20: ("lb",    "mem_gpr"),
    0x21: ("lh",    "mem_gpr"),
    0x22: ("lwl",   "mem_gpr"),
    0x23: ("lw",    "mem_gpr"),
    0x24: ("lbu",   "mem_gpr"),
    0x25: ("lhu",   "mem_gpr"),
    0x26: ("lwr",   "mem_gpr"),
    0x28: ("sb",    "mem_gpr"),
    0x29: ("sh",    "mem_gpr"),
    0x2A: ("swl",   "mem_gpr"),
    0x2B: ("sw",    "mem_gpr"),
    0x2E: ("swr",   "mem_gpr"),
    0x31: ("lwc1",  "mem_fpr"),
    0x35: ("ldc1",  "mem_fpr"),
    0x39: ("swc1",  "mem_fpr"),
    0x3D: ("sdc1",  "mem_fpr"),
}

C_KEYWORDS = frozenset({
    "auto", "break", "case", "char", "const", "continue", "default", "do", "double",
    "else", "enum", "extern", "float", "for", "goto", "if", "inline", "int", "long",
    "register", "return", "short", "signed", "sizeof", "static", "struct", "switch",
    "typedef", "union", "unsigned", "void", "volatile", "while",
    "u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "f32", "f64",
})

COMMON_TYPEDEFS = (
    "typedef unsigned char u8;",
    "typedef signed char s8;",
    "typedef unsigned short u16;",
    "typedef short s16;",
    "typedef unsigned int u32;",
    "typedef int s32;",
    "typedef unsigned long long u64;",
    "typedef long long s64;",
    "typedef float f32;",
    "typedef double f64;",
    "#ifndef NULL",
    "#define NULL ((void *)0)",
    "#endif",
)

IDENT_RE = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\b")
M2C_BANNED_RE = re.compile(r"\b(M2C_\w+|__asm__|asm\s*\(|_unk\w*)\b")


def _compute_written_vmas(rom: bytes, code_ranges) -> set:
    written = set()
    store_ops = {0x28, 0x29, 0x2A, 0x2B, 0x2E, 0x39, 0x3D}
    for cs, ce in code_ranges:
        reg_hi = {}
        for v in range(cs, ce, 4):
            fo = vma_to_foff(v)
            w = int.from_bytes(rom[fo : fo + 4], "big")
            op = (w >> 26) & 0x3F
            rs = (w >> 21) & 0x1F
            rt = (w >> 16) & 0x1F
            imm = w & 0xFFFF
            simm = imm - 0x10000 if (imm & 0x8000) else imm
            if op == 0x0F and rs == 0 and rt != 0:
                reg_hi[rt] = imm
                continue
            if rs in reg_hi and op in store_ops:
                hi_imm = reg_hi[rs]
                cand = ((hi_imm << 16) + simm) & 0xFFFFFFFF
                if (((cand + 0x8000) >> 16) & 0xFFFF) == hi_imm:
                    written.add(to_canonical_vma(cand))
            if op == 0x00 and (w & 0x3F) not in (0x08, 0x18, 0x19, 0x1A, 0x1B, 0x0C, 0x0D):
                reg_hi.pop((w >> 11) & 0x1F, None)
            elif op == 0x03:
                reg_hi.clear()
            elif op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E) or op in range(0x20, 0x28):
                reg_hi.pop(rt, None)
    return written


def _infer_global_ptr_structs(rom: bytes, code_ranges, db: BFNSymDB, scalar_types: dict) -> dict:
    field_obs = {}
    bad_ptrs = set()
    gdata_set = set(db.data_names.keys())
    ldst_types = {
        0x20: ("s8", 1, 1, False), 0x24: ("u8", 1, 1, False), 0x28: ("u8", 1, 1, False),
        0x21: ("s16", 2, 2, False), 0x25: ("u16", 2, 2, False), 0x29: ("u16", 2, 2, False),
        0x23: ("s32", 4, 4, False), 0x2B: ("s32", 4, 4, False),
        0x31: ("f32", 4, 4, True), 0x39: ("f32", 4, 4, True),
        0x35: ("f64", 8, 8, True), 0x3D: ("f64", 8, 8, True),
    }
    for cs, ce in code_ranges:
        reg_hi = {}
        ptr_reg = {}
        for va in range(cs, ce, 4):
            fo = vma_to_foff(va)
            w = int.from_bytes(rom[fo : fo + 4], "big")
            op = (w >> 26) & 0x3F
            rs = (w >> 21) & 0x1F
            rt = (w >> 16) & 0x1F
            rd = (w >> 11) & 0x1F
            fn = w & 0x3F
            imm = w & 0xFFFF
            simm = imm - 0x10000 if (imm & 0x8000) else imm
            is_ctrl = op in (0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17) or (
                op == 0x00 and fn in (0x08, 0x09)
            ) or (op == 0x11 and rs == 8)

            if rs in ptr_reg and op in ldst_types:
                gva = ptr_reg[rs]
                if 0 <= simm <= 0x1800:
                    field_obs.setdefault(gva, {}).setdefault(simm, []).append(ldst_types[op])
                else:
                    bad_ptrs.add(gva)
            elif op == 0x00 and (rs in ptr_reg or rt in ptr_reg):
                if fn in (0x21, 0x25) and (rs == 0 or rt == 0):
                    src_r = rt if rs == 0 else rs
                    if rd != 0 and src_r in ptr_reg:
                        ptr_reg[rd] = ptr_reg[src_r]
                        reg_hi.pop(rd, None)
                        if is_ctrl:
                            reg_hi.clear(); ptr_reg.clear()
                        continue
                elif fn not in (0x2A, 0x2B):
                    for r_d in (rs, rt):
                        if r_d in ptr_reg:
                            bad_ptrs.add(ptr_reg[r_d])

            if op == 0x0F and rs == 0 and rt != 0:
                reg_hi[rt] = imm << 16
                ptr_reg.pop(rt, None)
            elif rs in reg_hi and op == 0x23:
                cand = to_canonical_vma((reg_hi[rs] + simm) & 0xFFFFFFFF)
                if cand in gdata_set and scalar_types.get(cand, "s32") in ("s32", "u32", "void *"):
                    if rt != 0:
                        ptr_reg[rt] = cand
                else:
                    ptr_reg.pop(rt, None)
                reg_hi.pop(rt, None)
            else:
                if op == 0x00 and fn not in (0x08, 0x18, 0x19, 0x1A, 0x1B, 0x0C, 0x0D) and rd != 0:
                    reg_hi.pop(rd, None); ptr_reg.pop(rd, None)
                elif op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E) or op in (0x1A, 0x1B, 0x37) or op in range(0x20, 0x28):
                    reg_hi.pop(rt, None); ptr_reg.pop(rt, None)

            if is_ctrl:
                reg_hi.clear(); ptr_reg.clear()

    out_structs = {}
    for gva, off_map in sorted(field_obs.items()):
        if gva in bad_ptrs or sum(len(v) for v in off_map.values()) < 8:
            continue
        clean_fields = {}
        for off, obs_list in sorted(off_map.items()):
            szs = {x[1] for x in obs_list}
            flts = {x[3] for x in obs_list}
            if len(szs) != 1 or len(flts) != 1:
                continue
            fsz = next(iter(szs))
            is_f = next(iter(flts))
            if off % fsz != 0:
                continue
            ts = {x[0] for x in obs_list}
            if is_f:
                ft = "f64" if fsz == 8 else "f32"
            elif fsz == 4:
                ft = "u32" if ts == {"u32"} else "s32"
            elif fsz == 2:
                ft = "s16" if "s16" in ts else "u16"
            else:
                ft = "s8" if "s8" in ts else "u8"
            clean_fields[off] = (ft, fsz)
        if len(clean_fields) < 2:
            continue
        cur = 0
        lines = []
        pad_i = 0
        kept_cnt = 0
        for off, (ft, fsz) in sorted(clean_fields.items()):
            if off < cur:
                continue
            if cur < off:
                lines.append(f"u8 pad_{pad_i:X}[0x{off - cur:X}];")
                pad_i += 1
                cur = off
            lines.append(f"{ft} f_0x{off:X};")
            cur += fsz
            kept_cnt += 1
        if kept_cnt < 2:
            continue
        gname = db.data_names[gva]
        sname = f"GlobalStruct_{gname}"
        td = f"typedef struct {sname} {{ {' '.join(lines)} }} {sname};"
        out_structs[gname] = {"vma": f"0x{gva:08x}", "sname": sname, "typedef": td, "fields": kept_cnt}
    return out_structs


def run_prep(out_dir: str, seg_filter: str = "ovl", limit: int = 0):
    import rabbitizer

    rabbitizer.config.regNames_gprAbiNames = rabbitizer.Abi.O32
    rabbitizer.config.regNames_fprAbiNames = rabbitizer.Abi.NUMERIC
    rabbitizer.config.regNames_namedRegisters = True
    rabbitizer.config.toolchainTweaks_gnuMode = True

    rom = open(BFN_ROM, "rb").read()
    db = BFNSymDB()

    code_ranges = [
        (MAIN_VMA_START, MAIN_RSP_START),
        (MAIN_RSP_END, MAIN_TEXT_END),
        (OVL_VMA_START, OVL_TEXT_END),
    ]
    rom_inferred_types = {}
    for cs, ce in code_ranges:
        rom_inferred_types.update(infer_global_types_from_rom(rom, vma_to_foff(cs), ce - cs))

    scalar_types = {**db.global_types, **rom_inferred_types}
    # Ensure data symbols referenced via lui+%lo in code exist in db.data_names
    for dvma in rom_inferred_types:
        if (MAIN_DATA_START <= dvma < MAIN_VMA_END) or (OVL_DATA_START <= dvma < OVL_VMA_END):
            db.ensure_data_symbol(dvma)

    global_ptr_structs = _infer_global_ptr_structs(rom, code_ranges, db, scalar_types)
    written_vmas = _compute_written_vmas(rom, code_ranges)
    abi_sigs = infer_all_abi_signatures(rom, db)

    asm_dir = os.path.join(out_dir, "m2c_asm")
    os.makedirs(asm_dir, exist_ok=True)

    target_funcs = []
    if seg_filter in ("main", "all"):
        target_funcs.extend(("main", x) for x in db.main_funcs)
    if seg_filter in ("ovl", "all"):
        target_funcs.extend(("overlay", x) for x in db.ovl_funcs)

    manifest = []
    extra_code_syms = {}

    def _is_branch_likely(word_val: int) -> bool:
        op_b = (word_val >> 26) & 0x3F
        rs_b = (word_val >> 21) & 0x1F
        rt_b = (word_val >> 16) & 0x1F
        return (
            op_b in (0x14, 0x15, 0x16, 0x17)
            or (op_b == 0x01 and rt_b in (2, 3, 18, 19))
            or (op_b == 0x11 and rs_b == 8 and rt_b in (2, 3))
        )

    def _is_reg_move(word_val: int):
        op_m = (word_val >> 26) & 0x3F
        rs_m = (word_val >> 21) & 0x1F
        rt_m = (word_val >> 16) & 0x1F
        rd_m = (word_val >> 11) & 0x1F
        fn_m = word_val & 0x3F
        if op_m == 0x00 and fn_m in (0x21, 0x25) and (rs_m == 0 or rt_m == 0):
            return (rd_m, rt_m if rs_m == 0 else rs_m)
        return None

    def _apply_hi_step(state: dict, ins_idx: int, word_val: int, clobber_jal: bool = True) -> dict:
        st = dict(state)
        op_s = (word_val >> 26) & 0x3F
        rs_s = (word_val >> 21) & 0x1F
        rt_s = (word_val >> 16) & 0x1F
        fn_s = word_val & 0x3F
        if op_s == 0x0F and rs_s == 0 and rt_s != 0:
            st[rt_s] = (frozenset((ins_idx,)), word_val & 0xFFFF)
            return st
        mv = _is_reg_move(word_val)
        if mv is not None:
            dst_m, src_m = mv
            if dst_m != 0:
                if src_m in st:
                    st[dst_m] = st[src_m]
                else:
                    st.pop(dst_m, None)
            return st
        if op_s == 0x03 or (op_s == 0x00 and fn_s == 0x09):
            if clobber_jal:
                for r_clob in (1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 31):
                    st.pop(r_clob, None)
            elif op_s == 0x00 and fn_s == 0x09:
                rd_s = (word_val >> 11) & 0x1F
                if rd_s != 0:
                    st.pop(rd_s, None)
            return st
        if op_s == 0x00 and fn_s not in (0x08, 0x18, 0x19, 0x1A, 0x1B, 0x0C, 0x0D):
            st.pop((word_val >> 11) & 0x1F, None)
        elif op_s in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E) or op_s in (0x1A, 0x1B, 0x37) or op_s in range(0x20, 0x28) or (op_s in (0x10, 0x11) and rs_s in (0, 2)):
            st.pop(rt_s, None)
        return st

    for seg, (vma, sz, cname) in target_funcs:
        if vma in db.matched_vmas:
            continue
        if MAIN_RSP_START <= vma < MAIN_RSP_END:
            continue
        if sz > 16384 or sz < 8:
            continue
        if limit and len(manifest) >= limit:
            break

        fstart = vma_to_foff(vma)
        n_words = sz // 4
        words = [int.from_bytes(rom[fstart + 4 * i : fstart + 4 * i + 4], "big") for i in range(n_words)]
        insns = [rabbitizer.Instruction(words[i], vram=vma + 4 * i) for i in range(n_words)]

        frame_size = 0
        min_save_off = None
        for i in range(min(n_words, 20)):
            w = words[i]
            op = (w >> 26) & 0x3F
            rs = (w >> 21) & 0x1F
            rt = (w >> 16) & 0x1F
            imm = w & 0xFFFF
            simm = imm - 0x10000 if (imm & 0x8000) else imm
            if frame_size == 0 and i < 12 and op == 0x09 and rs == 29 and rt == 29 and simm < 0:
                frame_size = -simm
            elif frame_size > 0 and rs == 29 and simm >= 0:
                if (op == 0x2B and (rt == 31 or 16 <= rt <= 23 or rt == 30)) or (op in (0x39, 0x3D) and rt >= 20):
                    if min_save_off is None or simm < min_save_off:
                        min_save_off = simm

        local_targets = set()
        has_ext_branch = False
        has_indirect_jr = False
        for i, ins in enumerate(insns):
            if not ins.isValid():
                continue
            w = words[i]
            if (w >> 26) == 0x00 and (w & 0x3F) == 0x08 and ((w >> 21) & 0x1F) != 31:
                has_indirect_jr = True
            if ins.isBranch():
                t = vma + 4 * i + ins.getBranchOffsetGeneric()
                if vma <= t < vma + sz:
                    if t != vma:
                        local_targets.add(t)
                else:
                    has_ext_branch = True
            elif ins.isJumpWithAddress() and ins.getOpcodeName() == "j":
                t = ins.getInstrIndexAsVram()
                if vma < t < vma + sz:
                    local_targets.add(t)
        if has_ext_branch:
            continue

        # In BFN, BOTH main and overlay .rodata/.data live in .main.data (0x4004B6D0..0x4006E770) and .ovl.data (0x410DA330..0x410DA3B0)
        def _is_ro_data_vma(cand: int) -> bool:
            return (MAIN_DATA_START <= cand < MAIN_DATA_END) or (OVL_DATA_START <= cand < OVL_VMA_END)

        edges_out = [[] for _ in range(n_words)]
        ds_owner = {}
        for i, ins in enumerate(insns):
            if not ins.isValid():
                continue
            w = words[i]
            op = (w >> 26) & 0x3F
            fn = w & 0x3F
            if ins.isBranch() or op in (0x02, 0x03) or (op == 0x00 and fn in (0x08, 0x09)):
                if i + 1 < n_words:
                    ds_owner[i + 1] = i

        for i, ins in enumerate(insns):
            if not ins.isValid():
                if i not in ds_owner and i + 1 < n_words:
                    edges_out[i].append((i + 1, False))
                continue
            w = words[i]
            op = (w >> 26) & 0x3F
            fn = w & 0x3F
            if i in ds_owner:
                own_i = ds_owner[i]
                ow = words[own_i]
                oins = insns[own_i]
                oop = (ow >> 26) & 0x3F
                ofn = ow & 0x3F
                if oins.isBranch():
                    t_br = vma + 4 * own_i + oins.getBranchOffsetGeneric()
                    if vma <= t_br < vma + sz:
                        edges_out[i].append(((t_br - vma) // 4, False))
                    if not _is_branch_likely(ow) and (ow >> 16) != 0x1000 and i + 1 < n_words:
                        edges_out[i].append((i + 1, False))
                elif oop == 0x02:
                    t_j = to_canonical_vma(oins.getInstrIndexAsVram())
                    if vma <= t_j < vma + sz:
                        edges_out[i].append(((t_j - vma) // 4, False))
                elif oop == 0x03 or (oop == 0x00 and ofn == 0x09):
                    if i + 1 < n_words:
                        edges_out[i].append((i + 1, True))
                elif oop == 0x00 and ofn == 0x08:
                    pass
            else:
                if ins.isBranch():
                    if i + 1 < n_words:
                        edges_out[i].append((i + 1, False))
                    if _is_branch_likely(w) and i + 2 < n_words:
                        edges_out[i].append((i + 2, False))
                elif i + 1 < n_words:
                    edges_out[i].append((i + 1, False))

        has_pred = [False] * n_words
        for outs in edges_out:
            for succ_i, _ in outs:
                has_pred[succ_i] = True
        in_state = [{} if (i == 0 or not has_pred[i]) else None for i in range(n_words)]

        def _meet_hi(cur, inc: dict) -> dict:
            if cur is None:
                return dict(inc)
            merged = {}
            for r in cur.keys() & inc.keys():
                if cur[r][1] == inc[r][1]:
                    merged[r] = (cur[r][0] | inc[r][0], cur[r][1])
            return merged

        for _ in range(16):
            changed = False
            for i in range(n_words):
                st_in = in_state[i]
                if st_in is None:
                    continue
                st_out = _apply_hi_step(st_in, i, words[i], clobber_jal=False)
                st_post_jal = None
                for succ_i, clob_after in edges_out[i]:
                    edge_st = st_out
                    if clob_after:
                        if st_post_jal is None:
                            st_post_jal = dict(st_out)
                            for r_clob in (1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 31):
                                st_post_jal.pop(r_clob, None)
                        edge_st = st_post_jal
                    new_st = _meet_hi(in_state[succ_i], edge_st)
                    if new_st != in_state[succ_i]:
                        in_state[succ_i] = new_st
                        changed = True
            if not changed:
                break

        hi_cands = {}
        hi_raw_uses = set()
        lo_reloc = {}
        data_ref_pairs = []
        ro_fp_syms = {}

        for i, w in enumerate(words):
            st = in_state[i] or {}
            op = (w >> 26) & 0x3F
            rs = (w >> 21) & 0x1F
            rt = (w >> 16) & 0x1F
            imm = w & 0xFFFF
            simm = imm - 0x10000 if (imm & 0x8000) else imm

            paired_lo = False
            if rs in st and op in SIGNED_LO_OPS:
                hi_idxs, hi_imm = st[rs]
                cand = to_canonical_vma(((hi_imm << 16) + simm) & 0xFFFFFFFF)
                sym_nm = db.all_symbols.get(cand)
                if not sym_nm and ((MAIN_VMA_START <= cand < MAIN_VMA_END) or (OVL_VMA_START <= cand < OVL_VMA_END) or cand >= 0xA0000000):
                    sym_nm = db.ensure_data_symbol(cand)
                if sym_nm and (((cand + 0x8000) >> 16) & 0xFFFF) == hi_imm and (cand & 0xFFFF) == imm:
                    mnem, kind = SIGNED_LO_OPS[op]
                    reg_str = f"$f{rt}" if kind == "mem_fpr" else GPR_ABI[rt]
                    for hi_idx in hi_idxs:
                        hi_cands.setdefault(hi_idx, set()).add((sym_nm, cand))
                    lo_reloc[i] = (mnem, kind, reg_str, GPR_ABI[rs], sym_nm, hi_idxs)
                    if op in (0x09, 0x23) and _is_ro_data_vma(cand) and (cand & 3) == 0:
                        data_ref_pairs.append((hi_idxs, i, cand))
                    if rs == 1 and op in (0x31, 0x35) and _is_ro_data_vma(cand) and cand not in written_vmas and (op == 0x31 or (cand & 7) == 0):
                        ro_fp_syms[sym_nm] = (cand, 4 if op == 0x31 else 8)
                    paired_lo = True

            if not paired_lo and not (op == 0x0F and rs == 0) and _is_reg_move(w) is None:
                rg, _, _ = insn_gpr_effects(w)
                if op == 0x03:
                    rg = rg | {4, 5, 6, 7}
                for r in rg:
                    if r in st:
                        hi_raw_uses.update(st[r][0])

        hi_reloc = {}
        for h_idx, syms_set in hi_cands.items():
            if len(syms_set) == 1 and h_idx not in hi_raw_uses:
                hi_reloc[h_idx] = next(iter(syms_set))[0]
        used_his = {h for _, _, _, _, _, h_idxs in lo_reloc.values() for h in h_idxs}
        hi_reloc = {k: v for k, v in hi_reloc.items() if k in used_his}

        jtbl_map = {}
        if has_indirect_jr and data_ref_pairs:
            cand_jtbls = {}
            for _, _, cand in data_ref_pairs:
                if cand in cand_jtbls:
                    continue
                entries = []
                for k in range(256):
                    tv = cand + 4 * k
                    if not _is_ro_data_vma(tv):
                        break
                    tfo = vma_to_foff(tv)
                    tk = to_canonical_vma(int.from_bytes(rom[tfo : tfo + 4], "big"))
                    if not (vma <= tk < vma + sz and (tk & 3) == 0 and not (MAIN_RSP_START <= tk < MAIN_RSP_END)):
                        break
                    entries.append(tk)
                if len(entries) >= 2:
                    cand_jtbls[cand] = entries
            if cand_jtbls:
                jtbl_map = cand_jtbls
                for j_cand, j_entries in jtbl_map.items():
                    jsym = f"jtbl_{j_cand:08x}"
                    for h_idxs, l_idx, pcand in data_ref_pairs:
                        if pcand == j_cand and l_idx in lo_reloc:
                            for h_idx in h_idxs:
                                if len(hi_cands.get(h_idx, ())) <= 1 and h_idx not in hi_raw_uses:
                                    hi_reloc[h_idx] = jsym
                            mnem, kind, reg_s, base_s, _, _ = lo_reloc[l_idx]
                            lo_reloc[l_idx] = (mnem, kind, reg_s, base_s, jsym, h_idxs)
                    for tk in j_entries:
                        if tk > vma:
                            local_targets.add(tk)

        lines = [f"glabel {cname}"]
        for i, (w, ins) in enumerate(zip(words, insns)):
            vram = vma + 4 * i
            if vram in local_targets:
                lines.append(f".L_{vram:08x}:")
            if i in hi_reloc:
                lines.append(f"  lui {GPR_ABI[(w >> 16) & 0x1F]}, %hi({hi_reloc[i]})")
            elif i in lo_reloc:
                mnem, kind, r_s, b_s, sym_nm, _ = lo_reloc[i]
                lines.append(
                    f"  {mnem} {r_s}, {b_s}, %lo({sym_nm})"
                    if kind == "imm"
                    else f"  {mnem} {r_s}, %lo({sym_nm})({b_s})"
                )
            elif not ins.isValid():
                lines.append(f"  .word 0x{w:08x}")
            elif ins.isJumpWithAddress():
                t = ins.getInstrIndexAsVram()
                tc = to_canonical_vma(t)
                op_nm = ins.getOpcodeName()
                if op_nm == "j" and tc in local_targets:
                    lines.append(f"  j .L_{tc:08x}")
                elif tc in db.fn_names:
                    lines.append(f"  {op_nm} {db.fn_names[tc]}")
                else:
                    sub_nm = f"func_{tc:08x}"
                    extra_code_syms[tc] = sub_nm
                    lines.append(f"  {op_nm} {sub_nm}")
            elif ins.isBranch():
                t = vram + ins.getBranchOffsetGeneric()
                lbl = cname if t == vma else f".L_{t:08x}"
                lines.append(f"  {ins.disassemble(immOverride=lbl)}")
            else:
                lines.append(f"  {ins.disassemble()}")

        if words and insns[-1].isValid():
            lw = words[-1]
            lop = (lw >> 26) & 0x3F
            lfn = lw & 0x3F
            if insns[-1].isBranch() or lop in (0x02, 0x03) or (lop == 0x00 and lfn in (0x08, 0x09)):
                lines.append("  nop")

        ro_fp_emit = {
            snm: val for snm, val in ro_fp_syms.items()
            if val[0] not in jtbl_map and any(lo_r[4] == snm for lo_r in lo_reloc.values())
        }
        if jtbl_map or ro_fp_emit:
            lines.append("")
            lines.append(".section .rodata")
            for j_cand, j_entries in sorted(jtbl_map.items()):
                lines.append(f"glabel jtbl_{j_cand:08x}")
                for tk in j_entries:
                    tgt_lbl = cname if tk == vma else f".L_{tk:08x}"
                    lines.append(f"  .word {tgt_lbl}")
            for snm, (cvma, bsz) in sorted(ro_fp_emit.items(), key=lambda kv: kv[1][0]):
                cfo = vma_to_foff(cvma)
                if bsz == 4 and cfo + 4 <= len(rom):
                    w32 = int.from_bytes(rom[cfo : cfo + 4], "big")
                    lines.append(f"glabel {snm}")
                    lines.append(f"  .word 0x{w32:08x}")
                elif bsz == 8 and cfo + 8 <= len(rom):
                    hi32 = int.from_bytes(rom[cfo : cfo + 4], "big")
                    lo32 = int.from_bytes(rom[cfo + 4 : cfo + 8], "big")
                    lines.append(f"glabel {snm}")
                    lines.append(f"  .word 0x{hi32:08x}")
                    lines.append(f"  .word 0x{lo32:08x}")

        s_path = os.path.join(asm_dir, f"{cname}.s")
        open(s_path, "w").write("\n".join(lines) + "\n")
        abi_s = abi_sigs.get(vma, {})
        manifest.append({
            "vma": f"0x{vma:08x}",
            "size": sz,
            "seg": seg,
            "name": cname,
            "s_path": s_path,
            "frame_size": frame_size,
            "min_save_off": min_save_off if min_save_off is not None else frame_size,
            "is_void_proven": (abi_s.get("ret") == "void" and bool(abi_s.get("ret_proven"))),
            "m2c_target": "mips-gcc-c",
        })

    # Write context files
    ctx_lines = list(COMMON_TYPEDEFS[:8])
    for dvma, dnm in sorted(db.data_names.items()):
        ct = db.global_types.get(dvma) or rom_inferred_types.get(dvma) or "s32"
        if ct not in ("u8", "s8", "u16", "s16", "u32", "s32", "f32", "f64"):
            ct = "s32"
        ctx_lines.append(f"extern {ct} {dnm};")

    typed_ctx_lines = list(COMMON_TYPEDEFS)
    for gnm, gs in sorted(global_ptr_structs.items()):
        typed_ctx_lines.append(gs["typedef"])
    for dvma, dnm in sorted(db.data_names.items()):
        if dnm in global_ptr_structs:
            typed_ctx_lines.append(f"extern {global_ptr_structs[dnm]['sname']} *{dnm};")
        else:
            ct = db.global_types.get(dvma) or rom_inferred_types.get(dvma) or "s32"
            if ct not in ("u8", "s8", "u16", "s16", "u32", "s32", "f32", "f64"):
                ct = "s32"
            typed_ctx_lines.append(f"extern {ct} {dnm};")
    for fvma, sig in sorted(abi_sigs.items()):
        typed_ctx_lines.append(sig["decl"])
    for cvma, cnm in sorted(extra_code_syms.items()):
        if cvma not in db.fn_names:
            typed_ctx_lines.append(f"extern s32 {cnm}();")

    open(os.path.join(out_dir, "globals_ctx.c"), "w").write("\n".join(ctx_lines) + "\n")
    open(os.path.join(out_dir, "globals_ctx_typed.c"), "w").write("\n".join(typed_ctx_lines) + "\n")
    json.dump(manifest, open(os.path.join(out_dir, "m2c_manifest.json"), "w"))
    json.dump(global_ptr_structs, open(os.path.join(out_dir, "global_structs_ctx.json"), "w"))
    json.dump(abi_sigs, open(os.path.join(out_dir, "abi_sigs.json"), "w"))
    print(f"[prep] Prepared {len(manifest)} functions in {asm_dir} (global_structs={len(global_ptr_structs)}, abi_sigs={len(abi_sigs)})")


class _Timeout(Exception):
    pass


def _alarm_handler(signum, frame):
    raise _Timeout()


_M2C_CTX = None
_M2C_TCTX = None


def _init_m2c_worker(ctx_p: str, tctx_p: str):
    global _M2C_CTX, _M2C_TCTX
    _M2C_CTX = ctx_p
    _M2C_TCTX = tctx_p
    sys.path.insert(0, os.path.expanduser("~/opt/m2c"))
    signal.signal(signal.SIGALRM, _alarm_handler)


def _decompile_one(item: dict):
    from m2c.main import parse_flags, run

    s_path = item["s_path"]
    out = {
        "vma": item["vma"],
        "size": item["size"],
        "seg": item["seg"],
        "name": item["name"],
        "frame_size": item["frame_size"],
        "min_save_off": item["min_save_off"],
        "m2c_gcc": "",
        "m2c_gcc_struct": "",
        "m2c_gcc_autostruct": "",
        "m2c_typed": "",
        "m2c_typed_struct": "",
        "m2c_typed_autostruct": "",
    }
    base_to = 35 if item["size"] > 4096 else 10
    struct_to = 45 if item["size"] > 4096 else 14
    void_flag = ["--void"] if item.get("is_void_proven") else []
    arms = [
        ("m2c_gcc", ["--no-unk-inference", "--globals", "none"], _M2C_CTX, base_to),
        ("m2c_gcc_struct", ["--stack-structs", "--globals", "used"], _M2C_CTX, struct_to),
        ("m2c_gcc_autostruct", ["--synth-structs", "--no-unk-inference", "--globals", "none"], _M2C_CTX, struct_to),
        ("m2c_typed", ["--no-unk-inference", "--globals", "none", *void_flag], _M2C_TCTX, base_to),
        ("m2c_typed_struct", ["--stack-structs", "--globals", "used", *void_flag], _M2C_TCTX, struct_to),
        ("m2c_typed_autostruct", ["--synth-structs", "--no-unk-inference", "--globals", "none", *void_flag], _M2C_TCTX, struct_to),
    ]
    for key, flags, cpath, to_s in arms:
        bo, be = io.StringIO(), io.StringIO()
        signal.alarm(to_s)
        try:
            argv = ["--target", "mips-gcc-c", "--valid-syntax", *flags, "--context", cpath, s_path]
            with contextlib.redirect_stdout(bo), contextlib.redirect_stderr(be):
                rc = run(parse_flags(argv))
            if rc == 0:
                out[key] = bo.getvalue()
        except (_Timeout, Exception):
            out[key] = ""
        finally:
            signal.alarm(0)
    return out


def run_decompile(out_dir: str, workers: int = 3):
    sys.path.insert(0, os.path.expanduser("~/opt/m2c"))
    from m2c.main import parse_flags, run

    manifest = json.load(open(os.path.join(out_dir, "m2c_manifest.json")))
    ctx_p = os.path.join(out_dir, "globals_ctx.c")
    tctx_p = os.path.join(out_dir, "globals_ctx_typed.c")
    for cp in (ctx_p, tctx_p):
        if os.path.exists(cp + ".m2c"):
            os.remove(cp + ".m2c")
    if manifest:
        for cp in (ctx_p, tctx_p):
            with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
                run(parse_flags(["--target", "mips-gcc-c", "--valid-syntax", "--no-unk-inference", "--globals", "none", "--context", cp, manifest[0]["s_path"]]))

    results = {}
    ok_cnt = 0
    with concurrent.futures.ProcessPoolExecutor(
        max_workers=min(workers, 3),
        initializer=_init_m2c_worker,
        initargs=(ctx_p, tctx_p),
    ) as ex:
        for i, res in enumerate(ex.map(_decompile_one, manifest, chunksize=8), 1):
            if any(res[k] for k in ("m2c_gcc", "m2c_gcc_struct", "m2c_gcc_autostruct", "m2c_typed", "m2c_typed_struct", "m2c_typed_autostruct")):
                ok_cnt += 1
            results[res["vma"]] = res
            if i % 200 == 0 or i == len(manifest):
                print(f"[m2c] {i}/{len(manifest)} processed ({ok_cnt} synthesized OK)")

    out_json = os.path.join(out_dir, "m2c_synthesized.json")
    json.dump(results, open(out_json + ".tmp", "w"))
    os.replace(out_json + ".tmp", out_json)
    print(f"[m2c] Saved {len(results)} entries ({ok_cnt} non-empty) -> {out_json}")


def _expand_balanced_macro(code: str, name: str, arity: int, repl_fn, max_iters: int = 1000) -> str:
    needle = f"{name}("
    nlen = len(needle)
    search_from = 0
    for _ in range(max(max_iters, code.count(needle) + 16)):
        idx = code.find(needle, search_from)
        if idx == -1:
            break
        if idx > 0 and (code[idx - 1].isalnum() or code[idx - 1] == "_"):
            search_from = idx + nlen
            continue
        depth = 0
        start_args = idx + nlen
        commas = []
        end_pos = -1
        for p in range(start_args, len(code)):
            ch = code[p]
            if ch == "(":
                depth += 1
            elif ch == ")":
                if depth == 0:
                    end_pos = p
                    break
                depth -= 1
            elif ch == "," and depth == 0:
                commas.append(p)
        if end_pos == -1 or len(commas) != arity - 1:
            search_from = idx + nlen
            continue
        bounds = [start_args - 1] + commas + [end_pos]
        args = [code[bounds[k] + 1 : bounds[k + 1]].strip() for k in range(arity)]
        repl = repl_fn(*args)
        code = code[:idx] + repl + code[end_pos + 1 :]
        search_from = 0
    return code


def _expand_m2c_field(code: str) -> str:
    def _rep_field(expr: str, tptr: str, off: str) -> str:
        tptr = re.sub(r"\bvoid\s*\*\s*\*", "s32 **", tptr)
        if off in ("0", "0x0", "0U"):
            return f"(*({tptr})({expr}))"
        return f"(*({tptr})((s8 *)({expr}) + ({off})))"

    code = _expand_balanced_macro(code, "M2C_FIELD", 3, _rep_field, max_iters=5000)

    def _rep_bitwise(tp_raw: str, ex: str) -> str:
        tp = (
            tp_raw.replace("M2C_UNK8", "s8")
            .replace("M2C_UNK16", "s16")
            .replace("M2C_UNK32", "s32")
            .replace("M2C_UNK64", "s64")
            .replace("M2C_UNK", "s32")
        )
        if tp in ("f32", "float"):
            m_hex = re.fullmatch(r"(-?0x[0-9a-fA-F]+|-?\d+)U?", ex)
            if m_hex:
                ival = int(m_hex.group(1), 0) & 0xFFFFFFFF
                fv = struct.unpack(">f", struct.pack(">I", ival))[0]
                if fv == fv and abs(fv) != float("inf"):
                    s_fv = repr(fv)
                    if "." not in s_fv and "e" not in s_fv and "E" not in s_fv:
                        s_fv += ".0"
                    return f"{s_fv}f"
        if "*" in tp or tp in ("f32", "f64", "float", "double"):
            return f"({{ __typeof__({ex}) _bw_tmp = ({ex}); *({tp} *)&_bw_tmp; }})"
        return f"(({tp})({ex}))"

    code = _expand_balanced_macro(code, "M2C_BITWISE", 2, _rep_bitwise, max_iters=1000)
    code = _expand_balanced_macro(code, "M2C_UNALIGNED32", 1, lambda ex: f"({ex})", max_iters=1000)
    code = _expand_balanced_macro(code, "DMULTU_HI", 2, lambda a, b: f"((u32)(((u64)({a}) * (u64)({b})) >> 32))", max_iters=500)
    code = _expand_balanced_macro(code, "DMULT_HI", 2, lambda a, b: f"((s32)(((s64)({a}) * (s64)({b})) >> 32))", max_iters=500)
    code = _expand_balanced_macro(code, "MULTU_HI", 2, lambda a, b: f"((u32)(((u64)(u32)({a}) * (u64)(u32)({b})) >> 32))", max_iters=500)
    code = _expand_balanced_macro(code, "MULT_HI", 2, lambda a, b: f"((s32)(((s64)(s32)({a}) * (s64)(s32)({b})) >> 32))", max_iters=500)
    return code


_SCALAR_INT_TYPES = frozenset({"u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "int", "uint", "short", "ushort", "char", "uchar"})
_PARAM_DECL_RE = re.compile(r"^\s*(u8|s8|u16|s16|u32|s32|f32|f64|u64|s64|void)\s*(\*?)\s*([A-Za-z_][A-Za-z0-9_]*)\s*$")
_DECL_LINE_RE = re.compile(r"^\s*(u8|s8|u16|s16|u32|s32|f32|f64|u64|s64|void)\s*(\**)\s*([A-Za-z_][A-Za-z0-9_]*)\s*;\s*$")
_CAST_PTR_INNER_RE = re.compile(r"^\s*(?:const\s+)?(?:volatile\s+)?(?:unsigned\s+|signed\s+)?(?:struct\s+[A-Za-z_]\w*|[A-Za-z_]\w*)\s*\*+\s*$")


def _fix_uncast_scalar_derefs(fn_body: str, fallback_type: str = "s32") -> str:
    brace_i = fn_body.find("{")
    if brace_i == -1:
        return fn_body
    hdr_part = fn_body[:brace_i]
    var_types = {}
    m_sig = re.search(r"\(([^)]*)\)", hdr_part)
    if m_sig:
        for p in m_sig.group(1).split(","):
            mp = _PARAM_DECL_RE.match(p.strip())
            if mp:
                var_types[mp.group(3)] = mp.group(1) + (" *" if mp.group(2) else "")
    body_lines = fn_body[brace_i:].splitlines(keepends=True)
    stmt_start_idx = len(body_lines)
    for idx_l, ln in enumerate(body_lines):
        if idx_l == 0 or not ln.strip():
            continue
        md = _DECL_LINE_RE.match(ln)
        if md:
            var_types[md.group(3)] = md.group(1) + (" *" if md.group(2) else "")
        else:
            stmt_start_idx = idx_l
            break
    if stmt_start_idx >= len(body_lines):
        return fn_body
    uncast_deref_vars = {nm for nm, ty in var_types.items() if ty in _SCALAR_INT_TYPES or ty == "void *"}
    stmt_text = "".join(body_lines[stmt_start_idx:])
    if not uncast_deref_vars and "void **" not in stmt_text:
        return fn_body
    decl_prefix = hdr_part + "".join(body_lines[:stmt_start_idx])
    for _ in range(3):
        n = len(stmt_text)
        chunks, last, pos, pass_changed = [], 0, 0, False
        while pos < n:
            pos = stmt_text.find("*", pos)
            if pos == -1:
                break
            pre = stmt_text[max(0, pos - 64) : pos].rstrip()
            is_unary = (
                not pre
                or (not pre[-1].isalnum() and pre[-1] not in "_)]'\"")
                or bool(re.search(r"\b(?:return|else|case)$", pre))
                or bool(re.search(r"\(\s*(?:s8|u8|s16|u16|s32|u32|f32|f64|int|uint)\s*\)$", pre))
            )
            if not is_unary:
                pos += 1; continue
            j = pos + 1
            while j < n and stmt_text[j] in " \t":
                j += 1
            if j < n and stmt_text[j] == "(":
                depth, close_p = 0, -1
                for k in range(j, n):
                    ch = stmt_text[k]
                    if ch == "(": depth += 1
                    elif ch == ")":
                        depth -= 1
                        if depth == 0: close_p = k; break
                    elif ch in ";{}": break
                if close_p != -1:
                    inner = stmt_text[j + 1 : close_p]
                    if not _CAST_PTR_INNER_RE.match(inner) and ("**" not in inner or "void **" in inner):
                        toks = set(IDENT_RE.findall(inner))
                        has_typed_ptr = any(
                            "*" in var_types.get(t, "") and var_types.get(t, "") != "void *" and re.search(rf"(?<!\*)\b{re.escape(t)}\b", inner)
                            for t in toks
                        )
                        if (not has_typed_ptr and (toks & uncast_deref_vars)) or ("void **" in inner):
                            pass_changed = True
                            chunks.append(stmt_text[last:pos])
                            chunks.append(f"(*({fallback_type} *)({inner}))")
                            last = close_p + 1; pos = last; continue
                pos += 1; continue
            m_id = re.match(r"([A-Za-z_][A-Za-z0-9_]*)\b", stmt_text[j:])
            if m_id and m_id.group(1) in uncast_deref_vars:
                vnm = m_id.group(1)
                pass_changed = True
                chunks.append(stmt_text[last:pos])
                chunks.append(f"(*({fallback_type} *){vnm})")
                last = j + m_id.end(1); pos = last; continue
            pos += 1
        if not pass_changed:
            break
        chunks.append(stmt_text[last:])
        stmt_text = "".join(chunks)
    _unary_pre = r"((?:^|[=(\[,;:?+\-*/%&|^!~<>{}]|\breturn|\bcase|\(\s*(?:s8|u8|s16|u16|s32|u32|f32|f64|int|uint)\s*\))\s*)"
    stmt_text = re.sub(_unary_pre + r"\*\s*\(\s*void\s*\*\s*\)", r"\1*(s32 *)", stmt_text, flags=re.M)
    return decl_prefix + stmt_text


def _repair_m2c_switches(fn_body: str) -> str:
    return re.sub(r"\bswitch\s*\([^)]+\)\s*\{\s*\}", "", fn_body)


def _build_candidates_for_fn(entry: dict, db: BFNSymDB, rom_types: dict, name_to_vma: dict, abi_sigs: dict, gstructs: dict):
    vma = int(entry["vma"], 16)
    canon_name = entry["name"]
    cands = []
    seen = set()

    def _add(tag: str, txt: str):
        if txt not in seen:
            seen.add(txt)
            cands.append((tag, txt))

    for tag in ("m2c_gcc", "m2c_typed", "m2c_gcc_autostruct", "m2c_typed_autostruct", "m2c_gcc_struct", "m2c_typed_struct"):
        raw = entry.get(tag) or ""
        if not raw:
            continue
        float_ret_fns = set()
        float_arg_decls = {}
        pre_lines = []
        for ln in raw.splitlines():
            s = ln.strip()
            if s.endswith("/* extern */"):
                me = re.match(r"^([A-Za-z0-9_*\s]+?)\s*([A-Za-z_][A-Za-z0-9_]*)\s*\((.*)\)\s*;\s*/\*\s*extern\s*\*/$", s)
                if me:
                    def _cl(v):
                        v = v.replace("M2C_UNK8", "s8").replace("M2C_UNK16", "s16").replace("M2C_UNK32", "s32").replace("M2C_UNK64", "s64").replace("M2C_UNK", "s32").replace("struct ?", "void")
                        return re.sub(r"\bunk_?([0-9A-Fa-f]+)\b", r"fld_\1", v)
                    rs = _cl(me.group(1).strip())
                    fnm = me.group(2)
                    ags = _cl(me.group(3).strip())
                    if rs in ("f32", "f64", "float", "double"):
                        float_ret_fns.add(fnm)
                    if "?" not in rs and "?" not in ags and "M2C_" not in rs and "M2C_" not in ags and any(f in ags for f in ("f32", "f64", "float", "double")):
                        float_arg_decls[fnm] = f"extern {rs} {fnm}({ags});"
                continue
            if s.startswith("extern "):
                continue
            pre_lines.append(ln)

        txt = "\n".join(pre_lines)
        txt = re.sub(r"/\*.*?\*/", "", txt, flags=re.S)
        txt = re.sub(r"//[^\n]*", "", txt)
        txt = re.sub(r"^\s*M2C_TRAP_IF\([^;]*\);\s*$", "", txt, flags=re.M)
        txt = _expand_m2c_field(txt)
        txt = txt.replace("M2C_UNK8", "s8").replace("M2C_UNK16", "s16").replace("M2C_UNK32", "s32").replace("M2C_UNK64", "s64").replace("M2C_UNK", "s32")
        txt = re.sub(r"\bunk_?([0-9A-Fa-f]+)\b", r"fld_\1", txt)
        if "M2C_" in txt or M2C_BANNED_RE.search(txt) or re.search(r"\bstruct\s+\?", txt):
            continue

        struct_defs = []
        def _take_st(m):
            struct_defs.append((m.group(1), re.sub(r"\s+", " ", m.group(0)).strip()))
            return ""
        txt = re.sub(r"\btypedef\s+struct\s+([A-Za-z_][A-Za-z0-9_]*)\s*\{[^{}]*\}\s*\1\s*;", _take_st, txt, flags=re.S)
        txt = re.sub(r"\bstruct\s+([A-Za-z_][A-Za-z0-9_]*)\s*\{[^{}]*\}\s*;", _take_st, txt, flags=re.S)

        fn_pos = re.search(rf"\b{re.escape(canon_name)}\s*\(", txt)
        if not fn_pos:
            continue
        ls = txt.rfind("\n", 0, fn_pos.start()) + 1
        fn_body = txt[ls:].strip()
        if not fn_body or re.search(r"=\s*\?\s*;", fn_body):
            continue
        fn_body = re.sub(r"(\b[A-Za-z_][A-Za-z0-9_]*\s*:)\s*(\})", r"\1 ;\n\2", fn_body)
        fn_body = _repair_m2c_switches(fn_body)

        if "unksp" in fn_body:
            fn_body = re.sub(r"\bunksp([0-9A-Fa-f]+)\b", r"sp_u\1", fn_body)

        # Pad missing leading argN parameters
        msig = re.search(rf"\b{re.escape(canon_name)}\s*\(([^)]*)\)", fn_body)
        if msig:
            rps = [p.strip() for p in msig.group(1).split(",") if p.strip() and p.strip() != "void"]
            smap = {}
            ok_a = True
            for ps in rps:
                ma = re.search(r"\barg(\d+)\b$", ps)
                if not ma:
                    ok_a = False; break
                smap[int(ma.group(1))] = ps
            bi = fn_body.find("{", msig.end())
            ba = fn_body[bi:] if bi != -1 else fn_body
            largs = {int(x) for x in re.findall(r"^\s*(?:[A-Za-z_]\w*\s+)+\**\s*arg(\d+)\b\s*;", ba, flags=re.M)}
            uargs = [int(x) for x in re.findall(r"\barg(\d+)\b", ba) if int(x) not in largs and int(x) <= 15]
            mx = max(max(smap.keys(), default=-1), max(uargs, default=-1))
            if ok_a and mx >= 0 and mx <= 15 and (len(smap) < mx + 1 or max(uargs, default=-1) > max(smap.keys(), default=-1)):
                pps = [smap.get(k, f"s32 arg{k}") for k in range(mx + 1)]
                fn_body = fn_body[:msig.start(1)] + ", ".join(pps) + fn_body[msig.end(1):]

        fn_toks = set(IDENT_RE.findall(fn_body))
        called_toks = set(re.findall(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(", fn_body))
        ref_fns, ref_vars = set(), set()
        for tok in fn_toks:
            if tok == canon_name or tok in C_KEYWORDS or tok == "NULL":
                continue
            m_dh = re.match(r"^D_([0-9a-fA-F]{8})$", tok)
            if m_dh:
                dv = to_canonical_vma(int(m_dh.group(1), 16))
                db.ensure_data_symbol(dv)
                name_to_vma[tok] = dv
                ref_vars.add(dv)
                continue
            tv = name_to_vma.get(tok)
            if tv is not None:
                if tv in db.fn_names or tok in called_toks:
                    ref_fns.add(tv)
                else:
                    ref_vars.add(tv)

        used_structs = [sl for sn, sl in struct_defs if sn in fn_toks]
        used_gstructs = {}
        used_gs_tds = []
        for gnm, gs in sorted(gstructs.items()):
            if gnm in fn_toks and re.search(rf"\b{re.escape(gnm)}\s*->", fn_body):
                used_gstructs[gnm] = gs
                used_gs_tds.append(gs["typedef"])

        def _mk_hdr(kr: bool, extra_vars: set = None, body_ref: str = fn_body):
            hdr = list(COMMON_TYPEDEFS) + [""]
            if used_structs or used_gs_tds:
                hdr.extend(used_structs)
                hdr.extend(used_gs_tds)
                hdr.append("")
            emitted = set()
            for fv in sorted(ref_fns):
                fnm = db.fn_names.get(fv) or db.all_symbols.get(fv)
                if not fnm:
                    continue
                emitted.add(fnm)
                sig = abi_sigs.get(str(fv)) or abi_sigs.get(fv)
                used_val = bool(re.search(rf"(?:return\s+|=\s*|[(\[,!&|^?:+\-*/%<>]\s*)\b{re.escape(fnm)}\s*\(", body_ref))
                if not kr and fnm in float_arg_decls:
                    dl = float_arg_decls[fnm]
                    if used_val:
                        dl = re.sub(r"^extern\s+void\s+", "extern s32 ", dl)
                    hdr.append(dl)
                elif not kr and sig and any(pt in ("f32", "f64") for pt in sig["params"]):
                    dl = sig["decl"]
                    if used_val:
                        dl = re.sub(r"^extern\s+void\s+", "extern s32 ", dl)
                    hdr.append(dl)
                else:
                    rt = "f32" if fnm in float_ret_fns else (sig["ret"] if sig else "s32")
                    if rt == "void" and used_val:
                        rt = "s32"
                    hdr.append(f"extern {rt} {fnm}();")
            for ctok in sorted(called_toks):
                if ctok != canon_name and ctok not in C_KEYWORDS and ctok not in emitted and re.match(r"^(?:func_|sub_)[0-9a-fA-F]+$", ctok):
                    hdr.append(f"extern s32 {ctok}();")
                    emitted.add(ctok)
            for dv in sorted(ref_vars | set(extra_vars or ())):
                dnm = db.all_symbols.get(dv) or db.ensure_data_symbol(dv)
                if dnm in used_gstructs:
                    hdr.append(f"extern {used_gstructs[dnm]['sname']} *{dnm};")
                else:
                    ct = rom_types.get(dv) or db.global_types.get(dv) or "s32"
                    if re.search(rf"\*\s*{re.escape(dnm)}\b", body_ref):
                        ct = f"{ct} *"
                    hdr.append(f"extern {ct} {dnm};")
            hdr.append("")
            return "\n".join(hdr) + body_ref + "\n"

        _add(tag, _mk_hdr(False))
        _add(f"{tag}_kr", _mk_hdr(True))

        # Replace raw 0x4004.. / 0x410d.. data addresses with &D_...
        ram_re = re.compile(r"\b0x(400[4-9a-fA-F][0-9a-fA-F]{4}|410[dD][aA][0-9a-fA-F]{3}|800[4-9a-fA-F][0-9a-fA-F]{4})\b")
        if ram_re.search(fn_body):
            exv = set()
            def _sub_ram(m):
                addr = to_canonical_vma(int(m.group(1), 16))
                snm = db.ensure_data_symbol(addr)
                name_to_vma[snm] = addr
                exv.add(addr)
                return f"((s32)&{snm})"
            rbody = ram_re.sub(_sub_ram, fn_body)
            _add(f"{tag}_ramsym", _mk_hdr(False, extra_vars=exv, body_ref=rbody))

        # Fix uncast void* derefs and uncast scalar derefs
        fn_body_sd = _fix_uncast_scalar_derefs(fn_body, fallback_type="s32")
        if fn_body_sd != fn_body:
            _add(f"{tag}_scderef", _mk_hdr(False, body_ref=fn_body_sd))
            _add(f"{tag}_scderef_kr", _mk_hdr(True, body_ref=fn_body_sd))
        vptrs = sorted(set(re.findall(r"\bvoid\s*\*\s*([A-Za-z_]\w*)\b", fn_body)))
        stmt_only = re.sub(r"\bvoid\s*\*+\s*[A-Za-z_]\w*", "", fn_body)
        bads = [pv for pv in vptrs if re.search(rf"\*\s*(?:\(\s*)?\b{re.escape(pv)}\b", stmt_only)]
        if bads:
            vb = fn_body
            for pv in bads:
                vb = re.sub(rf"\bvoid\s*\*\s*{re.escape(pv)}\b", f"s32 *{pv}", vb)
            _add(f"{tag}_vptr", _mk_hdr(False, body_ref=vb))

    return cands


_H_ROM = None
_H_DB = None
_H_ROM_TYPES = None
_H_NAME_TO_VMA = None
_H_ABI_SIGS = None
_H_GSTRUCTS = None


def _init_harvest_worker(out_dir: str):
    global _H_ROM, _H_DB, _H_ROM_TYPES, _H_NAME_TO_VMA, _H_ABI_SIGS, _H_GSTRUCTS
    _H_ROM = open(BFN_ROM, "rb").read()
    _H_DB = BFNSymDB()
    code_ranges = [(MAIN_VMA_START, MAIN_RSP_START), (MAIN_RSP_END, MAIN_TEXT_END), (OVL_VMA_START, OVL_TEXT_END)]
    _H_ROM_TYPES = {}
    for cs, ce in code_ranges:
        _H_ROM_TYPES.update(infer_global_types_from_rom(_H_ROM, vma_to_foff(cs), ce - cs))
    _H_NAME_TO_VMA = {nm: va for va, nm in _H_DB.all_symbols.items()}
    _H_ABI_SIGS = json.load(open(os.path.join(out_dir, "abi_sigs.json")))
    _H_GSTRUCTS = json.load(open(os.path.join(out_dir, "global_structs_ctx.json")))


def _harvest_one(entry: dict):
    import port_from_ijim as p
    import sn64_cc_wrap as wrap

    vma = int(entry["vma"], 16)
    sz = int(entry["size"])
    seg = entry["seg"]
    sec_name = ".main.text" if seg == "main" else ".ovl.text"
    profiles = ["kmc_o3_asn64"] if (seg == "overlay" and vma >= 0x410D8250) else (
        ["gcc2951_w32_o2_r4k_asn64", "gcc2951_w32_o2_4300_asn64"] if seg == "overlay" else ["gcc2951_w32_o2_r4k_asn64"]
    )
    f0 = vma_to_foff(vma)
    retail_bytes = _H_ROM[f0 : f0 + sz]
    retail_n = len(retail_bytes) // 4

    cands = _build_candidates_for_fn(entry, _H_DB, _H_ROM_TYPES, _H_NAME_TO_VMA, _H_ABI_SIGS, _H_GSTRUCTS)
    if not cands:
        return {"vma": entry["vma"], "name": entry["name"], "size": sz, "seg": seg, "status": "no_cands"}

    best = None
    with tempfile.TemporaryDirectory(dir="/tmp/opencode") as tmpd:
        for prof in profiles:
            if best is not None and best["dw"] == 0 and best["score"][1] == 0 and best["ro_ok"]:
                break
            for idx, (ctag, tu_c) in enumerate(cands):
                c_p = os.path.join(tmpd, f"c_{prof}_{idx}.c")
                o_p = os.path.join(tmpd, f"c_{prof}_{idx}.o")
                open(c_p, "w").write(tu_c)
                ok, _ = wrap.compile_c_with_profile(
                    c_p, o_p, prof,
                    include_dirs=(os.path.join(BFN_DECOMP, "include"), BFN_DECOMP),
                    section_name=sec_name,
                )
                if not ok or not os.path.exists(o_p):
                    continue
                tb, extras, rel_words = wrap.inspect_obj_text_fast(o_p, allowed_section=sec_name, need_relocs=True)
                if not tb or any(k not in (".rodata", ".rdata") for k in extras):
                    continue
                # Strip trailing 0x00000000 alignment padding from retail slice if compiled object is shorter and tail is all zeros
                if len(tb) <= len(retail_bytes) and retail_bytes[len(tb):] == b"\x00" * (len(retail_bytes) - len(tb)):
                    cmp_retail = retail_bytes[: len(tb)]
                else:
                    cmp_retail = retail_bytes
                dw = wrap.count_unreloc_diff_words(tb, cmp_retail, rel_words)
                len_pen = abs(len(tb) - len(cmp_retail)) // 4
                score = (dw, len_pen)
                if best is None or score < best["score"]:
                    # Check .rodata match too
                    shdrs, by_name, _, rels = p.parse_elf32_obj(o_p)
                    ro_ok = True
                    ro_vma = None
                    ro_sz = 0
                    if ".rodata" in by_name and len(by_name[".rodata"]["data"]) > 0:
                        rb = by_name[".rodata"]["data"]
                        ro_sz = len(rb)
                        rrels = rels.get(".rodata", [])
                        rmasks = p.build_reloc_mask(len(rb), rrels)
                        rhits = p.find_text_match(_H_ROM, vma_to_foff(MAIN_DATA_START), MAIN_DATA_END - MAIN_DATA_START, rb, rmasks)
                        if not rhits:
                            ro_ok = False
                        else:
                            ro_vma = f"0x{MAIN_DATA_START + rhits[0]:08x}"
                    best = {
                        "score": score,
                        "dw": dw,
                        "len_diff": len(tb) - len(cmp_retail),
                        "obj_sz": len(tb),
                        "dist_pct": max(0.0, 100.0 * (1.0 - dw / max(1, retail_n))),
                        "tag": ctag,
                        "profile": prof,
                        "ro_ok": ro_ok,
                        "ro_vma": ro_vma,
                        "ro_sz": ro_sz,
                        "standalone_c": tu_c,
                    }
                    if dw == 0 and len_pen == 0 and ro_ok:
                        break

    if best is None:
        return {"vma": entry["vma"], "name": entry["name"], "size": sz, "seg": seg, "status": "compile_fail"}
    best.pop("score", None)
    best.update({"vma": entry["vma"], "name": entry["name"], "size": sz, "seg": seg})
    if best["dw"] == 0 and best["len_diff"] == 0 and best["ro_ok"]:
        best["status"] = "match"
    else:
        best["status"] = "near_miss"
    return best


def run_harvest(out_dir: str, workers: int = 3):
    syn = json.load(open(os.path.join(out_dir, "m2c_synthesized.json")))
    entries = list(syn.values())
    matches_dir = os.path.join(out_dir, "matched")
    os.makedirs(matches_dir, exist_ok=True)

    exact = []
    nears = []
    fails = 0
    no_c = 0

    with concurrent.futures.ProcessPoolExecutor(
        max_workers=min(workers, 4),
        initializer=_init_harvest_worker,
        initargs=(out_dir,),
    ) as ex:
        for i, res in enumerate(ex.map(_harvest_one, entries, chunksize=8), 1):
            st = res["status"]
            if st == "match":
                exact.append(res)
                open(os.path.join(matches_dir, f"{res['vma']}_{res['name']}.c"), "w").write(res["standalone_c"])
            elif st == "near_miss":
                nears.append(res)
            elif st == "compile_fail":
                fails += 1
            else:
                no_c += 1
            if i % 150 == 0 or i == len(entries):
                print(
                    f"[harvest] {i}/{len(entries)}  match={len(exact)} ({sum(x['size'] for x in exact)} B)  "
                    f"near={len(nears)}  compile_fail={fails}  no_cands={no_c}"
                )

    nears.sort(key=lambda x: (x["dw"], abs(x["len_diff"]), -x["dist_pct"]))
    json.dump(exact, open(os.path.join(out_dir, "exact_matches.json"), "w"), indent=2)
    json.dump(nears, open(os.path.join(out_dir, "near_misses.json"), "w"), indent=2)
    dw_le_5 = sum(1 for x in nears if x["dw"] <= 5)
    dw_le_12 = sum(1 for x in nears if x["dw"] <= 12)
    print(f"\n=== HARVEST SUMMARY ===")
    print(f"  Total evaluated : {len(entries)}")
    print(f"  EXACT MATCH     : {len(exact)} fns ({sum(x['size'] for x in exact)} B)")
    print(f"  NEAR MISS dw<=5 : {dw_le_5} fns ({sum(x['size'] for x in nears if x['dw'] <= 5)} B)")
    print(f"  NEAR MISS dw<=12: {dw_le_12} fns ({sum(x['size'] for x in nears if x['dw'] <= 12)} B)")
    print(f"  All near misses : {len(nears)} fns")
    print(f"  Compile fail    : {fails} | No cands: {no_c}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out-dir", default="/tmp/opencode/bfn_ovl_m2c")
    ap.add_argument("--seg", default="ovl", choices=("ovl", "main", "all"))
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--prep", action="store_true")
    ap.add_argument("--decompile", action="store_true")
    ap.add_argument("--harvest", action="store_true")
    ap.add_argument("-j", "--workers", type=int, default=3)
    args = ap.parse_args()

    os.makedirs(args.out_dir, exist_ok=True)
    if args.prep:
        run_prep(args.out_dir, seg_filter=args.seg, limit=args.limit)
    if args.decompile:
        run_decompile(args.out_dir, workers=args.workers)
    if args.harvest:
        run_harvest(args.out_dir, workers=args.workers)


if __name__ == "__main__":
    main()
