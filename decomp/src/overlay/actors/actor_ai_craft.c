/* Merged Pure-C TU: overlay/actors/actor_ai_craft (13 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "actor_messages.h"
#include "ovl_enums.h"

typedef union WingmanVoiceRefCounts {
    u8 counts[6];
    u8 base[1];
    u8 first;
} WingmanVoiceRefCounts;

extern WingmanVoiceRefCounts g_wingman_voice_ref_counts;

typedef enum AiCraftCombatState {
    AI_CRAFT_STATE_COMBAT = 1,
    AI_CRAFT_STATE_DYING  = 2
} AiCraftCombatState;

/* AI craft context / model flags and sentinel voice craft IDs */
enum {
    AI_CRAFT_FLAG_ALERTABLE   = 0x10,
    AI_CRAFT_FLAG_ENEMY_LASER = 0x20,
    AI_CRAFT_MODEL_SHADOW_LOD = 0x08,
    WINGMAN_CRAFT_MISSION_OBJ   = 0x2A,
    WINGMAN_CRAFT_DROID_FIGHTER = 0x45
};
#include "level_ids.h"
#include "bfn_vec3f.h"

typedef struct {
    u8 pad0[0x24];
    Vec3f vel;
} AiCraftWakeVel;
typedef struct {
    u8 pad0[0x8];
    F5_PTR_CELL(AiCraftWakeVel) pose;
    F5_PTR_CELL(void) model_inst;
    u32 ai_ctx;
    s32 actor_id;
} AiCraftWakeActor;
typedef struct {
    u8 pad0[0x50];
    s32 craft_kind;
    s32 has_path;
    s32 visible;
    u8 pad5C[0x38];
    f32 wake_timer;
} AiCraftWakeState;
typedef struct {
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    Vec3f vel2;
    u8 pad30[0x10];
} AiCraftWakeSample;
typedef struct {
    f32 x, y, z;
} AiCraftVec3f;
typedef struct {
    u8 pad0[0x3C];
    f32 model_scale;
    u8 pad40[0x10];
    f32 bound_radius;
} AiCraftModelDef;
typedef struct {
    u8 pad0[0x10];
    f32 shadow_max_dist_sq;
} AiCraftLodInfo;
typedef struct {
    u32 header;
    u8 mtx34[0x30];
} AiCraftMtxBuf;
typedef struct {
    F5_PTR_CELL(AiCraftModelDef) model_def;
    F5_PTR_CELL(AiCraftLodInfo) lod_info;
    u16 flags;
    u8 padA[4];
    u16 sector_id;
    u8 pad10[0xC];
    F5_PTR_CELL(AiCraftMtxBuf) mtx_buf;
} AiCraftModelInst;
typedef struct {
    u8 pad0[0x14];
    f32 y_bias;
    u8 pad18[8];
    f32 alpha_scale;
    f32 max_height;
    f32 fade_rate;
} AiCraftShadow;
typedef struct {
    f32 max_height;
    f32 alpha_scale;
    f32 height_mult;
    f32 width_mult;
    f32 y_bias;
    f32 fade_rate;
    u32 tex_id;
} AiCraftShadowCfg;
typedef struct {
    u8 pad0[0x47];
    u8 color_a;
} AiCraftSpawnDef;
typedef struct {
    u8 pad0[8];
    u32 flags;
    u8 padC[0x220];
    s32 actor_id;
    F5_PTR_CELL(AiCraftSpawnDef) spawn_def;
    u8 pose[0x24];
    Vec3f vel;
} AiCraftAiCtx;
typedef struct {
    f32 dt;
    F5_PTR_CELL(AiCraftVec3f) cam_pos;
    u16 sub_type;
    u8 padA[0x1E];
    f32 scale_x;
    u8 pad2C[0x24];
    u8 lod_data[0x30];
    u32 craft_kind;
    f32 scale_extra;
    u8 pad88[0x20];
    f32 path_speed;
} AiCraftEventArg;
typedef struct {
    s32 proj_id;
    s32 attacker_id;
    u16 weapon_type;
} AiCraftDamageMsg;
typedef struct {
    F5_PTR_CELL(void) spawn_def;
    F5_PTR_CELL(AiCraftAiCtx) ai_ctx;
    u8 sfx_emitter[0x44];
    u8 sfx_active;
    u8 pad4D;
    u8 combat_state;
    u8 pad4F;
    u32 craft_kind;
    u8 has_path;
    u8 sfx_enabled;
    u8 pad56[2];
    s32 visible;
    f32 bound_radius;
    f32 model_scale;
    f32 scale_extra;
    f32 death_timer;
    s32 hp_gn1;
    s32 hp_gn2;
    F5_PTR_CELL(AiCraftShadow) shadow;
    u8 light_state[3];
    u8 flyby_slot;
    f32 flyby_dist_sq;
    f32 flyby_min_rel_spd;
    s8 wingman_slot;
    u8 pad85[7];
    s32 hit_warned;
    s32 hit_reported;
    s32 wake_timer;
} AiCraftState;
typedef struct {
    s32 actor_flags;
    F5_PTR_CELL(AiCraftState) state;
    F5_PTR_CELL(AiCraftVec3f) pose;
    F5_PTR_CELL(void) model_inst;
    u32 ai_ctx;
    s32 actor_id;
} AiCraftActor;
typedef struct {
    u8 pad0[0x1B8];
    s32 player_ids[2];
} AiCraftPlayerMgr;
typedef struct {
    u8 pad0[0xE0];
    f32 lead_factor;
} AiCraftFireSpawnDef;
typedef struct {
    u8 pad0[8];
    s32 flags;
    u8 padC[0x224];
    F5_PTR_CELL(AiCraftFireSpawnDef) spawn_def;
    u8 pose[0x24];
} AiCraftFireAiCtx;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(AiCraftFireAiCtx) ai_ctx;
    u8 pad8[0x47];
    u8 shot_idx;
    s32 craft_kind;
    u8 pad54[0x18];
    s32 barrel_hps[2];
} AiCraftFireState;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(AiCraftFireState) state;
    F5_PTR_CELL(void) pose;
    F5_PTR_CELL(void) model_inst;
} AiCraftFireActor;
typedef struct {
    f32 x, y, z;
} AiCraftDeathVec3f;
typedef struct {
    f32 x, y, z, w;
} Quat;
typedef struct {
    AiCraftDeathVec3f pos;
    AiCraftDeathVec3f dir;
    AiCraftDeathVec3f up;
    AiCraftDeathVec3f vel;
} AiCraftDeathPose;
typedef struct {
    AiCraftDeathVec3f pos;
    f32 rad;
} AiCraftDeathBounds;
typedef struct {
    u8 pad0[0x50];
    u32 craft_kind;
    u8 pad54[0x44];
    AiCraftDeathVec3f tumble_axis;
    f32 roll_angle;
    f32 smoke_timer;
    f32 space_crash_timer;
} AiCraftDeathState;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(AiCraftDeathPose) pose;
    F5_PTR_CELL(void) model_inst;
    u32 ai_ctx;
    s32 actor_id;
} AiCraftDeathActor;
typedef struct {
    f32 x, y, z;
} AiCraftSfxVec3f;
typedef struct {
    s32 sfx_hdr;
    f32 max_dist;
} AiCraftSfxEntry;
typedef struct {
    u8 pad0[8];
    u8 sfx_emitter[0x44];
    u8 sfx_active;
    u8 pad4D[3];
    s32 craft_kind;
    u8 pad54[0x27];
    u8 flyby_slot;
    f32 flyby_dist_sq;
    f32 flyby_min_rel_spd;
} AiCraftSfxState;
typedef struct {
    AiCraftSfxVec3f pos;
    u8 basis[0x18];
    AiCraftSfxVec3f vel;
} AiCraftSfxPose;
typedef struct {
    f32 dt;
    F5_PTR_CELL(AiCraftSfxPose) listener_pose;
} AiCraftSfxEvent;
typedef struct {
    s8 voice_id;
    u8 avail_mask;
    u8 pad2[6];
    s32 hit_warned;
    s32 hit_reported;
} WingmanSpeechSlot;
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
} AiCraftEntityLists;
typedef struct {
    s8 voice_id;
    u8 avail_mask;
    u8 pad2[2];
    s32 reserved_4;
    s32 hit_warned;
    s32 hit_reported;
} WingmanSpeechInit;

extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern const char k_str_gn1[];
extern const char k_str_gn2[];
extern u8 g_current_level_id;
extern u8 g_is_cutscene_active;
extern u8 k_level_default_craft[];
extern s32 g_flyby_sfx_pool;
extern f32 g_wingman_hit_alert_timer;
extern F5_PTR_CELL(const char) k_craft_model_names[];
extern AiCraftShadowCfg k_ai_craft_shadow_cfgs[];
extern AiCraftPlayerMgr g_player_craft_mgr;
extern s32 k_ai_craft_fire_sfx_ids[];
extern const s32 k_ai_craft_engine_sfx_ids[];
extern AiCraftSfxEntry k_sfx_ai_craft_engine;
extern F5_PTR_CELL(s32) k_wingman_voice_line_tables[];
extern AiCraftEntityLists g_entity_type_lists;

extern s32 hob_inst_get_hardpoint(void *, char *, s32, AiCraftWakeSample *, void *, s32);
extern f32 fx_rand_float(void);
extern void craft_wake_spawn(s32, AiCraftWakeSample *, f32, f32, f32, f32, f32, s32, f32);
extern void quat_rotate_vector(void *, void *, void *);
extern void debris_trail_emitter_create(s32, void *, f32, f32, f32);
extern void dust_cloud_emitter_spawn(void *, s32, f32, f32, f32, f32);
extern void smoke_trail_emitter_spawn(void *, s32, f32, f32, f32, f32);
extern void water_spray_spawn_at_actor(s32, void *);
extern void explosion_cluster_spawn(void *, f32, s32, s32, f32, f32);
extern s32 model_asset_load_by_name(const char *);
extern f32 sound_level_dist_scale_get(void);
extern AiCraftModelInst *hob_inst_create(const char *, s32);
extern void hob_inst_get_hardpoint_count(void *, const char *, s32 *);
extern void actor_ai_create(AiCraftAiCtx **, AiCraftActor *, void *, s32, void (*)(void), s32);
extern s32 ai_path_init_from_script(AiCraftAiCtx *, void *);
extern void actor_ai_update_sector(AiCraftAiCtx *);
extern void pose_to_mtx34_scaled(void *, AiCraftVec3f *, f32);
extern void model_apply_lighting(void *, u8 *, u8 *, AiCraftSpawnDef *);
extern AiCraftShadow *shadow_slot_acquire(f32, f32, u16, s32, s32);
extern void shadow_slot_release(AiCraftShadow *);
extern void sndRemoveEmitter(u8 *);
extern void actor_ai_destroy(AiCraftAiCtx **);
extern void hob_inst_destroy(void *);
extern void ai_movement_update(AiCraftAiCtx *, f32);
extern s32 actor_ai_check_active(AiCraftAiCtx *);
extern void actor_destroy(s32);
extern s32 hob_inst_submit_visible(void *, void *, s32, f32, s32);
extern s32 hob_inst_submit_scaled_visible(void *, void *, AiCraftVec3f *, f32, f32, s32);
extern void shadow_slot_submit(void *, AiCraftVec3f *, AiCraftShadow *, u32);
extern s32 model_update_dynamic_lighting(void *, s32);
extern void weapon_hit_fx_spawn(void *, s32);
extern s32 ai_apply_damage(AiCraftAiCtx *, void *);
extern void ai_movement_stop(AiCraftAiCtx *);
extern f32 ai_get_hp_percent(AiCraftAiCtx *);
extern void c_memcpy(void *, void *, u32);
extern void hob_inst_get_hardpoint_indexed(void *, s32, s32, s32 *, void *, void *, s32);
extern void ai_turn_toward_lead_target(void *, void *, f32, f32);
extern s32 ai_check_line_of_fire(void *, void *, s32, f32 *);
extern void ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
extern void ai_apply_aim_spread(void *, void *, s32);
extern void pose_rotate_axis_angle(AiCraftDeathPose *, AiCraftDeathVec3f *, f32, s32);
extern void spark_arc_spawn_between(s32, AiCraftDeathVec3f *, AiCraftDeathVec3f *, AiCraftDeathVec3f *, f32);
extern void smoke_puff_spawn_at_pos(AiCraftDeathVec3f *);
extern void actor_integrate_vel(AiCraftDeathActor *, f32);
extern f32 ground_follow_height_default(AiCraftDeathActor *, s32);
extern void actor_local_to_world_pos(s32, AiCraftDeathVec3f *, F5_RET_ABI(void *, s32));
extern void shockwave_spawn_raw(s32, AiCraftDeathPose *, s32, f32, f32, f32);
extern void debris_chunks_spawn_random(void *, f32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32);
extern void quat_multiply(Quat *, Quat *, Quat *);
extern void pose_rotate_by_quat(AiCraftDeathPose *, Quat *, s32);
extern void shockwave_spawn(s32, AiCraftDeathPose *, s32, s32, f32, f32, f32, f32);
extern void shadow_spawn_scorch_decal(f32, f32, f32, f32, s32, f32);
extern f32 vec3_length(void *);
extern void *actor_get_entry(s32);
extern void ai_acquire_target(void *, s32, s32, f32);
extern s32 ai_is_target_in_alt_cone(void *, F5_RET_ABI(void *, s32));
extern void ai_update_weapon(void *, f32, f32, s32);
extern f32 vec3_length_overlay(AiCraftSfxVec3f *);
extern void sound_emitter_start_actor(void *, void *, void *, s32);
extern void sound_emitter_update_actor(void *, void *, void *, s32);
extern u8 flyby_sfx_pool_acquire(void *, void *, s32);
extern void flyby_sfx_pool_update(void *, u8, void *);
extern void speech_queue_back(s32, s32, f32, s32);
extern s32 actor_list_add();
extern F5_RET_ABI(s16, s32) ai_get_faction();
extern void ai_weapon_init_from_script(void *, void *, s32, f32, f32, f32);
extern void mem_zero_dcache(void *, s32);
s32 actor_ai_craft_update_state(AiCraftState *state_obj, f32 *event_data);
void actor_ai_craft_update_sfx(AiCraftSfxState *sfx_state, AiCraftSfxPose *pose, AiCraftSfxEvent *event_data);
void wingman_speech_on_friendly_fire(WingmanSpeechSlot *slot);
void actor_ai_craft_ai_init(AiCraftActor *ai_state);
void wingman_speech_release_voice(s8 *voice_slot);
void wingman_speech_init_slot(WingmanSpeechInit *init, s32 craft_kind);

