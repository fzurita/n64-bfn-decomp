/* Merged Pure-C TU: overlay/fx/craft_movement (6 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

typedef enum MoveCraftFlagBits {
    CRAFT_FLAG_AIRBORNE          = 0x00000004,
    CRAFT_FLAG_GROUND_HOVER      = 0x00000008,
    CRAFT_FLAG_AMPHIBIOUS        = 0x00000100,
    CRAFT_FLAG_CAN_STRAFE        = 0x00000400,
    CRAFT_FLAG_DRIFT_GRIP        = 0x00000800,
    CRAFT_FLAG_PUSH_IMPULSE      = 0x00004000,
    CRAFT_FLAG_NO_HOVER_BOB      = 0x00008000,
    CRAFT_FLAG_AUTOPILOT         = 0x00010000,
    CRAFT_FLAG_SUPPRESS_BOB      = 0x00040000,
    CRAFT_FLAG_OUT_OF_BOUNDS     = 0x00400000,
    CRAFT_FLAG_FALLING           = 0x04000000,
    CRAFT_FLAG_IN_WATER          = 0x20000000,
    CRAFT_FLAG_IGNORE_HAZARD     = 0x40000000
} MoveCraftFlagBits;

typedef struct {
    Vec3f pos;      /* 0x00 */
    Vec3f fwd;      /* 0x0C */
    u8 pad18[0x2C];
    Vec3f right;    /* 0x44 */
} ShoreCraftState;
typedef struct {
    u16 type;       /* 0x00 */
    u8 pad2[0xE];
    Vec3f norm;     /* 0x10 */
} ShoreSurfHit;
typedef struct {
    u8 pad0[0xE];
    u16 vis_id;     /* 0x0E */
} HoverModelInst;
typedef struct {
    Vec3f pos;      /* 0x00 */
    u8 padC[0x18];
    Vec3f vel;      /* 0x24 */
    F5_PTR_CELL(HoverModelInst) node; /* 0x30 */
    s32 shield;      /* 0x34 */
    u8 pad38[0x40];
    f32 speed;      /* 0x78 */
    u8 pad7C[0x9C];
    Vec3f norm_a;   /* 0x118 */
    f32 ground_y;   /* 0x124 */
    f32 prev_ground_y; /* 0x128 */
    Vec3f norm_b;   /* 0x12C */
    u8 pad138[0x27C];
    f32 slope_speed_scale;     /* 0x3B4 */
    u8 pad3B8[0x1C];
    f32 fall_start_y;     /* 0x3D4 */
} HoverCraftState;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(HoverCraftState) craft; /* 0x6C */
    u8 pad70[4];
    f32 max_speed;      /* 0x74 */
    u8 pad78[0x7C];
    f32 hover_h;    /* 0xF4 */
    u8 padF8[4];
    f32 hover_spring;      /* 0xFC */
    u8 pad100[4];
    f32 spring_k;   /* 0x104 */
    f32 damp_k;     /* 0x108 */
    u8 pad10C[0xC];
    s32 state;      /* 0x118 */
    u8 pad11C[4];
    u32 flags;      /* 0x120 */
} HoverCraftSlot;
typedef struct {
    u8 pad0[0x20];
    f32 gravity;    /* 0x20 */
    u8 pad24[0x18C];
    F5_PTR_CELL(HoverCraftSlot) units[1]; /* 0x1B0 */
} HoverCraftMgr;
typedef struct {
    s32 attacker_id;
    Vec3f pos;
    u8 pad10[0x24];
} HoverRayHit;
typedef struct {
    u8 pad0[0x10];
    Vec3f norm;
} HoverSurfHit;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} MoveVec3;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;
typedef struct {
    f32 m[3][3];
    u8 pad24[0x1C];
} MoveMtx33Pad;
typedef struct {
    MoveVec3 v;
    u8 padC[0x34];
} PaddedVec3;
typedef struct {
    u16 type;
    u8 pad2[0x3E];
} MoveSurfHit;
typedef struct {
    /* 0x00 */ s32 attacker_id;
    /* 0x04 */ s32 sender_id;
    /* 0x08 */ s16 damage_type;
    /* 0x0A */ u16 damage;
    /* 0x0C */ MoveVec3 vel;
               F5_PTR_CELL(MoveSurfHit) surf;
    /* 0x1C */ s32 sfx_id;
    /* 0x20 */ u8 pad20[0x20];
} MoveDamageMsg;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) xform_data;
} MoveModelInst;
typedef struct {
    /* 0x000 */ MoveVec3 pos;
    /* 0x00C */ MoveVec3 fwd;
    /* 0x018 */ MoveVec3 up;
    /* 0x024 */ MoveVec3 vel;
                F5_PTR_CELL(MoveModelInst) model;
    /* 0x034 */ u8 pad34[0x10];
    /* 0x044 */ MoveVec3 right;
    /* 0x050 */ MoveVec3 euler;
    /* 0x05C */ MoveVec3 ang_vel;
    /* 0x068 */ Quat quat;
    /* 0x078 */ f32 speed;
    /* 0x07C */ f32 speed2;
    /* 0x080 */ u8 pad80[0x2C0];
    /* 0x340 */ f32 model_scale;
    /* 0x344 */ u8 pad344[0x70];
    /* 0x3B4 */ f32 speedScale;
    /* 0x3B8 */ u8 pad3B8[0x24];
    /* 0x3DC */ f32 boostTimer;
    /* 0x3E0 */ f32 dragTimer;
} MoveCraftState;
typedef struct {
    /* 0x000 */ MoveVec3 accel;
    /* 0x00C */ MoveVec3 ang_vel_cmd;
    /* 0x018 */ u8 pad18[0xC];
    /* 0x024 */ f32 throttle;
    /* 0x028 */ u8 pad28[0x44];
                F5_PTR_CELL(MoveCraftState) ship;
    /* 0x070 */ f32 minSpeed;
    /* 0x074 */ f32 maxSpeed;
    /* 0x078 */ f32 cruiseSpeed;
    /* 0x07C */ f32 strafeSpeed;
    /* 0x080 */ f32 minGrip;
    /* 0x084 */ f32 baseGrip;
    /* 0x088 */ f32 thrust_accel;
    /* 0x08C */ f32 decelRate;
    /* 0x090 */ u8 pad90[0x5C];
    /* 0x0EC */ f32 max_shield;
    /* 0x0F0 */ f32 shield_regen;
    /* 0x0F4 */ f32 hover_height;
    /* 0x0F8 */ u8 padF8[0x28];
    /* 0x120 */ u32 flags;
} MoveCraftSlot;
typedef struct {
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ u32 axisType;
    /* 0x0C */ u32 negMask;
    /* 0x10 */ u32 posMask;
    /* 0x14 */ f32 btnScale;
    /* 0x18 */ u8 pad18[0x40];
    /* 0x58 */ u32 strafeBtnMask;
    /* 0x5C */ u32 strafeNegMask;
    /* 0x60 */ u32 strafePosMask;
    /* 0x64 */ u8 pad64[0x24];
} MoveCtrlCfg;
typedef struct {
    /* 0x000 */ u8 pad0[0x2C];
    /* 0x02C */ MoveCtrlCfg ctrl[4];
    /* 0x24C */ /* wait: 0x2C + 4*0x88 = 0x24C, but players is at 0x1B0! */
} WorldSizeCheck;
typedef struct {
    /* 0x000 */ u8 pad0[0x2C];
    /* 0x02C */ MoveCtrlCfg ctrl[2];
    /* 0x13C */ u8 pad13C[0x74];
                F5_PTR_CELL(MoveCraftSlot) players[2];
    /* 0x1B8 */ s32 entityIds[2];
} MoveCraftMgr;
typedef struct {
    u16 btns;
    s8 stick_x;
    s8 stick_y;
    u8 status;
    u8 pad5;
} BfPadSlotRec;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} OrientVec3;
typedef struct {
    OrientVec3 v;
    u8 padC[0x34];
} OrientVec3Pad;
typedef struct {
    Quat q;
    u8 pad10[0x30];
} PaddedQuat;
typedef struct {
    OrientVec3 pos;
    OrientVec3 fwd;
    OrientVec3 up;
    u8 pad24[0x1C];
} OrientBasisPad;
typedef struct {
    f32 m[3][4];
    u8 pad30[0x10];
} OrientMtx34Pad;
typedef struct {
    /* 0x00 */ s32 attacker_id;
    /* 0x04 */ s32 sender_id;
    /* 0x08 */ s16 damage_type;
    /* 0x0A */ u16 damage;
    /* 0x0C */ OrientVec3 vel;
               F5_PTR_CELL(MoveSurfHit) surf;
    /* 0x1C */ s32 sfx_id;
    /* 0x20 */ u8 pad20[0x20];
} OrientDamageMsg;
typedef struct {
    u8 pad0[0xE];
    u16 vis_id;
    u8 pad10[0xC];
    F5_PTR_CELL(u8) xform_data;
} OrientModelInst;
typedef struct {
    /* 0x000 */ OrientVec3 pos;
    /* 0x00C */ OrientVec3 fwd;
    /* 0x018 */ OrientVec3 up;
    /* 0x024 */ OrientVec3 vel;
                F5_PTR_CELL(OrientModelInst) model;
    /* 0x034 */ u8 pad34[0x10];
    /* 0x044 */ OrientVec3 right;
    /* 0x050 */ OrientVec3 euler;
    /* 0x05C */ OrientVec3 angVel;
    /* 0x068 */ Quat quat;
    /* 0x078 */ f32 speed;
    /* 0x07C */ u8 pad7C[0x9C];
    /* 0x118 */ OrientVec3 surf_norm;
    /* 0x124 */ f32 ground_y;
    /* 0x128 */ f32 exact_ground_y;
    /* 0x12C */ OrientVec3 ground_norm;
    /* 0x138 */ u8 pad138[0x18];
    /* 0x150 */ f32 slerp_timer;
    /* 0x154 */ Quat target_quat;
    /* 0x164 */ u8 pad164[0x1DC];
    /* 0x340 */ f32 model_scale;
    /* 0x344 */ u8 pad344[0x24];
    /* 0x368 */ f32 eff_pitch_max;
    /* 0x36C */ f32 eff_pitch_min;
} OrientCraftState;
typedef struct {
    /* 0x000 */ u8 pad0[0x6C];
                F5_PTR_CELL(OrientCraftState) ship;
    /* 0x070 */ f32 minSpeed;
    /* 0x074 */ f32 maxSpeed;
    /* 0x078 */ u8 pad78[0x20];
    /* 0x098 */ f32 pitch_min;
    /* 0x09C */ f32 pitch_max;
    /* 0x0A0 */ u8 padA0[0x10];
    /* 0x0B0 */ f32 roll_min;
    /* 0x0B4 */ f32 roll_max;
    /* 0x0B8 */ u8 padB8[0x40];
    /* 0x0F8 */ f32 hover_min;
    /* 0x0FC */ u8 padFC[0x24];
    /* 0x120 */ u32 flags;
} OrientCraftSlot;
typedef struct {
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ u32 axisType;
    /* 0x0C */ u32 negMask;
    /* 0x10 */ u32 posMask;
    /* 0x14 */ f32 btnScale;
    /* 0x18 */ u8 pad18[0x30];
    /* 0x48 */ u32 btn48Mask;
    /* 0x4C */ u8 pad4C[0x3C];
} OrientCtrlCfg;
typedef struct {
    /* 0x000 */ u8 pad0[0x2C];
    /* 0x02C */ OrientCtrlCfg ctrl[2];
    /* 0x13C */ u8 pad13C[0x74];
                F5_PTR_CELL(OrientCraftSlot) players[2];
    /* 0x1B8 */ s32 entityIds[2];
} OrientCraftMgr;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} ImpulseVec3;
typedef struct {
    f32 w;
    f32 x;
    f32 y;
    f32 z;
} ImpulseQuat;
typedef struct {
    f32 m[3][3];
} Mat3f;
typedef struct {
    ImpulseVec3 delta;
    f32 timer;
    s32 active;
    s32 spin;
} CraftPushImpulse;
typedef struct {
    u8 pad0[4];
    u8 mtx_start;
} ImpulseXformBuf;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(ImpulseXformBuf) xform_data;
} ImpulseModelInst;
typedef struct {
    ImpulseVec3 pos;
    ImpulseVec3 fwd;
    ImpulseVec3 up;
    ImpulseVec3 vel;
    F5_PTR_CELL(ImpulseModelInst) model;
    u8 pad34[0x10];
    ImpulseVec3 right;
    ImpulseVec3 euler;
    u8 pad5C[0xC];
    ImpulseQuat quat;
    u8 pad78[0x2C8];
    f32 model_scale;
    u8 pad344[0xA4];
    CraftPushImpulse impulses[5];
} ImpulseCraftState;
typedef struct {
    u8 pad0[0x70];
    f32 deadzone_x;
    f32 deadzone_y;
    u8 pad78[0x8];
    f32 sens_x;
    f32 sens_y;
} MoveCtrlAxisCfg;

