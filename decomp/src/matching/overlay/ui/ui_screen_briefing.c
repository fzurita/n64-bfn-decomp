/* Merged Pure-C TU: overlay/ui/ui_screen_briefing (12 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "n64_pad.h"

#define BRIEFING_HIGHSCORE_COUNT  10
#define BRIEFING_PAGE_ROW_COUNT   5
#define BRIEFING_PAGE_FIRST       0
#define BRIEFING_PAGE_SECOND      5
#define BRIEFING_MEDAL_TIERS      4
#define BRIEFING_MEDAL_MASK_5BIT  0x1F

typedef enum BriefingScreenState {
    BRIEFING_STATE_FRAME_SLIDE  = 0,
    BRIEFING_STATE_IDLE_INPUT   = 1,
    BRIEFING_STATE_PAGE_FADE    = 2,
    BRIEFING_STATE_PANEL_SLIDE  = 3,
    BRIEFING_STATE_ALPHA_TRANS  = 4
} BriefingScreenState;

typedef enum BriefingSubState {
    BRIEFING_SUB_MENU_INPUT      = 0,
    BRIEFING_SUB_CONFIRM_FADE    = 1,
    BRIEFING_SUB_HIGHSCORE_RESET = 2,
    BRIEFING_SUB_HIDDEN          = 3
} BriefingSubState;

typedef enum BriefingMenuChoice {
    BRIEFING_MENU_RESET = 0,
    BRIEFING_MENU_BACK  = 1
} BriefingMenuChoice;

typedef enum BriefingConfirmChoice {
    BRIEFING_CONFIRM_YES = 0,
    BRIEFING_CONFIRM_NO  = 1
} BriefingConfirmChoice;

typedef struct {
    u8 pad_00[0x04];
    f32 y0;         /* 0x04 */
    u8 pad_08[0x5C];
    f32 y1;         /* 0x64 */
} BriefingLayout;
typedef struct {
    u8 pad_00[0x08];
    f32 y;          /* 0x08 */
    u8 pad_0C[0x1C];
} BriefingItem;
typedef struct {
    u8 pad_00[0x50];
    u8 anim0[0x3C]; /* 0x50 */
    u8 anim1[0x3C]; /* 0x8C */
    u8 anim2[0x3C]; /* 0xC8 */
    u8 anim3[0x3C]; /* 0x104 */
    u8 anim4[0x3C]; /* 0x140 */
} BriefingPanel;
typedef struct {
    s32 head;     /* 0x00 */
    s32 aux_head;     /* 0x04 */
    s32 text_head;     /* 0x08 */
    s32 layer_head;     /* 0x0C */
} BriefingCanvasCtx;
typedef struct {
    u8 pad_00[0x18];
    f32 y;
    u8 pad_1c[0x2B - 0x1C];
    u8 alpha;
    u8 pad_2c[0x34 - 0x2C];
    u8 alpha_alt;
} BriefingHudSpriteA;
typedef struct {
    u8 pad_00[0x24];
    F5_PTR_CELL(u8) font_data;
} BriefingFontA;
typedef struct {
    u8 pad_00[0x10];
    f32 sy;
    u8 pad_14[0x28 - 0x14];
} BriefingHudItemA;
typedef struct {
    /* 0x00 */ u8 pad_00[0x2B];
    /* 0x2B */ u8 alpha;
} BriefingHudLayerAlpha;
typedef struct {
    u8 pad_00[0x18];
    f32 y;
    u8 pad_1c[0x2B - 0x1C];
    u8 alpha;
    u8 pad_2c[0x34 - 0x2C];
    u8 alpha_alt;
} BriefingHudSpriteB;
typedef struct {
    u8 pad_00[0x24];
    F5_PTR_CELL(u8) font_data;
} BriefingFontB;
typedef struct {
    u8 pad_00[0x10];
    f32 sy;
    u8 pad_14[0x28 - 0x14];
} BriefingHudItemB;
typedef struct {
    /* 0x00 */ u16 packed_name;
    /* 0x02 */ u8 level;
    /* 0x03 */ u8 pad_03;
    /* 0x04 */ u32 medals;
    /* 0x08 */ u32 pad_08;
} BriefingHighScore;
typedef struct {
    /* 0x00 */ s32 title;
    /* 0x04 */ char name[4];
    /* 0x08 */ s32 level_text;
    /* 0x0C */ s32 rank_text;
    /* 0x10 */ char strs[4][3];
} BriefingEntry;
typedef struct {
    F5_PTR_CELL(char) title_str;
    char pilot_name[4];
    F5_PTR_CELL(char) level_str;
    F5_PTR_CELL(char) rank_str;
    char bronze_str[3];
    char silver_str[3];
    char gold_str[3];
    u8 platinum_str[3];
} BriefingRow;
typedef struct {
    s16 x;
    s16 y;
} BriefingPos;
typedef struct {
    u8 pad_00[0x04];
    s16 active;
} BriefingWidget;
typedef struct {
    u8 pad_00[0x74];
    u16 string_base;
} BriefingIconTable;
typedef struct {
    u8 pad_00[0x16C];
    u16 count;
} BriefingPanelData;
typedef struct {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ u16 active;
    /* 0x06 */ u8 pad_06[0x25];
    /* 0x2B */ u8 alpha;
} BriefingHudLayerA;
typedef struct {
    u8 pad_00[0x4];
    u16 w;
    u8 pad_06[0x2];
    F5_PTR_CELL(u16) txt;
    u8 pad_0c[0x28 - 0xC];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad_2c[0x3C - 0x2C];
} BriefingHudLayerB;
typedef struct {
    u8 pad_00[0x2B];
    u8 alpha;
    u8 pad_2c[0x3C - 0x2C];
} BriefingHudLayerC;
typedef struct {
    u8 pad_00[0x2B];
    u8 alpha;
} BriefingHudSpriteC;
typedef struct {
    /* 0x00 */ u8 pad_00[0x2B];
    /* 0x2B */ u8 alpha;
} BriefingHudLayerD;
typedef struct {
    /* 0x00 */ u8 pad_00[0x193];
    /* 0x193 */ u8 alpha;
} BriefingHudObjD;

