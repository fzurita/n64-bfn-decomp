/* Merged Pure-C TU: overlay/actors/actor_turret (8 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "f5_shared_types.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

typedef enum TurretCombatState {
    TURRET_STATE_IDLE      = 1,
    TURRET_STATE_ACTIVE    = 2,
    TURRET_STATE_DYING     = 3,
    TURRET_STATE_DESTROYED = 4
} TurretCombatState;

typedef struct {
    f32 m[9];
    Vec3f pos;
} Mtx3x4;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    f32 rest[6];
} TargetFrame;

typedef struct HobDagNode {
    /* 0x00 */ s32 flags;
    /* 0x04 */ F5_PTR_CELL(struct HobDagNode) parent;
    /* 0x08 */ u8 pad08[0x0C];
    /* 0x14 */ Mtx3x4 mtx;
} HobDagNode;

typedef struct {
    /* 0x00 */ u8 pad00[0x44];
    /* 0x44 */ u32 flags;
    /* 0x48 */ Vec3f piv;
    /* 0x54 */ Vec3f scale;
    /* 0x60 */ f32 rot[4];
    /* 0x70 */ Vec3f trans;
} TurretDagNode;

typedef struct {
    /* 0x00 */ u16 obj_type;
    /* 0x02 */ u8 pad02[0x1A];
    /* 0x1C */ f32 rot_x;
    /* 0x20 */ f32 rot_y;
    /* 0x24 */ f32 rot_z;
    /* 0x28 */ f32 scale_x;
    /* 0x2C */ u8 pad2C[0x24];
    /* 0x50 */ u8 lod_data[4];
    /* 0x54 */ u8 pad54[0x4C];
    /* 0xA0 */ f32 lead_factor;
    /* 0xA4 */ u8 padA4[0x04];
    /* 0xA8 */ f32 homing_str;
    /* 0xAC */ f32 turn_rate;
    /* 0xB0 */ f32 maxYaw;
    /* 0xB4 */ f32 maxPitch;
} TurretSpawnDef;

typedef struct {
    /* 0x000 */ u8 pad00[0x08];
    /* 0x008 */ u32 flags;
    /* 0x00C */ u8 pad0C[0x224];
    /* 0x230 */ F5_PTR_CELL(TurretSpawnDef) spawn_def;
    /* 0x234 */ Vec3f pos;
    /* 0x240 */ u8 pad240[0x18];
    /* 0x258 */ u8 vel[4];
} TurretAiCtx;

typedef struct {
    /* 0x00 */ u8 pad00[0x3C];
    /* 0x3C */ f32 model_scale;
    /* 0x40 */ u8 pad40[0x10];
    /* 0x50 */ f32 bound_radius;
} TurretModelDef;

typedef struct {
    /* 0x00 */ u8 pad00[0x04];
    /* 0x04 */ u8 world_mtx[0x30];
} TurretMtxBuf;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(TurretModelDef) model_def;
    /* 0x04 */ F5_PTR_CELL(void) lod_info;
    /* 0x08 */ u16 flags;
    /* 0x0A */ u8 pad0A[0x04];
    /* 0x0E */ u16 sector_id;
    /* 0x10 */ u8 pad10[0x0C];
    /* 0x1C */ F5_PTR_CELL(TurretMtxBuf) mtx_buf;
} TurretModelInst;

typedef struct {
    s32 proj_id;
} TurretDamageMsg;

typedef union {
    F5_PTR_CELL(TurretSpawnDef) p;
    u16 u;
} TurretSpawnPtr;

typedef struct {
    /* 0x00 */ TurretSpawnPtr spawn_def;
    /* 0x04 */ F5_PTR_CELL(TurretAiCtx) ai_ctx;
    /* 0x08 */ u8 state;
    /* 0x09 */ u8 variant;
    /* 0x0A */ u8 death_pops;
    /* 0x0B */ u8 is_missile;
    /* 0x0C */ u8 barrel_idx;
    /* 0x0D */ u8 sfx_active;
    /* 0x0E */ u8 pad0E[2];
    /* 0x10 */ u8 sfx_emitter[0x44];
    /* 0x54 */ f32 prev_yaw;
    /* 0x58 */ f32 stop_timer;
    /* 0x5C */ f32 bound_radius;
    /* 0x60 */ f32 model_scale;
    /* 0x64 */ u8 light_state[4];
    /* 0x68 */ s32 hardpoints[4];
    /* 0x78 */ f32 yaw;
    /* 0x7C */ f32 pitch;
    /* 0x80 */ f32 turn_limit;
    /* 0x84 */ f32 recoil;
    /* 0x88 */ F5_PTR_CELL(HobDagNode) yaw_bone;
    /* 0x8C */ F5_PTR_CELL(HobDagNode) pitch_bone;
    /* 0x90 */ F5_PTR_CELL(HobDagNode) barrel_bone;
    /* 0x94 */ F5_PTR_CELL(TurretDagNode) yaw_node;
    /* 0x98 */ F5_PTR_CELL(TurretDagNode) pitch_node;
    /* 0x9C */ F5_PTR_CELL(TurretDagNode) barrel_node;
} TurretState;

typedef struct {
    /* 0x00 */ s32 actor_flags;
    /* 0x04 */ F5_PTR_CELL(TurretState) state;
    /* 0x08 */ F5_PTR_CELL(Vec3f) pose;
    /* 0x0C */ F5_PTR_CELL(TurretModelInst) model_inst;
    /* 0x10 */ F5_PTR_CELL(TurretAiCtx) ai_ctx;
    /* 0x14 */ s32 actor_id;
    /* 0x18 */ u8 pad18[7];
    /* 0x1F */ u8 list_count;
    /* 0x20 */ s32 list_ids[4];
} TurretActor;

typedef struct {
    s16 msg_type;
    s32 target_id;
    f32 accel;
    f32 delay;
    f32 turn_rate;
    f32 homing_str;
    u8 missile_mode;
    u8 pad[0x27];
} TurretMissileMsg;

typedef union {
    u8 raw[0x40];
    TurretMissileMsg b;
} TurretHomingMsg;

