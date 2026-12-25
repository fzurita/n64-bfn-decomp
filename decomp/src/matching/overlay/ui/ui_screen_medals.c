/* Merged Pure-C TU: overlay/ui/ui_screen_medals (13 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "n64_pad.h"
#include "f5_shared_types.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

typedef enum MedalsScreenState {
    MEDALS_STATE_INTRO   = 0,
    MEDALS_STATE_FADE    = 1,
    MEDALS_STATE_INPUT   = 2
} MedalsScreenState;

typedef enum MedalsTab {
    MEDALS_TAB_CONTINUE = 0,
    MEDALS_TAB_EXIT     = 1
} MedalsTab;

typedef struct {
    u8 pad_00[0x12];
    u16 medal_bits;
    u8 pad_14[0x04];
    u8 medals[0x14];
    u8 current_level;
    u8 pad_2D[0x08];
    u8 next_level;
    u8 save_slot;
} MedalSave;
typedef struct {
    s32 succeeded;
    u8 pad_04[0x0F];
    u8 medal_tier;
    u8 pad_14;
    u8 perfect;
    u8 pad_16;
    u8 completed;
} MedalMissionStats;
typedef struct {
    u8 pad_00[0x04];
    F5_PTR_CELL(void) music;
} MedalTab;
typedef struct {
    u8 a;
    u8 b;
} MedalLevelPair;
typedef struct MedalNode {
    F5_PTR_CELL(struct MedalNode) next;
} MedalNode;
typedef struct {
    u8 pad_00[0x10];
    MedalNode node;
} MedalRenderObj;
typedef struct {
    F5_PTR_CELL(MedalNode) head;
    s32 aux_head;
    s32 text_head;
    s32 layer_head;
    u8 pad_10[0x0C];
    f32 view_scale;
} MedalCanvasCtx;
typedef struct BfLayerRec {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 pos_y;
    /* 0x1C */ u8 pad_1c[0xC];
    /* 0x28 */ F5ColorRGBA color;
    /* 0x2C */ u8 pad_2c[0x8];
    /* 0x34 */ u8 alpha;
    /* 0x35 */ u8 pad_35[0x7];
} BfLayerRec;
typedef struct MedalFontData {
    /* 0x000 */ u8 pad_00[0x808];
    /* 0x808 */ u8 line_height;
} MedalFontData;
typedef struct MedalFont {
    /* 0x00 */ u8 pad_00[0x24];
               F5_PTR_CELL(MedalFontData) font_data;
} MedalFont;
typedef struct MedalAnimEntry {
    /* 0x00 */ u8 pad_00[0x17];
    /* 0x17 */ u8 alpha;
    /* 0x18 */ u8 pad_18[0x10];
} MedalAnimEntry;
typedef struct MedalLayerRecA {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ F5ColorRGBA color;
    /* 0x2C */ u8 pad_2c[0x10];
} MedalLayerRecA;
typedef struct MedalLayerRecB {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 pos_y;
    /* 0x1C */ u8 pad_1c[0x18];
    /* 0x34 */ u8 alpha;
    /* 0x35 */ u8 pad_35[0x7];
} MedalLayerRecB;
typedef struct MedalAnimScale {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 anim_scale;
    /* 0x14 */ u8 pad_14[0x14];
} MedalAnimScale;
typedef enum MedalMenuState {
    MEDAL_MENU_TAB_A = 0,
    MEDAL_MENU_TAB_B = 1
} MedalMenuState;
typedef struct {
    u8 a;
    u8 b;
} LevelPair;
typedef struct {
    u8 pad_00[0x04];
    f32 x;
    f32 y;
    u8 pad_0C[0x08];
    F5ColorRGBA color;
    u8 pad_18[0x0E];
    s16 flags;
} MenuSlot;
typedef struct {
    f32 x0, y0;
    f32 x4, y4;
    f32 x10, y10;
    f32 x11, y11;
} AltLayout;
typedef struct {
    u8 pad_00[0x04];
    u32 time;
    u8 pad_08[0x08];
    u16 kills;
    u8 accuracy;
    u8 bonus;
    s8 lives;
} MissionStats;
typedef struct {
    u32 time;
    u16 kills;
    u8 accuracy;
    u8 friendlies;
    u8 bonus;
    u8 lives;
} MedalReq;
typedef struct {
    u8 pad_00[0x18];
    u8 medals[32];
} SaveData;
typedef struct {
    u8 pad_00[0x08];
    F5_PTR_CELL(u16) char_flags;
    u8 pad_0C[0x08];
    f32 x;
    u8 pad_18[0x10];
    F5ColorRGBA color_a;
    F5ColorRGBA color_b;
} MenuTextObj;
typedef struct MedalModelNode {
               F5_PTR_CELL(struct MedalModelNode) next;
    /* 0x04 */ u8 flag;
    /* 0x05 */ u8 pad_05[0x4B];
} MedalModelNode;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} MedalVec3;
typedef struct {
    MedalVec3 v;
    u8 pad[0x34];
} MedalVec3Pad;
typedef struct {
    f32 m[4][4];
} MedalMtx44;
typedef struct {
    u8 pad_00[0x20];
    MedalVec3 ambient;
    u8 pad_2C[0x38];
    MedalVec3 dir0;
    MedalVec3 col0;
    u8 pad_7C[0x38];
    MedalVec3 dir1;
    MedalVec3 col1;
    u8 pad_CC[0x24];
} MedalLightGroup;
typedef struct {
    MedalVec3 c0;
    MedalVec3 c1;
} MedalColorPair;
typedef struct {
    f32 m[3][4];
} Mtx3x4;
typedef struct {
    u32 header;
    Mtx3x4 mtx;
} MedalMtxNode;
typedef struct {
    u8 pad_00[0x1C];
    F5_PTR_CELL(MedalMtxNode) mtx_node;
} MedalModelObj;
typedef struct MedalTextItem {
    /* 0x00 */ u8 pad_00[0x10];
               F5_PTR_CELL(void) model_ptr;
} MedalTextItem;
typedef struct MedalTextSub {
               F5_PTR_CELL(MedalTextItem) item;
    /* 0x04 */ u8 pad_04[0x40];
} MedalTextSub;
typedef struct MedalTextHdr {
    /* 0x00 */ u8 pad_00[0x14];
               F5_PTR_CELL(u16) count_ptr;
} MedalTextHdr;
typedef struct MedalTextArg {
               F5_PTR_CELL(MedalTextHdr) hdr;
    /* 0x04 */ u8 pad_04[0x1C];
    /* 0x20 */ MedalTextSub subs[1];
} MedalTextArg;
typedef struct MedalModelData {
    /* 0x00 */ u8 pad_00[0x50];
} MedalModelData;

