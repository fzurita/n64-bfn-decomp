/* Merged Pure-C TU: overlay/fx/craft_controls (20 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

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
    Vec3f pos;      /* 0x00 */
    Vec3f fwd;      /* 0x0C */
    Vec3f up;       /* 0x18 */
    Vec3f vel;      /* 0x24 */
} CraftAimXform;
typedef struct {
    f32 m[3][4];
} Mtx3x4;
typedef struct {
    CraftAimXform xform; /* 0x00 */
    F5_PTR_CELL(void) node;          /* 0x30 */
    u8 pad34[0x2CC];
    f32 turret_pitch;          /* 0x300 */
    u8 pad304[4];
    u8 turret_hp_main;           /* 0x308 */
    u8 pad309;
    u8 turret_hp_alt;           /* 0x30A */
    u8 turret_hp_gunboat;           /* 0x30B */
} CraftAimState;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(CraftAimState) craft; /* 0x6C */
    u8 pad70[0xA8];
    s32 type;             /* 0x118 */
    u8 pad11C[4];
    u32 flags;            /* 0x120 */
} CraftAimObj;
typedef struct {
    u32 fire_mask;
    u32 secondary_fire_mask;
    u32 roll_axis;
    u32 roll_neg_mask;
    u32 roll_pos_mask;
    f32 roll_btn_scale;
    u32 pitch_axis;
    u32 pitch_pos_mask;
    u32 pitch_neg_mask;
    f32 pitch_btn_scale;
    u32 accel_mask;
    u32 brake_mask1;
    u32 brake_mask2;
    u32 lock_mask;
    u32 cam_toggle_mask;
    u32 pad3C[3];
    u32 roll_mod_mask;
    f32 roll_mod_scale;
    u32 boost_mask;
    f32 boost_scale;
    u32 hold_mask;
    u32 roll_alt_mask1;
    u32 roll_alt_mask2;
    u32 pad64;
    f32 speed_scale;
    u32 invert_pitch;
    f32 deadzone_x;
    f32 deadzone_y;
    f32 curve_x;
    f32 curve_y;
    f32 sens_x;
    f32 sens_y;
} CtrlPresetCfgA;
typedef struct {
    u32 fire_mask;
    u32 secondary_fire_mask;
    u32 roll_axis;
    u32 roll_neg_mask;
    u32 roll_pos_mask;
    f32 roll_btn_scale;
    u32 pitch_axis;
    u32 pitch_pos_mask;
    u32 pitch_neg_mask;
    f32 pitch_btn_scale;
    u32 accel_mask;
    u32 brake_mask1;
    u32 brake_mask2;
    u32 lock_mask;
    u32 cam_toggle_mask;
    u32 pad3C[3];
    u32 roll_mod_mask;
    f32 roll_mod_scale;
    u32 boost_mask;
    f32 boost_scale;
    u32 hold_mask;
    u32 roll_alt_mask1;
    u32 roll_alt_mask2;
    u32 pad64;
    f32 speed_scale;
    u32 invert_pitch;
    f32 deadzone_x;
    f32 deadzone_y;
    f32 curve_x;
    f32 curve_y;
    f32 sens_x;
    f32 sens_y;
} CtrlPresetCfgB;
typedef struct {
    u32 fire_mask;
    u32 secondary_fire_mask;
    u32 roll_axis;
    u32 roll_neg_mask;
    u32 roll_pos_mask;
    f32 roll_btn_scale;
    u32 pitch_axis;
    u32 pitch_pos_mask;
    u32 pitch_neg_mask;
    f32 pitch_btn_scale;
    u32 accel_mask;
    u32 brake_mask1;
    u32 brake_mask2;
    u32 lock_mask;
    u32 cam_toggle_mask;
    u32 pad3C[3];
    u32 roll_mod_mask;
    f32 roll_mod_scale;
    u32 boost_mask;
    f32 boost_scale;
    u32 hold_mask;
    u32 roll_alt_mask1;
    u32 roll_alt_mask2;
    u32 pad64;
    f32 speed_scale;
    u32 invert_pitch;
    f32 deadzone_x;
    f32 deadzone_y;
    f32 curve_x;
    f32 curve_y;
    f32 sens_x;
    f32 sens_y;
} CtrlPresetCfgC;
typedef struct {
    u32 fire_mask, secondary_fire_mask, roll_axis, roll_neg_mask, roll_pos_mask;
    f32 roll_btn_scale;
    u32 pitch_axis, pitch_pos_mask, pitch_neg_mask;
    f32 pitch_btn_scale;
    u32 accel_mask, brake_mask1, brake_mask2, lock_mask, cam_toggle_mask, pad3C[3];
    u32 roll_mod_mask;
    f32 roll_mod_scale;
    u32 boost_mask;
    f32 boost_scale;
    u32 hold_mask, roll_alt_mask1, roll_alt_mask2, pad64;
    f32 speed_scale;
    u32 invert_pitch;
    f32 deadzone_x, deadzone_y, curve_x, curve_y, sens_x, sens_y;
} CtrlPresetCfg;
typedef struct {
    /* 0x00 */ s32 fire_mask;
    /* 0x04 */ s32 secondary_fire_mask;
    /* 0x08 */ s32 roll_axis;
    /* 0x0C */ s32 roll_neg_mask;
    /* 0x10 */ s32 roll_pos_mask;
    /* 0x14 */ f32 roll_btn_scale;
    /* 0x18 */ s32 pitch_axis;
    /* 0x1C */ s32 pitch_pos_mask;
    /* 0x20 */ s32 pitch_neg_mask;
    /* 0x24 */ f32 pitch_btn_scale;
    /* 0x28 */ s32 accel_mask;
    /* 0x2C */ s32 brake_mask1;
    /* 0x30 */ s32 brake_mask2;
    /* 0x34 */ s32 lock_mask;
    /* 0x38 */ s32 cam_toggle_mask;
    /* 0x3C */ s32 cam_mode6_mask;
    /* 0x40 */ s32 cam_mode5_mask;
    /* 0x44 */ s32 cam_mode1_mask;
    /* 0x48 */ s32 roll_mod_mask;
    /* 0x4C */ f32 roll_mod_scale;
    /* 0x50 */ s32 boost_mask;
    /* 0x54 */ f32 boost_scale;
    /* 0x58 */ s32 hold_mask;
    /* 0x5C */ s32 roll_alt_mask1;
    /* 0x60 */ s32 roll_alt_mask2;
    /* 0x64 */ s32 stick_throttle;
    /* 0x68 */ f32 speed_scale;
    /* 0x6C */ s32 invert_pitch;
    /* 0x70 */ f32 deadzone_x;
    /* 0x74 */ f32 deadzone_y;
    /* 0x78 */ f32 curve_x;
    /* 0x7C */ f32 curve_y;
    /* 0x80 */ f32 sens_x;
    /* 0x84 */ f32 sens_y;
} CtrlLoadCfg;
typedef struct {
    u16 f[18];
} CtrlPresetMap;
typedef struct {
    u8 pad0[0x120];
    s32 flags;
} CtrlApplyCraftObj;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(CtrlApplyCraftObj) sub;
} CtrlApplyMgr;
typedef struct {
    u8 pad0[0x54];
    f32 boost_scale;
    u8 pad58[0xC];
    s32 stick_throttle;
} CtrlApplyCfg;
typedef struct {
    /* 0x000 */ u8 pad000[0x10];
    /* 0x010 */ f32 fwd_y;
    /* 0x014 */ u8 pad014[0x08];
    /* 0x01C */ f32 up_y;
    /* 0x020 */ u8 pad020[0x04];
    /* 0x024 */ Vec3f vel;
    /* 0x030 */ u8 pad030[0x20];
    /* 0x050 */ f32 roll_rate;
    /* 0x054 */ f32 pitch_rate;
    /* 0x058 */ f32 yaw_rate;
    /* 0x05C */ u8 pad05C[0x1C];
    /* 0x078 */ f32 speed;
    /* 0x07C */ f32 speed2;
    /* 0x080 */ u8 pad080[0xB8];
    /* 0x138 */ s32 pad_idx;
    /* 0x13C */ u8 pad13C[0x14];
    /* 0x150 */ f32 boost_energy;
    /* 0x154 */ u8 pad154[0x224];
    /* 0x378 */ f32 hover_roll_bias;
    /* 0x37C */ u8 pad37C[0x5C];
    /* 0x3D8 */ f32 speed_override;
} FlightCraftState;
typedef struct {
    /* 0x000 */ Vec3f accel;
    /* 0x00C */ Vec3f rot_input;
    /* 0x018 */ Vec3f rot_rate_scale;
    /* 0x024 */ f32 throttle;
    /* 0x028 */ u8 pad028[0x44];
                F5_PTR_CELL(FlightCraftState) ship;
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
    /* 0x0D0 */ u8 pad0D0[0x48];
    /* 0x118 */ s32 type;
    /* 0x11C */ s32 sub_type;
    /* 0x120 */ u32 flags;
} FlightCraftObj;
typedef struct {
    /* 0x00 */ u8 pad00[0x08];
    /* 0x08 */ u32 rollAxis;
    /* 0x0C */ u32 rollNegMask;
    /* 0x10 */ u32 rollPosMask;
    /* 0x14 */ f32 rollBtnScale;
    /* 0x18 */ u32 pitchAxis;
    /* 0x1C */ u32 pitchPosMask;
    /* 0x20 */ u32 pitchNegMask;
    /* 0x24 */ f32 pitchBtnScale;
    /* 0x28 */ u32 accelMask;
    /* 0x2C */ u32 brakeMask1;
    /* 0x30 */ u32 brakeMask2;
    /* 0x34 */ u32 lockMask;
    /* 0x38 */ u8 pad38[0x10];
    /* 0x48 */ u32 rollModMask;
    /* 0x4C */ f32 rollModScale;
    /* 0x50 */ u32 boostMask;
    /* 0x54 */ f32 boostScale;
    /* 0x58 */ u32 holdMask;
    /* 0x5C */ u8 pad5C[0x08];
    /* 0x64 */ u32 stickThrottle;
    /* 0x68 */ u8 pad68[0x20];
} FlightCtrlCfg;
typedef struct {
    /* 0x000 */ u8 pad000[0x2C];
    /* 0x02C */ FlightCtrlCfg ctrl[2];
    /* 0x13C */ u8 pad13C[0x74];
                F5_PTR_CELL(FlightCraftObj) players[2];
} FlightCraftMgr;
typedef struct {
    u16 btns;
    s8 stick_x;
    s8 stick_y;
    u8 status;
    u8 pad5;
} BfPadSlotRec;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) part_table;
} TurretModelNode;
typedef struct {
    /* 0x000 */ u8 pad0[0x24];
    /* 0x024 */ f32 velX;
    /* 0x028 */ f32 velY;
    /* 0x02C */ f32 velZ;
                F5_PTR_CELL(TurretModelNode) model_node;
    /* 0x034 */ u8 pad34[0x48];
    /* 0x07C */ f32 speed2;
    /* 0x080 */ u8 pad80[0xB8];
    /* 0x138 */ s32 padIdx;
    /* 0x13C */ f32 fireTimer;
    /* 0x140 */ u8 pad140[0x8];
    /* 0x148 */ s32 secondary_ammo;
    /* 0x14C */ u8 pad14C[0x1B4];
    /* 0x300 */ f32 turretPitch;
    /* 0x304 */ f32 turretYaw;
    /* 0x308 */ u8 pad308[0x4];
    /* 0x30C */ u32 partsA[4];
    /* 0x31C */ u32 partsB[4];
    /* 0x32C */ s32 gunboat_mode;
    /* 0x330 */ u8 pad330[0x10];
    /* 0x340 */ f32 autoaim_lock_timer;
    /* 0x344 */ u8 pad344[0x88];
    /* 0x3CC */ f32 recoilTimer;
    /* 0x3D0 */ f32 recoilScale;
} TurretCraftState;
typedef struct {
    /* 0x000 */ u8 pad0[0x6C];
                F5_PTR_CELL(TurretCraftState) ship;
    /* 0x070 */ u8 pad70[0x60];
    /* 0x0D0 */ f32 turret_yaw_speed;
    /* 0x0D4 */ f32 turret_yaw_min;
    /* 0x0D8 */ f32 turret_yaw_max;
    /* 0x0DC */ f32 turret_pitch_speed;
    /* 0x0E0 */ f32 turret_pitch_min;
    /* 0x0E4 */ f32 turret_pitch_max;
    /* 0x0E8 */ u8 padE8[0x30];
    /* 0x118 */ s32 type;
    /* 0x11C */ u8 pad11C[4];
    /* 0x120 */ u32 flags;
} TurretCraftObj;
typedef struct {
    /* 0x00 */ u32 fireMask;
    /* 0x04 */ u32 secondary_fire_mask;
    /* 0x08 */ u32 rollAxisType;
    /* 0x0C */ u32 rollNegMask;
    /* 0x10 */ u32 rollPosMask;
    /* 0x14 */ f32 rollBtnScale;
    /* 0x18 */ u32 pitchAxisType;
    /* 0x1C */ u32 pitchPosMask;
    /* 0x20 */ u32 pitchNegMask;
    /* 0x24 */ f32 pitchBtnScale;
    /* 0x28 */ u32 accel_mask;
    /* 0x2C */ u32 brakeMask1;
    /* 0x30 */ u32 brakeMask2;
    /* 0x34 */ u32 lock_mask;
    /* 0x38 */ u32 camToggleMask;
    /* 0x3C */ u32 camMode6Mask;
    /* 0x40 */ u32 camMode5Mask;
    /* 0x44 */ u32 camMode1Mask;
    /* 0x48 */ u8 pad48[0x1C];
    /* 0x64 */ u32 brakeStickEnable;
    /* 0x68 */ u8 pad68[0x20];
} TurretCtrlCfg;
typedef struct {
    f32 fireRateScale;
    u8 pad4[0x2C];
} TurretWeaponSlot;
typedef struct {
    /* 0x000 */ u8 pad0[0x2C];
    /* 0x02C */ TurretCtrlCfg ctrl[2];
    /* 0x13C */ u8 pad13C[0x8];
    /* 0x144 */ u16 upgrade_flags;
    /* 0x146 */ u8 pad146[0x26];
    /* 0x16C */ TurretWeaponSlot weapons[1];
    /* 0x19C */ u8 pad19C[0x14];
                F5_PTR_CELL(TurretCraftObj) players[2];
} TurretCraftMgr;
typedef struct {
    u16 btns;
    s8 stick_x;
    s8 stick_y;
    u8 status;
    u8 pad5;
} TurretPadSlotRec;
struct AutoaimCraftObj_s;
struct AutoaimCraftState_s;
struct PrimaryFireCraftObj_s;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} AutoaimVec3f;
typedef struct {
    u32 w[9];
    AutoaimVec3f vel;
} AutoaimXform;
typedef struct {
    u8 pad0[0x40];
} AutoaimMtx40;
typedef struct {
    u32 w[4];
} AutoaimTargetTypes;
typedef struct {
    u8 pad0[0xE];
    u16 actor_id;
} AutoaimModelNode;
typedef struct AutoaimCraftState_s {
    AutoaimXform xf;
    F5_PTR_CELL(AutoaimModelNode) model_node;
    u8 pad34[0x110];
    u8 shot_cnt;
    u8 pad145[0x1BB];
    f32 turret_pitch;
    f32 turret_yaw;
    u8 hardpoints[0x28];
    s32 target_id;
    u8 target_pos[0x10];
} AutoaimCraftState;
typedef struct AutoaimCraftObj_s {
    u8 pad0[0x6C];
    F5_PTR_CELL(AutoaimCraftState) sub;
    u8 pad70[0xA8];
    s32 type;
    u8 pad11C[0x4];
    u32 flags;
} AutoaimCraftObj;
typedef struct {
    f32 m[3][3];
    AutoaimVec3f vel;
} PrimaryFirePose;
typedef struct {
    f32 m[3][3];
} PrimaryFireRot3x3;
typedef struct {
    f32 xy;
    f32 z;
    f32 speed;
} CraftLaserCfg;
typedef struct {
    f32 dmg_scale;
    u8 pad04[0x2C];
} PrimaryWeaponSlot;
typedef struct {
    u8 pad0[0x144];
    u16 flags144;
    u16 pad146;
    PrimaryWeaponSlot entries[8];
} PrimaryFireMgr;
typedef struct {
    PrimaryFirePose mtx;    /* 0x000 */
    F5_PTR_CELL(void) model;         /* 0x030 */
    u8 pad034[0x104];
    s32 idx138;          /* 0x138 */
    u8 pad13C[8];
    u8 shot_cnt;         /* 0x144 */
    u8 pad145[0x1BB];
    f32 pitch;           /* 0x300 */
    u8 pad304[4];
    u8 hardpoints[0x24]; /* 0x308 */
    s32 gunboat_mode;          /* 0x32C */
    s32 target_id;       /* 0x330 */
    AutoaimVec3f target_pos;    /* 0x334 */
    u8 pad340[0x8C];
    f32 recoil_timer;          /* 0x3CC */
    f32 recoil_scale;          /* 0x3D0 */
} PrimaryFireState;
typedef struct PrimaryFireCraftObj_s {
    u8 pad0[0x6C];
    F5_PTR_CELL(PrimaryFireState) sub;  /* 0x6C */
    u8 pad70[0xA8];
    s32 type;            /* 0x118 */
    u8 pad11C[4];
    u32 flags;           /* 0x120 */
} PrimaryFireCraftObj;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} SecondaryFirePose;
typedef struct {
    SecondaryFirePose p;
    u8 pad[0x10];
} PaddedPose;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} PaddedVec3;
typedef struct {
    u8 data[0x40];
} SecondaryMtxBuf;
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
    /* 0x000 */ SecondaryFirePose pose;
    /* 0x030 */ u32 model_node;
    /* 0x034 */ u8 pad34[0x111];
    /* 0x145 */ u8 barrelIdx;
    /* 0x146 */ u8 pad146[2];
    /* 0x148 */ s32 ammo;
    /* 0x14C */ u8 pad14C[0x1B4];
    /* 0x300 */ f32 pitch;
    /* 0x304 */ u8 pad304[4];
    /* 0x308 */ u8 bones[0x24];
    /* 0x32C */ s32 gunboat_mode;
    /* 0x330 */ s32 targetId;
    /* 0x334 */ Vec3f targetPos;
    /* 0x340 */ u8 pad340[0x8C];
    /* 0x3CC */ f32 recoil_timer;
    /* 0x3D0 */ f32 recoil_scale;
    /* 0x3D4 */ u8 pad3D4[0x14];
    /* 0x3E8 */ RecoilSlot recoil[5];
} SecondaryFireState;
typedef struct {
    /* 0x000 */ u8 pad0[0x6C];
                F5_PTR_CELL(SecondaryFireState) ship;
    /* 0x070 */ u8 pad70[0xA0];
    /* 0x110 */ s32 secondary_weapon_type;
    /* 0x114 */ u8 pad114[4];
    /* 0x118 */ s32 craft_type;
    /* 0x11C */ u8 pad11C[4];
    /* 0x120 */ u32 flags;
} SecondaryFireCraftObj;
typedef struct {
    u32 fire_mask;
    u32 mask;
} SecondaryBtnCfg;
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Vec3u;
typedef struct {
    u8 pad0[0x6C];
    s32 invert_pitch;
    f32 deadzone_x;
    f32 deadzone_y;
    u8 pad78[8];
    f32 sens_x;
    f32 sens_y;
} CtrlQueryCfg;
typedef struct {
    f32 x, y, z;
} HardpointVec3f;
typedef struct {
    f32 m[3][4];
} Mtx34;
typedef struct {
    HardpointVec3f pos;
    HardpointVec3f fwd;
    HardpointVec3f up;
    HardpointVec3f vel;
} HardpointXform;
typedef struct {
    HardpointXform xform;
    u32 model_node;
    u8 pad34[0x2CC];
    f32 turret_pitch;
    u8 pad304[4];
    u8 hardpoints[8];
} HardpointCraftState;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(HardpointCraftState) sub;
    u8 pad70[0xB0];
    s32 flags;
} HardpointCraftObj;
typedef struct {
    f32 m[3][4];
} Mat3x4;
typedef struct {
    u8 pad0[4];
    Mat3x4 mat;
} PartResetDst;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(PartResetDst) dst;
} PartResetTarget;
typedef struct {
    u8 pad0[0x14];
    Mat3x4 mat;
} PartResetSrc;
typedef struct {
    u8 pad0[0x44];
    s32 flags;
    f32 x, y, z;
} PartRotOwner;
typedef struct {
    u8 pad0[4];
    Mtx34 mtx;
} PartRotNode;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(PartRotNode) sub;
} PartRotHolder;
typedef struct {
    f32 x, y, z, w;
} Quat;
typedef struct {
    u8 pad0[0x44];
    s32 flags;
    f32 x, y, z;
} PartSlerpOwner;
typedef struct {
    u8 pad0[4];
    Mtx34 mtx;
} PartSlerpNode;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(PartSlerpNode) sub;
} PartSlerpHolder;
typedef struct {
    f32 x, y, z;
} PartTransVec3f;
typedef struct {
    PartTransVec3f right;
    PartTransVec3f up;
    PartTransVec3f fwd;
    PartTransVec3f pos;
} PartTransXform;
typedef struct {
    u8 pad0[4];
    PartTransXform mtx;
} PartTransNode;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(PartTransNode) sub;
} PartTransHolder;

