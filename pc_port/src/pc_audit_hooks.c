/* pc_audit_hooks.c — Env-var-gated headless level-boot, runtime invariant & state-dump hooks.
 *
 * Completely inert when BFN_AUDIT_LEVEL / BFN_AUDIT_INVARIANTS / BFN_DUMP_STATE_PATH are unset.
 *
 * Environment variables:
 *   BFN_AUDIT_LEVEL=<1..21>       Skip legal/logos/frontend menu and boot directly
 *                                 into the requested level ID (sets g_game_ctx+0x35).
 *   BFN_AUDIT_CRAFT=<1..11>       Override player_craft_spawn() craft_type (1..11).
 *   BFN_AUDIT_SCREEN=<name>       Boot directly into a UI screen (briefing, hangar,
 *                                 credits, medals, jukebox, options, level_select,
 *                                 mission_select, stats, controller).
 *   BFN_AUDIT_INVARIANTS=1        Log OOB level_obj_get_by_index() lookups (excluding
 *                                 0 and 0xFFFF sentinels), NULL hob_inst_create()
 *                                 results, invalid sndFXStartEx(0/0xFFFF) calls, and
 *                                 MusyX PCM nonzero frames at process exit.
 *   BFN_DUMP_STATE_PATH=<jsonl>   Dump BFN64 gameplay/AI state snapshots as JSONL
 *                                 matching ares_bfn_oracle for differential verification.
 *   BFN_DUMP_STATE_EVERY=<N>      VI tick interval between state snapshots (default 15).
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern uint8_t g_game_ctx[];

static int audit_level_id(void)
{
    static int cached = -2;
    if (cached == -2) {
        const char *e = getenv("BFN_AUDIT_LEVEL");
        cached = (e && e[0] != '\0') ? atoi(e) : -1;
    }
    return cached;
}

static int audit_craft_id(void)
{
    static int cached = -2;
    if (cached == -2) {
        const char *e = getenv("BFN_AUDIT_CRAFT");
        cached = (e && e[0] != '\0') ? atoi(e) : -1;
    }
    return cached;
}

static const char *audit_screen_name(void)
{
    static int init = 0;
    static const char *cached = NULL;
    if (!init) {
        init = 1;
        const char *e = getenv("BFN_AUDIT_SCREEN");
        if (e && e[0] != '\0') cached = e;
    }
    return cached;
}

static int audit_invariants_enabled(void)
{
    static int cached = -1;
    if (cached < 0) {
        const char *e = getenv("BFN_AUDIT_INVARIANTS");
        cached = (e && e[0] == '1') ? 1 : 0;
    }
    return cached;
}

static uint32_t s_oob_obj_lookups = 0;
static uint32_t s_null_hob_creates = 0;
static uint32_t s_sfx_calls = 0;
static uint32_t s_sfx_invalid_ids = 0;
static int s_summary_registered = 0;

extern unsigned pc_spdma_musyx_nonzero_frames(void);

static void audit_print_summary(void)
{
    fprintf(stderr,
            "[pc_audit] summary: level=%d craft=%d screen=%s "
            "oob_obj_lookups=%u null_hob_creates=%u "
            "sfx_calls=%u sfx_invalid_ids=%u msx_nonzero_frames=%u\n",
            audit_level_id(), audit_craft_id(),
            audit_screen_name() ? audit_screen_name() : "none",
            s_oob_obj_lookups, s_null_hob_creates,
            s_sfx_calls, s_sfx_invalid_ids,
            pc_spdma_musyx_nonzero_frames());
}

static void audit_ensure_summary(void)
{
    if (!s_summary_registered) {
        s_summary_registered = 1;
        atexit(audit_print_summary);
    }
}

extern void __real_ui_legal_screen_run(void);
void __wrap_ui_legal_screen_run(void)
{
    if (audit_invariants_enabled()) audit_ensure_summary();
    if (audit_level_id() >= 0 || audit_screen_name() != NULL) {
        audit_ensure_summary();
        return;
    }
    __real_ui_legal_screen_run();
}

extern void __real_ui_boot_logos_init(void);
void __wrap_ui_boot_logos_init(void)
{
    if (audit_level_id() >= 0 || audit_screen_name() != NULL) {
        return;
    }
    __real_ui_boot_logos_init();
}

extern void ui_credits_run(void);
extern void ui_hangar_viewer_run(void);
extern int32_t ui_screen_briefing_run(int32_t fade_audio);
extern void ui_screen_medals_run(void);
extern void ui_jukebox_run(int32_t run_mode);
extern int32_t ui_screen_options_run(void);
extern int32_t ui_screen_level_select_run(void);
extern int32_t ui_screen_mission_select_run(uint8_t initial_level);
extern int32_t ui_screen_stats_run(void);
extern int32_t ui_screen_controller_run(void);
extern uint8_t g_current_level_id;

extern void __real_ui_screen_main_run(void);
void __wrap_ui_screen_main_run(void)
{
    const char *scr = audit_screen_name();
    if (scr != NULL) {
        int lvl = audit_level_id();
        if (lvl < 1) lvl = 1;
        g_game_ctx[0x35] = (uint8_t)lvl;
        g_current_level_id = (uint8_t)lvl;
        fprintf(stderr, "[pc_audit] jumping directly to screen '%s' (level=%d)\n", scr, lvl);
        if (strcmp(scr, "credits") == 0) {
            ui_credits_run();
        } else if (strcmp(scr, "hangar") == 0) {
            ui_hangar_viewer_run();
        } else if (strcmp(scr, "briefing") == 0) {
            ui_screen_briefing_run(0);
        } else if (strcmp(scr, "medals") == 0) {
            ui_screen_medals_run();
        } else if (strcmp(scr, "jukebox") == 0) {
            ui_jukebox_run(0);
        } else if (strcmp(scr, "options") == 0) {
            ui_screen_options_run();
        } else if (strcmp(scr, "level_select") == 0) {
            ui_screen_level_select_run();
        } else if (strcmp(scr, "mission_select") == 0) {
            ui_screen_mission_select_run((uint8_t)lvl);
        } else if (strcmp(scr, "stats") == 0) {
            ui_screen_stats_run();
        } else if (strcmp(scr, "controller") == 0) {
            ui_screen_controller_run();
        }
        return;
    }
    int lvl = audit_level_id();
    if (lvl >= 0) {
        /* GameCtxMain.selected_level lives at g_game_ctx + 0x35 (overlay_main.c:10). */
        g_game_ctx[0x35] = (uint8_t)lvl;
        fprintf(stderr, "[pc_audit] jumping directly to level %d\n", lvl);
        return;
    }
    __real_ui_screen_main_run();
}

