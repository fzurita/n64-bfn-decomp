/* Merged Pure-C TU: overlay/fx/craft_configs (17 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

typedef struct {
    Vec3f v;
    u8 pad[0x40 - 0xC];
} GroundVec3Pad;

typedef struct {
    f32 m[4][4];
} Mtx4f;

typedef struct {
    u16 surface;
    u16 surface_flags;
    Vec3f pos;
    Vec3f normal;
    u32 ray_t;
    f32 dist;
    u32 ray_t_extra[2];
    u16 sector_id;
    u32 obj_id;
} SurfHitInfo;

typedef struct {
    SurfHitInfo h;
    u8 pad[0x40 - 0x34];
} GroundHitInfoPad;

typedef struct {
    u8 pad0[0xE];
    u16 sector_id;
} CraftModelVis;

typedef struct {
    Vec3f pos;          /* 0x000 */
    Vec3f fwd;          /* 0x00C */
    u8 pad18[0x18];
    F5_PTR_CELL(CraftModelVis) model_vis; /* 0x030 */
    u8 pad34[0x10];
    Vec3f right;        /* 0x044 */
    u8 pad50[0xC8];
    Vec3f prev_norm;    /* 0x118 */
    f32 ground_dist;    /* 0x124 */
    f32 ground_y;       /* 0x128 */
    Vec3f ground_norm;  /* 0x12C */
    u32 player_idx;     /* 0x138 */
    u8 pad13C[0x28];
    Vec3f ambient_rgb;  /* 0x164 */
} PlayerCraftState;

typedef struct {
    u8 pad0[0x28];
    Vec3f hover_pts[4]; /* 0x028 */
    f32 hover_radii[4]; /* 0x058 */
    u32 num_hover_pts;  /* 0x068 */
    F5_PTR_CELL(PlayerCraftState) craft; /* 0x06C */
    f32 min_speed;      /* 0x070 */
    f32 max_speed;      /* 0x074 */
    f32 cruise_speed;   /* 0x078 */
    f32 boost_speed;    /* 0x07C */
    f32 accel_rate;     /* 0x080 */
    f32 decel_rate;     /* 0x084 */
    f32 thrust_accel;   /* 0x088 */
    f32 boost_accel;    /* 0x08C */
    f32 brake_decel;    /* 0x090 */
    f32 yaw_rate;       /* 0x094 */
    f32 pitch_min;      /* 0x098 */
    f32 pitch_max;      /* 0x09C */
    f32 pitch_rate;     /* 0x0A0 */
    f32 pitch_damp;     /* 0x0A4 */
    f32 pitch_return;   /* 0x0A8 */
    f32 pitch_bias;     /* 0x0AC */
    f32 roll_min;       /* 0x0B0 */
    f32 roll_max;       /* 0x0B4 */
    f32 roll_rate;      /* 0x0B8 */
    f32 roll_damp;      /* 0x0BC */
    f32 roll_return;    /* 0x0C0 */
    f32 bank_scale;     /* 0x0C4 */
    f32 bank_damp;      /* 0x0C8 */
    f32 yaw_damp;       /* 0x0CC */
    f32 turret_pitch_max;  /* 0x0D0 */
    f32 turret_pitch_min;  /* 0x0D4 */
    f32 turret_pitch_rate; /* 0x0D8 */
    f32 turret_yaw_limit;  /* 0x0DC */
    f32 turret_yaw_rate;   /* 0x0E0 */
    f32 fire_cooldown;  /* 0x0E4 */
    s16 max_ammo;       /* 0x0E8 */
    f32 max_shield;     /* 0x0EC */
    f32 shield_regen;   /* 0x0F0 */
    f32 hover_height;   /* 0x0F4 */
    f32 hover_min;      /* 0x0F8 */
    f32 hover_spring;   /* 0x0FC */
    f32 hover_damp;     /* 0x100 */
    f32 hover_max_step; /* 0x104 */
    f32 hover_vel_bias; /* 0x108 */
    s32 primary_weapon; /* 0x10C */
    s32 secondary_weapon; /* 0x110 */
    s32 weapon_flags;   /* 0x114 */
    s32 craft_type;     /* 0x118 */
    u8 pad11C[4];
    u32 flags;          /* 0x120 */
} PlayerCraftSlot;

