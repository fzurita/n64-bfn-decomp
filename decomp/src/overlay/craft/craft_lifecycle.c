/* Merged Pure-C TU: overlay/fx/craft_physics (28 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "player_craft_state.h"
#include "f5_fpu_intrinsics.h"
#include "ovl_types.h"

typedef enum PlayerDeathVoiceSlot {
    PLAYER_DEATH_VOICE_0 = 0,
    PLAYER_DEATH_VOICE_1 = 1,
    PLAYER_DEATH_VOICE_2 = 2
} PlayerDeathVoiceSlot;

typedef enum LifecycleCraftFlagBits {
    CRAFT_FLAG_AIRBORNE          = 0x00000004,
    CRAFT_FLAG_GROUND_HOVER      = 0x00000008,
    CRAFT_FLAG_AUTO_LEVEL_PITCH  = 0x00000010,
    CRAFT_FLAG_AUTO_LEVEL_ROLL   = 0x00000020,
    CRAFT_FLAG_SHIELD_WARN_ARMED = 0x00000040,
    CRAFT_FLAG_AMPHIBIOUS        = 0x00000100,
    CRAFT_FLAG_DYING             = 0x00080000,
    CRAFT_FLAG_DEAD              = 0x00100000,
    CRAFT_FLAG_HANGAR_DOCKING    = 0x00800000,
    CRAFT_FLAG_HANGAR_INSIDE     = 0x01000000,
    CRAFT_FLAG_IGNORE_HAZARD     = 0x40000000
} LifecycleCraftFlagBits;

typedef enum CraftUpgradeBits {
    CRAFT_UPG_ADV_BLASTERS   = 0x001,
    CRAFT_UPG_ADV_TORPEDO    = 0x002,
    CRAFT_UPG_SEEKER_TORPEDO = 0x004,
    CRAFT_UPG_ADV_MISSILE    = 0x008,
    CRAFT_UPG_SEEKER_MISSILE = 0x010,
    CRAFT_UPG_ION_HOMING     = 0x020,
    CRAFT_UPG_ADV_BOMBS      = 0x040,
    CRAFT_UPG_ADV_SHIELDS    = 0x080,
    CRAFT_UPG_RAPID_FIRE     = 0x100
} CraftUpgradeBits;

typedef enum CraftBonusFlagBits {
    CRAFT_BONUS_BLASTERS       = 0x001,
    CRAFT_BONUS_SHIELDS        = 0x002,
    CRAFT_BONUS_TORPEDO        = 0x004,
    CRAFT_BONUS_MISSILE        = 0x008,
    CRAFT_BONUS_HOMING_BOMB    = 0x010,
    CRAFT_BONUS_SEEKER_TORPEDO = 0x040,
    CRAFT_BONUS_SEEKER_MISSILE = 0x080,
    CRAFT_BONUS_ION_HOMING     = 0x100,
    CRAFT_BONUS_RAPID_FIRE     = 0x200
} CraftBonusFlagBits;

typedef enum CraftGameOptBits {
    GAME_OPT_AUTO_LEVEL_ROLL  = 0x02,
    GAME_OPT_AUTO_LEVEL_PITCH = 0x04,
    GAME_OPT_HIDE_OBJ_MARKER  = 0x20
} CraftGameOptBits;

typedef enum CraftDamageTypes {
    CRAFT_DMG_COLL_TERRAIN = 0x0F,
    CRAFT_DMG_COLL_WATER   = 0x11
} CraftDamageTypes;

typedef enum CraftWarningSpeechIds {
    SPEECH_ID_SHIELDS_HALF     = 0x01CA,
    SPEECH_ID_SHIELDS_CRITICAL = 0x01CB,
    SPEECH_ID_SHIELD_ALARM     = 0x034A,
    SPEECH_ID_NONE             = 0x1B39
} CraftWarningSpeechIds;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[0x34];
} HpVec3Pad;

typedef struct {
    Quat q;
    u8 pad10[0x30];
} QuatPad;

typedef struct {
    f32 m[3][3];
    u8 pad24[0x1C];
} Mtx3x3Pad;

typedef struct {
    f32 m[3][4];
} Mtx3x4;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} CraftPose;

typedef struct {
    u16 type;
    u8 pad2[0x0E];
    Vec3f normal;
    u8 pad1C[0x24];
} GroundHitInfo;

typedef struct {
    Vec3f center;
    f32 radiusSq;
} BoundsSphere;

typedef struct {
    u8 pad0[4];
    Mtx3x4 mat;
} HpPartMat;

typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(HpPartMat) part_mat;
} HpPartObj;

typedef struct {
    u8 pad0[0x14];
    Mtx3x4 mat;
} HpPartNode;

typedef struct {
    u8 pad0[0x10];
    f32 alpha;
    u8 pad14[4];
    f32 y_offset;
} SetupShadowObj;

typedef struct {
    u8 pad0[0x3C];
    f32 base_scale;
    u8 pad40[0x10];
    f32 bound_radius;
} SetupModelDef;

typedef struct {
    F5_PTR_CELL(SetupModelDef) def; /* 0x00 */
    u8 pad4[0xA];
    u16 vis_id;                     /* 0x0E */
    u8 pad10[0xC];
    F5_PTR_CELL(u8) xform_data;     /* 0x1C */
} CraftModelInst;

typedef struct {
    u8 pad0[0x34];
    f32 off_x;
    f32 off_y;
    f32 off_z;
} WorldOrigin;

typedef struct {
    F5_PTR_CELL(WorldOrigin) origin;
} WorldSector;

typedef struct {
    Vec3f pos;
    f32 timer;
    u8 pad10[0x8];
} CraftPushSlot;

typedef struct {
    /* 0x000 */ CraftPose pose;
    /* 0x030 */ F5_PTR_CELL(CraftModelInst) model;
    /* 0x034 */ f32 shield;
    /* 0x038 */ Vec3f accel_vec;
    /* 0x044 */ Vec3f right;
    /* 0x050 */ Vec3f euler;
    /* 0x05C */ Vec3f ang_vel;
    /* 0x068 */ Quat quat;
    /* 0x078 */ f32 speed;
    /* 0x07C */ f32 speed2;
    /* 0x080 */ F5_PTR_CELL(SetupShadowObj) shadow;
    /* 0x084 */ F5_PTR_CELL(void) exhaust;
    /* 0x088 */ u8 engine_emitter[0x44];
    /* 0x0CC */ u8 water_emitter[0x44];
    /* 0x110 */ u8 has_engine_snd;
    /* 0x111 */ u8 has_water_snd;
    /* 0x114 */ s32 water_snd_state;
    /* 0x118 */ Vec3f surf_norm;
    /* 0x124 */ f32 ground_y;
    /* 0x128 */ f32 exact_ground_y;
    /* 0x12C */ Vec3f ground_norm;
    /* 0x138 */ u32 player_idx;
    /* 0x13C */ s32 weapon_slot;
    /* 0x140 */ s32 fire_state;
    /* 0x144 */ u8 fire_phase;
    /* 0x145 */ u8 alt_fire_phase;
    /* 0x148 */ s32 ammo;
    /* 0x14C */ f32 ammo_timer;
    /* 0x150 */ Vec3f slerp_vec;
    /* 0x15C */ f32 slerp_w;
    /* 0x160 */ f32 slerp_pad;
    /* 0x164 */ f32 ambient_r;
    /* 0x168 */ f32 ambient_g;
    /* 0x16C */ f32 ambient_b;
    /* 0x170 */ u8 pad170[0x190];
    /* 0x300 */ f32 turret_pitch;
    /* 0x304 */ f32 turret_yaw;
    /* 0x308 */ u8 gun_hp[4];
    /* 0x30C */ F5_PTR_CELL(HpPartNode) turret_node[4];
    /* 0x31C */ F5_PTR_CELL(HpPartObj) turret_part[4];
    /* 0x32C */ u32 actor_id;
    /* 0x330 */ u32 lock_target_id;
    /* 0x334 */ Vec3f lock_pos;
    /* 0x340 */ f32 model_scale;
    /* 0x344 */ f32 bound_radius;
    /* 0x348 */ Vec3f fallback_dir;
    /* 0x354 */ u8 pad354[0xC];
    /* 0x360 */ f32 hit_flash_timer;
    /* 0x364 */ s32 safe_target;
    /* 0x368 */ f32 eff_pitch_max;
    /* 0x36C */ f32 eff_pitch_min;
    /* 0x370 */ f32 render_alpha;
    /* 0x374 */ union {
        u32 cam_mode_flags;
#ifdef PC_PORT
        /* PC_PORT: cam_mode_flags is stored as a 32-bit s32 at +0x374 (same struct as CraftState).
         * N64 R4300 is big-endian, so GCC 2.95.1 folded (u8)cam_mode_flags into lbu at +0x377.
         * On little-endian x86-64, +0x377 is the MSB (0), passing CAM_MODE_FREE on player death
         * respawn; read the LSB at +0x374. */
        struct {
            u8 cam_mode_byte;
            u8 pad375[3];
        } cam_b;
#else
        struct {
            u8 pad374[3];
            u8 cam_mode_byte;
        } cam_b;
#endif
    } cam_mode_u;
    /* 0x378 */ f32 fire_cooldown;
    /* 0x37C */ CraftPose dock_xform;
    /* 0x3AC */ s32 hangar_idx;
    /* 0x3B0 */ u8 entry_side;
    /* 0x3B1 */ u8 exit_side;
    /* 0x3B2 */ u8 orig_side;
    /* 0x3B4 */ f32 slope_speed_scale;
    /* 0x3B8 */ f32 return_timer;
    /* 0x3BC */ Vec3f last_safe_pos;
    /* 0x3C8 */ u8 death_kind;
    /* 0x3CC */ f32 sec_cooldown;
    /* 0x3D0 */ f32 roll_timer;
    /* 0x3D4 */ f32 fall_start_y;
    /* 0x3D8 */ f32 invuln_timer;
    /* 0x3DC */ f32 boost_timer;
    /* 0x3E0 */ f32 drag_timer;
    /* 0x3E4 */ u8 pad3E4[4];
    /* 0x3E8 */ CraftPushSlot push_slots[5];
    /* 0x460 */ s32 lock_sfx_handle;
    /* 0x464 */ s32 lock_state;
    /* 0x468 */ F5S32Long shield_warn_armed;
    /* 0x46C */ s32 engine_sfx_id;
    /* 0x470 */ f32 idle_timer;
    /* 0x474 */ u32 last_obj_id;
    /* 0x478 */ u32 last_surf_id;
    /* 0x47C */ u8 pad47C[0x20];
} PlayerCraftState;

typedef void (*CraftSlotInitFn)(void *);

typedef struct {
    /* 0x000 */ u8 pad0[0x6C];
    /* 0x06C */ F5_PTR_CELL(PlayerCraftState) craft;
    /* 0x070 */ f32 min_speed;
    /* 0x074 */ f32 max_speed;
    /* 0x078 */ f32 cruise_speed;
    /* 0x07C */ u8 pad7C[0x1C];
    /* 0x098 */ f32 pitch_min;
    /* 0x09C */ f32 pitch_max;
    /* 0x0A0 */ u8 padA0[0x48];
    /* 0x0E8 */ u16 max_ammo;
    /* 0x0EC */ f32 max_shield;
    /* 0x0F0 */ u8 padF0[4];
    /* 0x0F4 */ f32 hover_height;
    /* 0x0F8 */ u8 padF8[4];
    /* 0x0FC */ f32 hover_spring;
    /* 0x100 */ u8 pad100[0xC];
    /* 0x10C */ f32 death_timer;
    /* 0x110 */ u32 secondary_weapon;
    /* 0x114 */ u8 pad114[4];
    /* 0x118 */ s32 craft_type;
    /* 0x11C */ F5_FPTR_CELL(CraftSlotInitFn) cfg_init_fn;
    /* 0x120 */ u32 flags;
} PlayerCraftSlot;

typedef struct {
    u8 pad0[0x48];
    s32 roll_btn_mask;  /* 0x48 */
    u8 pad4C[0x20];
    s32 dirty_opts;     /* 0x6C (at mgr+0x98 for ctrl[0]) */
    u8 pad70[4];
    f32 deadzone_y;     /* 0x74 */
    u8 pad78[0x10];
} CraftCtrlCfg;

typedef struct {
    f32 arr[4];
    f32 homing_bonus;
    f32 pad14;
    f32 upg_weap3;
    f32 upg_weap8;
    f32 upg_weap9;
    f32 cooldown_mult;
    f32 pad28;
    f32 pad2C;
} UpgBonusTable;

typedef struct {
    s32 ids[3];
    s32 flags[3];
    f32 timer;
    s32 last_id;
} WarnSpeechState;

typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    f32 rotX;
    f32 rotY;
    f32 rotZ;
    u8 pad28[0x3C];
    f32 min_y;
    f32 max_y;
} RespawnStartObj;

typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    f32 rotX;
    f32 rotY;
    f32 rotZ;
    u8 pad28[0x3C];
    F5_PTR_CELL(void) craft_type;
} WarpSpawnCfg;

typedef struct {
    /* 0x000 */ WarnSpeechState speech;
    /* 0x020 */ u8 pad20[0xC];
    /* 0x02C */ CraftCtrlCfg ctrl[2];
    /* 0x13C */ f32 min_y;
    /* 0x140 */ f32 max_y;
    /* 0x144 */ u16 bonus_flags;
    /* 0x148 */ UpgBonusTable bonuses[2];
    /* 0x1A8 */ F5_PTR_CELL(RespawnStartObj) checkpoints[2];
    /* 0x1B0 */ F5_PTR_CELL(PlayerCraftSlot) ships[2];
    /* 0x1B8 */ u32 actor_ids[2];
    /* 0x1C0 */ s32 lives[2];
} PlayerCraftMgr;

