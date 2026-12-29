/* Merged Pure-C TU: overlay/actors/actor_aat (6 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"
#include "f5_shared_types.h"
#include "ovl_types.h"

typedef enum AatCombatState {
    AAT_STATE_IDLE      = 1,
    AAT_STATE_COMBAT    = 2,
    AAT_STATE_CRASHING  = 3,
    AAT_STATE_DESTROYED = 4
} AatCombatState;

typedef struct {
    /* 0x00 */ u8 pad00[0x3C];
    /* 0x3C */ f32 model_scale;
    /* 0x40 */ u8 pad40[0x10];
    /* 0x50 */ f32 bound_radius;
} AatModelDef;

typedef struct {
    /* 0x00 */ u32 header;
    /* 0x04 */ u8 mtx34[0x30];
} AatMtxBuf;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(AatModelDef) model_def;
    /* 0x04 */ F5_PTR_CELL(void) lod_info;
    /* 0x08 */ u16 flags;
    /* 0x0A */ u8 pad0A[4];
    /* 0x0E */ u16 sector_id;
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ F5_PTR_CELL(AatMtxBuf) mtx_buf;
} AatModelInst;

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ f32 rad_sq;
} AatBounds;

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f fwd;
    /* 0x18 */ Vec3f up;
    /* 0x24 */ Vec3f vel;
} AatPose;

typedef struct {
    /* 0x00 */ u8 pad00[0x18];
    /* 0x18 */ s32 hit_info;
    /* 0x1C */ u8 pad1C[0xC];
    /* 0x28 */ f32 scale_x;
    /* 0x2C */ u8 pad2C[0x24];
    /* 0x50 */ u8 lod_data[4];
    /* 0x54 */ u8 pad54[0x74];
    /* 0xC8 */ f32 lead_factor;
} AatEventArg;

typedef struct {
    /* 0x000 */ u8 pad00[8];
    /* 0x008 */ u32 flags;
    /* 0x00C */ u8 pad0C[0x224];
    /* 0x230 */ F5_PTR_CELL(AatEventArg) spawn_def;
    /* 0x234 */ u8 pose[4];
} AatAiCtx;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(AatEventArg) spawn_def;
    /* 0x04 */ F5_PTR_CELL(AatAiCtx) ai_ctx;
    /* 0x08 */ u8 sfx_emitter[0x44];
    /* 0x4C */ u8 sfx_active;
    /* 0x4D */ u8 combat_state;
    /* 0x4E */ u8 pad4E[2];
    /* 0x50 */ u8 shot_idx;
    /* 0x54 */ f32 bound_radius;
    /* 0x58 */ f32 model_scale;
    /* 0x5C */ s32 shadow;
    /* 0x60 */ s32 hp_gn1;
    /* 0x64 */ s32 barrel_hps[2];
    /* 0x6C */ f32 yaw;
    /* 0x70 */ f32 pitch;
    /* 0x74 */ f32 turn_limit;
    /* 0x78 */ u8 light_state[4];
} AatState;

typedef struct {
    /* 0x00 */ s32 actor_flags;
    /* 0x04 */ F5_PTR_CELL(AatState) state;
    /* 0x08 */ F5_PTR_CELL(AatPose) pose;
    /* 0x0C */ F5_PTR_CELL(AatModelInst) model_inst;
    /* 0x10 */ F5_PTR_CELL(void) ai_ctx;
    /* 0x14 */ s32 actor_id;
} AatActor;

typedef struct {
    /* 0x00 */ s32 list_0;
    /* 0x04 */ s32 list_enemy_a;
    /* 0x08 */ u8 pad08[8];
    /* 0x10 */ s32 list_ally_a;
    /* 0x14 */ u8 pad14[8];
    /* 0x1C */ s32 list_neutral_a;
    /* 0x20 */ u8 pad20[0x24];
    /* 0x44 */ s32 list_collidable;
    /* 0x48 */ s32 list_enemy_b;
    /* 0x4C */ s32 list_ally_b;
    /* 0x50 */ s32 list_neutral_b;
} AatEntityLists;

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f fwd;
    /* 0x18 */ Vec3f up;
    /* 0x24 */ s32 vel_x;
    /* 0x28 */ f32 vel_y;
    /* 0x2C */ s32 vel_z;
    /* 0x30 */ u8 pad30[0x10];
} AatFxPose;