extern CtrlPresetMap k_ctrl_preset_mappings[];
extern u8 g_game_ctx[];
extern BfPadSlotRec g_pad_slots[];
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
extern SecondaryBtnCfg g_player_ctrl_cfg;
extern u8 k_craft_secondary_hardpoints[];

extern f32 float_fmod_wrap(f32, f32);
extern void camera_cycle_player_view(u32);
extern void camera_switch_player_mode(u32, s32);
extern void camera_exit_turret_mode(s32);
extern void camera_enter_turret_mode(s32, s32);
extern f32 __cosf(f32);
extern s32 sound_play_3d_weapon_sfx(PrimaryFirePose *, s32);
extern s32 weapon_fire_projectile(s32, s32, PrimaryFirePose *, AutoaimVec3f *, s32, f32, f32);
extern s32 weapon_find_autoaim_target(u16, AutoaimXform *, void *, s32, f32, f32, f32, AutoaimTargetTypes *, u8);
extern f32 vec3_normalize(Vec3f *);
extern s32 actor_send_msg(s32, s32, void *);
extern s32 hud_target_update(s32, f32, void *, u8, void *);
extern s32 hud_target_fire(u8, s32, SecondaryFireState *, void *, s32, s32);
extern void *memcpy(void *, const void *, u32);
extern void matrix_identity_init(Mtx34 *);
extern void sincos_rotate_buffer_scaled(Mtx34 *, f32);
extern void rot_matrix_angle_neg_call(Mtx34 *, f32);
extern void rot_matrix_angle_scaled_call(Mtx34 *, f32);
extern void mtx34_mul(Mtx34 *, Mtx34 *, Mtx34 *);
extern void quat_to_matrix_convert(Quat *, Mtx34 *);
extern void quat_slerp_step(Quat *, Quat *, f32, Quat *);
extern void matrix_to_quat(Mtx34 *, Quat *);
void craft_update_autoaim_target(AutoaimCraftObj *ship, AutoaimCraftState *craft);
void craft_fire_primary_weapon(PrimaryFireCraftObj *ship);
void craft_update_secondary_weapon(SecondaryFireCraftObj *craft, f32 dt);
f32 ctrl_cfg_get_invert_pitch(CtrlQueryCfg *cfg, void *pad);
f32 ctrl_cfg_get_deadzone_x(CtrlQueryCfg *cfg);
f32 ctrl_cfg_get_deadzone_y(CtrlQueryCfg *cfg);
f32 ctrl_cfg_get_sens_x(CtrlQueryCfg *cfg);
f32 ctrl_cfg_get_sens_y(CtrlQueryCfg *cfg);
void craft_part_reset_matrix(PartResetTarget *target, PartResetSrc *src);
void craft_part_rotate_axis(PartRotOwner *owner, PartRotHolder *holder, f32 angle_deg, u32 axis);
void craft_part_translate_axis(s32 unused_owner, PartTransHolder *holder, f32 dist, u8 axis, s32 use_local);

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

