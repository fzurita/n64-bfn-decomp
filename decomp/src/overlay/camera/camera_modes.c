/* Merged Pure-C TU: overlay/rs3d/camera_modes (40 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

typedef enum CamCutsceneStyle {
    CAM_STYLE_FLYBY      = 1,
    CAM_STYLE_DEATH_ORBIT = 2
} CamCutsceneStyle;

enum {
    CTRL_AXIS_STICK_X           = F5_PAD_AXIS_X,
    CTRL_AXIS_STICK_Y           = F5_PAD_AXIS_Y,
    PLAYER_FLAG_ORBIT_ACTIVE    = 0x00800000,
    PLAYER_FLAG_ORBIT_RETURNING = 0x02000000
};


typedef struct {
    Vec3f v;
    u8 pad[0x34];
} Vec3Pad;

typedef struct {
    Vec3f v;
    u8 pad[0x74];
} Vec3Pad80;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;

typedef struct {
    Quat q;
    u8 pad[0x30];
} QuatPad;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} Mtx34;

typedef struct {
    Mtx34 m;
    u8 pad[0x10];
} Mtx34Pad;

typedef struct {
    f32 m[12];
    u8 pad[0x10];
} Mtx34FlatPad;

typedef struct {
    Vec3f r0;
    Vec3f r1;
    Vec3f r2;
    s32 tx;
    s32 ty;
    s32 tz;
} Mtx34i;

typedef struct {
    Mtx34i m;
    u8 pad[0x10];
} Mtx34iPad;

typedef struct {
    f32 m[4][3];
} Mtx43;

typedef struct {
    f32 m[4][4];
} Mtx44;

typedef struct {
    f32 m[3][3];
    u8 pad[0x1C];
} Mat3x3Pad;

typedef struct {
    u8 pad00[0x1C];
    f32 t;
    u8 pad20[0x0C];
    u16 hit_sector;
    u8 pad2E[0x12];
} HitInfo;

typedef struct {
    u16 buttons;
    s8 stick_x;
    s8 stick_y;
    u8 mode;
    u8 pad5;
} PadState;

typedef struct {
    u8 pad00[0x04];
    u32 flags04;
    u8 pad08[0x08];
    u8 game_paused;
} SaveState;

typedef struct {
    u8 pad00[0x18];
    s32 axis_mode;    /* 0x18 */
    u32 pos_btn;      /* 0x1C */
    u32 neg_btn;      /* 0x20 */
    f32 btn_val;      /* 0x24 */
    u32 boost_btn;    /* 0x28 */
    u32 brake_btn1;   /* 0x2C */
    u32 brake_btn2;   /* 0x30 */
    u8 pad34[0x14];
    u32 cam_btn;      /* 0x48 */
    u8 pad4C[0x18];
    s32 has_stick;    /* 0x64 */
    u8 pad68[0x04];
    s32 is_inverted;  /* 0x6C */
    f32 deadzone_x;   /* 0x70 */
    f32 deadzone_y;   /* 0x74 */
    u8 pad78[0x08];
    f32 sens_x;       /* 0x80 */
    f32 sens_y;       /* 0x84 */
} CtrlBinding;

typedef struct {
    u8 pad00[0x0E];
    u16 sector_id;
} ModelRes;

typedef struct {
    u8 pad00[0x08];
    F5_PTR_CELL(Mtx34) pose;
    F5_PTR_CELL(ModelRes) hob_inst;
} EntObj;

typedef struct {
    u8 pad00[0x14];
    u16 sector_id;
    u8 pad16[0x06];
} CamActorEntry;

typedef struct {
    Mtx34 mtx;                  /* 0x00 */
    F5_PTR_CELL(ModelRes) res;  /* 0x30 */
    u8 pad34[0x1C];
    f32 pitch_angle;            /* 0x50 */
    u8 pad54[0x14];
    Quat quat;                  /* 0x68 */
    f32 cur_speed;              /* 0x78 */
    f32 throttle_ratio;         /* 0x7C */
    u8 pad80[0x98];
    f32 ground_norm_x;          /* 0x118 */
    f32 ground_norm_y;          /* 0x11C */
    f32 ground_norm_z;          /* 0x120 */
    u8 pad124[0x208];
    s32 orbit_craft_id;         /* 0x32C */
    u8 pad330[0x38];
    f32 max_pitch_angle;        /* 0x368 */
#ifdef PC_PORT
    /* PC_PORT: cam_mode_flags / saved_cam_mode is stored as a 32-bit s32 at +0x374 (see
     * camera_core.c and craft_lifecycle.c). N64 R4300 is big-endian, so GCC 2.95.1 folded
     * (u8)saved_cam_mode into lbu at +0x377. On little-endian x86-64, +0x377 is the MSB (0),
     * restoring CAM_MODE_FREE (0) on camera transitions; read the LSB at +0x374. */
    u8 pad36C[0x08];
    u8 saved_mode_byte;         /* 0x374 */
    u8 pad375[0x03];
#else
    u8 pad36C[0x0B];
    u8 saved_mode_byte;         /* 0x377 */
#endif
    u8 pad378[0x04];
    Mtx34 orbit_mtx;            /* 0x37C */
    u8 pad3AC[0x2C];
    f32 idle_orbit_timer;       /* 0x3D8 */
} ShipSub;

typedef struct {
    u8 pad_00[0x30];
    F5_PTR_CELL(void) model;                  /* 0x30 */
    u8 pad_34[0x2D4];
    u8 bone_8;                  /* 0x308 */
    u8 pad_309;                 /* 0x309 */
    u8 bone_def;                /* 0x30A */
    u8 bone_5;                  /* 0x30B */
} CamTurretObjData;

typedef struct {
    u8 pad_00[0x3D8];
    s32 idle_orbit_timer;
} CamTurretPlayerSub;

typedef struct {
    u8 pad00[0x58];
    f32 body_height;            /* 0x58 */
    u8 pad5C[0x10];
    F5_PTR_CELL(ShipSub) sub;   /* 0x6C */
    f32 boost_speed_thresh;     /* 0x70 */
    f32 max_speed;              /* 0x74 */
    f32 cur_speed;              /* 0x78 */
    u8 pad7C[0x9C];
    s32 type;                   /* 0x118 */
    u8 pad11C[0x04];
    u32 flags;                  /* 0x120 */
} PlayerObj;

typedef struct {
    u8 pad00[0x2C];
    CtrlBinding bindings[2];          /* 0x2C, stride 0x88 -> ends at 0x13C */
    u8 pad13C[0x74];
    F5_PTR_CELL(PlayerObj) players[2]; /* 0x1B0 */
    s32 ids[2];                       /* 0x1B8 */
} CamPlayerMgr;

typedef struct {
    Mtx34 mtx;                  /* 0x00 */
    u8 pad30[0x8C];
    Quat quat;                  /* 0xBC */
    u8 padCC[0x04];
    u8 mode;                    /* 0xD0 */
    u8 padD1[0x0B];
    Vec3f base_offset;          /* 0xDC */
    Vec3f look_offset;          /* 0xE8 */
    Vec3f idle_offset;          /* 0xF4 */
    Vec3f boost_offset;         /* 0x100 */
    Vec3f accel_offset;         /* 0x10C */
    Vec3f decel_offset;         /* 0x118 */
    f32 offset_hold_timer;      /* 0x124 */
    s32 boost_settled;          /* 0x128 */
    f32 pitch_angle;            /* 0x12C */
    f32 zoom_dist;              /* 0x130 */
    f32 orbit_speed;            /* 0x134 */
    u8 pad138[0x08];
    f32 prev_dt;                /* 0x140 */
    Vec3f prev_target_pos;      /* 0x144 */
    s32 target_id;              /* 0x150 */
    u8 pad154[0x0C];
    f32 coll_radius;            /* 0x160 */
    f32 occluded_timer;         /* 0x164 */
    f32 zoom_scale;             /* 0x168 */
    f32 look_ramp_dur;          /* 0x16C */
    f32 look_ramp_t;            /* 0x170 */
    u16 sector_id;              /* 0x174 */
    u8 pad176[0x02];
    s32 roll_blend;             /* 0x178 */
    F5_PTR_CELL(PadState) input; /* 0x17C */
} CamObj;

typedef void (*CamModeUpdateFn)(void);

typedef struct {
    Mtx34 mtx;              /* 0x00..0x2F */
    u8 pad_30[0xBC - 0x30];
    f32 quat_w;
    f32 quat_x;
    f32 quat_y;
    f32 quat_z;
    u8 pad_CC[0xD4 - 0xCC];
    f32 aspect_scale;
    f32 fov;
    Vec3f pos_offset;
    Vec3f look_offset;
    u8 pad_F4[0x12C - 0xF4];
    f32 pitch_angle;
    f32 zoom_dist;
    f32 cur_speed;
    f32 max_speed;
    f32 accel_limit;
    f32 prev_dt;
    u8 pad_144[0x150 - 0x144];
    s32 target_id;
    f32 bank_angle;
    f32 bank_blend;
    u8 pad_15C[0x160 - 0x15C];
    f32 coll_radius;
    f32 occluded_timer;
    u8 pad_168[0x16C - 0x168];
    f32 look_ramp_dur;
    f32 look_ramp_t;
    u8 pad_174[0x178 - 0x174];
    f32 roll_blend;
    F5_PTR_CELL(void) pad_ptr;
    F5_FPTR_CELL(CamModeUpdateFn) update_fn;
} CamInit;

typedef struct {
    Mtx34 mtx;              /* 0x00..0x2F */
    u8 pad_30[0xBC - 0x30];
    f32 quat_w;
    f32 quat_x;
    f32 quat_y;
    f32 quat_z;
    u8 pad_CC[0xD4 - 0xCC];
    f32 aspect_scale;
    f32 fov;
    Vec3f pos_offset;
    u8 pad_E8[0x12C - 0xE8];
    f32 pitch_angle;
    f32 zoom_dist;
    f32 cur_speed;
    f32 max_speed;
    f32 accel_limit;
    s32 prev_dt;
    u8 pad_144[0x150 - 0x144];
    s32 target_id;
    s32 bank_angle;
    f32 bank_blend;
    u8 pad_15C[0x160 - 0x15C];
    f32 coll_radius;
    s32 occluded_timer;
    u8 pad_168[0x178 - 0x168];
    f32 roll_blend;
    F5_PTR_CELL(void) pad_ptr;
    F5_FPTR_CELL(CamModeUpdateFn) update_fn;
} CamInitIntZero;

typedef struct {
    u8 pad_00[0xCC];
    u32 flags;                  /* 0xCC */
    u8 state;                   /* 0xD0 */
    u8 pad_d1[0x150 - 0xD1];
    s32 target_id;              /* 0x150 */
    u8 pad_154[0x178 - 0x154];
    f32 roll_blend;             /* 0x178 */
    u8 pad_17c[0x254 - 0x17C];
    u32 prev_flags;             /* 0x254 */
    u8 pad_258[0x310 - 0x258];
} CamSlotPair;

typedef struct CamSlotEntry {
    u8 pad_00[0xCC];
    s32 flags;                  /* 0xCC */
    u8 mode;                    /* 0xD0 */
    u8 pad_D1[0x134 - 0xD1];
    f32 cur_speed;              /* 0x134 */
    u8 pad_138[0x178 - 0x138];
    f32 roll_blend;             /* 0x178 */
    u8 pad_17C[0xC];
} CamSlotEntry;

typedef struct {
    s32 words[0x188 / 4];
} CamCutsceneSlotCopy;

typedef struct {
    CamCutsceneSlotCopy sub;
    u8 pad_188[0x310 - 0x188];
} CamCutscenePairCopy;

typedef struct {
    u8 pad_00[0x10];
    Vec3f vec;
} CamDeathDirArg;

typedef struct CamState CamState;
typedef void (*CamStateUpdateFn)(CamState *, f32, s32);
struct CamState {
    Mtx34 mtx;             /* 0x00..0x2F */
    u8 pad_30[0xDC - 0x30];
    Vec3f offset;               /* 0xDC */
    u8 pad_e8[0xF4 - 0xE8];
    Vec3f pos;                  /* 0xF4 */
    u8 pad_100[0x134 - 0x100];
    f32 cur_speed;              /* 0x134 */
    u8 pad_138[0x178 - 0x138];
    f32 roll_blend;             /* 0x178 */
    u8 pad_17c[0x180 - 0x17C];
    CamStateUpdateFn update_fn; /* 0x180 */
    u8 pad_184[0x1C0 - 0x184];
};

