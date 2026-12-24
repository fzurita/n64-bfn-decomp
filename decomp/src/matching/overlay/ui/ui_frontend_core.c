/* Merged Pure-C TU: overlay/ui/ui_frontend_core (23 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"

#define UI_TEXT_SLOT_POOL_MAX     19
#define UI_ICON_TEX_BASE_FLAGS    0x20100
#define UI_ICON_FLAG_DEFERRED     0x20000
#define UI_ICON_TILE_BYTES        0x1000
#define UI_TEXT_FLAGS_DEFAULT     0x51
#define UI_TEXT_FLAGS_SHADOW      0x291
#define UI_TEXT_STYLE_POS_MASK    0x10
#define UI_SFX_VOL_MAX            0x7F
#define UI_SFX_PAN_CENTER         0x40

typedef enum UiAnimCurveMode {
    UI_ANIM_CURVE_LINEAR     = 0,
    UI_ANIM_CURVE_EASE_OUT   = 1,
    UI_ANIM_CURVE_BOUNCE     = 3,
    UI_ANIM_CURVE_SINE_PULSE = 4
} UiAnimCurveMode;

typedef struct {
    u16 w;
    u16 h;
    u8 aa_mode;
    u8 dither_mode;
    u8 fb_count;
    u8 clear_r;
    u8 clear_g;
    u8 clear_b;
    u16 clear_flag;
    u16 gamma;
    u16 zbuf_kb;
    u16 fb_kb;
    u16 pad_12;
    s32 rect_a;
    s32 rect_b;
    u16 aux_kb;
    u16 pad_1E;
    s32 vi_mode;
    s32 pad_24;
} UiScreenCfg;
typedef struct {
    u8 pad_00[0x6];
    s16 color_depth;
    u16 width;
    u16 height;
    u8 fb_count;
    u8 pad_0D[3];
    s32 clear_flag;
    u8 clear_r;
    u8 clear_g;
    u8 clear_b;
    u8 pad_17;
    u16 gamma;
    u16 pad_1A;
    s32 heap_size;
    u8 pad_20[4];
    s16 vtx_pool;
    u16 pad_26;
    s32 fb_size;
    s32 aux_size;
    s32 zbuf_size;
    s16 dl_size_a;
    s16 dl_size_b;
    s16 mtx_pool;
    u8 pad_3A[4];
    s16 aa_mode;
    s16 dither_mode;
    u16 pad_42;
    s32 vi_mode;
} UiDisplayCfg;
typedef struct {
    F5_PTR_CELL(void *) head;
    u16 count;
} UiFadePool;
typedef struct {
    u8 pad_00[4];
    s16 dirty;
} UiTextSlot;
typedef struct {
    u8 pad_00[0x10];
    u16 w;
    u16 h;
    s16 half_w;
    s16 half_h;
    f32 fov_deg;
    f32 persp_scale;
    f32 persp_dist;
    f32 view_mtx[16];
    u8 pad_64[0x20];
} UiCanvasView;
typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
               F5_PTR_CELL(u8) glyph_table;
} UiFontAtlas;
typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 text_flags;
    /* 0x14 */ f32 x;
    /* 0x18 */ f32 y;
    /* 0x1C */ u8 pad_1c[4];
    /* 0x20 */ f32 sx;
    /* 0x24 */ f32 sy;
    /* 0x28 */ u8 r;
    /* 0x29 */ u8 g;
    /* 0x2A */ u8 b;
    /* 0x2B */ u8 a;
} UiPausedTextBox;
typedef struct {
    u16 count;      /* 0x00 */
    u16 pad_02;     /* 0x02 */
    F5_PTR_CELL(void) file_name;   /* 0x04 */
    u16 w;          /* 0x08 */
    u16 h;          /* 0x0A */
    u32 flags;      /* 0x0C */
    u32 pad_10;     /* 0x10 */
    s16 start_idx;  /* 0x14 */
    s16 pad_16;     /* 0x16 */
} UiIconEntry;
typedef struct {
    u8 pad_00[0x24];
    F5_PTR_CELL(UiIconEntry *) groups; /* 0x24 */
} UiScreenIconCfg;
typedef struct {
    s16 id;
    u8 name[0x3E];
} UiIconTexDesc;
typedef struct {
    u8 pad_00[0x24];
    F5_PTR_CELL(void) tex_name;    /* 0x24 */
    u16 w;          /* 0x28 */
    u16 h;          /* 0x2A */
    u8 tiled;      /* 0x2C */
    u8 pad_2D[3];
    u32 flags;      /* 0x30 */
    u8 pad_34[0x0C];
} UiIconTexInfo;
typedef struct {
    u16 count;
    u16 tex_slot;
    s32 file_name;
    u16 loaded;
    u16 pad0A;
    u32 flags;
    u8 pad_10[0x08];
} UiIconReloadEntry;
typedef struct {
    u8 pad_00[0x24];
    F5_PTR_CELL(UiIconReloadEntry *) entries;
} UiIconReloadSlot;
typedef struct {
    /* 0x00 */ s16 id;
    /* 0x02 */ u8 pad_02[0x3E];
} UiIconFileTexDesc;
typedef struct {
    /* 0x00 */ u32 size;
    /* 0x04 */ u8 hdr[0x28];
    /* 0x2C */ s16 width;
    /* 0x2E */ s16 height;
    /* 0x30 */ u8 fmt;
    /* 0x31 */ u8 bpp;
    /* 0x32 */ u8 pad_32[0x02];
    /* 0x34 */ u32 flags;
    /* 0x38 */ u8 data[4];
} UiIconFileChunk;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} UiTextColor;
typedef struct {
    s32 font_idx;
    f32 x;
    f32 y;
    f32 sx;
    f32 sy;
    UiTextColor text_color;
    s32 has_shadow;
    u8 shadow_flag;
    u8 shadow_dx;
    u8 shadow_flag2;
    u8 shadow_dy;
    UiTextColor shadow_color;
    s8 spacing_x;
    s8 spacing_y;
    u16 flags;
} UiTextStyle;
typedef struct {
    s16 x;
    s16 y;
} UiGlyphPos;
typedef struct {
    u32 header;
    u16 count;
    u16 pad6;
    F5_PTR_CELL(u16) glyphs;
    F5_PTR_CELL(UiGlyphPos) glyph_pos;
    s32 flags;
    f32 x;
    f32 y;
    u32 list_flags;
    f32 sx;
    f32 sy;
    UiTextColor text_color;
    u8 pad_2C[8];
    UiTextColor shadow_color;
    u8 shadow_dx;
    u8 shadow_dy;
    u8 shadow_alpha;
} UiTextObj;
typedef struct {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 pad_01[0x3];
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 cur_x;
    /* 0x10 */ f32 cur_y;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s32 elapsed;
} UiAnimTrackIn;
typedef struct {
    /* 0x00 */ u8 mode;
    /* 0x01 */ u8 pad_01[0x3];
    /* 0x04 */ f32 start_val;
    /* 0x08 */ f32 end_val;
    /* 0x0C */ f32 delay_in;
    /* 0x10 */ f32 delay_out;
    /* 0x14 */ f32 duration;
    /* 0x18 */ f32 elapsed;
} UiAnimTrack;
typedef struct {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ u16 w;
    /* 0x06 */ u16 h;
               F5_PTR_CELL(u16) txt;
    /* 0x0C */ s32 sort_key;
    /* 0x10 */ s32 user_data;
    /* 0x14 */ f32 x;
    /* 0x18 */ f32 y;
    /* 0x1C */ u8 pad_1c[4];
    /* 0x20 */ f32 sx;
    /* 0x24 */ f32 sy;
    /* 0x28 */ u8 pad_28[0x3C - 0x28];
} UiPlacedLayer;
typedef struct {
    f32 x;
    f32 y;
    f32 sx;
    f32 sy;
} UiRect;
typedef struct {
    u8 pad_00[0x14];
    u16 start_offset;
    u8 pad_16[2];
} UiIconGroupRef;
typedef struct {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ u16 active;
} UiTextSlotObj;
typedef struct UiTextListNode {
               F5_PTR_CELL(struct UiTextListNode) next;
    /* 0x04 */ u16 active;
    /* 0x06 */ u8 pad_06[0x25];
    /* 0x2B */ u8 alpha;
} UiTextListNode;
typedef struct {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 pad_01[0x13];
    /* 0x14 */ f32 duration;
    /* 0x18 */ f32 elapsed;
} UiAnimTrackOut;

