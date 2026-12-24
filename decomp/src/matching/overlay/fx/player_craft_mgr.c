/* Merged Pure-C TU: overlay/fx/player_craft_mgr (11 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "craft_types.h"
#include "level_ids.h"
#include "bfn_vec3f.h"

typedef struct {
    u8 pad0[0xC];
    Vec3f forward;
    f32 up_x;
    f32 up_y;
} CraftOrientBasis;
typedef struct {
    u8 pad0[0x24];
    f32 step_dt;
    f32 prev_dt;
    u8 ctrl[2][0x88];
    f32 min_y;
    f32 max_y;
    s16 bonus_flags;
    u8 pad146[2];
    f32 stat_mults[2][12];
    s32 active_flags[2];
    s32 craft_slots[2];
    s32 actor_ids[2];
    s32 lives[2];
} PlayerCraftMgrInit;
typedef struct {
    u8 pad0[0x118];
    u32 type;
} PlayerCraftTypeInfo;
typedef struct {
    u8 pad0[0x20];
    f32 gravity;
    u8 pad24[0x18C];
    F5_PTR_CELL(PlayerCraftTypeInfo) sub;
} PlayerCraftGravMgr;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} CraftVec3;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;
typedef struct {
    f32 m[3][3];
} Mtx3x3;
typedef struct {
    u8 pad0[0x10];
    CraftVec3 pos;
#ifdef F5_HOST_PORT
    /* F5_HOST_PORT: craft_sample_ground_surface() writes a full 0x40-byte hit struct; N64 matches GCC 2.95.1's exact 0x30-byte local slot (padded by unused stack space), whereas x86-64 packs locals tightly and would overflow the stack without the extra 0x10 bytes. */
    u8 pad1C[0x24];
#else
    u8 pad1C[0x14];
#endif
} SurfHit;
typedef struct {
    u8 pad0[0xE];
    u16 vis_id;
    u8 pad10[0xC];
    F5_PTR_CELL(u8) transform_data;
} CraftModelNode;
typedef struct {
    f32 val;
    u8 pad4[0x14];
} CraftPushTimer;
typedef struct {
    CraftVec3 pos;          /* 0x000 */
    CraftVec3 forward;      /* 0x00C */
    CraftVec3 up;           /* 0x018 */
    CraftVec3 vel;          /* 0x024 */
    F5_PTR_CELL(CraftModelNode) node; /* 0x030 */
    f32 shield;         /* 0x034 */
    u8 pad38[0xC];
    CraftVec3 right;        /* 0x044 */
    CraftVec3 euler;        /* 0x050 */
    u8 pad5C[0xC];
    Quat quat;          /* 0x068 */
    u8 pad78[0x10];
    u8 engine_emitter[0x88];     /* 0x088 */
    u8 has_engine_snd;          /* 0x110 */
    u8 pad111[7];
    CraftVec3 ground_pos;   /* 0x118 */
    f32 ground_dist;    /* 0x124 */
    f32 ground_y;       /* 0x128 */
    CraftVec3 surf_norm;    /* 0x12C */
    u8 pad138[0x10];
    s32 ammo;           /* 0x148 */
    f32 ammo_timer;     /* 0x14C */
    f32 slerp_timer;    /* 0x150 */
    Quat target_quat;   /* 0x154 */
    u8 pad164[0x1DC];
    f32 model_scale;         /* 0x340 */
    u8 pad344[0x34];
    f32 timer378;       /* 0x378 */
    u8 pad37C[0x50];
    f32 timer3CC;       /* 0x3CC */
    u8 pad3D0[4];
    f32 fall_start_y;   /* 0x3D4 */
    f32 timer3D8;       /* 0x3D8 */
    u8 pad3DC[0x18];
    CraftPushTimer timers[5]; /* 0x3F4 */
    s32 engine_sfx_id;         /* 0x46C */
    f32 idle_timer;         /* 0x470 */
} PlayerCraftState;
typedef struct {
    CraftVec3 vec0;         /* 0x000 */
    CraftVec3 vecC;         /* 0x00C */
    CraftVec3 vec18;        /* 0x018 */
    f32 step_dt;          /* 0x024 */
    u8 pad28[0x44];
    F5_PTR_CELL(PlayerCraftState) craft; /* 0x06C */
    u8 pad70[0x78];
    u16 max_ammo;       /* 0x0E8 */
    u8 padEA[2];
    f32 max_shield;     /* 0x0EC */
    f32 shield_rate;    /* 0x0F0 */
    u8 padF4[4];
    f32 hover_min;      /* 0x0F8 */
    u8 padFC[0x24];
    u32 flags;          /* 0x120 */
} PlayerCraftSlot;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(PlayerCraftSlot) objs[2];
} PlayerCraftWorld;
typedef struct {
    f32 m[3][3];
} Mtx33;
typedef struct {
    u8 pad0[0xC];
    Vec3f forward;
    Vec3f up_vec;
} BasisVecPair;
typedef struct {
    u8 pad0[0x20];
    f32 gravity;
} PlayerCraftGravSetter;
typedef struct {
    u8 pad0[0x34];
    f32 shield;
} ShieldCraftState;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(ShieldCraftState) craft;
    u8 pad70[0x7C];
    f32 max_shield;
    f32 shield_rate;
    u8 padF4[0x2C];
    u32 flags;
} ShieldCraftSlot;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(ShieldCraftSlot) slots[2];
} ShieldCraftMgr;
typedef struct {
    u8 pad0[0x148];
    s32 ammo;
    f32 ammo_timer;
} AmmoCraftState;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(AmmoCraftState) craft;
    u8 pad70[0x78];
    u16 max_ammo;
    u8 padEA[0x36];
    u32 flags;
} AmmoCraftSlot;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(AmmoCraftSlot) slots[2];
} AmmoCraftMgr;

