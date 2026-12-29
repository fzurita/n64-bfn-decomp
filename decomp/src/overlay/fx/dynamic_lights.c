/* Merged Pure-C TU: overlay/game/dynamic_lights (18 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
typedef u8 DynLightFrameRGBA[4];
#include "f5_shared_types.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

typedef struct {
    u8 r;
    u8 g;
    u8 b;
} ColorRGB;

typedef struct {
    ColorRGB c;
    u8 pad[0x40 - 3];
} ColorRGB64;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad[0x40 - 4];
} Color4_64;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

typedef struct {
    Vec3f pos;
    f32 radiusSq;
} Sphere;

typedef struct {
    f32 nx;
    f32 ny;
    f32 nz;
    f32 d;
} FrustumPlane;

typedef struct {
    /* 0x00 */ Vec3f cam_pos;
    /* 0x0C */ u8 pad0C[0x30 - 0x0C];
    /* 0x30 */ FrustumPlane side_plane_0;
    /* 0x40 */ FrustumPlane side_plane_1;
    /* 0x50 */ FrustumPlane side_plane_2;
    /* 0x60 */ FrustumPlane side_plane_3;
    /* 0x70 */ FrustumPlane plane_far;
} CameraFrustum;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ F5_PTR_CELL(CameraFrustum) frustum;
} FrustumRenderCtx;

typedef struct {
    /* 0x00 */ f32 dist_sq;
    /* 0x04 */ s8 idx;
    /* 0x05 */ s8 visible;
    /* 0x06 */ u8 flag;
} VisibleLightEntry;

typedef struct {
    /* 0x00 */ u8 stamp0;
    /* 0x01 */ u8 stamp_frame;
    /* 0x02 */ u8 stamp_alpha;
} LightStamp;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(LightStamp) stamp;
    /* 0x04 */ f32 radius;
    /* 0x08 */ Vec3f pos;
    /* 0x14 */ ColorRGB rgb;
    /* 0x18 */ f32 falloff;
} LightSlot;

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ f32 radius;
    /* 0x10 */ u8 r;
    /* 0x11 */ u8 g;
    /* 0x12 */ u8 b;
} TerrainDynLight;

typedef struct SceneLightNode {
    /* 0x00 */ F5_PTR_CELL(struct SceneLightNode) next;
    /* 0x04 */ u8 state_flag;
    /* 0x08 */ Vec3f pos;
    /* 0x14 */ Vec3f dir;
    /* 0x20 */ Vec3f col;
    /* 0x2C */ f32 radius;
    /* 0x30 */ u8 pad30[0x20];
} SceneLightNode;

typedef struct DynLightNode {
    /* 0x00 */ u32 flags;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ f32 radius;
    /* 0x14 */ s32 owner_id;
    /* 0x18 */ u8 stamp0;
    /* 0x19 */ u8 stamp_frame;
    /* 0x1A */ u8 stamp_alpha;
    /* 0x1B */ u8 stamp_valid;
    /* 0x1C */ union {
        s32 raw;
        u8 rgb[3];
        F5ColorRGBA rgba;
        F5_PTR_CELL(DynLightFrameRGBA) frames;
    } color;
    /* 0x20 */ u8 anim_start;
    /* 0x21 */ u8 anim_end;
    /* 0x22 */ u8 pad22[2];
    /* 0x24 */ f32 anim_speed;
    /* 0x28 */ f32 anim_frame;
    /* 0x2C */ f32 falloff;
    /* 0x30 */ f32 intensity;
    /* 0x34 */ F5_PTR_CELL(void) next;
    /* 0x38 */ F5_PTR_CELL(void) prev;
} DynLightNode;

typedef struct {
    /* 0x0000 */ s16 light_count;
    /* 0x0002 */ u16 visible_count;
    /* 0x0004 */ LightSlot slots[32];
    /* 0x0384 */ SceneLightNode amb_light;
    /* 0x03D4 */ SceneLightNode sky_light;
    /* 0x0424 */ SceneLightNode sun_light;
    /* 0x0474 */ SceneLightNode light_nodes[37]; /* [0..6] visible/scene, [7..36] static pool */
    /* 0x1004 */ s32 frame_light_count;
    /* 0x1008 */ TerrainDynLight terrain_lights[20];
    /* 0x1198 */ u8 pad1198[0x8];
    /* 0x11A0 */ s16 extra_count;
    /* 0x11A2 */ u8 pad11A2[0x6];
    /* 0x11A8 */ DynLightNode nodes[32];
    /* 0x1928 */ s32 count;
    /* 0x192C */ F5_PTR_CELL(void) active_head;
    /* 0x1930 */ F5_PTR_CELL(DynLightNode) free_head;
    /* 0x1934 */ F5_PTR_CELL(SceneLightNode) extra_lights;
} DynLightMgr;

/* Alias-sensitive view of DynLightMgr (void* free_head for TBAA in free helpers) */
typedef struct {
    /* 0x0000 */ u8 pad0[0x1928];
    /* 0x1928 */ s32 count;
    /* 0x192C */ F5_PTR_CELL(void) active_head;
    /* 0x1930 */ F5_PTR_CELL(void) free_head;
} DynLightMgrVoidFree;

typedef struct {
    /* 0x00 */ u8 pad0[0x2E];
    /* 0x2E */ s16 radius;
    /* 0x30 */ s16 x;
    /* 0x32 */ s16 y;
    /* 0x34 */ s16 z;
} SectorLightProbe;

typedef struct {
    /* 0x00 */ u8 pad0[0x12];
    /* 0x12 */ u16 room_count;
    /* 0x14 */ u8 pad14[0x20];
    /* 0x34 */ Vec3f origin;
} SectorHeader;

typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u8 pad02[3];
    /* 0x05 */ u8 base_r;
    /* 0x06 */ u8 base_g;
    /* 0x07 */ u8 base_b;
    /* 0x08 */ u8 add_r;
    /* 0x09 */ u8 add_g;
    /* 0x0A */ u8 add_b;
    /* 0x0B */ u8 pad0B[0x25];
    /* 0x30 */ s16 light_x;
    /* 0x32 */ s16 light_y;
    /* 0x34 */ s16 light_z;
    /* 0x36 */ u8 pad36[4];
    /* 0x3A */ s16 spot_x;
    /* 0x3C */ s16 spot_y;
    /* 0x3E */ s16 spot_z;
    /* 0x40 */ u8 pad40[4];
} SectorRoom;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(SectorHeader) hdr;
    /* 0x04 */ u8 pad04[0xC];
    /* 0x10 */ F5_PTR_CELL(SectorRoom) rooms;
} SectorWorld;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ F5_PTR_CELL(Vec3f) pos_ptr;
} DynLightOwner;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ Vec3f normal;
    /* 0x1C */ u8 pad1C[0x40 - 0x1C];
} AmbientHitInfo;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ Vec3f sun_dir;
} TerrainSunState;

typedef struct {
    /* 0x000 */ u8 pad0[0x44C];
    /* 0x44C */ f32 sun_scale;
    /* 0x450 */ u8 amb_r;
    /* 0x451 */ u8 amb_g;
    /* 0x452 */ u8 amb_b;
} EnvLightingState;

