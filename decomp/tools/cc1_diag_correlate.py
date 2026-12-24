#!/usr/bin/env python3
"""cc1_diag_correlate.py — White-box GCC 2.95.2 cc1_diag log, RTL dump, & PC-to-C-line correlator.

Parses:
  - cc1_diag.log (`ALIAS`, `LOOP_INV`, `LOOP_MOVE`, `LREG_TIE`, `LREG_ALLOC`,
                  `GREG_ALLOC`, `SCHED2_TIE`, `SCHED2_DEP`, `SCHED2_BLOCK`)
  - GCC RTL dumps (`.lreg`, `.greg`, `.sched2`)
  - Debug stabs (`-g` + `objdump -G`) for exact PC -> C source line + variable -> hard/pseudo-reg mapping

Preserves full compatibility with `ijim_workbench.summarize_cc1_diag(diag_info)` and `test_snowboardkids_ports.py` T28.
"""

import argparse
from collections import Counter
import os
import re
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)

import sn64_cc_wrap as ccw

OBJDUMP = os.path.join(ccw.BINUTILS, "mips-linux-gnu-objdump")
LD = os.path.join(ccw.BINUTILS, "mips-linux-gnu-ld")

GPR_ALIASES = {
    "$0": 0, "$zero": 0, "$1": 1, "$at": 1, "$2": 2, "$v0": 2, "$3": 3, "$v1": 3,
    "$4": 4, "$a0": 4, "$5": 5, "$a1": 5, "$6": 6, "$a2": 6, "$7": 7, "$a3": 7,
    "$8": 8, "$t0": 8, "$9": 9, "$t1": 9, "$10": 10, "$t2": 10, "$11": 11, "$t3": 11,
    "$12": 12, "$t4": 12, "$13": 13, "$t5": 13, "$14": 14, "$t6": 14, "$15": 15, "$t7": 15,
    "$16": 16, "$s0": 16, "$17": 17, "$s1": 17, "$18": 18, "$s2": 18, "$19": 19, "$s3": 19,
    "$20": 20, "$s4": 20, "$21": 21, "$s5": 21, "$22": 22, "$s6": 22, "$23": 23, "$s7": 23,
    "$24": 24, "$t8": 24, "$25": 25, "$t9": 25, "$26": 26, "$k0": 26, "$27": 27, "$k1": 27,
    "$28": 28, "$gp": 28, "$29": 29, "$sp": 29, "$30": 30, "$fp": 30, "$s8": 30,
    "$31": 31, "$ra": 31,
}
HARD_NUM_TO_ABI = {
    0: "$zero", 1: "$at", 2: "$v0", 3: "$v1", 4: "$a0", 5: "$a1", 6: "$a2", 7: "$a3",
    8: "$t0", 9: "$t1", 10: "$t2", 11: "$t3", 12: "$t4", 13: "$t5", 14: "$t6", 15: "$t7",
    16: "$s0", 17: "$s1", 18: "$s2", 19: "$s3", 20: "$s4", 21: "$s5", 22: "$s6", 23: "$s7",
    24: "$t8", 25: "$t9", 26: "$k0", 27: "$k1", 28: "$gp", 29: "$sp", 30: "$fp", 31: "$ra",
}
for _fi in range(32):
    GPR_ALIASES[f"$f{_fi}"] = 32 + _fi
    HARD_NUM_TO_ABI[32 + _fi] = f"$f{_fi}"

ALIAS_RE = re.compile(r"^ALIAS pass=(\S+) kind=(\S+) dep=(\d+) why=(\S+) mem=\[(.*?)\] x=\[(.*?)\]$")
LINV_RE = re.compile(r"^LOOP_INV action=reject why=(\S+) (.*)$")
LMOV_RE = re.compile(
    r"^LOOP_MOVE insn=(\d+) reg=(\d+) life=(\d+) savings=(-?\d+) thresh=(-?\d+) need=(\d+) moved=(\d+) why=(\S+)$"
)
GREG_RE = re.compile(
    r"^GREG_ALLOC rank=(-?\d+) allocno=(\d+) reg=(\d+) mode=(\S+) pri=(-?\d+) "
    r"refs=(\d+) len=(-?\d+) calls=(\d+) assigned=(\S+) alt=(\d+) retry=(\d+) why=(\S+)$"
)
LREG_TIE_RE = re.compile(
    r"^LREG_TIE bb=(\d+) phase=(\S+) q1=(\d+) regs1=\[(.*?)\] pri1=(-?\d+) "
    r"q2=(\d+) regs2=\[(.*?)\] pri2=(-?\d+) tie_by=(\S+)$"
)
LREG_ALLOC_RE = re.compile(
    r"^LREG_ALLOC bb=(\d+) rank=(\d+) qty=(\d+) regs=\[(.*?)\] mode=(\S+) pri=(-?\d+) "
    r"refs=(\d+) birth=(-?\d+) death=(-?\d+) calls=(\d+) class=(\S+) chosen=(\S+) "
    r"alts=\[(.*?)\] sugg=\[(.*?)\] phase=(\S+) why=(\S+)$"
)
SCHED2_TIE_RE = re.compile(
    r"^SCHED2_TIE bb=(\d+) clock=(\d+) chosen=(\d+) pri=(-?\d+) luid=(\d+) cls=(\d+) "
    r"tie_by=(\S+) last=(-?\d+) insn=\[(.*?)\] tied=\[(.*?)\]$"
)
SCHED2_DEP_RE = re.compile(
    r"^SCHED2_DEP bb=(\d+) clock=(\d+) insn=(\d+) blocked=(\d+) kind=(\S+) cost=(\d+) "
    r"rem_refs=(\d+) insn_pat=\[(.*?)\] blocked_pat=\[(.*?)\]$"
)
SCHED2_BLOCK_RE = re.compile(
    r"^SCHED2_BLOCK bb=(\d+) clock=(\d+) uid=(\d+) luid=(\d+) pri=(-?\d+) "
    r"reason=(\S+) cost=(\d+) insn=\[(.*?)\]$"
)


def reg_tok_to_hard(tok: str):
    """Map GCC reg token ($2, $v0, $f2, r18) to GCC hard regno 0..63, or None."""
    if not tok:
        return None
    t = tok.strip()
    if t in GPR_ALIASES:
        return GPR_ALIASES[t]
    if t.startswith("r") and t[1:].isdigit():
        rn = int(t[1:])
        return rn if rn < 64 else None
    if t.startswith("$") and t[1:].isdigit():
        rn = int(t[1:])
        return rn if rn < 32 else None
    return None


