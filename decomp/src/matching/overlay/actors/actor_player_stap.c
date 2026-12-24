/* Merged Pure-C TU: overlay/actors/actor_player_stap (6 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "n64_pad.h"
#include "f5_fpu_intrinsics.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"

typedef struct {
    u8 pad0[0x24];
    Vec3f vel;
} StapDustVel;
typedef struct {
    u8 pad0[0x8];
    F5_PTR_CELL(StapDustVel) xform;
    u8 padC[0x8];
    s32 actor_id;
} StapDustActor;
typedef struct {
    u8 pad0[0x30];
    F5_PTR_CELL(void) model_inst;
    u8 pad34[0x450];
    f32 dust_timers[3];
} StapDustState;
typedef struct {
    u8 pad0[0x70];
    f32 min_speed;
} StapPlayerObj;
typedef struct {
    Vec3f pos;
    Vec3f vel1;
    u8 pad18[0xC];
    Vec3f vel2;
    u8 pad30[0x10];
} StapDustSample;
typedef struct {
    u8 pad0[0x24];
    u8 vel[0xC];
    F5_PTR_CELL(void) model_inst;
    u8 pad34[0x54];
    u8 sfx_emitter[0x88];
    u8 sfx_active;
    u8 pad111[0x27];
    s32 pad_idx;
    u8 pad13C[0x204];
    f32 model_scale;
    u8 pad344[0x140];
    u8 dust_timers[0x18];
} StapCraftState;
typedef struct {
    u32 header;
    u8 mtx34[0x30];
} StapMtxBuf;
typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(StapMtxBuf) mtx_buf;
} StapModelNode;
typedef struct {
    u32 actor_flags;
    F5_PTR_CELL(StapCraftState) state;
    u32 xform;
    F5_PTR_CELL(StapModelNode) model_node;
} StapActor;
typedef struct {
    f32 dt;
    u8 pad4[0x68];
    F5_PTR_CELL(StapCraftState) craft_state;
} StapEventArg;
typedef struct {
    u16 buttons;
    s8 stickX;
    s8 stickY;
    u8 connected;
    u8 pad5;
} StapPadSlot;
typedef struct {
    u32 fire_mask;
    u32 secondary_mask;
    u32 roll_axis;
    u32 roll_neg_mask;
    u32 roll_pos_mask;
    f32 roll_btn_scale;
    u8 pad18[0x58];
    f32 deadzone_x;
    f32 deadzone_y;
    u8 pad78[0x8];
    f32 sens_x;
    f32 sens_y;
} StapCtrlCfg;
typedef struct {
    u8 pad0[0x2C];
    StapCtrlCfg cfgs[4];
} StapCraftMgr;

extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern F5_PTR_CELL(StapPlayerObj) g_player_ship;
extern StapCraftMgr g_player_craft_mgr;
extern f32 g_stap_lean_anim_frame[];
extern StapPadSlot g_pad_slots[];
extern u8 g_game_paused;

extern s32 hob_inst_get_hardpoint(void *, char *, s32, StapDustSample *, void *, s32);
extern f32 fx_rand_float(void);
extern s32 craft_dust_trail_spawn(s32, StapDustSample *, f32, f32, f32, f32, f32, s32, f32, f32);
extern f32 ground_follow_height(StapDustActor *, StapDustSample *, s32);
extern void player_craft_setup_model_and_sfx(StapCraftMgr *, s32, StapActor *);
extern void mem_zero_dcache(void *, s32);
extern void player_craft_cleanup_resources(StapCraftMgr *, StapCraftState *);
extern void player_craft_update(StapCraftMgr *, s32, f32);
extern void sound_emitter_update_actor(void *, StapCraftState *, void *, s32);
extern void sound_emitter_update_speed_pitch(void *, s32);
extern f32 stap_ctrl_get_deadzone_x(StapCtrlCfg *);
extern f32 stap_ctrl_get_deadzone_y(StapCtrlCfg *);
extern f32 stap_ctrl_get_sens_x(StapCtrlCfg *);
extern f32 stap_ctrl_get_sens_y(StapCtrlCfg *);
extern f32 anim_get_end_frame(void *);
extern void anim_apply_pose_blend(void *, f32, f32, f32, s32);
extern void pose_to_mtx34_scaled(void *, u32, f32);
extern s32 camera_should_draw_player_craft(s32);
extern void player_craft_render(StapCraftMgr *, s32, StapEventArg *);
extern void player_craft_apply_damage(StapCraftMgr *, s32, StapEventArg *);
extern void craft_damage_fx_spawn(StapEventArg *);

void actor_player_stap_update_dust(StapDustActor *actor_obj, StapDustState *state_obj, f32 delta_time) {
    StapDustSample dust_sample;
    f32 thresh;
    f32 rate;
    s32 i;
    f32 dy;
    StapDustVel *xform_vel;

    if (g_is_indoor_sector_level == 0 && g_has_heightmap_terrain == 0) {
        return;
    }
    xform_vel = F5_PTR_GET(actor_obj->xform, StapDustVel);
    dy = sqrtf(xform_vel->vel.x * xform_vel->vel.x + xform_vel->vel.z * xform_vel->vel.z);
    if (dy < F5_PTR_GET(g_player_ship, StapPlayerObj)->min_speed + 2.0f) {
        return;
    }
    thresh = (g_has_heightmap_terrain != 0) ? 0.53f : 0.1f;
    rate = (g_has_heightmap_terrain != 0) ? 0.03f : 0.02f;
    for (i = 0; i < 3; i++) {
#ifdef F5_HOST_PORT
        /* F5_HOST_PORT: loop below mutates str[4] in-place; N64 RDRAM allows writes to .rodata string literals, whereas Linux/Windows map .rodata read-only (SIGSEGV). */
        char str[] = "air_X";