extern f32 g_frame_dt;
extern u8 g_current_level_id;
extern u8 k_str_backdrop_bgm[];
extern u8 k_str_backdrop_bgn[];
extern u32 g_mission_flags;
extern MedalTab g_medals_tab_cfg;
extern u8 g_medals_screen_cfg_a[];
extern u8 g_medals_screen_cfg_b[];
extern MedalCanvasCtx g_ui_canvas_ctx;
extern F5_PTR_CELL(void) g_ui_fade_handle;
extern f32 g_ui_delta_time;
extern f32 g_medals_model_time;
extern f32 g_medals_fade_alpha;
extern s32 g_medals_succeeded;
extern s32 g_medals_new_medal;
extern s32 g_medals_screen_mode;
extern s32 g_medals_medal_tier;
extern s32 g_medals_tab;
extern s32 g_medals_exit_requested;
extern s32 g_medals_show_secondary;
extern s32 g_medals_intro_flags;
extern f32 g_medals_intro_scale;
extern F5_PTR_CELL(MedalFont) g_ui_primary_font;
extern s32 g_ui_initialized;
extern u8 g_mission_fail_reason_idx;
extern AltLayout g_medals_layout;
extern F5ColorRGBA g_medals_color_b;
extern const char k_str_vrml_medal_edge_medal_edge[];
extern const char k_str_vrml_medal_plate_medal_plate[];
extern const char k_str_vrml_medal_sparkle_medal_sparkle[];
extern const char k_str_vrml_medal2p_medal2p[];
extern const char k_str_vrml_mplatinum1_mplatinum1[];
extern const char k_str_vrml_mplatinum2_mplatinum2[];
extern const char k_str_vrml_mplatinum3_mplatinum3[];
extern const char k_str_vrml_mplatinum2p_mplatinum2p[];
extern const char k_str_medal_edge[];
extern const char k_str_medal_plate[];
extern const char k_str_medal_sparkle[];
extern const char k_str_medal2p[];
extern const char k_str_mplatinum1[];
extern const char k_str_mplatinum2[];
extern const char k_str_mplatinum3[];
extern const char k_str_mplatinum2p[];
extern F5_PTR_CELL(void) g_medals_model_platinum2p;
extern MedalColorPair g_medals_color_pairs[];
extern Vec3f g_medals_rotation_axis;
extern Vec3f g_medals_rotation_scale;
extern Vec3f g_medals_camera;

extern void pad_records_pump(void);
extern void ring_cursor_zeroer(void);
extern void dc0_retry_wait(void);
extern void c_memcpy(void *, void *, s32);
extern s32 ui_layer_list_build_active_chain(void *, s32);
extern f32 frame_timer_step_dt(void);
extern void pad_button_states_update(void);
extern void ui_credits_run(void);
extern void ui_screen_main_run(void);
extern s32 ui_screen_briefing_run(s32);
extern s32 ui_screen_mission_select_run(u8);
extern void ui_screen_begin(s32, s32, s32, s32, s32, s32, void *, void *, void *, void *);
extern void ui_anim_begin_in(void);
extern void ui_screen_end(void);
extern s32 ui_text_slots_build_list(void);
extern void ui_anim_begin_out(void);
extern void save_slot_save(u8);
extern s32 medal_has_min_tier_up_to(s32, s32, u8 *);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(s32);
extern void dl_segment_begin(void *);
extern s32 ui_anim_track_eval(s32, f32 *);
extern void ui_sfx_move(void);
extern s32 sprintf(u8 *, const char *, ...);
extern void medal_info_load(void);
extern u8 medal_eval_level_tier(u8, MissionStats *);
extern F5_RET_ABI(u8, s32) medal_calc_accuracy_pct(MissionStats *);
extern void save_highscore_submit(u8);
extern s32 medal_calc_rank_from_levels(u8 *);
extern MedalReq *medal_load_tier_threshold(u8, u8);
extern s32 medal_eval_criteria_mask(MedalReq *, MissionStats *);
extern void mem_zero_dcache(void *, s32);
extern void hob_model_load(void *, s32, s32, s32, s32, s32, s32);
extern void *hob_inst_create(void *, s32);
extern void rot_matrix_angle_neg_call(MedalMtx44 *, f32);
extern void rot_matrix_angle_scaled_call(MedalMtx44 *, f32);
extern void sincos_rotate_buffer_apply(MedalMtx44 *, f32);
extern void rot_matrix_angle_fill(MedalMtx44 *, f32);
extern void math_scalar_util_4(MedalMtx44 *, MedalVec3 *, MedalVec3 *);
extern void logo_float_table_fill(Vec3f *, f32);
extern void matrix_identity_init(void *);
extern void matrix_scale_init(void *, f32, f32, f32);
extern void math_scalar_util_3(void *, void *, void *);
extern f32 __cosf(f32);
extern f32 sinf(f32);
extern void ui_sfx_back();
extern s32 ui_layer_place();
void ui_screen_medals_intro_update(s32 *state_out);
void ui_screen_medals_fade_in(s32 *state_out, s32 *done_out);
void ui_screen_medals_layout(void);
void ui_screen_medals_assets_init(void);
void ui_screen_medals_lighting_update(void);
void ui_screen_medals_model_update(s32 mode);
void ui_screen_medals_back_input(s32 *state_out);
u32 ui_screen_medals_button_text(void);
void ui_screen_medals_layer_init(void);
void ui_screen_medals_bind_models(MedalTextArg *model, s32 light_idx);
void ui_screen_medals_camera_init(void);

typedef union MedalsLevelPairsUnion {
    MedalLevelPair pairs[1];
    LevelPair alt_pairs[1];
} MedalsLevelPairsUnion;
extern MedalsLevelPairsUnion g_medals_level_pairs;

typedef union MedalsScreenDataUnion {
    u8 raw[1];
    MedalAnimEntry alphas[1];
    MedalAnimScale scales[1];
    MenuSlot slots[12];
} MedalsScreenDataUnion;
extern MedalsScreenDataUnion g_medals_screen_data;

