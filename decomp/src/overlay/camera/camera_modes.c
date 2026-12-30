/* Merged Pure-C TU: overlay/rs3d/camera_modes (40 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_types.h"
#include "bfn_engine_structs.h"
#include "f5_fpu_intrinsics.h"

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
    u8 pad[0x74];
} Vec3Pad80;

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
    u8 pad00[0x14];
    u16 sector_id;
    u8 pad16[0x06];
} CamActorEntry;

typedef struct {
    Mtx34 mtx;                  /* 0x00 */
    F5_PTR_CELL(BfnHobInst) res;  /* 0x30 */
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
    u8 pad124[0x1E4];
    u8 bone_8;                  /* 0x308 */
    u8 pad309;                  /* 0x309 */
    u8 bone_def;                /* 0x30A */
    u8 bone_5;                  /* 0x30B */
    u8 pad30C[0x20];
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
    Vec3f n;
    f32 d;
} CamPlane;

typedef struct CamObj CamObj;
typedef void (*CamModeUpdateFn)(CamObj *, f32, s32);
typedef void (*CamModeInitFn)(CamObj *);

struct CamObj {
    Mtx34 mtx;                          /* 0x00 */
    CamPlane planes[5];                 /* 0x30 */
    Vec3f eye;                          /* 0x80 */
    Vec3f corners[4];                   /* 0x8C */
    Quat quat;                          /* 0xBC */
    u32 flags;                          /* 0xCC */
    u8 mode;                            /* 0xD0 */
    f32 aspect_scale;                   /* 0xD4 */
    f32 fov;                            /* 0xD8 */
    Vec3f base_offset;                  /* 0xDC */
    Vec3f look_offset;                  /* 0xE8 */
    Vec3f idle_offset;                  /* 0xF4 */
    Vec3f boost_offset;                 /* 0x100 */
    Vec3f accel_offset;                 /* 0x10C */
    Vec3f decel_offset;                 /* 0x118 */
    f32 offset_hold_timer;              /* 0x124 */
    s32 boost_settled;                  /* 0x128 */
    f32 pitch_angle;                    /* 0x12C */
    f32 zoom_dist;                      /* 0x130 */
    f32 orbit_speed;                    /* 0x134 */
    f32 max_speed;                      /* 0x138 */
    f32 accel_limit;                    /* 0x13C */
    f32 prev_dt;                        /* 0x140 */
    Vec3f prev_target_pos;              /* 0x144 */
    s32 target_id;                      /* 0x150 */
    f32 bank_angle;                     /* 0x154 */
    f32 bank_blend;                     /* 0x158 */
    f32 roll_damping;                   /* 0x15C */
    f32 coll_radius;                    /* 0x160 */
    f32 occluded_timer;                 /* 0x164 */
    f32 zoom_scale;                     /* 0x168 */
    f32 look_ramp_dur;                  /* 0x16C */
    f32 look_ramp_t;                    /* 0x170 */
    u16 sector_id;                      /* 0x174 */
    f32 roll_blend;                     /* 0x178 */
    F5_PTR_CELL(PadSlotRec) input;      /* 0x17C */
    F5_FPTR_CELL(CamModeUpdateFn) update_fn; /* 0x180 */
    F5_FPTR_CELL(CamModeInitFn) init_fn;     /* 0x184 */
};

typedef struct {
    CamObj slots[2];
} CamSlotPair;

typedef struct {
    CamObj cam;
    u8 pad_188[0x1C0 - 0x188];
} CamObjStackBuf;

typedef struct {
    u8 pad_00[0x10];
    Vec3f vec;
} CamDeathDirArg;

extern Mtx34 k_cam_identity_pose;
extern u8 g_is_indoor_sector_level;
extern BfnGameCtx g_game_ctx;
extern u8 g_game_paused;
extern F5_PTR_CELL(CamActorEntry) g_actor_entries;
extern u8 g_current_level_id;
extern f32 g_inactivity_timer;
extern s32 g_cam_blend_active_flags;
extern CamObj g_active_cameras[];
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
extern s32 sector_coll_sphere_sweep(u16, Vec3f *, Vec3f *, f32, BfnRayHit *, s32);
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

