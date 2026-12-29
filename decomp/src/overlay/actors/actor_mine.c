/* Merged Pure-C TU: overlay/actors/actor_mine (9 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "f5_shared_types.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

typedef enum MineState {
    MINE_STATE_IDLE    = 1,
    MINE_STATE_ACTIVE  = 2,
    MINE_STATE_FALLING = 3
} MineState;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up_vec;
    Vec3f vel;
} MinePose;

typedef struct {
    u32 proj_id;
    u32 attacker_id;
    s16 weapon_type;
    u16 damage;
    Vec3f knock;
    u32 hit_info;
    s32 hit_sfx;
    u8 pad20[0x20];
} MineBlastMsg;

typedef struct {
    /* 0x00 */ u16 obj_type;
    /* 0x02 */ u8 pad02[0x0A];
    /* 0x0C */ u16 flags;
    /* 0x0E */ u8 pad0E[0x0E];
    /* 0x1C */ f32 rot_x;
    /* 0x20 */ f32 rot_y;
    /* 0x24 */ f32 rot_z;
    /* 0x28 */ f32 scale;
    /* 0x2C */ u8 pad2C[0x20];
    /* 0x4C */ s32 model_name;
    /* 0x50 */ F5_PTR_CELL(s8) ai_data;
    /* 0x54 */ u8 pad54[0x2C];
    /* 0x80 */ u32 has_weapon;
    /* 0x84 */ u32 drop_to_ground;
    /* 0x88 */ f32 prox_radius;
    /* 0x8C */ f32 blast_radius;
    /* 0x90 */ s32 blast_damage;
    /* 0x94 */ f32 pull_radius;
    /* 0x98 */ f32 pull_speed;
    /* 0x9C */ u32 unused_9c;
    /* 0xA0 */ f32 turn_rate;
    /* 0xA4 */ f32 light_scale;
} MineSpawnDef;

typedef struct {
    /* 0x00 */ u8 pad0[0xC8];
    /* 0xC8 */ f32 aim_distance;
} MineFireExtra;

typedef struct {
    /* 0x000 */ u8 pad0[0x08];
    /* 0x008 */ u32 flags;
    /* 0x00C */ u8 pad0C[0x1A0];
    /* 0x1AC */ u16 sector_id;
    /* 0x1AE */ u8 pad1AE[0x82];
    /* 0x230 */ F5_PTR_CELL(MineFireExtra) extra_data;
} MineAiCtx;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ f32 opacity;
} MineShadow;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(MineSpawnDef) spawn_def;
    /* 0x04 */ F5_PTR_CELL(MineAiCtx) ai_ctx;
    /* 0x08 */ u8 mine_state;
    /* 0x09 */ u8 variant;
    /* 0x0C */ f32 bound_radius;
    /* 0x10 */ f32 model_scale;
    /* 0x14 */ F5_PTR_CELL(MineShadow) shadow;
    /* 0x18 */ s32 gun_hardpoint_idx;
    /* 0x1C */ f32 aim_yaw;
    /* 0x20 */ f32 aim_pitch;
    /* 0x24 */ f32 turn_limit;
    /* 0x28 */ f32 dist_to_player;
    /* 0x2C */ u8 light_state[4];
    /* 0x30 */ u8 sfx_emitter[0x44];
    /* 0x74 */ u8 sfx_active;
    /* 0x75 */ u8 pad75;
    /* 0x76 */ u8 beep_played;
    /* 0x78 */ f32 beep_timer;
} MineStateData;

typedef struct {
    u32 header;
    u8 mtx34[0x30];
} MineMtxBuf;

typedef struct {
    /* 0x00 */ u8 pad0[0x3C];
    /* 0x3C */ f32 model_scale;
    /* 0x40 */ u8 pad40[0x10];
    /* 0x50 */ f32 bound_radius;
} MineModelDef;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(MineModelDef) model_def;
    /* 0x04 */ F5_PTR_CELL(void) lod_dists;
    /* 0x08 */ u16 flags;
    /* 0x0A */ u8 padA[0x12];
    /* 0x1C */ F5_PTR_CELL(MineMtxBuf) xform;
} MineModelInst;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ F5_PTR_CELL(MineStateData) state;
    /* 0x08 */ F5_PTR_CELL(MinePose) pose;
    /* 0x0C */ F5_PTR_CELL(MineModelInst) model_inst;
    /* 0x10 */ F5_PTR_CELL(void) ai_ctx;
    /* 0x14 */ u32 actor_id;
} MineActor;

typedef struct {
    Vec3f pos;
    f32 radSq;
    u8 pad10[0xC];
} MineStaticEnt;

typedef struct {
    Vec3f knock;
    f32 timer;
    u32 active;
    u32 flag;
} MineShakeSlot;

typedef struct {
    u8 pad0[0x3E8];
    MineShakeSlot slots[5];
} MinePlayerBody;

typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(MinePlayerBody) body;
    u8 pad70[0xB0];
    u32 flags;
} MinePlayerCtx;

typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(MinePlayerCtx) player0;
    u32 player1;
    u32 playerIds[2];
} MineCraftMgr;

typedef struct {
    u32 hit_type;
    f32 x, y, z;
    u8 pad10[0x30];
} MineRayHit;

typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(Vec3f) pos;
} MinePlayerShip;

typedef struct {
    s32 list_0;
    s32 list_enemy_a;
    u8 pad8[8];
    s32 list_ally_a;
    u8 pad14[8];
    s32 list_neutral_a;
    u8 pad20[0x24];
    s32 list_collidable;
    s32 list_enemy_b;
    s32 list_ally_b;
    s32 list_neutral_b;
} MineEntityLists;

typedef struct {
    s32 sfx_hdr;
    f32 max_dist;
    u8 pad8[0x10];
} MineSfxEntry;

typedef struct {
    f32 dt;
    F5_PTR_CELL(Vec3f) listener_pos;
} MineSfxEvent;

extern u8 g_has_heightmap_terrain;
extern const char k_str_gn1_2[];
extern u8 g_is_indoor_sector_level;
extern F5_PTR_CELL(void) g_entity_list_shields;
extern MineCraftMgr g_player_craft_mgr;
extern F5_PTR_CELL(MineStaticEnt) g_actor_entries;
extern s32 k_mine_detonate_sfx_ids[];
extern F5_PTR_CELL(MinePlayerShip) g_player_ship;
extern MineEntityLists g_entity_type_lists;
extern const s32 k_mine_loop_sfx_ids[];
extern MineSfxEntry k_actor_sfx_table[];

extern f32 math_acos_via_asin_complement(f32);
extern f32 vec3_normalize(void *);
extern f32 three_component_dot_product(void *, void *);
extern s32 ai_is_target_in_cone(F5_RET_ABI(void *, s32), F5_RET_ABI(void *, s32));
extern s32 ai_get_target_pose(s32, void *);
extern void ai_predict_target_pos(void *, F5_RET_ABI(u32, s32), f32, void *);
extern void heap_free(void *);
extern void *hob_inst_create(s32, s32);
extern void hob_inst_destroy(void *);
extern s32 hob_inst_submit_scaled_visible(void *, void *, s32, f32, f32, s32);
extern void hob_inst_get_hardpoint_count(void *, void *, void *);
extern void actor_destroy(s32);
extern void pose_to_mtx34_scaled(s32, s32, f32);
extern s32 ai_apply_damage(void *, void *);
extern void ai_path_init_from_script(void *, void *);
extern void actor_ai_create(void *, void *, void *, s32, void *, s32);
extern void actor_ai_destroy(void *);
extern void actor_ai_update_sector(void *);
extern s32 actor_ai_check_active(void *);
extern void model_asset_load_by_name(s32);
extern void *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(void *, s32, void *, s32, s32);
extern void model_update_dynamic_lighting(void *, s32);
extern void model_apply_lighting(void *, void *, s32, s32);
extern void sndRemoveEmitter(void *);
extern void c_memcpy();
extern void hob_inst_get_hardpoint_indexed(void *, void *, s32, void *, void *, void *, s32);
extern void ai_turn_toward_lead_target(void *, void *, f32, f32);
extern s32 ai_check_line_of_fire();
extern void ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
extern void ai_apply_aim_spread();
extern void sound_play_3d_weapon_sfx();
extern u32 actor_list_iter_begin(void *, u32 *);
extern MineActor *actor_get_entry(u32);
extern MineStaticEnt *hob_inst_get_bounds(void *);
extern void actor_send_msg(u32, s32, MineBlastMsg *);
extern u32 actor_list_iter_next(u32 *);
extern u32 static_obj_iter_collidable_first(u32 *);
extern void static_obj_apply_hit(u32, MineBlastMsg *);
extern u32 static_obj_iter_collidable_next(u32 *);
extern void shockwave_spawn(s32, MinePose *, Vec3f *, s32, f32, f32, f32, f32);
extern void actor_ai_on_death(void *);
extern s32 ai_acquire_target(void *, s32, s32, f32);
extern void ai_movement_update(void *, f32);
extern void actor_mine_aim_at_target(MineStateData *, MineActor *);
extern void pose_set_euler(MinePose *, f32, f32, f32);
extern s32 ai_is_target_in_alt_cone(void *, F5_RET_ABI(void *, s32));
extern void ai_update_weapon(void *, f32, f32, s32);
extern s32 terrain_raycast(MinePose *, F5Vec3fPadded *, MineRayHit *, s32);
extern s32 actor_list_add();
extern F5_RET_ABI(s16, s32) ai_get_faction();
extern void ai_weapon_init_from_script(void *, void *, s32, f32, f32, f32);
extern void sound_emitter_start_actor(void *, void *, void *, s32);
s32 actor_mine_detonate(MineStateData *state_obj, MineActor *actor_obj);
s32 actor_mine_update_state(MineStateData *state_obj, MineActor *actor_obj, f32 *event_data);
void actor_mine_ai_init(MineActor *ai_state);
void actor_mine_update_sfx(MineStateData *sfx_state, MinePose *pose, MineSfxEvent *event_data);

