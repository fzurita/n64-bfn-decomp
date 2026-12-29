/* Merged Pure-C TU: overlay/fx/craft_controls (20 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "ovl_types.h"

typedef enum ControlsCraftFlagBits {
    CRAFT_FLAG_AIRBORNE           = 0x00000004,
    CRAFT_FLAG_GROUND_HOVER       = 0x00000008,
    CRAFT_FLAG_TURRET_AUTO_CENTER = 0x00000200,
    CRAFT_FLAG_CAN_STRAFE         = 0x00000400,
    CRAFT_FLAG_DRIFT_GRIP         = 0x00000800,
    CRAFT_FLAG_STICK_THROTTLE     = 0x00001000,
    CRAFT_FLAG_TURRET_PITCH_AIM   = 0x00002000,
    CRAFT_FLAG_NO_HOVER_BOB       = 0x00008000,
    CRAFT_FLAG_AUTOPILOT          = 0x00010000,
    CRAFT_FLAG_DYING              = 0x00080000,
    CRAFT_FLAG_DEAD               = 0x00100000,
    CRAFT_FLAG_OUT_OF_BOUNDS      = 0x00400000,
    CRAFT_FLAG_FALLING            = 0x04000000,
    CRAFT_FLAG_OVERRIDE_STEER     = 0x10000000,
    CRAFT_FLAG_NO_RECOIL          = 0x40000000
} ControlsCraftFlagBits;

typedef struct {
    f32 m[3][3];
} Mtx3x3;

typedef struct {
    f32 m[3][4];
} Mtx3x4;

typedef struct {
    Vec3f pos;      /* 0x00 */
    Vec3f fwd;      /* 0x0C */
    Vec3f up;       /* 0x18 */
    Vec3f vel;      /* 0x24 */
} CraftPose;

typedef struct {
    CraftPose p;
    u8 pad[0x10];
} PaddedPose;

typedef struct {
    Vec3f v;
    u8 pad[0x34];
} PaddedVec3;

typedef struct {
    u8 data[0x40];
} MtxBuf40;

typedef struct {
    u32 w[4];
} AutoaimTargetTypes;

typedef struct {
    f32 xy;
    f32 z;
    f32 speed;
} CraftLaserCfg;

typedef struct {
    s16 msg_type;
    u8 pad2[0x1A];
    f32 damage;
    u8 pad20[0x20];
} SecondaryMsgEvt;

typedef struct {
    /* 0x00 */ Vec3f vel;
    /* 0x0C */ f32 timer;
    /* 0x10 */ s32 active;
    /* 0x14 */ s32 weapon_type;
} RecoilSlot;

typedef struct {
    u16 f[18];
} CtrlPresetMap;

typedef struct {
    u8 pad0[4];
    Mtx3x4 mtx;
} PartMtxNode;

typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(PartMtxNode) sub;
} PartHolder;

typedef struct {
    u8 pad0[0x14];
    Mtx3x4 mat;
} PartResetSrc;

typedef struct {
    u8 pad0[0x44];
    s32 flags;
    f32 x, y, z;
} PartRotOwner;

typedef struct {
    u8 pad0[0xE];
    u16 actor_id;
    u8 pad10[0xC];
    F5_PTR_CELL(u8) part_table;
} CraftModelNode;

typedef struct {
    /* 0x000 */ CraftPose pose;
    /* 0x030 */ F5_PTR_CELL(CraftModelNode) model_node;
    /* 0x034 */ u8 pad34[0x1C];
    /* 0x050 */ Vec3f euler;
    /* 0x05C */ u8 pad5C[0x1C];
    /* 0x078 */ f32 speed;
    /* 0x07C */ f32 speed2;
    /* 0x080 */ u8 pad80[0xB8];
    /* 0x138 */ s32 pad_idx;
    /* 0x13C */ f32 fire_timer;
    /* 0x140 */ u8 pad140[4];
    /* 0x144 */ u8 shot_cnt;
    /* 0x145 */ u8 barrel_idx;
    /* 0x146 */ u8 pad146[2];
    /* 0x148 */ s32 secondary_ammo;
    /* 0x14C */ u8 pad14C[4];
    /* 0x150 */ f32 boost_energy;
    /* 0x154 */ u8 pad154[0x1AC];
    /* 0x300 */ f32 turret_pitch;
    /* 0x304 */ f32 turret_yaw;
    /* 0x308 */ union {
        u8 hardpoints[0x24];
        struct {
            u8 hp_main;
            u8 hp_pad;
            u8 hp_alt;
            u8 hp_gunboat;
            F5_PTR_CELL(void) partsA[4];
            F5_PTR_CELL(void) partsB[4];
        } turret;
    } hp;
    /* 0x32C */ s32 gunboat_mode;
    /* 0x330 */ s32 target_id;
    /* 0x334 */ Vec3f target_pos;
    /* 0x340 */ f32 model_scale;
    /* 0x344 */ u8 pad344[0x34];
    /* 0x378 */ f32 hover_roll_bias;
    /* 0x37C */ u8 pad37C[0x50];
    /* 0x3CC */ f32 recoil_timer;
    /* 0x3D0 */ f32 recoil_scale;
    /* 0x3D4 */ u8 pad3D4[4];
    /* 0x3D8 */ f32 speed_override;
    /* 0x3DC */ u8 pad3DC[0xC];
    /* 0x3E8 */ RecoilSlot recoil[5];
} PlayerCraftState;

typedef struct {
    /* 0x000 */ Vec3f accel;
    /* 0x00C */ Vec3f rot_input;
    /* 0x018 */ Vec3f rot_rate_scale;
    /* 0x024 */ f32 throttle;
    /* 0x028 */ u8 pad028[0x44];
    /* 0x06C */ F5_PTR_CELL(PlayerCraftState) ship;
    /* 0x070 */ f32 minSpeed;
    /* 0x074 */ f32 maxSpeed;
    /* 0x078 */ f32 cruiseSpeed;
    /* 0x07C */ u8 pad07C[0x0C];
    /* 0x088 */ f32 roll_max_rate;
    /* 0x08C */ f32 roll_accel;
    /* 0x090 */ f32 roll_damping;
    /* 0x094 */ f32 roll_stick_gain;
    /* 0x098 */ u8 pad098[0x08];
    /* 0x0A0 */ f32 pitch_max_rate;
    /* 0x0A4 */ u8 pad0A4[0x08];
    /* 0x0AC */ f32 pitch_damping;
    /* 0x0B0 */ f32 pitch_accel;
    /* 0x0B4 */ f32 pitch_stick_gain;
    /* 0x0B8 */ f32 pitch_up_gain;
    /* 0x0BC */ u8 pad0BC[0x08];
    /* 0x0C4 */ f32 yaw_max_rate;
    /* 0x0C8 */ f32 yaw_damping;
    /* 0x0CC */ f32 yaw_stick_gain;
    /* 0x0D0 */ f32 turret_yaw_speed;
    /* 0x0D4 */ f32 turret_yaw_min;
    /* 0x0D8 */ f32 turret_yaw_max;
    /* 0x0DC */ f32 turret_pitch_speed;
    /* 0x0E0 */ f32 turret_pitch_min;
    /* 0x0E4 */ f32 turret_pitch_max;
    /* 0x0E8 */ u8 pad0E8[0x28];
    /* 0x110 */ s32 secondary_weapon_type;
    /* 0x114 */ u8 pad114[4];
    /* 0x118 */ s32 type;
    /* 0x11C */ s32 sub_type;
    /* 0x120 */ u32 flags;
} PlayerCraftSlot;

typedef struct {
    /* 0x00 */ u32 fire_mask;
    /* 0x04 */ u32 secondary_fire_mask;
    /* 0x08 */ u32 roll_axis;
    /* 0x0C */ u32 roll_neg_mask;
    /* 0x10 */ u32 roll_pos_mask;
    /* 0x14 */ f32 roll_btn_scale;
    /* 0x18 */ u32 pitch_axis;
    /* 0x1C */ u32 pitch_pos_mask;
    /* 0x20 */ u32 pitch_neg_mask;
    /* 0x24 */ f32 pitch_btn_scale;
    /* 0x28 */ u32 accel_mask;
    /* 0x2C */ u32 brake_mask1;
    /* 0x30 */ u32 brake_mask2;
    /* 0x34 */ u32 lock_mask;
    /* 0x38 */ u32 cam_toggle_mask;
    /* 0x3C */ u32 cam_mode6_mask;
    /* 0x40 */ u32 cam_mode5_mask;
    /* 0x44 */ u32 cam_mode1_mask;
    /* 0x48 */ u32 roll_mod_mask;
    /* 0x4C */ f32 roll_mod_scale;
    /* 0x50 */ u32 boost_mask;
    /* 0x54 */ f32 boost_scale;
    /* 0x58 */ u32 hold_mask;
    /* 0x5C */ u32 roll_alt_mask1;
    /* 0x60 */ u32 roll_alt_mask2;
    /* 0x64 */ u32 stick_throttle;
    /* 0x68 */ f32 speed_scale;
    /* 0x6C */ s32 invert_pitch;
    /* 0x70 */ f32 deadzone_x;
    /* 0x74 */ f32 deadzone_y;
    /* 0x78 */ f32 curve_x;
    /* 0x7C */ f32 curve_y;
    /* 0x80 */ f32 sens_x;
    /* 0x84 */ f32 sens_y;
} CraftCtrlCfg;

typedef struct {
    f32 dmg_scale;       /* +0x00 */
    f32 stat_04[8];      /* +0x04 */
    f32 fire_rate_scale; /* +0x24 */
    f32 stat_28[2];      /* +0x28 */
} CraftStatBlock;

typedef struct {
    /* 0x000 */ u8 pad000[0x2C];
    /* 0x02C */ CraftCtrlCfg ctrl[2];
    /* 0x13C */ u8 pad13C[8];
    /* 0x144 */ u16 upgrade_flags;
    /* 0x148 */ CraftStatBlock stats[2];
    /* 0x1A8 */ u8 pad1A8[8];
    /* 0x1B0 */ F5_PTR_CELL(PlayerCraftSlot) players[2];
} PlayerCraftMgr;

extern CtrlPresetMap k_ctrl_preset_mappings[];
extern u8 g_game_ctx[];
extern PadSlotRec g_pad_slots[];
extern s32 g_cam_toggle_btn_held;
extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern AutoaimTargetTypes k_autoaim_target_types;
extern f32 k_craft_primary_damage[];
extern f32 k_craft_autoaim_dist[];
extern f32 k_craft_autoaim_lead[];
extern f32 k_craft_autoaim_cone_deg[];
extern u8 k_craft_autoaim_hardpoint[];
extern u8 k_craft_primary_hardpoints[][2];
extern CraftLaserCfg k_craft_laser_cfg_indoor[];
extern CraftLaserCfg k_craft_laser_cfg_terrain[];
extern CraftLaserCfg k_craft_laser_cfg_space[];
extern CraftCtrlCfg g_player_ctrl_cfg;
extern u8 k_craft_secondary_hardpoints[];

extern f32 float_fmod_wrap(f32, f32);
extern void camera_cycle_player_view(u32);
extern void camera_switch_player_mode(u32, s32);
extern void camera_exit_turret_mode(s32);
extern void camera_enter_turret_mode(s32, s32);
extern f32 __cosf(f32);
extern s32 sound_play_3d_weapon_sfx(CraftPose *, s32);
extern s32 weapon_fire_projectile(s32, s32, CraftPose *, Vec3f *, s32, f32, f32);
extern s32 weapon_find_autoaim_target(u16, CraftPose *, void *, s32, f32, f32, f32, AutoaimTargetTypes *, u8);
extern f32 vec3_normalize(Vec3f *);
extern s32 actor_send_msg(s32, s32, void *);
extern s32 hud_target_update(s32, f32, void *, u8, void *);
extern s32 hud_target_fire(u8, s32, PlayerCraftState *, void *, s32, s32);
extern void *memcpy(void *, const void *, u32);
extern void matrix_identity_init(Mtx3x4 *);
extern void sincos_rotate_buffer_scaled(Mtx3x4 *, f32);
extern void rot_matrix_angle_neg_call(Mtx3x4 *, f32);
extern void rot_matrix_angle_scaled_call(Mtx3x4 *, f32);
extern void mtx34_mul(Mtx3x4 *, Mtx3x4 *, Mtx3x4 *);
extern void quat_to_matrix_convert(Quat *, Mtx3x4 *);
extern void quat_slerp_step(Quat *, Quat *, f32, Quat *);
extern void matrix_to_quat(Mtx3x4 *, Quat *);
void craft_update_autoaim_target(PlayerCraftSlot *ship, PlayerCraftState *craft);
void craft_fire_primary_weapon(PlayerCraftSlot *ship);
void craft_update_secondary_weapon(PlayerCraftSlot *craft, f32 dt);
f32 ctrl_cfg_get_invert_pitch(CraftCtrlCfg *cfg, void *pad);
f32 ctrl_cfg_get_deadzone_x(CraftCtrlCfg *cfg);
f32 ctrl_cfg_get_deadzone_y(CraftCtrlCfg *cfg);
f32 ctrl_cfg_get_sens_x(CraftCtrlCfg *cfg);
f32 ctrl_cfg_get_sens_y(CraftCtrlCfg *cfg);
void craft_part_reset_matrix(PartHolder *target, PartResetSrc *src);
void craft_part_rotate_axis(PartRotOwner *owner, PartHolder *holder, f32 angle_deg, u32 axis);
void craft_part_translate_axis(s32 unused_owner, PartHolder *holder, f32 dist, u8 axis, s32 use_local);

