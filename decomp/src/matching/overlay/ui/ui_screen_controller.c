/* Merged Pure-C TU: overlay/ui/ui_screen_controller (10 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"

#include "bfn_constants.h"
#include "n64_pad.h"
typedef enum ControllerScreenState {
    CTRL_SCREEN_FRAME_SLIDE   = 0,
    CTRL_SCREEN_INPUT         = 1,
    CTRL_SCREEN_PANEL_SLIDE   = 2,
    CTRL_SCREEN_ALPHA_TRANS   = 3,
    CTRL_SCREEN_PRESET_NEXT   = 4,
    CTRL_SCREEN_PRESET_PREV   = 5
} ControllerScreenState;

enum {
    CTRL_CALLOUT_COUNT      = 14,
    CTRL_LINKED_ACTION_MASK = 0xE00
};

typedef struct {
    u8 pad_00[0x18];
    f32 y;
    u8 pad_1C[0x34 - 0x1C];
    u8 alpha_alt;
    u8 pad_35[0x3B - 0x35];
} ControllerHudSprite;
typedef struct {
    u8 pad_00[0x808];
    u8 line_height;
} ControllerFontData;
typedef struct {
    u8 pad_00[0x24];
    F5_PTR_CELL(ControllerFontData) font_data;
} ControllerFont;
typedef struct {
    u8 pad_00[0x14];
    f32 pos_x;
    f32 pos_y;
    u8 pad_1c[0x0C];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad_2c[0x3C - 0x2C];
} ControllerLayerRec;
typedef struct {
    u8 pad_00[0x7C];
    u8 pending;
    u8 pad_7D[0x160 - 0x7D];
} ControllerElem;
typedef struct {
    F5_PTR_CELL(void) head;
    s32 aux_head;
    s32 text_head;
    s32 layer_head;
} ControllerCanvasCtx;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} ControllerVec3f;
typedef struct {
    u8 pad_00[0x14];
} ControllerLightPrefix;
typedef struct {
    u8 pad_00[0x14];
    ControllerVec3f dir;
    ControllerVec3f color;
} ControllerLight;
typedef struct ControllerRenderSub {
    u8 pad_00[0x10];
    F5_PTR_CELL(s32) light_cfg;
} ControllerRenderSub;
typedef struct ControllerMtxNode {
    F5_PTR_CELL(ControllerRenderSub) sub;
    f32 mtx[3][4];
} ControllerMtxNode;
typedef struct ControllerNode {
    F5_PTR_CELL(struct ControllerNode) next;
    u8 pad_04[8];
    F5_PTR_CELL(ControllerMtxNode) mtx_node;
} ControllerNode;
typedef struct {
    u8 pad_00[0x10];
    F5_PTR_CELL(ControllerNode) node;
    u8 pad_14[8];
    F5_PTR_CELL(ControllerMtxNode) mtx_node;
} ControllerNodeOwner;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} ControllerVec3;
typedef struct {
    ControllerVec3 v;
    u8 pad[0x34];
} ControllerVec3Pad;
typedef union {
    struct {
        u8 r, g, b, a;
    } c;
    u8 raw[4];
} ControllerColorRGBA;
typedef struct {
    s32 flags;
    s32 render_state;
    s32 tex_addr;
    s16 vtx0;
    s16 vtx1;
    s16 vtx2;
    s16 vtx3;
    ControllerColorRGBA color;
} ControllerPrim;
typedef struct {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 anchor_x;
    f32 anchor_y;
} ControllerTableEntry;
typedef union {
    F5_PTR_CELL(void) p;
    u8 b[4];
} ControllerPtrAlias;
typedef struct {
    u8 pad_00[0x20];
    f32 anchor_x;
    f32 anchor_y;
    f32 x1;
    f32 y1;
    f32 x0;
    f32 y0;
    u8 pad_38[0x0C];
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) list;
    f32 mtx[12];           /* 0x4C..0x7B */
    u8 pending[0x08];       /* 0x7C */
    s32 render_flags;
    s32 render_state;
    u8 pad_8C[0x04];
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 color_a;
    u8 pad_94[0x08];
    ControllerPtrAlias quad0_ptr;
    ControllerPtrAlias quad1_ptr;
    u8 pad_A4[0x1C];
    u8 quad0_storage[0x08];       /* 0xC0 */
    F5_PTR_CELL(ControllerPrim) prim;
    s32 prim_count;
    ControllerPrim prims[2]; /* 0xD0..0xFF */
    ControllerVec3 quad0[4]; /* 0x100..0x12F */
    ControllerVec3 quad1[4]; /* 0x130..0x15F */
} ControllerItem;
typedef struct {
    u16 id;
    u16 slot;
    s32 button_mask;
} ControllerMapEntry;
typedef struct ControllerFadeElem {
    u8 pad_00[0x38];
    F5_PTR_CELL(struct ControllerFadeElem) next;
    u8 pad_3c[0x93 - 0x3C];
    u8 alpha;
    u8 pad_94[0x160 - 0x94];
} ControllerFadeElem;
typedef struct {
    u8 pad_00[0x2B];
    u8 alpha;
} ControllerHudSpriteA;
typedef struct {
    u8 pad_00[0x2B];
    u8 alpha;
    u8 pad_2c[0x3C - 0x2C];
} ControllerHudLayer;
typedef struct {
    u8 pad_00[0x2B];
    u8 alpha;
} ControllerHudSpriteB;

