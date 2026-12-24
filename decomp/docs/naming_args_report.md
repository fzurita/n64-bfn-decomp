# Semantic function-parameter naming pass

## Completed and verified

The following naming-only batches are committed in the separate `bfn_naming_args` worktree:

- `caa0443` — core model and music parameters, including `hob_model_find`, `hob_model_find_simple`, `model_asset_load_by_name`, and the parameterized music functions. `music_init(void)` already had no parameters.
- `25d39b1` — actor handlers, updates, initialization, and player/actor-specific functions.
- `4c17fc1` — remaining actor handlers plus actor manager, AI lifecycle, and script-command functions.
- `bc895d7` — HOB loading/instance/hardpoint functions and sound-bank parameters.
- `d92993f` — static-object, spatial-query, cache, lighting, emitter, and iteration parameters.

Each source batch was run through:

```sh
python3 tools/gen_build.py && make extract-code && make -j4 verify && make hygiene
python3 tools/check_all_dw.py
```

All batches produced `VERIFY_ROM: GREEN`, zero differing bytes, `asm_hygiene_check: ... FAIL=0`, and `ALL 263 TUs: 0 diffs (100% exact match!)`.

Current matching status remains:

- Strict C-only matched bytes: **1,167,680 / 1,167,680 B** (100.000%; 0 diffing bytes/words).
- WIP-inclusive C-only matched bytes: **1,167,680 / 1,167,680 B** (100.000%; 0 diffing bytes/words).
- Matched C functions: **2,344 / 2,344** across **263** translation units; **0 HARD** functions remaining.

## Remaining work

Full semantic review of every remaining merged TU was not feasible in this pass. No blind global `argN` replacement was performed. The exact remaining declaration inventory is in [`naming_args_remaining.json`](naming_args_remaining.json).

- **1,149** declaration records remain: **925 definitions** and **224 prototypes**.
- These contain **2,848** generic parameter occurrences across **94** files.
- The separate raw token screen finds **14,396** `argN` tokens in **97** files. That screen also includes local variables, structure fields, and other non-parameter uses, so it is not a safe rename list.
- The JSON records include the file, line, function, declaration kind, parameter index, old name, and full parameter declaration for each remaining item.

No unverified source edits are included in this report. Remaining names are documented for subsequent semantic review rather than being changed without verification.