typedef struct {
    u32 header;
    u32 flags;
    u8 pad8[0xA];
    u16 upgrades;
} CraftGameCtx;

typedef struct {
    u8 pad0[8];
    u16 damage_type;
    u16 damage;
    u8 padC[0xC];
    F5_PTR_CELL(u16) hit_type_ptr;
    s32 sfx_id;
} DmgMsgInfo;

typedef struct {
    u8 pad0[0x14];
    u8 lives_remaining;
} TickDeathOutcome;

typedef struct {
    u8 pad0[0x150];
    u32 target_actor_id;
    u8 pad154[0x1BC];
} SwapCameraSlot;

typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(PlayerCraftState) data;
    F5_PTR_CELL(PlayerCraftState) pos_ptr;
    F5_PTR_CELL(CraftModelInst) model;
} SetupActorEntry;

typedef struct {
    s32 player_list;
    u8 pad4[0x40];
    s32 target_list;
} SetupEntityLists;

typedef struct {
    u8 pad0[0x260];
    f32 frame_dt;
} RenderDrawCtx;

extern u8 g_is_indoor_sector_level;
extern u8 g_selected_ctrl_preset;
extern s32 g_player_ctrl_preset[2];
extern u8 g_has_heightmap_terrain;
extern f32 g_inactivity_timer;
extern u8 g_is_cutscene_active;
extern u8 g_player_death_exploded;
extern u32 g_game_state_flags;
extern f32 g_time_scale;
extern TickDeathOutcome g_mission_outcome;
extern u8 g_current_level_id;
extern SwapCameraSlot g_camera_slots[];
extern s32 k_player_craft_model_names[];
extern s32 k_player_craft_rcar_model;
extern s32 k_player_craft_rcar_cnd_model;

extern void craft_cfg_init_n1_starfighter(void);
extern void *heap_alloc(s32, s32);
extern u32 actor_create(void *, PlayerCraftSlot *, s32, s32);
extern void player_craft_set_gravity(PlayerCraftMgr *, f32);
extern void player_craft_reset_gravity(PlayerCraftMgr *);
extern void craft_pad_rumble_config_init(PlayerCraftMgr *, u32);
extern void actor_player_stap_handler(void);
extern void actor_player_flash_speeder_handler(void);
extern void actor_player_gian_handler(void);
extern void actor_player_n1_handler(void);
extern void actor_player_police_cruiser_handler(void);
extern void actor_player_bomber_handler(void);
extern void actor_player_gunboat_handler(void);
extern void actor_player_aat_handler(void);
extern void actor_player_swamp_speeder_handler(void);
extern void actor_player_royal_starfighter_handler(void);
extern void actor_player_sith_infiltrator_handler(void);
extern void craft_cfg_init_stap(void);
extern void craft_cfg_init_gunboat(void);
extern void craft_cfg_init_aat(void);
extern void craft_cfg_init_gian(void);
extern void craft_cfg_init_gian_indoor(void);
extern void craft_cfg_init_bomber(void);
extern void craft_cfg_init_royal_starfighter(void);
extern void craft_cfg_init_sith_infiltrator(void);
extern void craft_cfg_init_police_cruiser(void);
extern void craft_cfg_init_flash_speeder(void);
extern void craft_cfg_init_flash_speeder_indoor(void);
extern void craft_cfg_init_swamp_speeder(void);
extern s32 hob_inst_get_hardpoint_count(CraftModelInst *, const char *, s32 *);
extern HpPartObj *hob_inst_find_node_by_name(CraftModelInst *, const char *, F5_PTR_CELL(HpPartNode) *);
extern void pad_record_flags_clear_by_channel(u8);
extern u32 actor_get_entry(s32);
extern void ctrl_cfg_init_default(CraftCtrlCfg *);
extern void ctrl_cfg_apply_for_craft(CraftCtrlCfg *, s32);
extern void sound_listener_snap_to_camera(void);
extern RespawnStartObj *level_obj_find_by_name(const char *);
extern f32 terrain_get_height_with_water(f32, f32, s32);
extern void hud_craft_actor_message(void);
extern void hud_target_craft_state(s32, s32);
extern s32 level_is_exiting(void);
extern void speech_fade_out_and_lock(void);
extern void speech_unlock(void);
extern void camera_enter_death_view(u32, u32, s32, F5_RET_ABI(void *, s32));
extern s32 fx_rand_int(void);
extern void level_request_exit(s32);
extern void camera_exit_death_view(s32);
extern s32 quat_from_cardinal_axis_angle(Quat *, s32, f32);
extern void quat_multiply(Quat *, Quat *, Quat *);
extern void camera_cancel_blend(u32);
extern s32 model_asset_load_by_name(s32);
extern CraftModelInst *hob_inst_create(s32, s32);
extern void actor_entry_set_faction(SetupActorEntry *, s32);
extern void craft_lighting_init(PlayerCraftMgr *, u32);
extern void *craft_thruster_fx_create(CraftModelInst *, s32);
extern SetupShadowObj *shadow_mesh_alloc(f32, f32, s32);
extern s32 hob_inst_submit_visible(RenderDrawCtx *, CraftModelInst *, s32, f32, s32);
extern void hob_inst_release_slot(CraftModelInst *);
extern s32 camera_should_draw_player_craft(s32);
extern f32 camera_get_roll_blend(u32);
extern void hob_inst_set_alpha_clamped(CraftModelInst *, u8);
extern void craft_lighting_update(PlayerCraftMgr *, u32, f32);
extern void shadow_mesh_submit(RenderDrawCtx *, PlayerCraftState *, SetupShadowObj *, u16, s32);
extern void craft_thruster_fx_update(F5_RET_ABI(u32, s32), void *, f32);
extern void actor_list_remove(s32, F5_RET_ABI(u32, s32));
extern void pad_controllers_reset_all(void);
extern s32 heap_free();
extern s32 hob_inst_destroy();
extern s32 craft_thruster_fx_destroy();
void player_craft_bind_hardpoints(PlayerCraftMgr *mgr, s32 player_idx);
void player_craft_respawn_at_start(PlayerCraftMgr *mgr, s32 player_idx);
void player_craft_begin_death(PlayerCraftMgr *mgr, u32 player_idx, s32 death_kind, void *hit_info);
void player_craft_slot_set_flags(PlayerCraftSlot *slot, s32 flags);
void *player_craft_get_state(PlayerCraftMgr *mgr, u32 player_idx);
void player_craft_destroy(PlayerCraftMgr *mgr, s32 player_idx);
void player_craft_warnings_init(WarnSpeechState *state);
s32 player_craft_warning_trigger_once(WarnSpeechState *state, s32 speech_id, u16 flags);

const u32 k_craft_lifecycle_type_ids[6] = { 1, 2, 3, 0xFFFF, 0, 0xFFFF };

const char k_craft_lifecycle_name_bstap[8] = "bstap";

const char k_craft_lifecycle_name_gian[8] = "gian";

const char k_craft_lifecycle_name_fspdr[8] = "fspdr";

const char k_craft_lifecycle_name_nstar[8] = "nstar";

const char k_craft_lifecycle_name_tfwc[8] = "tfwc";

const char k_craft_lifecycle_name_npc[4] = "npc";

const char k_craft_lifecycle_name_nbmbr[8] = "nbmbr";

const char k_craft_lifecycle_name_aat[4] = "aat";

const char k_craft_lifecycle_name_swspdr[8] = "swspdr";

const char k_craft_lifecycle_name_rstar[8] = "rstar";

const char k_craft_lifecycle_name_sinf[8] = "sinf";

const char k_craft_lifecycle_name_rcar[8] = "rcar";

const char k_craft_lifecycle_name_rcar_cnd[12] = "rcar_cnd";

extern u8 g_player_craft_slots[];
extern void mem_zero_dcache(void *, s32);
extern f32 craft_sample_ground_surface(void *, void *);
extern F5_PTR_CELL(void) g_world_sector;
extern s32 world_find_sector(s32, u16);
extern u8 g_game_ctx[];
extern u32 actor_list_add(u32, void *);
extern s32 sound_emitter_start_actor(s32, s32, s32, s32);
extern void craft_contrail_reset(u8);
extern u8 g_entity_type_lists[];
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void quat_to_matrix_convert(void *, void *);
extern f32 vec3_normalize(void *);
extern void vec3_cross(void *, void *, void *);
extern void mtx33_to_euler_deg(void *, void *);
extern u32 g_mission_flags;
extern void pose_set_euler(void *, f32, f32, f32);
extern f32 world_get_ground_height(void *, u16, void *);
extern void matrix_to_quat(void *, void *);
extern void camera_exit_turret_mode(u32);
extern void camera_exit_alt_chase_mode(u32);
extern void craft_pad_rumble_start(F5_RET_ABI(void *, s32), u32, s32);
extern s32 shadow_spawn_scorch_decal(f32, f32, f32, f32, u16, f32);
extern void *hob_inst_get_bounds(void *);
extern void explosion_spawn_delayed_burst(void *, u32, f32, f32, f32, f32, s32);
extern s32 sound_play_3d_weapon_sfx(s32, s32);
extern void explosion_spawn_cluster_debris(void *, f32, u8, u16, s32, s32);
extern void speech_queue_back(s32, u8, f32, u16);
extern void hud_target_visibility(void);
extern void camera_force_player_mode(u32, u8, s32);
extern u8 g_player_craft_mgr[];
extern void craft_pad_rumble_stop(F5_RET_ABI(void *, s32), u32);
extern void actor_destroy(u32);
extern s32 sndRemoveEmitter(void *);

static inline PlayerCraftSlot *get_ship(PlayerCraftMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->ships[idx], PlayerCraftSlot);
}

static inline void vec3_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline s32 has_flag(u32 flags, u32 mask) {
    return (flags & mask) == mask;
}

