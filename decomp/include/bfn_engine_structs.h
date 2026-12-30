#ifndef BFN_ENGINE_STRUCTS_H
#define BFN_ENGINE_STRUCTS_H

/*
 * Canonical cross-TU Factor 5 / BFN64 overlay engine structs.
 * Shared across src/overlay/ so individual TUs do not duplicate sparse views
 * of core runtime objects (HOB models, actors, entity lists, player craft,
 * raycast hits, world/terrain headers, mission/game state, render context, UI).
 *
 * All guest pointer fields use F5_PTR_CELL / F5_FPTR_CELL for N64/LP64 safety.
 */

#include "types.h"
#include "ovl_types.h"
#include "f5_shared_types.h"

/* --------------------------------------------------------------------------
 * 64-byte padded math / stack-frame scratch types (complementing F5Vec3fPadded
 * and F5Vec4fPadded in f5_shared_types.h)
 * -------------------------------------------------------------------------- */

typedef struct F5Vec2fPadded {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ u8 pad_08[0x38];
} F5Vec2fPadded; /* sizeof == 0x40 */

typedef struct F5Mtx3x3Padded {
    /* 0x00 */ f32 m[3][3];
    /* 0x24 */ u8 pad_24[0x1C];
} F5Mtx3x3Padded; /* sizeof == 0x40 */

typedef struct F5Mtx3x4 {
    /* 0x00 */ f32 m[3][4];
} F5Mtx3x4; /* sizeof == 0x30 */

typedef struct F5Mtx4x3 {
    /* 0x00 */ f32 m[3][3];
    /* 0x24 */ Vec3f pos;
} F5Mtx4x3; /* sizeof == 0x30 */

/* --------------------------------------------------------------------------
 * HOB Model Definition & Instance
 * -------------------------------------------------------------------------- */

typedef struct BfnHobModelDef {
    /* 0x00 */ u8 name[0x10];
    /* 0x10 */ F5_PTR_CELL(void) root;
    /* 0x14 */ F5_PTR_CELL(void) geom;
    /* 0x18 */ F5_PTR_CELL(void) lods[5];
    /* 0x2C */ F5_PTR_CELL(void) bone_names;
    /* 0x30 */ F5_PTR_CELL(void) tags;
    /* 0x34 */ F5_PTR_CELL(u8) hardpoints;
    /* 0x38 */ f32 bounding_radius;
    /* 0x3C */ f32 model_scale;
    /* 0x40 */ F5_PTR_CELL(void) anim_extra;
    /* 0x44 */ u16 flags;
    /* 0x46 */ s16 state_idx;
    /* 0x48 */ u16 pad_48;
    /* 0x4A */ u16 ref_count;
    /* 0x4C */ u16 use_count;
    /* 0x4E */ u8 lod_count;
    /* 0x4F */ u8 fx_type;
    /* 0x50 */ f32 bound_radius;
    /* 0x54 */ f32 scale_z;
    /* 0x58 */ Vec3f bounds_center;
    /* 0x64 */ F5_PTR_CELL(void) clone_state;
    /* 0x68 */ Vec3f bbox_min;
    /* 0x74 */ Vec3f bbox_max;
} BfnHobModelDef; /* sizeof == 0x80 */

typedef struct BfnHobInst {
    /* 0x00 */ F5_PTR_CELL(BfnHobModelDef) def;
    /* 0x04 */ F5_PTR_CELL(void) lod_dists;
    /* 0x08 */ u16 flags;
    /* 0x0A */ u8 sub_state;
    /* 0x0B */ u8 alpha;
    /* 0x0C */ u8 lod;
    /* 0x0D */ u8 slot_id;
    /* 0x0E */ u16 sector_id;
    /* 0x10 */ F5_PTR_CELL(void) node_next;
    /* 0x14 */ F5_PTR_CELL(void) node_parent;
    /* 0x18 */ F5_PTR_CELL(void) node_child;
    /* 0x1C */ F5_PTR_CELL(u8) xform_data;
    /* 0x20 */ F5_PTR_CELL(void) active_sub;
    /* 0x24 */ f32 world_mtx[3][3];
    /* 0x48 */ Vec3f world_pos;
} BfnHobInst; /* sizeof == 0x54 */

