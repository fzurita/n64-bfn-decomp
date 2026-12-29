/* Merged Pure-C TU: overlay/sys/level_load (10 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

typedef struct {
    u8 pad0[9];
    u8 obj_flag_a;
    u8 obj_flag_b;
} MissionObjFlags;
typedef struct {
    u8 pad0[0x14];
    s8 lives_remaining;
} MissionOutcomeInit;
typedef struct {
    u8 pad_00[0x10];
    Vec3f start_pos;
    u8 pad_1c[0x1C];
    s32 start_actor_id;
    u8 pad_3c[0x34];
    s32 script_offset;
} LevelStartObj;
typedef struct {
    u8 pad_00[0x1B8];
    s32 player_actor_id;
} PlayerCraftMgrInit;
typedef struct {
    s32 words[12];
} Mat4x3;
typedef struct {
    u16 btns;
    s8 stick_x;
    s8 stick_y;
    u8 status;
    u8 pad05;
} BfPadSlotRec;
typedef struct {
    u16 w;
    u16 h;
} ScreenDim;
typedef struct {
    s32 list_player;
    s32 list_units;
    s32 list_slot2;
    s32 list_slot3;
    s32 list_slot4;
    s32 list_slot5;
    s32 list_slot6;
    s32 list_slot7;
    s32 list_slot8;
    s32 list_slot9;
    s32 list_targetable;
    s32 list_slot11;
    s32 list_slot12;
    s32 list_hud_always;
} GlobalLists;
typedef struct {
    s32 outcome_code;
    u32 time;
    s32 shots_fired;
    s32 shots_hit;
    u8 objectives_done;
    u8 enemies_killed;
    u8 friendlies_saved;
    u8 bonuses_collected;
    s8 lives_remaining;
    u8 pad_15;
    u8 pad_16;
    u8 pad_17;
} MissionStats;
typedef struct {
    F5_PTR_CELL(void) next;
    Mat4x3 mat;
} MatNode;
typedef struct ListHead {
    F5_PTR_CELL(struct ListHead) next;
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) aux_ptr;
    F5_PTR_CELL(MatNode) xform_node;
} ListHead;
typedef struct {
    F5_PTR_CELL(void) render_list;
    s32 light_list;
} RenderCtx;
typedef struct {
    F5_PTR_CELL(void) next;
    u32 prev_flags;
    u32 draw_flags;
    u32 render_flags;
    F5_PTR_CELL(RenderCtx) sub_ctx;
    u8 pad14[0xC];
    u32 aux_flags;
    u8 pad24[0x20];
} DrawNode;
typedef struct {
    F5_PTR_CELL(RenderCtx) ctx;      /* 0x00 */
    F5_PTR_CELL(Vec3f) cam_pos;      /* 0x04 */
    F5_PTR_CELL(void) lists[6];      /* 0x08..0x1F */
    ListHead head0;      /* 0x20..0x2F */
    ListHead head1;      /* 0x30..0x3F */
    MatNode mats[2];     /* 0x40..0xA7 */
    DrawNode node0;      /* 0xA8..0xEB */
    DrawNode node1;      /* 0xEC..0x12F */
} ViewportScene;
typedef struct {
    ViewportScene vp[2]; /* 0x000..0x25F */
    f32 dt;              /* 0x260 */
} MainScene;
typedef struct {
    u8 pad0[0x6C];
    s32 craft_state_ptr;
    u8 pad70[0xB0];
    s32 craft_flags;
} PlayerObj;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(PlayerObj) player;   /* 0x1B0 */
    u8 pad1B4[0xC];
    s32 lives_count;          /* 0x1C0 */
} PlayerCraftMgrLoop;
typedef struct {
    u8 pad0[2];
    u8 obj_inactive;
    u8 pad3[0x39];
    u32 obj_flags;
    s32 obj_hp;
} ObjEntry;
typedef struct {
    u8 pad0[0x50];
    s32 count;
    F5_PTR_CELL(ObjEntry *) list;
} ObjTable;
typedef struct {
    f32 dt;
    F5_PTR_CELL(Vec3f) cam0;
    F5_PTR_CELL(Vec3f) cam1;
} UpdateCtx;
typedef struct {
    u8 pad0[0x34];
    u32 cur_dl_ptr;
    u32 base_dl_ptr;
} WaterDrawSub;
typedef struct {
    F5_PTR_CELL(WaterDrawSub) sub;
} WaterSubRef;
typedef struct {
    F5_PTR_CELL(void) next;
    u8 pad4[8];
    F5_PTR_CELL(WaterSubRef) sub_ref;
} WaterPassNode;
typedef struct {
    F5_PTR_CELL(void) next;
} ScenePassNode;
typedef struct {
    s32 dummy;
} ScenePassList;
typedef struct {
    F5_PTR_CELL(void) draw_list;         /* 0x00 */
    u8 pad4[4];
    F5_PTR_CELL(void *) overlay_list;    /* 0x08 */
    s32 overlay_count;                   /* 0x0C */
    u8 pad10[0x14];
    Mat4x3 mat;                          /* 0x24..0x54 */
} SceneRenderCtx;
typedef struct {
    F5_PTR_CELL(SceneRenderCtx) ctx; /* 0x00 */
    u8 pad4[4];
    F5_PTR_CELL(ScenePassList) pass_sky; /* 0x08 */
    F5_PTR_CELL(ScenePassList) pass_space_bg; /* 0x0C */
    F5_PTR_CELL(WaterPassNode) pass_water; /* 0x10 */
    F5_PTR_CELL(ScenePassList) pass_main; /* 0x14 */
    u8 pad18[4];
    F5_PTR_CELL(ScenePassList) pass_hud; /* 0x1C */
} SceneSubmitArgs;

