#!/usr/bin/env python3
"""Lever-aware beam hill climber for GCC 2.95.1 Pure-C matching (in-process parallel compiles).

Legacy positional usage (100% backwards-compatible):
  stmt_hill_climb.py <src.c> <vma> <size> <first_line_substr> <last_line_substr> <iters> <seed> [extra_lines_file]

Upgraded lever-aware flags (append after positional args):
  --jobs N                  Parallel compile threads (default: 8)
  --beam K                  Beam width of top diverse states (default: 1 legacy, 4 with levers/hybrid)
  --score exact|hybrid|op   Objective function (default: exact; hybrid with --all-levers)
  --profile PROFILE         Compiler profile (default: gcc2951_w32_o2_4300_asn64)
  --sec SECTION             Target section (default: .ovl.text)
  --rodata-vma HEX          Enforce exact retail .rodata bytes at VMA
  --rodata-size N           Enforce exact .rodata byte length
  --do-while                Enable Lever 13/27 do { ... } while (0); wrap/unwrap mutations
  --l30                     Enable Lever 24/30/38 dead-block placement & var-subset mutations
  --l30-key EXPRS           Comma-separated u32 key exprs for Lever 30 (auto-inferred if omitted)
  --l30-vars SPECS          Comma-separated var specs: name[:type] e.g. dx:f32,p:ptr:Foo*,b9:u32
  --l30-fp-ptr EXPR         Pointer expr for storeless FP conflict loads (auto-inferred if omitted)
  --l30-mode MODE           all | gpr | fp | storeless_fp (default: all)
  --l30-after SUBSTR        Extra anchor line outside body where Lever 30 blocks may also be placed
  --temps                   Enable temp split/share & Lever 36 mask mutations (C89-safe)
  --decls                   Enable local declaration order shuffle (Lever 1)
  --toggle-extern SYMS      Comma-separated extern pointer syms to toggle scalar vs [1] (Lever 18/39)
  --all-levers              Shorthand for --do-while --l30 --temps --decls --score hybrid --beam 4
  --restart-after N         Stale iterations before multi-step kick (default: 40)
  --out-dir DIR             Output directory (default: <src_dir>/lhc_<src_stem>)
  --quiet                   Suppress per-improvement logs
"""
import argparse
import concurrent.futures as cf
import os
import pathlib
import random
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)
import exact_dw as edw

DECOMP = pathlib.Path(HERE).resolve().parents[1] / "decomp"

_SIMPLE_DECL_RE = re.compile(
    r"^(\s*)((?:(?:const|unsigned|signed)\s+)*(?:u8|s8|u16|s16|u32|s32|u64|s64|f32|f64|int|short|char|long|float|double|void|[A-Za-z_]\w*)\s*(?:\*\s*)?)([A-Za-z_]\w*)\s*;\s*$"
)
_SIMPLE_ASSIGN_RE = re.compile(
    r"^(\s*)([A-Za-z_][\w.\->\[\]]*)\s*=\s*([^;=]+);\s*$"
)
_CTRL_PREFIX_RE = re.compile(r"^\s*(?:if|else|for|while|switch|case|default|return|goto|do|break|continue)\b")
_FP_TYPES = {"f32", "f64", "float", "double"}
_INT_TYPES = {"u8", "s8", "u16", "s16", "u32", "s32", "int", "unsigned", "unsigned int", "short", "char", "long"}


def _is_balanced(s):
    return (
        s.count("{") == s.count("}")
        and s.count("(") == s.count(")")
        and s.count("[") == s.count("]")
    )


def _is_wrappable_stmt(line):
    st = line.strip()
    if not st or not st.endswith(";"):
        return False
    if st.startswith("do {") or st.startswith("{ unsigned int _l30_p0") or st.startswith("/*"):
        return False
    if _CTRL_PREFIX_RE.match(st):
        return False
    if not _is_balanced(st):
        return False
    return True


def _parse_decl_zone(lines, body_start):
    """Find the enclosing block's top declaration zone above body_start."""
    depth = 0
    open_brace = None
    for idx in range(body_start - 1, -1, -1):
        s = lines[idx]
        for ch in reversed(s):
            if ch == "}":
                depth += 1
            elif ch == "{":
                if depth == 0:
                    open_brace = idx
                    break
                depth -= 1
        if open_brace is not None:
            break
    if open_brace is None:
        return None, None, []

    decl_start = open_brace + 1
    decl_end = decl_start
    decls = []
    for idx in range(decl_start, body_start):
        s = lines[idx]
        if not s.strip():
            decl_end = idx + 1
            continue
        m = _SIMPLE_DECL_RE.match(s)
        if m:
            indent, ctype, name = m.group(1), m.group(2).strip(), m.group(3)
            decls.append((idx, indent, ctype, name, s))
            decl_end = idx + 1
        else:
            # Stop at first executable statement or initialized decl
            break
    return decl_start, decl_end, decls