extern s32 g_data_drive;
extern f32 g_frame_dt;
extern u8 g_current_level_id;
extern u8 g_is_low_ram_4mb;
extern s32 g_ui_cur_screen_cfg;
extern UiCanvasView g_ui_canvas_ctx;
extern u16 g_ui_slider_tex;
extern UiDisplayCfg g_ui_saved_display_cfg;
extern u8 g_display_cfg_prev[];
extern s32 g_ui_layer_count;
extern s32 g_ui_rect_count;
extern u8 g_game_paused;
extern const char k_str_industria[];
extern F5_PTR_CELL(UiPausedTextBox) g_ui_paused_label;
extern F5_PTR_CELL(u16) g_ui_string_table_offsets;
extern F5_PTR_CELL(u8) g_ui_icon_tex_buf;
extern s32 g_ui_initialized;
extern f32 g_ui_delta_time;
extern F5_PTR_CELL(void) scene_bundle_arm_p;
extern F5_PTR_CELL(void) scene_seal_handle_p;
extern s32 g_ui_music_song;
extern s32 g_ui_speech_stream;
extern const char k_str_speech[];
extern s32 k_ui_studio_input;

extern void color_rgb_bytes_store(u8, u8, u8);
extern void render_state_operand_a_select_from_table(s32);
extern void render_state_operand_b_select_from_table(s32);
extern void dl_append_rect_arg_a_set(s32);
extern void dl_append_rect_arg_b_set(s32);
extern void dl_clear_pass_enable_set(s32);
extern void mem_zero_dcache(void *, s32);
extern void matrix_identity_init(f32 *);
extern void *heap_alloc(s32, s32);
extern void c_memcpy(void *, void *, s32);
extern s32 drive_mount_load(const char *);
extern void level_load_core_dispatch(UiDisplayCfg *);
extern UiFadePool *fade_record_create(s32);
extern void ui_layer_list_remove(UiFadePool *, void *);
extern void hob_model_init(s32, s32);
extern void opkg_worker_start(s32);
extern void tpool_init(void);
extern u16 tex_load_raw_rm(const char *, s32, s32);
extern void string_table_load(const char *);
extern void backdrop_tile_heights_clear(void);
extern void pad_button_states_reset(void);
extern void jpeg_stream_start(s32);
extern void eeprom_async_task_start(void);
extern void fx_rand_seed_set_alt(s32);
extern UiFontAtlas *font_atlas_load(void *, s32, s32);
extern void text_box_set_scale(UiPausedTextBox *, f32, f32);
extern u32 string_table_get(s32);
extern s16 tex_desc_relay(UiIconTexDesc *, UiIconTexInfo *);
extern void texmat_link_consumer_a(u16, void *);
extern void jpeg_stream_wait(void);
extern void heap_free(void *);
extern void drive_ring_post_close(s32);
extern void drive_ring_post_read(s32, s32, s32, s32, void *);
extern s32 drive_entry_stored_size(s32, s32);
extern s32 drive_entry_size_field_select(s32, s32);
extern void texture_mip_chain_upload_with_extra_level(u8 *, u32, s16, s16, s32, s32, void *, void *);
extern void tex_hdr_relocate(void *, void *);
extern f32 fsin(f32);
extern f32 fcos(f32);
extern void fb_display_mode_reinit_cycle(void);
extern void present_barrier_and_frame_record_drain(void);
extern void eeprom_async_task_stop(void);
extern void sndSilence(void);
extern s32 sndIsIdle(void);
extern void streamExit(void);
extern void jpeg_stream_stop(void);
extern void tpool_shutdown(void);
extern void hob_model_shutdown(void);
extern void string_table_free(void);
extern void drive_mount_release(s32);
extern s32 sndVolume();
extern s32 sndAddStudioInput();
extern s32 streamSetTable();
extern s32 streamInit();
extern s32 sound_bank_init();
extern s32 sound_push_song_group();
extern s32 sound_load_song_data();
extern s32 sound_song_play();
extern s32 sndFXStartEx();
extern s32 sndFXPitchbend();
extern void ui_layer_list_insert_sorted(void *, UiPlacedLayer *, u8, s32);
extern void ui_layer_list_set_visible(void *, UiPlacedLayer *, s32);
void ui_fonts_load(s32 alt_paused_str, s32 load_small_font, s32 load_large_font);
void ui_icon_textures_load_all(void);
void ui_icon_textures_reload(void);
void ui_icon_texture_load_file(s32 file_name_ptr, s32 register_tex, s32 upload_mips, s32 tex_slot_idx, s32 buf_tile_idx, s32 tile_stride);
void ui_music_start(s32 song_id);

