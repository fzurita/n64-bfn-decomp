/* Merged Pure-C TU: overlay/sys/envmap_init (2 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

typedef struct {
    u8 pad0[0xE];
    u8 speech_volume;
    u8 padF[0x26];
    u8 selected_level;
} GameCtxMain;
typedef struct {
    s32 succeeded;
    u8 pad4[0x10];
    s8 lives_remaining;
} MissionOutcomeMain;

extern s32 g_entity_type_lists[21];
extern F5_PTR_CELL(void) g_boot_arg_ptr;
extern s32 g_data_drive;
extern GameCtxMain g_game_ctx;
extern u16 g_pad_slots;
extern f32 g_target_fps;
extern s32 g_script_vars[128];
extern s32 g_script_flags[4];
extern s32 g_level_timer_a;
extern s32 g_level_timer_b;
extern u8 g_current_level_id;
extern u8 g_is_low_ram_4mb;
extern u32 g_mission_flags;
extern MissionOutcomeMain g_mission_outcome;
extern u16 g_envmap_chrome_tex;
extern u16 g_envmap_level_tex;
extern s32 g_player_craft_mgr;

extern u32 get_dslot_dev_base_offset(void);
extern void drive_mount_cells_store(s32, u16 *);
extern s32 drive_mount_load(const char *);
extern void drive_mount_release(s32);
extern void logo_float_table_fill(Vec3f *, f32);
extern s32 sprintf(char *, const char *, ...);
extern void level_load_init(void);
extern void level_run_main_loop(void);
extern void level_unload_cleanup(void);
extern void font_mgr_reset_all(void);
extern void hob_model_init(u16, u16);
extern void speech_init(s32, s32);
extern void speech_shutdown(void);
extern void tpool_init(void);
extern void tpool_shutdown(void);
extern void actor_list_init(void);
extern s32 actor_list_alloc_node(F5_RET_ABI(void *, s32));
extern void actor_pool_init(void);
extern void sound_bank_init(void);
extern void level_config_apply_display(s32);
extern void player_craft_mgr_init(void *);
extern u16 tex_load_single(const char *, s32, s32);
extern s32 anim_stub_ret0(void);
extern void ui_screen_main_run(void);
extern void ui_screen_medals_run(void);
extern s32 ui_screen_briefing_run(s32);
extern void ui_legal_screen_run(void);
extern void ui_boot_logos_init(void);
extern void ui_screen_end(void);
extern void save_system_init(void);
extern void save_slot_new_game(s32, const char *);
extern void fx_rand_seed_set_alt(s32);
extern void prof_set_enabled(s32);
void profiler_disable_default(void);

void overlay_main(void **ctx) {
    char buf[0x40];
    s32 i;

    g_data_drive = -1;
    F5_PTR_SET(g_boot_arg_ptr, void, F5_PTR_LOAD(ctx, void));
    g_is_low_ram_4mb = (get_dslot_dev_base_offset() <= 0x400000U);
    drive_mount_cells_store(1, &g_pad_slots);
    fx_rand_seed_set_alt(1);
    save_system_init();
    save_slot_new_game(0, "DBG");
    profiler_disable_default();
    g_mission_flags = 0;
    ui_legal_screen_run();
    ui_boot_logos_init();
    ui_screen_main_run();

    while (1) {
        if (g_game_ctx.selected_level == LEVEL_ATTRACT_THEED) {
            g_mission_flags |= MISSION_FLAG_END_TRIGGERED;
        }
        level_config_apply_display(g_game_ctx.selected_level);
        g_data_drive = drive_mount_load("data");
        g_envmap_chrome_tex = tex_load_single("genrc/chrome", 0, 0x03000040);
        sprintf(buf, "genrc/em%02d", g_current_level_id);
        g_envmap_level_tex = tex_load_single(buf, 0, 0x03000040);
        {
            Vec3f up = { 0.0f, 1.0f, 0.0f };
            logo_float_table_fill(&up, 4.0f);
        }
        actor_list_init();
        actor_pool_init();
        tpool_init();
        hob_model_init(g_envmap_chrome_tex, g_envmap_level_tex);
        font_mgr_reset_all();
        g_mission_outcome.lives_remaining = 3;
        player_craft_mgr_init(&g_player_craft_mgr);
        sound_bank_init();
        speech_init(0, g_game_ctx.speech_volume);
        anim_stub_ret0();

        for (i = 0; i < 21; i++) {
            g_entity_type_lists[i] = actor_list_alloc_node(0);
        }
        for (i = 127; i >= 0; i--) {
            g_script_vars[i] = 0;
        }
        for (i = 3; i >= 0; i--) {
            g_script_flags[i] = 0;
        }

        g_level_timer_a = 0;
        g_level_timer_b = 0;
        g_target_fps = 30.0f;
        fx_rand_seed_set_alt(1);
        level_load_init();
        level_run_main_loop();
        tpool_shutdown();
        level_unload_cleanup();
        speech_shutdown();
        drive_mount_release(g_data_drive);

        if (g_current_level_id == LEVEL_ATTRACT_THEED) {
            g_mission_flags &= ~MISSION_FLAG_END_TRIGGERED;
            g_mission_flags &= ~MISSION_FLAG_SKIP_BRIEFING;
        }
        if (!(g_mission_flags & MISSION_FLAG_END_TRIGGERED) && g_current_level_id == LEVEL_LIBERATION_OF_CAMP_4 && g_mission_outcome.succeeded != 0) {
            g_game_ctx.selected_level++;
            continue;
        }
        if (!(g_mission_flags & MISSION_FLAG_END_TRIGGERED) && g_current_level_id == LEVEL_QUEENS_GAMBIT && g_mission_outcome.succeeded == 0) {
            g_game_ctx.selected_level--;
        }
        if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
            if (!(g_mission_flags & MISSION_FLAG_SKIP_BRIEFING)) {
                ui_screen_briefing_run(1);
                g_mission_flags &= ~MISSION_FLAG_END_TRIGGERED;
                if (!(g_mission_flags & MISSION_FLAG_SKIP_BRIEFING)) {
                    ui_screen_end();
                    ui_boot_logos_init();
                }
            }
            g_game_ctx.selected_level = LEVEL_ESCAPE_FROM_THEED;
            g_mission_flags &= ~MISSION_FLAG_END_TRIGGERED;
            g_mission_flags &= ~MISSION_FLAG_SKIP_BRIEFING;
            ui_screen_main_run();
        } else {
            ui_screen_medals_run();
        }
        if (g_game_ctx.selected_level > 100) {
            g_game_ctx.selected_level -= 100;
        }
    }
}

void profiler_disable_default(void) {
    prof_set_enabled(0);
}
