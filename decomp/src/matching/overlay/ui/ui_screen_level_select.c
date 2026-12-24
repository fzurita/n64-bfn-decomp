/* Merged Pure-C TU: overlay/ui/ui_screen_level_select (14 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "n64_pad.h"

#define LVLSEL_SAVE_SLOT_COUNT   3
#define LVLSEL_CAROUSEL_STEP_DEG 120
#define LVLSEL_NAME_MAX_LEN      3
#define LVLSEL_MEDAL_TIERS       4
#define LVLSEL_SFX_CAROUSEL      0x9A
#define LVLSEL_SFX_VOL_TURN      0x80
#define LVLSEL_SFX_VOL_ERASE     0xA0
#define LVLSEL_SFX_PAN_CENTER    0x40

typedef enum LevelSelectState {
    LVLSEL_STATE_FRAME_SLIDE   = 0,
    LVLSEL_STATE_MAIN_INPUT    = 1,
    LVLSEL_STATE_PANEL_SLIDE   = 2,
    LVLSEL_STATE_ALPHA_TRANS   = 3,
    LVLSEL_STATE_NAME_FADE_IN  = 4,
    LVLSEL_STATE_NAME_FADE_OUT = 5,
    LVLSEL_STATE_NAME_INPUT    = 6,
    LVLSEL_STATE_ALT_FADE_IN   = 7,
    LVLSEL_STATE_ALT_FADE_OUT  = 8,
    LVLSEL_STATE_CONFIRM_INPUT = 9,
    LVLSEL_STATE_CAROUSEL_CW   = 10,
    LVLSEL_STATE_CAROUSEL_CCW  = 11,
    LVLSEL_STATE_SLOT_ERASE    = 12
} LevelSelectState;

typedef enum LevelSelectTab {
    LVLSEL_TAB_SLOT   = 0,
    LVLSEL_TAB_DELETE = 1,
    LVLSEL_TAB_BACK   = 2
} LevelSelectTab;

typedef enum LevelSelectConfirm {
    LVLSEL_CONFIRM_YES = 0,
    LVLSEL_CONFIRM_NO  = 1
} LevelSelectConfirm;

typedef struct {
    u8 pad_00[0x14];
    f32 x;
    f32 y;
    u8 pad_1c[0x3C - 0x1C];
} LevelHudLayer;
typedef struct {
    s32 head;
    u8 pad_04[4];
    s32 text_head;
    s32 layer_head;
    u8 pad_10[0xC];
    f32 view_scale;
} LevelCanvasCtx;
typedef struct {
    u8 pad_00[0x34];
    u8 save_slot;
} LevelGameCtx;
typedef struct {
    u8 pad_00[0x28];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad_2c[0x3C - 0x2C];
} LevelHudLayerA;
typedef struct {
    u8 pad_00[0x18];
    f32 y;
    u8 pad_1C[0x2B - 0x1C];
    u8 alpha;
    u8 pad_2C[0x34 - 0x2C];
    u8 alpha_alt;
    u8 pad_35[0x3C - 0x35];
} LevelHudSprite;
typedef struct {
    u8 pad_00[0x28];
    u8 alpha;
    u8 pad_29[0x3C - 0x29];
} LevelHudLayerB;
typedef struct {
    u8 slot_id;
    u8 pad_01[3];
    s32 active;
    u8 pad_08[0x28 - 0x08];
} LevelSlot;
typedef struct {
    u8 pad_00[0x10];
    f32 scale;
    u8 pad_14[0x28 - 0x14];
} LevelInfo;
typedef struct {
    u8 pad_00[0x808];
    u8 line_height;
} LevelFontData;
typedef struct {
    u8 pad_00[0x4];
    u16 w;
    u8 pad_06[0x25];
    u8 alpha;
    u8 pad_2c[0x3C - 0x2C];
} LevelHudLayerC;
typedef struct {
    u8 pad_00[0x2B];
    u8 alpha;
} LevelHudSpriteA;
typedef struct {
    u8 pad_00[0x12F];
    u8 alpha_scale_a;
    u8 pad_130[0x17F - 0x130];
    u8 alpha_scale_b;
} LevelFadeCfg;
typedef struct {
    /* 0x00 */ u8 pad_00[0x2B];
    /* 0x2B */ u8 alpha;
} LevelHudLayerAlpha;
typedef struct {
    u8 pad_00[0x2B];
    u8 alpha;
} LevelItem;
typedef struct {
    u8 pad_00[0x14];
    F5_PTR_CELL(LevelItem) next;
    F5_PTR_CELL(LevelItem) prev;
} LevelPanel;
typedef struct {
    u8 pad_00[0x11F4];
    f32 vel;
} LevelWheelState;
typedef struct {
    u8 pad_00[0x8];
    u8 str[0x20];
} LevelCodeSlot;
typedef struct {
    u8 pad_00[0x18];
    f32 y;
    u8 pad_1C[0x2B - 0x1C];
    u8 alpha;
    u8 pad_2C[0x34 - 0x2C];
    u8 alpha_alt;
    u8 pad_35[0x3C - 0x35];
} LevelHudSpriteB;
typedef struct {
    u8 slot_id;
    u8 pad_01[3];
    s32 active;
    char name[0x20];
} LevelSaveSlot;
typedef struct {
    u8 pad_00[0x10];
    f32 scale;
    u8 pad_14[0x28 - 0x14];
} LevelInfoB;
typedef struct {
    u8 pad_00[0x808];
    u8 line_height;
} LevelFontDataB;
typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u8 medals[0xA];
    /* 0x0E */ u16 packed_name;
    /* 0x10 */ u8 level;
} LevelSaveRec;
typedef struct {
    /* 0x00 */ u8 slot_id;
    /* 0x01 */ u8 pad_01[0x3];
               F5_PTR_CELL(LevelSaveRec) rec;
    /* 0x08 */ char name[4];
    /* 0x0C */ char bg_str[16];
    /* 0x1C */ char strs[4][3];
} LevelHudScore;
typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
               F5_PTR_CELL(char) str;
    /* 0x08 */ u8 pad_08[0xC];
    /* 0x14 */ u16 string_index;
    /* 0x16 */ u16 pad_16;
} LevelHudTable;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad0C[0x34];
} LevelVec3fPad;
typedef struct {
    f32 m[4][4];
} LevelMtx44;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} LevelColor;
typedef struct {
    u8 pad00[0x08];
    F5_PTR_CELL(u16) text;
    u8 pad0C[0x08];
    f32 x;
    f32 y;
    f32 view_scale;
    f32 sx;
    f32 sy;
    LevelColor col;
    u8 pad2C[0x10];
} LevelUiElem;
typedef struct {
    u8 pad00[0x134];
    u16 string_index_a;
    u8 pad136[0x16];
    u16 string_index_b;
} LevelIconCfg;
typedef struct {
    u8 pad00[0x12F];
    u8 alpha_scale_a;
    u8 pad130[0x4F];
    u8 alpha_scale_b;
} LevelFadeCfgB;
typedef struct {
    char s[4];
} LevelStr4;
typedef struct {
    u8 pad_00[0x04];
    s16 flags;
    u8 pad_06[0x02];
    F5_PTR_CELL(u16) text;
    u8 pad_0C[0x08];
    f32 x;
    f32 y;
    u8 pad_1C[0x04];
    f32 sx;
    f32 sy;
    u8 pad_28[0x03];
    u8 alpha; /* 0x2B */
    u8 pad_2C[0x10];
} LevelSlotB;
typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 w;
    /* 0x06 */ u8 pad_06[0x25];
    /* 0x2B */ u8 alpha;
    /* 0x2C */ u8 pad_2c[0x10];
} LevelHudLayerD;
typedef struct {
    /* 0x00 */ u32 slot_id;
    /* 0x04 */ u32 active;
    /* 0x08 */ u8 pad_08[0x14];
    /* 0x1C */ u8 strs[4][3];
} LevelHudScoreB;
typedef struct {
    /* 0x00 */ u8 pad_00[0x2B];
    /* 0x2B */ u8 alpha;
} LevelHudLayerAlphaB;
typedef struct {
    u8 pad_00[0x4];
    u16 w;
    u8 pad_06[0x28 - 0x6];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad_2c[0x3C - 0x2C];
} LevelHudLayerE;
typedef struct {
    u8 pad_00[8];
    u8 r;
    u8 g;
    u8 b;
} LevelHudColor;
typedef struct {
    u8 pad_00[0x2C];
    s32 active;
    u8 pad_30[0x4D - 0x30];
    u8 level;
} LevelGameState;
typedef struct {
    /* 0x00 */ u8 pad_00[0x2B];
    /* 0x2B */ u8 alpha;
} LevelHudLayerAlphaC;