extern Mtx34 k_cam_identity_pose;
extern u8 g_is_indoor_sector_level;
extern SaveState g_game_ctx;
extern u8 g_game_paused;
extern F5_PTR_CELL(CamActorEntry) g_actor_entries;
extern u8 g_current_level_id;
extern f32 g_inactivity_timer;
extern s32 g_cam_blend_active_flags;
extern CamCutsceneSlotCopy g_active_cameras[];
extern s32 g_cam_free_mode_flag;

extern f32 math_acos_via_asin_complement(f32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern void quat_multiply(Quat *, Quat *, Quat *);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern s32 camera_try_move(CamObj *, Vec3f *, s32);
extern void camera_slerp_look_at_leveled(CamObj *, CamObj *, Mtx34 *, f32, f32, Quat *);
extern void camera_track_pose_roll_damped(CamObj *, Mtx34 *, s32);
extern s32 camera_indoor_ray_clear(CamObj *, Vec3f *);
extern void sound_listener_snap_to_camera(void);
extern s32 sector_coll_sphere_sweep(u16, Vec3f *, Vec3f *, f32, HitInfo *, s32);
extern void mtx34_transform_point(Mtx34 *, Vec3f *, Vec3f *);
extern void hob_inst_get_hardpoint_indexed(void *, s32, s32, s32 *, Mtx34 *, void *, s32);
extern s32 world_coll_sphere_sweep(u16, s32, void *, void *, f32, void *, s32);
extern s32 fx_rand_int(void);
extern f32 vec3_normalize(Vec3f *);
extern void camera_force_player_mode(u32, u8, s32);
extern void quat_from_cardinal_axis_angle(Quat *, s32, f32);
extern f32 fcos(f32);
extern f32 fsin(f32);
void camera_mode_chase_update(CamObj *cam, f32 dt, s32 init_flag);
void camera_mode_cockpit_update(CamObj *cam, f32 dt, s32 init_flag);
void camera_mode_turret_update(CamObj *cam, f32 dt, s32 init_flag);
void camera_exit_orbit_mode(u32 pair_idx);
f32 ctrl_binding_is_inverted(CtrlBinding *binding, void *pad_ctx);
f32 ctrl_binding_get_deadzone_x(CtrlBinding *binding);
f32 ctrl_binding_get_deadzone_y(CtrlBinding *binding);
f32 ctrl_binding_get_sens_x(CtrlBinding *binding);
f32 ctrl_binding_get_sens_y(CtrlBinding *binding);
void camera_mode_cutscene_update(CamObj *cam);

typedef union CameraSlotsUnion {
    CamSlotPair pairs[1];
    CamSlotEntry slots[1][2];
    CamCutscenePairCopy cutscene_copy_slots[1];
} CameraSlotsUnion;

extern CameraSlotsUnion g_camera_slots;

extern void matrix_scatter_copy_orthonormalize(void *, void *);
extern void basis_orthonormalize(F5_RET_ABI(void *, s32));
extern void quat_rotate_vector(void *, void *, void *);
extern u8 g_pad_slots[];
extern u32 g_player_craft_mgr[];
extern void matrix_to_quat(void *, void *);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void camera_clamp_above_terrain(s32, void *);
extern s32 camera_follow_target_smooth(void *, void *, f32, f32, s32);
extern void camera_slerp_look_at_pose(void *, void *, f32, void *);
extern f32 world_get_ground_height(void *, u16, void *);
extern void *actor_get_entry(u32);
extern void camera_update_sector(void *);
extern void static_obj_get_pose(u32, s32);
extern void camera_init_mode(void *, u8, s32);
extern void camera_transition_to(s32, void *, f32);
extern F5Ptr32 g_player_ship;
extern u32 g_mission_flags;

static __inline__ f32 vec3_len_v118(Vec3f *v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ f32 vec3_dot_v116(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void mtx43_decompose_pos_euler(Mtx43 *src_mtx, Vec3f *out_pos, Vec3f *out_euler) {

    Vec3Pad vx;
    Vec3Pad vz;
    Vec3Pad vp;
    Mtx44 mtx;
    f32 len;
    f32 len2;
    f32 d;

    out_pos->x = src_mtx->m[3][0];
    out_pos->y = src_mtx->m[3][1];
    out_pos->z = src_mtx->m[3][2];

    matrix_scatter_copy_orthonormalize(&mtx, src_mtx);

    vx.v.x = src_mtx->m[0][0];
    vx.v.y = src_mtx->m[1][0];
    vx.v.z = src_mtx->m[2][0];

    vz.v.x = mtx.m[0][3];
    vz.v.y = 0.0f;
    vz.v.z = mtx.m[1][1];

    len = vec3_len_v118(&vz.v);
    if (len < 0.001f) {
        d = math_acos_via_asin_complement(-vx.v.x) * RAD2DEG_F;
        if ((vx.v.z > 0.0f) == (mtx.m[1][0] > 0.0f)) {
            d = -d;
        }
        out_euler->z = d;
        out_euler->x = 0.0f;
    } else {
        d = math_acos_via_asin_complement(mtx.m[1][1] / len) * RAD2DEG_F;
        if (mtx.m[0][3] > 0.0f) {
            d = -d;
        }
        out_euler->x = d;
    }

    if (len < 0.001f) {
        out_euler->y = 90.0f;
    } else {
        d = (vz.v.x * mtx.m[0][3] + vz.v.y * mtx.m[1][0] + vz.v.z * mtx.m[1][1]) / len;
        if (d >= 1.0f) {
            out_euler->y = 0.0f;
        } else {
            d = math_acos_via_asin_complement(d) * RAD2DEG_F;
            out_euler->y = d;
        }
    }

    if (mtx.m[1][0] < 0.0f) {
        out_euler->y = -out_euler->y;
    }

    vp.v.x = vz.v.z;
    vp.v.y = 0.0f;
    vp.v.z = -vz.v.x;
    len2 = vec3_len_v118(&vp.v);

    if (len >= 0.001) {
        d = vec3_dot_v116(&vp.v, &vx.v) / len2;
        if (d >= 1.0f) {
            out_euler->z = 0.0f;
        } else if (d <= -1.0f) {
            out_euler->z = 180.0f;
        } else {
            out_euler->z = math_acos_via_asin_complement(d) * RAD2DEG_F;
        }
        if (vx.v.y > 0.0f) {
            out_euler->z = -out_euler->z;
        }
    }
}

void camera_mode_free_update(CamObj *cam, f32 dt) {

    Vec3Pad move;
    Vec3Pad right;
    QuatPad q1;
    QuatPad q2;
    QuatPad q3;
    f32 rate;
    s8 sx;
    s8 sy;

    if (F5_PTR_GET(cam->input, PadState)->mode != 1) {
        return;
    }

    move.v.x = move.v.y = move.v.z = 0.0f;

    if (F5_PTR_GET(cam->input, PadState)->buttons & B_BUTTON) {
        move.v.x += cam->mtx.fwd.x;
        move.v.y += cam->mtx.fwd.y;
        move.v.z += cam->mtx.fwd.z;
    }
    if (F5_PTR_GET(cam->input, PadState)->buttons & A_BUTTON) {
        move.v.x -= cam->mtx.fwd.x;
        move.v.y -= cam->mtx.fwd.y;
        move.v.z -= cam->mtx.fwd.z;
    }
    if (F5_PTR_GET(cam->input, PadState)->buttons & U_CBUTTONS) {
        move.v.x -= cam->mtx.up.x;
        move.v.y -= cam->mtx.up.y;
        move.v.z -= cam->mtx.up.z;
    }
    if (F5_PTR_GET(cam->input, PadState)->buttons & D_CBUTTONS) {
        move.v.x += cam->mtx.up.x;
        move.v.y += cam->mtx.up.y;
        move.v.z += cam->mtx.up.z;
    }
    if (F5_PTR_GET(cam->input, PadState)->buttons & L_CBUTTONS) {
        vec3_cross(&right.v, &cam->mtx.fwd, &cam->mtx.up);
        move.v.x += right.v.x;
        move.v.y += right.v.y;
        move.v.z += right.v.z;
    }
    if (F5_PTR_GET(cam->input, PadState)->buttons & R_CBUTTONS) {
        vec3_cross(&right.v, &cam->mtx.fwd, &cam->mtx.up);
        move.v.x -= right.v.x;
        move.v.y -= right.v.y;
        move.v.z -= right.v.z;
    }

    {
        u16 btn = F5_PTR_GET(cam->input, PadState)->buttons;
        if (!(btn & R_TRIG)) {
            rate = 40.0f;
            if (btn & L_TRIG) {
                rate = 10.0f;
            }
        } else {
            rate = 100.0f;
        }
    }
    rate *= dt;

    sx = F5_PTR_GET(cam->input, PadState)->stick_x;
    if ((sx < 0 ? -sx : sx) >= 11) {
        quat_from_cardinal_axis_angle(&q1.q, 1, ((f32)F5_PTR_GET(cam->input, PadState)->stick_x * rate) / 127.0f);
    } else {
        quat_from_cardinal_axis_angle(&q1.q, 1, 0.0f);
    }

    sy = F5_PTR_GET(cam->input, PadState)->stick_y;
    if ((sy < 0 ? -sy : sy) >= 11) {
        vec3_cross(&right.v, &cam->mtx.fwd, &cam->mtx.up);
        drive_trig_pair_step(&q3.q, &right.v, ((f32)F5_PTR_GET(cam->input, PadState)->stick_y * rate) / 127.0f);
        q2.q = q1.q;
        quat_multiply(&q3.q, &q2.q, &q1.q);
    }

    {
        u16 btn = F5_PTR_GET(cam->input, PadState)->buttons;
        if (!(btn & R_TRIG)) {
            rate = 4.0f;
            if (btn & L_TRIG) {
                rate = 1.0f;
            }
        } else {
            rate = 100.0f;
        }
    }
    rate *= dt;

    cam->mtx.pos.x += move.v.x * rate;
    cam->mtx.pos.y += move.v.y * rate;
    cam->mtx.pos.z += move.v.z * rate;
    quat_rotate_vector(&q1.q, &cam->mtx.fwd, &cam->mtx.fwd);
    quat_rotate_vector(&q1.q, &cam->mtx.up, &cam->mtx.up);
    basis_orthonormalize(cam);
}

static __inline__ void vec3_set_cam(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void vec3_scale_xyz(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void camera_mode_chase_init(CamInit *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->pad_ptr, void, g_pad_slots);
    cam->quat_w = 1.0f;
    cam->quat_x = 0.0f;
    cam->quat_y = 0.0f;
    cam->quat_z = 0.0f;
    cam->aspect_scale = 0.75f;
    if (g_is_indoor_sector_level != 0) {
        cam->fov = 75.0f;
    } else {
        cam->fov = 45.0f;
    }
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 7.0f;
    vec3_set_cam(&cam->pos_offset, 0.0f, -2.25f, -5.2f);
    vec3_scale_xyz(&cam->pos_offset, 0.6f);
    vec3_set_cam(&cam->look_offset, 0.0f, -0.5f, 10.25f);
    vec3_scale_xyz(&cam->pos_offset, 1.40625f);
    vec3_scale_xyz(&cam->look_offset, 1.40625f);
    cam->cur_speed = 0.0f;
    cam->max_speed = 0.0f;
    cam->accel_limit = 0.0f;
    cam->prev_dt = 0.0f;
    F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, camera_mode_chase_update);
    cam->target_id = 0xFFFF;
    cam->bank_blend = 0.3f;
    cam->bank_angle = 0.0f;
    cam->coll_radius = 1.5f;
    cam->occluded_timer = 0.0f;
    cam->roll_blend = 1.0f;
    cam->look_ramp_t = cam->cur_speed;
    cam->look_ramp_dur = cam->cur_speed;
}

static __inline__ void vec3_scale_xzy(Vec3f *v, f32 s) {
    v->x *= s;
    v->z *= s;
    v->y *= s;
}

void camera_mode_chase_close_init(CamInit *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->pad_ptr, void, g_pad_slots);
    cam->quat_w = 1.0f;
    cam->quat_x = 0.0f;
    cam->quat_y = 0.0f;
    cam->quat_z = 0.0f;
    cam->aspect_scale = 0.75f;
    if (g_is_indoor_sector_level != 0) {
        cam->fov = 75.0f;
    } else {
        cam->fov = 45.0f;
    }
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 7.0f;
    vec3_set_cam(&cam->pos_offset, 0.0f, -1.0f, -3.0f);
    vec3_set_cam(&cam->look_offset, 0.0f, 0.0f, 0.0f);
    cam->cur_speed = 180.0f;
    cam->max_speed = 180.0f;
    cam->accel_limit = 180.0f;
    cam->prev_dt = 0.0f;
    F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, camera_mode_chase_update);
    cam->target_id = 0xFFFF;
    cam->bank_blend = 0.3f;
    cam->bank_angle = 0.0f;
    cam->coll_radius = 1.5f;
    cam->occluded_timer = 0.0f;
    cam->roll_blend = 1.0f;
    cam->look_ramp_t = cam->prev_dt;
    cam->look_ramp_dur = cam->prev_dt;
}

void camera_mode_chase_far_init(CamInit *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->pad_ptr, void, g_pad_slots);
    cam->quat_w = 1.0f;
    cam->quat_x = 0.0f;
    cam->quat_y = 0.0f;
    cam->quat_z = 0.0f;
    cam->aspect_scale = 0.75f;
    if (g_is_indoor_sector_level != 0) {
        cam->fov = 75.0f;
    } else {
        cam->fov = 45.0f;
    }
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 7.0f;
    vec3_set_cam(&cam->pos_offset, 0.0f, -1.0f, -16.0f);
    vec3_set_cam(&cam->look_offset, 0.0f, 0.0f, 0.0f);
    cam->cur_speed = 180.0f;
    cam->max_speed = 180.0f;
    cam->accel_limit = 180.0f;
    cam->prev_dt = 0.0f;
    F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, camera_mode_chase_update);
    cam->target_id = 0xFFFF;
    cam->bank_blend = 0.3f;
    cam->bank_angle = 0.0f;
    cam->coll_radius = 1.5f;
    cam->occluded_timer = 0.0f;
    cam->roll_blend = 1.0f;
    cam->look_ramp_t = cam->prev_dt;
    cam->look_ramp_dur = cam->prev_dt;
}