PlayerCraftSlot *player_craft_spawn(PlayerCraftMgr *mgr, u32 player_idx, s32 craft_type) {

    PlayerCraftSlot *ship;
    PlayerCraftState *sub;
    s32 i;
    u32 handle;

    player_craft_destroy(mgr, player_idx);
    F5_PTR_SET(mgr->ships[player_idx], PlayerCraftSlot, &((PlayerCraftSlot *)g_player_craft_slots)[player_idx]);
    mem_zero_dcache(&((PlayerCraftSlot *)g_player_craft_slots)[player_idx], 0x124);
    ship = F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot);
    F5_PTR_SET(ship->craft, PlayerCraftState, heap_alloc(0x49C, 0));
    sub = F5_PTR_GET(F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot)->craft, PlayerCraftState);

    sub->euler.z = 0.0f;
    sub->euler.y = 0.0f;
    sub->euler.x = 0.0f;
    sub->right.z = 0.0f;
    sub->right.y = 0.0f;
    sub->right.x = 0.0f;
    sub->ang_vel.z = 0.0f;
    sub->ang_vel.y = 0.0f;
    sub->ang_vel.x = 0.0f;
    sub->speed = 0.0f;
    sub->speed2 = 0.0f;
    sub->quat.x = 1.0f;
    sub->quat.y = 0.0f;
    sub->quat.z = 0.0f;
    sub->quat.w = 0.0f;
    sub->pose.fwd.x = 0.0f;
    sub->pose.fwd.y = 0.0f;
    sub->pose.fwd.z = 1.0f;
    sub->pose.up.x = 0.0f;
    sub->pose.up.y = 1.0f;
    sub->pose.up.z = 0.0f;
    sub->pose.vel.x = 0.0f;
    sub->pose.vel.y = 0.0f;
    sub->pose.vel.z = 0.0f;
    sub->accel_vec.x = 0.0f;
    sub->accel_vec.y = 0.0f;
    sub->accel_vec.z = 0.0f;
    sub->shield = 320.0f;
    sub->player_idx = 0;
    sub->weapon_slot = 0;
    sub->fire_state = 0;
    sub->fire_phase = 0;
    sub->alt_fire_phase = 0;
    sub->surf_norm.x = 0.0f;
    sub->surf_norm.y = 1.0f;
    sub->surf_norm.z = 0.0f;
    vec3_set(&sub->ground_norm, 0.0f, 1.0f, 0.0f);
    sub->ground_y = 0.0f;
    sub->exact_ground_y = 0.0f;
    sub->has_engine_snd = 0;
    sub->engine_sfx_id = -1;
    F5_PTR_SET(sub->shadow, SetupShadowObj, NULL);
    F5_PTR_SET(sub->exhaust, void, NULL);
    sub->slerp_vec.x = 0.0f;
    sub->slerp_vec.y = 1.0f;
    sub->slerp_vec.z = 0.0f;
    sub->slerp_w = 0.0f;
    sub->slerp_pad = 0.0f;
    sub->ambient_r = 0.0f;
    sub->ambient_g = 0.0f;
    sub->ambient_b = 0.0f;
    sub->turret_pitch = 0.0f;
    sub->turret_yaw = 0.0f;
    for (i = 0; i < 4; i++) {
        sub->gun_hp[i] = 0xFF;
        F5_PTR_SET(sub->turret_node[i], HpPartNode, NULL);
        F5_PTR_SET(sub->turret_part[i], HpPartObj, NULL);
    }
    sub->actor_id = 0xFFFF;
    sub->lock_target_id = 0xFFFF;
    vec3_set(&sub->lock_pos, 0.0f, 0.0f, 0.0f);
    sub->ammo = 6;
    sub->model_scale = 1.0f;
    sub->bound_radius = 1.0f;
    vec3_set(&sub->fallback_dir, 0.0f, 0.0f, 0.0f);
    sub->hangar_idx = 0;
    sub->safe_target = 0;
    sub->eff_pitch_max = 0.0f;
    sub->eff_pitch_min = 0.0f;
    sub->render_alpha = 1.0f;
    sub->fire_cooldown = 0.0f;
    sub->entry_side = 0;
    sub->exit_side = 0;
    sub->orig_side = 0;
    sub->slope_speed_scale = 1.0f;
    sub->ammo_timer = 0.0f;
    sub->return_timer = 0.0f;
    vec3_set(&sub->last_safe_pos, 0.0f, 0.0f, 0.0f);
    sub->hit_flash_timer = 0.0f;
    sub->death_kind = 0;
    sub->sec_cooldown = 0.0f;
    sub->roll_timer = 0.0f;
    sub->fall_start_y = 0.0f;
    sub->invuln_timer = 0.0f;
    sub->boost_timer = 0.0f;
    sub->drag_timer = 0.0f;
    sub->last_obj_id = 0xFFFF;
    sub->last_surf_id = 0xFFFF;
    sub->lock_sfx_handle = -1;
    sub->lock_state = 0;
    sub->shield_warn_armed = 0;
    sub->idle_timer = 0.0f;
    F5_PTR_SET(sub->model, void, NULL);
    sub->player_idx = player_idx;

    switch (craft_type) {
    case CRAFT_STAP:
        F5_FPTR_SET(F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot)->cfg_init_fn, CraftSlotInitFn, craft_cfg_init_stap);
        player_craft_respawn_at_start(mgr, player_idx);
        handle = actor_create(actor_player_stap_handler, F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot), 4, 0x64);
        break;
    case CRAFT_POLICE_CRUISER:
        F5_FPTR_SET(F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot)->cfg_init_fn, CraftSlotInitFn, craft_cfg_init_police_cruiser);
        player_craft_respawn_at_start(mgr, player_idx);
        handle = actor_create(actor_player_police_cruiser_handler, F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot), 4, 0x64);
        break;
    case CRAFT_FLASH_SPEEDER:
        if (g_is_indoor_sector_level != 0) {
            F5_FPTR_SET(F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot)->cfg_init_fn, CraftSlotInitFn, craft_cfg_init_flash_speeder_indoor);
        } else {
            F5_FPTR_SET(F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot)->cfg_init_fn, CraftSlotInitFn, craft_cfg_init_flash_speeder);
        }
        player_craft_respawn_at_start(mgr, player_idx);
        handle = actor_create(actor_player_flash_speeder_handler, F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot), 4, 0x64);
        break;
    case CRAFT_GIAN_SPEEDER:
        if (g_is_indoor_sector_level != 0) {
            F5_FPTR_SET(F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot)->cfg_init_fn, CraftSlotInitFn, craft_cfg_init_gian_indoor);
        } else {
            F5_FPTR_SET(F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot)->cfg_init_fn, CraftSlotInitFn, craft_cfg_init_gian);
        }
        player_craft_respawn_at_start(mgr, player_idx);
        handle = actor_create(actor_player_gian_handler, F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot), 4, 0x64);
        break;
    case CRAFT_NABOO_BOMBER:
        F5_FPTR_SET(F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot)->cfg_init_fn, CraftSlotInitFn, craft_cfg_init_bomber);
        player_craft_respawn_at_start(mgr, player_idx);
        handle = actor_create(actor_player_bomber_handler, F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot), 4, 0x64);
        break;
    case CRAFT_TF_GUNBOAT:
        F5_FPTR_SET(F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot)->cfg_init_fn, CraftSlotInitFn, craft_cfg_init_gunboat);
        player_craft_respawn_at_start(mgr, player_idx);
        handle = actor_create(actor_player_gunboat_handler, F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot), 4, 0x64);
        break;
    case CRAFT_AAT_TANK:
        F5_FPTR_SET(F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot)->cfg_init_fn, CraftSlotInitFn, craft_cfg_init_aat);
        player_craft_respawn_at_start(mgr, player_idx);
        handle = actor_create(actor_player_aat_handler, F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot), 4, 0x64);
        break;
    case CRAFT_SWAMP_SPEEDER:
        F5_FPTR_SET(F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot)->cfg_init_fn, CraftSlotInitFn, craft_cfg_init_swamp_speeder);
        player_craft_respawn_at_start(mgr, player_idx);
        handle = actor_create(actor_player_swamp_speeder_handler, F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot), 4, 0x64);
        break;
    case CRAFT_ROYAL_STARFIGHTER:
        F5_FPTR_SET(F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot)->cfg_init_fn, CraftSlotInitFn, craft_cfg_init_royal_starfighter);
        player_craft_respawn_at_start(mgr, player_idx);
        handle = actor_create(actor_player_royal_starfighter_handler, F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot), 4, 0x64);
        break;
    case CRAFT_SITH_INFILTRATOR:
        F5_FPTR_SET(F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot)->cfg_init_fn, CraftSlotInitFn, craft_cfg_init_sith_infiltrator);
        player_craft_respawn_at_start(mgr, player_idx);
        handle = actor_create(actor_player_sith_infiltrator_handler, F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot), 4, 0x64);
        break;
    default:
        F5_FPTR_SET(F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot)->cfg_init_fn, CraftSlotInitFn, craft_cfg_init_n1_starfighter);
        player_craft_respawn_at_start(mgr, player_idx);
        handle = actor_create(actor_player_n1_handler, F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot), 4, 0x64);
        break;
    }

    player_craft_bind_hardpoints(mgr, player_idx);
    mgr->actor_ids[player_idx] = handle;
    ((PlayerCraftState *)player_craft_get_state(mgr, player_idx))->actor_id = handle;
    sub->cam_mode_u.cam_mode_flags = 1;
    if (get_ship(mgr, player_idx)->flags & CRAFT_FLAG_SHIELD_WARN_ARMED) {
        sub->shield_warn_armed = 1;
    } else {
        sub->shield_warn_armed = 0;
    }
    if (has_flag(get_ship(mgr, player_idx)->flags, 0x100)) {
        player_craft_set_gravity(mgr, 60.0f);
    } else {
        player_craft_reset_gravity(mgr);
    }
    craft_pad_rumble_config_init(mgr, player_idx);
    return F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot);
}

static inline void hp_update_ground(PlayerCraftState *sub) {

    GroundHitInfo ground;
    sub->ground_y = craft_sample_ground_surface(sub, &ground);
    sub->surf_norm = ground.normal;
}

void player_craft_bind_hardpoints(PlayerCraftMgr *mgr, s32 player_idx) {

    HpVec3Pad sector_pos;
    s32 hp_idx;
    PlayerCraftSlot *ship = F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot);
    PlayerCraftState *sub = F5_PTR_GET(ship->craft, PlayerCraftState);

    if (g_is_indoor_sector_level != 0) {
        sector_pos.x = sub->pose.pos.x / 10.0f + F5_PTR_GET(F5_PTR_GET(g_world_sector, WorldSector)->origin, WorldOrigin)->off_x;
        sector_pos.y = sub->pose.pos.z / 10.0f + F5_PTR_GET(F5_PTR_GET(g_world_sector, WorldSector)->origin, WorldOrigin)->off_y;
        sector_pos.z = -sub->pose.pos.y / 10.0f + F5_PTR_GET(F5_PTR_GET(g_world_sector, WorldSector)->origin, WorldOrigin)->off_z;
        F5_PTR_GET(sub->model, CraftModelInst)->vis_id = world_find_sector(&sector_pos, 0xFFFF);
    }

    if (hob_inst_get_hardpoint_count(F5_PTR_GET(sub->model, CraftModelInst), "gn1", &hp_idx)) {
        sub->gun_hp[0] = hp_idx;
    } else {
        sub->gun_hp[0] = 0xFF;
    }
    if (hob_inst_get_hardpoint_count(F5_PTR_GET(sub->model, CraftModelInst), "gn2", &hp_idx)) {
        sub->gun_hp[1] = hp_idx;
    } else {
        sub->gun_hp[1] = 0xFF;
    }
    if (hob_inst_get_hardpoint_count(F5_PTR_GET(sub->model, CraftModelInst), "gn3", &hp_idx)) {
        sub->gun_hp[2] = hp_idx;
    } else {
        sub->gun_hp[2] = 0xFF;
    }
    if (hob_inst_get_hardpoint_count(F5_PTR_GET(sub->model, CraftModelInst), "gn4", &hp_idx)) {
        sub->gun_hp[3] = hp_idx;
    } else {
        sub->gun_hp[3] = 0xFF;
    }

    if (ship->craft_type == CRAFT_GIAN_SPEEDER) {
        F5_PTR_CELL(HpPartNode) node;
        HpPartObj *part;

        part = hob_inst_find_node_by_name(F5_PTR_GET(sub->model, CraftModelInst), "GnPrm1", &node);
        F5_PTR_SET(sub->turret_part[0], HpPartObj, part);
        F5_PTR_SET(sub->turret_node[0], HpPartNode, F5_PTR_GET(node, HpPartNode));
        F5_PTR_GET(part->part_mat, HpPartMat)->mat = F5_PTR_GET(node, HpPartNode)->mat;

        part = hob_inst_find_node_by_name(F5_PTR_GET(sub->model, CraftModelInst), "GnPrm2", &node);
        F5_PTR_SET(sub->turret_part[1], HpPartObj, part);
        F5_PTR_SET(sub->turret_node[1], HpPartNode, F5_PTR_GET(node, HpPartNode));
        F5_PTR_GET(part->part_mat, HpPartMat)->mat = F5_PTR_GET(node, HpPartNode)->mat;

        part = hob_inst_find_node_by_name(F5_PTR_GET(sub->model, CraftModelInst), "GnScdBrl", &node);
        F5_PTR_SET(sub->turret_part[2], HpPartObj, part);
        F5_PTR_SET(sub->turret_node[2], HpPartNode, F5_PTR_GET(node, HpPartNode));
        F5_PTR_GET(part->part_mat, HpPartMat)->mat = F5_PTR_GET(node, HpPartNode)->mat;
    }

    if (ship->craft_type == CRAFT_AAT_TANK) {
        F5_PTR_CELL(HpPartNode) node;
        HpPartObj *part;

        part = hob_inst_find_node_by_name(F5_PTR_GET(sub->model, CraftModelInst), "Barrel_F", &node);
        F5_PTR_SET(sub->turret_part[0], HpPartObj, part);
        F5_PTR_SET(sub->turret_node[0], HpPartNode, F5_PTR_GET(node, HpPartNode));
        F5_PTR_GET(part->part_mat, HpPartMat)->mat = F5_PTR_GET(node, HpPartNode)->mat;

        part = hob_inst_find_node_by_name(F5_PTR_GET(sub->model, CraftModelInst), "Side_Gun", &node);
        F5_PTR_SET(sub->turret_part[1], HpPartObj, part);
        F5_PTR_SET(sub->turret_node[1], HpPartNode, F5_PTR_GET(node, HpPartNode));
        F5_PTR_GET(part->part_mat, HpPartMat)->mat = F5_PTR_GET(node, HpPartNode)->mat;

        part = hob_inst_find_node_by_name(F5_PTR_GET(sub->model, CraftModelInst), "Turret", &node);
        F5_PTR_SET(sub->turret_part[3], HpPartObj, part);
        F5_PTR_SET(sub->turret_node[3], HpPartNode, F5_PTR_GET(node, HpPartNode));
        F5_PTR_GET(part->part_mat, HpPartMat)->mat = F5_PTR_GET(node, HpPartNode)->mat;
    }

    if (ship->craft_type == CRAFT_TF_GUNBOAT) {
        F5_PTR_CELL(HpPartNode) node;
        HpPartObj *part;

        part = hob_inst_find_node_by_name(F5_PTR_GET(sub->model, CraftModelInst), "GnPrmBrl", &node);
        F5_PTR_SET(sub->turret_part[0], HpPartObj, part);
        F5_PTR_SET(sub->turret_node[0], HpPartNode, F5_PTR_GET(node, HpPartNode));
        F5_PTR_GET(part->part_mat, HpPartMat)->mat = F5_PTR_GET(node, HpPartNode)->mat;

        part = hob_inst_find_node_by_name(F5_PTR_GET(sub->model, CraftModelInst), "GnScdBrl", &node);
        F5_PTR_SET(sub->turret_part[2], HpPartObj, part);
        F5_PTR_SET(sub->turret_node[2], HpPartNode, F5_PTR_GET(node, HpPartNode));
        F5_PTR_GET(part->part_mat, HpPartMat)->mat = F5_PTR_GET(node, HpPartNode)->mat;

        part = hob_inst_find_node_by_name(F5_PTR_GET(sub->model, CraftModelInst), "GnPrmTrt", &node);
        F5_PTR_SET(sub->turret_part[3], HpPartObj, part);
        F5_PTR_SET(sub->turret_node[3], HpPartNode, F5_PTR_GET(node, HpPartNode));
        F5_PTR_GET(part->part_mat, HpPartMat)->mat = F5_PTR_GET(node, HpPartNode)->mat;
    }

    if (ship->craft_type == CRAFT_FLASH_SPEEDER) {
        F5_PTR_CELL(HpPartNode) node;
        HpPartObj *part;

        part = hob_inst_find_node_by_name(F5_PTR_GET(sub->model, CraftModelInst), "Gun", &node);
        F5_PTR_SET(sub->turret_part[0], HpPartObj, part);
        F5_PTR_SET(sub->turret_node[0], HpPartNode, F5_PTR_GET(node, HpPartNode));
        F5_PTR_GET(part->part_mat, HpPartMat)->mat = F5_PTR_GET(node, HpPartNode)->mat;
    }

    if (ship->craft_type == CRAFT_SWAMP_SPEEDER) {
        F5_PTR_CELL(HpPartNode) node;
        HpPartObj *part;

        part = hob_inst_find_node_by_name(F5_PTR_GET(sub->model, CraftModelInst), "guns", &node);
        F5_PTR_SET(sub->turret_part[0], HpPartObj, part);
        F5_PTR_SET(sub->turret_node[0], HpPartNode, F5_PTR_GET(node, HpPartNode));
        F5_PTR_GET(part->part_mat, HpPartMat)->mat = F5_PTR_GET(node, HpPartNode)->mat;
    }

    hp_update_ground(sub);
}

