#!/usr/bin/env python3
"""bfn_symdb.py — Symbol database & MIPS O32 ABI inference for BFN64 (NNAE, USA)."""
import json
import os
import re

BFN_DECOMP = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BFN_ROOT = os.path.dirname(BFN_DECOMP)
BFN_ROM = os.path.join(BFN_ROOT, "rom_orig.z64")

MAIN_VMA_START = 0x40000400
MAIN_RSP_START = 0x4003A8C0
MAIN_RSP_END = 0x4003E630
MAIN_TEXT_END = 0x4004B6D0
MAIN_DATA_START = 0x4004B6D0
MAIN_DATA_END = 0x4006E770
MAIN_BSS_START = 0x4006E770
MAIN_VMA_END = 0x400A74E0

OVL_VMA_START = 0x41000000
OVL_TEXT_END = 0x410DA330
OVL_DATA_START = 0x410DA330
OVL_VMA_END = 0x410DA3B0


def to_canonical_vma(vma: int) -> int:
    if 0x80000000 <= vma < 0x82000000:
        return vma - 0x40000000
    return vma


def vma_to_foff(vma: int) -> int:
    vma = to_canonical_vma(vma)
    if MAIN_VMA_START <= vma < MAIN_DATA_END:
        return vma - MAIN_VMA_START + 0x1000
    if OVL_VMA_START <= vma < OVL_VMA_END:
        return vma - OVL_VMA_START + 0x6F370
    raise ValueError(f"VMA {vma:#x} outside ROM file image")


class BFNSymDB:
    def __init__(self, decomp_dir: str = BFN_DECOMP):
        self.decomp_dir = decomp_dir
        self.fn_names = {}       # vma -> name
        self.data_names = {}     # vma -> name
        self.all_symbols = {}    # vma -> name
        self.global_types = {}   # vma -> ctype
        self.matched_vmas = set()
        self.main_funcs = []     # [(vma, size, name)]
        self.ovl_funcs = []      # [(vma, size, name)]

        # 1. Load linker/symbol_addrs.ld
        ld_path = os.path.join(decomp_dir, "linker", "symbol_addrs.ld")
        if os.path.exists(ld_path):
            for line in open(ld_path):
                m = re.match(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+)\s*;", line)
                if m:
                    nm, addr = m.group(1), to_canonical_vma(int(m.group(2), 16))
                    self.all_symbols.setdefault(addr, nm)
                    if self._is_code_vma(addr):
                        self.fn_names.setdefault(addr, nm)
                    else:
                        self.data_names.setdefault(addr, nm)

        # 2. Load build/bfn_game.map for matched symbols
        map_path = os.path.join(decomp_dir, "build", "bfn_game.map")
        if os.path.exists(map_path):
            for line in open(map_path):
                m = re.match(r"^\s+0x0*([0-9a-fA-F]{8})\s+([A-Za-z_][A-Za-z0-9_]*)\s*$", line)
                if m:
                    addr = to_canonical_vma(int(m.group(1), 16))
                    nm = m.group(2)
                    self.all_symbols[addr] = nm
                    if self._is_code_vma(addr):
                        self.fn_names[addr] = nm
                    elif MAIN_DATA_START <= addr < MAIN_VMA_END or OVL_DATA_START <= addr < OVL_VMA_END:
                        self.data_names[addr] = nm

        # 3. Load config/tu_map.json to track already-matched code ranges
        tu_map_p = os.path.join(decomp_dir, "config", "tu_map.json")
        matched_ranges = []
        if os.path.exists(tu_map_p):
            for t in json.load(open(tu_map_p)).get("tus", []):
                tv = int(t["text_vma"], 0)
                ts = int(t["text_size"])
                matched_ranges.append((tv, tv + ts))

        # 4. Optional IJIM match names for unnamed BFN functions (exact_masked)
        ijim_name_hints = {}
        im_p = os.path.join(decomp_dir, "config", "ijim_matches.json")
        if os.path.exists(im_p):
            im_data = json.load(open(im_p))
            if isinstance(im_data, dict):
                im_data = im_data.get("matches", [])
            used_names = set(self.all_symbols.values())
            for ent in im_data:
                bv = to_canonical_vma(int(ent["bfn_vma"], 0))
                cands = ent.get("ijim_cands") or []
                if cands and bv not in self.fn_names:
                    cname = cands[0].get("name", "")
                    if cname and cname not in used_names:
                        ijim_name_hints[bv] = cname
                        used_names.add(cname)

        # 5. Load config/bfn_functions.json
        fn_p = os.path.join(decomp_dir, "config", "bfn_functions.json")
        raw_fns = json.load(open(fn_p))
        if isinstance(raw_fns, dict):
            raw_fns = raw_fns["functions"]

        for f in raw_fns:
            vma = int(f["vma"], 0) if isinstance(f["vma"], str) else int(f["vma"])
            sz = int(f["size"])
            nm = self.fn_names.get(vma) or ijim_name_hints.get(vma) or f"func_{vma:08x}"
            self.fn_names[vma] = nm
            self.all_symbols.setdefault(vma, nm)
            for ms, me in matched_ranges:
                if ms <= vma < me:
                    self.matched_vmas.add(vma)
                    break
            if vma < OVL_VMA_START:
                self.main_funcs.append((vma, sz, nm))
            else:
                self.ovl_funcs.append((vma, sz, nm))

        self.main_funcs.sort()
        self.ovl_funcs.sort()

    @staticmethod
    def _is_code_vma(vma: int) -> bool:
        return (
            (MAIN_VMA_START <= vma < MAIN_RSP_START)
            or (MAIN_RSP_END <= vma < MAIN_TEXT_END)
            or (OVL_VMA_START <= vma < OVL_TEXT_END)
        )

    def ensure_data_symbol(self, vma: int) -> str:
        vma = to_canonical_vma(vma)
        if vma in self.all_symbols:
            return self.all_symbols[vma]
        nm = f"D_{vma:08x}"
        self.data_names[vma] = nm
        self.all_symbols[vma] = nm
        return nm


