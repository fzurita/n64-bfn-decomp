# GCC 2.95.1 / SN64 Matching & Permutation Tricks (IJIM + BFN Playbook)

Every matching subagent (Tier-1 capped sweeps and Tier-2 `pro` solvers) should follow this reference. All output MUST pass `tools/asm_hygiene_check.py --strict` (`FAIL=0` — Pure-C Law: no inline asm instructions/fences, no `register` pinning, no fake `volatile`).

---

## 1. Automated Tools (Always Use on Near-Misses!)

Always export `BFN_TOOLCHAIN_DIR="$PWD/../.toolchain"` and run with your Python venv containing `rabbitizer`.

### A. `micro_permuter.py` (34 IJIM C Mutation Families + Beam-Search Hill-Climber)
```bash
env BFN_TOOLCHAIN_DIR="$PWD/../.toolchain" \
  python3 ../tools/matching_kit/micro_permuter.py \
  --cand /tmp/work/cand.c --rom ../rom_orig.z64 --offset <ROM_OFF> --size <SIZE> \
  --profile gcc2951_w32_o2_4300_asn64 --section .ovl.text -I include -I . \
  --hillclimb 3 --beam 2 --objective exact_pareto --mask-relocs
```
- **Scoped blocks**: Wrap the exact mismatching lines in `/* PERM_START */ ... /* PERM_END */` to focus all 34 mutation families (decl-order swaps, temp split/inline, ternary/branch inversion, `while`/`for`/`do-while`/`goto` loop rewrites, FP reassociation & commutation, SSA copy collapse, int-to-float splits, extern return-type flips, 8-byte frame nudges, and diff-hotspot targeting) right on the diff!

### B. `setup_permuter.py` + `decomp-permuter` (AST Randomizer for Stubborn Puzzles)
`decomp-permuter` is installed at `../tools/permuter/src/permuter.py` (via `bash ../tools/permuter/setup_permuter.sh`). Run it with a Python venv that has `toml` + `pycparser` + `rabbitizer` and binutils on `PATH`:
```bash
env BFN_TOOLCHAIN_DIR="$PWD/../.toolchain" \
  PATH="$PWD/../.toolchain/binutils/usr/bin:$PATH" \
  LD_LIBRARY_PATH="$PWD/../.toolchain/binutils/usr/lib/x86_64-linux-gnu" \
  python3 ../tools/matching_kit/setup_permuter.py \
  --cand /tmp/work/cand.c --rom ../rom_orig.z64 --offset <ROM_OFF> --size <SIZE> \
  --func func_<VMA> --profile gcc2951_w32_o2_4300_asn64 --section .ovl.text \
  -I include -I . --work-dir /tmp/work/perm_<VMA> --run --timeout 30 -j 3 --out /tmp/work/matched.c
```

### C. `regalloc_explain.py` (GCC 2.95 `local-alloc` / `global` Priority Solver)
GCC 2.95 allocates registers in descending order of:
`pri = floor_log2(refs) * refs * 10000 // live_len` (ties broken by pseudo-reg creation / declaration order).
```bash
~/opt/rabbitizer-venv/bin/python3 ../tools/matching_kit/regalloc_explain.py \
  --calc --refs 4 --len 18 --target-pri 6250
```

---

## 2. High-Leverage Manual GCC 2.95.1 Steering Levers

1. **Local variable declaration order**: Reordering declarations at block top breaks `local-alloc` / `global` tie-breaks when two pseudos have identical priority.
2. **Temp lifetimes (`refs` vs `live_len`)**: Splitting a subexpression into a local temp (or inlining a single-use temp) shifts `refs` and `live_len`, flipping register assignments (`$v0/$v1`, `$a0/$a2`, `$f20/$f22/$f24`) and instruction scheduling.
3. **Extern prototypes & return types**: Wrong `extern` return type (`void` vs `s32` vs `f32` vs pointer) alters register allocation and delay slots around `jal`.
4. **Signedness & integer width**: Check `u8`/`s8`, `u16`/`s16`, `u32`/`s32` on struct fields, locals, and loop indices.
5. **Array indexing vs pointer walking**: `arr[i]` vs `p++` / `p += 1`, and hoisting `&arr[0]` inside vs outside a loop changes induction variable selection and `addu` operand order.
6. **Branch / loop / return shapes**:
   - `if (!cond)` vs `if (cond)`, `if/else` vs ternary `?:`, `while` vs `for` vs `if (cond) do { ... } while`.
   - Early `return x;` vs assigning `ret = x;` and returning at the end (controls `jr $ra; addu $v0` vs `addu $v0; jr $ra; nop` and branch-likely `beql`/`bc1tl`).
7. **GCC 2.95 `-fstrict-aliasing` TBAA barriers**:
   - When retail emits `sw $zero` instead of `swc1` for `0.0f` or reloads a struct field across an unrelated store without `volatile`, matching the original alias class (e.g., `*(u32 *)&x = 0`, `s32 *` vs struct pointer, or union punning) reproduces the exact reload/scheduling under `-fstrict-aliasing`.
