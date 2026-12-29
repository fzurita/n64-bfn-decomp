/* Merged Pure-C TU: overlay/actors/actor_player_swamp_speeder (2 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "player_craft_state.h"
#include "f5_fpu_intrinsics.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"

typedef struct {
    u8 pad0[0x24];
    Vec3f vel;
} SwampWakeVel;
typedef struct {
    u8 pad0[0x8];
    F5_PTR_CELL(SwampWakeVel) xform;
    u8 padC[0x8];
    s32 actor_id;
} SwampWakeActor;
typedef struct {
    u8 pad0[0x30];
    F5_PTR_CELL(void) model_inst;
    u8 pad34[0x448];
    f32 wake_timer;
    f32 smoothed_spd;
} SwampWakeState;
typedef struct {
    Vec3f pos;
    Vec3f dir;
    u8 pad18[0xC];
    Vec3f vel2;
    u8 pad30[0x10];
} SwampWakeSample;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(BFNPlayerCraftState) state;
    u32 xform;
    F5_PTR_CELL(BFNModelNode) model_node;
} SwampSpeederActor;

extern s32 g_player_craft_mgr;

extern s32 hob_inst_get_hardpoint(void *, char *, s32, SwampWakeSample *, void *, s32);
extern f32 fx_rand_float(void);
extern void craft_wake_spawn(s32, SwampWakeSample *, f32, f32, f32, f32, f32, s32, f32);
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

void actor_player_swamp_speeder_update_wake(SwampWakeActor *actor_obj, SwampWakeState *state_obj, f32 delta_time) {
    SwampWakeSample hp_idx;
    f32 val;
    s32 i;
    SwampWakeVel *v;

    state_obj->wake_timer -= delta_time;
    if (state_obj->wake_timer <= 0.0f) {
#ifdef F5_HOST_PORT
        /* F5_HOST_PORT: loop below mutates str[3] in-place; N64 RDRAM allows writes to .rodata string literals, whereas Linux/Windows map .rodata read-only (SIGSEGV). */
        char str[] = "wk_X";
#else
        char *str = "wk_X";
#endif
        state_obj->wake_timer = 0.05f;
        v = F5_PTR_GET(actor_obj->xform, SwampWakeVel);
        val = sqrtf(v->vel.x * v->vel.x + v->vel.z * v->vel.z) / 100.0f;
        if (val != state_obj->smoothed_spd) {
            f32 diff = val - state_obj->smoothed_spd;
            if (fabsf(diff) > 0.1f) {
                val = state_obj->smoothed_spd + diff * 0.6f;
            }
            state_obj->smoothed_spd = val;
        }
        for (i = 0; i < 2; i++) {
            str[3] = 'a' + i;
            hob_inst_get_hardpoint(F5_PTR_GET(state_obj->model_inst, void), str, 0, &hp_idx, 0, 0);
            hp_idx.pos.x += hp_idx.dir.x * 0.1f;
            hp_idx.pos.y += hp_idx.dir.y * 0.1f;
            hp_idx.pos.z += hp_idx.dir.z * 0.1f;
            hp_idx.vel2 = F5_PTR_GET(actor_obj->xform, SwampWakeVel)->vel;
            craft_wake_spawn(actor_obj->actor_id, &hp_idx, -0.1f, 4.0f, 100.0f, val * (fx_rand_float() * 0.4f + 1.6f), 0.2f, 0, 1.0f);
        }
    }
}

s32 actor_player_swamp_speeder_handler(SwampSpeederActor *actor_obj, u16 msg_id, void *event_data) {
    BFNPlayerCraftState *craft_state;
    BFNPlayerCraftState *cur_state;

    craft_state = F5_PTR_GET(actor_obj->state, BFNPlayerCraftState);
    switch (msg_id) {
    case ACTOR_MSG_INIT:
        player_craft_setup_model_and_sfx(&g_player_craft_mgr, BFN_EVENT_CRAFT_ID(event_data), actor_obj);
        craft_state = F5_PTR_GET(actor_obj->state, BFNPlayerCraftState);
        *(s32 *)&(craft_state)->wake_timer = 0;
        *(s32 *)&(craft_state)->smoothed_spd = 0;
        break;
    case ACTOR_MSG_FREE:
        player_craft_cleanup_resources(&g_player_craft_mgr, craft_state);
        break;
    case ACTOR_MSG_UPDATE:
        player_craft_update(&g_player_craft_mgr, 0, *(f32 *)event_data);
        if (craft_state->emitter_active != 0) {
            sound_emitter_update_actor(craft_state->engine_emitter, craft_state, &craft_state->velocity_x, 0x26);
            sound_emitter_update_speed_pitch(craft_state->engine_emitter, 0x26);
        }
        if (craft_state->emitter_active_b != 0) {
            sound_emitter_update_actor(craft_state->water_emitter, craft_state, &craft_state->velocity_x, 0x31);
            sound_emitter_update_speed_vol(craft_state->water_emitter, 0x31, 0, 0x7F, &craft_state->water_snd_state, *(f32 *)event_data);
        }
        cur_state = F5_PTR_GET(actor_obj->state, BFNPlayerCraftState);
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor_obj->model_node, BFNModelNode)->xform, u8) + 4, actor_obj->xform, cur_state->model_scale);
        if (camera_should_draw_player_craft(0) != 0) {
            actor_player_swamp_speeder_update_wake(actor_obj, cur_state, *(f32 *)event_data);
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
