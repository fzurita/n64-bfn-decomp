/* BFN host closure routines.  Foreign-title COG and sector-queue closure
 * implementations are intentionally not inherited; BFN sector routines live
 * in pc_hle_bfn_sector.c. */
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

float vec2_cross_product(const float *a, const float *b)
{
    return a[0] * b[1] - a[1] * b[0];
}

/* three_component_dot_product($4,$5) -> f32: a0b0+a1b1+a2b2. */
float three_component_dot_product(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* --- [ws1Audio] GSM 06.10 decoder tails + fmt_vsnprintf ------------------
 *
 * Transliterated from the byte-exact retail ASM bodies (rom_match/
 * rom_build/asm/nonmatchings/overlay/gsm_*.s + ovl_island_410b4558.s;
 * instruction counts 68/177/52 + 121, all real bodies). Callers are the
 * Tier-1 gsm_decode cluster (overlay/audio/gsm_param_subframe_decode.c:
 * 19,38-39 declarations; :74-75,135-136 call sites). The Factor5
 * "island" trick (bltzal $0 + PC-relative addiu) reads two ROM tables:
 *   - LPC weights s8[8] @0x410b449c = {c7 d7 e3 e7 f1 f3 f5 f7}
 *     (ELF .ovl.text bytes; link 0x410b43c8 + 0xD4)
 *   - synthesis gains u16[4] @0x410b4558 = {0x0ccd,0x2ccd,0x5333,0x7fff}
 *     (link 0x410b44d4 + 0x84; the same bytes decode as the island's
 *     jal/.word -- data table overlapping code, read as data here)
 * Subframe variant entries verified by address counting from the .s:
 * sf0->0x410b491c, sf1->0x410b4934, sf2->0x410b4944, sf3->0x410b4960
 * (links 0x478c/0x47b0/0x47d4/0x47f8 + 0x190/0x184/0x170/0x164).
 * All mults are MIPS mflo (low 32); emulate via uint32 products.
 * Host-only spot checks prove the weight/clip/shift recurrences on
 * known vectors (see ws1Audio FINDINGS). */

#include <stdarg.h>
#include <stdlib.h>

static int32_t pc_gsm_mulhi15(int32_t a, int32_t b)
{
    uint32_t p = (uint32_t)a * (uint32_t)b;
    return (int32_t)(p + 0x4000u) >> 15;
}
static int16_t pc_gsm_lh(const uint8_t *b, unsigned off)
{
    int16_t v;
    memcpy(&v, b + off, 2);
    return v;
}
static void pc_gsm_sh(uint8_t *b, unsigned off, int16_t v)
{
    memcpy(b + off, &v, 2);
}

/* gsm_lpc_weighting_filter(xmaxc, Mc, xMcr[13], erp[40]) -- ASM
 * gsm_lpc_weighting_filter.s: $4=xmaxc,#5=Mc,$6=xMcr,$7=erp. */
void gsm_lpc_weighting_filter(int16_t xmaxc, int16_t Mc, int16_t *xMcr,
                              void *erpv)
{
    static const int8_t wt[8] = {
        (int8_t)0xc7, (int8_t)0xd7, (int8_t)0xe3, (int8_t)0xe7,
        (int8_t)0xf1, (int8_t)0xf3, (int8_t)0xf5, (int8_t)0xf7};
    int32_t shift, w9, coef, i;
    int16_t *erp = (int16_t *)erpv;
    if ((int32_t)xmaxc - 7 > 0) {
        shift = ((int32_t)xmaxc - 8) >> 3;
        w9 = (int32_t)xmaxc & 7;
    } else {
        int32_t t = (xmaxc >= 0 && xmaxc <= 7) ? wt[xmaxc] : wt[0];
        shift = t >> 4;
        w9 = t & 7;
    }
    coef = (w9 << 11) + 0x47FF;
    {
        int32_t sh10 = 6 - shift;
        uint32_t round1 = 1u << ((uint32_t)(sh10 - 1) & 31u);
        for (i = 0; i < 13; i++) {
            int32_t v = (int32_t)xMcr[i];
            v = (int32_t)(((uint32_t)v << 13) - 0x7000u);
            v = pc_gsm_mulhi15(v, coef);
            v = (int32_t)((uint32_t)v + round1);
            v >>= (sh10 & 31);
            xMcr[i] = (int16_t)v;
        }
    }
    for (i = 0; i < 40; i++)
        erp[i] = 0;
    for (i = 0; i < 13; i++)
        erp[Mc + 3 * i] = xMcr[i];
}

/* gsm_synthesis_filter_add(S, Ncr, bcr, erp[40]) -- ASM
 * gsm_synthesis_filter_add.s: $4=S,$5=Ncr,$6=bcr,$7=erp. */
void gsm_synthesis_filter_add(void *Sv, int16_t Ncr, int16_t bcr, void *erpv)
{
    static const uint16_t gain_tab[4] = {0x0ccd, 0x2ccd, 0x5333, 0x7fff};
    uint8_t *S = (uint8_t *)Sv;
    int16_t *erp = (int16_t *)erpv;
    int32_t k = pc_gsm_lh(S, 0x166);
    int32_t gain, i;
    if (Ncr >= 0x28 && Ncr <= 0x78)
        k = Ncr;
    pc_gsm_sh(S, 0x166, (int16_t)k);
    gain = (bcr >= 0 && bcr < 4) ? gain_tab[bcr] : gain_tab[0];
    for (i = 0; i < 120; i++) {
        uint16_t v;
        memcpy(&v, S + 0x50 + (size_t)i * 2u, 2);
        memcpy(S + (size_t)i * 2u, &v, 2);
    }
    for (i = 0; i < 40; i++) {
        int32_t idx = 120 - k + i;
        int32_t v = pc_gsm_mulhi15(pc_gsm_lh(S, (unsigned)idx * 2u), gain);
        v += erp[i];
        pc_gsm_sh(S, 0xF0u + (unsigned)i * 2u, (int16_t)v);
    }
}

/* Subframe synthesis variants (ASM .L_410b491c/4934/4944 + common clip
 * .L_410b4960): (a,b) -> clipped u16 packing value. */
static uint16_t pc_gsm_clip(int32_t x)
{
    int32_t neg = 0, t, y;
    if (x < 0) {
        neg = 1;
        x = -x;
    }
    if (x < 0x2B33)
        t = x << 1;
    else if (x < 0x4E66)
        t = x + 0x2B33;
    else
        t = (x >> 2) + 0x6600;
    y = (t - 0x7FFF <= 0) ? t : 0x7FFF;
    if (neg)
        y = -y;
    return (uint16_t)y;
}
typedef enum PcGsmSubframeBlend {
    PC_GSM_SF_BLEND_25_75 = 0, /* sf0 (.L_410b491c): (a>>2) + (b>>1) + (b>>2) */
    PC_GSM_SF_BLEND_50_50 = 1, /* sf1 (.L_410b4934): (a>>1) + (b>>1) */
    PC_GSM_SF_BLEND_75_25 = 2, /* sf2 (.L_410b4944): (a>>1) + (a>>2) + (b>>2) */
    PC_GSM_SF_BLEND_100_0 = 3  /* sf3 (.L_410b4960): clip only */
} PcGsmSubframeBlend;

static uint16_t pc_gsm_variant(PcGsmSubframeBlend blend, int32_t a, int32_t b)
{
    switch (blend) {
    case PC_GSM_SF_BLEND_25_75: /* 491c: a=(a>>2)+(b>>1)+((b>>1)>>1) */
        a >>= 2;
        b >>= 1;
        a += b;
        b >>= 1;
        a += b;
        break;
    case PC_GSM_SF_BLEND_50_50: /* 4934: a=(a>>1)+(b>>1) */
        a >>= 1;
        b >>= 1;
        a += b;
        break;
    case PC_GSM_SF_BLEND_75_25: /* 4944: a=(a>>1)+((a>>1)+(b>>2)) -- register order: */
        a >>= 1;          /* $10>>=1 */
        b >>= 2;          /* $12>>=2 */
        b += a;           /* $12+=$10 */
        a >>= 1;          /* $10>>=1 (original a>>2 now) */
        a += b;           /* $10+=$12 */
        break;
    case PC_GSM_SF_BLEND_100_0: /* 4960: clip only */
    default:
        break;
    }
    return pc_gsm_clip(a);
}

/* gsm_subframe_synthesis_decode(S, srcWord, dstWord) -- ASM
 * gsm_subframe_synthesis_decode.s ($4=S,$5=src,$6=dst) + inner synthesis
 * func_410b4560 (ovl_island_410b4558.s glabel_mid). State: s32x8 @S+0x140
 * (persisted), s16 @S+0x164 (nrp, in/out), coefficient arrays @S+0x168/
 * 0x178 selected by s16 @S+0x188. */
void gsm_subframe_synthesis_decode(void *Sv, int32_t srcWord, int32_t dstWord)
{
    static const unsigned off_bytes[4] = {0x00, 0x1A, 0x36, 0x50};
    static const int32_t cnt_m11[4] = {0xC, 0xD, 0xC, 0x77};
    uint8_t *S = (uint8_t *)Sv;
    int16_t *src = (int16_t *)(uintptr_t)(uint32_t)srcWord;
    int16_t *dst = (int16_t *)(uintptr_t)(uint32_t)dstWord;
    int32_t st[8];
    int32_t nrp7 = pc_gsm_lh(S, 0x164);
    int sf;
    for (sf = 0; sf < 8; sf++)
        memcpy(&st[sf], S + 0x140 + (size_t)sf * 4u, 4);
    for (sf = 0; sf < 4; sf++) {
        /* helper .L_410b4878: 8 variant-weighted coeffs packed */
        const uint8_t *arrA = S + 0x168, *arrB = S + 0x178;
        uint16_t packed[8];
        int32_t c[8];
        int i;
        if (pc_gsm_lh(S, 0x188) != 0) {
            const uint8_t *tmp = arrA;
            arrA = arrB;
            arrB = tmp;
        }
        for (i = 0; i < 8; i++)
            packed[i] = pc_gsm_variant(sf, pc_gsm_lh(arrA, (unsigned)i * 2u),
                                       pc_gsm_lh(arrB, (unsigned)i * 2u));
        /* tap order in glabel_mid_410b4560: t9={v6,v7}, t8={v4,v5},
         * t7={v2,v3}, t6={v0,v1}; evaluated from v7 down to v0 against
         * s7 down to s0, updating s[k+1] = mulhi15(v[k], x) + s[k] for k=6..0. */
        for (i = 0; i < 8; i++)
            c[i] = (int16_t)packed[i];
        /* func_410b4560: $11+1 samples; $9=src+sf_off, $8=dst+sf_off */
        {
            int32_t nrep = cnt_m11[sf] + 1;
            int32_t si;
            int16_t *sp = src + off_bytes[sf] / 2u;
            int16_t *dp = dst + off_bytes[sf] / 2u;
            for (si = 0; si < nrep; si++) {
                int32_t x = *sp++;
                int ti;
                for (ti = 7; ti >= 0; ti--) {
                    int32_t t = c[ti];
                    x -= pc_gsm_mulhi15(st[ti], t);
                    if (ti < 7)
                        st[ti + 1] = pc_gsm_mulhi15(t, x) + st[ti];
                }
                st[0] = x;
                nrp7 = x + pc_gsm_mulhi15(0x6E14, nrp7);
                {
                    int32_t scaled = (int32_t)((uint32_t)nrp7 << 1);
                    int32_t tt = ((scaled >> 15) + 1) >> 1;
                    int32_t outv;
                    if (tt == 0)
                        outv = scaled & 0xFFF8;
                    else if (tt < 0)
                        outv = (-32768) & 0xFFF8;
                    else
                        outv = 0x7FFF & 0xFFF8;
                    *dp++ = (int16_t)outv;
                }
            }
        }
    }
    for (sf = 0; sf < 8; sf++)
        memcpy(S + 0x140 + (size_t)sf * 4u, &st[sf], 4);
    pc_gsm_sh(S, 0x164, (int16_t)nrp7);
}

/* fmt_vsnprintf -- _Printf engine behind guest sprintf (fn_aliases.ld:
 * _Printf = fmt_vsnprintf). The only guest caller in the matched corpus
 * is libultra/libc/sprintf.c:570 (excluded TU; host libc sprintf serves
 * the port), so no MIPS-ABI va_list caller exists in this build
 * (census: grep _Printf( over matching/ = sprintf.c only). Semantics:
 * format with host vsnprintf into a bounded buffer and push through the
 * caller's outputfn (proutSprintf law: append at arg, return arg+len;
 * 0/length accounting per xprintf.c _Printf). */
int fmt_vsnprintf(void *(*pfn)(void *, const char *, size_t), void *arg,
                  const char *fmt, va_list ap)
{
    char buf[8192];
    int n = vsnprintf(buf, sizeof(buf), fmt, ap);
    size_t len;
    if (n < 0)
        return 0;
    len = (size_t)n < sizeof(buf) ? (size_t)n : sizeof(buf) - 1;
    if (pfn == NULL)
        return n;
    if (pfn(arg, buf, len) == NULL)
        return (int)len;
    return (int)len;
}

