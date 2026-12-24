/* Merged Pure-C TU: overlay/ui/ui_screen_options (18 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "n64_pad.h"
#include "f5_shared_types.h"

#define OPT_FLAG_BIT_MASK      0x1F
#define OPT_U8_MASK            0xFF
#define OPT_VOL_MAX            0x7F
#define OPT_SLIDER_LAYER_FLAGS 3

typedef enum OptionsScreenState {
    OPT_STATE_FRAME_SLIDE  = 0,
    OPT_STATE_INPUT        = 1,
    OPT_STATE_PANEL_SLIDE  = 2,
    OPT_STATE_ITEMS_SLIDE  = 3,
    OPT_STATE_SUBMENU_FADE = 4,
    OPT_STATE_RESET_IN     = 5,
    OPT_STATE_RESET_OUT    = 6,
    OPT_STATE_RESET_INPUT  = 7,
    OPT_STATE_VOL_FADE_IN  = 8,
    OPT_STATE_VOL_FADE_OUT = 9,
    OPT_STATE_VOL_INPUT    = 10
} OptionsScreenState;

typedef enum OptionsMainSelection {
    OPT_SEL_HIGHSCORES = 0,
    OPT_SEL_PASSCODES  = 1,
    OPT_SEL_CONTROLLER = 4,
    OPT_SEL_JUKEBOX    = 5
} OptionsMainSelection;

typedef enum OptionsSubmenuMode {
    OPT_MODE_ROOT  = 0,
    OPT_MODE_GAME  = 1,
    OPT_MODE_AUDIO = 2
} OptionsSubmenuMode;

typedef enum OptionsResetChoice {
    OPT_RESET_YES = 0,
    OPT_RESET_NO  = 1
} OptionsResetChoice;

typedef struct {
    u8 pad_00[0x14];
    f32 pos_x;
    f32 pos_y;
    u8 pad_1C[0x3C - 0x1C];
} OptionsHudLayer;
typedef struct {
    u8 pad_00[0x18];
    f32 y;
    u8 pad_1C[0x2B - 0x1C];
    u8 alpha;
    u8 pad_2C[0x3C - 0x2C];
} OptionsHudSprite;
typedef struct {
    s32 head;
    s32 aux_head;
    s32 text_head;
    s32 layer_head;
} OptionsCanvasCtx;
typedef struct {
    u8 pad_00[0x18];
    f32 y;
    u8 pad_1C[0x18];
    u8 alpha; /* 0x34 */
} OptionsWidget;
typedef struct {
    u8 pad_00[0x808];
    u8 line_height;
    u8 line_pad;
} OptionsFontData;
typedef struct {
    u8 pad_00[0x24];
    F5_PTR_CELL(OptionsFontData) font;
} OptionsFontWrap;
typedef struct {
    u8 pad_00[0x08];
    f32 base_y;
    u8 pad_0C[0x04];
    f32 scale_y; /* 0x10 */
    u8 pad_14[0x11];
    s8 line_pad; /* 0x25 */
    u8 pad_26[0x02];
} OptionsStyle;
typedef struct {
    u8 pad_00[0x540];
    f32 scroll_y;
} OptionsPanel;
typedef struct BfLayerRec {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
    /* 0x08 */ u8 pad_08[0x20];
    /* 0x28 */ F5ColorRGBA color;
    /* 0x2C */ u8 pad_2c[0x8];
    /* 0x34 */ u8 alpha;
    /* 0x35 */ u8 pad_35[0x7];
} BfLayerRec;
typedef struct OptionsLayerRecA {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 pos_y;
    /* 0x1C */ u8 pad_1c[0xC];
    /* 0x28 */ F5ColorRGBA color;
    /* 0x2C */ u8 pad_2c[0x10];
} OptionsLayerRecA;
typedef struct OptionsLayerRecB {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ F5ColorRGBA color;
    /* 0x2C */ u8 pad_2c[0x10];
} OptionsLayerRecB;
typedef struct OptionsLayerRecC {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 pos_y;
    /* 0x1C */ u8 pad_1c[0x18];
    /* 0x34 */ u8 alpha;
    /* 0x35 */ u8 pad_35[0x7];
} OptionsLayerRecC;
typedef struct OptionsFontMetrics {
    /* 0x000 */ u8 pad_00[0x808];
    /* 0x808 */ u8 line_height;
} OptionsFontMetrics;
typedef struct OptionsFont {
    /* 0x00 */ u8 pad_00[0x24];
               F5_PTR_CELL(OptionsFontMetrics) font_data;
} OptionsFont;
typedef struct OptionsAnimEntry {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 anim_scale;
    /* 0x14 */ u8 pad_14[0x14];
} OptionsAnimEntry;
typedef struct {
    u8 pad_00[0x4];
    s16 flags;
    u8 pad_06[0x22];
    u8 rgba[4];
    u8 pad_2C[0x10];
} OptionsItem;
typedef struct OptionsLayerRecD {
    u8 pad_00[0x4];
    s16 w;
    s16 h;
    F5_PTR_CELL(u16) tile_table;
    u8 pad_0c[0x4];
    u32 flags;
    f32 pos_x;
    f32 pos_y;
    u8 pad_1c[0x4];
    f32 scale_x;
    f32 scale_y;
    F5ColorRGBA color;
    u8 pad_2c[0x10];
} OptionsLayerRecD;
typedef struct OptionsGameState {
    /* 0x00 */ u8 pad_00[0x04];
    /* 0x04 */ union {
        u32 w;
        u32 flags[1];
    } opt_flags;
    /* 0x08 */ u32 opt_flags2;
    /* 0x0C */ u8 music_vol;
    /* 0x0D */ u8 sfx_vol;
    /* 0x0E */ u8 voice_vol;
    /* 0x0F */ u8 pad_0f;
} OptionsGameState;
typedef struct BfBarPair {
    OptionsLayerRecD rec[2];
    u8 active_flag;
    u8 pad_79;
    u16 tile_id;
} BfBarPair;
typedef struct OptionsLayerRecE {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
               F5_PTR_CELL(void) tile_table;
    /* 0x0C */ u8 pad_0c[0x4];
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 pos_x;
    /* 0x18 */ f32 pos_y;
    /* 0x1C */ u8 pad_1c[0x4];
    /* 0x20 */ f32 scale_x;
    /* 0x24 */ f32 scale_y;
    /* 0x28 */ F5ColorRGBA color;
    /* 0x2C */ u8 pad_2c[0x10];
} OptionsLayerRecE;

