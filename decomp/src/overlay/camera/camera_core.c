/* Merged Pure-C TU: overlay/rs3d/camera_core (37 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_shared_types.h"
#include "f5_fpu_intrinsics.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

typedef struct {
    Vec3f v;
    u8 pad[0x34];
} Vec3Pad;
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
    u32 w[4];
} CamQuatWords;
typedef struct {
    Vec3f r0;
    Vec3f r1;
    Vec3f r2;
    Vec3f t;
} Mtx34;
typedef struct {
    Mtx34 m;
    u8 pad[0x10];
} Mtx34Pad;
typedef struct {
    f32 m[4][3];
} Mtx43;
typedef struct {
    Mtx43 m;
    u8 pad[0x10];
} Mtx43Pad;
typedef struct {
    f32 m[3][3];
    s32 tx;
    s32 ty;
    s32 tz;
} Mtx43i;
typedef struct {
    Mtx43i m;
    u8 pad[0x10];
} Mtx43iPad;
typedef struct {
    f32 m[3][3];
    u8 pad[0x1C];
} Mat3x3Pad;
typedef struct {
    f32 m[4][4];
} Mtx44;
typedef struct {
    Vec3f n;
    f32 d;
} CamPlane;
typedef struct {
    Vec3f c[4];
    u8 pad[0x10];
} CornerPad;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} CamPose;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    u8 pad[0x1C];
} CamPosePad;
typedef struct {
    Vec3f pos;
    Vec3f dir;
} TargetObj;
typedef struct {
    u8 pad_00[0x08];
    F5_PTR_CELL(Vec3f) pos;
} CamTargetPosRef;
typedef struct {
    u8 pad00[8];
    F5_PTR_CELL(Mtx34) mtx;
    s32 vp_y1;
} EntObj;
typedef struct {
    Vec3f pos;
    f32 rad_sq;
} BoundSph;
typedef struct {
    u16 type;
    u8 pad02[6];
    f32 y;
    u8 pad0C[4];
    Vec3f normal;
    f32 dist;
    u8 pad20[0x20];
} HitInfo;
typedef struct {
    Vec3f pos;
    u8 pad_0c[0x1C - 0x0C];
    f32 dist;
    u8 pad_20[0x20];
} CamRayHit;
typedef struct {
    Vec3f pos;
    u8 pad_0C[0x18];
    Vec3f vel;
} CamMoveHdr;
typedef struct {
    CamMoveHdr hdr;
    u8 pad_30[0x10];
} CamMoveReq;
typedef struct {
    u8 pad00[0x10];
    s16 w;
    s16 h;
    u8 pad14[4];
    f32 fov;
    f32 near_z;
    u8 pad20[0x64];
} ViewCfg;
typedef struct {
    s32 vp_x0;
    s32 vp_y0;
    s32 vp_x1;
    s32 vp_y1;
    s16 rect_w;
    s16 rect_h;
    s16 rect_x;
    s16 rect_y;
    f32 fov;
    f32 near_z;
    f32 far_z;
    Mtx34 inv_mtx;
} CamViewportCfg;
typedef struct {
    u8 pad00[0x0A];
    s16 disp_h;
    u8 pad0C[0x32];
    u16 letterbox_h;
} CamDisplayCfg;
typedef struct CamSectorOrigin {
    u8 pad_0[0x34];
    f32 origin_x;
    f32 origin_y;
    f32 origin_z;
} CamSectorOrigin;
typedef struct {
    F5_PTR_CELL(CamSectorOrigin) hdr;
} CamSectorOriginRef;
typedef struct {
    s32 preset_flags;
    Vec3f base_offset;
    Vec3f look_offset;
    Vec3f idle_offset;
    Vec3f boost_offset;
    Vec3f accel_offset;
    Vec3f decel_offset;
    f32 max_speed;
} CamPreset;
typedef struct {
    f32 duration;
    f32 elapsed;
} CamBlendTimer;
typedef struct {
    s32 duration;
    s32 elapsed;
} CamBlendTimerRaw;
typedef struct {
    u8 pad_00[0x30];
    s32 is_visible;
    u8 pad_34[0x32C - 0x34];
    s32 orbit_craft_id;
    u8 pad_330[0x374 - 0x330];
    s32 saved_cam_mode;
    u8 pad_378[0x3D8 - 0x378];
    F5_PTR_CELL(void) custom_cam_ptr;
} CamPlayerSub;
typedef struct {
    u8 pad_00[0x6C];
    F5_PTR_CELL(CamPlayerSub) sub;
    u8 pad_70[0x118 - 0x70];
    s32 craft_type;
    u8 pad_11c[0x120 - 0x11C];
    u32 craft_flags;
} CamPlayer;
typedef struct {
    u8 pad_00[0x1B0];
    F5_PTR_CELL(CamPlayer) players[2];
    s32 player_ids[2];
} CamPlayerMgr;
typedef struct {
    u8 data[0x1C0];
} CamModeInitBuf;
typedef struct {
    u8 pad_00[0xD0];
    u8 mode;
    u8 pad_d1[0xDC - 0xD1];
    Vec3f base_offset;
    Vec3f look_offset;
    Vec3f idle_offset;
    Vec3f boost_offset;
    Vec3f accel_offset;
    Vec3f decel_offset;
    s32 preset_state;
    u8 pad_128[0x134 - 0x128];
    f32 cur_speed;
    f32 max_speed;
    f32 cur_accel;
    u8 pad_140[0x15C - 0x140];
    f32 roll_damping;
    u8 pad_160[0x168 - 0x160];
    f32 fov_scale;
} CamPresetState;
typedef struct CamModeState CamModeState;
typedef void (*CamInitFn)(CamModeState *);
typedef void (*CamUpdateFn)(CamModeState *, f32, s32);
struct CamModeState {
    u8 pad_00[0xCC];
    u32 flags;
    u8 mode;
    u8 pad_d1[0x150 - 0xD1];
    s32 target_id;
    u8 pad_154[0x168 - 0x154];
    f32 fov_scale;
    u8 pad_16c[0x180 - 0x16C];
    CamUpdateFn update_fn;
    CamInitFn init_fn;
};
typedef struct CamSlotViewRaw {
    u8 pad_00[0xCC];
    s32 flags;
    u8 pad_D0[0xB8];
} CamSlotViewRaw;
typedef struct CamTransitionSlot CamTransitionSlot;
typedef void (*CamTransitionCbFn)(CamTransitionSlot *, s32, s32);
struct CamTransitionSlot {
    union {
        Vec3f pos;
        Mtx43 mat;
    } xform;
    u8 pad_30[0x8C];
    CamQuatWords quat_words;
    u32 flags;
    u8 pad_D0[0x0C];
    Vec3f offset_pos;
    u8 pad_E8[0x68];
    s32 target_id;
    u8 pad_154[0x24];
    f32 roll_blend;
    u32 blend_param;
    F5_FPTR_CELL(CamTransitionCbFn) cb;
    u32 init_fn;
};
typedef struct {
    CamTransitionSlot slots[2];
} CamTransitionPair;
typedef struct {
    Vec3f pos;        /* 0x00 */
    Vec3f fwd;        /* 0x0C */
    Vec3f up;         /* 0x18 */
    u8 pad_24[0x98];
    Quat quat;        /* 0xBC */
    u32 flags;        /* 0xCC */
    u8 pad_D0[0x08];
    f32 fov;          /* 0xD8 */
    u8 pad_DC[0x80];
    f32 roll_damping; /* 0x15C */
    u8 pad_160[0x18];
    f32 roll_blend;   /* 0x178 */
    u8 pad_17C[0x0C];
} CamBlendSlot;
typedef struct {
    CamBlendSlot dst; /* 0x000 */
    CamBlendSlot src; /* 0x188 */
} CamBlendPair;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad_0C[0xCC - 0x0C];
    u32 flags;
    u8 mode;
    u8 pad_D1[0x150 - 0xD1];
    s32 target_id;
    u8 pad_154[0x174 - 0x154];
    s16 sector_id;
    u8 pad_176[0x188 - 0x176];
} CamSlot;
typedef struct {
    CamSlot cur;
    CamSlot prev;
} CamPair;
typedef struct CamSlotWords {
    s32 pos_words[3];
    s32 fwd_words[3];
    s32 up_words[3];
    u8 pad_24[0xD8 - 0x24];
    f32 fov;
    u8 pad_DC[0xE8 - 0xDC];
    s32 look_offset[3];
    u8 pad_F4[0x188 - 0xF4];
} CamSlotWords;
typedef void (*CamSlotRawUpdateFn)(void *, s32, s32);
typedef struct CamSlotInvokeView {
    u8 pad_00[0x180];
    F5_FPTR_CELL(CamSlotRawUpdateFn) update_fn;
    u8 pad_184[4];
} CamSlotInvokeView;
typedef struct {
    Vec3f pos;
    u8 pad0C[0x18];
    Vec3f vel;
    u8 pad30[0x9C];
    u32 flags;
    u8 padD0[0x80];
    s32 target_id;
    u8 pad154[0x0C];
    f32 coll_flags;
    u8 pad164[0x10];
    u16 sector_id;
} CamObj;
typedef struct {
    CamMoveHdr hdr;
    u8 pad_30[0x130];
    f32 coll_flags;
    u8 pad_164[0x10];
    u16 sector_id;
} CamMoveState;
typedef struct {
    Vec3f pos;          /* 0x00 */
    Vec3f fwd;          /* 0x0C */
    u8 pad_18[0x18];
    CamPlane planes[5]; /* 0x30..0x7F */
    Vec3f eye;          /* 0x80 */
    Vec3f corners[4];   /* 0x8C, 0x98, 0xA4, 0xB0 */
    u8 pad_BC[0x1C];
    f32 fov;            /* 0xD8 */
} CamFrustumState;
typedef struct {
    Vec3f pos;  /* 0x00 */
    u8 pad_0C[0x74];
    Vec3f pos2; /* 0x80 */
    u8 pad_8C[0x40];
} CamPoseHeader;
typedef struct CamUpdateSlot CamUpdateSlot;
typedef void (*CamUpdateSlotFn)(CamUpdateSlot *, f32, s32);
struct CamUpdateSlot {
    CamPoseHeader state; /* 0x000 */
    u32 flags;           /* 0x0CC */
    u8 mode;             /* 0x0D0 */
    u8 pad_D1[0x0B];
    Vec3f offset;        /* 0x0DC */
    u8 pad_E8[0x68];
    s32 target_id;       /* 0x150 */
    u8 pad_154[0x2C];
    F5_FPTR_CELL(CamUpdateSlotFn) update; /* 0x180 */
    u32 pad_184;         /* 0x184 */
};
typedef struct {
    CamUpdateSlot dst; /* 0x000 */
    CamUpdateSlot src; /* 0x188 */
} CamUpdatePair;
typedef struct {
    Vec3f pos;
    u8 pad0C[0xCC];
    f32 fov;
    u8 padDC[0x0C];
    Vec3f look_offset;
    u8 padF4[0x5C];
    s32 target_id;
    u8 pad154[0x34];
} CamRec;
typedef struct {
    Vec3f pos;
    u8 pad0C[0x18];
    Vec3f vel;
    u8 pad30[0x104];
    f32 cur_speed;
    f32 max_speed;
    f32 cur_accel;
    f32 prev_dt;
    Vec3f prev_target_pos;
} CamFollowState;
typedef struct {
    u8 pad_00[0x154];
    f32 bank_angle;
    f32 bank_blend;
} CamBankState;
typedef struct {
    s32 words[0x188 / 4];
} CamSlotCopy188;
typedef struct {
    CamSlotCopy188 sub;
    u8 pad_188[0x310 - 0x188];
} CamPairCopy310;