extern void *__real_player_craft_spawn(void *mgr, uint32_t player_idx, int32_t craft_type);
void *__wrap_player_craft_spawn(void *mgr, uint32_t player_idx, int32_t craft_type)
{
    int override = audit_craft_id();
    if (override >= 1 && override <= 11 && player_idx == 0u) {
        fprintf(stderr, "[pc_audit] overriding player craft_type %d -> %d\n",
                (int)craft_type, override);
        craft_type = override;
    }
    return __real_player_craft_spawn(mgr, player_idx, craft_type);
}

extern void *dataGetFX(uint16_t fid);
extern uint8_t sndActive;
extern uint32_t __real_sndFXStartEx(uint16_t fxid, uint8_t vol, uint8_t pan, uint8_t studio);
uint32_t __wrap_sndFXStartEx(uint16_t fxid, uint8_t vol, uint8_t pan, uint8_t studio)
{
    if (audit_invariants_enabled()) {
        audit_ensure_summary();
        s_sfx_calls++;
        if (sndActive != 0u && (fxid == 0xFFFFu || dataGetFX(fxid) == NULL)) {
            s_sfx_invalid_ids++;
            if (s_sfx_invalid_ids <= 16u) {
                fprintf(stderr, "[pc_audit] INVALID sndFXStartEx(fxid=0x%04x, vol=%u, pan=%u, studio=%u)\n",
                        (unsigned)fxid, (unsigned)vol, (unsigned)pan, (unsigned)studio);
            }
        }
    }
    return __real_sndFXStartEx(fxid, vol, pan, studio);
}