extern void *heap_alloc(u32, u16);
extern u8 g_game_ctx[];
extern u8 g_mission_outcome[];
extern F5_PTR_CELL(void) g_medals_model_edge;
extern F5_PTR_CELL(void) g_medals_model_plate;
extern F5_PTR_CELL(void) g_medals_model_sparkle;
extern F5_PTR_CELL(void) g_medals_model_2p;
extern F5_PTR_CELL(void) g_medals_model_platinum1;
extern F5_PTR_CELL(void) g_medals_model_platinum2;
extern F5_PTR_CELL(void) g_medals_model_platinum3;
extern void *string_table_get(s32);
extern void ui_text_layout(s32, void *, f32, s32);
extern F5Ptr32 g_ui_layer_pool;
extern F5Ptr32 g_ui_text_slots;
extern F5_PTR_CELL(void) g_medals_model_data;

void ui_screen_medals_run(void) {

    u32 state;
    s32 done;
    void *saved_layout;
    s32 level_id;
    s32 screen_id;

    level_id = 0;
    if (g_current_level_id == LEVEL_ATTRACT_THEED) {
        ui_credits_run();
        ui_screen_main_run();
        return;
    }
    if (((MedalMissionStats *)g_mission_outcome)->completed == 0) {
        if (g_current_level_id == LEVEL_LIBERATION_OF_CAMP_4) {
            level_id = g_current_level_id;
            g_current_level_id = LEVEL_QUEENS_GAMBIT;
        }
        if (g_current_level_id == LEVEL_BONUS_1) {
            ((MedalMissionStats *)g_mission_outcome)->medal_tier = 0xA;
        }
        g_medals_succeeded = ((MedalMissionStats *)g_mission_outcome)->succeeded;
        g_medals_screen_mode = (((MedalMissionStats *)g_mission_outcome)->succeeded == 0 && ((MedalMissionStats *)g_mission_outcome)->perfect == g_medals_level_pairs.pairs[g_current_level_id - 1].b);
        g_medals_new_medal = (((MedalMissionStats *)g_mission_outcome)->succeeded != 0) ? (((MedalMissionStats *)g_mission_outcome)->medal_tier != MEDAL_NONE) : 0;
        if (g_medals_succeeded != 0) {
            screen_id = 0x3E;
        } else {
            screen_id = (g_medals_screen_mode != 0) ? 0x40 : 0x3F;
        }
        g_medals_show_secondary = ((g_medals_succeeded != 0 && g_current_level_id < LEVEL_DROID_CONTROL_SHIP) || (g_medals_succeeded == 0 && g_medals_screen_mode == 0));
        F5_PTR_SET(g_medals_tab_cfg.music, void, (g_medals_succeeded != 0) ? k_str_backdrop_bgm : k_str_backdrop_bgn);
        ui_screen_begin(2, screen_id, 1, 0xC, 1, 3, &g_medals_tab_cfg, g_medals_screen_data.raw, g_medals_screen_cfg_a, g_medals_screen_cfg_b);
        saved_layout = heap_alloc(0x1E0, 0);
        c_memcpy(saved_layout, g_medals_screen_data.raw, 0x1E0);
        ui_screen_medals_layout();
        g_medals_medal_tier = ((MedalSave *)g_game_ctx)->medals[g_current_level_id];
        ui_screen_medals_layer_init();
        ui_screen_medals_assets_init();
        g_ui_canvas_ctx.view_scale = 0.390625f;
        if (g_medals_succeeded != 0) {
            if (((MedalMissionStats *)g_mission_outcome)->medal_tier != MEDAL_NONE && g_current_level_id != LEVEL_BONUS_1) {
                ((MedalSave *)g_game_ctx)->medal_bits |= (1 << (((MedalMissionStats *)g_mission_outcome)->medal_tier - 1));
            }
            if (g_medals_succeeded != 0 && g_current_level_id < LEVEL_DROID_CONTROL_SHIP) {
                if (g_current_level_id == ((MedalSave *)g_game_ctx)->current_level) {
                    ((MedalSave *)g_game_ctx)->current_level++;
                } else if (g_current_level_id == LEVEL_QUEENS_GAMBIT && ((MedalSave *)g_game_ctx)->current_level == 0xC) {
                    ((MedalSave *)g_game_ctx)->current_level = 0xE;
                }
            }
        }
        if (medal_has_min_tier_up_to(MEDAL_BRONZE, 0x10, ((MedalSave *)g_game_ctx)->medals) != 0) {
            ((MedalSave *)g_game_ctx)->current_level = 0x11;
            if (medal_has_min_tier_up_to(MEDAL_SILVER, 0x11, ((MedalSave *)g_game_ctx)->medals) != 0) {
                ((MedalSave *)g_game_ctx)->current_level = 0x12;
                if (medal_has_min_tier_up_to(MEDAL_GOLD, 0x12, ((MedalSave *)g_game_ctx)->medals) != 0) {
                    ((MedalSave *)g_game_ctx)->current_level = 0x13;
                }
            }
        }
        save_slot_save(((MedalSave *)g_game_ctx)->save_slot);
        ui_anim_begin_in();
        if (g_medals_new_medal != 0) {
            state = MEDALS_STATE_INTRO;
        } else {
            state = MEDALS_STATE_FADE;
        }
        g_medals_tab = MEDALS_TAB_CONTINUE;
        g_frame_dt = 0.0f;
        done = 0;
        g_medals_model_time = 0.0f;
        g_medals_fade_alpha = 0.0f;
        while (1) {
            g_ui_delta_time = frame_timer_step_dt();
            g_frame_dt += g_ui_delta_time;
            pad_records_pump();
            pad_button_states_update();
            switch (state) {
            case MEDALS_STATE_INTRO:
                ui_screen_medals_intro_update(&state);
                break;
            case MEDALS_STATE_FADE:
                ui_screen_medals_fade_in(&state, &done);
                if (state != MEDALS_STATE_FADE) {
                    ui_anim_begin_out();
                }
                break;
            case MEDALS_STATE_INPUT:
                ui_screen_medals_back_input(&state);
                break;
            }
            if (done != 0) {
                break;
            }
            dc0_retry_wait();
            g_ui_canvas_ctx.layer_head = ui_layer_list_build_active_chain(F5_PTR_GET(g_ui_fade_handle, void), -1);
            g_ui_canvas_ctx.text_head = ui_text_slots_build_list();
            F5_PTR_SET(g_ui_canvas_ctx.head, MedalNode, NULL);
            ui_screen_medals_camera_init();
            ui_screen_medals_model_update(1);
            ui_screen_medals_lighting_update();
            if (g_medals_succeeded == 0 || g_medals_medal_tier == MEDAL_NONE) {
                F5_PTR_SET(((MedalRenderObj *)F5_PTR_GET(g_medals_model_sparkle, void))->node.next, struct MedalNode, F5_PTR_GET(g_ui_canvas_ctx.head, MedalNode));
                F5_PTR_SET(g_ui_canvas_ctx.head, MedalNode, &((MedalRenderObj *)F5_PTR_GET(g_medals_model_sparkle, void))->node);
            } else if (g_medals_medal_tier == MEDAL_PLATINUM) {
                F5_PTR_SET(((MedalRenderObj *)F5_PTR_GET(g_medals_model_platinum1, void))->node.next, struct MedalNode, F5_PTR_GET(g_ui_canvas_ctx.head, MedalNode));
                F5_PTR_SET(((MedalRenderObj *)F5_PTR_GET(g_medals_model_platinum2, void))->node.next, struct MedalNode, &((MedalRenderObj *)F5_PTR_GET(g_medals_model_platinum1, void))->node);
                F5_PTR_SET(((MedalRenderObj *)F5_PTR_GET(g_medals_model_platinum3, void))->node.next, struct MedalNode, &((MedalRenderObj *)F5_PTR_GET(g_medals_model_platinum2, void))->node);
                F5_PTR_SET(g_ui_canvas_ctx.head, MedalNode, &((MedalRenderObj *)F5_PTR_GET(g_medals_model_platinum3, void))->node);
            } else {
                F5_PTR_SET(((MedalRenderObj *)F5_PTR_GET(g_medals_model_edge, void))->node.next, struct MedalNode, F5_PTR_GET(g_ui_canvas_ctx.head, MedalNode));
                F5_PTR_SET(((MedalRenderObj *)F5_PTR_GET(g_medals_model_plate, void))->node.next, struct MedalNode, &((MedalRenderObj *)F5_PTR_GET(g_medals_model_edge, void))->node);
                F5_PTR_SET(((MedalRenderObj *)F5_PTR_GET(g_medals_model_sparkle, void))->node.next, struct MedalNode, &((MedalRenderObj *)F5_PTR_GET(g_medals_model_plate, void))->node);
                F5_PTR_SET(((MedalRenderObj *)F5_PTR_GET(g_medals_model_2p, void))->node.next, struct MedalNode, &((MedalRenderObj *)F5_PTR_GET(g_medals_model_sparkle, void))->node);
                F5_PTR_SET(g_ui_canvas_ctx.head, MedalNode, &((MedalRenderObj *)F5_PTR_GET(g_medals_model_2p, void))->node);
            }
            ring_cursor_zeroer();
            dl_segment_begin(&g_ui_canvas_ctx);
            dl_frame_seal();
            frame_post_seal_gc(0xFF);
        }
        c_memcpy(g_medals_screen_data.raw, saved_layout, 0x1E0);
        ui_screen_end();
        if (level_id == 0xC) {
            g_current_level_id = level_id;
        }
        if (g_medals_exit_requested != 0) {
            return;
        }
        if (g_medals_screen_mode != 0) {
            g_mission_flags |= MISSION_FLAG_END_TRIGGERED;
            ui_screen_briefing_run(0);
            g_mission_flags &= ~MISSION_FLAG_END_TRIGGERED;
            ui_screen_main_run();
            return;
        }
        if (g_medals_succeeded != 0 && g_current_level_id == LEVEL_DROID_CONTROL_SHIP) {
            ((MedalSave *)g_game_ctx)->next_level = 0x15;
            return;
        }
    }
    if (g_current_level_id == LEVEL_QUEENS_GAMBIT) {
        g_current_level_id = LEVEL_LIBERATION_OF_CAMP_4;
    }
    if (ui_screen_mission_select_run(g_current_level_id) == 0) {
        ui_screen_main_run();
    }
}

