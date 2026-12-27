/* Merged Pure-C TU: overlay/ui/ui_screen_mission_select (15 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "n64_pad.h"
#include "f5_shared_types.h"
#include "f5_fpu_intrinsics.h"

typedef enum MissionSelectState {
    MISSSEL_STATE_FRAME_SLIDE = 0,
    MISSSEL_STATE_INPUT       = 1,
    MISSSEL_STATE_TRANS_NEXT  = 2,
    MISSSEL_STATE_TRANS_PREV  = 3
} MissionSelectState;

typedef struct {
    u8 pad_00[0x1C];
    F5_PTR_CELL(char) path_0;
    u8 pad_20[0x14];
    F5_PTR_CELL(char) path_1;
    u8 pad_38[0x14];
    F5_PTR_CELL(char) path_2;
} MissionBgInfo;
typedef struct {
    F5_PTR_CELL(void) head;
    u8 pad_04[0x04];
    s32 text_head;
    s32 layer_head;
} MissionCanvasCtx;
typedef struct {
    u8 pad_00[0x10];
    F5_PTR_CELL(void) next;
} MissionNode;
typedef struct {
    u32 flags;
    F5_PTR_CELL(char) name;
    u8 pad_08[0xC];
    u16 string_index;
    u16 pad_16;
} MissionBgSlot;
typedef struct MissionEntry {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u16 string_index;
    /* 0x16 */ u16 pad_16;
} MissionEntry;
typedef struct MissionObj {
    /* 0x00 */ u8 pad_00[0x44];
               F5_PTR_CELL(u16) text;
} MissionObj;
typedef struct MissionPart {
               F5_PTR_CELL(void) item;
    /* 0x04 */ f32 mtx[16];
} MissionPart;
typedef struct MissionInst {
    /* 0x00 */ u8 pad_00[0xC];
               F5_PTR_CELL(MissionPart) part;
} MissionInst;
typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ u8 table[32];
} MissionHudTable;
typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
               F5_PTR_CELL(s16) text;
    /* 0x10 */ u8 pad_10[0x10];
    /* 0x20 */ f32 scale;
} MissionHudItem;
typedef struct {
    /* 0x000 */ u8 pad_000[0xF4];
    /* 0x0F4 */ s16 active;
    /* 0x0F6 */ u8 pad_f6[2];
                F5_PTR_CELL(u16) text;
    /* 0x0FC */ u8 pad_fc[8];
    /* 0x104 */ f32 y;
} MissionHudCtx;
typedef union {
    u32 w;
    struct {
#ifdef PC_PORT
        /* PC_PORT: g_mission_level is written as a 32-bit u32 (level index 1..18) and read via
         * h.lo to fetch the selected mission's medal tier. On big-endian N64 the low 16 bits
         * sit at +2 after hi; on little-endian x86-64 they sit at +0, so reverse hi/lo. */
        u16 lo;
        u16 hi;
#else
        u16 hi;
        u16 lo;
#endif
    } h;
} MissionWordHalf;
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
} MissionHudLayer;
typedef struct MissionModelNode {
               F5_PTR_CELL(struct MissionModelNode) next;
    /* 0x04 */ s8 flag_04;
    /* 0x05 */ u8 pad_05[0x4B];
} MissionModelNode;
typedef struct MissionTextItem {
    /* 0x00 */ u8 pad_00[0x10];
               F5_PTR_CELL(void) model_ptr;
} MissionTextItem;
typedef struct MissionTextSub {
               F5_PTR_CELL(MissionTextItem) item;
    /* 0x04 */ u8 pad_04[0x40];
} MissionTextSub;
typedef struct MissionTextHdr {
    /* 0x00 */ u8 pad_00[0x14];
               F5_PTR_CELL(u16) count_ptr;
} MissionTextHdr;
typedef struct MissionModel {
               F5_PTR_CELL(MissionTextHdr) hdr;
    /* 0x04 */ u8 pad_04[0x1C];
    /* 0x20 */ MissionTextSub subs[1];
} MissionModel;
typedef struct MissionModelPart {
               F5_PTR_CELL(MissionTextItem) item;
    /* 0x04 */ f32 mtx[16];
} MissionModelPart;
typedef struct MissionModelInst {
    /* 0x00 */ u8 pad_00[0xC];
               F5_PTR_CELL(MissionModelPart) part;
} MissionModelInst;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} MissionVec3;
typedef struct {
    MissionVec3 v;
    u8 pad[0x34];
} MissionVec3Pad;
typedef struct {
    f32 m[4][4];
} MissionMtx44;
typedef struct {
    u8 pad_00[0x14];
    MissionVec3 dir0;
    MissionVec3 col0;
    u8 pad_2C[0x44];
    MissionVec3 col_base;
    u8 pad_7C[0x38];
    MissionVec3 dir1;
    MissionVec3 col1;
    u8 pad_CC[0x38];
    MissionVec3 dir2;
    MissionVec3 col2;
} MissionLightSet;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} MissionGridVtx;
typedef struct {
    s32 flags;
    s32 render_state;
    s32 tex_addr;
    s16 vtx0;
    s16 vtx1;
    s16 vtx2;
    s16 vtx3;
    s16 uv[8];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} MissionGridQuad;