typedef struct {
    u8 pad0[0x13C];
    f32 min_y;          /* 0x13C */
    f32 max_y;          /* 0x140 */
    u8 pad144[0x6C];
    F5_PTR_CELL(PlayerCraftSlot) players[2]; /* 0x1B0 */
} PlayerCraftMgr;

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

extern u8 k_craft_secondary_ammo[];
extern u8 k_craft_secondary_weapons[];
extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern F5_PTR_CELL(void) g_world_sector;
extern u8 g_current_level_id;
extern HeightTerrainState g_terrain_state;
extern f32 g_fallback_ground_y;

extern void *memcpy(void *, const void *, u32);
extern f32 vec3_normalize(Vec3f *);
extern u16 world_find_sector(Vec3f *, u16);
extern void pose_to_mtx34_scaled(Mtx4f *, PlayerCraftState *, f32);
extern void mtx34_transform_point(Mtx4f *, Vec3f *, Vec3f *);
extern s32 terrain_raycast(PlayerCraftState *, Vec3f *, SurfHitInfo *, s32);
extern s32 sector_coll_raycast(u16, Vec3f *, Vec3f *, SurfHitInfo *, s32);
f32 world_get_ground_height(Vec3f *pos, u16 sector_id, SurfHitInfo *out_hit);

extern f32 terrain_get_height_with_water(f32, f32, void *);
extern u8 g_player_craft_mgr[];