typedef struct {
    /* 0x00 */ s32 sfx_hdr;
    /* 0x04 */ f32 max_dist;
} AatSfxEntry;

typedef struct {
    /* 0x00 */ f32 dt;
    /* 0x04 */ F5_PTR_CELL(Vec3f) listener_pos;
} AatSfxEvent;

extern u8 g_is_indoor_sector_level;
s32 actor_aat_fire_laser(AatActor *actor_obj);
extern s32 k_actor_sfx_table;

extern void model_asset_load_by_name(const char *);
extern AatModelInst *hob_inst_create(const char *, s32);
extern void hob_inst_get_hardpoint_count(AatModelInst *, const char *, s32 *);
extern void actor_ai_create(void *, AatActor *, AatEventArg *, s32, void (*)(void), s32);
extern void ai_path_init_from_script(void *, AatEventArg *);
extern f32 fx_rand_float(void);
extern void ai_path_set_wave_motion(void *, s32, f32, f32, f32);
extern void actor_ai_update_sector(void *);
extern s32 shadow_slot_acquire(f32, f32, s32, s32, s32);
extern void pose_to_mtx34_scaled(u8 *, AatPose *, f32);
extern void model_apply_lighting(AatModelInst *, u8 *, u8 *, s32);
extern void sndRemoveEmitter(u8 *);
extern void shadow_slot_release(s32);
extern void actor_ai_destroy(void *);
extern void hob_inst_destroy(AatModelInst *);
extern s32 actor_ai_check_active(void *);
extern void actor_destroy(s32);
extern s32 hob_inst_submit_visible(AatEventArg *, AatModelInst *, s32, f32, s32);
extern void model_update_dynamic_lighting(AatModelInst *, s32);
extern void shadow_slot_submit(AatEventArg *, AatPose *, s32, u32);
extern AatBounds *hob_inst_get_bounds(AatModelInst *);
extern s32 ai_apply_damage(void *, AatEventArg *);
extern void actor_list_remove(s32, AatActor *);
extern u32 coldtbl_record_bytes_total(void);
extern void fx_rand_unit_vec(void *);
extern void shockwave_spawn(s32, Vec3f *, void *, ColorRGBA *, f32, f32, f32, f32);
extern void dust_cloud_emitter_spawn(Vec3f *, s32, f32, f32, f32, f32);
extern void spark_burst_spawn(Vec3f *, f32, f32, f32, f32, void *, u32, f32);
extern void explosion_spawn(Vec3f *, f32, s32, f32, s32);
extern void ai_path_set_speed(void *, f32, f32, s32);
extern void fx_predict_position(s32, Vec3f *, AatFxPose *, f32);
extern void hob_inst_get_hardpoint_indexed(void *, s32, s32, void *, void *, void *, s32);
extern void ai_turn_toward_lead_target(void *, void *, f32, f32);
extern void ai_apply_aim_spread(void *, void *, s32);
extern s32 ai_check_line_of_fire(void *, void *, s32, f32 *);
extern void ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
extern void ai_acquire_target(void *, s32, s32, f32);
extern void ai_movement_update(void *, f32);
extern s32 ai_is_target_in_alt_cone(void *, F5_RET_ABI(void *, s32));
extern void ai_update_weapon(void *, f32, f32, s32);
extern f32 ground_follow_height_default(AatActor *, s32);
extern void actor_move_to_pos(AatActor *, F5Vec3fPadded *);
extern void explosion_cluster_spawn(F5Vec3fPadded *, f32, s32, s32, f32, f32);
extern s32 fx_rand_int(void);
extern void random_cone_dir_offset(F5Vec3fPadded *, F5Vec3fPadded *, f32, s32, s32, s32, s32);
extern void debris_chunk_spawn(F5Vec3fPadded *, F5Vec3fPadded *, f32, f32, f32, u32);
extern s32 actor_list_add();
extern F5_RET_ABI(s16, s32) ai_get_faction();
extern void ai_weapon_init_from_script(void *, void *, s32, f32, f32, f32);
extern void sound_emitter_start_actor(void *, void *, void *, s32);
extern void sound_emitter_update_actor(void *, void *, void *, s32);
s32 actor_aat_update_state(AatState *state_obj, AatActor *actor_obj, f32 *event_data);
void actor_aat_ai_init(AatActor *ai_state);
void actor_aat_update_sfx(AatState *sfx_state, AatPose *pose, AatSfxEvent *event_data);
void actor_aat_stop_sfx(AatState *sfx_state);