extern u8 g_options_volumes[];
extern u8 g_options_screen_cfg_a[];
extern u8 g_options_screen_cfg_c[];
extern u8 g_options_screen_cfg_d[];
extern OptionsCanvasCtx g_ui_canvas_ctx;
extern F5_PTR_CELL(void) g_ui_fade_handle;
extern f32 g_ui_delta_time;
extern s32 g_ui_initialized;
extern s32 g_options_exit_requested;
extern s32 g_options_return_code;
extern s32 g_options_fade_done;
extern f32 g_options_fade_t;
extern s32 g_options_stream_handle;
extern OptionsStyle g_options_styles[];
extern F5_PTR_CELL(OptionsFontWrap) g_ui_fonts[];
extern s32 g_options_extended_mode;
extern u8 g_options_last_sfx_volume;
extern u8 g_options_last_voice_volume;
extern const char k_str_s_s[];
extern s32 g_options_text_buf;
extern s32 g_options_fade_flags;
extern s32 g_options_reset_choice;
extern F5_PTR_CELL(OptionsFont) g_ui_primary_font;
extern u16 g_options_sfx_ids[];
extern u16 g_options_voice_ids[];
extern s32 g_options_layer_cfg_a;
extern s32 g_options_layer_cfg_b;
extern s32 g_game_state_flags;
extern const char k_str_ss[];
extern u16 g_ui_slider_tex;
extern F5ColorRGBA g_options_color_a;
extern F5ColorRGBA g_options_color_b;
extern u8 g_speech_volume;

extern void heap_free(void *);
extern void pad_records_pump(void);
extern void ring_cursor_zeroer(void);
extern void present_barrier_and_frame_record_drain(void);
extern void dc0_retry_wait(void);
extern s32 sndStreamCheck(s32);
extern s32 ui_layer_list_build_active_chain(void *, s32);
extern f32 frame_timer_step_dt(void);
extern void pad_button_states_update(void);
extern s32 ui_screen_briefing_run(s32);
extern s32 ui_screen_stats_run(void);
extern s32 ui_screen_controller_run(void);
extern void ui_screen_begin(s32, s32, s32, s32, s32, s32, void *, void *, void *, void *);
extern void ui_anim_begin_in(void);
extern void ui_screen_end(void);
extern void ui_idle_timer_tick(f32 *);
extern s32 ui_text_slots_build_list(void);
extern void ui_jukebox_run(s32);
extern void save_options_commit(void);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(s32);
extern void dl_segment_begin(void *);
extern s32 sprintf(char *, const char *, ...);
extern s32 input_pressed_buttons(s32);
extern void ui_sfx_select(void);
extern void ui_sfx_move(void);
extern void ui_sfx_back(void);
extern void ui_anim_begin_out(void);
extern void game_options_reset_defaults(void);
extern void audio_options_reset_defaults(void);
extern s32 sndFXStartEx(u16, s32, s32, s32);
extern s32 sndStreamAlloc(u16, s32, s32, s32, s32, s32, s32, s32);
extern s32 pad_read_buttons(s32);
extern s32 fx_rand_int(void);
extern void color_rgb_bytes_store(u8, u8, u8);
extern void ui_layer_place(s32, s32, s32, s32, s32, s32, s32, void *);
extern void ui_layer_list_insert_sorted();
extern void *heap_alloc(s32, s32);
extern void mem_zero_dcache(void *, s32);
extern void ui_layer_list_set_visible(void *, OptionsLayerRecE *, s32);
extern s32 sndMasterVolume();
extern s32 sndOutputMode();
void ui_screen_options_input(s32 *state_out);
void ui_screen_options_toggle(s32 *state_out);
void *ui_screen_options_item_text(u32 item_idx);
void ui_screen_options_fade_update(s32 *state_out);
void ui_screen_options_fade_in(s32 *state_out);
void ui_screen_options_fade_out(s32 *state_out);
void ui_screen_options_reset_input(s32 *state_out);
void ui_screen_options_text_init(void);
void ui_screen_options_volume_input(s32 *state_out);
void ui_screen_options_layer_init(void);
void ui_screen_options_mode_init(void);
void ui_screen_options_text_update(void);
void ui_screen_options_slider_create(void *layer_list, u8 priority);
BfBarPair *ui_screen_options_slider_alloc(s16 x, s16 y);
void ui_screen_options_slider_update(void *layer_list, f32 fade_t, f32 pos_y, u8 volume);
s32 audio_voice_volume_scale(u8 scale);
void ui_screen_options_audio_apply(void);

const char k_options_ov_wp[12] = "ov/ov_wp";

const char k_options_backdrop_fs05[16] = "backdrop/fs05";

const char k_options_backdrop_fs06[16] = "backdrop/fs06";

const char k_options_backdrop_ms_c01[16] = "backdrop/msC01";

const char k_options_backdrop_ms_c14[16] = "backdrop/msC14";

const char k_options_backdrop_ms_c18[16] = "backdrop/msC18";

const char k_options_backdrop_ms_c19[16] = "backdrop/msC19";

const char k_options_backdrop_ms_c15[16] = "backdrop/msC15";

