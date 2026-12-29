#!/usr/bin/env bash
# dbr_trace.sh <file.c> [tail_lines]
# Prints GCC 2.95.1 flow2 -> jump2 -> sched2 -> dbr RTL dumps (and final asm)
# for diagnosing delay-slot filling, BARRIERs, and return labels (Levers 33, 35, 38).
set -euo pipefail
H=$(cd "$(dirname "$0")/../.." && pwd)/decomp
SRC=$(readlink -f "$1")
TAIL="${2:-40}"
D=$(mktemp -d)
trap 'rm -rf "$D"' EXIT
cpp -P -nostdinc -I "$H/include" "$SRC" > "$D/in.i"
( cd "$D" && "$H/.toolchain/gcc2951_w32/cc1" -quiet -G 0 -O2 -mips2 -mcpu=4300 -mgas -msplit-addresses \
    -mno-abicalls -fno-pic -fstrict-aliasing -da in.i -o out.s )
python3 - "$D" "$TAIL" <<'PY'
import os, re, sys
d, tail_n = sys.argv[1], int(sys.argv[2])
for sfx in ("flow2", "jump2", "sched2", "dbr"):
    p = os.path.join(d, f"in.i.{sfx}")
    if not os.path.exists(p):
        continue
    t = open(p).read()
    print(f"===== in.i.{sfx} (last {tail_n} items) =====")
    items = []
    for m in re.finditer(
        r"\n\((insn|call_insn|jump_insn|code_label|barrier|note) (\d+)(.*?)(?=\n\((?:insn|call_insn|jump_insn|note|code_label|barrier) |\Z)",
        t,
        re.S,
    ):
        kind, uid, body = m.group(1), m.group(2), " ".join(m.group(3).split())
        if kind == "note" and ("NOTE_INSN_DELETED" in body or "NOTE_INSN_BLOCK" in body):
            continue
        items.append(f"{kind:10s} {uid:4s} {body[:135]}")
    for line in items[-tail_n:]:
        print(" ", line)
print("===== out.s =====")
for line in open(os.path.join(d, "out.s")):
    s = line.rstrip()
    if s and not s.lstrip().startswith((".file", ".version", ".previous", ".rdata", ".align", ".ent", ".frame", ".mask", ".fmask", ".set", ".end")):
        print(" ", s)
PY
