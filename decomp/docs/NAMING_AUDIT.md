# BFN64 naming audit — 2026-12-20

## Scope and method

- Audited 263 C translation units and 15 headers (278 C/H files) with a C lexer that skips comments and string literals and preserves character literals for switch analysis.
- `docs/naming_audit.json` contains the consolidated summary and all remaining raw-integer/expression case details plus typedef/address residuals. The generic local-name table is an occurrence inventory, not a declaration count or proof that a rename is semantically safe. Full per-file audit output can be regenerated with `tools/matching_kit/decomp_audit.py --report`.
- The audit separates unambiguous legacy/address residuals from intentional SDK names, layout views, padding, and short mathematical names.

## Completed cleanup

- Removed 11 unused legacy typedef declarations from `include/types.h` (`undefined*`, `int3`, `uint3`, `pointer`, `string`, and `code`).
- Renamed 41 address-based read-only globals and 11 address-derived helper/label names.
- Renamed 47 address-derived radar type names while retaining intentional layout-view and same-VMA alias names.
- Added focused enum headers for actor messages, craft kinds, and level IDs. Player craft IDs are 1-based in `k_player_craft_model_names`; AI craft kinds are 0-based in `k_craft_model_names`, and the two domains are no longer conflated.
- Renamed the secondary-fire layout field/parameter `weaponType` to `craft_type` after confirming it shares the primary-fire craft-type offset.
- Replaced 532 raw switch labels with verified constants: 270 actor messages, 144 craft-type labels, 95 level IDs, 13 texture/Pak verification labels, and 10 radar craft labels.

## Remaining triage

- 997 raw integer switch labels remain across 63 files. They need domain-specific semantic review; they were not blindly renamed. The current switch inventory is 1,848 total labels: 997 raw integer, 799 named, 44 character, and 8 expression labels.
- Generic local/decompiler-name occurrence inventory (tokenized, not declaration counts):

  | Family | Occurrences | Unique names | Files |
  |---|---:|---:|---:|
  | `argN` | 18,853 | 15 | 123 |
  | `temp_*` | 1,296 | 32 | 50 |
  | `var_*` | 778 | 29 | 43 |
  | `sp*` stack names | 5,526 | 102 | 87 |

- Existing non-naming code-quality findings remain visible in the JSON report: 13 `pad_*` field accesses, 6 `goto block_N` labels, and 3,052 mid-file `extern` declarations. They are not silently treated as successful naming remediation.

## Verification

Final verification: `VERIFY_ROM: GREEN`, MD5 `3cb88b934572e7520f35e5458798775b`, zero differing ROM bytes, and strict hygiene `FAIL=0`. All 263 TUs report zero exact-match diffs. Strict C-only `.text`: **1,167,680 / 1,167,680 B (100.000%)**; WIP-inclusive C-only `.text`: **1,167,680 / 1,167,680 B (100.000%)**; C `.rodata`: **47,499 B**; matched functions: **2,344 / 2,344**; HARD functions: **0**.