extern void sound_emitter_update_actor(void *, void *, void *, s32);

f32 actor_mine_calc_pitch_to_target(MinePose *current_pose, MinePose *target_pose) {
    F5Vec3fPadded to_target;
    F5Vec3fPadded horiz_fwd;
    f32 y;
    f32 val;

    to_target.x = target_pose->pos.x - current_pose->pos.x;
    to_target.y = target_pose->pos.y - current_pose->pos.y;
    to_target.z = target_pose->pos.z - current_pose->pos.z;
    vec3_normalize(&to_target);
    y = current_pose->fwd.y;
    if (fabsf(y) == 1.0f) {
        horiz_fwd.y = y;
        horiz_fwd.x = horiz_fwd.z = 0.0f;
    } else {
        val = sqrtf(to_target.x * to_target.x + to_target.z * to_target.z);
        if (val == 0.0f) {
            f32 s = 1.0f;
            horiz_fwd.x = horiz_fwd.z = 0.0f;
            if (y < 0.0f) {
                s = -1.0f;
            }
            horiz_fwd.y = s;
        } else {
            horiz_fwd.y = y;
            horiz_fwd.x = to_target.x * val;
            horiz_fwd.z = to_target.z * val;
            vec3_normalize(&horiz_fwd);
        }
    }
    val = math_acos_via_asin_complement(three_component_dot_product(&to_target, &horiz_fwd)) * RAD2DEG_F;
    if (to_target.y > horiz_fwd.y) {
        val = -val;
    }
    return val;
}

static __inline__ f32 clamp_mag(f32 v, f32 limit) {
    if (fabsf(v) > limit) {
        f32 t = limit;
        if (v < 0.0f) {
            t = -t;
        }
        return t;
    }
    return v;
}

void actor_mine_aim_at_target(MineStateData *state_obj, MineActor *actor_obj) {
    F5Vec3fPadded target_vel;
    F5Vec3fPadded pred_pos;
    F5Vec3fPadded to_target;
    F5Vec3fPadded fwd_xz;

    if (ai_is_target_in_cone(F5_PTR_GET(state_obj->ai_ctx, void), 0) != 0) {
        MinePose *pose;
        f32 t_yaw;
        f32 yaw;
        f32 pitch;
        f32 wrapped_yaw;
        ai_predict_target_pos(F5_PTR_GET(actor_obj->pose, MinePose), ai_get_target_pose(F5_PTR_GET(state_obj->ai_ctx, void), &target_vel), 200.0f, &pred_pos);
        pose = F5_PTR_GET(actor_obj->pose, MinePose);
        to_target.x = pred_pos.x - pose->pos.x;
        to_target.y = 0.0f;
        to_target.z = pred_pos.z - pose->pos.z;
        vec3_normalize(&to_target);
        fwd_xz.x = pose->fwd.x;
        fwd_xz.y = 0.0f;
        fwd_xz.z = pose->fwd.z;
        vec3_normalize(&fwd_xz);
        t_yaw = (1.0f - ((to_target.x * fwd_xz.x) + (to_target.z * fwd_xz.z))) * 90.0f;
        if (((to_target.z * fwd_xz.x) - (to_target.x * fwd_xz.z)) > 0.0f) {
            t_yaw = -t_yaw;
        }
        yaw = t_yaw;
        yaw = clamp_mag(yaw, state_obj->turn_limit);
        pitch = actor_mine_calc_pitch_to_target(F5_PTR_GET(actor_obj->pose, MinePose), (MinePose *)&pred_pos);
        pitch = clamp_mag(pitch, state_obj->turn_limit);
        if (yaw > 0.0f) {
            f32 v = state_obj->aim_yaw + yaw;
            state_obj->aim_yaw = v;
            if (v > 180.0f) {
                wrapped_yaw = v - 360.0f;
                goto apply_wrapped_yaw;
            }
        }
        if (yaw < 0.0f) {
            f32 v = state_obj->aim_yaw + yaw;
            state_obj->aim_yaw = v;
            if (v < -180.0f) {
                wrapped_yaw = v + 360.0f;
            apply_wrapped_yaw:
                state_obj->aim_yaw = wrapped_yaw;
            }
        }
        if (pitch > 0.0f) {
            f32 v = state_obj->aim_pitch + pitch;
            state_obj->aim_pitch = v;
            if (v > 80.0f) {
                state_obj->aim_pitch = 80.0f;
                return;
            }
        }
        if (pitch < 0.0f) {
            f32 v = state_obj->aim_pitch + pitch;
            state_obj->aim_pitch = v;
            if (v < -80.0f) {
                state_obj->aim_pitch = -80.0f;
            }
        }
    }
}

