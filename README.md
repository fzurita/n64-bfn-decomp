# BFN64 (`n64-bfn-decomp`)

An unofficial, open-source, 100% byte-exact C decompilation and native
source-level PC port (**BFN64**, `pc_port/`) compatible with the USA N64 ROM
(`NNAE`, `33,554,432 B`, `MD5: 3cb88b934572e7520f35e5458798775b`).

> **Legal & Copyright Notice:** This is an unofficial, non-commercial,
> open-source software preservation project and is **not** affiliated with,
> endorsed by, or sponsored by any original game publisher, developer,
> licensor, or hardware manufacturer. All rights belong to their respective
> owners.
>
> This repository and its releases contain **zero** copyrighted retail ROM
> bytes, game assets, IPL3 binaries, RSP microcode binaries, raw ROM data
> tables, or retail hand-written assembly dumps. Every build and runtime loads
> ROM data directly from your own legally obtained retail `.z64` copy
> (`MD5: 3cb88b934572e7520f35e5458798775b`).

---

## Project Pillars

| Directory | What it provides | Verified Output |
|---|---|---|
| [`decomp/`](decomp/README.md) | **100% matching N64 Pure-C decompilation:** all **2,344 / 2,344** C functions (`1,167,680 / 1,167,680 B` `.text` + `47,499 B` `.rodata`) reconstructed 1:1 into **263 unified retail `.o` translation units** (`0` raw-integer switch cases, real named structs/enums, `0` asm-hygiene violations). | `bfn.z64` (`MD5 3cb88b934572e7520f35e5458798775b`, `0` diff bytes) + `bfn_game.elf` (`5,044` symbols) |
| [`pc_port/`](pc_port/README.md) | **Source-level native PC port (`BFN64`):** compiles the 263 retail C TUs directly to x86_64 (8 minimal compatibility overlays + 3 zero-fuzz feature patches), sparse 32-bit guest VA mirror, HLE OS/threads/audio, **60 FPS gameplay / up to 120 FPS interpolation**, **true 16:9 widescreen**, **HD HUD/font rendering**, **deterministic save states**, and **RT64** (heightfield terrain, animated water, 3D/2D microcode HLE, SDL3, Dear ImGui). | Linux stub, Linux RT64 offline & interactive, Windows x86_64 (`pc_port_boot.exe` + `bfn_launcher.exe`, Vulkan + D3D12) |
| [`tools/`](tools/README.md) | **Reproducible matching toolchain & kit:** pure 7-file **GCC 2.95.1** x86_64 host-porting patch, automated 4-compiler installer (`setup_toolchain.sh` + `Dockerfile`), and standalone ROM-agnostic matching tools (`fingerprint_rom.py`, `compare_o.py`, `decomp_audit.py`). | Reproducible on Linux & Docker |
| [`docs/`](docs/ARCHITECTURE.md) | Architecture overview, retail memory map, zero-copyright extraction pipeline, and GCC 2.95.1 matching notes ([`decomp/docs/MATCHING_TRICKS.md`](decomp/docs/MATCHING_TRICKS.md)). | Complete build & engineering reference |

---

## PC Port Showcase & Features

The native source-level PC port (`pc_port/`) compiles the matched C decompilation directly to native x86_64 and enhances gameplay with modern high-frame-rate, widescreen, renderer, input, and quality-of-life features via clean build-time patches (`pc_port/patches/decomp/`) while keeping `decomp/` 100% byte-exact.

![BFN64 PC Port running Level 01 in 16:9 widescreen at 60 FPS with RT64 and Dear ImGui GUI](docs/images/pc_port_widescreen.png)
*In-game Level 01 running natively in 16:9 widescreen at 60 FPS (`SIM 60.0`, `VI/s 60.0`, `1280x720`) with edge-anchored widescreen HUD, Dear ImGui menu bar, and live status bar.*

| Frame Rate, Aspect Ratio & Settings Menu | Controls & Gamepad Remapping |
| :---: | :---: |
| ![BFN64 PC Port Frame Rate and Game Settings GUI](docs/images/pc_port_gui_framerate.png) | ![BFN64 PC Port Controls and Gamepad Dialog](docs/images/pc_port_gui_controls.png) |

### Key `pc_port` Features