extern f32 g_frame_dt;
extern s32 g_level_screen_cfg_c;
extern s32 g_level_screen_cfg_d;
extern LevelCanvasCtx g_ui_canvas_ctx;
extern f32 g_ui_delta_time;
extern s32 g_ui_initialized;
extern f32 g_level_fade_t;
extern f32 g_level_fade_alt_t;
extern s32 g_level_delete_mode;
extern s32 g_level_return_code;
extern s32 g_level_submenu;
extern f32 g_level_carousel_t;
extern s32 g_level_menu_flags;
extern u8 g_level_selected_slot;
extern s32 g_level_slot_choice;
extern s32 g_level_code_len;
extern s32 g_level_carousel_angle;
extern F5_PTR_CELL(u8) g_stats_code_chars;
extern F5_PTR_CELL(LevelWheelState) g_stats_wheel;
extern u8 g_game_ctx_level_medals;
extern F5_PTR_CELL(u16) g_ui_string_table_offsets;
extern s32 g_level_carousel_advance;
extern char g_level_row_text[][0x28];
extern u16 g_level_string_index;
extern s32 g_level_slot_fade;
extern u16 g_level_header_text[][20];
extern s32 g_level_layer_cfg_a;
extern s32 g_level_layer_cfg_b;

extern void pad_records_pump(void);
extern void ring_cursor_zeroer(void);
extern void present_barrier_and_frame_record_drain(void);
extern void dc0_retry_wait(void);
extern void dl_ushort_table_ptr_set(void *);
extern s32 ui_layer_list_build_active_chain(s32, s32);
extern f32 frame_timer_step_dt(void);
extern void pad_button_states_update(void);
extern void ui_screen_begin(s32, s32, s32, s32, s32, s32, void *, void *, void *, void *);
extern void ui_anim_begin_in(void);
extern s32 ui_anim_track_eval(s32, f32 *);
extern s32 ui_text_slots_build_list(void);
extern void ui_anim_begin_out(void);
extern void ui_passcode_wheel_init(f32, f32, f32, f32);
extern void ui_passcode_wheel_destroy(void);
extern void save_slot_load(u8);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(s32);
extern void dl_segment_begin(LevelCanvasCtx *);
extern void prof_end(s32);
extern void prof_start(s32);
extern void ui_sfx_select(void);
extern void ui_sfx_back(void);
extern void sndVolume(s32, s32, s32);
extern void *string_table_get(s32);
extern void ui_sfx_move(void);
extern void ui_passcode_wheel_config(f32, f32, f32, f32);
extern f32 math_ease_in_out_quad(f32);
extern void pad_button_states_clear(s32, s32, s32);
extern void ui_sfx_error(void);
extern char *strcpy(char *, const char *);
extern void save_slot_new_game(u8, char *);
extern void save_slot_save(u8);
extern void save_slot_delete(u8);
extern s32 sprintf(char *, const char *, ...);
extern LevelSaveRec *save_slot_get_ptr(u8);
extern u32 save_active_slot_idx_get(void);
extern void save_name_unpack(u16, char *);
extern void save_medals_unpack(void *, void *, u8 *);
extern void rot_matrix_angle_fill_b(LevelMtx44 *, f32);
extern void math_scalar_util_4(LevelMtx44 *, LevelVec3fPad *, LevelVec3fPad *);
extern void ui_layer_list_set_priority(void *, LevelUiElem *, s32);
extern void color_rgb_bytes_store(u8, u8, u8);
extern void ui_layer_place(s32, s32, s32, u8, u16, u16, s32, void *);
void ui_screen_level_select_menu_input(s32 *state_out);
void ui_screen_level_select_tab_input(s32 *state_out);
void ui_screen_level_select_fade_update(f32 alpha_val);
void ui_screen_level_select_fade_alt(f32 alpha_val, s32 state);
void ui_screen_level_select_code_input(s32 *state_out);
void ui_screen_level_select_slot_input(s32 *state_out);
void ui_screen_level_select_saves_load(void);
void ui_screen_level_select_carousel_update(s32 *state_out, f32 scale_factor);
void ui_screen_level_select_slot_update(s32 *state_out);
void ui_screen_level_select_score_text(s8 slot_offset);
void ui_screen_level_select_text_init(void);
void ui_screen_level_select_layer_init(void);
void ui_screen_level_select_alpha_update(f32 alpha_val, s32 state);

extern LevelGameCtx g_game_ctx;

typedef union LevelInfoUnion {
    s32 raw;
    LevelInfo items[1];
    LevelFadeCfg fade_cfg;
    LevelInfoB slot_items[1];
    LevelFadeCfgB carousel_fade;
} LevelInfoUnion;

typedef union LevelSlotsUnion {
    LevelSlot slots[1];
    LevelCodeSlot code_slots[1];
    LevelSaveSlot save_slots[1];
    LevelHudScore scores[LVLSEL_SAVE_SLOT_COUNT];
    LevelHudScoreB score_text[1];
    LevelGameState game_state;
} LevelSlotsUnion;

extern LevelInfoUnion g_level_info;
extern LevelSlotsUnion g_level_slots;

extern LevelHudTable g_level_icon_cfg[];

extern u8 g_level_color_cfg[];
extern F5Ptr32 g_ui_layer_pool;
extern F5Ptr32 g_ui_fade_handle;
extern u32 g_level_tab;
extern u32 sndFXStartEx(u16, u8, u8, u8);
extern s32 input_pressed_buttons(u8);
extern void ui_text_layout(s32, void *, f32, s32);
extern F5_PTR_CELL(void) g_ui_text_slots;
extern F5Ptr32 g_ui_primary_font;
extern u8 ui_passcode_wheel_update(f32, s32, s32);
extern u8 g_level_default_name[];

