/* Merged Pure-C TU: overlay/hud/hud_target (11 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "ovl_enums.h"

#define TARGET_PLAYER_COUNT               2
#define TARGET_TEX_COUNT                  10
#define TARGET_U8_MASK                    0xFF
#define TARGET_TEX_LOAD_FLAGS             0x20000000
#define TARGET_ENTITY_FLAG_IGNORED        0x800
#define TARGET_CRAFT_FLAG_HIDE_NEAR_RET   0x00000008
#define TARGET_CRAFT_FLAG_NO_HUD          0x00800000
#define TARGET_CRAFT_FLAG_CUTSCENE        0x02000000
#define TARGET_HALF_DEG2RAD               0.008726646f
#define TARGET_SFX_PAN_CENTER             0x40
#define TARGET_SFX_STAP_CHARGE            0x1D
#define TARGET_SFX_BOMB_DROP              0x5D
#define TARGET_SFX_ION_FIRE               0x61
#define TARGET_SFX_STAP_RELEASE           0x66
#define TARGET_SFX_LOCK_AIR               0x68
#define TARGET_SFX_TORPEDO_FIRE           0x69
#define TARGET_SFX_LOCK_GROUND            0x6A
#define TARGET_SFX_EMPTY_CLICK            0x6B
#define TARGET_SFX_MISSILE_FIRE           0x6D

typedef enum SecLockState {
    SEC_LOCK_IDLE       = 0,
    SEC_LOCK_OPENING    = 1,
    SEC_LOCK_TRACKING   = 2,
    SEC_LOCK_CLOSING    = 3,
    SEC_LOCK_EMPTY_WAIT = 4
} SecLockState;

typedef enum SecTriggerState {
    SEC_TRIG_IDLE = 0,
    SEC_TRIG_HELD = 1
} SecTriggerState;

typedef enum SecChargeState {
    SEC_CHARGE_IDLE       = 0,
    SEC_CHARGE_HOLDING    = 1,
    SEC_CHARGE_EMPTY_WAIT = 2
} SecChargeState;

typedef struct {
    u8 pad0[4];
    s16 flags;
    s16 state;
    F5_PTR_CELL(void) texture;
    u8 padC[4];
    s32 render_state;
    u8 pad14[8];
    s32 flags2;
    u8 pad20[8];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad2C[0x3C - 0x2C];
} TargetSub;
typedef struct {
    u8 type;
    u8 active;
    u8 team;
    u8 flags;
    s8 team_id;
    u8 team_flags;
    u8 state;
    u8 pad7[3];
    s16 textures[TARGET_TEX_COUNT];
    u8 pad1E[6];
    f32 alpha_scale;
    TargetSub subs[TARGET_TEX_COUNT];
    s32 actor_id;
    u8 pad284[4];
    u8 flags_a;
    u8 flags_b;
    u8 pad28A[0x2F0 - 0x28A];
    u8 emitter_active;
    u8 pad2F1[3];
} TargetEntry;
typedef struct {
    u8 pad0[0x7C];
    f32 timer;
#ifdef PC_PORT
    /* PC_PORT: SecondaryFireState/CraftPilotState stores secondary ammo as a 32-bit s32 at
     * +0x148 (see craft_controls.c, craft_lifecycle.c, player_craft_mgr.c). N64 R4300 is
     * big-endian, so GCC 2.95.1 folded (u8)pilot->ammo into a single byte load at +0x14B.
     * On little-endian x86-64, +0x14B is the MSB (always 0 for ammo 0..255), causing every
     * vehicle's secondary weapon to read ammo == 0 and refuse to fire; read the LSB at +0x148. */
    u8 pad80[0x148 - 0x80];
    u8 ammo;
    u8 pad149[3];
#else
    u8 pad80[0x14B - 0x80];
    u8 ammo;
#endif
} TargetCraftPilotState;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(TargetCraftPilotState) sub;
    u8 pad70[0x110 - 0x70];
    s32 craft_state;
    u8 pad114[0x118 - 0x114];
    s32 state;
    u8 pad11C[0x120 - 0x11C];
    u32 flags;
} TargetCraftState;
typedef struct {
    u8 pad0[0x144];
    u16 craft_flags;
    u8 pad146[0x1B0 - 0x146];
    F5_PTR_CELL(TargetCraftState) obj;
} TargetPlayer;
typedef struct {
    u8 type;
    u8 active;
    u8 pad2[0x24 - 2];
    f32 alpha_scale;
    u8 pad28[0x288 - 0x28];
    u8 flags_a;
    u8 flags_b;
    u8 pad28A[0x2AC - 0x28A];
    u8 emitters[0x44];
    u8 emitter_active;
    u8 pad2F1[3];
} TargetElem;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} TargetVec3f;
typedef struct {
    TargetVec3f v;
    u8 pad[0x40 - 0xC];
} TargetVec3f64;
typedef struct {
    u8 pad0[0xE];
    u16 flags;
} TargetHobInst;
typedef struct {
    u8 pad0[0x30];
    F5_PTR_CELL(TargetHobInst) sub;
} TargetShipSubObj;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(TargetShipSubObj) wrap;
} TargetPlayerShip;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(TargetVec3f) world_pos;
    F5_PTR_CELL(TargetHobInst) sub;
    u8 pad10[8];
    u16 flags;
} TargetActorEntry;
typedef struct {
    TargetVec3f origin;
    TargetVec3f dir;
} TargetAimRay;
typedef struct {
    u8 pad0[0x290];
    f32 timer;
} TargetLockTimer;
typedef struct {
    s32 flags;
    TargetVec3f hitPos;
    u8 pad10[0x40 - 0x10];
} TargetHit;
typedef struct {
    u8 pad0[0xC];
    TargetVec3f dir;
    u8 pad18[0x24 - 0x18];
    TargetVec3f vel;
} TargetCraftMotion;
typedef struct {
    u16 w;
    u16 h;
} TargetMapDim;
typedef struct {
    F5_PTR_CELL(TargetMapDim) dim;
    u8 pad4[4];
    f32 scale_x;
    u8 padC[4];
    f32 scale_z;
    f32 offset_x;
    u8 pad18[4];
    f32 offset_z;
} TargetTerrainState;
typedef struct {
    TargetVec3f v;
    u8 pad[0x34];
} TargetVec3Pad;
typedef struct {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x10 - 0x8];
    u8 flags2;
} TargetGameCtx;
typedef struct {
    u16 id;
    u8 pad2[2];
    u8 enabled;
} TargetPadSlots;
typedef struct {
    u8 pad0[0x2C];
    u32 flags;
    u8 pad30[0x13C - 0x30];
    f32 min_y;
    f32 max_y;
    u8 pad144[0x1B0 - 0x144];
    F5_PTR_CELL(TargetCraftState) craft_ctx;
    u8 pad1B4[0x1B8 - 0x1B4];
    s32 camera_mode;
} TargetCraftMgr;
typedef struct {
    u8 pad0[0x1C];
    f32 scale;
    u8 pad20[4];
    TargetVec3f world_pos;
} TargetCraftAim;
typedef struct {
    u8 type;
    u8 state;
    u8 ammo;
    u8 pad3[2];
    s8 team;
    u8 fire_state;
    u8 burst_state;
    u8 charge;
    u8 pad9[0x20 - 0x9];
    f32 timer;
    u8 pad24[0x280 - 0x24];
    s32 target_id;
    f32 lock_timer;
    u8 locked;
    s8 flags_b;
    u8 pad28A[2];
    s32 target_id_alt;
    u8 pad290[4];
    f32 hold_time;
    TargetVec3f lock_pos;
    s8 lock_result;
    u8 pad2A5[3];
    f32 charge_time;
    u8 sfx_handle[0x44];
    u8 sfx_playing;
    u8 pad2F1[3];
} TargetWeaponSlot;
typedef struct {
    TargetVec3f origin;
    TargetVec3f dir;
} AimPose;
typedef struct {
    u8 pad0[0x8];
    F5_PTR_CELL(void) list;
    u8 padC[0x4];
    s16 w;
    s16 h;
    u8 pad14[0x4];
    f32 fov;
    f32 near_z;
    f32 far_z;
    u8 mat[0x40];
} Camera;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4u8;
typedef struct {
    F5_PTR_CELL(void) next;
    u8 pad4[0x10];
    f32 x;
    f32 y;
    u8 pad1C[0x4];
    f32 sx;
    f32 sy;
    Color4u8 col;
    u8 pad2C[0x3C - 0x2C];
} ReticleSprite;
typedef struct {
    u8 type;
    u8 active;
    u8 pad2[3];
    u8 team;
    u8 pad6[2];
    u8 alpha;
    u8 pad9[0x24 - 0x9];
    f32 alpha_scale;
    ReticleSprite sprites[TARGET_TEX_COUNT];
    s32 actor_id;
    u8 pad284[4];
    u8 flags_a;
    u8 pad289[0x298 - 0x289];
    TargetVec3f target_pos;
    u8 lock_result;
    u8 pad2A5[0x2F4 - 0x2A5];
} TargetReticleEntry;
typedef struct {
    u8 pad0[0x118];
    s32 state;
    u8 pad11C[0x4];
    u32 flags;
} TargetPlayerObj;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(TargetPlayerObj) player;
} GameState;
typedef struct {
    u8 x;
    u8 y;
} Off2u8;
typedef struct {
    f32 x;
    f32 y;
} Vec2f;
typedef struct {
    s16 type;
    s32 team;
    s32 flags;
    f32 render_state;
    f32 scale;
    f32 scale2;
    s8 flags2;
    u8 pad19[0x40 - 0x19];
} TargetHomingCmd;
typedef struct {
    u8 pad0[0xC];
    TargetVec3f dir;
    u8 pad18[0xC];
    TargetVec3f world_pos;
} TargetPose;
typedef struct {
    u8 pad0[4];
    u8 weapon;
    u8 pad5[0x284];
    u8 flags_b;
    u8 pad28A[0x1E];
    f32 charge_scale;
    u8 pad2AC[0x2F4 - 0x2AC];
} TargetFireSlot;
typedef struct {
    u8 type;
    u8 active;
    u8 pad[0x2F4 - 2];
} TargetSelectSlot;
typedef struct {
    u8 type;
    u8 active;
    u8 team;
    u8 flags;
    u8 pad4[0x20];
    f32 alpha_scale;
    u8 pad28[0x260];
    u8 flags_a;
    u8 flags_b;
    u8 pad28A[0x1E];
    f32 charge_scale;
    u8 pad2AC[0x2F4 - 0x2AC];
} TargetResetSlot;
typedef struct {
    u8 type[0x44];
    u8 emitter_active;
    u8 pad45[0x2F4 - 0x45];
} TargetEmitterSlot;
typedef struct {
    u8 pad0[0x2AC];
    TargetEmitterSlot emitters[TARGET_PLAYER_COUNT];
} TargetSlotArray;

