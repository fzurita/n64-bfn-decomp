/* Merged Pure-C TU: overlay/fx/craft_autopilot (9 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

typedef enum AutopilotCraftFlagBits {
    CRAFT_FLAG_GROUND_HOVER       = 0x00000008,
    CRAFT_FLAG_AUTO_LEVEL_PITCH   = 0x00000010,
    CRAFT_FLAG_AUTO_LEVEL_ROLL    = 0x00000020,
    CRAFT_FLAG_NO_HOVER_BOB       = 0x00008000,
    CRAFT_FLAG_AUTOPILOT          = 0x00010000,
    CRAFT_FLAG_SUPPRESS_AUTOLEVEL = 0x00040000,
    CRAFT_FLAG_DYING              = 0x00080000,
    CRAFT_FLAG_DEAD               = 0x00100000,
    CRAFT_FLAG_OUT_OF_BOUNDS      = 0x00400000,
    CRAFT_FLAG_HANGAR_DOCKING     = 0x00800000,
    CRAFT_FLAG_HANGAR_INSIDE      = 0x01000000,
    CRAFT_FLAG_HANGAR_EXITING     = 0x02000000,
    CRAFT_FLAG_FALLING            = 0x04000000,
    CRAFT_FLAG_AUTO_PITCH_ACTIVE  = 0x08000000,
    CRAFT_FLAG_OVERRIDE_STEER     = 0x10000000
} AutopilotCraftFlagBits;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SteerVec3;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[0x34];
} SteerVec3Pad;
typedef struct {
    SteerVec3 pos;
    SteerVec3 fwd;
    SteerVec3 up;
    u8 pad24[0x1C];
} SteerPose;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} SteerQuat;
typedef struct {
    SteerQuat q;
    u8 pad10[0x30];
} SteerQuatPad;
typedef struct {
    f32 m[3][3];
    u8 pad24[0x1C];
} SteerMtx33;
typedef struct {
    u8 pad0[0x10];
    SteerVec3 pos;
} SteerTargetObj;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) xform_data;
} SteerModelInst;
typedef struct {
    SteerVec3 pos;
    SteerVec3 fwd;
    SteerVec3 up;
    u8 pad24[4];
    s32 vel_y;
    u8 pad2C[4];
    F5_PTR_CELL(SteerModelInst) model;
    u8 pad34[0x10];
    SteerVec3 right;
    u8 euler[0x18];
    SteerQuat quat;
    f32 speed;
    u8 pad7C[0x2C4];
    f32 model_scale;
    u8 pad344[4];
    SteerVec3 fallback_dir;
    u8 pad354[0x10];
    F5_PTR_CELL(SteerTargetObj) safe_target;
    u8 pad368[0x54];
    SteerVec3 last_safe_pos;
} SteerCraftState;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(SteerCraftState) craft;
    u8 pad70[8];
    f32 speed;
    u8 pad7C[0xA4];
    u32 flags;
} SteerCraftSlot;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(SteerCraftSlot) ships[2];
} SteerCraftMgr;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;
typedef struct {
    f32 m[3][3];
} Mtx33;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} BoundsBasis;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) xform_data;
} BoundsModelInst;
typedef struct {
    Vec3f pos;          /* 0x00 */
    Vec3f fwd;          /* 0x0C */
    Vec3f up;           /* 0x18 */
    u8 pad24[0xC];
    F5_PTR_CELL(BoundsModelInst) model; /* 0x30 */
    u8 pad34[0x10];
    Vec3f right;        /* 0x44 */
    Vec3f euler;        /* 0x50 */
    u8 pad5C[0xC];
    Quat quat;          /* 0x68 */
    f32 speed;          /* 0x78 */
    u8 pad7C[0x2C4];
    f32 model_scale;         /* 0x340 */
} BoundsCraftState;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(BoundsCraftState) ship;
    u8 pad70[0xB0];
    u32 flags;          /* 0x120 */
} BoundsCraftSlot;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(BoundsCraftSlot) players[4];
} BoundsCraftMgr;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} ReturnVec3;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[0x34];
} ReturnBoxVec3;
typedef struct {
    ReturnVec3 pos;
    u8 padC[0x3AC];
    f32 return_timer;
    ReturnVec3 last_safe_pos;
} ReturnCraftState;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(ReturnCraftState) craft;
    u8 pad70[0xB0];
    u32 flags;
} ReturnCraftSlot;
typedef struct {
    u8 pad0[0x13C];
    f32 min_y;
    f32 max_y;
    u8 pad144[0x6C];
    F5_PTR_CELL(ReturnCraftSlot) ships[2];
} ReturnCraftMgr;
typedef struct {
    u16 w;
    u16 h;
} ReturnTerrainDim;
typedef struct {
    F5_PTR_CELL(ReturnTerrainDim) dim;
    u32 pad4;
    f32 scaleX;
    f32 padC;
    f32 scaleZ;
    f32 offX;
    f32 pad18;
    f32 offZ;
} ReturnTerrainCfg;
typedef struct {
    Vec3f v;
    u8 padC[0x34];
} PaddedVec3;
typedef struct {
    Quat q;
    u8 pad10[0x30];
} PaddedQuat;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    u8 pad24[0x1C];
} LevelBasisPad;
typedef struct {
    f32 m[3][3];
    u8 pad24[0x1C];
} LevelMtx33Pad;
typedef struct {
    f32 m[3][4];
    u8 pad30[0x10];
} LevelMtx34Pad;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) xform_data;
} LevelModelInst;
typedef struct {
    /* 0x000 */ Vec3f pos;
    /* 0x00C */ Vec3f fwd;
    /* 0x018 */ Vec3f up;
    /* 0x024 */ Vec3f vel;
                F5_PTR_CELL(LevelModelInst) model;
    /* 0x034 */ u8 pad34[0x10];
    /* 0x044 */ Vec3f right;
    /* 0x050 */ Vec3f euler;
    /* 0x05C */ Vec3f ang_vel;
    /* 0x068 */ Quat quat;
    /* 0x078 */ u8 pad78[0xA0];
    /* 0x118 */ Vec3f surf_norm;
    /* 0x124 */ f32 ground_y;
    /* 0x128 */ u8 pad128[0x28];
    /* 0x150 */ f32 slerp_timer;
    /* 0x154 */ u8 pad154[0x1EC];
    /* 0x340 */ f32 model_scale;
} LevelCraftState;
typedef struct {
    /* 0x000 */ u8 pad0[0x6C];
                F5_PTR_CELL(LevelCraftState) ship;
    /* 0x070 */ u8 pad70[0x38];
    /* 0x0A8 */ f32 pitch_return;
    /* 0x0AC */ u8 padAC[0x14];
    /* 0x0C0 */ f32 roll_return;
    /* 0x0C4 */ u8 padC4[0x38];
    /* 0x0FC */ f32 hover_spring;
    /* 0x100 */ u8 pad100[0x18];
    /* 0x118 */ s32 type;
    /* 0x11C */ u8 pad11C[4];
    /* 0x120 */ u32 flags;
} LevelCraftSlot;
typedef struct {
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ u32 rollAxisType;
    /* 0x0C */ u32 rollNegMask;
    /* 0x10 */ u32 rollPosMask;
    /* 0x14 */ f32 rollBtnScale;
    /* 0x18 */ u32 pitchAxisType;
    /* 0x1C */ u32 pitchPosMask;
    /* 0x20 */ u32 pitchNegMask;
    /* 0x24 */ f32 pitchBtnScale;
    /* 0x28 */ u8 pad28[0x60];
} LevelCtrlCfg;
typedef struct {
    /* 0x000 */ u8 pad0[0x2C];
    /* 0x02C */ LevelCtrlCfg ctrl[2];
    /* 0x13C */ u8 pad13C[0x74];
                F5_PTR_CELL(LevelCraftSlot) players[2];
} LevelCraftMgr;
typedef struct {
    u16 btns;
    s8 stick_x;
    s8 stick_y;
    u8 status;
    u8 pad5;
} BfPadSlotRec;
typedef struct {
    f32 x, y, z;
} AlignVec3;
typedef struct {
    AlignVec3 pos;
    AlignVec3 dir;
} HangarAlignPose;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(HangarAlignPose) craft;
} HangarAlignSlot;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(HangarAlignSlot) slots[2];
} HangarAlignMgr;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} Vec3Pad;
typedef struct {
    f32 w;
    Vec3f v;
} DockQuat;
typedef struct {
    DockQuat q;
    u8 pad[0x30];
} QuatPad;
typedef struct {
    f32 m[3][3];
    u8 pad[0x1C];
} Mat3x3Pad;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    u8 pad[0x1C];
} XformPad;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) xform_data;
} DockModelInst;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    u8 pad24[0xC];
    F5_PTR_CELL(DockModelInst) model;
    u8 pad34[0x10];
    Vec3f right;
    f32 euler[6];
    DockQuat q;
    f32 speed;
    u8 pad7C[0x2C4];
    f32 scale;
} DockCraftState;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(DockCraftState) ent;
    u8 pad70[0x18];
    f32 accel;
    u8 pad8C[0x4];
    f32 decel;
} DockCraftSlot;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(DockCraftSlot) subs[2];
} DockCraftMgr;
typedef struct {
    Vec3f pos;
    Vec3f vel;
} DockTargetPose;
typedef struct {
    f32 m[3][3];
} Mtx3x3;
typedef struct {
    f32 m[3][4];
} Mtx3x4;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} HangarXform;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) xform_data;
} HangarModelInst;
typedef struct {
    Vec3f pos;              /* 0x000 */
    Vec3f fwd;              /* 0x00C */
    Vec3f up;               /* 0x018 */
    Vec3f vel;              /* 0x024 */
    F5_PTR_CELL(HangarModelInst) node;     /* 0x030 */
    u8 pad34[0x10];
    Vec3f right;            /* 0x044 */
    Vec3f euler;            /* 0x050 */
    u8 pad5C[0xC];
    Quat quat;              /* 0x068 */
    f32 speed;              /* 0x078 */
    u8 pad7C[0x2B0];
    s32 actor_id;             /* 0x32C */
    u8 pad330[0x10];
    f32 model_scale;             /* 0x340 */
    u8 pad344[0x38];
    HangarXform target_xform; /* 0x37C */
    u32 hangar_idx;             /* 0x3AC */
    u8 entry_side;              /* 0x3B0 */
    s8 exit_side;              /* 0x3B1 */
    s8 orig_side;              /* 0x3B2 */
} HangarCraftState;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(HangarCraftState) craft;   /* 0x06C */
    u8 pad70[0xA8];
    s32 type;               /* 0x118 */
    u8 pad11C[4];
    u32 flags;              /* 0x120 */
} HangarCraftSlot;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(HangarCraftSlot) objs[2];
} HangarCraftMgr;
typedef struct {
    u8 pad0[0x6C];
    s32 invert_pitch;
} CtrlInvertCfg;
typedef struct {
    u8 pad0[0x70];
    f32 deadzone_x;
    f32 deadzone_y;
    u8 pad78[0x8];
    f32 sens_x;
    f32 sens_y;
} CtrlAxisCfg;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} DockRadiusVec3;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(DockRadiusVec3) pos;
} DockRadiusSlot;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(DockRadiusSlot) subs[2];
} DockRadiusMgr;
typedef struct {
    u8 pad0[0x120];
    u32 flags;
} DockFlagsSlot;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(DockFlagsSlot) subs[2];
} DockFlagsMgr;

