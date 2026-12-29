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
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4u8;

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
    Vec3f v;
    u8 padC[0x40 - 0xC];
} Vec3f64;

typedef struct {
    u8 pad0[4];
    Mat48 mat;
} RadarMtxBuf;

typedef struct {
    u8 pad0[0x3C];
    f32 scale;
    u8 pad40[0x10];
    f32 scale_y;
    f32 scale_z;
    Vec3f center;
} RadarHobDef;

typedef struct {
    F5_PTR_CELL(RadarHobDef) def;
    u8 pad4[0xC];
    s32 light_node[3];
    F5_PTR_CELL(RadarMtxBuf) model;
    u8 pad20[4];
    u8 xform_data[0x40];
} RadarHobInst;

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
    Vec3f pos;
    u8 pad0C[0x30 - 0x0C];
    F5_PTR_CELL(void) model;
    f32 scale;
    u8 pad38[0x84 - 0x38];
    F5_PTR_CELL(void) thruster;
    u8 emitter[0x88];
    u8 emitter_active;
    u8 pad111[0x148 - 0x111];
    F5_PTR_CELL(void) ptr;
    u8 pad14C[0x32C - 0x14C];
    s32 orbit_angle;
    u8 pad330[0x468 - 0x330];
    s32 flags;
} RadarCraftSub;

typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(RadarCraftSub) sub;
    u8 pad70[0x118 - 0x70];
    s32 state;
    u8 pad11C[0x120 - 0x11C];
    s32 flags;
} RadarCraftObj;

typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(RadarCraftObj) player;
    u8 pad1B4[4];
    u32 playerId;
} RadarCraftMgr;

typedef struct {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x12 - 0x08];
    u16 upgrades;
    u8 pad14[4];
    u8 medal_data[0x14];
    u8 max_level;
} RadarGameCtx;

typedef struct {
    u8 pad0[0x13];
    u8 hud;
} RadarMissionOutcome;

typedef struct {
    u16 id;
    u8 pad2[0x10 - 0x02];
    Vec3f pos;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    f32 scale;
    u8 pad2C[0x4C - 0x2C];
    u32 model;
    u8 pad50[0x80 - 0x50];
    s32 flag_id;
} RadarMapDef;

typedef struct RadarLight {
    F5_PTR_CELL(struct RadarLight) next;
    u8 enabled;
    u8 pad5[0xF];
    Vec3f dir;
    Vec3f color;
    f32 intensity;
    u8 pad30[0x20];
} RadarLight;

typedef struct {
    /* 0x00 */ s32 typeIdx;
    /* 0x04 */ F5_PTR_CELL(RadarHobInst) model;
    /* 0x08 */ Vec3f offset;
    /* 0x14 */ f32 angle;
    /* 0x18 */ f32 scale;
    /* 0x1C */ f32 scale2;
    /* 0x20 */ s32 active;
} HangarVehicleSlot;

typedef struct {
    u8 ids[2];
    u8 pad2[2];
    u8 data[2][0x30];
} RadarHardpointGroup;

typedef struct {
    /* 0x000 */ Pose48 pose;
    /* 0x030 */ F5_PTR_CELL(RadarHobInst) model;
    /* 0x034 */ F5_PTR_CELL(RadarMapDef) def;
    /* 0x038 */ u32 flags;
    /* 0x03C */ u32 numVehicles;
    /* 0x040 */ HangarVehicleSlot vehicles[12];
    /* 0x1F0 */ f32 curAngle;
    /* 0x1F4 */ s32 curIdx;
    /* 0x1F8 */ s32 targetIdx;
    /* 0x1FC */ RadarLight light_a;
    /* 0x24C */ RadarLight light_b;
    /* 0x29C */ u8 pad29C[0x3DC - 0x29C];
    /* 0x3DC */ f32 remAngle;
    /* 0x3E0 */ s32 rotDir;
    /* 0x3E4 */ f32 spinAngle;
    /* 0x3E8 */ RadarHardpointGroup groups[3];
    /* 0x514 */ s32 initialized;
    /* 0x518 */ f32 timer;
} HangarEntry;

typedef struct {
    s32 type;
    f32 scale;
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    Color4u8 color;
    s32 flags;
    s16 w;
    s16 h;
    s32 pos_x;
    s32 pos_y;
} RadarTextSlot;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(void) next;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
    /* 0x08 */ F5_PTR_CELL(void) tex;
    /* 0x0C */ s32 flags;
    /* 0x10 */ s32 render_state;
    /* 0x14 */ f32 x;
    /* 0x18 */ f32 y;
    /* 0x1C */ f32 z;
    /* 0x20 */ f32 sx;
    /* 0x24 */ f32 sy;
    /* 0x28 */ Color4u8 color;
} RadarSprite;

typedef struct {
    u8 pad0[0xC];
    s32 flags;
} RadarObjSlot;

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
    u8 pad0[8];
    F5_PTR_CELL(void) next;
} RadarListHead;

typedef struct {
    F5_PTR_CELL(RadarListHead) head;
    F5_PTR_CELL(Pose48) pose;
    u8 pad8[0x258];
    f32 dt;
} RadarFrameRenderArgs;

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
extern Color4u8 g_hangar_color;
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
extern void mtx34_transform_point(void *, Vec3f *, void *);
extern void speech_queue_front(s32, s32, f32, s32);
extern void speech_update(f32);
extern void pose_set_euler(Pose48 *, f32, f32, f32);
extern s16 tex_load_single(const char *, const char *, s32);
extern F5_RET_ABI(s16, s32) boot_display_dim_get_s16(s32);
extern s32 hob_inst_get_hardpoint_count(RadarHobInst *, const char *, s32 *);
extern void hob_inst_get_hardpoint_indexed(RadarHobInst *, s32, s32, s32 *, void *, void *, s32);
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
extern void *craft_thruster_fx_create(RadarHobInst *, s32);
extern void engine_exhaust_create(RadarHobInst *, Pose48 *, s32);
extern void engine_exhaust_camera_update(Vec3f *, f32);
extern void engine_exhaust_shutdown(void);
extern void craft_thruster_fx_update(void *, Vec3f *, f32);
extern void engine_exhaust_submit(RadarFrameRenderArgs *, HangarEntry *);
extern void mem_zero_dcache(void *, s32);
void hud_radar_flames_destroy(void);
void hud_radar_craft_init(void);
void hud_radar_craft_update(f32 dt);
void hud_radar_craft_render(RadarFrameRenderArgs *viewport);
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
extern void mtx34_mul(void *, void *, void *);
extern void mtx34_apply_quat(void *, void *);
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

    s32 craft_state = F5_PTR(RadarCraftObj, g_player_ship)->state;
    RadarCraftSub *sub = F5_PTR_GET(F5_PTR(RadarCraftObj, g_player_ship)->sub, RadarCraftSub);
    g_hud_radar_state_entries[craft_state].value.i = 1;
    g_hud_radar_state_entries[craft_state].scale = sub->scale;
    F5_PTR_SET(g_hud_radar_state_entries[craft_state].ptr, void, F5_PTR_GET(sub->ptr, void));
    g_hud_radar_state_entries[craft_state].flags = sub->flags;
}

