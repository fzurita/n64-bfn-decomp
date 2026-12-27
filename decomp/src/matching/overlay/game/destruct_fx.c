/* Merged Pure-C TU: overlay/game/destruct_fx (6 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"

typedef struct {
    Vec3f v;
    u8 pad[0x40 - 0xC];
} Vec3f64;
typedef struct {
    Vec3f pos;
    f32 fwd_x;
    f32 fwd_y;
    f32 fwd_z;
    f32 up_x;
    f32 up_y;
    f32 up_z;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    u8 pad[0x40 - 0x30];
} Pose64;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    u8 pad1C[0xC];
    Vec3f size;
    u8 pad34[0x6C - 0x34];
    s32 explo_enable;
    f32 explo_size;
    s32 ion_enable;
    f32 ion_size;
    f32 ion_duration;
    s32 cluster_enable;
    f32 cluster_size;
    s32 cluster_min;
    s32 cluster_max;
    s32 shock_enable;
    s32 shock_ground;
    s32 shock_type;
    f32 shock_inner;
    f32 shock_speed;
    s32 debris_enable;
    s32 debris_min;
    s32 debris_max;
    f32 debris_size_min;
    f32 debris_size_max;
    f32 debris_speed;
} DestructExploCfg;
typedef struct {
    u8 bytes[4];
} RgbaBytes;
typedef struct {
    f32 m[16];
} Mat4x4;
typedef struct {
    RgbaBytes color;
    f32 scale;
    f32 grow_rate;
    f32 gravity;
    F5_PTR_CELL(Vec3f) pos;
    s32 attach_id;
    F5_PTR_CELL(Vec3f) vel;
} DebrisSmokeInit;
typedef struct DebrisSmokeData {
    f32 scale_x;
    f32 scale_y;
    RgbaBytes color;
    u16 tex_id;
    u16 draw_flags;
    s16 sx;
    s16 sy;
    s16 sz;
    u8 pad16[0x28 - 0x16];
    F5_PTR_CELL(void) render_next;
    Vec3f pos;
    f32 age;
    f32 alpha;
    f32 grow_rate;
    f32 gravity;
    Vec3f vel;
    Vec3f offset;
    Vec3f local_pos;
    s32 attach_id;
} DebrisSmokeData;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(DebrisSmokeData) data;
    u8 pad8[0x14 - 8];
    s32 id;
} DebrisSmokeActor;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(Vec3f) cam_pos;
    u8 pad8[0xC8 - 8];
    union {
        F5_PTR_CELL(DebrisSmokeData) head;
        s16 alias_s16;
    } uC8;
} DebrisSmokeRenderCtx;
typedef struct {
    RgbaBytes color;
    f32 scale;
    f32 grow_rate;
    f32 gravity;
    F5_PTR_CELL(Vec3f) pos;
    s32 attach_id;
    F5_PTR_CELL(void) vel;
    u8 pad[0x40 - 0x1C];
} DebrisSmokeSpawnArg;
typedef struct {
    u8 pad0[0x38];
    s32 actor_id;
} DestructLevelObj;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    u8 pad1C[0x28 - 0x1C];
    f32 size_x;
    f32 size_y;
    f32 size_z;
    u8 pad34[0x6C - 0x34];
    s32 link_idx;
    u8 pad70[0x74 - 0x70];
    s32 spark_enable;
    f32 spark_size;
    f32 spark_count;
    f32 spark_a;
    f32 spark_b;
    s32 chunk_enable;
    f32 chunk_size;
    f32 chunk_count;
    f32 chunk_a;
    f32 chunk_b;
    s32 burn_enable;
    f32 burn_size;
    f32 burn_b;
    f32 burn_a;
    s32 dust_enable;
    f32 dust_w_scale;
    f32 dust_h_scale;
    f32 dust_life;
    s32 smoke_enable;
    f32 smoke_size;
    s32 smoke_r;
    s32 smoke_g;
    s32 smoke_b;
    s32 smoke_a;
    s32 splash_enable;
    f32 splash_speed;
} DestructDebrisCfg;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(DestructDebrisCfg) cfg;
} DestructDebrisData;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} Vec3i;
typedef struct {
    u8 pad0[0x10];
    Vec3i pos;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    Vec3f size;
    u8 pad34[0x68 - 0x34];
    f32 delay;
} DebrisTriggerSpawn;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(DebrisTriggerSpawn) spawn;
    f32 timer;
    Vec3i pose;
    u8 pad18[0x30 - 0x18];
    Vec3f size;
} DebrisTriggerData;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(DebrisTriggerData) data;
    F5_PTR_CELL(void) pose_ptr;
    u8 padC[0x14 - 0xC];
    s32 id;
} DebrisTriggerActor;
typedef struct {
    s32 src_id;
    s32 attacker_id;
    s16 dmg;
    u16 weapon_id;
    Vec3f impulse;
    F5_PTR_CELL(void) impact;
    s32 flags;
    u8 pad20[0x40 - 0x20];
} DestructHitMsg;
typedef struct {
    RgbaBytes color;
    f32 scale;
    f32 grow_rate;
    f32 gravity;
    F5_PTR_CELL(Vec3f) pos;
    s32 attach_id;
    F5_PTR_CELL(Vec3f) vel;
    u8 pad[0x40 - 0x1C];
} DebrisSmokeSpawnArgExt;
typedef struct {
    f32 x, y, z;
} DestructVec3;
typedef struct {
    F5_PTR_CELL(void) spawn;
    u8 pad4[4];
    f32 timer;
} ExploTriggerData;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(ExploTriggerData) data;
    u8 pad8[0x14 - 8];
    s32 id;
} ExploTriggerActor;
typedef struct {
    f32 dt;
    u8 pad4[0x68 - 4];
    f32 delay;
} ExploTriggerArg;
typedef struct {
    s32 src_id;
    s32 attacker_id;
    s16 dmg;
    u16 weapon_id;
    DestructVec3 impulse;
    F5_PTR_CELL(void) impact;
    s32 flags;
    u8 pad20[0x40 - 0x20];
} ExploTriggerHitMsg;

extern u8 g_current_level_id;
extern s32 k_space_explosion_sfx_ids[];
extern s32 g_actor_free_top;
extern u16 g_smoke_exp_texmat_id;
extern s32 g_entity_list_targetable;
extern u8 g_has_heightmap_terrain;
extern RgbaBytes g_dust_ramp_primary;

extern void sound_play_3d_weapon_sfx(Vec3f *, s32);
extern void explosion_spawn_bright(Vec3f *, f32, s32, f32, s32);
extern void ion_flash_spawn(Vec3f *, f32, f32, s32);
extern void shockwave_spawn(s32, Vec3f *, s32, s32, f32, f32, f32, f32);
extern void smoke_column_spawn_burst(Pose64 *, f32, Vec3f *, f32, void *, s32);
extern f32 fx_rand_float(void);
extern s32 fx_rand_int(void);
extern void fx_rand_unit_vec(Vec3f *);
extern void debris_chunks_spawn_random(Vec3f *, f32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32);
extern void pose_to_mtx34_scaled(Mat4x4 *, void *, f32);
extern void mtx_inverse_3x3(Mat4x4 *, Mat4x4 *);
extern void mtx34_transform_point(Mat4x4 *, Vec3f *, Vec3f *);
extern void actor_destroy(s32);
extern s32 hob_sphere_frustum_cull(void *, Vec3f *, f32);
extern DestructLevelObj *level_obj_get_by_index(u16);
extern void dust_cloud_emitter_spawn(Vec3f *, s32, f32, f32, f32, f32);
extern void smoke_trail_emitter_spawn(Vec3f *, s32, f32, f32, f32, f32);
extern void debris_trail_emitter_create(s32, Vec3f *, f32, f32, f32);
extern f32 ground_height_sample(f32, f32, s32);
extern void water_splash_spawn(Vec3f *, f32, f32, f32, f32, f32);
extern s32 actor_create(void *, void *, s32, s32);
extern void ground_dust_burst_spawn(Vec3f *, f32, f32);
extern void pose_set_euler(void *, f32, f32, f32);
extern void actor_send_msg(s32, s32, void *);
extern u32 coldtbl_record_bytes_total(void);

extern u32 actor_get_pose(u32);
extern u32 actor_list_add(u32, void *);

static inline f32 fmax2(f32 a, f32 b) {
    return (b < a) ? a : b;
}

#define MAX3(a, b, c) fmax2(fmax2((a), (b)), (c))
static inline void play_explosion_sfx(Vec3f *pos, s32 sfx) {
    if (g_current_level_id == LEVEL_DROID_CONTROL_SHIP) {
        sound_play_3d_weapon_sfx(pos, k_space_explosion_sfx_ids[fx_rand_int() & 3]);
    } else {
        sound_play_3d_weapon_sfx(pos, sfx);
    }
}

void destruct_fx_spawn_explosions(void *actor, F5_PTR_CELL(DestructExploCfg) *cfg_slot) {
    Vec3f64 burst_pos;
    Vec3f64 column_size;
    Pose64 pose;
    Vec3f *pos = &F5_PTR_GET(*cfg_slot, DestructExploCfg)->pos;
    f32 fx_size;
    f32 min_scale;

    if (F5_PTR_GET(*cfg_slot, DestructExploCfg)->explo_enable != 0) {
        f32 delay;
        s32 use_size_delay;
        fx_size = F5_PTR_GET(*cfg_slot, DestructExploCfg)->explo_size;
        delay = 0.0f;
        use_size_delay = 0;
        if (fx_size <= delay) {
            delay = fx_size;
            use_size_delay = 1;
            fx_size = MAX3(F5_PTR_GET(*cfg_slot, DestructExploCfg)->size.x, F5_PTR_GET(*cfg_slot, DestructExploCfg)->size.y, F5_PTR_GET(*cfg_slot, DestructExploCfg)->size.z) * 0.015f;
            delay = 0.0f;
            use_size_delay = 0;
            if (fx_size <= delay) {
                fx_size = 0.0001f;
            }
        }
        if (use_size_delay != 0) {
            delay = fx_size;
        }
        explosion_spawn_bright(pos, fx_size, 1, delay, -1);
        if (fx_size < 0.1f) {
            if (actor != NULL) {
                min_scale = 1.0f;
            }
        }
        play_explosion_sfx(pos, 0x1D);
    }

    if (F5_PTR_GET(*cfg_slot, DestructExploCfg)->ion_enable != 0) {
        ion_flash_spawn(pos, F5_PTR_GET(*cfg_slot, DestructExploCfg)->ion_size, F5_PTR_GET(*cfg_slot, DestructExploCfg)->ion_duration, 0);
        sound_play_3d_weapon_sfx(pos, 0x1F);
    }

    if (F5_PTR_GET(*cfg_slot, DestructExploCfg)->cluster_enable != 0) {
        DestructExploCfg *cfg = F5_PTR_GET(*cfg_slot, DestructExploCfg);
        f32 radius = MAX3(cfg->size.x, cfg->size.y, cfg->size.z);
        f32 cluster_size = cfg->cluster_size;
        f32 scale_factor = 0.2f;
        s32 max_count;
        s32 has_budget;
        s32 base_count;
        min_scale = cluster_size * scale_factor;
        fx_size = min_scale * 1.2f;
        max_count = cfg->cluster_max;
        has_budget = max_count + 10 < g_actor_free_top;
        base_count = cfg->cluster_min;
        if (has_budget) {
            s32 range = max_count - base_count;
            s32 i;
            s32 count;
            do {
                if (range <= 0) {
                    count = base_count;
                } else {
                    scale_factor = radius;
                    count = base_count + fx_rand_int() % range;
                }
            } while (0);
            for (i = 0; i < count; i++) {
                f32 offset_dist;
                f32 burst_scale;
                fx_rand_unit_vec(&burst_pos.v);
                offset_dist = 2.0f * (fx_rand_float() - 0.5f) * radius;
                burst_pos.v.x = burst_pos.v.x * offset_dist + pos->x;
                burst_pos.v.y = burst_pos.v.y * offset_dist + pos->y;
                burst_pos.v.z = burst_pos.v.z * offset_dist + pos->z;
                burst_scale = min_scale + fx_rand_float() * (fx_size - min_scale);
                explosion_spawn_bright(&burst_pos.v, burst_scale, i == 0, fx_rand_float() * 0.2f, -1);
            }
        }
        sound_play_3d_weapon_sfx(pos, 0x30);
    }

    if (F5_PTR_GET(*cfg_slot, DestructExploCfg)->shock_enable != 0) {
        DestructExploCfg *cfg = F5_PTR_GET(*cfg_slot, DestructExploCfg);
        s32 flags = cfg->shock_type;
        s32 shock_type = flags;
        if (flags == 2) {
            pose.pos = *pos;
            pose.up_x = 0.0f;
            pose.up_y = 1.0f;
            pose.up_z = 0.0f;
            pose.fwd_x = 0.0f;
            pose.fwd_y = 0.0f;
            pose.fwd_z = 1.0f;
            pose.vel_x = 0.0f;
            pose.vel_y = 0.0f;
            pose.vel_z = 0.0f;
            column_size.v.x = cfg->size.x * 1.5f;
            column_size.v.y = cfg->size.y * 1.5f;
            column_size.v.z = cfg->size.z * 1.5f;
            smoke_column_spawn_burst(&pose, cfg->shock_speed, &column_size.v, 3.0f, 0, 0xFFFF);
        } else {
            flags = 1;
            if (shock_type == 0) {
                flags = 2;
            }
            if (cfg->shock_ground != 0) {
                flags |= 0x8000;
            }
            fx_size = MAX3(cfg->size.x, cfg->size.y, cfg->size.z);
            min_scale = fx_size * cfg->shock_inner;
            shockwave_spawn(flags, pos, 0, 0, min_scale, fx_size, 1.0f, cfg->shock_speed);
        }
    }

    if (F5_PTR_GET(*cfg_slot, DestructExploCfg)->debris_enable != 0) {
        DestructExploCfg *cfg = F5_PTR_GET(*cfg_slot, DestructExploCfg);
        f32 radius = MAX3(cfg->size.x, cfg->size.y, cfg->size.z);
        min_scale = cfg->debris_size_min;
        fx_size = cfg->debris_size_max - min_scale;
        debris_chunks_spawn_random(pos, radius, cfg->debris_min, cfg->debris_max, 5.0f, 1.0f, min_scale, fx_size, 1.0f, 1.0f, cfg->debris_speed, cfg->debris_speed * 0.2f, 5, 0x32, 0xFFFF);
    }
}

static inline void vec3_zero(Vec3f *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

s32 actor_debris_smoke_handler(DebrisSmokeActor *actor_obj, u16 msg_id, void *event_data) {

    DebrisSmokeData *smoke = F5_PTR_GET(actor_obj->data, DebrisSmokeData);

    switch (msg_id) {
    case ACTOR_MSG_INIT: {
        DebrisSmokeInit *init = (DebrisSmokeInit *)event_data;
        f32 scale;
        smoke->draw_flags = 0x300;
        smoke->draw_flags |= fx_rand_int() & 0x1C00;
        smoke->color = init->color;
        smoke->alpha = (f32)init->color.bytes[3];
        smoke->tex_id = g_smoke_exp_texmat_id;
        scale = (fx_rand_float() + 2.5f) * init->scale;
        smoke->scale_y = scale;
        smoke->scale_x = scale;
        smoke->pos = *F5_PTR_GET(init->pos, Vec3f);
        smoke->age = 0.0f;
        smoke->grow_rate = init->grow_rate;
        smoke->attach_id = init->attach_id;
        smoke->gravity = init->gravity;
        if (F5_PTR_GET(init->vel, Vec3f) != NULL) {
            smoke->vel = *F5_PTR_GET(init->vel, Vec3f);
        } else {
            vec3_zero(&smoke->vel);
        }
        if (smoke->attach_id != INVALID_IDX_U16) {
            Mat4x4 actor_mtx;
            Mat4x4 inv_mtx;
#ifdef PC_PORT
            /* PC_PORT: Guard NULL attach pose on spawn (ACTOR_MSG_UPDATE already guards this). */
            void *attach_pose = actor_get_pose(smoke->attach_id);
            if (attach_pose != NULL) {
                pose_to_mtx34_scaled(&actor_mtx, attach_pose, 1.0f);
                mtx_inverse_3x3(&inv_mtx, &actor_mtx);
                mtx34_transform_point(&inv_mtx, &smoke->pos, &smoke->local_pos);
                vec3_zero(&smoke->offset);
            } else {
                smoke->attach_id = INVALID_IDX_U16;
            }
