/* Merged Pure-C TU: overlay/ui/ui_screen_main (6 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "n64_pad.h"
#include "f5_shared_types.h"

#define MAIN_QUAD_RENDER_FLAGS 0x00160000
#define MAIN_QUAD_PRIM_FLAGS   0x8E
#define MAIN_QUAD_RENDER_STATE 0x0A0C9005

typedef enum MainMenuState {
    MAIN_MENU_WIPE_SLIDE         = 0,
    MAIN_MENU_SLIDE_VERT_BARS    = 1,
    MAIN_MENU_SLIDE_HORIZ_STRIPS = 2,
    MAIN_MENU_SLIDE_SIDE_FRAMES  = 3,
    MAIN_MENU_FADE_PANEL         = 4,
    MAIN_MENU_REVEAL_FRAME       = 5,
    MAIN_MENU_REVEAL_TABS        = 6,
    MAIN_MENU_FADE_TEXT          = 7,
    MAIN_MENU_BADGE_INTRO        = 8,
    MAIN_MENU_BADGE_FLIP_PLAY    = 9,
    MAIN_MENU_BADGE_FLIP_OPTIONS = 10,
    MAIN_MENU_IDLE_INPUT         = 11,
    MAIN_MENU_EXIT_FADE          = 12
} MainMenuState;

typedef enum MainMenuChoice {
    MAIN_MENU_CHOICE_PLAY    = 0,
    MAIN_MENU_CHOICE_OPTIONS = 1
} MainMenuChoice;

typedef enum MainMenuLayerFlags {
    MAIN_LAYER_FLAG_REVERSE = 0x200,
    MAIN_TILE_FLAG_ALT_A    = 0x4000,
    MAIN_TILE_FLAG_ALT_B    = 0x8000,
    MAIN_TILE_FLAG_ALT_AB   = 0xC000
} MainMenuLayerFlags;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} ColorRGBA;
typedef struct {
    u8 pad00[0x14];
    f32 pos_x;
    f32 pos_y;
    u8 pad1C[0x0C];
    ColorRGBA color;
    ColorRGBA colors_2c[3];
    u8 pad38[4];
} BfLayerRec;
typedef struct {
    u8 pad00[0xBC];
    u16 string_index;
} UiMainStringCfg;
typedef struct {
    u16 layer_flags;
    u16 layer_aux_flags;
} UiMainLayerFlags;
typedef struct {
    s32 canvas_head;
    s32 canvas_aux_head;
    s32 canvas_text_head;
    s32 canvas_layer_head;
} UiCanvasCtx;
typedef struct {
    u8 pad00[0xBF];
    u8 quad_alpha;
} UiMainQuadState;
typedef struct UiMainLayerRecA {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 pos_y;
    /* 0x1C */ u8 pad_1c[0xC];
    /* 0x28 */ F5ColorRGBA color;
    /* 0x2C */ F5ColorRGBA colors_2c[3];
    /* 0x38 */ u8 pad_38[0x4];
} UiMainLayerRecA;
typedef struct UiMainFontData {
    /* 0x000 */ u8 pad_00[0x808];
    /* 0x808 */ u8 font_line_height;
} UiMainFontData;
typedef struct UiMainFont {
    /* 0x00 */ u8 pad_00[0x24];
               F5_PTR_CELL(UiMainFontData) font_data;
} UiMainFont;
typedef struct UiMainAnimEntry {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 anim_scale;
    /* 0x14 */ u8 pad_14[0x14];
} UiMainAnimEntry;
typedef struct UiMainLayerRecB {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ F5ColorRGBA color;
    /* 0x2C */ F5ColorRGBA colors_2c[3];
    /* 0x38 */ u8 pad_38[0x4];
} UiMainLayerRecB;
typedef struct 
{
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} UiMainQuadVtx;
typedef struct 
{
    s32 quad_flags;
    s32 quad_render_state;
    s32 quad_tex_addr;
    s16 vtx0;
    s16 vtx1;
    s16 vtx2;
    s16 vtx3;
    s16 uv[8];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} UiMainQuadPrim;
