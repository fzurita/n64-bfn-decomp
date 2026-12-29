/* Merged Pure-C TU: overlay/actors/actor_mission_obj (7 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "f5_shared_types.h"
#include "ovl_types.h"

typedef enum MissionObjSpecialKind {
    MISSION_SPECIAL_CONVOY_WHEEL   = 1,
    MISSION_SPECIAL_COMSAT_MAIN    = 2,
    MISSION_SPECIAL_CONTROL_SPHERE = 3,
    MISSION_SPECIAL_TRACTOR_BEAM   = 4,
    MISSION_SPECIAL_MINISAT_ROT    = 5,
    MISSION_SPECIAL_MINISAT_BASE   = 6
} MissionObjSpecialKind;

typedef enum MissionObjSoundClass {
    MISSION_SND_CLASS_SMALL_CRAFT = 1,
    MISSION_SND_CLASS_WATERCRAFT  = 3,
    MISSION_SND_CLASS_CAPITAL     = 5,
    MISSION_SND_CLASS_HOVER_RING  = 6,
    MISSION_SND_CLASS_NO_SHADOW   = 10
} MissionObjSoundClass;

enum {
    MISSION_DMG_COLLISION      = 0x0E,
    MISSION_SCRIPT_REF_VAR     = 3,
    MISSION_SCRIPT_VAR_IDX_MASK = 0x7F,
    MISSION_WINGMAN_CRAFT_ID   = 0x2A,
    MISSION_MODEL_FLAG_SHADOW_LOD = 0x08,
    MISSION_MODEL_FLAG_ANIMATED   = 0x40,
    MISSION_AI_FLAG_ALERTABLE     = 0x10,
    MISSION_AI_FLAG_ENEMY_LASER   = 0x20
};

typedef enum MissionObjMode {
    MISSION_MODE_ACTIVE         = 1,
    MISSION_MODE_FALLING_CRASH  = 2,
    MISSION_MODE_WATER_TUMBLE   = 3,
    MISSION_MODE_HOVER_IDLE     = 4,
    MISSION_MODE_SHIELDED_PROP  = 5,
    MISSION_MODE_CAPITAL_DEATH  = 6,
    MISSION_MODE_DELAYED_POP    = 7,
    MISSION_MODE_COMSAT_DESTROY = 8,
    MISSION_MODE_MINISAT_SINK   = 9,
    MISSION_MODE_MINISAT_SPIN   = 10
} MissionObjMode;

typedef enum TractorBeamStage {
    TRACTOR_BEAM_STAGE_FULL = 0,
    TRACTOR_BEAM_STAGE_75   = 1,
    TRACTOR_BEAM_STAGE_50   = 2,
    TRACTOR_BEAM_STAGE_OFF  = 3
} TractorBeamStage;

typedef enum CapitalDeathStep {
    CAPITAL_DEATH_STEP_FINISH     = 0x5C,
    CAPITAL_DEATH_STEP_RING_WAVE  = 0x60,
    CAPITAL_DEATH_STEP_SHOCK_WAVE = 0x64
} CapitalDeathStep;

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f dir;
    /* 0x18 */ Vec3f up;
    /* 0x24 */ Vec3f vel;
} MissionPose;

typedef struct {
    /* 0x00 */ MissionPose pose;
    /* 0x30 */ u8 pad30[0x10];
} PhysPad;

typedef struct {
    /* 0x00 */ ColorRGBA c;
    /* 0x04 */ u8 pad04[0x3C];
} ColorRGBAPad;

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ f32 rad2;
} MissionSphere;

typedef struct {
    /* 0x00 */ s32 ids[8];
    /* 0x20 */ Vec3f pts[8];
    /* 0x80 */ Vec3f dir;
    /* 0x8C */ f32 timer;
    /* 0x90 */ f32 angle;
} MissionSphereData;

typedef struct {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ u8 mtx[0x30];
} MissionWheelNode;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(PhysPad) pose;
    /* 0x04 */ s32 actor_id;
    /* 0x08 */ ColorRGBA color;
    /* 0x0C */ f32 size_min;
    /* 0x10 */ f32 speed_max;
    /* 0x14 */ f32 alpha_scale;
    /* 0x18 */ f32 life_min;
    /* 0x1C */ f32 life_max;
    /* 0x20 */ s32 count;
    /* 0x24 */ f32 spread_x;
    /* 0x28 */ f32 spread_y;
    /* 0x2C */ f32 spread_z;
    /* 0x30 */ f32 gravity;
    /* 0x34 */ u8 pad34[0x0C];
} ParticleParams;

typedef struct {
    /* 0x00 */ f32 life;
    /* 0x04 */ s32 pos_x;
    /* 0x08 */ s32 pos_y;
    /* 0x0C */ s32 pos_z;
    /* 0x10 */ s32 vel_x;
    /* 0x14 */ f32 vel_y;
    /* 0x18 */ s32 vel_z;
    /* 0x1C */ s32 acc_x;
    /* 0x20 */ s32 acc_y;
    /* 0x24 */ s32 acc_z;
    /* 0x28 */ f32 drag_xz;
    /* 0x2C */ f32 drag_y;
    /* 0x30 */ s32 rot_x;
    /* 0x34 */ s32 rot_y;
    /* 0x38 */ f32 fade_in;
    /* 0x3C */ s16 flag_3c;
    /* 0x3E */ s16 flag_3e;
    /* 0x40 */ f32 scale_start;
    /* 0x44 */ s32 scale_v0;
    /* 0x48 */ s32 scale_v1;
    /* 0x4C */ f32 scale_end;
    /* 0x50 */ s32 alpha_start;
    /* 0x54 */ f32 alpha_mid;
    /* 0x58 */ f32 alpha_end;
    /* 0x5C */ s32 color_idx;
    /* 0x60 */ s32 reserved_60;
    /* 0x64 */ s32 tex_ptr;
    /* 0x68 */ s32 pal_ptr;
    /* 0x6C */ s8 tex_frames;
    /* 0x6D */ s8 pal_size;
    /* 0x70 */ f32 size_min;
    /* 0x74 */ f32 size_max;
    /* 0x78 */ s16 blend_mode;
    /* 0x7C */ s32 flags;
    /* 0x80 */ s16 count;
} SmokePuffParams;

typedef struct {
    /* 0x00 */ u8 pad00[0x3C];
    /* 0x3C */ f32 model_scale;
    /* 0x40 */ u8 pad40[0x10];
    /* 0x50 */ f32 bound_radius;
    /* 0x54 */ u8 pad54[0x10];
    /* 0x64 */ s32 coll_boxes;
} ModelRes;

typedef struct {
    /* 0x00 */ u8 pad00[0x04];
    /* 0x04 */ u8 world_mtx[0x30];
} MissionMtxBuf;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(ModelRes) model_def;
    /* 0x04 */ F5_PTR_CELL(void) lod_info;
    /* 0x08 */ u16 flags;
    /* 0x0A */ u8 has_shadow;
    /* 0x0B */ u8 pad0B[0x03];
    /* 0x0E */ u16 sector_id;
    /* 0x10 */ u8 pad10[0x0C];
    /* 0x1C */ F5_PTR_CELL(MissionMtxBuf) mtx_buf;
} MissionModelInst;

typedef struct {
    /* 0x00 */ u16 start_frame;
    /* 0x02 */ u16 end_frame;
    /* 0x04 */ s16 loop_flag;
    /* 0x06 */ u8 pad06[0x0A];
} AnimEntry;

typedef struct {
    /* 0x00 */ u8 pad00[0x24];
    /* 0x24 */ f32 max_height;
} ShadowObj;

typedef struct {
    /* 0x000 */ u16 obj_type;
    /* 0x002 */ u8 pad02[0x02];
    /* 0x004 */ s32 attacker_id;
    /* 0x008 */ u16 weapon_type;
    /* 0x00A */ u8 pad0A[0x12];
    /* 0x01C */ s32 hit_sfx;
    /* 0x020 */ u8 pad20[0x08];
    /* 0x028 */ f32 scale;
    /* 0x02C */ u8 pad2C[0x20];
    /* 0x04C */ F5_PTR_CELL(char) model_name;
    /* 0x050 */ u8 lod_data[0x1C];
    /* 0x06C */ s32 script_var_tag;
    /* 0x070 */ u8 pad70[0x10];
    /* 0x080 */ union {
        s32 sound_offset;
        f32 scale_extra;
    } extra_cfg;
    /* 0x084 */ union {
        s32 sound_idx;
        s32 initial_clip;
    } variant_cfg;
    /* 0x088 */ u8 pad88[0x02];
    /* 0x08A */ u16 clip_start;
    /* 0x08C */ u8 pad8C[0x02];
    /* 0x08E */ u16 clip_end;
    /* 0x090 */ f32 anim_fps;
    /* 0x094 */ f32 anim_ref_speed;
    /* 0x098 */ u8 pad98[0x4C];
    /* 0x0E4 */ f32 lead_factor;
    /* 0x0E8 */ u8 padE8[0x04];
    /* 0x0EC */ f32 homing_str;
    /* 0x0F0 */ f32 turn_rate;
    /* 0x0F4 */ u8 padF4[0x16C];
    /* 0x260 */ f32 dt;
} MissionEventArg;

typedef struct {
    /* 0x000 */ u8 pad00[8];
    /* 0x008 */ u32 flags;
    /* 0x00C */ u8 pad0C[0x220];
    /* 0x22C */ s32 ent_id;
    /* 0x230 */ F5_PTR_CELL(MissionEventArg) spawn_def;
    /* 0x234 */ MissionPose pose;
} MissionAiCtx;

