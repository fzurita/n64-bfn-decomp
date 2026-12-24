#ifndef BFN_PLAYER_CRAFT_STATE_H
#define BFN_PLAYER_CRAFT_STATE_H

#include "types.h"

/* Shared layout view for the player-craft state buffers used by the handlers. */
typedef struct {
    u8 pad0[0x10];
    f32 heading;
    u8 pad14[0x10];
    f32 velocity_x;
    f32 velocity_y;
    f32 velocity_z;
    u8 pad30[0x58];
    u8 engine_emitter[0x44];
    u8 water_emitter[0x44];
    u8 emitter_active;
    u8 emitter_active_b;
    u8 pad112[0x2];
    s32 water_snd_state;
    u8 pad118[0x20];
    s32 craft_id;
    u8 pad13C[0x1F0];
    u32 actor_id;
    u8 pad330[0x10];
    f32 model_scale;
    u8 pad344[0x138];
    f32 wake_timer;
    f32 smoothed_spd;
    f32 spray_timer;
    f32 splash_timer;
} BFNPlayerCraftState;

typedef struct {
    f32 dt;
    u8 pad4[0x68];
    F5_PTR_CELL(BFNPlayerCraftState) craft_state;
} BFNEventArg;

typedef struct {
    u8 pad0[0x1C];
    F5_PTR_CELL(u8) xform;
} BFNModelNode;

#define BFN_EVENT_CRAFT_ID(arg) (F5_PTR_GET(((BFNEventArg *)(arg))->craft_state, BFNPlayerCraftState)->craft_id)

#endif
