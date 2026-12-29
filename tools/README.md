# `tools/` — Reproducible Toolchain & Matching Kit

Standalone, ROM-agnostic toolchain setup scripts, compiler host-porting patches,
and MIPS matching utilities:

| Path | Description |
|---|---|
| `setup_toolchain.sh` | Automated installer for all 4 authentic N64 compilers: patched FSF GCC 2.95.1 (`gcc2951_w32`), IDO 5.3 (`ido53`), KMC GCC 2.7.2 (`kmc`), and GCC 2.8.1 (`gcc2.8.1pm`). |
| `requirements.txt` | Python dependencies (`rabbitizer`, `pyelftools`) for extraction, verification, and matching scripts. |
| `compiler_patches/gcc2951_w32/` | Pure 7-file host-porting patch allowing upstream FSF GCC 2.95.1 (`gcc-core-2.95.1.tar.gz`) to compile cleanly on modern x86_64 Linux while producing bit-identical 32-bit Win32 MIPS codegen. |
| `create_release.py` | Clean Windows x86_64 release builder, zero-copyright binary auditor, and zip packager. |
| `matching_kit/` | Standalone tools for ROM fingerprinting (`fingerprint_rom.py`), object diffing (`compare_o.py`, `exact_dw.py`), decompilation auditing (`decomp_audit.py`), micro-permutation (`micro_permuter.py`, `hill_climb_batch.py`, `stmt_hill_climb.py`), and regalloc/pipeline diagnostics (`regalloc_explain.py`, `sched1_trace.sh`, `dbr_trace.sh`). |
| `permuter/setup_permuter.sh` | Optional helper to clone `decomp-permuter` into `tools/permuter/src/` (gitignored). |

## Quick Toolchain Setup

```bash
python3 -m venv .venv
.venv/bin/pip install -r tools/requirements.txt
bash tools/setup_toolchain.sh ./.toolchain 3
export BFN_TOOLCHAIN_DIR="$PWD/.toolchain"
export PATH="$PWD/.venv/bin:$PATH"
```