extern void *__real_level_obj_get_by_index(uint16_t obj_idx);
void *__wrap_level_obj_get_by_index(uint16_t obj_idx)
{
    void *res = __real_level_obj_get_by_index(obj_idx);
    if (res == NULL && audit_invariants_enabled() &&
        obj_idx != 0u && obj_idx != 0xFFFFu) {
        audit_ensure_summary();
        s_oob_obj_lookups++;
        if (s_oob_obj_lookups <= 16u) {
            fprintf(stderr, "[pc_audit] OOB level_obj_get_by_index(0x%04x)\n",
                    (unsigned)obj_idx);
        }
    }
    return res;
}

extern void *__real_hob_inst_create(uint8_t *model_name, void *model_def);
void *__wrap_hob_inst_create(uint8_t *model_name, void *model_def)
{
    void *res = __real_hob_inst_create(model_name, model_def);
    if (res == NULL && audit_invariants_enabled()) {
        audit_ensure_summary();
        s_null_hob_creates++;
        if (s_null_hob_creates <= 16u) {
            fprintf(stderr, "[pc_audit] NULL hob_inst_create(name='%s', def=%p)\n",
                    model_name ? (const char *)model_name : "<null>", model_def);
        }
    }
    return res;
}

/* ---------------------------------------------------------------------------
 * Gameplay state JSONL dumper (BFN_DUMP_STATE_PATH / BFN_DUMP_STATE_EVERY)
 * Matches ares_bfn_oracle schema for Ares vs PC differential verification.
 * Completely inert when BFN_DUMP_STATE_PATH is unset.
 * --------------------------------------------------------------------------- */
extern uint8_t  g_current_level_id;
extern uint8_t  g_is_cutscene_active;
extern uint8_t  g_camera_script_active;
extern int32_t  g_level_timer_a;
extern int32_t  g_level_timer_b;
extern uint32_t g_mission_flags;
extern int32_t  g_actor_free_top;
extern uint32_t g_map_obj_count;
extern uint32_t g_script_flags[4];
extern int32_t  g_script_vars[128];
extern uint32_t g_player_ship;
extern uint32_t g_actor_list_nodes;

static FILE *s_state_fp = NULL;
static int s_state_init = 0;
static unsigned s_state_every = 15u;

static void state_dump_close(void)
{
    if (s_state_fp) {
        fclose(s_state_fp);
        s_state_fp = NULL;
    }
}

static int is_plausible_va32(uint32_t p)
{
    return (p >= 0x40000000u && p < 0x42000000u) ||
           (p >= 0x80000000u && p < 0x80800000u);
}