s32 ui_screen_level_select_run(void) {

    f32 anim_val;
    u32 state;
    s32 done;

    ui_screen_level_select_saves_load();
    done = 0;
    ui_screen_begin(1, 0x33, 0x10, 0x11, 0xA, 7, &g_level_icon_cfg, &g_level_info.raw, &g_level_screen_cfg_c, &g_level_screen_cfg_d);
    ui_passcode_wheel_init(0.0f, 0.453f, -6.448f, 0.241f);
    ui_screen_level_select_text_init();
    ui_screen_level_select_layer_init();
    g_ui_canvas_ctx.view_scale = 0.390625f;
    ui_anim_begin_in();
    g_level_tab = LVLSEL_TAB_SLOT;
    state = LVLSEL_STATE_FRAME_SLIDE;
    g_frame_dt = 0.0f;
    g_level_submenu = 0;
    do {
        g_ui_delta_time = frame_timer_step_dt();
        g_frame_dt += g_ui_delta_time;
        pad_records_pump();
        pad_button_states_update();
        g_ui_canvas_ctx.head = 0;
        switch (state) {
        case LVLSEL_STATE_FRAME_SLIDE:
            if (ui_anim_track_eval(0, &F5_PTR(LevelHudLayer, g_ui_layer_pool)[1].x) != 0) {
                if (g_ui_initialized != 0) {
                    state = LVLSEL_STATE_PANEL_SLIDE;
                } else {
                    done = 1;
                }
            }
            break;
        case LVLSEL_STATE_PANEL_SLIDE:
            ui_anim_track_eval(3, &F5_PTR(LevelHudLayer, g_ui_layer_pool)[11].x);
            ui_anim_track_eval(4, &F5_PTR(LevelHudLayer, g_ui_layer_pool)[12].x);
            ui_anim_track_eval(1, &F5_PTR(LevelHudLayer, g_ui_layer_pool)[9].x);
            if (ui_anim_track_eval(2, &F5_PTR(LevelHudLayer, g_ui_layer_pool)[10].x) != 0) {
                dl_ushort_table_ptr_set(((s32 *)g_level_color_cfg));
                state = LVLSEL_STATE_ALPHA_TRANS;
            }
            break;
        case LVLSEL_STATE_ALPHA_TRANS:
            if (ui_anim_track_eval(5, &anim_val) != 0) {
                if (g_ui_initialized != 0) {
                    ui_anim_begin_out();
                    state = LVLSEL_STATE_MAIN_INPUT;
                } else {
                    dl_ushort_table_ptr_set(NULL);
                    state = LVLSEL_STATE_FRAME_SLIDE;
                }
            }
            ui_screen_level_select_fade_update(anim_val);
            break;
        case LVLSEL_STATE_NAME_FADE_IN: {
            f32 next_fade = g_level_fade_t + (2.0f * g_ui_delta_time);
            f32 clamped_fade = (next_fade < 1.0f) ? next_fade : 1.0f;
            g_level_fade_t = clamped_fade;
            ui_screen_level_select_alpha_update(clamped_fade * 255.0f, state);
            if (g_level_fade_t == 1.0f) {
                state = LVLSEL_STATE_NAME_INPUT;
            }
            break;
        }
        case LVLSEL_STATE_NAME_FADE_OUT: {
            f32 next_fade = g_level_fade_t - (2.0f * g_ui_delta_time);
            f32 clamped_fade = (next_fade > 0.0f) ? next_fade : 0.0f;
            g_level_fade_t = clamped_fade;
            ui_screen_level_select_alpha_update(clamped_fade * 255.0f, state);
            if (g_level_fade_t == 0.0f) {
                state = LVLSEL_STATE_CONFIRM_INPUT;
            }
            break;
        }
        case LVLSEL_STATE_NAME_INPUT:
            ui_screen_level_select_code_input(&state);
            break;
        case LVLSEL_STATE_ALT_FADE_IN: {
            f32 next_fade = g_level_fade_alt_t + (2.0f * g_ui_delta_time);
            f32 clamped_fade = (next_fade < 1.0f) ? next_fade : 1.0f;
            g_level_fade_alt_t = clamped_fade;
            ui_screen_level_select_fade_alt(clamped_fade * 255.0f, state);
            if (g_level_fade_alt_t == 1.0f) {
                state = (g_level_delete_mode == 0) ? LVLSEL_STATE_MAIN_INPUT : LVLSEL_STATE_CONFIRM_INPUT;
            }
            break;
        }
        case LVLSEL_STATE_ALT_FADE_OUT: {
            f32 next_fade = g_level_fade_alt_t - (2.0f * g_ui_delta_time);
            f32 clamped_fade = (next_fade > 0.0f) ? next_fade : 0.0f;
            g_level_fade_alt_t = clamped_fade;
            ui_screen_level_select_fade_alt(clamped_fade * 255.0f, state);
            if (g_level_fade_alt_t == 0.0f) {
                state = (g_level_delete_mode == 0) ? LVLSEL_STATE_CONFIRM_INPUT : LVLSEL_STATE_MAIN_INPUT;
            }
            break;
        }
        case LVLSEL_STATE_CONFIRM_INPUT:
            ui_screen_level_select_slot_input(&state);
            break;
        case LVLSEL_STATE_CAROUSEL_CW:
        case LVLSEL_STATE_CAROUSEL_CCW:
            g_level_carousel_t += g_ui_delta_time;
            ui_screen_level_select_carousel_update(&state, 1.0f);
            break;
        case LVLSEL_STATE_SLOT_ERASE:
            g_level_carousel_t += g_ui_delta_time;
            ui_screen_level_select_slot_update(&state);
            break;
        case LVLSEL_STATE_MAIN_INPUT:
            ui_screen_level_select_menu_input(&state);
            break;
        }
        if (done == 0) {
            dc0_retry_wait();
            g_ui_canvas_ctx.layer_head = ui_layer_list_build_active_chain(F5_PTR(void, g_ui_fade_handle), -1);
            g_ui_canvas_ctx.text_head = ui_text_slots_build_list();
            prof_start(8);
            ring_cursor_zeroer();
            dl_segment_begin(&g_ui_canvas_ctx);
            prof_end(8);
            dl_frame_seal();
            frame_post_seal_gc(INVALID_IDX_U8);
        }
    } while (done == 0);
    present_barrier_and_frame_record_drain();
    ui_passcode_wheel_destroy();
    save_slot_load(g_game_ctx.save_slot);
    return g_level_return_code;
}

void ui_screen_level_select_menu_input(s32 *state_out) {

    ui_screen_level_select_tab_input(state_out);
    if (*state_out == LVLSEL_STATE_MAIN_INPUT) {
        if (input_pressed_buttons(0) & B_BUTTON) {
            ui_sfx_select();
            g_level_return_code = 0;
            *state_out = LVLSEL_STATE_ALPHA_TRANS;
        } else if ((input_pressed_buttons(0) & F5_PAD_LEFT_ANY) && (g_level_tab == LVLSEL_TAB_SLOT)) {
            sndFXStartEx(LVLSEL_SFX_CAROUSEL, LVLSEL_SFX_VOL_TURN, LVLSEL_SFX_PAN_CENTER, 0);
            g_level_menu_flags = 0;
            g_level_carousel_t = 0.0f;
            *state_out = LVLSEL_STATE_CAROUSEL_CCW;
        } else if ((input_pressed_buttons(0) & F5_PAD_RIGHT_ANY) && (g_level_tab == LVLSEL_TAB_SLOT)) {
            sndFXStartEx(LVLSEL_SFX_CAROUSEL, LVLSEL_SFX_VOL_TURN, LVLSEL_SFX_PAN_CENTER, 0);
            g_level_menu_flags = 0;
            g_level_carousel_t = 0.0f;
            *state_out = LVLSEL_STATE_CAROUSEL_CW;
        } else if (input_pressed_buttons(0) & F5_PAD_UP_ANY) {
            ui_sfx_back();
            g_level_menu_flags = 0;
            g_level_tab = (g_level_tab + 2) % 3;
        } else if (input_pressed_buttons(0) & F5_PAD_DOWN_ANY) {
            ui_sfx_back();
            g_level_menu_flags = 0;
            g_level_tab = (g_level_tab + 1) % 3;
        }
        if ((*state_out != LVLSEL_STATE_MAIN_INPUT) || (g_level_tab != LVLSEL_TAB_SLOT)) {
            F5_PTR(LevelHudLayerA, g_ui_layer_pool)[6].r = 0;
            F5_PTR(LevelHudLayerA, g_ui_layer_pool)[7].r = 0;
            F5_PTR(LevelHudLayerA, g_ui_layer_pool)[8].r = 0;
        }
    }
}

