/* Merged Pure-C TU: overlay/ui/ui_jukebox (12 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "n64_pad.h"

#define JUKEBOX_TRACK_COUNT         0x45
#define JUKEBOX_TRACK_MAX_IDX       (JUKEBOX_TRACK_COUNT - 1)
#define JUKEBOX_GALLERY_SLIDE_COUNT 0x17
#define JUKEBOX_GALLERY_SLIDE_MAX   (JUKEBOX_GALLERY_SLIDE_COUNT - 1)
#define JUKEBOX_SPRITE_FLAG_VISIBLE 2
#define JUKEBOX_SFX_CONFIRM         0x59
#define JUKEBOX_SFX_MOVE            0x5A
#define JUKEBOX_SFX_LOCKED          0x5B
#define JUKEBOX_SFX_VOL_DEFAULT     0x6E
#define JUKEBOX_SFX_PAN_CENTER      0x40
#define JUKEBOX_VOL_MAX             0x7F
#define JUKEBOX_VOL_GROUP_MUSIC     0xFD
#define JUKEBOX_VOL_GROUP_SFX       0xFE

typedef enum JukeboxRunMode {
    JUKEBOX_RUN_TEAM    = 0,
    JUKEBOX_RUN_TIME    = 1,
    JUKEBOX_RUN_GALLERY = 2
} JukeboxRunMode;

typedef enum JukeboxState {
    JUKEBOX_STATE_MENU_ACTIVE   = 0,
    JUKEBOX_STATE_MENU_SWITCH   = 1,
    JUKEBOX_STATE_GALLERY_VIEW  = 2
} JukeboxState;

typedef enum JukeboxItemType {
    JUKEBOX_ITEM_SUBMENU     = 1,
    JUKEBOX_ITEM_EXIT        = 19,
    JUKEBOX_ITEM_PREV_TRACK  = 22,
    JUKEBOX_ITEM_PLAY_TRACK  = 23,
    JUKEBOX_ITEM_NEXT_TRACK  = 24,
    JUKEBOX_ITEM_ART_GALLERY = 25
} JukeboxItemType;

typedef enum JukeboxGallerySubstate {
    JUKEBOX_GALLERY_SHOWING   = 0,
    JUKEBOX_GALLERY_NEXT_LOAD = 1,
    JUKEBOX_GALLERY_EXITING   = 2
} JukeboxGallerySubstate;

typedef enum JukeboxMenuPage {
    JUKEBOX_PAGE_MAIN   = 1,
    JUKEBOX_PAGE_PLAYER = 2
} JukeboxMenuPage;

typedef struct JukeboxSprite {
    F5_PTR_CELL(struct JukeboxSprite) next;
    u8 pad04[0x0C];
    s32 flags;
    f32 x;
    f32 y;
    u8 pad1C[0x0C];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} JukeboxSprite;
typedef struct JukeboxBg {
    u8 pad00[0x0C];
    F5_PTR_CELL(JukeboxSprite) sprite;
} JukeboxBg;
typedef struct JukeboxScreenCfg {
    u8 pad00[0x08];
    s16 w;
    s16 h;
} JukeboxScreenCfg;
typedef struct JukeboxMenuState {
    u8 pad00[0x04];
    s32 mode;
    s32 next_menu;
    u8 pad0C[0x20];
    s32 item_type[25];
    s32 item_target[8];
    u8 sel;
    u8 count;
    u8 padB2[0x02];
    u16 enabled_mask;
    u8 padB6[0x02];
    s32 hover_t;
    f32 hover_scale;
} JukeboxMenuState;
typedef struct JukeboxCanvasCtx {
    s32 head;
    s32 aux_head;
    s32 text_head;
    F5_PTR_CELL(JukeboxSprite) layer_head;
} JukeboxCanvasCtx;
typedef struct JukeboxHudItem {
    u8 pad_00[0x14];
    f32 x;
    u8 pad_18[0x10];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad_2C[0x0C];
    s8 shadow_x;
    s8 shadow_y;
    u8 pad_3A[2];
} JukeboxHudItem;
typedef struct JukeboxGlobal {
    u8 pad00[0x14];
    F5_PTR_CELL(JukeboxHudItem) items;
} JukeboxGlobal;
typedef struct {
    u8 pad_00[0x08];
    s16 w;
    s16 h;
} JukeboxDisplayCfg;
typedef struct {
    u8 width;
    u8 height;
    u8 flags;
    u8 version;
    u8 pad_04[0x3C];
} JukeboxHeader;
typedef struct {
    u8 pad_00[0x08];
    F5_PTR_CELL(u16) tiles;
} JukeboxSubC;
typedef struct {
    u8 pad_00[0x0C];
    F5_PTR_CELL(JukeboxSubC) sub;
} JukeboxObj;
typedef struct {
    u16 id;
    u16 slot;
} JukeboxTexMat;
typedef struct {
    u8 pad_00[0x08];
    F5_PTR_CELL(void) pixels;
    u8 pad_0C[0x1C];
} JukeboxInstRec;
typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 pos_x;
    /* 0x18 */ f32 pos_y;
    /* 0x1C */ u8 pad_1C[0x0C];
    /* 0x28 */ u8 r;
    /* 0x29 */ u8 g;
    /* 0x2A */ u8 b;
    /* 0x2B */ u8 pad_2B[0x11];
} JukeboxLayerRecA;
typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
               F5_PTR_CELL(JukeboxLayerRecA) recs;
} JukeboxLayerMgrA;
typedef struct {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} JukeboxOffsetA;
typedef struct {
               F5_PTR_CELL(const char) title;
    /* 0x04 */ s32 mode;
    /* 0x08 */ s32 submode;
               F5_PTR_CELL(const char) items[8];
    /* 0x2C */ s32 ids[8];
    /* 0x4C */ JukeboxOffsetA offs[9];
    /* 0x70 */ f32 scales[8];
    /* 0x90 */ s32 flags[8];
    /* 0xB0 */ u8 cur;
    /* 0xB1 */ u8 count;
    /* 0xB2 */ s16 base_y;
    /* 0xB4 */ u16 mask;
    /* 0xB6 */ u16 pad_B6;
    /* 0xB8 */ f32 hover_t;
    /* 0xBC */ u8 pad_BC[0x50];
    /* 0x10C */ f32 title_x;
    /* 0x110 */ f32 title_y;
    /* 0x114 */ u8 pad_114[0x04];
} JukeboxMenuA;
typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 pos_x;
    /* 0x18 */ f32 pos_y;
    /* 0x1C */ u8 pad_1C[0x20];
} JukeboxLayerRecB;
typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
               F5_PTR_CELL(JukeboxLayerRecB) recs;
} JukeboxLayerMgrB;
typedef struct {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} JukeboxOffsetB;
typedef struct {
    /* 0x00 */ u8 pad_00[0x0C];
    /* 0x0C */ s32 items[16];
    /* 0x4C */ JukeboxOffsetB offs[9];
    /* 0x70 */ f32 scales[16];
    /* 0xB0 */ u8 selected;
    /* 0xB1 */ u8 count;
    /* 0xB2 */ s16 base_y;
    /* 0xB4 */ u8 pad_B4[0x18];
    /* 0xCC */ f32 pos_x[8];
    /* 0xEC */ f32 pos_y[8];
} JukeboxMenuB;
typedef struct {
    u8 pad_00[0x14];
    F5_PTR_CELL(JukeboxHudItem) items;
} JukeboxHudPanel;
typedef struct {
    u8 pad_00[0x2C];
    s32 enabled[16];
    u8 pad_6C[0x44];
    u8 selected;
    u8 count;
    u16 pad_B2;
    u16 mask;
    u16 pad_B6;
    f32 hover_t;
    f32 color_t;
    u8 pad_C0[0x0C];
    f32 base_x[16];
    f32 header_x;
} JukeboxMenuStateB;
typedef struct {
    u8 rgb[3];
    u8 pad[0x3D];
} JukeboxColorBuf;

