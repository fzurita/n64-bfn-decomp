/* Merged Pure-C TU: overlay/actors/actor_droideka (5 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "actor_messages.h"
#include "script_vm_ops.h"
#include "bfn_vec3f.h"

typedef enum DroidekaState {
    DROIDEKA_STATE_IDLE   = 2,
    DROIDEKA_STATE_COMBAT = 3,
    DROIDEKA_STATE_RETURN = 4,
    DROIDEKA_STATE_FOLD   = 5,
    DROIDEKA_STATE_ROLL   = 6,
    DROIDEKA_STATE_HOLD   = 7,
    DROIDEKA_STATE_DYING  = 8,
    DROIDEKA_STATE_DEAD   = 9
} DroidekaState;

enum {
    DROIDEKA_ANIM_FLAG_DONE  = 0x20000,
    DROIDEKA_ANIM_FLAG_EVENT = 0x40000
};

typedef struct {
    f32 m[12];
} Pose;
typedef struct {
    u8 pad00[0x3C];
    f32 model_scale;
    u8 pad40[0x10];
    f32 bound_radius;
} ModelRes;
typedef struct {
    u32 header;
    u8 mtx34[0x30];
} DroidekaMtxBuf;
typedef struct {
    F5_PTR_CELL(ModelRes) model_def;
    u8 pad04[0x0A];
    u16 sector_id;
    u8 pad10[0x0C];
    F5_PTR_CELL(DroidekaMtxBuf) mtx_buf;
} ModelInst;
typedef struct {
    u8 pad00[0x234];
    Vec3f pos;
    Vec3f dir;
    u8 pad24C[0x0C];
    Vec3f vel;
} ObjPhys;
typedef struct {
    F5_PTR_CELL(ModelInst) model_inst;
    F5_PTR_CELL(void) spawn_def;
    F5_PTR_CELL(ObjPhys) ai_ctx;
    s32 anim_flags;
    u8 pad10[0x04];
    u16 anim_clip;
    u8 pad16[0x0E];
    f32 anim_fps;
    u8 pad28[0x14];
    u8 sfx_emitter[0x44];
    u8 sfx_active;
    s8 rolling_sfx;
    u8 state;
    u8 next_state;
    s8 prev_state;
    u8 barrel_hps[4];
    s8 visible;
    u8 suppress_fire_anim;
    s8 shield_up;
    u8 script_controlled;
    u8 pad8D;
    s16 shots_left;
    f32 bound_radius;
    f32 model_scale;
    f32 shield_cooldown;
    s32 shield_actor_id;
    f32 roll_speed_scale;
    u8 padA4[0x1C];
    f32 fire_timer;
    u8 padC4[0x08];
    s32 shadow;
    s16 unused_d0;
} Droideka;
typedef struct {
    u8 pad00[0x24];
    Vec3f vel;
} ObjVel8;
typedef struct {
    u8 pad00[0x04];
    F5_PTR_CELL(Droideka) state;
    F5_PTR_CELL(ObjVel8) pose;
    F5_PTR_CELL(ModelInst) model_inst;
    u8 pad10[0x04];
    s32 actor_id;
    u8 pad18[0x07];
    u8 list_count;
    s32 list_ids[8];
} DroidekaActor;
typedef struct {
    u8 pad00[0x10];
    Vec3f pos;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 scale;
    u8 pad2C[0x7C];
    s32 init_mode;
    s32 shield_hp;
    u8 padB0[0x04];
    f32 turn_rate;
} SpawnArgs;
typedef struct {
    u8 pad00[0x04];
    F5_PTR_CELL(void) attacker_id;
    u8 pad08[0x04];
    Vec3f knock;
} HitArgs;
typedef struct {
    u8 cmd_type;
    u8 pad01[0x03];
    u16 shot_limit;
} Msg7Sub;
typedef struct {
    u8 cmd_type;
    u8 cmd_mode;
    u8 pad02[0x02];
    F5_PTR_CELL(Msg7Sub) cmd_data;
} Msg7Args;
typedef struct {
    u8 pad00[0x04];
    s32 list_enemy_a;
    u8 pad08[0x20];
    s32 list_prop;
    u8 pad2C[0x18];
    s32 list_collidable;
    s32 list_enemy_b;
} DroidekaEntityLists;
typedef struct {
    f32 x, y, z;
} DroidekaStateVec3f;
typedef struct {
    DroidekaStateVec3f v;
    u8 pad[0x34];
} DroidekaWorkBuf;
typedef struct {
    DroidekaStateVec3f v;
    f32 rad;
} DroidekaBounds;
typedef struct {
    u8 pad0[0xE];
    u16 sector_id;
} DroidekaStateModel;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(DroidekaStateModel) model_inst;
} DroidekaStateActor;
typedef struct {
    u8 pad0[0xC];
    DroidekaStateVec3f fwd;
    u8 pad18[0xC];
    DroidekaStateVec3f vel;
} DroidekaStatePose;
typedef struct {
    u8 pad0[0x8];
    u32 flags;
    u8 padC[0x220];
    s32 actor_id;
    s32 spawn_def;
    DroidekaStatePose pose;
} DroidekaStateAiCtx;
typedef struct {
    F5_PTR_CELL(void) model_inst;
    s32 spawn_def;
    F5_PTR_CELL(DroidekaStateAiCtx) ai_ctx;
    u8 anim_player[0x75];
    u8 rolling_sfx;
    u8 state;
    u8 next_state;
    u8 prev_state;
    u8 barrel_hps[6];
    u8 shield_up;
    u8 pad8C[0x10];
    s32 shield_actor_id;
    s32 roll_speed_scale;
    union {
        struct {
            f32 idle_timer;
            u8 idle_playing;
        } s;
        DroidekaStateVec3f vec;
    } uA4;
    f32 turn_angle;
    f32 turn_delta;
    f32 turn_t;
    f32 turn_rate;
    f32 fire_timer;
    f32 aim_spread;
    u8 barrel_idx;
    u8 unfolding;
} DroidekaStateCtx;
typedef struct {
    f32 m[3][3];
} Mat3f;
typedef struct {
    u8 pad00[0x08];
    s32 flags;
    u8 pad0C[0x220];
    s32 actor_id;
    u8 pad230[0x04];
    Vec3f pos;
    u8 fwd[0x10];
} DroidekaUpdAiCtx;
typedef struct {
    F5_PTR_CELL(void) model_inst;
    u8 pad04[0x04];
    F5_PTR_CELL(DroidekaUpdAiCtx) ai_ctx;
    s32 anim_flags;
    u8 pad10[0x04];
    u16 anim_clip;
    u8 pad16[0x6C];
    u8 state;
    u8 next_state;
    u8 pad84;
    u8 barrel_hps[4];
    u8 visible;
    s8 suppress_fire_anim;
    u8 shield_up;
    s8 script_controlled;
    u8 pad8D;
    s16 shots_left;
    u8 pad90[0x0C];
    s32 shield_actor_id;
    u8 padA0[0x04];
    union {
        struct {
            f32 timer;
            u8 playing;
        } idle;
        Vec3f base_fwd;
    } phase_data;
    f32 turn_angle;
    f32 turn_delta;
    f32 turn_t;
    f32 turn_rate;
    f32 fire_timer;
    f32 aim_spread;
    u8 barrel_idx;
    u8 unfolding;
} DroidekaUpdState;
typedef struct {
    u8 pad0[0x22C];
    s32 actor_id;
} DroidekaAlertAiCtx;
typedef struct {
    u8 pad0[0x8];
    F5_PTR_CELL(DroidekaAlertAiCtx) ai_ctx;
} DroidekaAlertState;
typedef struct {
    f32 x, y, z;
} DroidekaSfxVec3f;
typedef struct {
    s32 sfx_hdr;
    f32 max_dist;
} DroidekaSfxEntry;
typedef struct {
    u8 pad0[0x3C];
    u8 sfx_emitter[0x44];
    u8 sfx_active;
    u8 rolling_sfx;
} DroidekaSfxState;
typedef struct {
    DroidekaSfxVec3f pos;
    u8 basis[0x18];
    DroidekaSfxVec3f vel;
} DroidekaSfxPose;
typedef struct {
    f32 dt;
    F5_PTR_CELL(DroidekaSfxVec3f) listener_pos;
} DroidekaSfxEvent;

extern DroidekaEntityLists g_entity_type_lists;
extern s32 k_droideka_anim_clips;
extern s32 g_frame_count;
extern s32 g_droideka_idle_frame;
extern u8 g_droideka_idle_prev_cnt;
extern u8 g_droideka_idle_cur_cnt;
extern f32 g_inactivity_timer;
extern u8 k_droideka_barrel_order[];
extern s32 g_entity_list_units;
extern s32 k_sfx_droideka_roll;

extern void model_asset_load_by_name(const char *);
extern ModelInst *hob_inst_create(const char *, s32);
extern s32 sprintf(char *, const char *, ...);
extern s32 hob_inst_get_hardpoint_count(ModelInst *, char *, s32 *);
extern void actor_ai_create(ObjPhys **, DroidekaActor *, void *, s32, void *, s32);
extern void ai_weapon_init_from_script(ObjPhys *, s32, s32, f32, f32, f32);
extern void anim_player_init(void *, void *);
extern s32 ai_path_init_from_script(ObjPhys *, void *);
extern void pose_set_euler(Vec3f *, f32, f32, f32);
extern void pose_to_mtx34_scaled(void *, Vec3f *, f32);
extern void actor_list_add(s32, DroidekaActor *);
extern void actor_ai_update_sector(ObjPhys *);
extern s32 dsphere_spawn_for_actor(s32, f32);
extern void dsphere_set_hp(s32, s32);
extern s32 shadow_slot_acquire(f32, f32, s32, s32, s32);
extern void sndRemoveEmitter(void *);
extern void shadow_slot_release(s32);
extern void actor_ai_destroy(ObjPhys **);
extern void hob_inst_destroy(ModelInst *);
extern s32 actor_ai_check_active(ObjPhys *);
extern void actor_destroy(s32);
extern void anim_player_update(void *, f32);
extern void ai_movement_update(ObjPhys *, f32);
extern void *hob_inst_find_node_by_name(ModelInst *, const char *, s32 *);
extern void hob_node_compute_world_pos(Pose *, void *, u32);
extern void dsphere_set_pos(s32, Pose *);
extern s32 hob_inst_submit_visible(void *, ModelInst *, s32, f32, s32);
extern void anim_player_apply(void *, ModelInst *);
extern void shadow_slot_submit(void *, ObjVel8 *, s32, u16);
extern s32 dsphere_is_active(s32);
extern void weapon_hit_fx_spawn(void *, s32);
extern s32 ai_apply_damage(ObjPhys *, void *);
extern void vec3_normalize(Vec3f *);
extern s32 actor_list_remove(s32, DroidekaActor *);
extern s32 fx_rand_int(void);
extern s32 ai_movement_set_mode(DroidekaStateAiCtx *, s32);
extern void anim_player_play_clip(void *, s32, s32, f32, f32, f32);
extern s32 sound_play_3d_weapon_sfx(void *, s32);
extern s32 anim_player_get_clip_len(void *, s32);
extern void dsphere_deactivate(s32);
extern DroidekaBounds *hob_inst_get_bounds(void *);
extern void fx_rand_unit_vec(DroidekaStateVec3f *);
extern s32 shockwave_spawn(s32, void *, void *, s32, f32, f32, f32, f32);
extern void explosion_cluster_spawn(void *, f32, s32, s32, f32, f32);
extern void spark_burst_spawn(void *, f32, f32, f32, f32, void *, s32, f32);
extern void dsphere_activate(s32);
extern s32 ai_has_valid_target(DroidekaUpdAiCtx *);
extern void rot_matrix_angle_fill_b(Mat3f *, f32);
extern void math_scalar_util_4(Mat3f *, void *, void *);
extern void hob_inst_get_hardpoint_indexed(void *, s32, s32, s32 *, Pose *, void *, s32);
extern s32 ai_aim_weapon_at_target(DroidekaUpdAiCtx *, Pose *, f32, f32, f32);
extern void dsphere_flash_hit(s32, f32);
extern void weapon_fire_projectile(s32, s32, Pose *, Vec3f *, s32, f32, f32);
extern Vec3f *ai_get_target_pose(DroidekaUpdAiCtx *, s32);
extern f32 vec3_length(Vec3f *);
extern s32 spatial_find_nearby_same_class(s32 *, s32, s32, f32, s32);
extern void sound_emitter_start_actor(void *, void *, void *, s32);
extern void sound_emitter_update_actor(void *, void *, void *, s32);
void actor_droideka_set_state(DroidekaStateCtx *state_obj, u8 new_state);
s32 actor_droideka_update_state(DroidekaUpdState *state_obj, f32 *event_data);
void actor_droideka_alert_nearby(DroidekaAlertState *state_obj, s32 radius);
void actor_droideka_update_sfx(DroidekaSfxState *sfx_state, DroidekaSfxPose *pose, DroidekaSfxEvent *event_data);

extern void *actor_get_entry(u32);
extern s32 actor_send_msg(u32, s32, s32);
extern s32 ai_acquire_target(void *, u32, u32, f32);
extern f32 ai_get_dist_to_target(void *, void *);

s32 actor_droideka_handler(DroidekaActor *actor_obj, u16 msg_id, void *event_data) {

    char buf[0x40];
    Pose shield_pos;
    s32 hp_idx;
    u32 node_idx;
    Droideka *state = F5_PTR_GET(actor_obj->state, Droideka);

    switch (msg_id) {
        case ACTOR_MSG_PRELOAD:
            model_asset_load_by_name("droideka");
            return 1;

        case ACTOR_MSG_INIT: {
            SpawnArgs *sp = (SpawnArgs *)event_data;
            s32 i;
            ModelInst *mdl;
            ObjPhys *phys;
            f32 sc;

            F5_PTR_SET(state->spawn_def, void, sp);
            sp->turn_rate = 180.0f;
            F5_PTR_SET(actor_obj->model_inst, ModelInst, F5_PTR_SET(state->model_inst, ModelInst, hob_inst_create("droideka", 0)));
            for (i = 1; i < 5; i++) {
                sprintf(buf, "gn%d", i);
                hob_inst_get_hardpoint_count(F5_PTR_GET(state->model_inst, ModelInst), buf, &hp_idx);
                state->barrel_hps[i - 1] = hp_idx;
            }
            state->rolling_sfx = 0;
            state->sfx_active = 0;
            state->roll_speed_scale = 1.0f;
            actor_ai_create(&state->ai_ctx, actor_obj, sp, 0, 0, 0);
            ai_weapon_init_from_script(F5_PTR_GET(state->ai_ctx, ObjPhys), 0, 0, 80.0f, 450.0f, 0);
            state->state = 0;
            state->shots_left = 30000;
            anim_player_init(&state->anim_flags, &k_droideka_anim_clips);
            if (ai_path_init_from_script(F5_PTR_GET(state->ai_ctx, ObjPhys), sp) == 0) {
                F5_PTR_GET(state->ai_ctx, ObjPhys)->pos = sp->pos;
                pose_set_euler(&F5_PTR_GET(state->ai_ctx, ObjPhys)->pos, sp->rx, sp->ry, sp->rz);
            }
            phys = F5_PTR_GET(state->ai_ctx, ObjPhys);
            phys->vel.x = phys->vel.y = phys->vel.z = 0.0f;
            mdl = F5_PTR_GET(state->model_inst, ModelInst);
            sc = F5_PTR_GET(mdl->model_def, ModelRes)->model_scale * sp->scale;
            state->model_scale = sc;
            state->bound_radius = sc * F5_PTR_GET(mdl->model_def, ModelRes)->bound_radius;
            pose_to_mtx34_scaled(F5_PTR_GET(mdl->mtx_buf, DroidekaMtxBuf)->mtx34, &phys->pos, sc);
            state->unused_d0 = 0;
            actor_list_add(g_entity_type_lists.list_enemy_a, actor_obj);
            actor_list_add(g_entity_type_lists.list_collidable, actor_obj);
            actor_list_add(g_entity_type_lists.list_enemy_b, actor_obj);
            actor_ai_update_sector(F5_PTR_GET(state->ai_ctx, ObjPhys));
            i = 2;
            switch (sp->init_mode) {
                case SCRIPT_PATROL_IDLE:
                    i = 2;
                    break;
                case SCRIPT_PATROL_MARCH:
                    i = 6;
                    break;
            }
            actor_droideka_set_state((DroidekaStateCtx *)state, i);
            state->shield_actor_id = dsphere_spawn_for_actor(actor_obj->actor_id, 3.0f);
            dsphere_set_hp(state->shield_actor_id, sp->shield_hp);
            state->shield_up = 0;
            state->script_controlled = 0;
            state->shield_cooldown = 0.0f;
            state->shadow = shadow_slot_acquire(1.0f, 1.0f, 1, 0, 0);
            break;
        }

        case ACTOR_MSG_FREE:
            if (state->sfx_active != 0) {
                sndRemoveEmitter(state->sfx_emitter);
            }
            if (state->shadow != 0) {
                shadow_slot_release(state->shadow);
            }
            actor_ai_destroy(&state->ai_ctx);
            hob_inst_destroy(F5_PTR_GET(state->model_inst, ModelInst));
            return 1;

        case ACTOR_MSG_UPDATE: {
            f32 dt = *(f32 *)event_data;
            if (actor_ai_check_active(F5_PTR_GET(state->ai_ctx, ObjPhys)) == 0) {
                actor_destroy(actor_obj->actor_id);
                return 1;
            }
            if (state->state != 9) {
                anim_player_update(&state->anim_flags, dt);
                ai_movement_update(F5_PTR_GET(state->ai_ctx, ObjPhys), dt);
                if (actor_droideka_update_state((DroidekaUpdState *)state, (f32 *)event_data) != 0) {
                    actor_droideka_update_sfx((DroidekaSfxState *)state, (DroidekaSfxPose *)F5_PTR_GET(actor_obj->pose, ObjVel8), (DroidekaSfxEvent *)event_data);
                    pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(state->model_inst, ModelInst)->mtx_buf, DroidekaMtxBuf)->mtx34, &F5_PTR_GET(state->ai_ctx, ObjPhys)->pos, state->model_scale);
                    if (state->shield_actor_id != INVALID_IDX_U16) {
                        if (actor_get_entry(state->shield_actor_id) == 0) {
                            state->shield_up = 0;
                            state->shield_actor_id = 0xFFFF;
                            if (state->state == 3 && state->shots_left < 1000) {
                                state->prev_state = 6;
                                actor_droideka_set_state((DroidekaStateCtx *)state, 4);
                            }
                            state->shield_cooldown = 5.0f;
                        } else {
#ifdef PC_PORT
                            /* PC_PORT: N64 MIPS GCC 2.95.1 evaluates hob_inst_find_node_by_name(..., &node_idx) before reading node_idx as arg 3; x86-64 GCC evaluates arg 3 first (passing uninitialized 0/NULL as HobPivotSpec *, crashing at NULL+0x44). Sequence the call and guard NULL on host. */
                            void *spine_node = hob_inst_find_node_by_name(F5_PTR_GET(actor_obj->model_inst, ModelInst), "spineRfl", (s32 *)&node_idx);
                            if (spine_node != NULL && node_idx != 0) {
                                hob_node_compute_world_pos(&shield_pos, spine_node, node_idx);
                            }