extern u32 g_game_state_flags;
extern s32 k_hud_target_texture_names[];
extern F5_PTR_CELL(TargetPlayerShip) g_player_ship;
extern u8 g_is_indoor_sector_level;
extern u8 g_has_heightmap_terrain;
extern u16 k_hud_target_entity_type_ids[];
extern s32 g_entity_type_lists[];
extern TargetTerrainState g_terrain_state;
extern TargetGameCtx g_game_ctx;
extern TargetPadSlots g_pad_slots;
extern u32 g_mission_flags;
extern Off2u8 k_hud_target_sprite_offsets[];
extern Vec2f k_hud_target_sprite_scale[];
extern s32 k_hud_target_projectile_origin_a;
extern s32 k_hud_target_projectile_origin_b;
extern f32 k_hud_target_damage_scale_by_state[];
extern f32 k_hud_target_weapon9_speed_table[];
extern f32 k_hud_target_weapon9_damage_table[];
extern f32 k_hud_target_weapon11_speed_table[];
extern f32 k_hud_target_weapon11_damage_table[];
extern f32 k_hud_target_weapon9_scale_table[];
extern f32 k_hud_target_weapon9_scale2_table[];
extern f32 k_hud_target_weapon9_damage_alt_table[];
extern f32 k_hud_target_weapon11_scale_table[];
extern f32 k_hud_target_weapon11_scale2_table[];
extern f32 k_hud_target_weapon11_damage_alt_table[];
extern f32 k_hud_target_weapon12_speed_table[];
extern f32 k_hud_target_weapon12_damage_table[];
extern f32 k_hud_target_weapon13_damage_table[];
extern f32 k_hud_target_weapon7_damage_table[];
extern s32 k_hud_target_projectile_origin;

extern s16 tex_load_single(s32, s32, s32);
extern void sndRemoveEmitter(void *);
extern u8 *world_pvs_prefetch_sector(u16);
extern s32 actor_list_iter_begin(s32, void *);
extern s32 actor_list_iter_next(void *);
extern TargetVec3f *hob_inst_get_bounds(void *);
extern f32 vec3_length(TargetVec3f *);
extern f32 three_component_dot_product(TargetVec3f *, TargetVec3f *);
extern s32 terrain_raycast(TargetAimRay *, TargetVec3f *, void *, s32);
extern void sndFXPitchbend(s32, u16);
extern void camera_exit_alt_chase_mode(s32);
extern void mtx34_transform_point(void *, TargetVec3f *, TargetVec3f *);
extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern s32 actor_send_msg(s32, s32, void *);
extern void sound_play_3d_weapon_sfx(TargetPose *, s32);
extern s32 weapon_fire_projectile(u32, void *, TargetPose *, void *, s32, f32, f32);
#ifdef PC_PORT
/* PC_PORT: Explicit prototypes required on x86-64 ABI; without a prototype
 * GCC defaults pc_widescreen_aspect_scale() to int (reading garbage %eax
 * instead of %xmm0) and may mis-pass narrow/pointer args on Win64/SysV.
 * N64 MIPS GCC 2.95.1 accepts implicit int prototypes for the non-float helpers
 * and does not compile the PC_PORT widescreen path. */
extern float pc_widescreen_aspect_scale(void);
extern void camera_enter_alt_chase_mode(s32, s32);
extern void sound_play_2d_weapon_sfx(u8, s32);
extern void sound_emitter_start_actor(u32, void *, void *, s32);
extern void sound_emitter_update_actor(u32, void *, void *, s32);
extern u32 sndEmitterVoiceID(u32);
#endif

typedef union HudTargetEntries {
    TargetEntry init_slots[1];
    TargetElem vis_slots[1];
    TargetWeaponSlot weapon_slots[1];
    TargetReticleEntry reticle_slots[1];
    TargetFireSlot fire_slots[1];
    TargetSelectSlot select_slots[1];
    TargetResetSlot reset_slots[TARGET_PLAYER_COUNT];
    TargetSlotArray emitter_array;
} HudTargetEntries;

extern HudTargetEntries g_hud_target_entries;

extern u32 g_player_craft_mgr[];
extern void *actor_get_entry(u32);

u8 hud_target_entry_init(u8 player_idx, u8 weapon_type, u8 ammo_count, s32 upgrade_tier, s32 load_textures) {

    TargetEntry *entry = &g_hud_target_entries.init_slots[player_idx];
    u32 slot_idx;

    entry->type = weapon_type;
    entry->team = ammo_count;
    entry->flags = ammo_count;
    entry->team_id = upgrade_tier;
    entry->state = 0;
    entry->actor_id = INVALID_IDX_U16;
    entry->team_flags = (g_game_state_flags >> 4) & 1;
    if (load_textures != 0) {
        for (slot_idx = 0; slot_idx < TARGET_TEX_COUNT; slot_idx++) {
            entry->textures[slot_idx] = tex_load_single(k_hud_target_texture_names[slot_idx], 0, TARGET_TEX_LOAD_FLAGS);
        }
    }
    entry->subs[0].flags = 1;
    entry->subs[0].state = 1;
    entry->subs[0].flags2 = 0;
    entry->subs[0].render_state = 3;
    F5_PTR_SET(entry->subs[0].texture, void, &entry->textures[0]);
    entry->subs[1] = entry->subs[0];
    F5_PTR_SET(entry->subs[1].texture, void, &entry->textures[1]);
    entry->subs[8] = entry->subs[0];
    F5_PTR_SET(entry->subs[8].texture, void, &entry->textures[8]);
    entry->subs[8].r = 0xFF;
    entry->subs[8].g = 0xD2;
    entry->subs[8].b = 0;
    entry->subs[9] = entry->subs[8];
    F5_PTR_SET(entry->subs[9].texture, void, &entry->textures[9]);
    entry->subs[2].flags = 1;
    entry->subs[2].state = 1;
    entry->subs[2].flags2 = 0;
    entry->subs[2].render_state = 3;
    entry->subs[2].r = 0xFF;
    entry->subs[2].g = 0xD2;
    entry->subs[2].b = 0;
    F5_PTR_SET(entry->subs[2].texture, void, &entry->textures[2]);
    for (slot_idx = 0; slot_idx < 5; slot_idx++) {
        entry->subs[slot_idx + 3].flags = 1;
        entry->subs[slot_idx + 3].state = 1;
        entry->subs[slot_idx + 3].flags2 = 0;
        entry->subs[slot_idx + 3].render_state = 3;
        entry->subs[slot_idx + 3].r = 0xFF;
        entry->subs[slot_idx + 3].g = 0;
        entry->subs[slot_idx + 3].b = 0;
        entry->subs[slot_idx + 3].a = 0xBE;
        F5_PTR_SET(entry->subs[slot_idx + 3].texture, void, &entry->textures[slot_idx + 3]);
    }
    switch (entry->type) {
    case CRAFT_FLASH_SPEEDER:
    case CRAFT_AAT_TANK:
        entry->active = 0;
        entry->flags_a = 0;
        entry->flags_b = 0;
        break;
    case CRAFT_N1_STARFIGHTER:
    case CRAFT_ROYAL_STARFIGHTER:
        entry->active = 0;
        entry->flags_a = 0;
        entry->flags_b = 1;
        break;
    case CRAFT_STAP:
    case CRAFT_GIAN_SPEEDER:
    case CRAFT_TF_GUNBOAT:
        entry->active = 0;
        break;
    default:
        entry->active = 0;
        entry->flags_a = 0;
        break;
    }
    entry->alpha_scale = 1.0f;
    for (slot_idx = 0; slot_idx < TARGET_PLAYER_COUNT; slot_idx++) {
        g_hud_target_entries.init_slots[slot_idx].emitter_active = 0;
    }
    return entry->type;
}