- **60 FPS Gameplay & Up to 120 FPS Interpolation:** Native `dt`-driven **60 FPS** gameplay — switchable live between `60 FPS (Smooth)` and `30 FPS (Retail)` (`--physics-fps=30|60`) — paired with **RT64** frame interpolation up to **120 FPS** using split per-object world transforms and shared camera transforms.
- **True Native Widescreen & Ultrawide:** Enabled by default (`16:9`), with live switching between `Original (4:3)`, `Widescreen (Expand)`, and `Widescreen (16:9)` (`--widescreen` / `--aspect=4:3|expand|16:9`), edge-anchored HUD & 3D radar alignment, and widened CPU frustum culling across all three culling paths (outdoor heightfield terrain, indoor portal PVS sectors, and 3D object spheres) so geometry never pops out at 16:9 screen edges.
- **Modern RT64 Graphics (Vulkan & D3D12):** Custom 3D/2D + heightfield terrain + animated two-layer sine-wave water microcode HLE ([`fzurita/rt64` `ijim` branch](https://github.com/fzurita/rt64/tree/ijim)), **8 MiB Expansion Pak Hi-Res mode enabled by default** (`--ram=4` for 4 MiB), and crisp HD anti-aliased I4 font/HUD combiner rendering without dark edge fringes.
- **Interactive SDL3 + Dear ImGui Front-End & Launcher (`bfn_launcher`):** DPI-aware launcher with ROM picker, drag-and-drop, and MD5 verification; single-window in-game menu bar (`Game`, `States`, `Help`), live status bar (`FPS`, `SIM`, `VI/s`, frame counter, resolution, speed, renderer, input, audio), fullscreen (`F11`), pause (`P`), speed presets (`1x`/`2x`/`4x`/`Unlimited`), volume (`0–150%`) & mute, and persisted settings (`bfn_pc.cfg`).
- **Full Keyboard + Gamepad Remapping:** Simultaneous keyboard and SDL3 controller input with an in-app **Controls & Gamepad** dialog covering all buttons, analog stick, and C-buttons.
- **Deterministic Save States & Save Persistence:** 10 quick-access full-VM save-state slots (`F5` save / `F7` or `F9` load), arbitrary `.ck` file save/load (`Ctrl+S` / `Ctrl+L`), plus persistent EEPROM and Controller Pak storage.
- **Native Audio Synthesis HLE:** Real-time host stereo PCM playback via SDL3 with low-latency preroll buffering.
- **Cross-Platform:** Native Linux builds (interactive RT64, offline headless capture, and fast stub) plus self-contained Windows x86_64 MinGW cross-builds (`pc_port_boot.exe`, `bfn_launcher.exe`, zero external MinGW DLL dependencies).

---

## Prerequisites

You need your own legally obtained big-endian retail `.z64` ROM (`NNAE`, USA, `33,554,432 B`, `MD5: 3cb88b934572e7520f35e5458798775b`).

Choose **Option A (Docker — recommended, 100% reproducible)** or **Option B (Native Debian/Ubuntu Linux)**:

- **Option A — Docker:** Only `docker` is required on the host. The [`Dockerfile`](Dockerfile) installs all 4 authentic N64 compilers (patched FSF GCC 2.95.1, IDO 5.3, KMC GCC 2.7.2, GCC 2.8.1), `binutils-mips-linux-gnu`, Python (`rabbitizer`, `pyelftools`), CMake, Ninja, GCC, and Vulkan/X11/ALSA/DBus/GTK3 dev headers.
- **Option B — Native Debian/Ubuntu Linux:**
  ```bash
  sudo apt-get update && sudo apt-get install -y \
    bash binutils-mips-linux-gnu bison build-essential cmake curl flex git \
    libasound2-dev libdbus-1-dev libgtk-3-dev libvulkan-dev libx11-dev \
    libxext-dev libxrandr-dev ninja-build patch pkg-config python3-venv texinfo
  # Install Python deps + the 4 authentic N64 compilers:
  python3 -m venv .venv && .venv/bin/pip install -r tools/requirements.txt
  bash tools/setup_toolchain.sh ./.toolchain 3
  export BFN_TOOLCHAIN_DIR="$PWD/.toolchain"
  export PATH="$PWD/.venv/bin:$PATH"
  ```
  *(For Linux → Windows x86_64 cross-builds of `pc_port`, also install `sudo apt-get install -y mingw-w64`.)*

---

## Quick Start

### 1. Build the Reproducible Toolchain Container (Option A)

```bash
docker build -t n64-bfn-decomp .
```

### 2. Extract ROM Assets & Build a 100% Byte-Exact N64 ROM

```bash
docker run --rm --user "$(id -u):$(id -g)" \
  -v "$PWD":/work \
  -v /path/to/roms:/roms:ro \
  n64-bfn-decomp \
  bash -lc '
    cd /work/decomp
    make extract ROM="/roms/nnae_usa.z64"
    make -j3 verify ROM="/roms/nnae_usa.z64"
    make hygiene
  '
```

*(On native Linux Option B, run the same `make` commands directly inside `decomp/`.)*

This produces:
- `decomp/build/bfn_game.elf` (linked MIPS ELF with all 5,044 retail symbols — consumed by `pc_port`)
- `decomp/build/bfn.z64` (`33,554,432 B`, `MD5 3cb88b934572e7520f35e5458798775b`, `CRC 3d02989b/d4a381e2`, `0 differing bytes`, `VERIFY_ROM: GREEN`)
- Optional readable disassembly of extracted hand-written retail ASM islands: `make -C decomp disasm ROM=...`

### 3. Build & Run the Source-Level PC Port (`pc_port`)

Requires `decomp/build/bfn_game.elf` from Step 2:

```bash
# A. Fast headless stub build (no GPU required):
cmake -S pc_port -B pc_port/build_stub -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DPC_PORT_MATCHED_SOURCES=ON -DPC_PORT_HLE_THREADS=ON
cmake --build pc_port/build_stub -j3 --target pc_port_boot
./pc_port/build_stub/pc_port_boot --rom="/path/to/nnae_usa.z64" --boot-seconds=30

# B. Interactive RT64 + SDL3 + Dear ImGui build (Linux):
bash pc_port/tools/vendor_rt64.sh
cmake -S pc_port -B pc_port/build_interactive -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DPC_PORT_MATCHED_SOURCES=ON -DPC_PORT_HLE_THREADS=ON -DPC_PORT_INTERACTIVE=ON
cmake --build pc_port/build_interactive -j3 --target pc_port_boot bfn_launcher
./pc_port/build_interactive/pc_port_boot \
  --rom="/path/to/nnae_usa.z64" --interactive --widescreen --physics-fps=60 --max-fps=120

# C. Windows x86_64 cross-build from Linux (auto-fetches SDL3 3.2.10, needs mingw-w64):
cmake -S pc_port -B pc_port/build_win -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/pc_port/cmake/toolchain-mingw-pcport.cmake" \
  -DPC_PORT_MATCHED_SOURCES=ON -DPC_PORT_HLE_THREADS=ON -DPC_PORT_INTERACTIVE=ON
cmake --build pc_port/build_win -j3 --target pc_port_boot bfn_launcher
# Output: pc_port/build_win/{pc_port_boot.exe, bfn_launcher.exe}
#         + pc_port/build_win/third_party/rt64/{dxcompiler.dll, dxil.dll}
```

See [`pc_port/README.md`](pc_port/README.md) for all runtime CLI options, offline capture mode, and GUI hotkeys.

---

## Documentation

- [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) — Repository layout, retail memory map, and zero-copyright ROM extraction architecture
- [`decomp/README.md`](decomp/README.md) — Matching decompilation compiler profiles, build targets, and directory map
- [`pc_port/README.md`](pc_port/README.md) — Source-level PC port architecture, build flavors, CLI flags, and feature patches
- [`tools/README.md`](tools/README.md) — Toolchain setup scripts, GCC 2.95.1 Win32 host-port patch, and matching toolkit
- [`decomp/docs/MATCHING_TRICKS.md`](decomp/docs/MATCHING_TRICKS.md) — 47 documented GCC 2.95.1 Pure-C matching levers
- [`CONTRIBUTING.md`](CONTRIBUTING.md) — Contribution workflow and hard verification invariants

## License

Original repository code is licensed under the [MIT License](LICENSE). See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for third-party upstream toolchains, patches, and libraries.