const char k_options_backdrop_button_a[20] = "backdrop/buttonA";

const char k_options_backdrop_button_b[20] = "backdrop/buttonB";

const char k_options_backdrop_bg_c[16] = "backdrop/bgC";

typedef union OptionsScreenCfgB {
    u8 raw[1];
    OptionsAnimEntry entries[1];
} OptionsScreenCfgB;

extern OptionsScreenCfgB g_options_screen_cfg_b;

extern F5Ptr32 g_ui_text_slots;
extern u32 g_options_selection;
extern s32 ui_anim_track_eval(s32, void *);
extern F5Ptr32 g_ui_layer_pool;
extern u32 g_options_mode;
extern F5_PTR_CELL(BfBarPair) g_options_slider;
extern void ui_text_layout(s32, void *, f32, s32);
extern u32 g_options_item_count;
extern u8 g_game_ctx[];
extern void *string_table_get(s32);

static __inline__ void options_update_fade(void) {

    u8 *vols = g_options_volumes;
    u8 vol_idx = g_options_selection;
    f32 pos_y;
    ui_screen_options_slider_update(F5_PTR_GET(g_ui_fade_handle, void), g_options_fade_t, (f32)(g_options_selection * 36U) + -88.0f, vols[vol_idx]);
    F5_PTR_AT(OptionsHudSprite, g_ui_text_slots, 2)->alpha = (u32)((1.0f - g_options_fade_t) * 255.0f);
    F5_PTR_AT(OptionsHudSprite, g_ui_text_slots, 3)->alpha = (u32)(g_options_fade_t * 255.0f);
    F5_PTR_AT(OptionsHudSprite, g_ui_text_slots, 4)->alpha = (u32)(g_options_fade_t * 255.0f);
    pos_y = (f32)(vol_idx * 36) + -73.0f;
    F5_PTR_AT(OptionsHudSprite, g_ui_text_slots, 3)->y = pos_y;
    F5_PTR_AT(OptionsHudSprite, g_ui_text_slots, 4)->y = pos_y;
}

s32 ui_screen_options_run(void) {

    u32 state;
    f32 idle_timer;
    s32 done;

loop_top:
    {
        done = 0;
        ui_screen_options_mode_init();
        ui_screen_begin(1, 0x33, 0x18, 0xA, 0xE, 0x15, g_options_screen_cfg_a, g_options_screen_cfg_b.raw, g_options_screen_cfg_c, g_options_screen_cfg_d);
        ui_screen_options_text_init();
        ui_screen_options_layer_init();
        ui_screen_options_slider_create(F5_PTR_GET(g_ui_fade_handle, void), 0xF);
        ui_anim_begin_in();
        g_options_mode = OPT_MODE_ROOT;
        state = OPT_STATE_FRAME_SLIDE;
        g_options_selection = 0;
        g_options_stream_handle = -1;
        g_options_fade_done = 0;
        g_options_exit_requested = 0;
        idle_timer = 1e9f;
        while (1) {
            g_ui_delta_time = frame_timer_step_dt();
            pad_records_pump();
            pad_button_states_update();
            if (g_options_stream_handle != -1) {
                if (sndStreamCheck(g_options_stream_handle) == 0) {
                    g_options_stream_handle = -1;
                }
            }
            switch (state) {
            case OPT_STATE_FRAME_SLIDE:
                if (ui_anim_track_eval(0, &F5_PTR(OptionsHudLayer, g_ui_layer_pool)[1].pos_x) != 0) {
                    if (g_ui_initialized != 0) {
                        state = OPT_STATE_PANEL_SLIDE;
                    } else {
                        done = 1;
                    }
                }
                break;
            case OPT_STATE_PANEL_SLIDE:
                ui_anim_track_eval(5, &F5_PTR(OptionsHudLayer, g_ui_layer_pool)[7].pos_x);
                F5_PTR(OptionsHudLayer, g_ui_layer_pool)[8].pos_x = F5_PTR(OptionsHudLayer, g_ui_layer_pool)[7].pos_x;
                ui_anim_track_eval(1, &F5_PTR(OptionsHudLayer, g_ui_layer_pool)[3].pos_x);
                ui_anim_track_eval(2, &F5_PTR(OptionsHudLayer, g_ui_layer_pool)[4].pos_x);
                ui_anim_track_eval(3, &F5_PTR(OptionsHudLayer, g_ui_layer_pool)[5].pos_x);
                if (ui_anim_track_eval(4, &F5_PTR(OptionsHudLayer, g_ui_layer_pool)[6].pos_x) != 0) {
                    state = OPT_STATE_ITEMS_SLIDE;
                    idle_timer = 0.1f;
                }
                break;
            case OPT_STATE_ITEMS_SLIDE:
                ui_anim_track_eval(6, &F5_PTR(OptionsHudLayer, g_ui_layer_pool)[9].pos_y);
                ui_anim_track_eval(7, &F5_PTR(OptionsHudLayer, g_ui_layer_pool)[10].pos_y);
                ui_anim_track_eval(8, &F5_PTR(OptionsHudLayer, g_ui_layer_pool)[11].pos_y);
                F5_PTR(OptionsHudLayer, g_ui_layer_pool)[12].pos_y = F5_PTR(OptionsHudLayer, g_ui_layer_pool)[9].pos_y;
                F5_PTR(OptionsHudLayer, g_ui_layer_pool)[13].pos_y = F5_PTR(OptionsHudLayer, g_ui_layer_pool)[10].pos_y;
                F5_PTR(OptionsHudLayer, g_ui_layer_pool)[14].pos_y = F5_PTR(OptionsHudLayer, g_ui_layer_pool)[11].pos_y;
                ui_anim_track_eval(9, &F5_PTR(OptionsHudLayer, g_ui_layer_pool)[15].pos_y);
                ui_anim_track_eval(0xA, &F5_PTR(OptionsHudLayer, g_ui_layer_pool)[16].pos_y);
                ui_anim_track_eval(0xB, &F5_PTR(OptionsHudLayer, g_ui_layer_pool)[17].pos_y);
                ui_anim_track_eval(0xC, &F5_PTR(OptionsHudLayer, g_ui_layer_pool)[18].pos_y);
                ui_anim_track_eval(0xD, &F5_PTR(OptionsHudLayer, g_ui_layer_pool)[19].pos_y);
                ui_anim_track_eval(0xE, &F5_PTR(OptionsHudLayer, g_ui_layer_pool)[20].pos_y);
                if (ui_anim_track_eval(0xF, &F5_PTR(OptionsHudLayer, g_ui_layer_pool)[21].pos_y) != 0) {
                    state = OPT_STATE_INPUT;
                }
                break;
            case OPT_STATE_SUBMENU_FADE:
                ui_screen_options_fade_update(&state);
                break;
            case OPT_STATE_RESET_IN:
                ui_screen_options_fade_in(&state);
                break;
            case OPT_STATE_RESET_OUT:
                ui_screen_options_fade_out(&state);
                break;
            case OPT_STATE_RESET_INPUT:
                ui_screen_options_reset_input(&state);
                break;
            case OPT_STATE_VOL_FADE_IN:
                g_options_fade_t += g_ui_delta_time * 3.0f;
                if (g_options_fade_t > 1.0f) {
                    g_options_fade_t = 1.0f;
                    state = OPT_STATE_VOL_INPUT;
                }
update_fade:
                options_update_fade();
                break;
            case OPT_STATE_VOL_FADE_OUT:
                g_options_fade_t -= g_ui_delta_time * 3.0f;
                if (g_options_fade_t < 0.0f) {
                    g_options_fade_t = 0.0f;
                    state = OPT_STATE_INPUT;
                }
                goto update_fade;
            case OPT_STATE_VOL_INPUT:
                ui_screen_options_volume_input(&state);
                break;
            case OPT_STATE_INPUT:
                ui_screen_options_input(&state);
                break;
            }
            ui_idle_timer_tick(&idle_timer);
            if (done != 0) {
                break;
            }
            dc0_retry_wait();
            g_ui_canvas_ctx.layer_head = ui_layer_list_build_active_chain(F5_PTR_GET(g_ui_fade_handle, void), -1);
            g_ui_canvas_ctx.text_head = ui_text_slots_build_list();
            g_ui_canvas_ctx.head = 0;
            ring_cursor_zeroer();
            dl_segment_begin(&g_ui_canvas_ctx);
            dl_frame_seal();
            frame_post_seal_gc(INVALID_IDX_U8);
        }
        save_options_commit();
        present_barrier_and_frame_record_drain();
        heap_free(F5_PTR_GET(g_options_slider, BfBarPair));
        if (g_options_exit_requested != 0) {
            goto ret_block;
        }
        switch (g_options_selection) {
        case OPT_SEL_HIGHSCORES:
            g_options_return_code = ui_screen_briefing_run(0);
            break;
        case OPT_SEL_PASSCODES:
            g_options_return_code = ui_screen_stats_run();
            break;
        case OPT_SEL_JUKEBOX:
            ui_screen_end();
            ui_jukebox_run(2);
            break;
        case OPT_SEL_CONTROLLER:
            g_options_return_code = ui_screen_controller_run();
            break;
        }
    }
    if (g_options_return_code == 0) {
        goto loop_top;
    }
ret_block:
    return g_options_return_code;
}