8. **8-byte stack frame nudges**: Local struct/array/double variables or dummy stack-homed struct copies shift frame size by 8 B (`-0x98` vs `-0xA0`).
9. **Factor 5 intrinsics & `static inline` idioms**:
   - `#include "f5_fpu_intrinsics.h"` for bare `sqrt.s` (`sqrtf`) and `abs.s` (`fabsf`).
   - `static inline` helpers preserve original address/test structure that GCC otherwise folds:
     - `static inline CamSlot *get_prev_base(CamPair *cams) { return &cams->prev; }` (splits `addiu +0x188` from `%lo(sym)`).
     - `static inline s32 has_flag(Obj *p, u32 mask) { return (p->flags & mask) == mask; }` (emits `beq $v0, $v1` instead of `bnez`).
     - `static inline` wrappers or helper predicates can prevent GCC from folding `x == 11 || x == 12` into `(u32)(x - 11) < 2U` or prevent unwanted if-conversion.
10. **Float operand order & `.rodata` pool layout**:
    - Commuting `a * b` vs `b * a` or `a + b` vs `b + a` changes both `$f` register allocation and VR4300 FP pipeline scheduling.
    - Appearance order of float/double literals determines `.rodata` pool order.
11. **Multi-function TUs & duplicate ROM hits**:
    - `tools/promote_tus.py` automatically disambiguates duplicate ROM hits using the `_<hexvma>` filename suffix (or `--vma=0x...`).
    - When a function's `.rodata` jump table or `f64` needs 4-mod-8 alignment (or shares `.rodata` with an adjacent function), group the adjacent unmatched function(s) into the same `.c` TU.
12. **Compiler profile fallback**:
    - `.ovl.text` is predominantly `gcc2951_w32_o2_4300_asn64`; always verify `gcc2951_w32_o2_r4k_asn64` as a fallback when FP/mul pipeline scheduling is the sole diff.
13. **`do { ... } while (0)` loop-note lever (IJIM `cmatch` endgame)**:
    - Wrapping a single assignment in `do { x = ...; } while (0)` injects `NOTE_INSN_LOOP_BEG`/`END`, boosting `refs` in `global.c` (`greg`) and pinning `sched1` / `andi` ordering across the boundary. Conversely, *removing* a `do { ... } while (0)` clears `sched.c` false output-dependencies.
14. **`t`-reuse & in-place op copy-preference binding (IJIM `cmatch` endgame)**:
    - Reusing a single temp variable across two sequential computations (e.g. `u32 t = a->f8 & mask; if (t) { t = b & mask; ... }`) or using in-place shifts (`off <<= 3`) makes the source pseudo die at the copy so `local-alloc` structurally pre-binds the destination to `$v0` and lets other values take `$a1`/`$v1`.
15. **Live-range lengthening to halve `pri` (exact `regalloc_explain.py` math)**:
    - Moving an independent load/expr 1–2 statements *earlier* increases its `live_len` (e.g. `2 -> 4` halves `pri` from `60000 -> 30000`, or `14 -> 18` drops `5000 -> 3333`), letting a competing pseudo win `$v0`/`$s0` cleanly without changing any instructions.
16. **DCE duplicate / dead-branch register nudging (IJIM `cmatch` endgame)**:
    - A dead-code duplicate assignment in an `else` branch or redundant pre-check eliminated by DCE still changes RTL pseudo birth order / copy preferences cleanly while emitting zero extra instructions.
17. **Strip accumulated permuter residue back to clean `static __inline__` + typed `for`-loops**:
    - When a WIP is stuck at `dw=2..12` with manual pointer-stride arithmetic or leftover `new_var`s, replacing the hacks with clean typed structs, canonical `for`-loops, and sibling `static __inline__` helpers often dissolves `sched1` hoists and `$f0` qty locks immediately.
18. **`MEM_IN_STRUCT_P` TBAA scheduling barrier (`fixed_scalar_and_varying_struct_p`)**:
    - GCC 2.95 lets `sched1`/`sched2` reorder a scalar global load/store past a struct store. Declaring the global as a 1-element array (`extern f32 D_4004c5f0[1];` accessed as `D_4004c5f0[0]`) or struct field marks it `MEM_IN_STRUCT_P`, blocking the reorder cleanly (e.g. restoring `mul.s; nop; mul.s`).
19. **Orphaned dead `c.lt.s` / `c.le.s` with no `bc1t`/`bc1f` in Pure C**:
    - When retail has a stray FP compare (`c.lt.s $f0, $f10`) whose branch was optimized away, a nested contradictory `if` (e.g. `if (f < g) { if (f >= g) dead_flag = 1; }`) reproduces the exact orphaned `c.lt.s` with zero branch in 100% pure C (proven on `0x41084084`, `0x41072750`, and `0x410694bc`).