extern u8 g_game_ctx[];
extern f32 g_frame_dt;
extern u8 g_controller_screen_cfg_a[];
extern u8 g_controller_screen_cfg_b[];
extern u8 g_controller_screen_cfg_c[];
extern u8 g_controller_color_table[];
extern F5_PTR_CELL(void) g_ui_fade_handle;
extern F5_PTR_CELL(ControllerFont) g_ui_primary_font;
extern f32 g_ui_delta_time;
extern s32 g_ui_initialized;
extern s32 g_controller_preset;
extern s32 g_controller_return_code;
extern f32 g_controller_fade_t;
extern f32 g_controller_transition_t;
extern u32 g_controller_model_a;
extern F5_PTR_CELL(ControllerElem) g_controller_items;
extern s32 g_controller_layer_cfg;
extern const char k_str_layer_d[];
extern ControllerVec3f g_controller_light_dir;
extern s32 g_controller_light_cfg;
extern ControllerColorRGBA g_controller_color;
extern ControllerTableEntry g_controller_table_entries[];
extern u16 k_ctrl_preset_mappings[][18];
extern u16 g_controller_binding_ids[];
extern u16 g_controller_binding_text_ids[];
extern ControllerMapEntry g_controller_binding_slots[];
extern const char k_str_controller[];
extern const char k_str_vrml_controller_controller[];
extern const char k_str_controller2p[];
extern const char k_str_vrml_controller2p_controller2p[];