/* --------------------------------------------------------------------------
 * Actor Task Entry & Global Entity Lists
 * -------------------------------------------------------------------------- */

typedef s32 (*BfnActorHandlerFn)(void *actor, u16 msg, s32 arg);

typedef struct BfnActorEntry {
    /* 0x00 */ F5_FPTR_CELL(BfnActorHandlerFn) fn;
    /* 0x04 */ F5_PTR_CELL(void) state;
    /* 0x08 */ F5_PTR_CELL(void) pose;
    /* 0x0C */ F5_PTR_CELL(BfnHobInst) model;
    /* 0x10 */ F5_PTR_CELL(void) ai_sub;
    /* 0x14 */ s32 id;
    /* 0x18 */ u16 flags;
    /* 0x1A */ u8 pad_1a[2];
    /* 0x1C */ u8 slot_idx;
    /* 0x1D */ u8 priority;
    /* 0x1E */ u8 lock_cnt;
    /* 0x1F */ u8 num_handles;
    /* 0x20 */ u32 handles[16];
} BfnActorEntry; /* sizeof == 0x60 */

typedef struct BfnEntityLists {
    /* 0x00 */ s32 list_player;
    /* 0x04 */ s32 list_enemy_a;
    /* 0x08 */ s32 list_slot2;
    /* 0x0C */ s32 list_slot3;
    /* 0x10 */ s32 list_ally_a;
    /* 0x14 */ s32 list_slot5;
    /* 0x18 */ s32 list_slot6;
    /* 0x1C */ s32 list_neutral_a;
    /* 0x20 */ s32 list_slot8;
    /* 0x24 */ s32 list_slot9;
    /* 0x28 */ s32 list_prop;
    /* 0x2C */ s32 list_player_proj;
    /* 0x30 */ s32 list_enemy_proj;
    /* 0x34 */ s32 list_hud_always;
    /* 0x38 */ s32 list_slot14;
    /* 0x3C */ s32 list_slot15;
    /* 0x40 */ s32 list_slot16;
    /* 0x44 */ s32 list_collidable;
    /* 0x48 */ s32 list_enemy_b;
    /* 0x4C */ s32 list_ally_b;
    /* 0x50 */ s32 list_neutral_b;
    /* 0x54 */ F5_PTR_CELL(void) ents;
} BfnEntityLists; /* sizeof == 0x58 */

/* --------------------------------------------------------------------------
 * Player Craft Slot & Manager
 * -------------------------------------------------------------------------- */

typedef struct BfnPlayerCraftSlot {
    /* 0x000 */ Vec3f vec0;
    /* 0x00C */ Vec3f vec_c;
    /* 0x018 */ Vec3f vec_18;
    /* 0x024 */ f32 step_dt;
    /* 0x028 */ u8 pad_28[0x44];
    /* 0x06C */ F5_PTR_CELL(void) state;
    /* 0x070 */ f32 min_speed;
    /* 0x074 */ u8 pad_74[0x74];
    /* 0x0E8 */ u16 max_ammo;
    /* 0x0EC */ f32 max_shield;
    /* 0x0F0 */ f32 shield_rate;
    /* 0x0F4 */ u8 pad_f4[4];
    /* 0x0F8 */ f32 hover_min;
    /* 0x0FC */ u8 pad_fc[0x14];
    /* 0x110 */ s32 secondary_weapon;
    /* 0x114 */ u8 pad_114[4];
    /* 0x118 */ u32 craft_type;
    /* 0x11C */ u8 pad_11c[4];
    /* 0x120 */ u32 flags;
} BfnPlayerCraftSlot; /* sizeof == 0x124 */