extern s32 hob_inst_get_hardpoint_indexed(void *, void *, s32, void *, void *, void *, s32);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void mtx43_decompose_pos_euler(void *, void *, void *);
extern void mtx33_from_euler_deg(void *, f32, f32, f32);
extern void matrix_scatter_copy_orthonormalize(void *, void *);
extern void basis_orthonormalize(void *);
extern s32 hud_target_weapon_select(s32);
extern u32 g_player_craft_mgr[];
extern void weapon_aim_towards_point(void *, void *, f32);
extern s32 dyn_light_spawn_anim_at(void *, f32, s32, f32, s32, u32, f32);
extern void vec3_add_inplace(void *, f32, f32, f32);

static inline void get_bone_xform(PlayerCraftSlot *craft_obj, CraftPose *out, u8 bone_idx) {

    PlayerCraftState *craft = F5_PTR_GET(craft_obj->ship, PlayerCraftState);
    s32 bone = bone_idx;

    if (bone == INVALID_IDX_U8) {
        *out = craft->pose;
    } else {
        hob_inst_get_hardpoint_indexed(F5_PTR_GET(craft->model_node, void), 0, 0, &bone, out, 0, 0);
        out->vel = craft->pose.vel;
    }

    if (craft_obj->flags & CRAFT_FLAG_TURRET_PITCH_AIM) {
        Mtx3x4 mtx;
        Vec3f pos;
        Vec3f euler;

        pose_to_mtx34_scaled(&mtx, out, 1.0f);
        mtx43_decompose_pos_euler(&mtx, &pos, &euler);
        euler.y = -craft->turret_pitch;
        mtx33_from_euler_deg(&mtx, euler.x, euler.y, euler.z);
        matrix_scatter_copy_orthonormalize(out, &mtx);
        basis_orthonormalize(out);
    }
}

void craft_get_aim_hardpoint_xform(PlayerCraftSlot *craft_obj, CraftPose *out_xform) {

    if (craft_obj->type == CRAFT_GIAN_SPEEDER || craft_obj->type == CRAFT_AAT_TANK || craft_obj->type == CRAFT_TF_GUNBOAT || craft_obj->type == CRAFT_FLASH_SPEEDER || craft_obj->type == CRAFT_SWAMP_SPEEDER) {
        if (craft_obj->type == CRAFT_AAT_TANK || (craft_obj->type == CRAFT_TF_GUNBOAT && hud_target_weapon_select(0) == 0) || craft_obj->type == CRAFT_FLASH_SPEEDER) {
            if (craft_obj->type == CRAFT_TF_GUNBOAT) {
                get_bone_xform(craft_obj, out_xform, F5_PTR_GET(craft_obj->ship, PlayerCraftState)->hp.turret.hp_gunboat);
            } else {
                get_bone_xform(craft_obj, out_xform, F5_PTR_GET(craft_obj->ship, PlayerCraftState)->hp.turret.hp_main);
            }
        } else {
            get_bone_xform(craft_obj, out_xform, F5_PTR_GET(craft_obj->ship, PlayerCraftState)->hp.turret.hp_alt);
        }
        if (craft_obj->type != CRAFT_AAT_TANK && craft_obj->type != CRAFT_TF_GUNBOAT) {
            out_xform->pos = F5_PTR_GET(craft_obj->ship, PlayerCraftState)->pose.pos;
        }
    } else {
        *out_xform = F5_PTR_GET(craft_obj->ship, PlayerCraftState)->pose;
    }
}

void ctrl_cfg_init_preset_0(CraftCtrlCfg *cfg) {
    cfg->fire_mask = A_BUTTON;
    cfg->secondary_fire_mask = B_BUTTON;
    cfg->roll_axis = F5_PAD_AXIS_X;
    cfg->roll_neg_mask = 0;
    cfg->roll_pos_mask = 0;
    cfg->roll_btn_scale = 1.0f;
    cfg->pitch_axis = F5_PAD_AXIS_Y;
    cfg->pitch_pos_mask = 0;
    cfg->pitch_neg_mask = 0;
    cfg->pitch_btn_scale = 1.0f;
    cfg->accel_mask = Z_TRIG;
    cfg->brake_mask1 = R_TRIG;
    cfg->brake_mask2 = 0;
    cfg->lock_mask = 0;
    cfg->boost_mask = D_CBUTTONS;
    cfg->boost_scale = 2.0f;
    cfg->roll_mod_mask = D_CBUTTONS;
    cfg->roll_mod_scale = 4.0f;
    cfg->invert_pitch = 1;
    cfg->deadzone_x = 0.1f;
    cfg->deadzone_y = 0.1f;
    cfg->curve_x = 1.0f;
    cfg->curve_y = 1.0f;
    cfg->sens_x = 1.2f;
    cfg->sens_y = 1.2f;
    cfg->cam_toggle_mask = R_CBUTTONS;
    cfg->roll_alt_mask1 = 0;
    cfg->roll_alt_mask2 = 0;
    cfg->hold_mask = 0;
    cfg->speed_scale = 1.0f;
}

void ctrl_cfg_init_preset_1(CraftCtrlCfg *cfg) {
    cfg->fire_mask = Z_TRIG;
    cfg->secondary_fire_mask = R_TRIG;
    cfg->roll_axis = F5_PAD_AXIS_X;
    cfg->roll_neg_mask = 0;
    cfg->roll_pos_mask = 0;
    cfg->roll_btn_scale = 1.0f;
    cfg->pitch_axis = F5_PAD_AXIS_Y;
    cfg->pitch_pos_mask = 0;
    cfg->pitch_neg_mask = 0;
    cfg->pitch_btn_scale = 1.0f;
    cfg->accel_mask = A_BUTTON;
    cfg->brake_mask1 = B_BUTTON;
    cfg->brake_mask2 = 0;
    cfg->lock_mask = 0;
    cfg->boost_mask = D_CBUTTONS;
    cfg->boost_scale = 2.0f;
    cfg->roll_mod_mask = D_CBUTTONS;
    cfg->roll_mod_scale = 4.0f;
    cfg->invert_pitch = 1;
    cfg->deadzone_x = 0.10000000149011612f;
    cfg->deadzone_y = 0.10000000149011612f;
    cfg->curve_x = 1.0f;
    cfg->curve_y = 1.0f;
    cfg->sens_x = 1.2000000476837158f;
    cfg->sens_y = 1.2000000476837158f;
    cfg->cam_toggle_mask = R_CBUTTONS;
    cfg->roll_alt_mask1 = 0;
    cfg->roll_alt_mask2 = 0;
    cfg->hold_mask = 0;
    cfg->speed_scale = 1.0f;
}

void ctrl_cfg_init_preset_2(CraftCtrlCfg *cfg) {
    cfg->fire_mask = A_BUTTON;
    cfg->secondary_fire_mask = L_CBUTTONS;
    cfg->roll_axis = F5_PAD_AXIS_X;
    cfg->roll_neg_mask = 0;
    cfg->roll_pos_mask = 0;
    cfg->roll_btn_scale = 1.0f;
    cfg->pitch_axis = F5_PAD_AXIS_Y;
    cfg->pitch_pos_mask = 0;
    cfg->pitch_neg_mask = 0;
    cfg->pitch_btn_scale = 1.0f;
    cfg->accel_mask = Z_TRIG;
    cfg->brake_mask1 = B_BUTTON;
    cfg->brake_mask2 = 0;
    cfg->lock_mask = 0;
    cfg->boost_mask = R_TRIG;
    cfg->boost_scale = 2.0f;
    cfg->roll_mod_mask = R_TRIG;
    cfg->roll_mod_scale = 4.0f;
    cfg->invert_pitch = 1;
    cfg->deadzone_x = 0.10000000149011612f;
    cfg->deadzone_y = 0.10000000149011612f;
    cfg->curve_x = 1.0f;
    cfg->curve_y = 1.0f;
    cfg->sens_x = 1.2000000476837158f;
    cfg->sens_y = 1.2000000476837158f;
    cfg->cam_toggle_mask = R_CBUTTONS;
    cfg->roll_alt_mask1 = 0;
    cfg->roll_alt_mask2 = 0;
    cfg->hold_mask = 0;
    cfg->speed_scale = 1.0f;
}

void ctrl_cfg_init_preset_3(CraftCtrlCfg *cfg) {
    cfg->fire_mask = Z_TRIG;
    cfg->secondary_fire_mask = B_BUTTON;
    cfg->roll_axis = F5_PAD_AXIS_X;
    cfg->roll_neg_mask = 0;
    cfg->roll_pos_mask = 0;
    cfg->roll_btn_scale = 1.0f;
    cfg->pitch_axis = F5_PAD_AXIS_Y;
    cfg->pitch_pos_mask = 0;
    cfg->pitch_neg_mask = 0;
    cfg->pitch_btn_scale = 1.0f;
    cfg->accel_mask = A_BUTTON;
    cfg->brake_mask1 = D_CBUTTONS;
    cfg->brake_mask2 = 0;
    cfg->boost_mask = R_TRIG;
    cfg->boost_scale = 2.0f;
    cfg->roll_mod_mask = L_TRIG;
    cfg->lock_mask = 0;
    cfg->roll_mod_scale = 4.0f;
    cfg->invert_pitch = 1;
    cfg->deadzone_x = 0.10000000149011612f;
    cfg->deadzone_y = 0.10000000149011612f;
    cfg->curve_x = 1.0f;
    cfg->curve_y = 1.0f;
    cfg->sens_x = 1.2000000476837158f;
    cfg->sens_y = 1.2000000476837158f;
    cfg->cam_toggle_mask = R_CBUTTONS;
    cfg->roll_alt_mask1 = 0;
    cfg->roll_alt_mask2 = 0;
    cfg->hold_mask = D_CBUTTONS;
    cfg->speed_scale = 1.0f;
}

void ctrl_cfg_init_preset_4(CraftCtrlCfg *cfg) {
    cfg->fire_mask = B_BUTTON;
    cfg->secondary_fire_mask = D_CBUTTONS;
    cfg->roll_axis = F5_PAD_AXIS_X;
    cfg->roll_neg_mask = 0;
    cfg->roll_pos_mask = 0;
    cfg->roll_btn_scale = 1.0f;
    cfg->pitch_axis = F5_PAD_AXIS_Y;
    cfg->pitch_pos_mask = 0;
    cfg->pitch_neg_mask = 0;
    cfg->pitch_btn_scale = 1.0f;
    cfg->accel_mask = A_BUTTON;
    cfg->brake_mask1 = Z_TRIG;
    cfg->brake_mask2 = 0;
    cfg->boost_mask = L_CBUTTONS;
    cfg->boost_scale = 2.0f;
    cfg->roll_mod_mask = L_CBUTTONS;
    cfg->roll_mod_scale = 4.0f;
    cfg->lock_mask = 0;
    cfg->invert_pitch = 1;
    cfg->cam_toggle_mask = R_TRIG;
    cfg->deadzone_x = 0.10000000149011612f;
    cfg->deadzone_y = 0.10000000149011612f;
    cfg->curve_x = 1.0f;
    cfg->curve_y = 1.0f;
    cfg->sens_x = 1.2000000476837158f;
    cfg->sens_y = 1.2000000476837158f;
    cfg->roll_alt_mask1 = 0;
    cfg->roll_alt_mask2 = 0;
    cfg->hold_mask = 0;
    cfg->speed_scale = 1.0f;
}

