#!/usr/bin/env python3
"""pack_rom.py — Standalone N64 .z64 ROM Image Assembler & Asset Packer for BFN64 (NNAE, USA).

NEVER opens or reads the retail ROM! Synthesizes all 33,554,432 bytes from:
  1. Extracted 64-byte N64 ROM header (`header.bin`, `NNAE`, boot PC `0x80000400`)
  2. Extracted `ipl3.bin` (4,032 B)
  3. Linked `game_segments.bin` (1,345,312 B = 0x148720 B, ROM 0x1000..0x149720)
  4. Volume 1 (`0x149720..0x1FBC2D8`) & Volume 2 (`0x1FBC2D8..0x1FBCA28`) recompressed from raw assets
  5. Deterministic zero tail padding (`0x1FBCA28..0x2000000`)
  6. Derived CIC-NUS-6102 boot checksum pair over `rom[0x1000:0x101000]` (seed `0x3F`).
"""

import argparse
import concurrent.futures
import json
import os
import struct
import sys
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "romforge"))

import hw1_probe  # noqa: E402
import checksums  # noqa: E402

STORED_RAW = 0xFFFFFFFF
GAME_ROM_START = 0x1000
GAME_ROM_END = 0x149720


def _compress_member(task):
    idx, raw_path, codec = task
    raw = open(raw_path, "rb").read()
    mode = codec["mode"]
    if mode == "stored_raw":
        return idx, raw
    strat = {
        "default": zlib.Z_DEFAULT_STRATEGY,
        "filtered": zlib.Z_FILTERED,
        "huffman_only": zlib.Z_HUFFMAN_ONLY,
        "rle": zlib.Z_RLE,
        "fixed": zlib.Z_FIXED,
    }[codec.get("strategy", "default")]
    level = codec.get("level", 9)
    mem_level = codec.get("memLevel", 8)

    if mode == "deflate_recompute":
        co = zlib.compressobj(level, zlib.DEFLATED, 15, mem_level, strat)
        comp = co.compress(raw) + co.flush()
    elif mode == "deflate_recompute_zblock":
        toks = hw1_probe.whole_buffer_tokens(raw)
        if codec.get("period"):
            cuts = list(range(codec["period"], len(toks), codec["period"]))
        else:
            cuts = []
            c = 0
            for bl in codec["blocks"]:
                c += bl
                cuts.append(c)
        co = zlib.compressobj(level, zlib.DEFLATED, 15, mem_level, strat)
        chunks = []
        byte_pos = 0
        for cut in cuts + [len(toks)]:
            t = toks[cut - 1]
            seg_end = t[0] + (t[2] if t[1] == "match" else 1)
            chunks.append(co.compress(raw[byte_pos:seg_end]))
            if cut < len(toks):
                chunks.append(co.flush(zlib.Z_BLOCK))
            byte_pos = seg_end
        chunks.append(co.flush())
        comp = b"".join(chunks)
    else:
        raise ValueError(f"Unknown codec mode: {mode}")

    if "actual_comp_len" in codec and len(comp) != codec["actual_comp_len"]:
        raise RuntimeError(f"Compressed length mismatch on record {idx}: {len(comp)} != {codec['actual_comp_len']}")
    return idx, comp


def serialize_toc(records: list) -> bytes:
    out = bytearray()
    for r in records:
        rec = bytearray(32)
        struct.pack_into(">III", rec, 0, r["comp_off"], r["raw_size"], r["comp_size"])
        rec[12] = r["flags"]
        rec[13] = 1 if (not r["dir"] and r["comp_size"] != STORED_RAW) else 0
        struct.pack_into(">H", rec, 14, (r["span"] << 5) & 0xFFFF)
        nb = r["name"].encode("ascii")[:16]
        rec[16 : 16 + len(nb)] = nb
        out += rec
    return bytes(out)


def load_n64_header(ipl3_bin_path: str) -> bytearray:
    header_path = os.path.join(os.path.dirname(os.path.abspath(ipl3_bin_path)), "header.bin")
    if not os.path.isfile(header_path):
        raise SystemExit(
            f"Extracted 64-byte ROM header not found at {header_path}. Run `make extract` first."
        )
    hdr = bytearray(open(header_path, "rb").read())
    if len(hdr) != 0x40:
        raise SystemExit(f"Expected 64-byte header binary, got {len(hdr)} B")
    return hdr


def pack_volume(image: bytearray, vol_spec: dict, vol_dir: str, workers: int = 4):
    base = vol_spec["base_off"]
    recs = vol_spec["records"]
    toc_bytes = serialize_toc(recs)
    toc_rel = vol_spec["toc_rel_off"]
    toc_word1 = vol_spec["toc_flag_hi"] | len(toc_bytes)

    struct.pack_into(">II", image, base, toc_rel, toc_word1)

    tasks = []
    for r in recs:
        if not r["dir"]:
            tasks.append((r["idx"], os.path.join(vol_dir, r["rel_file"]), r["codec"]))

    payloads = {}
    with concurrent.futures.ProcessPoolExecutor(max_workers=min(4, max(1, workers))) as ex:
        for idx, blob in ex.map(_compress_member, tasks, chunksize=8):
            payloads[idx] = blob

    for r in recs:
        if r["dir"]:
            continue
        blob = payloads[r["idx"]]
        dst = base + r["comp_off"]
        image[dst : dst + len(blob)] = blob

    toc_abs = base + toc_rel
    image[toc_abs : toc_abs + len(toc_bytes)] = toc_bytes


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--ipl3-bin", required=True)
    ap.add_argument("--game-bin", required=True)
    ap.add_argument("--assets-dir", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("-j", "--jobs", type=int, default=4)
    args = ap.parse_args()

    ipl3 = open(args.ipl3_bin, "rb").read()
    if len(ipl3) != 0xFC0:
        raise SystemExit(f"Expected 4,032-byte IPL3 binary, got {len(ipl3)} B")

    game = open(args.game_bin, "rb").read()
    expected_game_len = GAME_ROM_END - GAME_ROM_START
    if len(game) != expected_game_len:
        raise SystemExit(f"Expected {expected_game_len:,}-byte game binary, got {len(game):,} B")

    recipe_path = os.path.join(args.assets_dir, "archive_recipe.json")
    if not os.path.exists(recipe_path):
        raise SystemExit(f"Extracted assets not found at {recipe_path}. Run `make extract` first.")
    recipe = json.load(open(recipe_path, "r"))
    image = bytearray(recipe["image_size"])

    image[0x00:0x40] = load_n64_header(args.ipl3_bin)
    image[0x40:0x1000] = ipl3
    image[GAME_ROM_START:GAME_ROM_END] = game

    pack_volume(image, recipe["vol1"], os.path.join(args.assets_dir, "vol1"), workers=min(4, args.jobs))
    pack_volume(image, recipe["vol2"], os.path.join(args.assets_dir, "vol2"), workers=1)

    crc1, crc2 = checksums.rom_header_checksum(image, 0x1000, 0x3F)
    struct.pack_into(">II", image, 0x10, crc1, crc2)

    os.makedirs(os.path.dirname(os.path.abspath(args.out)), exist_ok=True)
    with open(args.out, "wb") as f:
        f.write(image)
    print(f"Packed standalone ROM -> {args.out} ({len(image):,} bytes, CRC={crc1:08x}/{crc2:08x})")


if __name__ == "__main__":
    main()