extern u8 g_current_level_id;
extern u8 g_has_heightmap_terrain;
extern ReturnTerrainCfg g_terrain_state;
extern ReturnCraftMgr g_player_craft_mgr;
extern u8 g_game_ctx[];
extern BfPadSlotRec g_pad_slots[];
extern u8 g_is_indoor_sector_level;
extern f32 g_hangar_dock_timer;

extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void quat_slerp_step(SteerQuat *, SteerQuat *, f32, SteerQuat *);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern void quat_multiply(Quat *, Quat *, Quat *);
extern u32 hud_radar_autopilot_a(void);
extern s32 level_is_exiting(void);
extern void hud_radar_autopilot_b(HangarXform *, s32);
extern s8 hud_radar_autopilot_c(void);
extern s32 hud_radar_level_check(HangarCraftSlot *, s32);
extern void hud_radar_flag_read(u32, s32, HangarXform **, HangarXform **);
extern void hud_radar_level_exit(u32, u8, s32);
extern s32 hud_radar_medal_check(u32);
extern void camera_enter_orbit_mode(u32, s32, HangarXform *);
f32 ctrl_cfg_get_invert_pitch_ap(CtrlInvertCfg *cfg, void *pad);
f32 ctrl_cfg_get_deadzone_x_ap(CtrlAxisCfg *cfg);
f32 ctrl_cfg_get_deadzone_y_ap(CtrlAxisCfg *cfg);
f32 ctrl_cfg_get_sens_x_ap(CtrlAxisCfg *cfg);
f32 ctrl_cfg_get_sens_y_ap(CtrlAxisCfg *cfg);

extern f32 vec3_normalize(void *);
extern void quat_to_matrix_convert(void *, void *);
extern void mtx33_to_euler_deg(void *, void *);
extern void matrix_to_quat(void *, void *);

static inline SteerCraftSlot *get_ship(SteerCraftMgr *mgr, u32 idx) {
    if (idx >= 2) {
        return NULL;
    }
    return F5_PTR_GET(mgr->ships[idx], SteerCraftSlot);
}

static inline s32 has_flag(u32 flags, u32 mask) {
    return (flags & mask) == mask;
}

