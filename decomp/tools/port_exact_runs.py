#!/usr/bin/env python3
"""port_exact_runs.py — Extract exact contiguous verbatim function runs from partially-changed
IJIM multi-function TUs (e.g. dl_renderer.c, math_lib.c, vi_fb_mode.c, mode_launch.c, pak_workbuf.c)
into clean BFN C files, then verify & promote every 0-diff slice!
"""
import argparse, json, os, re, struct, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import port_from_ijim as p

BFN_DECOMP = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IJIM_SRC = os.path.join(os.environ.get("IJIM_DECOMP_REPO", os.path.join(os.path.dirname(BFN_DECOMP), "..", "n64-ijim-decomp")), "decomp", "src", "matching")
BFN_ROM = os.path.join(os.path.dirname(BFN_DECOMP), "rom_orig.z64")


def split_ijim_members(c_path):
    """Split an IJIM group TU into (header_text, [(member_name, member_text), ...])."""
    text = open(c_path).read()
    pat = re.compile(r"^/\* --- member \d+(?: \(head\))?: ([A-Za-z_][A-Za-z0-9_]*) --- \*/", re.M)
    ms = list(pat.finditer(text))
    if not ms:
        raise ValueError(f"No member markers in {c_path}")
    hdr = text[:ms[0].start()]
    members = []
    for i, m in enumerate(ms):
        end = ms[i + 1].start() if i + 1 < len(ms) else len(text)
        members.append((m.group(1), text[m.start():end]))
    return hdr, members


def collect_typedefs_and_protos(members):
    """Extract top-level typedefs and function prototypes from all members so any
    extracted subset compiles cleanly with matching prototypes (avoiding implicit int returns)."""
    extra = []
    fn_sig_re = re.compile(
        r"^(?:static\s+__inline__|static)?\s*([A-Za-z_][A-Za-z0-9_\s\*]+?)\s+([A-Za-z_][A-Za-z0-9_]*)\s*\(([^;{}]*)\)\s*(?:\n\s*)?\{",
        re.M,
    )
    # Collect typedef struct / typedef ... blocks
    for name, body in members:
        # Find typedef blocks
        lines = body.splitlines(True)
        i = 0
        while i < len(lines):
            l = lines[i]
            if l.startswith("typedef "):
                buf = [l]
                depth = l.count("{") - l.count("}")
                while depth > 0 or (";" not in l):
                    i += 1
                    if i >= len(lines): break
                    l = lines[i]
                    buf.append(l)
                    depth += l.count("{") - l.count("}")
                    if depth <= 0 and ";" in l:
                        break
                extra.append(("typedef", name, "".join(buf)))
            elif l.startswith("extern "):
                extra.append(("extern", name, l))
            i += 1
    return extra