void ui_screen_medals_intro_update(s32 *state_out) {
    extern s32 input_pressed_buttons(s32);

    f32 fade_val;
    f32 prompt_alpha;
    u32 i;

    if (ui_anim_track_eval(0, &fade_val) != 0) {
        ui_anim_track_eval(2, &prompt_alpha);
        ui_text_layout(9, string_table_get(0xD9), 1.2f, -1);
        F5_PTR_AT(BfLayerRec, g_ui_text_slots, 9)->alpha = (u32)prompt_alpha;
        F5_PTR_AT(BfLayerRec, g_ui_text_slots, 9)->pos_y += (f32)(F5_PTR_GET(F5_PTR_GET(g_ui_primary_font, MedalFont)->font_data, MedalFontData)->line_height - 6) * 0.5f * g_medals_intro_scale * 0.20000005f;
        if (input_pressed_buttons(0) & (A_BUTTON | B_BUTTON)) {
            ui_sfx_move();
            F5_PTR_AT(BfLayerRec, g_ui_text_slots, 9)->alpha = 0xFF;
            g_medals_intro_flags = 0;
            ui_anim_begin_in();
            *state_out = MEDALS_STATE_FADE;
        }
    }
    F5_PTR(BfLayerRec, g_ui_layer_pool)[0].color.r = (u32)fade_val;
    F5_PTR(BfLayerRec, g_ui_layer_pool)[0].color.g = (u32)fade_val;
    F5_PTR(BfLayerRec, g_ui_layer_pool)[0].color.b = (u32)fade_val;
    for (i = 0; i < 12U; i++) {
        if ((i < 4U || i >= 8U) && i != 10U && i != 11U) {
            F5_PTR_AT(BfLayerRec, g_ui_text_slots, i)->color.a = (u32)((fade_val * (f32)g_medals_screen_data.alphas[i].alpha) / 255.0f);
        } else {
            F5_PTR_AT(BfLayerRec, g_ui_text_slots, i)->color.a = 0;
        }
    }
    g_medals_fade_alpha = fade_val / 255.0f;
}