static __inline__ s32 find_idx(CamPlayerMgr *g, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0x45;
    }
    for (i = 0; i < 2; i++) {
        if (id == g->ids[i]) {
            return i;
        }
    }
    return 0x45;
}

static __inline__ PlayerObj *get_player(CamPlayerMgr *g, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(g->players[idx], PlayerObj);
}

static __inline__ s32 has_flag(u32 flags, u32 mask) {
    return (flags & mask) == mask;
}

static __inline__ void v3_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ f32 v3_dot(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void v3_add(Vec3f *a, Vec3f *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static __inline__ void v3_sub(Vec3f *a, Vec3f *b) {
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

static __inline__ void apply_offset(Quat *q, Vec3f *base, Vec3f *off, Vec3f *dst) {

    if (off->x == 0.0f && off->y == 0.0f && off->z == 0.0f) {
        *dst = *base;
    } else {
        quat_rotate_vector(q, off, dst);
        v3_add(dst, base);
    }
}

static __inline__ f32 stick_eval(s8 raw, f32 deadzone) {
    f32 v = (f32)raw;
    f32 dz = deadzone * 128.0f;
    if (fabsf(v) <= dz) {
        return 0.0f;
    }
    if (v < 0.0f) {
        v += dz;
        v /= (127.0f - dz) * 0.6f;
        if (v < -1.0f) {
            return -1.0f;
        }
        return v;
    } else {
        v -= dz;
        v /= (127.0f - dz) * 0.6f;
        if (v > 1.0f) {
            return 1.0f;
        }
        return v;
    }
}

static __inline__ f32 read_brake(s32 idx) {

    PadState *pad = &((PadState *)g_pad_slots)[idx];
    CtrlBinding *bind = &((CamPlayerMgr *)g_player_craft_mgr)->bindings[0];
    f32 acc;
    if (g_game_ctx.game_paused != 0 || pad->mode != 1) {
        return 0.0f;
    }
    acc = 0.0f;
    if (bind->brake_btn1 != 0 && (pad->buttons & bind->brake_btn1)) {
        acc = 1.0f;
    }
    if (acc == 0.0f && bind->brake_btn2 != 0) {
        acc += (pad->buttons & bind->brake_btn2) ? 1.0f : 0.0f;
    }
    if (bind->has_stick != 0) {
        f32 a = stick_eval(pad->stick_y, ctrl_binding_get_deadzone_y(bind));
        if (a < 0.0f && a != 0.0f) {
            if (fabsf(a) < 0.55f) {
                a *= 0.8f;
            }
            a *= a;
            acc += a * ctrl_binding_get_sens_y(bind);
        }
    }
    return acc;
}

static __inline__ f32 read_boost(s32 idx) {

    PadState *pad = &((PadState *)g_pad_slots)[idx];
    CtrlBinding *bind = &((CamPlayerMgr *)g_player_craft_mgr)->bindings[0];
    f32 acc;
    if (g_game_ctx.game_paused != 0 || pad->mode != 1) {
        return 0.0f;
    }
    acc = 0.0f;
    if (bind->boost_btn != 0 && (pad->buttons & bind->boost_btn)) {
        acc = 1.0f;
    }
    if (bind->has_stick != 0) {
        f32 a = stick_eval(pad->stick_y, ctrl_binding_get_deadzone_y(bind));
        if (a > 0.0f && a != 0.0f) {
            if (fabsf(a) < 0.55f) {
                a *= 0.8f;
            }
            a *= fabsf(a);
            acc += a * ctrl_binding_get_sens_y(bind);
        }
    }
    return acc;
}

static __inline__ f32 read_cam_btn(s32 idx) {

    PadState *pad = &((PadState *)g_pad_slots)[idx];
    CtrlBinding *bind = &((CamPlayerMgr *)g_player_craft_mgr)->bindings[idx];
    if (g_game_ctx.game_paused == 0 && pad->mode == 1 && bind->cam_btn != 0) {
        return (pad->buttons & bind->cam_btn) ? 1.0f : 0.0f;
    }
    return 0.0f;
}

static __inline__ f32 fmin_lt(f32 a, f32 b) {
    if (a < b) {
        return a;
    }
    return b;
}

static __inline__ f32 fmin_gt(f32 a, f32 b) {
    if (a > b) {
        return b;
    }
    return a;
}

static __inline__ f32 get_cam_blend(CamObj *cam) {
    f32 ret;
    if (g_is_indoor_sector_level == 0) {
        if (cam->zoom_dist < 7.0f) {
            ret = 0.0f;
        } else {
            ret = (cam->zoom_dist - 7.0f) * 3.0f;
        }
    } else {
        ret = 0.0f;
    }
    return ret;
}

void camera_mode_chase_update(CamObj *cam, f32 dt, s32 init_flag) {

    Mtx34Pad init_target_mtx;
    Vec3Pad local_off;
    Vec3Pad world_off;
    Vec3Pad spawn_off;
    QuatPad pitch_q;
    Vec3Pad right_axis;
    Vec3Pad prev_cam_pos;
    Mtx34Pad target_mtx;
    Vec3Pad80 ground_probe;
    Vec3Pad saved_goal_pos;
    Vec3Pad cam_delta;
    Vec3Pad ship_pivot;
    HitInfo hit;
    Vec3Pad snap_off;
    Vec3Pad look_off;
    Vec3Pad to_ship;
    Vec3Pad fwd_xz;
    Vec3Pad ground_xz;
    Vec3Pad pitch_arm;
    Vec3Pad pitch_arm_src;
    Vec3Pad to_look;
    Vec3Pad to_ship_level;
    Mat3x3Pad rot_mtx;
    Vec3Pad decomp_pos;
    Vec3Pad decomp_euler;
    s32 idx;
    PlayerObj *player;
    ShipSub *sub;
    s32 zoom_changed;
    s32 check_facing;

    idx = find_idx(((CamPlayerMgr *)g_player_craft_mgr), cam->target_id);
    player = get_player(((CamPlayerMgr *)g_player_craft_mgr), idx);
    if (player == NULL) {
        return;
    }
    sub = F5_PTR_GET(player->sub, ShipSub);
    if (init_flag != 0) {
        if (g_is_indoor_sector_level != 0) {
            local_off.v = cam->base_offset;
            quat_rotate_vector(&sub->quat, &local_off.v, &world_off.v);
            cam->mtx.pos = sub->mtx.pos;
            cam->sector_id = F5_PTR_GET(sub->res, ModelRes)->sector_id;
            camera_try_move(cam, &world_off.v, 1);
        } else {
            if (!has_flag(player->flags, PLAYER_FLAG_ORBIT_ACTIVE) && sub->idle_orbit_timer > 0.0f) {
                v3_set(&spawn_off.v, 20.0f, -1.0f, 40.0f);
                if (player->flags & 8) {
                    spawn_off.v.z = 20.0f;
                    spawn_off.v.y = -15.0f;
                    spawn_off.v.x = 15.0f;
                } else {
                    spawn_off.v.y = 15.0f;
                }
            } else {
                spawn_off.v = cam->base_offset;
            }
            apply_offset(&sub->quat, &sub->mtx.pos, &spawn_off.v, &cam->mtx.pos);
            {
                f32 max_y = world_get_ground_height(&cam->mtx.pos, 0xFFFF, 0) - 4.0f;
                if (max_y < cam->mtx.pos.y) {
                    cam->mtx.pos.y = max_y;
                }
            }
        }
        cam->prev_target_pos = cam->mtx.pos;
        init_target_mtx.m = sub->mtx;
        apply_offset(&sub->quat, &sub->mtx.pos, &cam->look_offset, &init_target_mtx.m.pos);
        camera_slerp_look_at_pose(cam, &init_target_mtx.m, 1.0f, &cam->quat);
        cam->look_ramp_t = 0.0f;
        cam->look_ramp_dur = 3.0f;
        return;
    }

    zoom_changed = 0;
    if (read_brake(idx) != 0.0f) {
        cam->zoom_dist -= 0.1f;
        if (cam->zoom_dist < 5.5f) {
            cam->zoom_dist = 5.5f;
        }
        zoom_changed = 1;
    }
    if (read_boost(idx) != 0.0f) {
        cam->zoom_dist += 0.1f;
        if (cam->zoom_dist > 9.0f) {
            cam->zoom_dist = 9.0f;
        }
        zoom_changed = 1;
    }
    if (zoom_changed == 0) {
        if (cam->zoom_dist < 7.0f) {
            cam->zoom_dist = (f32)((f64)cam->zoom_dist + 0.1);
            if (cam->zoom_dist > 7.0f) {
                cam->zoom_dist = 7.0f;
            }
        } else if (cam->zoom_dist > 7.0f) {
            cam->zoom_dist -= 0.1f;
            if (cam->zoom_dist < 7.0f) {
                cam->zoom_dist = 7.0f;
            }
        }
    }
    if (g_is_indoor_sector_level != 0) {
        cam->zoom_dist = 0.0f;
    }
    cam->zoom_dist *= cam->zoom_scale;

    vec3_cross(&right_axis.v, &sub->mtx.up, &sub->mtx.fwd);
    vec3_normalize(&right_axis.v);

    prev_cam_pos.v = cam->mtx.pos;
    target_mtx.m = sub->mtx;
    target_mtx.m.vel = sub->mtx.vel;

    if (sub->throttle_ratio > 0.5f && (sub->cur_speed > player->boost_speed_thresh + 1.0f || cam->offset_hold_timer > 0.0f)) {
        if (sub->cur_speed > player->boost_speed_thresh + 1.0f) {
            cam->offset_hold_timer = 0.5f;
        } else {
            cam->offset_hold_timer -= dt;
        }
        apply_offset(&sub->quat, &sub->mtx.pos, &cam->boost_offset, &target_mtx.m.pos);
        cam->boost_settled = 0;
    } else if (sub->cur_speed <= 1.0f || sub->throttle_ratio <= 0.5f) {
        apply_offset(&sub->quat, &sub->mtx.pos, &cam->idle_offset, &target_mtx.m.pos);
        cam->boost_settled = 0;
    } else {
        if (cam->boost_settled == 0 && read_boost(idx) != 0.0f &&
            (fabsf(sub->cur_speed - player->max_speed) > 1.0f || cam->offset_hold_timer > 0.0f)) {
            if (fabsf(sub->cur_speed - player->max_speed) > 1.1f) {
                cam->offset_hold_timer = 0.5f;
            } else {
                cam->offset_hold_timer -= dt;
            }
            apply_offset(&sub->quat, &sub->mtx.pos, &cam->accel_offset, &target_mtx.m.pos);
        } else if (read_boost(idx) == 0.0f &&
                   (sub->cur_speed > player->cur_speed + 1.0f || cam->offset_hold_timer > 0.0f)) {
            if (sub->cur_speed > player->cur_speed + 1.0f) {
                cam->offset_hold_timer = 0.5f;
            } else {
                cam->offset_hold_timer -= dt;
            }
            apply_offset(&sub->quat, &sub->mtx.pos, &cam->decel_offset, &target_mtx.m.pos);
            cam->boost_settled = 0;
        } else {
            apply_offset(&sub->quat, &sub->mtx.pos, &cam->base_offset, &target_mtx.m.pos);
            if (read_boost(idx) != 0.0f && fabsf(sub->cur_speed - player->max_speed) < 1.0f) {
                cam->boost_settled = 1;
            }
        }
    }

    ground_probe.v = target_mtx.m.pos;
    if (g_is_indoor_sector_level == 0) {
        world_get_ground_height(&ground_probe.v, 0, 0);
    }

    saved_goal_pos.v = target_mtx.m.pos;
    cam_delta.v = target_mtx.m.pos;
    v3_sub(&cam_delta.v, &cam->mtx.pos);

    do {
        check_facing = 0;
        if (g_is_indoor_sector_level == 0 && sub->idle_orbit_timer > 0.0f) {
            check_facing = 1;
        }
    } while (0);

    if (camera_indoor_ray_clear(cam, &cam_delta.v) != 0) {
        camera_follow_target_smooth(cam, &target_mtx.m, get_cam_blend(cam), dt, check_facing);
        cam->occluded_timer = 0.0f;
    } else {
        s32 too_close = 0;
        ship_pivot.v = sub->mtx.pos;
        ship_pivot.v.y -= player->body_height - 0.1f;
        cam_delta.v = target_mtx.m.pos;
        v3_sub(&cam_delta.v, &ship_pivot.v);
        if (fabsf(cam_delta.v.x) < 0.0001f && fabsf(cam_delta.v.y) < 0.0001f && fabsf(cam_delta.v.z) < 0.0001f) {
            too_close = 1;
        }
        if (too_close != 0 || sector_coll_sphere_sweep(F5_PTR_GET(sub->res, ModelRes)->sector_id, &ship_pivot.v, &cam_delta.v, cam->coll_radius + 0.1f, &hit, 0x3F) == 0) {
            hit.t = 1.0f;
        }
        hit.t *= 0.9f;
        cam_delta.v.x *= hit.t;
        cam_delta.v.y *= hit.t;
        cam_delta.v.z *= hit.t;
        target_mtx.m.pos = ship_pivot.v;
        v3_add(&target_mtx.m.pos, &cam_delta.v);
        cam_delta.v = target_mtx.m.pos;
        v3_sub(&cam_delta.v, &cam->mtx.pos);
        if (camera_indoor_ray_clear(cam, &cam_delta.v) != 0) {
            camera_follow_target_smooth(cam, &target_mtx.m, get_cam_blend(cam), dt, check_facing);
            cam->occluded_timer = 0.0f;
        } else {
            target_mtx.m.pos.x = 0.0f;
            target_mtx.m.pos.y = -2.0f;
            target_mtx.m.pos.z = -2.0f;
            quat_rotate_vector(&sub->quat, &target_mtx.m.pos, &cam_delta.v);
            target_mtx.m.pos = cam_delta.v;
            v3_add(&target_mtx.m.pos, &sub->mtx.pos);
            cam_delta.v = target_mtx.m.pos;
            v3_sub(&cam_delta.v, &cam->mtx.pos);
            if (camera_indoor_ray_clear(cam, &cam_delta.v) != 0) {
                camera_follow_target_smooth(cam, &target_mtx.m, get_cam_blend(cam), dt, check_facing);
                cam->occluded_timer = 0.0f;
            } else {
                target_mtx.m.pos = sub->mtx.pos;
                target_mtx.m.pos.y -= 2.0f;
                cam_delta.v = target_mtx.m.pos;
                v3_sub(&cam_delta.v, &cam->mtx.pos);
                if (camera_indoor_ray_clear(cam, &cam_delta.v) != 0) {
                    camera_follow_target_smooth(cam, &target_mtx.m, get_cam_blend(cam), dt, check_facing);
                    cam->occluded_timer = 0.0f;
                } else {
                    target_mtx.m.pos = saved_goal_pos.v;
                    cam->occluded_timer += dt;
                    if (cam->occluded_timer > 0.5f) {
                        cam_delta.v = cam->base_offset;
                        quat_rotate_vector(&sub->quat, &cam_delta.v, &snap_off.v);
                        cam->mtx.pos = sub->mtx.pos;
                        cam->sector_id = F5_PTR_GET(sub->res, ModelRes)->sector_id;
                        camera_try_move(cam, &snap_off.v, 1);
                        sound_listener_snap_to_camera();
                    } else {
                        camera_follow_target_smooth(cam, &target_mtx.m, get_cam_blend(cam), dt, check_facing);
                    }
                }
            }
        }
    }

    target_mtx.m = sub->mtx;
    look_off.v = cam->look_offset;
    if (g_is_indoor_sector_level == 0 && sub->idle_orbit_timer > 0.0f) {
        to_ship.v = sub->mtx.pos;
        v3_sub(&to_ship.v, &cam->mtx.pos);
        vec3_normalize(&to_ship.v);
        if (v3_dot(&to_ship.v, &sub->mtx.fwd) >= 0.0f) {
            cam->look_ramp_t += dt;
            if (cam->look_ramp_t < cam->look_ramp_dur) {
                look_off.v.z *= fmin_lt(cam->look_ramp_t / cam->look_ramp_dur, 1.0f);
            } else {
                cam->look_ramp_t = cam->look_ramp_dur;
            }
        } else {
            look_off.v.z = 0.0f;
            cam->look_ramp_t = 0.0f;
        }
    }

    quat_rotate_vector(&sub->quat, &look_off.v, &target_mtx.m.pos);
    v3_add(&target_mtx.m.pos, &sub->mtx.pos);

    if (!(player->flags & 4)) {
        if (((player->flags & 8) && sub->ground_norm_y < 0.99f) || cam->pitch_angle > 0.0f) {
            fwd_xz.v.x = sub->mtx.fwd.x;
            fwd_xz.v.y = 0.0f;
            fwd_xz.v.z = sub->mtx.fwd.y;
            ground_xz.v.x = sub->ground_norm_x;
            ground_xz.v.y = 0.0f;
            ground_xz.v.z = sub->ground_norm_z;
            vec3_normalize(&fwd_xz.v);
            vec3_normalize(&ground_xz.v);
            if (sub->ground_norm_y < 0.99f && fabsf(three_component_dot_product(&fwd_xz.v, &ground_xz.v)) > 0.1f) {
                cam->pitch_angle += dt * 15.0f;
                if (cam->pitch_angle > 15.0f) {
                    cam->pitch_angle = 15.0f;
                }
            } else {
                cam->pitch_angle -= dt * 15.0f;
                if (cam->pitch_angle < 0.0f) {
                    cam->pitch_angle = 0.0f;
                }
            }
            pitch_arm.v = cam->mtx.pos;
            v3_sub(&pitch_arm.v, &target_mtx.m.pos);
            pitch_arm.v.x = -pitch_arm.v.x;
            pitch_arm.v.y = -pitch_arm.v.y;
            pitch_arm.v.z = -pitch_arm.v.z;
            pitch_arm_src.v = pitch_arm.v;
            drive_trig_pair_step(&pitch_q.q, &right_axis.v, cam->pitch_angle);
            quat_rotate_vector(&pitch_q.q, &pitch_arm_src.v, &pitch_arm.v);
            v3_add(&target_mtx.m.pos, &pitch_arm.v);
        }
    }

    if (g_is_indoor_sector_level == 0) {
        if (!(player->flags & 4)) {
            f32 ang;
            to_look.v = target_mtx.m.pos;
            v3_sub(&to_look.v, &cam->mtx.pos);
            to_ship_level.v = sub->mtx.pos;
            v3_sub(&to_ship_level.v, &cam->mtx.pos);
            vec3_normalize(&to_ship_level.v);
            to_ship_level.v.y *= sqrtf(to_look.v.x * to_look.v.x + to_look.v.y * to_look.v.y + to_look.v.z * to_look.v.z);
            to_ship_level.v.x = to_look.v.x;
            to_ship_level.v.z = to_look.v.z;
            vec3_normalize(&to_look.v);
            vec3_normalize(&to_ship_level.v);
            ang = fabsf(math_acos_via_asin_complement(three_component_dot_product(&to_look.v, &to_ship_level.v)) * RAD2DEG_F);
            if (ang > 8.0f) {
                look_off.v.z *= 1.0f - fmin_gt((ang - 8.0f) * 0.0625f, 1.0f);
            }
            quat_rotate_vector(&sub->quat, &look_off.v, &target_mtx.m.pos);
            v3_add(&target_mtx.m.pos, &sub->mtx.pos);
        }
    }

    if (g_is_indoor_sector_level != 0) {
        if (player->flags & 8) {
            camera_slerp_look_at_leveled(cam, cam, &target_mtx.m, 0.99f, 0.0f, &cam->quat);
        } else {
            s32 look_back = 0;
            if (init_flag == 0 && read_cam_btn(idx) == 0.0f) {
                look_back = 1;
            }
            camera_track_pose_roll_damped(cam, &target_mtx.m, look_back);
        }
    } else {
        s32 look_back = 0;
        if ((g_game_ctx.flags04 & 8) && init_flag == 0 && read_cam_btn(idx) == 0.0f) {
            look_back = 1;
        }
        camera_track_pose_roll_damped(cam, &target_mtx.m, look_back);
    }

    if (!(g_game_ctx.flags04 & 8)) {
        f32 ax, ay, az;
        f32 cx, sx, cy, sy, cz, sz;
        f32 cx_cz, cx_sz, sx_sz, sx_cz;

        pose_to_mtx34_scaled(&rot_mtx, cam, 1.0f);
        mtx43_decompose_pos_euler(&rot_mtx, &decomp_pos.v, &decomp_euler.v);
        decomp_euler.v.z = 0.0f;
        ax = decomp_euler.v.x * DEG2RAD_F;
        ay = decomp_euler.v.y * DEG2RAD_F;
        az = decomp_euler.v.z;
        cx = __cosf(ax);
        sx = __sinf(ax);
        cy = __cosf(ay);
        sy = __sinf(ay);
        cz = __cosf(az);
        sz = __sinf(az);
        cx_cz = cx * cz;
        cx_sz = cx * sz;
        sx_sz = sx * sz;
        sx_cz = sx * cz;
        rot_mtx.m[0][0] = cx_cz - (sx_sz * sy);
        rot_mtx.m[1][0] = -sz * cy;
        rot_mtx.m[2][0] = sx_cz + (cx_sz * sy);
        rot_mtx.m[0][2] = -sx * cy;
        rot_mtx.m[2][2] = cx * cy;
        rot_mtx.m[1][1] = cz * cy;
        rot_mtx.m[1][2] = sy;
        rot_mtx.m[0][1] = cx_sz + (sx_cz * sy);
        rot_mtx.m[2][1] = sx_sz - (cx_cz * sy);
        matrix_scatter_copy_orthonormalize(cam, &rot_mtx);
        basis_orthonormalize(cam);
        matrix_to_quat(&rot_mtx, &cam->quat);
    }

    {
        u32 _n = (u32)idx;
        _n = (_n ^ 1) + (u32)idx;
        _n = (_n ^ 2) + (u32)idx;
    }
    camera_clamp_above_terrain(idx, cam);
}

static __inline__ void topdown_vec3_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void topdown_vec3_neg(Vec3f *v) {
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void topdown_vec3_sub(Vec3f *a, Vec3f *b) {
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

static __inline__ void topdown_vec3_scale(Vec3f *a, f32 s) {
    a->x *= s;
    a->y *= s;
    a->z *= s;
}

static __inline__ void topdown_vec3_add(Vec3f *a, Vec3f *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

void camera_mode_topdown_update(CamObj *cam, f32 dt, s32 init_flag) {

    EntObj *obj = actor_get_entry(cam->target_id);
    if (obj != NULL) {
        Vec3f prev_pos;
        Vec3f delta;
        Mtx34 target_pose;
        Mtx34 *src = F5_PTR_GET(obj->pose, Mtx34);

        prev_pos = cam->mtx.pos;
        cam->mtx.pos.x = src->pos.x;
        cam->mtx.pos.y = src->pos.y - cam->zoom_dist;
        cam->mtx.pos.z = src->pos.z;
        topdown_vec3_set(&cam->mtx.fwd, 0.0f, 1.0f, 0.0f);
        cam->mtx.up = src->fwd;
        cam->mtx.up.y = 0.0f;
        vec3_normalize(&cam->mtx.up);
        topdown_vec3_neg(&cam->mtx.up);
        delta = cam->mtx.pos;
        if (init_flag == 0) {
            topdown_vec3_sub(&delta, &prev_pos);
            topdown_vec3_scale(&delta, 0.8f);
            topdown_vec3_add(&prev_pos, &delta);
        }
        target_pose = *src;
        target_pose.up = src->fwd;
        target_pose.up.y = 0.0f;
        vec3_normalize(&target_pose.up);
        topdown_vec3_neg(&target_pose.up);
        topdown_vec3_set(&target_pose.fwd, 0.0f, 1.0f, 0.0f);
        camera_slerp_look_at_pose(cam, &target_pose, 0.8f, &cam->quat);
    }
}

void camera_mode_cockpit_init(CamInit *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->pad_ptr, void, g_pad_slots);
    cam->quat_w = 1.0f;
    cam->quat_x = 0.0f;
    cam->quat_y = 0.0f;
    cam->quat_z = 0.0f;
    cam->aspect_scale = 0.75f;
    if (g_is_indoor_sector_level != 0) {
        cam->fov = 75.0f;
    } else {
        cam->fov = 45.0f;
    }
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 7.0f;
    vec3_set_cam(&cam->pos_offset, 0.0f, -2.25f, -5.2f);
    vec3_scale_xyz(&cam->pos_offset, 0.6f);
    vec3_set_cam(&cam->look_offset, 0.0f, -0.5f, 10.25f);
    vec3_scale_xyz(&cam->pos_offset, 1.40625f);
    vec3_scale_xyz(&cam->look_offset, 1.40625f);
    cam->cur_speed = 120.0f;
    cam->max_speed = 120.0f;
    cam->accel_limit = 120.0f;
    cam->prev_dt = 0.0f;
    F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, camera_mode_cockpit_update);
    cam->target_id = 0xFFFF;
    cam->bank_blend = 0.3f;
    cam->bank_angle = 0.0f;
    cam->coll_radius = 1.5f;
    cam->roll_blend = 1.0f;
}

static __inline__ void v3_scale(Vec3f *a, f32 s) {
    a->x *= s;
    a->y *= s;
    a->z *= s;
}

static __inline__ void v3_neg(Vec3f *a) {
    a->x = -a->x;
    a->y = -a->y;
    a->z = -a->z;
}

static __inline__ f32 read_ctrl(s32 idx) {

    PadState *pad = &((PadState *)g_pad_slots)[idx];
    CtrlBinding *bind = &((CamPlayerMgr *)g_player_craft_mgr)->bindings[idx];
    f32 acc;
    if (g_game_paused != 0 || pad->mode != 1) {
        return 0.0f;
    }
    acc = 0.0f;
    if (bind->pos_btn != 0 && (pad->buttons & bind->pos_btn)) {
        acc += bind->btn_val;
    }
    if (bind->neg_btn != 0 && (pad->buttons & bind->neg_btn)) {
        acc -= bind->btn_val;
    }
    if (bind->axis_mode != 0) {
        if (bind->axis_mode == CTRL_AXIS_STICK_X) {
            s8 raw = pad->stick_x;
            f32 a = stick_eval(raw, ctrl_binding_get_deadzone_x(bind));
            if (a != 0.0f) {
                a *= fabsf(a);
                acc += a * ctrl_binding_get_sens_x(bind);
            }
        } else if (bind->axis_mode == CTRL_AXIS_STICK_Y) {
            s8 raw = pad->stick_y;
            f32 a = stick_eval(raw, ctrl_binding_get_deadzone_y(bind));
            if (a != 0.0f) {
                a *= fabsf(a);
                acc += a * ctrl_binding_get_sens_y(bind);
            }
        }
    }
    if (ctrl_binding_is_inverted(bind, pad) != 0.0f) {
        acc = -acc;
    }
    return acc;
}

static __inline__ s32 find_idx_v99(CamPlayerMgr *g, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0x45;
    }
    for (i = 0; i < 2; i++) {
        if (id == g->ids[i]) {
            return i;
        }
    }
    return 0x45;
}

static __inline__ PlayerObj *get_player_v106(CamPlayerMgr *g, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(g->players[idx], PlayerObj);
}

void camera_mode_cockpit_update(CamObj *cam, f32 dt, s32 init_flag) {

    Mtx34Pad target_mtx;
    Vec3Pad move_delta;
    Vec3Pad vel_lag;
    Vec3Pad fwd_xz;
    Vec3Pad ground_xz;
    Vec3Pad pitch_arm;
    Vec3Pad pitch_arm_src;
    Vec3Pad right_axis;
    QuatPad pitch_q;
    s32 idx;
    PlayerObj *player;
    ShipSub *sub;
    s32 active;

    idx = find_idx_v99(((CamPlayerMgr *)g_player_craft_mgr), cam->target_id);
    player = get_player_v106(((CamPlayerMgr *)g_player_craft_mgr), idx);
    if (player != NULL) {

    if (init_flag != 0 && cam->mode == 6) {
        cam->roll_blend = 0;
    }
    sub = F5_PTR_GET(player->sub, ShipSub);
    target_mtx.m = cam->mtx;

    apply_offset(&sub->quat, &sub->mtx.pos, &cam->base_offset, &target_mtx.m.pos);

    if (cam->prev_dt < dt && cam->prev_dt != 0.0f) {
        f32 dsq;
        move_delta.v = target_mtx.m.pos;
        v3_sub(&move_delta.v, &cam->mtx.pos);
        dsq = move_delta.v.x * move_delta.v.x + move_delta.v.y * move_delta.v.y + move_delta.v.z * move_delta.v.z;
        if (dsq > 0.01f) {
            f32 inv = 1.0f / sqrtf(dsq);
            v3_scale(&move_delta.v, inv);
            v3_scale(&move_delta.v, dt - cam->prev_dt);
            v3_add(&cam->mtx.pos, &move_delta.v);
        }
        dt = cam->prev_dt;
    }

    cam->prev_dt = dt;
    move_delta.v = target_mtx.m.pos;
    v3_sub(&move_delta.v, &cam->mtx.pos);
    if (sub->cur_speed > 0.01f) {
        vel_lag.v = sub->mtx.vel;
        v3_scale(&vel_lag.v, -1.0f / player->max_speed);
        v3_add(&move_delta.v, &vel_lag.v);
    }
    cam->mtx.vel = move_delta.v;
    v3_add(&cam->mtx.pos, &move_delta.v);

    if (init_flag != 0) {
        camera_update_sector(cam);
        cam->mtx.pos = target_mtx.m.pos;
    }

    target_mtx.m = sub->mtx;
    apply_offset(&sub->quat, &sub->mtx.pos, &cam->look_offset, &target_mtx.m.pos);

    active = 0;
    if (sub->max_pitch_angle - 1.0f <= sub->pitch_angle) {
        if (read_ctrl(idx) > 0.0f) {
            cam->pitch_angle += 1.0f;
            if (cam->pitch_angle > 15.0f) {
                cam->pitch_angle = 15.0f;
            }
            active = 1;
        }
    }

    if (active != 0 || cam->pitch_angle > 0.0f) {
        fwd_xz.v.x = sub->mtx.fwd.x;
        fwd_xz.v.y = 0.0f;
        fwd_xz.v.z = sub->mtx.fwd.y;
        ground_xz.v.x = sub->ground_norm_x;
        ground_xz.v.y = 0.0f;
        ground_xz.v.z = sub->ground_norm_z;
        vec3_normalize(&fwd_xz.v);
        vec3_normalize(&ground_xz.v);
        if (active == 0) {
            cam->pitch_angle -= 1.0f;
            if (cam->pitch_angle < 0.0f) {
                cam->pitch_angle = 0.0f;
            }
        }
        pitch_arm.v = cam->mtx.pos;
        v3_sub(&pitch_arm.v, &target_mtx.m.pos);
        v3_neg(&pitch_arm.v);
        pitch_arm_src.v = pitch_arm.v;
        vec3_cross(&right_axis.v, &sub->mtx.up, &sub->mtx.fwd);
        vec3_normalize(&right_axis.v);
        drive_trig_pair_step(&pitch_q.q, &right_axis.v, cam->pitch_angle);
        quat_rotate_vector(&pitch_q.q, &pitch_arm_src.v, &pitch_arm.v);
        target_mtx.m.pos.x += pitch_arm.v.x;
        target_mtx.m.pos.y += pitch_arm.v.y;
        target_mtx.m.pos.z += pitch_arm.v.z;
    }

    camera_slerp_look_at_pose(cam, &target_mtx.m, 0.99f, &cam->quat);
    }
}

void camera_mode_turret_init(CamInit *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->pad_ptr, void, g_pad_slots);
    cam->quat_w = 1.0f;
    cam->quat_x = 0.0f;
    cam->quat_y = 0.0f;
    cam->quat_z = 0.0f;
    cam->aspect_scale = 0.75f;
    if (g_is_indoor_sector_level != 0) {
        cam->fov = 75.0f;
    } else {
        cam->fov = 45.0f;
    }
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 7.0f;
    vec3_set_cam(&cam->pos_offset, 0.0f, -2.25f, -5.2f);
    vec3_scale_xyz(&cam->pos_offset, 0.6f);
    vec3_set_cam(&cam->look_offset, 0.0f, -0.5f, 10.25f);
    vec3_scale_xyz(&cam->pos_offset, 1.40625f);
    vec3_scale_xyz(&cam->look_offset, 1.40625f);
    cam->cur_speed = 120.0f;
    cam->max_speed = 120.0f;
    cam->accel_limit = 120.0f;
    cam->prev_dt = 0.0f;
    F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, camera_mode_turret_update);
    cam->target_id = 0xFFFF;
    cam->bank_blend = 0.3f;
    cam->bank_angle = 0.0f;
    cam->coll_radius = 1.5f;
    cam->roll_blend = 1.0f;
}

static inline PlayerObj *get_player_v105(CamPlayerMgr *tbl, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(tbl->players[idx], PlayerObj);
}

static inline s32 find_slot(CamPlayerMgr *tbl, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0x45;
    }
    for (i = 0; i < 2; i++) {
        if (id == tbl->ids[i]) {
            return i;
        }
    }
    return 0x45;
}

