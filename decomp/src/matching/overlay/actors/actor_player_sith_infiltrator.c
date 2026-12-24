#include "types.h"
#include "ovl_enums.h"
#include "player_craft_state.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"


typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
} SithInfPose;

typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(BFNPlayerCraftState) state;
    F5_PTR_CELL(SithInfPose) xform;
    F5_PTR_CELL(BFNModelNode) model_node;
    s32 actor_type;
    s32 actor_id;
} SithInfActor;

typedef struct {
    f32 dt;
    u8 pad4[0x68];
    F5_PTR_CELL(BFNPlayerCraftState) craft_state;
} SithInfEventArg;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[0x34];
} SithInfSprayVel;

typedef struct {
    u16 surface_type;
    u8 pad2[0x3E];
} SithInfTerrainHit;

extern void mem_zero_dcache(void *, s32);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern s32 camera_should_draw_player_craft(s32);
extern s32 sound_emitter_update_actor(void *, void *, void *, s32);
extern s32 sound_emitter_update_speed_pitch(void *, s32);
extern f32 terrain_get_height_with_water(f32, f32, void *);
extern void player_craft_update(void *, s32, f32);
extern s32 player_craft_apply_damage(void *, s32, void *);
extern s32 player_craft_setup_model_and_sfx(void *, s32, void *);
extern s32 player_craft_render(void *, s32, void *);
extern s32 player_craft_cleanup_resources(void *, void *);
extern s32 craft_damage_fx_spawn(void *);
extern f32 fx_rand_float(void);
extern void craft_wake_spawn_alt(s32, s32, void *, f32, f32, f32, f32, f32, void *, f32, f32, s32);
extern u8 g_has_heightmap_terrain;
extern s32 g_player_craft_mgr;

s32 actor_player_sith_infiltrator_handler(SithInfActor *actor_obj, u16 msg_id, SithInfEventArg *event_data) {
    BFNPlayerCraftState *craft_state;
    BFNPlayerCraftState *cur_state;

    craft_state = F5_PTR_GET(actor_obj->state, BFNPlayerCraftState);
    switch (msg_id) {
    case ACTOR_MSG_INIT:
        player_craft_setup_model_and_sfx(&g_player_craft_mgr, F5_PTR_GET(event_data->craft_state, BFNPlayerCraftState)->craft_id, actor_obj);
        craft_state = F5_PTR_GET(actor_obj->state, BFNPlayerCraftState);
        mem_zero_dcache(&craft_state->spray_timer, 0x18);
        break;
    case ACTOR_MSG_FREE:
        player_craft_cleanup_resources(&g_player_craft_mgr, craft_state);
        break;
    case ACTOR_MSG_UPDATE:
        player_craft_update(&g_player_craft_mgr, 0, event_data->dt);
        if (craft_state->emitter_active != 0) {
            sound_emitter_update_actor(craft_state->engine_emitter, craft_state, &craft_state->velocity_x, 0xA);
            sound_emitter_update_speed_pitch(craft_state->engine_emitter, 0xA);
        }
        cur_state = F5_PTR_GET(actor_obj->state, BFNPlayerCraftState);
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor_obj->model_node, BFNModelNode)->xform, u8) + 4, F5_PTR_GET(actor_obj->xform, SithInfPose), cur_state->model_scale);
        if (camera_should_draw_player_craft(0) != 0) {
            f32 dt = event_data->dt;
            if (g_has_heightmap_terrain != 0) {
                SithInfTerrainHit hit_2;
                SithInfSprayVel vel;
                f32 dy;
                SithInfPose *p;

                p = F5_PTR_GET(actor_obj->xform, SithInfPose);
                dy = terrain_get_height_with_water(p->x, p->z, &hit_2) - F5_PTR_GET(actor_obj->xform, SithInfPose)->y;
                cur_state->spray_timer -= dt;
                if (cur_state->spray_timer <= 0.0f) {
                    cur_state->spray_timer = 0.0f;
                    if (dy < 9.0f) {
                        p = F5_PTR_GET(actor_obj->xform, SithInfPose);
                        vel.x = p->vx * 3.0f;
                        vel.y = p->vy * 3.0f;
                        vel.z = p->vz * 3.0f;
                        craft_wake_spawn_alt(
                            hit_2.surface_type == SURFACE_WATER,
                            actor_obj->actor_id,
                            F5_PTR_GET(actor_obj->xform, SithInfPose),
                            4.6f,
                            0.0f,
                            90.0f,
                            (dy < 9.0f) ? 2.0f : 0.0f,
                            0.8f,
                            &vel,
                            (f32)(fx_rand_float() * 0.005 + 0.025000000372529026),
                            1.0f,
                            0);
                        cur_state->spray_timer = fx_rand_float() * (2.0f / 15.0f);
                    }
                }
            }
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