void ui_screen_medals_fade_in(s32 *state_out, s32 *done_out) {

    f32 fade_val;
    u32 i;

    if (ui_anim_track_eval(0, &fade_val) != 0) {
        if (g_ui_initialized != 0) {
            *state_out = MEDALS_STATE_INPUT;
        } else {
            *done_out = 1;
        }
    }
    if (g_medals_new_medal == 0 || g_ui_initialized == 0) {
        F5_PTR(MedalLayerRecA, g_ui_layer_pool)[0].color.r = (u32)fade_val;
        F5_PTR(MedalLayerRecA, g_ui_layer_pool)[0].color.g = (u32)fade_val;
        F5_PTR(MedalLayerRecA, g_ui_layer_pool)[0].color.b = (u32)fade_val;
        for (i = 0; i < 12U; i++) {
            if (i != 8 && i != 9) {
                F5_PTR_AT(MedalLayerRecA, g_ui_text_slots, i)->color.a = (u32)((fade_val * (f32)g_medals_screen_data.alphas[i].alpha) / 255.0f);
            }
        }
        g_medals_fade_alpha = fade_val / 255.0f;
    }
    for (i = 4; i < 12U; i++) {
        if (i != 8 && i != 9) {
            F5_PTR_AT(MedalLayerRecA, g_ui_text_slots, i)->color.a = (u32)((fade_val * (f32)g_medals_screen_data.alphas[i].alpha) / 255.0f);
        }
    }
    if (g_medals_new_medal != 0 && g_ui_initialized != 0) {
        ui_anim_track_eval(1, &fade_val);
        F5_PTR_AT(MedalLayerRecA, g_ui_text_slots, 8)->color.a = (u32)((fade_val * (f32)g_medals_screen_data.alphas[8].alpha) / 255.0f);
        F5_PTR_AT(MedalLayerRecA, g_ui_text_slots, 9)->color.a = (u32)((fade_val * (f32)g_medals_screen_data.alphas[9].alpha) / 255.0f);
    }
}

void ui_screen_medals_tab_input(MedalMenuState *state_out) {
    extern s32 input_pressed_buttons(s32);

    f32 pulse_alpha;
    f32 continue_scale;
    f32 exit_scale;
    u8 continue_alpha;
    u8 exit_alpha;
    s32 slot_idx;
    s32 selected_tab;

    ui_anim_track_eval(2, &pulse_alpha);
    selected_tab = g_medals_tab;
    switch (selected_tab) {
    case MEDALS_TAB_CONTINUE:
        if (input_pressed_buttons(0) & A_BUTTON) {
            ui_sfx_move();
            g_medals_exit_requested = (((g_medals_succeeded != 0 && g_current_level_id < 0x10U) || (g_medals_succeeded == 0 && g_current_level_id != LEVEL_DROID_CONTROL_SHIP)) && g_medals_screen_mode == 0);
            *state_out = MEDALS_STATE_FADE;
            pulse_alpha = 255.0f;
            if (g_medals_succeeded != 0 && ((EngineGameState *)g_game_ctx)->pak_subfield_mid < 0x13U) {
                ((EngineGameState *)g_game_ctx)->pak_subfield_mid += 1;
            }
        }
        continue_scale = 1.2f;
        exit_scale = 1.0f;
        continue_alpha = (u32)pulse_alpha;
        exit_alpha = 0;
        break;
    case MEDALS_TAB_EXIT:
        if (input_pressed_buttons(0) & A_BUTTON) {
            ui_sfx_move();
            g_medals_exit_requested = 0;
            *state_out = selected_tab;
            pulse_alpha = 255.0f;
        }
        continue_scale = 1.0f;
        exit_scale = 1.2f;
        continue_alpha = 0;
        exit_alpha = (u32)pulse_alpha;
        break;
    }
    ui_text_layout(0xA, ui_screen_medals_button_text(), continue_scale, -1);
    F5_PTR_AT(MedalLayerRecB, g_ui_text_slots, 10)->alpha = continue_alpha;
    if (g_medals_show_secondary != 0) {
        ui_text_layout(0xB, string_table_get(0xDB), exit_scale, -1);
        F5_PTR_AT(MedalLayerRecB, g_ui_text_slots, 11)->alpha = exit_alpha;
    }
    slot_idx = g_medals_tab + 0xA;
    F5_PTR_AT(MedalLayerRecB, g_ui_text_slots, slot_idx)->pos_y += (f32)(F5_PTR_GET(F5_PTR_GET(g_ui_primary_font, MedalFont)->font_data, MedalFontData)->line_height - 6) * 0.5f * g_medals_screen_data.scales[slot_idx].anim_scale * 0.20000005f;
}

