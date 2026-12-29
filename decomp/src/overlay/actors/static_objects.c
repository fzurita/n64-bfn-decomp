/* Merged Pure-C TU: overlay/actors/static_objects (33 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "f5_fpu_intrinsics.h"
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "ovl_types.h"
#include "f5_shared_types.h"

typedef enum StaticDestructKind {
    STATIC_DESTRUCT_SMALL  = 0,
    STATIC_DESTRUCT_MEDIUM = 1,
    STATIC_DESTRUCT_LARGE  = 2,
    STATIC_DESTRUCT_DEBRIS = 3
} StaticDestructKind;

/* Static object handle / entity / map-def / HOB / grid / LRU / OBB bitflags & masks */
#define STATIC_OBJ_HANDLE_BIT         0x80000000
#define STATIC_LRU_NEXT_MASK          0xFF
#define STATIC_LRU_PREV_MASK          0xFF00
#define STATIC_LRU_PREV_CLEAR         0xFFFF00FF
#define STATIC_LRU_LINKS_CLEAR        0xFFFF0000
#define STATIC_LRU_HEAD_SENTINEL_PREV 0x4000
#define STATIC_LRU_TAIL_SENTINEL_NEXT 0x41

enum {
    STATIC_SCRIPT_FLAG_COUNT    = 0x80,
    STATIC_SCRIPT_FLAG_MAX_IDX  = 0x7F,
    STATIC_SCRIPT_BIT_MASK      = 0x1F,
    STATIC_SCRIPT_REF_FLAG      = 2,

    STATIC_ENT_FLAG_COLLIDABLE  = 0x01,
    STATIC_ENT_FLAG_VISIBLE     = 0x02,
    STATIC_ENT_FLAG_DESTROYING  = 0x08,
    STATIC_ENT_FLAG_DAMAGEABLE  = 0x10,
    STATIC_ENT_FLAG_UPPER_MASK  = 0xE0,

    MAP_OBJ_FLAG_DESTROYED      = 0x2000,

    STATIC_HOB_INST_CACHED      = 0x20,
    STATIC_HOB_GEOM_NO_DRAW     = 0x10000,
    STATIC_HOB_NODE_COLOR_BIT   = 0x01,
    STATIC_HOB_NODE_COLOR_ALPHA = 0x11,
    STATIC_ALPHA_OPAQUE         = 0xFF,

    GRID_CELL_OBJ_ID_MASK       = 0x0FFF,
    GRID_CELL_NBR_NEG_Y         = 0x1000,
    GRID_CELL_NBR_POS_X         = 0x2000,
    GRID_CELL_NBR_POS_Y         = 0x4000,
    GRID_CELL_NBR_NEG_X         = 0x8000,

    STATIC_OBB_SLOT_MASK        = 0x00FF,
    STATIC_OBB_COUNT_MASK       = 0xFF00
};

typedef struct {
    u16 list_off;
    u8 pad02[0x12];
} GridCell;

typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 unused_2;
    /* 0x04 */ u16 grid_w;
    /* 0x06 */ u16 grid_h;
    /* 0x08 */ u8 pad08[0x2C];
    /* 0x34 */ Vec3f lightDir;
    /* 0x40 */ u8 pad40[0x14];
    /* 0x54 */ F5_PTR_CELL(GridCell) cells;
} StaticTerrainInfo;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(StaticTerrainInfo) info;
    /* 0x04 */ F5_PTR_CELL(u16) cell_lists;
    /* 0x08 */ f32 inv_cell_x;
    /* 0x0C */ u32 unused_c;
    /* 0x10 */ f32 inv_cell_z;
    /* 0x14 */ f32 off_x;
    /* 0x18 */ u32 unused_18;
    /* 0x1C */ f32 off_z;
} StaticTerrainCtx;

typedef struct {
    /* 0x00 */ f32 min_x;
    /* 0x04 */ f32 min_z;
    /* 0x08 */ f32 size_x;
    /* 0x0C */ f32 size_z;
    /* 0x10 */ f32 inv_size_x;
    /* 0x14 */ f32 inv_size_z;
    /* 0x18 */ u16 stamp;
    /* 0x1C */ F5_PTR_CELL(u16) stamps;
    /* 0x20 */ F5_PTR_CELL(u16) nodes;
    /* 0x24 */ F5_PTR_CELL(u16) sector_lists;
} StaticSpatialIdx;

typedef struct {
    /* 0x00 */ s16 hit_type;
    /* 0x02 */ u16 obj_id;
    /* 0x04 */ u8 pad04[0x18];
    /* 0x1C */ f32 hit_t;
    /* 0x20 */ u8 pad20[0x10];
    /* 0x30 */ s32 part_id;
} StaticRayHit;

typedef struct {
    u8 type;
    f32 min[3];
    f32 max[3];
} ObbSrcBox;

typedef struct {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ F5_PTR_CELL(s32) geom_hdr;
    /* 0x18 */ u8 pad18[0x24];
    /* 0x3C */ f32 model_scale;
    /* 0x40 */ u8 pad40[0x0E];
    /* 0x4E */ u8 lod_count;
    /* 0x4F */ u8 material_type;
    /* 0x50 */ u8 pad50[0x04];
    /* 0x54 */ f32 bound_rad_sq;
    /* 0x58 */ Vec3f bound_center;
    /* 0x64 */ F5_PTR_CELL(ObbSrcBox) boxes;
    /* 0x68 */ Vec3f min;
    /* 0x74 */ Vec3f max;
} StaticModelDef;

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ f32 rad_sq;
    /* 0x10 */ F5_PTR_CELL(StaticModelDef) model_def;
    /* 0x14 */ u16 sector_id;
    /* 0x16 */ u8 flags;
    /* 0x17 */ u8 vis_flag_id;
    /* 0x18 */ u32 obb_tag;
} StaticEnt;

typedef struct {
    /* 0x00 */ u16 obj_type;
    /* 0x02 */ u8 pad02;
    /* 0x03 */ s8 vis_init_flag;
    /* 0x04 */ u8 pad04[0x0C];
    /* 0x10 */ Vec3f pos;
    /* 0x1C */ Vec3f rot;
    /* 0x28 */ Vec3f scale;
    /* 0x34 */ u8 pad34[0x04];
    /* 0x38 */ u32 handle_id;
    /* 0x3C */ u32 obj_flags;
    /* 0x40 */ s32 health;
    /* 0x44 */ ColorRGBA rgba;
    /* 0x48 */ u8 pad48;
    /* 0x49 */ u8 cache_slot;
    /* 0x4A */ u16 emitter_id;
    /* 0x4C */ F5_PTR_CELL(const char) name;
    /* 0x50 */ f32 lodDist[3];
    /* 0x5C */ f32 nearSq;
    /* 0x60 */ f32 farSq;
    /* 0x64 */ s32 coll_enabled;
    /* 0x68 */ u8 pad68[0x0C];
    /* 0x74 */ s32 script_off;
    /* 0x78 */ u8 pad78[0x0C];
    /* 0x84 */ u32 destruct_type;
    /* 0x88 */ s32 keep_coll;
} StaticMapObjDef;

typedef struct {
    u32 header;
    u8 mtx34[0x30];
} StaticMtxBuf;

typedef struct StaticHobNode {
    /* 0x00 */ F5_PTR_CELL(struct StaticHobNode) next;
    /* 0x04 */ u8 pad04[8];
    /* 0x0C */ u32 flags;
    /* 0x10 */ u8 pad10[4];
    /* 0x14 */ ColorRGBA color;
} StaticHobNode;

typedef struct {
    /* 0x00 */ u8 pad00[0x0C];
    /* 0x0C */ F5_PTR_CELL(StaticMtxBuf) mtx_buf;
    /* 0x10 */ F5_PTR_CELL(StaticHobNode) node;
    /* 0x14 */ u8 pad14[0x30];
} StaticHobSlot;

typedef struct {
    u16 count;
} StaticHobCount;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(StaticModelDef) model_def;
    /* 0x04 */ u8 pad04[0x04];
    /* 0x08 */ u16 flags;
    /* 0x0A */ u8 has_shadow;
    /* 0x0B */ u8 alpha;
    /* 0x0C */ u8 cur_lod;
    /* 0x0E */ u16 sector_id;
    /* 0x10 */ StaticHobSlot slots[1];
} StaticHobInst;

typedef struct {
    /* 0x00 */ u16 obj_id;
    /* 0x04 */ F5_PTR_CELL(StaticHobInst) hob_inst;
    /* 0x08 */ f32 destroy_timer;
    /* 0x0C */ u8 pad0C[0x0C];
} StaticLruEntry;

typedef struct {
    /* 0x000 */ StaticLruEntry elems[0x40];
    /* 0x600 */ u32 lru[0x40];
    /* 0x700 */ u32 head;
    /* 0x704 */ u32 tail;
} StaticLruCache;

typedef struct {
    /* 0x00 */ u8 pad00[0x12];
    /* 0x12 */ u16 numSectors;
    /* 0x14 */ u8 pad14[0x20];
    /* 0x34 */ Vec3f origin;
} SectorHdr;

typedef struct {
    /* 0x00 */ u8 pad00[0x05];
    /* 0x05 */ u8 amb_r;
    /* 0x06 */ u8 amb_g;
    /* 0x07 */ u8 amb_b;
    /* 0x08 */ u8 dir_r;
    /* 0x09 */ u8 dir_g;
    /* 0x0A */ u8 dir_b;
    /* 0x0B */ u8 pad0B[0x0B];
    /* 0x16 */ s16 minX;
    /* 0x18 */ s16 minY;
    /* 0x1A */ s16 minZ;
    /* 0x1C */ s16 maxX;
    /* 0x1E */ s16 maxY;
    /* 0x20 */ s16 maxZ;
    /* 0x22 */ u8 pad22[0x22];
} Sector;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(SectorHdr) hdr;
    /* 0x04 */ u8 pad04[0x0C];
    /* 0x10 */ F5_PTR_CELL(Sector) sectors;
} SectorMgr;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s32 radSq;
} LightSlotRef;

typedef struct {
    u16 idx[4];
    F5_PTR_CELL(u16) lists[4];
    u16 phase;
    u16 data[1];
} StaticDistBuckets;

typedef struct {
    /* 0x000 */ u8 pad00[0x44C];
    /* 0x44C */ f32 sun_scale;
    /* 0x450 */ u8 amb_r;
    /* 0x451 */ u8 amb_g;
    /* 0x452 */ u8 amb_b;
} StaticEnvLighting;

typedef struct {
    Vec3f center;
    f32 half[3];
    Vec3f axes[3];
} StaticObjObb;

typedef struct {
    /* 0x00 */ u16 cap;
    /* 0x02 */ u16 cur;
    /* 0x04 */ F5_PTR_CELL(u16) gen;
    /* 0x08 */ F5_PTR_CELL(StaticObjObb) obbs;
    /* 0x0C */ u16 gen_buf[0x20];
    /* 0x4C */ StaticObjObb obbs_buf[0x20];
} StaticObjObbPool;

typedef struct {
    /* 0x00 */ u8 pad00[0x10];
    /* 0x10 */ Vec3f normal;
    /* 0x1C */ u8 pad1C[0x24];
} StaticGroundInfo;

typedef struct {
    u32 flags;
    F5_PTR_CELL(f32) cam_pos;
} CamArg;

typedef struct {
    f32 m[3][3];
} Mtx3x3;

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ u8 pad0C[0x18];
    /* 0x24 */ Vec3f vel;
    /* 0x30 */ u8 pad30[0x10];
} FxObjPoseBuf;

typedef struct {
    /* 0x00 */ u8 emitter_data[0x44];
    /* 0x44 */ Vec3f pos;
    /* 0x50 */ u8 active;
    /* 0x51 */ u8 allocated;
} StaticEmitterSlot;

typedef struct {
    /* 0x000 */ u8 pad00[0x04];
    /* 0x004 */ s32 attacker_id;
    /* 0x008 */ u8 pad08[0x02];
    /* 0x00A */ u16 damage;
    /* 0x00C */ u8 pad0C[0x10];
    /* 0x01C */ s32 hit_sfx;
    /* 0x020 */ u8 pad20[0x2C];
    /* 0x04C */ u32 model_name;
    /* 0x050 */ u8 pad50[0x30];
    /* 0x080 */ s32 vis_rule;
    /* 0x084 */ u8 pad84[0x1DC];
    /* 0x260 */ f32 dt;
} DestructEventArg;

typedef struct {
    /* 0x000 */ u8 pad00[0x1B8];
    /* 0x1B8 */ s32 player_ids[2];
} DestructCraftMgr;

typedef struct {
    u16 hit_type;
    u16 obj_id;
} StaticCollHitRef;

typedef struct {
    /* 0x00 */ u8 pad00[0x18];
    /* 0x18 */ F5_PTR_CELL(StaticCollHitRef) coll_hit;
} StaticCollHitData;