extern BriefingLayout g_briefing_layout;
extern s32 g_briefing_screen_cfg_d;
extern BriefingCanvasCtx g_ui_canvas_ctx;
extern s32 g_ui_fade_handle;
extern f32 g_ui_delta_time;
extern s32 g_ui_initialized;
extern f32 g_briefing_fade_t;
extern f32 g_briefing_idle_timer;
extern s32 g_briefing_menu_choice;
extern s32 g_briefing_return_code;
extern s32 g_briefing_flags;
extern s32 g_briefing_menu_flags;
extern s32 g_briefing_highscore_choice;
extern const char k_str_d[];
extern const char k_str_empty[];
extern F5_PTR_CELL(u16) g_ui_string_table_offsets;
extern s32 g_briefing_layer_cfg;

extern void heap_free(void *);
extern void pad_records_pump(void);
extern void ring_cursor_zeroer(void);
extern void dl_frame_seal(void);
extern void present_barrier_and_frame_record_drain(void);
extern void frame_post_seal_gc(s32);
extern void dl_segment_begin(BriefingCanvasCtx *);
extern void dc0_retry_wait(void);
extern s32 ui_layer_list_build_active_chain(s32, s32);
extern f32 frame_timer_step_dt(void);
extern void pad_button_states_update(void);
extern void ui_screen_begin(s32, s32, s32, s32, s32, s32, void *, void *, void *, void *);
extern void ui_anim_begin_in(void);
extern s32 ui_text_slots_build_list(void);
extern void sndVolume(s32, s32, s32);
extern u32 input_pressed_buttons(s32);
extern void ui_sfx_back(void);
extern u32 string_table_get(s32);
extern void ui_sfx_select(void);
extern void ui_sfx_move(void);
extern void save_highscore_reset_defaults(s32);
extern void *heap_alloc(s32, s32);
extern s32 sprintf(char *, const char *, ...);
extern void save_name_unpack(u16, char *);
extern BriefingHighScore *save_highscores_get_ptr(void);
extern s32 medal_calc_rank_from_counts(u8 *);
extern void color_rgb_bytes_store(u8, u8, u8);
extern void ui_layer_place(s32, s32, s32, u8, u16, u16, s32, void *);
void ui_screen_briefing_idle_input(s32 fade_audio, s32 *state_out, s32 *sub_state_out);
void ui_screen_briefing_menu_input(s32 *state_out, s32 *sub_state_out);
void ui_screen_briefing_fade_update(s32 *sub_state_out);
void ui_screen_briefing_highscore_input(s32 *state_out, s32 *sub_state_out);
void ui_screen_briefing_highscores_load(void);
void ui_screen_briefing_rows_layout(u32 page_offset);
void ui_screen_briefing_text_init(void);
void ui_screen_briefing_layer_init(void);
void ui_screen_briefing_fade_out(s32 *state_out, s32 *sub_state_out);
void ui_screen_briefing_alpha_update(f32 alpha_val);
void ui_screen_briefing_alpha_fill(f32 alpha_norm);

const char k_briefing_backdrop_bg_d[16] = "backdrop/bgD";

const char k_briefing_ov_wp[12] = "ov/ov_wp";

const char k_briefing_backdrop_fs05[16] = "backdrop/fs05";

const char k_briefing_backdrop_fs06[16] = "backdrop/fs06";

const char k_briefing_backdrop_ms_medals[20] = "backdrop/msMedals";

const char k_briefing_backdrop_button_b[20] = "backdrop/buttonB";

typedef union BriefingItemsUnion {
    BriefingItem items[8];
    BriefingHudItemA menu_items[1];
    BriefingHudItemB confirm_items[1];
} BriefingItemsUnion;
extern BriefingItemsUnion g_briefing_items;

extern s32 ui_anim_track_eval(s32, void *);
extern u32 g_mission_flags;
extern u8 g_briefing_icon_table[];
extern F5Ptr32 g_ui_layer_pool;
extern u32 g_briefing_page;
extern u32 g_briefing_prev_page;
extern F5_PTR_CELL(void) g_briefing_entries;
extern F5_PTR_CELL(void) g_briefing_positions;
extern F5_PTR_CELL(void) g_briefing_string_indices;
extern void ui_text_layout(s32, void *, f32, s32);
extern s32 ui_anim_begin_out(void);
extern F5Ptr32 g_ui_text_slots;
extern F5Ptr32 g_ui_primary_font;

