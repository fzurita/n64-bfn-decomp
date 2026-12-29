# `pc_port/` — Native Source-Level PC Port (`BFN64`)

A native 64-bit PC port that compiles the **263 unified retail C translation
units from `../decomp/src/` directly to x86_64 host code**, using:

- **Sparse 32-bit guest VA mirror** (`src/pc_guestmem.c`): maps a physical-indexed memfd (or Windows virtual mapping) into KUSEG (`0x40000000`), KSEG0 (`0x80000000`), and KSEG1 (`0xA0000000`) so N64 virtual addresses and `F5_PTR` guest dereferences work natively on LP64 without altering game logic.
- **8 minimal compatibility overlays** (`src/matched_compat/`) + **4 zero-fuzz feature patches** (`patches/decomp/`): host/runtime adaptations live in `matched_compat/` (`dl_renderer.c`, `heap.c`, `drive_mount.c`, `pimgr.c`, `vimgr.c`, `devmgr.c`, `contreaddata.c`, `timerintr.c`) and optional gameplay enhancements (60/30 FPS, 16:9 widescreen frustums, HD I4 font combiner, shadow ground fix) are applied at CMake configure time into `build*/patched_decomp/`, leaving `../decomp/src/` 100% untouched and byte-exact.
- **HLE OS, fiber threads, audio synthesis, and ASM rewrites** (`src/hle/`): host-native replacements for retail hand-written MIPS assembly routines and `libultra` OS threads (`PC_PORT_HLE_THREADS=ON`).
- **RT64 renderer + custom 3D/2D/terrain/water GBI HLE** ([`fzurita/rt64` `f5-pc-port`](https://github.com/fzurita/rt64/tree/f5-pc-port) + `src/gfx/pc_gfx_rt64.cpp`): unified Factor 5 RT64 fork fetched at a pinned SHA by `tools/vendor_rt64.sh` (no repo-local RT64 patches), providing SDL3 windowing, offline headless capture, 3D/2D + heightfield terrain + animated two-layer sine-wave water microcode HLE, high-FPS interpolation with split world/camera transforms, true widescreen viewport expansion, MinGW cross-build support, and Dear ImGui chrome.
- **Embedded ELF metadata** (`tools/gen_embedded_elf.py`): embeds section ranges and function-pointer metadata from `../decomp/build/bfn_game.elf` at build time so runtime only needs the retail `.z64`.

## Features

- **60 FPS Gameplay & Up to 120 FPS Interpolation** (`patches/decomp/02_fps60.patch`):
  - Native `dt`-driven **60 FPS** gameplay — switchable live between `60 FPS (Smooth)` and `30 FPS (Retail)` via `Game → Frame Rate` or `--physics-fps=30|60`.
  - RT64 frame interpolation renders smoothly up to **120 FPS** (`30`, `60`, `90`, `120` FPS presets via `Game → Frame Rate` or `--max-fps=N`, automatically capped to the monitor refresh rate) using split per-object world transforms and shared camera transforms.
- **True Native Widescreen & Ultrawide** (`patches/decomp/03_widescreen.patch` + `dl_renderer.c`):
  - Live aspect-ratio modes under `Game → Aspect Ratio` (or `--widescreen`, `--aspect=4:3|expand|16:9`): `Original (4:3)`, `Widescreen (Expand)`, and `Widescreen (16:9)`.
  - Widened CPU frustum culling across outdoor heightfield terrain (`camera_core.c`), indoor PVS portal sectors (`world_sector.c`), and 3D object spheres (`math_lib.c`) prevents edge pop-in.
- **HD HUD & Crisp Text** (`patches/decomp/04_hd_hud.patch`):
  - Fixes anti-aliased I4 font/HUD combiner blending (`RGB = PRIM, A = TEX0*PRIM`) to remove dark grey fringes around white and colored glyphs.
- **8 MiB Expansion Pak Hi-Res by Default**:
  - Boots in 8 MiB Expansion Pak mode automatically (toggle in `Game → 8 MiB RAM (next boot)` or pass `--ram=4`).
- **Interactive Dear ImGui GUI & Launcher (`bfn_launcher`)**:
  - Top menu bar (`Game`, `States`, `Help`), toggleable status bar, fullscreen (`F11`), pause (`P`), emulation speed (`1x`/`2x`/`4x`/`Unlimited`), volume (`0–150%`) & mute, simultaneous keyboard + SDL3 gamepad rebinding, and persisted config (`bfn_pc.cfg`).
- **Deterministic Save States & Save Persistence**:
  - 10 full-VM save-state slots (`F5` quick-save, `F7`/`F9` quick-load, `F6` cycle slot, `Ctrl+0-9` select slot, `Ctrl+S`/`Ctrl+L` arbitrary `.ck` file) plus persistent EEPROM and Controller Pak storage.

## Prerequisites

1. Build `../decomp/build/bfn_game.elf` first (`make -C decomp extract && make -C decomp -j3 verify`).
2. Host build packages (Debian/Ubuntu; already included in root `Dockerfile`):
   ```bash
   sudo apt-get install -y build-essential cmake ninja-build pkg-config python3 \
     libasound2-dev libdbus-1-dev libgtk-3-dev libvulkan-dev libx11-dev libxext-dev libxrandr-dev
   ```
   *(SDL3 3.2.10 is auto-fetched via CMake `FetchContent` if not installed on the system.)*
3. For RT64 builds (interactive, offline, or Windows), materialize and patch pinned upstream RT64 once:
   ```bash
   bash pc_port/tools/vendor_rt64.sh
   ```

## Build Configurations

### 1. Fast Headless Stub (No GPU)

```bash
cmake -S pc_port -B pc_port/build_stub -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DPC_PORT_MATCHED_SOURCES=ON -DPC_PORT_HLE_THREADS=ON
cmake --build pc_port/build_stub -j3 --target pc_port_boot

./pc_port/build_stub/pc_port_boot --rom="/path/to/nnae_usa.z64" --boot-seconds=30
```

*(Pass `-DPC_PORT_EMBED_ELF=OFF` to build without embedding `bfn_game.elf`, and supply `--elf=decomp/build/bfn_game.elf` at runtime.)*

### 2. RT64 Offline Headless Frame Capture

```bash
cmake -S pc_port -B pc_port/build_offline -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DPC_PORT_MATCHED_SOURCES=ON -DPC_PORT_HLE_THREADS=ON -DPC_PORT_RT64_OFFLINE=ON
cmake --build pc_port/build_offline -j3 --target pc_port_boot

mkdir -p pc_port/captures
./pc_port/build_offline/pc_port_boot \
  --rom="/path/to/nnae_usa.z64" --widescreen --physics-fps=60 \
  --boot-seconds=25 --no-audio --shot-vi=1200 --shot=pc_port/captures/f
```

### 3. Interactive Windowed RT64 + SDL3 + Audio + ImGui (Linux)

```bash
cmake -S pc_port -B pc_port/build_interactive -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DPC_PORT_MATCHED_SOURCES=ON -DPC_PORT_HLE_THREADS=ON -DPC_PORT_INTERACTIVE=ON
cmake --build pc_port/build_interactive -j3 --target pc_port_boot bfn_launcher

./pc_port/build_interactive/pc_port_boot \
  --rom="/path/to/nnae_usa.z64" \
  --interactive --widescreen --physics-fps=60 --max-fps=120
```

### 4. Windows x86_64 Cross-Build from Linux (MinGW)

Requires `sudo apt-get install -y mingw-w64`. Self-contained Win32 shims live in `pc_port/cmake/win32_shims/`, and CMake automatically fetches and static-links SDL3 3.2.10:

```bash
cmake -S pc_port -B pc_port/build_win -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/pc_port/cmake/toolchain-mingw-pcport.cmake" \
  -DPC_PORT_MATCHED_SOURCES=ON -DPC_PORT_HLE_THREADS=ON -DPC_PORT_INTERACTIVE=ON
cmake --build pc_port/build_win -j3 --target pc_port_boot bfn_launcher
# Output: pc_port/build_win/{pc_port_boot.exe, bfn_launcher.exe}
#         + pc_port/build_win/third_party/rt64/{dxcompiler.dll, dxil.dll}
```

Stage `bfn_launcher.exe`, `pc_port_boot.exe`, `dxcompiler.dll`, and `dxil.dll` alongside your retail `.z64` ROM (zero MinGW runtime DLLs required).

### Runtime CLI Options

| Flag | Description |
|---|---|
| `--rom=<path>` | Path to big-endian retail `.z64` ROM (auto-detected if placed beside the executable) |
| `--interactive` | Launch windowed RT64 + SDL3 audio + Dear ImGui front-end |
| `--widescreen` / `--aspect=<mode>` | Aspect ratio mode: `4:3`, `expand` (`--widescreen`), or `16:9` |
| `--physics-fps=<30\|60>` | Gameplay simulation tick rate (default `60`) |
| `--max-fps=<30..120>` | Maximum RT64 render/interpolation frame rate (default `120`) |
| `--ram=<4\|8>` | Guest RDRAM size in MiB (default `8` — Expansion Pak Hi-Res) |
| `--config=<path>` | Custom `bfn_pc.cfg` settings path |
| `--boot-seconds=<N>` / `--frames=<N>` | Virtual runtime cap (`0` runs indefinitely in interactive mode) |
| `--realtime` | Pace simulation to 60 Hz wall clock without interactive window |
| `--save-state-at=<VI>:<path>` / `--load-state-at=<VI>:<path>` | Deterministic save/load state at a specific VI frame |
| `--shot=<prefix>` / `--shot-vi=<list>` | Capture PNG frames (offline RT64 builds) |
| `--elf=<path>` | Override embedded `bfn_game.elf` symbol table |
| `--verbose` | Enable detailed subsystem diagnostics on `stderr` |
