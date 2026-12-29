#!/usr/bin/env bash
# sched1_trace.sh <file.c>
# Prints GCC 2.95.1's sched1 (-dS) backward ready-list trace for every block, followed by
# the post-sched1 insn order that local-alloc sees (from the .lreg dump).
H=$(cd "$(dirname "$0")/../.." && pwd)/decomp
SRC=$(readlink -f "$1")
D=$(mktemp -d)
cpp -P -nostdinc -I "$H/include" "$SRC" > "$D/in.i"
( cd "$D" && "$H/.toolchain/gcc2951_w32/cc1" -quiet -G 0 -O2 -mips2 -mcpu=4300 -mgas -msplit-addresses \
    -mno-abicalls -fno-pic -fstrict-aliasing -dS -dl in.i -o out.s ) || { rm -rf "$D"; exit 1; }
grep -E "^;; (ready|launch|insn |block|  *--|.*basic block)|hazard" "$D/in.i.sched" | grep -v "life"
echo "--- lreg order:"
python3 - "$D/in.i.lreg" <<'PY'
import re, sys
t = open(sys.argv[1]).read()
for m in re.finditer(r'\n\((insn|call_insn|jump_insn) (\d+) .*?\n(.*?)(?=\n\((?:insn|call_insn|jump_insn|note|code_label|barrier)|\Z)', t, re.S):
    print(m.group(2), ' '.join(m.group(3).split())[:110])
PY
rm -rf "$D"
