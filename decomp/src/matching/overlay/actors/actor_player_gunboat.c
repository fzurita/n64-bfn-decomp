/* Merged Pure-C TU: overlay/actors/actor_player_gunboat (2 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "player_craft_state.h"
#include "f5_fpu_intrinsics.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"

typedef struct {
    u8 r, g, b, a;
} Color4;
typedef struct {
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    Vec3f vel;
} GunboatPose;
typedef struct {
    F5_PTR_CELL(GunboatPose) pose;
    s32 actor_id;
    Color4 color;
    f32 size_min;
    f32 speed_max;
    f32 alpha_scale;
    f32 life_min;
    f32 life_max;
    s32 particle_cnt;
    f32 spread_x;
    f32 spread_y;
    f32 spread_z;
    f32 gravity;
} GunboatSprayParams;
typedef struct {
    u8 pad0[0xE];
    u16 sector_id;
} GunboatModelInst;
typedef struct {
    u8 pad0[0x30];
    F5_PTR_CELL(void) model_inst;
    u8 pad34[0x448];
    f32 wake_timer;
    f32 smoothed_spd;
    f32 spray_timer;
    f32 splash_timer;
} GunboatWakeState;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(GunboatPose) xform;
    F5_PTR_CELL(GunboatModelInst) model_node;
    s32 actor_type;
    s32 actor_id;
} GunboatWakeActor;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(BFNPlayerCraftState) state;
    u32 xform;
    F5_PTR_CELL(BFNModelNode) model_node;
} GunboatActor;

extern s32 g_player_craft_mgr;

extern void hob_inst_get_hardpoint(void *, char *, s32, GunboatPose *, void *, s32);
extern f32 fx_rand_float(void);
extern void craft_wake_spawn(s32, GunboatPose *, f32, f32, f32, f32, f32, s32, f32);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern void wake_ripple_spawn_random(GunboatSprayParams *, u32);
extern void debris_smoke_spawn(GunboatPose *, f32, Color4 *, f32, f32, s32, Vec3f *);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern s32 camera_should_draw_player_craft();
extern s32 sound_emitter_update_speed_vol(void *, s32, s32, s32, void *, f32);
extern s32 sound_emitter_update_actor();
extern s32 sound_emitter_update_speed_pitch();
extern void player_craft_update(s32 *, s32, f32);
extern s32 player_craft_apply_damage();
extern s32 player_craft_setup_model_and_sfx();
extern s32 player_craft_render();
extern s32 player_craft_cleanup_resources();
extern s32 craft_damage_fx_spawn();

void actor_player_gunboat_update_wake(GunboatWakeActor *actor_obj, GunboatWakeState *state_obj, f32 delta_time) {
    Color4 smoke_color = { 0xC8, 0xC8, 0xC8, 0xF2 };
    Color4 spray_color = { 0xDC, 0xDC, 0xDC, 0x60 };
    GunboatPose hp_pose;
    Vec3f cross;
    GunboatSprayParams spray_cfg;
    Vec3f splash_vel;
#ifdef F5_HOST_PORT
    /* F5_HOST_PORT: loops below mutate wk[2] in-place; N64 RDRAM allows writes to .rodata string literals, whereas Linux/Windows map .rodata read-only (SIGSEGV). */
    char wk[] = "wkX";
#else
    char *wk = "wkX";