typedef union UiScreenCfgsUnion {
    UiScreenCfg screen[1];
    UiScreenIconCfg icons[1];
    UiIconReloadSlot reload[1];
} UiScreenCfgsUnion;
extern UiScreenCfgsUnion k_ui_screen_cfgs;

extern void *text_box_create(s32, u8, s32, s32);
extern u8 g_display_cfg[];
extern F5_PTR_CELL(void) g_ui_layer_pool;
extern F5_PTR_CELL(void) g_ui_fade_handle;
extern F5_PTR_CELL(void) g_ui_text_slots;
extern F5Ptr32 g_ui_icon_groups;
extern F5Ptr32 g_ui_text_styles;
extern F5Ptr32 g_ui_rects;
extern F5Ptr32 g_ui_anim_tracks;
extern u32 g_ui_text_slot_count;
extern u32 g_ui_anim_track_count;
extern f32 font_atlas_layout_string(void *, f32, f32, void *, void *, s32);
extern void font_atlas_set_spacing(void *, s8, s8);
extern F5_PTR_CELL(void) g_ui_paused_text_box;
extern F5_PTR_CELL(void) g_ui_fonts[];
extern s32 jpeg_stream_request(void *);

void ui_screen_begin(s32 cfg_idx, s32 song_id, s32 layer_count, s32 text_slot_count, s32 rect_count, s32 anim_track_count, s32 icon_groups, s32 text_styles, s32 rects, s32 anim_tracks) {

    UiScreenCfg *cfg;
    u32 slot_idx;

    g_ui_layer_count = layer_count;
    g_ui_text_slot_count = text_slot_count;
    g_ui_rect_count = rect_count;
    g_ui_anim_track_count = anim_track_count;
    g_ui_icon_groups = icon_groups;
    g_ui_text_styles = text_styles;
    g_ui_rects = rects;
    g_ui_anim_tracks = anim_tracks;

    cfg = &k_ui_screen_cfgs.screen[cfg_idx];
    if (cfg_idx != g_ui_cur_screen_cfg) {
        u8 saved_level;
        s32 mem_size;
        UiDisplayCfg *dst;
        g_ui_cur_screen_cfg = cfg_idx;
        dst = ((UiDisplayCfg *)g_display_cfg);
        c_memcpy(&g_ui_saved_display_cfg, dst, 0x48);
        dst->color_depth = 0x20;
        dst->width = cfg->w;
        dst->height = cfg->h;
        dst->aa_mode = cfg->aa_mode;
        dst->dither_mode = cfg->dither_mode;
        dst->zbuf_size = cfg->zbuf_kb << 10;
        dst->fb_size = cfg->fb_kb << 10;
        dst->aux_size = cfg->aux_kb << 10;
        dst->vi_mode = cfg->vi_mode;
        dst->clear_r = cfg->clear_r;
        dst->clear_g = cfg->clear_g;
        dst->clear_b = cfg->clear_b;
        dst->clear_flag = cfg->clear_flag;
        dst->fb_count = cfg->fb_count;
        dst->gamma = cfg->gamma;
        mem_size = 0x20000;
        if (g_is_low_ram_4mb != 0 && (cfg_idx == 4 || cfg_idx == 5)) {
            mem_size = 0x10000;
        }
        ((UiDisplayCfg *)g_display_cfg)->dl_size_a = 0x500;
        dst->heap_size = mem_size;
        ((UiDisplayCfg *)g_display_cfg)->dl_size_b = 0x500;
        ((UiDisplayCfg *)g_display_cfg)->vtx_pool = 0x100;
        ((UiDisplayCfg *)g_display_cfg)->mtx_pool = 0x200;
        level_load_core_dispatch(((UiDisplayCfg *)g_display_cfg));
        g_data_drive = drive_mount_load("data");
        pad_button_states_reset();
        string_table_load("txt_frontend");
        backdrop_tile_heights_clear();
        saved_level = g_current_level_id;
        g_current_level_id = (cfg_idx == 4) ? 0x16 : 0x17;
        tpool_init();
        g_current_level_id = saved_level;
        hob_model_init(INVALID_IDX_U16, INVALID_IDX_U16);
        opkg_worker_start(1);
        jpeg_stream_start(5);
        ui_icon_textures_load_all();
        g_ui_slider_tex = tex_load_raw_rm("backdrop/slider_rectangle", 0, 0);
        F5_PTR_SET(g_ui_layer_pool, void, (void *)(heap_alloc(0x780, 0)));
        F5_PTR_SET(g_ui_text_slots, void, (void *)(heap_alloc(0x4C, 0)));
        ui_fonts_load(1, 1, 1);
        for (slot_idx = 0; slot_idx < UI_TEXT_SLOT_POOL_MAX; slot_idx++) {
            F5_PTR_IDX_STORE(F5_PTR_GET(g_ui_text_slots, void), slot_idx, UiTextSlot, text_box_create((slot_idx < 2) ? 0x12C : 0x80, 0, 0, 0));
        }
        F5_PTR_SET(g_ui_fade_handle, void, (void *)(fade_record_create(0x20)));
        ui_music_start(song_id);
        eeprom_async_task_start();
    } else {
        void *item;
        ui_icon_textures_reload();
        item = F5_PTR_LOAD(F5_PTR_GET(((UiFadePool *)F5_PTR_GET(g_ui_fade_handle, void))->head, void *), void);
        while (((UiFadePool *)F5_PTR_GET(g_ui_fade_handle, void))->count != 0) {
            ui_layer_list_remove(((UiFadePool *)F5_PTR_GET(g_ui_fade_handle, void)), item);
            item = F5_PTR_LOAD(F5_PTR_GET(((UiFadePool *)F5_PTR_GET(g_ui_fade_handle, void))->head, void *), void);
        }
    }

    color_rgb_bytes_store(0, 0, 0);
    render_state_operand_a_select_from_table(1);
    render_state_operand_b_select_from_table(1);
    dl_append_rect_arg_a_set(cfg->rect_a);
    dl_append_rect_arg_b_set(cfg->rect_b);
    dl_clear_pass_enable_set(cfg->rect_b != 0 || cfg->rect_a != 0);
    mem_zero_dcache(&g_ui_canvas_ctx, 0x84);
    g_ui_canvas_ctx.w = cfg->w;
    g_ui_canvas_ctx.h = cfg->h;
    g_ui_canvas_ctx.half_w = cfg->w >> 1;
    g_ui_canvas_ctx.half_h = cfg->h >> 1;
    g_ui_canvas_ctx.fov_deg = 45.0f;
    g_ui_canvas_ctx.persp_scale = 1.953125f;
    g_ui_canvas_ctx.persp_dist = 70.3125f;
    matrix_identity_init(g_ui_canvas_ctx.view_mtx);
    mem_zero_dcache(((void *)F5_PTR_GET(g_ui_layer_pool, void)), 0x780);
    for (slot_idx = 0; slot_idx < UI_TEXT_SLOT_POOL_MAX; slot_idx++) {
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), slot_idx, UiTextSlot)->dirty = 0;
    }
    fx_rand_seed_set_alt(0x10);
    g_frame_dt = 0.0f;
}

