/* bfn_funcs.h - Shared cross-TU function prototypes for BFN64. */
#ifndef BFN_FUNCS_H
#define BFN_FUNCS_H

#include "types.h"
#include "ovl_types.h"
#include "f5_shared_types.h"
#include "bfn_engine_structs.h"

/* external/asm */
extern f32 cosf(f32);
extern f32 fcos(f32);
extern f32 fsin(f32);
extern void *hob_inst_get_bounds(void *);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern void mtx34_mul(void *, void *, void *);
extern void mtx34_rotate_vec3(void *, void *, void *);
extern void mtx34_transform_point(void *, void *, void *);
extern void mtx_inverse_3x3(void *, void *);
extern void os_writeback_dcache(void *, u32);
extern void pc_hle_idle_forever(void);
extern unsigned int pc_hle_running_thread(void);
extern void quat_multiply(void *, void *, void *);
extern f32 sinf(f32);
extern f32 three_component_dot_product(void *, void *);
extern f32 vec3_length_overlay(void *);

/* libultra/gu */
extern float __cosf(float x);
extern float __sinf(float x);

/* libultra/io */
extern void osDpSetStatus(u32 data);
extern void osSpTaskYield(void);
extern void osViSetSpecialFeatures(u32 func);

/* main/gfx */
extern int coldtbl_record_bytes_total(void);
extern void color_rgb_bytes_store(s8 fillR, s8 fillG, s8 fillB);
extern void dc0_retry_wait(void);
extern void dl_append_rect_arg_a_set(u8 stored_byte);
extern void dl_append_rect_arg_b_set(u8 stored_byte);
extern void dl_clear_pass_enable_set(u8 stored_byte);
extern void dl_frame_seal(void);
extern void fb_display_mode_reinit_cycle(void);
extern void frame_counter_reset(void);
extern void frame_post_seal_gc(u8 mode);
extern void present_barrier_and_frame_record_drain(void);
extern void render_state_operand_a_select_from_table(s32 operandSelIdx);
extern void render_state_operand_b_select_from_table(s32 operandSelIdx);
extern void ring_cursor_zeroer(void);
extern void sample_frame_time_ratios(f32 *outRatiosFloatPtr);

/* main/io */
extern s32 drive_mount_load(u8 *mountEntryName);
extern s32 drive_mount_release(s32 mountIdx);
extern F5_RET_ABI(void *, int) engine_mutex_create(void);
extern u32 get_dslot_dev_base_offset(void);
extern void heap_tertiary_region_ptr_zero(void);
extern s32 pad_record_flags_clear_by_channel(s32 channel_idx);
extern s32 pad_records_pump(void);

/* main/math */
extern float float_fmod_wrap(float scalar_arg_1, float cast_walk_ptr);
extern float math_acos_via_asin_complement(f32 cosVal);
extern f32 math_asinf(f32 x);
extern f32 math_atan2_pos(f32 x, f32 y);
extern f32 matrix_identity_init(f32 *m);
extern void matrix_scale_init(f32 *m, f32 sx, f32 sy, f32 sz);
extern void mtx34_apply_quat(void *pNodeMatrix, f32 *q);
extern void quat_from_unit_axis_angle(f32 *q, f32 *axis, f32 deg);
extern void quat_rotate_vector(f32 *q, f32 *v, f32 *out);
extern void quat_slerp_step(f32 *q0, f32 *q1, f32 t, f32 *out);
extern void quat_to_matrix_convert(f32 *q, f32 *m);
extern u8 * record_name_field_copy(u8 *dst, const u8 *src, s32 n);
extern void rot_matrix_angle_fill(f32 *m, f32 deg);
extern void rot_matrix_y_deg(f32 *m, f32 deg);
extern void sincos_rotate_buffer_apply(f32 *m, f32 deg);
extern s32 string_compare_max_len_bound(u8 *a, u8 *b, s32 n);
extern f32 vec3_length(f32 *v);
extern f32 vec3_normalize_copy(f32 *dst, f32 *src);