void ui_screen_options_input(s32 *state_out) {

    char unselected_text[0xC0];
    char selected_text[0x40];
    f32 alpha;
    u32 i;
    OptionsStyle *primary_style;
    OptionsStyle *selected_style;

    ui_anim_track_eval(0x14, &alpha);
    F5_PTR_AT(OptionsWidget, g_ui_text_slots, 2)->alpha = (u8)(u32)alpha;

    if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
        ui_sfx_move();
        if (g_options_mode != OPT_MODE_ROOT) {
            if (g_options_selection != 5) {
                ui_screen_options_toggle(state_out);
                return;
            }
            goto back_to_main;
        }
        if (g_options_selection == 2 || g_options_selection == 3) {
            ui_anim_begin_in();
            g_options_item_count = 6;
            g_options_mode = (g_options_selection == 2) ? OPT_MODE_GAME : OPT_MODE_AUDIO;
            *state_out = OPT_STATE_SUBMENU_FADE;
            return;
        }
        if (g_options_selection == (u32)((g_options_extended_mode != 0) ? 6 : 5)) {
            goto exit_menu;
        }
        ui_anim_begin_out();
        *state_out = OPT_STATE_FRAME_SLIDE;
    } else if (input_pressed_buttons(0) & B_BUTTON) {
        ui_sfx_select();
        if (g_options_mode != OPT_MODE_ROOT) {
        back_to_main:
            ui_anim_begin_in();
            g_options_item_count = (g_options_extended_mode != 0) ? 7 : 6;
            g_options_mode = OPT_MODE_ROOT;
            *state_out = OPT_STATE_SUBMENU_FADE;
            return;
        }
    exit_menu:
        ui_anim_begin_out();
        g_options_return_code = 0;
        g_options_exit_requested = 1;
        *state_out = OPT_STATE_FRAME_SLIDE;
    } else {
        if (input_pressed_buttons(0) & F5_PAD_UP_ANY) {
            ui_sfx_back();
            g_options_selection = (g_options_selection + g_options_item_count - 1) % g_options_item_count;
        } else if (input_pressed_buttons(0) & F5_PAD_DOWN_ANY) {
            ui_sfx_back();
            g_options_selection = (g_options_selection + 1) % g_options_item_count;
        }
    }

    unselected_text[0] = '\0';
    for (i = 0; i < g_options_item_count; i++) {
        if (i == g_options_selection) {
            sprintf(unselected_text, "%s\n", unselected_text);
            sprintf(selected_text, "%s", ui_screen_options_item_text(i));
        } else {
            sprintf(unselected_text, "%s%s\n", unselected_text, ui_screen_options_item_text(i));
        }
    }

    ui_text_layout(1, unselected_text, 1.0f, -1);
    ui_text_layout(2, selected_text, 1.0f, -1);
    F5_PTR_AT(OptionsWidget, g_ui_text_slots, 2)->alpha = (u8)(u32)alpha;
    primary_style = &g_options_styles[0];
    selected_style = &g_options_styles[1];
    F5_PTR_AT(OptionsWidget, g_ui_text_slots, 2)->y = primary_style->base_y
        + (f32)(primary_style->line_pad + F5_PTR_GET(F5_PTR_GET(g_ui_fonts[1], OptionsFontWrap)->font, OptionsFontData)->line_pad) * primary_style->scale_y * (f32)g_options_selection
        + (f32)(F5_PTR_GET(F5_PTR_GET(g_ui_fonts[1], OptionsFontWrap)->font, OptionsFontData)->line_height - 6) * 0.5f * (selected_style->scale_y - primary_style->scale_y);
    F5_PTR(OptionsPanel, g_ui_layer_pool)->scroll_y = (f32)(g_options_selection * 0x24) + -98.0f;
}

