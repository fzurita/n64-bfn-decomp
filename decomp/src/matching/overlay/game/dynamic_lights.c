/* Merged Pure-C TU: overlay/game/dynamic_lights (18 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
typedef u8 DynLightFrameRGBA[4];
#include "f5_shared_types.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

typedef struct {
    u8 pad0[0x28];
    u8 zone_state;
    u8 pad29[0x50 - 0x29];
} LightZoneSlot;
typedef struct LightPoolNode {
    u8 pad0[0x34];
    F5_PTR_CELL(struct LightPoolNode) prev;
    F5_PTR_CELL(struct LightPoolNode) next;
} LightPoolNode;
typedef struct {
    u8 pad0[0x388];
    u8 amb_flags;
    u8 pad389[0x1B];
    Vec3f amb_col;
    u8 pad3B0[0x24];
    F5_PTR_CELL(s32) amb_list_ptr;
    u8 sky_flags;
    u8 pad3D9[0x1B];
    Vec3f sky_col;
    u8 pad400[0x24];
    s32 amb_list_head;
    u8 sun_enabled;
    u8 pad429[0xF];
    Vec3f sun_dir;
    Vec3f sun_col;
    LightZoneSlot zones[30];
    u8 padDB0[0x1004 - 0xDB0];
    s32 frame_light_count;
    u8 pad1008[0x11A8 - 0x1008];
    LightPoolNode nodes[32];
    s32 pool_count;
    F5_PTR_CELL(LightPoolNode) pool_tail;
    F5_PTR_CELL(LightPoolNode) pool_free;
    s32 extra_lights;
} LightMgrInit;
typedef struct 
{
    f32 dist_sq;
    s8 idx;
    s8 visible;
    u8 flag;
    u8 pad7;
} VisibleLightEntry;
typedef struct {
    f32 nx;
    f32 ny;
    f32 nz;
    f32 d;
} FrustumPlane;
typedef struct {
    Vec3f cam_pos;
    u8 pad0C[0x30 - 0x0C];
    FrustumPlane side_plane_0;
    FrustumPlane side_plane_1;
    FrustumPlane side_plane_2;
    FrustumPlane side_plane_3;
    FrustumPlane plane_far;
} CameraFrustum;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(CameraFrustum) frustum;
} FrustumRenderCtx;
typedef struct 
{
    u8 stamp0;
    u8 stamp_frame;
    u8 stamp_alpha;
} LightStamp;
typedef struct 
{
    F5_PTR_CELL(LightStamp) stamp;
    f32 radius;
    Vec3f pos;
    u8 r;
    u8 g;
    u8 b;
    u8 pad17;
    f32 falloff;
} VisibleLightSrc;
typedef struct 
{
    Vec3f pos;
    f32 radius;
    u8 r;
    u8 g;
    u8 b;
    u8 pad13;
} TerrainDynLight;
typedef struct VisibleLightNode
{
    F5_PTR_CELL(struct VisibleLightNode) next;
    s32 type;
    Vec3f pos;
    u8 pad14[0xC];
    f32 r;
    f32 g;
    f32 b;
    f32 radius;
    u8 pad30[0x20];
} VisibleLightNode;
typedef struct 
{
    s16 light_count;
    s16 visible_count;
    VisibleLightSrc slots[32];
    F5_PTR_CELL(VisibleLightNode) visible_head;
    u8 pad388[0x474 - 0x388];
    VisibleLightNode visible_nodes[6];
    u8 pad654[0x1008 - 0x654];
    TerrainDynLight terrain_lights[20];
    u8 pad1198[0x1934 - 0x1198];
    F5_PTR_CELL(VisibleLightNode) extra_lights;
} LightMgrVisible;
typedef struct {
    u8 r, g, b;
} ColorRGB;
typedef struct {
    u8 pad0[0x2E];
    s16 radius;
    s16 x;
    s16 y;
    s16 z;
} SectorLightProbe;
typedef struct {
    u8 pad0[0x34];
    f32 x;
    f32 y;
    f32 z;
} SectorOrigin;
typedef struct {
    F5_PTR_CELL(SectorOrigin) origin;
} SectorWorld;
typedef struct {
    F5_PTR_CELL(u8) stamp;
    f32 radius;
    Vec3f pos;
    ColorRGB rgb;
    u8 pad17;
    f32 falloff;
} LightSlot;
typedef struct DynLightNode {
    s32 flags;
    Vec3f pos;
    f32 radius;
    s32 owner_id;
    u8 stamp0;
    u8 stamp_frame;
    u8 stamp_alpha;
    u8 stamp_valid;
    union {
        s32 raw;
        u8 rgb[3];
        F5_PTR_CELL(DynLightFrameRGBA) frames;
    } color;
    u8 anim_start;
    u8 anim_end;
    u8 pad22[2];
    f32 anim_speed;
    f32 anim_frame;
    f32 falloff;
    f32 intensity;
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
} DynLightNode;
typedef struct {
    s16 light_count;
    u16 pad2;
    LightSlot slots[32];
    u8 pad384[0x1004 - 0x384];
    s32 frame_light_count;
    u8 pad1008[0x11A8 - 0x1008];
    DynLightNode nodes[32];
    s32 count;
    F5_PTR_CELL(void) active_head;
    F5_PTR_CELL(DynLightNode) free_head;
} DynLightMgr;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(Vec3f) pos_ptr;
} DynLightOwner;
typedef struct {
    u8 pad0[0x10];
    Vec3f normal;
    u8 pad1C[0x40 - 0x1C];
} AmbientHitInfo;
typedef struct {
    u8 pad0[0x34];
    Vec3f sun_dir;
} TerrainSunState;
typedef struct {
    u8 pad0[0x44C];
    f32 sun_scale;
    u8 amb_r;
    u8 amb_g;
    u8 amb_b;
} EnvLightingState;
typedef struct {
    u8 pad0[0x3F4];
    f32 r;
    f32 g;
    f32 b;
} AmbientLightMgr;
typedef struct {
    u8 pad0[5];
    u8 base_r;
    u8 base_g;
    u8 base_b;
    u8 add_r;
    u8 add_g;
    u8 add_b;
    u8 padB[0x44 - 0xB];
} RoomAmbient;
typedef struct 
{
    u8 r;
    u8 g;
    u8 b;
} Color3;
typedef struct 
{
    Color3 c;
    u8 pad[0x40 - 3];
} Color3_64;
typedef struct 
{
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad[0x40 - 4];
} Color4_64;
typedef struct TintMat
{
    F5_PTR_CELL(struct TintMat) next;
    u8 pad4[0x10];
    Color3 color;
} TintMat;
typedef struct 
{
    u8 pad0[0x10];
    F5_PTR_CELL(TintMat) mats;
    u8 pad14[0x44 - 0x14];
} TintPart;
typedef struct 
{
    u8 pad0[0x14];
    F5_PTR_CELL(u16) part_count;
    u8 pad18[0x44 - 0x18];
    u16 flags;
} TintModel;
typedef struct 
{
    F5_PTR_CELL(TintModel) model;
    u8 pad4[0xA];
    u16 room_idx;
    TintPart parts[1];
} TintInst;
typedef struct 
{
    u8 pad0[0x44];
    Color3 lighting;
} TintSpawn;
typedef struct 
{
    u8 pad0[0x12];
    u16 room_count;
} TintRoomHdr;
typedef struct 
{
    F5_PTR_CELL(TintRoomHdr) hdr;
    u8 pad4[0xC];
    F5_PTR_CELL(RoomAmbient) rooms;
} TintWorld;
typedef struct {
    Vec3f pos;
    f32 radiusSq;
} Sphere;
typedef struct LightNode {
    F5_PTR_CELL(struct LightNode) next;
    s32 type;
    Vec3f pos;
    u8 pad14[0x2C - 0x14];
    f32 radius;
    u8 pad30[0x50 - 0x30];
} LightNode;
typedef struct {
    u8 pad0[0x384];
    F5_PTR_CELL(LightNode) list1;
    u8 pad388[0x3D4 - 0x388];
    LightNode defaultLight;
    u8 pad424[0x6A4 - 0x424];
    LightNode pool[0x1E];
    u32 poolCount;
    u8 pad1008[0x1934 - 0x1008];
    F5_PTR_CELL(LightNode) list2;
} LightMgr;
typedef struct RenderNode {
    F5_PTR_CELL(struct RenderNode) next;
    u8 pad4[8];
    u32 flags;
    F5_PTR_CELL(LightNode) lights;
} RenderNode;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(RenderNode) head;
    u8 pad14[0x44 - 0x14];
} MeshEntry;
typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(u16) countPtr;
} ModelInfo;
typedef struct {
    F5_PTR_CELL(ModelInfo) info;
    u8 pad4[0xC];
    MeshEntry entries[1];
} StaticLitObj;
typedef struct {
    Vec3f pos;
    u8 padC[0x34];
} Vec3f64;
typedef struct {
    s32 flags;
    Vec3f pos;
    f32 r;
    u8 pad14[0x28];
} LitZone;
typedef struct {
    u8 pad0[0x11A8];
    LitZone zones[32];
    s32 active;
} LitZoneMgr;
typedef struct LitRenderItem {
    F5_PTR_CELL(struct LitRenderItem) next;
    s32 type;
    u32 mode_flags;
    u32 geo_flags;
} LitRenderItem;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(LitRenderItem) head;
    u8 pad14[0x30];
} LitRenderSlot;
typedef struct {
    u16 count;
} LitMeshHdr;
typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(LitMeshHdr) mesh;
    u8 pad18[0x2C];
    u16 flags;
} LitModelDef;
typedef struct {
    F5_PTR_CELL(LitModelDef) def;
    u8 pad4[0xC];
    LitRenderSlot subs[1];
} LitModelInst;
typedef struct {
    Vec3f v;
    u8 padC[0x34];
} PaddedVec3f;
typedef struct {
    u16 flags;
    u8 pad2[0x2E];
    s16 light_x;
    s16 light_y;
    s16 light_z;
    u8 pad36[4];
    s16 spot_x;
    s16 spot_y;
    s16 spot_z;
    u8 pad40[4];
} CraftRoom;
typedef struct {
    u8 pad0[0x12];
    u16 count;
} CraftRoomHdr;
typedef struct {
    F5_PTR_CELL(CraftRoomHdr) hdr;
    u8 pad4[0xC];
    F5_PTR_CELL(CraftRoom) rooms;
} CraftRoomWorld;
typedef struct {
    u8 pad0[0xE];
    u16 roomIdx;
} CraftObjMeta;
typedef struct CraftLightSlot {
    F5_PTR_CELL(struct CraftLightSlot) next;
    u8 pad4[0x10];
    Vec3f dir;
    Vec3f col;
    u8 pad2C[0x50 - 0x2C];
} CraftLightSlot;
typedef struct {
    Vec3f pos;
    u8 padC[0x24];
    F5_PTR_CELL(CraftObjMeta) meta;
    u8 pad34[0x130];
    Vec3f baseCol;    /* 0x164 */
    F5_PTR_CELL(CraftLightSlot) lightList; /* 0x170 */
    u8 pad174[0x10];
    Vec3f curDir;     /* 0x184 */
    Vec3f col190;     /* 0x190 */
    u8 pad19C[0x44];
    Vec3f col1E0;     /* 0x1E0 */
    u8 pad1EC[0x24];
    CraftLightSlot lights[3]; /* 0x210, stride 0x50 */
} CraftLitTarget;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(CraftLitTarget) target;
} CraftShipRef;
typedef struct {
    Vec3f pos;        /* +0x00 (0x47C) */
    u8 padC[0xC];
    Vec3f col;        /* +0x18 (0x494) */
    u8 pad24[0x50 - 0x24];
} SceneLight;
typedef struct {
    u8 pad0[2];
    u16 lightCount;
    u8 pad4[0x478];
    SceneLight lights[1]; /* 0x47C */
} SceneLightMgr;
typedef struct {
    s8 x;
    s8 y;
    s8 z;
} Vec3s8;
typedef struct {
    u8 stamp0;
    u8 stamp_frame;
    u8 stamp_alpha;
} LightFrameStamp;
typedef struct {
    F5_PTR_CELL(LightFrameStamp) stamp;
    f32 radius;
    Vec3f pos;
    Vec3s8 rgb;
    u8 pad17;
    f32 falloff;
} LightListEntry;
typedef struct {
    s16 count;
    u8 pad2[2];
    LightListEntry entries[32];
    u8 pad384[0x11A0 - 0x384];
    s16 extra_count;
} LightList;
typedef struct LightPoolNodeB {
    u8 pad0[0x34];
    F5_PTR_CELL(struct LightPoolNodeB) prev;
    F5_PTR_CELL(struct LightPoolNodeB) next;
} LightPoolNodeB;
typedef struct {
    u8 pad0[0x1928];
    s32 pool_count;
    F5_PTR_CELL(LightPoolNodeB) pool_tail;
    F5_PTR_CELL(LightPoolNodeB) pool_free;
} LightPoolMgr;
typedef struct LightPoolNodeC {
    u8 pad[0x34];
    F5_PTR_CELL(struct LightPoolNodeC) prev;
    F5_PTR_CELL(struct LightPoolNodeC) next;
} LightPoolNodeC;
typedef struct {
    u8 pad[0x1928];
    s32 count;
    F5_PTR_CELL(LightPoolNodeC) tail;
} LightPoolMgrRaw;
typedef struct {
    u8 r, g, b, a;
} Color4;
typedef struct AttachedLightNode {
    s32 flags;
    Vec3f pos;
    f32 radius;
    s32 owner_id;
    u8 stamp0;
    u8 stamp_frame;
    u8 stamp_alpha;
    u8 stamp_valid;
    Color4 color;
    u8 pad20[0xC];
    f32 falloff;
    f32 intensity;
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
} AttachedLightNode;
typedef struct {
    u8 pad0[0x1928];
    s32 count;
    F5_PTR_CELL(void) active_head;
    F5_PTR_CELL(AttachedLightNode) free_head;
} AttachedLightMgr;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;
typedef struct AnimLightNode {
    u32 flags;
    s32 x;
    s32 y;
    s32 z;
    f32 radius;
    s32 owner_id;
    u8 stamp0;
    u8 stamp_frame;
    u8 stamp_alpha;
    u8 stamp_valid;
    s32 color;
    u8 anim_start;
    u8 anim_end;
    u8 pad22[2];
    f32 anim_speed;
    f32 anim_frame;
    f32 falloff;
    f32 intensity;
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
} AnimLightNode;
typedef struct {
    u8 pad0[0x1928];
    s32 count;
    F5_PTR_CELL(void) active;
    F5_PTR_CELL(AnimLightNode) free;
} AnimLightMgr;
typedef struct TaggedLightNode {
    u32 flags;
    s32 x;
    s32 y;
    s32 z;
    f32 radius;
    s32 owner_id;
    u8 stamp0;
    u8 stamp_frame;
    u8 stamp_alpha;
    u8 stamp_valid;
    Color4 color;
    u8 pad20[0xC];
    f32 falloff;
    f32 intensity;
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
} TaggedLightNode;
typedef struct {
    u8 pad0[0x1928];
    s32 count;
    F5_PTR_CELL(void) active;
    F5_PTR_CELL(TaggedLightNode) free;
} TaggedLightMgr;
typedef struct FreeLightNode {
    u32 flags;
    u8 pad4[0x30];
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
} FreeLightNode;
typedef struct {
    u8 pad0[0x1928];
    s32 count;
    F5_PTR_CELL(void) active;
    F5_PTR_CELL(void) free;
} FreeLightMgr;
typedef struct TagFreeLightNode {
    u32 flags;
    u8 pad4[0x10];
    s32 owner_id;
    u8 pad18[0x1C];
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
} TagFreeLightNode;
typedef struct {
    u8 pad0[0x1928];
    s32 count;
    F5_PTR_CELL(void) active;
    F5_PTR_CELL(void) free;
} TagFreeLightMgr;
typedef struct LitModeItem {
    F5_PTR_CELL(struct LitModeItem) next;
    s32 type;
    u32 mode_flags;
    u32 geo_flags;
} LitModeItem;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(LitModeItem) head;
    u8 pad14[0x44 - 0x14];
} LitModeSlot;
typedef struct {
    u16 count;
} LitModeMesh;
typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(LitModeMesh) mesh;
    u8 pad18[0x2C];
    u16 flags;
} LitModeModel;
typedef struct {
    F5_PTR_CELL(LitModeModel) header;
    u8 pad4[0xC];
    LitModeSlot slots[1];
} LitModeInst;
typedef struct {
    Vec3s8 pos;
    u8 pad[0x40 - 3];
} ApplyLightBuf;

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
s32 dyn_light_frustum_test(VisibleLightSrc *light_src, VisibleLightEntry *out_vis, FrustumRenderCtx *render_ctx);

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

