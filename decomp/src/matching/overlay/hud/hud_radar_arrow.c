/* Merged Pure-C TU: overlay/hud/hud_radar_arrow (31 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_shared_types.h"
#include "f5_fpu_intrinsics.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

#define RADAR_HANGAR_MAP_OBJ_ID   0x23
#define RADAR_FLAME_COUNT_4MB     26U
#define RADAR_FLAME_COUNT_8MB     39U
#define RADAR_SPEECH_FLAG_PAUSED  0x80
#define RADAR_PAD_CONNECTED       1

typedef enum HangarScreenMode {
    HANGAR_MODE_IDLE   = 1,
    HANGAR_MODE_INTRO  = 2,
    HANGAR_MODE_SELECT = 3,
    HANGAR_MODE_EXIT   = 4
} HangarScreenMode;

typedef enum CraftUpgradeBits {
    UPGRADE_ADV_BLASTER     = 0x01,
    UPGRADE_HOMING_TORPEDO  = 0x02,
    UPGRADE_ADV_TORPEDO     = 0x04,
    UPGRADE_CLUSTER_MISSILE = 0x08,
    UPGRADE_ADV_MISSILE     = 0x10,
    UPGRADE_HOMING_MISSILE  = 0x20,
    UPGRADE_ADV_BOMBS       = 0x40,
    UPGRADE_ADV_SHIELDS     = 0x80
} CraftUpgradeBits;

typedef struct {
    u8 pad0[4];
    f32 m[12];
} RadarMtxBuf;

typedef struct {
    union {
        s32 i;
        f32 f;
    } value;
    f32 scale;
    F5_PTR_CELL(void) ptr;
    s32 flags;
} RadarEntry;
typedef struct {
    u8 pad0[0x34];
    f32 scale;
    u8 pad38[0x148 - 0x38];
    F5_PTR_CELL(void) ptr;
    u8 pad14C[0x468 - 0x14C];
    s32 flags;
} RadarSub;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(RadarSub) sub;
    u8 pad70[0x118 - 0x70];
    s32 state;
} RadarObj;
typedef struct {
    u8 pad0[0x34];
    f32 scale;
    u8 pad38[0x148 - 0x38];
    s32 ptr;
    u8 pad14C[0x468 - 0x14C];
    s32 flags;
} RadarCraftStateSub;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(RadarCraftStateSub) sub;
    u8 pad70[0x118 - 0x70];
    s32 state;
} RadarCraftStateObj;
typedef struct {
    u8 pad0[0x120];
    s32 flags;
} RadarLevelCheckArgs;
typedef struct {
    u8 pad0[0x3E8];
    u8 flags_a;
    u8 flags_b;
    u8 pad3EA[2];
    u8 data_a[0x30];
    u8 data_b[0x30];
    u8 flags_c;
    u8 flags_d;
    u8 pad44E[2];
    u8 data_c[0x30];
    u8 data_d[0x30];
    u8 flags_e;
    u8 flags_f;
    u8 pad4B2[2];
    u8 data_e[0x30];
    u8 data_f[0x38];
} RadarFlagEntry;
typedef struct {
    u8 pad0[0x80];
    s32 id;
} RadarMedalFlagInfo;
typedef struct {
    u8 pad0[0x34];
    F5_PTR_CELL(RadarMedalFlagInfo) ptr;
    u8 pad38[0x51C - 0x38];
} RadarMedalEntry;
typedef struct {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x10];
    u8 data[0x14];
    u8 slot;
} RadarMedalGameContext;
typedef struct {
    u8 pad0[0x118];
    s32 state;
} RadarPlayerState;
typedef struct {
    u8 pad0[4];
    u32 flags;
} RadarCraftGameFlags;
typedef struct {
    u8 pad0[0x3C];
    f32 scale;
    u8 pad40[0x10];
    f32 scale_y;
    f32 scale_z;
    Vec3f pos;
} RadarModelTransform;
typedef struct {
    F5_PTR_CELL(RadarModelTransform) inner;
    u8 pad4[0xC];
    u8 data[0x10];
} RadarModelInstance;
typedef struct {
    s32 type;
    F5_PTR_CELL(RadarModelInstance) sub;
    Vec3f pos;
    f32 flags;
    f32 scale;
    f32 scale2;
} RadarModelSlot;
typedef struct {
    Vec3f v;
    u8 pad[0x40 - 0xC];
} PadVec3f;
typedef struct {
    Vec3f v;
    u8 pad[0x40 - 0xC];
} PaddedVec3f;
typedef struct {
    u8 pad[0x40];
} Mat40;
typedef struct {
    s32 index;
    s32 flags;
    u8 pad8[0xC];
    f32 angle;
    u8 pad18[8];
    s32 state;
} RadarLightSlot;
typedef struct RadarLight {
    F5_PTR_CELL(struct RadarLight) next;
    u8 enabled;
    u8 pad5[0xF];
    Vec3f dir;
    f32 r;
    f32 g;
    f32 b;
    f32 intensity;
    u8 pad30[0x20];
} RadarLight;
typedef struct {
    u8 pad0[0x3C];
    u32 count;
    RadarLightSlot slots[12];
    u8 pad1F0[0x1FC - 0x1F0];
    RadarLight light_a;
    RadarLight light_b;
    u8 pad29C[0x514 - 0x29C];
    s32 active;
} RadarLightSetup;
typedef struct {
    u8 pad0[0x11B];
    u8 state;
} RadarPlayerStateByte;
typedef struct {
    u8 pad0[0x20];
    s32 index;
} RadarSpeechSub;
typedef struct {
    u8 pad0[0x20];
    RadarSpeechSub subs[1];
    u8 pad44[0x1F4 - 0x44];
    s32 index;
    u8 pad1F8[0x51C - 0x1F8];
} RadarSpeechEntry;
typedef struct {
    Vec3f pos;
    Vec3f pos_b;
    Vec3f pos_c;
    Vec3f pos_d;
} RadarMat30;
typedef struct {
    F5_PTR_CELL(void) obj;
    s32 flags;
    Vec3f pos;
    u8 pad14[0x24 - 0x14];
} RadarPoseItem;
typedef struct {
    RadarMat30 mat;
    s32 index;
    F5_PTR_CELL(void) ptr;
    u32 flags;
    s32 state;
    RadarPoseItem items[12];
    s32 count;
    s32 index_a;
    s32 index_b;
    u8 pad1FC[0x51C - 0x1FC];
} RadarPoseSlot;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    f32 scale;
    f32 scale_x;
    f32 scale_y;
} RadarPoseInitArgs;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;
typedef struct {
    s32 type;
    f32 scale;
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    Color4 color;
    s32 flags;
    s16 w;
    s16 h;
    s32 pos_x;
    s32 pos_y;
} RadarTextSlot;
typedef struct {
    F5_PTR_CELL(void) obj;
    s16 w;
    s16 h;
    F5_PTR_CELL(s16) text;
    s32 flags;
    s32 render_state;
    f32 scale;
    f32 scale_x;
    f32 scale_y;
    f32 pos_x;
    f32 pos_y;
    u8 alpha;
    u8 color;
    u8 flags2;
    u8 alpha2;
} RadarArrowSprite;
typedef struct {
    u8 pad0[0x3C];
    f32 scale;
} RadarMapModelInfo;
typedef struct {
    F5_PTR_CELL(RadarMapModelInfo) info;
    u8 pad4[0x20];
    u8 data[0x40];
} RadarMapModel;
typedef struct {
    u8 pad0[0x28];
    f32 scale;
    u8 pad2C[0x4C - 0x2C];
    u32 model;
} RadarMapDefinition;
typedef struct {
    u8 ids[2];
    u8 pad2[2];
    u8 data[2][0x30];
} RadarHardpointGroup;
typedef struct {
    u8 data[0x30];
    F5_PTR_CELL(RadarMapModel) model;
    F5_PTR_CELL(RadarMapDefinition) def;
    u8 pad38[0x44 - 0x38];
    struct {
        u32 model;
        u8 pad4[0x18];
        s32 scale;
        s32 index;
    } items[12];
    s32 index_a;
    s32 index_b;
    u8 pad1FC[0x3E4 - 0x1FC];
    f32 angle;
    RadarHardpointGroup groups[3];
    s32 active_a;
    s32 active_b;
} RadarMapEntry;
typedef struct {
    u16 id;
} RadarMapObject;
typedef struct {
    u8 pad0[0x32C];
    s32 orbit_angle;
} RadarPlayerCraft;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(RadarPlayerCraft) player;
    u8 pad70[0x118 - 0x70];
    s32 state;
} RadarPlayerCraftContext;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(RadarPlayerCraftContext) ctx;
} RadarPlayerCraftManager;
typedef struct {
    u8 pad0[0x12];
    u16 flags;
} RadarMissionFlags;
typedef struct {
    u8 pad0[0x13];
    u8 hud;
} RadarMissionOutcome;
typedef struct {
    u32 model;
    u8 pad4[0x18];
    s32 scale;
    s32 craft_type;
} RadarVehicleSub;
typedef struct {
    u8 pad0[0x20];
    union {
        struct {
            u8 pad0[0x10];
            u32 model;
            u8 pad14[0x8];
            u32 count;
            u8 pad20[0x4];
            RadarVehicleSub subs[1];
        } f;
        RadarVehicleSub vehicles[1];
    } u;
    u8 pad68[0x1F8 - 0x68];
    s32 index_b;
    u8 pad1FC[0x51C - 0x1FC];
} RadarVehicleEntry;
typedef struct {
    s32 typeIdx;    /* 0x00 */
    u32 model;      /* 0x04 */
    u8 pad8[0xC];   /* 0x08 */
    f32 angle;      /* 0x14 */
    u8 pad18[0x8];  /* 0x18 */
    s32 active;     /* 0x20 */
} RadarHangarVehicle;
typedef struct {
    u8 pad0[0x3C];
    u32 numVehicles;            /* 0x3C */
    RadarHangarVehicle vehicles[12]; /* 0x40 .. 0x1F0 */
    f32 curAngle;               /* 0x1F0 */
    s32 curIdx;                 /* 0x1F4 */
    s32 targetIdx;              /* 0x1F8 */
    u8 pad1FC[0x3DC - 0x1FC];
    f32 remAngle;               /* 0x3DC */
    s32 rotDir;                 /* 0x3E0 */
    f32 spinAngle;              /* 0x3E4 */
    u8 pad3E8[0x514 - 0x3E8];
    s32 initialized;            /* 0x514 */
    f32 timer;                  /* 0x518 */
} HangarEntry;
typedef struct {
    u8 pad0[0x30];
    F5_PTR_CELL(void) model;
    u8 pad34[0x50];
    F5_PTR_CELL(void) thruster;
    u8 emitter[0x88];
    u8 emitter_active;
} RadarShipSub;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(RadarShipSub) sub;
} PlayerObj;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(PlayerObj) player;
    u8 pad1B4[4];
    u32 playerId;
} GameState;
typedef struct {
    u8 pad0[0xC];
    s32 flags;
} RadarObjSlot;
typedef struct {
    u8 pad0[0x12];
    u16 upgrades;
} SaveData;
typedef struct {
    u8 pad0[0x4];
    s16 width;
} TextMetrics;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(TextMetrics) metrics;
    u8 pad10[0x10];
    f32 scale;
} TextSlot;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(TextSlot) slot1;
} TextSystem;
typedef struct {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    u8 pad1C[4];
    f32 sx;
    u8 pad24[0x3C - 0x24];
} ArrowSprite;
typedef struct {
    u16 btns;
    s8 stickX;
    s8 stickY;
    u8 connected;
} PadState;
typedef struct {
    u8 pad0[0x8];
    s32 axis;
    u32 btnNeg;
    u32 btnPos;
    f32 digitalVal;
    u8 pad18[0x70 - 0x18];
    f32 deadzone_x;
    f32 deadzone_y;
    u8 pad78[0x80 - 0x78];
    f32 sensitivity_x;
    f32 sensitivity_y;
} AxisCfg;
typedef struct {
    Vec3f v;
    u8 padC[0x40 - 0xC];
} Vec3f64;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} Pose48;
typedef struct {
    Pose48 pose;
    u8 pad30[0x40 - 0x30];
} Pose64;
typedef struct {
    f32 m[9];
    Vec3f trans;
} Mat48;
typedef struct {
    Mat48 m;
    u8 pad30[0x40 - 0x30];
} Mat64;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4u8;
typedef struct {
    F5_PTR_CELL(void) next;
    u8 pad4[4];
    F5_PTR_CELL(void) pos;
    u8 padC[0x1C];
    Color4u8 color;
} RadarSprite;
typedef struct {
    u8 pad0[0x58];
    Vec3f center;
} ObjDef;
typedef struct {
    u8 pad0[4];
    Mat48 mat;
    u8 pad34[0x28 - 0x34 + 0xC]; /* wait - check offset! */
} DummyCheck;
typedef struct {
    u8 pad0[4];
    Mat48 mat;
} RenderMat;
typedef struct {
    u8 pad0[0x28];
    Vec3f pos;
} RenderPos;
typedef struct {
    F5_PTR_CELL(ObjDef) def;
    u8 pad4[0x18];
    F5_PTR_CELL(void) model;
} RadarObjWrapper;
typedef struct {
    F5_PTR_CELL(RadarObjWrapper) obj;
    Vec3f offset;
    u8 pad10[8];
    f32 scale;
    u8 pad1C[8];
} MenuItem;
typedef struct {
    u8 pad0[0x3C];
    u32 count;
    u8 pad40[4];
    MenuItem items[12];
    u8 pad1F4_minus[0];
} CheckSize1;
typedef struct {
    u8 pad0[0x3C];
    u32 count;
    u8 pad40[4];
    MenuItem items[11]; /* 0x44 + 11*0x24 = 0x1D0 */
    u8 pad1D0[0x20];
    f32 rotAngle;       /* 0x1F0 */
    s32 selA;           /* 0x1F4 */
    s32 selB;           /* 0x1F8 */
    u8 pad1FC[0x64];
    Vec3f right;       /* 0x260 */
    u8 pad26C[0x170];
    f32 animTimer;      /* 0x3DC */
    s32 animDir;        /* 0x3E0 */
    f32 yawAngle;       /* 0x3E4 */
    u8 pad3E8[0x12C];
    s32 active;         /* 0x514 */
    u8 pad518[4];
} RadarMenuEntry;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(void) next;
} RadarListHead;
typedef struct {
    F5_PTR_CELL(RadarListHead) head;
    F5_PTR_CELL(Pose48) pose;
    u8 pad8[0x258];
    f32 dt;
} RadarFrameRenderArgs;
typedef struct {
    u8 pad0[0x3C];
    f32 scale;
} RadarFlameModelInfo;
typedef struct {
    F5_PTR_CELL(RadarFlameModelInfo) info;
    u8 pad4[0xC];
    u8 data[0xC];
    F5_PTR_CELL(RadarMtxBuf) model;
} RadarFlameModel;
typedef struct {
    u8 pad0[0x3C];
    f32 scale;
} RadarFlameDefinition;
typedef struct {
    u8 pad0[4];
    s32 flags;
} RadarFlameSub;
typedef struct {
    F5_PTR_CELL(RadarFlameDefinition) def;
    u8 pad4[0xC];
    s32 flags;
    u8 pad14[8];
    F5_PTR_CELL(RadarFlameSub) sub;
} RadarFlameObject;
typedef struct {
    Vec3f pos;
    Vec3f dir;
    f32 scale[6];
} RadarXform;
typedef struct {
    RadarXform xf;
    u8 pad30[0x10];
} RadarXform64;
typedef struct {
    f32 m[9];
    Vec3f t;
} Mtx34;
typedef struct {
    Mtx34 m;
    u8 pad30[0x10];
} Mtx64;
typedef struct {
    u8 pad0[0x3C];
    f32 scale;
    u8 pad40[0x18];
    Vec3f offset;
} RadarCraftModelDefinition;
typedef struct {
    F5_PTR_CELL(RadarCraftModelDefinition) def;
} RadarModelRef;
typedef struct {
    RadarXform xf;
    u8 pad30[0x10];
    s32 type;
    F5_PTR_CELL(RadarModelRef) model;
    u8 pad48[0x14];
    f32 scale;
    u8 pad60[0x384];
    f32 angle;
    u8 pad3E8[0x51C - 0x3E8];
} RadarCraftInitEntry;
typedef struct {
    Vec3f pos;
    u8 padC[0x30 - 0xC];
} RadarCameraMtx;
typedef struct {
    RadarCameraMtx mtx;
    u8 pad30[0x21C - 0x30];
    Vec3f color_a;
    u8 pad228[0x26C - 0x228];
    Vec3f color_b;
    u8 pad278[0x51C - 0x278];
} RadarCraftRenderEntry;
typedef struct {
    u8 pad0[0x20];
    Vec3f color;
} RadarCraftLight;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(RadarMtxBuf) model;
} RadarCraftRenderModel;
typedef struct {
    Vec3f pos;
    f32 matrix[9];
} RadarMat3x4;
typedef struct {
    RadarMat3x4 mat;
    u8 pad30[0x10];
} Transform40;
typedef struct {
    RadarMat3x4 mat;
    u8 pad30[0x14];
    s32 flags;
    u8 pad48[0x51C - 0x48];
} RadarCraftTransformEntry;
typedef struct {
    u8 pad0[0x3C];
    f32 scale;
} RadarModelHeader;
typedef struct {
    F5_PTR_CELL(RadarModelHeader) hdr;
    u8 pad4[0x18];
    F5_PTR_CELL(RadarMtxBuf) model;
} RadarModelInst;
typedef struct {
    u8 pad0[0x260];
    f32 right;
} RadarRenderCtx;
typedef struct {
    s32 data[12];
} Radar48;
typedef struct {
    Radar48 data;
    u8 pad[0x51C - sizeof(Radar48)];
} RadarAutopilotEntry;
typedef struct {
    u8 pad[0x51C];
} RadarEntryRawSlot;
typedef struct {
    s32 value;
    f32 scale;
    s32 ptr;
    s32 flags;
} RadarStateEntryLayout;
typedef struct {
    s32 flags;
    u8 enabled;
    u8 pad5[0x20 - 5];
    f32 x;
    f32 y;
    f32 z;
} RadarLightState;