extern u32 g_game_state_flags;
extern JukeboxCanvasCtx g_ui_canvas_ctx;
extern f32 g_ui_delta_time;
extern s32 g_jukebox_seq_id;
extern F5_PTR_CELL(JukeboxTexMat) texmat_table;
extern F5_PTR_CELL(JukeboxInstRec) inst_rec_tbl;
extern u8 g_jukebox_task_ctx;
extern JukeboxMenuA g_jukebox_menu;
extern u8 g_jukebox_font_cfg[];
extern const char k_str_s[];
extern s32 g_jukebox_text_cfg_a;
extern s32 g_jukebox_text_cfg_b;
extern const char k_str_srs[];
extern s32 g_jukebox_task_msg;
extern s32 g_options_color_b;

extern void pad_records_pump(void);
extern void ring_cursor_zeroer(void);
extern void dc0_retry_wait(void);
extern void color_rgb_bytes_store(s32, s32, s32);
extern void dl_clear_pass_enable_set(s32);
extern void dl_append_rect_arg_b_set(s32);
extern void dl_append_rect_arg_a_set(s32);
extern void render_state_operand_a_select_from_table(s32);
extern void render_state_operand_b_select_from_table(s32);
extern void sndSeqStop(s32);
extern void sndVolume(s32, s32, s32);
extern void sndSilence(void);
extern s32 sndIsIdle(void);
extern void sndFXStartEx(s32, s32, s32, s32);
extern void sndAddStudioInput(s32, void *);
extern s32 ui_layer_list_build_active_chain(s32, s32);
extern void sound_bank_init(void);
extern void sound_push_song_group(u16);
extern void sound_load_song_data(s32);
extern s32 sound_song_play(u16, s32);
extern void sound_free_song_data(s32);
extern f32 frame_timer_step_dt(void);
extern JukeboxBg *backdrop_jpeg_create(const char *, s32, s32, s32, s32, s32);
extern void pad_button_states_update(void);
extern u32 input_pressed_buttons(s32);
extern void ui_screen_begin(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void ui_screen_end(void);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(s32);
extern void dl_segment_begin(JukeboxCanvasCtx *);
extern void mem_zero_dcache(void *, s32);
extern u16 *blocking_acquire_wrapper(s32);
extern s32 jpeg_open(char *, JukeboxHeader *, s32 *);
extern s32 jpeg_decode_tile(s32, void *, s32);
extern void jpeg_destroy_context(s32);
extern u32 get_string_length(const char *);
extern const char *string_table_get(s32);
extern f32 font_slot_set_centered_scale(s32, u16, f32);
extern void pc_hle_idle_forever(void);
extern unsigned int pc_hle_running_thread(void);
extern void ui_layer_list_set_visible(void *, JukeboxHudItem *, s32);
extern f32 math_ease_in_out_quad(f32);
extern s32 engine_task_alloc_thunk();
extern s32 engine_task_start();
extern s32 msgq_heap_init();
extern void engine_task_destroy(s32);
extern void *heap_alloc(s32, s32);
extern void sync_release_pair_post(u32, u16 *);
extern void font_bank_init(u32, s32, s32, s32);
extern void font_bank_register_layers(s32, s32);
extern void font_bank_set_shadow(s32, s32, s32, void *, s32);
extern void font_set_layout_params(s32, s32, s32);
extern u32 fade_record_create(s32);
extern void backdrop_gradient_tex_init(f32);
extern f32 sinf(f32);
JukeboxMenuA *ui_jukebox_menu_init(u8 page_id);
void ui_jukebox_menu_update(JukeboxMenuB *menu, u32 item_mask, u8 reset_alpha);
void ui_jukebox_menu_input(JukeboxMenuStateB *menu, f32 menu_alpha, u8 update_alpha, u8 slide_items);
void ui_jukebox_text_update(void *menu, s32 track_idx);
void ui_jukebox_task_start(void);
void ui_jukebox_task_stop(void);
void ui_jukebox_task_alloc(s32 slide_idx);
u8 ui_jukebox_task_active(void);
void *ui_jukebox_layer_list(void);
void ui_jukebox_fonts_init(void *bg_sprite, void *display_cfg);
void ui_jukebox_alpha_update(s32 *out_r, s32 *out_g, s32 *out_b, f32 phase);

extern u8 g_display_cfg[];
extern F5Ptr32 g_jukebox_global;
extern F5_PTR_CELL(void) g_jukebox_obj;
extern u32 g_jukebox_task_handle;
extern int sprintf(void *, void *, ...);
extern void heap_free(void *);
extern F5_PTR_CELL(void) g_font_banks[];
extern void *font_slot_set_string(u16, s32, u16, f32, f32);
extern void font_slot_set_alpha(u16, u16, u8);
extern F5Ptr32 g_ui_fade_handle;

void ui_jukebox_run(s32 run_mode) {

    s32 done;
    s32 next_menu;
    s32 next_track;
    s32 substate;
    s32 is_team;
    s32 is_time;
    s32 seq_id;
    const char *bg_name;
    JukeboxBg *bg;
    JukeboxSprite *sprite;
    JukeboxMenuState *menu;
    s32 track;
    s32 slide_idx;
    s32 cur_track;
    s32 state;
    s32 fading_out;
    f32 alpha;
    f32 prev_menu_alpha;
    f32 timer;
    f32 track_fade;
    f32 menu_alpha;

    is_team = (run_mode == JUKEBOX_RUN_TEAM);
    is_time = (run_mode == JUKEBOX_RUN_TIME);

    ui_screen_begin(7, -1, 0, 0, 0, 0, 0, 0, 0, 0);
    ui_jukebox_task_start();
    render_state_operand_a_select_from_table(0);
    render_state_operand_b_select_from_table(0);
    color_rgb_bytes_store(0, 0, 0);
    dl_clear_pass_enable_set(0);
    dl_append_rect_arg_a_set(1);
    dl_append_rect_arg_b_set(0);

    if (is_team) {
        bg_name = "team";
    } else if (is_time) {
        bg_name = "time";
    } else {
        bg_name = "conc00";
    }

    bg = backdrop_jpeg_create(bg_name, 2, 0x40, 0x20, 0, 0);
    fading_out = 0;
    state = JUKEBOX_STATE_MENU_ACTIVE;
    slide_idx = 0;
    alpha = 0.0f;
    done = 0;
    F5_PTR_SET(g_jukebox_obj, void, (void *)(bg));
    track_fade = 0.0f;
    {
        JukeboxSprite *bg_sprite = F5_PTR_GET(bg->sprite, JukeboxSprite);
        bg_sprite->x = (f32)(-((JukeboxScreenCfg *)g_display_cfg)->w / 2);
        menu_alpha = 0.0f;
        bg_sprite->y = (f32)(-((JukeboxScreenCfg *)g_display_cfg)->h / 2);
        bg_sprite->flags |= JUKEBOX_SPRITE_FLAG_VISIBLE;
        do {
            ui_jukebox_fonts_init(bg_sprite, ((JukeboxScreenCfg *)g_display_cfg));
        } while (0);
    }

    menu = ui_jukebox_menu_init(JUKEBOX_PAGE_MAIN);
    if (run_mode != JUKEBOX_RUN_TEAM) {
        track = -1;
        if (run_mode == JUKEBOX_RUN_GALLERY) {
            track = 0x3E;
        }
    } else {
        track = JUKEBOX_TRACK_MAX_IDX;
    }
    cur_track = track;
    prev_menu_alpha = 0.0f;
    seq_id = -1;
    substate = JUKEBOX_GALLERY_SHOWING;
    next_track = 0;
    next_menu = 0;
    timer = 0.0f;

    if (track >= 0) {
        sound_bank_init();
        sndAddStudioInput(0, &g_jukebox_seq_id);
        sndVolume(JUKEBOX_SFX_VOL_DEFAULT, 0, JUKEBOX_VOL_GROUP_MUSIC);
        sndVolume(JUKEBOX_SFX_VOL_DEFAULT, 0x1F4, JUKEBOX_VOL_GROUP_SFX);
        sound_push_song_group(track);
        sound_load_song_data(track);
        seq_id = sound_song_play(track, 0);
    }

    do {
loop_main:
        g_ui_delta_time = frame_timer_step_dt();
        pad_records_pump();
        pad_button_states_update();
        dc0_retry_wait();
        g_ui_canvas_ctx.text_head = 0;
        F5_PTR_SET(g_ui_canvas_ctx.layer_head, JukeboxSprite, NULL);
        g_ui_canvas_ctx.head = 0;

        if (is_team) {
            if (fading_out) {
                alpha -= g_ui_delta_time * 0.5f;
                if (!(alpha < 0.0f)) {
                    goto team_check;
                }
                goto exit_main;
            } else {
                alpha += g_ui_delta_time * 0.5f;
                if (alpha > 1.0f) {
                    alpha = 1.0f;
                }
            }
team_check:
            if (!fading_out && (input_pressed_buttons(0) & F5_PAD_ACCEPT_ANY)) {
                sndFXStartEx(JUKEBOX_SFX_CONFIRM, JUKEBOX_SFX_VOL_DEFAULT, JUKEBOX_SFX_PAN_CENTER, 0);
                sndVolume(0, 0x3E8, JUKEBOX_VOL_GROUP_MUSIC);
                fading_out = 1;
            }
        } else if (is_time) {
            if (fading_out) {
                alpha -= g_ui_delta_time * 2.0f;
                if (!(alpha < 0.0f)) {
                    goto time_check;
                }
                goto exit_main;
            } else {
                alpha += g_ui_delta_time * 2.0f;
                if (alpha > 1.0f) {
                    alpha = 1.0f;
                    timer += g_ui_delta_time;
                }
            }
time_check:
            if (!fading_out && timer > 2.0f) {
                fading_out = 1;
            }
        } else {
            switch (state) {
            case JUKEBOX_STATE_MENU_ACTIVE:
                if (!done && !(track_fade > 0.0f)) {
                    alpha += g_ui_delta_time;
                    prev_menu_alpha = menu_alpha;
                    if (alpha > 1.0f) {
                        alpha = 1.0f;
                    }
                    menu_alpha += g_ui_delta_time;
                    if (menu_alpha > 1.0f) {
                        menu_alpha = 1.0f;
                    }
                    if (menu_alpha >= 1.0f) {
                        u8 old_sel = menu->sel;
                        if (input_pressed_buttons(0) & F5_PAD_NEXT_ANY) {
                            do {
                                menu->sel++;
                                if (menu->sel == menu->count) {
                                    menu->sel = 0;
                                }
                            } while (!((menu->enabled_mask >> menu->sel) & 1) ||
                                     menu->item_type[menu->sel] == 0 ||
                                     menu->item_type[menu->sel] == 8);
                        }
                        if (input_pressed_buttons(0) & F5_PAD_PREV_ANY) {
                            do {
                                menu->sel--;
                                if (menu->sel == INVALID_IDX_U8) {
                                    menu->sel = menu->count - 1;
                                }
                            } while (!((menu->enabled_mask >> menu->sel) & 1) ||
                                     menu->item_type[menu->sel] == 0 ||
                                     menu->item_type[menu->sel] == 8);
                        }
                        if (menu->sel != old_sel) {
                            sndFXStartEx(JUKEBOX_SFX_MOVE, JUKEBOX_SFX_VOL_DEFAULT, JUKEBOX_SFX_PAN_CENTER, 0);
                            menu->hover_t = 0;
                            menu->hover_scale = 0.5f;
                        }
                        if (input_pressed_buttons(0) & (B_BUTTON | L_TRIG)) {
                            if (menu->mode != JUKEBOX_PAGE_MAIN) {
                                if (menu->next_menu != menu->mode) {
                                    next_menu = menu->next_menu;
                                    sndFXStartEx(JUKEBOX_SFX_CONFIRM, JUKEBOX_SFX_VOL_DEFAULT, JUKEBOX_SFX_PAN_CENTER, 0);
                                    goto set_state_switch;
                                }
                            } else {
                                goto do_menu_exit;
                            }
                        }
                        if (input_pressed_buttons(0) & F5_PAD_CONFIRM) {
                            switch (menu->item_type[menu->sel]) {
                            case JUKEBOX_ITEM_EXIT:
                                if (menu->mode == JUKEBOX_PAGE_MAIN) {
do_menu_exit:
                                    sndVolume(0, 0x3E8, JUKEBOX_VOL_GROUP_MUSIC);
                                    fading_out = 1;
                                }
                                sndFXStartEx(JUKEBOX_SFX_CONFIRM, JUKEBOX_SFX_VOL_DEFAULT, JUKEBOX_SFX_PAN_CENTER, 0);
                                next_menu = menu->next_menu;
                                goto set_state_switch;
                            case JUKEBOX_ITEM_SUBMENU:
                                next_menu = menu->item_target[menu->sel];
                                if (next_menu != JUKEBOX_PAGE_PLAYER || (g_game_state_flags & GAME_OPT_CHEAT_CONCERT_HALL)) {
                                    sndFXStartEx(JUKEBOX_SFX_CONFIRM, JUKEBOX_SFX_VOL_DEFAULT, JUKEBOX_SFX_PAN_CENTER, 0);
set_state_switch:
                                    state = JUKEBOX_STATE_MENU_SWITCH;
                                } else {
                                    sndFXStartEx(JUKEBOX_SFX_LOCKED, JUKEBOX_SFX_VOL_DEFAULT, JUKEBOX_SFX_PAN_CENTER, 0);
                                }
                                break;
                            case JUKEBOX_ITEM_ART_GALLERY:
                                if (!(g_game_state_flags & GAME_OPT_CHEAT_ART_GALLERY)) {
                                    sndFXStartEx(JUKEBOX_SFX_LOCKED, JUKEBOX_SFX_VOL_DEFAULT, JUKEBOX_SFX_PAN_CENTER, 0);
                                } else {
                                    sndFXStartEx(JUKEBOX_SFX_CONFIRM, JUKEBOX_SFX_VOL_DEFAULT, JUKEBOX_SFX_PAN_CENTER, 0);
                                    do {
                                        slide_idx = -1;
                                    } while (0);
                                    timer = 30.0f;
                                    state = JUKEBOX_STATE_GALLERY_VIEW;
                                    substate = JUKEBOX_GALLERY_SHOWING;
                                }
                                break;
                            case JUKEBOX_ITEM_PREV_TRACK:
                                sndFXStartEx(JUKEBOX_SFX_CONFIRM, JUKEBOX_SFX_VOL_DEFAULT, JUKEBOX_SFX_PAN_CENTER, 0);
                                track--;
                                if (track < 0) {
                                    track = JUKEBOX_TRACK_MAX_IDX;
                                }
                                ui_jukebox_text_update(menu, track);
                                break;
                            case JUKEBOX_ITEM_NEXT_TRACK:
                                sndFXStartEx(JUKEBOX_SFX_CONFIRM, JUKEBOX_SFX_VOL_DEFAULT, JUKEBOX_SFX_PAN_CENTER, 0);
                                track++;
                                if (track == JUKEBOX_TRACK_COUNT) {
                                    track = 0;
                                }
                                ui_jukebox_text_update(menu, track);
                                break;
                            case JUKEBOX_ITEM_PLAY_TRACK:
                                if (track_fade == 0.0f) {
                                    sndVolume(0, 0x3E8, JUKEBOX_VOL_GROUP_MUSIC);
                                    sndFXStartEx(JUKEBOX_SFX_CONFIRM, JUKEBOX_SFX_VOL_DEFAULT, JUKEBOX_SFX_PAN_CENTER, 0);
                                    track_fade = 0.001f;
                                    next_track = track;
                                }
                                break;
                            }
                        }
                    }
                }
                break;

            case JUKEBOX_STATE_MENU_SWITCH:
                if (fading_out) {
                    alpha -= g_ui_delta_time;
                    if (alpha < 0.0f) {
                        alpha = 0.0f;
                    }
                }
                menu_alpha -= g_ui_delta_time;
                if (menu_alpha < 0.0f) {
                    menu_alpha = 0.0f;
                    if (fading_out) {
                        done = 1;
                    }
                    ui_jukebox_menu_init(next_menu);
                    if (next_menu == JUKEBOX_PAGE_PLAYER) {
                        ui_jukebox_text_update(menu, cur_track);
                    }
                    state = JUKEBOX_STATE_MENU_ACTIVE;
                }
                break;

            case JUKEBOX_STATE_GALLERY_VIEW:
                menu_alpha -= g_ui_delta_time;
                if (menu_alpha < 0.0f) {
                    menu_alpha = 0.0f;
                }
                switch (substate) {
                case JUKEBOX_GALLERY_SHOWING:
                    alpha += g_ui_delta_time;
                    if (alpha > 1.0f) {
                        alpha = 1.0f;
                    }
                    timer += g_ui_delta_time;
                    if (timer > 30.0f || (input_pressed_buttons(0) & F5_PAD_HORIZ_ANY)) {
                        if (input_pressed_buttons(0) & F5_PAD_HORIZ_ANY) {
                            sndFXStartEx(JUKEBOX_SFX_MOVE, JUKEBOX_SFX_VOL_DEFAULT, JUKEBOX_SFX_PAN_CENTER, 0);
                        }
                        if (!(input_pressed_buttons(0) & F5_PAD_LEFT_ANY)) {
                            do {
                                slide_idx++;
                            } while (0);
                            if (slide_idx >= JUKEBOX_GALLERY_SLIDE_COUNT) {
                                slide_idx = 0;
                            }
                        } else {
                            slide_idx--;
                            if (slide_idx < 0) {
                                slide_idx = JUKEBOX_GALLERY_SLIDE_MAX;
                            }
                        }
                        substate = JUKEBOX_GALLERY_NEXT_LOAD;
                    } else if (input_pressed_buttons(0) & (B_BUTTON | L_TRIG)) {
                        substate = JUKEBOX_GALLERY_EXITING;
                    }
                    break;

                case JUKEBOX_GALLERY_NEXT_LOAD:
                    if (alpha > 0.0f) {
                        alpha -= g_ui_delta_time;
                        if (alpha < 0.0f) {
                            alpha = 0.0f;
                            ui_jukebox_task_alloc(slide_idx);
                        }
                    }
                    if (ui_jukebox_task_active() && alpha == 0.0f) {
                        timer = 0.0f;
                        substate = JUKEBOX_GALLERY_SHOWING;
                    }
                    break;

                case JUKEBOX_GALLERY_EXITING:
                    if (alpha > 0.0f) {
                        alpha -= g_ui_delta_time;
                        if (alpha < 0.0f) {
                            alpha = 0.0f;
                            ui_jukebox_task_alloc(-1);
                        }
                    }
                    if (ui_jukebox_task_active() && alpha == 0.0f) {
                        state = JUKEBOX_STATE_MENU_ACTIVE;
                    }
                    break;
                }
                break;
            }
            if (done) {
                goto exit_main;
            }
            if (track_fade > 0.0f) {
                track_fade += g_ui_delta_time;
                if (track_fade > 1.1f) {
                    sndSeqStop(seq_id);
                    sound_free_song_data(cur_track);
                    do {
                        cur_track = next_track;
                        sound_push_song_group(cur_track);
                    } while (0);
                    sound_load_song_data(cur_track);
                    sndVolume(JUKEBOX_VOL_MAX, 0, JUKEBOX_VOL_GROUP_MUSIC);
                    seq_id = sound_song_play(cur_track, 0);
                    track_fade = 0.0f;
                }
            }
            ui_jukebox_menu_input(menu, menu_alpha, menu_alpha != prev_menu_alpha, 0);
            if (cur_track == track && menu->sel != 1 && menu->mode == JUKEBOX_PAGE_PLAYER) {
                sprite = (JukeboxSprite *)&F5_PTR_GET(F5_PTR(JukeboxGlobal, g_jukebox_global)->items, JukeboxHudItem)[1];
                sprite->r = 0xFF;
                sprite->g = 0xFF;
                sprite->b = 0xFF;
            }
            g_ui_canvas_ctx.text_head = ui_layer_list_build_active_chain(ui_jukebox_layer_list(), -1);
        }

        dl_clear_pass_enable_set(alpha == 0.0f);
        sprite = F5_PTR_GET(((JukeboxBg *)F5_PTR_GET(g_jukebox_obj, void))->sprite, JukeboxSprite);
        if (alpha < 1.0f) {
            render_state_operand_a_select_from_table(1);
            render_state_operand_b_select_from_table(0);
        } else {
            render_state_operand_a_select_from_table(0);
            render_state_operand_b_select_from_table(0);
        }
        sprite->r = (u8)(u32)(alpha * 255.0f);
        sprite->g = (u8)(u32)(alpha * 255.0f);
        sprite->b = (u8)(u32)(alpha * 255.0f);
        sprite->a = 0xFF;
        F5_PTR_SET(sprite->next, struct JukeboxSprite, F5_PTR_GET(g_ui_canvas_ctx.layer_head, JukeboxSprite));
        F5_PTR_SET(g_ui_canvas_ctx.layer_head, JukeboxSprite, sprite);
        ring_cursor_zeroer();
        dl_segment_begin(&g_ui_canvas_ctx);
        dl_frame_seal();
        frame_post_seal_gc(INVALID_IDX_U8);
        goto loop_main;
    } while (0);

exit_main:
    ui_jukebox_task_stop();
    sndSilence();
    while (!sndIsIdle()) {
    }
    ui_screen_end();
}

const char k_str_s[8] = "\"%s\"";
const char k_str_srs[4] = "SRS";

void ui_jukebox_assets_load(void) {

    char name[0x40];
    JukeboxHeader hdr;
    s32 out;
    u32 count;

    mem_zero_dcache(&hdr, 0x20);
    hdr.width = 0x40;
    hdr.height = 0x20;
    hdr.version = 2;
    count = (((JukeboxDisplayCfg *)g_display_cfg)->w * ((JukeboxDisplayCfg *)g_display_cfg)->h) / 2048;

    while (1) {
        u16 *msg = blocking_acquire_wrapper(g_jukebox_task_handle);
        s32 handle;
        u32 tile_idx;

        sprintf(name, "backdrop/conc%02d", *msg);
        handle = jpeg_open(name, &hdr, &out);
        for (tile_idx = 0; tile_idx < count; tile_idx++) {
            u16 tex_id = F5_PTR_GET(F5_PTR_GET(((JukeboxObj *)F5_PTR_GET(g_jukebox_obj, void))->sub, JukeboxSubC)->tiles, u16)[tile_idx];
            u16 slot = F5_PTR_GET(texmat_table, JukeboxTexMat)[tex_id].slot;
            JukeboxInstRec *rec = &F5_PTR_GET(inst_rec_tbl, JukeboxInstRec)[slot];
            jpeg_decode_tile(handle, F5_PTR_GET(rec->pixels, void), 1);
        }
        jpeg_destroy_context(handle);
        heap_free(msg);
        g_jukebox_task_ctx = 1;
    }
}

static inline void jukebox_set_chan(u8 *dst, u32 chan_val) {
    if (chan_val >= 0x100U) {
        chan_val = 0xFF;
    }
    *dst = chan_val;
}

JukeboxMenuA *ui_jukebox_menu_init(u8 page_id) {

    u32 item_idx;
    s32 title_y;
    JukeboxLayerRecA *rec;

    mem_zero_dcache(&g_jukebox_menu, sizeof(JukeboxMenuA));
    g_jukebox_menu.submode = page_id;
    g_jukebox_menu.mode = page_id;
    g_jukebox_menu.base_y = 0x28;
    for (item_idx = 0; item_idx < 8; item_idx++) {
        g_jukebox_menu.scales[item_idx] = 0.75f;
    }

    item_idx = 0;
    switch (page_id) {
        case JUKEBOX_PAGE_MAIN:
            F5_PTR_SET(g_jukebox_menu.title, const char, "");
            F5_PTR_SET(g_jukebox_menu.items[0], const char, string_table_get(0x12E));
            g_jukebox_menu.ids[0] = JUKEBOX_ITEM_SUBMENU;
            g_jukebox_menu.flags[0] = JUKEBOX_PAGE_PLAYER;
            F5_PTR_SET(g_jukebox_menu.items[1], const char, string_table_get(0x12F));
            g_jukebox_menu.ids[1] = JUKEBOX_ITEM_ART_GALLERY;
            F5_PTR_SET(g_jukebox_menu.items[2], const char, string_table_get(0xE5));
            item_idx = 3;
            g_jukebox_menu.ids[2] = JUKEBOX_ITEM_EXIT;
            g_jukebox_menu.offs[8].y = 0x11;
            g_jukebox_menu.offs[2].x = 0xBE;
            g_jukebox_menu.offs[1].x = 0xBE;
            g_jukebox_menu.offs[0].x = 0xBE;
            g_jukebox_menu.offs[1].y = 0x46;
            g_jukebox_menu.offs[0].y = 0x46;
            g_jukebox_menu.offs[2].y = 0x57;
            break;
        case JUKEBOX_PAGE_PLAYER:
            F5_PTR_SET(g_jukebox_menu.title, const char, "");
            g_jukebox_menu.submode = JUKEBOX_PAGE_MAIN;
            F5_PTR_SET(g_jukebox_menu.items[0], const char, "prev");
            g_jukebox_menu.ids[0] = JUKEBOX_ITEM_PREV_TRACK;
            F5_PTR_SET(g_jukebox_menu.items[1], const char, "song");
            g_jukebox_menu.ids[1] = JUKEBOX_ITEM_PLAY_TRACK;
            F5_PTR_SET(g_jukebox_menu.items[2], const char, "next");
            g_jukebox_menu.ids[2] = JUKEBOX_ITEM_NEXT_TRACK;
            g_jukebox_menu.offs[0].x = -0xD7;
            g_jukebox_menu.offs[2].x = 0xD7;
            g_jukebox_menu.offs[0].y = 0xB9;
            g_jukebox_menu.offs[1].y = 0x95;
            g_jukebox_menu.offs[2].y = 0x71;
            g_jukebox_menu.cur = 2;
            item_idx = 3;
            break;
    }

    g_jukebox_menu.count = item_idx;
    g_jukebox_menu.mask = 0;
    for (item_idx = 0; item_idx < g_jukebox_menu.count; item_idx++) {
        if (get_string_length(F5_PTR_GET(g_jukebox_menu.items[item_idx], const char)) != 0) {
            g_jukebox_menu.mask |= (1 << item_idx);
        }
    }

    while ((((g_jukebox_menu.mask >> g_jukebox_menu.cur) ^ 1) & 1) || g_jukebox_menu.ids[g_jukebox_menu.cur] == 0) {
        g_jukebox_menu.cur++;
    }

    ui_jukebox_menu_update(&g_jukebox_menu, (1 << g_jukebox_menu.count) - 1, 1);
    title_y = g_jukebox_menu.base_y - 0x48;
    title_y -= g_jukebox_menu.count * 0x12;
    title_y += g_jukebox_menu.offs[8].y;
    font_slot_set_string(4, F5_PTR_GET(g_jukebox_menu.title, const char), 8, (f32)(g_jukebox_menu.offs[8].x - 0x100), (f32)title_y);
    jukebox_set_chan(&F5_PTR_GET(((JukeboxLayerMgrA *)F5_PTR_GET(g_font_banks[4], void))->recs, JukeboxLayerRecA)[8].r, g_jukebox_font_cfg[0]);
    jukebox_set_chan(&F5_PTR_GET(((JukeboxLayerMgrA *)F5_PTR_GET(g_font_banks[4], void))->recs, JukeboxLayerRecA)[8].g, g_jukebox_font_cfg[1]);
    jukebox_set_chan(&F5_PTR_GET(((JukeboxLayerMgrA *)F5_PTR_GET(g_font_banks[4], void))->recs, JukeboxLayerRecA)[8].b, g_jukebox_font_cfg[2]);
    rec = &F5_PTR_GET(((JukeboxLayerMgrA *)F5_PTR_GET(g_font_banks[4], void))->recs, JukeboxLayerRecA)[8];
    g_jukebox_menu.title_x = rec->pos_x;
    g_jukebox_menu.title_y = rec->pos_y;
    g_jukebox_menu.hover_t = 0.0f;
    return &g_jukebox_menu;
}

void ui_jukebox_menu_update(JukeboxMenuB *menu, u32 item_mask, u8 reset_alpha) {

    u32 item_idx;

    for (item_idx = 0; item_idx < menu->count; item_idx++) {
        if (item_mask & (1 << item_idx)) {
            JukeboxLayerRecB *rec;
            f32 x = menu->offs[item_idx].x - 0x100;
            f32 y = (f32)(item_idx * 0x24) - (f32)(menu->count * 0x24) * 0.5f + menu->base_y + menu->offs[item_idx].y;
            font_slot_set_string(4, menu->items[item_idx], item_idx, x, y);
            font_slot_set_centered_scale(4, item_idx, menu->scales[item_idx]);
            if (reset_alpha) {
                font_slot_set_alpha(4, item_idx, 0);
            }
            rec = &F5_PTR_GET(((JukeboxLayerMgrB *)F5_PTR_GET(g_font_banks[4], void))->recs, JukeboxLayerRecB)[item_idx];
            menu->pos_x[item_idx] = rec->pos_x;
            menu->pos_y[item_idx] = rec->pos_y;
        }
    }
}

void ui_jukebox_menu_input(JukeboxMenuStateB *menu, f32 menu_alpha, u8 update_alpha, u8 slide_items) {

    JukeboxColorBuf highlight_col;
    s32 r;
    s32 g;
    s32 b;
    f32 slide_dist;
    s32 alpha;
    u8 alpha_byte;
    s32 slide_dir;
    s32 item_idx;
    JukeboxHudItem *item;

    menu->color_t += g_ui_delta_time;
    ui_jukebox_alpha_update(&r, &g, &b, menu->color_t);
    highlight_col.rgb[0] = (r < 0x100) ? r : 0xFF;
    highlight_col.rgb[1] = (g < 0x100) ? g : 0xFF;
    highlight_col.rgb[2] = (b < 0x100) ? b : 0xFF;
    alpha = (s32)(math_ease_in_out_quad(menu_alpha) * 255.0f);
    slide_dist = 250.0f;
    slide_dir = 0;
    if (slide_items != 0) {
        item = &F5_PTR_GET(F5_PTR(JukeboxHudPanel, g_jukebox_global)->items, JukeboxHudItem)[8];
        item->x = menu->header_x + (math_ease_in_out_quad(1.0f - menu_alpha) * slide_dist);
        slide_dist = 300.0f;
        slide_dir = 1;
    }
    alpha_byte = (u8)alpha;
    for (item_idx = 0; item_idx < menu->count; item_idx++) {
        if ((menu->mask >> item_idx) & 1) {
            u8 *rgb;
            rgb = g_jukebox_font_cfg;
            if (item_idx == menu->selected) {
                rgb = highlight_col.rgb;
            }
            if (menu->enabled[item_idx] == 0) {
                rgb = g_jukebox_font_cfg;
            }
            item = &F5_PTR_GET(((JukeboxHudPanel *)F5_PTR_GET(g_font_banks[4], void))->items, JukeboxHudItem)[item_idx];
            item->r = rgb[0];
            item->g = rgb[1];
            item->b = rgb[2];
            if (item_idx == menu->selected) {
                item->shadow_x = (s8)((s32)((-menu->hover_t) * 4.0f));
                item->shadow_y = (s8)((s32)(menu->hover_t * 4.0f));
            } else {
                item->shadow_x = -8;
                item->shadow_y = 8;
            }
            if (update_alpha != 0) {
                item->a = alpha;
                if (slide_items != 0) {
                    f32 ease_t = math_ease_in_out_quad(1.0f - menu_alpha);
                    f32 item_x = menu->base_x[item_idx];
                    do {
                        if (slide_dir != 0) {
                            ease_t = -ease_t;
                        }
                        ease_t *= slide_dist;
                    } while (0);
                    item_x += ease_t;
                    item->x = item_x;
                    slide_dir ^= 1;
                    slide_dist += 50.0f;
                }
            }
            ui_layer_list_set_visible(F5_PTR(void, g_ui_fade_handle), item, item->a != 0);
        }
    }

    if ((menu->hover_t < 2.0f) || (menu_alpha < 1.0f)) {
        menu->hover_t += g_ui_delta_time * 14.0f;
        if (menu->hover_t >= 2.0f) {
            menu->hover_t = 2.0f;
        }
    }
    font_slot_set_alpha(4, 8, alpha_byte);
}

void ui_jukebox_text_update(void *menu, s32 track_idx) {

    sprintf(&g_jukebox_text_cfg_b, &k_str_s, (&g_jukebox_text_cfg_a)[track_idx]);
    F5_PTR_SET(((JukeboxMenuA *)menu)->items[1], const char, (const char *)&g_jukebox_text_cfg_b);
    ui_jukebox_menu_update(menu, 7, 0);
}

void ui_jukebox_task_start(void) {

    s32 task;

    g_jukebox_task_ctx = 1;
    g_jukebox_task_handle = msgq_heap_init(0x10);
    task = engine_task_alloc_thunk(4, 0x1000, 5, &ui_jukebox_assets_load, &k_str_srs);
    g_jukebox_task_msg = task;
    engine_task_start(task);
}

void ui_jukebox_task_stop(void) {

    engine_task_destroy(g_jukebox_task_msg);
    heap_free(g_jukebox_task_handle);
}

void ui_jukebox_task_alloc(s32 slide_idx) {

    u16 *msg_buf;
    u32 msg_queue;

    g_jukebox_task_ctx = 0;
    msg_buf = (u16 *)heap_alloc(0xC, 0);
    msg_queue = g_jukebox_task_handle;
    *msg_buf = slide_idx + 1;
    sync_release_pair_post(msg_queue, msg_buf);
}

u8 ui_jukebox_task_active(void) {
    return g_jukebox_task_ctx;
}

void *ui_jukebox_layer_list(void) {

    return F5_PTR(void, g_ui_fade_handle);
}

void ui_jukebox_fonts_init(void *bg_sprite, void *display_cfg) {

    render_state_operand_a_select_from_table(0);
    render_state_operand_b_select_from_table(0);
    g_ui_fade_handle = fade_record_create(0x40);
    font_bank_init(g_ui_fade_handle, 4, 0xA, 0x20);
    font_bank_init(g_ui_fade_handle, 5, 3, 0x10);
    font_bank_set_shadow(4, -8, 8, &g_options_color_b, 0xF5);
    font_bank_register_layers(5, 0x14);
    font_bank_register_layers(4, 0x14);
    font_set_layout_params(2, 0x200, 0);
    backdrop_gradient_tex_init(150.0f);
}

void ui_jukebox_alpha_update(s32 *out_r, s32 *out_g, s32 *out_b, f32 phase) {
    f32 half_sin;
    f32 pulse_t;

    half_sin = sinf(phase * 3.5f) * 0.5f;
    *out_b = 0xFF;
    *out_g = 0xFF;
    pulse_t = half_sin + 0.5f;
    *out_r = 0xFF;
    *out_g = (s32)(((f32)*out_g * pulse_t * 0.775f) + 0.225f);
    *out_b = (s32)(((f32)*out_b * pulse_t * 0.968f) + 0.032f);
}