const char k_str_speech[8] = "speech";
const char k_str_industria[12] = "industria";

void ui_fonts_load(s32 alt_paused_str, s32 load_small_font, s32 load_large_font) {

    if (load_small_font != 0) {
        UiFontAtlas *font_atlas = font_atlas_load(k_str_industria, 0x10, 0);
        u8 *glyph_tbl = F5_PTR_GET(font_atlas->glyph_table, u8);
        F5_PTR_SET(g_ui_fonts[0], void, font_atlas);
        c_memcpy(glyph_tbl + 0x138, glyph_tbl + 0x160, 8);
        glyph_tbl[0x13C] = 0xE;
    } else {
        F5_PTR_SET(g_ui_fonts[0], void, NULL);
    }
    if (load_large_font != 0) {
        UiFontAtlas *font_atlas = font_atlas_load(k_str_industria, 0x28, 0);
        u8 *glyph_tbl = F5_PTR_GET(font_atlas->glyph_table, u8);
        F5_PTR_SET(g_ui_fonts[1], void, font_atlas);
        c_memcpy(glyph_tbl + 0x138, glyph_tbl + 0x160, 8);
        glyph_tbl[0x13C] = 0x23;
    } else {
        F5_PTR_SET(g_ui_fonts[1], void, NULL);
    }
    F5_PTR_SET(g_ui_paused_text_box, void, (void *)(NULL));
    if (g_game_paused != 0) {
        UiPausedTextBox *paused_box = text_box_create(0x20, 0, 0, 0);
        F5_PTR_SET(g_ui_paused_label, UiPausedTextBox, paused_box);
        F5_PTR_SET(g_ui_paused_text_box, void, (void *)(paused_box));
        paused_box->r = 0xFF;
        paused_box->text_flags = UI_TEXT_FLAGS_DEFAULT;
        ((UiPausedTextBox *)F5_PTR_GET(g_ui_paused_text_box, void))->g = 0xAF;
        ((UiPausedTextBox *)F5_PTR_GET(g_ui_paused_text_box, void))->b = 0;
        ((UiPausedTextBox *)F5_PTR_GET(g_ui_paused_text_box, void))->a = 0xFF;
        {
            u32 paused_text = string_table_get(alt_paused_str != 0 ? 0xFC : 0x4B);
            text_box_set_scale(F5_PTR_GET(g_ui_paused_label, UiPausedTextBox), 0.8f, 0.8f);
            font_atlas_set_spacing(((UiFontAtlas *)F5_PTR_GET(g_ui_fonts[0], void)), 0, 0);
            font_atlas_layout_string(paused_text, 0.0f, 0.0f, ((UiFontAtlas *)F5_PTR_GET(g_ui_fonts[0], void)), F5_PTR_GET(g_ui_paused_label, UiPausedTextBox), 0x14);
            ((UiPausedTextBox *)F5_PTR_GET(g_ui_paused_text_box, void))->x = ((UiPausedTextBox *)F5_PTR_GET(g_ui_paused_text_box, void))->sx * 165.0f;
            ((UiPausedTextBox *)F5_PTR_GET(g_ui_paused_text_box, void))->y = ((UiPausedTextBox *)F5_PTR_GET(g_ui_paused_text_box, void))->sy * 100.0f;
        }
    }
}

