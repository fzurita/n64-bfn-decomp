/* Merged Pure-C TU: overlay/game/cutscene (23 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "n64_pad.h"
#include "script_vm_ops.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

#define CUTSCENE_LETTERBOX_HEIGHT_NUM 0xAA
#define CUTSCENE_SAVE_FLAG_THEED      0x43
#define CUTSCENE_CAM_RAY_MASK         0x3F
#define CUTSCENE_WHITELIST_MAX        10U

#define SCRIPT_REF_LOW16_MASK         0xFFFF
#define SCRIPT_REF_ID_MASK            0x7F
#define SCRIPT_FLAG_EXT_OFFSET        0x80
#define SCRIPT_FLAG_WORD_MASK         0x03
#define SCRIPT_FLAG_BIT_MASK          0x1F

typedef enum LevelObjFlagBits {
    LEVEL_OBJ_FLAG_STATIC_PROP = 0x008,
    LEVEL_OBJ_FLAG_HIDDEN      = 0x200,
    LEVEL_OBJ_FLAG_DISABLED    = 0x400
} LevelObjFlagBits;

#define LEVEL_OBJ_STATIC_ID_MASK      0x7FFFFFFF
#define LEVEL_OBJ_SCRIPT_ACTIVE       0x01
#define LEVEL_OBJ_SCRIPT_CUTSCENE     0x80
#define LEVEL_OBJ_SCRIPT_PLAYING      (LEVEL_OBJ_SCRIPT_CUTSCENE | LEVEL_OBJ_SCRIPT_ACTIVE)

typedef enum ActorVisFlagBits {
    ACTOR_VIS_ACTIVE_BIT0 = 0x01,
    ACTOR_VIS_ACTIVE_BIT1 = 0x02,
    ACTOR_VIS_ACTIVE_BIT2 = 0x04,
    ACTOR_VIS_ACTIVE_MASK = 0x07,
    ACTOR_VIS_SAVED_BIT0  = 0x20,
    ACTOR_VIS_SAVED_BIT1  = 0x40,
    ACTOR_VIS_SAVED_BIT2  = 0x80,
    ACTOR_VIS_SAVED_MASK  = 0xE0
} ActorVisFlagBits;

#define ACTOR_VIS_CLEAR_ACTIVE_MASK   0xF8
#define ACTOR_VIS_CLEAR_SAVED_MASK    0x1F
#define ACTOR_FLAG_HIDDEN             0x0020
#define ACTOR_FLAG_CLEAR_HIDDEN       0xFFDF
#define MODEL_RENDER_FLAG_CULL        0x02

typedef union CutsceneActorWhitelist {
    s32 first;
    s32 ids[1];
} CutsceneActorWhitelist;

extern CutsceneActorWhitelist g_cutscene_actor_whitelist;

typedef enum CutsceneCmpOp {
    CUTSCENE_CMP_GE = 0,
    CUTSCENE_CMP_GT = 1,
    CUTSCENE_CMP_EQ = 2,
    CUTSCENE_CMP_LT = 3,
    CUTSCENE_CMP_LE = 4
} CutsceneCmpOp;

typedef struct {
    u8 pad0[0x38];
    s32 actor_id;
} DeathCamArg;
typedef struct {
    u16 btns;
    s8 stick_x;
    s8 stick_y;
    u8 status;
    u8 pad5;
} BfPadSlotRec;
typedef struct {
    s32 flag_ref;
    s32 var_ref;
    s32 cmp_op;
    s32 cmp_val;
    s32 next_obj_ref;
} CutsceneSplineCond;
typedef struct {
    u8 pad0[0x5C];
    CutsceneSplineCond conds[4];
} CutsceneSplineNode;
typedef struct {
    f32 time;
    F5_PTR_CELL(u8) script;
    f32 spline_t;
    u16 target_obj_id;
    u16 spline_obj_id;
    f32 fov_from;
    f32 fov_to;
    f32 fov_duration;
    u8 cam_change;
    u8 fov_change;
    u8 cam_free;
    u8 has_script;
} CutsceneEventA;
typedef struct {
    u8 pad0[0x1C];
    s32 spline_count;
    u8 pad20[4];
    F5_PTR_CELL(s32) spline_knots;
    u8 pad28[0x10];
    s32 actor_id;
} CutsceneLevelObjA;
typedef struct {
    s32 count;
    F5_PTR_CELL(s32) knots;
    s32 end_knot;
} CutsceneSplineA;
typedef struct {
    u8 pad0[0x3C];
    f32 t;
    s32 seg_idx;
    s32 last_seg;
} CutsceneSplineEvalA;
typedef struct {
    Vec3f v;
    u8 pad[0x40 - 0xC];
} VecSlot;
typedef struct {
    f32 time;
    u8 pad4[8];
    f32 look_mode;
    Vec3f look_offset;
    f32 c3;
    f32 c2;
    f32 c1;
    f32 c0;
} CutsceneKey;
typedef struct {
    s32 idx;
    F5_PTR_CELL(f32) ptr;
} CutsceneSplineRaw;
typedef struct {
    u8 pad0[0x16];
    u8 vis_flags;
    u8 pad17[5];
} VisActorSlot;
typedef struct {
    u8 pad0[8];
    s32 render_flags;
} VisActorModel;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(VisActorModel) model;
    u8 pad14[4];
    u16 actor_flags;
} VisActor;
typedef struct {
    u8 pad0[3];
    s8 script_flags;
    u8 pad4[0x34];
    s32 actor_id;
    s32 flags;
} VisLevelObj;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} CutsceneRecVec3;
typedef struct {
    f32 time;
    u32 script;
    u8 pad8[0x14];
    u8 cam_change;
    u8 pad1D[2];
    u8 has_script;
} CutsceneEventRec;
typedef struct {
    f32 time;
    f32 ease;
    f32 cut_flag;
    u8 padC[4];
    CutsceneRecVec3 look_offset;
    u8 pad1C[0x2C - 0x1C];
} CutsceneKeyRec;
typedef struct {
    CutsceneRecVec3 cam_pos;
    u8 padC[0x24];
    F5_PTR_CELL(u16) actor_ids;
    u32 prop_ids;
    u16 actor_count;
    u16 pad3A;
    F5_PTR_CELL(CutsceneEventRec) events;
    u16 event_count;
    u8 pad42[6];
    u32 craft_obj_ids;
    u8 pad4C[4];
    F5_PTR_CELL(CutsceneKeyRec) keys;
    u16 key_count;
    u16 pad56;
} CutsceneRec;
typedef struct {
    u8 pad0[0x54];
    F5_PTR_CELL(u8 *) obj_records;
    u32 cutscene_count;
    F5_PTR_CELL(CutsceneRec) cutscenes;
} LevelDataHdr;
typedef struct {
    u8 pad0[0x16];
    u8 vis_flags;
    u8 pad17[0x1C - 0x17];
} DespawnActorSlot;
typedef struct {
    u8 pad0[0x38];
    s32 actor_id;
    u32 flags;
} DespawnLevelObj;
typedef struct {
    u32 count;
    F5_PTR_CELL(DespawnLevelObj *) items;
} LevelObjList;
typedef struct {
    u8 pad0[0x14];
    s32 id;
} DespawnActor;
typedef struct {
    u8 pad0[0x1B8];
    s32 player_actor_id;
} DespawnPlayerMgr;
typedef struct {
    Vec3f v;
    u8 pad[0x40 - 0xC];
} Vec3f64;
typedef struct {
    u8 pad0[0x16];
    u8 vis_flags;
    u8 pad17[0x1C - 0x17];
} PlaybackActorSlot;
typedef struct {
    f32 time;
    u8 pad4[0x18];
    u8 cam_change;
    u8 pad1D[3];
} PlaybackEvent;
typedef struct {
    Vec3f cam_pos;
    Vec3f cam_fwd;
    Vec3f cam_up;
    f32 cam_fov;
    u16 spline_obj_id;
    u16 target_obj_id;
    u8 pad2C[4];
    F5_PTR_CELL(u16) actor_ids;
    F5_PTR_CELL(u16) prop_ids;
    u16 actor_count;
    u16 prop_count;
    F5_PTR_CELL(PlaybackEvent) events;
    u16 event_count;
    u16 pad42;
    u16 player_obj_id;
    u16 craft_obj_count;
    F5_PTR_CELL(u16) craft_obj_ids;
} PlaybackScene;
typedef struct {
    u16 obj_type;
    u8 persist;
    u8 script_flags;
    u8 pad4[0x18];
    s32 spline_count;
    s32 spline_pad;
    F5_PTR_CELL(s32) spline_knots;
    u8 pad28[0x10];
    s32 actor_id;
    s32 flags;
    u8 pad40[0xC];
    s32 model_name;
    u8 pad50[0x30];
    s32 craft_variant;
} PlaybackLevelObj;
typedef struct {
    u8 pad0[8];
    s32 render_flags;
} PlaybackModel;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(PlaybackModel) model;
} PlaybackActor;
typedef struct {
    u8 pad0[0x118];
    s32 craft_type;
} PlaybackCraft;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(PlaybackCraft) player;
} PlaybackPlayerMgr;
typedef struct {
    s32 mode;
    s32 cheat_flags;
} GameCtxCheats;
typedef struct {
    s32 count;
    F5_PTR_CELL(s32) knots;
    s32 end_knot;
} PlaybackSpline;
typedef struct {
    u8 pad0[0x3C];
    f32 t;
    s32 seg_idx;
    s32 last_seg;
} PlaybackSplineEval;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} ShipBasisVec3;
typedef struct {
    ShipBasisVec3 v;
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
    f32 m[3][3];
    u8 pad[0x1C];
} Mat3x3Pad;
typedef struct {
    u8 pad0[0x10];
    ShipBasisVec3 normal;
    u8 pad1C[0x40 - 0x1C];
} Hit64;
typedef struct {
    f32 time;
    F5_PTR_CELL(u8) script;
    u8 pad8[0x1F - 0x8];
    u8 has_script;
} StartEvent;
typedef struct {
    u8 pad0[0x2C];
    f32 duration;
    u8 pad30[0x3C - 0x30];
    F5_PTR_CELL(StartEvent) events;
    u16 event_count;
    u8 pad42[0x54 - 0x42];
    u16 key_count;
    u8 pad56[0x58 - 0x56];
} StartCutscene;
typedef struct {
    u8 pad0[0x58];
    u32 count;
    F5_PTR_CELL(StartCutscene) list;
} StartCutsceneList;
typedef struct {
    u8 pad0[4];
    u32 cheat_flags;
    u8 pad8[0x10 - 0x8];
    u8 paused;
} GameCtxFlags;
typedef struct {
    u16 btns;
    u8 pad2[2];
    u8 status;
} PadSlotRaw;
typedef struct {
    s8 cutscene_id;
    u8 pad[6];
} LevelCutsceneIds;
typedef struct {
    u8 pad0[0x14];
    u8 lives;
} MissionOutcomeLives;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) mtx_base;
} ShipModel;
typedef struct {
    ShipBasisVec3 pos;
    ShipBasisVec3 fwd;
    ShipBasisVec3 up;
    u8 pad24[0x30 - 0x24];
    F5_PTR_CELL(ShipModel) model;
    u8 pad34[0x44 - 0x34];
    ShipBasisVec3 right;
    u8 euler[0x18];
    Quat quat;
    u8 pad78[0x118 - 0x78];
    ShipBasisVec3 ground_normal;
    f32 ground_height;
    u8 pad128[0x340 - 0x128];
    f32 scale;
    u8 pad344[0x368 - 0x344];
    f32 speed;
    f32 throttle;
} ShipSub;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(ShipSub) phys;
    u8 pad70[0x98 - 0x70];
    f32 base_throttle;
    f32 base_speed;
} ShipCtx;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(ShipCtx) player;
    u8 pad1B4[0x1C0 - 0x1B4];
    s32 lives;
} ShipGlobal;
typedef struct {
    u8 pad0[0x16];
    u8 vis_flags;
    u8 pad17[0x1C - 0x17];
} EndActorSlot;
typedef struct {
    u8 pad0[2];
    u8 persist;
    u8 script_flags;
    u8 pad4[0x34];
    s32 actor_id;
    u32 flags;
} EndLevelObj;
typedef struct {
    f32 time;
    u8 pad4[0x1C];
} EndEvent;
typedef struct {
    u8 pad0[0x30];
    F5_PTR_CELL(u16) actor_ids;
    F5_PTR_CELL(u16) prop_ids;
    u16 actor_count;
    u16 prop_count;
    F5_PTR_CELL(EndEvent) events;
    u16 event_count;
} EndCutscene;
typedef struct {
    u8 pad0[0x2C];
    u16 room_idx;
    u8 pad2E[0x40 - 0x2E];
} CamRayHit;
typedef struct {
    u16 btns;
    u8 pad2[2];
    u8 status;
} CutscenePad;
typedef struct {
    f32 time;
    u8 pad4[0x20 - 4];
} UpdateEvent;
typedef struct {
    f32 time;
    f32 ease;
    f32 cut_flag;
    u8 padC[0x2C - 0xC];
} CutsceneKeyCut;
typedef struct {
    u8 pad0[0x2C];
    f32 duration;
    u8 pad30[0xC];
    F5_PTR_CELL(UpdateEvent) events;
    u16 eventCount;
    u8 pad42[0xE];
    F5_PTR_CELL(CutsceneKeyCut) keys;
    u16 keyCount;
} UpdateCutscene;
typedef struct {
    u8 pad0[0x10];
    Vec3f offset;
    s32 count;
    u8 pad20[4];
    F5_PTR_CELL(f32) arr;
} UpdateSplineObj;
typedef struct {
    s32 count;
    F5_PTR_CELL(f32) arr;
    s32 end_knot;
} UpdateSpline;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f fwd; /* 0x24 */
    Vec3f up;  /* 0x30 */
    u8 pad3C[4];
    s32 seg_idx;
    s32 last_seg;
} UpdateSplineEval;
typedef struct {
    Vec3f pos;   /* 0x00 */
    Vec3f fwd;   /* 0x0C */
    Vec3f right; /* 0x18 */
    Vec3f vel;   /* 0x24 */
    u8 pad30[0x144];
    u16 roomIdx; /* 0x174 */
} CutsceneCam;
typedef struct {
    u8 pad0[0x2C];
    f32 duration;
} TimeLeftCutscene;
typedef struct {
    f32 time;
    u8 pad4[0x1C - 4];
    f32 c3;
    f32 c2;
    f32 c1;
    f32 c0;
} CutsceneCurve;
typedef struct {
    s32 count;
    F5_PTR_CELL(f32) knots;
} PathSpline;
typedef struct {
    u8 pad0[0x24];
    PathSpline spline;
    u8 pad2C[0x30 - 0x2C];
    u8 spline_eval[0x84 - 0x30];
    f32 spline_t;
    u8 pad88[0x1AE - 0x88];
    u8 path_mode;
} PathFollower;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(PathFollower) path_data;
} PathActor;
typedef struct {
    u8 pad0[0x38];
    s32 actor_id;
    s32 flags;
} PathLevelObj;

