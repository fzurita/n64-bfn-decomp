/* Merged Pure-C TU: overlay/ui/ui_credits (4 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "n64_pad.h"
#include "f5_shared_types.h"

typedef enum CreditsScreenState {
    CREDITS_SCREEN_ACTIVE   = 0,
    CREDITS_SCREEN_FADE_OUT = 1
} CreditsScreenState;
typedef struct BfLayerRec {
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
} BfLayerRec;
typedef struct BfTextPageObj {
    /* 0x00 */ u8 pad_00[0xC];
               F5_PTR_CELL(BfLayerRec) layer;
    /* 0x10 */ u8 pad_10[0x24];
} BfTextPageObj;
typedef struct BfCaptionPair {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} BfCaptionPair;
typedef struct BfCaptionRec {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u16 count;
    /* 0x06 */ u8 pad_06[0x6];
               F5_PTR_CELL(BfCaptionPair) coords;
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 x;
    /* 0x18 */ f32 y;
    /* 0x1C */ u8 pad_1c[0x4];
    /* 0x20 */ f32 sx;
    /* 0x24 */ f32 sy;
    /* 0x28 */ F5ColorRGBA color;
    /* 0x2C */ u8 pad_2c[0x10];
} BfCaptionRec;
typedef struct BfLineMetricsSub {
    /* 0x00 */ u8 pad_00[0x2F];
    /* 0x2F */ s8 line_height_pad;
} BfLineMetricsSub;
typedef struct BfCaptionCtx {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u8 line_h;
    /* 0x05 */ u8 pad_05[0xF];
               F5_PTR_CELL(BfCaptionRec) recs;
    /* 0x18 */ u8 pad_18[0x14];
               F5_PTR_CELL(BfLineMetricsSub) sub_ctx;
} BfCaptionCtx;
typedef struct BfCreditsCtx {
    /* 0x00 */ F5_PTR_CELL(u8) text_cursor_ptr;
    /* 0x04 */ F5_PTR_CELL(u8) text_base_ptr;
    /* 0x08 */ f32 step_timer;
    /* 0x0C */ f32 fade_alpha;
    /* 0x10 */ u32 chan_ready_mask;
    /* 0x14 */ u8 step_state;
    /* 0x15 */ u8 alloc_pending_flag;
    /* 0x16 */ u8 done_flag;
    /* 0x17 */ u8 pad_17;
               F5_PTR_CELL(u8) line_buf_0;
               F5_PTR_CELL(u8) line_buf_1;
               F5_PTR_CELL(u8) line_bufs[14];
    /* 0x58 */ f32 scroll_pos;
    /* 0x5C */ f32 scroll_speed;
} BfCreditsCtx;
typedef struct BfCanvasCtx {
    /* 0x00 */ u8 pad_00[0x8];
               F5_PTR_CELL(void) layer_head;
               F5_PTR_CELL(void) layer_rec_ptr;
} BfCanvasCtx;
typedef enum CreditsStepState {
    CREDITS_STEP_LAYOUT_PAGE = 0,
    CREDITS_STEP_FADE_IN     = 1,
    CREDITS_STEP_HOLD        = 2,
    CREDITS_STEP_FADE_OUT    = 3,
    CREDITS_STEP_SCROLL      = 4
} CreditsStepState;
typedef struct ScaleTbl {
    f32 v[16];
} ScaleTbl;
typedef struct BfCreditsScrollCtx
{
    F5_PTR_CELL(u8) text_cursor_ptr;
    F5_PTR_CELL(u8) text_base_ptr;
    f32 step_timer;
    f32 fade_alpha;
    u32 chan_ready_mask;
    u8 step_state;
    u8 alloc_pending_flag;
    u8 done_flag;
    u8 pad_17;
    F5_PTR_CELL(u8) line_buf_0;
    F5_PTR_CELL(u8) line_buf_1;
    F5_PTR_CELL(u8) line_bufs[14];
    f32 scroll_pos;
    f32 scroll_speed;
} BfCreditsScrollCtx;

