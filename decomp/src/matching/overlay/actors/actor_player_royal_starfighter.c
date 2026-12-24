#include "types.h"
#include "bfn_constants.h"
#include "player_craft_state.h"
#include "f5_fpu_intrinsics.h"
#include "actor_messages.h"

#define ENGINE_PITCH_BASE  0x2000
#define ENGINE_PITCH_LIMIT 0x4000
#define ENGINE_PITCH_MAX   MASK_14BIT

extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void sound_emitter_set_pitch();
extern void player_craft_update(void *, u32, f32);
extern void player_craft_apply_damage();
extern void player_craft_setup_model_and_sfx();
extern void player_craft_render();
extern void player_craft_cleanup_resources();
extern void prof_end(s32);
extern void prof_start(s32);
extern s32 g_player_craft_mgr;

typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(BFNPlayerCraftState) state;
    u32 xform;
    F5_PTR_CELL(BFNModelNode) model_node;
} RoyalStarfighterActor;

s32 actor_player_royal_starfighter_handler(RoyalStarfighterActor *actor_obj, u16 msg_id, s32 *event_data) {
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    s32 engine_pitch;
    BFNPlayerCraftState *craft_state;
    u8 *engine_emitter;

    craft_state = F5_PTR_GET(actor_obj->state, BFNPlayerCraftState);
    switch (msg_id) {
    case ACTOR_MSG_INIT:
        player_craft_setup_model_and_sfx(&g_player_craft_mgr, BFN_EVENT_CRAFT_ID(event_data), actor_obj);
        break;
    case ACTOR_MSG_FREE:
        player_craft_cleanup_resources(&g_player_craft_mgr, craft_state);
        break;
    case ACTOR_MSG_UPDATE:
        prof_start(7);
        player_craft_update(&g_player_craft_mgr, 0, *(f32 *)event_data);
        prof_end(7);
        engine_pitch = (s32)(-(craft_state->heading) * 4096.0f) + ENGINE_PITCH_BASE;
        vel_x = craft_state->velocity_x;
        vel_z = craft_state->velocity_z;
        vel_y = craft_state->velocity_y;
        engine_pitch += (s32)((sqrtf((vel_x * vel_x) + (vel_y * vel_y) + (vel_z * vel_z)) - 20.0f) / 50.0f) << 12;
        if (engine_pitch >= 0) {
            if (engine_pitch >= ENGINE_PITCH_LIMIT) {
                engine_pitch = ENGINE_PITCH_MAX;
                goto set_pitch;
            }
            engine_emitter = craft_state->engine_emitter;
        } else {
            engine_pitch = 0;
set_pitch:
            engine_emitter = craft_state->engine_emitter;
        }
        sound_emitter_set_pitch(engine_emitter, engine_pitch & INVALID_IDX_U16);
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor_obj->model_node, BFNModelNode)->xform, u8) + 4, actor_obj->xform, F5_PTR_GET(actor_obj->state, BFNPlayerCraftState)->model_scale);
        break;
    case ACTOR_MSG_DRAW:
        player_craft_render(&g_player_craft_mgr, craft_state->craft_id, event_data);
        break;
    case ACTOR_MSG_DAMAGE:
        player_craft_apply_damage(&g_player_craft_mgr, craft_state->craft_id, event_data);
        break;
    }
    return 1;
}
