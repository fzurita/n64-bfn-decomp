/* Merged Pure-C TU: overlay/fx/weapons_missile (4 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

#define MISSILE_RAY_QUERY_ALL       0xFF
#define MISSILE_WPN_TYPE_MASK       0x1F
#define MISSILE_WPN_FLAG_WORLD_HIT  0x20
#define MISSILE_WPN_FLAG_STATIC_HIT 0x80
#define MISSILE_WPN_HIT_FLAGS_MASK  0x00E0
#define MISSILE_WPN_HIT_CLEAR_MASK  0xFF1F

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;
typedef struct {
    u32 model;
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad34[0x1F];
    u8 terrain_avoid;
    u8 pad54[4];
    f32 speed;
    f32 accel;
    f32 steer_timer;
    f32 steer_interval;
    f32 turn_rate;
    f32 max_speed;
    u8 pad70[8];
    f32 warn_timer;
    u8 pad7C[4];
    u8 targeting_player;
    u8 has_emitter;
    u8 pad82[2];
    u8 emitter[4];
} MissileGuidance;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} ClusterBasis;
typedef struct {
    u8 pad0[0x4];
    ClusterBasis basis;
    u8 pad28[0x1C];
    s32 owner;
    u8 pad48[0x10];
    f32 speed;
    u8 pad5C[0x6F];
    u8 homing;
} ClusterMissile;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    f32 minDist;
    f32 maxDist;
    f32 cone_bias;
    F5_PTR_CELL(u8) types;
    s32 ignore_id;
    s8 require_los;
    s32 targets[36];
} ClusterTargetQuery;
typedef struct {
    s16 cmd;
    u16 pad2;
    s32 target;
    s32 steer_interval;
    f32 lifetime;
    f32 max_speed;
    f32 turn_rate;
    s8 terrain_avoid;
} ClusterSubMsg;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f dir;
} ClusterSpawnBasis;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} MissileVecPad;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} MissileMotion;
typedef struct {
    MissileMotion m;
    u8 pad[0x10];
} MissileMotionPad;
typedef struct {
    u16 type;       /* 0x00 */
    u16 pad2;
    Vec3f pos;      /* 0x04 */
    u8 pad10[0x1C];
    u16 sector;     /* 0x2C */
    u8 pad2E[0x12];
} MissileHitInfo;
typedef struct {
    s32 obj_id;     /* 0x00 */
    s32 owner_id;   /* 0x04 */
    s16 weap;       /* 0x08 */
    u16 dmg;        /* 0x0A */
    Vec3f vel;      /* 0x0C */
    F5_PTR_CELL(MissileHitInfo) hit; /* 0x18 */
    s32 impact_part;      /* 0x1C */
    u8 pad20[0x20];
} MissileDmgMsg;
typedef struct {
    u8 pad0[0x54];
    f32 radius_sq;  /* 0x54 */
} MeshData;
typedef struct {
    F5_PTR_CELL(MeshData) mesh; /* 0x00 */
    F5_PTR_CELL(void) lod_dists;     /* 0x04 */
    u8 pad8[6];
    u16 vis_id;     /* 0x0E */
    u8 pad10[0x14];
    u8 basis[0x24]; /* 0x24 */
} ModelInst;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(void) data;      /* 0x04 */
    F5_PTR_CELL(Vec3f) pos_ptr;  /* 0x08 */
    F5_PTR_CELL(ModelInst) model;/* 0x0C */
    u8 pad10[4];
    s32 obj_id;      /* 0x14 */
} Obj;
typedef struct {
    F5_PTR_CELL(ModelInst) model; /* 0x00 */
    Vec3f pos;        /* 0x04 */
    Vec3f fwd;        /* 0x10 */
    Vec3f up;         /* 0x1C */
    Vec3f vel;        /* 0x28 */
    Vec3f scale;      /* 0x34 */
    f32 age;          /* 0x40 */
    s32 owner_id;     /* 0x44 */
    u16 dmg;          /* 0x48 */
    u16 weap;         /* 0x4A */
    s32 target_id;    /* 0x4C */
    u8 homing_active; /* 0x50 */
    u8 homing_armed;  /* 0x51 */
    u8 exploded;      /* 0x52 */
    u8 terrain_avoid;         /* 0x53 */
    f32 lifetime;     /* 0x54 */
    f32 speed;        /* 0x58 */
    f32 accel;        /* 0x5C */
    f32 steer_timer;        /* 0x60 */
    f32 steer_interval;        /* 0x64 */
    f32 turn_rate;    /* 0x68 */
    f32 max_speed;    /* 0x6C */
    f32 arm_delay;    /* 0x70 */
    f32 blast_rad;    /* 0x74 */
    f32 warn_timer;        /* 0x78 */
    s32 trail_id;     /* 0x7C */
    u8 targeting_player;         /* 0x80 */
    u8 has_emitter;   /* 0x81 */
    u8 pad82[2];
    u8 emitter[0x44]; /* 0x84 */
    u8 snd_slot;      /* 0xC8 */
    u8 is_cluster;         /* 0xC9 */
    u8 is_submunition;         /* 0xCA */
    u8 force_split;         /* 0xCB */
} Missile;
typedef struct {
    Vec3f scale;      /* 0x00 */
    F5_PTR_CELL(MissileMotion) motion; /* 0x0C */
    f32 speed;        /* 0x10 */
    s32 model_idx;    /* 0x14 */
    s32 owner_id;     /* 0x18 */
    u16 pad1C;        /* 0x1C */
    u16 dmg;          /* 0x1E */
} MissileInit;
typedef struct {
    s16 cmd;          /* 0x00 */
    s16 pad2;
    s32 target_id;    /* 0x04 */
    f32 steer_interval;         /* 0x08 */
    f32 lifetime;     /* 0x0C */
    f32 max_speed;    /* 0x10 */
    f32 turn_rate;    /* 0x14 */
    u8 terrain_avoid;         /* 0x18 */
    u8 pad19[3];
    f32 value;        /* 0x1C */
} MissileCmd;
typedef struct {
    u8 pad0[0x1B8];
    s32 player_ids[2];
} MissilePlayerMgr;
typedef struct {
    u8 pad0[0x2C];
    s32 player_proj_list;
    s32 enemy_proj_list;
    u8 pad34[0x10];
    s32 target_list;
} MissileEntityLists;
typedef struct {
    u8 pad0[0xC];
    s32 shots_hit;
} MissileMissionStats;
typedef struct {
    u8 pad[0x44];
} SoundEmitter;

extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern s32 k_cluster_submissile_scale;
extern MissileEntityLists g_entity_type_lists;
extern MissileMissionStats g_mission_outcome;
extern Vec3f g_listener_pos;
extern MissilePlayerMgr g_player_craft_mgr;
extern s32 k_weapon_model_names[];
extern s32 k_missile_lod_dists;
extern u32 g_particle_palettes;
extern SoundEmitter g_missile_snd_emitters[];
extern u8 g_missile_snd_free_count;
extern u8 g_missile_snd_free_slots[];

extern f32 vec3_length(Vec3f *);
extern void sndRemoveEmitter(void *);
extern void sound_play_3d_weapon_sfx(Vec3f *, s32);
extern void sound_emitter_start_actor(void *, Vec3f *, Vec3f *, s32);
extern void vec3_normalize_copy(Vec3f *, Vec3f *);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern f32 vec3_normalize(Vec3f *);
extern f32 terrain_get_height_raw(f32, f32, s32);
extern s32 spatial_cone_query_entities(ClusterTargetQuery *);
extern void c_memcpy(void *, void *, s32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern void quat_multiply(Quat *, Quat *, Quat *);
extern s32 weapon_fire_projectile(s32, s32, ClusterSpawnBasis *, void *, s32, f32, f32);
extern void *heap_alloc(s32, s32);
extern ModelInst *hob_inst_create(s32, s32);
extern void hob_inst_destroy(ModelInst *);
extern s32 hob_inst_submit_visible(void *, ModelInst *, s32, f32, s32);
extern Vec3f *hob_inst_get_bounds(ModelInst *);
extern void actor_list_add(s32, Obj *);
extern void actor_destroy(s32);
extern Obj *actor_get_entry(s32);
extern void pose_to_mtx34_vec_scale(void *, Vec3f *, Vec3f *);
extern void sound_emitter_update_actor(void *, Vec3f *, Vec3f *, s32);
extern void static_obj_apply_hit_from_coll(MissileDmgMsg *);
extern f32 world_get_ground_height(Vec3f *, u16, s32);
extern s32 projectile_raycast_world_and_actors(u16, MissileMotion *, f32, s32, s32, s32, s32 *, s32, MissileHitInfo *);
extern void weapon_apply_splash_damage(Vec3f *, f32, u16, s32, s32, s32);
extern void explosion_spawn(Vec3f *, f32, s32, f32, s32);
extern void debris_chunk_spawn(Vec3f *, Vec3f *, f32, f32, f32, u16);
extern void random_rotated_scaled_vec(Vec3f *, Vec3f *, s32, f32, f32);
extern void shockwave_spawn(s32, Vec3f *, Vec3f *, void *, f32, f32, f32, f32);
extern s32 ribbon_trail_spawn(s32, f32, s32, Vec3f *, void *, u8, u8);
extern f32 fx_rand_float(void);

extern s32 actor_send_msg(u32, s32, s32);

static inline f32 step_inv(f32 pos, f32 vel, f32 dt) {
    f32 step = dt * 30.0f;
    if (vel != 0.0f) {
        return pos + (1.0f / vel) * 4.0f * step;
    }
    return pos + step * 0.0f;
}

void missile_update_guidance(MissileGuidance *missile, Vec3f *target_pos, Vec3f *out_step, f32 dt) {
    Vec3f diff;
    Vec3f dir;
    Vec3f axis;
    Quat q1;
    Vec3f pred;
    Quat q2;
    Vec3f horiz;
    Vec3f up_vec;
    Vec3f axis2;

    missile->steer_timer -= dt;
    if (missile->steer_timer <= 0.0f) {
        missile->steer_timer = missile->steer_interval;
        diff.x = target_pos->x - missile->pos.x;
        diff.y = target_pos->y - missile->pos.y;
        diff.z = target_pos->z - missile->pos.z;

        if (missile->targeting_player != 0) {
            f32 dist = vec3_length(&diff);
            missile->warn_timer -= dt;
            if (dist > 6.0f) {
                if (missile->warn_timer <= 0.0f) {
                    if (missile->has_emitter == 1) {
                        missile->has_emitter = 0;
                        sndRemoveEmitter(missile->emitter);
                    }
                    missile->warn_timer = dist / 25.0f;
                    sound_play_3d_weapon_sfx(&missile->pos, 0x40);
                }
            } else {
                missile->warn_timer = 0.0f;
                if (missile->has_emitter == 0) {
                    missile->has_emitter = 1;
                    sound_emitter_start_actor(missile->emitter, &missile->pos, &missile->vel, 0xD);
                }
            }
        }

        if (vec3_length(&diff) < 4.0f) {
            missile->terrain_avoid = 0;
        }

        vec3_normalize_copy(&dir, &diff);
        vec3_cross(&axis, &missile->fwd, &dir);
        if (vec3_length(&axis) > 0.00001f) {
            f32 max_ang = missile->turn_rate * 30.0f * dt;
            f32 ang = math_acos_via_asin_complement(three_component_dot_product(&dir, &missile->fwd)) * RAD2DEG_F;
            if (ang > max_ang) {
                ang = max_ang;
            } else if (ang < -max_ang) {
                ang = -max_ang;
            }
            drive_trig_pair_step(&q1, &axis, ang);
            quat_rotate_vector(&q1, &missile->fwd, &dir);
            missile->fwd = dir;
            quat_rotate_vector(&q1, &missile->up, &dir);
            missile->up = dir;
            vec3_normalize(&missile->fwd);
            vec3_normalize(&missile->up);
        }

        if (missile->terrain_avoid == 1) {
            pred.x = step_inv(missile->pos.x, missile->vel.x, dt);
            pred.y = step_inv(missile->pos.y, missile->vel.y, dt);
            pred.z = step_inv(missile->pos.z, missile->vel.z, dt);

            if (terrain_get_height_raw(pred.x, pred.z, 0) - missile->pos.y < 0.1f) {
                f32 turn;
                horiz.y = 0.0f;
                up_vec.x = 0.0f;
                up_vec.z = 0.0f;
                horiz.z = missile->fwd.z;
                up_vec.y = 1.0f;
                turn = (missile->turn_rate + 2.0f) * missile->speed * (dt * 30.0f);
                horiz.x = missile->fwd.x;
                vec3_normalize(&horiz);
                vec3_cross(&axis2, &up_vec, &horiz);
                if (vec3_length(&axis2) > 0.000001f) {
                    if (turn < 0.0f) {
                        drive_trig_pair_step(&q2, &axis2, (turn < -15.0f) ? -15.0f : turn);
                        quat_rotate_vector(&q2, &missile->fwd, &dir);
                        missile->fwd = dir;
                        quat_rotate_vector(&q2, &missile->up, &dir);
                        missile->up = dir;
                        vec3_normalize(&missile->fwd);
                        vec3_normalize(&missile->up);
                    } else if (turn > 0.0f) {
                        drive_trig_pair_step(&q2, &axis2, (turn > 15.0f) ? 15.0f : turn);
                        quat_rotate_vector(&q2, &missile->fwd, &dir);
                        missile->fwd = dir;
                        quat_rotate_vector(&q2, &missile->up, &dir);
                        missile->up = dir;
                        vec3_normalize(&missile->fwd);
                        vec3_normalize(&missile->up);
                    }
                }
            }
        }
    }

    missile->accel += (g_is_indoor_sector_level == 0 && g_has_heightmap_terrain == 0) ? 60.0f : 12.0f;
    missile->speed += missile->accel;
    if (missile->speed > missile->max_speed) {
        missile->speed = missile->max_speed;
    }

    missile->vel.x = missile->fwd.x * missile->speed;
    missile->vel.y = missile->fwd.y * missile->speed;
    missile->vel.z = missile->fwd.z * missile->speed;

    *out_step = missile->vel;
    out_step->x *= dt;
    out_step->y *= dt;
    out_step->z *= dt;
}

static inline s32 cluster_find_targets(ClusterBasis *b, s32 *outTargets) {
    u8 types[4] = { 1, 2, 3, INVALID_IDX_U8 };
    ClusterTargetQuery search;
    s32 count;

    search.pos.x = b->pos.x;
    search.pos.y = b->pos.y;
    search.pos.z = b->pos.z;
    search.fwd = b->fwd;
    search.minDist = 35.0f;
    search.maxDist = 400.0f;
    search.cone_bias = 0.0f;
    search.ignore_id = INVALID_IDX_U16;
    F5_PTR_SET(search.types, u8, types);
    search.require_los = 1;
    count = spatial_cone_query_entities(&search);
    if (count > 0) {
        s32 *src = search.targets;
        while (count < 7) {
            {
                u32 p0 = (u32)src ^ 3U;
                if ((p0 << 1) & 1U) {
                    search.ignore_id = (s32)((u32)src ^ p0);
                }
            }
            search.targets[count] = *src++;
            count++;
        }
    }
    c_memcpy(outTargets, search.targets, 7 * sizeof(s32));
    return count;
}

s32 missile_split_cluster_warheads(ClusterMissile *weapon) {

    s32 targets[7];

    if (weapon->homing == 0 || cluster_find_targets(&weapon->basis, targets) == 0) {
        weapon->homing = 0;
    }
    {
        s32 i;
        ClusterSubMsg msg;
        Quat q0;
        Quat q1;
        Quat q2;
        Vec3f side;
        ClusterSpawnBasis sp;

        msg.steer_interval = 0;
        msg.lifetime = 15.0f;
        msg.max_speed = 150.0f;
        msg.turn_rate = 7.5f;
        msg.terrain_avoid = g_has_heightmap_terrain != 0;
        sp.pos = weapon->basis.pos;
        for (i = 0; i < 7; i++) {
            s32 id;
            if (i == 0) {
                sp.fwd = weapon->basis.fwd;
                sp.up = weapon->basis.up;
                sp.dir = weapon->basis.fwd;
                vec3_cross(&side, &weapon->basis.up, &weapon->basis.fwd);
                quat_from_unit_axis_angle(&q0, &side, 6.25f);
            } else {
                quat_from_unit_axis_angle(&q1, &weapon->basis.fwd, (f32)i * 60.0f);
                quat_multiply(&q1, &q0, &q2);
                quat_rotate_vector(&q2, &weapon->basis.fwd, &sp.fwd);
                quat_rotate_vector(&q2, &weapon->basis.up, &sp.up);
                sp.dir = sp.fwd;
            }
            {
                u32 p0 = (u32)i ^ 3U;
                if ((p0 << 1) & 1U) {
                    weapon->owner = (s32)((u32)&q0 ^ p0);
                }
            }
            do {
                id = weapon_fire_projectile(PROJ_CONCUSSION_MISSILE, weapon->owner, &sp, &k_cluster_submissile_scale, 0, weapon->speed, 1.0f);
                if (weapon->homing != 0) {
                    msg.cmd = PROJ_CMD_SET_HOMING;
                    msg.target = targets[i];
                    actor_send_msg(id, ACTOR_MSG_CUSTOM_CMD, &msg);
                }
                msg.cmd = PROJ_CMD_MARK_SUBMUNITION;
                actor_send_msg(id, ACTOR_MSG_CUSTOM_CMD, &msg);
            } while (0);
        }
    }
    return 1;
}

static inline s32 is_player_id(MissilePlayerMgr *g, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (id == g->player_ids[i]) {
            return 1;
        }
    }
    return 0;
}