extern s32 g_game_state_flags;
extern s32 g_water_draw_node;
extern u8 g_current_level_id;
extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern u8 g_is_cutscene_active;
extern u8 g_pending_cutscene_id;
extern f32 g_pending_cutscene_delay;
extern f32 g_time_scale;
extern u8 g_camera_script_active;
extern f32 g_inactivity_timer;
extern u8 k_level_default_craft[];
extern s8 k_level_cutscene_seqs[][4];
extern s32 g_cutscene_seq_idx;
extern s32 g_camera_mode;
extern MissionObjFlags g_mission_objectives;
extern s32 g_fade_blank_frames;
extern f32 g_sky_fade_end_time;
extern f32 g_sky_fade_start_time;
extern u8 g_boot_logo_pass0_enabled;
extern u8 g_boot_logo_pass1_enabled;
extern s32 g_flyby_sfx_pool;
extern s32 g_light_mgr;
extern s32 g_level_stream_handle;
extern u32 g_level_start_script_ptr;
extern s32 g_level_sky_actor_id;
extern GlobalLists g_entity_type_lists;
extern s32 g_frame_count;
extern f32 g_frame_dt;
extern BfPadSlotRec g_pad_slots;
extern f32 g_level_timer_values[32];
extern u32 g_level_timer_a;
extern u32 g_level_timer_b;
extern ScreenDim g_screen_dim;
extern u8 g_has_water;
extern s32 g_carry_stats_to_next_level;
extern f32 g_carried_level_time;
extern u8 g_level_started;
extern u16 g_world_unstreamed_vis_count;
extern F5_PTR_CELL(ObjTable) g_level_data;
extern f32 g_letterbox_cur;
extern f32 g_letterbox_target;
extern MainScene g_main_scene;
extern MissionStats g_mission_stats;
extern f32 g_level_exit_fade_timer;
extern u8 g_is_low_ram_4mb;
extern u8 g_is_low_res_mode;
extern F5_PTR_CELL(void) g_ui_paused_text_box;
extern u8 g_pause_restores_hud_bit;
extern u8 g_speech_volume;
extern u16 k_level_bonus_streams[];

extern void dl_clear_pass_enable_set(s32);
extern void mem_zero_dcache(void *, s32);
extern void sprintf(char *, const char *, ...);
extern void opkg_worker_start(s32);
extern void coll_mesh_list_init(void);
extern void world_sector_load(u8);
extern void world_sector_start_at_pos(Vec3f *);
extern void script_clear_deferred(void);
extern s32 actor_create(void *, s32, s32, s32);
extern void actor_ai_pool_init(void);
extern void camera_force_player_mode(s32, s32, s32);
extern void camera_system_init(void);
extern void sound_listener_init(void);
extern void sound_loop_sfx_reset(void);
extern void music_init(void);
extern void music_play_stinger(s32, s32, s32);
extern void static_obj_system_init(void);
extern void static_obj_emitters_reset_slots(void);
extern void flyby_sfx_pool_reset(void *);
extern void wingman_speech_reset(void);
extern void terrain_init(void);
extern void heightmap_alloc_vtx_buffers(Vec3f *);
extern void sky_weather_actor_handler(void);
extern void level_config_apply_terrain_env(void *);
extern void level_config_spawn_level16_turrets(void);
extern void level_objects_load(char *);
extern LevelStartObj *level_obj_find_by_name(const char *);
extern void player_craft_mgr_init(void *);
extern void player_craft_spawn(void *, s32, u8);
extern void player_craft_sync_option_flags(PlayerCraftMgrInit *, s32);
extern void weapons_init(void);
extern void laser_flyby_reset(void);
extern void explosions_init(void);
extern void string_table_load(const char *);
extern void ui_boot_logos_load(void);
extern void eeprom_async_task_start(void);
extern void hud_craft_actor_create(void);
extern void shadow_system_init(void);
extern void sfx_assets_init(void);
extern void water_fx_assets_init(void);
extern s32 particles_init(void);
extern void hud_target_craft_state(s32, s32);
extern s32 dyn_light_mgr_create(void);
extern void cutscene_start(s32);
extern void death_cam_reset(void);
extern void cutscene_letterbox_reset(void);
extern void hud_radar_assets_init(void);
extern void hud_radar_models_load(void);
extern void hud_radar_level_init(void);
extern void sample_frame_time_ratios(f32 *);
extern s32 pad_records_pump(void);
extern void dc0_retry_wait(void);
extern void ring_cursor_zeroer(void);
extern void logo_float_table_fill(f32 *, f32);
extern void matrix_scale_init(Mat4x3 *, f32, f32, f32);
extern void vec3_add_inplace(Mat4x3 *, f32, f32, f32);
extern void node_pending_pair_clear(DrawNode *);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(s32);
extern f32 __sinf(f32);
extern f32 __cosf(f32);
extern void opkg_cache_tick_lru(f32);
extern void opkg_cache_flush_sync(s32);
extern void speech_update(f32);
extern void speech_fade_out_and_lock(void);
extern void tpool_update_pending_loads(void);
extern void tpool_io_lock(void);
extern void tpool_io_unlock(void);
extern ScenePassNode *world_sector_render_frame(MainScene *);
extern void script_run_deferred_all(void);
extern void actor_list_flush_removed(void);
extern void actor_send_msg(s32, s32, void *);
extern void actor_update_new_spawns(UpdateCtx *);
extern void actor_ai_update_reticle_fade(UpdateCtx *);
extern void camera_update_all(f32);
extern RenderCtx *camera_setup_viewport(s32, s32, s32, s32, s32, s32);
extern Vec3f *camera_get_active(s32);
extern void sound_listener_update(f32);
extern void sound_reverb_update(f32);
extern void sound_loop_sfx_update(void);
extern void music_update(f32);
extern void static_obj_render_visible(MainScene *, f32);
extern void wingman_speech_tick_timer(f32);
extern void terrain_render_frame(MainScene *);
extern void heightmap_ring_update(MainScene *);
extern void water_update_scroll(f32);
extern void spawn_grid_update(void);
extern void trigger_volume_update(s32, s32);
extern void craft_get_aim_hardpoint_xform(PlayerObj *, void *);
extern void hud_craft_actor_message(void);
extern void hud_craft_color_set(u8 *, f32);
extern void fireworks_update(UpdateCtx *);
extern void tex_anim_update_all(f32);
extern void hud_target_reticle_update(s32, MainScene *, void *);
extern s32 dyn_light_collect_visible(s32, MainScene *);
extern void dyn_light_update_all(f32);
extern void light_list_reset(s32);
extern void cutscene_letterbox_update(f32);
extern void cutscene_end(void);
extern void cutscene_update(f32);
extern void death_cam_update(f32);
extern f32 cutscene_get_time_left(void);
extern void hud_radar_level_exit(s32, s32, s32);
extern void hud_radar_update(UpdateCtx *);
extern void hud_radar_render(MainScene *);
extern void dl_segment_begin(SceneRenderCtx *);
extern void dl_append_rect_arg_b_set(s32);
extern void dl_append_rect_arg_a_set(s32);
extern void frame_counter_reset(void);
extern void ui_boot_logo_render_pass(s32, SceneRenderCtx *);
extern void matrix_identity_init(Mat4x3 *);
extern s32 pad_controllers_reset_all();
extern s32 speech_pause();
extern s32 hud_target_visibility();
extern s32 sndStreamAlloc();
extern s32 sndStreamCheck();
extern void speech_set_master_volume(u8);
extern s32 terrain_dynlight_swap_buffers();
extern void laser_pool_flush_meshes();
extern void sndSilence(void);
extern s32 sndIsIdle(void);
extern void hob_model_shutdown(void);
extern void coll_mesh_list_clear(void);
extern void world_sector_shutdown(void);
extern void actor_list_shutdown(void);
extern void actor_pool_shutdown(void);
extern void actor_ai_pool_shutdown(void);
extern void camera_system_shutdown(void);
extern void sound_loop_sfx_shutdown(void);
extern void music_shutdown_noop(void);
extern void static_obj_emitters_stop_all(void);
extern void static_obj_noop(void);
extern void terrain_shutdown(void);
extern void player_craft_destroy(void *, u32);
extern void weapons_shutdown(void);
extern void string_table_free(void *);
extern void eeprom_async_task_stop(void);
extern void shadow_pool_free(void);
extern void dyn_light_mgr_destroy(void);
extern void speech_resume(void);
extern s32 pad_record_flags_clear_by_channel(s32);
void level_render_scene(SceneSubmitArgs *args);
void level_pause_enter(void);
void level_bonus_stream_update(void);
void level_scene_seal_cb(void);
void level_request_exit(s32 outcome_code);
s32 level_is_exiting(void);
void level_pause_exit(void);