extern CamSlotPair g_camera_slots[];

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

    F5Vec3fPadded vx;
    F5Vec3fPadded vz;
    F5Vec3fPadded vp;
    Mtx44 mtx;
    f32 len;
    f32 len2;
    f32 d;

    out_pos->x = src_mtx->m[3][0];
    out_pos->y = src_mtx->m[3][1];
    out_pos->z = src_mtx->m[3][2];

    matrix_scatter_copy_orthonormalize(&mtx, src_mtx);

    vx.x = src_mtx->m[0][0];
    vx.y = src_mtx->m[1][0];
    vx.z = src_mtx->m[2][0];

    vz.x = mtx.m[0][3];
    vz.y = 0.0f;
    vz.z = mtx.m[1][1];

    len = vec3_len_v118((Vec3f *)&vz);
    if (len < 0.001f) {
        d = math_acos_via_asin_complement(-vx.x) * RAD2DEG_F;
        if ((vx.z > 0.0f) == (mtx.m[1][0] > 0.0f)) {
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
        d = (vz.x * mtx.m[0][3] + vz.y * mtx.m[1][0] + vz.z * mtx.m[1][1]) / len;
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

    vp.x = vz.z;
    vp.y = 0.0f;
    vp.z = -vz.x;
    len2 = vec3_len_v118((Vec3f *)&vp);

    if (len >= 0.001) {
        d = vec3_dot_v116((Vec3f *)&vp, (Vec3f *)&vx) / len2;
        if (d >= 1.0f) {
            out_euler->z = 0.0f;
        } else if (d <= -1.0f) {
            out_euler->z = 180.0f;
        } else {
            out_euler->z = math_acos_via_asin_complement(d) * RAD2DEG_F;
        }
        if (vx.y > 0.0f) {
            out_euler->z = -out_euler->z;
        }
    }
}

void camera_mode_free_update(CamObj *cam, f32 dt) {

    F5Vec3fPadded move;
    F5Vec3fPadded right;
    F5Vec4fPadded q1;
    F5Vec4fPadded q2;
    F5Vec4fPadded q3;
    f32 rate;
    s8 sx;
    s8 sy;

    if (F5_PTR_GET(cam->input, PadSlotRec)->status != 1) {
        return;
    }

    move.x = move.y = move.z = 0.0f;

    if (F5_PTR_GET(cam->input, PadSlotRec)->btns & B_BUTTON) {
        move.x += cam->mtx.fwd.x;
        move.y += cam->mtx.fwd.y;
        move.z += cam->mtx.fwd.z;
    }
    if (F5_PTR_GET(cam->input, PadSlotRec)->btns & A_BUTTON) {
        move.x -= cam->mtx.fwd.x;
        move.y -= cam->mtx.fwd.y;
        move.z -= cam->mtx.fwd.z;
    }
    if (F5_PTR_GET(cam->input, PadSlotRec)->btns & U_CBUTTONS) {
        move.x -= cam->mtx.up.x;
        move.y -= cam->mtx.up.y;
        move.z -= cam->mtx.up.z;
    }
    if (F5_PTR_GET(cam->input, PadSlotRec)->btns & D_CBUTTONS) {
        move.x += cam->mtx.up.x;
        move.y += cam->mtx.up.y;
        move.z += cam->mtx.up.z;
    }
    if (F5_PTR_GET(cam->input, PadSlotRec)->btns & L_CBUTTONS) {
        vec3_cross((Vec3f *)&right, &cam->mtx.fwd, &cam->mtx.up);
        move.x += right.x;
        move.y += right.y;
        move.z += right.z;
    }
    if (F5_PTR_GET(cam->input, PadSlotRec)->btns & R_CBUTTONS) {
        vec3_cross((Vec3f *)&right, &cam->mtx.fwd, &cam->mtx.up);
        move.x -= right.x;
        move.y -= right.y;
        move.z -= right.z;
    }

    {
        u16 btn = F5_PTR_GET(cam->input, PadSlotRec)->btns;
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

    sx = F5_PTR_GET(cam->input, PadSlotRec)->stick_x;
    if ((sx < 0 ? -sx : sx) >= 11) {
        quat_from_cardinal_axis_angle((Quat *)&q1, 1, ((f32)F5_PTR_GET(cam->input, PadSlotRec)->stick_x * rate) / 127.0f);
    } else {
        quat_from_cardinal_axis_angle((Quat *)&q1, 1, 0.0f);
    }

    sy = F5_PTR_GET(cam->input, PadSlotRec)->stick_y;
    if ((sy < 0 ? -sy : sy) >= 11) {
        vec3_cross((Vec3f *)&right, &cam->mtx.fwd, &cam->mtx.up);
        drive_trig_pair_step((Quat *)&q3, (Vec3f *)&right, ((f32)F5_PTR_GET(cam->input, PadSlotRec)->stick_y * rate) / 127.0f);
        *(Quat *)&q2 = *(Quat *)&q1;
        quat_multiply((Quat *)&q3, (Quat *)&q2, (Quat *)&q1);
    }

    {
        u16 btn = F5_PTR_GET(cam->input, PadSlotRec)->btns;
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

    cam->mtx.pos.x += move.x * rate;
    cam->mtx.pos.y += move.y * rate;
    cam->mtx.pos.z += move.z * rate;
    quat_rotate_vector(&q1, &cam->mtx.fwd, &cam->mtx.fwd);
    quat_rotate_vector(&q1, &cam->mtx.up, &cam->mtx.up);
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

void camera_mode_chase_init(CamObj *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->input, PadSlotRec, (PadSlotRec *)g_pad_slots);
    cam->quat.x = 1.0f;
    cam->quat.y = 0.0f;
    cam->quat.z = 0.0f;
    cam->quat.w = 0.0f;
    cam->aspect_scale = 0.75f;
    if (g_is_indoor_sector_level != 0) {
        cam->fov = 75.0f;
    } else {
        cam->fov = 45.0f;
    }
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 7.0f;
    vec3_set_cam(&cam->base_offset, 0.0f, -2.25f, -5.2f);
    vec3_scale_xyz(&cam->base_offset, 0.6f);
    vec3_set_cam(&cam->look_offset, 0.0f, -0.5f, 10.25f);
    vec3_scale_xyz(&cam->base_offset, 1.40625f);
    vec3_scale_xyz(&cam->look_offset, 1.40625f);
    cam->orbit_speed = 0.0f;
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
    cam->look_ramp_t = cam->orbit_speed;
    cam->look_ramp_dur = cam->orbit_speed;
}

static __inline__ void vec3_scale_xzy(Vec3f *v, f32 s) {
    v->x *= s;
    v->z *= s;
    v->y *= s;
}

void camera_mode_chase_close_init(CamObj *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->input, PadSlotRec, (PadSlotRec *)g_pad_slots);
    cam->quat.x = 1.0f;
    cam->quat.y = 0.0f;
    cam->quat.z = 0.0f;
    cam->quat.w = 0.0f;
    cam->aspect_scale = 0.75f;
    if (g_is_indoor_sector_level != 0) {
        cam->fov = 75.0f;
    } else {
        cam->fov = 45.0f;
    }
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 7.0f;
    vec3_set_cam(&cam->base_offset, 0.0f, -1.0f, -3.0f);
    vec3_set_cam(&cam->look_offset, 0.0f, 0.0f, 0.0f);
    cam->orbit_speed = 180.0f;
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

void camera_mode_chase_far_init(CamObj *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->input, PadSlotRec, (PadSlotRec *)g_pad_slots);
    cam->quat.x = 1.0f;
    cam->quat.y = 0.0f;
    cam->quat.z = 0.0f;
    cam->quat.w = 0.0f;
    cam->aspect_scale = 0.75f;
    if (g_is_indoor_sector_level != 0) {
        cam->fov = 75.0f;
    } else {
        cam->fov = 45.0f;
    }
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 7.0f;
    vec3_set_cam(&cam->base_offset, 0.0f, -1.0f, -16.0f);
    vec3_set_cam(&cam->look_offset, 0.0f, 0.0f, 0.0f);
    cam->orbit_speed = 180.0f;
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

static __inline__ s32 find_idx(BfnPlayerCraftMgr *g, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0x45;
    }
    for (i = 0; i < 2; i++) {
        if (id == g->actor_ids[i]) {
            return i;
        }
    }
    return 0x45;
}

static __inline__ PlayerObj *get_player(BfnPlayerCraftMgr *g, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(g->slots[idx], PlayerObj);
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

    PadSlotRec *pad = &((PadSlotRec *)g_pad_slots)[idx];
    CtrlBinding *bind = (CtrlBinding *)((BfnPlayerCraftMgr *)g_player_craft_mgr)->ctrl[0];
    f32 acc;
    if (g_game_ctx.paused != 0 || pad->status != 1) {
        return 0.0f;
    }
    acc = 0.0f;
    if (bind->brake_btn1 != 0 && (pad->btns & bind->brake_btn1)) {
        acc = 1.0f;
    }
    if (acc == 0.0f && bind->brake_btn2 != 0) {
        acc += (pad->btns & bind->brake_btn2) ? 1.0f : 0.0f;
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

    PadSlotRec *pad = &((PadSlotRec *)g_pad_slots)[idx];
    CtrlBinding *bind = (CtrlBinding *)((BfnPlayerCraftMgr *)g_player_craft_mgr)->ctrl[0];
    f32 acc;
    if (g_game_ctx.paused != 0 || pad->status != 1) {
        return 0.0f;
    }
    acc = 0.0f;
    if (bind->boost_btn != 0 && (pad->btns & bind->boost_btn)) {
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

    PadSlotRec *pad = &((PadSlotRec *)g_pad_slots)[idx];
    CtrlBinding *bind = (CtrlBinding *)((BfnPlayerCraftMgr *)g_player_craft_mgr)->ctrl[idx];
    if (g_game_ctx.paused == 0 && pad->status == 1 && bind->cam_btn != 0) {
        return (pad->btns & bind->cam_btn) ? 1.0f : 0.0f;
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
    F5Vec3fPadded local_off;
    F5Vec3fPadded world_off;
    F5Vec3fPadded spawn_off;
    F5Vec4fPadded pitch_q;
    F5Vec3fPadded right_axis;
    F5Vec3fPadded prev_cam_pos;
    Mtx34Pad target_mtx;
    Vec3Pad80 ground_probe;
    F5Vec3fPadded saved_goal_pos;
    F5Vec3fPadded cam_delta;
    F5Vec3fPadded ship_pivot;
    BfnRayHit hit;
    F5Vec3fPadded snap_off;
    F5Vec3fPadded look_off;
    F5Vec3fPadded to_ship;
    F5Vec3fPadded fwd_xz;
    F5Vec3fPadded ground_xz;
    F5Vec3fPadded pitch_arm;
    F5Vec3fPadded pitch_arm_src;
    F5Vec3fPadded to_look;
    F5Vec3fPadded to_ship_level;
    F5Mtx3x3Padded rot_mtx;
    F5Vec3fPadded decomp_pos;
    F5Vec3fPadded decomp_euler;
    s32 idx;
    PlayerObj *player;
    ShipSub *sub;
    s32 zoom_changed;
    s32 check_facing;

    idx = find_idx(((BfnPlayerCraftMgr *)g_player_craft_mgr), cam->target_id);
    player = get_player(((BfnPlayerCraftMgr *)g_player_craft_mgr), idx);
    if (player == NULL) {
        return;
    }
    sub = F5_PTR_GET(player->sub, ShipSub);
    if (init_flag != 0) {
        if (g_is_indoor_sector_level != 0) {
            *(Vec3f *)&local_off = cam->base_offset;
            quat_rotate_vector(&sub->quat, (Vec3f *)&local_off, (Vec3f *)&world_off);
            cam->mtx.pos = sub->mtx.pos;
            cam->sector_id = F5_PTR_GET(sub->res, BfnHobInst)->sector_id;
            camera_try_move(cam, (Vec3f *)&world_off, 1);
        } else {
            if (!has_flag(player->flags, PLAYER_FLAG_ORBIT_ACTIVE) && sub->idle_orbit_timer > 0.0f) {
                v3_set((Vec3f *)&spawn_off, 20.0f, -1.0f, 40.0f);
                if (player->flags & 8) {
                    spawn_off.z = 20.0f;
                    spawn_off.y = -15.0f;
                    spawn_off.x = 15.0f;
                } else {
                    spawn_off.y = 15.0f;
                }
            } else {
                *(Vec3f *)&spawn_off = cam->base_offset;
            }
            apply_offset(&sub->quat, &sub->mtx.pos, (Vec3f *)&spawn_off, &cam->mtx.pos);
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

    vec3_cross((Vec3f *)&right_axis, &sub->mtx.up, &sub->mtx.fwd);
    vec3_normalize((Vec3f *)&right_axis);

    *(Vec3f *)&prev_cam_pos = cam->mtx.pos;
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

    *(Vec3f *)&saved_goal_pos = target_mtx.m.pos;
    *(Vec3f *)&cam_delta = target_mtx.m.pos;
    v3_sub((Vec3f *)&cam_delta, &cam->mtx.pos);

    do {
        check_facing = 0;
        if (g_is_indoor_sector_level == 0 && sub->idle_orbit_timer > 0.0f) {
            check_facing = 1;
        }
    } while (0);

    if (camera_indoor_ray_clear(cam, (Vec3f *)&cam_delta) != 0) {
        camera_follow_target_smooth(cam, &target_mtx.m, get_cam_blend(cam), dt, check_facing);
        cam->occluded_timer = 0.0f;
    } else {
        s32 too_close = 0;
        *(Vec3f *)&ship_pivot = sub->mtx.pos;
        ship_pivot.y -= player->body_height - 0.1f;
        *(Vec3f *)&cam_delta = target_mtx.m.pos;
        v3_sub((Vec3f *)&cam_delta, (Vec3f *)&ship_pivot);
        if (fabsf(cam_delta.x) < 0.0001f && fabsf(cam_delta.y) < 0.0001f && fabsf(cam_delta.z) < 0.0001f) {
            too_close = 1;
        }
        if (too_close != 0 || sector_coll_sphere_sweep(F5_PTR_GET(sub->res, BfnHobInst)->sector_id, (Vec3f *)&ship_pivot, (Vec3f *)&cam_delta, cam->coll_radius + 0.1f, &hit, 0x3F) == 0) {
            hit.t = 1.0f;
        }
        hit.t *= 0.9f;
        cam_delta.x *= hit.t;
        cam_delta.y *= hit.t;
        cam_delta.z *= hit.t;
        target_mtx.m.pos = *(Vec3f *)&ship_pivot;
        v3_add(&target_mtx.m.pos, (Vec3f *)&cam_delta);
        *(Vec3f *)&cam_delta = target_mtx.m.pos;
        v3_sub((Vec3f *)&cam_delta, &cam->mtx.pos);
        if (camera_indoor_ray_clear(cam, (Vec3f *)&cam_delta) != 0) {
            camera_follow_target_smooth(cam, &target_mtx.m, get_cam_blend(cam), dt, check_facing);
            cam->occluded_timer = 0.0f;
        } else {
            target_mtx.m.pos.x = 0.0f;
            target_mtx.m.pos.y = -2.0f;
            target_mtx.m.pos.z = -2.0f;
            quat_rotate_vector(&sub->quat, &target_mtx.m.pos, (Vec3f *)&cam_delta);
            target_mtx.m.pos = *(Vec3f *)&cam_delta;
            v3_add(&target_mtx.m.pos, &sub->mtx.pos);
            *(Vec3f *)&cam_delta = target_mtx.m.pos;
            v3_sub((Vec3f *)&cam_delta, &cam->mtx.pos);
            if (camera_indoor_ray_clear(cam, (Vec3f *)&cam_delta) != 0) {
                camera_follow_target_smooth(cam, &target_mtx.m, get_cam_blend(cam), dt, check_facing);
                cam->occluded_timer = 0.0f;
            } else {
                target_mtx.m.pos = sub->mtx.pos;
                target_mtx.m.pos.y -= 2.0f;
                *(Vec3f *)&cam_delta = target_mtx.m.pos;
                v3_sub((Vec3f *)&cam_delta, &cam->mtx.pos);
                if (camera_indoor_ray_clear(cam, (Vec3f *)&cam_delta) != 0) {
                    camera_follow_target_smooth(cam, &target_mtx.m, get_cam_blend(cam), dt, check_facing);
                    cam->occluded_timer = 0.0f;
                } else {
                    target_mtx.m.pos = *(Vec3f *)&saved_goal_pos;
                    cam->occluded_timer += dt;
                    if (cam->occluded_timer > 0.5f) {
                        *(Vec3f *)&cam_delta = cam->base_offset;
                        quat_rotate_vector(&sub->quat, (Vec3f *)&cam_delta, (Vec3f *)&snap_off);
                        cam->mtx.pos = sub->mtx.pos;
                        cam->sector_id = F5_PTR_GET(sub->res, BfnHobInst)->sector_id;
                        camera_try_move(cam, (Vec3f *)&snap_off, 1);
                        sound_listener_snap_to_camera();
                    } else {
                        camera_follow_target_smooth(cam, &target_mtx.m, get_cam_blend(cam), dt, check_facing);
                    }
                }
            }
        }
    }

    target_mtx.m = sub->mtx;
    *(Vec3f *)&look_off = cam->look_offset;
    if (g_is_indoor_sector_level == 0 && sub->idle_orbit_timer > 0.0f) {
        *(Vec3f *)&to_ship = sub->mtx.pos;
        v3_sub((Vec3f *)&to_ship, &cam->mtx.pos);
        vec3_normalize((Vec3f *)&to_ship);
        if (v3_dot((Vec3f *)&to_ship, &sub->mtx.fwd) >= 0.0f) {
            cam->look_ramp_t += dt;
            if (cam->look_ramp_t < cam->look_ramp_dur) {
                look_off.z *= fmin_lt(cam->look_ramp_t / cam->look_ramp_dur, 1.0f);
            } else {
                cam->look_ramp_t = cam->look_ramp_dur;
            }
        } else {
            look_off.z = 0.0f;
            cam->look_ramp_t = 0.0f;
        }
    }

    quat_rotate_vector(&sub->quat, (Vec3f *)&look_off, &target_mtx.m.pos);
    v3_add(&target_mtx.m.pos, &sub->mtx.pos);

    if (!(player->flags & 4)) {
        if (((player->flags & 8) && sub->ground_norm_y < 0.99f) || cam->pitch_angle > 0.0f) {
            fwd_xz.x = sub->mtx.fwd.x;
            fwd_xz.y = 0.0f;
            fwd_xz.z = sub->mtx.fwd.y;
            ground_xz.x = sub->ground_norm_x;
            ground_xz.y = 0.0f;
            ground_xz.z = sub->ground_norm_z;
            vec3_normalize((Vec3f *)&fwd_xz);
            vec3_normalize((Vec3f *)&ground_xz);
            if (sub->ground_norm_y < 0.99f && fabsf(three_component_dot_product((Vec3f *)&fwd_xz, (Vec3f *)&ground_xz)) > 0.1f) {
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
            *(Vec3f *)&pitch_arm = cam->mtx.pos;
            v3_sub((Vec3f *)&pitch_arm, &target_mtx.m.pos);
            pitch_arm.x = -pitch_arm.x;
            pitch_arm.y = -pitch_arm.y;
            pitch_arm.z = -pitch_arm.z;
            *(Vec3f *)&pitch_arm_src = *(Vec3f *)&pitch_arm;
            drive_trig_pair_step((Quat *)&pitch_q, (Vec3f *)&right_axis, cam->pitch_angle);
            quat_rotate_vector(&pitch_q, (Vec3f *)&pitch_arm_src, (Vec3f *)&pitch_arm);
            v3_add(&target_mtx.m.pos, (Vec3f *)&pitch_arm);
        }
    }

    if (g_is_indoor_sector_level == 0) {
        if (!(player->flags & 4)) {
            f32 ang;
            *(Vec3f *)&to_look = target_mtx.m.pos;
            v3_sub((Vec3f *)&to_look, &cam->mtx.pos);
            *(Vec3f *)&to_ship_level = sub->mtx.pos;
            v3_sub((Vec3f *)&to_ship_level, &cam->mtx.pos);
            vec3_normalize((Vec3f *)&to_ship_level);
            to_ship_level.y *= sqrtf(to_look.x * to_look.x + to_look.y * to_look.y + to_look.z * to_look.z);
            to_ship_level.x = to_look.x;
            to_ship_level.z = to_look.z;
            vec3_normalize((Vec3f *)&to_look);
            vec3_normalize((Vec3f *)&to_ship_level);
            ang = fabsf(math_acos_via_asin_complement(three_component_dot_product((Vec3f *)&to_look, (Vec3f *)&to_ship_level)) * RAD2DEG_F);
            if (ang > 8.0f) {
                look_off.z *= 1.0f - fmin_gt((ang - 8.0f) * 0.0625f, 1.0f);
            }
            quat_rotate_vector(&sub->quat, (Vec3f *)&look_off, &target_mtx.m.pos);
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
        if ((g_game_ctx.flags & 8) && init_flag == 0 && read_cam_btn(idx) == 0.0f) {
            look_back = 1;
        }
        camera_track_pose_roll_damped(cam, &target_mtx.m, look_back);
    }

    if (!(g_game_ctx.flags & 8)) {
        f32 ax, ay, az;
        f32 cx, sx, cy, sy, cz, sz;
        f32 cx_cz, cx_sz, sx_sz, sx_cz;

        pose_to_mtx34_scaled(&rot_mtx, cam, 1.0f);
        mtx43_decompose_pos_euler(&rot_mtx, (Vec3f *)&decomp_pos, (Vec3f *)&decomp_euler);
        decomp_euler.z = 0.0f;
        ax = decomp_euler.x * DEG2RAD_F;
        ay = decomp_euler.y * DEG2RAD_F;
        az = decomp_euler.z;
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

    BfnActorEntry *obj = actor_get_entry(cam->target_id);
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

void camera_mode_cockpit_init(CamObj *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->input, PadSlotRec, (PadSlotRec *)g_pad_slots);
    cam->quat.x = 1.0f;
    cam->quat.y = 0.0f;
    cam->quat.z = 0.0f;
    cam->quat.w = 0.0f;
    cam->aspect_scale = 0.75f;
    if (g_is_indoor_sector_level != 0) {
        cam->fov = 75.0f;
    } else {
        cam->fov = 45.0f;
    }
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 7.0f;
    vec3_set_cam(&cam->base_offset, 0.0f, -2.25f, -5.2f);
    vec3_scale_xyz(&cam->base_offset, 0.6f);
    vec3_set_cam(&cam->look_offset, 0.0f, -0.5f, 10.25f);
    vec3_scale_xyz(&cam->base_offset, 1.40625f);
    vec3_scale_xyz(&cam->look_offset, 1.40625f);
    cam->orbit_speed = 120.0f;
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

    PadSlotRec *pad = &((PadSlotRec *)g_pad_slots)[idx];
    CtrlBinding *bind = (CtrlBinding *)((BfnPlayerCraftMgr *)g_player_craft_mgr)->ctrl[idx];
    f32 acc;
    if (g_game_paused != 0 || pad->status != 1) {
        return 0.0f;
    }
    acc = 0.0f;
    if (bind->pos_btn != 0 && (pad->btns & bind->pos_btn)) {
        acc += bind->btn_val;
    }
    if (bind->neg_btn != 0 && (pad->btns & bind->neg_btn)) {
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

static __inline__ s32 find_idx_v99(BfnPlayerCraftMgr *g, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0x45;
    }
    for (i = 0; i < 2; i++) {
        if (id == g->actor_ids[i]) {
            return i;
        }
    }
    return 0x45;
}

static __inline__ PlayerObj *get_player_v106(BfnPlayerCraftMgr *g, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(g->slots[idx], PlayerObj);
}

void camera_mode_cockpit_update(CamObj *cam, f32 dt, s32 init_flag) {

    Mtx34Pad target_mtx;
    F5Vec3fPadded move_delta;
    F5Vec3fPadded vel_lag;
    F5Vec3fPadded fwd_xz;
    F5Vec3fPadded ground_xz;
    F5Vec3fPadded pitch_arm;
    F5Vec3fPadded pitch_arm_src;
    F5Vec3fPadded right_axis;
    F5Vec4fPadded pitch_q;
    s32 idx;
    PlayerObj *player;
    ShipSub *sub;
    s32 active;

    idx = find_idx_v99(((BfnPlayerCraftMgr *)g_player_craft_mgr), cam->target_id);
    player = get_player_v106(((BfnPlayerCraftMgr *)g_player_craft_mgr), idx);
    if (player != NULL) {

    if (init_flag != 0 && cam->mode == 6) {
        cam->roll_blend = 0.0f;
    }
    sub = F5_PTR_GET(player->sub, ShipSub);
    target_mtx.m = cam->mtx;

    apply_offset(&sub->quat, &sub->mtx.pos, &cam->base_offset, &target_mtx.m.pos);

    if (cam->prev_dt < dt && cam->prev_dt != 0.0f) {
        f32 dsq;
        *(Vec3f *)&move_delta = target_mtx.m.pos;
        v3_sub((Vec3f *)&move_delta, &cam->mtx.pos);
        dsq = move_delta.x * move_delta.x + move_delta.y * move_delta.y + move_delta.z * move_delta.z;
        if (dsq > 0.01f) {
            f32 inv = 1.0f / sqrtf(dsq);
            v3_scale((Vec3f *)&move_delta, inv);
            v3_scale((Vec3f *)&move_delta, dt - cam->prev_dt);
            v3_add(&cam->mtx.pos, (Vec3f *)&move_delta);
        }
        dt = cam->prev_dt;
    }

    cam->prev_dt = dt;
    *(Vec3f *)&move_delta = target_mtx.m.pos;
    v3_sub((Vec3f *)&move_delta, &cam->mtx.pos);
    if (sub->cur_speed > 0.01f) {
        *(Vec3f *)&vel_lag = sub->mtx.vel;
        v3_scale((Vec3f *)&vel_lag, -1.0f / player->max_speed);
        v3_add((Vec3f *)&move_delta, (Vec3f *)&vel_lag);
    }
    cam->mtx.vel = *(Vec3f *)&move_delta;
    v3_add(&cam->mtx.pos, (Vec3f *)&move_delta);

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
        fwd_xz.x = sub->mtx.fwd.x;
        fwd_xz.y = 0.0f;
        fwd_xz.z = sub->mtx.fwd.y;
        ground_xz.x = sub->ground_norm_x;
        ground_xz.y = 0.0f;
        ground_xz.z = sub->ground_norm_z;
        vec3_normalize((Vec3f *)&fwd_xz);
        vec3_normalize((Vec3f *)&ground_xz);
        if (active == 0) {
            cam->pitch_angle -= 1.0f;
            if (cam->pitch_angle < 0.0f) {
                cam->pitch_angle = 0.0f;
            }
        }
        *(Vec3f *)&pitch_arm = cam->mtx.pos;
        v3_sub((Vec3f *)&pitch_arm, &target_mtx.m.pos);
        v3_neg((Vec3f *)&pitch_arm);
        *(Vec3f *)&pitch_arm_src = *(Vec3f *)&pitch_arm;
        vec3_cross((Vec3f *)&right_axis, &sub->mtx.up, &sub->mtx.fwd);
        vec3_normalize((Vec3f *)&right_axis);
        drive_trig_pair_step((Quat *)&pitch_q, (Vec3f *)&right_axis, cam->pitch_angle);
        quat_rotate_vector(&pitch_q, (Vec3f *)&pitch_arm_src, (Vec3f *)&pitch_arm);
        target_mtx.m.pos.x += pitch_arm.x;
        target_mtx.m.pos.y += pitch_arm.y;
        target_mtx.m.pos.z += pitch_arm.z;
    }

    camera_slerp_look_at_pose(cam, &target_mtx.m, 0.99f, &cam->quat);
    }
}

void camera_mode_turret_init(CamObj *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->input, PadSlotRec, (PadSlotRec *)g_pad_slots);
    cam->quat.x = 1.0f;
    cam->quat.y = 0.0f;
    cam->quat.z = 0.0f;
    cam->quat.w = 0.0f;
    cam->aspect_scale = 0.75f;
    if (g_is_indoor_sector_level != 0) {
        cam->fov = 75.0f;
    } else {
        cam->fov = 45.0f;
    }
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 7.0f;
    vec3_set_cam(&cam->base_offset, 0.0f, -2.25f, -5.2f);
    vec3_scale_xyz(&cam->base_offset, 0.6f);
    vec3_set_cam(&cam->look_offset, 0.0f, -0.5f, 10.25f);
    vec3_scale_xyz(&cam->base_offset, 1.40625f);
    vec3_scale_xyz(&cam->look_offset, 1.40625f);
    cam->orbit_speed = 120.0f;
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

static inline PlayerObj *get_player_v105(BfnPlayerCraftMgr *tbl, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(tbl->slots[idx], PlayerObj);
}

static inline s32 find_slot(BfnPlayerCraftMgr *tbl, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0x45;
    }
    for (i = 0; i < 2; i++) {
        if (id == tbl->actor_ids[i]) {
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

    obj = get_player_v105(((BfnPlayerCraftMgr *)g_player_craft_mgr), find_slot(((BfnPlayerCraftMgr *)g_player_craft_mgr), cam->target_id));
    if (obj != NULL) {
        ShipSub *data = F5_PTR_GET(obj->sub, ShipSub);
        if (obj->type == 8) {
            bone_idx = data->bone_8;
        } else if (obj->type == 5) {
            bone_idx = data->bone_5;
        } else {
            bone_idx = data->bone_def;
        }

        hob_inst_get_hardpoint_indexed(F5_PTR_GET(data->res, void), 0, 0, &bone_idx, &bone_mtx.m, 0, 0);

        cam_mtx.m = cam->mtx;
        apply_offset_v98(&cam_mtx.m, &bone_mtx.m, &cam->base_offset);

        {
            F5Vec3fPadded delta;
            if (cam->prev_dt < dt && cam->prev_dt != 0.0f) {
                *(Vec3f *)&delta = cam_mtx.m.pos;
                vec3_sub_inplace((Vec3f *)&delta, &cam->mtx.pos);
                if (delta.x * delta.x + delta.y * delta.y + delta.z * delta.z > 0.01f) {
                    vec3_norm((Vec3f *)&delta);
                    vec3_scale((Vec3f *)&delta, dt - cam->prev_dt);
                    vec3_add_inplace(&cam->mtx.pos, (Vec3f *)&delta);
                }
                dt = cam->prev_dt;
            }

            *(Vec3f *)&delta = cam_mtx.m.pos;
            vec3_sub_inplace((Vec3f *)&delta, &cam->mtx.pos);
            cam->prev_dt = dt;
            cam->mtx.vel = *(Vec3f *)&delta;
            vec3_add_inplace(&cam->mtx.pos, (Vec3f *)&delta);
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

static __inline__ s32 is_player_ent(BfnPlayerCraftMgr *g, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (id == g->actor_ids[i]) {
            return 1;
        }
    }
    return 0;
}

void camera_mode_death_orbit_update(CamObj *cam, f32 dt, s32 init_flag) {

    Mtx34Pad pose;
    BfnRayHit hit;
    F5Vec3fPadded local_off;
    F5Vec3fPadded world_off;
    Mtx34FlatPad mtx1;
    F5Vec4fPadded q1;
    F5Vec3fPadded rot_tmp;
    F5Vec3fPadded unused_pad;
    F5Vec3fPadded prev_pos;
    F5Vec4fPadded q2;
    F5Vec3fPadded right;
    F5Vec3fPadded up;
    Mtx34FlatPad mtx2;
    F5Vec3fPadded decomp_pos;
    F5Vec3fPadded euler;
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
        BfnActorEntry *ent = actor_get_entry(ent_id);
        if (ent == NULL) {
            return;
        }
        if (F5_PTR_GET(ent->model, BfnHobInst) != NULL) {
            obj_id = F5_PTR_GET(ent->model, BfnHobInst)->sector_id;
        }
        pose.m = *F5_PTR_GET(ent->pose, Mtx34);
    }

    if (init_flag != 0) {
        if (g_is_indoor_sector_level != 0) {
            s32 found = 0;
            u32 tries;
            cam->orbit_speed = 0.0f;
            *(Vec3f *)&local_off = cam->base_offset;
            pose_to_mtx34_scaled(&mtx1, &pose.m, 1.0f);
            mtx1.m[9] = mtx1.m[10] = mtx1.m[11] = 0.0f;
            mtx34_transform_point(&mtx1, (Vec3f *)&local_off, (Vec3f *)&world_off);

            for (tries = 0; tries < 4U; tries++) {
                s32 r = fx_rand_int();
                quat_from_cardinal_axis_angle((Quat *)&q1, 1, (f32)(s16)(r % 365));
                quat_rotate_vector(&q1, (Vec3f *)&world_off, (Vec3f *)&rot_tmp);
                *(Vec3f *)&world_off = *(Vec3f *)&rot_tmp;
                quat_rotate_vector(&q1, (Vec3f *)&local_off, (Vec3f *)&rot_tmp);
                *(Vec3f *)&local_off = *(Vec3f *)&rot_tmp;
                if (world_coll_sphere_sweep(obj_id, 0xFFFF, &pose.m, (Vec3f *)&world_off, cam->coll_radius, &hit, 0x7F) != 0) {
                    v3_scale_v111((Vec3f *)&world_off, hit.t);
                    v3_scale_v111((Vec3f *)&local_off, hit.t);
                    if (v3_len((Vec3f *)&world_off) > 5.0f) {
                        found = 1;
                        break;
                    }
                }
            }

            if (found == 0) {
                *(Vec3f *)&local_off = pose.m.fwd;
                local_off.y = -10.0f;
                local_off.x *= 10.0f;
                local_off.z *= 10.0f;
                *(Vec3f *)&world_off = *(Vec3f *)&local_off;
                if (world_coll_sphere_sweep(obj_id, 0xFFFF, &pose.m, (Vec3f *)&world_off, cam->coll_radius, &hit, 0x7F) != 0) {
                    if (hit.t == 0.0f) {
                        *(Vec3f *)&local_off = pose.m.fwd;
                        *(Vec3f *)&world_off = pose.m.fwd;
                    } else {
                        v3_scale_v111((Vec3f *)&world_off, hit.t);
                        v3_scale_v111((Vec3f *)&local_off, hit.t);
                    }
                }
            }

            cam->base_offset = *(Vec3f *)&local_off;
            cam->mtx.pos = pose.m.pos;
            v3_add_v109(&cam->mtx.pos, (Vec3f *)&world_off);
            cam->sector_id = hit.vis_id;
            cam->mtx.fwd = *(Vec3f *)&world_off;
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
            *(Vec3f *)&prev_pos = cam->mtx.pos;
            cam->pitch_angle += cam->orbit_speed * dt;
            quat_from_cardinal_axis_angle((Quat *)&q2, 1, cam->pitch_angle);
            quat_rotate_vector(&q2, &cam->base_offset, &cam->mtx.pos);
            cam->mtx.fwd = cam->mtx.pos;
            v3_neg_v110(&cam->mtx.fwd);
            vec3_normalize(&cam->mtx.fwd);
            v3_add_v109(&cam->mtx.pos, &pose.m.pos);
            cam->mtx.vel = cam->mtx.pos;
            v3_sub_v112(&cam->mtx.vel, (Vec3f *)&prev_pos);
        }
    }

    v3_set((Vec3f *)&up, 0.0f, 1.0f, 0.0f);
    if (fabsf(cam->mtx.fwd.y) > 0.98f) {
        v3_set((Vec3f *)&up, 0.0f, 0.0f, 1.0f);
    }
    vec3_cross((Vec3f *)&right, (Vec3f *)&up, &cam->mtx.fwd);
    vec3_normalize((Vec3f *)&right);
    vec3_cross(&cam->mtx.up, &cam->mtx.fwd, (Vec3f *)&right);
    vec3_normalize(&cam->mtx.up);

    if (!is_player_ent(((BfnPlayerCraftMgr *)g_player_craft_mgr), cam->target_id)) {
        f32 rx, ry, rz;
        f32 cx, cy, cz, sx, sy, sz;
        f32 sxcz, cxcz, cxsz, sxsz;

        camera_slerp_look_at_pose(cam, &pose.m, 0.99f, &cam->quat);
        pose_to_mtx34_scaled(&mtx2, cam, 1.0f);
        mtx43_decompose_pos_euler(&mtx2, &decomp_pos, &euler);
        euler.z = 0.0f;
        rx = euler.x * DEG2RAD_F;
        ry = euler.y * DEG2RAD_F;
        rz = euler.z;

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
    F5Vec3fPadded off;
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
        BfnActorEntry *ent = actor_get_entry(id);
        if (ent == NULL) {
            return;
        }
        st.m = *F5_PTR_GET(ent->pose, Mtx34);
    }

    if (init_flag != 0) {
        if (vec3_dot_v117(&st.m.fwd, &st.m.vel) >= 0.0f || vec3_near_zero_v121(&st.m.vel)) {
            f32 fx = st.m.fwd.x;
            f32 fz = st.m.fwd.z;
            off.x = fx;
            off.y = 0.0f;
            off.z = fz;
        } else {
            *(Vec3f *)&off = st.m.vel;
            vec3_normalize((Vec3f *)&off);
            off.y = -10.0f;
        }

        speed = 2.0f * vec3_len_v119(&st.m.vel);
        scale = (speed > 20.0f) ? speed : 20.0f;
        scale = (scale > 200.0f) ? 200.0f : scale;
        scale = (vec3_dot_v117((Vec3f *)&off, &st.m.vel) < 0.0f) ? 20.0f : scale;

        off.x *= scale;
        off.y *= scale;
        off.z *= scale;

        cam->mtx.pos = *(Vec3f *)&off;
        cam->mtx.pos.y -= 2.0f;
        vec3_add_v114(&cam->mtx.pos, &st.m.pos);
    }

    if (world_get_ground_height(cam, 0xFFFF, 0) - cam->mtx.pos.y < 10.0f) {
        cam->mtx.pos.y = world_get_ground_height(cam, 0xFFFF, 0) - 10.0f;
    }

    camera_slerp_look_at_pose(cam, &st.m, 0.99f, &cam->quat);
    camera_clamp_above_terrain(0, cam);
}

static inline PlayerObj *get_player_v100(BfnPlayerCraftMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->slots[idx], PlayerObj);
}

static inline CamSlotPair *cam_death_slot_at(u32 pair_idx) {
    return &g_camera_slots[pair_idx];
}

void camera_exit_death_view(u32 pair_idx) {

    u8 state = cam_death_slot_at(pair_idx)->slots[0].mode;
    if (state == CAM_MODE_DEATH_ORBIT) {
        goto restore_player_mode;
    }
    if (state != CAM_MODE_FLYBY) {
        return;
    }
restore_player_mode:
    camera_force_player_mode(pair_idx, F5_PTR_GET(get_player_v100(((BfnPlayerCraftMgr *)g_player_craft_mgr), pair_idx)->sub, ShipSub)->saved_mode_byte, F5_PTR_GET(get_player_v100(((BfnPlayerCraftMgr *)g_player_craft_mgr), pair_idx)->sub, ShipSub)->orbit_craft_id);
}

static inline PlayerObj *get_player_v101(BfnPlayerCraftMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->slots[idx], PlayerObj);
}

void camera_exit_turret_mode(u32 pair_idx) {

    CamObjStackBuf next_cam;
    CamSlotPair *slot = &g_camera_slots[pair_idx];

    if (slot->slots[0].mode == 7 && !(g_camera_slots[pair_idx].slots[1].flags & 1)) {
        PlayerObj *player = get_player_v101(((BfnPlayerCraftMgr *)g_player_craft_mgr), pair_idx);
        CamSlotPair *slot_ref = &g_camera_slots[pair_idx];
        camera_init_mode(&next_cam, F5_PTR_GET(player->sub, ShipSub)->saved_mode_byte, slot_ref->slots[0].target_id);
        camera_transition_to(pair_idx, &next_cam, 2.0f);
    }
}

void camera_enter_alt_chase_mode(s32 pair_idx, s32 target_id) {

    CamObj next_cam;
    CamObj *slot = &g_camera_slots[pair_idx].slots[0];

    if (!(slot->flags & 1) || (slot->mode != CAM_MODE_ALT_CHASE)) {
        F5_PTR_GET(F5_PTR(PlayerObj, g_player_ship)->sub, ShipSub)->idle_orbit_timer = 0.0f;
        camera_init_mode(&next_cam, CAM_MODE_ALT_CHASE, target_id);
        next_cam.roll_blend = g_camera_slots[0].slots[0].roll_blend;
        camera_transition_to(pair_idx, &next_cam, 2.0f);
    }
}

static inline PlayerObj *get_player_v102(BfnPlayerCraftMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->slots[idx], PlayerObj);
}

void camera_exit_alt_chase_mode(u32 pair_idx) {

    CamObjStackBuf next_cam;
    CamSlotPair *slot = &g_camera_slots[pair_idx];

    if ((slot->slots[0].flags & 1) && slot->slots[0].mode == 10 && !(g_camera_slots[pair_idx].slots[1].flags & 1)) {
        PlayerObj *player = get_player_v102(((BfnPlayerCraftMgr *)g_player_craft_mgr), pair_idx);
        CamSlotPair *slot_ref = &g_camera_slots[pair_idx];
        camera_init_mode(&next_cam, F5_PTR_GET(player->sub, ShipSub)->saved_mode_byte, slot_ref->slots[0].target_id);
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
    F5Vec3fPadded world_off;
    Mtx34Pad cam_mtx;
    F5Vec3fPadded prev_pos;
    F5Vec4fPadded orbit_q;
    F5Vec3fPadded right_axis;
    F5Vec3fPadded to_target;
    Mtx34iPad goal_mtx;
    PlayerObj *player;
    ShipSub *sub;
    BfnActorEntry *ent;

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
            mtx34_transform_point(&cam_mtx.m, &cam->base_offset, (Vec3f *)&world_off);
            cam->base_offset = *(Vec3f *)&world_off;
            v3_add((Vec3f *)&world_off, &cam->mtx.pos);
            cam->mtx.pos = *(Vec3f *)&world_off;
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
                *(Vec3f *)&prev_pos = cam->mtx.pos;
                if (cam->pitch_angle != 0.0f) {
                    quat_from_cardinal_axis_angle((Quat *)&orbit_q, 1, cam->pitch_angle);
                    quat_rotate_vector(&orbit_q, &cam->base_offset, &cam->mtx.pos);
                    v3_add(&cam->mtx.pos, &cam->idle_offset);
                }
                cam->mtx.vel = cam->mtx.pos;
                v3_sub(&cam->mtx.vel, (Vec3f *)&prev_pos);
            }
        }
    }

    if (!(g_mission_flags & MISSION_FLAG_HANGAR_ACTIVE)) {
        if (has_flag(player->flags, PLAYER_FLAG_ORBIT_RETURNING)) {
            *(Vec3f *)&to_target = target_mtx.m.pos;
            v3_sub((Vec3f *)&to_target, &cam->mtx.pos);
            vec3_cross((Vec3f *)&right_axis, &sub->orbit_mtx.up, &sub->orbit_mtx.fwd);
            vec3_normalize((Vec3f *)&right_axis);
            goal_mtx.m = *(Mtx34i *)&sub->orbit_mtx;
            goal_mtx.m.tx = 0;
            goal_mtx.m.ty = 0;
            goal_mtx.m.tz = 0;
            if (g_current_level_id == LEVEL_QUEENS_GAMBIT) {
                v3_add_scaled(&goal_mtx.m.r0, &sub->orbit_mtx.fwd, 40.0f);
            } else {
                v3_add_scaled(&goal_mtx.m.r0, &sub->orbit_mtx.fwd, 70.0f);
            }
            v3_add_scaled(&goal_mtx.m.r0, (Vec3f *)&right_axis, 20.0f);
            v3_add_scaled(&goal_mtx.m.r0, &sub->orbit_mtx.up, -20.0f);
            if (v3_dist_sq(&cam->mtx.pos, &goal_mtx.m.r0) < 2.0f) {
                if (v3_dot(&sub->orbit_mtx.fwd, (Vec3f *)&to_target) > 0.0f) {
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

    CamObjStackBuf next_cam;
    CamSlotPair *slot = &g_camera_slots[pair_idx];

    if (!(slot->slots[0].flags & 1) || slot->slots[0].mode != 8) {
        f32 blend;

        camera_init_mode(&next_cam, CAM_MODE_ORBIT, target_id);
        if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
            set_vec3_v108(&next_cam.cam.base_offset, 0.0f, -2.0f, 30.0f);
        } else if (g_current_level_id == LEVEL_QUEENS_GAMBIT) {
            set_vec3_v108(&next_cam.cam.base_offset, 0.0f, -80.0f, 50.0f);
        } else {
            set_vec3_v108(&next_cam.cam.base_offset, 0.0f, -100.0f, 100.0f);
        }
        next_cam.cam.mtx = *anchor_mtx;
        next_cam.cam.idle_offset = *(Vec3f *)anchor_mtx;
        blend = 2.0f;
        if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
            blend = 0.0f;
        }
        camera_transition_to(pair_idx, &next_cam, blend);
    }
}

static inline PlayerObj *get_player_v103(BfnPlayerCraftMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->slots[idx], PlayerObj);
}

void camera_exit_orbit_mode(u32 pair_idx) {

    CamObjStackBuf next_cam;
    CamSlotPair *slot = &g_camera_slots[pair_idx];

    if ((slot->slots[0].flags & 1) && slot->slots[0].mode == 8 && !(g_camera_slots[pair_idx].slots[1].flags & 1)) {
        f32 blend;

        camera_init_mode(&next_cam, F5_PTR_GET(get_player_v103(((BfnPlayerCraftMgr *)g_player_craft_mgr), pair_idx)->sub, ShipSub)->saved_mode_byte, F5_PTR_GET(get_player_v103(((BfnPlayerCraftMgr *)g_player_craft_mgr), pair_idx)->sub, ShipSub)->orbit_craft_id);
        blend = 1.0f;
        if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
            blend = 0.0f;
        }
        camera_transition_to(pair_idx, &next_cam, blend);
    }
}

s32 camera_is_orbit_settled(s32 pair_idx) {

    CamObj *slot = &g_camera_slots[pair_idx].slots[0];
    s32 settled;

    if (!(slot->flags & 1) || (slot->mode != 8)) {
        return 0;
    }
    if (!(g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)) {
        return (g_camera_slots[0].slots[1].flags & 1) ^ 1;
    }
    settled = 0;
    if (!(slot->orbit_speed > 0.0f)) {
        settled = 1;
    }
    return settled;
}

void camera_enter_cutscene_mode(s32 pair_idx) {

    CamObjStackBuf next_cam;
    CamSlotPair *slot_hdr = &g_camera_slots[pair_idx];

    if (!(slot_hdr->slots[0].flags & 1) || slot_hdr->slots[0].mode != 9) {
        CamObj *dst;

        camera_init_mode(&next_cam, CAM_MODE_CUTSCENE, 0xFFFF);
        camera_transition_to(pair_idx, &next_cam, 0.0f);
        dst = &g_active_cameras[pair_idx];
        *dst = slot_hdr->slots[0];
    }
}

static inline PlayerObj *get_player_v104(BfnPlayerCraftMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->slots[idx], PlayerObj);
}

void camera_exit_cutscene_mode(u32 pair_idx) {

    CamSlotPair *slot = &g_camera_slots[pair_idx];
    if ((slot->slots[0].flags & 1) && slot->slots[0].mode == 9) {
        camera_force_player_mode(pair_idx, F5_PTR_GET(get_player_v104(((BfnPlayerCraftMgr *)g_player_craft_mgr), pair_idx)->sub, ShipSub)->saved_mode_byte, F5_PTR_GET(get_player_v104(((BfnPlayerCraftMgr *)g_player_craft_mgr), pair_idx)->sub, ShipSub)->orbit_craft_id);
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

void camera_mode_free_init(CamObj *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->input, PadSlotRec, (PadSlotRec *)g_pad_slots);
    cam->quat.x = 1.0f;
    cam->quat.y = 0.0f;
    cam->quat.z = 0.0f;
    cam->quat.w = 0.0f;
    cam->aspect_scale = 0.75f;
    if (g_is_indoor_sector_level != 0 && !(g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)) {
        cam->fov = 75.0f;
    } else {
        cam->fov = 45.0f;
    }
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 7.0f;
    cam->roll_blend = 1.0f;
    F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, (CamModeUpdateFn)camera_mode_free_update);
}

void camera_mode_topdown_init(CamObj *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->input, PadSlotRec, (PadSlotRec *)g_pad_slots);
    cam->quat.x = 1.0f;
    cam->quat.y = 0.0f;
    cam->quat.z = 0.0f;
    cam->quat.w = 0.0f;
    cam->aspect_scale = 0.75f;
    cam->fov = 45.0f;
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 30.0f;
    F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, camera_mode_topdown_update);
    cam->target_id = INVALID_IDX_U16;
    cam->bank_angle = 0.0f;
    cam->bank_blend = 0.3f;
    cam->coll_radius = 1.5f;
    cam->occluded_timer = 0.0f;
    cam->roll_blend = 1.0f;
}

void camera_mode_death_orbit_init(CamObj *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->input, PadSlotRec, (PadSlotRec *)g_pad_slots);
    cam->quat.x = 1.0f;
    cam->quat.y = 0.0f;
    cam->quat.z = 0.0f;
    cam->quat.w = 0.0f;
    cam->aspect_scale = 0.75f;
    cam->fov = 45.0f;
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 0.0f;
    vec3_set_cam(&cam->base_offset, 0.0f, -30.0f, 30.0f);
    cam->orbit_speed = 90.0f;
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

void camera_mode_flyby_init(CamObj *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->input, PadSlotRec, (PadSlotRec *)g_pad_slots);
    cam->quat.x = 1.0f;
    cam->quat.y = 0.0f;
    cam->quat.z = 0.0f;
    cam->quat.w = 0.0f;
    cam->aspect_scale = 0.75f;
    cam->fov = 45.0f;
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 0.0f;
    vec3_set_cam(&cam->base_offset, 0.0f, -10.0f, 20.0f);
    cam->orbit_speed = 90.0f;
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

static inline s32 is_player_id_v107(BfnPlayerCraftMgr *mgr, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (id == mgr->actor_ids[i]) {
            return 1;
        }
    }
    return 0;
}

void camera_enter_death_view(s32 pair_idx, s32 target_id, s32 style, CamDeathDirArg *dir_arg) {

    CamObjStackBuf next_cam;

    switch (style) {
        case CAM_STYLE_FLYBY:
            camera_init_mode(&next_cam, CAM_MODE_FLYBY, target_id);
            break;
        case CAM_STYLE_DEATH_ORBIT:
            camera_init_mode(&next_cam, CAM_MODE_DEATH_ORBIT, target_id);
            if (dir_arg != NULL) {
                next_cam.cam.base_offset = dir_arg->vec;
                next_cam.cam.base_offset.x *= 100.0f;
                next_cam.cam.base_offset.y *= 100.0f;
                next_cam.cam.base_offset.z *= 100.0f;
                next_cam.cam.orbit_speed = 0.0f;
                F5_FPTR_GET(next_cam.cam.update_fn, CamModeUpdateFn)(&next_cam.cam, next_cam.cam.orbit_speed, 1);
            }
            break;
        default:
            camera_init_mode(&next_cam, CAM_MODE_DEATH_ORBIT, target_id);
            if (!is_player_id_v107(((BfnPlayerCraftMgr *)g_player_craft_mgr), target_id) || (fx_rand_int() & 1)) {
                next_cam.cam.orbit_speed = 0.0f;
            }
            break;
    }
    camera_transition_to(pair_idx, &next_cam, 0.1f);
}

static inline CamSlotPair *cam_turret_enter_slot_at(s32 pair_idx) {
    return &g_camera_slots[pair_idx];
}

void camera_enter_turret_mode(s32 pair_idx, s32 target_id) {

    CamObjStackBuf next_cam;
    if (cam_turret_enter_slot_at(pair_idx)->slots[0].mode != 7) {
        F5_PTR_GET(F5_PTR(PlayerObj, g_player_ship)->sub, ShipSub)->idle_orbit_timer = 0.0f;
        camera_init_mode(&next_cam, CAM_MODE_TURRET, target_id);
        next_cam.cam.roll_blend = g_camera_slots[0].slots[0].roll_blend;
        camera_transition_to(pair_idx, &next_cam, 2.0f);
    }
}

void camera_mode_alt_chase_init(CamObj *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->input, PadSlotRec, (PadSlotRec *)g_pad_slots);
    cam->quat.x = 1.0f;
    cam->quat.y = 0.0f;
    cam->quat.z = 0.0f;
    cam->quat.w = 0.0f;
    cam->aspect_scale = 0.75f;
    cam->fov = 45.0f;
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 7.0f;
    cam->orbit_speed = 120.0f;
    cam->max_speed = 120.0f;
    cam->accel_limit = 120.0f;
    cam->prev_dt = 0.0f;
    F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, camera_mode_chase_update);
    cam->target_id = 0xFFFF;
    cam->bank_angle = 0.0f;
    cam->bank_blend = 0.3f;
    cam->coll_radius = 1.5f;
    cam->roll_blend = 1.0f;
}

void camera_mode_orbit_init(CamObj *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->input, PadSlotRec, (PadSlotRec *)g_pad_slots);
    cam->quat.x = 1.0f;
    cam->quat.y = 0.0f;
    cam->quat.z = 0.0f;
    cam->quat.w = 0.0f;
    cam->aspect_scale = 0.75f;
    cam->fov = 45.0f;
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 0.0f;
    vec3_set_cam(&cam->base_offset, 0.0f, 0.0f, 0.0f);
    cam->orbit_speed = 0.0f;
    cam->max_speed = 120.0f;
    cam->accel_limit = 120.0f;
    cam->prev_dt = 0.0f;
    if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
        F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, (CamModeUpdateFn)camera_mode_orbit_nop);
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

void camera_mode_cutscene_init(CamObj *cam) {

    cam->mtx = k_cam_identity_pose;
    F5_PTR_SET(cam->input, PadSlotRec, (PadSlotRec *)g_pad_slots);
    cam->quat.x = 1.0f;
    cam->quat.y = 0.0f;
    cam->quat.z = 0.0f;
    cam->quat.w = 0.0f;
    cam->aspect_scale = 0.75f;
    cam->fov = 45.0f;
    cam->pitch_angle = 0.0f;
    cam->zoom_dist = 0.0f;
    vec3_set_cam(&cam->base_offset, 0.0f, 0.0f, 0.0f);
    cam->orbit_speed = 90.0f;
    cam->max_speed = 90.0f;
    cam->accel_limit = 90.0f;
    cam->prev_dt = 0.0f;
    F5_FPTR_SET(cam->update_fn, CamModeUpdateFn, (CamModeUpdateFn)camera_mode_cutscene_update);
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
        BfnActorEntry *obj = actor_get_entry(cam->target_id);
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