void ui_icon_textures_load_all(void) {

    UiIconTexDesc desc;
    UiIconTexInfo info;
    UiIconEntry *entries;
    s32 total;
    u32 max_group;
    s32 group_idx;
    s32 entry_idx;
    s32 tex_slot_idx;

    if (F5_PTR_GET(k_ui_screen_cfgs.icons[g_ui_cur_screen_cfg].groups, UiIconEntry *) != NULL) {
        total = 0;
        max_group = 0;
        group_idx = 0;
        entries = F5_PTR_IDX_LOAD(F5_PTR_GET(k_ui_screen_cfgs.icons[g_ui_cur_screen_cfg].groups, UiIconEntry *), 0, UiIconEntry);
        while (entries != NULL) {
            u32 group_sum = 0;
            for (entry_idx = 0; entries[entry_idx].count != 0; entry_idx++) {
                group_sum += entries[entry_idx].count;
                total += entries[entry_idx].count;
            }
            if (group_sum > max_group) {
                max_group = group_sum;
            }
            entries = F5_PTR_IDX_LOAD(F5_PTR_GET(k_ui_screen_cfgs.icons[g_ui_cur_screen_cfg].groups, UiIconEntry *), ++group_idx, UiIconEntry);
        }

        F5_PTR_SET(g_ui_string_table_offsets, u16, (u16 *)heap_alloc(total * 2, 0));
        F5_PTR_SET(g_ui_icon_tex_buf, u8, (u8 *)heap_alloc(max_group << 12, 0));

        mem_zero_dcache(&desc, 0x14);
        desc.id = 1;
        mem_zero_dcache(&info, 0x38);
        info.tiled = 1;
        F5_PTR_SET(info.tex_name, void, &desc.name[2]);

        group_idx = 0;
        tex_slot_idx = 0;
        entries = F5_PTR_IDX_LOAD(F5_PTR_GET(k_ui_screen_cfgs.icons[g_ui_cur_screen_cfg].groups, UiIconEntry *), 0, UiIconEntry);
        while (entries != NULL) {
            s32 buf_tile_idx;
            entry_idx = 0;
            buf_tile_idx = 0;
            while (entries[entry_idx].count != 0) {
                entries[entry_idx].start_idx = tex_slot_idx;
                if (entries[entry_idx].w != 0) {
                    u32 tile_idx;
                    info.flags = entries[entry_idx].flags | UI_ICON_TEX_BASE_FLAGS;
                    if ((entries[entry_idx].flags & 7) == 0) {
                        info.flags |= 2;
                    }
                    info.w = entries[entry_idx].w;
                    info.h = entries[entry_idx].h;
                    for (tile_idx = 0; tile_idx < entries[entry_idx].count; tile_idx++, tex_slot_idx++, buf_tile_idx++) {
                        F5_PTR_GET(g_ui_string_table_offsets, u16)[tex_slot_idx] = tex_desc_relay(&desc, &info);
                        texmat_link_consumer_a(F5_PTR_GET(g_ui_string_table_offsets, u16)[tex_slot_idx], F5_PTR_GET(g_ui_icon_tex_buf, u8) + (buf_tile_idx << 12));
                    }
                    if (entries == F5_PTR(UiIconEntry, g_ui_icon_groups) && !(entries[entry_idx].flags & UI_ICON_FLAG_DEFERRED)) {
                        jpeg_stream_request(&entries[entry_idx]);
                        jpeg_stream_wait();
                    }
                } else {
                    ui_icon_texture_load_file(
                        F5_PTR_GET(entries[entry_idx].file_name, void),
                        1,
                        (entries == F5_PTR(UiIconEntry, g_ui_icon_groups) && !(entries[entry_idx].flags & UI_ICON_FLAG_DEFERRED)),
                        tex_slot_idx,
                        buf_tile_idx,
                        UI_ICON_TILE_BYTES);
                    tex_slot_idx += entries[entry_idx].count;
                    buf_tile_idx += entries[entry_idx].count;
                }
                entry_idx++;
            }
            entries = F5_PTR_IDX_LOAD(F5_PTR_GET(k_ui_screen_cfgs.icons[g_ui_cur_screen_cfg].groups, UiIconEntry *), ++group_idx, UiIconEntry);
        }
    }
}