extern u8 g_game_paused;
extern u8 g_is_indoor_sector_level;
extern u8 g_is_cutscene_active;
extern f32 g_time_scale;
extern u8 g_camera_script_active;
extern f32 g_death_cam_timer;
extern s32 g_cutscene_start_btn_latch;
extern f32 g_letterbox_cur;
extern f32 g_letterbox_target;
extern u8 g_current_level_id;
extern u8 k_level_cutscene_unlock_flags[][7];
extern u32 g_script_flags[];
extern s32 g_script_vars[];
extern s32 g_cutscene_fov_lerp_active;
extern f32 g_cutscene_fov_from;
extern f32 g_cutscene_fov_to;
extern f32 g_cutscene_fov_duration;
extern u16 g_cutscene_spline_obj_id;
extern s32 g_cutscene_cam_follow;
extern u16 g_cutscene_target_obj_id;
extern s32 g_cutscene_target_actor_id;
extern f32 g_cutscene_spline_t;
extern s32 g_cutscene_event_fired;
extern f32 g_cutscene_event_time;
extern u8 g_cutscene_script_lock;
extern u32 g_map_obj_count;
extern s32 g_entity_type_lists[];
extern GameCtxCheats g_game_ctx;
extern F5_PTR_CELL(PlaybackCraft) g_player_ship;
extern s32 k_player_craft_model_names[];
extern s32 k_player_craft_rcar_model[];
extern s32 g_cutscene_playing;
extern s32 g_cutscene_skippable;
extern f32 g_frame_dt;
extern u32 g_pause_request_flags;
extern s32 g_camera_mode;
extern MissionOutcomeLives g_mission_outcome;
extern u8 g_level_started;
extern f32 g_cutscene_time;
extern f32 g_cutscene_time_left;
extern f32 g_cutscene_saved_frame_dt;
extern s32 g_cutscene_spawn_override;
extern s32 g_cutscene_start_delay;
extern f32 g_cutscene_skip_fade;
extern s32 g_cutscene_exits_level;
extern s32 g_cutscene_exit_arg;
extern s32 g_cutscene_view_height;
extern s32 g_cutscene_ending;
extern s32 g_cutscene_event_idx;
extern f32 g_cutscene_next_event_time;
extern s32 g_cutscene_key_idx;
extern s32 g_cutscene_key_next;
extern s32 g_cam_free_mode_flag;
extern f32 g_cutscene_fov_time;
extern u8 g_pending_cutscene_id;
extern f32 g_pending_cutscene_delay;

extern void camera_enter_death_view(s32, s32, s32, F5_RET_ABI(void *, s32));
extern F5_RET_ABI(u16, s32) screen_get_height(void);
extern void canvas_scale_word_store(u32);
extern void save_unlock_flag_set(s32);
extern s32 save_unlock_flag_get(s32);
extern s32 ai_difficulty_to_index(s32);
extern void script_eval_rules(u8 *, s32, s32, s32);
extern void camera_set_target_actor(s32, s32, s32);
extern void sound_listener_snap_to_camera(void);
extern void actor_destroy(s32);
extern s32 actor_list_iter_begin(s32, s32 *);
extern s32 actor_list_iter_next(s32 *);
extern void camera_slot_set_pos(s32, s32, Vec3f *);
extern void camera_slot_set_fwd(s32, s32, Vec3f *);
extern void camera_slot_set_up(s32, s32, Vec3f *);
extern void camera_enter_cutscene_mode(s32);
extern void quat_to_matrix_convert(Quat *, Mat3x3Pad *);
extern f32 vec3_normalize(ShipBasisVec3 *);
extern void vec3_cross(ShipBasisVec3 *, ShipBasisVec3 *, ShipBasisVec3 *);
extern void level_request_exit(s32);
extern s32 level_is_exiting(void);
extern void speech_fade_out_and_lock(void);
extern void speech_unlock(void);
extern void pose_to_mtx34_scaled(void *, ShipSub *, f32);
extern f32 craft_sample_ground_surface(ShipSub *, Hit64 *);
extern void mtx33_to_euler_deg(Mat3x3Pad *, void *);
extern void player_craft_reset_state(ShipGlobal *, s32);
extern void player_craft_suspend(ShipGlobal *, s32);
extern void hud_craft_actor_message(void);
extern void craft_contrail_reset(u8);
extern void hud_target_craft_state(s32, s32);
extern void hud_target_visibility(void);
extern void player_craft_resume(void *, s32);
extern void camera_exit_cutscene_mode(s32);
extern void sndVolume(s32, s32, s32);
extern s32 sector_coll_raycast(u16, Vec3f *, Vec3f *, CamRayHit *, s32);
extern void spline_eval_bspline(PathSpline *, void *, f32);
void cutscene_letterbox_set_target(f32 target);

typedef union LevelCutsceneIdTable {
    s8 rows[1][7];
    LevelCutsceneIds entries[1];
} LevelCutsceneIdTable;

extern LevelCutsceneIdTable k_level_cutscene_ids;

extern void *actor_get_entry(s32);
extern u8 g_pad_slots[];
extern u32 g_mission_flags;
extern F5_PTR_CELL(void) g_cutscene_spline_obj;
extern F5_PTR_CELL(void) g_cutscene_next_spline_obj;
extern u32 level_obj_get_by_index(u16);
extern u32 g_cutscene_spline_eval[];
extern void spline_eval_catmull_rom(void *, void *, f32);
extern F5_PTR_CELL(void) g_cutscene_target_obj;
extern u8 g_cutscene_spline[];
extern void camera_slot_set_look_offset(s32, s32, void *);
extern s32 level_obj_check_spawn_cond(void *);
extern s32 level_obj_spawn_immediate(void *);
extern F5_PTR_CELL(void) g_actor_entries;
extern F5_PTR_CELL(void) g_level_data;
extern F5_PTR_CELL(void) g_cutscene_cur;
extern u8 g_player_craft_mgr[];
extern void camera_slot_set_fov(s32, s32, f32);
extern void camera_update_sector(void *);
extern u8 g_camera_slots[];
extern u32 g_cutscene_actor_whitelist_count;