typedef struct {
    u8 pad_00[0x0C];
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) list;
    u8 mtx[0x30];
    u8 pending[0x08];
    s32 render_flags;
    u8 pad_50[0x14];
    F5_PTR_CELL(void) vtx_list;
    F5_PTR_CELL(void) vtx_head;
    u8 pad_6C[0x1C];
    u8 vtx_tail[0x08];
    F5_PTR_CELL(void) quad;
    s32 quad_count;
    MissionGridVtx vtx[56];
    MissionGridQuad quads[7][6];
} MissionGridObj;
typedef struct {
    u8 pad_00[0x2C];
    u16 string_index;
} MissionHudInfo;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad_06;
} MissionGridVert;
typedef struct {
    u8 pad_00[0x14];
    f32 mtx[16];
    u8 pad_54[0x44];
    MissionGridVert grid[56];
} MissionGridObjB;

extern f32 g_frame_dt;
extern s32 g_mission_screen_cfg_a;
extern s32 g_mission_screen_cfg_b;
extern s32 g_mission_screen_cfg_c;
extern MissionCanvasCtx g_ui_canvas_ctx;
extern F5_PTR_CELL(void) g_ui_fade_handle;
extern f32 g_ui_delta_time;
extern s32 g_ui_initialized;
extern f32 g_mission_anim_t;
extern f32 g_mission_speech_timer;
extern s32 g_mission_speech_handle;
extern s32 g_mission_exit_requested;
extern const char k_str_backdrop_lsd2[];
extern s32 g_mission_speech_active;
extern F5_PTR_CELL(u16) g_ui_string_table_offsets;
extern u8 g_speech_volume;
extern u16 g_mission_speech_ids[];
extern u8 g_mission_speech_volume;
extern u16 g_mission_text_base;
extern f32 g_mission_text_y;
extern F5_PTR_CELL(void) g_ui_text_slots;
extern s32 g_mission_layer_cfg;
extern f32 g_mission_logo_axis[3];
extern f32 g_mission_logo_scale[3];
extern f32 g_mission_logo_time;
extern MissionVec3 g_medals_camera;

