/* Merged Pure-C TU: overlay/ui/ui_screen_stats (6 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "ovl_enums.h"
#include "n64_pad.h"
#include "f5_shared_types.h"

typedef enum PasscodeScreenState {
    PASSCODE_STATE_FRAME_SLIDE = 0,
    PASSCODE_STATE_INPUT       = 1,
    PASSCODE_STATE_PANEL_SLIDE = 2,
    PASSCODE_STATE_ALPHA_TRANS = 3
} PasscodeScreenState;

typedef enum PasscodeFocusMode {
    PASSCODE_FOCUS_WHEEL = 0,
    PASSCODE_FOCUS_ENTER = 1,
    PASSCODE_FOCUS_BACK  = 2
} PasscodeFocusMode;

typedef struct {
               F5_PTR_CELL(void) next;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
               F5_PTR_CELL(void) tile_table;
    /* 0x0C */ u8 pad_0C[0x04];
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 pos_x;
    /* 0x18 */ f32 pos_y;
    /* 0x1C */ u8 pad_1C[0x20];
} StatsLayerRec;
typedef struct {
    /* 0x00 */ s32 head;
    /* 0x04 */ u8 pad_04[0x04];
    /* 0x08 */ s32 text_head;
    /* 0x0C */ s32 layer_head;
    /* 0x10 */ u8 pad_10[0x0C];
    /* 0x1C */ f32 view_scale;
} StatsCanvasCtx;
typedef struct {
    u8 pad_00[0x18];
    f32 y;
    u8 pad_1C[0x2B - 0x1C];
    u8 alpha;
    u8 pad_2C[0x34 - 0x2C];
    u8 alpha_alt;
    u8 pad_35[0x3C - 0x35];
} StatsHudSprite;
typedef struct {
    u8 pad_00[0x04];
    s16 flags;
    u8 pad_06[0x02];
    F5_PTR_CELL(u16) text;
    u8 pad_0C[0x3C - 0x0C];
} StatsHudLayer;
typedef struct {
    u8 pad_00[0x10];
    f32 scale;
    u8 pad_14[0x28 - 0x14];
} StatsInfo;
typedef struct {
    u8 pad_00[0x808];
    u8 line_height;
} StatsFontData;
typedef struct {
    u8 pad_00[0x24];
    F5_PTR_CELL(StatsFontData) font_data;
} StatsFont;
typedef struct {
    u8 pad_00[0x11F4];
    f32 vel;
} StatsWheel;
typedef struct {
    u8 pad_00[0x2B];
    u8 alpha;
    u8 pad_2c[0x3C - 0x2C];
} StatsHudLayerA;
typedef struct {
    u8 pad_00[0x2B];
    u8 alpha;
} StatsHudSpriteA;
typedef struct {
    u8 pad_00[0x28];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad_2c[0x3C - 0x2C];
} StatsHudLayerB;

extern EngineGameState g_game_ctx;
extern f32 g_frame_dt;
extern u8 g_stats_screen_cfg_a[];
extern u8 g_stats_screen_cfg_b[];
extern u8 g_stats_screen_cfg_c[];
extern StatsCanvasCtx g_ui_canvas_ctx;
extern F5_PTR_CELL(void) g_ui_fade_handle;
extern f32 g_ui_delta_time;
extern s32 g_ui_initialized;
extern f32 g_stats_fade_t;
extern s32 g_stats_return_code;
extern u8 g_stats_code_len;
extern const char g_stats_code_default[];
extern u32 g_game_state_flags;
extern F5_PTR_CELL(StatsFont) g_ui_primary_font;
extern F5_PTR_CELL(u16) g_ui_string_table_offsets;
extern F5_PTR_CELL(u8) g_stats_code_chars;
extern F5_PTR_CELL(StatsWheel) g_stats_wheel;
extern s32 g_stats_layer_cfg;