20. **GCSE expression hash-table bucket nudge (`expr_hash_table_size` / spill-slot rotation)**:
    - When a function has 100% matching opcodes/regalloc except for a cyclic rotation of GCSE spill-slot offsets (`0x69C/0x6A0/0x6A4/0x6A8` etc.), `gcse.c` allocates reaching expressions in hash-table bucket order where `M = expr_hash_table_size = max(31, (2 * n_gcse_exprs + 1) | 1)`.
    - Exact GCC 2.95.1 hash formulas (inspectable via `-dG -dg -G 0`): `H(plus, R, C) = (13258 + R + C) % M`, `H(ashift, R, C) = (13270 + R + C) % M`.
    - Reorder local decls to align `R` order, and add/remove `K` non-constant expressions on live inputs (e.g. `dead_t = arg->x + arg->y;` or `idx + k`) that **survive into `gcse`** and get **DCE'd by `flow` *after* `gcse`** to shift `M` analytically with zero emitted code (4/4 sweep in Wave 27: `0x41028150` `8,204 B`, `0x4102b4c4` `2,412 B`, `0x4105de98` `1,336 B`, `0x41036350` `960 B`, plus `0x410bc108`, `0x4105919c`, and `0x4100a290`).
21. **`CODE_LABEL` `cse1` basic-block splitter via dead-folded `if (const_arg)` in a `static inline` helper**:
    - When `cse1` over-CSEs a float/constant across two nearby calls (e.g. merging `5.0f` between `func_410bf7e4(..., 5.0f)` and `func_410bf9c0(..., 5.0f)` into `$f22`), wrapping the sequence in a `static inline` helper taking a compile-time constant `s32 flag = 0` with `if (flag) { ... }` between the calls leaves a `CODE_LABEL` past `jump` that splits `cse1`'s basic block (blocking the unwanted CSE) while folding the branch away with 0 extra bytes (proven on `0x410d4350` + `0x41041920`, unlocking `+4,188 B`).
22. **2-node flow-DCE'd dead cycle to bump `.loop` pass-2 `insn_count` threshold**:
    - When GCC's `loop.c` pass 2 hoists an unwanted constant (e.g. `const_int 2`) because the loop body's `insn_count` dropped just below `threshold`, a small 2-node dead cycle (`da ^= db; db ^= da;`) survives `cse`/`gcse`/`loop` (bumping `insn_count` above threshold) and is 100% eliminated by `flow` DCE afterwards with 0 emitted bytes (proven on `0x4105ef40`, snapping 28 words to `590/600` exact).
23. **White-box `cc1_diag` compiler logging (`tools/cc1_diag_correlate.py`)**:
    - ALWAYS run white-box `cc1_diag` on stuck regalloc / scheduling / aliasing / loop-hoist diffs BEFORE guessing:
      ```bash
      ~/opt/rabbitizer-venv/bin/python3 tools/cc1_diag_correlate.py <cand.c> \
        --profile gcc2951_w32_o2_4300_asn64 --out-dir /tmp/diag_<vma> \
        --vma 0x<vma> --size <bytes> --sec .ovl.text
      ```
    - Emits structured `ALIAS` (TBAA alias-set / `MEM_IN_STRUCT_P` blockers), `LOOP` (`INV-REJ` + `UNMOVED` exact `life`/`sav`/`thresh`/`need`), `LREG_ALLOC`/`LREG_TIE` (exact `pri` ties), `GREG_ALLOC` (`refs`/`len`/`why`), `SCHED2_TIE`/`SCHED2_DEP`/`SCHED2_BLOCK`, and PC→C-line correlation, AND reports `byte_exact=True/False` against stock `gcc2951_w32`. Pair with `../tools/matching_kit/regalloc_explain.py --diag-log /tmp/diag_<vma>/cc1_diag.log`.
    - **High-ROI `cc1_diag` patterns**:
      - Check `.greg` `preferences:` (`why=pref`): an unexpected arg-reg preference (e.g. `$5`/`$a1`) often means `m2c` hallucinated an extra argument on a callee — disassemble the callee to verify true arity (1-line `dw=0` solve on `0x41004270`, `3,100 B`).
      - Check `in.i.lreg` `min_sched` after calls: prototyping a callee as `extern void` instead of `extern s32`/`extern f32` drops the `$v0`/`$f0` clobber on the `call_insn`, causing `local-alloc` `min_sched` to pick `$v0`/`$f0` instead of `$v1`/`$f2` (8-word `dw=0` kill on `0x4109e620`, `1,792 B`, and `$f0→$f2` fix on `0x410aabd8`, `5,448 B`).
      - Check `GREG_ALLOC` `pri`/`refs`/`len`: when 3 globals allocate in the wrong order, use Lever 13 `do { ... } while (0)` nesting depth (`+1` to `REG_N_REFS` per level) to compute the exact depth needed to reorder `pri` analytically (1-shot `dw=0` solve on `0x41035998`, `2,488 B`).
24. **Force `REG_BLOCK_GLOBAL` to bypass `local-alloc`'s `QTY_PHYS_HAS_COPY_SUGG` trump**:
    - In GCC 2.95's `local-alloc.c` (`qty_compare_1`), a quantity with `QTY_PHYS_HAS_COPY_SUGG == 1` (e.g. a float copied to an arg/GPR via `mfc1 $a3, $f20`) **unconditionally beats** any non-copy-sugg quantity regardless of `pri` — even a 10× `do{}while(0)` boost cannot overcome it.
    - **Fix**: reuse the *same* local variable across a second basic block (an earlier/unrelated branch) so `REG_BASIC_BLOCK(r)` becomes `REG_BLOCK_GLOBAL`. `local-alloc` then skips that pseudo completely, lets the rival quantity claim the first register (`$f20`), and `global-alloc` assigns the escaped variable the next register (`$f22`) (proven on `0x4103aa08`, flipping all 10 `$f20/$f22` words to 100% bit-exact).