static inline PlayerCraftSlot *get_ship_u2(PlayerCraftMgr *mgr, u32 idx) {
    if (idx >= 2) {
        return NULL;
    }
    return F5_PTR_GET(mgr->ships[idx], PlayerCraftSlot);
}

static inline void set_arr_bonus(PlayerCraftMgr *mgr, u32 idx, s32 slot, f32 bonus) {
    mgr->bonuses[idx].arr[slot] = bonus;
}

void player_craft_apply_upgrades(PlayerCraftMgr *mgr, u32 player_idx) {

    PlayerCraftSlot *ship = get_ship_u2(mgr, player_idx);
    PlayerCraftState *sub = F5_PTR_GET(get_ship_u2(mgr, player_idx)->craft, PlayerCraftState);

    if (((CraftGameCtx *)g_game_ctx)->upgrades & CRAFT_UPG_ADV_BLASTERS) {
        set_arr_bonus(mgr, player_idx, 0, 1.3f);
        mgr->bonus_flags |= CRAFT_BONUS_BLASTERS;
    }

    switch (ship->secondary_weapon) {
        case SEC_WPN_TORPEDO:
            if ((((CraftGameCtx *)g_game_ctx)->upgrades & CRAFT_UPG_SEEKER_TORPEDO) || (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_HOMING_MISSILES)) {
                ship->secondary_weapon = SEC_WPN_SEEKER_TORPEDO;
                player_idx[mgr->bonuses].upg_weap3 = 1.0f;
                mgr->bonus_flags |= CRAFT_BONUS_SEEKER_TORPEDO;
            } else if ((((CraftGameCtx *)g_game_ctx)->upgrades & CRAFT_UPG_ADV_TORPEDO) || (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_ADV_MISSILES)) {
                set_arr_bonus(mgr, player_idx, 2, 1.0f);
                mgr->bonus_flags |= CRAFT_BONUS_TORPEDO;
            }
            break;
        case SEC_WPN_MISSILE:
            if ((((CraftGameCtx *)g_game_ctx)->upgrades & CRAFT_UPG_ION_HOMING) || (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_CLUSTER_MISSILES)) {
                ship->secondary_weapon = SEC_WPN_ION_HOMING;
                player_idx[mgr->bonuses].upg_weap9 = 1.0f;
                mgr->bonus_flags |= CRAFT_BONUS_ION_HOMING;
            } else if ((((CraftGameCtx *)g_game_ctx)->upgrades & CRAFT_UPG_SEEKER_MISSILE) || (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_HOMING_MISSILES)) {
                ship->secondary_weapon = SEC_WPN_SEEKER_MISSILE;
                player_idx[mgr->bonuses].upg_weap8 = 1.0f;
                mgr->bonus_flags |= CRAFT_BONUS_SEEKER_MISSILE;
            } else if ((((CraftGameCtx *)g_game_ctx)->upgrades & CRAFT_UPG_ADV_MISSILE) || (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_ADV_MISSILES)) {
                set_arr_bonus(mgr, player_idx, 3, 1.0f);
                mgr->bonus_flags |= CRAFT_BONUS_MISSILE;
            }
            break;
        case SEC_WPN_BOMB:
        case SEC_WPN_CLUSTER_BOMB:
            if ((((CraftGameCtx *)g_game_ctx)->upgrades & CRAFT_UPG_ADV_BOMBS) || (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_ADV_BOMBS)) {
                player_idx[mgr->bonuses].homing_bonus = 1.0f;
                mgr->bonus_flags |= CRAFT_BONUS_HOMING_BOMB;
            }
            break;
    }

    if ((((CraftGameCtx *)g_game_ctx)->upgrades & CRAFT_UPG_ADV_SHIELDS) || (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_ADV_SHIELDS)) {
        set_arr_bonus(mgr, player_idx, 1, 1.0f);
        mgr->bonus_flags |= CRAFT_BONUS_SHIELDS;
        ship->max_shield *= 1.1f;
        sub->shield = ship->max_shield;
    }

    if ((((CraftGameCtx *)g_game_ctx)->upgrades & CRAFT_UPG_RAPID_FIRE) || (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_RAPID_FIRE)) {
        player_idx[mgr->bonuses].cooldown_mult = 0.85f;
        mgr->bonus_flags |= CRAFT_BONUS_RAPID_FIRE;
    }

    if (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_DOUBLE_WEAPONS) {
        ship->max_ammo <<= 1;
        sub->ammo = ship->max_ammo;
    }
}

void player_craft_resume(PlayerCraftMgr *mgr, u32 player_idx) {

    PlayerCraftSlot *sub;
    PlayerCraftSlot *sub2;
    PlayerCraftState *inner;
    u32 actor_entry;
    s32 i;
    f32 scale;
    Vec3f *v;

    if (player_idx >= 2U) {
        sub = NULL;
    } else {
        sub = F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot);
    }
    if (sub != NULL) {
        if (player_idx >= 2U) {
            sub2 = NULL;
        } else {
            sub2 = F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot);
        }
        inner = F5_PTR_GET(sub2->craft, PlayerCraftState);
        if (inner->has_engine_snd == 0) {
            if (inner->engine_sfx_id != -1) {
                sound_emitter_start_actor(inner->engine_emitter, inner, &inner->pose.up, inner->engine_sfx_id);
                inner->has_engine_snd = 1;
            }
        }
        if (inner->has_water_snd == 0) {
            switch (sub->craft_type) {
            case CRAFT_SWAMP_SPEEDER:
                sound_emitter_start_actor(inner->water_emitter, inner, &inner->pose.up, 0x31);
                inner->water_snd_state = 0;
                inner->has_water_snd = 1;
                break;
            case CRAFT_TF_GUNBOAT:
                sound_emitter_start_actor(inner->water_emitter, inner, &inner->pose.up, 0x30);
                inner->water_snd_state = 0;
                inner->has_water_snd = 1;
                break;
            }
        }
        pad_record_flags_clear_by_channel(player_idx);
        actor_entry = actor_get_entry(inner->actor_id);
        actor_list_add(((s32 *)g_entity_type_lists)[0], actor_entry);
        actor_list_add(((s32 *)g_entity_type_lists)[0x11], actor_entry);
        v = &inner->pose.vel;
        if (F5_PTR_GET(inner->model, CraftModelInst) != NULL) {
            i = 0;
            do {
                craft_contrail_reset(i);
                i++;
            } while (i == 0);
        }
        scale = sub->min_speed;
        inner->speed = scale;
        inner->pose.vel = inner->pose.fwd;
        inner->pose.vel.x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void vec3_set_u4(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void player_craft_reset_state(PlayerCraftMgr *mgr, s32 player_idx) {
    PlayerCraftSlot *sub;
    PlayerCraftState *inner;

    sub = F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot);
    inner = F5_PTR_GET(sub->craft, PlayerCraftState);
    ctrl_cfg_init_default(&mgr->ctrl[player_idx]);
    if (F5_FPTR_GET(sub->cfg_init_fn, CraftSlotInitFn) != NULL) {
        F5_FPTR_GET(sub->cfg_init_fn, CraftSlotInitFn)(sub);
    }
    g_player_ctrl_preset[player_idx] = g_selected_ctrl_preset;
    ctrl_cfg_apply_for_craft(&mgr->ctrl[player_idx], g_player_ctrl_preset[player_idx]);
    if (sub->flags & 8) {
        (mgr->ctrl + player_idx)->roll_btn_mask = 0;
    }
    if (sub->craft_type == CRAFT_STAP) {
        (mgr->ctrl + player_idx)->deadzone_y = 0.15f;
    }
    inner->euler.z = 0.0f;
    inner->euler.y = 0.0f;
    inner->euler.x = 0.0f;
    inner->right.z = 0.0f;
    inner->right.y = 0.0f;
    inner->right.x = 0.0f;
    inner->ang_vel.z = 0.0f;
    inner->ang_vel.y = 0.0f;
    inner->ang_vel.x = 0.0f;
    inner->speed = 0.0f;
    inner->speed2 = 0.0f;
    inner->quat.y = 0.0f;
    inner->quat.z = 0.0f;
    inner->quat.w = 0.0f;
    inner->pose.fwd.x = 0.0f;
    inner->pose.fwd.y = 0.0f;
    inner->pose.up.x = 0.0f;
    inner->pose.up.z = 0.0f;
    inner->pose.vel.x = 0.0f;
    inner->pose.vel.y = 0.0f;
    inner->pose.vel.z = 0.0f;
    inner->accel_vec.x = 0.0f;
    inner->accel_vec.y = 0.0f;
    inner->accel_vec.z = 0.0f;
    inner->player_idx = 0;
    inner->weapon_slot = 0;
    inner->fire_state = 0;
    inner->fire_phase = 0;
    inner->alt_fire_phase = 0;
    inner->quat.x = 1.0f;
    inner->pose.fwd.z = 1.0f;
    inner->pose.up.y = 1.0f;
    inner->shield = 320.0f;
    inner->surf_norm.x = 0.0f;
    inner->surf_norm.y = 1.0f;
    inner->surf_norm.z = 0.0f;
    vec3_set_u4(&inner->ground_norm, 0.0f, 1.0f, 0.0f);
    inner->ground_y = 0.0f;
    inner->exact_ground_y = 0.0f;
    inner->slerp_vec.x = 0.0f;
    inner->slerp_vec.y = 1.0f;
    inner->slerp_vec.z = 0.0f;
    inner->slerp_w = 0.0f;
    inner->slerp_pad = 0.0f;
    inner->ambient_r = 0.0f;
    inner->ambient_g = 0.0f;
    inner->ambient_b = 0.0f;
    inner->turret_pitch = 0.0f;
    inner->turret_yaw = 0.0f;
    vec3_set_u4(&inner->lock_pos, 0.0f, 0.0f, 0.0f);
    vec3_set_u4(&inner->fallback_dir, 0.0f, 0.0f, 0.0f);
    inner->lock_target_id = 0xFFFF;
    inner->eff_pitch_max = 0.0f;
    inner->eff_pitch_min = 0.0f;
    inner->render_alpha = 1.0f;
    inner->fire_cooldown = 0.0f;
    inner->hangar_idx = 0;
    inner->entry_side = 0;
    inner->slope_speed_scale = 1.0f;
    inner->ammo_timer = 0.0f;
    inner->return_timer = 0.0f;
    vec3_set_u4(&inner->last_safe_pos, 0.0f, 0.0f, 0.0f);
    inner->hit_flash_timer = 0.0f;
    inner->death_kind = 0;
    inner->sec_cooldown = 0.0f;
    inner->roll_timer = 0.0f;
    inner->fall_start_y = 0.0f;
    inner->invuln_timer = 0.0f;
    inner->boost_timer = 0.0f;
    inner->drag_timer = 0.0f;
    inner->idle_timer = 0.0f;
    inner->safe_target = 0;
    inner->shield_warn_armed = 0;
    inner->last_obj_id = 0xFFFF;
    inner->last_surf_id = 0xFFFF;
    inner->shield = sub->max_shield;
    inner->ammo = sub->max_ammo;
    player_craft_apply_upgrades(mgr, player_idx);
    sound_listener_snap_to_camera();
}

static inline void vec3_set_u5(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void apply_quat(PlayerCraftState *sub, Quat *q) {

    Mtx3x3Pad mtx;
    f32 inv;

    sub->quat = *q;
    inv = 1.0f / sqrtf(sub->quat.x * sub->quat.x + sub->quat.y * sub->quat.y +
                       sub->quat.z * sub->quat.z + sub->quat.w * sub->quat.w);
    if (inv < 1.0f) {
        sub->quat.x *= inv;
        sub->quat.y *= inv;
        sub->quat.z *= inv;
        sub->quat.w *= inv;
    }
    quat_to_matrix_convert(&sub->quat, &mtx);
    sub->pose.fwd.x = mtx.m[0][2];
    sub->pose.fwd.y = mtx.m[1][2];
    sub->pose.fwd.z = mtx.m[2][2];
    vec3_normalize(&sub->pose.fwd);
    sub->pose.up.x = mtx.m[0][1];
    sub->pose.up.y = mtx.m[1][1];
    sub->pose.up.z = mtx.m[2][1];
    vec3_normalize(&sub->pose.up);
    vec3_cross(&sub->right, &sub->pose.up, &sub->pose.fwd);
    vec3_normalize(&sub->right);
    mtx33_to_euler_deg(&mtx, &sub->euler);
    if (F5_PTR_GET(sub->model, CraftModelInst) != NULL) {
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(sub->model, CraftModelInst)->xform_data, u8) + 4, sub, sub->model_scale);
    }
}

static inline void update_ground(PlayerCraftState *sub) {

    GroundHitInfo ground;

    sub->ground_y = craft_sample_ground_surface(sub, &ground);
    sub->surf_norm = ground.normal;
}

static inline void set_mgr_flag(CraftCtrlCfg *s) {
    s->dirty_opts = 1;
}