extern u8 g_current_level_id;
extern u32 g_script_flags[];
extern s32 g_hud_radar_enabled;
extern u8 k_level_default_craft[];
extern u16 k_hud_radar_medal_mask_a[];
extern u16 k_hud_radar_medal_mask_b[];
extern u16 k_hud_radar_medal_mask_c[];
extern s32 k_player_craft_model_names[];
extern s32 k_player_craft_rcar_model;
extern s32 k_player_craft_rcar_cnd_model;
extern u8 k_hud_radar_level_flags[];
extern u16 k_hud_radar_speech_ids[];
extern f32 g_hud_radar_fade_timer;
extern s32 g_hud_radar_current_entry;
extern u8 g_is_low_ram_4mb;
extern u16 g_screen_height;
extern f32 g_hud_radar_text_scale;
extern RadarTextSlot g_hud_radar_text_slots[];
extern Color4 g_hangar_color;
extern u32 g_map_obj_count;
extern F5_PTR_CELL(void) g_map_obj_defs;
extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern char k_str_s_2[];
extern char k_str_s_3[];
extern char k_hud_radar_text_format_empty[];
extern char k_str_s_s_2[];
extern RadarMissionOutcome g_mission_outcome;
extern u8 k_craft_secondary_weapons[];
extern s32 g_hud_radar_screen_mode;
extern s32 g_hud_radar_flag_a;
extern f32 g_hud_radar_anim_duration;
extern f32 g_hud_radar_countdown;
extern u8 g_hud_radar_delay_count;
extern f32 g_hud_radar_pulse_t;
extern u8 g_hud_radar_pulse_active;
extern u16 k_hud_radar_vehicle_name_ids[];
extern u8 g_hud_radar_current_type;
extern f32 g_hud_radar_letterbox_target;
extern s32 g_hud_radar_hangar_flag_a;
extern s32 g_hud_radar_hangar_flag_b;
extern char g_hud_radar_text_buffer[];
extern f32 g_frame_dt;
extern f32 g_time_scale;
extern u8 g_game_paused;
extern u8 g_hud_radar_level_index;
extern u8 g_hud_radar_hangar_active_flag;
extern AxisCfg g_player_ctrl_cfg;
extern f32 k_hud_radar_spin_speed;
extern f32 g_hud_radar_text_y;
extern f32 g_hud_radar_anim_elapsed;
extern Color4u8 k_credits_font_rgb;
extern f32 g_hud_radar_camera_z_offset;
extern f32 g_hud_radar_camera_z_speed;
extern f32 g_hud_radar_fx_timer;
extern f32 g_hud_radar_camera_z_velocity;
extern f32 k_hud_radar_model_y_offsets[];
extern Vec3f g_hud_radar_camera_delta;
extern f32 g_hud_radar_model_scale;
extern f32 k_hud_radar_light_color_min;

extern s32 ai_difficulty_to_index(u32);
extern s32 medal_has_min_tier_up_to(s32, s32, void *, s32);
extern void quat_rotate_vector(void *, void *, Vec3f *);
extern void math_scalar_util_4(Mat40 *, Vec3f *, PaddedVec3f *);
extern void speech_queue_front(s32, s32, f32, s32);
extern void speech_update(f32);
extern void pose_set_euler(RadarMat30 *, f32, f32, f32);
extern s16 tex_load_single(const char *, const char *, s32);
extern F5_RET_ABI(s16, s32) boot_display_dim_get_s16(s32);
extern s32 hob_inst_get_hardpoint_count(RadarMapModel *, const char *, s32 *);
extern void hob_inst_get_hardpoint_indexed(RadarMapModel *, s32, s32, s32 *, void *, void *, s32);
extern void pad_controllers_reset_all(void);
extern void sndVolume(s32, s32, s32);
extern void sndPauseVolume(s32, s32, s32);
extern void sndFXAssignVolGroup2FXId(s32, s32);
extern void speech_fade_out_and_lock(void);
extern void speech_unlock(void);
extern void camera_enter_orbit_mode(s32, s32, Vec3f *);
extern void sound_push_song_group(s32);
extern void sound_load_song_data(s32);
extern void music_play_stinger(s32, s32, s32);
extern F5_RET_ABI(u16, s32) screen_get_height(void);
extern char *string_table_get(u16);
extern void ui_text_layout(s32, char *, f32, s32);
extern void ui_text_slots_alloc(s32, void *);
extern void hud_target_visibility(void);
extern void cutscene_letterbox_set_target(f32);
extern void craft_pad_rumble_stop(void *, s32);
extern void pad_record_flags_clear_by_channel(s32);
extern s32 level_is_exiting(void);
extern void music_stop_stinger(void);
extern void player_craft_swap_vehicle(void *, s32, s32);
extern void ui_text_slots_free(void);
extern s32 camera_is_orbit_settled(s32);
extern void craft_thruster_fx_destroy(void *);
extern RadarObjSlot *actor_get_entry(u32);
extern s32 sndRemoveEmitter(void *);
extern s32 sndFXStartEx(u16, u8, u8, s32);
extern void level_request_exit(s32);
extern f32 float_fmod_wrap(f32, f32);
extern void camera_update_all(f32);
extern Pose48 *camera_get_active(s32);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern void vec3_normalize(Vec3f *);
extern void matrix_identity_init(Mat48 *);
extern void rot_matrix_angle_neg_call(Mat48 *, f32);
extern void vec3_add_inplace(Mat48 *, f32, f32, f32);
extern void drive_trig_pair_step(Mat48 *, Vec3f *, f32);
extern f32 __cosf(f32);
extern void *ui_text_slots_build_list(void);
extern void matrix_scale_init(void *, f32, f32, f32);
extern void matrix_scatter_copy_orthonormalize(void *, void *);
extern void *craft_thruster_fx_create(RadarModelRef *, s32);
extern void engine_exhaust_create(RadarModelRef *, RadarXform *, s32);
extern void engine_exhaust_camera_update(Vec3f *, f32);
extern void engine_exhaust_shutdown(void);
extern void craft_thruster_fx_update(void *, Vec3f *, f32);
extern void engine_exhaust_submit(RadarRenderCtx *, RadarCraftTransformEntry *);
extern void mem_zero_dcache(void *, s32);
void hud_radar_flames_destroy(void);
void hud_radar_craft_init(void);
void hud_radar_craft_update(f32 dt);
void hud_radar_craft_render(RadarRenderCtx *viewport);
f32 hud_radar_empty_a(const AxisCfg *cfg);
f32 hud_radar_empty_b(const AxisCfg *cfg);
f32 hud_radar_empty_c(const AxisCfg *cfg);
f32 hud_radar_empty_d(const AxisCfg *cfg);
void hud_radar_flames_bind(void);

extern RadarEntry g_hud_radar_state_entries[];

extern F5Ptr32 g_player_ship;
extern u8 g_hud_radar_entries[];
extern u32 g_hud_radar_entry_count;
extern u8 g_game_ctx[];
extern u32 g_mission_flags;
extern void *hob_inst_create(void *, void *);
extern s32 model_asset_load_by_name();
extern void model_set_light_list_recursive(void *, void *);
extern void quat_from_cardinal_axis_angle(void *, s32, f32);
extern u8 k_hud_radar_camera_offset[];
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern u8 g_cam_orbit_target_pose[];
extern s16 g_hud_radar_arrow_tex;
extern u16 g_hud_radar_arrow_hi_texture;
extern u8 g_hud_radar_arrow_sprite_a[];
extern u8 g_hud_radar_arrow_sprite_b[];
extern void hob_inst_destroy(void *);
extern int sprintf(void *, void *, ...);
extern u8 g_pad_slots[];
extern u8 g_player_craft_mgr[];
extern void dl_append_rect_arg_a_set(u8);
extern F5Ptr32 g_ui_text_slots;
extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern void math_scalar_util_3(void *, void *, void *);
extern void quat_to_matrix_convert_b(void *, void *);
extern void hob_inst_enqueue_draw(void *, void *, s32, s32);
extern F5_PTR_CELL(void) g_hud_radar_model_instances[];
extern u8 g_hud_radar_light[];
extern u8 g_camera_slots[];
extern F5_PTR_CELL(void) g_hud_radar_model_inst;
extern F5_PTR_CELL(void) g_hud_radar_thruster_fx;
extern u8 g_hud_radar_camera_pos[];
extern u8 g_hud_radar_camera_xform[];
extern u8 g_hud_radar_camera_saved_xform[];

void hud_radar_state_read(void) {

    s32 craft_state = F5_PTR(RadarObj, g_player_ship)->state;
    RadarSub *sub = F5_PTR_GET(F5_PTR(RadarObj, g_player_ship)->sub, RadarSub);
    g_hud_radar_state_entries[craft_state].value.i = 1;
    g_hud_radar_state_entries[craft_state].scale = sub->scale;
    F5_PTR_SET(g_hud_radar_state_entries[craft_state].ptr, void, F5_PTR_GET(sub->ptr, void));
    g_hud_radar_state_entries[craft_state].flags = sub->flags;
}

void hud_radar_state_write(void) {

    s32 craft_state = F5_PTR(RadarCraftStateObj, g_player_ship)->state;
    if (g_hud_radar_state_entries[craft_state].value.i != 0) {
        RadarCraftStateSub *sub = F5_PTR_GET(F5_PTR(RadarCraftStateObj, g_player_ship)->sub, RadarCraftStateSub);
        f32 saved_scale = g_hud_radar_state_entries[craft_state].scale;
        s32 saved_ptr = F5_PTR_ADDR(F5_PTR_GET(g_hud_radar_state_entries[craft_state].ptr, void));
        s32 saved_flags = g_hud_radar_state_entries[craft_state].flags;
        sub->scale = saved_scale;
        sub->ptr = saved_ptr;
        sub->flags = saved_flags;
    }
}