extern void heap_free(void *);
extern void pad_records_pump(void);
extern void desc_chunk_list_append(void *);
extern void ring_cursor_zeroer(void);
extern void present_barrier_and_frame_record_drain(void);
extern void dc0_retry_wait(void);
extern void dl_ushort_table_ptr_set(void *);
extern s32 ui_layer_list_build_active_chain(void *, s32);
extern void hob_inst_destroy(void *);
extern f32 frame_timer_step_dt(void);
extern void pad_button_states_update(void);
extern void ui_screen_begin(s32, s32, s32, s32, s32, s32, void *, void *, void *, void *);
extern void ui_anim_begin_in(void);
extern s32 ui_anim_track_eval(s32, void *);
extern s32 ui_text_slots_build_list(void);
extern void ui_anim_begin_out(void);
extern void save_options_commit(void);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(s32);
extern void dl_segment_begin(void *);
extern void color_rgb_bytes_store(u8, u8, u8);
extern void ui_layer_place(s32, s32, s32, s32, s32, s32, s32, void *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void rot_matrix_angle_scaled_call(void *, f32);
extern void matrix_scale_init(void *, f32, f32, f32);
extern void rot_matrix_angle_fill(void *, f32);
extern void vec3_normalize(ControllerVec3f *);
extern void c_memcpy(void *, void *, s32);
extern void mtx34_transform_point(void *, ControllerVec3f *, ControllerVec3f *);
extern f32 __sinf(f32);
extern void sprintf(char *, const char *, ...);
extern ControllerNode *hob_inst_find_node_by_name(void *, char *, void *);
extern f32 math_ease_in_out_quad(f32);
extern void *heap_alloc(s32, s32);
extern void mem_zero_dcache(void *, s32);
extern void node_pending_pair_clear(void *);
extern void record_emit_driver(void *);
extern void vec3_cross(ControllerVec3 *, ControllerVec3 *, ControllerVec3 *);
extern char *name_table_entry_walk(char *, const char *);
extern s32 strlen(const char *);
extern u32 input_pressed_buttons(s32);
extern void ui_sfx_select(void);
extern void ui_sfx_back(void);
extern s32 hob_model_load();
extern u32 hob_model_find();
extern u32 hob_inst_create();
void ui_screen_controller_layer_init(void);
void ui_screen_controller_model_update(f32 fade_t, f32 transition_t);
void *ui_screen_controller_items_init(void);
void ui_screen_controller_bindings_update(char binding_labels[][0x160], u8 preset_idx);
void ui_screen_controller_fade_nodes(ControllerFadeElem *elems, f32 fade_t);
void ui_screen_controller_input(s32 *state_out);
void ui_screen_controller_alpha_update(f32 alpha);
void ui_screen_controller_text_init(void);
void ui_screen_controller_models_load(void);

extern struct {
    u8 pad_00[0x290];
    f32 line_scale;
} g_controller_font_cfg;

extern void *string_table_get(s32);
extern void ui_text_layout(s32, void *, f32, s32);
extern u8 g_ui_canvas_ctx[];
extern F5Ptr32 g_ui_layer_pool;
extern F5Ptr32 g_ui_text_slots;
extern F5Ptr32 g_controller_model_b;

s32 ui_screen_controller_run(void) {

    s32 done;
    f32 fade_alpha;
    s32 state;
    f32 back_alpha;
    s32 i;
    f32 half_transition_t;
    ControllerElem *elems;

    ui_screen_begin(1, 0x33, 7, 0x12, 7, 7, g_controller_screen_cfg_a, &g_controller_font_cfg, g_controller_screen_cfg_b, g_controller_screen_cfg_c);
    done = 0;
    ui_screen_controller_text_init();
    ui_screen_controller_layer_init();
    ui_screen_controller_models_load();
    ui_anim_begin_in();
    elems = ui_screen_controller_items_init();
    F5_PTR_SET(g_controller_items, ControllerElem, elems);
    state = CTRL_SCREEN_FRAME_SLIDE;
    g_controller_fade_t = 0.0f;
    g_frame_dt = 0.0f;
    g_controller_preset = g_game_ctx[1];
    ui_screen_controller_bindings_update(elems, g_controller_preset);

    while (1) {
        g_ui_delta_time = frame_timer_step_dt();
        g_frame_dt += g_ui_delta_time;
        pad_records_pump();
        pad_button_states_update();
        F5_PTR_SET(((ControllerCanvasCtx *)g_ui_canvas_ctx)->head, void, NULL);
        switch (state) {
        case CTRL_SCREEN_FRAME_SLIDE:
            if (ui_anim_track_eval(0, &F5_PTR(ControllerLayerRec, g_ui_layer_pool)[1].pos_x) != 0) {
                if (g_ui_initialized != 0) {
                    state = CTRL_SCREEN_PANEL_SLIDE;
                } else {
                    done = 1;
                }
            }
            break;
        case CTRL_SCREEN_PANEL_SLIDE:
            ui_anim_track_eval(3, &F5_PTR(ControllerLayerRec, g_ui_layer_pool)[4].pos_x);
            ui_anim_track_eval(4, &F5_PTR(ControllerLayerRec, g_ui_layer_pool)[5].pos_x);
            ui_anim_track_eval(1, &F5_PTR(ControllerLayerRec, g_ui_layer_pool)[2].pos_x);
            if (ui_anim_track_eval(2, &F5_PTR(ControllerLayerRec, g_ui_layer_pool)[3].pos_x) != 0) {
                dl_ushort_table_ptr_set(g_controller_color_table);
                state = CTRL_SCREEN_ALPHA_TRANS;
            }
            break;
        case CTRL_SCREEN_ALPHA_TRANS:
            if (ui_anim_track_eval(5, &fade_alpha) != 0) {
                if (g_ui_initialized != 0) {
                    ui_anim_begin_out();
                    state = CTRL_SCREEN_INPUT;
                } else {
                    dl_ushort_table_ptr_set(NULL);
                    state = CTRL_SCREEN_FRAME_SLIDE;
                }
            }
            g_controller_fade_t = fade_alpha / 255.0f;
            ui_screen_controller_alpha_update(fade_alpha);
            break;
        case CTRL_SCREEN_PRESET_NEXT:
            g_controller_transition_t += g_ui_delta_time;
            if (g_controller_transition_t > 1.0f) {
                g_controller_transition_t = 1.0f;
                state = CTRL_SCREEN_INPUT;
            }
            if (g_controller_transition_t > 0.5f && g_game_ctx[1] != g_controller_preset) {
                g_game_ctx[1] = g_controller_preset;
                ui_screen_controller_bindings_update(F5_PTR_GET(g_controller_items, ControllerElem), g_controller_preset);
            }
            break;
        case CTRL_SCREEN_PRESET_PREV:
            g_controller_transition_t -= g_ui_delta_time;
            if (g_controller_transition_t < 0.0f) {
                g_controller_transition_t = 0.0f;
                state = CTRL_SCREEN_INPUT;
            }
            if (g_controller_transition_t < 0.5f && g_game_ctx[1] != g_controller_preset) {
                g_game_ctx[1] = g_controller_preset;
                ui_screen_controller_bindings_update(F5_PTR_GET(g_controller_items, ControllerElem), g_controller_preset);
            }
            break;
        case CTRL_SCREEN_INPUT:
            ui_screen_controller_input(&state);
            break;
        }
        if (state != CTRL_SCREEN_FRAME_SLIDE && state != CTRL_SCREEN_PANEL_SLIDE && state != CTRL_SCREEN_ALPHA_TRANS) {
            ui_anim_track_eval(6, &back_alpha);
            ui_text_layout(0x10, string_table_get(0xE5), 1.2f, -1);
            F5_PTR_AT(ControllerHudSprite, g_ui_text_slots, 0x10)->alpha_alt = (u32)back_alpha;
            F5_PTR_AT(ControllerHudSprite, g_ui_text_slots, 0x10)->y += (f32)(F5_PTR_GET(F5_PTR_GET(g_ui_primary_font, ControllerFont)->font_data, ControllerFontData)->line_height - 6) * 0.5f * g_controller_font_cfg.line_scale * 0.20000005f;
        }
        if (done != 0) {
            break;
        }
        dc0_retry_wait();
        ((ControllerCanvasCtx *)g_ui_canvas_ctx)->layer_head = ui_layer_list_build_active_chain(F5_PTR_GET(g_ui_fade_handle, void), -1);
        ((ControllerCanvasCtx *)g_ui_canvas_ctx)->text_head = ui_text_slots_build_list();
        if (g_controller_transition_t > 0.5f) {
            half_transition_t = 1.0f - g_controller_transition_t;
        } else {
            half_transition_t = g_controller_transition_t;
        }
        if (g_controller_fade_t > 0.025f) {
            ui_screen_controller_fade_nodes(F5_PTR_GET(g_controller_items, ControllerElem), g_controller_fade_t * (1.0f - (2.0f * half_transition_t)));
            ui_screen_controller_model_update(g_controller_fade_t, g_controller_transition_t);
        } else {
            ui_screen_controller_fade_nodes(F5_PTR_GET(g_controller_items, ControllerElem), 0.0f);
        }
        ring_cursor_zeroer();
        dl_segment_begin(((ControllerCanvasCtx *)g_ui_canvas_ctx));
        dl_frame_seal();
        frame_post_seal_gc(0xFF);
    }

    present_barrier_and_frame_record_drain();
    for (i = CTRL_CALLOUT_COUNT - 1; i >= 0; i--) {
        desc_chunk_list_append(&F5_PTR_GET(g_controller_items, ControllerElem)[i].pending);
    }
    heap_free(F5_PTR_GET(g_controller_items, ControllerElem));
    hob_inst_destroy(F5_PTR(void, g_controller_model_b));
    hob_inst_destroy(F5_PTR(void, g_controller_model_a));
    save_options_commit();
    return g_controller_return_code;
}

const char k_str_controller[12] = "controller";
const char k_str_vrml_controller_controller[28] = "vrml/controller/controller";
const char k_str_controller2p[16] = "controller2p";
const char k_str_vrml_controller2p_controller2p[32] = "vrml/controller2p/controller2p";
const char k_str_layer_d[12] = "layer_%d";

void ui_screen_controller_layer_init(void) {

    ui_layer_place(0, 4, 0, 0, 9, 3, 0x02400000, NULL);
    color_rgb_bytes_store(g_controller_color_table[8], g_controller_color_table[9], g_controller_color_table[10]);
    ui_layer_place(1, 0, 1, 0xFF, 1, 1, 0x02400003, NULL);
    F5_PTR(ControllerLayerRec, g_ui_layer_pool)[1].r = 0;
    F5_PTR(ControllerLayerRec, g_ui_layer_pool)[1].g = 0;
    F5_PTR(ControllerLayerRec, g_ui_layer_pool)[1].b = 0;
    F5_PTR(ControllerLayerRec, g_ui_layer_pool)[1].a = 0xFF;
    ui_layer_place(2, 1, 2, 0x28, 1, 7, 0x02400000, NULL);
    ui_layer_place(3, 1, 3, 0x28, 1, 7, 0x02402000, NULL);
    ui_layer_place(4, 2, 4, 0x28, 4, 1, 0x02402000, NULL);
    ui_layer_place(5, 2, 5, 0x28, 4, 1, 0x02404000, NULL);
    ui_layer_place(6, 3, 6, 0xA, 1, 1, 0x02401013, &g_controller_layer_cfg);
    F5_PTR(ControllerLayerRec, g_ui_layer_pool)[6].r = 0xFF;
    F5_PTR(ControllerLayerRec, g_ui_layer_pool)[6].g = 0xFF;
    F5_PTR(ControllerLayerRec, g_ui_layer_pool)[6].b = 0xFF;
    F5_PTR(ControllerLayerRec, g_ui_layer_pool)[6].a = 0;
}

void ui_screen_controller_model_update(f32 fade_t, f32 transition_t) {

    char node_name[0x40];
    f32 model_mtx[4][4];

    if (fade_t > 0.05f) {
        f32 base_scale = fade_t * 0.75f * 0.8f;
        f32 pulse_scale;
        u8 i;
        ControllerLight *light;

        matrix_scale_init(model_mtx, base_scale, base_scale, base_scale);
        pulse_scale = math_ease_in_out_quad(transition_t);
        if (pulse_scale > 0.5f) {
            pulse_scale = 1.0f - pulse_scale;
        }
        pulse_scale = 1.0f - (pulse_scale / 1.4f);
        matrix_scale_mul(model_mtx, pulse_scale, pulse_scale, pulse_scale);
        sincos_rotate_buffer_scaled(model_mtx, (__sinf(g_frame_dt / 29.0f) * 3.5f) + 90.0f);
        rot_matrix_angle_neg_call(model_mtx, __sinf(g_frame_dt / 37.0f) * 3.5f);
        rot_matrix_angle_scaled_call(model_mtx, math_ease_in_out_quad(fade_t) * 360.0f);
        rot_matrix_angle_scaled_call(model_mtx, math_ease_in_out_quad(transition_t) * 360.0f);
        vec3_add_inplace(model_mtx, 0.0f, 0.5f, 15.0f);
        for (i = 0; i < 5; i++) {
            ControllerNode *layer_node;

            sprintf(node_name, k_str_layer_d, 4 - i);
            layer_node = hob_inst_find_node_by_name(F5_PTR(void, g_controller_model_a), node_name, 0);
            c_memcpy(F5_PTR_GET(layer_node->mtx_node, ControllerMtxNode)->mtx, model_mtx, 0x30);
            F5_PTR_SET(layer_node->next, struct ControllerNode, F5_PTR_GET(((ControllerCanvasCtx *)g_ui_canvas_ctx)->head, ControllerNode));
            F5_PTR_SET(((ControllerCanvasCtx *)g_ui_canvas_ctx)->head, void, layer_node);
            F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(layer_node->mtx_node, ControllerMtxNode)->sub, ControllerRenderSub)->light_cfg, s32, &g_controller_light_cfg);
        }
        F5_PTR_SET(F5_PTR(ControllerNodeOwner, g_controller_model_b)->node, ControllerNode, F5_PTR_GET(((ControllerCanvasCtx *)g_ui_canvas_ctx)->head, ControllerNode));
        F5_PTR_SET(((ControllerCanvasCtx *)g_ui_canvas_ctx)->head, void, &F5_PTR(ControllerNodeOwner, g_controller_model_b)->node);
        c_memcpy(F5_PTR_GET(F5_PTR(ControllerNodeOwner, g_controller_model_b)->mtx_node, ControllerMtxNode)->mtx, model_mtx, 0x30);
        g_controller_light_dir.x = 0.0f;
        g_controller_light_dir.z = 0.0f;
        g_controller_light_dir.y = 1.0f;
        rot_matrix_angle_fill(model_mtx, __sinf(g_frame_dt) * 60.0f);
        mtx34_transform_point(model_mtx, &g_controller_light_dir, &g_controller_light_dir);
        light = (ControllerLight *)(((ControllerLightPrefix *)&g_controller_light_dir) - 1);
        light->dir.z = 0.5f;
        light->color.y = (__sinf(g_frame_dt) * 0.1f) + 0.85f;
        light->color.z = (__sinf(g_frame_dt) * 0.2f) + 0.75f;
        vec3_normalize(&g_controller_light_dir);
    }
}