typedef struct {
    s32 list_0;
    s32 list_enemy_a;
    u8 pad08[8];
    s32 list_ally_a;
    u8 pad14[8];
    s32 list_neutral_a;
    u8 pad20[8];
    s32 list_prop;
    u8 pad2C[0x18];
    s32 list_collidable;
    s32 list_enemy_b;
    s32 list_ally_b;
    s32 list_neutral_b;
} TurretEntityLists;

typedef struct {
    s32 sfx_hdr;
    f32 max_dist;
    u8 pad08[0x10];
} TurretSfxEntry;

typedef struct {
    f32 dt;
    F5_PTR_CELL(Vec3f) cam_pos;
} TurretSfxCamArg;

typedef struct {
    Vec3f pos;
    f32 radSq;
} Sphere;

extern u8 g_current_level_id;
extern s32 k_turret_fire_sfx_ids[];
extern s32 k_turret_missile_scale;
extern s32 g_entity_list_targetable;
extern const s32 k_turret_turn_sfx_ids[];
extern TurretSfxEntry k_actor_sfx_table[];
extern s32 k_turret_explode_sfx_ids[];
extern s32 g_entity_list_shields;

extern f32 math_acos_via_asin_complement(f32);
extern f32 vec3_normalize(void *);
extern f32 three_component_dot_product(void *, void *);
extern void c_memcpy(void *, void *, s32);
extern void hob_inst_get_hardpoint_indexed(void *, s32, s32, void *, void *, void *, s32);
extern s32 ai_is_target_in_cone(void *, void *);
extern void *ai_get_target_pose(void *, void *);
extern void ai_predict_target_pos(void *, void *, f32, Vec3f *);
extern void mtx34_mul(void *, void *, void *);
extern void mtx34_transform_point(void *, void *, void *);
extern f32 actor_turret_calc_pitch_to_target(TargetFrame *, TargetFrame *);
extern void model_asset_load_by_name(const char *);
extern TurretModelInst *hob_inst_create(const char *, s32);
extern s32 hob_inst_get_hardpoint_count(void *, const char *, s32 *);
extern HobDagNode *hob_inst_find_node_by_name(void *, const char *, F5_PTR_CELL(TurretDagNode) *);
extern void actor_ai_create(F5_PTR_CELL(TurretAiCtx) *, TurretActor *, void *, s32, void (*)(void), s32);
extern void actor_ai_update_sector(TurretAiCtx *);
extern void model_apply_lighting(void *, u8 *, void *, void *);
extern void sndRemoveEmitter(u8 *);
extern void actor_ai_destroy(F5_PTR_CELL(TurretAiCtx) *);
extern void hob_inst_destroy(void *);
extern s32 actor_ai_check_active(TurretAiCtx *);
extern void actor_destroy(s32);
extern s32 hob_inst_submit_visible(void *, void *, s32, f32, s32);
extern s32 model_update_dynamic_lighting(void *, s32);
extern void weapon_hit_fx_spawn(void *, s32);
extern s32 ai_apply_damage(TurretAiCtx *, void *);
extern void dust_cloud_emitter_spawn(Vec3f *, s32, f32, f32, f32, f32);
extern s32 fx_rand_int(void);
extern void ai_turn_toward_lead_target(TurretAiCtx *, void *, f32, f32);
extern void ai_apply_aim_spread(TurretAiCtx *, void *, s32);
extern s32 ai_fire_projectile(TurretAiCtx *, s32, void *, void *, s32, f32, f32);
extern s32 ai_get_target_id(void *);
extern void actor_send_msg(s32, s32, void *);
extern s32 ai_check_line_of_fire(TurretAiCtx *, void *, s32, f32 *);
extern s32 ai_get_hp();
extern F5_RET_ABI(s16, s32) ai_get_faction();
extern void ai_weapon_init_from_script(void *, void *, s32, f32, f32, f32);
extern s32 sound_emitter_start_actor(void *, void *, void *, s32);
extern void ai_acquire_target(void *, s32, s32, f32);
extern void pose_set_euler(Vec3f *, f32, f32, f32);
extern s32 ai_is_target_in_alt_cone(void *, TargetFrame *);
extern void ai_update_weapon(void *, f32, f32, s32);
extern f32 fx_rand_float(void);
extern void spark_arc_spawn_simple(s32, Vec3f *, f32);
extern void explosion_spawn(Vec3f *, f32, s32, f32, s32);
extern Sphere *hob_inst_get_bounds(TurretModelInst *);
extern void debris_chunks_spawn_random(Vec3f *, f32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32);
extern void rot_matrix_angle_scaled_call(void *, f32);
void actor_turret_ai_init(TurretActor *actor);
s32 actor_turret_update_state(TurretState *state, TurretActor *actor, f32 *delta_time);

extern u8 g_entity_type_lists[];
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void mtx34_apply_quat(void *, void *);
extern s32 actor_list_remove(u32, void *);
extern u32 actor_list_add(u32, void *);
extern s32 sound_play_3d_weapon_sfx(void *, s32);
extern s32 hob_inst_set_destroyed_lod(void *);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);

f32 actor_turret_calc_pitch_to_target(TargetFrame *current_pose, TargetFrame *target_pose) {
    F5Vec3fPadded to_target;
    F5Vec3fPadded flat_dir;
    f32 fwd_y;
    f32 pitch_deg;

    to_target.x = target_pose->pos.x - current_pose->pos.x;
    to_target.y = target_pose->pos.y - current_pose->pos.y;
    to_target.z = target_pose->pos.z - current_pose->pos.z;
    vec3_normalize(&to_target);
    fwd_y = current_pose->fwd.y;
    if (fabsf(fwd_y) == 1.0f) {
        flat_dir.y = fwd_y;
        flat_dir.x = flat_dir.z = 0.0f;
    } else {
        pitch_deg = sqrtf(to_target.x * to_target.x + to_target.z * to_target.z);
        if (pitch_deg == 0.0f) {
            f32 sign_y = 1.0f;
            flat_dir.x = flat_dir.z = 0.0f;
            if (fwd_y < 0.0f) {
                sign_y = -1.0f;
            }
            flat_dir.y = sign_y;
        } else {
            flat_dir.y = fwd_y;
            flat_dir.x = to_target.x * pitch_deg;
            flat_dir.z = to_target.z * pitch_deg;
            vec3_normalize(&flat_dir);
        }
    }
    pitch_deg = math_acos_via_asin_complement(three_component_dot_product(&to_target, &flat_dir)) * RAD2DEG_F;
    if (to_target.y > flat_dir.y) {
        pitch_deg = -pitch_deg;
    }
    return pitch_deg;
}