25. **Chained assignment `dst = val = expr;` to preserve a `mov.s` copy past `gcse` `cprop`**:
    - When retail emits an explicit `mov.s $f2, $f20` before a branch/check (which also pulls `mul.s` / `lwc1` earlier in backwards `sched2`) while GCC 2.95 either copy-propagates away a separate temp or re-emits `mul.s` (`gcse` rejects `mult:SF` due to `may_trap_p`), writing `dst = val = expr;` where `dst` is later reassigned (`dst = 19.0f`) prevents `gcse` `cprop` from merging `dst` and `val` and emits exact `mov.s` cleanly (proven on `0x4103edb0`, `2,116 B` `dw=0`, and `0x410b7908`, `1,960 B` `dw=0`).
26. **C89 function-scope reuse (`REG_N_SETS > 1`) to drop `sched1`'s `0x7f000001` single-def priority**:
    - In GCC 2.95's `haifa-sched.c` (`sched1`, inspectable via `-dS`), any live-out pseudo with `REG_N_SETS == 1` gets boosted to `priority = 0x7f000001`, causing `sched1` to schedule it ahead of multi-def instructions (which can trigger `mult -> mflo` hazard `nop`s or invert `luid` tie-breaks in `sched2`).
    - **Fix**: hoist block-local variables to C89 function scope and reuse them across multiple loops/blocks (or fix a callee's prototype so `$a0` has `REG_N_SETS > 1`). Dropping `REG_N_SETS` from `1` to `>=2` cleanly lowers `sched1` priority from `0x7f000001` to its normal depth cost with zero hacks (3/3 sweep in Wave 38: `0x410519c4` `4,200 B`, `0x410c902c` `840 B`, `0x410c8d44` `744 B`; inverse split `rem = cnt` solved `0x410347cc` in Wave 40).
27. **Selective `cse2` equivalence invalidation via `NOTE_INSN_LOOP_END` (`do { ... } while (0);` + dead assign)**:
    - When `gcse` `cprop` propagates `r_orig` into both arms of an `if/else`, and `cse2` (`make_regs_eqv`) puts the copy `r_copy` back into *both* arms because `cse_end_of_basic_block` follows the jump (`status = TAKEN`) past a `BARRIER` into the `else` block, wrapping the `if`-arm in `do { if (!cond) goto alt; ...; r_copy = 0.0f; goto done; } while (0); alt: ...; done:` places `NOTE_INSN_LOOP_END` between `BARRIER` and `alt:`'s `CODE_LABEL`.
    - That routes `cse_end_of_basic_block` from `TAKEN` to `AROUND` (`invalidate_skipped_block`), which sees the dead `r_copy = 0.0f;` in the skipped arm and invalidates `r_copy` ONLY on the `alt:` arm (leaving `r_orig` there while keeping `r_copy` in the `if`-arm); `flow` then DCEs the dead store completely with 0 emitted instructions (proven on `0x4101ea2c` `636 B` and `0x4103bd70` `4,012 B`).
28. **Neutralizing GCC 2.95's `lcm.c` `pre_lcm` BIV-killer (post-loop anticipatable `row + 1`)**:
    - Under GCC 2.95.1's `lcm.c` (`compute_latein`), an outer-loop `row++` sitting after an inner loop has `latein[latch]=0` and `isoin[exit]=0`, causing `gcse` (`redundant[latch]=1`) to hoist `row + 1` into the preheader and destroy `loop.c` BIV detection (`check_dbra_loop` countdown reversal + GIV strength reduction).
    - **Fix**: make `row + 1` anticipatable in the post-loop exit block via a flow-DCE'd pure-C expression (e.g. `da = row + 1; db = da ^ y0; da ^= db;`). That sets `isoin[exit]=1 -> isoout[latch]=1 -> redundant[latch]=0` so `gcse` leaves `row++` inside the latch, unlocking full BIV/GIV optimization while `flow` deletes the dead expression with 0 emitted bytes (proven on `0x4104e374` `1,368 B`, `dw 82 -> 0`).
29. **Extending `cse2` `make_regs_eqv` `qty_first_reg` span via post-loop flow-DCE'd read**:
    - In GCC 2.95.1 `cse.c` (`make_regs_eqv`), `qty_first_reg` chooses the pseudo with the larger `uid_cuid[REGNO_LAST_UID] - uid_cuid[REGNO_FIRST_UID]` span; when a loop-local copy `off = giv` has a shorter span than `giv`, `cse2` kills `off = giv` and keeps `giv` everywhere.
    - **Fix**: declare `off` at function scope and place a post-loop flow-DCE'd **read** of `off` (`s32 da = off ^ arg3; s32 db = da ^ arg4; da ^= db;`). During `cse2`, `REGNO_LAST_UID(off)` extends past the loop so `off` wins `qty_first_reg` (preserving `off = giv` and rewriting `giv = off + step` via `-fcse-skip-blocks`), and `flow` then deletes the read with 0 emitted bytes while keeping `REG_N_SETS(off) == 1` (`sched1` `0x7f000001`, Lever 26) (proven on `0x41053158` `752 B` and `0x41058a40` `936 B` on iteration 1).
30. **Zero-byte post-`greg` hard-register / `reload` / preference injection (`combine -> greg -> jump2 -> flow2`)**:
    - When retail skips an apparently unused caller-saved register (e.g. `$v1`/`$a1`), puts an extra FP reg (e.g. `$f10`) into `reload1.c`'s `used_spill_regs`, or propagates a hard-reg preference via `expand_preferences` with **0 emitted bytes**, compute `u32 p0 = (u32)live_v0 ^ 3U;` and consume `p0` inside `if ((p0 << 1) & 1U) { ... }` (using an already-live callee-saved pointer and **always reading `p0` inside the dead body** so `refs(p0) >= 2` and `p0` never spills and bumps the stack frame by +8 B).
    - `cse`/`gcse`/`loop`/`cse2`/`flow` keep `p0` and the branch alive; `combine` folds `(p0 << 1) & 1U -> 0` and deletes the jump without deleting the unreachable block; `greg`/`reload` allocate the dead block's pseudos; then `jump2` deletes the unreachable block and `flow2` DCEs `p0` completely with **0 emitted bytes**:
      - **GPR conflict injection**: `0x41050388` (`2,436 B`) & `0x410ae06c` (`1,320 B`).
      - **`reload1.c` `used_spill_regs` FP injection**: 4 live floats + sum across a spilled float inside a dead epilogue block forces `$f10` into `used_spill_regs` (`0x4107ba80` `2,460 B`, `dw 5 -> 0` in 4 iters).
      - **`expand_preferences` transitive preference injection**: reading a loop var into 4 `lreg` temps (`$2..$5`) inside a post-loop dead block propagates `{$4, $5}` preferences back into the loop (`0x41055b44` `1,148 B`).
      - **Load-temp globalization**: route a plain load through a named temp (`h48 = arg2->unk48; s0->unk8E = h48;`) and reassign that temp inside the dead block. The temp becomes `REG_BLOCK_GLOBAL`, so `local-alloc` gives the contested low register (`$v1`) to the remaining local (`p9c`), and `greg` later gives the temp the next free one (`$a2`). This was found with a statement-order hill climb (16 statements, 8 at a time, about 1,200 compiles in 15 s) and then one sweep over the dead-block contents (`0x410bad14` `876 B`, `dw 15 -> 4 -> 0`).
31. **2-stage `cse2` BB-splitter + post-`cse2` `combine` fold (`&arr[4] - off`)**:
    - When `cse1`/`cse2` fold a stack-pointer address (`p2 = corners`) into an earlier copy (`$s0`) and eliminate a retail `addiu $s0, $sp, 0x98`, compute `p2 = (T *)((u8 *)&corners[4] - split_off(48, live))` using a 2-stage `static __inline__` helper with two `LABEL_NUSES == 2` branches (`&& live != 0`): `cse1` folds stage 1, `cse2` folds stage 2 and wipes its hash table at the merge label, post-`cse2` `jump_optimize` deletes the helper (0 bytes), and `combine` folds `(&corners[4]) - 48` back into `addiu $s0, $sp, 0x98` (`0x410232a8` `1,852 B`).
32. **Splitting `high(sym)` / `lo_sum(sym)` across `gcse` + `reload` (`lui $v0; addiu $a0/$v1, $v0`)**:
    - When `reload` rematerializes a spilled global address as single-reg `lui $v0; addiu $v0` instead of retail's split `lui $v0; addiu $a0/$v1, $v0`, adding a post-loop flow-DCE'd 2-node XOR cycle referencing `(s32)sym` before `return` makes `gcse` hoist/spill ONLY `high(sym)` while leaving `lo_sum` local (`local-alloc` assigns `$a0`/`$v1`, `reload` loads `high` into `$v0`) with 0 emitted bytes (`0x41087d98` `3,028 B` & `0x41088fb0` `1,052 B` on iter 1).
33. **`QImode` direct boolean store (`*cell = (cond)`) & `reorg.c` `bgezl` (`steal_delay_list_from_target`)**:
    - Storing a boolean expression directly into a `u8 *` (`*cell = (a && b && c);`) creates a `QImode` temp that bypasses MIPS `PROMOTE_MODE` so `combine` cannot fold `(subreg:QI (lt:SI ...))`, preserving retail's explicit `slt $v0; move $t2, $v0; sb $t2` and advancing `reload1.c`'s `last_spill_reg` (`0x41055fc0` `3,056 B`).
    - In GCC 2.95.1 `reorg.c`, `fill_slots_from_thread` does **not** annul when the stolen reg is dead on fall-through (`bgez`), whereas `steal_delay_list_from_target` (from a forward `SEQUENCE [j, li $v0, 1]`) **does** set `INSN_ANNULLED_BRANCH_P` (`bgezl`) when the stolen insn sets a reg read by the branch — placing a single `return 1;` right before `return 0;` triggers `bgezl` cleanly (`0x4105e6b8` `392 B`).
34. **Phase-matched 3-cycle VR4300 FP-adder `sched1` Lever 30 period**:
    - In FP-heavy blocks (`add.s`/`sub.s`), classic backwards `sched.c` packs 1 FP add/sub + 2 INT insns per 3-cycle period; adding a single dead INT temp breaks a local `LREG_TIE` at the cost of shifting the entire upstream 3-cycle phase.
    - **Fix**: insert one complete 3-cycle phase-matched Lever 30 period (`1 FP add + 2 INT insns`, consumed inside a dead `if ((... << 1) & 1U)` block before any calls so none spill). It stretches the target pseudo's live range (`len 6 -> 12`, breaking the tie) while keeping the entire upstream schedule 100% phase-locked and emitting **0 bytes** (`0x41087d98` `3,028 B`, iter 2).
35. **`resource.c:find_basic_block()` `BARRIER` isolation for `reorg.c` delay-slot liveness**:
    - GCC 2.95.1's `resource.c:find_basic_block()` walks backwards only to a `BARRIER` (not a `CODE_LABEL`); if a loop-exit block directly follows a back-edge branch with no `BARRIER`, `mark_target_live_regs()` spuriously carries the loop-edge reg as live into the exit, causing `reorg.c` to reject delay-slot fills (`+4 B`) and emit `bnel` instead of `bne`.
    - **Fix**: place the alternate exit (`exit_a: res = 0; goto done;`) right between the loop back-edge (`do { ... if (ok) goto exit_b; } while (1);`) and `exit_b: res = 1; done:;` so `exit_a`'s `j done; BARRIER` isolates `exit_b` for `find_basic_block()` before `reorg.c` redirects and eliminates `exit_a` (`0x4105ef40` `2,416 B`, iter 5).
36. **Exact-`luid` loop-invariant hoist via `((u32)t | (((u32)t << 1) & 1U))` (`loop.c -> combine`)**:
    - When retail has a hoisted `move $t0, $a1` (`addu $t0, $a1, $zero`) in a loop preheader at a specific `luid` between two other hoisted invariants (e.g. `lui $t2` and `li.s $f6`), a plain `p = t;` copy is copy-propagated away before `loop.c`, whereas wrapping `p = (T *)((u32)t | (((u32)t << 1) & 1U))` inside the loop keeps the expression opaque through `cse1`/`gcse`, lets `loop.c` hoist it at the exact source `luid` inside the preheader, and then `combine` folds `(x | ((x << 1) & 1))` directly into a bare `move $t0, $a1` with 0 extra instructions (`0x410cab98` `960 B`, iter 6).
37. **Split `addu` operand-order CSE barrier (`((u8 *)base + const) + idx * stride`)**:
    - `&arr[idx]` emits `(plus off base)` (`addu $a3, $v0, $v1`), whereas accessing a field via `*(T *)(((u8 *)arr + off_const) + idx * stride)` keeps `(plus off (plus base off_const))` distinct from `(plus off base)` through `cse1`/`gcse`/`cse2`; `combine` then folds it into `(plus base off)` (`addu $a0, $v1, $v0`) + `off_const($reg)`. Because `reload_cse_regs` checks `rtx_equal_p` without commuting operands, both `addu`s survive cleanly (`0x4102e2c8` `368 B` & `0x4102ecfc` `224 B`, iter 4 each).
38. **Blocking `jump2` `find_cross_jump` via a `reorg.c`-absorbed trampoline + storeless Lever 30 FP conflict**:
    - When `jump2`'s `find_cross_jump` merges two identical `bc1t $L33` branches even though retail keeps `bc1t $L33; mov.s $f6, $f4; j $L32` separate, redirect the first branch to a separate trampoline label (`keep_neg: res = d; goto out_snap;`) placed behind a `BARRIER` (`return 4;`). `JUMP_LABEL(i1) != JUMP_LABEL(i2)` blocks `find_cross_jump`, then `reorg.c` (`fill_slots_from_thread`) steals `mov.s $f6, $f4` into the `bc1t` delay slot, redirects `bc1t` to `$L33`, and deletes the trampoline (0 bytes).
    - When a Lever 30 dead block must flip an FP reg without killing a `gcse` alias-set-0 load hoist, keep the dead block **storeless** (only reading `f32 *q = (f32 *)((u8 *)arg0 + p0); res = (q[0] + q[1]) + res;`) (`0x41085844` `1,580 B`, iter 5).
39. **Scalar global pointer vs `MoveWordArg` struct store (`fixed_scalar_and_varying_struct_p`)**:
    - Declaring a global pointer as its true scalar type (`extern T *D_4006b3b4;`) instead of `D_4006b3b4[1]` lets `sched` treat `lw D_4006b3b4` as independent of an alias-set-0 struct union store (`*(MoveWordArg *)&s0->node.moveword_arg = *(MoveWordArg *)&base;`), while keeping the subsequent struct dereference (`tbl->unk1E`) ordered after the store — decoupling `lui/lw tbl` from `lhu tbl->unk1E` with 0 dead code (`0x410bda94` `936 B`, iter 11).
40. **Dead-local stack-frame probes for empty functions**:
    - For a retail empty function whose only instructions are `addiu $sp,-frame; jr $ra; addiu $sp,frame`, sweep a dead `u8 a[N]` plus address-taken scalar locals. GCC 2.95.1 rounds the frame from the aggregate layout; arrays of `u16` and scalar locals can hit exact non-8-aligned frames that a single array cannot. All probes used plain C and passed strict hygiene; `0x4102c404` (-0x210) and `0x41076a00` (-0x198) both reached `promote_tus.py MATCH` and full-ROM GREEN.
41. **Source position of a global load: `sched1` anti-dependence vs. `sched2` TBAA hoist**:
    - The old (non-haifa) `sched.c` adds **anti-dependences without alias-set checks** (a load must stay above every later store that might alias it), while **true dependences do use TBAA**. So a global `lhu` written near the top of the source is pinned above every later store in `sched1`. That gives it a long `local-alloc` life and a low `pri` (e.g. `769`), and it loses the low register to shorter quantities.
    - **Fix**: move the read (`pair->tile_id = D_4006a3f8;`) down in the source, after the unrelated-type stores. `sched1` then keeps the load next to its use (short life, high `pri`, wins `$a0`), and `sched2` still hoists it back to its retail slot because the float/word stores in between have different alias sets. Diagnose with `-dS` (the `;; ready list` trace shows when the load becomes ready) plus `LREG_ALLOC` `birth/death` (`0x41095788` `268 B`, `dw 8 -> 0`, clean C with no dead code).
42. **`sched1` birthing priority (`0x7f000001`) decides load vs. ALU order, and `-dS` exposes it**:
    - `adjust_priority` bumps any insn that sets a single-set (`REG_N_SETS == 1`) live pseudo to `0x7f000001`. Among such ties, `schedule_select` prefers the insn with the "greater potential hazard" (loads beat ALU ops). So a fresh `li -2` cannot be placed below a fresh `lbu` unless the load's pseudo has `REG_N_SETS >= 2` (see Lever 26). Confirmed on `0x410a59d0`: once `b9` had a second set, the retail `sched1` order appeared (`-2` at `T-4`, `lw` at `T-5`, `lbu` at `T-6`).
    - `cc1 -dS` writes `in.i.sched` with the full backward `ready list at T-n` trace and the per-insn priorities. Use it before guessing at statement orders.
43. **Leftover zero-use `CODE_LABEL` from Lever 30 dead blocks splits `sched2` regions**:
    - When `flow2` deletes a Lever 30 dead block, the join label can survive with `[num uses: 0]` all the way through `sched2`. That leaves a basic-block boundary, so epilogue restores (`lw $ra/$s0`) cannot be hoisted above it. Put Lever 30 blocks only where retail already has no cross-motion (for example right after a `jal`, or just before a shared `return`), or the epilogue gets stuck at the end of the function.
44. **Killed-entry storeless dead-block conflict injection (disjoint `greg` sharing)**:
    - When a `global-alloc` pseudo `X` (`dz`, `REG_N_SETS >= 2`) must skip lower hard registers (`$f0/$f2/$f4`) and share the same hard register (`$f6`) as another `global-alloc` pseudo `Y` (`rad_sq`) whose live range starts after `X` dies in BB0, simply reading `X` in a later Lever 30 dead block makes `X` live across `Y`'s birth and forces them to conflict (`$f10` instead of `$f6`).
    - **Fix**: inside the storeless Lever 30 dead block, **overwrite `X` on entry** (`dz = q[0] * q[6];`) so `X` is dead entering the block (zero conflict with `Y` in BB0!), keep `X` live across enough local FP temps (`a0 = q[1]; a1 = q[2];`) to occupy `$f0/$f2/$f4` in `local-alloc`, and **overwrite `Y` without reading `Y`** (`rad_sq = ((a0 * a1) + (a0 + a1)) + dz;`) so `Y` is dead throughout the dead block too. Result: `X` conflicts with `$f0/$f2/$f4` and NOT with `Y`, so `global-alloc` puts both `X` and `Y` in `$f6` with 0 emitted bytes (`0x41045388` `272 B`, `dw 9 -> 4 -> 0` on iter 1).
45. **Unfilled final `move v0, v1; jr ra; nop` via `else { x = 0; }` (`reorg.c:find_end_label()` + `optimize_skip`)**:
    - When retail ends with an early filled return followed by an untargeted unfilled final return (`beqzl v0, $Lret; li v1, 100; jr ra; move v0, v1; $Lret: move v0, v1; jr ra; nop`), writing `u8 pct = 0; if (denom != 0) { ... }` omits the `else` block and leaves no unconditional `j $Lret` before `$Lret`, so `fill_simple_delay_slots` fills the final `return` (`84 B` instead of `88 B`).
    - **Fix**: leave `pct` uninitialized and put `pct = 0;` in an explicit `else` branch (`if (denom != 0) { ... if (pct > 100) pct = 100; } else { pct = 0; } return pct;`). Then the `if` tail ends with `j $Lret` jumping over `else`; `reorg.c`'s `optimize_skip` turns `if (pct > 100)` into `beqzl $Lret; li v1, 100`, `fill_slots_from_thread` copies `move v0, v1` from `$Lret` into `j $Lret`'s delay slot and calls `find_end_label()`, which inserts `end_of_function_label` right before the final `(return)` (blocking it from filling), `fill_eager_delay_slots` pulls `move v1, zero` into `beqz a1`'s delay slot, and `make_return_insns` turns `j $Lret` into `jr ra; move v0, v1` and deletes `end_of_function_label` (`0x410a71b0` `88 B`, `dw 2 -> 0`, 100% idiomatic C with 0 dead code).
46. **GCC 2.95.1 `local-alloc.c` `case 3` sort bug + `just_try_suggested` return-`$v0` + BB1 `GREG` conflict shaping**:
    - In GCC 2.95.1 `local-alloc.c:1381`, the hand-written `switch (next_qty)` `case 3:` sort compares literal indices `qty_compare(0, 1)`, `qty_compare(1, 2)`, `qty_compare(0, 1)` instead of `qty_order[0..2]`. Whenever `pri[0] < pri[1]` and `pri[1] >= pri[2]`, the two `EXCHANGE(0, 1)` calls cancel out and return `[0, 1, 2]` — allocating a **lower-priority `qty 0`** (`&D_4004c624`, `pri=8750`) **before** a higher-priority `qty 2` (`-2`, `pri=10000`)!
    - **Fix**: promote competing BB2 pseudos (`p`, `tmp`, `b9`) to `GREG` via a post-`jal` Lever 30 dead block so `next_qty == 3` (`qty 0 = &D`, `qty 1 = opt2`, `qty 2 = -2`); return `opt2` (`u32`, ABI-identical since `$v0` already holds `opt2` in retail and the sole caller ignores the return value) so `local-alloc`'s `just_try_suggested` pass (`local-alloc.c:1359`) assigns `opt2 -> $v0` first (the return copy is a deleted noop move, 0 extra bytes), then `case 3` assigns `&D -> $v1` before `-2 -> $a0`; inside BB1, let `p` die before any `$v0`-taking temp (so `greg` gives `p -> $v0`, bypassing `local-alloc`'s `fake_birth/fake_death` ±2 padding against `opt2`!) while overlapping `tmp` and `b9` (giving `tmp -> $a0`, `b9 -> $a1`) (`0x410a59d0` `88 B`, `dw 8 -> 0`, 22/22 words bit-exact).