const char k_str_gn1_2[4] = "gn1";

s32 actor_mine_handler(MineActor *actor_obj, u16 msg_id, MineSpawnDef *event_data) {

    MineStateData *state = F5_PTR_GET(actor_obj->state, MineStateData);

    switch (msg_id) {
    case ACTOR_MSG_PRELOAD:
        model_asset_load_by_name(event_data->model_name);
        return 0;
    case ACTOR_MSG_INIT: {
        MineModelInst *model_inst;
        MineModelDef *model_def;
        f32 scale;
        F5_PTR_SET(state->spawn_def, MineSpawnDef, event_data);
        if (event_data->obj_type == LEVEL_OBJ_MINE) {
            state->variant = 0;
            F5_PTR_SET(actor_obj->model_inst, MineModelInst, hob_inst_create(event_data->model_name, 0));
        } else {
            F5_PTR_SET(actor_obj->model_inst, MineModelInst, NULL);
        }
        model_inst = F5_PTR_GET(actor_obj->model_inst, MineModelInst);
        model_inst->flags |= 8;
        state->sfx_active = 0;
        model_inst = F5_PTR_GET(actor_obj->model_inst, MineModelInst);
        model_def = F5_PTR_GET(model_inst->model_def, MineModelDef);
        scale = model_def->model_scale * event_data->scale;
        state->model_scale = scale;
        F5_PTR_SET(model_inst->lod_dists, void, &event_data->ai_data);
        state->bound_radius = scale * model_def->bound_radius;
        hob_inst_get_hardpoint_count(model_inst, &k_str_gn1_2, &state->gun_hardpoint_idx);
        actor_ai_create(&state->ai_ctx, actor_obj, event_data, 0, &actor_mine_ai_init, 0);
        ai_path_init_from_script(F5_PTR_GET(state->ai_ctx, MineAiCtx), event_data);
        if (event_data->turn_rate > 0.0f) {
            F5_PTR_GET(state->ai_ctx, MineAiCtx)->sector_id |= 0x100;
        }
        actor_ai_update_sector(F5_PTR_GET(state->ai_ctx, MineAiCtx));
        if (g_has_heightmap_terrain != 0) {
            f32 shadow_rad = state->bound_radius;
            MineShadow *shadow = shadow_mesh_alloc(shadow_rad, shadow_rad, 1);
            F5_PTR_SET(state->shadow, MineShadow, shadow);
            shadow->opacity = 0.5f;
        } else {
            F5_PTR_SET(state->shadow, MineShadow, NULL);
        }
        {
            MineModelInst *inst = F5_PTR_GET(actor_obj->model_inst, MineModelInst);
            if (inst != NULL) {
                pose_to_mtx34_scaled(F5_PTR_GET(inst->xform, MineMtxBuf)->mtx34, F5_PTR_GET(actor_obj->pose, MinePose), state->model_scale);
            }
        }
        model_apply_lighting(F5_PTR_GET(actor_obj->model_inst, MineModelInst), state->light_state, F5_PTR_GET(actor_obj->pose, MinePose), F5_PTR_GET(F5_PTR_GET(state->ai_ctx, MineAiCtx)->extra_data, void));
        break;
    }
    case ACTOR_MSG_FREE:
        if (F5_PTR_GET(state->shadow, MineShadow) != NULL) {
            heap_free(F5_PTR_GET(state->shadow, MineShadow));
        }
        if (state->sfx_active != 0) {
            sndRemoveEmitter(state->sfx_emitter);
        }
        actor_ai_destroy(&state->ai_ctx);
        hob_inst_destroy(F5_PTR_GET(actor_obj->model_inst, MineModelInst));
        break;
    case ACTOR_MSG_UPDATE:
        if (actor_mine_update_state(state, actor_obj, (f32 *)event_data) == 0 || actor_ai_check_active(F5_PTR_GET(state->ai_ctx, MineAiCtx)) == 0) {
            actor_destroy(actor_obj->actor_id);
            return 1;
        }
        break;
    case ACTOR_MSG_DRAW:
        if (hob_inst_submit_scaled_visible(event_data, F5_PTR_GET(actor_obj->model_inst, MineModelInst), F5_PTR_GET(actor_obj->pose, MinePose), state->model_scale, state->model_scale * F5_PTR_GET(state->spawn_def, MineSpawnDef)->light_scale, 3) != 0) {
            if (F5_PTR_GET(state->shadow, MineShadow) != NULL) {
                shadow_mesh_submit(event_data, F5_PTR_GET(actor_obj->pose, MinePose), F5_PTR_GET(state->shadow, MineShadow), INVALID_IDX_U16, 0);
            }
            if (state->sfx_active != 0) {
                MinePose *pose = F5_PTR_GET(actor_obj->pose, MinePose);
                sound_emitter_update_actor(state->sfx_emitter, pose, &pose->vel, 0);
            }
            model_update_dynamic_lighting(F5_PTR_GET(actor_obj->model_inst, MineModelInst), 0);
        }
        break;
    case ACTOR_MSG_DAMAGE:
        if (state->mine_state != 4) {
            if (ai_apply_damage(F5_PTR_GET(state->ai_ctx, MineAiCtx), event_data) != 0) {
                actor_mine_detonate(state, actor_obj);
                actor_destroy(actor_obj->actor_id);
                return 1;
            } else {
                s32 proj_id = ((MineBlastMsg *)event_data)->proj_id;
                if (proj_id != INVALID_IDX_U16) {
                    actor_destroy(proj_id);
                }
            }
        }
        break;
    }
    return 1;
}