typedef struct {
    u32 next_handle;
} CollIterOut;

extern s32 g_grid_iter_cur_x;
extern s32 g_grid_iter_cur_z;
extern s32 g_grid_iter_min_x;
extern s32 g_grid_iter_min_z;
extern s32 g_grid_iter_max_x;
extern s32 g_grid_iter_max_z;
extern f32 g_quadtree_step_x[];
extern f32 g_quadtree_step_z[];
extern f32 g_quadtree_ray_max_t;
extern f32 k_quadtree_level_extents[];
extern u32 g_script_flags[];
extern f32 g_quadtree_sweep_radius;
extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern F5_PTR_CELL(u16) g_world_vis_sector_ids;
extern s32 k_actor_core_vec3_zero;
extern DestructCraftMgr g_player_craft_mgr;

extern void pc_hle_idle_forever(void);
extern unsigned int pc_hle_running_thread(void);
extern s32 terrain_raycast_actor_obb(u16, void *, void *, f32, StaticRayHit *, s32);
extern f32 vec3_length(Vec3f *);
extern s32 coll_sphere_sweep_model_boxes(void *, Vec3f *, Vec3f *, f32, StaticRayHit *, f32);
extern s32 ai_difficulty_to_index(s32);
extern s32 static_obj_quadtree_fill_nodes(s32, s32 *, f32, f32, f32, f32);
extern void heap_free(void *);
extern StaticHobInst *hob_inst_create(s32, void *);
extern void hob_inst_destroy(StaticHobInst *);
extern void model_flares_attach(StaticHobInst *);
extern StaticModelDef *hob_model_find(const char *);
extern void mtx34_transform_point(f32 *, void *, StaticEnt *);
extern StaticObjObbPool *heap_alloc(s32, s32);
extern void mem_zero_dcache(void *, u32);
extern s32 hob_sphere_frustum_cull(CamArg *, StaticEnt *, f32);
extern void hob_inst_set_lod(StaticHobInst *, s32);
extern void hob_inst_enqueue_draw(CamArg *, StaticHobInst *, s32, s32);
extern void model_flares_submit(CamArg *, StaticHobInst *);
extern s32 model_update_dynamic_lighting(StaticHobInst *, s32);
extern void rot_matrix_angle_scaled_call(Mtx3x3 *, f32);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern f32 vec3_normalize(Vec3f *);
extern void explosion_cluster_spawn(Vec3f *, f32, s32, s32, f32, f32);
extern void pose_set_euler(FxObjPoseBuf *, f32, f32, f32);
extern void shockwave_spawn_raw(s32, FxObjPoseBuf *, s32, f32, f32, f32);
extern void debris_chunks_spawn_random(Vec3f *, f32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32);
extern s32 hob_inst_set_destroyed_lod(void *);
extern void script_eval_rules(void *, s32, StaticMapObjDef *, s32);
extern void explosion_spawn_cluster_debris(StaticEnt *, f32, u8, u16, s32, s32);
extern s32 cutscene_actor_whitelist_has(StaticMapObjDef *);
extern void cutscene_start_death_cam(StaticMapObjDef *);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void matrix_scale_init(void *, f32, f32, f32);
extern void matrix_scatter_copy_orthonormalize();
s32 static_obj_cache_load_model(s32 object_id);
void static_obj_compute_lighting(StaticMapObjDef *lighting, Vec3f *position, u16 sector_id);
void static_obj_emitter_set_active(u16 emitter_id, s32 active);
s32 static_obj_destructible_handler(s32 actor_obj, u16 msg_id, DestructEventArg *event_data);
void hob_inst_set_rgba_clamped(StaticHobInst *model_instance, ColorRGBA *rgba);
void static_obj_apply_hit(u32 object_handle, void *event_data);


extern u32 g_terrain_state[];
extern u32 g_static_obj_spatial_idx[];
extern F5_PTR_CELL(void) g_quadtree_ray_origin;
extern F5_PTR_CELL(void) g_quadtree_ray_dir;
extern F5Ptr32 g_quadtree_ray_hit;
extern u32 g_map_obj_count;
extern F5_PTR_CELL(void) g_actor_entries;
extern F5_PTR_CELL(void) g_static_obj_lru_cache;
extern F5Ptr32 g_map_obj_defs;
extern F5Ptr32 g_world_sector;
extern F5_PTR_CELL(void) g_static_obj_dist_buckets;
extern s32 static_obj_control_core_handler();
extern void model_flares_detach(void *);
extern u8 g_env_lighting_state[];
extern F5_PTR_CELL(void) g_static_obj_obb_pool;
extern s32 model_asset_load_by_name(void *);
extern f32 terrain_get_height_raw(f32, f32, void *);
extern s32 sndRemoveEmitter(void *);
extern u8 g_static_obj_emitters[];
extern void sound_emitter_start_actor(s32, s32, s32, s32);
extern s32 sound_play_3d_weapon_sfx(s32, s32);
extern void weapon_hit_fx_spawn();

inline static f32 clamp_x(f32 v)
{

  return (v < 0.0f) ? (0.0f) : ((v > ((f32) (F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->grid_w - 1))) ? ((f32) (F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->grid_w - 1)) : (v));
}

inline static f32 clamp_z(f32 v)
{

  return (v < 0.0f) ? (0.0f) : ((v > ((f32) (F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->grid_h - 1))) ? ((f32) (F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->grid_h - 1)) : (v));
}

s32 static_obj_grid_iter_begin(StaticEnt *sphere)
{

    f32 cx;
    f32 cz;
    f32 r;
    f32 rx;
    f32 rz;
    f32 minX;
    f32 maxX;
    f32 minZ;
    float scaled_rz;
    f32 maxZ;
    r = ((StaticTerrainCtx *)g_terrain_state)->off_z;
    cx = ((sphere->pos.x + ((StaticTerrainCtx *)g_terrain_state)->off_x) * ((StaticTerrainCtx *)g_terrain_state)->inv_cell_x) * 0.0625f;
    cz = ((sphere->pos.z + r) * ((StaticTerrainCtx *)g_terrain_state)->inv_cell_z) * 0.0625f;
    r = sqrtf(sphere->rad_sq);
    rx = (r * ((StaticTerrainCtx *)g_terrain_state)->inv_cell_x) * 0.0625f;
    scaled_rz = (r * ((StaticTerrainCtx *)g_terrain_state)->inv_cell_z) * 0.0625f;
    rz = scaled_rz;
    minX = cx - rx;
    maxX = cx + rx;
    minZ = cz - rz;
    maxZ = cz + rz;
    minX = clamp_x(minX);
    maxX = clamp_x(maxX);
    minZ = clamp_z(minZ);
    maxZ = clamp_z(maxZ);
    g_grid_iter_max_x = (s32) maxX;
    g_grid_iter_max_z = (s32) maxZ;
    g_grid_iter_min_x = (s32) minX;
    g_grid_iter_min_z = (s32) minZ;
    g_grid_iter_cur_x = g_grid_iter_min_x;
    g_grid_iter_cur_z = g_grid_iter_min_z;
    return (g_grid_iter_cur_z * F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->grid_w) + g_grid_iter_cur_x;
}

s32 static_obj_quadtree_raycast_node(s32 level, u16 *nodes, u16 node_index, s32 direction_flags, f32 grid_x, f32 grid_z) {

    s32 mask = 0xF;
    s32 hits = 0;

    if (level == 0) {
        u16 stamp;
        nodes += node_index;
        stamp = ((StaticSpatialIdx *)g_static_obj_spatial_idx)->stamp;
        while (*nodes != INVALID_IDX_U16) {
            if (F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->stamps, u16)[*nodes] != stamp) {
                F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->stamps, u16)[*nodes] = stamp;
                if (terrain_raycast_actor_obb(*nodes, F5_PTR_GET(g_quadtree_ray_origin, void), F5_PTR_GET(g_quadtree_ray_dir, void), g_quadtree_ray_max_t, F5_PTR(StaticRayHit, g_quadtree_ray_hit), 0xFF) != 0) {
                    hits++;
                    if (F5_PTR(StaticRayHit, g_quadtree_ray_hit) != NULL) {
                        F5_PTR(StaticRayHit, g_quadtree_ray_hit)->obj_id = *nodes;
                        F5_PTR(StaticRayHit, g_quadtree_ray_hit)->hit_type = 2;
                        g_quadtree_ray_max_t = F5_PTR(StaticRayHit, g_quadtree_ray_hit)->hit_t;
                    }
                }
            }
            nodes++;
        }
        return hits;
    }

    if (direction_flags & 1) {
        if (grid_x < 0.0f) {
            mask &= ~1;
        } else if (grid_x > 1.0f) {
            mask &= ~2;
        }
    } else {
        if (grid_x < 0.0f) {
            mask &= ~2;
        } else if (grid_x > 1.0f) {
            mask &= ~1;
        }
    }

    if (direction_flags & 2) {
        if (grid_z < 0.0f) {
            mask &= ~4;
        } else if (grid_z > 1.0f) {
            mask &= ~8;
        }
    } else {
        if (grid_z < 0.0f) {
            mask &= ~8;
        } else if (grid_z > 1.0f) {
            mask &= ~4;
        }
    }

    grid_x *= 0.5f;
    grid_z *= 0.5f;
    {
        f32 dx = g_quadtree_step_x[level];
        f32 dz = g_quadtree_step_z[level];
        if (mask & 1) {
            if (mask & 4) {
                if (nodes[node_index] != INVALID_IDX_U16) {
                    hits += static_obj_quadtree_raycast_node(level - 1, nodes, nodes[node_index], direction_flags, grid_x - dx, grid_z - dz);
                }
            }
            if (mask & 8) {
                if (nodes[node_index + 2] != INVALID_IDX_U16) {
                    hits += static_obj_quadtree_raycast_node(level - 1, nodes, nodes[node_index + 2], direction_flags, grid_x - dx, grid_z + dz);
                }
            }
        }
        if (mask & 2) {
            if (mask & 4) {
                if (nodes[node_index + 1] != INVALID_IDX_U16) {
                    hits += static_obj_quadtree_raycast_node(level - 1, nodes, nodes[node_index + 1], direction_flags, grid_x + dx, grid_z - dz);
                }
            }
            if (mask & 8) {
                if (nodes[node_index + 3] != INVALID_IDX_U16) {
                    hits += static_obj_quadtree_raycast_node(level - 1, nodes, nodes[node_index + 3], direction_flags, grid_x + dx, grid_z + dz);
                }
            }
        }
    }
    return hits;
}

s32 static_obj_raycast(Vec3f *origin, Vec3f *direction, s32 hit, f32 max_distance) {

    f32 inv_dx;
    f32 inv_dz;
    f32 start_x;
    f32 start_z;
    s32 i;
    s32 dir_flags;

    if (g_map_obj_count == 0) {
        return 0;
    }
    F5_PTR_SET(g_quadtree_ray_origin, void, (void *)(origin));
    F5_PTR_SET(g_quadtree_ray_dir, void, (void *)(direction));
    g_quadtree_ray_hit = hit;
    g_quadtree_ray_max_t = max_distance;
    ((StaticSpatialIdx *)g_static_obj_spatial_idx)->stamp++;
    if (direction->x != 0.0f) {
        inv_dx = 1.0f / (direction->x * ((StaticSpatialIdx *)g_static_obj_spatial_idx)->inv_size_x);
    } else {
        inv_dx = 1e8f;
    }
    if (direction->z != 0.0f) {
        inv_dz = 1.0f / (direction->z * ((StaticSpatialIdx *)g_static_obj_spatial_idx)->inv_size_z);
    } else {
        inv_dz = 1e8f;
    }
    start_x = (0.5f - ((origin->x - ((StaticSpatialIdx *)g_static_obj_spatial_idx)->min_x) * ((StaticSpatialIdx *)g_static_obj_spatial_idx)->inv_size_x)) * inv_dx;
    start_z = (0.5f - ((origin->z - ((StaticSpatialIdx *)g_static_obj_spatial_idx)->min_z) * ((StaticSpatialIdx *)g_static_obj_spatial_idx)->inv_size_z)) * inv_dz;
    for (i = 4; i > 0; i--) {
        inv_dx *= 0.5f;
        inv_dz *= 0.5f;
        g_quadtree_step_x[i] = k_quadtree_level_extents[i] * inv_dx;
        g_quadtree_step_z[i] = k_quadtree_level_extents[i] * inv_dz;
    }
    dir_flags = (inv_dx > 0.0f) ? 1 : 0;
    if (inv_dz > 0.0f) {
        dir_flags |= 2;
    }
    return static_obj_quadtree_raycast_node(4, F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->nodes, u16), 0, dir_flags, start_x, start_z) > 0;
}