extern void color_rgb_bytes_store(s32, s32, s32);
extern s32 script_eval_rules(void *, s32, s32, void *);
extern F5_PTR_CELL(void) scene_seal_handle_p;
extern u32 g_pause_request_flags;
extern u32 g_mission_flags;
extern u8 g_mission_outcome[];
extern u8 g_player_craft_mgr[];
extern F5_PTR_CELL(void) g_level_start_obj;
extern u32 g_level_exit_flags;
extern void sndPauseVolume(u8, u16, u8);

void level_load_init(void) {
    extern u8 g_sky_fade_to_rgb[];
    extern u8 g_sky_fade_from_rgb[];

    char buf[64];
    u8 default_craft;
    s32 player_actor_id;

    g_boot_logo_pass0_enabled = 0;
    g_boot_logo_pass1_enabled = 0;
    g_camera_mode = 0;
    if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
        g_mission_flags = MISSION_FLAG_END_TRIGGERED;
    } else {
        g_mission_flags = 0;
        if (g_game_state_flags & 0x40000) {
            g_mission_flags = MISSION_FLAG_BONUS_MODE;
        }
    }
    g_pause_request_flags = 0;
    g_fade_blank_frames = 0;
    g_mission_objectives.obj_flag_a = 0;
    g_mission_objectives.obj_flag_b = 0;
    g_is_cutscene_active = 0;
    g_pending_cutscene_id = 0;
    g_pending_cutscene_delay = 0.0f;
    g_time_scale = 0.0f;
    g_camera_script_active = 0;
    g_inactivity_timer = 0.0f;
    g_level_stream_handle = -1;
    g_mission_flags &= ~MISSION_FLAG_OBJ_ACTIVE;
    g_mission_flags &= ~MISSION_FLAG_HUD_HIDDEN;
    g_mission_flags &= ~MISSION_FLAG_FAILED;
    g_mission_flags &= ~MISSION_FLAG_SUCCEEDED;
    cutscene_letterbox_reset();
    coll_mesh_list_init();
    death_cam_reset();
    mem_zero_dcache(((MissionOutcomeInit *)g_mission_outcome), 0x18);
    ((MissionOutcomeInit *)g_mission_outcome)->lives_remaining = 3;
    laser_flyby_reset();
    flyby_sfx_pool_reset(&g_flyby_sfx_pool);
    static_obj_emitters_reset_slots();
    wingman_speech_reset();
    if (g_current_level_id == LEVEL_ESCAPE_FROM_THEED || g_current_level_id == LEVEL_BATTLE_FOR_NABOO_THEED || g_current_level_id == LEVEL_BONUS_2 || g_current_level_id == LEVEL_ATTRACT_THEED) {
        g_is_indoor_sector_level = 1;
        g_has_heightmap_terrain = 0;
    } else {
        g_is_indoor_sector_level = 0;
        g_has_heightmap_terrain = 1;
    }
    if (g_current_level_id == LEVEL_DISRUPTION_OF_COMM_4 || g_current_level_id == LEVEL_DROID_CONTROL_SHIP || g_current_level_id == LEVEL_SPECIAL_DARK) {
        color_rgb_bytes_store(0, 0, 0);
        dl_clear_pass_enable_set(1);
        if (g_current_level_id != LEVEL_SPECIAL_DARK) {
            g_has_heightmap_terrain = 0;
        } else {
            g_sky_fade_to_rgb[2] = 0xFF;
            g_sky_fade_to_rgb[1] = 0xFF;
            g_sky_fade_to_rgb[0] = 0xFF;
            g_sky_fade_from_rgb[2] = 0xFF;
            g_sky_fade_from_rgb[1] = 0xFF;
            g_sky_fade_from_rgb[0] = 0xFF;
            g_sky_fade_end_time = g_sky_fade_start_time = 0.0f;
        }
    }
    explosions_init();
    shadow_system_init();
    particles_init();
    weapons_init();
    sfx_assets_init();
    water_fx_assets_init();
    g_light_mgr = dyn_light_mgr_create();
    hud_radar_level_init();
    terrain_init();
    level_config_apply_terrain_env(&g_water_draw_node);
    if (g_is_indoor_sector_level != 0) {
        world_sector_load(g_current_level_id);
    }
    g_level_sky_actor_id = actor_create(sky_weather_actor_handler, 0, 4, 0x64);
    script_clear_deferred();
    sprintf(buf, "level/l%02d", g_current_level_id);
    level_objects_load(buf);
    actor_ai_pool_init();
    F5_PTR_SET(g_level_start_obj, void, (void *)(level_obj_find_by_name("player_StartPosition")));
    static_obj_system_init();
    g_level_start_script_ptr = (s32)((LevelStartObj *)F5_PTR_GET(g_level_start_obj, void)) + ((LevelStartObj *)F5_PTR_GET(g_level_start_obj, void))->script_offset;
    if (g_is_indoor_sector_level != 0) {
        world_sector_start_at_pos(&F5_PTR_GET(g_level_start_obj, LevelStartObj)->start_pos);
    }
    if (g_has_heightmap_terrain != 0) {
        heightmap_alloc_vtx_buffers(&F5_PTR_GET(g_level_start_obj, LevelStartObj)->start_pos);
    }
    opkg_worker_start(1);
    music_init();
    camera_system_init();
    {
        void *p = ((PlayerCraftMgrInit *)g_player_craft_mgr);
        player_craft_mgr_init(p);
        if (g_current_level_id < 0x14U) {
            default_craft = k_level_default_craft[g_current_level_id];
        } else {
            default_craft = 4;
        }
        player_craft_spawn(p, 0, default_craft);
    }
    player_actor_id = ((PlayerCraftMgrInit *)g_player_craft_mgr)->player_actor_id;
    level_obj_find_by_name("player_StartPosition")->start_actor_id = player_actor_id;
    camera_force_player_mode(0, 1, player_actor_id);
    sound_listener_init();
    sound_loop_sfx_reset();
    string_table_load("txt_game");
    g_mission_flags &= ~MISSION_FLAG_OBJ_ACTIVE;
    hud_craft_actor_create();
    hud_radar_assets_init();
    hud_target_craft_state(0, 1);
    hud_radar_models_load();
    g_level_exit_flags = 0;
    level_config_spawn_level16_turrets();
    player_craft_sync_option_flags(((PlayerCraftMgrInit *)g_player_craft_mgr), 0);
    F5_PTR_SET(scene_seal_handle_p, void, (void *)(level_scene_seal_cb));
    eeprom_async_task_start();
    if (g_current_level_id == LEVEL_SPECIAL_DARK) {
        ui_boot_logos_load();
    }
    if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
        if (g_current_level_id == LEVEL_ATTRACT_THEED) {
            music_play_stinger(0x44, 1, 0x7F);
            g_mission_flags &= ~MISSION_FLAG_END_TRIGGERED;
            script_eval_rules(g_level_start_script_ptr, 0, 0, 0);
            g_mission_flags |= MISSION_FLAG_END_TRIGGERED;
        } else if (g_current_level_id != LEVEL_SPECIAL_DARK) {
            g_cutscene_seq_idx = 0;
            cutscene_start(k_level_cutscene_seqs[g_current_level_id][0] - 1);
            if (k_level_cutscene_seqs[g_current_level_id][g_cutscene_seq_idx + 1] == -1) {
                level_request_exit(0);
            }
            music_play_stinger(0x43, 1, 0x7F);
        } else {
            cutscene_start(0);
        }
    }
}