void player_craft_respawn_at_start(PlayerCraftMgr *mgr, s32 player_idx) {

    Mtx3x3Pad mtx;
    PlayerCraftSlot *ship = F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot);
    PlayerCraftState *sub = F5_PTR_GET(ship->craft, PlayerCraftState);
    RespawnStartObj *start;
    u32 i;

    player_craft_reset_state(mgr, player_idx);
    sub->eff_pitch_max = ship->pitch_max;
    sub->eff_pitch_min = ship->pitch_min;

    if (F5_PTR_GET(mgr->checkpoints[player_idx], RespawnStartObj) == NULL && (start = level_obj_find_by_name("player_StartPosition")) != NULL) {
        sub->pose.pos = start->pos;
        pose_set_euler(sub, start->rotX, start->rotY, start->rotZ);
        pose_to_mtx34_scaled(&mtx, sub, 1.0f);
        mgr->min_y = start->min_y;
        mgr->max_y = start->max_y;
    } else if (F5_PTR_GET(mgr->checkpoints[player_idx], RespawnStartObj) != NULL) {
        sub->pose.pos = F5_PTR_GET(mgr->checkpoints[player_idx], RespawnStartObj)->pos;
        pose_set_euler(sub, F5_PTR_GET(mgr->checkpoints[player_idx], RespawnStartObj)->rotX, F5_PTR_GET(mgr->checkpoints[player_idx], RespawnStartObj)->rotY, F5_PTR_GET(mgr->checkpoints[player_idx], RespawnStartObj)->rotZ);
        pose_to_mtx34_scaled(&mtx, sub, 1.0f);
    } else {
        sub->pose.pos.x = 0.0f;
        sub->pose.pos.y = -10.0f;
        sub->pose.pos.z = 0.0f;
        sub->pose.fwd.x = 0.0f;
        sub->pose.fwd.y = 0.0f;
        sub->pose.fwd.z = 1.0f;
        sub->pose.up.x = 0.0f;
        sub->pose.up.y = 1.0f;
        sub->pose.up.z = 0.0f;
        mgr->min_y = -255.0f;
        mgr->max_y = 99999.0f;
        pose_to_mtx34_scaled(&mtx, sub, 1.0f);
    }

    if (g_has_heightmap_terrain != 0) {
        if (ship->flags & CRAFT_FLAG_GROUND_HOVER) {
            f32 h;
            if (ship->flags & CRAFT_FLAG_AMPHIBIOUS) {
                h = terrain_get_height_with_water(sub->pose.pos.x, sub->pose.pos.z, 0);
            } else {
                h = world_get_ground_height(sub, 0xFFFF, 0);
            }
            h -= ship->hover_height + 1.0f;
            sub->pose.pos.y = h;
        }
    }

    matrix_to_quat(&mtx, &sub->quat);
    apply_quat(sub, &sub->quat);

    if (F5_PTR_GET(sub->model, CraftModelInst) != NULL) {
        u32 j;
        player_craft_bind_hardpoints(mgr, player_idx);
        hud_craft_actor_message();
        update_ground(sub);
        for (j = 0; j < 1; j++) {
            craft_contrail_reset(j);
        }
    }

    if (g_is_indoor_sector_level == 0) {
        sub->invuln_timer = 5.0f;
    } else {
        sub->invuln_timer = 0.0f;
    }
    g_inactivity_timer = 0.0f;
    camera_exit_turret_mode(player_idx);
    camera_exit_alt_chase_mode(player_idx);
    hud_target_craft_state(0, 0);
    player_craft_warnings_init(mgr);
    mgr->speech.timer = 0;
    mgr->speech.last_id = -1;
    sound_listener_snap_to_camera();

    for (i = 0; i < 5U; i++) {
        vec3_set_u5(&sub->push_slots[i].pos, 0.0f, 0.0f, 0.0f);
        sub->push_slots[i].timer = 0.0f;
    }

    set_mgr_flag(&mgr->ctrl[0]);
    {
        PlayerCraftSlot *p = F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot);
        if (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_AUTO_LEVEL_ROLL) {
            p->flags |= CRAFT_FLAG_AUTO_LEVEL_ROLL;
        } else {
            p->flags &= ~CRAFT_FLAG_AUTO_LEVEL_ROLL;
        }
        if (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_AUTO_LEVEL_PITCH) {
            p->flags |= CRAFT_FLAG_AUTO_LEVEL_PITCH;
        } else {
            p->flags &= ~CRAFT_FLAG_AUTO_LEVEL_PITCH;
        }
        if (p->flags & CRAFT_FLAG_GROUND_HOVER) {
            p->flags |= CRAFT_FLAG_AUTO_LEVEL_PITCH;
        }
        if (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_HIDE_OBJ_MARKER) {
            g_mission_flags &= ~MISSION_FLAG_OBJ_ACTIVE;
        } else {
            g_mission_flags |= MISSION_FLAG_OBJ_ACTIVE;
        }
    }
}

static inline PlayerCraftSlot *get_ship_u6(PlayerCraftMgr *mgr, u32 idx) {
    if (idx >= 2) {
        return NULL;
    }
    return F5_PTR_GET(mgr->ships[idx], PlayerCraftSlot);
}

void player_craft_apply_damage(PlayerCraftMgr *mgr, u32 player_idx, DmgMsgInfo *hit) {

    PlayerCraftSlot *ship;
    PlayerCraftState *sub;
    u32 flags;

    if (g_inactivity_timer <= 2.5f) {
        return;
    }
    if (level_is_exiting() != 0) {
        return;
    }

    ship = get_ship_u6(mgr, player_idx);
    sub = F5_PTR_GET(get_ship_u6(mgr, player_idx)->craft, PlayerCraftState);

    if (g_mission_flags & MISSION_FLAG_FAILED) {
        return;
    }
    if (g_is_cutscene_active != 0) {
        return;
    }

    flags = ship->flags;
    if (has_flag(flags, CRAFT_FLAG_HANGAR_DOCKING) || has_flag(flags, CRAFT_FLAG_DEAD) || has_flag(flags, CRAFT_FLAG_DYING)) {
        return;
    }

    if (sub->shield < 0.0f) {
        player_craft_begin_death(mgr, 0, 0, NULL);
        return;
    }

    sub->shield -= hit->damage;

    if (F5_PTR_GET(hit->hit_type_ptr, u16) != NULL && hit->damage_type >= 0xE && sub->speed >= ship->cruise_speed) {
        if (*F5_PTR_GET(hit->hit_type_ptr, u16) == 2) {
            hit->sfx_id = 0x63;
            craft_pad_rumble_start(mgr, player_idx, 7);
        } else if (*F5_PTR_GET(hit->hit_type_ptr, u16) == 4) {
            craft_pad_rumble_start(mgr, player_idx, 7);
            hit->sfx_id = 0x63;
        }
    }

    if (hit->damage != 0) {
        if (hit->damage_type < 0xE) {
            hit->sfx_id = 0x67;
            if (hit->damage_type == 6) {
                craft_pad_rumble_start(mgr, player_idx, 7);
            } else {
                craft_pad_rumble_start(mgr, player_idx, 0);
            }
        }
        if (hit->damage_type == CRAFT_DMG_COLL_WATER) {
            hit->sfx_id = 0x64;
        } else if (hit->damage_type == CRAFT_DMG_COLL_TERRAIN) {
            hit->sfx_id = 0x62;
        }

        if (sub->shield <= 0.0f) {
            if (F5_PTR_GET(hit->hit_type_ptr, u16) != NULL) {
                if ((ship->flags & CRAFT_FLAG_AIRBORNE) && *F5_PTR_GET(hit->hit_type_ptr, u16) == 2) {
                    player_craft_begin_death(mgr, player_idx, 2, F5_PTR_GET(hit->hit_type_ptr, u16));
                    return;
                }
                if (g_has_heightmap_terrain != 0 && (ship->flags & CRAFT_FLAG_GROUND_HOVER) && *F5_PTR_GET(hit->hit_type_ptr, u16) == 3) {
                    player_craft_begin_death(mgr, player_idx, 3, F5_PTR_GET(hit->hit_type_ptr, u16));
                    return;
                }
            }
            if (sub->ground_y - sub->pose.pos.y > ship->hover_spring) {
                player_craft_begin_death(mgr, player_idx, 1, F5_PTR_GET(hit->hit_type_ptr, u16));
                return;
            }
            player_craft_begin_death(mgr, player_idx, 0, NULL);
        } else if (sub->shield_warn_armed != 0) {
            f32 ratio = sub->shield / ship->max_shield;
            if (ratio < 0.25f) {
                player_craft_warning_trigger_once(mgr, SPEECH_ID_SHIELD_ALARM, 0);
                player_craft_warning_trigger_once(mgr, SPEECH_ID_SHIELDS_CRITICAL, 1);
                sub->shield_warn_armed = 0;
                ship->flags &= ~CRAFT_FLAG_SHIELD_WARN_ARMED;
            } else if (ratio < 0.5f) {
                player_craft_warning_trigger_once(mgr, SPEECH_ID_SHIELDS_HALF, 1);
            }
        }
    }
}

static inline PlayerCraftSlot *get_slot(PlayerCraftMgr *obj, u32 idx) {
    if (idx >= 2) {
        return NULL;
    }
    return F5_PTR_GET(obj->ships[idx], PlayerCraftSlot);
}

static inline void vec3_zero(Vec3f *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

void player_craft_begin_death(PlayerCraftMgr *mgr, u32 player_idx, s32 death_kind, void *hit_info) {

    Vec3f center;
    PlayerCraftSlot *slot;
    PlayerCraftState *sub;
    BoundsSphere *sph;
    f32 rad2;
    f32 mult;
    s16 r;
    s32 snd;

    speech_fade_out_and_lock();
    speech_unlock();

    slot = F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot);
    sub = F5_PTR_GET(slot->craft, PlayerCraftState);
    sub->death_kind = death_kind;
    slot->flags |= CRAFT_FLAG_DEAD;
    g_player_death_exploded = 0;

    if (death_kind == 0 || death_kind == 2) {
        slot->flags |= CRAFT_FLAG_DYING;
        shadow_spawn_scorch_decal(sub->pose.pos.x, sub->pose.pos.z, 4.0f, 4.0f, 3, 0.2f);
    }

    craft_contrail_reset(0);
    sph = hob_inst_get_bounds(F5_PTR_GET(sub->model, void));
    center = sph->center;
    rad2 = sph->radiusSq;

    explosion_spawn_delayed_burst(&center, 0x14, sqrtf(rad2) * ((g_is_indoor_sector_level != 0) ? 0.7f : 0.9f), 0.1f, 0.03f, 0.15f, 0x65);
    sound_play_3d_weapon_sfx(sub, 0x65);
    explosion_spawn_cluster_debris(&center, sqrtf(rad2) * 1.7f, 2, 0xFFFF, 1, 1);

    slot->death_timer = 3.0f;
    if (g_is_indoor_sector_level == 0) {
        camera_enter_death_view(player_idx, sub->actor_id, death_kind, hit_info);
    } else {
        vec3_zero(&sub->pose.vel);
        vec3_zero(&sub->ang_vel);
    }

    if (death_kind == 3) {
        vec3_zero(&sub->pose.vel);
    }

    if (get_slot(mgr, player_idx)->craft_type != CRAFT_SITH_INFILTRATOR) {
        r = fx_rand_int() % 4;
        if (r >= 4) {
            r = 3;
        }
        switch (r) {
        case PLAYER_DEATH_VOICE_0:
            snd = 0x1D5;
            break;
        case PLAYER_DEATH_VOICE_1:
            snd = 0x1D8;
            break;
        case PLAYER_DEATH_VOICE_2:
            snd = 0x1DA;
            break;
        default:
            snd = 0x1D9;
            break;
        }
        speech_queue_back(snd, 0x73, 0, 0x10);
    }

    hud_target_visibility();
}

static inline void vec3_set_u8(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void vec3_add_scaled(Vec3f *dst, Vec3f *src, f32 s) {
    dst->x += s * src->x;
    dst->y += s * src->y;
    dst->z += s * src->z;
}

static inline void apply_quat_u8(PlayerCraftState *sub, Quat *q) {

    Mtx3x3Pad mtx;
    f32 inv;

    sub->quat = *q;
    inv = 1.0f / sqrtf(sub->quat.x * sub->quat.x + sub->quat.y * sub->quat.y +
                       sub->quat.z * sub->quat.z + sub->quat.w * sub->quat.w);
    if (inv < 1.0f) {
        sub->quat.x *= inv;
        sub->quat.y *= inv;
        sub->quat.z *= inv;
        sub->quat.w *= inv;
    }
    quat_to_matrix_convert(&sub->quat, &mtx);
    sub->pose.fwd.x = mtx.m[0][2];
    sub->pose.fwd.y = mtx.m[1][2];
    sub->pose.fwd.z = mtx.m[2][2];
    vec3_normalize(&sub->pose.fwd);
    sub->pose.up.x = mtx.m[0][1];
    sub->pose.up.y = mtx.m[1][1];
    sub->pose.up.z = mtx.m[2][1];
    vec3_normalize(&sub->pose.up);
    vec3_cross(&sub->right, &sub->pose.up, &sub->pose.fwd);
    vec3_normalize(&sub->right);
    mtx33_to_euler_deg(&mtx, &sub->euler);
    if (F5_PTR_GET(sub->model, CraftModelInst) != NULL) {
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(sub->model, CraftModelInst)->xform_data, u8) + 4, sub, sub->model_scale);
    }
}

static inline void explode_ship(PlayerCraftMgr *mgr, s32 player_idx, PlayerCraftState *sub) {

    BoundsSphere *bnd;
    Vec3f center;
    f32 r2;

    craft_contrail_reset(0);
    bnd = hob_inst_get_bounds(F5_PTR_GET(sub->model, CraftModelInst));
    center = bnd->center;
    r2 = bnd->radiusSq;
    explosion_spawn_delayed_burst(&center, 0x14, sqrtf(r2) * (g_is_indoor_sector_level ? 0.7f : 0.9f), 0.1f, 0.03f, 0.15f, 0x65);
    sound_play_3d_weapon_sfx(sub, 0x65);
    explosion_spawn_cluster_debris(&center, sqrtf(r2) * 1.7f, 2, 0xFFFF, 1, 1);
    g_player_death_exploded = 1;
    craft_pad_rumble_start(mgr, player_idx, 0xC);
}

