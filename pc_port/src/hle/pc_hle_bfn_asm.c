/* BFN retail ASM routines needed by the native source-level port.
 *
 * These bodies are host C transliterations of the hand-written MIPS routines
 * which have no matched C translation unit.  Guest addresses are accessed
 * through the sparse mirror; no retail instruction bytes are embedded here.
 */
#include "pc_guestmem.h"

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static inline uint32_t bfn_u32(const void *p)
{
    uint32_t v;
    memcpy(&v, p, sizeof(v));
    return v;
}

static inline void bfn_put_u32(void *p, uint32_t v)
{
    memcpy(p, &v, sizeof(v));
}

static inline float bfn_f32(const void *p, size_t off)
{
    float v;
    memcpy(&v, (const uint8_t *)p + off, sizeof(v));
    return v;
}

static inline void bfn_put_f32(void *p, size_t off, float v)
{
    memcpy((uint8_t *)p + off, &v, sizeof(v));
}

static inline int16_t bfn_s16(const void *p)
{
    int16_t v;
    memcpy(&v, p, sizeof(v));
    return v;
}

static inline void bfn_put_s16(void *p, int16_t v)
{
    memcpy(p, &v, sizeof(v));
}

/* Retail 0x40023d10 uses the C calling convention vec3_cross(out, a, b).
 * The first argument is the destination; the cross product is computed from
 * the second and third arguments before any destination store. */