extern void pad_records_pump(void);
extern void ring_cursor_zeroer(void);
extern void dc0_retry_wait(void);
extern s32 sprintf(char *, const char *, ...);
extern s32 ui_layer_list_build_active_chain(void *, s32);
extern f32 frame_timer_step_dt(void);
extern void pad_button_states_update(void);
extern void ui_screen_begin(s32, s32, s32, s32, s32, s32, void *, void *, void *, void *);
extern void ui_anim_begin_in(void);
extern s32 ui_anim_track_eval(s32, void *);
extern void ui_screen_end(void);
extern s32 ui_text_slots_build_list(void);
extern void ui_anim_begin_out(void);
extern void ui_hangar_viewer_run(void);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(s32);
extern void dl_segment_begin(MissionCanvasCtx *);
extern void sndVolume(s32, s32, s32);
extern u32 input_pressed_buttons(s32);
extern void jpeg_stream_request(MissionBgSlot *);
extern void ui_sfx_select(void);
extern void ui_sfx_move(void);
extern void ui_sfx_toggle(void);
extern void rot_matrix_angle_fill(void *, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern f32 math_ease_in_out_quad(f32);
extern s32 sndStreamAlloc(s32, s32, s32, s32, s32, s32, s32, s32);
extern void sndStreamFree(s32);
extern void sndStreamMixParameter(s32, u8, s32, s32, s32);
extern void color_rgb_bytes_store(u8, u8, u8);
extern void ui_layer_place(s32, s32, s32, u8, u16, u16, s32, void *);
extern void mem_zero_dcache(void *, s32);
extern void hob_model_load(const char *, s32, s32, s32, s32, s32, s32);
extern MissionModel *hob_inst_create(const char *, s32);
extern MissionModelInst *hob_inst_find_node_by_name(MissionModel *, const char *, s32);
extern void rot_matrix_angle_neg_call(MissionMtx44 *, f32);
extern void rot_matrix_angle_scaled_call(MissionMtx44 *, f32);
extern void sincos_rotate_buffer_apply(MissionMtx44 *, f32);
extern void mtx34_transform_point(MissionMtx44 *, MissionVec3 *, MissionVec3 *);
extern f32 sinf(f32);
extern void node_pending_pair_clear(void *);
extern void matrix_identity_init(void *);
extern void matrix_scale_init(void *, f32, f32, f32);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern s32 fx_rand_int(void);
extern void logo_float_table_fill(f32 *, f32);
extern f32 __cosf(f32);
void ui_screen_mission_select_input(s32 *state_out);
void ui_screen_mission_select_anim_update(s32 *state_out);
void ui_screen_mission_select_speech_update(s32 screen_state);
void ui_screen_mission_select_text_update(void);
void ui_screen_mission_select_layer_init(void);
void ui_screen_mission_select_models_init(void);
void ui_screen_mission_select_lighting_update(void);
void ui_screen_mission_select_grid_init(void);
void ui_screen_mission_select_grid_update(void);
void ui_screen_mission_select_empty_stub(void);
void ui_screen_mission_select_logo_update(void);
void ui_screen_mission_select_text_init(void);
void ui_screen_mission_select_camera_init(void);
void ui_screen_mission_select_empty_exit_stub(void);

extern u8 g_game_ctx[];
extern F5Ptr32 g_ui_layer_pool;
extern u8 g_mission_level[];
extern F5_PTR_CELL(void) g_mission_model;
extern void *string_table_get(s32);
extern void ui_text_layout(s32, void *, f32, s32);
extern F5_PTR_CELL(void) g_mission_model_inst;
extern void *heap_alloc(u32, u16);
extern F5_PTR_CELL(void) g_mission_light_set;
extern F5_PTR_CELL(void) g_mission_grid;

static inline void mission_select_set_level(EngineGameState *gs, u8 level) {
    gs->pak_subfield_mid = level;
}

extern MissionBgSlot g_mission_bg_cfg[];

s32 ui_screen_mission_select_run(u8 initial_level) {

    char bufs[4][0x20];
    u32 state;
    s32 done;
    s32 next_idx;
    s32 prev_idx;

    (*(u32 *)g_mission_level) = (initial_level >= 14) ? (initial_level - 1) : initial_level;

    sprintf(bufs[((*(u32 *)g_mission_level) - 1) % 3], "backdrop/ls%02ld", (*(u32 *)g_mission_level));
    next_idx = 18;
    if ((s32)((*(u32 *)g_mission_level) + 1) < 18) {
        next_idx = (*(u32 *)g_mission_level) + 1;
    }
    sprintf(bufs[(*(u32 *)g_mission_level) % 3], "backdrop/ls%02d", next_idx);
    prev_idx = 1;
    if (prev_idx < (s32)((*(u32 *)g_mission_level) - 1)) {
        prev_idx = (*(u32 *)g_mission_level) - 1;
    }
    sprintf(bufs[((*(u32 *)g_mission_level) + 1) % 3], "backdrop/ls%02d", prev_idx);

    done = 0;
    F5_PTR_SET(g_mission_bg_cfg[2].name, char, bufs[1]);
    F5_PTR_SET(g_mission_bg_cfg[3].name, char, bufs[2]);
    F5_PTR_SET(g_mission_bg_cfg[1].name, char, bufs[0]);
    ui_screen_begin(3, 0x2B, 6, 4, 6, 1, g_mission_bg_cfg, &g_mission_screen_cfg_c, &g_mission_screen_cfg_a, &g_mission_screen_cfg_b);
    ui_screen_mission_select_text_init();
    ui_screen_mission_select_layer_init();
    ui_screen_mission_select_models_init();
    ui_screen_mission_select_grid_init();
    ui_screen_mission_select_empty_stub();
    ui_anim_begin_in();

    g_frame_dt = 0.0f;
    g_mission_anim_t = 0.0f;
    g_mission_speech_handle = -1;
    state = MISSSEL_STATE_FRAME_SLIDE;
    g_mission_speech_timer = 2.0f;

    while (1) {
        f32 dt = frame_timer_step_dt();
        g_ui_delta_time = dt;
        g_frame_dt += dt;
        pad_records_pump();
        pad_button_states_update();
        switch (state) {
            case MISSSEL_STATE_FRAME_SLIDE:
                if (ui_anim_track_eval(0, &F5_PTR(MissionHudLayer, g_ui_layer_pool)[3].pos_x) != 0) {
                    if (g_ui_initialized != 0) {
                        ui_anim_begin_out();
                        state = MISSSEL_STATE_INPUT;
                    } else {
                        done = 1;
                    }
                }
                break;
            case MISSSEL_STATE_TRANS_NEXT:
            case MISSSEL_STATE_TRANS_PREV:
                g_mission_anim_t += g_ui_delta_time;
                ui_screen_mission_select_anim_update(&state);
                break;
            case MISSSEL_STATE_INPUT:
                g_mission_anim_t += g_ui_delta_time;
                ui_screen_mission_select_input(&state);
                break;
        }
        ui_screen_mission_select_speech_update(state);
        if (done != 0) {
            break;
        }
        dc0_retry_wait();
        g_ui_canvas_ctx.layer_head = ui_layer_list_build_active_chain(F5_PTR_GET(g_ui_fade_handle, void), -1);
        g_ui_canvas_ctx.text_head = ui_text_slots_build_list();
        F5_PTR_SET(g_ui_canvas_ctx.head, void, NULL);
        ui_screen_mission_select_camera_init();
        ui_screen_mission_select_logo_update();
        ui_screen_mission_select_lighting_update();
        ui_screen_mission_select_grid_update();
        F5_PTR_SET(((MissionNode *)F5_PTR_GET(g_mission_model, void))->next, void, F5_PTR_GET(g_ui_canvas_ctx.head, void));
        F5_PTR_SET(g_ui_canvas_ctx.head, void, &((MissionNode *)F5_PTR_GET(g_mission_model, void))->next);
        ring_cursor_zeroer();
        dl_segment_begin(&g_ui_canvas_ctx);
        dl_frame_seal();
        frame_post_seal_gc(0xFF);
    }

    ui_screen_mission_select_empty_exit_stub();
    ui_screen_end();
    if (g_mission_exit_requested == 0) {
        ((EngineGameState *)g_game_ctx)->pak_subfield_mid = ((*(u32 *)g_mission_level) >= 13U) ? ((*(u32 *)g_mission_level) + 1) : (*(u32 *)g_mission_level);
        if (((EngineGameState *)g_game_ctx)->pak_subfield_mid == 1) {
            ui_hangar_viewer_run();
        }
        return 1;
    }
    return 0;
}

void ui_screen_mission_select_input(s32 *state_out) {

    u16 max_lvl;

    max_lvl = (((EngineGameState *)g_game_ctx)->opt_flags.w & GAME_OPT_UNLOCK_ALL_LEVELS) ? 16 : ((EngineGameState *)g_game_ctx)->cfg_bytes_u.raw_24[8];
    max_lvl = (max_lvl >= 14U) ? (max_lvl - 1) : max_lvl;
    max_lvl = (((EngineGameState *)g_game_ctx)->opt_flags.w & GAME_OPT_UNLOCK_BONUS_1) ? 16 : max_lvl;
    max_lvl = (((EngineGameState *)g_game_ctx)->opt_flags.w & GAME_OPT_UNLOCK_BONUS_2) ? 17 : max_lvl;
    max_lvl = (((EngineGameState *)g_game_ctx)->opt_flags.w & GAME_OPT_UNLOCK_BONUS_3) ? 18 : max_lvl;

    if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
        ui_sfx_move();
        sndVolume(0, 0x5DC, 0xFD);
        sndVolume(0, 0x5DC, 0xFE);
        g_mission_speech_active = 1;
        g_mission_exit_requested = 0;
        *state_out = MISSSEL_STATE_FRAME_SLIDE;
    } else if (input_pressed_buttons(0) & B_BUTTON) {
        ui_sfx_select();
        sndVolume(0, 0x5DC, 0xFD);
        sndVolume(0, 0x5DC, 0xFE);
        g_mission_speech_active = 1;
        g_mission_exit_requested = 1;
        *state_out = MISSSEL_STATE_FRAME_SLIDE;
    } else if (input_pressed_buttons(0) & F5_PAD_LEFT_ANY) {
        if ((*(u32 *)g_mission_level) == 1) {
            ui_sfx_select();
        } else {
            ui_sfx_toggle();
            g_mission_speech_active = 1;
            g_mission_speech_timer = 2.0f;
            if ((*(u32 *)g_mission_level) != 2) {
                u16 idx = (((*(u32 *)g_mission_level) - 3) % 3) + 1;
                sprintf(F5_PTR_GET(g_mission_bg_cfg[idx].name, char), k_str_backdrop_lsd2, (*(u32 *)g_mission_level) - 2);
                jpeg_stream_request(&g_mission_bg_cfg[idx]);
            }
            g_mission_anim_t = 0.0f;
            (*(u32 *)g_mission_level)--;
            *state_out = MISSSEL_STATE_TRANS_PREV;
        }
    } else if (input_pressed_buttons(0) & F5_PAD_RIGHT_ANY) {
        if ((*(u32 *)g_mission_level) == max_lvl) {
            ui_sfx_select();
        } else {
            ui_sfx_toggle();
            g_mission_speech_active = 1;
            g_mission_speech_timer = 2.0f;
            if ((*(u32 *)g_mission_level) + 2 < 19U) {
                u16 idx = (((*(u32 *)g_mission_level) + 1) % 3) + 1;
                sprintf(F5_PTR_GET(g_mission_bg_cfg[idx].name, char), k_str_backdrop_lsd2, (*(u32 *)g_mission_level) + 2);
                jpeg_stream_request(&g_mission_bg_cfg[idx]);
            }
            g_mission_anim_t = 0.0f;
            (*(u32 *)g_mission_level)++;
            *state_out = MISSSEL_STATE_TRANS_NEXT;
        }
    }

    ui_text_layout(0, string_table_get((*(u32 *)g_mission_level) - 1), 1.0f, -1);
    ui_screen_mission_select_text_update();
    ui_text_layout(1, string_table_get((*(u32 *)g_mission_level) + 0x15), 1.0f, -1);
}