typedef struct 
{
    u8 pad_00[0x0C];
    F5_PTR_CELL(void) quad_next;
    F5_PTR_CELL(void) quad_list;
    u8 pad_14[0x30];
    u8 quad_pending[0x08];
    s32 quad_render_flags;
    u8 pad_50[0x14];
    F5_PTR_CELL(void) quad_vtx_list;
    F5_PTR_CELL(void) quad_vtx_head;
    u8 pad_6C[0x1C];
    u8 quad_vtx_tail[0x08];
    F5_PTR_CELL(void) quad_prim;
    s32 quad_prim_count;
    UiMainQuadPrim quad;
    UiMainQuadVtx vtx[4];
} UiMainQuadObj;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} UiMainVec3;
typedef struct {
    UiMainVec3 v;
    u8 pad[0x34];
} UiMainVec3Pad;
typedef struct UiMainRenderNode {
    F5_PTR_CELL(struct UiMainRenderNode) next;
    u8 pad_04[0x10];
    f32 mtx[16];
    u8 pad_54[0x4C];
    s32 node_render_flags;
    u8 pad_A4[0x1B];
    u8 node_alpha;
} UiMainRenderNode;

extern u8 g_ui_main_mission_select_arg;
extern u8 g_ui_main_current_screen_id;
extern u32 g_mission_flags;
extern UiMainStringCfg g_ui_main_string_cfg;
extern s32 g_ui_main_screen_cfg_a;
extern s32 g_ui_main_screen_cfg_b;
extern u32 g_ui_main_screen_index;
extern u8 g_ui_main_screen_ids[];
extern UiCanvasCtx g_ui_canvas_ctx;
extern F5_PTR_CELL(void) g_ui_fade_handle;
extern F5_PTR_CELL(u16) g_ui_string_table_offsets;
extern f32 g_ui_delta_time;
extern s32 g_ui_initialized;
extern f32 g_ui_main_anim_t;
extern f32 g_ui_main_anim_aux;
extern s32 g_ui_main_choice;
extern s32 g_ui_main_exit_requested;
extern u16 g_ui_main_string_base;
extern F5_PTR_CELL(UiMainFont) g_ui_fonts;
extern s32 g_ui_main_layer_cfg_a;
extern s32 g_ui_main_layer_cfg_b;
extern u16 g_ui_main_string_offset_index;