void ui_screen_level_select_tab_input(s32 *state_out) {

    f32 anim_val;
    f32 delete_scale;
    f32 back_scale;
    u8 delete_glow;
    u8 back_glow;

    ui_anim_track_eval(6, &anim_val);
    switch (g_level_tab) {
    case LVLSEL_TAB_SLOT:
        F5_PTR(LevelHudLayerB, g_ui_layer_pool)[g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG + 7].alpha = (u32)anim_val;
        if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
            ui_sfx_move();
            if (g_level_slots.slots[g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG + 1].active != 0) {
                sndVolume(0, 0x5DC, 0xFD);
                sndVolume(0, 0x5DC, 0xFE);
                g_level_return_code = 1;
                g_level_selected_slot = g_level_slots.slots[g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG + 1].slot_id;
                *state_out = LVLSEL_STATE_ALPHA_TRANS;
            } else {
                ui_passcode_wheel_config(0.0f, 0.453f, -6.448f, 0.241f);
                g_level_code_len = 0;
                g_level_fade_t = 0.0f;
                *state_out = LVLSEL_STATE_NAME_FADE_IN;
            }
        }
        delete_scale = 1.0f;
        back_scale = 1.0f;
        back_glow = 0;
        delete_glow = 0;
        break;
    case LVLSEL_TAB_DELETE:
        if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
            if (g_level_slots.slots[g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG + 1].active == 0) {
                ui_sfx_select();
            } else {
                ui_sfx_move();
                ui_text_layout(5, string_table_get(0xFA), 1.0f, -1);
                ui_text_layout(6, string_table_get(0xFB), 1.0f, -1);
                F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 5, LevelHudSprite)->alpha = 0;
                F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 6, LevelHudSprite)->alpha = 0;
                g_level_fade_alt_t = 0.0f;
                g_level_menu_flags = 0;
                g_level_slot_choice = LVLSEL_CONFIRM_NO;
                g_level_delete_mode = 1;
                g_level_submenu = 0;
                *state_out = LVLSEL_STATE_ALT_FADE_IN;
                anim_val = 255.0f;
            }
        }
        delete_scale = 1.2f;
        back_scale = 1.0f;
        delete_glow = (u32)anim_val;
        back_glow = 0;
        break;
    case LVLSEL_TAB_BACK:
        if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
            ui_sfx_select();
            g_level_return_code = 0;
            *state_out = LVLSEL_STATE_ALPHA_TRANS;
        }
        delete_scale = 1.0f;
        back_scale = 1.2f;
        delete_glow = 0;
        back_glow = (u32)anim_val;
        break;
    }
    ui_text_layout(1, string_table_get(0xF0), delete_scale, -1);
    ui_text_layout(2, string_table_get(0xE5), back_scale, -1);
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 1, LevelHudSprite)->alpha_alt = delete_glow;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 2, LevelHudSprite)->alpha_alt = back_glow;
    if (g_level_tab != LVLSEL_TAB_SLOT) {
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), g_level_tab, LevelHudSprite)->y += (f32)(F5_PTR_AT(LevelFontData, g_ui_primary_font, 9)->line_height - 6) * 0.5f * g_level_info.items[g_level_tab].scale * 0.20000005f;
    }
}

void ui_screen_level_select_fade_update(f32 alpha_val) {

    s32 carousel_state;
    f32 ease;
    s32 is_visible;
    u8 alpha_byte;
    u8 medal_idx;

    g_level_carousel_t = 0.0f;
    ease = math_ease_in_out_quad(alpha_val / 255.0f);
    carousel_state = LVLSEL_STATE_CAROUSEL_CW;
    if (ease > 0.05f) {
        is_visible = 1;
        ui_screen_level_select_carousel_update(&carousel_state, ease);
    } else {
        is_visible = 0;
    }
    alpha_byte = (u32)alpha_val;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 14, LevelHudSpriteA)->alpha = alpha_byte;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 15, LevelHudSpriteA)->alpha = alpha_byte;
    if (g_level_submenu != 0) {
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 3, LevelHudSpriteA)->alpha = alpha_byte;
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 5, LevelHudSpriteA)->alpha = alpha_byte;
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 6, LevelHudSpriteA)->alpha = alpha_byte;
    } else {
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 1, LevelHudSpriteA)->alpha = alpha_byte;
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 2, LevelHudSpriteA)->alpha = alpha_byte;
    }
    for (medal_idx = 0; medal_idx < LVLSEL_MEDAL_TIERS; medal_idx++) {
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 10 + medal_idx, LevelHudSpriteA)->alpha = alpha_byte;
    }
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 7, LevelHudSpriteA)->alpha = (alpha_byte * g_level_info.fade_cfg.alpha_scale_a) >> 8;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 8, LevelHudSpriteA)->alpha = alpha_byte;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 9, LevelHudSpriteA)->alpha = (alpha_byte * g_level_info.fade_cfg.alpha_scale_b) >> 8;
    F5_PTR(LevelHudLayerC, g_ui_layer_pool)[0xF].alpha = alpha_byte;
    F5_PTR(LevelHudLayerC, g_ui_layer_pool)[2].alpha = alpha_byte;
    F5_PTR(LevelHudLayerC, g_ui_layer_pool)[3].w = is_visible * 6;
    F5_PTR(LevelHudLayerC, g_ui_layer_pool)[4].w = is_visible * 6;
    F5_PTR(LevelHudLayerC, g_ui_layer_pool)[5].w = is_visible * 6;
    F5_PTR(LevelHudLayerC, g_ui_layer_pool)[6].w = is_visible * 3;
    F5_PTR(LevelHudLayerC, g_ui_layer_pool)[7].w = is_visible * 3;
    F5_PTR(LevelHudLayerC, g_ui_layer_pool)[8].w = is_visible * 3;
}

void ui_screen_level_select_fade_alt(f32 alpha_val, s32 state) {

    u8 alpha = (u32)(255.0f - alpha_val);

    if (g_level_delete_mode == 0) {
        if (state == LVLSEL_STATE_ALT_FADE_IN) {
            F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 1, LevelHudLayerAlpha)->alpha = 0xFF - alpha;
            F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 2, LevelHudLayerAlpha)->alpha = 0xFF - alpha;
            F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 4, LevelHudLayerAlpha)->alpha = alpha;
            F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 5, LevelHudLayerAlpha)->alpha = alpha;
            F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 6, LevelHudLayerAlpha)->alpha = alpha;
        } else {
            F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 3, LevelHudLayerAlpha)->alpha = 0xFF - alpha;
            F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 4, LevelHudLayerAlpha)->alpha = alpha;
        }
    } else {
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 1, LevelHudLayerAlpha)->alpha = alpha;
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 2, LevelHudLayerAlpha)->alpha = alpha;
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 3, LevelHudLayerAlpha)->alpha = 0xFF - alpha;
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 5, LevelHudLayerAlpha)->alpha = 0xFF - alpha;
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 6, LevelHudLayerAlpha)->alpha = 0xFF - alpha;
    }
}