LightMgrInit *dyn_light_mgr_create(void) {

    LightMgrInit *mgr;
    u32 i;
    f32 amb_scale;

    mgr = heap_alloc(sizeof(LightMgrInit), 0);
    mem_zero_dcache(mgr, sizeof(LightMgrInit));
    for (i = 0; i < 7; i++) {
        LightZoneSlot *p = &mgr->zones[i];
        p->zone_state = 5;
    }
    mgr->amb_flags = 0;
    vec3_set(&mgr->amb_col, 1.0f, 1.0f, 1.0f);
    mgr->sky_flags = 0;
    amb_scale = k_level_craft_ambient_scale[g_current_level_id - 1];
    vec3_set_clamp(&mgr->sky_col, amb_scale, amb_scale, amb_scale);
    mgr->sun_enabled = 1;
    vec3_set(&mgr->sun_col, 1.0f, 1.0f, 1.0f);
    vec3_set(&mgr->sun_dir, 1.0f, 1.0f, 1.0f);
    vec3_normalize(&mgr->sun_dir);
    F5_PTR_SET(mgr->amb_list_ptr, s32, &mgr->amb_list_head);
    mgr->amb_list_head = 0;
    for (i = 0; i < 32; i++) {
        if (i != 0) {
            F5_PTR_SET(mgr->nodes[i].next, struct LightPoolNode, &mgr->nodes[i - 1]);
        } else {
            F5_PTR_SET(mgr->nodes[i].next, struct LightPoolNode, NULL);
        }
        if (i < 31) {
            F5_PTR_SET(mgr->nodes[i].prev, struct LightPoolNode, &mgr->nodes[i + 1]);
        } else {
            F5_PTR_SET(mgr->nodes[i].prev, struct LightPoolNode, NULL);
        }
    }
    for (i = 0; i < 30; i++) {
        LightZoneSlot *p = &mgr->zones[i];
        p->zone_state = 5;
    }
    mgr->frame_light_count = 0;
    F5_PTR_SET(mgr->pool_tail, LightPoolNode, NULL);
    F5_PTR_SET(mgr->pool_free, LightPoolNode, &mgr->nodes[0]);
    g_world_frame_counter = 1;
    g_world_prev_frame_counter = 0xCD;
    return mgr;
}