def _parse_func_params(lines, open_brace):
    """Extract parameter (name, ctype) pairs from the function signature above open_brace."""
    if open_brace is None:
        return []
    sig_lines = []
    for idx in range(open_brace, max(-1, open_brace - 10), -1):
        sig_lines.append(lines[idx])
        if "(" in lines[idx] and not lines[idx].strip().startswith(("if", "for", "while", "switch")):
            break
    sig = " ".join(reversed(sig_lines))
    m = re.search(r"\(([^)]*)\)", sig)
    if not m:
        return []
    params = []
    raw = m.group(1).strip()
    if not raw or raw == "void":
        return []
    for part in raw.split(","):
        part = part.strip()
        pm = re.match(r"^(.*?)([A-Za-z_]\w*)$", part)
        if pm:
            ctype = pm.group(1).strip()
            name = pm.group(2).strip()
            params.append((name, ctype))
    return params


def _classify_var(name, ctype):
    ct = " ".join(ctype.split())
    if "*" in ct:
        return (name, "ptr", ct)
    base = ct.replace("const ", "").strip()
    if base in _FP_TYPES:
        return (name, "f32", ct)
    return (name, "int", ct)


def _parse_user_var_specs(spec_str):
    out = []
    for tok in spec_str.split(","):
        tok = tok.strip()
        if not tok:
            continue
        parts = tok.split(":")
        name = parts[0].strip()
        if len(parts) == 1:
            out.append((name, "int", "u32"))
        elif parts[1].strip() == "ptr":
            ctype = parts[2].strip() if len(parts) >= 3 else "void *"
            out.append((name, "ptr", ctype))
        elif parts[1].strip() in _FP_TYPES:
            out.append((name, "f32", parts[1].strip()))
        else:
            out.append((name, "int", parts[1].strip()))
    return out


def _apply_extern_toggles(text, toggles):
    """Toggle extern T *sym; <-> extern T *sym[1]; and sym <-> sym[0]."""
    for sym, is_arr in toggles:
        if not is_arr:
            continue
        decl_pat = re.compile(rf"(extern\s+[^;]*?\*\s*){re.escape(sym)}(\s*;)")
        if decl_pat.search(text):
            # Rewrite uses first, then restore declaration
            text = re.sub(rf"\b{re.escape(sym)}\b(?!\s*\[)", f"{sym}[0]", text)
            text = re.sub(
                rf"(extern\s+[^;]*?\*\s*){re.escape(sym)}\[0\](\s*;)",
                rf"\1{sym}[1]\2",
                text,
            )
    return text