extern u8 g_is_indoor_sector_level;
extern u32 g_mission_flags;
extern f32 g_hover_bob_phase;
extern s32 g_craft_shore_blocked;
extern Vec3f g_craft_shore_normal;
extern u8 g_game_ctx[];
extern u8 g_game_paused;
extern BfPadSlotRec g_pad_slots[];
extern u8 g_has_heightmap_terrain;
extern MoveCraftMgr g_player_craft_mgr;

extern s32 sector_coll_raycast(u16, Vec3f *, Vec3f *, HoverRayHit *, s32);
extern void player_craft_begin_death(HoverCraftMgr *, s32, s32, s32);
extern f32 sinf(f32);
extern s32 actor_send_msg(s32, s32, void *);
extern f32 float_fmod_wrap(f32, f32);
extern f32 math_acos_via_asin_complement(f32);
extern void quat_slerp_step(Quat *, Quat *, f32, Quat *);
extern void matrix_to_quat(OrientMtx34Pad *, Quat *);
extern void quat_from_cardinal_axis_angle(Quat *, s32, f32);
extern s32 sector_coll_slide_move(u16, OrientVec3 *, OrientVec3 *, u16 *, f32, void *, s32);
extern void craft_pad_rumble_start(OrientCraftMgr *, s32, s32);
extern void drive_trig_pair_step(ImpulseQuat *, ImpulseVec3 *, f32);
s32 craft_apply_push_impulses(ImpulseCraftState *craft, f32 dt);
f32 ctrl_cfg_get_deadzone_x_mv(MoveCtrlAxisCfg *cfg);
f32 ctrl_cfg_get_deadzone_y_mv(MoveCtrlAxisCfg *cfg);
f32 ctrl_cfg_get_sens_x_mv(MoveCtrlAxisCfg *cfg);
f32 ctrl_cfg_get_sens_y_mv(MoveCtrlAxisCfg *cfg);