extern void heap_free(void *);
extern void pad_records_pump(void);
extern void ring_cursor_zeroer(void);
extern void present_barrier_and_frame_record_drain(void);
extern void dc0_retry_wait(void);
extern void c_memcpy(void *, void *, s32);
extern s32 ui_layer_list_build_active_chain(void *, s32);
extern f32 frame_timer_step_dt(void);
extern void pad_button_states_update(void);
extern s32 ui_screen_options_run(void);
extern s32 ui_screen_level_select_run(void);
extern s32 ui_screen_mission_select_run(u8);
extern void ui_screen_begin(s32, s32, s32, s32, s32, s32, void *, void *, void *, void *);
extern void ui_anim_begin_in(void);
extern s32 ui_anim_track_eval(s32, f32 *);
extern void ui_screen_end(void);
extern void ui_idle_timer_tick(f32 *);
extern s32 ui_text_slots_build_list(void);
extern void ui_anim_begin_out(void);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(s32);
extern void dl_segment_begin(UiCanvasCtx *);
extern s32 input_pressed_buttons(s32);
extern void ui_sfx_move(void);
extern void ui_sfx_back(void);
extern void sndVolume(s32, s32, s32);
extern void ui_layer_place(s32, s32, s32, s32, s32, s32, s32, void *);
extern void pc_hle_idle_forever(void);
extern unsigned int pc_hle_running_thread(void);
extern UiMainQuadObj *heap_alloc(s32, s32);
extern void mem_zero_dcache(void *, s32);
extern void node_pending_pair_clear(void *);
extern void vec3_add_inplace(f32 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(f32 *, f32);
extern void rot_matrix_angle_neg_call(f32 *, f32);
extern void rot_matrix_angle_scaled_call(f32 *, f32);
extern void matrix_scale_init(f32 *, f32, f32, f32);
extern f32 math_ease_in_out_quad(f32);
void ui_screen_main_input(s32 *state_out);
void ui_screen_main_layout(void);
void ui_screen_main_quad_init(void);
void ui_screen_main_render_node(F5_PTR_CELL(UiMainRenderNode) *head_out, s32 *state_out);
void ui_screen_main_text_init(void);

const char k_ui_main_ov_wp[12] = "ov/ov_wp";

const char k_ui_main_backdrop_ms_a07[16] = "backdrop/msA07";

const char k_ui_main_backdrop_ms_a08[16] = "backdrop/msA08";

const char k_ui_main_backdrop_fs02[16] = "backdrop/fs02";

const char k_ui_main_backdrop_fs03[16] = "backdrop/fs03";

const char k_ui_main_backdrop_fs01[16] = "backdrop/fs01";

const char k_ui_main_backdrop_fs04[16] = "backdrop/fs04";

const char k_ui_main_backdrop_ms_a01[16] = "backdrop/msA01";

const char k_ui_main_backdrop_ms_a05[16] = "backdrop/msA05";

const char k_ui_main_backdrop_bg_a[16] = "backdrop/bgA";

typedef union UiMainAnimEntries {
    s32 raw_cfg;
    UiMainAnimEntry entries[1];
} UiMainAnimEntries;

typedef union UiMainLayerState {
    UiMainLayerFlags flags[1];
    s32 raw_cfg;
} UiMainLayerState;

extern UiMainAnimEntries g_ui_main_anim_entries;
extern UiMainLayerState g_ui_main_layer_state;

extern F5Ptr32 g_ui_layer_pool;
extern F5Ptr32 g_ui_text_slots;
extern F5_PTR_CELL(void) g_ui_main_quad;
extern void *string_table_get(s32);
extern void ui_text_layout(s32, void *, f32, s32);

void ui_screen_main_run(void) {

    u8 saved_tile_entries[0x40];
    f32 anim_val;
    u32 state;
    f32 idle_timer;
    s32 done;
    u32 i;

loop_top:
    {
        ui_screen_begin(1, 0x33, 9, 2, 9, 0xC, &g_ui_main_string_cfg, &g_ui_main_anim_entries.raw_cfg, &g_ui_main_screen_cfg_a, &g_ui_main_screen_cfg_b);
        c_memcpy(saved_tile_entries, &F5_PTR_GET(g_ui_string_table_offsets, u16)[g_ui_main_string_cfg.string_index] + 8, 0x10);
        done = 0;
        ui_screen_main_text_init();
        ui_screen_main_layout();
        ui_screen_main_quad_init();
        ui_anim_begin_in();
        g_ui_main_choice = MAIN_MENU_CHOICE_PLAY;
        state = MAIN_MENU_WIPE_SLIDE;
        g_ui_main_anim_aux = 0.0f;
        g_ui_main_anim_t = 0.0f;
        g_ui_main_exit_requested = 0;
        idle_timer = 1e9f;
        do {
            g_ui_delta_time = frame_timer_step_dt();
            pad_records_pump();
            pad_button_states_update();
            switch (state) {
                case MAIN_MENU_WIPE_SLIDE:
                    if (ui_anim_track_eval(0, &F5_PTR(BfLayerRec, g_ui_layer_pool)[1].pos_x) != 0) {
                        if (g_ui_initialized != 0) {
                            state = MAIN_MENU_SLIDE_VERT_BARS;
                            idle_timer = 0.2f;
                        } else {
                            done = 1;
                        }
                    }
                    break;
                case MAIN_MENU_SLIDE_VERT_BARS:
                    ui_anim_track_eval(1, &F5_PTR(BfLayerRec, g_ui_layer_pool)[2].pos_y);
                    if (ui_anim_track_eval(2, &F5_PTR(BfLayerRec, g_ui_layer_pool)[3].pos_y) != 0) {
                        if (g_ui_initialized != 0) {
                            state = MAIN_MENU_SLIDE_HORIZ_STRIPS;
                        } else {
                            state = MAIN_MENU_WIPE_SLIDE;
                        }
                    }
                    break;
                case MAIN_MENU_SLIDE_HORIZ_STRIPS:
                    ui_anim_track_eval(3, &F5_PTR(BfLayerRec, g_ui_layer_pool)[4].pos_x);
                    if (ui_anim_track_eval(4, &F5_PTR(BfLayerRec, g_ui_layer_pool)[5].pos_x) != 0) {
                        if (g_ui_initialized != 0) {
                            state = MAIN_MENU_SLIDE_SIDE_FRAMES;
                        } else {
                            state = MAIN_MENU_SLIDE_VERT_BARS;
                        }
                    }
                    break;
                case MAIN_MENU_SLIDE_SIDE_FRAMES:
                    ui_anim_track_eval(5, &F5_PTR(BfLayerRec, g_ui_layer_pool)[6].pos_x);
                    if (ui_anim_track_eval(6, &F5_PTR(BfLayerRec, g_ui_layer_pool)[7].pos_x) != 0) {
                        state = g_ui_initialized ? MAIN_MENU_FADE_PANEL : MAIN_MENU_SLIDE_HORIZ_STRIPS;
                        if (g_ui_initialized != 0) {
                            state = MAIN_MENU_FADE_PANEL;
                        } else {
                            state = MAIN_MENU_SLIDE_HORIZ_STRIPS;
                            idle_timer = 0.1f;
                        }
                    }
                    break;
                case MAIN_MENU_FADE_PANEL:
                    if (ui_anim_track_eval(7, &anim_val) != 0) {
                        state = g_ui_initialized ? MAIN_MENU_REVEAL_FRAME : MAIN_MENU_SLIDE_SIDE_FRAMES;
                    }
                    F5_PTR(BfLayerRec, g_ui_layer_pool)[8].color.a = (u8)anim_val;
                    break;
                case MAIN_MENU_REVEAL_FRAME:
                    if (ui_anim_track_eval(8, &anim_val) != 0) {
                        state = g_ui_initialized ? MAIN_MENU_REVEAL_TABS : MAIN_MENU_FADE_PANEL;
                    }
                    g_ui_main_layer_state.flags[7].layer_flags = (s16)anim_val;
                    if (state != MAIN_MENU_REVEAL_FRAME && g_ui_initialized == 0) {
                        g_ui_main_layer_state.flags[7].layer_flags = (s16)anim_val | MAIN_LAYER_FLAG_REVERSE;
                    }
                    break;
                case MAIN_MENU_REVEAL_TABS:
                    if (ui_anim_track_eval(9, &anim_val) != 0) {
                        state = g_ui_initialized ? MAIN_MENU_FADE_TEXT : MAIN_MENU_REVEAL_FRAME;
                    }
                    for (i = 3; i < 7; i++) {
                        g_ui_main_layer_state.flags[i].layer_flags = (s16)anim_val + (i - 3) * 0x10;
                    }
                    if (state != MAIN_MENU_REVEAL_TABS && g_ui_initialized == 0) {
                        for (i = 3; i < 7; i++) {
                            g_ui_main_layer_state.flags[i].layer_flags |= MAIN_LAYER_FLAG_REVERSE;
                        }
                    }
                    break;
                case MAIN_MENU_FADE_TEXT:
                    if (ui_anim_track_eval(0xA, &anim_val) != 0) {
                        state = MAIN_MENU_BADGE_INTRO;
                        g_ui_main_anim_t = 0.5f;
                        ui_anim_begin_out();
                    }
                    F5_PTR(BfLayerRec, g_ui_layer_pool)[8].colors_2c[0].a = (u8)anim_val;
                    F5_PTR(BfLayerRec, g_ui_layer_pool)[8].colors_2c[1].a = (u8)(anim_val * 0.5f);
                    F5_PTR(BfLayerRec, g_ui_layer_pool)[8].colors_2c[2].a = (u8)(anim_val * 0.5f);
                    F5_PTR_AT(BfLayerRec, g_ui_text_slots, 0)->color.a = (u8)anim_val;
                    F5_PTR_AT(BfLayerRec, g_ui_text_slots, 1)->color.a = (u8)anim_val;
                    break;
                case MAIN_MENU_IDLE_INPUT:
                    g_ui_main_anim_t += g_ui_delta_time;
                    ui_screen_main_input(&state);
                    break;
                case MAIN_MENU_EXIT_FADE:
                    g_ui_main_anim_t += g_ui_delta_time;
                    if (g_ui_main_anim_t > 0.3f) {
                        if (ui_anim_track_eval(0xA, &anim_val) != 0) {
                            state = MAIN_MENU_REVEAL_TABS;
                        }
                        ((UiMainQuadState *)F5_PTR_GET(g_ui_main_quad, void))->quad_alpha = (u8)anim_val;
                        F5_PTR(BfLayerRec, g_ui_layer_pool)[8].colors_2c[0].a = (u8)anim_val;
                        F5_PTR(BfLayerRec, g_ui_layer_pool)[8].colors_2c[1].a = (u8)anim_val;
                        F5_PTR(BfLayerRec, g_ui_layer_pool)[8].colors_2c[2].a = (u8)anim_val;
                        F5_PTR_AT(BfLayerRec, g_ui_text_slots, 0)->color.a = (u8)anim_val;
                        F5_PTR_AT(BfLayerRec, g_ui_text_slots, 1)->color.a = (u8)anim_val;
                    }
                    break;
            }
            ui_idle_timer_tick(&idle_timer);
            if (done != 0) {
                break;
            }
            dc0_retry_wait();
            g_ui_canvas_ctx.canvas_layer_head = ui_layer_list_build_active_chain(F5_PTR_GET(g_ui_fade_handle, void), -1);
            g_ui_canvas_ctx.canvas_text_head = ui_text_slots_build_list();
            g_ui_canvas_ctx.canvas_head = 0;
            ui_screen_main_render_node(&g_ui_canvas_ctx, &state);
            ring_cursor_zeroer();
            dl_segment_begin(&g_ui_canvas_ctx);
            dl_frame_seal();
            frame_post_seal_gc(INVALID_IDX_U8);
        } while (1);

        present_barrier_and_frame_record_drain();
        c_memcpy(&F5_PTR_GET(g_ui_string_table_offsets, u16)[g_ui_main_string_cfg.string_index] + 8, saved_tile_entries, 0x10);
        heap_free(((UiMainQuadState *)F5_PTR_GET(g_ui_main_quad, void)));
        if (g_ui_main_exit_requested != 0) {
            g_mission_flags = (g_mission_flags | MISSION_FLAG_END_TRIGGERED) & ~MISSION_FLAG_SKIP_BRIEFING;
            ui_screen_end();
            g_ui_main_current_screen_id = g_ui_main_screen_ids[g_ui_main_screen_index++];
            if (g_ui_main_screen_index >= 5) {
                g_ui_main_screen_index = 0;
            }
            return;
        }

    retry_switch:
        switch (g_ui_main_choice) {
            case MAIN_MENU_CHOICE_PLAY:
            retry_case0:
                if (ui_screen_level_select_run() != 0) {
                    ui_screen_end();
                    if (ui_screen_mission_select_run(g_ui_main_mission_select_arg) == 0) {
                        goto retry_case0;
                    }
                    return;
                }
                break;
            case MAIN_MENU_CHOICE_OPTIONS:
                if (ui_screen_options_run() != 0) {
                    g_ui_main_choice = MAIN_MENU_CHOICE_PLAY;
                    goto retry_switch;
                }
                break;
            default:
                return;
        }
    }
    goto loop_top;
}

void ui_screen_main_input(s32 *state_out) {

    f32 pulse_alpha;
    u16 *tile_entries;

    if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
        if (input_pressed_buttons(0) & START_BUTTON) {
            g_ui_main_choice = MAIN_MENU_CHOICE_PLAY;
        }
        ui_sfx_move();
        tile_entries = &F5_PTR_GET(g_ui_string_table_offsets, u16)[g_ui_main_string_base];
        tile_entries[8] = tile_entries[13];
        tile_entries[9] = tile_entries[14];
        tile_entries[10] = tile_entries[15];
        F5_PTR(UiMainLayerRecA, g_ui_layer_pool)[8].colors_2c[1].a = 0xFF;
        F5_PTR(UiMainLayerRecA, g_ui_layer_pool)[8].colors_2c[2].a = 0xFF;
        g_ui_main_anim_t = 0.0f;
        *state_out = MAIN_MENU_EXIT_FADE;
        return;
    }
    if (input_pressed_buttons(0) & F5_PAD_UP_ANY) {
        ui_sfx_back();
        g_ui_main_anim_t = g_ui_main_anim_aux = 0.0f;
        g_ui_main_choice = (g_ui_main_choice + 1) & 1;
        *state_out = (g_ui_main_choice == MAIN_MENU_CHOICE_PLAY) ? MAIN_MENU_BADGE_FLIP_PLAY : MAIN_MENU_BADGE_FLIP_OPTIONS;
    } else if (input_pressed_buttons(0) & F5_PAD_DOWN_ANY) {
        ui_sfx_back();
        g_ui_main_choice = (g_ui_main_choice + 1) & 1;
        g_ui_main_anim_t = g_ui_main_anim_aux = 0.0f;
        *state_out = (g_ui_main_choice == MAIN_MENU_CHOICE_PLAY) ? MAIN_MENU_BADGE_FLIP_PLAY : MAIN_MENU_BADGE_FLIP_OPTIONS;
    }
    F5_PTR(UiMainLayerRecA, g_ui_layer_pool)[8].colors_2c[g_ui_main_choice + 1].a = 0xFF;
    F5_PTR(UiMainLayerRecA, g_ui_layer_pool)[8].colors_2c[2 - g_ui_main_choice].a = 0x7F;
    ui_anim_track_eval(0xB, &pulse_alpha);
    if (g_ui_main_choice == MAIN_MENU_CHOICE_PLAY) {
        ui_text_layout(0, string_table_get(0xDD), 1.1f, -1);
        ui_text_layout(1, string_table_get(0xDE), 1.0f, -1);
        F5_PTR_AT(UiMainLayerRecA, g_ui_text_slots, 0)->colors_2c[2].r = (u32)pulse_alpha;
        F5_PTR_AT(UiMainLayerRecA, g_ui_text_slots, 1)->colors_2c[2].r = 0;
    } else {
        ui_text_layout(0, string_table_get(0xDD), 1.0f, -1);
        ui_text_layout(1, string_table_get(0xDE), 1.1f, -1);
        F5_PTR_AT(UiMainLayerRecA, g_ui_text_slots, 0)->colors_2c[2].r = 0;
        F5_PTR_AT(UiMainLayerRecA, g_ui_text_slots, 1)->colors_2c[2].r = (u32)pulse_alpha;
    }
    F5_PTR_AT(UiMainLayerRecA, g_ui_text_slots, g_ui_main_choice)->pos_y += (f32)(F5_PTR_GET(F5_PTR_GET(g_ui_fonts, UiMainFont)->font_data, UiMainFontData)->font_line_height - 3) * 0.5f * g_ui_main_anim_entries.entries[g_ui_main_choice].anim_scale * 0.100000024f;
    if (g_ui_main_anim_t > 30.0f) {
        g_ui_main_anim_t = 0.0f;
        *state_out = MAIN_MENU_EXIT_FADE;
        sndVolume(0, 0x5DC, 0xFD);
        sndVolume(0, 0x5DC, 0xFE);
        g_ui_main_exit_requested = 1;
    }
}