extern char *strcpy(char *, const char *);
extern void pad_records_pump(void);
extern void ring_cursor_zeroer(void);
extern void present_barrier_and_frame_record_drain(void);
extern void dc0_retry_wait(void);
extern s32 ui_layer_list_build_active_chain(void *, s32);
extern f32 frame_timer_step_dt(void);
extern void pad_button_states_update(void);
extern void ui_credits_run(void);
extern void ui_screen_begin(s32, s32, s32, s32, s32, s32, void *, void *, void *, void *);
extern void ui_anim_begin_in(void);
extern s32 ui_anim_track_eval(s32, f32 *);
extern void ui_screen_end(void);
extern s32 ui_text_slots_build_list(void);
extern void ui_anim_begin_out(void);
extern void ui_passcode_wheel_init(f32, f32, f32, f32);
extern void ui_passcode_wheel_destroy(void);
extern void ui_jukebox_run(s32);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(s32);
extern void dl_segment_begin(StatsCanvasCtx *);
extern void *memcpy(void *, const void *, u32);
extern void sndVolume(s32, s32, s32);
extern u32 input_pressed_buttons(s32);
extern void pad_button_states_clear(s32, u32, s32);
extern void ui_sfx_select(void);
extern void ui_sfx_error(void);
extern void ui_sfx_move(void);
extern void ui_sfx_unlock(void);
extern s32 cheat_code_try_activate(char *);
extern f32 math_ease_in_out_quad(f32);
extern void color_rgb_bytes_store(u8, u8, u8);
extern void ui_layer_place(s32, s32, s32, u8, u16, u16, s32, void *);
extern void ui_sfx_back(void);
void ui_screen_stats_fade_update(f32 alpha);
void ui_screen_stats_text_init(void);
void ui_screen_stats_layer_init(void);
void ui_screen_stats_menu_input(s32 *state_out);

extern u8 g_stats_info[];
extern F5Ptr32 g_ui_layer_pool;
extern u32 g_stats_mode;
extern void *string_table_get(s32);
extern void ui_text_layout(s32, void *, f32, s32);
extern u8 ui_passcode_wheel_update(f32, s32, s32);
extern F5Ptr32 g_ui_text_slots;

s32 ui_screen_stats_run(void) {
    extern char g_stats_code_buf[9];

    f32 fade_val;
    u32 state;
    s32 done;

restart:
        strcpy(g_stats_code_buf, "--------");
        g_stats_code_len = 0;
        ui_screen_begin(1, 0x33, 0x12, 7, 0x12, 9, g_stats_screen_cfg_a, ((u8 *)g_stats_info), g_stats_screen_cfg_b, g_stats_screen_cfg_c);
        done = 0;
        ui_passcode_wheel_init(0.25f, -0.009f, 4.31f, 0.241f);
        ui_screen_stats_text_init();
        ui_screen_stats_layer_init();
        g_ui_canvas_ctx.view_scale = 0.390625f;
        ui_anim_begin_in();
        g_stats_mode = PASSCODE_FOCUS_WHEEL;
        state = PASSCODE_STATE_FRAME_SLIDE;
        g_frame_dt = 0.0f;
        g_stats_fade_t = 1.0f;

        while (!done) {
            g_ui_delta_time = frame_timer_step_dt();
            g_frame_dt += g_ui_delta_time;
            pad_records_pump();
            pad_button_states_update();
            g_ui_canvas_ctx.head = 0;

            switch (state) {
            case PASSCODE_STATE_FRAME_SLIDE:
                if (ui_anim_track_eval(0, &F5_PTR(StatsLayerRec, g_ui_layer_pool)[1].pos_x) != 0) {
                    if (g_ui_initialized != 0) {
                        state = PASSCODE_STATE_PANEL_SLIDE;
                    } else {
                        done = 1;
                    }
                }
                break;
            case PASSCODE_STATE_PANEL_SLIDE:
                ui_anim_track_eval(1, &F5_PTR(StatsLayerRec, g_ui_layer_pool)[3].pos_x);
                ui_anim_track_eval(2, &F5_PTR(StatsLayerRec, g_ui_layer_pool)[4].pos_x);
                ui_anim_track_eval(5, &F5_PTR(StatsLayerRec, g_ui_layer_pool)[7].pos_y);
                ui_anim_track_eval(6, &F5_PTR(StatsLayerRec, g_ui_layer_pool)[8].pos_y);
                ui_anim_track_eval(3, &F5_PTR(StatsLayerRec, g_ui_layer_pool)[5].pos_x);
                if (ui_anim_track_eval(4, &F5_PTR(StatsLayerRec, g_ui_layer_pool)[6].pos_x) != 0) {
                    state = PASSCODE_STATE_ALPHA_TRANS;
                }
                break;
            case PASSCODE_STATE_ALPHA_TRANS:
                if (ui_anim_track_eval(7, &fade_val) != 0) {
                    if (g_ui_initialized != 0) {
                        ui_anim_begin_out();
                        state = PASSCODE_STATE_INPUT;
                    } else {
                        state = PASSCODE_STATE_FRAME_SLIDE;
                    }
                }
                ui_screen_stats_fade_update(fade_val);
                break;
            case PASSCODE_STATE_INPUT:
                ui_screen_stats_menu_input(&state);
                break;
            }

            if (!done) {
                dc0_retry_wait();
                g_ui_canvas_ctx.layer_head = ui_layer_list_build_active_chain(F5_PTR_GET(g_ui_fade_handle, void), -1);
                g_ui_canvas_ctx.text_head = ui_text_slots_build_list();
                ring_cursor_zeroer();
                dl_segment_begin(&g_ui_canvas_ctx);
                dl_frame_seal();
                frame_post_seal_gc(0xFF);
            }
        }

        present_barrier_and_frame_record_drain();
        ui_passcode_wheel_destroy();

        if (g_game_ctx.opt_flags.w & GAME_OPT_CHEAT_CREDITS) {
            ui_screen_end();
            ui_jukebox_run(0);
            g_game_ctx.opt_flags.w &= ~GAME_OPT_CHEAT_CREDITS;
            goto restart;
        }
        if (g_game_ctx.opt_flags.w & GAME_OPT_CHEAT_JUKEBOX) {
            ui_screen_end();
            ui_credits_run();
            g_game_ctx.opt_flags.w &= ~GAME_OPT_CHEAT_JUKEBOX;
            goto restart;
        }

    return g_stats_return_code;
}

