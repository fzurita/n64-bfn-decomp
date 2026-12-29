/* Merged Pure-C TU: overlay/actors/actor_mission_obj (7 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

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
    u8 pad0[0xC];
    Vec3f fwd;
} MissionInitPose;
typedef struct {
    u8 pad0[0x8];
    F5_PTR_CELL(MissionInitPose) pose;
    F5_PTR_CELL(void) model_inst;
    u8 pad10[4];
    s32 actor_id;
} MissionInitActor;
typedef struct {
    u8 pad0[0x6C];
    s32 script_var_tag;
} MissionInitDef;
typedef struct {
    u32 flash_ids[8];
    u8 flash_pts[0x60];
    Vec3f orbit_dir;
    s32 timer;
    f32 angle;
} MissionSphereData;
typedef struct {
    u8 pad0[0x14];
    u8 mtx[0x30];
} MissionWheelNode;
typedef struct {
    F5_PTR_CELL(MissionInitDef) spawn_def;
    u8 pad4[0x4A];
    u8 mode;
    u8 pad4F[3];
    s16 special_kind;
    s32 sound_idx;
    u8 pad58[0xAC];
    union {
        struct {
            u8 var_idx;
            u8 cur_alpha;
            u8 beam_stage;
        } beam;
        F5_PTR_CELL(void) ptr;
        Vec3f vec;
        struct {
            s32 w0;
            s32 w1;
            s32 w2;
        } words;
    } extra;
    F5_PTR_CELL(MissionInitPose) aux_ptr;
} MissionInitState;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} MissionUpdVec3f;
typedef struct {
    MissionUpdVec3f v;
    u8 pad[0x34];
} Vec3Pad;
typedef struct {
    f32 w;
    f32 x;
    f32 y;
    f32 z;
    u8 pad[0x30];
} QuatPad;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} ColorRGBA;
typedef struct {
    ColorRGBA c;
    u8 pad[0x3C];
} ColorRGBAPad;
typedef struct {
    MissionUpdVec3f pos;
    MissionUpdVec3f dir;
    MissionUpdVec3f up;
    MissionUpdVec3f vel;
    u8 pad[0x10];
} PhysPad;
typedef struct {
    MissionUpdVec3f pos;
    MissionUpdVec3f dir;
    MissionUpdVec3f up;
    MissionUpdVec3f vel;
} Phys;
typedef struct {
    u8 pad00[0x0E];
    u16 sector_id;
} ModelInst;
typedef struct {
    u8 pad00[0x08];
    F5_PTR_CELL(Phys) pose;
    F5_PTR_CELL(ModelInst) model_inst;
    u8 pad10[0x04];
    s32 actor_id;
} Obj;
typedef struct {
    F5_PTR_CELL(PhysPad) pose;
    s32 actor_id;
    ColorRGBA color;
    f32 size_min;
    f32 speed_max;
    f32 alpha_scale;
    f32 life_min;
    f32 life_max;
    s32 count;
    f32 spread_x;
    f32 spread_y;
    f32 spread_z;
    f32 gravity;
    u8 pad34[0x0C];
} ParticleParams;
typedef struct {
    s32 ids[8];
    MissionUpdVec3f pts[8];
    MissionUpdVec3f dir;
    f32 timer;
    f32 angle;
} ShieldState;
typedef struct {
    u8 pad00[0x04];
    F5_PTR_CELL(void) ai_ctx;
    u8 pad08[0x4A];
    s16 special_kind;
    s32 sound_idx;
    u8 visible;
    u8 pad59[0x07];
    f32 model_scale;
    u8 pad64[0xA0];
    union {
        f32 f;
        F5_PTR_CELL(ShieldState) shield;
        struct {
            u8 var_idx;
            u8 cur_alpha;
            u8 beam_stage;
            u8 pad107;
        } beam;
    } extra;
    union {
        s32 puff_id;
        F5_PTR_CELL(MissionWheelNode) node;
    } wheel;
    F5_PTR_CELL(void) wheel_attach;
    f32 rot_angle;
} VehicleData;
typedef struct {
    f32 life;
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    s32 vel_x;
    f32 vel_y;
    s32 vel_z;
    s32 acc_x;
    s32 acc_y;
    s32 acc_z;
    f32 drag_xz;
    f32 drag_y;
    s32 rot_x;
    s32 rot_y;
    f32 fade_in;
    s16 flag_3c;
    s16 flag_3e;
    f32 scale_start;
    s32 scale_v0;
    s32 scale_v1;
    f32 scale_end;
    s32 alpha_start;
    f32 alpha_mid;
    f32 alpha_end;
    s32 color_idx;
    s32 reserved_60;
    s32 tex_ptr;
    s32 pal_ptr;
    s8 tex_frames;
    s8 pal_size;
    u8 pad6E[2];
    f32 size_min;
    f32 size_max;
    s16 blend_mode;
    u8 pad7A[2];
    s32 flags;
    s16 count;
    u8 pad82[2];
} SmokePuffParams;
typedef struct {
    f32 x, y, z, w;
} Quat;
typedef struct {
    MissionUpdVec3f pos;
    MissionUpdVec3f dir;
    MissionUpdVec3f up;
    MissionUpdVec3f vel;
} MissionDeathPose;
typedef struct {
    u8 pad0[0xE];
    u16 sector_id;
} MissionDeathModel;
typedef struct {
    u8 pad0[0x4E];
    s8 mode;
    u8 pad4F[3];
    s16 special_kind;
    s32 sound_idx;
    u8 pad58[0xAC];
    union {
        f32 f;
        F5_PTR_CELL(MissionDeathPose) p;
    } death_timer;
    union {
        s8 b;
        s32 w;
    } death_sub;
    s8 flag_shock;
    s8 flag_blast;
    u8 pad10E[2];
    s32 spin_timer;
    f32 roll_angle;
    s32 smoke_timer;
    MissionUpdVec3f tumble_axis;
} MissionDeathState;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(MissionDeathPose) pose;
    F5_PTR_CELL(MissionDeathModel) model_inst;
    F5_PTR_CELL(void) ai_ctx;
    s32 actor_id;
} MissionDeathActor;
typedef struct {
    u8 pad0[8];
    u16 weapon_type;
} MissionDeathHitArg;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} MissionHdrVec3f;
typedef struct {
    u8 pad00[0x3C];
    f32 model_scale;
    u8 pad40[0x10];
    f32 bound_radius;
    u8 pad54[0x10];
    s32 coll_boxes;
} ModelRes;
typedef struct {
    u8 pad00[0x04];
    u8 world_mtx[0x30];
} MissionMtxBuf;
typedef struct {
    F5_PTR_CELL(ModelRes) model_def;
    F5_PTR_CELL(void) lod_info;
    u16 flags;
    u8 has_shadow;
    u8 pad0B[0x03];
    u16 sector_id;
    u8 pad10[0x0C];
    F5_PTR_CELL(MissionMtxBuf) mtx_buf;
} MissionModelInst;
typedef struct {
    u8 pad00[0x24];
    MissionHdrVec3f vel;
} ObjVel8;
typedef struct {
    u8 pad00[0x234];
    MissionHdrVec3f pos;
} ObjPhys;
typedef struct {
    u16 start_frame;
    u16 end_frame;
    s16 loop_flag;
    u8 pad06[0x0A];
} AnimEntry;
typedef struct {
    u8 pad00[0x24];
    f32 max_height;
} ShadowObj;
typedef struct {
    u16 obj_type;
    u8 pad02[0x02];
    s32 attacker_id;
    u16 weapon_type;
    u8 pad0A[0x12];
    s32 hit_sfx;
    u8 pad20[0x08];
    f32 scale;
    u8 pad2C[0x20];
    F5_PTR_CELL(char) model_name;
    u8 lod_data[0x30];
    union {
        s32 sound_offset;
        f32 scale_extra;
    } extra_cfg;
    union {
        s32 sound_idx;
        s32 initial_clip;
    } variant_cfg;
    u8 pad88[0x02];
    u16 clip_start;
    u8 pad8C[0x02];
    u16 clip_end;
    f32 anim_fps;
    f32 anim_ref_speed;
    u8 pad98[0x1C8];
    f32 dt;
} MissionEventArg;
typedef struct {
    u8 pad00[0xE4];
    f32 lead_factor;
    u8 padE8[0x04];
    f32 homing_str;
    f32 turn_rate;
} MissionFireSpawnDef;
typedef struct {
    union {
        F5_PTR_CELL(MissionEventArg) p;
        F5_PTR_CELL(char) c;
        u16 u;
    } spawn_def;
    F5_PTR_CELL(ObjPhys) ai_ctx;
    u8 sfx_emitter[0x44];
    u8 sfx_active;
    u8 pad4D;
    u8 mode;
    u8 is_animated;
    s8 has_path;
    u8 is_shielded;
    s16 special_kind;
    s32 sound_idx;
    s8 visible;
    u8 pad59[0x03];
    f32 bound_radius;
    f32 model_scale;
    f32 scale_extra;
    f32 death_timer;
    u8 anim_player[0x18];
    f32 anim_fps;
    u8 pad88[0x14];
    AnimEntry anim_clips[5];
    s32 light_state;
    F5_PTR_CELL(ShadowObj) shadow;
    s8 wingman_slot;
    u8 padF5[0x07];
    s32 hit_warned;
    s32 hit_reported;
    u8 pad104[0x24];
    s32 shield_hit_fx;
} MissionObjState;
typedef struct {
    u8 pad00[0x04];
    F5_PTR_CELL(MissionObjState) state;
    F5_PTR_CELL(ObjVel8) pose;
    F5_PTR_CELL(MissionModelInst) model_inst;
    F5_PTR_CELL(void) ai_ctx;
    s32 actor_id;
} MissionObjActor;
typedef struct {
    u8 pad00[0x1B8];
    s32 player_ids[2];
} MissionCraftMgr;
typedef struct {
    u8 raw[0x40];
} MissionFirePose;
typedef struct {
    s16 msg_type;
    u8 pad2[2];
    union {
        struct {
            s32 target_id;
            u8 pad8[8];
            f32 turn_rate;
            f32 homing_str;
        } s;
        u8 raw[0x3C];
    } u;
} MissionProjMsg;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} MissionStateVec3f;
typedef struct {
    f32 w;
    f32 x;
    f32 y;
    f32 z;
} MissionStateQuat;
typedef struct {
    MissionStateVec3f pos;
    MissionStateVec3f fwd;
    MissionStateVec3f up;
    MissionStateVec3f vel;
} MissionStatePose;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;
typedef struct {
    s16 sfx_id;
    u8 vol;
    u8 prio;
    f32 max_dist;
    s32 falloff;
} SndDesc;
typedef struct {
    u8 pad0[8];
    u32 flags;
    u8 padC[0x220];
    s32 ent_id;
    F5_PTR_CELL(MissionFireSpawnDef) spawn_def;
    MissionStatePose pose;
} MissionStateAiCtx;
typedef struct {
    F5_PTR_CELL(MissionFireSpawnDef) spawn_def;
    F5_PTR_CELL(MissionStateAiCtx) ai_ctx;
    u8 pad8[0x46];
    u8 mode;        /* 0x4E */
    u8 pad4F[0x5];
    s32 sound_idx;  /* 0x54 */
    u8 pad58[0x8];
    f32 model_scale;/* 0x60 */
    f32 scale_extra;
    f32 death_timer;/* 0x68 */
    u8 pad6C[0x80];
    f32 homing_str;
    f32 turn_rate;
    u8 padF4[0x10];
    union {
        f32 timer;
        s32 i;
        F5_PTR_CELL(void) p;
    } phase_timer;  /* 0x104 */
    union {
        u8 count;
        f32 elapsed;
    } phase_state;  /* 0x108 */
    u8 did_shockwave;/* 0x10C */
    u8 did_final_blast;/* 0x10D */
    u8 pad10E[2];
    f32 spin_timer; /* 0x110 */
    f32 roll_angle; /* 0x114 */
    f32 smoke_timer;/* 0x118 */
    MissionStateVec3f tumble_axis;/* 0x11C */
} MissionStateObj;
typedef struct {
    MissionStateVec3f pos;
    f32 rad2;
} MissionStateSphere;
typedef struct {
    u8 pad0[0x8];
    F5_PTR_CELL(MissionStatePose) pose;
    F5_PTR_CELL(void) model_inst;
    u8 pad10[0x4];
    s32 actor_id;   /* 0x14 */
} MissionStateActor;
typedef struct {
    u8 pad0[0xC];
    MissionStateVec3f fwd;      /* 0x0C */
    MissionStateVec3f up;       /* 0x18 */
} MissionStateCam;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} MissionSfxVec3f;
typedef struct {
    MissionSfxVec3f pos;
    u8 pad0C[0x18];
    MissionSfxVec3f vel;
} MissionSfxPose;
typedef struct {
    f32 dt;
    F5_PTR_CELL(MissionSfxVec3f) cam_pos;
} MissionSfxCamArg;
typedef struct {
    s32 sfx_hdr;
    f32 max_dist;
    u8 pad8[0x10];
} MissionSfxEntry;
typedef struct {
    u8 pad0[0x8];
    u8 sfx_emitter[0x44];
    u8 sfx_active;
    u8 pad4D[3];
    u8 has_path;
    u8 pad51[3];
    s32 sound_idx;
} MissionSfxState;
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
} MissionEntityLists;