void craft_cfg_init_default(PlayerCraftSlot *craft) {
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

void craft_cfg_init_stap(PlayerCraftSlot *craft) {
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

void craft_cfg_init_gunboat(PlayerCraftSlot *craft) {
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

void craft_cfg_init_aat(PlayerCraftSlot *craft) {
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

void craft_cfg_init_gian(PlayerCraftSlot *craft) {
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

void craft_cfg_init_gian_indoor(PlayerCraftSlot *craft) {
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

static __inline__ void add_point(PlayerCraftSlot *craft, Vec3f *pt, f32 radius) {
    if (craft->num_hover_pts < 4U) {
        memcpy(&craft->hover_pts[craft->num_hover_pts], pt, sizeof(Vec3f));
        craft->hover_radii[craft->num_hover_pts] = radius;
        craft->num_hover_pts++;
    }
}

void craft_cfg_init_bomber(PlayerCraftSlot *craft) {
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

void craft_cfg_init_n1_starfighter(PlayerCraftSlot *craft) {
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

void craft_cfg_init_royal_starfighter(PlayerCraftSlot *craft) {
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

void craft_cfg_init_sith_infiltrator(PlayerCraftSlot *craft) {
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

void craft_cfg_init_police_cruiser(PlayerCraftSlot *craft) {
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

void craft_cfg_init_flash_speeder(PlayerCraftSlot *craft) {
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

void craft_cfg_init_flash_speeder_indoor(PlayerCraftSlot *craft) {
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

void craft_cfg_init_swamp_speeder(PlayerCraftSlot *craft) {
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

static __inline__ PlayerCraftSlot *get_player(PlayerCraftMgr *g, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(g->players[idx], PlayerCraftSlot);
}

static __inline__ void vec3_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void vec3_add_scaled(Vec3f *dst, Vec3f *src, f32 s) {
    dst->x += src->x * s;
    dst->y += src->y * s;
    dst->z += src->z * s;
}

static __inline__ PlayerCraftSlot *get_player_arr(F5_PTR_CELL(PlayerCraftSlot) *arr, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(arr[idx], PlayerCraftSlot);
}

static __inline__ s32 has_pt(PlayerCraftSlot *p, u32 idx) {
    if (idx < p->num_hover_pts) {
        return 1;
    }
    return 0;
}

static __inline__ void call_xform(Mtx4f *m, PlayerCraftSlot *p, u32 idx, Vec3f *out) {
    mtx34_transform_point(m, &p->hover_pts[idx], out);
}

f32 craft_sample_ground_surface(PlayerCraftState *craft, SurfHitInfo *hit) {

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
    F5_PTR_CELL(PlayerCraftSlot) *players;

    if (g_is_indoor_sector_level == 0) {
        PlayerCraftSlot *p0 = F5_PTR_GET(((PlayerCraftMgr *)g_player_craft_mgr)->players[0], PlayerCraftSlot);
        players = ((PlayerCraftMgr *)g_player_craft_mgr)->players;
        if (p0->flags & 4) {
            if (p0->num_hover_pts >= 2U) {
                u32 i;
                f32 best_diff;
                Vec3f *pt_out;
                ret = -9999999.0f;
                pose_to_mtx34_scaled(&craft_mtx, craft, 1.0f);
                best_diff = 9999999.0f;
                pt_out = &sample_pt.v;
                for (i = 0; i < p0->num_hover_pts; i++) {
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
                ret = world_get_ground_height(&craft->pos, F5_PTR_GET(craft->model_vis, CraftModelVis)->sector_id, hit);
                craft->ground_y = ret;
                craft->ground_norm = hit->normal;
                return ret;
            }
        }
    }

    if (g_is_indoor_sector_level != 0 || !(get_player_arr(players, craft->player_idx)->flags & 8)) {
        ret = world_get_ground_height(&craft->pos, F5_PTR_GET(craft->model_vis, CraftModelVis)->sector_id, hit);
        if (ret == -690000.0f) {
            if (g_is_indoor_sector_level != 0 && (get_player(((PlayerCraftMgr *)g_player_craft_mgr), craft->player_idx)->flags & 8)) {
                SectorOriginHdr *sector_hdr = F5_PTR_GET(F5_PTR_GET(g_world_sector, WorldSectorRef)->hdr, SectorOriginHdr);
                sector_pos.v.x = craft->pos.x / 10.0f + sector_hdr->off_x;
                sector_pos.v.y = craft->pos.z / 10.0f + sector_hdr->off_y;
                sector_pos.v.z = -craft->pos.y / 10.0f + sector_hdr->off_z;
                F5_PTR_GET(craft->model_vis, CraftModelVis)->sector_id = world_find_sector(&sector_pos.v, F5_PTR_GET(craft->model_vis, CraftModelVis)->sector_id);
                ret = craft->ground_dist;
            } else {
                ret = ((PlayerCraftMgr *)g_player_craft_mgr)->max_y;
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
            craft->ground_y = ((PlayerCraftMgr *)g_player_craft_mgr)->max_y;
            vec3_set(&craft->ground_norm, 0.0f, 1.0f, 0.0f);
            return ((PlayerCraftMgr *)g_player_craft_mgr)->max_y;
        }
        avg_normal.v.x = 0.0f;
        avg_normal.v.y = 0.0f;
        avg_normal.v.z = 0.0f;
        count = 0.0f;
        if (F5_U32_B2(&get_player(((PlayerCraftMgr *)g_player_craft_mgr), craft->player_idx)->flags) & 1) {
            f32 h;
            f32 offset;
            f32 inv;
            probe_pos.v = craft->pos;
            h = terrain_get_height_with_water(probe_pos.v.x, probe_pos.v.z, &probe_hit.h);
            craft->ground_y = h;
            craft->ground_norm = probe_hit.h.normal;
            if (get_player(((PlayerCraftMgr *)g_player_craft_mgr), craft->player_idx)->craft_type == CRAFT_TF_GUNBOAT) {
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
            F5_PTR_GET(((PlayerCraftMgr *)g_player_craft_mgr)->players[0], PlayerCraftSlot)->flags &= ~0x40000000;
            h = world_get_ground_height(&craft->pos, F5_PTR_GET(craft->model_vis, CraftModelVis)->sector_id, &probe_hit.h);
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
                F5_PTR_GET(((PlayerCraftMgr *)g_player_craft_mgr)->players[0], PlayerCraftSlot)->flags |= 0x40000000;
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
                return world_get_ground_height(&craft->pos, F5_PTR_GET(craft->model_vis, CraftModelVis)->sector_id, hit);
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

static inline void vec3_neg(Vec3f *v) {
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static inline void vec3_add(Vec3f *dst, Vec3f *a) {
    dst->x += a->x;
    dst->y += a->y;
    dst->z += a->z;
}

static inline void get_world_bounds(Vec3f *minB, Vec3f *maxB, Vec3f *halfSize) {

    f32 maxX = (((f32)F5_PTR_GET(g_terrain_state.dims, HeightTerrainDims)->w - g_terrain_state.offX) * 4.0f) / g_terrain_state.scaleX - 10.0f;
    minB->x = (-g_terrain_state.offX * 4.0f) / g_terrain_state.scaleX + 10.0f;
    maxB->x = (((f32)F5_PTR_GET(g_terrain_state.dims, HeightTerrainDims)->h - g_terrain_state.offZ) * 4.0f) / g_terrain_state.scaleZ - 10.0f;
    minB->z = (-g_terrain_state.offZ * 4.0f) / g_terrain_state.scaleZ + 10.0f;
    maxB->z = maxB->x;
    minB->y = ((PlayerCraftMgr *)g_player_craft_mgr)->min_y;
    maxB->y = ((PlayerCraftMgr *)g_player_craft_mgr)->max_y;
    halfSize->x = (maxX - minB->x) * 0.5f;
    halfSize->y = minB->y * 0.5f;
    halfSize->z = (maxB->z - minB->z) * 0.5f;
}

static inline s32 check_bounds(f32 x, f32 z) {
    if (g_has_heightmap_terrain != 0) {
        Vec3f minB;
        Vec3f maxB;
        Vec3f halfSize;

        get_world_bounds(&minB, &maxB, &halfSize);
        if (x < minB.x || z < minB.z || x > maxB.x || z > maxB.z) {
            return 0;
        }
    }
    return 1;
}

f32 world_get_ground_height(Vec3f *pos, u16 sector_id, SurfHitInfo *out_hit) {

    if (!check_bounds(pos->x, pos->z)) {
        if (out_hit != NULL) {
            vec3_set(&out_hit->normal, 0.0f, 1.0f, 0.0f);
            out_hit->surface = 1;
            vec3_set(&out_hit->pos, pos->x, 0.0f, pos->z);
        }
        return 0.0f;
    }

    if (g_is_indoor_sector_level != 0) {
        Vec3f dir;
        SurfHitInfo hit;

        vec3_set(&dir, 0.0f, 1000.0f, 0.0f);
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
            Vec3f start = *pos;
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
            vec3_set(&out_hit->normal, 0.0f, 1.0f, 0.0f);
        }
        if (g_current_level_id != LEVEL_BONUS_2) {
            return -690000.0f;
        }
        return g_fallback_ground_y;
    }

    if (g_has_heightmap_terrain == 0) {
        if (out_hit != NULL) {
            vec3_set(&out_hit->normal, 0.0f, 1.0f, 0.0f);
        }
        return g_fallback_ground_y;
    }
    return terrain_get_height_with_water(pos->x, pos->z, out_hit);
}

f32 player_craft_get_ambient_brightness(u32 idx) {

    PlayerCraftSlot *obj = get_player(((PlayerCraftMgr *)g_player_craft_mgr), idx);
    PlayerCraftState *sub = F5_PTR_GET(obj->craft, PlayerCraftState);
    f32 x = sub->ambient_rgb.x;
    f32 y = sub->ambient_rgb.y;
    f32 z = sub->ambient_rgb.z;

    return sqrtf(x * x + y * y + z * z) / 1.7320508f;
}
