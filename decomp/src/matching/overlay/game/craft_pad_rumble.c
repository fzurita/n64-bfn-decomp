/* Merged Pure-C TU: overlay/game/craft_pad_rumble (3 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"

#include "ovl_enums.h"
typedef struct {
    u8 pad0[0x460];
    s32 rumble_handle;
    s32 rumble_prio;
    u8 pad468[8];
    f32 rumble_enable_timer;
} RumbleCraftPhys;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(RumbleCraftPhys) phys;
} RumbleCraftActor;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(RumbleCraftActor) players[2];
} RumblePlayerMgr;
typedef struct {
    u16 period;
    u16 steps;
    F5_PTR_CELL(u16) on_tbl;
    F5_PTR_CELL(u16) off_tbl;
} RumblePattern;

extern u16 k_rumble_player_period[];
extern u16 k_rumble_player_steps[];
extern u16 k_rumble_on_base[];
extern u16 k_rumble_off_base[];
extern u16 g_rumble_on_tbl[13][20];
extern u16 g_rumble_off_tbl[13][20];
extern u8 g_is_cutscene_active;
extern s32 g_camera_mode;
extern s32 g_mission_flags;

extern void pad_controllers_reset_all(void);
extern void pad_record_flags_clear_by_channel(u8);
extern s32 pad_press_record_author();
extern s32 sync_acquire_release_cycle();
extern F5_RET_ABI(u8, s32) get_pad_record_active_flag();

extern RumblePattern g_rumble_patterns[13];

void craft_pad_rumble_config_init(RumblePlayerMgr *player_mgr, u32 player_idx) {

    RumbleCraftActor *craft_actor;
    RumbleCraftPhys *craft_phys;
    s32 i;
    s32 j;

    if (player_idx >= 2U) {
        craft_actor = NULL;
    } else {
        craft_actor = F5_PTR_GET(player_mgr->players[player_idx], RumbleCraftActor);
    }
    craft_phys = F5_PTR_GET(craft_actor->phys, RumbleCraftPhys);
    pad_controllers_reset_all();
    pad_record_flags_clear_by_channel((u8)player_idx);
    craft_phys->rumble_prio = 0;
    craft_phys->rumble_handle = -1;

    for (i = 0; i < 13; i++) {
        f32 on_dur;
        f32 off_dur;

        g_rumble_patterns[i].period = k_rumble_player_period[player_idx];
        F5_PTR_SET(g_rumble_patterns[i].on_tbl, u16, g_rumble_on_tbl[i]);
        F5_PTR_SET(g_rumble_patterns[i].off_tbl, u16, g_rumble_off_tbl[i]);
        g_rumble_patterns[i].steps = k_rumble_player_steps[player_idx];
        on_dur = (f32)k_rumble_on_base[i];
        off_dur = (f32)k_rumble_off_base[i];
        for (j = 0; j < k_rumble_player_steps[player_idx]; j++) {
            g_rumble_on_tbl[i][j] = (u16)(u32)on_dur;
            g_rumble_off_tbl[i][j] = (u16)(u32)off_dur;
            on_dur *= 1.1f;
            off_dur *= 0.9f;
        }
    }
}

void craft_pad_rumble_start(RumblePlayerMgr *player_mgr, u32 player_idx, s32 pattern_idx) {

    RumbleCraftActor *craft_actor;
    RumbleCraftPhys *craft_phys;
    s32 prev_handle;
    s32 new_handle;
    u8 pad_channel;

    if (player_idx >= 2U) {
        craft_actor = NULL;
    } else {
        craft_actor = F5_PTR_GET(player_mgr->players[player_idx], RumbleCraftActor);
    }
    craft_phys = F5_PTR_GET(craft_actor->phys, RumbleCraftPhys);
    if (!(craft_phys->rumble_enable_timer < 0.5f)) {
        if (!(g_mission_flags & (MISSION_FLAG_END_TRIGGERED | MISSION_FLAG_HANGAR_ACTIVE)) &&
            g_camera_mode == CAM_MODE_FREE &&
            g_is_cutscene_active == 0) {
            pad_channel = (u8)player_idx;
            if (pattern_idx >= craft_phys->rumble_prio || get_pad_record_active_flag(pad_channel) == 0) {
                prev_handle = craft_phys->rumble_handle;
                if (prev_handle != -1) {
                    sync_acquire_release_cycle(prev_handle);
                }
                new_handle = pad_press_record_author(pad_channel, &g_rumble_patterns[pattern_idx]);
                craft_phys->rumble_handle = new_handle;
                if (new_handle != -1) {
                    craft_phys->rumble_prio = pattern_idx;
                }
            }
        }
    }
}

void craft_pad_rumble_stop(RumblePlayerMgr *player_mgr, u32 player_idx) {
    RumbleCraftActor *craft_actor;
    RumbleCraftPhys *craft_phys;
    s32 prev_handle;

    if (player_idx >= 2U) {
        craft_actor = NULL;
    } else {
        craft_actor = F5_PTR_GET(player_mgr->players[player_idx], RumbleCraftActor);
    }
    craft_phys = F5_PTR_GET(craft_actor->phys, RumbleCraftPhys);
    prev_handle = craft_phys->rumble_handle;
    if (prev_handle != -1) {
        sync_acquire_release_cycle(prev_handle);
        craft_phys->rumble_handle = -1;
        craft_phys->rumble_prio = 0;
    }
}