extern void *hob_inst_get_bounds(void *);
extern void explosion_spawn(void *, f32, s32, f32, s32);
extern s32 fx_rand_int(void);
extern void quat_from_unit_axis_angle(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void flyby_sfx_pool_release(void *, s32);
extern s32 sound_play_3d_weapon_sfx(s32, s32);
extern u8 k_wingman_voice_line_counts[];

void actor_ai_craft_update_wake(AiCraftWakeActor *actor_obj, AiCraftWakeState *state_obj, f32 delta_time) {
    AiCraftWakeSample wake_sample;
    f32 scale;
    s32 i;
    AiCraftWakeVel *pose_vel;

    if (state_obj->visible == 0) {
        return;
    }
    if (state_obj->craft_kind != 4) {
        return;
    }
    state_obj->wake_timer -= delta_time;
    if (state_obj->wake_timer <= 0.0f) {
        f32 speed_norm;
        state_obj->wake_timer = 0.1f;
        pose_vel = F5_PTR_GET(actor_obj->pose, AiCraftWakeVel);
        speed_norm = sqrtf(pose_vel->vel.x * pose_vel->vel.x + pose_vel->vel.z * pose_vel->vel.z) / 5.0f;
        scale = (speed_norm < 1.0f) ? speed_norm : 1.0f;
        if (scale > 0.0f) {
#ifdef PC_PORT
            /* PC_PORT: loop below mutates s_wk[2] in-place; N64 RDRAM has no write-protection on .rodata so const worked on hardware, whereas Linux/Windows map .rodata read-only (SIGSEGV). */
            static char s_wk[] = "wkX";
#else
            static const char s_wk[] = "wkX";
#endif
            for (i = 0; i < 2; i++) {
                ((char *)s_wk)[2] = '1' + i;
                hob_inst_get_hardpoint(F5_PTR_GET(actor_obj->model_inst, void), (char *)s_wk, 0, &wake_sample, 0, 0);
                wake_sample.dir.x = -wake_sample.dir.x;
                wake_sample.dir.y = -wake_sample.dir.y;
                wake_sample.dir.z = -wake_sample.dir.z;
                wake_sample.pos.x += wake_sample.dir.x * 0.1f;
                wake_sample.pos.y += wake_sample.dir.y * 0.1f;
                wake_sample.pos.z += wake_sample.dir.z * 0.1f;
                wake_sample.vel2 = F5_PTR_GET(actor_obj->pose, AiCraftWakeVel)->vel;
                craft_wake_spawn(actor_obj->actor_id, &wake_sample, -0.1f, 4.0f, 100.0f, scale * (fx_rand_float() * 0.4f + 1.6f), 0.2f, 0, 1.0f);
            }
        }
    }
}

void actor_ai_craft_start_death(AiCraftActor *actor_obj, AiCraftDeathState *state_obj) {

    s32 buf[0x10];
    Vec3f cross;
    f32 scale = 1.0f;
    f32 blast_param;
    AiCraftWakeSample *pose = (AiCraftWakeSample *)F5_PTR_GET(actor_obj->pose, AiCraftVec3f);

    switch (state_obj->craft_kind) {
    case AI_CRAFT_GIAN_SPEEDER:
    case AI_CRAFT_FLASH_SPEEDER:
    case AI_CRAFT_AAT_TANK:
        state_obj->roll_angle = state_obj->smoke_timer = 0.0f;
        vec3_cross(&cross, &pose->dir, &pose->up);
        quat_from_unit_axis_angle(buf, &pose->up, (f32)((s16)(fx_rand_int() % 24) - 0xC) * 10.0f);
        quat_rotate_vector(buf, &cross, &state_obj->tumble_axis);
        scale = 0.5f;
        blast_param = -20.0f;
        pose->vel2.y = blast_param;
        goto spawn_death_explosion;
    case AI_CRAFT_STAP:
        vec3_cross(&state_obj->tumble_axis, &pose->up, &pose->dir);
        pose->vel2.y = -28.0f;
        scale = 1.0f;
    spawn_death_explosion: {
        AiCraftDeathBounds *bounds = (AiCraftDeathBounds *)hob_inst_get_bounds(F5_PTR_GET(actor_obj->model_inst, void));
        cross = *(Vec3f *)&bounds->pos;
        explosion_spawn(&cross, scale * (blast_param = bounds->rad) * 0.01f, 1, 0, -1);
        break;
    }
    case AI_CRAFT_SWAMP_SPEEDER:
        scale = 0.5f;
    case AI_CRAFT_TF_GUNBOAT:
        state_obj->roll_angle = state_obj->smoke_timer = 0.0f;
        vec3_cross(&cross, &pose->dir, &pose->up);
        quat_from_unit_axis_angle(buf, &pose->up, (f32)((s16)(fx_rand_int() % 24) - 0xC) * 10.0f);
        quat_rotate_vector(buf, &cross, &state_obj->tumble_axis);
        explosion_cluster_spawn(pose, scale * 6.0f, 7, 0xC, scale * 0.03f, scale * 0.06f);
        dust_cloud_emitter_spawn(pose, actor_obj->actor_id, scale * 10.0f, scale * 5.0f, 2.0f, 1.0f);
        cross.x = scale;
        cross.z = scale;
        cross.y = scale * 40.0f;
        water_spray_spawn_at_actor(actor_obj->actor_id, &cross);
        break;
    case AI_CRAFT_N1_STARFIGHTER:
    case AI_CRAFT_POLICE_CRUISER:
    case AI_CRAFT_NABOO_BOMBER:
    case AI_CRAFT_SITH_INFILTRATOR_ALT:
        *(s32 *)&state_obj->space_crash_timer = 0;
        if (g_is_indoor_sector_level + g_has_heightmap_terrain != 0) {
            debris_trail_emitter_create(actor_obj->actor_id, pose, 1.2f, 12.0f, 5.0f);
        } else {
            smoke_trail_emitter_spawn(pose, actor_obj->actor_id, 6.0f, 4.0f, 1.0f, 3.0f);
        }
        break;
    }
}

const char k_str_gn1[4] = "gn1";
const char k_str_gn2[4] = "gn2";
const u32 k_ro_player_craft_zero_pad[1] = { 0x00000000U };

static __inline__ s32 ai_craft_is_player(AiCraftPlayerMgr *g, s32 id) {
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

s32 actor_ai_craft_handler(AiCraftActor *actor_obj, u16 msg_id, void *event_data) {

    AiCraftState *state = F5_PTR_GET(actor_obj->state, AiCraftState);

    switch (msg_id) {
    case ACTOR_MSG_PRELOAD:
        model_asset_load_by_name(F5_PTR_GET(k_craft_model_names[((AiCraftEventArg *)event_data)->craft_kind], const char));
        return 0;
    case ACTOR_MSG_INIT: {
        f32 dist_scale;
        AiCraftModelInst *model_inst;
        AiCraftEventArg *spawn_arg = (AiCraftEventArg *)event_data;
        s32 res;

        dist_scale = sound_level_dist_scale_get() * 50.0f;
        state->flyby_dist_sq = dist_scale * dist_scale;
        dist_scale = sound_level_dist_scale_get();
        state->flyby_slot = INVALID_IDX_U8;
        {
            u32 kind = spawn_arg->craft_kind;
            F5_PTR_SET(state->spawn_def, void, spawn_arg);
            state->craft_kind = kind;
            state->flyby_min_rel_spd = dist_scale * 100.0f;
            if (g_is_cutscene_active != 0) {
                model_asset_load_by_name(F5_PTR_GET(k_craft_model_names[kind], const char));
                if (spawn_arg->craft_kind == 0) {
                    if (k_level_default_craft[g_current_level_id] != 1) {
                        spawn_arg->path_speed = 0.6f;
                    } else {
                        spawn_arg->path_speed = 0.35f;
                    }
                }
            }
        }
        model_inst = hob_inst_create(F5_PTR_GET(k_craft_model_names[spawn_arg->craft_kind], const char), 0);
        F5_PTR_SET(actor_obj->model_inst, void, model_inst);
        if (g_has_heightmap_terrain != 0) {
            model_inst->flags |= AI_CRAFT_MODEL_SHADOW_LOD;
        }
        state->model_scale = F5_PTR_GET(((AiCraftModelInst *)F5_PTR_GET(actor_obj->model_inst, void))->model_def, AiCraftModelDef)->model_scale * spawn_arg->scale_x;
        if (spawn_arg->craft_kind == 10) {
            state->model_scale *= 0.3f;
        }
        model_inst = F5_PTR_GET(actor_obj->model_inst, void);
        state->bound_radius = state->model_scale * F5_PTR_GET(model_inst->model_def, AiCraftModelDef)->bound_radius;
        F5_PTR_SET(model_inst->lod_info, AiCraftLodInfo, (AiCraftLodInfo *)spawn_arg->lod_data);
        state->scale_extra = spawn_arg->scale_extra;
        if (g_has_heightmap_terrain != 0 || g_is_indoor_sector_level != 0) {
            model_inst->flags |= AI_CRAFT_MODEL_SHADOW_LOD;
        }
        state->sfx_active = 0;
        hob_inst_get_hardpoint_count(F5_PTR_GET(actor_obj->model_inst, void), k_str_gn1, &state->hp_gn1);
        hob_inst_get_hardpoint_count(F5_PTR_GET(actor_obj->model_inst, void), k_str_gn2, &state->hp_gn2);
        actor_ai_create(&state->ai_ctx, actor_obj, spawn_arg, 0, actor_ai_craft_ai_init, 0);
        switch (spawn_arg->craft_kind) {
        case AI_CRAFT_STAP:
        case AI_CRAFT_TF_GUNBOAT:
        case AI_CRAFT_AAT_TANK:
        case AI_CRAFT_SITH_INFILTRATOR_ALT:
            F5_PTR_GET(state->ai_ctx, AiCraftAiCtx)->flags |= AI_CRAFT_FLAG_ENEMY_LASER;
            break;
        default:
            F5_PTR_GET(state->ai_ctx, AiCraftAiCtx)->flags &= ~AI_CRAFT_FLAG_ENEMY_LASER;
            break;
        }
        {
            state->has_path = (ai_path_init_from_script(F5_PTR_GET(state->ai_ctx, AiCraftAiCtx), spawn_arg) != 0);
            if (g_is_cutscene_active != 0) {
                state->sfx_enabled = (g_current_level_id != LEVEL_ATTRACT_THEED) ? !state->has_path : 0;
            } else {
                state->sfx_enabled = 1;
            }
        }
        actor_ai_update_sector(F5_PTR_GET(state->ai_ctx, AiCraftAiCtx));
        pose_to_mtx34_scaled(F5_PTR_GET(((AiCraftModelInst *)F5_PTR_GET(actor_obj->model_inst, void))->mtx_buf, AiCraftMtxBuf)->mtx34, F5_PTR_GET(actor_obj->pose, AiCraftVec3f), state->model_scale);
        model_apply_lighting(F5_PTR_GET(actor_obj->model_inst, void), state->light_state, F5_PTR_GET(state->ai_ctx, AiCraftAiCtx)->pose, F5_PTR_GET(F5_PTR_GET(state->ai_ctx, AiCraftAiCtx)->spawn_def, AiCraftSpawnDef));
        if (k_ai_craft_shadow_cfgs[spawn_arg->craft_kind].max_height == 0.0f ||
            (g_is_indoor_sector_level != 0 && ((AiCraftModelInst *)F5_PTR_GET(actor_obj->model_inst, void))->sector_id == INVALID_IDX_U16) ||
            (g_is_indoor_sector_level + g_has_heightmap_terrain) == 0) {
            F5_PTR_SET(state->shadow, AiCraftShadow, NULL);
        } else {
            AiCraftShadow *sh = shadow_slot_acquire(
                state->bound_radius * k_ai_craft_shadow_cfgs[spawn_arg->craft_kind].width_mult,
                state->bound_radius * k_ai_craft_shadow_cfgs[spawn_arg->craft_kind].height_mult,
                k_ai_craft_shadow_cfgs[spawn_arg->craft_kind].tex_id & INVALID_IDX_U16, 0, 1);
            F5_PTR_SET(state->shadow, AiCraftShadow, sh);
            if (sh != NULL) {
                sh->max_height = k_ai_craft_shadow_cfgs[spawn_arg->craft_kind].max_height;
                sh->alpha_scale = k_ai_craft_shadow_cfgs[spawn_arg->craft_kind].alpha_scale;
                sh->y_bias = k_ai_craft_shadow_cfgs[spawn_arg->craft_kind].y_bias;
                sh->fade_rate = k_ai_craft_shadow_cfgs[spawn_arg->craft_kind].fade_rate;
            }
        }
        state->visible = 0;
        if (state->craft_kind == 4) {
            state->wake_timer = 0;
        }
        state->wingman_slot = -1;
        wingman_speech_init_slot((WingmanSpeechInit *)&state->wingman_slot, spawn_arg->craft_kind);
        return 1;
    }
    case ACTOR_MSG_FREE:
        flyby_sfx_pool_release(&g_flyby_sfx_pool, state->flyby_slot);
        wingman_speech_release_voice(&state->wingman_slot);
        if (F5_PTR_GET(state->shadow, AiCraftShadow) != NULL) {
            shadow_slot_release(F5_PTR_GET(state->shadow, AiCraftShadow));
        }
        if (state->sfx_active != 0) {
            sndRemoveEmitter(state->sfx_emitter);
        }
        actor_ai_destroy(&state->ai_ctx);
        hob_inst_destroy(F5_PTR_GET(actor_obj->model_inst, void));
        return 1;
    case ACTOR_MSG_UPDATE:
        ai_movement_update(F5_PTR_GET(state->ai_ctx, AiCraftAiCtx), ((AiCraftEventArg *)event_data)->dt);
        if (actor_ai_craft_update_state(state, event_data) == 0 || actor_ai_check_active(F5_PTR_GET(state->ai_ctx, AiCraftAiCtx)) == 0) {
            actor_destroy(actor_obj->actor_id);
        } else {
            actor_ai_craft_update_wake((AiCraftWakeActor *)actor_obj, (AiCraftWakeState *)state, ((AiCraftEventArg *)event_data)->dt);
        }
        return 1;
    case ACTOR_MSG_DRAW: {
        s32 drawn;
        AiCraftShadow *sh;
        if (state->scale_extra <= 0.0f) {
            pose_to_mtx34_scaled(F5_PTR_GET(((AiCraftModelInst *)F5_PTR_GET(actor_obj->model_inst, void))->mtx_buf, AiCraftMtxBuf)->mtx34, F5_PTR_GET(actor_obj->pose, AiCraftVec3f), state->model_scale);
            drawn = hob_inst_submit_visible(event_data, F5_PTR_GET(actor_obj->model_inst, void), 0, state->bound_radius, 3);
        } else {
            drawn = hob_inst_submit_scaled_visible(event_data, F5_PTR_GET(actor_obj->model_inst, void), F5_PTR_GET(actor_obj->pose, AiCraftVec3f), state->model_scale, state->model_scale + state->scale_extra, 3);
        }
        state->visible = drawn;
        sh = F5_PTR_GET(state->shadow, AiCraftShadow);
        if (sh != NULL && (drawn != 0 || g_is_indoor_sector_level == 0)) {
            AiCraftModelInst *model_inst = F5_PTR_GET(actor_obj->model_inst, void);
            AiCraftVec3f *pos = F5_PTR_GET(actor_obj->pose, AiCraftVec3f);
            if (model_inst->flags & AI_CRAFT_MODEL_SHADOW_LOD) {
                AiCraftVec3f *cam = F5_PTR_GET(((AiCraftEventArg *)event_data)->cam_pos, AiCraftVec3f);
                f32 dx = pos->x - cam->x;
                f32 dy = pos->y - cam->y;
                f32 dz = pos->z - cam->z;
                if (dx * dx + dy * dy + dz * dz < F5_PTR_GET(model_inst->lod_info, AiCraftLodInfo)->shadow_max_dist_sq) {
                    shadow_slot_submit(event_data, pos, sh, model_inst->sector_id);
                }
            } else {
                shadow_slot_submit(event_data, pos, sh, model_inst->sector_id);
            }
        }
        if (drawn != 0) {
            u8 saved = F5_PTR_GET(F5_PTR_GET(state->ai_ctx, AiCraftAiCtx)->spawn_def, AiCraftSpawnDef)->color_a;
            model_update_dynamic_lighting(F5_PTR_GET(actor_obj->model_inst, void), 0);
            F5_PTR_GET(F5_PTR_GET(state->ai_ctx, AiCraftAiCtx)->spawn_def, AiCraftSpawnDef)->color_a = saved;
        }
        return 1;
    }
    case ACTOR_MSG_DAMAGE: {
        AiCraftDamageMsg *msg = (AiCraftDamageMsg *)event_data;
        if (g_is_indoor_sector_level == 0 || ((AiCraftModelInst *)F5_PTR_GET(actor_obj->model_inst, void))->sector_id != INVALID_IDX_U16) {
            weapon_hit_fx_spawn(event_data, 0);
            if (state->combat_state == 1) {
                if (ai_apply_damage(F5_PTR_GET(state->ai_ctx, AiCraftAiCtx), event_data) != 0) {
                    state->combat_state = 2;
                    state->death_timer = 5.0f;
                    ai_movement_stop(F5_PTR_GET(state->ai_ctx, AiCraftAiCtx));
                    sound_play_3d_weapon_sfx(F5_PTR_GET(state->ai_ctx, AiCraftAiCtx)->pose, 0x85);
                    actor_ai_craft_start_death(actor_obj, (AiCraftDeathState *)state);
                } else if (state->wingman_slot != -1) {
                    u16 t = msg->weapon_type;
                    if (t < 0xE && t != 6) {
                        if (ai_craft_is_player(&g_player_craft_mgr, msg->attacker_id)) {
                            if (ai_get_hp_percent(F5_PTR_GET(state->ai_ctx, AiCraftAiCtx)) < 50.0f) {
                                state->hit_warned = 1;
                                if (state->hit_reported == 0) {
                                    g_wingman_hit_alert_timer += 3.75f;
                                }
                            }
                            wingman_speech_on_friendly_fire((WingmanSpeechSlot *)&state->wingman_slot);
                        }
                    }
                }
            }
        }
        return 1;
    }
    default:
        return 1;
    }
}

s32 actor_ai_craft_fire_laser(AiCraftFireActor *actor_obj) {

    s32 out_hardpoint[0x10];
    f32 proj_params[0x10];
    s32 hp_idx;
    f32 hit_dist;
    AiCraftFireState *fire_state = F5_PTR_GET(actor_obj->state, AiCraftFireState);
    f32 proj_speed;
    f32 lead_factor;

    if (g_is_indoor_sector_level != 0) {
        s32 kind;
        proj_params[0] = proj_params[1] = 0.35f;
        proj_params[2] = 20.0f;
        kind = fire_state->craft_kind;
        proj_speed = 140.0f;
        if (kind == 3 || kind == 5 || kind == 6 || kind == 10) {
            proj_speed = 660.0f;
        } else if (kind == 4) {
            proj_speed = 444.0f;
        }
    } else if (g_has_heightmap_terrain != 0) {
        s32 kind;
        proj_params[0] = proj_params[1] = 0.5f;
        proj_params[2] = 40.0f;
        kind = fire_state->craft_kind;
        proj_speed = 260.0f;
        if (kind == 3 || kind == 5 || kind == 6 || kind == 10) {
            proj_params[2] = 80.0f;
            proj_speed = 660.0f;
        } else if (kind == 4) {
            proj_speed = 450.0f;
        }
    } else {
        s32 kind;
        proj_params[0] = proj_params[1] = 0.5f;
        proj_params[2] = 40.0f;
        kind = fire_state->craft_kind;
        proj_speed = 500.0f;
        if (kind == 3 || kind == 5 || kind == 6 || kind == 10) {
            proj_params[2] = 80.0f;
            proj_speed = 1300.0f;
        }
    }

    hp_idx = fire_state->barrel_hps[fire_state->shot_idx & 1];
    if (hp_idx >= 0 || (hp_idx = fire_state->barrel_hps[0]) >= 0) {
        hob_inst_get_hardpoint_indexed(F5_PTR_GET(actor_obj->model_inst, void), 0, 0, &hp_idx, out_hardpoint, 0, 0);
    } else {
        c_memcpy(out_hardpoint, F5_PTR_GET(actor_obj->pose, void), 0x30);
    }

    lead_factor = F5_PTR_GET(F5_PTR_GET(fire_state->ai_ctx, AiCraftFireAiCtx)->spawn_def, AiCraftFireSpawnDef)->lead_factor;
    if (lead_factor > 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(fire_state->ai_ctx, AiCraftFireAiCtx), out_hardpoint, proj_speed, lead_factor);
    }
    ai_apply_aim_spread(F5_PTR_GET(fire_state->ai_ctx, AiCraftFireAiCtx), out_hardpoint, 0);
    if (ai_check_line_of_fire(F5_PTR_GET(fire_state->ai_ctx, AiCraftFireAiCtx), out_hardpoint, 0, &hit_dist) != 0) {
        ai_fire_projectile(F5_PTR_GET(fire_state->ai_ctx, AiCraftFireAiCtx), (F5_PTR_GET(fire_state->ai_ctx, AiCraftFireAiCtx)->flags & AI_CRAFT_FLAG_ENEMY_LASER) ? PROJ_LASER_ENEMY_1 : PROJ_LASER_ENEMY_0, out_hardpoint, proj_params, 1, proj_speed, hit_dist);
        sound_play_3d_weapon_sfx(F5_PTR_GET(fire_state->ai_ctx, AiCraftFireAiCtx)->pose, k_ai_craft_fire_sfx_ids[fire_state->craft_kind]);
    }
    return 0;
}

s32 actor_ai_craft_update_death(AiCraftDeathActor *actor_obj, AiCraftDeathState *state_obj, f32 delta_time) {

    AiCraftDeathPose impact_pose;
    AiCraftDeathVec3f arc_origin;
    AiCraftDeathVec3f arc_axis_u;
    AiCraftDeathVec3f arc_axis_v;
    AiCraftDeathVec3f bounds_pos;
    AiCraftDeathVec3f cross;
    Quat roll_quat;
    Quat pitch_quat;
    Quat rot_quat;
    AiCraftDeathPose *pose = F5_PTR_GET(actor_obj->pose, AiCraftDeathPose);
    f32 scale;

    switch (state_obj->craft_kind) {
    case AI_CRAFT_TF_GUNBOAT:
    case AI_CRAFT_SWAMP_SPEEDER: {
        f32 d;
        f32 gy;
        if (state_obj->roll_angle < 30.0f) {
            f32 step = delta_time * 10.0f;
            state_obj->roll_angle += step;
            pose_rotate_axis_angle(pose, &state_obj->tumble_axis, step, 0);
            state_obj->smoke_timer -= delta_time;
            if (state_obj->smoke_timer <= 0.0f) {
                f32 r1;
                f32 r2;
                state_obj->smoke_timer = 1.0f / 30.0f;
                spark_arc_spawn_between(actor_obj->actor_id, &arc_origin, &arc_axis_u, &arc_axis_v, 0.8f);
                r1 = fx_rand_float();
                r2 = fx_rand_float();
                arc_origin.x = (arc_origin.x + r1 * arc_axis_u.x) + r2 * arc_axis_v.x;
                arc_origin.y = (arc_origin.y + r1 * arc_axis_u.y) + r2 * arc_axis_v.y;
                arc_origin.z = (arc_origin.z + r1 * arc_axis_u.z) + r2 * arc_axis_v.z;
                smoke_puff_spawn_at_pos(&arc_origin);
            }
        }
        d = delta_time * 40.0f;
        {
            f32 a = fabsf(pose->vel.x) - d;
            if (a < 0.0f) {
                a = 0.0f;
            }
            pose->vel.x = (pose->vel.x < 0.0f) ? -a : a;
            a = fabsf(pose->vel.z) - d;
            if (a < 0.0f) {
                a = 0.0f;
            }
            pose->vel.z = (pose->vel.z < 0.0f) ? -a : a;
        }
        pose->vel.y += delta_time;
        actor_integrate_vel(actor_obj, delta_time);
        gy = ground_follow_height_default(actor_obj, 0);
        if (gy <= pose->pos.y) {
            pose->pos.y = gy;
            return 1;
        }
        return 0;
    }
    case AI_CRAFT_GIAN_SPEEDER:
    case AI_CRAFT_FLASH_SPEEDER:
    case AI_CRAFT_AAT_TANK:
        scale = 0.5f;
        goto common_fall;
    case AI_CRAFT_STAP:
        scale = 1.0f;
    common_fall: {
        f32 d;
        f32 gy;
        pose_rotate_axis_angle(pose, &state_obj->tumble_axis, delta_time * 200.0f, 0);
        d = delta_time * 40.0f;
        {
            f32 a = fabsf(pose->vel.x) - d;
            if (a < 0.0f) {
                a = 0.0f;
            }
            pose->vel.x = (pose->vel.x < 0.0f) ? -a : a;
            a = fabsf(pose->vel.z) - d;
            if (a < 0.0f) {
                a = 0.0f;
            }
            pose->vel.z = (pose->vel.z < 0.0f) ? -a : a;
        }
        pose->vel.y += d;
        actor_integrate_vel(actor_obj, delta_time);
        gy = ground_follow_height_default(actor_obj, 0);
        if (gy <= pose->pos.y) {
            AiCraftDeathBounds *b;
            f32 rad;
            f32 r4;
            pose->pos.y = gy;
            impact_pose = *pose;
            actor_local_to_world_pos(actor_obj->actor_id, &impact_pose.vel, 0);
            impact_pose.vel.x *= 1.1f;
            impact_pose.vel.y *= 1.1f;
            impact_pose.vel.z *= 1.1f;
            shockwave_spawn_raw(0x8002, &impact_pose, 0, 0.3f, 0.7f, 1.0f);
            b = hob_inst_get_bounds(F5_PTR_GET(actor_obj->model_inst, void));
            bounds_pos = b->pos;
            rad = b->rad * scale;
            r4 = rad * 0.4f;
            explosion_cluster_spawn(&bounds_pos, r4, 5, 8, rad * 0.005f, rad * 0.007f);
            debris_chunks_spawn_random(&bounds_pos, r4, 5, 8, 5.0f, 0.5f, 1.0f, 0.8f, 1.0f, 1.0f, 14.0f, 4.0f, 5, 0x28, 0xFFFF);
            return 1;
        }
        return 0;
    }
    case AI_CRAFT_N1_STARFIGHTER:
    case AI_CRAFT_POLICE_CRUISER:
    case AI_CRAFT_NABOO_BOMBER:
    case AI_CRAFT_SITH_INFILTRATOR_ALT:
        vec3_cross(&cross, &pose->dir, &pose->up);
        quat_from_unit_axis_angle(&roll_quat, &pose->dir, delta_time * 40.0f);
        quat_from_unit_axis_angle(&pitch_quat, &cross, delta_time * 10.0f);
        quat_multiply(&pitch_quat, &roll_quat, &rot_quat);
        pose_rotate_by_quat(pose, &rot_quat, 0);
        pose->vel.y += delta_time * 30.0f;
        actor_integrate_vel(actor_obj, delta_time);
        if (g_is_indoor_sector_level + g_has_heightmap_terrain != 0) {
            s32 hit = 0;
            f32 gy = ground_follow_height_default(actor_obj, 0);
            if (gy <= pose->pos.y) {
                pose->pos.y = gy;
                hit = 1;
            }
            if (hit != 0) {
                if (g_has_heightmap_terrain != 0) {
                    shockwave_spawn(0x8002, pose, 0, 0, 5.0f, 8.0f, 1.0f, 0.6f);
                    shadow_spawn_scorch_decal(pose->pos.x, pose->pos.z, 5.0f, 10.0f, 3, 0.5f);
                    debris_chunks_spawn_random(pose, 6.0f, 0xA, 0x10, 5.0f, 1.0f, 2.0f, 1.0f, 1.0f, 1.0f, 14.0f, 6.0f, 5, 0x28, 0xFFFF);
                    explosion_cluster_spawn(pose, 5.0f, 4, 8, 0.1f, 0.15f);
                }
                return 1;
            }
            return 0;
        }
        state_obj->space_crash_timer += delta_time;
        if (state_obj->space_crash_timer > 5.0f) {
            explosion_spawn(pose, 0.1f, 1, 0, -1);
            shockwave_spawn(0x8002, pose, 0, 0, 5.0f, 8.0f, 1.0f, 0.6f);
            return 1;
        }
        return 0;
    default:
        return 0;
    }
}

s32 actor_ai_craft_update_state(AiCraftState *state_obj, f32 *event_data) {
    s32 scratch_a[0x10];
    s32 scratch_b[0x10];
    s32 disabled = 0;
    AiCraftAiCtx *ai_ctx = F5_PTR_GET(state_obj->ai_ctx, AiCraftAiCtx);

    if (disabled) {
        typedef void (*AiCraftDeadStubFn)(s32, s32, void *, void *, s32, s32, s32);
        ((AiCraftDeadStubFn)0)(0, 0, scratch_a, scratch_b, 0, 0, 0);
    }

    switch (state_obj->combat_state) {
    case AI_CRAFT_STATE_COMBAT:
        if (g_is_indoor_sector_level == 0 || ((AiCraftModelInst *)F5_PTR_GET(((AiCraftActor *)actor_get_entry(ai_ctx->actor_id))->model_inst, void))->sector_id != INVALID_IDX_U16) {
            ai_acquire_target(F5_PTR_GET(state_obj->ai_ctx, AiCraftAiCtx), 5, 0, *event_data);
            if (ai_is_target_in_alt_cone(F5_PTR_GET(state_obj->ai_ctx, AiCraftAiCtx), 0) != 0) {
                ai_update_weapon(F5_PTR_GET(state_obj->ai_ctx, AiCraftAiCtx), *event_data, 0, 0);
            }
        }
        break;
    case AI_CRAFT_STATE_DYING:
        return actor_ai_craft_update_death(actor_get_entry(ai_ctx->actor_id), (AiCraftDeathState *)state_obj, *event_data) == 0;
    }

    if (g_is_cutscene_active == 0) {
        if (state_obj->has_path != 0) {
            actor_ai_craft_update_sfx((AiCraftSfxState *)state_obj, (AiCraftSfxPose *)F5_PTR_GET(state_obj->ai_ctx, AiCraftAiCtx)->pose, (AiCraftSfxEvent *)event_data);
        }
    } else if (state_obj->has_path != 0) {
        if (state_obj->sfx_enabled != 0) {
            if (vec3_length(&F5_PTR_GET(state_obj->ai_ctx, AiCraftAiCtx)->vel) > 0.05f) {
                actor_ai_craft_update_sfx((AiCraftSfxState *)state_obj, (AiCraftSfxPose *)F5_PTR_GET(state_obj->ai_ctx, AiCraftAiCtx)->pose, (AiCraftSfxEvent *)event_data);
            } else if (state_obj->sfx_active != 0) {
                sndRemoveEmitter(state_obj->sfx_emitter);
                state_obj->sfx_active = 0;
                state_obj->sfx_enabled = 0;
            }
        } else if (g_current_level_id != LEVEL_ATTRACT_THEED) {
            if (vec3_length(&F5_PTR_GET(state_obj->ai_ctx, AiCraftAiCtx)->vel) > 0.05f) {
                state_obj->sfx_enabled = 1;
            }
        }
    }
    return 1;
}

static __inline__ void vec_sub(AiCraftSfxVec3f *dst, AiCraftSfxVec3f *a, AiCraftSfxVec3f *b) {
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

void actor_ai_craft_update_sfx(AiCraftSfxState *sfx_state, AiCraftSfxPose *pose, AiCraftSfxEvent *event_data) {

    AiCraftSfxVec3f rel_vel;
    AiCraftSfxPose *listener_pose = F5_PTR_GET(event_data->listener_pose, AiCraftSfxPose);
    AiCraftSfxVec3f *actor_pos = &pose->pos;
    f32 dist_sq;
    f32 delta;
    AiCraftSfxEntry *sfx_entry;
    f32 rad;
    f32 rad_sq;
    dist_sq = actor_pos->x - listener_pose->pos.x;
    dist_sq *= dist_sq;
    delta = actor_pos->y - listener_pose->pos.y;
    dist_sq += delta * delta;
    delta = actor_pos->z - listener_pose->pos.z;
    dist_sq += delta * delta;
    sfx_entry = &k_sfx_ai_craft_engine;
    rad = sfx_entry->max_dist * sound_level_dist_scale_get();
    rad_sq = rad * rad;

    if (sfx_state->sfx_active != 0) {
        if (dist_sq > rad_sq + 50.0f) {
            sfx_state->sfx_active = 0;
            sndRemoveEmitter(sfx_state->sfx_emitter);
            return;
        }
        sound_emitter_update_actor(sfx_state->sfx_emitter, pose, &pose->vel, k_ai_craft_engine_sfx_ids[sfx_state->craft_kind]);
    } else if (dist_sq < rad_sq) {
        sfx_state->sfx_active = 1;
        sound_emitter_start_actor(sfx_state->sfx_emitter, pose, &pose->vel, k_ai_craft_engine_sfx_ids[sfx_state->craft_kind]);
    }

    if (sfx_state->craft_kind == 5 || sfx_state->craft_kind == 3) {
        if (dist_sq <= sfx_state->flyby_dist_sq) {
            if (sfx_state->flyby_slot == INVALID_IDX_U8) {
                if (sfx_state->sfx_active != 0) {
                    vec_sub(&rel_vel, &F5_PTR_GET(event_data->listener_pose, AiCraftSfxPose)->vel, &pose->vel);
                    if (vec3_length_overlay(&rel_vel) >= sfx_state->flyby_min_rel_spd) {
                        sfx_state->flyby_slot = flyby_sfx_pool_acquire(&g_flyby_sfx_pool, pose, ((fx_rand_int() & 7) == 0) ? 0x5A : 0x5B);
                    }
                    return;
                }
            } else if (sfx_state->sfx_active != 0) {
                flyby_sfx_pool_update(&g_flyby_sfx_pool, sfx_state->flyby_slot, pose);
                return;
            }
        }
        flyby_sfx_pool_release(&g_flyby_sfx_pool, sfx_state->flyby_slot);
        sfx_state->flyby_slot = INVALID_IDX_U8;
    }
}

s32 wingman_speech_assign_voice(s32 craft_kind) {
    if (g_is_cutscene_active != 0) {
        return -1;
    }

    switch (g_current_level_id) {
        case LEVEL_ESCAPE_FROM_THEED:
        case LEVEL_NEMOIDIAN_PLUNDER:
        case LEVEL_NABOO_BAYOU:
            g_wingman_voice_ref_counts.counts[0]++;
            return 0;
        case LEVEL_SMUGGLER_ALLIANCE:
            if (craft_kind == WINGMAN_CRAFT_MISSION_OBJ) {
                g_wingman_voice_ref_counts.counts[3]++;
                return 3;
            }
            return -1;
        case LEVEL_HUTTS_RETREAT:
            if (craft_kind == WINGMAN_CRAFT_MISSION_OBJ) {
                g_wingman_voice_ref_counts.counts[3]++;
                return 3;
            }
            if (craft_kind == AI_CRAFT_FLASH_SPEEDER) {
                g_wingman_voice_ref_counts.counts[1]++;
                return 1;
            }
            if (craft_kind == WINGMAN_CRAFT_DROID_FIGHTER) {
                g_wingman_voice_ref_counts.counts[2]++;
                return 2;
            }
            if (g_wingman_voice_ref_counts.counts[1] == 0) {
                g_wingman_voice_ref_counts.counts[1]++;
                return 1;
            }
            g_wingman_voice_ref_counts.counts[0]++;
            return 0;
        case LEVEL_SANCTUARY:
            g_wingman_voice_ref_counts.counts[2]++;
            return 2;
        case LEVEL_DISRUPTION_OF_COMM_4:
        case LEVEL_GLACIAL_GRAVE:
        case LEVEL_BORVO_THE_HUTT:
        case LEVEL_LIBERATION_OF_CAMP_4:
            if (craft_kind == WINGMAN_CRAFT_DROID_FIGHTER) {
                g_wingman_voice_ref_counts.counts[2]++;
                return 2;
            }
            if (g_wingman_voice_ref_counts.counts[0] == 0) {
                g_wingman_voice_ref_counts.counts[0]++;
                return 0;
            }
            if (g_wingman_voice_ref_counts.counts[3] == 0) {
                g_wingman_voice_ref_counts.counts[3]++;
                return 3;
            }
            g_wingman_voice_ref_counts.counts[4]++;
            return 4;
        case LEVEL_SEARCH_FOR_KAEL:
            if (craft_kind == 3) {
                g_wingman_voice_ref_counts.counts[1]++;
                return 1;
            }
            g_wingman_voice_ref_counts.counts[4]++;
            return 4;
        case LEVEL_DROID_CONTROL_SHIP:
            g_wingman_voice_ref_counts.counts[4]++;
            return 4;
        case LEVEL_PANAKAS_DIVERSION:
            if (craft_kind == 1) {
                g_wingman_voice_ref_counts.counts[5]++;
                return 5;
            }
            g_wingman_voice_ref_counts.counts[4]++;
            return 4;
        case LEVEL_BATTLE_FOR_NABOO_THEED:
            if (craft_kind == 1 && g_wingman_voice_ref_counts.counts[2] == 0) {
                g_wingman_voice_ref_counts.counts[2]++;
                return 2;
            }
            g_wingman_voice_ref_counts.counts[4]++;
            return 4;
        default:
            return -1;
    }
}

void wingman_speech_on_friendly_fire(WingmanSpeechSlot *slot) {

    s8 voice_id;
    s32 count;
    u32 idx;
    u32 tries;
    u8 mask;

    if (g_is_cutscene_active == 0 && (voice_id = slot->voice_id) != -1 && !(g_wingman_hit_alert_timer < 15.0f)) {
        count = ((s32 *)k_wingman_voice_line_counts)[voice_id];
        idx = fx_rand_int() % (u32)count;
        if (slot->hit_reported == 0 && slot->hit_warned != 0) {
            if (slot->avail_mask == 0) {
                slot->avail_mask |= 1 << idx;
                slot->hit_reported = 1;
            }
        }
        if (slot->avail_mask != 0) {
            mask = slot->avail_mask;
            tries = 0;
            while (((s32)mask >> idx ^ 1) & 1) {
                idx++;
                if (idx >= (u32)count) {
                    idx = 0;
                }
                tries++;
                if (tries >= (u32)count) {
                    return;
                }
            }
            speech_queue_back(F5_PTR_GET(k_wingman_voice_line_tables[slot->voice_id], s32)[idx] - 1, 0x73, 0.0f, 1);
            g_wingman_hit_alert_timer = 0.0f;
            slot->avail_mask &= ~(1 << idx);
        }
    }
}

void actor_ai_craft_ai_init(AiCraftActor *ai_state) {
    AiCraftAiCtx *ai_ctx = (AiCraftAiCtx *)ai_state->ai_ctx;
    AiCraftState *craft_state;

    ai_ctx->flags |= AI_CRAFT_FLAG_ALERTABLE;
    craft_state = F5_PTR_GET(ai_state->state, AiCraftState);
    ai_weapon_init_from_script(ai_ctx, &actor_ai_craft_fire_laser, 0, 400.0f, 450.0f, 0);
    switch (ai_get_faction((void *)ai_state->ai_ctx)) {
    case AI_FACTION_ALLY:
        actor_list_add(g_entity_type_lists.list_ally_a, ai_state);
        actor_list_add(g_entity_type_lists.list_ally_b, ai_state);
        break;
    case AI_FACTION_ENEMY:
        actor_list_add(g_entity_type_lists.list_enemy_a, ai_state);
        actor_list_add(g_entity_type_lists.list_enemy_b, ai_state);
        break;
    default:
        actor_list_add(g_entity_type_lists.list_ally_a, ai_state);
        actor_list_add(g_entity_type_lists.list_neutral_b, ai_state);
        break;
    }
    actor_list_add(g_entity_type_lists.list_collidable, ai_state);
    craft_state->combat_state = 1;
}

void wingman_speech_reset(void) {
    g_wingman_hit_alert_timer = 15.0f;
    mem_zero_dcache(g_wingman_voice_ref_counts.base, 6);
}

void wingman_speech_tick_timer(f32 dt) {
    g_wingman_hit_alert_timer += dt;
}

void wingman_speech_release_voice(s8 *voice_slot) {
    s8 idx;
    u8 *ref_count;

    idx = *voice_slot;
    if (idx != -1) {
        ref_count = &(&g_wingman_voice_ref_counts.first)[idx];
        *ref_count -= 1;
    }
}

void wingman_speech_init_slot(WingmanSpeechInit *init, s32 craft_kind) {

    init->voice_id = wingman_speech_assign_voice(craft_kind);
    if (init->voice_id != -1) {
        u32 i;
        init->avail_mask = 0;
        for (i = 0; i < ((u32 *)k_wingman_voice_line_counts)[init->voice_id]; i++) {
            init->avail_mask |= 1 << i;
        }
        init->reserved_4 = 0;
        init->hit_warned = 0;
        init->hit_reported = 0;
    }
}