def _synth_l30_block(rng, keys, var_specs, fp_ptr, mode, indent):
    """Synthesize a single-line Pure-C Lever 30 dead block."""
    key = rng.choice(keys)
    fvars = [v for v in var_specs if v[1] == "f32"]
    gvars = [v for v in var_specs if v[1] in ("int", "ptr")]

    eff_mode = mode
    if eff_mode == "all":
        choices = []
        if gvars:
            choices.append("gpr")
        if fvars and fp_ptr:
            choices.extend(["storeless_fp", "fp"])
        if not choices:
            choices = ["gpr_raw"]
        eff_mode = rng.choice(choices)
    elif eff_mode in ("fp", "storeless_fp") and (not fvars or not fp_ptr):
        eff_mode = "gpr" if gvars else "gpr_raw"

    if eff_mode == "storeless_fp":
        style = rng.choice(["conflict_add", "conflict_add", "assign_only", "assign_pair"])
        if style == "assign_only" or (style == "assign_pair" and len(fvars) < 2):
            fv = rng.choice(fvars)[0]
            return (
                f"{indent}{{ unsigned int _l30_p0 = ({key}) ^ 3U; if ((_l30_p0 << 1) & 1U) {{ "
                f"float *_q = (float *)((unsigned char *)({fp_ptr}) + _l30_p0); {fv} = _q[0]; }} }}"
            )
        if style == "assign_pair":
            v1, v2 = rng.sample(fvars, 2)
            return (
                f"{indent}{{ unsigned int _l30_p0 = ({key}) ^ 3U; if ((_l30_p0 << 1) & 1U) {{ "
                f"float *_q = (float *)((unsigned char *)({fp_ptr}) + _l30_p0); {v1[0]} = _q[0]; {v2[0]} = _q[1]; }} }}"
            )
        # Storeless FP conflict (Lever 38): loads k FP temps across target float var
        fv = rng.choice(fvars)[0]
        k = rng.choice([1, 2, 2, 3, 4])
        loads = " ".join(f"float _f{i} = _q[{i}];" for i in range(k))
        expr = " + ".join(f"_f{i}" for i in range(k))
        if len(fvars) >= 2 and rng.random() < 0.35:
            fv2 = rng.choice([v[0] for v in fvars if v[0] != fv])
            expr = f"({expr}) + {fv2}"
        return (
            f"{indent}{{ unsigned int _l30_p0 = ({key}) ^ 3U; if ((_l30_p0 << 1) & 1U) {{ "
            f"float *_q = (float *)((unsigned char *)({fp_ptr}) + _l30_p0); {loads} {fv} = ({expr}) + {fv}; }} }}"
        )

    if eff_mode == "fp":
        fv = rng.choice(fvars)[0]
        return (
            f"{indent}{{ unsigned int _l30_p0 = ({key}) ^ 3U; if ((_l30_p0 << 1) & 1U) {{ "
            f"float *_q = (float *)((unsigned char *)({fp_ptr}) + _l30_p0); {fv} = _q[0] + {fv}; _q[1] = {fv}; }} }}"
        )

    if eff_mode == "gpr" and gvars:
        sub_k = rng.randint(1, min(3, len(gvars)))
        chosen = rng.sample(gvars, sub_k)
        style = rng.choice(["store1", "store2", "storeless", "pref"])
        if style == "pref":
            # expand_preferences / GPR conflict temps
            v0 = chosen[0]
            nt = rng.choice([2, 3, 4])
            lines = [f"unsigned int _c0 = (unsigned int){v0[0]} ^ _l30_p0;"]
            for i in range(1, nt):
                lines.append(f"unsigned int _c{i} = _c{i - 1} + _l30_p0 + {i}U;")
            acc = " ^ ".join(f"_c{i}" for i in range(nt))
            lines.append(f"*(unsigned char *)_l30_p0 = (unsigned char)({acc});")
            return f"{indent}{{ unsigned int _l30_p0 = ({key}) ^ 3U; if ((_l30_p0 << 1) & 1U) {{ {' '.join(lines)} }} }}"
        stmts = []
        for idx, (vname, vkind, vctype) in enumerate(chosen):
            off = idx + 1
            if vkind == "ptr":
                stmts.append(f"{vname} = ({vctype})(_l30_p0 + {off * 4}U);")
                if style == "store1":
                    stmts.append(f"*(unsigned char *){vname} = (unsigned char)_l30_p0;")
                elif style == "store2":
                    stmts.append(f"*(unsigned char *){vname} = (unsigned char)_l30_p0; *((unsigned char *){vname} + 4) = (unsigned char)_l30_p0;")
                else:
                    stmts.append(f"{vname} = ({vctype})((unsigned int){vname} ^ _l30_p0);")
            else:
                if style == "storeless":
                    stmts.append(f"{vname} = ({vctype})((unsigned int){vname} ^ _l30_p0 ^ {off}U);")
                elif style == "store1":
                    stmts.append(f"{vname} = ({vctype})(_l30_p0 + {off}U); *(unsigned char *)_l30_p0 = (unsigned char){vname};")
                else:
                    stmts.append(
                        f"{vname} = ({vctype})(_l30_p0 + {off}U); "
                        f"*(unsigned char *)_l30_p0 = (unsigned char){vname}; *(unsigned char *)(_l30_p0 + 4) = (unsigned char){vname};"
                    )
        return f"{indent}{{ unsigned int _l30_p0 = ({key}) ^ 3U; if ((_l30_p0 << 1) & 1U) {{ {' '.join(stmts)} }} }}"

    # Fallback raw GPR conflict
    return (
        f"{indent}{{ unsigned int _l30_p0 = ({key}) ^ 3U; if ((_l30_p0 << 1) & 1U) {{ "
        f"*(unsigned char *)_l30_p0 = (unsigned char)(_l30_p0 ^ 1U); }} }}"
    )


def _looks_float_expr(expr, fvar_names):
    if re.search(r"\d+\.\d*f?\b", expr):
        return True
    if re.search(r"(?:->|\.)(?:x|y|z|w|pos|scale|dt)\b", expr):
        return True
    for fv in fvar_names:
        if re.search(rf"\b{re.escape(fv)}\b", expr):
            return True
    return False