typedef struct BfnPlayerCraftMgr {
    /* 0x000 */ u8 pad_00[0x20];
    /* 0x020 */ f32 gravity;
    /* 0x024 */ f32 step_dt;
    /* 0x028 */ f32 prev_dt;
    /* 0x02C */ u8 ctrl[2][0x88];
    /* 0x13C */ f32 min_y;
    /* 0x140 */ f32 max_y;
    /* 0x144 */ s16 bonus_flags;
    /* 0x148 */ f32 stat_mults[2][12];
    /* 0x1A8 */ s32 active_flags[2];
    /* 0x1B0 */ F5_PTR_CELL(BfnPlayerCraftSlot) slots[2];
    /* 0x1B8 */ s32 actor_ids[2];
    /* 0x1C0 */ s32 lives[2];
} BfnPlayerCraftMgr; /* sizeof == 0x1C8 */

/* --------------------------------------------------------------------------
 * Mission Outcome & Global Game Context
 * -------------------------------------------------------------------------- */

typedef struct BfnMissionOutcome {
    /* 0x00 */ s32 succeeded;
    /* 0x04 */ u32 time;
    /* 0x08 */ s32 shots_fired;
    /* 0x0C */ s32 shots_hit;
    /* 0x10 */ u16 kills;
    /* 0x12 */ u8 accuracy;
    /* 0x13 */ u8 bonus;
    /* 0x14 */ s8 lives_remaining;
    /* 0x15 */ u8 perfect;
    /* 0x16 */ u8 pad_16;
    /* 0x17 */ u8 completed;
} BfnMissionOutcome; /* sizeof == 0x18 */

typedef struct BfnGameCtx {
    /* 0x00 */ u32 mode;
    /* 0x04 */ u32 flags;
    /* 0x08 */ u32 opt_flags2;
    /* 0x0C */ u8 gain_b[3];
    /* 0x0F */ u8 alt_mode_flag;
    /* 0x10 */ u8 paused;
    /* 0x11 */ s8 pak_write_latch;
    /* 0x12 */ u16 upgrades;
    /* 0x14 */ u8 name_code[4];
    /* 0x18 */ u8 level_medals[0x14];
    /* 0x2C */ u8 max_level;
    /* 0x2D */ u8 pad_2d[7];
    /* 0x34 */ u8 save_slot;
    /* 0x35 */ u8 selected_level;
    /* 0x36 */ u8 cur_pad;
    /* 0x37 */ u8 slot_uid;
} BfnGameCtx; /* sizeof == 0x38 */

/* --------------------------------------------------------------------------
 * Render Draw Context, Raycast Hit, World & Terrain Headers
 * -------------------------------------------------------------------------- */

typedef struct BfnRenderDrawCtx {
    /* 0x000 */ F5_PTR_CELL(void) view;
    /* 0x004 */ F5_PTR_CELL(void) cam;
    /* 0x008 */ F5_PTR_CELL(void) sky_list;
    /* 0x00C */ F5_PTR_CELL(void) space_list;
    /* 0x010 */ u8 pad_10[4];
    /* 0x014 */ F5_PTR_CELL(void) render_list;
    /* 0x018 */ u8 pad_18[4];
    /* 0x01C */ F5_PTR_CELL(void) radar_list;
    /* 0x020 */ u8 pad_20[0x240];
    /* 0x260 */ f32 dt;
} BfnRenderDrawCtx; /* sizeof == 0x264 */

typedef struct BfnRayHit {
    /* 0x00 */ s16 type;
    /* 0x02 */ u16 sub_id;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f normal;
    /* 0x1C */ f32 t;
    /* 0x20 */ f32 dist;
    /* 0x24 */ f32 volume;
    /* 0x28 */ F5_PTR_CELL(void) tag;
    /* 0x2C */ u16 vis_id;
    /* 0x2E */ u8 pad_2e[2];
    /* 0x30 */ s32 obj_id;
    /* 0x34 */ u8 pad_34[0x0C];
} BfnRayHit; /* sizeof == 0x40 */