#else
                            hob_node_compute_world_pos(&shield_pos, hob_inst_find_node_by_name(F5_PTR_GET(actor_obj->model_inst, ModelInst), "spineRfl", &node_idx), node_idx);
#endif
                            dsphere_set_pos(state->shield_actor_id, &shield_pos);
                            return 1;
                        }
                    } else {
                        return 1;
                    }
                } else {
                    actor_destroy(actor_obj->actor_id);
                    return 1;
                }
            } else {
                return 1;
            }
            break;
        }

        case ACTOR_MSG_DRAW:
            if (hob_inst_submit_visible(event_data, F5_PTR_GET(state->model_inst, ModelInst), 0, state->bound_radius, 3) != 0 && state->state != 9) {
                ObjVel8 *pose;
                f32 spd;
                if ((state->anim_flags & 1) && state->anim_clip == 2) {
                    state->anim_fps = state->roll_speed_scale * 24.0f;
                }
                if (state->anim_clip != 5 || state->suppress_fire_anim == 0) {
                    anim_player_apply(&state->anim_flags, F5_PTR_GET(state->model_inst, ModelInst));
                }
                pose = F5_PTR_GET(actor_obj->pose, ObjVel8);
                spd = sqrtf(pose->vel.x * pose->vel.x + pose->vel.y * pose->vel.y + pose->vel.z * pose->vel.z) / 3.5f;
                state->roll_speed_scale = spd;
                if (spd > 4.0f) {
                    state->roll_speed_scale = 4.0f;
                }
                state->visible = 1;
                if (state->shadow != 0) {
                    shadow_slot_submit(event_data, F5_PTR_GET(actor_obj->pose, ObjVel8), state->shadow, F5_PTR_GET(actor_obj->model_inst, ModelInst)->sector_id);
                }
            } else {
                state->visible = 0;
            }
            if (g_droideka_idle_frame != g_frame_count) {
                g_droideka_idle_frame = g_frame_count;
                g_droideka_idle_prev_cnt = g_droideka_idle_cur_cnt;
                g_droideka_idle_cur_cnt = 0;
            }
            break;

        case ACTOR_MSG_DAMAGE:
            if (state->state != 8 && state->state != 9) {
                if (dsphere_is_active(state->shield_actor_id) != 0) {
                    actor_send_msg(state->shield_actor_id, msg_id, event_data);
                } else {
                    HitArgs *hit = (HitArgs *)event_data;
                    weapon_hit_fx_spawn(hit, 0);
                    if (ai_apply_damage(F5_PTR_GET(state->ai_ctx, ObjPhys), hit) != 0) {
                        ObjPhys *phys;
                        actor_droideka_alert_nearby((DroidekaAlertState *)state, F5_PTR_GET(hit->attacker_id, void));
                        phys = F5_PTR_GET(state->ai_ctx, ObjPhys);
                        phys->dir.x = -hit->knock.x;
                        phys->dir.y = 0.0f;
                        phys->dir.z = -hit->knock.z;
                        vec3_normalize(&phys->dir);
                        F5_PTR_GET(state->ai_ctx, ObjPhys)->vel = hit->knock;
                        actor_droideka_set_state((DroidekaStateCtx *)state, 8);
                        while (actor_obj->list_count >= 3) {
                            actor_list_remove(actor_obj->list_ids[actor_obj->list_count - 1], actor_obj);
                        }
                        actor_list_add(g_entity_type_lists.list_prop, actor_obj);
                    } else if (state->script_controlled == 0) {
                        actor_droideka_alert_nearby((DroidekaAlertState *)state, F5_PTR_GET(hit->attacker_id, void));
                        actor_droideka_set_state((DroidekaStateCtx *)state, 3);
                    }
                }
            }
            break;

        case ACTOR_MSG_SCRIPT_CMD:
            if (state->state != 8 && state->state != 9) {
                Msg7Args *msg = (Msg7Args *)event_data;
                if (msg->cmd_type == 0) {
                    switch (msg->cmd_mode) {
                        case SCRIPT_PATROL_IDLE:
                            actor_droideka_set_state((DroidekaStateCtx *)state, 2);
                            break;
                        case SCRIPT_PATROL_MARCH:
                            actor_droideka_set_state((DroidekaStateCtx *)state, 6);
                            break;
                        case SCRIPT_PATROL_COMBAT:
                            actor_droideka_set_state((DroidekaStateCtx *)state, 3);
                            break;
                    }
                } else if (msg->cmd_type == 2) {
                    Msg7Sub *sub = F5_PTR_GET(msg->cmd_data, Msg7Sub);
                    if (sub->cmd_type == SCRIPT_ACT_ACTOR_SHOT_LIMIT) {
                        state->shots_left = sub->shot_limit;
                        state->script_controlled = 1;
                        actor_droideka_set_state((DroidekaStateCtx *)state, 3);
                    }
                }
            }
            break;

        case ACTOR_MSG_ALERT:
            if (state->state != 8 && state->state != 9) {
                actor_droideka_set_state((DroidekaStateCtx *)state, 3);
                state->fire_timer = (f32)fx_rand_int() * 0.5f * FX_INV_32768;
            }
            break;
    }
    return 1;
}