def insn_gpr_effects(w: int):
    """Return (reads_gpr_set, writes_gpr_set, base_gpr_or_none)."""
    op = (w >> 26) & 0x3F
    rs = (w >> 21) & 0x1F
    rt = (w >> 16) & 0x1F
    rd = (w >> 11) & 0x1F
    fn = w & 0x3F
    reads, writes, base = set(), set(), None
    if w == 0:
        return reads, writes, base
    if op == 0x00:
        if fn in (0x00, 0x02, 0x03):
            reads.add(rt)
            if rd != 0:
                writes.add(rd)
        elif fn == 0x08:
            reads.add(rs)
        elif fn == 0x09:
            reads.add(rs)
            if rd != 0:
                writes.add(rd)
        elif fn in (0x10, 0x12):
            if rd != 0:
                writes.add(rd)
        elif fn in (0x11, 0x13):
            reads.add(rs)
        elif fn in (0x18, 0x19, 0x1A, 0x1B):
            reads.update((rs, rt))
        elif fn not in (0x0C, 0x0D):
            reads.update((rs, rt))
            if rd != 0:
                writes.add(rd)
    elif op == 0x01:
        reads.add(rs)
    elif op in (0x04, 0x05, 0x14, 0x15):
        reads.update((rs, rt))
    elif op in (0x06, 0x07, 0x16, 0x17):
        reads.add(rs)
    elif op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E):
        reads.add(rs)
        if rt != 0:
            writes.add(rt)
    elif op == 0x0F:
        if rt != 0:
            writes.add(rt)
    elif op in (0x10, 0x11):
        if rs in (0, 2) and rt != 0:
            writes.add(rt)
        elif rs in (4, 6):
            reads.add(rt)
    elif op in (0x1A, 0x1B, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x37):
        reads.add(rs)
        base = rs
        if rt != 0:
            writes.add(rt)
    elif op in (0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x3F):
        reads.update((rs, rt))
        base = rs
    elif op in (0x31, 0x35, 0x39, 0x3D):
        reads.add(rs)
        base = rs
    reads.discard(0)
    writes.discard(0)
    return reads, writes, base