static inline void vec3_sub(SteerVec3 *a, SteerVec3 *b) {
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

static inline s32 vec3_near_zero(SteerVec3 *v, f32 eps) {
    return fabsf(v->x) < eps && fabsf(v->y) < eps && fabsf(v->z) < eps;
}

static inline f32 vec3_dot(SteerVec3 *a, SteerVec3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void apply_quat(SteerCraftState *sub, SteerQuat *q) {

    SteerMtx33 mtx;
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
    sub->fwd.x = mtx.m[0][2];
    sub->fwd.y = mtx.m[1][2];
    sub->fwd.z = mtx.m[2][2];
    vec3_normalize(&sub->fwd);
    sub->up.x = mtx.m[0][1];
    sub->up.y = mtx.m[1][1];
    sub->up.z = mtx.m[2][1];
    vec3_normalize(&sub->up);
    vec3_cross(&sub->right, &sub->up, &sub->fwd);
    vec3_normalize(&sub->right);
    mtx33_to_euler_deg(&mtx, sub->euler);
    if (F5_PTR_GET(sub->model, SteerModelInst) != NULL) {
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(sub->model, SteerModelInst)->xform_data, u8) + 4, sub, sub->model_scale);
    }
}

void craft_steer_toward_safe_point(SteerCraftMgr *mgr, u32 idx) {

    SteerVec3Pad dir;
    SteerPose pose;
    SteerCraftSlot *ship = get_ship(mgr, idx);
    SteerCraftState *sub = F5_PTR_GET(get_ship(mgr, idx)->craft, SteerCraftState);

    if (F5_PTR_GET(sub->safe_target, SteerTargetObj) != NULL) {
        *(SteerVec3 *)&dir = F5_PTR_GET(sub->safe_target, SteerTargetObj)->pos;
    } else {
        *(SteerVec3 *)&dir = sub->last_safe_pos;
    }

    vec3_sub((SteerVec3 *)&dir, &sub->pos);
    dir.y = 0.0f;

    if (vec3_near_zero((SteerVec3 *)&dir, 0.00001f)) {
        *(SteerVec3 *)&dir = sub->fallback_dir;
    } else {
        vec3_normalize((SteerVec3 *)&dir);
    }

    pose.fwd = *(SteerVec3 *)&dir;
    ship->flags |= CRAFT_FLAG_AUTOPILOT;
    vec3_normalize(&pose.fwd);

    pose.up.x = 0.0f;
    pose.up.y = 1.0f;
    pose.up.z = 0.0f;
    pose.pos.x = sub->pos.x;
    pose.pos.y = sub->pos.y;
    pose.pos.z = sub->pos.z;

    if (!has_flag(ship->flags, CRAFT_FLAG_OVERRIDE_STEER)) {
        SteerMtx33 mtx;
        SteerQuatPad dstQ;
        SteerQuatPad slerpQ;

        pose_to_mtx34_scaled(&mtx, &pose, 1.0f);
        matrix_to_quat(&mtx, &dstQ.q);
        quat_slerp_step(&sub->quat, &dstQ.q, 0.1f, &slerpQ.q);
        apply_quat(sub, &slerpQ.q);
    }

    if (vec3_dot(&sub->fwd, &pose.fwd) > 0.1f) {
        sub->speed = ship->speed;
    } else {
        u32 flags = ship->flags;
        if (has_flag(flags, CRAFT_FLAG_OVERRIDE_STEER) && (flags & CRAFT_FLAG_GROUND_HOVER)) {
            sub->speed = 0.0f;
        } else {
            sub->speed = 0.1f;
        }
        sub->vel_y = 0;
    }
}

#define Y_MARGIN (g_current_level_id == LEVEL_BONUS_2 ? 10.0f : 75.0f)
static inline f32 edge_frac(f32 pos_y, f32 bound_y) {
    return 1.0f - ((-pos_y - (-bound_y - Y_MARGIN)) / Y_MARGIN);
}

static inline void vec3_copy(Vec3f *dst, Vec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void apply_quat_u1(BoundsCraftState *ship, Quat *q) {

    Mtx33 mtx;
    f32 inv_len;

    ship->quat = *q;
    inv_len = 1.0f / sqrtf(ship->quat.x * ship->quat.x + ship->quat.y * ship->quat.y +
                           ship->quat.z * ship->quat.z + ship->quat.w * ship->quat.w);
    if (inv_len < 1.0f) {
        ship->quat.x *= inv_len;
        ship->quat.y *= inv_len;
        ship->quat.z *= inv_len;
        ship->quat.w *= inv_len;
    }
    quat_to_matrix_convert(&ship->quat, &mtx);
    ship->fwd.x = mtx.m[0][2];
    ship->fwd.y = mtx.m[1][2];
    ship->fwd.z = mtx.m[2][2];
    vec3_normalize(&ship->fwd);
    ship->up.x = mtx.m[0][1];
    ship->up.y = mtx.m[1][1];
    ship->up.z = mtx.m[2][1];
    vec3_normalize(&ship->up);
    vec3_cross(&ship->right, &ship->up, &ship->fwd);
    vec3_normalize(&ship->right);
    mtx33_to_euler_deg(&mtx, &ship->euler);
    if (F5_PTR_GET(ship->model, BoundsModelInst) != NULL) {
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(ship->model, BoundsModelInst)->xform_data, u8) + 4, ship, ship->model_scale);
    }
}

