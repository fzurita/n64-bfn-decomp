# Architecture Overview

`n64-bfn-decomp` organizes both the matching N64 ROM build (`decomp/`) and the
source-level native PC port (`pc_port/`) around a **single canonical source of
truth**: the 100% byte-exact Pure-C decompilation in `decomp/` and the user's
own legally obtained retail `.z64` ROM (`NNAE`, `33,554,432 B`, `MD5:
3cb88b934572e7520f35e5458798775b`).

```
  Retail .z64 (user-supplied, MD5 3cb88b934572e7520f35e5458798775b)
        │
        ▼  make -C decomp extract
  decomp/extracted/  (assets, IPL3, symbolic data & hand-ASM slices — gitignored)
        │
        ▼  make -C decomp verify   (GCC 2.95.1 + IDO 5.3 + KMC 2.7.2 + GCC 2.8.1 + MIPS ld)
  ├── decomp/build/bfn.z64        (32 MiB retail ROM — 0 differing bytes!)
  └── decomp/build/bfn_game.elf   (ELF32-BE with all 5,044 retail symbols)
        │
        ▼
  pc_port/ (Source-Level Native PC Port — BFN64)
  • Compiles all 263 decomp C TUs directly to native x86_64
  • 8 minimal LP64/runtime compatibility overlays + 3 zero-fuzz feature patches
  • Sparse 32-bit guest VA mirror (KUSEG 0x40000000 / KSEG0 0x80000000 / KSEG1 0xA0000000)
  • HLE OS/threads/audio/ASM rewrites + full-VM deterministic save states
  • RT64 renderer + 3D/2D/heightfield-terrain/water microcode HLE + SDL3 + Dear ImGui
```

## Retail Memory Map (`decomp/linker/bfn_rom.ld`)

| Segment | Guest VMA | ROM File Offset | Size | Contents |
|---|---|---|---|---|
| N64 Header | — | `0x000000` | `0x40` (64 B) | Big-endian header (`NNAE`, entry `0x80000400`) |
| IPL3 Bootcode | `0xA4000040` | `0x000040` | `0xFC0` (4,032 B) | Extracted at build time from user's ROM |
| `.main.text` (pre) | `0x40000400` | `0x001000` | `0x3A4C0` (238,784 B) | Core engine, graphics/DL renderer, audio runtime |
| `.main.rsp_ucode` | `0x4003A8C0` | `0x03B4C0` | `0x3D70` (15,728 B) | Custom RSP microcode (extracted at build time) |
| `.main.text` (post) | `0x4003E630` | `0x03F230` | `0xD0A0` (53,408 B) | `libultra` runtime (94 TUs, IDO 5.3) |
| `.main.data` | `0x4004B6D0` | `0x04C2D0` | `0x230A0` (143,520 B) | Main initialized data & `.rodata` |
| `.main.bss` | `0x4006E770` | — | `0x38D70` (232,816 B) | Main zero-initialized BSS |
| `.ovl.text` | `0x41000000` | `0x06F370` | `0xDA330` (893,744 B) | Game overlay: actors, craft physics, terrain/water, UI/HUD, `libjpeg`, `zlib`, GSM audio |
| `.ovl.data` | `0x410DA330` | `0x1496A0` | `0x80` (128 B) | Overlay initialized data |
| Volume 1 (`data`) | — | `0x149720` | `0x1E6A1C8` (~31.9 MiB) | Compressed level, terrain, texture, and audio filesystem (repacked by `pack_rom.py`) |
| Volume 2 (`dbg_font`) | — | `0x1FBC2F8` | `0x750` (1,872 B) | Debug font archive |

## Zero-Copyright-In-Git Design

`decomp/` stores **zero** retail ROM bytes, game assets, IPL3 binaries, RSP
microcode binaries, raw `.data` word dumps, or retail hand-written assembly
bodies. It commits only:
1. Human-authored Pure-C sources (`decomp/src/matching/**`) and headers (`decomp/include/`).
2. Pure-metadata extraction recipes (`decomp/config/rom_extract_manifest.json`,
   `decomp/config/segments.json`, `decomp/config/asset_codecs.json`) containing
   zero ROM payload bytes.

`make -C decomp extract ROM=...` extracts the IPL3, RSP microcode, raw data
sections, hand-written ASM islands, and game assets from the user's retail
`.z64` at build time while linking all **5,044** ELF symbols cleanly into
`decomp/build/bfn_game.elf`.