static inline void vec3_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->y = y;
    v->x = x;
    v->z = z;
}

static inline void vec3_add_eq(Vec3f *a, Vec3f *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void vec3_sub_eq(Vec3f *a, Vec3f *b) {
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

static inline void vec3_scale(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void vec3_madd(Vec3f *dst, f32 s, Vec3f *v) {
    dst->x += s * v->x;
    dst->y += s * v->y;
    dst->z += s * v->z;
}

static inline void vec3_neg(Vec3f *dst, Vec3f *src) {
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
}

static inline f32 rand_spread(f32 spread, f32 base) {
    f32 r = fx_rand_float() - 0.5f;
    r *= 2.0f;
    r *= spread;
    r = fabsf(r);
    return r + base;
}

s32 missile_actor_handler(Obj *actor_obj, u16 msg_id, void *event_data) {

    MissileVecPad trail_offset;
    MissileHitInfo spawn_hit;
    MissileMotionPad spawn_ray;
    MissileVecPad backoff_vec;
    MissileDmgMsg spawn_dmg_msg;
    MissileVecPad step_delta;
    MissileHitInfo move_hit;
    MissileMotionPad target_motion;
    MissileDmgMsg impact_dmg_msg;
    MissileVecPad impact_offset;
    MissileVecPad zero_vec;
    MissileVecPad debris_vel;
    MissileVecPad debris_dir;
    s32 spawn_hit_actor_id;
    s32 move_hit_actor_id;
    Missile *m = (Missile *)F5_PTR_GET(actor_obj->data, void);

    switch (msg_id) {
    case ACTOR_MSG_INIT: {
        MissileInit *init = (MissileInit *)event_data;
        Missile *init_state;
        MissileMotion *src;
        ModelInst *model;
        f32 dist;
        u32 trail_tex;

        init_state = (Missile *)heap_alloc(sizeof(Missile), 0);
        F5_PTR_SET(actor_obj->data, void, init_state);
        m = init_state;
        model = hob_inst_create(k_weapon_model_names[init->model_idx], 0);
        F5_PTR_SET(m->model, ModelInst, model);
        F5_PTR_SET(model->lod_dists, void, &k_missile_lod_dists);
        F5_PTR_SET(actor_obj->pos_ptr, Vec3f, &m->pos);
        F5_PTR_SET(actor_obj->model, ModelInst, model);

        src = F5_PTR_GET(init->motion, MissileMotion);
        m->scale = init->scale;
        m->fwd = src->fwd;
        m->up = src->up;
        m->vel.x = src->fwd.x * init->speed;
        m->vel.y = src->fwd.y * init->speed;
        m->vel.z = src->fwd.z * init->speed;

        dist = sqrtf(F5_PTR_GET(model->mesh, MeshData)->radius_sq) * m->scale.z;
        m->pos.x = src->pos.x + src->fwd.x * dist + m->vel.x / 60.0f;
        m->pos.y = src->pos.y + src->fwd.y * dist + m->vel.y / 60.0f;
        m->pos.z = src->pos.z + src->fwd.z * dist + m->vel.z / 60.0f;
        m->speed = vec3_length(&m->vel);
        m->accel = 0.0f;
        m->dmg = init->dmg;
        m->owner_id = init->owner_id;
        m->age = 10000.0f;
        m->arm_delay = 0.2f;
        {
            u16 weap = init->model_idx;
            m->homing_armed = 0;
            m->homing_active = 0;
            m->target_id = INVALID_IDX_U16;
            m->exploded = 0;
            m->steer_timer = 0.0f;
            m->steer_interval = 0.0f;
            m->blast_rad = 0.0f;
            m->weap = weap;
        }
        m->terrain_avoid = (g_has_heightmap_terrain != 0);
        if ((s16)m->weap == PROJ_ION_TORPEDO) {
            m->lifetime = 0.2f;
            m->is_cluster = 1;
        } else {
            m->is_cluster = 0;
            m->lifetime = 3.0f;
        }
        m = NULL;

        init_state->is_submunition = 0;
        init_state->force_split = 0;
        init_state->turn_rate = 5.0f;
        init_state->max_speed = (g_is_indoor_sector_level == 0 && g_has_heightmap_terrain == 0) ? 1200.0f : 300.0f;
        init_state->targeting_player = 0;
        init_state->warn_timer = 0.0f;
        init_state->snd_slot = INVALID_IDX_U8;
        init_state->has_emitter = 0;

        if (g_is_indoor_sector_level != 0 || (is_player_id(&g_player_craft_mgr, init->owner_id) && g_has_heightmap_terrain != 0)) {
            Obj *owner = actor_get_entry(init->owner_id);
            Vec3f *owner_pos;
#ifdef PC_PORT
            /* PC_PORT: Cluster sub-missiles spawn 0.2s after launch; if the shooter died in the
             * meantime or lacks a pose/model, owner/pos/model is NULL (N64 ignored VA 0). */
            if (owner != NULL && F5_PTR_GET(owner->pos_ptr, Vec3f) != NULL && F5_PTR_GET(owner->model, ModelInst) != NULL) {
#endif

            spawn_ray.m = *(MissileMotion *)&init_state->pos;
            spawn_ray.m.vel = init_state->pos;
            owner_pos = F5_PTR_GET(owner->pos_ptr, Vec3f);
            vec3_sub_eq(&spawn_ray.m.vel, owner_pos);
            spawn_ray.m.pos = *owner_pos;
            F5_PTR_GET(init_state->model, ModelInst)->vis_id = F5_PTR_GET(owner->model, ModelInst)->vis_id;
            if (projectile_raycast_world_and_actors(F5_PTR_GET(owner->model, ModelInst)->vis_id, &spawn_ray.m, 1.0f, actor_obj->obj_id, init_state->owner_id, g_entity_type_lists.target_list, &spawn_hit_actor_id, MISSILE_RAY_QUERY_ALL, &spawn_hit) != 0) {
                init_state->weap &= MISSILE_WPN_HIT_CLEAR_MASK;
                init_state->lifetime = 0.0f;
                init_state->age = 0.0f;
                F5_PTR_GET(init_state->model, ModelInst)->vis_id = spawn_hit.sector;
                backoff_vec.v = spawn_ray.m.vel;
                vec3_normalize(&backoff_vec.v);
                vec3_scale(&backoff_vec.v, -0.1f);
                vec3_add_eq(&init_state->pos, &backoff_vec.v);
                if (spawn_hit.type == 2 || spawn_hit.type == 4) {
                    spawn_dmg_msg.obj_id = actor_obj->obj_id;
                    spawn_dmg_msg.weap = init_state->weap & MISSILE_WPN_TYPE_MASK;
                    F5_PTR_SET(spawn_dmg_msg.hit, MissileHitInfo, &spawn_hit);
                    spawn_dmg_msg.owner_id = init_state->owner_id;
                    spawn_dmg_msg.dmg = init_state->dmg;
                    spawn_dmg_msg.vel = init_state->vel;
                    spawn_dmg_msg.impact_part = -1;
                    if (spawn_hit.type == 2) {
                        static_obj_apply_hit_from_coll(&spawn_dmg_msg);
                        init_state->weap |= MISSILE_WPN_FLAG_STATIC_HIT;
                        break;
                    }
                    if (spawn_hit_actor_id != INVALID_IDX_U16) {
                        actor_send_msg(spawn_hit_actor_id, ACTOR_MSG_DAMAGE, &spawn_dmg_msg);
                        return 1;
                    }
                    break;
                }
                init_state->weap |= MISSILE_WPN_FLAG_WORLD_HIT;
                explosion_spawn(&init_state->pos, 0.01f, 1, 0.0f, -1);
                return 1;
            }
            F5_PTR_GET(init_state->model, ModelInst)->vis_id = spawn_hit.sector;
#ifdef PC_PORT
            }
#endif
        }

        switch ((s16)init_state->weap) {
        case PROJ_PROTON_TORPEDO:
            trail_tex = g_particle_palettes + 0x140;
            actor_list_add(g_entity_type_lists.player_proj_list, actor_obj);
            break;
        case PROJ_CONCUSSION_MISSILE:
        case PROJ_ION_TORPEDO:
            trail_tex = g_particle_palettes + 0x1A0;
            actor_list_add(g_entity_type_lists.player_proj_list, actor_obj);
            break;
        default:
            trail_tex = g_particle_palettes + 0x160;
            actor_list_add(g_entity_type_lists.enemy_proj_list, actor_obj);
            break;
        }
        trail_offset.v.x = trail_offset.v.y = 0.0f;
        trail_offset.v.z = -1.0f;
        init_state->trail_id = ribbon_trail_spawn(actor_obj->obj_id, 0.5f, 0x78, &trail_offset.v, trail_tex, 0, 1);
        break;
    }

    case ACTOR_MSG_FREE:
        if (m->has_emitter == 1) {
            m->has_emitter = 0;
            sndRemoveEmitter(m->emitter);
        }
        if (m->snd_slot != INVALID_IDX_U8) {
            sndRemoveEmitter(&g_missile_snd_emitters[m->snd_slot]);
            g_missile_snd_free_slots[g_missile_snd_free_count++] = m->snd_slot;
        }
        hob_inst_destroy(F5_PTR_GET(m->model, ModelInst));
        return 1;

    case ACTOR_MSG_UPDATE: {
        f32 dt;
        if (m->age >= 10000.0f) {
            m->age -= 10000.0f;
            break;
        }
        dt = *(f32 *)event_data;
        m->age += dt;
        if (m->age >= m->arm_delay) {
            if (m->homing_armed == 1) {
                m->homing_active = 1;
            }
        }
        if (m->lifetime != 0.0f && m->exploded == 0) {
            if (m->age >= m->lifetime) {
                m->exploded = 1;
                m->accel = 0.0f;
                if (m->has_emitter == 1) {
                    m->has_emitter = 0;
                    sndRemoveEmitter(m->emitter);
                }
                if (m->is_cluster != 0) {
                    missile_split_cluster_warheads(m);
                    actor_destroy(actor_obj->obj_id);
                    return 1;
                }
            }
            if (m->homing_active == 0 || m->target_id == INVALID_IDX_U16) {
            no_target:
                step_delta.v = m->vel;
                vec3_scale(&step_delta.v, dt);
            } else {
                Obj *tgt = actor_get_entry(m->target_id);
                if (tgt != NULL) {
                    if (F5_PTR_GET(tgt->model, ModelInst) != NULL) {
                        target_motion.m = *(MissileMotion *)F5_PTR_GET(tgt->pos_ptr, Vec3f);
                        target_motion.m.pos = *hob_inst_get_bounds(F5_PTR_GET(tgt->model, ModelInst));
                        missile_update_guidance(m, &target_motion.m, &step_delta.v, dt);
                    } else {
                        missile_update_guidance(m, (MissileMotion *)F5_PTR_GET(tgt->pos_ptr, Vec3f), &step_delta.v, dt);
                    }
                } else {
                    m->homing_active = 0;
                    goto no_target;
                }
            }

            if (projectile_raycast_world_and_actors(F5_PTR_GET(m->model, ModelInst)->vis_id, (MissileMotion *)&m->pos, dt, actor_obj->obj_id, m->owner_id, g_entity_type_lists.target_list, &move_hit_actor_id, MISSILE_RAY_QUERY_ALL, &move_hit) != 0) {
                f32 len;
                if (move_hit.type == 2 || move_hit.type == 4) {
                    if (is_player_id(&g_player_craft_mgr, m->owner_id)) {
                        g_mission_outcome.shots_hit++;
                    }
                    m->pos = move_hit.pos;
                    impact_dmg_msg.weap = m->weap & MISSILE_WPN_TYPE_MASK;
                    impact_dmg_msg.obj_id = actor_obj->obj_id;
                    F5_PTR_SET(impact_dmg_msg.hit, MissileHitInfo, &move_hit);
                    impact_dmg_msg.owner_id = m->owner_id;
                    impact_dmg_msg.dmg = m->dmg;
                    impact_dmg_msg.vel = m->vel;
                    vec3_scale(&impact_dmg_msg.vel, 2.0f);
                    impact_dmg_msg.impact_part = -1;
                    if (move_hit.type == 4) {
                        if (move_hit_actor_id != INVALID_IDX_U16) {
                            actor_send_msg(move_hit_actor_id, ACTOR_MSG_DAMAGE, &impact_dmg_msg);
                        }
                    } else {
                        static_obj_apply_hit_from_coll(&impact_dmg_msg);
                    }
                }
                impact_offset.v = move_hit.pos;
                vec3_sub_eq(&impact_offset.v, &m->pos);
                len = vec3_normalize(&impact_offset.v) - 0.5f;
                vec3_scale(&impact_offset.v, len);
                vec3_add_eq(&impact_offset.v, &m->pos);
                m->pos = impact_offset.v;
                goto do_explode;
            }

            vec3_madd(&m->pos, dt, &m->vel);
            F5_PTR_GET(m->model, ModelInst)->vis_id = move_hit.sector;
            if (g_has_heightmap_terrain != 0) {
                f32 ground_y = world_get_ground_height(&m->pos, F5_PTR_GET(m->model, ModelInst)->vis_id, 0);
                if (ground_y <= m->pos.y) {
                    m->pos.y = ground_y;
                    goto do_explode;
                }
            }
            goto update_sound;
        }
    do_explode:
        {
            f32 zero;
            zero_vec.v.x = 0.0f;
            zero_vec.v.y = 0.0f;
            zero_vec.v.z = 0.0f;
            zero = zero_vec.v.x;
            explosion_spawn(&m->pos, 0.05f, 1, zero, -1);
            sound_play_3d_weapon_sfx(&m->pos, 0x3F);
            if (zero < m->blast_rad) {
                f32 a, b, c;
                weapon_apply_splash_damage(&m->pos, m->blast_rad, m->dmg, actor_obj->obj_id, m->owner_id, INVALID_IDX_U16);
                shockwave_spawn(2, &m->pos, &m->up, NULL, zero, m->blast_rad, 0.5f, 1.75f);
                shockwave_spawn(1, &m->pos, &m->up, NULL, zero, m->blast_rad * 1.25f, 1.0f, 1.75f);
                vec3_neg(&debris_dir.v, &m->fwd);
                debris_dir.v.y -= 0.5f;

                random_rotated_scaled_vec(&debris_vel.v, &debris_dir.v, 0x2D, 12.0f, 15.0f);
                a = rand_spread(5.0f, 15.0f);
                b = rand_spread(0.3f, 0.5f);
                c = rand_spread(0.2f, 0.7f);
                debris_chunk_spawn(&m->pos, &debris_vel.v, a, b, c, F5_PTR_GET(m->model, ModelInst)->vis_id);

                random_rotated_scaled_vec(&debris_vel.v, &debris_dir.v, 0x2D, 12.0f, 15.0f);
                a = rand_spread(5.0f, 15.0f);
                b = rand_spread(0.3f, 0.5f);
                c = rand_spread(0.2f, 0.7f);
                debris_chunk_spawn(&m->pos, &debris_vel.v, a, b, c, F5_PTR_GET(m->model, ModelInst)->vis_id);

                random_rotated_scaled_vec(&debris_vel.v, &debris_dir.v, 0x2D, 12.0f, 15.0f);
                a = rand_spread(5.0f, 15.0f);
                b = rand_spread(0.3f, 0.5f);
                c = rand_spread(0.2f, 0.7f);
                debris_chunk_spawn(&m->pos, &debris_vel.v, a, b, c, F5_PTR_GET(m->model, ModelInst)->vis_id);

                random_rotated_scaled_vec(&debris_vel.v, &debris_dir.v, 0x2D, 12.0f, 15.0f);
                a = rand_spread(5.0f, 15.0f);
                b = rand_spread(0.3f, 0.5f);
                c = rand_spread(0.2f, 0.7f);
                debris_chunk_spawn(&m->pos, &debris_vel.v, a, b, c, F5_PTR_GET(m->model, ModelInst)->vis_id);
            }
            actor_destroy(actor_obj->obj_id);
            return 1;
        }
    update_sound:
        {
            f32 delta, dist_sq, dy_sq, dz_sq;
            delta = m->pos.x - g_listener_pos.x;
            dist_sq = delta * delta;
            delta = m->pos.y - g_listener_pos.y;
            dy_sq = delta * delta;
            delta = m->pos.z - g_listener_pos.z;
            dz_sq = delta * delta;
            dist_sq += dy_sq;
            dist_sq += dz_sq;
            if (m->snd_slot != INVALID_IDX_U8) {
                if (dist_sq > 2.25f) {
                    sndRemoveEmitter(&g_missile_snd_emitters[m->snd_slot]);
                    g_missile_snd_free_slots[g_missile_snd_free_count++] = m->snd_slot;
                    m->snd_slot = INVALID_IDX_U8;
                    break;
                }
                sound_emitter_update_actor(&g_missile_snd_emitters[m->snd_slot], &m->pos, &m->vel, 0xE);
                return 1;
            }
            if (g_missile_snd_free_count != 0 && dist_sq < 2.25f) {
                m->snd_slot = g_missile_snd_free_slots[--g_missile_snd_free_count];
                sound_emitter_start_actor(&g_missile_snd_emitters[m->snd_slot], &m->pos, &m->vel, 0xE);
            }
            return 1;
        }
    }

    case ACTOR_MSG_DRAW:
        pose_to_mtx34_vec_scale(F5_PTR_GET(m->model, ModelInst)->basis, &m->pos, &m->scale);
        hob_inst_submit_visible(event_data, F5_PTR_GET(m->model, ModelInst), 0, 1.0f, 3);
        if (m->has_emitter != 0) {
            sound_emitter_update_actor(m->emitter, &m->pos, &m->vel, 0xD);
            return 1;
        }
        break;

    case ACTOR_MSG_CUSTOM_CMD: {
        MissileCmd *cmd = (MissileCmd *)event_data;
        if (m->lifetime == 0.0f && m->age > 0.0f) {
            return 1;
        }
        switch (cmd->cmd) {
        case PROJ_CMD_SET_HOMING:
            if ((s16)m->weap == PROJ_ION_TORPEDO) {
                m->force_split = 1;
                break;
            }
            {
                s32 tid = cmd->target_id;
                if (tid != INVALID_IDX_U16) {
                    m->homing_armed = 1;
                    m->steer_interval = cmd->steer_interval;
                    m->target_id = tid;
                    if (cmd->lifetime != 0.0f) {
                        m->lifetime = cmd->lifetime;
                    } else {
                        m->lifetime = 12.0f;
                    }
                    if (cmd->terrain_avoid < 2U) {
                        m->terrain_avoid = cmd->terrain_avoid;
                    } else {
                        m->terrain_avoid = 1;
                    }
                    if (cmd->max_speed > 0.0f) {
                        m->max_speed = cmd->max_speed;
                    }
                    if (cmd->turn_rate >= 0.0f) {
                        m->turn_rate = cmd->turn_rate;
                    }
                    if (is_player_id(&g_player_craft_mgr, cmd->target_id)) {
                        m->targeting_player = 1;
                    }
                    if (g_has_heightmap_terrain == 0) {
                        m->terrain_avoid = 0;
                        break;
                    }
                    return 1;
                }
            }
            break;

        case PROJ_CMD_SET_SPEED_AND_DAMAGE:
            m->max_speed = cmd->value;
            /* fallthrough */
        case PROJ_CMD_SCALE_DAMAGE: {
            f32 d = (f32)m->dmg * cmd->value;
            if (d > 65535.0f) {
                d = 65535.0f;
            }
            m->dmg = (u16)(u32)d;
            break;
        }

        case PROJ_CMD_SET_ARM_DELAY:
            m->arm_delay = cmd->value;
            break;

        case PROJ_CMD_MARK_SUBMUNITION:
            m->is_submunition = 1;
            break;

        case PROJ_CMD_SET_BLAST_RADIUS:
            m->blast_rad = cmd->value;
            break;
        }
        break;
    }

    case ACTOR_MSG_DAMAGE: {
        MissileDmgMsg *dmg = (MissileDmgMsg *)event_data;
        if ((s16)m->weap == PROJ_ENEMY_MISSILE) {
            if (F5_PTR_GET(dmg->hit, MissileHitInfo) != NULL) {
                explosion_spawn(&F5_PTR_GET(dmg->hit, MissileHitInfo)->pos, 0.4f, 1, 0.0f, -1);
            }
            sound_play_3d_weapon_sfx(&m->pos, 0x3E);
            if (dmg->obj_id != INVALID_IDX_U16) {
                actor_destroy(dmg->obj_id);
            }
            actor_destroy(actor_obj->obj_id);
        }
        break;
    }
    }
    return 1;
}

void missile_sound_pool_init(void) {
    s32 i = 3;
    u8 *p = g_missile_snd_free_slots;
    p += i;
    for (; i >= 0; i--) {
        *p-- = i;
    }
    g_missile_snd_free_count = 4;
}
