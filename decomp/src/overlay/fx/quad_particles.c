/* Merged Pure-C TU: overlay/fx/quad_particles (2 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_engine_structs.h"
#include "bfn_funcs.h"

typedef struct {
    s16 lo;
    s16 hi;
} Pair16;

extern void heap_free(void *);
extern F5ColorRGBA g_quad_particle_palettes[];
extern Pair16 g_quad_particle_size_ramp[];

extern F5ColorRGBA *res_load_by_name(const char *, s32);

void quad_particle_lerp_color(F5ColorRGBA *dst, F5ColorRGBA *src, f32 t) {
    s32 idx = (s32)t;
    s32 frac = (s32)((t - (f32)idx) * 256.0f);

    if (frac == 0) {
        dst->r = src[idx].r;
        dst->g = src[idx].g;
        dst->b = src[idx].b;
        dst->a = src[idx + 0x80].r;
    } else {
        dst->r = src[idx].r + (((src[idx + 1].r - src[idx].r) * frac) >> 8);
        dst->g = src[idx].g + (((src[idx + 1].g - src[idx].g) * frac) >> 8);
        dst->b = src[idx].b + (((src[idx + 1].b - src[idx].b) * frac) >> 8);
        dst->a = src[idx + 0x80].r + (((src[idx + 0x81].r - src[idx + 0x80].r) * frac) >> 8);
    }
}

void quad_particle_palettes_init(void) {
    F5ColorRGBA *buf;
    s32 i;
    s32 j;

    buf = res_load_by_name("genrc/qupa_pal", 0);
    for (i = 0; i < 8; i++) {
        f32 t = 0.0f;
        for (j = 0; j < 64; j++) {
            quad_particle_lerp_color(&g_quad_particle_palettes[i * 64 + j], &buf[i * 16], t);
            t += 15.0f / 63.0f;
        }
    }
    heap_free(buf);
    for (i = 0; i < 64; i++) {
        g_quad_particle_size_ramp[i].hi = 127 + i * 2;
        g_quad_particle_size_ramp[i].lo = 127 + i * 2;
        g_quad_particle_size_ramp[i + 64].hi = 255 - i * 2;
        g_quad_particle_size_ramp[i + 64].lo = 255 - i * 2;
    }
}