void *ui_screen_controller_items_init(void) {
    ControllerVec3Pad perp;
    ControllerVec3Pad dir;
    ControllerVec3Pad zaxis;
    ControllerVec3Pad start_pt;
    ControllerVec3Pad end_pt;
    ControllerItem *items;
    ControllerItem *it;
    u32 i;
    u32 j;

    items = heap_alloc(sizeof(ControllerItem) * CTRL_CALLOUT_COUNT, 0);
    mem_zero_dcache(items, sizeof(ControllerItem) * CTRL_CALLOUT_COUNT);

    it = items;
    for (i = 0; i < CTRL_CALLOUT_COUNT; it++, i++) {
        ControllerVec3 *q0;
        ControllerVec3 *q1;
        ControllerPrim *pr;

        F5_PTR_SET(it->list, void, it->pending);
        F5_PTR_SET(it->next, void, &it->list);
        node_pending_pair_clear(it->pending);
        q0 = it->quad0;
        F5_PTR_SET(it->quad0_ptr.p, void, it->quad0_storage);
        F5_PTR_SET(it->quad1_ptr.p, void, q0);
        it->color_r = 0xFF;
        it->color_g = 0xFF;
        it->color_b = 0xFF;
        it->color_a = 0;

        it->x0 = g_controller_table_entries[i].x0;
        it->y0 = g_controller_table_entries[i].y0 - 224.0f + 64.0f;
        it->x1 = g_controller_table_entries[i].x1;
        it->y1 = g_controller_table_entries[i].y1;
        it->anchor_x = g_controller_table_entries[i].anchor_x;
        it->anchor_y = g_controller_table_entries[i].anchor_y;

        start_pt.v.x = it->anchor_x;
        start_pt.v.y = it->anchor_y;
        start_pt.v.z = 0.0f;

        end_pt.v.x = it->x0 * 0.015625f + it->x1;
        end_pt.v.y = it->y0 * 0.03125f + it->y1;
        end_pt.v.z = 0.0f;

        it->render_flags = 0x360001;
        it->render_state = 0x11;
        F5_PTR_SET(it->prim, ControllerPrim, it->prims);
        it->prim_count = 2;

        dir.v.z = end_pt.v.z - start_pt.v.z;
        dir.v.x = (end_pt.v.x - start_pt.v.x) * 0.28531203f;
        dir.v.y = (end_pt.v.y - start_pt.v.y) * 0.114199996f;
        vec3_normalize(&dir.v);

        zaxis.v.x = 0.0f;
        zaxis.v.y = 0.0f;
        zaxis.v.z = 1.0f;
        vec3_cross(&perp.v, &dir.v, &zaxis.v);

        perp.v.x *= 0.005f;
        perp.v.y *= 0.005f;
        perp.v.z *= 0.005f;
        perp.v.x /= 0.28531203f;
        perp.v.y /= 0.114199996f;

        q1 = it->quad1;
        q1[0].x = start_pt.v.x - perp.v.x;
        q1[0].y = start_pt.v.y - perp.v.y;
        q1[1].x = start_pt.v.x + perp.v.x;
        q1[1].y = start_pt.v.y + perp.v.y;
        q1[2].x = end_pt.v.x - perp.v.x;
        q1[2].y = end_pt.v.y - perp.v.y;
        q1[3].x = end_pt.v.x + perp.v.x;
        q1[3].y = end_pt.v.y + perp.v.y;

        q0[0].x = it->anchor_x - 0.04f;
        q0[0].y = it->anchor_y - 0.08f;
        q0[1].x = it->anchor_x + 0.04f;
        q0[1].y = it->anchor_y - 0.08f;
        q0[2].x = it->anchor_x - 0.04f;
        q0[2].y = it->anchor_y + 0.08f;
        q0[3].x = it->anchor_x + 0.04f;
        q0[3].y = it->anchor_y + 0.08f;

        matrix_scale_init(it->mtx, 0.28531203f, 0.114199996f, 1.0f);
        vec3_add_inplace(it->mtx, 0.0f, 1.0f / 12.0f, 2.41421f);

        pr = it->prims;
        for (j = 0; j < 2; j++) {
            pr[j].flags = 0x88;
            pr[j].render_state = 0x060C5000;
            pr[j].tex_addr = 0;
            pr[j].vtx0 = j * 4 + 2;
            pr[j].vtx1 = j * 4 + 3;
            pr[j].vtx2 = j * 4 + 1;
            pr[j].vtx3 = j * 4;
            pr[j].color.c = g_controller_color.c;
        }
        record_emit_driver(it->pending);
    }

    return items;
}

