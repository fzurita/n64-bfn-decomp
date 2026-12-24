# AGENTS.md — BFN64 (NNAE, N64) Matching Decompilation

All commands below assume working directory `decomp/`.

## 1. Project Goal & Current Status

Byte-for-byte matching Pure-C decompilation of BFN64 (NNAE, USA, N64) compiled with GCC 2.95.1 (`gcc2951_w32_o2_4300_asn64`).

- **Matched C Functions**: `2,344 / 2,344` (**`100.00%`**, every compiler-generated C function in the ROM including `zlibVersion()` and the two `0x4105b06c`/`0x4105b074` stubs) — **0 HARD functions left!**
- **Strict C-only Matched Bytes**: `1,167,680 / 1,167,680 B` `.text` (`100.000%`, `0 B` / `0` words diffing; `+47,499 B` Pure-C `.rodata`; only `1,512 B` all-zero `.o` 16-byte linker pad + `16,744 B` handwritten MIPS ASM + `15,728 B` RSP ucode remain in ASM)
- **WIP-Inclusive C-only Matched Bytes**: `1,167,680 / 1,167,680 B` (**`100.000%`**, `0 B` / `0` words diffing)
- **Matched Translation Units**: `263` reconstructed original Pure-C TUs (`39` `main_pre` + `94` `main_post` libultra + `130` `ovl_text`; merged from `1,586` fragmented TUs via `tools/merge_tus.py`; `asm_hygiene_check --strict`: `FAIL=0`)
- **Target Retail ROM**: `../rom_orig.z64` (`33,554,432 B`, MD5 `3cb88b934572e7520f35e5458798775b`, `VERIFY_ROM: GREEN`, `0` differing bytes)

---

## 2. Non-Negotiable Rules