static inline void get_node_mtx(HobDagNode *node, Mtx3x4 *outMtx) {
    Mtx3x4 work_mtx[2];
    s32 idx = 0;

    if (F5_PTR_GET(node->parent, struct HobDagNode) == NULL) {
        c_memcpy(outMtx, &node->mtx, sizeof(Mtx3x4));
    } else {
        Mtx3x4 *src = &node->mtx;
        node = F5_PTR_GET(node->parent, struct HobDagNode);
        do {
            Mtx3x4 *dst = outMtx;
            if (F5_PTR_GET(node->parent, struct HobDagNode) != NULL) {
                idx++;
                dst = &work_mtx[idx & 1];
            }
            mtx34_mul(&node->mtx, src, dst);
            src = dst;
            node = F5_PTR_GET(node->parent, struct HobDagNode);
        } while (node != NULL);
    }
}

static inline void compute_bone_pos(HobDagNode *node, TurretDagNode *attach, Vec3f *outPos) {
    Mtx3x4 mtx;

    get_node_mtx(node, &mtx);
    if (attach->flags & 1) {
        mtx34_transform_point(&mtx, &attach->piv, outPos);
    } else {
        outPos->x = mtx.pos.x;
        outPos->y = mtx.pos.y;
        outPos->z = mtx.pos.z;
    }
}

static inline f32 calc_yaw(TargetFrame *frame, Vec3f *targetPos) {
    Vec3f toTarget;
    Vec3f fwd;
    f32 dot;
    f32 cross;
    f32 yaw;

    toTarget.x = targetPos->x - frame->pos.x;
    toTarget.y = 0.0f;
    toTarget.z = targetPos->z - frame->pos.z;
    vec3_normalize(&toTarget);

    fwd.x = frame->fwd.x;
    fwd.y = 0.0f;
    fwd.z = frame->fwd.z;
    vec3_normalize(&fwd);

    dot = toTarget.x * fwd.x + toTarget.z * fwd.z;
    yaw = (1.0f - dot) * 90.0f;
    cross = toTarget.z * fwd.x - toTarget.x * fwd.z;
    if (cross > 0.0f) {
        yaw = -yaw;
    }
    return yaw;
}

void actor_turret_aim_at_target(TurretState *turret, TurretActor *target_info) {
    TargetFrame frame;
    Vec3f target_vel;
    Vec3f predicted_pos;

    if (turret->variant == 4) {
        c_memcpy(&frame, F5_PTR_GET(target_info->pose, void), sizeof(TargetFrame));
    } else {
        hob_inst_get_hardpoint_indexed(F5_PTR_GET(target_info->model_inst, void), 0, 0, turret->hardpoints, &frame, 0, 0);
    }

    if (ai_is_target_in_cone(F5_PTR_GET(turret->ai_ctx, void), &frame) != 0) {
        void *target_pose = ai_get_target_pose(F5_PTR_GET(turret->ai_ctx, void), &target_vel);
        f32 yaw;
        f32 pitch;

        ai_predict_target_pos(F5_PTR_GET(target_info->pose, void), target_pose, 350.0f, &predicted_pos);

        if (turret->is_missile != 0) {
            compute_bone_pos(F5_PTR_GET(turret->yaw_bone, HobDagNode), F5_PTR_GET(turret->yaw_node, TurretDagNode), &frame.pos);
        } else if (turret->variant != 4) {
            compute_bone_pos(F5_PTR_GET(turret->pitch_bone, HobDagNode), F5_PTR_GET(turret->pitch_node, TurretDagNode), &frame.pos);
        }

        yaw = calc_yaw(&frame, &predicted_pos);
        if (fabsf(yaw) > turret->turn_limit) {
            yaw = (yaw < 0.0f) ? -turret->turn_limit : turret->turn_limit;
        }

        pitch = actor_turret_calc_pitch_to_target(&frame, (TargetFrame *)&predicted_pos);
        if (fabsf(pitch) > turret->turn_limit) {
            f32 limit = turret->turn_limit;
            if (pitch < 0.0f) {
                limit = -limit;
            }
            pitch = limit;
        }

        if (turret->variant == 4) {
            if (yaw > 0.0f && (turret->yaw += yaw) > F5_PTR_GET(turret->spawn_def.p, TurretSpawnDef)->maxYaw) {
                turret->yaw = F5_PTR_GET(turret->spawn_def.p, TurretSpawnDef)->maxYaw;
            } else if (yaw < 0.0f && (turret->yaw += yaw) < -F5_PTR_GET(turret->spawn_def.p, TurretSpawnDef)->maxYaw) {
                turret->yaw = -F5_PTR_GET(turret->spawn_def.p, TurretSpawnDef)->maxYaw;
            }

            if (pitch > 0.0f && (turret->pitch += pitch) > F5_PTR_GET(turret->spawn_def.p, TurretSpawnDef)->maxPitch) {
                turret->pitch = F5_PTR_GET(turret->spawn_def.p, TurretSpawnDef)->maxPitch;
            } else if (yaw < 0.0f && (turret->pitch += pitch) < -F5_PTR_GET(turret->spawn_def.p, TurretSpawnDef)->maxPitch) {
                turret->pitch = -F5_PTR_GET(turret->spawn_def.p, TurretSpawnDef)->maxPitch;
            }
        } else {
            if (yaw > 0.0f && (turret->yaw += yaw) > 180.0f) {
                turret->yaw -= 360.0f;
            } else if (yaw < 0.0f && (turret->yaw += yaw) < -180.0f) {
                turret->yaw += 360.0f;
            }

            if (pitch > 0.0f && (turret->pitch += pitch) > 45.0f) {
                turret->pitch = 45.0f;
            } else if (pitch < 0.0f && (turret->pitch += pitch) < -5.0f) {
                turret->pitch = -5.0f;
            }
        }
    }
}