const char k_str_s_s[8] = "%s %s";

void ui_screen_options_toggle(s32 *state_out) {

    switch (g_options_mode) {
    case OPT_MODE_GAME:
        if (g_options_selection < 4U) {
            ((OptionsGameState *)g_game_ctx)->opt_flags.flags[(g_options_selection + 1) >> 5] ^= (1 << ((g_options_selection + 1) & OPT_FLAG_BIT_MASK));
        } else {
            ui_anim_begin_in();
            g_options_fade_done = 1;
            *state_out = OPT_STATE_SUBMENU_FADE;
        }
        break;
    case OPT_MODE_AUDIO:
        if (g_options_selection < 3U) {
            g_options_fade_t = 0.0f;
            g_options_last_sfx_volume = ((OptionsGameState *)g_game_ctx)->sfx_vol;
            g_options_last_voice_volume = ((OptionsGameState *)g_game_ctx)->voice_vol;
            *state_out = OPT_STATE_VOL_FADE_IN;
        } else if (g_options_selection < 4U) {
            ((OptionsGameState *)g_game_ctx)->opt_flags.w ^= GAME_OPT_MONO_AUDIO;
        } else {
            ui_anim_begin_in();
            g_options_fade_done = 1;
            *state_out = OPT_STATE_SUBMENU_FADE;
        }
        break;
    }
}

void *ui_screen_options_item_text(u32 item_idx) {

    char *label_str;
    u32 mode;
    s32 str_id;
    s32 toggle_str_id;

    mode = g_options_mode;
    switch (mode) {
    case OPT_MODE_ROOT:
        str_id = item_idx + 0xDF;
        if (g_options_extended_mode == 0) {
            if (item_idx == 5) {
                item_idx = 6;
            }
            str_id = item_idx + 0xDF;
        }
    ret_str:
        return string_table_get(str_id);
    case OPT_MODE_GAME:
        if (item_idx < 4U) {
            label_str = string_table_get(item_idx + 0x98);
            toggle_str_id = 0xFE;
            if (((OptionsGameState *)g_game_ctx)->opt_flags.flags[(item_idx + 1) >> 5] & (mode << ((item_idx + 1) & OPT_FLAG_BIT_MASK))) {
                toggle_str_id = 0xFD;
            }
            sprintf(&g_options_text_buf, k_str_s_s, label_str, string_table_get(toggle_str_id));
            break;
        }
        str_id = item_idx + 0x98;
        goto ret_str;
    case OPT_MODE_AUDIO:
        str_id = item_idx + 0x9E;
        if (item_idx == 3) {
            str_id = 0xA5;
            if (!(((OptionsGameState *)g_game_ctx)->opt_flags.w & GAME_OPT_MONO_AUDIO)) {
                str_id = 0xA4;
            }
        }
        goto ret_str;
    }
    return &g_options_text_buf;
}

void ui_screen_options_fade_update(s32 *state_out) {

    f32 other_alpha;
    f32 selected_alpha;
    u32 i;

    ui_anim_track_eval(0x10, &other_alpha);
    if (ui_anim_track_eval(0x11, &selected_alpha) != 0) {
        if (g_options_fade_done != 0) {
            ui_text_layout(6, string_table_get(0xFA), 1.0f, -1);
            ui_text_layout(7, string_table_get(0xFB), 1.0f, -1);
            F5_PTR_AT(BfLayerRec, g_ui_text_slots, 6)->color.a = 0;
            F5_PTR_AT(BfLayerRec, g_ui_text_slots, 7)->color.a = 0;
            g_options_fade_flags = 0;
            g_options_reset_choice = OPT_RESET_NO;
            *state_out = OPT_STATE_RESET_OUT;
        } else {
            ui_screen_options_text_update();
            *state_out = OPT_STATE_RESET_IN;
        }
        if (g_options_mode == OPT_MODE_ROOT) {
            F5_PTR(BfLayerRec, g_ui_layer_pool)[21].w = (g_options_extended_mode != 0);
        } else {
            F5_PTR(BfLayerRec, g_ui_layer_pool)[21].w = 0;
        }
    }
    if (g_options_fade_done == 0) {
        F5_PTR_AT(BfLayerRec, g_ui_text_slots, 0)->color.a = (u32)selected_alpha;
    }
    F5_PTR_AT(BfLayerRec, g_ui_text_slots, 1)->color.a = (u32)other_alpha;
    F5_PTR_AT(BfLayerRec, g_ui_text_slots, 2)->color.a = (u32)selected_alpha;
    for (i = 0; i < 7U; i++) {
        F5_PTR(BfLayerRec, g_ui_layer_pool)[i + 15].color.a = (u32)((i == g_options_selection) ? selected_alpha : other_alpha);
    }
    F5_PTR(BfLayerRec, g_ui_layer_pool)[22].color.a = (u32)selected_alpha;
    F5_PTR_AT(BfLayerRec, g_ui_text_slots, 2)->alpha = 0xFF;
}

