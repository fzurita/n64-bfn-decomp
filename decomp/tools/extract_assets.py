#!/usr/bin/env python3
"""extract_assets.py — Reproducible build-time ROM extractor for n64-bfn-decomp.

Extracts all ROM-derived build inputs into `extracted/` (gitignored):
  1. `extracted/boot/header.bin` (64 B N64 ROM header) & `extracted/boot/ipl3.bin` (4,032 B CIC-NUS-6102 IPL3)
  2. `extracted/asm/*.s` & `extracted/data/*.s` (Tier-2 symbolic assembly & data slices)
  3. `extracted/assets/{vol1,vol2,archive_recipe.json}` (uncompressed assets + recompression recipe)
  4. Optional `--disasm` / `--disasm-only` via rabbitizer.
"""

import argparse
import hashlib
import json
import os
import struct
import sys
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
DECOMP_DIR = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(HERE, "romforge"))

import lvlfs_toc  # noqa: E402

EXPECTED_MD5 = "3cb88b934572e7520f35e5458798775b"
EXPECTED_SIZE = 33554432


def _emit_module_s(rom: bytes, mod: dict, out_path: str):
    sec = mod["section"]
    flags = "ax" if (sec.endswith(".text") or sec.endswith(".rsp_ucode")) else "aw"
    rom_off = mod["rom_off"]
    size = mod["size"]
    blob = rom[rom_off : rom_off + size]
    assert len(blob) == size, f"Short read for {mod['id']}: {len(blob)} != {size}"

    syms_by_off = {}
    for off, name, stype, ssz in mod.get("symbols", []):
        syms_by_off.setdefault(off, []).append((name, stype, ssz))

    relocs_by_off = {}
    for off, rsym, addend in mod.get("relocs", []):
        relocs_by_off[off] = (rsym, addend)

    boundaries = sorted(set([0, size] + list(syms_by_off.keys()) + list(relocs_by_off.keys())))
    boundaries = [b for b in boundaries if 0 <= b <= size]
    if boundaries[-1] != size:
        boundaries.append(size)

    lines = [
        f"/* Auto-extracted from user retail ROM ({mod['id']}, {mod['vma']}, {size} B) */",
        ".set noat",
        ".set noreorder",
        f'.section {sec}, "{flags}", @progbits',
        "",
    ]

    pos = 0
    while pos < size:
        if pos in syms_by_off:
            for name, stype, _ in syms_by_off[pos]:
                lines.append(f".globl {name}")
                if stype == "FUNC":
                    lines.append(f".type {name}, @function")
                elif stype == "OBJECT":
                    lines.append(f".type {name}, @object")
                lines.append(f"{name}:")

        if pos in relocs_by_off:
            rsym, addend = relocs_by_off[pos]
            if addend == 0:
                lines.append(f"  .4byte {rsym}")
            elif addend > 0:
                lines.append(f"  .4byte {rsym} + 0x{addend:x}")
            else:
                lines.append(f"  .4byte {rsym} - 0x{-addend:x}")
            pos += 4
            continue

        nxt = size
        for b in boundaries:
            if b > pos:
                nxt = b
                break

        cur = pos
        vma_unaligned = (int(mod["vma"], 0) & 3) != 0
        while cur < nxt:
            if not vma_unaligned and (cur % 4) == 0 and (nxt - cur) >= 4:
                w = struct.unpack_from(">I", blob, cur)[0]
                lines.append(f"  .4byte 0x{w:08x}")
                cur += 4
            else:
                end = min(nxt, cur + 16) if vma_unaligned else (min(nxt, (cur + 4) & ~3) if (cur % 4) != 0 else nxt)
                bs = ", ".join(f"0x{b:02x}" for b in blob[cur:end])
                lines.append(f"  .byte {bs}")
                cur = end
        pos = nxt

    if size in syms_by_off:
        for name, stype, _ in syms_by_off[size]:
            lines.append(f".globl {name}")
            lines.append(f"{name}:")

    sized = [(name, ssz) for _, name, _, ssz in mod.get("symbols", []) if ssz > 0]
    if sized:
        lines.append("")
        for name, ssz in sized:
            lines.append(f".size {name}, {ssz}")

    os.makedirs(os.path.dirname(out_path), exist_ok=True)
    with open(out_path, "w") as f:
        f.write("\n".join(lines) + "\n")