extern struct {
    u16 string_index;
} g_stats_wheel_cfg;

static __inline__ f32 stats_minf(f32 a, f32 b) {
    return (a < b) ? a : b;
}

static __inline__ f32 stats_maxf(f32 a, f32 b) {
    return (a > b) ? a : b;
}

void ui_screen_stats_input(s32 *state_out) {
    extern char g_stats_code_buf[];

    f32 pulse_alpha;
    f32 enter_scale;
    f32 back_scale;
    u8 enter_alpha;
    u8 back_alpha;
    s32 wheel_idx;

    ui_anim_track_eval(8, &pulse_alpha);
    switch (g_stats_mode) {
    case PASSCODE_FOCUS_WHEEL:
        wheel_idx = ui_passcode_wheel_update(1.0f, 1, 1);
        if (F5_PTR_GET(g_stats_wheel, StatsWheel)->vel == 0.0f) {
            if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
                if (g_stats_code_len < 8) {
                    g_stats_code_buf[g_stats_code_len++] = F5_PTR_GET(g_stats_code_chars, u8)[wheel_idx];
                    ui_sfx_move();
                    ui_text_layout(1, g_stats_code_buf, 1.0f, -1);
                } else {
                    ui_sfx_select();
                }
            }
            if (input_pressed_buttons(0) & B_BUTTON) {
                if (g_stats_code_len != 0) {
                    g_stats_code_buf[--g_stats_code_len] = '-';
                    ui_sfx_error();
                    ui_text_layout(1, g_stats_code_buf, 1.0f, -1);
                } else {
                    ui_sfx_select();
                }
            }
        }
        pad_button_states_clear(0, (F5_PAD_HORIZ_ANY | B_BUTTON), 0);
        g_stats_fade_t = stats_minf(g_stats_fade_t + 2.0f * g_ui_delta_time, 1.0f);
        back_scale = 1.0f;
        enter_scale = 1.0f;
        back_alpha = 0;
        enter_alpha = 0;
        break;
    case PASSCODE_FOCUS_ENTER:
        wheel_idx = ui_passcode_wheel_update(1.0f, 0, 0);
        g_stats_fade_t = stats_maxf(g_stats_fade_t - 2.0f * g_ui_delta_time, 0.0f);
        if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
            if (cheat_code_try_activate(g_stats_code_buf) != 0) {
                ui_sfx_unlock();
                if (g_game_state_flags & (GAME_OPT_CHEAT_CREDITS | GAME_OPT_CHEAT_JUKEBOX)) {
                    sndVolume(0, 0x5DC, 0xFD);
                    sndVolume(0, 0x5DC, 0xFE);
                    *state_out = PASSCODE_STATE_ALPHA_TRANS;
                }
            } else {
                ui_sfx_select();
            }
            memcpy(g_stats_code_buf, g_stats_code_default, 9);
            g_stats_code_len = 0;
            ui_text_layout(1, g_stats_code_buf, 1.0f, -1);
        }
        enter_scale = 1.2f;
        back_scale = 1.0f;
        enter_alpha = (u32)pulse_alpha;
        back_alpha = 0;
        break;
    case PASSCODE_FOCUS_BACK:
        wheel_idx = ui_passcode_wheel_update(1.0f, 0, 0);
        if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
            ui_sfx_select();
            g_stats_return_code = 0;
            *state_out = PASSCODE_STATE_ALPHA_TRANS;
        }
        g_stats_fade_t = stats_maxf(g_stats_fade_t - 2.0f * g_ui_delta_time, 0.0f);
        enter_scale = 1.0f;
        back_scale = 1.2f;
        enter_alpha = 0;
        back_alpha = (u32)pulse_alpha;
        break;
    }
    ui_text_layout(2, string_table_get(0xE6), enter_scale, -1);
    ui_text_layout(3, string_table_get(0xE5), back_scale, -1);
    F5_PTR_AT(StatsHudSprite, g_ui_text_slots, 2)->alpha_alt = enter_alpha;
    F5_PTR_AT(StatsHudSprite, g_ui_text_slots, 3)->alpha_alt = back_alpha;
    if (g_stats_mode != PASSCODE_FOCUS_WHEEL) {
        u32 slot_idx = g_stats_mode + 1;
        StatsInfo *info = &((StatsInfo *)g_stats_info)[slot_idx];
        F5_PTR_AT(StatsHudSprite, g_ui_text_slots, slot_idx)->y += (f32)(F5_PTR_GET(F5_PTR_GET(g_ui_primary_font, StatsFont)->font_data, StatsFontData)->line_height - 6) * 0.5f * info->scale * 0.20000005f;
    }
    F5_PTR_AT(StatsHudSprite, g_ui_text_slots, 5)->alpha = (u32)(g_stats_fade_t * 255.0f);
    F5_PTR_AT(StatsHudSprite, g_ui_text_slots, 6)->alpha = ~F5_PTR_AT(StatsHudSprite, g_ui_text_slots, 5)->alpha;
    F5_PTR(StatsHudLayer, g_ui_layer_pool)[0x10].flags = 1;
    F5_PTR_SET(F5_PTR(StatsHudLayer, g_ui_layer_pool)[0x10].text, u16, &F5_PTR_GET(g_ui_string_table_offsets, u16)[g_stats_wheel_cfg.string_index + wheel_idx]);
}