def main():
    ap = argparse.ArgumentParser(
        description="Lever-aware beam hill climber for GCC 2.95.1 Pure-C matching",
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    ap.add_argument("src")
    ap.add_argument("vma")
    ap.add_argument("size", type=int)
    ap.add_argument("first_substr")
    ap.add_argument("last_substr")
    ap.add_argument("iters", type=int)
    ap.add_argument("seed", type=int)
    ap.add_argument("extras", nargs="?", default=None)

    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--beam", type=int, default=None)
    ap.add_argument("--score", choices=["exact", "hybrid", "op"], default=None)
    ap.add_argument("--profile", default="gcc2951_w32_o2_4300_asn64")
    ap.add_argument("--sec", default=".ovl.text")
    ap.add_argument("--rodata-vma", default=None)
    ap.add_argument("--rodata-size", type=int, default=None)

    ap.add_argument("--do-while", action="store_true")
    ap.add_argument("--l30", action="store_true")
    ap.add_argument("--l30-key", default=None)
    ap.add_argument("--l30-vars", default=None)
    ap.add_argument("--l30-fp-ptr", default=None)
    ap.add_argument("--l30-mode", choices=["all", "gpr", "fp", "storeless_fp"], default="all")
    ap.add_argument("--l30-after", action="append", default=[], help="Extra anchor line(s) outside body where Lever 30 blocks may also be placed (repeatable)")
    ap.add_argument("--temps", action="store_true")
    ap.add_argument("--decls", action="store_true")
    ap.add_argument("--toggle-extern", default=None)
    ap.add_argument("--all-levers", action="store_true")
    ap.add_argument("--restart-after", type=int, default=40)
    ap.add_argument("--out-dir", default=None)
    ap.add_argument("--quiet", action="store_true")
    args = ap.parse_args()

    if args.all_levers:
        args.do_while = True
        args.l30 = True
        args.temps = True
        args.decls = True
        if args.score is None:
            args.score = "hybrid"
        if args.beam is None:
            args.beam = 4

    any_lever = args.do_while or args.l30 or args.temps or args.decls or bool(args.toggle_extern)
    score_mode = args.score or "exact"
    beam_width = args.beam if args.beam is not None else (4 if (any_lever or score_mode != "exact") else 1)

    vma = int(args.vma, 16)
    size = args.size
    rodata_vma = int(args.rodata_vma, 16) if args.rodata_vma else None
    rng = random.Random(args.seed)

    extras = [l.rstrip("\n") for l in open(args.extras) if l.strip()] if args.extras else []
    src_path = os.path.abspath(args.src)
    L = open(src_path).read().split("\n")
    # Prefer an indented statement line inside a function body over top-level prototypes
    matches_i0 = [i for i, l in enumerate(L) if args.first_substr in l]
    if not matches_i0:
        raise ValueError(f"first_substr not found: {args.first_substr!r}")
    in_body = [i for i in matches_i0 if (L[i] != L[i].lstrip()) and not L[i].lstrip().startswith(("extern ", "typedef "))]
    i0 = in_body[0] if in_body else matches_i0[0]
    i1 = next(i for i in range(i0, len(L)) if args.last_substr in L[i])

    # Identify declaration zone above i0
    decl_start, decl_end, parsed_decls = _parse_decl_zone(L, i0)
    open_brace = (decl_start - 1) if decl_start is not None else None
    func_params = _parse_func_params(L, open_brace)

    # Split source into: HEADER, DECLS, MID (between decls and body), BODY, POST
    if decl_start is not None and decl_end <= i0:
        HEADER = L[:decl_start]
        INIT_DECLS = tuple(L[decl_start:decl_end])
        MID = L[decl_end:i0]
    else:
        HEADER = L[:i0]
        INIT_DECLS = ()
        MID = []
    INIT_BODY = tuple(L[i0 : i1 + 1])
    POST = L[i1 + 1 :]

    # Optional secondary anchor(s) inside POST for Lever 30 blocks
    post_l30_anchors = []
    for sub in args.l30_after:
        found = None
        for idx, line in enumerate(POST):
            if sub in line:
                ins = idx + 1
                # If the anchor is a bare control header whose opening '{' is on the next line, insert inside '{'
                if "{" not in line and not line.strip().endswith(";") and ins < len(POST) and POST[ins].strip() == "{":
                    ins += 1
                found = ins
                break
        if found is None:
            print(f"WARN: --l30-after '{sub}' not found after body", file=sys.stderr)
        else:
            post_l30_anchors.append(found)

    # Detect indentation
    body_indent = "    "
    for line in INIT_BODY:
        if line.strip():
            body_indent = line[: len(line) - len(line.lstrip())]
            break
    decl_indent = body_indent
    if parsed_decls:
        decl_indent = parsed_decls[0][1]

    # Build Lever 30 metadata
    if args.l30_vars:
        var_specs = _parse_user_var_specs(args.l30_vars)
    else:
        var_specs = [_classify_var(name, ctype) for (_, _, ctype, name, _) in parsed_decls]
        for pname, pctype in func_params:
            if not any(v[0] == pname for v in var_specs):
                var_specs.append(_classify_var(pname, pctype))

    fvar_names = {v[0] for v in var_specs if v[1] == "f32"}
    int_var_names = {v[0] for v in var_specs if v[1] == "int"}
    ptr_var_names = {v[0] for v in var_specs if v[1] == "ptr"}

    if args.l30_key:
        l30_keys = [k.strip() for k in args.l30_key.split(",") if k.strip()]
    else:
        l30_keys = [f"(unsigned int){name}" for (name, kind, _) in var_specs if kind == "ptr"][:3]
        if not l30_keys:
            l30_keys = [f"(unsigned int){name}" for (name, _, _) in var_specs][:2]
        if not l30_keys:
            l30_keys = ["(unsigned int)arg0"]

    if args.l30_fp_ptr:
        fp_ptr = args.l30_fp_ptr.strip()
    else:
        ptrs = [name for (name, ctype) in func_params if "*" in ctype]
        if not ptrs:
            ptrs = [name for (name, kind, _) in var_specs if kind == "ptr"]
        fp_ptr = ptrs[0] if ptrs else None

    ext_syms = [s.strip() for s in args.toggle_extern.split(",") if s.strip()] if args.toggle_extern else []
    init_toggles = tuple((s, False) for s in ext_syms)

    out_dir = args.out_dir or os.path.join(os.path.dirname(src_path), "lhc_" + os.path.splitext(os.path.basename(src_path))[0])
    os.makedirs(out_dir, exist_ok=True)
    best_out_c = os.path.join(out_dir, "best.c")

    # Pre-warm segment cache before threading
    edw._load_seg(args.sec)
    if rodata_vma is not None:
        edw._load_main_seg()

    def render(state):
        decls_t, body_t, l30_t, toggles_t, extra_decls_t = state
        body_lines = list(body_t)
        # Insert body-anchored Lever 30 blocks from back to front so indices stay valid
        body_l30 = sorted([(pos, code) for (kind, pos, code) in l30_t if kind == "body"], reverse=True)
        for pos, code in body_l30:
            clamped = max(0, min(len(body_lines), pos))
            body_lines.insert(clamped, code)

        post_lines = list(POST)
        if post_l30_anchors:
            after_l30 = sorted(
                [(pos, code) for (kind, pos, code) in l30_t if kind == "after"],
                reverse=True,
            )
            for pos, code in after_l30:
                clamped = max(0, min(len(post_lines), pos))
                post_lines.insert(clamped, code)

        all_lines = HEADER + list(decls_t) + list(extra_decls_t) + MID + body_lines + post_lines
        text = "\n".join(all_lines)
        if toggles_t:
            text = _apply_extern_toggles(text, toggles_t)
        return text

    compiles = [0]
    ok_compiles = [0]
    need_aligned = (score_mode != "exact")

    def make_score_key(res):
        if not res["ok"]:
            return (10**9, 10**9, 10**9, 10**9)
        ro_pen = 0 if res["rodata_ok"] else 100
        if res["dw"] == 0 and res["size_diff"] == 0 and ro_pen == 0:
            return (0, 0, 0, 0)
        if score_mode == "hybrid":
            comp = res["dw"] * 10 + res["aligned_dw"] * 4 + res["op_dw"] * 6 + ro_pen * 20
            return (res["size_diff"] + ro_pen, comp, res["dw"], res["op_dw"])
        if score_mode == "op":
            return (res["size_diff"] + ro_pen, res["op_dw"], res["aligned_op_dw"], res["dw"])
        # exact mode
        return (res["size_diff"] + ro_pen, res["dw"], res["op_dw"], 0)

    def eval_state(item):
        state, tag = item
        fn = os.path.join(out_dir, f"{tag}.c")
        fo = os.path.join(out_dir, f"{tag}.o")
        src_text = render(state)
        with open(fn, "w") as f:
            f.write(src_text)
        res = edw.eval_candidate(
            vma,
            size,
            fn,
            o_path=fo,
            profile=args.profile,
            sec=args.sec,
            rodata_vma=rodata_vma,
            rodata_size=args.rodata_size,
            compute_aligned=need_aligned,
            check_hygiene=False,
        )
        sk = make_score_key(res)
        # Clean temp files immediately (we re-render best.c directly when improved)
        for p in (fn, fo):
            if os.path.exists(p):
                os.remove(p)
        return sk, res, state

    # Build weighted operator menu
    ops = ["move"] * 55
    if extras:
        ops += ["ins_extra"] * 12 + ["del_extra"] * 10
    if args.do_while:
        ops += ["do_while"] * 14
    if args.l30:
        ops += ["l30_add_or_mut"] * 20 + ["l30_move"] * 10 + ["l30_del"] * 8
    if args.temps:
        ops += ["temp_split"] * 12 + ["temp_share"] * 8 + ["temp_unsplit"] * 8 + ["l36_wrap"] * 6
    if args.decls and len(INIT_DECLS) >= 2:
        ops += ["decl_swap"] * 10
    if ext_syms:
        ops += ["ext_toggle"] * 8

    def mutate_once(state):
        decls_l = list(state[0])
        body_l = list(state[1])
        l30_l = list(state[2])
        toggles_l = list(state[3])
        extra_decls_l = list(state[4])

        op = rng.choice(ops)

        if op == "move" and len(body_l) >= 2:
            movable = [k for k, l in enumerate(body_l) if l.strip() not in ("", "{", "}") and _is_balanced(l)]
            if len(movable) >= 2:
                i = rng.choice(movable)
                j = rng.choice(movable)
                if i != j:
                    body_l.insert(j, body_l.pop(i))

        elif op == "ins_extra" and extras:
            body_l.insert(rng.randrange(len(body_l) + 1), rng.choice(extras))

        elif op == "del_extra" and extras:
            ex = [k for k, l in enumerate(body_l) if l in extras]
            if ex:
                body_l.pop(rng.choice(ex))

        elif op == "do_while" and body_l:
            # Either unwrap an existing do { ... } while (0); or wrap 1-2 simple statements
            wrapped = [k for k, l in enumerate(body_l) if l.strip().startswith("do {") and l.strip().endswith("} while (0);")]
            if wrapped and rng.random() < 0.45:
                k = rng.choice(wrapped)
                inner = body_l[k].strip()[4:-12].strip()
                ind = body_l[k][: len(body_l[k]) - len(body_l[k].lstrip())]
                parts = [p.strip() + ";" for p in inner.split(";") if p.strip()]
                body_l[k : k + 1] = [ind + p for p in parts]
            else:
                cand_i = [k for k, l in enumerate(body_l) if _is_wrappable_stmt(l)]
                if cand_i:
                    k = rng.choice(cand_i)
                    span = 2 if (k + 1 < len(body_l) and _is_wrappable_stmt(body_l[k + 1]) and rng.random() < 0.35) else 1
                    ind = body_l[k][: len(body_l[k]) - len(body_l[k].lstrip())]
                    joined = " ".join(x.strip() for x in body_l[k : k + span])
                    body_l[k : k + span] = [f"{ind}do {{ {joined} }} while (0);"]

        elif op == "l30_add_or_mut":
            anchor_kind = "body"
            if post_l30_anchors and rng.random() < 0.55:
                anchor_kind = "after"
            ind = body_indent
            if anchor_kind == "after":
                pos = rng.choice(post_l30_anchors)
                ref_l = POST[min(pos, len(POST) - 1)] if POST else ""
                ind = ref_l[: len(ref_l) - len(ref_l.lstrip())] or body_indent
            else:
                pos = rng.randrange(len(body_l) + 1)
            code = _synth_l30_block(rng, l30_keys, var_specs, fp_ptr, args.l30_mode, ind)
            if len(l30_l) >= 2 or (l30_l and rng.random() < 0.6):
                idx = rng.randrange(len(l30_l))
                l30_l[idx] = (anchor_kind, pos, code)
            else:
                l30_l.append((anchor_kind, pos, code))

        elif op == "l30_move" and l30_l:
            idx = rng.randrange(len(l30_l))
            kind, pos, code = l30_l[idx]
            if post_l30_anchors and rng.random() < 0.45:
                l30_l[idx] = ("after", rng.choice(post_l30_anchors), code)
            else:
                l30_l[idx] = ("body", rng.randrange(len(body_l) + 1), code)

        elif op == "l30_del" and l30_l:
            l30_l.pop(rng.randrange(len(l30_l)))

        elif op == "temp_split" and body_l:
            cands = [
                k
                for k, l in enumerate(body_l)
                if (m := _SIMPLE_ASSIGN_RE.match(l))
                and "_ht" not in l
                and not _CTRL_PREFIX_RE.match(l)
                and m.group(2) not in ptr_var_names
                and "&" not in m.group(3)
                and "*)" not in m.group(3)
            ]
            if cands:
                k = rng.choice(cands)
                m = _SIMPLE_ASSIGN_RE.match(body_l[k])
                ind, lhs, rhs = m.group(1), m.group(2), m.group(3).strip()
                is_fp = _looks_float_expr(rhs, fvar_names) or (lhs in fvar_names)
                if is_fp:
                    tname = f"_htf{len([d for d in extra_decls_l if '_htf' in d])}"
                    tdecl = f"{decl_indent}float {tname};"
                else:
                    tname = f"_hti{len([d for d in extra_decls_l if '_hti' in d])}"
                    tdecl = f"{decl_indent}unsigned int {tname};"
                if len(extra_decls_l) < 4:
                    if tdecl not in extra_decls_l:
                        extra_decls_l.append(tdecl)
                    body_l[k : k + 1] = [f"{ind}{tname} = {rhs};", f"{ind}{lhs} = {tname};"]

        elif op == "temp_share" and body_l and extra_decls_l:
            cands = [
                k
                for k, l in enumerate(body_l)
                if (m := _SIMPLE_ASSIGN_RE.match(l))
                and "_ht" not in l
                and not _CTRL_PREFIX_RE.match(l)
                and m.group(2) not in ptr_var_names
                and "&" not in m.group(3)
                and "*)" not in m.group(3)
            ]
            if cands:
                k = rng.choice(cands)
                m = _SIMPLE_ASSIGN_RE.match(body_l[k])
                ind, lhs, rhs = m.group(1), m.group(2), m.group(3).strip()
                is_fp = _looks_float_expr(rhs, fvar_names) or (lhs in fvar_names)
                pool = [d for d in extra_decls_l if ("_htf" if is_fp else "_hti") in d]
                if pool:
                    tname = pool[0].strip().split()[-1].rstrip(";")
                    body_l[k : k + 1] = [f"{ind}{tname} = {rhs};", f"{ind}{lhs} = {tname};"]

        elif op == "temp_unsplit" and len(body_l) >= 2:
            pairs = []
            for k in range(len(body_l) - 1):
                m1 = _SIMPLE_ASSIGN_RE.match(body_l[k])
                m2 = _SIMPLE_ASSIGN_RE.match(body_l[k + 1])
                if m1 and m2 and m1.group(2).startswith("_ht") and m2.group(3).strip() == m1.group(2):
                    pairs.append((k, m1, m2))
            if pairs:
                k, m1, m2 = rng.choice(pairs)
                body_l[k : k + 2] = [f"{m2.group(1)}{m2.group(2)} = {m1.group(3).strip()};"]

        elif op == "l36_wrap" and body_l:
            # Lever 36: wrap/unwrap integer RHS with (x | ((x << 1) & 1U))
            wrapped = [k for k, l in enumerate(body_l) if "<< 1) & 1U)" in l and "_l30_p0" not in l]
            if wrapped and rng.random() < 0.5:
                k = rng.choice(wrapped)
                body_l[k] = re.sub(r"\(\(unsigned int\)\((.+?)\) \| \(\(\(unsigned int\)\(\1\) << 1\) & 1U\)\)", r"\1", body_l[k])
            else:
                cands = [
                    k
                    for k, l in enumerate(body_l)
                    if (m := _SIMPLE_ASSIGN_RE.match(l))
                    and m.group(2) in int_var_names
                    and "<< 1) & 1U)" not in l
                ]
                if cands:
                    k = rng.choice(cands)
                    m = _SIMPLE_ASSIGN_RE.match(body_l[k])
                    ind, lhs, rhs = m.group(1), m.group(2), m.group(3).strip()
                    body_l[k] = f"{ind}{lhs} = ((unsigned int)({rhs}) | (((unsigned int)({rhs}) << 1) & 1U));"

        elif op == "decl_swap" and len(decls_l) >= 2:
            # Only swap non-empty simple declaration lines
            idxs = [k for k, l in enumerate(decls_l) if _SIMPLE_DECL_RE.match(l)]
            if len(idxs) >= 2:
                i, j = rng.sample(idxs, 2)
                decls_l[i], decls_l[j] = decls_l[j], decls_l[i]

        elif op == "ext_toggle" and toggles_l:
            idx = rng.randrange(len(toggles_l))
            sym, flag = toggles_l[idx]
            toggles_l[idx] = (sym, not flag)

        # Prune unused _ht* extra decls
        joined_body = "\n".join(body_l)
        extra_decls_l = [
            d for d in extra_decls_l if re.search(rf"\b{re.escape(d.strip().split()[-1].rstrip(';'))}\b", joined_body)
        ]
        return (tuple(decls_l), tuple(body_l), tuple(l30_l), tuple(toggles_l), tuple(extra_decls_l))

    init_state = (INIT_DECLS, INIT_BODY, (), init_toggles, ())
    compiles[0] += 1
    sk0, res0, _ = eval_state((init_state, f"c{rng.getrandbits(48):x}"))
    if not res0["ok"]:
        print("BASE COMPILE ERR:", res0["error"][-500:], file=sys.stderr)
        sys.exit(1)
    ok_compiles[0] += 1

    best_sk = sk0
    best_res = res0
    best_state = init_state
    best_exact_dw = res0["dw"]
    with open(best_out_c, "w") as f:
        f.write(render(init_state))

    beam = [(sk0, res0, init_state)]
    seen = {init_state}
    stale = 0

    if not args.quiet:
        print(
            f"start dw={res0['dw']} op_dw={res0['op_dw']} aligned_dw={res0['aligned_dw']} "
            f"size={res0['size']} ro={res0['rodata_len']} (mode={score_mode}, beam={beam_width}, jobs={args.jobs})",
            flush=True,
        )

    matched = False
    if sk0 == (0, 0, 0, 0):
        matched = True

    with cf.ThreadPoolExecutor(max_workers=args.jobs) as ex:
        for it in range(args.iters):
            if matched:
                break
            cands = []
            tries = 0
            kicks = 3 if (stale >= args.restart_after) else None
            while len(cands) < args.jobs and tries < 300:
                tries += 1
                parent = beam[0][2] if (len(beam) == 1 or rng.random() < 0.6) else rng.choice(beam)[2]
                steps = kicks if kicks is not None else rng.randint(1, 2)
                st = parent
                for _ in range(steps):
                    st = mutate_once(st)
                if st in seen:
                    continue
                seen.add(st)
                cands.append(st)
            if kicks is not None:
                stale = 0
            if not cands:
                break

            tagged = [(st, f"c{rng.getrandbits(48):x}") for st in cands]
            compiles[0] += len(tagged)
            results = list(ex.map(eval_state, tagged))
            improved = False
            for sk, res, st in results:
                if not res["ok"]:
                    continue
                ok_compiles[0] += 1
                if sk < best_sk:
                    best_sk, best_res, best_state = sk, res, st
                    if res["size_diff"] == 0 and res["rodata_ok"] and res["dw"] < best_exact_dw:
                        best_exact_dw = res["dw"]
                    improved = True
                    with open(best_out_c, "w") as f:
                        f.write(render(st))
                    if not args.quiet:
                        print(
                            f"it={it} dw={res['dw']} op_dw={res['op_dw']} aligned_dw={res['aligned_dw']} "
                            f"size={res['size']} ro_ok={res['rodata_ok']} -> {best_out_c}",
                            flush=True,
                        )
                elif res["dw"] < best_exact_dw and res["size_diff"] == 0 and res["rodata_ok"]:
                    best_exact_dw = res["dw"]
                    exact_c = os.path.join(out_dir, f"best_dw{res['dw']}.c")
                    with open(exact_c, "w") as f:
                        f.write(render(st))
                    if not args.quiet:
                        print(f"it={it} [exact_dw={res['dw']}] -> {exact_c}", flush=True)

                if res["dw"] == 0 and res["size_diff"] == 0 and res["rodata_ok"]:
                    matched_c = os.path.join(out_dir, "matched.c")
                    with open(matched_c, "w") as f:
                        f.write(render(st))
                    rh = subprocess.run(
                        ["python3", str(DECOMP / "tools" / "asm_hygiene_check.py"), "--strict", matched_c],
                        capture_output=True,
                        text=True,
                    )
                    if rh.returncode == 0:
                        with open(best_out_c, "w") as f:
                            f.write(render(st))
                        print(f"MATCH VERIFIED (dw=0, rodata=OK, hygiene=PASS): {matched_c}", flush=True)
                        matched = True
                        break
                    else:
                        print(f"WARN: dw=0 candidate failed hygiene: {rh.stdout.strip()}", flush=True)

                beam.append((sk, res, st))

            # Deduplicate & trim beam (keep lowest score + allow equal-score diversity)
            beam.sort(key=lambda x: (x[0], rng.random()))
            uniq = []
            seen_b = set()
            for item in beam:
                if item[2] not in seen_b:
                    seen_b.add(item[2])
                    uniq.append(item)
                if len(uniq) >= beam_width:
                    break
            beam = uniq
            stale = 0 if improved else (stale + 1)

    print(
        f"final dw={best_res['dw']} op_dw={best_res['op_dw']} aligned_dw={best_res['aligned_dw']} "
        f"{best_out_c} compiles={compiles[0]} ok={ok_compiles[0]}"
    )


if __name__ == "__main__":
    main()