extern F5_PTR_CELL(void) g_credits_layer_list;
extern F5_PTR_CELL(BfTextPageObj) g_credits_backdrop;
extern F5_PTR_CELL(BfLayerRec) g_credits_mask_layer;
extern u8 g_credits_exit_requested;
extern F5_PTR_CELL(void) g_ui_fade_handle;
extern f32 g_ui_delta_time;
extern BfCanvasCtx g_ui_canvas_ctx;
extern F5_PTR_CELL(BfCaptionCtx) g_font_banks[4];
extern u8 k_credits_font_rgb[];
extern F5_PTR_CELL(u8) k_credits_font_bank_id;

extern void ui_screen_begin(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void render_state_operand_a_select_from_table(s32);
extern void render_state_operand_b_select_from_table(s32);
extern void *fade_record_create(u16);
extern BfTextPageObj *backdrop_jpeg_create(const char *, s32, s16, s16, s16, s16);
extern void ui_layer_list_insert_sorted(void *, BfLayerRec *, u8);
extern BfTextPageObj *backdrop_load_tiled(const char *, s32, s32, u8);
extern s32 save_unlock_flag_get(s32);
extern void ui_music_start(s32);
extern f32 frame_timer_step_dt(void);
extern s32 pad_records_pump(void);
extern void pad_button_states_update(void);
extern s32 input_pressed_buttons(u8);
extern void sndVolume(s32, s32, s32);
extern f32 math_ease_in_out_quad(f32);
extern void dc0_retry_wait(void);
extern void *ui_layer_list_build_active_chain(void *, s32);
extern void ring_cursor_zeroer(void);
extern void dl_segment_begin(BfCanvasCtx *);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(u8);
extern void save_unlock_flag_set(s32);
extern void ui_screen_end(void);
extern void mem_zero_dcache(void *, s32);
extern void font_bank_init(void *, u16, u16, u16);
extern void font_bank_register_layers(u16, u8);
extern void font_slot_set_alpha(s32, s32, s32);
extern void font_set_layout_params(u8, s16, s16);
extern f32 font_slot_set_centered_scale(u16, u16, f32);
extern void pc_hle_idle_forever(void);
extern unsigned int pc_hle_running_thread(void);
BfCreditsCtx *credits_fonts_init(void);
void credits_update(BfCreditsCtx *credits, f32 master_alpha, f32 dt);
s32 credits_layout_page(BfCreditsCtx *credits);
s32 credits_scroll_step(BfCreditsScrollCtx *credits, f32 dt);
void credits_scroll_buffers_alloc(BfCreditsCtx *credits);


extern void ui_layer_list_set_visible(void *, s32, u8);
extern void *heap_alloc(u32, u16);
extern void *font_slot_set_string(u16, s32, u16, f32, f32);

static inline void credits_set_rec_r(BfCaptionRec *rec, u32 r) {
    if (r >= 0x100U) {
        r = 0xFF;
    }
    rec->color.r = r;
}

static inline void credits_set_rec_g(u8 *c, u32 g) {
    if (g >= 0x100U) {
        g = 0xFF;
    }
    c[1] = g;
}

static inline void credits_set_rec_b(u8 *c, u32 b) {
    if (b >= 0x100U) {
        b = 0xFF;
    }
    c[2] = b;
}

void ui_credits_run(void) {

    f32 mask_fade_t;
    f32 credits_alpha;
    BfCreditsCtx *credits;
    BfLayerRec *backdrop_layer;
    s32 done;
    s32 state;
    s32 allow_skip;

    ui_screen_begin(5, -1, 0, 0, 0, 0, 0, 0, 0, 0);
    render_state_operand_a_select_from_table(0);
    render_state_operand_b_select_from_table(0);
    F5_PTR_SET(g_credits_layer_list, void, fade_record_create(8));
    F5_PTR_SET(g_credits_backdrop, BfTextPageObj, backdrop_jpeg_create("credits", 2, 0x40, 0x1E, 0, 0));
    backdrop_layer = F5_PTR_GET(F5_PTR_GET(g_credits_backdrop, BfTextPageObj)->layer, BfLayerRec);
    backdrop_layer->pos_x = -320.0f;
    backdrop_layer->pos_y = -150.0f;
    backdrop_layer->flags |= 2;
    ui_layer_list_insert_sorted(F5_PTR_GET(g_ui_fade_handle, void), backdrop_layer, 0xA);
    credits_alpha = 1.0f;
    state = CREDITS_SCREEN_ACTIVE;
    done = 0;
    ui_layer_list_set_visible(F5_PTR_GET(g_ui_fade_handle, void), backdrop_layer, 1);
    F5_PTR_SET(g_credits_mask_layer, BfLayerRec, F5_PTR_GET(backdrop_load_tiled("medal_sh", 0x40, 0x40, 1)->layer, BfLayerRec));
    F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->flags |= 0x02400003;
    F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->color.r = 0;
    F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->color.g = 0;
    mask_fade_t = 1.0f;
    F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->color.b = 0;
    F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->color.a = 0xFF;
    ui_layer_list_insert_sorted(F5_PTR_GET(g_credits_layer_list, void), F5_PTR_GET(g_credits_mask_layer, BfLayerRec), 0xF);
    allow_skip = save_unlock_flag_get(0x42);
    credits = credits_fonts_init();
    ui_music_start(0x45);
    g_credits_exit_requested = 0;
    do {
        g_ui_delta_time = frame_timer_step_dt();
        pad_records_pump();
        pad_button_states_update();
        switch (state) {
        case CREDITS_SCREEN_ACTIVE:
            mask_fade_t -= g_ui_delta_time * 1.5f;
            if (mask_fade_t < 0.0f) {
                mask_fade_t = 0.0f;
            }
            credits_update(credits, credits_alpha, g_ui_delta_time);
            if (allow_skip != 0) {
                if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
                    g_credits_exit_requested = 1;
                }
            }
            if (g_credits_exit_requested != 0) {
                sndVolume(0, 0x5DC, 0xFD);
                sndVolume(0, 0x5DC, 0xFE);
                state = CREDITS_SCREEN_FADE_OUT;
            }
            break;
        case CREDITS_SCREEN_FADE_OUT:
            credits_alpha -= g_ui_delta_time;
            if (credits_alpha < 0.0f) {
                credits_alpha = 0.0f;
                done = 1;
            }
            {
                f32 channel_val;
                channel_val = credits_alpha * 255.0f;
                backdrop_layer->color.r = (channel_val < 255.0f) ? (u8)(u32)channel_val : 0xFF;
                channel_val = credits_alpha * 255.0f;
                backdrop_layer->color.g = (channel_val < 255.0f) ? (u8)(u32)channel_val : 0xFF;
                channel_val = credits_alpha * 255.0f;
                backdrop_layer->color.b = (channel_val < 255.0f) ? (u8)(u32)channel_val : 0xFF;
            }
            credits_update(credits, credits_alpha, g_ui_delta_time);
            break;
        }
        if (mask_fade_t > 0.05f) {
            f32 scale = math_ease_in_out_quad(mask_fade_t) * 3.2f;
            f32 pos = scale * -128.0f;
            F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->scale_y = scale;
            F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->scale_x = scale;
            F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->pos_y = pos;
            F5_PTR_GET(g_credits_mask_layer, BfLayerRec)->pos_x = pos;
        }
        ui_layer_list_set_visible(F5_PTR_GET(g_credits_layer_list, void), F5_PTR_GET(g_credits_mask_layer, BfLayerRec), mask_fade_t > 0.05f);
        if (done == 1) {
            break;
        }
        dc0_retry_wait();
        F5_PTR_SET(g_ui_canvas_ctx.layer_rec_ptr, void, ui_layer_list_build_active_chain(F5_PTR_GET(g_ui_fade_handle, void), -1));
        F5_PTR_SET(g_ui_canvas_ctx.layer_head, void, ui_layer_list_build_active_chain(F5_PTR_GET(g_credits_layer_list, void), -1));
        ring_cursor_zeroer();
        dl_segment_begin(&g_ui_canvas_ctx);
        dl_frame_seal();
        frame_post_seal_gc(0xFF);
    } while (1);
    save_unlock_flag_set(0x42);
    ui_screen_end();
}