static inline void apply_offset_v98(Mtx34 *dst, Mtx34 *bone, Vec3f *off) {

    Mtx34Pad bone_mtx;
    if (off->x == 0.0f && off->y == 0.0f && off->z == 0.0f) {
        dst->pos = bone->pos;
    } else {
        pose_to_mtx34_scaled(&bone_mtx.m, bone, 1.0f);
        mtx34_transform_point(&bone_mtx.m, off, &dst->pos);
    }
}

static inline void vec3_sub_inplace(Vec3f *dst, const Vec3f *b) {
    dst->x -= b->x;
    dst->y -= b->y;
    dst->z -= b->z;
}

static inline void vec3_add_inplace(Vec3f *dst, const Vec3f *b) {
    dst->x += b->x;
    dst->y += b->y;
    dst->z += b->z;
}

static inline void vec3_norm(Vec3f *v) {
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static inline void vec3_scale(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void camera_mode_turret_update(CamObj *cam, f32 dt, s32 init_flag) {

    Mtx34Pad bone_mtx;
    Mtx34Pad cam_mtx;
    s32 bone_idx;
    PlayerObj *obj;

    obj = get_player_v105(((CamPlayerMgr *)g_player_craft_mgr), find_slot(((CamPlayerMgr *)g_player_craft_mgr), cam->target_id));
    if (obj != NULL) {
        CamTurretObjData *data = F5_PTR_GET(obj->sub, CamTurretObjData);
        if (obj->type == 8) {
            bone_idx = data->bone_8;
        } else if (obj->type == 5) {
            bone_idx = data->bone_5;
        } else {
            bone_idx = data->bone_def;
        }

        hob_inst_get_hardpoint_indexed(F5_PTR_GET(data->model, void), 0, 0, &bone_idx, &bone_mtx.m, 0, 0);

        cam_mtx.m = cam->mtx;
        apply_offset_v98(&cam_mtx.m, &bone_mtx.m, &cam->base_offset);

        {
            Vec3Pad delta;
            if (cam->prev_dt < dt && cam->prev_dt != 0.0f) {
                delta.v = cam_mtx.m.pos;
                vec3_sub_inplace(&delta.v, &cam->mtx.pos);
                if (delta.v.x * delta.v.x + delta.v.y * delta.v.y + delta.v.z * delta.v.z > 0.01f) {
                    vec3_norm(&delta.v);
                    vec3_scale(&delta.v, dt - cam->prev_dt);
                    vec3_add_inplace(&cam->mtx.pos, &delta.v);
                }
                dt = cam->prev_dt;
            }

            delta.v = cam_mtx.m.pos;
            vec3_sub_inplace(&delta.v, &cam->mtx.pos);
            cam->prev_dt = dt;
            cam->mtx.vel = delta.v;
            vec3_add_inplace(&cam->mtx.pos, &delta.v);
        }

        if (init_flag != 0) {
            camera_update_sector(cam);
            cam->mtx.pos = cam_mtx.m.pos;
        }

        cam_mtx.m = bone_mtx.m;
        apply_offset_v98(&cam_mtx.m, &bone_mtx.m, &cam->look_offset);

        camera_slerp_look_at_pose(cam, &cam_mtx.m, 0.99f, &cam->quat);
    }
}

static __inline__ void v3_copy(Vec3f *dst, Vec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void v3_zero(Vec3f *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void v3_scale_v111(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void v3_neg_v110(Vec3f *v) {
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void v3_add_v109(Vec3f *dst, Vec3f *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static __inline__ void v3_sub_v112(Vec3f *dst, Vec3f *src) {
    dst->x -= src->x;
    dst->y -= src->y;
    dst->z -= src->z;
}

static __inline__ f32 v3_len(Vec3f *v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ s32 is_player_ent(CamPlayerMgr *g, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (id == g->ids[i]) {
            return 1;
        }
    }
    return 0;
}

void camera_mode_death_orbit_update(CamObj *cam, f32 dt, s32 init_flag) {

    Mtx34Pad pose;
    HitInfo hit;
    Vec3Pad local_off;
    Vec3Pad world_off;
    Mtx34FlatPad mtx1;
    QuatPad q1;
    Vec3Pad rot_tmp;
    Vec3Pad unused_pad;
    Vec3Pad prev_pos;
    QuatPad q2;
    Vec3Pad right;
    Vec3Pad up;
    Mtx34FlatPad mtx2;
    Vec3Pad decomp_pos;
    Vec3Pad euler;
    u16 obj_id = 0xFFFF;
    s32 ent_id = cam->target_id;

    (void)unused_pad;

    if (ent_id == INVALID_IDX_U16) {
        return;
    }

    if (ent_id < 0) {
        static_obj_get_pose(ent_id, &pose.m);
        pose.m.vel.x = 0.0f;
        pose.m.vel.y = 0.0f;
        pose.m.vel.z = 0.0f;
        obj_id = F5_PTR_GET(g_actor_entries, CamActorEntry)[F5_U32_LO16(&cam->target_id)].sector_id;
    } else {
        EntObj *ent = actor_get_entry(ent_id);
        if (ent == NULL) {
            return;
        }
        if (F5_PTR_GET(ent->hob_inst, ModelRes) != NULL) {
            obj_id = F5_PTR_GET(ent->hob_inst, ModelRes)->sector_id;
        }
        pose.m = *F5_PTR_GET(ent->pose, Mtx34);
    }

    if (init_flag != 0) {
        if (g_is_indoor_sector_level != 0) {
            s32 found = 0;
            u32 tries;
            cam->orbit_speed = 0.0f;
            local_off.v = cam->base_offset;
            pose_to_mtx34_scaled(&mtx1, &pose.m, 1.0f);
            mtx1.m[9] = mtx1.m[10] = mtx1.m[11] = 0.0f;
            mtx34_transform_point(&mtx1, &local_off.v, &world_off.v);

            for (tries = 0; tries < 4U; tries++) {
                s32 r = fx_rand_int();
                quat_from_cardinal_axis_angle(&q1.q, 1, (f32)(s16)(r % 365));
                quat_rotate_vector(&q1.q, &world_off.v, &rot_tmp.v);
                world_off.v = rot_tmp.v;
                quat_rotate_vector(&q1.q, &local_off.v, &rot_tmp.v);
                local_off.v = rot_tmp.v;
                if (world_coll_sphere_sweep(obj_id, 0xFFFF, &pose.m, &world_off.v, cam->coll_radius, &hit, 0x7F) != 0) {
                    v3_scale_v111(&world_off.v, hit.t);
                    v3_scale_v111(&local_off.v, hit.t);
                    if (v3_len(&world_off.v) > 5.0f) {
                        found = 1;
                        break;
                    }
                }
            }

            if (found == 0) {
                local_off.v = pose.m.fwd;
                local_off.v.y = -10.0f;
                local_off.v.x *= 10.0f;
                local_off.v.z *= 10.0f;
                world_off.v = local_off.v;
                if (world_coll_sphere_sweep(obj_id, 0xFFFF, &pose.m, &world_off.v, cam->coll_radius, &hit, 0x7F) != 0) {
                    if (hit.t == 0.0f) {
                        local_off.v = pose.m.fwd;
                        world_off.v = pose.m.fwd;
                    } else {
                        v3_scale_v111(&world_off.v, hit.t);
                        v3_scale_v111(&local_off.v, hit.t);
                    }
                }
            }

            cam->base_offset = local_off.v;
            cam->mtx.pos = pose.m.pos;
            v3_add_v109(&cam->mtx.pos, &world_off.v);
            cam->sector_id = hit.hit_sector;
            cam->mtx.fwd = world_off.v;
            v3_neg_v110(&cam->mtx.fwd);
            vec3_normalize(&cam->mtx.fwd);
        } else {
            cam->mtx.pos = cam->base_offset;
            cam->mtx.fwd = cam->base_offset;
            v3_add_v109(&cam->mtx.pos, &pose.m.pos);
            v3_neg_v110(&cam->mtx.fwd);
            vec3_normalize(&cam->mtx.fwd);
            if (world_get_ground_height(&cam->mtx.pos, 0xFFFF, 0) - cam->mtx.pos.y < 10.0f) {
                cam->mtx.pos.y = world_get_ground_height(&cam->mtx.pos, 0xFFFF, 0) - 10.0f;
                cam->base_offset.y = cam->mtx.pos.y - pose.m.pos.y;
            }
        }
        v3_zero(&cam->mtx.vel);
    } else {
        if (cam->orbit_speed > 0.0f) {
            prev_pos.v = cam->mtx.pos;
            cam->pitch_angle += cam->orbit_speed * dt;
            quat_from_cardinal_axis_angle(&q2.q, 1, cam->pitch_angle);
            quat_rotate_vector(&q2.q, &cam->base_offset, &cam->mtx.pos);
            cam->mtx.fwd = cam->mtx.pos;
            v3_neg_v110(&cam->mtx.fwd);
            vec3_normalize(&cam->mtx.fwd);
            v3_add_v109(&cam->mtx.pos, &pose.m.pos);
            cam->mtx.vel = cam->mtx.pos;
            v3_sub_v112(&cam->mtx.vel, &prev_pos.v);
        }
    }

    v3_set(&up.v, 0.0f, 1.0f, 0.0f);
    if (fabsf(cam->mtx.fwd.y) > 0.98f) {
        v3_set(&up.v, 0.0f, 0.0f, 1.0f);
    }
    vec3_cross(&right.v, &up.v, &cam->mtx.fwd);
    vec3_normalize(&right.v);
    vec3_cross(&cam->mtx.up, &cam->mtx.fwd, &right.v);
    vec3_normalize(&cam->mtx.up);

    if (!is_player_ent(((CamPlayerMgr *)g_player_craft_mgr), cam->target_id)) {
        f32 rx, ry, rz;
        f32 cx, cy, cz, sx, sy, sz;
        f32 sxcz, cxcz, cxsz, sxsz;

        camera_slerp_look_at_pose(cam, &pose.m, 0.99f, &cam->quat);
        pose_to_mtx34_scaled(&mtx2, cam, 1.0f);
        mtx43_decompose_pos_euler(&mtx2, &decomp_pos, &euler);
        euler.v.z = 0.0f;
        rx = euler.v.x * DEG2RAD_F;
        ry = euler.v.y * DEG2RAD_F;
        rz = euler.v.z;

        cx = __cosf(rx);
        sx = __sinf(rx);
        cy = __cosf(ry);
        sy = __sinf(ry);
        cz = __cosf(rz);
        sz = __sinf(rz);

        cxcz = cx * cz;
        cxsz = cx * sz;
        sxsz = sx * sz;
        sxcz = sx * cz;

        mtx2.m[0] = cxcz - sxsz * sy;
        mtx2.m[3] = -sz * cy;
        mtx2.m[6] = sxcz + cxsz * sy;
        mtx2.m[2] = -sx * cy;
        mtx2.m[8] = cx * cy;
        mtx2.m[4] = cz * cy;
        mtx2.m[5] = sy;
        mtx2.m[1] = cxsz + sxcz * sy;
        mtx2.m[7] = sxsz - cxcz * sy;

        matrix_scatter_copy_orthonormalize(cam, &mtx2);
        basis_orthonormalize(cam);
        matrix_to_quat(&mtx2, &cam->quat);
    }

    {
        u32 _n = (u32)cam;
        _n = (_n ^ 1) + (u32)cam;
        _n = (_n ^ 2) + (u32)cam;
    }
    camera_clamp_above_terrain(0, cam);
}

static __inline__ f32 vec3_dot_v117(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ f32 vec3_len_v119(Vec3f *v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ s32 vec3_near_zero_v121(Vec3f *v) {
    if (fabsf(v->x) < 0.0001f && fabsf(v->y) < 0.0001f && fabsf(v->z) < 0.0001f) {
        return 1;
    }
    return 0;
}

static __inline__ void vec3_add_v114(Vec3f *a, Vec3f *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

void camera_mode_flyby_update(CamObj *cam, s32 dt_bits, s32 init_flag) {

    Mtx34Pad st;
    Vec3Pad off;
    s32 id = cam->target_id;
    f32 scale;
    f32 speed;

    if (id == INVALID_IDX_U16) {
        return;
    }

    if (id < 0) {
        static_obj_get_pose(id, &st.m);
        st.m.vel.x = 0.0f;
        st.m.vel.y = 0.0f;
        st.m.vel.z = 0.0f;
    } else {
        EntObj *ent = actor_get_entry(id);
        if (ent == NULL) {
            return;
        }
        st.m = *F5_PTR_GET(ent->pose, Mtx34);
    }

    if (init_flag != 0) {
        if (vec3_dot_v117(&st.m.fwd, &st.m.vel) >= 0.0f || vec3_near_zero_v121(&st.m.vel)) {
            f32 fx = st.m.fwd.x;
            f32 fz = st.m.fwd.z;
            off.v.x = fx;
            off.v.y = 0.0f;
            off.v.z = fz;
        } else {
            off.v = st.m.vel;
            vec3_normalize(&off.v);
            off.v.y = -10.0f;
        }

        speed = 2.0f * vec3_len_v119(&st.m.vel);
        scale = (speed > 20.0f) ? speed : 20.0f;
        scale = (scale > 200.0f) ? 200.0f : scale;
        scale = (vec3_dot_v117(&off.v, &st.m.vel) < 0.0f) ? 20.0f : scale;

        off.v.x *= scale;
        off.v.y *= scale;
        off.v.z *= scale;

        cam->mtx.pos = off.v;
        cam->mtx.pos.y -= 2.0f;
        vec3_add_v114(&cam->mtx.pos, &st.m.pos);
    }

    if (world_get_ground_height(cam, 0xFFFF, 0) - cam->mtx.pos.y < 10.0f) {
        cam->mtx.pos.y = world_get_ground_height(cam, 0xFFFF, 0) - 10.0f;
    }

    camera_slerp_look_at_pose(cam, &st.m, 0.99f, &cam->quat);
    camera_clamp_above_terrain(0, cam);
}

static inline PlayerObj *get_player_v100(CamPlayerMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->players[idx], PlayerObj);
}

static inline CamSlotPair *cam_death_slot_at(u32 pair_idx) {
    return &g_camera_slots.pairs[pair_idx];
}

void camera_exit_death_view(u32 pair_idx) {

    u8 state = cam_death_slot_at(pair_idx)->state;
    if (state == CAM_MODE_DEATH_ORBIT) {
        goto restore_player_mode;
    }
    if (state != CAM_MODE_FLYBY) {
        return;
    }
restore_player_mode:
    camera_force_player_mode(pair_idx, F5_PTR_GET(get_player_v100(((CamPlayerMgr *)g_player_craft_mgr), pair_idx)->sub, ShipSub)->saved_mode_byte, F5_PTR_GET(get_player_v100(((CamPlayerMgr *)g_player_craft_mgr), pair_idx)->sub, ShipSub)->orbit_craft_id);
}

static inline PlayerObj *get_player_v101(CamPlayerMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->players[idx], PlayerObj);
}

void camera_exit_turret_mode(u32 pair_idx) {

    CamState next_cam;
    CamSlotPair *slot = &g_camera_slots.pairs[pair_idx];

    if (slot->state == 7 && !(g_camera_slots.pairs[pair_idx].prev_flags & 1)) {
        PlayerObj *player = get_player_v101(((CamPlayerMgr *)g_player_craft_mgr), pair_idx);
        CamSlotPair *slot_ref = &g_camera_slots.pairs[pair_idx];
        camera_init_mode(&next_cam, F5_PTR_GET(player->sub, ShipSub)->saved_mode_byte, slot_ref->target_id);
        camera_transition_to(pair_idx, &next_cam, 2.0f);
    }
}

void camera_enter_alt_chase_mode(s32 pair_idx, s32 target_id) {

    CamSlotEntry next_cam;
    CamSlotEntry *slot = &g_camera_slots.slots[pair_idx][0];

    if (!(slot->flags & 1) || (slot->mode != CAM_MODE_ALT_CHASE)) {
        F5_PTR_GET(F5_PTR(PlayerObj, g_player_ship)->sub, CamTurretPlayerSub)->idle_orbit_timer = 0;
        camera_init_mode(&next_cam, CAM_MODE_ALT_CHASE, target_id);
        next_cam.roll_blend = g_camera_slots.slots[0][0].roll_blend;
        camera_transition_to(pair_idx, &next_cam, 2.0f);
    }
}

static inline PlayerObj *get_player_v102(CamPlayerMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->players[idx], PlayerObj);
}

void camera_exit_alt_chase_mode(u32 pair_idx) {

    CamState next_cam;
    CamSlotPair *slot = &g_camera_slots.pairs[pair_idx];

    if ((slot->flags & 1) && slot->state == 10 && !(g_camera_slots.pairs[pair_idx].prev_flags & 1)) {
        PlayerObj *player = get_player_v102(((CamPlayerMgr *)g_player_craft_mgr), pair_idx);
        CamSlotPair *slot_ref = &g_camera_slots.pairs[pair_idx];
        camera_init_mode(&next_cam, F5_PTR_GET(player->sub, ShipSub)->saved_mode_byte, slot_ref->target_id);
        camera_transition_to(pair_idx, &next_cam, 2.0f);
    }
}

void camera_mode_orbit_nop(void) {
    u8 a[512];
    u16 x0;
    u16 x1;
    u16 x2;
    u16 x3;
    u16 x4;
    (void)&a;
    (void)&x0;
    (void)&x1;
    (void)&x2;
    (void)&x3;
    (void)&x4;
}

static __inline__ void v3_zero_v113(Vec3f *a) {
    a->x = 0.0f;
    a->y = 0.0f;
    a->z = 0.0f;
}

static __inline__ void v3_add_scaled(Vec3f *a, Vec3f *b, f32 s) {
    a->x += b->x * s;
    a->y += b->y * s;
    a->z += b->z * s;
}

static __inline__ f32 v3_dist_sq(Vec3f *a, Vec3f *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

static __inline__ s32 v3_is_zero(Vec3f *a) {
    return a->x == 0.0f && a->y == 0.0f && a->z == 0.0f;
}

void camera_mode_orbit_update(CamObj *cam, f32 dt, s32 init_flag) {

    Mtx34Pad target_mtx;
    Vec3Pad world_off;
    Mtx34Pad cam_mtx;
    Vec3Pad prev_pos;
    QuatPad orbit_q;
    Vec3Pad right_axis;
    Vec3Pad to_target;
    Mtx34iPad goal_mtx;
    PlayerObj *player;
    ShipSub *sub;
    EntObj *ent;

    player = F5_PTR(PlayerObj, g_player_ship);
    if (cam->target_id == INVALID_IDX_U16 || player == NULL) {
        return;
    }
    sub = F5_PTR_GET(player->sub, ShipSub);
    ent = actor_get_entry(cam->target_id);
    if (ent == NULL) {
        return;
    }
    target_mtx.m = *F5_PTR_GET(ent->pose, Mtx34);

    if (init_flag != 0) {
        if (!v3_is_zero(&cam->base_offset)) {
            pose_to_mtx34_scaled(&cam_mtx.m, cam, 1.0f);
            cam_mtx.m.vel.x = cam_mtx.m.vel.y = cam_mtx.m.vel.z = 0.0f;
            mtx34_transform_point(&cam_mtx.m, &cam->base_offset, &world_off.v);
            cam->base_offset = world_off.v;
            v3_add(&world_off.v, &cam->mtx.pos);
            cam->mtx.pos = world_off.v;
            if (world_get_ground_height(&cam->mtx.pos, 0xFFFF, 0) - cam->mtx.pos.y < 10.0f) {
                cam->mtx.pos.y = world_get_ground_height(&cam->mtx.pos, 0xFFFF, 0) - 10.0f;
                cam->base_offset.y = cam->mtx.pos.y - target_mtx.m.pos.y;
            }
            v3_zero_v113(&cam->mtx.vel);
        }
    } else {
        if (cam->orbit_speed > 0.0f && !has_flag(player->flags, PLAYER_FLAG_ORBIT_RETURNING)) {
            if (has_flag(player->flags, PLAYER_FLAG_ORBIT_ACTIVE)) {
                if (!(g_cam_blend_active_flags & 1)) {
                    cam->pitch_angle += cam->orbit_speed * dt;
                    if (fabsf(cam->pitch_angle) > 180.0f) {
                        cam->pitch_angle = 180.0f;
                    }
                }
                prev_pos.v = cam->mtx.pos;
                if (cam->pitch_angle != 0.0f) {
                    quat_from_cardinal_axis_angle(&orbit_q.q, 1, cam->pitch_angle);
                    quat_rotate_vector(&orbit_q.q, &cam->base_offset, &cam->mtx.pos);
                    v3_add(&cam->mtx.pos, &cam->idle_offset);
                }
                cam->mtx.vel = cam->mtx.pos;
                v3_sub(&cam->mtx.vel, &prev_pos.v);
            }
        }
    }

    if (!(g_mission_flags & MISSION_FLAG_HANGAR_ACTIVE)) {
        if (has_flag(player->flags, PLAYER_FLAG_ORBIT_RETURNING)) {
            to_target.v = target_mtx.m.pos;
            v3_sub(&to_target.v, &cam->mtx.pos);
            vec3_cross(&right_axis.v, &sub->orbit_mtx.up, &sub->orbit_mtx.fwd);
            vec3_normalize(&right_axis.v);
            goal_mtx.m = *(Mtx34i *)&sub->orbit_mtx;
            goal_mtx.m.tx = 0;
            goal_mtx.m.ty = 0;
            goal_mtx.m.tz = 0;
            if (g_current_level_id == LEVEL_QUEENS_GAMBIT) {
                v3_add_scaled(&goal_mtx.m.r0, &sub->orbit_mtx.fwd, 40.0f);
            } else {
                v3_add_scaled(&goal_mtx.m.r0, &sub->orbit_mtx.fwd, 70.0f);
            }
            v3_add_scaled(&goal_mtx.m.r0, &right_axis.v, 20.0f);
            v3_add_scaled(&goal_mtx.m.r0, &sub->orbit_mtx.up, -20.0f);
            if (v3_dist_sq(&cam->mtx.pos, &goal_mtx.m.r0) < 2.0f) {
                if (v3_dot(&sub->orbit_mtx.fwd, &to_target.v) > 0.0f) {
                    camera_exit_orbit_mode(0);
                    sub->idle_orbit_timer = 0.0f;
                    g_inactivity_timer = 0.0f;
                    player->flags &= ~PLAYER_FLAG_ORBIT_RETURNING;
                    player->flags &= ~PLAYER_FLAG_ORBIT_ACTIVE;
                }
            }
            camera_follow_target_smooth(cam, (Mtx34 *)&goal_mtx.m, 0.0f, dt, 0);
        } else {
            if (!has_flag(player->flags, PLAYER_FLAG_ORBIT_ACTIVE) && !(g_cam_blend_active_flags & 1)) {
                camera_exit_orbit_mode(0);
                sub->idle_orbit_timer = 0.0f;
                g_inactivity_timer = 0.0f;
                sub->idle_orbit_timer = 0.0f;
                player->flags &= ~PLAYER_FLAG_ORBIT_RETURNING;
                player->flags &= ~PLAYER_FLAG_ORBIT_ACTIVE;
            }
        }
    }

    if (!has_flag(player->flags, PLAYER_FLAG_ORBIT_RETURNING)) {
        target_mtx.m.up.x = 0.0f;
        target_mtx.m.up.z = 0.0f;
        target_mtx.m.up.y = 1.0f;
        target_mtx.m.pos = cam->idle_offset;
    }

    if (!has_flag(player->flags, PLAYER_FLAG_ORBIT_ACTIVE) || has_flag(player->flags, PLAYER_FLAG_ORBIT_RETURNING)) {
        target_mtx.m.pos = sub->orbit_mtx.pos;
        if (g_current_level_id == LEVEL_QUEENS_GAMBIT) {
            v3_add_scaled(&target_mtx.m.pos, &sub->orbit_mtx.fwd, 40.0f);
        } else {
            v3_add_scaled(&target_mtx.m.pos, &sub->orbit_mtx.fwd, 70.0f);
        }
    }

    camera_slerp_look_at_pose(cam, &target_mtx.m, 0.99f, &cam->quat);
}

static inline void set_vec3_v108(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void camera_enter_orbit_mode(s32 pair_idx, s32 target_id, Mtx34 *anchor_mtx) {

    CamState next_cam;
    CamSlotPair *slot = &g_camera_slots.pairs[pair_idx];

    if (!(slot->flags & 1) || slot->state != 8) {
        f32 blend;

        camera_init_mode(&next_cam, CAM_MODE_ORBIT, target_id);
        if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
            set_vec3_v108(&next_cam.offset, 0.0f, -2.0f, 30.0f);
        } else if (g_current_level_id == LEVEL_QUEENS_GAMBIT) {
            set_vec3_v108(&next_cam.offset, 0.0f, -80.0f, 50.0f);
        } else {
            set_vec3_v108(&next_cam.offset, 0.0f, -100.0f, 100.0f);
        }
        next_cam.mtx = *anchor_mtx;
        next_cam.pos = *(Vec3f *)anchor_mtx;
        blend = 2.0f;
        if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
            blend = 0.0f;
        }
        camera_transition_to(pair_idx, &next_cam, blend);
    }
}

static inline PlayerObj *get_player_v103(CamPlayerMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->players[idx], PlayerObj);
}

void camera_exit_orbit_mode(u32 pair_idx) {

    CamState next_cam;
    CamSlotPair *slot = &g_camera_slots.pairs[pair_idx];

    if ((slot->flags & 1) && slot->state == 8 && !(g_camera_slots.pairs[pair_idx].prev_flags & 1)) {
        f32 blend;

        camera_init_mode(&next_cam, F5_PTR_GET(get_player_v103(((CamPlayerMgr *)g_player_craft_mgr), pair_idx)->sub, ShipSub)->saved_mode_byte, F5_PTR_GET(get_player_v103(((CamPlayerMgr *)g_player_craft_mgr), pair_idx)->sub, ShipSub)->orbit_craft_id);
        blend = 1.0f;
        if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
            blend = 0.0f;
        }
        camera_transition_to(pair_idx, &next_cam, blend);
    }
}

s32 camera_is_orbit_settled(s32 pair_idx) {

    CamSlotEntry *slot = &g_camera_slots.slots[pair_idx][0];
    s32 settled;

    if (!(slot->flags & 1) || (slot->mode != 8)) {
        return 0;
    }
    if (!(g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)) {
        return (g_camera_slots.slots[0][1].flags & 1) ^ 1;
    }
    settled = 0;
    if (!(slot->cur_speed > 0.0f)) {
        settled = 1;
    }
    return settled;
}

void camera_enter_cutscene_mode(s32 pair_idx) {

    CamState next_cam;
    CamCutscenePairCopy *slot_copy = &g_camera_slots.cutscene_copy_slots[pair_idx];
    CamSlotPair *slot_hdr = &g_camera_slots.pairs[pair_idx];

    if (!(slot_hdr->flags & 1) || slot_hdr->state != 9) {
        CamCutsceneSlotCopy *dst;

        camera_init_mode(&next_cam, CAM_MODE_CUTSCENE, 0xFFFF);
        camera_transition_to(pair_idx, &next_cam, 0.0f);
        dst = &g_active_cameras[pair_idx];
        *dst = slot_copy->sub;
    }
}

static inline PlayerObj *get_player_v104(CamPlayerMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->players[idx], PlayerObj);
}

void camera_exit_cutscene_mode(u32 pair_idx) {

    CamSlotPair *slot = &g_camera_slots.pairs[pair_idx];
    if ((slot->flags & 1) && slot->state == 9) {
        camera_force_player_mode(pair_idx, F5_PTR_GET(get_player_v104(((CamPlayerMgr *)g_player_craft_mgr), pair_idx)->sub, ShipSub)->saved_mode_byte, F5_PTR_GET(get_player_v104(((CamPlayerMgr *)g_player_craft_mgr), pair_idx)->sub, ShipSub)->orbit_craft_id);
    }
}

f32 ctrl_binding_is_inverted(CtrlBinding *binding, void *pad_ctx) {
    if (binding->is_inverted != 0) {
        return 1.0f;
    }
    return 0.0f;
}

f32 ctrl_binding_get_deadzone_x(CtrlBinding *binding) {
    return binding->deadzone_x;
}

f32 ctrl_binding_get_deadzone_y(CtrlBinding *binding) {
    return binding->deadzone_y;
}

f32 ctrl_binding_get_sens_x(CtrlBinding *binding) {
    return binding->sens_x;
}

f32 ctrl_binding_get_sens_y(CtrlBinding *binding) {
    return binding->sens_y;
}

void mtx33_from_euler_deg(f32 *mtx, f32 rx, f32 ry, f32 rz) {
    f32 cx, sx, cy, sy, cz, sz;
    f32 cc, cs, ss, sc;

    rx *= DEG2RAD_F;
    cx = fcos(rx);
    sx = fsin(rx);
    ry *= DEG2RAD_F;
    cy = fcos(ry);
    sy = fsin(ry);
    rz *= DEG2RAD_F;
    cz = fcos(rz);
    sz = fsin(rz);

    cc = cx * cz;
    cs = cx * sz;
    ss = sx * sz;
    sc = sx * cz;

    mtx[0] = cc - (ss * sy);
    mtx[3] = -sz * cy;
    mtx[6] = sc + (cs * sy);
    mtx[2] = -sx * cy;
    mtx[8] = cx * cy;
    mtx[4] = cz * cy;
    mtx[5] = sy;
    mtx[1] = cs + (sc * sy);
    mtx[7] = ss - (cc * sy);
}

void camera_mode_free_init(CamInit *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->pad_ptr, void, g_pad_slots);
    cam->quat_w = 1.0f;
    cam->quat_x = 0.0f;
    cam->quat_y = 0.0f;
    cam->quat_z = 0.0f;
    cam->aspect_scale = 0.75f;
    if (g_is_indoor_sector_level != 0 && !(g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)) {
        cam->fov = 75.0f;
    } else {
        cam->fov = 45.0f;
    }
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 7.0f;
    cam->roll_blend = 1.0f;
    F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, camera_mode_free_update);
}

void camera_mode_topdown_init(CamInitIntZero *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->pad_ptr, void, g_pad_slots);
    cam->quat_w = 1.0f;
    cam->quat_x = 0.0f;
    cam->quat_y = 0.0f;
    cam->quat_z = 0.0f;
    cam->aspect_scale = 0.75f;
    cam->fov = 45.0f;
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 30.0f;
    F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, camera_mode_topdown_update);
    cam->target_id = INVALID_IDX_U16;
    cam->bank_angle = 0;
    cam->bank_blend = 0.3f;
    cam->coll_radius = 1.5f;
    cam->occluded_timer = 0;
    cam->roll_blend = 1.0f;
}

