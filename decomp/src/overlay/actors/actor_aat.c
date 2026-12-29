/* Merged Pure-C TU: overlay/actors/actor_aat (6 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

typedef enum AatCombatState {
    AAT_STATE_IDLE      = 1,
    AAT_STATE_COMBAT    = 2,
    AAT_STATE_CRASHING  = 3,
    AAT_STATE_DESTROYED = 4
} AatCombatState;

typedef struct {
    u8 r, g, b, a;
} Color4;
typedef struct {
    u8 pad0[0x3C];
    f32 model_scale;
    u8 pad40[0x10];
    f32 bound_radius;
} AatModelDef;
typedef struct {
    u32 header;
    u8 mtx34[0x30];
} AatMtxBuf;
typedef struct {
    F5_PTR_CELL(AatModelDef) model_def;
    F5_PTR_CELL(void) lod_info;
    u16 flags;
    u8 padA[4];
    u16 sector_id;
    u8 pad10[0xC];
    F5_PTR_CELL(AatMtxBuf) mtx_buf;
} AatModelInst;
typedef struct {
    Vec3f pos;
    f32 radSq;
} AatBounds;
typedef struct {
    u8 pad0[0xC];
    Vec3f fwd;
    Vec3f up;
} AatPose;
typedef struct {
    u8 pad0[0x18];
    s32 hit_info;
    u8 pad1C[0xC];
    f32 scale_x;
    u8 pad2C[0x24];
    u8 lod_data[4];
} AatEventArg;
typedef struct {
    u8 pad0[0xC8];
    f32 lead_factor;
} AatSpawnDef;
typedef struct {
    u8 pad0[8];
    u32 flags;
    u8 padC[0x224];
    F5_PTR_CELL(AatSpawnDef) spawn_def;
    u8 pose[4];
} AatFireAiCtx;
typedef struct {
    F5_PTR_CELL(AatEventArg) spawn_def;
    F5_PTR_CELL(AatFireAiCtx) ai_ctx;
    u8 sfx_emitter[0x44];
    u8 sfx_active;
    u8 combat_state;
    u8 pad4E[6];
    f32 bound_radius;
    f32 model_scale;
    s32 shadow;
    s32 hp_gn1;
    s32 hp_gn2;
    s32 hp_gn3;
    u8 pad6C[0xC];
    u8 light_state[4];
} AatState;
typedef struct {
    u8 pad0[0x4D];
    u8 combat_state;
    u8 pad4E[0x1E];
    f32 yaw;
    f32 pitch;
    f32 turn_limit;
} AatInitState;
typedef struct {
    s32 actor_flags;
    F5_PTR_CELL(AatState) state;
    F5_PTR_CELL(AatPose) pose;
    F5_PTR_CELL(AatModelInst) model_inst;
    u32 ai_ctx;
    s32 actor_id;
} AatActor;
typedef struct {
    u8 pad0[0x48];
    s32 list_enemy;
    s32 list_ally;
    s32 list_neutral;
} AatEntityLists;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    s32 vel_x;
    f32 vel_y;
    s32 vel_z;
    u8 pad30[0x10];
} AatHitFx;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(AatFireAiCtx) ai_ctx;
    u8 pad8[0x48];
    u8 shot_idx;
    u8 pad51[0x13];
    u32 barrel_hps[2];
} AatFireState;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(AatFireState) state;
    u8 pad8[4];
    F5_PTR_CELL(void) model_inst;
} AatFireActor;
typedef struct {
    Vec3f v;
    u8 padC[0x34];
} AatVecBuf;
typedef struct {
    u8 pad0[0xC];
    Vec3f fwd;
    Vec3f up;
    u32 vel_x;
    u32 vel_y;
    u32 vel_z;
    u8 pad30[0x10];
} AatCrashFx;
typedef struct {
    u32 spawn_def;
    F5_PTR_CELL(void) ai_ctx;
    u8 pad8[0x45];
    u8 combat_state;
} AatUpdateState;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} AatUpdatePose;
typedef struct {
    u8 pad0[0xE];
    u16 sector_id;
} AatUpdateModel;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(AatUpdatePose) pose;
    F5_PTR_CELL(AatUpdateModel) model_inst;
    u32 ai_ctx_ptr;
    F5_PTR_CELL(void) actor_id;
} AatUpdateActor;
typedef struct {
    Vec3f pos;
    f32 rad_sq;
} AatUpdateBounds;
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
} AatInitLists;
typedef struct {
    s32 sfx_hdr;
    f32 max_dist;
} AatSfxEntry;
typedef struct {
    u8 pad0[0x8];
    u8 sfx_emitter[0x44];
    u8 sfx_active;
    u8 combat_state;
} AatSfxState;
typedef struct {
    f32 dt;
    F5_PTR_CELL(Vec3f) listener_pos;
} AatSfxEvent;

extern u8 g_is_indoor_sector_level;
s32 actor_aat_fire_laser(AatFireActor *actor_obj);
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
extern void shockwave_spawn(s32, Vec3f *, void *, Color4 *, f32, f32, f32, f32);
extern void dust_cloud_emitter_spawn(Vec3f *, s32, f32, f32, f32, f32);
extern void spark_burst_spawn(Vec3f *, f32, f32, f32, f32, void *, u32, f32);
extern void explosion_spawn(Vec3f *, f32, s32, f32, s32);
extern void ai_path_set_speed(void *, f32, f32, s32);
extern void fx_predict_position(s32, Vec3f *, AatHitFx *, f32);
extern void hob_inst_get_hardpoint_indexed(void *, s32, s32, void *, void *, void *, s32);
extern void ai_turn_toward_lead_target(void *, void *, f32, f32);
extern void ai_apply_aim_spread(void *, void *, s32);
extern s32 ai_check_line_of_fire(void *, void *, s32, f32 *);
extern void ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
extern void ai_acquire_target(void *, s32, s32, f32);
extern void ai_movement_update(void *, f32);
extern s32 ai_is_target_in_alt_cone(void *, F5_RET_ABI(void *, s32));
extern void ai_update_weapon(void *, f32, f32, s32);
extern f32 ground_follow_height_default(AatUpdateActor *, s32);
extern void actor_move_to_pos(AatUpdateActor *, AatVecBuf *);
extern void explosion_cluster_spawn(AatVecBuf *, f32, s32, s32, f32, f32);
extern s32 fx_rand_int(void);
extern void random_cone_dir_offset(AatVecBuf *, AatVecBuf *, f32, s32, s32, s32, s32);
extern void debris_chunk_spawn(AatVecBuf *, AatVecBuf *, f32, f32, f32, u32);
extern s32 actor_list_add();
extern F5_RET_ABI(s16, s32) ai_get_faction();
extern void ai_weapon_init_from_script(void *, void *, s32, f32, f32, f32);
extern void sound_emitter_start_actor(void *, void *, void *, s32);
extern void sound_emitter_update_actor(void *, void *, void *, s32);
s32 actor_aat_update_state(AatUpdateState *state_obj, AatUpdateActor *actor_obj, f32 *event_data);
void actor_aat_ai_init(AatActor *ai_state);
void actor_aat_update_sfx(AatSfxState *sfx_state, AatUpdatePose *pose, AatSfxEvent *event_data);
void actor_aat_stop_sfx(AatSfxState *sfx_state);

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
        hob_inst_get_hardpoint_count(F5_PTR_GET(actor_obj->model_inst, AatModelInst), "gn2", &state->hp_gn2);
        hob_inst_get_hardpoint_count(F5_PTR_GET(actor_obj->model_inst, AatModelInst), "gn3", &state->hp_gn3);
        actor_ai_create(&state->ai_ctx, actor_obj, event_data, 0, actor_aat_ai_init, 0);
        ai_path_init_from_script(F5_PTR_GET(state->ai_ctx, AatFireAiCtx), event_data);
        wave_amp = fx_rand_float() * 0.2f + 0.2f;
        wave_freq = fx_rand_float() + 2.0f;
        wave_phase = fx_rand_float();
        ai_path_set_wave_motion(F5_PTR_GET(state->ai_ctx, AatFireAiCtx), 0, wave_amp, wave_freq, wave_phase);
        actor_ai_update_sector(F5_PTR_GET(state->ai_ctx, AatFireAiCtx));
        state->sfx_active = 0;
        state->shadow = shadow_slot_acquire(state->bound_radius * 1.3f, state->bound_radius * 1.3f, 6, 1, 0);
        if (F5_PTR_GET(actor_obj->model_inst, AatModelInst) != NULL) {
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor_obj->model_inst, AatModelInst)->mtx_buf, AatMtxBuf)->mtx34, F5_PTR_GET(actor_obj->pose, AatPose), state->model_scale);
        }
        model_apply_lighting(F5_PTR_GET(actor_obj->model_inst, AatModelInst), state->light_state, F5_PTR_GET(state->ai_ctx, AatFireAiCtx)->pose, 0);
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
        if (actor_aat_update_state((AatUpdateState *)state, (AatUpdateActor *)actor_obj, (f32 *)event_data) == 0 || actor_ai_check_active(F5_PTR_GET(state->ai_ctx, AatFireAiCtx)) == 0) {
            actor_destroy(actor_obj->actor_id);
            return 1;
        }
        actor_aat_update_sfx((AatSfxState *)state, (AatUpdatePose *)F5_PTR_GET(actor_obj->pose, AatPose), (AatSfxEvent *)event_data);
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
            AatHitFx hit;
            Vec3f pos;
            AatBounds *bounds;
            f32 radSq;

            bounds = hob_inst_get_bounds(F5_PTR_GET(actor_obj->model_inst, AatModelInst));
            pos = bounds->pos;
            radSq = bounds->radSq;
            hit.up = F5_PTR_GET(actor_obj->pose, AatPose)->up;
            hit.fwd = F5_PTR_GET(actor_obj->pose, AatPose)->fwd;
            hit.vel_x = 0;
            hit.vel_z = 0;
            if (ai_apply_damage(F5_PTR_GET(state->ai_ctx, AatFireAiCtx), event_data) != 0) {
                Color4 col = { 100, 115, 128, 16 };
                u8 dir[0x40];

                actor_list_remove(((AatEntityLists *)g_entity_type_lists)->list_ally, actor_obj);
                actor_list_remove(((AatEntityLists *)g_entity_type_lists)->list_enemy, actor_obj);
                actor_list_remove(((AatEntityLists *)g_entity_type_lists)->list_neutral, actor_obj);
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
                actor_aat_stop_sfx((AatSfxState *)state);
                sound_play_3d_weapon_sfx(F5_PTR_GET(actor_obj->pose, AatPose), 0);
                ai_path_set_speed(F5_PTR_GET(state->ai_ctx, AatFireAiCtx), 0.0f, 0.5f, 1);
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

s32 actor_aat_fire_laser(AatFireActor *actor_obj) {

    u8 out_hardpoint[0x40];
    f32 proj_params[16];
    f32 hit_dist;
    f32 speed;
    AatFireState *fire_state;

    fire_state = F5_PTR_GET(actor_obj->state, AatFireState);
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
    if (F5_PTR_GET(F5_PTR_GET(fire_state->ai_ctx, AatFireAiCtx)->spawn_def, AatSpawnDef)->lead_factor > 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(fire_state->ai_ctx, AatFireAiCtx), out_hardpoint, speed, F5_PTR_GET(F5_PTR_GET(fire_state->ai_ctx, AatFireAiCtx)->spawn_def, AatSpawnDef)->lead_factor);
    }
    ai_apply_aim_spread(F5_PTR_GET(fire_state->ai_ctx, AatFireAiCtx), out_hardpoint, 0);
    if (ai_check_line_of_fire(F5_PTR_GET(fire_state->ai_ctx, AatFireAiCtx), out_hardpoint, 0, &hit_dist) != 0) {
        ai_fire_projectile(F5_PTR_GET(fire_state->ai_ctx, AatFireAiCtx), (F5_PTR_GET(fire_state->ai_ctx, AatFireAiCtx)->flags & 0x20) ? 3 : 2, out_hardpoint, proj_params, 1, speed, hit_dist);
        sound_play_3d_weapon_sfx(F5_PTR_GET(fire_state->ai_ctx, AatFireAiCtx)->pose, 1);
    }
    fire_state->shot_idx++;
    return 0;
}

s32 actor_aat_update_state(AatUpdateState *state_obj, AatUpdateActor *actor_obj, f32 *event_data) {
    AatVecBuf destination;
    AatCrashFx crash_fx;
    AatVecBuf explosion_pos;
    AatVecBuf debris_pos;
    AatVecBuf debris_vel;
    AatUpdatePose *phys;
    u8 state;

    state = state_obj->combat_state;
    phys = F5_PTR_GET(actor_obj->pose, AatUpdatePose);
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
            destination.v.x = phys->pos.x + dt * phys->vel.x;
            destination.v.y = phys->pos.y + dt * phys->vel.y;
            destination.v.z = phys->pos.z + dt * phys->vel.z;
            groundY = ground_follow_height_default(actor_obj, 0);
            if (groundY <= phys->pos.y) {
                AatUpdateBounds *hit;
                AatUpdatePose *cur_pose;
                f32 radSq;
                state_obj->combat_state = 4;
                destination.v.y = groundY;
                actor_move_to_pos(actor_obj, &destination);
                hit = hob_inst_get_bounds(F5_PTR_GET(actor_obj->model_inst, AatUpdateModel));
                explosion_pos.v = hit->pos;
                radSq = hit->rad_sq;
                cur_pose = F5_PTR_GET(actor_obj->pose, AatUpdatePose);
                crash_fx.up = cur_pose->up;
                crash_fx.fwd = cur_pose->fwd;
                crash_fx.vel_x = 0;
                crash_fx.vel_z = 0;
                if (coldtbl_record_bytes_total() > 0xA000U) {
                    s32 count;
                    s32 i;
                    f32 rad;
                    dust_cloud_emitter_spawn(&explosion_pos, 0xFFFF, 2.5f, 3.5f, 3.0f, 0.8f);
                    explosion_cluster_spawn(&explosion_pos, 5.0f, 5, 8, 0.06f, 0.1f);
                    rad = sqrtf(radSq);
                    if ((s16)(fx_rand_int() % 100) < 30) {
                        shockwave_spawn(1, &explosion_pos, 0, 0, rad * 0.6f, rad * 1.6f, 0.7f, 0.5f);
                    }
                    count = (s16)(fx_rand_int() % 5) + 5;
                    for (i = 0; i < count; i++) {
                        f32 r1, r2, r3, r4;
                        random_cone_dir_offset(&debris_pos, &debris_vel, fx_rand_float() + 0.5f, 70, 10, 0, 0);
                        debris_pos.v.x += explosion_pos.v.x;
                        debris_pos.v.y += explosion_pos.v.y;
                        debris_pos.v.z += explosion_pos.v.z;
                        r1 = fx_rand_float() * 10.0f + 10.0f;
                        debris_vel.v.x = r1 * debris_vel.v.x;
                        debris_vel.v.y = r1 * debris_vel.v.y;
                        debris_vel.v.z = r1 * debris_vel.v.z;
                        r2 = fx_rand_float();
                        r2 = r2 + r2 + 3.0f;
                        r3 = fx_rand_float() + 1.5f;
                        r4 = fx_rand_float() * 1.2f + 2.0f;
                        debris_chunk_spawn(&debris_pos, &debris_vel, r2, r3, r4, F5_PTR_GET(actor_obj->model_inst, AatUpdateModel)->sector_id);
                    }
                }
            } else {
                actor_move_to_pos(actor_obj, &destination);
            }
            return 1;
        }
        case AAT_STATE_DESTROYED:
            actor_destroy(F5_PTR_GET(actor_obj->actor_id, void));
            break;
    }
    return 1;
}

void actor_aat_ai_init(AatActor *ai_state) {

    AatInitState *init_state = (AatInitState *)F5_PTR_GET(ai_state->state, AatState);
    f32 zero = 0.0f;

    init_state->pitch = zero;
    init_state->yaw = zero;
    init_state->turn_limit = 10.0f;
    ai_weapon_init_from_script((void *)ai_state->ai_ctx, &actor_aat_fire_laser, 0, 100.0f, 450.0f, zero);
    switch (ai_get_faction((void *)ai_state->ai_ctx)) {
    case AI_FACTION_ALLY:
        actor_list_add(((AatInitLists *)g_entity_type_lists)->list_ally_a, ai_state);
        actor_list_add(((AatInitLists *)g_entity_type_lists)->list_ally_b, ai_state);
        break;
    case AI_FACTION_ENEMY:
        actor_list_add(((AatInitLists *)g_entity_type_lists)->list_enemy_a, ai_state);
        actor_list_add(((AatInitLists *)g_entity_type_lists)->list_enemy_b, ai_state);
        break;
    default:
        actor_list_add(((AatInitLists *)g_entity_type_lists)->list_neutral_a, ai_state);
        actor_list_add(((AatInitLists *)g_entity_type_lists)->list_neutral_b, ai_state);
        break;
    }
    actor_list_add(((AatInitLists *)g_entity_type_lists)->list_collidable, ai_state);
    init_state->combat_state = 1;
}

void actor_aat_update_sfx(AatSfxState *sfx_state, AatUpdatePose *pose, AatSfxEvent *event_data) {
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

void actor_aat_stop_sfx(AatSfxState *sfx_state) {
    if (sfx_state->sfx_active != 0) {
        sfx_state->sfx_active = 0U;
        sndRemoveEmitter(sfx_state->sfx_emitter);
    }
}