s32 hud_radar_level_check(RadarLevelCheckArgs *args, s32 is_interior) {
    if (g_current_level_id == LEVEL_PANAKAS_DIVERSION) {
        return is_interior == 1;
    }
    if (g_current_level_id == LEVEL_QUEENS_GAMBIT) {
        return is_interior == 0;
    }
    if (args->flags & 4) {
        return 1;
    }
    switch (g_current_level_id) {
    case LEVEL_GLACIAL_GRAVE:
    case LEVEL_SANCTUARY:
    case LEVEL_BONUS_1:
        if (is_interior == 1) {
            s32 flag = args->flags & 0x100;
            return flag != 0;
        } else {
            s32 flag = args->flags & 0x100;
            return flag == 0;
        }
    default:
        return 1;
    }
}

void hud_radar_flag_read(s32 hangar_idx, s32 craft_type, void **entry_a_out, void **entry_b_out) {

    RadarFlagEntry *entry = &((RadarFlagEntry *)g_hud_radar_entries)[hangar_idx];

    switch (craft_type) {
    case CRAFT_STAP:
    case CRAFT_GIAN_SPEEDER:
    case CRAFT_FLASH_SPEEDER:
    case CRAFT_AAT_TANK:
        if (entry->flags_c == INVALID_IDX_U8) {
            *entry_a_out = NULL;
        } else {
            *entry_a_out = entry->data_c;
        }
        if (entry->flags_d == INVALID_IDX_U8) {
            *entry_b_out = NULL;
        } else {
            *entry_b_out = entry->data_d;
        }
        break;
    case CRAFT_N1_STARFIGHTER:
    case CRAFT_POLICE_CRUISER:
    case CRAFT_NABOO_BOMBER:
    case CRAFT_ROYAL_STARFIGHTER:
    case CRAFT_SITH_INFILTRATOR:
        if (entry->flags_a == INVALID_IDX_U8) {
            *entry_a_out = NULL;
        } else {
            *entry_a_out = entry->data_a;
        }
        if (entry->flags_b == INVALID_IDX_U8) {
            *entry_b_out = NULL;
        } else {
            *entry_b_out = entry->data_b;
        }
        break;
    case CRAFT_TF_GUNBOAT:
    case CRAFT_SWAMP_SPEEDER:
        if (entry->flags_e == INVALID_IDX_U8) {
            *entry_a_out = NULL;
        } else {
            *entry_a_out = entry->data_e;
        }
        if (entry->flags_f == INVALID_IDX_U8) {
            *entry_b_out = NULL;
        } else {
            *entry_b_out = entry->data_f;
        }
        break;
    }

    if (entry->flags_a == INVALID_IDX_U8) {
        *entry_a_out = NULL;
    } else {
        *entry_a_out = entry->data_a;
    }
    if (entry->flags_b == INVALID_IDX_U8) {
        *entry_b_out = NULL;
    } else {
        *entry_b_out = entry->data_b;
    }
}

static __inline__ u32 get_flag_id(s32 encoded_id) {
    if (encoded_id != 0 && (encoded_id & INVALID_IDX_U16) != INVALID_IDX_U16) {
        if ((encoded_id >> 16) == 2) {
            return encoded_id & 0x7F;
        }
        return (encoded_id & 0x7F) + 0x80;
    }
    return 0;
}

static __inline__ s32 check_flag(u32 flag_id) {
    if (flag_id >= 1 && flag_id < 0x80) {
        return (g_script_flags[(flag_id >> 5) & 3] & (1 << (flag_id & 0x1F))) != 0;
    }
    return ai_difficulty_to_index(flag_id - 0x80);
}

s32 hud_radar_medal_check(u32 hangar_idx) {

    RadarMedalEntry *entry;
    u32 flag_id;

    if (hangar_idx < g_hud_radar_entry_count) {
        entry = &((RadarMedalEntry *)g_hud_radar_entries)[hangar_idx];
        if (F5_PTR_GET(entry->ptr, RadarMedalFlagInfo) != NULL) {
            flag_id = get_flag_id(F5_PTR_GET(entry->ptr, RadarMedalFlagInfo)->id);
            if (flag_id != 0 && check_flag(flag_id) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

s32 hud_radar_medal_tier(s32 craft_type) {

    u8 max_level;
    u8 cur_level;

    if (g_hud_radar_enabled != 0) {
        return 1;
    }
    if ((((RadarMedalGameContext *)g_game_ctx)->flags & GAME_OPT_CHEAT_UNLOCK_ALL_CRAFT) && (craft_type != CRAFT_AAT_TANK) && (craft_type != CRAFT_SITH_INFILTRATOR) && (craft_type != CRAFT_SWAMP_SPEEDER)) {
        return 1;
    }
    cur_level = g_current_level_id;
    max_level = ((RadarMedalGameContext *)g_game_ctx)->slot;
    if (cur_level < max_level) {
        switch (craft_type) {
        case CRAFT_FLASH_SPEEDER:
            return 1;
        case CRAFT_STAP:
            if (max_level >= 3) {
                return 1;
            }
            break;
        case CRAFT_AAT_TANK:
            if (((RadarMedalGameContext *)g_game_ctx)->flags & GAME_OPT_CHEAT_UNLOCK_AAT_TANK) {
                return 1;
            }
            return medal_has_min_tier_up_to(MEDAL_PLATINUM, 0x13, ((RadarMedalGameContext *)g_game_ctx)->data, craft_type) != 0;
        case CRAFT_POLICE_CRUISER:
            if (max_level >= 3) {
                return 1;
            }
            break;
        case CRAFT_GIAN_SPEEDER:
            if (max_level >= 0xF) {
                return 1;
            }
            break;
        case CRAFT_NABOO_BOMBER:
            if (max_level >= 0xE) {
                return 1;
            }
            break;
        case CRAFT_N1_STARFIGHTER:
            if (max_level >= 7) {
                return 1;
            }
            break;
        case CRAFT_SWAMP_SPEEDER:
            if (((RadarMedalGameContext *)g_game_ctx)->flags & GAME_OPT_CHEAT_UNLOCK_SWAMP_SPEEDER) {
                return 1;
            }
            return medal_has_min_tier_up_to(MEDAL_PLATINUM, 0x13, ((RadarMedalGameContext *)g_game_ctx)->data, craft_type) != 0;
        case CRAFT_TF_GUNBOAT:
            if (max_level >= 9) {
                return 1;
            }
            break;
        case CRAFT_SITH_INFILTRATOR:
            if (((RadarMedalGameContext *)g_game_ctx)->flags & GAME_OPT_CHEAT_UNLOCK_SITH_INFILTRATOR) {
                return 1;
            }
            return medal_has_min_tier_up_to(MEDAL_GOLD, 0x12, ((RadarMedalGameContext *)g_game_ctx)->data, craft_type) != 0;
        }
    }
    return 0;
}

s32 hud_radar_slot_select(s32 craft_type) {

    if ((g_current_level_id != LEVEL_GLACIAL_GRAVE) || (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)) {
        if (craft_type == F5_PTR(RadarPlayerState, g_player_ship)->state) {
            return 1;
        }
        if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
            if (((k_hud_radar_medal_mask_c[g_current_level_id - 1] >> craft_type) & 1) && (hud_radar_medal_tier(craft_type) != 0)) {
                return 1;
            }
            goto check_default;
        }
    }
    if (((k_hud_radar_medal_mask_b[g_current_level_id - 1] >> craft_type) & 1) && (hud_radar_medal_tier(craft_type) != 0)) {
        return 1;
    }
    if ((k_hud_radar_medal_mask_a[g_current_level_id - 1] >> craft_type) & 1) {
        return 1;
    }
check_default:
    if (((g_current_level_id != LEVEL_GLACIAL_GRAVE) || (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)) && (k_level_default_craft[g_current_level_id] == craft_type)) {
        return 1;
    }
    return 0;
}

static __inline__ u32 get_slot(s32 craft_type) {

    if ((((RadarCraftGameFlags *)g_game_ctx)->flags & GAME_OPT_CHEAT_SECRET_CAR) && (craft_type == CRAFT_GIAN_SPEEDER)) {
        if (g_current_level_id == LEVEL_HUTTS_RETREAT) {
            return k_player_craft_rcar_cnd_model;
        }
        return k_player_craft_rcar_model;
    }
    return k_player_craft_model_names[craft_type];
}

void hud_radar_model_init(RadarLightSetup *hangar, RadarModelSlot *model) {

    PadVec3f rot_quat;
    PadVec3f model_offset;
    f32 scale;
    f32 norm_scale;
    RadarModelInstance *sub;
    RadarModelTransform *inner;
    Vec3f *pos_out;
    s32 craft_type;

    craft_type = model->type;
    model_asset_load_by_name(get_slot(craft_type), craft_type);
    sub = hob_inst_create(get_slot(model->type), 0);
    inner = F5_PTR_GET(sub->inner, RadarModelTransform);
    model->scale2 = inner->scale * 0.008f;
    norm_scale = model->scale2 * (3.0f / (sqrtf(inner->scale_z) * model->scale2));
    F5_PTR_SET(model->sub, RadarModelInstance, sub);
    model->scale2 = norm_scale;
    if (model->type == CRAFT_STAP) {
        model->scale2 = norm_scale * 0.8f;
    }
    model->scale = F5_PTR_GET(F5_PTR_GET(model->sub, RadarModelInstance)->inner, RadarModelTransform)->scale_y * model->scale2;
    model_set_light_list_recursive(F5_PTR_GET(model->sub, RadarModelInstance)->data, &hangar->light_a);
    quat_from_cardinal_axis_angle(&rot_quat, AXIS_Y, model->flags);
    pos_out = &model->pos;
    quat_rotate_vector(&rot_quat, ((Vec3f *)k_hud_radar_camera_offset), pos_out);
    model_offset.v = F5_PTR_GET(F5_PTR_GET(model->sub, RadarModelInstance)->inner, RadarModelTransform)->pos;
    scale = model->scale2;
    model_offset.v.x *= scale;
    model_offset.v.y *= scale;
    model_offset.v.z *= scale;
    model->pos.x -= model_offset.v.x;
    pos_out->y -= model_offset.v.y;
    pos_out->z -= model_offset.v.z;
}

static __inline__ void vec_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void vec_normalize(Vec3f *v) {
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

u32 hud_radar_light_setup(RadarLightSetup *hangar) {

    Mat40 hangar_mtx;
    PaddedVec3f rot_light_dir;
    RadarLight *ambient_light = &hangar->light_a;
    RadarLight *dir_light = &hangar->light_b;
    s32 slot = 1;
    s32 saved_slot = 0;
    u32 craft_idx;
    u8 active_craft;

    ambient_light->r = 0.2f;
    ambient_light->g = 0.2f;
    ambient_light->b = 0.2f;
    hangar->count = 0;
    ambient_light->enabled = 0;
    dir_light->enabled = 1;
    vec_set(&hangar->light_b.dir, 1.0f, 1.0f, -1.0f);
    vec_normalize(&hangar->light_b.dir);
    F5_PTR_SET(hangar->light_a.next, struct RadarLight, dir_light);
    F5_PTR_SET(hangar->light_b.next, struct RadarLight, NULL);
    dir_light->intensity = 10000.0f;
    dir_light->r = 1.0f;
    dir_light->g = 1.0f;
    dir_light->b = 1.0f;

    if (!(g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)) {
        pose_to_mtx34_scaled(&hangar_mtx, hangar, 1.0f);
        math_scalar_util_4(&hangar_mtx, &hangar->light_b.dir, &rot_light_dir);
        rot_light_dir.v.y = -rot_light_dir.v.y;
        dir_light->dir = rot_light_dir.v;
    }

    if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
        active_craft = F5_U32_B3(&F5_PTR(RadarPlayerState, g_player_ship)->state);
    } else {
        active_craft = k_hud_radar_level_flags[g_current_level_id];
    }

    for (craft_idx = 1; craft_idx < 12; craft_idx++) {
        if (hud_radar_slot_select(craft_idx) != 0) {
            if (craft_idx == active_craft) {
                saved_slot = slot;
                slot = 0;
            }
            hangar->slots[slot].index = craft_idx;
            if (slot == 0) {
                hangar->slots[0].angle = 0.0f;
                hud_radar_model_init(hangar, &hangar->slots[0]);
            } else {
                hangar->slots[slot].state = 0;
                hangar->slots[slot].flags = 0;
            }
            hangar->count++;
            if (craft_idx == active_craft) {
                slot = saved_slot;
            } else {
                slot++;
            }
        }
    }

    if (hangar->count != 0) {
        f32 step = 360.0f / (f32)hangar->count;
        f32 angle = 0.0f;
        for (craft_idx = 0; craft_idx < hangar->count; craft_idx++) {
            hangar->slots[craft_idx].angle = angle;
            angle += step;
        }
    }

    hangar->active = 1;
    return hangar->count;
}

void hud_radar_speech_update(f32 dt) {

    RadarSpeechEntry *entry;

    g_hud_radar_fade_timer -= dt;
    entry = &((RadarSpeechEntry *)g_hud_radar_entries)[g_hud_radar_current_entry];
    if (g_hud_radar_fade_timer < 0.0f) {
        if (k_hud_radar_speech_ids[entry->subs[entry->index].index] != 0) {
            speech_queue_front(k_hud_radar_speech_ids[entry->subs[entry->index].index] - 1, 0x73, 0.0f, RADAR_SPEECH_FLAG_PAUSED);
        }
        g_hud_radar_fade_timer = 30.0f;
    }
    speech_update(dt);
}

static __inline__ void zero_vec3(Vec3f *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

void hud_radar_pose_init(RadarPoseInitArgs *pose) {

    RadarPoseSlot *slot = &((RadarPoseSlot *)g_hud_radar_entries)[g_hud_radar_entry_count++];
    u32 item_idx;

    if (pose != NULL) {
        pose_set_euler(&slot->mat, pose->scale, pose->scale_x, pose->scale_y);
        slot->mat.pos = pose->pos;
        slot->mat.pos_d.x = slot->mat.pos_d.y = slot->mat.pos_d.z = 0.0f;
        F5_PTR_SET(slot->ptr, void, pose);
        slot->index = 0;
    } else {
        F5_PTR_SET(slot->ptr, void, NULL);
        slot->mat = (*(RadarMat30 *)g_cam_orbit_target_pose);
        slot->index = 0;
        hud_radar_flames_bind();
    }
    for (item_idx = 0; item_idx < 12; item_idx++) {
        slot->items[item_idx].flags = 0;
        F5_PTR_SET(slot->items[item_idx].obj, void, NULL);
        zero_vec3(&slot->items[item_idx].pos);
    }
    slot->state = 0;
    slot->count = 0;
    slot->index_a = 0;
    slot->index_b = 0;
    slot->flags |= 1;
}

void hud_radar_assets_init(void) {

    s32 is_hi_res;
    f32 scale;
    s16 w;
    s16 h;
    u32 slot_idx;
    f32 sx;
    f32 sy;
    f32 text_scale_norm;

    is_hi_res = 0;
    if (g_is_low_ram_4mb == 0) {
        is_hi_res = 1;
        g_hud_radar_text_scale = 40.0f;
    } else {
        g_hud_radar_text_scale = 16.0f;
    }
    scale = ((f32)g_screen_height) / 448.0f;
    if (g_is_low_ram_4mb != 0) {
        w = 4;
        h = 8;
    } else {
        w = 8;
        h = 16;
    }
    g_hud_radar_text_slots[0].type = is_hi_res;
    g_hud_radar_text_slots[0].scale_x = scale * -124.0f;
    text_scale_norm = (40.0f / g_hud_radar_text_scale) * scale;
    g_hud_radar_text_slots[0].scale_z = text_scale_norm * 0.8f;
    g_hud_radar_text_slots[0].scale_y = text_scale_norm * 0.8f;
    g_hud_radar_text_slots[0].color = g_hangar_color;
    g_hud_radar_text_slots[0].w = w;
    g_hud_radar_text_slots[0].h = h;
    g_hud_radar_text_slots[1].type = is_hi_res;
    g_hud_radar_text_slots[1].scale_x = scale * 102.0f;
    g_hud_radar_text_slots[1].scale_z = text_scale_norm * 0.7f;
    g_hud_radar_text_slots[1].scale_y = text_scale_norm * 0.7f;
    g_hud_radar_text_slots[1].w = w;
    g_hud_radar_text_slots[1].h = h;
    for (slot_idx = 2; slot_idx < 5; slot_idx++) {
        g_hud_radar_text_slots[slot_idx].type = 0;
        g_hud_radar_text_slots[slot_idx].scale_y = (g_is_low_ram_4mb != 0) ? ((scale * 1.7f) * 0.8f) : (scale * 0.8f);
        g_hud_radar_text_slots[slot_idx].scale_z = (g_is_low_ram_4mb != 0) ? ((scale * 1.2f) * 0.8f) : (scale * 0.8f);
        g_hud_radar_text_slots[slot_idx].scale_x = ((scale * 124.0f) + (((g_hud_radar_text_slots[slot_idx].scale_z * 16.0f) + (scale * 4.0f)) * ((f32)(slot_idx - 2)))) + (scale * 4.0f);
        g_hud_radar_text_slots[slot_idx].w = w;
        g_hud_radar_text_slots[slot_idx].h = h;
    }

    g_hud_radar_arrow_tex = tex_load_single("theeds/arrow", "arrow", 0);
    g_hud_radar_arrow_hi_texture = tex_load_single("theeds/arrowhi", "arrowhi", 0);
    {
        s32 arrow_render_flags = 0x02400003;
        f32 base_scale;
        sx = ((f32)boot_display_dim_get_s16(0)) / 400.0f;
        sy = ((f32)boot_display_dim_get_s16(1)) / 448.0f;
        F5_PTR_SET(((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->obj, void, ((RadarArrowSprite *)g_hud_radar_arrow_sprite_b));
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->w = 1;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->h = 1;
        F5_PTR_SET(((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->text, s16, &g_hud_radar_arrow_tex);
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->render_state = 0x02402003;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->scale = 0.0f;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->scale_y = 0.0f;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->flags = 0;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->alpha2 = 0xFF;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->flags2 = 0xFF;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->color = 0xFF;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->pos_x = sx;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->alpha = 0xFF;
        F5_PTR_SET(((RadarArrowSprite *)g_hud_radar_arrow_sprite_b)->obj, void, (void *)0);
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_b)->w = 1;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_b)->h = 1;
        F5_PTR_SET(((RadarArrowSprite *)g_hud_radar_arrow_sprite_b)->text, s16, &g_hud_radar_arrow_tex);
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_b)->render_state = arrow_render_flags;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_b)->flags = 0;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_b)->pos_x = sx;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_b)->alpha2 = 0xFF;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_b)->flags2 = 0xFF;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->pos_y = sy;
        {
            f32 init_x = ((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->scale;
            ((RadarArrowSprite *)g_hud_radar_arrow_sprite_b)->scale_y = init_x;
            ((RadarArrowSprite *)g_hud_radar_arrow_sprite_b)->pos_y = sy;
            ((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->scale = sx * init_x;
            ((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->scale_x = ((RadarArrowSprite *)g_hud_radar_arrow_sprite_a)->scale_x * sy;
            ((RadarArrowSprite *)g_hud_radar_arrow_sprite_b)->scale = sx * init_x;
        }
        base_scale = g_hud_radar_text_scale;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_b)->scale_x = (g_hud_radar_text_slots[1].scale_x - ((base_scale * 0.7f) * ((40.0f / base_scale) * scale))) * sy;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_b)->color = 0xFF;
        ((RadarArrowSprite *)g_hud_radar_arrow_sprite_b)->alpha = 0xFF;
    }
}

void hud_radar_models_load(void) {

    u32 entry_idx;
    s32 hp_idx;
    RadarMapModel *temp_model = NULL;

    for (entry_idx = 0; entry_idx < g_map_obj_count; entry_idx++) {
        if (F5_PTR_IDX_LOAD(F5_PTR_GET(g_map_obj_defs, void), entry_idx, RadarMapObject)->id == RADAR_HANGAR_MAP_OBJ_ID) {
            hud_radar_pose_init(F5_PTR_IDX_LOAD(F5_PTR_GET(g_map_obj_defs, void), entry_idx, RadarMapObject));
        }
    }
    for (entry_idx = 0; entry_idx < g_hud_radar_entry_count; entry_idx++) {
        RadarMapEntry *entry = &((RadarMapEntry *)g_hud_radar_entries)[entry_idx];

        if (F5_PTR_GET(entry->model, RadarMapModel) == NULL) {
            temp_model = hob_inst_create(F5_PTR_GET(entry->def, RadarMapDefinition)->model, 0);
            F5_PTR_SET(entry->model, RadarMapModel, temp_model);
            pose_to_mtx34_scaled(temp_model->data, entry, F5_PTR_GET(temp_model->info, RadarMapModelInfo)->scale * F5_PTR_GET(entry->def, RadarMapDefinition)->scale);
        }
        if (hob_inst_get_hardpoint_count(F5_PTR_GET(entry->model, RadarMapModel), "enta1", &hp_idx) != 0) {
            entry->groups[0].ids[0] = (u8)hp_idx;
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(entry->model, RadarMapModel), 0, 0, &hp_idx, entry->groups[0].data[0], 0, 0);
        } else {
            entry->groups[0].ids[0] = INVALID_IDX_U8;
        }
        if (hob_inst_get_hardpoint_count(F5_PTR_GET(entry->model, RadarMapModel), "enta2", &hp_idx) != 0) {
            entry->groups[0].ids[1] = (u8)hp_idx;
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(entry->model, RadarMapModel), 0, 0, &hp_idx, entry->groups[0].data[1], 0, 0);
        } else {
            entry->groups[0].ids[1] = INVALID_IDX_U8;
        }
        if (hob_inst_get_hardpoint_count(F5_PTR_GET(entry->model, RadarMapModel), "entg1", &hp_idx) != 0) {
            entry->groups[1].ids[0] = (u8)hp_idx;
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(entry->model, RadarMapModel), 0, 0, &hp_idx, entry->groups[1].data[0], 0, 0);
        } else {
            entry->groups[1].ids[0] = INVALID_IDX_U8;
        }
        if (hob_inst_get_hardpoint_count(F5_PTR_GET(entry->model, RadarMapModel), "entg2", &hp_idx) != 0) {
            entry->groups[1].ids[1] = (u8)hp_idx;
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(entry->model, RadarMapModel), 0, 0, &hp_idx, entry->groups[1].data[1], 0, 0);
        } else {
            entry->groups[1].ids[1] = INVALID_IDX_U8;
        }
        if (hob_inst_get_hardpoint_count(F5_PTR_GET(entry->model, RadarMapModel), "entw1", &hp_idx) != 0) {
            entry->groups[2].ids[0] = (u8)hp_idx;
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(entry->model, RadarMapModel), 0, 0, &hp_idx, entry->groups[2].data[0], 0, 0);
        } else {
            entry->groups[2].ids[0] = INVALID_IDX_U8;
        }
        if (hob_inst_get_hardpoint_count(F5_PTR_GET(entry->model, RadarMapModel), "entw2", &hp_idx) != 0) {
            entry->groups[2].ids[1] = (u8)hp_idx;
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(entry->model, RadarMapModel), 0, 0, &hp_idx, entry->groups[2].data[1], 0, 0);
        } else {
            entry->groups[2].ids[1] = INVALID_IDX_U8;
        }
        if (temp_model != NULL) {
            hob_inst_destroy(temp_model);
            temp_model = NULL;
            F5_PTR_SET(entry->model, RadarMapModel, NULL);
        }
    }
}