void camera_mode_death_orbit_init(CamInit *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->pad_ptr, void, g_pad_slots);
    cam->quat_w = 1.0f;
    cam->quat_x = 0.0f;
    cam->quat_y = 0.0f;
    cam->quat_z = 0.0f;
    cam->aspect_scale = 0.75f;
    cam->fov = 45.0f;
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 0.0f;
    vec3_set_cam(&cam->pos_offset, 0.0f, -30.0f, 30.0f);
    cam->cur_speed = 90.0f;
    cam->max_speed = 90.0f;
    cam->accel_limit = 90.0f;
    cam->prev_dt = 0.0f;
    F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, camera_mode_death_orbit_update);
    cam->target_id = 0xFFFF;
    cam->bank_blend = 0.3f;
    cam->bank_angle = 0.0f;
    cam->coll_radius = 1.5f;
    cam->occluded_timer = 0.0f;
    cam->roll_blend = 1.0f;
}

void camera_mode_flyby_init(CamInit *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->pad_ptr, void, g_pad_slots);
    cam->quat_w = 1.0f;
    cam->quat_x = 0.0f;
    cam->quat_y = 0.0f;
    cam->quat_z = 0.0f;
    cam->aspect_scale = 0.75f;
    cam->fov = 45.0f;
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 0.0f;
    vec3_set_cam(&cam->pos_offset, 0.0f, -10.0f, 20.0f);
    cam->cur_speed = 90.0f;
    cam->max_speed = 90.0f;
    cam->accel_limit = 90.0f;
    cam->prev_dt = 0.0f;
    F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, camera_mode_flyby_update);
    cam->target_id = 0xFFFF;
    cam->bank_blend = 0.3f;
    cam->bank_angle = 0.0f;
    cam->coll_radius = 1.5f;
    cam->occluded_timer = 0.0f;
    cam->roll_blend = 1.0f;
}

