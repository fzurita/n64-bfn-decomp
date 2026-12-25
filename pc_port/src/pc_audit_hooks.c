/* pc_audit_hooks.c — Env-var-gated headless level-boot & runtime invariant hooks.
 *
 * Completely inert when BFN_AUDIT_LEVEL / BFN_AUDIT_INVARIANTS are unset.
 *
 * Environment variables:
 *   BFN_AUDIT_LEVEL=<1..21>   Skip legal/logos/frontend menu and boot directly
 *                             into the requested level ID (sets g_game_ctx+0x35).
 *   BFN_AUDIT_INVARIANTS=1    Log OOB level_obj_get_by_index() lookups (excluding
 *                             0 and 0xFFFF sentinels) and NULL hob_inst_create()
 *                             results, printing an audit summary at process exit.
 */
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
static int s_summary_registered = 0;

static void audit_print_summary(void)
{
    fprintf(stderr,
            "[pc_audit] summary: level=%d oob_obj_lookups=%u null_hob_creates=%u\n",
            audit_level_id(), s_oob_obj_lookups, s_null_hob_creates);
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
    if (audit_level_id() >= 0) {
        audit_ensure_summary();
        return;
    }
    __real_ui_legal_screen_run();
}

extern void __real_ui_boot_logos_init(void);
void __wrap_ui_boot_logos_init(void)
{
    if (audit_level_id() >= 0) {
        return;
    }
    __real_ui_boot_logos_init();
}

extern void __real_ui_screen_main_run(void);
void __wrap_ui_screen_main_run(void)
{
    int lvl = audit_level_id();
    if (lvl >= 0) {
        /* GameCtxMain.selected_level lives at g_game_ctx + 0x35 (overlay_main.c:10). */
        g_game_ctx[0x35] = (uint8_t)lvl;
        fprintf(stderr, "[pc_audit] jumping directly to level %d\n", lvl);
        return;
    }
    __real_ui_screen_main_run();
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