void ui_screen_controller_bindings_update(char binding_labels[][0x160], u8 preset_idx) {

    u32 seen[14];
    char buf[0x40];
    u32 i;
    u16 action_id;

    mem_zero_dcache(seen, sizeof(seen));
    for (i = 0; i < 14; i++) {
        binding_labels[i][0] = 0;
    }

    i = 0;
    while ((action_id = g_controller_binding_ids[i++]) != INVALID_IDX_U16) {
        u16 slot = INVALID_IDX_U16;
        u32 j;
        for (j = 0; j < 14; j++) {
            if (g_controller_binding_slots[j].button_mask == k_ctrl_preset_mappings[preset_idx][action_id]) {
                slot = g_controller_binding_slots[j].slot;
                break;
            }
        }
        if (((1 << action_id) & seen[slot]) == 0) {
            s32 len = strlen(binding_labels[slot]);
            if (len != 0) {
                binding_labels[slot][len] = ',';
                len++;
            }
            name_table_entry_walk(&binding_labels[slot][len], string_table_get(g_controller_binding_text_ids[action_id]));
            seen[slot] |= (1 << action_id);
            if ((CTRL_LINKED_ACTION_MASK >> action_id) & 1) {
                seen[slot] |= CTRL_LINKED_ACTION_MASK;
            }
        }
    }

    ui_text_layout(1, binding_labels[0], 1.0f, -1);
    for (i = 1; i < 14; i++) {
        ui_text_layout(i + 1, binding_labels[i], 1.0f, 1);
    }
    sprintf(buf, "%s %c", string_table_get(0xFF), preset_idx + 'A');
    ui_text_layout(15, buf, 1.0f, -1);
}