static __inline__ s32 get_bit(s32 x, s32 bit) {
    return (x >> bit) & 1;
}

void hud_target_craft_state(u8 player_idx, s32 load_textures, s32 unused_arg, s32 upgrade_tier) {

    TargetCraftState *craft_obj;
    if (player_idx == 0) {
        switch (F5_PTR_GET(((TargetPlayer *)g_player_craft_mgr)->obj, TargetCraftState)->craft_state) {
        case CRAFT_GIAN_SPEEDER: case CRAFT_FLASH_SPEEDER: upgrade_tier = get_bit(((TargetPlayer *)g_player_craft_mgr)->craft_flags, 2);
        break;
        case CRAFT_TF_GUNBOAT: case CRAFT_AAT_TANK: upgrade_tier = get_bit(((TargetPlayer *)g_player_craft_mgr)->craft_flags, 3);
        break;
        case CRAFT_N1_STARFIGHTER: upgrade_tier = get_bit(((TargetPlayer *)g_player_craft_mgr)->craft_flags, 4);
        break;
        default: upgrade_tier = 0;
        break;
        }
    }
    craft_obj = F5_PTR_GET(((TargetPlayer *)g_player_craft_mgr)->obj, TargetCraftState);
    hud_target_entry_init(player_idx, (u8)craft_obj->craft_state, F5_PTR_GET(craft_obj->sub, TargetCraftPilotState)->ammo, upgrade_tier, load_textures);
}

void hud_target_visibility(void) {

    u8 player_idx;
    TargetElem *entry;

    for (player_idx = 0; player_idx < TARGET_PLAYER_COUNT; player_idx++) {
        if (g_hud_target_entries.vis_slots[player_idx].emitter_active != 0) {
            sndRemoveEmitter(g_hud_target_entries.vis_slots[player_idx].emitters);
            g_hud_target_entries.vis_slots[player_idx].emitter_active = 0;
        }
        entry = &g_hud_target_entries.vis_slots[player_idx];
        switch (entry->type) {
        case CRAFT_FLASH_SPEEDER:
        case CRAFT_AAT_TANK:
            entry->active = 0;
            entry->flags_a = 0;
            entry->flags_b = 0;
            break;
        case CRAFT_N1_STARFIGHTER:
        case CRAFT_ROYAL_STARFIGHTER:
            entry->active = 0;
            entry->flags_a = 0;
            entry->flags_b = 1;
            break;
        case CRAFT_STAP:
        case CRAFT_GIAN_SPEEDER:
        case CRAFT_TF_GUNBOAT:
            entry->active = 0;
            break;
        default:
            entry->active = 0;
            entry->flags_a = 0;
            break;
        }
        entry->alpha_scale = 1.0f;
    }
}

static inline s32 has_vis(u8 *vis, TargetHobInst *sub) {
    u8 row = vis[sub->flags >> 3];
    return row & (u8)(1 << (sub->flags & 7));
}

s32 hud_target_raycast(TargetAimRay *aim_ray, s32 prev_target_id, TargetVec3f *hit_pos_out, TargetLockTimer *lock_slot, u8 *type_idx_out, f32 dt) {

    TargetVec3f64 to_target;
    TargetVec3f64 cand_pos;
    TargetVec3f64 prev_pos;
    TargetVec3f64 best_pos;
    TargetVec3f64 ray_delta;
    TargetVec3f64 ray_hit;
    s32 next_index;
    u8 *vis;
    s32 best;
    s32 type_idx;
    s32 ent_id;
    f32 best_dist;
    s32 prev_still_valid;
    u8 prev_type_idx;
    u8 best_type_idx;
    u16 group;

    group = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(g_player_ship, TargetPlayerShip)->wrap, TargetShipSubObj)->sub, TargetHobInst)->flags;
    if (g_is_indoor_sector_level != 0) {
        if (group == INVALID_IDX_U16) {
            return INVALID_IDX_U16;
        }
        vis = world_pvs_prefetch_sector(group);
    }

    best = INVALID_IDX_U16;
    type_idx = 0;
    prev_still_valid = 0;
    while (k_hud_target_entity_type_ids[type_idx] != INVALID_IDX_U16) {
        ent_id = actor_list_iter_begin(g_entity_type_lists[k_hud_target_entity_type_ids[type_idx]], &next_index);
        while (ent_id != INVALID_IDX_U16) {
            TargetActorEntry *ent = actor_get_entry(ent_id);
            if (!(ent->flags & TARGET_ENTITY_FLAG_IGNORED)) {
                TargetHobInst *sub = F5_PTR_GET(ent->sub, TargetHobInst);
#ifdef PC_PORT
                /* PC_PORT: Check sub != NULL before dereferencing sub->flags on indoor levels
                 * (N64 silently reads low RAM at VA 0; x86-64 SIGSEGVs). */
                if (g_is_indoor_sector_level == 0 || sub == NULL || sub->flags == INVALID_IDX_U16 || has_vis(vis, sub)) {
#else
                if (g_is_indoor_sector_level == 0 || sub->flags == INVALID_IDX_U16 || has_vis(vis, sub)) {
#endif
                    f32 dist;
                    if (sub != NULL) {
                        cand_pos.v = *hob_inst_get_bounds(sub);
                    } else {
                        cand_pos.v = *F5_PTR_GET(ent->world_pos, TargetVec3f);
                    }
                    to_target.v.x = cand_pos.v.x - aim_ray->origin.x;
                    to_target.v.y = cand_pos.v.y - aim_ray->origin.y;
                    to_target.v.z = cand_pos.v.z - aim_ray->origin.z;
                    dist = vec3_length(&to_target.v);
                    if (dist > 0.0f && dist < 600.0f) {
                        to_target.v.x /= dist;
                        to_target.v.y /= dist;
                        to_target.v.z /= dist;
                        if (three_component_dot_product(&to_target.v, &aim_ray->dir) > 0.985f) {
                            if (ent_id == prev_target_id) {
                                prev_pos.v = cand_pos.v;
                                prev_still_valid = 1;
                                prev_type_idx = type_idx;
                            }
                            if (best == INVALID_IDX_U16 || !(best_dist < dist)) {
                                if (g_has_heightmap_terrain == 0 ||
                                    (ray_delta.v = cand_pos.v,
                                     ray_delta.v.x -= aim_ray->origin.x,
                                     ray_delta.v.y -= aim_ray->origin.y,
                                     ray_delta.v.z -= aim_ray->origin.z,
                                     terrain_raycast(aim_ray, &ray_delta.v, &ray_hit, INVALID_IDX_U8) == 0)) {
                                    best = ent_id;
                                    best_dist = dist;
                                    best_pos.v = cand_pos.v;
                                    best_type_idx = type_idx;
                                }
                            }
                        }
                    }
                }
            }
            ent_id = actor_list_iter_next(&next_index);
        }
        type_idx++;
    }

    if (prev_still_valid != 0 && best != prev_target_id) {
        lock_slot->timer += dt;
        if (lock_slot->timer < 2.0f) {
            *hit_pos_out = prev_pos.v;
            *type_idx_out = prev_type_idx;
            return prev_target_id;
        }
    }
    lock_slot->timer = 0.0f;
    if (best != INVALID_IDX_U16) {
        *hit_pos_out = best_pos.v;
        *type_idx_out = best_type_idx;
    }
    return best;
}

static inline void get_bounds(TargetVec3f *min, TargetVec3f *max, TargetVec3f *half) {

    TargetMapDim *dim = F5_PTR_GET(g_terrain_state.dim, TargetMapDim);
    f32 maxX = (((dim->w - g_terrain_state.offset_x) * 4.0f) / g_terrain_state.scale_x) - 10.0f;
    f32 minX = ((-g_terrain_state.offset_x * 4.0f) / g_terrain_state.scale_x) + 10.0f;
    f32 maxZ = (((dim->h - g_terrain_state.offset_z) * 4.0f) / g_terrain_state.scale_z) - 10.0f;
    f32 minZ = ((-g_terrain_state.offset_z * 4.0f) / g_terrain_state.scale_z) + 10.0f;
    min->x = minX;
    min->y = ((TargetCraftMgr *)g_player_craft_mgr)->min_y;
    min->z = minZ;
    max->x = maxZ;
    max->y = ((TargetCraftMgr *)g_player_craft_mgr)->max_y;
    max->z = maxZ;
    half->x = (maxX - minX) * 0.5f;
    half->y = ((TargetCraftMgr *)g_player_craft_mgr)->min_y * 0.5f;
    half->z = (maxZ - minZ) * 0.5f;
}

static inline s32 in_bounds(TargetVec3f *world_pos) {
    TargetVec3f min;
    TargetVec3f max;
    TargetVec3f half;

    if (g_has_heightmap_terrain != 0) {
        get_bounds(&min, &max, &half);
        if (world_pos->x < min.x || world_pos->z < min.z || world_pos->x > max.x || world_pos->z > max.z) {
            return 0;
        }
    }
    return 1;
}