/* main/sys */
extern void debug_font_init(void);
extern u32 prof_end(u8 id);
extern void prof_start(u8 id);
extern float vi_time_ratio_sample(void);

/* musyx/runtime */
extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
extern void sndFXAssignVolGroup2FXId(u16 passthru_a, u8 scalar_arg_2);
extern u32 sndFXPitchbend(u32 voiceIdWord, u16 pitchBendWord);
extern u32 sndFXStartEx(u16 table_entry_key, u8 arg_flag_2, u8 arg_flag_3, u8 entry_option_byte);
extern u32 sndFXSurroundPanning(u32 passthru_a, u8 passthru_b);
extern u32 sndFXVolume(u32 passthru_a, u8 passthru_b);
extern s32 sndIsIdle(void);
extern void sndPauseVolume(u8 b_passthru_1, u16 w_passthru_2, u8 b_passthru_3);
extern void sndSeqStop(u32 wrapped_arg);
extern void sndSilence(void);
extern u32 sndStreamAlloc(u32 sid, u32 frq, u8 fx, u8 vol, u8 pan, u8 span, u8 prio, u8 studio);
extern u32 sndStreamCheck(u32 id);
extern void sndStreamFree(u32 stid);
extern void sndStreamMixParameter(u32 id, u8 vol, u8 pan, u8 span, u8 fx);
extern void streamExit(void);
extern u32 streamSetTable(void *dir, void *samples);

/* overlay/actors */
extern void hob_inst_set_alpha_clamped(BfnHobInst *model_instance, u8 alpha_value);
extern void hob_inst_set_rgba_clamped(BfnHobInst *model_instance, ColorRGBA *rgba);
extern void static_obj_apply_hit(u32 object_handle, void *event_data);
extern s32 static_obj_iter_collidable_next(s32 *iterator);
extern void wingman_speech_release_voice(s8 *voice_slot);

/* overlay/ai */
extern s32 ai_difficulty_to_index(s32 difficulty);

/* overlay/audio */
extern void music_play_stinger(s16 song_id, s32 immediate, s8 volume);
extern f32 sound_level_dist_scale_get(void);
extern void sound_listener_snap_to_camera(void);
extern s32 sound_load_song_data(s32 song_id);
extern s32 sound_song_play(u16 song_id, s32 play_params);
extern void speech_fade_out_and_lock(void);
extern s32 speech_init(u8 bank_idx, u8 master_vol);
extern void speech_queue_back(s32 stream_id, u8 volume, f32 delay, u16 flags);
extern void speech_set_master_volume(u8 master_vol);
extern s32 speech_shutdown(void);
extern void speech_unlock(void);
extern void speech_update(f32 dt);

/* overlay/camera */
extern void camera_exit_alt_chase_mode(u32 pair_idx);
extern void camera_exit_turret_mode(u32 pair_idx);
extern void camera_force_player_mode(u32 pair_idx, u8 mode, s32 target_id);
extern void * camera_get_active(s32 cam_idx);
extern s32 camera_should_draw_player_craft(u32 player_idx);
extern void camera_update_all(f32 dt);

/* overlay/collision */
extern s32 coll_ray_vs_model(BfnHobInst *actor, Vec3f *origin, Vec3f *dir, BfnRayHit *hit, f32 max_t);
extern s32 sector_coll_slide_move(u16 idx_2, Vec3f *vec, Vec3f *dst_2, u16 *ptr, f32 val, Vec3f *dst_3, s32 flags_2);

/* overlay/craft */
extern void craft_pad_rumble_start(BfnPlayerCraftMgr *player_mgr, u32 player_idx, s32 pattern_idx);
extern void craft_pad_rumble_stop(BfnPlayerCraftMgr *player_mgr, u32 player_idx);
extern void player_craft_mgr_init(BfnPlayerCraftMgr *mgr);
extern void player_craft_update(BfnPlayerCraftMgr *mgr, u32 player_idx, f32 dt);
extern s32 shadow_spawn_scorch_decal(f32 pos_x, f32 pos_z, f32 half_w, f32 half_h, u16 tex_slot, f32 fade_rate);

