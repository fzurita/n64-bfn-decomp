# Contributing to `n64-bfn-decomp`

Contributions are welcome across all areas of the repository:

1. **`decomp/` (N64 Matching Decompilation):**
   - Improving readability, comments, struct typing, or matching any remaining hand-written retail assembly islands.
   - **Hard invariants:**
     - `make -C decomp verify` **must** remain `VERIFY_ROM: GREEN` (`MD5 3cb88b934572e7520f35e5458798775b`, `0` differing bytes).
     - `make -C decomp hygiene` (`asm_hygiene_check.py --strict`) **must** pass with `FAIL=0`.
     - **Never** add raw host pointer fields to guest N64 structs (keep guest pointers as `u32` + `F5_PTR(...)` so LP64 `pc_port` stays 100% struct-layout-identical to 32-bit MIPS).
     - **Never** commit retail ROM images, extracted assets, screenshots of copyrighted assets, IPL3 binaries, RSP microcode binaries, or raw retail `.s` data dumps.

2. **`pc_port/` (Native Source-Level PC Port):**
   - Keep enhancements (60/30 FPS, widescreen, HD HUD) in `pc_port/patches/decomp/*.patch` so `decomp/src/matching/` remains 100% byte-exact with zero `#ifdef` clutter.
   - Verify `pc_port/tools/apply_decomp_patches.py --check` passes with zero fuzz after editing any patched TU in `decomp/src/matching/`.
   - Whenever you edit a matched C file that also has a minimal compatibility overlay in `pc_port/src/matched_compat/`, 3-way merge the change while preserving all `[pc_port ...]` tagged hooks.
   - Test both Linux (`build_offline` / `build_interactive`) and Windows MinGW (`build_win`) builds when changing host/runtime code.

3. **`tools/` (Toolchain & Matching Kit):**
   - Avoid hardcoding personal host paths (`/home/...`, `/Users/...`, LAN IPs); use environment variables (`BFN_TOOLCHAIN_DIR`) and repo-relative paths.
   - Run the leak & hygiene checks in `.github/workflows/ci.yml` locally before opening a PR.