extern s32 g_script_vars[];
extern MissionUpdVec3f k_mission_obj_rot_axes[];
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
extern MissionStateVec3f k_mission_obj_down_vec;
extern s32 k_mission_obj_loop_sfx_ids[];
extern u8 k_mission_obj_sfx_always_on[];
extern MissionSfxEntry k_actor_sfx_table[];
extern MissionEntityLists g_entity_type_lists;

extern s32 cloud_puff_spawn(MissionInitPose *, s32, f32, f32, f32);
extern s32 hob_inst_find_node_by_name(void *, const char *, s32 *);
extern MissionSphereData *heap_alloc(s32, s32);
extern f32 math_acos_via_asin_complement(f32);
extern f32 float_fmod_wrap(f32, f32);
extern void quat_rotate_vector(void *, MissionUpdVec3f *, MissionUpdVec3f *);
extern void vec3_cross(MissionUpdVec3f *, MissionUpdVec3f *, MissionUpdVec3f *);
extern f32 three_component_dot_product(MissionUpdVec3f *, MissionUpdVec3f *);
extern f32 fcos(f32);
extern f32 fsin(f32);
extern void hob_inst_get_hardpoint(ModelInst *, char *, s32, PhysPad *, void *, s32);
extern void actor_destroy(s32);
extern void actor_ai_on_death(void *);
extern void hob_node_build_xform_mtx(void *, void *, s32, f32, f32, f32);
extern void hob_node_compute_pivot_world_pos(MissionUpdVec3f *, void *, void *);
extern f32 fx_rand_float(void);
extern void craft_wake_spawn(s32, PhysPad *, f32, f32, f32, f32, f32, s32, f32);
extern void wake_ripple_spawn_random(ParticleParams *, u16);
extern void tex_anim_get_slot0_uv(f32 *, f32 *);
extern void tex_anim_set_slot3_alpha(u8);
extern void particle_emitter_create(void *, s32, s32);
extern void explosion_cluster_spawn(MissionDeathPose *, f32, s32, s32, f32, f32);
extern s32 surface_type_class(u32);
extern s32 fx_rand_int(void);
extern void dust_cloud_emitter_spawn(MissionDeathPose *, s32, f32, f32, f32, f32);
extern void water_spray_spawn_at_actor(s32, MissionUpdVec3f *);
extern void actor_local_to_world_pos(s32, MissionUpdVec3f *, F5_RET_ABI(void *, s32));
extern void model_asset_load_by_name(const char *);
extern MissionModelInst *hob_inst_create(const char *, s32);
extern s32 model_flares_attach(MissionModelInst *);
extern s32 string_compare_strlen_bound(const char *, const char *);
extern void actor_ai_create(F5_PTR_CELL(ObjPhys) *, MissionObjActor *, MissionEventArg *, s32, void *, s32);
extern s32 ai_path_init_from_script(ObjPhys *, MissionEventArg *);
extern void actor_ai_update_sector(ObjPhys *);
extern void ai_path_set_hover_height(ObjPhys *, f32);
extern void ai_path_set_wave_motion(ObjPhys *, s32, f32, f32, f32);
extern void anim_extract_clips(const char *, AnimEntry *, s32);
extern void anim_player_init(void *, AnimEntry *);
extern void anim_player_play_clip(void *, s32, s32, f32, f32, f32);
extern void pose_to_mtx34_scaled(void *, ObjVel8 *, f32);
extern void model_apply_lighting(MissionModelInst *, s32 *, s32, s32);
extern ShadowObj *shadow_slot_acquire(f32, f32, s32, s32, s32);
extern void wingman_speech_init_slot(s8 *, s32);
extern void wingman_speech_release_voice(s8 *);
extern void sndRemoveEmitter(void *);
extern void shadow_slot_release(ShadowObj *);
extern void actor_ai_destroy(F5_PTR_CELL(ObjPhys) *);
extern void model_flares_detach(MissionModelInst *);
extern void hob_inst_destroy(MissionModelInst *);
extern void anim_player_update(void *, f32);
extern void ai_movement_update(ObjPhys *, f32);
extern s32 actor_ai_check_active(ObjPhys *);
extern void dsphere_hit_ripples_update(s32 *, MissionEventArg *);
extern s32 hob_inst_submit_visible(MissionEventArg *, MissionModelInst *, s32, f32, s32);
extern s32 hob_inst_submit_scaled_visible(MissionEventArg *, MissionModelInst *, ObjVel8 *, f32, f32, s32);
extern void shadow_slot_submit(MissionEventArg *, ObjVel8 *, ShadowObj *, u16);
extern s32 model_update_ambient_tint(MissionModelInst *, f32, s32 *, void *, void *);
extern s32 model_update_dynamic_lighting(MissionModelInst *, s32);
extern void model_flares_submit(MissionEventArg *, MissionModelInst *);
extern void dsphere_hit_ripples_submit(s32 *, ObjVel8 *, MissionEventArg *);
extern void anim_player_apply(void *, MissionModelInst *);
extern void weapon_hit_fx_spawn(MissionEventArg *, s32);
extern void dsphere_hit_ripple_spawn(s32 *, ObjVel8 *, f32, MissionEventArg *);
extern s32 ai_apply_damage(ObjPhys *, MissionEventArg *);
extern void ai_movement_stop(ObjPhys *);
extern f32 ai_get_hp_percent(ObjPhys *);
extern void wingman_speech_on_friendly_fire(s8 *);
extern void c_memcpy(void *, void *, s32);
extern void ai_turn_toward_lead_target(void *, void *, f32, f32);
extern s32 ai_check_line_of_fire(void *, void *, s32, f32 *);
extern s32 ai_get_target_id(void *);
extern s32 ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
extern void ai_apply_aim_spread(void *, void *, s32);
extern void ai_acquire_target(MissionStateAiCtx *, s32, s32, f32);
extern s32 ai_is_target_in_alt_cone(MissionStateAiCtx *, F5_RET_ABI(void *, s32));
extern void ai_update_weapon(MissionStateAiCtx *, f32, f32, s32);
extern void spark_arc_spawn_between(s32, MissionStateVec3f *, MissionStateVec3f *, MissionStateVec3f *, f32);
extern void actor_integrate_vel(MissionStateActor *, f32);
extern f32 ground_follow_height_default(MissionStateActor *, s32);
extern MissionStateSphere *hob_inst_get_bounds(void *);
extern f32 terrain_get_height_raw(f32, f32, s32);
extern void explosion_spawn_delayed_burst(MissionStateVec3f *, s32, f32, f32, f32, f32, s32);
extern MissionStateCam *camera_get_active(s32);
extern void spark_arc_spawn_simple(s32, MissionStateVec3f *, f32);
extern void explosion_spawn(void *, f32, s32, f32, s32);
extern void drive_trig_pair_step(MissionStateQuat *, MissionStateVec3f *, f32);
extern void shockwave_spawn(s32, void *, MissionStateVec3f *, Color4 *, f32, f32, f32, f32);
extern void ion_spark_spawn(MissionStateVec3f *, f32, s32);
extern void sound_play_3d_oneshot(void *, SndDesc *);
extern void basis_orthonormalize(MissionStatePose *);
extern f32 vec3_length(void *);
extern void sound_emitter_update_actor(void *, void *, void *, s32);
extern void sound_emitter_start_actor(void *, void *, void *, s32);
extern s32 actor_list_add();
extern F5_RET_ABI(s16, s32) ai_get_faction();
extern void ai_weapon_init_from_script(void *, void *, s32, f32, f32, f32);
s32 actor_mission_obj_update_state(MissionStateObj *state, f32 *delta_time);
void actor_mission_obj_update_sfx(MissionSfxState *sfx_state, MissionSfxPose *pose, MissionSfxCamArg *cam_arg);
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