void ui_screen_level_select_code_input(s32 *state_out) {

    s32 char_idx;

    char_idx = ui_passcode_wheel_update(1.0f, 1, 1);
    if (F5_PTR_GET(g_stats_wheel, LevelWheelState)->vel == 0.0f) {
        if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
            s32 slot_offset = g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG;
            g_level_slots.code_slots[slot_offset + 1].str[g_level_code_len++] = F5_PTR_GET(g_stats_code_chars, u8)[char_idx];
            ui_text_layout(8, g_level_slots.code_slots[slot_offset + 1].str, 1.0f, -1);
            ui_sfx_move();
            if (g_level_code_len == LVLSEL_NAME_MAX_LEN) {
                ui_text_layout(5, string_table_get(0xFA), 1.0f, -1);
                ui_text_layout(6, string_table_get(0xFB), 1.0f, -1);
                F5_PTR_GET(((LevelPanel *)F5_PTR_GET(g_ui_text_slots, void))->next, LevelItem)->alpha = 0;
                F5_PTR_GET(((LevelPanel *)F5_PTR_GET(g_ui_text_slots, void))->prev, LevelItem)->alpha = 0;
                g_level_fade_alt_t = 1.0f;
                g_level_slot_choice = LVLSEL_CONFIRM_YES;
                g_level_submenu = 1;
                *state_out = LVLSEL_STATE_NAME_FADE_OUT;
            }
        }
        if (input_pressed_buttons(0) & B_BUTTON) {
            if (g_level_code_len != 0) {
                g_level_code_len--;
                g_level_slots.code_slots[(g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG) + 1].str[g_level_code_len] = '-';
                ui_sfx_error();
                ui_text_layout(8, g_level_slots.code_slots[(g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG) + 1].str, 1.0f, -1);
            } else {
                ui_sfx_select();
            }
        }
    }
    pad_button_states_clear(0, (F5_PAD_HORIZ_ANY | B_BUTTON), 0);
}

void ui_screen_level_select_slot_input(s32 *state_out) {

    f32 anim_val;
    f32 yes_scale;
    f32 no_scale;
    u8 yes_glow;
    u8 no_glow;
    s32 choice;

    if (input_pressed_buttons(0) & F5_PAD_LEFT_ANY) {
        ui_sfx_back();
        g_level_slot_choice = (g_level_slot_choice + 1) & 1;
    } else if (input_pressed_buttons(0) & F5_PAD_RIGHT_ANY) {
        ui_sfx_back();
        g_level_slot_choice = (g_level_slot_choice + 1) & 1;
    }
    ui_anim_track_eval(6, &anim_val);
    choice = g_level_slot_choice;
    if (input_pressed_buttons(0) & B_BUTTON) {
        goto do_cancel;
    }
    switch (g_level_slot_choice) {
    case LVLSEL_CONFIRM_YES:
        if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
            if (g_level_submenu != 0) {
                ui_sfx_move();
                g_game_ctx.save_slot = g_level_slots.save_slots[g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG + 1].slot_id;
                if (g_level_slots.save_slots[g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG + 1].active == 0) {
                    save_slot_new_game(g_game_ctx.save_slot, g_level_slots.save_slots[g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG + 1].name);
                    save_slot_save(g_game_ctx.save_slot);
                }
                sndVolume(0, 0x5DC, 0xFD);
                sndVolume(0, 0x5DC, 0xFE);
                F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 5, LevelHudSpriteB)->alpha_alt = 0xFF;
                g_level_return_code = 1;
                *state_out = LVLSEL_STATE_ALPHA_TRANS;
            } else {
                if (g_level_delete_mode == 0) {
                    sndFXStartEx(LVLSEL_SFX_CAROUSEL, LVLSEL_SFX_VOL_ERASE, LVLSEL_SFX_PAN_CENTER, 0);
                    save_slot_delete(g_level_slots.save_slots[g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG + 1].slot_id);
                    g_level_slots.save_slots[g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG + 1].active = 0;
                    ui_text_layout(1, string_table_get(0xF0), 1.0f, -1);
                    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 1, LevelHudSpriteB)->alpha = 0;
                    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 1, LevelHudSpriteB)->alpha_alt = 0;
                    g_level_menu_flags = 0;
                    g_level_carousel_t = 0.0f;
                    *state_out = LVLSEL_STATE_SLOT_ERASE;
                } else {
                    ui_sfx_move();
                    g_level_menu_flags = 0;
                    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 4, LevelHudSpriteB)->alpha_alt = 0;
                    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 5, LevelHudSpriteB)->alpha_alt = 0xFF;
                    g_level_slot_choice = LVLSEL_CONFIRM_NO;
                    g_level_delete_mode = 0;
                    *state_out = LVLSEL_STATE_ALT_FADE_OUT;
                }
            }
            anim_val = 255.0f;
        }
        yes_scale = 1.2f;
        no_scale = 1.0f;
        yes_glow = (u32)anim_val;
        no_glow = 0;
        break;
    case LVLSEL_CONFIRM_NO:
        if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
do_cancel:
            ui_sfx_select();
            g_level_menu_flags = 0;
            F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 1, LevelHudSpriteB)->alpha_alt = 0;
            anim_val = 255.0f;
            if (g_level_submenu != 0) {
                strcpy(g_level_slots.save_slots[g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG + 1].name, "---");
                ui_text_layout(8, "---", 1.0f, -1);
                g_level_delete_mode = 1;
                *state_out = LVLSEL_STATE_ALT_FADE_OUT;
            } else {
                *state_out = (g_level_delete_mode == 0) ? LVLSEL_STATE_ALT_FADE_IN : LVLSEL_STATE_ALT_FADE_OUT;
            }
        }
        yes_scale = 1.0f;
        no_scale = 1.2f;
        yes_glow = 0;
        no_glow = (u32)anim_val;
        break;
    }
    ui_text_layout(5, string_table_get(0xFA), yes_scale, -1);
    ui_text_layout(6, string_table_get(0xFB), no_scale, -1);
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 5, LevelHudSpriteB)->alpha_alt = yes_glow;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 6, LevelHudSpriteB)->alpha_alt = no_glow;
    {
        s32 slot_idx = choice + 5;
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), slot_idx, LevelHudSpriteB)->y += (f32)(F5_PTR_AT(LevelFontDataB, g_ui_primary_font, 9)->line_height - 6) * 0.5f * g_level_info.slot_items[slot_idx].scale * 0.20000005f;
    }
}