#endif
    GunboatPose *pose = F5_PTR_GET(actor_obj->xform, GunboatPose);
    f32 vx = pose->vel.x;
    f32 vz = pose->vel.z;
    f32 spd;
    f32 wake_spd;

    state_obj->wake_timer -= delta_time;
    spd = sqrtf(vx * vx + vz * vz) / 50.0f;
    wake_spd = spd;

    if (state_obj->wake_timer <= 0.0f) {
        f32 prev = state_obj->smoothed_spd;
        s32 i;
        state_obj->wake_timer = 0.05f;
        if (spd != prev) {
            f32 diff = spd - prev;
            if (fabsf(diff) > 0.1f) {
                wake_spd = prev + diff * 0.6f;
            }
            state_obj->smoothed_spd = wake_spd;
        }
        for (i = 0; i < 2; i++) {
            GunboatPose *craft_pose;
            wk[2] = '1' + i;
            hob_inst_get_hardpoint(F5_PTR_GET(state_obj->model_inst, void), wk, 0, &hp_pose, 0, 0);
            hp_pose.dir.x = -hp_pose.dir.x;
            hp_pose.dir.y = -hp_pose.dir.y;
            hp_pose.dir.z = -hp_pose.dir.z;
            hp_pose.pos.x += hp_pose.dir.x * 0.1f;
            hp_pose.pos.y += hp_pose.dir.y * 0.1f;
            hp_pose.pos.z += hp_pose.dir.z * 0.1f;
            craft_pose = F5_PTR_GET(actor_obj->xform, GunboatPose);
            hp_pose.vel = craft_pose->vel;
            craft_wake_spawn(actor_obj->actor_id, &hp_pose, -0.1f, 4.0f, 100.0f, wake_spd * (fx_rand_float() * 0.4f + 1.6f), 0.2f, 0, 1.0f);
        }
    }

    state_obj->spray_timer -= delta_time;
    if (state_obj->spray_timer <= 0.0f) {
        f32 jitter_side;
        f32 jitter_up;
        f32 jitter_fwd;
        f32 zero;
        state_obj->spray_timer = 0.04f;
        wk[2] = '3';
        hob_inst_get_hardpoint(F5_PTR_GET(state_obj->model_inst, void), wk, 0, &hp_pose, 0, 0);
        hp_pose.dir.x = -hp_pose.dir.x;
        hp_pose.dir.y = -hp_pose.dir.y;
        hp_pose.dir.z = -hp_pose.dir.z;
        vec3_cross(&cross, &hp_pose.up, &hp_pose.dir);

        jitter_side = (fx_rand_float() - 0.5f) * 2.0f;
        hp_pose.pos.x += jitter_side * cross.x;
        hp_pose.pos.y += jitter_side * cross.y;
        hp_pose.pos.z += jitter_side * cross.z;

        jitter_up = (fx_rand_float() - 0.5f) * 2.0f * 0.4f;
        hp_pose.pos.x += jitter_up * hp_pose.up.x;
        hp_pose.pos.y += jitter_up * hp_pose.up.y;
        hp_pose.pos.z += jitter_up * hp_pose.up.z;

        jitter_fwd = -(fx_rand_float() * 0.4f) + 0.6f;
        hp_pose.pos.x += jitter_fwd * hp_pose.dir.x;
        hp_pose.pos.y += jitter_fwd * hp_pose.dir.y;
        hp_pose.pos.z += jitter_fwd * hp_pose.dir.z;

        F5_PTR_SET(spray_cfg.pose, GunboatPose, &hp_pose);
        spray_cfg.actor_id = actor_obj->actor_id;
        spray_cfg.color = spray_color;
        spray_cfg.size_min = (spd * 0.8f + 0.1f) * 0.8f;
        spray_cfg.speed_max = (spd * 6.0f + 14.0f) * 0.8f;
        spray_cfg.alpha_scale = 1.0f;
        if (spd > 0.6f) {
            spray_cfg.life_min = spd * 0.02f + 0.05f;
        } else {
            spray_cfg.life_min = 0.05f;
        }
        spray_cfg.life_max = spd * 0.2f + 0.4f;
        spray_cfg.particle_cnt = (s32)((spd + 0.5f) * 0.5f + 2.0f);
        if (spray_cfg.particle_cnt >= 5) {
            spray_cfg.particle_cnt = 4;
        }
        zero = 0.0f;
        spray_cfg.spread_x = spd * 2.0f + 4.0f;
        spray_cfg.spread_z = zero;
        spray_cfg.spread_y = zero;
        spray_cfg.gravity = -5.0f - spd * 10.0f;
        wake_ripple_spawn_random(&spray_cfg, F5_PTR_GET(actor_obj->model_node, GunboatModelInst)->sector_id);
    }

    state_obj->splash_timer -= delta_time;
    if (state_obj->splash_timer <= 0.0f) {
        f32 jitter_side;
        f32 jitter_fwd;
        state_obj->splash_timer = 0.001f;
        wk[2] = '3';
        hob_inst_get_hardpoint(F5_PTR_GET(state_obj->model_inst, void), wk, 0, &hp_pose, 0, 0);
        splash_vel.x = hp_pose.dir.x * 10.0f * spd;
        splash_vel.y = hp_pose.dir.y * 10.0f * spd;
        splash_vel.z = hp_pose.dir.z * 10.0f * spd;
        hp_pose.dir.x = -hp_pose.dir.x;
        hp_pose.dir.y = -hp_pose.dir.y;
        hp_pose.dir.z = -hp_pose.dir.z;
        vec3_cross(&cross, &hp_pose.up, &hp_pose.dir);

        jitter_side = (fx_rand_float() - 0.5f) * 2.0f;
        hp_pose.pos.x += jitter_side * cross.x;
        hp_pose.pos.y += jitter_side * cross.y;
        hp_pose.pos.z += jitter_side * cross.z;

        jitter_fwd = -(fx_rand_float() * 0.4f) + 0.6f;
        hp_pose.pos.x += jitter_fwd * hp_pose.dir.x;
        hp_pose.pos.y += jitter_fwd * hp_pose.dir.y;
        hp_pose.pos.z += jitter_fwd * hp_pose.dir.z;
        hp_pose.pos.y += 0.5f;

        debris_smoke_spawn(&hp_pose, 0.004f, &smoke_color, spd * 10.0f, fx_rand_float() * (spd * 0.02f) + 0.02f, actor_obj->actor_id, &splash_vel);
    }
}