void hud_radar_state_write(void) {

    s32 craft_state = F5_PTR(RadarCraftObj, g_player_ship)->state;
    if (g_hud_radar_state_entries[craft_state].value.i != 0) {
        RadarCraftSub *sub = F5_PTR_GET(F5_PTR(RadarCraftObj, g_player_ship)->sub, RadarCraftSub);
        f32 saved_scale = g_hud_radar_state_entries[craft_state].scale;
        void *saved_ptr = F5_PTR_GET(g_hud_radar_state_entries[craft_state].ptr, void);
        s32 saved_flags = g_hud_radar_state_entries[craft_state].flags;
        sub->scale = saved_scale;
        F5_PTR_SET(sub->ptr, void, saved_ptr);
        sub->flags = saved_flags;
    }
}

s32 hud_radar_level_check(RadarCraftObj *args, s32 is_interior) {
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

    HangarEntry *entry = &((HangarEntry *)g_hud_radar_entries)[hangar_idx];

    switch (craft_type) {
    case CRAFT_STAP:
    case CRAFT_GIAN_SPEEDER:
    case CRAFT_FLASH_SPEEDER:
    case CRAFT_AAT_TANK:
        if (entry->groups[1].ids[0] == INVALID_IDX_U8) {
            *entry_a_out = NULL;
        } else {
            *entry_a_out = entry->groups[1].data[0];
        }
        if (entry->groups[1].ids[1] == INVALID_IDX_U8) {
            *entry_b_out = NULL;
        } else {
            *entry_b_out = entry->groups[1].data[1];
        }
        break;
    case CRAFT_N1_STARFIGHTER:
    case CRAFT_POLICE_CRUISER:
    case CRAFT_NABOO_BOMBER:
    case CRAFT_ROYAL_STARFIGHTER:
    case CRAFT_SITH_INFILTRATOR:
        if (entry->groups[0].ids[0] == INVALID_IDX_U8) {
            *entry_a_out = NULL;
        } else {
            *entry_a_out = entry->groups[0].data[0];
        }
        if (entry->groups[0].ids[1] == INVALID_IDX_U8) {
            *entry_b_out = NULL;
        } else {
            *entry_b_out = entry->groups[0].data[1];
        }
        break;
    case CRAFT_TF_GUNBOAT:
    case CRAFT_SWAMP_SPEEDER:
        if (entry->groups[2].ids[0] == INVALID_IDX_U8) {
            *entry_a_out = NULL;
        } else {
            *entry_a_out = entry->groups[2].data[0];
        }
        if (entry->groups[2].ids[1] == INVALID_IDX_U8) {
            *entry_b_out = NULL;
        } else {
            *entry_b_out = entry->groups[2].data[1];
        }
        break;
    }

    if (entry->groups[0].ids[0] == INVALID_IDX_U8) {
        *entry_a_out = NULL;
    } else {
        *entry_a_out = entry->groups[0].data[0];
    }
    if (entry->groups[0].ids[1] == INVALID_IDX_U8) {
        *entry_b_out = NULL;
    } else {
        *entry_b_out = entry->groups[0].data[1];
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

    HangarEntry *entry;
    u32 flag_id;

    if (hangar_idx < g_hud_radar_entry_count) {
        entry = &((HangarEntry *)g_hud_radar_entries)[hangar_idx];
        if (F5_PTR_GET(entry->def, RadarMapDef) != NULL) {
            flag_id = get_flag_id(F5_PTR_GET(entry->def, RadarMapDef)->flag_id);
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
    if ((((RadarGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_UNLOCK_ALL_CRAFT) && (craft_type != CRAFT_AAT_TANK) && (craft_type != CRAFT_SITH_INFILTRATOR) && (craft_type != CRAFT_SWAMP_SPEEDER)) {
        return 1;
    }
    cur_level = g_current_level_id;
    max_level = ((RadarGameCtx *)g_game_ctx)->max_level;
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
            if (((RadarGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_UNLOCK_AAT_TANK) {
                return 1;
            }
            return medal_has_min_tier_up_to(MEDAL_PLATINUM, 0x13, ((RadarGameCtx *)g_game_ctx)->medal_data, craft_type) != 0;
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
            if (((RadarGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_UNLOCK_SWAMP_SPEEDER) {
                return 1;
            }
            return medal_has_min_tier_up_to(MEDAL_PLATINUM, 0x13, ((RadarGameCtx *)g_game_ctx)->medal_data, craft_type) != 0;
        case CRAFT_TF_GUNBOAT:
            if (max_level >= 9) {
                return 1;
            }
            break;
        case CRAFT_SITH_INFILTRATOR:
            if (((RadarGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_UNLOCK_SITH_INFILTRATOR) {
                return 1;
            }
            return medal_has_min_tier_up_to(MEDAL_GOLD, 0x12, ((RadarGameCtx *)g_game_ctx)->medal_data, craft_type) != 0;
        }
    }
    return 0;
}

s32 hud_radar_slot_select(s32 craft_type) {

    if ((g_current_level_id != LEVEL_GLACIAL_GRAVE) || (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)) {
        if (craft_type == F5_PTR(RadarCraftObj, g_player_ship)->state) {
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

    if ((((RadarGameCtx *)g_game_ctx)->flags & GAME_OPT_CHEAT_SECRET_CAR) && (craft_type == CRAFT_GIAN_SPEEDER)) {
        if (g_current_level_id == LEVEL_HUTTS_RETREAT) {
            return k_player_craft_rcar_cnd_model;
        }
        return k_player_craft_rcar_model;
    }
    return k_player_craft_model_names[craft_type];
}

void hud_radar_model_init(HangarEntry *hangar, HangarVehicleSlot *model) {

    Vec3f64 rot_quat;
    Vec3f64 model_offset;
    f32 scale;
    f32 norm_scale;
    RadarHobInst *sub;
    RadarHobDef *inner;
    Vec3f *pos_out;
    s32 craft_type;

    craft_type = model->typeIdx;
    model_asset_load_by_name(get_slot(craft_type), craft_type);
    sub = hob_inst_create(get_slot(model->typeIdx), 0);
    inner = F5_PTR_GET(sub->def, RadarHobDef);
    model->scale2 = inner->scale * 0.008f;
    norm_scale = model->scale2 * (3.0f / (sqrtf(inner->scale_z) * model->scale2));
    F5_PTR_SET(model->model, RadarHobInst, sub);
    model->scale2 = norm_scale;
    if (model->typeIdx == CRAFT_STAP) {
        model->scale2 = norm_scale * 0.8f;
    }
    model->scale = F5_PTR_GET(F5_PTR_GET(model->model, RadarHobInst)->def, RadarHobDef)->scale_y * model->scale2;
    model_set_light_list_recursive(F5_PTR_GET(model->model, RadarHobInst)->light_node, &hangar->light_a);
    quat_from_cardinal_axis_angle(&rot_quat, AXIS_Y, model->angle);
    pos_out = &model->offset;
    quat_rotate_vector(&rot_quat, ((Vec3f *)k_hud_radar_camera_offset), pos_out);
    model_offset.v = F5_PTR_GET(F5_PTR_GET(model->model, RadarHobInst)->def, RadarHobDef)->center;
    scale = model->scale2;
    model_offset.v.x *= scale;
    model_offset.v.y *= scale;
    model_offset.v.z *= scale;
    model->offset.x -= model_offset.v.x;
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

u32 hud_radar_light_setup(HangarEntry *hangar) {

    Mat64 hangar_mtx;
    Vec3f64 rot_light_dir;
    RadarLight *ambient_light = &hangar->light_a;
    RadarLight *dir_light = &hangar->light_b;
    s32 slot = 1;
    s32 saved_slot = 0;
    u32 craft_idx;
    u8 active_craft;

    ambient_light->color.x = 0.2f;
    ambient_light->color.y = 0.2f;
    ambient_light->color.z = 0.2f;
    hangar->numVehicles = 0;
    ambient_light->enabled = 0;
    dir_light->enabled = 1;
    vec_set(&hangar->light_b.dir, 1.0f, 1.0f, -1.0f);
    vec_normalize(&hangar->light_b.dir);
    F5_PTR_SET(hangar->light_a.next, struct RadarLight, dir_light);
    F5_PTR_SET(hangar->light_b.next, struct RadarLight, NULL);
    dir_light->intensity = 10000.0f;
    dir_light->color.x = 1.0f;
    dir_light->color.y = 1.0f;
    dir_light->color.z = 1.0f;

    if (!(g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)) {
        pose_to_mtx34_scaled(&hangar_mtx, hangar, 1.0f);
        mtx34_transform_point(&hangar_mtx, &hangar->light_b.dir, &rot_light_dir);
        rot_light_dir.v.y = -rot_light_dir.v.y;
        dir_light->dir = rot_light_dir.v;
    }

    if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
        active_craft = F5_U32_B3(&F5_PTR(RadarCraftObj, g_player_ship)->state);
    } else {
        active_craft = k_hud_radar_level_flags[g_current_level_id];
    }

    for (craft_idx = 1; craft_idx < 12; craft_idx++) {
        if (hud_radar_slot_select(craft_idx) != 0) {
            if (craft_idx == active_craft) {
                saved_slot = slot;
                slot = 0;
            }
            hangar->vehicles[slot].typeIdx = craft_idx;
            if (slot == 0) {
                hangar->vehicles[0].angle = 0.0f;
                hud_radar_model_init(hangar, &hangar->vehicles[0]);
            } else {
                hangar->vehicles[slot].active = 0;
                F5_PTR_SET(hangar->vehicles[slot].model, RadarHobInst, NULL);
            }
            hangar->numVehicles++;
            if (craft_idx == active_craft) {
                slot = saved_slot;
            } else {
                slot++;
            }
        }
    }

    if (hangar->numVehicles != 0) {
        f32 step = 360.0f / (f32)hangar->numVehicles;
        f32 angle = 0.0f;
        for (craft_idx = 0; craft_idx < hangar->numVehicles; craft_idx++) {
            hangar->vehicles[craft_idx].angle = angle;
            angle += step;
        }
    }

    hangar->initialized = 1;
    return hangar->numVehicles;
}

void hud_radar_speech_update(f32 dt) {

    HangarEntry *entry;

    g_hud_radar_fade_timer -= dt;
    entry = &((HangarEntry *)g_hud_radar_entries)[g_hud_radar_current_entry];
    if (g_hud_radar_fade_timer < 0.0f) {
        if (k_hud_radar_speech_ids[entry->vehicles[entry->curIdx].typeIdx] != 0) {
            speech_queue_front(k_hud_radar_speech_ids[entry->vehicles[entry->curIdx].typeIdx] - 1, 0x73, 0.0f, RADAR_SPEECH_FLAG_PAUSED);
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

void hud_radar_pose_init(RadarMapDef *pose) {

    HangarEntry *slot = &((HangarEntry *)g_hud_radar_entries)[g_hud_radar_entry_count++];
    u32 item_idx;

    if (pose != NULL) {
        pose_set_euler(&slot->pose, pose->rot_x, pose->rot_y, pose->rot_z);
        slot->pose.pos = pose->pos;
        slot->pose.vel.x = slot->pose.vel.y = slot->pose.vel.z = 0.0f;
        F5_PTR_SET(slot->def, RadarMapDef, pose);
        F5_PTR_SET(slot->model, RadarHobInst, NULL);
    } else {
        F5_PTR_SET(slot->def, RadarMapDef, NULL);
        slot->pose = (*(Pose48 *)g_cam_orbit_target_pose);
        F5_PTR_SET(slot->model, RadarHobInst, NULL);
        hud_radar_flames_bind();
    }
    for (item_idx = 0; item_idx < 12; item_idx++) {
        F5_PTR_SET(slot->vehicles[item_idx].model, RadarHobInst, NULL);
        slot->vehicles[item_idx].typeIdx = 0;
        zero_vec3(&slot->vehicles[item_idx].offset);
    }
    slot->numVehicles = 0;
    *(s32 *)&slot->curAngle = 0;
    slot->curIdx = 0;
    slot->targetIdx = 0;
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
        F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_a)->next, void, ((RadarSprite *)g_hud_radar_arrow_sprite_b));
        ((RadarSprite *)g_hud_radar_arrow_sprite_a)->w = 1;
        ((RadarSprite *)g_hud_radar_arrow_sprite_a)->h = 1;
        F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_a)->tex, s16, &g_hud_radar_arrow_tex);
        ((RadarSprite *)g_hud_radar_arrow_sprite_a)->render_state = 0x02402003;
        ((RadarSprite *)g_hud_radar_arrow_sprite_a)->x = 0.0f;
        ((RadarSprite *)g_hud_radar_arrow_sprite_a)->z = 0.0f;
        ((RadarSprite *)g_hud_radar_arrow_sprite_a)->flags = 0;
        ((RadarSprite *)g_hud_radar_arrow_sprite_a)->color.a = 0xFF;
        ((RadarSprite *)g_hud_radar_arrow_sprite_a)->color.b = 0xFF;
        ((RadarSprite *)g_hud_radar_arrow_sprite_a)->color.g = 0xFF;
        ((RadarSprite *)g_hud_radar_arrow_sprite_a)->sx = sx;
        ((RadarSprite *)g_hud_radar_arrow_sprite_a)->color.r = 0xFF;
        F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_b)->next, void, (void *)0);
        ((RadarSprite *)g_hud_radar_arrow_sprite_b)->w = 1;
        ((RadarSprite *)g_hud_radar_arrow_sprite_b)->h = 1;
        F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_b)->tex, s16, &g_hud_radar_arrow_tex);
        ((RadarSprite *)g_hud_radar_arrow_sprite_b)->render_state = arrow_render_flags;
        ((RadarSprite *)g_hud_radar_arrow_sprite_b)->flags = 0;
        ((RadarSprite *)g_hud_radar_arrow_sprite_b)->sx = sx;
        ((RadarSprite *)g_hud_radar_arrow_sprite_b)->color.a = 0xFF;
        ((RadarSprite *)g_hud_radar_arrow_sprite_b)->color.b = 0xFF;
        ((RadarSprite *)g_hud_radar_arrow_sprite_a)->sy = sy;
        {
            f32 init_x = ((RadarSprite *)g_hud_radar_arrow_sprite_a)->x;
            ((RadarSprite *)g_hud_radar_arrow_sprite_b)->z = init_x;
            ((RadarSprite *)g_hud_radar_arrow_sprite_b)->sy = sy;
            ((RadarSprite *)g_hud_radar_arrow_sprite_a)->x = sx * init_x;
            ((RadarSprite *)g_hud_radar_arrow_sprite_a)->y = ((RadarSprite *)g_hud_radar_arrow_sprite_a)->y * sy;
            ((RadarSprite *)g_hud_radar_arrow_sprite_b)->x = sx * init_x;
        }
        base_scale = g_hud_radar_text_scale;
        ((RadarSprite *)g_hud_radar_arrow_sprite_b)->y = (g_hud_radar_text_slots[1].scale_x - ((base_scale * 0.7f) * ((40.0f / base_scale) * scale))) * sy;
        ((RadarSprite *)g_hud_radar_arrow_sprite_b)->color.g = 0xFF;
        ((RadarSprite *)g_hud_radar_arrow_sprite_b)->color.r = 0xFF;
    }
}

void hud_radar_models_load(void) {

    u32 entry_idx;
    s32 hp_idx;
    RadarHobInst *radar_model = NULL;

    for (entry_idx = 0; entry_idx < g_map_obj_count; entry_idx++) {
        if (F5_PTR_IDX_LOAD(F5_PTR_GET(g_map_obj_defs, void), entry_idx, RadarMapDef)->id == RADAR_HANGAR_MAP_OBJ_ID) {
            hud_radar_pose_init(F5_PTR_IDX_LOAD(F5_PTR_GET(g_map_obj_defs, void), entry_idx, RadarMapDef));
        }
    }
    for (entry_idx = 0; entry_idx < g_hud_radar_entry_count; entry_idx++) {
        HangarEntry *entry = &((HangarEntry *)g_hud_radar_entries)[entry_idx];

        if (F5_PTR_GET(entry->model, RadarHobInst) == NULL) {
            radar_model = hob_inst_create(F5_PTR_GET(entry->def, RadarMapDef)->model, 0);
            F5_PTR_SET(entry->model, RadarHobInst, radar_model);
            pose_to_mtx34_scaled(radar_model->xform_data, entry, F5_PTR_GET(radar_model->def, RadarHobDef)->scale * F5_PTR_GET(entry->def, RadarMapDef)->scale);
        }
        if (hob_inst_get_hardpoint_count(F5_PTR_GET(entry->model, RadarHobInst), "enta1", &hp_idx) != 0) {
            entry->groups[0].ids[0] = (u8)hp_idx;
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(entry->model, RadarHobInst), 0, 0, &hp_idx, entry->groups[0].data[0], 0, 0);
        } else {
            entry->groups[0].ids[0] = INVALID_IDX_U8;
        }
        if (hob_inst_get_hardpoint_count(F5_PTR_GET(entry->model, RadarHobInst), "enta2", &hp_idx) != 0) {
            entry->groups[0].ids[1] = (u8)hp_idx;
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(entry->model, RadarHobInst), 0, 0, &hp_idx, entry->groups[0].data[1], 0, 0);
        } else {
            entry->groups[0].ids[1] = INVALID_IDX_U8;
        }
        if (hob_inst_get_hardpoint_count(F5_PTR_GET(entry->model, RadarHobInst), "entg1", &hp_idx) != 0) {
            entry->groups[1].ids[0] = (u8)hp_idx;
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(entry->model, RadarHobInst), 0, 0, &hp_idx, entry->groups[1].data[0], 0, 0);
        } else {
            entry->groups[1].ids[0] = INVALID_IDX_U8;
        }
        if (hob_inst_get_hardpoint_count(F5_PTR_GET(entry->model, RadarHobInst), "entg2", &hp_idx) != 0) {
            entry->groups[1].ids[1] = (u8)hp_idx;
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(entry->model, RadarHobInst), 0, 0, &hp_idx, entry->groups[1].data[1], 0, 0);
        } else {
            entry->groups[1].ids[1] = INVALID_IDX_U8;
        }
        if (hob_inst_get_hardpoint_count(F5_PTR_GET(entry->model, RadarHobInst), "entw1", &hp_idx) != 0) {
            entry->groups[2].ids[0] = (u8)hp_idx;
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(entry->model, RadarHobInst), 0, 0, &hp_idx, entry->groups[2].data[0], 0, 0);
        } else {
            entry->groups[2].ids[0] = INVALID_IDX_U8;
        }
        if (hob_inst_get_hardpoint_count(F5_PTR_GET(entry->model, RadarHobInst), "entw2", &hp_idx) != 0) {
            entry->groups[2].ids[1] = (u8)hp_idx;
            hob_inst_get_hardpoint_indexed(F5_PTR_GET(entry->model, RadarHobInst), 0, 0, &hp_idx, entry->groups[2].data[1], 0, 0);
        } else {
            entry->groups[2].ids[1] = INVALID_IDX_U8;
        }
        if (radar_model != NULL) {
            hob_inst_destroy(radar_model);
            radar_model = NULL;
            F5_PTR_SET(entry->model, RadarHobInst, NULL);
        }
    }
}