extern u8 g_entity_type_lists[];
extern s32 sound_play_3d_weapon_sfx(s32, s32);

s32 actor_aat_handler(AatActor *actor_obj, u16 msg_id, AatEventArg *event_data) {

    AatState *state = F5_PTR_GET(actor_obj->state, AatState);

    switch (msg_id) {
    case ACTOR_MSG_PRELOAD:
        model_asset_load_by_name("aat");
        return 1;
    case ACTOR_MSG_INIT: {
        AatModelInst *model_inst;
        f32 wave_amp;
        f32 wave_freq;
        f32 wave_phase;

        F5_PTR_SET(state->spawn_def, AatEventArg, event_data);
        model_inst = hob_inst_create("aat", 0);
        F5_PTR_SET(actor_obj->model_inst, AatModelInst, model_inst);
        state->model_scale = F5_PTR_GET(model_inst->model_def, AatModelDef)->model_scale * event_data->scale_x;
        F5_PTR_SET(model_inst->lod_info, void, event_data->lod_data);
        model_inst->flags |= 8;
        state->bound_radius = state->model_scale * F5_PTR_GET(model_inst->model_def, AatModelDef)->bound_radius;
        hob_inst_get_hardpoint_count(model_inst, "gn1", &state->hp_gn1);
        hob_inst_get_hardpoint_count(F5_PTR_GET(actor_obj->model_inst, AatModelInst), "gn2", &state->barrel_hps[0]);
        hob_inst_get_hardpoint_count(F5_PTR_GET(actor_obj->model_inst, AatModelInst), "gn3", &state->barrel_hps[1]);
        actor_ai_create(&state->ai_ctx, actor_obj, event_data, 0, actor_aat_ai_init, 0);
        ai_path_init_from_script(F5_PTR_GET(state->ai_ctx, AatAiCtx), event_data);
        wave_amp = fx_rand_float() * 0.2f + 0.2f;
        wave_freq = fx_rand_float() + 2.0f;
        wave_phase = fx_rand_float();
        ai_path_set_wave_motion(F5_PTR_GET(state->ai_ctx, AatAiCtx), 0, wave_amp, wave_freq, wave_phase);
        actor_ai_update_sector(F5_PTR_GET(state->ai_ctx, AatAiCtx));
        state->sfx_active = 0;
        state->shadow = shadow_slot_acquire(state->bound_radius * 1.3f, state->bound_radius * 1.3f, 6, 1, 0);
        if (F5_PTR_GET(actor_obj->model_inst, AatModelInst) != NULL) {
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor_obj->model_inst, AatModelInst)->mtx_buf, AatMtxBuf)->mtx34, F5_PTR_GET(actor_obj->pose, AatPose), state->model_scale);
        }
        model_apply_lighting(F5_PTR_GET(actor_obj->model_inst, AatModelInst), state->light_state, F5_PTR_GET(state->ai_ctx, AatAiCtx)->pose, 0);
        return 1;
    }
    case ACTOR_MSG_FREE:
        if (state->sfx_active != 0) {
            sndRemoveEmitter(state->sfx_emitter);
        }
        if (state->shadow != 0) {
            shadow_slot_release(state->shadow);
        }
        actor_ai_destroy(&state->ai_ctx);
        hob_inst_destroy(F5_PTR_GET(actor_obj->model_inst, AatModelInst));
        return 1;
    case ACTOR_MSG_UPDATE:
        if (actor_aat_update_state(state, actor_obj, (f32 *)event_data) == 0 || actor_ai_check_active(F5_PTR_GET(state->ai_ctx, AatAiCtx)) == 0) {
            actor_destroy(actor_obj->actor_id);
            return 1;
        }
        actor_aat_update_sfx(state, F5_PTR_GET(actor_obj->pose, AatPose), (AatSfxEvent *)event_data);
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor_obj->model_inst, AatModelInst)->mtx_buf, AatMtxBuf)->mtx34, F5_PTR_GET(actor_obj->pose, AatPose), state->model_scale);
        return 1;
    case ACTOR_MSG_DRAW:
        if (hob_inst_submit_visible(event_data, F5_PTR_GET(actor_obj->model_inst, AatModelInst), 0, state->bound_radius, 3) != 0) {
            model_update_dynamic_lighting(F5_PTR_GET(actor_obj->model_inst, AatModelInst), 0);
            if (state->shadow != 0) {
                shadow_slot_submit(event_data, F5_PTR_GET(actor_obj->pose, AatPose), state->shadow, F5_PTR_GET(actor_obj->model_inst, AatModelInst)->sector_id);
            }
        }
        return 1;
    case ACTOR_MSG_DAMAGE:
        if (state->combat_state < 3) {
            AatFxPose hit;
            Vec3f pos;
            AatBounds *bounds;
            f32 radSq;

            bounds = hob_inst_get_bounds(F5_PTR_GET(actor_obj->model_inst, AatModelInst));
            pos = bounds->pos;
            radSq = bounds->rad_sq;
            hit.up = F5_PTR_GET(actor_obj->pose, AatPose)->up;
            hit.fwd = F5_PTR_GET(actor_obj->pose, AatPose)->fwd;
            hit.vel_x = 0;
            hit.vel_z = 0;
            if (ai_apply_damage(F5_PTR_GET(state->ai_ctx, AatAiCtx), event_data) != 0) {
                ColorRGBA col = { 100, 115, 128, 16 };
                u8 dir[0x40];

                actor_list_remove(((AatEntityLists *)g_entity_type_lists)->list_ally_b, actor_obj);
                actor_list_remove(((AatEntityLists *)g_entity_type_lists)->list_enemy_b, actor_obj);
                actor_list_remove(((AatEntityLists *)g_entity_type_lists)->list_neutral_b, actor_obj);
                if (coldtbl_record_bytes_total() > 0xA000U) {
                    f32 rad;
                    fx_rand_unit_vec(dir);
                    rad = sqrtf(radSq);
                    shockwave_spawn(0x8002, &pos, dir, &col, rad * 0.3f, rad * 0.9f, 1.0f, 0.5f);
                    dust_cloud_emitter_spawn(&pos, 0xFFFF, 3.0f, 3.0f, 2.0f, 0.4f);
                    hit.pos = pos;
                    hit.vel_y = -5.0f;
                    spark_burst_spawn(&pos, 1.0f, 14.0f, 1.0f, 0.2f, 0, F5_PTR_GET(actor_obj->model_inst, AatModelInst)->sector_id, -1.0f);
                    spark_burst_spawn(&pos, 1.3f, 14.0f, 1.0f, 0.2f, 0, F5_PTR_GET(actor_obj->model_inst, AatModelInst)->sector_id, -1.0f);
                }
                explosion_spawn(&pos, 0.08f, 1, 0.0f, -1);
                actor_aat_stop_sfx(state);
                sound_play_3d_weapon_sfx(F5_PTR_GET(actor_obj->pose, AatPose), 0);
                ai_path_set_speed(F5_PTR_GET(state->ai_ctx, AatAiCtx), 0.0f, 0.5f, 1);
                state->combat_state = 3;
            } else {
                hit.vel_y = 0.01f;
                fx_predict_position(event_data->hit_info, &pos, &hit, 0.2f);
                if (coldtbl_record_bytes_total() > 0xA000U) {
                    spark_burst_spawn(&pos, 0.5f, 3.0f, 1.0f, 0.2f, 0, F5_PTR_GET(actor_obj->model_inst, AatModelInst)->sector_id, -1.0f);
                }
            }
        }
        return 1;
    default:
        return 1;
    }
}