typedef struct BfnWorldHeader {
    /* 0x00 */ u8 pad_00[0x04];
    /* 0x04 */ s32 vert_count;
    /* 0x08 */ u32 face_count;
    /* 0x0C */ s32 vert_off;
    /* 0x10 */ u16 pad_10;
    /* 0x12 */ u16 sector_count;
    /* 0x14 */ u16 tmat_count;
    /* 0x16 */ u8 pad_16[0x1A];
    /* 0x30 */ f32 fog_far;
    /* 0x34 */ Vec3f offset;
} BfnWorldHeader; /* sizeof == 0x40 */

typedef struct BfnWorldRef {
    /* 0x00 */ F5_PTR_CELL(BfnWorldHeader) hdr;
} BfnWorldRef; /* sizeof == 0x04 */

typedef struct BfnTerrainHeader {
    /* 0x00 */ u16 width;
    /* 0x02 */ u16 height;
    /* 0x04 */ u16 tiles_x;
    /* 0x06 */ u16 tiles_z;
    /* 0x08 */ u8 pad_08[6];
    /* 0x0E */ u16 has_lights;
    /* 0x10 */ Vec3f origin;
    /* 0x1C */ Vec3f scale;
    /* 0x28 */ u8 pad_28[0x28];
    /* 0x50 */ F5_PTR_CELL(s8) heights;
    /* 0x54 */ F5_PTR_CELL(void) tiles;
    /* 0x58 */ u8 pad_58[0x08];
    /* 0x60 */ F5_PTR_CELL(void) water;
} BfnTerrainHeader; /* sizeof == 0x64 */

typedef struct BfnTerrainState {
    /* 0x00 */ F5_PTR_CELL(BfnTerrainHeader) hdr;
    /* 0x04 */ u32 flags;
    /* 0x08 */ Vec3f inv_scale;
    /* 0x14 */ Vec3f neg_origin;
    /* 0x20 */ u8 pad_20[0x40];
    /* 0x60 */ F5_PTR_CELL(void) water;
    /* 0x64 */ s32 node_hdr;
    /* 0x68 */ s32 node_pad;
    /* 0x6C */ u32 rsp_flags;
    /* 0x70 */ u8 pad_70[0xF0];
} BfnTerrainState; /* sizeof == 0x160 */

/* --------------------------------------------------------------------------
 * UI / Font Shared Types
 * -------------------------------------------------------------------------- */

typedef struct BfnUiLayer {
    /* 0x00 */ F5_PTR_CELL(void) next;
    /* 0x04 */ u16 w;
    /* 0x06 */ u16 h;
    /* 0x08 */ F5_PTR_CELL(u16) tex_or_flags;
    /* 0x0C */ s32 sort_key;
    /* 0x10 */ s32 user_data;
    /* 0x14 */ f32 x;
    /* 0x18 */ f32 y;
    /* 0x1C */ f32 z;
    /* 0x20 */ f32 sx;
    /* 0x24 */ f32 sy;
    /* 0x28 */ F5ColorRGBA color;
    /* 0x2C */ F5ColorRGBA color_b;
    /* 0x30 */ u8 pad_30[4];
    /* 0x34 */ u8 alpha;
    /* 0x35 */ u8 pad_35[7];
} BfnUiLayer; /* sizeof == 0x3C */

typedef struct BfnFontData {
    /* 0x000 */ u8 pad_00[0x808];
    /* 0x808 */ u8 line_height;
    /* 0x809 */ u8 line_pad;
} BfnFontData;

typedef struct BfnFont {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ F5_PTR_CELL(BfnFontData) font_data;
} BfnFont;

/* --------------------------------------------------------------------------
 * Secondary Shared Sub-Structs (HOB parts, damage events, level data,
 * display config, camera frustum, actor vis slot, UI text style)
 * -------------------------------------------------------------------------- */

typedef struct BfnHobMtxBuf {
    /* 0x00 */ u32 pad_00;
    /* 0x04 */ F5Mtx3x4 mtx;
} BfnHobMtxBuf; /* sizeof == 0x34 */