void ui_screen_stats_fade_update(f32 alpha) {

    ui_passcode_wheel_update(math_ease_in_out_quad(alpha / 255.0f), 0, 0);
    F5_PTR(StatsHudLayerA, g_ui_layer_pool)[0xC].alpha = (u32)((alpha * 208.0f) / 255.0f);
    F5_PTR(StatsHudLayerA, g_ui_layer_pool)[0xD].alpha = (u32)((alpha * 208.0f) / 255.0f);
    F5_PTR(StatsHudLayerA, g_ui_layer_pool)[0xE].alpha = (u32)((alpha * 208.0f) / 255.0f);
    F5_PTR(StatsHudLayerA, g_ui_layer_pool)[9].alpha = (u32)((alpha * 112.0f) / 255.0f);
    F5_PTR(StatsHudLayerA, g_ui_layer_pool)[0xA].alpha = (u32)((alpha * 112.0f) / 255.0f);
    F5_PTR(StatsHudLayerA, g_ui_layer_pool)[0xB].alpha = (u32)((alpha * 112.0f) / 255.0f);
    F5_PTR_AT(StatsHudSpriteA, g_ui_text_slots, 1)->alpha = (u32)alpha;
    F5_PTR_AT(StatsHudSpriteA, g_ui_text_slots, 2)->alpha = (u32)alpha;
    F5_PTR_AT(StatsHudSpriteA, g_ui_text_slots, 3)->alpha = (u32)alpha;
    F5_PTR_AT(StatsHudSpriteA, g_ui_text_slots, 4)->alpha = (u32)alpha;
    F5_PTR_AT(StatsHudSpriteA, g_ui_text_slots, (g_stats_mode == PASSCODE_FOCUS_WHEEL) ? 5 : 6)->alpha = (u32)alpha;
    F5_PTR(StatsHudLayerA, g_ui_layer_pool)[0x11].alpha = (u32)alpha;
}