def hard_to_display(hreg: int) -> str:
    if hreg is None:
        return "?"
    if hreg < 32:
        return f"${hreg}/{HARD_NUM_TO_ABI.get(hreg, f'${hreg}')}"
    return f"$f{hreg - 32}"


def parse_cc1_diag_log(log_path: str) -> dict:
    """Parse all white-box events emitted by cc1_diag into structured lists/counters."""
    out = {
        "alias_dep1": Counter(),
        "alias_dep0": Counter(),
        "loop_inv_rej": Counter(),
        "loop_moves": [],
        "greg_rows": [],
        "lreg_ties": [],
        "lreg_allocs": [],
        "sched2_ties": [],
        "sched2_deps": [],
        "sched2_blocks": [],
    }
    if not log_path or not os.path.exists(log_path):
        return out

    fn_idx = 0
    last_rk = -1
    for ln in open(log_path, errors="replace").read().splitlines():
        ma = ALIAS_RE.match(ln)
        if ma:
            p_nm, k_nm, dep_s, why_s, mem_s, x_s = ma.groups()
            if dep_s == "1":
                out["alias_dep1"][(p_nm, k_nm, why_s, mem_s, x_s)] += 1
            else:
                out["alias_dep0"][why_s] += 1
            continue
        mi = LINV_RE.match(ln)
        if mi:
            out["loop_inv_rej"][(mi.group(1), mi.group(2))] += 1
            continue
        mm = LMOV_RE.match(ln)
        if mm:
            out["loop_moves"].append(tuple(mm.groups()))
            continue
        mg = GREG_RE.match(ln)
        if mg:
            rk, ano, regno, mode, pri, refs, llen, calls, asgn, alt, retry, why_p = mg.groups()
            rk_i = int(rk)
            if rk_i < last_rk:
                fn_idx += 1
            last_rk = rk_i
            out["greg_rows"].append(
                (fn_idx, rk_i, int(ano), int(regno), mode, int(pri), int(refs), int(llen), int(calls), asgn, int(alt), int(retry), why_p)
            )
            continue
        mlt = LREG_TIE_RE.match(ln)
        if mlt:
            bb, ph, q1, r1s, p1, q2, r2s, p2, tb = mlt.groups()
            out["lreg_ties"].append({
                "bb": int(bb), "phase": ph,
                "q1": int(q1), "regs1": [int(x[1:]) for x in r1s.split(",") if x.startswith("r") and x[1:].isdigit()], "pri1": int(p1),
                "q2": int(q2), "regs2": [int(x[1:]) for x in r2s.split(",") if x.startswith("r") and x[1:].isdigit()], "pri2": int(p2),
                "tie_by": tb, "regs1_raw": r1s, "regs2_raw": r2s,
            })
            continue
        mla = LREG_ALLOC_RE.match(ln)
        if mla:
            bb, rk, q, rs, mode, pri, refs, birth, death, calls, cls, chosen, alts, sugg, ph, why_l = mla.groups()
            out["lreg_allocs"].append({
                "bb": int(bb), "rank": int(rk), "qty": int(q),
                "regs": [int(x[1:]) for x in rs.split(",") if x.startswith("r") and x[1:].isdigit()],
                "regs_raw": rs, "mode": mode, "pri": int(pri), "refs": int(refs),
                "birth": int(birth), "death": int(death), "calls": int(calls),
                "class": cls, "chosen": chosen, "chosen_hard": reg_tok_to_hard(chosen),
                "alts": [a for a in alts.split(",") if a],
                "sugg": [s for s in sugg.split(",") if s],
                "phase": ph, "why": why_l,
            })
            continue
        mst = SCHED2_TIE_RE.match(ln)
        if mst:
            bb, clk, chosen, pri, luid, cls, tb, last_u, ipat, tied_s = mst.groups()
            tied_list = []
            for item in tied_s.split("|"):
                if not item:
                    continue
                parts = item.split(":", 4)
                if len(parts) == 5:
                    tied_list.append({
                        "uid": int(parts[0]), "pri": int(parts[1]),
                        "luid": int(parts[2]), "cls": int(parts[3]), "pat": parts[4],
                    })
            out["sched2_ties"].append({
                "bb": int(bb), "clock": int(clk), "chosen": int(chosen), "pri": int(pri),
                "luid": int(luid), "cls": int(cls), "tie_by": tb, "last": int(last_u),
                "pat": ipat, "tied": tied_list,
            })
            continue
        msd = SCHED2_DEP_RE.match(ln)
        if msd:
            bb, clk, uid, b_uid, kind, cost, rem, ipat, bpat = msd.groups()
            out["sched2_deps"].append({
                "bb": int(bb), "clock": int(clk), "insn": int(uid), "blocked": int(b_uid),
                "kind": kind, "cost": int(cost), "rem_refs": int(rem),
                "insn_pat": ipat, "blocked_pat": bpat,
            })
            continue
        msb = SCHED2_BLOCK_RE.match(ln)
        if msb:
            bb, clk, uid, luid, pri, reason, cost, ipat = msb.groups()
            out["sched2_blocks"].append({
                "bb": int(bb), "clock": int(clk), "uid": int(uid), "luid": int(luid),
                "pri": int(pri), "reason": reason, "cost": int(cost), "pat": ipat,
            })
    return out


def _parse_rtl_insns(txt: str) -> list:
    """Extract (uid, code, regnos, body_text) from a GCC RTL dump."""
    insns = []
    cur_uid = None
    cur_code = None
    cur_lines = []
    hdr_re = re.compile(r"^\((insn|jump_insn|call_insn)\s+(\d+)\s+")
    reg_re = re.compile(r"\(reg(?:/[a-z])?:\w+\s+(\d+)")
    for ln in txt.splitlines():
        m = hdr_re.match(ln)
        if m:
            if cur_uid is not None:
                body = "\n".join(cur_lines)
                regs = sorted({int(x) for x in reg_re.findall(body)})
                insns.append({"uid": cur_uid, "code": cur_code, "regs": regs, "body": body})
            cur_code, cur_uid = m.group(1), int(m.group(2))
            cur_lines = [ln]
        elif cur_uid is not None:
            cur_lines.append(ln)
            if ln == "" or ln.startswith((";;", "(note ", "(code_label ", "(barrier ")):
                body = "\n".join(cur_lines[:-1])
                regs = sorted({int(x) for x in reg_re.findall(body)})
                insns.append({"uid": cur_uid, "code": cur_code, "regs": regs, "body": body})
                cur_uid = None
                cur_lines = []
    if cur_uid is not None:
        body = "\n".join(cur_lines)
        regs = sorted({int(x) for x in reg_re.findall(body)})
        insns.append({"uid": cur_uid, "code": cur_code, "regs": regs, "body": body})
    return insns