typedef struct ModelMatNode {
    /* 0x00 */ F5_PTR_CELL(struct ModelMatNode) next;
    /* 0x04 */ s32 type;
    /* 0x08 */ u32 mode_flags;
    /* 0x0C */ u32 geo_flags;
    /* 0x10 */ F5_PTR_CELL(SceneLightNode) lights;
    /* 0x14 */ ColorRGB color;
} ModelMatNode;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ F5_PTR_CELL(ModelMatNode) head;
    /* 0x14 */ u8 pad14[0x44 - 0x14];
} ModelPartSlot;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ F5_PTR_CELL(u16) part_count;
    /* 0x18 */ u8 pad18[0x44 - 0x18];
    /* 0x44 */ u16 flags;
} ModelDef;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(ModelDef) model;
    /* 0x04 */ u8 pad04[0xA];
    /* 0x0E */ u16 room_idx;
    /* 0x10 */ ModelPartSlot parts[1];
} ModelInst;

typedef struct {
    /* 0x00 */ u8 pad0[0x44];
    /* 0x44 */ ColorRGB lighting;
} TintSpawn;

typedef struct {
    /* 0x000 */ Vec3f pos;
    /* 0x00C */ u8 padC[0x24];
    /* 0x030 */ F5_PTR_CELL(ModelInst) meta;
    /* 0x034 */ u8 pad34[0x130];
    /* 0x164 */ Vec3f baseCol;
    /* 0x170 */ F5_PTR_CELL(SceneLightNode) lightList;
    /* 0x174 */ u8 pad174[0x10];
    /* 0x184 */ Vec3f curDir;
    /* 0x190 */ Vec3f col190;
    /* 0x19C */ u8 pad19C[0x44];
    /* 0x1E0 */ Vec3f col1E0;
    /* 0x1EC */ u8 pad1EC[0x24];
    /* 0x210 */ SceneLightNode lights[3];
} CraftLitTarget;

typedef struct {
    /* 0x00 */ u8 pad0[0x6C];
    /* 0x6C */ F5_PTR_CELL(CraftLitTarget) target;
} CraftShipRef;






extern u8 g_current_level_id;
extern f32 k_level_craft_ambient_scale[];
extern u8 g_world_frame_counter;
extern u8 g_world_prev_frame_counter;
extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern s32 g_weapon_lights_pal;
extern u8 k_weapon_light_anim_start[];
extern F5_PTR_CELL(TerrainSunState) g_terrain_state;
extern EnvLightingState g_env_lighting_state;
extern F5_PTR_CELL(CraftShipRef) g_player_ship;
extern u8 k_anim_light_frame_start[];

extern void *heap_alloc(s32, s32);
extern void mem_zero_dcache(void *, s32);
extern void pc_hle_idle_forever(void);
extern unsigned int pc_hle_running_thread(void);
extern void terrain_dynlight_apply(TerrainDynLight *);
extern DynLightOwner *actor_get_entry(s32);
extern void terrain_get_height_raw(f32, f32, AmbientHitInfo *);
extern void static_obj_compute_lighting(TintSpawn *, void *, s32);
extern void heap_free(void *);
s32 dyn_light_frustum_test(LightSlot *light_src, VisibleLightEntry *out_vis, FrustumRenderCtx *render_ctx);

extern f32 vec3_normalize(void *);
extern F5Ptr32 g_world_sector;
extern F5_PTR_CELL(void) g_light_mgr;
extern void *hob_inst_get_bounds(void *);

static __inline__ void vec3_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void vec3_set_clamp(Vec3f *v, f32 x, f32 y, f32 z) {
    if (x >= 1.0f) {
        v->x = 1.0f;
    } else {
        v->x = x;
    }
    if (y >= 1.0f) {
        v->y = 1.0f;
    } else {
        v->y = y;
    }
    if (z >= 1.0f) {
        v->z = 1.0f;
    } else {
        v->z = z;
    }
}

DynLightMgr *dyn_light_mgr_create(void) {

    DynLightMgr *mgr;
    u32 i;
    f32 amb_scale;

    mgr = heap_alloc(sizeof(DynLightMgr), 0);
    mem_zero_dcache(mgr, sizeof(DynLightMgr));
    for (i = 0; i < 7; i++) {
        SceneLightNode *p = &mgr->light_nodes[i];
        p->state_flag = 5;
    }
    mgr->amb_light.state_flag = 0;
    vec3_set(&mgr->amb_light.col, 1.0f, 1.0f, 1.0f);
    mgr->sky_light.state_flag = 0;
    amb_scale = k_level_craft_ambient_scale[g_current_level_id - 1];
    vec3_set_clamp(&mgr->sky_light.col, amb_scale, amb_scale, amb_scale);
    mgr->sun_light.state_flag = 1;
    vec3_set(&mgr->sun_light.col, 1.0f, 1.0f, 1.0f);
    vec3_set(&mgr->sun_light.dir, 1.0f, 1.0f, 1.0f);
    vec3_normalize(&mgr->sun_light.dir);
    F5_PTR_SET(mgr->sky_light.next, struct SceneLightNode, &mgr->sun_light);
    F5_PTR_SET(mgr->sun_light.next, struct SceneLightNode, NULL);
    for (i = 0; i < 32; i++) {
        if (i != 0) {
            F5_PTR_SET(mgr->nodes[i].prev, void, &mgr->nodes[i - 1]);
        } else {
            F5_PTR_SET(mgr->nodes[i].prev, void, NULL);
        }
        if (i < 31) {
            F5_PTR_SET(mgr->nodes[i].next, void, &mgr->nodes[i + 1]);
        } else {
            F5_PTR_SET(mgr->nodes[i].next, void, NULL);
        }
    }
    for (i = 0; i < 30; i++) {
        SceneLightNode *p = &mgr->light_nodes[i];
        p->state_flag = 5;
    }
    mgr->frame_light_count = 0;
    F5_PTR_SET(mgr->active_head, void, NULL);
    F5_PTR_SET(mgr->free_head, DynLightNode, &mgr->nodes[0]);
    g_world_frame_counter = 1;
    g_world_prev_frame_counter = 0xCD;
    return mgr;
}


void *dyn_light_collect_visible(DynLightMgr *light_mgr, FrustumRenderCtx *render_ctx)
{
    VisibleLightEntry visible_lights[32];
    VisibleLightEntry *entry;
    s32 i;
    s32 count = 0;
    VisibleLightEntry *vis;
    s32 k;
    for (i = 0; i < light_mgr->light_count; i++)
    {
        entry = &visible_lights[count];
        if (dyn_light_frustum_test(&light_mgr->slots[i], entry, render_ctx) != 0)
        {
            entry->flag = 1;
            entry->idx = i;
            do
            {
                count++;
            }
            while (0);
        }
        else
        {
            F5_PTR_GET(light_mgr->slots[i].stamp, LightStamp)->stamp0 = 1;
            F5_PTR_GET(light_mgr->slots[i].stamp, LightStamp)->stamp_alpha = 0;
        }
    }

    if (g_has_heightmap_terrain != 0)
    {
        s32 n = 20;
        if (count < 20)
        {
            n = count;
        }
        if (n > 0)
        {
            f32 scale = 5.0f;
            TerrainDynLight *dst;
            do
            {
                vis = visible_lights;
            }
            while (0);
            dst = light_mgr->terrain_lights;
            for (k = n; k != 0; k--)
            {
                TerrainDynLight *cur = dst;
                LightSlot *src = &light_mgr->slots[vis->idx];
                dst++;
                dst[-1].pos = src->pos;
                dst[-1].radius = (src->radius * scale) * src->falloff;
                dst[-1].r = src->rgb.r;
                dst[-1].g = src->rgb.g;
                dst[-1].b = src->rgb.b;
                vis++;
                terrain_dynlight_apply(cur);
            }
        }
    }
    k = 0;
    if (count > 6)
    {
        count = 6;
    }
    F5_PTR_SET(light_mgr->extra_lights, SceneLightNode, (void *) 0);
    if (count != 0)
    {
        s32 j = 0;
        SceneLightNode *base = light_mgr->light_nodes;
        if (count > k)
        {
            VisibleLightEntry *vis_node = visible_lights;
            SceneLightNode *node = base;
            k = count;
            do
            {
                LightSlot *src = &light_mgr->slots[vis_node->idx];
                f32 r;
                f32 g;
                f32 b;
                node++;
                F5_PTR_SET(node[-1].next, struct SceneLightNode, node);
                node[-1].pos = src->pos;
                node[-1].radius = src->radius;
                r = ((f32) src->rgb.r) * (1.0f / 255.0f);
                g = ((f32) src->rgb.g) * (1.0f / 255.0f);
                b = ((f32) src->rgb.b) * (1.0f / 255.0f);
                j++;
                node[-1].col.x = (r >= 1.0f) ? (1.0f) : (r);
                node[-1].col.y = (g >= 1.0f) ? (1.0f) : (g);
                node[-1].col.z = (b >= 1.0f) ? (1.0f) : (b);
                vis_node++;
            }
            while ((--k) != 0);
        }
        F5_PTR_SET(light_mgr->amb_light.next, struct SceneLightNode, base);
        {
            s32 last = j - 1;
            SceneLightNode *tail = base;
            tail += last;
            F5_PTR_SET(tail->next, struct SceneLightNode, NULL);
        }
        if (count >= 5)
        {
            F5_PTR_SET(light_mgr->extra_lights, SceneLightNode, &light_mgr->light_nodes[4]);
            F5_PTR_SET(light_mgr->light_nodes[3].next, struct SceneLightNode, (void *) 0);
        }
        light_mgr->visible_count = j;
    }
    else
    {
        F5_PTR_SET(light_mgr->amb_light.next, struct SceneLightNode, (void *) 0);
        light_mgr->visible_count = 0;
    }
    return &light_mgr->amb_light.next;
}

