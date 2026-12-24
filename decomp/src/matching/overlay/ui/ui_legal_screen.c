#include "types.h"
#include "f5_shared_types.h"

typedef enum LegalScreenState {
    LEGAL_STATE_DELAY_IN = 0,
    LEGAL_STATE_FADE_IN  = 1,
    LEGAL_STATE_HOLD     = 2,
    LEGAL_STATE_FADE_OUT = 3
} LegalScreenState;

typedef struct {
    u8 pad_00[0x28];
    u8 color[4];
    u8 pad_2C[0x10];
} TextRec; /* sizeof == 0x3C */

typedef struct {
    u8 pad_00[0x14];
    u32 recs;
} TextGroup;

typedef struct {
    F5_PTR_CELL(void) next;
    u8 pad_04[0x0C];
    u32 node_next;
    u8 pad_14[0x08];
    F5_PTR_CELL(f32) mtx_node;
} ModelObj;

typedef struct {
    F5_PTR_CELL(void) head;
    u32 aux_head;
    F5_PTR_CELL(void) text_head;
    F5_PTR_CELL(void) layer_head;
} LegalRenderPacket;

extern void ui_screen_begin(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void *fade_record_create(s32);
extern void font_bank_init(void *, s32, s32, s32);
extern void font_bank_register_layers(s32, s32);
extern void font_set_layout_params(u8, s16, s16);
extern s32 font_slot_set_string(u16, const char *, u16, f32, f32);
extern void font_slot_set_color(u16, u16, s32, void *);
extern void hob_model_load(const char *, s32, s32, s32, s32, s32, s32);
extern ModelObj *hob_inst_create(const char *, s32);
extern f32 frame_timer_step_dt(void);
extern void pad_records_pump(void);
extern void pad_button_states_update(void);
extern f32 sinf(f32);
extern f32 math_ease_in_out_quad(f32);
extern void matrix_scale_init(f32 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(f32 *, f32);
extern void rot_matrix_angle_neg_call(f32 *, f32);
extern void vec3_add_inplace(f32 *, f32, f32, f32);
extern void dc0_retry_wait(void);
extern void ring_cursor_zeroer(void);
extern void *ui_text_slots_build_list(void);
extern void *ui_layer_list_build_active_chain(void *, s32);
extern void dl_segment_begin(void *);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(s32);
extern void ui_screen_end(void);

extern u8 g_game_ctx[];
extern f32 g_frame_dt;
extern F5_PTR_CELL(TextGroup) g_font_banks[4];
extern u8 g_options_color_a[];
typedef struct {
    u8 r, g, b, a;
} ColorRGBA;
extern ColorRGBA g_controller_color;
extern F5_PTR_CELL(const char) k_legal_screen_strings[12];
extern F5_PTR_CELL(void) g_ui_canvas_ctx[4];

#define set_text_ch(g, idx, ch, val) \
    { \
        u8 *_p = &((TextRec *)F5_PTR_GET(g_font_banks[g], TextGroup)->recs)[idx].color[ch]; \
        u32 _v = (val); \
        if (_v >= 0x100U) { \
            _v = 0xFFU; \
        } \
        *_p = _v; \
    }
#define set_text_r(g, idx, val) \
    { \
        u8 *_c = ((TextRec *)((idx) * sizeof(TextRec) + F5_PTR_GET(g_font_banks[g], TextGroup)->recs))->color; \
        u32 _v = (val); \
        if (_v >= 0x100U) { \
            _v = 0xFFU; \
        } \
        _c[0] = _v; \
    }
#define set_text_g(g, idx, val) \
    { \
        u8 *_c = ((TextRec *)((idx) * sizeof(TextRec) + F5_PTR_GET(g_font_banks[g], TextGroup)->recs))->color; \
        u32 _v = (val); \
        if (_v >= 0x100U) { \
            _v = 0xFFU; \
        } \
        _c[1] = _v; \
    }
#define set_text_b(g, idx, val) \
    { \
        u8 *_c = ((TextRec *)((idx) * sizeof(TextRec) + F5_PTR_GET(g_font_banks[g], TextGroup)->recs))->color; \
        u32 _v = (val); \
        if (_v >= 0x100U) { \
            _v = 0xFFU; \
        } \
        _c[2] = _v; \
    }

void ui_legal_screen_run(void) {
    s32 y_pos[12] = { -30, -2, 35, 52, 69, 99, 116, 133, 150, 186, 203, 343 };
    void *text_ctx;
    s32 has_pak;
    s32 y_off;
    s32 i;
    ModelObj *obj;
    s32 done;
    s32 state;
    f32 alpha;
    f32 damp;
    f32 timer;

    ui_screen_begin(0, -1, 0, 0, 0, 0, 0, 0, 0, 0);
    text_ctx = fade_record_create(0xC);
    font_bank_init(text_ctx, 1, 0xA, 0x96);
    font_bank_init(text_ctx, 2, 2, 0x96);
    font_bank_register_layers(1, 0x14);
    font_bank_register_layers(2, 0x14);

    has_pak = g_game_ctx[0xF] != 0;
    y_off = has_pak ? 0x93 : 0x54;

    font_set_layout_params(2, 0x280, 0);
    font_slot_set_string(2, F5_PTR_GET(k_legal_screen_strings[0], const char), 0, -320.0f, (f32)(y_pos[0] - y_off));
    set_text_ch(2, 0, 0, g_controller_color.r);
    set_text_ch(2, 0, 1, g_controller_color.g);
    set_text_ch(2, 0, 2, g_controller_color.b);

    font_slot_set_string(2, F5_PTR_GET(k_legal_screen_strings[1], const char), 1, -320.0f, (f32)(y_pos[1] - y_off));
    set_text_ch(2, 1, 0, g_controller_color.r);
    set_text_ch(2, 1, 1, g_controller_color.g);
    set_text_ch(2, 1, 2, g_controller_color.b);

    for (i = 0; i < 10; i++) {
        font_slot_set_string(1, F5_PTR_GET(k_legal_screen_strings[i + 2], const char), (u16)i, -320.0f, (f32)(y_pos[i + 2] - y_off));
        set_text_r(1, i, g_controller_color.r);
        set_text_g(1, i, g_controller_color.g);
        set_text_b(1, i, g_controller_color.b);
        font_slot_set_color(1, (u16)i, 1, g_options_color_a);
    }

    if (!has_pak) {
        font_slot_set_string(1, "", 9, 0.0f, 0.0f);
    }

    hob_model_load("vrml/mempak/mempak", 0, 0, 0x960008, 0, 0, 0);
    obj = hob_inst_create("mempak", 0);

    done = 0;
    state = 0;
    alpha = 0.0f;
    damp = 1.0f;
    timer = 0.0f;

    while (1) {
        f32 dt = frame_timer_step_dt();
        pad_records_pump();
        pad_button_states_update();
        F5_PTR_SET(g_ui_canvas_ctx[0], void, 0);
        g_frame_dt += dt;

        switch (state) {
        case LEGAL_STATE_DELAY_IN:
            timer += dt;
            if (timer > 1.5f) {
                state = 1;
                timer = 0.0f;
                g_frame_dt = 0.0f;
            }
            break;
        case LEGAL_STATE_FADE_IN:
            alpha += 2.0f * dt;
            if (alpha > 1.0f) {
                alpha = 1.0f;
            }
            if (alpha == 1.0f) {
                state = 2;
            }
            break;
        case LEGAL_STATE_HOLD:
            timer += dt;
            if (timer > 4.5f) {
                timer = 4.5f;
                state = 3;
            }
            break;
        case LEGAL_STATE_FADE_OUT:
            alpha -= 2.0f * dt;
            if (alpha < 0.0f) {
                alpha = 0.0f;
            }
            if (alpha == 0.0f) {
                done = 1;
            }
            break;
        }

        if (state >= 2 && has_pak) {
            f32 scale = (sinf(g_frame_dt * 10.0f) * damp * 0.3f) + 1.0f;
            if (g_frame_dt > 1.0f) {
                damp -= 2.0f * dt;
                if (damp < 0.0f) {
                    damp = 0.0f;
                }
            }
            if (g_frame_dt >= 0.5f && g_frame_dt <= 1.0f) {
                scale *= (math_ease_in_out_quad(2.0f * (g_frame_dt - 0.5f)) * 0.95f) + 0.05f;
            }
            if (state == 3) {
                scale *= alpha;
            }
            scale *= 0.018f;
            if (scale > 0.005f) {
                f32 *mtx = F5_PTR_GET(obj->mtx_node, f32) + 1;
                void *prev;
                matrix_scale_init(mtx, scale, scale, scale);
                sincos_rotate_buffer_scaled(mtx, -5.0f);
                rot_matrix_angle_neg_call(mtx, (sinf(g_frame_dt * 1.2f) * 45.0f) + 180.0f);
                vec3_add_inplace(mtx, 0.0f, 0.52f, 2.41421f);
                obj->node_next = (u32)F5_PTR_GET(g_ui_canvas_ctx[0], void);
                F5_PTR_SET(g_ui_canvas_ctx[0], void, &obj->node_next);
            }
        }

        if (done) {
            break;
        }

        dc0_retry_wait();
        ring_cursor_zeroer();
        F5_PTR_SET(g_ui_canvas_ctx[2], void, ui_text_slots_build_list());
        F5_PTR_SET(g_ui_canvas_ctx[3], void, ui_layer_list_build_active_chain(text_ctx, (s32)(alpha * 255.0f)));
        dl_segment_begin(g_ui_canvas_ctx);
        dl_frame_seal();
        frame_post_seal_gc(0xFF);
    }

    ui_screen_end();
}