void ui_screen_medals_layout(void) {

    u8 buf[0x80];
    u8 desc_idx;
    s32 title_id;
    s32 btn_id;

    if (!g_medals_succeeded) {
        u8 i;
        desc_idx = g_mission_fail_reason_idx;
        for (i = 0; i < g_current_level_id - 1; i++) {
            desc_idx += g_medals_level_pairs.alt_pairs[i].a;
        }
        g_medals_screen_data.slots[4].flags = 0x11;
    }

    if (!g_medals_succeeded) {
        g_medals_screen_data.slots[0].x = g_medals_layout.x0;
        g_medals_screen_data.slots[0].y = g_medals_layout.y0;
        g_medals_screen_data.slots[4].x = g_medals_layout.x4;
        g_medals_screen_data.slots[4].y = g_medals_layout.y4;
        g_medals_screen_data.slots[10].x = g_medals_layout.x10;
        g_medals_screen_data.slots[10].y = g_medals_layout.y10;
        g_medals_screen_data.slots[11].x = g_medals_layout.x11;
        g_medals_screen_data.slots[11].y = g_medals_layout.y11;
    }
    if (g_medals_succeeded) {
        title_id = 0x12C;
    } else if (g_medals_screen_mode) {
        title_id = 0x12D;
    } else {
        title_id = 0x12B;
    }
    ui_text_layout(0, string_table_get(title_id), 1.0f, -1);

    ui_text_layout(4, g_medals_succeeded ? string_table_get(0x112) : string_table_get(desc_idx + 0x3D), 1.0f, -1);

    if (g_medals_show_secondary) {
        ui_text_layout(0xB, string_table_get(0xDB), 1.0f, -1);
    } else {
        g_medals_screen_data.slots[10].y += (g_medals_screen_data.slots[11].y - g_medals_screen_data.slots[10].y) * 0.5f;
    }

    if (g_medals_succeeded) {
        if (g_current_level_id == LEVEL_DROID_CONTROL_SHIP) {
            btn_id = 0xD9;
        } else if (g_current_level_id < LEVEL_DROID_CONTROL_SHIP) {
            btn_id = 0xDC;
        } else {
            btn_id = 0xDB;
        }
    } else {
        btn_id = !g_medals_screen_mode ? 0xDA : 0xD9;
    }
    ui_text_layout(0xA, string_table_get(btn_id), 1.0f, -1);

    if (g_medals_succeeded) {
        u8 new_medal;
        s32 score;
        s32 bonus_str;

        if (g_medals_new_medal) {
            ui_text_layout(8, string_table_get(((MissionStats *)g_mission_outcome)->bonus + 0x32), 1.0f, -1);
            ui_text_layout(9, string_table_get(0xD9), 1.0f, -1);
        }

        medal_info_load();
        new_medal = medal_eval_level_tier(g_current_level_id - 1, ((MissionStats *)g_mission_outcome));
        score = medal_calc_accuracy_pct(((MissionStats *)g_mission_outcome));
        if (((SaveData *)g_game_ctx)->medals[g_current_level_id] < new_medal) {
            ((SaveData *)g_game_ctx)->medals[g_current_level_id] = new_medal;
            save_highscore_submit(g_current_level_id);
        } else {
            new_medal = 0;
        }

        ui_text_layout(1, string_table_get(((SaveData *)g_game_ctx)->medals[g_current_level_id] ? new_medal + 0x123 : 0x122), 1.0f, -1);
        ui_text_layout(2, string_table_get(0x128), 1.0f, -1);
        ui_text_layout(3, string_table_get(medal_calc_rank_from_levels(((SaveData *)g_game_ctx)->medals) + 0xCC), 1.0f, -1);

        bonus_str = (((MissionStats *)g_mission_outcome)->bonus && g_current_level_id != LEVEL_BONUS_1) ? 0xFA : 0xFB;
        sprintf(buf, "%ld:%02ld\n%d\n%d%%\n%d\n%s\n%d",
                ((MissionStats *)g_mission_outcome)->time / 60, ((MissionStats *)g_mission_outcome)->time % 60,
                ((MissionStats *)g_mission_outcome)->kills, score, ((MissionStats *)g_mission_outcome)->accuracy,
                string_table_get(bonus_str), ((MissionStats *)g_mission_outcome)->lives);
        ui_text_layout(5, buf, 1.0f, -1);

        if (((SaveData *)g_game_ctx)->medals[g_current_level_id] >= MEDAL_GOLD) {
            f32 dx = (g_medals_screen_data.slots[7].x - g_medals_screen_data.slots[5].x) * 0.5f;
            F5_PTR_AT(MenuTextObj, g_ui_text_slots, 4)->x += dx;
            F5_PTR_AT(MenuTextObj, g_ui_text_slots, 5)->x += dx;
            F5_PTR_AT(MenuTextObj, g_ui_text_slots, 5)->color_a = g_medals_screen_data.slots[4].color;
            return;
        }

        {
            MedalReq *req;
            s32 mask;
            u8 line = 0;
            u8 idx;

            F5_PTR_AT(MenuTextObj, g_ui_text_slots, 5)->color_b = g_medals_color_b;
            req = medal_load_tier_threshold(g_current_level_id - 1, ((SaveData *)g_game_ctx)->medals[g_current_level_id] + 1);
            mask = medal_eval_criteria_mask(req, ((MissionStats *)g_mission_outcome));

            idx = 0;
            while (buf[idx] != 0) {
                if (buf[idx] == '\n') {
                    line++;
                } else {
                    F5_PTR_GET(F5_PTR_AT(MenuTextObj, g_ui_text_slots, 5)->char_flags, u16)[idx - line] |= ((mask >> line) & 1) ? 0x4000 : 0;
                }
                idx++;
            }

            ui_text_layout(6, string_table_get(((SaveData *)g_game_ctx)->medals[g_current_level_id] + 0x10F), 1.0f, -1);
            sprintf(buf, "%ld:%02ld\n%d\n%d%%\n%d\n%s\n%d",
                    req->time / 60, req->time % 60,
                    req->kills, req->accuracy, req->friendlies,
                    string_table_get(req->bonus ? 0xFA : 0xFB), req->lives);
            ui_text_layout(7, buf, 1.0f, -1);
        }
    }
}

const char k_str_vrml_medal_edge_medal_edge[28] = "vrml/medal_edge/medal_edge";
const char k_str_vrml_medal_plate_medal_plate[32] = "vrml/medal_plate/medal_plate";
const char k_str_vrml_medal_sparkle_medal_sparkle[36] = "vrml/medal_sparkle/medal_sparkle";
const char k_str_vrml_medal2p_medal2p[24] = "vrml/medal2p/medal2p";
const char k_str_vrml_mplatinum1_mplatinum1[28] = "vrml/mplatinum1/mplatinum1";
const char k_str_vrml_mplatinum2_mplatinum2[28] = "vrml/mplatinum2/mplatinum2";
const char k_str_vrml_mplatinum3_mplatinum3[28] = "vrml/mplatinum3/mplatinum3";
const char k_str_vrml_mplatinum2p_mplatinum2p[32] = "vrml/mplatinum2p/mplatinum2p";
const char k_str_medal_edge[12] = "medal_edge";
const char k_str_medal_plate[12] = "medal_plate";
const char k_str_medal_sparkle[16] = "medal_sparkle";
const char k_str_medal2p[8] = "medal2p";
const char k_str_mplatinum1[12] = "mplatinum1";
const char k_str_mplatinum2[12] = "mplatinum2";
const char k_str_mplatinum3[12] = "mplatinum3";
const char k_str_mplatinum2p[12] = "mplatinum2p";