extern s32 g_player_ctrl_preset[2];
extern u8 g_current_level_id;
extern u8 g_is_indoor_sector_level;
extern u8 g_has_heightmap_terrain;
extern u8 g_is_cutscene_active;
extern f32 g_time_scale;
extern u8 g_camera_script_active;
extern u32 g_mission_flags;
extern s32 g_cam_free_mode_flag;
extern s32 g_player_craft_mgr[];

extern f32 math_scalar_util(f32);
extern f32 math_scalar_util_1(f32, f32);
extern f32 float_fmod_wrap(f32, f32);
extern f32 __cosf(f32);
extern f32 math_acos_via_asin_complement(f32);
extern f32 vec3_normalize(Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void quat_to_matrix_convert(Quat *, Mtx3x3 *);
extern void quat_slerp_step(Quat *, Quat *, f32, Quat *);
extern void pose_to_mtx34_scaled(void *, PlayerCraftState *, f32);
extern s32 sound_emitter_start_actor(void *, PlayerCraftState *, CraftVec3 *, s32);
extern void sound_player_engine_apply_reverb(u32);
extern f32 craft_sample_ground_surface(PlayerCraftState *, SurfHit *);
extern void player_craft_update_death(PlayerCraftWorld *, u32, f32);
extern void player_craft_speech_tick(PlayerCraftWorld *, f32);
extern void craft_read_flight_controls(PlayerCraftWorld *, u32);
extern void craft_update_turrets_weapons_cam(PlayerCraftWorld *, u32, f32);
extern void craft_update_bounds_and_return(PlayerCraftWorld *, u32, f32);
extern void craft_update_auto_level(PlayerCraftWorld *, u32, f32);
extern s32 craft_update_hangar_docking(PlayerCraftWorld *, u32, f32);
extern void craft_update_hover_and_gravity(PlayerCraftWorld *, u32, f32);
extern void craft_update_velocity_and_strafe(PlayerCraftWorld *, u32, f32);
extern void craft_integrate_orientation_and_ground(PlayerCraftWorld *, u32, f32);
extern void craft_movement_noop(PlayerCraftWorld *, u32);
extern void craft_coll_noop_frame(PlayerCraftWorld *, u32);
extern void craft_coll_slide_move(PlayerCraftWorld *, u32, f32);
extern void coll_clip_velocity(PlayerCraftWorld *, CraftVec3 *, CraftVec3 *, f32);
extern s32 sector_coll_slide_move(u16, PlayerCraftState *, CraftVec3 *, u16 *, f32, void *, s32);
extern s32 player_craft_destroy();
extern void sincos_rotate_buffer_apply(Mtx33 *, f32);
extern void rot_matrix_angle_fill_b(Mtx33 *, f32);
extern void math_scalar_util_4(Mtx33 *, Vec3f *, Vec3f *);
void player_craft_reset_gravity(PlayerCraftGravMgr *mgr);

extern void vec3_cross(void *, void *, void *);
extern void ctrl_cfg_apply_for_craft(void *, s32);

void mtx33_to_euler_deg(Mtx3x3 *mtx, Vec3f *euler_out) {
    f32 pitch_rad;
    f32 pitch_wrap;
    f32 yaw_wrap;
    f32 roll_wrap;
    f32 roll_rad;
    f32 pitch_deg;
    f32 yaw_deg;
    f32 roll_deg;
    f32 yaw_rad;

    pitch_rad = math_scalar_util(mtx->m[1][2]);
    if (__cosf(pitch_rad) == 0.0f) {
        yaw_rad = 0.0f;
        roll_rad = math_scalar_util_1(mtx->m[0][1], mtx->m[0][0]);
    } else {
        yaw_rad = math_scalar_util_1(-mtx->m[0][2], mtx->m[2][2]);
        roll_rad = math_scalar_util_1(-mtx->m[1][0], mtx->m[1][1]);
    }
    pitch_wrap = float_fmod_wrap((pitch_rad * RAD2DEG_F) + 180.0f, 360.0f);
    if (pitch_wrap < 0.0f) {
        pitch_deg = pitch_wrap + 180.0f;
    } else {
        pitch_deg = pitch_wrap - 180.0f;
    }
    euler_out->x = -pitch_deg;
    yaw_wrap = float_fmod_wrap((yaw_rad * RAD2DEG_F) + 180.0f, 360.0f);
    if (yaw_wrap < 0.0f) {
        yaw_deg = yaw_wrap + 180.0f;
    } else {
        yaw_deg = yaw_wrap - 180.0f;
    }
    euler_out->y = -yaw_deg;
    roll_wrap = float_fmod_wrap((roll_rad * RAD2DEG_F) + 180.0f, 360.0f);
    if (roll_wrap < 0.0f) {
        roll_deg = roll_wrap + 180.0f;
    } else {
        roll_deg = roll_wrap - 180.0f;
    }
    euler_out->z = -roll_deg;
}

void craft_compute_bank_and_pitch_deg(CraftOrientBasis *basis, Vec3f *up_vec, f32 *out_dot, f32 *out_bank_deg, f32 *out_pitch_deg) {

    Vec3f level_up;
    Vec3f level_right;
    Vec3f horiz_fwd;
    Vec3f *level_up_ptr;
    Vec3f *level_right_ptr;
    Vec3f *fwd_ptr;
    f32 up_dot;
    f32 bank_deg;
    f32 pitch_deg;
    f32 fwd_dot;

    level_up_ptr = &level_up;
    level_right_ptr = &level_right;
    fwd_ptr = &basis->forward;
    level_up.x = 0.0f;
    level_up_ptr->z = 0.0f;
    level_up_ptr->y = 1.0f;
    vec3_cross(level_right_ptr, level_up_ptr, fwd_ptr);
    vec3_normalize(level_right_ptr);
    vec3_cross(level_up_ptr, fwd_ptr, level_right_ptr);
    vec3_normalize(level_up_ptr);
    up_dot = three_component_dot_product(up_vec, level_up_ptr);
    *out_dot = up_dot;
    bank_deg = float_fmod_wrap(((math_scalar_util(up_dot) * 180.0f) / PI_F) + 180.0f, 360.0f);
    if (bank_deg < 0.0f) {
        bank_deg += 180.0f;
    } else {
        bank_deg -= 180.0f;
    }
    *out_bank_deg = bank_deg;
    if (basis->up_y < 0.0f) {
        *out_bank_deg = ((*out_dot > 0.0f) ? 180.0f : -180.0f) - bank_deg;
    }
    if (fabsf(basis->forward.y) < 0.99f) {
        horiz_fwd.y = 0.0f;
        horiz_fwd.x = basis->forward.x;
        horiz_fwd.z = basis->forward.z;
        vec3_normalize(&horiz_fwd);
        fwd_dot = three_component_dot_product(&horiz_fwd, &basis->forward);
    } else {
        fwd_dot = 0.0f;
    }
    pitch_deg = float_fmod_wrap((math_acos_via_asin_complement(fwd_dot) * RAD2DEG_F) + 180.0f, 360.0f);
    if (pitch_deg < 0.0f) {
        pitch_deg += 180.0f;
    } else {
        pitch_deg -= 180.0f;
    }
    *out_pitch_deg = pitch_deg;
    if (basis->forward.y > 0.0f) {
        *out_pitch_deg = -pitch_deg;
    }
}

void player_craft_mgr_init(PlayerCraftMgrInit *mgr) {

    u32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        mgr->craft_slots[i] = 0;
        mgr->actor_ids[i] = 0xFFFF;
        ctrl_cfg_apply_for_craft(mgr->ctrl[i], 0);
        g_player_ctrl_preset[i] = 0;
        for (j = 0; j < 12; j++) {
            mgr->stat_mults[i][j] = 1.0f;
        }
        mgr->bonus_flags = 0;
        mgr->active_flags[i] = 0;
        mgr->lives[i] = 10;
    }
    player_craft_reset_gravity(mgr);
    mgr->step_dt = 0.1f;
    mgr->prev_dt = 0.1f;
    mgr->max_y = 99999.0f;
    mgr->min_y = -255.0f;
}