void ui_screen_controller_fade_nodes(ControllerFadeElem *elems, f32 fade_t) {

    u8 callout_alpha = (u32)(math_ease_in_out_quad(fade_t) * 0.35f * 255.0f);
    u32 i;

    if (fade_t > 0.05f) {
        for (i = 0; i < CTRL_CALLOUT_COUNT; i++) {
            elems[i].alpha = callout_alpha;
            F5_PTR_SET(elems[i].next, struct ControllerFadeElem, F5_PTR_GET(((ControllerCanvasCtx *)g_ui_canvas_ctx)->head, ControllerFadeElem));
            F5_PTR_SET(((ControllerCanvasCtx *)g_ui_canvas_ctx)->head, void, &elems[i].next);
        }
    }
    F5_PTR_AT(ControllerHudSpriteA, g_ui_text_slots, 15)->alpha = (u32)(fade_t * 255.0f);
    F5_PTR_AT(ControllerHudSpriteA, g_ui_text_slots, 1)->alpha = (u32)(fade_t * 255.0f);
}

void ui_screen_controller_input(s32 *state_out) {
    if (input_pressed_buttons(0) & F5_PAD_ACCEPT_ANY) {
        ui_sfx_select();
        g_controller_return_code = 0;
        *state_out = CTRL_SCREEN_ALPHA_TRANS;
    } else if (input_pressed_buttons(0) & F5_PAD_LEFT_ANY) {
        ui_sfx_back();
        g_controller_preset = (g_controller_preset + 3) & 3;
        g_controller_transition_t = 1.0f;
        *state_out = CTRL_SCREEN_PRESET_PREV;
    } else if (input_pressed_buttons(0) & F5_PAD_RIGHT_ANY) {
        ui_sfx_back();
        g_controller_transition_t = 0.0f;
        g_controller_preset = (g_controller_preset + 1) & 3;
        *state_out = CTRL_SCREEN_PRESET_NEXT;
    }
}