void actor_mission_obj_init_special(MissionInitActor *actor, MissionInitState *state) {
    if (state->special_kind == 0) {
        if (state->sound_idx == 3) {
            goto clear_extra_ptr;
        } else if (state->sound_idx == 6) {
            state->extra.words.w1 = cloud_puff_spawn(F5_PTR_GET(actor->pose, MissionInitPose), actor->actor_id, 0.2f, 0.5f, -1.0f);
            F5_PTR_SET(state->extra.ptr, void, NULL);
            state->mode = 4;
        }
    } else {
        switch (state->special_kind) {
        case MISSION_SPECIAL_CONVOY_WHEEL:
            state->extra.words.w1 = hob_inst_find_node_by_name(F5_PTR_GET(actor->model_inst, void), "Wheel", &state->extra.words.w2);
            F5_PTR_SET(state->aux_ptr, MissionInitPose, NULL);
        clear_extra_ptr:
            F5_PTR_SET(state->extra.ptr, void, NULL);
            break;
        case MISSION_SPECIAL_CONTROL_SPHERE: {
            MissionSphereData *sphere_data;
            u32 i;
            state->mode = 5;
            sphere_data = heap_alloc(0x94, 0);
            F5_PTR_SET(state->extra.ptr, void, sphere_data);
            sphere_data->timer = 0;
            for (i = 0; i < 8; i++) {
                sphere_data->flash_ids[i] = INVALID_IDX_U16;
            }
            set_vec3(&sphere_data->orbit_dir, 0.0f, 0.0f, 1.0f);
            sphere_data->angle = 0.0f;
            break;
        }
        case MISSION_SPECIAL_TRACTOR_BEAM: {
            s32 var_tag;
            s32 is_var;
            u8 var_idx;
            state->mode = 5;
            var_tag = F5_PTR_GET(state->spawn_def, MissionInitDef)->script_var_tag;
            is_var = (var_tag != 0 && (var_tag & INVALID_IDX_U16) != INVALID_IDX_U16 && (var_tag >> 16) == MISSION_SCRIPT_REF_VAR);
            var_idx = is_var ? (var_tag & MISSION_SCRIPT_VAR_IDX_MASK) : 0;
            if (var_idx != 0) {
                state->extra.beam.var_idx = var_idx;
            }
            state->extra.beam.beam_stage = 0;
            state->extra.beam.cur_alpha = 0x80;
            break;
        }
        case MISSION_SPECIAL_MINISAT_ROT:
            F5_PTR_SET(state->aux_ptr, MissionInitPose, NULL);
            state->extra.vec = F5_PTR_GET(actor->pose, MissionInitPose)->fwd;
            break;
        }
    }
}