void ui_screen_level_select_saves_load(void) {

    u8 medals[64];
    u32 active_slot;
    u32 save_idx;
    u32 medal_idx;
    s32 slot_pos;
    u16 level;
    LevelSaveRec *rec;

    active_slot = save_active_slot_idx_get();
    g_level_slots.scores[0].slot_id = INVALID_IDX_U8;
    for (save_idx = 0; save_idx < LVLSEL_SAVE_SLOT_COUNT; save_idx++) {
        if (save_idx != active_slot) {
            slot_pos = (g_level_slots.scores[0].slot_id == INVALID_IDX_U8) ? 0 : 2;
        } else {
            slot_pos = 1;
        }
        g_level_slots.scores[slot_pos].slot_id = save_idx;
        rec = save_slot_get_ptr(save_idx);
        F5_PTR_SET(g_level_slots.scores[slot_pos].rec, LevelSaveRec, rec);
        if (rec != NULL) {
            level = rec->level;
            level = (level < 0xE) ? level : (level - 1);
        } else {
            level = 0;
        }
        sprintf(g_level_slots.scores[slot_pos].bg_str, "backdrop/ls%02d", level);
        if (F5_PTR_GET(g_level_slots.scores[slot_pos].rec, LevelSaveRec) != NULL) {
            save_name_unpack(F5_PTR_GET(g_level_slots.scores[slot_pos].rec, LevelSaveRec)->packed_name, g_level_slots.scores[slot_pos].name);
            save_medals_unpack(F5_PTR_GET(g_level_slots.scores[slot_pos].rec, LevelSaveRec)->medals, &g_game_ctx_level_medals, medals);
        } else {
            sprintf(g_level_slots.scores[slot_pos].name, ((const char *)g_level_default_name));
        }
        for (medal_idx = 0; medal_idx < LVLSEL_MEDAL_TIERS; medal_idx++) {
            if (F5_PTR_GET(g_level_slots.scores[slot_pos].rec, LevelSaveRec) != NULL) {
                sprintf(g_level_slots.scores[slot_pos].strs[medal_idx], "%d", medals[medal_idx]);
            }
        }
    }
    F5_PTR_SET(g_level_icon_cfg[3].str, char, g_level_slots.scores[0].bg_str);
    F5_PTR_SET(g_level_icon_cfg[4].str, char, g_level_slots.scores[1].bg_str);
    F5_PTR_SET(g_level_icon_cfg[5].str, char, g_level_slots.scores[2].bg_str);
    g_level_carousel_angle = 0;
}

static inline void vec3_set(LevelVec3fPad *vec_out, f32 x, f32 y, f32 z) {
    vec_out->x = x;
    vec_out->y = y;
    vec_out->z = z;
}

void ui_screen_level_select_carousel_update(s32 *state_out, f32 scale_factor) {

    LevelVec3fPad in_vec;
    LevelVec3fPad out_vec;
    LevelMtx44 rot_mtx;
    f32 norm_t;
    f32 ease;
    f32 ang;
    s32 card_idx;
    f32 z;
    f32 px;
    f32 card_scale;
    s8 cur;
    s8 next;
    s8 prev;
    u8 incoming_bright;
    u8 alpha;

    norm_t = g_level_carousel_t / 0.8f;
    ease = math_ease_in_out_quad(norm_t < 1.0f ? norm_t : 1.0f);
    ang = ease * (*state_out == LVLSEL_STATE_CAROUSEL_CW ? 120.0f : -120.0f);
    for (card_idx = 0; card_idx < LVLSEL_SAVE_SLOT_COUNT; card_idx++) {
        s32 card_angle = (1 - card_idx) * LVLSEL_CAROUSEL_STEP_DEG;
        vec3_set(&in_vec, 0.0f, 0.0f, -1.0f);
        rot_matrix_angle_fill_b(&rot_mtx, ang + (f32)g_level_carousel_angle + (f32)card_angle);
        math_scalar_util_4(&rot_mtx, &in_vec, &out_vec);
        z = out_vec.z - -3.0f;
        px = 2.0f * (out_vec.x / z);
        card_scale = 2.0f * (px - (2.0f * ((out_vec.x - 0.5f) / z))) * scale_factor;
        F5_PTR(LevelUiElem, g_ui_layer_pool)[card_idx + 3].x = (px * 300.0f) - (card_scale * 109.44f);
        F5_PTR(LevelUiElem, g_ui_layer_pool)[card_idx + 3].y = (card_scale * -134.40001f) + -4.0f;
        F5_PTR(LevelUiElem, g_ui_layer_pool)[card_idx + 3].sx = card_scale * 1.14f;
        F5_PTR(LevelUiElem, g_ui_layer_pool)[card_idx + 3].sy = card_scale * 1.2f;
        F5_PTR(LevelUiElem, g_ui_layer_pool)[card_idx + 6].x = F5_PTR(LevelUiElem, g_ui_layer_pool)[card_idx + 3].x + (card_scale * 3.0f);
        F5_PTR(LevelUiElem, g_ui_layer_pool)[card_idx + 6].y = F5_PTR(LevelUiElem, g_ui_layer_pool)[card_idx + 3].y + (card_scale * 6.0f);
        F5_PTR(LevelUiElem, g_ui_layer_pool)[card_idx + 6].sx = F5_PTR(LevelUiElem, g_ui_layer_pool)[card_idx + 3].sx;
        F5_PTR(LevelUiElem, g_ui_layer_pool)[card_idx + 6].sy = F5_PTR(LevelUiElem, g_ui_layer_pool)[card_idx + 3].sy;
    }
    cur = g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG;
    next = ((cur + 3) % 3) - 1;
    prev = ((cur + 2) % 3) - 1;
    alpha = (u8)(255 - (u8)(ease * 127.0f));
    incoming_bright = (u8)(ease * 127.0f) + 128;
    (&F5_PTR(LevelUiElem, g_ui_layer_pool)[cur + 4].col)->r = alpha;
    (&F5_PTR(LevelUiElem, g_ui_layer_pool)[cur + 4].col)->g = alpha;
    (&F5_PTR(LevelUiElem, g_ui_layer_pool)[cur + 4].col)->b = alpha;
    (&F5_PTR(LevelUiElem, g_ui_layer_pool)[cur + 4].col)->a = 0xFF;
    (&F5_PTR(LevelUiElem, g_ui_layer_pool)[(*state_out == LVLSEL_STATE_CAROUSEL_CW ? prev : next) + 4].col)->r = incoming_bright;
    (&F5_PTR(LevelUiElem, g_ui_layer_pool)[(*state_out == LVLSEL_STATE_CAROUSEL_CW ? prev : next) + 4].col)->g = incoming_bright;
    (&F5_PTR(LevelUiElem, g_ui_layer_pool)[(*state_out == LVLSEL_STATE_CAROUSEL_CW ? prev : next) + 4].col)->b = incoming_bright;
    (&F5_PTR(LevelUiElem, g_ui_layer_pool)[(*state_out == LVLSEL_STATE_CAROUSEL_CW ? prev : next) + 4].col)->a = 0xFF;
    if (g_level_carousel_t < 0.4f) {
        g_level_carousel_advance = 1;
        alpha = (u8)(((0.4f - g_level_carousel_t) * 255.0f) / 0.4f);
    } else {
        if (g_level_carousel_advance != 0) {
            s32 next_slot;
            g_level_carousel_advance = 0;
            cur = g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG;
            next_slot = cur + 2;
            if (ang > 0.0f) {
                next_slot = cur + 1;
            }
            cur = next_slot;
            cur = ((cur + 1) % 3) - 1;
            next = ((cur + 3) % 3) - 1;
            prev = ((cur + 2) % 3) - 1;
            ui_text_layout(7, g_level_row_text[next], 1.0f, -1);
            ui_text_layout(8, g_level_row_text[cur], 1.0f, -1);
            ui_text_layout(9, g_level_row_text[prev], 1.0f, -1);
            ui_layer_list_set_priority(F5_PTR(void, g_ui_fade_handle), &F5_PTR(LevelUiElem, g_ui_layer_pool)[next + 4], 0x14);
            ui_layer_list_set_priority(F5_PTR(void, g_ui_fade_handle), &F5_PTR(LevelUiElem, g_ui_layer_pool)[cur + 4], 0x1E);
            ui_layer_list_set_priority(F5_PTR(void, g_ui_fade_handle), &F5_PTR(LevelUiElem, g_ui_layer_pool)[prev + 4], 0x14);
            ui_screen_level_select_score_text(cur);
        }
        alpha = (g_level_carousel_t >= 0.8f) ? 0xFF : (u8)(255.0f - (((0.8f - g_level_carousel_t) * 255.0f) / 0.4f));
    }
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 7, LevelUiElem)->col.a = (alpha * g_level_info.carousel_fade.alpha_scale_a) >> 8;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 8, LevelUiElem)->col.a = alpha;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 9, LevelUiElem)->col.a = (alpha * g_level_info.carousel_fade.alpha_scale_b) >> 8;
    for (card_idx = 0; card_idx < LVLSEL_MEDAL_TIERS; card_idx++) {
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), card_idx + 10, LevelUiElem)->col.a = alpha;
    }
    F5_PTR(LevelUiElem, g_ui_layer_pool)[2].col.a = alpha;
    if (*state_out == LVLSEL_STATE_CAROUSEL_CW) {
        F5_PTR_SET(F5_PTR(LevelUiElem, g_ui_layer_pool)[13].text, u16, &F5_PTR_GET(g_ui_string_table_offsets, u16)[g_level_icon_cfg[13].string_index]);
    } else {
        F5_PTR_SET(F5_PTR(LevelUiElem, g_ui_layer_pool)[14].text, u16, &F5_PTR_GET(g_ui_string_table_offsets, u16)[g_level_icon_cfg[13].string_index]);
    }
    if (g_level_carousel_t > 0.8f) {
        g_level_carousel_angle += (s32)ang;
        if (g_level_carousel_angle >= 121) {
            g_level_carousel_angle -= 360;
        }
        if (g_level_carousel_angle < -120) {
            g_level_carousel_angle += 360;
        }
        F5_PTR_SET(F5_PTR(LevelUiElem, g_ui_layer_pool)[13].text, u16, &F5_PTR_GET(g_ui_string_table_offsets, u16)[g_level_icon_cfg[12].string_index]);
        F5_PTR_SET(F5_PTR(LevelUiElem, g_ui_layer_pool)[14].text, u16, &F5_PTR_GET(g_ui_string_table_offsets, u16)[g_level_icon_cfg[12].string_index]);
        *state_out = LVLSEL_STATE_MAIN_INPUT;
    }
}