s32 ui_screen_briefing_run(s32 fade_audio) {

    f32 anim_t;
    u32 state;
    u32 sub_state;
    s32 done;
    u32 item_idx;

    F5_PTR_SET(g_briefing_entries, void, (void *)(NULL));
    if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
        g_briefing_layout.y0 += 30.0f;
        g_briefing_layout.y1 += 30.0f;
        for (item_idx = 0; item_idx < 8; item_idx++) {
            g_briefing_items.items[item_idx].y += 30.0f;
        }
    }

    ui_screen_begin(1, 0x33, 8, 0xF, 8, 8, ((s32 *)g_briefing_icon_table), g_briefing_items.items, &g_briefing_layout, &g_briefing_screen_cfg_d);
    done = 0;
    ui_screen_briefing_highscores_load();
    ui_screen_briefing_layer_init();
    ui_screen_briefing_text_init();
    ui_anim_begin_in();

    sub_state = BRIEFING_SUB_HIDDEN;
    state = BRIEFING_STATE_FRAME_SLIDE;
    g_briefing_menu_choice = BRIEFING_MENU_BACK;
    g_briefing_page = BRIEFING_PAGE_FIRST;
    g_briefing_prev_page = BRIEFING_PAGE_FIRST;
    g_briefing_idle_timer = 12.0f;
    g_briefing_flags = 0;
    g_briefing_fade_t = 0.0f;

    while (1) {
        g_ui_delta_time = frame_timer_step_dt();
        pad_records_pump();
        pad_button_states_update();

        switch (state) {
            case BRIEFING_STATE_FRAME_SLIDE:
                if (ui_anim_track_eval(0, F5_PTR(BriefingPanel, g_ui_layer_pool)->anim0) != 0) {
                    if (g_ui_initialized != 0) {
                        state = BRIEFING_STATE_PANEL_SLIDE;
                    } else {
                        done = 1;
                    }
                }
                break;
            case BRIEFING_STATE_PANEL_SLIDE:
                ui_anim_track_eval(3, F5_PTR(BriefingPanel, g_ui_layer_pool)->anim3);
                ui_anim_track_eval(4, F5_PTR(BriefingPanel, g_ui_layer_pool)->anim4);
                ui_anim_track_eval(1, F5_PTR(BriefingPanel, g_ui_layer_pool)->anim1);
                if (ui_anim_track_eval(2, F5_PTR(BriefingPanel, g_ui_layer_pool)->anim2) != 0) {
                    state = BRIEFING_STATE_ALPHA_TRANS;
                    g_briefing_fade_t = 0.5f;
                }
                break;
            case BRIEFING_STATE_ALPHA_TRANS:
                if (ui_anim_track_eval(6, &anim_t) != 0) {
                    if (g_ui_initialized != 0) {
                        state = BRIEFING_STATE_IDLE_INPUT;
                        sub_state = BRIEFING_SUB_MENU_INPUT;
                    } else {
                        state = BRIEFING_STATE_FRAME_SLIDE;
                    }
                }
                ui_screen_briefing_alpha_update(anim_t);
                break;
            case BRIEFING_STATE_IDLE_INPUT:
                ui_screen_briefing_idle_input(fade_audio, &state, &sub_state);
                break;
            case BRIEFING_STATE_PAGE_FADE:
                break;
        }

        if (g_briefing_fade_t > 0.0f) {
            g_briefing_fade_t += g_ui_delta_time;
            if (g_briefing_fade_t > 0.5f && state == BRIEFING_STATE_ALPHA_TRANS) {
                if (g_ui_initialized != 0) {
                    if (g_briefing_fade_t > 1.0f) {
                        g_briefing_fade_t = 0.0f;
                    }
                } else {
                    if (g_briefing_fade_t > 0.5f) {
                        g_briefing_fade_t = 0.5f;
                    }
                }
            } else {
                if (g_briefing_fade_t > 0.5f) {
                    if (g_briefing_prev_page != g_briefing_page) {
                        g_briefing_prev_page = g_briefing_page;
                        ui_screen_briefing_rows_layout(g_briefing_page);
                    }
                }
                if (g_briefing_fade_t > 1.0f) {
                    g_briefing_fade_t = 0.0f;
                    state = BRIEFING_STATE_IDLE_INPUT;
                }
            }
        }

        switch (sub_state) {
            case BRIEFING_SUB_MENU_INPUT:
                if (!(g_mission_flags & MISSION_FLAG_END_TRIGGERED)) {
                    ui_screen_briefing_menu_input(&state, &sub_state);
                }
                break;
            case BRIEFING_SUB_CONFIRM_FADE:
                ui_screen_briefing_fade_update(&sub_state);
                break;
            case BRIEFING_SUB_HIGHSCORE_RESET:
                ui_screen_briefing_highscore_input(&state, &sub_state);
                break;
        }

        if (done != 0) {
            break;
        }

        dc0_retry_wait();
        g_ui_canvas_ctx.layer_head = ui_layer_list_build_active_chain(g_ui_fade_handle, -1);
        g_ui_canvas_ctx.text_head = ui_text_slots_build_list();
        g_ui_canvas_ctx.head = 0;

        if (state != BRIEFING_STATE_FRAME_SLIDE && state != BRIEFING_STATE_PANEL_SLIDE) {
            f32 fade_dist = (g_briefing_fade_t > 0.5f) ? (1.0f - g_briefing_fade_t) : g_briefing_fade_t;
            ui_screen_briefing_alpha_fill(1.0f - (2.0f * fade_dist));
        }

        ring_cursor_zeroer();
        dl_segment_begin(&g_ui_canvas_ctx);
        dl_frame_seal();
        frame_post_seal_gc(INVALID_IDX_U8);
    }

    present_barrier_and_frame_record_drain();
    heap_free(((void *)F5_PTR_GET(g_briefing_string_indices, void)));
    heap_free(((void *)F5_PTR_GET(g_briefing_positions, void)));
    heap_free(((void *)F5_PTR_GET(g_briefing_entries, void)));

    if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
        g_briefing_layout.y0 -= 30.0f;
        g_briefing_layout.y1 -= 30.0f;
        for (item_idx = 0; item_idx < 8; item_idx++) {
            g_briefing_items.items[item_idx].y -= 30.0f;
        }
    }

    return g_briefing_return_code;
}