#else
            pose_to_mtx34_scaled(&actor_mtx, actor_get_pose(smoke->attach_id), 1.0f);
            mtx_inverse_3x3(&inv_mtx, &actor_mtx);
            mtx34_transform_point(&inv_mtx, &smoke->pos, &smoke->local_pos);
            vec3_zero(&smoke->offset);
#endif
        }
        actor_list_add(g_entity_list_targetable, actor_obj);
        return 1;
    }
    case ACTOR_MSG_FREE:
        return 1;
    case ACTOR_MSG_UPDATE: {
        f32 *dt = (f32 *)event_data;
        smoke->age += *dt;
        smoke->alpha -= *dt * 512.0f;
        smoke->scale_x += smoke->grow_rate * *dt;
        smoke->scale_y += smoke->grow_rate * *dt;
        smoke->pos.y -= smoke->gravity * *dt;
        if (smoke->alpha > 0.0f) {
            smoke->color.bytes[3] = (u8)(u32)smoke->alpha;
        } else {
kill:
            actor_destroy(actor_obj->id);
            return 1;
        }
        if (smoke->attach_id != INVALID_IDX_U16) {
            void *attach_pose = actor_get_pose(smoke->attach_id);
            if (attach_pose == NULL) {
                goto kill;
            }
            {
                Mat4x4 actor_mtx;
                pose_to_mtx34_scaled(&actor_mtx, attach_pose, 1.0f);
                mtx34_transform_point(&actor_mtx, &smoke->local_pos, &smoke->pos);
                smoke->vel.y -= smoke->gravity * *dt;
                smoke->offset.x += smoke->vel.x * *dt;
                smoke->offset.y += smoke->vel.y * *dt;
                smoke->offset.z += smoke->vel.z * *dt;
                smoke->pos.x += smoke->offset.x;
                smoke->pos.y += smoke->offset.y;
                smoke->pos.z += smoke->offset.z;
            }
        }
        return 1;
    }
    case ACTOR_MSG_DRAW:
        if (hob_sphere_frustum_cull(event_data, &smoke->pos, 1.0f) != 0) {
            DebrisSmokeRenderCtx *render_ctx = (DebrisSmokeRenderCtx *)event_data;
            Vec3f *cam_pos = F5_PTR_GET(render_ctx->cam_pos, Vec3f);
            smoke->sx = (s16)(s32)((smoke->pos.x - cam_pos->x) * 16.0f);
            smoke->sy = (s16)(s32)((smoke->pos.y - cam_pos->y) * 16.0f);
            smoke->sz = (s16)(s32)((smoke->pos.z - cam_pos->z) * 16.0f);
            F5_PTR_SET(smoke->render_next, void, F5_PTR_GET(render_ctx->uC8.head, void));
            F5_PTR_SET(render_ctx->uC8.head, void, smoke);
        }
        return 1;
    }
    return 1;
}