BfCreditsCtx *credits_fonts_init(void) {

    BfCreditsCtx *credits;
    u32 slot_idx;

    credits = heap_alloc(sizeof(BfCreditsCtx), 0U);
    mem_zero_dcache(credits, sizeof(BfCreditsCtx));
    font_bank_init(F5_PTR_GET(g_ui_fade_handle, void), 3U, 0x12U, 0x1000);
    font_bank_register_layers(3U, 0x14);
    for (slot_idx = 0; slot_idx < 0x12U; slot_idx = (slot_idx + 1) & 0xFF) {
        credits_set_rec_r(&F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[slot_idx], k_credits_font_rgb[0]);
        credits_set_rec_g(&F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[slot_idx].color.r, k_credits_font_rgb[1]);
        credits_set_rec_b(&F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[slot_idx].color.r, k_credits_font_rgb[2]);
    }
    credits->text_base_ptr = k_credits_font_bank_id;
    credits->text_cursor_ptr = k_credits_font_bank_id;
    credits->alloc_pending_flag = 0;
    credits->step_state = CREDITS_STEP_LAYOUT_PAGE;
    credits->done_flag = 0;
    return credits;
}

void credits_update(BfCreditsCtx *credits, f32 master_alpha, f32 dt) {

    u8 i;
    u8 alpha;

    switch (credits->step_state) {
        case CREDITS_STEP_LAYOUT_PAGE:
            credits->chan_ready_mask = credits_layout_page(credits);
            if (credits->chan_ready_mask != 0) {
                for (i = 0; i < 16; i++) {
                    if (!(credits->chan_ready_mask & (1 << i))) {
                        ui_layer_list_set_visible(F5_PTR_GET(g_ui_fade_handle, void), (BfLayerRec *)&F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[i], 0);
                    }
                }
                credits->fade_alpha = 0.0f;
                credits->step_state = CREDITS_STEP_FADE_IN;
            } else if (credits->alloc_pending_flag == 1) {
                credits_scroll_buffers_alloc(credits);
                credits->fade_alpha = 0.0f;
                credits->step_state = CREDITS_STEP_SCROLL;
                break;
            }
            /* fallthrough */
        case CREDITS_STEP_FADE_IN:
            credits->fade_alpha += dt * 3.0f;
            if (credits->fade_alpha > 1.0f) {
                credits->fade_alpha = 1.0f;
                credits->step_state = CREDITS_STEP_HOLD;
                credits->step_timer = 7.5f;
            }
            break;
        case CREDITS_STEP_HOLD:
            credits->step_timer -= dt;
            if (credits->step_timer < 0.0f) {
                if (credits->done_flag != 0) {
                    g_credits_exit_requested = 1;
                } else {
                    credits->step_state = CREDITS_STEP_FADE_OUT;
                }
            }
            break;
        case CREDITS_STEP_FADE_OUT:
            credits->fade_alpha -= dt * 3.0f;
            if (credits->fade_alpha < 0.0f) {
                credits->fade_alpha = 0.0f;
                credits->step_state = CREDITS_STEP_LAYOUT_PAGE;
            }
            break;
        case CREDITS_STEP_SCROLL:
            credits->fade_alpha += dt * 0.333f;
            if (credits->fade_alpha > 1.0f) {
                credits->fade_alpha = 1.0f;
            }
            if (credits_scroll_step((BfCreditsScrollCtx *)credits, dt) != 0) {
                if (*F5_PTR_POSTINC(credits->text_cursor_ptr, u8) != '~') {
                    while (*F5_PTR_POSTINC(credits->text_cursor_ptr, u8) != '~') {
                    }
                }
                credits->fade_alpha = 0.0f;
                credits->step_state = CREDITS_STEP_LAYOUT_PAGE;
            }
            break;
    }

    alpha = (u8)(u32)(credits->fade_alpha * master_alpha * 255.0f);
    for (i = 0; i < 16; i++) {
        if (credits->chan_ready_mask & (1 << i)) {
            font_slot_set_alpha(3, i, alpha);
        }
    }
}