void ui_screen_options_fade_in(s32 *state_out) {

    f32 fade_alpha;
    u32 i;

    g_options_selection = 0;
    F5_PTR(OptionsLayerRecA, g_ui_layer_pool)[22].pos_y = -300.0f;
    F5_PTR(OptionsLayerRecA, g_ui_layer_pool)[22].color.a = 0xFF;
    for (i = 0; i < 7U; i++) {
        F5_PTR(OptionsLayerRecA, g_ui_layer_pool)[i + 15].color.a = 0xFF;
        ui_anim_track_eval(i + 9, &F5_PTR(OptionsLayerRecA, g_ui_layer_pool)[i + 15].pos_y);
    }
    if (ui_anim_track_eval(0x12, &fade_alpha) != 0) {
        *state_out = OPT_STATE_INPUT;
    }
    if (g_options_fade_done == 0) {
        F5_PTR_AT(OptionsLayerRecA, g_ui_text_slots, 0)->color.a = (u32)fade_alpha;
    }
    F5_PTR_AT(OptionsLayerRecA, g_ui_text_slots, 1)->color.a = (u32)fade_alpha;
    if (*state_out == OPT_STATE_INPUT) {
        g_options_fade_done = 0;
    }
}

void ui_screen_options_fade_out(s32 *state_out) {

    f32 fade_alpha;

    if (ui_anim_track_eval(0x13, &fade_alpha) != 0) {
        if (g_ui_initialized != 0) {
            ui_anim_begin_out();
            *state_out = OPT_STATE_RESET_INPUT;
        } else {
            ui_anim_begin_in();
            ui_screen_options_text_update();
            F5_PTR_AT(OptionsLayerRecB, g_ui_text_slots, 1)->color.a = 0;
            g_options_fade_flags = 0;
            *state_out = OPT_STATE_RESET_IN;
        }
    }
    F5_PTR_AT(OptionsLayerRecB, g_ui_text_slots, 5)->color.a = (u32)fade_alpha;
    F5_PTR_AT(OptionsLayerRecB, g_ui_text_slots, 6)->color.a = (u32)fade_alpha;
    F5_PTR_AT(OptionsLayerRecB, g_ui_text_slots, 7)->color.a = (u32)fade_alpha;
}

void ui_screen_options_reset_input(s32 *state_out) {

    f32 pulse_alpha;
    f32 yes_scale;
    f32 no_scale;
    u8 yes_alpha;
    u8 no_alpha;
    s32 slot_idx;
    s32 choice;

    if (input_pressed_buttons(0) & B_BUTTON) {
        ui_sfx_select();
        *state_out = OPT_STATE_RESET_OUT;
        return;
    }
    if (input_pressed_buttons(0) & F5_PAD_LEFT_ANY) {
        ui_sfx_back();
        g_options_reset_choice = (g_options_reset_choice + 1) & 1;
    } else if (input_pressed_buttons(0) & F5_PAD_RIGHT_ANY) {
        ui_sfx_back();
        g_options_reset_choice = (g_options_reset_choice + 1) & 1;
    }
    ui_anim_track_eval(0x14, &pulse_alpha);
    choice = g_options_reset_choice;
    switch (choice) {
    case OPT_RESET_YES:
        if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
            ui_sfx_move();
            if (g_options_mode == OPT_MODE_GAME) {
                game_options_reset_defaults();
            } else {
                audio_options_reset_defaults();
            }
            save_options_commit();
            *state_out = OPT_STATE_RESET_OUT;
            pulse_alpha = 255.0f;
        }
        yes_scale = 1.2f;
        no_scale = 1.0f;
        yes_alpha = (u32)pulse_alpha;
        no_alpha = 0;
        break;
    case OPT_RESET_NO:
        if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
            ui_sfx_select();
            *state_out = OPT_STATE_RESET_OUT;
            pulse_alpha = 255.0f;
        }
        yes_scale = 1.0f;
        no_scale = 1.2f;
        yes_alpha = 0;
        no_alpha = (u32)pulse_alpha;
        break;
    }
    ui_text_layout(6, string_table_get(0xFA), yes_scale, -1);
    ui_text_layout(7, string_table_get(0xFB), no_scale, -1);
    slot_idx = choice + 6;
    F5_PTR_AT(OptionsLayerRecC, g_ui_text_slots, 6)->alpha = yes_alpha;
    F5_PTR_AT(OptionsLayerRecC, g_ui_text_slots, 7)->alpha = no_alpha;
    F5_PTR_AT(OptionsLayerRecC, g_ui_text_slots, slot_idx)->pos_y += (f32)(F5_PTR_GET(F5_PTR_GET(g_ui_primary_font, OptionsFont)->font_data, OptionsFontMetrics)->line_height - 6) * 0.5f * g_options_screen_cfg_b.entries[slot_idx].anim_scale * 0.20000005f;
}