void ctrl_cfg_init_preset_5(CraftCtrlCfg *cfg) {
    cfg->fire_mask = B_BUTTON;
    cfg->secondary_fire_mask = U_CBUTTONS;
    cfg->roll_axis = F5_PAD_AXIS_X;
    cfg->roll_neg_mask = 0;
    cfg->roll_pos_mask = 0;
    cfg->roll_btn_scale = 1.0f;
    cfg->pitch_axis = F5_PAD_AXIS_Y;
    cfg->pitch_pos_mask = 0;
    cfg->pitch_neg_mask = 0;
    cfg->pitch_btn_scale = 1.0f;
    cfg->accel_mask = R_TRIG;
    cfg->brake_mask1 = L_TRIG;
    cfg->brake_mask2 = 0;
    cfg->boost_mask = R_TRIG;
    cfg->lock_mask = 0;
    cfg->roll_mod_mask = L_CBUTTONS;
    cfg->boost_scale = 2.0f;
    cfg->roll_mod_scale = 4.0f;
    cfg->invert_pitch = 1;
    cfg->deadzone_x = 0.10000000149011612f;
    cfg->deadzone_y = 0.10000000149011612f;
    cfg->curve_x = 1.0f;
    cfg->curve_y = 1.0f;
    cfg->sens_x = 1.2000000476837158f;
    cfg->sens_y = 1.2000000476837158f;
    cfg->cam_toggle_mask = R_CBUTTONS;
    cfg->roll_alt_mask1 = 0;
    cfg->roll_alt_mask2 = 0;
    cfg->hold_mask = 0;
    cfg->speed_scale = 1.0f;
}

void ctrl_cfg_init_preset_6(CraftCtrlCfg *cfg) {
    cfg->fire_mask = Z_TRIG;
    cfg->secondary_fire_mask = L_CBUTTONS;
    cfg->roll_axis = F5_PAD_AXIS_X;
    cfg->roll_neg_mask = 0;
    cfg->roll_pos_mask = 0;
    cfg->roll_btn_scale = 1.0f;
    cfg->pitch_axis = F5_PAD_AXIS_Y;
    cfg->pitch_pos_mask = 0;
    cfg->pitch_neg_mask = 0;
    cfg->pitch_btn_scale = 1.0f;
    cfg->accel_mask = B_BUTTON;
    cfg->brake_mask1 = A_BUTTON;
    cfg->brake_mask2 = 0;
    cfg->boost_mask = R_TRIG;
    cfg->boost_scale = 2.0f;
    cfg->roll_mod_mask = L_TRIG;
    cfg->roll_mod_scale = 4.0f;
    cfg->lock_mask = 0;
    cfg->invert_pitch = 1;
    cfg->cam_toggle_mask = U_CBUTTONS;
    cfg->deadzone_x = 0.10000000149011612f;
    cfg->deadzone_y = 0.10000000149011612f;
    cfg->curve_x = 1.0f;
    cfg->curve_y = 1.0f;
    cfg->sens_x = 1.2000000476837158f;
    cfg->sens_y = 1.2000000476837158f;
    cfg->roll_alt_mask1 = D_CBUTTONS;
    cfg->roll_alt_mask2 = R_CBUTTONS;
    cfg->hold_mask = 0;
    cfg->speed_scale = 1.0f;
}

void ctrl_cfg_init_preset_7(CraftCtrlCfg *cfg) {
    cfg->fire_mask = B_BUTTON;
    cfg->secondary_fire_mask = L_CBUTTONS;
    cfg->roll_axis = F5_PAD_AXIS_X;
    cfg->roll_neg_mask = 0;
    cfg->roll_pos_mask = 0;
    cfg->roll_btn_scale = 1.0f;
    cfg->pitch_axis = F5_PAD_AXIS_Y;
    cfg->pitch_pos_mask = 0;
    cfg->pitch_neg_mask = 0;
    cfg->pitch_btn_scale = 1.0f;
    cfg->accel_mask = A_BUTTON;
    cfg->brake_mask1 = Z_TRIG;
    cfg->brake_mask2 = 0;
    cfg->boost_mask = R_TRIG;
    cfg->boost_scale = 2.0f;
    cfg->roll_mod_mask = L_TRIG;
    cfg->roll_mod_scale = 4.0f;
    cfg->lock_mask = 0;
    cfg->invert_pitch = 1;
    cfg->cam_toggle_mask = U_CBUTTONS;
    cfg->deadzone_x = 0.10000000149011612f;
    cfg->deadzone_y = 0.10000000149011612f;
    cfg->curve_x = 1.0f;
    cfg->curve_y = 1.0f;
    cfg->sens_x = 1.2000000476837158f;
    cfg->sens_y = 1.2000000476837158f;
    cfg->roll_alt_mask1 = D_CBUTTONS;
    cfg->roll_alt_mask2 = R_CBUTTONS;
    cfg->hold_mask = Z_TRIG;
    cfg->speed_scale = 1.0f;
}

void ctrl_cfg_init_default(CraftCtrlCfg *cfg) {
    cfg->fire_mask = B_BUTTON;
    cfg->secondary_fire_mask = L_CBUTTONS;
    cfg->roll_axis = F5_PAD_AXIS_X;
    cfg->roll_neg_mask = 0;
    cfg->roll_pos_mask = 0;
    cfg->roll_btn_scale = 1.0f;
    cfg->pitch_axis = F5_PAD_AXIS_Y;
    cfg->pitch_pos_mask = 0;
    cfg->pitch_neg_mask = 0;
    cfg->pitch_btn_scale = 1.0f;
    cfg->accel_mask = A_BUTTON;
    cfg->brake_mask1 = Z_TRIG;
    cfg->brake_mask2 = 0;
    cfg->boost_mask = R_TRIG;
    cfg->boost_scale = 2.0f;
    cfg->roll_mod_mask = L_TRIG;
    cfg->roll_mod_scale = 4.0f;
    cfg->lock_mask = 0;
    cfg->invert_pitch = 1;
    cfg->cam_toggle_mask = U_CBUTTONS;
    cfg->deadzone_x = 0.10000000149011612f;
    cfg->deadzone_y = 0.10000000149011612f;
    cfg->curve_x = 1.0f;
    cfg->curve_y = 1.0f;
    cfg->sens_x = 1.2000000476837158f;
    cfg->sens_y = 1.2000000476837158f;
    cfg->roll_alt_mask1 = D_CBUTTONS;
    cfg->roll_alt_mask2 = R_CBUTTONS;
    cfg->hold_mask = Z_TRIG;
    cfg->speed_scale = 1.0f;
}

void ctrl_cfg_load_preset(CraftCtrlCfg *cfg, s32 preset_idx) {
    CtrlPresetMap *src;

    cfg->roll_axis = F5_PAD_AXIS_X;
    cfg->roll_neg_mask = 0;
    src = &k_ctrl_preset_mappings[preset_idx];
    cfg->pitch_axis = F5_PAD_AXIS_Y;
    cfg->roll_pos_mask = 0;
    cfg->pitch_pos_mask = 0;
    cfg->pitch_neg_mask = 0;
    cfg->brake_mask2 = 0;
    cfg->lock_mask = 0;
    cfg->invert_pitch = 1;
    cfg->fire_mask = src->f[13];
    cfg->secondary_fire_mask = src->f[14];
    cfg->roll_btn_scale = 1.0f;
    cfg->pitch_btn_scale = 1.0f;
    cfg->accel_mask = src->f[12];
    cfg->brake_mask1 = src->f[9];
    cfg->boost_mask = src->f[17];
    cfg->boost_scale = 2.0f;
    cfg->roll_mod_mask = src->f[16];
    cfg->roll_mod_scale = 4.0f;
    cfg->deadzone_x = 0.1f;
    cfg->deadzone_y = 0.1f;
    cfg->curve_x = 1.0f;
    cfg->curve_y = 1.0f;
    cfg->sens_x = 1.2f;
    cfg->sens_y = 1.2f;
    cfg->cam_toggle_mask = src->f[1];
    cfg->cam_mode6_mask = src->f[4];
    cfg->roll_alt_mask1 = 0;
    cfg->roll_alt_mask2 = 0;
    cfg->hold_mask = 0;
    cfg->speed_scale = 1.0f;
    cfg->cam_mode5_mask = src->f[5];
    cfg->cam_mode1_mask = src->f[6];
}

void ctrl_cfg_apply_for_craft(CraftCtrlCfg *cfg, s32 preset_idx) {

    ctrl_cfg_load_preset(cfg, preset_idx);
    if (F5_PTR_GET(((PlayerCraftMgr *)g_player_craft_mgr)->players[0], PlayerCraftSlot) != NULL) {
        F5_PTR_GET(((PlayerCraftMgr *)g_player_craft_mgr)->players[0], PlayerCraftSlot)->flags |= CRAFT_FLAG_TURRET_AUTO_CENTER;
        if (F5_PTR_GET(((PlayerCraftMgr *)g_player_craft_mgr)->players[0], PlayerCraftSlot)->flags & CRAFT_FLAG_STICK_THROTTLE) {
            cfg->stick_throttle = F5_PAD_AXIS_Y;
        } else {
            cfg->stick_throttle = 0;
        }
        if (F5_PTR_GET(((PlayerCraftMgr *)g_player_craft_mgr)->players[0], PlayerCraftSlot)->flags & CRAFT_FLAG_DRIFT_GRIP) {
            cfg->boost_scale = 1.5f;
        } else {
            cfg->boost_scale = 2.0f;
        }
    }
}

#define STICK_NORM(raw_val, dz_val, out_s)            \
    {                                                 \
        f32 _v = (f32)(s32)(raw_val);                 \
        if (fabsf(_v) <= (dz_val)) {                  \
            (out_s) = 0.0f;                           \
        } else if (_v < 0.0f) {                       \
            _v = (_v + (dz_val)) / ((127.0f - (dz_val)) * 0.6f); \
            (out_s) = (_v < -1.0f) ? -1.0f : _v;      \
        } else {                                      \
            _v = (_v - (dz_val)) / ((127.0f - (dz_val)) * 0.6f); \
            (out_s) = (_v > 1.0f) ? 1.0f : _v;        \
        }                                             \
    }
static __inline__ PlayerCraftSlot *get_player(PlayerCraftMgr *w, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(w->players[idx], PlayerCraftSlot);
}

static __inline__ PlayerCraftSlot *get_player_arr(F5_PTR_CELL(PlayerCraftSlot) *players, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(players[idx], PlayerCraftSlot);
}

static __inline__ f32 fmax_lt(f32 a, f32 b) {
    if (a < b) {
        return b;
    }
    return a;
}

static __inline__ s32 has_flag(PlayerCraftSlot *p, u32 mask) {
    return (p->flags & mask) == mask;
}

static __inline__ void vec3_add(Vec3f *dst, Vec3f *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static __inline__ f32 read_accel(CraftCtrlCfg *cfg, PadSlotRec *pad) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 accel = 0.0f;
        if (cfg->accel_mask != 0 && (pad->btns & cfg->accel_mask)) {
            accel = 1.0f;
        }
        if (cfg->stick_throttle != 0) {
            s8 raw = pad->stick_y;
            f32 dz = ctrl_cfg_get_deadzone_y(cfg) * 128.0f;
            f32 s;
            STICK_NORM(raw, dz, s);
            if (s > 0.0f && s != 0.0f) {
                if (fabsf(s) < 0.55f) {
                    s *= 0.8f;
                }
                s *= fabsf(s);
                accel += s * ctrl_cfg_get_sens_y(cfg);
            }
        }
        return accel;
    }
}

static __inline__ f32 read_brake(PadSlotRec *pad, CraftCtrlCfg *cfg) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 brake = 0.0f;
        if (cfg->brake_mask1 != 0 && (pad->btns & cfg->brake_mask1)) {
            brake = 1.0f;
        }
        if (brake == 0.0f && cfg->brake_mask2 != 0) {
            f32 t = 0.0f;
            if (pad->btns & cfg->brake_mask2) {
                t = 1.0f;
            }
            brake += t;
        }
        if (cfg->stick_throttle != 0) {
            s8 raw = pad->stick_y;
            f32 dz = ctrl_cfg_get_deadzone_y(cfg) * 128.0f;
            f32 s;
            STICK_NORM(raw, dz, s);
            if (s < 0.0f && s != 0.0f) {
                if (fabsf(s) < 0.55f) {
                    s *= 0.8f;
                }
                s *= s;
                brake += s * ctrl_cfg_get_sens_y(cfg);
            }
        }
        return brake;
    }
}

static __inline__ f32 read_lock(CraftCtrlCfg *cfg, PadSlotRec *pad) {
    if (g_game_ctx[0x10] == 0 && pad->status == 1 && cfg->lock_mask != 0) {
        f32 lock_on = 0.0f;
        if (pad->btns & cfg->lock_mask) {
            lock_on = 1.0f;
        }
        return lock_on;
    }
    return 0.0f;
}