s32 actor_turret_handler(TurretActor *actor, u16 msg_id, void *event_data) {
    extern void matrix_identity_init(void *);
    extern void actor_entry_mark_dead(TurretActor *);

    TurretState *state = F5_PTR_GET(actor->state, TurretState);

    switch (msg_id) {
    case ACTOR_MSG_PRELOAD:
        switch (((TurretSpawnDef *)event_data)->obj_type) {
        case LEVEL_OBJ_TURRET_LASER:
            model_asset_load_by_name("MtLaser");
            break;
        case LEVEL_OBJ_TURRET_LASER_WALL:
            model_asset_load_by_name("MtLaserW");
            break;
        case LEVEL_OBJ_TURRET_LASER_SPACE:
            model_asset_load_by_name("MtLaserS");
            break;
        case LEVEL_OBJ_TURRET_MISSILE:
            model_asset_load_by_name("MtMissl");
            break;
        case LEVEL_OBJ_TURRET_MISSILE_WALL:
            model_asset_load_by_name("MtMisslW");
            break;
        case LEVEL_OBJ_TURRET_QUAD_LASER:
            model_asset_load_by_name("quadlsr01");
            break;
        }
        return 1;
    case ACTOR_MSG_INIT: {
        TurretModelInst *model_inst;
        TurretModelDef *model_def;
        f32 scale;
        TurretSpawnDef *spawn_def = (TurretSpawnDef *)event_data;

        F5_PTR_SET(state->spawn_def.p, TurretSpawnDef, spawn_def);
        switch (spawn_def->obj_type) {
        case LEVEL_OBJ_TURRET_LASER:
            state->variant = 0;
            state->is_missile = 0;
            F5_PTR_SET(actor->model_inst, TurretModelInst, hob_inst_create("mtlaser", 0));
            break;
        case LEVEL_OBJ_TURRET_LASER_WALL:
            state->variant = 1;
            state->is_missile = 0;
            F5_PTR_SET(actor->model_inst, TurretModelInst, hob_inst_create("mtlaserw", 0));
            break;
        case LEVEL_OBJ_TURRET_LASER_SPACE:
            state->variant = 0;
            state->is_missile = 0;
            F5_PTR_SET(actor->model_inst, TurretModelInst, hob_inst_create("mtlasers", 0));
            break;
        case LEVEL_OBJ_TURRET_MISSILE:
            state->variant = 2;
            state->is_missile = 1;
            F5_PTR_SET(actor->model_inst, TurretModelInst, hob_inst_create("mtmissl", 0));
            break;
        case LEVEL_OBJ_TURRET_MISSILE_WALL:
            state->variant = 3;
            state->is_missile = 1;
            F5_PTR_SET(actor->model_inst, TurretModelInst, hob_inst_create("mtmisslw", 0));
            break;
        case LEVEL_OBJ_TURRET_QUAD_LASER:
            state->variant = 4;
            state->is_missile = 0;
            F5_PTR_SET(actor->model_inst, TurretModelInst, hob_inst_create("quadlsr01", 0));
            break;
        default:
            F5_PTR_SET(actor->model_inst, TurretModelInst, NULL);
            break;
        }
        model_inst = F5_PTR_GET(actor->model_inst, TurretModelInst);
        model_def = F5_PTR_GET(model_inst->model_def, TurretModelDef);
        scale = model_def->model_scale * spawn_def->scale_x;
        state->model_scale = scale;
        F5_PTR_SET(model_inst->lod_info, void, spawn_def->lod_data);
        model_inst->flags |= 8;
        state->bound_radius = scale * model_def->bound_radius;
        hob_inst_get_hardpoint_count(model_inst, "gn1", &state->hardpoints[0]);
        hob_inst_get_hardpoint_count(F5_PTR_GET(actor->model_inst, TurretModelInst), "gn2", &state->hardpoints[1]);
        hob_inst_get_hardpoint_count(F5_PTR_GET(actor->model_inst, TurretModelInst), "gn3", &state->hardpoints[2]);
        hob_inst_get_hardpoint_count(F5_PTR_GET(actor->model_inst, TurretModelInst), "gn4", &state->hardpoints[3]);
        if (state->is_missile != 0) {
            F5_PTR_SET(state->yaw_bone, HobDagNode, hob_inst_find_node_by_name(F5_PTR_GET(actor->model_inst, TurretModelInst), "Turret", &state->yaw_node));
            F5_PTR_SET(state->barrel_bone, HobDagNode, NULL);
            F5_PTR_SET(state->pitch_bone, HobDagNode, NULL);
            F5_PTR_SET(state->barrel_node, TurretDagNode, NULL);
            F5_PTR_SET(state->pitch_node, TurretDagNode, NULL);
        } else if (state->variant != 4) {
            F5_PTR_SET(state->yaw_bone, HobDagNode, hob_inst_find_node_by_name(F5_PTR_GET(actor->model_inst, TurretModelInst), "Turret2", &state->yaw_node));
            F5_PTR_SET(state->pitch_bone, HobDagNode, hob_inst_find_node_by_name(F5_PTR_GET(actor->model_inst, TurretModelInst), "Turret1", &state->pitch_node));
            F5_PTR_SET(state->barrel_bone, HobDagNode, hob_inst_find_node_by_name(F5_PTR_GET(actor->model_inst, TurretModelInst), "Barrel", &state->barrel_node));
        } else {
            F5_PTR_SET(state->barrel_bone, HobDagNode, NULL);
            F5_PTR_SET(state->pitch_bone, HobDagNode, NULL);
            F5_PTR_SET(state->yaw_bone, HobDagNode, NULL);
            F5_PTR_SET(state->barrel_node, TurretDagNode, NULL);
            F5_PTR_SET(state->pitch_node, TurretDagNode, NULL);
            F5_PTR_SET(state->yaw_node, TurretDagNode, NULL);
        }
        actor_ai_create(&state->ai_ctx, actor, spawn_def, 0, actor_turret_ai_init, 0);
        actor_ai_update_sector(F5_PTR_GET(state->ai_ctx, TurretAiCtx));
        if (g_current_level_id == LEVEL_SEARCH_FOR_KAEL) {
            F5_PTR_GET(state->ai_ctx, TurretAiCtx)->flags &= ~0x20;
        }
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor->model_inst, TurretModelInst)->mtx_buf, TurretMtxBuf)->world_mtx, F5_PTR_GET(actor->pose, void), state->model_scale);
        model_apply_lighting(F5_PTR_GET(actor->model_inst, TurretModelInst), state->light_state, F5_PTR_GET(actor->pose, void), F5_PTR_GET(F5_PTR_GET(state->ai_ctx, TurretAiCtx)->spawn_def, void));
        return 1;
    }
    case ACTOR_MSG_FREE:
        if (state->sfx_active != 0) {
            sndRemoveEmitter(state->sfx_emitter);
        }
        actor_ai_destroy(&state->ai_ctx);
        hob_inst_destroy(F5_PTR_GET(actor->model_inst, TurretModelInst));
        return 1;
    case ACTOR_MSG_UPDATE:
        if (actor_turret_update_state(state, actor, event_data) == 0 || actor_ai_check_active(F5_PTR_GET(state->ai_ctx, TurretAiCtx)) == 0) {
            actor_destroy(actor->actor_id);
        }
        break;
    case ACTOR_MSG_DRAW:
        if (hob_inst_submit_visible(event_data, F5_PTR_GET(actor->model_inst, TurretModelInst), 0, state->bound_radius, 3) != 0) {
            model_update_dynamic_lighting(F5_PTR_GET(actor->model_inst, TurretModelInst), 0);
            if (state->is_missile == 0 && state->variant != 4) {
                Vec3f recoil_ofs;
                Vec3f *ofs_ptr = &recoil_ofs;
                f32 zero = 0.0f;
                void *mtx;
                TurretDagNode *node;

                recoil_ofs.y = zero;
                recoil_ofs.x = zero;
                recoil_ofs.z = -state->recoil * 0.1f;
                mtx = &F5_PTR_GET(state->barrel_bone, HobDagNode)->mtx;
                node = F5_PTR_GET(state->barrel_node, TurretDagNode);
                matrix_identity_init(mtx);
                if (node->flags & 1) {
                    vec3_add_inplace(mtx, -node->piv.x, -node->piv.y, -node->piv.z);
                }
                if (node->flags & 2) {
                    matrix_scale_mul(mtx, node->scale.x, node->scale.y, node->scale.z);
                }
                if (node->flags & 4) {
                    mtx34_apply_quat(mtx, node->rot);
                }
                vec3_add_inplace(mtx, recoil_ofs.x, ofs_ptr->y, ofs_ptr->z);
                switch (node->flags & 9) {
                case HOB_XFORM_TRANS_PIVOT:
                    vec3_add_inplace(mtx, node->trans.x + node->piv.x, node->trans.y + node->piv.y, node->trans.z + node->piv.z);
                    break;
                case HOB_XFORM_TRANS:
                    vec3_add_inplace(mtx, node->trans.x, node->trans.y, node->trans.z);
                    break;
                case HOB_XFORM_PIVOT:
                    vec3_add_inplace(mtx, node->piv.x, node->piv.y, node->piv.z);
                    break;
                }
            }
        }
        break;
    case ACTOR_MSG_DAMAGE: {
        TurretDamageMsg *dmg_msg = (TurretDamageMsg *)event_data;
        if (state->state != 3) {
            weapon_hit_fx_spawn(dmg_msg, 0);
            if (ai_apply_damage(F5_PTR_GET(state->ai_ctx, TurretAiCtx), dmg_msg) != 0) {
                s32 rand_val;
                Vec3f *pos = F5_PTR_GET(actor->pose, Vec3f);
                if (state->variant != 4) {
                    dust_cloud_emitter_spawn(pos, 0xFFFF, 16.0f, 5.0f, 1.5f, 0.4f);
                }
                rand_val = fx_rand_int();
                state->turn_limit = 0.0f;
                state->state = 3;
                state->death_pops = (rand_val % 3) + 4;
                if (state->sfx_active != 0) {
                    state->sfx_active = 0;
                    sndRemoveEmitter(state->sfx_emitter);
                }
                if (state->variant != 4) {
                    while (actor->list_count >= 3) {
                        actor_list_remove(actor->list_ids[actor->list_count - 1], actor);
                    }
                    actor_list_add(((TurretEntityLists *)g_entity_type_lists)->list_prop, actor);
                    actor_entry_mark_dead(actor);
                    F5_PTR_GET(state->ai_ctx, TurretAiCtx)->flags |= 2;
                }
            }
        }
        if (dmg_msg->proj_id != INVALID_IDX_U16) {
            actor_destroy(dmg_msg->proj_id);
        }
        break;
    }
    default:
        break;
    }
    return 1;
}