static inline s32 cutscene_ready_for_fade(void) {
    if (g_is_cutscene_active != 0) {
        if (cutscene_get_time_left() <= 1.5f) {
            return 1;
        }
        return 0;
    }
    return 1;
}

static inline PlayerObj *get_player_craft_slot(PlayerCraftMgrLoop *craft_mgr, s32 idx) {
    if ((u32)idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET((&craft_mgr->player)[idx], PlayerObj);
}

static inline s32 has_flag(PlayerObj *p, u32 mask) {
    return (p->craft_flags & mask) == mask;
}

static inline s32 camera_fov_changed(void) {
    return g_letterbox_cur != g_letterbox_target;
}

void level_run_main_loop(void) {
    extern void sndVolume(s32, s32, s32);

    f32 frame_times[2];
    UpdateCtx update_ctx;
    u8 fade_color[4];
    f32 logo_vec[3];
    Mat4x3 tmp_mat;
    u32 prev_btns;
    ScenePassNode *sector_sky_node;
    s32 started_flag;
    s32 first_frame;
    PlayerCraftMgrLoop *craft_mgr = ((PlayerCraftMgrLoop *)g_player_craft_mgr);
    F5_PTR_CELL(ObjEntry) *obj_p;
    ObjEntry *obj;
    f32 logo_scale;

    prev_btns = 0;
    sndVolume(0x6E, 0, 0xFD);
    sndVolume(0x6E, 0x3E8, 0xFE);
    if ((u32)(g_current_level_id - 0x14) >= 2U && !(g_mission_flags & MISSION_FLAG_END_TRIGGERED)) {
        sndPauseVolume(0, 0, 0xFE);
    }

    g_frame_count = 0;
    g_frame_dt = 0.0f;
    if (g_current_level_id == LEVEL_QUEENS_GAMBIT && g_carry_stats_to_next_level != 0) {
        g_frame_dt = 0.0f;
        (*(MissionStats *)g_mission_outcome) = g_mission_stats;
        ((MissionStats *)g_mission_outcome)->outcome_code = 0;
        g_carry_stats_to_next_level = 0;
    } else {
        g_carry_stats_to_next_level = 0;
    }

    first_frame = 1;
    logo_scale = 0.0625f;
    obj_p = (F5_PTR_CELL(ObjEntry) *)((MissionStats *)g_mission_outcome);
    obj = (ObjEntry *)(s32)((MissionStats *)obj_p)->lives_remaining;
    craft_mgr->lives_count = (s32)obj;
    hud_craft_actor_message();
    if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
        started_flag = 1;
    } else {
        started_flag = 0;
    }
    g_time_scale = 0.5f;

    while (1) {
        f32 dt;
        f32 orig_dt;
        s32 i;

        sample_frame_time_ratios(frame_times);
        dt = frame_times[1];
        if (dt <= 0.0f) {
            dt = 0.016666668f;
        }
        if (g_fade_blank_frames != 0) {
            dt = 0.0001f;
        } else if (g_is_indoor_sector_level != 0 && g_world_unstreamed_vis_count != 0) {
            opkg_cache_flush_sync(0);
            dt += frame_times[0];
        }

        orig_dt = dt;
        if (g_camera_mode != CAM_MODE_COCKPIT) {
            g_frame_dt += dt;
            g_inactivity_timer += dt;
        }

        pad_records_pump();
        if (g_mission_flags & MISSION_FLAG_SLOWMO_HOLD) {
            g_frame_dt -= dt;
            if (g_pad_slots.status == 1 && !(g_pad_slots.btns & Z_TRIG)) {
                dt /= 1000.0f;
                g_frame_dt += dt;
            }
        }

        update_ctx.dt = dt;
        F5_PTR_SET(update_ctx.cam0, Vec3f, camera_get_active(0));
        F5_PTR_SET(update_ctx.cam1, Vec3f, camera_get_active(1));

        if (started_flag == 0 && !(g_mission_flags & MISSION_FLAG_END_TRIGGERED)) {
            if ((u32)(g_current_level_id - 0x14) >= 2U && g_current_level_id != LEVEL_QUEENS_GAMBIT) {
                hud_radar_level_exit(0, 0, 1);
            }
            started_flag = 1;
            first_frame = 0;
            g_time_scale = 0.2f;
        }

        i = 0;
        if (g_pad_slots.status == 1) {
            u32 btns = g_pad_slots.btns;
            i = btns & ~prev_btns;
            prev_btns = btns;
        }

        if (g_camera_mode != CAM_MODE_COCKPIT && (i & START_BUTTON)) {
            level_pause_enter();
        }
        if (g_pause_request_flags & PAUSE_REQ_EXIT) {
            level_pause_exit();
        }

        opkg_cache_tick_lru(dt);
        tpool_update_pending_loads();

        if ((g_mission_flags ^ MISSION_FLAG_PAUSED) & MISSION_FLAG_PAUSED) {
            if (g_camera_script_active != 0) {
                death_cam_update(dt);
            }
            if (g_is_cutscene_active == 0 && first_frame == 0) {
                u32 mask;
                i = 0;
                mask = g_level_timer_a;
                if (mask != 0) {
                    do {
                        if (mask & 1) {
                            g_level_timer_values[i] -= dt;
                            if (g_level_timer_values[i] < 0.0f) {
                                u32 bit = 1 << i;
                                g_level_timer_b |= bit;
                                g_level_timer_a &= ~bit;
                            }
                        }
                        i++;
                        mask >>= 1;
                    } while (mask != 0);
                }
                if (g_level_start_script_ptr != 0) {
                    script_eval_rules(g_level_start_script_ptr, 0, 0, 0);
                }
                script_run_deferred_all();
            }

            if (g_mission_flags & MISSION_FLAG_FAILED) {
                g_pending_cutscene_delay -= dt;
                if (g_pending_cutscene_delay <= 0.0f) {
                    g_mission_flags &= ~MISSION_FLAG_FAILED;
                    g_mission_flags &= ~MISSION_FLAG_SUCCEEDED;
                    cutscene_start(g_pending_cutscene_id);
                }
            }

            if (g_has_water != 0) {
                water_update_scroll(orig_dt);
            }

            if (g_is_cutscene_active != 0) {
                cutscene_update(update_ctx.dt);
                if (g_is_cutscene_active == 0) {
                    g_inactivity_timer = 0.0f;
                    if (g_level_exit_flags & 3) {
                        sndVolume(0, 0x3E8, 0xFF);
                        break;
                    }
                    if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
                        if ((u32)(g_current_level_id - 0x14) >= 2U) {
                            s8 next_cs;
                            g_cutscene_seq_idx++;
                            next_cs = k_level_cutscene_seqs[g_current_level_id][g_cutscene_seq_idx];
                            if (next_cs == -1) {
                                break;
                            }
                            cutscene_start(next_cs - 1);
                            if (g_is_cutscene_active == 0) {
                                break;
                            }
                            if (k_level_cutscene_seqs[g_current_level_id][g_cutscene_seq_idx + 1] == -1) {
                                level_request_exit(0);
                            }
                            continue;
                        }
                        break;
                    }
                }
            }

            if ((g_level_exit_flags & 1) && cutscene_ready_for_fade()) {
                fade_color[2] = 0;
                fade_color[1] = 0;
                fade_color[0] = 0;
                fade_color[3] = 0xFF;
                sndVolume(0, 0x3E8, 0xFF);
                speech_fade_out_and_lock();
                hud_craft_color_set(fade_color, 1.0f);
                g_level_exit_fade_timer = 1.1f;
                g_level_exit_flags = (g_level_exit_flags & ~1) | 2;
            }

            if ((g_level_exit_flags & 2) && cutscene_ready_for_fade()) {
                g_level_exit_fade_timer -= dt;
                if (g_level_exit_fade_timer < 0.0f) {
                    if (g_is_cutscene_active != 0) {
                        cutscene_end();
                    }
                    break;
                }
            }

            wingman_speech_tick_timer(update_ctx.dt);
            actor_send_msg(g_entity_type_lists.list_hud_always, ACTOR_MSG_UPDATE, &update_ctx);
            if (g_is_cutscene_active == 0 && !(g_mission_flags & MISSION_FLAG_END_TRIGGERED)) {
                actor_send_msg(g_entity_type_lists.list_player, ACTOR_MSG_UPDATE, &update_ctx);
            }
            actor_send_msg(g_entity_type_lists.list_units, ACTOR_MSG_UPDATE, &update_ctx);
            actor_send_msg(g_entity_type_lists.list_slot4, ACTOR_MSG_UPDATE, &update_ctx);
            actor_send_msg(g_entity_type_lists.list_slot7, ACTOR_MSG_UPDATE, &update_ctx);
            actor_send_msg(g_entity_type_lists.list_targetable, ACTOR_MSG_UPDATE, &update_ctx);
            actor_send_msg(g_entity_type_lists.list_slot11, ACTOR_MSG_UPDATE, &update_ctx);
            actor_send_msg(g_entity_type_lists.list_slot12, ACTOR_MSG_UPDATE, &update_ctx);
            actor_ai_update_reticle_fade(&update_ctx);
            tex_anim_update_all(update_ctx.dt);
            if (g_current_level_id == LEVEL_ATTRACT_THEED) {
                fireworks_update(&update_ctx);
            }
            sound_reverb_update(update_ctx.dt);
            sound_loop_sfx_update();
            trigger_volume_update(F5_PTR_ADDR(F5_PTR_GET(g_level_start_obj, void)), F5_PTR_GET(craft_mgr->player, PlayerObj)->craft_state_ptr);
            if (g_is_cutscene_active == 0) {
                spawn_grid_update();
            }
            camera_update_all(dt);
            actor_update_new_spawns(&update_ctx);
            sound_listener_update(dt);
            music_update(dt);
            speech_update(dt);
            if (g_mission_flags & MISSION_FLAG_BONUS_MODE) {
                level_bonus_stream_update();
            }
        } else if (g_camera_mode == CAM_MODE_COCKPIT) {
            actor_send_msg(g_entity_type_lists.list_hud_always, ACTOR_MSG_UPDATE, &update_ctx);
        }

        if (g_mission_flags & MISSION_FLAG_HANGAR_ACTIVE) {
            u32 was_hangar_interior = (u32)g_mission_flags >> 13;
            hud_radar_update(&update_ctx);
            music_update(dt);
            was_hangar_interior &= 1;
            if (!(g_mission_flags & MISSION_FLAG_HANGAR_ACTIVE)) {
                if (was_hangar_interior) {
                    if (level_is_exiting() != 0) {
                        break;
                    }
                }
                continue;
            }
        }

        if (camera_fov_changed()) {
            cutscene_letterbox_update(dt);
        }
        light_list_reset(g_light_mgr);
        dc0_retry_wait();
        ring_cursor_zeroer();

        F5_PTR_SET(g_main_scene.vp[0].cam_pos, Vec3f, camera_get_active(0));
        F5_PTR_SET(g_main_scene.vp[1].cam_pos, Vec3f, camera_get_active(1));

        if (g_camera_mode != CAM_MODE_COCKPIT) {
            logo_vec[0] = __sinf(g_frame_dt) * logo_scale;
            logo_vec[1] = __cosf(g_frame_dt) * logo_scale;
            logo_vec[2] = __sinf(g_frame_dt * 1.1f) * logo_scale;
            if (g_mission_flags & MISSION_FLAG_HANGAR_ACTIVE) {
                logo_float_table_fill(logo_vec, 2.0f);
            } else {
                logo_float_table_fill(logo_vec, 4.0f);
            }
        }

        {
            u16 w = g_screen_dim.w;
            F5_PTR_SET(g_main_scene.vp[0].ctx, RenderCtx, camera_setup_viewport(0, 0, w >> 1, g_screen_dim.h >> 1, w, g_screen_dim.h));
        }
        F5_PTR_SET(g_main_scene.vp[1].ctx, RenderCtx, NULL);

        for (i = 0; i < 2; i++) {
            if (F5_PTR_GET(g_main_scene.vp[i].ctx, RenderCtx) != NULL) {
                s32 j;
                for (j = 5; j >= 0; j--) {
                    F5_PTR_SET(g_main_scene.vp[i].lists[j], void, NULL);
                }
                F5_PTR_SET(g_main_scene.vp[i].head0.aux_ptr, void, NULL);
                F5_PTR_SET(g_main_scene.vp[i].head0.prev, void, NULL);
                F5_PTR_SET(g_main_scene.vp[i].head0.next, struct ListHead, NULL);
                F5_PTR_SET(g_main_scene.vp[i].head0.xform_node, void, &g_main_scene.vp[i].mats[0]);
                F5_PTR_SET(g_main_scene.vp[i].mats[0].next, void, &g_main_scene.vp[i].node0);
                matrix_scale_init(&g_main_scene.vp[i].mats[0].mat, 16.0f, 16.0f, 16.0f);
                vec3_add_inplace(&g_main_scene.vp[i].mats[0].mat,
                                 F5_PTR_GET(g_main_scene.vp[i].cam_pos, Vec3f)->x,
                                 F5_PTR_GET(g_main_scene.vp[i].cam_pos, Vec3f)->y,
                                 F5_PTR_GET(g_main_scene.vp[i].cam_pos, Vec3f)->z);

                F5_PTR_SET(g_main_scene.vp[i].head1.aux_ptr, void, NULL);
                F5_PTR_SET(g_main_scene.vp[i].head1.prev, void, NULL);
                F5_PTR_SET(g_main_scene.vp[i].head1.next, struct ListHead, NULL);
                F5_PTR_SET(g_main_scene.vp[i].head1.xform_node, void, &g_main_scene.vp[i].mats[1]);
                F5_PTR_SET(g_main_scene.vp[i].mats[1].next, void, &g_main_scene.vp[i].node1);
                matrix_scale_init(&g_main_scene.vp[i].mats[1].mat, 4.0f, 4.0f, 4.0f);
                vec3_add_inplace(&g_main_scene.vp[i].mats[1].mat,
                                 F5_PTR_GET(g_main_scene.vp[i].cam_pos, Vec3f)->x,
                                 F5_PTR_GET(g_main_scene.vp[i].cam_pos, Vec3f)->y,
                                 F5_PTR_GET(g_main_scene.vp[i].cam_pos, Vec3f)->z);

                g_main_scene.vp[i].node0.prev_flags = 0;
                F5_PTR_SET(g_main_scene.vp[i].node0.next, void, NULL);
                g_main_scene.vp[i].node0.draw_flags = 0x41000000;
                g_main_scene.vp[i].node0.render_flags = 0;
                F5_PTR_SET(g_main_scene.vp[i].node0.sub_ctx, void, NULL);
                g_main_scene.vp[i].node0.aux_flags = 0;
                node_pending_pair_clear(&g_main_scene.vp[i].node0);

                g_main_scene.vp[i].node1.prev_flags = 0;
                F5_PTR_SET(g_main_scene.vp[i].node1.next, void, NULL);
                g_main_scene.vp[i].node1.draw_flags = 0x41000000;
                g_main_scene.vp[i].node1.render_flags = 0;
                F5_PTR_SET(g_main_scene.vp[i].node1.sub_ctx, void, NULL);
                g_main_scene.vp[i].node1.aux_flags = 0;
                node_pending_pair_clear(&g_main_scene.vp[i].node1);
            }
        }

        if (g_has_water != 0 && !(g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)) {
            F5_PTR_SET(g_main_scene.vp[0].lists[3], void, &g_water_draw_node);
        }
        g_main_scene.dt = dt;

        if (!(g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)) {
            if (g_is_indoor_sector_level != 0) {
                sector_sky_node = world_sector_render_frame(&g_main_scene);
            } else {
                dyn_light_update_all(dt);
                sector_sky_node = NULL;
                if (g_has_heightmap_terrain != 0) {
                    heightmap_ring_update(&g_main_scene);
                }
                F5_PTR_GET(g_main_scene.vp[0].ctx, RenderCtx)->light_list = dyn_light_collect_visible(g_light_mgr, &g_main_scene);
            }
        }

        if (g_is_cutscene_active == 0 && !(g_mission_flags & MISSION_FLAG_HANGAR_ACTIVE)) {
            PlayerObj *player = F5_PTR_GET(craft_mgr->player, PlayerObj);
            if (!has_flag(player, 0x100000)) {
                craft_get_aim_hardpoint_xform(player, &tmp_mat);
                hud_target_reticle_update(0, &g_main_scene, &tmp_mat);
            }
        }

        if (!(g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)) {
            if (g_is_cutscene_active == 0 && !(g_mission_flags & (MISSION_FLAG_END_TRIGGERED | MISSION_FLAG_HANGAR_ACTIVE))) {
                actor_send_msg(g_entity_type_lists.list_player, ACTOR_MSG_DRAW, &g_main_scene);
            }
            actor_send_msg(g_entity_type_lists.list_units, ACTOR_MSG_DRAW, &g_main_scene);
            actor_send_msg(g_entity_type_lists.list_slot4, ACTOR_MSG_DRAW, &g_main_scene);
            actor_send_msg(g_entity_type_lists.list_slot7, ACTOR_MSG_DRAW, &g_main_scene);
            actor_send_msg(g_entity_type_lists.list_targetable, ACTOR_MSG_DRAW, &g_main_scene);
            actor_send_msg(g_entity_type_lists.list_slot11, ACTOR_MSG_DRAW, &g_main_scene);
            actor_send_msg(g_entity_type_lists.list_slot12, ACTOR_MSG_DRAW, &g_main_scene);
            static_obj_render_visible(&g_main_scene, dt);
        }

        if (!(g_mission_flags & MISSION_FLAG_HANGAR_ACTIVE) || (hud_radar_render(&g_main_scene), !(g_mission_flags & MISSION_FLAG_HANGAR_ACTIVE))) {
            actor_send_msg(g_entity_type_lists.list_hud_always, ACTOR_MSG_DRAW, &g_main_scene);
        }

        F5_PTR_SET(g_main_scene.vp[0].head1.next, struct ListHead, &g_main_scene.vp[0].head0);
        F5_PTR_SET(g_main_scene.vp[0].head0.next, struct ListHead, F5_PTR_GET(g_main_scene.vp[0].lists[3], void));
        F5_PTR_SET(g_main_scene.vp[0].lists[3], void, &g_main_scene.vp[0].head1);

        if (!(g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)) {
            if (g_has_heightmap_terrain != 0) {
                if (g_level_started == 0) {
                    terrain_render_frame(&g_main_scene);
                }
            } else if (g_is_indoor_sector_level != 0 && sector_sky_node != NULL) {
                void *old = F5_PTR_GET(g_main_scene.vp[0].lists[1], void);
                F5_PTR_SET(g_main_scene.vp[0].lists[1], void, sector_sky_node);
                F5_PTR_SET(sector_sky_node->next, void, old);
            }
        }

        if ((!(g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) || (g_is_indoor_sector_level == 0 && g_has_heightmap_terrain == 0)) &&
            g_current_level_id != LEVEL_SPECIAL_DARK && g_level_sky_actor_id != INVALID_IDX_U16) {
            actor_send_msg(g_level_sky_actor_id, ACTOR_MSG_DRAW, &g_main_scene);
        }

        first_frame = 0;
        tpool_io_lock();
        level_render_scene(&g_main_scene);
        dl_frame_seal();
        tpool_io_unlock();
        actor_list_flush_removed();
        frame_post_seal_gc(0xFF);
        g_frame_count++;
    }

    if (g_current_level_id != LEVEL_QUEENS_GAMBIT) {
        ((MissionStats *)g_mission_outcome)->friendlies_saved = 0;
    }
    ((MissionStats *)g_mission_outcome)->time = (u32)(g_frame_dt + 3.45f);

    {
        s32 count;
        count = F5_PTR_GET(g_level_data, ObjTable)->count;
        obj_p = (F5_PTR_CELL(ObjEntry) *)F5_PTR_GET(F5_PTR_GET(g_level_data, ObjTable)->list, ObjEntry *);
        if (count > 0) {
            do {
                obj = F5_PTR_GET(*obj_p, ObjEntry);
                if (obj->obj_inactive == 0 && (obj->obj_flags & 0x1000) && obj->obj_hp > 0) {
                    do {
                        do {
                            do {
                                do {
                                    do {
                                        ((MissionStats *)g_mission_outcome)->friendlies_saved++;
                                    } while (0);
                                } while (0);
                            } while (0);
                        } while (0);
                    } while (0);
                }
                count--;
                do {
                    do {
                        do {
                            do {
                                do {
                                    do {
                                        do {
                                            obj_p++;
                                        } while (0);
                                    } while (0);
                                } while (0);
                            } while (0);
                        } while (0);
                    } while (0);
                } while (0);
            } while (count > 0);
        }
    }

    if (g_current_level_id == LEVEL_LIBERATION_OF_CAMP_4) {
        g_carry_stats_to_next_level = 1;
        g_mission_stats = (*(MissionStats *)g_mission_outcome);
        g_carried_level_time = g_frame_dt;
        return;
    }
    g_carry_stats_to_next_level = 0;
}