def _disasm_asm_modules(rom: bytes, manifest: dict, out_root: str):
    try:
        import rabbitizer
    except ImportError:
        raise SystemExit("ERROR: `rabbitizer` is not installed in this Python environment.")

    dis_root = os.path.join(out_root, "disasm")
    count = 0
    for mod in manifest["modules"]:
        if mod["kind"] != "asm":
            continue
        vma_base = int(mod["vma"], 16)
        rom_off = mod["rom_off"]
        size = mod["size"]
        blob = rom[rom_off : rom_off + size]
        syms_by_off = {}
        for off, name, stype, _ in mod.get("symbols", []):
            syms_by_off.setdefault(off, []).append(name)

        lines = [
            f"/* Disassembled ASM module {mod['id']} ({mod['vma']}, {size} B) */",
            f'.section {mod["section"]}, "ax", @progbits',
            "",
        ]
        for off in range(0, size, 4):
            if off in syms_by_off:
                for name in syms_by_off[off]:
                    lines.append(f".globl {name}")
                    lines.append(f"{name}:")
            if off + 4 <= size:
                word = struct.unpack_from(">I", blob, off)[0]
                vram = vma_base + off
                insn = rabbitizer.Instruction(word, vram=vram)
                lines.append(f"  /* {vram:08X} {word:08X} */  {insn.disassemble()}")
        out_path = os.path.join(dis_root, f"{mod['id']}.s")
        os.makedirs(os.path.dirname(out_path), exist_ok=True)
        with open(out_path, "w") as f:
            f.write("\n".join(lines) + "\n")
        count += 1
    print(f"Disassembled {count} ASM modules -> {dis_root}")


def extract_assets_volumes(rom: bytes, codecs_path: str, assets_dir: str):
    comp_recipes = json.load(open(codecs_path, "r"))
    toc_blob = lvlfs_toc.load_toc(rom)
    recs = lvlfs_toc.parse_records(toc_blob)
    leaves, _ = lvlfs_toc.enumerate_tree(recs)
    leaf_by_idx = {m["idx"]: m for m in leaves}

    vol1_dir = os.path.join(assets_dir, "vol1")
    vol2_dir = os.path.join(assets_dir, "vol2")
    os.makedirs(vol1_dir, exist_ok=True)
    os.makedirs(vol2_dir, exist_ok=True)

    recipe_records = []
    for r in recs:
        entry = {
            "idx": r["idx"],
            "name": r["name"],
            "dir": r["dir"],
            "flags": r["flags"],
            "span": r["span"],
            "comp_off": r["comp_off"],
            "raw_size": r["raw_size"],
            "comp_size": r["comp_size"],
        }
        if not r["dir"]:
            m = leaf_by_idx[r["idx"]]
            rel_file = m["path"]
            out_path = os.path.join(vol1_dir, rel_file)
            os.makedirs(os.path.dirname(out_path), exist_ok=True)
            if m["kind"] == "STORED-RAW":
                raw = rom[m["abs_off"] : m["abs_off"] + m["raw_size"]]
                entry["codec"] = {"mode": "stored_raw"}
            else:
                buf = rom[m["abs_off"] : m["abs_off"] + m["comp_size"] + 32]
                d = zlib.decompressobj()
                raw = d.decompress(buf)
                actual_comp_len = len(buf) - len(d.unused_data)
                if len(raw) != m["raw_size"]:
                    raise SystemExit(f"Decompress size mismatch for {rel_file}")
                crec = dict(comp_recipes[rel_file])
                crec["actual_comp_len"] = actual_comp_len
                entry["codec"] = crec
            with open(out_path, "wb") as f:
                f.write(raw)
            entry["rel_file"] = rel_file
            entry["raw_md5"] = hashlib.md5(raw).hexdigest()
        recipe_records.append(entry)

    vol2_base = lvlfs_toc.VOL2_BASE
    v2_toc_rel = int.from_bytes(rom[vol2_base : vol2_base + 4], "big")
    v2_toc_len = int.from_bytes(rom[vol2_base + 4 : vol2_base + 8], "big")
    v2_recs_raw = lvlfs_toc.parse_records(
        rom[vol2_base + v2_toc_rel : vol2_base + v2_toc_rel + v2_toc_len]
    )
    if len(v2_recs_raw) != 1 or v2_recs_raw[0]["name"] != "dbg_font":
        raise SystemExit(f"Unexpected Volume 2 TOC: {v2_recs_raw}")
    v2r = v2_recs_raw[0]
    dbg_raw = rom[vol2_base + v2r["comp_off"] : vol2_base + v2r["comp_off"] + v2r["raw_size"]]
    with open(os.path.join(vol2_dir, "dbg_font.bin"), "wb") as f:
        f.write(dbg_raw)

    recipe = {
        "image_size": EXPECTED_SIZE,
        "vol1": {
            "base_off": lvlfs_toc.ARCHIVE_BASE,
            "toc_rel_off": lvlfs_toc.TOC_OFF - lvlfs_toc.ARCHIVE_BASE,
            "toc_flag_hi": 0x80000000,
            "records": recipe_records,
        },
        "vol2": {
            "base_off": vol2_base,
            "toc_rel_off": v2_toc_rel,
            "toc_flag_hi": 0x00000000,
            "records": [
                {
                    "idx": 0,
                    "name": "dbg_font",
                    "dir": False,
                    "flags": v2r["flags"],
                    "span": v2r["span"],
                    "comp_off": v2r["comp_off"],
                    "raw_size": v2r["raw_size"],
                    "comp_size": v2r["comp_size"],
                    "codec": {"mode": "stored_raw"},
                    "rel_file": "dbg_font.bin",
                    "raw_md5": hashlib.md5(dbg_raw).hexdigest(),
                }
            ],
        },
    }
    recipe_path = os.path.join(assets_dir, "archive_recipe.json")
    with open(recipe_path, "w") as f:
        json.dump(recipe, f, indent=1)
    print(f"Extracted {len(leaves)} Volume 1 assets + dbg_font -> {assets_dir}")