void player_craft_update_death(PlayerCraftMgr *mgr, s32 player_idx, f32 dt) {

    if (mgr->lives[player_idx] != 0) {
        PlayerCraftSlot *ship = F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot);
        PlayerCraftState *sub = F5_PTR_GET(ship->craft, PlayerCraftState);

        ship->death_timer -= dt;
        if (ship->death_timer <= 0.0f) {
            if (!(g_game_state_flags & GAME_OPT_CHEAT_INFINITE_LIVES)) {
                mgr->lives[player_idx]--;
            }
            g_mission_outcome.lives_remaining--;
            if (mgr->lives[player_idx] == 0) {
                level_request_exit(0);
                return;
            }
            player_craft_respawn_at_start(mgr, player_idx);
            if (g_is_indoor_sector_level == 0) {
                camera_exit_death_view(player_idx);
            }
            camera_force_player_mode(player_idx, sub->cam_mode_u.cam_b.cam_mode_byte, sub->actor_id);
            g_time_scale = 1.0f;
            player_craft_warnings_init(mgr);
            if (ship->flags & CRAFT_FLAG_SHIELD_WARN_ARMED) {
                sub->shield_warn_armed = 1;
            } else {
                sub->shield_warn_armed = 0;
            }
        } else {
            if (g_is_indoor_sector_level == 0) {
                if (sub->death_kind == 1) {
                    if (!has_flag(ship->flags, CRAFT_FLAG_DYING)) {
                        craft_pad_rumble_start(mgr, player_idx, 0xB);
                        if (world_get_ground_height(sub, 0xFFFF, NULL) - sub->pose.pos.y < 2.0f) {
                            GroundHitInfo hit;
                            ship->death_timer = 2.0f;
                            vec3_set_u8(&sub->pose.vel, 0.0f, 0.0f, 0.0f);
                            ship->flags |= CRAFT_FLAG_DYING;
                            sub->pose.pos.y = world_get_ground_height(sub, F5_PTR_GET(sub->model, CraftModelInst)->vis_id, &hit.type);
                            if (hit.type == 3) {
                                sound_play_3d_weapon_sfx(sub, 0x64);
                            } else {
                                sound_play_3d_weapon_sfx(sub, 0x62);
                                if (g_player_death_exploded == 0) {
                                    shadow_spawn_scorch_decal(sub->pose.pos.x, sub->pose.pos.z, 4.0f, 4.0f, 3, 0.2f);
                                }
                            }
                        } else {
                            Quat q1;
                            Quat q2;
                            ship->death_timer = 10.0f;
                            sub->pose.vel.y += 5.0f;
                            vec3_add_scaled(&sub->pose.pos, &sub->pose.vel, dt);
                            quat_from_cardinal_axis_angle(&q1, 2, dt * 90.0f);
                            quat_multiply(&sub->quat, &q1, &q2);
                            apply_quat_u8(sub, &q2);
                        }
                    }
                }
            } else {
                if (!has_flag(ship->flags, CRAFT_FLAG_DYING)) {
                    ship->flags |= CRAFT_FLAG_DYING;
                    ship->death_timer = 2.0f;
                }
            }

            if (has_flag(ship->flags, CRAFT_FLAG_DYING) && g_player_death_exploded == 0) {
                explode_ship(mgr, player_idx, sub);
            }
        }
    }
}

static inline PlayerCraftSlot *get_ship_u9(PlayerCraftMgr *mgr, u32 idx) {
    if (idx >= 2) {
        return NULL;
    }
    return F5_PTR_GET(mgr->ships[idx], PlayerCraftSlot);
}

static inline void apply_quat_u9(PlayerCraftState *sub, Quat *q) {

    Mtx3x3Pad mtx;
    f32 inv;

    sub->quat = *q;
    inv = 1.0f / sqrtf(sub->quat.x * sub->quat.x + sub->quat.y * sub->quat.y +
                       sub->quat.z * sub->quat.z + sub->quat.w * sub->quat.w);
    if (inv < 1.0f) {
        sub->quat.x *= inv;
        sub->quat.y *= inv;
        sub->quat.z *= inv;
        sub->quat.w *= inv;
    }
    quat_to_matrix_convert(&sub->quat, &mtx);
    sub->pose.fwd.x = mtx.m[0][2];
    sub->pose.fwd.y = mtx.m[1][2];
    sub->pose.fwd.z = mtx.m[2][2];
    vec3_normalize(&sub->pose.fwd);
    sub->pose.up.x = mtx.m[0][1];
    sub->pose.up.y = mtx.m[1][1];
    sub->pose.up.z = mtx.m[2][1];
    vec3_normalize(&sub->pose.up);
    vec3_cross(&sub->right, &sub->pose.up, &sub->pose.fwd);
    vec3_normalize(&sub->right);
    mtx33_to_euler_deg(&mtx, &sub->euler);
    if (F5_PTR_GET(sub->model, CraftModelInst) != NULL) {
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(sub->model, CraftModelInst)->xform_data, u8) + 4, sub, sub->model_scale);
    }
}

static inline void update_ground_u9(PlayerCraftState *sub) {

    GroundHitInfo ground;
    sub->ground_y = craft_sample_ground_surface(sub, &ground);
    sub->surf_norm = ground.normal;
}

void player_craft_cycle_vehicle(u32 player_idx) {

    PlayerCraftSlot *ship = get_ship_u9(((PlayerCraftMgr *)g_player_craft_mgr), player_idx);
    PlayerCraftState *sub = F5_PTR_GET(ship->craft, PlayerCraftState);

    if (g_is_indoor_sector_level != 0 || g_has_heightmap_terrain != 0) {
        CraftPose savedBlock;
        Quat savedQuat;
        u32 shipType;
        u32 saved_cam_mode;
        u16 saved_vis_id;
        s32 handle;

        savedBlock = sub->pose;
        savedQuat = sub->quat;
        shipType = ship->craft_type;
        saved_cam_mode = sub->cam_mode_u.cam_mode_flags;
        saved_vis_id = F5_PTR_GET(sub->model, CraftModelInst)->vis_id;

        camera_cancel_blend(player_idx);

        if (F5_PTR_GET(((PlayerCraftMgr *)g_player_craft_mgr)->ships[player_idx], PlayerCraftSlot) != NULL) {
            craft_pad_rumble_stop(((PlayerCraftMgr *)g_player_craft_mgr), player_idx);
            actor_destroy(((PlayerCraftMgr *)g_player_craft_mgr)->actor_ids[player_idx]);
            mem_zero_dcache(&((PlayerCraftSlot *)g_player_craft_slots)[player_idx], sizeof(PlayerCraftSlot));
            F5_PTR_SET(((PlayerCraftMgr *)g_player_craft_mgr)->ships[player_idx], PlayerCraftSlot, NULL);
            ((PlayerCraftMgr *)g_player_craft_mgr)->actor_ids[player_idx] = 0xFFFF;
        }

        if (g_is_indoor_sector_level != 0) {
            if (g_current_level_id == LEVEL_BONUS_2) {
                do {
                    shipType++;
                    if (shipType == 10) {
                        shipType = 11;
                    }
                    if (shipType >= 12) {
                        shipType = 1;
                    }
                } while (shipType != 6 && shipType != 4 && shipType != 11);
            } else if (shipType == 2) {
                shipType = 3;
            } else if (shipType == 3) {
                shipType = 1;
            } else {
                shipType = 2;
            }
        } else {
            shipType++;
            if (shipType == 10) {
                shipType = 11;
            }
            if (shipType >= 12) {
                shipType = 1;
            }
            shipType = (ship->craft_type == CRAFT_STAP) ? 4 : 1;
        }

        player_craft_spawn(((PlayerCraftMgr *)g_player_craft_mgr), player_idx, shipType);
        handle = ((PlayerCraftMgr *)g_player_craft_mgr)->actor_ids[player_idx];
        ship = get_ship_u9(((PlayerCraftMgr *)g_player_craft_mgr), player_idx);
        sub = F5_PTR_GET(ship->craft, PlayerCraftState);
        sub->pose = savedBlock;
        apply_quat_u9(sub, &savedQuat);
        F5_PTR_GET(sub->model, CraftModelInst)->vis_id = saved_vis_id;
        update_ground_u9(sub);
        sub->cam_mode_u.cam_mode_flags = saved_cam_mode;
        camera_exit_turret_mode(player_idx);
        camera_exit_alt_chase_mode(player_idx);
        camera_force_player_mode(0, F5_U32_B3(&sub->cam_mode_u.cam_mode_flags), handle);
        sound_listener_snap_to_camera();

        ((PlayerCraftMgr *)g_player_craft_mgr)->ctrl[0].dirty_opts = 1;
        {
            PlayerCraftSlot *p0 = F5_PTR_GET(((PlayerCraftMgr *)g_player_craft_mgr)->ships[0], PlayerCraftSlot);
            if (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_AUTO_LEVEL_ROLL) {
                p0->flags |= CRAFT_FLAG_AUTO_LEVEL_ROLL;
            } else {
                p0->flags &= ~CRAFT_FLAG_AUTO_LEVEL_ROLL;
            }
            if (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_AUTO_LEVEL_PITCH) {
                p0->flags |= CRAFT_FLAG_AUTO_LEVEL_PITCH;
            } else {
                p0->flags &= ~CRAFT_FLAG_AUTO_LEVEL_PITCH;
            }
            if (p0->flags & CRAFT_FLAG_GROUND_HOVER) {
                p0->flags |= CRAFT_FLAG_AUTO_LEVEL_PITCH;
            }
        }
        if (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_HIDE_OBJ_MARKER) {
            g_mission_flags &= ~MISSION_FLAG_OBJ_ACTIVE;
        } else {
            g_mission_flags |= MISSION_FLAG_OBJ_ACTIVE;
        }
    }
}

static inline PlayerCraftSlot *get_ship_u10(PlayerCraftMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->ships[idx], PlayerCraftSlot);
}

static inline void set_flag(PlayerCraftSlot *ship, u32 mask) {
    ship->flags |= mask;
}

static inline void apply_quat_u10(PlayerCraftState *sub, Quat *q) {

    Mtx3x3Pad mtx;
    f32 inv;

    sub->quat = *q;
    inv = 1.0f / sqrtf(sub->quat.x * sub->quat.x + sub->quat.y * sub->quat.y +
                       sub->quat.z * sub->quat.z + sub->quat.w * sub->quat.w);
    if (inv < 1.0f) {
        sub->quat.x *= inv;
        sub->quat.y *= inv;
        sub->quat.z *= inv;
        sub->quat.w *= inv;
    }
    quat_to_matrix_convert(&sub->quat, &mtx);
    sub->pose.fwd.x = mtx.m[0][2];
    sub->pose.fwd.y = mtx.m[1][2];
    sub->pose.fwd.z = mtx.m[2][2];
    vec3_normalize(&sub->pose.fwd);
    sub->pose.up.x = mtx.m[0][1];
    sub->pose.up.y = mtx.m[1][1];
    sub->pose.up.z = mtx.m[2][1];
    vec3_normalize(&sub->pose.up);
    vec3_cross(&sub->right, &sub->pose.up, &sub->pose.fwd);
    vec3_normalize(&sub->right);
    mtx33_to_euler_deg(&mtx, &sub->euler);
    if (F5_PTR_GET(sub->model, CraftModelInst) != NULL) {
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(sub->model, CraftModelInst)->xform_data, u8) + 4, sub, sub->model_scale);
    }
}

static inline void update_ground_u10(PlayerCraftState *sub) {

    GroundHitInfo ground;

    sub->ground_y = craft_sample_ground_surface(sub, &ground);
    sub->surf_norm = ground.normal;
}