s32 craft_enforce_world_bounds(BoundsCraftMgr *mgr, s32 idx, Vec3f *bounds_min, Vec3f *bounds_max, Vec3f *bounds_center) {

    BoundsBasis basis;
    Mtx33 mtx1;
    Quat q1;
    Quat q2;
    BoundsCraftSlot *player = F5_PTR_GET(mgr->players[idx], BoundsCraftSlot);
    BoundsCraftState *ship = F5_PTR_GET(player->ship, BoundsCraftState);
    s32 is_low;
    f32 frac;
    s32 ret = 1;

    if (g_has_heightmap_terrain != 0 &&
        (ship->pos.x < bounds_min->x || ship->pos.x > bounds_max->x ||
         ship->pos.z < bounds_min->z || ship->pos.z > bounds_max->z)) {
        player->flags |= CRAFT_FLAG_AUTOPILOT;
        basis.fwd = *bounds_center;
        basis.fwd.x -= ship->pos.x;
        basis.fwd.y = 0.0f;
        basis.fwd.z -= ship->pos.z;
        vec3_normalize(&basis.fwd);
        basis.up.x = 0.0f;
        basis.up.y = 1.0f;
        basis.up.z = 0.0f;
        vec3_copy(&basis.pos, &ship->pos);
        pose_to_mtx34_scaled(&mtx1, &basis, 1.0f);
        matrix_to_quat(&mtx1, &q1);
        quat_slerp_step(&ship->quat, &q1, 0.1f, &q2);
        ret = 0;
        apply_quat_u1(ship, &q2);
    } else if (!(player->flags & CRAFT_FLAG_GROUND_HOVER)) {
        f32 pos_y = ship->pos.y;
        if (pos_y < ((g_current_level_id == LEVEL_BONUS_2) ? (10.0f + bounds_min->y) : (75.0f + bounds_min->y)) ||
            ((g_current_level_id == LEVEL_BONUS_2) ? (pos_y > bounds_max->y - 10.0f) : (pos_y > bounds_max->y - 75.0f))) {
            is_low = 0;
            if ((g_current_level_id == LEVEL_BONUS_2) ? (pos_y < bounds_min->y + 10.0f) : (pos_y < bounds_min->y + 75.0f)) {
                if (pos_y > bounds_min->y) {
                    frac = edge_frac(pos_y, bounds_min->y);
                } else {
                    frac = 0.0f;
                }
                is_low = 1;
            } else {
                if (pos_y < bounds_max->y) {
                    frac = edge_frac(pos_y, bounds_max->y);
                } else {
                    frac = 0.0f;
                }
            }

            if ((is_low && ship->fwd.y < 0.0f) || (!is_low && ship->fwd.y > 0.0f)) {
                if (ship->speed > 0.0f) {
                    Vec3f axis;
                    Quat q3;
                    Quat q4;
                    Vec3f old_fwd;
                    f32 ang;

                    old_fwd = ship->fwd;
                    {
                        f32 fy = ship->fwd.y;
                        f32 new_fy;
                        if (is_low) {
                            new_fy = fy * frac;
                        } else {
                            new_fy = fy * -frac;
                        }
                        ship->fwd.y = new_fy;
                    }
                    vec3_normalize(&ship->fwd);
                    vec3_cross(&axis, &old_fwd, &ship->fwd);
                    ang = math_acos_via_asin_complement(three_component_dot_product(&old_fwd, &ship->fwd)) * 57.295776f;
                    if (fabsf(ang) > 0.0001f) {
                        drive_trig_pair_step(&q3, &axis, ang);
                        quat_multiply(&q3, &ship->quat, &q4);
                        apply_quat_u1(ship, &q4);
                    }
                    if (frac == 0.0f) {
                        f32 cur_y = ship->pos.y;
                        ship->pos.y = cur_y + (-cur_y + (is_low ? bounds_max->y : bounds_min->y)) * 0.5f;
                    }
                    ret = 0;
                }
            }
        }
    }
    return ret;
}

static inline ReturnCraftSlot *get_ship_u1(ReturnCraftMgr *mgr, u32 idx) {
    if (idx >= 2) {
        return NULL;
    }
    return F5_PTR_GET(mgr->ships[idx], ReturnCraftSlot);
}

s32 craft_update_bounds_and_return(ReturnCraftMgr *mgr, u32 idx, f32 dt) {
    ReturnBoxVec3 bounds_min;
    ReturnBoxVec3 bounds_max;
    ReturnBoxVec3 bounds_center;

    get_ship_u1(mgr, idx)->flags &= ~CRAFT_FLAG_AUTOPILOT;
    F5_PTR_GET(get_ship_u1(mgr, idx)->craft, ReturnCraftState)->return_timer -= dt;

    if (has_flag(get_ship_u1(mgr, idx)->flags, CRAFT_FLAG_OUT_OF_BOUNDS) ||
        F5_PTR_GET(get_ship_u1(mgr, idx)->craft, ReturnCraftState)->return_timer > 0.0f) {
        craft_steer_toward_safe_point(mgr, idx);
    } else {
        F5_PTR_GET(get_ship_u1(mgr, idx)->craft, ReturnCraftState)->return_timer = 0.0f;
    }

    if (g_has_heightmap_terrain != 0) {
        f32 maxX = (((F5_PTR_GET(g_terrain_state.dim, ReturnTerrainDim)->w - g_terrain_state.offX) * 4.0f) / g_terrain_state.scaleX) - 10.0f;
        f32 minX = ((-g_terrain_state.offX * 4.0f) / g_terrain_state.scaleX) + 10.0f;
        f32 maxZ = (((F5_PTR_GET(g_terrain_state.dim, ReturnTerrainDim)->h - g_terrain_state.offZ) * 4.0f) / g_terrain_state.scaleZ) - 10.0f;
        f32 minZ = ((-g_terrain_state.offZ * 4.0f) / g_terrain_state.scaleZ) + 10.0f;
        ReturnBoxVec3 *min_ptr = &bounds_min;

        min_ptr->x = minX;
        min_ptr->y = g_player_craft_mgr.min_y;
        min_ptr->z = minZ;
        bounds_max.x = maxZ;
        bounds_max.y = g_player_craft_mgr.max_y;
        bounds_max.z = maxZ;
        bounds_center.x = (maxX - minX) * 0.5f;
        bounds_center.y = g_player_craft_mgr.min_y * 0.5f;
        bounds_center.z = (maxZ - minZ) * 0.5f;
    } else {
        bounds_min.x = -1000000.0f;
        bounds_min.z = -1000000.0f;
        bounds_min.y = mgr->min_y;
        if (g_current_level_id == LEVEL_BONUS_2) {
            bounds_min.y += 50.0f;
        }
        bounds_max.x = 1000000.0f;
        bounds_max.y = mgr->max_y;
        bounds_max.z = 1000000.0f;
    }

    craft_enforce_world_bounds(mgr, idx, &bounds_min, &bounds_max, &bounds_center);

    if (!has_flag(get_ship_u1(mgr, idx)->flags, CRAFT_FLAG_AUTOPILOT)) {
        ReturnCraftState *dst = F5_PTR_GET(get_ship_u1(mgr, idx)->craft, ReturnCraftState);
        ReturnCraftState *src = F5_PTR_GET(get_ship_u1(mgr, idx)->craft, ReturnCraftState);
        dst->last_safe_pos = src->pos;
    } else {
        get_ship_u1(mgr, idx)->flags &= ~CRAFT_FLAG_FALLING;
    }

    return !has_flag(get_ship_u1(mgr, idx)->flags, CRAFT_FLAG_AUTOPILOT);
}

static __inline__ s32 level_craft_has_flag(LevelCraftSlot *p, u32 mask) {
    return (p->flags & mask) == mask;
}

static __inline__ void vec3_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void level_vec3_sub(Vec3f *dst, Vec3f *src) {
    dst->x -= src->x;
    dst->y -= src->y;
    dst->z -= src->z;
}