s32 actor_turret_fire_weapon(TurretActor *actor) {

    u8 hardpoint_pose[0x40];
    TurretMissileMsg missile_msg;
    F5Vec3fPadded laser_cfg;
    TurretHomingMsg homing_msg;
    f32 range_dist;
    f32 lead_factor;
    TurretState *state = F5_PTR_GET(actor->state, TurretState);

    if (state->is_missile != 0) {
        s32 proj_id;
        hob_inst_get_hardpoint_indexed(F5_PTR_GET(actor->model_inst, void), 0, 0, &state->hardpoints[0], hardpoint_pose, 0, 0);
        lead_factor = F5_PTR_GET(F5_PTR_GET(state->ai_ctx, TurretAiCtx)->spawn_def, TurretSpawnDef)->lead_factor;
        if (lead_factor > 0.0f) {
            ai_turn_toward_lead_target(F5_PTR_GET(state->ai_ctx, TurretAiCtx), hardpoint_pose, 60.0f, lead_factor);
        }
        ai_apply_aim_spread(F5_PTR_GET(state->ai_ctx, TurretAiCtx), hardpoint_pose, 0);
        proj_id = ai_fire_projectile(F5_PTR_GET(state->ai_ctx, TurretAiCtx), 0xA, hardpoint_pose, &k_turret_missile_scale, 1, 60.0f, range_dist);
        missile_msg.msg_type = 0;
        missile_msg.target_id = ai_get_target_id(F5_PTR_GET(actor->ai_ctx, TurretAiCtx));
        missile_msg.accel = 1.0f / 15.0f;
        missile_msg.delay = 0.0f;
        missile_msg.turn_rate = 0.0f;
        missile_msg.homing_str = -1.0f;
        missile_msg.missile_mode = 2;
        if (proj_id != INVALID_IDX_U16) {
            actor_send_msg(proj_id, ACTOR_MSG_CUSTOM_CMD, &missile_msg);
        }
        sound_play_3d_weapon_sfx(F5_PTR_GET(actor->pose, void), k_turret_fire_sfx_ids[state->variant]);
    } else {
        if (state->variant == 4) {
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(actor->model_inst, void), 0, 0, &state->hardpoints[state->barrel_idx++ & 3], hardpoint_pose, 0, 0);
        } else {
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(actor->model_inst, void), 0, 0, &state->hardpoints[0], hardpoint_pose, 0, 0);
        }
        lead_factor = F5_PTR_GET(F5_PTR_GET(state->ai_ctx, TurretAiCtx)->spawn_def, TurretSpawnDef)->lead_factor;
        if (lead_factor > 0.0f) {
            ai_turn_toward_lead_target(F5_PTR_GET(state->ai_ctx, TurretAiCtx), hardpoint_pose, 350.0f, lead_factor);
        }
        ai_apply_aim_spread(F5_PTR_GET(state->ai_ctx, TurretAiCtx), hardpoint_pose, 0);
        if (ai_check_line_of_fire(F5_PTR_GET(state->ai_ctx, TurretAiCtx), hardpoint_pose, 0, &range_dist) != 0) {
            if (state->variant != 4) {
                laser_cfg.x = laser_cfg.y = 0.5f;
                laser_cfg.z = 40.0f;
                ai_fire_projectile(F5_PTR_GET(state->ai_ctx, TurretAiCtx), (F5_PTR_GET(state->ai_ctx, TurretAiCtx)->flags & 0x20) ? 3 : 2, hardpoint_pose, &laser_cfg, 1, 350.0f, range_dist);
                state->recoil = 1.0f;
                sound_play_3d_weapon_sfx(F5_PTR_GET(actor->pose, void), k_turret_fire_sfx_ids[state->variant]);
            } else {
                s32 proj_id;
                laser_cfg.x = laser_cfg.y = 0.5f;
                laser_cfg.z = 40.0f;
                proj_id = ai_fire_projectile(F5_PTR_GET(state->ai_ctx, TurretAiCtx), (F5_PTR_GET(state->ai_ctx, TurretAiCtx)->flags & 0x20) ? 5 : 4, hardpoint_pose, &laser_cfg, 1, 350.0f * 1.2f, range_dist);
                {
                    TurretAiCtx *ai_ctx = F5_PTR_GET(state->ai_ctx, TurretAiCtx);
                    homing_msg.b.msg_type = 0;
                    homing_msg.b.target_id = ai_get_target_id(ai_ctx);
                }
                homing_msg.b.homing_str = F5_PTR_GET(state->spawn_def.p, TurretSpawnDef)->homing_str;
                homing_msg.b.turn_rate = F5_PTR_GET(state->spawn_def.p, TurretSpawnDef)->turn_rate;
                if (homing_msg.b.turn_rate <= 0.1f) {
                    homing_msg.b.turn_rate = 0.1f;
                }
                actor_send_msg(proj_id, ACTOR_MSG_CUSTOM_CMD, &homing_msg);
            }
        }
    }
    return 0;
}