extern f32 terrain_get_height_with_water(f32, f32, void *);
extern f32 vec3_normalize(void *);
extern s32 coll_clip_velocity(s32, void *, void *, f32);
extern void quat_to_matrix_convert(void *, void *);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern s32 sound_play_3d_weapon_sfx(s32, s32);
extern void mtx33_to_euler_deg(void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void quat_multiply(void *, void *, void *);

static inline s32 shore_vec3_is_zero(Vec3f *v) {
    f32 eps = 0.0001f;
    if (fabsf(v->x) < eps && fabsf(v->y) < eps && fabsf(v->z) < eps) {
        return 1;
    }
    return 0;
}

static inline void shore_vec3_add_scaled(Vec3f *dst, Vec3f *src, f32 s) {
    dst->x += src->x * s;
    dst->y += src->y * s;
    dst->z += src->z * s;
}

static inline f32 shore_vec3_dot(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

s32 craft_check_water_shoreline(ShoreCraftState *craft, Vec3f *vel, Vec3f *out_norm) {

    Vec3f sample_pos;
    ShoreSurfHit hit;
    s32 found = 0;

    sample_pos = craft->pos;
    terrain_get_height_with_water(sample_pos.x, sample_pos.z, &hit);
    if (hit.type != SURFACE_WATER || hit.norm.y < 0.9f) {
        *out_norm = hit.norm;
        out_norm->y = 0.0f;
        if (!shore_vec3_is_zero(out_norm)) {
            vec3_normalize(out_norm);
            found = 1;
            if (shore_vec3_dot(vel, out_norm) > 0.0f) {
                return 1;
            }
        }
        *out_norm = hit.norm;
    }

    sample_pos = craft->pos;
    shore_vec3_add_scaled(&sample_pos, &craft->fwd, 4.0f);
    terrain_get_height_with_water(sample_pos.x, sample_pos.z, &hit);
    if (hit.type != SURFACE_WATER || hit.norm.y < 0.9f) {
        *out_norm = hit.norm;
        out_norm->y = 0.0f;
        if (!shore_vec3_is_zero(out_norm)) {
            vec3_normalize(out_norm);
            found = 1;
            if (shore_vec3_dot(vel, out_norm) > 0.0f) {
                return 1;
            }
        }
        *out_norm = hit.norm;
    }

    sample_pos = craft->pos;
    shore_vec3_add_scaled(&sample_pos, &craft->fwd, -3.0f);
    terrain_get_height_with_water(sample_pos.x, sample_pos.z, &hit);
    if (hit.type != SURFACE_WATER || hit.norm.y < 0.9f) {
        *out_norm = hit.norm;
        out_norm->y = 0.0f;
        if (!shore_vec3_is_zero(out_norm)) {
            vec3_normalize(out_norm);
            found = 1;
            if (shore_vec3_dot(vel, out_norm) > 0.0f) {
                return 1;
            }
        }
        *out_norm = hit.norm;
    }

    sample_pos = craft->pos;
    shore_vec3_add_scaled(&sample_pos, &craft->right, 3.0f);
    terrain_get_height_with_water(sample_pos.x, sample_pos.z, &hit);
    if (hit.type != SURFACE_WATER && hit.norm.y < 0.9f) {
        *out_norm = hit.norm;
        out_norm->y = 0.0f;
        if (!shore_vec3_is_zero(out_norm)) {
            vec3_normalize(out_norm);
            found = 1;
            if (shore_vec3_dot(vel, out_norm) > 0.0f) {
                return 1;
            }
        }
        *out_norm = hit.norm;
    }

    sample_pos = craft->pos;
    shore_vec3_add_scaled(&sample_pos, &craft->right, -3.0f);
    terrain_get_height_with_water(sample_pos.x, sample_pos.z, &hit);
    if (hit.type != SURFACE_WATER || hit.norm.y < 0.9f) {
        *out_norm = hit.norm;
        out_norm->y = 0.0f;
        if (!shore_vec3_is_zero(out_norm)) {
            vec3_normalize(out_norm);
            found = 1;
            if (shore_vec3_dot(vel, out_norm) > 0.0f) {
                return 1;
            }
        }
        *out_norm = hit.norm;
    }

    return found;
}

static __inline__ s32 has_flag(HoverCraftSlot *u, u32 mask) {
    return (u->flags & mask) == mask;
}

static inline void hover_vec3_add(Vec3f *dst, Vec3f *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static inline f32 hover_vec3_dot(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void craft_update_hover_and_gravity(HoverCraftMgr *mgr, s32 player_idx, f32 dt) {

    Vec3f next_pos;
    Vec3f step;
    HoverRayHit hit;
    Vec3f gnorm;
    HoverSurfHit surf_hit;
    Vec3f slide;
    Vec3f hvel;
    Vec3f nvel;
    HoverCraftSlot *unit;
    HoverCraftState *craft;
    f32 prev_slope_scale;
    f32 ground_y;
    f32 height_diff;

    unit = F5_PTR_GET(mgr->units[player_idx], HoverCraftSlot);
    craft = F5_PTR_GET(unit->craft, HoverCraftState);
    if (has_flag(unit, CRAFT_FLAG_AUTOPILOT)) {
        return;
    }

    prev_slope_scale = craft->slope_speed_scale;
    craft->slope_speed_scale = 1.0f;

    next_pos = craft->pos;
    step = craft->vel;
    step.x *= dt;
    step.y *= dt;
    step.z *= dt;
    hover_vec3_add(&next_pos, &step);

    {
        u16 vis_id = F5_PTR_GET(craft->node, HoverModelInst)->vis_id;
        if (g_is_indoor_sector_level != 0 && sector_coll_raycast(vis_id, &craft->pos, &step, &hit, 0xFF) != 0) {
            next_pos = hit.pos;
        }
    }

    ground_y = craft->ground_y;
    gnorm = craft->norm_b;
    gnorm.x = -gnorm.x;
    gnorm.y = -gnorm.y;
    gnorm.z = -gnorm.z;

    if ((F5_U32_B2(&unit->flags) & 1) && craft_check_water_shoreline(craft, &craft->vel, &surf_hit.norm) != 0) {
        g_craft_shore_normal = surf_hit.norm;
        g_craft_shore_normal.x = -g_craft_shore_normal.x;
        g_craft_shore_normal.y = -g_craft_shore_normal.y;
        g_craft_shore_normal.z = -g_craft_shore_normal.z;
        g_craft_shore_blocked = 1;
        if (craft->speed > 0.0f) {
            if (hover_vec3_dot(&craft->vel, &g_craft_shore_normal) < 0.0f) {
                if (craft->shield != 0) {
                    height_diff = 1.0f;
                }
            }
        }
        craft->vel.y = 0.0f;
        return;
    }

    height_diff = ground_y - next_pos.y;
    if ((unit->flags & CRAFT_FLAG_GROUND_HOVER) && has_flag(unit, CRAFT_FLAG_FALLING) && (craft->pos.y - craft->fall_start_y > 20.0f)) {
        if (!(g_mission_flags & MISSION_FLAG_FAILED)) {
            craft->shield = 0;
            player_craft_begin_death(mgr, player_idx, 1, 0);
        }
        return;
    }

    if (g_is_indoor_sector_level == 0 && has_flag(unit, CRAFT_FLAG_GROUND_HOVER) && !has_flag(unit, CRAFT_FLAG_AMPHIBIOUS) &&
        !has_flag(unit, CRAFT_FLAG_AUTOPILOT) && !has_flag(unit, CRAFT_FLAG_OUT_OF_BOUNDS) &&
        (gnorm.y >= -0.8f) && !has_flag(unit, CRAFT_FLAG_IGNORE_HAZARD) &&
        !has_flag(unit, CRAFT_FLAG_IN_WATER)) {
        slide = gnorm;
        slide.x *= 5.0f;
        slide.y = mgr->gravity * 0.2f;
        slide.z *= 5.0f;
        hover_vec3_add(&craft->vel, &slide);
        coll_clip_velocity(mgr, &craft->vel, &gnorm, 1.0f);
        if (!has_flag(unit, CRAFT_FLAG_FALLING)) {
            craft->fall_start_y = craft->pos.y;
        }
        unit->flags |= CRAFT_FLAG_FALLING;
        return;
    }

    if (height_diff < 2.0f * unit->hover_h) {
        unit->flags &= ~CRAFT_FLAG_FALLING;
    }

    if (has_flag(unit, CRAFT_FLAG_FALLING)) {
        craft->vel.y += mgr->gravity * 0.2f;
    }

    if (!has_flag(unit, CRAFT_FLAG_FALLING)) {
        gnorm = craft->norm_a;
        gnorm.x = -gnorm.x;
        gnorm.y = -gnorm.y;
        gnorm.z = -gnorm.z;
        g_craft_shore_blocked = 0;
        if (unit->flags & CRAFT_FLAG_GROUND_HOVER) {
            if (!(unit->flags & CRAFT_FLAG_NO_HOVER_BOB)) {
                f32 bob;
                s32 slope_block;
                f32 force;
                f32 target_h;
                f32 cur_vy;

                g_hover_bob_phase += dt * (craft->speed / unit->max_speed + 3.0f);
                if (g_hover_bob_phase > 100000.0f) {
                    g_hover_bob_phase = -100000.0f;
                }
                if (!has_flag(unit, CRAFT_FLAG_SUPPRESS_BOB) && unit->state != CRAFT_AAT_TANK) {
                    bob = sinf(g_hover_bob_phase) * 0.1f;
                } else {
                    bob = 0.0f;
                }
                if (F5_U32_B2(&unit->flags) & 1) {
                    bob = 0.0f;
                }
                if (prev_slope_scale < 0.5f) {
                    bob = 0.0f;
                }

                hvel = craft->vel;
                hvel.y = 0.0f;
                slope_block = 0;
                if (g_is_indoor_sector_level == 0 && !has_flag(unit, CRAFT_FLAG_AUTOPILOT) && !has_flag(unit, CRAFT_FLAG_OUT_OF_BOUNDS) &&
                    gnorm.y > -0.8f && hover_vec3_dot(&gnorm, &hvel) >= 0.0f) {
                    slope_block = 1;
                }

                force = 0.0f;
                if (!(unit->flags & CRAFT_FLAG_NO_HOVER_BOB)) {
                    force = -(mgr->gravity * height_diff * 0.1f / unit->hover_spring);
                }

                target_h = unit->hover_h + bob;
                cur_vy = craft->vel.y;
                if (height_diff < target_h && !slope_block) {
                    f32 err = height_diff - target_h;
                    f32 sign = 1.0f;
                    f32 abs_err;
                    if (err < 0.0) {
                        sign = -1.0f;
                    }
                    abs_err = fabsf(err);
                    if (abs_err > 0.005f) {
                        force += -(unit->spring_k * abs_err + unit->damp_k * ((cur_vy - (ground_y - craft->prev_ground_y)) * sign)) * sign;
                    }
                }

                if ((unit->flags & CRAFT_FLAG_AMPHIBIOUS) && force > 0.0f && force > 10.0f) {
                    force = 10.0f;
                }
                craft->vel.y = cur_vy - force;

                if (g_is_indoor_sector_level == 0 && gnorm.y > -0.95f && hover_vec3_dot(&gnorm, &hvel) <= 0.0f) {
                    f32 t;
                    nvel = hvel;
                    vec3_normalize(&nvel);
                    t = (-0.75f - gnorm.y) / (0.95 - 0.75);
                    if (t < 0.0f) {
                        t = 0.0f;
                    }
                    craft->slope_speed_scale = 1.0f - (1.0f - t) * -hover_vec3_dot(&gnorm, &nvel);
                } else {
                    craft->slope_speed_scale = 1.0f;
                }
            }
        }
    }
}

static __inline__ s32 has_flag_u2(MoveCraftSlot *p, u32 mask) {
    return (p->flags & mask) == mask;
}

static __inline__ f32 fmax_lt(f32 a, f32 b) {
    return (a < b) ? b : a;
}

static __inline__ void vec3_add(MoveVec3 *dst, MoveVec3 *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static __inline__ f32 read_axis_pad(MoveCtrlCfg *cfg, BfPadSlotRec *pad, s32 use_base) {
    u8 paused = use_base ? g_game_ctx[0x10] : g_game_paused;
    if (paused != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 axis_val = 0.0f;
        if (cfg->negMask != 0 && (pad->btns & cfg->negMask)) {
            axis_val -= cfg->btnScale;
        }
        if (cfg->posMask != 0 && (pad->btns & cfg->posMask)) {
            axis_val += cfg->btnScale;
        }
        if (cfg->axisType != 0) {
            if (cfg->axisType == F5_PAD_AXIS_X) {
                s8 raw = pad->stick_x;
                f32 dz = ctrl_cfg_get_deadzone_x_mv(cfg) * 128.0f;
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
                    axis_val += s * ctrl_cfg_get_sens_x_mv(cfg);
                }
            } else if (cfg->axisType == F5_PAD_AXIS_Y) {
                s8 raw = pad->stick_y;
                f32 dz = ctrl_cfg_get_deadzone_y_mv(cfg) * 128.0f;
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
                    axis_val += s * ctrl_cfg_get_sens_y_mv(cfg);
                }
            }
        }
        return axis_val;
    }
}

static __inline__ f32 read_strafe_buttons(MoveCtrlCfg *cfg, BfPadSlotRec *pad) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 strafe_val = 0.0f;
        if (cfg->strafeNegMask != 0 && (pad->btns & cfg->strafeNegMask)) {
            strafe_val = -0.5f;
        }
        if (cfg->strafePosMask != 0 && (pad->btns & cfg->strafePosMask)) {
            strafe_val += 0.5f;
        }
        return strafe_val;
    }
}

static __inline__ void vec3_scale(MoveVec3 *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ f32 read_strafe_hold(BfPadSlotRec *pad, MoveCtrlCfg *cfg) {
    f32 ret = 0.0f;
    if (cfg->strafeBtnMask != 0 && (pad->btns & cfg->strafeBtnMask)) {
        ret = 1.0f;
    }
    return ret;
}

void craft_update_velocity_and_strafe(MoveCraftMgr *mgr, s32 idx, f32 dt) {

    MoveCraftSlot *player = F5_PTR_GET(mgr->players[idx], MoveCraftSlot);
    MoveCraftState *ship = F5_PTR_GET(player->ship, MoveCraftState);
    f32 speed;
    f32 throttle;

    if (craft_apply_push_impulses(ship, dt) != 0) {
        f32 zero_speed = 0.0f;
        player->flags |= CRAFT_FLAG_PUSH_IMPULSE;
        ship->speed = zero_speed;
        ship->speed2 = zero_speed;
    } else {
        player->flags &= ~CRAFT_FLAG_PUSH_IMPULSE;
    }

    speed = ship->speed + player->throttle;
    if (player->throttle == 0.0f) {
        f32 cruise = player->cruiseSpeed;
        if (speed != cruise && !has_flag_u2(player, CRAFT_FLAG_AUTOPILOT) && !has_flag_u2(player, CRAFT_FLAG_FALLING)) {
            if (speed > cruise) {
                f32 diff = speed - cruise;
                if (diff > player->decelRate) {
                    diff = player->decelRate;
                }
                speed -= diff;
            } else if (speed < cruise) {
                f32 diff = cruise - speed;
                if (diff > player->decelRate) {
                    diff = player->decelRate;
                }
                speed += diff;
            }
        }
    }
    if (!has_flag_u2(player, CRAFT_FLAG_AUTOPILOT) && !has_flag_u2(player, CRAFT_FLAG_FALLING)) {
        if (speed > player->maxSpeed) {
            speed = player->maxSpeed;
        } else if (speed < player->minSpeed) {
            speed = player->minSpeed;
        }
    }

    ship->speed2 += player->throttle;
    if (player->throttle == 0.0f) {
        f32 cruise = player->cruiseSpeed;
        if (ship->speed2 != cruise && !has_flag_u2(player, CRAFT_FLAG_AUTOPILOT) && !has_flag_u2(player, CRAFT_FLAG_FALLING)) {
            if (ship->speed2 > cruise) {
                f32 diff = ship->speed2 - cruise;
                if (diff > player->decelRate) {
                    diff = player->decelRate;
                }
                ship->speed2 -= diff;
            } else if (ship->speed2 < cruise) {
                f32 diff = cruise - ship->speed2;
                if (diff > player->decelRate) {
                    diff = player->decelRate;
                }
                ship->speed2 += diff;
            }
        }
    }
    if (!has_flag_u2(player, CRAFT_FLAG_AUTOPILOT)) {
        if (ship->speed2 > player->maxSpeed) {
            ship->speed2 = player->maxSpeed;
        } else if (ship->speed2 < player->minSpeed) {
            ship->speed2 = player->minSpeed;
        }
    }

    if (!has_flag_u2(player, CRAFT_FLAG_AUTOPILOT) && !has_flag_u2(player, CRAFT_FLAG_FALLING) && (player->flags & CRAFT_FLAG_GROUND_HOVER) && ship->speed2 == 0.0f) {
        speed = 0.0f;
    }

    speed *= ship->speedScale;
    ship->speed = speed;

    if (!has_flag_u2(player, CRAFT_FLAG_FALLING) && !(player->flags & CRAFT_FLAG_PUSH_IMPULSE)) {
        f32 grip;

        if (read_strafe_hold(&g_pad_slots[idx], &mgr->ctrl[idx]) != 0.0f && (player->flags & CRAFT_FLAG_CAN_STRAFE)) {
            speed = ship->speed2;
        }
        player->accel.x += ship->fwd.x * speed;
        if (!has_flag_u2(player, CRAFT_FLAG_GROUND_HOVER) || has_flag_u2(player, CRAFT_FLAG_NO_HOVER_BOB)) {
            player->accel.y += ship->fwd.y * speed;
        }
        player->accel.z += ship->fwd.z * speed;

        if (player->throttle == 0.0f) {
            ship->boostTimer += dt;
            if (ship->boostTimer > 10.0f) {
                ship->boostTimer = 10.0f;
                grip = 1.0f;
            } else {
                grip = ship->boostTimer / 10.0f;
            }
            grip = fmax_lt(grip, player->minGrip);
            ship->dragTimer = 0.0f;
        } else {
            f32 turn;
            f32 clamped;
            f32 smooth;
            if (ship->speed <= player->cruiseSpeed) {
                grip = 1.0f - (ship->speed / player->cruiseSpeed);
                grip = fmax_lt(player->baseGrip, grip);
            } else {
                grip = player->baseGrip;
            }
            turn = fabsf(read_axis_pad(&mgr->ctrl[idx], &g_pad_slots[idx], 0));
            clamped = (turn < 1.0f) ? turn : 1.0f;
            smooth = (3.0f - (2.0f * clamped)) * clamped * clamped;
            if (smooth < 0.3f) {
                ship->dragTimer += dt;
                if (ship->dragTimer > 20.0f) {
                    ship->dragTimer = 20.0f;
                }
            } else {
                ship->dragTimer = 0.0f;
            }
            ship->boostTimer = 0.0f;
            smooth *= (1.0f - (ship->dragTimer / 20.0f));
            grip = ((grip - 0.5f) * smooth) + 0.5f;
        }

        if ((player->flags & CRAFT_FLAG_DRIFT_GRIP) && !has_flag_u2(player, CRAFT_FLAG_AUTOPILOT)) {
            ship->vel.x = (player->accel.x * grip) + ship->vel.x;
        } else {
            ship->vel.x = player->accel.x;
        }
        if (has_flag_u2(player, CRAFT_FLAG_GROUND_HOVER) && !has_flag_u2(player, CRAFT_FLAG_NO_HOVER_BOB)) {
            ship->vel.y = ship->vel.y + player->accel.y;
        } else {
            ship->vel.y = player->accel.y;
        }
        if ((player->flags & CRAFT_FLAG_DRIFT_GRIP) && !has_flag_u2(player, CRAFT_FLAG_AUTOPILOT)) {
            ship->vel.z = (player->accel.z * grip) + ship->vel.z;
        } else {
            ship->vel.z = player->accel.z;
        }

        if (player->flags & CRAFT_FLAG_CAN_STRAFE) {
            f32 strafe = read_strafe_buttons(&mgr->ctrl[idx], &g_pad_slots[idx]);
            if (read_strafe_hold(&g_pad_slots[idx], &mgr->ctrl[idx]) != 0.0f) {
                strafe += read_axis_pad(&mgr->ctrl[idx], &g_pad_slots[idx], 1);
            }
            if (strafe > 1.0f) {
                strafe = 1.0f;
            } else if (strafe < -1.0f) {
                strafe = -1.0f;
            }
            strafe *= player->strafeSpeed;
            if (strafe != 0.0f) {
                MoveMtx33Pad mtx;
                PaddedVec3 strafe_vec;
                s32 is_zero;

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
                if (F5_PTR_GET(ship->model, MoveModelInst) != NULL) {
                    pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(ship->model, MoveModelInst)->xform_data, u8) + 4, ship, ship->model_scale);
                }

                strafe_vec.v = ship->right;
                strafe_vec.v.y = 0.0f;
                is_zero = 0;
                if (strafe_vec.v.x == 0.0f && strafe_vec.v.z == 0.0f) {
                    is_zero = 1;
                }
                if (!is_zero) {
                    vec3_normalize(&strafe_vec.v);
                    strafe_vec.v.x *= strafe;
                    strafe_vec.v.y *= strafe;
                    strafe_vec.v.z *= strafe;
                    vec3_add(&ship->vel, &strafe_vec.v);
                }
            }
        }
    }

    if (g_has_heightmap_terrain != 0 && has_flag_u2(player, CRAFT_FLAG_GROUND_HOVER) && !has_flag_u2(player, CRAFT_FLAG_AMPHIBIOUS) && !has_flag_u2(player, CRAFT_FLAG_IGNORE_HAZARD)) {
        MoveSurfHit surf_hit;
        f32 ground_y = terrain_get_height_with_water(ship->pos.x, ship->pos.z, &surf_hit);
        if (surf_hit.type == SURFACE_WATER && (ground_y - ship->pos.y) < (2.0f * player->hover_height)) {
            MoveDamageMsg msg;
            msg.attacker_id = INVALID_IDX_U16;
            msg.sender_id = INVALID_IDX_U16;
            msg.damage_type = 0x11;
            msg.damage = (u16)(u32)(player->max_shield * 0.2f * dt);
            F5_PTR_SET(msg.surf, MoveSurfHit, &surf_hit);
            msg.vel = ship->vel;
            msg.vel.x *= -20.0f;
            msg.vel.y *= -20.0f;
            msg.vel.z *= -20.0f;
            msg.sfx_id = -2;
            actor_send_msg(g_player_craft_mgr.entityIds[idx], ACTOR_MSG_DAMAGE, &msg);
            if (msg.sfx_id >= 0) {
                sound_play_3d_weapon_sfx(ship, msg.sfx_id);
            }
            vec3_scale(&ship->vel, 0.8f);
            player->flags |= CRAFT_FLAG_IN_WATER;
        } else {
            player->flags &= ~CRAFT_FLAG_IN_WATER;
        }
    } else {
        player->flags &= ~CRAFT_FLAG_IN_WATER;
    }

    ship->ang_vel = player->ang_vel_cmd;
}