void pc_audit_on_vi_tick(unsigned vi_ticks)
{
    if (!s_state_init) {
        s_state_init = 1;
        const char *path = getenv("BFN_DUMP_STATE_PATH");
        if (path && path[0] != '\0') {
            const char *ev = getenv("BFN_DUMP_STATE_EVERY");
            if (ev && ev[0] != '\0') {
                int v = atoi(ev);
                if (v > 0) s_state_every = (unsigned)v;
            }
            s_state_fp = fopen(path, "wb");
            if (s_state_fp) {
                atexit(state_dump_close);
            }
        }
    }
    if (!s_state_fp || vi_ticks == 0 || (vi_ticks % s_state_every) != 0)
        return;

    int has_player_pos = 0;
    float px = 0.0f, py = 0.0f, pz = 0.0f;
    uint32_t ship_ptr = g_player_ship;
    if (is_plausible_va32(ship_ptr)) {
        uint32_t pos_ptr = *(const uint32_t *)(uintptr_t)(ship_ptr + 0x6Cu);
        if (is_plausible_va32(pos_ptr)) {
            const float *pv = (const float *)(uintptr_t)pos_ptr;
            if (isfinite(pv[0]) && isfinite(pv[1]) && isfinite(pv[2])) {
                px = pv[0]; py = pv[1]; pz = pv[2];
                has_player_pos = 1;
            }
        }
    }

    struct {
        uint32_t fn;
        uint16_t flags;
        int has_pos;
        float x, y, z;
    } actors[256];
    size_t actor_count = 0;
    uint32_t nodes_ptr = g_actor_list_nodes;
    if (is_plausible_va32(nodes_ptr)) {
        uint16_t idx = *(const uint16_t *)(uintptr_t)(nodes_ptr + 0u * 12u + 2u);
        unsigned guard = 0;
        while (idx != 0xFFFFu && idx != 1u && idx < 0x800u && guard < 256u) {
            guard++;
            uint16_t next_idx = *(const uint16_t *)(uintptr_t)(nodes_ptr + (uint32_t)idx * 12u + 2u);
            uint32_t obj_ptr = *(const uint32_t *)(uintptr_t)(nodes_ptr + (uint32_t)idx * 12u + 8u);
            if (is_plausible_va32(obj_ptr) && actor_count < 256u) {
                actors[actor_count].fn = *(const uint32_t *)(uintptr_t)(obj_ptr + 0x00u);
                actors[actor_count].flags = *(const uint16_t *)(uintptr_t)(obj_ptr + 0x18u);
                actors[actor_count].has_pos = 0;
                uint32_t pose_ptr = *(const uint32_t *)(uintptr_t)(obj_ptr + 0x08u);
                if (is_plausible_va32(pose_ptr)) {
                    const float *av = (const float *)(uintptr_t)pose_ptr;
                    if (isfinite(av[0]) && isfinite(av[1]) && isfinite(av[2])) {
                        actors[actor_count].x = av[0];
                        actors[actor_count].y = av[1];
                        actors[actor_count].z = av[2];
                        actors[actor_count].has_pos = 1;
                    }
                }
                actor_count++;
            }
            idx = next_idx;
        }
    }

    fprintf(
        s_state_fp,
        "{\"vi_frame\":%u,\"t_emu_s\":%.4f,\"mapped\":true,"
        "\"level_id\":%u,\"selected_level\":%u,"
        "\"cutscene\":%d,\"cam_script\":%d,"
        "\"mission_flags\":\"0x%08x\",\"timer_a\":%d,\"timer_b\":%d,"
        "\"map_obj_count\":%u,\"actor_free_top\":%d,\"actor_list_count\":%zu,"
        "\"script_flags\":[\"0x%08x\",\"0x%08x\",\"0x%08x\",\"0x%08x\"],",
        vi_ticks, (double)vi_ticks / 60.0,
        (unsigned)g_current_level_id, (unsigned)g_game_ctx[0x35],
        (int)g_is_cutscene_active, g_camera_script_active,
        g_mission_flags, g_level_timer_a, g_level_timer_b,
        g_map_obj_count, g_actor_free_top, actor_count,
        g_script_flags[0], g_script_flags[1], g_script_flags[2], g_script_flags[3]
    );

    fprintf(s_state_fp, "\"script_vars_nz\":[");
    int first_var = 1;
    for (unsigned i = 0; i < 128u; i++) {
        if (g_script_vars[i] != 0) {
            if (!first_var) fputc(',', s_state_fp);
            first_var = 0;
            fprintf(s_state_fp, "[%u,%d]", i, g_script_vars[i]);
        }
    }
    fprintf(s_state_fp, "],");

    if (has_player_pos) {
        fprintf(s_state_fp, "\"player_pos\":[%.3f,%.3f,%.3f],", px, py, pz);
    } else {
        fprintf(s_state_fp, "\"player_pos\":null,");
    }

    fprintf(s_state_fp, "\"actors\":[");
    size_t limit = actor_count < 48u ? actor_count : 48u;
    for (size_t i = 0; i < limit; i++) {
        if (i > 0) fputc(',', s_state_fp);
        if (actors[i].has_pos) {
            fprintf(s_state_fp, "{\"fn\":\"0x%08x\",\"f\":%u,\"p\":[%.2f,%.2f,%.2f]}",
                    actors[i].fn, (unsigned)actors[i].flags,
                    actors[i].x, actors[i].y, actors[i].z);
        } else {
            fprintf(s_state_fp, "{\"fn\":\"0x%08x\",\"f\":%u,\"p\":null}",
                    actors[i].fn, (unsigned)actors[i].flags);
        }
    }
    fprintf(s_state_fp, "]}\n");
    fflush(s_state_fp);
}