typedef struct {
    /* 0x000 */ union {
        F5_PTR_CELL(MissionEventArg) p;
        F5_PTR_CELL(char) c;
        u16 u;
    } spawn_def;
    /* 0x004 */ F5_PTR_CELL(MissionAiCtx) ai_ctx;
    /* 0x008 */ u8 sfx_emitter[0x44];
    /* 0x04C */ u8 sfx_active;
    /* 0x04D */ u8 pad4D;
    /* 0x04E */ u8 mode;
    /* 0x04F */ u8 is_animated;
    /* 0x050 */ u8 has_path;
    /* 0x051 */ u8 is_shielded;
    /* 0x052 */ s16 special_kind;
    /* 0x054 */ s32 sound_idx;
    /* 0x058 */ u8 visible;
    /* 0x05C */ f32 bound_radius;
    /* 0x060 */ f32 model_scale;
    /* 0x064 */ f32 scale_extra;
    /* 0x068 */ f32 death_timer;
    /* 0x06C */ u8 anim_player[0x18];
    /* 0x084 */ f32 anim_fps;
    /* 0x088 */ u8 pad88[0x14];
    /* 0x09C */ AnimEntry anim_clips[5];
    /* 0x0EC */ s32 light_state;
    /* 0x0F0 */ F5_PTR_CELL(ShadowObj) shadow;
    /* 0x0F4 */ s8 wingman_slot;
    /* 0x0F5 */ u8 padF5[0x07];
    /* 0x0FC */ s32 hit_warned;
    /* 0x100 */ s32 hit_reported;
    /* 0x104 */ union {
        struct {
            union {
                f32 f;
                F5_PTR_CELL(MissionSphereData) shield;
                F5_PTR_CELL(void) ptr;
                struct {
                    u8 var_idx;
                    u8 cur_alpha;
                    u8 beam_stage;
                } beam;
            } phase_timer;
            union {
                s32 w;
                u8 count;
                f32 elapsed;
                F5_PTR_CELL(MissionWheelNode) wheel_node;
            } phase_state;
            union {
                F5_PTR_CELL(void) wheel_attach;
                s32 wheel_attach_word;
                struct {
                    u8 did_shockwave;
                    u8 did_final_blast;
                } flags;
            } phase_flags;
        } s;
        Vec3f init_fwd;
    } extra;
    /* 0x110 */ f32 rot_or_spin;
    /* 0x114 */ f32 roll_angle;
    /* 0x118 */ f32 smoke_timer;
    /* 0x11C */ Vec3f tumble_axis;
    /* 0x128 */ s32 shield_hit_fx;
} MissionObjState;

typedef struct {
    /* 0x00 */ u8 pad00[0x04];
    /* 0x04 */ F5_PTR_CELL(MissionObjState) state;
    /* 0x08 */ F5_PTR_CELL(MissionPose) pose;
    /* 0x0C */ F5_PTR_CELL(MissionModelInst) model_inst;
    /* 0x10 */ F5_PTR_CELL(void) ai_ctx;
    /* 0x14 */ s32 actor_id;
} MissionObjActor;

typedef struct {
    /* 0x000 */ u8 pad00[0x1B8];
    /* 0x1B8 */ s32 player_ids[2];
} MissionCraftMgr;

typedef struct {
    /* 0x00 */ u8 raw[0x40];
} MissionFirePose;

typedef struct {
    /* 0x00 */ s16 msg_type;
    /* 0x02 */ u8 pad02[2];
    /* 0x04 */ union {
        struct {
            s32 target_id;
            u8 pad08[8];
            f32 turn_rate;
            f32 homing_str;
        } s;
        u8 raw[0x3C];
    } u;
} MissionProjMsg;

typedef struct {
    /* 0x00 */ s16 sfx_id;
    /* 0x02 */ u8 vol;
    /* 0x03 */ u8 prio;
    /* 0x04 */ f32 max_dist;
    /* 0x08 */ s32 falloff;
} SndDesc;

typedef struct {
    /* 0x00 */ f32 dt;
    /* 0x04 */ F5_PTR_CELL(Vec3f) cam_pos;
} MissionSfxCamArg;

typedef struct {
    /* 0x00 */ s32 sfx_hdr;
    /* 0x04 */ f32 max_dist;
    /* 0x08 */ u8 pad08[0x10];
} MissionSfxEntry;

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
} MissionEntityLists;

extern s32 g_script_vars[];
extern Vec3f k_mission_obj_rot_axes[];
extern ColorRGBA g_dust_ramp_secondary;
extern s32 g_particle_tex_table;
extern s32 g_particle_palettes;
extern u8 g_is_low_ram_4mb;
extern s32 k_mission_obj_explode_sfx_ids[];
extern u8 g_current_level_id;
extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern f32 g_wingman_hit_alert_timer;
extern MissionCraftMgr g_player_craft_mgr;
extern const char k_str_tfwc[];
extern const char k_str_smgls_all[];
extern const char k_str_smglg[];
extern const char k_str_cssphere[];
extern const char k_str_dcstracbeam[];
extern const char k_str_cnvy_lod_2[];
extern const char k_str_comsat_main[];
extern const char k_str_minisat_rot[];
extern const char k_str_minisat_bs[];
extern s32 k_mission_obj_fire_sfx_ids[];
extern s32 k_mission_obj_laser_scale;
extern u8 g_is_cutscene_active;
extern Vec3f k_mission_obj_down_vec;
extern s32 k_mission_obj_loop_sfx_ids[];
extern u8 k_mission_obj_sfx_always_on[];
extern MissionSfxEntry k_actor_sfx_table[];
extern MissionEntityLists g_entity_type_lists;