#else
        char *str = "air_X";
#endif
        str[4] = 'a' + i;
        hob_inst_get_hardpoint(F5_PTR_GET(state_obj->model_inst, void), str, 0, &dust_sample, 0, 0);
        dust_sample.vel2 = F5_PTR_GET(actor_obj->xform, StapDustVel)->vel;
        dust_sample.vel1 = F5_PTR_GET(actor_obj->xform, StapDustVel)->vel;
        dy = ground_follow_height(actor_obj, &dust_sample, 0) - dust_sample.pos.y;
        dust_sample.pos.y += dy * 0.5f;
        state_obj->dust_timers[i] -= delta_time;
        if (state_obj->dust_timers[i] <= 0.0f) {
            state_obj->dust_timers[i] = 0.0f;
        }
        if (dy < thresh) {
            craft_dust_trail_spawn(actor_obj->actor_id, &dust_sample, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0, rate, 1.0f);
            state_obj->dust_timers[i] = fx_rand_float() * (2.0f / 15.0f);
        }
    }
}

static __inline__ f32 read_axis(s32 idx) {
    StapPadSlot *ctrl = &g_pad_slots[idx];
    StapCtrlCfg *cfg = &g_player_craft_mgr.cfgs[idx];
    f32 acc;

    if (g_game_paused != 0 || ctrl->connected != 1) {
        return 0.0f;
    }
    acc = 0.0f;
    if (cfg->roll_neg_mask != 0 && (ctrl->buttons & cfg->roll_neg_mask)) {
        acc -= cfg->roll_btn_scale;
    }
    if (cfg->roll_pos_mask != 0 && (ctrl->buttons & cfg->roll_pos_mask)) {
        acc += cfg->roll_btn_scale;
    }
    if (cfg->roll_axis != 0) {
        if (cfg->roll_axis == F5_PAD_AXIS_X) {
            s8 raw = ctrl->stickX;
            f32 dead = stap_ctrl_get_deadzone_x(cfg) * 128.0f;
            f32 v = (f32)raw;
            f32 axis;
            if (fabsf(v) <= dead) {
                axis = 0.0f;
            } else if (v < 0.0f) {
                v = (v + dead) / ((127.0f - dead) * 0.6f);
                axis = (v < -1.0f) ? -1.0f : v;
            } else {
                v = (v - dead) / ((127.0f - dead) * 0.6f);
                axis = (v > 1.0f) ? 1.0f : v;
            }
            if (axis != 0.0f) {
                if (fabsf(axis) < 0.55f) {
                    axis *= 0.8f;
                }
                axis *= fabsf(axis);
                acc += axis * stap_ctrl_get_sens_x(cfg);
            }
        } else if (cfg->roll_axis == F5_PAD_AXIS_Y) {
            s8 raw = ctrl->stickY;
            f32 dead = stap_ctrl_get_deadzone_y(cfg) * 128.0f;
            f32 v = (f32)raw;
            f32 axis;
            if (fabsf(v) <= dead) {
                axis = 0.0f;
            } else if (v < 0.0f) {
                v = (v + dead) / ((127.0f - dead) * 0.6f);
                axis = (v < -1.0f) ? -1.0f : v;
            } else {
                v = (v - dead) / ((127.0f - dead) * 0.6f);
                axis = (v > 1.0f) ? 1.0f : v;
            }
            if (axis != 0.0f) {
                if (fabsf(axis) < 0.55f) {
                    axis *= 0.8f;
                }
                axis *= fabsf(axis);
                acc += axis * stap_ctrl_get_sens_y(cfg);
            }
        }
    }
    return acc;
}

