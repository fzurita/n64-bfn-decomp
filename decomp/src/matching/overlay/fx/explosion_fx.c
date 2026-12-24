/* Merged Pure-C TU: overlay/fx/explosion_fx (3 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

#define EXPL_RAND_BYTE_MASK 0xFF

typedef enum ExplosionStyle {
    EXPL_STYLE_SMALL      = 0,
    EXPL_STYLE_FLAT_SHOCK = 1,
    EXPL_STYLE_DUAL_SHOCK = 2,
    EXPL_STYLE_COLUMN     = 3
} ExplosionStyle;

typedef struct {
    Vec3f v;
    u8 pad[0x34];
} PaddedVec3f;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad[0x3C];
} PaddedColor;
typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ f32 fwd_x;
    /* 0x10 */ f32 fwd_y;
    /* 0x14 */ f32 fwd_z;
    /* 0x18 */ f32 up_x;
    /* 0x1C */ f32 up_y;
    /* 0x20 */ f32 up_z;
    /* 0x24 */ union {
        f32 f;
        s32 i;
    } vel_x;
    /* 0x28 */ f32 vel_y;
    /* 0x2C */ f32 vel_z;
    /* 0x30 */ u8 pad30[0x10];
} ExplosionPuffSpec;
typedef struct {
    Vec3f pos;
    Vec3f dir;
} ExplCameraView;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BurstVec3;
typedef struct {
    BurstVec3 pos;
    s32 fwd_x;
    s32 fwd_y;
    f32 fwd_z;
    s32 up_x;
    f32 up_y;
    s32 up_z;
    s32 vel_x;
    s32 vel_y;
    s32 vel_z;
} ExplBurstSpec;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} DelayedBurstVec3;
typedef struct {
    DelayedBurstVec3 pos;
    s32 fwd_x;
    s32 fwd_y;
    f32 fwd_z;
    union {
        f32 f;
        s32 i;
    } up_x;
    f32 up_y;
    s32 up_z;
    s32 vel_x;
    s32 vel_y;
    s32 vel_z;
} DelayedBurstSpec;

extern u8 g_is_indoor_sector_level;

extern ExplCameraView *camera_get_active(s32);
extern void smoke_puff_spawn(void *, f32, void *, f32);
extern void debris_chunk_spawn(Vec3f *, Vec3f *, f32, f32, f32, u16);
extern void random_cone_dir(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern s32 shockwave_spawn(s32, Vec3f *, Vec3f *, s32, f32, f32, f32, f32);
extern s32 shockwave_spawn_flat(Vec3f *, Vec3f *, s32, f32, f32);
extern f32 fx_rand_float(void);

extern void explosion_spawn(void *, f32, s32, f32, s32);
extern s16 fx_rand_int(void);

static __inline__ f32 fmax_f(f32 a, f32 b) {
    return (a > b) ? a : b;
}

static __inline__ f32 init_part_spec(ExplosionPuffSpec *p) {
    p->up_x = 0.0f;
    p->up_y = 1.0f;
    p->up_z = 0.0f;
    p->fwd_x = 0.0f;
    p->fwd_y = 0.0f;
    p->fwd_z = -1.0f;
    p->vel_x.i = 0;
    return p->vel_x.f;
}

static __inline__ void spawn_puff_loop(Vec3f *origin, u32 count, f32 spread, f32 rand_size, f32 base_size, f32 delay_step, s32 sfx_id) {

    ExplosionPuffSpec spec;
    u32 i;
    f32 half_spread;
    f32 delay;

    delay = init_part_spec(&spec);
    half_spread = spread * 0.5f;
    spec.vel_y = 0.0f;
    spec.vel_z = 0.0f;
    for (i = 0; i < count; i++, delay += delay_step) {
        f32 size_jitter = (rand_size * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK)) * FX_INV_256;
        f32 puff_size;
        f32 diam;
        do {
            puff_size = base_size + size_jitter;
            diam = 2.0f * half_spread;
            spec.pos.x = origin->x + (half_spread - ((diam * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK)) * FX_INV_256));
            do {
                do {
                spec.pos.y = origin->y + (half_spread - ((diam * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK)) * FX_INV_256));
                } while (0);
            } while (0);
        } while (0);
        puff_size *= 0.5f;
        spec.pos.z = origin->z + (half_spread - ((diam * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK)) * FX_INV_256));
        explosion_spawn(&spec, puff_size, i == 0, delay, sfx_id);
    }
}