extern u8 g_current_level_id;
extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern CamPreset k_cam_preset_default[];
extern CamPreset k_cam_preset_stap[];
extern CamPreset k_cam_preset_starfighter[];
extern CamPreset k_cam_preset_police_cruiser[];
extern CamPreset k_cam_preset_naboo_bomber[];
extern CamPreset k_cam_preset_gian_indoor[];
extern CamPreset k_cam_preset_gian_outdoor[];
extern CamPreset k_cam_preset_flash_outdoor[];
extern CamPreset k_cam_preset_flash_indoor[];
extern CamPreset k_cam_preset_gunboat[];
extern CamPreset k_cam_preset_swamp_speeder[];
extern CamPreset k_cam_preset_aat[];
extern s32 k_cam_cycle_next_mode[];
extern s32 g_cam_free_mode_flag;
extern s32 g_cam_blend_active_flags;
extern u8 g_is_cutscene_active;
extern f32 g_target_fps;
extern f32 g_view_far_clip;
extern Vec3f g_world_shift_offset;
extern Vec3f g_world_shift_alt_offset;
extern u8 g_world_shift_enabled;
extern F5_PTR_CELL(CamPlayer) g_player_ship;
extern s32 g_player_actor_id;
extern s32 g_cam_orbit_target_pose;
extern CamDisplayCfg g_display_cfg;

extern void mem_zero_dcache(void *, s32);
extern void sound_listener_snap_to_camera(void);
extern void camera_mode_cutscene_init(CamModeState *);
extern void camera_mode_chase_init(CamModeState *);
extern void camera_mode_chase_close_init(CamModeState *);
extern void camera_mode_chase_far_init(CamModeState *);
extern void camera_mode_topdown_init(CamModeState *);
extern void camera_mode_cockpit_init(CamModeState *);
extern void camera_mode_turret_init(CamModeState *);
extern void camera_mode_alt_chase_init(CamModeState *);
extern void camera_mode_death_orbit_init(CamModeState *);
extern void camera_mode_flyby_init(CamModeState *);
extern void camera_mode_orbit_init(CamModeState *);
extern void camera_mode_free_init(CamModeState *);
extern void quat_slerp_step(Quat *, Quat *, f32, Quat *);
extern f32 sinf(f32);
extern f32 __cosf(f32);
extern void mtx34_transform_point(Mtx34 *, Vec3f *, Vec3f *);
extern f32 world_get_ground_height(Vec3f *, s32, HitInfo *);
extern void coll_clip_velocity(void *, Vec3f *, Vec3f *, f32);
extern f32 terrain_get_height_raw(f32, f32, s32);
extern s32 sphere_coll_slide_move(CamMoveReq *, u16 *, f32, f32, f32);
extern void vec3_normalize_copy(Vec3f *, Vec3f *);
extern void mtx34_rotate_vec3(Mtx44 *, Vec3f *, Vec3f *);
extern void camera_enter_orbit_mode(s32, s32, void *);
extern void mtx_inverse_3x3(Mtx34 *, Mtx34 *);
extern BoundSph *hob_inst_get_bounds(void *);
extern Vec3f *actor_get_pose(s32);
extern void static_obj_get_pose(s32, Mtx34 *);
extern f32 vec3_length(Vec3f *);
extern f32 math_asinf(f32);
extern f32 math_atan2_pos(f32, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void rot_matrix_angle_fill(void *, f32);
extern void quat_rotate_vector(QuatPad *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void drive_trig_pair_step(QuatPad *, Vec3f *, f32);
extern void mtx34_mul(Mat3x3Pad *, Mat3x3Pad *, Mat3x3Pad *);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern s32 sector_coll_sphere_sweep(u16, CamObj *, Vec3f *, f32, CamRayHit *, s32);

typedef union CamBlendTimersUnion {
    CamBlendTimer blend_pair[2];
    CamBlendTimerRaw raw_pair[2];
} CamBlendTimersUnion;
extern CamBlendTimersUnion g_cam_blend_timers;

extern u8 g_player_craft_mgr[];
extern u32 g_active_cameras[];
extern u32 g_camera_slots[];
extern EntObj *actor_get_entry(s32);
extern void quat_to_matrix_convert(void *, void *);
extern f32 vec3_normalize(void *);
extern F5_PTR_CELL(void) g_world_sector;
extern s32 world_find_sector(s32, u16);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern s32 terrain_raycast(void *, void *, s32, u16);
extern s32 sector_coll_raycast(u16, void *, void *, void *, u16);
extern u8 g_viewports[];
extern void heightmap_alloc_vtx_buffers(void *);
extern u32 g_mission_flags;
extern f32 three_component_dot_product(void *, void *);
extern void matrix_to_quat(void *, void *);

void camera_apply_craft_preset(CamPresetState *cam, s32 craft_type) {
    CamPreset *preset;
    s32 is_ground_craft = 0;
    f32 scale;
    f32 dist;

    switch (craft_type) {
        case CRAFT_STAP:
            preset = k_cam_preset_stap;
            cam->roll_damping = 0.05f;
            cam->fov_scale = 0.0f;
            is_ground_craft = 1;
            break;
        case CRAFT_GIAN_SPEEDER:
            cam->roll_damping = 0.05f;
            is_ground_craft = 1;
            if (g_is_indoor_sector_level != 0) {
                preset = k_cam_preset_gian_indoor;
            } else {
                preset = k_cam_preset_gian_outdoor;
                cam->fov_scale = 0.5f;
            }
            break;
        case CRAFT_N1_STARFIGHTER:
        case CRAFT_ROYAL_STARFIGHTER:
            cam->roll_damping = 0.075f;
            preset = k_cam_preset_starfighter;
            break;
        case CRAFT_SITH_INFILTRATOR:
            cam->roll_damping = 0.075f;
            preset = k_cam_preset_starfighter;
            break;
        case CRAFT_POLICE_CRUISER:
            cam->roll_damping = 0.075f;
            preset = k_cam_preset_police_cruiser;
            cam->fov_scale = 0.5f;
            break;
        case CRAFT_NABOO_BOMBER:
            cam->roll_damping = 0.075f;
            preset = k_cam_preset_naboo_bomber;
            break;
        case CRAFT_FLASH_SPEEDER:
            is_ground_craft = 1;
            if (g_is_indoor_sector_level != 0) {
                preset = k_cam_preset_flash_indoor;
            } else {
                preset = k_cam_preset_flash_outdoor;
                cam->fov_scale = 0.2f;
            }
            cam->roll_damping = 0.05f;
            break;
        case CRAFT_TF_GUNBOAT:
            preset = k_cam_preset_gunboat;
            is_ground_craft = 1;
            cam->roll_damping = 0.065f;
            if (g_current_level_id == LEVEL_GLACIAL_GRAVE) {
                cam->fov_scale = 0.0f;
            }
            break;
        case CRAFT_SWAMP_SPEEDER:
            preset = k_cam_preset_swamp_speeder;
            is_ground_craft = 1;
            cam->roll_damping = 0.065f;
            cam->fov_scale = 0.5f;
            break;
        case CRAFT_AAT_TANK:
            preset = k_cam_preset_aat;
            cam->roll_damping = 0.065f;
            cam->fov_scale = 0.0f;
            break;
        default:
            preset = k_cam_preset_default;
            break;
    }

    __builtin_memcpy(&cam->look_offset, &preset[cam->mode].look_offset, sizeof(Vec3f));
    __builtin_memcpy(&cam->base_offset, &preset[cam->mode].base_offset, sizeof(Vec3f));
    if (is_ground_craft != 0) {
        __builtin_memcpy(&cam->idle_offset, &preset[cam->mode].base_offset, sizeof(Vec3f));
        __builtin_memcpy(&cam->boost_offset, &preset[cam->mode].base_offset, sizeof(Vec3f));
        __builtin_memcpy(&cam->accel_offset, &preset[cam->mode].base_offset, sizeof(Vec3f));
        __builtin_memcpy(&cam->decel_offset, &preset[cam->mode].base_offset, sizeof(Vec3f));
    } else {
        __builtin_memcpy(&cam->idle_offset, &preset[cam->mode].idle_offset, sizeof(Vec3f));
        __builtin_memcpy(&cam->boost_offset, &preset[cam->mode].boost_offset, sizeof(Vec3f));
        __builtin_memcpy(&cam->accel_offset, &preset[cam->mode].accel_offset, sizeof(Vec3f));
        __builtin_memcpy(&cam->decel_offset, &preset[cam->mode].decel_offset, sizeof(Vec3f));
    }

    scale = 1.0f;
    if (g_has_heightmap_terrain == 0 && g_is_indoor_sector_level == 0) {
        scale = 1.5f;
    }
    dist = preset[cam->mode].max_speed * scale;
    cam->cur_speed = 0.0f;
    cam->cur_accel = 0.0f;
    cam->max_speed = dist;
    if (g_current_level_id == LEVEL_GLACIAL_GRAVE && craft_type == 5) {
        cam->cur_speed = 140.0f;
    }
    cam->preset_state = 0;
}

static inline s32 is_player_id_v137(CamPlayerMgr *mgr, s32 id) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (id == mgr->player_ids[i]) {
            return 1;
        }
    }
    return 0;
}

static inline s32 find_player_idx_v122(CamPlayerMgr *mgr, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0x45;
    }
    for (i = 0; i < 2; i++) {
        if (id == mgr->player_ids[i]) {
            return i;
        }
    }
    return 0x45;
}

static inline CamPlayer *get_player_v125(CamPlayerMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->players[idx], CamPlayer);
}

void camera_init_mode(CamModeState *cam, u8 mode, s32 target_id) {

    mem_zero_dcache(cam, 0x188);
    switch (mode) {
        case CAM_MODE_CUTSCENE:
            cam->init_fn = camera_mode_cutscene_init;
            break;
        case CAM_MODE_CHASE:
            cam->init_fn = camera_mode_chase_init;
            break;
        case CAM_MODE_CHASE_CLOSE:
            cam->init_fn = camera_mode_chase_close_init;
            break;
        case CAM_MODE_CHASE_FAR:
            cam->init_fn = camera_mode_chase_far_init;
            break;
        case CAM_MODE_TOPDOWN:
            cam->init_fn = camera_mode_topdown_init;
            break;
        case CAM_MODE_COCKPIT:
        case CAM_MODE_COCKPIT_ALT:
            cam->init_fn = camera_mode_cockpit_init;
            break;
        case CAM_MODE_TURRET:
            cam->init_fn = camera_mode_turret_init;
            break;
        case CAM_MODE_ALT_CHASE:
            cam->init_fn = camera_mode_alt_chase_init;
            break;
        case CAM_MODE_DEATH_ORBIT:
            cam->init_fn = camera_mode_death_orbit_init;
            break;
        case CAM_MODE_FLYBY:
            cam->init_fn = camera_mode_flyby_init;
            break;
        case CAM_MODE_ORBIT:
            cam->init_fn = camera_mode_orbit_init;
            break;
        case CAM_MODE_FREE:
        default:
            cam->init_fn = camera_mode_free_init;
            break;
    }
    cam->mode = mode;
    cam->fov_scale = 1.0f;
    cam->init_fn(cam);
    cam->target_id = target_id;
    if (target_id != INVALID_IDX_U16) {
        if (cam->mode != 11 && cam->mode != 12 && cam->mode != 8 && is_player_id_v137(((CamPlayerMgr *)g_player_craft_mgr), target_id)) {
            camera_apply_craft_preset(cam, get_player_v125(((CamPlayerMgr *)g_player_craft_mgr), find_player_idx_v122(((CamPlayerMgr *)g_player_craft_mgr), target_id))->craft_type);
        }
        cam->update_fn(cam, 1.0f, 1);
    }
    cam->flags |= 1;
    sound_listener_snap_to_camera();
}

void camera_set_mode_immediate(s32 cam_idx, u8 mode, s32 target_id) {

    CamSlotViewRaw *slot = &((CamSlotViewRaw (*)[2])g_camera_slots)[cam_idx][0];
    CamSlotViewRaw *dst;

    camera_init_mode(slot, mode, target_id);
    dst = &((CamSlotViewRaw *)g_active_cameras)[cam_idx];
    slot->flags |= 1;
    *dst = *slot;
}

static inline CamTransitionSlot *get_dbc_slot(s32 idx) {

    return &((CamTransitionSlot *)g_active_cameras)[idx];
}

static inline CamTransitionSlot *get_cam_slot_direct(s32 pair_idx, s32 slot_idx) {

    return &((CamTransitionPair *)g_camera_slots)[pair_idx].slots[slot_idx];
}