void ui_screen_briefing_idle_input(s32 fade_audio, s32 *state_out, s32 *sub_state_out) {

    g_briefing_prev_page = g_briefing_page;
    g_briefing_idle_timer -= g_ui_delta_time;
    if (g_briefing_idle_timer < 0.0f) {
        if ((g_mission_flags & MISSION_FLAG_END_TRIGGERED) && (g_briefing_page == BRIEFING_PAGE_SECOND)) {
            ui_screen_briefing_fade_out(state_out, sub_state_out);
            if (fade_audio != 0) {
                sndVolume(0, 0x5DC, 0xFD);
                sndVolume(0, 0x5DC, 0xFE);
            }
            g_briefing_return_code = 0;
        } else {
            g_briefing_page = (g_briefing_page == BRIEFING_PAGE_FIRST) ? BRIEFING_PAGE_SECOND : BRIEFING_PAGE_FIRST;
            g_briefing_fade_t = g_ui_delta_time;
            *state_out = BRIEFING_STATE_PAGE_FADE;
            g_briefing_idle_timer = 8.0f;
        }
    } else if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
        if (input_pressed_buttons(0) & (F5_PAD_HORIZ_ANY | F5_PAD_ACCEPT_ANY)) {
            g_mission_flags |= MISSION_FLAG_SKIP_BRIEFING;
            ui_screen_briefing_fade_out(state_out, sub_state_out);
            g_briefing_return_code = 0;
        }
    } else if ((input_pressed_buttons(0) & F5_PAD_LEFT_ANY) && (*sub_state_out != BRIEFING_SUB_HIGHSCORE_RESET)) {
        ui_sfx_back();
        g_briefing_page = (g_briefing_page == BRIEFING_PAGE_FIRST) ? BRIEFING_PAGE_SECOND : BRIEFING_PAGE_FIRST;
        g_briefing_fade_t = g_ui_delta_time;
        *state_out = BRIEFING_STATE_PAGE_FADE;
        g_briefing_idle_timer = 8.0f;
    } else if ((input_pressed_buttons(0) & F5_PAD_RIGHT_ANY) && (*sub_state_out != BRIEFING_SUB_HIGHSCORE_RESET)) {
        ui_sfx_back();
        g_briefing_page = (g_briefing_page == BRIEFING_PAGE_FIRST) ? BRIEFING_PAGE_SECOND : BRIEFING_PAGE_FIRST;
        g_briefing_fade_t = g_ui_delta_time;
        *state_out = BRIEFING_STATE_PAGE_FADE;
        g_briefing_idle_timer = 8.0f;
    }
}