static __inline__ void vec3_scale(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void vec3_add(Vec3f *dst, Vec3f *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static __inline__ f32 vec3_dot_u1(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void vec3_cross_u1(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->y * b->z - b->y * a->z;
    dst->y = b->x * a->z - a->x * b->z;
    dst->z = a->x * b->y - b->x * a->y;
}

static __inline__ f32 read_pitch_axis(BfPadSlotRec *pad, LevelCtrlCfg *cfg) {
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
                f32 dz = ctrl_cfg_get_deadzone_x_ap(cfg) * 128.0f;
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
                    s *= fabsf(s);
                    axis_val += s * ctrl_cfg_get_sens_x_ap(cfg);
                }
            } else if (cfg->pitchAxisType == F5_PAD_AXIS_Y) {
                s8 raw = pad->stick_y;
                f32 dz = ctrl_cfg_get_deadzone_y_ap(cfg) * 128.0f;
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
                    s *= fabsf(s);
                    axis_val += s * ctrl_cfg_get_sens_y_ap(cfg);
                }
            }
        }
        if (ctrl_cfg_get_invert_pitch_ap(cfg, pad) != 0.0f) {
            axis_val = -axis_val;
        }
        return axis_val;
    }
}

static __inline__ f32 read_roll_axis(BfPadSlotRec *pad, LevelCtrlCfg *cfg) {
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
                f32 dz = ctrl_cfg_get_deadzone_x_ap(cfg) * 128.0f;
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
                    axis_val += s * ctrl_cfg_get_sens_x_ap(cfg);
                }
            } else if (cfg->rollAxisType == F5_PAD_AXIS_Y) {
                s8 raw = pad->stick_y;
                f32 dz = ctrl_cfg_get_deadzone_y_ap(cfg) * 128.0f;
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
                    axis_val += s * ctrl_cfg_get_sens_y_ap(cfg);
                }
            }
        }
        return axis_val;
    }
}

static __inline__ void level_apply_quat(LevelCraftState *ship, Quat *q) {

    LevelMtx33Pad mtx;
    f32 inv;

    ship->quat = *q;
    inv = 1.0f / sqrtf(ship->quat.x * ship->quat.x +
                       ship->quat.y * ship->quat.y +
                       ship->quat.z * ship->quat.z +
                       ship->quat.w * ship->quat.w);
    if (inv < 1.0f) {
        ship->quat.x *= inv;
        ship->quat.y *= inv;
        ship->quat.z *= inv;
        ship->quat.w *= inv;
    }
    quat_to_matrix_convert(&ship->quat, &mtx);
    ship->fwd.x = mtx.m[0][2];
    ship->fwd.y = mtx.m[1][2];
    ship->fwd.z = mtx.m[2][2];
    vec3_normalize(&ship->fwd);
    ship->up.x = mtx.m[0][1];
    ship->up.y = mtx.m[1][1];
    ship->up.z = mtx.m[2][1];
    vec3_normalize(&ship->up);
    vec3_cross(&ship->right, &ship->up, &ship->fwd);
    vec3_normalize(&ship->right);
    mtx33_to_euler_deg(&mtx, &ship->euler);
    if (F5_PTR_GET(ship->model, LevelModelInst) != NULL) {
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(ship->model, LevelModelInst)->xform_data, u8) + 4, ship, ship->model_scale);
    }
}

