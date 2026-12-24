#!/usr/bin/env python3
"""gen_data_symbols.py — emit host function aliases and guest mirror data binds for BFN.

Reads:
  1. decomp/linker/symbol_addrs.ld  (all PROVIDE symbol -> guest VA rows)
  2. decomp/build/bfn_game.elf      (ELF32-BE section ranges + text/data symbols)
  3. --host-objs DIR (or .o/.a)     (actually defined host symbols)
  4. --undefined FILE               (optional filter; otherwise scans undefined across --host-objs)
"""
import argparse
import glob
import os
import re
import struct
import subprocess
import sys

ROW_RE = re.compile(r"(?:PROVIDE\()?\s*([A-Za-z_][\w]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*\)?\s*;")
MIRROR_LO, MIRROR_HI = 0x00010000, 0xC0000000

# libultra MMIO shadow register cells in KSEG1 guest mirror
BFN_MMIO_BINDS = {
    "OS_AI_DRAM_ADDR_REG": 0xA4500000,
    "OS_AI_LEN_REG": 0xA4500004,
    "OS_PI_STATUS_REG": 0xA4600010,
    "OS_SI_DRAM_ADDR_REG": 0xA4800000,
    "OS_SI_PIF_ADDR_RD64B_REG": 0xA4800004,
    "OS_SI_PIF_ADDR_WR64B_REG": 0xA4800010,
    "OS_SP_DRAM_ADDR_REG": 0xA4040004,
    "OS_SP_MEM_ADDR_REG": 0xA4040000,
    "OS_SP_RD_LEN_REG": 0xA4040008,
    "OS_SP_STATUS_REG": 0xA4040010,
    "OS_SP_WR_LEN_REG": 0xA404000C,
    "OS_VI_CURRENT_REG": 0xA4400010,
}

HOST_STDLIB_FUNCS = {
    "memcpy", "memmove", "memset", "memcmp",
    "bcopy", "bzero", "bcmp",
    "strchr", "strlen", "strcmp", "strncmp", "strcpy", "strncpy", "strcat",
    "sprintf", "snprintf", "vsprintf",
    "ldiv", "lldiv",
    "cosf", "sinf", "sqrtf", "fabsf", "sqrt", "cos", "sin",
}

# Known DATA cells & RSP ucode blobs embedded inside .main.text in retail BFN ROM.
DATA_IN_TEXT_WHITELIST = {
    "__osExceptionPreamble",
    "g_tlb_pager_active_pages",
    "g_tlb_pager_lru_tail",
    "g_tlb_pager_miss_count",
    "g_tlb_pager_page_table",
    "g_tlb_pager_pool_page_count",
    "level_load_buffers_buffer",
    "level_load_buffers_level_value",
    "level_load_buffers_mode_value",
    "gspF5Indi_Naboo_ucode_start",
    "msx_hw_ucode",
    "msx_hw_ucode_boot_start",
    "vi_latch_arm_byte_buffer",
}


def read_elf32_text_ranges(elf_path: str):
    data = open(elf_path, "rb").read()
    assert data[:6] == b"\x7fELF\x01\x02", f"{elf_path}: not ELF32-BE"
    shoff = struct.unpack_from(">I", data, 32)[0]
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 46)
    shstr_off = struct.unpack_from(">I", data, shoff + shstrndx * shentsize + 16)[0]
    ranges = []
    for i in range(shnum):
        off = shoff + i * shentsize
        name_off, stype, flags, addr, foff, size = struct.unpack_from(">IIIIII", data, off)
        end = data.find(b"\x00", shstr_off + name_off)
        name = data[shstr_off + name_off:end].decode("ascii", "ignore")
        if ".text" in name and size > 0:
            ranges.append((addr, addr + size, name))
    return ranges