void ui_screen_briefing_menu_input(s32 *state_out, s32 *sub_state_out) {

    f32 anim_val;
    f32 reset_scale;
    f32 back_scale;
    u8 reset_glow;
    u8 back_glow;
    s32 slot_idx;

    if ((input_pressed_buttons(0) & F5_PAD_UP_ANY) || (input_pressed_buttons(0) & F5_PAD_DOWN_ANY)) {
        ui_sfx_back();
        g_briefing_menu_flags = 0;
        g_briefing_menu_choice = (g_briefing_menu_choice + 1) & 1;
    } else if (input_pressed_buttons(0) & B_BUTTON) {
        ui_sfx_select();
        ui_anim_begin_out();
        if (g_briefing_fade_t == 0.0f) {
            g_briefing_fade_t = g_ui_delta_time;
        } else if (g_briefing_fade_t > 0.5f) {
            g_briefing_fade_t = 1.0f - g_briefing_fade_t;
        }
        *state_out = BRIEFING_STATE_ALPHA_TRANS;
        *sub_state_out = BRIEFING_SUB_HIDDEN;
        g_briefing_idle_timer = 8.0f;
        return;
    }
    ui_anim_track_eval(7, &anim_val);
    switch (g_briefing_menu_choice) {
    case BRIEFING_MENU_RESET:
        if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
            ui_sfx_move();
            ui_anim_begin_in();
            ui_text_layout(0xC, string_table_get(0xFA), 1.0f, -1);
            ui_text_layout(0xD, string_table_get(0xFB), 1.0f, -1);
            F5_PTR_AT(BriefingHudSpriteA, g_ui_text_slots, 12)->alpha = 0;
            F5_PTR_AT(BriefingHudSpriteA, g_ui_text_slots, 13)->alpha = 0;
            g_briefing_highscore_choice = BRIEFING_CONFIRM_NO;
            *sub_state_out = BRIEFING_SUB_CONFIRM_FADE;
        }
        reset_scale = 1.2f;
        back_scale = 1.0f;
        reset_glow = (u32)anim_val;
        back_glow = 0;
        break;
    case BRIEFING_MENU_BACK:
        if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
            ui_sfx_select();
            ui_anim_begin_out();
            if (g_briefing_fade_t == 0.0f) {
                g_briefing_fade_t = g_ui_delta_time;
            } else if (g_briefing_fade_t > 0.5f) {
                g_briefing_fade_t = 1.0f - g_briefing_fade_t;
            }
            *state_out = BRIEFING_STATE_ALPHA_TRANS;
            *sub_state_out = BRIEFING_SUB_HIDDEN;
            g_briefing_idle_timer = 8.0f;
        }
        reset_scale = 1.0f;
        back_scale = 1.2f;
        reset_glow = 0;
        back_glow = (u32)anim_val;
        break;
    }
    ui_text_layout(9, string_table_get(0x9C), reset_scale, -1);
    ui_text_layout(0xA, string_table_get(0xE5), back_scale, -1);
    F5_PTR_AT(BriefingHudSpriteA, g_ui_text_slots, 9)->alpha_alt = reset_glow;
    F5_PTR_AT(BriefingHudSpriteA, g_ui_text_slots, 10)->alpha_alt = back_glow;
    slot_idx = g_briefing_menu_choice + 9;
    F5_PTR_AT(BriefingHudSpriteA, g_ui_text_slots, slot_idx)->y += (f32)(F5_PTR_GET(F5_PTR(BriefingFontA, g_ui_primary_font)->font_data, u8)[0x808] - 6) * 0.5f * g_briefing_items.menu_items[slot_idx].sy * (1.2f - 1.0f);
}

void ui_screen_briefing_fade_update(s32 *sub_state_out) {

    f32 anim_val;
    u8 alpha;

    if (ui_anim_track_eval(5, &anim_val) != 0) {
        if (g_ui_initialized != 0) {
            ui_anim_begin_out();
            ui_text_layout(9, string_table_get(0x9C), 1.0f, -1);
            ui_text_layout(0xA, string_table_get(0xE5), 1.0f, -1);
            g_briefing_menu_choice = BRIEFING_MENU_BACK;
            *sub_state_out = BRIEFING_SUB_HIGHSCORE_RESET;
        } else {
            ui_anim_begin_in();
            g_briefing_menu_flags = 0;
            *sub_state_out = BRIEFING_SUB_MENU_INPUT;
        }
    }
    alpha = (u32)anim_val;
    F5_PTR_AT(BriefingHudLayerAlpha, g_ui_text_slots, 11)->alpha = alpha;
    F5_PTR_AT(BriefingHudLayerAlpha, g_ui_text_slots, 12)->alpha = alpha;
    F5_PTR_AT(BriefingHudLayerAlpha, g_ui_text_slots, 13)->alpha = alpha;
    F5_PTR_AT(BriefingHudLayerAlpha, g_ui_text_slots, 9)->alpha = 0xFF - alpha;
    F5_PTR_AT(BriefingHudLayerAlpha, g_ui_text_slots, 10)->alpha = 0xFF - alpha;
}