void hud_radar_level_exit(s32 hangar_idx, u8 hangar_type, s32 is_interior) {

    RadarMapEntry *entry;
    u32 slot_idx;
    f32 letterbox_y;
    char *primary_wpn_str;

    if (g_mission_flags & MISSION_FLAG_HANGAR_ACTIVE) {
        return;
    }
    g_mission_flags |= (MISSION_FLAG_HANGAR_ACTIVE | MISSION_FLAG_PAUSED);
    if (is_interior != 0) {
        Vec3f *player_pos = (Vec3f *) F5_PTR_GET(F5_PTR_GET(((RadarPlayerCraftManager *)g_player_craft_mgr)->ctx, RadarPlayerCraftContext)->player, RadarPlayerCraft);
        (*(Vec3f *)g_cam_orbit_target_pose) = *player_pos;
        g_mission_flags |= MISSION_FLAG_HANGAR_INTERIOR;
        hud_radar_pose_init(NULL);
        hangar_idx = g_hud_radar_entry_count - 1;
        camera_enter_orbit_mode(0, F5_PTR_GET(F5_PTR_GET(((RadarPlayerCraftManager *)g_player_craft_mgr)->ctx, RadarPlayerCraftContext)->player, RadarPlayerCraft)->orbit_angle, ((Vec3f *)g_cam_orbit_target_pose));
        sound_push_song_group(0x31);
        sound_load_song_data(0x31);
    } else {
        g_mission_flags &= ~MISSION_FLAG_HANGAR_INTERIOR;
    }

    g_hud_radar_current_entry = hangar_idx;
    g_hud_radar_current_type = hangar_type;
    entry = &((RadarMapEntry *)g_hud_radar_entries)[hangar_idx];
    for (slot_idx = 0; slot_idx < 12; slot_idx++) {
        entry->items[slot_idx].model = 0;
        entry->items[slot_idx].scale = 0;
    }
    entry->items[11].index = 0;
    entry->index_a = 0;
    entry->index_b = 0;
    entry->active_b = 0;
    entry->active_a = 0;
    g_hud_radar_letterbox_target = 0;
    entry->angle = 180.0f;

    {
        f32 view_h = (f32) ((screen_get_height() * 0xAA) / 224);
        letterbox_y = ((f32) screen_get_height() - view_h) * 0.5f;
        g_hud_radar_letterbox_target = letterbox_y;
        cutscene_letterbox_set_target(letterbox_y);
    }

    if ((*(u16 *)g_pad_slots) & A_BUTTON) {
        g_hud_radar_hangar_flag_a = 1;
    } else {
        g_hud_radar_hangar_flag_a = 0;
    }
    if ((*(u16 *)g_pad_slots) & B_BUTTON) {
        g_hud_radar_hangar_flag_b = 1;
    } else {
        g_hud_radar_hangar_flag_b = 0;
    }

    hud_radar_state_read();
    hud_target_visibility();
    ui_text_slots_alloc(5, g_hud_radar_text_slots);
    ui_text_layout(0, string_table_get(0x45), 1.0f, -1);

    sprintf(g_hud_radar_text_buffer, k_str_s_2, string_table_get(k_hud_radar_vehicle_name_ids[F5_PTR_GET(((RadarPlayerCraftManager *)g_player_craft_mgr)->ctx, RadarPlayerCraftContext)->state]));
    ui_text_layout(1, g_hud_radar_text_buffer, 1.0f, -1);

    if (((RadarMissionFlags *)g_game_ctx)->flags & UPGRADE_ADV_BLASTER) {
        primary_wpn_str = string_table_get(0x32);
    } else {
        primary_wpn_str = string_table_get(0x25);
    }
    sprintf(g_hud_radar_text_buffer, k_str_s_s_2, string_table_get(0x20), primary_wpn_str);
    ui_text_layout(2, g_hud_radar_text_buffer, 1.0f, -1);

    {
        char *secondary_wpn_str;
        switch (k_craft_secondary_weapons[F5_PTR_GET(((RadarPlayerCraftManager *)g_player_craft_mgr)->ctx, RadarPlayerCraftContext)->state]) {
        case SEC_WPN_TORPEDO:
            if (((RadarMissionFlags *)g_game_ctx)->flags & UPGRADE_ADV_TORPEDO) {
                secondary_wpn_str = string_table_get(0x29);
            } else if (((RadarMissionFlags *)g_game_ctx)->flags & UPGRADE_HOMING_TORPEDO) {
                secondary_wpn_str = string_table_get(0x33);
            } else {
                secondary_wpn_str = string_table_get(0x28);
            }
            break;
        case SEC_WPN_STAP_CHARGE:
            secondary_wpn_str = string_table_get(0x26);
            break;
        case SEC_WPN_MISSILE:
            if (((RadarMissionFlags *)g_game_ctx)->flags & UPGRADE_HOMING_MISSILE) {
                secondary_wpn_str = string_table_get(0x2E);
            } else if (((RadarMissionFlags *)g_game_ctx)->flags & UPGRADE_ADV_MISSILE) {
                secondary_wpn_str = string_table_get(0x2D);
            } else if (((RadarMissionFlags *)g_game_ctx)->flags & UPGRADE_CLUSTER_MISSILE) {
                secondary_wpn_str = string_table_get(0x34);
            } else {
                secondary_wpn_str = string_table_get(0x2B);
            }
            break;
        case SEC_WPN_CLUSTER_BOMB:
            if (((RadarMissionFlags *)g_game_ctx)->flags & UPGRADE_ADV_BOMBS) {
                secondary_wpn_str = string_table_get(0x36);
            } else {
                secondary_wpn_str = string_table_get(0x2F);
            }
            break;
        case SEC_WPN_BOMB:
            if (((RadarMissionFlags *)g_game_ctx)->flags & UPGRADE_ADV_BOMBS) {
                secondary_wpn_str = string_table_get(0x35);
            } else {
                secondary_wpn_str = string_table_get(0x2A);
            }
            break;
        default:
            secondary_wpn_str = string_table_get(0x30);
            break;
        }
        sprintf(g_hud_radar_text_buffer, k_str_s_s_2, string_table_get(0x21), secondary_wpn_str);
    }
    ui_text_layout(3, g_hud_radar_text_buffer, 1.0f, -1);

    {
        s32 award_idx = g_mission_outcome.hud - 1;
        if ((((RadarMissionFlags *)g_game_ctx)->flags & UPGRADE_ADV_SHIELDS) && award_idx != 7) {
            sprintf(g_hud_radar_text_buffer, k_str_s_3, string_table_get(0x31));
        } else {
            sprintf(g_hud_radar_text_buffer, k_hud_radar_text_format_empty);
        }
    }
    ui_text_layout(4, g_hud_radar_text_buffer, 1.0f, -1);

    g_hud_radar_anim_duration = 1.0f;
    sndPauseVolume(0, 0x1F4, 0xFE);
    speech_fade_out_and_lock();
    speech_unlock();
    sndFXAssignVolGroup2FXId(0x59, 0xA);
    sndFXAssignVolGroup2FXId(0x5A, 0xA);
    sndVolume(0x7F, 0, 0xA);
    music_play_stinger(0x31, 1, 0x5F);
    craft_pad_rumble_stop(((RadarPlayerCraftManager *)g_player_craft_mgr), 0);
    pad_controllers_reset_all();
    g_hud_radar_flag_a = 1;
    g_hud_radar_fade_timer = 1.0f;
    g_hud_radar_pulse_t = 0.0f;
    g_hud_radar_pulse_active = 0;
    g_hud_radar_delay_count = 0;
    g_hud_radar_countdown = 0.0f;
    if (g_is_indoor_sector_level != 0 || g_has_heightmap_terrain != 0) {
        g_hud_radar_screen_mode = HANGAR_MODE_INTRO;
    } else {
        g_hud_radar_screen_mode = HANGAR_MODE_SELECT;
    }
}