typedef struct BfnHobPartNode {
    /* 0x00 */ u8 pad_00[0x0C];
    /* 0x0C */ F5_PTR_CELL(BfnHobMtxBuf) mtx_buf;
    /* 0x10 */ u8 pad_10[4];
    /* 0x14 */ F5Mtx3x4 local_mtx;
} BfnHobPartNode; /* sizeof == 0x44 */

typedef struct BfnHitImpactData {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f vel;
} BfnHitImpactData; /* sizeof == 0x1C */

typedef struct BfnHitEventMsg {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ s32 attacker_id;
    /* 0x08 */ u16 proj_type;
    /* 0x0A */ u16 damage;
    /* 0x0C */ u8 pad_0c[0x0C];
    /* 0x18 */ F5_PTR_CELL(BfnHitImpactData) impact;
} BfnHitEventMsg; /* sizeof == 0x1C */

typedef struct BfnLevelDataHdr {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ s32 obj_count;
    /* 0x54 */ F5_PTR_CELL(void) obj_records;
    /* 0x58 */ u32 cutscene_count;
    /* 0x5C */ F5_PTR_CELL(void) cutscenes;
    /* 0x60 */ s32 song_list_off;
} BfnLevelDataHdr; /* sizeof == 0x64 */

typedef struct BfnLevelObjRec {
    /* 0x00 */ u8 pad_00[2];
    /* 0x02 */ u8 inactive;
    /* 0x03 */ u8 pad_03[0x0D];
    /* 0x10 */ Vec3f pos;
    /* 0x1C */ u8 pad_1c[0x1C];
    /* 0x38 */ s32 flags_or_actor_id;
    /* 0x3C */ s32 hp;
    /* 0x40 */ u8 pad_40[0x30];
    /* 0x70 */ s32 script_offset;
} BfnLevelObjRec; /* sizeof == 0x74 */

typedef struct BfnDisplayCfg {
    /* 0x00 */ u8 pad_00[8];
    /* 0x08 */ s16 w;
    /* 0x0A */ s16 h;
    /* 0x0C */ u8 pad_0c[0x32];
    /* 0x3E */ u16 crop_top;
    /* 0x40 */ u16 crop_bottom;
} BfnDisplayCfg; /* sizeof == 0x44 */

typedef struct BfnCamFrustum {
    /* 0x00 */ u8 pad_00[0x80];
    /* 0x80 */ Vec3f origin;
    /* 0x8C */ Vec3f pts[4];
} BfnCamFrustum; /* sizeof == 0xBC */

typedef struct BfnActorVisSlot {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u16 sector_id;
    /* 0x16 */ u8 vis_flags;
    /* 0x17 */ u8 cond_flag;
    /* 0x18 */ u8 pad_18[4];
} BfnActorVisSlot; /* sizeof == 0x1C */

typedef struct BfnUiSpriteRef {
    /* 0x00 */ u8 pad_00[0x0C];
    /* 0x0C */ F5_PTR_CELL(BfnUiLayer) inner;
    /* 0x10 */ s16 height;
    /* 0x12 */ u8 pad_12[2];
    /* 0x14 */ F5_PTR_CELL(BfnUiLayer) items;
} BfnUiSpriteRef; /* sizeof == 0x18 */

typedef struct BfnUiTextStyle {
    /* 0x00 */ s32 font_idx;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 sx;
    /* 0x10 */ f32 sy;
    /* 0x14 */ F5ColorRGBA text_color;
    /* 0x18 */ s32 has_shadow;
    /* 0x1C */ u8 shadow_flag;
    /* 0x1D */ u8 shadow_dx;
    /* 0x1E */ u8 shadow_flag2;
    /* 0x1F */ u8 shadow_dy;
    /* 0x20 */ F5ColorRGBA shadow_color;
    /* 0x24 */ s8 spacing_x;
    /* 0x25 */ s8 spacing_y;
    /* 0x26 */ u16 flags;
} BfnUiTextStyle; /* sizeof == 0x28 */

#endif /* BFN_ENGINE_STRUCTS_H */