static __inline__ u32 get_btns(BfPadSlotRec *p) {
    return p->btns;
}

void cutscene_start_death_cam(DeathCamArg *death_arg) {

    f32 view_height;
    u32 letterbox_half;
    s32 btn_a_held;

    if ((g_camera_script_active == 0) && (g_is_cutscene_active == 0) && !(g_mission_flags & (MISSION_FLAG_FAILED | MISSION_FLAG_HANGAR_ACTIVE))) {
        actor_get_entry(death_arg->actor_id);
        g_camera_script_active = 1;
        camera_enter_death_view(0, death_arg->actor_id, 0, 0);
        g_death_cam_timer = 4.0f;
        view_height = (f32)((screen_get_height() * CUTSCENE_LETTERBOX_HEIGHT_NUM) / 224);
        letterbox_half = (u32)(((f32)screen_get_height() - view_height) * 0.5f);
        cutscene_letterbox_set_target((f32)letterbox_half);
        g_mission_flags |= MISSION_FLAG_HUD_HIDDEN;
        if (g_is_indoor_sector_level != 0) {
            g_time_scale = 0.5f;
        } else {
            g_time_scale = 0.3f;
        }
        {
            BfPadSlotRec *pad = ((BfPadSlotRec *)g_pad_slots);
            if ((g_game_paused != 0) || (pad->status != 1)) {
                btn_a_held = 0;
            } else {
                btn_a_held = get_btns(pad) & A_BUTTON;
            }
            if (btn_a_held != 0) {
                g_cutscene_start_btn_latch = 1;
            } else {
                g_cutscene_start_btn_latch = 0;
            }
        }
    }
}

void cutscene_letterbox_update(f32 dt) {
    f32 diff;
    f32 step;

    if (g_letterbox_cur != g_letterbox_target) {
        step = dt * 80.0f;
        diff = fabsf(g_letterbox_cur - g_letterbox_target);
        if (diff < step) {
            step = diff;
        }
        if (g_letterbox_cur < g_letterbox_target) {
            g_letterbox_cur += step;
        } else {
            g_letterbox_cur -= step;
        }
        canvas_scale_word_store((u32)g_letterbox_cur);
    }
}

s32 cutscene_seen_check_and_mark(s32 cutscene_id, s32 mark_seen) {

    u32 i;

    if (g_mission_flags & MISSION_FLAG_BONUS_MODE) {
        return 0;
    }
    if (g_current_level_id == LEVEL_ATTRACT_THEED) {
        if (mark_seen == 0) {
            if (save_unlock_flag_get(CUTSCENE_SAVE_FLAG_THEED) != 0) {
                return 1;
            }
        } else {
            save_unlock_flag_set(CUTSCENE_SAVE_FLAG_THEED);
        }
        return 0;
    }
    if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
        return 1;
    }
    if (g_current_level_id == LEVEL_SPECIAL_DARK) {
        if (mark_seen == 0) {
            if (save_unlock_flag_get(0) != 0) {
                return 1;
            }
        } else {
            save_unlock_flag_set(0);
        }
        return 0;
    }
    for (i = 0; i < 7; i++) {
        if (k_level_cutscene_ids.rows[g_current_level_id - 1][i] == -1) {
            return 1;
        }
        if (cutscene_id == k_level_cutscene_ids.rows[g_current_level_id - 1][i]) {
            if (mark_seen == 0 && save_unlock_flag_get(k_level_cutscene_unlock_flags[g_current_level_id - 1][i]) != 0) {
                return 1;
            }
            save_unlock_flag_set(k_level_cutscene_unlock_flags[g_current_level_id - 1][i]);
            return 0;
        }
    }
    return 1;
}

static inline s32 get_flag_id(s32 ref_word) {
    if (ref_word != 0 && (ref_word & SCRIPT_REF_LOW16_MASK) != INVALID_IDX_U16) {
        if ((ref_word >> 16) == 2) {
            return ref_word & SCRIPT_REF_ID_MASK;
        }
        return (ref_word & SCRIPT_REF_ID_MASK) + SCRIPT_FLAG_EXT_OFFSET;
    }
    return 0;
}

static inline s32 check_flag(s32 id) {
    if (id >= 1 && id < SCRIPT_FLAG_EXT_OFFSET) {
        return (g_script_flags[(id >> 5) & SCRIPT_FLAG_WORD_MASK] & (1 << (id & SCRIPT_FLAG_BIT_MASK))) != 0;
    }
    return ai_difficulty_to_index(id - SCRIPT_FLAG_EXT_OFFSET);
}

static inline s32 get_var_id(s32 ref_word) {
    s32 is_var = (ref_word != 0 && (ref_word & SCRIPT_REF_LOW16_MASK) != INVALID_IDX_U16 && (ref_word >> 16) == 3);
    if (is_var) {
        return ref_word & SCRIPT_REF_ID_MASK;
    }
    return 0;
}

static inline s32 get_var_val(s32 id) {
    return g_script_vars[id & SCRIPT_REF_ID_MASK];
}

s32 cutscene_pick_next_spline(void) {

    s32 ok = 0;
    s32 i;
    s32 v;
    CutsceneSplineCond *c = ((CutsceneSplineNode *)F5_PTR_GET(g_cutscene_spline_obj, void))->conds;

    for (i = 0; i < 4; i++, c++) {
        s32 valid = (c->next_obj_ref != 0 && (c->next_obj_ref & SCRIPT_REF_LOW16_MASK) != INVALID_IDX_U16);
        if (valid) {
            v = get_flag_id(c->flag_ref);
            if (v != 0) {
                if (!check_flag(v)) {
                    continue;
                }
                ok = 1;
            }
            v = get_var_id(c->var_ref);
            if (v != 0) {
                v = get_var_val(v);
                switch (c->cmp_op) {
                case CUTSCENE_CMP_GE:
                    ok = v >= c->cmp_val;
                    break;
                case CUTSCENE_CMP_GT:
                    ok = v > c->cmp_val;
                    break;
                case CUTSCENE_CMP_EQ:
                    ok = v == c->cmp_val;
                    break;
                case CUTSCENE_CMP_LT:
                    ok = v < c->cmp_val;
                    break;
                case CUTSCENE_CMP_LE:
                    ok = v <= c->cmp_val;
                    break;
                }
                if (!ok) {
                    continue;
                }
            }
            if (ok) {
                F5_PTR_SET(g_cutscene_next_spline_obj, void, (void *)(level_obj_get_by_index((u16)c->next_obj_ref)));
                if (((void *)F5_PTR_GET(g_cutscene_next_spline_obj, void)) != NULL) {
                    return 1;
                }
                ok = 0;
            }
        }
    }
    F5_PTR_SET(g_cutscene_next_spline_obj, void, (void *)(((CutsceneSplineNode *)F5_PTR_GET(g_cutscene_spline_obj, void))));
    return 1;
}

static __inline__ void helper_set_time(CutsceneSplineA *s, f32 t) {
    g_cutscene_spline_t = ((f32 *)F5_PTR_GET(s->knots, s32))[s->count - 3] * t;
}

static __inline__ void helper_init_state(CutsceneSplineA *s, CutsceneLevelObjA *obj) {

    ((CutsceneSplineEvalA *)g_cutscene_spline_eval)->t = 0.0f;
    s->count = obj->spline_count;
    F5_PTR_SET(s->knots, s32, F5_PTR_GET(obj->spline_knots, s32));
    s->end_knot = F5_PTR_GET(obj->spline_knots, s32)[obj->spline_count - 2];
    helper_set_time(s, ((CutsceneSplineEvalA *)g_cutscene_spline_eval)->t);
}

void cutscene_exec_event(CutsceneEventA *event, s32 allow_negative_time) {

    u16 id;

    if (allow_negative_time == 0 && event->time < 0.0f) {
        return;
    }
    if (event->fov_change != 0) {
        g_cutscene_fov_lerp_active = 1;
        g_cutscene_fov_from = event->fov_from;
        g_cutscene_fov_to = event->fov_to;
        g_cutscene_fov_duration = event->fov_duration;
    }
    if (event->has_script != 0) {
        *F5_PTR_GET(event->script, u8) = 1;
        script_eval_rules(F5_PTR_GET(event->script, u8), 0, 0, 0);
    }
    if (event->cam_change != 0) {
        helper_set_time(((CutsceneSplineA *)g_cutscene_spline), event->spline_t);
        id = event->spline_obj_id;
        g_cutscene_spline_obj_id = id;
        if (id != 0) {
            CutsceneLevelObjA *obj = level_obj_get_by_index(id);
            helper_init_state(((CutsceneSplineA *)g_cutscene_spline), obj);
            F5_PTR_SET(g_cutscene_spline_obj, void, (void *)(obj));
            ((CutsceneSplineEvalA *)g_cutscene_spline_eval)->seg_idx = 0;
            ((CutsceneSplineEvalA *)g_cutscene_spline_eval)->last_seg = -1;
            spline_eval_catmull_rom(((CutsceneSplineA *)g_cutscene_spline), ((CutsceneSplineEvalA *)g_cutscene_spline_eval), g_cutscene_spline_t);
        } else {
            F5_PTR_SET(g_cutscene_spline_obj, void, (void *)(NULL));
        }
        id = event->target_obj_id;
        g_cutscene_target_obj_id = id;
        if (id != 0) {
            CutsceneLevelObjA *obj = level_obj_get_by_index(id);
            F5_PTR_SET(g_cutscene_target_obj, void, (void *)(obj));
            g_cutscene_target_actor_id = obj->actor_id;
        } else {
            F5_PTR_SET(g_cutscene_target_obj, void, (void *)(NULL));
            g_cutscene_target_actor_id = INVALID_IDX_U16;
        }
        camera_set_target_actor(0, 0, g_cutscene_target_actor_id);
        g_cutscene_event_fired = 1;
        g_cutscene_event_time = event->time;
        if (g_is_indoor_sector_level != 0) {
            g_time_scale = 1.0f;
        } else {
            g_time_scale = 0.3f;
        }
        sound_listener_snap_to_camera();
    }
    if (event->cam_free != 0) {
        g_cutscene_cam_follow = 0;
    } else {
        g_cutscene_cam_follow = 1;
    }
}