void ui_screen_medals_assets_init(void) {

    MedalModelNode *arr;

    ui_screen_medals_model_update(0);
    hob_model_load(&k_str_vrml_medal_edge_medal_edge, 0, 0, 0x860008, 0x100000, 0, 0);
    hob_model_load(&k_str_vrml_medal_plate_medal_plate, 0, 0, 0x860008, 0x100000, 0, 0);
    hob_model_load(&k_str_vrml_medal_sparkle_medal_sparkle, 0, 0, 0x860008, 0x100000, 0, 0);
    hob_model_load(&k_str_vrml_medal2p_medal2p, 0, 0, 0x860008, 0x100000, 0, 0);
    hob_model_load(&k_str_vrml_mplatinum1_mplatinum1, 0, 0, 0x860008, 0x100000, 0, 0);
    hob_model_load(&k_str_vrml_mplatinum2_mplatinum2, 0, 0, 0x860008, 0x100000, 0, 0);
    hob_model_load(&k_str_vrml_mplatinum3_mplatinum3, 0, 0, 0x860008, 0x100000, 0, 0);
    hob_model_load(&k_str_vrml_mplatinum2p_mplatinum2p, 0, 0, 0x860008, 0x100000, 0, 0);
    F5_PTR_SET(g_medals_model_edge, void, (void *)(hob_inst_create(&k_str_medal_edge, 0)));
    F5_PTR_SET(g_medals_model_plate, void, (void *)(hob_inst_create(&k_str_medal_plate, 0)));
    F5_PTR_SET(g_medals_model_sparkle, void, (void *)(hob_inst_create(&k_str_medal_sparkle, 0)));
    F5_PTR_SET(g_medals_model_2p, void, (void *)(hob_inst_create(&k_str_medal2p, 0)));
    F5_PTR_SET(g_medals_model_platinum1, void, (void *)(hob_inst_create(&k_str_mplatinum1, 0)));
    F5_PTR_SET(g_medals_model_platinum2, void, (void *)(hob_inst_create(&k_str_mplatinum2, 0)));
    F5_PTR_SET(g_medals_model_platinum3, void, (void *)(hob_inst_create(&k_str_mplatinum3, 0)));
    F5_PTR_SET(g_medals_model_platinum2p, void, hob_inst_create(&k_str_mplatinum2p, 0));
    arr = (MedalModelNode *)heap_alloc(0x1E0, 0);
    F5_PTR_SET(g_medals_model_data, void, (void *)(arr));
    mem_zero_dcache(arr, 0x1E0);
    ((MedalModelNode *)F5_PTR_GET(g_medals_model_data, void))[0].flag = 0;
    ((MedalModelNode *)F5_PTR_GET(g_medals_model_data, void))[1].flag = 1;
    ((MedalModelNode *)F5_PTR_GET(g_medals_model_data, void))[2].flag = 1;
    F5_PTR_SET(((MedalModelNode *)F5_PTR_GET(g_medals_model_data, void))[0].next, struct MedalModelNode, &((MedalModelNode *)F5_PTR_GET(g_medals_model_data, void))[1]);
    F5_PTR_SET(((MedalModelNode *)F5_PTR_GET(g_medals_model_data, void))[1].next, struct MedalModelNode, &((MedalModelNode *)F5_PTR_GET(g_medals_model_data, void))[2]);
    ((MedalModelNode *)F5_PTR_GET(g_medals_model_data, void))[3].flag = 0;
    ((MedalModelNode *)F5_PTR_GET(g_medals_model_data, void))[4].flag = 1;
    ((MedalModelNode *)F5_PTR_GET(g_medals_model_data, void))[5].flag = 1;
    F5_PTR_SET(((MedalModelNode *)F5_PTR_GET(g_medals_model_data, void))[3].next, struct MedalModelNode, &((MedalModelNode *)F5_PTR_GET(g_medals_model_data, void))[4]);
    F5_PTR_SET(((MedalModelNode *)F5_PTR_GET(g_medals_model_data, void))[4].next, struct MedalModelNode, &((MedalModelNode *)F5_PTR_GET(g_medals_model_data, void))[5]);
    ui_screen_medals_bind_models(((void *)F5_PTR_GET(g_medals_model_edge, void)), 0);
    ui_screen_medals_bind_models(((void *)F5_PTR_GET(g_medals_model_plate, void)), 0);
    ui_screen_medals_bind_models(((void *)F5_PTR_GET(g_medals_model_sparkle, void)), 3);
    ui_screen_medals_bind_models(((void *)F5_PTR_GET(g_medals_model_2p, void)), 3);
    ui_screen_medals_bind_models(((void *)F5_PTR_GET(g_medals_model_platinum1, void)), 0);
    ui_screen_medals_bind_models(((void *)F5_PTR_GET(g_medals_model_platinum2, void)), 0);
    ui_screen_medals_bind_models(((void *)F5_PTR_GET(g_medals_model_platinum3, void)), 0);
    ui_screen_medals_bind_models(F5_PTR_GET(g_medals_model_platinum2p, void), 3);
}