void player_craft_reset_gravity(PlayerCraftGravMgr *mgr) {
    PlayerCraftTypeInfo *sub = F5_PTR_GET(mgr->sub, PlayerCraftTypeInfo);

    if (sub != NULL) {
        switch (sub->type) {
        case CRAFT_FLASH_SPEEDER:
            if (g_is_indoor_sector_level != 0) {
                mgr->gravity = 2.0f;
                return;
            }
            mgr->gravity = 9.0f;
            return;
        case CRAFT_STAP:
            mgr->gravity = 13.0f;
            return;
        case CRAFT_GIAN_SPEEDER:
            if (g_is_indoor_sector_level != 0) {
                mgr->gravity = 3.0f;
                return;
            }
            mgr->gravity = 10.0f;
            return;
        case CRAFT_AAT_TANK:
            mgr->gravity = 40.0f;
            return;
        }
    }
    if (g_is_indoor_sector_level != 0) {
        mgr->gravity = 7.0f;
        return;
    }
    switch (g_current_level_id) {
    case LEVEL_GLACIAL_GRAVE:
    case LEVEL_ANDREVEA_RIVER:
        mgr->gravity = 9.0f;
        return;
    case LEVEL_SANCTUARY:
        mgr->gravity = 30.0f;
        return;
    default:
        mgr->gravity = 30.0f;
        return;
    }
}