static __inline__ s32 has_flag_u3(OrientCraftSlot *p, u32 mask) {
    return (p->flags & mask) == mask;
}

static __inline__ f32 wrap_angle_180(f32 a) {
    f32 r = float_fmod_wrap(a + 180.0f, 360.0f);
    if (r < 0.0f) {
        return r + 180.0f;
    }
    return r - 180.0f;
}

static __inline__ void vec3_normalize_inline(OrientVec3 *v) {
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static __inline__ void vec3_scale_u3(OrientVec3 *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void vec3_add_u3(OrientVec3 *dst, OrientVec3 *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static __inline__ f32 vec3_dot(OrientVec3 *a, OrientVec3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ f32 read_axis_pad_u3(BfPadSlotRec *pad, OrientCtrlCfg *cfg) {
    if (g_game_ctx[0x10] != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 axis_val = 0.0f;
        if (cfg->negMask != 0 && (pad->btns & cfg->negMask)) {
            axis_val -= cfg->btnScale;
        }
        if (cfg->posMask != 0 && (pad->btns & cfg->posMask)) {
            axis_val += cfg->btnScale;
        }
        if (cfg->axisType != 0) {
            if (cfg->axisType == F5_PAD_AXIS_X) {
                s8 raw = pad->stick_x;
                f32 dz = ctrl_cfg_get_deadzone_x_mv(cfg) * 128.0f;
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
                    axis_val += s * ctrl_cfg_get_sens_x_mv(cfg);
                }
            } else if (cfg->axisType == F5_PAD_AXIS_Y) {
                s8 raw = pad->stick_y;
                f32 dz = ctrl_cfg_get_deadzone_y_mv(cfg) * 128.0f;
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
                    axis_val += s * ctrl_cfg_get_sens_y_mv(cfg);
                }
            }
        }
        return axis_val;
    }
}

static __inline__ f32 read_btn48(BfPadSlotRec *pad, OrientCtrlCfg *cfg) {
    if (g_game_ctx[0x10] == 0 && pad->status == 1 && cfg->btn48Mask != 0) {
        f32 ret = 0.0f;
        if (pad->btns & cfg->btn48Mask) {
            ret = 1.0f;
        }
        return ret;
    }
    return 0.0f;
}

static __inline__ s32 is_near_zero(OrientVec3 *v, f32 eps) {
    s32 ret = 0;
    if (fabsf(v->x) < eps && fabsf(v->y) < eps && fabsf(v->z) < eps) {
        ret = 1;
    }
    return ret;
}

static __inline__ void apply_quat_cond(OrientCraftState *ship, Quat *q) {

    MoveMtx33Pad mtx;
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
    if (F5_PTR_GET(ship->model, OrientModelInst) != NULL) {
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(ship->model, OrientModelInst)->xform_data, u8) + 4, ship, ship->model_scale);
    }
}

