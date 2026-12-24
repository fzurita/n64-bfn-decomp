#!/usr/bin/env python3
"""Phase 0 analyzer for BFN64 (NNAE, USA) retail ROM.

Recursive-descent traversal of the main segment (VA 0x40000400 <-> file 0x1000,
same Factor 5 TLB-pager scheme as IJIM) starting at EntryPoint, following
branches/jumps/jal-immediates with delay slots. Collects:
  - reachable instruction VAs (text coverage)
  - jal/j targets (function-entry candidates, incl. cross-segment 0x41xxxxxx)
  - jr targets from simple lui/ori constant materialisation (trampolines)
  - lui-based data references (reg, imm) pairs -> referenced VA ranges
  - overlay (0x41xxxxxx) target VAs, then locates them in the ROM file by
    exact 16-byte sequence search to derive the overlay VA<->file delta.
Emits docs/PHASE0.json + a human summary on stdout.
No ROM bytes are written anywhere by this script (analysis only).
"""
import collections, json, os, struct, sys

ROM = sys.argv[1] if len(sys.argv) > 1 else "../rom_orig.z64"
d = open(ROM, "rb").read()
MAIN_VA0, MAIN_F0 = 0x40000400, 0x1000
def f2v(f): return MAIN_VA0 + (f - MAIN_F0)
def v2f_main(v): return v - MAIN_VA0 + MAIN_F0

def word_at_file(f): return struct.unpack_from(">I", d, f)[0]

# opcode helpers
def op(w): return w >> 26
def rs(w): return (w >> 21) & 31
def rt(w): return (w >> 16) & 31
def rd(w): return (w >> 11) & 31
def imm16(w):
    v = w & 0xFFFF
    return v - 0x10000 if v & 0x8000 else v
