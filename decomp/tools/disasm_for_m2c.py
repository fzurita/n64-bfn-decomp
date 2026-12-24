#!/usr/bin/env python3
"""disasm_for_m2c.py — Disassemble a BFN function into clean m2c-compatible MIPS assembly
with resolved branch labels, known symbol names from linker/symbol_addrs.ld & ELF,
and optionally run patched m2c directly.
"""
import argparse, json, os, re, struct, subprocess, sys
import rabbitizer

BFN_DECOMP = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BFN_ROM = os.path.join(os.path.dirname(BFN_DECOMP), "rom_orig.z64")
M2C_PY = os.environ.get("M2C_PY", os.path.join(os.path.dirname(BFN_DECOMP), "tools", "m2c", "src", "m2c.py"))
M2C_VENV_PY = os.environ.get("M2C_PYTHON", sys.executable)


def load_known_syms():
    syms = {}
    ld_path = os.path.join(BFN_DECOMP, "linker", "symbol_addrs.ld")
    if os.path.exists(ld_path):
        for line in open(ld_path):
            m = re.match(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+)\s*;", line)
            if m:
                syms[int(m.group(2), 16)] = m.group(1)
    # Also parse map file if present for defined matched functions
    map_path = os.path.join(BFN_DECOMP, "build", "bfn_game.map")
    if os.path.exists(map_path):
        for line in open(map_path):
            m = re.match(r"^\s+0x0*([0-9a-f]{8})\s+([A-Za-z_][A-Za-z0-9_]*)\s*$", line)
            if m:
                addr = int(m.group(1), 16)
                syms[addr] = m.group(2)
    return syms


def vma_to_rom(vma):
    if 0x40000400 <= vma < 0x4006E770:
        return 0x1000 + (vma - 0x40000400)
    if 0x41000000 <= vma < 0x410DA3B0:
        return 0x6F370 + (vma - 0x41000000)
    raise ValueError(f"VMA {vma:#x} not in ROM")


def disasm_func(rom, vma, size, name, known_syms):
    f0 = vma_to_rom(vma)
    n = size // 4
    insns = []
    labels = set()
    for i in range(n):
        pc = vma + i * 4
        w = struct.unpack_from(">I", rom, f0 + i * 4)[0]
        ins = rabbitizer.Instruction(w, pc)
        if ins.isBranch():
            tgt = pc + ins.getBranchOffset()
            if vma <= tgt < vma + size:
                labels.add(tgt)
        elif ins.isJumpWithAddress():
            tgt = (pc & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            if vma <= tgt < vma + size and (w >> 26) == 2:  # j inside func
                labels.add(tgt)
        insns.append((pc, w, ins))

    lines = [f"glabel {name}"]
    for pc, w, ins in insns:
        if pc in labels:
            lines.append(f".L{pc:08X}:")
        op = w >> 26
        if ins.isBranch():
            tgt = pc + ins.getBranchOffset()
            lbl = f".L{tgt:08X}"
            s = ins.disassemble(lbl)
        elif op == 2:  # j
            tgt = (pc & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            if vma <= tgt < vma + size:
                s = f"j .L{tgt:08X}"
            else:
                s = f"j {known_syms.get(tgt, f'func_{tgt:08X}')}"
        elif op == 3:  # jal
            tgt = (pc & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            s = f"jal {known_syms.get(tgt, f'func_{tgt:08X}')}"
        else:
            s = ins.disassemble()
        lines.append(f"  {s}")
    return "\n".join(lines) + "\n"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("vma", help="Function VMA (hex)")
    ap.add_argument("size", help="Function size in bytes (hex or dec)")
    ap.add_argument("--name", default=None)
    ap.add_argument("--out", default=None)
    ap.add_argument("--m2c", action="store_true", help="Run m2c on disassembled output")
    args = ap.parse_args()

    vma = int(args.vma, 0)
    size = int(args.size, 0)
    name = args.name or f"func_{vma:08X}"
    rom = open(BFN_ROM, "rb").read()
    syms = load_known_syms()
    asm = disasm_func(rom, vma, size, name, syms)
    out_s = args.out or f"/tmp/opencode/{name}.s"
    os.makedirs(os.path.dirname(os.path.abspath(out_s)), exist_ok=True)
    with open(out_s, "w") as f:
        f.write(asm)
    if args.m2c:
        py = M2C_VENV_PY if os.path.exists(M2C_VENV_PY) else sys.executable
        r = subprocess.run([py, M2C_PY, "--target", "mips-gcc-c", out_s], capture_output=True, text=True)
        print(r.stdout)
        if r.stderr:
            print(r.stderr, file=sys.stderr)
    else:
        print(asm)


if __name__ == "__main__":
    main()