def parse_rtl_dumps(rtl_dumps: dict) -> dict:
    """Parse .lreg, .greg, .sched2 RTL dumps for pseudo-reg metadata, renumbering, and insn UIDs."""
    info = {
        "lreg_meta": {},
        "reg_renumber": {},
        "hard_to_pseudos": {},
        "uid_to_pseudos": {},
        "sched2_insns": [],
        "uid_to_sched2": {},
    }
    if not rtl_dumps:
        return info

    reg_desc_re = re.compile(r"^Register\s+(\d+)\s+used\s+(\d+)\s+times.*?;\s*(.*)$")
    reg_asgn_re = re.compile(r"^;;\s+Register\s+(\d+)\s+in\s+(\d+)\.")

    for pass_nm in ("lreg", "greg"):
        dp = rtl_dumps.get(pass_nm)
        if not dp or not os.path.exists(dp):
            continue
        txt = open(dp, errors="replace").read()
        for ln in txt.splitlines():
            if pass_nm == "lreg":
                md = reg_desc_re.match(ln)
                if md:
                    pr = int(md.group(1))
                    desc = md.group(3).strip()
                    info["lreg_meta"][pr] = {
                        "uses": int(md.group(2)),
                        "user_var": ("user var" in desc),
                        "pointer": ("pointer" in desc),
                        "desc": desc,
                    }
            ma = reg_asgn_re.match(ln)
            if ma:
                pr, hr = int(ma.group(1)), int(ma.group(2))
                info["reg_renumber"][pr] = hr
        for insn in _parse_rtl_insns(txt):
            pseudos = [r for r in insn["regs"] if r >= 64]
            if pseudos:
                prev = info["uid_to_pseudos"].get(insn["uid"], [])
                for pr in pseudos:
                    if pr not in prev:
                        prev.append(pr)
                info["uid_to_pseudos"][insn["uid"]] = prev

    for pr, hr in sorted(info["reg_renumber"].items()):
        info["hard_to_pseudos"].setdefault(hr, []).append(pr)

    sp = rtl_dumps.get("sched2")
    if sp and os.path.exists(sp):
        stxt = open(sp, errors="replace").read()
        insns = _parse_rtl_insns(stxt)
        info["sched2_insns"] = insns
        for idx, insn in enumerate(insns):
            insn["sched_idx"] = idx
            info["uid_to_sched2"][insn["uid"]] = insn
    return info


def _dbx_reg_to_hard(dbx_reg: int):
    """Map GCC 2.95.2 MIPS DBX register number (GP_DBX_FIRST=0, FP_DBX_FIRST=38) to GCC hard regno."""
    if 0 <= dbx_reg < 32:
        return dbx_reg
    if 38 <= dbx_reg < 70:
        return 32 + (dbx_reg - 38)
    return None