static __inline__ void apply_quat_norm(OrientCraftState *ship) {

    MoveMtx33Pad mtx;
    f32 inv;

    inv = 1.0f / sqrtf(ship->quat.x * ship->quat.x +
                       ship->quat.y * ship->quat.y +
                       ship->quat.z * ship->quat.z +
                       ship->quat.w * ship->quat.w);
    ship->quat.x *= inv;
    ship->quat.y *= inv;
    ship->quat.z *= inv;
    ship->quat.w *= inv;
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
    do {
        mtx33_to_euler_deg(&mtx, &ship->euler);
    } while (0);
    if (F5_PTR_GET(ship->model, OrientModelInst) != NULL) {
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(ship->model, OrientModelInst)->xform_data, u8) + 4, ship, ship->model_scale);
    }
}

static __inline__ s32 vec3_near_eq_bug(OrientVec3 *a, OrientVec3 *b) {
    s32 ret = 0;
    if (fabsf(a->x - b->x) < 0.0001f &&
        fabsf(a->y - b->y) < 0.0001f &&
        fabsf(a->z - b->z) < 0.0f) {
        ret = 1;
    }
    return ret;
}

void craft_integrate_orientation_and_ground(OrientCraftMgr *mgr, s32 player_idx, f32 dt) {

    OrientCraftSlot *player = F5_PTR_GET(mgr->players[player_idx], OrientCraftSlot);
    OrientCraftState *ship = F5_PTR_GET(player->ship, OrientCraftState);
    f32 prev_angle = ship->euler.x;
    f32 pitch_max;
    f32 pitch_min;
    f32 roll_scale;
    f32 roll_max;
    f32 roll_min;

    ship->euler.x = wrap_angle_180(prev_angle + ship->angVel.x * dt);
    pitch_max = player->pitch_max;
    pitch_min = player->pitch_min;
    if ((player->flags & CRAFT_FLAG_GROUND_HOVER) && fabsf(ship->fwd.y) < 0.95f) {
        OrientVec3Pad flat_fwd;
        f32 dot;

        flat_fwd.v = ship->fwd;
        flat_fwd.v.y = 0.0f;
        vec3_normalize_inline(&flat_fwd.v);
        dot = vec3_dot(&flat_fwd.v, &ship->surf_norm);
        if (fabsf(dot) > 0.01f) {
            OrientVec3Pad slope_fwd;
            f32 slope;

            slope_fwd.v = ship->surf_norm;
            vec3_scale_u3(&slope_fwd.v, -dot);
            vec3_add_u3(&slope_fwd.v, &flat_fwd.v);
            slope = math_acos_via_asin_complement(vec3_dot(&slope_fwd.v, &flat_fwd.v)) * RAD2DEG_F;
            slope *= 0.5f;
            if (slope_fwd.v.y < 0.0f) {
                pitch_max += slope;
                pitch_min += slope;
            } else {
                pitch_max -= slope;
                pitch_min -= slope;
            }
        }
    }
    ship->eff_pitch_max = pitch_max;
    ship->eff_pitch_min = pitch_min;
    if (ship->euler.x > pitch_max && ship->angVel.x > 0.0f) {
        ship->angVel.x = (pitch_max - prev_angle) / dt;
    } else if (ship->euler.x < pitch_min && ship->angVel.x < 0.0f) {
        ship->angVel.x = (pitch_min - prev_angle) / dt;
    }

    ship->euler.y = wrap_angle_180(ship->euler.y + ship->angVel.y * dt);
    {
        prev_angle = ship->euler.z;
        roll_scale = 1.0f;
        if (player->flags & CRAFT_FLAG_GROUND_HOVER) {
            roll_scale = ship->speed / player->maxSpeed;
        }
        ship->euler.z = wrap_angle_180(prev_angle + ship->angVel.z * dt);
    }
    roll_max = player->roll_max;
    roll_min = player->roll_min;
    if ((player->flags & CRAFT_FLAG_GROUND_HOVER) && fabsf(ship->right.y) < 0.95f) {
        OrientVec3Pad flat_right;
        f32 inv;
        f32 dot;

        flat_right.v = ship->right;
        flat_right.v.y = 0.0f;
        inv = 1.0f / sqrtf(flat_right.v.x * flat_right.v.x + flat_right.v.y * flat_right.v.y + flat_right.v.z * flat_right.v.z);
        flat_right.v.x *= inv;
        flat_right.v.y *= inv;
        flat_right.v.z *= inv;
        dot = vec3_dot(&flat_right.v, &ship->surf_norm);
        if (fabsf(dot) > 0.01f) {
            OrientVec3Pad slope_right;
            f32 slope;

            slope_right.v = ship->surf_norm;
            vec3_scale_u3(&slope_right.v, -dot);
            vec3_add_u3(&slope_right.v, &flat_right.v);
            slope = math_acos_via_asin_complement(vec3_dot(&slope_right.v, &flat_right.v)) * RAD2DEG_F;
            slope *= 0.5f;
            if (slope_right.v.y < 0.0f) {
                roll_max -= slope;
                roll_min -= slope;
            } else {
                roll_max += slope;
                roll_min += slope;
            }
        }
    }

    if (ship->up.y > 0.1f && read_btn48(&g_pad_slots[player_idx], &mgr->ctrl[player_idx]) == 0.0f) {
        if (ship->euler.z >= roll_max * roll_scale && read_axis_pad_u3(&g_pad_slots[player_idx], &mgr->ctrl[player_idx]) > 0.0f) {
            ship->angVel.z = 0.0f;
        } else if (ship->euler.z < roll_min * roll_scale && read_axis_pad_u3(&g_pad_slots[player_idx], &mgr->ctrl[player_idx]) < 0.0f) {
            ship->angVel.z = 0.0f;
        }
    }

    if (!(player->flags & CRAFT_FLAG_DRIFT_GRIP) || has_flag_u3(player, CRAFT_FLAG_AUTOPILOT)) {
        if (ship->vel.x > player->maxSpeed) {
            ship->vel.x = player->maxSpeed;
        } else if (ship->vel.x < -player->maxSpeed) {
            ship->vel.x = -player->maxSpeed;
        }
        if (!(player->flags & CRAFT_FLAG_GROUND_HOVER)) {
            if (ship->vel.y > player->maxSpeed) {
                ship->vel.y = player->maxSpeed;
            } else if (ship->vel.y < -player->maxSpeed) {
                ship->vel.y = -player->maxSpeed;
            }
        }
        if (ship->vel.z > player->maxSpeed) {
            ship->vel.z = player->maxSpeed;
        } else if (ship->vel.z < -player->maxSpeed) {
            ship->vel.z = -player->maxSpeed;
        }
    } else {
        f32 vx = ship->vel.x;
        f32 vz = ship->vel.z;
        f32 spd = ship->speed;
        f32 len = sqrtf(vx * vx + vz * vz);
        if (len > spd) {
            ship->vel.x = (vx / len) * spd;
            ship->vel.z = (vz / len) * spd;
        }
    }

    if (g_is_indoor_sector_level != 0 || g_has_heightmap_terrain != 0) {
        if (!(player->flags & CRAFT_FLAG_AMPHIBIOUS) && !has_flag_u3(player, CRAFT_FLAG_IN_WATER)) {
            f32 dist = ship->exact_ground_y - ship->pos.y;
            if (((player->flags & CRAFT_FLAG_AIRBORNE) && dist < player->hover_min + 1.0f) ||
                (!(player->flags & CRAFT_FLAG_AIRBORNE) && dist < player->hover_min)) {
                f32 target_y = ship->exact_ground_y - player->hover_min;
                f32 pos_y = ship->pos.y;
                if (has_flag_u3(player, CRAFT_FLAG_GROUND_HOVER) && !has_flag_u3(player, CRAFT_FLAG_NO_HOVER_BOB)) {
                    if (vec3_dot(&ship->vel, &ship->ground_norm) > 0.0f) {
                        OrientVec3Pad vert_corr;
                        vert_corr.v.x = 0.0f;
                        vert_corr.v.y = target_y - pos_y;
                        vert_corr.v.z = 0.0f;
                        if (!is_near_zero(&vert_corr.v, 0.0001f)) {
                            if (g_is_indoor_sector_level == 0) {
                                ship->pos.x += vert_corr.v.x;
                                ship->pos.y += vert_corr.v.y;
                                ship->pos.z += vert_corr.v.z;
                            } else {
                                OrientVec3Pad slide_target;
                                slide_target.v = ship->pos;
                                slide_target.v.x += vert_corr.v.x;
                                slide_target.v.y += vert_corr.v.y;
                                slide_target.v.z += vert_corr.v.z;
                                sector_coll_slide_move(F5_PTR_GET(ship->model, OrientModelInst)->vis_id, &ship->pos, &slide_target.v, &F5_PTR_GET(ship->model, OrientModelInst)->vis_id, 0, 0, 1);
                                ship->pos = slide_target.v;
                            }
                        }
                    }
                } else {
                    if (vec3_dot(&ship->vel, &ship->ground_norm) > 0.0f) {
                        OrientVec3Pad ground_up;
                        f32 impact;

                        ground_up.v = ship->ground_norm;
                        ground_up.v.x = -ground_up.v.x;
                        ground_up.v.y = -ground_up.v.y;
                        ground_up.v.z = -ground_up.v.z;
                        impact = vec3_dot(&ground_up.v, &ship->vel);
                        if (impact < -0.2f) {
                            OrientDamageMsg msg;
                            MoveSurfHit surf_hit;
                            f32 dmg;

                            msg.attacker_id = INVALID_IDX_U16;
                            msg.sender_id = INVALID_IDX_U16;
                            dmg = -(impact / 150.0f) * 400.0f;
                            if (g_has_heightmap_terrain != 0) {
                                terrain_get_height_with_water(ship->pos.x, ship->pos.z, &surf_hit);
                                msg.damage_type = (surf_hit.type == SURFACE_WATER) ? 0x11 : 0xF;
                                F5_PTR_SET(msg.surf, MoveSurfHit, &surf_hit);
                            } else {
                                msg.damage_type = 0xF;
                                F5_PTR_SET(msg.surf, MoveSurfHit, NULL);
                            }
                            msg.damage = (u16)(u32)dmg;
                            msg.vel = ship->vel;
                            msg.sfx_id = -2;
                            msg.vel.x *= -20.0f;
                            msg.vel.y *= -20.0f;
                            msg.vel.z *= -20.0f;
                            actor_send_msg(mgr->entityIds[player_idx], ACTOR_MSG_DAMAGE, &msg);
                            if (msg.sfx_id >= 0) {
                                sound_play_3d_weapon_sfx(ship, msg.sfx_id);
                            }
                        }
                        if (ship->slerp_timer == 0.0f) {
                            if (impact > -0.5f) {
                                craft_pad_rumble_start(mgr, player_idx, 4);
                            } else if (impact > -0.8f) {
                                craft_pad_rumble_start(mgr, player_idx, 5);
                            } else {
                                craft_pad_rumble_start(mgr, player_idx, 6);
                            }
                        }
                        coll_clip_velocity(mgr, &ship->vel, &ground_up.v, 2.0f);
                        {
                            OrientBasisPad bounce_basis;
                            OrientVec3Pad bounce_right;
                            OrientMtx34Pad bounce_mtx;
                            PaddedQuat target_q;
                            PaddedQuat slerp_q;
                            s32 same_up;

                            if (is_near_zero(&ship->vel, 0.0001f)) {
                                bounce_basis.fwd = ship->fwd;
                            } else {
                                bounce_basis.fwd = ship->vel;
                            }
                            vec3_normalize(&bounce_basis.fwd);
                            bounce_basis.fwd.y = (bounce_basis.fwd.y < -0.5f) ? bounce_basis.fwd.y : -0.5f;
                            vec3_normalize(&bounce_basis.fwd);
                            if (vec3_near_eq_bug(&ship->up, &bounce_basis.fwd)) {
                                bounce_basis.fwd = ship->fwd;
                            }
                            vec3_cross(&bounce_right.v, &ship->up, &bounce_basis.fwd);
                            vec3_cross(&bounce_basis.up, &bounce_basis.fwd, &bounce_right.v);
                            vec3_normalize(&bounce_basis.up);
                            pose_to_mtx34_scaled(&bounce_mtx, &bounce_basis, 1.0f);
                            matrix_to_quat(&bounce_mtx, &target_q.q);
                            quat_slerp_step(&ship->quat, &target_q.q, 0.5f, &slerp_q.q);
                            ship->target_quat = target_q.q;
                            apply_quat_cond(ship, &slerp_q.q);
                            ship->slerp_timer = 0.3f;
                        }
                    }
                    {
                        OrientVec3Pad lift_delta;
                        f32 dy = target_y - ship->pos.y;
                        lift_delta.v.x = 0.0f;
                        lift_delta.v.z = 0.0f;
                        lift_delta.v.y = dy;
                        if (!is_near_zero(&lift_delta.v, 0.0001f)) {
                            if (g_is_indoor_sector_level == 0) {
                                ship->pos.x += lift_delta.v.x;
                                ship->pos.y += lift_delta.v.y;
                                ship->pos.z += lift_delta.v.z;
                            } else {
                                OrientVec3Pad lift_target;
                                lift_target.v = ship->pos;
                                lift_target.v.x += lift_delta.v.x;
                                lift_target.v.y += lift_delta.v.y;
                                lift_target.v.z += lift_delta.v.z;
                                sector_coll_slide_move(F5_PTR_GET(ship->model, OrientModelInst)->vis_id, &ship->pos, &lift_target.v, &F5_PTR_GET(ship->model, OrientModelInst)->vis_id, 0, 0, 1);
                                ship->pos = lift_target.v;
                            }
                        }
                    }
                }
            } else if (player->flags & CRAFT_FLAG_GROUND_HOVER) {
                if (dist == 0.0f) {
                    if (dist != 0.0f) {
                        ship->pos.y = 0.0f;
                    }
                }
            }
        }
    }

    {
        OrientMtx34Pad cur_mtx;
        OrientVec3Pad x_axis;
        PaddedQuat step_q;
        PaddedQuat next_q;

        pose_to_mtx34_scaled(&cur_mtx, ship, 1.0f);
        x_axis.v.x = 1.0f;
        x_axis.v.y = 0.0f;
        x_axis.v.z = 0.0f;
        if (fabsf(ship->angVel.z) > 0.001f) {
            quat_from_cardinal_axis_angle(&step_q.q, AXIS_Z, ship->angVel.z * dt);
            do {
                quat_multiply(&ship->quat, &step_q.q, &next_q.q);
            } while (0);
            ship->quat = next_q.q;
        }
        if (fabsf(ship->angVel.x) > 0.001f) {
            quat_from_cardinal_axis_angle(&step_q.q, AXIS_X, ship->angVel.x * dt);
            quat_multiply(&ship->quat, &step_q.q, &next_q.q);
            ship->quat = next_q.q;
        }
        if (fabsf(ship->angVel.y) > 0.001f) {
            quat_from_cardinal_axis_angle(&step_q.q, AXIS_Y, ship->angVel.y * dt);
            quat_multiply(&step_q.q, &ship->quat, &next_q.q);
            ship->quat = next_q.q;
        }
        apply_quat_norm(ship);
    }
}