s32 actor_player_gunboat_handler(GunboatActor *actor_obj, u16 msg_id, void *event_data) {
    BFNPlayerCraftState *craft_state;
    f32 zero;

    craft_state = F5_PTR_GET(actor_obj->state, BFNPlayerCraftState);
    switch (msg_id) {
    case ACTOR_MSG_INIT:
        player_craft_setup_model_and_sfx(&g_player_craft_mgr, BFN_EVENT_CRAFT_ID(event_data), actor_obj);
        craft_state = F5_PTR_GET(actor_obj->state, BFNPlayerCraftState);
        zero = 0.0f;
        craft_state->splash_timer = zero;
        craft_state->spray_timer = zero;
        craft_state->smoothed_spd = zero;
        craft_state->wake_timer = zero;
        break;
    case ACTOR_MSG_FREE:
        player_craft_cleanup_resources(&g_player_craft_mgr, craft_state);
        break;
    case ACTOR_MSG_UPDATE:
        player_craft_update(&g_player_craft_mgr, 0, *(f32 *)event_data);
        if (craft_state->emitter_active != 0) {
            sound_emitter_update_actor(craft_state->engine_emitter, craft_state, &craft_state->velocity_x, 9);
            sound_emitter_update_speed_pitch(craft_state->engine_emitter, 9);
        }
        if (craft_state->emitter_active_b != 0) {
            sound_emitter_update_actor(craft_state->water_emitter, craft_state, &craft_state->velocity_x, 0x30);
            sound_emitter_update_speed_vol(craft_state->water_emitter, 0x30, 0, 0x7F, &craft_state->water_snd_state, *(f32 *)event_data);
        }
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor_obj->model_node, BFNModelNode)->xform, u8) + 4, actor_obj->xform, F5_PTR_GET(actor_obj->state, BFNPlayerCraftState)->model_scale);
        if (camera_should_draw_player_craft(0) != 0) {
            actor_player_gunboat_update_wake(actor_obj, craft_state, *(f32 *)event_data);
        }
        break;
    case ACTOR_MSG_DRAW:
        player_craft_render(&g_player_craft_mgr, craft_state->craft_id, event_data);
        break;
    case ACTOR_MSG_DAMAGE:
        player_craft_apply_damage(&g_player_craft_mgr, craft_state->craft_id, event_data);
        craft_damage_fx_spawn(event_data);
        break;
    }
    return 1;
}