void actor_turret_ai_init(TurretActor *actor) {
    extern void actor_entry_mark_dead();

    TurretState *init_state = F5_PTR_GET(actor->state, TurretState);
    f32 zero = 0.0f;

    init_state->sfx_active = 0;
    init_state->pitch = zero;
    init_state->yaw = zero;
    init_state->turn_limit = 10.0f;
    init_state->recoil = zero;
    init_state->prev_yaw = zero;
    init_state->stop_timer = zero;
    if (ai_get_hp(F5_PTR_GET(actor->ai_ctx, TurretAiCtx)) <= 0) {
        init_state->state = 4;
        hob_inst_set_destroyed_lod(F5_PTR_GET(actor->model_inst, void));
        actor_list_add(g_entity_list_targetable, actor);
        actor_entry_mark_dead(actor);
        return;
    }
    ai_weapon_init_from_script(F5_PTR_GET(actor->ai_ctx, TurretAiCtx), &actor_turret_fire_weapon, 0, 350.0f, 450.0f, zero);
    switch (ai_get_faction(F5_PTR_GET(actor->ai_ctx, TurretAiCtx))) {
    case AI_FACTION_ALLY:
        actor_list_add(((TurretEntityLists *)g_entity_type_lists)->list_ally_a, actor);
        actor_list_add(((TurretEntityLists *)g_entity_type_lists)->list_ally_b, actor);
        break;
    case AI_FACTION_ENEMY:
        actor_list_add(((TurretEntityLists *)g_entity_type_lists)->list_enemy_a, actor);
        actor_list_add(((TurretEntityLists *)g_entity_type_lists)->list_enemy_b, actor);
        break;
    default:
        actor_list_add(((TurretEntityLists *)g_entity_type_lists)->list_ally_a, actor);
        actor_list_add(((TurretEntityLists *)g_entity_type_lists)->list_neutral_b, actor);
        break;
    }
    actor_list_add(((TurretEntityLists *)g_entity_type_lists)->list_collidable, actor);
    init_state->state = 1;
    init_state->barrel_idx = 0;
}