#undef MAX3
#define MAX3(d, out)                                                  \
    do {                                                              \
        f32 _m = ((d)->size_y < (d)->size_x) ? (d)->size_x : (d)->size_y; \
        f32 _z = (d)->size_z;                                          \
        (out) = (_z < _m) ? _m : _z;                                  \
    } while (0)
static inline void debris_smoke_set_defaults(DebrisSmokeSpawnArg *arg) {
    arg->gravity = 15.0f;
    arg->grow_rate = 0.2f;
    arg->attach_id = 0xFFFF;
}

void destruct_fx_spawn_debris(void *actor, DestructDebrisData *state) {

    Vec3f spawn_pos;
    RgbaBytes smoke_color;
    DebrisSmokeSpawnArg smoke_arg;
    Vec3f *attach_pose;
    s32 attach_id;

    spawn_pos = F5_PTR_GET(state->cfg, DestructDebrisCfg)->pos;
    attach_id = 0xFFFF;
    if (F5_PTR_GET(state->cfg, DestructDebrisCfg)->link_idx != INVALID_IDX_U16) {
        DestructLevelObj *level_obj = level_obj_get_by_index((u16)F5_PTR_GET(state->cfg, DestructDebrisCfg)->link_idx);
        if (level_obj != NULL) {
            attach_id = level_obj->actor_id;
        }
    }
    if (attach_id != INVALID_IDX_U16) {
        attach_pose = actor_get_pose(attach_id);
        if (attach_pose != NULL) {
            spawn_pos = *attach_pose;
        }
    }
    if (F5_PTR_GET(state->cfg, DestructDebrisCfg)->spark_enable != 0) {
        DestructDebrisCfg *cfg = F5_PTR_GET(state->cfg, DestructDebrisCfg);
        f32 fx_size = cfg->spark_size;
        if (fx_size <= 0.0f) {
            MAX3(cfg, fx_size);
        }
        dust_cloud_emitter_spawn(&spawn_pos, attach_id, F5_PTR_GET(state->cfg, DestructDebrisCfg)->spark_count, fx_size, F5_PTR_GET(state->cfg, DestructDebrisCfg)->spark_a, F5_PTR_GET(state->cfg, DestructDebrisCfg)->spark_b);
    }
    if (F5_PTR_GET(state->cfg, DestructDebrisCfg)->chunk_enable != 0) {
        DestructDebrisCfg *cfg = F5_PTR_GET(state->cfg, DestructDebrisCfg);
        f32 fx_size = cfg->chunk_size;
        if (fx_size <= 0.0f) {
            MAX3(cfg, fx_size);
        }
        smoke_trail_emitter_spawn(&spawn_pos, attach_id, F5_PTR_GET(state->cfg, DestructDebrisCfg)->chunk_count, fx_size, F5_PTR_GET(state->cfg, DestructDebrisCfg)->chunk_a, F5_PTR_GET(state->cfg, DestructDebrisCfg)->chunk_b);
    }
    if (F5_PTR_GET(state->cfg, DestructDebrisCfg)->burn_enable != 0 && attach_pose != NULL) {
        DestructDebrisCfg *cfg = F5_PTR_GET(state->cfg, DestructDebrisCfg);
        f32 fx_size = cfg->burn_size;
        if (fx_size <= 0.0f) {
            MAX3(cfg, fx_size);
        }
        debris_trail_emitter_create(attach_id, attach_pose, F5_PTR_GET(state->cfg, DestructDebrisCfg)->burn_a, F5_PTR_GET(state->cfg, DestructDebrisCfg)->burn_b, fx_size);
    }
    if (F5_PTR_GET(state->cfg, DestructDebrisCfg)->dust_enable != 0 && g_has_heightmap_terrain != 0) {
        DestructDebrisCfg *cfg;
        f32 horiz_radius;
        f32 splash_width;
        f32 vert_height;
        f32 splash_height;
        spawn_pos.y = ground_height_sample(spawn_pos.x, spawn_pos.z, 1);
        cfg = F5_PTR_GET(state->cfg, DestructDebrisCfg);
        horiz_radius = (cfg->size_z < cfg->size_x) ? cfg->size_x : cfg->size_z;
        horiz_radius *= 0.008f;
        splash_width = horiz_radius * cfg->dust_w_scale;
        if (splash_width <= 0.0001f) {
            splash_width = 0.0001f;
        }
        vert_height = cfg->size_y * 0.5f;
        if (vert_height < 0.0001f) {
            vert_height = 0.0001f;
        }
        splash_height = vert_height * cfg->dust_h_scale;
        if (splash_height < 0.0001f) {
            splash_height = 0.0001f;
        }
        water_splash_spawn(&spawn_pos, splash_width, horiz_radius, splash_height, vert_height, cfg->dust_life);
    }
    if (F5_PTR_GET(state->cfg, DestructDebrisCfg)->smoke_enable != 0) {
        f32 fx_size;
        if (F5_PTR_GET(state->cfg, DestructDebrisCfg)->smoke_r != -1 && F5_PTR_GET(state->cfg, DestructDebrisCfg)->smoke_g != -1 && F5_PTR_GET(state->cfg, DestructDebrisCfg)->smoke_b != -1 && F5_PTR_GET(state->cfg, DestructDebrisCfg)->smoke_a != -1) {
            smoke_color.bytes[0] = (u8)F5_PTR_GET(state->cfg, DestructDebrisCfg)->smoke_r;
            smoke_color.bytes[1] = (u8)F5_PTR_GET(state->cfg, DestructDebrisCfg)->smoke_g;
            smoke_color.bytes[2] = (u8)F5_PTR_GET(state->cfg, DestructDebrisCfg)->smoke_b;
            smoke_color.bytes[3] = (u8)F5_PTR_GET(state->cfg, DestructDebrisCfg)->smoke_a;
        } else {
            smoke_color = g_dust_ramp_primary;
        }
        fx_size = F5_PTR_GET(state->cfg, DestructDebrisCfg)->smoke_size;
        if (fx_size <= 0.0f) {
            MAX3(F5_PTR_GET(state->cfg, DestructDebrisCfg), fx_size);
        }
        F5_PTR_SET(smoke_arg.pos, Vec3f, &spawn_pos);
        fx_size *= 0.002f;
        smoke_arg.scale = fx_size;
        smoke_arg.color = smoke_color;
        debris_smoke_set_defaults(&smoke_arg);
        F5_PTR_SET(smoke_arg.vel, void, NULL);
        actor_create(&actor_debris_smoke_handler, &smoke_arg, 1, 0xA);
    }
    if (F5_PTR_GET(state->cfg, DestructDebrisCfg)->splash_enable != 0) {
        DestructDebrisCfg *cfg = F5_PTR_GET(state->cfg, DestructDebrisCfg);
        f32 burst_speed = cfg->splash_speed;
        f32 size_x, size_z, burst_radius;
        if (burst_speed <= 0.0001f) {
            burst_speed = 0.0001f;
        }
        size_z = cfg->size_z;
        do {
            size_x = cfg->size_x;
        } while (0);
        burst_radius = (size_z < size_x) ? size_x : size_z;
        burst_radius *= 0.008f;
        if (burst_radius <= 0.00001f) {
            burst_radius = 0.00001f;
        }
        ground_dust_burst_spawn(&spawn_pos, burst_radius, burst_speed);
    }
}