static inline void send_pos(Vec3f *src) {

    VecSlot offset_slot;
    offset_slot.v = *src;
    camera_slot_set_look_offset(0, 0, &offset_slot);
}

static inline f32 eval_cubic(CutsceneKey *k, f32 time) {
    f32 t = time - k->time;
    f32 v = (t * (t * (t * k->c3 + k->c2) + k->c1)) + k->c0;
    if (v < 0.0f) {
        v = 0.0f;
    } else if (v > 1.0f) {
        v = 1.0f;
    }
    return v;
}

void cutscene_eval_look_key(CutsceneKey *key_a, CutsceneKey *key_b, f32 lerp_t, f32 cur_time) {

    f32 dt;

    if (key_b == NULL) {
        dt = eval_cubic(key_a, cur_time);
        g_cutscene_spline_t = F5_PTR_GET(((CutsceneSplineRaw *)g_cutscene_spline)->ptr, f32)[((CutsceneSplineRaw *)g_cutscene_spline)->idx - 3] * dt;
        send_pos(&key_a->look_offset);
        return;
    } else {
        VecSlot offset_a;
        VecSlot offset_b;
        VecSlot offset_delta;
        VecSlot out_offset;

        dt = eval_cubic(key_a, cur_time);
        g_cutscene_spline_t = F5_PTR_GET(((CutsceneSplineRaw *)g_cutscene_spline)->ptr, f32)[((CutsceneSplineRaw *)g_cutscene_spline)->idx - 3] * dt;
        if (key_a->look_mode >= 0.0f && key_b->look_mode >= 0.0f && key_a != NULL) {
            dt = 1.0f;
        }
        offset_a.v = key_a->look_offset;
        offset_b.v = key_b->look_offset;
        offset_delta.v = offset_b.v;
        offset_delta.v.x = (offset_delta.v.x - offset_a.v.x) * lerp_t;
        offset_delta.v.y = (offset_delta.v.y - offset_a.v.y) * lerp_t;
        offset_delta.v.z = (offset_delta.v.z - offset_a.v.z) * lerp_t;
        offset_a.v.x += offset_delta.v.x;
        offset_a.v.y += offset_delta.v.y;
        offset_a.v.z += offset_delta.v.z;
        out_offset.v = offset_a.v;
        camera_slot_set_look_offset(0, 0, &out_offset);
    }
}

void level_obj_set_visible(u16 obj_idx, u8 visible) {

    VisLevelObj *obj;
    s32 flags;
    VisActorSlot *slot;
    u32 idx;

    obj = level_obj_get_by_index(obj_idx);
    if ((obj != NULL) && ((flags = obj->flags, (flags & LEVEL_OBJ_FLAG_DISABLED) == 0))) {
        if (flags & LEVEL_OBJ_FLAG_STATIC_PROP) {
            idx = obj->actor_id & LEVEL_OBJ_STATIC_ID_MASK;
            slot = &((VisActorSlot *)F5_PTR_GET(g_actor_entries, void))[idx];
            if (visible == 0) {
                slot->vis_flags &= ACTOR_VIS_CLEAR_ACTIVE_MASK;
            } else {
                if (slot->vis_flags & ACTOR_VIS_SAVED_BIT0) {
                    slot->vis_flags |= ACTOR_VIS_ACTIVE_BIT0;
                }
                slot->vis_flags |= ACTOR_VIS_ACTIVE_BIT1;
                if (slot->vis_flags & ACTOR_VIS_SAVED_BIT2) {
                    slot->vis_flags |= ACTOR_VIS_ACTIVE_BIT2;
                }
            }
        } else {
            s32 prev_actor_id = obj->actor_id;
            if (prev_actor_id == INVALID_IDX_U16) {
                if (visible == 0) {
                    obj->flags = flags | LEVEL_OBJ_FLAG_HIDDEN;
                } else {
                    obj->flags = flags & ~LEVEL_OBJ_FLAG_HIDDEN;
                    if (level_obj_check_spawn_cond(obj) != 0) {
                        level_obj_spawn_immediate(obj);
                        if (obj->actor_id != prev_actor_id) {
                            VisActor *tgt = actor_get_entry(obj->actor_id);
                            if (obj->script_flags < 0) {
                                if (F5_PTR_GET(tgt->model, VisActorModel) != NULL) {
                                    F5_PTR_GET(tgt->model, VisActorModel)->render_flags &= ~MODEL_RENDER_FLAG_CULL;
                                }
                            }
                        }
                    }
                }
            } else {
                VisActor *tgt = actor_get_entry(prev_actor_id);
                if (visible == 0) {
#ifdef PC_PORT
                    /* PC_PORT: If the actor was already destroyed while obj->actor_id still holds
                     * its stale handle, actor_get_entry() returns NULL. N64 hardware silently
                     * ignores/writes low RAM at VA 0x00000000 without an MMU fault, whereas x86-64
                     * SIGSEGVs on NULL dereference. Guard tgt != NULL before mutating actor_flags. */
                    if (tgt != NULL) {
                        tgt->actor_flags |= ACTOR_FLAG_HIDDEN;
                    }
#else
                    tgt->actor_flags |= ACTOR_FLAG_HIDDEN;
#endif
                    obj->flags |= LEVEL_OBJ_FLAG_HIDDEN;
                } else {
#ifdef PC_PORT
                    /* PC_PORT: Same stale-handle NULL guard as above when unhiding a destroyed actor. */
                    if (tgt != NULL) {
                        tgt->actor_flags &= ACTOR_FLAG_CLEAR_HIDDEN;
                    }
#else
                    tgt->actor_flags &= ACTOR_FLAG_CLEAR_HIDDEN;
#endif
                    obj->flags &= ~LEVEL_OBJ_FLAG_HIDDEN;
                }
            }
        }
    }
}

s32 cutscene_data_relocate(void) {

    u32 i;
    u32 j;
    u32 k;

    if (((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscene_count == 0) {
        return 0;
    }
    g_cutscene_script_lock = 0;
    F5_PTR_SET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec, (CutsceneRec *)((u8 *)F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec) + (u32)((LevelDataHdr *)F5_PTR_GET(g_level_data, void))));

    for (i = 0; i < ((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscene_count; i++) {
        u32 base = (u32)F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec);
        F5_PTR_SET(F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].actor_ids, u16, (u16 *)((u8 *)F5_PTR_GET(F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].actor_ids, u16) + base));
        F5_PTR_SET(F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].events, CutsceneEventRec, (CutsceneEventRec *)((u8 *)F5_PTR_GET(F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].events, CutsceneEventRec) + base));
        F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].prop_ids = F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].prop_ids + base;
        F5_PTR_SET(F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].keys, CutsceneKeyRec, (CutsceneKeyRec *)((u8 *)F5_PTR_GET(F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].keys, CutsceneKeyRec) + base));
        F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].craft_obj_ids = F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].craft_obj_ids + base;

        if (g_is_indoor_sector_level == 0) {
            F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].cam_pos.x *= 10.0f;
            F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].cam_pos.y *= 10.0f;
            F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].cam_pos.z *= 10.0f;
        }

        for (j = 0; j < F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].event_count; j++) {
            if (F5_PTR_GET(F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].events, CutsceneEventRec)[j].has_script != 0) {
                F5_PTR_GET(F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].events, CutsceneEventRec)[j].script += (u32)F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec);
            }
        }

        {
            LevelDataHdr *t = ((LevelDataHdr *)F5_PTR_GET(g_level_data, void));
            u32 j2 = 0;
            if (F5_PTR_GET(t->cutscenes, CutsceneRec)[i].key_count != 0) {
                LevelDataHdr *p;
                do {
                    do {
                        u8 flag = g_is_indoor_sector_level;
                        CutsceneRecVec3 *v;
                        p = (LevelDataHdr *)((u32)t | (((u32)t << 1) & 1U));
                        v = &F5_PTR_GET(F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].keys, CutsceneKeyRec)[j2].look_offset;
                        if (flag == 0) {
                            v->x *= 10.0f;
                            v->y *= 10.0f;
                            v->z *= 10.0f;
                        }
                        j2++;
                    } while (j2 < F5_PTR_GET(p->cutscenes, CutsceneRec)[i].key_count);
                } while (0);
            }
        }

        for (j = 0; j < F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].actor_count; j++) {
            u16 idx = F5_PTR_GET(F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].actor_ids, u16)[j];
            if (idx != 0) {
                F5_PTR_IDX_LOAD(F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->obj_records, u8 *), idx - 1, u8)[3] = LEVEL_OBJ_SCRIPT_CUTSCENE;
            }
        }

        for (j = 0; j < F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].key_count; j++) {
            CutsceneKeyRec *s50 = &F5_PTR_GET(F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].keys, CutsceneKeyRec)[j];
            s50->cut_flag = 0.0f;
            for (k = 0; k < F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].event_count; k++) {
                CutsceneEventRec *s3c = &F5_PTR_GET(F5_PTR_GET(((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscenes, CutsceneRec)[i].events, CutsceneEventRec)[k];
                if (s50->time == s3c->time && s3c->cam_change != 0) {
                    s50->cut_flag = -1.0f;
                    break;
                }
                if (s50->time < s3c->time) {
                    break;
                }
            }
        }
    }

    {
        u32 p0 = i ^ 3U;
        if ((p0 << 1) & 1U) {
            u32 x = p0 + 1U;
            x = (x ^ 2U) + 3U;
            x = (x ^ 4U) + 5U;
            x = (x ^ 6U) + 7U;
            x = (x ^ 8U) + 9U;
            x = (x ^ 10U) + 11U;
            x = (x ^ 12U) + 13U;
            *(s32 *)p0 = (s32)(x + j);
        }
    }
    return 1;
}