def scan_nm_objs(paths):
    defined = {}
    undefined = set()
    files = []
    for p in paths:
        if os.path.isdir(p):
            files.extend(sorted(glob.glob(os.path.join(p, "**/*.o"), recursive=True)))
            files.extend(sorted(glob.glob(os.path.join(p, "**/*.a"), recursive=True)))
        elif os.path.isfile(p):
            files.append(p)
    if not files:
        return defined, undefined
    chunk = 200
    for i in range(0, len(files), chunk):
        r = subprocess.run(["nm", "-g"] + files[i:i + chunk],
                           capture_output=True, text=True, check=False)
        for line in r.stdout.splitlines():
            parts = line.split()
            if len(parts) == 2 and parts[0] == "U":
                undefined.add(parts[1])
            elif len(parts) == 3 and parts[1] in ("T", "W", "D", "B", "R", "C", "G", "S", "V"):
                defined[parts[2]] = parts[1]
    return defined, undefined


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--ld", default=os.path.normpath(os.path.join(
        here, "../../decomp/linker/symbol_addrs.ld")))
    ap.add_argument("--elf", default=os.path.normpath(os.path.join(
        here, "../../decomp/build/bfn_game.elf")))
    ap.add_argument("--host-objs", nargs="*", default=[],
                    help="directories or .o/.a files of compiled host objects")
    ap.add_argument("--undefined", default=None,
                    help="optional file listing undefined symbols (one per line)")
    ap.add_argument("--out", default=os.path.normpath(os.path.join(
        here, "../src/data_symbols.S")))
    ap.add_argument("--aliases-ld", default=os.path.normpath(os.path.join(
        here, "../src/fn_aliases.ld")))
    a = ap.parse_args()

    syms = {}
    vma_to_names = {}
    for line in open(a.ld, errors="ignore"):
        m = ROW_RE.search(line)
        if m:
            nm, va = m.group(1), int(m.group(2), 16)
            syms[nm] = va
            vma_to_names.setdefault(va, []).append(nm)

    text_ranges = read_elf32_text_ranges(a.elf)
    def in_text(va):
        return any(lo <= va < hi for lo, hi, _ in text_ranges)

    elf_nm = subprocess.run(["nm", a.elf], capture_output=True, text=True, check=True).stdout
    elf_text_syms = set()
    for line in elf_nm.splitlines():
        parts = line.split()
        if len(parts) == 3:
            va = int(parts[0], 16)
            st, nm = parts[1], parts[2]
            syms.setdefault(nm, va)
            if nm not in vma_to_names.get(va, ()):
                vma_to_names.setdefault(va, []).append(nm)
            if st in ("T", "t", "W", "w") or in_text(va):
                elf_text_syms.add(nm)

    host_defined, auto_undef = scan_nm_objs(a.host_objs)
    if a.undefined:
        undefined = {l.strip() for l in open(a.undefined) if l.strip()}
    else:
        undefined = set(auto_undef)

    host_funcs = {nm for nm, st in host_defined.items() if st in ("T", "W")} | HOST_STDLIB_FUNCS
    need = sorted(undefined - set(host_defined.keys()) - HOST_STDLIB_FUNCS)

    vma_to_host_fn = {}
    for nm in sorted(host_funcs):
        va = syms.get(nm)
        if va is not None and (in_text(va) or nm in elf_text_syms):
            if va not in vma_to_host_fn or vma_to_host_fn[va] in HOST_STDLIB_FUNCS:
                vma_to_host_fn[va] = nm

    fn_aliases = {}
    data_kept = {}
    low_shims = {}
    const_binds = {}
    missing_text = []

    for nm, va in BFN_MMIO_BINDS.items():
        if nm in need:
            data_kept[nm] = va

    for nm in need:
        if nm in data_kept:
            continue
        if nm == "boot_asset_tasks_byte_buffer":
            const_binds[nm] = 0x40
            continue
        va = syms.get(nm)
        if va is None:
            continue
        if nm in DATA_IN_TEXT_WHITELIST:
            data_kept[nm] = va
            continue
        if va in vma_to_host_fn:
            canon = vma_to_host_fn[va]
            if canon != nm:
                fn_aliases[nm] = canon
            continue
        if in_text(va) or nm in elf_text_syms:
            if nm == "g_tlb_pager_lru_head":
                continue
            missing_text.append((nm, va))
            continue
        if MIRROR_LO <= va < MIRROR_HI:
            data_kept[nm] = va
        elif va < MIRROR_LO:
            low_shims[nm] = va

    # Emit host function aliases for ALL ELF text aliases that map to a host function
    for va, names in vma_to_names.items():
        canon = vma_to_host_fn.get(va)
        if not canon or canon in HOST_STDLIB_FUNCS:
            continue
        for nm in names:
            if nm != canon and nm not in host_defined and nm not in HOST_STDLIB_FUNCS:
                fn_aliases.setdefault(nm, canon)

    # Force-bind shared guest-mirror control blocks & redirect BE low-subword aliases
    # to their LE low-subword base in BFN's exact symbol table:
    for nm in ("__osPiDevMgr", "__osViDevMgr",
               "msgq_ptr_slot", "os_run_queue", "os_running_thread"):
        if nm in syms:
            data_kept[nm] = syms[nm]
    if "g_boot_os_clock_rate" in syms:
        data_kept["g_vi_ticks_per_frame"] = syms["g_boot_os_clock_rate"]
    if "osResetType" in syms:
        data_kept["osResetType_low_byte"] = syms["osResetType"]

    for nm in list(data_kept.keys()):
        if nm in host_defined and nm not in ("__osPiDevMgr", "__osViDevMgr"):
            del data_kept[nm]

    with open(a.out, "w") as f:
        f.write("/* GENERATED by tools/gen_data_symbols.py — do not edit by hand.\n")
        f.write(" * Guest mirror DATA/BSS/MMIO absolute bindings inside pc_guestmem.\n")
        f.write(" * Host function aliases live in src/fn_aliases.ld (linker script). */\n")
        f.write("    .text\n")
        f.write("\n/* --- Constant literal symbols (<0x10000) --- */\n")
        for nm in sorted(const_binds):
            f.write(f"    .globl {nm}\n    .set   {nm}, 0x{const_binds[nm]:08x}\n")
        f.write("\n/* --- Guest mirror DATA / BSS / MMIO symbols --- */\n")
        for nm in sorted(data_kept):
            f.write(f"    .globl {nm}\n    .set   {nm}, 0x{data_kept[nm]:08x}\n")
        if low_shims:
            f.write("\n/* --- Sub-mirror host-BSS shims --- */\n")
            for nm in sorted(low_shims):
                f.write(f"    .comm  {nm},16,4\n")

    with open(a.aliases_ld, "w") as lf:
        lf.write("/* GENERATED by tools/gen_data_symbols.py — do not edit by hand.\n")
        lf.write(" * Host function aliases: alternate names -> canonical host .text symbol. */\n")
        for alias in sorted(fn_aliases):
            canon = fn_aliases[alias]
            lf.write(f"{alias} = {canon};\n")

    print(
        f"gen_data_symbols: {len(fn_aliases)} host fn aliases, "
        f"{len(data_kept)} mirror data binds, {len(const_binds)} const binds, "
        f"{len(low_shims)} low shims, {len(missing_text)} unresolved text syms",
        file=sys.stderr,
    )
    if missing_text:
        print("WARNING: unresolved TEXT symbols (NOT bound to guest VA):", file=sys.stderr)
        for nm, va in missing_text[:40]:
            print(f"  {nm:45s} @ 0x{va:08x}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