def insn_fpr_effects(w: int):
    op = (w >> 26) & 0x3F
    fmt = (w >> 21) & 0x1F
    ft = (w >> 16) & 0x1F
    fs = (w >> 11) & 0x1F
    fd = (w >> 6) & 0x1F
    fn = w & 0x3F
    reads, writes, mtc1 = {}, {}, None
    if op == 0x11:
        if fmt == 0:
            reads[fs] = "s"
        elif fmt == 4:
            writes[fs] = "s"
            mtc1 = (ft, fs)
        elif fmt in (16, 17):
            k = "s" if fmt == 16 else "d"
            if fn in (0x00, 0x01, 0x02, 0x03):
                reads[fs] = k
                reads[ft] = k
                writes[fd] = k
            elif fn in (0x04, 0x05, 0x06, 0x07, 0x20, 0x21, 0x24, 0x0C, 0x0D, 0x0E, 0x0F):
                reads[fs] = k
                if fn == 0x20:
                    writes[fd] = "s"
                elif fn == 0x21:
                    writes[fd] = "d"
                elif fn in (0x0C, 0x0D, 0x0E, 0x0F, 0x24):
                    writes[fd] = "w"
                else:
                    writes[fd] = k
            elif fn >= 0x30:
                reads[fs] = k
                reads[ft] = k
        elif fmt in (20, 21):
            reads[fs] = "w"
            if fn == 0x20:
                writes[fd] = "s"
            elif fn == 0x21:
                writes[fd] = "d"
    elif op == 0x31:
        writes[ft] = "s"
    elif op == 0x35:
        writes[ft] = "d"
    elif op == 0x39:
        reads[ft] = "s"
    elif op == 0x3D:
        reads[ft] = "d"
    return reads, writes, mtc1


def infer_global_types_from_rom(rom: bytes, fstart: int, size: int) -> dict:
    """Infer scalar types for ROM data/BSS addresses from lui+%lo load/store widths."""
    votes = {}
    reg_hi = {}
    op_type = {
        0x20: "s8", 0x24: "u8", 0x28: "u8",
        0x21: "s16", 0x25: "u16", 0x29: "u16",
        0x23: "s32", 0x2B: "s32",
        0x31: "f32", 0x39: "f32",
        0x35: "f64", 0x3D: "f64",
    }
    for off in range(0, size, 4):
        w = int.from_bytes(rom[fstart + off : fstart + off + 4], "big")
        op = (w >> 26) & 0x3F
        rs = (w >> 21) & 0x1F
        rt = (w >> 16) & 0x1F
        imm = w & 0xFFFF
        simm = imm - 0x10000 if (imm & 0x8000) else imm
        if op == 0x0F and rs == 0 and rt != 0:
            reg_hi[rt] = imm
            continue
        if rs in reg_hi and op in op_type:
            hi = reg_hi[rs]
            cand = to_canonical_vma(((hi << 16) + simm) & 0xFFFFFFFF)
            if (((cand + 0x8000) >> 16) & 0xFFFF) == hi:
                votes.setdefault(cand, {})
                t = op_type[op]
                votes[cand][t] = votes[cand].get(t, 0) + 1
        if op == 0x00 and (w & 0x3F) not in (0x08, 0x18, 0x19, 0x1A, 0x1B, 0x0C, 0x0D):
            reg_hi.pop((w >> 11) & 0x1F, None)
        elif op == 0x03 or (op in (0x01, 0x02, 0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17)):
            reg_hi.clear()
        elif op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E) or op in range(0x20, 0x28):
            reg_hi.pop(rt, None)

    out = {}
    for cand, cnts in votes.items():
        if "f64" in cnts:
            out[cand] = "f64"
        elif "f32" in cnts:
            out[cand] = "f32"
        elif "s32" in cnts:
            out[cand] = "s32"
        elif "s16" in cnts:
            out[cand] = "s16"
        elif "u16" in cnts:
            out[cand] = "u16"
        elif "s8" in cnts:
            out[cand] = "s8"
        elif "u8" in cnts:
            out[cand] = "u8"
    return out