void ui_screen_mission_select_anim_update(s32 *state_out) {

    f32 norm_t;
    f32 rot_deg;

    {
        MissionObj *obj = F5_PTR(MissionObj, g_ui_layer_pool);
        MissionEntry *base = (MissionEntry *)g_mission_bg_cfg;
        u32 idx = (((*(u32 *)g_mission_level) - 1) % 3) + 1;
        F5_PTR_SET(obj->text, u16, &F5_PTR_GET(g_ui_string_table_offsets, u16)[idx[base].string_index]);
    }
    norm_t = g_mission_anim_t / 0.8f;
    rot_deg = math_ease_in_out_quad((norm_t < 1.0f) ? norm_t : 1.0f);
    rot_deg *= (*state_out == MISSSEL_STATE_TRANS_NEXT) ? 240.0f : -240.0f;
    rot_matrix_angle_fill(F5_PTR_GET(((MissionInst *)F5_PTR_GET(g_mission_model_inst, void))->part, MissionPart)->mtx, rot_deg + 30.0f);
    matrix_scale_mul(F5_PTR_GET(((MissionInst *)F5_PTR_GET(g_mission_model_inst, void))->part, MissionPart)->mtx, 0.3f, 0.3f, 0.3f);
    if (g_mission_anim_t > 0.8f) {
        *state_out = MISSSEL_STATE_INPUT;
    }
}