s32 hud_target_weapon_raycast(TargetVec3f *impact_out, TargetCraftMotion *craft_motion, TargetVec3f *start_pos) {
    TargetHit hit;
    TargetVec3f cur_pos;
    TargetVec3f next_pos;
    TargetVec3f vel;
    TargetVec3f delta;
    f32 sim_time;

    cur_pos = *start_pos;
    vel.x = craft_motion->dir.x * 50.0f + craft_motion->vel.x;
    vel.y = craft_motion->dir.y * 50.0f + craft_motion->vel.y + 2.0f;
    vel.z = craft_motion->dir.z * 50.0f + craft_motion->vel.z;

    for (sim_time = 0.0f; sim_time < 5.0f; sim_time += 0.1f) {
        next_pos.x = cur_pos.x + vel.x * 0.1f;
        next_pos.y = cur_pos.y + vel.y * 0.1f;
        next_pos.z = cur_pos.z + vel.z * 0.1f;
        vel.y += 9.6f;
        delta.x = next_pos.x - cur_pos.x;
        delta.y = next_pos.y - cur_pos.y;
        delta.z = next_pos.z - cur_pos.z;
        if (in_bounds(&cur_pos) && terrain_raycast(&cur_pos, &delta, &hit, INVALID_IDX_U8) != 0) {
            *impact_out = hit.hitPos;
            return 1;
        }
        cur_pos = next_pos;
    }
    return 0;
}

static __inline__ s32 has_flag(u32 flags, u32 mask) {
    return (flags & mask) == mask;
}

static __inline__ f32 hud_target_check_flag(TargetPadSlots *cfg) {

    if (g_game_ctx.flags2 == 0 && cfg->enabled == 1 && ((TargetCraftMgr *)g_player_craft_mgr)->flags != 0) {
        return (cfg->id & ((TargetCraftMgr *)g_player_craft_mgr)->flags) ? 1.0f : 0.0f;
    }
    return 0.0f;
}

static __inline__ s32 is_weapon_active(s32 player_idx) {

    TargetWeaponSlot *slot = &g_hud_target_entries.weapon_slots[player_idx];

    switch (slot->type) {
    case CRAFT_FLASH_SPEEDER:
    case CRAFT_AAT_TANK:
        if (slot->state == SEC_LOCK_OPENING || slot->state == SEC_LOCK_TRACKING) {
            return 1;
        }
        break;
    case CRAFT_N1_STARFIGHTER:
    case CRAFT_ROYAL_STARFIGHTER:
        if (slot->state == SEC_LOCK_OPENING || slot->state == SEC_LOCK_TRACKING) {
            return 1;
        }
        break;
    }
    return 0;
}

s32 hud_target_lock_raycast(TargetVec3f *impact_out, TargetCraftMotion *craft_motion, TargetVec3f *start_pos) {
    TargetHit hit;
    TargetVec3f cur_pos;
    TargetVec3f next_pos;
    TargetVec3f vel;
    TargetVec3f delta;
    f32 sim_time;

    cur_pos = *start_pos;
    vel.x = craft_motion->dir.x * 200.0f + craft_motion->vel.x;
    vel.y = craft_motion->dir.y * 200.0f + craft_motion->vel.y;
    vel.z = craft_motion->dir.z * 200.0f + craft_motion->vel.z;

    for (sim_time = 0.0f; sim_time < 5.0f; sim_time += 0.1f) {
        next_pos.x = cur_pos.x + vel.x * 0.1f;
        next_pos.y = cur_pos.y + vel.y * 0.1f;
        next_pos.z = cur_pos.z + vel.z * 0.1f;
        vel.y += 9.6f;
        delta.x = next_pos.x - cur_pos.x;
        delta.y = next_pos.y - cur_pos.y;
        delta.z = next_pos.z - cur_pos.z;
        if (in_bounds(&cur_pos) && terrain_raycast(&cur_pos, &delta, &hit, INVALID_IDX_U8) != 0) {
            *impact_out = hit.hitPos;
            return 1;
        }
        cur_pos = next_pos;
    }
    return 0;
}