void *dyn_light_collect_visible(LightMgrVisible *light_mgr, FrustumRenderCtx *render_ctx)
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
                VisibleLightSrc *src = &light_mgr->slots[vis->idx];
                dst++;
                dst[-1].pos = src->pos;
                dst[-1].radius = (src->radius * scale) * src->falloff;
                dst[-1].r = src->r;
                dst[-1].g = src->g;
                dst[-1].b = src->b;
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
    F5_PTR_SET(light_mgr->extra_lights, VisibleLightNode, (void *) 0);
    if (count != 0)
    {
        s32 j = 0;
        VisibleLightNode *base = light_mgr->visible_nodes;
        if (count > k)
        {
            VisibleLightEntry *vis_node = visible_lights;
            VisibleLightNode *node = base;
            k = count;
            do
            {
                VisibleLightSrc *src = &light_mgr->slots[vis_node->idx];
                f32 r;
                f32 g;
                f32 b;
                node++;
                F5_PTR_SET(node[-1].next, struct VisibleLightNode, node);
                node[-1].pos = src->pos;
                node[-1].radius = src->radius;
                r = ((f32) src->r) * (1.0f / 255.0f);
                g = ((f32) src->g) * (1.0f / 255.0f);
                b = ((f32) src->b) * (1.0f / 255.0f);
                j++;
                node[-1].r = (r >= 1.0f) ? (1.0f) : (r);
                node[-1].g = (g >= 1.0f) ? (1.0f) : (g);
                node[-1].b = (b >= 1.0f) ? (1.0f) : (b);
                vis_node++;
            }
            while ((--k) != 0);
        }
        F5_PTR_SET(light_mgr->visible_head, VisibleLightNode, base);
        {
            s32 last = j - 1;
            VisibleLightNode *tail = base;
            tail += last;
            F5_PTR_SET(tail->next, struct VisibleLightNode, NULL);
        }
        if (count >= 5)
        {
            F5_PTR_SET(light_mgr->extra_lights, VisibleLightNode, &light_mgr->visible_nodes[4]);
            F5_PTR_SET(light_mgr->visible_nodes[3].next, struct VisibleLightNode, (void *) 0);
        }
        light_mgr->visible_count = j;
    }
    else
    {
        F5_PTR_SET(light_mgr->visible_head, VisibleLightNode, (void *) 0);
        light_mgr->visible_count = 0;
    }
    return &light_mgr->visible_head;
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
        SectorOrigin *inner = F5_PTR_GET(F5_PTR(SectorWorld, g_world_sector)->origin, SectorOrigin);
        light_pos.x = (elem->pos.x / 10.0f) + inner->x;
        light_pos.y = (elem->pos.z / 10.0f) + inner->y;
        light_pos.z = (-elem->pos.y / 10.0f) + inner->z;
        delta.x = probe_x - light_pos.x;
        delta.y = probe_y - light_pos.y;
        delta.z = probe_z - light_pos.z;
        if ((delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) < (probe_radius * probe_radius + elem->radius * elem->radius)) {
            return 1;
        }
    }
    return 0;
}