void level_render_scene(SceneSubmitArgs *args) {
    extern u8 g_sky_fade_to_rgb[4];
    extern u8 g_sky_fade_from_rgb[4];

    Mat4x3 saved_mat;
    u8 rgb[4];
    SceneRenderCtx *ctx = F5_PTR_GET(args->ctx, SceneRenderCtx);
    s32 saved_overlay_count;
    void **saved_overlay_list;

    if (g_time_scale > 0.0f) {
        g_fade_blank_frames = 6;
        g_time_scale = 0.0f;
    }

    if (g_fade_blank_frames > 0) {
        color_rgb_bytes_store(0, 0, 0);
        dl_clear_pass_enable_set(1);
        F5_PTR_SET(ctx->draw_list, void, NULL);
        ctx->overlay_count = 0;
        F5_PTR_SET(ctx->overlay_list, void *, NULL);
        dl_segment_begin(ctx);
        if (g_fade_blank_frames < 5) {
            tpool_io_unlock();
            opkg_cache_flush_sync(0);
            tpool_io_lock();
        }
        g_fade_blank_frames--;
        return;
    }

    if (g_current_level_id == LEVEL_DISRUPTION_OF_COMM_4 || g_current_level_id == LEVEL_ANDREVEA_RIVER || g_current_level_id == LEVEL_DROID_CONTROL_SHIP || g_current_level_id == LEVEL_BONUS_2) {
        color_rgb_bytes_store(0, 0, 0);
        dl_clear_pass_enable_set(1);
    } else if (g_current_level_id == LEVEL_SPECIAL_DARK) {
        if (g_is_low_ram_4mb == 0) {
            if (g_frame_dt >= 18.3f && g_frame_dt <= 26.8f) {
                g_is_low_res_mode = 1;
            } else {
                g_is_low_res_mode = 0;
            }
        }
        if (g_frame_dt > 22.5f) {
            g_level_started = 1;
        }
        if (g_frame_dt >= g_sky_fade_end_time || (g_sky_fade_end_time - g_sky_fade_start_time) == 0.0f) {
            rgb[0] = g_sky_fade_to_rgb[0];
            rgb[1] = g_sky_fade_to_rgb[1];
            rgb[2] = g_sky_fade_to_rgb[2];
        } else {
            f32 t = (g_frame_dt - g_sky_fade_start_time) / (g_sky_fade_end_time - g_sky_fade_start_time);
            if (t > 100.0f) {
                t = 100.0f;
            }
            if (t < 0.0f) {
                t = 0.0f;
            }
            rgb[0] = (u8)((f32)(g_sky_fade_to_rgb[0] - g_sky_fade_from_rgb[0]) * t) + g_sky_fade_from_rgb[0];
            rgb[1] = (u8)((f32)(g_sky_fade_to_rgb[1] - g_sky_fade_from_rgb[1]) * t) + g_sky_fade_from_rgb[1];
            rgb[2] = (u8)((f32)(g_sky_fade_to_rgb[2] - g_sky_fade_from_rgb[2]) * t) + g_sky_fade_from_rgb[2];
        }
        color_rgb_bytes_store(rgb[0], rgb[1], rgb[2]);
        dl_clear_pass_enable_set(1);
    } else {
        dl_clear_pass_enable_set(0);
    }

    if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
        dl_clear_pass_enable_set(1);
        dl_append_rect_arg_b_set(1);
        if (g_has_heightmap_terrain != 0 || g_is_indoor_sector_level != 0) {
            dl_append_rect_arg_a_set(0);
        } else {
            dl_append_rect_arg_a_set(1);
        }
    }

    saved_overlay_list = F5_PTR_GET(ctx->overlay_list, void *);
    saved_overlay_count = ctx->overlay_count;
    ctx->overlay_count = 0;
    F5_PTR_SET(ctx->overlay_list, void *, NULL);
    F5_PTR_SET(ctx->draw_list, void, F5_PTR_GET(args->pass_sky, ScenePassList));
    dl_segment_begin(ctx);
    frame_counter_reset();
    dl_clear_pass_enable_set(0);

    ctx->overlay_count = 0;
    F5_PTR_SET(ctx->overlay_list, void *, NULL);
    F5_PTR_SET(ctx->draw_list, void, F5_PTR_GET(args->pass_space_bg, ScenePassList));
    dl_segment_begin(ctx);
    frame_counter_reset();
    dl_clear_pass_enable_set(0);

    if (g_has_water != 0 && !(g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)) {
        WaterPassNode *water_node = F5_PTR_GET(args->pass_water, WaterPassNode);
        WaterDrawSub *water_sub = F5_PTR_GET(F5_PTR_GET(water_node->sub_ref, WaterSubRef)->sub, WaterDrawSub);
        F5_PTR_SET(ctx->draw_list, void, water_node);
        F5_PTR_SET(water_node->next, void, NULL);
        water_sub->cur_dl_ptr = water_sub->base_dl_ptr;
    }

    F5_PTR_SET(ctx->draw_list, void, F5_PTR_GET(args->pass_main, ScenePassList));
    dl_segment_begin(ctx);
    dl_clear_pass_enable_set(0);

    if (g_boot_logo_pass0_enabled != 0) {
        ui_boot_logo_render_pass(0, ctx);
    }
    if (g_boot_logo_pass1_enabled != 0) {
        ui_boot_logo_render_pass(1, ctx);
    }
    frame_counter_reset();

    {
        ScenePassNode *pause_box = F5_PTR_GET(g_ui_paused_text_box, ScenePassNode);
        if (pause_box != NULL) {
            F5_PTR_SET(pause_box->next, void, saved_overlay_list);
            F5_PTR_SET(ctx->overlay_list, void *, pause_box);
        } else {
            F5_PTR_SET(ctx->overlay_list, void *, saved_overlay_list);
        }
    }

    ctx->overlay_count = saved_overlay_count;
    F5_PTR_SET(ctx->draw_list, void, F5_PTR_GET(args->pass_hud, ScenePassList));
    saved_mat = ctx->mat;
    matrix_identity_init(&ctx->mat);
    dl_segment_begin(ctx);
    ctx->mat = saved_mat;
}