void ui_screen_main_layout(void) {

    u16 base_tile;
    u16 *tile_entries;

    ui_layer_place(0, 9, 0, 0, 0x17, 3, 0x02400000, NULL);
    ui_layer_place(1, 0, 1, 0xFF, 1, 1, 0x02400003, NULL);
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[1].color.r = 0;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[1].color.g = 0;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[1].color.b = 0;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[1].color.a = 0xFF;
    ui_layer_place(2, 1, 2, 0x28, 1, 6, 0x02400003, NULL);
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[2].color.r = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[2].color.g = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[2].color.b = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[2].color.a = 0xFF;
    ui_layer_place(3, 2, 3, 0x28, 1, 6, 0x02400003, NULL);
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[3].color.r = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[3].color.g = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[3].color.b = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[3].color.a = 0xFF;
    ui_layer_place(4, 3, 4, 0x28, 5, 1, 0x02400000, NULL);
    ui_layer_place(5, 4, 5, 0x28, 5, 1, 0x02400000, NULL);
    ui_layer_place(6, 5, 6, 0x28, 1, 0xA, 0x02400010, &g_ui_main_layer_cfg_a);
    ui_layer_place(7, 6, 7, 0x28, 1, 6, 0x02400010, &g_ui_main_layer_cfg_b);
    ui_layer_place(8, 7, 8, 0x46, 1, 0xD, 0x02401851, &g_ui_main_layer_state.raw_cfg);
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[8].color.r = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[8].color.g = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[8].color.b = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[8].color.a = 0;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[8].colors_2c[0].r = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[8].colors_2c[0].g = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[8].colors_2c[0].b = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[8].colors_2c[0].a = 0;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[8].colors_2c[1].r = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[8].colors_2c[1].g = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[8].colors_2c[1].b = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[8].colors_2c[1].a = 0;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[8].colors_2c[2].r = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[8].colors_2c[2].g = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[8].colors_2c[2].b = 0xFF;
    F5_PTR(UiMainLayerRecB, g_ui_layer_pool)[8].colors_2c[2].a = 0;
    tile_entries = &F5_PTR_GET(g_ui_string_table_offsets, u16)[g_ui_main_string_base];
    tile_entries[15] = tile_entries[14] | MAIN_TILE_FLAG_ALT_A;
    base_tile = tile_entries[11];
    tile_entries[14] = tile_entries[13] | MAIN_TILE_FLAG_ALT_A;
    tile_entries[13] = tile_entries[12] | MAIN_TILE_FLAG_ALT_A;
    tile_entries[11] = base_tile | MAIN_TILE_FLAG_ALT_B;
    tile_entries[12] = base_tile | MAIN_TILE_FLAG_ALT_AB;
    tile_entries[8] |= MAIN_TILE_FLAG_ALT_A;
    tile_entries[9] |= MAIN_TILE_FLAG_ALT_A;
    tile_entries[10] |= MAIN_TILE_FLAG_ALT_A;
}