s32 actor_aat_fire_laser(AatActor *actor_obj) {

    u8 out_hardpoint[0x40];
    f32 proj_params[16];
    f32 hit_dist;
    f32 speed;
    AatState *fire_state;

    fire_state = F5_PTR_GET(actor_obj->state, AatState);
    if (g_is_indoor_sector_level != 0) {
        proj_params[0] = proj_params[1] = 0.35f;
        speed = 140.0f;
        proj_params[2] = 20.0f;
    } else {
        proj_params[0] = proj_params[1] = 0.5f;
        speed = 260.0f;
        proj_params[2] = 40.0f;
    }

    hob_inst_get_hardpoint_indexed(F5_PTR_GET(actor_obj->model_inst, void), 0, 0, &fire_state->barrel_hps[fire_state->shot_idx & 1], out_hardpoint, 0, 0);
    if (F5_PTR_GET(F5_PTR_GET(fire_state->ai_ctx, AatAiCtx)->spawn_def, AatEventArg)->lead_factor > 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(fire_state->ai_ctx, AatAiCtx), out_hardpoint, speed, F5_PTR_GET(F5_PTR_GET(fire_state->ai_ctx, AatAiCtx)->spawn_def, AatEventArg)->lead_factor);
    }
    ai_apply_aim_spread(F5_PTR_GET(fire_state->ai_ctx, AatAiCtx), out_hardpoint, 0);
    if (ai_check_line_of_fire(F5_PTR_GET(fire_state->ai_ctx, AatAiCtx), out_hardpoint, 0, &hit_dist) != 0) {
        ai_fire_projectile(F5_PTR_GET(fire_state->ai_ctx, AatAiCtx), (F5_PTR_GET(fire_state->ai_ctx, AatAiCtx)->flags & 0x20) ? 3 : 2, out_hardpoint, proj_params, 1, speed, hit_dist);
        sound_play_3d_weapon_sfx(F5_PTR_GET(fire_state->ai_ctx, AatAiCtx)->pose, 1);
    }
    fire_state->shot_idx++;
    return 0;
}