static inline void vec3_scale(MissionUpdVec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void vec3_add(MissionUpdVec3f *a, MissionUpdVec3f *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void vec3_madd(MissionUpdVec3f *dst, MissionUpdVec3f *src, f32 s) {
    f32 tx = s * src->x;
    f32 ty = s * src->y;
    f32 tz = s * src->z;
    dst->x += tx;
    dst->y += ty;
    dst->z += tz;
}

static inline void vec3_assign(MissionUpdVec3f *dst, MissionUpdVec3f *src) {
    *dst = *src;
}

void actor_mission_obj_update_special(Obj *actor, VehicleData *vehicle_data, f32 delta_time) {

    PhysPad wake_pose;
    Vec3Pad ring_pos;
    ParticleParams ripple_params;
    Vec3Pad right_vec;
    PhysPad wheel_pose;
    QuatPad yaw_quat;
    QuatPad pitch_quat;
    QuatPad rot_quat;
    Vec3Pad rot_axis;
    Vec3Pad prev_dir;
    Vec3Pad flash_pos;
    ColorRGBAPad flash_color;
    Vec3Pad spawn_offset;
    f32 axis_len_sq;
    f32 pitch_angle;

    if (vehicle_data->visible == 0) {
        return;
    }

    if (vehicle_data->special_kind == 0) {
        switch (vehicle_data->sound_idx) {
            case MISSION_SND_CLASS_WATERCRAFT:
                vehicle_data->extra.f -= delta_time;
                if (vehicle_data->extra.f <= 0.0f) {
                    Phys *pose;
                    f32 vx, vz, raw_spd, spd;
                    pose = F5_PTR_GET(actor->pose, Phys);
                    vehicle_data->extra.f = 0.1f;
                    vx = pose->vel.x;
                    vz = pose->vel.z;
                    raw_spd = sqrtf(vx * vx + vz * vz) / 5.0f;
                    spd = (raw_spd < 1.0f) ? raw_spd : 1.0f;
                    if (spd > 0.0f) {
                        s32 i;
                        for (i = 0; i < 2; i++) {
                            ((char *)"wkX")[2] = i + '1';
                            hob_inst_get_hardpoint(F5_PTR_GET(actor->model_inst, ModelInst), (char *)"wkX", 0, &wake_pose, 0, 0);
                            wake_pose.dir.x = -wake_pose.dir.x;
                            wake_pose.dir.y = -wake_pose.dir.y;
                            wake_pose.dir.z = -wake_pose.dir.z;
                            wake_pose.pos.x += wake_pose.dir.x * 0.1f;
                            wake_pose.pos.y += wake_pose.dir.y * 0.1f;
                            wake_pose.pos.z += wake_pose.dir.z * 0.1f;
                            wake_pose.vel = F5_PTR_GET(actor->pose, Phys)->vel;
                            craft_wake_spawn(actor->actor_id, &wake_pose, -0.1f, 4.0f, 100.0f,
                                          spd * (fx_rand_float() * 0.4f + 1.6f), 0.2f, 0, 1.0f);
                        }
                    }
                }
                break;

            case MISSION_SND_CLASS_HOVER_RING:
                if (vehicle_data->wheel.puff_id != INVALID_IDX_U16) {
                    vehicle_data->extra.f -= delta_time;
                    if (vehicle_data->extra.f <= 0.0f) {
                        f32 ring_ang, ring_radius, ring_scale;
                        vehicle_data->extra.f = fx_rand_float() * 0.04 + 0.01f;
                        ring_ang = (fx_rand_float() - 0.5f) * 2.0f * 180.0f * DEG2RAD_F;
                        ring_pos.v.x = fsin(ring_ang);
                        ring_pos.v.z = fcos(ring_ang);
                        ring_pos.v.y = 0.0f;
                        ring_radius = fx_rand_float() * 1.4f + 0.7f;
                        vec3_scale(&ring_pos.v, ring_radius);
                        vec3_add(&ring_pos.v, &F5_PTR_GET(actor->pose, Phys)->pos);
                        ring_pos.v.y -= 1.3f;
                        ring_scale = fx_rand_float() * 0.2f + 0.3f;
                        shockwave_spawn_flat(&ring_pos.v, 0, 0, ring_scale, fx_rand_float() * 0.6f + 0.6f);
                    }
                }
                break;
        }
    } else {
        switch (vehicle_data->special_kind) {

        case MISSION_SPECIAL_CONVOY_WHEEL: {
            f32 vx = F5_PTR_GET(actor->pose, Phys)->vel.x;
            f32 vz = F5_PTR_GET(actor->pose, Phys)->vel.z;
            f32 spd = sqrtf(vx * vx + vz * vz);
            vehicle_data->rot_angle = float_fmod_wrap(vehicle_data->rot_angle + spd * 20.0f * delta_time, 360.0f);
            hob_node_build_xform_mtx(F5_PTR_GET(vehicle_data->wheel.node, MissionWheelNode)->mtx, F5_PTR_GET(vehicle_data->wheel_attach, void), 0, -vehicle_data->rot_angle, 0, 0);
            vehicle_data->extra.f -= delta_time;
            if (vehicle_data->extra.f <= 0.0f) {
                f32 rand_val, lateral_ofs;
                s32 ripple_count;
                vehicle_data->extra.f = 0.1f;
                spd /= 5.0f;
                if (spd > 1.0f) {
                    spd = 1.0f;
                }
                hob_node_compute_pivot_world_pos(&wheel_pose.pos, F5_PTR_GET(vehicle_data->wheel.node, MissionWheelNode), F5_PTR_GET(vehicle_data->wheel_attach, void));
                wheel_pose.vel = F5_PTR_GET(actor->pose, Phys)->vel;
                wheel_pose.dir = F5_PTR_GET(actor->pose, Phys)->dir;
                wheel_pose.up = F5_PTR_GET(actor->pose, Phys)->up;
                vec3_cross(&right_vec.v, &wheel_pose.up, &wheel_pose.dir);
                rand_val = fx_rand_float();
                lateral_ofs = (rand_val - 0.5f) * 2.0f * 0.5f;
                vec3_madd(&wheel_pose.pos, &right_vec.v, lateral_ofs);
                vec3_madd(&wheel_pose.pos, &wheel_pose.up, 0.8f);
                vec3_madd(&wheel_pose.pos, &wheel_pose.dir, 1.6f);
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
                wake_ripple_spawn_random(&ripple_params, F5_PTR_GET(actor->model_inst, ModelInst)->sector_id);
            }
            break;
        }

        case MISSION_SPECIAL_CONTROL_SPHERE: {
            ShieldState *shield = F5_PTR_GET(vehicle_data->extra.shield, ShieldState);
            prev_dir.v = shield->dir;
            tex_anim_get_slot0_uv(&axis_len_sq, &pitch_angle);
            shield->angle = float_fmod_wrap(shield->angle + delta_time * 32.0f * 0.6666f, 360.0f);
            pitch_angle = fsin(pitch_angle * PI_F * 2.0f) * 80.0f * 0.25f;
            quat_from_unit_axis_angle(&yaw_quat, &k_mission_obj_rot_axes[0], -shield->angle);
            quat_from_unit_axis_angle(&pitch_quat, &k_mission_obj_rot_axes[1], pitch_angle);
            quat_multiply(&pitch_quat, &yaw_quat, &rot_quat);
            quat_rotate_vector(&rot_quat, &k_mission_obj_rot_axes[-1], &shield->dir);
            vec3_cross(&rot_axis.v, &prev_dir.v, &shield->dir);
            axis_len_sq = rot_axis.v.x * rot_axis.v.x + rot_axis.v.y * rot_axis.v.y + rot_axis.v.z * rot_axis.v.z;
            if (axis_len_sq > 0.0001f) {
                u32 i;
                axis_len_sq = 1.0f / sqrtf(axis_len_sq);
                rot_axis.v.x *= axis_len_sq;
                rot_axis.v.y *= axis_len_sq;
                rot_axis.v.z *= axis_len_sq;
                quat_from_unit_axis_angle(&rot_quat, &rot_axis.v, math_acos_via_asin_complement(three_component_dot_product(&prev_dir.v, &shield->dir)) * RAD2DEG_F);
                for (i = 0; i < 8; i++) {
                    if (shield->ids[i] != INVALID_IDX_U16) {
                        if (actor_get_entry(shield->ids[i]) == 0) {
                            shield->ids[i] = 0xFFFF;
                        } else {
                            quat_rotate_vector(&rot_quat, &shield->pts[i], &shield->pts[i]);
                            flash_pos.v.x = F5_PTR_GET(actor->pose, Phys)->pos.x + shield->pts[i].x;
                            flash_pos.v.y = F5_PTR_GET(actor->pose, Phys)->pos.y + shield->pts[i].y;
                            flash_pos.v.z = F5_PTR_GET(actor->pose, Phys)->pos.z + shield->pts[i].z;
                            actor_send_msg(shield->ids[i], ACTOR_MSG_CUSTOM_CMD, &flash_pos.v);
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
                        fx_rand_unit_vec(&spawn_offset.v);
                        scale = vehicle_data->model_scale * 0.92f;
                        vec3_scale(&spawn_offset.v, scale);
                        __builtin_memcpy(&shield->pts[i], &spawn_offset.v, sizeof(MissionUpdVec3f));
                        vec3_add(&spawn_offset.v, &F5_PTR_GET(actor->pose, Phys)->pos);
                        shield->ids[i] = ion_flash_spawn(&spawn_offset.v, 0.02f, 0.06f, &flash_color.c);
                        break;
                    }
                }
            }
            break;
        }

        case MISSION_SPECIAL_TRACTOR_BEAM: {
            s32 step = 1;
            u8 target_alpha;
            s32 stage = g_script_vars[vehicle_data->extra.beam.var_idx & MISSION_SCRIPT_VAR_IDX_MASK];
            vehicle_data->extra.beam.beam_stage = stage;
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
            if (vehicle_data->extra.beam.cur_alpha != target_alpha) {
                s32 next_alpha = vehicle_data->extra.beam.cur_alpha - step;
                if (next_alpha >= 0) {
                    vehicle_data->extra.beam.cur_alpha = next_alpha;
                } else {
                    vehicle_data->extra.beam.cur_alpha = target_alpha;
                }
                tex_anim_set_slot3_alpha(vehicle_data->extra.beam.cur_alpha);
                if (vehicle_data->extra.beam.cur_alpha == 0) {
                    actor_ai_on_death(F5_PTR_GET(vehicle_data->ai_ctx, void));
                    actor_destroy(actor->actor_id);
                }
            }
            break;
        }

        case MISSION_SPECIAL_MINISAT_ROT: {
            typedef union {
                f32 f;
                F5_PTR_CELL(Phys) p;
            } AliasFP;
            f32 delta = delta_time * 90.0f;
            ((AliasFP *)&vehicle_data->rot_angle)->f = float_fmod_wrap(vehicle_data->rot_angle + delta, 360.0f);
            {
                Phys *pose = F5_PTR_GET(((AliasFP *)&actor->pose)->p, Phys);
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

static __inline__ void mission_vec3_set(MissionUpdVec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void mission_vec3_zero(MissionUpdVec3f *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void mission_vec3_scale(MissionUpdVec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void actor_mission_obj_start_death(MissionDeathActor *actor, MissionDeathState *state, MissionDeathHitArg *hit_arg) {

    MissionUpdVec3f side_axis;
    Quat tumble_quat;
    MissionDeathPose wave_pose;
    MissionUpdVec3f spray_scale;
    MissionDeathPose base_pose;
    Quat sink_quat;
    MissionDeathPose *pose = F5_PTR_GET(actor->pose, MissionDeathPose);

    if (state->special_kind == 0) {
        switch (state->sound_idx) {
        case MISSION_SND_CLASS_SMALL_CRAFT:
            explosion_cluster_spawn(pose, 1.0f, 3, 5, 0.01f, 0.015f);
            state->mode = 7;
            state->death_timer.f = 0.2f;
            break;
        case MISSION_SND_CLASS_CAPITAL:
            state->mode = 6;
            state->death_timer.f = 0.0f;
            state->death_sub.b = 0x78;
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
                state->smoke_timer = 0;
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
                              (F5_PTR_GET(actor->model_inst, MissionDeathModel) != NULL) ? F5_PTR_GET(actor->model_inst, MissionDeathModel)->sector_id : 0xFFFF);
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
        state->death_timer.f = 0.0f;
        state->death_sub.w = 0;
        state->flag_blast = 0;
        state->flag_shock = 0;
        break;
    }
    case MISSION_SPECIAL_CONVOY_WHEEL: {
        s32 explode_sfx;
        state->mode = 3;
        state->roll_angle = 90.0f;
        state->smoke_timer = 0;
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
        F5_PTR_SET(state->death_timer.p, MissionDeathPose, NULL);
        base_pose = *F5_PTR_GET(actor->pose, MissionDeathPose);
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
        MissionUpdVec3f *vel = &pose->vel;
        state->mode = 10;
        explosion_cluster_spawn(pose, 10.0f, 3, 5, 0.2f, 0.3f);
        fx_rand_unit_vec(vel);
        mission_vec3_scale(vel, 160.0f);
        fx_rand_unit_vec(&state->tumble_axis);
        state->spin_timer = 0;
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
            state->has_path = (ai_path_init_from_script(F5_PTR_GET(state->ai_ctx, ObjPhys), event_data) != 0);
            actor_ai_update_sector(F5_PTR_GET(state->ai_ctx, ObjPhys));
            if (state->sound_idx == 3) {
                f32 wave_amp, wave_period;
                ai_path_set_hover_height(F5_PTR_GET(state->ai_ctx, ObjPhys), 0.01f);
                wave_amp = fx_rand_float() * 0.3f + 0.3f;
                wave_period = fx_rand_float() + 1.2f;
                ai_path_set_wave_motion(F5_PTR_GET(state->ai_ctx, ObjPhys), 1, wave_amp, wave_period, fx_rand_float());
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
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor->model_inst, MissionModelInst)->mtx_buf, MissionMtxBuf)->world_mtx, F5_PTR_GET(actor->pose, ObjVel8), state->model_scale);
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
            actor_mission_obj_init_special((MissionInitActor *)actor, (MissionInitState *)state);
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
                ObjVel8 *pose = F5_PTR_GET(actor->pose, ObjVel8);
                MissionEventArg *spawn_def = F5_PTR_GET(state->spawn_def.p, MissionEventArg);
                f32 spd = sqrtf(pose->vel.x * pose->vel.x + pose->vel.y * pose->vel.y + pose->vel.z * pose->vel.z) / spawn_def->anim_ref_speed;
                if (spd > 4.0f) {
                    spd = 4.0f;
                }
                state->anim_fps = spawn_def->anim_fps * spd;
                anim_player_update(state->anim_player, *(f32 *)event_data);
            }
            ai_movement_update(F5_PTR_GET(state->ai_ctx, ObjPhys), *(f32 *)event_data);
            actor_mission_obj_update_sfx((MissionSfxState *)state, (MissionSfxPose *)F5_PTR_GET(actor->pose, ObjVel8), (MissionSfxCamArg *)event_data);
            if (actor_mission_obj_update_state((MissionStateObj *)state, (f32 *)event_data) == 0 || actor_ai_check_active(F5_PTR_GET(state->ai_ctx, ObjPhys)) == 0) {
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
                pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor->model_inst, MissionModelInst)->mtx_buf, MissionMtxBuf)->world_mtx, F5_PTR_GET(actor->pose, ObjVel8), state->model_scale);
                is_visible = hob_inst_submit_visible(event_data, F5_PTR_GET(actor->model_inst, MissionModelInst), 0, state->bound_radius, 3);
            } else {
                is_visible = hob_inst_submit_scaled_visible(event_data, F5_PTR_GET(actor->model_inst, MissionModelInst), F5_PTR_GET(actor->pose, ObjVel8), state->model_scale, state->model_scale + state->scale_extra, 3);
            }
            if (F5_PTR_GET(state->shadow, ShadowObj) != NULL && (is_visible != 0 || g_is_indoor_sector_level == 0)) {
                shadow_slot_submit(event_data, F5_PTR_GET(actor->pose, ObjVel8), F5_PTR_GET(state->shadow, ShadowObj), F5_PTR_GET(actor->model_inst, MissionModelInst)->sector_id);
            }
            if (is_visible != 0) {
                model_update_dynamic_lighting(F5_PTR_GET(actor->model_inst, MissionModelInst), model_update_ambient_tint(F5_PTR_GET(actor->model_inst, MissionModelInst), event_data->dt, &state->light_state, 0, 0));
                if (F5_PTR_GET(actor->model_inst, MissionModelInst)->has_shadow != 0) {
                    model_flares_submit(event_data, F5_PTR_GET(actor->model_inst, MissionModelInst));
                }
                if (state->shield_hit_fx != 0) {
                    dsphere_hit_ripples_submit(&state->shield_hit_fx, F5_PTR_GET(actor->pose, ObjVel8), event_data);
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
                dsphere_hit_ripple_spawn(&state->shield_hit_fx, F5_PTR_GET(actor->pose, ObjVel8), state->bound_radius * 2.0f, event_data);
            }
            if (state->mode == 1) {
                if (ai_apply_damage(F5_PTR_GET(state->ai_ctx, ObjPhys), event_data) != 0) {
                    state->mode = 2;
                    state->death_timer = 5.0f;
                    ai_movement_stop(F5_PTR_GET(state->ai_ctx, ObjPhys));
                    sound_play_3d_weapon_sfx(&F5_PTR_GET(state->ai_ctx, ObjPhys)->pos, 0x5C);
                    actor_mission_obj_start_death((MissionDeathActor *)actor, (MissionDeathState *)state, (MissionDeathHitArg *)event_data);
                    return 1;
                }
                if (state->wingman_slot != -1) {
                    if (event_data->weapon_type < MISSION_DMG_COLLISION && event_data->weapon_type != PROJ_LASER_SCRIPT) {
                        if (is_player_id(&g_player_craft_mgr, event_data->attacker_id) != 0) {
                            if (ai_get_hp_percent(F5_PTR_GET(state->ai_ctx, ObjPhys)) < 50.0f) {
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
                ai_apply_damage(F5_PTR_GET(state->ai_ctx, ObjPhys), event_data);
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
    MissionStateObj *state = (MissionStateObj *)F5_PTR_GET(actor->state, MissionObjState);
    MissionStateAiCtx *ai_ctx;
    f32 lead_factor;
    s32 proj_type;
    s32 proj_id;
    s32 fire_sfx;

    c_memcpy(&fire_pose, F5_PTR_GET(actor->pose, ObjVel8), 0x30);
    ai_ctx = F5_PTR_GET(state->ai_ctx, MissionStateAiCtx);
    lead_factor = F5_PTR_GET(ai_ctx->spawn_def, MissionFireSpawnDef)->lead_factor;
    if (lead_factor > 0.0f) {
        ai_turn_toward_lead_target(ai_ctx, &fire_pose, 100.0f, lead_factor);
    }
    ai_apply_aim_spread(F5_PTR_GET(state->ai_ctx, MissionStateAiCtx), &fire_pose, 0);
    if (ai_check_line_of_fire(F5_PTR_GET(state->ai_ctx, MissionStateAiCtx), &fire_pose, 0, &range_dist) != 0) {
        proj_type = PROJ_LASER_ENEMY_0;
        if (F5_PTR_GET(state->ai_ctx, MissionStateAiCtx)->flags & MISSION_AI_FLAG_ENEMY_LASER) {
            proj_type = PROJ_LASER_ENEMY_1;
        }
        proj_id = ai_fire_projectile(F5_PTR_GET(state->ai_ctx, MissionStateAiCtx), proj_type, &fire_pose, &k_mission_obj_laser_scale, 1, 100.0f, range_dist);
        fire_sfx = k_mission_obj_fire_sfx_ids[state->sound_idx];
        if (fire_sfx != -1) {
            sound_play_3d_weapon_sfx(&fire_pose, fire_sfx);
        }
        if (proj_id != INVALID_IDX_U16) {
            proj_msg.msg_type = 0;
            proj_msg.u.s.target_id = ai_get_target_id(F5_PTR_GET(state->ai_ctx, MissionStateAiCtx));
            lead_factor = F5_PTR_GET(state->spawn_def, MissionFireSpawnDef)->homing_str;
            proj_msg.u.s.homing_str = lead_factor;
            if (lead_factor >= 1.0f) {
                f32 turn_rate = F5_PTR_GET(state->spawn_def, MissionFireSpawnDef)->turn_rate;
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

static inline void vec3_set(MissionStateVec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

s32 actor_mission_obj_update_state(MissionStateObj *state, f32 *delta_time) {

    MissionStateAiCtx *ai_ctx = F5_PTR_GET(state->ai_ctx, MissionStateAiCtx);
    MissionStatePose *pose = &ai_ctx->pose;
    MissionStateActor *actor = actor_get_entry(ai_ctx->ent_id);

    switch (state->mode) {
    case MISSION_MODE_ACTIVE:
        ai_acquire_target(F5_PTR_GET(state->ai_ctx, MissionStateAiCtx), 5, 0, *delta_time);
        if (ai_is_target_in_alt_cone(F5_PTR_GET(state->ai_ctx, MissionStateAiCtx), 0) != 0) {
            ai_update_weapon(F5_PTR_GET(state->ai_ctx, MissionStateAiCtx), *delta_time, 0, 0);
        }
        /* fallthrough */
    case MISSION_MODE_HOVER_IDLE:
    case MISSION_MODE_SHIELDED_PROP:
        actor_mission_obj_update_special((Obj *)actor, (VehicleData *)state, *delta_time);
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
                MissionStateVec3f arc_origin, arc_axis_a, arc_axis_b;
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
        MissionStateSphere *bounds;
        MissionStateVec3f center_pos;
        f32 rad_sq;

        pose->pos.x += pose->vel.x * *delta_time;
        pose->pos.z += pose->vel.z * *delta_time;
        pose->pos.y += *delta_time * 20.0f;
        bounds = hob_inst_get_bounds(F5_PTR_GET(actor->model_inst, void));
        center_pos = bounds->pos;
        rad_sq = bounds->rad2;
        state->death_timer -= *delta_time;
        if (state->death_timer < 0.0f || (g_has_heightmap_terrain != 0 && terrain_get_height_raw(pose->pos.x, pose->pos.z, 0) < pose->pos.y)) {
            Color4 blast_color;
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
        state->phase_timer.timer -= *delta_time;
        if (state->phase_timer.timer < 0.0f) {
            MissionStatePose wave_pose;
            MissionStateVec3f fx_vec;
            MissionStateVec3f center_pos;
            MissionStateQuat ring_quat;
            MissionStateCam *cam;
            MissionStateSphere *bounds;
            s32 explode_sfx;

            cam = camera_get_active(0);
            state->phase_timer.timer = 0.05f;
            bounds = hob_inst_get_bounds(F5_PTR_GET(actor->model_inst, void));
            center_pos = bounds->pos;
            spark_arc_spawn_simple(actor->actor_id, &fx_vec, 0.7f);
            explosion_spawn(&fx_vec, 0.2f, (state->phase_state.count & 3) == 0, 0.0f, -1);
            if (--state->phase_state.count == 0) {
                return 0;
            }
            explode_sfx = k_mission_obj_explode_sfx_ids[state->sound_idx];
            if (explode_sfx != -1 && (state->phase_state.count & 1)) {
                sound_play_3d_weapon_sfx(&center_pos, explode_sfx);
            }
            switch (state->phase_state.count) {
            case CAPITAL_DEATH_STEP_FINISH:
                return 0;
            case CAPITAL_DEATH_STEP_SHOCK_WAVE:
                wave_pose = *F5_PTR_GET(actor->pose, MissionStatePose);
                wave_pose.pos = center_pos;
                vec3_set(&wave_pose.vel, 1.0f, 0.4f, 1.0f);
                shockwave_spawn_raw(3, &wave_pose, 0, 30.0f, 60.0f, 0.5f);
                return 1;
            case CAPITAL_DEATH_STEP_RING_WAVE:
                if (g_is_cutscene_active != 0) {
                    vec3_cross((MissionUpdVec3f *)&fx_vec, (MissionUpdVec3f *)&cam->up, (MissionUpdVec3f *)&cam->fwd);
                    drive_trig_pair_step(&ring_quat, &fx_vec, 15.0f);
                    quat_rotate_vector(&ring_quat, (MissionUpdVec3f *)&cam->up, (MissionUpdVec3f *)&fx_vec);
                    center_pos.x -= F5_PTR_GET(actor->pose, MissionStatePose)->up.x * 3.0f;
                    center_pos.y -= F5_PTR_GET(actor->pose, MissionStatePose)->up.y * 3.0f;
                    center_pos.z -= F5_PTR_GET(actor->pose, MissionStatePose)->up.z * 3.0f;
                } else {
                    fx_vec = F5_PTR_GET(actor->pose, MissionStatePose)->up;
                }
                shockwave_spawn(1, &center_pos, &fx_vec, NULL, 30.0f, 120.0f, 0.8f, 1.0f);
                return 1;
            }
        }
        return 1;

    case MISSION_MODE_DELAYED_POP:
        state->phase_timer.timer -= *delta_time;
        if (state->phase_timer.timer <= 0.0f) {
            s32 explode_sfx;
            explosion_spawn(F5_PTR_GET(actor->pose, MissionStatePose), 0.1f, 1, 0.0f, -1);
            debris_chunks_spawn_random(F5_PTR_GET(actor->pose, MissionStatePose), 1.0f, 5, 8, 8.0f, 1.0f, 1.0f, 0.4f, 1.0f, 0.3f, 10.0f, 5.0f, 0xA, 0x28, 0xFFFF);
            explode_sfx = k_mission_obj_explode_sfx_ids[state->sound_idx];
            if (explode_sfx != -1) {
                sound_play_3d_weapon_sfx(pose, explode_sfx);
            }
            actor_destroy(actor->actor_id);
            return 1;
        }
        return 1;

    case MISSION_MODE_COMSAT_DESTROY:
        state->phase_state.elapsed += *delta_time;
        state->phase_timer.timer -= *delta_time;
        if (state->phase_timer.timer <= 0.0f) {
            MissionStateVec3f blast_dir, blast_pos;
            MissionStateQuat roll_quat, yaw_quat, rot_quat;
            s32 i;
            f32 blast_angle;

            state->phase_timer.timer = 0.3f;
            for (i = 0; i < 20; i++) {
                f32 abs_angle;
                s32 fx_kind;

                blast_angle = 2.0f * (fx_rand_float() - 0.5f) * 90.0f;

                blast_angle = (blast_angle < 0.0f) ? (blast_angle + -12.0f) : (blast_angle + 12.0f);
                quat_from_unit_axis_angle(&roll_quat, &pose->fwd, blast_angle);
                quat_from_unit_axis_angle(&yaw_quat, &pose->up, 2.0f * (fx_rand_float() - 0.5f) * 180.0f);
                quat_multiply(&yaw_quat, &roll_quat, &rot_quat);
                quat_rotate_vector(&rot_quat, (MissionUpdVec3f *)&k_mission_obj_down_vec, (MissionUpdVec3f *)&blast_dir);
                abs_angle = fabsf(blast_angle);
                blast_angle = 98.0f;
                if (abs_angle < 87.0f) {
                    blast_angle = 105.0f;
                }
                blast_pos.x = pose->pos.x + blast_dir.x * blast_angle;
                blast_pos.y = pose->pos.y + blast_dir.y * blast_angle;
                blast_pos.z = pose->pos.z + blast_dir.z * blast_angle;
                if (state->phase_state.elapsed < 4.0f) {
                    fx_kind = 0;
                } else if (state->phase_state.elapsed < 7.0f) {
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
            if (state->phase_state.elapsed > 8.0f && state->did_shockwave == 0) {
                Color4 shock_color = { 0xDC, 0xDC, 0xFF, 0xC8 };
                SndDesc blast_sfx;
                state->did_shockwave = 1;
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
            if (state->phase_state.elapsed > 11.0f && state->did_final_blast == 0) {
                MissionStateCam *cam;
                do {
                    blast_angle = 100.0f;
                    state->did_final_blast = 1;
                    shockwave_spawn(2, pose, NULL, NULL, 80.0f, 200.0f, 1.0f, 1.0f);
                } while (0);
                cam = camera_get_active(0);
                blast_pos.x = pose->pos.x - cam->fwd.x * blast_angle;
                blast_pos.y = pose->pos.y - cam->fwd.y * blast_angle;
                blast_pos.z = pose->pos.z - cam->fwd.z * blast_angle;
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
        state->phase_timer.timer -= *delta_time;
        if (state->phase_timer.timer <= 0.0f) {
            MissionStateVec3f arc_pos;
            state->phase_timer.timer = 0.02f;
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
        state->spin_timer += *delta_time;
        if (state->spin_timer > 2.5f) {
            return 0;
        }
        return 1;

    default:
        return 1;
    }
}

void actor_mission_obj_update_sfx(MissionSfxState *sfx_state, MissionSfxPose *pose, MissionSfxCamArg *cam_arg) {
    MissionSfxEntry *sfx_entry;
    MissionSfxVec3f *cam_pos = F5_PTR_GET(cam_arg->cam_pos, MissionSfxVec3f);
    MissionSfxVec3f *obj_pos = &pose->pos;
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
        if ((u32)(cam_pos = (MissionSfxVec3f *)(u32)k_mission_obj_sfx_always_on[sfx_state->sound_idx]) != 0) {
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
    MissionStateAiCtx *ai_ctx = (MissionStateAiCtx *)F5_PTR_GET(actor->ai_ctx, void);
    MissionStateObj *state;

    ai_ctx->flags |= MISSION_AI_FLAG_ALERTABLE;
    state = (MissionStateObj *)F5_PTR_GET(actor->state, MissionObjState);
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