void ui_screen_main_quad_init(void)
{

    UiMainQuadObj *obj;
    UiMainQuadPrim *quad;
    u16 *tex_entry;
    obj = heap_alloc(sizeof(UiMainQuadObj), 0);
    F5_PTR_SET(g_ui_main_quad, void, (void *)(obj));
    mem_zero_dcache(obj, sizeof(UiMainQuadObj));
    obj->vtx[0].x = -0x100;
    obj->vtx[0].y = -0x100;
    obj->vtx[0].z = 0;
    obj->vtx[1].x = -0x100;
    obj->vtx[1].y = 0x100;
    obj->vtx[1].z = 0;
    obj->vtx[2].x = 0x100;
    obj->vtx[2].y = 0x100;
    obj->vtx[2].z = 0;
    obj->vtx[3].x = 0x100;
    obj->vtx[3].y = -0x100;
    obj->vtx[3].z = 0;
    F5_PTR_SET(obj->quad_next, void, &obj->quad_list);
    F5_PTR_SET(obj->quad_list, void, obj->quad_pending);
    F5_PTR_SET(obj->quad_vtx_head, void, obj->vtx);
    F5_PTR_SET(obj->quad_vtx_list, void, obj->quad_vtx_tail);
    obj->quad_prim_count = 1;
    F5_PTR_SET(obj->quad_prim, void, &obj->quad);
    obj->quad_render_flags = MAIN_QUAD_RENDER_FLAGS;
    node_pending_pair_clear(obj->quad_pending);
    quad = &obj->quad;
    quad->quad_flags = MAIN_QUAD_PRIM_FLAGS;
    tex_entry = &F5_PTR_GET(g_ui_string_table_offsets, u16)[g_ui_main_string_offset_index];
    quad->quad_render_state = MAIN_QUAD_RENDER_STATE;
    quad->quad_tex_addr = F5_PACK_MAT_ONLY(*tex_entry);
    quad->vtx0 = 0;
    quad->vtx1 = 1;
    quad->vtx2 = 2;
    quad->vtx3 = 3;
    quad->uv[0] = 0;
    quad->uv[1] = 0;
    quad->uv[2] = 0;
    quad->uv[3] = 0x1000;
    quad->uv[4] = 0x1000;
    quad->uv[5] = 0x1000;
    quad->uv[6] = 0x1000;
    quad->uv[7] = 0;
    quad->r = 0xFF;
    quad->g = 0xFF;
    quad->b = 0xFF;
    quad->a = 0;
}