static inline s32 has_flag(u32 flags, u32 mask) {
    return (flags & mask) == mask;
}

static inline PlayerCraftSlot *get_obj(PlayerCraftWorld *w, u32 idx) {
    if (idx >= 2) {
        return NULL;
    }
    return F5_PTR_GET(w->objs[idx], PlayerCraftSlot);
}

static inline void update_ground(PlayerCraftWorld *w, u32 idx) {
    PlayerCraftState *c = F5_PTR_GET(get_obj(w, idx)->craft, PlayerCraftState);
    SurfHit hit;
    c->ground_dist = craft_sample_ground_surface(c, &hit);
    c->ground_pos = hit.pos;
}

static inline s32 is_zero_vec(CraftVec3 *v) {
    f32 eps = 0.0001f;
    if (fabsf(v->x) < eps && fabsf(v->y) < eps && fabsf(v->z) < eps) {
        return 1;
    }
    return 0;
}

static inline void move_craft(PlayerCraftState *c, CraftVec3 *delta) {
    if (!is_zero_vec(delta)) {
        if (g_is_indoor_sector_level == 0) {
            c->pos.x += delta->x;
            c->pos.y += delta->y;
            c->pos.z += delta->z;
        } else {
            CraftVec3 np = c->pos;
            np.x += delta->x;
            np.y += delta->y;
            np.z += delta->z;
            sector_coll_slide_move(F5_PTR_GET(c->node, CraftModelNode)->vis_id, c, &np, &F5_PTR_GET(c->node, CraftModelNode)->vis_id, 0, 0, 1);
            c->pos = np;
        }
    }
}

