/* Merged Pure-C TU: overlay/actors/actor_stap (6 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

typedef enum StapCombatState {
    STAP_STATE_COMBAT = 1
} StapCombatState;


typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} StapPose;

typedef struct {
    f32 lod0_sq;
    f32 lod1_sq;
    f32 lod2_sq;
    f32 fade_near_sq;
    f32 fade_far_sq;
} StapLodDists;

typedef struct {
    u8 pad0[0x3C];
    f32 model_scale;
    u8 pad40[0x10];
    f32 bound_radius;
} StapModelDef;

typedef struct {
    u8 pad0[0x04];
    u8 world_mtx[0x30];
} StapMtxBuf;

typedef struct {
    F5_PTR_CELL(StapModelDef) model_def;
    F5_PTR_CELL(StapLodDists) lod_dists;
    u16 flags;
    u8 padA[4];
    u16 sector_id;
    u8 pad10[0xC];
    F5_PTR_CELL(StapMtxBuf) mtx_buf;
} StapModelInst;

typedef struct {
    u8 pad0[0x28];
    f32 scale_x;
    u8 pad2C[0xAC];
    f32 lead_factor;
} StapSpawnDef;

typedef struct {
    u8 pad0[8];
    u32 flags;
    u8 padC[0x220];
    s32 actor_id;
    F5_PTR_CELL(StapSpawnDef) spawn_def;
    u8 pose[0x10];
    u8 pad244[0x20];
    f32 alert_timer;
} StapAiCtx;

typedef struct {
    u8 pad0[0x20];
    f32 alpha_scale;
} StapShadow;

typedef struct {
    F5_PTR_CELL(StapAiCtx) ai_ctx;
    u8 sfx_emitter[0x44];
    u8 sfx_active;
    u8 pad49[3];
    s32 hardpoints[2];
    u8 combat_state;
    u8 pad55[2];
    u8 visible;
    f32 bound_radius;
    f32 model_scale;
    f32 hover_scale;
    u8 pad64[0xC];
    F5_PTR_CELL(StapShadow) shadow;
    u8 light_state[0x10];
} StapState;

typedef struct {
    s32 actor_flags;
    F5_PTR_CELL(StapState) state;
    F5_PTR_CELL(StapPose) pose;
    F5_PTR_CELL(StapModelInst) model_inst;
    F5_PTR_CELL(StapAiCtx) ai_ctx;
    s32 actor_id;
} StapActor;

typedef struct {
    union {
        s32 proj_id;
        f32 dt;
    } arg;
    F5_PTR_CELL(Vec3f) cam_pos;
    u8 pad8[0x20];
    f32 scale_x;
} StapEventArg;

typedef struct {
    u8 pad0[0x48];
    s32 list_enemy;
    s32 list_ally;
    s32 list_neutral;
} StapEntityLists;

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
} StapInitLists;

typedef struct {
    s32 sfx_hdr;
    f32 max_dist;
} StapSfxEntry;

typedef struct {
    u8 pad0[4];
    u8 sfx_emitter[0x44];
    u8 sfx_active;
} StapSfxState;

extern u8 g_current_level_id;
extern StapLodDists g_stap_lod_dists;
extern s32 g_entity_list_units;
extern s32 k_stap_laser_scale;
extern StapSfxEntry k_sfx_stap_engine;

extern void model_asset_load_by_name(const char *);
extern StapModelInst *hob_inst_create(const char *, s32);
extern void hob_inst_get_hardpoint_count(StapModelInst *, const char *, s32 *);
extern void actor_ai_create(StapState *, StapActor *, StapEventArg *, s32, void (*)(void), s32);
extern void ai_path_init_from_script(StapAiCtx *, StapEventArg *);
extern void actor_ai_update_sector(StapAiCtx *);
extern StapShadow *shadow_slot_acquire(f32, f32, s32, s32, s32);
extern void pose_to_mtx34_scaled(void *, StapPose *, f32);
extern void model_apply_lighting(StapModelInst *, void *, StapPose *, void *);
extern void sndRemoveEmitter(void *);
extern void shadow_slot_release(StapShadow *);
extern void actor_ai_destroy(StapState *);
extern void hob_inst_destroy(StapModelInst *);
extern void ai_movement_update(StapAiCtx *, f32);
extern s32 actor_ai_check_active(StapAiCtx *);
extern s32 ai_crash_spiral_is_done(StapAiCtx *);
extern void actor_destroy(s32);
extern s32 hob_inst_submit_scaled_visible(StapEventArg *, StapModelInst *, StapPose *, f32, f32, s32);
extern void model_update_dynamic_lighting(StapModelInst *, s32);
extern void shadow_slot_submit(StapEventArg *, StapPose *, StapShadow *, u16);
extern s32 ai_apply_damage(StapAiCtx *, StapEventArg *);
extern void actor_list_remove(s32, StapActor *);
extern void ai_crash_spiral_start(StapAiCtx *, StapEventArg *, s32);
extern void sound_play_3d_weapon_sfx(void *, s32);
extern void actor_list_add();
extern F5_RET_ABI(s16, s32) ai_get_faction();
extern void ai_weapon_init_from_script(void *, void *, s32, f32, f32, f32);
extern s32 spatial_find_nearby_same_class(s32 *, s32, void *, f32, s32);
extern void *actor_get_entry(s32);
extern s32 ai_acquire_target(void *, u32, u32, f32);
extern s32 ai_is_target_in_alt_cone();
extern void ai_update_weapon(void *, f32, f32, s32);
extern s32 hob_inst_get_hardpoint_indexed(void *, void *, s32, void *, void *, void *, s32);
extern s32 ai_turn_toward_lead_target(void *, void *, f32, f32);
extern s32 ai_check_line_of_fire();
extern s32 ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
extern s32 ai_apply_aim_spread();
extern void sound_emitter_start_actor(void *, void *, void *, s32);
extern f32 sound_level_dist_scale_get(void);
extern void sound_emitter_update_actor(void *, void *, void *, s32);
void actor_stap_ai_init(StapActor *actor);
void actor_stap_alert_nearby(StapState *state);
s32 actor_stap_update_combat(StapState *state, f32 *delta_time);
s32 actor_stap_fire_blaster(StapActor *actor, s32 weapon_id);
void actor_stap_update_sfx(StapSfxState *sfx_state, StapPose *pose, StapEventArg *event_data);

extern u8 g_entity_type_lists[];

s32 actor_stap_handler(StapActor *actor, u16 msg_id, StapEventArg *event_data) {

    StapState *state = F5_PTR_GET(actor->state, StapState);

    switch (msg_id) {
    case ACTOR_MSG_NOOP_EXT:
        break;
    case ACTOR_MSG_PRELOAD:
        model_asset_load_by_name("stap");
        return 1;
    case ACTOR_MSG_INIT: {
        StapModelInst *model_inst = hob_inst_create("stap", 0);
        StapModelDef *model_def = F5_PTR_GET(model_inst->model_def, StapModelDef);
        f32 scale = model_def->model_scale * event_data->scale_x * 1.1f;
        F5_PTR_SET(actor->model_inst, StapModelInst, model_inst);
        state->model_scale = scale;
        F5_PTR_SET(model_inst->lod_dists, StapLodDists, &g_stap_lod_dists);
        model_inst->flags |= 8;
        state->bound_radius = scale * model_def->bound_radius;
        if (g_current_level_id == LEVEL_SPECIAL_DARK) {
            g_stap_lod_dists.lod0_sq = g_stap_lod_dists.lod0_sq * 30.0f * 30.0f * 30.0f;
            g_stap_lod_dists.fade_far_sq *= 10.0f;
            g_stap_lod_dists.fade_near_sq *= 10.0f;
        }
        hob_inst_get_hardpoint_count(F5_PTR_GET(actor->model_inst, StapModelInst), "gn1", &state->hardpoints[0]);
        hob_inst_get_hardpoint_count(F5_PTR_GET(actor->model_inst, StapModelInst), "gn2", &state->hardpoints[1]);
        state->sfx_active = 0;
        actor_ai_create(state, actor, event_data, 0, actor_stap_ai_init, 0);
        ai_path_init_from_script(F5_PTR_GET(state->ai_ctx, StapAiCtx), event_data);
        actor_ai_update_sector(F5_PTR_GET(state->ai_ctx, StapAiCtx));
        state->sfx_active = 0;
        state->visible = 0;
        F5_PTR_SET(state->shadow, StapShadow, shadow_slot_acquire(2.0f, 2.0f, 1, 0, 0));
        if (F5_PTR_GET(state->shadow, StapShadow) != NULL) {
            F5_PTR_GET(state->shadow, StapShadow)->alpha_scale = 0.25f;
        }
        if (F5_PTR_GET(actor->model_inst, StapModelInst) != NULL) {
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor->model_inst, StapModelInst)->mtx_buf, StapMtxBuf)->world_mtx, F5_PTR_GET(actor->pose, StapPose), state->model_scale);
        }
        model_apply_lighting(F5_PTR_GET(actor->model_inst, StapModelInst), state->light_state, F5_PTR_GET(actor->pose, StapPose), F5_PTR_GET(F5_PTR_GET(state->ai_ctx, StapAiCtx)->spawn_def, StapSpawnDef));
        return 1;
    }
    case ACTOR_MSG_FREE:
        if (state->sfx_active != 0) {
            sndRemoveEmitter(state->sfx_emitter);
        }
        if (F5_PTR_GET(state->shadow, StapShadow) != NULL) {
            shadow_slot_release(F5_PTR_GET(state->shadow, StapShadow));
        }
        actor_ai_destroy(state);
        hob_inst_destroy(F5_PTR_GET(actor->model_inst, StapModelInst));
        return 1;
    case ACTOR_MSG_UPDATE:
        ai_movement_update(F5_PTR_GET(state->ai_ctx, StapAiCtx), event_data->arg.dt);
        if (actor_stap_update_combat(state, &event_data->arg.dt) == 0 || actor_ai_check_active(F5_PTR_GET(state->ai_ctx, StapAiCtx)) == 0 || ai_crash_spiral_is_done(F5_PTR_GET(state->ai_ctx, StapAiCtx)) != 0) {
            actor_destroy(actor->actor_id);
        } else {
            actor_stap_update_sfx((StapSfxState *)state, F5_PTR_GET(actor->pose, StapPose), event_data);
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor->model_inst, StapModelInst)->mtx_buf, StapMtxBuf)->world_mtx, F5_PTR_GET(actor->pose, StapPose), state->model_scale);
        }
        return 1;
    case ACTOR_MSG_DRAW: {
        if (hob_inst_submit_scaled_visible(event_data, F5_PTR_GET(actor->model_inst, StapModelInst), F5_PTR_GET(actor->pose, StapPose), state->model_scale,
                          (g_current_level_id == LEVEL_SPECIAL_DARK) ? (state->model_scale * 0.5f) : (state->model_scale * 3.5f), 3) != 0) {
            model_update_dynamic_lighting(F5_PTR_GET(actor->model_inst, StapModelInst), 0);
            state->visible = 1;
            if (F5_PTR_GET(state->shadow, StapShadow) != NULL) {
                StapModelInst *model_inst = F5_PTR_GET(actor->model_inst, StapModelInst);
                if ((model_inst->flags & 8) != 0) {
                    StapPose *actor_pose = F5_PTR_GET(actor->pose, StapPose);
                    Vec3f *cam_pos = F5_PTR_GET(event_data->cam_pos, Vec3f);
                    f32 dx = actor_pose->pos.x - cam_pos->x;
                    f32 dy = actor_pose->pos.y - cam_pos->y;
                    f32 dz = actor_pose->pos.z - cam_pos->z;
                    if (dx * dx + dy * dy + dz * dz < F5_PTR_GET(model_inst->lod_dists, StapLodDists)->fade_far_sq) {
                        shadow_slot_submit(event_data, actor_pose, F5_PTR_GET(state->shadow, StapShadow), model_inst->sector_id);
                    }
                } else {
                    shadow_slot_submit(event_data, F5_PTR_GET(actor->pose, StapPose), F5_PTR_GET(state->shadow, StapShadow), model_inst->sector_id);
                }
            }
        } else {
            state->visible = 0;
        }
        return 1;
    }
    case ACTOR_MSG_DAMAGE:
        if (state->combat_state != 2) {
            if (ai_apply_damage(F5_PTR_GET(state->ai_ctx, StapAiCtx), event_data) != 0) {
                actor_list_remove(((StapEntityLists *)g_entity_type_lists)->list_ally, actor);
                actor_list_remove(((StapEntityLists *)g_entity_type_lists)->list_enemy, actor);
                actor_list_remove(((StapEntityLists *)g_entity_type_lists)->list_neutral, actor);
                actor_stap_alert_nearby(state);
                state->combat_state = 2;
                ai_crash_spiral_start(F5_PTR_GET(state->ai_ctx, StapAiCtx), event_data, 0);
                sound_play_3d_weapon_sfx(F5_PTR_GET(state->ai_ctx, StapAiCtx)->pose, 0xA);
            } else {
                actor_stap_alert_nearby(state);
            }
            if (event_data->arg.proj_id != INVALID_IDX_U16) {
                actor_destroy(event_data->arg.proj_id);
            }
        }
        return 1;
    }
    return 1;
}

void actor_stap_ai_init(StapActor *actor) {

    StapAiCtx *ai_ctx = F5_PTR_GET(actor->ai_ctx, StapAiCtx);
    StapState *state;

    ai_ctx->flags |= 0x10;
    state = F5_PTR_GET(actor->state, StapState);
    ai_weapon_init_from_script(ai_ctx, &actor_stap_fire_blaster, 0, 200.0f, 450.0f, 0);
    switch (ai_get_faction(F5_PTR_GET(actor->ai_ctx, StapAiCtx))) {
    case AI_FACTION_ALLY:
        actor_list_add(((StapInitLists *)g_entity_type_lists)->list_ally_a, actor);
        actor_list_add(((StapInitLists *)g_entity_type_lists)->list_ally_b, actor);
        break;
    case AI_FACTION_ENEMY:
        actor_list_add(((StapInitLists *)g_entity_type_lists)->list_enemy_a, actor);
        actor_list_add(((StapInitLists *)g_entity_type_lists)->list_enemy_b, actor);
        break;
    default:
        actor_list_add(((StapInitLists *)g_entity_type_lists)->list_neutral_a, actor);
        actor_list_add(((StapInitLists *)g_entity_type_lists)->list_neutral_b, actor);
        break;
    }
    actor_list_add(((StapInitLists *)g_entity_type_lists)->list_collidable, actor);
    state->combat_state = 1;
    state->hover_scale = 1.0f;
}

void actor_stap_alert_nearby(StapState *state) {
    s32 nearby_ids[0x10];
    s32 idx = spatial_find_nearby_same_class(nearby_ids, 0x10, actor_get_entry(F5_PTR_GET(state->ai_ctx, StapAiCtx)->actor_id), 20.0f, g_entity_list_units);

    if (idx > 0) {
        idx -= 1;
        if (idx >= 0) {
            do {
                StapActor *nearby_actor = actor_get_entry(nearby_ids[idx]);
                if (nearby_actor != NULL) {
                    StapAiCtx *nearby_ai = F5_PTR_GET(nearby_actor->ai_ctx, StapAiCtx);
                    if (nearby_ai != NULL) {
                        f32 next_alert = nearby_ai->alert_timer + 0.5f;
                        nearby_ai->alert_timer = next_alert;
                        if (next_alert > 1.0f) {
                            nearby_ai->alert_timer = 1.0f;
                        }
                    }
                }
                idx -= 1;
            } while (idx >= 0);
        }
    }
}

s32 actor_stap_update_combat(StapState *state, f32 *delta_time) {
    if (state->combat_state == 1) {
        ai_acquire_target(F5_PTR_GET(state->ai_ctx, StapAiCtx), 5, 0, *delta_time);
        if (ai_is_target_in_alt_cone(F5_PTR_GET(state->ai_ctx, StapAiCtx), 0) != 0) {
            ai_update_weapon(F5_PTR_GET(state->ai_ctx, StapAiCtx), *delta_time, 0, 0);
        }
    }
    return 1;
}

s32 actor_stap_fire_blaster(StapActor *actor, s32 weapon_id) {
    s32 hardpoint_pose[0x10];
    f32 range_dist;
    s32 proj_type;
    f32 lead_factor;
    StapState *state;
    StapAiCtx *ai_ctx;

    state = F5_PTR_GET(actor->state, StapState);
    hob_inst_get_hardpoint_indexed(F5_PTR_GET(actor->model_inst, StapModelInst), 0, 0, &state->hardpoints[weapon_id & 1], hardpoint_pose, 0, 0);
    ai_ctx = F5_PTR_GET(state->ai_ctx, StapAiCtx);
    lead_factor = F5_PTR_GET(ai_ctx->spawn_def, StapSpawnDef)->lead_factor;
    if (lead_factor > 0.0f) {
        ai_turn_toward_lead_target(ai_ctx, hardpoint_pose, 200.0f, lead_factor);
    }
    ai_apply_aim_spread(F5_PTR_GET(state->ai_ctx, StapAiCtx), hardpoint_pose, 0);
    if (ai_check_line_of_fire(F5_PTR_GET(state->ai_ctx, StapAiCtx), hardpoint_pose, 0, &range_dist) != 0) {
        proj_type = 2;
        if (F5_PTR_GET(state->ai_ctx, StapAiCtx)->flags & 0x20) {
            proj_type = 3;
        }
        ai_fire_projectile(F5_PTR_GET(state->ai_ctx, StapAiCtx), proj_type, hardpoint_pose, &k_stap_laser_scale, 1, 200.0f, range_dist);
    }
    return 0;
}

void actor_stap_update_sfx(StapSfxState *sfx_state, StapPose *pose, StapEventArg *event_data) {
    Vec3f *cam_pos = F5_PTR_GET(event_data->cam_pos, Vec3f);
    Vec3f *actor_pos = &pose->pos;
    f32 dist_sq;
    f32 delta;
    StapSfxEntry *sfx_entry;
    f32 max_dist;
    f32 max_dist_sq;

    dist_sq = actor_pos->x - cam_pos->x;
    dist_sq *= dist_sq;
    delta = actor_pos->y - cam_pos->y;
    dist_sq += delta * delta;
    delta = actor_pos->z - cam_pos->z;
    dist_sq += delta * delta;
    sfx_entry = &k_sfx_stap_engine;
    max_dist = sfx_entry->max_dist * sound_level_dist_scale_get();
    max_dist_sq = max_dist * max_dist;
    if (sfx_state->sfx_active != 0) {
        if (dist_sq > max_dist_sq + 50.0f) {
            sfx_state->sfx_active = 0;
            sndRemoveEmitter(sfx_state->sfx_emitter);
            return;
        }
        sound_emitter_update_actor(sfx_state->sfx_emitter, &pose->pos, &pose->vel, 0x25);
        return;
    }
    if (dist_sq < max_dist_sq) {
        sfx_state->sfx_active = 1;
        sound_emitter_start_actor(sfx_state->sfx_emitter, &pose->pos, &pose->vel, 0x25);
    }
}