def build_debug_line_var_map(
    c_path: str,
    profile: str,
    include_dirs=(),
    defines=(),
    sec_name: str = ".text",
) -> dict:
    """Compile c_path with -g (preserving line markers) and extract SLINE + RSYM/PSYM stabs."""
    res = {"ok": False, "sline": [], "vars": [], "insns": [], "src_lines": []}
    if not c_path or not os.path.exists(c_path):
        return res
    spec = ccw.PROFILES.get(profile)
    if not spec or spec["kind"] != "gcc":
        return res
    cc_key = spec["cc"]
    cc_map = {
        "sn64": ccw.SN64_CC1, "v3fz": ccw.V3FZ_CC1, "wbest": ccw.WBEST_CC1,
        "gcc281": ccw.GCC281_CC1, "kmc": ccw.KMC_CC1, "egcs": ccw.EGCS_CC1,
        "egcs11b": ccw.EGCS11B_CC1, "egcs111": ccw.EGCS111_CC1,
        "gcc295": ccw.GCC295_CC1, "gcc295_fpfix": ccw.GCC295_FPFIX_CC1,
        "gcc295_w32": ccw.GCC295_W32_CC1,
    }
    cc1 = cc_map.get(cc_key)
    if not cc1 or not os.path.exists(cc1):
        return res

    res["src_lines"] = open(c_path, errors="replace").read().splitlines()
    env = dict(os.environ, LD_LIBRARY_PATH=ccw.LIBDIR)
    if cc_key == "v3fz":
        env["SN_ZEROFRAME"] = "1"
    elif cc_key == "wbest":
        env.update({"SN_ZEROFRAME": "1", "RM81_FPROUTE": "1", "RM81_STROUTE": "1", "RM81_SCRATCH": "1", "RM83_CALLS": "hi1"})

    rodata_fp = ccw._load_rodata_fp_for_source(c_path)
    with tempfile.TemporaryDirectory(prefix="diag_dbg_") as td:
        ip = os.path.join(td, "in.i")
        rs = os.path.join(td, "raw.s")
        ns = os.path.join(td, "norm.s")
        op = os.path.join(td, "dbg.o")

        # Omit -P so cpp preserves `# <line> "<file>"` markers for exact .c line numbers in .stabn.
        cpp_cmd = ["cpp", "-undef", "-D__GNUC__=2", "-D_MIPS_SZINT=32", "-D_MIPS_SZLONG=32", "-D_MIPS_SZPTR=32"]
        for inc in include_dirs:
            cpp_cmd.extend(["-I", inc])
        for d in defines:
            cpp_cmd.append(f"-D{d}")
        cpp_cmd.extend([c_path, "-o", ip])
        r_cpp = subprocess.run(cpp_cmd, capture_output=True, text=True)
        if r_cpp.returncode != 0:
            return res

        rodata_fp_for_asm = rodata_fp
        rodata_fp_syms = None
        if cc_key in ("gcc295", "egcs11b", "egcs111") and spec.get("rodata_fp_extern"):
            i_txt = open(ip, "r").read()
            new_i, fp_ok = ccw.rewrite_rodata_fp_to_externs(i_txt, rodata_fp)
            if not fp_ok:
                return res
            open(ip, "w").write(new_i)
            rodata_fp_for_asm = None
            if spec.get("rodata_fp_li_s") and rodata_fp and rodata_fp.get("s"):
                rodata_fp_syms = {s for syms in rodata_fp["s"].values() for s in syms}

        r_cc1 = subprocess.run(
            [cc1, "-quiet", "-g", "-G", "0"] + list(spec["cc_flags"]) + [ip, "-o", rs],
            capture_output=True, text=True, env=env,
        )
        if r_cc1.returncode != 0 or not os.path.exists(rs):
            return res

        raw_asm = open(rs, "r").read()
        if spec.get("asn64"):
            raw_asm = ccw.apply_asn64_rules(raw_asm)
        asm_txt = ccw.fixup_sn64_asm(
            raw_asm,
            section_name=sec_name,
            flt_at=bool(spec.get("flt_at", False)),
            cop1_nop=bool(spec.get("cop1_nop", False)),
            rodata_fp=rodata_fp_for_asm,
            rodata_fp_syms=rodata_fp_syms,
            flt_at_trunc=bool(spec.get("flt_at_trunc", False)),
            li_fp_to_rodata=bool(spec.get("li_fp_to_rodata", False)),
        )
        open(ns, "w").write(asm_txt)

        gas_arch = spec.get("gas_arch", "vr4300")
        if gas_arch == "vr4300":
            gas_cmd = [ccw.GAS, "-EB", "-march=vr4300", "-mtune=vr4300", "-mabi=32", "-G", "0", "-g"] + list(spec.get("gas_flags", []))
        else:
            gas_cmd = [ccw.GAS, "-EB", f"-march={gas_arch}", "-mabi=32", "-G", "0", "-g"] + list(spec.get("gas_flags", []))
        gas_cmd.extend(["-o", op, ns])
        if subprocess.run(gas_cmd, capture_output=True, text=True, env=env).returncode != 0:
            return res

        stab_out = subprocess.check_output([OBJDUMP, "-G", op], text=True, env=env, errors="replace")
        dis_out = subprocess.check_output([OBJDUMP, "-d", op], text=True, env=env, errors="replace")

    stab_re = re.compile(r"^\d+\s+(\S+)\s+\d+\s+(-?\d+)\s+([0-9a-fA-F]+)\s+\d+(?:\s+(.*))?$")
    sline = []
    pending_vars = []
    scope_stack = []
    vars_out = []
    fn_end = 0x7FFFFFFF
    for ln in stab_out.splitlines():
        m = stab_re.match(ln.strip())
        if not m:
            continue
        stype, desc_s, val_s, name_s = m.group(1), int(m.group(2)), int(m.group(3), 16), (m.group(4) or "").strip()
        if stype == "SLINE":
            sline.append((val_s, desc_s))
        elif stype == "FUN":
            if name_s:
                pending_vars = []
                scope_stack = []
            else:
                fn_end = val_s
        elif stype in ("RSYM", "PSYM", "LSYM") and name_s and ":" in name_s:
            vname, vkind = name_s.split(":", 1)
            if vkind.startswith(("t", "T")):
                continue
            is_reg = stype == "RSYM" or vkind.startswith("r") or (stype == "PSYM" and vkind.startswith("P"))
            hreg = _dbx_reg_to_hard(val_s) if is_reg else None
            if is_reg and hreg is None:
                continue
            entry = {
                "name": vname,
                "kind": stype,
                "line": desc_s,
                "hard_reg": hreg,
                "reg_name": hard_to_display(hreg) if hreg is not None else f"sp+{val_s}",
                "start_off": 0,
                "end_off": fn_end,
            }
            pending_vars.append(entry)
        elif stype == "LBRAC":
            scope_stack.append((val_s, list(pending_vars)))
            pending_vars = []
        elif stype == "RBRAC" and scope_stack:
            s_off, pvars = scope_stack.pop()
            for pv in pvars:
                pv["start_off"] = s_off
                pv["end_off"] = val_s
                vars_out.append(pv)
    for pv in pending_vars:
        vars_out.append(pv)
    while scope_stack:
        s_off, pvars = scope_stack.pop()
        for pv in pvars:
            pv["start_off"] = s_off
            vars_out.append(pv)

    insn_re = re.compile(r"^\s*([0-9a-f]+):\s+[0-9a-f]{8}\s+(.*)$")
    insns = []
    for ln in dis_out.splitlines():
        m = insn_re.match(ln)
        if m:
            insns.append((int(m.group(1), 16), re.sub(r"\s+", " ", m.group(2).strip())))

    sline.sort(key=lambda x: x[0])
    res.update({"ok": True, "sline": sline, "vars": vars_out, "insns": insns})
    return res


def _lookup_c_line(sline: list, off: int):
    best = None
    for s_off, ln in sline:
        if s_off <= off:
            best = ln
        else:
            break
    return best


ABI_BARE_TO_HARD = {k[1:]: v for k, v in GPR_ALIASES.items() if not k[1:].isdigit()}
INSN_REG_RE = re.compile(
    r"(?<![A-Za-z0-9_])(?:\$f\d+|\$\d+|"
    + "|".join(sorted(ABI_BARE_TO_HARD.keys(), key=len, reverse=True))
    + r")(?![A-Za-z0-9_])"
)


def _extract_insn_hard_regs(insn_txt: str) -> list:
    regs = []
    # Strip immediate hex/dec tokens? Regex boundary avoids 0x...; only match register tokens
    # Skip mnemonic (first token) so e.g. 'b' or 'j' never collides (none are in ABI_BARE_TO_HARD anyway).
    parts = (insn_txt or "").split(None, 1)
    ops = parts[1] if len(parts) > 1 else ""
    for tok in INSN_REG_RE.findall(ops):
        hr = reg_tok_to_hard(tok if tok.startswith("$") else ("$" + tok))
        if hr is not None and hr not in (0, 29, 31) and hr not in regs:
            regs.append(hr)
    return regs


def _disassemble_words(raw_bytes: bytes, base_vma: int = 0) -> list:
    """Disassemble big-endian MIPS words 1:1 per 4-byte offset (no label shifts)."""
    if not raw_bytes:
        return []
    env = dict(os.environ, LD_LIBRARY_PATH=ccw.LIBDIR)
    with tempfile.TemporaryDirectory(prefix="disw_") as td:
        bp = os.path.join(td, "code.bin")
        open(bp, "wb").write(raw_bytes)
        out = subprocess.check_output(
            [OBJDUMP, "-D", "-b", "binary", "-m", "mips:4000", "-EB", f"--adjust-vma=0x{base_vma:x}", bp],
            text=True, env=env, errors="replace",
        )
    res = []
    insn_re = re.compile(r"^\s*([0-9a-f]+):\s+[0-9a-f]{8}\s+(.*)$")
    for ln in out.splitlines():
        m = insn_re.match(ln)
        if m:
            res.append((int(m.group(1), 16) - base_vma, int(m.group(1), 16), re.sub(r"\s+", " ", m.group(2).strip())))
    return res