static __inline__ void spawn_puff_loop_indoor(Vec3f *origin, u32 count, f32 spread, f32 rand_size, f32 base_size, f32 delay_step, s32 sfx_id) {

    ExplosionPuffSpec spec;
    u32 i;
    f32 half_spread;
    f32 delay;

    delay = init_part_spec(&spec);
    half_spread = spread * 0.5f;
    spec.vel_y = 0.0f;
    spec.vel_z = 0.0f;
    for (i = 0; i < count; i++, delay += delay_step) {
        f32 size_jitter = (rand_size * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK)) * FX_INV_256;
        f32 puff_size;
        f32 diam;
        do {
            puff_size = base_size + size_jitter;
            diam = 2.0f * half_spread;
            spec.pos.x = origin->x + (half_spread - ((diam * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK)) * FX_INV_256));
            do {
                do {
                spec.pos.y = origin->y + (half_spread - ((diam * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK)) * FX_INV_256));
                } while (0);
            } while (0);
            puff_size *= 0.5f;
        } while (0);
        spec.pos.z = origin->z + (half_spread - ((diam * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK)) * FX_INV_256));
        explosion_spawn(&spec, puff_size, i == 0, delay, sfx_id);
    }
}

void explosion_spawn_cluster_debris(Vec3f *origin, f32 radius, u8 style, u16 debris_tex_id, s32 skip_cull, s32 heavy_debris) {

    PaddedVec3f puff_pos;
    PaddedColor smoke_color;
    PaddedVec3f smoke_pos;

    if (style == EXPL_STYLE_COLUMN) {
        u32 count = (u32)(radius + 1.0f + (f32)(fx_rand_int() & 3));
        f32 scale = fmax_f(radius / 6.0f, 1.0f);
        f32 y_step;
        u32 i;
        f32 delay;
        f32 delay_step;

        if (scale > 3.0f) {
            scale = 3.0f;
        }
        scale *= 0.1f;
        puff_pos.v.y = origin->y + radius;
        delay_step = 0.5f / (f32)count;
        y_step = radius / (f32)count;
        delay = 0.0f;
        for (i = 0; i < count; i++, delay += delay_step) {
            f32 puff_size = scale + (scale * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK) * FX_INV_256);
            s32 is_even;
            puff_pos.v.x = origin->x;
            puff_size *= 0.3f;
            puff_pos.v.y -= radius / (f32)count;
            puff_pos.v.z = origin->z;
            is_even = ((i ^ 1) & 1);
            if (is_even) {
                explosion_spawn(&puff_pos, puff_size, i == 0, delay, -1);
            }
            if ((i >= (count >> 1)) && is_even) {
                smoke_color.a = 0xFF;
                smoke_color.b = 0;
                smoke_color.g = 0;
                smoke_color.r = 0;
                smoke_pos.v = puff_pos.v;
                smoke_pos.v.y -= y_step * 4.0f;
                smoke_puff_spawn(&smoke_pos, puff_size * 0.3f, &smoke_color, delay + 1.0f);
            }
        }
    } else if (radius <= 1.0f || style == EXPL_STYLE_SMALL) {
        spawn_puff_loop(origin, (fx_rand_int() & 3) + 2, radius, 0.1f, 0.1f, 0.1f, -1);
    } else {
        f32 dist_factor;
        {
            s32 style_shockwave = EXPL_STYLE_DUAL_SHOCK;
            if (style == EXPL_STYLE_FLAT_SHOCK) {
                goto L_style_flat_shock;
            }
            if (style == EXPL_STYLE_SMALL) {
                goto L_style_dense_puff;
            }
            if (style == style_shockwave) {
                goto L_style_dual_shock;
            }
            goto L_style_default;
        L_style_dense_puff:
            spawn_puff_loop(origin, 10, radius, 0.1f, 0.05f, 0.1f, -1);
            goto L_style_done;
        L_style_flat_shock:
            shockwave_spawn_flat(origin, NULL, 0, (f32)((f64)radius * 1.25), 1.0f);
            spawn_puff_loop(origin, 10, radius, 0.1f, 0.05f, 0.1f, -1);
            goto L_style_done;
        L_style_dual_shock:
            shockwave_spawn(2, origin, NULL, 0, 0.0f, radius, 1.0f, 1.0f);
            shockwave_spawn(1, origin, NULL, 0, 0.0f, radius * 1.25f, 1.0f, 1.0f);
            goto L_style_done;
        L_style_default:
            if (g_is_indoor_sector_level != 0) {
                spawn_puff_loop_indoor(origin, (fx_rand_int() & 3) + 2, radius, 0.05f, 0.05f, 0.1f, -1);
            } else {
                spawn_puff_loop(origin, (fx_rand_int() & 3) + 2, radius, 0.1f, 0.1f, 0.1f, -1);
            }
        L_style_done:;
        }
        dist_factor = 1.0f;
        if (camera_get_active(0) != NULL && skip_cull == 0) {
            PaddedVec3f cam_delta;
            ExplCameraView *cam;
            s32 is_zero;
            cam_delta.v = *origin;
            cam = camera_get_active(0);
            cam_delta.v.x -= cam->pos.x;
            cam_delta.v.y -= cam->pos.y;
            cam_delta.v.z -= cam->pos.z;
            is_zero = 0;
            if (fabsf(cam_delta.v.x) < 0.00001f && fabsf(cam_delta.v.y) < 0.00001f && fabsf(cam_delta.v.z) < 0.00001f) {
                is_zero = 1;
            }
            if (!is_zero) {
                dist_factor = 1.0f - (sqrtf(cam_delta.v.x * cam_delta.v.x + cam_delta.v.y * cam_delta.v.y + cam_delta.v.z * cam_delta.v.z) / 400.0f);
                if (dist_factor <= 0.0f) {
                    return;
                }
                {
                    Vec3f *cam_dir = &camera_get_active(0)->dir;
                    if (cam_delta.v.x * cam_dir->x + cam_delta.v.y * cam_dir->y + cam_delta.v.z * cam_dir->z > 0.0f) {
                        return;
                    }
                }
            }
        }
        {
            PaddedVec3f debris_pos;
            PaddedVec3f debris_vel;
            f32 half_radius = radius * 0.5f;
            u32 base_count;
            u32 total_count;
            u32 i;
            if (heavy_debris != 0) {
                base_count = (u32)(half_radius + 4.0f);
            } else {
                base_count = (u32)(half_radius + 2.0f);
            }
            base_count += (fx_rand_int() & 3);
            total_count = (u32)((f32)base_count * dist_factor);
            if (total_count > (u32)(heavy_debris ? 12 : 8)) {
                total_count = heavy_debris ? 12 : 8;
            }
            for (i = 0; i < total_count; i++) {
                f32 spin_speed, chunk_scale, lifetime;
                random_cone_dir(&debris_pos.v, &debris_vel.v, (f32)(s32)(radius * 0.5f), 45, 0, 0);
                debris_pos.v.x += origin->x;
                debris_pos.v.y += origin->y;
                debris_pos.v.z += origin->z;
                vec3_scale_random_range(&debris_vel.v, 8.0f, 12.0f);
                spin_speed = fabsf(2.0f * (fx_rand_float() - 0.5f) * 5.0f) + 15.0f;
                chunk_scale = fabsf(2.0f * (fx_rand_float() - 0.5f) * 0.3f) + 0.5f;
                lifetime = fabsf(2.0f * (fx_rand_float() - 0.5f) * 0.2f) + 0.7f;
                debris_chunk_spawn(&debris_pos.v, &debris_vel.v, spin_speed, chunk_scale, lifetime, debris_tex_id);
            }
        }
    }
}