static inline void vec3_set(Vec3f *dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

s32 actor_debris_trigger_handler(DebrisTriggerActor *actor_obj, u16 msg_id, void *event_data) {

    DebrisTriggerData *trigger = F5_PTR_GET(actor_obj->data, DebrisTriggerData);

    switch (msg_id) {
    case ACTOR_MSG_INIT: {
        DebrisTriggerSpawn *spawn_cfg = (DebrisTriggerSpawn *) event_data;
        F5_PTR_SET(trigger->spawn, DebrisTriggerSpawn, spawn_cfg);
        trigger->timer = spawn_cfg->delay;
        trigger->pose = spawn_cfg->pos;
        pose_set_euler(&trigger->pose, spawn_cfg->rot_x, spawn_cfg->rot_y, spawn_cfg->rot_z);
        F5_PTR_SET(actor_obj->pose_ptr, void, &trigger->pose);
        vec3_set(&trigger->size, F5_PTR_GET(trigger->spawn, DebrisTriggerSpawn)->size.x, F5_PTR_GET(trigger->spawn, DebrisTriggerSpawn)->size.y, F5_PTR_GET(trigger->spawn, DebrisTriggerSpawn)->size.z);
        actor_list_add(g_entity_list_targetable, actor_obj);
        return 1;
    }

    case ACTOR_MSG_UPDATE:
        if (trigger->timer >= 0.0f) {
            trigger->timer -= *((f32 *) event_data);
            if (trigger->timer <= 0.0f) {
                DestructHitMsg msg;
                F5_PTR_SET(msg.impact, void, NULL);
                msg.impulse.z = 0.0f;
                msg.impulse.y = 0.0f;
                msg.impulse.x = 0.0f;
                msg.src_id = 0xFFFF;
                msg.weapon_id = 0xFFFF;
                msg.attacker_id = 0xFFFF;
                msg.flags = -1;
                msg.dmg = 6;
                actor_send_msg(actor_obj->id, ACTOR_MSG_DAMAGE, &msg);
                return 1;
            }
        }
        return 1;

    case ACTOR_MSG_DAMAGE:
        if ((g_actor_free_top >= 0x15) && (coldtbl_record_bytes_total() > 0xA000U)) {
            destruct_fx_spawn_debris(actor_obj, trigger);
        }
        actor_destroy(actor_obj->id);
        return 1;

    case ACTOR_MSG_FREE:
    case ACTOR_MSG_DRAW:
        break;

    default:
        return 0;
    }

    return 1;
}

void debris_smoke_spawn(Vec3f *pos, f32 scale, RgbaBytes *color, f32 gravity, f32 grow_rate, s32 attach_id, Vec3f *vel) {
    DebrisSmokeSpawnArgExt spawn_arg;

    F5_PTR_SET(spawn_arg.pos, Vec3f, pos);
    spawn_arg.scale = scale;
    spawn_arg.color = *color;
    spawn_arg.gravity = gravity;
    spawn_arg.grow_rate = grow_rate;
    spawn_arg.attach_id = attach_id;
    F5_PTR_SET(spawn_arg.vel, Vec3f, vel);
    actor_create(&actor_debris_smoke_handler, &spawn_arg, 1, 0xA);
}

s32 actor_explo_trigger_handler(ExploTriggerActor *actor_obj, u16 msg_id, ExploTriggerArg *event_data) {

    ExploTriggerData *trigger = F5_PTR_GET(actor_obj->data, ExploTriggerData);

    switch (msg_id) {
    case ACTOR_MSG_INIT:
        F5_PTR_SET(trigger->spawn, void, event_data);
        trigger->timer = event_data->delay;
        actor_list_add(g_entity_list_targetable, actor_obj);
        return 1;
    case ACTOR_MSG_UPDATE:
        if (trigger->timer >= 0.0f) {
            trigger->timer -= event_data->dt;
            if (trigger->timer <= 0.0f) {
                ExploTriggerHitMsg msg;
                F5_PTR_SET(msg.impact, void, NULL);
                msg.impulse.z = 0.0f;
                msg.impulse.y = 0.0f;
                msg.impulse.x = 0.0f;
                msg.src_id = 0xFFFF;
                msg.weapon_id = 0xFFFF;
                msg.attacker_id = 0xFFFF;
                msg.flags = -1;
                msg.dmg = 6;
                actor_send_msg(actor_obj->id, ACTOR_MSG_DAMAGE, &msg);
            }
        }
        return 1;
    case ACTOR_MSG_DAMAGE:
        if (g_actor_free_top >= 0x15 && coldtbl_record_bytes_total() > 0xA000U) {
            destruct_fx_spawn_explosions(actor_obj, trigger);
        }
        actor_destroy(actor_obj->id);
        return 1;
    case ACTOR_MSG_FREE:
    case ACTOR_MSG_DRAW:
        break;
    default:
        return 0;
    }
    return 1;
}
