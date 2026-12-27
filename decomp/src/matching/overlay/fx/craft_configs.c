/* Merged Pure-C TU: overlay/fx/craft_configs (17 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

typedef struct {
    u8 pad0[0x28];
    Vec3f hover_pts[4];
    f32 hover_radii[4];
    s32 num_hover_pts;
    u8 pad6C[4];
    f32 min_speed;
    f32 max_speed;
    f32 cruise_speed;
    f32 boost_speed;
    f32 accel_rate;
    f32 decel_rate;
    f32 thrust_accel;
    f32 boost_accel;
    f32 brake_decel;
    f32 yaw_rate;
    f32 pitch_min;
    f32 pitch_max;
    f32 pitch_rate;
    f32 pitch_damp;
    f32 pitch_return;
    f32 pitch_bias;
    f32 roll_min;
    f32 roll_max;
    f32 roll_rate;
    f32 roll_damp;
    f32 roll_return;
    f32 bank_scale;
    f32 bank_damp;
    f32 yaw_damp;
    f32 turret_pitch_max;
    f32 turret_pitch_min;
    f32 turret_pitch_rate;
    f32 turret_yaw_limit;
    f32 turret_yaw_rate;
    f32 fire_cooldown;
    s16 max_ammo;
    u8 padEA[2];
    f32 max_shield;
    f32 shield_regen;
    f32 hover_height;
    f32 hover_min;
    f32 hover_spring;
    f32 hover_damp;
    f32 hover_max_step;
    f32 hover_vel_bias;
    s32 primary_weapon;
    s32 secondary_weapon;
    s32 weapon_flags;
    s32 craft_type;
    u8 pad11C[4];
    s32 flags;
} CraftCfgDefault;
typedef struct {
    u8 pad0[0x28];
    Vec3f hover_pts[4];
    f32 hover_radii[4];
    s32 num_hover_pts;
    u8 pad6C[4];
    f32 min_speed;
    f32 max_speed;
    f32 cruise_speed;
    f32 boost_speed;
    f32 accel_rate;
    f32 decel_rate;
    f32 thrust_accel;
    f32 boost_accel;
    f32 brake_decel;
    f32 yaw_rate;
    f32 pitch_min;
    f32 pitch_max;
    f32 pitch_rate;
    f32 pitch_damp;
    f32 pitch_return;
    f32 pitch_bias;
    f32 roll_min;
    f32 roll_max;
    f32 roll_rate;
    f32 roll_damp;
    f32 roll_return;
    f32 bank_scale;
    f32 bank_damp;
    f32 yaw_damp;
    f32 turret_pitch_max;
    f32 turret_pitch_min;
    f32 turret_pitch_rate;
    f32 turret_yaw_limit;
    f32 turret_yaw_rate;
    f32 fire_cooldown;
    s16 max_ammo;
    u8 padEA[2];
    f32 max_shield;
    f32 shield_regen;
    f32 hover_height;
    f32 hover_min;
    f32 hover_spring;
    f32 hover_damp;
    f32 hover_max_step;
    f32 hover_vel_bias;
    s32 primary_weapon;
    s32 secondary_weapon;
    s32 weapon_flags;
    s32 craft_type;
    u8 pad11C[4];
    s32 flags;
} CraftCfgGround;
typedef struct {
    u8 pad0[0x28];
    Vec3f hover_pts[4];
    f32 hover_radii[4];
    s32 num_hover_pts;
    u8 pad6C[4];
    f32 min_speed;
    f32 max_speed;
    f32 cruise_speed;
    f32 boost_speed;
    f32 accel_rate;
    f32 decel_rate;
    f32 thrust_accel;
    f32 boost_accel;
    f32 brake_decel;
    f32 yaw_rate;
    f32 pitch_min;
    f32 pitch_max;
    f32 pitch_rate;
    f32 pitch_damp;
    f32 pitch_return;
    f32 pitch_bias;
    f32 roll_min;
    f32 roll_max;
    f32 roll_rate;
    f32 roll_damp;
    f32 roll_return;
    f32 bank_scale;
    f32 bank_damp;
    f32 yaw_damp;
    f32 turret_pitch_max;
    f32 turret_pitch_min;
    f32 turret_pitch_rate;
    f32 turret_yaw_limit;
    f32 turret_yaw_rate;
    f32 fire_cooldown;
    s16 max_ammo;
    u8 padEA[2];
    f32 max_shield;
    f32 shield_regen;
    f32 hover_height;
    f32 hover_min;
    f32 hover_spring;
    f32 hover_damp;
    f32 hover_max_step;
    f32 hover_vel_bias;
    s32 primary_weapon;
    s32 secondary_weapon;
    s32 weapon_flags;
    s32 craft_type;
    u8 pad11C[4];
    s32 flags;
} CraftCfgGian;
typedef struct {
    u8 pad0[0x28];
    Vec3f hover_pts[4];
    f32 hover_radii[4];
    u32 num_hover_pts;
    u8 pad6C[4];
    f32 min_speed;
    f32 max_speed;
    f32 cruise_speed;
    f32 boost_speed;
    f32 accel_rate;
    f32 decel_rate;
    f32 thrust_accel;
    f32 boost_accel;
    f32 brake_decel;
    f32 yaw_rate;
    f32 pitch_min;
    f32 pitch_max;
    f32 pitch_rate;
    f32 pitch_damp;
    f32 pitch_return;
    f32 pitch_bias;
    f32 roll_min;
    f32 roll_max;
    f32 roll_rate;
    f32 roll_damp;
    f32 roll_return;
    f32 bank_scale;
    f32 bank_damp;
    f32 yaw_damp;
    f32 turret_pitch_max;
    f32 turret_pitch_min;
    f32 turret_pitch_rate;
    f32 turret_yaw_limit;
    f32 turret_yaw_rate;
    f32 fire_cooldown;
    s16 max_ammo;
    u8 padEA[2];
    f32 max_shield;
    f32 shield_regen;
    f32 hover_height;
    f32 hover_min;
    f32 hover_spring;
    f32 hover_damp;
    f32 hover_max_step;
    f32 hover_vel_bias;
    s32 primary_weapon;
    s32 secondary_weapon;
    s32 weapon_flags;
    s32 craft_type;
    u8 pad11C[4];
    s32 flags;
} CraftCfgBomber;
typedef struct {
    u8 pad0[0x28];
    Vec3f hover_pts[4];
    f32 hover_radii[4];
    s32 num_hover_pts;
    u8 pad6C[4];
    f32 min_speed;
    f32 max_speed;
    f32 cruise_speed;
    f32 boost_speed;
    f32 accel_rate;
    f32 decel_rate;
    f32 thrust_accel;
    f32 boost_accel;
    f32 brake_decel;
    f32 yaw_rate;
    f32 pitch_min;
    f32 pitch_max;
    f32 pitch_rate;
    f32 pitch_damp;
    f32 pitch_return;
    f32 pitch_bias;
    f32 roll_min;
    f32 roll_max;
    f32 roll_rate;
    f32 roll_damp;
    f32 roll_return;
    f32 bank_scale;
    f32 bank_damp;
    f32 yaw_damp;
    f32 turret_pitch_max;
    f32 turret_pitch_min;
    f32 turret_pitch_rate;
    f32 turret_yaw_limit;
    f32 turret_yaw_rate;
    f32 fire_cooldown;
    s16 max_ammo;
    u8 padEA[2];
    f32 max_shield;
    f32 shield_regen;
    f32 hover_height;
    f32 hover_min;
    f32 hover_spring;
    f32 hover_damp;
    f32 hover_max_step;
    f32 hover_vel_bias;
    s32 primary_weapon;
    s32 secondary_weapon;
    s32 weapon_flags;
    s32 craft_type;
    u8 pad11C[4];
    s32 flags;
} CraftCfgN1;
typedef struct {
    u8 pad0[0x28];
    Vec3f hover_pts[4];
    f32 hover_radii[4];
    s32 num_hover_pts;
    u8 pad6C[4];
    f32 min_speed;
    f32 max_speed;
    f32 cruise_speed;
    f32 boost_speed;
    f32 accel_rate;
    f32 decel_rate;
    f32 thrust_accel;
    f32 boost_accel;
    f32 brake_decel;
    f32 yaw_rate;
    f32 pitch_min;
    f32 pitch_max;
    f32 pitch_rate;
    f32 pitch_damp;
    f32 pitch_return;
    f32 pitch_bias;
    f32 roll_min;
    f32 roll_max;
    f32 roll_rate;
    f32 roll_damp;
    f32 roll_return;
    f32 bank_scale;
    f32 bank_damp;
    f32 yaw_damp;
    f32 turret_pitch_max;
    f32 turret_pitch_min;
    f32 turret_pitch_rate;
    f32 turret_yaw_limit;
    f32 turret_yaw_rate;
    f32 fire_cooldown;
    s16 max_ammo;
    u8 padEA[2];
    f32 max_shield;
    f32 shield_regen;
    f32 hover_height;
    f32 hover_min;
    f32 hover_spring;
    f32 hover_damp;
    f32 hover_max_step;
    f32 hover_vel_bias;
    s32 primary_weapon;
    s32 secondary_weapon;
    s32 weapon_flags;
    s32 craft_type;
    u8 pad11C[4];
    s32 flags;
} CraftCfgRoyal;
typedef struct {
    u8 pad0[0x28];
    Vec3f hover_pts[4];
    f32 hover_radii[4];
    s32 num_hover_pts;
    u8 pad6C[4];
    f32 min_speed;
    f32 max_speed;
    f32 cruise_speed;
    f32 boost_speed;
    f32 accel_rate;
    f32 decel_rate;
    f32 thrust_accel;
    f32 boost_accel;
    f32 brake_decel;
    f32 yaw_rate;
    f32 pitch_min;
    f32 pitch_max;
    f32 pitch_rate;
    f32 pitch_damp;
    f32 pitch_return;
    f32 pitch_bias;
    f32 roll_min;
    f32 roll_max;
    f32 roll_rate;
    f32 roll_damp;
    f32 roll_return;
    f32 bank_scale;
    f32 bank_damp;
    f32 yaw_damp;
    f32 turret_pitch_max;
    f32 turret_pitch_min;
    f32 turret_pitch_rate;
    f32 turret_yaw_limit;
    f32 turret_yaw_rate;
    f32 fire_cooldown;
    s16 max_ammo;
    u8 padEA[2];
    f32 max_shield;
    f32 shield_regen;
    f32 hover_height;
    f32 hover_min;
    f32 hover_spring;
    f32 hover_damp;
    f32 hover_max_step;
    f32 hover_vel_bias;
    s32 primary_weapon;
    s32 secondary_weapon;
    s32 weapon_flags;
    s32 craft_type;
    u8 pad11C[4];
    s32 flags;
} CraftCfgSith;
typedef struct {
    u8 pad0[0x28];
    Vec3f hover_pts[4];
    f32 hover_radii[4];
    s32 num_hover_pts;
    u8 pad6C[4];
    f32 min_speed;
    f32 max_speed;
    f32 cruise_speed;
    f32 boost_speed;
    f32 accel_rate;
    f32 decel_rate;
    f32 thrust_accel;
    f32 boost_accel;
    f32 brake_decel;
    f32 yaw_rate;
    f32 pitch_min;
    f32 pitch_max;
    f32 pitch_rate;
    f32 pitch_damp;
    f32 pitch_return;
    f32 pitch_bias;
    f32 roll_min;
    f32 roll_max;
    f32 roll_rate;
    f32 roll_damp;
    f32 roll_return;
    f32 bank_scale;
    f32 bank_damp;
    f32 yaw_damp;
    f32 turret_pitch_max;
    f32 turret_pitch_min;
    f32 turret_pitch_rate;
    f32 turret_yaw_limit;
    f32 turret_yaw_rate;
    f32 fire_cooldown;
    s16 max_ammo;
    u8 padEA[2];
    f32 max_shield;
    f32 shield_regen;
    f32 hover_height;
    f32 hover_min;
    f32 hover_spring;
    f32 hover_damp;
    f32 hover_max_step;
    f32 hover_vel_bias;
    s32 primary_weapon;
    s32 secondary_weapon;
    s32 weapon_flags;
    s32 craft_type;
    u8 pad11C[4];
    s32 flags;
} CraftCfgPolice;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} GroundVec3;
typedef struct {
    GroundVec3 v;
    u8 pad[0x40 - 0xC];
} GroundVec3Pad;
typedef struct {
    f32 m[4][4];
} Mtx4f;
typedef struct {
    u16 surface;
    u16 surface_flags;
    GroundVec3 pos;
    GroundVec3 normal;
    u32 ray_t;
    f32 dist;
    u8 pad24[0x10];
} HitInfo;
typedef struct {
    HitInfo h;
    u8 pad[0x40 - 0x34];
} GroundHitInfoPad;
typedef struct {
    u8 pad0[0xE];
    u16 sector_id;
} CraftModelVis;
typedef struct {
    GroundVec3 pos;
    GroundVec3 fwd;
    u8 pad18[0x18];
    F5_PTR_CELL(CraftModelVis) model_vis;
    u8 pad34[0x10];
    GroundVec3 right;
    u8 pad50[0xC8];
    GroundVec3 prev_norm;
    f32 ground_dist;
    f32 ground_y;
    GroundVec3 ground_norm;
    u32 player_idx;
} Craft;
typedef struct {
    u8 pad0[0x28];
    GroundVec3 pts[5];
    u8 pad64[0x4];
    u32 num_pts;
    u8 pad6C[0xAC];
    s32 craft_type;
    u8 pad11C[0x4];
    u32 flags;
} Player;
typedef struct {
    u8 pad0[0x140];
    f32 max_y;
    u8 pad144[0x6C];
    F5_PTR_CELL(Player) players[2];
} World;
typedef struct {
    u8 pad0[0x34];
    f32 off_x;
    f32 off_y;
    f32 off_z;
} SectorOriginHdr;
typedef struct {
    F5_PTR_CELL(SectorOriginHdr) hdr;
} WorldSectorRef;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} HeightVec3;
typedef struct {
    u16 type;
    u16 pad2;
    HeightVec3 pos;
    HeightVec3 normal;
    u32 ray_t[4];
    u16 sector_id;
    u16 pad2E;
    u32 obj_id;
} HeightQueryHit;
typedef struct {
    u16 w;
    u16 h;
} HeightTerrainDims;
typedef struct {
    F5_PTR_CELL(HeightTerrainDims) dims;
    u32 pad4;
    f32 scaleX;
    u32 padC;
    f32 scaleZ;
    f32 offX;
    u32 pad18;
    f32 offZ;
} HeightTerrainState;
typedef struct {
    u8 pad0[0x13C];
    f32 min_y;
    f32 max_y;
} HeightPlayerBounds;
typedef struct {
    u8 pad0[0x164];
    f32 x;
    f32 y;
    f32 z;
} CraftAmbientRgb;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(CraftAmbientRgb) ambient;
} CraftAmbientObj;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(CraftAmbientObj) ships[2];
} CraftAmbientMgr;

extern u8 k_craft_secondary_ammo[];
extern u8 k_craft_secondary_weapons[];
extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern F5_PTR_CELL(void) g_world_sector;
extern u8 g_current_level_id;
extern HeightTerrainState g_terrain_state;
extern f32 g_fallback_ground_y;

extern void *memcpy(void *, const void *, u32);
extern f32 vec3_normalize(GroundVec3 *);
extern u16 world_find_sector(GroundVec3 *, u16);
extern void pose_to_mtx34_scaled(Mtx4f *, Craft *, f32);
extern void mtx34_transform_point(Mtx4f *, GroundVec3 *, GroundVec3 *);
extern s32 terrain_raycast(Craft *, GroundVec3 *, HitInfo *, s32);
extern s32 sector_coll_raycast(u16, HeightVec3 *, HeightVec3 *, HeightQueryHit *, s32);
f32 world_get_ground_height(HeightVec3 *pos, u16 sector_id, HeightQueryHit *out_hit);

extern f32 terrain_get_height_with_water(f32, f32, void *);
extern u8 g_player_craft_mgr[];

void craft_cfg_init_default(CraftCfgDefault *craft) {
    u32 i;
    Vec3f *v;
    f32 *f;

    craft->flags = 0x20003B;
    i = 0;
    f = craft->hover_radii;
    v = craft->hover_pts;
    do {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        *f = 2.0f;
        f += 1;
        i += 1;
        v += 1;
    } while (i < 4U);
    craft->num_hover_pts = 1;
    craft->thrust_accel = 0.8f;
    craft->boost_accel = 0.8f;
    craft->brake_decel = -0.8f;
    craft->cruise_speed = 30.0f;
    craft->max_speed = 50.0f;
    craft->min_speed = 0.0f;
    craft->boost_speed = 50.0f;
    craft->accel_rate = 0.01f;
    craft->hover_height = 3.0f;
    craft->hover_min = 2.0f;
    craft->hover_spring = 5.0f;
    craft->hover_damp = 0.2f;
    craft->hover_max_step = 2.0f;
    craft->hover_vel_bias = -0.01f;
    craft->pitch_max = 30.0f;
    craft->pitch_min = -30.0f;
    craft->pitch_rate = 25.0f;
    craft->pitch_damp = 0.5f;
    craft->pitch_return = 5.0f;
    craft->pitch_bias = 0.0f;
    craft->roll_max = 85.0f;
    craft->roll_min = -85.0f;
    craft->roll_rate = 20.0f;
    craft->roll_damp = 3.0f;
    craft->roll_return = 5.0f;
    craft->bank_scale = 4.0f;
    craft->bank_damp = 0.5f;
    craft->yaw_damp = 5.0f;
    craft->yaw_rate = 40.0f;
    craft->primary_weapon = 0;
    craft->turret_pitch_max = 0.0f;
    craft->turret_pitch_min = 0.0f;
    craft->turret_pitch_rate = 0.0f;
    craft->secondary_weapon = 2;
    craft->weapon_flags = 0;
    craft->max_ammo = 6;
    craft->max_shield = 320.0f;
    craft->shield_regen = 32.0f;
}

void craft_cfg_init_stap(CraftCfgGround *craft) {
    u32 i;
    Vec3f *v;
    f32 *f;

    craft->craft_type = 1;
    craft->flags = 0x20003B;
    i = 0;
    f = craft->hover_radii;
    v = craft->hover_pts;
    do {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        *f = 2.0f;
        f += 1;
        i += 1;
        v += 1;
    } while (i < 4U);
    craft->num_hover_pts = 1;
    craft->thrust_accel = 1.6f;
    craft->boost_accel = 1.6f;
    craft->brake_decel = -1.6f;
    craft->cruise_speed = 30.0f;
    craft->max_speed = 48.0f;
    craft->min_speed = 7.0f;
    craft->boost_speed = 48.0f;
    craft->accel_rate = 0.01f;
    craft->hover_spring = 5.0f;
    craft->decel_rate = 0.01f;
    craft->hover_height = 3.0f;
    craft->hover_min = 2.0f;
    craft->hover_damp = 0.2f;
    craft->hover_max_step = 4.0f;
    craft->hover_vel_bias = -0.0001f;
    craft->pitch_max = 20.0f;
    craft->pitch_min = -15.0f;
    craft->pitch_rate = 25.0f;
    craft->pitch_damp = 0.5f;
    craft->pitch_return = 1.0f;
    craft->pitch_bias = 0.0f;
    craft->roll_max = 40.0f;
    craft->roll_min = -40.0f;
    craft->roll_rate = 20.0f;
    craft->roll_damp = 3.0f;
    craft->roll_return = 1.0f;
    craft->yaw_damp = 5.0f;
    craft->bank_scale = 1.5f;
    craft->bank_damp = 0.5f;
    craft->yaw_rate = 52.0f;
    craft->primary_weapon = 0;
    craft->turret_pitch_max = 0.0f;
    craft->turret_pitch_min = 0.0f;
    craft->turret_pitch_rate = 0.0f;
    craft->turret_yaw_limit = 0.0f;
    craft->turret_yaw_rate = 0.0f;
    craft->fire_cooldown = 0.25f;
    craft->secondary_weapon = k_craft_secondary_weapons[craft->craft_type];
    craft->weapon_flags = 0;
    craft->max_ammo = k_craft_secondary_ammo[craft->craft_type];
    craft->max_shield = 320.0f;
    craft->shield_regen = 32.0f;
}

void craft_cfg_init_gunboat(CraftCfgGround *craft) {
    u32 i;
    Vec3f *v;
    f32 *f;

    craft->craft_type = 5;
    craft->flags = 0x20213B;
    i = 0;
    f = craft->hover_radii;
    v = craft->hover_pts;
    do {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        *f = 2.0f;
        f += 1;
        i += 1;
        v += 1;
    } while (i < 4U);
    craft->num_hover_pts = 1;
    craft->thrust_accel = 1.6f;
    craft->boost_accel = 1.6f;
    craft->hover_height = 0.3f;
    craft->brake_decel = -1.6f;
    craft->cruise_speed = 35.0f;
    craft->max_speed = 50.0f;
    craft->min_speed = 0.0f;
    craft->boost_speed = 50.0f;
    craft->accel_rate = 0.01f;
    craft->decel_rate = 0.01f;
    craft->hover_min = 0.1f;
    craft->hover_spring = 5.0f;
    craft->hover_damp = 0.2f;
    craft->hover_max_step = 10.0f;
    craft->hover_vel_bias = -0.0001f;
    craft->pitch_max = 5.0f;
    craft->pitch_min = -5.0f;
    craft->pitch_rate = 25.0f;
    craft->pitch_damp = 0.5f;
    craft->pitch_return = 5.0f;
    craft->pitch_bias = 0.0f;
    craft->roll_max = 15.0f;
    craft->roll_min = -15.0f;
    craft->roll_rate = 20.0f;
    craft->roll_damp = 3.0f;
    craft->roll_return = 5.0f;
    craft->bank_scale = 1.5f;
    craft->bank_damp = 0.5f;
    craft->yaw_damp = 5.0f;
    craft->yaw_rate = 75.0f;
    craft->primary_weapon = 0;
    craft->turret_pitch_max = 20.0f;
    craft->fire_cooldown = 0.3f;
    craft->turret_pitch_min = -10.0f;
    craft->turret_pitch_rate = 50.0f;
    craft->turret_yaw_limit = 360.0f;
    craft->turret_yaw_rate = 100.0f;
    craft->secondary_weapon = k_craft_secondary_weapons[craft->craft_type];
    craft->weapon_flags = 0;
    craft->max_ammo = k_craft_secondary_ammo[craft->craft_type];
    craft->max_shield = 368.0f;
    craft->shield_regen = 36.8f;
}

void craft_cfg_init_aat(CraftCfgGround *craft) {
    u32 i;
    Vec3f *v;
    f32 *f;

    craft->craft_type = 8;
    craft->flags = 0x20003B;
    i = 0;
    f = craft->hover_radii;
    v = craft->hover_pts;
    do {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        *f = 2.0f;
        f += 1;
        i += 1;
        v += 1;
    } while (i < 4U);
    craft->num_hover_pts = 1;
    craft->thrust_accel = 1.2f;
    craft->boost_accel = 1.2f;
    craft->brake_decel = -1.2f;
    craft->cruise_speed = 29.0f;
    craft->max_speed = 41.0f;
    craft->min_speed = 0.0f;
    craft->boost_speed = 41.0f;
    craft->accel_rate = 0.01f;
    craft->decel_rate = 0.01f;
    craft->hover_height = 2.0f;
    craft->hover_min = 1.1f;
    craft->hover_spring = 4.0f;
    craft->hover_damp = 0.2f;
    craft->hover_max_step = 4.0f;
    craft->hover_vel_bias = -0.0001f;
    craft->pitch_max = 2.0f;
    craft->pitch_min = -2.0f;
    craft->pitch_rate = 25.0f;
    craft->pitch_damp = 0.5f;
    craft->pitch_return = 5.0f;
    craft->pitch_bias = 0.0f;
    craft->roll_max = 10.0f;
    craft->roll_min = -10.0f;
    craft->roll_rate = 20.0f;
    craft->roll_damp = 3.0f;
    craft->roll_return = 5.0f;
    craft->bank_scale = 1.5f;
    craft->bank_damp = 0.5f;
    craft->yaw_damp = 5.0f;
    craft->yaw_rate = 50.0f;
    craft->primary_weapon = 0;
    craft->turret_pitch_max = 20.0f;
    craft->turret_pitch_min = -20.0f;
    craft->turret_pitch_rate = 20.0f;
    craft->turret_yaw_limit = 360.0f;
    craft->turret_yaw_rate = 50.0f;
    craft->fire_cooldown = 0.35f;
    craft->secondary_weapon = k_craft_secondary_weapons[craft->craft_type];
    craft->weapon_flags = 0;
    craft->max_ammo = k_craft_secondary_ammo[craft->craft_type];
    craft->max_shield = 320.0f;
    craft->shield_regen = 32.0f;
}

void craft_cfg_init_gian(CraftCfgGian *craft) {
    u32 i;
    Vec3f *v;
    f32 *f;

    craft->craft_type = 2;
    craft->flags = 0x20083B;
    i = 0;
    f = craft->hover_radii;
    v = craft->hover_pts;
    do {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        *f = 2.0f;
        f += 1;
        i += 1;
        v += 1;
    } while (i < 4U);
    craft->num_hover_pts = 1;
    craft->thrust_accel = 1.6f;
    craft->boost_accel = 1.6f;
    craft->brake_decel = -1.6f;
    craft->cruise_speed = 35.0f;
    craft->max_speed = 48.0f;
    craft->min_speed = 8.0f;
    craft->boost_speed = 48.0f;
    craft->accel_rate = 0.09f;
    craft->decel_rate = 0.11f;
    craft->hover_height = 1.8f;
    craft->hover_min = 0.4f;
    craft->hover_spring = 3.0f;
    craft->hover_damp = 0.2f;
    craft->hover_max_step = 4.0f;
    craft->hover_vel_bias = -0.0001f;
    craft->pitch_max = 5.0f;
    craft->pitch_min = -5.0f;
    craft->pitch_rate = 15.0f;
    craft->pitch_damp = 0.5f;
    craft->pitch_return = 5.0f;
    craft->pitch_bias = 0.0f;
    craft->roll_max = 20.0f;
    craft->roll_min = -20.0f;
    craft->roll_rate = 20.0f;
    craft->roll_damp = 3.0f;
    craft->roll_return = 5.0f;
    craft->bank_scale = 1.5f;
    craft->bank_damp = 0.5f;
    craft->yaw_damp = 5.0f;
    craft->yaw_rate = 50.0f;
    craft->primary_weapon = 0;
    craft->turret_pitch_max = 20.0f;
    craft->turret_pitch_min = -10.0f;
    craft->turret_pitch_rate = 18.0f;
    craft->turret_yaw_limit = 0.0f;
    craft->turret_yaw_rate = 0.0f;
    craft->fire_cooldown = 0.22f;
    craft->secondary_weapon = k_craft_secondary_weapons[craft->craft_type];
    craft->weapon_flags = 0;
    craft->max_ammo = k_craft_secondary_ammo[craft->craft_type];
    craft->max_shield = 320.0f;
    craft->shield_regen = 32.0f;
}

void craft_cfg_init_gian_indoor(CraftCfgGian *craft) {
    u32 i;
    Vec3f *v;
    f32 *f;

    craft->craft_type = 2;
    craft->flags = 0x20083B;
    i = 0;
    f = craft->hover_radii;
    v = craft->hover_pts;
    do {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        *f = 2.0f;
        f += 1;
        i += 1;
        v += 1;
    } while (i < 4U);
    craft->num_hover_pts = 1;
    craft->hover_radii[0] = 1.8f;
    craft->thrust_accel = 0.8f;
    craft->boost_accel = 0.8f;
    craft->brake_decel = -0.8f;
    craft->cruise_speed = 10.0f;
    craft->max_speed = 17.0f;
    craft->min_speed = 0.0f;
    craft->boost_speed = 17.0f;
    craft->accel_rate = 0.05f;
    craft->decel_rate = 0.07f;
    craft->hover_height = 0.7f;
    craft->hover_min = 0.5f;
    craft->hover_spring = 2.0f;
    craft->hover_damp = 0.2f;
    craft->hover_max_step = 1.0f;
    craft->hover_vel_bias = -0.01f;
    craft->pitch_max = 5.0f;
    craft->pitch_min = -5.0f;
    craft->pitch_rate = 15.0f;
    craft->pitch_damp = 0.5f;
    craft->pitch_return = 5.0f;
    craft->pitch_bias = 0.0f;
    craft->roll_max = 20.0f;
    craft->roll_min = -20.0f;
    craft->roll_rate = 15.0f;
    craft->roll_damp = 3.0f;
    craft->roll_return = 5.0f;
    craft->bank_scale = 1.0f;
    craft->bank_damp = 1.0f;
    craft->yaw_damp = 5.0f;
    craft->yaw_rate = 115.0f;
    craft->primary_weapon = 0;
    craft->turret_pitch_max = 20.0f;
    craft->turret_pitch_min = -10.0f;
    craft->turret_pitch_rate = 18.0f;
    craft->turret_yaw_limit = 0.0f;
    craft->turret_yaw_rate = 0.0f;
    craft->fire_cooldown = 0.22f;
    craft->secondary_weapon = k_craft_secondary_weapons[craft->craft_type];
    craft->weapon_flags = 0;
    craft->max_ammo = k_craft_secondary_ammo[craft->craft_type];
    craft->max_shield = 320.0f;
    craft->shield_regen = 32.0f;
}

static __inline__ void add_point(CraftCfgBomber *craft, Vec3f *pt, f32 radius) {
    if (craft->num_hover_pts < 4U) {
        memcpy(&craft->hover_pts[craft->num_hover_pts], pt, sizeof(Vec3f));
        craft->hover_radii[craft->num_hover_pts] = radius;
        craft->num_hover_pts++;
    }
}

void craft_cfg_init_bomber(CraftCfgBomber *craft) {
    u32 i;
    Vec3f pt;

    craft->craft_type = 7;
    craft->flags = 0x2000B7;
    for (i = 0; i < 4; i++) {
        Vec3f *v = &craft->hover_pts[i];
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        craft->hover_radii[i] = 2.0f;
    }
    craft->num_hover_pts = 1;
    pt.x = 3.0f;
    pt.y = 0.0f;
    pt.z = 0.0f;
    add_point(craft, &pt, 1.0f);
    pt.x = -3.0f;
    pt.y = 0.0f;
    pt.z = 0.0f;
    add_point(craft, &pt, 1.0f);
    craft->thrust_accel = 2.5f;
    craft->boost_accel = 2.5f;
    craft->brake_decel = -2.5f;
    craft->cruise_speed = 25.0f;
    craft->max_speed = 40.0f;
    craft->min_speed = 10.0f;
    craft->boost_speed = craft->max_speed;
    craft->accel_rate = 0.01f;
    craft->decel_rate = 0.01f;
    craft->hover_height = 3.0f;
    craft->hover_min = 2.0f;
    craft->hover_spring = 5.0f;
    craft->hover_damp = 0.2f;
    craft->hover_max_step = 2.0f;
    craft->hover_vel_bias = -0.01f;
    craft->pitch_max = 360.0f;
    craft->pitch_min = -360.0f;
    craft->pitch_rate = 20.0f;
    craft->pitch_damp = 0.5f;
    craft->pitch_return = 60.0f;
    craft->pitch_bias = 2.0f;
    craft->roll_max = 60.0f;
    craft->roll_min = -60.0f;
    craft->roll_rate = 24.0f;
    craft->roll_damp = 3.0f;
    craft->roll_return = 1.0f;
    craft->bank_scale = 1.5f;
    craft->bank_damp = 0.5f;
    craft->yaw_damp = 5.0f;
    craft->yaw_rate = 36.0f;
    craft->primary_weapon = 0;
    craft->turret_pitch_max = 0.0f;
    craft->turret_pitch_min = 0.0f;
    craft->turret_pitch_rate = 0.0f;
    craft->turret_yaw_limit = 0.0f;
    craft->turret_yaw_rate = 0.0f;
    craft->fire_cooldown = 0.26f;
    craft->secondary_weapon = k_craft_secondary_weapons[craft->craft_type];
    craft->weapon_flags = 0;
    craft->max_ammo = k_craft_secondary_ammo[craft->craft_type];
    craft->max_shield = 320.0f;
    craft->shield_regen = 32.0f;
}

void craft_cfg_init_n1_starfighter(CraftCfgN1 *craft) {
    u32 i;

    craft->craft_type = 4;
    craft->flags = 0x200077;
    for (i = 0; i < 4; i++) {
        Vec3f *v = &craft->hover_pts[i];
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        craft->hover_radii[i] = 2.0f;
    }
    craft->num_hover_pts = 1;
    craft->thrust_accel = 2.5f;
    craft->boost_accel = 2.5f;
    craft->brake_decel = -2.5f;
    if (g_has_heightmap_terrain == 0 && g_is_indoor_sector_level == 0) {
        craft->cruise_speed = 71.0f;
        craft->max_speed = 118.0f;
        craft->min_speed = 37.5f;
    } else if (g_is_indoor_sector_level != 0) {
        craft->cruise_speed = 40.0f;
        craft->max_speed = 83.0f;
        craft->min_speed = 22.0f;
    } else {
        craft->cruise_speed = 53.0f;
        craft->max_speed = 89.0f;
        craft->min_speed = 30.0f;
    }
    craft->boost_speed = craft->max_speed;
    craft->accel_rate = 0.01f;
    craft->decel_rate = 0.01f;
    craft->hover_height = 3.0f;
    craft->hover_min = 2.0f;
    craft->hover_spring = 5.0f;
    craft->hover_damp = 0.2f;
    craft->hover_max_step = 2.0f;
    craft->hover_vel_bias = -0.01f;
    craft->pitch_max = 360.0f;
    craft->pitch_min = -360.0f;
    if (g_is_indoor_sector_level != 0) {
        craft->pitch_rate = 35.0f;
    } else {
        craft->pitch_rate = 30.0f;
    }
    craft->pitch_damp = 0.5f;
    craft->pitch_return = 60.0f;
    craft->pitch_bias = 2.0f;
    craft->roll_max = 60.0f;
    craft->roll_min = -60.0f;
    craft->roll_rate = 55.0f;
    craft->roll_damp = 3.0f;
    craft->roll_return = 1.0f;
    craft->bank_scale = 1.5f;
    craft->bank_damp = 0.5f;
    craft->yaw_damp = 5.0f;
    if (g_is_indoor_sector_level != 0) {
        craft->yaw_rate = 90.0f;
    } else {
        craft->yaw_rate = 60.0f;
    }
    craft->primary_weapon = 0;
    craft->turret_pitch_max = 0.0f;
    craft->turret_pitch_min = 0.0f;
    craft->turret_pitch_rate = 0.0f;
    craft->turret_yaw_limit = 0.0f;
    craft->turret_yaw_rate = 0.0f;
    craft->fire_cooldown = 0.2f;
    craft->secondary_weapon = k_craft_secondary_weapons[craft->craft_type];
    craft->weapon_flags = 0;
    craft->max_ammo = k_craft_secondary_ammo[craft->craft_type];
    craft->max_shield = 320.0f;
    craft->shield_regen = 1.9200001f;
}

void craft_cfg_init_royal_starfighter(CraftCfgRoyal *craft) {
    u32 i;
    Vec3f *v;
    f32 *f;

    craft->craft_type = 0xA;
    craft->flags = 0x200037;
    i = 0;
    f = craft->hover_radii;
    v = craft->hover_pts;
    do {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        *f = 2.0f;
        f += 1;
        i += 1;
        v += 1;
    } while (i < 4U);
    craft->num_hover_pts = 1;
    craft->thrust_accel = 2.5f;
    craft->boost_accel = 2.5f;
    craft->brake_decel = -2.5f;
    if ((g_has_heightmap_terrain == 0) && (g_is_indoor_sector_level == 0)) {
        craft->cruise_speed = 87.5f;
        craft->max_speed = 144.9f;
        craft->min_speed = 37.5f;
    } else {
        craft->cruise_speed = 50.0f;
        craft->max_speed = 90.0f;
        craft->min_speed = 20.0f;
    }
    craft->boost_speed = craft->max_speed;
    craft->accel_rate = 0.01f;
    craft->decel_rate = 0.01f;
    craft->hover_height = 3.0f;
    craft->hover_min = 2.0f;
    craft->hover_spring = 5.0f;
    craft->hover_damp = 0.2f;
    craft->hover_max_step = 2.0f;
    craft->hover_vel_bias = -0.01f;
    craft->pitch_max = 360.0f;
    craft->pitch_min = -360.0f;
    craft->pitch_rate = 25.0f;
    craft->pitch_damp = 0.5f;
    craft->pitch_return = 60.0f;
    craft->pitch_bias = 2.0f;
    craft->roll_max = 60.0f;
    craft->roll_min = -60.0f;
    craft->roll_rate = 40.0f;
    craft->roll_damp = 3.0f;
    craft->roll_return = 1.0f;
    craft->bank_scale = 1.5f;
    craft->bank_damp = 0.5f;
    craft->yaw_damp = 5.0f;
    craft->yaw_rate = 60.0f;
    craft->primary_weapon = 0;
    craft->turret_pitch_max = 0.0f;
    craft->turret_pitch_min = 0.0f;
    craft->turret_pitch_rate = 0.0f;
    craft->turret_yaw_limit = 0.0f;
    craft->turret_yaw_rate = 0.0f;
    craft->fire_cooldown = 0.15f;
    craft->secondary_weapon = k_craft_secondary_weapons[craft->craft_type];
    craft->weapon_flags = 0;
    craft->max_ammo = k_craft_secondary_ammo[craft->craft_type];
    craft->max_shield = 320.0f;
    craft->shield_regen = 32.0f;
}

void craft_cfg_init_sith_infiltrator(CraftCfgSith *craft) {
    u32 i;

    craft->craft_type = 0xB;
    craft->flags = 0x200037;
    for (i = 0; i < 4; i++) {
        Vec3f *v = &craft->hover_pts[i];
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        craft->hover_radii[i] = 2.0f;
    }
    craft->num_hover_pts = 1;
    if (g_is_indoor_sector_level != 0) {
        craft->thrust_accel = 2.5f;
        craft->boost_accel = 2.5f;
        craft->brake_decel = -2.5f;
    } else if (g_has_heightmap_terrain == 0) {
        craft->cruise_speed = 71.0f;
        craft->max_speed = 118.0f;
        craft->min_speed = 37.5f;
    } else {
        craft->thrust_accel = 3.5f;
        craft->boost_accel = 3.5f;
        craft->brake_decel = -3.5f;
    }
    if (g_is_indoor_sector_level != 0) {
        craft->cruise_speed = 46.0f;
        craft->max_speed = 83.0f;
        craft->min_speed = 26.0f;
    } else if (g_has_heightmap_terrain != 0) {
        craft->cruise_speed = 58.0f;
        craft->max_speed = 90.0f;
        craft->min_speed = 30.0f;
    }
    craft->boost_speed = craft->max_speed;
    craft->accel_rate = 0.01f;
    craft->decel_rate = 0.01f;
    craft->hover_height = 8.0f;
    craft->hover_min = 2.0f;
    craft->hover_spring = 10.0f;
    craft->hover_damp = 0.2f;
    craft->hover_max_step = 2.0f;
    craft->hover_vel_bias = -0.01f;
    craft->pitch_max = 360.0f;
    craft->pitch_min = -360.0f;
    if (g_is_indoor_sector_level != 0) {
        craft->pitch_rate = 55.0f;
    } else {
        craft->pitch_rate = 50.0f;
    }
    craft->pitch_damp = 0.5f;
    craft->pitch_return = 60.0f;
    craft->pitch_bias = 2.0f;
    craft->roll_max = 60.0f;
    craft->roll_min = -60.0f;
    craft->roll_rate = 50.0f;
    craft->roll_damp = 3.0f;
    craft->roll_return = 1.0f;
    craft->bank_scale = 1.5f;
    craft->bank_damp = 0.5f;
    craft->yaw_damp = 5.0f;
    craft->yaw_rate = 100.0f;
    craft->primary_weapon = 0;
    craft->turret_pitch_max = 0.0f;
    craft->turret_pitch_min = 0.0f;
    craft->turret_pitch_rate = 0.0f;
    craft->turret_yaw_limit = 0.0f;
    craft->turret_yaw_rate = 0.0f;
    craft->fire_cooldown = 0.12f;
    craft->secondary_weapon = k_craft_secondary_weapons[craft->craft_type];
    craft->weapon_flags = 0;
    craft->max_ammo = k_craft_secondary_ammo[craft->craft_type];
    craft->max_shield = 320.0f;
    craft->shield_regen = 32.0f;
}

void craft_cfg_init_police_cruiser(CraftCfgPolice *craft) {
    u32 i;

    craft->craft_type = 6;
    craft->flags = 0x200037;
    for (i = 0; i < 4; i++) {
        Vec3f *v = &craft->hover_pts[i];
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        craft->hover_radii[i] = 2.0f;
    }
    craft->num_hover_pts = 1;
    craft->thrust_accel = 2.5f;
    craft->boost_accel = 2.5f;
    craft->brake_decel = -2.5f;
    if (g_is_indoor_sector_level != 0) {
        craft->cruise_speed = 35.0f;
        craft->max_speed = 70.0f;
        craft->min_speed = 20.0f;
    } else {
        craft->cruise_speed = 50.0f;
        craft->max_speed = 86.0f;
        craft->min_speed = 30.0f;
    }
    craft->boost_speed = craft->max_speed;
    craft->accel_rate = 0.01f;
    craft->decel_rate = 0.01f;
    craft->hover_height = 3.0f;
    craft->hover_min = 2.0f;
    craft->hover_spring = 5.0f;
    craft->hover_damp = 0.2f;
    craft->hover_max_step = 2.0f;
    craft->hover_vel_bias = -0.01f;
    craft->pitch_max = 360.0f;
    craft->pitch_min = -360.0f;
    craft->pitch_rate = 35.0f;
    craft->pitch_damp = 0.5f;
    craft->pitch_return = 60.0f;
    craft->pitch_bias = 2.0f;
    craft->roll_max = 60.0f;
    craft->roll_min = -60.0f;
    if (g_is_indoor_sector_level != 0) {
        craft->roll_rate = 55.0f;
    } else {
        craft->roll_rate = 28.0f;
    }
    craft->roll_damp = 3.0f;
    craft->roll_return = 1.0f;
    craft->bank_scale = 1.5f;
    craft->bank_damp = 0.5f;
    craft->yaw_damp = 5.0f;
    if (g_is_indoor_sector_level != 0) {
        craft->yaw_rate = 90.0f;
    } else {
        craft->yaw_rate = 50.0f;
    }
    craft->primary_weapon = 0;
    craft->turret_pitch_max = 0.0f;
    craft->turret_pitch_min = 0.0f;
    craft->turret_pitch_rate = 0.0f;
    craft->turret_yaw_limit = 0.0f;
    craft->turret_yaw_rate = 0.0f;
    craft->fire_cooldown = 0.2f;
    craft->secondary_weapon = k_craft_secondary_weapons[craft->craft_type];
    craft->weapon_flags = 0;
    craft->max_ammo = k_craft_secondary_ammo[craft->craft_type];
    craft->max_shield = 320.0f;
    craft->shield_regen = 32.0f;
}

void craft_cfg_init_flash_speeder(CraftCfgGround *craft) {
    u32 i;
    Vec3f *v;
    f32 *f;

    craft->craft_type = 3;
    craft->flags = 0x20083B;
    i = 0;
    f = craft->hover_radii;
    v = craft->hover_pts;
    do {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        *f = 2.0f;
        f += 1;
        i += 1;
        v += 1;
    } while (i < 4U);
    craft->num_hover_pts = 1;
    craft->thrust_accel = 0.8f;
    craft->boost_accel = 0.8f;
    craft->brake_decel = -1.6f;
    craft->cruise_speed = 30.0f;
    craft->max_speed = 60.0f;
    craft->min_speed = 8.0f;
    craft->boost_speed = 60.0f;
    craft->accel_rate = 0.09f;
    craft->decel_rate = 0.11f;
    craft->hover_height = 2.0f;
    craft->hover_min = 0.5f;
    craft->hover_damp = 0.2f;
    craft->hover_spring = 2.0f;
    craft->hover_max_step = 2.0f;
    craft->hover_vel_bias = -0.01f;
    craft->pitch_max = 5.0f;
    craft->pitch_min = -5.0f;
    craft->pitch_rate = 15.0f;
    craft->pitch_damp = 0.5f;
    craft->pitch_return = 5.0f;
    craft->pitch_bias = 0.0f;
    craft->roll_max = 20.0f;
    craft->roll_min = -20.0f;
    craft->roll_rate = 15.0f;
    craft->roll_damp = 3.0f;
    craft->roll_return = 5.0f;
    craft->bank_scale = 1.0f;
    craft->bank_damp = 1.0f;
    craft->yaw_damp = 5.0f;
    craft->yaw_rate = 50.0f;
    craft->primary_weapon = 0;
    craft->turret_pitch_max = 15.0f;
    craft->turret_pitch_min = -5.0f;
    craft->fire_cooldown = 0.2f;
    craft->turret_pitch_rate = 18.0f;
    craft->turret_yaw_limit = 0.0f;
    craft->turret_yaw_rate = 0.0f;
    craft->secondary_weapon = k_craft_secondary_weapons[craft->craft_type];
    craft->weapon_flags = 0;
    craft->max_ammo = k_craft_secondary_ammo[craft->craft_type];
    craft->max_shield = 320.0f;
    craft->shield_regen = 32.0f;
}

void craft_cfg_init_flash_speeder_indoor(CraftCfgGround *craft) {
    u32 i;
    Vec3f *v;
    f32 *f;

    craft->craft_type = 3;
    craft->flags = 0x20083B;
    i = 0;
    f = craft->hover_radii;
    v = craft->hover_pts;
    do {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        *f = 2.0f;
        f += 1;
        i += 1;
        v += 1;
    } while (i < 4U);
    craft->num_hover_pts = 1;
    craft->thrust_accel = 1.0f;
    craft->boost_accel = 0.6f;
    craft->hover_damp = 0.2f;
    craft->brake_decel = -1.0f;
    craft->cruise_speed = 7.0f;
    craft->max_speed = 17.0f;
    craft->min_speed = 0.0f;
    craft->boost_speed = 6.0f;
    craft->accel_rate = 0.05f;
    craft->decel_rate = 0.07f;
    craft->hover_height = 0.5f;
    craft->hover_min = 0.3f;
    craft->hover_spring = 1.5f;
    craft->hover_max_step = 1.3f;
    craft->hover_vel_bias = -0.01f;
    craft->pitch_max = 5.0f;
    craft->pitch_min = -5.0f;
    craft->pitch_rate = 10.0f;
    craft->pitch_damp = 0.5f;
    craft->pitch_return = 5.0f;
    craft->pitch_bias = 0.0f;
    craft->roll_max = 15.0f;
    craft->roll_min = -15.0f;
    craft->roll_rate = 12.0f;
    craft->roll_damp = 3.0f;
    craft->roll_return = 5.0f;
    craft->bank_scale = 1.0f;
    craft->bank_damp = 1.0f;
    craft->yaw_damp = 5.0f;
    craft->yaw_rate = 90.0f;
    craft->primary_weapon = 0;
    craft->turret_pitch_max = 15.0f;
    craft->turret_pitch_min = -5.0f;
    craft->fire_cooldown = 0.2f;
    craft->turret_pitch_rate = 22.0f;
    craft->turret_yaw_limit = 0.0f;
    craft->turret_yaw_rate = 0.0f;
    craft->secondary_weapon = k_craft_secondary_weapons[craft->craft_type];
    craft->weapon_flags = 0;
    craft->max_ammo = k_craft_secondary_ammo[craft->craft_type];
    craft->max_shield = 500.0f;
    craft->shield_regen = 50.0f;
}

void craft_cfg_init_swamp_speeder(CraftCfgGround *craft) {
    u32 i;
    Vec3f *v;
    f32 *f;

    craft->craft_type = 9;
    craft->flags = 0x20213B;
    i = 0;
    f = craft->hover_radii;
    v = craft->hover_pts;
    do {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        *f = 2.0f;
        f += 1;
        i += 1;
        v += 1;
    } while (i < 4U);
    craft->num_hover_pts = 1;
    craft->thrust_accel = 1.6f;
    craft->boost_accel = 1.6f;
    craft->brake_decel = -1.6f;
    craft->cruise_speed = 35.0f;
    craft->max_speed = 50.0f;
    craft->min_speed = 0.0f;
    craft->boost_speed = 50.0f;
    craft->accel_rate = 0.01f;
    craft->decel_rate = 0.01f;
    craft->hover_height = 0.6f;
    craft->hover_min = 0.1f;
    craft->hover_spring = 5.0f;
    craft->hover_damp = 0.2f;
    craft->hover_max_step = 4.0f;
    craft->hover_vel_bias = -0.0001f;
    craft->pitch_max = 5.0f;
    craft->pitch_min = -5.0f;
    craft->pitch_rate = 25.0f;
    craft->pitch_damp = 0.5f;
    craft->pitch_return = 5.0f;
    craft->pitch_bias = 0.0f;
    craft->roll_max = 10.0f;
    craft->roll_min = -10.0f;
    craft->roll_rate = 20.0f;
    craft->roll_damp = 3.0f;
    craft->roll_return = 5.0f;
    craft->bank_scale = 1.5f;
    craft->bank_damp = 0.5f;
    craft->yaw_damp = 5.0f;
    craft->yaw_rate = 50.0f;
    craft->primary_weapon = 0;
    craft->turret_pitch_max = 20.0f;
    craft->turret_pitch_min = -10.0f;
    craft->fire_cooldown = 0.2f;
    craft->turret_pitch_rate = 50.0f;
    craft->turret_yaw_limit = 45.0f;
    craft->turret_yaw_rate = 50.0f;
    craft->secondary_weapon = k_craft_secondary_weapons[craft->craft_type];
    craft->weapon_flags = 0;
    craft->max_ammo = k_craft_secondary_ammo[craft->craft_type];
    craft->max_shield = 320.0f;
    craft->shield_regen = 32.0f;
}

static __inline__ Player *get_player(World *g, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(g->players[idx], Player);
}

static __inline__ void vec3_set(GroundVec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void vec3_add_scaled(GroundVec3 *dst, GroundVec3 *src, f32 s) {
    dst->x += src->x * s;
    dst->y += src->y * s;
    dst->z += src->z * s;
}

static __inline__ Player *get_player_arr(F5_PTR_CELL(Player) *arr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(arr[idx], Player);
}

static __inline__ s32 has_pt(Player *p, u32 idx) {
    if (idx < p->num_pts) {
        return 1;
    }
    return 0;
}

static __inline__ void call_xform(Mtx4f *m, Player *p, u32 idx, GroundVec3 *out) {
    mtx34_transform_point(m, &p->pts[idx], out);
}

f32 craft_sample_ground_surface(Craft *craft, HitInfo *hit) {

    GroundVec3Pad sample_pt;
    Mtx4f craft_mtx;
    GroundHitInfoPad sample_hit;
    GroundVec3Pad sector_pos;
    GroundVec3Pad avg_normal;
    GroundVec3Pad probe_pos;
    GroundVec3Pad probe_dir;
    GroundHitInfoPad probe_hit;
    f32 ret = 0.0f;
    f32 hit_y;
    F5_PTR_CELL(Player) *players;

    if (g_is_indoor_sector_level == 0) {
        Player *p0 = F5_PTR_GET(((World *)g_player_craft_mgr)->players[0], Player);
        players = ((World *)g_player_craft_mgr)->players;
        if (p0->flags & 4) {
            if (p0->num_pts >= 2U) {
                u32 i;
                f32 best_diff;
                GroundVec3 *pt_out;
                ret = -9999999.0f;
                pose_to_mtx34_scaled(&craft_mtx, craft, 1.0f);
                best_diff = 9999999.0f;
                pt_out = &sample_pt.v;
                for (i = 0; i < p0->num_pts; i++) {
                    f32 h;
                    if (has_pt(p0, i)) {
                        call_xform(&craft_mtx, p0, i, pt_out);
                    }
                    h = world_get_ground_height(pt_out, F5_PTR_GET(craft->model_vis, CraftModelVis)->sector_id, &sample_hit.h);
                    if (fabsf(h - sample_pt.v.y) < best_diff) {
                        ret = h;
                        craft->prev_norm = sample_hit.h.normal;
                        if (hit != NULL) {
                            *hit = sample_hit.h;
                        }
                    }
                }
                craft->ground_y = ret;
                craft->ground_norm = craft->prev_norm;
                return ret;
            } else {
                ret = world_get_ground_height(craft, F5_PTR_GET(craft->model_vis, CraftModelVis)->sector_id, hit);
                craft->ground_y = ret;
                craft->ground_norm = hit->normal;
                return ret;
            }
        }
    }

    if (g_is_indoor_sector_level != 0 || !(get_player_arr(players, craft->player_idx)->flags & 8)) {
        ret = world_get_ground_height(craft, F5_PTR_GET(craft->model_vis, CraftModelVis)->sector_id, hit);
        if (ret == -690000.0f) {
            if (g_is_indoor_sector_level != 0 && (get_player(((World *)g_player_craft_mgr), craft->player_idx)->flags & 8)) {
                SectorOriginHdr *sector_hdr = F5_PTR_GET(F5_PTR_GET(g_world_sector, WorldSectorRef)->hdr, SectorOriginHdr);
                sector_pos.v.x = craft->pos.x / 10.0f + sector_hdr->off_x;
                sector_pos.v.y = craft->pos.z / 10.0f + sector_hdr->off_y;
                sector_pos.v.z = -craft->pos.y / 10.0f + sector_hdr->off_z;
                F5_PTR_GET(craft->model_vis, CraftModelVis)->sector_id = world_find_sector(&sector_pos.v, F5_PTR_GET(craft->model_vis, CraftModelVis)->sector_id);
                ret = craft->ground_dist;
            } else {
                ret = ((World *)g_player_craft_mgr)->max_y;
                craft->ground_y = ret;
                craft->ground_norm = hit->normal;
            }
        } else {
            craft->ground_y = ret;
            craft->ground_norm = hit->normal;
        }
        return ret;
    } else {
        f32 count;
        if (g_is_indoor_sector_level == 0 && g_has_heightmap_terrain == 0) {
            if (hit != NULL) {
                vec3_set(&hit->normal, 0.0f, 1.0f, 0.0f);
            }
            craft->ground_y = ((World *)g_player_craft_mgr)->max_y;
            vec3_set(&craft->ground_norm, 0.0f, 1.0f, 0.0f);
            return ((World *)g_player_craft_mgr)->max_y;
        }
        avg_normal.v.x = 0.0f;
        avg_normal.v.y = 0.0f;
        avg_normal.v.z = 0.0f;
        count = 0.0f;
        if (F5_U32_B2(&get_player(((World *)g_player_craft_mgr), craft->player_idx)->flags) & 1) {
            f32 h;
            f32 offset;
            f32 inv;
            probe_pos.v = craft->pos;
            h = terrain_get_height_with_water(probe_pos.v.x, probe_pos.v.z, &probe_hit.h);
            craft->ground_y = h;
            craft->ground_norm = probe_hit.h.normal;
            if (get_player(((World *)g_player_craft_mgr), craft->player_idx)->craft_type == CRAFT_TF_GUNBOAT) {
                offset = 0.5f;
            } else {
                offset = 0.0f;
            }
            ret = h + offset;
            if (probe_hit.h.surface != 3 || probe_hit.h.normal.y < 0.9f) {
                hit->normal = craft->prev_norm;
                avg_normal.v.x = 0.0f;
                avg_normal.v.z = 0.0f;
                avg_normal.v.y = 1.0f;
                hit->pos = craft->pos;
                hit->pos.y = ret;
                return ret;
            }
            avg_normal.v = probe_hit.h.normal;
            probe_pos.v = craft->pos;
            vec3_add_scaled(&probe_pos.v, &craft->fwd, 2.0f);
            count += 1.0f;
            h = terrain_get_height_with_water(probe_pos.v.x, probe_pos.v.z, &probe_hit.h) + offset;
            if (probe_hit.h.surface == 3 && probe_hit.h.normal.y > 0.9f) {
                ret += h;
                count += 1.0f;
                avg_normal.v.x += probe_hit.h.normal.x;
                avg_normal.v.y += probe_hit.h.normal.y;
                avg_normal.v.z += probe_hit.h.normal.z;
            }
            probe_pos.v = craft->pos;
            vec3_add_scaled(&probe_pos.v, &craft->fwd, -2.0f);
            h = terrain_get_height_with_water(probe_pos.v.x, probe_pos.v.z, &probe_hit.h) + offset;
            if (probe_hit.h.surface == 3 && probe_hit.h.normal.y > 0.9f) {
                ret += h;
                count += 1.0f;
                avg_normal.v.x += probe_hit.h.normal.x;
                avg_normal.v.y += probe_hit.h.normal.y;
                avg_normal.v.z += probe_hit.h.normal.z;
            }
            probe_pos.v = craft->pos;
            vec3_add_scaled(&probe_pos.v, &craft->right, 2.0f);
            h = terrain_get_height_with_water(probe_pos.v.x, probe_pos.v.z, &probe_hit.h) + offset;
            if (probe_hit.h.surface == 3 && probe_hit.h.normal.y > 0.9f) {
                ret += h;
                count += 1.0f;
                avg_normal.v.x += probe_hit.h.normal.x;
                avg_normal.v.y += probe_hit.h.normal.y;
                avg_normal.v.z += probe_hit.h.normal.z;
            }
            probe_pos.v = craft->pos;
            vec3_add_scaled(&probe_pos.v, &craft->right, -2.0f);
            h = terrain_get_height_with_water(probe_pos.v.x, probe_pos.v.z, &probe_hit.h) + offset;
            if (probe_hit.h.surface == 3 && probe_hit.h.normal.y > 0.9f) {
                ret += h;
                count += 1.0f;
                avg_normal.v.x += probe_hit.h.normal.x;
                avg_normal.v.y += probe_hit.h.normal.y;
                avg_normal.v.z += probe_hit.h.normal.z;
            }
            inv = 1.0f / count;
            ret *= inv;
            avg_normal.v.x *= inv;
            avg_normal.v.y *= inv;
            avg_normal.v.z *= inv;
            vec3_normalize(&avg_normal.v);
        } else {
            f32 h;
            f32 inv_len;
            s32 found;
            s32 i;
            f32 inv;
            F5_PTR_GET(((World *)g_player_craft_mgr)->players[0], Player)->flags &= ~0x40000000;
            h = world_get_ground_height(craft, F5_PTR_GET(craft->model_vis, CraftModelVis)->sector_id, &probe_hit.h);
            probe_pos.v = craft->fwd;
            found = 0;
            inv_len = 1.0f / sqrtf(probe_pos.v.x * probe_pos.v.x + probe_pos.v.y * probe_pos.v.y + probe_pos.v.z * probe_pos.v.z);
            probe_pos.v.x *= inv_len;
            probe_pos.v.z *= inv_len;
            probe_pos.v.y = 20.0f;
            craft->ground_y = h;
            craft->ground_norm = probe_hit.h.normal;
            probe_dir.v = probe_pos.v;
            for (i = 0; i < 4; i++) {
                f32 s = (f32)i * 3.0f * 20.0f;
                probe_pos.v = probe_dir.v;
                probe_pos.v.x *= s;
                probe_pos.v.z *= s;
                if (terrain_raycast(craft, &probe_pos.v, &probe_hit.h, 0xFF) != 0 &&
                    (u32)(probe_hit.h.surface - 1) < 2U &&
                    probe_hit.h.normal.y < -0.8f &&
                    probe_hit.h.dist <= 30.0f) {
                    if (probe_hit.h.surface == 2) {
                        found = 1;
                        hit_y = probe_hit.h.pos.y;
                        probe_hit.h.normal.x = -probe_hit.h.normal.x;
                        probe_hit.h.normal.y = -probe_hit.h.normal.y;
                        probe_hit.h.normal.z = -probe_hit.h.normal.z;
                    }
                    count += 1.0f;
                    ret += probe_hit.h.pos.y;
                    avg_normal.v.x += probe_hit.h.normal.x;
                    avg_normal.v.y += probe_hit.h.normal.y;
                    avg_normal.v.z += probe_hit.h.normal.z;
                }
            }
            if (found != 0) {
                F5_PTR_GET(((World *)g_player_craft_mgr)->players[0], Player)->flags |= 0x40000000;
            } else {
                probe_dir.v = craft->right;
                probe_dir.v.y = 20.0f;
                for (i = 1; i < 3; i++) {
                    f32 s = (f32)i * 2.0f;
                    f32 hy;
                    probe_pos.v = probe_dir.v;
                    probe_pos.v.x = probe_pos.v.x * s + craft->pos.x;
                    probe_pos.v.y += craft->pos.y;
                    probe_pos.v.z = probe_pos.v.z * s + craft->pos.z;
                    hy = terrain_get_height_with_water(probe_pos.v.x, probe_pos.v.z, &probe_hit.h);
                    probe_hit.h.pos.y = hy;
                    probe_hit.h.pos.x = probe_pos.v.x;
                    probe_hit.h.pos.z = probe_pos.v.z;
                    if (probe_hit.h.normal.y > 0.8f) {
                        f32 dx = probe_pos.v.x - craft->pos.x;
                        f32 dy = hy - craft->pos.y;
                        f32 dz = probe_pos.v.z - craft->pos.z;
                        if (dx * dx + dy * dy + dz * dz <= 900.0f) {
                            ret += hy;
                            count += 1.0f;
                            avg_normal.v.x += probe_hit.h.normal.x;
                            avg_normal.v.y += probe_hit.h.normal.y;
                            avg_normal.v.z += probe_hit.h.normal.z;
                        }
                    }
                }
                probe_dir.v.x = -probe_dir.v.x;
                probe_dir.v.z = -probe_dir.v.z;
                for (i = 1; i < 3; i++) {
                    f32 s = (f32)i * 2.0f;
                    f32 hy;
                    probe_pos.v = probe_dir.v;
                    probe_pos.v.x = probe_pos.v.x * s + craft->pos.x;
                    probe_pos.v.y += craft->pos.y;
                    probe_pos.v.z = probe_pos.v.z * s + craft->pos.z;
                    hy = terrain_get_height_with_water(probe_pos.v.x, probe_pos.v.z, &probe_hit.h);
                    probe_hit.h.pos.y = hy;
                    probe_hit.h.pos.x = probe_pos.v.x;
                    probe_hit.h.pos.z = probe_pos.v.z;
                    if (probe_hit.h.normal.y > 0.8f) {
                        f32 dx = probe_pos.v.x - craft->pos.x;
                        f32 dy = hy - craft->pos.y;
                        f32 dz = probe_pos.v.z - craft->pos.z;
                        if (dx * dx + dy * dy + dz * dz <= 900.0f) {
                            ret += hy;
                            count += 1.0f;
                            avg_normal.v.x += probe_hit.h.normal.x;
                            avg_normal.v.y += probe_hit.h.normal.y;
                            avg_normal.v.z += probe_hit.h.normal.z;
                        }
                    }
                }
            }
            if (count == 0.0f) {
                return world_get_ground_height(craft, F5_PTR_GET(craft->model_vis, CraftModelVis)->sector_id, hit);
            }
            inv = 1.0f / count;
            ret *= inv;
            avg_normal.v.x *= inv;
            avg_normal.v.y *= inv;
            avg_normal.v.z *= inv;
            if (found != 0) {
                ret = hit_y;
            }
        }
        hit->normal = avg_normal.v;
        hit->pos = craft->pos;
        hit->pos.y = ret;
        return ret;
    }
}

static inline void vec3_set_u15(HeightVec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void vec3_neg(HeightVec3 *v) {
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static inline void vec3_add(HeightVec3 *dst, HeightVec3 *a) {
    dst->x += a->x;
    dst->y += a->y;
    dst->z += a->z;
}

static inline void get_world_bounds(HeightVec3 *minB, HeightVec3 *maxB, HeightVec3 *halfSize) {

    f32 maxX = (((f32)F5_PTR_GET(g_terrain_state.dims, HeightTerrainDims)->w - g_terrain_state.offX) * 4.0f) / g_terrain_state.scaleX - 10.0f;
    minB->x = (-g_terrain_state.offX * 4.0f) / g_terrain_state.scaleX + 10.0f;
    maxB->x = (((f32)F5_PTR_GET(g_terrain_state.dims, HeightTerrainDims)->h - g_terrain_state.offZ) * 4.0f) / g_terrain_state.scaleZ - 10.0f;
    minB->z = (-g_terrain_state.offZ * 4.0f) / g_terrain_state.scaleZ + 10.0f;
    maxB->z = maxB->x;
    minB->y = ((HeightPlayerBounds *)g_player_craft_mgr)->min_y;
    maxB->y = ((HeightPlayerBounds *)g_player_craft_mgr)->max_y;
    halfSize->x = (maxX - minB->x) * 0.5f;
    halfSize->y = minB->y * 0.5f;
    halfSize->z = (maxB->z - minB->z) * 0.5f;
}

static inline s32 check_bounds(f32 x, f32 z) {
    if (g_has_heightmap_terrain != 0) {
        HeightVec3 minB;
        HeightVec3 maxB;
        HeightVec3 halfSize;

        get_world_bounds(&minB, &maxB, &halfSize);
        if (x < minB.x || z < minB.z || x > maxB.x || z > maxB.z) {
            return 0;
        }
    }
    return 1;
}

f32 world_get_ground_height(HeightVec3 *pos, u16 sector_id, HeightQueryHit *out_hit) {

    if (!check_bounds(pos->x, pos->z)) {
        if (out_hit != NULL) {
            vec3_set_u15(&out_hit->normal, 0.0f, 1.0f, 0.0f);
            out_hit->type = 1;
            vec3_set_u15(&out_hit->pos, pos->x, 0.0f, pos->z);
        }
        return 0.0f;
    }

    if (g_is_indoor_sector_level != 0) {
        HeightVec3 dir;
        HeightQueryHit hit;

        vec3_set_u15(&dir, 0.0f, 1000.0f, 0.0f);
        if (sector_coll_raycast(sector_id, pos, &dir, &hit, 0x23F) != 0) {
            if (out_hit != NULL) {
                *out_hit = hit;
                vec3_neg(&out_hit->normal);
            }
            return hit.pos.y;
        }
        dir.y = -1.0f;
        if (sector_coll_raycast(sector_id, pos, &dir, &hit, 0x23F) != 0) {
            if (out_hit != NULL) {
                *out_hit = hit;
                vec3_neg(&out_hit->normal);
            }
            return hit.pos.y;
        }
        {
            HeightVec3 start = *pos;
            vec3_add(&start, &dir);
            dir.y = 1000.0f;
            if (sector_coll_raycast(hit.sector_id, &start, &dir, &hit, 0x23F) != 0) {
                if (out_hit != NULL) {
                    *out_hit = hit;
                    vec3_neg(&out_hit->normal);
                }
                return hit.pos.y;
            }
        }
        if (out_hit != NULL) {
            vec3_set_u15(&out_hit->normal, 0.0f, 1.0f, 0.0f);
        }
        if (g_current_level_id != LEVEL_BONUS_2) {
            return -690000.0f;
        }
        return g_fallback_ground_y;
    }

    if (g_has_heightmap_terrain == 0) {
        if (out_hit != NULL) {
            vec3_set_u15(&out_hit->normal, 0.0f, 1.0f, 0.0f);
        }
        return g_fallback_ground_y;
    }
    return terrain_get_height_with_water(pos->x, pos->z, out_hit);
}

static inline CraftAmbientObj *get_ship(CraftAmbientMgr *mgr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->ships[idx], CraftAmbientObj);
}

f32 player_craft_get_ambient_brightness(u32 idx) {

    CraftAmbientObj *obj = get_ship(((CraftAmbientMgr *)g_player_craft_mgr), idx);
    CraftAmbientRgb *sub = F5_PTR_GET(obj->ambient, CraftAmbientRgb);
    f32 x = sub->x;
    f32 y = sub->y;
    f32 z = sub->z;

    return sqrtf(x * x + y * y + z * z) / 1.7320508f;
}
