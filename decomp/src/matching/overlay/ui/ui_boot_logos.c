/* Merged Pure-C TU: overlay/ui/ui_boot_logos (3 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"

#include "bfn_constants.h"
#include "level_ids.h"
typedef enum BootLogoPass {
    BOOT_LOGO_PASS_NINTENDO = 0,
    BOOT_LOGO_PASS_FACTOR5  = 1
} BootLogoPass;

typedef struct BootLogoLayer {
    F5_PTR_CELL(struct BootLogoLayer) next;
    u8 pad_04[0xC];
    u32 flags;
    f32 x;
    f32 y;
    u8 pad_1C[0x4];
    f32 scale_x;
    f32 scale_y;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} BootLogoLayer;
typedef struct {
    u8 pad_00[0xC];
    F5_PTR_CELL(BootLogoLayer) head;
    u8 pad_10[0x2];
    s16 height;
} BootLogoTarget;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BootLogoVec3;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BootUpVec3;

extern f32 g_frame_dt;
extern u16 g_screen_dim;
extern u8 g_is_low_ram_4mb;
extern f32 g_boot_logo_fade_start_time;
extern f32 g_boot_logo_fade_end_time;
extern BootLogoVec3 g_boot_logo_slide_from;
extern BootLogoVec3 g_boot_logo_slide_to;
extern u8 g_boot_logo_first_frame;
extern f32 g_boot_logo_shine_t;
extern f32 g_boot_logo_shine_amp;
extern s32 g_entity_type_lists[21];
extern s32 g_data_drive;
extern f32 g_target_fps;
extern s32 g_script_vars[128];
extern s32 g_script_flags[4];
extern s32 g_level_timer_a;
extern s32 g_level_timer_b;
extern const char k_str_data[];
extern BootUpVec3 k_ui_boot_vec3_up;
extern const char k_str_dbg_dbg[];
extern s32 g_player_craft_mgr;
extern const char k_str_factor[], k_str_f5[], k_str_nin_lo[], k_str_nin[];

extern void dl_segment_begin(BootLogoTarget *);
extern void frame_counter_reset(void);
extern void dl_clear_pass_enable_set(s32);
extern f32 __cosf(f32);
extern s32 drive_mount_load(void *);
extern void drive_mount_release(s32);
extern void logo_float_table_fill(BootUpVec3 *, f32);
extern void level_load_init(void);
extern void level_run_main_loop(void);
extern void level_unload_cleanup(void);
extern void font_mgr_reset_all(void);
extern void hob_model_init(s32, s32);
extern void hob_model_load(void *, s32, s32, s32, s32, s32, s32);
extern void speech_init(s32, s32);
extern void speech_shutdown(void);
extern void tpool_init(void);
extern void tpool_shutdown(void);
extern void actor_list_init(void);
extern s32 actor_list_alloc_node(F5_RET_ABI(void *, s32));
extern void actor_pool_init(void);
extern void sound_bank_init(void);
extern void sound_push_song_group(s32);
extern void sound_load_song_data(s32);
extern void level_config_apply_display(s32);
extern void player_craft_mgr_init(void *);
extern s32 anim_stub_ret0(void);
extern void backdrop_tile_heights_clear(void);
extern void fx_rand_seed_set_alt(s32);
extern BootLogoTarget *backdrop_load_tiled(const char *, s32, s32, s32);

extern F5_PTR_CELL(BootLogoTarget) g_boot_logo_factor;
extern F5_PTR_CELL(BootLogoTarget) g_boot_logo_f5;
extern F5_PTR_CELL(BootLogoTarget) g_boot_logo_nintendo;

void ui_boot_logo_render_pass(u8 logo_pass, BootLogoTarget *render_target) {

    BootLogoLayer *primary_layer;
    BootLogoLayer *shine_layer;
    f32 scale_x = (f32)g_screen_dim / 400.0f;
    f32 scale_y = 1.0f;

    if (logo_pass < 2 && render_target != NULL) {
        if (g_boot_logo_first_frame != 0) {
            u16 h = render_target->height;
            g_boot_logo_first_frame = 0;
            g_boot_logo_slide_from.x = -64.0f;
            g_boot_logo_slide_from.y = (f32)(-((s16)h >> 1) - 164);
            g_boot_logo_slide_from.z = g_boot_logo_slide_to.z = 0.0f;
            g_boot_logo_slide_to.x = -64.0f;
            g_boot_logo_slide_to.y = -88.0f;
        }
        switch (logo_pass) {
        case BOOT_LOGO_PASS_NINTENDO: {
            primary_layer = F5_PTR_GET(F5_PTR_GET(g_boot_logo_nintendo, BootLogoTarget)->head, BootLogoLayer);
            primary_layer->r = 0xFF;
            primary_layer->g = 0xFF;
            primary_layer->b = 0xFF;
            primary_layer->a = 0xFF;
            primary_layer->flags |= 3;
            if (g_is_low_ram_4mb != 0) {
                primary_layer->scale_x = 1.0f;
                primary_layer->scale_y = 1.0f;
            } else {
                primary_layer->scale_x = 0.5f;
                primary_layer->scale_y = 0.74f;
            }
            if (g_boot_logo_fade_end_time - g_boot_logo_fade_start_time == 0.0f || g_frame_dt >= g_boot_logo_fade_end_time) {
                primary_layer->x = g_boot_logo_slide_to.x;
                primary_layer->y = g_boot_logo_slide_to.y;
            } else {
                f32 t = (g_frame_dt - g_boot_logo_fade_start_time) / (g_boot_logo_fade_end_time - g_boot_logo_fade_start_time);
                t = t * t;
                primary_layer->x = g_boot_logo_slide_from.x + (g_boot_logo_slide_to.x - g_boot_logo_slide_from.x) * t;
                primary_layer->y = g_boot_logo_slide_from.y + (g_boot_logo_slide_to.y - g_boot_logo_slide_from.y) * t;
            }
            F5_PTR_SET(primary_layer->next, struct BootLogoLayer, F5_PTR_GET(render_target->head, BootLogoLayer));
            F5_PTR_SET(render_target->head, BootLogoLayer, primary_layer);
            break;
        }
        case BOOT_LOGO_PASS_FACTOR5: {
            f32 shine_cos;

            primary_layer = F5_PTR_GET(F5_PTR_GET(g_boot_logo_factor, BootLogoTarget)->head, BootLogoLayer);
            shine_layer = F5_PTR_GET(F5_PTR_GET(g_boot_logo_f5, BootLogoTarget)->head, BootLogoLayer);

            primary_layer->flags |= 0x1003;
            shine_layer->flags |= 0x1003;
            primary_layer->r = 0xFF;
            primary_layer->g = 0xFF;
            primary_layer->b = 0xFF;
            primary_layer->a = 0xFF;

            g_boot_logo_shine_t += 0.033333335f;
            shine_cos = __cosf(g_boot_logo_shine_t * PI_F);
            g_boot_logo_shine_amp -= 0.0066666673f;
            if (g_boot_logo_shine_amp < 0.0f) {
                g_boot_logo_shine_amp = 0.0f;
            }
            shine_cos *= g_boot_logo_shine_amp * 28.0f;
            shine_layer->r = (u8)(u32)(shine_cos + 226.0f);
            shine_layer->g = 0xFF;
            shine_layer->b = 0xFF;
            shine_layer->a = (g_boot_logo_shine_t < 0.1f) ? 0 : 0xFF;

            primary_layer->x = scale_x * -140.0f;
            primary_layer->y = scale_y * -42.0f;
            primary_layer->scale_x = scale_x * 0.55f;
            primary_layer->scale_y = scale_y * 0.88f;
            shine_layer->x = scale_x * -56.0f;
            shine_layer->y = scale_y * -110.0f;
            shine_layer->scale_x = scale_x * 0.55f;
            shine_layer->scale_y = scale_y * 0.88f;

            F5_PTR_SET(primary_layer->next, struct BootLogoLayer, F5_PTR_GET(render_target->head, BootLogoLayer));
            F5_PTR_SET(shine_layer->next, struct BootLogoLayer, primary_layer);
            F5_PTR_SET(render_target->head, BootLogoLayer, shine_layer);
            break;
        }
        }
        frame_counter_reset();
        dl_clear_pass_enable_set(0);
        dl_segment_begin(render_target);
    }
}

const char k_str_factor[8] = "factor";
const char k_str_f5[4] = "f5";
const char k_str_nin_lo[8] = "nin_lo";
const char k_str_nin[4] = "nin";
const char k_str_data[8] = "data";
const u32 k_ro_ui_boot_vec3_up[3] = { 0x00000000U, 0x3F800000U, 0x00000000U };
const char k_str_dbg_dbg[8] = "dbg/dbg";

void ui_boot_logos_init(void) {
    BootUpVec3 up_vec;
    s32 i;

    g_boot_logo_first_frame = 1;
    g_boot_logo_shine_t = g_boot_logo_fade_start_time = g_boot_logo_fade_end_time = 0.0f;
    g_boot_logo_shine_amp = 1.0f;
    level_config_apply_display(LEVEL_SPECIAL_DARK);
    g_data_drive = drive_mount_load(&k_str_data);
    up_vec = k_ui_boot_vec3_up;
    logo_float_table_fill(&up_vec, 4.0f);
    actor_list_init();
    actor_pool_init();
    tpool_init();
    hob_model_init(0xFFFF, 0xFFFF);
    font_mgr_reset_all();
    backdrop_tile_heights_clear();
    player_craft_mgr_init(&g_player_craft_mgr);
    sound_bank_init();
    speech_init(0, 0x7F);
    anim_stub_ret0();
    for (i = 0; i < 21; i++) {
        g_entity_type_lists[i] = actor_list_alloc_node(0);
    }
    for (i = 0; i < 128; i++) {
        g_script_vars[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        g_script_flags[i] = 0;
    }
    g_level_timer_a = 0;
    g_level_timer_b = 0;
    g_target_fps = 30.0f;
    hob_model_load(&k_str_dbg_dbg, 0, 0, 0, 0, 0, 0);
    fx_rand_seed_set_alt(1);
    level_load_init();
    sound_push_song_group(0x42);
    sound_load_song_data(0x42);
    level_run_main_loop();
    tpool_shutdown();
    level_unload_cleanup();
    speech_shutdown();
    drive_mount_release(g_data_drive);
}

void ui_boot_logos_load(void) {

    F5_PTR_SET(g_boot_logo_factor, BootLogoTarget, backdrop_load_tiled(k_str_factor, 0x80, 0x20, 1));
    F5_PTR_SET(g_boot_logo_f5, BootLogoTarget, backdrop_load_tiled(k_str_f5, 0x40, 0x20, 0));
    if (g_is_low_ram_4mb != 0)
        F5_PTR_SET(g_boot_logo_nintendo, BootLogoTarget, backdrop_load_tiled(k_str_nin_lo, 0x40, 0x20, 0));
    else
        F5_PTR_SET(g_boot_logo_nintendo, BootLogoTarget, backdrop_load_tiled(k_str_nin, 0x40, 0x20, 0));
}