s32 actor_mine_fire_laser(MineActor *actor_obj) {
    s32 out_hardpoint[0x10];
    f32 proj_params[0x10];
    f32 hit_dist;
    s32 proj_type;
    f32 lead_factor;
    f32 speed;
    MineStateData *fire_state;

    speed = 200.0f;
    proj_params[1] = 0.4f;
    proj_params[0] = 0.4f;
    proj_params[2] = 30.0f;
    fire_state = F5_PTR_GET(actor_obj->state, MineStateData);
    if (g_is_indoor_sector_level != 0) {
        proj_params[1] = 0.15f;
        proj_params[0] = 0.15f;
        proj_params[2] = 15.0f;
    } else if (g_has_heightmap_terrain == 0) {
        speed = 300.0f;
    }
    if (fire_state->gun_hardpoint_idx >= 0) {
        hob_inst_get_hardpoint_indexed(F5_PTR_GET(actor_obj->model_inst, MineModelInst), 0, 0, &fire_state->gun_hardpoint_idx, out_hardpoint, 0, 0);
    } else {
        c_memcpy(out_hardpoint, F5_PTR_GET(actor_obj->pose, MinePose), 0x30);
    }
    lead_factor = F5_PTR_GET(F5_PTR_GET(fire_state->ai_ctx, MineAiCtx)->extra_data, MineFireExtra)->aim_distance;
    if (lead_factor > 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(fire_state->ai_ctx, MineAiCtx), out_hardpoint, 200.0f, lead_factor);
    }
    ai_apply_aim_spread(F5_PTR_GET(fire_state->ai_ctx, MineAiCtx), out_hardpoint, 0);
    if (ai_check_line_of_fire(F5_PTR_GET(fire_state->ai_ctx, MineAiCtx), out_hardpoint, 0, &hit_dist) != 0) {
        proj_type = 2;
        if (F5_PTR_GET(fire_state->ai_ctx, MineAiCtx)->flags & 0x20) {
            proj_type = 3;
        }
        ai_fire_projectile(F5_PTR_GET(fire_state->ai_ctx, MineAiCtx), proj_type, out_hardpoint, proj_params, 1, speed, hit_dist);
        sound_play_3d_weapon_sfx(out_hardpoint, 0x3C);
    }
    return 0;
}

static __inline__ void copy_vec3(Vec3f *dst, Vec3f *src) {
    *dst = *src;
}