void ui_screen_briefing_highscore_input(s32 *state_out, s32 *sub_state_out) {

    f32 anim_val;
    f32 yes_scale;
    f32 no_scale;
    u8 yes_glow;
    u8 no_glow;
    s32 slot_idx;

    if (input_pressed_buttons(0) & B_BUTTON) {
        ui_sfx_select();
        *sub_state_out = BRIEFING_SUB_CONFIRM_FADE;
        return;
    }
    if (input_pressed_buttons(0) & F5_PAD_LEFT_ANY) {
        ui_sfx_back();
        g_briefing_highscore_choice = (g_briefing_highscore_choice + 1) & 1;
    } else if (input_pressed_buttons(0) & F5_PAD_RIGHT_ANY) {
        ui_sfx_back();
        g_briefing_highscore_choice = (g_briefing_highscore_choice + 1) & 1;
    }
    ui_anim_track_eval(7, &anim_val);
    switch (g_briefing_highscore_choice) {
    case BRIEFING_CONFIRM_YES:
        if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
            ui_sfx_move();
            save_highscore_reset_defaults(1);
            ui_screen_briefing_highscores_load();
            g_briefing_page = BRIEFING_PAGE_FIRST;
            g_briefing_prev_page = BRIEFING_PAGE_SECOND;
            *state_out = BRIEFING_STATE_PAGE_FADE;
            g_briefing_idle_timer = 8.0f;
            if (g_briefing_fade_t == 0.0f) {
                g_briefing_fade_t = g_ui_delta_time;
            } else if (g_briefing_fade_t > 0.5f) {
                g_briefing_fade_t = 1.0f - g_briefing_fade_t;
            }
            F5_PTR_AT(BriefingHudSpriteB, g_ui_text_slots, 9)->alpha_alt = 0;
            g_briefing_menu_flags = 0;
            anim_val = 255.0f;
            *sub_state_out = BRIEFING_SUB_CONFIRM_FADE;
        }
        yes_scale = 1.2f;
        no_scale = 1.0f;
        yes_glow = (u32)anim_val;
        no_glow = 0;
        break;
    case BRIEFING_CONFIRM_NO:
        if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
            ui_sfx_select();
            F5_PTR_AT(BriefingHudSpriteB, g_ui_text_slots, 9)->alpha_alt = 0;
            g_briefing_menu_flags = 0;
            anim_val = 255.0f;
            *sub_state_out = BRIEFING_SUB_CONFIRM_FADE;
        }
        yes_scale = 1.0f;
        no_scale = 1.2f;
        yes_glow = 0;
        no_glow = (u32)anim_val;
        break;
    }
    ui_text_layout(0xC, string_table_get(0xFA), yes_scale, -1);
    ui_text_layout(0xD, string_table_get(0xFB), no_scale, -1);
    F5_PTR_AT(BriefingHudSpriteB, g_ui_text_slots, 12)->alpha_alt = yes_glow;
    F5_PTR_AT(BriefingHudSpriteB, g_ui_text_slots, 13)->alpha_alt = no_glow;
    slot_idx = g_briefing_highscore_choice + 0xC;
    F5_PTR_AT(BriefingHudSpriteB, g_ui_text_slots, slot_idx)->y += (f32)(F5_PTR_GET(F5_PTR(BriefingFontB, g_ui_primary_font)->font_data, u8)[0x808] - 6) * 0.5f * g_briefing_items.confirm_items[slot_idx].sy * (1.2f - 1.0f);
}

const char k_str_d[4] = "%d";
const char k_str_empty[4] = " ";

void ui_screen_briefing_highscores_load(void) {

    u8 medal_counts[64];
    BriefingHighScore *record;
    u16 entry_idx;
    u16 medal_idx;
    s32 level_str_id;

    if (((BriefingEntry *)F5_PTR_GET(g_briefing_entries, void)) == NULL) {
        F5_PTR_SET(g_briefing_entries, void, (void *)(heap_alloc(sizeof(BriefingEntry) * BRIEFING_HIGHSCORE_COUNT, 0)));
    }
    record = save_highscores_get_ptr();
    for (entry_idx = 0; entry_idx < BRIEFING_HIGHSCORE_COUNT; entry_idx++) {
        u32 medals;
        u8 level;

        save_name_unpack(record->packed_name, ((BriefingEntry *)F5_PTR_GET(g_briefing_entries, void))[entry_idx].name);
        medals = record->medals;
        medal_counts[0] = medals & BRIEFING_MEDAL_MASK_5BIT;
        medal_counts[1] = (medals >> 5) & BRIEFING_MEDAL_MASK_5BIT;
        medal_counts[2] = (medals >> 10) & BRIEFING_MEDAL_MASK_5BIT;
        medal_counts[3] = (medals >> 15) & BRIEFING_MEDAL_MASK_5BIT;
        for (medal_idx = 0; medal_idx < 3; medal_idx++) {
            sprintf(((BriefingEntry *)F5_PTR_GET(g_briefing_entries, void))[entry_idx].strs[medal_idx], k_str_d, medal_counts[medal_idx]);
        }
        sprintf(((BriefingEntry *)F5_PTR_GET(g_briefing_entries, void))[entry_idx].strs[3], medal_counts[3] != 0 ? k_str_d : k_str_empty, medal_counts[3]);
        level = record->level;
        level_str_id = level - 2;
        if (level < 13) {
            level_str_id = level - 1;
        }
        ((BriefingEntry *)F5_PTR_GET(g_briefing_entries, void))[entry_idx].title = string_table_get(entry_idx + 0x100);
        ((BriefingEntry *)F5_PTR_GET(g_briefing_entries, void))[entry_idx].rank_text = string_table_get(medal_calc_rank_from_counts(medal_counts) + 0xBF);
        ((BriefingEntry *)F5_PTR_GET(g_briefing_entries, void))[entry_idx].level_text = string_table_get(level_str_id);
        record++;
    }
}