static inline void vec3_add_u4(ImpulseVec3 *a, ImpulseVec3 *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void vec3_add_scaled(ImpulseVec3 *a, ImpulseVec3 *b, f32 s) {
    a->x += s * b->x;
    a->y += s * b->y;
    a->z += s * b->z;
}

static inline void vec3_zero(ImpulseVec3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline f32 vec3_len(ImpulseVec3 *v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline f32 vec3_dot_u4(ImpulseVec3 *a, ImpulseVec3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void apply_spin_matrix(ImpulseCraftState *craft) {

    Mat3f mat;
    quat_to_matrix_convert(&craft->quat, &mat);
    craft->fwd.x = mat.m[0][2];
    craft->fwd.y = mat.m[1][2];
    craft->fwd.z = mat.m[2][2];
    vec3_normalize(&craft->fwd);
    craft->up.x = mat.m[0][1];
    craft->up.y = mat.m[1][1];
    craft->up.z = mat.m[2][1];
    vec3_normalize(&craft->up);
    vec3_cross(&craft->right, &craft->up, &craft->fwd);
    vec3_normalize(&craft->right);
    mtx33_to_euler_deg(&mat, &craft->euler);
}

s32 craft_apply_push_impulses(ImpulseCraftState *craft, f32 dt) {

    u32 i;
    s32 ret = 0;

    for (i = 0; i < 5; i++) {
        if (craft->impulses[i].timer > 0.0f || craft->impulses[i].active != 0) {
            if (craft->impulses[i].active != 0) {
                vec3_add_u4(&craft->vel, &craft->impulses[i].delta);
                if (craft->impulses[i].spin != 0) {
                    ImpulseQuat spin_q;
                    ImpulseQuat next_q;
                    f32 mag = vec3_len(&craft->impulses[i].delta) / 30.0f;
                    f32 dot;
                    f32 inv;
                    if (mag > 1.0f) {
                        mag = 1.0f;
                    }
                    dot = vec3_dot_u4(&craft->right, &craft->impulses[i].delta);
                    if (dot < 0.0f) {
                        mag *= -30.0f;
                    } else {
                        mag *= 30.0f;
                    }
                    drive_trig_pair_step(&spin_q, &craft->fwd, mag);
                    quat_multiply(&spin_q, &craft->quat, &next_q);
                    craft->quat = next_q;
                    inv = 1.0f / sqrtf(craft->quat.w * craft->quat.w + craft->quat.x * craft->quat.x +
                                       craft->quat.y * craft->quat.y + craft->quat.z * craft->quat.z);
                    if (inv < 1.0f) {
                        craft->quat.w *= inv;
                        craft->quat.x *= inv;
                        craft->quat.y *= inv;
                        craft->quat.z *= inv;
                    }
                    apply_spin_matrix(craft);
                    if (F5_PTR_GET(craft->model, ImpulseModelInst) != NULL) {
                        pose_to_mtx34_scaled(&F5_PTR_GET(F5_PTR_GET(craft->model, ImpulseModelInst)->xform_data, ImpulseXformBuf)->mtx_start, craft, craft->model_scale);
                    }
                }
                craft->impulses[i].active = 0;
                vec3_zero(&craft->impulses[i].delta);
            } else {
                vec3_add_scaled(&craft->vel, &craft->impulses[i].delta, dt);
            }
            ret = 1;
        }
    }
    return ret;
}

f32 ctrl_cfg_get_deadzone_x_mv(MoveCtrlAxisCfg *cfg) {
    return cfg->deadzone_x;
}

f32 ctrl_cfg_get_deadzone_y_mv(MoveCtrlAxisCfg *cfg) {
    return cfg->deadzone_y;
}

f32 ctrl_cfg_get_sens_x_mv(MoveCtrlAxisCfg *cfg) {
    return cfg->sens_x;
}

f32 ctrl_cfg_get_sens_y_mv(MoveCtrlAxisCfg *cfg) {
    return cfg->sens_y;
}

void craft_movement_noop(void) {
}