s32 hud_target_update(u8 player_idx, f32 dt, TargetCraftAim *craft_aim, s32 fire_pressed, s32 *locked_actor_out) {

    TargetVec3Pad lock_pos;
    u8 target_kind;
    s32 fired;
    TargetWeaponSlot *slot;
    s32 trigger_held;
    s32 disabled;

    fired = 0;
    slot = &g_hud_target_entries.weapon_slots[player_idx];
    trigger_held = fire_pressed & TARGET_U8_MASK;
    slot->team = (g_game_ctx.flags >> 4) & 1;
    if (has_flag(F5_PTR_GET(((TargetCraftMgr *)g_player_craft_mgr)->craft_ctx, TargetCraftState)->flags, TARGET_CRAFT_FLAG_NO_HUD)) {
        slot->team = 0;
    }
    disabled = 0;
    slot->ammo = F5_PTR_GET(F5_PTR_GET(((TargetCraftMgr *)g_player_craft_mgr)->craft_ctx, TargetCraftState)->sub, TargetCraftPilotState)->ammo;
    if (hud_target_check_flag(&g_pad_slots) != 0.0f || slot->ammo == 0) {
        disabled = 1;
    }
    if (slot->type == SEC_WPN_BOMB) {
        if (is_weapon_active(0)) {
            camera_enter_alt_chase_mode(0, ((TargetCraftMgr *)g_player_craft_mgr)->camera_mode);
        } else {
            camera_exit_alt_chase_mode(0);
        }
    }
    switch (slot->type) {
    case CRAFT_FLASH_SPEEDER:
    case CRAFT_AAT_TANK:
        switch (slot->state) {
        case SEC_LOCK_IDLE:
            if (trigger_held != 0) {
                if (slot->ammo != 0 && disabled == 0) {
                    slot->state = SEC_LOCK_OPENING;
                    slot->charge = 0;
                    slot->burst_state = 0;
                    slot->hold_time = 0.0f;
                    slot->timer = 0.5f;
                } else {
                    sound_play_2d_weapon_sfx(TARGET_SFX_PAN_CENTER, TARGET_SFX_EMPTY_CLICK);
                    slot->state = SEC_LOCK_EMPTY_WAIT;
                }
            }
            break;
        case SEC_LOCK_OPENING:
            if (disabled == 0) {
                slot->hold_time += dt;
                slot->timer -= dt;
                if (slot->timer > 0.0f) {
                    slot->charge = 0xBE - (u32)(2.0f * (slot->timer * 190.0f));
                    if (slot->fire_state == 0) {
                        if (trigger_held != 0) {
                            if (slot->burst_state != 0) {
                                slot->burst_state = 0;
                                if (slot->hold_time < 0.42f) {
                                    fired = 1;
                                    slot->flags_b = 1;
                                }
                                goto abort_open_1;
                            }
                        } else {
                            slot->burst_state = 1;
                        }
                    } else if (trigger_held == 0) {
                        slot->burst_state = 1;
                        goto abort_open_1;
                    }
                } else {
                    slot->charge = 0xBE;
                    slot->state = SEC_LOCK_TRACKING;
                    slot->target_id = INVALID_IDX_U16;
                    slot->locked = 0;
                    slot->target_id_alt = INVALID_IDX_U16;
                }
            } else {
abort_open_1:
                slot->state = SEC_LOCK_CLOSING;
                slot->timer = 0.5f - slot->timer;
            }
            break;
        case SEC_LOCK_TRACKING:
            if (disabled != 0) {
                slot->target_id = INVALID_IDX_U16;
                slot->locked = 0;
                slot->state = SEC_LOCK_CLOSING;
                slot->timer = 0.5f;
            } else {
                s32 found = hud_target_raycast(craft_aim, slot->target_id, &lock_pos.v, slot, &target_kind, dt);
                if (slot->locked == 0) {
                    if (found != INVALID_IDX_U16 && found == slot->target_id) {
                        slot->lock_timer -= dt;
                        if (slot->lock_timer < 0.0f) {
                            slot->locked = 1;
                            slot->lock_pos = lock_pos.v;
                            slot->lock_timer = 2.5f;
                            if (target_kind >= 4) {
                                sound_play_2d_weapon_sfx(TARGET_SFX_PAN_CENTER, TARGET_SFX_LOCK_GROUND);
                            } else {
                                sound_play_2d_weapon_sfx(TARGET_SFX_PAN_CENTER, TARGET_SFX_LOCK_AIR);
                            }
                        }
                    } else {
                        slot->target_id = found;
                        slot->lock_timer = 0.8f;
                    }
                } else {
                    if (found != slot->target_id) {
                        slot->lock_timer -= dt;
                        if (slot->lock_timer >= 0.0f) {
                            TargetActorEntry *tgt = actor_get_entry(slot->target_id);
                            if (tgt != NULL) {
                                if (F5_PTR_GET(tgt->sub, void) != NULL) {
                                    TargetVec3f *dst = &slot->lock_pos;
                                    *dst = *hob_inst_get_bounds(F5_PTR_GET(tgt->sub, void));
                                } else {
                                    slot->lock_pos = *F5_PTR_GET(tgt->world_pos, TargetVec3f);
                                }
                            }
                        } else {
                            slot->locked = 0;
                            slot->target_id = INVALID_IDX_U16;
                        }
                    } else {
                        slot->lock_pos = lock_pos.v;
                        slot->lock_timer = 2.5f;
                    }
                }
                if (slot->fire_state == 0) {
                    if (trigger_held == 0) {
                        slot->burst_state = 1;
                        break;
                    }
                    if (slot->burst_state == 0) {
                        break;
                    }
                    slot->burst_state = 0;
                } else if (trigger_held != 0) {
                    break;
                }
                if (slot->locked != 0) {
                    fired = 1;
                    *locked_actor_out = slot->target_id;
                }
                slot->target_id = INVALID_IDX_U16;
                slot->locked = 0;
                slot->state = SEC_LOCK_CLOSING;
                slot->timer = 0.5f;
            }
            break;
        case SEC_LOCK_CLOSING:
            slot->timer -= dt;
            if (slot->timer > 0.0f) {
                slot->charge = (u32)(2.0f * (slot->timer * 190.0f));
                if (disabled == 0) {
                    if (slot->fire_state == 0) {
                        if (trigger_held == 0) {
                            slot->burst_state = 1;
                            break;
                        }
                        if (slot->burst_state == 0) {
                            break;
                        }
                        slot->burst_state = 0;
                    } else if (trigger_held == 0) {
                        break;
                    }
                    if (slot->ammo != 0) {
                        slot->state = SEC_LOCK_OPENING;
                        slot->timer = 0.5f;
                    }
                }
            } else {
                slot->charge = 0;
                slot->state = SEC_LOCK_IDLE;
            }
            break;
        case SEC_LOCK_EMPTY_WAIT:
            if (trigger_held == 0) {
                slot->state = SEC_LOCK_IDLE;
            }
            break;
        }
        break;
    case CRAFT_N1_STARFIGHTER:
    case CRAFT_ROYAL_STARFIGHTER:
        switch (slot->state) {
        case SEC_LOCK_IDLE:
            if (trigger_held != 0) {
                if (slot->ammo != 0 && disabled == 0) {
                    if (craft_aim->scale > 0.0f) {
                        slot->state = SEC_LOCK_OPENING;
                        slot->charge = 0;
                        slot->burst_state = 0;
                        slot->timer = 0.5f;
                    }
                } else {
                    sound_play_2d_weapon_sfx(TARGET_SFX_PAN_CENTER, TARGET_SFX_EMPTY_CLICK);
                    slot->state = SEC_LOCK_EMPTY_WAIT;
                }
            }
            break;
        case SEC_LOCK_OPENING:
            if (disabled == 0) {
                slot->timer -= dt;
                if (slot->timer > 0.0f) {
                    slot->charge = 0xC8 - (u32)(2.0f * (slot->timer * 200.0f));
                } else {
                    slot->charge = 0xC8;
                    slot->state = SEC_LOCK_TRACKING;
                }
                if (slot->type == SEC_WPN_CLUSTER_BOMB) {
                    slot->lock_result = hud_target_lock_raycast(&slot->lock_pos, craft_aim, craft_aim);
                } else {
                    slot->lock_result = hud_target_weapon_raycast(&slot->lock_pos, craft_aim, craft_aim);
                }
                if (slot->fire_state == 0) {
                    if (trigger_held == 0) {
                        slot->burst_state = 1;
                    } else if (slot->burst_state != 0) {
                        slot->burst_state = 0;
                        fired = 1;
                        goto abort_open_2;
                    }
                } else if (trigger_held == 0) {
                    fired = 1;
                    goto abort_open_2;
                }
                if (craft_aim->scale <= 0.0f) {
                    goto abort_open_2;
                }
            } else {
abort_open_2:
                slot->state = SEC_LOCK_CLOSING;
                slot->timer = 0.5f - slot->timer;
            }
            break;
        case SEC_LOCK_TRACKING:
            if (slot->type == SEC_WPN_CLUSTER_BOMB) {
                slot->lock_result = hud_target_lock_raycast(&slot->lock_pos, craft_aim, craft_aim);
            } else {
                slot->lock_result = hud_target_weapon_raycast(&slot->lock_pos, craft_aim, craft_aim);
            }
            if (disabled == 0) {
                if (slot->fire_state != 0) {
                    if (trigger_held == 0) {
                        fired = 1;
                        goto close_bomb;
                    }
                } else {
                    if (trigger_held != 0) {
                        if (slot->burst_state != 0) {
                            slot->burst_state = 0;
                            fired = 1;
                            goto close_bomb;
                        }
                    } else {
                        slot->burst_state = 1;
                    }
                }
                if (craft_aim->scale <= 0.0f) {
                    goto close_bomb;
                }
            } else {
close_bomb:
                if (F5_PTR_GET(((TargetCraftMgr *)g_player_craft_mgr)->craft_ctx, TargetCraftState)->state == 8 && F5_PTR_GET(F5_PTR_GET(((TargetCraftMgr *)g_player_craft_mgr)->craft_ctx, TargetCraftState)->sub, TargetCraftPilotState)->timer < 0.1f && slot->ammo >= 2 && disabled == 0) {
                    slot->burst_state = 0;
                } else {
                    slot->state = SEC_LOCK_CLOSING;
                    slot->timer = 0.5f;
                }
            }
            break;
        case SEC_LOCK_CLOSING:
            slot->timer -= dt;
            if (slot->timer > 0.0f) {
                slot->charge = (u32)(2.0f * (slot->timer * 200.0f));
            } else {
                slot->charge = 0;
                if (trigger_held != 0) {
                    slot->state = SEC_LOCK_EMPTY_WAIT;
                } else {
                    slot->state = SEC_LOCK_IDLE;
                }
            }
            if (slot->type == SEC_WPN_CLUSTER_BOMB) {
                slot->lock_result = hud_target_lock_raycast(&slot->lock_pos, craft_aim, craft_aim);
            } else {
                slot->lock_result = hud_target_weapon_raycast(&slot->lock_pos, craft_aim, craft_aim);
            }
            if (disabled == 0 && slot->ammo != 0 && craft_aim->scale > 0.0f) {
                if (slot->fire_state == 0) {
                    if (trigger_held == 0) {
                        slot->burst_state = 1;
                        break;
                    }
                    if (slot->burst_state == 0) {
                        break;
                    }
                    slot->burst_state = 0;
                } else if (trigger_held == 0) {
                    break;
                }
                slot->state = SEC_LOCK_OPENING;
                slot->timer = 0.5f;
            }
            break;
        case SEC_LOCK_EMPTY_WAIT:
            if (trigger_held == 0) {
                slot->state = SEC_LOCK_IDLE;
            }
            break;
        }
        break;
    case CRAFT_GIAN_SPEEDER:
    case CRAFT_TF_GUNBOAT:
    case CRAFT_NABOO_BOMBER:
    case CRAFT_SWAMP_SPEEDER:
        switch (slot->state) {
        case SEC_TRIG_IDLE:
            if (trigger_held != 0) {
                if (slot->ammo != 0) {
                    fired = 1;
                } else {
                    sound_play_2d_weapon_sfx(TARGET_SFX_PAN_CENTER, TARGET_SFX_EMPTY_CLICK);
                }
                slot->state = SEC_TRIG_HELD;
            }
            break;
        case SEC_TRIG_HELD:
            if (trigger_held == 0) {
                slot->state = SEC_TRIG_IDLE;
            }
            break;
        }
        break;
    case CRAFT_STAP:
        switch (slot->state) {
        case SEC_CHARGE_IDLE:
            if (trigger_held != 0) {
                if (slot->ammo != 0) {
                    slot->state = SEC_CHARGE_HOLDING;
                    slot->charge_time = 0.0f;
                    sound_emitter_start_actor(slot->sfx_handle, craft_aim, &craft_aim->world_pos, TARGET_SFX_STAP_CHARGE);
                    sndFXPitchbend(sndEmitterVoiceID(slot->sfx_handle), 0);
                    slot->sfx_playing = 1;
                } else {
                    sound_play_2d_weapon_sfx(TARGET_SFX_PAN_CENTER, TARGET_SFX_EMPTY_CLICK);
                    slot->state = SEC_CHARGE_EMPTY_WAIT;
                }
            }
            break;
        case SEC_CHARGE_HOLDING: {
            f32 pitch;
            slot->charge_time += dt;
            pitch = (slot->charge_time / 3.0f) + 0.1f;
            if (pitch > 1.0f) {
                pitch = 1.0f;
            }
            if (trigger_held == 0) {
                sndRemoveEmitter(slot->sfx_handle);
                slot->sfx_playing = 0;
                slot->state = SEC_CHARGE_IDLE;
                if (slot->charge_time > 0.0f) {
                    fired = 1;
                }
            } else if (slot->sfx_playing != 0) {
                sound_emitter_update_actor(slot->sfx_handle, craft_aim, &craft_aim->world_pos, TARGET_SFX_STAP_CHARGE);
                sndFXPitchbend(sndEmitterVoiceID(slot->sfx_handle), (u32)(pitch * 10240.0f));
            }
            break;
        }
        case SEC_CHARGE_EMPTY_WAIT:
            if (trigger_held == 0) {
                slot->state = SEC_CHARGE_IDLE;
            }
            break;
        }
        break;
    }
    if (slot->ammo != INVALID_IDX_U8 && fired != 0 && slot->ammo != 0) {
        slot->ammo--;
    }
    return fired;
}