static __inline__ f32 clamp_max1(f32 x) {
    return !(x < 1.0f) ? 1.0f : x;
}

static __inline__ f32 clamp_min0(f32 x) {
    return !(x > 0.0f) ? 0.0f : x;
}

void ui_screen_level_select_slot_update(s32 *state_out) {

    s32 slot_idx = g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG + 4;
    f32 ease;
    f32 scale;
    u8 card_alpha;
    u8 prompt_alpha;
    u32 text_idx;

    if (g_level_carousel_t < 0.4f) {
        ease = 1.0f - math_ease_in_out_quad(clamp_max1(g_level_carousel_t / 0.4f));
        card_alpha = (u8)(u32)(clamp_min0(1.0f - g_level_carousel_t / 0.4f) * 255.0f);
        g_level_slot_fade = 1;
        F5_PTR(LevelSlotB, g_ui_layer_pool)[2].alpha = card_alpha;
        for (text_idx = 10; text_idx < 14; text_idx++) {
            F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), text_idx, LevelSlotB)->alpha = card_alpha;
        }
    } else {
        ease = math_ease_in_out_quad(clamp_max1((g_level_carousel_t - 0.4f) / 0.4f));
        card_alpha = (u8)(u32)(clamp_max1((g_level_carousel_t - 0.4f) / 0.4f) * 255.0f);
        if (g_level_slot_fade != 0) {
            g_level_slot_fade = 0;
            ui_text_layout(8, ((LevelStr4 *)g_level_default_name)->s, 1.0f, -1);
            *(LevelStr4 *)g_level_row_text[g_level_carousel_angle / LVLSEL_CAROUSEL_STEP_DEG] = (*(LevelStr4 *)g_level_default_name);
            F5_PTR_SET(F5_PTR(LevelSlotB, g_ui_layer_pool)[slot_idx].text, u16, &F5_PTR_GET(g_ui_string_table_offsets, u16)[g_level_string_index]);
        }
        F5_PTR(LevelSlotB, g_ui_layer_pool)[2].flags = 0;
        for (text_idx = 10; text_idx < 14; text_idx++) {
            F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), text_idx, LevelSlotB)->flags = 0;
        }
    }

    scale = !(ease > 0.01f) ? 0.01f : ease;
    prompt_alpha = (u8)(u32)(clamp_min0(1.0f - g_level_carousel_t / 0.8f) * 255.0f);

    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 8, LevelSlotB)->alpha = card_alpha;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 5, LevelSlotB)->alpha = prompt_alpha;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 6, LevelSlotB)->alpha = prompt_alpha;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 4, LevelSlotB)->alpha = prompt_alpha;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 1, LevelSlotB)->alpha = 0xFF - prompt_alpha;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 2, LevelSlotB)->alpha = 0xFF - prompt_alpha;

    F5_PTR(LevelSlotB, g_ui_layer_pool)[slot_idx].x = scale * -109.44f;
    F5_PTR(LevelSlotB, g_ui_layer_pool)[slot_idx].y = scale * -134.40001f + -4.0f;
    F5_PTR(LevelSlotB, g_ui_layer_pool)[slot_idx].sx = scale * 1.14f;
    F5_PTR(LevelSlotB, g_ui_layer_pool)[slot_idx].sy = scale * 1.2f;

    F5_PTR(LevelSlotB, g_ui_layer_pool)[slot_idx + 3].x = F5_PTR(LevelSlotB, g_ui_layer_pool)[slot_idx].x + scale * 3.0f;
    F5_PTR(LevelSlotB, g_ui_layer_pool)[slot_idx + 3].y = F5_PTR(LevelSlotB, g_ui_layer_pool)[slot_idx].y + scale * 6.0f;
    F5_PTR(LevelSlotB, g_ui_layer_pool)[slot_idx + 3].sx = F5_PTR(LevelSlotB, g_ui_layer_pool)[slot_idx].sx;
    F5_PTR(LevelSlotB, g_ui_layer_pool)[slot_idx + 3].sy = F5_PTR(LevelSlotB, g_ui_layer_pool)[slot_idx].sy;

    if (g_level_carousel_t > 0.8f) {
        g_level_tab = LVLSEL_TAB_SLOT;
        *state_out = LVLSEL_STATE_MAIN_INPUT;
    }
}