void ui_icon_textures_reload(void) {

    if (F5_PTR_GET(k_ui_screen_cfgs.reload[g_ui_cur_screen_cfg].entries, UiIconReloadEntry *) != NULL) {
        s32 group_idx = 0;
        UiIconReloadEntry *cur = F5_PTR_IDX_LOAD(F5_PTR_GET(k_ui_screen_cfgs.reload[g_ui_cur_screen_cfg].entries, UiIconReloadEntry *), 0, UiIconReloadEntry);
        s32 tex_slot_idx = 0;
        s32 buf_tile_idx;

        while (cur != NULL && cur != F5_PTR(UiIconReloadEntry, g_ui_icon_groups)) {
            while (cur->count != 0) {
                tex_slot_idx += cur->count;
                cur++;
            }
            cur = F5_PTR_IDX_LOAD(F5_PTR_GET(k_ui_screen_cfgs.reload[g_ui_cur_screen_cfg].entries, UiIconReloadEntry *), ++group_idx, UiIconReloadEntry);
        }
        buf_tile_idx = 0;
        if (cur->count != 0) {
            u32 deferred_mask = UI_ICON_FLAG_DEFERRED;
            s32 tile_stride = UI_ICON_TILE_BYTES;
            UiIconReloadEntry *entry = cur;
            do {
                if (!(entry->flags & deferred_mask)) {
                    if (entry->loaded != 0) {
                        jpeg_stream_request(entry);
                        jpeg_stream_wait();
                    } else {
                        ui_icon_texture_load_file(entry->file_name, 0, 1, tex_slot_idx, buf_tile_idx, tile_stride);
                    }
                }
                tex_slot_idx += entry->count;
                buf_tile_idx += entry->count;
                entry++;
            } while (entry->count != 0);
        }
    }
}

void ui_icon_texture_load_file(s32 file_name_ptr, s32 register_tex, s32 upload_mips, s32 tex_slot_idx, s32 buf_tile_idx, s32 tile_stride) {
    extern s32 drive_ring_post_open(s32, s32, s32, s32);

    UiIconFileTexDesc desc;
    u8 *buf;
    UiIconFileChunk *chunk;
    s32 size;
    s32 handle;
    u32 byte_offset;
    s32 count;
    s32 chunk_idx;

    size = drive_entry_stored_size(g_data_drive, file_name_ptr);
    buf = heap_alloc(size, 4);
    if (buf == NULL) {
        buf = heap_alloc(size, 0);
    }
    size = drive_entry_size_field_select(g_data_drive, file_name_ptr);
    handle = drive_ring_post_open(0, g_data_drive, file_name_ptr, 0);
    drive_ring_post_read(0, handle, 0, size, buf);
    drive_ring_post_close(handle);

    count = 0;
    for (byte_offset = 0, chunk = (UiIconFileChunk *)buf; byte_offset < (u32)(size - 0x10); count++) {
        byte_offset += (chunk->size + 7) & ~3;
        chunk = (UiIconFileChunk *)(buf + byte_offset);
    }

    desc.id = 1;
    chunk = (UiIconFileChunk *)buf;
    byte_offset = 0;
    for (chunk_idx = 0; chunk_idx < count; chunk_idx++, tex_slot_idx++, buf_tile_idx++) {
        tex_hdr_relocate(chunk->hdr, chunk->hdr);
        chunk->flags |= UI_ICON_TEX_BASE_FLAGS;
        if (register_tex != 0) {
            F5_PTR_GET(g_ui_string_table_offsets, u16)[tex_slot_idx] = tex_desc_relay(&desc, chunk->hdr);
            texmat_link_consumer_a(F5_PTR_GET(g_ui_string_table_offsets, u16)[tex_slot_idx], F5_PTR_GET(g_ui_icon_tex_buf, u8) + buf_tile_idx * tile_stride);
        }
        if (upload_mips != 0) {
            texture_mip_chain_upload_with_extra_level(
                F5_PTR_GET(g_ui_icon_tex_buf, u8) + buf_tile_idx * tile_stride,
                chunk->flags,
                chunk->width,
                chunk->height,
                chunk->fmt,
                chunk->bpp,
                chunk->hdr,
                chunk->data
            );
        }
        byte_offset += (chunk->size + 7) & ~3;
        chunk = (UiIconFileChunk *)(buf + byte_offset);
    }

    heap_free(buf);
}

void ui_text_layout(s32 slot_idx, void *text_str, f32 scale_mult, s32 merge_target_idx) {

    UiTextStyle *style = &F5_PTR(UiTextStyle, g_ui_text_styles)[slot_idx];
    UiTextObj *text_obj = F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), slot_idx, UiTextObj);

    text_obj->sx = style->sx * scale_mult;
    text_obj->sy = style->sy * scale_mult;
    text_obj->text_color = style->text_color;
    text_obj->flags = UI_TEXT_FLAGS_DEFAULT;
    if (style->has_shadow != 0) {
        text_obj->flags = UI_TEXT_FLAGS_SHADOW;
        text_obj->shadow_dx = style->shadow_dx;
        text_obj->shadow_dy = style->shadow_dy;
        text_obj->shadow_alpha = 0xBE;
        text_obj->shadow_color = style->shadow_color;
    }

    font_atlas_set_spacing(((void *)F5_PTR_GET(g_ui_fonts[style->font_idx], void)), style->spacing_x, style->spacing_y);
    font_atlas_layout_string(text_str, 0.0f, 0.0f, ((void *)F5_PTR_GET(g_ui_fonts[style->font_idx], void)), F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), slot_idx, UiTextObj), style->flags);
    if (style->flags & UI_TEXT_STYLE_POS_MASK) {
        text_obj->x = style->x;
        text_obj->y = style->y;
    }

    if (merge_target_idx != -1) {
        UiTextObj *dst = F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), merge_target_idx, UiTextObj);
        UiTextObj *src = F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), slot_idx, UiTextObj);
        s16 dx = (s16)((src->x - dst->x) / dst->sx);
        s16 dy = (s16)((src->y - dst->y) / src->sy);
        u16 glyph_idx;

        c_memcpy(&F5_PTR_GET(dst->glyphs, u16)[dst->count], F5_PTR_GET(src->glyphs, u16), src->count * 2);
        c_memcpy(&F5_PTR_GET(dst->glyph_pos, UiGlyphPos)[dst->count], F5_PTR_GET(src->glyph_pos, UiGlyphPos), src->count * 4);
        for (glyph_idx = dst->count; (s32)glyph_idx < dst->count + src->count; glyph_idx++) {
            F5_PTR_GET(dst->glyph_pos, UiGlyphPos)[glyph_idx].x += dx;
            F5_PTR_GET(dst->glyph_pos, UiGlyphPos)[glyph_idx].y += dy;
        }
        dst->count += src->count;
        src->count = 0;
    }
}