void player_craft_swap_vehicle(PlayerCraftMgr *mgr, u32 player_idx, s32 craft_type) {

    PlayerCraftSlot *ship;
    PlayerCraftState *sub;
    s32 had_flag;
    CraftPose saved_dock_xform;
    CraftPose saved_xform;
    Quat saved_quat;
    u16 saved_vis_id;
    u32 saved_cam_mode;
    u32 handle;

    ship = get_ship_u10(((PlayerCraftMgr *)g_player_craft_mgr), player_idx);
    sub = F5_PTR_GET(ship->craft, PlayerCraftState);
    had_flag = has_flag(ship->flags, CRAFT_FLAG_HANGAR_INSIDE);
    saved_dock_xform = sub->dock_xform;
    saved_xform = sub->pose;
    saved_quat = sub->quat;
    saved_vis_id = 0xFFFF;
    if (g_is_indoor_sector_level != 0) {
        if (F5_PTR_GET(sub->model, CraftModelInst) != NULL) {
            saved_vis_id = F5_PTR_GET(sub->model, CraftModelInst)->vis_id;
        }
    }
    saved_cam_mode = sub->cam_mode_u.cam_mode_flags;
    camera_cancel_blend(player_idx);
    if (F5_PTR_GET(((PlayerCraftMgr *)g_player_craft_mgr)->ships[player_idx], PlayerCraftSlot) != NULL) {
        craft_pad_rumble_stop(((PlayerCraftMgr *)g_player_craft_mgr), player_idx);
        actor_destroy(((PlayerCraftMgr *)g_player_craft_mgr)->actor_ids[player_idx]);
        mem_zero_dcache(((u8 (*)[0x124])g_player_craft_slots)[player_idx], 0x124);
        F5_PTR_SET(((PlayerCraftMgr *)g_player_craft_mgr)->ships[player_idx], PlayerCraftSlot, NULL);
        ((PlayerCraftMgr *)g_player_craft_mgr)->actor_ids[player_idx] = 0xFFFF;
    }
    player_craft_spawn(((PlayerCraftMgr *)g_player_craft_mgr), player_idx, craft_type);
    handle = ((PlayerCraftMgr *)g_player_craft_mgr)->actor_ids[player_idx];
    ship = get_ship_u10(((PlayerCraftMgr *)g_player_craft_mgr), player_idx);
    sub = F5_PTR_GET(ship->craft, PlayerCraftState);
    sub->pose = saved_xform;
    apply_quat_u10(sub, &saved_quat);
    if (g_is_indoor_sector_level != 0) {
        if (saved_vis_id != INVALID_IDX_U16) {
            F5_PTR_GET(sub->model, CraftModelInst)->vis_id = saved_vis_id;
        } else {
            Vec3f sector_pos;
            sector_pos.x = sub->pose.pos.x / 10.0f + F5_PTR_GET(F5_PTR_GET(g_world_sector, WorldSector)->origin, WorldOrigin)->off_x;
            sector_pos.y = sub->pose.pos.z / 10.0f + F5_PTR_GET(F5_PTR_GET(g_world_sector, WorldSector)->origin, WorldOrigin)->off_y;
            sector_pos.z = -sub->pose.pos.y / 10.0f + F5_PTR_GET(F5_PTR_GET(g_world_sector, WorldSector)->origin, WorldOrigin)->off_z;
            F5_PTR_GET(sub->model, CraftModelInst)->vis_id = world_find_sector(&sector_pos, 0xFFFF);
        }
    }
    update_ground_u10(sub);
    sub->cam_mode_u.cam_mode_flags = saved_cam_mode;
    sound_listener_snap_to_camera();
    if (had_flag != 0) {
        u32 flags = ship->flags;
        SwapCameraSlot *cam_slot;
        flags |= CRAFT_FLAG_HANGAR_INSIDE;
        flags |= CRAFT_FLAG_HANGAR_DOCKING;
        cam_slot = &g_camera_slots[player_idx];
        ship->flags = flags;
        cam_slot->target_actor_id = handle;
    } else {
        camera_exit_turret_mode(player_idx);
        camera_exit_alt_chase_mode(player_idx);
        camera_force_player_mode(0, F5_U32_B3(&sub->cam_mode_u.cam_mode_flags), handle);
    }
    sub->dock_xform = saved_dock_xform;
    ((PlayerCraftMgr *)g_player_craft_mgr)->ctrl[0].dirty_opts = 1;
    {
        PlayerCraftSlot *slot = F5_PTR_GET(((PlayerCraftMgr *)g_player_craft_mgr)->ships[player_idx], PlayerCraftSlot);
        if (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_AUTO_LEVEL_ROLL) {
            slot->flags |= CRAFT_FLAG_AUTO_LEVEL_ROLL;
        } else {
            slot->flags &= ~CRAFT_FLAG_AUTO_LEVEL_ROLL;
        }
        if (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_AUTO_LEVEL_PITCH) {
            slot->flags |= CRAFT_FLAG_AUTO_LEVEL_PITCH;
        } else {
            slot->flags &= ~CRAFT_FLAG_AUTO_LEVEL_PITCH;
        }
        if (slot->flags & CRAFT_FLAG_GROUND_HOVER) {
            slot->flags |= CRAFT_FLAG_AUTO_LEVEL_PITCH;
        }
        if (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_HIDE_OBJ_MARKER) {
            g_mission_flags &= ~MISSION_FLAG_OBJ_ACTIVE;
        } else {
            g_mission_flags |= MISSION_FLAG_OBJ_ACTIVE;
        }
    }
}

static inline PlayerCraftSlot *get_ship_u11(PlayerCraftMgr *mgr, u32 idx) {
    if (idx >= 2) {
        return NULL;
    }
    return F5_PTR_GET(mgr->ships[idx], PlayerCraftSlot);
}

static inline s32 get_model_id(s32 shipType) {

    if ((((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_SECRET_CAR) && shipType == CRAFT_GIAN_SPEEDER) {
        return (g_current_level_id == LEVEL_HUTTS_RETREAT) ? k_player_craft_rcar_cnd_model : k_player_craft_rcar_model;
    }
    return k_player_craft_model_names[shipType];
}

void player_craft_setup_model_and_sfx(PlayerCraftMgr *mgr, u32 player_idx, SetupActorEntry *task_entry) {

    PlayerCraftSlot *ship = get_ship_u11(mgr, player_idx);
    PlayerCraftState *sub = F5_PTR_GET(get_ship_u11(mgr, player_idx)->craft, PlayerCraftState);
    s32 soundId = -1;

    F5_PTR_SET(task_entry->data, PlayerCraftState, sub);
    F5_PTR_SET(task_entry->pos_ptr, PlayerCraftState, sub);

    model_asset_load_by_name(get_model_id(ship->craft_type));
    {
        CraftModelInst *m = hob_inst_create(get_model_id(ship->craft_type), 0);
        F5_PTR_SET(sub->model, CraftModelInst, m);
        F5_PTR_SET(task_entry->model, CraftModelInst, m);
        sub->model_scale = F5_PTR_GET(m->def, SetupModelDef)->base_scale * 0.008f;
    }

    if (ship->craft_type == CRAFT_SITH_INFILTRATOR) {
        sub->model_scale *= 0.4f;
    }
    if (ship->craft_type == CRAFT_GIAN_SPEEDER && (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_SECRET_CAR)) {
        sub->model_scale *= 1.2f;
    }

    sub->bound_radius = F5_PTR_GET(F5_PTR_GET(sub->model, CraftModelInst)->def, SetupModelDef)->bound_radius * sub->model_scale;
    actor_list_add(((SetupEntityLists *)g_entity_type_lists)->player_list, task_entry);
    actor_list_add(((SetupEntityLists *)g_entity_type_lists)->target_list, task_entry);
    actor_entry_set_faction(task_entry, 0);

    sub->has_engine_snd = 1;
    sub->has_water_snd = 0;

    craft_lighting_init(mgr, player_idx);
    F5_PTR_SET(sub->exhaust, void, craft_thruster_fx_create(F5_PTR_GET(sub->model, CraftModelInst), 0));
    F5_PTR_SET(sub->shadow, SetupShadowObj, NULL);

    switch (ship->craft_type) {
        case CRAFT_STAP:
            soundId = 1;
            if (g_has_heightmap_terrain != 0 || g_is_indoor_sector_level != 0) {
                F5_PTR_SET(sub->shadow, SetupShadowObj, shadow_mesh_alloc(2.0f, 2.0f, 4));
                if (F5_PTR_GET(sub->shadow, SetupShadowObj) != NULL) {
                    F5_PTR_GET(sub->shadow, SetupShadowObj)->alpha = 0.25f;
                }
            }
            break;
        case CRAFT_AAT_TANK:
            soundId = 0;
            if (g_has_heightmap_terrain != 0 || g_is_indoor_sector_level != 0) {
                F5_PTR_SET(sub->shadow, SetupShadowObj, shadow_mesh_alloc(3.9f, 3.9f, 6));
                if (F5_PTR_GET(sub->shadow, SetupShadowObj) != NULL) {
                    F5_PTR_GET(sub->shadow, SetupShadowObj)->alpha = 0.25f;
                }
            }
            break;
        case CRAFT_POLICE_CRUISER:
            soundId = 0x20;
            if (g_has_heightmap_terrain != 0 || g_is_indoor_sector_level != 0) {
                F5_PTR_SET(sub->shadow, SetupShadowObj, shadow_mesh_alloc(4.0f, 4.0f, 9));
                if (F5_PTR_GET(sub->shadow, SetupShadowObj) != NULL) {
                    F5_PTR_GET(sub->shadow, SetupShadowObj)->alpha = 1.0f;
                }
            }
            break;
        case CRAFT_FLASH_SPEEDER:
            soundId = 7;
            if (g_has_heightmap_terrain != 0 || g_is_indoor_sector_level != 0) {
                F5_PTR_SET(sub->shadow, SetupShadowObj, shadow_mesh_alloc(1.7f, 1.7f, 10));
                if (F5_PTR_GET(sub->shadow, SetupShadowObj) != NULL) {
                    F5_PTR_GET(sub->shadow, SetupShadowObj)->alpha = 0.25f;
                }
            }
            break;
        case CRAFT_GIAN_SPEEDER:
            if (g_has_heightmap_terrain != 0 || g_is_indoor_sector_level != 0) {
                soundId = 8;
                if (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_SECRET_CAR) {
                    F5_PTR_SET(sub->shadow, SetupShadowObj, shadow_mesh_alloc(1.6f, 2.8f, 2));
                    F5_PTR_GET(sub->shadow, SetupShadowObj)->y_offset = 0.5f;
                    soundId = 0x22;
                } else {
                    F5_PTR_SET(sub->shadow, SetupShadowObj, shadow_mesh_alloc(2.2f, 2.2f, 5));
                }
                if (F5_PTR_GET(sub->shadow, SetupShadowObj) != NULL) {
                    F5_PTR_GET(sub->shadow, SetupShadowObj)->alpha = 0.25f;
                }
            }
            break;
        case CRAFT_NABOO_BOMBER:
            soundId = 0x1B;
            if (g_has_heightmap_terrain != 0 || g_is_indoor_sector_level != 0) {
                F5_PTR_SET(sub->shadow, SetupShadowObj, shadow_mesh_alloc(4.0f, 4.0f, 12));
                if (F5_PTR_GET(sub->shadow, SetupShadowObj) != NULL) {
                    F5_PTR_GET(sub->shadow, SetupShadowObj)->alpha = 1.0f;
                }
            }
            break;
        case CRAFT_N1_STARFIGHTER:
            soundId = 0x1C;
            if (g_has_heightmap_terrain != 0 || g_is_indoor_sector_level != 0) {
                F5_PTR_SET(sub->shadow, SetupShadowObj, shadow_mesh_alloc(2.8f, 2.8f, 0));
                if (F5_PTR_GET(sub->shadow, SetupShadowObj) != NULL) {
                    F5_PTR_GET(sub->shadow, SetupShadowObj)->alpha = 1.0f;
                }
            }
            break;
        case CRAFT_ROYAL_STARFIGHTER:
            soundId = 0x21;
            if (g_has_heightmap_terrain != 0 || g_is_indoor_sector_level != 0) {
                F5_PTR_SET(sub->shadow, SetupShadowObj, shadow_mesh_alloc(2.8f, 2.8f, 0));
                if (F5_PTR_GET(sub->shadow, SetupShadowObj) != NULL) {
                    F5_PTR_GET(sub->shadow, SetupShadowObj)->alpha = 1.0f;
                }
            }
            break;
        case CRAFT_SITH_INFILTRATOR:
            soundId = 10;
            if (g_has_heightmap_terrain != 0 || g_is_indoor_sector_level != 0) {
                F5_PTR_SET(sub->shadow, SetupShadowObj, shadow_mesh_alloc(4.5f, 4.5f, 7));
                if (F5_PTR_GET(sub->shadow, SetupShadowObj) != NULL) {
                    F5_PTR_GET(sub->shadow, SetupShadowObj)->alpha = 1.0f;
                }
            }
            break;
        case CRAFT_SWAMP_SPEEDER:
            soundId = 0x26;
            if (g_has_heightmap_terrain != 0 || g_is_indoor_sector_level != 0) {
                F5_PTR_SET(sub->shadow, SetupShadowObj, NULL);
            }
            break;
        case CRAFT_TF_GUNBOAT:
            soundId = 9;
            if (g_has_heightmap_terrain != 0 || g_is_indoor_sector_level != 0) {
                F5_PTR_SET(sub->shadow, SetupShadowObj, NULL);
            }
            break;
    }

    if (!(g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)) {
        sound_emitter_start_actor(sub->engine_emitter, sub, &sub->pose.up, soundId);
        switch (ship->craft_type) {
            case CRAFT_SWAMP_SPEEDER:
                sound_emitter_start_actor(sub->water_emitter, sub, &sub->pose.up, 0x31);
                sub->water_snd_state = 0;
                sub->has_water_snd = 1;
                break;
            case CRAFT_TF_GUNBOAT:
                sound_emitter_start_actor(sub->water_emitter, sub, &sub->pose.up, 0x30);
                sub->water_snd_state = 0;
                sub->has_water_snd = 1;
                break;
        }
    } else {
        sub->has_engine_snd = 0;
    }

    sub->engine_sfx_id = soundId;
}

const char k_str_wnd_a[8] = "wnd_a";

static __inline__ PlayerCraftSlot *get_sub(PlayerCraftMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->ships[idx], PlayerCraftSlot);
}

static __inline__ s32 has_flag_u12(PlayerCraftSlot *sub, u32 mask) {
    return (sub->flags & mask) == mask;
}

void player_craft_render(PlayerCraftMgr *mgr, u32 player_idx, RenderDrawCtx *draw_ctx) {

    PlayerCraftSlot *sub;
    PlayerCraftState *inner;
    f32 alpha;
    s32 show;

    sub = get_sub(mgr, player_idx);
    inner = F5_PTR_GET(sub->craft, PlayerCraftState);
    alpha = camera_get_roll_blend(player_idx);
    if (alpha != 0.0f) {
        if (alpha > 1.0f) {
            alpha = 1.0f;
        }
        hob_inst_set_alpha_clamped(F5_PTR_GET(inner->model, CraftModelInst), (u32)(alpha * 255.0f));
        inner->render_alpha = alpha;
        show = 1;
        if ((get_sub(((PlayerCraftMgr *)g_player_craft_mgr), player_idx)->flags & CRAFT_FLAG_DYING) || (g_current_level_id == LEVEL_BONUS_2 && has_flag_u12(get_sub(((PlayerCraftMgr *)g_player_craft_mgr), player_idx), CRAFT_FLAG_DEAD))) {
            show = 0;
        }
        if (show) {
            if (hob_inst_submit_visible(draw_ctx, F5_PTR_GET(inner->model, CraftModelInst), 0, 2.0f * inner->bound_radius, 3) != 0) {
                craft_lighting_update(mgr, player_idx, draw_ctx->frame_dt);
                if (F5_PTR_GET(inner->exhaust, void) != NULL) {
                    craft_thruster_fx_update(F5_PTR_GET(inner->exhaust, void), &inner->pose.vel, draw_ctx->frame_dt);
                }
                if (F5_PTR_GET(inner->shadow, SetupShadowObj) != NULL && camera_should_draw_player_craft(inner->player_idx) != 0) {
                    shadow_mesh_submit(draw_ctx, inner, F5_PTR_GET(inner->shadow, SetupShadowObj), F5_PTR_GET(inner->model, CraftModelInst)->vis_id, has_flag_u12(get_sub(mgr, player_idx), CRAFT_FLAG_IGNORE_HAZARD));
                }
            }
        }
    } else {
        hob_inst_release_slot(F5_PTR_GET(inner->model, CraftModelInst));
    }
}

static inline void apply_quat_u13(PlayerCraftState *sub, Quat *q) {

    Mtx3x3Pad mtx;
    f32 inv;

    sub->quat = *q;
    inv = 1.0f / sqrtf(sub->quat.x * sub->quat.x + sub->quat.y * sub->quat.y +
                       sub->quat.z * sub->quat.z + sub->quat.w * sub->quat.w);
    if (inv < 1.0f) {
        sub->quat.x *= inv;
        sub->quat.y *= inv;
        sub->quat.z *= inv;
        sub->quat.w *= inv;
    }
    quat_to_matrix_convert(&sub->quat, &mtx);
    sub->pose.fwd.x = mtx.m[0][2];
    sub->pose.fwd.y = mtx.m[1][2];
    sub->pose.fwd.z = mtx.m[2][2];
    vec3_normalize(&sub->pose.fwd);
    sub->pose.up.x = mtx.m[0][1];
    sub->pose.up.y = mtx.m[1][1];
    sub->pose.up.z = mtx.m[2][1];
    vec3_normalize(&sub->pose.up);
    vec3_cross(&sub->right, &sub->pose.up, &sub->pose.fwd);
    vec3_normalize(&sub->right);
    mtx33_to_euler_deg(&mtx, &sub->euler);
    if (F5_PTR_GET(sub->model, CraftModelInst) != NULL) {
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(sub->model, CraftModelInst)->xform_data, u8) + 4, sub, sub->model_scale);
    }
}

