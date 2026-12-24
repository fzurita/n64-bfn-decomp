/* Merged Pure-C TU: overlay/game/actor_comm_tower (2 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "ovl_enums.h"

#define TOWER_SPAWN_FLAG_DESTROYED 0x2000
#define TOWER_INST_FLAG_VISIBLE    0x0008
#define TOWER_LIST_TARGETABLE_IDX  (0x44 / 4)
#define TOWER_LIST_WORLD_IDX       (0x28 / 4)
#define TOWER_RAYCAST_ALL_LAYERS   INVALID_IDX_U8

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} TowerVec3;
typedef struct {
    TowerVec3 v;
    u8 pad[0x40 - 0xC];
} TowerVec3Pad;
typedef struct {
    f32 m[12];
} TowerMtx3x4;
typedef struct {
    u8 pad0[0x14];
    TowerMtx3x4 base_mtx;
} TowerNodeAnim;
typedef struct {
    u8 pad0[4];
    TowerMtx3x4 mtx;
} TowerMtxBuf;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(TowerMtxBuf) mtx_buf;
} TowerNode;
typedef struct {
    u8 pad0[0x3C];
    f32 scale;
    u8 pad40[0x10];
    f32 radius;
} TowerModelInfo;
typedef struct {
    F5_PTR_CELL(TowerModelInfo) model;
    F5_PTR_CELL(void) light_data;
    u16 flags;
    u8 padA[4];
    u16 actor_id;
    u8 pad10[0x14];
    u8 mtx[0x40];
} TowerInst;
typedef struct {
    u8 pad0[0x10];
    TowerVec3 spawn_pos;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    f32 scale;
    u8 pad2C[0x10];
    s32 flags;
    s32 hp;
    u8 lighting[0xC];
    u8 light_data[0x18];
    f32 rot0_base;
    f32 rot0_range;
    f32 rot0_period;
    s32 rot0_random;
    f32 rot1_base;
    f32 rot1_range;
    f32 rot1_period;
    F5_PTR_CELL(void) rot1_random;
    f32 light_id;
} TowerSpawn;
typedef struct {
    F5_PTR_CELL(TowerInst) inst;
    F5_PTR_CELL(TowerSpawn) spawn;
    f32 cull_radius;
    f32 scale;
    TowerVec3 pose;
    u8 pad1C[0x18];
    TowerVec3 vel;
    F5_PTR_CELL(TowerNodeAnim) rot0_anim;
    F5_PTR_CELL(TowerNode) rot0_node;
    s32 rot0_dir;
    F5_PTR_CELL(TowerNodeAnim) rot1_anim;
    F5_PTR_CELL(TowerNode) rot1_node;
    s32 rot1_dir;
    f32 rot0_t;
    f32 rot1_t;
    f32 beam_timer;
    f32 beam_dist;
    f32 beam_bright;
    f32 beam_target;
    u8 sfx_emitter[0x44];
    u8 sfx_active;
} TowerState;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(TowerState) state;
    F5_PTR_CELL(TowerVec3) pose_ptr;
    F5_PTR_CELL(TowerInst) model_inst;
    u8 pad10[4];
    s32 id;
} TowerActor;
typedef struct {
    u8 pad0[0x260];
    f32 dt;
} TowerRenderCtx;
typedef struct {
    u8 pad0[4];
    s32 attacker_id;
    u8 pad8[2];
    u16 dmg;
    u8 padC[0xC];
    F5_PTR_CELL(u8) impact;
} TowerHitMsg;
typedef struct {
    u8 pad0[0x1B8];
    s32 player_actor_ids[2];
} TowerPlayerMgr;
typedef struct {
    TowerVec3 origin;
    TowerVec3 dir;
    u8 pad18[0x24 - 0x18];
    TowerVec3 scaled;
    u8 pad30[0x40 - 0x30];
} TowerBeamRay;
typedef struct {
    u8 pad0[0x1C];
    f32 shade;
    f32 dist;
    u8 pad24[0x40 - 0x24];
} TowerRayHit;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
} TowerColorRGB;
typedef struct {
    f32 m[16];
} TowerMtx4x4;
typedef struct {
    u8 pad0[0x44];
    u32 flags;
    f32 pivot_x;
    f32 pivot_y;
    f32 pivot_z;
} TowerPivotAnim;
typedef struct {
    u8 pad0[4];
    TowerMtx3x4 mat;
} TowerPivotMtx;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(TowerPivotMtx) mtx_buf;
} TowerPivotNode;

extern s32 g_entity_type_lists[];
extern TowerPlayerMgr g_player_craft_mgr;

extern TowerInst *hob_inst_create(const char *, s32);
extern void hob_inst_destroy(TowerInst *);
extern s32 hob_inst_submit_visible(void *, TowerInst *, s32, f32, s32);
extern void hob_inst_set_destroyed_lod(TowerInst *);
extern TowerNode *hob_inst_find_node_by_name(TowerInst *, const char *, F5_PTR_CELL(TowerNodeAnim) *);
extern TowerVec3 *hob_inst_get_bounds(TowerInst *);
extern void actor_list_add(s32, TowerActor *);
extern void actor_list_remove(s32, TowerActor *);
extern void actor_destroy(s32);
extern void pose_to_mtx34_scaled(void *, TowerVec3 *, f32);
extern void matrix_scatter_copy_orthonormalize(void *, void *);
extern void pose_set_euler(TowerVec3 *, f32, f32, f32);
extern void static_obj_compute_lighting(TowerSpawn *, TowerVec3 *, s32);
extern void hob_inst_set_rgba_clamped(TowerInst *, void *);
extern void hob_node_eval_world_mtx(void *, TowerNode *);
extern s32 terrain_raycast(void *, void *, void *, s32);
extern void model_asset_load_by_name(const char *);
extern void spawn_grid_insert_obj(TowerSpawn *);
extern s32 level_obj_in_despawn_range(TowerVec3 *);
extern void model_flares_attach(TowerInst *);
extern void model_flares_submit(void *, TowerInst *);
extern void model_flares_detach(TowerInst *);
extern void dust_cloud_emitter_spawn(TowerVec3 *, s32, f32, f32, f32, f32);
extern f32 fx_rand_float(void);
extern s32 fx_rand_int(void);
extern void spark_burst_spawn(void *, f32, f32, f32, f32, void *, s32, f32);
extern void explosion_cluster_spawn(TowerVec3 *, f32, s32, s32, f32, f32);
extern void debris_chunks_spawn_random(TowerVec3 *, f32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32);
extern void dyn_light_spawn_attached(void *, f32, void *, s32, s32, f32);
extern void sndRemoveEmitter(void *);
extern void matrix_identity_init(TowerMtx4x4 *);
extern void vec3_add_inplace(TowerMtx4x4 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(TowerMtx4x4 *, f32);
extern void rot_matrix_angle_neg_call(TowerMtx4x4 *, f32);
extern void rot_matrix_angle_scaled_call(TowerMtx4x4 *, f32);
extern void math_scalar_util_3(TowerMtx3x4 *, TowerMtx4x4 *, TowerMtx3x4 *);
void comm_tower_update_warning_light(TowerState *state, f32 dt);
void comm_tower_apply_node_rotation(TowerPivotAnim *anim, TowerPivotNode *node, f32 angle_deg, u32 axis);

static inline TowerPlayerMgr *get_tower_player_mgr(void) {
    return &g_player_craft_mgr;
}

static inline void emit_explosion_fx(TowerInst *inst, TowerVec3 *world_pos, s32 has_debris) {
    TowerVec3Pad bounds_pos;
    bounds_pos.v = *hob_inst_get_bounds(inst);
    explosion_cluster_spawn(&bounds_pos.v, 5.0f, 7, 14, 0.1f, 0.2f);
    if (has_debris) {
        hob_inst_set_destroyed_lod(inst);
    }
    dust_cloud_emitter_spawn(world_pos, INVALID_IDX_U16, 3.5f, 4.2f, 2.0f, 3.0f);
    debris_chunks_spawn_random(world_pos, 2.0f, 6, 10, 10.0f, 5.0f, 2.0f, 1.0f, 5.0f, 2.0f, 20.0f, 8.0f, 20, 50, inst->actor_id);
}

s32 actor_comm_tower_handler(TowerActor *actor_obj, u16 msg_id, void *event_data) {
    F5_PTR_CELL(TowerNodeAnim) found_anim;
    TowerState *state = F5_PTR_GET(actor_obj->state, TowerState);

    switch (msg_id) {
    case ACTOR_MSG_PRELOAD:
        model_asset_load_by_name("sch_twr");
        return 1;
    case ACTOR_MSG_INIT: {
        TowerSpawn *spawn_data = (TowerSpawn *) event_data;
        TowerInst *inst;
        f32 scale;

        F5_PTR_SET(state->spawn, TowerSpawn, spawn_data);
        inst = hob_inst_create("sch_twr", 0);
        F5_PTR_SET(state->inst, TowerInst, inst);
        F5_PTR_SET(actor_obj->model_inst, TowerInst, inst);
        F5_PTR_SET(actor_obj->pose_ptr, TowerVec3, &state->pose);
        inst->flags |= TOWER_INST_FLAG_VISIBLE;
        if (F5_PTR_GET(state->spawn, TowerSpawn)->flags & TOWER_SPAWN_FLAG_DESTROYED) {
            hob_inst_set_destroyed_lod(inst);
        } else {
            actor_list_add(g_entity_type_lists[TOWER_LIST_TARGETABLE_IDX], actor_obj);
        }
        actor_list_add(g_entity_type_lists[TOWER_LIST_WORLD_IDX], actor_obj);
        static_obj_compute_lighting(F5_PTR_GET(state->spawn, TowerSpawn), &F5_PTR_GET(state->spawn, TowerSpawn)->spawn_pos, INVALID_IDX_U16);
        hob_inst_set_rgba_clamped(F5_PTR_GET(state->inst, TowerInst), F5_PTR_GET(state->spawn, TowerSpawn)->lighting);
        state->sfx_active = 0;

        scale = F5_PTR_GET(F5_PTR_GET(actor_obj->model_inst, TowerInst)->model, TowerModelInfo)->scale * F5_PTR_GET(state->spawn, TowerSpawn)->scale;
        state->scale = scale;
        F5_PTR_SET(F5_PTR_GET(actor_obj->model_inst, TowerInst)->light_data, void, F5_PTR_GET(state->spawn, TowerSpawn)->light_data);
        state->cull_radius = scale * F5_PTR_GET(F5_PTR_GET(actor_obj->model_inst, TowerInst)->model, TowerModelInfo)->radius;
        state->rot0_t = 0.0f;
        if (F5_PTR_GET(state->spawn, TowerSpawn)->rot0_random != 0) {
            state->rot0_t = fx_rand_float() * F5_PTR_GET(state->spawn, TowerSpawn)->rot0_period;
        }
        state->rot0_dir = 1;
        state->rot1_t = 0.0f;
        if (F5_PTR_GET(F5_PTR_GET(state->spawn, TowerSpawn)->rot1_random, void) != 0) {
            state->rot0_t = fx_rand_float() * F5_PTR_GET(state->spawn, TowerSpawn)->rot1_period;
        }
        state->rot1_dir = 1;

        {
            TowerNode *node;
            node = hob_inst_find_node_by_name(F5_PTR_GET(actor_obj->model_inst, TowerInst), "rot0", &found_anim);
            F5_PTR_SET(state->rot0_node, TowerNode, node);
            F5_PTR_SET(state->rot0_anim, TowerNodeAnim, F5_PTR_GET(found_anim, TowerNodeAnim));
            F5_PTR_GET(node->mtx_buf, TowerMtxBuf)->mtx = F5_PTR_GET(found_anim, TowerNodeAnim)->base_mtx;

            node = hob_inst_find_node_by_name(F5_PTR_GET(actor_obj->model_inst, TowerInst), "rot1", &found_anim);
            F5_PTR_SET(state->rot1_node, TowerNode, node);
            F5_PTR_SET(state->rot1_anim, TowerNodeAnim, F5_PTR_GET(found_anim, TowerNodeAnim));
            F5_PTR_GET(node->mtx_buf, TowerMtxBuf)->mtx = F5_PTR_GET(found_anim, TowerNodeAnim)->base_mtx;
        }

        model_flares_attach(F5_PTR_GET(state->inst, TowerInst));
        {
            f32 init_beam_delay = fx_rand_float() * 0.5f;
            state->beam_dist = 100.0f;
            state->beam_bright = 1.0f;
            state->beam_timer = init_beam_delay;
        }
        pose_set_euler(&state->pose, spawn_data->rot_x, spawn_data->rot_y, spawn_data->rot_z);
        state->pose = spawn_data->spawn_pos;
        state->vel.x = state->vel.y = state->vel.z = 0.0f;
        pose_to_mtx34_scaled(F5_PTR_GET(state->inst, TowerInst)->mtx, &state->pose, state->scale);
        return 1;
    }
    case ACTOR_MSG_FREE:
        model_flares_detach(F5_PTR_GET(state->inst, TowerInst));
        if (state->sfx_active != 0) {
            sndRemoveEmitter(state->sfx_emitter);
        }
        hob_inst_destroy(F5_PTR_GET(actor_obj->model_inst, TowerInst));
        spawn_grid_insert_obj(F5_PTR_GET(state->spawn, TowerSpawn));
        return 1;
    case ACTOR_MSG_UPDATE: {
        TowerNode *node;
        TowerNodeAnim *anim;
        f32 rot1_frac;
        f32 rot1_smooth;
        f32 rot0_frac;
        f32 rot0_smooth;

        node = F5_PTR_GET(state->rot1_node, TowerNode);
        anim = F5_PTR_GET(state->rot1_anim, TowerNodeAnim);
        state->rot1_t += *(f32 *) event_data;
        F5_PTR_GET(node->mtx_buf, TowerMtxBuf)->mtx = anim->base_mtx;
        rot1_frac = state->rot1_t / F5_PTR_GET(state->spawn, TowerSpawn)->rot1_period;
        rot1_smooth = (3.0f - 2.0f * rot1_frac) * rot1_frac * rot1_frac;
        if (rot1_smooth > 1.0f) {
            rot1_smooth = 1.0f;
        }
        if (state->rot1_dir == 0) {
            rot1_smooth = 1.0f - rot1_smooth;
        }
        if (state->rot1_t >= F5_PTR_GET(state->spawn, TowerSpawn)->rot1_period) {
            state->rot1_t = 0.0f;
            state->rot1_dir ^= 1;
        }
        comm_tower_apply_node_rotation(anim, node, F5_PTR_GET(state->spawn, TowerSpawn)->rot1_base + rot1_smooth * F5_PTR_GET(state->spawn, TowerSpawn)->rot1_range, AXIS_X);

        node = F5_PTR_GET(state->rot0_node, TowerNode);
        anim = F5_PTR_GET(state->rot0_anim, TowerNodeAnim);
        state->rot0_t += *(f32 *) event_data;
        F5_PTR_GET(node->mtx_buf, TowerMtxBuf)->mtx = anim->base_mtx;
        rot0_frac = state->rot0_t / F5_PTR_GET(state->spawn, TowerSpawn)->rot0_period;
        rot0_smooth = (3.0f - 2.0f * rot0_frac) * rot0_frac * rot0_frac;
        if ((f64) rot0_smooth > 1.0) {
            rot0_smooth = 1.0f;
        }
        if (state->rot0_dir == 0) {
            rot0_smooth = 1.0f - rot0_smooth;
        }
        if (state->rot0_t >= F5_PTR_GET(state->spawn, TowerSpawn)->rot0_period) {
            state->rot0_t = 0.0f;
            state->rot0_dir ^= 1;
        }
        comm_tower_apply_node_rotation(anim, node, F5_PTR_GET(state->spawn, TowerSpawn)->rot0_base + rot0_smooth * F5_PTR_GET(state->spawn, TowerSpawn)->rot0_range, AXIS_Y);

        pose_to_mtx34_scaled(F5_PTR_GET(state->inst, TowerInst)->mtx, &state->pose, state->scale);
        if (level_obj_in_despawn_range(&state->pose) == 0) {
            actor_destroy(actor_obj->id);
        }
        return 1;
    }
    case ACTOR_MSG_DRAW:
        if (hob_inst_submit_visible(event_data, F5_PTR_GET(actor_obj->model_inst, TowerInst), 0, state->cull_radius, 3) != 0 && !(F5_PTR_GET(state->spawn, TowerSpawn)->flags & TOWER_SPAWN_FLAG_DESTROYED)) {
            comm_tower_update_warning_light(state, ((TowerRenderCtx *) event_data)->dt);
            model_flares_submit(event_data, F5_PTR_GET(state->inst, TowerInst));
        }
        return 1;
    case ACTOR_MSG_DAMAGE: {
        TowerHitMsg *hit = (TowerHitMsg *) event_data;
        if (F5_PTR_GET(hit->impact, u8) != NULL) {
            spark_burst_spawn(F5_PTR_GET(hit->impact, u8) + 4, 0.8f, 1.0f, 2.0f, 0.5f, 0, F5_PTR_GET(actor_obj->model_inst, TowerInst)->actor_id, 25.0f);
        }
        F5_PTR_GET(state->spawn, TowerSpawn)->hp -= hit->dmg;
        if (F5_PTR_GET(state->spawn, TowerSpawn)->hp <= 0) {
            s32 player_idx;
            if (state->sfx_active != 0) {
                state->sfx_active = 0;
                sndRemoveEmitter(state->sfx_emitter);
            }
            hob_inst_set_destroyed_lod(F5_PTR_GET(state->inst, TowerInst));
            F5_PTR_GET(state->spawn, TowerSpawn)->flags |= TOWER_SPAWN_FLAG_DESTROYED;
            fx_rand_int();
            {
                TowerPlayerMgr *player_mgr = get_tower_player_mgr();
                if (hit->attacker_id != INVALID_IDX_U16) {
                    s32 *player_id_ptr;
                    player_idx = 0;
                    player_id_ptr = player_mgr->player_actor_ids;
                    do {
                        if (hit->attacker_id == *player_id_ptr) {
                            break;
                        }
                        player_idx++;
                        player_id_ptr++;
                    } while (player_idx < 2);
                }
            }
            emit_explosion_fx(F5_PTR_GET(state->inst, TowerInst), &F5_PTR_GET(state->spawn, TowerSpawn)->spawn_pos, 0);
            actor_list_remove(g_entity_type_lists[TOWER_LIST_TARGETABLE_IDX], actor_obj);
            return 1;
        }
        break;
    }
    default:
        return 0;
    }
    return 1;
}

void comm_tower_update_warning_light(TowerState *state, f32 dt) {
    u8 node_world_mtx[0x40];
    TowerBeamRay beam_ray;
    TowerRayHit ray_hit;
    TowerVec3 light_pos;
    TowerColorRGB light_color;

    state->beam_timer -= dt;
    hob_node_eval_world_mtx(node_world_mtx, F5_PTR_GET(state->rot1_node, TowerNode));
    matrix_scatter_copy_orthonormalize(&beam_ray, node_world_mtx);
    if (state->beam_timer != 0.0f) {
        beam_ray.scaled = beam_ray.dir;
        beam_ray.scaled.x *= 100.0f;
        beam_ray.scaled.y *= 100.0f;
        beam_ray.scaled.z *= 100.0f;
        if (terrain_raycast(&beam_ray, &beam_ray.scaled, &ray_hit, TOWER_RAYCAST_ALL_LAYERS) != 0) {
            state->beam_dist = ray_hit.dist;
            state->beam_target = 1.0f - (ray_hit.shade * 0.5f);
        } else {
            state->beam_dist = 100.0f;
            state->beam_target = 0.0f;
        }
        state->beam_timer = fx_rand_float() * 0.5f + 0.5;
    }
    light_pos = beam_ray.origin;
    light_pos.x += state->beam_dist * beam_ray.dir.x;
    light_pos.y += state->beam_dist * beam_ray.dir.y;
    light_pos.z += state->beam_dist * beam_ray.dir.z;
    if (state->beam_bright != state->beam_target) {
        f32 step = dt;
        f32 diff = fabsf(state->beam_bright - state->beam_target);
        if (diff < step) {
            step = diff;
        }
        if (state->beam_target < state->beam_bright) {
            step = -step;
        }
        state->beam_bright += step;
    }
    light_color.r = (u8)(u32)(state->beam_bright * 255.0f);
    light_color.g = (u8)(u32)(state->beam_bright * 255.0f);
    light_color.b = (u8)(u32)(state->beam_bright * 255.0f);
    dyn_light_spawn_attached(&light_pos, F5_PTR_GET(state->spawn, TowerSpawn)->light_id, &light_color, INVALID_IDX_U16, 0x10, 0.7f);
}

void comm_tower_apply_node_rotation(TowerPivotAnim *anim, TowerPivotNode *node, f32 angle_deg, u32 axis) {
    TowerMtx4x4 rot_mtx;
    TowerMtx3x4 composed_mtx;

    matrix_identity_init(&rot_mtx);
    if (anim->flags & HOB_XFORM_PIVOT) {
        vec3_add_inplace(&rot_mtx, -anim->pivot_x, -anim->pivot_y, -anim->pivot_z);
    }
    switch (axis) {
    case AXIS_X:
        sincos_rotate_buffer_scaled(&rot_mtx, angle_deg);
        break;
    case AXIS_Y:
        rot_matrix_angle_neg_call(&rot_mtx, angle_deg);
        break;
    case AXIS_Z:
        rot_matrix_angle_scaled_call(&rot_mtx, angle_deg);
        break;
    }
    if (anim->flags & HOB_XFORM_PIVOT) {
        vec3_add_inplace(&rot_mtx, anim->pivot_x, anim->pivot_y, anim->pivot_z);
    }
    math_scalar_util_3(&F5_PTR_GET(node->mtx_buf, TowerPivotMtx)->mat, &rot_mtx, &composed_mtx);
    F5_PTR_GET(node->mtx_buf, TowerPivotMtx)->mat = composed_mtx;
}