s32 credits_layout_page(BfCreditsCtx *credits) {

    u8 buf[128];
    s32 scale_idx = 0;
    ScaleTbl scales = { { 0.75f, 0.5f, 0.4f } };
    s32 done = 0;
    s32 line_idx = -1;
    s32 len = -1;
    s32 group = -1;
    s32 col = 0;
    f32 saved_y = 0.0f;
    f32 cur_y = 0.0f;
    u32 mask;
    f32 min_y;
    f32 max_y;
    u32 i;
    BfCaptionRec *rec;

    font_set_layout_params(2, 0x280, 0);

    {
        u8 c;
        while (!done) {
            c = *F5_PTR_POSTINC(credits->text_cursor_ptr, u8);
            if (c == 0) {
                credits->text_cursor_ptr = credits->text_base_ptr;
                credits->step_timer = 5.0f;
                break;
            }
            if (c == '#') {
                s32 next_line;
                s32 prev_scale;
                c = *F5_PTR_POSTINC(credits->text_cursor_ptr, u8);
                switch (c) {
                case 's':
                    prev_scale = scale_idx;
                    {
                        u8 *cursor = F5_PTR_GET(credits->text_cursor_ptr, u8);
                        cursor++;
                        F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                        next_line = line_idx + 1;
                        scale_idx = *cursor - '0';
                        cursor++;
                        F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    }
                emit_line:
                    if (line_idx != -1) {
                        f32 x = -320.0f;
                        f32 new_y;
                        if (group == 2) {
                            if (col == 1) {
                                x = -448.0f;
                            }
                            if (col == group) {
                                x += 128.0f;
                            }
                        }
                        if (group == 3) {
                            if (col == 1) {
                                x -= 213.0f;
                            }
                            if (col == group) {
                                x += 213.0f;
                            }
                        }
                        font_slot_set_string(3, buf, (u16)line_idx, x, cur_y);
                        {
                            f32 h = font_slot_set_centered_scale(3, (u16)line_idx, scales.v[prev_scale]);
                            BfCaptionCtx *caption_ctx = F5_PTR_GET(g_font_banks[3], BfCaptionCtx);
                            rec = &F5_PTR_GET(caption_ctx->recs, BfCaptionRec)[line_idx];
                            new_y = rec->y - (h * scales.v[prev_scale]);
                            rec->y = new_y;
                            cur_y = new_y + ((f32)(F5_PTR_GET(rec->coords, BfCaptionPair)[rec->count - 1].y + caption_ctx->line_h) * rec->sy);
                            cur_y += scales.v[scale_idx] * 30.0f;
                        }
                    }
                    line_idx = next_line;
                    len = 0;
                    break;
                case 'p': {
                    u8 *cursor = F5_PTR_GET(credits->text_cursor_ptr, u8);
                    u8 ch;
                    cursor++;
                    F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    ch = *cursor;
                    cursor++;
                    F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    cur_y += (f32)((ch - '0') * F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->line_h) * 0.5f;
                    break;
                }
                case 'g': {
                    u8 *cursor = F5_PTR_GET(credits->text_cursor_ptr, u8);
                    cursor++;
                    F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    saved_y = cur_y;
                    group = *cursor - '0';
                    cursor++;
                    F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    break;
                }
                case 'e': {
                    u8 *cursor = F5_PTR_GET(credits->text_cursor_ptr, u8);
                    cur_y = saved_y;
                    cursor++;
                    F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    col = *cursor - '0';
                    cursor++;
                    F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    break;
                }
                case 'l':
                    font_set_layout_params(1, 0x280, 0);
                    col = 0;
                    break;
                case 'r':
                    font_set_layout_params(0x10, 0x280, 0);
                    col = 0;
                    break;
                case 'q':
                    credits->done_flag = 1;
                    break;
                case 'c':
                    font_set_layout_params(2, 0x280, 0);
                    col = 0;
                    break;
                case 'm': {
                    u8 *cursor = F5_PTR_GET(credits->text_cursor_ptr, u8);
                    cursor++;
                    F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    credits->alloc_pending_flag = *cursor - '0';
                    cursor++;
                    F5_PTR_SET(credits->text_cursor_ptr, u8, cursor);
                    if ((u8)credits->alloc_pending_flag == 1) {
                        return 0;
                    }
                    break;
                }
                case '#': {
                    u32 hold_secs = 0;
                    next_line = line_idx + 1;
                    F5_PTR_ADD(credits->text_cursor_ptr, u8, 1);
                    do {
                        c = *F5_PTR_POSTINC(credits->text_cursor_ptr, u8);
                        c -= '0';
                        if (c >= 10) {
                            break;
                        }
                        hold_secs = (hold_secs * 10) + c;
                    } while (1);
                    F5_PTR_ADD(credits->text_cursor_ptr, u8, -1);
                    credits->step_timer = (f32)hold_secs;
                    done = 1;
                    prev_scale = scale_idx;
                    goto emit_line;
                }
                default:
                    break;
                }
            } else {
                buf[len++] = c;
                buf[len] = '\0';
            }
        }
    }

    if (line_idx != 0) {
        if (line_idx != -1) {
            mask = (1 << line_idx) - 1;
            goto has_mask;
        }
    }
    mask = 0;
has_mask:

    min_y = 2000.0f;
    max_y = 0.0f;
    for (i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            f32 top;
            rec = &F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[i];
            top = rec->y;
            min_y = (min_y < top) ? min_y : top;
            top = ((f32)(F5_PTR_GET(rec->coords, BfCaptionPair)[rec->count - 1].y + F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->line_h) * rec->sy) + rec->y;
            max_y = (top < max_y) ? max_y : top;
        }
    }

    for (i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            rec = &F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[i];
            rec->y -= (max_y - min_y) * 0.5f;
        }
    }

    return mask;
}