static __inline__ f32 calc_cot(f32 fov) {
    f32 ang = fov * TARGET_HALF_DEG2RAD;
    return __cosf(ang) / __sinf(ang);
}

static __inline__ f32 clamp_1_5(f32 x) {
    if (x < 1.0f) {
        return 1.0f;
    }
    if (x > 5.0f) {
        return 5.0f;
    }
    return x;
}

static __inline__ void link_sprite(Camera *cam, ReticleSprite *spr) {
    void *prev = F5_PTR_GET(cam->list, void);
    F5_PTR_SET(cam->list, void, spr);
    F5_PTR_SET(spr->next, void, prev);
}

static __inline__ s32 check_cond(u8 type, u8 active) {
    s32 is_bomb = 0;
    if (type == SEC_WPN_BOMB || type == SEC_WPN_CLUSTER_BOMB) {
        if (active != 0) {
            is_bomb = 1;
        }
    }
    return (u8)is_bomb;
}

void hud_target_reticle_update(u8 player_idx, F5_PTR_CELL(Camera) *cam_ptr, AimPose *pose) {

    TargetVec3f pts[5];
    TargetVec3f64 view_pos;
    TargetReticleEntry *entry;
    f32 scale;
    f32 sx;
    f32 sy;
    f32 ang;
    f32 cot;
    u32 pt_idx;
    TargetPlayerObj *player = F5_PTR_GET(((GameState *)g_player_craft_mgr)->player, TargetPlayerObj);

    if (has_flag(player->flags, TARGET_CRAFT_FLAG_NO_HUD) || has_flag(player->flags, TARGET_CRAFT_FLAG_CUTSCENE)) {
        return;
    }
    if (g_mission_flags & MISSION_FLAG_HUD_HIDDEN) {
        return;
    }

    entry = &g_hud_target_entries.reticle_slots[player_idx];
    scale = 2.0f;
    sx = (f32)F5_PTR_GET(*cam_ptr, Camera)->w / 320.0f;
    sy = (f32)F5_PTR_GET(*cam_ptr, Camera)->h / 240.0f;

    {
        f32 nearScale = 1.0f;

        if (player->state == 7) {
            scale = 3.2f;
        } else if (player->state == 11 || player->state == 6 || player->state == 4) {
            scale *= 1.5f;
        }

        if (entry->team != 0) {
            f32 zero = 0.0f;
            f32 dx = pose->dir.x;
            f32 dy = pose->dir.y;
            f32 dz = pose->dir.z;
            f32 near_x = (dx * 16.0f) * nearScale;
            f32 near_y = (dy * 16.0f) * nearScale;
            f32 near_z = (dz * 16.0f) * nearScale;
            f32 far_x = (dx * 48.0f) * scale;
            f32 far_y = (dy * 48.0f) * scale;
            f32 far_z = (dz * 48.0f) * scale;
            f32 bx = pose->origin.x + zero;
            f32 by = pose->origin.y + zero;
            f32 bz = pose->origin.z + zero;

            view_pos.v.z = zero;
            view_pos.v.y = zero;
            view_pos.v.x = zero;

            pts[0].x = bx + near_x;
            pts[0].y = by + near_y;
            pts[0].z = bz + near_z;
            pts[1].x = bx + far_x;
            pts[1].y = by + far_y;
            pts[1].z = bz + far_z;

            ang = F5_PTR_GET(*cam_ptr, Camera)->fov * TARGET_HALF_DEG2RAD;
            cot = __cosf(ang) / __sinf(ang);
            for (pt_idx = 0; pt_idx < 2; pt_idx++) {
                mtx34_transform_point(&F5_PTR_GET(*cam_ptr, Camera)->mat, &pts[pt_idx], &view_pos.v);
                pts[pt_idx].x = ((view_pos.v.x * cot) / view_pos.v.z) * 0.75f;
                pts[pt_idx].y = (view_pos.v.y * cot) / view_pos.v.z;
                pts[pt_idx].z = view_pos.v.z;
            }

            if (!(F5_PTR_GET(((GameState *)g_player_craft_mgr)->player, TargetPlayerObj)->flags & TARGET_CRAFT_FLAG_HIDE_NEAR_RET)) {
                Camera *cam = F5_PTR_GET(*cam_ptr, Camera);
                s16 w = cam->w;
                s16 h = cam->h;
                u8 lock_alpha = entry->alpha;
                u8 show_reticle = entry->team;
                u8 active = entry->active;
                u8 type = entry->type;
                s32 is_active = (active != 0);
                s32 is_bomb_active;
                Color4u8 *col;
                f32 alphaScale;

                entry->sprites[0].x = ((f32)(w / 2) * pts[0].x) - (sx * 16.0f);
                entry->sprites[0].y = ((f32)(h / 2) * pts[0].y) - (sy * 16.0f);
                entry->sprites[0].sx = (f32)w * 0.003125f;
                entry->sprites[0].sy = (f32)h * 0.004166667f;

                is_bomb_active = check_cond(type, active);
                col = &entry->sprites[0].col;
                alphaScale = entry->alpha_scale;
                if (show_reticle != 0) {
                    if (is_bomb_active) {
                        col->r = 0x56;
                        col->g = 0x91;
                        col->b = 0xFB;
                        col->a = (u8)(u32)((1.0f - (f32)lock_alpha / 200.0f) * 200.0f);
                    } else if (is_active) {
                        col->r = 0x56;
                        col->g = 0x91;
                        col->b = 0xFB;
                        col->a = (u8)(u32)((1.0f - (f32)lock_alpha / 190.0f) * 200.0f);
                    } else {
                        col->r = 0x56;
                        col->g = 0x91;
                        col->b = 0xFB;
                        col->a = 0xC8;
                    }
                }
                col->a = (u8)(u32)((f32)col->a * alphaScale);
                link_sprite(F5_PTR_GET(*cam_ptr, Camera), &entry->sprites[0]);
            }

            {
                Camera *cam = F5_PTR_GET(*cam_ptr, Camera);
                s16 w = cam->w;
                s16 h = cam->h;
                u8 active = entry->active;
                u8 lock_alpha = entry->alpha;
                s32 is_active = (active != 0);
                u8 type = entry->type;
                u8 show_reticle = entry->team;
                s32 is_bomb_active;
                Color4u8 *col;
                f32 alphaScale;

                entry->sprites[1].x = ((f32)(w / 2) * pts[1].x) - (sx * 8.0f);
                entry->sprites[1].y = ((f32)(h / 2) * pts[1].y) - (sy * 8.0f);
                entry->sprites[1].sx = (f32)w * 0.003125f;
                entry->sprites[1].sy = (f32)h * 0.004166667f;

                is_bomb_active = check_cond(type, active);
                col = &entry->sprites[1].col;
                alphaScale = entry->alpha_scale;
                if (show_reticle != 0) {
                    if (is_bomb_active) {
                        col->r = 0x56;
                        col->g = 0x91;
                        col->b = 0xFB;
                        col->a = (u8)(u32)((1.0f - (f32)lock_alpha / 200.0f) * 200.0f);
                    } else if (is_active) {
                        col->r = 0x56;
                        col->g = 0x91;
                        col->b = 0xFB;
                        col->a = (u8)(u32)((1.0f - (f32)lock_alpha / 190.0f) * 200.0f);
                    } else {
                        col->r = 0x56;
                        col->g = 0x91;
                        col->b = 0xFB;
                        col->a = 0xC8;
                    }
                }
                col->a = (u8)(u32)((f32)col->a * alphaScale);
                link_sprite(F5_PTR_GET(*cam_ptr, Camera), &entry->sprites[1]);
            }
        }

        switch (entry->type) {
        case CRAFT_FLASH_SPEEDER:
        case CRAFT_AAT_TANK:
        case CRAFT_ROYAL_STARFIGHTER:
            if (entry->active != 0) {
                f32 dx = pose->dir.x;
                f32 dy = pose->dir.y;
                f32 dz = pose->dir.z;
                f32 near_x = (dx * 16.0f) * nearScale;
                f32 near_y = (dy * 16.0f) * nearScale;
                f32 near_z = (dz * 16.0f) * nearScale;
                f32 far_x = (dx * 48.0f) * scale;
                f32 far_y = (dy * 48.0f) * scale;
                f32 far_z = (dz * 48.0f) * scale;
                Camera *cam;

                pts[0].x = pose->origin.x + near_x;
                pts[0].y = pose->origin.y + near_y;
                pts[0].z = pose->origin.z + near_z;
                pts[1].x = pose->origin.x + far_x;
                pts[1].y = pose->origin.y + far_y;
                pts[1].z = pose->origin.z + far_z;

                ang = F5_PTR_GET(*cam_ptr, Camera)->fov * TARGET_HALF_DEG2RAD;
                cot = __cosf(ang) / __sinf(ang);
                for (pt_idx = 0; pt_idx < 2; pt_idx++) {
                    mtx34_transform_point(&F5_PTR_GET(*cam_ptr, Camera)->mat, &pts[pt_idx], &view_pos.v);
                    pts[pt_idx].x = ((view_pos.v.x * cot) / view_pos.v.z) * 0.75f;
                    pts[pt_idx].y = (view_pos.v.y * cot) / view_pos.v.z;
                    pts[pt_idx].z = view_pos.v.z;
                }

                {
                    Camera *cam0 = F5_PTR_GET(*cam_ptr, Camera);
                    s16 w0 = cam0->w;
                    s16 h0 = cam0->h;
                    entry->sprites[8].x = ((f32)(w0 / 2) * pts[0].x) - (sx * 16.0f);
                    entry->sprites[8].y = ((f32)(h0 / 2) * pts[0].y) - (sy * 16.0f);
                    entry->sprites[8].sx = (f32)w0 * 0.003125f;
                    entry->sprites[8].sy = (f32)h0 * 0.004166667f;
                }
                entry->sprites[8].col.a = (u8)(u32)((f32)entry->alpha * entry->alpha_scale);

                {
                    Camera *cam1 = F5_PTR_GET(*cam_ptr, Camera);
                    void *prev8 = F5_PTR_GET(cam1->list, void);
                    s16 w1 = cam1->w;
                    s16 h1 = cam1->h;
                    entry->sprites[9].x = ((f32)(w1 / 2) * pts[1].x) - (sx * 8.0f);
                    entry->sprites[9].y = ((f32)(h1 / 2) * pts[1].y) - (sy * 8.0f);
                    entry->sprites[9].sx = (f32)w1 * 0.003125f;
                    entry->sprites[9].sy = (f32)h1 * 0.004166667f;
                    F5_PTR_SET(cam1->list, void, &entry->sprites[8]);
                    entry->sprites[9].col.a = entry->sprites[8].col.a;
                    link_sprite(F5_PTR_GET(*cam_ptr, Camera), &entry->sprites[9]);
                    F5_PTR_SET(entry->sprites[8].next, void, prev8);
                }

                if (entry->flags_a != 0) {
                    if (actor_get_entry(entry->actor_id) != 0) {
                        pts[0] = entry->target_pos;
                        ang = F5_PTR_GET(*cam_ptr, Camera)->fov * TARGET_HALF_DEG2RAD;
                        cot = __cosf(ang) / __sinf(ang);
                        mtx34_transform_point(&F5_PTR_GET(*cam_ptr, Camera)->mat, &pts[0], &view_pos.v);
                        if (view_pos.v.z < 0.1f) {
                            entry->flags_a = 0;
                            entry->actor_id = INVALID_IDX_U16;
                        } else {
                            f32 px = ((view_pos.v.x * cot) / view_pos.v.z) * 0.75f;
                            f32 py = (view_pos.v.y * cot) / view_pos.v.z;
                            pts[0].z = view_pos.v.z;
                            pts[0].x = px;
                            pts[0].y = py;
#ifdef PC_PORT
                            /* PC_PORT: Scale horizontal lock-retention bound by widescreen aspect so
                             * targets visible in the left/right widescreen wings do not drop lock. */
                            if (fabsf(px) > 1.1f * pc_widescreen_aspect_scale() || fabsf(py) > 1.1f) {
#else
                            if (fabsf(px) > 1.1f || fabsf(py) > 1.1f) {
#endif
                                entry->flags_a = 0;
                                entry->actor_id = INVALID_IDX_U16;
                            } else {
                                ang = (cot * 3.0f) / view_pos.v.z;
                                ang = (ang < 1.0f) ? 1.0f : ((ang > 5.0f) ? 5.0f : ang);
                                {
                                    f32 scaleY;
                                    cam = F5_PTR_GET(*cam_ptr, Camera);
                                    scaleY = ang * (f32)cam->h;
                                    ang = ang * ((f32)cam->w / 320.0f);
                                    for (pt_idx = 0; pt_idx < 5; pt_idx++) {
                                        void *prev;
                                        entry->sprites[pt_idx + 3].x = (((f32)(cam->w / 2) * pts[0].x) + (k_hud_target_sprite_scale[pt_idx].x * ang)) - ((f32)k_hud_target_sprite_offsets[pt_idx].x * sx);
                                        entry->sprites[pt_idx + 3].y = (((f32)(cam->h / 2) * pts[0].y) + (k_hud_target_sprite_scale[pt_idx].y * (scaleY / 240.0f))) - ((f32)k_hud_target_sprite_offsets[pt_idx].y * sy);
                                        entry->sprites[pt_idx + 3].sx = (f32)cam->w * 0.003125f;
                                        entry->sprites[pt_idx + 3].sy = (f32)cam->h * 0.004166667f;
                                        prev = F5_PTR_GET(F5_PTR_GET(*cam_ptr, Camera)->list, void);
                                        F5_PTR_SET(F5_PTR_GET(*cam_ptr, Camera)->list, void, &entry->sprites[pt_idx + 3]);
                                        F5_PTR_SET(entry->sprites[pt_idx + 3].next, void, prev);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            break;
        case CRAFT_N1_STARFIGHTER:
            if (entry->active != 0 && entry->lock_result != 0) {
                Camera *cam;

                ang = F5_PTR_GET(*cam_ptr, Camera)->fov * TARGET_HALF_DEG2RAD;
                cot = __cosf(ang) / __sinf(ang);

                mtx34_transform_point(&F5_PTR_GET(*cam_ptr, Camera)->mat, &entry->target_pos, &pts[0]);
                cam = F5_PTR_GET(*cam_ptr, Camera);
                if (cam->near_z < pts[0].z && pts[0].z < cam->far_z) {
                    f32 px = ((pts[0].x * cot) / pts[0].z) * 0.75f;
                    f32 py = (pts[0].y * cot) / pts[0].z;
                    pts[0].x = px;
                    pts[0].y = py;
                    if (fabsf(px) < 1.1f && fabsf(py) < 1.1f) {
                        s16 w = cam->w;
                        s16 h = cam->h;
                        entry->sprites[2].x = ((f32)(w / 2) * px) - (sx * 10.0f);
                        entry->sprites[2].y = ((f32)(h / 2) * py) - (sy * 10.0f);
                        entry->sprites[2].sx = (f32)w * 0.003125f;
                        entry->sprites[2].sy = (f32)h * 0.004166667f;
                        entry->sprites[2].col.a = entry->alpha;
                        link_sprite(F5_PTR_GET(*cam_ptr, Camera), &entry->sprites[2]);
                    }
                }
            }
            break;
        }
    }
}

s32 hud_target_fire(u8 player_idx, void *owner_actor, TargetPose *origin_pose, TargetPose *fire_pose, s32 weapon_type, s32 target_actor_id) {

    TargetHomingCmd homing_cmd;
    TargetVec3f64 scaled_dims;
    TargetVec3f64 base_dims;
    s32 proj_actor_id = INVALID_IDX_U16;
    f32 speedScale = 1.0f;
    f32 dmgScale;

    if (g_is_indoor_sector_level == 0) {
        if (g_has_heightmap_terrain == 0) {
            speedScale = 28.0f / 15.0f;
        }
    } else if (F5_PTR_GET(((TargetCraftMgr *)g_player_craft_mgr)->craft_ctx, TargetCraftState)->state == 3) {
        speedScale = 0.5f;
    }

    dmgScale = k_hud_target_damage_scale_by_state[F5_PTR_GET(((TargetCraftMgr *)g_player_craft_mgr)->craft_ctx, TargetCraftState)->state];

    switch (weapon_type) {
    case SEC_WPN_SEEKER_TORPEDO:
    case SEC_WPN_SEEKER_MISSILE:
        if (g_hud_target_entries.fire_slots[player_idx].flags_b != 0) {
            g_hud_target_entries.fire_slots[player_idx].flags_b = 0;
            goto fire_dumbfire;
        }
        if (weapon_type == SEC_WPN_SEEKER_TORPEDO) {
            proj_actor_id = weapon_fire_projectile(PROJ_PROTON_TORPEDO, owner_actor, fire_pose, &k_hud_target_projectile_origin, 1, speedScale * 240.0f, k_hud_target_weapon9_damage_alt_table[g_hud_target_entries.fire_slots[player_idx].weapon] * dmgScale);
            homing_cmd.scale = k_hud_target_weapon9_scale_table[g_hud_target_entries.fire_slots[player_idx].weapon];
            homing_cmd.scale2 = k_hud_target_weapon9_scale2_table[g_hud_target_entries.fire_slots[player_idx].weapon];
        } else {
            proj_actor_id = weapon_fire_projectile(PROJ_CONCUSSION_MISSILE, owner_actor, fire_pose, &k_hud_target_projectile_origin, 1, speedScale * 240.0f, k_hud_target_weapon11_damage_alt_table[g_hud_target_entries.fire_slots[player_idx].weapon] * dmgScale);
            homing_cmd.scale = k_hud_target_weapon11_scale_table[g_hud_target_entries.fire_slots[player_idx].weapon];
            homing_cmd.scale2 = k_hud_target_weapon11_scale2_table[g_hud_target_entries.fire_slots[player_idx].weapon];
        }
        homing_cmd.type = PROJ_CMD_SET_HOMING;
        homing_cmd.flags = 0;
        homing_cmd.flags2 = 0;
        homing_cmd.team = target_actor_id;
        homing_cmd.render_state = 10.0f;
        homing_cmd.scale *= speedScale;
        actor_send_msg(proj_actor_id, ACTOR_MSG_CUSTOM_CMD, &homing_cmd);
        if (weapon_type == SEC_WPN_SEEKER_TORPEDO) {
            sound_play_3d_weapon_sfx(origin_pose, TARGET_SFX_TORPEDO_FIRE);
        } else {
            sound_play_3d_weapon_sfx(origin_pose, TARGET_SFX_MISSILE_FIRE);
        }
        break;
    case SEC_WPN_BOMB:
        fire_pose->world_pos.x = origin_pose->dir.x * 50.0f + origin_pose->world_pos.x;
        fire_pose->world_pos.y = origin_pose->dir.y * 50.0f + origin_pose->world_pos.y + 2.0f;
        fire_pose->world_pos.z = origin_pose->dir.z * 50.0f + origin_pose->world_pos.z;
        proj_actor_id = weapon_fire_projectile(PROJ_PROTON_BOMB, owner_actor, fire_pose, &k_hud_target_projectile_origin_a, 0, speedScale * 0.0f, k_hud_target_weapon7_damage_table[g_hud_target_entries.fire_slots[player_idx].weapon] * dmgScale);
        sound_play_3d_weapon_sfx(origin_pose, TARGET_SFX_BOMB_DROP);
        break;
    case SEC_WPN_TORPEDO:
    case SEC_WPN_MISSILE:
    case SEC_WPN_CLUSTER_BOMB:
    fire_dumbfire:
        if (weapon_type == SEC_WPN_TORPEDO) {
            proj_actor_id = weapon_fire_projectile(PROJ_PROTON_TORPEDO, owner_actor, fire_pose, &k_hud_target_projectile_origin, 1, k_hud_target_weapon9_speed_table[g_hud_target_entries.fire_slots[player_idx].weapon] * speedScale, k_hud_target_weapon9_damage_table[g_hud_target_entries.fire_slots[player_idx].weapon] * dmgScale);
            sound_play_3d_weapon_sfx(origin_pose, TARGET_SFX_TORPEDO_FIRE);
        } else {
            if (weapon_type == SEC_WPN_CLUSTER_BOMB) {
                fire_pose->world_pos.x = fire_pose->dir.x * 200.0f + origin_pose->world_pos.x;
                fire_pose->world_pos.y = fire_pose->dir.y * 200.0f + origin_pose->world_pos.y;
                fire_pose->world_pos.z = fire_pose->dir.z * 200.0f + origin_pose->world_pos.z;
                proj_actor_id = weapon_fire_projectile(PROJ_CLUSTER_BOMB, owner_actor, fire_pose, &k_hud_target_projectile_origin_b, 1, 0.0f, k_hud_target_weapon13_damage_table[g_hud_target_entries.fire_slots[player_idx].weapon]);
            } else {
                proj_actor_id = weapon_fire_projectile(PROJ_CONCUSSION_MISSILE, owner_actor, fire_pose, &k_hud_target_projectile_origin, 1, k_hud_target_weapon11_speed_table[g_hud_target_entries.fire_slots[player_idx].weapon] * speedScale, k_hud_target_weapon11_damage_table[g_hud_target_entries.fire_slots[player_idx].weapon] * dmgScale);
            }
            sound_play_3d_weapon_sfx(origin_pose, TARGET_SFX_MISSILE_FIRE);
        }
        break;
    case SEC_WPN_ION_PULSE:
    case SEC_WPN_ION_HOMING:
        proj_actor_id = weapon_fire_projectile(PROJ_ION_TORPEDO, owner_actor, fire_pose, &k_hud_target_projectile_origin, 1, k_hud_target_weapon12_speed_table[g_hud_target_entries.fire_slots[player_idx].weapon] * speedScale, k_hud_target_weapon12_damage_table[g_hud_target_entries.fire_slots[player_idx].weapon] * dmgScale);
        if (weapon_type == SEC_WPN_ION_HOMING) {
            homing_cmd.type = PROJ_CMD_SET_HOMING;
            actor_send_msg(proj_actor_id, ACTOR_MSG_CUSTOM_CMD, &homing_cmd);
        }
        sound_play_3d_weapon_sfx(origin_pose, TARGET_SFX_ION_FIRE);
        break;
    case SEC_WPN_STAP_CHARGE: {
        f32 spd;
        f32 scale;
        f32 clamped;
        f32 dmgMult;
        if (g_is_indoor_sector_level != 0) {
            base_dims.v.y = 0.5f;
            base_dims.v.x = 0.5f;
            base_dims.v.z = 35.0f;
            spd = 200.0f;
        } else {
            base_dims.v.y = 0.55f;
            base_dims.v.x = 0.55f;
            base_dims.v.z = 45.0f;
            spd = 300.0f;
        }
        if (F5_PTR_GET(((TargetCraftMgr *)g_player_craft_mgr)->craft_ctx, TargetCraftState)->state == 3) {
            scale = 0.5f;
        } else {
            scale = g_hud_target_entries.fire_slots[player_idx].charge_scale / 3.0f;
        }
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        clamped = scale;
        if (scale < 0.7f) {
            clamped = 0.7f;
        }
        scaled_dims.v = base_dims.v;
        scaled_dims.v.x *= clamped;
        scaled_dims.v.y *= clamped;
        scaled_dims.v.z *= clamped;
        dmgMult = scale + 0.1f;
        if (dmgMult > 1.0f) {
            dmgMult = 1.0f;
        }
        proj_actor_id = weapon_fire_projectile(PROJ_LASER_PLAYER_0, owner_actor, fire_pose, &scaled_dims.v, 1, spd, dmgMult * 20.0f * dmgScale);
        sound_play_3d_weapon_sfx(origin_pose, TARGET_SFX_STAP_RELEASE);
        break;
    }
    default:
        break;
    }
    return proj_actor_id;
}

s32 hud_target_weapon_select(s32 player_idx) {

    TargetSelectSlot *entry = &g_hud_target_entries.select_slots[player_idx];

    switch (entry->type) {
    case CRAFT_FLASH_SPEEDER:
    case CRAFT_AAT_TANK:
        if (entry->active == SEC_LOCK_OPENING || entry->active == SEC_LOCK_TRACKING) {
            return 1;
        }
        break;
    case CRAFT_N1_STARFIGHTER:
    case CRAFT_ROYAL_STARFIGHTER:
        if (entry->active == SEC_LOCK_OPENING || entry->active == SEC_LOCK_TRACKING) {
            return 1;
        }
        break;
    }
    return 0;
}

f32 hud_target_charge_scale(s32 player_idx) {

    f32 charge_ratio;

    if (g_hud_target_entries.reset_slots[player_idx].type != SEC_WPN_STAP_CHARGE) {
        return 0.0f;
    }
    if (g_hud_target_entries.reset_slots[player_idx].active == 0) {
        return 0.0f;
    }
    charge_ratio = g_hud_target_entries.reset_slots[player_idx].charge_scale / 3.0f;
    if (charge_ratio > 1.0f) {
        charge_ratio = 1.0f;
    }
    return charge_ratio;
}

void hud_target_entry_reset(void) {

    u8 player_idx;

    for (player_idx = 0; player_idx < TARGET_PLAYER_COUNT; player_idx++) {
        TargetResetSlot *slot = &g_hud_target_entries.reset_slots[player_idx];
        switch (slot->type) {
        case CRAFT_FLASH_SPEEDER:
        case CRAFT_AAT_TANK:
            slot->active = 0;
            slot->flags_a = 0;
            slot->flags_b = 0;
            break;
        case CRAFT_N1_STARFIGHTER:
        case CRAFT_ROYAL_STARFIGHTER:
            slot->active = 0;
            slot->flags_a = 0;
            slot->flags_b = 1;
            break;
        case CRAFT_STAP:
        case CRAFT_GIAN_SPEEDER:
        case CRAFT_TF_GUNBOAT:
            slot->active = 0;
            break;
        default:
            slot->active = 0;
            slot->flags_a = 0;
            break;
        }
        slot->alpha_scale = 1.0f;
    }
}

void hud_target_entry_update(void) {

    u8 player_idx;

    for (player_idx = 0; player_idx < TARGET_PLAYER_COUNT; player_idx++) {
        g_hud_target_entries.reset_slots[player_idx].team = g_hud_target_entries.reset_slots[player_idx].flags;
    }
}

void hud_target_emitter_cleanup(void) {

    u32 player_idx;

    for (player_idx = 0; player_idx < (u32)TARGET_PLAYER_COUNT; player_idx++) {
        if (g_hud_target_entries.emitter_array.emitters[player_idx].emitter_active != 0) {
            sndRemoveEmitter(&g_hud_target_entries.emitter_array.emitters[player_idx]);
        }
    }
}