s32 dyn_light_test_sector_lit(SectorLightProbe *probe) {

    F5Vec3fPadded delta;
    F5Vec3fPadded light_pos;
    s32 i;

    for (i = 0; i < ((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->light_count; i++) {
        f32 probe_x = (f32)probe->x * FX_INV_256;
        f32 probe_y = (f32)probe->y * FX_INV_256;
        f32 probe_z = (f32)probe->z * FX_INV_256;
        f32 probe_radius = ((f32)probe->radius * FX_INV_256) * 1.5f;
        LightSlot *elem = &((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->slots[i];
        SectorHeader *inner = F5_PTR_GET(F5_PTR(SectorWorld, g_world_sector)->hdr, SectorHeader);
        light_pos.x = (elem->pos.x / 10.0f) + inner->origin.x;
        light_pos.y = (elem->pos.z / 10.0f) + inner->origin.y;
        light_pos.z = (-elem->pos.y / 10.0f) + inner->origin.z;
        delta.x = probe_x - light_pos.x;
        delta.y = probe_y - light_pos.y;
        delta.z = probe_z - light_pos.z;
        if ((delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) < (probe_radius * probe_radius + elem->radius * elem->radius)) {
            return 1;
        }
    }
    return 0;
}

s32 dyn_light_frustum_test(LightSlot *light_src, VisibleLightEntry *out_vis, FrustumRenderCtx *render_ctx) {
    f32 dz;
    f32 dx;
    f32 dy;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 radius;
    f32 fwd_x;
    f32 fwd_y;
    f32 fwd_z;
    s32 is_visible;
    CameraFrustum *frustum;

    frustum = F5_PTR_GET(render_ctx->frustum, CameraFrustum);
    pos_x = light_src->pos.x;
    fwd_x = frustum->plane_far.nx;
    pos_y = light_src->pos.y;
    fwd_y = frustum->plane_far.ny;
    pos_z = light_src->pos.z;
    fwd_z = frustum->plane_far.nz;
    radius = light_src->radius;
    is_visible = 0;
    if (!(((fwd_x * pos_x) + (fwd_y * pos_y) + (fwd_z * pos_z) + frustum->plane_far.d + radius) < 0.0f) &&
        !(((fwd_x * (frustum->cam_pos.x - pos_x)) + (fwd_y * (frustum->cam_pos.y - pos_y)) + (fwd_z * (frustum->cam_pos.z - pos_z)) + radius) < 0.0f) &&
        !(((frustum->side_plane_3.nx * pos_x) + (frustum->side_plane_3.ny * pos_y) + (frustum->side_plane_3.nz * pos_z) + frustum->side_plane_3.d + radius) < 0.0f) &&
        !(((frustum->side_plane_1.nx * pos_x) + (frustum->side_plane_1.ny * pos_y) + (frustum->side_plane_1.nz * pos_z) + frustum->side_plane_1.d + radius) < 0.0f) &&
        !(((frustum->side_plane_0.nx * pos_x) + (frustum->side_plane_0.ny * pos_y) + (frustum->side_plane_0.nz * pos_z) + frustum->side_plane_0.d + radius) < 0.0f) &&
        !(((frustum->side_plane_2.nx * pos_x) + (frustum->side_plane_2.ny * pos_y) + (frustum->side_plane_2.nz * pos_z) + frustum->side_plane_2.d + radius) < 0.0f)) {
        out_vis->visible = 1;
        dx = pos_x - frustum->cam_pos.x;
        dy = pos_y - frustum->cam_pos.y;
        dz = pos_z - frustum->cam_pos.z;
        is_visible = 1;
        out_vis->dist_sq = (dx * dx) + (dy * dy) + (dz * dz);
    }
    return is_visible;
}

void dyn_light_mgr_reset(void) {

    DynLightMgr *p = ((DynLightMgr *)F5_PTR_GET(g_light_mgr, void));
    u32 i;

    for (i = 0; i < 32U; i++) {
        p->nodes[i].flags = 0;
        if (i != 0) {
            F5_PTR_SET(p->nodes[i].prev, void, &p->nodes[i - 1]);
        } else {
            F5_PTR_SET(p->nodes[0].prev, void, NULL);
        }
        if (i < 31U) {
            F5_PTR_SET(p->nodes[i].next, void, &p->nodes[i + 1]);
        } else {
            F5_PTR_SET(p->nodes[i].next, void, NULL);
        }
    }
    F5_PTR_SET(p->active_head, void, NULL);
    F5_PTR_SET(p->free_head, DynLightNode, p->nodes);
    p->count = 0;
}

static __inline__ DynLightNode *alloc_node(void) {

    DynLightNode *node = F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->free_head, DynLightNode);
    if (node == NULL) {
        return NULL;
    }
    F5_PTR_SET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->free_head, DynLightNode, F5_PTR_GET(node->next, void));
    if (F5_PTR_GET(node->next, void) != NULL) {
        F5_PTR_SET(((DynLightNode *)F5_PTR_GET(node->next, void))->prev, void, NULL);
    }
    return node;
}

s32 dyn_light_spawn_weapon_anim(Vec3f *pos, f32 radius, s32 anim_idx, f32 anim_speed, s32 flags, f32 falloff) {

    DynLightNode *node = alloc_node();
    f32 intensity;
    u8 *stamp_bytes;

    if (node == NULL) {
        return 0;
    }
    node->flags = flags | 3;
    node->pos = *pos;
    node->radius = radius;
    node->owner_id = 0xFFFF;
    node->color.raw = g_weapon_lights_pal;
    node->anim_start = k_weapon_light_anim_start[anim_idx];
    node->anim_frame = node->anim_start;
    node->anim_end = node->anim_start + 0x10;
    node->anim_speed = anim_speed;
    node->falloff = falloff;
    intensity = 1.0f;
    if (g_is_indoor_sector_level != 0) {
        intensity = 0.1f;
    }
    node->intensity = intensity;
    stamp_bytes = &node->stamp0;
    stamp_bytes[0] = 0;
    stamp_bytes[2] = 0;
    stamp_bytes[1] = 0;
    node->stamp_alpha = 0xFF;
    node->stamp_valid = 1;
    node->stamp_frame = g_world_prev_frame_counter;
    if (F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void) != NULL) {
        F5_PTR_SET(((DynLightNode *)F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void))->prev, void, node);
    }
    F5_PTR_SET(node->next, void, F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void));
    F5_PTR_SET(node->prev, void, NULL);
    F5_PTR_SET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void, node);
    ((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->count++;
    return 1;
}

s32 dyn_light_spawn_flash(Vec3f *pos, f32 radius, f32 anim_speed, s32 flags, f32 falloff) {

    DynLightNode *node = alloc_node();
    f32 intensity;
    u8 *stamp_bytes;

    if (node == NULL) {
        return 0;
    }
    node->flags = flags | 3;
    node->pos = *pos;
    node->radius = radius;
    node->owner_id = 0xFFFF;
    node->color.raw = g_weapon_lights_pal;
    node->anim_start = 0;
    node->anim_end = 0x10;
    node->anim_frame = 0.0f;
    node->anim_speed = anim_speed;
    node->falloff = falloff;
    intensity = 1.0f;
    if (g_is_indoor_sector_level != 0) {
        intensity = 0.3f;
    }
    node->intensity = intensity;
    stamp_bytes = &node->stamp0;
    stamp_bytes[0] = 0;
    stamp_bytes[2] = 0;
    stamp_bytes[1] = 0;
    node->stamp_alpha = 0xFF;
    node->stamp_valid = 1;
    node->stamp_frame = g_world_prev_frame_counter;
    if (F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void) != NULL) {
        F5_PTR_SET(((DynLightNode *)F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void))->prev, void, node);
    }
    F5_PTR_SET(node->next, void, F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void));
    F5_PTR_SET(node->prev, void, NULL);
    F5_PTR_SET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void, node);
    ((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->count++;
    return 1;
}

static __inline__ void free_node_2(DynLightNode *node) {

    s32 c;
    node->flags = 0;
    if (F5_PTR_GET(node->prev, void) != NULL) {
        F5_PTR_SET(((DynLightNode *)F5_PTR_GET(node->prev, void))->next, void, F5_PTR_GET(node->next, void));
    } else {
        F5_PTR_SET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void, F5_PTR_GET(node->next, void));
    }
    if (F5_PTR_GET(node->next, void) != NULL) {
        F5_PTR_SET(((DynLightNode *)F5_PTR_GET(node->next, void))->prev, void, F5_PTR_GET(node->prev, void));
    }
    if (F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->free_head, DynLightNode) != NULL) {
        F5_PTR_SET(F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->free_head, DynLightNode)->prev, void, node);
    }
    c = ((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->count - 1;
    F5_PTR_SET(node->next, void, F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->free_head, DynLightNode));
    do {
        F5_PTR_SET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->free_head, DynLightNode, node);
        ((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->count = c;
    } while (0);
}

static __inline__ void add_light(DynLightMgr *mgr, LightStamp *stamp, Vec3f *pos, f32 radius, ColorRGB *rgb, f32 falloff) {
    if (g_current_level_id == LEVEL_SPECIAL_DARK) {
        radius *= 5.0f;
    }
    if (mgr->light_count < 0x20) {
        LightSlot *slot = &mgr->slots[mgr->light_count];
        slot->pos = *pos;
        slot->rgb = *rgb;
        slot->radius = radius;
        F5_PTR_SET(slot->stamp, LightStamp, stamp);
        stamp->stamp_frame = g_world_prev_frame_counter;
        slot->falloff = falloff;
        mgr->light_count++;
    }
}

void dyn_light_update_all(f32 dt) {

    ColorRGB rgb;
    DynLightNode *node;
    DynLightNode *next;
    s32 kill;

    if (((DynLightMgr *)F5_PTR_GET(g_light_mgr, void)) == NULL || ((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->count == 0) {
        return;
    }
    node = F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void);
    ((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->frame_light_count = 0;
    if (node != NULL) {
        do {
            kill = 0;
            next = F5_PTR_GET(node->next, void);
            if (node->flags & 1) {
                if (!(node->flags & 8)) {
                    if (node->owner_id != INVALID_IDX_U16) {
                        DynLightOwner *obj = actor_get_entry(node->owner_id);
                        if (obj == NULL) {
                            if (!(node->flags & 2)) {
                                kill = 1;
                            } else {
                                node->owner_id = 0xFFFF;
                                node->flags &= ~4;
                            }
                        } else {
                            node->pos = *F5_PTR_GET(obj->pos_ptr, Vec3f);
                        }
                    }
                }
                if (node->flags & 2) {
                    f32 step = dt * node->anim_speed;
                    f32 delta;
                    u32 idx;
                    if (step > 1.0f) {
                        delta = step;
                    } else {
                        delta = 1.0f;
                    }
                    node->anim_frame += delta;
                    idx = (u32)node->anim_frame;
                    if (idx >= node->anim_end) {
                        if (node->flags & 4) {
                            node->anim_frame = (node->anim_frame - (f32)idx) + (f32)node->anim_start;
                            idx = (u32)node->anim_frame;
                        } else {
                            node->flags = 0;
                            if (F5_PTR_GET(node->prev, void) != NULL) {
                                F5_PTR_SET(((DynLightNode *)F5_PTR_GET(node->prev, void))->next, void, F5_PTR_GET(node->next, void));
                            } else {
                                F5_PTR_SET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void, F5_PTR_GET(node->next, void));
                            }
                            if (F5_PTR_GET(node->next, void) != NULL) {
                                F5_PTR_SET(((DynLightNode *)F5_PTR_GET(node->next, void))->prev, void, F5_PTR_GET(node->prev, void));
                            }
                            if (F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->free_head, DynLightNode) != NULL) {
                                F5_PTR_SET(F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->free_head, DynLightNode)->prev, void, node);
                            }
                            {
                                DynLightMgr *mgr = ((DynLightMgr *)F5_PTR_GET(g_light_mgr, void));
                                s32 t = (s32)F5_PTR_GET(mgr->free_head, DynLightNode);
                                F5_PTR_SET(node->next, void, (DynLightNode *)t);
                                t = mgr->count;
                                do {
                                    F5_PTR_SET(mgr->free_head, DynLightNode, node);
                                } while (0);
                                node = next;
                                t -= 1;
                                mgr->count = t;
                            }
                            goto next_iter;
                        }
                    }
                    rgb.r = (u8)(u32)((f32)F5_PTR_GET(node->color.frames, DynLightFrameRGBA)[idx][0] * node->intensity);
                    rgb.g = (u8)(u32)((f32)F5_PTR_GET(node->color.frames, DynLightFrameRGBA)[idx][1] * node->intensity);
                    rgb.b = (u8)(u32)((f32)F5_PTR_GET(node->color.frames, DynLightFrameRGBA)[idx][2] * node->intensity);
                } else {
                    rgb.r = (u8)(u32)((f32)node->color.rgb[0] * node->intensity);
                    rgb.g = (u8)(u32)((f32)node->color.rgb[1] * node->intensity);
                    rgb.b = (u8)(u32)((f32)node->color.rgb[2] * node->intensity);
                }
                add_light(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void)), (LightStamp *)&node->stamp0, &node->pos, node->radius, &rgb, node->falloff);
                if (kill != 0 || (node->flags & 0x10)) {
                    free_node_2(node);
                }
                node = next;
            }
next_iter:;
        } while (node != NULL);
    }
}