static inline s32 is_player_id_v107(CamPlayerMgr *mgr, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (id == mgr->ids[i]) {
            return 1;
        }
    }
    return 0;
}

void camera_enter_death_view(s32 pair_idx, s32 target_id, s32 style, CamDeathDirArg *dir_arg) {

    CamState next_cam;

    switch (style) {
        case CAM_STYLE_FLYBY:
            camera_init_mode(&next_cam, CAM_MODE_FLYBY, target_id);
            break;
        case CAM_STYLE_DEATH_ORBIT:
            camera_init_mode(&next_cam, CAM_MODE_DEATH_ORBIT, target_id);
            if (dir_arg != NULL) {
                next_cam.offset = dir_arg->vec;
                next_cam.offset.x *= 100.0f;
                next_cam.offset.y *= 100.0f;
                next_cam.offset.z *= 100.0f;
                next_cam.cur_speed = 0.0f;
                next_cam.update_fn(&next_cam, next_cam.cur_speed, 1);
            }
            break;
        default:
            camera_init_mode(&next_cam, CAM_MODE_DEATH_ORBIT, target_id);
            if (!is_player_id_v107(((CamPlayerMgr *)g_player_craft_mgr), target_id) || (fx_rand_int() & 1)) {
                next_cam.cur_speed = 0.0f;
            }
            break;
    }
    camera_transition_to(pair_idx, &next_cam, 0.1f);
}