def infer_all_abi_signatures(rom: bytes, db: BFNSymDB) -> dict:
    """Fast O32 ABI return + parameter inference across all BFN functions."""
    all_fns = db.main_funcs + db.ovl_funcs
    caller_reads = {}  # vma -> {"f32": n, "f64": n, "v0": n, "calls": n}

    for vma, sz, _ in all_fns:
        if MAIN_RSP_START <= vma < MAIN_RSP_END:
            continue
        f0 = vma_to_foff(vma)
        nw = sz // 4
        words = [int.from_bytes(rom[f0 + 4 * i : f0 + 4 * i + 4], "big") for i in range(nw)]
        for i, w in enumerate(words):
            if (w >> 26) != 0x03:
                continue
            tgt = to_canonical_vma(((vma + 4 * i) & 0xF0000000) | ((w & 0x03FFFFFF) << 2))
            if tgt not in db.fn_names:
                continue
            st = caller_reads.setdefault(tgt, {"f32": 0, "f64": 0, "v0": 0, "calls": 0})
            st["calls"] += 1
            f0_live = True
            v0_live = True
            for j in range(i + 2, min(nw, i + 32)):
                wj = words[j]
                rg, wg, _ = insn_gpr_effects(wj)
                rf, wf, _ = insn_fpr_effects(wj)
                if f0_live:
                    if 0 in rf:
                        st["f64" if rf[0] == "d" else "f32"] += 1
                        f0_live = False
                    elif 0 in wf:
                        f0_live = False
                if v0_live:
                    if 2 in rg:
                        st["v0"] += 1
                        v0_live = False
                    elif 2 in wg:
                        v0_live = False
                opj = (wj >> 26) & 0x3F
                if opj in (0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17) or (opj == 0 and (wj & 0x3F) in (0x08, 0x09)):
                    break

    sigs = {}
    for vma, sz, nm in all_fns:
        if MAIN_RSP_START <= vma < MAIN_RSP_END:
            continue
        f0 = vma_to_foff(vma)
        nw = sz // 4
        words = [int.from_bytes(rom[f0 + 4 * i : f0 + 4 * i + 4], "big") for i in range(nw)]
        writes_v0 = False
        writes_f0 = None
        reads_a = set()
        reads_f12_14 = {}
        written_g = set()
        written_f = set()
        for w in words[:min(nw, 64)]:
            rg, wg, _ = insn_gpr_effects(w)
            rf, wf, mtc1 = insn_fpr_effects(w)
            if 2 in wg:
                writes_v0 = True
            if 0 in wf:
                writes_f0 = "f64" if wf[0] == "d" else "f32"
            for r in rg:
                if 4 <= r <= 7 and r not in written_g:
                    reads_a.add(r)
            for fr, fk in rf.items():
                if fr in (12, 14) and fr not in written_f:
                    reads_f12_14[fr] = "f64" if fk == "d" else "f32"
            written_g |= wg
            written_f |= set(wf.keys())

        cr = caller_reads.get(vma, {})
        if cr.get("f64", 0) > 0 and writes_f0:
            ret = "f64"
            ret_proven = True
        elif cr.get("f32", 0) > 0 and writes_f0:
            ret = "f32"
            ret_proven = True
        elif cr.get("v0", 0) > 0:
            ret = "s32"
            ret_proven = True
        elif not writes_v0 and not writes_f0 and cr.get("calls", 0) >= 1:
            ret = "void"
            ret_proven = True
        else:
            ret = "s32" if writes_v0 else "void"
            ret_proven = False

        # Infer basic params if leading float args exist
        params = []
        if 12 in reads_f12_14 and 4 not in reads_a:
            params.append(reads_f12_14[12])
            if 14 in reads_f12_14 and 6 not in reads_a:
                params.append(reads_f12_14[14])
        elif reads_a:
            max_a = max(reads_a)
            for r in range(4, max_a + 1):
                params.append("s32")
        decl = f"extern {ret} {nm}({', '.join(params) if params else ''});"
        sigs[vma] = {"ret": ret, "ret_proven": ret_proven, "params": params, "decl": decl}
    return sigs