static __inline__ void set_rgb_clamped(u8 *dst, s32 r, s32 g, s32 b) {
    if (r > 0xFF) {
        r = 0xFF;
    }
    dst[0] = r;
    if (g > 0xFF) {
        g = 0xFF;
    }
    dst[1] = g;
    if (b > 0xFF) {
        b = 0xFF;
    }
    dst[2] = b;
}

void light_sample_ambient_rgb(SectorRoom *room, u8 *out_rgb, Vec3f *world_pos) {

    AmbientHitInfo hit;
    f32 sun_dot;
    s32 r, g, b;

    if (g_is_indoor_sector_level == 0) {
        u32 chan;
        if (g_has_heightmap_terrain != 0 && world_pos != NULL) {
            Vec3f *sun;
            terrain_get_height_raw(world_pos->x, world_pos->z, &hit);
            sun = &F5_PTR_GET(g_terrain_state, TerrainSunState)->sun_dir;
            sun_dot = (sun->x * hit.normal.x + sun->y * hit.normal.y + sun->z * hit.normal.z) * 255.0f;
            if (sun_dot < 0.0f) {
                sun_dot = 0.0f;
            }
        } else {
            sun_dot = 255.0f;
        }
        chan = (s32)((f32)g_env_lighting_state.amb_r + g_env_lighting_state.sun_scale * sun_dot);
        out_rgb[0] = (chan >= 0x100U) ? 0xFF : chan;
        chan = (s32)((f32)g_env_lighting_state.amb_g + g_env_lighting_state.sun_scale * sun_dot);
        out_rgb[1] = (chan >= 0x100U) ? 0xFF : chan;
        chan = (s32)((f32)g_env_lighting_state.amb_b + g_env_lighting_state.sun_scale * sun_dot);
        out_rgb[2] = (chan >= 0x100U) ? 0xFF : chan;
        return;
    }
    if (room == NULL) {
        out_rgb[0] = (u32)(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->sky_light.col.x * 255.0f);
        out_rgb[1] = (u32)(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->sky_light.col.y * 255.0f);
        out_rgb[2] = (u32)(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->sky_light.col.z * 255.0f);
        return;
    }
    r = room->base_r + room->add_r;
    g = room->base_g + room->add_g;
    b = room->base_b + room->add_b;
    r += 0x20;
    g += 0x20;
    b += 0x20;
    if (r >= 0x100) {
        r = 0xFF;
    }
    if (g >= 0x100) {
        g = 0xFF;
    }
    if (b >= 0x100) {
        b = 0xFF;
    }
    set_rgb_clamped(out_rgb, r, g, b);
}