s32 dyn_light_frustum_test(VisibleLightSrc *light_src, VisibleLightEntry *out_vis, FrustumRenderCtx *render_ctx) {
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

static __inline__ void add_light(DynLightMgr *mgr, u8 *stamp, Vec3f *pos, f32 radius, ColorRGB *rgb, f32 falloff) {
    if (g_current_level_id == LEVEL_SPECIAL_DARK) {
        radius *= 5.0f;
    }
    if (mgr->light_count < 0x20) {
        LightSlot *slot = &mgr->slots[mgr->light_count];
        slot->pos = *pos;
        slot->rgb = *rgb;
        slot->radius = radius;
        F5_PTR_SET(slot->stamp, u8, stamp);
        stamp[1] = g_world_prev_frame_counter;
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
                add_light(((DynLightMgr *)F5_PTR_GET(g_light_mgr, void)), &node->stamp0, &node->pos, node->radius, &rgb, node->falloff);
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

void light_sample_ambient_rgb(RoomAmbient *room, u8 *out_rgb, Vec3f *world_pos) {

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
        out_rgb[0] = (u32)(((AmbientLightMgr *)F5_PTR_GET(g_light_mgr, void))->r * 255.0f);
        out_rgb[1] = (u32)(((AmbientLightMgr *)F5_PTR_GET(g_light_mgr, void))->g * 255.0f);
        out_rgb[2] = (u32)(((AmbientLightMgr *)F5_PTR_GET(g_light_mgr, void))->b * 255.0f);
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

s32 model_update_ambient_tint(TintInst *inst, f32 dt, Color3 *cur_color, Vec3f *position, TintSpawn *spawn_lighting)
{

  Color3_64 target_color;
  Color4_64 rgba_buf;
  Color3_64 blended_color;
  s32 changed;
  s32 count;
  TintPart *part;
  if ((dt == 0.0f) || (g_is_indoor_sector_level != 0))
  {
    if ((F5_PTR_GET(inst->model, TintModel)->flags >> 10) & 1)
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
      if ((g_is_indoor_sector_level == 0) || (inst->room_idx >= F5_PTR_GET(F5_PTR(TintWorld, g_world_sector)->hdr, TintRoomHdr)->room_count))
      {
        light_sample_ambient_rgb((void *) 0, &target_color.c, position);
      }
      else
      {
        light_sample_ambient_rgb(&F5_PTR_GET(F5_PTR(TintWorld, g_world_sector)->rooms, RoomAmbient)[inst->room_idx], &target_color.c, position);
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
  count = *F5_PTR_GET(F5_PTR_GET(inst->model, TintModel)->part_count, u16);
  part = inst->parts;
  if (count != 0)
  {
    do
    {
      TintMat *mat = F5_PTR_GET(part->mats, TintMat);
      while (mat != ((void *) 0))
      {
        mat->color.r = target_color.c.r;
        mat->color.g = target_color.c.g;
        mat->color.b = target_color.c.b;
        mat = F5_PTR_GET(mat->next, struct TintMat);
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

s32 model_attach_static_lights(StaticLitObj *actor) {

    Vec3f pos;
    Vec3f *p = &pos;
    f32 radiusSq;
    Sphere *sph;
    LightNode *head;
    LightNode *cur;
    LightNode *dst;
    u32 count;
    s32 n;
    MeshEntry *entry;

    count = 0;
    sph = hob_inst_get_bounds(actor);
    *p = sph->pos;
    head = &((LightMgr *)F5_PTR_GET(g_light_mgr, void))->defaultLight;
    radiusSq = sph->radiusSq;

    if (F5_PTR_GET(((LightMgr *)F5_PTR_GET(g_light_mgr, void))->list1, LightNode) != NULL && ((LightMgr *)F5_PTR_GET(g_light_mgr, void))->poolCount < 0x1E) {
        for (cur = F5_PTR_GET(((LightMgr *)F5_PTR_GET(g_light_mgr, void))->list1, LightNode); cur != NULL && ((LightMgr *)F5_PTR_GET(g_light_mgr, void))->poolCount < 0x1E && count < 3; cur = F5_PTR_GET(cur->next, struct LightNode)) {
            if (vec_dist_sq(&pos, &cur->pos) <= add_r2(&radiusSq, cur->radius)) {
                dst = &((LightMgr *)F5_PTR_GET(g_light_mgr, void))->pool[((LightMgr *)F5_PTR_GET(g_light_mgr, void))->poolCount++];
                *dst = *cur;
                F5_PTR_SET(dst->next, struct LightNode, head);
                head = dst;
                count++;
            }
        }
        for (cur = F5_PTR_GET(((LightMgr *)F5_PTR_GET(g_light_mgr, void))->list2, LightNode); cur != NULL && ((LightMgr *)F5_PTR_GET(g_light_mgr, void))->poolCount < 0x1E && count < 3; cur = F5_PTR_GET(cur->next, struct LightNode)) {
            if (vec_dist_sq(&pos, &cur->pos) <= add_r2(&radiusSq, cur->radius)) {
                dst = &((LightMgr *)F5_PTR_GET(g_light_mgr, void))->pool[((LightMgr *)F5_PTR_GET(g_light_mgr, void))->poolCount++];
                *dst = *cur;
                F5_PTR_SET(dst->next, struct LightNode, head);
                head = dst;
                count++;
            }
        }
    }

    n = *F5_PTR_GET(F5_PTR_GET(actor->info, ModelInfo)->countPtr, u16);
    entry = actor->entries;
    while (n > 0) {
        RenderNode *node = F5_PTR_GET(entry->head, RenderNode);
        n--;
        while (node != NULL) {
            F5_PTR_SET(node->lights, LightNode, head);
            node->flags = (node->flags & ~8) | 0x804;
            node = F5_PTR_GET(node->next, struct RenderNode);
        }
        entry++;
    }
    return 1;
}

static inline s32 obj_check_bit11(LitModelInst *model) {
    s32 count = F5_PTR_GET(F5_PTR_GET(model->def, LitModelDef)->mesh, LitMeshHdr)->count;
    LitRenderSlot *sub = model->subs;
    if (count > 0) {
    loop:
        {
            LitRenderItem *n = F5_PTR_GET(sub->head, LitRenderItem);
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

static inline void obj_set_mode(LitModelInst *model, s32 use_dyn_light) {
    u32 mask8;
    u32 maskC;
    u32 orC;
    s32 count;
    LitRenderSlot *slot;
    if ((F5_PTR_GET(model->def, LitModelDef)->flags >> 10) & 1) {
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
    count = F5_PTR_GET(F5_PTR_GET(model->def, LitModelDef)->mesh, LitMeshHdr)->count;
    slot = model->subs;
    for (; count > 0; count--, slot++) {
        LitRenderItem *item = F5_PTR_GET(slot->head, LitRenderItem);
        while (item != (void *)0) {
            item->mode_flags &= mask8;
            item->geo_flags = (item->geo_flags & maskC) | orC;
            item = F5_PTR_GET(item->next, struct LitRenderItem);
        }
    }
}

static inline f32 vec3_dist_sq(f32 ax, Vec3f *a, Vec3f *b) {
    f32 dx = ax - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return ((dx * dx) + (dy * dy)) + (dz * dz);
}

s32 model_update_dynamic_lighting(LitModelInst *actor, s32 mode) {

    Vec3f64 bounds_pos;
    Sphere *bounds;
    s32 found;
    u32 i;
    s32 hidden;

    if ((F5_PTR_GET(actor->def, LitModelDef)->flags >> 10) & 1) {
        model_attach_static_lights(actor);
        return 1;
    }
    if ((((LitZoneMgr *)F5_PTR_GET(g_light_mgr, void)) == (void *)0) || (((LitZoneMgr *)F5_PTR_GET(g_light_mgr, void))->active == 0)) {
        if ((!obj_check_bit11(actor)) || (mode != 0)) {
            obj_set_mode(actor, 0);
        }
        return 0;
    }
    {
        Vec3f *p = &bounds_pos.pos;
        f32 px;
        f32 r2;
        bounds = hob_inst_get_bounds(actor);
        found = 0;
        *p = bounds->pos;
        px = bounds_pos.pos.x;
        r2 = bounds->radiusSq;
        for (i = 0; i < 32; i++) {
            LitZone *z = &((LitZoneMgr *)F5_PTR_GET(g_light_mgr, void))->zones[i];
            if (z->flags & 1) {
                if (vec3_dist_sq(px, &bounds_pos.pos, &z->pos) <= (r2 + (z->r * z->r))) {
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

    PaddedVec3f room_light_pos;
    PaddedVec3f light_dir;
    PaddedVec3f dir_delta;
    PaddedVec3f spot_pos;
    PaddedVec3f craft_pos;
    SceneLightMgr *scene = ((SceneLightMgr *)F5_PTR_GET(g_light_mgr, void));
    CraftLitTarget *target = F5_PTR_GET(F5_PTR_GET(g_player_ship, CraftShipRef)->target, CraftLitTarget);
    CraftRoom *room;
    f32 maxVal;
    u32 count;
    u32 i;

    if (g_is_indoor_sector_level != 0 && F5_PTR_GET(target->meta, CraftObjMeta)->roomIdx < F5_PTR_GET(F5_PTR(CraftRoomWorld, g_world_sector)->hdr, CraftRoomHdr)->count) {
        room = &F5_PTR_GET(F5_PTR(CraftRoomWorld, g_world_sector)->rooms, CraftRoom)[F5_PTR_GET(target->meta, CraftObjMeta)->roomIdx];
    } else {
        room = NULL;
    }

    craft_pos.v.x = target->pos.x;
    craft_pos.v.y = target->pos.y;
    craft_pos.v.z = target->pos.z;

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
                spot_pos.v.x = (f32) room->spot_x * (1.0f / 256.0f);
                spot_pos.v.y = (f32) room->spot_y * (1.0f / 256.0f);
                spot_pos.v.z = (f32) room->spot_z * (1.0f / 256.0f);
                light_dir.v.x = spot_pos.v.x - craft_pos.v.x;
                light_dir.v.y = spot_pos.v.y - craft_pos.v.y;
                light_dir.v.z = spot_pos.v.z - craft_pos.v.z;
            } else {
                f32 z, y;
                room_light_pos.v.x = (f32) room->light_x * (1.0f / 256.0f);
                z = (f32) room->light_y * (1.0f / 256.0f);
                y = (f32) room->light_z * (1.0f / 256.0f);
                light_dir.v.x = room_light_pos.v.x - craft_pos.v.x;
                light_dir.v.y = 0.0f;
                light_dir.v.z = z - craft_pos.v.z;
                room_light_pos.v.z = z;
                room_light_pos.v.y = -y;
                vec3_normalize(&light_dir.v);
                light_dir.v.y = -1.0f;
            }
            vec3_normalize(&light_dir.v);
            lerp_step = dt * 1.5f;
            dir_delta.v.x = light_dir.v.x - target->curDir.x;
            dir_delta.v.y = light_dir.v.y - target->curDir.y;
            dir_delta.v.z = light_dir.v.z - target->curDir.z;
            dir_delta.v.x *= lerp_step;
            dir_delta.v.y *= lerp_step;
            dir_delta.v.z *= lerp_step;
            target->curDir.x += dir_delta.v.x;
            target->curDir.y += dir_delta.v.y;
            target->curDir.z += dir_delta.v.z;
        }
    }

    maxVal = 0.0f;
    count = 0;
    for (i = 0; i < scene->lightCount; i++) {
        f32 dist;
        f32 atten;
        f32 scale;
        f32 one;

        vec3_sub(&light_dir.v, &scene->lights[i].pos, &craft_pos.v);
        light_dir.v.x = -light_dir.v.x;
        light_dir.v.y = -light_dir.v.y;
        light_dir.v.z = -light_dir.v.z;
        dist = vec3_normalize(&light_dir.v) / 50.0f;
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
        F5_PTR_SET(target->lights[count].next, struct CraftLightSlot, &target->lights[count + 1]);
        vec3_copy(&target->lights[count].dir, &light_dir.v);
        one = 1.0f;
        target->lights[count].col.x = minf(scene->lights[i].col.x * scale, one);
        target->lights[count].col.y = minf(scene->lights[i].col.y * scale, one);
        target->lights[count].col.z = minf(scene->lights[i].col.z * scale, one);
        count++;
        if (count >= 3) {
            break;
        }
    }

    if (count != 0) {
        F5_PTR_SET(target->lightList, CraftLightSlot, target->lights);
    } else {
        F5_PTR_SET(target->lightList, CraftLightSlot, NULL);
    }
    if (count != 0) {
        F5_PTR_SET(target->lights[count - 1].next, struct CraftLightSlot, NULL);
    }
}

void dyn_light_mgr_destroy(void) {

    if (((void *)F5_PTR_GET(g_light_mgr, void)) != NULL) {
        heap_free(((void *)F5_PTR_GET(g_light_mgr, void)));
    }
    F5_PTR_SET(g_light_mgr, void, (void *)(NULL));
}

void light_list_reset(LightList *light_list) {
    light_list->count = 0;
    light_list->extra_count = 0;
}

void light_frame_stamp_reset(LightFrameStamp *stamp) {
    stamp->stamp0 = 0;
    stamp->stamp_alpha = 0;
    stamp->stamp_frame = 0;
}

void light_list_add(LightList *light_list, LightFrameStamp *stamp, Vec3f *pos, f32 radius, Vec3s8 *rgb, f32 falloff) {
    if (g_current_level_id == LEVEL_SPECIAL_DARK) {
        radius *= 5.0f;
    }
    if (light_list->count < 32) {
        LightListEntry *entry = &light_list->entries[light_list->count];
        entry->pos = *pos;
        entry->rgb = *rgb;
        entry->radius = radius;
        F5_PTR_SET(entry->stamp, LightFrameStamp, stamp);
        stamp->stamp_frame = g_world_prev_frame_counter;
        entry->falloff = falloff;
        light_list->count++;
    }
}

LightPoolNodeB *dyn_light_pool_alloc(void) {

    LightPoolNodeB *n = F5_PTR_GET(((LightPoolMgr *)F5_PTR_GET(g_light_mgr, void))->pool_free, LightPoolNodeB);
    if (n == NULL) {
        return NULL;
    }
    F5_PTR_SET(((LightPoolMgr *)F5_PTR_GET(g_light_mgr, void))->pool_free, LightPoolNodeB, F5_PTR_GET(n->prev, struct LightPoolNodeB));
    if (F5_PTR_GET(n->prev, struct LightPoolNodeB) != NULL) {
        F5_PTR_SET(F5_PTR_GET(n->prev, struct LightPoolNodeB)->next, struct LightPoolNodeB, NULL);
    }
    return n;
}

void dyn_light_pool_append(LightPoolNodeC *node) {

    LightPoolMgrRaw *mgr = F5_PTR_LOAD(&g_light_mgr, LightPoolMgrRaw);
    LightPoolNodeC *tail = F5_PTR_GET(mgr->tail, LightPoolNodeC);
    if (tail != NULL) {
        F5_PTR_STORE(&tail->next, void, node);
    }
    F5_PTR_STORE(&node->prev, void, F5_PTR_LOAD(&F5_PTR_LOAD(&g_light_mgr, LightPoolMgrRaw)->tail, void));
    F5_PTR_STORE(&node->next, void, NULL);
    F5_PTR_STORE(&F5_PTR_LOAD(&g_light_mgr, LightPoolMgrRaw)->tail, void, node);
    F5_PTR_LOAD(&g_light_mgr, LightPoolMgrRaw)->count++;
}

static __inline__ AttachedLightNode *alloc_attached_light_node(void) {

    AttachedLightNode *node = F5_PTR_GET(((AttachedLightMgr *)F5_PTR_GET(g_light_mgr, void))->free_head, AttachedLightNode);
    if (node == NULL) {
        return NULL;
    }
    F5_PTR_SET(((AttachedLightMgr *)F5_PTR_GET(g_light_mgr, void))->free_head, AttachedLightNode, F5_PTR_GET(node->next, void));
    if (F5_PTR_GET(node->next, void) != NULL) {
        F5_PTR_SET(((AttachedLightNode *)F5_PTR_GET(node->next, void))->prev, void, NULL);
    }
    return node;
}

s32 dyn_light_spawn_attached(Vec3f *pos, f32 radius, Color4 *color, s32 owner_id, s32 flags, f32 falloff) {

    AttachedLightNode *node = alloc_attached_light_node();
    f32 intensity;
    u8 *stamp_bytes;

    if (node == NULL) {
        return 0;
    }
    node->flags = flags | 1;
    node->pos = *pos;
    node->color = *color;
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
    if (F5_PTR_GET(((AttachedLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void) != NULL) {
        F5_PTR_SET(((AttachedLightNode *)F5_PTR_GET(((AttachedLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void))->prev, void, node);
    }
    F5_PTR_SET(node->next, void, F5_PTR_GET(((AttachedLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void));
    F5_PTR_SET(node->prev, void, NULL);
    F5_PTR_SET(((AttachedLightMgr *)F5_PTR_GET(g_light_mgr, void))->active_head, void, node);
    ((AttachedLightMgr *)F5_PTR_GET(g_light_mgr, void))->count++;
    return 1;
}

static __inline__ AnimLightNode *alloc_anim_light_node(void) {

    AnimLightNode *node = F5_PTR_GET(((AnimLightMgr *)F5_PTR_GET(g_light_mgr, void))->free, AnimLightNode);
    if (node == NULL) {
        return NULL;
    }
    F5_PTR_SET(((AnimLightMgr *)F5_PTR_GET(g_light_mgr, void))->free, AnimLightNode, F5_PTR_GET(node->next, void));
    if (F5_PTR_GET(node->next, void) != NULL) {
        F5_PTR_SET(((AnimLightNode *)F5_PTR_GET(node->next, void))->prev, void, NULL);
    }
    return node;
}

static __inline__ void init_bytes(u8 *p) {
    p[0] = 0;
    p[2] = 0;
    p[1] = 0;
}

s32 dyn_light_spawn_anim_at(Vec3i *pos, f32 radius, s32 anim_idx, f32 anim_speed, s32 owner_id, u32 flags, f32 falloff) {

    AnimLightNode *node = alloc_anim_light_node();

    if (node == NULL) {
        return 0;
    }
    node->flags = flags | 3;
    node->x = pos->x;
    node->y = pos->y;
    node->z = pos->z;
    node->radius = radius;
    node->owner_id = owner_id;
    node->color = g_weapon_lights_pal;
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
    if (F5_PTR_GET(((AnimLightMgr *)F5_PTR_GET(g_light_mgr, void))->active, void) != NULL) {
        F5_PTR_SET(((AnimLightNode *)F5_PTR_GET(((AnimLightMgr *)F5_PTR_GET(g_light_mgr, void))->active, void))->prev, void, node);
    }
    F5_PTR_SET(node->next, void, F5_PTR_GET(((AnimLightMgr *)F5_PTR_GET(g_light_mgr, void))->active, void));
    F5_PTR_SET(node->prev, void, NULL);
    F5_PTR_SET(((AnimLightMgr *)F5_PTR_GET(g_light_mgr, void))->active, void, node);
    ((AnimLightMgr *)F5_PTR_GET(g_light_mgr, void))->count++;
    return 1;
}

static __inline__ TaggedLightNode *alloc_tagged_light_node(void) {

    TaggedLightNode *node = F5_PTR_GET(((TaggedLightMgr *)F5_PTR_GET(g_light_mgr, void))->free, TaggedLightNode);
    if (node == NULL) {
        return NULL;
    }
    F5_PTR_SET(((TaggedLightMgr *)F5_PTR_GET(g_light_mgr, void))->free, TaggedLightNode, F5_PTR_GET(node->next, void));
    if (F5_PTR_GET(node->next, void) != NULL) {
        F5_PTR_SET(((TaggedLightNode *)F5_PTR_GET(node->next, void))->prev, void, NULL);
    }
    return node;
}

s32 dyn_light_spawn_tagged(Vec3i *pos, f32 radius, Color4 *color, s32 owner_id, u32 flags, f32 falloff) {

    TaggedLightNode *node = alloc_tagged_light_node();

    if (node == NULL) {
        return 0;
    }
    node->flags = flags | 9;
    node->x = pos->x;
    node->y = pos->y;
    node->z = pos->z;
    node->color = *color;
    node->radius = radius;
    node->owner_id = owner_id;
    node->falloff = falloff;
    node->intensity = (g_is_indoor_sector_level != 0) ? 0.3f : 1.0f;
    init_bytes(&node->stamp0);
    node->stamp_alpha = 0xFF;
    node->stamp_valid = 1;
    node->stamp_frame = g_world_prev_frame_counter;
    if (F5_PTR_GET(((TaggedLightMgr *)F5_PTR_GET(g_light_mgr, void))->active, void) != NULL) {
        F5_PTR_SET(((TaggedLightNode *)F5_PTR_GET(((TaggedLightMgr *)F5_PTR_GET(g_light_mgr, void))->active, void))->prev, void, node);
    }
    F5_PTR_SET(node->next, void, F5_PTR_GET(((TaggedLightMgr *)F5_PTR_GET(g_light_mgr, void))->active, void));
    F5_PTR_SET(node->prev, void, NULL);
    F5_PTR_SET(((TaggedLightMgr *)F5_PTR_GET(g_light_mgr, void))->active, void, node);
    ((TaggedLightMgr *)F5_PTR_GET(g_light_mgr, void))->count++;
    return 1;
}

void dyn_light_free(FreeLightNode *node) {

    s32 count;

    node->flags = 0;
    if (F5_PTR_GET(node->prev, void) != NULL) {
        F5_PTR_SET(((FreeLightNode *)F5_PTR_GET(node->prev, void))->next, void, F5_PTR_GET(node->next, void));
    } else {
        F5_PTR_SET(((FreeLightMgr *)F5_PTR_GET(g_light_mgr, void))->active, void, F5_PTR_GET(node->next, void));
    }
    if (F5_PTR_GET(node->next, void) != NULL) {
        F5_PTR_SET(((FreeLightNode *)F5_PTR_GET(node->next, void))->prev, void, F5_PTR_GET(node->prev, void));
    }
    if (F5_PTR_GET(((FreeLightMgr *)F5_PTR_GET(g_light_mgr, void))->free, void) != NULL) {
        F5_PTR_SET(((FreeLightNode *)F5_PTR_GET(((FreeLightMgr *)F5_PTR_GET(g_light_mgr, void))->free, void))->prev, void, node);
    }
    count = ((FreeLightMgr *)F5_PTR_GET(g_light_mgr, void))->count - 1;
    F5_PTR_SET(node->next, void, F5_PTR_GET(((FreeLightMgr *)F5_PTR_GET(g_light_mgr, void))->free, void));
    F5_PTR_SET(((FreeLightMgr *)F5_PTR_GET(g_light_mgr, void))->free, void, node);
    ((FreeLightMgr *)F5_PTR_GET(g_light_mgr, void))->count = count;
}

void dyn_light_free_by_tag(s32 owner_id) {

    TagFreeLightNode *node = F5_PTR_GET(((TagFreeLightMgr *)F5_PTR_GET(g_light_mgr, void))->active, void);

    while (node != NULL) {
        if ((node->flags & 9) == 9 && node->owner_id == owner_id) {
            s32 count;
            node->flags = 0;
            if (F5_PTR_GET(node->prev, void) != NULL) {
                F5_PTR_SET(((TagFreeLightNode *)F5_PTR_GET(node->prev, void))->next, void, F5_PTR_GET(node->next, void));
            } else {
                F5_PTR_SET(((TagFreeLightMgr *)F5_PTR_GET(g_light_mgr, void))->active, void, F5_PTR_GET(node->next, void));
            }
            if (F5_PTR_GET(node->next, void) != NULL) {
                F5_PTR_SET(((TagFreeLightNode *)F5_PTR_GET(node->next, void))->prev, void, F5_PTR_GET(node->prev, void));
            }
            if (F5_PTR_GET(((TagFreeLightMgr *)F5_PTR_GET(g_light_mgr, void))->free, void) != NULL) {
                F5_PTR_SET(((TagFreeLightNode *)F5_PTR_GET(((TagFreeLightMgr *)F5_PTR_GET(g_light_mgr, void))->free, void))->prev, void, node);
            }
            count = ((TagFreeLightMgr *)F5_PTR_GET(g_light_mgr, void))->count - 1;
            F5_PTR_SET(node->next, void, F5_PTR_GET(((TagFreeLightMgr *)F5_PTR_GET(g_light_mgr, void))->free, void));
            F5_PTR_SET(((TagFreeLightMgr *)F5_PTR_GET(g_light_mgr, void))->free, void, node);
            ((TagFreeLightMgr *)F5_PTR_GET(g_light_mgr, void))->count = count;
            return;
        }
        node = F5_PTR_GET(node->next, void);
    }
}

void model_set_lit_mode(LitModeInst *inst, s32 use_dyn_light) {
    u32 mask8;
    u32 maskC;
    u32 orC;
    s32 count;
    LitModeSlot *slot;

    if ((F5_PTR_GET(inst->header, LitModeModel)->flags >> 10) & 1) {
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
    count = F5_PTR_GET(F5_PTR_GET(inst->header, LitModeModel)->mesh, LitModeMesh)->count;
    slot = inst->slots;
    while (count > 0) {
        LitModeItem *item = F5_PTR_GET(slot->head, LitModeItem);
        count--;
        while (item != NULL) {
            item->mode_flags &= mask8;
            item->geo_flags = (item->geo_flags & maskC) | orC;
            item = F5_PTR_GET(item->next, struct LitModeItem);
        }
        slot++;
    }
}

void model_apply_lighting(void *inst, Vec3s8 *out_rgb, void *position, void *spawn_lighting) {
    ApplyLightBuf tint_buf;

    model_update_ambient_tint(inst, 0, &tint_buf, position, spawn_lighting);
    if (out_rgb != NULL) {
        *out_rgb = tint_buf.pos;
    }
    model_update_dynamic_lighting(inst, 1);
}