def jtarget(w, pc): return (pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
def btarget(w, pc):
    return pc + 4 + (imm16(w) << 2)

BRANCH_OPS = {4, 5, 6, 7, 1}          # beq bne blez bgtz regimm
LIKELY = {20, 21, 22, 23, 17}         # beql bnel blezl bgtzl regimm-likely(approx: 17 is? treat below)

reachable = set()
jal_targets = collections.Counter()
j_targets = collections.Counter()
jr_unknown = collections.Counter()
overlay_refs = collections.Counter()
data_refs = collections.Counter()   # VA (approx via lui+addiu/ori/lw-off reg tracking skipped: lui<<16 only)
lui_refs = collections.Counter()

# BFS with delay-slot handling: when at a branch/jump, next instruction is
# always executed once -> enqueue pc+4 unconditionally, plus targets.
work = [MAIN_VA0]
# also seed exception-handler template + boot module islands that entry never
# calls directly (copied to 0x80000xxx vectors at boot, cf. IJIM boot module)
work += [f2v(f) for f in range(0x1480, 0x1C00, 4)]  # file 0x1480.. boot asm island (VA 40000880..) - will be pruned by coverage later if not code

const_from_lui = {}  # (pc) -> {reg: value} local tracking within a basic scan is complex; do 3-insn lookback at jr

while work:
    pc = work.pop()
    if pc in reachable: continue
    if not (MAIN_VA0 <= pc < MAIN_VA0 + 0x200000): 
        continue
    f = v2f_main(pc)
    if f < 0 or f + 4 > len(d): continue
    reachable.add(pc)
    w = word_at_file(f)
    o = op(w)
    nxt = pc + 4
    if o == 0x0F:  # lui
        lui_refs[(w & 0xFFFF)] += 1
    if o in (2, 3):  # j / jal
        t = jtarget(w, pc)
        (j_targets if o == 2 else jal_targets)[t] += 1
        if (t >> 24) == 0x41: overlay_refs[t] += 1
        work.append(t); work.append(nxt)  # delay slot at nxt (if jal, also return)
        work.append(nxt + 4)
        continue
    if o in BRANCH_OPS or o in (20, 21, 22, 23):
        # delay slot (nxt) executed; for likely branches delay slot may be nullified-ish but enqueue anyway
        work.append(btarget(w, pc)); work.append(nxt); work.append(nxt + 4)
        continue
    if o == 0 and (w & 0x3F) == 0x08:  # jr
        r = rs(w)
        if r == 31:
            work.append(nxt)  # delay slot only
        else:
            # look back up to 4 insns for lui/ori materialising rs
            tgt = None
            for k in range(1, 6):
                pw = word_at_file(f - 4*k)
                if op(pw) == 0x0F and rt(pw) == r:
                    base = (pw & 0xFFFF) << 16
                    tgt = base
                    # following ori/addiu into same reg?
                    for m in range(k-1, -1, -1):
                        mw = word_at_file(f - 4*m)
                        if rt(mw) == r and op(mw) in (0x0D, 0x09):
                            tgt = base | (mw & 0xFFFF)
                    break
            if tgt is not None:
                jal_targets[tgt] += 1
                if (tgt >> 24) == 0x41: overlay_refs[tgt] += 1
                work.append(tgt)
            else:
                jr_unknown[pc] += 1
            work.append(nxt)
        continue
    if o == 0 and (w & 0x3F) == 0x09:  # jalr
        work.append(nxt); work.append(nxt + 4)
        continue
    work.append(nxt)

print(f"reachable insns: {len(reachable)}  VA range {min(reachable):#x}..{max(reachable):#x}")
print(f"file range: {v2f_main(min(reachable)):#x}..{v2f_main(max(reachable)):#x}")
print(f"jal targets: {len(jal_targets)}  j targets: {len(j_targets)}  jr_unknown sites: {len(jr_unknown)}")
main_jal = sorted(t for t in jal_targets if (t>>24)==0x40)
ovl_jal = sorted(t for t in jal_targets if (t>>24)==0x41)
print(f"main jal targets {len(main_jal)} range {main_jal[0]:#x}..{main_jal[-1]:#x}")
print(f"ovl  jal targets {len(ovl_jal)} range {(hex(ovl_jal[0]),hex(ovl_jal[-1])) if ovl_jal else None}")
print("top lui imm:", [(hex(k),v) for k,v in lui_refs.most_common(15)])

# coverage gaps within main reachable span (4KB granularity, top gaps)
span_lo, span_hi = min(reachable), max(reachable)
covered = bytearray((span_hi-span_lo)//4+1)
for pc in reachable: covered[(pc-span_lo)//4]=1
gaps=[]; i=0
while i < len(covered):
    if covered[i]: i+=1; continue
    j=i
    while j < len(covered) and not covered[j]: j+=1
    gaps.append((span_lo+i*4, span_lo+j*4, j-i))
    i=j
gaps.sort(key=lambda g:-g[2])
print(f"gaps: {len(gaps)} total uncovered insns in span: {sum(g[2] for g in gaps)}")
for g in gaps[:25]: print(f"  gap VA {g[0]:#x}..{g[1]:#x} ({g[2]*4:#x} bytes) file {v2f_main(g[0]):#x}")

# overlay delta: for each ovl jal target, search file for its 32 bytes at function start
def find_seq(seq, start=0x1000):
    idx = d.find(seq, start)
    return idx if idx>=0 else -1
ovl_file_base = None; ovl_samples=[]
for t in ovl_jal[:2000]:
    seq = d[v2f_main(main_jal[0]):][:0]  # placeholder
    # candidate file bytes unknown; instead search for jal-target insn seq by trying: we don't know bytes.
    break
# Better: overlay jal target VA known, but file bytes unknown-> search by using main jal insn? No.
# Approach: take ovl target VA's likely first-insn pattern is unknown. Instead use: find in file the
# byte sequence of >=8 insns that must be at ovl target by searching for sequences referenced... 
# Pragmatic: brute-force delta candidates: for delta in range(...): check that insns at VA t (file=F) form plausible prologue/leaf and that many ovl targets map inside a contiguous file range with high code-like density.
# We try all F where file[F + (t-0x41000000)] ... too broad. Use anchor: overlay code density (fingerprint) starts ~file 0x79000.
# For each candidate base F in 0x60000..0x90000 step 4: score = fraction of ovl jal targets whose 16-byte seq at F+(t-0x41000000) matches the seq found by searching: actually we can verify by checking second-order: jal targets within overlay code should also land on same mapping. Score by: for each ovl jal target t, insn at mapped file should be a plausible function start (addiu sp / lui / nop-leaf...) - weak.
# Stronger anchor: search file for the 16-byte sequence that occurs at mapped loc for the *most common* ovl target by scanning all F and checking that following jal/j targets (relative imm) from that location map consistently to other ovl targets under same F. Implement scoring over F candidates using 200 sampled targets' internal jal imm targets.
import random
random.seed(1)
sample = ovl_jal[:]
best=None
def internal_jal_targets_at(f0, nbytes=0x200):
    ts=[]
    for f in range(f0, min(f0+nbytes,len(d)-4),4):
        w=word_at_file(f)
        if op(w) in (2,3):
            ts.append((f, w & 0x3FFFFFF))
    return ts
# candidate F range from density scan: ovl text likely file 0x70000..0x150000, VA base 0x41000000 -> F = file_of(0x41000000)
# score(F): count of sampled t s.t. mapped insns (first 0x40 bytes) contain a jal/j whose imm24-mapped VA (0x41000000|imm<<2) is also in ovl_jal set OR is >=0x41000000 range tiny. Also prologue plausibility not needed.
ovl_set=set(ovl_jal)|set(j_targets)
scores=[]
for F in range(0x10000, 0x180000, 4):
    ok=0; tot=0
    for t in sample[::max(1,len(sample)//60)][:60]:
        f = F + (t-0x41000000)
        if f<0 or f+0x40>len(d): continue
        tot+=1
        for ff,imm in internal_jal_targets_at(f,0x40):
            cand = 0x41000000 | (imm<<2)
            if cand in ovl_set: ok+=1; break
    if tot: scores.append((ok,F))
scores.sort(reverse=True)
print("overlay base candidates (score,file_base):", [(s,hex(f)) for s,f in scores[:10]])

out = {
 "rom_md5_note":"see docs", "main_vma0":hex(MAIN_VA0),
 "reachable": len(reachable),
 "reachable_va_range":[hex(min(reachable)),hex(max(reachable)+4)],
 "reachable_file_range":[hex(v2f_main(min(reachable))),hex(v2f_main(max(reachable)+4))],
 "jal_main_targets":[hex(x) for x in main_jal],
 "jal_ovl_targets":[hex(x) for x in ovl_jal],
 "j_targets":[hex(x) for x in sorted(j_targets)],
 "jr_unknown_sites":[hex(x) for x in sorted(jr_unknown)],
 "gaps_top":[[hex(a),hex(b)] for a,b,c in gaps[:200]],
 "lui_top":[[hex(k),v] for k,v in lui_refs.most_common(50)],
 "ovl_base_candidates":[[s,hex(f)] for s,f in scores[:20]],
}
os.makedirs("docs",exist_ok=True)
json.dump(out, open("docs/PHASE0_traversal.json","w"), indent=1)
print("wrote docs/PHASE0_traversal.json")