void ui_screen_mission_select_speech_update(s32 screen_state) {

    s32 stream_id;

    g_mission_speech_timer -= g_ui_delta_time;
    stream_id = (u16)(g_mission_speech_ids[(*(s32 *)g_mission_level)] - 1);
    if (g_mission_speech_timer < 0.0f && screen_state != MISSSEL_STATE_FRAME_SLIDE) {
        if (stream_id != 0) {
            g_mission_speech_volume = g_speech_volume;
            g_mission_speech_handle = sndStreamAlloc(stream_id, 0, 0xFF, g_mission_speech_volume, 0x40, 0, 0, 0);
        }
        g_mission_speech_timer = 30.0f;
    }
    if (g_mission_speech_active != 0) {
        sndStreamMixParameter(g_mission_speech_handle, g_mission_speech_volume, 0x40, 0, 0);
        if (g_mission_speech_volume < 10) {
            sndStreamFree(g_mission_speech_handle);
            g_mission_speech_handle = -1;
            g_mission_speech_active = 0;
        } else {
            g_mission_speech_volume -= 10;
        }
    }
}

void ui_screen_mission_select_text_update(void) {

    s32 medal_idx = ((MissionWordHalf *)g_mission_level)->h.lo;
    u16 medal_slot;
    u8 medal_tier;

    if (((MissionWordHalf *)g_mission_level)->w >= LEVEL_LIBERATION_OF_CAMP_4) {
        medal_idx += 1;
    }
    medal_slot = medal_idx;
    medal_tier = ((MissionHudTable *)g_game_ctx)->table[medal_slot];
    if (medal_tier == MEDAL_NONE) {
        F5_PTR(MissionHudCtx, g_ui_layer_pool)->active = 0;
        return;
    }
    F5_PTR_SET(F5_PTR(MissionHudCtx, g_ui_layer_pool)->text, u16, F5_PTR_GET(g_ui_string_table_offsets, u16) + (g_mission_text_base + (medal_tier - 1) * 2));
    F5_PTR(MissionHudCtx, g_ui_layer_pool)->y = (g_mission_text_y + (*F5_PTR_GET(F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 0, MissionHudItem)->text, s16) * F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), 0, MissionHudItem)->scale)) - 30.0f;
    F5_PTR(MissionHudCtx, g_ui_layer_pool)->active = 1;
}