void level_pause_enter(void) {

    if (!(g_mission_flags & MISSION_FLAG_SLOWMO_HOLD)) {
        if ((g_is_cutscene_active == 0) && (g_camera_script_active == 0) && !(g_mission_flags & MISSION_FLAG_HANGAR_ACTIVE) && !(g_level_exit_flags & 3) && (g_time_scale <= 0.0f) && !(g_mission_flags & MISSION_FLAG_END_TRIGGERED)) {
            g_camera_mode = 5;
            g_pause_restores_hud_bit = (((u32) g_mission_flags >> 9) ^ 1) & 1;
            g_mission_flags |= (MISSION_FLAG_HUD_HIDDEN | MISSION_FLAG_PAUSED);
            sndPauseVolume(0x32, 0x1F4, 0xFD);
            sndPauseVolume(0, 0x1F4, 0xFE);
            speech_pause();
            pad_controllers_reset_all();
            hud_target_visibility();
        }
    }
}

void level_bonus_stream_update(void) {
    extern void sndVolume();

    if (g_level_stream_handle == -1 && k_level_bonus_streams[g_current_level_id] != 0) {
        if (g_fade_blank_frames == 0) {
            sndVolume(0x40, 0, 0xFD);
            sndVolume(0x40, 0x3E8, 0xFE);
            speech_set_master_volume(0x40U);
            g_level_stream_handle = sndStreamAlloc(k_level_bonus_streams[g_current_level_id] - 1, 0x2B2A, 0xFF, 0x7F, 0x40, 0, 0, 0);
            return;
        }
    }
    if ((u32)(g_level_stream_handle + 2) >= 2U) {
        speech_set_master_volume(0x40U);
        if (sndStreamCheck(g_level_stream_handle) == 0) {
            sndVolume(0x6E, 0x3E8, 0xFD);
            sndVolume(0x6E, 0x3E8, 0xFE);
            speech_set_master_volume(g_speech_volume);
            g_level_stream_handle = -2;
        }
    }
}