1. **Pure-C Law (`make hygiene`)**:
   - Every committed `.c` file MUST pass `python3 tools/asm_hygiene_check.py --strict` (`FAIL=0`).
   - **Forbidden**: inline assembly, `register` keyword pinning, `volatile` hacks, `__builtin_*` cheats, compiler flag overrides.
   - **Sole allowed inline-asm exception**: `#include "f5_fpu_intrinsics.h"` for `sqrtf()` / `fabsf()` (`sqrt.s` / `abs.s`, Factor 5's own header).
2. **Zero Regressions**:
   - Never commit without running the full verification pipeline (`VERIFY_ROM: GREEN`, `0 differing bytes vs ../rom_orig.z64`, `FAIL=0`).
3. **Iteration Cap & Safety**:
   - Cap every solver / subagent attempt at **15 compile iterations** per function (8–10 per function on multi-function packs). Stop immediately on `dw=0` or at the cap, and record the exact white-box diagnosis in `config/hard_functions.json`.
   - **NEVER run interactive `gdb`** (it hangs subagents).
   - Keep speculative candidate `.c`/`.o` files in a scratch directory (not `src/matching/`) until verified `dw=0`.
4. **Git Hygiene**:
   - **NEVER** `git add` or commit the untracked symlink `../tools/permuter/src`.
   - Always include updated `config/rom_extract_manifest.json`, `config/tu_map.json`, `config/hard_functions.json`, `linker/bfn_rom.ld`, `linker/symbol_addrs.ld`, and `Makefile` when committing promoted TUs.
5. **Document New Levers**:
   - Whenever you discover a genuinely new GCC 2.95.1 Pure-C matching lever, append it to `docs/MATCHING_TRICKS.md` (currently Levers 1–47).
6. **Progress Reporting**:
   - Always report **both Strict AND WIP-inclusive** C-only matched bytes (out of `1,167,680 B` / `2,344` C functions across `263` TUs), plus remaining diffing bytes/words and remaining HARD count.

---

## 3. Toolchain & Exact Verification

- **Compiler wrapper**:
  ```bash
  python3 tools/sn64_cc_wrap.py --profile=gcc2951_w32_o2_4300_asn64 -I include <cand.c> -o <cand.o>
  ```
- **Rabbitizer Python venv**: `../.venv/bin/python3` (or `python3` with `rabbitizer` installed)
- **MIPS Binutils (`objdump`, `as`, `ld`, `objcopy`)**:
  ```bash
  env LD_LIBRARY_PATH=../.toolchain/binutils/usr/lib/x86_64-linux-gnu \
    ../.toolchain/binutils/usr/bin/mips-linux-gnu-objdump \
    -D -b binary -m mips:4300 -EB --adjust-vma=0x41000000 \
    --start-address=0x410XXXXX --stop-address=0x410YYYYY build/ovl_seg.bin
  ```
- **Retail segment binaries**:
  - `.ovl.text` / `.ovl.data`: `build/ovl_seg.bin` (base VMA `0x41000000`, offset = `vma - 0x41000000`).
  - `.main.text` / `.main.data` (includes overlay `.rodata`): `build/main_seg.bin` (base VMA `0x40000400`).

### CRITICAL: Do NOT trust `compare_o.py --mask-relocs` alone!
`tools/matching_kit/compare_o.py --mask-relocs` masks **all** 16-bit immediates (including `$sp` stack spill offsets), so it can falsely report `dw=0` when GCSE spill slots are rotated.

Always verify exact `dw` using `tools/port_from_ijim.py` (`parse_elf32_obj` + `build_reloc_mask` + `solve_relocs`) or a dry-run of `tools/promote_tus.py` (without `--apply`):
```python
import sys, pathlib, struct
sys.path.insert(0, "tools")
import port_from_ijim as pfi

ovl = pathlib.Path("build/ovl_seg.bin").read_bytes()
vma, size = 0x410bad14, 876
ref_words = struct.unpack(f">{size//4}I", ovl[vma - 0x41000000 : vma - 0x41000000 + size])

shdrs, sec_by_name, syms, relocs = pfi.parse_elf32_obj("cand.o")
text = sec_by_name[".text"]["data"]
mask = pfi.build_reloc_mask(len(text), relocs.get(".text", []))
assert len(text) == size, f"size {len(text)} != {size}"
cw = struct.unpack(f">{size//4}I", text)
diffs = [(i*4, rw, w) for i, (rw, w, m) in enumerate(zip(ref_words, cw, mask)) if (rw & m) != (w & m)]
print("exact_reloc_dw =", len(diffs), [(hex(o), hex(r), hex(c)) for o, r, c in diffs[:10]])
```
Also verify `.rodata` bytes match retail (or let `promote_tus.py` confirm `+rodata 0x...`).

---

## 4. White-Box Matching Workflow (`cc1_diag` + Levers 1–47)

1. **Read `docs/MATCHING_TRICKS.md` first** — all 47 proven GCC 2.95.1 Pure-C levers are cataloged there. Key endgame levers:
   - **Lever 18**: `extern T sym[1];` (`MEM_IN_STRUCT_P` / alias-set barrier) vs **Lever 39**: true scalar `extern T *D_4006b3b4;` (`fixed_scalar_and_varying_struct_p` decouples `lw D_4006b3b4` from `MoveWordArg` union stores while keeping `tbl->field` ordered).
   - **Lever 20**: GCSE hash-table modulus `M` (`n_sets / 2`) controls spill-slot order (`0x50..0x60($sp)`).
   - **Lever 24 / 29**: Promoting a pseudo to `REG_BLOCK_GLOBAL` (`greg`) or extending `cse2` `REGNO_LAST_UID` via flow-DCE'd reads.
   - **Lever 30**: Zero-byte post-`greg` conflict / `reload` / `expand_preferences` injection (`u32 p0 = (u32)live ^ 3U; if ((p0 << 1) & 1U) { ... }` — **always read `p0` inside the dead body** so `refs(p0) >= 2` and it never spills `+8 B`; keep it storeless if preserving `gcse` alias-set-0 hoists, per Lever 38).
   - **Lever 31 / 36 / 37**: 2-stage `cse2` BB-splitter, exact-`luid` `loop.c` hoist via `((u32)t | (((u32)t << 1) & 1U))`, and split `addu` operand order via `((u8 *)base + off_const) + idx * stride`.
   - **Lever 33 / 35 / 38**: `reorg.c` delay-slot / `BARRIER` / `find_cross_jump` control.
   - **Lever 40**: Empty stack-frame stubs.
2. **Diagnose before editing** with `cc1_diag_correlate.py` on the baseline WIP:
   ```bash
   python3 tools/cc1_diag_correlate.py \
     --profile=gcc2951_w32_o2_4300_asn64 \
     --out-dir <scratch>/diag \
     --vma 0x410XXXXX --size <BYTES> --sec .ovl.text \
     <baseline_wip.c>
   ```
   Inspect `<scratch>/diag/cc1_diag.log` (`ALIAS`, `LOOP_INV`, `LREG_TIE`, `LREG_ALLOC`, `GREG_ALLOC`, `SCHED2_TIE`, `SCHED2_DEP`) and RTL dumps (`.lreg`, `.greg`, `.sched2`, `.dbr`) to target the exact pass instead of guessing.
3. **Fast helper tools (`tools/matching_kit/`)** — these found the last two matches in minutes:
   - `python3 tools/matching_kit/exact_dw.py 0x410XXXXX <size> <abs/path/cand.c> [--dis] [--aligned] [--profile=P] [--rodata-vma=0x...] [--strict]` — fast in-process compile + exact reloc-masked `dw`, opcode-only `op_dw`, LCS `aligned_dw`, `.rodata` check, strict hygiene check, and side-by-side disasm (`--dis`).
   - `python3 tools/matching_kit/stmt_hill_climb.py <cand.c> 0x410XXXXX <size> "<first body line substr>" "<last body line substr>" <iters> <seed> [extras.txt] [--all-levers] [--do-while] [--l30] [--l30-mode all|gpr|fp|storeless_fp] [--l30-after "<substr>"] [--temps] [--decls] [--toggle-extern SYM] [--score exact|hybrid|op] [--beam K] [--rodata-vma 0x...] [--rodata-size N]` — in-process parallel (~200 compiles/s) lever-aware beam hill climber supporting statement reordering, `do {} while (0)` wrappers (Lever 13/27), Lever 30/38 GPR & storeless FP dead-block synthesis/placement, temp split/share + Lever 36 masks, declaration-order shuffling, extern scalar/`[1]` toggling (Lever 18/39), and automatic strict hygiene verification on `dw=0`. Counts as an automated permuter run (does not count against the 15-iteration manual cap).
   - `tools/matching_kit/sched1_trace.sh <cand.c>` — prints the `sched1` (`-dS`) backward ready-list trace and the post-`sched1` insn order that `local-alloc` sees. Use it with `cc1_diag_correlate.py`'s `LREG_ALLOC` lines to explain register choices (see Levers 41–43).
   - `tools/matching_kit/dbr_trace.sh <cand.c> [tail_lines]` — prints `flow2 -> jump2 -> sched2 -> dbr` RTL dumps plus final `out.s` for diagnosing `reorg.c` delay-slot fills, `BARRIER`s, and return labels (Levers 33, 35, 38).
4. **Check sibling matched functions** in `src/matching/overlay/` (e.g., `ovl_game_410b_410b51ac.c` and `ovl_game_410b_410bda94.c` for the `0x410bad14` / `0x410bcf48` family).

---

## 5. Promotion, Build, Verify & Commit Pipeline

1. Copy verified `dw=0` `.c` file to its matching subdirectory in `src/matching/overlay/<subsys>/` (e.g., `mid/`, `game/`, `ui/`, `fx/`, `rs3d/`, `sector/`).
2. Hygiene check:
   ```bash
   python3 tools/asm_hygiene_check.py --strict src/matching/overlay/<subsys>/<tu>.c
   ```
3. Promote (`tu_id` is relative to `src/matching/` without `.c`; `--apply` writes `config/tu_map.json` + `linker/symbol_addrs.ld`):
   ```bash
   python3 tools/promote_tus.py --apply --profile=gcc2951_w32_o2_4300_asn64 --section=.ovl.text \
     overlay/<subsys>/<tu>
   ```
   *(If merging multiple functions into one TU, remove absorbed TU entries from `config/tu_map.json` and delete their old `.c` files before running `promote_tus.py --apply`.)*
4. Update `config/hard_functions.json` (remove matched VMAs, update `count`, and update `best_dw`/`wip`/`note` for any improved WIPs).
5. Full build, ROM verify, and strict hygiene:
   ```bash
   python3 tools/gen_build.py && make extract-code && make -j4 verify && make hygiene
   ```
   Confirm `VERIFY_ROM: GREEN` (`0 differing bytes vs ../rom_orig.z64`) and `asm_hygiene_check: ... FAIL=0`.
6. Commit cleanly (never stage `../tools/permuter/src`):
   ```bash
   git add Makefile config/hard_functions.json config/rom_extract_manifest.json \
     config/tu_map.json docs/MATCHING_TRICKS.md linker/bfn_rom.ld linker/symbol_addrs.ld \
     src/matching/overlay/...
   git commit -m "..."
   ```

---

## 6. Completion Status (`0` HARD Functions Remaining — 100.00% Complete & Original TU Layout Restored!)

All `2,344 / 2,344` C functions (`1,167,680 / 1,167,680 B` `.text`, `100.000%`, plus `47,499 B` `.rodata`) are matched in Pure C and reconstructed into their exact **`263`** original translation units (`39` `main_pre` + `94` `main_post` libultra + `130` `ovl_text`; `asm_hygiene_check --strict`: `FAIL=0`, `VERIFY_ROM: GREEN` with `0` differing bytes vs `../rom_orig.z64`):

- **`main_pre` (`39` TUs)**: `1` `gcc2951_w32_o2_4300_asn64` (`engine_boot_early.c`) + `38` `gcc2951_w32_o2_r4k_asn64` (Factor 5 engine + MusyX runtime).
- **`main_post` (`94` TUs)**: Nintendo `libultra` compiled with IDO 5.3 (`81` `-O1`, `1` `-O1 -mips3`, `10` `-O2`, `2` `-O3`).
- **`ovl_text` (`130` TUs)**: `121` `gcc2951_w32_o2_4300_asn64` (Factor 5 game overlay) + `8` `kmc_o3_asn64` (`zlib`, including `zlibVersion()` in `zlib/zutil.c`) + `1` `gcc281_o2_asn64` (`overlay/audio/gsm_audio_decode.c`).

---

## 7. Naming Campaign Conventions & Resume Workflow

All symbols, enums, structs, fields, functions, and anonymous TU filenames across the 263 Pure-C TUs are being named while maintaining **`VERIFY_ROM: GREEN` (`0` differing bytes)** and **`asm_hygiene_check --strict` (`FAIL=0`)**.

- **Naming Style (matches `main_pre`)**:
  - Functions: `snake_case` (e.g., `actor_spawn`, `craft_apply_thrust`, `ui_credits_draw`; preserve SDK styles `os*`/`gu*` for libultra, `snd*`/`sal*` for MusyX, `zlib*`/`inflate*` for zlib).
  - Globals: `g_<snake_case>` for mutable data/BSS, `k_<snake_case>` (or `g_<snake_case>`) for `.rodata` tables/strings.
  - Structs / Unions / Typedefs: `PascalCase` (e.g., `ActorInstance`, `CraftState`, `HudElement`), fields in `snake_case`.
  - Enums / Constants: `UPPER_SNAKE_CASE` in shared headers (`include/ovl_enums.h`, subsystem headers). Keep underlying struct/variable storage types (`u8`, `u16`, `s32`, etc.) exact when replacing magic numbers with enum constants so GCC 2.95.1 codegen never shifts.
  - Files: rename remaining `ovl_*_410xxxxx.c` files to semantic names under `src/matching/overlay/<subsys>/` via `tools/rename_symbols.py --rename-tu`.
- **Tools & Resuming**:
  - Check live status & next pending subsystem: `python3 tools/naming_status.py --write [--subsys overlay/sys]` (persisted in `config/naming_progress.json`).
  - Atomic C-lexer-aware cross-repo rename:
    ```bash
    python3 tools/rename_symbols.py --map <renames.json> [--allow-alias] [--skip-member-dot] [--dry-run]
    ```
  - Always run `python3 tools/gen_build.py` (when TUs are renamed), `make -j4 verify && make hygiene`, and `python3 tools/naming_status.py --write` before committing each atomic batch. Use `python3 tools/check_all_dw.py` to pinpoint exact diffing TUs/functions if an MD5 mismatch occurs (note: GCC 2.95.1 GCSE hashes `SYMBOL_REF` strings, so renaming a hoisted global can occasionally swap two registers — picking a clean synonym verified via `sn64_cc_wrap.py` immediately restores `dw=0`).
  - **Batch Order** (bottom-up for maximum clarity): Batch 0 (main/ASM alias collapse + verified IJIM matches + `.rodata` strings) -> Batch 1 (`include/ovl_enums.h`, core types, top globals) -> Batch 2 (`sys/`, `math/`, `rs3d/`, `audio/`) -> Batch 3 (`sector/`, `terrain/`, `world/`) -> Batch 4 (`actors/`) -> Batch 5 (`fx/`, `game/`) -> Batch 6 (`ui/`, `hud/`) -> Batch 7 (final struct/field/ASM audit).