static __inline__ s32 check_brake_stop(F5_PTR_CELL(PlayerCraftSlot) *players, u32 idx) {

    PlayerCraftState *s = F5_PTR_GET(get_player_arr(players, idx)->ship, PlayerCraftState);
    f32 horiz = sqrtf(s->pose.vel.x * s->pose.vel.x + s->pose.vel.z * s->pose.vel.z);

    if ((s->speed2 < 0.1f) ||
        (read_brake(&g_pad_slots[s->pad_idx], &((PlayerCraftMgr *)g_player_craft_mgr)->ctrl[s->pad_idx]) != 0.0f && horiz <= 1.0f)) {
        return 1;
    }
    return 0;
}

static __inline__ s32 is_steering_blocked(u32 idx) {

    if (has_flag(get_player(((PlayerCraftMgr *)g_player_craft_mgr), idx), CRAFT_FLAG_AUTOPILOT)) {
        return 0;
    }
    {
        PlayerCraftMgr *w = ((PlayerCraftMgr *)g_player_craft_mgr);
        F5_PTR_CELL(PlayerCraftSlot) *players = w->players;
        switch (F5_PTR_GET(players[0], PlayerCraftSlot)->type) {
            case CRAFT_AAT_TANK:
                if (check_brake_stop(players, idx) && hud_target_weapon_select(idx) != 0) {
                    return 1;
                }
                break;
            case CRAFT_TF_GUNBOAT:
                if (check_brake_stop(players, idx) && hud_target_weapon_select(idx) == 0) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

static __inline__ f32 read_pitch(CraftCtrlCfg *cfg, PadSlotRec *pad) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 axis_val = 0.0f;
        if (cfg->pitch_pos_mask != 0 && (pad->btns & cfg->pitch_pos_mask)) {
            axis_val += cfg->pitch_btn_scale;
        }
        if (cfg->pitch_neg_mask != 0 && (pad->btns & cfg->pitch_neg_mask)) {
            axis_val -= cfg->pitch_btn_scale;
        }
        if (cfg->pitch_axis != 0) {
            if (cfg->pitch_axis == F5_PAD_AXIS_X) {
                s8 raw = pad->stick_x;
                f32 dz = ctrl_cfg_get_deadzone_x(cfg) * 128.0f;
                f32 s;
                STICK_NORM(raw, dz, s);
                if (s != 0.0f) {
                    s *= fabsf(s);
                    axis_val += s * ctrl_cfg_get_sens_x(cfg);
                }
            } else if (cfg->pitch_axis == F5_PAD_AXIS_Y) {
                s8 raw = pad->stick_y;
                f32 dz = ctrl_cfg_get_deadzone_y(cfg) * 128.0f;
                f32 s;
                STICK_NORM(raw, dz, s);
                if (s != 0.0f) {
                    s *= fabsf(s);
                    axis_val += s * ctrl_cfg_get_sens_y(cfg);
                }
            }
        }
        if (ctrl_cfg_get_invert_pitch(cfg, pad) != 0.0f) {
            axis_val = -axis_val;
        }
        return axis_val;
    }
}

static __inline__ f32 read_roll(CraftCtrlCfg *cfg, PadSlotRec *pad) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 axis_val = 0.0f;
        if (cfg->roll_neg_mask != 0 && (pad->btns & cfg->roll_neg_mask)) {
            axis_val -= cfg->roll_btn_scale;
        }
        if (cfg->roll_pos_mask != 0 && (pad->btns & cfg->roll_pos_mask)) {
            axis_val += cfg->roll_btn_scale;
        }
        if (cfg->roll_axis != 0) {
            if (cfg->roll_axis == F5_PAD_AXIS_X) {
                s8 raw = pad->stick_x;
                f32 dz = ctrl_cfg_get_deadzone_x(cfg) * 128.0f;
                f32 s;
                STICK_NORM(raw, dz, s);
                if (s != 0.0f) {
                    if (fabsf(s) < 0.55f) {
                        s *= 0.8f;
                    }
                    s *= fabsf(s);
                    axis_val += s * ctrl_cfg_get_sens_x(cfg);
                }
            } else if (cfg->roll_axis == F5_PAD_AXIS_Y) {
                s8 raw = pad->stick_y;
                f32 dz = ctrl_cfg_get_deadzone_y(cfg) * 128.0f;
                f32 s;
                STICK_NORM(raw, dz, s);
                if (s != 0.0f) {
                    if (fabsf(s) < 0.55f) {
                        s *= 0.8f;
                    }
                    s *= fabsf(s);
                    axis_val += s * ctrl_cfg_get_sens_y(cfg);
                }
            }
        }
        return axis_val;
    }
}

static __inline__ f32 read_roll_mod(CraftCtrlCfg *cfg, PadSlotRec *pad) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else if (cfg->roll_mod_mask != 0) {
        f32 mod_val = 0.0f;
        if (pad->btns & cfg->roll_mod_mask) {
            mod_val = 1.0f;
        }
        return mod_val;
    } else {
        return 0.0f;
    }
}

static __inline__ s32 is_zero_speed(PlayerCraftState *ship) {
    return (ship->speed == 0.0f) ? 1 : 0;
}

static __inline__ f32 get_roll_mod_scale(CraftCtrlCfg *cfg) {
    f32 ret = 1.0f;
    if (cfg->roll_mod_mask != 0) {
        ret = cfg->roll_mod_scale;
    }
    return ret;
}

static __inline__ f32 read_boost(CraftCtrlCfg *cfg, PadSlotRec *pad) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 boost_val = 0.0f;
        if (cfg->boost_mask != 0 && (pad->btns & cfg->boost_mask)) {
            boost_val = 1.0f;
        }
        if (cfg->stick_throttle != 0) {
            s8 raw = pad->stick_y;
            f32 dz = ctrl_cfg_get_deadzone_y(cfg) * 128.0f;
            f32 s;
            STICK_NORM(raw, dz, s);
            if (s < 0.0f && s != 0.0f) {
                if (fabsf(s) < 0.55f) {
                    s *= 0.8f;
                }
                s *= s;
                boost_val += s * ctrl_cfg_get_sens_y(cfg);
            }
        }
        return boost_val;
    }
}

static __inline__ f32 get_boost_scale(CraftCtrlCfg *cfg) {
    f32 ret = 1.0f;
    if (cfg->boost_mask != 0) {
        ret = cfg->boost_scale;
    }
    return ret;
}

static __inline__ f32 read_hold(CraftCtrlCfg *cfg, PadSlotRec *pad) {
    f32 hold_val = 0.0f;
    if (cfg->hold_mask != 0 && (pad->btns & cfg->hold_mask)) {
        hold_val = 1.0f;
    }
    return hold_val;
}

void craft_read_flight_controls(PlayerCraftMgr *mgr, u32 idx) {
    PlayerCraftSlot *player;
    PlayerCraftState *ship;

    u32 pad_off = idx * sizeof(PadSlotRec);
    if (((PadSlotRec *)(pad_off + (u8 *)g_pad_slots))->status != 1) {
        return;
    }
    player = F5_PTR_GET(mgr->players[idx], PlayerCraftSlot);
    ship = F5_PTR_GET(player->ship, PlayerCraftState);
    if (ship->boost_energy > 0.0f) {
        return;
    }
    if (ship->speed_override > 3.0f) {
        return;
    }
    if (has_flag(player, CRAFT_FLAG_AUTOPILOT) && !has_flag(player, CRAFT_FLAG_OVERRIDE_STEER)) {
        return;
    }

    if (!has_flag(player, CRAFT_FLAG_FALLING) && !has_flag(player, CRAFT_FLAG_OUT_OF_BOUNDS)) {
        player->throttle = read_accel(&mgr->ctrl[idx], &g_pad_slots[idx]) * player->roll_max_rate;
        player->throttle += read_brake(&g_pad_slots[idx], &mgr->ctrl[idx]) * player->roll_damping;
    } else {
        player->throttle = 0.0f;
    }

    if (read_lock(&mgr->ctrl[idx], &g_pad_slots[idx]) != 0.0f) {
        return;
    }

    if (is_steering_blocked(idx) == 0) {
        f32 pitch = read_pitch(&mgr->ctrl[idx], &g_pad_slots[idx]);
        f32 roll = read_roll(&mgr->ctrl[idx], &g_pad_slots[idx]);

        if (pitch != 0.0f || roll != 0.0f) {
            player->rot_rate_scale.x = pitch * player->pitch_max_rate;
            player->rot_rate_scale.y = roll * player->roll_stick_gain;
            player->rot_rate_scale.z = roll * player->pitch_up_gain;

            if ((has_flag(player, CRAFT_FLAG_NO_HOVER_BOB) && fabsf(fabsf(ship->euler.x) - 90.0f) <= player->yaw_stick_gain) ||
                read_roll_mod(&mgr->ctrl[idx], &g_pad_slots[idx]) != 0.0f) {
                player->rot_rate_scale.y = 0.0f;
                if (read_roll_mod(&mgr->ctrl[idx], &g_pad_slots[idx]) != 0.0f) {
                    player->rot_rate_scale.z *= get_roll_mod_scale(&mgr->ctrl[idx]);
                }
            }

            if (ship->pose.up.y >= 0.0f &&
                ((ship->euler.z > 0.0f && roll < 0.0f) || (ship->euler.z < 0.0f && roll > 0.0f))) {
                player->rot_rate_scale.y *= player->yaw_damping;
                player->rot_rate_scale.z *= player->yaw_max_rate * (fabsf(ship->euler.z) / player->pitch_stick_gain) + player->yaw_max_rate;
            }

            if (player->type != CRAFT_STAP) {
                if (ship->speed >= player->cruiseSpeed) {
                    f32 f = (f32)((f64)(ship->speed / player->cruiseSpeed) + 0.1);
                    f32 r;
                    if (f > 1.0f) {
                        f = 1.0f;
                    }
                    r = (f < 0.6f) ? 0.6f : f;
                    player->rot_rate_scale.y *= r;
                    if (ship->speed == 0.0f) {
                        if (ship->speed != 0.0f) {
                            player->rot_rate_scale.y = 0.0f;
                        }
                    }
                }
            } else {
                if (ship->speed <= player->cruiseSpeed) {
                    player->rot_rate_scale.y *= (1.0f - ship->speed / player->maxSpeed) * 0.7f + 1.0f;
                }
            }

            if (read_boost(&mgr->ctrl[idx], &g_pad_slots[idx]) != 0.0f) {
                player->rot_rate_scale.y *= get_boost_scale(&mgr->ctrl[idx]);
                player->rot_rate_scale.z *= get_boost_scale(&mgr->ctrl[idx]);
            }

            if (player->flags & CRAFT_FLAG_CAN_STRAFE) {
                if (read_hold(&mgr->ctrl[idx], &g_pad_slots[idx]) != 0.0f) {
                    player->rot_rate_scale.y = 0.0f;
                    player->rot_rate_scale.z = 0.0f;
                }
            }

            if (player->flags & CRAFT_FLAG_AIRBORNE) {
                if (fabsf(ship->pose.fwd.y) > 0.8f && ship->pose.up.y > 0.0f) {
                    f32 t = ((0.8f - fabsf(ship->pose.up.y)) / 0.8f) * player->pitch_damping;
                    f32 m = fmax_lt(player->pitch_damping, t);
                    player->rot_rate_scale.x *= m + 1.0f;
                } else if (ship->pose.up.y <= 0.0f) {
                    player->rot_rate_scale.x *= player->pitch_damping + 1.0f;
                    ship->hover_roll_bias = 2.0f;
                } else if (ship->hover_roll_bias > 0.0f) {
                    player->rot_rate_scale.x *= ship->hover_roll_bias * 0.5f * player->pitch_damping + 1.0f;
                }
            }

            if (read_roll_mod(&mgr->ctrl[idx], &g_pad_slots[idx]) != 0.0f) {
            }
            vec3_add(&player->rot_input, &player->rot_rate_scale);
        }
    }
}

static __inline__ s32 turret_has_flag(PlayerCraftSlot *p, u32 mask) {
    return (p->flags & mask) == mask;
}

static __inline__ PlayerCraftSlot *get_turret_player(PlayerCraftMgr *w, u32 idx) {
    if (idx >= 2) {
        return NULL;
    }
    return F5_PTR_GET(w->players[idx], PlayerCraftSlot);
}

static __inline__ PlayerCraftSlot *get_turret_player_arr(F5_PTR_CELL(PlayerCraftSlot) *players, u32 idx) {
    if (idx >= 2) {
        return NULL;
    }
    return F5_PTR_GET(players[idx], PlayerCraftSlot);
}