void craft_update_auto_level(LevelCraftMgr *mgr, s32 idx, f32 dt) {

    LevelCraftSlot *player = F5_PTR_GET(mgr->players[idx], LevelCraftSlot);
    LevelCraftState *ship = F5_PTR_GET(player->ship, LevelCraftState);

    if (!level_craft_has_flag(player, CRAFT_FLAG_AUTOPILOT) && !(ship->slerp_timer > 0.0f)) {
        PaddedVec3 surf_up;
        f32 ground_y;
        f32 ground_dist;
        s32 do_roll;
        s32 do_pitch;

        ground_y = ship->ground_y;
        surf_up.v = ship->surf_norm;
        do_roll = 0;
        ground_dist = ground_y - ship->pos.y;
        if (!(player->flags & CRAFT_FLAG_GROUND_HOVER) && ground_dist > player->hover_spring) {
            vec3_set(&surf_up.v, 0.0f, 1.0f, 0.0f);
        }
        ship->surf_norm = surf_up.v;

        do_pitch = level_craft_has_flag(player, CRAFT_FLAG_AUTO_PITCH_ACTIVE);
        if ((player->flags & CRAFT_FLAG_AUTO_LEVEL_PITCH) && !level_craft_has_flag(player, CRAFT_FLAG_SUPPRESS_AUTOLEVEL)) {
            if (player->flags & CRAFT_FLAG_GROUND_HOVER) {
                f32 p = read_pitch_axis(&g_pad_slots[idx], &mgr->ctrl[idx]);
                do_pitch = 0;
                if (p == 0.0f) {
                    do_pitch = 1;
                }
            } else {
                if (read_pitch_axis(&g_pad_slots[idx], &mgr->ctrl[idx]) == 0.0f) {
                    if (read_roll_axis(&g_pad_slots[idx], &mgr->ctrl[idx]) != 0.0f) {
                        do_pitch = 0;
                    } else if (ship->fwd.y < 0.0f && fabsf(ship->euler.x) >= player->pitch_return) {
                        do_pitch = 1;
                    } else if (fabsf(ship->euler.x) < 0.5f) {
                        do_pitch = 0;
                    }
                } else {
                    do_pitch = 0;
                }
            }
        } else {
            do_pitch = 0;
        }

        if (do_pitch) {
            player->flags |= CRAFT_FLAG_AUTO_PITCH_ACTIVE;
        } else {
            player->flags &= ~CRAFT_FLAG_AUTO_PITCH_ACTIVE;
        }

        if (read_roll_axis(&g_pad_slots[idx], &mgr->ctrl[idx]) == 0.0f) {
            if (player->flags & CRAFT_FLAG_AUTO_LEVEL_ROLL) {
                if ((level_craft_has_flag(player, CRAFT_FLAG_GROUND_HOVER) && !level_craft_has_flag(player, CRAFT_FLAG_NO_HOVER_BOB)) || (ground_dist <= player->hover_spring)) {
                    if (fabsf(math_acos_via_asin_complement(three_component_dot_product(&ship->up, &surf_up.v))) > DEG2RAD_F) {
                        do_roll = 1;
                    }
                } else {
                    if (read_pitch_axis(&g_pad_slots[idx], &mgr->ctrl[idx]) == 0.0f || ship->up.y > 0.5f) {
                        if (fabsf(ship->euler.z) >= player->roll_return) {
                            do_roll = 1;
                        }
                    }
                }
            }
        }

        if (do_roll || do_pitch) {
            PaddedQuat target_q;
            LevelBasisPad level_basis;

            if (!do_pitch) {
                PaddedVec3 level_right;
                PaddedVec3 ref_up;
                if ((level_craft_has_flag(player, CRAFT_FLAG_GROUND_HOVER) && !level_craft_has_flag(player, CRAFT_FLAG_NO_HOVER_BOB)) || (ground_dist <= player->hover_spring)) {
                    ref_up.v = surf_up.v;
                } else {
                    vec3_set(&ref_up.v, 0.0f, 1.0f, 0.0f);
                }
                vec3_cross(&level_right.v, &ref_up.v, &ship->fwd);
                vec3_cross(&ref_up.v, &ship->fwd, &level_right.v);
                level_basis.up = ref_up.v;
                level_basis.fwd = ship->fwd;
            } else {
                if ((level_craft_has_flag(player, CRAFT_FLAG_GROUND_HOVER) && !level_craft_has_flag(player, CRAFT_FLAG_NO_HOVER_BOB)) || (ground_dist <= player->hover_spring)) {
                    if (level_craft_has_flag(player, CRAFT_FLAG_AUTOPILOT)) {
                        vec3_set(&level_basis.up, 0.0f, 1.0f, 0.0f);
                    } else {
                        if (player->type == CRAFT_STAP && fabsf(ship->right.y) < 0.95f) {
                            PaddedVec3 flat_right;
                            f32 inv;
                            f32 dot;

                            flat_right.v = ship->right;
                            flat_right.v.y = 0.0f;
                            inv = 1.0f / sqrtf(flat_right.v.x * flat_right.v.x + flat_right.v.y * flat_right.v.y + flat_right.v.z * flat_right.v.z);
                            flat_right.v.x *= inv;
                            flat_right.v.y *= inv;
                            flat_right.v.z *= inv;
                            dot = vec3_dot_u1(&flat_right.v, &ship->surf_norm);
                            if (fabsf(dot) > 0.01f) {
                                PaddedVec3 slope_right;
                                PaddedVec3 blended_up;
                                f32 t;
                                s32 is_zero;

                                slope_right.v = ship->surf_norm;
                                vec3_scale(&slope_right.v, -dot);
                                vec3_add(&slope_right.v, &flat_right.v);
                                t = fabsf(math_acos_via_asin_complement(vec3_dot_u1(&slope_right.v, &flat_right.v)) * RAD2DEG_F) / 45.0f;
                                if (t > 1.0f) {
                                    t = 1.0f;
                                }
                                vec3_set(&blended_up.v, 0.0f, 1.0f, 0.0f);
                                level_vec3_sub(&blended_up.v, &surf_up.v);
                                vec3_scale(&blended_up.v, t);
                                vec3_add(&blended_up.v, &surf_up.v);
                                is_zero = 0;
                                if (blended_up.v.x == 0.0f && blended_up.v.y == 0.0f && blended_up.v.z == 0.0f) {
                                    is_zero = 1;
                                }
                                if (!is_zero) {
                                    vec3_normalize(&blended_up.v);
                                } else {
                                    blended_up.v = surf_up.v;
                                }
                                level_basis.up = blended_up.v;
                            } else {
                                level_basis.up = surf_up.v;
                            }
                        } else {
                            level_basis.up = surf_up.v;
                        }
                    }
                    {
                        PaddedVec3 proj_right;
                        vec3_cross(&proj_right.v, &level_basis.up, &ship->fwd);
                        vec3_cross(&level_basis.fwd, &proj_right.v, &level_basis.up);
                    }
                    if (!do_roll) {
                        vec3_normalize(&level_basis.fwd);
                        vec3_cross_u1(&level_basis.up, &level_basis.fwd, &ship->right);
                        vec3_normalize(&level_basis.up);
                    }
                } else {
                    f32 fx, fz;
                    vec3_set(&level_basis.up, 0.0f, 1.0f, 0.0f);
                    if ((f64)fabsf(ship->fwd.y) < 0.9) {
                        fx = ship->fwd.x;
                        fz = ship->fwd.z;
                    } else {
                        fx = ship->up.x;
                        fz = ship->up.z;
                    }
                    do {
                        level_basis.fwd.y = 0.0f;
                        level_basis.fwd.x = fx;
                    } while (0);
                    level_basis.fwd.z = fz;
                    if (!do_roll) {
                        vec3_normalize(&level_basis.fwd);
                        vec3_cross_u1(&level_basis.up, &level_basis.fwd, &ship->right);
                        vec3_normalize(&level_basis.up);
                    }
                }
            }

            {
                LevelMtx34Pad level_mtx;
                PaddedQuat slerp_q;
                f32 angle;
                f32 orig_angle;
                f32 rate;
                f32 slerp_t;

                vec3_normalize(&level_basis.fwd);
                pose_to_mtx34_scaled(&level_mtx, &level_basis, 1.0f);
                matrix_to_quat(&level_mtx, &target_q.q);
                angle = math_acos_via_asin_complement(
                            ship->quat.x * target_q.q.x +
                            ship->quat.y * target_q.q.y +
                            ship->quat.z * target_q.q.z +
                            ship->quat.w * target_q.q.w) * RAD2DEG_F;
                orig_angle = angle;
                if (g_is_indoor_sector_level == 0 && !(player->flags & CRAFT_FLAG_GROUND_HOVER)) {
                    rate = dt * 2.0f;
                } else if (g_is_indoor_sector_level != 0) {
                    rate = dt * 4.0f;
                } else {
                    rate = dt * 6.0f;
                }
                if (rate > 1.0f) {
                    rate = 1.0f;
                }
                angle *= rate;
                slerp_t = 1.0f;
                if (fabsf(angle) > 0.0001f) {
                    slerp_t = angle / orig_angle;
                }
                quat_slerp_step(&ship->quat, &target_q.q, slerp_t, &slerp_q.q);
                level_apply_quat(ship, &slerp_q.q);
            }
        }
    }
}