static inline void set_basis_from_mtx(PlayerCraftState *sub, Mtx3x3Pad *m) {

    sub->pose.fwd.x = m->m[0][2];
    sub->pose.fwd.y = m->m[1][2];
    sub->pose.fwd.z = m->m[2][2];
    vec3_normalize(&sub->pose.fwd);
    sub->pose.up.x = m->m[0][1];
    sub->pose.up.y = m->m[1][1];
    sub->pose.up.z = m->m[2][1];
    vec3_normalize(&sub->pose.up);
    matrix_to_quat(m, &sub->quat);
}

void player_craft_warp_to_spawn_cfg(PlayerCraftMgr *mgr, s32 player_idx, WarpSpawnCfg *spawn_def) {

    Mtx3x3Pad mtx;
    PlayerCraftSlot *ship;
    PlayerCraftState *sub;
    f32 saved_shield;
    s32 saved_ammo;
    s32 saved_warn_armed;
    u32 i;

    if (F5_PTR_GET(spawn_def->craft_type, void) != NULL) {
        player_craft_swap_vehicle(mgr, player_idx, F5_PTR_GET(spawn_def->craft_type, void));
    }

    ship = F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot);
    sub = F5_PTR_GET(ship->craft, PlayerCraftState);
    saved_shield = sub->shield;
    saved_ammo = sub->ammo;
    saved_warn_armed = sub->shield_warn_armed;

    player_craft_reset_state(mgr, player_idx);

    sub->shield = saved_shield;
    sub->ammo = saved_ammo;
    sub->shield_warn_armed = saved_warn_armed;

    if (saved_warn_armed != 0) {
        ship->flags |= CRAFT_FLAG_SHIELD_WARN_ARMED;
    } else {
        ship->flags &= ~CRAFT_FLAG_SHIELD_WARN_ARMED;
    }

    sub->eff_pitch_max = ship->pitch_max;
    sub->eff_pitch_min = ship->pitch_min;

    pose_set_euler(sub, spawn_def->rotX, spawn_def->rotY, spawn_def->rotZ);
    pose_to_mtx34_scaled(&mtx, sub, 1.0f);

    sub->pose.pos = spawn_def->pos;
    set_basis_from_mtx(sub, &mtx);
    apply_quat_u13(sub, &sub->quat);

    hud_craft_actor_message();
    {
        GroundHitInfo ground;
        sub->ground_y = craft_sample_ground_surface(sub, &ground);
        sub->surf_norm = ground.normal;
    }
    hud_target_visibility();
    hud_target_craft_state(0, 0);
    sound_listener_snap_to_camera();

    for (i = 0; i < 1; i++) {
        craft_contrail_reset(i);
    }
}

void player_craft_slots_lifecycle(s32 is_startup, s32 slot_idx) {

    PlayerCraftSlot *slot;
    PlayerCraftSlot *end_slot;
    s32 remaining;

    if (slot_idx == INVALID_IDX_U16) {
        if (is_startup != 0) {
            slot = ((PlayerCraftSlot *)g_player_craft_slots);
            remaining = 1;
            do {
                slot->craft_type = 0;
                F5_FPTR_SET(slot->cfg_init_fn, CraftSlotInitFn, NULL);
                player_craft_slot_set_flags(slot, 0);
                remaining -= 1;
                slot++;
            } while (remaining != -1);
        } else if (((PlayerCraftSlot *)g_player_craft_slots) != NULL) {
            end_slot = ((PlayerCraftSlot *)g_player_craft_slots) + 2;
            if (end_slot != ((PlayerCraftSlot *)g_player_craft_slots)) {
                do {
                    end_slot--;
                } while (end_slot != ((PlayerCraftSlot *)g_player_craft_slots));
            }
        }
    }
}

void player_craft_slot_set_flags(PlayerCraftSlot *slot, s32 flags) {
    slot->flags = flags;
}

void *player_craft_get_state(PlayerCraftMgr *mgr, u32 player_idx) {
    PlayerCraftSlot *sub;

    if (player_idx >= 2U) {
        sub = NULL;
    } else {
        sub = F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot);
    }
    return F5_PTR_GET(sub->craft, void);
}

void player_craft_sync_option_flags(PlayerCraftMgr *mgr, s32 player_idx) {

    PlayerCraftSlot *sub;

    mgr->ctrl[0].dirty_opts = 1;
    sub = F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot);
    if (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_AUTO_LEVEL_ROLL) {
        sub->flags |= CRAFT_FLAG_AUTO_LEVEL_ROLL;
    } else {
        sub->flags &= ~CRAFT_FLAG_AUTO_LEVEL_ROLL;
    }
    if (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_AUTO_LEVEL_PITCH) {
        sub->flags |= CRAFT_FLAG_AUTO_LEVEL_PITCH;
    } else {
        sub->flags &= ~CRAFT_FLAG_AUTO_LEVEL_PITCH;
    }
    if (sub->flags & CRAFT_FLAG_GROUND_HOVER) {
        sub->flags |= CRAFT_FLAG_AUTO_LEVEL_PITCH;
    }
    if (((CraftGameCtx *)g_game_ctx)->flags & GAME_OPT_HIDE_OBJ_MARKER) {
        g_mission_flags &= ~MISSION_FLAG_OBJ_ACTIVE;
    } else {
        g_mission_flags |= MISSION_FLAG_OBJ_ACTIVE;
    }
}

void player_craft_destroy(PlayerCraftMgr *mgr, s32 player_idx) {

    if (F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot) != NULL) {
        craft_pad_rumble_stop(mgr, player_idx);
        actor_destroy(mgr->actor_ids[player_idx]);
        mem_zero_dcache(&((PlayerCraftSlot *)g_player_craft_slots)[player_idx], 0x124);
        F5_PTR_SET(mgr->ships[player_idx], PlayerCraftSlot, NULL);
        mgr->actor_ids[player_idx] = 0xFFFF;
    }
}

void player_craft_suspend(PlayerCraftMgr *mgr, u32 player_idx) {

    PlayerCraftSlot *sub;
    BFNPlayerCraftState *craft;
    s32 actor_entry;

    if (player_idx >= 2U) {
        sub = NULL;
    } else {
        sub = F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot);
    }
    if (sub != NULL) {
        if (player_idx >= 2U) {
            sub = NULL;
        } else {
            sub = F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot);
        }
        craft = (BFNPlayerCraftState *)F5_PTR_GET(sub->craft, PlayerCraftState);
        craft_pad_rumble_stop(mgr, 0);
        pad_controllers_reset_all();
        if (craft->emitter_active != 0) {
            sndRemoveEmitter(craft->engine_emitter);
            craft->emitter_active = 0;
        }
        if (craft->emitter_active_b != 0) {
            sndRemoveEmitter(craft->water_emitter);
            craft->emitter_active_b = 0;
        }
        hud_target_visibility();
        actor_entry = actor_get_entry(craft->actor_id);
        actor_list_remove(((s32 *)g_entity_type_lists)[0], actor_entry);
        actor_list_remove(((s32 *)g_entity_type_lists)[0x11], actor_entry);
    }
}

void player_craft_play_death_speech(PlayerCraftMgr *mgr, u32 player_idx) {

    PlayerCraftSlot *sub;
    s16 r;
    s32 snd;

    if (player_idx >= 2U) {
        sub = NULL;
    } else {
        sub = F5_PTR_GET(mgr->ships[player_idx], PlayerCraftSlot);
    }
    if (sub->craft_type != CRAFT_SITH_INFILTRATOR) {
        r = fx_rand_int() % 4;
        if (r >= 4) {
            r = 3;
        }
        switch (r) {
        case PLAYER_DEATH_VOICE_0:
            snd = 0x1D5;
            break;
        case PLAYER_DEATH_VOICE_1:
            snd = 0x1D8;
            break;
        case PLAYER_DEATH_VOICE_2:
            snd = 0x1DA;
            break;
        default:
            snd = 0x1D9;
            break;
        }
        speech_queue_back(snd, 0x73, 0, 0x10);
    }
}

void player_craft_cleanup_resources(s32 unused_arg, PlayerCraftState *craft) {

    void *shadow;
    void *exhaust;
    void *model_instance;

    if (craft->has_engine_snd != 0) {
        sndRemoveEmitter(craft->engine_emitter);
        craft->has_engine_snd = 0U;
    }
    if (craft->has_water_snd != 0) {
        sndRemoveEmitter(craft->water_emitter);
        craft->has_water_snd = 0U;
    }
    shadow = F5_PTR_GET(craft->shadow, void);
    if (shadow != NULL) {
        heap_free(shadow);
        F5_PTR_SET(craft->shadow, void, NULL);
    }
    exhaust = F5_PTR_GET(craft->exhaust, void);
    if (exhaust != NULL) {
        craft_thruster_fx_destroy(exhaust);
        F5_PTR_SET(craft->exhaust, void, NULL);
    }
    model_instance = F5_PTR_GET(craft->model, void);
    if (model_instance != NULL) {
        hob_inst_destroy(model_instance);
        F5_PTR_SET(craft->model, void, NULL);
    }
    hud_target_visibility();
}

void player_craft_warnings_init(WarnSpeechState *state) {
    s32 *flag_ptr;
    s32 i;

    i = 2;
    flag_ptr = &state->flags[2];
    do {
        *flag_ptr = 0;
        i -= 1;
        flag_ptr -= 1;
    } while (i >= 0);
    state->ids[0] = SPEECH_ID_SHIELDS_HALF;
    state->ids[1] = SPEECH_ID_SHIELDS_CRITICAL;
    state->ids[2] = SPEECH_ID_SHIELD_ALARM;
}

void player_craft_speech_play_nonrepeat(WarnSpeechState *state, s32 speech_id, u16 flags) {

    if ((speech_id != state->last_id) && (speech_id != SPEECH_ID_NONE)) {
        speech_queue_back(speech_id, 0x73, 0, flags);
        state->last_id = speech_id;
        state->timer = 5.0f;
    }
}

s32 player_craft_warning_trigger_once(WarnSpeechState *state, s32 speech_id, u16 flags) {

    s32 i;

    if (speech_id == SPEECH_ID_NONE) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (state->ids[i] == speech_id) {
            if (state->flags[i] != 0) {
                return 0;
            }
            state->flags[i] = 1;
            break;
        }
    }
    if (speech_id == SPEECH_ID_SHIELDS_CRITICAL) {
        speech_queue_back(SPEECH_ID_SHIELDS_CRITICAL, 0x78, 0, flags);
    } else {
        speech_queue_back(speech_id, 0x73, 0, flags);
    }
    state->last_id = speech_id;
    state->timer = 5.0f;
    return 1;
}

void player_craft_warning_clear(WarnSpeechState *state, s32 speech_id) {
    s32 i;

    if (speech_id != SPEECH_ID_NONE) {
        for (i = 0; i < 3; i++) {
            if (state->ids[i] == speech_id) {
                state->flags[i] = 0;
                break;
            }
        }
    }
}

void player_craft_speech_tick(WarnSpeechState *state, f32 dt) {
    f32 timer;

    timer = state->timer;
    if (timer > 0.0f) {
        state->timer = timer - dt;
    }
}

void player_craft_slots_startup(void) {
    player_craft_slots_lifecycle(1, 0xFFFF);
}

void player_craft_slots_shutdown(void) {
    player_craft_slots_lifecycle(0, 0xFFFF);
}