static inline void regen_shield(PlayerCraftWorld *w, u32 idx, f32 dt) {
    PlayerCraftSlot *obj = get_obj(w, idx);
    PlayerCraftState *c = F5_PTR_GET(get_obj(w, idx)->craft, PlayerCraftState);
    if ((obj->flags & 0x40) == 0) {
        return;
    }
    if (has_flag(obj->flags, 0x100000)) {
        return;
    }
    if (has_flag(obj->flags, 0x80000)) {
        return;
    }
    if (c->shield != obj->max_shield) {
        c->shield += obj->shield_rate * dt;
        if (c->shield > obj->max_shield) {
            c->shield = obj->max_shield;
        }
    }
}

static inline void regen_ammo(PlayerCraftWorld *w, u32 idx, f32 dt) {
    PlayerCraftSlot *obj = get_obj(w, idx);
    PlayerCraftState *c = F5_PTR_GET(get_obj(w, idx)->craft, PlayerCraftState);
    if ((obj->flags & 0x80) == 0 || has_flag(obj->flags, 0x100000) || has_flag(obj->flags, 0x80000) || c->ammo >= obj->max_ammo) {
        c->ammo_timer = 30.0f;
        return;
    }
    c->ammo_timer -= dt;
    if (c->ammo_timer <= 0.0f) {
        c->ammo++;
        c->ammo_timer = 30.0f;
    }
}

static inline void apply_quat(PlayerCraftState *craft, Quat *q) {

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
    craft->forward.x = mtx.m[0][2];
    craft->forward.y = mtx.m[1][2];
    craft->forward.z = mtx.m[2][2];
    vec3_normalize(&craft->forward);
    craft->up.x = mtx.m[0][1];
    craft->up.y = mtx.m[1][1];
    craft->up.z = mtx.m[2][1];
    vec3_normalize(&craft->up);
    vec3_cross(&craft->right, &craft->up, &craft->forward);
    vec3_normalize(&craft->right);
    mtx33_to_euler_deg(&mtx, &craft->euler);
    if (F5_PTR_GET(craft->node, CraftModelNode) != NULL) {
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(craft->node, CraftModelNode)->transform_data, u8) + 4, craft, craft->model_scale);
    }
}