s32 credits_scroll_step(BfCreditsScrollCtx *credits, f32 dt)
{

    u8 *bufs[16];
    u16 lens[16];
    f32 ys[16];
    BfCaptionRec *rec;
    u8 i;
    u8 col;
    u8 total;
    u8 extra_cnt;
    u16 *lens_p;
    s32 in_view;
    s32 got_first;
    s32 stop;
    u8 *cursor;
    u8 c;
    f32 cur_y;
    f32 first_y;
    first_y = 0.0f;
    bufs[0] = F5_PTR_GET(credits->line_buf_0, u8);
    bufs[1] = F5_PTR_GET(credits->line_buf_1, u8);
    for (i = 2; i < 16; i++)
    {
        bufs[i] = F5_PTR_GET(credits->line_bufs[i - 2], u8);
    }

    for (i = 0; i < 16; i++)
    {
        ui_layer_list_set_visible(F5_PTR_GET(g_ui_fade_handle, void), &F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[i], 0);
        *bufs[i] = 0;
        lens[i] = 0;
    }

    col = 0;
    total = 2;
    extra_cnt = 2;
    in_view = 0;
    got_first = 0;
    stop = 0;
    cursor = F5_PTR_GET(credits->text_cursor_ptr, u8);
    cur_y = (-credits->scroll_pos) - 170.0f;
    while ((!stop) && ((c = *(cursor++)) != 0))
    {
        if (c == '~')
        {
            credits->alloc_pending_flag = 0;
            return 1;
        }
        if (c == '\t')
        {
            col = 1;
        }
        else
        {
            if (ys || credits)
            {
                lens_p = lens;
            }
            else
            {
                lens_p = lens;
            }
            if ((c == '#') || (c == '!'))
            {
                do
                {
                    col = extra_cnt;
                    if (in_view == 1)
                    {
                        total = ++extra_cnt;
                    }
                    ys[col] = cur_y;
                    {
                        u32 da = (u32)credits;
                        u32 db = (u32)cursor;
                        da ^= (u32)ys;
                        da += db;
                        db ^= da;
                        da += db;
                        db ^= da;
                        da += db;
                        db ^= da;
                        da += db;
                        db ^= da;
                    }
                }
                while (0);
            }
            else
                if (c == '\n')
            {
                if (in_view == 1)
                {
                    for (i = 0; i < 2; i++)
                    {
                        bufs[i][lens[i]++] = '\n';
                        bufs[i][lens[i]] = 0;
                    }

                }
                cur_y += ((f32) (F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->line_h + F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->sub_ctx, BfLineMetricsSub)->line_height_pad)) * 0.5f;
                col = 0;
                if ((cur_y >= (-170.0f)) && (cur_y <= 170.0f))
                {
                    in_view = 1;
                    if (!got_first)
                    {
                        first_y = cur_y;
                        got_first = 1;
                    }
                }
                else
                {
                    in_view = 0;
                    if (cur_y > 170.0f)
                    {
                        stop = 1;
                    }
                }
            }
            else
                if (in_view == 1)
            {
                bufs[col][lens[col]++] = c;
                bufs[col][lens_p[col]] = 0;
            }
        }
    }

    font_set_layout_params(0x10, 0, 0);
    font_slot_set_string(3, F5_PTR_GET(credits->line_buf_0, u8), 0, -7.0f, first_y);
    rec = &F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[0];
    rec->sy = 0.5f;
    rec->sx = 0.5f;
    font_set_layout_params(1, 0, 0);
    font_slot_set_string(3, F5_PTR_GET(credits->line_buf_1, u8), 1, 7.0f, first_y);
    rec = &F5_PTR_GET(F5_PTR_GET(g_font_banks[3], BfCaptionCtx)->recs, BfCaptionRec)[1];
    rec->sy = 0.5f;
    rec->sx = 0.5f;
    font_set_layout_params(2, 0x280, 0);
    for (i = 2; i < extra_cnt; i++)
    {
        u8 *line_str = F5_PTR_GET(credits->line_bufs[i - 2], u8);
        s32 is_big = 1;
        c = line_str[0];
        if (c == 'q')
        {
            c = line_str[1];
            if (c == 'q')
            {
                is_big = 0;
            }
        }
        if (!is_big)
        {
            line_str += 2;
        }
        font_slot_set_string(3, line_str, i, -320.0f, ys[i]);
        font_slot_set_centered_scale(3, i, (is_big) ? (0.6f) : (0.5f));
    }

    credits->chan_ready_mask = (1 << total) - 1;
    credits->scroll_pos += (dt * credits->scroll_speed) * 1.007813f;
    return 0;
}

void credits_scroll_buffers_alloc(BfCreditsCtx *credits) {

    F5_PTR_CELL(u8) *slot_ptr;
    s32 slot_idx;

    slot_idx = 0;
    slot_ptr = &credits->line_buf_0;
    do {
        if (slot_idx >= 2) {
            F5_PTR_SET(*slot_ptr, u8, heap_alloc(0x80, 0));
        }
        slot_idx += 1;
        slot_ptr += 1;
    } while (slot_idx < 0x10);
    F5_PTR_SET(credits->line_buf_0, u8, heap_alloc(0x1000, 0));
    F5_PTR_SET(credits->line_buf_1, u8, heap_alloc(0x1000, 0));
    credits->scroll_pos = 0.0f;
    credits->scroll_speed = 16.0f;
}