void vec3_cross(float *out, const float *a, const float *b)
{
    float x = a[1] * b[2] - a[2] * b[1];
    float y = a[2] * b[0] - a[0] * b[2];
    float z = a[0] * b[1] - a[1] * b[0];
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

void quat_multiply(const float *a, const float *b, float *out)
{
    float a0 = a[0], a1 = a[1], a2 = a[2], a3 = a[3];
    float b0 = b[0], b1 = b[1], b2 = b[2], b3 = b[3];
    float x = ((a0 * b0 - b1 * a1) - b2 * a2) - b3 * a3;
    float y = (a2 * b3 - a3 * b2) + a0 * b1 + b0 * a1;
    float z = (a3 * b1 - a1 * b3) + a0 * b2 + b0 * a2;
    float w = (a1 * b2 - a2 * b1) + a0 * b3 + b0 * a3;
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}

float vec3_length_overlay(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

/* Apply the RCP SP_STATUS write-one-to-clear/set bit pairs.  The read-side
 * HALT/BROKE/DMA/SIG bits are not the same bit positions as the write-side
 * commands, so a plain register assignment incorrectly clears HALT and all
 * signal state (notably sp_status_set(0x28) in the DP daemon). */
uint32_t pc_sp_status_apply(uint32_t cur, uint32_t value)
{
    static const uint32_t ops[][3] = {
        {0x000001u, 0x0001u, 0}, {0x000002u, 0x0001u, 1},
        {0x000004u, 0x0002u, 0}, {0x000008u, 0x0008u, 0},
        {0x000010u, 0x0010u, 1}, {0x000020u, 0x0020u, 0},
        {0x000040u, 0x0020u, 1}, {0x000080u, 0x0040u, 0},
        {0x000100u, 0x0040u, 1}, {0x000200u, 0x0080u, 0},
        {0x000400u, 0x0080u, 1}, {0x000800u, 0x0100u, 0},
        {0x001000u, 0x0100u, 1}, {0x002000u, 0x0200u, 0},
        {0x004000u, 0x0200u, 1}, {0x008000u, 0x0400u, 0},
        {0x010000u, 0x0400u, 1}, {0x020000u, 0x0800u, 0},
        {0x040000u, 0x0800u, 1}, {0x080000u, 0x1000u, 0},
        {0x100000u, 0x1000u, 1}, {0x200000u, 0x2000u, 0},
        {0x400000u, 0x2000u, 1}, {0x800000u, 0x4000u, 0},
        {0x1000000u, 0x4000u, 1}, {0x2000000u, 0x8000u, 0},
        {0x4000000u, 0x8000u, 1}
    };
    for (size_t i = 0; i < sizeof(ops) / sizeof(ops[0]); i++) {
        if (value & ops[i][0]) {
            if (ops[i][2]) cur |= ops[i][1];
            else cur &= ~ops[i][1];
        }
    }
    return cur;
}

void sp_status_set(uint32_t value)
{
    volatile uint32_t *status = (volatile uint32_t *)pc_guest_ptr(0xA4040010u);
    uint32_t cur = pc_sp_status_apply(*status, value);
    /* SP DMA is serviced synchronously by the host, so no busy/full bit may
     * remain latched in the mirror. */
    cur &= ~0x001Cu;
    *status = cur;
}

uint32_t read_and_clear_rsp_dmem_word_5bc(void)
{
    volatile uint32_t *p = (volatile uint32_t *)pc_guest_ptr(0xA40005BCu);
    uint32_t v = *p;
    *p = 0;
    return v;
}

/* RLE used by world_pvs_cache_fetch.  Negative control bytes encode a
 * literal run (control + 129 bytes); nonnegative bytes encode a zero run
 * (control + 3 bytes).  Cache instructions are no-ops on the coherent host
 * mirror and do not change the resulting byte stream. */
void pvs_cache_rle_decode(const uint8_t *src, uint8_t *dst, const uint8_t *end)
{
    while (dst != end) {
        int8_t control = (int8_t)*src++;
        if (control >= 0) {
            int count = (int)control + 3;
            while (count-- > 0)
                *dst++ = 0;
        } else {
            int count = (int)control + 129;
            while (count-- > 0)
                *dst++ = *src++;
        }
    }
}

/* Ray/sphere test shared by the two retail entry points.  The sphere is
 * center xyz followed by radius; origin and direction are xyz vectors. */
static int bfn_ray_sphere_hit(const float *sphere, const float *origin,
                              const float *direction)
{
    float dx = direction[0], dy = direction[1], dz = direction[2];
    float d2 = dx * dx + dy * dy + dz * dz;
    float rx, ry, rz, proj, dist2, radius, disc, len, root;
    if (d2 <= 0.0f)
        return 0;
    rx = sphere[0] - origin[0];
    ry = sphere[1] - origin[1];
    rz = sphere[2] - origin[2];
    proj = dx * rx + dy * ry + dz * rz;
    dist2 = rx * rx + ry * ry + rz * rz;
    radius = sphere[3];
    if (proj < 0.0f && dist2 > radius)
        return 0;
    disc = radius - dist2 + (proj * proj) / d2;
    if (disc <= 0.0f)
        return 0;
    len = sqrtf(d2);
    root = sqrtf(disc);
    return (proj / len - root) <= len;
}

int ray_sphere_intersect(const float *sphere, const float *origin,
                         const float *direction)
{
    return bfn_ray_sphere_hit(sphere, origin, direction);
}

/* Transform a model's local bounds into the retail 16-byte bounds record.
 * The model pointer is a 32-bit guest VA in the first word of the instance. */
void *hob_inst_get_bounds(void *instance)
{
    uint8_t *inst = (uint8_t *)instance;
    uint8_t index = inst[0x0D];
    void *out;
    uint8_t *model;
    float m58, m5c, m60, m54;
    float x, y, z, radius;
    uint16_t flags;
    float ax, ay, az;
    int16_t cursor;

    if (index != 0)
        return (void *)(uintptr_t)(0x4005E508u + (uint32_t)index * 16u);

    cursor = bfn_s16(pc_guest_ptr(0x4005ED98u));
    if (cursor >= 0) {
        index = *(uint8_t *)pc_guest_ptr(0x4005ED18u + (uint32_t)cursor);
        bfn_put_s16(pc_guest_ptr(0x4005ED98u), (int16_t)(cursor - 1));
        inst[0x0D] = index;
        out = (void *)(uintptr_t)(0x4005E508u + (uint32_t)index * 16u);
    } else {
        out = (void *)(uintptr_t)0x4005EDB0u;
    }

    model = pc_guest_ptr(bfn_u32(inst));
    m58 = bfn_f32(model, 0x58);
    m5c = bfn_f32(model, 0x5C);
    m60 = bfn_f32(model, 0x60);
    x = bfn_f32(inst, 0x24) * m58 + bfn_f32(inst, 0x28) * m5c +
        bfn_f32(inst, 0x2C) * m60 + bfn_f32(inst, 0x48);
    y = bfn_f32(inst, 0x30) * m58 + bfn_f32(inst, 0x34) * m5c +
        bfn_f32(inst, 0x38) * m60 + bfn_f32(inst, 0x4C);
    z = bfn_f32(inst, 0x3C) * m58 + bfn_f32(inst, 0x40) * m5c +
        bfn_f32(inst, 0x44) * m60 + bfn_f32(inst, 0x50);
    bfn_put_f32(out, 0, x);
    bfn_put_f32(out, 4, y);
    bfn_put_f32(out, 8, z);

    memcpy(&flags, inst + 8, sizeof(flags));
    m54 = bfn_f32(model, 0x54);
    if (flags & 0x40u)
        m54 *= 4.0f;
    ax = bfn_f32(inst, 0x24);
    ay = bfn_f32(inst, 0x30);
    az = bfn_f32(inst, 0x3C);
    radius = m54 * (ax * ax + ay * ay + az * az);
    bfn_put_f32(out, 12, radius);
    return out;
}

/* The second argument is an unused legacy bounds-data argument in the MIPS
 * body.  a2 is the ray origin and a3 is its direction. */
void *hob_inst_ray_sphere_test(void *instance, void *unused_bounds_data,
                               const float *origin, const float *direction)
{
    void *bounds;
    (void)unused_bounds_data;
    bounds = hob_inst_get_bounds(instance);
    if (bfn_ray_sphere_hit((const float *)bounds, origin, direction))
        return bounds;
    return NULL;
}