static __inline__ f32 dist_vec3(Vec3f *a, Vec3f *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

static __inline__ void scale_vec3(Vec3f *v, f32 s) {
    f32 x = v->x * s;
    f32 y = v->y * s;
    f32 z = v->z * s;
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ s32 is_player(MineCraftMgr *ctx, u32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (id == ctx->playerIds[i]) {
            return 1;
        }
    }
    return 0;
}

static __inline__ void add_shake(MinePlayerCtx *p, Vec3f *knock, f32 dur, u32 active, u32 flag) {
    u32 k;
    MinePlayerBody *body = F5_PTR_GET(p->body, MinePlayerBody);
    for (k = 0; k < 5; k++) {
        if (body->slots[k].timer <= 0.0f && body->slots[k].active == 0) {
            body->slots[k].active = active;
            __builtin_memcpy(&body->slots[k].knock, knock, sizeof(Vec3f));
            body->slots[k].timer = dur;
            body->slots[k].flag = flag;
            return;
        }
    }
}

s32 actor_mine_detonate(MineStateData *state_obj, MineActor *actor_obj) {

    F5Vec3fPadded hitPos;
    MineBlastMsg msg;
    u32 iter;
    MinePose *phys = F5_PTR_GET(actor_obj->pose, MinePose);
    f32 rad;
    f32 d;
    u32 id;

    state_obj->mine_state = 4;
    msg.proj_id = 0xFFFF;
    msg.hit_info = 0;
    msg.weapon_type = 6;
    msg.attacker_id = actor_obj->actor_id;
    rad = F5_PTR_GET(state_obj->spawn_def, MineSpawnDef)->blast_radius;
    msg.hit_sfx = -1;

    id = actor_list_iter_begin(F5_PTR_GET(g_entity_list_shields, void), &iter);
    while (id != INVALID_IDX_U16) {
        MineActor *obj = actor_get_entry(id);
        if (obj != NULL && F5_PTR_GET(obj->model_inst, void) != NULL && obj != actor_obj) {
            MineStaticEnt *hit = hob_inst_get_bounds(F5_PTR_GET(obj->model_inst, void));
            f32 dx, dy, dz;
            copy_vec3((Vec3f *)&hitPos, &hit->pos);
            dx = phys->pos.x - hitPos.x;
            dy = phys->pos.y - hitPos.y;
            dz = phys->pos.z - hitPos.z;
            d = sqrtf(dx * dx + dy * dy + dz * dz);
            d -= sqrtf(hit->radSq);
            if (d < rad) {
                f32 falloff = 1.0f;
                if (!(d < 0.0f)) {
                    falloff -= (d * d) / (rad * rad);
                }
                msg.damage = (u32)((f32)F5_PTR_GET(state_obj->spawn_def, MineSpawnDef)->blast_damage * falloff);
                msg.knock.x = phys->pos.x - hitPos.x;
                msg.knock.y = phys->pos.y - hitPos.y;
                msg.knock.z = phys->pos.z - hitPos.z;
                vec3_normalize(&msg.knock);
                d = falloff * -20.0f;
                msg.knock.x *= d;
                msg.knock.y *= d;
                msg.knock.z *= d;
                if (is_player(&g_player_craft_mgr, id)) {
                    if (!(F5_PTR_GET(g_player_craft_mgr.player0, MinePlayerCtx)->flags & 4)) {
                        msg.knock.y -= 5.0f;
                    }
                    add_shake(F5_PTR_GET(g_player_craft_mgr.player0, MinePlayerCtx), &msg.knock, 0.5f, 1, 1);
                }
                actor_send_msg(id, ACTOR_MSG_DAMAGE, &msg);
            }
        }
        id = actor_list_iter_next(&iter);
    }

    id = static_obj_iter_collidable_first(&iter);
    while (id != INVALID_IDX_U16) {
        MineStaticEnt *ent = &F5_PTR_GET(g_actor_entries, MineStaticEnt)[(u16)id];
        f32 dx = phys->pos.x - ent->pos.x;
        f32 dy = phys->pos.y - ent->pos.y;
        f32 dz = phys->pos.z - ent->pos.z;
        d = sqrtf(dx * dx + dy * dy + dz * dz);
        d -= sqrtf(ent->radSq);
        if (d < rad) {
            f32 falloff = 1.0f;
            if (!(d < 0.0f)) {
                falloff -= (d * d) / (rad * rad);
            }
            msg.damage = (u32)((f32)F5_PTR_GET(state_obj->spawn_def, MineSpawnDef)->blast_damage * falloff);
            msg.knock.x = phys->pos.x - ent->pos.x;
            msg.knock.y = phys->pos.y - ent->pos.y;
            msg.knock.z = phys->pos.z - ent->pos.z;
            vec3_normalize(&msg.knock);
            d = falloff * 20.0f;
            msg.knock.x *= d;
            msg.knock.y *= d;
            msg.knock.z *= d;
            static_obj_apply_hit(id, &msg);
        }
        id = static_obj_iter_collidable_next(&iter);
    }

    shockwave_spawn(0x8002, phys, &phys->up_vec, 0, 0.0f, F5_PTR_GET(state_obj->spawn_def, MineSpawnDef)->blast_radius, 1.0f, 1.0f);
    sound_play_3d_weapon_sfx(phys, k_mine_detonate_sfx_ids[state_obj->variant]);
    return 0;
}

s32 actor_mine_update_state(MineStateData *state_obj, MineActor *actor_obj, f32 *event_data) {

    F5Vec3fPadded dir;
    F5Vec3fPadded step;
    MineRayHit hit;
    MinePose *phys = F5_PTR_GET(actor_obj->pose, MinePose);
    Vec3f *target = F5_PTR_GET(F5_PTR_GET(g_player_ship, MinePlayerShip)->pos, Vec3f);
    f32 dx, dy, dz, distSq;
    u8 state;

    dx = target->x - phys->pos.x;
    dir.x = dx;
    dy = target->y - phys->pos.y;
    dir.y = dy;
    dz = target->z - phys->pos.z;
    distSq = dx * dx + dy * dy + dz * dz;
    dir.z = dz;
    if (distSq > 0.0f) {
        state_obj->dist_to_player = sqrtf(distSq);
    } else {
        state_obj->dist_to_player = 0.001f;
    }

    if (F5_PTR_GET(state_obj->spawn_def, MineSpawnDef)->prox_radius > 0.0f && state_obj->dist_to_player < F5_PTR_GET(state_obj->spawn_def, MineSpawnDef)->prox_radius) {
        actor_mine_detonate(state_obj, actor_obj);
        actor_ai_on_death(F5_PTR_GET(state_obj->ai_ctx, void));
        return 0;
    }

    if (F5_PTR_GET(state_obj->spawn_def, MineSpawnDef)->pull_radius > 0.0f && F5_PTR_GET(state_obj->spawn_def, MineSpawnDef)->pull_speed > state_obj->dist_to_player) {
        MineSpawnDef *sub;
        f32 d;
        vec3_normalize(&dir);
        sub = F5_PTR_GET(state_obj->spawn_def, MineSpawnDef);
        d = sub->pull_radius - state_obj->dist_to_player;
        if (d < sub->pull_radius * 0.5f) {
            d = sub->pull_radius * 0.5f;
        }
        d = 1.0f - d / sub->pull_radius;
        d *= sub->pull_speed * (*event_data);
        phys->pos.x += dir.x * d;
        phys->pos.y += dir.y * d;
        phys->pos.z += dir.z * d;
        if (state_obj->beep_played == 0 && state_obj->beep_timer > 0.5f) {
            sound_play_3d_weapon_sfx(phys, 0x3D);
            state_obj->beep_timer = 0.0f;
            state_obj->beep_played = 1;
        }
    } else {
        state_obj->beep_timer += *event_data;
        state_obj->beep_played = 0;
    }

    state = state_obj->mine_state;
    switch (state) {
        case MINE_STATE_IDLE:
            if (F5_PTR_GET(state_obj->spawn_def, MineSpawnDef)->has_weapon != 0) {
                ai_acquire_target(F5_PTR_GET(state_obj->ai_ctx, void), 5, 0, 10.0f);
                state_obj->mine_state = MINE_STATE_ACTIVE;
            }
            goto do_update;
        case MINE_STATE_ACTIVE:
            ai_movement_update(F5_PTR_GET(state_obj->ai_ctx, void), *event_data);
            if (F5_PTR_GET(state_obj->spawn_def, MineSpawnDef)->has_weapon != 0) {
                ai_acquire_target(F5_PTR_GET(state_obj->ai_ctx, void), 5, 0, *event_data);
                state_obj->mine_state = state;
                if (F5_PTR_GET(state_obj->spawn_def, MineSpawnDef)->turn_rate > 0.0f) {
                    MineSpawnDef *sub;
                    state_obj->turn_limit = F5_PTR_GET(state_obj->spawn_def, MineSpawnDef)->turn_rate;
                    actor_mine_aim_at_target(state_obj, actor_obj);
                    sub = F5_PTR_GET(state_obj->spawn_def, MineSpawnDef);
                    pose_set_euler(F5_PTR_GET(actor_obj->pose, MinePose), sub->rot_x + state_obj->aim_pitch, sub->rot_y + state_obj->aim_yaw, sub->rot_z);
                }
                if (ai_is_target_in_alt_cone(F5_PTR_GET(state_obj->ai_ctx, void), 0) != 0) {
                    ai_update_weapon(F5_PTR_GET(state_obj->ai_ctx, void), *event_data, 0.0f, 0);
                }
            }
        do_update:
            actor_mine_update_sfx(state_obj, phys, (MineSfxEvent *)event_data);
            return 1;
        case MINE_STATE_FALLING:
            if (g_has_heightmap_terrain == 0) {
                state_obj->mine_state = 1;
                break;
            }
            phys->vel.y += (*event_data) * 5.0f;
            step.x = phys->vel.x * (*event_data);
            step.y = phys->vel.y * (*event_data);
            step.z = phys->vel.z * (*event_data);
            if (terrain_raycast(phys, &step, &hit, 0xFF) != 0) {
                phys->pos.y = hit.y - state_obj->bound_radius;
                state_obj->mine_state = 1;
                break;
            }
            phys->pos.x += step.x;
            phys->pos.y += step.y;
            phys->pos.z += step.z;
            actor_mine_update_sfx(state_obj, phys, (MineSfxEvent *)event_data);
            break;
    }
    return 1;
}

f32 actor_mine_calc_yaw_to_target(f32 *current_pose, f32 *target_pose) {
    f32 to_target[0x10];
    f32 fwd_xz[0x10];
    f32 yaw;

    to_target[1] = 0.0f;
    to_target[0] = target_pose[0] - current_pose[0];
    to_target[2] = target_pose[2] - current_pose[2];
    vec3_normalize(to_target);
    fwd_xz[1] = 0.0f;
    fwd_xz[0] = current_pose[3];
    fwd_xz[2] = current_pose[5];
    vec3_normalize(fwd_xz);
    yaw = (1.0f - ((to_target[0] * fwd_xz[0]) + (to_target[2] * fwd_xz[2]))) * 90.0f;
    if (((to_target[2] * fwd_xz[0]) - (to_target[0] * fwd_xz[2])) > 0.0f) {
        yaw = -yaw;
    }
    return yaw;
}

void actor_mine_ai_init(MineActor *ai_state) {
    MineStateData *mine_state = F5_PTR_GET(ai_state->state, MineStateData);
    f32 zero = 0.0f;

    mine_state->aim_pitch = zero;
    mine_state->aim_yaw = zero;
    mine_state->turn_limit = 10.0f;
    ai_weapon_init_from_script(F5_PTR_GET(ai_state->ai_ctx, void), &actor_mine_fire_laser, 0, 200.0f, 450.0f, zero);
    switch (ai_get_faction(F5_PTR_GET(ai_state->ai_ctx, void))) {
    case AI_FACTION_ALLY:
        actor_list_add(g_entity_type_lists.list_ally_a, ai_state);
        actor_list_add(g_entity_type_lists.list_ally_b, ai_state);
        break;
    case AI_FACTION_ENEMY:
        actor_list_add(g_entity_type_lists.list_enemy_a, ai_state);
        actor_list_add(g_entity_type_lists.list_enemy_b, ai_state);
        break;
    default:
        actor_list_add(g_entity_type_lists.list_neutral_a, ai_state);
        actor_list_add(g_entity_type_lists.list_neutral_b, ai_state);
        break;
    }
    actor_list_add(g_entity_type_lists.list_collidable, ai_state);
    mine_state->beep_played = 0;
    mine_state->mine_state = 1;
    mine_state->beep_timer = 1.0f;
    if (F5_PTR_GET(mine_state->spawn_def, MineSpawnDef)->drop_to_ground != 0) {
        mine_state->mine_state = 3;
    }
}

void actor_mine_update_sfx(MineStateData *sfx_state, MinePose *pose, MineSfxEvent *event_data) {

    Vec3f *actor_pos;
    f32 dx;
    f32 rad_sq;
    f32 dist_sq;
    f32 dz2;
    f32 dz;
    Vec3f *listener_pos;
    MinePose *pose_ptr;
    f32 rad;
    MineSfxEntry *sfx_entry;
    f32 dy2;
    f32 vy;
    f32 py;
    f32 sq;
    f32 dx_tmp;

    listener_pos = F5_PTR_GET(event_data->listener_pos, Vec3f);
    {
        sfx_entry = &k_actor_sfx_table[k_mine_loop_sfx_ids[sfx_state->variant]];
        actor_pos = &pose->pos;
        dx_tmp = actor_pos->x - listener_pos->x;
        dx = dx_tmp;
        py = actor_pos->y;
        vy = listener_pos->y;
        dx *= dx;
        dz = py - vy;
    }
    sq = dz * dz;
    dz = actor_pos->z - listener_pos->z;
    dy2 = sq;
    rad = sfx_entry->max_dist;
    sq = dz * dz;
    dz2 = sq;
    do {
        rad_sq = rad * rad;
    } while (0);
    dx = dx + dy2;
    dist_sq = dx + dz2;
    if (sfx_state->sfx_active != 0) {
        /* Lever 30/38/44: zero-byte dead conflict injection (no stores) for FP greg allocation */
        {
            u32 dead_tag = ((u32)sfx_state) ^ 3U;
            if ((dead_tag << 1) & 1U) {
                f32 *dead_f = ((f32 *)pose) + dead_tag;
                f32 c0 = dead_f[0];
                f32 c1 = dead_f[1];
                f32 c2 = dead_f[2];
                f32 c3 = dead_f[3];
                rad_sq = (c0 + c1 + c2 + c3) + rad_sq;
            }
        }
        {
            u32 dead_tag = ((u32)pose) ^ 3U;
            if ((dead_tag << 1) & 1U) {
                f32 *dead_f = ((f32 *)pose) + dead_tag;
                dz = dead_f[0] * dead_f[6];
                {
                    f32 u0 = dead_f[1];
                    f32 u1 = dead_f[2];
                    rad_sq = ((u0 * u1) + (u0 + u1)) + dz;
                }
            }
        }
        if (dist_sq > (rad_sq + 50.0f)) {
            sfx_state->sfx_active = 0;
            sndRemoveEmitter(sfx_state->sfx_emitter);
            return;
        }
        sound_emitter_update_actor(sfx_state->sfx_emitter, pose, &pose->vel, k_mine_loop_sfx_ids[sfx_state->variant]);
        return;
    }
    pose_ptr = pose;
    dx = dist_sq;
    if (dx < rad_sq) {
        sfx_state->sfx_active = 1;
        sound_emitter_start_actor(sfx_state->sfx_emitter, pose_ptr, &pose_ptr->vel, k_mine_loop_sfx_ids[sfx_state->variant]);
    }
}