47. **Selective alias-set-0 struct-field unions (`PtrAs0`/`HalfAs0`) + non-aliased `void *` decoupling in `sched1`/`sched2`**:
    - When `local-alloc` must build a 5-way conflict clique (`&D_4006b7c0 -> $v0`, `attr -> $v1`, `0xC00 -> $a0`, `D_4006b3b4 -> $a1`, `lhu D_4006b3b4->unk1C -> $a2`, pushing `%hi(D_400a57dc) -> $a3`) while `sched2` still schedules `sw v0, 20(v1)` (`attr->unk14`) **before** `lhu a2, 28(a1)` and `lwc1 $f2, 8(s6)` (`init->z`) **before** `sw v1, 100(s0)` (`s0->unk64`) with `swc1 $f2, 240(s0)` (`s0->pos.z`) **after** `sh a0, 6(v1)` (`attr->unk6`):
    - **Fix**: wrap only the two barrier stores (`s0->unk64` as `PtrAs0`, `attr->unk6` as `HalfAs0`, both `union { T v; u8 raw[N]; }`, alias set 0) while keeping `attr->unk14` as plain `void *` (alias set 8, NOT alias set 0!). Split `p3b4 = D_4006b3b4[0];` (Lever 18 `[1]`), `f_z = init->z;`, `c00 = 0xC00;`, and `tmp1c = p3b4->unk1C;` in order: `f_z = init->z; s0->unk64.p = attr; c00 = 0xC00; tmp1c = p3b4->unk1C; attr->unk6.s = c00; attr->unk14 = &D_4006b7c0; s0->pos.z = f_z; attr->unk4 = tmp1c;`. In `sched1`, `HalfAs0 unk6` (as=0) depends anti on `tmp1c` (`lhu`) and output on `s0->pos.z`, placing `li/sh c00` right between `lhu` and `hi/lo/sw &D_4006b7c0` so all 6 registers (`$v0..$a3`) allocate exact in `local-alloc`; then in `sched2`, because `attr->unk14` is `void *` (as=8 != `u16` as=7), `sw v0, 20(v1)` has **zero anti-dependence** on `lhu`, sliding cleanly ahead of `lhu` to `019c`, pulling `lui v0` into the `add.s` stall slot at `0188` and hoisting `li a0, 3072` all the way to `0134` (`0x410bcf48` `1,232 B`, final function in the game: `aligned_dw 14 -> 12 -> 7 -> 5 -> 0`, 308/308 words + 32/32 B `.rodata` bit-exact!).

## 3. Promotion Build Lifecycle

`promote_tus.py --apply` updates `tu_map.json` and symbol addresses; run `tools/gen_build.py` afterward. Because residual overlay module IDs are renumbered when a TU is promoted, always run `make extract-code` before `make verify`: otherwise stale `extracted/asm/overlay/ovl_mod_*.s` files and objects can rebuild successfully but produce a large ROM mismatch. A clean full-ROM `VERIFY_ROM: GREEN` plus strict hygiene `FAIL=0` is required before committing.