s32 model_update_ambient_tint(ModelInst *inst, f32 dt, ColorRGB *cur_color, Vec3f *position, TintSpawn *spawn_lighting)
{

  ColorRGB64 target_color;
  Color4_64 rgba_buf;
  ColorRGB64 blended_color;
  s32 changed;
  s32 count;
  ModelPartSlot *part;
  if ((dt == 0.0f) || (g_is_indoor_sector_level != 0))
  {
    if ((F5_PTR_GET(inst->model, ModelDef)->flags >> 10) & 1)
    {
      target_color.c.r = 0xFF;
      target_color.c.g = 0xFF;
      target_color.c.b = 0xFF;
    }
    else
      if ((spawn_lighting != ((void *) 0)) && (position != NULL))
    {
      static_obj_compute_lighting(spawn_lighting, position, 0xFFFF);
      target_color.c.r = spawn_lighting->lighting.r;
      target_color.c.g = spawn_lighting->lighting.g;
      target_color.c.b = spawn_lighting->lighting.b;
    }
    else
    {
      if ((g_is_indoor_sector_level == 0) || (inst->room_idx >= F5_PTR_GET(F5_PTR(SectorWorld, g_world_sector)->hdr, SectorHeader)->room_count))
      {
        light_sample_ambient_rgb((void *) 0, &target_color.c.r, position);
      }
      else
      {
        light_sample_ambient_rgb(&F5_PTR_GET(F5_PTR(SectorWorld, g_world_sector)->rooms, SectorRoom)[inst->room_idx], &target_color.c.r, position);
      }
      if (spawn_lighting != ((void *) 0))
      {
        spawn_lighting->lighting.r = target_color.c.r;
        spawn_lighting->lighting.g = target_color.c.g;
        spawn_lighting->lighting.b = target_color.c.b;
      }
    }
  }
  else
  {
    if (spawn_lighting != ((void *) 0))
    {
      cur_color->r = spawn_lighting->lighting.r;
      cur_color->g = spawn_lighting->lighting.g;
      cur_color->b = spawn_lighting->lighting.b;
    }
    return 0;
  }
  changed = 0;
  if (dt > 0.0f)
  {
    f32 step;
    f32 diff;
    blended_color.c.r = cur_color->r;
    blended_color.c.g = cur_color->g;
    blended_color.c.b = cur_color->b;
    if (target_color.c.r != blended_color.c.r)
    {
      step = dt * 255.0f;
      diff = fabsf((f32) (target_color.c.r - blended_color.c.r));
      if (diff < step)
      {
        step = diff;
      }
      if (target_color.c.r < blended_color.c.r)
      {
        step = -step;
      }
      blended_color.c.r += (u8) ((u32) step);
      changed = 1;
    }
    if (target_color.c.g != blended_color.c.g)
    {
      step = dt * 255.0f;
      diff = fabsf((f32) (target_color.c.g - blended_color.c.g));
      if (diff < step)
      {
        step = diff;
      }
      if (target_color.c.g < blended_color.c.g)
      {
        step = -step;
      }
      blended_color.c.g += (u8) ((u32) step);
      changed = 1;
    }
    if (target_color.c.b != blended_color.c.b)
    {
      step = dt * 255.0f;
      diff = fabsf((f32) (target_color.c.b - blended_color.c.b));
      if (diff < step)
      {
        step = diff;
      }
      if (target_color.c.b < blended_color.c.b)
      {
        step = -step;
      }
      blended_color.c.b += (u8) ((u32) step);
      changed = 1;
    }
    if (changed == 0)
    {
      return 0;
    }
    target_color.c = blended_color.c;
  }
  else
  {
    blended_color.c = target_color.c;
  }
  *cur_color = target_color.c;
  rgba_buf.a = 0xFF;
  rgba_buf.r = target_color.c.r;
  rgba_buf.g = target_color.c.g;
  rgba_buf.b = target_color.c.b;
  count = *F5_PTR_GET(F5_PTR_GET(inst->model, ModelDef)->part_count, u16);
  part = inst->parts;
  if (count != 0)
  {
    do
    {
      ModelMatNode *mat = F5_PTR_GET(part->head, ModelMatNode);
      while (mat != ((void *) 0))
      {
        mat->color.r = target_color.c.r;
        mat->color.g = target_color.c.g;
        mat->color.b = target_color.c.b;
        mat = F5_PTR_GET(mat->next, struct ModelMatNode);
      }

      count--;
 do {
     part++;
 } while (0);
    }
    while (count != 0);
  }
  return 1;
}