void ui_screen_mission_select_layer_init(void) {

    ui_layer_place(0, 0, 0, 0, 0xC, 6, 0x02400000, NULL);
    color_rgb_bytes_store(0x31, 0x31, 0x31);
    ui_layer_place(1, (((*(u32 *)g_mission_level) - 1) % 3) + 1, 1, 0xA, 6, 7, 0x02400000, NULL);
    ui_layer_place(2, 4, 2, 0xA, 1, 0x10, 0x02400000, NULL);
    ui_layer_place(3, 5, 3, 0x14, 1, 1, 0x02400003, NULL);
    F5_PTR(MissionHudLayer, g_ui_layer_pool)[3].r = 0;
    F5_PTR(MissionHudLayer, g_ui_layer_pool)[3].g = 0;
    F5_PTR(MissionHudLayer, g_ui_layer_pool)[3].b = 0;
    F5_PTR(MissionHudLayer, g_ui_layer_pool)[3].a = 0xFF;
    ui_layer_place(4, 6, 4, 0x28, 0, 2, 0x02400003, NULL);
    F5_PTR(MissionHudLayer, g_ui_layer_pool)[4].r = 0xFF;
    F5_PTR(MissionHudLayer, g_ui_layer_pool)[4].g = 0xFF;
    F5_PTR(MissionHudLayer, g_ui_layer_pool)[4].b = 0xFF;
    F5_PTR(MissionHudLayer, g_ui_layer_pool)[4].a = 0xFF;
    ui_layer_place(5, 7, 5, 0xA, 2, 1, 0x02401013, &g_mission_layer_cfg);
    F5_PTR(MissionHudLayer, g_ui_layer_pool)[5].r = 0xFF;
    F5_PTR(MissionHudLayer, g_ui_layer_pool)[5].g = 0xFF;
    F5_PTR(MissionHudLayer, g_ui_layer_pool)[5].b = 0xFF;
    F5_PTR(MissionHudLayer, g_ui_layer_pool)[5].a = 0xFF;
}

void ui_screen_mission_select_models_init(void) {

    u32 i;

    ui_screen_mission_select_logo_update();
    hob_model_load("vrml/3dui/3dui", 0, 0, 0x860008, 0x100000, 0, 0);
    F5_PTR_SET(g_mission_model, void, (void *)(hob_inst_create("3dui", 0)));
    F5_PTR_SET(g_mission_model_inst, void, (void *)(hob_inst_find_node_by_name(((MissionModel *)F5_PTR_GET(g_mission_model, void)), "heads", 0)));
    rot_matrix_angle_fill(F5_PTR_GET(((MissionModelInst *)F5_PTR_GET(g_mission_model_inst, void))->part, MissionModelPart)->mtx, 30.0f);
    matrix_scale_mul(F5_PTR_GET(((MissionModelInst *)F5_PTR_GET(g_mission_model_inst, void))->part, MissionModelPart)->mtx, 0.3f, 0.3f, 0.3f);
    F5_PTR_SET(g_mission_light_set, void, (void *)(heap_alloc(0x140, 0)));
    mem_zero_dcache(((MissionModelNode *)F5_PTR_GET(g_mission_light_set, void)), 0x140);
    ((MissionModelNode *)F5_PTR_GET(g_mission_light_set, void))[0].flag_04 = 1;
    ((MissionModelNode *)F5_PTR_GET(g_mission_light_set, void))[1].flag_04 = 0;
    ((MissionModelNode *)F5_PTR_GET(g_mission_light_set, void))[2].flag_04 = 1;
    ((MissionModelNode *)F5_PTR_GET(g_mission_light_set, void))[3].flag_04 = 1;
    F5_PTR_SET(((MissionModelNode *)F5_PTR_GET(g_mission_light_set, void))[0].next, struct MissionModelNode, &((MissionModelNode *)F5_PTR_GET(g_mission_light_set, void))[1]);
    F5_PTR_SET(((MissionModelNode *)F5_PTR_GET(g_mission_light_set, void))[1].next, struct MissionModelNode, &((MissionModelNode *)F5_PTR_GET(g_mission_light_set, void))[2]);
    F5_PTR_SET(((MissionModelNode *)F5_PTR_GET(g_mission_light_set, void))[2].next, struct MissionModelNode, &((MissionModelNode *)F5_PTR_GET(g_mission_light_set, void))[3]);
    for (i = 1; i <= *F5_PTR_GET(F5_PTR_GET(((MissionModel *)F5_PTR_GET(g_mission_model, void))->hdr, MissionTextHdr)->count_ptr, u16); i++) {
        if (F5_PTR_GET(((MissionModel *)F5_PTR_GET(g_mission_model, void))->subs[i].item, MissionTextItem) != NULL) {
            F5_PTR_SET(F5_PTR_GET(((MissionModel *)F5_PTR_GET(g_mission_model, void))->subs[i].item, MissionTextItem)->model_ptr, void, &((MissionModelNode *)F5_PTR_GET(g_mission_light_set, void))[1]);
        }
    }
    F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(((MissionModelInst *)F5_PTR_GET(g_mission_model_inst, void))->part, MissionModelPart)->item, MissionTextItem)->model_ptr, void, ((MissionModelNode *)F5_PTR_GET(g_mission_light_set, void)));
}