s32 actor_aat_update_state(AatState *state_obj, AatActor *actor_obj, f32 *event_data) {
    F5Vec3fPadded destination;
    AatFxPose crash_fx;
    F5Vec3fPadded explosion_pos;
    F5Vec3fPadded debris_pos;
    F5Vec3fPadded debris_vel;
    AatPose *phys;
    u8 state;

    state = state_obj->combat_state;
    phys = F5_PTR_GET(actor_obj->pose, AatPose);
    switch (state) {
        case AAT_STATE_IDLE:
            ai_acquire_target(F5_PTR_GET(state_obj->ai_ctx, void), 5, 0, 10.0f);
            state_obj->combat_state = AAT_STATE_COMBAT;
            break;
        case AAT_STATE_COMBAT:
            ai_movement_update(F5_PTR_GET(state_obj->ai_ctx, void), *event_data);
            ai_acquire_target(F5_PTR_GET(state_obj->ai_ctx, void), 5, 0, *event_data);
            state_obj->combat_state = state;
            if (ai_is_target_in_alt_cone(F5_PTR_GET(state_obj->ai_ctx, void), 0) != 0) {
                ai_update_weapon(F5_PTR_GET(state_obj->ai_ctx, void), *event_data, 0, 0);
            }
            return 1;
        case AAT_STATE_CRASHING:
        {
            f32 dt;
            f32 groundY;
            phys->vel.y += *event_data * 15.0f;
            dt = *event_data;
            destination.x = phys->pos.x + dt * phys->vel.x;
            destination.y = phys->pos.y + dt * phys->vel.y;
            destination.z = phys->pos.z + dt * phys->vel.z;
            groundY = ground_follow_height_default(actor_obj, 0);
            if (groundY <= phys->pos.y) {
                AatBounds *hit;
                AatPose *cur_pose;
                f32 radSq;
                state_obj->combat_state = 4;
                destination.y = groundY;
                actor_move_to_pos(actor_obj, &destination);
                hit = hob_inst_get_bounds(F5_PTR_GET(actor_obj->model_inst, AatModelInst));
                *(Vec3f *)&explosion_pos = hit->pos;
                radSq = hit->rad_sq;
                cur_pose = F5_PTR_GET(actor_obj->pose, AatPose);
                crash_fx.up = cur_pose->up;
                crash_fx.fwd = cur_pose->fwd;
                crash_fx.vel_x = 0;
                crash_fx.vel_z = 0;
                if (coldtbl_record_bytes_total() > 0xA000U) {
                    s32 count;
                    s32 i;
                    f32 rad;
                    dust_cloud_emitter_spawn((Vec3f *)&explosion_pos, 0xFFFF, 2.5f, 3.5f, 3.0f, 0.8f);
                    explosion_cluster_spawn(&explosion_pos, 5.0f, 5, 8, 0.06f, 0.1f);
                    rad = sqrtf(radSq);
                    if ((s16)(fx_rand_int() % 100) < 30) {
                        shockwave_spawn(1, (Vec3f *)&explosion_pos, 0, 0, rad * 0.6f, rad * 1.6f, 0.7f, 0.5f);
                    }
                    count = (s16)(fx_rand_int() % 5) + 5;
                    for (i = 0; i < count; i++) {
                        f32 r1, r2, r3, r4;
                        random_cone_dir_offset(&debris_pos, &debris_vel, fx_rand_float() + 0.5f, 70, 10, 0, 0);
                        debris_pos.x += explosion_pos.x;
                        debris_pos.y += explosion_pos.y;
                        debris_pos.z += explosion_pos.z;
                        r1 = fx_rand_float() * 10.0f + 10.0f;
                        debris_vel.x = r1 * debris_vel.x;
                        debris_vel.y = r1 * debris_vel.y;
                        debris_vel.z = r1 * debris_vel.z;
                        r2 = fx_rand_float();
                        r2 = r2 + r2 + 3.0f;
                        r3 = fx_rand_float() + 1.5f;
                        r4 = fx_rand_float() * 1.2f + 2.0f;
                        debris_chunk_spawn(&debris_pos, &debris_vel, r2, r3, r4, F5_PTR_GET(actor_obj->model_inst, AatModelInst)->sector_id);
                    }
                }
            } else {
                actor_move_to_pos(actor_obj, &destination);
            }
            return 1;
        }
        case AAT_STATE_DESTROYED:
            actor_destroy(actor_obj->actor_id);
            break;
    }
    return 1;
}