void ui_anim_begin_in(void) {

    u32 track_idx;

    for (track_idx = 0; track_idx < g_ui_anim_track_count; track_idx++) {
        F5_PTR(UiAnimTrackIn, g_ui_anim_tracks)[track_idx].elapsed = 0;
        if (F5_PTR(UiAnimTrackIn, g_ui_anim_tracks)[track_idx].type == UI_ANIM_CURVE_SINE_PULSE) {
            F5_PTR(UiAnimTrackIn, g_ui_anim_tracks)[track_idx].cur_x = F5_PTR(UiAnimTrackIn, g_ui_anim_tracks)[track_idx].x;
            F5_PTR(UiAnimTrackIn, g_ui_anim_tracks)[track_idx].cur_y = F5_PTR(UiAnimTrackIn, g_ui_anim_tracks)[track_idx].y;
        }
    }
    g_ui_initialized = 1;
}

s32 ui_anim_track_eval(s32 track_idx, f32 *out_val) {

    UiAnimTrack *track = &F5_PTR(UiAnimTrack, g_ui_anim_tracks)[track_idx];
    f32 frac;

    if (track->mode == UI_ANIM_CURVE_SINE_PULSE) {
        f32 period = TWO_PI_F / track->delay_in;
        track->elapsed += g_ui_delta_time;
        if (track->elapsed > period) {
            track->elapsed -= period;
        }
        *out_val = (fsin(track->delay_in * track->elapsed - HALF_PI_F) + 1.0f) * track->delay_out;
        return 0;
    }
    if (g_ui_initialized != 0) {
        track->elapsed += g_ui_delta_time;
        if (track->elapsed >= track->duration) {
            *out_val = track->end_val;
            return 1;
        }
    } else {
        track->elapsed -= g_ui_delta_time;
        if (track->elapsed <= 0.0f) {
            *out_val = track->start_val;
            return 1;
        }
    }
    if (track->elapsed <= track->delay_in) {
        frac = 0.0f;
    } else if (track->elapsed >= track->duration - track->delay_out) {
        frac = 1.0f;
    } else {
        frac = (track->elapsed - track->delay_in) / (track->duration - (track->delay_in + track->delay_out));
    }
    switch (track->mode & 0xF) {
    case UI_ANIM_CURVE_LINEAR:
        break;
    case UI_ANIM_CURVE_EASE_OUT: {
        f32 inv_frac = 1.0f - frac;
        frac = 1.0f - inv_frac * inv_frac;
        break;
    }
    case UI_ANIM_CURVE_BOUNCE: {
        f32 cos_val = fcos(frac * 7.853982f);
        f32 inv_damp = 1.0f / (frac * 0.8f + 0.3f);
        frac = -(inv_damp * inv_damp * inv_damp * cos_val - 37.037f) / 37.037f;
        break;
    }
    }
    *out_val = (track->end_val - track->start_val) * frac + track->start_val;
    return 0;
}

void ui_screen_end(void) {

    F5_PTR_SET(scene_bundle_arm_p, void, NULL);
    F5_PTR_SET(scene_seal_handle_p, void, NULL);
    fb_display_mode_reinit_cycle();
    present_barrier_and_frame_record_drain();
    eeprom_async_task_stop();
    if (g_ui_music_song >= 0) {
        sndSilence();
        do {
        } while (sndIsIdle() == 0);
        streamExit();
        drive_ring_post_close(g_ui_speech_stream);
    }
    jpeg_stream_stop();
    tpool_shutdown();
    hob_model_shutdown();
    string_table_free();
    drive_mount_release(g_data_drive);
    g_ui_cur_screen_cfg = -1;
    c_memcpy(((u8 *)g_display_cfg), g_display_cfg_prev, 0x48);
}

void ui_music_start(s32 song_id) {
    extern s32 drive_ring_post_open();

    s32 song_id_u16;

    g_ui_music_song = song_id;
    if (song_id >= 0) {
        song_id_u16 = song_id & INVALID_IDX_U16;
        sound_bank_init();
        sndAddStudioInput(0, &k_ui_studio_input);
        sound_push_song_group(song_id_u16);
        sound_load_song_data(song_id);
        sound_song_play(song_id_u16, 0);
        sndVolume(UI_SFX_VOL_MAX, 0, 0xFD);
        sndVolume(0x6E, 0x1F4, 0xFE);
        g_ui_speech_stream = drive_ring_post_open(0, g_data_drive, &k_str_speech, 1);
        streamInit(1);
        streamSetTable(g_ui_speech_stream, 0);
    }
}