def _find_matching_sched2_events(
    off: int,
    insn_txt: str,
    hregs: list,
    rtl_info: dict,
    log_data: dict,
    total_bytes: int,
) -> dict:
    """Match an instruction offset & registers against .sched2 UIDs and SCHED2_TIE/DEP/BLOCK."""
    ties = log_data.get("sched2_ties", [])
    deps = log_data.get("sched2_deps", [])
    blocks = log_data.get("sched2_blocks", [])
    matched_ties = []
    matched_deps = []
    matched_blocks = []

    reg_pats = set()
    for hr in hregs:
        if hr < 32:
            reg_pats.add(f"${hr}")
            reg_pats.add(f"r{hr}")
        else:
            reg_pats.add(f"$f{hr - 32}")

    def _pat_score(pat: str) -> int:
        sc = 0
        for rp in reg_pats:
            if re.search(rf"(?<![A-Za-z0-9_]){re.escape(rp)}(?![0-9])", pat):
                sc += 2
        # Bonus if immediate/offset from insn_txt appears in pat
        for num in re.findall(r"(?<![A-Za-z0-9_])\d+(?![A-Za-z0-9_])", insn_txt or ""):
            if int(num) >= 8 and re.search(rf"(?<![0-9]){re.escape(num)}(?![0-9])", pat):
                sc += 3
        return sc

    # Also locate approximate UIDs via .sched2 relative instruction index
    s2_insns = rtl_info.get("sched2_insns", [])
    approx_uids = set()
    if s2_insns and total_bytes > 0:
        est_idx = int((off / max(4, total_bytes)) * len(s2_insns))
        lo = max(0, est_idx - 10)
        hi = min(len(s2_insns), est_idx + 11)
        for si in s2_insns[lo:hi]:
            if any(hr in si["regs"] for hr in hregs) or not hregs:
                approx_uids.add(si["uid"])

    scored_ties = []
    for t in ties:
        sc = max([_pat_score(t["pat"])] + [_pat_score(ti["pat"]) for ti in t["tied"]])
        in_win = (t["chosen"] in approx_uids or any(ti["uid"] in approx_uids for ti in t["tied"]))
        if (in_win or not approx_uids) and sc > 0:
            scored_ties.append((-(sc + (4 if _pat_score(t["pat"]) > 0 else 0)), t))
    scored_ties.sort(key=lambda x: x[0])
    matched_ties = [t for _, t in scored_ties]

    for b in blocks:
        if (b["uid"] in approx_uids or not approx_uids) and _pat_score(b["pat"]) > 0:
            matched_blocks.append(b)

    for d in deps:
        if (d["insn"] in approx_uids or d["blocked"] in approx_uids):
            if _pat_score(d["insn_pat"]) > 0 or _pat_score(d["blocked_pat"]) > 0:
                matched_deps.append(d)

    return {
        "approx_uids": sorted(approx_uids)[:6],
        "ties": matched_ties[:4],
        "deps": matched_deps[:4],
        "blocks": matched_blocks[:3],
    }


def _find_matching_regalloc_events(hregs: list, rtl_info: dict, log_data: dict) -> dict:
    """Map hard regs -> pseudo-regs -> LREG_ALLOC / LREG_TIE / GREG_ALLOC records."""
    hset = set(hregs)
    pseudos = []
    for hr in hregs:
        for pr in rtl_info.get("hard_to_pseudos", {}).get(hr, []):
            if pr not in pseudos:
                pseudos.append(pr)
    for la in log_data.get("lreg_allocs", []):
        if la["chosen_hard"] in hset:
            for pr in la["regs"]:
                if pr not in pseudos:
                    pseudos.append(pr)
    for g in log_data.get("greg_rows", []):
        if reg_tok_to_hard(g[9]) in hset and g[3] not in pseudos:
            pseudos.append(g[3])

    pset = set(pseudos)
    lreg_hits = []
    for la in log_data.get("lreg_allocs", []):
        if (la["chosen_hard"] in hset) or (pset & set(la["regs"])):
            lreg_hits.append(la)
    lreg_ties = []
    for lt in log_data.get("lreg_ties", []):
        if (pset & set(lt["regs1"])) or (pset & set(lt["regs2"])):
            lreg_ties.append(lt)
    greg_hits = []
    for g in log_data.get("greg_rows", []):
        # g = (fn_idx, rk, ano, regno, mode, pri, refs, llen, calls, asgn, alt, retry, why)
        if g[3] in pset or reg_tok_to_hard(g[9]) in hset:
            greg_hits.append(g)
    return {
        "pseudos": pseudos[:12],
        "lreg_allocs": lreg_hits[:6],
        "lreg_ties": lreg_ties[:4],
        "greg_allocs": greg_hits[:6],
    }


def correlate_divergent_pcs(
    diag_info: dict,
    log_data: dict,
    rtl_info: dict,
    dbg_map: dict,
    divergent_pcs=None,
    retail_bytes: bytes = None,
    cand_bytes: bytes = None,
    cand_vma: int = None,
    max_pcs: int = 12,
) -> list:
    """Correlate divergent PCs -> C source lines + C vars + pseudo-regs + sched2/lreg/greg events."""
    sline = dbg_map.get("sline", []) if dbg_map.get("ok") else []
    dbg_vars = dbg_map.get("vars", []) if dbg_map.get("ok") else []
    src_lines = dbg_map.get("src_lines", [])
    dbg_insns = dbg_map.get("insns", [])
    total_bytes = len(cand_bytes) if cand_bytes else (dbg_insns[-1][0] + 4 if dbg_insns else 0)

    if divergent_pcs is None and retail_bytes is not None and cand_bytes is not None:
        vma0 = cand_vma or 0
        r_dis = _disassemble_words(retail_bytes, vma0)
        c_dis = _disassemble_words(cand_bytes, vma0)
        divergent_pcs = []
        n_words = max(len(retail_bytes), len(cand_bytes)) // 4
        for wi in range(n_words):
            off = wi * 4
            rw = retail_bytes[off:off + 4]
            cw = cand_bytes[off:off + 4]
            if rw != cw:
                r_txt = r_dis[wi][2] if wi < len(r_dis) else "<missing>"
                c_txt = c_dis[wi][2] if wi < len(c_dis) else "<missing>"
                divergent_pcs.append((off, vma0 + off, r_txt, c_txt))

    results = []
    for item in (divergent_pcs or [])[:max_pcs]:
        off, pc, r_txt, c_txt = item
        c_line = _lookup_c_line(sline, off) if sline else None
        c_src = src_lines[c_line - 1].strip() if (c_line and 1 <= c_line <= len(src_lines)) else ""
        hregs = _extract_insn_hard_regs(c_txt)
        for hr in _extract_insn_hard_regs(r_txt):
            if hr not in hregs:
                hregs.append(hr)

        active_vars = []
        for hr in hregs:
            hits = [
                v for v in dbg_vars
                if v["hard_reg"] == hr and v["start_off"] <= off <= v["end_off"]
            ]
            if not hits:
                hits = [v for v in dbg_vars if v["hard_reg"] == hr]
            for v in hits:
                tag = f"{v['name']}({hard_to_display(hr)}@{v['line']})"
                if tag not in active_vars:
                    active_vars.append(tag)

        s2 = _find_matching_sched2_events(off, c_txt, hregs, rtl_info, log_data, total_bytes)
        ra = _find_matching_regalloc_events(hregs, rtl_info, log_data)
        results.append({
            "off": off,
            "pc": pc,
            "retail_insn": r_txt,
            "cand_insn": c_txt,
            "c_line": c_line,
            "c_src": c_src,
            "hard_regs": [hard_to_display(hr) for hr in hregs],
            "vars": active_vars,
            "pseudos": ra["pseudos"],
            "lreg_allocs": ra["lreg_allocs"],
            "lreg_ties": ra["lreg_ties"],
            "greg_allocs": ra["greg_allocs"],
            "sched2_ties": s2["ties"],
            "sched2_deps": s2["deps"],
            "sched2_blocks": s2["blocks"],
        })
    return results