static __inline__ s32 check_flag(u32 id) {
    if (id >= 1 && id < STATIC_SCRIPT_FLAG_COUNT) {
        return (g_script_flags[(id >> 5) & 3] & (1 << (id & STATIC_SCRIPT_BIT_MASK))) != 0;
    }
    return ai_difficulty_to_index(id - STATIC_SCRIPT_FLAG_COUNT);
}

s32 static_obj_quadtree_sweep_node(s32 level, u16 *nodes, u16 node_index, s32 direction_flags, f32 grid_x, f32 grid_z) {

    s32 mask = 0xF;
    s32 hits = 0;
    f32 dist_step;

    if (level == 0) {
        u16 stamp;
        nodes += node_index;
        stamp = ((StaticSpatialIdx *)g_static_obj_spatial_idx)->stamp;
        while (*nodes != INVALID_IDX_U16) {
            if (F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->stamps, u16)[*nodes] != stamp) {
                StaticEnt *entry;
                F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->stamps, u16)[*nodes] = stamp;
                entry = &((StaticEnt *)F5_PTR_GET(g_actor_entries, void))[*nodes];
                if (((entry->flags ^ 1) & 1) == 0) {
                    if (entry->vis_flag_id != 0 && check_flag(entry->vis_flag_id) != 0) {
                        nodes++;
                        continue;
                    }
                    {
                        f32 dx = ((Vec3f *)F5_PTR_GET(g_quadtree_ray_origin, void))->x - entry->pos.x;
                        f32 dy = ((Vec3f *)F5_PTR_GET(g_quadtree_ray_origin, void))->y - entry->pos.y;
                        f32 dz = ((Vec3f *)F5_PTR_GET(g_quadtree_ray_origin, void))->z - entry->pos.z;
                        dist_step = sqrtf(dx * dx + dy * dy + dz * dz);
                        if (!(vec3_length(((Vec3f *)F5_PTR_GET(g_quadtree_ray_dir, void))) + g_quadtree_sweep_radius + sqrtf(entry->rad_sq) < dist_step)) {
                            StaticMapObjDef *obj = F5_PTR_AT(StaticMapObjDef, g_map_obj_defs, *nodes);
                            if (obj->cache_slot == 0) {
                                static_obj_cache_load_model(*nodes);
                            }
                            if (coll_sphere_sweep_model_boxes(F5_PTR_GET(((StaticLruCache *)F5_PTR_GET(g_static_obj_lru_cache, void))->elems[obj->cache_slot - 1].hob_inst, StaticHobInst), ((Vec3f *)F5_PTR_GET(g_quadtree_ray_origin, void)), ((Vec3f *)F5_PTR_GET(g_quadtree_ray_dir, void)), g_quadtree_sweep_radius, F5_PTR(StaticRayHit, g_quadtree_ray_hit), g_quadtree_ray_max_t) != 0) {
                                if (F5_PTR(StaticRayHit, g_quadtree_ray_hit) != NULL) {
                                    F5_PTR(StaticRayHit, g_quadtree_ray_hit)->obj_id = *nodes;
                                    F5_PTR(StaticRayHit, g_quadtree_ray_hit)->hit_type = 2;
                                    F5_PTR(StaticRayHit, g_quadtree_ray_hit)->part_id = 0xFFFF;
                                    g_quadtree_ray_max_t = F5_PTR(StaticRayHit, g_quadtree_ray_hit)->hit_t;
                                }
                                hits++;
                            }
                        }
                    }
                }
            }
            nodes++;
        }
        return hits;
    }

    if (direction_flags & 1) {
        if (grid_x < 0.0f - g_quadtree_sweep_radius) {
            mask &= ~1;
        } else if (grid_x > g_quadtree_sweep_radius + 1.0f) {
            mask &= ~2;
        }
    } else {
        if (grid_x < 0.0f - g_quadtree_sweep_radius) {
            mask &= ~2;
        } else if (grid_x > g_quadtree_sweep_radius + 1.0f) {
            mask &= ~1;
        }
    }

    if (direction_flags & 2) {
        if (grid_z < 0.0f - g_quadtree_sweep_radius) {
            mask &= ~4;
        } else if (grid_z > g_quadtree_sweep_radius + 1.0f) {
            mask &= ~8;
        }
    } else {
        if (grid_z < 0.0f - g_quadtree_sweep_radius) {
            mask &= ~8;
        } else if (grid_z > g_quadtree_sweep_radius + 1.0f) {
            mask &= ~4;
        }
    }

    dist_step = g_quadtree_step_x[level];
    grid_x *= 0.5f;
    grid_z *= 0.5f;
    {
        f32 dz = g_quadtree_step_z[level];
        if (mask & 1) {
            if (mask & 4) {
                if (nodes[node_index] != INVALID_IDX_U16) {
                    hits += static_obj_quadtree_sweep_node(level - 1, nodes, nodes[node_index], direction_flags, grid_x - dist_step, grid_z - dz);
                }
            }
            if (mask & 8) {
                if (nodes[node_index + 2] != INVALID_IDX_U16) {
                    hits += static_obj_quadtree_sweep_node(level - 1, nodes, nodes[node_index + 2], direction_flags, grid_x - dist_step, grid_z + dz);
                }
            }
        }
        if (mask & 2) {
            if (mask & 4) {
                if (nodes[node_index + 1] != INVALID_IDX_U16) {
                    hits += static_obj_quadtree_sweep_node(level - 1, nodes, nodes[node_index + 1], direction_flags, grid_x + dist_step, grid_z - dz);
                }
            }
            if (mask & 8) {
                if (nodes[node_index + 3] != INVALID_IDX_U16) {
                    hits += static_obj_quadtree_sweep_node(level - 1, nodes, nodes[node_index + 3], direction_flags, grid_x + dist_step, grid_z + dz);
                }
            }
        }
    }
    return hits;
}

s32 static_obj_sphere_sweep(Vec3f *origin, Vec3f *direction, f32 radius, s32 hit, f32 max_distance) {

    f32 inv_dx;
    f32 inv_dz;
    f32 start_x;
    f32 start_z;
    s32 i;
    s32 dir_flags;

    if (g_map_obj_count == 0) {
        return 0;
    }
    F5_PTR_SET(g_quadtree_ray_origin, void, (void *)(origin));
    F5_PTR_SET(g_quadtree_ray_dir, void, (void *)(direction));
    g_quadtree_ray_hit = hit;
    g_quadtree_sweep_radius = radius;
    g_quadtree_ray_max_t = max_distance;
    ((StaticSpatialIdx *)g_static_obj_spatial_idx)->stamp++;
    if (direction->x != 0.0f) {
        inv_dx = 1.0f / (direction->x * ((StaticSpatialIdx *)g_static_obj_spatial_idx)->inv_size_x);
    } else {
        inv_dx = 1e8f;
    }
    if (direction->z != 0.0f) {
        inv_dz = 1.0f / (direction->z * ((StaticSpatialIdx *)g_static_obj_spatial_idx)->inv_size_z);
    } else {
        inv_dz = 1e8f;
    }
    start_x = (0.5f - ((origin->x - ((StaticSpatialIdx *)g_static_obj_spatial_idx)->min_x) * ((StaticSpatialIdx *)g_static_obj_spatial_idx)->inv_size_x)) * inv_dx;
    start_z = (0.5f - ((origin->z - ((StaticSpatialIdx *)g_static_obj_spatial_idx)->min_z) * ((StaticSpatialIdx *)g_static_obj_spatial_idx)->inv_size_z)) * inv_dz;
    for (i = 4; i > 0; i--) {
        inv_dx *= 0.5f;
        inv_dz *= 0.5f;
        g_quadtree_step_x[i] = k_quadtree_level_extents[i] * inv_dx;
        g_quadtree_step_z[i] = k_quadtree_level_extents[i] * inv_dz;
    }
    dir_flags = (inv_dx > 0.0f) ? 1 : 0;
    if (inv_dz > 0.0f) {
        dir_flags |= 2;
    }
    return static_obj_quadtree_sweep_node(4, F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->nodes, u16), 0, dir_flags, start_x, start_z) > 0;
}

s32 static_obj_quadtree_count_nodes(s32 level, f32 min_x, f32 max_x, f32 min_z, f32 max_z) {

    u32 count = g_map_obj_count;
    StaticEnt *ent = ((StaticEnt *)F5_PTR_GET(g_actor_entries, void));
    s32 hits = 0;

    while (count != 0) {
        if (((ent->flags ^ 1) & 1) == 0) {
            f32 r = sqrtf(ent->rad_sq);
            if (!(ent->pos.x - r > max_x) && !(ent->pos.x + r < min_x) &&
                !(ent->pos.z - r > max_z) && !(ent->pos.z + r < min_z)) {
                hits++;
            }
        }
        count--;
        ent++;
    }
    if (hits == 0) {
        return 0;
    }
    if (level > 0) {
        f32 mx = min_x + (max_x - min_x) * 0.5f;
        f32 mz = min_z + (max_z - min_z) * 0.5f;
        hits = 4;
        hits += static_obj_quadtree_count_nodes(level - 1, min_x, mx, min_z, mz);
        hits += static_obj_quadtree_count_nodes(level - 1, mx, max_x, min_z, mz);
        hits += static_obj_quadtree_count_nodes(level - 1, min_x, mx, mz, max_z);
        hits += static_obj_quadtree_count_nodes(level - 1, mx, max_x, mz, max_z);
    } else {
        hits += 1;
    }
    return hits;
}

s32 static_obj_quadtree_fill_nodes(s32 level, s32 *out_index, f32 min_x, f32 max_x, f32 min_z, f32 max_z) {

    StaticEnt *ent = ((StaticEnt *)F5_PTR_GET(g_actor_entries, void));
    u32 i = 0;
    s32 hits = 0;
    s32 startIdx = *out_index;

    if (g_map_obj_count != 0) {
        do {
            if (((ent->flags ^ 1) & 1) == 0) {
                f32 r = sqrtf(ent->rad_sq);
                if (!(ent->pos.x - r > max_x) && !(ent->pos.x + r < min_x) &&
                    !(ent->pos.z - r > max_z) && !(ent->pos.z + r < min_z)) {
                    hits++;
                    if (level == 0) {
                        F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->nodes, u16)[(*out_index)++] = i;
                    }
                }
            }
            i++;
            ent++;
        } while (i < g_map_obj_count);
    }

    if (hits == 0) {
        return 0;
    }

    if (level > 0) {
        f32 mx = min_x + (max_x - min_x) * 0.5f;
        f32 mz;
        i = *out_index;
        *out_index = i + 4;
        mz = min_z + (max_z - min_z) * 0.5f;
        F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->nodes, u16)[startIdx] = *out_index;
        if (static_obj_quadtree_fill_nodes(level - 1, out_index, min_x, mx, min_z, mz) == 0) {
            F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->nodes, u16)[startIdx] = 0xFFFF;
        }
        F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->nodes, u16)[startIdx + 1] = *out_index;
        if (static_obj_quadtree_fill_nodes(level - 1, out_index, mx, max_x, min_z, mz) == 0) {
            F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->nodes, u16)[startIdx + 1] = 0xFFFF;
        }
        F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->nodes, u16)[startIdx + 2] = *out_index;
        if (static_obj_quadtree_fill_nodes(level - 1, out_index, min_x, mx, mz, max_z) == 0) {
            F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->nodes, u16)[startIdx + 2] = 0xFFFF;
        }
        F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->nodes, u16)[startIdx + 3] = *out_index;
        if (static_obj_quadtree_fill_nodes(level - 1, out_index, mx, max_x, mz, max_z) == 0) {
            F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->nodes, u16)[startIdx + 3] = 0xFFFF;
        }
    } else {
        F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->nodes, u16)[(*out_index)++] = 0xFFFF;
    }

    return hits;
}