static inline void get_bone_xform(CraftAimObj *craft_obj, CraftAimXform *out, u8 bone_idx) {

    CraftAimState *craft = F5_PTR_GET(craft_obj->craft, CraftAimState);
    s32 bone = bone_idx;

    if (bone == INVALID_IDX_U8) {
        *out = craft->xform;
    } else {
        hob_inst_get_hardpoint_indexed(F5_PTR_GET(craft->node, void), 0, 0, &bone, out, 0, 0);
        out->vel = craft->xform.vel;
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

void craft_get_aim_hardpoint_xform(CraftAimObj *craft_obj, CraftAimXform *out_xform) {

    if (craft_obj->type == CRAFT_GIAN_SPEEDER || craft_obj->type == CRAFT_AAT_TANK || craft_obj->type == CRAFT_TF_GUNBOAT || craft_obj->type == CRAFT_FLASH_SPEEDER || craft_obj->type == CRAFT_SWAMP_SPEEDER) {
        if (craft_obj->type == CRAFT_AAT_TANK || (craft_obj->type == CRAFT_TF_GUNBOAT && hud_target_weapon_select(0) == 0) || craft_obj->type == CRAFT_FLASH_SPEEDER) {
            if (craft_obj->type == CRAFT_TF_GUNBOAT) {
                get_bone_xform(craft_obj, out_xform, F5_PTR_GET(craft_obj->craft, CraftAimState)->turret_hp_gunboat);
            } else {
                get_bone_xform(craft_obj, out_xform, F5_PTR_GET(craft_obj->craft, CraftAimState)->turret_hp_main);
            }
        } else {
            get_bone_xform(craft_obj, out_xform, F5_PTR_GET(craft_obj->craft, CraftAimState)->turret_hp_alt);
        }
        if (craft_obj->type != CRAFT_AAT_TANK && craft_obj->type != CRAFT_TF_GUNBOAT) {
            out_xform->pos = F5_PTR_GET(craft_obj->craft, CraftAimState)->xform.pos;
        }
    } else {
        *out_xform = F5_PTR_GET(craft_obj->craft, CraftAimState)->xform;
    }
}

void ctrl_cfg_init_preset_0(CtrlPresetCfgA *cfg) {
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

void ctrl_cfg_init_preset_1(CtrlPresetCfgB *cfg) {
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

void ctrl_cfg_init_preset_2(CtrlPresetCfgC *cfg) {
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

void ctrl_cfg_init_preset_3(CtrlPresetCfg *cfg) {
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

void ctrl_cfg_init_preset_4(CtrlPresetCfg *cfg) {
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

void ctrl_cfg_init_preset_5(CtrlPresetCfg *cfg) {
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

void ctrl_cfg_init_preset_6(CtrlPresetCfg *cfg) {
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

void ctrl_cfg_init_preset_7(CtrlPresetCfg *cfg) {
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

void ctrl_cfg_init_default(CtrlPresetCfg *cfg) {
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

void ctrl_cfg_load_preset(CtrlLoadCfg *cfg, s32 preset_idx) {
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

void ctrl_cfg_apply_for_craft(CtrlApplyCfg *cfg, s32 preset_idx) {

    ctrl_cfg_load_preset(cfg, preset_idx);
    if (F5_PTR_GET(((CtrlApplyMgr *)g_player_craft_mgr)->sub, CtrlApplyCraftObj) != NULL) {
        F5_PTR_GET(((CtrlApplyMgr *)g_player_craft_mgr)->sub, CtrlApplyCraftObj)->flags |= CRAFT_FLAG_TURRET_AUTO_CENTER;
        if (F5_PTR_GET(((CtrlApplyMgr *)g_player_craft_mgr)->sub, CtrlApplyCraftObj)->flags & CRAFT_FLAG_STICK_THROTTLE) {
            cfg->stick_throttle = F5_PAD_AXIS_Y;
        } else {
            cfg->stick_throttle = 0;
        }
        if (F5_PTR_GET(((CtrlApplyMgr *)g_player_craft_mgr)->sub, CtrlApplyCraftObj)->flags & CRAFT_FLAG_DRIFT_GRIP) {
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
static __inline__ FlightCraftObj *get_player(FlightCraftMgr *w, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(w->players[idx], FlightCraftObj);
}

static __inline__ FlightCraftObj *get_player_arr(F5_PTR_CELL(FlightCraftObj) *players, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(players[idx], FlightCraftObj);
}

static __inline__ f32 fmax_lt(f32 a, f32 b) {
    if (a < b) {
        return b;
    }
    return a;
}

static __inline__ s32 has_flag(FlightCraftObj *p, u32 mask) {
    return (p->flags & mask) == mask;
}

static __inline__ void vec3_add(Vec3f *dst, Vec3f *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static __inline__ f32 read_accel(FlightCtrlCfg *cfg, BfPadSlotRec *pad) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 accel = 0.0f;
        if (cfg->accelMask != 0 && (pad->btns & cfg->accelMask)) {
            accel = 1.0f;
        }
        if (cfg->stickThrottle != 0) {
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

static __inline__ f32 read_brake(BfPadSlotRec *pad, FlightCtrlCfg *cfg) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 brake = 0.0f;
        if (cfg->brakeMask1 != 0 && (pad->btns & cfg->brakeMask1)) {
            brake = 1.0f;
        }
        if (brake == 0.0f && cfg->brakeMask2 != 0) {
            f32 t = 0.0f;
            if (pad->btns & cfg->brakeMask2) {
                t = 1.0f;
            }
            brake += t;
        }
        if (cfg->stickThrottle != 0) {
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

static __inline__ f32 read_lock(FlightCtrlCfg *cfg, BfPadSlotRec *pad) {
    if (g_game_ctx[0x10] == 0 && pad->status == 1 && cfg->lockMask != 0) {
        f32 lock_on = 0.0f;
        if (pad->btns & cfg->lockMask) {
            lock_on = 1.0f;
        }
        return lock_on;
    }
    return 0.0f;
}

static __inline__ s32 check_brake_stop(F5_PTR_CELL(FlightCraftObj) *players, u32 idx) {

    FlightCraftState *s = F5_PTR_GET(get_player_arr(players, idx)->ship, FlightCraftState);
    f32 horiz = sqrtf(s->vel.x * s->vel.x + s->vel.z * s->vel.z);

    if ((s->speed2 < 0.1f) ||
        (read_brake(&g_pad_slots[s->pad_idx], &((FlightCraftMgr *)g_player_craft_mgr)->ctrl[s->pad_idx]) != 0.0f && horiz <= 1.0f)) {
        return 1;
    }
    return 0;
}

static __inline__ s32 is_steering_blocked(u32 idx) {

    if (has_flag(get_player(((FlightCraftMgr *)g_player_craft_mgr), idx), CRAFT_FLAG_AUTOPILOT)) {
        return 0;
    }
    {
        FlightCraftMgr *w = ((FlightCraftMgr *)g_player_craft_mgr);
        F5_PTR_CELL(FlightCraftObj) *players = w->players;
        switch (F5_PTR_GET(players[0], FlightCraftObj)->type) {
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

static __inline__ f32 read_pitch(FlightCtrlCfg *cfg, BfPadSlotRec *pad) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 axis_val = 0.0f;
        if (cfg->pitchPosMask != 0 && (pad->btns & cfg->pitchPosMask)) {
            axis_val += cfg->pitchBtnScale;
        }
        if (cfg->pitchNegMask != 0 && (pad->btns & cfg->pitchNegMask)) {
            axis_val -= cfg->pitchBtnScale;
        }
        if (cfg->pitchAxis != 0) {
            if (cfg->pitchAxis == F5_PAD_AXIS_X) {
                s8 raw = pad->stick_x;
                f32 dz = ctrl_cfg_get_deadzone_x(cfg) * 128.0f;
                f32 s;
                STICK_NORM(raw, dz, s);
                if (s != 0.0f) {
                    s *= fabsf(s);
                    axis_val += s * ctrl_cfg_get_sens_x(cfg);
                }
            } else if (cfg->pitchAxis == F5_PAD_AXIS_Y) {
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

static __inline__ f32 read_roll(FlightCtrlCfg *cfg, BfPadSlotRec *pad) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 axis_val = 0.0f;
        if (cfg->rollNegMask != 0 && (pad->btns & cfg->rollNegMask)) {
            axis_val -= cfg->rollBtnScale;
        }
        if (cfg->rollPosMask != 0 && (pad->btns & cfg->rollPosMask)) {
            axis_val += cfg->rollBtnScale;
        }
        if (cfg->rollAxis != 0) {
            if (cfg->rollAxis == F5_PAD_AXIS_X) {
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
            } else if (cfg->rollAxis == F5_PAD_AXIS_Y) {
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

static __inline__ f32 read_roll_mod(FlightCtrlCfg *cfg, BfPadSlotRec *pad) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else if (cfg->rollModMask != 0) {
        f32 mod_val = 0.0f;
        if (pad->btns & cfg->rollModMask) {
            mod_val = 1.0f;
        }
        return mod_val;
    } else {
        return 0.0f;
    }
}

static __inline__ s32 is_zero_speed(FlightCraftState *ship) {
    return (ship->speed == 0.0f) ? 1 : 0;
}

static __inline__ f32 get_roll_mod_scale(FlightCtrlCfg *cfg) {
    f32 ret = 1.0f;
    if (cfg->rollModMask != 0) {
        ret = cfg->rollModScale;
    }
    return ret;
}

static __inline__ f32 read_boost(FlightCtrlCfg *cfg, BfPadSlotRec *pad) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 boost_val = 0.0f;
        if (cfg->boostMask != 0 && (pad->btns & cfg->boostMask)) {
            boost_val = 1.0f;
        }
        if (cfg->stickThrottle != 0) {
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

static __inline__ f32 get_boost_scale(FlightCtrlCfg *cfg) {
    f32 ret = 1.0f;
    if (cfg->boostMask != 0) {
        ret = cfg->boostScale;
    }
    return ret;
}

static __inline__ f32 read_hold(FlightCtrlCfg *cfg, BfPadSlotRec *pad) {
    f32 hold_val = 0.0f;
    if (cfg->holdMask != 0 && (pad->btns & cfg->holdMask)) {
        hold_val = 1.0f;
    }
    return hold_val;
}

void craft_read_flight_controls(FlightCraftMgr *mgr, u32 idx) {
    FlightCraftObj *player;
    FlightCraftState *ship;

    u32 pad_off = idx * sizeof(BfPadSlotRec);
    if (((BfPadSlotRec *)(pad_off + (u8 *)g_pad_slots))->status != 1) {
        return;
    }
    player = F5_PTR_GET(mgr->players[idx], FlightCraftObj);
    ship = F5_PTR_GET(player->ship, FlightCraftState);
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

            if ((has_flag(player, CRAFT_FLAG_NO_HOVER_BOB) && fabsf(fabsf(ship->roll_rate) - 90.0f) <= player->yaw_stick_gain) ||
                read_roll_mod(&mgr->ctrl[idx], &g_pad_slots[idx]) != 0.0f) {
                player->rot_rate_scale.y = 0.0f;
                if (read_roll_mod(&mgr->ctrl[idx], &g_pad_slots[idx]) != 0.0f) {
                    player->rot_rate_scale.z *= get_roll_mod_scale(&mgr->ctrl[idx]);
                }
            }

            if (ship->up_y >= 0.0f &&
                ((ship->yaw_rate > 0.0f && roll < 0.0f) || (ship->yaw_rate < 0.0f && roll > 0.0f))) {
                player->rot_rate_scale.y *= player->yaw_damping;
                player->rot_rate_scale.z *= player->yaw_max_rate * (fabsf(ship->yaw_rate) / player->pitch_stick_gain) + player->yaw_max_rate;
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
                if (fabsf(ship->fwd_y) > 0.8f && ship->up_y > 0.0f) {
                    f32 t = ((0.8f - fabsf(ship->up_y)) / 0.8f) * player->pitch_damping;
                    f32 m = fmax_lt(player->pitch_damping, t);
                    player->rot_rate_scale.x *= m + 1.0f;
                } else if (ship->up_y <= 0.0f) {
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

static __inline__ s32 turret_has_flag(TurretCraftObj *p, u32 mask) {
    return (p->flags & mask) == mask;
}

static __inline__ TurretCraftObj *get_turret_player(TurretCraftMgr *w, u32 idx) {
    if (idx >= 2) {
        return NULL;
    }
    return F5_PTR_GET(w->players[idx], TurretCraftObj);
}

static __inline__ TurretCraftObj *get_turret_player_arr(F5_PTR_CELL(TurretCraftObj) *players, u32 idx) {
    if (idx >= 2) {
        return NULL;
    }
    return F5_PTR_GET(players[idx], TurretCraftObj);
}

static __inline__ f32 read_pitch_axis(TurretCtrlCfg *cfg, TurretPadSlotRec *pad) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 axis_val = 0.0f;
        if (cfg->pitchPosMask != 0 && (pad->btns & cfg->pitchPosMask)) {
            axis_val += cfg->pitchBtnScale;
        }
        if (cfg->pitchNegMask != 0 && (pad->btns & cfg->pitchNegMask)) {
            axis_val -= cfg->pitchBtnScale;
        }
        if (cfg->pitchAxisType != 0) {
            if (cfg->pitchAxisType == F5_PAD_AXIS_X) {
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
            } else if (cfg->pitchAxisType == F5_PAD_AXIS_Y) {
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

static __inline__ f32 read_roll_axis(TurretCtrlCfg *cfg, TurretPadSlotRec *pad) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 axis_val = 0.0f;
        if (cfg->rollNegMask != 0 && (pad->btns & cfg->rollNegMask)) {
            axis_val -= cfg->rollBtnScale;
        }
        if (cfg->rollPosMask != 0 && (pad->btns & cfg->rollPosMask)) {
            axis_val += cfg->rollBtnScale;
        }
        if (cfg->rollAxisType != 0) {
            if (cfg->rollAxisType == F5_PAD_AXIS_X) {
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
            } else if (cfg->rollAxisType == F5_PAD_AXIS_Y) {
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

static __inline__ f32 read_turret_brake(TurretPadSlotRec *pad, TurretCtrlCfg *cfg) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 brake_val = 0.0f;
        if (cfg->brakeMask1 != 0 && (pad->btns & cfg->brakeMask1)) {
            brake_val = 1.0f;
        }
        if (brake_val == 0.0f && cfg->brakeMask2 != 0) {
            f32 b2 = 0.0f;
            if (pad->btns & cfg->brakeMask2) {
                b2 = 1.0f;
            }
            brake_val += b2;
        }
        if (cfg->brakeStickEnable != 0) {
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

static __inline__ s32 is_stopped_with_brake(F5_PTR_CELL(TurretCraftObj) *players, u32 idx) {

    TurretCraftState *s = F5_PTR_GET(get_turret_player_arr(players, idx)->ship, TurretCraftState);
    f32 spd = sqrtf(s->velX * s->velX + s->velZ * s->velZ);
    if ((s->speed2 < 0.1f) || (read_turret_brake(&((TurretPadSlotRec *)g_pad_slots)[s->padIdx], &((TurretCraftMgr *)((FlightCraftMgr *)g_player_craft_mgr))->ctrl[s->padIdx]) != 0.0f && spd <= 1.0f)) {
        return 1;
    }
    return 0;
}

static __inline__ s32 is_turret_mode(u32 idx) {

    if (turret_has_flag(get_turret_player((TurretCraftMgr *)((FlightCraftMgr *)g_player_craft_mgr), idx), CRAFT_FLAG_AUTOPILOT)) {
        return 0;
    }
    {
        TurretCraftMgr *w = (TurretCraftMgr *)((FlightCraftMgr *)g_player_craft_mgr);
        F5_PTR_CELL(TurretCraftObj) *players = w->players;
        switch (F5_PTR_GET(players[0], TurretCraftObj)->type) {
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

static __inline__ f32 read_fire_btn(TurretCtrlCfg *cfg, TurretPadSlotRec *pad) {
    if (g_game_ctx[0x10] == 0) {
        f32 ret = 0.0f;
        if (pad->status == 1 && cfg->fireMask != 0 && (pad->btns & cfg->fireMask)) {
            ret = 1.0f;
        }
        return ret;
    }
    return 0.0f;
}

static __inline__ f32 read_cam_toggle(TurretCtrlCfg *cfg, TurretPadSlotRec *pad) {
    if (g_game_ctx[0x10] == 0 && pad->status == 1 && cfg->camToggleMask != 0) {
        f32 ret = 0.0f;
        if (pad->btns & cfg->camToggleMask) {
            ret = 1.0f;
        }
        return ret;
    }
    return 0.0f;
}

static __inline__ f32 read_cam6(TurretCtrlCfg *cfg, TurretPadSlotRec *pad) {
    if (g_game_ctx[0x10] == 0) {
        f32 ret = 0.0f;
        if (pad->status == 1 && cfg->camMode6Mask != 0 && (pad->btns & cfg->camMode6Mask)) {
            ret = 1.0f;
        }
        return ret;
    }
    return 0.0f;
}

static __inline__ f32 read_cam5(TurretCtrlCfg *cfg, TurretPadSlotRec *pad) {
    if (g_game_ctx[0x10] == 0) {
        f32 ret = 0.0f;
        if (pad->status == 1 && cfg->camMode5Mask != 0 && (pad->btns & cfg->camMode5Mask)) {
            ret = 1.0f;
        }
        return ret;
    }
    return 0.0f;
}

static __inline__ f32 read_cam1(TurretCtrlCfg *cfg, TurretPadSlotRec *pad) {
    f32 ret = 0.0f;
    if (g_game_ctx[0x10] == 0 && pad->status == 1 && cfg->camMode1Mask != 0) {
        f32 pressed = 0.0f;
        if (pad->btns & cfg->camMode1Mask) {
            pressed = 1.0f;
        }
        ret = pressed;
    }
    return ret;
}

static __inline__ void apply_turret_pitch(TurretCraftObj *player, TurretCraftState *ship, f32 pitch) {
    if (player->type == CRAFT_GIAN_SPEEDER) {
        craft_part_rotate_axis(ship->partsA[0], ship->partsB[0], pitch, AXIS_X);
        craft_part_rotate_axis(ship->partsA[1], ship->partsB[1], pitch, AXIS_X);
        craft_part_rotate_axis(ship->partsA[2], ship->partsB[2], pitch, AXIS_X);
    } else if (player->type == CRAFT_AAT_TANK) {
        craft_part_rotate_axis(ship->partsA[0], ship->partsB[0], pitch, AXIS_X);
        craft_part_rotate_axis(ship->partsA[1], ship->partsB[1], pitch, AXIS_X);
    } else {
        craft_part_rotate_axis(ship->partsA[0], ship->partsB[0], pitch, AXIS_X);
        if (player->type == CRAFT_TF_GUNBOAT) {
            craft_part_rotate_axis(ship->partsA[2], ship->partsB[2], pitch, AXIS_X);
        }
    }
}

void craft_update_turrets_weapons_cam(TurretCraftMgr *mgr, u32 idx, f32 dt) {
    u32 pad_off = idx * sizeof(TurretPadSlotRec);

    if (((TurretPadSlotRec *)(pad_off + (u8 *)((TurretPadSlotRec *)g_pad_slots)))->status == 1) {
        TurretCraftObj *player = F5_PTR_GET(mgr->players[idx], TurretCraftObj);
        if (!turret_has_flag(player, CRAFT_FLAG_DEAD) && !turret_has_flag(player, CRAFT_FLAG_DYING)) {
            TurretCraftState *ship = F5_PTR_GET(player->ship, TurretCraftState);
            s32 ptype;

            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(ship->model_node, TurretModelNode)->part_table, u8) + 4, ship, ship->autoaim_lock_timer);
            ptype = player->type;
            if (ptype == CRAFT_GIAN_SPEEDER || ptype == CRAFT_AAT_TANK || ptype == CRAFT_TF_GUNBOAT || ptype == CRAFT_FLASH_SPEEDER || ptype == CRAFT_SWAMP_SPEEDER) {
                u32 i;
                f32 pitchIn;
                f32 tmpVal;

                for (i = 0; i < 4; i++) {
                    if (ship->partsB[i] != 0) {
                        craft_part_reset_matrix(ship->partsB[i], ship->partsA[i]);
                    }
                }
                pitchIn = read_pitch_axis(&mgr->ctrl[idx], &((TurretPadSlotRec *)g_pad_slots)[idx]);
                if (is_turret_mode(idx) || pitchIn != 0.0f) {
                    f32 target;
                    f32 diff;
                    if (pitchIn > 0.0f) {
                        target = pitchIn * player->turret_yaw_speed;
                    } else {
                        target = -pitchIn * player->turret_yaw_min;
                    }
                    diff = target - ship->turretPitch;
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
                            f32 next = ship->turretPitch + diff;
                            if (next > player->turret_yaw_speed) {
                                ship->turretPitch = player->turret_yaw_speed;
                            } else if (next < player->turret_yaw_min) {
                                ship->turretPitch = player->turret_yaw_min;
                            } else {
                                ship->turretPitch = next;
                            }
                        }
                    }
                    diff = ship->turretPitch;
                    apply_turret_pitch(player, ship, diff);
                } else {
                    if ((player->flags & CRAFT_FLAG_TURRET_AUTO_CENTER) && ship->turretPitch != 0.0f) {
                        f32 delta;
                        f32 next;
                        if (ship->turretPitch > 0.0f) {
                            delta = -player->turret_yaw_max * dt;
                        } else {
                            delta = player->turret_yaw_max * dt;
                        }
                        if (fabsf(delta) > fabsf(ship->turretPitch)) {
                            delta = -ship->turretPitch;
                        }
                        next = ship->turretPitch + delta;
                        ship->turretPitch = next;
                        if (!(fabsf(next) < 0.0001f)) {
                            apply_turret_pitch(player, ship, next);
                        }
                    }
                }
                if (ship->recoilTimer > 0.0f) {
                    f32 off = ship->recoilTimer;
                    off /= 0.3f;
                    off *= off;
                    off *= ship->recoilScale;
                    switch (player->type) {
                        case CRAFT_FLASH_SPEEDER:
                            craft_part_translate_axis(ship->partsA[0], ship->partsB[0], -off, AXIS_Z, 1);
                            break;
                        case CRAFT_AAT_TANK:
                            craft_part_translate_axis(ship->partsA[0], ship->partsB[0], off, AXIS_Y, 1);
                            break;
                    }
                }
            }

            if (player->type == CRAFT_AAT_TANK || player->type == CRAFT_TF_GUNBOAT) {
                f32 rollIn = read_roll_axis(&mgr->ctrl[idx], &((TurretPadSlotRec *)g_pad_slots)[idx]);
                if (is_turret_mode(idx)) {
                    camera_enter_turret_mode(ship->padIdx, ship->gunboat_mode);
                    if (rollIn != 0.0f) {
                        f32 cur = ship->turretYaw;
                        f32 diff = ((rollIn * player->turret_pitch_min * dt) + cur) - cur;
                        if (fabsf(diff) > 0.1f) {
                            f32 next = cur + diff;
                            if (next < player->turret_pitch_speed && next > -player->turret_pitch_speed) {
                                ship->turretYaw = next;
                            }
                        }
                    }
                } else {
                    camera_exit_turret_mode(ship->padIdx);
                    if (ship->turretYaw != 0.0f) {
                        f32 delta;
                        if (ship->turretYaw > 0.0f) {
                            delta = 2.0f * (-player->turret_pitch_min * dt);
                        } else {
                            delta = 2.0f * (player->turret_pitch_min * dt);
                        }
                        if (fabsf(delta) > fabsf(ship->turretYaw)) {
                            delta = -ship->turretYaw;
                        }
                        ship->turretYaw += delta;
                    }
                }
                {
                    f32 yaw = float_fmod_wrap(ship->turretYaw + 180.0f, 360.0f);
                    if (yaw < 0.0f) {
                        yaw += 180.0f;
                    } else {
                        yaw -= 180.0f;
                    }
                    ship->turretYaw = yaw;
                    craft_part_rotate_axis(ship->partsA[3], ship->partsB[3], yaw, AXIS_Y);
                }
            }

            craft_update_autoaim_target((struct AutoaimCraftObj_s *)player, (struct AutoaimCraftState_s *)ship);
            ship->fireTimer -= dt;
            if (ship->fireTimer <= 0.0f) {
                if (read_fire_btn(&mgr->ctrl[idx], &((TurretPadSlotRec *)g_pad_slots)[idx]) != 0.0f) {
                    s32 flags = mgr->upgrade_flags;
                    f32 mult;
                    if (((flags >> 9) & 1) == 0) {
                        mult = 1.0f;
                    } else {
                        mult = idx[mgr->weapons].fireRateScale;
                    }
                    ship->fireTimer = player->turret_pitch_max * mult;
                    craft_fire_primary_weapon((struct PrimaryFireCraftObj_s *)player);
                } else {
                    ship->fireTimer = 0.0f;
                }
            }

            craft_update_secondary_weapon(player, dt);
            if (ship->secondary_ammo < 0) {
                ship->secondary_ammo = 0;
            }

            if (read_cam_toggle(&mgr->ctrl[idx], &idx[(TurretPadSlotRec *)g_pad_slots]) != 0.0f) {
                if (g_cam_toggle_btn_held == 0) {
                    camera_cycle_player_view(idx);
                }
                g_cam_toggle_btn_held = 1;
            } else {
                g_cam_toggle_btn_held = 0;
                if (read_cam6(&mgr->ctrl[idx], &((TurretPadSlotRec *)g_pad_slots)[idx]) != 0.0f) {
                    camera_switch_player_mode(idx, CAM_MODE_COCKPIT_ALT);
                } else if (read_cam5(&mgr->ctrl[idx], &((TurretPadSlotRec *)g_pad_slots)[idx]) != 0.0f) {
                    camera_switch_player_mode(idx, CAM_MODE_COCKPIT);
                } else if (read_cam1(&mgr->ctrl[idx], &((TurretPadSlotRec *)g_pad_slots)[idx]) != 0.0f) {
                    camera_switch_player_mode(idx, CAM_MODE_CHASE);
                }
            }
        }
    }
}

static inline s32 call_find_autoaim_target(u16 sector_id, AutoaimXform *xf, void *out_pos, s32 locked_id, f32 range, f32 min_cos, f32 lead_dist, AutoaimTargetTypes *target_types, u8 vert_filter) {
    AutoaimTargetTypes blk = *target_types;
    return weapon_find_autoaim_target(sector_id, xf, out_pos, locked_id, range, min_cos, lead_dist, &blk, vert_filter);
}

static inline void get_weapon_xf(AutoaimCraftObj *ship, u8 idx, AutoaimXform *out) {

    AutoaimCraftState *sub = F5_PTR_GET(ship->sub, AutoaimCraftState);
    if (idx == INVALID_IDX_U8) {
        *out = sub->xf;
    } else {
        s32 node = sub->hardpoints[idx];
        if (node == INVALID_IDX_U8) {
            *out = sub->xf;
        } else {
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(sub->model_node, AutoaimModelNode), 0, 0, &node, out, 0, 0);
            out->vel = sub->xf.vel;
        }
    }
    if (ship->flags & CRAFT_FLAG_TURRET_PITCH_AIM) {
        AutoaimMtx40 mtx;
        AutoaimMtx40 pos;
        AutoaimVec3f rot;
        pose_to_mtx34_scaled(&mtx, out, 1.0f);
        mtx43_decompose_pos_euler(&mtx, &pos, &rot);
        rot.y = -sub->turret_pitch;
        mtx33_from_euler_deg(&mtx, rot.x, rot.y, rot.z);
        matrix_scatter_copy_orthonormalize(out, &mtx);
        basis_orthonormalize(out);
    }
}

void craft_update_autoaim_target(AutoaimCraftObj *ship, AutoaimCraftState *craft) {

    AutoaimXform xf;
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
        AutoaimXform *xfp = &xf;
        u16 id;
        u8 flg = 0;
        id = F5_PTR_GET(craft->model_node, AutoaimModelNode)->actor_id;
        if (ship->flags & CRAFT_FLAG_GROUND_HOVER) {
            flg = 3;
        }
        craft->target_id = call_find_autoaim_target(id, xfp, craft->target_pos, craft->target_id, range, cos_val, dist, &k_autoaim_target_types, flg);
    }
}

static inline void get_hardpoint(PrimaryFireCraftObj *ship, u8 slot, PrimaryFirePose *out) {

    PrimaryFireState *sub = F5_PTR_GET(ship->sub, PrimaryFireState);

    if (slot == INVALID_IDX_U8) {
        *out = sub->mtx;
    } else {
        s32 bone = sub->hardpoints[slot];
        if (bone == INVALID_IDX_U8) {
            *out = sub->mtx;
        } else {
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(sub->model, void), 0, 0, &bone, out, 0, 0);
            out->vel = sub->mtx.vel;
        }
    }

    if (ship->flags & CRAFT_FLAG_TURRET_PITCH_AIM) {
        PrimaryFireRot3x3 rot_mtx;
        AutoaimVec3f pos_tmp;
        AutoaimVec3f euler;
        pose_to_mtx34_scaled(&rot_mtx, out, 1.0f);
        mtx43_decompose_pos_euler(&rot_mtx, &pos_tmp, &euler);
        euler.y = -sub->pitch;
        mtx33_from_euler_deg(&rot_mtx, euler.x, euler.y, euler.z);
        matrix_scatter_copy_orthonormalize(out, &rot_mtx);
        basis_orthonormalize(out);
    }
}

static inline void get_hardpoint_alt(PrimaryFireCraftObj *ship, u8 shot_cnt, PrimaryFirePose *out) {

    u8 *tbl = &k_craft_primary_hardpoints[0][0];
    s32 idx = ship->type * 2;
    u8 slot;
    PrimaryFireState *sub;

    if (((shot_cnt ^ 1) & 1) != 0) {
        idx += 1;
    }
    slot = tbl[idx];
    sub = F5_PTR_GET(ship->sub, PrimaryFireState);

    if (slot == INVALID_IDX_U8) {
        *out = sub->mtx;
    } else {
        s32 bone = sub->hardpoints[slot];
        if (bone == INVALID_IDX_U8) {
            *out = sub->mtx;
        } else {
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(sub->model, void), 0, 0, &bone, out, 0, 0);
            out->vel = sub->mtx.vel;
        }
    }

    if (ship->flags & CRAFT_FLAG_TURRET_PITCH_AIM) {
        PrimaryFireRot3x3 rot_mtx;
        AutoaimVec3f pos_tmp;
        AutoaimVec3f euler;
        pose_to_mtx34_scaled(&rot_mtx, out, 1.0f);
        mtx43_decompose_pos_euler(&rot_mtx, &pos_tmp, &euler);
        euler.y = -sub->pitch;
        mtx33_from_euler_deg(&rot_mtx, euler.x, euler.y, euler.z);
        matrix_scatter_copy_orthonormalize(out, &rot_mtx);
        basis_orthonormalize(out);
    }
}

void craft_fire_primary_weapon(PrimaryFireCraftObj *ship) {

    PrimaryFirePose mtx;
    AutoaimVec3f scale;
    PrimaryFireState *sub;
    f32 speed;
    f32 aim;
    f32 mult;
    f32 dmg;
    s32 type;
    s32 sfx;

    sub = F5_PTR_GET(ship->sub, PrimaryFireState);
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
        AutoaimVec3f target;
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
        idx138 = sub->idx138;
        if (!(((PrimaryFireMgr *)((FlightCraftMgr *)g_player_craft_mgr))->flags144 & 1)) {
            mult = 1.0f;
        } else {
            mult = ((PrimaryFireMgr *)((FlightCraftMgr *)g_player_craft_mgr))->entries[idx138].dmg_scale;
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

static __inline__ s32 has_flag_u13(SecondaryFireCraftObj *p, u32 mask) {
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
    BfPadSlotRec *pad = g_pad_slots;
    SecondaryBtnCfg *cfg = &g_player_ctrl_cfg;
    if (g_game_ctx[0x10] == 0 && pad->status == 1 && cfg->mask != 0) {
        f32 ret = 0.0f;
        if (g_pad_slots[0].btns & cfg->mask) {
            ret = 1.0f;
        }
        return ret;
    }
    return 0.0f;
}

static __inline__ void get_muzzle_pose(SecondaryFireCraftObj *craft, u8 idx, PaddedPose *out) {

    SecondaryFireState *ship = F5_PTR_GET(craft->ship, SecondaryFireState);
    if (idx == INVALID_IDX_U8) {
        out->p = ship->pose;
    } else {
        s32 bone = ship->bones[idx];
        if (bone == INVALID_IDX_U8) {
            out->p = ship->pose;
        } else {
            hob_inst_get_hardpoint_indexed(ship->model_node, 0, 0, &bone, out, 0, 0);
            out->p.vel = ship->pose.vel;
        }
    }
    if (craft->flags & CRAFT_FLAG_TURRET_PITCH_AIM) {
        SecondaryMtxBuf mtx;
        SecondaryMtxBuf pos;
        PaddedVec3 rot;
        pose_to_mtx34_scaled(&mtx, out, 1.0f);
        mtx43_decompose_pos_euler(&mtx, &pos, &rot);
        rot.v.y = -ship->pitch;
        mtx33_from_euler_deg(&mtx, rot.v.x, rot.v.y, rot.v.z);
        matrix_scatter_copy_orthonormalize(out, &mtx);
        basis_orthonormalize(out);
    }
}

void craft_update_secondary_weapon(SecondaryFireCraftObj *craft, f32 dt) {

    PaddedPose muzzle_pose;
    SecondaryFireState *ship = F5_PTR_GET(craft->ship, SecondaryFireState);
    f32 aim_range;
    f32 scale_val;
    f32 vx;
    s32 no_autoaim;
    u8 idx0;

    idx0 = k_craft_secondary_hardpoints[(ship->barrelIdx & 1) + craft->craft_type * 2];
    get_muzzle_pose(craft, idx0, &muzzle_pose);

    no_autoaim = 0;
    aim_range = k_craft_autoaim_lead[craft->craft_type];
    if (craft->secondary_weapon_type == SEC_WPN_SEEKER_TORPEDO || craft->secondary_weapon_type == SEC_WPN_SEEKER_MISSILE || craft->secondary_weapon_type == SEC_WPN_ION_HOMING) {
        no_autoaim = 1;
    }

    switch (craft->craft_type) {
        case CRAFT_N1_STARFIGHTER:
        case CRAFT_POLICE_CRUISER:
            if (hud_target_update(0, dt, &muzzle_pose, (u8)(u32)get_pad_trigger(), &ship->targetId) != 0) {
                if (!no_autoaim && ship->targetId != INVALID_IDX_U16) {
                    weapon_aim_towards_point(&muzzle_pose, &ship->targetPos, aim_range);
                }
                hud_target_fire(0, ship->gunboat_mode, ship, &muzzle_pose, craft->secondary_weapon_type, ship->targetId);
                ship->barrelIdx++;
                ship->ammo--;
            }
            break;

        case CRAFT_GIAN_SPEEDER:
            if (hud_target_update(0, dt, &muzzle_pose, (u8)(u32)get_pad_trigger(), &ship->targetId) != 0) {
                s32 proj;
                if (!no_autoaim && ship->targetId != INVALID_IDX_U16) {
                    weapon_aim_towards_point(&muzzle_pose, &ship->targetPos, aim_range);
                }
                proj = hud_target_fire(0, ship->gunboat_mode, ship, &muzzle_pose, craft->secondary_weapon_type, ship->targetId);
                ship->barrelIdx++;
                dyn_light_spawn_anim_at(&muzzle_pose, 10.0f, 1, 60.0f, proj, 4, 0.35f);
            }
            break;

        case CRAFT_SWAMP_SPEEDER:
            if (hud_target_update(0, dt, &muzzle_pose, (u8)(u32)get_pad_trigger(), &ship->targetId) != 0) {
                s32 proj;
                s32 col;
                u8 idx1;
                if (!no_autoaim && ship->targetId != INVALID_IDX_U16) {
                    weapon_aim_towards_point(&muzzle_pose, &ship->targetPos, aim_range);
                }
                proj = hud_target_fire(0, ship->gunboat_mode, ship, &muzzle_pose, craft->secondary_weapon_type, ship->targetId);
                dyn_light_spawn_anim_at(&muzzle_pose, 10.0f, 1, 60.0f, proj, 4, 0.35f);
                ship->barrelIdx++;
                idx1 = get_alt_barrel(craft->craft_type, ship->barrelIdx);
                get_muzzle_pose(craft, idx1, &muzzle_pose);
                if (ship->targetId != INVALID_IDX_U16) {
                    weapon_aim_towards_point(&muzzle_pose, &ship->targetPos, aim_range);
                }
                proj = hud_target_fire(0, ship->gunboat_mode, ship, &muzzle_pose, craft->secondary_weapon_type, ship->targetId);
                dyn_light_spawn_anim_at(&muzzle_pose, 10.0f, 1, 60.0f, proj, 4, 0.35f);
            }
            break;

        case CRAFT_AAT_TANK:
            if (hud_target_update(0, dt, &muzzle_pose, (u8)(u32)get_pad_trigger(), &ship->targetId) != 0) {
                hud_target_fire(0, ship->gunboat_mode, ship, &muzzle_pose, craft->secondary_weapon_type, ship->targetId);
                ship->barrelIdx++;
                ship->ammo--;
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
            if (hud_target_update(0, dt, &muzzle_pose, (u8)(u32)get_pad_trigger(), &ship->targetId) != 0) {
                hud_target_fire(0, ship->gunboat_mode, ship, &muzzle_pose, craft->secondary_weapon_type, ship->targetId);
                ship->barrelIdx++;
                ship->ammo--;
            }
            break;

        case CRAFT_FLASH_SPEEDER:
            if (hud_target_update(0, dt, &muzzle_pose, (u8)(u32)get_pad_trigger(), &ship->targetId) != 0) {
                s32 proj;
                if (!no_autoaim) {
                    if (ship->targetId != INVALID_IDX_U16) {
                        weapon_aim_towards_point(&muzzle_pose, &ship->targetPos, aim_range);
                    } else {
                        PaddedPose hp_pose;
                        s32 bone = k_craft_autoaim_hardpoint[craft->craft_type];
                        bone = ship->bones[bone];
                        hob_inst_get_hardpoint_indexed(ship->model_node, 0, 0, &bone, &hp_pose, 0, 0);
                        vec3_scale(&hp_pose.p.fwd, 200.0f);
                        hp_pose.p.pos.x += hp_pose.p.fwd.x;
                        hp_pose.p.pos.y += hp_pose.p.fwd.y;
                        hp_pose.p.pos.z += hp_pose.p.fwd.z;
                        weapon_aim_towards_point(&muzzle_pose, &hp_pose.p.pos, 1.0f);
                    }
                }
                proj = hud_target_fire(0, ship->gunboat_mode, ship, &muzzle_pose, craft->secondary_weapon_type, ship->targetId);
                if (proj != INVALID_IDX_U16) {
                    SecondaryMsgEvt msg;
                    msg.msg_type = PROJ_CMD_SET_BLAST_RADIUS;
                    msg.damage = 10.0f;
                    actor_send_msg(proj, ACTOR_MSG_CUSTOM_CMD, &msg);
                    ship->barrelIdx++;
                    ship->ammo--;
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
            if (hud_target_update(0, dt, &muzzle_pose, (u8)(u32)get_pad_trigger(), &ship->targetId) != 0) {
                if (!no_autoaim && ship->targetId != INVALID_IDX_U16) {
                    weapon_aim_towards_point(&muzzle_pose, &ship->targetPos, aim_range);
                }
                hud_target_fire(0, ship->gunboat_mode, ship, &muzzle_pose, craft->secondary_weapon_type, ship->targetId);
                ship->barrelIdx++;
                ship->ammo--;
            }
            break;
    }
}

f32 ctrl_cfg_get_invert_pitch(CtrlQueryCfg *cfg, void *pad) {
    f32 ret = 1.0f;
    if (cfg->invert_pitch == 0) {
        ret = 0.0f;
    }
    return ret;
}

f32 ctrl_cfg_get_deadzone_x(CtrlQueryCfg *cfg) {
    return cfg->deadzone_x;
}

f32 ctrl_cfg_get_deadzone_y(CtrlQueryCfg *cfg) {
    return cfg->deadzone_y;
}

f32 ctrl_cfg_get_sens_x(CtrlQueryCfg *cfg) {
    return cfg->sens_x;
}

f32 ctrl_cfg_get_sens_y(CtrlQueryCfg *cfg) {
    return cfg->sens_y;
}

void craft_get_hardpoint_xform(HardpointCraftObj *craft, s32 hp_slot, HardpointXform *out_hardpoint) {

    Mtx34 mtx;
    HardpointVec3f pos_tmp;
    HardpointVec3f euler;
    s32 hp_idx;
    HardpointCraftState *inner;

    inner = F5_PTR_GET(craft->sub, HardpointCraftState);
    if (hp_slot == INVALID_IDX_U8) {
        *out_hardpoint = inner->xform;
    } else {
        hp_idx = inner->hardpoints[hp_slot];
        if (hp_idx == INVALID_IDX_U8) {
            *out_hardpoint = inner->xform;
        } else {
            hob_inst_get_hardpoint_indexed(inner->model_node, 0, 0, &hp_idx, out_hardpoint, 0, 0);
            out_hardpoint->vel = inner->xform.vel;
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

void craft_part_reset_matrix(PartResetTarget *target, PartResetSrc *src) {
    F5_PTR_GET(target->dst, PartResetDst)->mat = src->mat;
}

void craft_part_rotate_axis(PartRotOwner *owner, PartRotHolder *holder, f32 angle_deg, u32 axis) {

    Mtx34 m1;
    Mtx34 m2;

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
    mtx34_mul(&F5_PTR_GET(holder->sub, PartRotNode)->mtx, &m1, &m2);
    F5_PTR_GET(holder->sub, PartRotNode)->mtx = m2;
}

void craft_part_slerp_rotate_axis(PartSlerpOwner *owner, PartSlerpHolder *holder, f32 angle_deg, u32 axis) {

    Mtx34 m1;
    Mtx34 m2;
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
    mtx34_mul(&F5_PTR_GET(holder->sub, PartSlerpNode)->mtx, &m1, &m2);
    matrix_to_quat(&m2, &q1);
    matrix_to_quat(&F5_PTR_GET(holder->sub, PartSlerpNode)->mtx, &q2);
    quat_slerp_step(&q1, &q2, 0.1f, &q3);
    quat_to_matrix_convert(&q3, &m2);
    F5_PTR_GET(holder->sub, PartSlerpNode)->mtx = m2;
}

static __inline__ void vec3_scale_u19(PartTransVec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void craft_part_translate_axis(s32 unused_owner, PartTransHolder *holder, f32 dist, u8 axis, s32 use_local) {

    PartTransVec3f dir;
    PartTransXform xf;
    PartTransVec3f *pdir;

    matrix_scatter_copy_orthonormalize(&xf, &F5_PTR_GET(holder->sub, PartTransNode)->mtx);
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
            dir = xf.fwd;
        } else {
            pdir = &dir;
            dir.x = 0.0f;
            pdir->z = 0.0f;
            pdir->y = 1.0f;
        }
        break;
    case AXIS_Z:
        if (use_local != 0) {
            dir = xf.up;
        } else {
            pdir = &dir;
            dir.x = 0.0f;
            pdir->y = 0.0f;
            pdir->z = 1.0f;
        }
        break;
    }
    vec3_scale_u19(&dir, dist);
    vec3_add_inplace(&F5_PTR_GET(holder->sub, PartTransNode)->mtx, dir.x, dir.y, dir.z);
}
