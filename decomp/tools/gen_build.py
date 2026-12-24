#!/usr/bin/env python3
"""gen_build.py — Generate rom_extract_manifest.json, linker/bfn_rom.ld, and Makefile
from config/segments.json and config/tu_map.json.

As each matched C TU is added to config/tu_map.json, this script automatically:
  1. Carves its .text and .rodata/.data spans out of the base segments,
     emitting residual Tier-2 slice modules into config/rom_extract_manifest.json.
  2. Emits linker/bfn_rom.ld interleaving matched .o and residual Tier-2 .o in exact VMA order.
  3. Emits Makefile with exact per-TU compiler profiles and build/verify/hygiene targets.
"""
import json
import os

DECOMP_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SEG_PATH = os.path.join(DECOMP_DIR, "config", "segments.json")
TU_PATH = os.path.join(DECOMP_DIR, "config", "tu_map.json")
MANIFEST_PATH = os.path.join(DECOMP_DIR, "config", "rom_extract_manifest.json")
LD_PATH = os.path.join(DECOMP_DIR, "linker", "bfn_rom.ld")
MK_PATH = os.path.join(DECOMP_DIR, "Makefile")


def _parse_int(v):
    return int(v, 0) if isinstance(v, str) else int(v)


def _carve_segment(seg_name, seg_cfg, prefix, kind, section, claims):
    """Carve matched claims [(vma_start, vma_end, obj_path, input_sec)] out of a segment.
    Returns (entries_in_order, residual_modules).
    Each entry is (kind_tag, obj_path, input_sec).
    """
    base_vma = _parse_int(seg_cfg["vma"])
    base_rom = _parse_int(seg_cfg["rom_off"])
    seg_size = _parse_int(seg_cfg["size"])
    end_vma = base_vma + seg_size

    claims = sorted(claims, key=lambda c: c[0])
    # Validate non-overlapping and in-bounds
    prev_end = base_vma
    for cs, ce, obj, _ in claims:
        if cs < base_vma or ce > end_vma or cs >= ce:
            raise SystemExit(
                f"Claim {obj} [{cs:#x}..{ce:#x}) out of bounds for {seg_name} [{base_vma:#x}..{end_vma:#x})"
            )
        if cs < prev_end:
            raise SystemExit(
                f"Overlapping claim {obj} at {cs:#x} < prev_end {prev_end:#x} in {seg_name}"
            )
        prev_end = ce

    entries = []
    residuals = []
    cur = base_vma
    idx = 0

    def add_residual(s, e):
        nonlocal idx
        if s >= e:
            return
        mod_id = f"{prefix}_{idx:03d}"
        idx += 1
        syms = []
        if seg_name == "main_pre" and s == base_vma:
            syms.append([0, "EntryPoint", "FUNC", 76])
        residuals.append({
            "id": mod_id,
            "kind": kind,
            "section": section,
            "vma": f"0x{s:08x}",
            "rom_off": base_rom + (s - base_vma),
            "size": e - s,
            "symbols": syms,
            "relocs": [],
        })
        entries.append(("residual", f"build/{mod_id}.o", section, mod_id, kind))

    for idx_c, (cs, ce, obj, in_sec) in enumerate(claims):
        if cs > cur:
            add_residual(cur, cs)
        entries.append(("matched", obj, in_sec, None, None))
        cur = ce
        if kind == "data" and (cur & 3) != 0:
            aligned = (cur + 3) & ~3
            nxt_cs = claims[idx_c + 1][0] if (idx_c + 1) < len(claims) else end_vma
            if aligned <= nxt_cs:
                cur = aligned

    if cur < end_vma:
        add_residual(cur, end_vma)

    return entries, residuals