static inline CamTransitionSlot *get_cam_slot(s32 pair_idx, s32 slot_idx) {

    return &((CamTransitionSlot (*)[2])g_camera_slots)[pair_idx][slot_idx];
}

static inline void vec_sub_v147(F5Vec3fPadded *dst, const Vec3f *b) {
    dst->x -= b->x;
    dst->y -= b->y;
    dst->z -= b->z;
}

void camera_transition_to(s32 pair_idx, CamTransitionSlot *cam, f32 blend_dur) {

    F5Vec3fPadded rel_offset;
    CamTransitionSlot *cur;

    if (blend_dur > 0.0f) {
        if (get_cam_slot_direct(pair_idx, 1)->flags & 1) {
            CamTransitionSlot *cur_slot = get_cam_slot(pair_idx, 0);
            CamTargetPosRef *obj = actor_get_entry(cur_slot->target_id);
            if (obj != NULL) {
                CamTransitionSlot *active_cam = get_dbc_slot(pair_idx);
                *(Vec3f *)&rel_offset = active_cam->xform.pos;
                vec_sub_v147(&rel_offset, F5_PTR_GET(obj->pos, Vec3f));
                cur_slot->offset_pos = *(Vec3f *)&rel_offset;
                cur_slot->xform.mat = active_cam->xform.mat;
                F5_FPTR_SET(get_cam_slot(pair_idx, 0)->cb, CamTransitionCbFn, NULL);
                get_cam_slot(pair_idx, 0)->quat_words = get_dbc_slot(pair_idx)->quat_words;
            }
            get_cam_slot(pair_idx, 0)->roll_blend = get_dbc_slot(pair_idx)->roll_blend;
        }
        *get_cam_slot(pair_idx, 1) = *get_cam_slot(pair_idx, 0);
        g_cam_blend_timers.blend_pair[pair_idx].elapsed = 0.0f;
        g_cam_blend_timers.blend_pair[pair_idx].duration = blend_dur;
        get_cam_slot(pair_idx, 1)->flags |= 1;
    } else {
        get_cam_slot(pair_idx, 1)->flags &= ~1;
    }

    *get_cam_slot(pair_idx, 0) = *cam;
    cur = get_cam_slot(pair_idx, 0);
    cur->flags |= 1;
    F5_FPTR_GET(cur->cb, CamTransitionCbFn)(cur, 0, 1);
}

static inline CamBlendSlot *get_cam_slot_v22(s32 cam_idx, s32 slot_idx) {

    return &((CamBlendSlot (*)[2])g_camera_slots)[cam_idx][slot_idx];
}

static inline void copy_cam(CamBlendSlot *dst, const CamBlendSlot *src) {
    *dst = *src;
}

static inline void vec3_sub(Vec3f *dst, const Vec3f *a, const Vec3f *b) {
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static inline void vec3_scale(Vec3f *dst, const Vec3f *a, f32 s) {
    dst->x = a->x * s;
    dst->y = a->y * s;
    dst->z = a->z * s;
}

static inline void vec3_add(Vec3f *dst, const Vec3f *a, const Vec3f *b) {
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static inline f32 lerpf(f32 a, f32 b, f32 t) {
    return a + (b - a) * t;
}

void camera_blend_step(s32 cam_idx, f32 dt) {

    Vec3Pad a;
    Vec3Pad b;
    Vec3Pad d;
    Vec3Pad pad1;
    Vec3Pad pad2;
    QuatPad q0;
    QuatPad q1;
    Mtx43Pad mtx;
    f32 t;
    CamBlendSlot *cur;
    CamBlendSlot *dst;
    CamBlendSlot *src;

    sound_listener_snap_to_camera();
    if (dt == 0.0f) {
        copy_cam(&((CamBlendSlot *)g_active_cameras)[cam_idx], get_cam_slot_v22(cam_idx, 1));
        return;
    }

    g_cam_blend_timers.blend_pair[cam_idx].elapsed += dt;
    if (g_cam_blend_timers.blend_pair[cam_idx].elapsed >= g_cam_blend_timers.blend_pair[cam_idx].duration) {
        copy_cam(&((CamBlendSlot *)g_active_cameras)[cam_idx], &((CamBlendPair *)g_camera_slots)[cam_idx].dst);
        g_cam_blend_timers.blend_pair[cam_idx].elapsed = 0.0f;
        g_cam_blend_timers.blend_pair[cam_idx].duration = 0.0f;
        get_cam_slot_v22(cam_idx, 1)->flags &= ~1;
        return;
    }

    {
        t = g_cam_blend_timers.blend_pair[cam_idx].elapsed / g_cam_blend_timers.blend_pair[cam_idx].duration;
        src = get_cam_slot_v22(cam_idx, 1);
        dst = &((CamBlendPair *)g_camera_slots)[cam_idx].dst;
    }

    a.v = src->pos;
    b.v = dst->pos;
    d.v = b.v;
    vec3_sub(&d.v, &d.v, &a.v);
    vec3_scale(&d.v, &d.v, t);
    vec3_add(&a.v, &a.v, &d.v);

    cur = &((CamBlendSlot *)g_active_cameras)[cam_idx];
    cur->pos = a.v;

    q0.q = src->quat;
    q1.q = dst->quat;
    quat_slerp_step(&q0.q, &q1.q, t, &cur->quat);
    quat_to_matrix_convert(&cur->quat, &mtx);

    cur->fwd.x = mtx.m.m[0][2];
    cur->fwd.y = mtx.m.m[1][2];
    cur->fwd.z = mtx.m.m[2][2];
    vec3_normalize(&cur->fwd);

    cur->up.x = mtx.m.m[0][1];
    cur->up.y = mtx.m.m[1][1];
    cur->up.z = mtx.m.m[2][1];
    vec3_normalize(&cur->up);

    cur->fov = lerpf(src->fov, dst->fov, t);
    cur->roll_blend = lerpf(src->roll_blend, dst->roll_blend, t);
}

static inline CamPlayer *get_player_v126(CamPlayerMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->players[idx], CamPlayer);
}

static inline CamSlot *get_cam_slot_v13(u32 pair_idx, s32 slot_idx) {

    return &((CamSlot (*)[2])g_camera_slots)[pair_idx][slot_idx];
}

void camera_cycle_player_view(u32 player_idx) {

    CamModeInitBuf next_cam;
    s32 ok_cur = 0;
    s32 ok_prev = 1;
    u8 mode;
    CamSlot *prev;

    mode = get_cam_slot_v13(player_idx, 0)->mode;
    if (mode != 0) {
        ok_cur = (mode < 7U);
    }
    prev = get_cam_slot_v13(player_idx, 1);
    if (prev->flags & 1) {
        mode = prev->mode;
        ok_prev = 0;
        if (mode != 0) {
            ok_prev = (mode < 7U);
        }
    }
    if (g_cam_free_mode_flag == 0 && ok_cur && ok_prev) {
        s32 next_mode = ((CamPair *)g_camera_slots)[0].cur.mode;
        next_mode = k_cam_cycle_next_mode[next_mode];
        if (next_mode != 0x45) {
            if ((u32)next_mode >= 0xDU) {
                next_mode = 1;
            }
            F5_PTR_SET(F5_PTR_GET(get_player_v126(((CamPlayerMgr *)g_player_craft_mgr), player_idx)->sub, CamPlayerSub)->custom_cam_ptr, void, NULL);
            camera_init_mode(&next_cam, (u8)next_mode, ((CamPlayerMgr *)g_player_craft_mgr)->player_ids[player_idx]);
            camera_transition_to(0, &next_cam, 1.0f);
            F5_PTR_GET(get_player_v126(((CamPlayerMgr *)g_player_craft_mgr), player_idx)->sub, CamPlayerSub)->saved_cam_mode = next_mode;
        }
    }
}

static inline CamPlayer *get_player_v127(u32 idx) {

    CamPlayerMgr *base = ((CamPlayerMgr *)g_player_craft_mgr);
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(base->players[idx], CamPlayer);
}

void camera_switch_player_mode(u32 player_idx, s32 mode) {

    CamModeInitBuf next_cam;

    if (g_cam_free_mode_flag == 0 && ((g_cam_blend_active_flags ^ 1) & 1)) {
        CamPlayer *player = get_player_v127(player_idx);
        s32 target_id;
        F5_PTR_SET(F5_PTR_GET(player->sub, CamPlayerSub)->custom_cam_ptr, void, NULL);
        target_id = ((CamPlayerMgr *)g_player_craft_mgr)->player_ids[player_idx];
        camera_init_mode(&next_cam, (u8)mode, target_id);
        camera_transition_to(0, &next_cam, 2.0f);
        F5_PTR_GET(get_player_v127(player_idx)->sub, CamPlayerSub)->saved_cam_mode = mode;
    }
}

static inline s32 is_player_id_v138(CamPlayerMgr *mgr, s32 id) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (id == mgr->player_ids[i]) {
            return 1;
        }
    }
    return 0;
}

static inline s32 find_player_idx_v123(CamPlayerMgr *mgr, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0x45;
    }
    for (i = 0; i < 2; i++) {
        if (id == mgr->player_ids[i]) {
            return i;
        }
    }
    return 0x45;
}

static inline CamPlayer *get_player_v128(CamPlayerMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->players[idx], CamPlayer);
}

static inline CamSlot *get_cam_slot_v124(s32 pair_idx, s32 slot_idx) {

    return &((CamSlot (*)[2])g_camera_slots)[pair_idx][slot_idx];
}

void camera_set_target_actor(s32 pair_idx, s32 slot_idx, s32 target_id) {

    F5Vec3fPadded sector_pos;

    get_cam_slot_v124(pair_idx, slot_idx)->target_id = target_id;
    if (target_id != INVALID_IDX_U16) {
        if (g_is_cutscene_active == 0 && is_player_id_v138(((CamPlayerMgr *)g_player_craft_mgr), target_id)) {
            CamSlot *slot;
            CamPlayer *player = get_player_v128(((CamPlayerMgr *)g_player_craft_mgr), find_player_idx_v123(((CamPlayerMgr *)g_player_craft_mgr), target_id));
            slot = get_cam_slot_v124(pair_idx, slot_idx);
            camera_apply_craft_preset(slot, player->craft_type);
            if (g_is_indoor_sector_level != 0) {
                sector_pos.x = slot->x / 10.0f + F5_PTR_GET(F5_PTR_GET(g_world_sector, CamSectorOriginRef)->hdr, CamSectorOrigin)->origin_x;
                sector_pos.y = slot->z / 10.0f + F5_PTR_GET(F5_PTR_GET(g_world_sector, CamSectorOriginRef)->hdr, CamSectorOrigin)->origin_y;
                sector_pos.z = -slot->y / 10.0f + F5_PTR_GET(F5_PTR_GET(g_world_sector, CamSectorOriginRef)->hdr, CamSectorOrigin)->origin_z;
                slot->sector_id = world_find_sector(&sector_pos, 0xFFFF);
            }
        }
    }
    sound_listener_snap_to_camera();
}