void hud_radar_vehicle_update(void) {

    u32 hangar_model;
    u32 slot_idx;
    RadarVehicleEntry *entry;

    entry = &((RadarVehicleEntry *)g_hud_radar_entries)[g_hud_radar_current_entry];
    for (slot_idx = 0; slot_idx < entry->u.f.count; slot_idx++) {
        if (entry->u.f.subs[slot_idx].scale != 0) {
            entry->u.f.subs[slot_idx].scale = 0;
        }
        if (entry->u.f.subs[slot_idx].model != 0) {
            hob_inst_destroy(entry->u.f.subs[slot_idx].model);
            entry->u.f.subs[slot_idx].model = 0;
        }
    }
    if (!(g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) || (level_is_exiting() == 0)) {
        player_craft_swap_vehicle(((u8 *)g_player_craft_mgr), 0, entry->u.vehicles[entry->index_b].craft_type);
    }
    if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
        hangar_model = entry->u.f.model;
        if (hangar_model != 0) {
            hob_inst_destroy(hangar_model);
        }
        hud_radar_flames_destroy();
        g_frame_dt = 0.0f;
        g_hud_radar_entry_count--;
        g_time_scale = 0.5f;
    }
    g_hud_radar_letterbox_target = 0.0f;
    g_hud_radar_current_entry = 0;
    g_mission_flags &= ~MISSION_FLAG_HANGAR_ACTIVE;
    g_mission_flags &= ~MISSION_FLAG_PAUSED;
    g_mission_flags &= ~MISSION_FLAG_HANGAR_INTERIOR;
    cutscene_letterbox_set_target(g_hud_radar_letterbox_target);
    hud_radar_state_write();
    ui_text_slots_free();
    music_stop_stinger();
    if (level_is_exiting() == 0) {
        sndFXAssignVolGroup2FXId(0x59, 0xFE);
        sndFXAssignVolGroup2FXId(0x5A, 0xFE);
        sndPauseVolume(0x7F, 0x1F4, 0xFE);
        speech_fade_out_and_lock();
        speech_unlock();
        pad_record_flags_clear_by_channel(0);
    } else {
        sndVolume(0, 0x1F4, INVALID_IDX_U8);
        speech_fade_out_and_lock();
    }
    g_hud_radar_screen_mode = HANGAR_MODE_IDLE;
}

static __inline__ u16 get_veh_name_id(s32 tidx) {
    return k_hud_radar_vehicle_name_ids[tidx];
}

static __inline__ u8 get_veh_weapon_kind(s32 tidx) {
    return k_craft_secondary_weapons[tidx];
}

static __inline__ f32 round_f32(f32 x) {
    return (f32)((x >= 0.0f) ? (s32)((f64)x + 0.5) : -(s32)(0.5 - (f64)x));
}

static __inline__ char *get_secondary_weapon_str(u8 kind) {

    switch (kind) {
    case SEC_WPN_TORPEDO: {
        u16 up = ((SaveData *)g_game_ctx)->upgrades;
        if (up & UPGRADE_ADV_TORPEDO) {
            return string_table_get(0x29);
        }
        if (up & UPGRADE_HOMING_TORPEDO) {
            return string_table_get(0x33);
        }
        return string_table_get(0x28);
    }
    case SEC_WPN_STAP_CHARGE:
        return string_table_get(0x26);
    case SEC_WPN_MISSILE: {
        u16 up = ((SaveData *)g_game_ctx)->upgrades;
        if (up & UPGRADE_HOMING_MISSILE) {
            return string_table_get(0x2E);
        }
        if (up & UPGRADE_ADV_MISSILE) {
            return string_table_get(0x2D);
        }
        if (up & UPGRADE_CLUSTER_MISSILE) {
            return string_table_get(0x34);
        }
        return string_table_get(0x2B);
    }
    case SEC_WPN_CLUSTER_BOMB:
        if (((SaveData *)g_game_ctx)->upgrades & UPGRADE_ADV_BOMBS) {
            return string_table_get(0x36);
        }
        return string_table_get(0x2F);
    case SEC_WPN_BOMB:
        if (((SaveData *)g_game_ctx)->upgrades & UPGRADE_ADV_BOMBS) {
            return string_table_get(0x35);
        }
        return string_table_get(0x2A);
    default:
        return string_table_get(0x30);
    }
}

static __inline__ f32 read_axis(PadState *pad, AxisCfg *cfg) {
    f32 axis_val;
    if (g_game_paused != 0 || pad->connected != RADAR_PAD_CONNECTED) {
        return 0.0f;
    }
    axis_val = 0.0f;
    if (cfg->btnNeg != 0 && (pad->btns & cfg->btnNeg)) {
        axis_val = 0.0f - cfg->digitalVal;
    }
    if (cfg->btnPos != 0 && (pad->btns & cfg->btnPos)) {
        axis_val += cfg->digitalVal;
    }
    if (cfg->axis != 0) {
        if (cfg->axis == F5_PAD_AXIS_X) {
            s8 sx = pad->stickX;
            f32 deadzone = hud_radar_empty_a(cfg) * 128.0f;
            f32 raw = (f32)sx;
            f32 norm;
            if (fabsf(raw) <= deadzone) {
                norm = 0.0f;
            } else if (raw < 0.0f) {
                raw = (raw + deadzone) / ((127.0f - deadzone) * 0.6f);
                norm = (raw < -1.0f) ? -1.0f : raw;
            } else {
                raw = (raw - deadzone) / ((127.0f - deadzone) * 0.6f);
                norm = (raw > 1.0f) ? 1.0f : raw;
            }
            if (norm != 0.0f) {
                if (fabsf(norm) < 0.55f) {
                    norm *= 0.8f;
                }
                norm = norm * fabsf(norm);
                axis_val += norm * hud_radar_empty_c(cfg);
            }
        } else if (cfg->axis == F5_PAD_AXIS_Y) {
            s8 sy = pad->stickY;
            f32 deadzone = hud_radar_empty_b(cfg) * 128.0f;
            f32 raw = (f32)sy;
            f32 norm;
            if (fabsf(raw) <= deadzone) {
                norm = 0.0f;
            } else if (raw < 0.0f) {
                raw = (raw + deadzone) / ((127.0f - deadzone) * 0.6f);
                norm = (raw < -1.0f) ? -1.0f : raw;
            } else {
                raw = (raw - deadzone) / ((127.0f - deadzone) * 0.6f);
                norm = (raw > 1.0f) ? 1.0f : raw;
            }
            if (norm != 0.0f) {
                if (fabsf(norm) < 0.55f) {
                    norm *= 0.8f;
                }
                norm = norm * fabsf(norm);
                axis_val += norm * hud_radar_empty_d(cfg);
            }
        }
    }
    return axis_val;
}