def main():
    ap = argparse.ArgumentParser(description="Extract ROM-derived assets, IPL3, data, and ASM from retail .z64")
    ap.add_argument("--rom", required=True, help="Path to user-supplied retail NNAE (USA) .z64 ROM")
    ap.add_argument("--out-dir", default=os.path.join(DECOMP_DIR, "extracted"))
    ap.add_argument("--manifest", default=os.path.join(DECOMP_DIR, "config", "rom_extract_manifest.json"))
    ap.add_argument("--codecs", default=os.path.join(DECOMP_DIR, "config", "asset_codecs.json"))
    ap.add_argument("--skip-assets", action="store_true", help="Skip re-extracting Vol1/Vol2 assets if already present")
    ap.add_argument("--disasm", action="store_true")
    ap.add_argument("--disasm-only", action="store_true")
    args = ap.parse_args()

    if not os.path.isfile(args.rom):
        raise SystemExit(f"ERROR: Retail ROM not found: {args.rom}")

    rom = open(args.rom, "rb").read()
    if len(rom) != EXPECTED_SIZE:
        raise SystemExit(f"ERROR: Expected {EXPECTED_SIZE:,}-byte .z64 ROM, got {len(rom):,} B.")
    rom_md5 = hashlib.md5(rom).hexdigest()
    if rom_md5 != EXPECTED_MD5:
        raise SystemExit(f"ERROR: Retail ROM MD5 mismatch: got {rom_md5}, expected {EXPECTED_MD5}")

    manifest = json.load(open(args.manifest, "r"))
    os.makedirs(args.out_dir, exist_ok=True)

    if args.disasm_only:
        _disasm_asm_modules(rom, manifest, args.out_dir)
        return

    ipl3_spec = manifest["ipl3"]
    boot_dir = os.path.join(args.out_dir, "boot")
    os.makedirs(boot_dir, exist_ok=True)
    header_path = os.path.join(boot_dir, "header.bin")
    with open(header_path, "wb") as f:
        f.write(rom[0x00:0x40])
    ipl3_path = os.path.join(boot_dir, "ipl3.bin")
    with open(ipl3_path, "wb") as f:
        f.write(rom[ipl3_spec["rom_off"] : ipl3_spec["rom_off"] + ipl3_spec["size"]])
    print(f"Extracted header (64 B) + IPL3 ({ipl3_spec['size']} B) -> {boot_dir}")

    n_data = 0
    n_asm = 0
    for mod in manifest["modules"]:
        sub = "data" if mod["kind"] == "data" else "asm"
        out_s = os.path.join(args.out_dir, sub, f"{mod['id']}.s")
        _emit_module_s(rom, mod, out_s)
        if mod["kind"] == "data":
            n_data += 1
        else:
            n_asm += 1
    print(f"Extracted {n_data} data modules + {n_asm} ASM modules -> {args.out_dir}/{{data,asm}}")

    assets_dir = os.path.join(args.out_dir, "assets")
    if not (args.skip_assets and os.path.isfile(os.path.join(assets_dir, "archive_recipe.json"))):
        extract_assets_volumes(rom, args.codecs, assets_dir)

    if args.disasm:
        _disasm_asm_modules(rom, manifest, args.out_dir)

    print("EXTRACT: GREEN")


if __name__ == "__main__":
    main()