static __inline__ void v3_sub(Vec3f *a, Vec3f *b) {
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

static __inline__ void v3_add(Vec3f *a, Vec3f *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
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

static __inline__ f32 v3_dot(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void v3_norm(Vec3f *a) {
    f32 inv = 1.0f / sqrtf(a->x * a->x + a->y * a->y + a->z * a->z);
    a->x *= inv;
    a->y *= inv;
    a->z *= inv;
}

static __inline__ void v3_sub_scaled(Vec3f *a, Vec3f *b, f32 s) {
    a->x -= s * b->x;
    a->y -= s * b->y;
    a->z -= s * b->z;
}

static __inline__ void v3_add_scaled(Vec3f *a, Vec3f *b, f32 s) {
    a->x += s * b->x;
    a->y += s * b->y;
    a->z += s * b->z;
}

static __inline__ f32 f5_tanf(f32 x) {
    f32 s = sinf(x);
    return s / __cosf(x);
}

static __inline__ s32 split_off(s32 a, s32 live) {

    s32 b = 1;
    s32 c = 1;
    s32 count = 4;
    if (a) {
        b = 0;
    }
    if (b == 0 && live != 0) {
        vec3_normalize(0);
        c = 0;
    }
    if (c == 0 && live != 0) {
        vec3_normalize(0);
        count = 0;
    }
    return count;
}

void camera_avoid_terrain_vel(s32 viewport_idx, CamObj *cam, f32 dt) {

    HitInfo hit;
    Vec3Pad frustum_ray;
    Vec3f corners[4];
    Mtx34Pad mtx;
    Vec3Pad ray;
    Vec3Pad clipped_vel;
    Vec3Pad ray_clipped_vel;
    ViewCfg *vc;
    f32 dist;
    s32 i;
    Vec3f *corner_ptr;
    Vec3f *corner_cur;
    f32 h;
    f32 half_fov_tan;

    if (!((cam->flags ^ 1) & 1)) {
        if (g_is_indoor_sector_level == 0 && g_has_heightmap_terrain != 0) {
            vc = &((ViewCfg *)g_viewports)[viewport_idx];
            if (vc->fov != 0.0f) {
                HitInfo *hp;
                Vec3f *rp;
                frustum_ray.v.x = (f32)(((f32)(-vc->w) * 0.5) * (240.0 / (f64)vc->h));
                frustum_ray.v.y = (f32)(((f32)(-vc->h) * 0.5) * (240.0 / (f64)vc->h));
                half_fov_tan = (f32)(((f64)((vc->fov + 2.0f) * 0.5f) * 3.141592653589793) / 180.0);
                half_fov_tan = f5_tanf(half_fov_tan);
                dist = vc->near_z * 3.0f * g_target_fps;
                frustum_ray.v.z = 120.0f / half_fov_tan;
                vec3_normalize(&frustum_ray.v);
                v3_scale(&frustum_ray.v, dist);

                pose_to_mtx34_scaled(&mtx.m, cam, 1.0f);
                mtx34_transform_point(&mtx.m, &frustum_ray.v, &corners[0]);
                frustum_ray.v.x = -frustum_ray.v.x;
                mtx34_transform_point(&mtx.m, &frustum_ray.v, &corners[1]);
                frustum_ray.v.y = -frustum_ray.v.y;
                mtx34_transform_point(&mtx.m, &frustum_ray.v, &corners[2]);
                frustum_ray.v.x = -frustum_ray.v.x;
                mtx34_transform_point(&mtx.m, &frustum_ray.v, &corners[3]);

                hp = &hit;
                rp = &ray.v;
                corner_ptr = corners;
                {
                    s32 off = split_off(0, viewport_idx);
                    Vec3f *base = &corners[4];
                    corner_cur = base - off;
                }
                for (i = 0; i < 4; corner_cur++, i++) {
                    frustum_ray.v = *corner_cur;
                    v3_sub(&frustum_ray.v, &cam->pos);
                    if (g_is_indoor_sector_level != 0) {
                        if (sector_coll_raycast(cam->sector_id, &cam->pos, &frustum_ray.v, hp, 0xFF) != 0) {
                            v3_norm(&frustum_ray.v);
                            v3_scale(&frustum_ray.v, -hit.dist);
                            v3_add(&cam->pos, &frustum_ray.v);
                        }
                    } else {
                        ray.v.x = 0.0f;
                        rp->y = 10.0f;
                        ray.v.z = 0.0f;
                        if (terrain_raycast(corner_ptr, rp, hp, 0xFF) != 0) {
                            h = hit.y;
                            if (hit.type == 2) {
                                h -= 2.0f;
                                v3_neg(&hit.normal);
                            }
                        } else {
                            h = world_get_ground_height(corner_ptr, 0xFFFF, hp);
                        }
                        half_fov_tan = 2.0f;
                        if (h - half_fov_tan < corners[i].y) {
                            frustum_ray.v = hit.normal;
                            v3_scale(&frustum_ray.v, corners[i].y - (h - half_fov_tan));
                            clipped_vel.v = cam->vel;
                            v3_neg(&hit.normal);
                            if (v3_dot(&cam->vel, &hit.normal) < 0.001f) {
                                coll_clip_velocity(((s32 *)g_player_craft_mgr), &clipped_vel.v, &hit.normal, 1.01f);
                                v3_sub_scaled(&cam->pos, &cam->vel, dt);
                                v3_add_scaled(&cam->pos, &clipped_vel.v, dt);
                                cam->vel = clipped_vel.v;
                            }
                            cam->pos.y -= (corners[i].y - h) * dt;
                        } else if (terrain_raycast(&cam->pos, &frustum_ray.v, &hit, 0xFF) != 0 && hit.type == 1) {
                            frustum_ray.v = hit.normal;
                            v3_scale(&frustum_ray.v, corners[i].y - (hit.y - half_fov_tan));
                            ray_clipped_vel.v = cam->vel;
                            v3_neg(&hit.normal);
                            if (v3_dot(&cam->vel, &hit.normal) < 0.001f) {
                                coll_clip_velocity(((s32 *)g_player_craft_mgr), &ray_clipped_vel.v, &hit.normal, 1.01f);
                                v3_sub_scaled(&cam->pos, &cam->vel, dt);
                                v3_add_scaled(&cam->pos, &ray_clipped_vel.v, dt);
                                cam->vel = ray_clipped_vel.v;
                            }
                        }
                    }
                    do {
                        corner_ptr++;
                    } while (0);
                }
            }
        }
    }
}

static __inline__ void vec3_sub_v144(Vec3f *a, Vec3f *b) {
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

void camera_clamp_above_terrain(s32 viewport_idx, CamObj *cam) {

    CornerPad corners;
    HitInfo hit;
    Vec3Pad ray;
    Mtx44 mtx;
    ViewCfg *vp;
    f32 clip_val;
    f32 dist;
    f32 s;
    f64 scale;
    f32 y_off;
    s32 i;

    if (((cam->flags ^ 1) & 1) || g_has_heightmap_terrain == 0) {
        return;
    }

    vp = &((ViewCfg *)g_viewports)[viewport_idx];
    clip_val = terrain_get_height_raw(cam->pos.x, cam->pos.z, 0);
    if (clip_val < cam->pos.y + 2.0f) {
        cam->pos.y = clip_val - 2.0f;
    }

    if (vp->fov == 0.0f) {
        return;
    }

    scale = 240.0 / (f64)vp->h;
    ray.v.x = (f32)((f64)(f32)(-vp->w) * 0.5 * scale);
    ray.v.y = (f32)((f64)(f32)(-vp->h) * 0.5 * scale);
    clip_val = ((f64)((vp->fov + 2.0f) * 0.5f) * 3.141592653589793) / 180.0;
    s = sinf(clip_val);
    clip_val = s / __cosf(clip_val);
    ray.v.z = 120.0f / clip_val;
    dist = 2.0f * vp->near_z * g_target_fps;

    vec3_normalize(&ray.v);
    y_off = 0.0f;
    ray.v.x *= dist;
    ray.v.y *= dist;
    ray.v.z *= dist;

    pose_to_mtx34_scaled(&mtx, cam, 1.0f);
    mtx34_transform_point(&mtx, &ray.v, &corners.c[0]);
    ray.v.x = -ray.v.x;
    mtx34_transform_point(&mtx, &ray.v, &corners.c[1]);
    ray.v.y = -ray.v.y;
    mtx34_transform_point(&mtx, &ray.v, &corners.c[2]);
    ray.v.x = -ray.v.x;
    mtx34_transform_point(&mtx, &ray.v, &corners.c[3]);

    for (i = 0; i < 4; i++) {
        corners.c[i].y += y_off;
        ray.v = corners.c[i];
        vec3_sub_v144(&ray.v, &cam->pos);
        if (terrain_raycast(&corners.c[i], &ray.v, &hit, 0xFF) != 0) {
            f32 t;
            f32 orig_y;
            f32 diff;
            if (hit.dist > 1.0f) {
                hit.dist = 1.0f;
            } else if (hit.dist < 0.0f) {
                hit.dist = 0.0f;
            }
            t = hit.dist;
            orig_y = ray.v.y;
            ray.v.x *= t;
            ray.v.y *= t;
            ray.v.z *= t;
            orig_y = ray.v.y - orig_y;
            diff = orig_y;
            cam->pos.y += diff;
            y_off += diff;
        }
    }
}

s32 camera_try_move(CamMoveState *cam, Vec3f *delta, s32 apply_move) {
    CamMoveReq req;
    Vec3Pad diff;

    if (delta->x * delta->x + delta->y * delta->y + delta->z * delta->z < 0.00001f) {
        return 1;
    }

    if (g_is_indoor_sector_level == 0) {
        if (apply_move != 0) {
            cam->hdr.pos.x += delta->x;
            cam->hdr.pos.y += delta->y;
            cam->hdr.pos.z += delta->z;
        }
        return 1;
    }

    {
        u16 saved;
        s32 res;

        req.hdr = cam->hdr;
        req.hdr.vel = *delta;
        saved = cam->sector_id;
        res = sphere_coll_slide_move(&req, &cam->sector_id, 1.0f, cam->coll_flags, 1.1f);
        if (res == 0) {
            diff.v = req.hdr.pos;
            diff.v.x -= cam->hdr.pos.x;
            diff.v.y -= cam->hdr.pos.y;
            diff.v.z -= cam->hdr.pos.z;
            if (apply_move == 0) {
                goto restore;
            }
        }
        if (apply_move != 0) {
            cam->hdr.pos = req.hdr.pos;
        } else {
        restore:
            cam->sector_id = saved;
        }
        return 1;
    }
}

static inline CamPlayer *get_player_v129(CamPlayerMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->players[idx], CamPlayer);
}

static inline s32 has_flag_v136(CamPlayer *p, u32 mask) {
    return (p->craft_flags & mask) == mask;
}

static inline CamSlot *get_cam_slot_v15(u32 pair_idx, s32 slot_idx) {

    return &((CamSlot (*)[2])g_camera_slots)[pair_idx][slot_idx];
}

s32 camera_should_draw_player_craft(u32 player_idx) {

    u8 mode;

    if (g_is_cutscene_active != 0) {
        return 0;
    }
    if (get_player_v129(((CamPlayerMgr *)g_player_craft_mgr), player_idx) != NULL) {
        if (has_flag_v136(get_player_v129(((CamPlayerMgr *)g_player_craft_mgr), player_idx), 0x100000) ||
            has_flag_v136(get_player_v129(((CamPlayerMgr *)g_player_craft_mgr), player_idx), 0x80000)) {
            return 0;
        }
    }
    if (get_player_v129(((CamPlayerMgr *)g_player_craft_mgr), player_idx) != NULL) {
        if (F5_PTR_GET(get_player_v129(((CamPlayerMgr *)g_player_craft_mgr), player_idx)->sub, CamPlayerSub)->is_visible == 0 ||
            has_flag_v136(F5_PTR_GET(((CamPlayerMgr *)g_player_craft_mgr)->players[0], CamPlayer), 0x800000)) {
            return 0;
        }
    }
    mode = get_cam_slot_v15(player_idx, 0)->mode;
    if ((mode == 5 &&
         (!(get_cam_slot_v15(player_idx, 1)->flags & 1) ||
          get_cam_slot_v15(player_idx, 1)->mode == 6)) ||
        (mode == 6 &&
         (!(get_cam_slot_v15(player_idx, 1)->flags & 1) ||
          get_cam_slot_v15(player_idx, 1)->mode == 5))) {
        return 0;
    }
    return 1;
}

void camera_build_frustum(CamFrustumState *cam, f32 dt) {

    Mtx44 mtx;
    Vec3Pad corner_a;
    Vec3Pad corner_b;
    f32 dist;
    f32 frustum_t;
    f32 h;
    f32 s;

    dist = g_view_far_clip * g_target_fps;
    pose_to_mtx34_scaled(&mtx, cam, 1.0f);

    frustum_t = cam->fov * 0.5f * DEG2RAD_F;
    cam->planes[4].n.x = -cam->fwd.x;
    cam->planes[4].n.y = -cam->fwd.y;
    cam->planes[4].n.z = -cam->fwd.z;
    cam->eye.x = cam->pos.x;
    cam->eye.y = cam->pos.y;
    cam->eye.z = cam->pos.z;
    cam->planes[4].d = -(cam->planes[4].n.x * (cam->pos.x - dist * cam->planes[4].n.x)
        + cam->planes[4].n.y * (cam->pos.y - dist * cam->planes[4].n.y)
        + cam->planes[4].n.z * (cam->pos.z - dist * cam->planes[4].n.z));

    h = 0.7f;
    corner_a.v.x = -1.0f;
    corner_a.v.y = -h;
    s = sinf(frustum_t);
    frustum_t = s / __cosf(frustum_t);
    corner_a.v.z = h / frustum_t;

    vec3_normalize_copy(&corner_b.v, &corner_a.v);
    mtx34_rotate_vec3(&mtx, &corner_b.v, &corner_a.v);

    frustum_t = cam->planes[4].d + (cam->planes[4].n.x * cam->pos.x + cam->planes[4].n.y * cam->pos.y + cam->planes[4].n.z * cam->pos.z);
    frustum_t /= (cam->planes[4].n.x * corner_a.v.x + cam->planes[4].n.y * corner_a.v.y + cam->planes[4].n.z * corner_a.v.z);

    cam->corners[0].x = cam->pos.x - corner_a.v.x * frustum_t;
    cam->corners[0].y = cam->pos.y - corner_a.v.y * frustum_t;
    cam->corners[0].z = cam->pos.z - corner_a.v.z * frustum_t;

    corner_b.v.x *= frustum_t;
    corner_b.v.y *= -frustum_t;
    corner_b.v.z *= -frustum_t;
    mtx34_transform_point(&mtx, &corner_b.v, &cam->corners[1]);
    corner_b.v.y = -corner_b.v.y;
    mtx34_transform_point(&mtx, &corner_b.v, &cam->corners[2]);
    corner_b.v.x = -corner_b.v.x;
    mtx34_transform_point(&mtx, &corner_b.v, &cam->corners[3]);

    corner_a.v.x = cam->pos.x - cam->corners[0].x;
    corner_a.v.y = cam->pos.y - cam->corners[0].y;
    corner_a.v.z = cam->pos.z - cam->corners[0].z;
    corner_b.v.x = cam->pos.x - cam->corners[1].x;
    corner_b.v.y = cam->pos.y - cam->corners[1].y;
    corner_b.v.z = cam->pos.z - cam->corners[1].z;
    vec3_cross(&cam->planes[0].n, &corner_a.v, &corner_b.v);
    vec3_normalize(&cam->planes[0].n);
    cam->planes[0].d = -(cam->planes[0].n.x * cam->pos.x + cam->planes[0].n.y * cam->pos.y + cam->planes[0].n.z * cam->pos.z);

    corner_a.v.x = cam->pos.x - cam->corners[2].x;
    corner_a.v.y = cam->pos.y - cam->corners[2].y;
    corner_a.v.z = cam->pos.z - cam->corners[2].z;
    vec3_cross(&cam->planes[1].n, &corner_b.v, &corner_a.v);
    vec3_normalize(&cam->planes[1].n);
    cam->planes[1].d = -(cam->planes[1].n.x * cam->pos.x + cam->planes[1].n.y * cam->pos.y + cam->planes[1].n.z * cam->pos.z);

    corner_b.v.x = cam->pos.x - cam->corners[3].x;
    corner_b.v.y = cam->pos.y - cam->corners[3].y;
    corner_b.v.z = cam->pos.z - cam->corners[3].z;
    vec3_cross(&cam->planes[2].n, &corner_a.v, &corner_b.v);
    vec3_normalize(&cam->planes[2].n);
    cam->planes[2].d = -(cam->planes[2].n.x * cam->pos.x + cam->planes[2].n.y * cam->pos.y + cam->planes[2].n.z * cam->pos.z);

    corner_a.v.x = cam->pos.x - cam->corners[0].x;
    corner_a.v.y = cam->pos.y - cam->corners[0].y;
    corner_a.v.z = cam->pos.z - cam->corners[0].z;
    vec3_cross(&cam->planes[3].n, &corner_b.v, &corner_a.v);
    vec3_normalize(&cam->planes[3].n);
    cam->planes[3].d = -(cam->planes[3].n.x * cam->pos.x + cam->planes[3].n.y * cam->pos.y + cam->planes[3].n.z * cam->pos.z);
}

static inline CamUpdateSlot *get_prev_base_v134(CamUpdatePair *cams) {
    return &cams->src;
}

static inline void vec3_add_inplace(Vec3f *dst, const Vec3f *b) {
    dst->x += b->x;
    dst->y += b->y;
    dst->z += b->z;
}

static inline void vec3_sub_xyz(Vec3f *dst, f32 x, f32 y, f32 z) {
    dst->x -= x;
    dst->y -= y;
    dst->z -= z;
}

static inline f32 vec3_dist(const Vec3f *a, const Vec3f *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

void camera_update_all(f32 dt) {

    Vec3Pad old_pos;
    Vec3Pad new_pos;
    Vec3Pad flat_pos;
    s32 switched = 0;

    if (g_cam_free_mode_flag != 0) {
        if (((CamUpdatePair *)g_camera_slots)->dst.mode != 0) {
            camera_init_mode(&((CamUpdatePair *)g_camera_slots)->dst, CAM_MODE_FREE, g_player_actor_id);
            ((CamUpdatePair *)g_camera_slots)->dst.state = ((CamUpdateSlot *)g_active_cameras)->state;
            get_prev_base_v134(((CamUpdatePair *)g_camera_slots))->flags &= ~1;
            F5_FPTR_GET(((CamUpdatePair *)g_camera_slots)->dst.update, CamUpdateSlotFn)(&((CamUpdatePair *)g_camera_slots)->dst, 0.0f, 1);
        }
    } else {
        if (((CamUpdatePair *)g_camera_slots)->dst.mode == 0) {
            if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
                camera_enter_orbit_mode(0, F5_PTR_GET(F5_PTR_GET(g_player_ship, CamPlayer)->sub, CamPlayerSub)->orbit_craft_id, &g_cam_orbit_target_pose);
            } else {
                camera_init_mode(&((CamUpdatePair *)g_camera_slots)->dst, CAM_MODE_CHASE, g_player_actor_id);
            }
            ((CamUpdatePair *)g_camera_slots)->dst.state = ((CamUpdateSlot *)g_active_cameras)->state;
            get_prev_base_v134(((CamUpdatePair *)g_camera_slots))->flags &= ~1;
            F5_FPTR_GET(((CamUpdatePair *)g_camera_slots)->dst.update, CamUpdateSlotFn)(&((CamUpdatePair *)g_camera_slots)->dst, 0.0f, 1);
            switched = 1;
        }
    }

    F5_FPTR_GET(((CamUpdatePair *)g_camera_slots)->dst.update, CamUpdateSlotFn)(&((CamUpdatePair *)g_camera_slots)->dst, dt, 0);

    old_pos.v = ((CamUpdateSlot *)g_active_cameras)->state.pos;
    if (get_prev_base_v134(((CamUpdatePair *)g_camera_slots))->flags & 1) {
        CamUpdateSlot *prev = get_prev_base_v134(((CamUpdatePair *)g_camera_slots));
        if (F5_FPTR_GET(prev->update, CamUpdateSlotFn) != NULL) {
            F5_FPTR_GET(prev->update, CamUpdateSlotFn)(prev, dt, 0);
        } else {
            CamTargetPosRef *target = actor_get_entry(prev->target_id);
            if (target != NULL) {
                prev->state.pos = *F5_PTR_GET(target->pos, Vec3f);
                vec3_add_inplace(&prev->state.pos, &((CamUpdatePair *)g_camera_slots)->src.offset);
            }
        }
        camera_blend_step(0, dt);
    } else {
        (*(CamUpdateSlot *)g_active_cameras) = ((CamUpdatePair *)g_camera_slots)->dst;
    }

    if (g_has_heightmap_terrain != 0) {
        f32 thresh = 20.0f;
        new_pos.v = ((CamUpdateSlot *)g_active_cameras)->state.pos;
        if (g_current_level_id == LEVEL_SPECIAL_DARK) {
            thresh = 40.0f;
            if (g_world_shift_enabled != 0) {
                s32 use_alt = 0;
                if (fabsf(g_world_shift_offset.x) < 0.1f && fabsf(g_world_shift_offset.y) < 0.1f && fabsf(g_world_shift_offset.z) < 0.1f) {
                    use_alt = 1;
                }
                if (use_alt != 0) {
                    new_pos.v.x -= g_world_shift_alt_offset.x;
                    new_pos.v.y -= g_world_shift_alt_offset.y;
                    new_pos.v.z -= g_world_shift_alt_offset.z;
                    vec3_sub_xyz(&old_pos.v, g_world_shift_alt_offset.x, g_world_shift_alt_offset.y, g_world_shift_alt_offset.z);
                } else {
                    new_pos.v.x -= g_world_shift_offset.x;
                    new_pos.v.y -= g_world_shift_offset.y;
                    new_pos.v.z -= g_world_shift_offset.z;
                    vec3_sub_xyz(&old_pos.v, g_world_shift_offset.x, g_world_shift_offset.y, g_world_shift_offset.z);
                }
            }
        }
        flat_pos.v = new_pos.v;
        flat_pos.v.y = 0.0f;
        old_pos.v.y = 0.0f;
        if (vec3_dist(&old_pos.v, &flat_pos.v) > thresh) {
            heightmap_alloc_vtx_buffers(&new_pos.v);
        }
    }

    camera_build_frustum(((CamUpdateSlot *)g_active_cameras), dt);
    if (switched != 0 && g_has_heightmap_terrain != 0) {
        heightmap_alloc_vtx_buffers(&((CamUpdateSlot *)g_active_cameras)->state.pos2);
    }
}

static __inline__ f32 v3_dist(Vec3f *a, Vec3f *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

static __inline__ void v3_set(Vec3f *a, f32 x, f32 y, f32 z) {
    a->x = x;
    a->y = y;
    a->z = z;
}

CamViewportCfg *camera_setup_viewport(s32 cam_idx, s32 viewport_idx, s32 rect_x, s32 rect_y, s32 rect_w, s32 rect_h) {

    Mtx34Pad cam_mtx;
    Mtx34Pad target_mtx;
    Vec3Pad ray_dir;
    Vec3Pad ray_hit;
    Vec3Pad bounds_center;
    Vec3Pad ground_ray;
    Vec3Pad ground_hit;
    Vec3Pad cam_trans;
    CamRec *cam;
    CamViewportCfg *vc;
    f32 dist;
    f32 ground_h;

    if (viewport_idx != 0) {
        return NULL;
    }
    vc = ((CamViewportCfg *)g_viewports);
    cam = &((CamRec *)g_active_cameras)[cam_idx];
    if ((g_mission_flags & MISSION_FLAG_HANGAR_ACTIVE) || g_is_cutscene_active != 0) {
        if (g_is_cutscene_active != 0 && cam->target_id != INVALID_IDX_U16) {
            if (cam->target_id < 0) {
                static_obj_get_pose(cam->target_id, &target_mtx.m);
                target_mtx.m.t.x = 0.0f;
                target_mtx.m.t.y = 0.0f;
                target_mtx.m.t.z = 0.0f;
            } else {
#ifdef PC_PORT
                /* PC_PORT: Cutscene target_id can become stale if the actor was destroyed or
                 * failed to spawn; fall back to default viewport setup instead of NULL-deref. */
                EntObj *t_ent = actor_get_entry(cam->target_id);
                Mtx34 *t_mtx = (t_ent != NULL) ? F5_PTR_GET(t_ent->mtx, Mtx34) : NULL;
                if (t_mtx == NULL) {
                    pose_to_mtx34_scaled(&cam_mtx.m, cam, g_target_fps);
                    vc->near_z = 0.04f;
                    vc->far_z = 93.75f;
                    goto cutscene_vp_done;
                }
                target_mtx.m = *t_mtx;
#else
                target_mtx.m = *F5_PTR_GET(actor_get_entry(cam->target_id)->mtx, Mtx34);
#endif
            }
            v3_add(&target_mtx.m.r0, &cam->look_offset);
            dist = v3_dist(&cam->pos, &target_mtx.m.r0);
            if (g_has_heightmap_terrain != 0) {
                v3_set(&ray_dir.v, 0.0f, 10.0f, 0.0f);
                if (terrain_raycast(&cam->pos, &ray_dir.v, &ray_hit.v, 0xFF) != 0) {
                    ground_h = ray_hit.v.z - cam->pos.y;
                } else {
                    ground_h = terrain_get_height_raw(cam->pos.x, cam->pos.z, 0) - cam->pos.y;
                }
            } else {
                ground_h = 100.0f;
            }
            pose_to_mtx34_scaled(&cam_mtx.m, cam, g_target_fps * 4.0f);
            vc->far_z = 93.75f;
            vc->near_z = g_target_fps * FX_INV_256;
            if (dist < 19.0f || ground_h < 10.0f) {
                vc->near_z = 0.05859375f;
            }
            if (dist < 12.0f) {
                vc->near_z = 0.03529412f;
            }
            if (g_current_level_id == LEVEL_DROID_CONTROL_SHIP) {
                vc->near_z = 0.375f;
            }
        } else {
            pose_to_mtx34_scaled(&cam_mtx.m, cam, g_target_fps);
            vc->near_z = 0.04f;
            vc->far_z = 93.75f;
        }
#ifdef PC_PORT
cutscene_vp_done:
#endif
    } else if (g_is_indoor_sector_level == 0) {
        Vec3f *tp;
        if (cam->target_id != INVALID_IDX_U16 && (tp = actor_get_pose(cam->target_id)) != NULL) {
            EntObj *ent;
            dist = v3_dist(&cam->pos, tp);
            ent = actor_get_entry(cam->target_id);
            if (ent != NULL && ent->vp_y1 != 0) {
                BoundSph *bs = hob_inst_get_bounds(F5_PTR(void, ent->vp_y1));
                bounds_center.v = bs->pos;
                dist -= sqrtf(bs->rad_sq);
                if (dist < 0.0f) {
                    dist = 0.0f;
                }
            }
        } else {
            dist = 20.0f;
        }
        if (g_has_heightmap_terrain != 0) {
            v3_set(&ground_ray.v, 0.0f, 10.0f, 0.0f);
            if (terrain_raycast(&cam->pos, &ground_ray.v, &ground_hit.v, 0xFF) != 0) {
                ground_h = ground_hit.v.z - cam->pos.y;
            } else {
                ground_h = terrain_get_height_raw(cam->pos.x, cam->pos.z, 0) - cam->pos.y;
            }
        } else {
            ground_h = 100.0f;
        }
        pose_to_mtx34_scaled(&cam_mtx.m, cam, g_target_fps * 4.0f);
        vc->far_z = 93.75f;
        vc->near_z = g_target_fps * FX_INV_256;
        if (dist < 19.0f || ground_h < 10.0f) {
            vc->near_z = 0.05859375f;
        }
        if (dist < 12.0f) {
            vc->near_z = 0.03529412f;
        }
    } else {
        pose_to_mtx34_scaled(&cam_mtx.m, cam, g_target_fps);
        vc->near_z = 0.02f;
        vc->far_z = 93.75f;
    }
    vc->vp_x0 = 0;
    vc->vp_y0 = 0;
    vc->vp_x1 = 0;
    vc->vp_y1 = 0;
    vc->rect_x = rect_x;
    vc->rect_y = rect_y;
    vc->rect_w = rect_w;
    vc->rect_h = rect_h;
    if (g_current_level_id == LEVEL_SPECIAL_DARK) {
        vc->fov = (cam->fov * (f32)g_display_cfg.disp_h) / (f32)(g_display_cfg.disp_h + g_display_cfg.letterbox_h * 2);
    } else {
        vc->fov = cam->fov;
    }
    mtx_inverse_3x3(&vc->inv_mtx, &cam_mtx.m);
    cam_trans.v.x = cam_mtx.m.t.x;
    cam_trans.v.y = cam_mtx.m.t.y;
    cam_trans.v.z = cam_mtx.m.t.z;
    return vc;
}

static __inline__ void vec3_sub_v145(Vec3f *a, Vec3f *b) {
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

static __inline__ f32 vec3_dot_v139(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ s32 vec3_is_zero_v140(Vec3f *v) {
    return (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f);
}

static __inline__ void vec3_norm_v142(Vec3f *v) {
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static __inline__ void vec3_scale_v143(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

s32 camera_move_toward_target_damped(CamFollowState *cam, TargetObj *target, f32 keep_dist, f32 dt, s32 check_facing) {
    Vec3Pad diff;
    Vec3Pad step;
    f32 len;
    f32 dist;
    f32 ratio;
    f32 desired;
    f32 delta;
    f32 signed_delta;
    f32 d;
    s32 is_zero;
    s32 ret;

    cam->prev_dt = dt;
    diff.v = target->pos;
    vec3_sub_v145(&diff.v, &cam->pos);

    if (check_facing != 0 && vec3_dot_v139(&diff.v, &target->dir) < 0.0f) {
        return 1;
    }

    len = vec3_length(&diff.v);
    dist = fabsf(len - keep_dist);
    ret = 1;
    if (dist > 0.01f) {
        ratio = dist / 30.0f;
        if (ratio < 0.0f) {
            ratio = 0.0f;
        }
        if (ratio > 1.0f) {
            ratio = 1.0f;
        }

        desired = ratio * cam->max_speed;
        if (desired > cam->max_speed) {
            desired = cam->max_speed;
        }

        delta = cam->max_speed * dt;
        d = fabsf(desired - cam->cur_speed) * dt;
        if (d < delta) {
            delta = d;
        }
        if (delta < 0.01f) {
            delta = 0.0f;
        }

        signed_delta = (cam->cur_speed < desired) ? delta : -delta;

        cam->cur_accel = signed_delta;
        cam->cur_speed += signed_delta;
        if (cam->cur_speed > desired) {
            cam->cur_speed = desired;
        } else if (cam->cur_speed < 0.0f) {
            cam->cur_speed = 0.0f;
        }

        is_zero = vec3_is_zero_v140(&diff.v);
        ret = 1;
        if (!is_zero) {
            if (cam->cur_speed * dt <= len - keep_dist) {
                vec3_norm_v142(&diff.v);
                vec3_scale_v143(&diff.v, cam->cur_speed);
                step.v = diff.v;
                vec3_scale_v143(&step.v, dt);
                ret = camera_try_move(cam, &step.v, 1);
            }
        }

        cam->vel = diff.v;
    }

    return ret;
}

static __inline__ s32 v3_is_zero(Vec3f *a) {
    return a->x == 0.0f && a->y == 0.0f && a->z == 0.0f;
}

s32 camera_spring_follow_target(CamFollowState *cam, TargetObj *target, f32 keep_dist, f32 dt, s32 check_facing) {

    Vec3Pad goal_diff;
    Vec3Pad goal_pos;
    Vec3Pad backoff_vec;
    Vec3Pad neg_diff;
    Vec3Pad target_vel;
    Vec3Pad move_step;
    f32 len;
    f32 spd;
    s32 ret;

    goal_diff.v = target->pos;
    if (keep_dist != 0.0f) {
        backoff_vec.v = cam->pos;
        v3_sub(&backoff_vec.v, &target->pos);
        vec3_normalize(&backoff_vec.v);
        v3_scale(&backoff_vec.v, keep_dist);
        v3_add(&goal_diff.v, &backoff_vec.v);
        goal_pos.v = goal_diff.v;
        v3_sub(&goal_diff.v, &cam->pos);
    } else {
        goal_pos.v = goal_diff.v;
        v3_sub(&goal_diff.v, &cam->pos);
    }

    if (check_facing != 0 && v3_dot(&goal_diff.v, &target->dir) < 0.0f) {
        return 1;
    }

    len = vec3_length(&goal_diff.v);
    ret = 1;
    if (fabsf(len) > 0.01f) {
        target_vel.v = cam->prev_target_pos;
        v3_sub(&target_vel.v, &goal_pos.v);
        v3_scale(&target_vel.v, dt);
        neg_diff.v = goal_diff.v;
        v3_neg(&neg_diff.v);
        spd = ((0.0f - len) * -3.0f) + ((v3_dot(&neg_diff.v, &target_vel.v) / len) * 0.7f);
        if (spd > cam->max_speed) {
            spd = cam->max_speed;
        } else if (spd < -cam->max_speed) {
            spd = -cam->max_speed;
        }
        cam->cur_speed = spd;
        if (cam->cur_speed > cam->max_speed) {
            cam->cur_speed = cam->max_speed;
        } else if (cam->cur_speed < 0.0f) {
            cam->cur_speed = 0.0f;
        }
        if (!v3_is_zero(&goal_diff.v) && cam->cur_speed != 0.0f) {
            v3_norm(&goal_diff.v);
            v3_scale(&goal_diff.v, cam->cur_speed);
            move_step.v = goal_diff.v;
            v3_scale(&move_step.v, dt);
            ret = camera_try_move(cam, &move_step.v, 1);
        } else {
            ret = 1;
        }
        cam->vel = goal_diff.v;
    }
    cam->prev_target_pos = goal_pos.v;
    return ret;
}

static __inline__ s32 v3_is_near_zero(Vec3f *a) {
    return fabsf(a->x) < 0.0001f && fabsf(a->y) < 0.0001f && fabsf(a->z) < 0.0001f;
}

s32 camera_follow_target_smooth(CamFollowState *cam, TargetObj *target, f32 keep_dist, f32 dt, s32 check_facing) {

    Vec3Pad goal_diff;
    Vec3Pad goal_pos;
    Vec3Pad pre_backoff;
    Vec3Pad backoff_vec;
    Vec3Pad move_step;
    f32 len;
    f32 t;
    f32 target_spd;
    f32 delta;
    f32 max_d;
    s32 ret;

    if (cam->prev_dt < 0.0001f) {
        cam->prev_dt = 0.0f;
    }
    if (g_is_indoor_sector_level == 0) {
        if (cam->prev_dt < dt && cam->prev_dt != 0.0f) {
            goal_diff.v = target->pos;
            if (keep_dist != 0.0f) {
                pre_backoff.v = cam->pos;
                v3_sub(&pre_backoff.v, &target->pos);
                vec3_normalize(&pre_backoff.v);
                v3_scale(&pre_backoff.v, keep_dist);
                v3_add(&goal_diff.v, &pre_backoff.v);
                goal_pos.v = goal_diff.v;
                v3_sub(&goal_diff.v, &cam->pos);
            } else {
                goal_pos.v = goal_diff.v;
                v3_sub(&goal_diff.v, &cam->pos);
            }
            if (!v3_is_near_zero(&goal_diff.v)) {
                v3_norm(&goal_diff.v);
                v3_scale(&goal_diff.v, cam->cur_speed * (dt - cam->prev_dt));
                camera_try_move(cam, &goal_diff.v, 1);
            }
            dt = ((dt - cam->prev_dt) * dt * 0.5f) + cam->prev_dt;
        }
    }
    cam->prev_dt = dt;

    goal_diff.v = target->pos;
    if (keep_dist != 0.0f) {
        backoff_vec.v = cam->pos;
        v3_sub(&backoff_vec.v, &target->pos);
        vec3_normalize(&backoff_vec.v);
        v3_scale(&backoff_vec.v, keep_dist);
        v3_add(&goal_diff.v, &backoff_vec.v);
        goal_pos.v = goal_diff.v;
        v3_sub(&goal_diff.v, &cam->pos);
    } else {
        goal_pos.v = goal_diff.v;
        v3_sub(&goal_diff.v, &cam->pos);
    }

    if (check_facing != 0 && v3_dot(&goal_diff.v, &target->dir) < 0.0f) {
        return 1;
    }

    len = vec3_length(&goal_diff.v);
    ret = 1;
    if (fabsf(len) > 0.01f) {
        t = len / 30.0f;
        if (t < 0.0f) {
            t = 0.0f;
        }
        if (t > 1.0f) {
            t = 1.0f;
        }
        target_spd = t * cam->max_speed;
        if (target_spd > cam->max_speed) {
            target_spd = cam->max_speed;
        }
        max_d = cam->max_speed * dt;
        delta = fabsf(target_spd - cam->cur_speed) * dt;
        if (delta < max_d) {
            max_d = delta;
        }
        if (max_d < 0.01f) {
            max_d = 0.0f;
        }
        delta = max_d;
        if (!(cam->cur_speed < target_spd)) {
            delta = -delta;
        }
        cam->cur_accel = delta;
        cam->cur_speed += delta;
        if (cam->cur_speed > target_spd) {
            cam->cur_speed = target_spd;
        } else if (cam->cur_speed < 0.0f) {
            cam->cur_speed = 0.0f;
        }
        if (len < cam->cur_speed * dt && dt != 0.0f) {
            cam->cur_speed = len / dt;
        }
        v3_norm(&goal_diff.v);
        v3_scale(&goal_diff.v, cam->cur_speed);
        move_step.v = goal_diff.v;
        v3_scale(&move_step.v, dt);
        ret = camera_try_move(cam, &move_step.v, 1);
        cam->vel = goal_diff.v;
    }
    cam->prev_target_pos = goal_pos.v;
    return ret;
}

void camera_look_at_with_roll(CamPose *cam, Vec3f *target_pos, f32 roll_deg) {

    Vec3f look_dir;
    f32 mtx[16];
    Vec3f right_vec;
    f32 rx;
    f32 ry;

    look_dir.x = target_pos->x - cam->pos.x;
    look_dir.y = target_pos->y - cam->pos.y;
    look_dir.z = target_pos->z - cam->pos.z;
    vec3_normalize(&look_dir);
    rx = -(math_asinf(look_dir.y) * RAD2DEG_F);
    ry = math_atan2_pos(look_dir.x, look_dir.z) * RAD2DEG_F;
    rot_matrix_angle_fill(mtx, roll_deg);
    sincos_rotate_buffer_scaled(mtx, rx);
    rot_matrix_angle_neg_call(mtx, ry);
    cam->fwd.x = mtx[2];
    cam->fwd.y = mtx[5];
    cam->fwd.z = mtx[8];
    vec3_normalize(&cam->fwd);
    cam->up.x = mtx[1];
    cam->up.y = mtx[4];
    cam->up.z = mtx[7];
    vec3_normalize(&cam->up);
    if (fabsf(three_component_dot_product(&cam->fwd, &cam->up)) > 0.00001f) {
        vec3_cross(&right_vec, &cam->up, &cam->fwd);
        vec3_normalize(&right_vec);
        vec3_cross(&cam->up, &cam->fwd, &right_vec);
    }
}

void camera_align_to_pose_quat(CamPose *cam, CamPose *target, void *out_quat) {

    Vec3Pad axis;
    Vec3Pad dir;
    QuatPad q;
    Mat3x3Pad m0;
    Mat3x3Pad m1;
    Vec3Pad fwd;
    Vec3Pad up;
    Vec3Pad src_up;
    f32 angle;

    pose_to_mtx34_scaled(&m0, cam, 1.0f);
    dir.v.x = target->pos.x - cam->pos.x;
    dir.v.y = target->pos.y - cam->pos.y;
    dir.v.z = target->pos.z - cam->pos.z;
    vec3_normalize(&dir.v);
    vec3_cross(&axis.v, &cam->fwd, &dir.v);
    vec3_normalize(&axis.v);
    angle = math_acos_via_asin_complement(three_component_dot_product(&cam->fwd, &dir.v)) * RAD2DEG_F;
    if (fabsf(angle) > 0.001f) {
        drive_trig_pair_step(&q, &axis.v, angle);
        quat_to_matrix_convert(&q, &m1);
        mtx34_mul(&m1, &m0, &m0);
    }

    fwd.v.x = m0.m[0][2];
    fwd.v.y = m0.m[1][2];
    fwd.v.z = m0.m[2][2];
    vec3_cross(&axis.v, &target->fwd, &fwd.v);
    vec3_normalize(&axis.v);
    angle = math_acos_via_asin_complement(three_component_dot_product(&fwd.v, &target->fwd)) * RAD2DEG_F;
    if (fabsf(angle) > 0.001f) {
        drive_trig_pair_step(&q, &axis.v, -angle);
        src_up.v.x = m0.m[0][1];
        src_up.v.y = m0.m[1][1];
        src_up.v.z = m0.m[2][1];
        quat_rotate_vector(&q, &src_up.v, &up.v);
        vec3_normalize(&up.v);
    } else {
        up.v.x = m0.m[0][1];
        up.v.y = m0.m[1][1];
        up.v.z = m0.m[2][1];
    }

    angle = math_acos_via_asin_complement(three_component_dot_product(&up.v, &target->up)) * RAD2DEG_F;
    vec3_cross(&axis.v, &up.v, &target->up);
    if (three_component_dot_product(&axis.v, &target->fwd) < 0.0f) {
        angle = -angle;
    }
    if (fabsf(angle) > 0.5f) {
        vec3_normalize(&fwd.v);
        drive_trig_pair_step(&q, &fwd.v, angle);
        quat_to_matrix_convert(&q, &m1);
        mtx34_mul(&m1, &m0, &m0);
    }

    cam->fwd.x = m0.m[0][2];
    cam->fwd.y = m0.m[1][2];
    cam->fwd.z = m0.m[2][2];
    vec3_normalize(&cam->fwd);
    cam->up.x = m0.m[0][1];
    cam->up.y = m0.m[1][1];
    cam->up.z = m0.m[2][1];
    vec3_normalize(&cam->up);
    if (out_quat != NULL) {
        matrix_to_quat(&m0, out_quat);
    }
}

void camera_slerp_look_at_pose(CamPosePad *cam, CamPosePad *target, f32 slerp_t, Quat *out_quat) {

    Mat3x3Pad m0;
    QuatPad q0;
    Vec3Pad right;
    Vec3Pad fwd;
    CamPosePad xf;
    Mat3x3Pad m1;
    QuatPad q1;
    QuatPad q_out;
    Mat3x3Pad m_out;

    pose_to_mtx34_scaled(&m0, cam, 1.0f);
    fwd.v.x = target->pos.x - cam->pos.x;
    fwd.v.y = target->pos.y - cam->pos.y;
    fwd.v.z = target->pos.z - cam->pos.z;
    vec3_normalize(&fwd.v);
    vec3_cross(&right.v, &target->up, &fwd.v);
    xf.fwd = fwd.v;
    vec3_normalize(&right.v);
    vec3_cross(&xf.up, &fwd.v, &right.v);
    pose_to_mtx34_scaled(&m1, &xf, 1.0f);
    matrix_to_quat(&m0, &q0);
    matrix_to_quat(&m1, &q1);
    quat_slerp_step(&q0, &q1, slerp_t, &q_out);
    quat_to_matrix_convert(&q_out, &m_out);
    cam->fwd.x = m_out.m[0][2];
    cam->fwd.y = m_out.m[1][2];
    cam->fwd.z = m_out.m[2][2];
    vec3_normalize(&cam->fwd);
    cam->up.x = m_out.m[0][1];
    cam->up.y = m_out.m[1][1];
    cam->up.z = m_out.m[2][1];
    vec3_normalize(&cam->up);
    if (out_quat != NULL) {
        *out_quat = q_out.q;
    }
}

static __inline__ s32 vec3_near_v141(Vec3f *a, Vec3f *b) {
    if (fabsf(a->x - b->x) < 0.01f && fabsf(a->y - b->y) < 0.01f && fabsf(a->z - b->z) < 0.0f) {
        return 1;
    }
    return 0;
}

void camera_slerp_look_at_leveled(CamBankState *cam, CamPosePad *src_pose, CamPosePad *target_pose, f32 slerp_t, f32 bank_weight, Quat *out_quat) {

    Mat3x3Pad m0;
    QuatPad q0;
    Vec3Pad right;
    Vec3Pad dir;
    Mat3x3Pad m_alt;
    CamPosePad xf;
    Mat3x3Pad m1;
    QuatPad q1;
    QuatPad q_out;
    Vec3Pad right_bak;
    Mat3x3Pad m_out;

    if (vec3_near_v141(&src_pose->pos, &target_pose->pos)) {
        src_pose->fwd = target_pose->fwd;
        src_pose->up = target_pose->up;
        if (out_quat != NULL) {
            pose_to_mtx34_scaled(&m_alt, target_pose, 1.0f);
            matrix_to_quat(&m_alt, out_quat);
        }
        return;
    }

    pose_to_mtx34_scaled(&m0, src_pose, 1.0f);
    dir.v.x = target_pose->pos.x - src_pose->pos.x;
    dir.v.y = target_pose->pos.y - src_pose->pos.y;
    dir.v.z = target_pose->pos.z - src_pose->pos.z;
    vec3_normalize(&dir.v);
    vec3_cross(&right.v, &target_pose->up, &dir.v);
    xf.fwd = dir.v;
    if (fabsf(right.v.y) > 0.99f) {
        if (right.v.y < 0.0f) {
            right.v = target_pose->up;
        } else {
            right.v = target_pose->up;
        }
    } else {
        right.v.y = 0.0f;
    }
    vec3_normalize(&right.v);
    vec3_cross(&xf.up, &dir.v, &right.v);
    pose_to_mtx34_scaled(&m1, &xf, 1.0f);
    matrix_to_quat(&m0, &q0.q);
    matrix_to_quat(&m1, &q1.q);
    quat_slerp_step(&q0.q, &q1.q, slerp_t, &q_out.q);
    if (bank_weight != 0.0f) {
        f32 angle;

        right_bak.v = right.v;
        vec3_cross(&right.v, &target_pose->up, &dir.v);
        angle = math_acos_via_asin_complement(three_component_dot_product(&right.v, &right_bak.v)) * RAD2DEG_F;
        vec3_cross(&xf.up, &dir.v, &right.v);
        pose_to_mtx34_scaled(&m1, &xf, 1.0f);
        q0.q = q_out.q;
        matrix_to_quat(&m1, &q1.q);
        cam->bank_angle = angle;
        quat_slerp_step(&q0.q, &q1.q, cam->bank_blend, &q_out.q);
    }
    quat_to_matrix_convert(&q_out.q, &m_out);
    src_pose->fwd.x = m_out.m[0][2];
    src_pose->fwd.y = m_out.m[1][2];
    src_pose->fwd.z = m_out.m[2][2];
    vec3_normalize(&src_pose->fwd);
    src_pose->up.x = m_out.m[0][1];
    src_pose->up.y = m_out.m[1][1];
    src_pose->up.z = m_out.m[2][1];
    vec3_normalize(&src_pose->up);
    if (out_quat != NULL) {
        *out_quat = q_out.q;
    }
}

static __inline__ s32 v3_eq_bug(Vec3f *a, Vec3f *b) {
    return fabsf(a->x - b->x) < 0.01f && fabsf(a->y - b->y) < 0.01f && fabsf(a->z - b->z) < 0.0f;
}

static __inline__ void mtx_col1(Mtx43 *m, Vec3f *v) {
    v->x = m->m[0][1];
    v->y = m->m[1][1];
    v->z = m->m[2][1];
}

static __inline__ void mtx_col2(Mtx43 *m, Vec3f *v) {
    v->x = m->m[0][2];
    v->y = m->m[1][2];
    v->z = m->m[2][2];
}

void camera_track_pose_roll_damped(CamBlendSlot *cam, CamBlendSlot *target, s32 damp_roll) {

    Mtx43Pad snap_mtx;
    Mtx43Pad cam_mtx;
    Mtx43Pad target_mtx;
    Vec3Pad cur_vec;
    Vec3Pad look_vec;
    Vec3Pad axis_vec;
    QuatPad step_q;
    Mtx43iPad rot_mtx;
    QuatPad slerp_q;
    QuatPad pre_roll_q;
    QuatPad post_roll_q;
    f32 ang;

    if (v3_eq_bug(&cam->pos, &target->pos)) {
        cam->fwd = target->fwd;
        cam->up = target->up;
        pose_to_mtx34_scaled(&snap_mtx.m, target, 1.0f);
        matrix_to_quat(&snap_mtx.m, &cam->quat);
        return;
    }

    pose_to_mtx34_scaled(&cam_mtx.m, cam, 1.0f);
    pose_to_mtx34_scaled(&target_mtx.m, target, 1.0f);
    cur_vec.v = cam->fwd;
    look_vec.v = target->pos;
    axis_vec.v = target->pos;
    v3_sub(&look_vec.v, &cam->pos);
    if (vec3_normalize(&look_vec.v) <= 0.00001f) {
        matrix_to_quat(&cam_mtx.m, &cam->quat);
        return;
    }

    ang = math_acos_via_asin_complement(v3_dot(&cur_vec.v, &look_vec.v)) * RAD2DEG_F;
    if (fabsf(ang) > 0.01f) {
        vec3_cross(&axis_vec.v, &cur_vec.v, &look_vec.v);
        v3_norm(&axis_vec.v);
        drive_trig_pair_step(&step_q.q, &axis_vec.v, ang);
        quat_to_matrix_convert(&step_q.q, (Mtx43 *)&rot_mtx.m);
        rot_mtx.m.tx = 0;
        rot_mtx.m.ty = 0;
        rot_mtx.m.tz = 0;
        cur_vec.v = cam->pos;
        mtx34_mul((Mtx43 *)&rot_mtx.m, &cam_mtx.m, &cam_mtx.m);
        cam_mtx.m.m[3][0] = cur_vec.v.x;
        cam_mtx.m.m[3][1] = cur_vec.v.y;
        cam_mtx.m.m[3][2] = cur_vec.v.z;
        matrix_to_quat(&cam_mtx.m, &step_q.q);
        quat_slerp_step(&cam->quat, &step_q.q, 0.99f, &slerp_q.q);
        quat_to_matrix_convert(&slerp_q.q, &cam_mtx.m);
    }

    mtx_col2(&cam_mtx.m, &cur_vec.v);
    v3_norm(&cur_vec.v);
    mtx_col2(&target_mtx.m, &look_vec.v);
    v3_norm(&look_vec.v);
    ang = math_acos_via_asin_complement(v3_dot(&cur_vec.v, &look_vec.v)) * RAD2DEG_F;
    if (!(fabsf(ang) < 0.01f)) {
        vec3_cross(&axis_vec.v, &look_vec.v, &cur_vec.v);
        v3_norm(&axis_vec.v);
        drive_trig_pair_step(&step_q.q, &axis_vec.v, -ang);
        mtx_col1(&cam_mtx.m, &look_vec.v);
        v3_norm(&look_vec.v);
        quat_rotate_vector(&step_q.q, &look_vec.v, &cur_vec.v);
        v3_norm(&cur_vec.v);
        mtx_col1(&target_mtx.m, &look_vec.v);
        v3_norm(&look_vec.v);
        ang = math_acos_via_asin_complement(v3_dot(&cur_vec.v, &look_vec.v)) * RAD2DEG_F;
        if (!(fabsf(ang) < 0.01f)) {
            vec3_cross(&cur_vec.v, &cur_vec.v, &look_vec.v);
            mtx_col2(&target_mtx.m, &look_vec.v);
            v3_norm(&look_vec.v);
            if (v3_dot(&cur_vec.v, &look_vec.v) < 0.0f) {
                ang = -ang;
            }
            if (damp_roll != 0) {
                ang *= cam->roll_damping;
            }
            if (fabsf(ang) > 0.01f) {
                mtx_col2(&cam_mtx.m, &axis_vec.v);
                v3_norm(&axis_vec.v);
                drive_trig_pair_step(&step_q.q, &axis_vec.v, ang);
                quat_to_matrix_convert(&step_q.q, &target_mtx.m);
                target_mtx.m.m[3][0] = 0.0f;
                target_mtx.m.m[3][1] = 0.0f;
                target_mtx.m.m[3][2] = 0.0f;
                cur_vec.v.x = cam_mtx.m.m[3][0];
                cur_vec.v.y = cam_mtx.m.m[3][1];
                cur_vec.v.z = cam_mtx.m.m[3][2];
                matrix_to_quat(&cam_mtx.m, &pre_roll_q.q);
                mtx34_mul(&target_mtx.m, &cam_mtx.m, &cam_mtx.m);
                matrix_to_quat(&cam_mtx.m, &post_roll_q.q);
                quat_slerp_step(&pre_roll_q.q, &post_roll_q.q, 0.99f, &step_q.q);
                quat_to_matrix_convert(&step_q.q, &cam_mtx.m);
                cam_mtx.m.m[3][0] = cur_vec.v.x;
                cam_mtx.m.m[3][1] = cur_vec.v.y;
                cam_mtx.m.m[3][2] = cur_vec.v.z;
            }
        }
    }

    cam->fwd.x = cam_mtx.m.m[0][2];
    cam->fwd.y = cam_mtx.m.m[1][2];
    cam->fwd.z = cam_mtx.m.m[2][2];
    vec3_normalize(&cam->fwd);
    cam->up.x = cam_mtx.m.m[0][1];
    cam->up.y = cam_mtx.m.m[1][1];
    cam->up.z = cam_mtx.m.m[2][1];
    vec3_normalize(&cam->up);
    matrix_to_quat(&cam_mtx.m, &cam->quat);
}

void camera_slot_set_pos(s32 pair_idx, s32 slot_idx, s32 *pos_words) {

    CamSlotWords *slot;

    if (g_has_heightmap_terrain != 0) {
        heightmap_alloc_vtx_buffers(pos_words);
    }
    slot = &((CamSlotWords (*)[2])g_camera_slots)[pair_idx][slot_idx];
    slot->pos_words[0] = pos_words[0];
    slot->pos_words[1] = pos_words[1];
    slot->pos_words[2] = pos_words[2];
}

void camera_slot_set_fwd(s32 pair_idx, s32 slot_idx, s32 *fwd_words) {

    CamSlotWords *slot = &((CamSlotWords (*)[2])g_camera_slots)[pair_idx][slot_idx];

    slot->fwd_words[0] = fwd_words[0];
    slot->fwd_words[1] = fwd_words[1];
    slot->fwd_words[2] = fwd_words[2];
}

void camera_slot_set_up(s32 pair_idx, s32 slot_idx, s32 *up_words) {

    CamSlotWords *slot = &((CamSlotWords (*)[2])g_camera_slots)[pair_idx][slot_idx];

    slot->up_words[0] = up_words[0];
    slot->up_words[1] = up_words[1];
    slot->up_words[2] = up_words[2];
}

static inline CamSlotWords *get_cam_slot_v26(s32 pair_idx, s32 slot_idx) {

    return &((CamSlotWords (*)[2])g_camera_slots)[pair_idx][slot_idx];
}

void camera_slot_set_fov(s32 pair_idx, s32 slot_idx, f32 fov) {
    get_cam_slot_v26(pair_idx, slot_idx)->fov = fov;
}

void camera_slot_set_look_offset(s32 pair_idx, s32 slot_idx, s32 *offset_words) {

    CamSlotWords *slot = &((CamSlotWords (*)[2])g_camera_slots)[pair_idx][slot_idx];

    slot->look_offset[0] = offset_words[0];
    slot->look_offset[1] = offset_words[1];
    slot->look_offset[2] = offset_words[2];
}

static inline CamSlot *get_cam_slot_v16(s32 pair_idx, s32 slot_idx) {

    return &((CamSlot (*)[2])g_camera_slots)[pair_idx][slot_idx];
}

void camera_cancel_blend(s32 pair_idx) {
    CamSlot *prev;

    g_cam_blend_timers.raw_pair[pair_idx].elapsed = 0;
    g_cam_blend_timers.raw_pair[pair_idx].duration = 0;
    prev = get_cam_slot_v16(pair_idx, 1);
    prev->flags &= ~1;
}

void camera_update_sector(CamSlot *cam)
{

    f32 pos_x;
    f32 sector_pos[3];
    CamSectorOrigin *origin;
    if (g_is_indoor_sector_level != 0)
    {
        pos_x = cam->x;
        origin = F5_PTR_GET(F5_PTR_GET(g_world_sector, CamSectorOriginRef)->hdr, CamSectorOrigin);
        sector_pos[0] = (pos_x / 10.0f) + origin->origin_x;
        sector_pos[1] = (cam->z / 10.0f) + origin->origin_y;
        sector_pos[2] = ((-cam->y) / 10.0f) + origin->origin_z;
        cam->sector_id = world_find_sector(sector_pos, 0xFFFF);
    }
}

static inline CamPlayer *get_player_v130(CamPlayerMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->players[idx], CamPlayer);
}

void camera_force_player_mode(u32 pair_idx, u8 mode, s32 target_id) {

    CamModeInitBuf next_cam;
    CamSlotCopy188 *dst;
    CamPairCopy310 *src;

    camera_init_mode(&next_cam, mode, target_id);
    camera_transition_to(pair_idx, &next_cam, 0.0f);
    dst = &((CamSlotCopy188 *)g_active_cameras)[pair_idx];
    src = &((CamPairCopy310 *)g_camera_slots)[pair_idx];
    *dst = src->sub;
    F5_PTR_GET(get_player_v130(((CamPlayerMgr *)g_player_craft_mgr), pair_idx)->sub, CamPlayerSub)->saved_cam_mode = mode;
    if (g_has_heightmap_terrain != 0) {
        heightmap_alloc_vtx_buffers(&((CamSlotCopy188 *)g_active_cameras)[pair_idx]);
    }
}

void camera_slot_invoke_update(s32 pair_idx, s32 slot_idx, s32 dt_bits, s32 init_flag) {

    CamSlotInvokeView *slot = &((CamSlotInvokeView (*)[2])g_camera_slots)[pair_idx][slot_idx];

    F5_FPTR_GET(slot->update_fn, CamSlotRawUpdateFn)(slot, dt_bits, init_flag);
}

s32 camera_indoor_ray_clear(CamObj *cam, Vec3f *delta) {
    CamRayHit hit_info;
    s32 hit;

    if (delta->x * delta->x + delta->y * delta->y + delta->z * delta->z < 0.00001f) {
        return 1;
    }
    if (g_is_indoor_sector_level == 0) {
        return 1;
    }
    hit = sector_coll_sphere_sweep(cam->sector_id, cam, delta, cam->coll_flags, &hit_info, 0xFF);
    if (hit != 0 && hit_info.dist > 0.99f) {
        hit = 0;
    }
    return hit ^ 1;
}

static inline void vec3_sub_v146(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

s32 camera_has_los_to_target(CamObj *cam) {

    s32 ret;

    if (g_is_indoor_sector_level != 0) {
        CamRayHit buf;
        CamTargetPosRef *res = actor_get_entry(cam->target_id);

        buf.pos = *F5_PTR_GET(res->pos, Vec3f);
        vec3_sub_v146(&buf.pos, &buf.pos, &cam->pos);
        ret = sector_coll_raycast(cam->sector_id, cam, &buf.pos, 0, 0xFF) ^ 1;
    } else {
        ret = 1;
    }
    return ret;
}

f32 camera_get_roll_blend(s32 cam_idx)
{

    CamBlendSlot *slot;
    slot = ((CamBlendSlot *) (((s32 *)g_active_cameras))) + cam_idx;
    return slot->roll_blend;
}

void camera_system_init(void) {

    s32 i;
    for (i = 0; i < 2; i++) {
        mem_zero_dcache(&((CamSlot (*)[2])g_camera_slots)[i][0], 0x188);
        mem_zero_dcache(&((CamSlot (*)[2])g_camera_slots)[i][1], 0x188);
        mem_zero_dcache(&((CamSlot *)g_active_cameras)[i], 0x188);
        mem_zero_dcache(&g_cam_blend_timers.raw_pair[i], 8);
    }
}

void camera_system_shutdown(void) {
}

void *camera_get_active(s32 cam_idx) {

    CamSlotViewRaw *slot;

    slot = &((CamSlotViewRaw *)g_active_cameras)[cam_idx];
    if (!(slot->flags & 1)) {
        slot = NULL;
    }
    return slot;
}