static inline CamSlotPair *cam_turret_enter_slot_at(s32 pair_idx) {
    return &g_camera_slots.pairs[pair_idx];
}

void camera_enter_turret_mode(s32 pair_idx, s32 target_id) {

    CamState next_cam;
    if (cam_turret_enter_slot_at(pair_idx)->state != 7) {
        F5_PTR_GET(F5_PTR(PlayerObj, g_player_ship)->sub, CamTurretPlayerSub)->idle_orbit_timer = 0;
        camera_init_mode(&next_cam, CAM_MODE_TURRET, target_id);
        next_cam.roll_blend = g_camera_slots.pairs[0].roll_blend;
        camera_transition_to(pair_idx, &next_cam, 2.0f);
    }
}

void camera_mode_alt_chase_init(CamInitIntZero *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->pad_ptr, void, g_pad_slots);
    cam->quat_w = 1.0f;
    cam->quat_x = 0.0f;
    cam->quat_y = 0.0f;
    cam->quat_z = 0.0f;
    cam->aspect_scale = 0.75f;
    cam->fov = 45.0f;
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 7.0f;
    cam->cur_speed = 120.0f;
    cam->max_speed = 120.0f;
    cam->accel_limit = 120.0f;
    cam->prev_dt = 0;
    F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, camera_mode_chase_update);
    cam->target_id = 0xFFFF;
    cam->bank_angle = 0;
    cam->bank_blend = 0.3f;
    cam->coll_radius = 1.5f;
    cam->roll_blend = 1.0f;
}