void hud_radar_level_exit(s32 hangar_idx, u8 hangar_type, s32 is_interior) {

    HangarEntry *entry;
    u32 slot_idx;
    f32 letterbox_y;
    char *primary_wpn_str;

    if (g_mission_flags & MISSION_FLAG_HANGAR_ACTIVE) {
        return;
    }
    g_mission_flags |= (MISSION_FLAG_HANGAR_ACTIVE | MISSION_FLAG_PAUSED);
    if (is_interior != 0) {
        Vec3f *player_pos = &F5_PTR_GET(F5_PTR_GET(((RadarCraftMgr *)g_player_craft_mgr)->player, RadarCraftObj)->sub, RadarCraftSub)->pos;
        (*(Vec3f *)g_cam_orbit_target_pose) = *player_pos;
        g_mission_flags |= MISSION_FLAG_HANGAR_INTERIOR;
        hud_radar_pose_init(NULL);
        hangar_idx = g_hud_radar_entry_count - 1;
        camera_enter_orbit_mode(0, F5_PTR_GET(F5_PTR_GET(((RadarCraftMgr *)g_player_craft_mgr)->player, RadarCraftObj)->sub, RadarCraftSub)->orbit_angle, ((Vec3f *)g_cam_orbit_target_pose));
        sound_push_song_group(0x31);
        sound_load_song_data(0x31);
    } else {
        g_mission_flags &= ~MISSION_FLAG_HANGAR_INTERIOR;
    }

    g_hud_radar_current_entry = hangar_idx;
    g_hud_radar_current_type = hangar_type;
    entry = &((HangarEntry *)g_hud_radar_entries)[hangar_idx];
    for (slot_idx = 0; slot_idx < 12; slot_idx++) {
        F5_PTR_SET(entry->vehicles[slot_idx].model, RadarHobInst, NULL);
        entry->vehicles[slot_idx].active = 0;
    }
    *(s32 *)&entry->curAngle = 0;
    entry->curIdx = 0;
    entry->targetIdx = 0;
    *(s32 *)&entry->timer = 0;
    entry->initialized = 0;
    g_hud_radar_letterbox_target = 0;
    entry->spinAngle = 180.0f;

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

    sprintf(g_hud_radar_text_buffer, k_str_s_2, string_table_get(k_hud_radar_vehicle_name_ids[F5_PTR_GET(((RadarCraftMgr *)g_player_craft_mgr)->player, RadarCraftObj)->state]));
    ui_text_layout(1, g_hud_radar_text_buffer, 1.0f, -1);

    if (((RadarGameCtx *)g_game_ctx)->upgrades & UPGRADE_ADV_BLASTER) {
        primary_wpn_str = string_table_get(0x32);
    } else {
        primary_wpn_str = string_table_get(0x25);
    }
    sprintf(g_hud_radar_text_buffer, k_str_s_s_2, string_table_get(0x20), primary_wpn_str);
    ui_text_layout(2, g_hud_radar_text_buffer, 1.0f, -1);

    {
        char *secondary_wpn_str;
        switch (k_craft_secondary_weapons[F5_PTR_GET(((RadarCraftMgr *)g_player_craft_mgr)->player, RadarCraftObj)->state]) {
        case SEC_WPN_TORPEDO:
            if (((RadarGameCtx *)g_game_ctx)->upgrades & UPGRADE_ADV_TORPEDO) {
                secondary_wpn_str = string_table_get(0x29);
            } else if (((RadarGameCtx *)g_game_ctx)->upgrades & UPGRADE_HOMING_TORPEDO) {
                secondary_wpn_str = string_table_get(0x33);
            } else {
                secondary_wpn_str = string_table_get(0x28);
            }
            break;
        case SEC_WPN_STAP_CHARGE:
            secondary_wpn_str = string_table_get(0x26);
            break;
        case SEC_WPN_MISSILE:
            if (((RadarGameCtx *)g_game_ctx)->upgrades & UPGRADE_HOMING_MISSILE) {
                secondary_wpn_str = string_table_get(0x2E);
            } else if (((RadarGameCtx *)g_game_ctx)->upgrades & UPGRADE_ADV_MISSILE) {
                secondary_wpn_str = string_table_get(0x2D);
            } else if (((RadarGameCtx *)g_game_ctx)->upgrades & UPGRADE_CLUSTER_MISSILE) {
                secondary_wpn_str = string_table_get(0x34);
            } else {
                secondary_wpn_str = string_table_get(0x2B);
            }
            break;
        case SEC_WPN_CLUSTER_BOMB:
            if (((RadarGameCtx *)g_game_ctx)->upgrades & UPGRADE_ADV_BOMBS) {
                secondary_wpn_str = string_table_get(0x36);
            } else {
                secondary_wpn_str = string_table_get(0x2F);
            }
            break;
        case SEC_WPN_BOMB:
            if (((RadarGameCtx *)g_game_ctx)->upgrades & UPGRADE_ADV_BOMBS) {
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
        if ((((RadarGameCtx *)g_game_ctx)->upgrades & UPGRADE_ADV_SHIELDS) && award_idx != 7) {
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
    craft_pad_rumble_stop(((RadarCraftMgr *)g_player_craft_mgr), 0);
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

    RadarHobInst *hangar_model;
    u32 slot_idx;
    HangarEntry *entry;

    entry = &((HangarEntry *)g_hud_radar_entries)[g_hud_radar_current_entry];
    for (slot_idx = 0; slot_idx < entry->numVehicles; slot_idx++) {
        if (entry->vehicles[slot_idx].active != 0) {
            entry->vehicles[slot_idx].active = 0;
        }
        if (F5_PTR_GET(entry->vehicles[slot_idx].model, RadarHobInst) != NULL) {
            hob_inst_destroy(F5_PTR_GET(entry->vehicles[slot_idx].model, RadarHobInst));
            F5_PTR_SET(entry->vehicles[slot_idx].model, RadarHobInst, NULL);
        }
    }
    if (!(g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) || (level_is_exiting() == 0)) {
        player_craft_swap_vehicle(((u8 *)g_player_craft_mgr), 0, entry->vehicles[entry->targetIdx].typeIdx);
    }
    if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
        hangar_model = F5_PTR_GET(entry->model, RadarHobInst);
        if (hangar_model != NULL) {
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
        u16 up = ((RadarGameCtx *)g_game_ctx)->upgrades;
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
        u16 up = ((RadarGameCtx *)g_game_ctx)->upgrades;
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
        if (((RadarGameCtx *)g_game_ctx)->upgrades & UPGRADE_ADV_BOMBS) {
            return string_table_get(0x36);
        }
        return string_table_get(0x2F);
    case SEC_WPN_BOMB:
        if (((RadarGameCtx *)g_game_ctx)->upgrades & UPGRADE_ADV_BOMBS) {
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

                if (F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(((RadarCraftMgr *)g_player_craft_mgr)->player, RadarCraftObj)->sub, RadarCraftSub)->thruster, void) != NULL) {
                    craft_thruster_fx_destroy(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(((RadarCraftMgr *)g_player_craft_mgr)->player, RadarCraftObj)->sub, RadarCraftSub)->thruster, void));
                    F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(((RadarCraftMgr *)g_player_craft_mgr)->player, RadarCraftObj)->sub, RadarCraftSub)->thruster, void, NULL);
                }
                if (F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(((RadarCraftMgr *)g_player_craft_mgr)->player, RadarCraftObj)->sub, RadarCraftSub)->model, void) != NULL) {
                    hob_inst_destroy(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(((RadarCraftMgr *)g_player_craft_mgr)->player, RadarCraftObj)->sub, RadarCraftSub)->model, void));
                    F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(((RadarCraftMgr *)g_player_craft_mgr)->player, RadarCraftObj)->sub, RadarCraftSub)->model, void, NULL);
                    actor_get_entry(((RadarCraftMgr *)g_player_craft_mgr)->playerId)->flags = 0;
                }
                if (F5_PTR_GET(F5_PTR_GET(((RadarCraftMgr *)g_player_craft_mgr)->player, RadarCraftObj)->sub, RadarCraftSub)->emitter_active != 0) {
                    sndRemoveEmitter(F5_PTR_GET(F5_PTR_GET(((RadarCraftMgr *)g_player_craft_mgr)->player, RadarCraftObj)->sub, RadarCraftSub)->emitter);
                    F5_PTR_GET(F5_PTR_GET(((RadarCraftMgr *)g_player_craft_mgr)->player, RadarCraftObj)->sub, RadarCraftSub)->emitter_active = 0;
                }
                hud_radar_light_setup(entry);
                g_hud_radar_fade_timer = 1.0f;

                sprintf(g_hud_radar_text_buffer, k_str_s_2, string_table_get(k_hud_radar_vehicle_name_ids[entry->vehicles[0].typeIdx]));
                ui_text_layout(1, g_hud_radar_text_buffer, 1.0f, -1);

                if (((RadarGameCtx *)g_game_ctx)->upgrades & UPGRADE_ADV_BLASTER) {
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
                if ((((RadarGameCtx *)g_game_ctx)->upgrades & UPGRADE_ADV_SHIELDS) && level_idx != 7) {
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
                    ((RadarSprite *)g_hud_radar_arrow_sprite_a)->y = arrow_y;
                    ((RadarSprite *)g_hud_radar_arrow_sprite_b)->y = arrow_y;
                    arrow_x = round_f32(((f32)F5_PTR_GET(title_slot->metrics, TextMetrics)->width * title_slot->scale) - (2.0f * (((RadarSprite *)g_hud_radar_arrow_sprite_a)->sx * 8.0f)));
                    ((RadarSprite *)g_hud_radar_arrow_sprite_a)->x = arrow_x;
                    ((RadarSprite *)g_hud_radar_arrow_sprite_b)->x = round_f32(-arrow_x - (((RadarSprite *)g_hud_radar_arrow_sprite_a)->sx * 8.0f));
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

                        if (((RadarGameCtx *)g_game_ctx)->upgrades & UPGRADE_ADV_BLASTER) {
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
                        if ((((RadarGameCtx *)g_game_ctx)->upgrades & UPGRADE_ADV_SHIELDS) && level_idx != 7) {
                            sprintf(g_hud_radar_text_buffer, k_str_s_3, string_table_get(0x31));
                        } else {
                            sprintf(g_hud_radar_text_buffer, k_hud_radar_text_format_empty);
                        }
                        ui_text_layout(4, g_hud_radar_text_buffer, 1.0f, -1);

                        if (entry->numVehicles >= 2U) {
                            TextSlot *title_slot = F5_PTR_GET(F5_PTR(TextSystem, g_ui_text_slots)->slot1, TextSlot);
                            f32 arrow_x = round_f32(((f32)F5_PTR_GET(title_slot->metrics, TextMetrics)->width * title_slot->scale) - (2.0f * (((RadarSprite *)g_hud_radar_arrow_sprite_a)->sx * 8.0f)));
                            ((RadarSprite *)g_hud_radar_arrow_sprite_a)->x = arrow_x;
                            ((RadarSprite *)g_hud_radar_arrow_sprite_b)->x = round_f32(-arrow_x - (((RadarSprite *)g_hud_radar_arrow_sprite_a)->sx * 8.0f));
                        }
                    }
                    if (entry->remAngle < step) {
                        if (F5_PTR_GET(entry->vehicles[entry->curIdx].model, RadarHobInst) != NULL) {
                            if (entry->vehicles[entry->curIdx].active != 0) {
                                entry->vehicles[entry->curIdx].active = 0;
                            }
                            hob_inst_destroy(F5_PTR_GET(entry->vehicles[entry->curIdx].model, RadarHobInst));
                            F5_PTR_SET(entry->vehicles[entry->curIdx].model, RadarHobInst, NULL);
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
                        if (F5_PTR_GET(entry->vehicles[entry->targetIdx].model, RadarHobInst) == NULL) {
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
    HangarEntry *entry;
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

    entry = &((HangarEntry *)g_hud_radar_entries)[g_hud_radar_current_entry];
    if (entry->initialized == 0) {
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
    entry->light_b.dir = right.v;
    vec3_add(&entry->light_b.dir, &entry->light_b.dir, &camPose.pose.fwd);
    vec3_normalize(&entry->light_b.dir);
    entry->light_b.dir.y = 1.0f;
    vec3_normalize(&entry->light_b.dir);
    vec3_set(&ones.v, 1.0f, 1.0f, 1.0f);

    for (item_idx = 0; item_idx < entry->numVehicles; item_idx++) {
        if ((F5_PTR_GET(entry->vehicles[item_idx].model, RadarHobInst) != NULL) && (F5_PTR_GET(F5_PTR_GET(entry->vehicles[item_idx].model, RadarHobInst)->def, RadarHobDef) != NULL)) {
            if (((s32)item_idx == entry->curIdx) || ((s32)item_idx == entry->targetIdx)) {
                f32 item_scale;
                RadarMtxBuf *render_mat;
                RadarMtxBuf *render_pos;

                pose_to_mtx34_scaled(&matA.m, F5_PTR_GET(render_args->pose, Pose48), 1.0f);
                matrix_identity_init(&matId.m);
                center.v = F5_PTR_GET(F5_PTR_GET(entry->vehicles[item_idx].model, RadarHobInst)->def, RadarHobDef)->center;
                item_scale = entry->vehicles[item_idx].scale2;
                center.v.x *= item_scale;
                center.v.y *= item_scale;
                center.v.z *= item_scale;
                cast_walk_rec_init_triple(&matId.m, center.v.x, center.v.y, center.v.z);
                rot_matrix_angle_neg_call(&matId.m, entry->curAngle);
                vec3_add_inplace(&matId.m, -center.v.x, -center.v.y, -center.v.z);
                mtx34_mul(&matA.m, &matId.m, &matTmp.m);
                matA.m = matTmp.m;

                pose_to_mtx34_scaled(&matB.m, F5_PTR_GET(render_args->pose, Pose48), entry->vehicles[item_idx].scale2);
                matB.m.trans.x = matB.m.trans.y = matB.m.trans.z = 0.0f;
                vec3_cross(&axis.v, &F5_PTR_GET(render_args->pose, Pose48)->up, &F5_PTR_GET(render_args->pose, Pose48)->fwd);
                drive_trig_pair_step(&matRot.m, &axis.v, -15.0f);
                mtx34_apply_quat(&matB.m, &matRot.m);
                drive_trig_pair_step(&matRot.m, &F5_PTR_GET(render_args->pose, Pose48)->up, entry->spinAngle);
                mtx34_apply_quat(&matB.m, &matRot.m);

                render_mat = F5_PTR_GET(F5_PTR_GET(entry->vehicles[item_idx].model, RadarHobInst)->model, RadarMtxBuf);
                render_mat->mat = matB.m;

                mtx34_transform_point(&matA.m, &entry->vehicles[item_idx].offset, &worldPos.v);
                render_pos = F5_PTR_GET(F5_PTR_GET(entry->vehicles[item_idx].model, RadarHobInst)->model, RadarMtxBuf);
                render_pos->mat.trans.x = worldPos.v.x;
                render_pos->mat.trans.y = worldPos.v.y;
                render_pos->mat.trans.z = worldPos.v.z;
                hob_inst_enqueue_draw(render_args, F5_PTR_GET(entry->vehicles[item_idx].model, RadarHobInst), 1, 3);
            }
        }
    }

    if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
        hud_radar_craft_render(render_args);
    }

    if (entry->curIdx != entry->targetIdx) {
        alpha = entry->remAngle / (g_hud_radar_anim_duration * 0.5f);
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

    if (entry->numVehicles >= 2U) {
        ((RadarSprite *)g_hud_radar_arrow_sprite_a)->color.a = (u32)(alpha * 255.0f);
        ((RadarSprite *)g_hud_radar_arrow_sprite_b)->color.a = (u32)(alpha * 255.0f);
        if (entry->curIdx != entry->targetIdx) {
            if (entry->rotDir != 0) {
                F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_b)->tex, void, &g_hud_radar_arrow_hi_texture);
                F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_a)->tex, void, &g_hud_radar_arrow_tex);
            } else {
                F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_a)->tex, void, &g_hud_radar_arrow_hi_texture);
                F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_b)->tex, void, &g_hud_radar_arrow_tex);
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
            F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_a)->tex, void, &g_hud_radar_arrow_tex);
            F5_PTR_SET(((RadarSprite *)g_hud_radar_arrow_sprite_b)->tex, void, &g_hud_radar_arrow_tex);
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
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->model, RadarMtxBuf)->mat.m, ((s32 *)g_cam_orbit_target_pose), F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->def, RadarHobDef)->scale * 0.01);
            model_set_light_list_recursive(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->light_node, ((s32 *)g_hud_radar_light));
        }
    }
    part_num = 1;
    {
        s32 part_idx;
        for (part_idx = 0; part_idx < 4; part_idx++, part_num++, inst_idx++) {
            sprintf(model_name, "r%d", part_num);
            model_asset_load_by_name(model_name);
            F5_PTR_SET(g_hud_radar_model_instances[inst_idx], void, hob_inst_create(model_name, 0));
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->model, RadarMtxBuf)->mat.m, ((s32 *)g_cam_orbit_target_pose), F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->def, RadarHobDef)->scale * 0.01);
            model_set_light_list_recursive(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->light_node, ((s32 *)g_hud_radar_light));
        }
    }
    part_num = 1;
    {
        s32 part_idx;
        for (part_idx = 0; part_idx < 4; part_idx++, part_num++, inst_idx++) {
            sprintf(model_name, "wk%d", part_num);
            model_asset_load_by_name(model_name);
            F5_PTR_SET(g_hud_radar_model_instances[inst_idx], void, hob_inst_create(model_name, 0));
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->model, RadarMtxBuf)->mat.m, ((s32 *)g_cam_orbit_target_pose), F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->def, RadarHobDef)->scale * 0.01);
            model_set_light_list_recursive(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->light_node, ((s32 *)g_hud_radar_light));
        }
    }
    part_num = 1;
    {
        s32 part_idx;
        for (part_idx = 0; part_idx < 5; part_idx++, part_num++, inst_idx++) {
            sprintf(model_name, "wl0%d", part_num);
            model_asset_load_by_name(model_name);
            F5_PTR_SET(g_hud_radar_model_instances[inst_idx], void, hob_inst_create(model_name, 0));
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->model, RadarMtxBuf)->mat.m, ((s32 *)g_cam_orbit_target_pose), F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->def, RadarHobDef)->scale * 0.01);
            model_set_light_list_recursive(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->light_node, ((s32 *)g_hud_radar_light));
        }
    }
    part_num = 1;
    {
        s32 part_idx;
        for (part_idx = 0; part_idx < 1; part_idx++, part_num++, inst_idx++) {
            sprintf(model_name, "k%d", part_num);
            model_asset_load_by_name(model_name);
            F5_PTR_SET(g_hud_radar_model_instances[inst_idx], void, hob_inst_create(model_name, 0));
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->model, RadarMtxBuf)->mat.m, ((s32 *)g_cam_orbit_target_pose), F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->def, RadarHobDef)->scale * 0.01);
            model_set_light_list_recursive(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->light_node, ((s32 *)g_hud_radar_light));
        }
    }
}