void cutscene_despawn_actors(void) {

    if (g_is_cutscene_active != 0 && F5_PTR_GET(g_cutscene_cur, void) != NULL) {
        u32 i;
        DespawnActorSlot *p = ((DespawnActorSlot *)F5_PTR_GET(g_actor_entries, void));

        for (i = 0; i < g_map_obj_count; i++, p++) {
            p->vis_flags &= ACTOR_VIS_CLEAR_SAVED_MASK;
            if (p->vis_flags & ACTOR_VIS_ACTIVE_BIT0) {
                p->vis_flags |= ACTOR_VIS_SAVED_BIT0;
            }
            if (p->vis_flags & ACTOR_VIS_ACTIVE_BIT1) {
                p->vis_flags |= ACTOR_VIS_SAVED_BIT1;
            }
            if (p->vis_flags & ACTOR_VIS_ACTIVE_BIT2) {
                p->vis_flags |= ACTOR_VIS_SAVED_BIT2;
            }
            p->vis_flags &= ACTOR_VIS_CLEAR_ACTIVE_MASK;
        }
        for (i = 0; i < ((LevelObjList *)F5_PTR_GET(g_level_data, void))->count; i++) {
            DespawnLevelObj *item = F5_PTR_IDX_LOAD(F5_PTR_GET(((LevelObjList *)F5_PTR_GET(g_level_data, void))->items, DespawnLevelObj *), i, DespawnLevelObj);
            if (item->actor_id != INVALID_IDX_U16 && item->actor_id != ((DespawnPlayerMgr *)g_player_craft_mgr)->player_actor_id && !(item->flags & LEVEL_OBJ_FLAG_STATIC_PROP)) {
                if (actor_get_entry(item->actor_id) != NULL) {
                    actor_destroy(F5_PTR_IDX_LOAD(F5_PTR_GET(((LevelObjList *)F5_PTR_GET(g_level_data, void))->items, DespawnLevelObj *), i, DespawnLevelObj)->actor_id);
                }
                F5_PTR_IDX_LOAD(F5_PTR_GET(((LevelObjList *)F5_PTR_GET(g_level_data, void))->items, DespawnLevelObj *), i, DespawnLevelObj)->actor_id = INVALID_IDX_U16;
            }
        }
        {
            s32 types[3] = { 11, 12, INVALID_IDX_U16 };
            s32 next_index;
            s32 id = INVALID_IDX_U16;

            for (i = 0; types[i] != INVALID_IDX_U16; i++) {
                id = actor_list_iter_begin(g_entity_type_lists[types[i]], &next_index);
                while (id != INVALID_IDX_U16) {
                    actor_destroy(((DespawnActor *)actor_get_entry(id))->id);
                    id = actor_list_iter_next(&next_index);
                }
            }
        }
    }
}

static inline void spawn_obj(PlaybackLevelObj *obj) {

    s32 prev = obj->actor_id;
    if (prev == INVALID_IDX_U16 && !(obj->flags & LEVEL_OBJ_FLAG_STATIC_PROP) && level_obj_check_spawn_cond(obj) != 0) {
        level_obj_spawn_immediate(obj);
        if (obj->actor_id != prev) {
            PlaybackActor *ent = ((PlaybackActor *)actor_get_entry(obj->actor_id));
            if ((s8) obj->script_flags < 0 && F5_PTR_GET(ent->model, PlaybackModel) != NULL) {
                F5_PTR_GET(ent->model, PlaybackModel)->render_flags &= ~MODEL_RENDER_FLAG_CULL;
            }
        }
    }
}

static inline void cutscene_cam_set_look_offset(Vec3f v) {

    camera_slot_set_look_offset(0, 0, &v);
}

void cutscene_begin_playback(void) {

    u32 i;
    s32 has_active;
    u16 spline_obj_id;
    u16 target_obj_id;

    if (g_is_cutscene_active == 0 || F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene) == NULL) {
        return;
    }

    for (i = 0; i < F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->actor_count; i++) {
        u16 id = F5_PTR_GET(F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->actor_ids, u16)[i];
        if (id != 0) {
            PlaybackLevelObj *obj = level_obj_get_by_index(id);
            obj->script_flags |= LEVEL_OBJ_SCRIPT_PLAYING;
            if (obj->flags & LEVEL_OBJ_FLAG_STATIC_PROP) {
                s32 idx = obj->actor_id & LEVEL_OBJ_STATIC_ID_MASK;
                PlaybackActorSlot *it = &F5_PTR_LOAD(&g_actor_entries, PlaybackActorSlot)[idx];
                if (it->vis_flags & ACTOR_VIS_SAVED_BIT0) {
                    it->vis_flags |= ACTOR_VIS_ACTIVE_BIT0;
                }
                it->vis_flags |= ACTOR_VIS_ACTIVE_BIT1;
                if (it->vis_flags & ACTOR_VIS_SAVED_BIT2) {
                    it->vis_flags |= ACTOR_VIS_ACTIVE_BIT2;
                }
            }
        }
    }

    for (i = 0; i < F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->prop_count; i++) {
        u16 id = F5_PTR_GET(F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->prop_ids, u16)[i];
        if (id != 0) {
            PlaybackLevelObj *obj = level_obj_get_by_index(id);
            if (obj->flags & LEVEL_OBJ_FLAG_STATIC_PROP) {
                s32 idx = obj->actor_id & LEVEL_OBJ_STATIC_ID_MASK;
                PlaybackActorSlot *it = &F5_PTR_LOAD(&g_actor_entries, PlaybackActorSlot)[idx];
                if (it->vis_flags & ACTOR_VIS_SAVED_BIT0) {
                    it->vis_flags |= ACTOR_VIS_ACTIVE_BIT0;
                }
                it->vis_flags |= ACTOR_VIS_ACTIVE_BIT1;
                if (it->vis_flags & ACTOR_VIS_SAVED_BIT2) {
                    it->vis_flags |= ACTOR_VIS_ACTIVE_BIT2;
                }
            }
        }
    }

    if (F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->player_obj_id != 0) {
        PlaybackLevelObj *obj = level_obj_get_by_index(F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->player_obj_id);
        if (obj->obj_type == LEVEL_OBJ_AI_CRAFT) {
            obj->craft_variant = F5_PTR_GET(g_player_ship, PlaybackCraft)->craft_type - 1;
        } else {
            s32 idx = F5_PTR_GET(g_player_ship, PlaybackCraft)->craft_type;
            s32 model_name;
            if ((g_game_ctx.cheat_flags & GAME_OPT_CHEAT_SECRET_CAR) && idx == CRAFT_GIAN_SPEEDER) {
                model_name = (g_current_level_id == LEVEL_HUTTS_RETREAT) ? k_player_craft_rcar_model[1] : k_player_craft_rcar_model[0];
            } else {
                model_name = k_player_craft_model_names[idx];
            }
            obj->model_name = model_name;
        }
    }

    for (i = 0; i < F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->craft_obj_count; i++) {
        PlaybackLevelObj *obj = level_obj_get_by_index(F5_PTR_GET(F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->craft_obj_ids, u16)[i]);
#ifdef PC_PORT
        /* PC_PORT: Skip NULL/0 slots in craft_obj_ids[] (N64 ignores VA 0). */
        if (obj == NULL) {
            continue;
        }
#endif
        if (obj->obj_type == LEVEL_OBJ_AI_CRAFT) {
            if (g_current_level_id == LEVEL_NABOO_BAYOU && F5_PTR_GET(((PlaybackPlayerMgr *)((DespawnPlayerMgr *)g_player_craft_mgr))->player, PlaybackCraft)->craft_type == CRAFT_SWAMP_SPEEDER) {
                obj->craft_variant = 5;
            } else {
                obj->craft_variant = F5_PTR_GET(((PlaybackPlayerMgr *)((DespawnPlayerMgr *)g_player_craft_mgr))->player, PlaybackCraft)->craft_type - 1;
            }
        } else {
            s32 model_name;
            if (g_current_level_id == LEVEL_NABOO_BAYOU && F5_PTR_GET(((PlaybackPlayerMgr *)((DespawnPlayerMgr *)g_player_craft_mgr))->player, PlaybackCraft)->craft_type == CRAFT_SWAMP_SPEEDER) {
                model_name = k_player_craft_model_names[6];
            } else {
                s32 idx = F5_PTR_GET(((PlaybackPlayerMgr *)((DespawnPlayerMgr *)g_player_craft_mgr))->player, PlaybackCraft)->craft_type;
                if ((g_game_ctx.cheat_flags & GAME_OPT_CHEAT_SECRET_CAR) && idx == CRAFT_GIAN_SPEEDER) {
                    model_name = (g_current_level_id == LEVEL_HUTTS_RETREAT) ? k_player_craft_rcar_model[1] : k_player_craft_rcar_model[0];
                } else {
                    model_name = k_player_craft_model_names[idx];
                }
            }
            obj->model_name = model_name;
        }
    }

    has_active = 0;
    for (i = 0; i < F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->event_count; i++) {
        if (i != 0 && F5_PTR_GET(F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->events, PlaybackEvent)[i].time > 0.0f && F5_PTR_GET(F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->events, PlaybackEvent)[i].cam_change != 0) {
            has_active = 1;
        }
    }

    if (has_active == 0) {
        for (i = 0; i < F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->actor_count; i++) {
            PlaybackLevelObj *obj = level_obj_get_by_index(F5_PTR_GET(F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->actor_ids, u16)[i]);
#ifdef PC_PORT
            /* PC_PORT: Cutscene actor_ids[]/prop_ids[] can hold 0 slots (guarded in other loops). */
            if (obj != NULL) {
                spawn_obj(obj);
            }
#else
            spawn_obj(obj);
#endif
        }
        for (i = 0; i < F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->prop_count; i++) {
            PlaybackLevelObj *obj = level_obj_get_by_index(F5_PTR_GET(F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->prop_ids, u16)[i]);
#ifdef PC_PORT
            if (obj != NULL && !(obj->flags & LEVEL_OBJ_FLAG_DISABLED)) {
#else
            if (!(obj->flags & LEVEL_OBJ_FLAG_DISABLED)) {
#endif
                spawn_obj(obj);
            }
        }
    }

    camera_enter_cutscene_mode(0);
    camera_slot_set_pos(0, 0, &F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->cam_pos);
    camera_slot_set_fwd(0, 0, &F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->cam_fwd);
    camera_slot_set_up(0, 0, &F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->cam_up);
    camera_slot_set_fov(0, 0, F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->cam_fov);
    {
        Vec3f64 zero_offset;
        Vec3f *p = &zero_offset.v;
        p->x = 0.0f;
        p->y = 0.0f;
        p->z = 0.0f;
        cutscene_cam_set_look_offset(*p);
    }

    spline_obj_id = F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->spline_obj_id;
    g_cutscene_spline_obj_id = spline_obj_id;
    if (spline_obj_id != 0) {
        PlaybackLevelObj *obj = level_obj_get_by_index(spline_obj_id);
        f32 t;
        f32 spline_t;
        F5_PTR_SET(g_cutscene_spline_obj, void, (void *)(obj));
        ((PlaybackSplineEval *)g_cutscene_spline_eval)->t = 0.0f;
        spline_t = ((PlaybackSplineEval *)g_cutscene_spline_eval)->t;
        ((PlaybackSpline *)g_cutscene_spline)->count = obj->spline_count;
        F5_PTR_SET(((PlaybackSpline *)g_cutscene_spline)->knots, s32, F5_PTR_GET(obj->spline_knots, s32));
        ((PlaybackSpline *)g_cutscene_spline)->end_knot = F5_PTR_GET(obj->spline_knots, s32)[obj->spline_count - 2];
        t = ((f32 *)F5_PTR_GET(((PlaybackSpline *)g_cutscene_spline)->knots, s32))[((PlaybackSpline *)g_cutscene_spline)->count - 3] * spline_t;
        ((PlaybackSplineEval *)g_cutscene_spline_eval)->seg_idx = 0;
        ((PlaybackSplineEval *)g_cutscene_spline_eval)->last_seg = -1;
        g_cutscene_spline_t = t;
        spline_eval_catmull_rom(((PlaybackSpline *)g_cutscene_spline), ((PlaybackSplineEval *)g_cutscene_spline_eval), t);
    } else {
        F5_PTR_SET(g_cutscene_spline_obj, void, (void *)(NULL));
    }

    if (F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->target_obj_id != 0) {
        PlaybackLevelObj *obj = level_obj_get_by_index(F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->target_obj_id);
        spawn_obj(obj);
    }

    target_obj_id = F5_PTR_LOAD(&g_cutscene_cur, PlaybackScene)->target_obj_id;
    g_cutscene_target_obj_id = target_obj_id;
    if (target_obj_id != 0) {
        PlaybackLevelObj *obj = level_obj_get_by_index(target_obj_id);
        F5_PTR_SET(g_cutscene_target_obj, void, (void *)(obj));
        g_cutscene_target_actor_id = obj->actor_id;
    } else {
        F5_PTR_SET(g_cutscene_target_obj, void, (void *)(NULL));
        g_cutscene_target_actor_id = INVALID_IDX_U16;
    }

    camera_set_target_actor(0, 0, g_cutscene_target_actor_id);
    camera_update_sector(((s32 *)g_camera_slots));
    g_cutscene_skippable = cutscene_seen_check_and_mark(g_is_cutscene_active, 0);
    g_cutscene_playing = 1;
}