void ui_screen_briefing_rows_layout(u32 page_offset) {

    char column_buf[0x80];
    u32 row;
    u32 col;
    u16 icon_idx;
    u16 cell_pos;

    sprintf(column_buf, "%s\n%s\n%s\n%s\n%s",
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 0].pilot_name,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 1].pilot_name,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 2].pilot_name,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 3].pilot_name,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 4].pilot_name);
    ui_text_layout(0, column_buf, 1.0f, -1);

    sprintf(column_buf, "%s\n%s\n%s\n%s\n%s",
        F5_PTR_GET(((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 0].level_str, char),
        F5_PTR_GET(((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 1].level_str, char),
        F5_PTR_GET(((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 2].level_str, char),
        F5_PTR_GET(((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 3].level_str, char),
        F5_PTR_GET(((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 4].level_str, char));
    ui_text_layout(1, column_buf, 1.0f, 0);

    sprintf(column_buf, "%s\n%s\n%s\n%s\n%s",
        F5_PTR_GET(((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 0].rank_str, char),
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 1].rank_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 2].rank_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 3].rank_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 4].rank_str);
    ui_text_layout(2, column_buf, 1.0f, 0);

    sprintf(column_buf, "%s\n%s\n%s\n%s\n%s",
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 0].title_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 1].title_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 2].title_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 3].title_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 4].title_str);
    ui_text_layout(3, column_buf, 1.0f, -1);

    sprintf(column_buf, "%s\n%s\n%s\n%s\n%s",
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 0].bronze_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 1].bronze_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 2].bronze_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 3].bronze_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 4].bronze_str);
    ui_text_layout(4, column_buf, 1.0f, -1);

    sprintf(column_buf, "%s\n%s\n%s\n%s\n%s",
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 0].silver_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 1].silver_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 2].silver_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 3].silver_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 4].silver_str);
    ui_text_layout(5, column_buf, 1.0f, 4);

    sprintf(column_buf, "%s\n%s\n%s\n%s\n%s",
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 0].gold_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 1].gold_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 2].gold_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 3].gold_str,
        ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 4].gold_str);
    ui_text_layout(6, column_buf, 1.0f, 4);

    {
        u8 any_platinum = (u8)((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 0].platinum_str[0]
            | (u8)((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 1].platinum_str[0]
            | (u8)((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 2].platinum_str[0]
            | (u8)((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 3].platinum_str[0];
        if ((u8)((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 4].platinum_str[0] != ' ' || any_platinum != 0) {
            sprintf(column_buf, "%s\n%s\n%s\n%s\n%s",
                ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 0].platinum_str,
                ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 1].platinum_str,
                ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 2].platinum_str,
                ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 3].platinum_str,
                ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[page_offset + 4].platinum_str);
            ui_text_layout(7, column_buf, 1.0f, 4);
        } else {
            F5_PTR_AT(BriefingWidget, g_ui_text_slots, 7)->active = 0;
        }
    }

    cell_pos = 0;
    icon_idx = 0;
    for (row = page_offset; row < page_offset + BRIEFING_PAGE_ROW_COUNT; row++) {
        for (col = 0; col < BRIEFING_MEDAL_TIERS; col++) {
            if (col == 3 && ((BriefingRow *)F5_PTR_GET(g_briefing_entries, void))[row].platinum_str[0] == ' ') {
                cell_pos++;
                break;
            }
            ((u16 *)F5_PTR_GET(g_briefing_string_indices, void))[icon_idx] = F5_PTR_GET(g_ui_string_table_offsets, u16)[((BriefingIconTable *)g_briefing_icon_table)->string_base + col];
            ((BriefingPos *)F5_PTR_GET(g_briefing_positions, void))[icon_idx].x = (cell_pos & 3) * 0x30;
            ((BriefingPos *)F5_PTR_GET(g_briefing_positions, void))[icon_idx].y = (cell_pos >> 2) * 0x4C;
            icon_idx++;
            cell_pos++;
        }
    }

    F5_PTR(BriefingPanelData, g_ui_layer_pool)->count = icon_idx;
}

void ui_screen_briefing_text_init(void) {

    ui_text_layout(8, string_table_get(0xDF), 1.0f, -1);
    ui_screen_briefing_rows_layout(BRIEFING_PAGE_FIRST);
    ui_text_layout(9, string_table_get(0x9C), 1.0f, -1);
    F5_PTR_AT(BriefingHudLayerA, g_ui_text_slots, 9)->alpha = 0;
    ui_text_layout(0xA, string_table_get(0xE5), 1.0f, -1);
    F5_PTR_AT(BriefingHudLayerA, g_ui_text_slots, 10)->alpha = 0;
    ui_text_layout(0xB, string_table_get(0xF8), 1.0f, -1);
    ui_text_layout(0xC, string_table_get(0xFA), 1.0f, -1);
    ui_text_layout(0xD, string_table_get(0xFB), 1.0f, -1);
    F5_PTR_AT(BriefingHudLayerA, g_ui_text_slots, 11)->alpha = 0;
    F5_PTR_AT(BriefingHudLayerA, g_ui_text_slots, 12)->alpha = 0;
    F5_PTR_AT(BriefingHudLayerA, g_ui_text_slots, 13)->alpha = 0;
    ui_text_layout(0xE, string_table_get(0xE9), 1.0f, -1);
    if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
        F5_PTR_AT(BriefingHudLayerA, g_ui_text_slots, 9)->active = 0;
        F5_PTR_AT(BriefingHudLayerA, g_ui_text_slots, 10)->active = 0;
        F5_PTR_AT(BriefingHudLayerA, g_ui_text_slots, 11)->active = 0;
        F5_PTR_AT(BriefingHudLayerA, g_ui_text_slots, 12)->active = 0;
        F5_PTR_AT(BriefingHudLayerA, g_ui_text_slots, 13)->active = 0;
        F5_PTR_AT(BriefingHudLayerA, g_ui_text_slots, 14)->active = 0;
    }
}