void ui_screen_controller_alpha_update(f32 alpha) {

    F5_PTR_AT(ControllerHudSpriteB, g_ui_text_slots, 17)->alpha = (u32)alpha;
    F5_PTR_AT(ControllerHudSpriteB, g_ui_text_slots, 15)->alpha = (u32)alpha;
    F5_PTR_AT(ControllerHudSpriteB, g_ui_text_slots, 16)->alpha = (u32)alpha;
    F5_PTR(ControllerHudLayer, g_ui_layer_pool)[6].alpha = (u32)alpha;
}

void ui_screen_controller_text_init(void) {

    ui_text_layout(0, string_table_get(0xE3), 1.0f, -1);
    ui_text_layout(0x11, string_table_get(0xE9), 1.0f, -1);
    ui_text_layout(0x10, string_table_get(0xE5), 1.0f, -1);
    F5_PTR_AT(ControllerHudSpriteB, g_ui_text_slots, 0x10)->alpha = 0;
}

void ui_screen_controller_models_load(void) {

    if (hob_model_find(&k_str_controller) == 0) {
        hob_model_load(&k_str_vrml_controller_controller, 0, 1, 0x01260008, 0x100000, 0, 0);
    }
    if (hob_model_find(&k_str_controller2p) == 0) {
        hob_model_load(&k_str_vrml_controller2p_controller2p, 0, 1, 0x960008, 0, 0, 0);
    }
    g_controller_model_a = hob_inst_create(&k_str_controller, 0);
    g_controller_model_b = hob_inst_create(&k_str_controller2p, 0);
}
