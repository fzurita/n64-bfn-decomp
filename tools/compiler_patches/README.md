# `tools/compiler_patches/` — Authentic Compiler Host-Port Patches

The entire `n64-bfn-decomp` matching corpus (**2,344 / 2,344** C functions
reconstructed into **263** retail `.o` translation units) compiles with **four
authentic retail toolchains** locked to **eight build profiles** in
`decomp/tools/sn64_cc_wrap.py`:

1. **FSF GCC 2.95.1** (`gcc2951_w32_o2_4300_asn64`: 122 TUs; `gcc2951_w32_o2_r4k_asn64`: 38 TUs):
   All **160** core engine, game overlay, audio runtime, and `libjpeg` TUs
   (unmodified FSF GCC 2.95.1 semantics, `-O2 -mips2 -mgas -msplit-addresses
   -mno-abicalls -fno-pic -fstrict-aliasing`, host-ported to Linux x86_64 via
   `gcc2951_w32/gcc-2.95.1-w32.patch`).
2. **IDO 5.3** (`ido53_o1_mul`: 81, `ido53_o1_m3`: 1, `ido53_o2_mul`: 10, `ido53_o3_mul`: 2):
   All **94** precompiled `libultra` TUs (`-Wab,-r4300_mul -Xcpluscomm`).
3. **KMC GCC 2.7.2** (`kmc_o3_asn64`):
   All **8** precompiled `zlib` TUs (`-O3 -mips2 -funsigned-char`).
4. **GCC 2.8.1** (`gcc281_o2_asn64`):
   1 GSM audio decoder TU (`overlay/audio/gsm_audio_decode.c`).

This folder holds only source-level host-porting patches (compiler binaries are
never committed). Run `bash tools/setup_toolchain.sh` (or build the root
`Dockerfile`) to download and build all four compilers automatically.

## Active Patch: `gcc2951_w32/gcc-2.95.1-w32.patch`

To run unmodified FSF GCC 2.95.1 targeting `mips-elf` natively on modern Linux
x86_64 with 100% byte-identical output to 32-bit Win32 `cc1.exe`,
`gcc2951_w32/gcc-2.95.1-w32.patch` applies a pure 7-file host-porting patch
(32-bit `HOST_WIDE_INT`, LP64 `CONST_DOUBLE` extraction preserving `-0.0f`,
`& 0xffffffffUL` print masks, and modern `obstack.h` fixes) built with
`-fwrapv -fno-strict-aliasing`. See `gcc2951_w32/BUILD.md` for the complete
recipe and `MD5SUMS.txt` for the verified upstream FSF tarball digest.