void ui_screen_stats_text_init(void) {
    extern char g_stats_code_buf[9];

    ui_text_layout(0, string_table_get(0xE0), 1.0f, -1);
    ui_text_layout(1, g_stats_code_buf, 1.0f, -1);
    F5_PTR_AT(StatsHudSprite, g_ui_text_slots, 1)->alpha = 0;
    ui_text_layout(2, string_table_get(0xE6), 1.0f, -1);
    F5_PTR_AT(StatsHudSprite, g_ui_text_slots, 2)->alpha = 0;
    ui_text_layout(3, string_table_get(0xE5), 1.0f, -1);
    F5_PTR_AT(StatsHudSprite, g_ui_text_slots, 3)->alpha = 0;
    ui_text_layout(4, string_table_get(0xEB), 1.0f, -1);
    ui_text_layout(5, string_table_get(0xEA), 1.0f, -1);
    ui_text_layout(6, string_table_get(0xE9), 1.0f, -1);
}

void ui_screen_stats_layer_init(void) {

    ui_layer_place(0, 0xD, 0, 0, 0xB, 3, 0x02400000, NULL);
    color_rgb_bytes_store(0x3B, 0x35, 0x31);
    ui_layer_place(1, 0, 1, 0xFF, 1, 1, 0x02400003, NULL);
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[1].r = 0;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[1].g = 0;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[1].b = 0;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[1].a = 0xFF;
    ui_layer_place(2, 4, 2, 0, 2, 1, 0x02400000, NULL);
    ui_layer_place(3, 3, 3, 0x1E, 1, 1, 0x02400000, NULL);
    ui_layer_place(4, 3, 4, 0x1E, 1, 1, 0x02400000, NULL);
    ui_layer_place(5, 1, 5, 0x28, 1, 7, 0x02400000, NULL);
    ui_layer_place(6, 1, 6, 0x28, 1, 7, 0x02402000, NULL);
    ui_layer_place(7, 2, 7, 0x28, 9, 1, 0x02402000, NULL);
    ui_layer_place(8, 2, 8, 0x28, 9, 1, 0x02404000, NULL);
    ui_layer_place(9, 5, 9, 0xA, 1, 1, 0x02401003, NULL);
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[9].r = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[9].g = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[9].b = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[9].a = 0;
    ui_layer_place(0xA, 5, 0xA, 0xA, 1, 1, 0x02403003, NULL);
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xA].r = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xA].g = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xA].b = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xA].a = 0;
    ui_layer_place(0xB, 6, 0xB, 0xA, 1, 1, 0x02401003, NULL);
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xB].r = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xB].g = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xB].b = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xB].a = 0;
    ui_layer_place(0xC, 7, 0xC, 0xA, 1, 1, 0x02401003, NULL);
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xC].r = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xC].g = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xC].b = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xC].a = 0;
    ui_layer_place(0xD, 7, 0xD, 0xA, 1, 1, 0x02403003, NULL);
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xD].r = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xD].g = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xD].b = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xD].a = 0;
    ui_layer_place(0xE, 8, 0xE, 0xA, 1, 1, 0x02401003, NULL);
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xE].r = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xE].g = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xE].b = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0xE].a = 0;
    ui_layer_place(0xF, 9, 0xF, 0x28, 1, 2, 0x02400000, NULL);
    ui_layer_place(0x10, 0xA, 0x10, 0xA, 1, 1, 0x02401003, NULL);
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0x10].r = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0x10].g = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0x10].b = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0x10].a = 0xFF;
    ui_layer_place(0x11, 0xB, 0x11, 0xA, 2, 1, 0x02401013, &g_stats_layer_cfg);
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0x11].r = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0x11].g = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0x11].b = 0xFF;
    F5_PTR(StatsHudLayerB, g_ui_layer_pool)[0x11].a = 0;
}

void ui_screen_stats_menu_input(s32 *state_out) {

    ui_screen_stats_input(state_out);
    if (*state_out == PASSCODE_STATE_INPUT) {
        if (input_pressed_buttons(0) & B_BUTTON) {
            ui_sfx_select();
            g_stats_return_code = 0;
            *state_out = PASSCODE_STATE_ALPHA_TRANS;
        } else if (input_pressed_buttons(0) & F5_PAD_UP_ANY) {
            ui_sfx_back();
            g_stats_mode = (g_stats_mode + 2) % 3;
        } else if (input_pressed_buttons(0) & F5_PAD_DOWN_ANY) {
            ui_sfx_back();
            g_stats_mode = (g_stats_mode + 1) % 3;
        }
    }
}