void actor_aat_ai_init(AatActor *ai_state) {

    AatState *init_state = F5_PTR_GET(ai_state->state, AatState);
    f32 zero = 0.0f;

    init_state->pitch = zero;
    init_state->yaw = zero;
    init_state->turn_limit = 10.0f;
    ai_weapon_init_from_script(F5_PTR_GET(ai_state->ai_ctx, void), &actor_aat_fire_laser, 0, 100.0f, 450.0f, zero);
    switch (ai_get_faction(F5_PTR_GET(ai_state->ai_ctx, void))) {
    case AI_FACTION_ALLY:
        actor_list_add(((AatEntityLists *)g_entity_type_lists)->list_ally_a, ai_state);
        actor_list_add(((AatEntityLists *)g_entity_type_lists)->list_ally_b, ai_state);
        break;
    case AI_FACTION_ENEMY:
        actor_list_add(((AatEntityLists *)g_entity_type_lists)->list_enemy_a, ai_state);
        actor_list_add(((AatEntityLists *)g_entity_type_lists)->list_enemy_b, ai_state);
        break;
    default:
        actor_list_add(((AatEntityLists *)g_entity_type_lists)->list_neutral_a, ai_state);
        actor_list_add(((AatEntityLists *)g_entity_type_lists)->list_neutral_b, ai_state);
        break;
    }
    actor_list_add(((AatEntityLists *)g_entity_type_lists)->list_collidable, ai_state);
    init_state->combat_state = 1;
}

void actor_aat_update_sfx(AatState *sfx_state, AatPose *pose, AatSfxEvent *event_data) {
    Vec3f *listener_pos;
    Vec3f *actor_pos;
    f32 dist_sq;
    f32 delta;
    f32 rad_sq;
    AatSfxEntry *sfx_entry = (AatSfxEntry *)&k_actor_sfx_table;

    if (sfx_state->combat_state < 3) {
        listener_pos = F5_PTR_GET(event_data->listener_pos, Vec3f);
        actor_pos = &pose->pos;
        dist_sq = actor_pos->x - listener_pos->x;
        dist_sq *= dist_sq;
        delta = actor_pos->y - listener_pos->y;
        dist_sq += delta * delta;
        delta = actor_pos->z - listener_pos->z;
        dist_sq += delta * delta;
        rad_sq = sfx_entry->max_dist * sfx_entry->max_dist;
        if (sfx_state->sfx_active != 0) {
            if (dist_sq > rad_sq + 50.0f) {
                sfx_state->sfx_active = 0;
                sndRemoveEmitter(sfx_state->sfx_emitter);
                return;
            }
            sound_emitter_update_actor(sfx_state->sfx_emitter, pose, &pose->vel, 0);
            return;
        }
        if (dist_sq < rad_sq) {
            sfx_state->sfx_active = 1;
            sound_emitter_start_actor(sfx_state->sfx_emitter, pose, &pose->vel, 0);
        }
    }
}

void actor_aat_stop_sfx(AatState *sfx_state) {
    if (sfx_state->sfx_active != 0) {
        sfx_state->sfx_active = 0U;
        sndRemoveEmitter(sfx_state->sfx_emitter);
    }
}