void ui_screen_options_text_init(void) {

    g_options_mode = OPT_MODE_ROOT;
    ui_screen_options_text_update();
    ui_text_layout(3, string_table_get(0xF5), 1.0f, -1);
    ui_text_layout(4, string_table_get(0xF6), 1.0f, -1);
    F5_PTR_AT(OptionsHudSprite, g_ui_text_slots, 3)->alpha = 0;
    F5_PTR_AT(OptionsHudSprite, g_ui_text_slots, 4)->alpha = 0;
    ui_text_layout(5, string_table_get(0xF8), 1.0f, -1);
    ui_text_layout(6, string_table_get(0xFA), 1.0f, -1);
    ui_text_layout(7, string_table_get(0xFB), 1.0f, -1);
    F5_PTR_AT(OptionsHudSprite, g_ui_text_slots, 5)->alpha = 0;
    F5_PTR_AT(OptionsHudSprite, g_ui_text_slots, 6)->alpha = 0;
    F5_PTR_AT(OptionsHudSprite, g_ui_text_slots, 7)->alpha = 0;
    ui_text_layout(8, string_table_get(0xE8), 1.0f, -1);
    ui_text_layout(9, string_table_get(0xE9), 1.0f, -1);
}

void ui_screen_options_volume_input(s32 *state_out) {

    u8 *vols = g_options_volumes;
    u8 vol_idx = g_options_selection;
    f32 pos_y = (f32)(g_options_selection * 0x24) + -88.0f;

    if (g_options_last_sfx_volume != vols[1]) {
        if (!(pad_read_buttons(0) & F5_PAD_HORIZ_ANY)) {
            sndFXStartEx(g_options_sfx_ids[fx_rand_int() & 3], 0x80, 0x40, 0);
            g_options_last_sfx_volume = vols[1];
        }
    }

    if (g_options_last_voice_volume != vols[2]) {
        if (!(pad_read_buttons(0) & F5_PAD_HORIZ_ANY)) {
            if (g_options_stream_handle == -1) {
                g_options_stream_handle = sndStreamAlloc(g_options_voice_ids[(s16)(fx_rand_int() % 3)], 0, 0x80, audio_voice_volume_scale(0x7F), 0x40, 0x40, 0, 0);
                g_options_last_voice_volume = vols[2];
            }
        }
    }

    if (pad_read_buttons(0) & F5_PAD_LEFT_ANY) {
        if (vols[vol_idx] != 0) {
            vols[vol_idx]--;
            ui_screen_options_audio_apply();
        }
    }

    if (pad_read_buttons(0) & F5_PAD_RIGHT_ANY) {
        if (vols[vol_idx] < OPT_VOL_MAX) {
            vols[vol_idx]++;
            ui_screen_options_audio_apply();
        }
    }

    ui_screen_options_slider_update(F5_PTR_GET(g_ui_fade_handle, void), 1.0f, pos_y, vols[vol_idx]);

    if (input_pressed_buttons(0) & F5_PAD_ACCEPT_ANY) {
        ui_sfx_move();
        *state_out = OPT_STATE_VOL_FADE_OUT;
    }
}

static __inline__ u8 *ui_options_item_rgba(OptionsItem *item) {
    return item[9].rgba;
}

void ui_screen_options_layer_init(void) {

    u32 i;

    ui_layer_place(0, 10, 0, 0, 4, 7, 0x02400000, NULL);
    color_rgb_bytes_store(0x3A, 0x34, 0x30);
    ui_layer_place(1, 0, 1, 0xFF, 1, 1, 0x02400003, NULL);
    F5_PTR(OptionsItem, g_ui_layer_pool)[1].rgba[0] = 0;
    F5_PTR(OptionsItem, g_ui_layer_pool)[1].rgba[1] = 0;
    F5_PTR(OptionsItem, g_ui_layer_pool)[1].rgba[2] = 0;
    F5_PTR(OptionsItem, g_ui_layer_pool)[1].rgba[3] = 0xFF;

    ui_layer_place(2, 3, 2, 0x14, 1, 6, 0x02400010, &g_options_layer_cfg_a);
    ui_layer_place(3, 4, 3, 0x1E, 1, 1, 0x02400000, NULL);
    ui_layer_place(4, 4, 4, 0x1E, 1, 1, 0x02400000, NULL);
    ui_layer_place(5, 1, 5, 0x28, 1, 7, 0x02400000, NULL);
    ui_layer_place(6, 1, 6, 0x28, 1, 7, 0x02402000, NULL);
    ui_layer_place(7, 2, 7, 0x28, 4, 1, 0x02400000, NULL);
    ui_layer_place(8, 2, 8, 0x28, 4, 1, 0x02404000, NULL);

    for (i = 0; i < 6; i++) {
        ui_layer_place(i + 9, 7, (i >= 3) ? 10 : 9, 0x28, 1, 4, (i >= 3) ? 0x02403003 : 0x02401003, NULL);
        F5_PTR(OptionsItem, g_ui_layer_pool)[i + 9].rgba[0] = 0xFF;
        F5_PTR(OptionsItem, g_ui_layer_pool)[i + 9].rgba[1] = 0xFF;
        F5_PTR(OptionsItem, g_ui_layer_pool)[i + 9].rgba[2] = 0xFF;
        ui_options_item_rgba(&F5_PTR(OptionsItem, g_ui_layer_pool)[i])[3] = (i == 1 || i == 4) ? 0xFF : 0x7F;
    }

    for (i = 0; i < 7; i++) {
        ui_layer_place(i + 15, 5, 11, 0x28, 1, 1, 0x02401003, NULL);
        F5_PTR(OptionsItem, g_ui_layer_pool)[i + 15].rgba[0] = 0xFF;
        F5_PTR(OptionsItem, g_ui_layer_pool)[i + 15].rgba[1] = 0xFF;
        F5_PTR(OptionsItem, g_ui_layer_pool)[i + 15].rgba[2] = 0xFF;
        F5_PTR(OptionsItem, g_ui_layer_pool)[i + 15].rgba[3] = 0xFF;
    }

    if (g_options_extended_mode == 0) {
        F5_PTR(OptionsItem, g_ui_layer_pool)[21].flags = 0;
    }

    ui_layer_place(22, 6, 12, 0x28, 1, 1, 0x02401003, NULL);
    F5_PTR(OptionsItem, g_ui_layer_pool)[22].rgba[0] = 0xFF;
    F5_PTR(OptionsItem, g_ui_layer_pool)[22].rgba[1] = 0xFF;
    F5_PTR(OptionsItem, g_ui_layer_pool)[22].rgba[2] = 0xFF;
    F5_PTR(OptionsItem, g_ui_layer_pool)[22].rgba[3] = 0xFF;

    ui_layer_place(23, 8, 13, 10, 2, 1, 0x02401013, &g_options_layer_cfg_b);
    F5_PTR(OptionsItem, g_ui_layer_pool)[23].rgba[0] = 0xFF;
    F5_PTR(OptionsItem, g_ui_layer_pool)[23].rgba[1] = 0xFF;
    F5_PTR(OptionsItem, g_ui_layer_pool)[23].rgba[2] = 0xFF;
    F5_PTR(OptionsItem, g_ui_layer_pool)[23].rgba[3] = 0xFF;
}