static __inline__ s32 check_script(u8 *p) {
    u8 *cur;
    s32 n;
    s32 n2;

    while (p[1] != 0 || p[2] != 0) {
        n = p[1];
        n2 = p[2];
        cur = p + 4;
        while (n > 0) {
            cur += cur[1] * 4;
            n--;
        }
        n = n2;
        while (n > 0) {
            if (cur[0] == SCRIPT_ACT_LEVEL_EXIT) {
                g_cutscene_exit_arg = (cur[3] == 0);
                return 1;
            }
            cur += cur[1] * 4;
            n--;
        }
        p = p + p[3] * 4 + 4;
    }
    return 0;
}

static __inline__ s32 cutscene_pad_a_pressed(PadSlotRaw *p) {
    u32 flags;
    if (((GameCtxFlags *)&g_game_ctx)->paused != 0 || p->status != 1) {
        return 0;
    }
    flags = p->btns;
    return flags & A_BUTTON;
}

static __inline__ void apply_quat(ShipSub *sub, Quat *q) {
    Mat3x3Pad mtx;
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
    if (F5_PTR_GET(sub->model, ShipModel) != NULL) {
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(sub->model, ShipModel)->mtx_base, u8) + 4, sub, sub->scale);
    }
}

void cutscene_start(u32 idx) {

    StartCutscene *cs;
    u32 i;
    u32 half;

    if (idx >= F5_PTR_LOAD(&g_level_data, StartCutsceneList)->count) {
        return;
    }
    g_level_started = 0;
    g_is_cutscene_active = idx + 1;
    g_camera_mode = 7;
    g_cutscene_time = 0.0f;
    g_cutscene_spawn_override = 0;
    g_cutscene_ending = 0;
    g_cutscene_fov_lerp_active = 0;
    g_cutscene_event_idx = 0;
    g_cutscene_cam_follow = 1;
    g_pause_request_flags |= PAUSE_REQ_CUTSCENE_START;
    g_cutscene_playing = 0;
    F5_PTR_STORE(&g_cutscene_cur, StartCutscene, &F5_PTR_GET(F5_PTR_LOAD(&g_level_data, StartCutsceneList)->list, StartCutscene)[idx]);
    g_cutscene_time_left = F5_PTR_LOAD(&g_cutscene_cur, StartCutscene)->duration;
    g_cutscene_saved_frame_dt = g_frame_dt;
    g_cutscene_skip_fade = 0.0f;
    if (F5_PTR_LOAD(&g_cutscene_cur, StartCutscene)->event_count != 0) {
        StartEvent *ev = F5_PTR_GET(F5_PTR_LOAD(&g_cutscene_cur, StartCutscene)->events, StartEvent);
        g_cutscene_next_event_time = ev[0].time;
        if (g_cutscene_next_event_time < g_cutscene_time) {
            g_cutscene_event_idx = 1;
            g_cutscene_next_event_time = ev[1].time;
        }
    } else {
        g_cutscene_next_event_time = 1000000.0f;
    }
    g_cutscene_key_idx = 0;
    if (F5_PTR_LOAD(&g_cutscene_cur, StartCutscene)->key_count >= 2U) {
        g_cutscene_key_next = 1;
    } else {
        g_cutscene_key_next = 0;
    }
    g_cutscene_exits_level = 0;
    g_cutscene_exit_arg = 0;
    for (i = 0; i < F5_PTR_LOAD(&g_cutscene_cur, StartCutscene)->event_count; i++) {
        if (F5_PTR_GET(F5_PTR_LOAD(&g_cutscene_cur, StartCutscene)->events, StartEvent)[i].time == -1.0f && F5_PTR_GET(F5_PTR_LOAD(&g_cutscene_cur, StartCutscene)->events, StartEvent)[i].has_script != 0) {
            g_cutscene_exits_level = check_script(F5_PTR_GET(F5_PTR_GET(F5_PTR_LOAD(&g_cutscene_cur, StartCutscene)->events, StartEvent)[i].script, u8));
        }
    }
    cutscene_despawn_actors();
    g_cutscene_view_height = (screen_get_height() * CUTSCENE_LETTERBOX_HEIGHT_NUM) / 224;
    half = (u32)(screen_get_height() - g_cutscene_view_height) >> 1;
    if (g_cutscene_script_lock == 0) {
        g_letterbox_target = (f32)half;
    }
    g_cutscene_event_fired = 0;
    if (cutscene_pad_a_pressed(((PadSlotRaw *)g_pad_slots)) != 0) {
        g_cutscene_start_btn_latch = 1;
    } else {
        g_cutscene_start_btn_latch = 0;
    }
    player_craft_suspend((ShipGlobal *)((DespawnPlayerMgr *)g_player_craft_mgr), 0);
    if (level_is_exiting() != 0 || g_cutscene_exits_level != 0) {
        speech_fade_out_and_lock();
        speech_unlock();
    }
    g_cutscene_start_delay = 2;
    g_time_scale = 0.2f;
    if (g_current_level_id == LEVEL_DROID_CONTROL_SHIP && g_is_cutscene_active == k_level_cutscene_ids.entries[g_current_level_id - 1].cutscene_id) {
        QuatPad saved_quat;
        Vec3Pad saved_pos;
        ShipCtx *ship_ctx;
        ShipSub *ship_phys;

        ShipGlobal *g = (ShipGlobal *)((DespawnPlayerMgr *)g_player_craft_mgr);

        if (!(((GameCtxFlags *)&g_game_ctx)->cheat_flags & GAME_OPT_CHEAT_INFINITE_LIVES)) {
            g->lives--;
        }
        g_mission_outcome.lives--;
        if (g->lives == 0) {
            level_request_exit(0);
        }
        ship_ctx = F5_PTR_GET(g->player, ShipCtx);
        ship_phys = F5_PTR_GET(ship_ctx->phys, ShipSub);
        saved_quat.q = ship_phys->quat;
        saved_pos.v = ship_phys->pos;
        player_craft_reset_state(g, 0);
        ship_phys->speed = ship_ctx->base_speed;
        ship_phys->throttle = ship_ctx->base_throttle;
        ship_phys->pos = saved_pos.v;
        ship_phys->quat = saved_quat.q;
        apply_quat(ship_phys, &ship_phys->quat);
        hud_craft_actor_message();
        {
            Hit64 hit;
            ship_phys->ground_height = craft_sample_ground_surface(ship_phys, &hit);
            ship_phys->ground_normal = hit.normal;
        }
        hud_target_visibility();
        hud_target_craft_state(0, 0);
        sound_listener_snap_to_camera();
        {
            u32 j;
            for (j = 0; j < 1U; j++) {
                craft_contrail_reset((u8)j);
            }
        }
    }
}