static __inline__ f32 read_pitch_axis(CraftCtrlCfg *cfg, PadSlotRec *pad) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 axis_val = 0.0f;
        if (cfg->pitch_pos_mask != 0 && (pad->btns & cfg->pitch_pos_mask)) {
            axis_val += cfg->pitch_btn_scale;
        }
        if (cfg->pitch_neg_mask != 0 && (pad->btns & cfg->pitch_neg_mask)) {
            axis_val -= cfg->pitch_btn_scale;
        }
        if (cfg->pitch_axis != 0) {
            if (cfg->pitch_axis == F5_PAD_AXIS_X) {
                s8 raw = pad->stick_x;
                f32 dz = ctrl_cfg_get_deadzone_x(cfg) * 128.0f;
                f32 v = (f32)(s32)raw;
                f32 s;
                if (fabsf(v) <= dz) {
                    s = 0.0f;
                } else if (v < 0.0f) {
                    v = (v + dz) / ((127.0f - dz) * 0.6f);
                    s = (v < -1.0f) ? -1.0f : v;
                } else {
                    v = (v - dz) / ((127.0f - dz) * 0.6f);
                    s = (v > 1.0f) ? 1.0f : v;
                }
                if (s != 0.0f) {
                    axis_val += s * ctrl_cfg_get_sens_x(cfg);
                }
            } else if (cfg->pitch_axis == F5_PAD_AXIS_Y) {
                s8 raw = pad->stick_y;
                f32 dz = ctrl_cfg_get_deadzone_y(cfg) * 128.0f;
                f32 v = (f32)(s32)raw;
                f32 s;
                if (fabsf(v) <= dz) {
                    s = 0.0f;
                } else if (v < 0.0f) {
                    v = (v + dz) / ((127.0f - dz) * 0.6f);
                    s = (v < -1.0f) ? -1.0f : v;
                } else {
                    v = (v - dz) / ((127.0f - dz) * 0.6f);
                    s = (v > 1.0f) ? 1.0f : v;
                }
                if (s != 0.0f) {
                    axis_val += s * ctrl_cfg_get_sens_y(cfg);
                }
            }
        }
        if (ctrl_cfg_get_invert_pitch(cfg, pad) != 0.0f) {
            axis_val = -axis_val;
        }
        return axis_val;
    }
}

static __inline__ f32 read_roll_axis(CraftCtrlCfg *cfg, PadSlotRec *pad) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 axis_val = 0.0f;
        if (cfg->roll_neg_mask != 0 && (pad->btns & cfg->roll_neg_mask)) {
            axis_val -= cfg->roll_btn_scale;
        }
        if (cfg->roll_pos_mask != 0 && (pad->btns & cfg->roll_pos_mask)) {
            axis_val += cfg->roll_btn_scale;
        }
        if (cfg->roll_axis != 0) {
            if (cfg->roll_axis == F5_PAD_AXIS_X) {
                s8 raw = pad->stick_x;
                f32 dz = ctrl_cfg_get_deadzone_x(cfg) * 128.0f;
                f32 v = (f32)(s32)raw;
                f32 s;
                if (fabsf(v) <= dz) {
                    s = 0.0f;
                } else if (v < 0.0f) {
                    v = (v + dz) / ((127.0f - dz) * 0.6f);
                    s = (v < -1.0f) ? -1.0f : v;
                } else {
                    v = (v - dz) / ((127.0f - dz) * 0.6f);
                    s = (v > 1.0f) ? 1.0f : v;
                }
                if (s != 0.0f) {
                    if (fabsf(s) < 0.55f) {
                        s *= 0.8f;
                    }
                    s *= fabsf(s);
                    axis_val += s * ctrl_cfg_get_sens_x(cfg);
                }
            } else if (cfg->roll_axis == F5_PAD_AXIS_Y) {
                s8 raw = pad->stick_y;
                f32 dz = ctrl_cfg_get_deadzone_y(cfg) * 128.0f;
                f32 v = (f32)(s32)raw;
                f32 s;
                if (fabsf(v) <= dz) {
                    s = 0.0f;
                } else if (v < 0.0f) {
                    v = (v + dz) / ((127.0f - dz) * 0.6f);
                    s = (v < -1.0f) ? -1.0f : v;
                } else {
                    v = (v - dz) / ((127.0f - dz) * 0.6f);
                    s = (v > 1.0f) ? 1.0f : v;
                }
                if (s != 0.0f) {
                    if (fabsf(s) < 0.55f) {
                        s *= 0.8f;
                    }
                    s *= fabsf(s);
                    axis_val += s * ctrl_cfg_get_sens_y(cfg);
                }
            }
        }
        return axis_val;
    }
}

static __inline__ f32 read_turret_brake(PadSlotRec *pad, CraftCtrlCfg *cfg) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 brake_val = 0.0f;
        if (cfg->brake_mask1 != 0 && (pad->btns & cfg->brake_mask1)) {
            brake_val = 1.0f;
        }
        if (brake_val == 0.0f && cfg->brake_mask2 != 0) {
            f32 b2 = 0.0f;
            if (pad->btns & cfg->brake_mask2) {
                b2 = 1.0f;
            }
            brake_val += b2;
        }
        if (cfg->stick_throttle != 0) {
            s8 raw = pad->stick_y;
            f32 dz = ctrl_cfg_get_deadzone_y(cfg) * 128.0f;
            f32 v = (f32)(s32)raw;
            f32 s;
            if (fabsf(v) <= dz) {
                s = 0.0f;
            } else if (v < 0.0f) {
                v = (v + dz) / ((127.0f - dz) * 0.6f);
                s = (v < -1.0f) ? -1.0f : v;
            } else {
                v = (v - dz) / ((127.0f - dz) * 0.6f);
                s = (v > 1.0f) ? 1.0f : v;
            }
            if (s < 0.0f && s != 0.0f) {
                if (fabsf(s) < 0.55f) {
                    s *= 0.8f;
                }
                s *= s;
                brake_val += s * ctrl_cfg_get_sens_y(cfg);
            }
        }
        return brake_val;
    }
}

static __inline__ s32 is_stopped_with_brake(F5_PTR_CELL(PlayerCraftSlot) *players, u32 idx) {

    PlayerCraftState *s = F5_PTR_GET(get_turret_player_arr(players, idx)->ship, PlayerCraftState);
    f32 spd = sqrtf(s->pose.vel.x * s->pose.vel.x + s->pose.vel.z * s->pose.vel.z);
    if ((s->speed2 < 0.1f) || (read_turret_brake(&((PadSlotRec *)g_pad_slots)[s->pad_idx], &((PlayerCraftMgr *)((PlayerCraftMgr *)g_player_craft_mgr))->ctrl[s->pad_idx]) != 0.0f && spd <= 1.0f)) {
        return 1;
    }
    return 0;
}