void player_craft_update(PlayerCraftWorld *mgr, u32 player_idx, f32 dt) {
    if (g_is_cutscene_active != 0) {
        return;
    }
    if (g_camera_script_active != 0) {
        return;
    }
    if (g_time_scale > 0.0f) {
        return;
    }
    if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
        return;
    }
    {
        PlayerCraftSlot *obj = F5_PTR_GET(mgr->objs[player_idx], PlayerCraftSlot);
        PlayerCraftState *craft = F5_PTR_GET(obj->craft, PlayerCraftState);

        obj->vec0.x = obj->vec0.y = obj->vec0.z = 0.0f;
        obj->vecC.x = obj->vecC.y = obj->vecC.z = 0.0f;
        obj->vec18.x = obj->vec18.y = obj->vec18.z = 0.0f;
        obj->step_dt = 0.0f;

        if (craft_update_hangar_docking(mgr, player_idx, dt) != 0) {
            update_ground(mgr, player_idx);
            if (g_is_indoor_sector_level != 0 || g_has_heightmap_terrain != 0) {
                if (craft->ground_y - craft->pos.y < obj->hover_min) {
                    craft->pos.y = craft->ground_y - obj->hover_min;
                }
            }
            return;
        }

        if (has_flag(obj->flags, 0x100000) || has_flag(obj->flags, 0x80000)) {
            player_craft_update_death(mgr, player_idx, dt);
            update_ground(mgr, player_idx);
            return;
        }

        if (g_cam_free_mode_flag != 0) {
            craft_update_bounds_and_return(mgr, player_idx, dt);
            return;
        }

        craft->slerp_timer -= dt;
        if (craft->slerp_timer < 0.0f) {
            craft->slerp_timer = 0.0f;
        }

        if (craft->slerp_timer > 0.0f) {
            Quat q;
            quat_slerp_step(&craft->quat, &craft->target_quat, 0.1f, &q);
            apply_quat(craft, &q);
        }

        craft->timer378 -= dt;
        if (craft->timer378 < 0.0f) {
            craft->timer378 = 0.0f;
        }
        craft->timer3CC -= dt;
        if (craft->timer3CC < 0.0f) {
            craft->timer3CC = 0.0f;
        }
        craft->timer3D8 -= dt;
        if (craft->timer3D8 < 0.0f) {
            craft->timer3D8 = 0.0f;
        }

        player_craft_speech_tick(mgr, dt);

        if (craft->has_engine_snd == 0) {
            if (craft->engine_sfx_id != -1) {
                sound_emitter_start_actor(&craft->engine_emitter, craft, &craft->up, craft->engine_sfx_id);
                craft->has_engine_snd = 1;
            }
        }

        {
            u32 i;
            for (i = 0; i < 5; i++) {
                craft->timers[i].val -= dt;
                if (craft->timers[i].val <= 0.0f) {
                    craft->timers[i].val = 0.0f;
                }
            }
        }

        regen_shield(mgr, player_idx, dt);
        regen_ammo(mgr, player_idx, dt);

        craft_read_flight_controls(mgr, player_idx);
        craft_update_bounds_and_return(mgr, player_idx, dt);
        craft_movement_noop(mgr, player_idx);
        craft_update_auto_level(mgr, player_idx, dt);
        craft_update_velocity_and_strafe(mgr, player_idx, dt);
        craft_update_hover_and_gravity(mgr, player_idx, dt);
        craft_integrate_orientation_and_ground(mgr, player_idx, dt);
        craft_coll_slide_move(mgr, player_idx, dt);
        craft_coll_noop_frame(mgr, player_idx);

        update_ground(mgr, player_idx);

        if (g_is_indoor_sector_level != 0 || g_has_heightmap_terrain != 0) {
            if (!has_flag(obj->flags, 0x100) && !has_flag(obj->flags, 0x20000000)) {
                f32 gy = craft->ground_y;
                f32 py = craft->pos.y;
                f32 hm = obj->hover_min;
                if (gy - py < hm) {
                    CraftVec3 delta;
                    delta.x = 0.0f;
                    delta.y = (gy - hm) - py;
                    delta.z = 0.0f;
                    move_craft(craft, &delta);
                    if (!has_flag(obj->flags, 0x10000)) {
                        CraftVec3 neg = craft->surf_norm;
                        neg.x = -neg.x;
                        neg.y = -neg.y;
                        neg.z = -neg.z;
                        coll_clip_velocity(mgr, &craft->vel, &neg, 1.0f);
                    }
                }
            }
        }

        if (g_is_indoor_sector_level == 0) {
            if (has_flag(obj->flags, 8) && !has_flag(obj->flags, 0x100) && !has_flag(obj->flags, 0x04000000) &&
                !has_flag(obj->flags, 0x10000) && !has_flag(obj->flags, 0x40000000)) {
                if (F5_PTR_GET(get_obj(mgr, player_idx)->craft, PlayerCraftState)->surf_norm.y <= 0.8f || craft->ground_y - craft->pos.y > 20.0f) {
                    PlayerCraftState *c0 = F5_PTR_GET(F5_PTR_GET(mgr->objs[0], PlayerCraftSlot)->craft, PlayerCraftState);
                    obj->flags |= 0x04000000;
                    c0->fall_start_y = c0->pos.y;
                }
            }
        }

        craft_update_turrets_weapons_cam(mgr, player_idx, dt);

        if (craft->has_engine_snd != 0) {
            sound_player_engine_apply_reverb(player_idx);
        }

        if (has_flag(obj->flags, 0x40000)) {
            craft->idle_timer = 0.0f;
        } else {
            craft->idle_timer += dt;
        }
    }
}

