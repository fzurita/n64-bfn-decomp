/* Merged Pure-C TU: overlay/actors/actor_player_flash_speeder (2 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "player_craft_state.h"
#include "f5_fpu_intrinsics.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"

typedef struct {
    u8 pad0[0x24];
    Vec3f vel;
} FlashDustVel;
typedef struct {
    u8 pad0[0x8];
    F5_PTR_CELL(FlashDustVel) xform;
    u8 padC[0x8];
    s32 actor_id;
} FlashDustActor;
typedef struct {
    u8 pad0[0x30];
    F5_PTR_CELL(void) model_inst;
    u8 pad34[0x450];
    f32 dust_timers[3];
} FlashDustState;
typedef struct {
    Vec3f pos;
    Vec3f vel1;
    u8 pad18[0xC];
    Vec3f vel2;
    u8 pad30[0x10];
} FlashDustSample;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(BFNPlayerCraftState) state;
    u32 xform;
    F5_PTR_CELL(BFNModelNode) model_node;
} FlashActor;

extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern s32 g_player_craft_mgr;

extern s32 hob_inst_get_hardpoint(void *, char *, s32, FlashDustSample *, void *, s32);
extern f32 fx_rand_float(void);
extern s32 craft_dust_trail_spawn(s32, FlashDustSample *, f32, f32, f32, f32, f32, s32, f32, f32);
extern f32 ground_follow_height(FlashDustActor *, FlashDustSample *, s32);
extern void mem_zero_dcache();
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern s32 camera_should_draw_player_craft();
extern s32 sound_emitter_update_actor();
extern s32 sound_emitter_update_speed_pitch();
extern void player_craft_update(void *, u32, f32);
extern s32 player_craft_apply_damage();
extern s32 player_craft_setup_model_and_sfx();
extern s32 player_craft_render();
extern s32 player_craft_cleanup_resources();
extern s32 craft_damage_fx_spawn();

void actor_player_flash_speeder_update_dust(FlashDustActor *actor_obj, FlashDustState *state_obj, f32 delta_time) {
    FlashDustSample hp_idx;
    char *str;
    f32 thresh;
    f32 rate;
    s32 i;
    f32 dy;
    FlashDustVel *v;

    if (g_is_indoor_sector_level == 0 && g_has_heightmap_terrain == 0) {
        return;
    }
#ifdef F5_HOST_PORT
    /* F5_HOST_PORT: loop below mutates str[4] in-place; N64 RDRAM allows writes to .rodata string literals, whereas Linux/Windows map .rodata read-only (SIGSEGV). */
    {
        static char str_buf[] = "dst_X";
        str = str_buf;
    }
#else
    str = "dst_X";
#endif
    v = F5_PTR_GET(actor_obj->xform, FlashDustVel);
    dy = sqrtf(v->vel.x * v->vel.x + v->vel.z * v->vel.z);
    if (dy < 1.0f) {
        return;
    }
    thresh = (g_has_heightmap_terrain != 0) ? 1.6f : 0.553f;
    rate = (g_has_heightmap_terrain != 0) ? 0.025f : 0.02f;
    for (i = 0; i < 3; i++) {
        str[4] = 'a' + i;
        hob_inst_get_hardpoint(F5_PTR_GET(state_obj->model_inst, void), str, 0, &hp_idx, 0, 0);
        hp_idx.vel2 = F5_PTR_GET(actor_obj->xform, FlashDustVel)->vel;
        hp_idx.vel1 = F5_PTR_GET(actor_obj->xform, FlashDustVel)->vel;
        dy = ground_follow_height(actor_obj, &hp_idx, 0) - hp_idx.pos.y;
        hp_idx.pos.y += dy * 0.5f;
        state_obj->dust_timers[i] -= delta_time;
        if (state_obj->dust_timers[i] <= 0.0f) {
            state_obj->dust_timers[i] = 0.0f;
        }
        if (dy < thresh) {
            craft_dust_trail_spawn(actor_obj->actor_id, &hp_idx, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0, rate, 1.0f);
            state_obj->dust_timers[i] = fx_rand_float() * (2.0f / 15.0f);
        }
    }
}

s32 actor_player_flash_speeder_handler(FlashActor *actor_obj, u16 msg_id, s32 *event_data) {
    BFNPlayerCraftState *craft_state;
    BFNPlayerCraftState *cur_state;

    craft_state = F5_PTR_GET(actor_obj->state, BFNPlayerCraftState);
    switch (msg_id) {
    case ACTOR_MSG_INIT:
        player_craft_setup_model_and_sfx(&g_player_craft_mgr, BFN_EVENT_CRAFT_ID(event_data), actor_obj);
        craft_state = F5_PTR_GET(actor_obj->state, BFNPlayerCraftState);
        mem_zero_dcache(&craft_state->spray_timer, 0x18);
        break;
    case ACTOR_MSG_FREE:
        player_craft_cleanup_resources(&g_player_craft_mgr, craft_state);
        break;
    case ACTOR_MSG_UPDATE:
        player_craft_update(&g_player_craft_mgr, 0, *(f32 *)event_data);
        if (craft_state->emitter_active != 0) {
            sound_emitter_update_actor(craft_state->engine_emitter, craft_state, &craft_state->velocity_x, 7);
            sound_emitter_update_speed_pitch(craft_state->engine_emitter, 7);
        }
        cur_state = F5_PTR_GET(actor_obj->state, BFNPlayerCraftState);
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor_obj->model_node, BFNModelNode)->xform, u8) + 4, actor_obj->xform, cur_state->model_scale);
        if (camera_should_draw_player_craft(0) != 0) {
            actor_player_flash_speeder_update_dust(actor_obj, cur_state, *(f32 *)event_data);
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