/* overlay/fx */
extern void actor_local_to_world_pos(s32 actor_id, Vec3f *out_extents, Vec3f *out_center);
extern void craft_contrail_reset(u8 slot_idx);
extern void * craft_thruster_fx_create(BfnHobInst *model_instance, s32 player_idx);
extern void debris_chunk_spawn(Vec3f *origin, Vec3f *velocity, f32 trail_rate, f32 size, f32 trail_life, u16 room_idx);
extern void debris_chunks_spawn_random(Vec3f *origin, f32 radius, s32 min_count, s32 max_count, f32 life_base, f32 life_var, f32 size_base, f32 size_var, f32 spin_base, f32 spin_var, f32 speed_base, f32 speed_var, s32 cone_max_deg, s32 cone_min_deg, u16 chunk_type);
extern s32 debris_trail_emitter_create(s32 owner_id, void *pose, f32 trail_life, f32 trail_rate, f32 size);
extern s32 dust_cloud_emitter_spawn(Vec3f *origin, s32 owner_id, f32 radius_scale, f32 size, f32 rise_speed, f32 duration);
extern s32 dyn_light_spawn_attached(Vec3f *pos, f32 radius, F5ColorRGBA *color, s32 owner_id, s32 flags, f32 falloff);
extern void dyn_light_update_all(f32 dt);
extern void explosion_spawn_cluster_debris(Vec3f *origin, f32 radius, u8 style, u16 debris_tex_id, s32 skip_cull, s32 heavy_debris);
extern void explosion_spawn_delayed_burst(Vec3f *origin, u32 count, f32 spread, f32 rand_scale, f32 base_scale, f32 delay_step, s32 sfx_id);
extern f32 fx_rand_float(void);
extern s32 fx_rand_int(void);
extern void fx_rand_seed_set_alt(s32 seed);
extern Vec3f * fx_rand_unit_vec(Vec3f *out_dir);
extern f32 ground_follow_height(BfnActorEntry *actor, Vec3f *query_pos, s32 include_water);
extern f32 ground_follow_height_default(BfnActorEntry *actor, s32 include_water);
extern s32 model_flares_attach(BfnHobInst *model_inst);
extern void particle_emitter_attach_actor(s32 actor_id, s32 target_actor_id, Vec3f *offset, f32 inherit_vel_scale);
extern void random_cone_dir(Vec3f *out_scaled, Vec3f *out_dir, f32 magnitude, s32 max_cone_deg, s32 pitch_deg, s32 yaw_deg);
extern void smoke_column_spawn_burst(void *xform, f32 life, Vec3f *scale, f32 size_mult, void *color, u16 tile_idx);
extern s32 smoke_trail_emitter_spawn(Vec3f *origin, s32 owner_id, f32 radius_scale, f32 size, f32 rise_speed, f32 duration);
extern void spark_arc_spawn_between(s32 actor_id, Vec3f *out_origin, Vec3f *out_u_edge, Vec3f *out_v_edge, f32 radius_scale);
extern void spark_arc_spawn_simple(s32 actor_id, void *out_world, f32 radius_scale);
extern s32 spark_burst_spawn(Vec3f *origin, f32 duration, f32 scale, f32 size_start, f32 size_end, void *color_ptr, u16 tex_mode, f32 gravity);
extern void vec3_scale_random_range(Vec3f *out_vec, f32 min_scale, f32 max_scale);
extern void wake_ripple_spawn_random(void *basis_ptr, s16 owner_id);
extern void water_splash_spawn(Vec3f *origin, f32 inner_radius, f32 outer_radius, f32 height_scale, f32 spread_rate, f32 duration);
extern s32 water_spray_spawn_at_actor(s32 actor_id, Vec3f *spray_scale);

/* overlay/hud */
extern void hud_craft_actor_message(void);
extern void hud_radar_level_exit(s32 hangar_idx, u8 hangar_type, s32 is_interior);