void ui_screen_options_mode_init(void) {

    g_options_extended_mode = (g_game_state_flags & (GAME_OPT_CHEAT_ART_GALLERY | GAME_OPT_CHEAT_CONCERT_HALL)) != 0;
    if (g_options_extended_mode != 0) {
        g_options_item_count = 7;
        return;
    }
    g_options_item_count = 6;
}

void ui_screen_options_text_update(void) {

    char buf[128];
    s32 title_id;
    u32 i;

    switch (g_options_mode) {
    case OPT_MODE_ROOT:
        title_id = 0xDE;
        break;
    case OPT_MODE_GAME:
        title_id = 0xE1;
        break;
    case OPT_MODE_AUDIO:
        title_id = 0xE2;
        break;
    }
    ui_text_layout(0, string_table_get(title_id), 1.0f, -1);
    buf[0] = '\0';
    for (i = 0; i < g_options_item_count; i++) {
        sprintf(buf, k_str_ss, buf, ui_screen_options_item_text(i));
    }
    ui_text_layout(1, buf, 1.0f, -1);
    ui_text_layout(2, string_table_get(0xE9), 1.0f, -1);
}

void ui_screen_options_slider_create(void *layer_list, u8 priority) {

    s32 sort_prio;
    BfBarPair *slider;

    sort_prio = priority;
    slider = ui_screen_options_slider_alloc(-0x29, 0x50);
    F5_PTR_SET(g_options_slider, BfBarPair, slider);
    ui_layer_list_insert_sorted(layer_list, slider, (sort_prio - 1) & OPT_U8_MASK);
    ui_layer_list_insert_sorted(layer_list, &F5_PTR_GET(g_options_slider, BfBarPair)->rec[1], sort_prio);
    F5_PTR_GET(g_options_slider, BfBarPair)->active_flag = 0;
}

BfBarPair *ui_screen_options_slider_alloc(s16 x, s16 y)
{
    BfBarPair *pair = heap_alloc(sizeof(BfBarPair), 0);
    OptionsLayerRecD *rec0;
    OptionsLayerRecD *rec1;
    mem_zero_dcache(pair, sizeof(BfBarPair));
    rec0 = &pair->rec[0];
    rec1 = &pair->rec[1];
    pair->tile_id = g_ui_slider_tex;
    rec0->pos_x = (rec1->pos_x = x);
    rec0->pos_y = (rec1->pos_y = y);
    rec0->scale_x = (rec1->scale_x = 1.0f);
    rec0->scale_y = (rec1->scale_y = 1.0f);
    F5_PTR_SET(rec0->tile_table, u16, (F5_PTR_SET(rec1->tile_table, u16, &pair->tile_id)));
    rec0->flags |= OPT_SLIDER_LAYER_FLAGS;
    rec0->w = (rec1->w = 1);
    rec0->h = (rec1->h = 1);
    rec1->flags |= OPT_SLIDER_LAYER_FLAGS;
    rec0->color = g_options_color_a;
    rec1->color = g_options_color_b;
    return pair;
}

void ui_screen_options_slider_update(void *layer_list, f32 fade_t, f32 pos_y, u8 volume) {

    OptionsLayerRecE *fill_rec = (OptionsLayerRecE *)F5_PTR_GET(g_options_slider, BfBarPair);
    OptionsLayerRecE *bg_rec = &fill_rec[1];
    u32 alpha;
    s32 vis;

    fill_rec->scale_x = (f32)volume / 127.0f;
    alpha = (u32)(fade_t * 255.0f);
    bg_rec->color.a = alpha;
    fill_rec->color.a = alpha;
    bg_rec->pos_y = pos_y;
    fill_rec->pos_y = pos_y;
    vis = 0;
    if (fade_t != 0.0f && fill_rec->scale_x != 0.0f) {
        vis = 1;
    }
    ui_layer_list_set_visible(layer_list, fill_rec, vis);
    ui_layer_list_set_visible(layer_list, bg_rec, (fade_t == 0.0f) ? 0 : 1);
}

s32 audio_voice_volume_scale(u8 scale) {
    return ((g_speech_volume * scale) / 127) & OPT_U8_MASK;
}

void ui_screen_options_audio_apply(void)
{

    OptionsGameState *game_state;
    game_state = (OptionsGameState *)g_game_ctx;
    sndMasterVolume(((OptionsGameState *)g_game_ctx)->music_vol, 0, 1, 0);
    sndMasterVolume(game_state->sfx_vol, 0, 0, 1);
    sndOutputMode(((OptionsGameState *)g_game_ctx)->opt_flags.w & GAME_OPT_MONO_AUDIO);
}