static __inline__ void scale_vec3(DroidekaStateVec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ f32 get_bounds_rad(void *x, DroidekaStateVec3f *out) {
    DroidekaBounds *b = hob_inst_get_bounds(x);
    *out = b->v;
    return b->rad;
}

static __inline__ void call_be924_split(DroidekaStateVec3f *v, s32 flag) {
    fx_rand_unit_vec(v);
    if (flag) {
        fx_rand_unit_vec(v);
    }
}

void actor_droideka_set_state(DroidekaStateCtx *state_obj, u8 new_state) {

    DroidekaStateVec3f bounds_center;
    DroidekaStateVec3f shock_dir;
    DroidekaStatePose *pose = &F5_PTR_GET(state_obj->ai_ctx, DroidekaStateAiCtx)->pose;
    f32 rad;

    if (new_state != state_obj->state) {
        switch (new_state) {
        case DROIDEKA_STATE_IDLE:
            state_obj->prev_state = state_obj->state;
            state_obj->state = 2;
            state_obj->uA4.s.idle_timer = (f32)fx_rand_int() * 5.0f * (1.0f / 32768.0f) + 4.0f;
            state_obj->uA4.s.idle_playing = 0;
            ai_movement_set_mode(F5_PTR_GET(state_obj->ai_ctx, DroidekaStateAiCtx), 0);
            if (state_obj->prev_state == 6) {
                anim_player_play_clip(state_obj->anim_player, 3, 0, 24.0f, 0.0f, 0.0f);
                sound_play_3d_weapon_sfx(pose, 0x23);
                state_obj->uA4.s.idle_timer += 2.0f;
            } else {
                anim_player_play_clip(state_obj->anim_player, 0, 0, 0.0f, 0.0f, 0.0f);
            }
            state_obj->rolling_sfx = 0;
            break;
        case DROIDEKA_STATE_ROLL:
            if (state_obj->state == 4 || state_obj->state == 5) {
                state_obj->state = 6;
                ai_movement_set_mode(F5_PTR_GET(state_obj->ai_ctx, DroidekaStateAiCtx), 1);
                anim_player_play_clip(state_obj->anim_player, 2, 1, 24.0f, 0.0f, 0.0f);
                state_obj->rolling_sfx = 1;
            } else {
                state_obj->next_state = 6;
                state_obj->prev_state = state_obj->state;
                state_obj->state = 5;
                anim_player_play_clip(state_obj->anim_player, 1, 0, 35.0f, 0.0f, 0.0f);
            }
            break;
        case DROIDEKA_STATE_COMBAT:
            if (state_obj->state != 3 && state_obj->state != 4) {
                state_obj->prev_state = state_obj->state;
                state_obj->state = 3;
                ai_acquire_target(F5_PTR_GET(state_obj->ai_ctx, DroidekaStateAiCtx), 5, 0, 20.0f);
                state_obj->uA4.vec = pose->fwd;
                rad = ai_get_dist_to_target(F5_PTR_GET(state_obj->ai_ctx, DroidekaStateAiCtx), pose) + 10.0f;
                state_obj->turn_angle = rad;
                state_obj->turn_delta = 0.0f;
                state_obj->turn_t = 1.0f;
                ai_movement_set_mode(F5_PTR_GET(state_obj->ai_ctx, DroidekaStateAiCtx), 0);
                if (state_obj->prev_state == 5 || state_obj->prev_state == 6) {
                    state_obj->turn_rate = 48.0f / (f32)anim_player_get_clip_len(state_obj->anim_player, 3);
                    anim_player_play_clip(state_obj->anim_player, 3, 0, 48.0f, 0.0f, 0.0f);
                    sound_play_3d_weapon_sfx(pose, 0x23);
                    state_obj->unfolding = 1;
                } else {
                    state_obj->turn_rate = 24.0f / (f32)anim_player_get_clip_len(state_obj->anim_player, 4);
                    anim_player_play_clip(state_obj->anim_player, 4, 0, 24.0f, 0.0f, 0.0f);
                    state_obj->unfolding = 0;
                }
                state_obj->fire_timer = (f32)fx_rand_int() * (1.0f / 32768.0f);
                state_obj->aim_spread = 0.75f;
                state_obj->barrel_idx = 0;
                state_obj->rolling_sfx = 0;
            }
            break;
        case DROIDEKA_STATE_RETURN:
            state_obj->state = 4;
            state_obj->next_state = state_obj->prev_state;
            state_obj->turn_t = 1.0f;
            if (state_obj->prev_state == 6) {
                state_obj->turn_rate = 35.0f / (f32)anim_player_get_clip_len(state_obj->anim_player, 1);
                anim_player_play_clip(state_obj->anim_player, 1, 0, 35.0f, 0.0f, 0.0f);
            } else {
                state_obj->turn_rate = 24.0f / (f32)anim_player_get_clip_len(state_obj->anim_player, 6);
                anim_player_play_clip(state_obj->anim_player, 6, 0, 24.0f, 0.0f, 0.0f);
            }
            if (state_obj->shield_up == 1) {
                dsphere_deactivate(state_obj->shield_actor_id);
                state_obj->shield_up = 0;
            }
            break;
        case DROIDEKA_STATE_DYING: {
            DroidekaStateActor *obj;

            state_obj->state = 8;
            scale_vec3(&pose->vel, 0.1f);
            pose->vel.y = -10.0f;
            rad = get_bounds_rad(F5_PTR_GET(state_obj->model_inst, void), &bounds_center);
            obj = actor_get_entry(F5_PTR_GET(state_obj->ai_ctx, DroidekaStateAiCtx)->actor_id);
            call_be924_split(&shock_dir, 0);
            shockwave_spawn(0x8003, &bounds_center, &shock_dir, 0, (f32)(rad * 1.2), (f32)(rad * 2.0), 1.0f, 0.8f);
            explosion_cluster_spawn(&bounds_center, rad * 0.4f, 6, 0xA, rad * 0.04f, rad * 0.06f);
            spark_burst_spawn(&bounds_center, 2.0f, rad * 14.0f, 1.0f, 2.0f, 0, F5_PTR_GET(obj->model_inst, DroidekaStateModel)->sector_id, -1.0f);
            sound_play_3d_weapon_sfx(&bounds_center, 0x20);
            F5_PTR_GET(state_obj->ai_ctx, DroidekaStateAiCtx)->flags &= ~8;
            state_obj->rolling_sfx = 0;
            break;
        }
        case DROIDEKA_STATE_DEAD:
            state_obj->state = 9;
            break;
        default:
            state_obj->state = 0;
            break;
        }
    }
}

s32 actor_droideka_update_state(DroidekaUpdState *state_obj, f32 *event_data) {

    Mat3f mtx;
    Pose hp_pose;
    Vec3f proj_dims;
    Vec3f to_target;
    s32 hp_idx;
    Vec3f *pos = &F5_PTR_GET(state_obj->ai_ctx, DroidekaUpdAiCtx)->pos;

    switch (state_obj->state) {
        case DROIDEKA_STATE_IDLE:
            if (state_obj->phase_data.idle.playing != 0) {
                if (!(state_obj->anim_flags & DROIDEKA_ANIM_FLAG_DONE)) {
                    if (state_obj->visible != 0) {
                        g_droideka_idle_cur_cnt++;
                    }
                } else {
                    state_obj->phase_data.idle.playing = 0;
                    state_obj->phase_data.idle.timer = (f32)fx_rand_int() * 3.0f * FX_INV_32768 + 5.0f;
                    anim_player_play_clip(&state_obj->anim_flags, 0, 0, 0.0f, 0.0f, 0.0f);
                    return 1;
                }
            } else {
                state_obj->phase_data.idle.timer -= *event_data;
                if (state_obj->phase_data.idle.timer <= 0.0f) {
                    if (g_droideka_idle_prev_cnt != 0) {
                        state_obj->phase_data.idle.timer = (f32)fx_rand_int() * 5.0f * FX_INV_32768 + 2.0f;
                    } else {
                        anim_player_play_clip(&state_obj->anim_flags, 0, 0, 24.0f, 0.0f, 0.0f);
                        state_obj->phase_data.idle.playing = 1;
                    }
                }
            }
            break;

        case DROIDEKA_STATE_COMBAT:
            if ((state_obj->unfolding != 0) && (state_obj->anim_flags & DROIDEKA_ANIM_FLAG_DONE)) {
                state_obj->unfolding = 0;
            }
            if ((state_obj->shield_up == 0) && (state_obj->unfolding == 0)) {
                dsphere_activate(state_obj->shield_actor_id);
                state_obj->shield_up = 1;
                sound_play_3d_weapon_sfx(pos, 0x22);
            }
            if (ai_has_valid_target(F5_PTR_GET(state_obj->ai_ctx, DroidekaUpdAiCtx)) == 0) {
                ai_acquire_target(F5_PTR_GET(state_obj->ai_ctx, DroidekaUpdAiCtx), 5, 0, *event_data);
                return 1;
            }
            if (state_obj->turn_t > 0.0f) {
                state_obj->turn_t -= state_obj->turn_rate * *event_data;
                if (state_obj->turn_t <= 0.0f) {
                    if (state_obj->turn_delta != 0.0f) {
                        state_obj->turn_angle += state_obj->turn_delta;
                        state_obj->turn_delta = 0.0f;
                    }
                    if (state_obj->anim_clip != 4) {
                        anim_player_play_clip(&state_obj->anim_flags, 4, 0, 24.0f, 0.0f, 0.5f);
                    }
                    state_obj->turn_t = 0.0f;
                }
                if (state_obj->turn_delta == 0.0f) {
                    rot_matrix_angle_fill_b(&mtx, state_obj->turn_angle - state_obj->turn_angle * state_obj->turn_t);
                } else {
                    rot_matrix_angle_fill_b(&mtx, state_obj->turn_angle + (state_obj->turn_delta - state_obj->turn_delta * state_obj->turn_t));
                }
                math_scalar_util_4(&mtx, &state_obj->phase_data.base_fwd, F5_PTR_GET(state_obj->ai_ctx, DroidekaUpdAiCtx)->fwd);
                return 1;
            }
            if (state_obj->fire_timer < 0.0f) {
                if (state_obj->anim_flags & DROIDEKA_ANIM_FLAG_EVENT) {
                    hp_idx = state_obj->barrel_hps[k_droideka_barrel_order[state_obj->barrel_idx]];
                    hob_inst_get_hardpoint_indexed(F5_PTR_GET(state_obj->model_inst, void), 0, 0, &hp_idx, &hp_pose, 0, 0);
                    ai_aim_weapon_at_target(F5_PTR_GET(state_obj->ai_ctx, DroidekaUpdAiCtx), &hp_pose, -15.0f, state_obj->aim_spread, 0.0f);
                    proj_dims.y = 0.15f;
                    proj_dims.x = 0.15f;
                    proj_dims.z = 15.0f;
                    dsphere_flash_hit(state_obj->shield_actor_id, 2.0f);
                    weapon_fire_projectile((F5_PTR_GET(state_obj->ai_ctx, DroidekaUpdAiCtx)->flags & 0x20) ? 3 : 2, F5_PTR_GET(state_obj->ai_ctx, DroidekaUpdAiCtx)->actor_id, &hp_pose, &proj_dims, 0, 80.0f, 1.0f);
                    state_obj->shots_left--;
                    sound_play_3d_weapon_sfx(&hp_pose, 0x21);
                    state_obj->barrel_idx++;
                    if (state_obj->barrel_idx >= 4) {
                        state_obj->anim_flags &= ~2;
                        state_obj->fire_timer = (f32)fx_rand_int() * FX_INV_32768 + 1.5f;
                        if (state_obj->shots_left <= 0) {
                            state_obj->script_controlled = 1;
                            goto label_state4;
                        }
                    }
                    state_obj->aim_spread -= 0.25f;
                    if (state_obj->aim_spread < 0.1f) {
                        state_obj->aim_spread = 0.1f;
                    }
                }
            } else if (g_inactivity_timer > 1.0f) {
                state_obj->fire_timer -= *event_data;
                if (state_obj->fire_timer <= 0.0f) {
                    hp_idx = state_obj->barrel_hps[0];
                    hob_inst_get_hardpoint_indexed(F5_PTR_GET(state_obj->model_inst, void), 0, 0, &hp_idx, &hp_pose, 0, 0);
                    hp_idx = ai_aim_weapon_at_target(F5_PTR_GET(state_obj->ai_ctx, DroidekaUpdAiCtx), &hp_pose, 15.0f, state_obj->aim_spread, 0.0f);
                    switch (hp_idx) {
                        case AI_AIM_LOST_TARGET:
label_state4:
                            actor_droideka_set_state((DroidekaStateCtx *)state_obj, 4);
                            return 1;
                        case AI_AIM_READY_FIRE: {
                            Vec3f *target = ai_get_target_pose(F5_PTR_GET(state_obj->ai_ctx, DroidekaUpdAiCtx), 0);
                            if (target != NULL) {
                                f32 dist;
                                to_target.x = target->x - pos->x;
                                to_target.y = target->y - pos->y;
                                to_target.z = target->z - pos->z;
                                dist = vec3_length(&to_target);
                                if (dist > 50.0f) {
                                    state_obj->fire_timer = 2.0f;
                                    break;
                                }
                                if (dist < 15.0f) {
                                    state_obj->suppress_fire_anim = 0;
                                } else {
                                    state_obj->suppress_fire_anim = 1;
                                }
                            } else {
                                state_obj->suppress_fire_anim = 0;
                            }
                            anim_player_play_clip(&state_obj->anim_flags, 5, 1, 24.0f, 0.0f, 0.0f);
                            state_obj->barrel_idx = 0;
                            break;
                        }
                        case AI_AIM_NEED_TURN:
                            state_obj->turn_delta = ai_get_dist_to_target(F5_PTR_GET(state_obj->ai_ctx, DroidekaUpdAiCtx), &hp_pose);
                            state_obj->turn_t = 1.0f;
                            state_obj->fire_timer = 0.0f;
                            state_obj->turn_rate = 2.0f;
                            break;
                        default:
                            state_obj->fire_timer = (f32)fx_rand_int() * FX_INV_32768 + 1.0f;
                            break;
                    }
                }
            }
            break;

        case DROIDEKA_STATE_RETURN:
            state_obj->turn_t -= state_obj->turn_rate * *event_data;
            if (state_obj->turn_t <= 0.0f) {
                state_obj->turn_t = 0.0f;
            }
            rot_matrix_angle_fill_b(&mtx, state_obj->turn_angle * state_obj->turn_t);
            math_scalar_util_4(&mtx, &state_obj->phase_data.base_fwd, F5_PTR_GET(state_obj->ai_ctx, DroidekaUpdAiCtx)->fwd);
            if (!(state_obj->turn_t <= 0.0f)) {
                return 1;
            }
            /* fallthrough */
        case DROIDEKA_STATE_FOLD:
            if (state_obj->anim_flags & DROIDEKA_ANIM_FLAG_DONE) {
                actor_droideka_set_state((DroidekaStateCtx *)state_obj, state_obj->next_state);
                return 1;
            }
            break;

        case DROIDEKA_STATE_DYING:
            return 0;

        case DROIDEKA_STATE_ROLL:
        case DROIDEKA_STATE_HOLD:
            break;
    }
    return 1;
}

void actor_droideka_alert_nearby(DroidekaAlertState *state_obj, s32 radius) {

    s32 arr[16];
    s32 msg[16];
    s32 count;

    count = spatial_find_nearby_same_class(arr, 0x10, actor_get_entry(F5_PTR_GET(state_obj->ai_ctx, DroidekaAlertAiCtx)->actor_id), 10.0f, g_entity_list_units);
    if (count > 0) {
        msg[0] = radius;
        for (count--; count >= 0; count--) {
            s32 obj = arr[count];
            msg[1] = count;
            actor_send_msg(obj, ACTOR_MSG_ALERT, msg);
        }
    }
}

void actor_droideka_update_sfx(DroidekaSfxState *sfx_state, DroidekaSfxPose *pose, DroidekaSfxEvent *event_data) {
    DroidekaSfxVec3f *listener_pos;
    DroidekaSfxVec3f *actor_pos;
    f32 dist_sq;
    f32 delta;
    f32 rad_sq;
    DroidekaSfxEntry *sfx_entry = (DroidekaSfxEntry *)&k_sfx_droideka_roll;

    if (sfx_state->rolling_sfx == 0) {
        if (sfx_state->sfx_active != 0) {
            sndRemoveEmitter(sfx_state->sfx_emitter);
            sfx_state->sfx_active = 0;
        }
    } else {
        listener_pos = F5_PTR_GET(event_data->listener_pos, DroidekaSfxVec3f);
        actor_pos = &pose->pos;
        dist_sq = actor_pos->x - listener_pos->x;
        dist_sq *= dist_sq;
        delta = actor_pos->y - listener_pos->y;
        dist_sq += delta * delta;
        delta = actor_pos->z - listener_pos->z;
        dist_sq += delta * delta;
        rad_sq = sfx_entry->max_dist * sfx_entry->max_dist;
        if (sfx_state->sfx_active != 0) {
            if (dist_sq > rad_sq + 50.0f) {
                sfx_state->sfx_active = 0;
                sndRemoveEmitter(sfx_state->sfx_emitter);
                return;
            }
            sound_emitter_update_actor(sfx_state->sfx_emitter, pose, &pose->vel, 5);
            return;
        }
        if (dist_sq < rad_sq) {
            sfx_state->sfx_active = 1;
            sound_emitter_start_actor(sfx_state->sfx_emitter, pose, &pose->vel, 5);
        }
    }
}