void static_obj_quadtree_build(void) {

    f32 minBox[16];
    f32 maxBox[16];
    u32 i;
    StaticEnt *ent;
    f32 r;
    s32 n;
    u16 *buf;

    r = sqrtf(((StaticEnt *)F5_PTR_GET(g_actor_entries, void))->rad_sq);
    minBox[0] = ((StaticEnt *)F5_PTR_GET(g_actor_entries, void))->pos.x - r;
    maxBox[0] = ((StaticEnt *)F5_PTR_GET(g_actor_entries, void))->pos.x + r;
    minBox[2] = ((StaticEnt *)F5_PTR_GET(g_actor_entries, void))->pos.z - r;
    maxBox[2] = ((StaticEnt *)F5_PTR_GET(g_actor_entries, void))->pos.z + r;

    ent = ((StaticEnt *)F5_PTR_GET(g_actor_entries, void)) + 1;
    for (i = 1; i < g_map_obj_count; i++, ent++) {
        r = sqrtf(ent->rad_sq);
        if (ent->pos.x - r < minBox[0]) {
            minBox[0] = ent->pos.x - r;
        }
        if (ent->pos.x + r > maxBox[0]) {
            maxBox[0] = ent->pos.x + r;
        }
        if (ent->pos.z - r < minBox[2]) {
            minBox[2] = ent->pos.z - r;
        }
        if (ent->pos.z + r > maxBox[2]) {
            maxBox[2] = ent->pos.z + r;
        }
    }

    ((StaticSpatialIdx *)g_static_obj_spatial_idx)->min_x = minBox[0];
    ((StaticSpatialIdx *)g_static_obj_spatial_idx)->min_z = minBox[2];
    ((StaticSpatialIdx *)g_static_obj_spatial_idx)->size_x = maxBox[0] - minBox[0];
    ((StaticSpatialIdx *)g_static_obj_spatial_idx)->size_z = maxBox[2] - minBox[2];
    ((StaticSpatialIdx *)g_static_obj_spatial_idx)->inv_size_x = 1.0f / ((StaticSpatialIdx *)g_static_obj_spatial_idx)->size_x;
    ((StaticSpatialIdx *)g_static_obj_spatial_idx)->inv_size_z = 1.0f / ((StaticSpatialIdx *)g_static_obj_spatial_idx)->size_z;

    n = static_obj_quadtree_count_nodes(4, minBox[0], maxBox[0], minBox[2], maxBox[2]);
    i = n + g_map_obj_count;
    buf = heap_alloc(i * 2, 0);
    F5_PTR_SET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->stamps, u16, buf);
    F5_PTR_SET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->nodes, u16, buf + g_map_obj_count);
    mem_zero_dcache(buf, i * 2);

    i = 0;
    static_obj_quadtree_fill_nodes(4, &i, minBox[0], maxBox[0], minBox[2], maxBox[2]);
    ((StaticSpatialIdx *)g_static_obj_spatial_idx)->stamp = 1;
}

static inline s32 aabb_dist_sq(LightSlotRef *t, Sector *sec) {
    s32 distSq = 0;
    s32 d;

    if ((d = t->x - sec->minX) < 0) {
        distSq = d * d;
    } else if ((d = t->x - sec->maxX) > 0) {
        distSq = d * d;
    }

    if ((d = t->y - sec->minY) < 0) {
        distSq += d * d;
    } else if ((d = t->y - sec->maxY) > 0) {
        distSq += d * d;
    }

    if ((d = t->z - sec->minZ) < 0) {
        distSq += d * d;
    } else if ((d = t->z - sec->maxZ) > 0) {
        distSq += d * d;
    }

    return distSq;
}

void static_obj_sector_index_build(void) {

    Vec3f origin = F5_PTR_GET(F5_PTR(SectorMgr, g_world_sector)->hdr, SectorHdr)->origin;
    LightSlotRef *light_slots = heap_alloc(g_map_obj_count * sizeof(LightSlotRef), 8);
    StaticEnt *light;
    Sector *sec;
    u32 i;
    u32 s;
    u32 offset;

    {
        LightSlotRef *cur = light_slots;
        light = ((StaticEnt *)F5_PTR_GET(g_actor_entries, void));
        for (i = 0; i < g_map_obj_count; i++, light++, cur++) {
            s32 r;
            cur->x = (s16)(((light->pos.x / 10.0f) + origin.x) * 256.0f);
            cur->y = (s16)(((light->pos.z / 10.0f) + origin.y) * 256.0f);
            cur->z = (s16)(((-light->pos.y / 10.0f) + origin.z) * 256.0f);
            r = (s32)((sqrtf(light->rad_sq) / 10.0f) * 256.0f);
            cur->radSq = r * r;
        }
    }

    offset = F5_PTR_GET(F5_PTR(SectorMgr, g_world_sector)->hdr, SectorHdr)->numSectors;
    sec = F5_PTR_GET(F5_PTR(SectorMgr, g_world_sector)->sectors, Sector);
    for (s = 0; s < F5_PTR_GET(F5_PTR(SectorMgr, g_world_sector)->hdr, SectorHdr)->numSectors; s++, sec++) {
        u32 count = 0;
        LightSlotRef *cur = light_slots;
        light = ((StaticEnt *)F5_PTR_GET(g_actor_entries, void));
        for (i = 0; i < g_map_obj_count; i++, cur++, light++) {
            if (aabb_dist_sq(cur, sec) < cur->radSq) {
                if (light->sector_id == INVALID_IDX_U16) {
                    light->sector_id = s;
                }
                count++;
            }
        }
        if (count != 0) {
            do {
                do {
                    offset += count + 1;
                } while (0);
            } while (0);
        }
    }

    F5_PTR_SET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->sector_lists, u16, heap_alloc(offset * 2, 0));

    offset = F5_PTR_GET(F5_PTR(SectorMgr, g_world_sector)->hdr, SectorHdr)->numSectors;
    sec = F5_PTR_GET(F5_PTR(SectorMgr, g_world_sector)->sectors, Sector);
    for (s = 0; s < F5_PTR_GET(F5_PTR(SectorMgr, g_world_sector)->hdr, SectorHdr)->numSectors; s++, sec++) {
        s32 count = 0;
        LightSlotRef *cur = light_slots;
        for (i = 0; i < g_map_obj_count; i++, cur++) {
            if (aabb_dist_sq(cur, sec) < cur->radSq) {
                do {
                    F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->sector_lists, u16)[offset + count] = i;
                    count++;
                } while (0);
            }
        }
        if (count != 0) {
            F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->sector_lists, u16)[s] = offset;
            F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->sector_lists, u16)[offset + count] = 0xFFFF;
            offset += count + 1;
        } else {
            F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->sector_lists, u16)[s] = 0xFFFF;
        }
    }

    light = ((StaticEnt *)F5_PTR_GET(g_actor_entries, void));
    for (i = 0; i < g_map_obj_count; i++, light++) {
        static_obj_compute_lighting(F5_PTR_AT(StaticMapObjDef, g_map_obj_defs, i), &light->pos, light->sector_id);
    }

    heap_free(light_slots);
}