void cutscene_end(void) {

    if (((EndCutscene *)F5_PTR_GET(g_cutscene_cur, void)) != NULL) {
        u32 i;
        EndActorSlot *p;

        g_level_started = 0;
        if (g_cutscene_skippable == 0 && (g_current_level_id == LEVEL_SPECIAL_DARK || g_current_level_id == LEVEL_ATTRACT_THEED)) {
            cutscene_seen_check_and_mark(g_is_cutscene_active, 1);
        }
        for (i = 0; i < ((EndCutscene *)F5_PTR_GET(g_cutscene_cur, void))->actor_count; i++) {
            u16 id = F5_PTR_GET(((EndCutscene *)F5_PTR_GET(g_cutscene_cur, void))->actor_ids, u16)[i];
            if (id != 0) {
                EndLevelObj *item = level_obj_get_by_index(id);
                item->script_flags = LEVEL_OBJ_SCRIPT_CUTSCENE;
                if (item->persist == 0 && !(item->flags & LEVEL_OBJ_FLAG_STATIC_PROP)) {
                    if (item->actor_id != INVALID_IDX_U16) {
                        if (actor_get_entry(item->actor_id) != NULL) {
                            actor_destroy(item->actor_id);
                        }
                        item->actor_id = INVALID_IDX_U16;
                    }
                }
            }
        }
        for (i = 0; i < ((EndCutscene *)F5_PTR_GET(g_cutscene_cur, void))->prop_count; i++) {
            u16 id = F5_PTR_GET(((EndCutscene *)F5_PTR_GET(g_cutscene_cur, void))->prop_ids, u16)[i];
            if (id != 0) {
                EndLevelObj *item = level_obj_get_by_index(id);
                if (item->persist == 0 && !(item->flags & LEVEL_OBJ_FLAG_STATIC_PROP)) {
                    item->flags &= ~LEVEL_OBJ_FLAG_HIDDEN;
                    if (item->actor_id != INVALID_IDX_U16) {
                        if (actor_get_entry(item->actor_id) != NULL) {
                            actor_destroy(item->actor_id);
                        }
                        item->actor_id = INVALID_IDX_U16;
                    }
                }
            }
        }
        p = ((EndActorSlot *)F5_PTR_GET(g_actor_entries, void));
        for (i = 0; i < g_map_obj_count; i++, p++) {
            p->vis_flags &= ACTOR_VIS_CLEAR_ACTIVE_MASK;
            if (p->vis_flags & ACTOR_VIS_SAVED_BIT0) {
                p->vis_flags |= ACTOR_VIS_ACTIVE_BIT0;
            }
            if (p->vis_flags & ACTOR_VIS_SAVED_BIT1) {
                p->vis_flags |= ACTOR_VIS_ACTIVE_BIT1;
            }
            if (p->vis_flags & ACTOR_VIS_SAVED_BIT2) {
                p->vis_flags |= ACTOR_VIS_ACTIVE_BIT2;
            }
            p->vis_flags &= ACTOR_VIS_CLEAR_SAVED_MASK;
        }
        for (i = 0; i < ((EndCutscene *)F5_PTR_GET(g_cutscene_cur, void))->event_count; i++) {
            EndEvent *ev = (EndEvent *)((unsigned long)(i * sizeof(EndEvent)) + (unsigned long)F5_PTR_GET(((EndCutscene *)F5_PTR_GET(g_cutscene_cur, void))->events, EndEvent));
            if (ev->time == -1.0f) {
                g_cutscene_spawn_override = 1;
                cutscene_exec_event((CutsceneEventA *)ev, 1);
                g_cutscene_spawn_override = 0;
            }
        }
        g_cutscene_fov_lerp_active = 0;
        g_cutscene_spline_obj_id = 0;
        F5_PTR_SET(g_cutscene_spline_obj, void, (void *)(0));
        g_cutscene_target_obj_id = 0;
        F5_PTR_SET(g_cutscene_target_obj, void, (void *)(0));
        g_pause_request_flags |= PAUSE_REQ_CUTSCENE_END;
        F5_PTR_SET(g_cutscene_cur, void, (void *)(NULL));
        g_is_cutscene_active = 0;
        g_camera_mode = 0;
        g_letterbox_target = 0.0f;
        if (g_is_indoor_sector_level != 0) {
            g_time_scale = 1.0f;
        } else {
            g_time_scale = 0.3f;
        }
        speech_fade_out_and_lock();
        sound_listener_snap_to_camera();
        if (level_is_exiting() == 0 && !(g_mission_flags & MISSION_FLAG_END_TRIGGERED)) {
            player_craft_resume(((s32 *)g_player_craft_mgr), 0);
            speech_unlock();
            camera_exit_cutscene_mode(0);
        } else {
            g_time_scale = 10.0f;
        }
        g_frame_dt = g_cutscene_saved_frame_dt;
    }
}

static __inline__ u32 cutscene_pad_get_btns(CutscenePad *p) {
    return p->btns;
}

static inline s32 ctrl_start_held(void) {

    CutscenePad *pad = ((CutscenePad *)g_pad_slots);
    if (g_game_paused != 0 || pad->status != 1) {
        return 0;
    }
    return cutscene_pad_get_btns(pad) & A_BUTTON;
}

static inline s32 key_is_cut(CutsceneKeyCut *k) {
    return (k->cut_flag == -1.0f) ? 1 : 0;
}