void ui_screen_level_select_score_text(s8 slot_offset) {

    u32 medal_idx;

    F5_PTR(LevelHudLayerD, g_ui_layer_pool)[2].w = LVLSEL_MEDAL_TIERS;
    ui_text_layout(0xA, g_level_slots.score_text[slot_offset + 1].strs[0], 1.0f, -1);
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 10, LevelHudLayerD)->alpha = 0;
    for (medal_idx = 1; medal_idx < LVLSEL_MEDAL_TIERS; medal_idx++) {
        ui_text_layout(medal_idx + 0xA, g_level_slots.score_text[slot_offset + 1].strs[medal_idx], 1.0f, 0xA);
    }
    if (g_level_slots.score_text[slot_offset + 1].active != 0) {
        if (g_level_slots.score_text[slot_offset + 1].strs[3][0] == '0') {
            F5_PTR(LevelHudLayerD, g_ui_layer_pool)[2].w = 3;
            F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 10, LevelHudLayerD)->w -= 1;
        }
    } else {
        F5_PTR(LevelHudLayerD, g_ui_layer_pool)[2].w = 0;
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 10, LevelHudLayerD)->w = 0;
    }
}

void ui_screen_level_select_text_init(void) {

    ui_text_layout(0, string_table_get(0xEF), 1.0f, -1);
    ui_text_layout(1, string_table_get(0xF0), 1.0f, -1);
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 1, LevelHudLayerAlphaB)->alpha = 0;
    ui_text_layout(2, string_table_get(0xE5), 1.0f, -1);
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 2, LevelHudLayerAlphaB)->alpha = 0;
    ui_text_layout(3, string_table_get(0xF8), 1.0f, -1);
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 3, LevelHudLayerAlphaB)->alpha = 0;
    ui_text_layout(4, string_table_get(0xF9), 1.0f, -1);
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 4, LevelHudLayerAlphaB)->alpha = 0;
    ui_text_layout(5, string_table_get(0xFA), 1.0f, -1);
    ui_text_layout(6, string_table_get(0xFB), 1.0f, -1);
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 5, LevelHudLayerAlphaB)->alpha = 0;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 6, LevelHudLayerAlphaB)->alpha = 0;
    ui_text_layout(7, g_level_header_text[0], 1.0f, -1);
    ui_text_layout(8, g_level_header_text[1], 1.0f, -1);
    ui_text_layout(9, g_level_header_text[2], 1.0f, -1);
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 7, LevelHudLayerAlphaB)->alpha = 0;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 8, LevelHudLayerAlphaB)->alpha = 0;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 9, LevelHudLayerAlphaB)->alpha = 0;
    ui_screen_level_select_score_text(0);
    ui_text_layout(0xE, string_table_get(0xEB), 1.0f, -1);
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 14, LevelHudLayerAlphaB)->alpha = 0;
    ui_text_layout(0xF, string_table_get(0xE9), 1.0f, -1);
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 15, LevelHudLayerAlphaB)->alpha = 0;
    ui_text_layout(0x10, string_table_get(0xEA), 1.0f, -1);
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 16, LevelHudLayerAlphaB)->alpha = 0;
}

void ui_screen_level_select_layer_init(void) {

    color_rgb_bytes_store(((LevelHudColor *)g_level_color_cfg)->r, ((LevelHudColor *)g_level_color_cfg)->g, ((LevelHudColor *)g_level_color_cfg)->b);
    ui_layer_place(1, 1, 1, 0xFF, 1, 1, 0x02400003, NULL);
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[1].r = 0;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[1].g = 0;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[1].b = 0;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[1].a = 0xFF;
    ui_layer_place(3, 3, 0, 0x14, 0, 7, 0x02401003, NULL);
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[3].r = 0x80;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[3].g = 0x80;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[3].b = 0x80;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[3].a = 0xFF;
    ui_layer_place(2, 9, 2, 0, 4, 1, 0x02401003, NULL);
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[2].r = 0xFF;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[2].g = 0xFF;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[2].b = 0xFF;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[2].a = 0;
    if (g_level_slots.game_state.active != 0) {
        if (g_level_slots.game_state.level == '0') {
            F5_PTR(LevelHudLayerE, g_ui_layer_pool)[2].w = 3;
        }
    } else {
        F5_PTR(LevelHudLayerE, g_ui_layer_pool)[2].w = 0;
    }
    ui_layer_place(4, 4, 0, 0x1E, 0, 7, 0x02401003, NULL);
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[4].r = 0xFF;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[4].g = 0xFF;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[4].b = 0xFF;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[4].a = 0xFF;
    ui_layer_place(5, 5, 0, 0x14, 0, 7, 0x02401003, NULL);
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[5].r = 0x80;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[5].g = 0x80;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[5].b = 0x80;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[5].a = 0xFF;
    ui_layer_place(6, 6, 0, 0x13, 0, 1, 0x02401013, &g_level_layer_cfg_b);
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[6].r = 0;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[6].g = 0;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[6].b = 0;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[6].a = 0xFF;
    ui_layer_place(7, 6, 0, 0x13, 0, 1, 0x02401013, &g_level_layer_cfg_b);
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[7].r = 0;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[7].g = 0;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[7].b = 0;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[7].a = 0xFF;
    ui_layer_place(8, 6, 0, 0x13, 0, 1, 0x02401013, &g_level_layer_cfg_b);
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[8].r = 0;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[8].g = 0;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[8].b = 0;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[8].a = 0xFF;
    ui_layer_place(9, 0xA, 3, 0x28, 1, 7, 0x02400000, NULL);
    ui_layer_place(0xA, 0xA, 4, 0x28, 1, 7, 0x02402000, NULL);
    ui_layer_place(0xB, 0xB, 5, 0x28, 4, 1, 0x02402000, NULL);
    ui_layer_place(0xC, 0xB, 6, 0x28, 4, 1, 0x02404000, NULL);
    ui_layer_place(0xD, 0xC, 7, 0x19, 1, 4, 0x02401003, NULL);
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[0xD].r = 0xFF;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[0xD].g = 0xFF;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[0xD].b = 0xFF;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[0xD].a = 0xFF;
    ui_layer_place(0xE, 0xC, 8, 0x19, 1, 4, 0x02403003, NULL);
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[0xE].r = 0xFF;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[0xE].g = 0xFF;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[0xE].b = 0xFF;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[0xE].a = 0xFF;
    ui_layer_place(0xF, 0xE, 9, 0xA, 2, 1, 0x02401013, &g_level_layer_cfg_a);
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[0xF].r = 0xFF;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[0xF].g = 0xFF;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[0xF].b = 0xFF;
    F5_PTR(LevelHudLayerE, g_ui_layer_pool)[0xF].a = 0;
}

void ui_screen_level_select_alpha_update(f32 alpha_val, s32 state) {

    u8 alpha;

    ui_passcode_wheel_update(math_ease_in_out_quad(alpha_val / 255.0f), 0, 0);
    alpha = (u32)(255.0f - alpha_val);
    if (state == LVLSEL_STATE_NAME_FADE_OUT) {
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 3, LevelHudLayerAlphaC)->alpha = alpha;
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 5, LevelHudLayerAlphaC)->alpha = alpha;
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 6, LevelHudLayerAlphaC)->alpha = alpha;
    } else {
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 1, LevelHudLayerAlphaC)->alpha = alpha;
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 2, LevelHudLayerAlphaC)->alpha = alpha;
    }
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 15, LevelHudLayerAlphaC)->alpha = alpha;
    F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 16, LevelHudLayerAlphaC)->alpha = 0xFF - alpha;
}