void explosion_spawn_burst(BurstVec3 *origin, u32 count, f32 spread, f32 rand_scale, f32 base_scale) {

    ExplBurstSpec spec;
    u32 i;

    spec.up_x = 0;
    i = 0;
    spec.up_z = 0;
    spec.fwd_x = 0;
    spec.fwd_y = 0;
    spec.vel_x = 0;
    spec.vel_y = 0;
    spec.vel_z = 0;
    spec.up_y = 1.0f;
    spec.fwd_z = -1.0f;
    if (count != 0) {
        do {
            f32 scale = base_scale + ((rand_scale * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK)) * FX_INV_256);
            spec.pos.x = origin->x + (spread - (((2.0f * spread) * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK)) * FX_INV_256));
            spec.pos.y = origin->y + (spread - (((2.0f * spread) * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK)) * FX_INV_256));
            scale *= 0.5f;
            spec.pos.z = origin->z + (spread - (((2.0f * spread) * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK)) * FX_INV_256));
            explosion_spawn(&spec, scale, i == 0, 0.0f, -1);
            i++;
        } while (i < count);
    }
}

void explosion_spawn_delayed_burst(DelayedBurstVec3 *origin, u32 count, f32 spread, f32 rand_scale, f32 base_scale, f32 delay_step, s32 sfx_id) {

    DelayedBurstSpec spec;
    f32 delay;
    u32 i;

    spec.up_x.i = 0;
    delay = spec.up_x.f;
    i = 0;
    spec.up_z = 0;
    spec.fwd_x = 0;
    spec.fwd_y = 0;
    spec.vel_x = 0;
    spec.vel_y = 0;
    spec.vel_z = 0;
    spec.up_y = 1.0f;
    spec.fwd_z = -1.0f;
    if (count != 0) {
        do {
            f32 scale = base_scale + ((rand_scale * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK)) * FX_INV_256);
            spec.pos.x = origin->x + (spread - (((2.0f * spread) * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK)) * FX_INV_256));
            spec.pos.y = origin->y + (spread - (((2.0f * spread) * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK)) * FX_INV_256));
            scale *= 0.5f;
            spec.pos.z = origin->z + (spread - (((2.0f * spread) * (f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK)) * FX_INV_256));
            explosion_spawn(&spec, scale, i == 0, delay, sfx_id);
            i++;
            delay += delay_step;
        } while (i < count);
    }
}