void camera_mode_orbit_init(CamInit *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->pad_ptr, void, g_pad_slots);
    cam->quat_w = 1.0f;
    cam->quat_x = 0.0f;
    cam->quat_y = 0.0f;
    cam->quat_z = 0.0f;
    cam->aspect_scale = 0.75f;
    cam->fov = 45.0f;
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 0.0f;
    vec3_set_cam(&cam->pos_offset, 0.0f, 0.0f, 0.0f);
    cam->cur_speed = 0.0f;
    cam->max_speed = 120.0f;
    cam->accel_limit = 120.0f;
    cam->prev_dt = 0.0f;
    if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
        F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, camera_mode_orbit_nop);
    } else {
        F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, camera_mode_orbit_update);
    }
    cam->target_id = 0xFFFF;
    cam->bank_angle = 0.0f;
    cam->bank_blend = 0.3f;
    cam->coll_radius = 1.5f;
    cam->occluded_timer = 0.0f;
    cam->roll_blend = 1.0f;
}

void camera_mode_cutscene_init(CamInit *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->pad_ptr, void, g_pad_slots);
    cam->quat_w = 1.0f;
    cam->quat_x = 0.0f;
    cam->quat_y = 0.0f;
    cam->quat_z = 0.0f;
    cam->aspect_scale = 0.75f;
    cam->fov = 45.0f;
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 0.0f;
    vec3_set_cam(&cam->pos_offset, 0.0f, 0.0f, 0.0f);
    cam->cur_speed = 90.0f;
    cam->max_speed = 90.0f;
    cam->accel_limit = 90.0f;
    cam->prev_dt = 0.0f;
    F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, camera_mode_cutscene_update);
    cam->target_id = 0xFFFF;
    cam->bank_angle = 0.0f;
    cam->bank_blend = 0.3f;
    cam->coll_radius = 1.5f;
    cam->occluded_timer = 0.0f;
    cam->roll_blend = 1.0f;
}

static __inline__ void vec3_add_v115(Vec3f *dst, Vec3f *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static __inline__ void vec3_madd_v120(Vec3f *dst, Vec3f *dir, f32 s) {
    dst->x += s * dir->x;
    dst->y += s * dir->y;
    dst->z += s * dir->z;
}

void camera_mode_cutscene_update(CamObj *cam) {

    Mtx34 out_matrix;
    f32 dist;

    if (g_cam_free_mode_flag != 0) {
        return;
    }
    if (cam->target_id == INVALID_IDX_U16) {
        return;
    }
    if (cam->target_id < 0) {
        static_obj_get_pose(cam->target_id, &out_matrix);
        out_matrix.vel.x = 0.0f;
        out_matrix.vel.y = 0.0f;
        out_matrix.vel.z = 0.0f;
    } else {
        EntObj *obj = actor_get_entry(cam->target_id);
        if (obj == NULL) {
            return;
        }
        out_matrix = *F5_PTR_GET(obj->pose, Mtx34);
    }
    vec3_add_v115(&out_matrix.pos, &cam->look_offset);
    camera_slerp_look_at_pose(cam, &out_matrix, 1.0f, &cam->quat);
    dist = (g_is_indoor_sector_level != 0) ? -4.0f : -40.0f;
    vec3_madd_v120(&cam->mtx.pos, &cam->mtx.fwd, dist);
}