extern s32 cloud_puff_spawn(MissionPose *, s32, f32, f32, f32);
extern s32 hob_inst_find_node_by_name(void *, const char *, s32 *);
extern MissionSphereData *heap_alloc(s32, s32);
extern f32 math_acos_via_asin_complement(f32);
extern f32 float_fmod_wrap(f32, f32);
extern void quat_rotate_vector(void *, Vec3f *, Vec3f *);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern f32 fcos(f32);
extern f32 fsin(f32);
extern void hob_inst_get_hardpoint(MissionModelInst *, char *, s32, PhysPad *, void *, s32);
extern void actor_destroy(s32);
extern void actor_ai_on_death(void *);
extern void hob_node_build_xform_mtx(void *, void *, s32, f32, f32, f32);
extern void hob_node_compute_pivot_world_pos(Vec3f *, void *, void *);
extern f32 fx_rand_float(void);
extern void craft_wake_spawn(s32, PhysPad *, f32, f32, f32, f32, f32, s32, f32);
extern void wake_ripple_spawn_random(ParticleParams *, u16);
extern void tex_anim_get_slot0_uv(f32 *, f32 *);
extern void tex_anim_set_slot3_alpha(u8);
extern void particle_emitter_create(void *, s32, s32);
extern void explosion_cluster_spawn(MissionPose *, f32, s32, s32, f32, f32);
extern s32 surface_type_class(u32);
extern s32 fx_rand_int(void);
extern void dust_cloud_emitter_spawn(MissionPose *, s32, f32, f32, f32, f32);
extern void water_spray_spawn_at_actor(s32, Vec3f *);
extern void actor_local_to_world_pos(s32, Vec3f *, F5_RET_ABI(void *, s32));
extern void model_asset_load_by_name(const char *);
extern MissionModelInst *hob_inst_create(const char *, s32);
extern s32 model_flares_attach(MissionModelInst *);
extern s32 string_compare_strlen_bound(const char *, const char *);
extern void actor_ai_create(F5_PTR_CELL(MissionAiCtx) *, MissionObjActor *, MissionEventArg *, s32, void *, s32);
extern s32 ai_path_init_from_script(MissionAiCtx *, MissionEventArg *);
extern void actor_ai_update_sector(MissionAiCtx *);
extern void ai_path_set_hover_height(MissionAiCtx *, f32);
extern void ai_path_set_wave_motion(MissionAiCtx *, s32, f32, f32, f32);
extern void anim_extract_clips(const char *, AnimEntry *, s32);
extern void anim_player_init(void *, AnimEntry *);
extern void anim_player_play_clip(void *, s32, s32, f32, f32, f32);
extern void pose_to_mtx34_scaled(void *, MissionPose *, f32);
extern void model_apply_lighting(MissionModelInst *, s32 *, s32, s32);
extern ShadowObj *shadow_slot_acquire(f32, f32, s32, s32, s32);
extern void wingman_speech_init_slot(s8 *, s32);
extern void wingman_speech_release_voice(s8 *);
extern void sndRemoveEmitter(void *);
extern void shadow_slot_release(ShadowObj *);
extern void actor_ai_destroy(F5_PTR_CELL(MissionAiCtx) *);
extern void model_flares_detach(MissionModelInst *);
extern void hob_inst_destroy(MissionModelInst *);
extern void anim_player_update(void *, f32);
extern void ai_movement_update(MissionAiCtx *, f32);
extern s32 actor_ai_check_active(MissionAiCtx *);
extern void dsphere_hit_ripples_update(s32 *, MissionEventArg *);
extern s32 hob_inst_submit_visible(MissionEventArg *, MissionModelInst *, s32, f32, s32);
extern s32 hob_inst_submit_scaled_visible(MissionEventArg *, MissionModelInst *, MissionPose *, f32, f32, s32);
extern void shadow_slot_submit(MissionEventArg *, MissionPose *, ShadowObj *, u16);
extern s32 model_update_ambient_tint(MissionModelInst *, f32, s32 *, void *, void *);
extern s32 model_update_dynamic_lighting(MissionModelInst *, s32);
extern void model_flares_submit(MissionEventArg *, MissionModelInst *);
extern void dsphere_hit_ripples_submit(s32 *, MissionPose *, MissionEventArg *);
extern void anim_player_apply(void *, MissionModelInst *);
extern void weapon_hit_fx_spawn(MissionEventArg *, s32);
extern void dsphere_hit_ripple_spawn(s32 *, MissionPose *, f32, MissionEventArg *);
extern s32 ai_apply_damage(MissionAiCtx *, MissionEventArg *);
extern void ai_movement_stop(MissionAiCtx *);
extern f32 ai_get_hp_percent(MissionAiCtx *);
extern void wingman_speech_on_friendly_fire(s8 *);
extern void c_memcpy(void *, void *, s32);
extern void ai_turn_toward_lead_target(void *, void *, f32, f32);
extern s32 ai_check_line_of_fire(void *, void *, s32, f32 *);
extern s32 ai_get_target_id(void *);
extern s32 ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
extern void ai_apply_aim_spread(void *, void *, s32);
extern void ai_acquire_target(MissionAiCtx *, s32, s32, f32);
extern s32 ai_is_target_in_alt_cone(MissionAiCtx *, F5_RET_ABI(void *, s32));
extern void ai_update_weapon(MissionAiCtx *, f32, f32, s32);
extern void spark_arc_spawn_between(s32, Vec3f *, Vec3f *, Vec3f *, f32);
extern void actor_integrate_vel(MissionObjActor *, f32);
extern f32 ground_follow_height_default(MissionObjActor *, s32);
extern MissionSphere *hob_inst_get_bounds(void *);
extern f32 terrain_get_height_raw(f32, f32, s32);
extern void explosion_spawn_delayed_burst(Vec3f *, s32, f32, f32, f32, f32, s32);
extern MissionPose *camera_get_active(s32);
extern void spark_arc_spawn_simple(s32, Vec3f *, f32);
extern void explosion_spawn(void *, f32, s32, f32, s32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern void shockwave_spawn(s32, void *, Vec3f *, ColorRGBA *, f32, f32, f32, f32);
extern void ion_spark_spawn(Vec3f *, f32, s32);
extern void sound_play_3d_oneshot(void *, SndDesc *);
extern void basis_orthonormalize(MissionPose *);
extern f32 vec3_length(void *);
extern void sound_emitter_update_actor(void *, void *, void *, s32);
extern void sound_emitter_start_actor(void *, void *, void *, s32);
extern s32 actor_list_add();
extern F5_RET_ABI(s16, s32) ai_get_faction();
extern void ai_weapon_init_from_script(void *, void *, s32, f32, f32, f32);
s32 actor_mission_obj_update_state(MissionObjState *state, f32 *delta_time);
void actor_mission_obj_update_sfx(MissionObjState *sfx_state, MissionPose *pose, MissionSfxCamArg *cam_arg);
void actor_mission_obj_ai_init(MissionObjActor *actor);

extern void quat_from_unit_axis_angle(void *, void *, f32);
extern void quat_multiply(void *, void *, void *);
extern s32 actor_send_msg(u32, s32, void *);
extern void *actor_get_entry(u32);
extern s32 pose_rotate_axis_angle(void *, void *, f32, s32);
extern s32 ion_flash_spawn(void *, f32, f32, void *);
extern s32 shockwave_spawn_flat(void *, void *, s32, f32, f32);
extern void *fx_rand_unit_vec(void *);
extern s32 sound_play_3d_weapon_sfx(void *, s32);
extern void debris_chunks_spawn_random(void *, f32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, u16);
extern void shockwave_spawn_raw(s32, void *, s32, f32, f32, f32);

static __inline__ void set_vec3(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void actor_mission_obj_init_special(MissionObjActor *actor, MissionObjState *state) {
    if (state->special_kind == 0) {
        if (state->sound_idx == 3) {
            goto clear_extra_ptr;
        } else if (state->sound_idx == 6) {
            state->extra.s.phase_state.w = cloud_puff_spawn(F5_PTR_GET(actor->pose, MissionPose), actor->actor_id, 0.2f, 0.5f, -1.0f);
            F5_PTR_SET(state->extra.s.phase_timer.ptr, void, NULL);
            state->mode = 4;
        }
    } else {
        switch (state->special_kind) {
        case MISSION_SPECIAL_CONVOY_WHEEL:
            state->extra.s.phase_state.w = hob_inst_find_node_by_name(F5_PTR_GET(actor->model_inst, void), "Wheel", &state->extra.s.phase_flags.wheel_attach_word);
            *(s32 *)&state->rot_or_spin = 0;
        clear_extra_ptr:
            F5_PTR_SET(state->extra.s.phase_timer.ptr, void, NULL);
            break;
        case MISSION_SPECIAL_CONTROL_SPHERE: {
            MissionSphereData *sphere_data;
            u32 i;
            state->mode = 5;
            sphere_data = heap_alloc(0x94, 0);
            F5_PTR_SET(state->extra.s.phase_timer.ptr, void, sphere_data);
            *(s32 *)&sphere_data->timer = 0;
            for (i = 0; i < 8; i++) {
                sphere_data->ids[i] = INVALID_IDX_U16;
            }
            set_vec3(&sphere_data->dir, 0.0f, 0.0f, 1.0f);
            sphere_data->angle = 0.0f;
            break;
        }
        case MISSION_SPECIAL_TRACTOR_BEAM: {
            s32 var_tag;
            s32 is_var;
            u8 var_idx;
            state->mode = 5;
            var_tag = F5_PTR_GET(state->spawn_def.p, MissionEventArg)->script_var_tag;
            is_var = (var_tag != 0 && (var_tag & INVALID_IDX_U16) != INVALID_IDX_U16 && (var_tag >> 16) == MISSION_SCRIPT_REF_VAR);
            var_idx = is_var ? (var_tag & MISSION_SCRIPT_VAR_IDX_MASK) : 0;
            if (var_idx != 0) {
                state->extra.s.phase_timer.beam.var_idx = var_idx;
            }
            state->extra.s.phase_timer.beam.beam_stage = 0;
            state->extra.s.phase_timer.beam.cur_alpha = 0x80;
            break;
        }
        case MISSION_SPECIAL_MINISAT_ROT:
            F5_PTR_STORE(&state->rot_or_spin, MissionPose, NULL);
            state->extra.init_fwd = F5_PTR_GET(actor->pose, MissionPose)->dir;
            break;
        }
    }
}

static inline void vec3_scale(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void vec3_add(Vec3f *a, Vec3f *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void vec3_madd(Vec3f *dst, Vec3f *src, f32 s) {
    f32 tx = s * src->x;
    f32 ty = s * src->y;
    f32 tz = s * src->z;
    dst->x += tx;
    dst->y += ty;
    dst->z += tz;
}

static inline void vec3_assign(Vec3f *dst, Vec3f *src) {
    *dst = *src;
}

void actor_mission_obj_update_special(MissionObjActor *actor, MissionObjState *vehicle_data, f32 delta_time) {

    PhysPad wake_pose;
    F5Vec3fPadded ring_pos;
    ParticleParams ripple_params;
    F5Vec3fPadded right_vec;
    PhysPad wheel_pose;
    F5Vec4fPadded yaw_quat;
    F5Vec4fPadded pitch_quat;
    F5Vec4fPadded rot_quat;
    F5Vec3fPadded rot_axis;
    F5Vec3fPadded prev_dir;
    F5Vec3fPadded flash_pos;
    ColorRGBAPad flash_color;
    F5Vec3fPadded spawn_offset;
    f32 axis_len_sq;
    f32 pitch_angle;

    if (vehicle_data->visible == 0) {
        return;
    }

    if (vehicle_data->special_kind == 0) {
        switch (vehicle_data->sound_idx) {
            case MISSION_SND_CLASS_WATERCRAFT:
                vehicle_data->extra.s.phase_timer.f -= delta_time;
                if (vehicle_data->extra.s.phase_timer.f <= 0.0f) {
                    MissionPose *pose;
                    f32 vx, vz, raw_spd, spd;
                    pose = F5_PTR_GET(actor->pose, MissionPose);
                    vehicle_data->extra.s.phase_timer.f = 0.1f;
                    vx = pose->vel.x;
                    vz = pose->vel.z;
                    raw_spd = sqrtf(vx * vx + vz * vz) / 5.0f;
                    spd = (raw_spd < 1.0f) ? raw_spd : 1.0f;
                    if (spd > 0.0f) {
                        s32 i;
                        for (i = 0; i < 2; i++) {
                            ((char *)"wkX")[2] = i + '1';
                            hob_inst_get_hardpoint(F5_PTR_GET(actor->model_inst, MissionModelInst), (char *)"wkX", 0, &wake_pose, 0, 0);
                            wake_pose.pose.dir.x = -wake_pose.pose.dir.x;
                            wake_pose.pose.dir.y = -wake_pose.pose.dir.y;
                            wake_pose.pose.dir.z = -wake_pose.pose.dir.z;
                            wake_pose.pose.pos.x += wake_pose.pose.dir.x * 0.1f;
                            wake_pose.pose.pos.y += wake_pose.pose.dir.y * 0.1f;
                            wake_pose.pose.pos.z += wake_pose.pose.dir.z * 0.1f;
                            wake_pose.pose.vel = F5_PTR_GET(actor->pose, MissionPose)->vel;
                            craft_wake_spawn(actor->actor_id, &wake_pose, -0.1f, 4.0f, 100.0f,
                                          spd * (fx_rand_float() * 0.4f + 1.6f), 0.2f, 0, 1.0f);
                        }
                    }
                }
                break;

            case MISSION_SND_CLASS_HOVER_RING:
                if (vehicle_data->extra.s.phase_state.w != INVALID_IDX_U16) {
                    vehicle_data->extra.s.phase_timer.f -= delta_time;
                    if (vehicle_data->extra.s.phase_timer.f <= 0.0f) {
                        f32 ring_ang, ring_radius, ring_scale;
                        vehicle_data->extra.s.phase_timer.f = fx_rand_float() * 0.04 + 0.01f;
                        ring_ang = (fx_rand_float() - 0.5f) * 2.0f * 180.0f * DEG2RAD_F;
                        ring_pos.x = fsin(ring_ang);
                        ring_pos.z = fcos(ring_ang);
                        ring_pos.y = 0.0f;
                        ring_radius = fx_rand_float() * 1.4f + 0.7f;
                        vec3_scale((Vec3f *)&ring_pos, ring_radius);
                        vec3_add((Vec3f *)&ring_pos, &F5_PTR_GET(actor->pose, MissionPose)->pos);
                        ring_pos.y -= 1.3f;
                        ring_scale = fx_rand_float() * 0.2f + 0.3f;
                        shockwave_spawn_flat(&ring_pos, 0, 0, ring_scale, fx_rand_float() * 0.6f + 0.6f);
                    }
                }
                break;
        }
    } else {
        switch (vehicle_data->special_kind) {

        case MISSION_SPECIAL_CONVOY_WHEEL: {
            f32 vx = F5_PTR_GET(actor->pose, MissionPose)->vel.x;
            f32 vz = F5_PTR_GET(actor->pose, MissionPose)->vel.z;
            f32 spd = sqrtf(vx * vx + vz * vz);
            vehicle_data->rot_or_spin = float_fmod_wrap(vehicle_data->rot_or_spin + spd * 20.0f * delta_time, 360.0f);
            hob_node_build_xform_mtx(F5_PTR_GET(vehicle_data->extra.s.phase_state.wheel_node, MissionWheelNode)->mtx, F5_PTR_GET(vehicle_data->extra.s.phase_flags.wheel_attach, void), 0, -vehicle_data->rot_or_spin, 0, 0);
            vehicle_data->extra.s.phase_timer.f -= delta_time;
            if (vehicle_data->extra.s.phase_timer.f <= 0.0f) {
                f32 rand_val, lateral_ofs;
                s32 ripple_count;
                vehicle_data->extra.s.phase_timer.f = 0.1f;
                spd /= 5.0f;
                if (spd > 1.0f) {
                    spd = 1.0f;
                }
                hob_node_compute_pivot_world_pos(&wheel_pose.pose.pos, F5_PTR_GET(vehicle_data->extra.s.phase_state.wheel_node, MissionWheelNode), F5_PTR_GET(vehicle_data->extra.s.phase_flags.wheel_attach, void));
                wheel_pose.pose.vel = F5_PTR_GET(actor->pose, MissionPose)->vel;
                wheel_pose.pose.dir = F5_PTR_GET(actor->pose, MissionPose)->dir;
                wheel_pose.pose.up = F5_PTR_GET(actor->pose, MissionPose)->up;
                vec3_cross((Vec3f *)&right_vec, &wheel_pose.pose.up, &wheel_pose.pose.dir);
                rand_val = fx_rand_float();
                lateral_ofs = (rand_val - 0.5f) * 2.0f * 0.5f;
                vec3_madd(&wheel_pose.pose.pos, (Vec3f *)&right_vec, lateral_ofs);
                vec3_madd(&wheel_pose.pose.pos, &wheel_pose.pose.up, 0.8f);
                vec3_madd(&wheel_pose.pose.pos, &wheel_pose.pose.dir, 1.6f);
                F5_PTR_SET(ripple_params.pose, PhysPad, &wheel_pose);
                ripple_params.actor_id = actor->actor_id;
                ripple_params.color = g_dust_ramp_secondary;
                ripple_params.size_min = spd * 0.8f + 0.1f;
                ripple_params.speed_max = spd * 6.0f + 14.0f;
                ripple_params.alpha_scale = 2.0f;
                if (spd > 0.6f) {
                    ripple_params.life_min = spd * 0.02f + 0.05f;
                } else {
                    ripple_params.life_min = 0.05f;
                }
                ripple_params.life_max = spd * 0.2f + 0.4f;
                ripple_count = (s32)((spd + 0.5f) * 0.5f + 2.0f);
                ripple_params.count = ripple_count;
                if (ripple_count >= 5) {
                    ripple_params.count = 4;
                }
                ripple_params.spread_x = spd * 2.0f + 4.0f;
                ripple_params.spread_y = ripple_params.spread_z = 0.0f;
                ripple_params.gravity = -5.0f - spd * 10.0f;
                wake_ripple_spawn_random(&ripple_params, F5_PTR_GET(actor->model_inst, MissionModelInst)->sector_id);
            }
            break;
        }

        case MISSION_SPECIAL_CONTROL_SPHERE: {
            MissionSphereData *shield = F5_PTR_GET(vehicle_data->extra.s.phase_timer.shield, MissionSphereData);
            *(Vec3f *)&prev_dir = shield->dir;
            tex_anim_get_slot0_uv(&axis_len_sq, &pitch_angle);
            shield->angle = float_fmod_wrap(shield->angle + delta_time * 32.0f * 0.6666f, 360.0f);
            pitch_angle = fsin(pitch_angle * PI_F * 2.0f) * 80.0f * 0.25f;
            quat_from_unit_axis_angle(&yaw_quat, &k_mission_obj_rot_axes[0], -shield->angle);
            quat_from_unit_axis_angle(&pitch_quat, &k_mission_obj_rot_axes[1], pitch_angle);
            quat_multiply(&pitch_quat, &yaw_quat, &rot_quat);
            quat_rotate_vector(&rot_quat, &k_mission_obj_rot_axes[-1], &shield->dir);
            vec3_cross((Vec3f *)&rot_axis, (Vec3f *)&prev_dir, &shield->dir);
            axis_len_sq = rot_axis.x * rot_axis.x + rot_axis.y * rot_axis.y + rot_axis.z * rot_axis.z;
            if (axis_len_sq > 0.0001f) {
                u32 i;
                axis_len_sq = 1.0f / sqrtf(axis_len_sq);
                rot_axis.x *= axis_len_sq;
                rot_axis.y *= axis_len_sq;
                rot_axis.z *= axis_len_sq;
                quat_from_unit_axis_angle(&rot_quat, &rot_axis, math_acos_via_asin_complement(three_component_dot_product((Vec3f *)&prev_dir, &shield->dir)) * RAD2DEG_F);
                for (i = 0; i < 8; i++) {
                    if (shield->ids[i] != INVALID_IDX_U16) {
                        if (actor_get_entry(shield->ids[i]) == 0) {
                            shield->ids[i] = 0xFFFF;
                        } else {
                            quat_rotate_vector(&rot_quat, &shield->pts[i], &shield->pts[i]);
                            flash_pos.x = F5_PTR_GET(actor->pose, MissionPose)->pos.x + shield->pts[i].x;
                            flash_pos.y = F5_PTR_GET(actor->pose, MissionPose)->pos.y + shield->pts[i].y;
                            flash_pos.z = F5_PTR_GET(actor->pose, MissionPose)->pos.z + shield->pts[i].z;
                            actor_send_msg(shield->ids[i], ACTOR_MSG_CUSTOM_CMD, &flash_pos);
                        }
                    }
                }
            }
            shield->timer -= delta_time;
            if (shield->timer <= 0.0f) {
                static const ColorRGBA white = { 0xFF, 0xFF, 0xFF, 0xFF };
                u32 i;
                flash_color.c = white;
                shield->timer = fx_rand_float() * 0.15f + 0.1f;
                for (i = 0; i < 8; i++) {
                    if (shield->ids[i] == INVALID_IDX_U16) {
                        f32 scale;
                        fx_rand_unit_vec(&spawn_offset);
                        scale = vehicle_data->model_scale * 0.92f;
                        vec3_scale((Vec3f *)&spawn_offset, scale);
                        __builtin_memcpy(&shield->pts[i], &spawn_offset, sizeof(Vec3f));
                        vec3_add((Vec3f *)&spawn_offset, &F5_PTR_GET(actor->pose, MissionPose)->pos);
                        shield->ids[i] = ion_flash_spawn(&spawn_offset, 0.02f, 0.06f, &flash_color.c);
                        break;
                    }
                }
            }
            break;
        }

        case MISSION_SPECIAL_TRACTOR_BEAM: {
            s32 step = 1;
            u8 target_alpha;
            s32 stage = g_script_vars[vehicle_data->extra.s.phase_timer.beam.var_idx & MISSION_SCRIPT_VAR_IDX_MASK];
            vehicle_data->extra.s.phase_timer.beam.beam_stage = stage;
            switch ((u8)stage) {
                case TRACTOR_BEAM_STAGE_FULL:
                    target_alpha = 0x80;
                    break;
                case TRACTOR_BEAM_STAGE_75:
                    target_alpha = 0x60;
                    break;
                case TRACTOR_BEAM_STAGE_50:
                    target_alpha = 0x40;
                    break;
                case TRACTOR_BEAM_STAGE_OFF:
                    target_alpha = 0;
                    step = 3;
                    break;
                default:
                    target_alpha = 0x80;
                    break;
            }
            if (vehicle_data->extra.s.phase_timer.beam.cur_alpha != target_alpha) {
                s32 next_alpha = vehicle_data->extra.s.phase_timer.beam.cur_alpha - step;
                if (next_alpha >= 0) {
                    vehicle_data->extra.s.phase_timer.beam.cur_alpha = next_alpha;
                } else {
                    vehicle_data->extra.s.phase_timer.beam.cur_alpha = target_alpha;
                }
                tex_anim_set_slot3_alpha(vehicle_data->extra.s.phase_timer.beam.cur_alpha);
                if (vehicle_data->extra.s.phase_timer.beam.cur_alpha == 0) {
                    actor_ai_on_death(F5_PTR_GET(vehicle_data->ai_ctx, void));
                    actor_destroy(actor->actor_id);
                }
            }
            break;
        }

        case MISSION_SPECIAL_MINISAT_ROT: {
            typedef union {
                f32 f;
                F5_PTR_CELL(MissionPose) p;
            } AliasFP;
            f32 delta = delta_time * 90.0f;
            ((AliasFP *)&vehicle_data->rot_or_spin)->f = float_fmod_wrap(vehicle_data->rot_or_spin + delta, 360.0f);
            {
                MissionPose *pose = F5_PTR_GET(((AliasFP *)&actor->pose)->p, MissionPose);
                pose_rotate_axis_angle(pose, &pose->up, delta, 0);
            }
            break;
        }
        }
    }
}

void smoke_puff_spawn_at_pos(s32 *pos_words) {
    SmokePuffParams puff_params;
    puff_params.life = 5.0f;
    puff_params.pos_x = pos_words[0];
    puff_params.pos_y = pos_words[1];
    puff_params.pos_z = pos_words[2];
    puff_params.vel_x = 0;
    puff_params.vel_y = -5.0f;
    puff_params.vel_z = 0;
    puff_params.acc_x = 0;
    puff_params.acc_y = 0;
    puff_params.acc_z = 0;
    puff_params.drag_xz = 1.0f;
    puff_params.drag_y = 1.0f;
    puff_params.rot_x = 0;
    puff_params.rot_y = 0;
    puff_params.fade_in = 0.1f;
    puff_params.flag_3c = 0;
    puff_params.flag_3e = 0;
    puff_params.scale_start = 2.0f;
    puff_params.scale_v0 = 0;
    puff_params.scale_v1 = 0;
    puff_params.scale_end = 1.0f;
    puff_params.alpha_start = 0;
    puff_params.alpha_mid = 0.8f;
    puff_params.alpha_end = 1.0f;
    puff_params.color_idx = 0;
    puff_params.tex_ptr = g_particle_tex_table + 0x1C;
    puff_params.pal_ptr = g_particle_palettes;
    puff_params.tex_frames = 1;
    puff_params.pal_size = 0x10;
    puff_params.size_min = 0.0128f;
    puff_params.size_max = 0.064f;
    puff_params.blend_mode = 4;
    puff_params.flags = 0x09000000;
    puff_params.count = 1;
    particle_emitter_create(&puff_params, g_particle_palettes, pos_words[2]);
}

static __inline__ void mission_vec3_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void mission_vec3_zero(Vec3f *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void mission_vec3_scale(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void actor_mission_obj_start_death(MissionObjActor *actor, MissionObjState *state, MissionEventArg *hit_arg) {

    Vec3f side_axis;
    Quat tumble_quat;
    MissionPose wave_pose;
    Vec3f spray_scale;
    MissionPose base_pose;
    Quat sink_quat;
    MissionPose *pose = F5_PTR_GET(actor->pose, MissionPose);

    if (state->special_kind == 0) {
        switch (state->sound_idx) {
        case MISSION_SND_CLASS_SMALL_CRAFT:
            explosion_cluster_spawn(pose, 1.0f, 3, 5, 0.01f, 0.015f);
            state->mode = 7;
            state->extra.s.phase_timer.f = 0.2f;
            break;
        case MISSION_SND_CLASS_CAPITAL:
            state->mode = 6;
            state->extra.s.phase_timer.f = 0.0f;
            state->extra.s.phase_state.count = 0x78;
            break;
        case MISSION_SND_CLASS_WATERCRAFT: {
            s32 do_tumble = 0;
            s32 explode_sfx;
            f32 rand_angle;
            if (hit_arg != NULL && surface_type_class(hit_arg->weapon_type) == 1) {
                do_tumble = ((s16)(fx_rand_int() % 100) < 80);
            }
            explode_sfx = k_mission_obj_explode_sfx_ids[state->sound_idx];
            if (explode_sfx != -1) {
                sound_play_3d_weapon_sfx(pose, explode_sfx);
            }
            if (do_tumble != 0) {
                state->mode = 3;
                state->roll_angle = 0.0f;
                *(s32 *)&state->smoke_timer = 0;
                vec3_cross(&side_axis, &pose->dir, &pose->up);
                rand_angle = (f32)((s16)(fx_rand_int() % 24) - 12) * 10.0f;
                quat_from_unit_axis_angle(&tumble_quat, &pose->up, rand_angle);
                quat_rotate_vector(&tumble_quat, &side_axis, &state->tumble_axis);
                explosion_cluster_spawn(pose, 6.0f, 7, 12, 0.03f, 0.06f);
                if (g_is_low_ram_4mb == 0) {
                    dust_cloud_emitter_spawn(pose, actor->actor_id, 10.0f, 5.0f, 2.0f, 1.0f);
                }
                mission_vec3_set(&side_axis, 1.0f, 40.0f, 1.0f);
                water_spray_spawn_at_actor(actor->actor_id, &side_axis);
            } else {
                s32 i;
                explosion_cluster_spawn(pose, 6.0f, 7, 12, 0.03f, 0.06f);
                if (g_is_low_ram_4mb == 0) {
                    dust_cloud_emitter_spawn(pose, actor->actor_id, 8.0f, 5.0f, 2.0f, 0.5f);
                }
                debris_chunks_spawn_random(pose, 4.0f, 6, 10, 20.0f, 5.0f, 2.0f, 1.0f, 1.0f, 0.5f, 8.0f, 2.0f, 10, 60,
                              (F5_PTR_GET(actor->model_inst, MissionModelInst) != NULL) ? F5_PTR_GET(actor->model_inst, MissionModelInst)->sector_id : 0xFFFF);
                wave_pose = *pose;
                wave_pose.vel.x = 5.0f;
                wave_pose.vel.y = 4.0f;
                wave_pose.vel.z = 10.0f;
                for (i = 0; i < 3; i++) {
                    pose_rotate_axis_angle(&wave_pose, &wave_pose.dir, (fx_rand_float() - 0.5f) * 2.0f * 90.0f, 0);
                    if (fx_rand_int() & 1) {
                        wave_pose.dir.x = -wave_pose.dir.x;
                        wave_pose.dir.y = -wave_pose.dir.y;
                        wave_pose.dir.z = -wave_pose.dir.z;
                    }
                    {
                        f32 life_base = 0.7f, rad_mid = 1.2f, rad_var = 0.2f, start_var = 0.1f, start_mid = 0.6f;
                        f32 end_rad, life_dur;
                        do {
                            rand_angle = fx_rand_float() - 0.5f;
                            rand_angle = rand_angle * 2.0f;
                            rand_angle = rand_angle * start_var;
                            rand_angle = rand_angle + start_mid;
                        } while (0);
                        end_rad = (fx_rand_float() - 0.5f) * 2.0f * rad_var + rad_mid;
                        life_dur = fx_rand_float() * rad_var + life_base;
                        shockwave_spawn_raw(3, &wave_pose, 0, rand_angle, end_rad, life_dur);
                    }
                }
                actor_destroy(actor->actor_id);
            }
            break;
        }
        default:
            return;
        }
    }

    switch (state->special_kind) {
    case MISSION_SPECIAL_COMSAT_MAIN: {
        s32 explode_sfx;
        state->mode = 8;
        explode_sfx = k_mission_obj_explode_sfx_ids[state->sound_idx];
        if (explode_sfx != -1) {
            sound_play_3d_weapon_sfx(pose, explode_sfx);
        }
        state->extra.s.phase_timer.f = 0.0f;
        state->extra.s.phase_state.w = 0;
        state->extra.s.phase_flags.flags.did_final_blast = 0;
        state->extra.s.phase_flags.flags.did_shockwave = 0;
        break;
    }
    case MISSION_SPECIAL_CONVOY_WHEEL: {
        s32 explode_sfx;
        state->mode = 3;
        state->roll_angle = 90.0f;
        *(s32 *)&state->smoke_timer = 0;
        mission_vec3_zero(&state->tumble_axis);
        explosion_cluster_spawn(pose, 6.0f, 7, 12, 0.02f, 0.04f);
        if (g_is_low_ram_4mb == 0) {
            dust_cloud_emitter_spawn(pose, actor->actor_id, 10.0f, 3.0f, 2.0f, 1.0f);
        }
        mission_vec3_set(&spray_scale, 0.1f, 20.0f, 0.1f);
        water_spray_spawn_at_actor(actor->actor_id, &spray_scale);
        explode_sfx = k_mission_obj_explode_sfx_ids[state->sound_idx];
        if (explode_sfx != -1) {
            sound_play_3d_weapon_sfx(pose, explode_sfx);
        }
        break;
    }
    case MISSION_SPECIAL_TRACTOR_BEAM:
        actor_destroy(actor->actor_id);
        break;
    case MISSION_SPECIAL_MINISAT_BASE: {
        f32 zero;
        state->mode = 9;
        F5_PTR_SET(state->extra.s.phase_timer.ptr, void, NULL);
        base_pose = *F5_PTR_GET(actor->pose, MissionPose);
        actor_local_to_world_pos(actor->actor_id, &base_pose.vel, 0);
        shockwave_spawn_raw(0x8002, &base_pose, 0, 0.3f, 0.5f, 1.0f);
        zero = 0.0f;
        pose->vel.z = zero;
        pose->vel.y = zero;
        pose->vel.x = zero;
        state->roll_angle = zero;
        vec3_cross(&base_pose.vel, &pose->dir, &pose->up);
        quat_from_unit_axis_angle(&sink_quat, &pose->up, (f32)((s16)(fx_rand_int() % 24) - 12) * 10.0f);
        quat_rotate_vector(&sink_quat, &base_pose.vel, &state->tumble_axis);
        break;
    }
    case MISSION_SPECIAL_MINISAT_ROT: {
        Vec3f *vel = &pose->vel;
        state->mode = 10;
        explosion_cluster_spawn(pose, 10.0f, 3, 5, 0.2f, 0.3f);
        fx_rand_unit_vec(vel);
        mission_vec3_scale(vel, 160.0f);
        fx_rand_unit_vec(&state->tumble_axis);
        *(s32 *)&state->rot_or_spin = 0;
        break;
    }
    default:
        break;
    }
}

const char k_str_tfwc[8] = "tfwc";
const char k_str_smgls_all[12] = "smgls_all";
const char k_str_smglg[8] = "smglg";
const char k_str_cssphere[12] = "cssphere";
const char k_str_dcstracbeam[12] = "dcstracbeam";
const char k_str_cnvy_lod_2[12] = "cnvy_lod_2";
const char k_str_comsat_main[12] = "comsat_main";
const char k_str_minisat_rot[12] = "minisat_rot";
const char k_str_minisat_bs[12] = "minisat_bs";

static inline s32 is_player_id(MissionCraftMgr *craft_mgr, s32 actor_id) {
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

s32 actor_mission_obj_handler(MissionObjActor *actor, u16 msg_id, MissionEventArg *event_data) {

    MissionObjState *state = F5_PTR_GET(actor->state, MissionObjState);

    switch (msg_id) {
        case ACTOR_MSG_PRELOAD:
            model_asset_load_by_name(F5_PTR_GET(event_data->model_name, char));
            return 0;

        case ACTOR_MSG_INIT: {
            MissionModelInst *model_inst;
            f32 scale;
            char *model_name;

            state = F5_PTR_SET(actor->state, MissionObjState, (MissionObjState *)heap_alloc(0x12C, 0));
            F5_PTR_SET(state->spawn_def.p, MissionEventArg, event_data);
            model_asset_load_by_name(F5_PTR_GET(event_data->model_name, char));
            F5_PTR_SET(actor->model_inst, MissionModelInst, hob_inst_create(F5_PTR_GET(event_data->model_name, char), 0));
            F5_PTR_GET(actor->model_inst, MissionModelInst)->flags |= MISSION_MODEL_FLAG_SHADOW_LOD;
            model_flares_attach(F5_PTR_GET(actor->model_inst, MissionModelInst));
            state->is_animated = (event_data->obj_type == LEVEL_OBJ_MISSION_OBJ_ALT);
            if (state->is_animated != 0) {
                F5_PTR_GET(actor->model_inst, MissionModelInst)->flags |= MISSION_MODEL_FLAG_ANIMATED;
                state->sound_idx = F5_PTR_GET(state->spawn_def.p, MissionEventArg)->extra_cfg.sound_offset + 0xB;
            } else {
                state->sound_idx = F5_PTR_GET(state->spawn_def.p, MissionEventArg)->variant_cfg.sound_idx;
                if (state->sound_idx == 3 && string_compare_strlen_bound(F5_PTR_GET(event_data->model_name, char), k_str_tfwc) != 0) {
                    state->sound_idx = 0;
                }
            }
            model_inst = F5_PTR_GET(actor->model_inst, MissionModelInst);
            scale = F5_PTR_GET(model_inst->model_def, ModelRes)->model_scale * event_data->scale;
            state->model_scale = scale;
            state->bound_radius = scale * F5_PTR_GET(model_inst->model_def, ModelRes)->bound_radius;
            state->scale_extra = (state->is_animated == 0) ? event_data->extra_cfg.scale_extra : 0.0f;
            F5_PTR_SET(model_inst->lod_info, void, event_data->lod_data);
            if (g_has_heightmap_terrain != 0 || g_is_indoor_sector_level != 0) {
                model_inst->flags |= MISSION_MODEL_FLAG_SHADOW_LOD;
            }
            state->sfx_active = 0;
            actor_ai_create(&state->ai_ctx, actor, event_data, 0, &actor_mission_obj_ai_init, 0);
            state->has_path = (ai_path_init_from_script(F5_PTR_GET(state->ai_ctx, MissionAiCtx), event_data) != 0);
            actor_ai_update_sector(F5_PTR_GET(state->ai_ctx, MissionAiCtx));
            if (state->sound_idx == 3) {
                f32 wave_amp, wave_period;
                ai_path_set_hover_height(F5_PTR_GET(state->ai_ctx, MissionAiCtx), 0.01f);
                wave_amp = fx_rand_float() * 0.3f + 0.3f;
                wave_period = fx_rand_float() + 1.2f;
                ai_path_set_wave_motion(F5_PTR_GET(state->ai_ctx, MissionAiCtx), 1, wave_amp, wave_period, fx_rand_float());
            }
            if (state->is_animated != 0) {
                MissionEventArg *spawn_def = F5_PTR_GET(state->spawn_def.p, MissionEventArg);
                s32 clip_idx;
                anim_extract_clips(F5_PTR_GET(spawn_def->model_name, char), state->anim_clips, 4);
                state->anim_clips[4].start_frame = spawn_def->clip_start;
                state->anim_clips[4].end_frame = spawn_def->clip_end;
                state->anim_clips[4].loop_flag = 0;
                anim_player_init(state->anim_player, state->anim_clips);
                if (spawn_def->variant_cfg.initial_clip != 0 && spawn_def->variant_cfg.initial_clip < 5) {
                    for (clip_idx = 0; clip_idx < spawn_def->variant_cfg.initial_clip - 1 && state->anim_clips[clip_idx].start_frame != INVALID_IDX_U16; clip_idx++) {
                    }
                    if (state->anim_clips[clip_idx].start_frame == INVALID_IDX_U16) {
                        clip_idx = 4;
                    }
                } else {
                    clip_idx = 4;
                }
                if (state->anim_clips[clip_idx].end_frame > state->anim_clips[clip_idx].start_frame) {
                    anim_player_play_clip(state->anim_player, clip_idx, 1, spawn_def->anim_fps, 0.0f, 0.0f);
                }
            }
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor->model_inst, MissionModelInst)->mtx_buf, MissionMtxBuf)->world_mtx, F5_PTR_GET(actor->pose, MissionPose), state->model_scale);
            model_apply_lighting(F5_PTR_GET(actor->model_inst, MissionModelInst), &state->light_state, 0, 0);
            state->wingman_slot = -1;
            state->is_shielded = 0;
            state->visible = 0;
            F5_PTR_SET(state->shadow, ShadowObj, NULL);
            state->special_kind = 0;
            model_name = F5_PTR_GET(event_data->model_name, char);
            if (string_compare_strlen_bound(model_name, k_str_smgls_all) == 0 || string_compare_strlen_bound(model_name, k_str_smglg) == 0) {
                f32 shadow_size = state->bound_radius * 2.0f;
                F5_PTR_SET(state->shadow, ShadowObj, shadow_slot_acquire(shadow_size, shadow_size, 0xD, 0, 0));
                if (F5_PTR_GET(state->shadow, ShadowObj) != NULL) {
                    F5_PTR_GET(state->shadow, ShadowObj)->max_height = 200.0f;
                }
                if (g_current_level_id < LEVEL_BORVO_THE_HUTT) {
                    wingman_speech_init_slot(&state->wingman_slot, MISSION_WINGMAN_CRAFT_ID);
                }
            } else if (string_compare_strlen_bound(model_name, k_str_cssphere) == 0) {
                state->is_shielded = 1;
                state->special_kind = 3;
                F5_PTR_GET(F5_PTR_GET(actor->model_inst, MissionModelInst)->model_def, ModelRes)->coll_boxes = 0;
                F5_PTR_GET(actor->model_inst, MissionModelInst)->flags &= ~MISSION_MODEL_FLAG_SHADOW_LOD;
            } else if (string_compare_strlen_bound(model_name, k_str_dcstracbeam) == 0) {
                state->is_shielded = 1;
                state->special_kind = 4;
                F5_PTR_GET(actor->model_inst, MissionModelInst)->flags &= ~MISSION_MODEL_FLAG_SHADOW_LOD;
            } else if (string_compare_strlen_bound(model_name, k_str_cnvy_lod_2) == 0) {
                state->special_kind = 1;
            } else if (string_compare_strlen_bound(model_name, k_str_comsat_main) == 0) {
                state->special_kind = 2;
            } else if (string_compare_strlen_bound(model_name, k_str_minisat_rot) == 0) {
                state->special_kind = 5;
            } else if (string_compare_strlen_bound(model_name, k_str_minisat_bs) == 0) {
                state->special_kind = 6;
            } else {
                switch (state->sound_idx) {
                    case MISSION_SND_CLASS_WATERCRAFT:
                    case MISSION_SND_CLASS_HOVER_RING:
                    case MISSION_SND_CLASS_NO_SHADOW:
                        break;
                    default:
                        F5_PTR_SET(state->shadow, ShadowObj, shadow_slot_acquire(state->bound_radius, state->bound_radius, 1, 0, 0));
                        break;
                }
            }
            actor_mission_obj_init_special(actor, state);
            state->shield_hit_fx = 0;
            break;
        }

        case ACTOR_MSG_FREE:
            wingman_speech_release_voice(&state->wingman_slot);
            if (state->sfx_active != 0) {
                sndRemoveEmitter(state->sfx_emitter);
            }
            if (F5_PTR_GET(state->shadow, ShadowObj) != NULL) {
                shadow_slot_release(F5_PTR_GET(state->shadow, ShadowObj));
            }
            actor_ai_destroy(&state->ai_ctx);
            model_flares_detach(F5_PTR_GET(actor->model_inst, MissionModelInst));
            hob_inst_destroy(F5_PTR_GET(actor->model_inst, MissionModelInst));
            return 1;

        case ACTOR_MSG_UPDATE:
            if (state->is_animated != 0) {
                MissionPose *pose = F5_PTR_GET(actor->pose, MissionPose);
                MissionEventArg *spawn_def = F5_PTR_GET(state->spawn_def.p, MissionEventArg);
                f32 spd = sqrtf(pose->vel.x * pose->vel.x + pose->vel.y * pose->vel.y + pose->vel.z * pose->vel.z) / spawn_def->anim_ref_speed;
                if (spd > 4.0f) {
                    spd = 4.0f;
                }
                state->anim_fps = spawn_def->anim_fps * spd;
                anim_player_update(state->anim_player, *(f32 *)event_data);
            }
            ai_movement_update(F5_PTR_GET(state->ai_ctx, MissionAiCtx), *(f32 *)event_data);
            actor_mission_obj_update_sfx(state, F5_PTR_GET(actor->pose, MissionPose), (MissionSfxCamArg *)event_data);
            if (actor_mission_obj_update_state(state, (f32 *)event_data) == 0 || actor_ai_check_active(F5_PTR_GET(state->ai_ctx, MissionAiCtx)) == 0) {
                actor_destroy(actor->actor_id);
                return 1;
            }
            if (state->shield_hit_fx != 0) {
                dsphere_hit_ripples_update(&state->shield_hit_fx, event_data);
            }
            state->visible = 0;
            break;

        case ACTOR_MSG_DRAW: {
            s32 is_visible;
            if (state->scale_extra <= 0.0f) {
                pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor->model_inst, MissionModelInst)->mtx_buf, MissionMtxBuf)->world_mtx, F5_PTR_GET(actor->pose, MissionPose), state->model_scale);
                is_visible = hob_inst_submit_visible(event_data, F5_PTR_GET(actor->model_inst, MissionModelInst), 0, state->bound_radius, 3);
            } else {
                is_visible = hob_inst_submit_scaled_visible(event_data, F5_PTR_GET(actor->model_inst, MissionModelInst), F5_PTR_GET(actor->pose, MissionPose), state->model_scale, state->model_scale + state->scale_extra, 3);
            }
            if (F5_PTR_GET(state->shadow, ShadowObj) != NULL && (is_visible != 0 || g_is_indoor_sector_level == 0)) {
                shadow_slot_submit(event_data, F5_PTR_GET(actor->pose, MissionPose), F5_PTR_GET(state->shadow, ShadowObj), F5_PTR_GET(actor->model_inst, MissionModelInst)->sector_id);
            }
            if (is_visible != 0) {
                model_update_dynamic_lighting(F5_PTR_GET(actor->model_inst, MissionModelInst), model_update_ambient_tint(F5_PTR_GET(actor->model_inst, MissionModelInst), event_data->dt, &state->light_state, 0, 0));
                if (F5_PTR_GET(actor->model_inst, MissionModelInst)->has_shadow != 0) {
                    model_flares_submit(event_data, F5_PTR_GET(actor->model_inst, MissionModelInst));
                }
                if (state->shield_hit_fx != 0) {
                    dsphere_hit_ripples_submit(&state->shield_hit_fx, F5_PTR_GET(actor->pose, MissionPose), event_data);
                }
                state->visible = 1;
                if (state->is_animated != 0) {
                    anim_player_apply(state->anim_player, F5_PTR_GET(actor->model_inst, MissionModelInst));
                    return 1;
                }
            }
            break;
        }

        case ACTOR_MSG_DAMAGE:
            weapon_hit_fx_spawn(event_data, state->is_shielded != 0);
            if (state->is_shielded != 0 && g_current_level_id == LEVEL_DISRUPTION_OF_COMM_4) {
                dsphere_hit_ripple_spawn(&state->shield_hit_fx, F5_PTR_GET(actor->pose, MissionPose), state->bound_radius * 2.0f, event_data);
            }
            if (state->mode == 1) {
                if (ai_apply_damage(F5_PTR_GET(state->ai_ctx, MissionAiCtx), event_data) != 0) {
                    state->mode = 2;
                    state->death_timer = 5.0f;
                    ai_movement_stop(F5_PTR_GET(state->ai_ctx, MissionAiCtx));
                    sound_play_3d_weapon_sfx(&F5_PTR_GET(state->ai_ctx, MissionAiCtx)->pose.pos, 0x5C);
                    actor_mission_obj_start_death(actor, state, event_data);
                    return 1;
                }
                if (state->wingman_slot != -1) {
                    if (event_data->weapon_type < MISSION_DMG_COLLISION && event_data->weapon_type != PROJ_LASER_SCRIPT) {
                        if (is_player_id(&g_player_craft_mgr, event_data->attacker_id) != 0) {
                            if (ai_get_hp_percent(F5_PTR_GET(state->ai_ctx, MissionAiCtx)) < 50.0f) {
                                state->hit_warned = 1;
                                if (state->hit_reported == 0) {
                                    g_wingman_hit_alert_timer += 4.0f;
                                }
                            }
                            wingman_speech_on_friendly_fire(&state->wingman_slot);
                            return 1;
                        }
                        return 1;
                    }
                    break;
                }
                return 1;
            } else if (state->mode == 5) {
                ai_apply_damage(F5_PTR_GET(state->ai_ctx, MissionAiCtx), event_data);
                event_data->hit_sfx = 0x71;
                break;
            }
            return 1;
    }
    return 1;
}

s32 actor_mission_obj_fire_laser(MissionObjActor *actor) {

    MissionFirePose fire_pose;
    MissionProjMsg proj_msg;
    f32 range_dist;
    MissionObjState *state = F5_PTR_GET(actor->state, MissionObjState);
    MissionAiCtx *ai_ctx;
    f32 lead_factor;
    s32 proj_type;
    s32 proj_id;
    s32 fire_sfx;

    c_memcpy(&fire_pose, F5_PTR_GET(actor->pose, MissionPose), 0x30);
    ai_ctx = F5_PTR_GET(state->ai_ctx, MissionAiCtx);
    lead_factor = F5_PTR_GET(ai_ctx->spawn_def, MissionEventArg)->lead_factor;
    if (lead_factor > 0.0f) {
        ai_turn_toward_lead_target(ai_ctx, &fire_pose, 100.0f, lead_factor);
    }
    ai_apply_aim_spread(F5_PTR_GET(state->ai_ctx, MissionAiCtx), &fire_pose, 0);
    if (ai_check_line_of_fire(F5_PTR_GET(state->ai_ctx, MissionAiCtx), &fire_pose, 0, &range_dist) != 0) {
        proj_type = PROJ_LASER_ENEMY_0;
        if (F5_PTR_GET(state->ai_ctx, MissionAiCtx)->flags & MISSION_AI_FLAG_ENEMY_LASER) {
            proj_type = PROJ_LASER_ENEMY_1;
        }
        proj_id = ai_fire_projectile(F5_PTR_GET(state->ai_ctx, MissionAiCtx), proj_type, &fire_pose, &k_mission_obj_laser_scale, 1, 100.0f, range_dist);
        fire_sfx = k_mission_obj_fire_sfx_ids[state->sound_idx];
        if (fire_sfx != -1) {
            sound_play_3d_weapon_sfx(&fire_pose, fire_sfx);
        }
        if (proj_id != INVALID_IDX_U16) {
            proj_msg.msg_type = 0;
            proj_msg.u.s.target_id = ai_get_target_id(F5_PTR_GET(state->ai_ctx, MissionAiCtx));
            lead_factor = F5_PTR_GET(state->spawn_def.p, MissionEventArg)->homing_str;
            proj_msg.u.s.homing_str = lead_factor;
            if (lead_factor >= 1.0f) {
                f32 turn_rate = F5_PTR_GET(state->spawn_def.p, MissionEventArg)->turn_rate;
                proj_msg.u.s.turn_rate = turn_rate;
                if (turn_rate <= 0.1f) {
                    proj_msg.u.s.turn_rate = 0.1f;
                }
                actor_send_msg(proj_id, ACTOR_MSG_CUSTOM_CMD, &proj_msg);
            }
        }
    }
    return 0;
}

static inline void vec3_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

s32 actor_mission_obj_update_state(MissionObjState *state, f32 *delta_time) {

    MissionAiCtx *ai_ctx = F5_PTR_GET(state->ai_ctx, MissionAiCtx);
    MissionPose *pose = &ai_ctx->pose;
    MissionObjActor *actor = actor_get_entry(ai_ctx->ent_id);

    switch (state->mode) {
    case MISSION_MODE_ACTIVE:
        ai_acquire_target(F5_PTR_GET(state->ai_ctx, MissionAiCtx), 5, 0, *delta_time);
        if (ai_is_target_in_alt_cone(F5_PTR_GET(state->ai_ctx, MissionAiCtx), 0) != 0) {
            ai_update_weapon(F5_PTR_GET(state->ai_ctx, MissionAiCtx), *delta_time, 0, 0);
        }
        /* fallthrough */
    case MISSION_MODE_HOVER_IDLE:
    case MISSION_MODE_SHIELDED_PROP:
        actor_mission_obj_update_special(actor, state, *delta_time);
        return 1;

    case MISSION_MODE_WATER_TUMBLE: {
        f32 drag;
        f32 vx, vz, avx, avz;
        f32 ground_y;

        ai_ctx = NULL;

        if (state->roll_angle < 30.0f) {
            state->roll_angle += *delta_time * 10.0f;
            pose_rotate_axis_angle(pose, &state->tumble_axis, *delta_time * 10.0f, 0);
            state->smoke_timer -= *delta_time;
            if (state->smoke_timer <= 0.0f) {
                Vec3f arc_origin, arc_axis_a, arc_axis_b;
                f32 rand_u, rand_v;
                state->smoke_timer = 0.033333335f;
                spark_arc_spawn_between(actor->actor_id, &arc_origin, &arc_axis_a, &arc_axis_b, 0.8f);
                rand_u = fx_rand_float();
                rand_v = fx_rand_float();
                arc_origin.x = arc_origin.x + rand_u * arc_axis_a.x + rand_v * arc_axis_b.x;
                arc_origin.y = arc_origin.y + rand_u * arc_axis_a.y + rand_v * arc_axis_b.y;
                arc_origin.z = arc_origin.z + rand_u * arc_axis_a.z + rand_v * arc_axis_b.z;
                smoke_puff_spawn_at_pos((s32 *)&arc_origin);
            }
        }
        drag = *delta_time * 40.0f;
        {
            f32 zero = 0.0f;
            f32 out_x;
            vx = pose->vel.x;
            avx = fabsf(vx) - drag;
            if (avx < zero) {
                do {
                    do {
                        avx = zero;
                    } while (0);
                } while (0);
            }
            do {
                out_x = avx;
            } while (0);
            if (vx < zero) {
                goto vel_x_neg;
            }
            do {
                avx = drag;
                if (ai_ctx != NULL) {
                    zero = drag;
                    ai_ctx->ent_id = 1;
                }
                goto vel_x_done;
            } while (0);
        vel_x_neg:
            out_x = -avx;
        vel_x_done:
            pose->vel.x = out_x;
            vz = pose->vel.z;
            avz = fabsf(vz) - drag;
            if (avz < zero) {
                do {
                    do {
                        avz = zero;
                    } while (0);
                } while (0);
            }
            if (vz < zero) {
                avz = -avz;
            }
            pose->vel.z = avz;
        }
        pose->vel.y += 2.0f * *delta_time;
        actor_integrate_vel(actor, *delta_time);
        ground_y = ground_follow_height_default(actor, 0);
        if (ground_y <= pose->pos.y) {
            pose->pos.y = ground_y;
            actor_destroy(actor->actor_id);
        }
        return 1;
    }

    case MISSION_MODE_FALLING_CRASH: {
        MissionSphere *bounds;
        Vec3f center_pos;
        f32 rad_sq;

        pose->pos.x += pose->vel.x * *delta_time;
        pose->pos.z += pose->vel.z * *delta_time;
        pose->pos.y += *delta_time * 20.0f;
        bounds = hob_inst_get_bounds(F5_PTR_GET(actor->model_inst, void));
        center_pos = bounds->pos;
        rad_sq = bounds->rad2;
        state->death_timer -= *delta_time;
        if (state->death_timer < 0.0f || (g_has_heightmap_terrain != 0 && terrain_get_height_raw(pose->pos.x, pose->pos.z, 0) < pose->pos.y)) {
            ColorRGBA blast_color;
            s32 explode_sfx;
            blast_color.r = 0xA2;
            blast_color.g = 0x80;
            blast_color.b = 0;
            blast_color.a = 0xFF;
            explosion_spawn_delayed_burst(&center_pos, 0xA, sqrtf(rad_sq), 0.1f, 0.05f, 0.1f, -1);
            explode_sfx = k_mission_obj_explode_sfx_ids[state->sound_idx];
            if (explode_sfx != -1) {
                sound_play_3d_weapon_sfx(&center_pos, explode_sfx);
            }
            return 0;
        } else {
            explosion_spawn_delayed_burst(&center_pos, (fx_rand_int() + 1) & 3, sqrtf(rad_sq * 0.5f), 0.1f, 0.05f, 0.1f, -1);
            sound_play_3d_weapon_sfx(&center_pos, 0x62);
            return 1;
        }
    }

    case MISSION_MODE_CAPITAL_DEATH:
        state->extra.s.phase_timer.f -= *delta_time;
        if (state->extra.s.phase_timer.f < 0.0f) {
            MissionPose wave_pose;
            Vec3f fx_vec;
            Vec3f center_pos;
            Quat ring_quat;
            MissionPose *cam;
            MissionSphere *bounds;
            s32 explode_sfx;

            cam = camera_get_active(0);
            state->extra.s.phase_timer.f = 0.05f;
            bounds = hob_inst_get_bounds(F5_PTR_GET(actor->model_inst, void));
            center_pos = bounds->pos;
            spark_arc_spawn_simple(actor->actor_id, &fx_vec, 0.7f);
            explosion_spawn(&fx_vec, 0.2f, (state->extra.s.phase_state.count & 3) == 0, 0.0f, -1);
            if (--state->extra.s.phase_state.count == 0) {
                return 0;
            }
            explode_sfx = k_mission_obj_explode_sfx_ids[state->sound_idx];
            if (explode_sfx != -1 && (state->extra.s.phase_state.count & 1)) {
                sound_play_3d_weapon_sfx(&center_pos, explode_sfx);
            }
            switch (state->extra.s.phase_state.count) {
            case CAPITAL_DEATH_STEP_FINISH:
                return 0;
            case CAPITAL_DEATH_STEP_SHOCK_WAVE:
                wave_pose = *F5_PTR_GET(actor->pose, MissionPose);
                wave_pose.pos = center_pos;
                vec3_set(&wave_pose.vel, 1.0f, 0.4f, 1.0f);
                shockwave_spawn_raw(3, &wave_pose, 0, 30.0f, 60.0f, 0.5f);
                return 1;
            case CAPITAL_DEATH_STEP_RING_WAVE:
                if (g_is_cutscene_active != 0) {
                    vec3_cross(&fx_vec, &cam->up, &cam->dir);
                    drive_trig_pair_step(&ring_quat, &fx_vec, 15.0f);
                    quat_rotate_vector(&ring_quat, &cam->up, &fx_vec);
                    center_pos.x -= F5_PTR_GET(actor->pose, MissionPose)->up.x * 3.0f;
                    center_pos.y -= F5_PTR_GET(actor->pose, MissionPose)->up.y * 3.0f;
                    center_pos.z -= F5_PTR_GET(actor->pose, MissionPose)->up.z * 3.0f;
                } else {
                    fx_vec = F5_PTR_GET(actor->pose, MissionPose)->up;
                }
                shockwave_spawn(1, &center_pos, &fx_vec, NULL, 30.0f, 120.0f, 0.8f, 1.0f);
                return 1;
            }
        }
        return 1;

    case MISSION_MODE_DELAYED_POP:
        state->extra.s.phase_timer.f -= *delta_time;
        if (state->extra.s.phase_timer.f <= 0.0f) {
            s32 explode_sfx;
            explosion_spawn(F5_PTR_GET(actor->pose, MissionPose), 0.1f, 1, 0.0f, -1);
            debris_chunks_spawn_random(F5_PTR_GET(actor->pose, MissionPose), 1.0f, 5, 8, 8.0f, 1.0f, 1.0f, 0.4f, 1.0f, 0.3f, 10.0f, 5.0f, 0xA, 0x28, 0xFFFF);
            explode_sfx = k_mission_obj_explode_sfx_ids[state->sound_idx];
            if (explode_sfx != -1) {
                sound_play_3d_weapon_sfx(pose, explode_sfx);
            }
            actor_destroy(actor->actor_id);
            return 1;
        }
        return 1;

    case MISSION_MODE_COMSAT_DESTROY:
        state->extra.s.phase_state.elapsed += *delta_time;
        state->extra.s.phase_timer.f -= *delta_time;
        if (state->extra.s.phase_timer.f <= 0.0f) {
            Vec3f blast_dir, blast_pos;
            Quat roll_quat, yaw_quat, rot_quat;
            s32 i;
            f32 blast_angle;

            state->extra.s.phase_timer.f = 0.3f;
            for (i = 0; i < 20; i++) {
                f32 abs_angle;
                s32 fx_kind;

                blast_angle = 2.0f * (fx_rand_float() - 0.5f) * 90.0f;

                blast_angle = (blast_angle < 0.0f) ? (blast_angle + -12.0f) : (blast_angle + 12.0f);
                quat_from_unit_axis_angle(&roll_quat, &pose->dir, blast_angle);
                quat_from_unit_axis_angle(&yaw_quat, &pose->up, 2.0f * (fx_rand_float() - 0.5f) * 180.0f);
                quat_multiply(&yaw_quat, &roll_quat, &rot_quat);
                quat_rotate_vector(&rot_quat, &k_mission_obj_down_vec, &blast_dir);
                abs_angle = fabsf(blast_angle);
                blast_angle = 98.0f;
                if (abs_angle < 87.0f) {
                    blast_angle = 105.0f;
                }
                blast_pos.x = pose->pos.x + blast_dir.x * blast_angle;
                blast_pos.y = pose->pos.y + blast_dir.y * blast_angle;
                blast_pos.z = pose->pos.z + blast_dir.z * blast_angle;
                if (state->extra.s.phase_state.elapsed < 4.0f) {
                    fx_kind = 0;
                } else if (state->extra.s.phase_state.elapsed < 7.0f) {
                    fx_kind = ((s16)(fx_rand_int() % 100) < 11);
                } else {
                    fx_kind = ((s16)(fx_rand_int() % 100) < 20) ? 2 : ((s16)(fx_rand_int() % 100) < 40);
                }
                if (fx_kind == 1) {
                    goto spawn_ion_flash;
                }
                if (fx_kind == 2) {
                    goto spawn_ion_spark;
                }
                {
                    f32 blast_size = fx_rand_float() * 0.2f + 0.1f;
                    explosion_spawn(&blast_pos, blast_size, (i & 3) == 0, fx_rand_float() * 0.4f, -1);
                }
                continue;
            spawn_ion_flash:
                ion_flash_spawn(&blast_pos, 0.05f, fx_rand_float() * 0.05f + 0.1f, 0);
                continue;
            spawn_ion_spark:
                ion_spark_spawn(&blast_pos, 0.03f, 0);
            }
            if (state->extra.s.phase_state.elapsed > 8.0f && state->extra.s.phase_flags.flags.did_shockwave == 0) {
                ColorRGBA shock_color = { 0xDC, 0xDC, 0xFF, 0xC8 };
                SndDesc blast_sfx;
                state->extra.s.phase_flags.flags.did_shockwave = 1;
                fx_rand_unit_vec(&blast_dir);
                shockwave_spawn(0x8001, pose, &blast_dir, &shock_color, 80.0f, 140.0f, 3.0f, 0.6f);
                shockwave_spawn(1, pose, NULL, NULL, 80.0f, 400.0f, 2.0f, 1.0f);
                blast_sfx.falloff = 0;
                blast_sfx.prio = 0x50;
                blast_sfx.max_dist = 100000.0f;
                blast_sfx.vol = 0x73;
                blast_sfx.sfx_id = 0x88;
                sound_play_3d_oneshot(pose, &blast_sfx);
            }
            if (state->extra.s.phase_state.elapsed > 11.0f && state->extra.s.phase_flags.flags.did_final_blast == 0) {
                MissionPose *cam;
                do {
                    blast_angle = 100.0f;
                    state->extra.s.phase_flags.flags.did_final_blast = 1;
                    shockwave_spawn(2, pose, NULL, NULL, 80.0f, 200.0f, 1.0f, 1.0f);
                } while (0);
                cam = camera_get_active(0);
                blast_pos.x = pose->pos.x - cam->dir.x * blast_angle;
                blast_pos.y = pose->pos.y - cam->dir.y * blast_angle;
                blast_pos.z = pose->pos.z - cam->dir.z * blast_angle;
                explosion_spawn(&blast_pos, 2.0f, 1, 0.0f, -1);
            }
            {
                SndDesc rumble_sfx;
                rumble_sfx.falloff = 0;
                rumble_sfx.prio = 0x50;
                rumble_sfx.max_dist = 100000.0f;
                rumble_sfx.vol = 0x73;
                rumble_sfx.sfx_id = 3;
                sound_play_3d_oneshot(pose, &rumble_sfx);
            }
            return 1;
        }
        return 1;

    case MISSION_MODE_MINISAT_SINK:
        pose->vel.y += *delta_time * 30.0f;
        actor_integrate_vel(actor, *delta_time);
        state->model_scale -= *delta_time * 10.0f;
        if (state->model_scale <= 1.0f) {
            state->model_scale = 1.0f;
        }
        pose_rotate_axis_angle(pose, &state->tumble_axis, *delta_time * 5.0f, 0);
        if (pose->pos.y > 750.0f) {
            pose->pos.y = 750.0f;
            shockwave_spawn_flat(pose, 0, 0, 100.0f, 1.0f);
            shockwave_spawn(0x8002, pose, NULL, NULL, 10.0f, 40.0f, 1.0f, 1.0f);
            return 0;
        }
        state->extra.s.phase_timer.f -= *delta_time;
        if (state->extra.s.phase_timer.f <= 0.0f) {
            Vec3f arc_pos;
            state->extra.s.phase_timer.f = 0.02f;
            spark_arc_spawn_simple(actor->actor_id, &arc_pos, 0.75f);
            explosion_spawn(&arc_pos, 0.1f, 1, 0.0f, -1);
        }
        basis_orthonormalize(pose);
        return 1;

    case MISSION_MODE_MINISAT_SPIN:
        pose->vel.y += *delta_time * 30.0f;
        actor_integrate_vel(actor, *delta_time);
        pose_rotate_axis_angle(pose, &state->tumble_axis, *delta_time * 400.0f, 0);
        state->model_scale -= *delta_time * 30.0f;
        if (state->model_scale <= 1.0f) {
            state->model_scale = 1.0f;
        }
        state->rot_or_spin += *delta_time;
        if (state->rot_or_spin > 2.5f) {
            return 0;
        }
        return 1;

    default:
        return 1;
    }
}

void actor_mission_obj_update_sfx(MissionObjState *sfx_state, MissionPose *pose, MissionSfxCamArg *cam_arg) {
    MissionSfxEntry *sfx_entry;
    Vec3f *cam_pos = F5_PTR_GET(cam_arg->cam_pos, Vec3f);
    Vec3f *obj_pos = &pose->pos;
    f32 dist_sq;
    f32 delta;
    f32 rad_sq;
    s32 sfx_id;

    dist_sq = obj_pos->x - cam_pos->x;
    dist_sq *= dist_sq;
    delta = obj_pos->y - cam_pos->y;
    dist_sq += delta * delta;
    delta = obj_pos->z - cam_pos->z;
    dist_sq += delta * delta;

    sfx_id = k_mission_obj_loop_sfx_ids[sfx_state->sound_idx];
    sfx_entry = &k_actor_sfx_table[sfx_id];
    rad_sq = sfx_entry->max_dist * sfx_entry->max_dist;
    delta = rad_sq;

    if (sfx_state->sfx_active != 0) {
        if ((dist_sq > (rad_sq + 50.0f)) || ((vec3_length(&pose->vel) < 0.05f) && (k_mission_obj_sfx_always_on[sfx_state->sound_idx] == 0))) {
            sfx_state->sfx_active = 0;
            sndRemoveEmitter(sfx_state->sfx_emitter);
        } else {
            sound_emitter_update_actor(sfx_state->sfx_emitter, &pose->pos, &pose->vel, k_mission_obj_loop_sfx_ids[sfx_state->sound_idx]);
        }
    } else if ((dist_sq < delta) && (sfx_id != -1)) {
        if ((u32)(cam_pos = (Vec3f *)(u32)k_mission_obj_sfx_always_on[sfx_state->sound_idx]) != 0) {
            sfx_state->sfx_active = 1;
            sound_emitter_start_actor(sfx_state->sfx_emitter, &pose->pos, &pose->vel, sfx_id);
        } else if ((sfx_state->has_path != 0) && (vec3_length(&pose->vel) > 0.05f)) {
            s32 loop_sfx = k_mission_obj_loop_sfx_ids[sfx_state->sound_idx];
            sfx_state->sfx_active = 1;
            sound_emitter_start_actor(sfx_state->sfx_emitter, &pose->pos, &pose->vel, loop_sfx);
        }
    }
}

void actor_mission_obj_ai_init(MissionObjActor *actor) {
    MissionAiCtx *ai_ctx = (MissionAiCtx *)F5_PTR_GET(actor->ai_ctx, void);
    MissionObjState *state;

    ai_ctx->flags |= MISSION_AI_FLAG_ALERTABLE;
    state = F5_PTR_GET(actor->state, MissionObjState);
    ai_weapon_init_from_script(ai_ctx, &actor_mission_obj_fire_laser, 0, 100.0f, 450.0f, 0);
    switch (ai_get_faction(F5_PTR_GET(actor->ai_ctx, void))) {
    case AI_FACTION_ALLY:
        actor_list_add(g_entity_type_lists.list_ally_a, actor);
        actor_list_add(g_entity_type_lists.list_ally_b, actor);
        break;
    case AI_FACTION_ENEMY:
        actor_list_add(g_entity_type_lists.list_enemy_a, actor);
        actor_list_add(g_entity_type_lists.list_enemy_b, actor);
        break;
    default:
        actor_list_add(g_entity_type_lists.list_neutral_a, actor);
        actor_list_add(g_entity_type_lists.list_neutral_b, actor);
        break;
    }
    actor_list_add(g_entity_type_lists.list_collidable, actor);
    state->mode = 1;
}