def main():
    segs = json.load(open(SEG_PATH))
    tu_cfg = json.load(open(TU_PATH))
    tus = tu_cfg.get("tus", [])

    # Partition TU claims by target segment
    claims = {
        "main_pre": [],
        "main_post": [],
        "main_data": [],
        "ovl_text": [],
        "ovl_data": [],
    }

    main_pre_end = _parse_int(segs["segments"]["main_pre"]["vma"]) + _parse_int(segs["segments"]["main_pre"]["size"])
    main_post_start = _parse_int(segs["segments"]["main_post"]["vma"])

    for tu in tus:
        obj = f"build/matching/{tu['id']}.o"
        sec = tu["section"]
        tvma = _parse_int(tu["text_vma"])
        tsz = _parse_int(tu["text_size"])
        if sec == ".main.text":
            if tvma < main_pre_end:
                claims["main_pre"].append((tvma, tvma + tsz, obj, ".main.text"))
            else:
                claims["main_post"].append((tvma, tvma + tsz, obj, ".main.text"))
        elif sec == ".ovl.text":
            claims["ovl_text"].append((tvma, tvma + tsz, obj, ".ovl.text"))
        else:
            raise SystemExit(f"Unsupported text section {sec} in {tu['id']}")

        if tu.get("rodata_size", 0):
            rvma = _parse_int(tu["rodata_vma"])
            rsz = _parse_int(tu["rodata_size"])
            rseg = tu.get("rodata_seg", "main_data")
            claims[rseg].append((rvma, rvma + rsz, obj, ".rdata* .rodata*"))

        if tu.get("data_size", 0):
            dvma = _parse_int(tu["data_vma"])
            dsz = _parse_int(tu["data_size"])
            dseg = tu.get("data_seg", "main_data")
            claims[dseg].append((dvma, dvma + dsz, obj, ".data* .sdata*"))

    # Carve each segment
    s = segs["segments"]
    e_mpre, r_mpre = _carve_segment("main_pre", s["main_pre"], "main/main_pre_mod", "asm", ".main.text", claims["main_pre"])
    e_mpost, r_mpost = _carve_segment("main_post", s["main_post"], "main/main_post_mod", "asm", ".main.text", claims["main_post"])
    e_mdata, r_mdata = _carve_segment("main_data", s["main_data"], "main/main_data", "data", ".main.data", claims["main_data"])
    e_otext, r_otext = _carve_segment("ovl_text", s["ovl_text"], "overlay/ovl_mod", "asm", ".ovl.text", claims["ovl_text"])
    e_odata, r_odata = _carve_segment("ovl_data", s["ovl_data"], "overlay/ovl_data", "data", ".ovl.data", claims["ovl_data"])

    rsp_mod = {
        "id": "main/rsp_ucode",
        "kind": "asm",
        "section": ".main.rsp_ucode",
        "vma": s["rsp_ucode"]["vma"],
        "rom_off": s["rsp_ucode"]["rom_off"],
        "size": s["rsp_ucode"]["size"],
        "symbols": [[0, "gspF5NabooTextStart", "OBJECT", s["rsp_ucode"]["size"]]],
        "relocs": [],
    }

    manifest = {
        "retail_rom_md5": segs["retail_rom_md5"],
        "retail_rom_size": segs["retail_rom_size"],
        "ipl3": segs["ipl3"],
        "modules": r_mpre + [rsp_mod] + r_mpost + r_mdata + r_otext + r_odata,
    }
    with open(MANIFEST_PATH, "w") as f:
        json.dump(manifest, f, indent=1)

    # Emit linker script
    mpre_vma = _parse_int(s["main_pre"]["vma"])
    mdata_vma = _parse_int(s["main_data"]["vma"])
    mdata_at = _parse_int(s["main_data"]["rom_off"]) - segs["game_rom_start"]
    otext_vma = _parse_int(s["ovl_text"]["vma"])
    otext_at = _parse_int(s["ovl_text"]["rom_off"]) - segs["game_rom_start"]
    odata_vma = _parse_int(s["ovl_data"]["vma"])
    odata_at = _parse_int(s["ovl_data"]["rom_off"]) - segs["game_rom_start"]

    ld_lines = [
        "/* Unified Factor 5 N64 Linker Script — BFN64 (NNAE, USA) */",
        "/* Auto-generated by tools/gen_build.py from config/segments.json + config/tu_map.json */",
        "OUTPUT_ARCH(mips)",
        "ENTRY(EntryPoint)",
        'INCLUDE "linker/symbol_addrs.ld"',
        "",
        "SECTIONS",
        "{",
        f"  .main.text 0x{mpre_vma:08X} : AT(0x00000000) SUBALIGN(4)",
        "  {",
    ]
    for _, obj, in_sec, _, _ in e_mpre:
        ld_lines.append(f"    {obj}({in_sec})")
    ld_lines.append("    build/main/rsp_ucode.o(.main.rsp_ucode)")
    for _, obj, in_sec, _, _ in e_mpost:
        ld_lines.append(f"    {obj}({in_sec})")
    ld_lines += [
        "  }",
        "",
        f"  .main.data 0x{mdata_vma:08X} : AT(0x{mdata_at:08X}) SUBALIGN(4)",
        "  {",
    ]
    for _, obj, in_sec, _, _ in e_mdata:
        ld_lines.append(f"    {obj}({in_sec})")
    ld_lines += [
        "  }",
        "",
    ]
    # Emit NOLOAD BSS sections for TUs that define static/global BSS variables
    for tu in sorted([t for t in tus if t.get("bss_vma")], key=lambda t: _parse_int(t["bss_vma"])):
        bvma = _parse_int(tu["bss_vma"])
        obj = f"build/matching/{tu['id']}.o"
        ld_lines += [
            f"  .bss_{bvma:08x} 0x{bvma:08X} (NOLOAD) : SUBALIGN(4)",
            "  {",
            f"    {obj}(.bss* .sbss* COMMON)",
            "  }",
            "",
        ]
    ld_lines += [
        f"  .ovl.text 0x{otext_vma:08X} : AT(0x{otext_at:08X}) SUBALIGN(4)",
        "  {",
    ]
    for _, obj, in_sec, _, _ in e_otext:
        ld_lines.append(f"    {obj}({in_sec})")
    ld_lines += [
        "  }",
        "",
        f"  .ovl.data 0x{odata_vma:08X} : AT(0x{odata_at:08X}) SUBALIGN(4)",
        "  {",
    ]
    for _, obj, in_sec, _, _ in e_odata:
        ld_lines.append(f"    {obj}({in_sec})")
    ld_lines += [
        "  }",
        "",
        "  /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.comment) *(.note*) *(.eh_frame*) *(.pdr) *(.mdebug*) }",
        "}",
    ]
    with open(LD_PATH, "w") as f:
        f.write("\n".join(ld_lines) + "\n")

    # Collect unique object list for Makefile
    all_objs = []
    seen = set()
    def add_obj(p):
        if p not in seen:
            seen.add(p)
            all_objs.append(p)

    for _, obj, _, _, _ in e_mpre: add_obj(obj)
    add_obj("build/main/rsp_ucode.o")
    for _, obj, _, _, _ in e_mpost: add_obj(obj)
    for _, obj, _, _, _ in e_mdata: add_obj(obj)
    for _, obj, _, _, _ in e_otext: add_obj(obj)
    for _, obj, _, _, _ in e_odata: add_obj(obj)

    mk = [
        "# Auto-generated by tools/gen_build.py — BFN64 (NNAE, USA) Matching ROM Build",
        "SHELL := /bin/bash",
        "BUILD := build",
        "EXTRACTED := extracted",
        "ASSETS_DIR ?= $(EXTRACTED)/assets",
        "ROM ?= ../rom_orig.z64",
        "PYTHON ?= $(if $(wildcard ../.venv/bin/python3),../.venv/bin/python3,python3)",
        "",
        "TOOLCHAIN_DIR ?= $(firstword $(wildcard $(BFN_TOOLCHAIN_DIR) $(IJIM_TOOLCHAIN_DIR) $(abspath ../.toolchain) $(abspath .toolchain)))",
        "export BFN_TOOLCHAIN_DIR := $(TOOLCHAIN_DIR)",
        "export IJIM_TOOLCHAIN_DIR := $(TOOLCHAIN_DIR)",
        "",
        "ifneq ($(wildcard $(TOOLCHAIN_DIR)/binutils/usr/bin/mips-linux-gnu-as),)",
        "  BINUTILS := $(TOOLCHAIN_DIR)/binutils/usr/bin",
        "  LIBDIR := $(TOOLCHAIN_DIR)/binutils/usr/lib/x86_64-linux-gnu",
        "  AS := env LD_LIBRARY_PATH=$(LIBDIR) $(BINUTILS)/mips-linux-gnu-as",
        "  LD := env LD_LIBRARY_PATH=$(LIBDIR) $(BINUTILS)/mips-linux-gnu-ld",
        "  OBJCOPY := env LD_LIBRARY_PATH=$(LIBDIR) $(BINUTILS)/mips-linux-gnu-objcopy",
        "else",
        "  AS := mips-linux-gnu-as",
        "  LD := mips-linux-gnu-ld",
        "  OBJCOPY := mips-linux-gnu-objcopy",
        "endif",
        "CC_WRAP := $(PYTHON) tools/sn64_cc_wrap.py",
        "ROM_OUT := $(BUILD)/bfn.z64",
        "PACK_JOBS ?= 3",
        "",
        ".PHONY: all gen extract extract-code disasm verify hygiene clean distclean",
        "",
        "all: $(ROM_OUT)",
        "",
        "gen:",
        "\t$(PYTHON) tools/gen_build.py",
        "",
        "extract:",
        '\t$(PYTHON) tools/extract_assets.py --rom "$(ROM)" --out-dir $(EXTRACTED)',
        "",
        "extract-code:",
        '\t$(PYTHON) tools/extract_assets.py --rom "$(ROM)" --out-dir $(EXTRACTED) --skip-assets',
        "",
        "disasm:",
        '\t$(PYTHON) tools/extract_assets.py --rom "$(ROM)" --out-dir $(EXTRACTED) --disasm-only',
        "",
        "hygiene:",
        "\t$(PYTHON) tools/asm_hygiene_check.py --strict",
        "",
        "GAME_OBJS := " + " ".join(all_objs),
        "",
        "# --- Tier-2 Extracted ASM & Data Modules ---",
    ]

    for mod in manifest["modules"]:
        mid = mod["id"]
        sub = "data" if mod["kind"] == "data" else "asm"
        mk.append(f"$(BUILD)/{mid}.o: $(EXTRACTED)/{sub}/{mid}.s")
        mk.append("\t@mkdir -p $(dir $@)")
        mk.append("\t$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<")
        if mod["kind"] == "data":
            mk.append(f"\t$(CC_WRAP) --trim-elf $@ --section {mod['section']}")
        mk.append("")

    mk.append("# --- Tier-1 Matched C Translation Units ---")
    for tu in tus:
        obj = f"$(BUILD)/matching/{tu['id']}.o"
        src = tu["src"]
        prof = tu["profile"]
        sec = tu["section"]
        extra = tu.get("extra_flags", "")
        mk.append(f"{obj}: {src}")
        mk.append("\t@mkdir -p $(dir $@)")
        mk.append(f"\t$(CC_WRAP) --profile={prof} -I include -I . --section={sec} {extra} $< -o $@")
        mk.append("")

    mk += [
        "$(BUILD)/bfn_game.elf: $(GAME_OBJS) linker/bfn_rom.ld linker/symbol_addrs.ld",
        "\t@mkdir -p $(dir $@)",
        "\t$(LD) -EB -T linker/bfn_rom.ld -Map $(BUILD)/bfn_game.map -o $@ $(GAME_OBJS)",
        "",
        "$(BUILD)/game_segments.bin: $(BUILD)/bfn_game.elf",
        "\t$(OBJCOPY) -O binary --only-section=.main.text --only-section=.main.data $< $(BUILD)/main_seg.bin",
        "\t$(OBJCOPY) -O binary --only-section=.ovl.text --only-section=.ovl.data $< $(BUILD)/ovl_seg.bin",
        "\tcat $(BUILD)/main_seg.bin $(BUILD)/ovl_seg.bin > $@",
        "",
        "$(ROM_OUT): $(EXTRACTED)/boot/ipl3.bin $(BUILD)/game_segments.bin",
        "\t$(PYTHON) tools/pack_rom.py --ipl3-bin $(EXTRACTED)/boot/ipl3.bin --game-bin $(BUILD)/game_segments.bin --assets-dir $(ASSETS_DIR) --out $@ -j $(PACK_JOBS)",
        "",
        "verify: $(ROM_OUT)",
        '\tbash verify_rom.sh $(ROM_OUT) "$(ROM)"',
        "",
        "clean:",
        "\trm -rf $(BUILD)",
        "",
        "distclean: clean",
        "\trm -rf $(EXTRACTED)",
    ]
    with open(MK_PATH, "w") as f:
        f.write("\n".join(mk) + "\n")

    print(f"Generated manifest ({len(manifest['modules'])} residual modules), linker/bfn_rom.ld, Makefile ({len(tus)} matched TUs)")


if __name__ == "__main__":
    main()