void actor_turret_update_turn_sfx(TurretState *sfx_state, TurretSfxCamArg *camera_arg) {
    TurretAiCtx *ai_ctx;
    Vec3f *cam_pos;
    Vec3f *turret_pos;
    f32 dist_sq;
    f32 delta;
    f32 max_dist;

    TurretSfxEntry *entry = &k_actor_sfx_table[k_turret_turn_sfx_ids[sfx_state->variant]];
    ai_ctx = F5_PTR_GET(sfx_state->ai_ctx, TurretAiCtx);
    cam_pos = F5_PTR_GET(camera_arg->cam_pos, Vec3f);
    turret_pos = &ai_ctx->pos;
    dist_sq = turret_pos->x - cam_pos->x;
    dist_sq *= dist_sq;
    delta = turret_pos->y - cam_pos->y;
    dist_sq += delta * delta;
    delta = turret_pos->z - cam_pos->z;
    dist_sq += delta * delta;
    max_dist = entry->max_dist;
    if (dist_sq <= max_dist * max_dist + 50.0f) {
        if (fabsf(sfx_state->yaw - sfx_state->prev_yaw) < 2.0f) {
            sfx_state->stop_timer += camera_arg->dt;
            if (sfx_state->sfx_active != 0 && sfx_state->stop_timer >= 0.2f) {
                sfx_state->sfx_active = 0;
                sndRemoveEmitter(sfx_state->sfx_emitter);
            }
        } else {
            sfx_state->stop_timer = 0.0f;
            if (sfx_state->sfx_active == 0) {
                sound_emitter_start_actor(sfx_state->sfx_emitter, turret_pos, ai_ctx->vel, k_turret_turn_sfx_ids[sfx_state->variant]);
                sfx_state->sfx_active = 1;
            }
        }
    } else {
        if (sfx_state->sfx_active != 0) {
            sfx_state->sfx_active = 0;
            sndRemoveEmitter(sfx_state->sfx_emitter);
        }
        sfx_state->stop_timer = 0.0f;
    }
    sfx_state->prev_yaw = sfx_state->yaw;
}

static inline void build_dag_mtx(TurretDagNode *node, void *mtx, f32 rx, f32 ry, f32 rz) {
    extern void matrix_identity_init(void *);

    matrix_identity_init(mtx);
    if (node->flags & 1) {
        vec3_add_inplace(mtx, -node->piv.x, -node->piv.y, -node->piv.z);
    }
    if (node->flags & 2) {
        matrix_scale_mul(mtx, node->scale.x, node->scale.y, node->scale.z);
    }
    if (node->flags & 4) {
        mtx34_apply_quat(mtx, node->rot);
    }
    if (rx != 0.0f) {
        sincos_rotate_buffer_scaled(mtx, rx);
    }
    if (ry != 0.0f) {
        rot_matrix_angle_neg_call(mtx, ry);
    }
    if (rz != 0.0f) {
        rot_matrix_angle_neg_call(mtx, rz);
    }
    switch (node->flags & 9) {
        case HOB_XFORM_TRANS_PIVOT:
            vec3_add_inplace(mtx, node->trans.x + node->piv.x, node->trans.y + node->piv.y, node->trans.z + node->piv.z);
            break;
        case HOB_XFORM_TRANS:
            vec3_add_inplace(mtx, node->trans.x, node->trans.y, node->trans.z);
            break;
        case HOB_XFORM_PIVOT:
            vec3_add_inplace(mtx, node->piv.x, node->piv.y, node->piv.z);
            break;
    }
}

s32 actor_turret_update_state(TurretState *state, TurretActor *actor, f32 *delta_time) {

    TargetFrame hp_pose;
    Vec3f fx_pos;

    switch (state->state) {
        case TURRET_STATE_IDLE:
            ai_acquire_target(F5_PTR_GET(state->ai_ctx, void), 5, 0, 10.0f);
            state->state = TURRET_STATE_ACTIVE;
            actor_turret_update_turn_sfx(state, (TurretSfxCamArg *)delta_time);
            return 1;

        case TURRET_STATE_ACTIVE:
            if (state->recoil > 0.0f) {
                state->recoil -= *delta_time * 2.0f;
                if (state->recoil < 0.0f) {
                    state->recoil = 0.0f;
                }
            }
            ai_acquire_target(F5_PTR_GET(state->ai_ctx, void), 5, 0, *delta_time);
            state->state = 2;
            actor_turret_aim_at_target(state, actor);
            if (state->variant == 4) {
                TurretSpawnDef *spawn_def = F5_PTR_GET(state->spawn_def.p, TurretSpawnDef);
                pose_set_euler(F5_PTR_GET(actor->pose, Vec3f), spawn_def->rot_x + state->pitch, spawn_def->rot_y + state->yaw, spawn_def->rot_z);
                pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor->model_inst, TurretModelInst)->mtx_buf, TurretMtxBuf)->world_mtx, F5_PTR_GET(actor->pose, Vec3f), state->model_scale);
            } else {
                if (state->is_missile != 0) {
                    build_dag_mtx(F5_PTR_GET(state->yaw_node, TurretDagNode), &F5_PTR_GET(state->yaw_bone, HobDagNode)->mtx, state->pitch, state->yaw, 0.0f);
                } else {
                    build_dag_mtx(F5_PTR_GET(state->yaw_node, TurretDagNode), &F5_PTR_GET(state->yaw_bone, HobDagNode)->mtx, 0.0f, state->yaw, 0.0f);
                    build_dag_mtx(F5_PTR_GET(state->pitch_node, TurretDagNode), &F5_PTR_GET(state->pitch_bone, HobDagNode)->mtx, state->pitch, 0.0f, 0.0f);
                }
            }
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(actor->model_inst, TurretModelInst), 0, 0, &state->hardpoints[0], &hp_pose, 0, 0);
            if (ai_is_target_in_alt_cone(F5_PTR_GET(state->ai_ctx, void), &hp_pose) != 0) {
                ai_update_weapon(F5_PTR_GET(state->ai_ctx, void), *delta_time, 0, 0);
            }
            actor_turret_update_turn_sfx(state, (TurretSfxCamArg *)delta_time);
            return 1;

        case TURRET_STATE_DYING:
            state->turn_limit -= *delta_time;
            if (state->turn_limit < 0.0f) {
                state->turn_limit = (fx_rand_float() - 0.5f) * 2.0f * 0.08f + 0.1f;
                fx_pos.x = F5_PTR_GET(actor->pose, Vec3f)->x + (fx_rand_float() - 0.5f) * 2.0f * 5.0f;
                fx_pos.y = F5_PTR_GET(actor->pose, Vec3f)->y - fabsf((fx_rand_float() - 0.5f) * 2.0f * 5.0f);
                fx_pos.z = F5_PTR_GET(actor->pose, Vec3f)->z + (fx_rand_float() - 0.5f) * 2.0f * 5.0f;
                spark_arc_spawn_simple(actor->actor_id, &fx_pos, 0.7f);
                explosion_spawn(&fx_pos, (state->variant != 4) ? 0.05f : 0.1f, 1, 0.0f, -1);
                state->death_pops--;
                if (state->death_pops == 0) {
                    Sphere *bounds = hob_inst_get_bounds(F5_PTR_GET(actor->model_inst, TurretModelInst));
                    f32 bound_rad;
                    fx_pos = bounds->pos;
                    bound_rad = sqrtf(bounds->radSq);
                    explosion_spawn(&fx_pos, bound_rad * ((state->variant != 4) ? 0.03f : 0.05f), 1, 0.0f, -1);
                    if (state->variant == 4) {
                        return 0;
                    }
                    sound_play_3d_weapon_sfx(F5_PTR_GET(actor->pose, Vec3f), k_turret_explode_sfx_ids[state->variant]);
                    state->state = 4;
                    actor_list_remove(g_entity_list_shields, actor);
                    debris_chunks_spawn_random(&fx_pos, bound_rad * 0.05f, 4, 7, 2.0f, 1.0f, 2.0f, 1.0f, 1.0f, 0.7f, 7.0f, 8.0f, 5, 0x23, (F5_PTR_GET(actor->model_inst, TurretModelInst) == NULL) ? 0xFFFF : F5_PTR_GET(actor->model_inst, TurretModelInst)->sector_id);
                    hob_inst_set_destroyed_lod(F5_PTR_GET(actor->model_inst, TurretModelInst));
                }
            }
            return 1;
    }
    return 1;
}