def summarize_cc1_diag(
    diag_info: dict,
    max_alias: int = 12,
    max_loop: int = 12,
    max_lreg: int = 16,
    max_sched2: int = 16,
    divergent_pcs=None,
    retail_bytes: bytes = None,
    cand_bytes: bytes = None,
    cand_vma: int = None,
    include_dirs=(),
    defines=(),
    sec_name: str = ".text",
) -> str:
    """Format high-signal white-box summary from cc1_diag.log, RTL dumps, and PC-to-C-line correlation."""
    if not diag_info.get("ok"):
        return f"=== WHITE-BOX CC1 DIAGNOSTICS FAILED ===\n{diag_info.get('error', '')}\n"

    lines = [
        f"=== WHITE-BOX CC1 DIAGNOSTICS (profile={diag_info.get('profile')}, "
        f"cc1_diag={diag_info.get('used_cc1_diag')}, byte_exact={diag_info.get('byte_exact_diag_cc1')}) ==="
    ]
    log_path = diag_info.get("log_path")
    rtl_dumps = diag_info.get("rtl_dumps") or {}
    rtl_info = parse_rtl_dumps(rtl_dumps)
    log_data = parse_cc1_diag_log(log_path) if (log_path and os.path.exists(log_path)) else None

    if log_data is not None:
        alias_dep1 = log_data["alias_dep1"]
        alias_dep0 = log_data["alias_dep0"]
        lines.append(
            f"\n[ALIAS] dep=1 blockers={sum(alias_dep1.values())} ({len(alias_dep1)} unique), "
            f"dep=0 disambiguated={dict(alias_dep0)}"
        )
        for (p_nm, k_nm, why_s, mem_s, x_s), cnt in alias_dep1.most_common(max_alias):
            hint = ""
            if why_s == "same_set_may_alias" and ("st=0" in mem_s or "st=0" in x_s):
                hint = " [HINT: MEM_IN_STRUCT_P=0 / same alias_set -> wrap in struct or check ptr type]"
            lines.append(f"  {cnt:3d}x pass={p_nm} {k_nm} why={why_s} mem=[{mem_s}] x=[{x_s}]{hint}")

        loop_inv_rej = log_data["loop_inv_rej"]
        loop_moves = log_data["loop_moves"]
        rej_tot = sum(loop_inv_rej.values())
        moved_cnt = sum(1 for r in loop_moves if r[6] == "1")
        unmoved = [r for r in loop_moves if r[6] == "0"]
        lines.append(f"\n[LOOP] invariant_rejects={rej_tot} ({len(loop_inv_rej)} unique), movables moved={moved_cnt}/{len(loop_moves)}")
        for (why_i, det_i), cnt in loop_inv_rej.most_common(max_loop):
            lines.append(f"  INV-REJ {cnt:3d}x why={why_i} {det_i}")
        for insn_u, reg_u, life_u, sav_u, th_u, need_u, _, why_m in unmoved[:max_loop]:
            lines.append(f"  UNMOVED insn={insn_u} r{reg_u} life={life_u} sav={sav_u} thresh={th_u} need={need_u} why={why_m}")

        lreg_ties = log_data["lreg_ties"]
        lreg_allocs = log_data["lreg_allocs"]
        lines.append(
            f"\n[LREG_ALLOC] allocs={len(lreg_allocs)}, priority_ties={len(lreg_ties)}"
        )
        for lt in lreg_ties[:max_lreg]:
            u1 = [r for r in lt["regs1"] if rtl_info["lreg_meta"].get(r, {}).get("user_var")]
            u2 = [r for r in lt["regs2"] if rtl_info["lreg_meta"].get(r, {}).get("user_var")]
            u_note = f" user_vars=({u1 or '-'} vs {u2 or '-'})" if (u1 or u2) else ""
            lines.append(
                f"  LREG_TIE bb={lt['bb']} phase={lt['phase']} q{lt['q1']}[{lt['regs1_raw']}] pri={lt['pri1']} "
                f"vs q{lt['q2']}[{lt['regs2_raw']}] pri={lt['pri2']} tie_by={lt['tie_by']}{u_note}"
            )
        tied_q = {(lt["bb"], lt["q1"]) for lt in lreg_ties} | {(lt["bb"], lt["q2"]) for lt in lreg_ties}
        # Show tied / blocked / user-var allocations first, then remaining up to max_lreg
        prioritized_lreg = sorted(
            lreg_allocs,
            key=lambda a: (
                0 if ((a["bb"], a["qty"]) in tied_q or a["why"] in ("sugg_blocked", "spilled_to_greg")) else 1,
                0 if any(rtl_info["lreg_meta"].get(r, {}).get("user_var") for r in a["regs"]) else 1,
                a["bb"],
                a["rank"],
            ),
        )
        for la in prioritized_lreg[:max_lreg]:
            uv = [f"r{r}" for r in la["regs"] if rtl_info["lreg_meta"].get(r, {}).get("user_var")]
            tie_tag = " [TIED]" if (la["bb"], la["qty"]) in tied_q else ""
            uv_tag = f" user_var={','.join(uv)}" if uv else ""
            sugg_s = ",".join(la["sugg"]) if la["sugg"] else "-"
            alts_s = ",".join(la["alts"][:4]) if la["alts"] else "-"
            lines.append(
                f"  bb={la['bb']:2d} rk={la['rank']:2d} q{la['qty']:<2d} [{la['regs_raw']}] {la['mode']:<2s} "
                f"-> {la['chosen']:<4s} (alts=[{alts_s}] sugg=[{sugg_s}]) pri={la['pri']:6d} "
                f"[{la['birth']}..{la['death']}] {la['phase']}/{la['why']}{tie_tag}{uv_tag}"
            )

        greg_rows = list(log_data["greg_rows"])
        lines.append(f"\n[GREG_ALLOC] entries={len(greg_rows)} (priority order; ties <= 500 flagged)")
        greg_rows.sort(key=lambda r: (r[0], r[1], r[2]))
        prev_fn = None
        prev_pri = None
        prev_reg = None
        spills = 0
        for f_i, rk, ano, regno, mode, pri, refs, llen, calls, asgn, alt, retry, why_p in greg_rows:
            if asgn == "SPILLED":
                spills += 1
            tie = (
                f"  <-- PRI TIE w/ r{prev_reg} (d={abs(prev_pri - pri)})"
                if (prev_fn == f_i and prev_pri is not None and abs(prev_pri - pri) <= 500)
                else ""
            )
            lines.append(
                f"  fn={f_i} rk={rk:2d} r{regno:<3d} {mode:<3s} -> {asgn:<7s} pri={pri:7d} refs={refs:2d} len={llen:3d} calls={calls} why={why_p}{tie}"
            )
            prev_fn, prev_pri, prev_reg = f_i, pri, regno
        if spills:
            lines.append(f"  NOTE: {spills} spilled allocno(s) in global_alloc")

        s2_ties = log_data["sched2_ties"]
        s2_deps = log_data["sched2_deps"]
        s2_blocks = log_data["sched2_blocks"]
        tie_by_counts = Counter(t["tie_by"] for t in s2_ties)
        dep_kind_counts = Counter(d["kind"] for d in s2_deps)
        lines.append(
            f"\n[SCHED2] ties={len(s2_ties)} ({dict(tie_by_counts)}), "
            f"unit_blocks={len(s2_blocks)}, dep_events={len(s2_deps)} ({dict(dep_kind_counts)})"
        )
        # Prioritize non-prologue/epilogue ties (insns not touching $sp/$ra/$16-$23 frame saves)
        def _is_frame_tie(t):
            p = t["pat"]
            return ("mem((r29+" in p) and any(x in p for x in ("$31", "$16", "$17", "$18", "$19", "$20", "$21", "$22", "$23", "$fp"))
        non_frame_ties = [t for t in s2_ties if not _is_frame_tie(t)] or s2_ties
        for t in non_frame_ties[:max_sched2]:
            tied_str = ", ".join(f"uid={ti['uid']}(luid={ti['luid']},cls={ti['cls']},{ti['pat']})" for ti in t["tied"][:3])
            lines.append(
                f"  SCHED2_TIE bb={t['bb']:2d} clk={t['clock']:2d} chosen={t['chosen']}(pri={t['pri']},luid={t['luid']},cls={t['cls']}) "
                f"tie_by={t['tie_by']} [{t['pat']}] vs [{tied_str}]"
            )
        for b in s2_blocks[:max_sched2 // 2]:
            lines.append(
                f"  SCHED2_BLOCK bb={b['bb']:2d} clk={b['clock']:2d} uid={b['uid']} pri={b['pri']} reason={b['reason']} cost={b['cost']} [{b['pat']}]"
            )
        nontriv_deps = [d for d in s2_deps if (d["kind"] != "true" or d["cost"] > 1 or d["rem_refs"] > 0)]
        for d in nontriv_deps[:max_sched2 // 2]:
            lines.append(
                f"  SCHED2_DEP bb={d['bb']:2d} clk={d['clock']:2d} {d['insn']}->{d['blocked']} "
                f"kind={d['kind']} cost={d['cost']} rem={d['rem_refs']} [{d['insn_pat']}] <- [{d['blocked_pat']}]"
            )
    else:
        lines.append("\n[cc1_diag.log] not emitted (profile has no cc1_diag binary or log missing)")

    # PC-to-C-line + variable + pseudo-reg correlation
    c_path = diag_info.get("c_path")
    if c_path and os.path.exists(c_path):
        if not include_dirs:
            repo_root = os.path.abspath(os.path.join(HERE, "..", ".."))
            inc_a = os.path.join(repo_root, "rom_build", "include")
            inc_b = os.path.join(repo_root, "rom_build")
            if os.path.isdir(inc_a):
                include_dirs = (inc_a, inc_b)
        dbg_map = build_debug_line_var_map(
            c_path,
            diag_info.get("profile", ""),
            include_dirs=include_dirs,
            defines=defines,
            sec_name=sec_name,
        )
        if dbg_map.get("ok"):
            if divergent_pcs is not None or (retail_bytes is not None and cand_bytes is not None):
                corr = correlate_divergent_pcs(
                    diag_info, log_data or {}, rtl_info, dbg_map,
                    divergent_pcs=divergent_pcs, retail_bytes=retail_bytes,
                    cand_bytes=cand_bytes, cand_vma=cand_vma,
                )
                lines.append(f"\n[PC CORRELATION] divergent_pcs={len(corr)} (source={os.path.basename(c_path)})")
                for c in corr:
                    loc = f"{os.path.basename(c_path)}:{c['c_line']}" if c["c_line"] else f"{os.path.basename(c_path)}:?"
                    lines.append(
                        f"  +0x{c['off']:03x} (0x{c['pc']:08x}) {loc} | retail=`{c['retail_insn']}` | cand=`{c['cand_insn']}`"
                    )
                    if c["c_src"]:
                        lines.append(f"    src: {c['c_src']}")
                    if c["vars"] or c["pseudos"]:
                        lines.append(
                            f"    regs={c['hard_regs']} vars={c['vars'] or ['-']} pseudos={[f'r{p}' for p in c['pseudos']] or ['-']}"
                        )
                    for st in c["sched2_ties"]:
                        t_other = ", ".join(f"{ti['uid']}:{ti['pat']}" for ti in st["tied"][:2])
                        lines.append(
                            f"    -> SCHED2_TIE bb={st['bb']} clk={st['clock']} tie_by={st['tie_by']} "
                            f"chosen={st['chosen']}[{st['pat']}] vs [{t_other}]"
                        )
                    for sd in c["sched2_deps"]:
                        lines.append(
                            f"    -> SCHED2_DEP bb={sd['bb']} clk={sd['clock']} {sd['insn']}->{sd['blocked']} "
                            f"kind={sd['kind']} cost={sd['cost']} rem={sd['rem_refs']}"
                        )
                    for lt in c["lreg_ties"]:
                        lines.append(
                            f"    -> LREG_TIE bb={lt['bb']} q{lt['q1']}[{lt['regs1_raw']}] vs q{lt['q2']}[{lt['regs2_raw']}] pri={lt['pri1']}"
                        )
                    for la in c["lreg_allocs"][:2]:
                        lines.append(
                            f"    -> LREG_ALLOC bb={la['bb']} q{la['qty']}[{la['regs_raw']}] -> {la['chosen']} alts={la['alts'][:4]} why={la['why']}"
                        )
                    for ga in c["greg_allocs"][:2]:
                        lines.append(
                            f"    -> GREG_ALLOC rk={ga[1]} r{ga[3]} -> {ga[9]} pri={ga[5]} why={ga[12]}"
                        )
            else:
                # Summary correlation even without retail diff bytes: show C vars & SLINE coverage
                v_str = ", ".join(f"{v['name']}={v['reg_name']}@{v['line']}" for v in dbg_map["vars"][:12])
                lines.append(
                    f"\n[PC CORRELATION] debug_lines={len(dbg_map['sline'])} sline entries, "
                    f"vars=[{v_str or 'none'}]"
                )

    lines.append(f"\n[RTL DUMPS] dir={diag_info.get('out_dir')}")
    for sfx in ("loop", "combine", "lreg", "greg", "sched2"):
        dp = rtl_dumps.get(sfx)
        if dp and os.path.exists(dp):
            dtxt = open(dp, errors="replace").read()
            lines.append(f"  .{sfx:<7s} lines={dtxt.count(chr(10)):4d} insns={dtxt.count('(insn '):3d} -> {dp}")
    return "\n".join(lines) + "\n"


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("cand", help="Candidate .c file")
    ap.add_argument("--profile", required=True, help="sn64_cc_wrap profile")
    ap.add_argument("--out-dir", required=True, help="Output directory for cc1_diag.log and RTL dumps")
    ap.add_argument("--vma", default=None, help="Optional hex VMA for retail comparison")
    ap.add_argument("--size", type=int, default=None, help="Optional byte size for retail comparison")
    ap.add_argument("--rodata-vma", default=None, help="Optional hex .rodata VMA for mini-link")
    ap.add_argument("--sec", default=".text", help="Target ELF section name (.main.text / .ovl.text / .text)")
    ap.add_argument("--diag-txt", default=None, help="Optional output path for formatted summary")
    args = ap.parse_args()

    decomp_root = os.path.abspath(os.path.join(HERE, ".."))
    repo_root = os.path.abspath(os.path.join(decomp_root, ".."))
    inc_dirs = [os.path.join(decomp_root, "include"), decomp_root]
    info = ccw.run_cc1_whitebox_diag(args.cand, args.profile, args.out_dir, include_dirs=inc_dirs)

    retail_bytes = None
    cand_bytes = None
    vma = int(args.vma, 16) if args.vma else None
    if info.get("ok") and vma is not None and args.size is not None:
        rom_p = os.path.join(repo_root, "rom_orig.z64")
        if os.path.exists(rom_p):
            rom = open(rom_p, "rb").read()
            if 0x40000400 <= vma < 0x4006E770:
                fo = 0x1000 + (vma - 0x40000400)
            elif 0x41000000 <= vma < 0x410DA3B0:
                fo = 0x6F370 + (vma - 0x41000000)
            else:
                fo = None
            if fo is not None:
                retail_bytes = rom[fo:fo + args.size]
            sym_ld_path = os.path.join(decomp_root, "linker", "symbol_addrs.ld")
            sym_ld_lines = open(sym_ld_path).readlines() if os.path.exists(sym_ld_path) else []
            # Also auto-provide any func_XXXXXXXX / D_XXXXXXXX referenced in cand
            defined = set(re.findall(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=", "".join(sym_ld_lines), re.M))
            cand_txt = open(args.cand).read()
            auto_syms = []
            for nm in sorted(set(re.findall(r"\b(?:func|D)_([0-9a-fA-F]{8})\b", cand_txt))):
                for pref in ("func_", "D_"):
                    s = pref + nm
                    if s in cand_txt and s not in defined:
                        auto_syms.append((s, int(nm, 16)))
            env = dict(os.environ, LD_LIBRARY_PATH=ccw.LIBDIR)
            with tempfile.TemporaryDirectory(prefix="cc1corr_") as td:
                op = os.path.join(td, "cand.o")
                sp = os.path.join(td, "syms.ld")
                lp = os.path.join(td, "cand.ld")
                ep = os.path.join(td, "cand.elf")
                bp = os.path.join(td, "cand.bin")
                open(sp, "w").writelines(sym_ld_lines + [f"PROVIDE({s} = 0x{va:08x});\n" for s, va in auto_syms])
                ok, err = ccw.compile_c_with_profile(args.cand, op, args.profile, include_dirs=inc_dirs, section_name=args.sec)
                if ok and os.path.exists(op):
                    ro_sec = f".rodata {args.rodata_vma} : SUBALIGN(8) {{ *(.rdata) *(.rodata) }}\n" if args.rodata_vma else ""
                    open(lp, "w").write(
                        f'INCLUDE "{sp}"\nSECTIONS {{\n'
                        f"  .text 0x{vma:08x} : SUBALIGN(4) {{ *({args.sec}) *(.text) }}\n"
                        f"  {ro_sec}/DISCARD/ : {{ *(*) }}\n}}\n"
                    )
                    if subprocess.run([LD, "-EB", "-T", lp, "-o", ep, op], capture_output=True, env=env).returncode == 0:
                        if subprocess.run([ccw.OBJCOPY, "-O", "binary", "-j", ".text", ep, bp], capture_output=True, env=env).returncode == 0:
                            cand_bytes = open(bp, "rb").read()

    summary = summarize_cc1_diag(
        info,
        retail_bytes=retail_bytes,
        cand_bytes=cand_bytes,
        cand_vma=vma,
        include_dirs=inc_dirs,
        sec_name=args.sec,
    )
    if args.diag_txt:
        open(args.diag_txt, "w").write(summary)
    print(summary, end="")
    return 0 if info.get("ok") and info.get("byte_exact_diag_cc1") else 1


if __name__ == "__main__":
    sys.exit(main())