def extract_fn_protos(members, exclude_names, hdr_text):
    """Build extern prototypes for functions defined in OTHER members of the same IJIM TU."""
    protos = []
    seen = set(exclude_names)
    for mname, body in members:
        for m in re.finditer(
            r"^([A-Za-z_][A-Za-z0-9_ \t\*]+?)\s+([A-Za-z_][A-Za-z0-9_]*)\s*\(([^;{}]*)\)\s*(?:\n\s*)?\{",
            body,
            re.M,
        ):
            ret = " ".join(m.group(1).split())
            fn = m.group(2).strip()
            args = " ".join(m.group(3).split())
            if (
                "static" in ret
                or "inline" in ret
                or "extern" in ret
                or fn in seen
                or ret in ("if", "while", "for", "switch", "else")
                or re.search(rf"\b{re.escape(fn)}\s*\(", hdr_text)
            ):
                continue
            seen.add(fn)
            # Use K&R empty parens if args has void or to avoid param mismatch with IJIM callers
            protos.append(f"extern {ret} {fn}({args});\n")
    return protos


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--apply", action="store_true")
    args = ap.parse_args()

    rom = open(BFN_ROM, "rb").read()
    sc = json.load(open(os.path.join(BFN_DECOMP, "config", "segments.json")))["segments"]["main_pre"]
    vma0 = int(sc["vma"], 16)
    rom0 = sc["rom_off"]

    targets = [
        ("main/math/math_lib", 0x40018780, 0x4001a140),
        ("main/io/pak_workbuf", 0x40005550, 0x400063f0),
        ("main/gfx/vi_fb_mode", 0x40021700, 0x40024060),
        ("main/sys/mode_launch", 0x40039954, 0x4003a8c0),
        ("main/gfx/dl_renderer", 0x40006898, 0x40018780),
    ]

    candidate_ids = []
    for tid, b0, b1 in targets:
        c_path = os.path.join(IJIM_SRC, tid + ".c")
        obj_path = f"/tmp/opencode/bfn_port_objs/{tid}.o"
        hdr, members = split_ijim_members(c_path)
        shdrs, by_name, syms, rels = p.parse_elf32_obj(obj_path)
        tb = by_name[".main.text"]["data"]
        masks = p.build_reloc_mask(len(tb), rels.get(".main.text", []))

        # Map symbol name -> (off, sz)
        fns = sorted([
            (s["value"], s["size"], s["name"])
            for s in syms
            if s["type"] == 2 and s["shndx"] != 0 and shdrs[s["shndx"]]["name"] == ".main.text"
        ])
        fn_span = {}
        for idx, (off, sz, name) in enumerate(fns):
            if sz == 0:
                sz = (fns[idx + 1][0] - off) if idx + 1 < len(fns) else (len(tb) - off)
            fn_span[name] = (off, sz)

        # Find contiguous runs of members that match BFN verbatim!
        runs = []
        cur_run = None  # [bfn_start, bfn_end, [member_indices]]
        for mi, (mname, mbody) in enumerate(members):
            if mname not in fn_span:
                if cur_run: runs.append(cur_run); cur_run = None
                continue
            off, sz = fn_span[mname]
            fb = tb[off : off + sz]
            fm = masks[off // 4 : (off + sz) // 4]
            end_w = len(fb) // 4
            while end_w > 1 and struct.unpack_from(">I", fb, (end_w - 1) * 4)[0] == 0:
                prev = struct.unpack_from(">I", fb, (end_w - 2) * 4)[0]
                if prev == 0x03E00008 or (prev >> 26) in (2, 4, 5, 6, 7):
                    break
                end_w -= 1
            hits = p.find_text_match(rom, rom0 + (b0 - vma0), b1 - b0, fb[: end_w * 4], fm[:end_w])
            if hits:
                h = hits[0]
                if cur_run is not None and (cur_run[1] - b0) in hits:
                    h = cur_run[1] - b0
                bvma = b0 + h
                if cur_run is not None and bvma == cur_run[1]:
                    cur_run[1] = bvma + sz
                    cur_run[2].append(mi)
                else:
                    if cur_run: runs.append(cur_run)
                    cur_run = [bvma, bvma + sz, [mi]]
            else:
                if cur_run: runs.append(cur_run); cur_run = None
        if cur_run: runs.append(cur_run)

        extras = collect_typedefs_and_protos(members)

        # Emit a clean .c file for each contiguous run >= 160 B or >= 2 fns
        for ri, (rv0, rv1, mis) in enumerate(runs):
            if (rv1 - rv0) < 120 and len(mis) < 2:
                continue
            run_names = {members[i][0] for i in mis}
            # Include any typedefs/externs from earlier members not in this run
            min_mi = min(mis)
            pre_defs = []
            seen_td = set()
            for kind, owner, txt in extras:
                if owner not in run_names:
                    if kind == "typedef":
                        if txt not in seen_td:
                            seen_td.add(txt)
                            pre_defs.append(txt)
                    elif kind == "extern":
                        if txt not in seen_td:
                            seen_td.add(txt)
                            pre_defs.append(txt)
            protos = extract_fn_protos(members, run_names, hdr + "".join(pre_defs))

            sub_id = f"{tid}_part{ri}"
            dst_c = os.path.join(BFN_DECOMP, "src", "matching", sub_id + ".c")
            os.makedirs(os.path.dirname(dst_c), exist_ok=True)
            out_txt = (
                f"/* MATCHING TIER-1 SLICE from {tid} ({len(mis)} fns @ 0x{rv0:08x}..0x{rv1:08x}, {rv1-rv0} B) */\n"
                + hdr
                + "\n/* Shared typedefs & externs from parent TU */\n"
                + "".join(pre_defs)
                + "\n"
                + "".join(protos)
                + "\n"
                + "".join(members[i][1] for i in mis)
            )
            with open(dst_c, "w") as f:
                f.write(out_txt)
            candidate_ids.append(sub_id)
            print(f"  EMIT {sub_id:40s}  BFN 0x{rv0:08x}..0x{rv1:08x} ({rv1-rv0:5d} B, {len(mis):2d} fns)")

    print(f"\nTesting {len(candidate_ids)} candidate slices via promote_tus.py...")
    cmd = [sys.executable, os.path.join(BFN_DECOMP, "tools", "promote_tus.py")]
    if args.apply:
        cmd.append("--apply")
    cmd.extend(candidate_ids)
    r = subprocess.run(cmd)
    sys.exit(r.returncode)


if __name__ == "__main__":
    main()