static __inline__ void ui_medals_vec3_set(MedalVec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void ui_medals_vec3_normalize(MedalVec3 *v) {
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

void ui_screen_medals_lighting_update(void) {

    MedalVec3Pad base;
    MedalVec3Pad rot_vec_a;
    MedalVec3Pad rot_vec_b;
    MedalMtx44 mtx;

    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[0].ambient.x = 0.0f;
    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[0].ambient.y = 0.0f;
    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[0].ambient.z = 0.0f;
    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[1].ambient.x = 0.0f;
    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[1].ambient.y = 0.0f;
    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[1].ambient.z = 0.0f;

    ui_medals_vec3_set(&base.v, 1.0f, 0.0f, 0.0f);

    sincos_rotate_buffer_apply(&mtx, g_frame_dt * 10.56f);
    rot_matrix_angle_neg_call(&mtx, g_frame_dt * 20.7f);
    rot_matrix_angle_scaled_call(&mtx, g_frame_dt * -30.2f);
    math_scalar_util_4(&mtx, &base.v, &rot_vec_a.v);

    rot_matrix_angle_fill(&mtx, g_frame_dt * 10.0f);
    math_scalar_util_4(&mtx, &base.v, &rot_vec_b.v);

    ui_medals_vec3_set(&((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[0].dir0, rot_vec_b.v.x, rot_vec_b.v.y, rot_vec_a.v.z * 0.4f * rot_vec_a.v.z + 1.0f);
    ui_medals_vec3_set(&((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[1].dir0, rot_vec_b.v.x, rot_vec_b.v.y, rot_vec_a.v.z * 0.4f * rot_vec_a.v.z + 1.0f);
    ui_medals_vec3_normalize(&((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[0].dir0);
    ui_medals_vec3_normalize(&((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[1].dir0);

    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[0].col0.x = g_medals_color_pairs[g_medals_medal_tier - 1].c0.x * 0.7f * g_medals_fade_alpha;
    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[0].col0.y = g_medals_color_pairs[g_medals_medal_tier - 1].c0.y * 0.7f * g_medals_fade_alpha;
    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[0].col0.z = g_medals_color_pairs[g_medals_medal_tier - 1].c0.z * 0.7f * g_medals_fade_alpha;
    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[1].col0.x = g_medals_fade_alpha * 0.4f;
    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[1].col0.y = g_medals_fade_alpha * 0.4f;
    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[1].col0.z = g_medals_fade_alpha * 0.4f;

    ui_medals_vec3_set(&((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[0].dir1, -rot_vec_b.v.x, -rot_vec_b.v.y, rot_vec_a.v.y * 0.4f * rot_vec_a.v.y + 1.0f);
    ui_medals_vec3_set(&((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[1].dir1, -rot_vec_b.v.x, -rot_vec_b.v.y, rot_vec_a.v.y * 0.4f * rot_vec_a.v.y + 1.0f);
    ui_medals_vec3_normalize(&((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[0].dir1);
    ui_medals_vec3_normalize(&((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[1].dir1);

    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[0].col1.x = g_medals_color_pairs[g_medals_medal_tier - 1].c1.x * 0.7f * g_medals_fade_alpha;
    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[0].col1.y = g_medals_color_pairs[g_medals_medal_tier - 1].c1.y * 0.7f * g_medals_fade_alpha;
    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[0].col1.z = g_medals_color_pairs[g_medals_medal_tier - 1].c1.z * 0.7f * g_medals_fade_alpha;
    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[1].col1.x = g_medals_fade_alpha * 0.4f;
    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[1].col1.y = g_medals_fade_alpha * 0.4f;
    ((MedalLightGroup *)F5_PTR_GET(g_medals_model_data, void))[1].col1.z = g_medals_fade_alpha * 0.4f;
}

static __inline__ void vec_mul(Vec3f *a, Vec3f *b) {
    a->x *= b->x;
    a->y *= b->y;
    a->z *= b->z;
}

void ui_screen_medals_model_update(s32 mode) {

    Vec3f rot_vec;
    Mtx3x4 m1;
    Mtx3x4 m2;

    g_medals_model_time += g_ui_delta_time;
    rot_vec.x = __cosf((g_medals_model_time * 30.0f * g_medals_rotation_axis.x * PI_F) / 180.0f);
    rot_vec.y = sinf((g_medals_model_time * 30.0f * g_medals_rotation_axis.y * PI_F) / 180.0f);
    rot_vec.z = sinf((g_medals_model_time * 30.0f * g_medals_rotation_axis.z * PI_F) / 180.0f);
    vec_mul(&rot_vec, &g_medals_rotation_scale);
    logo_float_table_fill(&rot_vec, 0.04f);
    if (mode != 0) {
        matrix_identity_init(&m1);
        c_memcpy(&m2, &m1, 0x30);
        c_memcpy(&F5_PTR_GET(((MedalModelObj *)F5_PTR_GET(g_medals_model_edge, void))->mtx_node, MedalMtxNode)->mtx, &m1, 0x30);
        c_memcpy(&F5_PTR_GET(((MedalModelObj *)F5_PTR_GET(g_medals_model_plate, void))->mtx_node, MedalMtxNode)->mtx, &m1, 0x30);
        c_memcpy(&F5_PTR_GET(((MedalModelObj *)F5_PTR_GET(g_medals_model_sparkle, void))->mtx_node, MedalMtxNode)->mtx, &m1, 0x30);
        c_memcpy(&F5_PTR_GET(((MedalModelObj *)F5_PTR_GET(g_medals_model_platinum1, void))->mtx_node, MedalMtxNode)->mtx, &m1, 0x30);
        c_memcpy(&F5_PTR_GET(((MedalModelObj *)F5_PTR_GET(g_medals_model_platinum2, void))->mtx_node, MedalMtxNode)->mtx, &m1, 0x30);
        matrix_scale_init(&F5_PTR_GET(((MedalModelObj *)F5_PTR_GET(g_medals_model_platinum3, void))->mtx_node, MedalMtxNode)->mtx, 0.2f, 0.2f, 0.2f);
        rot_matrix_angle_fill(&m2, (g_frame_dt * 10.0f) + 135.0f);
        math_scalar_util_3(&m1, &m2, &m1);
        c_memcpy(&F5_PTR_GET(((MedalModelObj *)F5_PTR_GET(g_medals_model_2p, void))->mtx_node, MedalMtxNode)->mtx, &m1, 0x30);
    }
}

void ui_screen_medals_back_input(s32 *state_out) {
    extern s32 input_pressed_buttons();

    ui_screen_medals_tab_input((MedalMenuState *)state_out);
    if (*state_out == MEDALS_STATE_INPUT) {
        if (((input_pressed_buttons(0) & F5_PAD_UP_ANY) && (g_medals_show_secondary != 0)) || ((input_pressed_buttons(0) & F5_PAD_DOWN_ANY) && (g_medals_show_secondary != 0))) {
            ui_sfx_back();
            g_medals_tab = (g_medals_tab + 1) & 1;
        }
    }
}

u32 ui_screen_medals_button_text(void) {

    s32 str_id;

    if (g_medals_succeeded != 0) {
        str_id = 0xD9;
        if (g_current_level_id != LEVEL_DROID_CONTROL_SHIP) {
            str_id = 0xDB;
            if ((u8) g_current_level_id < 0x10U) {
                str_id = 0xDC;
            }
        }
    } else {
        str_id = 0xD9;
        if (g_medals_screen_mode == 0) {
            str_id = 0xDA;
        }
    }
    return string_table_get(str_id);
}

void ui_screen_medals_layer_init(void) {

    ui_layer_place(0, 0, 0, 0, 0x10, 7, 0x02400002, 0);
    F5_PTR(BfLayerRec, g_ui_layer_pool)[0].color.r = 0;
    F5_PTR(BfLayerRec, g_ui_layer_pool)[0].color.g = 0;
    F5_PTR(BfLayerRec, g_ui_layer_pool)[0].color.b = 0;
}

void ui_screen_medals_bind_models(MedalTextArg *model, s32 light_idx) {

    u32 i;

    for (i = 1; i < *F5_PTR_GET(F5_PTR_GET(model->hdr, MedalTextHdr)->count_ptr, u16); i++) {
        if (F5_PTR_GET(model->subs[i].item, MedalTextItem) != NULL) {
            F5_PTR_SET(F5_PTR_GET(model->subs[i].item, MedalTextItem)->model_ptr, void, &((MedalModelData *)F5_PTR_GET(g_medals_model_data, void))[light_idx]);
        }
    }
}

void ui_screen_medals_camera_init(void) {
    Vec3f *cam_else = &g_medals_camera;
    Vec3f *cam_yz;
    f32 cam_y;

    if (g_medals_succeeded != 0) {
        cam_y = 1.863f;
        g_medals_camera.x = 6.4355f;
    } else {
        cam_y = 0.4919f;
        cam_else->x = 7.3417f;
    }
    cam_yz = &g_medals_camera;
    cam_yz->y = cam_y;
    cam_yz->z = 42.49f;
}