static __inline__ s32 is_turret_mode(u32 idx) {

    if (turret_has_flag(get_turret_player((PlayerCraftMgr *)((PlayerCraftMgr *)g_player_craft_mgr), idx), CRAFT_FLAG_AUTOPILOT)) {
        return 0;
    }
    {
        PlayerCraftMgr *w = (PlayerCraftMgr *)((PlayerCraftMgr *)g_player_craft_mgr);
        F5_PTR_CELL(PlayerCraftSlot) *players = w->players;
        switch (F5_PTR_GET(players[0], PlayerCraftSlot)->type) {
            case CRAFT_AAT_TANK:
                if (is_stopped_with_brake(players, idx) && hud_target_weapon_select(idx) != 0) {
                    return 1;
                }
                break;
            case CRAFT_TF_GUNBOAT:
                if (is_stopped_with_brake(players, idx) && hud_target_weapon_select(idx) == 0) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

static __inline__ f32 read_fire_btn(CraftCtrlCfg *cfg, PadSlotRec *pad) {
    if (g_game_ctx[0x10] == 0) {
        f32 ret = 0.0f;
        if (pad->status == 1 && cfg->fire_mask != 0 && (pad->btns & cfg->fire_mask)) {
            ret = 1.0f;
        }
        return ret;
    }
    return 0.0f;
}

static __inline__ f32 read_cam_toggle(CraftCtrlCfg *cfg, PadSlotRec *pad) {
    if (g_game_ctx[0x10] == 0 && pad->status == 1 && cfg->cam_toggle_mask != 0) {
        f32 ret = 0.0f;
        if (pad->btns & cfg->cam_toggle_mask) {
            ret = 1.0f;
        }
        return ret;
    }
    return 0.0f;
}

static __inline__ f32 read_cam6(CraftCtrlCfg *cfg, PadSlotRec *pad) {
    if (g_game_ctx[0x10] == 0) {
        f32 ret = 0.0f;
        if (pad->status == 1 && cfg->cam_mode6_mask != 0 && (pad->btns & cfg->cam_mode6_mask)) {
            ret = 1.0f;
        }
        return ret;
    }
    return 0.0f;
}

static __inline__ f32 read_cam5(CraftCtrlCfg *cfg, PadSlotRec *pad) {
    if (g_game_ctx[0x10] == 0) {
        f32 ret = 0.0f;
        if (pad->status == 1 && cfg->cam_mode5_mask != 0 && (pad->btns & cfg->cam_mode5_mask)) {
            ret = 1.0f;
        }
        return ret;
    }
    return 0.0f;
}

static __inline__ f32 read_cam1(CraftCtrlCfg *cfg, PadSlotRec *pad) {
    f32 ret = 0.0f;
    if (g_game_ctx[0x10] == 0 && pad->status == 1 && cfg->cam_mode1_mask != 0) {
        f32 pressed = 0.0f;
        if (pad->btns & cfg->cam_mode1_mask) {
            pressed = 1.0f;
        }
        ret = pressed;
    }
    return ret;
}

static __inline__ void apply_turret_pitch(PlayerCraftSlot *player, PlayerCraftState *ship, f32 pitch) {
    if (player->type == CRAFT_GIAN_SPEEDER) {
        craft_part_rotate_axis(F5_PTR_GET(ship->hp.turret.partsA[0], PartRotOwner), F5_PTR_GET(ship->hp.turret.partsB[0], PartHolder), pitch, AXIS_X);
        craft_part_rotate_axis(F5_PTR_GET(ship->hp.turret.partsA[1], PartRotOwner), F5_PTR_GET(ship->hp.turret.partsB[1], PartHolder), pitch, AXIS_X);
        craft_part_rotate_axis(F5_PTR_GET(ship->hp.turret.partsA[2], PartRotOwner), F5_PTR_GET(ship->hp.turret.partsB[2], PartHolder), pitch, AXIS_X);
    } else if (player->type == CRAFT_AAT_TANK) {
        craft_part_rotate_axis(F5_PTR_GET(ship->hp.turret.partsA[0], PartRotOwner), F5_PTR_GET(ship->hp.turret.partsB[0], PartHolder), pitch, AXIS_X);
        craft_part_rotate_axis(F5_PTR_GET(ship->hp.turret.partsA[1], PartRotOwner), F5_PTR_GET(ship->hp.turret.partsB[1], PartHolder), pitch, AXIS_X);
    } else {
        craft_part_rotate_axis(F5_PTR_GET(ship->hp.turret.partsA[0], PartRotOwner), F5_PTR_GET(ship->hp.turret.partsB[0], PartHolder), pitch, AXIS_X);
        if (player->type == CRAFT_TF_GUNBOAT) {
            craft_part_rotate_axis(F5_PTR_GET(ship->hp.turret.partsA[2], PartRotOwner), F5_PTR_GET(ship->hp.turret.partsB[2], PartHolder), pitch, AXIS_X);
        }
    }
}

void craft_update_turrets_weapons_cam(PlayerCraftMgr *mgr, u32 idx, f32 dt) {
    u32 pad_off = idx * sizeof(PadSlotRec);

    if (((PadSlotRec *)(pad_off + (u8 *)((PadSlotRec *)g_pad_slots)))->status == 1) {
        PlayerCraftSlot *player = F5_PTR_GET(mgr->players[idx], PlayerCraftSlot);
        if (!turret_has_flag(player, CRAFT_FLAG_DEAD) && !turret_has_flag(player, CRAFT_FLAG_DYING)) {
            PlayerCraftState *ship = F5_PTR_GET(player->ship, PlayerCraftState);
            s32 ptype;

            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(ship->model_node, CraftModelNode)->part_table, u8) + 4, ship, ship->model_scale);
            ptype = player->type;
            if (ptype == CRAFT_GIAN_SPEEDER || ptype == CRAFT_AAT_TANK || ptype == CRAFT_TF_GUNBOAT || ptype == CRAFT_FLASH_SPEEDER || ptype == CRAFT_SWAMP_SPEEDER) {
                u32 i;
                f32 pitchIn;
                f32 tmpVal;

                for (i = 0; i < 4; i++) {
                    if (F5_PTR_GET(ship->hp.turret.partsB[i], PartHolder) != NULL) {
                        craft_part_reset_matrix(F5_PTR_GET(ship->hp.turret.partsB[i], PartHolder), F5_PTR_GET(ship->hp.turret.partsA[i], PartResetSrc));
                    }
                }
                pitchIn = read_pitch_axis(&mgr->ctrl[idx], &((PadSlotRec *)g_pad_slots)[idx]);
                if (is_turret_mode(idx) || pitchIn != 0.0f) {
                    f32 target;
                    f32 diff;
                    if (pitchIn > 0.0f) {
                        target = pitchIn * player->turret_yaw_speed;
                    } else {
                        target = -pitchIn * player->turret_yaw_min;
                    }
                    diff = target - ship->turret_pitch;
                    if (fabsf(diff) > 0.1f) {
                        f32 maxStep;
                        tmpVal = player->turret_yaw_max;
                        maxStep = tmpVal * dt;
                        if (fabsf(diff) > maxStep) {
                            if (diff > 0.0) {
                                diff = maxStep;
                            } else if (diff < 0.0f) {
                                diff = -tmpVal * dt;
                            }
                        }
                        {
                            f32 next = ship->turret_pitch + diff;
                            if (next > player->turret_yaw_speed) {
                                ship->turret_pitch = player->turret_yaw_speed;
                            } else if (next < player->turret_yaw_min) {
                                ship->turret_pitch = player->turret_yaw_min;
                            } else {
                                ship->turret_pitch = next;
                            }
                        }
                    }
                    diff = ship->turret_pitch;
                    apply_turret_pitch(player, ship, diff);
                } else {
                    if ((player->flags & CRAFT_FLAG_TURRET_AUTO_CENTER) && ship->turret_pitch != 0.0f) {
                        f32 delta;
                        f32 next;
                        if (ship->turret_pitch > 0.0f) {
                            delta = -player->turret_yaw_max * dt;
                        } else {
                            delta = player->turret_yaw_max * dt;
                        }
                        if (fabsf(delta) > fabsf(ship->turret_pitch)) {
                            delta = -ship->turret_pitch;
                        }
                        next = ship->turret_pitch + delta;
                        ship->turret_pitch = next;
                        if (!(fabsf(next) < 0.0001f)) {
                            apply_turret_pitch(player, ship, next);
                        }
                    }
                }
                if (ship->recoil_timer > 0.0f) {
                    f32 off = ship->recoil_timer;
                    off /= 0.3f;
                    off *= off;
                    off *= ship->recoil_scale;
                    switch (player->type) {
                        case CRAFT_FLASH_SPEEDER:
                            craft_part_translate_axis((s32)F5_PTR_ADDR(F5_PTR_GET(ship->hp.turret.partsA[0], void)), F5_PTR_GET(ship->hp.turret.partsB[0], PartHolder), -off, AXIS_Z, 1);
                            break;
                        case CRAFT_AAT_TANK:
                            craft_part_translate_axis((s32)F5_PTR_ADDR(F5_PTR_GET(ship->hp.turret.partsA[0], void)), F5_PTR_GET(ship->hp.turret.partsB[0], PartHolder), off, AXIS_Y, 1);
                            break;
                    }
                }
            }

            if (player->type == CRAFT_AAT_TANK || player->type == CRAFT_TF_GUNBOAT) {
                f32 rollIn = read_roll_axis(&mgr->ctrl[idx], &((PadSlotRec *)g_pad_slots)[idx]);
                if (is_turret_mode(idx)) {
                    camera_enter_turret_mode(ship->pad_idx, ship->gunboat_mode);
                    if (rollIn != 0.0f) {
                        f32 cur = ship->turret_yaw;
                        f32 diff = ((rollIn * player->turret_pitch_min * dt) + cur) - cur;
                        if (fabsf(diff) > 0.1f) {
                            f32 next = cur + diff;
                            if (next < player->turret_pitch_speed && next > -player->turret_pitch_speed) {
                                ship->turret_yaw = next;
                            }
                        }
                    }
                } else {
                    camera_exit_turret_mode(ship->pad_idx);
                    if (ship->turret_yaw != 0.0f) {
                        f32 delta;
                        if (ship->turret_yaw > 0.0f) {
                            delta = 2.0f * (-player->turret_pitch_min * dt);
                        } else {
                            delta = 2.0f * (player->turret_pitch_min * dt);
                        }
                        if (fabsf(delta) > fabsf(ship->turret_yaw)) {
                            delta = -ship->turret_yaw;
                        }
                        ship->turret_yaw += delta;
                    }
                }
                {
                    f32 yaw = float_fmod_wrap(ship->turret_yaw + 180.0f, 360.0f);
                    if (yaw < 0.0f) {
                        yaw += 180.0f;
                    } else {
                        yaw -= 180.0f;
                    }
                    ship->turret_yaw = yaw;
                    craft_part_rotate_axis(F5_PTR_GET(ship->hp.turret.partsA[3], PartRotOwner), F5_PTR_GET(ship->hp.turret.partsB[3], PartHolder), yaw, AXIS_Y);
                }
            }

            craft_update_autoaim_target(player, ship);
            ship->fire_timer -= dt;
            if (ship->fire_timer <= 0.0f) {
                if (read_fire_btn(&mgr->ctrl[idx], &((PadSlotRec *)g_pad_slots)[idx]) != 0.0f) {
                    s32 flags = mgr->upgrade_flags;
                    f32 mult;
                    if (((flags >> 9) & 1) == 0) {
                        mult = 1.0f;
                    } else {
                        mult = idx[mgr->stats].fire_rate_scale;
                    }
                    ship->fire_timer = player->turret_pitch_max * mult;
                    craft_fire_primary_weapon(player);
                } else {
                    ship->fire_timer = 0.0f;
                }
            }

            craft_update_secondary_weapon(player, dt);
            if (ship->secondary_ammo < 0) {
                ship->secondary_ammo = 0;
            }

            if (read_cam_toggle(&mgr->ctrl[idx], &idx[(PadSlotRec *)g_pad_slots]) != 0.0f) {
                if (g_cam_toggle_btn_held == 0) {
                    camera_cycle_player_view(idx);
                }
                g_cam_toggle_btn_held = 1;
            } else {
                g_cam_toggle_btn_held = 0;
                if (read_cam6(&mgr->ctrl[idx], &((PadSlotRec *)g_pad_slots)[idx]) != 0.0f) {
                    camera_switch_player_mode(idx, CAM_MODE_COCKPIT_ALT);
                } else if (read_cam5(&mgr->ctrl[idx], &((PadSlotRec *)g_pad_slots)[idx]) != 0.0f) {
                    camera_switch_player_mode(idx, CAM_MODE_COCKPIT);
                } else if (read_cam1(&mgr->ctrl[idx], &((PadSlotRec *)g_pad_slots)[idx]) != 0.0f) {
                    camera_switch_player_mode(idx, CAM_MODE_CHASE);
                }
            }
        }
    }
}

static inline s32 call_find_autoaim_target(u16 sector_id, CraftPose *xf, void *out_pos, s32 locked_id, f32 range, f32 min_cos, f32 lead_dist, AutoaimTargetTypes *target_types, u8 vert_filter) {
    AutoaimTargetTypes blk = *target_types;
    return weapon_find_autoaim_target(sector_id, xf, out_pos, locked_id, range, min_cos, lead_dist, &blk, vert_filter);
}

static inline void get_weapon_xf(PlayerCraftSlot *ship, u8 idx, CraftPose *out) {

    PlayerCraftState *sub = F5_PTR_GET(ship->ship, PlayerCraftState);
    if (idx == INVALID_IDX_U8) {
        *out = sub->pose;
    } else {
        s32 node = sub->hp.hardpoints[idx];
        if (node == INVALID_IDX_U8) {
            *out = sub->pose;
        } else {
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(sub->model_node, CraftModelNode), 0, 0, &node, out, 0, 0);
            out->vel = sub->pose.vel;
        }
    }
    if (ship->flags & CRAFT_FLAG_TURRET_PITCH_AIM) {
        MtxBuf40 mtx;
        MtxBuf40 pos;
        Vec3f rot;
        pose_to_mtx34_scaled(&mtx, out, 1.0f);
        mtx43_decompose_pos_euler(&mtx, &pos, &rot);
        rot.y = -sub->turret_pitch;
        mtx33_from_euler_deg(&mtx, rot.x, rot.y, rot.z);
        matrix_scatter_copy_orthonormalize(out, &mtx);
        basis_orthonormalize(out);
    }
}

void craft_update_autoaim_target(PlayerCraftSlot *ship, PlayerCraftState *craft) {

    CraftPose xf;
    f32 range;
    f32 deg;
    f32 cos_val;
    f32 dist;

    get_weapon_xf(ship, k_craft_autoaim_hardpoint[ship->type], &xf);
    if (ship->type == CRAFT_AAT_TANK && hud_target_weapon_select(0) == 0) {
        if (fabsf(craft->turret_yaw) > 2.0f) {
            get_weapon_xf(ship, k_craft_primary_hardpoints[ship->type][craft->shot_cnt & 1], &xf);
        }
    }
    if (g_is_indoor_sector_level != 0) {
        range = k_craft_laser_cfg_indoor[ship->type].speed;
    } else if (g_has_heightmap_terrain != 0) {
        range = k_craft_laser_cfg_terrain[ship->type].speed;
    } else {
        range = k_craft_laser_cfg_space[ship->type].speed;
    }
    deg = k_craft_autoaim_cone_deg[ship->type];
    if (g_is_indoor_sector_level != 0 && ship->type == CRAFT_FLASH_SPEEDER) {
        deg = 1.0f;
    }
    cos_val = __cosf(deg * DEG2RAD_F);
    {
        f32 *base = k_craft_autoaim_dist;
        s32 idx = ship->type;
        f32 *p = &base[idx];
        if (idx == CRAFT_FLASH_SPEEDER) {
            dist = 300.0f;
        }
        dist = *p;
        if (idx == CRAFT_FLASH_SPEEDER && g_has_heightmap_terrain != 0) {
            dist = 300.0f;
        }
    }
    {
        CraftPose *xfp = &xf;
        u16 id;
        u8 flg = 0;
        id = F5_PTR_GET(craft->model_node, CraftModelNode)->actor_id;
        if (ship->flags & CRAFT_FLAG_GROUND_HOVER) {
            flg = 3;
        }
        craft->target_id = call_find_autoaim_target(id, xfp, &craft->target_pos, craft->target_id, range, cos_val, dist, &k_autoaim_target_types, flg);
    }
}

static inline void get_hardpoint(PlayerCraftSlot *ship, u8 slot, CraftPose *out) {

    PlayerCraftState *sub = F5_PTR_GET(ship->ship, PlayerCraftState);

    if (slot == INVALID_IDX_U8) {
        *out = sub->pose;
    } else {
        s32 bone = sub->hp.hardpoints[slot];
        if (bone == INVALID_IDX_U8) {
            *out = sub->pose;
        } else {
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(sub->model_node, void), 0, 0, &bone, out, 0, 0);
            out->vel = sub->pose.vel;
        }
    }

    if (ship->flags & CRAFT_FLAG_TURRET_PITCH_AIM) {
        Mtx3x3 rot_mtx;
        Vec3f pos_tmp;
        Vec3f euler;
        pose_to_mtx34_scaled(&rot_mtx, out, 1.0f);
        mtx43_decompose_pos_euler(&rot_mtx, &pos_tmp, &euler);
        euler.y = -sub->turret_pitch;
        mtx33_from_euler_deg(&rot_mtx, euler.x, euler.y, euler.z);
        matrix_scatter_copy_orthonormalize(out, &rot_mtx);
        basis_orthonormalize(out);
    }
}

static inline void get_hardpoint_alt(PlayerCraftSlot *ship, u8 shot_cnt, CraftPose *out) {

    u8 *tbl = &k_craft_primary_hardpoints[0][0];
    s32 idx = ship->type * 2;
    u8 slot;
    PlayerCraftState *sub;

    if (((shot_cnt ^ 1) & 1) != 0) {
        idx += 1;
    }
    slot = tbl[idx];
    sub = F5_PTR_GET(ship->ship, PlayerCraftState);

    if (slot == INVALID_IDX_U8) {
        *out = sub->pose;
    } else {
        s32 bone = sub->hp.hardpoints[slot];
        if (bone == INVALID_IDX_U8) {
            *out = sub->pose;
        } else {
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(sub->model_node, void), 0, 0, &bone, out, 0, 0);
            out->vel = sub->pose.vel;
        }
    }

    if (ship->flags & CRAFT_FLAG_TURRET_PITCH_AIM) {
        Mtx3x3 rot_mtx;
        Vec3f pos_tmp;
        Vec3f euler;
        pose_to_mtx34_scaled(&rot_mtx, out, 1.0f);
        mtx43_decompose_pos_euler(&rot_mtx, &pos_tmp, &euler);
        euler.y = -sub->turret_pitch;
        mtx33_from_euler_deg(&rot_mtx, euler.x, euler.y, euler.z);
        matrix_scatter_copy_orthonormalize(out, &rot_mtx);
        basis_orthonormalize(out);
    }
}