void player_craft_mgr_lifecycle(s32 is_init, s32 slot_mask) {

    s32 *ctrl_cfg;
    s32 remaining;
    u32 player_idx;

    if (slot_mask == INVALID_IDX_U16) {
        if (is_init != 0) {
            s32 *base = g_player_craft_mgr;
            ctrl_cfg = base + 0xB;
            remaining = 1;
            do {
                ctrl_cfg_apply_for_craft(ctrl_cfg, 0);
                remaining -= 1;
                ctrl_cfg += 0x22;
            } while (remaining != -1);
            player_craft_mgr_init(base);
            return;
        }
        {
            s32 *base = g_player_craft_mgr;
            player_idx = 0;
            do {
                player_craft_destroy(base, player_idx);
                player_idx += 1;
            } while (player_idx < 2U);
        }
    }
}

void craft_basis_to_euler_deg(BasisVecPair *basis, Vec3f *euler_out) {
    Vec3f rot_fwd;
    Vec3f rot_up;
    Mtx33 mtx;
    f32 yaw;
    f32 pitch;

    yaw = math_scalar_util_1(basis->forward.x, basis->forward.z) * RAD2DEG_F;
    euler_out->y = yaw;
    rot_matrix_angle_fill_b(&mtx, -yaw);
    math_scalar_util_4(&mtx, &basis->forward, &rot_fwd);
    math_scalar_util_4(&mtx, &basis->up_vec, &rot_up);
    rot_fwd.x = 0.0f;
    pitch = math_scalar_util_1(rot_fwd.y, rot_fwd.z) * RAD2DEG_F;
    euler_out->x = -pitch;
    sincos_rotate_buffer_apply(&mtx, pitch);
    math_scalar_util_4(&mtx, &rot_up, &rot_fwd);
    if (rot_fwd.y >= 0.0f) {
        euler_out->z = 0.0f;
    } else {
        euler_out->z = 180.0f;
        euler_out->x = -euler_out->x;
        euler_out->y = -euler_out->y;
    }
}

void player_craft_set_gravity(PlayerCraftGravSetter *mgr, f32 gravity) {
    mgr->gravity = gravity;
}

static inline ShieldCraftSlot *get_slot(ShieldCraftMgr *obj, u32 idx) {
    if (idx >= 2) {
        return NULL;
    }
    return F5_PTR_GET(obj->slots[idx], ShieldCraftSlot);
}

void player_craft_regen_shield(ShieldCraftMgr *mgr, u32 player_idx, f32 dt) {
    ShieldCraftSlot *slot = get_slot(mgr, player_idx);
    ShieldCraftState *sub = F5_PTR_GET(get_slot(mgr, player_idx)->craft, ShieldCraftState);

    if ((slot->flags & 0x40) == 0) {
        return;
    }
    if (has_flag(slot->flags, 0x100000)) {
        return;
    }
    if (has_flag(slot->flags, 0x80000)) {
        return;
    }
    if (sub->shield != slot->max_shield) {
        sub->shield += slot->shield_rate * dt;
        if (sub->shield > slot->max_shield) {
            sub->shield = slot->max_shield;
        }
    }
}

static inline AmmoCraftSlot *get_slot_u9(AmmoCraftMgr *obj, u32 idx) {
    if (idx >= 2) {
        return NULL;
    }
    return F5_PTR_GET(obj->slots[idx], AmmoCraftSlot);
}

void player_craft_regen_ammo(AmmoCraftMgr *mgr, u32 player_idx, f32 dt) {
    AmmoCraftSlot *slot = get_slot_u9(mgr, player_idx);
    AmmoCraftState *sub = F5_PTR_GET(get_slot_u9(mgr, player_idx)->craft, AmmoCraftState);

    if ((slot->flags & 0x80) == 0 || has_flag(slot->flags, 0x100000) || has_flag(slot->flags, 0x80000) || sub->ammo >= slot->max_ammo) {
        sub->ammo_timer = 30.0f;
        return;
    }
    sub->ammo_timer -= dt;
    if (sub->ammo_timer <= 0.0f) {
        sub->ammo++;
        sub->ammo_timer = 30.0f;
    }
}

void player_craft_mgr_startup(void) {
    player_craft_mgr_lifecycle(1, 0xFFFF);
}

void player_craft_mgr_shutdown(void) {
    player_craft_mgr_lifecycle(0, 0xFFFF);
}