void static_obj_update_dist_buckets(s32 bucket, Vec3f *center) {

    u16 *src;
    u16 *dst0;
    u16 *dst1;
    u16 *dst2;
    s32 cnt;
    s32 cnt0;
    s32 cnt1;
    s32 cnt2;
    u16 cur_idx;

    cur_idx = ((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->idx[bucket];
    {
        u16 idx3 = ((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->idx[3];
        u16 *p;
        src = F5_PTR_GET(((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->lists[cur_idx], u16);
        cnt = *src;
        p = src;
        ((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->idx[bucket] = idx3;
        src++;
        ((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->idx[3] = cur_idx;
        *p = 0;
    }

    dst0 = F5_PTR_GET(((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->lists[((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->idx[0]], u16);
    dst1 = F5_PTR_GET(((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->lists[((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->idx[1]], u16);
    dst2 = F5_PTR_GET(((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->lists[((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->idx[2]], u16);
    cnt0 = *dst0;
    cnt1 = *dst1;
    cnt2 = *dst2;
    dst0 += cnt0 + 1;
    dst1 += cnt1 + 1;
    dst2 += cnt2 + 1;

    if (cnt != 0) {
        s32 rem = cnt;
        do {
            u16 id = *src;
            StaticMapObjDef *obj = F5_PTR_AT(StaticMapObjDef, g_map_obj_defs, id);
            f32 t;
            f32 d0;
            f32 d1;
            f32 d2;
            f32 dist;

            t = obj->pos.x - center->x;
            d0 = t * t;
            t = obj->pos.y - center->y;
            d1 = t * t;
            t = obj->pos.z - center->z;
            d2 = t * t;
            dist = ((d0 + d1) + d2) - obj->farSq;

            if (dist <= 0.0f) {
                *dst0++ = id;
                cnt0++;
            } else if (dist < 90000.0f) {
                *dst1++ = id;
                cnt1++;
            } else {
                *dst2++ = id;
                cnt2++;
            }
            rem--;
            src++;
        } while (rem != 0);
    }

    F5_PTR_GET(((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->lists[((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->idx[0]], u16)[0] = cnt0;
    F5_PTR_GET(((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->lists[((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->idx[1]], u16)[0] = cnt1;
    F5_PTR_GET(((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->lists[((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->idx[2]], u16)[0] = cnt2;
}

s32 static_obj_cache_load_model(s32 object_id) {

    StaticMapObjDef *obj = F5_PTR_AT(StaticMapObjDef, g_map_obj_defs, object_id);
    u8 idx = F5_U32_B2(&((StaticLruCache *)F5_PTR_GET(g_static_obj_lru_cache, void))->tail);
    StaticHobInst *node;
    f32 scale;
    s32 val;

    if (((StaticLruCache *)F5_PTR_GET(g_static_obj_lru_cache, void))->elems[idx].obj_id != INVALID_IDX_U16) {
        StaticHobInst *old = F5_PTR_GET(((StaticLruCache *)F5_PTR_GET(g_static_obj_lru_cache, void))->elems[idx].hob_inst, StaticHobInst);
        if (old->has_shadow != 0) {
            model_flares_detach(old);
        }
        hob_inst_destroy(old);
        F5_PTR_AT(StaticMapObjDef, g_map_obj_defs, ((StaticLruCache *)F5_PTR_GET(g_static_obj_lru_cache, void))->elems[idx].obj_id)->cache_slot = 0;
    }

    ((StaticLruCache *)F5_PTR_GET(g_static_obj_lru_cache, void))->elems[idx].obj_id = object_id;
    obj->cache_slot = idx + 1;
    node = hob_inst_create(0, F5_PTR_GET(((StaticEnt *)F5_PTR_GET(g_actor_entries, void))[object_id].model_def, StaticModelDef));
    F5_PTR_SET(((StaticLruCache *)F5_PTR_GET(g_static_obj_lru_cache, void))->elems[idx].hob_inst, StaticHobInst, node);
    val = ((StaticEnt *)F5_PTR_GET(g_actor_entries, void))[object_id].sector_id;
    node->flags |= STATIC_HOB_INST_CACHED;
    node->sector_id = val;
    hob_inst_set_rgba_clamped(node, &obj->rgba);
    scale = F5_PTR_GET(((StaticEnt *)F5_PTR_GET(g_actor_entries, void))[object_id].model_def, StaticModelDef)->model_scale;
    matrix_scale_init(F5_PTR_GET(node->slots[0].mtx_buf, StaticMtxBuf)->mtx34, obj->scale.x * scale, obj->scale.y * scale, obj->scale.z * scale);
    if (obj->rot.x != 0.0f) {
        sincos_rotate_buffer_scaled(F5_PTR_GET(node->slots[0].mtx_buf, StaticMtxBuf)->mtx34, obj->rot.x);
    }
    if (obj->rot.y != 0.0f) {
        rot_matrix_angle_neg_call(F5_PTR_GET(node->slots[0].mtx_buf, StaticMtxBuf)->mtx34, obj->rot.y);
    }
    if (obj->rot.z != 0.0f) {
        rot_matrix_angle_scaled_call(F5_PTR_GET(node->slots[0].mtx_buf, StaticMtxBuf)->mtx34, obj->rot.z);
    }
    vec3_add_inplace(F5_PTR_GET(node->slots[0].mtx_buf, StaticMtxBuf)->mtx34, obj->pos.x, obj->pos.y, obj->pos.z);
    switch (obj->obj_type) {
        case LEVEL_OBJ_DESTRUCTIBLE:
            static_obj_destructible_handler(object_id, 1, (DestructEventArg *)obj);
            break;
        case LEVEL_OBJ_STATIC_CONTROL_CORE:
            static_obj_control_core_handler(object_id, 1, obj);
            break;
    }
    model_flares_attach(node);
    return 1;
}

static __inline__ f32 dot_vec3(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void static_obj_init_entries(void) {

    f32 mtx[16];
    StaticGroundInfo ginfo;
    StaticEnt *ent = ((StaticEnt *)F5_PTR_GET(g_actor_entries, void));
    u32 i;

    for (i = 0; i < g_map_obj_count; i++, ent++) {
        StaticMapObjDef *obj_def = F5_PTR_AT(StaticMapObjDef, g_map_obj_defs, i);
        f32 sc;
        obj_def->handle_id = i | STATIC_OBJ_HANDLE_BIT;
        ent->flags = STATIC_ENT_FLAG_VISIBLE;
        ent->vis_flag_id = 0;
        ent->obb_tag = 0xFFFF0000;
        model_asset_load_by_name(F5_PTR_GET(obj_def->name, const char));
        F5_PTR_SET(ent->model_def, StaticModelDef, hob_model_find(F5_PTR_GET(obj_def->name, const char)));
        if (*F5_PTR_GET(F5_PTR_GET(ent->model_def, StaticModelDef)->geom_hdr, s32) == STATIC_HOB_GEOM_NO_DRAW) {
            ent->flags &= ~STATIC_ENT_FLAG_VISIBLE;
        }
        sc = F5_PTR_GET(ent->model_def, StaticModelDef)->model_scale;
        matrix_scale_init(mtx, obj_def->scale.x * sc, obj_def->scale.y * sc, obj_def->scale.z * sc);
        sincos_rotate_buffer_scaled(mtx, obj_def->rot.x);
        rot_matrix_angle_neg_call(mtx, obj_def->rot.y);
        rot_matrix_angle_scaled_call(mtx, obj_def->rot.z);
        vec3_add_inplace(mtx, obj_def->pos.x, obj_def->pos.y, obj_def->pos.z);
        mtx34_transform_point(mtx, &F5_PTR_GET(ent->model_def, StaticModelDef)->bound_center, ent);
        ent->rad_sq = (mtx[1] * mtx[1] + mtx[4] * mtx[4] + mtx[7] * mtx[7]) * F5_PTR_GET(ent->model_def, StaticModelDef)->bound_rad_sq;
        ent->sector_id = 0xFFFF;
        if (g_is_indoor_sector_level == 0) {
            f32 light;
            s32 c;
            if (g_has_heightmap_terrain != 0) {
                terrain_get_height_raw(ent->pos.x, ent->pos.z, &ginfo);
                light = dot_vec3(&F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->lightDir, &ginfo.normal) * 255.0f;
                if (light < 0.0f) {
                    light = 0.0f;
                }
            } else {
                light = 255.0f;
            }
            c = (s32)(((StaticEnvLighting *)g_env_lighting_state)->amb_r + ((StaticEnvLighting *)g_env_lighting_state)->sun_scale * light);
            obj_def->rgba.r = (c > 0xFF) ? 0xFF : c;
            c = (s32)(((StaticEnvLighting *)g_env_lighting_state)->amb_g + ((StaticEnvLighting *)g_env_lighting_state)->sun_scale * light);
            obj_def->rgba.g = (c > 0xFF) ? 0xFF : c;
            c = (s32)(((StaticEnvLighting *)g_env_lighting_state)->amb_b + ((StaticEnvLighting *)g_env_lighting_state)->sun_scale * light);
            obj_def->rgba.b = (c > 0xFF) ? 0xFF : c;
            obj_def->rgba.a = (s32)light;
        }
        if (obj_def->obj_type != 6 && (obj_def->obj_type != 7 || obj_def->coll_enabled != 0)) {
            ent->flags |= 1;
        }
        switch (obj_def->obj_type) {
        case LEVEL_OBJ_DESTRUCTIBLE:
            static_obj_destructible_handler(i, 1, (DestructEventArg *)obj_def);
            break;
        case LEVEL_OBJ_STATIC_CONTROL_CORE:
            static_obj_control_core_handler(i, 1, obj_def);
            break;
        }
    }
    F5_PTR_SET(g_static_obj_obb_pool, void, (void *)(heap_alloc(0x7CC, 0)));
    mem_zero_dcache(((StaticObjObbPool *)F5_PTR_GET(g_static_obj_obb_pool, void)), 0x7CC);
    ((StaticObjObbPool *)F5_PTR_GET(g_static_obj_obb_pool, void))->cap = 0x20;
    F5_PTR_SET(((StaticObjObbPool *)F5_PTR_GET(g_static_obj_obb_pool, void))->gen, u16, ((StaticObjObbPool *)F5_PTR_GET(g_static_obj_obb_pool, void))->gen_buf);
    F5_PTR_SET(((StaticObjObbPool *)F5_PTR_GET(g_static_obj_obb_pool, void))->obbs, StaticObjObb, ((StaticObjObbPool *)F5_PTR_GET(g_static_obj_obb_pool, void))->obbs_buf);
}

static inline s32 next_grid_cell(void) {

    g_grid_iter_cur_x++;
    if (g_grid_iter_cur_x > g_grid_iter_max_x) {
        g_grid_iter_cur_z++;
        if (g_grid_iter_cur_z > g_grid_iter_max_z) {
            return -1;
        }
        g_grid_iter_cur_x = g_grid_iter_min_x;
    }
    return g_grid_iter_cur_z * F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->grid_w + g_grid_iter_cur_x;
}

static inline s32 cell_has_obj(s32 x, s32 y, u16 objId) {

    u16 idx;
    s32 i;
    if (x < 0 || x > F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->grid_w || y < 0 || y > F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->grid_h) {
        return 0;
    }
    idx = F5_PTR_GET(F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->cells, GridCell)[y * F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->grid_w + x].list_off;
    if (idx != 0) {
        for (i = 1; i <= F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->cell_lists, u16)[idx]; i++) {
            if (objId == (F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->cell_lists, u16)[idx + i] & GRID_CELL_OBJ_ID_MASK)) {
                return 1;
            }
        }
    }
    return 0;
}

void static_obj_terrain_grid_build(void) {

    u32 i;
    s32 totalObjs = 0;
    s32 usedCells = 0;
    s32 cell;
    u16 offset;
    u16 idx;
    s32 x, y;
    StaticEnt *obj;

    obj = ((StaticEnt *)F5_PTR_GET(g_actor_entries, void));
    for (i = 0; i < g_map_obj_count; i++, obj++) {
        if (obj->flags & 1) {
            for (cell = static_obj_grid_iter_begin(obj); cell != -1; cell = next_grid_cell()) {
                F5_PTR_GET(F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->cells, GridCell)[cell].list_off++;
                if (F5_PTR_GET(F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->cells, GridCell)[cell].list_off == 1) {
                    usedCells++;
                }
                totalObjs++;
            }
        }
    }

    F5_PTR_SET(((StaticTerrainCtx *)g_terrain_state)->cell_lists, u16, heap_alloc((usedCells + totalObjs + 1) * 2, 0));
    offset = 1;
    for (y = 0; y < F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->grid_h; y++) {
        for (x = 0; x < F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->grid_w; x++) {
            u16 count = F5_PTR_GET(F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->cells, GridCell)[y * F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->grid_w + x].list_off;
            if (count != 0) {
                u16 old = offset;
                offset += count + 1;
                F5_PTR_GET(F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->cells, GridCell)[y * F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->grid_w + x].list_off = old;
                F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->cell_lists, u16)[old] = 0;
            }
        }
    }

    obj = ((StaticEnt *)F5_PTR_GET(g_actor_entries, void));
    for (i = 0; i < g_map_obj_count; i++, obj++) {
        if (obj->flags & 1) {
            for (cell = static_obj_grid_iter_begin(obj); cell != -1; cell = next_grid_cell()) {
                idx = ++F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->cell_lists, u16)[F5_PTR_GET(F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->cells, GridCell)[cell].list_off];
                F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->cell_lists, u16)[F5_PTR_GET(F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->cells, GridCell)[cell].list_off + idx] = i;
            }
        }
    }

    for (y = 0; y < F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->grid_h; y++) {
        for (x = 0; x < F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->grid_w; x++) {
            idx = F5_PTR_GET(F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->cells, GridCell)[y * F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->grid_w + x].list_off;
            if (idx != 0) {
                for (cell = 1; cell <= F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->cell_lists, u16)[idx]; cell++) {
                    u16 objId = F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->cell_lists, u16)[idx + cell];
                    if (cell_has_obj(x - 1, y, objId)) {
                        F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->cell_lists, u16)[idx + cell] |= GRID_CELL_NBR_NEG_X;
                    }
                    if (cell_has_obj(x, y + 1, objId)) {
                        F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->cell_lists, u16)[idx + cell] |= GRID_CELL_NBR_POS_Y;
                    }
                    if (cell_has_obj(x + 1, y, objId)) {
                        F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->cell_lists, u16)[idx + cell] |= GRID_CELL_NBR_POS_X;
                    }
                    if (cell_has_obj(x, y - 1, objId)) {
                        F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->cell_lists, u16)[idx + cell] |= GRID_CELL_NBR_NEG_Y;
                    }
                }
            }
        }
    }
}

void static_obj_system_init(void) {

    u32 i;
    s32 j;
    u16 *p;
    u32 *lru;

    if (g_map_obj_count != 0) {
        F5_PTR_SET(g_static_obj_dist_buckets, void, (void *)(heap_alloc(g_map_obj_count * 8 + 0x28, 0)));
        for (i = 0; i < 4; i++) {
            *(F5_PTR_SET(((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->lists[i], u16, &((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->data[i * (g_map_obj_count + 1)])) = 0;
            ((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->idx[i] = i;
        }
        p = F5_PTR_GET(((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->lists[((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->idx[2]], u16) + 1;
        for (i = 0; i < g_map_obj_count; i++, p++) {
            *p = i;
        }
        *F5_PTR_GET(((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->lists[((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->idx[2]], u16) = i;
        ((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->phase = 4;

        F5_PTR_SET(g_actor_entries, void, (void *)(heap_alloc(g_map_obj_count * sizeof(StaticEnt), 0)));
        mem_zero_dcache(((StaticEnt *)F5_PTR_GET(g_actor_entries, void)), g_map_obj_count * sizeof(StaticEnt));
        static_obj_init_entries();

        F5_PTR_SET(g_static_obj_lru_cache, void, (void *)(heap_alloc(sizeof(StaticLruCache), 0)));
        for (i = 0; i < 0x40; i++) {
            ((StaticLruCache *)F5_PTR_GET(g_static_obj_lru_cache, void))->elems[i].obj_id = 0xFFFF;
            F5_PTR_SET(((StaticLruCache *)F5_PTR_GET(g_static_obj_lru_cache, void))->elems[i].hob_inst, StaticHobInst, NULL);
        }
        lru = ((StaticLruCache *)F5_PTR_GET(g_static_obj_lru_cache, void))->lru;
        for (j = 0; j < 0x40; j++) {
            lru[j] = (((j - 1) & STATIC_LRU_NEXT_MASK) << 8) | ((j + 1) & STATIC_LRU_NEXT_MASK);
        }
        lru[0x41] = 0x3F00;
        lru[0x40] = 0;
        lru[0] = (lru[0] & STATIC_LRU_PREV_CLEAR) | STATIC_LRU_HEAD_SENTINEL_PREV;
        lru[0x3F] = (lru[0x3F] & ~STATIC_LRU_NEXT_MASK) | STATIC_LRU_TAIL_SENTINEL_NEXT;

        if (g_is_indoor_sector_level != 0) {
            static_obj_sector_index_build();
        }
        if (g_has_heightmap_terrain == 0) {
            static_obj_quadtree_build();
        } else {
            static_obj_terrain_grid_build();
        }

        for (i = 0; i < g_map_obj_count; i++) {
            if (F5_PTR_AT(StaticMapObjDef, g_map_obj_defs, i)->vis_init_flag < 0) {
                ((StaticEnt *)F5_PTR_GET(g_actor_entries, void))[i].flags &= ~(STATIC_ENT_FLAG_COLLIDABLE | STATIC_ENT_FLAG_VISIBLE);
            }
        }
    }
}

static __inline__ s32 check_flag_u14(u32 id) {
    if (id >= 1 && id < STATIC_SCRIPT_FLAG_COUNT) {
        u32 *p = &g_script_flags[(id >> 5) & 3];
        u32 bit = 1U << (id & STATIC_SCRIPT_BIT_MASK);
        return (*p & bit) != 0;
    }
    return ai_difficulty_to_index(id - STATIC_SCRIPT_FLAG_COUNT);
}

static __inline__ u32 lru_clear_links(u32 v) {
    return (v & STATIC_LRU_LINKS_CLEAR) | STATIC_LRU_HEAD_SENTINEL_PREV;
}

static __inline__ void lru_touch(StaticLruCache *pool, StaticMapObjDef *obj) {
    u32 *lru = pool->lru;
    u32 idx = obj->cache_slot - 1;
    u32 val = lru[idx];
    u32 next = val & STATIC_LRU_NEXT_MASK;
    u32 prev = val & STATIC_LRU_PREV_MASK;

    lru[next] = prev | (lru[next] & STATIC_LRU_PREV_CLEAR);
    lru[prev >> 8] = (lru[prev >> 8] & ~STATIC_LRU_NEXT_MASK) | next;
    next = pool->head;
    pool->head = idx;
    lru[idx] = lru_clear_links(val) | next;
    lru[next] = (lru[next] & STATIC_LRU_PREV_CLEAR) | (idx << 8);
}

static __inline__ void set_node_color(StaticHobInst *model_instance, ColorRGBA *rgba) {
    s32 mask, bits, count;
    StaticHobSlot *p;

    if (rgba->a > model_instance->alpha) {
        if (rgba->a - model_instance->alpha > 0x40) {
            rgba->a = model_instance->alpha + 0x40;
        }
    }
    model_instance->alpha = rgba->a;
    bits = STATIC_HOB_NODE_COLOR_BIT;
    mask = ~STATIC_HOB_NODE_COLOR_BIT;
    if (rgba->a == STATIC_ALPHA_OPAQUE) {
        mask = ~STATIC_HOB_NODE_COLOR_ALPHA;
    } else {
        bits = STATIC_HOB_NODE_COLOR_ALPHA;
    }
    count = ((StaticHobCount *)F5_PTR_GET(F5_PTR_GET(model_instance->model_def, StaticModelDef)->geom_hdr, s32))->count;
    p = model_instance->slots;
    while (count > 0) {
        StaticHobNode *node = F5_PTR_GET(p->node, StaticHobNode);
        count--;
        while (node != NULL) {
            node->flags = (node->flags & mask) | bits;
            node->color = *rgba;
            node = F5_PTR_GET(node->next, struct StaticHobNode);
        }
        p++;
    }
}

void static_obj_render_visible(CamArg *render_ctx) {

    if (g_map_obj_count != 0) {
        u16 phase = ((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->phase;
        u32 drawn;
        u16 *entPtr;
        u16 id;
        StaticEnt *ent;
        StaticMapObjDef *obj;
        StaticLruEntry *elem;
        s32 vis;

        if (phase == 4) {
            static_obj_update_dist_buckets(2, (Vec3f *)F5_PTR_GET(render_ctx->cam_pos, f32));
        } else if (phase & 1) {
            static_obj_update_dist_buckets(1, (Vec3f *)F5_PTR_GET(render_ctx->cam_pos, f32));
        } else {
            static_obj_update_dist_buckets(0, (Vec3f *)F5_PTR_GET(render_ctx->cam_pos, f32));
        }
        ((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->phase = (((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->phase + 1) % 5;

        if (g_is_indoor_sector_level != 0) {
            u16 *stamps;
            u16 stamp;
            u16 *cellPtr;
            drawn = 0;
            stamp = ++((StaticSpatialIdx *)g_static_obj_spatial_idx)->stamp;
            cellPtr = F5_PTR_GET(g_world_vis_sector_ids, u16);
            stamps = F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->stamps, u16);

            while (*cellPtr != INVALID_IDX_U16) {
                if (F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->sector_lists, u16)[*cellPtr] != INVALID_IDX_U16) {
                    entPtr = &F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->sector_lists, u16)[F5_PTR_GET(((StaticSpatialIdx *)g_static_obj_spatial_idx)->sector_lists, u16)[*cellPtr]];
                    while (*entPtr != INVALID_IDX_U16) {
                        id = *entPtr;
                        if (stamps[id] != stamp) {
                            stamps[id] = stamp;
                            ent = &((StaticEnt *)F5_PTR_GET(g_actor_entries, void))[id];
                            if ((ent->flags & 2) != 0) {
                                if (ent->vis_flag_id == 0 || !check_flag_u14(ent->vis_flag_id)) {
                                    vis = hob_sphere_frustum_cull(render_ctx, ent, sqrtf(ent->rad_sq));
                                    if (vis != 0) {
                                        obj = F5_PTR_AT(StaticMapObjDef, g_map_obj_defs, id);
                                        if (obj->cache_slot != 0 || static_obj_cache_load_model(id) != 0) {
                                            StaticLruCache *pool = ((StaticLruCache *)F5_PTR_GET(g_static_obj_lru_cache, void));
                                            lru_touch(pool, obj);
                                            obj->rgba.a = 0xFF;
                                            elem = &pool->elems[obj->cache_slot - 1];
                                            set_node_color(F5_PTR_GET(elem->hob_inst, StaticHobInst), &obj->rgba);
                                            model_update_dynamic_lighting(F5_PTR_GET(elem->hob_inst, StaticHobInst), 0);
                                            if (ent->flags & 8) {
                                                switch (obj->obj_type) {
                                                    case LEVEL_OBJ_DESTRUCTIBLE:
                                                        static_obj_destructible_handler(id, 4, (DestructEventArg *)render_ctx);
                                                        break;
                                                    case LEVEL_OBJ_STATIC_CONTROL_CORE:
                                                        static_obj_control_core_handler(id, 4, render_ctx);
                                                        break;
                                                }
                                            }
                                            hob_inst_enqueue_draw(render_ctx, F5_PTR_GET(elem->hob_inst, StaticHobInst), vis, 3);
                                            if (F5_PTR_GET(elem->hob_inst, StaticHobInst)->has_shadow != 0) {
                                                model_flares_submit(render_ctx, F5_PTR_GET(elem->hob_inst, StaticHobInst));
                                            }
                                            if (++drawn >= 0x31) {
                                                break;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        entPtr++;
                    }
                    if (drawn >= 0x31) {
                        break;
                    }
                }
                cellPtr++;
            }
        } else {
            f32 nearSq = 160000.0f;
            f32 farSq = 250000.0f;
            f32 *camPos = F5_PTR_GET(render_ctx->cam_pos, f32);
            f32 camX = camPos[0];
            f32 camY = camPos[1];
            f32 camZ = camPos[2];
            s32 count;

            if (g_has_heightmap_terrain == 0) {
                nearSq = 1.008016e10f;
                farSq = 1.010025e10f;
            }
            entPtr = F5_PTR_GET(((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->lists[((StaticDistBuckets *)F5_PTR_GET(g_static_obj_dist_buckets, void))->idx[0]], u16);
            drawn = 0;
            count = *entPtr++;
            while (count > 0) {
                id = *entPtr;
                ent = &((StaticEnt *)F5_PTR_GET(g_actor_entries, void))[id];
                if (ent->flags & 2) {
                    vis = hob_sphere_frustum_cull(render_ctx, ent, sqrtf(ent->rad_sq));
                    if (vis != 0) {
                        obj = F5_PTR_AT(StaticMapObjDef, g_map_obj_defs, id);
                        if (obj->cache_slot != 0 || static_obj_cache_load_model(*entPtr) != 0) {
                            StaticLruCache *pool = ((StaticLruCache *)F5_PTR_GET(g_static_obj_lru_cache, void));
                            f32 d, distSq;
                            lru_touch(pool, obj);
                            elem = &pool->elems[obj->cache_slot - 1];
                            if (ent->vis_flag_id != 0 && check_flag_u14(ent->vis_flag_id)) {
                                if (F5_PTR_GET(ent->model_def, StaticModelDef)->material_type == 2) {
                                    static_obj_emitter_set_active(obj->emitter_id, 0);
                                }
                                count--;
                                entPtr++;
                                continue;
                            }
                            if (F5_PTR_GET(ent->model_def, StaticModelDef)->material_type == 2) {
                                static_obj_emitter_set_active(obj->emitter_id, 1);
                            }
                            d = camX - ent->pos.x;
                            distSq = d * d;
                            d = camY - ent->pos.y;
                            distSq += d * d;
                            d = camZ - ent->pos.z;
                            distSq += d * d;
                            if (g_has_heightmap_terrain != 0) {
                                nearSq = obj->nearSq;
                                farSq = obj->farSq;
                            }
                            if (!(distSq > farSq)) {
                                u8 alpha = 0xFF;
                                s32 nLod;
                                if (!(distSq < nearSq)) {
                                    alpha = 255 - (u32)(((distSq - nearSq) * 255.0f) / (farSq - nearSq));
                                }
                                if (obj->rgba.a != alpha) {
                                    obj->rgba.a = alpha;
                                    set_node_color(F5_PTR_GET(elem->hob_inst, StaticHobInst), &obj->rgba);
                                }
                                model_update_dynamic_lighting(F5_PTR_GET(elem->hob_inst, StaticHobInst), 0);
                                do {
                                    do {
                                        do {
                                            do {
                                                do {
                                                    do {
                                                        do {
                                                            nLod = F5_PTR_GET(ent->model_def, StaticModelDef)->lod_count;
                                                        } while (0);
                                                    } while (0);
                                                } while (0);
                                            } while (0);
                                        } while (0);
                                    } while (0);
                                } while (0);
                                if (nLod > 0) {
                                    s32 lod;
                                    f32 *lodPtr;
                                    do {
                                        do {
                                            do {
                                                do {
                                                    do {
                                                        do {
                                                            lodPtr = obj->lodDist;
                                                        } while (0);
                                                    } while (0);
                                                } while (0);
                                            } while (0);
                                        } while (0);
                                    } while (0);
                                    for (lod = 0; lod < nLod; lod++) {
                                        if (distSq < *lodPtr) {
                                            break;
                                        }
                                        lodPtr++;
                                    }
                                    if (lod != F5_PTR_GET(elem->hob_inst, StaticHobInst)->cur_lod) {
                                        F5_PTR_GET(elem->hob_inst, StaticHobInst)->cur_lod = lod;
                                        hob_inst_set_lod(F5_PTR_GET(elem->hob_inst, StaticHobInst), lod);
                                    }
                                }
                                if (ent->flags & 8) {
                                    switch (obj->obj_type) {
                                        case LEVEL_OBJ_DESTRUCTIBLE:
                                            static_obj_destructible_handler(id, 4, (DestructEventArg *)render_ctx);
                                            break;
                                        case LEVEL_OBJ_STATIC_CONTROL_CORE:
                                            static_obj_control_core_handler(id, 4, render_ctx);
                                            break;
                                    }
                                }
                                hob_inst_enqueue_draw(render_ctx, F5_PTR_GET(elem->hob_inst, StaticHobInst), vis, 3);
                                if (F5_PTR_GET(elem->hob_inst, StaticHobInst)->has_shadow != 0) {
                                    model_flares_submit(render_ctx, F5_PTR_GET(elem->hob_inst, StaticHobInst));
                                }
                                if (++drawn >= 0x31) {
                                    break;
                                }
                            }
                        }
                    }
                }
                count--;
                entPtr++;
            }
        }
    }
}

u32 static_obj_get_cached_obbs(s32 object_id, StaticObjObb **out_obbs) {

    Mtx3x3 mtx;
    Vec3f mid;
    StaticEnt *ent = &((StaticEnt *)F5_PTR_GET(g_actor_entries, void))[object_id];
    if ((ent->obb_tag >> 16) == F5_PTR_GET(((StaticObjObbPool *)F5_PTR_GET(g_static_obj_obb_pool, void))->gen, u16)[ent->obb_tag & STATIC_OBB_SLOT_MASK]) {
        *out_obbs = &F5_PTR_GET(((StaticObjObbPool *)F5_PTR_GET(g_static_obj_obb_pool, void))->obbs, StaticObjObb)[ent->obb_tag & STATIC_OBB_SLOT_MASK];
        return (ent->obb_tag & STATIC_OBB_COUNT_MASK) >> 8;
    }

    {
        StaticObjObb *obb;
        u32 i;
        ObbSrcBox *box = F5_PTR_GET(F5_PTR_GET(ent->model_def, StaticModelDef)->boxes, ObbSrcBox);
        u32 count = 0;
        StaticObjObbPool *pool;
        s32 slot;
        StaticMapObjDef *inst;
        f32 scale;
        u16 gen;

        while (box->type != INVALID_IDX_U8) {
            box++;
            count++;
        }

        pool = ((StaticObjObbPool *)F5_PTR_GET(g_static_obj_obb_pool, void));
        slot = 0;
        if (pool->cur + (s32)count <= pool->cap) {
            slot = pool->cur;
        }

        *out_obbs = &F5_PTR_GET(pool->obbs, StaticObjObb)[slot];
        scale = F5_PTR_GET(ent->model_def, StaticModelDef)->model_scale;
        inst = F5_PTR_AT(StaticMapObjDef, g_map_obj_defs, object_id);
        gen = F5_PTR_GET(pool->gen, u16)[slot];
        pool->cur += count;
        ent->obb_tag = ((gen + 1) << 16) | (count << 8) | slot;

        matrix_scale_init(&mtx, inst->scale.x * scale, inst->scale.y * scale, inst->scale.z * scale);
        if (inst->rot.x != 0.0f) {
            sincos_rotate_buffer_scaled(&mtx, inst->rot.x);
        }
        if (inst->rot.y != 0.0f) {
            rot_matrix_angle_neg_call(&mtx, inst->rot.y);
        }
        if (inst->rot.z != 0.0f) {
            rot_matrix_angle_scaled_call(&mtx, inst->rot.z);
        }
        vec3_add_inplace(&mtx, inst->pos.x, inst->pos.y, inst->pos.z);

        i = 0;
        obb = &F5_PTR_GET(((StaticObjObbPool *)F5_PTR_GET(g_static_obj_obb_pool, void))->obbs, StaticObjObb)[slot];
        box = F5_PTR_GET(F5_PTR_GET(ent->model_def, StaticModelDef)->boxes, ObbSrcBox);
        while (box->type != INVALID_IDX_U8) {
            s32 k;
            f32 *boxf = (f32 *)box;
            mid.x = (box->min[0] + box->max[0]) * 0.5f;
            mid.y = (box->min[1] + box->max[1]) * 0.5f;
            mid.z = (box->min[2] + box->max[2]) * 0.5f;
            F5_PTR_GET(((StaticObjObbPool *)F5_PTR_GET(g_static_obj_obb_pool, void))->gen, u16)[slot + i]++;
            mtx34_transform_point((f32 *)&mtx, &mid, (StaticEnt *)&obb->center);

            for (k = 0; k < 3; k++) {
                f32 len;
                obb->axes[k].x = mtx.m[0][k];
                obb->axes[k].y = mtx.m[1][k];
                obb->axes[k].z = mtx.m[2][k];
                len = vec3_normalize(&obb->axes[k]);
                obb->half[k] = (boxf[k + 4] - boxf[k + 1]) * 0.5f * len;
            }
            box++;
            i++;
            obb++;
        }
        {
            u32 _n = i;
            _n = (_n ^ 1) + i;
            _n = (_n ^ 2) + i;
            _n = (_n ^ 3) + i;
            _n = (_n ^ 4) + i;
            _n = (_n ^ 5) + i;
            _n = (_n ^ 6) + i;
            _n = (_n ^ 7) + i;
            _n = (_n ^ 8) + i;
            _n = (_n ^ 9) + i;
            _n = (_n ^ 10) + i;
            _n = (_n ^ 11) + i;
            _n = (_n ^ 12) + i;
            _n = (_n ^ 13) + i;
            _n = (_n ^ 14) + i;
            _n = (_n ^ 15) + i;
            _n = (_n ^ 16) + i;
            _n = (_n ^ 17) + i;
            _n = (_n ^ 18) + i;
            _n = (_n ^ 19) + i;
            _n = (_n ^ 20) + i;
        }
        return i;
    }
}

void static_obj_compute_lighting(StaticMapObjDef *lighting, Vec3f *position, u16 sector_id) {

    StaticGroundInfo ginfo;
    f32 light;
    s32 c;

    if (g_is_indoor_sector_level != 0) {
        if (sector_id >= F5_PTR_GET(F5_PTR(SectorMgr, g_world_sector)->hdr, SectorHdr)->numSectors) {
            lighting->rgba.r = ((StaticEnvLighting *)g_env_lighting_state)->amb_r;
            lighting->rgba.g = ((StaticEnvLighting *)g_env_lighting_state)->amb_g;
            lighting->rgba.b = ((StaticEnvLighting *)g_env_lighting_state)->amb_b;
        } else {
            Sector *r = &F5_PTR_GET(F5_PTR(SectorMgr, g_world_sector)->sectors, Sector)[sector_id];
            c = ((r->amb_r + r->dir_r + 0x20) * ((StaticEnvLighting *)g_env_lighting_state)->amb_r) / 255;
            lighting->rgba.r = (c > 0xFF) ? 0xFF : c;
            c = ((r->amb_g + r->dir_g + 0x20) * ((StaticEnvLighting *)g_env_lighting_state)->amb_g) / 255;
            lighting->rgba.g = (c > 0xFF) ? 0xFF : c;
            c = ((r->amb_b + r->dir_b + 0x20) * ((StaticEnvLighting *)g_env_lighting_state)->amb_b) / 255;
            lighting->rgba.b = (c > 0xFF) ? 0xFF : c;
        }
        lighting->rgba.a = 0xFF;
        return;
    }
    if (g_has_heightmap_terrain != 0) {
        terrain_get_height_raw(position->x, position->z, &ginfo);
        light = dot_vec3(&F5_PTR_GET(((StaticTerrainCtx *)g_terrain_state)->info, StaticTerrainInfo)->lightDir, &ginfo.normal) * 255.0f;
        if (light < 0.0f) {
            light = 0.0f;
        }
    } else {
        light = 255.0f;
    }
    c = (s32)(((StaticEnvLighting *)g_env_lighting_state)->amb_r + ((StaticEnvLighting *)g_env_lighting_state)->sun_scale * light);
    lighting->rgba.r = (c > 0xFF) ? 0xFF : c;
    c = (s32)(((StaticEnvLighting *)g_env_lighting_state)->amb_g + ((StaticEnvLighting *)g_env_lighting_state)->sun_scale * light);
    lighting->rgba.g = (c > 0xFF) ? 0xFF : c;
    c = (s32)(((StaticEnvLighting *)g_env_lighting_state)->amb_b + ((StaticEnvLighting *)g_env_lighting_state)->sun_scale * light);
    lighting->rgba.b = (c > 0xFF) ? 0xFF : c;
}

static inline s32 clamp_i(s32 v, s32 lo, s32 hi) {
    s32 t = (v > lo) ? v : lo;
    return (t < hi) ? t : hi;
}

static inline f32 min_f(f32 a, f32 b) {
    return (a < b) ? a : b;
}

static inline f32 max_f(f32 a, f32 b) {
    return (a > b) ? a : b;
}

void static_obj_spawn_destruction_fx(Vec3f *explosion_pos, Vec3f *debris_pos, f32 radius, f32 intensity, Vec3f *velocity, s32 destruction_type, StaticMapObjDef *fx_src) {
    F5Vec3fPadded midPos;
    FxObjPoseBuf obj;
    s32 n1, n2, t;
    f32 scale_min, scale_max, debris_speed;

    if (intensity > 3.0f) {
        intensity = 3.0f;
    }

    t = 2;
    n1 = (s32)(intensity * 12.0f);
    if (n1 > t) {
        t = n1;
    }
    n1 = 12;
    if (t < 12) {
        n1 = t;
    }

    t = 4;
    n2 = (s32)(intensity * 18.0f);
    if (n2 > t) {
        t = n2;
    }
    n2 = 22;
    if (t < 22) {
        n2 = t;
    }

    scale_min = intensity * 0.03f;
    scale_min = min_f(max_f(scale_min, 0.02f), 0.06f);
    scale_max = intensity * 0.06f;
    scale_max = min_f(max_f(scale_max, 0.04f), 0.1f);

    explosion_cluster_spawn(explosion_pos, radius * 0.9f, n1, n2, scale_min, scale_max);

    if (intensity > 1.0f) {
        midPos.x = (explosion_pos->x + debris_pos->x) * 0.5f;
        midPos.y = (explosion_pos->y + debris_pos->y) * 0.5f;
        midPos.z = (explosion_pos->z + debris_pos->z) * 0.5f;
        pose_set_euler(&obj, fx_src->rot.x, fx_src->rot.y, fx_src->rot.z);
        obj.vel = *velocity;
        obj.pos = *(Vec3f *)&midPos;
        shockwave_spawn_raw(0x8002, &obj, 0, 0.6f, 0.82f, 0.8f);
    }

    if (intensity > 1.8f) {
        intensity = 1.8f;
    }
    if (g_is_indoor_sector_level != 0) {
        intensity *= 4.0f;
    }

    n1 = clamp_i((s32)(intensity * 8.0f), 3, 14);
    n2 = clamp_i((s32)(intensity * 16.0f), 5, 22);
    scale_min = intensity * 1.6f;
    scale_max = intensity * 0.6f;
    debris_speed = min_f(max_f(intensity * 10.0f, 8.0f), 20.0f);

    debris_chunks_spawn_random(debris_pos, radius * 0.6f, n1, n2, 5.0f, 2.0f, scale_min, scale_max, 1.0f, 1.0f, debris_speed, debris_speed * 0.1f, 5, 50, 0xFFFF);
}

const u32 k_ro_actor_core_vec3_zero[3] = { 0x00000000U, 0x00000000U, 0x00000000U };

void static_obj_emitters_stop_all(void) {

    u16 i;

    for (i = 0; i < 0x10; i++) {
        StaticEmitterSlot *p = &((StaticEmitterSlot *)g_static_obj_emitters)[i];
        if (p->allocated != 0) {
            if (p->active != 0) {
                sndRemoveEmitter(p);
                p->active = 0;
            }
            p->allocated = 0;
        }
    }
}

static __inline__ StaticEmitterSlot *get_entry_at(StaticEmitterSlot *base, s32 idx) {
    return &base[idx];
}

void static_obj_emitter_set_active(u16 emitter_id, s32 active) {

    if (emitter_id != 0) {
        if (active != (get_entry_at(((StaticEmitterSlot *)g_static_obj_emitters), emitter_id - 1)->active != 0)) {
            if (active != 0) {
                sound_emitter_start_actor(&((StaticEmitterSlot *)g_static_obj_emitters)[emitter_id - 1], &((StaticEmitterSlot *)g_static_obj_emitters)[emitter_id - 1].pos, &k_actor_core_vec3_zero, 0x2C);
                sound_play_3d_weapon_sfx(&((StaticEmitterSlot *)g_static_obj_emitters)[emitter_id - 1].pos, 0x37);
            } else {
                sndRemoveEmitter(&((StaticEmitterSlot *)g_static_obj_emitters)[emitter_id - 1]);
                sound_play_3d_weapon_sfx(&((StaticEmitterSlot *)g_static_obj_emitters)[emitter_id - 1].pos, 0x38);
            }
        }
        get_entry_at(((StaticEmitterSlot *)g_static_obj_emitters), emitter_id - 1)->active = active;
    }
}

static const Vec3f k_static_obj_zero_vel = { 0.0f, 0.0f, 0.0f };

static inline u16 alloc_emitter(void) {

    u16 i;
    for (i = 0; i < 0x10; i++) {
        if (((StaticEmitterSlot *)g_static_obj_emitters)[i].allocated == 0) {
            ((StaticEmitterSlot *)g_static_obj_emitters)[i].allocated = 1;
            return i + 1;
        }
    }
    return 0;
}

static inline StaticEmitterSlot *get_emitter(u16 idx) {

    if (idx != 0) {
        return &((StaticEmitterSlot *)g_static_obj_emitters)[idx - 1];
    }
    return NULL;
}

static inline s32 test_flag(u8 id) {
    if ((u32)(id - 1) < STATIC_SCRIPT_FLAG_MAX_IDX) {
        return (g_script_flags[(id & STATIC_SCRIPT_FLAG_MAX_IDX) >> 5] & (1 << (id & STATIC_SCRIPT_BIT_MASK))) != 0;
    }
    return ai_difficulty_to_index(id - STATIC_SCRIPT_FLAG_COUNT);
}

static inline s32 is_player_id(DestructCraftMgr *g, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (id == g->player_ids[i]) {
            return 1;
        }
    }
    return 0;
}

s32 static_obj_destructible_handler(s32 actor_obj, u16 msg_id, DestructEventArg *event_data) {

    Vec3f box_dims;
    StaticEnt *ent = &((StaticEnt *)F5_PTR_GET(g_actor_entries, void))[actor_obj];
    StaticMapObjDef *obj_def = F5_PTR_AT(StaticMapObjDef, g_map_obj_defs, actor_obj);
    StaticLruEntry *lru_entry;

    switch (msg_id) {
        case ACTOR_MSG_PRELOAD:
            model_asset_load_by_name(event_data->model_name);
            return 0;

        case ACTOR_MSG_INIT: {
            s32 val;
            s32 out;
            ent->flags |= STATIC_ENT_FLAG_DAMAGEABLE;
            val = event_data->vis_rule;
            if (val != 0 && (val & INVALID_IDX_U16) != INVALID_IDX_U16) {
                if ((val >> 16) == STATIC_SCRIPT_REF_FLAG) {
                    out = val & STATIC_SCRIPT_FLAG_MAX_IDX;
                } else {
                    out = (val & STATIC_SCRIPT_FLAG_MAX_IDX) + STATIC_SCRIPT_FLAG_COUNT;
                }
            } else {
                out = 0;
            }
            ent->vis_flag_id = out;
            if (obj_def->obj_flags & MAP_OBJ_FLAG_DESTROYED) {
                ent->flags &= STATIC_ENT_FLAG_UPPER_MASK;
                if (obj_def->cache_slot != 0) {
                    lru_entry = &((StaticLruEntry *)F5_PTR_GET(g_static_obj_lru_cache, void))[obj_def->cache_slot - 1];
                    if (hob_inst_set_destroyed_lod(F5_PTR_GET(lru_entry->hob_inst, StaticHobInst)) != 0) {
                        ent->flags |= STATIC_ENT_FLAG_VISIBLE;
                        if (obj_def->keep_coll != 0) {
                            ent->flags |= STATIC_ENT_FLAG_COLLIDABLE;
                        }
                        model_flares_detach(F5_PTR_GET(lru_entry->hob_inst, StaticHobInst));
                    }
                }
            }
            if (F5_PTR_GET(ent->model_def, StaticModelDef)->material_type == 2) {
                if (ent->vis_flag_id != 0) {
                    s32 state;
                    StaticEmitterSlot *em;
                    state = test_flag(ent->vis_flag_id) ^ 1;
                    if (obj_def->emitter_id == 0) {
                        obj_def->emitter_id = alloc_emitter();
                        em = get_emitter(obj_def->emitter_id);
                        if (em == NULL) {
                            break;
                        }
                        em->active = !state;
                    } else {
                        em = get_emitter(obj_def->emitter_id);
                    }
                    if (em != NULL) {
                        em->pos.x = obj_def->pos.x;
                        em->pos.y = obj_def->pos.y;
                        em->pos.z = obj_def->pos.z;
                        if (em->active != state) {
                            if (state != 0) {
                                sound_emitter_start_actor(em, &em->pos, &k_static_obj_zero_vel, 0x2C);
                            } else {
                                sndRemoveEmitter(em);
                            }
                            em->active = state;
                        }
                    }
                }
            }
            break;
        }

        case ACTOR_MSG_DRAW:
            lru_entry = &((StaticLruEntry *)F5_PTR_GET(g_static_obj_lru_cache, void))[obj_def->cache_slot - 1];
            lru_entry->destroy_timer -= event_data->dt;
            if (lru_entry->destroy_timer <= 0.0f) {
                ent->flags &= STATIC_ENT_FLAG_UPPER_MASK;
                if (hob_inst_set_destroyed_lod(F5_PTR_GET(lru_entry->hob_inst, StaticHobInst)) != 0) {
                    ent->flags |= STATIC_ENT_FLAG_VISIBLE;
                    if (obj_def->keep_coll != 0) {
                        ent->flags |= STATIC_ENT_FLAG_COLLIDABLE;
                    }
                    model_flares_detach(F5_PTR_GET(lru_entry->hob_inst, StaticHobInst));
                }
            }
            break;

        case ACTOR_MSG_DAMAGE:
            if (obj_def->health > 0) {
                f32 scale = F5_PTR_GET(ent->model_def, StaticModelDef)->model_scale;
                f32 vol;
                box_dims.x = obj_def->scale.x * fabsf(F5_PTR_GET(ent->model_def, StaticModelDef)->max.x - F5_PTR_GET(ent->model_def, StaticModelDef)->min.x) * scale;
                if (box_dims.x < 0.00001f) {
                    box_dims.x = 0.00001f;
                }
                box_dims.y = obj_def->scale.y * fabsf(F5_PTR_GET(ent->model_def, StaticModelDef)->max.y - F5_PTR_GET(ent->model_def, StaticModelDef)->min.y) * scale;
                if (box_dims.y < 0.00001f) {
                    box_dims.y = 0.00001f;
                }
                box_dims.z = obj_def->scale.z * fabsf(F5_PTR_GET(ent->model_def, StaticModelDef)->max.z - F5_PTR_GET(ent->model_def, StaticModelDef)->min.z) * scale;
                if (box_dims.z < 0.00001f) {
                    box_dims.z = 0.00001f;
                }
                vol = (box_dims.x * box_dims.y * box_dims.z) / 1000.0f;
                weapon_hit_fx_spawn(event_data, F5_PTR_GET(ent->model_def, StaticModelDef)->material_type);
                obj_def->health -= event_data->damage;
                if (obj_def->health <= 0) {
                    ent->flags &= ~STATIC_ENT_FLAG_DAMAGEABLE;
                    if (obj_def->cache_slot != 0) {
                        lru_entry = &((StaticLruEntry *)F5_PTR_GET(g_static_obj_lru_cache, void))[obj_def->cache_slot - 1];
                        lru_entry->destroy_timer = 0.3f;
                        ent->flags |= STATIC_ENT_FLAG_DESTROYING;
                    }
                    obj_def->obj_flags |= MAP_OBJ_FLAG_DESTROYED;
                    if (obj_def->script_off != 0) {
                        script_eval_rules((u8 *)obj_def + obj_def->script_off, 0, obj_def, 0);
                    }
                    if (obj_def->keep_coll == 0) {
                        ent->flags &= ~STATIC_ENT_FLAG_COLLIDABLE;
                    }
                    if (obj_def->destruct_type != 3) {
                        static_obj_spawn_destruction_fx(&ent->pos, &obj_def->pos, sqrtf(ent->rad_sq), vol, &box_dims, obj_def->destruct_type, obj_def);
                    } else {
                        explosion_spawn_cluster_debris(ent, sqrtf(ent->rad_sq), F5_U32_B3(&obj_def->destruct_type), ent->sector_id, is_player_id(&g_player_craft_mgr, event_data->attacker_id), 0);
                    }
                    switch (obj_def->destruct_type) {
                        case STATIC_DESTRUCT_SMALL:
                            sound_play_3d_weapon_sfx(ent, 0x32);
                            break;
                        case STATIC_DESTRUCT_MEDIUM:
                            sound_play_3d_weapon_sfx(ent, 0x31);
                            break;
                        case STATIC_DESTRUCT_LARGE:
                            sound_play_3d_weapon_sfx(ent, 0x30);
                            break;
                        case STATIC_DESTRUCT_DEBRIS:
                            sound_play_3d_weapon_sfx(ent, 0x7B);
                            break;
                    }
                    if (cutscene_actor_whitelist_has(obj_def) != 0) {
                        cutscene_start_death_cam(obj_def);
                    }
                }
                if (F5_PTR_GET(ent->model_def, StaticModelDef)->material_type == 2) {
                    event_data->hit_sfx = 0x72;
                }
            }
            break;
        default:
            return 0;
    }
    return 1;
}

StaticLruEntry *static_obj_get_cache_entry(s32 object_id) {

    StaticMapObjDef *obj_def;

    obj_def = F5_PTR_AT(StaticMapObjDef, g_map_obj_defs, object_id);
    if ((u8)obj_def->cache_slot != 0) {
        return &F5_PTR_GET(g_static_obj_lru_cache, StaticLruEntry)[(u8)obj_def->cache_slot - 1];
    }
    return NULL;
}

void static_obj_noop(void) {
}

void hob_inst_set_alpha_clamped(StaticHobInst *model_instance, u8 alpha_value) {
    if (alpha_value != model_instance->alpha) {
        s32 mask, bits, count;
        StaticHobSlot *p;
        if (model_instance->alpha < alpha_value) {
            if (alpha_value - model_instance->alpha > 0x30) {
                alpha_value = model_instance->alpha + 0x30;
            }
        }
        model_instance->alpha = alpha_value;
        bits = STATIC_HOB_NODE_COLOR_BIT;
        mask = ~STATIC_HOB_NODE_COLOR_BIT;
        if (alpha_value == STATIC_ALPHA_OPAQUE) {
            mask = ~STATIC_HOB_NODE_COLOR_ALPHA;
        } else {
            bits = STATIC_HOB_NODE_COLOR_ALPHA;
        }
        count = ((StaticHobCount *)F5_PTR_GET(F5_PTR_GET(model_instance->model_def, StaticModelDef)->geom_hdr, s32))->count;
        p = model_instance->slots;
        while (count > 0) {
            StaticHobNode *node = F5_PTR_GET(p->node, StaticHobNode);
            count--;
            while (node != NULL) {
                node->color.a = alpha_value;
                node->flags = (node->flags & mask) | bits;
                node = F5_PTR_GET(node->next, struct StaticHobNode);
            }
            p++;
        }
    }
}

void hob_inst_set_rgba_clamped(StaticHobInst *model_instance, ColorRGBA *rgba) {
    s32 mask, bits, count;
    StaticHobSlot *p;

    if (rgba->a > model_instance->alpha) {
        if (rgba->a - model_instance->alpha > 0x40) {
            rgba->a = model_instance->alpha + 0x40;
        }
    }
    model_instance->alpha = rgba->a;
    bits = STATIC_HOB_NODE_COLOR_BIT;
    mask = ~STATIC_HOB_NODE_COLOR_BIT;
    if (rgba->a == STATIC_ALPHA_OPAQUE) {
        mask = ~STATIC_HOB_NODE_COLOR_ALPHA;
    } else {
        bits = STATIC_HOB_NODE_COLOR_ALPHA;
    }
    count = ((StaticHobCount *)F5_PTR_GET(F5_PTR_GET(model_instance->model_def, StaticModelDef)->geom_hdr, s32))->count;
    p = model_instance->slots;
    while (count > 0) {
        StaticHobNode *node = F5_PTR_GET(p->node, StaticHobNode);
        count--;
        while (node != NULL) {
            node->flags = (node->flags & mask) | bits;
            node->color = *rgba;
            node = F5_PTR_GET(node->next, struct StaticHobNode);
        }
        p++;
    }
}

void static_obj_apply_hit_from_coll(StaticCollHitData *hit_data) {
    static_obj_apply_hit(F5_PTR_GET(hit_data->coll_hit, StaticCollHitRef)->obj_id | STATIC_OBJ_HANDLE_BIT, hit_data);
}

void static_obj_apply_hit(u32 object_handle, void *event_data) {

    u32 idx;
    StaticEnt *ent;
    u32 bad = ((object_handle >> 31) ^ 1) | ((idx = object_handle & INVALID_IDX_U16) >= g_map_obj_count);

    if (bad) {
        return;
    }
    ent = &F5_PTR_GET(g_actor_entries, StaticEnt)[idx];
    if (!(ent->flags & STATIC_ENT_FLAG_DAMAGEABLE)) {
        weapon_hit_fx_spawn(event_data, 0, event_data, idx);
        return;
    }
    switch (*F5_PTR_AT(u16, g_map_obj_defs, idx)) {
    case LEVEL_OBJ_DESTRUCTIBLE:
        static_obj_destructible_handler(idx, 5, event_data);
        break;
    case LEVEL_OBJ_STATIC_CONTROL_CORE:
        static_obj_control_core_handler(idx, 5, event_data, idx);
        break;
    }
}

StaticEnt *static_obj_get_entry_by_id(s32 object_id) {

    u32 idx;

    if ((object_id >= 0) || (idx = object_id & INVALID_IDX_U16, (((u32) g_map_obj_count < idx) != 0))) {
        return NULL;
    }
    return &F5_PTR_GET(g_actor_entries, StaticEnt)[idx];
}

void *static_obj_get_def_by_id(s32 object_id) {

    u32 idx;

    if ((object_id >= 0) || (idx = object_id & INVALID_IDX_U16, (((u32) g_map_obj_count < idx) != 0))) {
        return NULL;
    }
    return F5_PTR_AT(void, g_map_obj_defs, idx);
}

void static_obj_get_pose(u32 object_id, s32 out_matrix) {

    s32 mtx[0x10];
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    f32 model_scale;
    s32 obj_idx;
    StaticMapObjDef *obj_def;
    StaticEnt *entry;

    entry = &((StaticEnt *)F5_PTR_GET(g_actor_entries, void))[(u16)object_id];
    obj_idx = (u16)object_id;
    model_scale = F5_PTR_GET(entry->model_def, StaticModelDef)->model_scale;
    obj_def = F5_PTR_AT(StaticMapObjDef, g_map_obj_defs, obj_idx);
    matrix_scale_init(mtx, obj_def->scale.x * model_scale, obj_def->scale.y * model_scale, obj_def->scale.z * model_scale);
    rot_x = obj_def->rot.x;
    if (rot_x != 0.0f) {
        sincos_rotate_buffer_scaled(mtx, rot_x);
    }
    rot_y = obj_def->rot.y;
    if (rot_y != 0.0f) {
        rot_matrix_angle_neg_call(mtx, rot_y);
    }
    rot_z = obj_def->rot.z;
    if (rot_z != 0.0f) {
        rot_matrix_angle_scaled_call(mtx, rot_z);
    }
    vec3_add_inplace(mtx, obj_def->pos.x, obj_def->pos.y, obj_def->pos.z);
    matrix_scatter_copy_orthonormalize(out_matrix, mtx);
}

u32 static_obj_iter_collidable_first(CollIterOut *iterator) {

    StaticEnt *p = ((StaticEnt *)F5_PTR_GET(g_actor_entries, void));
    u32 i;

    for (i = 0; i < g_map_obj_count; i++, p++) {
        if (p->flags & STATIC_ENT_FLAG_COLLIDABLE) {
            iterator->next_handle = (i + 1) | STATIC_OBJ_HANDLE_BIT;
            return i | STATIC_OBJ_HANDLE_BIT;
        }
    }
    return INVALID_IDX_U16;
}

s32 static_obj_iter_collidable_next(s32 *iterator) {

    s32 handle;
    u32 idx;
    StaticEnt *ent;

    handle = *iterator;
    if ((handle >= 0) || (idx = handle & INVALID_IDX_U16, ((idx < (u32) g_map_obj_count) == 0))) {
        return INVALID_IDX_U16;
    }
    ent = &F5_PTR_GET(g_actor_entries, StaticEnt)[idx];
    while (idx < (u32) g_map_obj_count) {
        if (ent->flags & STATIC_ENT_FLAG_COLLIDABLE) {
            *iterator = (idx + 1) | STATIC_OBJ_HANDLE_BIT;
            return idx | STATIC_OBJ_HANDLE_BIT;
        }
        idx += 1;
        ent++;
    }
    return INVALID_IDX_U16;
}

void static_obj_emitters_reset_slots(void) {

    u16 idx;

    for (idx = 0; idx < 0x10U; idx++) {
        ((StaticEmitterSlot *)g_static_obj_emitters)[idx].allocated = 0;
    }
}
