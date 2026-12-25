/* Merged Pure-C TU: overlay/actors/actor_droid_fighter (12 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

typedef enum FighterVariant {
    FIGHTER_VARIANT_DSF      = 0,
    FIGHTER_VARIANT_BOMBER   = 1,
    FIGHTER_VARIANT_SMUGGLER = 2
} FighterVariant;

typedef enum FighterCombatState {
    FIGHTER_STATE_ACTIVE   = 1,
    FIGHTER_STATE_CRASHING = 2
} FighterCombatState;

typedef enum FighterDeathTrailRoll {
    FIGHTER_TRAIL_DUST_A         = 0,
    FIGHTER_TRAIL_DEBRIS_A       = 1,
    FIGHTER_TRAIL_SMOKE_A        = 2,
    FIGHTER_TRAIL_DUST_B         = 3,
    FIGHTER_TRAIL_DEBRIS_B       = 4,
    FIGHTER_TRAIL_SMOKE_B        = 5,
    FIGHTER_TRAIL_DEBRIS_SMOKE   = 6
} FighterDeathTrailRoll;

typedef enum FighterDeathBlastStyle {
    FIGHTER_BLAST_SHOCKWAVE = 0,
    FIGHTER_BLAST_CLUSTER   = 1,
    FIGHTER_BLAST_SPARKS    = 2
} FighterDeathBlastStyle;

typedef struct {
    u8 r, g, b, a;
} Color4;
typedef struct {
    Vec3f pos;
    Vec3f dir;
    f32 rest[6];
} FighterDeathPose;
typedef struct {
    u8 pad0[0xE];
    u16 sector_id;
} FighterDeathModel;
typedef struct {
    u8 pad0[0x54];
    f32 model_scale;
    u8 pad58[0x14];
    Vec3f spin_axis;
    f32 spin_speed;
} FighterDeathState;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(FighterDeathPose) pose;
    F5_PTR_CELL(FighterDeathModel) model_inst;
    F5_PTR_CELL(void) ai_ctx;
    s32 actor_id;
} FighterDeathActor;
typedef struct {
    s32 proj_id;
    s32 attacker_id;
} FighterDeathHitMsg;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} FighterImpactPos;
typedef struct {
    u8 pad0[0xE];
    u16 sector_id;
} FighterImpactModel;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(FighterImpactModel) model_inst;
} FighterImpactActor;
typedef struct {
    u8 pad0[0x50];
    f32 bound_radius;
} FighterImpactState;
typedef struct {
    u8 pad0[0x3C];
    f32 model_scale;
    u8 pad40[0x10];
    f32 bound_radius;
} FighterModelDef;
typedef struct {
    u8 pad0[0x10];
    f32 shadow_max_dist_sq;
} FighterLodInfo;
typedef struct {
    u8 pad0[0x04];
    u8 mtx[0x30];
} FighterMtxBuf;
typedef struct {
    F5_PTR_CELL(FighterModelDef) model_def;
    F5_PTR_CELL(FighterLodInfo) lod_info;
    u16 flags;
    u8 padA[4];
    u16 sector_id;
    u8 pad10[0xC];
    F5_PTR_CELL(FighterMtxBuf) mtx_buf;
    u8 pad20[4];
    u8 world_mtx[4];
} FighterModelInst;
typedef struct {
    u8 pad0[0x20];
    f32 alpha_scale;
    f32 max_height;
    f32 fade_rate;
} FighterShadow;
typedef struct {
    u16 obj_type;
    u16 obj_flags;
    F5_PTR_CELL(Vec3f) cam_pos;
    u16 sub_type;
    u8 padA[0x1E];
    f32 scale_x;
    u8 pad2C[0xAC];
    f32 lead_factor;
    u8 padDC[4];
    f32 homing_str;
    f32 turn_rate;
} FighterEventArg;
typedef struct {
    s32 proj_id;
    s32 attacker_id;
    u16 weapon_type;
} FighterDamageMsg;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} FighterSfxVec3f;
typedef struct {
    FighterSfxVec3f pos;
    u8 padC[0x18];
    FighterSfxVec3f vel;
} FighterSfxBody;
typedef struct {
    u8 pad0[0x08];
    u32 flags;
    u8 padC[0x1F0];
    u8 weapon_slot_1[0x34];
    F5_PTR_CELL(FighterEventArg) spawn_def;
    FighterSfxBody body;
} FighterAiCtx;
typedef struct {
    F5_PTR_CELL(FighterAiCtx) ai_ctx;
    u8 sfx_emitter[0x44];
    u8 sfx_active;
    u8 pad49;
    u8 combat_state;
    u8 variant;
    u8 pad4C[4];
    f32 bound_radius;
    f32 model_scale;
    F5_PTR_CELL(void) spawn_def;
    f32 crash_timer;
    F5_PTR_CELL(FighterShadow) shadow;
    u8 light_state[8];
    Vec3f tumble_axis;
    f32 roll_speed;
    u8 flyby_slot;
    u8 pad7D[3];
    f32 flyby_dist_sq;
    f32 flyby_min_rel_spd;
    s8 wingman_slot;
    u8 pad89[7];
    s32 hit_warned;
    s32 hit_reported;
} FighterState;
typedef struct {
    s32 actor_flags;
    F5_PTR_CELL(FighterState) state;
    F5_PTR_CELL(Vec3f) pose;
    F5_PTR_CELL(void) model_inst;
    F5_PTR_CELL(FighterAiCtx) ai_ctx;
    s32 actor_id;
} FighterActor;
typedef struct {
    u8 pad0[0x48];
    s32 list_enemy;
    s32 list_ally;
    s32 list_neutral;
} FighterEntityLists;
typedef struct {
    u8 pad0[0x1B8];
    s32 player_ids[2];
} FighterCraftMgr;
typedef struct {
    u8 raw[0x40];
} FighterFirePose;
typedef struct {
    s16 msg_type;
    u8 pad2[2];
    union {
        struct {
            s32 target_id;
            u8 pad8[8];
            f32 turn_rate;
            f32 homing_str;
            u8 pad18[4];
            f32 life_time;
        } s;
        u8 raw[0x3C];
    } u;
} FighterProjMsg;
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
} FighterInitLists;
typedef struct {
    u32 dt;
    F5_PTR_CELL(FighterSfxBody) cam_body;
} FighterSfxCamArg;
typedef struct {
    F5_PTR_CELL(FighterAiCtx) ai_ctx;
    u8 sfx_emitter[0x44];
    u8 sfx_active;
    u8 pad49;
    u8 combat_state;
    u8 variant;
    u8 pad4C[0x30];
    u8 flyby_slot;
    u8 pad7D[3];
    f32 flyby_dist_sq;
    f32 flyby_min_rel_spd;
} FighterSfxState;
typedef struct {
    u8 pad0[0xC];
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} BomberPose;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(BomberPose) pose;
    u32 padC;
    F5_PTR_CELL(FighterAiCtx) ai_ctx;
} BomberActor;
typedef struct {
    u16 sfx_id;
    u8 vol;
    u8 prio;
    f32 max_dist;
    f32 falloff;
} FlybySfxEntry;
typedef struct {
    u8 emitter[0x44];
    u8 vol;
    u8 pad45[3];
} FlybySlot;
typedef struct {
    FlybySlot slots[2];
    u8 active_mask;
} FlybyPool;

extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern s32 g_player_actor_id;
extern FighterLodInfo k_droid_fighter_lod_dists;
extern f32 g_wingman_hit_alert_timer;
extern FighterCraftMgr g_player_craft_mgr;
extern s32 k_droid_fighter_laser_scale;
extern f32 k_sfx_droid_fighter_range;
extern Vec3f k_droid_fighter_scale_vec;
extern u8 g_current_level_id;
extern s32 k_droid_fighter_zero_buf;
extern FlybySfxEntry k_weapon_sfx_table[];
extern s32 k_flyby_sfx_zero_vel;

extern void *actor_get_pose(s32);
extern f32 three_component_dot_product(void *, Vec3f *);
extern s32 fx_rand_int(void);
extern void fx_rand_unit_vec(void *);
extern f32 fx_rand_float(void);
extern void dust_cloud_emitter_spawn(FighterDeathPose *, s32, f32, f32, f32, f32);
extern void debris_trail_emitter_create(s32, FighterDeathPose *, f32, f32, f32);
extern void smoke_trail_emitter_spawn(FighterDeathPose *, s32, f32, f32, f32, f32);
extern void fx_random_dir_toward_camera(s32, Vec3f *, f32, s32, s32, s32);
extern void shockwave_spawn(s32, FighterDeathPose *, Vec3f *, Color4 *, f32, f32, f32, f32);
extern void spark_burst_spawn_mtx(FighterDeathPose *, f32, f32, f32, f32, void *, u32, f32);
extern void explosion_cluster_spawn(FighterDeathPose *, f32, s32, s32, f32, f32);
extern void vec3_scale_random_range(FighterDeathPose *, f32, f32);
extern void actor_destroy(s32);
extern void debris_chunks_spawn_random(Vec3f *, f32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32);
extern void shockwave_spawn_flat(void *, s32, s32, f32, f32);
extern void water_splash_spawn(Vec3f *, f32, f32, f32, f32, f32);
extern void model_asset_load_by_name(const char *);
extern f32 sound_level_dist_scale_get(void);
extern FighterModelInst *hob_inst_create(const char *, s32);
extern void actor_ai_create(F5_PTR_CELL(FighterAiCtx) *, FighterActor *, void *, s32, void (*)(void), s32);
extern void ai_path_init_from_script(FighterAiCtx *, void *);
extern void actor_ai_update_sector(FighterAiCtx *);
extern void pose_to_mtx34_scaled(void *, Vec3f *, f32);
extern void model_apply_lighting(FighterModelInst *, u8 *, s32, s32);
extern FighterShadow *shadow_slot_acquire(f32, f32, s32, s32, s32);
extern void wingman_speech_init_slot(s8 *, s32);
extern void sndRemoveEmitter(u8 *);
extern void wingman_speech_release_voice(s8 *);
extern void shadow_slot_release(FighterShadow *);
extern void actor_ai_destroy(F5_PTR_CELL(FighterAiCtx) *);
extern void hob_inst_destroy(FighterModelInst *);
extern void ai_movement_update(FighterAiCtx *, f32);
extern s32 actor_ai_check_active(FighterAiCtx *);
extern s32 hob_inst_submit_scaled_visible(void *, FighterModelInst *, Vec3f *, f32, f32, s32);
extern void model_update_dynamic_lighting(FighterModelInst *, s32);
extern void shadow_slot_submit(void *, Vec3f *, FighterShadow *, u32);
extern void weapon_hit_fx_spawn(void *, s32);
extern s32 ai_apply_damage(FighterAiCtx *, void *);
extern void actor_list_remove(s32, FighterActor *);
extern void ai_movement_stop(FighterAiCtx *);
extern f32 ai_get_hp_percent(FighterAiCtx *);
extern void wingman_speech_on_friendly_fire(s8 *);
extern void c_memcpy(void *, void *, s32);
extern void actor_send_msg(s32, s32, void *);
extern void ai_turn_toward_lead_target(void *, void *, f32, f32);
extern s32 ai_check_line_of_fire(void *, void *, s32, f32 *);
extern s32 ai_get_target_id(void *);
extern void ai_apply_aim_spread(void *, void *, s32);
extern void actor_list_add();
extern void ai_weapon_init_from_script(void *, void *, s32, f32, f32, f32);
extern void ai_weapon_slot_init(void *, f32, f32, f32, f32, void *, f32, f32, f32);
extern void sndFXPitchbend(s32, u16);
extern s32 *hob_inst_get_bounds(void *);
extern void actor_integrate_vel(void *, f32);
extern void ai_acquire_target(void *, s32, s32, f32);
extern s32 ai_is_target_in_alt_cone(void *, F5_RET_ABI(void *, s32));
extern void ai_update_weapon(void *, f32, f32, s32);
extern f32 world_get_ground_height(void *, u16, void *);
extern s32 sndEmitterVoiceID(void *);
extern void pc_hle_idle_forever(void);
extern unsigned int pc_hle_running_thread(void);
extern void sound_emitter_update_actor(void *, FighterSfxVec3f *, FighterSfxVec3f *, s32);
extern void sound_emitter_start_actor(void *, FighterSfxVec3f *, FighterSfxVec3f *, s32);
extern f32 vec3_length_overlay(FighterSfxVec3f *);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
extern s32 sndCheckEmitter();
extern s32 sndUpdateEmitter();
void actor_droid_fighter_ai_init(FighterActor *actor);
s32 actor_droid_fighter_update_state(FighterState *state, FighterActor *actor, f32 *delta_time);
void actor_droid_fighter_update_sfx(FighterSfxState *sfx_state, FighterSfxBody *body, FighterSfxCamArg *camera_arg);
s32 actor_droid_bomber_drop_bomb(BomberActor *actor);
s32 flyby_sfx_pool_acquire(FlybyPool *pool, FighterSfxBody *pos, s32 sfx_idx);
void flyby_sfx_pool_release(FlybyPool *pool, s32 slot_idx);
void flyby_sfx_pool_update(FlybyPool *pool, u8 slot_idx, FighterSfxBody *pos);

extern void explosion_spawn(void *, f32, s32, f32, s32);
extern s32 spark_burst_spawn(void *, f32, f32, f32, f32, void *, u16, f32);
extern s32 pose_rotate_axis_angle(void *, void *, f32, s32);
extern u8 g_entity_type_lists[];
extern FlybyPool g_flyby_sfx_pool;
extern s32 sound_play_3d_weapon_sfx(void *, s32);
extern s32 ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);

void actor_droid_fighter_start_death(FighterDeathActor *actor, FighterDeathState *state, FighterDeathHitMsg *hit_msg) {

    FighterDeathPose *pose = F5_PTR_GET(actor->pose, FighterDeathPose);
    s32 is_space_level = 1;

    if (g_is_indoor_sector_level + g_has_heightmap_terrain != 0) {
        s32 headon = 0;
        if (hit_msg->proj_id != INVALID_IDX_U16 && hit_msg->attacker_id != INVALID_IDX_U16 && g_player_actor_id == hit_msg->attacker_id) {
            FighterDeathPose *proj_pose = actor_get_pose(hit_msg->proj_id);
            if (proj_pose != NULL && three_component_dot_product(&proj_pose->dir, &pose->dir) <= -0.9063077f) {
                headon = 1;
            }
        }
        is_space_level = 0;
        if (!headon && (s16)(fx_rand_int() % 100) >= 30) {
            fx_rand_unit_vec(&state->spin_axis);
            state->spin_speed = (fx_rand_float() * 2.0f + 5.0f) * 60.0f;
            switch ((s16)(fx_rand_int() % 7)) {
            case FIGHTER_TRAIL_DUST_A:
            case FIGHTER_TRAIL_DUST_B:
                dust_cloud_emitter_spawn(pose, actor->actor_id, 6.0f, 5.0f, 1.0f, 2.0f);
                return;
            case FIGHTER_TRAIL_DEBRIS_A:
            case FIGHTER_TRAIL_DEBRIS_B:
                debris_trail_emitter_create(actor->actor_id, pose, 1.2f, 12.0f, 5.0f);
                return;
            case FIGHTER_TRAIL_DEBRIS_SMOKE:
                debris_trail_emitter_create(actor->actor_id, pose, 1.2f, 12.0f, 5.0f);
            case FIGHTER_TRAIL_SMOKE_A:
            case FIGHTER_TRAIL_SMOKE_B:
                smoke_trail_emitter_spawn(pose, actor->actor_id, 6.0f, 4.0f, 1.0f, 2.0f);
                return;
            default:
                return;
            }
        }
    }

    {
        Vec3f shock_dir;
        Color4 shock_color = { 0xFA, 0xF5, 0xFF, 0x80 };
        FighterDeathPose spark_pose;
        Vec3f rot_axis;

        switch ((s16)(fx_rand_int() % 3)) {
        case FIGHTER_BLAST_SHOCKWAVE:
            explosion_spawn(pose, state->model_scale * 0.02f, 1, 0.0f, -1);
            fx_random_dir_toward_camera(0, &shock_dir, 0.0f, 0x28, 0xF, 1);
            if (is_space_level != 0) {
                shockwave_spawn(1, pose, &shock_dir, &shock_color, 1.0f, 7.0f, 0.4f, 1.0f);
            }
            spark_burst_spawn(pose, 0.3f, 12.0f, 2.0f, 0.5f, 0, F5_PTR_GET(actor->model_inst, FighterDeathModel)->sector_id, -1.0f);
            spark_burst_spawn_mtx(pose, 0.5f, 20.0f, 2.0f, 0.5f, 0, F5_PTR_GET(actor->model_inst, FighterDeathModel)->sector_id, -1.0f);
            break;
        case FIGHTER_BLAST_CLUSTER:
            explosion_cluster_spawn(pose, 2.0f, 6, 0xA, 0.06f, 0.09f);
            spark_burst_spawn_mtx(pose, 0.5f, 20.0f, 2.0f, 0.5f, 0, F5_PTR_GET(actor->model_inst, FighterDeathModel)->sector_id, -1.0f);
            fx_rand_unit_vec(&shock_dir);
            {
                f32 shock_life = (fx_rand_float() - 0.5f) * 2.0f * 0.1f + 0.95f;
                f32 shock_alpha = fx_rand_float() * 0.2f + 0.6f;
                shockwave_spawn(0x8002, pose, &shock_dir, &shock_color, 6.0f, 10.0f, shock_life, shock_alpha);
            }
            break;
        case FIGHTER_BLAST_SPARKS: {
            s32 i;
            s32 burst_count;
            spark_pose = *pose;
            explosion_spawn(pose, state->model_scale * 0.02f, 1, 0.0f, -1);
            burst_count = (s16)(fx_rand_int() % 4) + 5;
            for (i = 0; i < burst_count; i++) {
                f32 spark_scale;
                f32 spark_speed;
                fx_rand_unit_vec(&spark_pose);
                vec3_scale_random_range(&spark_pose, 0.5f, 2.0f);
                spark_pose.pos.x += pose->pos.x;
                spark_pose.pos.y += pose->pos.y;
                spark_pose.pos.z += pose->pos.z;
                fx_rand_unit_vec(&rot_axis);
                pose_rotate_axis_angle(&spark_pose, &rot_axis, (fx_rand_float() - 0.5f) * 2.0f * 180.0f, 0);
                spark_scale = (fx_rand_float() - 0.5f) * 2.0f * 0.4f + 0.7f;
                spark_speed = (fx_rand_float() - 0.5f) * 2.0f * 4.0f + 20.0f;
                spark_burst_spawn_mtx(&spark_pose, spark_scale, spark_speed, 2.0f, 0.5f, 0, F5_PTR_GET(actor->model_inst, FighterDeathModel)->sector_id, -1.0f);
            }
            break;
        }
        }
    }
    actor_destroy(actor->actor_id);
}

void actor_droid_fighter_ground_impact(FighterImpactActor *actor, FighterImpactState *state, Vec3f *position, u16 *surface_flags) {

    switch (*surface_flags) {
    case SURFACE_TERRAIN:
    case SURFACE_ROCK:
    case SURFACE_METAL: {
        FighterImpactPos impact_pos;
        debris_chunks_spawn_random(position, 3.0f, 3, 6, 10.0f, 5.0f, 1.2f, 0.5f, 1.0f, 0.4f, 20.0f, 4.0f, 0xA, 0x3C,
                      F5_PTR_GET(actor->model_inst, FighterImpactModel) != NULL ? F5_PTR_GET(actor->model_inst, FighterImpactModel)->sector_id : 0xFFFF);
        impact_pos.v.x = position->x;
        impact_pos.v.y = position->y - 1.0f;
        impact_pos.v.z = position->z;
        shockwave_spawn_flat(&impact_pos, 0, 0, 20.0f, 1.0f);
        explosion_spawn(position, state->bound_radius * 0.001f, 1, 0, -1);
        break;
    }
    case SURFACE_WATER:
        debris_chunks_spawn_random(position, 3.0f, 3, 6, 10.0f, 5.0f, 1.2f, 0.5f, 1.0f, 0.4f, 20.0f, 4.0f, 0xA, 0x3C,
                      F5_PTR_GET(actor->model_inst, FighterImpactModel) != NULL ? F5_PTR_GET(actor->model_inst, FighterImpactModel)->sector_id : 0xFFFF);
        water_splash_spawn(position, 0.02f, 0.1f, 1.0f, 10.0f, 1.0f);
        spark_burst_spawn(position, 1.0f, 6.0f, 1.0f, 2.0f, 0,
                      F5_PTR_GET(actor->model_inst, FighterImpactModel) != NULL ? F5_PTR_GET(actor->model_inst, FighterImpactModel)->sector_id : 0xFFFF, 3.0f);
        break;
    }
}

static __inline__ s32 fighter_is_player(FighterCraftMgr *craft_mgr, s32 actor_id) {
    s32 i;
    if (actor_id == INVALID_IDX_U16) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (actor_id == craft_mgr->player_ids[i]) {
            return 1;
        }
    }
    return 0;
}

s32 actor_droid_fighter_handler(FighterActor *actor, u16 msg_id, void *event_data) {
    extern F5_RET_ABI(s16, s32) ai_get_faction(FighterAiCtx *);

    FighterState *state = F5_PTR_GET(actor->state, FighterState);

    switch (msg_id) {
    case ACTOR_MSG_PRELOAD: {
        u16 obj_type = ((FighterEventArg *)event_data)->obj_type;
        if (obj_type == LEVEL_OBJ_DROID_FIGHTER) {
            model_asset_load_by_name("dsf");
        } else if (obj_type == LEVEL_OBJ_DROID_BOMBER) {
            model_asset_load_by_name("dbmbr");
        } else {
            model_asset_load_by_name("smg2a");
        }
        return 0;
    }
    case ACTOR_MSG_INIT: {
        f32 flyby_dist;
        FighterModelInst *model_inst;

        flyby_dist = sound_level_dist_scale_get() * 50.0f;
        state->flyby_dist_sq = flyby_dist * flyby_dist;
        state->flyby_min_rel_spd = sound_level_dist_scale_get() * 100.0f;
        state->flyby_slot = 0xFF;
        if (((FighterEventArg *)event_data)->obj_type == LEVEL_OBJ_DROID_FIGHTER) {
            state->variant = 0;
            F5_PTR_SET(actor->model_inst, void, hob_inst_create("dsf", 0));
        } else if (((FighterEventArg *)event_data)->obj_type == LEVEL_OBJ_DROID_BOMBER) {
            state->variant = 1;
            F5_PTR_SET(actor->model_inst, void, hob_inst_create("dbmbr", 0));
        } else {
            state->variant = 2;
            F5_PTR_SET(actor->model_inst, void, hob_inst_create("smg2a", 0));
        }
        F5_PTR_SET(state->spawn_def, void, event_data);
        model_inst = F5_PTR_GET(actor->model_inst, void);
        {
            FighterModelDef *model_def = F5_PTR_GET(model_inst->model_def, FighterModelDef);
            f32 scale = model_def->model_scale * ((FighterEventArg *)event_data)->scale_x;
            F5_PTR_SET(model_inst->lod_info, FighterLodInfo, &k_droid_fighter_lod_dists);
            state->model_scale = scale;
            model_inst->flags |= 8;
            state->bound_radius = scale * model_def->bound_radius;
            state->sfx_active = 0;
        }
        actor_ai_create(&state->ai_ctx, actor, event_data, 0, actor_droid_fighter_ai_init, 0);
        ai_path_init_from_script(F5_PTR_GET(state->ai_ctx, FighterAiCtx), event_data);
        actor_ai_update_sector(F5_PTR_GET(state->ai_ctx, FighterAiCtx));
        state->sfx_active = 0;
        if (F5_PTR_GET(actor->model_inst, void) != NULL) {
            pose_to_mtx34_scaled(F5_PTR_GET(((FighterModelInst *)F5_PTR_GET(actor->model_inst, void))->mtx_buf, FighterMtxBuf)->mtx, F5_PTR_GET(actor->pose, Vec3f), state->model_scale);
        }
        model_apply_lighting(F5_PTR_GET(actor->model_inst, void), state->light_state, 0, 0);
        if (g_has_heightmap_terrain != 0 || (g_is_indoor_sector_level != 0 && ((FighterModelInst *)F5_PTR_GET(actor->model_inst, void))->sector_id != INVALID_IDX_U16)) {
            f32 shadow_w;
            f32 shadow_h;
            s32 shadow_tex;
            FighterShadow *shadow;
            switch (state->variant) {
            case FIGHTER_VARIANT_DSF:
                shadow_w = state->bound_radius * 1.5f * 1.2f;
                shadow_h = state->bound_radius * 1.5f * 1.5f;
                shadow_tex = 0xF;
                break;
            case FIGHTER_VARIANT_BOMBER:
                shadow_w = shadow_h = state->bound_radius * 1.5f * 0.8f;
                shadow_tex = 0x10;
                break;
            case FIGHTER_VARIANT_SMUGGLER:
            default:
                shadow_w = shadow_h = state->bound_radius * 1.5f;
                shadow_tex = 0x11;
                break;
            }
            shadow = shadow_slot_acquire(shadow_w, shadow_h, shadow_tex, 0, 0);
            F5_PTR_SET(state->shadow, FighterShadow, shadow);
            if (shadow != NULL) {
                shadow->max_height = 300.0f;
                shadow->alpha_scale = 1.0f;
                shadow->fade_rate = 0.3f;
            }
        } else {
            F5_PTR_SET(state->shadow, FighterShadow, NULL);
        }
        state->wingman_slot = -1;
        if (state->variant == 2 && ai_get_faction(F5_PTR_GET(state->ai_ctx, FighterAiCtx)) == AI_FACTION_ALLY) {
            wingman_speech_init_slot(&state->wingman_slot, 0x45);
        }
        break;
    }
    case ACTOR_MSG_FREE:
        if (state->sfx_active != 0) {
            sndRemoveEmitter(state->sfx_emitter);
        }
        flyby_sfx_pool_release(&g_flyby_sfx_pool, state->flyby_slot);
        wingman_speech_release_voice(&state->wingman_slot);
        if (F5_PTR_GET(state->shadow, FighterShadow) != NULL) {
            shadow_slot_release(F5_PTR_GET(state->shadow, FighterShadow));
        }
        actor_ai_destroy(&state->ai_ctx);
        hob_inst_destroy(F5_PTR_GET(actor->model_inst, void));
        break;
    case ACTOR_MSG_UPDATE:
        ai_movement_update(F5_PTR_GET(state->ai_ctx, FighterAiCtx), *(f32 *)event_data);
        if (actor_droid_fighter_update_state(state, actor, event_data) == 0 || actor_ai_check_active(F5_PTR_GET(state->ai_ctx, FighterAiCtx)) == 0) {
            actor_destroy(actor->actor_id);
            break;
        }
        actor_droid_fighter_update_sfx((FighterSfxState *)state, (FighterSfxBody *)F5_PTR_GET(actor->pose, Vec3f), event_data);
        pose_to_mtx34_scaled(((FighterModelInst *)F5_PTR_GET(actor->model_inst, void))->world_mtx, F5_PTR_GET(actor->pose, Vec3f), state->model_scale);
        break;
    case ACTOR_MSG_DRAW: {
        s32 drawn = 0;
        FighterShadow *shadow;
        if (hob_inst_submit_scaled_visible(event_data, F5_PTR_GET(actor->model_inst, void), F5_PTR_GET(actor->pose, Vec3f), state->model_scale, state->model_scale * 0.65f, 3) != 0) {
            model_update_dynamic_lighting(F5_PTR_GET(actor->model_inst, void), 0);
            drawn = 1;
        }
        shadow = F5_PTR_GET(state->shadow, FighterShadow);
        if (shadow != NULL && (drawn != 0 || g_is_indoor_sector_level == 0)) {
            FighterModelInst *model_inst = F5_PTR_GET(actor->model_inst, void);
            if (model_inst->flags & 8) {
                Vec3f *cam_pos = F5_PTR_GET(((FighterEventArg *)event_data)->cam_pos, Vec3f);
                f32 dx = F5_PTR_GET(actor->pose, Vec3f)->x - cam_pos->x;
                f32 dy = F5_PTR_GET(actor->pose, Vec3f)->y - cam_pos->y;
                f32 dz = F5_PTR_GET(actor->pose, Vec3f)->z - cam_pos->z;
                if (dx * dx + dy * dy + dz * dz < F5_PTR_GET(model_inst->lod_info, FighterLodInfo)->shadow_max_dist_sq) {
                    shadow_slot_submit(event_data, F5_PTR_GET(actor->pose, Vec3f), shadow, model_inst->sector_id);
                }
            } else {
                shadow_slot_submit(event_data, F5_PTR_GET(actor->pose, Vec3f), shadow, model_inst->sector_id);
            }
        }
        break;
    }
    case ACTOR_MSG_DAMAGE: {
        FighterDamageMsg *dmg_msg = (FighterDamageMsg *)event_data;
        if (g_is_indoor_sector_level == 0) {
            weapon_hit_fx_spawn(event_data, 0);
            if (state->combat_state == 1) {
                if (ai_apply_damage(F5_PTR_GET(state->ai_ctx, FighterAiCtx), event_data) != 0) {
                    actor_list_remove(((FighterEntityLists *)g_entity_type_lists)->list_ally, actor);
                    actor_list_remove(((FighterEntityLists *)g_entity_type_lists)->list_enemy, actor);
                    actor_list_remove(((FighterEntityLists *)g_entity_type_lists)->list_neutral, actor);
                    actor_droid_fighter_start_death((FighterDeathActor *)actor, (FighterDeathState *)state, event_data);
                    state->combat_state = 2;
                    ai_movement_stop(F5_PTR_GET(state->ai_ctx, FighterAiCtx));
                    *(s32 *)&state->crash_timer = 0;
                    sound_play_3d_weapon_sfx(F5_PTR_GET(actor->pose, Vec3f), 0x19);
                } else if (state->wingman_slot != -1) {
                    u16 weapon_type = dmg_msg->weapon_type;
                    if (weapon_type < 0xE && weapon_type != 6) {
                        if (fighter_is_player(&g_player_craft_mgr, dmg_msg->attacker_id)) {
                            if (ai_get_hp_percent(F5_PTR_GET(state->ai_ctx, FighterAiCtx)) < 50.0f) {
                                state->hit_warned = 1;
                                if (state->hit_reported == 0) {
                                    g_wingman_hit_alert_timer += 4.0f;
                                }
                            }
                            wingman_speech_on_friendly_fire(&state->wingman_slot);
                        }
                    }
                }
            }
            if (dmg_msg->proj_id != INVALID_IDX_U16) {
                actor_destroy(dmg_msg->proj_id);
            }
        }
        break;
    }
    }
    return 1;
}

s32 actor_droid_fighter_fire_laser(FighterActor *actor) {

    FighterFirePose fire_pose;
    FighterProjMsg proj_msg;
    f32 range_dist;
    FighterState *state = F5_PTR_GET(actor->state, FighterState);
    FighterAiCtx *ai_ctx;
    f32 lead_factor;
    s32 proj_type;
    s32 proj_id;
    f32 homing_str;
    f32 turn_rate;

    c_memcpy(&fire_pose, F5_PTR_GET(actor->pose, Vec3f), 0x30);
    ai_ctx = F5_PTR_GET(state->ai_ctx, FighterAiCtx);
    lead_factor = F5_PTR_GET(ai_ctx->spawn_def, FighterEventArg)->lead_factor;
    if (lead_factor > 0.0f) {
        ai_turn_toward_lead_target(ai_ctx, &fire_pose, 300.0f, lead_factor);
    }
    ai_apply_aim_spread(F5_PTR_GET(state->ai_ctx, FighterAiCtx), &fire_pose, 0);
    if (ai_check_line_of_fire(F5_PTR_GET(state->ai_ctx, FighterAiCtx), &fire_pose, 0, &range_dist) != 0) {
        switch (state->variant) {
        case FIGHTER_VARIANT_DSF:
            homing_str = F5_PTR_GET(state->spawn_def, FighterEventArg)->homing_str;
            turn_rate = F5_PTR_GET(state->spawn_def, FighterEventArg)->turn_rate;
            break;
        case FIGHTER_VARIANT_BOMBER:
            homing_str = F5_PTR_GET(state->spawn_def, FighterEventArg)->homing_str;
            turn_rate = F5_PTR_GET(state->spawn_def, FighterEventArg)->turn_rate;
            break;
        case FIGHTER_VARIANT_SMUGGLER:
            homing_str = F5_PTR_GET(state->spawn_def, FighterEventArg)->homing_str;
            turn_rate = F5_PTR_GET(state->spawn_def, FighterEventArg)->turn_rate;
            break;
        default:
            turn_rate = 0.0f;
            homing_str = 0.0f;
            break;
        }
        if (homing_str > 0.0f) {
            proj_type = 4;
            if (F5_PTR_GET(state->ai_ctx, FighterAiCtx)->flags & 0x20) {
                proj_type = 5;
            }
            proj_id = ai_fire_projectile(F5_PTR_GET(state->ai_ctx, FighterAiCtx), proj_type, &fire_pose, &k_droid_fighter_laser_scale, 1, 360.0f, range_dist);
            proj_msg.msg_type = 0;
            proj_msg.u.s.target_id = ai_get_target_id(F5_PTR_GET(state->ai_ctx, FighterAiCtx));
            proj_msg.u.s.homing_str = homing_str;
            proj_msg.u.s.turn_rate = turn_rate;
            if (turn_rate <= 0.1f) {
                proj_msg.u.s.turn_rate = 0.1f;
            }
            actor_send_msg(proj_id, ACTOR_MSG_CUSTOM_CMD, &proj_msg);
        } else {
            proj_type = 2;
            if (F5_PTR_GET(state->ai_ctx, FighterAiCtx)->flags & 0x20) {
                proj_type = 3;
            }
            proj_id = ai_fire_projectile(F5_PTR_GET(state->ai_ctx, FighterAiCtx), proj_type, &fire_pose, &k_droid_fighter_laser_scale, 1, 300.0f, range_dist);
        }
        proj_msg.msg_type = 1;
        proj_msg.u.s.life_time = 1.6666666f;
        actor_send_msg(proj_id, ACTOR_MSG_CUSTOM_CMD, &proj_msg);
        sound_play_3d_weapon_sfx(&fire_pose, 0x1A);
    }
    return 0;
}

const u32 k_ro_droid_fighter_scale_vec[3] = { 0x3BD844D0U, 0x3BD844D0U, 0x3BD844D0U };

void actor_droid_fighter_ai_init(FighterActor *actor) {
    extern F5_RET_ABI(s16, s32) ai_get_faction();

    FighterState *state;
    FighterAiCtx *ai_ctx;

    state = F5_PTR_GET(actor->state, FighterState);
    ai_ctx = F5_PTR_GET(state->ai_ctx, FighterAiCtx);
    state->combat_state = 1;
    ai_ctx->flags |= 0x10;
    ai_weapon_init_from_script(F5_PTR_GET(state->ai_ctx, FighterAiCtx), &actor_droid_fighter_fire_laser, 0, 300.0f, 450.0f, 0);
    if (state->variant == 1) {
        ai_weapon_slot_init(F5_PTR_GET(state->ai_ctx, FighterAiCtx)->weapon_slot_1, 1.0f, 0.0f, 1.0f, 0.0f, &actor_droid_bomber_drop_bomb, 300.0f, 450.0f, 0.0f);
    }
    switch (ai_get_faction(F5_PTR_GET(actor->ai_ctx, FighterAiCtx))) {
    case AI_FACTION_ENEMY:
        actor_list_add(((FighterInitLists *)g_entity_type_lists)->list_enemy_a, actor);
        actor_list_add(((FighterInitLists *)g_entity_type_lists)->list_enemy_b, actor);
        break;
    case AI_FACTION_ALLY:
        actor_list_add(((FighterInitLists *)g_entity_type_lists)->list_ally_a, actor);
        actor_list_add(((FighterInitLists *)g_entity_type_lists)->list_ally_b, actor);
        break;
    default:
        actor_list_add(((FighterInitLists *)g_entity_type_lists)->list_neutral_a, actor);
        actor_list_add(((FighterInitLists *)g_entity_type_lists)->list_neutral_b, actor);
        break;
    }
    if (g_is_indoor_sector_level == 0) {
        actor_list_add(((FighterInitLists *)g_entity_type_lists)->list_collidable, actor);
    }
}

s32 actor_droid_fighter_update_state(FighterState *state, FighterActor *actor, f32 *delta_time) {

    s32 bounds_pos[3];
    s32 surface_flags[0x10];
    FighterAiCtx *ai_ctx = F5_PTR_GET(state->ai_ctx, FighterAiCtx);
    FighterSfxBody *body = &ai_ctx->body;

    switch (state->combat_state) {
    case FIGHTER_STATE_ACTIVE:
        if (g_is_indoor_sector_level == 0) {
            ai_acquire_target(ai_ctx, 5, 0, *delta_time);
            if (ai_is_target_in_alt_cone(F5_PTR_GET(state->ai_ctx, FighterAiCtx), 0) != 0) {
                ai_update_weapon(F5_PTR_GET(state->ai_ctx, FighterAiCtx), *delta_time, 0, 0);
            }
        }
        return 1;
    case FIGHTER_STATE_CRASHING: {
        s32 *bounds;
        FighterModelInst *model_inst;
        u16 sector_id;

        body->vel.y += 3.0f;
        body->vel.x *= 0.99f;
        body->vel.z *= 0.99f;
        state->crash_timer += *delta_time;
        if (state->crash_timer > 1.0f) {
            state->crash_timer = 1.0f;
        }
        if (state->sfx_active != 0) {
            sndFXPitchbend(sndEmitterVoiceID(state->sfx_emitter), (u16)((u32)(state->crash_timer * 8191.0f) + 0x2000));
        }
        pose_rotate_axis_angle(body, &state->tumble_axis, state->roll_speed * *delta_time, 0);
        actor_integrate_vel(actor, *delta_time);
        {
            s32 *dst = bounds_pos;
            bounds = hob_inst_get_bounds(F5_PTR_GET(actor->model_inst, void));
            dst[0] = bounds[0];
            dst[1] = bounds[1];
            dst[2] = bounds[2];
        }
        model_inst = (FighterModelInst *)F5_PTR_GET(actor->model_inst, void);
        sector_id = (model_inst != NULL) ? model_inst->sector_id : 0xFFFF;
        if (world_get_ground_height(body, sector_id, surface_flags) < body->pos.y) {
            actor_droid_fighter_ground_impact((FighterImpactActor *)actor, (FighterImpactState *)state, (Vec3f *)body, (u16 *)surface_flags);
            sound_play_3d_weapon_sfx(bounds_pos, 0x19);
            actor_destroy(actor->actor_id);
        } else {
            sound_play_3d_weapon_sfx(bounds_pos, 0x1B);
        }
        return 1;
    }
    default:
        return 1;
    }
}

inline static void sub_vec3(FighterSfxVec3f *dst, FighterSfxVec3f *a, FighterSfxVec3f *b) {
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

void actor_droid_fighter_update_sfx(FighterSfxState *sfx_state, FighterSfxBody *body, FighterSfxCamArg *camera_arg) {

    f32 dist_sq;
    f32 delta;
    dist_sq = body->pos.x - F5_PTR_GET(camera_arg->cam_body, FighterSfxBody)->pos.x;
    dist_sq *= dist_sq;
    delta = body->pos.y - F5_PTR_GET(camera_arg->cam_body, FighterSfxBody)->pos.y;
    dist_sq += delta * delta;
    delta = body->pos.z - F5_PTR_GET(camera_arg->cam_body, FighterSfxBody)->pos.z;
    dist_sq += delta * delta;
    delta = k_sfx_droid_fighter_range * k_sfx_droid_fighter_range;
    if (sfx_state->sfx_active != 0) {
        if (dist_sq > (delta + 50.0f)) {
            sfx_state->sfx_active = 0;
            sndRemoveEmitter(sfx_state->sfx_emitter);
            return;
        }
        switch (sfx_state->variant) {
        case FIGHTER_VARIANT_DSF:
        case FIGHTER_VARIANT_BOMBER:
            sound_emitter_update_actor(&sfx_state->sfx_emitter, &body->pos, &body->vel, 4);
            break;
        case FIGHTER_VARIANT_SMUGGLER:
            sound_emitter_update_actor(&sfx_state->sfx_emitter, &body->pos, &body->vel, 0x23);
            break;
        }
    } else if (dist_sq < delta) {
        sfx_state->sfx_active = 1;
        switch (sfx_state->variant) {
        case FIGHTER_VARIANT_DSF:
        case FIGHTER_VARIANT_BOMBER:
            sound_emitter_start_actor(&sfx_state->sfx_emitter, &body->pos, &body->vel, 4);
            break;
        case FIGHTER_VARIANT_SMUGGLER:
            sound_emitter_start_actor(&sfx_state->sfx_emitter, &body->pos, &body->vel, 0x23);
            break;
        }
    }
    if (dist_sq <= sfx_state->flyby_dist_sq) {
        if (sfx_state->flyby_slot == 0xFF) {
            if (sfx_state->sfx_active != 0) {
                FighterSfxVec3f rel_vel[1];
                sub_vec3(&rel_vel[0], &F5_PTR_GET(camera_arg->cam_body, FighterSfxBody)->vel, &body->vel);
                if (vec3_length_overlay(&rel_vel[0]) >= sfx_state->flyby_min_rel_spd) {
                    sfx_state->flyby_slot = flyby_sfx_pool_acquire(&g_flyby_sfx_pool, body, 0x1C);
                }
                return;
            }
        } else if (sfx_state->sfx_active != 0) {
            flyby_sfx_pool_update(&g_flyby_sfx_pool, sfx_state->flyby_slot, body);
            return;
        }
    }
    flyby_sfx_pool_release(&g_flyby_sfx_pool, sfx_state->flyby_slot);
    sfx_state->flyby_slot = 0xFF;
}

const u32 k_ro_droid_fighter_zero_buf[6] = { 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U };

s32 actor_droid_bomber_drop_bomb(BomberActor *actor) {

    Vec3f bomb_scale = k_droid_fighter_scale_vec;
    BomberPose bomb_pose;
    BomberPose *src_pose;

    c_memcpy(&bomb_pose, F5_PTR_GET(actor->pose, BomberPose), sizeof(BomberPose));
    src_pose = F5_PTR_GET(actor->pose, BomberPose);
    bomb_pose.vel.x = src_pose->vel.x + (src_pose->fwd.x * 10.0f);
    bomb_pose.vel.y = src_pose->vel.y + (src_pose->fwd.y * 10.0f) + 10.0f;
    bomb_pose.vel.z = src_pose->vel.z + (src_pose->fwd.z * 10.0f);
    ai_fire_projectile(F5_PTR_GET(actor->ai_ctx, FighterAiCtx), 8, &bomb_pose, &bomb_scale, 0, 0, -1.0f);
    sound_play_3d_weapon_sfx(&bomb_pose, 0x57);
    return 0;
}

void flyby_sfx_pool_reset(FlybyPool *pool) {
    pool->active_mask = 0;
}

s32 flyby_sfx_pool_acquire(FlybyPool *pool, FighterSfxBody *pos, s32 sfx_idx) {
    s32 slot_idx;
    FlybySlot *slot_entry;
    FlybySfxEntry *sfx_entry;

    if (g_current_level_id == LEVEL_SPECIAL_DARK) {
        return 0xFF;
    }
    if (pool->active_mask & 1) {
        slot_idx = 0xFF;
        if (!(pool->active_mask & 2)) {
            slot_idx = 1;
        }
    } else {
        slot_idx = 0;
    }
    if (slot_idx != 0xFF) {
        if ((((s32)pool->active_mask >> slot_idx) ^ 1) & 1) {
            slot_entry = (FlybySlot *)((slot_idx * sizeof(FlybySlot)) + (ulong)pool);
            sfx_entry = &k_weapon_sfx_table[sfx_idx];
            sndAddEmitter(slot_entry, pos, &k_droid_fighter_zero_buf, sfx_entry->max_dist * sound_level_dist_scale_get(), sfx_entry->falloff, 1, sfx_entry->sfx_id, sfx_entry->vol, sfx_entry->prio);
            slot_entry->vol = sfx_entry->vol;
            pool->active_mask |= 1 << slot_idx;
        }
    }
    return slot_idx;
}

void flyby_sfx_pool_release(FlybyPool *pool, s32 slot_idx) {
    u8 idx = slot_idx;
    FlybySlot *slot_entry;

    if (idx != 0xFF) {
        if ((pool->active_mask >> idx) & 1) {
            hwDisableIrq();
            slot_entry = &pool->slots[idx];
            if (sndCheckEmitter(slot_entry) != 0) {
                sndRemoveEmitter(slot_entry);
            }
            hwEnableIrq();
            pool->active_mask &= ~(1 << idx);
        }
    }
}

void flyby_sfx_pool_update(FlybyPool *pool, u8 slot_idx, FighterSfxBody *pos) {
    s32 idx;
    FlybySlot *slot_entry;

    idx = slot_idx;
    if ((idx != 0xFF) && (((s32)pool->active_mask >> idx) & 1)) {
        slot_entry = &pool->slots[idx];
        sndUpdateEmitter(slot_entry, pos, &k_flyby_sfx_zero_vel, slot_entry->vol);
    }
}