static inline void vec3_add(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static inline void vec3_copy_f(Vec3f *dst, Vec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void vec3_cross_inline(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->y * b->z - b->y * a->z;
    dst->y = b->x * a->z - a->x * b->z;
    dst->z = a->x * b->y - b->x * a->y;
}

static inline void vec3_sub_div(Vec3f *dst, Vec3f *a, Vec3f *b, f32 d) {
    dst->x = (a->x - b->x) / d;
    dst->y = (a->y - b->y) / d;
    dst->z = (a->z - b->z) / d;
}

static inline void vec3_zero(Vec3f *dst) {
    dst->x = 0.0f;
    dst->y = 0.0f;
    dst->z = 0.0f;
}

static inline void vec3_sub_inplace(Vec3f *dst, Vec3f *src) {
    dst->x -= src->x;
    dst->y -= src->y;
    dst->z -= src->z;
}

static inline s32 vec3_is_zero(Vec3f *v) {
    if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f) {
        return 1;
    }
    return 0;
}

void cutscene_update(f32 dt) {

    Vec3f64 prev_cam_pos;
    Vec3f64 spline_prev_pos;
    Vec3f64 cam_delta;
    CamRayHit hit;

    if (g_cutscene_playing == 0) {
        if (--g_cutscene_start_delay == 0) {
            cutscene_begin_playback();
        }
        return;
    }

    if (g_cam_free_mode_flag != 0 || g_is_cutscene_active == 0) {
        return;
    }

    prev_cam_pos.v = ((CutsceneCam *)g_camera_slots)->pos;
    if (g_cutscene_time_left <= 0.0f) {
        cutscene_end();
        return;
    }

    if (g_cutscene_exits_level != 0 && level_is_exiting() == 0) {
        if (g_cutscene_time_left < 1.3f || (g_cutscene_skip_fade > 0.0f && g_cutscene_skip_fade <= 1.3f)) {
            level_request_exit(g_cutscene_exit_arg);
        }
    }

    if (g_cutscene_skip_fade > 0.0f) {
        g_cutscene_skip_fade -= dt;
        if (g_cutscene_skip_fade <= 0.0f) {
            cutscene_end();
            return;
        }
    }

    g_cutscene_time_left -= dt;

    if (g_cutscene_skippable != 0 && ((g_current_level_id != LEVEL_SPECIAL_DARK && g_cutscene_time > 2.0f) || g_cutscene_time > 8.0f)) {
        if (ctrl_start_held() != 0) {
            if (g_cutscene_start_btn_latch == 0 && g_cutscene_skip_fade == 0.0f) {
                if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
                    g_mission_flags |= MISSION_FLAG_SKIP_BRIEFING;
                }
                if (g_cutscene_exits_level != 0 || level_is_exiting() != 0 || (g_mission_flags & MISSION_FLAG_END_TRIGGERED)) {
                    g_cutscene_exits_level = 1;
                    sndVolume(0, 0x3E8, 0xFF);
                    speech_fade_out_and_lock();
                    g_cutscene_skip_fade = 1.5f;
                } else {
                    cutscene_end();
                    return;
                }
            }
        } else {
            g_cutscene_start_btn_latch = 0;
        }
    } else if (ctrl_start_held() != 0) {
        g_cutscene_start_btn_latch = 1;
    }

    if (g_cutscene_time_left <= 1.0f && g_cutscene_ending == 0) {
        g_cutscene_ending = 1;
    }

    if (((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->duration < g_cutscene_time + dt) {
        dt = ((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->duration - g_cutscene_time;
    }

    g_cutscene_event_fired = 0;
    while (g_cutscene_next_event_time <= g_cutscene_time + dt) {
        cutscene_exec_event((CutsceneEventA *)&F5_PTR_GET(((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->events, UpdateEvent)[g_cutscene_event_idx], 0);
        g_cutscene_event_idx++;
        if ((u32) g_cutscene_event_idx < ((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->eventCount) {
            g_cutscene_next_event_time = F5_PTR_GET(((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->events, UpdateEvent)[g_cutscene_event_idx].time;
            if (g_cutscene_next_event_time < 0.0f) {
                g_cutscene_next_event_time = 1000000.0f;
                g_cutscene_event_idx++;
            }
        } else {
            g_cutscene_next_event_time = 1000000.0f;
        }
    }

    if ((u32) g_cutscene_key_idx < (u32) g_cutscene_key_next) {
        f32 nextTime = g_cutscene_time + dt;
        if (F5_PTR_GET(((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keys, CutsceneKeyCut)[g_cutscene_key_idx].time <= nextTime) {
            s32 idx = g_cutscene_key_idx;
            f32 evalTime;
            do {
                evalTime = nextTime;
            } while (0);
            while (idx < ((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keyCount - 1) {
                if (F5_PTR_GET(((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keys, CutsceneKeyCut)[idx].time <= nextTime && nextTime < F5_PTR_GET(((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keys, CutsceneKeyCut)[idx + 1].time) {
                    break;
                }
                idx++;
            }
            if (idx >= ((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keyCount - 1) {
                g_cutscene_key_idx = ((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keyCount - 2;
                g_cutscene_key_next = ((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keyCount - 1;
                if (F5_PTR_GET(((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keys, CutsceneKeyCut)[g_cutscene_key_idx].time <= nextTime) {
                    cutscene_eval_look_key((CutsceneKey *)&F5_PTR_GET(((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keys, CutsceneKeyCut)[g_cutscene_key_idx], (CutsceneKey *)&F5_PTR_GET(((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keys, CutsceneKeyCut)[g_cutscene_key_next], 1.0f, F5_PTR_GET(((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keys, CutsceneKeyCut)[g_cutscene_key_next].time);
                }
                g_cutscene_key_next = idx;
                g_cutscene_key_idx = idx;
            } else {
                f32 key_t1;
                f32 key_t0;
                f32 alpha;
                g_cutscene_key_idx = idx;
                g_cutscene_key_next = idx + 1;
                key_t1 = F5_PTR_GET(((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keys, CutsceneKeyCut)[g_cutscene_key_next].time;
                key_t0 = F5_PTR_GET(((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keys, CutsceneKeyCut)[g_cutscene_key_idx].time;
                if (key_t1 != key_t0) {
                    alpha = (nextTime - key_t0) / (key_t1 - key_t0);
                } else {
                    alpha = 1.0f;
                }
                if (alpha > 1.0f) {
                    alpha = 1.0f;
                }
                if (key_is_cut(&F5_PTR_GET(((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keys, CutsceneKeyCut)[g_cutscene_key_next])) {
                    alpha = 0.0f;
                    evalTime = F5_PTR_GET(((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keys, CutsceneKeyCut)[g_cutscene_key_idx].time;
                }
                cutscene_eval_look_key((CutsceneKey *)&F5_PTR_GET(((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keys, CutsceneKeyCut)[g_cutscene_key_idx], (CutsceneKey *)&F5_PTR_GET(((UpdateCutscene *)F5_PTR_GET(g_cutscene_cur, void))->keys, CutsceneKeyCut)[g_cutscene_key_next], alpha, evalTime);
            }
        }
    }

    if (((UpdateSplineObj *)F5_PTR_GET(g_cutscene_spline_obj, void)) != NULL) {
        CutsceneCam *cam = ((CutsceneCam *)g_camera_slots);
        g_cutscene_spline_t += dt * 0.0f;
        if (F5_PTR_GET(((UpdateSpline *)g_cutscene_spline)->arr, f32)[((UpdateSpline *)g_cutscene_spline)->count - 3] < g_cutscene_spline_t) {
            if (cutscene_pick_next_spline() != 0) {
                f32 end = F5_PTR_GET(((UpdateSpline *)g_cutscene_spline)->arr, f32)[((UpdateSpline *)g_cutscene_spline)->count - 3];
                g_cutscene_spline_t -= end;
                F5_PTR_SET(g_cutscene_spline_obj, void, (void *)(((UpdateSplineObj *)F5_PTR_GET(g_cutscene_next_spline_obj, void))));
                F5_PTR_SET(g_cutscene_next_spline_obj, void, (void *)(NULL));
                ((UpdateSpline *)g_cutscene_spline)->count = ((UpdateSplineObj *)F5_PTR_GET(g_cutscene_spline_obj, void))->count;
                F5_PTR_SET(((UpdateSpline *)g_cutscene_spline)->arr, f32, F5_PTR_GET(((UpdateSplineObj *)F5_PTR_GET(g_cutscene_spline_obj, void))->arr, f32));
                ((UpdateSpline *)g_cutscene_spline)->end_knot = ((s32 *) F5_PTR_GET(((UpdateSplineObj *)F5_PTR_GET(g_cutscene_spline_obj, void))->arr, f32))[((UpdateSplineObj *)F5_PTR_GET(g_cutscene_spline_obj, void))->count - 2];
                ((UpdateSplineEval *)g_cutscene_spline_eval)->seg_idx = 0;
                ((UpdateSplineEval *)g_cutscene_spline_eval)->last_seg = -1;
            } else {
                g_cutscene_spline_t = F5_PTR_GET(((UpdateSpline *)g_cutscene_spline)->arr, f32)[((UpdateSpline *)g_cutscene_spline)->count - 3];
            }
        }
        spline_prev_pos.v = cam->pos;
        spline_eval_catmull_rom(((UpdateSpline *)g_cutscene_spline), ((UpdateSplineEval *)g_cutscene_spline_eval), g_cutscene_spline_t);
        vec3_add(&cam->pos, &((UpdateSplineEval *)g_cutscene_spline_eval)->pos, &((UpdateSplineObj *)F5_PTR_GET(g_cutscene_spline_obj, void))->offset);
        vec3_copy_f(&cam->fwd, &((UpdateSplineEval *)g_cutscene_spline_eval)->fwd);
        vec3_cross_inline(&cam->right, &((UpdateSplineEval *)g_cutscene_spline_eval)->fwd, &((UpdateSplineEval *)g_cutscene_spline_eval)->up);
        if (dt > 0.0f) {
            cam->vel.x = (cam->pos.x - spline_prev_pos.v.x) / dt;
            cam->vel.y = (cam->pos.y - spline_prev_pos.v.y) / dt;
            cam->vel.z = (cam->pos.z - spline_prev_pos.v.z) / dt;
        } else {
            vec3_zero(&cam->vel);
        }
    }

    if (g_cutscene_fov_lerp_active != 0) {
        if (g_cutscene_fov_time >= g_cutscene_fov_duration) {
            camera_slot_set_fov(0, 0, g_cutscene_fov_to);
            g_cutscene_fov_lerp_active = 0;
        } else {
            camera_slot_set_fov(0, 0, (g_cutscene_fov_to - g_cutscene_fov_from) * (g_cutscene_fov_time / g_cutscene_fov_duration) + g_cutscene_fov_from);
            g_cutscene_fov_time += dt;
        }
    }

    if (g_is_indoor_sector_level != 0) {
        cam_delta.v = ((CutsceneCam *)g_camera_slots)->pos;
        vec3_sub_inplace(&cam_delta.v, &prev_cam_pos.v);
        if (!vec3_is_zero(&cam_delta.v)) {
            if (sector_coll_raycast(((CutsceneCam *)g_camera_slots)->roomIdx, &prev_cam_pos.v, &cam_delta.v, &hit, CUTSCENE_CAM_RAY_MASK) != 0) {
                camera_update_sector(((CutsceneCam *)g_camera_slots));
            } else {
                ((CutsceneCam *)g_camera_slots)->roomIdx = hit.room_idx;
            }
        }
    }

    g_cutscene_time += dt;
}

void death_cam_reset(void) {

    s32 *actor_whitelist;
    u32 idx;

    g_cutscene_actor_whitelist_count = 0;
    idx = 0;
    actor_whitelist = &g_cutscene_actor_whitelist.first;
    do {
        *actor_whitelist = 0;
        idx += 1;
        actor_whitelist += 1;
    } while (idx < CUTSCENE_WHITELIST_MAX);
    g_death_cam_timer = 0.0f;
}

void cutscene_actor_whitelist_add(s32 actor_id) {

    g_cutscene_actor_whitelist.ids[g_cutscene_actor_whitelist_count] = actor_id;
    g_cutscene_actor_whitelist_count++;
}

s32 cutscene_actor_whitelist_has(s32 actor_id) {

    u32 i;

    for (i = 0; i < g_cutscene_actor_whitelist_count; i++) {
        if (g_cutscene_actor_whitelist.ids[i] == actor_id) {
            return 1;
        }
    }
    return 0;
}

void death_cam_update(f32 dt) {

    g_death_cam_timer -= dt;
    if (g_death_cam_timer < 3.0f) {
        BfPadSlotRec *pad = ((BfPadSlotRec *)g_pad_slots);
        s32 btn_a_held;

        if ((g_game_paused != 0) || (pad->status != 1)) {
            btn_a_held = 0;
        } else {
            btn_a_held = get_btns(pad) & A_BUTTON;
        }
        if (btn_a_held != 0) {
            if (g_cutscene_start_btn_latch == 0) {
                level_request_exit(0);
            } else {
                g_cutscene_start_btn_latch = 0;
            }
        }
    }
    if (g_death_cam_timer <= 1.5f) {
        level_request_exit(0);
    }
}

void cutscene_letterbox_reset(void) {
    f32 zero;
    zero = 0.0f;
    g_letterbox_target = zero;
    g_letterbox_cur = 0.0f;
}

void cutscene_letterbox_set_target(f32 target) {
    g_letterbox_target = target;
}

f32 cutscene_get_time_left(void) {

    f32 rem = ((TimeLeftCutscene *)F5_PTR_GET(g_cutscene_cur, void))->duration - g_cutscene_time;

    if (g_cutscene_skip_fade > 0.0f) {
        return 0.0f;
    }
    if (rem < 0.0f) {
        rem = 0.0f;
    }
    return rem;
}

s32 cutscene_script_find_exit_cmd(u8 *script_ptr) {
    while (script_ptr[1] != 0 || script_ptr[2] != 0) {
        u8 *cur = script_ptr + 4;
        s32 i;

        for (i = script_ptr[1]; i > 0; i--) {
            cur += cur[1] * 4;
        }
        for (i = script_ptr[2]; i > 0; i--) {
            if (cur[0] == SCRIPT_ACT_LEVEL_EXIT) {
                g_cutscene_exit_arg = (cur[3] == 0);
                return 1;
            }
            cur += cur[1] * 4;
        }
        script_ptr = (script_ptr + script_ptr[3] * 4) + 4;
    }
    return 0;
}

f32 cutscene_curve_eval(CutsceneCurve *curve, f32 time) {
    f32 dt = time - curve->time;
    f32 result = dt * (dt * (dt * curve->c3 + curve->c2) + curve->c1) + curve->c0;

    if (result < 0.0f) {
        return 0.0f;
    }
    if (result > 1.0f) {
        result = 1.0f;
    }
    return result;
}

void level_obj_set_spline_time(u16 obj_idx, f32 norm_t) {

    f32 spline_t;
    s32 actor_id;
    PathFollower *actor_entry;
    PathLevelObj *level_obj;
    PathSpline *spline;

    level_obj = level_obj_get_by_index(obj_idx);
    if (level_obj != NULL && !(level_obj->flags & LEVEL_OBJ_FLAG_DISABLED)) {
        if (!(level_obj->flags & LEVEL_OBJ_FLAG_STATIC_PROP)) {
            actor_id = level_obj->actor_id;
            if (actor_id != INVALID_IDX_U16) {
#ifdef PC_PORT
                /* PC_PORT: Stale actor_id after despawn/death returns NULL from actor_get_entry
                 * (sibling of level_obj_set_visible); guard both actor_entry and path_data. */
                PathActor *pa = (PathActor *)actor_get_entry(actor_id);
                actor_entry = (pa != NULL) ? F5_PTR_GET(pa->path_data, PathFollower) : NULL;
                if (actor_entry != NULL && actor_entry->path_mode == 1) {
#else
                actor_entry = F5_PTR_GET(((PathActor *)actor_get_entry(actor_id))->path_data, PathFollower);
                if (actor_entry->path_mode == 1) {
#endif
                    spline = &actor_entry->spline;
                    spline_t = F5_PTR_GET(spline->knots, f32)[spline->count - 3] * norm_t;
                    actor_entry->spline_t = spline_t;
                    spline_eval_bspline(spline, actor_entry->spline_eval, spline_t);
                }
            }
        }
    }
}

s32 cutscene_get_count(void) {

    return ((LevelDataHdr *)F5_PTR_GET(g_level_data, void))->cutscene_count;
}

void cutscene_noop(void) {
}

void cutscene_noop_dummy(void) {
    extern void dummy(void *);
    if (0) {
        s32 x;
        dummy(&x);
    }
}

void cutscene_request_pending(u8 cutscene_id, f32 delay) {

    g_pending_cutscene_id = cutscene_id;
    g_pending_cutscene_delay = delay;
    g_mission_flags |= (MISSION_FLAG_FAILED | MISSION_FLAG_SUCCEEDED);
}