void hud_radar_update(f32 *dt) {

    if (g_hud_radar_delay_count != 0) {
        if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
            if (level_is_exiting() != 0) {
                g_hud_radar_countdown -= *dt;
                if (g_hud_radar_countdown > 0.0f) {
                    return;
                }
            }
        }
        if (--g_hud_radar_delay_count == 0) {
            hud_radar_vehicle_update();
        }
        return;
    }

    if ((g_mission_flags & (MISSION_FLAG_HANGAR_ACTIVE | MISSION_FLAG_SLOWMO_HOLD)) == MISSION_FLAG_HANGAR_ACTIVE) {
        HangarEntry *entry = &((HangarEntry *)g_hud_radar_entries)[g_hud_radar_current_entry];

        if (camera_is_orbit_settled(0) == 0 && !(g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)) {
            goto hud_radar_update_camera;
        }
        if (entry->initialized == 0) {
                char *primary_wpn_str;
                char *secondary_wpn_str;
                s32 level_idx;

                if (F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(((GameState *)g_player_craft_mgr)->player, PlayerObj)->sub, RadarShipSub)->thruster, void) != NULL) {
                    craft_thruster_fx_destroy(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(((GameState *)g_player_craft_mgr)->player, PlayerObj)->sub, RadarShipSub)->thruster, void));
                    F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(((GameState *)g_player_craft_mgr)->player, PlayerObj)->sub, RadarShipSub)->thruster, void, NULL);
                }
                if (F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(((GameState *)g_player_craft_mgr)->player, PlayerObj)->sub, RadarShipSub)->model, void) != NULL) {
                    hob_inst_destroy(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(((GameState *)g_player_craft_mgr)->player, PlayerObj)->sub, RadarShipSub)->model, void));
                    F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(((GameState *)g_player_craft_mgr)->player, PlayerObj)->sub, RadarShipSub)->model, void, NULL);
                    actor_get_entry(((GameState *)g_player_craft_mgr)->playerId)->flags = 0;
                }
                if (F5_PTR_GET(F5_PTR_GET(((GameState *)g_player_craft_mgr)->player, PlayerObj)->sub, RadarShipSub)->emitter_active != 0) {
                    sndRemoveEmitter(F5_PTR_GET(F5_PTR_GET(((GameState *)g_player_craft_mgr)->player, PlayerObj)->sub, RadarShipSub)->emitter);
                    F5_PTR_GET(F5_PTR_GET(((GameState *)g_player_craft_mgr)->player, PlayerObj)->sub, RadarShipSub)->emitter_active = 0;
                }
                hud_radar_light_setup(entry);
                g_hud_radar_fade_timer = 1.0f;

                sprintf(g_hud_radar_text_buffer, k_str_s_2, string_table_get(k_hud_radar_vehicle_name_ids[entry->vehicles[0].typeIdx]));
                ui_text_layout(1, g_hud_radar_text_buffer, 1.0f, -1);

                if (((SaveData *)g_game_ctx)->upgrades & UPGRADE_ADV_BLASTER) {
                    primary_wpn_str = string_table_get(0x32);
                } else {
                    primary_wpn_str = string_table_get(0x25);
                }
                sprintf(g_hud_radar_text_buffer, k_str_s_s_2, string_table_get(0x20), primary_wpn_str);
                ui_text_layout(2, g_hud_radar_text_buffer, 1.0f, -1);

                secondary_wpn_str = get_secondary_weapon_str(k_craft_secondary_weapons[entry->vehicles[0].typeIdx]);
                sprintf(g_hud_radar_text_buffer, k_str_s_s_2, string_table_get(0x21), secondary_wpn_str);
                ui_text_layout(3, g_hud_radar_text_buffer, 1.0f, -1);

                level_idx = g_hud_radar_level_index - 1;
                if ((((SaveData *)g_game_ctx)->upgrades & UPGRADE_ADV_SHIELDS) && level_idx != 7) {
                    sprintf(g_hud_radar_text_buffer, k_str_s_3, string_table_get(0x31));
                } else {
                    sprintf(g_hud_radar_text_buffer, k_hud_radar_text_format_empty);
                }
                ui_text_layout(4, g_hud_radar_text_buffer, 1.0f, -1);

                if (entry->numVehicles >= 2U) {
                    TextSlot *title_slot = F5_PTR_GET(F5_PTR(TextSystem, g_ui_text_slots)->slot1, TextSlot);
                    s32 screen_h = g_screen_height;
                    f32 scaled_text_h = g_hud_radar_text_scale * 0.7f;
                    f32 height_ratio = (f32)screen_h / 448.0f;
                    f32 arrow_y = g_hud_radar_text_y - (scaled_text_h * ((40.0f / g_hud_radar_text_scale) * height_ratio));
                    f32 arrow_x;
                    ((ArrowSprite *)g_hud_radar_arrow_sprite_a)->y = arrow_y;
                    ((ArrowSprite *)g_hud_radar_arrow_sprite_b)->y = arrow_y;
                    arrow_x = round_f32(((f32)F5_PTR_GET(title_slot->metrics, TextMetrics)->width * title_slot->scale) - (2.0f * (((ArrowSprite *)g_hud_radar_arrow_sprite_a)->sx * 8.0f)));
                    ((ArrowSprite *)g_hud_radar_arrow_sprite_a)->x = arrow_x;
                    ((ArrowSprite *)g_hud_radar_arrow_sprite_b)->x = round_f32(-arrow_x - (((ArrowSprite *)g_hud_radar_arrow_sprite_a)->sx * 8.0f));
                }
                if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
                    if (g_has_heightmap_terrain != 0 || g_is_indoor_sector_level != 0) {
                        hud_radar_craft_init();
                    }
                }
            } else {
                if ((g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) && g_hud_radar_screen_mode == HANGAR_MODE_INTRO) {
                    hud_radar_craft_update(*dt);
hud_radar_update_camera:
                    camera_update_all(*dt);
                    return;
                }
                if (((PadState *)g_pad_slots)->btns & A_BUTTON) {
                    if (g_hud_radar_hangar_flag_a == 0) {
                        sndFXStartEx(0x59, 0x72, 0x40, 0);
                        if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
                            g_hud_radar_delay_count = 2;
                            dl_append_rect_arg_a_set(1);
                            g_time_scale = 0.5f;
                        } else {
                            hud_radar_vehicle_update();
                        }
                        do {
                            g_hud_radar_screen_mode = HANGAR_MODE_EXIT;
                        } while (0);
                        return;
                    }
                } else {
                    g_hud_radar_hangar_flag_a = 0;
                }

                if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
                    if (((PadState *)g_pad_slots)->btns & B_BUTTON) {
                        if (g_hud_radar_hangar_flag_b == 0) {
                            sndFXStartEx(0x59, 0x72, 0x40, 0);
                            g_hud_radar_delay_count = 2;
                            dl_append_rect_arg_a_set(1);
                            g_hud_radar_screen_mode = HANGAR_MODE_EXIT;
                            g_time_scale = 1.0f;
                            g_hud_radar_countdown = 1.5f;
                            level_request_exit(0);
                            g_hud_radar_hangar_active_flag = 1;
                            sndVolume(0, 0x1F4, INVALID_IDX_U8);
                            speech_fade_out_and_lock();
                            return;
                        }
                    } else {
                        g_hud_radar_hangar_flag_b = 0;
                    }
                }

                g_hud_radar_screen_mode = HANGAR_MODE_SELECT;
                entry->spinAngle += *dt * k_hud_radar_spin_speed;
                if (entry->curIdx != entry->targetIdx) {
                    f32 step = *dt * 90.0f;
                    f32 ang;

                    if (entry->remAngle <= g_hud_radar_anim_duration * 0.5f) {
                        char *primary_wpn_str;
                        char *secondary_wpn_str;
                        s32 level_idx;

                        sprintf(g_hud_radar_text_buffer, k_str_s_2, string_table_get(get_veh_name_id(entry->vehicles[entry->targetIdx].typeIdx)));
                        ui_text_layout(1, g_hud_radar_text_buffer, 1.0f, -1);

                        if (((SaveData *)g_game_ctx)->upgrades & UPGRADE_ADV_BLASTER) {
                            primary_wpn_str = string_table_get(0x32);
                        } else {
                            primary_wpn_str = string_table_get(0x25);
                        }
                        sprintf(g_hud_radar_text_buffer, k_str_s_s_2, string_table_get(0x20), primary_wpn_str);
                        ui_text_layout(2, g_hud_radar_text_buffer, 1.0f, -1);

                        secondary_wpn_str = get_secondary_weapon_str(get_veh_weapon_kind(entry->vehicles[entry->targetIdx].typeIdx));
                        sprintf(g_hud_radar_text_buffer, k_str_s_s_2, string_table_get(0x21), secondary_wpn_str);
                        ui_text_layout(3, g_hud_radar_text_buffer, 1.0f, -1);

                        level_idx = g_hud_radar_level_index - 1;
                        if ((((SaveData *)g_game_ctx)->upgrades & UPGRADE_ADV_SHIELDS) && level_idx != 7) {
                            sprintf(g_hud_radar_text_buffer, k_str_s_3, string_table_get(0x31));
                        } else {
                            sprintf(g_hud_radar_text_buffer, k_hud_radar_text_format_empty);
                        }
                        ui_text_layout(4, g_hud_radar_text_buffer, 1.0f, -1);

                        if (entry->numVehicles >= 2U) {
                            TextSlot *title_slot = F5_PTR_GET(F5_PTR(TextSystem, g_ui_text_slots)->slot1, TextSlot);
                            f32 arrow_x = round_f32(((f32)F5_PTR_GET(title_slot->metrics, TextMetrics)->width * title_slot->scale) - (2.0f * (((ArrowSprite *)g_hud_radar_arrow_sprite_a)->sx * 8.0f)));
                            ((ArrowSprite *)g_hud_radar_arrow_sprite_a)->x = arrow_x;
                            ((ArrowSprite *)g_hud_radar_arrow_sprite_b)->x = round_f32(-arrow_x - (((ArrowSprite *)g_hud_radar_arrow_sprite_a)->sx * 8.0f));
                        }
                    }
                    if (entry->remAngle < step) {
                        if (entry->vehicles[entry->curIdx].model != 0) {
                            if (entry->vehicles[entry->curIdx].active != 0) {
                                entry->vehicles[entry->curIdx].active = 0;
                            }
                            hob_inst_destroy((void *)entry->vehicles[entry->curIdx].model);
                            entry->vehicles[entry->curIdx].model = 0;
                        }
                        step = entry->remAngle;
                        entry->curIdx = entry->targetIdx;
                        g_hud_radar_fade_timer = 1.0f;
                    } else {
                        g_hud_radar_fade_timer = 10.0f;
                        entry->remAngle -= step;
                    }
                    if (entry->rotDir != 0) {
                        entry->curAngle -= step;
                    } else {
                        entry->curAngle += step;
                    }
                    ang = float_fmod_wrap(entry->curAngle + 180.0f, 360.0f);
                    if (ang < 0.0f) {
                        ang += 180.0f;
                    } else {
                        ang -= 180.0f;
                    }
                    entry->curAngle = ang;
                } else {
                    f32 axis_input = read_axis(((PadState *)g_pad_slots), &g_player_ctrl_cfg);
                    if (entry->numVehicles < 2U) {
                        axis_input = 0.0f;
                    }
                    if (axis_input == 0.0f && entry->numVehicles >= 2U) {
                        if (((PadState *)g_pad_slots)->btns & L_JPAD) {
                            axis_input = -1.0f;
                        } else if (((PadState *)g_pad_slots)->btns & R_JPAD) {
                            axis_input = 1.0f;
                        }
                    }
                    if (axis_input != 0.0f) {
                        if (axis_input < 0.0f) {
                            f32 target_angle, cur_angle;
                            if (entry->curIdx == 0) {
                                entry->targetIdx = entry->numVehicles - 1;
                            } else {
                                entry->targetIdx = entry->curIdx - 1;
                            }
                            target_angle = entry->vehicles[entry->targetIdx].angle;
                            cur_angle = entry->vehicles[entry->curIdx].angle;
                            entry->remAngle = (target_angle < cur_angle) ? (cur_angle - target_angle) : (cur_angle + (360.0f - target_angle));
                            entry->rotDir = 0;
                        } else {
                            f32 target_angle, cur_angle;
                            if (entry->curIdx == (s32)(entry->numVehicles - 1)) {
                                entry->targetIdx = 0;
                            } else {
                                entry->targetIdx = entry->curIdx + 1;
                            }
                            target_angle = entry->vehicles[entry->targetIdx].angle;
                            cur_angle = entry->vehicles[entry->curIdx].angle;
                            entry->remAngle = (cur_angle < target_angle) ? (target_angle - cur_angle) : (target_angle + (360.0f - cur_angle));
                            entry->rotDir = 1;
                        }
                        g_hud_radar_anim_duration = entry->remAngle;
                        if (entry->curIdx != entry->targetIdx) {
                            sndFXStartEx(0x5A, 0x72, 0x40, 0);
                            speech_fade_out_and_lock();
                            speech_unlock();
                            g_hud_radar_fade_timer = 10.0f;
                        }
                        if (entry->vehicles[entry->targetIdx].model == 0) {
                            hud_radar_model_init(entry, &entry->vehicles[entry->targetIdx]);
                        }
                    }
                }
                hud_radar_speech_update(*dt);
                entry->timer += *dt * 0.5f;
                if (entry->timer >= 1.0f) {
                    entry->timer = 0.0f;
                }
            }
    }
}

static inline f32 smoothstep(f32 x) {
    return ((3.0f - (2.0f * x)) * x) * x;
}

static inline f32 min_f32(f32 a, f32 b) {
    if (a < b) {
        return a;
    }
    return b;
}

static inline void vec3_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void vec3_add(Vec3f *dst, Vec3f *a, Vec3f *b) {
    f32 bx = b->x;
    f32 by = b->y;
    f32 bz = b->z;
    dst->x = a->x + bx;
    dst->y = a->y + by;
    dst->z = a->z + bz;
}