void ui_screen_briefing_layer_init(void) {

    ui_layer_place(0, 0, 0, 0, 9, 3, 0x02400000, NULL);
    color_rgb_bytes_store(0x39, 0x31, 0x31);
    ui_layer_place(1, 1, 1, 0xFF, 1, 1, 0x02400003, NULL);
    F5_PTR(BriefingHudLayerB, g_ui_layer_pool)[1].r = 0;
    F5_PTR(BriefingHudLayerB, g_ui_layer_pool)[1].g = 0;
    F5_PTR(BriefingHudLayerB, g_ui_layer_pool)[1].b = 0;
    F5_PTR(BriefingHudLayerB, g_ui_layer_pool)[1].a = 0xFF;
    ui_layer_place(2, 2, 2, 0x28, 1, 7, 0x02400000, NULL);
    ui_layer_place(3, 2, 3, 0x28, 1, 7, 0x02402000, NULL);
    ui_layer_place(4, 3, 4, 0x28, 4, 1, 0x02402000, NULL);
    ui_layer_place(5, 3, 5, 0x28, 4, 1, 0x02404000, NULL);
    F5_PTR_SET(g_briefing_positions, void, (void *)(heap_alloc(0x50, 0)));
    F5_PTR_SET(g_briefing_string_indices, void, (void *)(heap_alloc(0x28, 0)));
    ui_layer_place(6, 4, 6, 0xA, 1, 1, 0x02401013, ((void *)F5_PTR_GET(g_briefing_positions, void)));
    F5_PTR_SET(F5_PTR(BriefingHudLayerB, g_ui_layer_pool)[6].txt, u16, ((u16 *)F5_PTR_GET(g_briefing_string_indices, void)));
    F5_PTR(BriefingHudLayerB, g_ui_layer_pool)[6].r = 0xFF;
    F5_PTR(BriefingHudLayerB, g_ui_layer_pool)[6].g = 0xFF;
    F5_PTR(BriefingHudLayerB, g_ui_layer_pool)[6].b = 0xFF;
    F5_PTR(BriefingHudLayerB, g_ui_layer_pool)[6].a = 0;
    ui_layer_place(7, 5, 7, 0xA, 1, 1, 0x02401013, &g_briefing_layer_cfg);
    F5_PTR(BriefingHudLayerB, g_ui_layer_pool)[7].r = 0xFF;
    F5_PTR(BriefingHudLayerB, g_ui_layer_pool)[7].g = 0xFF;
    F5_PTR(BriefingHudLayerB, g_ui_layer_pool)[7].b = 0xFF;
    F5_PTR(BriefingHudLayerB, g_ui_layer_pool)[7].a = 0;
    if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
        F5_PTR(BriefingHudLayerB, g_ui_layer_pool)[7].w = 0;
    }
}

void ui_screen_briefing_fade_out(s32 *state_out, s32 *sub_state_out) {

    f32 fade_start;

    ui_anim_begin_out();
    if (g_briefing_fade_t == 0.0f) {
        fade_start = g_ui_delta_time;
        goto set_fade;
    }
    if (g_briefing_fade_t > 0.5f) {
        fade_start = 1.0f - g_briefing_fade_t;
set_fade:
        g_briefing_fade_t = fade_start;
    }
    *state_out = BRIEFING_STATE_ALPHA_TRANS;
    *sub_state_out = BRIEFING_SUB_HIDDEN;
    g_briefing_idle_timer = 8.0f;
}

void ui_screen_briefing_alpha_update(f32 alpha_val) {

    F5_PTR_AT(BriefingHudSpriteC, g_ui_text_slots, 14)->alpha = (u32)alpha_val;
    F5_PTR_AT(BriefingHudSpriteC, g_ui_text_slots, 9)->alpha = (u32)alpha_val;
    F5_PTR_AT(BriefingHudSpriteC, g_ui_text_slots, 10)->alpha = (u32)alpha_val;
    F5_PTR(BriefingHudLayerC, g_ui_layer_pool)[7].alpha = (u32)alpha_val;
}

void ui_screen_briefing_alpha_fill(f32 alpha_norm) {

    s32 alpha_i;
    u8 alpha;
    u32 slot_idx;

    alpha_i = (s32)(alpha_norm * 255.0f);
    alpha = (alpha_i < 0xFF) ? ((alpha_i < 0) ? 0 : alpha_i) : 0xFF;
    for (slot_idx = 0; slot_idx < 8; slot_idx++) {
        F5_PTR_AT(BriefingHudLayerD, g_ui_text_slots, slot_idx)->alpha = alpha;
    }
    F5_PTR(BriefingHudObjD, g_ui_layer_pool)->alpha = alpha;
}