static __inline__ f32 vec3_dot_u2(AlignVec3 *a, AlignVec3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void align_vec3_sub(AlignVec3 *a, AlignVec3 *b) {
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

s32 craft_is_aligned_with_hangar(HangarAlignMgr *mgr, u32 idx, HangarAlignPose *pose) {

    AlignVec3 diff;
    AlignVec3 *pdiff;
    HangarAlignSlot *sub;
    HangarAlignPose *inner;
    f32 d;

    if (idx >= 2U) {
        sub = NULL;
    } else {
        sub = F5_PTR_GET(mgr->slots[idx], HangarAlignSlot);
    }
    inner = F5_PTR_GET(sub->craft, HangarAlignPose);
    diff = inner->pos;
    pdiff = &diff;
    align_vec3_sub(pdiff, &pose->pos);
    if (vec3_normalize(pdiff) > 100.0f) {
        return 0;
    }
    if (fabsf(math_acos_via_asin_complement(vec3_dot_u2(&pose->dir, pdiff)) * RAD2DEG_F) > 30.0f) {
        return 0;
    }
    d = vec3_dot_u2(&inner->dir, &pose->dir);
    if (d >= 0.0f) {
        return 0;
    }
    if (!(fabsf(math_acos_via_asin_complement(-d) * RAD2DEG_F) > 45.0f)) {
        d = 0.0f;
        return 1;
    }
    return 0;
}

static inline DockCraftSlot *get_sub(DockCraftMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->subs[idx], DockCraftSlot);
}

static inline void dock_vec3_sub(Vec3f *dst, Vec3f *a, Vec3f *b) {
    *dst = *a;
    dst->x -= b->x;
    dst->y -= b->y;
    dst->z -= b->z;
}

static inline void vec3_add_scaled(Vec3f *dst, Vec3f *v, f32 s) {
    dst->x += s * v->x;
    dst->y += s * v->y;
    dst->z += s * v->z;
}

static inline f32 vec3_dot_u3(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void vec3_set_u3(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void apply_quat_mat(DockCraftState *ent) {

    Mat3x3Pad m_out;
    quat_to_matrix_convert(&ent->q, &m_out);
    ent->fwd.x = m_out.m[0][2];
    ent->fwd.y = m_out.m[1][2];
    ent->fwd.z = m_out.m[2][2];
    vec3_normalize(&ent->fwd);
    ent->up.x = m_out.m[0][1];
    ent->up.y = m_out.m[1][1];
    ent->up.z = m_out.m[2][1];
    vec3_normalize(&ent->up);
    vec3_cross(&ent->right, &ent->up, &ent->fwd);
    vec3_normalize(&ent->right);
    mtx33_to_euler_deg(&m_out, ent->euler);
}

void craft_fly_toward_dock_target(DockCraftMgr *mgr, u32 idx, DockTargetPose *pose, f32 dt) {

    XformPad xf;
    Vec3Pad right;
    Mat3x3Pad m0;
    QuatPad q_target;
    QuatPad q_slerp;
    DockCraftSlot *sub;
    DockCraftState *ent;
    f32 dist;
    f32 angle;
    f32 desired_speed;

    sub = get_sub(mgr, idx);
    ent = F5_PTR_GET(get_sub(mgr, idx)->ent, DockCraftState);

    xf.pos = pose->pos;
    xf.fwd = xf.pos;
    xf.fwd.x -= ent->pos.x;
    xf.fwd.y -= ent->pos.y;
    xf.fwd.z -= ent->pos.z;
    dist = vec3_normalize(&xf.fwd);
    if (dist > 50.0f) {
        vec3_add_scaled(&xf.pos, &pose->vel, dist * 0.5f);
        xf.fwd = xf.pos;
        xf.fwd.x -= ent->pos.x;
        xf.fwd.y -= ent->pos.y;
        xf.fwd.z -= ent->pos.z;
        dist = vec3_normalize(&xf.fwd);
    }

    vec3_set_u3(&xf.up, 0.0f, 1.0f, 0.0f);
    vec3_cross(&right.v, &xf.up, &xf.fwd);
    vec3_cross(&xf.up, &xf.fwd, &right.v);

    pose_to_mtx34_scaled(&m0, &xf, 1.0f);
    matrix_to_quat(&m0, &q_target.q);

    angle = math_acos_via_asin_complement(ent->q.w * q_target.q.w + vec3_dot_u3(&ent->q.v, &q_target.q.v)) * RAD2DEG_F;
    {
        f32 orig_angle = angle;
        if (fabsf(angle) > 1.0f) {
            f32 t;
            f32 rate = dt * 6.0f;
            if (rate > 1.0f) {
                rate = 1.0f;
            }
            angle = angle * rate;
            if (fabsf(angle) > 0.0001f) {
                t = angle / orig_angle;
                if (t > 1.0f) {
                    t = 1.0f;
                }
            } else {
                t = 1.0f;
            }
            quat_slerp_step(&ent->q, &q_target.q, t, &q_slerp.q);
            ent->q = q_slerp.q;
            {
                f32 w = ent->q.w;
                f32 x = ent->q.v.x;
                f32 y = ent->q.v.y;
                f32 z = ent->q.v.z;
                f32 invLen = 1.0f / sqrtf(w * w + x * x + y * y + z * z);
                if (invLen < 1.0f) {
                    ent->q.w = w * invLen;
                    ent->q.v.x = x * invLen;
                    ent->q.v.y = y * invLen;
                    ent->q.v.z = z * invLen;
                }
            }
            apply_quat_mat(ent);
            if (F5_PTR_GET(ent->model, DockModelInst) != NULL) {
                pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(ent->model, DockModelInst)->xform_data, u8) + 4, ent, ent->scale);
            }
        }
    }

    {
        f32 ratio = dist / 100.0f;
        f32 clamped;
        if (ratio < 1.0f) {
            clamped = ratio;
        } else {
            clamped = 1.0f;
        }
        desired_speed = clamped * 10.0f;
    }
    if (ent->speed > desired_speed) {
        ent->speed -= sub->decel * 4.0f * dt;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
    } else if (ent->speed < desired_speed) {
        ent->speed += sub->accel * 4.0f * dt;
    }

    if (ent->speed > 0.0f) {
        vec3_add_scaled(&ent->pos, &ent->fwd, ent->speed * dt);
    }
}

static inline HangarCraftSlot *get_obj(HangarCraftMgr *w, u32 idx) {
    if (idx >= 2) {
        return NULL;
    }
    return F5_PTR_GET(w->objs[idx], HangarCraftSlot);
}

static inline void vec3_scale_u4(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void vec3_add_scaled_u4(Vec3f *dst, Vec3f *v, f32 dt) {
    dst->x += dt * v->x;
    dst->y += dt * v->y;
    dst->z += dt * v->z;
}

static inline f32 vec3_dist(Vec3f *a, Vec3f *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

static inline s32 in_range_20(Vec3f *b, Vec3f *a) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    if (dx * dx + dy * dy + dz * dz > 400.0f) {
        return 0;
    }
    return 1;
}

static inline void apply_quat_u4(HangarCraftState *craft, Quat *q) {

    Mtx3x3 mtx;
    f32 inv;

    craft->quat = *q;
    inv = 1.0f / sqrtf(craft->quat.x * craft->quat.x +
                       craft->quat.y * craft->quat.y +
                       craft->quat.z * craft->quat.z +
                       craft->quat.w * craft->quat.w);
    if (inv < 1.0f) {
        craft->quat.x *= inv;
        craft->quat.y *= inv;
        craft->quat.z *= inv;
        craft->quat.w *= inv;
    }
    quat_to_matrix_convert(&craft->quat, &mtx);
    craft->fwd.x = mtx.m[0][2];
    craft->fwd.y = mtx.m[1][2];
    craft->fwd.z = mtx.m[2][2];
    vec3_normalize(&craft->fwd);
    craft->up.x = mtx.m[0][1];
    craft->up.y = mtx.m[1][1];
    craft->up.z = mtx.m[2][1];
    vec3_normalize(&craft->up);
    vec3_cross(&craft->right, &craft->up, &craft->fwd);
    vec3_normalize(&craft->right);
    mtx33_to_euler_deg(&mtx, &craft->euler);
    if (F5_PTR_GET(craft->node, HangarModelInst) != NULL) {
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(craft->node, HangarModelInst)->xform_data, u8) + 4, craft, craft->model_scale);
    }
}