void hob_node_build_xform_mtx(void *dst_mtx, TurretDagNode *dag_node, f32 *trans_offset, f32 rot_x, f32 rot_y, f32 rot_z) {
    extern void matrix_identity_init();

    f32 delta_x;
    f32 delta_y;
    f32 delta_z;

    matrix_identity_init(dst_mtx);
    if (dag_node->flags & 1) {
        vec3_add_inplace(dst_mtx, -dag_node->piv.x, -dag_node->piv.y, -dag_node->piv.z);
    }
    if (dag_node->flags & 2) {
        matrix_scale_mul(dst_mtx, dag_node->scale.x, dag_node->scale.y, dag_node->scale.z);
    }
    if (dag_node->flags & 4) {
        mtx34_apply_quat(dst_mtx, dag_node->rot);
    }
    if (rot_x != 0.0f) {
        sincos_rotate_buffer_scaled(dst_mtx, rot_x);
    }
    if (rot_y != 0.0f) {
        rot_matrix_angle_neg_call(dst_mtx, rot_y);
    }
    if (rot_z != 0.0f) {
        rot_matrix_angle_scaled_call(dst_mtx, rot_z);
    }
    if (trans_offset != NULL) {
        vec3_add_inplace(dst_mtx, trans_offset[0], trans_offset[1], trans_offset[2]);
    }
    switch (dag_node->flags & 9) {
    case HOB_XFORM_TRANS_PIVOT:
        delta_x = dag_node->trans.x + dag_node->piv.x;
        delta_y = dag_node->trans.y + dag_node->piv.y;
        delta_z = dag_node->trans.z + dag_node->piv.z;
        vec3_add_inplace(dst_mtx, delta_x, delta_y, delta_z);
        break;
    case HOB_XFORM_TRANS:
        delta_x = dag_node->trans.x;
        delta_y = dag_node->trans.y;
        delta_z = dag_node->trans.z;
        vec3_add_inplace(dst_mtx, delta_x, delta_y, delta_z);
        break;
    case HOB_XFORM_PIVOT:
        vec3_add_inplace(dst_mtx, dag_node->piv.x, dag_node->piv.y, dag_node->piv.z);
        break;
    }
}

void hob_node_eval_world_mtx(Mtx3x4 *out_mtx, HobDagNode *dag_node) {
    Mtx3x4 work_mtx[2];
    s32 idx;
    Mtx3x4 *src;
    Mtx3x4 *dst;

    idx = 0;
    if (F5_PTR_GET(dag_node->parent, struct HobDagNode) == NULL) {
        c_memcpy(out_mtx, &dag_node->mtx, 0x30);
        return;
    }
    src = &dag_node->mtx;
    dag_node = F5_PTR_GET(dag_node->parent, struct HobDagNode);
    do {
        if (F5_PTR_GET(dag_node->parent, struct HobDagNode) != NULL) {
            idx++;
            dst = &work_mtx[idx & 1];
        } else {
            dst = out_mtx;
        }
        mtx34_mul(&dag_node->mtx, src, dst);
        dag_node = F5_PTR_GET(dag_node->parent, struct HobDagNode);
        src = dst;
    } while (dag_node != NULL);
}

static __inline__ void eval_chain(HobDagNode *dag_node, Mtx3x4 *out_mtx) {
    Mtx3x4 work_mtx[2];
    s32 buf_idx = 0;

    if (F5_PTR_GET(dag_node->parent, struct HobDagNode) == NULL) {
        c_memcpy(out_mtx, &dag_node->mtx, sizeof(Mtx3x4));
    } else {
        void *src_mtx = &dag_node->mtx;
        dag_node = F5_PTR_GET(dag_node->parent, struct HobDagNode);
        do {
            Mtx3x4 *dst;
            if (F5_PTR_GET(dag_node->parent, struct HobDagNode) != NULL) {
                buf_idx++;
                dst = &work_mtx[buf_idx & 1];
            } else {
                dst = out_mtx;
            }
            mtx34_mul(&dag_node->mtx, src_mtx, dst);
            dag_node = F5_PTR_GET(dag_node->parent, struct HobDagNode);
            src_mtx = dst;
        } while (dag_node != NULL);
    }
}

void hob_node_compute_pivot_world_pos(f32 *out_pos, HobDagNode *dag_node, TurretDagNode *xform_node) {
    Mtx3x4 world_mtx;

    eval_chain(dag_node, &world_mtx);
    if (xform_node->flags & 1) {
        mtx34_transform_point(&world_mtx, &xform_node->piv, out_pos);
    } else {
        out_pos[0] = world_mtx.pos.x;
        out_pos[1] = world_mtx.pos.y;
        out_pos[2] = world_mtx.pos.z;
    }
}