void ui_idle_timer_tick(f32 *timer_ptr) {
    f32 remaining;

    remaining = *timer_ptr - g_ui_delta_time;
    *timer_ptr = remaining;
    if (remaining < 0.0f) {
        *timer_ptr = 1e9f;
        sndFXPitchbend(sndFXStartEx(0x9A, 0x38, UI_SFX_PAN_CENTER, 0), 0x1000);
    }
}

void ui_sfx_select(void) {
    sndFXStartEx(0x5B, UI_SFX_VOL_MAX, UI_SFX_PAN_CENTER, 0);
}

void ui_sfx_error(void) {
    sndFXStartEx(0x5F, UI_SFX_VOL_MAX, UI_SFX_PAN_CENTER, 0);
}

void ui_sfx_move(void) {
    sndFXStartEx(0x59, UI_SFX_VOL_MAX, UI_SFX_PAN_CENTER, 0);
}

void ui_sfx_unlock(void) {
    sndFXStartEx(0x84, UI_SFX_VOL_MAX, UI_SFX_PAN_CENTER, 0);
}

void ui_sfx_back(void) {
    sndFXStartEx(0x5A, UI_SFX_VOL_MAX, UI_SFX_PAN_CENTER, 0);
}

void ui_sfx_type(void) {
    sndFXStartEx(0x5D, UI_SFX_VOL_MAX, UI_SFX_PAN_CENTER, 0);
}

void ui_sfx_toggle(void) {
    sndFXStartEx(0x5C, UI_SFX_VOL_MAX, UI_SFX_PAN_CENTER, 0);
}

void ui_layer_place(s32 layer_idx, s32 icon_group_idx, s32 rect_idx, u8 sort_order, u16 width, u16 height, s32 user_data, s32 sort_key) {

    UiPlacedLayer *layer = &((UiPlacedLayer *)F5_PTR_GET(g_ui_layer_pool, void))[layer_idx];

    layer->w = width;
    layer->h = height;
    F5_PTR_SET(layer->txt, u16, F5_PTR_GET(g_ui_string_table_offsets, u16) + F5_PTR(UiIconGroupRef, g_ui_icon_groups)[icon_group_idx].start_offset);
    layer->sort_key = sort_key;
    layer->user_data = user_data;
    layer->x = F5_PTR(UiRect, g_ui_rects)[rect_idx].x;
    layer->y = F5_PTR(UiRect, g_ui_rects)[rect_idx].y;
    layer->sx = F5_PTR(UiRect, g_ui_rects)[rect_idx].sx;
    layer->sy = F5_PTR(UiRect, g_ui_rects)[rect_idx].sy;
    ui_layer_list_insert_sorted(F5_PTR_GET(g_ui_fade_handle, void), layer, sort_order, sort_key);
    ui_layer_list_set_visible(F5_PTR_GET(g_ui_fade_handle, void), layer, 1);
}

void ui_text_slots_alloc(u32 slot_count, s32 text_styles) {

    u32 slot_idx;

    g_ui_text_styles = text_styles;
    g_ui_text_slot_count = slot_count;
    F5_PTR_SET(g_ui_text_slots, void, (void *)(heap_alloc(slot_count * 4, 0)));
    for (slot_idx = 0; slot_idx < g_ui_text_slot_count; slot_idx++) {
        F5_PTR_IDX_STORE(F5_PTR_GET(g_ui_text_slots, void), slot_idx, UiTextSlotObj, text_box_create(slot_idx < 2 ? 0x12C : 0x80, 0, 0, 0));
    }
    for (slot_idx = 0; slot_idx < g_ui_text_slot_count; slot_idx++) {
        F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), slot_idx, UiTextSlotObj)->active = 0;
    }
}

void ui_text_slots_free(void) {

    s32 slot_idx;

    for (slot_idx = g_ui_text_slot_count - 1; slot_idx >= 0; slot_idx--) {
        heap_free(F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), slot_idx, void));
    }
    heap_free(F5_PTR_GET(g_ui_text_slots, void));
}

UiTextListNode *ui_text_slots_build_list(void) {

    u32 slot_idx;
    UiTextListNode *head = NULL;
    UiTextListNode *tail;

    for (slot_idx = 0; slot_idx < g_ui_text_slot_count; slot_idx++) {
        UiTextListNode *node = F5_PTR_IDX_LOAD(F5_PTR_GET(g_ui_text_slots, void), slot_idx, UiTextListNode);
        if (node->active != 0 && node->alpha != 0) {
            F5_PTR_SET(node->next, struct UiTextListNode, head);
            head = node;
        }
    }
    tail = ((UiTextListNode *)F5_PTR_GET(g_ui_paused_text_box, void));
    if (tail != NULL) {
        F5_PTR_SET(tail->next, struct UiTextListNode, head);
        head = tail;
    }
    return head;
}

void ui_anim_begin_out(void) {

    u32 track_idx;

    for (track_idx = 0; track_idx < g_ui_anim_track_count; track_idx++) {
        if (F5_PTR(UiAnimTrackOut, g_ui_anim_tracks)[track_idx].type != UI_ANIM_CURVE_SINE_PULSE) {
            F5_PTR(UiAnimTrackOut, g_ui_anim_tracks)[track_idx].elapsed = F5_PTR(UiAnimTrackOut, g_ui_anim_tracks)[track_idx].duration;
        }
    }
    g_ui_initialized = 0;
}