s32 actor_player_stap_handler(StapActor *actor_obj, u16 msg_id, StapEventArg *event_data) {
    StapCraftState *ship = F5_PTR_GET(actor_obj->state, StapCraftState);

    switch (msg_id) {
        case ACTOR_MSG_INIT:
            player_craft_setup_model_and_sfx(&g_player_craft_mgr, F5_PTR_GET(event_data->craft_state, StapCraftState)->pad_idx, actor_obj);
            ship = F5_PTR_GET(actor_obj->state, StapCraftState);
            g_stap_lean_anim_frame[F5_PTR_GET(event_data->craft_state, StapCraftState)->pad_idx] = 15.0f;
            mem_zero_dcache(ship->dust_timers, 0x18);
            break;
        case ACTOR_MSG_FREE:
            player_craft_cleanup_resources(&g_player_craft_mgr, ship);
            break;
        case ACTOR_MSG_UPDATE:
        {
            f32 cur, dt4, step, diff;

            player_craft_update(&g_player_craft_mgr, 0, event_data->dt);
            if (ship->sfx_active != 0) {
                sound_emitter_update_actor(ship->sfx_emitter, ship, ship->vel, 1);
                sound_emitter_update_speed_pitch(ship->sfx_emitter, 1);
            }

            cur = -read_axis(ship->pad_idx) * 14.0f + 15.0f;
            dt4 = event_data->dt * 4.0f;
            diff = cur - g_stap_lean_anim_frame[ship->pad_idx];
            step = (dt4 < 1.0f) ? dt4 : 1.0f;
            if (fabsf(diff) > 120.0f) {
                if (diff > 0.0f) {
                    diff = 120.0f;
                } else {
                    diff = -120.0f;
                }
            }
            diff *= step;
            cur = g_stap_lean_anim_frame[ship->pad_idx] + diff;
            if (cur < 1.0f) {
                cur = 1.0f;
            }
            if (cur >= anim_get_end_frame(F5_PTR_GET(ship->model_inst, void))) {
                cur = anim_get_end_frame(F5_PTR_GET(ship->model_inst, void)) - 0.5f;
            }
            anim_apply_pose_blend(F5_PTR_GET(ship->model_inst, void), cur, 0.0f, 0.0f, 1);
            g_stap_lean_anim_frame[ship->pad_idx] = cur;
            pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor_obj->model_node, StapModelNode)->mtx_buf, StapMtxBuf)->mtx34, actor_obj->xform, ship->model_scale);
            if (camera_should_draw_player_craft(0) != 0) {
                actor_player_stap_update_dust(actor_obj, ship, event_data->dt);
            }
            break;
        }
        case ACTOR_MSG_DRAW:
            player_craft_render(&g_player_craft_mgr, ship->pad_idx, event_data);
            break;
        case ACTOR_MSG_DAMAGE:
            player_craft_apply_damage(&g_player_craft_mgr, ship->pad_idx, event_data);
            craft_damage_fx_spawn(event_data);
            break;
    }
    return 1;
}

f32 stap_ctrl_get_deadzone_x(StapCtrlCfg *ctrl_cfg) {
    return ctrl_cfg->deadzone_x;
}

f32 stap_ctrl_get_deadzone_y(StapCtrlCfg *ctrl_cfg) {
    return ctrl_cfg->deadzone_y;
}

f32 stap_ctrl_get_sens_x(StapCtrlCfg *ctrl_cfg) {
    return ctrl_cfg->sens_x;
}

f32 stap_ctrl_get_sens_y(StapCtrlCfg *ctrl_cfg) {
    return ctrl_cfg->sens_y;
}