void craft_fire_primary_weapon(PlayerCraftSlot *ship) {

    CraftPose mtx;
    Vec3f scale;
    PlayerCraftState *sub;
    f32 speed;
    f32 aim;
    f32 mult;
    f32 dmg;
    s32 type;
    s32 sfx;

    sub = F5_PTR_GET(ship->ship, PlayerCraftState);
    if (g_is_indoor_sector_level != 0) {
        scale.x = scale.y = k_craft_laser_cfg_indoor[ship->type].xy;
        scale.z = k_craft_laser_cfg_indoor[ship->type].z;
    } else if (g_has_heightmap_terrain != 0) {
        scale.x = scale.y = k_craft_laser_cfg_terrain[ship->type].xy;
        scale.z = k_craft_laser_cfg_terrain[ship->type].z;
    } else {
        scale.x = scale.y = k_craft_laser_cfg_space[ship->type].xy;
        scale.z = k_craft_laser_cfg_space[ship->type].z;
    }

    get_hardpoint(ship, k_craft_primary_hardpoints[ship->type][sub->shot_cnt & 1], &mtx);

    {
        Vec3f target;
        s32 idx138;

        if (g_is_indoor_sector_level != 0) {
            speed = k_craft_laser_cfg_indoor[ship->type].speed;
        } else if (g_has_heightmap_terrain != 0) {
            speed = k_craft_laser_cfg_terrain[ship->type].speed;
        } else {
            speed = k_craft_laser_cfg_space[ship->type].speed;
        }

        aim = k_craft_autoaim_lead[ship->type];
        if (g_is_indoor_sector_level != 0 && ship->type == CRAFT_FLASH_SPEEDER) {
            aim = 0.85f;
        }

        target = sub->target_pos;
        if (sub->target_id != INVALID_IDX_U16) {
            weapon_aim_towards_point(&mtx, &target, aim);
        }

        type = ship->type;
        idx138 = sub->pad_idx;
        if (!(((PlayerCraftMgr *)g_player_craft_mgr)->upgrade_flags & 1)) {
            mult = 1.0f;
        } else {
            mult = ((PlayerCraftMgr *)g_player_craft_mgr)->stats[idx138].dmg_scale;
        }
        dmg = k_craft_primary_damage[type] * mult;

        switch (ship->type) {
            case CRAFT_N1_STARFIGHTER:
            case CRAFT_POLICE_CRUISER:
            case CRAFT_NABOO_BOMBER:
            case CRAFT_SITH_INFILTRATOR:
                weapon_fire_projectile(ship->type != CRAFT_SITH_INFILTRATOR, sub->gunboat_mode, &mtx, &scale, 0, speed, dmg);
                break;
            case CRAFT_GIAN_SPEEDER:
                weapon_fire_projectile(PROJ_LASER_PLAYER_1, sub->gunboat_mode, &mtx, &scale, 0, speed, dmg);
                get_hardpoint_alt(ship, sub->shot_cnt, &mtx);
                if (sub->target_id != INVALID_IDX_U16) {
                    weapon_aim_towards_point(&mtx, &target, aim);
                }
                weapon_fire_projectile(PROJ_LASER_PLAYER_1, sub->gunboat_mode, &mtx, &scale, 0, speed, dmg);
                break;
            case CRAFT_AAT_TANK:
                weapon_fire_projectile(PROJ_LASER_PLAYER_0, sub->gunboat_mode, &mtx, &scale, 0, speed, dmg);
                get_hardpoint_alt(ship, sub->shot_cnt, &mtx);
                if (sub->target_id != INVALID_IDX_U16) {
                    weapon_aim_towards_point(&mtx, &target, aim);
                }
                weapon_fire_projectile(PROJ_LASER_PLAYER_0, sub->gunboat_mode, &mtx, &scale, 0, speed, dmg);
                break;
            case CRAFT_STAP:
                weapon_fire_projectile(PROJ_LASER_PLAYER_0, sub->gunboat_mode, &mtx, &scale, 0, speed, dmg);
                break;
            case CRAFT_TF_GUNBOAT:
                weapon_fire_projectile(PROJ_LASER_PLAYER_0, sub->gunboat_mode, &mtx, &scale, 0, speed, dmg);
                get_hardpoint_alt(ship, sub->shot_cnt, &mtx);
                if (sub->target_id != INVALID_IDX_U16) {
                    weapon_aim_towards_point(&mtx, &target, aim);
                }
                weapon_fire_projectile(PROJ_LASER_PLAYER_0, sub->gunboat_mode, &mtx, &scale, 0, speed, dmg);
                break;
            case CRAFT_SWAMP_SPEEDER:
                weapon_fire_projectile(PROJ_LASER_PLAYER_1, sub->gunboat_mode, &mtx, &scale, 0, speed, dmg);
                get_hardpoint_alt(ship, sub->shot_cnt, &mtx);
                if (sub->target_id != INVALID_IDX_U16) {
                    weapon_aim_towards_point(&mtx, &target, aim);
                }
                weapon_fire_projectile(PROJ_LASER_PLAYER_1, sub->gunboat_mode, &mtx, &scale, 0, speed, dmg);
                break;
            case CRAFT_FLASH_SPEEDER:
                dyn_light_spawn_anim_at(&mtx, 10.0f, 1, 60.0f, weapon_fire_projectile(PROJ_LASER_PLAYER_1, sub->gunboat_mode, &mtx, &scale, 0, speed, dmg), 4, 0.35f);
                sub->recoil_scale = 0.35f;
                sub->recoil_timer = 0.3f;
                if (g_is_indoor_sector_level != 0) {
                    sub->recoil_scale = 0.175f;
                }
                break;
            default:
                dyn_light_spawn_anim_at(&mtx, 10.0f, 1, 60.0f, weapon_fire_projectile(PROJ_LASER_PLAYER_1, sub->gunboat_mode, &mtx, &scale, 0, speed, dmg), 4, 0.35f);
                break;
        }
    }

    switch (ship->type) {
        case CRAFT_STAP:
            sfx = 0xB;
            break;
        case CRAFT_GIAN_SPEEDER:
            sfx = 0x33;
            break;
        case CRAFT_FLASH_SPEEDER:
            sfx = 0x2D;
            break;
        case CRAFT_TF_GUNBOAT:
            sfx = 0x34;
            break;
        case CRAFT_POLICE_CRUISER:
            sfx = 0x6E;
            break;
        case CRAFT_NABOO_BOMBER:
            sfx = 0x58;
            break;
        case CRAFT_AAT_TANK:
            sfx = 1;
            break;
        case CRAFT_SWAMP_SPEEDER:
            sfx = 0x75;
            break;
        case CRAFT_ROYAL_STARFIGHTER:
            sfx = 0x70;
            break;
        case CRAFT_SITH_INFILTRATOR:
            sfx = 0x36;
            break;
        default:
            sfx = 0x59;
            break;
    }

    sound_play_3d_weapon_sfx(&mtx, sfx);
    sub->shot_cnt++;
}

static __inline__ s32 has_flag_u13(PlayerCraftSlot *p, u32 mask) {
    return (p->flags & mask) == mask;
}

static __inline__ void vec3_scale_split(Vec3f *v, f32 s) {
    v->x = s * v->x;
    v->y = s * v->y;
    v->z = s * v->z;
}

static __inline__ void vec3_copy_f(Vec3f *dst, Vec3f *src) {
    memcpy(dst, src, sizeof(Vec3f));
}

static __inline__ void vec3_scale(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ u8 get_alt_barrel(s32 craft_type, u8 barrelIdx) {
    u8 *tbl = k_craft_secondary_hardpoints;
    s32 col = craft_type * 2;
    if ((barrelIdx ^ 1) & 1) {
        col += 1;
    }
    return tbl[col];
}

static __inline__ f32 get_pad_trigger(void) {
    PadSlotRec *pad = g_pad_slots;
    CraftCtrlCfg *cfg = &g_player_ctrl_cfg;
    if (g_game_ctx[0x10] == 0 && pad->status == 1 && cfg->secondary_fire_mask != 0) {
        f32 ret = 0.0f;
        if (g_pad_slots[0].btns & cfg->secondary_fire_mask) {
            ret = 1.0f;
        }
        return ret;
    }
    return 0.0f;
}

static __inline__ void get_muzzle_pose(PlayerCraftSlot *craft, u8 idx, PaddedPose *out) {

    PlayerCraftState *ship = F5_PTR_GET(craft->ship, PlayerCraftState);
    if (idx == INVALID_IDX_U8) {
        out->p = ship->pose;
    } else {
        s32 bone = ship->hp.hardpoints[idx];
        if (bone == INVALID_IDX_U8) {
            out->p = ship->pose;
        } else {
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(ship->model_node, void), 0, 0, &bone, out, 0, 0);
            out->p.vel = ship->pose.vel;
        }
    }
    if (craft->flags & CRAFT_FLAG_TURRET_PITCH_AIM) {
        MtxBuf40 mtx;
        MtxBuf40 pos;
        PaddedVec3 rot;
        pose_to_mtx34_scaled(&mtx, out, 1.0f);
        mtx43_decompose_pos_euler(&mtx, &pos, &rot);
        rot.v.y = -ship->turret_pitch;
        mtx33_from_euler_deg(&mtx, rot.v.x, rot.v.y, rot.v.z);
        matrix_scatter_copy_orthonormalize(out, &mtx);
        basis_orthonormalize(out);
    }
}

