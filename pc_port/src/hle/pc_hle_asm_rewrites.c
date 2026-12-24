/* BFN host C rewrites for retail hand-written ASM routines which have no
 * matched C translation unit.  Only symbols present in the BFN symbol map are
 * included; IJIM-specific closure routines are deliberately not inherited. */
#include "pc_hle.h"
#include "pc_guestmem.h"

#include <math.h>
#include <stdint.h>
#include <string.h>

/* BFN's pager head is a data word in the main text segment. */
__asm__(".globl g_tlb_pager_lru_head\n\t.set g_tlb_pager_lru_head, 0x40000454\n");

/* Some merged retail callers keep heap returns in signed 32-bit locals.
 * LP64 then sign-extends a KSEG0 guest VA before passing it to these host
 * memory routines.  Canonical userspace pointers never have a 0xffffffff
 * upper half, so recover only that unambiguous sign-extended form. */
static inline void *pc_host_ptr_u32(const void *p)
{
#if UINTPTR_MAX > UINT32_MAX
    uintptr_t v = (uintptr_t)p;
    if ((v & 0xFFFFFFFF00000000ULL) == 0xFFFFFFFF00000000ULL)
        return (void *)(uintptr_t)(uint32_t)v;
#endif
    return (void *)p;
}

void c_memcpy(void *dst, const void *src, int32_t n)
{
    if (n > 0)
        memcpy(pc_host_ptr_u32(dst), pc_host_ptr_u32(src), (size_t)n);
}

void mem_zero_dcache(void *dst, int32_t n)
{
    if (n > 0)
        memset(pc_host_ptr_u32(dst), 0, (size_t)n);
}

/* 3x4 matrix multiply, with all inputs read before the output is written so
 * the retail alias cases (out == a or out == b) remain valid. */
void math_scalar_util_3(const float *a, const float *b, float *out)
{
    float tmp[12];
    int r, c;
    for (r = 0; r < 3; r++) {
        for (c = 0; c < 3; c++)
            tmp[r * 3 + c] = a[r * 3 + 0] * b[c] + a[r * 3 + 1] * b[3 + c] +
                             a[r * 3 + 2] * b[6 + c];
        tmp[9 + r] = a[r * 3 + 0] * b[9] + a[r * 3 + 1] * b[10] +
                     a[r * 3 + 2] * b[11] + a[9 + r];
    }
    memcpy(out, tmp, sizeof(tmp));
}

void math_scalar_util_4(const float *a, const float *v, float *out)
{
    float tmp[3];
    int r;
    for (r = 0; r < 3; r++)
        tmp[r] = a[r * 3 + 0] * v[0] + a[r * 3 + 1] * v[1] +
                 a[r * 3 + 2] * v[2] + a[9 + r];
    memcpy(out, tmp, sizeof(tmp));
}

void math_scalar_util_5(const float *a, const float *v, float *out)
{
    float tmp[3];
    int r;
    for (r = 0; r < 3; r++)
        tmp[r] = a[r * 3 + 0] * v[0] + a[r * 3 + 1] * v[1] +
                 a[r * 3 + 2] * v[2];
    memcpy(out, tmp, sizeof(tmp));
}

void mtx_inverse_3x3(float *out, const float *in)
{
    float a00 = in[0], a01 = in[1], a02 = in[2];
    float a10 = in[3], a11 = in[4], a12 = in[5];
    float a20 = in[6], a21 = in[7], a22 = in[8];
    float tx = in[9], ty = in[10], tz = in[11];
    float c00 = a11 * a22 - a21 * a12;
    float d_a = a10 * a21 - a20 * a11;
    float d_b = a20 * a12 - a10 * a22;
    float det = a00 * c00 + a01 * d_b + a02 * d_a;
    float s = 1.0f / det;
    float tmp[12];

    tmp[0] = c00 * s;
    tmp[1] = (a21 * a02 - a01 * a22) * s;
    tmp[2] = (a01 * a12 - a11 * a02) * s;
    tmp[3] = d_b * s;
    tmp[4] = (a00 * a22 - a20 * a02) * s;
    tmp[5] = (a10 * a02 - a00 * a12) * s;
    tmp[6] = d_a * s;
    tmp[7] = (a20 * a01 - a00 * a21) * s;
    tmp[8] = (a00 * a11 - a10 * a01) * s;
    tmp[9] = -(tx * tmp[0] + ty * tmp[1] + tz * tmp[2]);
    tmp[10] = -(tx * tmp[3] + ty * tmp[4] + tz * tmp[5]);
    tmp[11] = -(tx * tmp[6] + ty * tmp[7] + tz * tmp[8]);
    memcpy(out, tmp, sizeof(tmp));
}

/* COP0/TLB maintenance has no host-side guest-visible effect in the mirror
 * model; the host VM owns translation. */
void entry_point_init_pass(void)
{
}

static uint32_t bfn_pack_convert(float f, uint32_t exp_add)
{
    uint32_t bits;
    float g;
    memcpy(&bits, &f, 4);
    bits += exp_add;
    memcpy(&g, &bits, 4);
    /* The retail sequence uses cvt.w.s (round-to-nearest-even). */
    return (uint32_t)(int32_t)lrintf(g);
}

void rsp_matrix_pack(void *dst, const float *src)
{
    uint32_t w[16];
    int j;
    for (j = 0; j < 4; j++) {
        uint32_t exp_add = (j < 3) ? 0x08000000u : 0x0C000000u;
        uint32_t c0 = bfn_pack_convert(src[j], exp_add);
        uint32_t c1 = bfn_pack_convert(src[j + 4], exp_add);
        uint32_t c2 = bfn_pack_convert(src[j + 8], exp_add);
        uint32_t c3 = bfn_pack_convert(src[j + 12], exp_add);
        w[2 * j + 0] = (((c0 >> 16) & 0xFFFFu) << 16) | ((c1 >> 16) & 0xFFFFu);
        w[2 * j + 1] = (((c2 >> 16) & 0xFFFFu) << 16) | ((c3 >> 16) & 0xFFFFu);
        w[8 + 2 * j + 0] = ((c0 & 0xFFFFu) << 16) | (c1 & 0xFFFFu);
        w[8 + 2 * j + 1] = ((c2 & 0xFFFFu) << 16) | (c3 & 0xFFFFu);
    }
    memcpy(dst, w, sizeof(w));
}
