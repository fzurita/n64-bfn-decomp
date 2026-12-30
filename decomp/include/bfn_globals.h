/* bfn_globals.h - Shared cross-TU global variable declarations for BFN64. */
#ifndef BFN_GLOBALS_H
#define BFN_GLOBALS_H

#include "types.h"
#include "ovl_types.h"
#include "f5_shared_types.h"
#include "bfn_engine_structs.h"

extern s32 dl_arena_owner;
extern u32 dl_cursor_snapshot_w;
extern u32 dl_segment_addr_stack[];
extern u8 dl_tex_blend_mode;
extern u8 drive_cmd_slot_index_w;
extern s32 drive_dir_entry_count;
extern s32 drive_task_completion_msgq;
extern s32 g_actor_free_top;
extern f32 g_boot_logo_fade_end_time;
extern f32 g_boot_logo_fade_start_time;
extern u8 g_boot_logo_pass0_enabled;
extern u8 g_boot_logo_pass1_enabled;
extern s32 g_cam_blend_active_flags;
extern s32 g_cam_free_mode_flag;
extern s32 g_camera_mode;
extern u8 g_camera_script_active;
extern s32 g_craft_shore_blocked;
extern u8 g_current_level_id;
extern u8 g_cutscene_script_lock;
extern u8 g_dcs_sky_obj_visible;
extern s32 g_dl_emit_stat_count;
extern u16 g_dl_fb_patch_cmd_count;
extern u32 g_dl_fb_patch_cmd_ptrs[];
extern u32 g_dl_lane_head_ptr_slots[2];
extern u32 g_dl_lane_tail_ptr_slots[2];
extern u8 g_dl_modrgba_reset_latch;
extern u32 g_dl_parity_chunk_heads[2];
extern u16 g_dl_segment_stack_count;
extern s8 g_dl_tex_cur_fmt;
extern u16 g_envmap_chrome_tex;
extern u16 g_envmap_level_tex;
extern u8 g_explo_texmat_ids[];
extern s32 g_frame_count;
extern f32 g_frame_dt;
extern u8 g_game_paused;
extern u8 g_has_heightmap_terrain;
extern u8 g_has_water;
extern s32 g_hmap_vtx_plane_size;
extern f32 g_inactivity_timer;
extern u16 g_io_activity_flags;
extern u8 g_is_cutscene_active;
extern u8 g_is_indoor_sector_level;
extern u8 g_is_low_ram_4mb;
extern u8 g_is_low_res_mode;
extern f32 g_letterbox_cur;
extern f32 g_letterbox_target;
extern u8 g_level_started;
extern u32 g_map_obj_count;
extern Vec3f g_medals_camera;
extern u8 g_mission_fail_reason_idx;
extern s32 g_pad_connected_bitmask;
extern u32 g_pause_request_flags;
extern u8 g_pause_restores_hud_bit;
extern f32 g_pending_cutscene_delay;
extern u8 g_pending_cutscene_id;
extern s32 g_player_actor_id;
extern s32 g_player_ctrl_preset[2];
extern f32 g_poly_coll_vert_scale;
extern u8 g_profiler_rdp_enabled;
extern u16 g_screen_height;
extern f32 g_sky_fade_end_time;
extern f32 g_sky_fade_start_time;
extern u16 g_smoke_exp_texmat_id;
extern u8 g_speech_volume;
extern F5_PTR_CELL(u8) g_stats_code_chars;
extern f32 g_target_fps;
extern f32 g_time_scale;
extern u16 g_tpool_free_pages;
extern f32 g_ui_delta_time;
extern s32 g_ui_initialized;
extern F5_PTR_CELL(void) g_ui_paused_text_box;
extern u16 g_ui_slider_tex;
extern F5_PTR_CELL(u16) g_ui_string_table_offsets;
extern volatile u8 g_vi_reset_halt_flag;
extern u32 g_vi_ticks_per_frame;
extern f32 g_water_scroll_u;
extern f32 g_water_scroll_v;
extern f32 g_wingman_hit_alert_timer;
extern u8 g_world_frame_counter;
extern u8 g_world_prev_frame_counter;
extern u8 g_world_shift_enabled;
extern f32 g_world_shift_end_time;
extern f32 g_world_shift_start_time;
extern u16 g_world_unstreamed_vis_count;
extern F5_PTR_CELL(u16) g_world_vis_sector_ids;
extern u8 k_craft_secondary_weapons[];
extern f32 k_level_craft_ambient_scale[];
extern u8 k_level_default_craft[];
extern s32 k_player_craft_model_names[];
extern s32 k_player_craft_rcar_cnd_model;
extern s32 k_weapon_model_names[];
extern u32 mode_starter_fptr_pp;
extern s32 osTvType;
extern u32 os_running_thread;
extern s32 present_barrier_msgq;
extern s16 rsp_current_matrix_coeff_words[3];
extern u8 tex_state_id_edc;

#endif /* BFN_GLOBALS_H */