void level_scene_seal_cb(void) {
    laser_pool_flush_meshes();
    if (g_has_heightmap_terrain != 0) {
        terrain_dynlight_swap_buffers();
    }
}

void level_unload_cleanup(void) {

    u32 i;
    void *p;

    eeprom_async_task_stop();
    p = ((s32 *)g_player_craft_mgr);
    for (i = 0; i < 2; i++) {
        player_craft_destroy(p, i);
    }
    F5_PTR_SET(scene_seal_handle_p, void, (void *)(0));
    string_table_free(p);
    music_shutdown_noop();
    static_obj_noop();
    weapons_shutdown();
    shadow_pool_free();
    coll_mesh_list_clear();
    sound_loop_sfx_shutdown();
    static_obj_emitters_stop_all();
    hob_model_shutdown();
    if (g_is_indoor_sector_level != 0) {
        world_sector_shutdown();
    }
    g_is_indoor_sector_level = 0;
    if (g_has_heightmap_terrain != 0) {
        terrain_shutdown();
    }
    g_has_heightmap_terrain = 0;
    dyn_light_mgr_destroy();
    camera_system_shutdown();
    actor_pool_shutdown();
    actor_ai_pool_shutdown();
    actor_list_shutdown();
    sndSilence();
    while (sndIsIdle() == 0) {
    }
}

void level_request_exit(s32 outcome_code) {

    ((MissionStats *)g_mission_outcome)->outcome_code = outcome_code;
    if (!(g_level_exit_flags & 3)) {
        g_level_exit_flags |= 1;
    }
}

s32 level_is_exiting(void) {

    return (g_level_exit_flags & 3) != 0;
}

void level_pause_exit(void) {

    if (g_camera_mode == CAM_MODE_COCKPIT) {
        g_camera_mode = 0;
        g_mission_flags &= ~MISSION_FLAG_PAUSED;
        if (g_pause_restores_hud_bit != 0) {
            g_mission_flags &= ~MISSION_FLAG_HUD_HIDDEN;
        }
        sndPauseVolume(0x7F, 0x1F4, 0xFD);
        sndPauseVolume(0x7F, 0x1F4, 0xFE);
        speech_resume();
        pad_record_flags_clear_by_channel(0);
        g_pause_request_flags &= ~PAUSE_REQ_EXIT;
    }
}
