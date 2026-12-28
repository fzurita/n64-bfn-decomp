# Third-Party Notices & Attributions

This repository does **not** contain any retail N64 ROM images,
compressed/uncompressed game assets, IPL3 binaries, RSP microcode binaries,
raw retail data tables, or proprietary SDK binaries. Users must supply their
own legally obtained retail `.z64` copy (`NNAE`, USA, `MD5:
3cb88b934572e7520f35e5458798775b`).

External tools, upstream dependencies, and patches referenced or downloaded by
the build scripts retain their respective licenses:

| Component | Upstream / Provenance | License | How Used |
|---|---|---|---|
| **GCC 2.95.1** & `gcc-2.95.1-w32.patch` | FSF GNU Compiler Collection (`ftp.gnu.org/gnu/gcc/gcc-2.95.1/`) | GPL-2.0 | Downloaded and built from source with a pure 7-file host-porting patch (in `tools/compiler_patches/`) so modern Linux x86_64 matches 32-bit Win32 GCC 2.95.1 output. |
| **IDO 5.3 Static Recomp** | `Emill/ido-static-recomp` | Upstream release license | Downloaded by `setup_toolchain.sh` / `Dockerfile` for compiling `libultra` translation units. |
| **KMC GCC 2.7.2** | `decompals/mips-gcc-2.7.2` | GPL-2.0 | Downloaded by `setup_toolchain.sh` / `Dockerfile` for compiling `zlib` translation units. |
| **GCC 2.8.1 (mips-nintendo-nu64)** | `pmret/gcc-papermario` | GPL-2.0 | Downloaded by `setup_toolchain.sh` / `Dockerfile` for compiling `overlay/audio/gsm_audio_decode.c`. |
| **GNU Binutils (MIPS)** | Debian `binutils-mips-linux-gnu` | GPL-3.0 | Standard system MIPS assembler, linker, and objcopy. |
| **rabbitizer** | `Decompollaborate/rabbitizer` | MIT | Python MIPS disassembler used by optional `make disasm` and matching tools. |
| **pyelftools** | `eliben/pyelftools` | Public Domain | ELF inspection for build and verification scripts. |
| **RT64** | `rt64/rt64` (`d9817c68`) / `fzurita/rt64` (`f5-pc-port`) | MIT (with third-party contribs) | Unified Factor 5 PC-port fork fetched at a pinned SHA by `pc_port/tools/vendor_rt64.sh` for the source-level PC port renderer. |
| **SDL3** | `libsdl-org/SDL` (`release-3.2.10`) | zlib License | Windowing, input, and audio for `pc_port` and `bfn_launcher`. |
| **Dear ImGui** | `ocornut/imgui` (`docking`) | MIT | Front-end UI overlay for `pc_port` and `bfn_launcher`. |
| **zlib** (decompiled retail copy) | Jean-loup Gailly & Mark Adler | zlib License | Matched retail C in `decomp/src/matching/zlib/`. |
| **IJG libjpeg** (decompiled retail copy) | Independent JPEG Group | IJG License | Matched retail C in `decomp/src/matching/libjpeg/`. |