/* overlay/sys */
extern s32 anim_stub_ret0(void);
extern void font_bank_register_layers(u16 bank_idx, u8 priority);
extern void font_mgr_reset_all(void);
extern void font_set_layout_params(u8 layout_flags, s16 align_width, s16 wrap_width);
extern void font_slot_set_alpha(u16 bank_idx, u16 slot_idx, u8 alpha);
extern f32 font_slot_set_centered_scale(u16 bank_idx, u16 slot_idx, f32 target_scale);
extern f32 frame_timer_step_dt(void);
extern void hob_model_init(u16 chrome_texture, u16 level_texture);
extern void hob_model_shutdown(void);
extern s32 input_pressed_buttons(u8 pad_idx);
extern void level_config_apply_display(s32 level_id);
extern s32 level_is_exiting(void);
extern void level_load_init(void);
extern s32 level_obj_check_spawn_cond(void *ptr);
extern void * level_obj_find_by_name(u32 name_str);
extern s32 level_obj_in_despawn_range(Vec3f *vec);
extern s32 level_objects_load(char *level_name);
extern void level_request_exit(s32 outcome_code);
extern void level_run_main_loop(void);
extern void level_unload_cleanup(void);
extern f32 math_ease_in_out_quad(f32 t);
extern void pad_button_states_clear(u32 pad_idx, u32 clear_mask, u8 clear_prev);
extern void pad_button_states_update(void);
extern s32 pad_read_buttons(u32 pad_idx);
extern void tpool_init(void);
extern void tpool_io_lock(void);
extern void tpool_io_unlock(void);
extern void tpool_shutdown(void);

/* overlay/terrain */
extern void heightmap_alloc_vtx_buffers(f32 *cam_pos);
extern s32 obb_raycast_terrain_grid(Vec3f *origin, Vec3f *dir, f32 radius, void *out_hit, u16 flags);

/* overlay/ui */
extern void backdrop_tile_heights_clear(void);
extern void ui_anim_begin_in(void);
extern s32 ui_anim_track_eval(s32 track_idx, f32 *out_val);
extern void ui_credits_run(void);
extern void ui_idle_timer_tick(f32 *timer_ptr);
extern void ui_jukebox_run(s32 run_mode);
extern void ui_passcode_wheel_destroy(void);
extern void ui_passcode_wheel_init(f32 pos_x, f32 pos_y, f32 rot_x, f32 base_scale);
extern u8 ui_passcode_wheel_update(f32 visible_scale, s32 allow_input, s32 pulse_selected);
extern s32 ui_screen_briefing_run(s32 fade_audio);
extern void ui_screen_end(void);
extern void ui_screen_main_run(void);
extern s32 ui_screen_mission_select_run(u8 initial_level);
extern void ui_sfx_back(void);
extern void ui_sfx_error(void);
extern void ui_sfx_move(void);
extern void ui_sfx_select(void);
extern void ui_text_layout(s32 slot_idx, void *text_str, f32 scale_mult, s32 merge_target_idx);
extern void ui_text_slots_free(void);

/* overlay/world */
extern F5_RET_ABI(void *, u32) actor_get_pose(u32 actor_handle);
extern void actor_integrate_vel(BfnActorEntry *move_entry, f32 delta_time);
extern u32 actor_list_add(u32 list_handle, BfnActorEntry *task_entry);
extern s32 actor_list_alloc_node(BfnActorEntry *handle_owner);
extern void actor_list_init(void);
extern s32 actor_list_iter_next(u32 *iterator);
extern s32 actor_list_remove(u32 list_handle, BfnActorEntry *task_entry);
extern void actor_pool_init(void);
extern void cutscene_start(u32 idx);
extern void eeprom_async_task_start(void);
extern void eeprom_async_task_stop(void);
extern void save_name_unpack(u16 packed, u8 *dst);
extern void save_options_commit(void);
extern void save_slot_new_game(u8 slot_idx, const char *player_name);
extern void save_slot_save(u8 slot_idx);
extern s32 save_unlock_flag_get(u8 flag_idx);
extern void save_unlock_flag_set(u8 flag_idx);

#endif /* BFN_FUNCS_H */