static inline f32 vec_dist_sq(Vec3f *a, Vec3f *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

static inline f32 add_r2(f32 *r2, f32 r) {
    return *r2 + r * r;
}

s32 model_attach_static_lights(ModelInst *actor) {

    Vec3f pos;
    Vec3f *p = &pos;
    f32 radiusSq;
    Sphere *sph;
    SceneLightNode *head;
    SceneLightNode *cur;
    SceneLightNode *dst;
    u32 count;
    s32 n;
    ModelPartSlot *entry;

    count = 0;
    sph = hob_inst_get_bounds(actor);
    *p = sph->pos;
    head = &((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->sky_light;
    radiusSq = sph->radiusSq;

    if (F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->amb_light.next, struct SceneLightNode) != NULL && (u32)((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->frame_light_count < 0x1E) {
        for (cur = F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->amb_light.next, struct SceneLightNode); cur != NULL && (u32)((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->frame_light_count < 0x1E && count < 3; cur = F5_PTR_GET(cur->next, struct SceneLightNode)) {
            if (vec_dist_sq(&pos, &cur->pos) <= add_r2(&radiusSq, cur->radius)) {
                dst = &((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->light_nodes[7 + ((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->frame_light_count++];
                *dst = *cur;
                F5_PTR_SET(dst->next, struct SceneLightNode, head);
                head = dst;
                count++;
            }
        }
        for (cur = F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->extra_lights, SceneLightNode); cur != NULL && (u32)((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->frame_light_count < 0x1E && count < 3; cur = F5_PTR_GET(cur->next, struct SceneLightNode)) {
            if (vec_dist_sq(&pos, &cur->pos) <= add_r2(&radiusSq, cur->radius)) {
                dst = &((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->light_nodes[7 + ((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->frame_light_count++];
                *dst = *cur;
                F5_PTR_SET(dst->next, struct SceneLightNode, head);
                head = dst;
                count++;
            }
        }
    }

    n = *F5_PTR_GET(F5_PTR_GET(actor->model, ModelDef)->part_count, u16);
    entry = actor->parts;
    while (n > 0) {
        ModelMatNode *node = F5_PTR_GET(entry->head, ModelMatNode);
        n--;
        while (node != NULL) {
            F5_PTR_SET(node->lights, SceneLightNode, head);
            node->geo_flags = (node->geo_flags & ~8) | 0x804;
            node = F5_PTR_GET(node->next, struct ModelMatNode);
        }
        entry++;
    }
    return 1;
}

static inline s32 obj_check_bit11(ModelInst *model) {
    s32 count = *F5_PTR_GET(F5_PTR_GET(model->model, ModelDef)->part_count, u16);
    ModelPartSlot *sub = model->parts;
    if (count > 0) {
    loop:
        {
            ModelMatNode *n = F5_PTR_GET(sub->head, ModelMatNode);
            do {
                if (n != (void *)0) {
                    return (n->geo_flags >> 11) & 1;
                }
            } while (0);
            count--;
            sub++;
            if (count > 0) {
                goto loop;
            }
        }
    }
    return 0;
}

static inline void obj_set_mode(ModelInst *model, s32 use_dyn_light) {
    u32 mask8;
    u32 maskC;
    u32 orC;
    s32 count;
    ModelPartSlot *slot;
    if ((F5_PTR_GET(model->model, ModelDef)->flags >> 10) & 1) {
        return;
    }
    if (use_dyn_light != 0) {
        orC = 0x5;
        mask8 = 0xFFEFFFFF;
        maskC = 0xFFFFF7F7;
    } else {
        orC = 0x809;
        mask8 = 0xFFFFFFFF;
        maskC = 0xFFFFFFFB;
    }
    count = *F5_PTR_GET(F5_PTR_GET(model->model, ModelDef)->part_count, u16);
    slot = model->parts;
    for (; count > 0; count--, slot++) {
        ModelMatNode *item = F5_PTR_GET(slot->head, ModelMatNode);
        while (item != (void *)0) {
            item->mode_flags &= mask8;
            item->geo_flags = (item->geo_flags & maskC) | orC;
            item = F5_PTR_GET(item->next, struct ModelMatNode);
        }
    }
}

static inline f32 vec3_dist_sq(f32 ax, Vec3f *a, Vec3f *b) {
    f32 dx = ax - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return ((dx * dx) + (dy * dy)) + (dz * dz);
}

s32 model_update_dynamic_lighting(ModelInst *actor, s32 mode) {

    F5Vec3fPadded bounds_pos;
    Sphere *bounds;
    s32 found;
    u32 i;
    s32 hidden;

    if ((F5_PTR_GET(actor->model, ModelDef)->flags >> 10) & 1) {
        model_attach_static_lights(actor);
        return 1;
    }
    if ((((DynLightMgr *)F5_PTR_GET(g_light_mgr, void)) == (void *)0) || (((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->count == 0)) {
        if ((!obj_check_bit11(actor)) || (mode != 0)) {
            obj_set_mode(actor, 0);
        }
        return 0;
    }
    {
        Vec3f *p = (Vec3f *)&bounds_pos;
        f32 px;
        f32 r2;
        bounds = hob_inst_get_bounds(actor);
        found = 0;
        *p = bounds->pos;
        px = bounds_pos.x;
        r2 = bounds->radiusSq;
        for (i = 0; i < 32; i++) {
            DynLightNode *z = &((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->nodes[i];
            if (z->flags & 1) {
                if (vec3_dist_sq(px, (Vec3f *)&bounds_pos, &z->pos) <= (r2 + (z->radius * z->radius))) {
                    found = 1;
                    break;
                }
            }
        }
    }
    hidden = obj_check_bit11(actor) ^ 1;
    if (found != 0) {
        if ((!hidden) || (mode != 0)) {
            obj_set_mode(actor, 1);
        }
    } else if (hidden || (mode != 0)) {
        obj_set_mode(actor, 0);
    }
    return found;
}

static inline f32 minf(f32 a, f32 b) {
    return (a < b) ? a : b;
}

static inline f32 maxf(f32 a, f32 b) {
    return (a < b) ? b : a;
}

static inline void vec3_sub(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static inline void vec3_copy(Vec3f *dst, Vec3f *src) {
    *dst = *src;
}

static inline void color_scale_clamp(Vec3f *dst, f32 r0, f32 g0, f32 b0, f32 scale) {
    f32 r = r0 * scale;
    f32 g = g0 * scale;
    f32 b = b0 * scale;
    dst->x = (r >= 1.0f) ? 1.0f : r;
    dst->y = (g >= 1.0f) ? 1.0f : g;
    dst->z = (b >= 1.0f) ? 1.0f : b;
}

void craft_update_point_lights(f32 dt) {

    F5Vec3fPadded room_light_pos;
    F5Vec3fPadded light_dir;
    F5Vec3fPadded dir_delta;
    F5Vec3fPadded spot_pos;
    F5Vec3fPadded craft_pos;
    DynLightMgr *scene = ((DynLightMgr *)F5_PTR_GET(g_light_mgr, void));
    CraftLitTarget *target = F5_PTR_GET(F5_PTR_GET(g_player_ship, CraftShipRef)->target, CraftLitTarget);
    SectorRoom *room;
    f32 maxVal;
    u32 count;
    u32 i;

    if (g_is_indoor_sector_level != 0 && F5_PTR_GET(target->meta, ModelInst)->room_idx < F5_PTR_GET(F5_PTR(SectorWorld, g_world_sector)->hdr, SectorHeader)->room_count) {
        room = &F5_PTR_GET(F5_PTR(SectorWorld, g_world_sector)->rooms, SectorRoom)[F5_PTR_GET(target->meta, ModelInst)->room_idx];
    } else {
        room = NULL;
    }

    craft_pos.x = target->pos.x;
    craft_pos.y = target->pos.y;
    craft_pos.z = target->pos.z;

    if (g_is_indoor_sector_level != 0 && room != NULL) {
        f32 dim_scale = 0.8f;
        f32 r0 = target->baseCol.x;
        f32 g0 = target->baseCol.y;
        f32 b0 = target->baseCol.z;
        f32 full_scale = 1.0f;
        color_scale_clamp(&target->col1E0, r0, g0, b0, dim_scale);
        color_scale_clamp(&target->col190, r0, g0, b0, full_scale);
        if (g_is_indoor_sector_level != 0) {
            f32 lerp_step;
            if (room->flags & 0x400) {
                spot_pos.x = (f32) room->spot_x * (1.0f / 256.0f);
                spot_pos.y = (f32) room->spot_y * (1.0f / 256.0f);
                spot_pos.z = (f32) room->spot_z * (1.0f / 256.0f);
                light_dir.x = spot_pos.x - craft_pos.x;
                light_dir.y = spot_pos.y - craft_pos.y;
                light_dir.z = spot_pos.z - craft_pos.z;
            } else {
                f32 z, y;
                room_light_pos.x = (f32) room->light_x * (1.0f / 256.0f);
                z = (f32) room->light_y * (1.0f / 256.0f);
                y = (f32) room->light_z * (1.0f / 256.0f);
                light_dir.x = room_light_pos.x - craft_pos.x;
                light_dir.y = 0.0f;
                light_dir.z = z - craft_pos.z;
                room_light_pos.z = z;
                room_light_pos.y = -y;
                vec3_normalize(&light_dir);
                light_dir.y = -1.0f;
            }
            vec3_normalize(&light_dir);
            lerp_step = dt * 1.5f;
            dir_delta.x = light_dir.x - target->curDir.x;
            dir_delta.y = light_dir.y - target->curDir.y;
            dir_delta.z = light_dir.z - target->curDir.z;
            dir_delta.x *= lerp_step;
            dir_delta.y *= lerp_step;
            dir_delta.z *= lerp_step;
            target->curDir.x += dir_delta.x;
            target->curDir.y += dir_delta.y;
            target->curDir.z += dir_delta.z;
        }
    }

    maxVal = 0.0f;
    count = 0;
    for (i = 0; i < scene->visible_count; i++) {
        f32 dist;
        f32 atten;
        f32 scale;
        f32 one;

        vec3_sub((Vec3f *)&light_dir, &scene->light_nodes[i].pos, (Vec3f *)&craft_pos);
        light_dir.x = -light_dir.x;
        light_dir.y = -light_dir.y;
        light_dir.z = -light_dir.z;
        dist = vec3_normalize(&light_dir) / 50.0f;
        if (dist > 0.8) {
            continue;
        }
        atten = 1.0f;
        if (!(dist < 0.25f)) {
            atten = 1.0f - (dist - 0.25f) * 1.81818175f;
        }
        scale = atten;
        if (g_is_indoor_sector_level != 0) {
            scale *= 2.0f;
        }
        maxVal = maxf(maxVal, scale);
        F5_PTR_SET(target->lights[count].next, struct SceneLightNode, &target->lights[count + 1]);
        vec3_copy(&target->lights[count].dir, (Vec3f *)&light_dir);
        one = 1.0f;
        target->lights[count].col.x = minf(scene->light_nodes[i].col.x * scale, one);
        target->lights[count].col.y = minf(scene->light_nodes[i].col.y * scale, one);
        target->lights[count].col.z = minf(scene->light_nodes[i].col.z * scale, one);
        count++;
        if (count >= 3) {
            break;
        }
    }

    if (count != 0) {
        F5_PTR_SET(target->lightList, SceneLightNode, target->lights);
    } else {
        F5_PTR_SET(target->lightList, SceneLightNode, NULL);
    }
    if (count != 0) {
        F5_PTR_SET(target->lights[count - 1].next, struct SceneLightNode, NULL);
    }
}

void dyn_light_mgr_destroy(void) {

    if (((void *)F5_PTR_GET(g_light_mgr, void)) != NULL) {
        heap_free(((void *)F5_PTR_GET(g_light_mgr, void)));
    }
    F5_PTR_SET(g_light_mgr, void, (void *)(NULL));
}

void light_list_reset(DynLightMgr *light_list) {
    light_list->light_count = 0;
    light_list->extra_count = 0;
}

void light_frame_stamp_reset(LightStamp *stamp) {
    stamp->stamp0 = 0;
    stamp->stamp_alpha = 0;
    stamp->stamp_frame = 0;
}

void light_list_add(DynLightMgr *light_list, LightStamp *stamp, Vec3f *pos, f32 radius, ColorRGB *rgb, f32 falloff) {
    if (g_current_level_id == LEVEL_SPECIAL_DARK) {
        radius *= 5.0f;
    }
    if (light_list->light_count < 32) {
        LightSlot *entry = &light_list->slots[light_list->light_count];
        entry->pos = *pos;
        entry->rgb = *rgb;
        entry->radius = radius;
        F5_PTR_SET(entry->stamp, LightStamp, stamp);
        stamp->stamp_frame = g_world_prev_frame_counter;
        entry->falloff = falloff;
        light_list->light_count++;
    }
}

DynLightNode *dyn_light_pool_alloc(void) {

    DynLightNode *n = F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->free_head, DynLightNode);
    if (n == NULL) {
        return NULL;
    }
    F5_PTR_SET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->free_head, DynLightNode, F5_PTR_GET(n->next, void));
    if (F5_PTR_GET(n->next, void) != NULL) {
        F5_PTR_SET(((DynLightNode *)F5_PTR_GET(n->next, void))->prev, void, NULL);
    }
    return n;
}

void dyn_light_pool_append(DynLightNode *node) {

    DynLightMgr *mgr = F5_PTR_LOAD(&g_light_mgr, DynLightMgr);
    DynLightNode *tail = F5_PTR_GET(mgr->active_head, void);
    if (tail != NULL) {
        F5_PTR_STORE(&tail->prev, void, node);
    }
    F5_PTR_STORE(&node->next, void, F5_PTR_LOAD(&F5_PTR_LOAD(&g_light_mgr, DynLightMgr)->active_head, void));
    F5_PTR_STORE(&node->prev, void, NULL);
    F5_PTR_STORE(&F5_PTR_LOAD(&g_light_mgr, DynLightMgr)->active_head, void, node);
    F5_PTR_LOAD(&g_light_mgr, DynLightMgr)->count++;
}

s32 dyn_light_spawn_attached(Vec3f *pos, f32 radius, F5ColorRGBA *color, s32 owner_id, s32 flags, f32 falloff) {

    DynLightNode *node = alloc_node();
    f32 intensity;
    u8 *stamp_bytes;

    if (node == NULL) {
        return 0;
    }
    node->flags = flags | 1;
    node->pos = *pos;
    node->color.rgba = *color;
    node->radius = radius;
    node->owner_id = owner_id;
    node->falloff = falloff;
    intensity = 1.0f;
    if (g_is_indoor_sector_level != 0) {
        intensity = 0.3f;
    }
    node->intensity = intensity;
    stamp_bytes = &node->stamp0;
    stamp_bytes[0] = 0;
    stamp_bytes[2] = 0;
    stamp_bytes[1] = 0;
    node->stamp_alpha = 0xFF;
    node->stamp_valid = 1;
    node->stamp_frame = g_world_prev_frame_counter;
    if (F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void) != NULL) {
        F5_PTR_SET(((DynLightNode *)F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void))->prev, void, node);
    }
    F5_PTR_SET(node->next, void, F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void));
    F5_PTR_SET(node->prev, void, NULL);
    F5_PTR_SET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void, node);
    ((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->count++;
    return 1;
}

static __inline__ void init_bytes(u8 *p) {
    p[0] = 0;
    p[2] = 0;
    p[1] = 0;
}

s32 dyn_light_spawn_anim_at(Vec3i *pos, f32 radius, s32 anim_idx, f32 anim_speed, s32 owner_id, u32 flags, f32 falloff) {

    DynLightNode *node = alloc_node();

    if (node == NULL) {
        return 0;
    }
    node->flags = flags | 3;
    *(Vec3i *)&node->pos = *pos;
    node->radius = radius;
    node->owner_id = owner_id;
    node->color.raw = g_weapon_lights_pal;
    node->anim_start = k_anim_light_frame_start[anim_idx];
    node->anim_speed = anim_speed;
    node->falloff = falloff;
    node->anim_end = node->anim_start + 0x10;
    node->anim_frame = (f32)node->anim_start;
    node->intensity = (g_is_indoor_sector_level != 0) ? 0.1f : 1.0f;
    init_bytes(&node->stamp0);
    node->stamp_alpha = 0xFF;
    node->stamp_valid = 1;
    node->stamp_frame = g_world_prev_frame_counter;
    if (F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void) != NULL) {
        F5_PTR_SET(((DynLightNode *)F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void))->prev, void, node);
    }
    F5_PTR_SET(node->next, void, F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void));
    F5_PTR_SET(node->prev, void, NULL);
    F5_PTR_SET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void, node);
    ((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->count++;
    return 1;
}

s32 dyn_light_spawn_tagged(Vec3i *pos, f32 radius, F5ColorRGBA *color, s32 owner_id, u32 flags, f32 falloff) {

    DynLightNode *node = alloc_node();

    if (node == NULL) {
        return 0;
    }
    node->flags = flags | 9;
    *(Vec3i *)&node->pos = *pos;
    node->color.rgba = *color;
    node->radius = radius;
    node->owner_id = owner_id;
    node->falloff = falloff;
    node->intensity = (g_is_indoor_sector_level != 0) ? 0.3f : 1.0f;
    init_bytes(&node->stamp0);
    node->stamp_alpha = 0xFF;
    node->stamp_valid = 1;
    node->stamp_frame = g_world_prev_frame_counter;
    if (F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void) != NULL) {
        F5_PTR_SET(((DynLightNode *)F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void))->prev, void, node);
    }
    F5_PTR_SET(node->next, void, F5_PTR_GET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void));
    F5_PTR_SET(node->prev, void, NULL);
    F5_PTR_SET(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void, node);
    ((DynLightMgr *)F5_PTR_GET(g_light_mgr, void))->count++;
    return 1;
}

void dyn_light_free(DynLightNode *node) {

    s32 count;

    node->flags = 0;
    if (F5_PTR_GET(node->prev, void) != NULL) {
        F5_PTR_SET(((DynLightNode *)F5_PTR_GET(node->prev, void))->next, void, F5_PTR_GET(node->next, void));
    } else {
        F5_PTR_SET(((DynLightMgrVoidFree *)F5_PTR_GET(g_light_mgr, void))->active_head, void, F5_PTR_GET(node->next, void));
    }
    if (F5_PTR_GET(node->next, void) != NULL) {
        F5_PTR_SET(((DynLightNode *)F5_PTR_GET(node->next, void))->prev, void, F5_PTR_GET(node->prev, void));
    }
    if (F5_PTR_GET(((DynLightMgrVoidFree *)F5_PTR_GET(g_light_mgr, void))->free_head, void) != NULL) {
        F5_PTR_SET(((DynLightNode *)F5_PTR_GET(((DynLightMgrVoidFree *)F5_PTR_GET(g_light_mgr, void))->free_head, void))->prev, void, node);
    }
    count = ((DynLightMgrVoidFree *)F5_PTR_GET(g_light_mgr, void))->count - 1;
    F5_PTR_SET(node->next, void, F5_PTR_GET(((DynLightMgrVoidFree *)F5_PTR_GET(g_light_mgr, void))->free_head, void));
    F5_PTR_SET(((DynLightMgrVoidFree *)F5_PTR_GET(g_light_mgr, void))->free_head, void, node);
    ((DynLightMgrVoidFree *)F5_PTR_GET(g_light_mgr, void))->count = count;
}

void dyn_light_free_by_tag(s32 owner_id) {

    DynLightNode *node = F5_PTR_GET(((DynLightMgrVoidFree *)F5_PTR_GET(g_light_mgr, void))->active_head, void);

    while (node != NULL) {
        if ((node->flags & 9) == 9 && node->owner_id == owner_id) {
            s32 count;
            node->flags = 0;
            if (F5_PTR_GET(node->prev, void) != NULL) {
                F5_PTR_SET(((DynLightNode *)F5_PTR_GET(node->prev, void))->next, void, F5_PTR_GET(node->next, void));
            } else {
                F5_PTR_SET(((DynLightMgrVoidFree *)F5_PTR_GET(g_light_mgr, void))->active_head, void, F5_PTR_GET(node->next, void));
            }
            if (F5_PTR_GET(node->next, void) != NULL) {
                F5_PTR_SET(((DynLightNode *)F5_PTR_GET(node->next, void))->prev, void, F5_PTR_GET(node->prev, void));
            }
            if (F5_PTR_GET(((DynLightMgrVoidFree *)F5_PTR_GET(g_light_mgr, void))->free_head, void) != NULL) {
                F5_PTR_SET(((DynLightNode *)F5_PTR_GET(((DynLightMgrVoidFree *)F5_PTR_GET(g_light_mgr, void))->free_head, void))->prev, void, node);
            }
            count = ((DynLightMgrVoidFree *)F5_PTR_GET(g_light_mgr, void))->count - 1;
            F5_PTR_SET(node->next, void, F5_PTR_GET(((DynLightMgrVoidFree *)F5_PTR_GET(g_light_mgr, void))->free_head, void));
            F5_PTR_SET(((DynLightMgrVoidFree *)F5_PTR_GET(g_light_mgr, void))->free_head, void, node);
            ((DynLightMgrVoidFree *)F5_PTR_GET(g_light_mgr, void))->count = count;
            return;
        }
        node = F5_PTR_GET(node->next, void);
    }
}

void model_set_lit_mode(ModelInst *inst, s32 use_dyn_light) {
    u32 mask8;
    u32 maskC;
    u32 orC;
    s32 count;
    ModelPartSlot *slot;

    if ((F5_PTR_GET(inst->model, ModelDef)->flags >> 10) & 1) {
        return;
    }
    if (use_dyn_light != 0) {
        orC = 0x5;
        mask8 = 0xFFEFFFFF;
        maskC = 0xFFFFF7F7;
    } else {
        orC = 0x809;
        mask8 = 0xFFFFFFFF;
        maskC = 0xFFFFFFFB;
    }
    count = *F5_PTR_GET(F5_PTR_GET(inst->model, ModelDef)->part_count, u16);
    slot = inst->parts;
    while (count > 0) {
        ModelMatNode *item = F5_PTR_GET(slot->head, ModelMatNode);
        count--;
        while (item != NULL) {
            item->mode_flags &= mask8;
            item->geo_flags = (item->geo_flags & maskC) | orC;
            item = F5_PTR_GET(item->next, struct ModelMatNode);
        }
        slot++;
    }
}

void model_apply_lighting(void *inst, ColorRGB *out_rgb, void *position, void *spawn_lighting) {
    ColorRGB64 tint_buf;

    model_update_ambient_tint(inst, 0, &tint_buf.c, position, spawn_lighting);
    if (out_rgb != NULL) {
        *out_rgb = tint_buf.c;
    }
    model_update_dynamic_lighting(inst, 1);
}