static __inline__ void mission_vec3_set(MissionVec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void mission_vec3_norm(MissionVec3 *v) {
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

void ui_screen_mission_select_lighting_update(void) {

    MissionVec3Pad base;
    MissionVec3Pad rot_vec;
    MissionMtx44 mtx;
    f32 wave;

    ((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->col_base.x = 0.3f;
    ((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->col_base.y = 0.3f;
    wave = sinf(g_frame_dt);
    ((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->col_base.z = wave * 0.05f + 0.3f;

    mission_vec3_set(&base.v, 1.0f, 0.0f, 0.0f);
    sincos_rotate_buffer_apply(&mtx, g_frame_dt * 10.56f);
    rot_matrix_angle_neg_call(&mtx, g_frame_dt * 20.7f);
    rot_matrix_angle_scaled_call(&mtx, g_frame_dt * -30.2f);
    mtx34_transform_point(&mtx, &base.v, &rot_vec.v);

    mission_vec3_set(&((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->dir1, rot_vec.v.x, rot_vec.v.y, rot_vec.v.z * 0.2f);
    mission_vec3_norm(&((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->dir1);

    wave = sinf(g_frame_dt * 2.7f);
    ((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->col1.x = wave * 0.03f + 0.4f;
    wave = sinf(g_frame_dt * -3.0f);
    ((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->col1.y = wave * 0.03f + 0.4f;
    wave = sinf(g_frame_dt * 1.25f);
    ((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->col1.z = wave * 0.05f + 0.4f;

    rot_matrix_angle_neg_call(&mtx, g_frame_dt * -10.2f);
    mtx34_transform_point(&mtx, &base.v, &rot_vec.v);

    mission_vec3_set(&((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->dir2, rot_vec.v.x * 0.2f, rot_vec.v.y * 0.2f, rot_vec.v.z * rot_vec.v.z + 0.2f);
    mission_vec3_norm(&((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->dir2);

    wave = sinf(g_frame_dt);
    ((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->col2.x = wave * 0.03f + 0.4f;
    wave = sinf(g_frame_dt * 2.3f);
    ((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->col2.y = wave * 0.03f + 0.4f;
    wave = sinf(g_frame_dt * 3.0f);
    ((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->col2.z = wave * 0.05f + 0.4f;

    mission_vec3_set(&base.v, 1.0f, 0.0f, 2.0f);
    rot_matrix_angle_fill(&mtx, g_frame_dt * -80.2f);
    mtx34_transform_point(&mtx, &base.v, &((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->dir0);
    mission_vec3_norm(&((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->dir0);

    wave = sinf(g_frame_dt);
    ((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->col0.x = wave * 0.1f + 0.8f;
    wave = sinf(g_frame_dt);
    ((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->col0.y = wave * 0.1f + 0.8f;
    wave = sinf(g_frame_dt);
    ((MissionLightSet *)F5_PTR_GET(g_mission_light_set, void))->col0.z = wave * 0.1f + 0.8f;
}

void ui_screen_mission_select_grid_init(void) {

    u32 y;
    u32 x;
    u16 *tex_base;

    F5_PTR_SET(g_mission_grid, void, (void *)(heap_alloc(sizeof(MissionGridObj), 0)));
    mem_zero_dcache(((MissionGridObj *)F5_PTR_GET(g_mission_grid, void)), sizeof(MissionGridObj));

    for (y = 0; y < 8; y++) {
        for (x = 0; x < 7; x++) {
            MissionGridVtx *v = &((MissionGridObj *)F5_PTR_GET(g_mission_grid, void))->vtx[y * 7 + x];
            v->x = x << 8;
            v->y = y << 8;
            v->z = 0;
        }
    }

    F5_PTR_SET(((MissionGridObj *)F5_PTR_GET(g_mission_grid, void))->quad, void, ((MissionGridObj *)F5_PTR_GET(g_mission_grid, void))->quads);
    ((MissionGridObj *)F5_PTR_GET(g_mission_grid, void))->quad_count = 42;
    node_pending_pair_clear(((MissionGridObj *)F5_PTR_GET(g_mission_grid, void))->pending);
    ((MissionGridObj *)F5_PTR_GET(g_mission_grid, void))->render_flags = 0x02560000;
    F5_PTR_SET(((MissionGridObj *)F5_PTR_GET(g_mission_grid, void))->vtx_list, void, ((MissionGridObj *)F5_PTR_GET(g_mission_grid, void))->vtx_tail);
    F5_PTR_SET(((MissionGridObj *)F5_PTR_GET(g_mission_grid, void))->vtx_head, void, ((MissionGridObj *)F5_PTR_GET(g_mission_grid, void))->vtx);
    matrix_identity_init(((MissionGridObj *)F5_PTR_GET(g_mission_grid, void))->mtx);
    F5_PTR_SET(((MissionGridObj *)F5_PTR_GET(g_mission_grid, void))->list, void, ((MissionGridObj *)F5_PTR_GET(g_mission_grid, void))->pending);
    F5_PTR_SET(((MissionGridObj *)F5_PTR_GET(g_mission_grid, void))->next, void, &((MissionGridObj *)F5_PTR_GET(g_mission_grid, void))->list);

    tex_base = &F5_PTR_GET(g_ui_string_table_offsets, u16)[g_mission_bg_cfg[1].string_index];
    for (y = 0; y < 7; y++) {
        for (x = 0; x < 6; x++) {
            MissionGridQuad *q = &((MissionGridObj *)F5_PTR_GET(g_mission_grid, void))->quads[y][x];
            u32 next_row = (y + 1) * 7;
            u32 cur_row = y * 7;
            q->tex_addr = F5_PACK_MAT_ONLY(tex_base[y * 6 + x]);
            q->flags = 0xC;
            q->render_state = 0x0A0C9005;
            q->uv[0] = 0;
            q->uv[1] = 0;
            q->uv[2] = 0;
            q->uv[3] = 0x1000;
            q->uv[4] = 0x1000;
            q->uv[5] = 0x1000;
            q->uv[6] = 0x1000;
            q->uv[7] = 0;
            q->r = 0xFF;
            q->g = 0xFF;
            q->b = 0xFF;
            q->a = 0xFF;
            q->vtx0 = x + cur_row;
            q->vtx1 = x + next_row;
            q->vtx2 = x + (next_row + 1);
            q->vtx3 = x + (cur_row + 1);
        }
    }
}

void ui_screen_mission_select_grid_update(void) {

    u32 y;
    u32 x;
    f32 scale = 0.0f;

    matrix_scale_init(((MissionGridObjB *)F5_PTR_GET(g_mission_grid, void))->mtx, 7.0f / 6.0f, 1.0f, 1.0f);
    vec3_add_inplace(((MissionGridObjB *)F5_PTR_GET(g_mission_grid, void))->mtx, -3.002f, -3.422f, -4.61f);
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 7; x++) {
            s32 jx = (s32)((fx_rand_int() - 16384.0f) * scale);
            s32 jy = (s32)((fx_rand_int() - 16384.0f) * scale);
            MissionGridObjB *shifted = (MissionGridObjB *)((y * 7 + x) * sizeof(MissionGridVert) + (ulong)F5_PTR_GET(g_mission_grid, MissionGridObjB));
            MissionGridVert *vert;
            shifted->grid[0].x = (x << 8) + jx;
            vert = &shifted->grid[0];
            vert->z = 0;
            vert->y = (y << 8) + jy;
        }
    }
}

void ui_screen_mission_select_empty_stub(void) {
    u8 buf[0x40];
}

static inline void mission_vec3_mul(f32 *dst, f32 *src) {
    dst[0] *= src[0];
    dst[1] *= src[1];
    dst[2] *= src[2];
}

void ui_screen_mission_select_logo_update(void) {
    f32 axis_vec[3];

    g_mission_logo_time += g_ui_delta_time;
    axis_vec[0] = __cosf((g_mission_logo_time * 30.0f * g_mission_logo_axis[0] * PI_F) / 180.0f);
    axis_vec[1] = sinf((g_mission_logo_time * 30.0f * g_mission_logo_axis[1] * PI_F) / 180.0f);
    axis_vec[2] = sinf((g_mission_logo_time * 30.0f * g_mission_logo_axis[2] * PI_F) / 180.0f);
    mission_vec3_mul(axis_vec, g_mission_logo_scale);
    logo_float_table_fill(axis_vec, 0.1f);
}

void ui_screen_mission_select_text_init(void) {

    ui_text_layout(3, string_table_get(0xE9), 1.0f, -1);
    ui_text_layout(2, string_table_get(0xEB), 1.0f, -1);
}

void ui_screen_mission_select_camera_init(void) {
    g_medals_camera.x = -2.488f;
    g_medals_camera.y = -0.0728f;
    g_medals_camera.z = 22.154f;
}

void ui_screen_mission_select_empty_exit_stub(void) {
}