static __inline__ void ui_main_vec3_set(UiMainVec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void ui_main_vec3_scale(UiMainVec3 *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ f32 clamp_max1(f32 x) {
    return !(x < 1.0f) ? 1.0f : x;
}

void ui_screen_main_render_node(F5_PTR_CELL(UiMainRenderNode) *head_out, s32 *state_out) {

    UiMainVec3Pad rot;
    f32 scale = 0.05f;
    f32 *mtx;
    f32 eased;

    switch (*state_out) {
    case MAIN_MENU_BADGE_INTRO: {
        ((UiMainRenderNode *)F5_PTR_GET(g_ui_main_quad, void))->node_alpha = 0xFF;
        eased = math_ease_in_out_quad(clamp_max1(g_ui_main_anim_t));
        eased = (eased - 0.5f) * 2.0f - 1.0f;
        ui_main_vec3_set(&rot.v, 3.0f, -11.0f, 5.0f);
        ui_main_vec3_scale(&rot.v, eased * 42.9f);
        g_ui_main_anim_t += g_ui_delta_time / 1.5f;
        if (g_ui_main_anim_t > 1.0f) {
            *state_out = MAIN_MENU_IDLE_INPUT;
        }
        break;
    }
    case MAIN_MENU_BADGE_FLIP_PLAY:
    case MAIN_MENU_BADGE_FLIP_OPTIONS: {
        f32 t = g_ui_main_anim_t * 2.0f;
        if (t < 1.0f) {
            eased = math_ease_in_out_quad(t);
        } else {
            f32 rem = 2.0f - t;
            eased = math_ease_in_out_quad(!(rem > 0.0f) ? 0.0f : rem);
        }
        scale = scale * (1.0f - eased * 0.7f);
        eased = g_ui_main_anim_t;
        ui_main_vec3_set(&rot.v, 0.0f, 0.0f, math_ease_in_out_quad(!(eased < 1.0f) ? 1.0f : eased) * 720.0f);
        if (g_ui_main_anim_t > 0.5f) {
            u16 *tex_entries = &F5_PTR_GET(g_ui_string_table_offsets, u16)[g_ui_main_string_offset_index];
            ((UiMainRenderNode *)F5_PTR_GET(g_ui_main_quad, void))->node_render_flags = F5_PACK_MAT_ONLY(*((*state_out == MAIN_MENU_BADGE_FLIP_PLAY) ? tex_entries : tex_entries + 1));
        }
        g_ui_main_anim_t += g_ui_delta_time * 2.0f;
        if (g_ui_main_anim_t > 1.0f) {
            *state_out = MAIN_MENU_IDLE_INPUT;
        }
        break;
    }
    case MAIN_MENU_IDLE_INPUT:
    case MAIN_MENU_EXIT_FADE:
        ui_main_vec3_set(&rot.v, 0.0f, 0.0f, 0.0f);
        break;
    default:
        ui_main_vec3_set(&rot.v, 3.0f, -11.0f, 5.0f);
        ui_main_vec3_scale(&rot.v, -42.9f);
        break;
    }

    mtx = ((UiMainRenderNode *)F5_PTR_GET(g_ui_main_quad, void))->mtx;
    matrix_scale_init(mtx, scale, scale, 1.0f);
    sincos_rotate_buffer_scaled(mtx, rot.v.x);
    rot_matrix_angle_neg_call(mtx, rot.v.y);
    rot_matrix_angle_scaled_call(mtx, rot.v.z);
    vec3_add_inplace(mtx, -0.158f, 0.475f, 2.0f);
    F5_PTR_SET(((UiMainRenderNode *)F5_PTR_GET(g_ui_main_quad, void))->next, struct UiMainRenderNode, F5_PTR_GET(*head_out, UiMainRenderNode));
    F5_PTR_SET(*head_out, UiMainRenderNode, ((UiMainRenderNode *)F5_PTR_GET(g_ui_main_quad, void)));
}

void ui_screen_main_text_init(void) {

    ui_text_layout(0, string_table_get(0xDD), 1.0f, -1);
    F5_PTR_AT(BfLayerRec, g_ui_text_slots, 0)->color.a = 0;
    ui_text_layout(1, string_table_get(0xDE), 1.0f, -1);
    F5_PTR_AT(BfLayerRec, g_ui_text_slots, 1)->color.a = 0;
}