s32 craft_update_hangar_docking(HangarCraftMgr *mgr, u32 idx, f32 dt) {

    HangarCraftSlot *obj = get_obj(mgr, idx);
    HangarCraftState *craft = F5_PTR_GET(get_obj(mgr, idx)->craft, HangarCraftState);
    HangarXform hangar_xform;

    if (hud_radar_autopilot_a() == 0) {
        return 0;
    }
    if (level_is_exiting() != 0) {
        return 0;
    }

    hud_radar_autopilot_b(&hangar_xform, 0);

    if (has_flag(obj->flags, CRAFT_FLAG_DEAD) || has_flag(obj->flags, CRAFT_FLAG_DYING)) {
        return 0;
    }

    if (has_flag(obj->flags, CRAFT_FLAG_HANGAR_EXITING)) {
        if (g_current_level_id == LEVEL_QUEENS_GAMBIT) {
            craft->speed = 15.0f;
        } else {
            craft->speed = 20.0f;
        }
        craft->vel = craft->fwd;
        vec3_scale_u4(&craft->vel, craft->speed);
        vec3_add_scaled_u4(&craft->pos, &craft->vel, dt);
        g_hangar_dock_timer -= dt;
        if (g_hangar_dock_timer <= 0.0f) {
            obj->flags &= ~CRAFT_FLAG_HANGAR_EXITING;
            obj->flags &= ~CRAFT_FLAG_HANGAR_DOCKING;
        }
        return 1;
    }

    if (has_flag(obj->flags, CRAFT_FLAG_HANGAR_INSIDE)) {
        s8 side0 = hud_radar_autopilot_c();
        s8 side1 = (side0 == 0);
        HangarXform *pts[2];
        Mtx3x4 mtx;
        Quat q;

        if (hud_radar_level_check(obj, side1) == 0) {
            side1 = side0;
        }
        craft->orig_side = side0;
        craft->exit_side = side1;
        hud_radar_flag_read(craft->hangar_idx, obj->type, &pts[0], &pts[1]);
        if (pts[side1] != NULL) {
            craft->target_xform = *pts[side1];
        } else {
            craft->target_xform = *pts[side0];
        }
        pose_to_mtx34_scaled(&mtx, &craft->target_xform, 1.0f);
        matrix_to_quat(&mtx, &q);
        apply_quat_u4(craft, &q);
        craft->pos = craft->target_xform.pos;
        obj->flags &= ~CRAFT_FLAG_HANGAR_INSIDE;
        obj->flags |= CRAFT_FLAG_HANGAR_EXITING;
        g_hangar_dock_timer = 10.0f;
        return 1;
    }

    if (has_flag(obj->flags, CRAFT_FLAG_HANGAR_DOCKING)) {
        Vec3f *target = &craft->target_xform.pos;
        if (in_range_20(target, &F5_PTR_GET(get_obj(mgr, idx)->craft, HangarCraftState)->pos)) {
            obj->flags |= CRAFT_FLAG_HANGAR_INSIDE;
            hud_radar_level_exit(craft->hangar_idx, craft->entry_side, 0);
            return 1;
        }
    }

    if (!has_flag(obj->flags, CRAFT_FLAG_HANGAR_DOCKING)) {
        s32 found = 0;
        u32 found_idx = 0;
        u8 found_side = 0;
        u32 i;
        f32 dist;

        for (i = 0; i < hud_radar_autopilot_a(); i++) {
            if (hud_radar_medal_check(i) != 0) {
                HangarXform *p0;
                HangarXform *p1;

                hud_radar_flag_read(i, obj->type, &p0, &p1);
                if (p0 == NULL && p1 == NULL) {
                    return 0;
                }
                if (p0 != NULL) {
                    found = craft_is_aligned_with_hangar(mgr, idx, p0);
                    hangar_xform = *p0;
                    found_side = 0;
                }
                if (p1 != NULL && found == 0) {
                    found = craft_is_aligned_with_hangar(mgr, idx, p1);
                    hangar_xform = *p1;
                    found_side = 1;
                }
            }
            if (found != 0) {
                found_idx = i;
                break;
            }
        }

        if (found == 0) {
            g_hangar_dock_timer = 0.0f;
            return 0;
        }

        dist = vec3_dist(&hangar_xform.pos, &craft->pos);
        g_hangar_dock_timer += dt;
        if (!(dist < 80.0f) && g_hangar_dock_timer < 2.0f) {
            return 0;
        }
        obj->flags |= CRAFT_FLAG_HANGAR_DOCKING;
        craft->target_xform = hangar_xform;
        craft->hangar_idx = found_idx;
        craft->entry_side = found_side;
        camera_enter_orbit_mode(idx, craft->actor_id, &craft->target_xform);
    }

    if (has_flag(obj->flags, CRAFT_FLAG_HANGAR_DOCKING)) {
        craft_fly_toward_dock_target(mgr, idx, &craft->target_xform, dt);
    }
    return 1;
}

f32 ctrl_cfg_get_invert_pitch_ap(CtrlInvertCfg *cfg, void *pad) {
    if (cfg->invert_pitch != 0) {
        return 1.0f;
    }
    return 0.0f;
}

f32 ctrl_cfg_get_deadzone_x_ap(CtrlAxisCfg *cfg) {
    return cfg->deadzone_x;
}

f32 ctrl_cfg_get_deadzone_y_ap(CtrlAxisCfg *cfg) {
    return cfg->deadzone_y;
}

f32 ctrl_cfg_get_sens_x_ap(CtrlAxisCfg *cfg) {
    return cfg->sens_x;
}

f32 ctrl_cfg_get_sens_y_ap(CtrlAxisCfg *cfg) {
    return cfg->sens_y;
}

s32 craft_is_within_dock_radius(DockRadiusMgr *mgr, u32 idx, DockRadiusVec3 *target_pos) {
    DockRadiusSlot *sub;
    DockRadiusVec3 *craft_pos;
    f32 dx;
    f32 dy;
    f32 dz;

    if (idx >= 2U) {
        sub = NULL;
    } else {
        sub = F5_PTR_GET(mgr->subs[idx], DockRadiusSlot);
    }
    craft_pos = F5_PTR_GET(sub->pos, DockRadiusVec3);
    dx = craft_pos->x - target_pos->x;
    dy = craft_pos->y - target_pos->y;
    dz = craft_pos->z - target_pos->z;
    if (dx * dx + dy * dy + dz * dz > 400.0f) {
        return 0;
    }
    return 1;
}

void craft_clear_docking_flags(DockFlagsMgr *mgr, u32 idx) {
    DockFlagsSlot *sub;
    if (idx >= 2U) {
        sub = NULL;
    } else {
        sub = F5_PTR_GET(mgr->subs[idx], DockFlagsSlot);
    }
    sub->flags &= ~(u32)CRAFT_FLAG_HANGAR_INSIDE;
    sub->flags &= ~(u32)CRAFT_FLAG_HANGAR_DOCKING;
}
