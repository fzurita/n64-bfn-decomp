/* Merged Pure-C TU: overlay/actors/actor_bdroid (8 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "f5_shared_types.h"
#include "actor_messages.h"
#include "script_vm_ops.h"
#include "bfn_vec3f.h"

typedef enum BdroidState {
    BDROID_STATE_IDLE     = 1,
    BDROID_STATE_COMBAT   = 2,
    BDROID_STATE_RETURN   = 3,
    BDROID_STATE_WALK_ALT = 4,
    BDROID_STATE_MARCH    = 5,
    BDROID_STATE_HOLD     = 6,
    BDROID_STATE_DYING    = 7,
    BDROID_STATE_ALERT    = 8,
    BDROID_STATE_DEAD     = 9
} BdroidState;

typedef enum BdroidDeathFxType {
    BDROID_FX_STATIC_SINGLE = 0,
    BDROID_FX_KNOCK_SINGLE  = 1,
    BDROID_FX_HEADLESS      = 2,
    BDROID_FX_SPARK_BURST   = 3,
    BDROID_FX_DELAYED_BURST = 4
} BdroidDeathFxType;

typedef enum BdroidDeathSfxSlot {
    BDROID_DEATH_SFX_0 = 0,
    BDROID_DEATH_SFX_1 = 1,
    BDROID_DEATH_SFX_2 = 2,
    BDROID_DEATH_SFX_3 = 3
} BdroidDeathSfxSlot;

enum {
    BDROID_ANIM_FLAG_LOOP = 0x10000,
    BDROID_ANIM_FLAG_DONE = 0x20000,
    BDROID_DMG_COLLISION  = 0x0E
};

typedef struct {
    Vec3f v;
    u8 pad[0x34];
} Vec3Pad;
typedef struct {
    f32 m00;
    f32 m04;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 dir_x;
    f32 dir_y;
    f32 dir_z;
    f32 up_x;
    f32 up_y;
    f32 up_z;
} BdroidJointBias;
typedef struct {
    u8 pad00[0x14];
    F5_PTR_CELL(u16) node_count_ptr;
    u8 pad18[0x24];
    f32 model_scale;
    u8 pad40[0x10];
    f32 bound_radius;
} ModelDef;
typedef struct {
    u8 pad00[0x10];
    f32 shadow_max_dist_sq;
} BdroidLodInfo;
typedef struct {
    u32 header;
    u8 mtx34[0x30];
} BdroidMtxBuf;
typedef struct {
    u8 header[0x14];
    u8 mtx34[0x30];
} BdroidBoneNode;
typedef struct {
    F5_PTR_CELL(ModelDef) model_def;
    F5_PTR_CELL(BdroidLodInfo) lod_info;
    u16 flags;
    u8 pad0A[0x04];
    u16 sector_id;
    u8 pad10[0x0C];
    F5_PTR_CELL(BdroidMtxBuf) mtx_buf;
    u8 pad20[0x14];
    F5_PTR_CELL(BdroidJointBias) joint_bias;
    u8 pad38[0x08];
    s32 anim_data;
    u8 pad44[0x10];
    BdroidBoneNode bone_nodes[1];
} ModelInst;
typedef struct {
    u8 pad00[0x47];
    u8 color_a;
} BdroidSpawnLight;
typedef struct {
    Vec3f pos;
    Vec3f dir;
    u8 pad18[0x0C];
    Vec3f vel;
} Phys;
typedef struct {
    u8 pad00[0x230];
    F5_PTR_CELL(BdroidSpawnLight) spawn_light;
    Phys phys;
} ObjSub;
typedef struct {
    u8 pad00[0x20];
    s32 alpha_scale;
    u8 pad24[0x04];
    f32 fade_rate;
} ShadowObj;
typedef struct {
    u8 pad00[0x10];
    Vec3f pos;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    f32 scale_x;
    u8 pad2C[0x7C];
    u32 init_mode;
    u8 padAC[0x04];
    s32 is_red;
    s32 is_standing;
    s32 is_kneeling;
    u8 padBC[0x04];
    f32 turn_rate;
} SpawnArg;
typedef struct {
    u8 pad00[0x04];
    F5_PTR_CELL(Vec3f) cam_pos;
    u8 pad08[0x258];
    f32 dt;
} RenderArg;
typedef struct {
    s32 proj_id;
    F5_PTR_CELL(void) attacker_id;
    u16 weapon_type;
    u16 damage;
    u8 pad0C[0x10];
    s32 hit_sfx;
} HitArg;
typedef struct {
    u8 cmd_type;
    u8 cmd_mode;
} Event7Arg;
typedef struct {
    u8 pad00[0x08];
    F5_PTR_CELL(Vec3f) alert_pos;
    u8 pad0C[0x04];
    u8 from_combat;
} Event1000Arg;
typedef struct {
    F5_PTR_CELL(ModelInst) model_inst;
    F5_PTR_CELL(SpawnArg) spawn_def;
    F5_PTR_CELL(ObjSub) ai_ctx;
    s32 anim_flags;
    u8 pad10[0x04];
    u16 anim_clip;
    u8 pad16[0x0E];
    f32 anim_fps;
    u8 pad28[0x14];
    u8 sfx_emitter[0x44];
    u8 sfx_active;
    u8 march_sfx;
    u8 state;
    u8 pad83[0x02];
    u8 hp_gn1;
    u8 visible;
    u8 in_radar_list;
    u8 is_static_pose;
    u8 pad89[0x03];
    f32 bound_radius;
    f32 model_scale;
    f32 walk_speed_scale;
    u8 pad98[0x1C];
    f32 fire_timer;
    u8 padB8[0x04];
    s32 light_state;
    F5_PTR_CELL(ShadowObj) shadow;
    s16 unused_c4;
} DroidObj;
typedef struct {
    u8 pad00[0x04];
    F5_PTR_CELL(DroidObj) state;
    F5_PTR_CELL(Phys) pose;
    F5_PTR_CELL(ModelInst) model_inst;
    u8 pad10[0x04];
    s32 actor_id;
} Obj;
typedef struct {
    u8 pad00[0x04];
    s32 list_enemy_a;
    u8 pad08[0x3C];
    s32 list_collidable;
    s32 list_enemy_b;
    u8 pad4C[0x48];
    s32 list_extra;
} BdroidEntityLists;
typedef struct {
    u8 pad00[0x92];
    s16 clip_end_override;
} BdroidAnimTable;
typedef struct {
    f32 time;
    F5_PTR_CELL(ModelInst) model;
} AnimCacheEntry;
typedef struct {
    f32 x, y, z;
} BdroidStateVec3f;
typedef struct {
    u8 pad0[0xC];
    BdroidStateVec3f fwd;
} BdroidStatePose;
typedef struct {
    u8 pad0[0x48];
    u8 alert_lvl;
} BdroidStateDef;
typedef struct {
    u8 pad0[0x230];
    F5_PTR_CELL(BdroidStateDef) spawn_def;
    BdroidStatePose pose;
    u8 pad24C[0x25];
    u8 ai_alert_lvl;
} BdroidStateAiCtx;
typedef struct {
    u8 pad0[0x8];
    F5_PTR_CELL(BdroidStateAiCtx) ai_ctx;
    u8 anim_player[0x75];
    u8 march_sfx;
    u8 state;
    u8 next_state;
    u8 prev_state;
    u8 pad85[3];
    u8 is_static_pose;
    u8 pad89[0xF];
    union {
        struct {
            f32 idle_timer;
            u8 idle_playing;
        } s;
        BdroidStateVec3f vec;
    } u98;
    f32 turn_angle;
    f32 turn_delta;
    f32 turn_t;
    f32 turn_rate;
    f32 fire_timer;
    f32 aim_spread;
} BdroidStateObj;
typedef struct {
    Vec3f pos;
    f32 radSq;
} Sphere;
typedef struct {
    f32 m[3][3];
} Mat3f;
typedef struct {
    Vec3f x;
    Vec3f y;
    Vec3f z;
    Vec3f pos;
} Pose;
typedef struct {
    u8 pad00[0x08];
    s32 flags;
    u8 pad0C[0x220];
    s32 actor_id;
    u8 pad230[0x04];
    Phys phys;
} BdroidUpdAiCtx;
typedef struct {
    u8 pad00[0xAC];
    f32 aggro_dist;
} ObjSpawn;
typedef struct {
    F5_PTR_CELL(void) model_inst;
    F5_PTR_CELL(ObjSpawn) spawn_def;
    F5_PTR_CELL(BdroidUpdAiCtx) ai_ctx;
    s32 anim_flags;
    u8 pad10[0x0C];
    f32 anim_frame;
    u8 pad20[0x62];
    u8 state;
    u8 next_state;
    u8 pad84;
    u8 hp_gn1;
    u8 visible;
    u8 pad87;
    u8 is_static_pose;
    u8 pad89[0x0F];
    union {
        struct {
            f32 timer;
            u8 playing;
        } idle;
        Vec3f base_dir;
        struct {
            u8 stagger_loops;
            u8 fall_started;
            u8 knock_slide;
            u8 knock_air;
        } death;
    } phase_data;
    f32 turn_angle;
    f32 turn_delta;
    f32 turn_t;
    f32 turn_rate;
    f32 fire_timer;
    f32 aim_spread;
} BdroidUpdState;
typedef struct {
    u8 pad00[0xA0];
    u16 knock_clip_start;
    u16 knock_clip_end;
} BdroidUpdAnimTable;
typedef struct {
    u8 pad00[0x6C];
    F5_PTR_CELL(Vec3f) pos;
} PlayerPtr;
typedef struct {
    u8 pad00[0x1B0];
    F5_PTR_CELL(PlayerPtr) player0;
    u8 pad1B4[0x04];
    s32 player0_id;
} BdroidCraftMgr;
typedef struct {
    s32 attacker_id;
    s32 sender_id;
    F5_PTR_CELL(Vec3f) sender_pos;
    s32 index;
    s8 from_combat;
} Msg1000;
typedef struct {
    f32 x, y, z;
} BdroidFxVec3f;
typedef struct {
    BdroidFxVec3f v;
    u8 pad[0x34];
} BdroidFxWorkBuf;
typedef struct {
    u8 pad0[0xE];
    u16 sector_id;
} BdroidFxModel;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(BdroidFxModel) model_inst;
} BdroidFxActor;
typedef struct {
    f32 rot[9];
    Vec3f pos;
} BdroidKillPose;
typedef struct {
    u8 pad00[0x234];
    Phys phys;
} BdroidKillAiCtx;
typedef struct {
    F5_PTR_CELL(void) model_inst;
    u8 pad04[0x04];
    F5_PTR_CELL(BdroidKillAiCtx) ai_ctx;
    s32 anim_flags;
    u8 pad10[0x71];
    s8 march_sfx;
    s8 state;
    u8 pad83[0x05];
    u8 is_static_pose;
    u8 pad89[0x0F];
    s8 headless_steps;
    s8 fall_done;
    s8 slide_knock;
    s8 fly_knock;
    s8 idle_playing;
} BdroidKillState;
typedef struct {
    u8 pad00[0x58];
    Vec3f bound_center;
} NodeInner;
typedef struct {
    F5_PTR_CELL(NodeInner) model_def;
    u8 pad04[0x0A];
    u16 sector_id;
    u8 pad10[0x14];
    u8 world_mtx[0x30];
} BdroidKillModel;
typedef struct {
    u8 pad00[0x0C];
    F5_PTR_CELL(BdroidKillModel) model_inst;
    u8 pad10[0x04];
    s32 actor_id;
    u8 pad18[0x07];
    u8 list_count;
    s32 list_ids[8];
} BdroidKillActor;
typedef struct {
    u8 pad00[0x08];
    u16 weapon_type;
    u8 pad0A[0x02];
    Vec3f knock;
    u8 pad18[0x04];
    s32 hit_sfx;
} BdroidKillHitArg;
typedef struct {
    u8 pad00[0x08];
    s32 child_ptr;
    F5_PTR_CELL(s32) mesh_ptr;
} DagNode;
typedef struct {
    u8 pad00[0x28];
    s32 list_prop;
} BdroidKillLists;
typedef struct {
    f32 x, y, z;
    u8 padC[0x18];
    f32 vx, vy, vz;
} BdroidStepPose;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(BdroidStepPose) pose;
    F5_PTR_CELL(BdroidKillModel) model_inst;
} BdroidStepActor;
typedef struct {
    u8 pad0[0x22C];
    s32 sender_id;
    u8 pad230[0x4];
    F5_PTR_CELL(void) sender_pos;
} BdroidAlertState;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(BdroidAlertState) ai_ctx;
} BdroidStepState;
typedef struct {
    s32 attacker_id;
    s32 sender_id;
    F5_PTR_CELL(void) sender_pos;
    s32 index;
    s8 from_combat;
    u8 pad11[0x2F];
} BdroidAlertMsg;
typedef struct {
    f32 x, y, z;
} BdroidSfxVec3f;
typedef struct {
    s32 sfx_hdr;
    f32 max_dist;
} BdroidSfxEntry;
typedef struct {
    u8 pad0[0x3C];
    u8 sfx_emitter[0x44];
    u8 sfx_active;
    u8 march_sfx;
} BdroidSfxState;
typedef struct {
    BdroidSfxVec3f pos;
    u8 basis[0x18];
    BdroidSfxVec3f vel;
} BdroidSfxPose;
typedef struct {
    f32 dt;
    F5_PTR_CELL(BdroidSfxVec3f) listener_pos;
} BdroidSfxEvent;

extern u8 g_current_level_id;
extern u8 g_is_low_ram_4mb;
extern s32 g_entity_list_enemy_radar;
extern s32 g_frame_count;
extern s32 g_bdroid_idle_frame;
extern u8 g_bdroid_idle_prev_cnt;
extern u8 g_bdroid_idle_cur_cnt;
extern AnimCacheEntry g_bdroid_walk_pose_cache[8];
extern u8 g_bdroid_walk_cache_cnt;
extern s32 g_bdroid_walk_cache_frame;
extern f32 g_inactivity_timer;
extern BdroidCraftMgr g_player_craft_mgr;
extern s32 g_entity_list_units;
extern u8 g_is_indoor_sector_level;
extern s32 k_sfx_bdroid_march;

extern void c_memcpy(void *, void *, s32);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern void sndRemoveEmitter(void *);
extern ModelInst *hob_model_find(const char *);
extern ModelInst *hob_inst_create(const char *, s32);
extern void hob_inst_destroy(ModelInst *);
extern s32 hob_inst_submit_visible(void *, ModelInst *, s32, f32, s32);
extern void hob_inst_get_hardpoint_count(ModelInst *, const char *, s32 *);
extern void actor_destroy(s32);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void pose_to_mtx34_vec_scale(void *, void *, Vec3f *);
extern void pose_set_euler(void *, f32, f32, f32);
extern s32 ai_apply_damage(ObjSub *, HitArg *);
extern void ai_weapon_init_from_script(ObjSub *, s32, s32, f32, f32, f32);
extern s32 ai_path_init_from_script(ObjSub *, SpawnArg *);
extern void ai_movement_update(ObjSub *, f32);
extern void actor_ai_create(ObjSub **, Obj *, SpawnArg *, s32, void *, s32);
extern void actor_ai_destroy(ObjSub **);
extern void actor_ai_update_sector(ObjSub *);
extern s32 actor_ai_check_active(ObjSub *);
extern s32 model_asset_load_by_name(const char *);
extern void anim_extract_clips(const char *, BdroidAnimTable *, s32);
extern void anim_player_update(s32 *, f32);
extern void anim_player_init(s32 *, BdroidAnimTable *);
extern void anim_player_apply(s32 *, ModelInst *);
extern ShadowObj *shadow_slot_acquire(f32, f32, s32, s32, s32);
extern void shadow_slot_submit(void *, Phys *, ShadowObj *, u16);
extern void shadow_slot_release(ShadowObj *);
extern s32 fx_rand_int(void);
extern s32 model_update_ambient_tint(ModelInst *, f32, s32 *, void *, void *);
extern s32 model_update_dynamic_lighting(ModelInst *, s32);
extern void model_apply_lighting(ModelInst *, s32 *, Phys *, BdroidSpawnLight *);
extern void anim_player_play_clip(void *, s32, s32, f32, f32, f32);
extern s32 anim_player_get_clip_len(void *, s32);
extern s32 ai_has_valid_target(BdroidUpdAiCtx *);
extern void rot_matrix_angle_fill_b(Mat3f *, f32);
extern void math_scalar_util_4(Mat3f *, void *, void *);
extern void hob_inst_get_hardpoint_indexed(void *, s32, s32, s32 *, Pose *, void *, s32);
extern s32 ai_aim_weapon_at_target(BdroidUpdAiCtx *, Pose *, f32, f32, f32);
extern Vec3f *ai_get_target_pose(BdroidUpdAiCtx *, s32);
extern f32 vec3_length(Vec3f *);
extern void weapon_fire_projectile(s32, s32, Pose *, Vec3f *, s32, f32, f32);
extern Sphere *hob_inst_get_bounds(void *);
extern void explosion_spawn(BdroidFxVec3f *, f32, s32, f32, s32);
extern f32 fx_rand_float(void);
extern void random_cone_dir_offset(void *, s32, f32, s32, s32, s32, s32);
extern void debris_chunk_spawn(BdroidFxVec3f *, void *, f32, f32, f32, s32);
extern void explosion_cluster_spawn(BdroidFxVec3f *, f32, s32, s32, f32, f32);
extern void fx_rand_unit_vec(BdroidFxVec3f *);
extern void spark_burst_spawn(BdroidFxVec3f *, f32, f32, f32, f32, void *, s32, f32);
extern void explosion_spawn_delayed_burst(BdroidFxVec3f *, s32, f32, f32, f32, f32, s32);
extern s32 actor_list_remove(s32, BdroidKillActor *);
extern DagNode *hob_inst_find_node_by_name(BdroidKillModel *, const char *, s32);
extern void hob_node_compute_world_mtx(BdroidKillPose *, DagNode *);
extern s32 static_obj_raycast(void *, void *, void *, f32);
extern void sector_coll_slide_move(u16, void *, void *, void *, f32, void *, s32);
extern void sound_emitter_start_actor(void *, void *, void *, s32);
extern void sound_emitter_update_actor(void *, void *, void *, s32);
void actor_bdroid_set_state(BdroidStateObj *state_obj, u8 new_state);
s32 actor_bdroid_update_state(BdroidUpdState *state_obj, f32 *event_data);
void actor_bdroid_spawn_death_fx(BdroidFxActor *actor_obj, BdroidFxVec3f *position, f32 scale, u32 effect_type);
void actor_bdroid_on_killed(BdroidKillState *state_obj, BdroidKillActor *actor_obj, BdroidKillHitArg *event_data);
s32 actor_bdroid_step_knockback(BdroidStepState *state_obj, f32 delta_time);
void actor_bdroid_alert_nearby(BdroidStepState *state_obj, s32 attacker_id, s32 from_combat);
void actor_bdroid_update_sfx(BdroidSfxState *sfx_state, BdroidSfxPose *pose, BdroidSfxEvent *event_data);

extern u8 g_entity_type_lists[];
extern u8 g_bdroid_anim_clips[];
extern f32 vec3_normalize(void *);
extern u32 actor_list_add(u32, void *);
extern s32 ai_movement_set_mode(void *, u8);
extern s32 ai_acquire_target(void *, u32, u32, f32);
extern f32 ai_get_dist_to_target(void *, void *);
extern s32 sound_play_3d_weapon_sfx(s32, s32);
extern f32 math_scalar_util_2(void *, void *);
extern void *actor_get_entry(u32);
extern s32 spatial_find_nearby_same_class(void *, s32, void *, f32, s32);
extern s32 actor_send_msg(u32, s32, s32);
extern void math_scalar_util_5(void *, void *, void *);
extern s32 sector_coll_raycast(u16, void *, void *, void *, u16);

static inline s32 vec3_is_zero(Vec3f *v) {
    if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f) {
        return 1;
    }
    return 0;
}

static inline f32 vec3_dist_sq(Vec3f *a, Vec3f *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

static inline void vec3_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

s32 actor_bdroid_handler(Obj *actor_obj, u16 msg_id, void *event_data) {

    Vec3Pad scale_vec;
    Vec3Pad to_alert;
    Vec3Pad cross;
    s32 i;
    DroidObj *droid = F5_PTR_GET(actor_obj->state, DroidObj);

    switch (msg_id) {
        case ACTOR_MSG_PRELOAD: {
            SpawnArg *sp = (SpawnArg *)event_data;
            if (g_is_low_ram_4mb != 0) {
                sp->is_red = 0;
                if (g_current_level_id == LEVEL_BATTLE_FOR_NABOO_THEED && sp->is_standing == 0 && sp->is_kneeling == 0) {
                    sp->is_standing = 1;
                }
            }
            if (sp->is_standing != 0 || sp->is_kneeling != 0) {
                if (model_asset_load_by_name("bdroid_st") > 0) {
                    ModelInst *m;
                    m = hob_model_find("bdroid_st");
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->pos_y = -0.693211f;
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->pos_x = 0.0960617f;
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->pos_z = 0.174952f;
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->dir_x = -0.116881f;
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->dir_y = 0.157542f;
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->dir_z = 0.980571f;
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->up_x = 0.338297f;
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->up_y = 0.934608f;
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->up_z = -0.109835f;

                    m = hob_model_find("bdroid_kn");
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->pos_y = -0.393211f;
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->pos_x = 0.0960617f;
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->pos_z = 0.174952f;
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->dir_x = -0.116881f;
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->dir_y = 0.157542f;
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->dir_z = 0.980571f;
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->up_x = 0.338297f;
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->up_y = 0.934608f;
                    F5_PTR_GET(m->joint_bias, BdroidJointBias)->up_z = -0.109835f;
                }
            } else {
                if (model_asset_load_by_name("bdroid") > 0) {
                    anim_extract_clips("bdroid", ((BdroidAnimTable *)g_bdroid_anim_clips), 0x12);
                    ((BdroidAnimTable *)g_bdroid_anim_clips)->clip_end_override = 0x131;
                    g_bdroid_walk_cache_frame = -1;
                }
                if (sp->is_red != 0) {
                    if (model_asset_load_by_name("bdroidred") > 0) {
                        ModelInst *red = hob_model_find("bdroidred");
                        red->anim_data = hob_model_find("bdroid")->anim_data;
                    }
                }
            }
            return 0;
        }

        case ACTOR_MSG_INIT: {
            SpawnArg *sp = (SpawnArg *)event_data;
            sp->turn_rate = 180.0f;
            droid->is_static_pose = 0;
            F5_PTR_SET(droid->spawn_def, SpawnArg, sp);
            if (sp->is_standing != 0) {
                F5_PTR_SET(droid->model_inst, ModelInst, hob_inst_create("bdroid_st", 0));
                droid->is_static_pose = 1;
            } else if (sp->is_kneeling != 0) {
                F5_PTR_SET(droid->model_inst, ModelInst, hob_inst_create("bdroid_kn", 0));
                droid->is_static_pose = 1;
            } else if (sp->is_red != 0) {
                F5_PTR_SET(droid->model_inst, ModelInst, hob_inst_create("bdroidred", 0));
            } else {
                F5_PTR_SET(droid->model_inst, ModelInst, hob_inst_create("bdroid", 0));
            }
            {
                ModelInst *m = F5_PTR_GET(droid->model_inst, ModelInst);
                u8 gunNode;
                F5_PTR_SET(actor_obj->model_inst, ModelInst, m);
                hob_inst_get_hardpoint_count(m, "gn1", &i);
                gunNode = (u8)i;
                droid->march_sfx = 0;
                droid->sfx_active = 0;
                droid->in_radar_list = 0;
                droid->visible = 0;
                droid->hp_gn1 = gunNode;
                droid->walk_speed_scale = 1.0f;
            }
            actor_ai_create(&droid->ai_ctx, actor_obj, sp, 0, 0, 0);
            ai_weapon_init_from_script(F5_PTR_GET(droid->ai_ctx, ObjSub), 0, 0, 80.0f, 450.0f, 0);
            droid->state = 0;
            anim_player_init(&droid->anim_flags, ((BdroidAnimTable *)g_bdroid_anim_clips));
            if (droid->is_static_pose != 0 || ai_path_init_from_script(F5_PTR_GET(droid->ai_ctx, ObjSub), sp) == 0) {
                F5_PTR_GET(droid->ai_ctx, ObjSub)->phys.pos = sp->pos;
                pose_set_euler(&F5_PTR_GET(droid->ai_ctx, ObjSub)->phys.pos, sp->rot_x, sp->rot_y, sp->rot_z);
            }
            F5_PTR_GET(droid->ai_ctx, ObjSub)->phys.vel.x = F5_PTR_GET(droid->ai_ctx, ObjSub)->phys.vel.y = F5_PTR_GET(droid->ai_ctx, ObjSub)->phys.vel.z = 0.0f;
            droid->model_scale = F5_PTR_GET(F5_PTR_GET(droid->model_inst, ModelInst)->model_def, ModelDef)->model_scale * 1.2f * sp->scale_x;
            droid->bound_radius = droid->model_scale * F5_PTR_GET(F5_PTR_GET(droid->model_inst, ModelInst)->model_def, ModelDef)->bound_radius;
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(droid->model_inst, ModelInst)->mtx_buf, BdroidMtxBuf)->mtx34, &F5_PTR_GET(droid->ai_ctx, ObjSub)->phys.pos, droid->model_scale);
            droid->unused_c4 = 0;
            actor_list_add(((BdroidEntityLists *)g_entity_type_lists)->list_enemy_a, actor_obj);
            actor_list_add(((BdroidEntityLists *)g_entity_type_lists)->list_collidable, actor_obj);
            actor_ai_update_sector(F5_PTR_GET(droid->ai_ctx, ObjSub));
            model_apply_lighting(F5_PTR_GET(actor_obj->model_inst, ModelInst), &droid->light_state, F5_PTR_GET(actor_obj->pose, Phys), F5_PTR_GET(F5_PTR_GET(droid->ai_ctx, ObjSub)->spawn_light, BdroidSpawnLight));
            switch (sp->init_mode) {
                case SCRIPT_PATROL_IDLE:
                    i = 1;
                    break;
                case SCRIPT_PATROL_MARCH:
                    i = 5;
                    break;
                case SCRIPT_PATROL_COMBAT:
                    i = 2;
                    break;
                default:
                    i = 1;
                    break;
            }
            actor_bdroid_set_state(droid, (u8)i);
            F5_PTR_SET(droid->shadow, ShadowObj, shadow_slot_acquire(1.0f, 1.0f, 1, 1, 0));
            if (F5_PTR_GET(droid->shadow, ShadowObj) != NULL) {
                F5_PTR_GET(droid->shadow, ShadowObj)->alpha_scale = 0;
                F5_PTR_GET(droid->shadow, ShadowObj)->fade_rate *= 0.7f;
            }
            break;
        }

        case ACTOR_MSG_FREE:
            if (droid->sfx_active != 0) {
                sndRemoveEmitter(droid->sfx_emitter);
            }
            if (F5_PTR_GET(droid->shadow, ShadowObj) != NULL) {
                shadow_slot_release(F5_PTR_GET(droid->shadow, ShadowObj));
            }
            actor_ai_destroy(&droid->ai_ctx);
            hob_inst_destroy(F5_PTR_GET(droid->model_inst, ModelInst));
            break;

        case ACTOR_MSG_UPDATE: {
            f32 dt = *(f32 *)event_data;
            if (actor_ai_check_active(F5_PTR_GET(droid->ai_ctx, ObjSub)) == 0) {
kill_droid:
                actor_destroy(actor_obj->actor_id);
                break;
            }
            if (droid->state != 9) {
                if (droid->visible != 0 && droid->in_radar_list == 0) {
                    actor_list_add(g_entity_list_enemy_radar, actor_obj);
                    droid->in_radar_list = 1;
                }
                if (droid->is_static_pose == 0) {
                    anim_player_update(&droid->anim_flags, dt);
                }
                ai_movement_update(F5_PTR_GET(droid->ai_ctx, ObjSub), dt);
                if (actor_bdroid_update_state(droid, event_data) == 0) {
                    goto kill_droid;
                }
                actor_bdroid_update_sfx((BdroidSfxState *)droid, (BdroidSfxPose *)F5_PTR_GET(actor_obj->pose, Phys), (BdroidSfxEvent *)event_data);
                vec3_set(&scale_vec.v, droid->model_scale * 1.143f, droid->model_scale, droid->model_scale);
                pose_to_mtx34_vec_scale(F5_PTR_GET(F5_PTR_GET(droid->model_inst, ModelInst)->mtx_buf, BdroidMtxBuf)->mtx34, &F5_PTR_GET(droid->ai_ctx, ObjSub)->phys.pos, &scale_vec.v);
            }
            break;
        }

        case ACTOR_MSG_DRAW: {
            RenderArg *ra = (RenderArg *)event_data;
            if (hob_inst_submit_visible(ra, F5_PTR_GET(droid->model_inst, ModelInst), 0, droid->bound_radius, 3) != 0) {
                s32 lod = 0;
                if (droid->state == 9) {
                    anim_player_apply(&droid->anim_flags, F5_PTR_GET(droid->model_inst, ModelInst));
                } else {
                    u8 saved47 = F5_PTR_GET(F5_PTR_GET(droid->ai_ctx, ObjSub)->spawn_light, BdroidSpawnLight)->color_a;
                    if (!vec3_is_zero(&F5_PTR_GET(actor_obj->pose, Phys)->vel)) {
                        lod = model_update_ambient_tint(F5_PTR_GET(droid->model_inst, ModelInst), ra->dt, &droid->light_state, 0, 0);
                    }
                    model_update_dynamic_lighting(F5_PTR_GET(droid->model_inst, ModelInst), lod);
                    F5_PTR_GET(F5_PTR_GET(droid->ai_ctx, ObjSub)->spawn_light, BdroidSpawnLight)->color_a = saved47;
                    if ((droid->anim_flags & 1) && droid->anim_clip == 3) {
                        droid->anim_fps = (f32)(s32)(droid->walk_speed_scale * 48.0f) * 0.5f;
                        if (g_bdroid_walk_cache_frame != g_frame_count) {
                            g_bdroid_walk_cache_cnt = 0;
                            g_bdroid_walk_cache_frame = g_frame_count;
                        }
                        for (i = 0; i < g_bdroid_walk_cache_cnt; i++) {
                            if (g_bdroid_walk_pose_cache[i].time == droid->anim_fps) {
                                break;
                            }
                        }
                        if (i < g_bdroid_walk_cache_cnt) {
                            BdroidBoneNode *dst = F5_PTR_GET(droid->model_inst, ModelInst)->bone_nodes;
                            BdroidBoneNode *src = F5_PTR_GET(g_bdroid_walk_pose_cache[i].model, ModelInst)->bone_nodes;
                            i = *F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(droid->model_inst, ModelInst)->model_def, ModelDef)->node_count_ptr, u16) - 1;
                            while (i > 0) {
                                c_memcpy(dst->mtx34, src->mtx34, 0x30);
                                dst++;
                                src++;
                                i--;
                            }
                        } else {
                            if (g_bdroid_walk_cache_cnt < 8) {
                                g_bdroid_walk_pose_cache[g_bdroid_walk_cache_cnt].time = droid->anim_fps;
                                F5_PTR_SET(g_bdroid_walk_pose_cache[g_bdroid_walk_cache_cnt].model, ModelInst, F5_PTR_GET(droid->model_inst, ModelInst));
                                g_bdroid_walk_cache_cnt++;
                            }
                            anim_player_apply(&droid->anim_flags, F5_PTR_GET(droid->model_inst, ModelInst));
                        }
                    } else {
                        anim_player_apply(&droid->anim_flags, F5_PTR_GET(droid->model_inst, ModelInst));
                    }
                    {
                        f32 vx = F5_PTR_GET(actor_obj->pose, Phys)->vel.x;
                        f32 vy = F5_PTR_GET(actor_obj->pose, Phys)->vel.y;
                        f32 vz = F5_PTR_GET(actor_obj->pose, Phys)->vel.z;
                        droid->walk_speed_scale = sqrtf(vx * vx + vy * vy + vz * vz) / 2.5f;
                        if (droid->walk_speed_scale > 4.0f) {
                            droid->walk_speed_scale = 4.0f;
                        }
                    }
                }
                if (F5_PTR_GET(droid->shadow, ShadowObj) != NULL) {
                    ModelInst *m = F5_PTR_GET(actor_obj->model_inst, ModelInst);
                    if (m->flags & 8) {
                        if (vec3_dist_sq(&F5_PTR_GET(droid->ai_ctx, ObjSub)->phys.pos, F5_PTR_GET(ra->cam_pos, Vec3f)) < F5_PTR_GET(m->lod_info, BdroidLodInfo)->shadow_max_dist_sq) {
                            shadow_slot_submit(ra, F5_PTR_GET(actor_obj->pose, Phys), F5_PTR_GET(droid->shadow, ShadowObj), m->sector_id);
                        }
                    } else {
                        shadow_slot_submit(ra, F5_PTR_GET(actor_obj->pose, Phys), F5_PTR_GET(droid->shadow, ShadowObj), m->sector_id);
                    }
                }
                droid->visible = 1;
            } else {
                droid->visible = 0;
            }
            if (g_bdroid_idle_frame != g_frame_count) {
                g_bdroid_idle_frame = g_frame_count;
                g_bdroid_idle_prev_cnt = g_bdroid_idle_cur_cnt;
                g_bdroid_idle_cur_cnt = 0;
            }
            break;
        }

        case ACTOR_MSG_DAMAGE: {
            HitArg *hit = (HitArg *)event_data;
            if (droid->state != 9 && droid->state != 7) {
                if (hit->damage == 0) {
                    hit->damage = 0x14;
                }
                if (ai_apply_damage(F5_PTR_GET(droid->ai_ctx, ObjSub), hit) != 0) {
                    actor_bdroid_on_killed(droid, actor_obj, hit);
                } else {
                    actor_bdroid_set_state(droid, 2);
                }
                actor_bdroid_alert_nearby(droid, F5_PTR_GET(hit->attacker_id, void), hit->weapon_type != BDROID_DMG_COLLISION);
                if (hit->weapon_type == BDROID_DMG_COLLISION) {
                    hit->hit_sfx = 0x11;
                }
                if (hit->proj_id != INVALID_IDX_U16) {
                    actor_destroy(hit->proj_id);
                }
            }
            break;
        }

        case ACTOR_MSG_SCRIPT_CMD: {
            Event7Arg *ev = (Event7Arg *)event_data;
            if (droid->state != 9 && droid->state != 7) {
                if (ev->cmd_type == 0) {
                    switch (ev->cmd_mode) {
                        case SCRIPT_PATROL_IDLE:
                            actor_bdroid_set_state(droid, 1);
                            break;
                        case SCRIPT_PATROL_MARCH:
                            actor_bdroid_set_state(droid, 5);
                            break;
                        case SCRIPT_PATROL_COMBAT:
                            actor_bdroid_set_state(droid, 2);
                            break;
                    }
                }
            }
            break;
        }

        case ACTOR_MSG_ALERT: {
            Event1000Arg *ev = (Event1000Arg *)event_data;
            if (droid->state != 9 && droid->state != 7) {
                if (ev->from_combat != 0) {
                    f32 dist;
                    to_alert.v.x = F5_PTR_GET(ev->alert_pos, Vec3f)->x - F5_PTR_GET(actor_obj->pose, Phys)->pos.x;
                    to_alert.v.y = F5_PTR_GET(ev->alert_pos, Vec3f)->y - F5_PTR_GET(actor_obj->pose, Phys)->pos.y;
                    to_alert.v.z = F5_PTR_GET(ev->alert_pos, Vec3f)->z - F5_PTR_GET(actor_obj->pose, Phys)->pos.z;
                    dist = vec3_normalize(&to_alert.v);
                    vec3_cross(&cross.v, &F5_PTR_GET(actor_obj->pose, Phys)->dir, &to_alert.v);
                    if (cross.v.y > 0.0f && dist < 3.0f &&
                        cross.v.x * F5_PTR_GET(actor_obj->pose, Phys)->dir.x + cross.v.y * F5_PTR_GET(actor_obj->pose, Phys)->dir.y + cross.v.z * F5_PTR_GET(actor_obj->pose, Phys)->dir.z < 0.5f) {
                        actor_bdroid_set_state(droid, 8);
                        break;
                    }
                }
                actor_bdroid_set_state(droid, 2);
                droid->fire_timer = (f32)fx_rand_int() * 0.5f * 0.000030517578125f;
            }
            break;
        }
    }
    return 1;
}

void actor_bdroid_set_state(BdroidStateObj *state_obj, u8 new_state) {

    BdroidStatePose *pose = &F5_PTR_GET(state_obj->ai_ctx, BdroidStateAiCtx)->pose;

    switch (new_state) {
    case BDROID_STATE_IDLE:
        state_obj->prev_state = state_obj->state;
        state_obj->state = 1;
        state_obj->u98.s.idle_timer = (f32)fx_rand_int() * 5.0f * (1.0f / 32768.0f) + 4.0f;
        state_obj->u98.s.idle_playing = 0;
        ai_movement_set_mode(F5_PTR_GET(state_obj->ai_ctx, BdroidStateAiCtx), 0);
        if (state_obj->is_static_pose == 0) {
            anim_player_play_clip(state_obj->anim_player, 0xE, 0, 0.0f, 0.0f, 0.0f);
        }
        state_obj->march_sfx = 0;
        break;
    case BDROID_STATE_MARCH:
        if (state_obj->is_static_pose == 0) {
            state_obj->prev_state = state_obj->state;
            state_obj->state = 5;
            ai_movement_set_mode(F5_PTR_GET(state_obj->ai_ctx, BdroidStateAiCtx), 1);
            anim_player_play_clip(state_obj->anim_player, 3, 1, 24.0f, 0.0f, 0.0f);
            state_obj->march_sfx = 1;
        }
        break;
    case BDROID_STATE_COMBAT:
        if (state_obj->state != 2 && state_obj->state != 3) {
            if (state_obj->state == 5) {
                actor_bdroid_set_state(state_obj, 1);
            } else {
                state_obj->prev_state = state_obj->state;
            }
            state_obj->state = 2;
            ai_acquire_target(F5_PTR_GET(state_obj->ai_ctx, BdroidStateAiCtx), 5, 0, 20.0f);
            state_obj->u98.vec = pose->fwd;
            state_obj->turn_angle = ai_get_dist_to_target(F5_PTR_GET(state_obj->ai_ctx, BdroidStateAiCtx), pose) + 17.0f;
            state_obj->turn_delta = 0.0f;
            state_obj->turn_t = 1.0f;
            state_obj->turn_rate = 48.0f / (f32)anim_player_get_clip_len(state_obj->anim_player, 0xF);
            if (state_obj->is_static_pose == 0) {
                anim_player_play_clip(state_obj->anim_player, 0xF, 0, 48.0f, 0.0f, 0.0f);
            }
            state_obj->march_sfx = 0;
            state_obj->fire_timer = (f32)fx_rand_int() * (1.0f / 32768.0f);
            state_obj->aim_spread = 1.0f;
            F5_PTR_GET(state_obj->ai_ctx, BdroidStateAiCtx)->ai_alert_lvl = 3;
            F5_PTR_GET(F5_PTR_GET(state_obj->ai_ctx, BdroidStateAiCtx)->spawn_def, BdroidStateDef)->alert_lvl = 3;
        }
        break;
    case BDROID_STATE_RETURN:
        state_obj->state = 3;
        state_obj->next_state = state_obj->prev_state;
        state_obj->turn_t = 1.0f;
        state_obj->turn_rate = 24.0f / (f32)anim_player_get_clip_len(state_obj->anim_player, 0x11);
        if (state_obj->is_static_pose == 0) {
            anim_player_play_clip(state_obj->anim_player, 0x11, 0, 24.0f, 0.0f, 0.0f);
        }
        break;
    case BDROID_STATE_DEAD:
        state_obj->state = 9;
        ai_movement_set_mode(F5_PTR_GET(state_obj->ai_ctx, BdroidStateAiCtx), 0);
        break;
    case BDROID_STATE_ALERT:
        state_obj->state = 8;
        if (state_obj->is_static_pose == 0) {
            anim_player_play_clip(state_obj->anim_player, 5, 0, 48.0f, 0.0f, 0.0f);
        }
        break;
    default:
        state_obj->state = 0;
        break;
    }
}

static inline void vec3_msub(Vec3f *dst, Vec3f *src, f32 s) {
    dst->x -= s * src->x;
    dst->y -= s * src->y;
    dst->z -= s * src->z;
}

static inline f32 vec3_sqlen(Vec3f *v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void play_death_sfx(Vec3f *pos) {

    switch (fx_rand_int() & 3) {
        case BDROID_DEATH_SFX_0:
            sound_play_3d_weapon_sfx(pos, 0xC);
            break;
        case BDROID_DEATH_SFX_1:
            sound_play_3d_weapon_sfx(pos, 0xD);
            break;
        case BDROID_DEATH_SFX_2:
            sound_play_3d_weapon_sfx(pos, 0xE);
            break;
        case BDROID_DEATH_SFX_3:
            sound_play_3d_weapon_sfx(pos, 0xF);
            break;
    }
}

s32 actor_bdroid_update_state(BdroidUpdState *state_obj, f32 *event_data) {

    Mat3f mtx;
    Pose hp_pose;
    Vec3f vec;
    s32 buf[16];
    Msg1000 msg;
    s32 hp_idx;
    Phys *phys = &F5_PTR_GET(state_obj->ai_ctx, BdroidUpdAiCtx)->phys;

    switch (state_obj->state) {
        case BDROID_STATE_ALERT:
            if ((state_obj->anim_flags & BDROID_ANIM_FLAG_DONE) || state_obj->is_static_pose != 0) {
                actor_bdroid_set_state(state_obj, 2);
                state_obj->fire_timer = (f32)fx_rand_int() * 0.5f * FX_INV_32768;
            }
            break;

        case BDROID_STATE_IDLE:
            if (state_obj->phase_data.idle.playing != 0) {
                if (!(state_obj->anim_flags & BDROID_ANIM_FLAG_DONE)) {
                    if (state_obj->visible != 0) {
                        g_bdroid_idle_cur_cnt++;
                    }
                } else {
                    state_obj->phase_data.idle.playing = 0;
                    state_obj->phase_data.idle.timer = (f32)fx_rand_int() * 3.0f * FX_INV_32768 + 5.0f;
                    anim_player_play_clip(&state_obj->anim_flags, 0xE, 0, 0.0f, 0.0f, 0.0f);
                }
            } else if (state_obj->is_static_pose == 0) {
                state_obj->phase_data.idle.timer -= *event_data;
                if (state_obj->phase_data.idle.timer <= 0.0f) {
                    if (g_bdroid_idle_prev_cnt != 0) {
                        state_obj->phase_data.idle.timer = (f32)fx_rand_int() * 5.0f * FX_INV_32768 + 2.0f;
                    } else {
                        anim_player_play_clip(&state_obj->anim_flags, 0xE, 0, 24.0f, 0.0f, 0.0f);
                        state_obj->phase_data.idle.playing = 1;
                    }
                }
            }
            break;

        case BDROID_STATE_COMBAT:
            if (ai_has_valid_target(F5_PTR_GET(state_obj->ai_ctx, BdroidUpdAiCtx)) == 0) {
                ai_acquire_target(F5_PTR_GET(state_obj->ai_ctx, BdroidUpdAiCtx), 5, 0, *event_data);
                break;
            }
            if (state_obj->turn_t > 0.0f) {
                state_obj->turn_t -= state_obj->turn_rate * *event_data;
                if (state_obj->turn_t <= 0.0f) {
                    if (state_obj->turn_delta != 0.0f) {
                        state_obj->turn_angle += state_obj->turn_delta;
                        state_obj->turn_delta = 0.0f;
                    }
                    state_obj->turn_t = 0.0f;
                }
                if (state_obj->turn_delta == 0.0f) {
                    rot_matrix_angle_fill_b(&mtx, state_obj->turn_angle - state_obj->turn_angle * state_obj->turn_t);
                } else {
                    rot_matrix_angle_fill_b(&mtx, state_obj->turn_angle + (state_obj->turn_delta - state_obj->turn_delta * state_obj->turn_t));
                }
                math_scalar_util_4(&mtx, &state_obj->phase_data.base_dir, &F5_PTR_GET(state_obj->ai_ctx, BdroidUpdAiCtx)->phys.dir);
            } else if (g_inactivity_timer > 1.0f) {
                state_obj->fire_timer -= *event_data;
                if (state_obj->fire_timer <= 0.0f) {
                    hp_idx = state_obj->hp_gn1;
                    hob_inst_get_hardpoint_indexed(F5_PTR_GET(state_obj->model_inst, void), 0, 0, &hp_idx, &hp_pose, 0, 0);
                    hp_idx = ai_aim_weapon_at_target(F5_PTR_GET(state_obj->ai_ctx, BdroidUpdAiCtx), &hp_pose, 15.0f, state_obj->aim_spread, 0.0f);
                    switch (hp_idx) {
                        case AI_AIM_LOST_TARGET:
                            actor_bdroid_set_state(state_obj, 3);
                            break;
                        case AI_AIM_READY_FIRE: {
                            Vec3f *target = ai_get_target_pose(F5_PTR_GET(state_obj->ai_ctx, BdroidUpdAiCtx), 0);
                            if (target != NULL) {
                                f32 dist;
                                vec.x = target->x - phys->pos.x;
                                vec.y = target->y - phys->pos.y;
                                vec.z = target->z - phys->pos.z;
                                dist = vec3_length(&vec);
                                if (dist > 50.0f) {
                                    state_obj->fire_timer = 2.0f;
                                    break;
                                }
                                if (state_obj->is_static_pose == 0 && dist < 15.0f) {
                                    anim_player_play_clip(&state_obj->anim_flags, 0x10, 0, 24.0f, 0.0f, 0.0f);
                                }
                            } else if (state_obj->is_static_pose == 0) {
                                anim_player_play_clip(&state_obj->anim_flags, 0x10, 0, 24.0f, 0.0f, 0.0f);
                            }
                            vec.y = 0.15f;
                            vec.x = 0.15f;
                            vec.z = 15.0f;
                            weapon_fire_projectile((F5_PTR_GET(state_obj->ai_ctx, BdroidUpdAiCtx)->flags & 0x20) ? 3 : 2, F5_PTR_GET(state_obj->ai_ctx, BdroidUpdAiCtx)->actor_id, &hp_pose, &vec, 0, 80.0f, 1.0f);
                            sound_play_3d_weapon_sfx(&hp_pose, 0x10);
                            state_obj->fire_timer = (f32)fx_rand_int() * FX_INV_32768 + 0.5f;
                            break;
                        }
                        case AI_AIM_NEED_TURN:
                            state_obj->turn_delta = ai_get_dist_to_target(F5_PTR_GET(state_obj->ai_ctx, BdroidUpdAiCtx), &hp_pose);
                            state_obj->turn_t = 1.0f;
                            state_obj->fire_timer = 0.0f;
                            state_obj->turn_rate = 2.0f;
                            break;
                        default:
                            state_obj->fire_timer = (f32)fx_rand_int() * FX_INV_32768 + 1.0f;
                            break;
                    }
                    state_obj->aim_spread -= 0.25f;
                    if (state_obj->aim_spread < 0.1f) {
                        state_obj->aim_spread = 0.1f;
                    }
                }
            }
            break;

        case BDROID_STATE_RETURN:
            state_obj->turn_t -= state_obj->turn_rate * *event_data;
            if (state_obj->turn_t <= 0.0f) {
                state_obj->turn_t = 0.0f;
            }
            rot_matrix_angle_fill_b(&mtx, state_obj->turn_angle * state_obj->turn_t);
            math_scalar_util_4(&mtx, &state_obj->phase_data.base_dir, &F5_PTR_GET(state_obj->ai_ctx, BdroidUpdAiCtx)->phys.dir);
            if (state_obj->turn_t <= 0.0f && (state_obj->anim_flags & BDROID_ANIM_FLAG_DONE)) {
                actor_bdroid_set_state(state_obj, state_obj->next_state);
            }
            break;

        case BDROID_STATE_DYING:
            if (state_obj->phase_data.death.fall_started != 0) {
                if (state_obj->anim_flags & BDROID_ANIM_FLAG_DONE) {
                    actor_bdroid_set_state(state_obj, 9);
                }
                break;
            }
            if (state_obj->phase_data.death.stagger_loops != 0) {
                if (state_obj->anim_flags & BDROID_ANIM_FLAG_LOOP) {
                    state_obj->phase_data.death.stagger_loops--;
                    if (state_obj->phase_data.death.stagger_loops == 0) {
                        anim_player_play_clip(&state_obj->anim_flags, 9, 0, 18.0f, 0.0f, 0.0f);
                        state_obj->phase_data.death.fall_started = 1;
                        break;
                    }
                }
            } else if (state_obj->phase_data.death.knock_slide != 0) {
                math_scalar_util_2(&hp_pose.pos, &phys->vel);
                vec3_msub(&phys->vel, &hp_pose.pos, *event_data * 15.0f);
                if (vec3_sqlen(&phys->vel) < 0.01f && (state_obj->anim_flags & BDROID_ANIM_FLAG_DONE)) {
                    actor_bdroid_set_state(state_obj, 9);
                    break;
                }
            } else if (state_obj->phase_data.death.knock_air != 0) {
                phys->vel.y += *event_data * 40.0f;
            } else {
                return 0;
            }
            if (actor_bdroid_step_knockback(state_obj, *event_data) != 0) {
                if (state_obj->phase_data.death.knock_slide != 0) {
                    if (((s32)state_obj->anim_frame - ((BdroidUpdAnimTable *)g_bdroid_anim_clips)->knock_clip_start) < ((s32)(((BdroidUpdAnimTable *)g_bdroid_anim_clips)->knock_clip_end - ((BdroidUpdAnimTable *)g_bdroid_anim_clips)->knock_clip_start) / 2)) {
                        sound_play_3d_weapon_sfx(&phys->pos, 0x11);
                        anim_player_play_clip(&state_obj->anim_flags, 9, 0, 30.0f, 0.0f, 0.0f);
                        state_obj->phase_data.death.fall_started = 1;
                        break;
                    } else {
                        Sphere *s = hob_inst_get_bounds(F5_PTR_GET(state_obj->model_inst, void));
                        hp_pose.x = s->pos;
                        actor_bdroid_spawn_death_fx(0, &hp_pose.x, sqrtf(s->radSq), 4);
                        play_death_sfx(&hp_pose.x);
                        return 0;
                    }
                } else if (state_obj->phase_data.death.knock_air != 0) {
                    Sphere *s = hob_inst_get_bounds(F5_PTR_GET(state_obj->model_inst, void));
                    hp_pose.x = s->pos;
                    actor_bdroid_spawn_death_fx(0, &hp_pose.x, sqrtf(s->radSq), 4);
                    play_death_sfx(&hp_pose.x);
                    return 0;
                } else {
                    sound_play_3d_weapon_sfx(&phys->pos, 0x11);
                    anim_player_play_clip(&state_obj->anim_flags, 0xA, 0, 30.0f, 0.0f, 0.0f);
                    state_obj->phase_data.death.fall_started = 1;
                }
            }
            break;

        case BDROID_STATE_WALK_ALT:
        case BDROID_STATE_MARCH:
        case BDROID_STATE_HOLD:
            break;
    }

    if (state_obj->state == 1 || state_obj->state == 5) {
        f32 dist = F5_PTR_GET(state_obj->spawn_def, ObjSpawn)->aggro_dist;
        if (dist > 0.0f) {
            Vec3f *ppos = F5_PTR_GET(F5_PTR_GET(g_player_craft_mgr.player0, PlayerPtr)->pos, Vec3f);
            f32 dx = ppos->x - phys->pos.x;
            f32 dy = ppos->y - phys->pos.y;
            f32 dz = ppos->z - phys->pos.z;
            if (sqrtf(dx * dx + dy * dy + dz * dz) < dist) {
                s32 *arr;
                s32 playerId;
                s32 i;
                actor_bdroid_set_state(state_obj, 2);
                arr = buf;
                playerId = g_player_craft_mgr.player0_id;
                i = spatial_find_nearby_same_class(arr, 0x10, actor_get_entry(F5_PTR_GET(state_obj->ai_ctx, BdroidUpdAiCtx)->actor_id), 10.0f, g_entity_list_units);
                if (i > 0) {
                    BdroidUpdAiCtx *sub = F5_PTR_GET(state_obj->ai_ctx, BdroidUpdAiCtx);
                    msg.attacker_id = playerId;
                    msg.sender_id = sub->actor_id;
                    F5_PTR_SET(msg.sender_pos, Vec3f, &sub->phys.pos);
                    msg.from_combat = 0;
                    for (i--; i >= 0; i--) {
                        s32 id = arr[i];
                        msg.index = i;
                        actor_send_msg(id, ACTOR_MSG_ALERT, &msg);
                    }
                }
            }
        }
    }
    return 1;
}

void actor_bdroid_spawn_death_fx(BdroidFxActor *actor_obj, BdroidFxVec3f *position, f32 scale, u32 effect_type) {
    BdroidFxWorkBuf buf;

    switch (effect_type) {
    case BDROID_FX_STATIC_SINGLE:
    case BDROID_FX_KNOCK_SINGLE:
        explosion_spawn(position, scale * 0.04f, 0, 0.0f, -1);
        if ((fx_rand_int() & 7) == 3) {
            random_cone_dir_offset(&buf, 0, fx_rand_float() * 5.0f + 10.0f, 0x28, 0xA, 0, 0);
            debris_chunk_spawn(position, &buf, 40.0f, 0.4f, 0.4f, F5_PTR_GET(actor_obj->model_inst, BdroidFxModel)->sector_id);
        }
        break;
    case BDROID_FX_HEADLESS:
        explosion_cluster_spawn(position, 1.0f, 3, 5, 0.01f, 0.02f);
        random_cone_dir_offset(&buf, 0, fx_rand_float() * 5.0f + 10.0f, 0xF, 5, 0, 0);
        debris_chunk_spawn(position, &buf, 60.0f, 0.7f, 0.5f, F5_PTR_GET(actor_obj->model_inst, BdroidFxModel)->sector_id);
        break;
    case BDROID_FX_SPARK_BURST: {
        s32 count;
        explosion_spawn(position, scale * 0.04f, 0, 0.1f, -1);
        count = (s16)(fx_rand_int() % 4) + 4;
        while (count > 0) {
            f32 r;
            fx_rand_unit_vec(&buf.v);
            count--;
            r = fx_rand_float();
            buf.v.x = buf.v.x * r + position->x;
            buf.v.y = buf.v.y * r + position->y;
            buf.v.z = buf.v.z * r + position->z;
            spark_burst_spawn(&buf.v, 1.0f, 3.0f, 1.0f, 0.2f, 0, F5_PTR_GET(actor_obj->model_inst, BdroidFxModel)->sector_id, -1.0f);
        }
        break;
    }
    case BDROID_FX_DELAYED_BURST:
        explosion_spawn_delayed_burst(position, 5, scale, 0.1f, 0.05f, 0.1f, -1);
        break;
    }
}

static inline void vec3_scale(Vec3f *dst, Vec3f *src, f32 s) {
    dst->x = src->x * s;
    dst->y = src->y * s;
    dst->z = src->z * s;
}

static inline void vec3_add(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

void actor_bdroid_on_killed(BdroidKillState *state_obj, BdroidKillActor *actor_obj, BdroidKillHitArg *event_data) {

    BdroidKillPose out;
    Vec3f fx_pos;
    Vec3f ray_dir;
    Phys *phys = &F5_PTR_GET(state_obj->ai_ctx, BdroidKillAiCtx)->phys;
    f32 dot;

    while (actor_obj->list_count >= 3) {
        actor_list_remove(actor_obj->list_ids[actor_obj->list_count - 1], actor_obj);
    }
    actor_list_add(((BdroidKillLists *)g_entity_type_lists)->list_prop, actor_obj);
    state_obj->march_sfx = 0;
    state_obj->state = 7;
    state_obj->idle_playing = 0;
    state_obj->fall_done = 0;
    state_obj->slide_knock = 0;
    state_obj->fly_knock = 0;
    state_obj->headless_steps = 0;
    ai_movement_set_mode(F5_PTR_GET(state_obj->ai_ctx, BdroidKillAiCtx), 0);

    if (state_obj->is_static_pose != 0) {
        Sphere *s = hob_inst_get_bounds(F5_PTR_GET(state_obj->model_inst, void));
        fx_pos = s->pos;
        dot = s->radSq;
        actor_bdroid_spawn_death_fx(actor_obj, &fx_pos, sqrtf(dot), 0);
        switch (fx_rand_int() & 3) {
            case BDROID_DEATH_SFX_0:
                sound_play_3d_weapon_sfx(&fx_pos, 0xC);
                break;
            case BDROID_DEATH_SFX_1:
                sound_play_3d_weapon_sfx(&fx_pos, 0xD);
                break;
            case BDROID_DEATH_SFX_2:
                sound_play_3d_weapon_sfx(&fx_pos, 0xE);
                break;
            case BDROID_DEATH_SFX_3:
                sound_play_3d_weapon_sfx(&fx_pos, 0xF);
                break;
        }
    } else {
        f32 scale = 0.1f;
        f32 val;
        dot = val = math_scalar_util_2(&phys->vel, &event_data->knock) * scale;
        if (event_data->weapon_type == BDROID_DMG_COLLISION || event_data->weapon_type == PROJ_ENEMY_BOMB || event_data->weapon_type == PROJ_PROTON_BOMB) {
            if (val > 0.01f) {
                if (val > 20.0f && g_is_indoor_sector_level != 0) {
                    BdroidKillModel *sub;
                    vec3_scale(&ray_dir, &phys->vel, 10.0f);
                    sub = F5_PTR_GET(actor_obj->model_inst, BdroidKillModel);
                    math_scalar_util_5(sub->world_mtx, &F5_PTR_GET(sub->model_def, NodeInner)->bound_center, &fx_pos);
                    vec3_add(&fx_pos, &fx_pos, &phys->pos);
                    if (sector_coll_raycast(F5_PTR_GET(actor_obj->model_inst, BdroidKillModel)->sector_id, &fx_pos, &ray_dir, 0, 0xFF) != 0) {
                        dot = 19.0f;
                    }
                }
                if (dot < 20.0f || (dot < 25.0f && (fx_rand_int() & 0x7F) < 63)) {
                    phys->vel.y = 0.0f;
                    dot = !(dot > 20.0f) ? dot : 20.0f;
                    vec3_scale(&phys->vel, &phys->vel, dot);
                    phys->dir.x = -event_data->knock.x;
                    phys->dir.y = 0.0f;
                    phys->dir.z = -event_data->knock.z;
                    vec3_normalize(&phys->dir);
                    anim_player_play_clip(&state_obj->anim_flags, 0xA, 0, 24.0f, 0.0f, 0.0f);
                    state_obj->slide_knock = 1;
                } else {
                    vec3_scale(&phys->vel, &phys->vel, -5.0f);
                    phys->vel.y = -15.0f;
                    phys->dir.x = -event_data->knock.x;
                    phys->dir.y = 0.0f;
                    phys->dir.z = -event_data->knock.z;
                    vec3_normalize(&phys->dir);
                    anim_player_play_clip(&state_obj->anim_flags, 9, 0, 24.0f, 10.0f, 0.0f);
                    state_obj->fly_knock = 1;
                }
            } else {
                Sphere *s = hob_inst_get_bounds(F5_PTR_GET(state_obj->model_inst, void));
                fx_pos = s->pos;
                dot = s->radSq;
                actor_bdroid_spawn_death_fx(actor_obj, &fx_pos, sqrtf(dot), 1);
                switch (fx_rand_int() & 3) {
                    case BDROID_DEATH_SFX_0:
                        sound_play_3d_weapon_sfx(&fx_pos, 0xC);
                        break;
                    case BDROID_DEATH_SFX_1:
                        sound_play_3d_weapon_sfx(&fx_pos, 0xD);
                        break;
                    case BDROID_DEATH_SFX_2:
                        sound_play_3d_weapon_sfx(&fx_pos, 0xE);
                        break;
                    case BDROID_DEATH_SFX_3:
                        sound_play_3d_weapon_sfx(&fx_pos, 0xF);
                        break;
                }
                actor_destroy(actor_obj->actor_id);
                return;
            }
            event_data->hit_sfx = 0x11;
        } else if ((s16)(fx_rand_int() % 100) < 17) {
            DagNode *dag;
            state_obj->headless_steps = (fx_rand_int() & 3) + 2;
            anim_player_play_clip(&state_obj->anim_flags, 3, 1, 24.0f, 0.0f, 0.0f);
            vec3_scale(&phys->vel, &phys->dir, 2.5f);
            dag = hob_inst_find_node_by_name(F5_PTR_GET(actor_obj->model_inst, BdroidKillModel), "chestDAG", 0);
            if (dag != NULL) {
                hob_node_compute_world_mtx(&out, dag);
                fx_pos.x = out.pos.x;
                fx_pos.y = out.pos.y - 2.0f;
                fx_pos.z = out.pos.z;
                actor_bdroid_spawn_death_fx(actor_obj, &fx_pos, 0.0f, 2);
                switch (fx_rand_int() & 3) {
                    case BDROID_DEATH_SFX_0:
                        sound_play_3d_weapon_sfx(&fx_pos, 0xC);
                        break;
                    case BDROID_DEATH_SFX_1:
                        sound_play_3d_weapon_sfx(&fx_pos, 0xD);
                        break;
                    case BDROID_DEATH_SFX_2:
                        sound_play_3d_weapon_sfx(&fx_pos, 0xE);
                        break;
                    case BDROID_DEATH_SFX_3:
                        sound_play_3d_weapon_sfx(&fx_pos, 0xF);
                        break;
                }
                dag->child_ptr = 0;
                *F5_PTR_GET(dag->mesh_ptr, s32) = 0;
            }
        } else if ((s16)(fx_rand_int() % 100) < 50 && dot > scale) {
            phys->vel.y = 0.0f;
            dot = !(dot > 20.0f) ? dot : 20.0f;
            vec3_scale(&phys->vel, &phys->vel, dot);
            phys->dir.x = -event_data->knock.x;
            phys->dir.y = 0.0f;
            phys->dir.z = -event_data->knock.z;
            vec3_normalize(&phys->dir);
            anim_player_play_clip(&state_obj->anim_flags, 0xA, 0, 24.0f, 0.0f, 0.0f);
            state_obj->slide_knock = 1;
        } else {
            Sphere *s = hob_inst_get_bounds(F5_PTR_GET(state_obj->model_inst, void));
            fx_pos = s->pos;
            dot = s->radSq;
            actor_bdroid_spawn_death_fx(actor_obj, &fx_pos, sqrtf(dot), 3);
            switch (fx_rand_int() & 3) {
                case BDROID_DEATH_SFX_0:
                    sound_play_3d_weapon_sfx(&fx_pos, 0xC);
                    break;
                case BDROID_DEATH_SFX_1:
                    sound_play_3d_weapon_sfx(&fx_pos, 0xD);
                    break;
                case BDROID_DEATH_SFX_2:
                    sound_play_3d_weapon_sfx(&fx_pos, 0xE);
                    break;
                case BDROID_DEATH_SFX_3:
                    sound_play_3d_weapon_sfx(&fx_pos, 0xF);
                    break;
            }
        }
    }
}

s32 actor_bdroid_step_knockback(BdroidStepState *state_obj, f32 delta_time) {

    F5Vec3fPadded center_off;
    F5Vec3fPadded step_delta;
    F5Vec3fPadded cur_center;
    F5Vec3fPadded next_center;
    F5Vec3fPadded hit_out;
    BdroidStepActor *actor_entry = actor_get_entry(F5_PTR_GET(state_obj->ai_ctx, BdroidAlertState)->sender_id);

    if (actor_entry != NULL) {
        BdroidStepPose *pose = F5_PTR_GET(actor_entry->pose, BdroidStepPose);
        if (pose != NULL) {
            BdroidKillModel *model_inst = F5_PTR_GET(actor_entry->model_inst, BdroidKillModel);
            if (model_inst != NULL) {
                step_delta.x = pose->vx * delta_time;
                step_delta.y = pose->vy * delta_time;
                step_delta.z = pose->vz * delta_time;
                if ((step_delta.x * step_delta.x) + (step_delta.y * step_delta.y) + (step_delta.z * step_delta.z) < 0.0001f) {
                    return 0;
                }
                math_scalar_util_5(model_inst->world_mtx, &F5_PTR_GET(model_inst->model_def, NodeInner)->bound_center, &center_off);
                cur_center.x = pose->x + center_off.x;
                cur_center.y = pose->y + center_off.y;
                cur_center.z = pose->z + center_off.z;
                next_center.x = cur_center.x + step_delta.x;
                next_center.y = cur_center.y + step_delta.y;
                next_center.z = cur_center.z + step_delta.z;
                if (g_is_indoor_sector_level != 0) {
                    if (sector_coll_raycast(F5_PTR_GET(actor_entry->model_inst, BdroidKillModel)->sector_id, &cur_center, &step_delta, &hit_out, 0xFF) == 0) {
                        BdroidKillModel *mdl = F5_PTR_GET(actor_entry->model_inst, BdroidKillModel);
                        sector_coll_slide_move(mdl->sector_id, &cur_center, &next_center, &mdl->sector_id, 0, &center_off, 1);
                        goto actor_bdroid_step_static_raycast;
                    }
                } else {
                actor_bdroid_step_static_raycast:
                    if (static_obj_raycast(&cur_center, &step_delta, &hit_out, 1.0f) == 0) {
                        pose->x += step_delta.x;
                        pose->y += step_delta.y;
                        pose->z += step_delta.z;
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

void actor_bdroid_alert_nearby(BdroidStepState *state_obj, s32 attacker_id, s32 from_combat) {

    s32 nearby_ids[0x10];
    BdroidAlertMsg msg;
    s32 i = spatial_find_nearby_same_class(nearby_ids, 0x10, actor_get_entry(F5_PTR_GET(state_obj->ai_ctx, BdroidAlertState)->sender_id), 10.0f, g_entity_list_units);

    if (i > 0) {
        BdroidAlertState *ai_ctx = F5_PTR_GET(state_obj->ai_ctx, BdroidAlertState);
        i -= 1;
        msg.attacker_id = attacker_id;
        F5_PTR_SET(msg.sender_pos, void, &ai_ctx->sender_pos);
        msg.sender_id = ai_ctx->sender_id;
        msg.from_combat = from_combat;
        if (i >= 0) {
            do {
                s32 target_id = nearby_ids[i];
                msg.index = i;
                actor_send_msg(target_id, ACTOR_MSG_ALERT, &msg);
                i -= 1;
            } while (i >= 0);
        }
    }
}

void actor_bdroid_update_sfx(BdroidSfxState *sfx_state, BdroidSfxPose *pose, BdroidSfxEvent *event_data) {
    BdroidSfxVec3f *listener_pos;
    BdroidSfxVec3f *actor_pos;
    f32 dist_sq;
    f32 delta;
    f32 rad_sq;
    BdroidSfxEntry *sfx_entry = (BdroidSfxEntry *)&k_sfx_bdroid_march;

    if (sfx_state->march_sfx == 0) {
        if (sfx_state->sfx_active != 0) {
            sndRemoveEmitter(sfx_state->sfx_emitter);
            sfx_state->sfx_active = 0;
        }
    } else {
        listener_pos = F5_PTR_GET(event_data->listener_pos, BdroidSfxVec3f);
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
            sound_emitter_update_actor(sfx_state->sfx_emitter, pose, &pose->vel, 2);
            return;
        }
        if (dist_sq < rad_sq) {
            sfx_state->sfx_active = 1;
            sound_emitter_start_actor(sfx_state->sfx_emitter, pose, &pose->vel, 2);
        }
    }
}
