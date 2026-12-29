# `decomp/` — 100% Byte-Exact N64 Pure-C Decompilation

This directory contains the complete matching Pure-C decompilation of the USA
N64 ROM (`NNAE`, `33,554,432 B`, `MD5: 3cb88b934572e7520f35e5458798775b`):

- **2,344 / 2,344** C functions matched **100% byte-exact** (`1,167,680 / 1,167,680 B` `.text` + `47,499 B` Pure-C `.rodata`, `0` unmatched C functions)
- Reconstructed **1:1 into 263 unified retail `.o` translation units** (`39` `main_pre` + `94` `main_post` `libultra` + `130` `ovl_text`)
- **4 authentic retail compilers**, locked to **8 build profiles**:
  1. **FSF GCC 2.95.1** (`gcc2951_w32_o2_4300_asn64`: 122 TUs; `gcc2951_w32_o2_r4k_asn64`: 38 TUs): all 160 core engine, game overlay, audio runtime, and `libjpeg` TUs (unmodified FSF GCC 2.95.1 codegen, host-ported to x86_64 via `../tools/compiler_patches/gcc2951_w32/`).
  2. **IDO 5.3** (`ido53_o1_mul`: 81, `ido53_o1_m3`: 1, `ido53_o2_mul`: 10, `ido53_o3_mul`: 2): all 94 precompiled `libultra` TUs.
  3. **KMC GCC 2.7.2** (`kmc_o3_asn64`): all 8 precompiled `zlib` TUs.
  4. **GCC 2.8.1** (`gcc281_o2_asn64`): 1 GSM audio decoder TU (`overlay/audio/gsm_audio_decode.c`).
- **0 raw-integer `case` labels** across all `switch` statements
- **0 `asm_hygiene_check.py --strict` failures**
- **0 copyrighted retail bytes in git:** IPL3, RSP microcode (`0x4003A8C0`), raw `.data`/`.rodata` tables, retail hand-written ASM islands (`16,744 B`), linker padding (`1,512 B`), and compressed Volume 1 & Volume 2 assets are all extracted at build time from your own legally obtained retail `.z64`.

## Build & Verify

```bash
# 1. Extract assets, IPL3, and symbolic ROM data/ASM modules from your retail .z64:
make extract ROM="/path/to/nnae_usa.z64"

# 2. Compile all 263 matched C TUs + extracted modules, link ELF, pack 32 MiB ROM, verify MD5 & byte diff:
make -j3 verify ROM="/path/to/nnae_usa.z64"

# 3. Verify strict Pure-C hygiene (no inline asm workarounds in matched C):
make hygiene

# 4. Optional: disassemble extracted hand-ASM modules with rabbitizer into extracted/disasm/:
make disasm ROM="/path/to/nnae_usa.z64"
```

## Directory Layout

| Path | Description |
|---|---|
| `src/` | 263 unified retail C translation units (`main/`, `overlay/{actors,ai,audio,camera,collision,craft,fx,hud,math,sys,terrain,ui,weapons,world}/`, `musyx/`, `libultra/`, `libjpeg/`, `zlib/`) |
| `include/` | Shared C89 struct, enum, and function headers (LP64-safe via `F5_PTR` macros in `types.h`) |
| `linker/` | `bfn_rom.ld` (Main `0x40000400` + Overlay `0x41000000`) and `symbol_addrs.ld` |
| `config/` | Pure-metadata build recipes (`rom_extract_manifest.json`, `segments.json`, `tu_map.json`, `asset_codecs.json`) — zero ROM bytes |
| `tools/` | `extract_assets.py`, `pack_rom.py`, `gen_build.py`, `sn64_cc_wrap.py`, `asm_hygiene_check.py`, `check_all_dw.py`, `rename_symbols.py`, `naming_status.py`, `cc1_diag_correlate.py`, `romforge/` |
| `extracted/` | *(gitignored)* Populated by `make extract` from the user's retail `.z64` |
| `build/` | *(gitignored)* Built `.o` objects, `bfn_game.elf`, and verified 32 MiB `bfn.z64` |