void hud_radar_render(RadarFrameRenderArgs *render_args) {

    Pose64 camPose;
    Vec3f64 right;
    Vec3f64 worldPos;
    Mat64 matA;
    Mat64 matB;
    Mat64 matRot;
    Vec3f64 ones;
    Mat64 matId;
    Vec3f64 center;
    Mat64 matTmp;
    Vec3f64 axis;
    RadarMenuEntry *entry;
    u32 item_idx;
    u32 slot_idx;
    f32 alpha;

    if (!(g_mission_flags & MISSION_FLAG_HANGAR_ACTIVE)) {
        return;
    }
    if (g_hud_radar_delay_count != 0) {
        return;
    }
    if (g_time_scale > 0.0f) {
        return;
    }

    entry = &((RadarMenuEntry *)g_hud_radar_entries)[g_hud_radar_current_entry];
    if (entry->active == 0) {
        return;
    }

    if ((g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) && (g_hud_radar_screen_mode == HANGAR_MODE_INTRO)) {
        hud_radar_craft_render(render_args);
        return;
    }

    if (camera_is_orbit_settled(0) == 0) {
        return;
    }

    camPose.pose = *camera_get_active(0);
    vec3_cross(&right.v, &camPose.pose.up, &camPose.pose.fwd);
    right.v.y = 0.0f;
    right.v.x = -right.v.x;
    right.v.z = -right.v.z;
    camPose.pose.fwd.y = 0.0f;
    entry->right = right.v;
    vec3_add(&entry->right, &entry->right, &camPose.pose.fwd);
    vec3_normalize(&entry->right);
    entry->right.y = 1.0f;
    vec3_normalize(&entry->right);
    vec3_set(&ones.v, 1.0f, 1.0f, 1.0f);

    for (item_idx = 0; item_idx < entry->count; item_idx++) {
        if ((F5_PTR_GET(entry->items[item_idx].obj, RadarObjWrapper) != NULL) && (F5_PTR_GET(F5_PTR_GET(entry->items[item_idx].obj, RadarObjWrapper)->def, ObjDef) != NULL)) {
            if (((s32)item_idx == entry->selA) || ((s32)item_idx == entry->selB)) {
                f32 item_scale;
                RenderMat *render_mat;
                RenderPos *render_pos;

                pose_to_mtx34_scaled(&matA.m, F5_PTR_GET(render_args->pose, Pose48), 1.0f);
                matrix_identity_init(&matId.m);
                center.v = F5_PTR_GET(F5_PTR_GET(entry->items[item_idx].obj, RadarObjWrapper)->def, ObjDef)->center;
                item_scale = entry->items[item_idx].scale;
                center.v.x *= item_scale;
                center.v.y *= item_scale;
                center.v.z *= item_scale;
                cast_walk_rec_init_triple(&matId.m, center.v.x, center.v.y, center.v.z);
                rot_matrix_angle_neg_call(&matId.m, entry->rotAngle);
                vec3_add_inplace(&matId.m, -center.v.x, -center.v.y, -center.v.z);
                math_scalar_util_3(&matA.m, &matId.m, &matTmp.m);
                matA.m = matTmp.m;

                pose_to_mtx34_scaled(&matB.m, F5_PTR_GET(render_args->pose, Pose48), entry->items[item_idx].scale);
                matB.m.trans.x = matB.m.trans.y = matB.m.trans.z = 0.0f;
                vec3_cross(&axis.v, &F5_PTR_GET(render_args->pose, Pose48)->up, &F5_PTR_GET(render_args->pose, Pose48)->fwd);
                drive_trig_pair_step(&matRot.m, &axis.v, -15.0f);
                quat_to_matrix_convert_b(&matB.m, &matRot.m);
                drive_trig_pair_step(&matRot.m, &F5_PTR_GET(render_args->pose, Pose48)->up, entry->yawAngle);
                quat_to_matrix_convert_b(&matB.m, &matRot.m);

                render_mat = (RenderMat *)F5_PTR_GET(F5_PTR_GET(entry->items[item_idx].obj, RadarObjWrapper)->model, void);
                render_mat->mat = matB.m;

                math_scalar_util_4(&matA.m, &entry->items[item_idx].offset, &worldPos.v);
                render_pos = (RenderPos *)F5_PTR_GET(F5_PTR_GET(entry->items[item_idx].obj, RadarObjWrapper)->model, void);
                render_pos->pos.x = worldPos.v.x;
                render_pos->pos.y = worldPos.v.y;
                render_pos->pos.z = worldPos.v.z;
                hob_inst_enqueue_draw(render_args, F5_PTR_GET(entry->items[item_idx].obj, RadarObjWrapper), 1, 3);
            }
        }
    }

    if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
        hud_radar_craft_render(render_args);
    }

    if (entry->selA != entry->selB) {
        alpha = entry->animTimer / (g_hud_radar_anim_duration * 0.5f);
        if (alpha >= 1.0f) {
            alpha = alpha - 1.0f;
        } else {
            alpha = 1.0f - alpha;
        }
        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
        alpha = smoothstep(alpha);
    } else {
        if (g_hud_radar_anim_elapsed < 1.0f) {
            alpha = smoothstep(min_f32(g_hud_radar_anim_elapsed / g_hud_radar_anim_duration, 1.0f));
            g_hud_radar_anim_elapsed += render_args->dt;
        } else {
            alpha = 1.0f;
        }
    }

    for (slot_idx = 1; slot_idx < 5U; slot_idx++) {
        RadarSprite *text_sprite = F5_PTR_AT(RadarSprite, g_ui_text_slots, slot_idx);
        if (slot_idx == 1) {
            text_sprite->color = k_credits_font_rgb;
        } else {
            text_sprite->color.r = 0xBB;
            text_sprite->color.g = 0xBB;
            text_sprite->color.b = 0xBB;
        }
        if (alpha >= 1.0f) {
            text_sprite->color.a = 0xFF;
        } else {
            text_sprite->color.a = (u32)(alpha * 255.0f);
        }
    }

    if (entry->count >= 2U) {
        ((RadarSprite *)g_hud_radar_arrow_sprite_a)->color.a = (u32)(alpha * 255.0f);
        ((RadarSprite *)g_hud_radar_arrow_sprite_b)->color.a = (u32)(alpha * 255.0f);
        if (entry->selA != entry->selB) {
            if (entry->animDir != 0) {
                F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_b)->pos, void, &g_hud_radar_arrow_hi_texture);
                F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_a)->pos, void, &g_hud_radar_arrow_tex);
            } else {
                F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_a)->pos, void, &g_hud_radar_arrow_hi_texture);
                F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_b)->pos, void, &g_hud_radar_arrow_tex);
            }
            g_hud_radar_pulse_t = 0.0f;
            g_hud_radar_pulse_active = 0;
        } else {
            f32 pulse_alpha;
            f32 pulse_alpha_b;
            g_hud_radar_pulse_t += render_args->dt;
            pulse_alpha = __cosf(g_hud_radar_pulse_t * PI_F);
            if (!(pulse_alpha >= 0.0f)) {
                pulse_alpha = -pulse_alpha;
            }
            pulse_alpha = min_f32(pulse_alpha * 255.0f, 255.0f);
            pulse_alpha_b = pulse_alpha;
            ((RadarSprite *)g_hud_radar_arrow_sprite_a)->color.a = (u32)pulse_alpha;
            ((RadarSprite *)g_hud_radar_arrow_sprite_b)->color.a = (u32)pulse_alpha_b;
            F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_a)->pos, void, &g_hud_radar_arrow_tex);
            F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_b)->pos, void, &g_hud_radar_arrow_tex);
        }
        {
            void *prev = F5_PTR_GET(F5_PTR_GET(render_args->head, RadarListHead)->next, void);
            F5_PTR_SET(F5_PTR_GET(render_args->head, RadarListHead)->next, void, ((RadarSprite *)g_hud_radar_arrow_sprite_a));
            F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_b)->next, void, prev);
        }
    }

    {
        void *head = ui_text_slots_build_list();
        RadarSprite *first_sprite = F5_PTR_AT(RadarSprite, g_ui_text_slots, 0);
        void *prev = F5_PTR_GET(F5_PTR_GET(render_args->head, RadarListHead)->next, void);
        F5_PTR_SET(F5_PTR_GET(render_args->head, RadarListHead)->next, void, head);
        F5_PTR_SET(first_sprite->next, void, prev);
    }
}

void hud_radar_flames_init(void) {

    char model_name[0x80];
    s32 part_num;
    s32 inst_idx;

    inst_idx = 0;
    part_num = 1;
    {
        s32 part_idx;
        for (part_idx = 0; part_idx < 12; part_idx++, part_num++, inst_idx++) {
            sprintf(model_name, "fl0%.2d", part_num);
            model_asset_load_by_name(model_name);
            F5_PTR_SET(g_hud_radar_model_instances[inst_idx], void, hob_inst_create(model_name, 0));
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameModel)->model, RadarMtxBuf)->m, ((s32 *)g_cam_orbit_target_pose), F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameModel)->info, RadarFlameModelInfo)->scale * 0.01);
            model_set_light_list_recursive(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameModel)->data, ((s32 *)g_hud_radar_light));
        }
    }
    part_num = 1;
    {
        s32 part_idx;
        for (part_idx = 0; part_idx < 4; part_idx++, part_num++, inst_idx++) {
            sprintf(model_name, "r%d", part_num);
            model_asset_load_by_name(model_name);
            F5_PTR_SET(g_hud_radar_model_instances[inst_idx], void, hob_inst_create(model_name, 0));
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameModel)->model, RadarMtxBuf)->m, ((s32 *)g_cam_orbit_target_pose), F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameModel)->info, RadarFlameModelInfo)->scale * 0.01);
            model_set_light_list_recursive(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameModel)->data, ((s32 *)g_hud_radar_light));
        }
    }
    part_num = 1;
    {
        s32 part_idx;
        for (part_idx = 0; part_idx < 4; part_idx++, part_num++, inst_idx++) {
            sprintf(model_name, "wk%d", part_num);
            model_asset_load_by_name(model_name);
            F5_PTR_SET(g_hud_radar_model_instances[inst_idx], void, hob_inst_create(model_name, 0));
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameModel)->model, RadarMtxBuf)->m, ((s32 *)g_cam_orbit_target_pose), F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameModel)->info, RadarFlameModelInfo)->scale * 0.01);
            model_set_light_list_recursive(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameModel)->data, ((s32 *)g_hud_radar_light));
        }
    }
    part_num = 1;
    {
        s32 part_idx;
        for (part_idx = 0; part_idx < 5; part_idx++, part_num++, inst_idx++) {
            sprintf(model_name, "wl0%d", part_num);
            model_asset_load_by_name(model_name);
            F5_PTR_SET(g_hud_radar_model_instances[inst_idx], void, hob_inst_create(model_name, 0));
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameModel)->model, RadarMtxBuf)->m, ((s32 *)g_cam_orbit_target_pose), F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameModel)->info, RadarFlameModelInfo)->scale * 0.01);
            model_set_light_list_recursive(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameModel)->data, ((s32 *)g_hud_radar_light));
        }
    }
    part_num = 1;
    {
        s32 part_idx;
        for (part_idx = 0; part_idx < 1; part_idx++, part_num++, inst_idx++) {
            sprintf(model_name, "k%d", part_num);
            model_asset_load_by_name(model_name);
            F5_PTR_SET(g_hud_radar_model_instances[inst_idx], void, hob_inst_create(model_name, 0));
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameModel)->model, RadarMtxBuf)->m, ((s32 *)g_cam_orbit_target_pose), F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameModel)->info, RadarFlameModelInfo)->scale * 0.01);
            model_set_light_list_recursive(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameModel)->data, ((s32 *)g_hud_radar_light));
        }
    }
}

#define LOAD_GROUP_FMT(fmt, count) \
    do { \
        s32 part_idx; \
        for (part_num = 1, part_idx = 0; part_idx < (count); part_idx++, part_num++, inst_idx++) { \
            RadarFlameObject *obj; \
            sprintf(model_name, (fmt), part_num); \
            model_asset_load_by_name(model_name); \
            obj = hob_inst_create(model_name, 0); \
            F5_PTR_SET(g_hud_radar_model_instances[inst_idx], void, obj); \
            pose_to_mtx34_scaled(&F5_PTR_GET(obj->sub, RadarFlameSub)->flags, &g_cam_orbit_target_pose, F5_PTR_GET(obj->def, RadarFlameDefinition)->scale * 0.01); \
            model_set_light_list_recursive(&F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameObject)->flags, &g_hud_radar_light); \
        } \
    } while (0)
#define LOAD_GROUP_SINGLE(fmt, count) \
    do { \
        s32 part_idx; \
        for (part_idx = 0; part_idx < (count); part_idx++, inst_idx++) { \
            RadarFlameObject *obj; \
            sprintf(model_name, (fmt)); \
            model_asset_load_by_name(model_name); \
            obj = hob_inst_create(model_name, 0); \
            F5_PTR_SET(g_hud_radar_model_instances[inst_idx], void, obj); \
            pose_to_mtx34_scaled(&F5_PTR_GET(obj->sub, RadarFlameSub)->flags, &g_cam_orbit_target_pose, F5_PTR_GET(obj->def, RadarFlameDefinition)->scale * 0.01); \
            model_set_light_list_recursive(&F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarFlameObject)->flags, &g_hud_radar_light); \
        } \
    } while (0)
void hud_radar_flames_alt_init(void) {

    char model_name[0x80];
    s32 part_num;
    s32 inst_idx = 0;

    LOAD_GROUP_FMT("k_%.2d", 1);
    LOAD_GROUP_FMT("f_%.2d", 11);
    LOAD_GROUP_FMT("wk_%.2d", 4);
    LOAD_GROUP_FMT("c_%.2d", 4);
    LOAD_GROUP_SINGLE("bw", 1);
    LOAD_GROUP_SINGLE("bw_fxt", 1);
    LOAD_GROUP_FMT("l_%.2d", 5);
    LOAD_GROUP_FMT("r_%.2d", 3);
    LOAD_GROUP_FMT("pl_%.2d", 5);
    LOAD_GROUP_FMT("pr_%.2d", 4);
}

void hud_radar_flames_destroy(void) {

    F5_PTR_CELL(void) *low_ram_instances;
    F5_PTR_CELL(void) *hi_ram_instances;
    void *low_ram_inst;
    void *hi_ram_inst;
    u32 inst_idx;

    if ((g_has_heightmap_terrain != 0) || (g_is_indoor_sector_level != 0)) {
        inst_idx = 0;
        if (g_is_low_ram_4mb != 0) {
            low_ram_instances = g_hud_radar_model_instances;
            do {
                low_ram_inst = F5_PTR_GET(*low_ram_instances, void);
                inst_idx += 1;
                if (low_ram_inst != NULL) {
                    hob_inst_destroy(low_ram_inst);
                    F5_PTR_SET(*low_ram_instances, void, NULL);
                }
                low_ram_instances += 1;
            } while (inst_idx < RADAR_FLAME_COUNT_4MB);
        } else {
            hi_ram_instances = g_hud_radar_model_instances;
            do {
                hi_ram_inst = F5_PTR_GET(*hi_ram_instances, void);
                inst_idx += 1;
                if (hi_ram_inst != NULL) {
                    hob_inst_destroy(hi_ram_inst);
                    F5_PTR_SET(*hi_ram_instances, void, NULL);
                }
                hi_ram_instances += 1;
            } while (inst_idx < RADAR_FLAME_COUNT_8MB);
        }
    }
    dl_append_rect_arg_a_set(1);
}

static inline void vec3_add_scaled(Vec3f *dst, Vec3f *src, f32 scale) {
    dst->x += src->x * scale;
    dst->y += src->y * scale;
    dst->z += src->z * scale;
}

static inline void vec3_sub(Vec3f *dst, Vec3f *src) {
    dst->x -= src->x;
    dst->y -= src->y;
    dst->z -= src->z;
}