#define LOAD_GROUP_FMT(fmt, count) \
    do { \
        s32 part_idx; \
        for (part_num = 1, part_idx = 0; part_idx < (count); part_idx++, part_num++, inst_idx++) { \
            RadarHobInst *obj; \
            sprintf(model_name, (fmt), part_num); \
            model_asset_load_by_name(model_name); \
            obj = hob_inst_create(model_name, 0); \
            F5_PTR_SET(g_hud_radar_model_instances[inst_idx], void, obj); \
            pose_to_mtx34_scaled(F5_PTR_GET(obj->model, RadarMtxBuf)->mat.m, &g_cam_orbit_target_pose, F5_PTR_GET(obj->def, RadarHobDef)->scale * 0.01); \
            model_set_light_list_recursive(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->light_node, &g_hud_radar_light); \
        } \
    } while (0)
#define LOAD_GROUP_SINGLE(fmt, count) \
    do { \
        s32 part_idx; \
        for (part_idx = 0; part_idx < (count); part_idx++, inst_idx++) { \
            RadarHobInst *obj; \
            sprintf(model_name, (fmt)); \
            model_asset_load_by_name(model_name); \
            obj = hob_inst_create(model_name, 0); \
            F5_PTR_SET(g_hud_radar_model_instances[inst_idx], void, obj); \
            pose_to_mtx34_scaled(F5_PTR_GET(obj->model, RadarMtxBuf)->mat.m, &g_cam_orbit_target_pose, F5_PTR_GET(obj->def, RadarHobDef)->scale * 0.01); \
            model_set_light_list_recursive(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->light_node, &g_hud_radar_light); \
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

    Pose64 craft_xform;
    Mat64 node_mtx;
    Mat64 rot_quat;
    Mat64 trans_mtx;
    Vec3f64 cam_offset;
    Mat64 mul_tmp;
    Mat64 base_mtx;
    Vec3f64 scaled_offset;
    HangarEntry *entry;
    f32 scale;
    f32 rel_scale;
    f32 intro_dur;

    g_hud_radar_fx_timer = 0.0f;
    entry = &((HangarEntry *)g_hud_radar_entries)[g_hud_radar_current_entry];
    g_hud_radar_camera_z_speed = 5.0f;
    intro_dur = 1.2f;
    g_hud_radar_camera_z_offset = -8.300003f;
    F5_PTR_SET(g_hud_radar_model_inst, void, (void *)(F5_PTR_GET(entry->vehicles[0].model, RadarHobInst)));
    scale = F5_PTR_GET(((RadarHobInst *)F5_PTR_GET(g_hud_radar_model_inst, void))->def, RadarHobDef)->scale * 0.008f;
    if (entry->vehicles[0].typeIdx == CRAFT_SITH_INFILTRATOR) {
        scale *= 0.4f;
    }
    g_hud_radar_model_scale = scale;
    craft_xform.pose = entry->pose;
    rel_scale = scale / entry->vehicles[0].scale2;
    vec3_add_scaled(&craft_xform.pose.pos, &craft_xform.pose.fwd, 26.5f);
    craft_xform.pose.pos.y -= k_hud_radar_model_y_offsets[entry->vehicles[0].typeIdx];
    (*(Vec3f *)g_hud_radar_camera_pos) = craft_xform.pose.pos;
    matrix_scale_init(&node_mtx, rel_scale, rel_scale, rel_scale);
    quat_from_cardinal_axis_angle(&rot_quat, AXIS_X, -15.0f);
    mtx34_apply_quat(&node_mtx, &rot_quat);
    quat_from_cardinal_axis_angle(&rot_quat, AXIS_NEG_Y, entry->spinAngle);
    mtx34_apply_quat(&node_mtx, &rot_quat);
    cam_offset.v = (*(Vec3f *)k_hud_radar_camera_offset);
    cast_walk_rec_init_triple(&trans_mtx, -cam_offset.v.x, -cam_offset.v.y, -cam_offset.v.z);
    mtx34_mul(&node_mtx, &trans_mtx, &mul_tmp);
    node_mtx.m = mul_tmp.m;
    pose_to_mtx34_scaled(&base_mtx, &craft_xform, 1.0f);
    mtx34_mul(&base_mtx, &node_mtx, &mul_tmp);
    node_mtx.m = mul_tmp.m;
    matrix_scatter_copy_orthonormalize(((Pose48 *)g_hud_radar_camera_xform), &node_mtx);
    scaled_offset.v = F5_PTR_GET(((RadarHobInst *)F5_PTR_GET(g_hud_radar_model_inst, void))->def, RadarHobDef)->center;
    scaled_offset.v.x *= scale;
    scaled_offset.v.y *= scale;
    scaled_offset.v.z *= scale;
    pose_to_mtx34_scaled(&node_mtx, ((Pose48 *)g_hud_radar_camera_xform), 1.0f);
    node_mtx.m.trans.x = node_mtx.m.trans.y = node_mtx.m.trans.z = 0.0f;
    mtx34_transform_point(&node_mtx, &scaled_offset.v, &cam_offset);
    ((Pose48 *)g_hud_radar_camera_xform)->pos.x += cam_offset.v.x;
    ((Pose48 *)g_hud_radar_camera_xform)->pos.y += cam_offset.v.y;
    ((Pose48 *)g_hud_radar_camera_xform)->pos.z += cam_offset.v.z;
    (*(Pose48 *)g_camera_slots) = (*(Pose48 *)g_hud_radar_camera_xform);
    (*(Pose48 *)g_hud_radar_camera_saved_xform) = (*(Pose48 *)g_hud_radar_camera_xform);
    g_hud_radar_camera_delta = ((Pose48 *)g_hud_radar_camera_xform)->pos;
    vec3_sub(&g_hud_radar_camera_delta, &craft_xform.pose.pos);
    g_hud_radar_camera_z_velocity = 5.0f;
    ((Pose48 *)g_hud_radar_camera_xform)->pos.z -= (intro_dur * 5.0f) + (intro_dur * 7.5f * intro_dur);
    craft_xform.pose.pos.z = entry->pose.pos.z + g_hud_radar_camera_z_offset;
    (*(Vec3f *)g_hud_radar_camera_pos) = craft_xform.pose.pos;
    F5_PTR_SET(g_hud_radar_thruster_fx, void, (void *)(craft_thruster_fx_create(((RadarHobInst *)F5_PTR_GET(g_hud_radar_model_inst, void)), 0)));
    engine_exhaust_create(((RadarHobInst *)F5_PTR_GET(g_hud_radar_model_inst, void)), &craft_xform.pose, entry->vehicles[0].typeIdx);
}

void hud_radar_craft_update(f32 dt) {

    Pose48 craft_pose;

    if (g_hud_radar_screen_mode == HANGAR_MODE_INTRO) {
        HangarEntry *entry = &((HangarEntry *)g_hud_radar_entries)[g_hud_radar_current_entry];
        f32 targetZ;

        g_hud_radar_fx_timer += dt;
        targetZ = entry->pose.pos.z + 26.5f;
        if (((Vec3f *)g_hud_radar_camera_pos)->z < targetZ) {
            g_hud_radar_camera_z_speed += dt * 40.0f;
            ((Vec3f *)g_hud_radar_camera_pos)->z += dt * g_hud_radar_camera_z_speed;
            if (((Vec3f *)g_hud_radar_camera_pos)->z > targetZ) {
                ((Vec3f *)g_hud_radar_camera_pos)->z = targetZ;
            }
            g_hud_radar_camera_z_velocity += dt * 15.0f;
            ((Pose48 *)g_hud_radar_camera_xform)->pos.z += g_hud_radar_camera_z_velocity * dt;
            if (((Pose48 *)g_hud_radar_camera_xform)->pos.z > ((Pose48 *)g_hud_radar_camera_saved_xform)->pos.z) {
                (*(Pose48 *)g_hud_radar_camera_xform) = (*(Pose48 *)g_hud_radar_camera_saved_xform);
            }
            (*(Pose48 *)g_camera_slots) = (*(Pose48 *)g_hud_radar_camera_xform);
            engine_exhaust_camera_update(((Vec3f *)g_hud_radar_camera_pos), dt);
        } else {
            s32 done;

            (*(Pose48 *)g_camera_slots) = (*(Pose48 *)g_hud_radar_camera_saved_xform);
            if (F5_PTR_GET(g_hud_radar_thruster_fx, void) != NULL) {
                craft_thruster_fx_destroy(F5_PTR_GET(g_hud_radar_thruster_fx, void));
                F5_PTR_SET(g_hud_radar_thruster_fx, void, NULL);
                engine_exhaust_shutdown();
            }
            if (((RadarLight *)g_hud_radar_light)->color.x > k_hud_radar_light_color_min) {
                f32 delta = dt * -2.0f;
                ((RadarLight *)g_hud_radar_light)->color.x += delta;
                if (((RadarLight *)g_hud_radar_light)->color.x < k_hud_radar_light_color_min) {
                    ((RadarLight *)g_hud_radar_light)->color.x = k_hud_radar_light_color_min;
                    ((RadarLight *)g_hud_radar_light)->color.y = k_hud_radar_light_color_min;
                    ((RadarLight *)g_hud_radar_light)->color.z = k_hud_radar_light_color_min;
                    done = 1;
                } else {
                    ((RadarLight *)g_hud_radar_light)->color.y += delta;
                    ((RadarLight *)g_hud_radar_light)->color.z += delta;
                    done = 0;
                }
            } else {
                done = 1;
            }
            if (done != 0) {
                g_hud_radar_screen_mode = HANGAR_MODE_SELECT;
                entry->light_a.color.x = 0.2f;
                entry->light_a.color.y = 0.2f;
                entry->light_a.color.z = 0.2f;
                entry->light_b.color.x = 1.0f;
                entry->light_b.color.y = 1.0f;
                entry->light_b.color.z = 1.0f;
                return;
            }
        }
        {
            f32 fade_t = g_hud_radar_fx_timer / 1.2f;
            if (fade_t < 1.0f) {
                f32 dir_bright, amb_bright;
                fade_t *= fade_t;
                dir_bright = fade_t + 0.0f;
                entry->light_b.color.x = dir_bright;
                amb_bright = fade_t * 0.2f + 0.0f;
                entry->light_b.color.y = dir_bright;
                entry->light_b.color.z = dir_bright;
                entry->light_a.color.x = amb_bright;
                entry->light_a.color.y = amb_bright;
                entry->light_a.color.z = amb_bright;
            }
        }
        craft_pose = entry->pose;
        craft_pose.pos = (*(Vec3f *)g_hud_radar_camera_pos);
        pose_to_mtx34_scaled(F5_PTR_GET(((RadarHobInst *)F5_PTR_GET(g_hud_radar_model_inst, void))->model, RadarMtxBuf)->mat.m, &craft_pose, g_hud_radar_model_scale);
    }
}

void hud_radar_craft_render(RadarFrameRenderArgs *viewport) {

    Pose64 craft_xform;
    Vec3f thruster_vel;
    HangarEntry *entry;
    s32 inst_idx;

    entry = &((HangarEntry *)g_hud_radar_entries)[g_hud_radar_current_entry];
    if ((g_hud_radar_screen_mode == HANGAR_MODE_INTRO) && (F5_PTR_GET(entry->vehicles[0].model, RadarHobInst) != NULL)) {
        craft_xform.pose = entry->pose;
        craft_xform.pose.pos = (*(Vec3f *)g_hud_radar_camera_pos);
        pose_to_mtx34_scaled(F5_PTR_GET(((RadarHobInst *)F5_PTR_GET(g_hud_radar_model_inst, void))->model, RadarMtxBuf)->mat.m, &craft_xform, g_hud_radar_model_scale);
        hob_inst_enqueue_draw(viewport, ((RadarHobInst *)F5_PTR_GET(g_hud_radar_model_inst, void)), 1, 3);
        thruster_vel.x = 0.0f;
        thruster_vel.y = 0.0f;
        thruster_vel.z = g_hud_radar_camera_z_speed * 10.0f;
        if (F5_PTR_GET(g_hud_radar_thruster_fx, void) != NULL) {
            craft_thruster_fx_update(F5_PTR_GET(g_hud_radar_thruster_fx, void), &thruster_vel, viewport->dt);
        }
    }
    engine_exhaust_submit(viewport, entry);
    if ((g_is_indoor_sector_level != 0) || (g_has_heightmap_terrain != 0)) {
        if (g_is_low_ram_4mb != 0) {
            for (inst_idx = 0; inst_idx < (s32)RADAR_FLAME_COUNT_4MB; inst_idx++) {
                if (F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst) != NULL) {
                    pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->model, RadarMtxBuf)->mat.m, entry, F5_PTR_GET(F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst)->def, RadarHobDef)->scale * 0.01);
                    hob_inst_enqueue_draw(viewport, F5_PTR_GET(g_hud_radar_model_instances[inst_idx], RadarHobInst), 1, 3);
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
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(inst_array[inst_idx], RadarHobInst)->model, RadarMtxBuf)->mat.m, entry, F5_PTR_GET(F5_PTR_GET(inst_array[inst_idx], RadarHobInst)->def, RadarHobDef)->scale * scale);
            hob_inst_enqueue_draw(viewport, F5_PTR_GET(inst_array[inst_idx], RadarHobInst), 1, 3);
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

Pose48 *hud_radar_autopilot_b(Pose48 *out_pose, s32 hangar_idx) {

    *out_pose = ((HangarEntry *)g_hud_radar_entries)[hangar_idx].pose;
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
        mem_zero_dcache(&((HangarEntry *)g_hud_radar_entries)[entry_idx], 0x51C);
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

    ((RadarLight *)g_hud_radar_light)->enabled = 0;
    F5_PTR_SET(((RadarLight *)g_hud_radar_light)->next, struct RadarLight, NULL);
    F5_PTR_SET(g_hud_radar_thruster_fx, void, NULL);
    ((RadarLight *)g_hud_radar_light)->color.x = 1.0f;
    ((RadarLight *)g_hud_radar_light)->color.y = 1.0f;
    ((RadarLight *)g_hud_radar_light)->color.z = 1.0f;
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