void craft_update_secondary_weapon(PlayerCraftSlot *craft, f32 dt) {

    PaddedPose muzzle_pose;
    PlayerCraftState *ship = F5_PTR_GET(craft->ship, PlayerCraftState);
    f32 aim_range;
    f32 scale_val;
    f32 vx;
    s32 no_autoaim;
    u8 idx0;

    idx0 = k_craft_secondary_hardpoints[(ship->barrel_idx & 1) + craft->type * 2];
    get_muzzle_pose(craft, idx0, &muzzle_pose);

    no_autoaim = 0;
    aim_range = k_craft_autoaim_lead[craft->type];
    if (craft->secondary_weapon_type == SEC_WPN_SEEKER_TORPEDO || craft->secondary_weapon_type == SEC_WPN_SEEKER_MISSILE || craft->secondary_weapon_type == SEC_WPN_ION_HOMING) {
        no_autoaim = 1;
    }

    switch (craft->type) {
        case CRAFT_N1_STARFIGHTER:
        case CRAFT_POLICE_CRUISER:
            if (hud_target_update(0, dt, &muzzle_pose, (u8)(u32)get_pad_trigger(), &ship->target_id) != 0) {
                if (!no_autoaim && ship->target_id != INVALID_IDX_U16) {
                    weapon_aim_towards_point(&muzzle_pose, &ship->target_pos, aim_range);
                }
                hud_target_fire(0, ship->gunboat_mode, ship, &muzzle_pose, craft->secondary_weapon_type, ship->target_id);
                ship->barrel_idx++;
                ship->secondary_ammo--;
            }
            break;

        case CRAFT_GIAN_SPEEDER:
            if (hud_target_update(0, dt, &muzzle_pose, (u8)(u32)get_pad_trigger(), &ship->target_id) != 0) {
                s32 proj;
                if (!no_autoaim && ship->target_id != INVALID_IDX_U16) {
                    weapon_aim_towards_point(&muzzle_pose, &ship->target_pos, aim_range);
                }
                proj = hud_target_fire(0, ship->gunboat_mode, ship, &muzzle_pose, craft->secondary_weapon_type, ship->target_id);
                ship->barrel_idx++;
                dyn_light_spawn_anim_at(&muzzle_pose, 10.0f, 1, 60.0f, proj, 4, 0.35f);
            }
            break;

        case CRAFT_SWAMP_SPEEDER:
            if (hud_target_update(0, dt, &muzzle_pose, (u8)(u32)get_pad_trigger(), &ship->target_id) != 0) {
                s32 proj;
                s32 col;
                u8 idx1;
                if (!no_autoaim && ship->target_id != INVALID_IDX_U16) {
                    weapon_aim_towards_point(&muzzle_pose, &ship->target_pos, aim_range);
                }
                proj = hud_target_fire(0, ship->gunboat_mode, ship, &muzzle_pose, craft->secondary_weapon_type, ship->target_id);
                dyn_light_spawn_anim_at(&muzzle_pose, 10.0f, 1, 60.0f, proj, 4, 0.35f);
                ship->barrel_idx++;
                idx1 = get_alt_barrel(craft->type, ship->barrel_idx);
                get_muzzle_pose(craft, idx1, &muzzle_pose);
                if (ship->target_id != INVALID_IDX_U16) {
                    weapon_aim_towards_point(&muzzle_pose, &ship->target_pos, aim_range);
                }
                proj = hud_target_fire(0, ship->gunboat_mode, ship, &muzzle_pose, craft->secondary_weapon_type, ship->target_id);
                dyn_light_spawn_anim_at(&muzzle_pose, 10.0f, 1, 60.0f, proj, 4, 0.35f);
            }
            break;

        case CRAFT_AAT_TANK:
            if (hud_target_update(0, dt, &muzzle_pose, (u8)(u32)get_pad_trigger(), &ship->target_id) != 0) {
                hud_target_fire(0, ship->gunboat_mode, ship, &muzzle_pose, craft->secondary_weapon_type, ship->target_id);
                ship->barrel_idx++;
                ship->secondary_ammo--;
                if (!has_flag_u13(craft, CRAFT_FLAG_NO_RECOIL)) {
                    PaddedVec3 recoil_vec;
                    u32 i;
                    f32 recoil_scale;
                    f32 recoil_dur;
                    recoil_scale = 0.1f;
                    recoil_dur = 0.3f;
                    do {
                        do {
                            do {
                                do {
                                    do {
                                        do {
                                            do {
                                                do {
                        scale_val = -20.0f;
                                                } while (0);
                                            } while (0);
                                        } while (0);
                                    } while (0);
                                } while (0);
                            } while (0);
                        } while (0);
                    } while (0);
                    ship->recoil_scale = recoil_scale;
                    ship->recoil_timer = recoil_dur;
                    recoil_vec.v = muzzle_pose.p.fwd;
                    vx = recoil_vec.v.x;
                    vx *= scale_val;
                    recoil_vec.v.x = vx;
                    recoil_vec.v.y *= scale_val;
                    recoil_vec.v.z *= scale_val;
                    for (i = 0; i < 5; i++) {
                        if (ship->recoil[i].timer <= 0.0f && ship->recoil[i].active == 0) {
                            ship->recoil[i].active = 1;
                            memcpy(&ship->recoil[i].vel, &recoil_vec.v, sizeof(Vec3f));
                            ship->recoil[i].timer = 0.5f;
                            ship->recoil[i].weapon_type = 0;
                            break;
                        }
                    }
                }
            }
            break;

        case CRAFT_TF_GUNBOAT:
        case CRAFT_NABOO_BOMBER:
            if (hud_target_update(0, dt, &muzzle_pose, (u8)(u32)get_pad_trigger(), &ship->target_id) != 0) {
                hud_target_fire(0, ship->gunboat_mode, ship, &muzzle_pose, craft->secondary_weapon_type, ship->target_id);
                ship->barrel_idx++;
                ship->secondary_ammo--;
            }
            break;

        case CRAFT_FLASH_SPEEDER:
            if (hud_target_update(0, dt, &muzzle_pose, (u8)(u32)get_pad_trigger(), &ship->target_id) != 0) {
                s32 proj;
                if (!no_autoaim) {
                    if (ship->target_id != INVALID_IDX_U16) {
                        weapon_aim_towards_point(&muzzle_pose, &ship->target_pos, aim_range);
                    } else {
                        PaddedPose hp_pose;
                        s32 bone = k_craft_autoaim_hardpoint[craft->type];
                        bone = ship->hp.hardpoints[bone];
                        hob_inst_get_hardpoint_indexed(F5_PTR_GET(ship->model_node, void), 0, 0, &bone, &hp_pose, 0, 0);
                        vec3_scale(&hp_pose.p.fwd, 200.0f);
                        hp_pose.p.pos.x += hp_pose.p.fwd.x;
                        hp_pose.p.pos.y += hp_pose.p.fwd.y;
                        hp_pose.p.pos.z += hp_pose.p.fwd.z;
                        weapon_aim_towards_point(&muzzle_pose, &hp_pose.p.pos, 1.0f);
                    }
                }
                proj = hud_target_fire(0, ship->gunboat_mode, ship, &muzzle_pose, craft->secondary_weapon_type, ship->target_id);
                if (proj != INVALID_IDX_U16) {
                    SecondaryMsgEvt msg;
                    msg.msg_type = PROJ_CMD_SET_BLAST_RADIUS;
                    msg.damage = 10.0f;
                    actor_send_msg(proj, ACTOR_MSG_CUSTOM_CMD, &msg);
                    ship->barrel_idx++;
                    ship->secondary_ammo--;
                    if (!has_flag_u13(craft, CRAFT_FLAG_NO_RECOIL)) {
                        PaddedVec3 recoil_dir;
                        s32 is_zero = 0;
                        recoil_dir.v = muzzle_pose.p.fwd;
                        recoil_dir.v.y = 0.0f;
                        if (fabsf(recoil_dir.v.x) < 0.0001f && fabsf(recoil_dir.v.y) < 0.0001f && fabsf(recoil_dir.v.z) < 0.0001f) {
                            is_zero = 1;
                        }
                        if (!is_zero) {
                            u32 i;
                            vec3_normalize(&recoil_dir.v);
                            i = 0;
                            scale_val = -10.0f;
                            vx = recoil_dir.v.x;
                            vx *= scale_val;
                            recoil_dir.v.x = vx;
                            recoil_dir.v.y *= scale_val;
                            recoil_dir.v.z *= scale_val;
                            for (; i < 5; i++) {
                                if (ship->recoil[i].timer <= 0.0f && ship->recoil[i].active == 0) {
                                    ship->recoil[i].active = 1;
                                    memcpy(&ship->recoil[i].vel, &recoil_dir.v, sizeof(Vec3f));
                                    ship->recoil[i].timer = 0.2f;
                                    ship->recoil[i].weapon_type = 0;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            /* fallthrough */
        default:
            if (hud_target_update(0, dt, &muzzle_pose, (u8)(u32)get_pad_trigger(), &ship->target_id) != 0) {
                if (!no_autoaim && ship->target_id != INVALID_IDX_U16) {
                    weapon_aim_towards_point(&muzzle_pose, &ship->target_pos, aim_range);
                }
                hud_target_fire(0, ship->gunboat_mode, ship, &muzzle_pose, craft->secondary_weapon_type, ship->target_id);
                ship->barrel_idx++;
                ship->secondary_ammo--;
            }
            break;
    }
}

f32 ctrl_cfg_get_invert_pitch(CraftCtrlCfg *cfg, void *pad) {
    f32 ret = 1.0f;
    if (cfg->invert_pitch == 0) {
        ret = 0.0f;
    }
    return ret;
}

f32 ctrl_cfg_get_deadzone_x(CraftCtrlCfg *cfg) {
    return cfg->deadzone_x;
}

f32 ctrl_cfg_get_deadzone_y(CraftCtrlCfg *cfg) {
    return cfg->deadzone_y;
}

f32 ctrl_cfg_get_sens_x(CraftCtrlCfg *cfg) {
    return cfg->sens_x;
}

f32 ctrl_cfg_get_sens_y(CraftCtrlCfg *cfg) {
    return cfg->sens_y;
}

void craft_get_hardpoint_xform(PlayerCraftSlot *craft, s32 hp_slot, CraftPose *out_hardpoint) {

    Mtx3x4 mtx;
    Vec3f pos_tmp;
    Vec3f euler;
    s32 hp_idx;
    PlayerCraftState *inner;

    inner = F5_PTR_GET(craft->ship, PlayerCraftState);
    if (hp_slot == INVALID_IDX_U8) {
        *out_hardpoint = inner->pose;
    } else {
        hp_idx = inner->hp.hardpoints[hp_slot];
        if (hp_idx == INVALID_IDX_U8) {
            *out_hardpoint = inner->pose;
        } else {
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(inner->model_node, void), 0, 0, &hp_idx, out_hardpoint, 0, 0);
            out_hardpoint->vel = inner->pose.vel;
        }
    }
    if (craft->flags & CRAFT_FLAG_TURRET_PITCH_AIM) {
        pose_to_mtx34_scaled(&mtx, out_hardpoint, 1.0f);
        mtx43_decompose_pos_euler(&mtx, &pos_tmp, &euler);
        euler.y = -inner->turret_pitch;
        mtx33_from_euler_deg(&mtx, euler.x, euler.y, euler.z);
        matrix_scatter_copy_orthonormalize(out_hardpoint, &mtx);
        basis_orthonormalize(out_hardpoint);
    }
}

void craft_part_reset_matrix(PartHolder *target, PartResetSrc *src) {
    F5_PTR_GET(target->sub, PartMtxNode)->mtx = src->mat;
}

void craft_part_rotate_axis(PartRotOwner *owner, PartHolder *holder, f32 angle_deg, u32 axis) {

    Mtx3x4 m1;
    Mtx3x4 m2;

    matrix_identity_init(&m1);
    if (owner->flags & 1) {
        vec3_add_inplace(&m1, -owner->x, -owner->y, -owner->z);
    }
    switch (axis) {
    case AXIS_X:
        sincos_rotate_buffer_scaled(&m1, angle_deg);
        break;
    case AXIS_Y:
        rot_matrix_angle_neg_call(&m1, angle_deg);
        break;
    case AXIS_Z:
        rot_matrix_angle_scaled_call(&m1, angle_deg);
        break;
    }
    if (owner->flags & 1) {
        vec3_add_inplace(&m1, owner->x, owner->y, owner->z);
    }
    mtx34_mul(&F5_PTR_GET(holder->sub, PartMtxNode)->mtx, &m1, &m2);
    F5_PTR_GET(holder->sub, PartMtxNode)->mtx = m2;
}

void craft_part_slerp_rotate_axis(PartRotOwner *owner, PartHolder *holder, f32 angle_deg, u32 axis) {

    Mtx3x4 m1;
    Mtx3x4 m2;
    Quat q1;
    Quat q2;
    Quat q3;

    matrix_identity_init(&m1);
    if (owner->flags & 1) {
        vec3_add_inplace(&m1, -owner->x, -owner->y, -owner->z);
    }
    switch (axis) {
    case AXIS_X:
        sincos_rotate_buffer_scaled(&m1, angle_deg);
        break;
    case AXIS_Y:
        rot_matrix_angle_neg_call(&m1, angle_deg);
        break;
    case AXIS_Z:
        rot_matrix_angle_scaled_call(&m1, angle_deg);
        break;
    }
    if (owner->flags & 1) {
        vec3_add_inplace(&m1, owner->x, owner->y, owner->z);
    }
    mtx34_mul(&F5_PTR_GET(holder->sub, PartMtxNode)->mtx, &m1, &m2);
    matrix_to_quat(&m2, &q1);
    matrix_to_quat(&F5_PTR_GET(holder->sub, PartMtxNode)->mtx, &q2);
    quat_slerp_step(&q1, &q2, 0.1f, &q3);
    quat_to_matrix_convert(&q3, &m2);
    F5_PTR_GET(holder->sub, PartMtxNode)->mtx = m2;
}

static __inline__ void vec3_scale_u19(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void craft_part_translate_axis(s32 unused_owner, PartHolder *holder, f32 dist, u8 axis, s32 use_local) {

    Vec3f dir;
    CraftPose xf;
    Vec3f *pdir;

    matrix_scatter_copy_orthonormalize(&xf, &F5_PTR_GET(holder->sub, PartMtxNode)->mtx);
    switch (axis) {
    case AXIS_X:
        if (use_local == 0) {
            pdir = &dir;
            dir.x = 1.0f;
            pdir->y = 0.0f;
            pdir->z = 0.0f;
        }
        break;
    case AXIS_Y:
        if (use_local != 0) {
            dir = xf.up;
        } else {
            pdir = &dir;
            dir.x = 0.0f;
            pdir->z = 0.0f;
            pdir->y = 1.0f;
        }
        break;
    case AXIS_Z:
        if (use_local != 0) {
            dir = xf.fwd;
        } else {
            pdir = &dir;
            dir.x = 0.0f;
            pdir->y = 0.0f;
            pdir->z = 1.0f;
        }
        break;
    }
    vec3_scale_u19(&dir, dist);
    vec3_add_inplace(&F5_PTR_GET(holder->sub, PartMtxNode)->mtx, dir.x, dir.y, dir.z);
}