void hud_radar_craft_init(void) {

    RadarXform64 craft_xform;
    Mtx64 node_mtx;
    Mtx64 rot_quat;
    Mtx64 trans_mtx;
    Vec3f64 cam_offset;
    Mtx64 mul_tmp;
    Mtx64 base_mtx;
    Vec3f64 scaled_offset;
    RadarCraftInitEntry *entry;
    f32 scale;
    f32 rel_scale;
    f32 intro_dur;

    g_hud_radar_fx_timer = 0.0f;
    entry = &((RadarCraftInitEntry *)g_hud_radar_entries)[g_hud_radar_current_entry];
    g_hud_radar_camera_z_speed = 5.0f;
    intro_dur = 1.2f;
    g_hud_radar_camera_z_offset = -8.300003f;
    F5_PTR_SET(g_hud_radar_model_inst, void, (void *)(F5_PTR_GET(entry->model, RadarModelRef)));
    scale = F5_PTR_GET(((RadarModelRef *)F5_PTR_GET(g_hud_radar_model_inst, void))->def, RadarCraftModelDefinition)->scale * 0.008f;
    if (entry->type == CRAFT_SITH_INFILTRATOR) {
        scale *= 0.4f;
    }
    g_hud_radar_model_scale = scale;
    craft_xform.xf = entry->xf;
    rel_scale = scale / entry->scale;
    vec3_add_scaled(&craft_xform.xf.pos, &craft_xform.xf.dir, 26.5f);
    craft_xform.xf.pos.y -= k_hud_radar_model_y_offsets[entry->type];
    (*(Vec3f *)g_hud_radar_camera_pos) = craft_xform.xf.pos;
    matrix_scale_init(&node_mtx, rel_scale, rel_scale, rel_scale);
    quat_from_cardinal_axis_angle(&rot_quat, AXIS_X, -15.0f);
    quat_to_matrix_convert_b(&node_mtx, &rot_quat);
    quat_from_cardinal_axis_angle(&rot_quat, AXIS_NEG_Y, entry->angle);
    quat_to_matrix_convert_b(&node_mtx, &rot_quat);
    cam_offset.v = (*(Vec3f *)k_hud_radar_camera_offset);
    cast_walk_rec_init_triple(&trans_mtx, -cam_offset.v.x, -cam_offset.v.y, -cam_offset.v.z);
    math_scalar_util_3(&node_mtx, &trans_mtx, &mul_tmp);
    node_mtx.m = mul_tmp.m;
    pose_to_mtx34_scaled(&base_mtx, &craft_xform, 1.0f);
    math_scalar_util_3(&base_mtx, &node_mtx, &mul_tmp);
    node_mtx.m = mul_tmp.m;
    matrix_scatter_copy_orthonormalize(((RadarXform *)g_hud_radar_camera_xform), &node_mtx);
    scaled_offset.v = F5_PTR_GET(((RadarModelRef *)F5_PTR_GET(g_hud_radar_model_inst, void))->def, RadarCraftModelDefinition)->offset;
    scaled_offset.v.x *= scale;
    scaled_offset.v.y *= scale;
    scaled_offset.v.z *= scale;
    pose_to_mtx34_scaled(&node_mtx, ((RadarXform *)g_hud_radar_camera_xform), 1.0f);
    node_mtx.m.t.x = node_mtx.m.t.y = node_mtx.m.t.z = 0.0f;
    math_scalar_util_4(&node_mtx, &scaled_offset, &cam_offset);
    ((RadarXform *)g_hud_radar_camera_xform)->pos.x += cam_offset.v.x;
    ((RadarXform *)g_hud_radar_camera_xform)->pos.y += cam_offset.v.y;
    ((RadarXform *)g_hud_radar_camera_xform)->pos.z += cam_offset.v.z;
    (*(RadarXform *)g_camera_slots) = (*(RadarXform *)g_hud_radar_camera_xform);
    (*(RadarXform *)g_hud_radar_camera_saved_xform) = (*(RadarXform *)g_hud_radar_camera_xform);
    g_hud_radar_camera_delta = ((RadarXform *)g_hud_radar_camera_xform)->pos;
    vec3_sub(&g_hud_radar_camera_delta, &craft_xform.xf.pos);
    g_hud_radar_camera_z_velocity = 5.0f;
    ((RadarXform *)g_hud_radar_camera_xform)->pos.z -= (intro_dur * 5.0f) + (intro_dur * 7.5f * intro_dur);
    craft_xform.xf.pos.z = entry->xf.pos.z + g_hud_radar_camera_z_offset;
    (*(Vec3f *)g_hud_radar_camera_pos) = craft_xform.xf.pos;
    F5_PTR_SET(g_hud_radar_thruster_fx, void, (void *)(craft_thruster_fx_create(((RadarModelRef *)F5_PTR_GET(g_hud_radar_model_inst, void)), 0)));
    engine_exhaust_create(((RadarModelRef *)F5_PTR_GET(g_hud_radar_model_inst, void)), &craft_xform.xf, entry->type);
}

void hud_radar_craft_update(f32 dt) {

    RadarCameraMtx craft_pose;

    if (g_hud_radar_screen_mode == HANGAR_MODE_INTRO) {
        RadarCraftRenderEntry *entry = &((RadarCraftRenderEntry *)g_hud_radar_entries)[g_hud_radar_current_entry];
        f32 targetZ;

        g_hud_radar_fx_timer += dt;
        targetZ = entry->mtx.pos.z + 26.5f;
        if (((Vec3f *)g_hud_radar_camera_pos)->z < targetZ) {
            g_hud_radar_camera_z_speed += dt * 40.0f;
            ((Vec3f *)g_hud_radar_camera_pos)->z += dt * g_hud_radar_camera_z_speed;
            if (((Vec3f *)g_hud_radar_camera_pos)->z > targetZ) {
                ((Vec3f *)g_hud_radar_camera_pos)->z = targetZ;
            }
            g_hud_radar_camera_z_velocity += dt * 15.0f;
            ((RadarCameraMtx *)g_hud_radar_camera_xform)->pos.z += g_hud_radar_camera_z_velocity * dt;
            if (((RadarCameraMtx *)g_hud_radar_camera_xform)->pos.z > ((RadarCameraMtx *)g_hud_radar_camera_saved_xform)->pos.z) {
                (*(RadarCameraMtx *)g_hud_radar_camera_xform) = (*(RadarCameraMtx *)g_hud_radar_camera_saved_xform);
            }
            (*(RadarCameraMtx *)g_camera_slots) = (*(RadarCameraMtx *)g_hud_radar_camera_xform);
            engine_exhaust_camera_update(((Vec3f *)g_hud_radar_camera_pos), dt);
        } else {
            s32 done;

            (*(RadarCameraMtx *)g_camera_slots) = (*(RadarCameraMtx *)g_hud_radar_camera_saved_xform);
            if (F5_PTR_GET(g_hud_radar_thruster_fx, void) != NULL) {
                craft_thruster_fx_destroy(F5_PTR_GET(g_hud_radar_thruster_fx, void));
                F5_PTR_SET(g_hud_radar_thruster_fx, void, NULL);
                engine_exhaust_shutdown();
            }
            if (((RadarCraftLight *)g_hud_radar_light)->color.x > k_hud_radar_light_color_min) {
                f32 delta = dt * -2.0f;
                ((RadarCraftLight *)g_hud_radar_light)->color.x += delta;
                if (((RadarCraftLight *)g_hud_radar_light)->color.x < k_hud_radar_light_color_min) {
                    ((RadarCraftLight *)g_hud_radar_light)->color.x = k_hud_radar_light_color_min;
                    ((RadarCraftLight *)g_hud_radar_light)->color.y = k_hud_radar_light_color_min;
                    ((RadarCraftLight *)g_hud_radar_light)->color.z = k_hud_radar_light_color_min;
                    done = 1;
                } else {
                    ((RadarCraftLight *)g_hud_radar_light)->color.y += delta;
                    ((RadarCraftLight *)g_hud_radar_light)->color.z += delta;
                    done = 0;
                }
            } else {
                done = 1;
            }
            if (done != 0) {
                g_hud_radar_screen_mode = HANGAR_MODE_SELECT;
                entry->color_a.x = 0.2f;
                entry->color_a.y = 0.2f;
                entry->color_a.z = 0.2f;
                entry->color_b.x = 1.0f;
                entry->color_b.y = 1.0f;
                entry->color_b.z = 1.0f;
                return;
            }
        }
        {
            f32 fade_t = g_hud_radar_fx_timer / 1.2f;
            if (fade_t < 1.0f) {
                f32 dir_bright, amb_bright;
                fade_t *= fade_t;
                dir_bright = fade_t + 0.0f;
                entry->color_b.x = dir_bright;
                amb_bright = fade_t * 0.2f + 0.0f;
                entry->color_b.y = dir_bright;
                entry->color_b.z = dir_bright;
                entry->color_a.x = amb_bright;
                entry->color_a.y = amb_bright;
                entry->color_a.z = amb_bright;
            }
        }
        craft_pose = entry->mtx;
        craft_pose.pos = (*(Vec3f *)g_hud_radar_camera_pos);
        pose_to_mtx34_scaled(F5_PTR_GET(((RadarCraftRenderModel *)F5_PTR_GET(g_hud_radar_model_inst, void))->model, RadarMtxBuf)->m, &craft_pose, g_hud_radar_model_scale);
    }
}

void hud_radar_craft_render(RadarRenderCtx *viewport) {

    Transform40 craft_xform;
    Vec3f thruster_vel;
    RadarCraftTransformEntry *entry;
    s32 inst_idx;

    entry = &((RadarCraftTransformEntry *)((RadarCraftRenderEntry *)g_hud_radar_entries))[g_hud_radar_current_entry];
    if ((g_hud_radar_screen_mode == HANGAR_MODE_INTRO) && (entry->flags != 0)) {
        craft_xform.mat = entry->mat;
        craft_xform.mat.pos = (*(Vec3f *)g_hud_radar_camera_pos);
        pose_to_mtx34_scaled(F5_PTR_GET(((RadarModelInst *)((RadarCraftRenderModel *)F5_PTR_GET(g_hud_radar_model_inst, void)))->model, RadarMtxBuf)->m, &craft_xform, g_hud_radar_model_scale);
        hob_inst_enqueue_draw(viewport, ((RadarModelInst *)((RadarCraftRenderModel *)F5_PTR_GET(g_hud_radar_model_inst, void))), 1, 3);
        thruster_vel.x = 0.0f;
        thruster_vel.y = 0.0f;
        thruster_vel.z = g_hud_radar_camera_z_speed * 10.0f;
        if (F5_PTR_GET(g_hud_radar_thruster_fx, void) != NULL) {
            craft_thruster_fx_update(F5_PTR_GET(g_hud_radar_thruster_fx, void), &thruster_vel, viewport->right);
        }
    }
    engine_exhaust_submit(viewport, entry);
    if ((g_is_indoor_sector_level != 0) || (g_has_heightmap_terrain != 0)) {
        if (g_is_low_ram_4mb != 0) {
            for (inst_idx = 0; inst_idx < (s32)RADAR_FLAME_COUNT_4MB; inst_idx++) {
                if (F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarModelInst) != NULL) {
                    pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarModelInst)->model, RadarMtxBuf)->m, entry, F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarModelInst)->hdr, RadarModelHeader)->scale * 0.01);
                    hob_inst_enqueue_draw(viewport, F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarModelInst), 1, 3);
                }
            }
        } else {
            F5_PTR_CELL(void) *inst_array;
            f64 scale;
            inst_idx = RADAR_FLAME_COUNT_8MB;
            inst_array = g_hud_radar_model_instances;
            scale = 0.01;
            loop:
            inst_idx--;
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(inst_array[inst_idx], RadarModelInst)->model, RadarMtxBuf)->m, entry, F5_PTR_GET(F5_PTR_GET(inst_array[inst_idx], RadarModelInst)->hdr, RadarModelHeader)->scale * scale);
            hob_inst_enqueue_draw(viewport, F5_PTR_GET(inst_array[inst_idx], RadarModelInst), 1, 3);
            if (inst_idx >= 2) {
                goto loop;
            }
        }
    }
}

f32 hud_radar_empty_a(const AxisCfg *cfg) {
    return cfg->deadzone_x;
}

f32 hud_radar_empty_b(const AxisCfg *cfg) {
    return cfg->deadzone_y;
}

f32 hud_radar_empty_c(const AxisCfg *cfg) {
    return cfg->sensitivity_x;
}

f32 hud_radar_empty_d(const AxisCfg *cfg) {
    return cfg->sensitivity_y;
}

s32 hud_radar_autopilot_a(void) {

    return g_hud_radar_entry_count;
}

Radar48 *hud_radar_autopilot_b(Radar48 *out_pose, s32 hangar_idx) {

    *out_pose = ((RadarAutopilotEntry *)g_hud_radar_entries)[hangar_idx].data;
    return out_pose;
}

u32 hud_radar_autopilot_c(void) {
    return g_hud_radar_current_type;
}

void hud_radar_autopilot_d(void) {
    g_hud_radar_enabled = 1;
}

void hud_radar_level_init(void) {

    u32 entry_idx;

    for (entry_idx = 0; entry_idx < 4U; entry_idx++) {
        mem_zero_dcache(&((RadarEntryRawSlot *)g_hud_radar_entries)[entry_idx], 0x51C);
    }
    g_hud_radar_entry_count = 0;
    g_hud_radar_current_entry = 0;
    g_hud_radar_enabled = 0;
    for (entry_idx = 0; entry_idx < 12U; entry_idx++) {
        g_hud_radar_state_entries[entry_idx].value.i = 0;
        g_hud_radar_state_entries[entry_idx].scale = 0;
        F5_PTR_SET(g_hud_radar_state_entries[entry_idx].ptr, void, NULL);
    }
    g_hud_radar_screen_mode = HANGAR_MODE_IDLE;
}

void hud_radar_empty_e(void) {
}

void hud_radar_flames_bind(void) {

    s32 inst_idx;

    ((RadarLightState *)g_hud_radar_light)->enabled = 0;
    ((RadarLightState *)g_hud_radar_light)->flags = 0;
    F5_PTR_SET(g_hud_radar_thruster_fx, void, NULL);
    ((RadarLightState *)g_hud_radar_light)->x = 1.0f;
    ((RadarLightState *)g_hud_radar_light)->y = 1.0f;
    ((RadarLightState *)g_hud_radar_light)->z = 1.0f;
    for (inst_idx = (s32)RADAR_FLAME_COUNT_8MB - 1; inst_idx >= 0; inst_idx--) {
        F5_PTR_SET(g_hud_radar_model_instances[inst_idx], void, NULL);
    }
    if ((g_is_indoor_sector_level != 0) || (g_has_heightmap_terrain != 0)) {
        if (g_is_low_ram_4mb != 0) {
            hud_radar_flames_init();
            return;
        }
        hud_radar_flames_alt_init();
    }
}
