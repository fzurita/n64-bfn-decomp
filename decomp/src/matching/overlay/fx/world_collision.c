/* Merged Pure-C TU: overlay/fx/world_collision (18 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

typedef union {
    u32 u_arr[1];
    s32 scalar;
    s32 s_arr[1];
} SectorCollVisitedCounts;

typedef union {
    s32 s_arr[1];
    s32 scalar;
    u32 u_arr[1];
} SectorCollHitCounts;

extern SectorCollVisitedCounts g_sector_coll_visited_counts;
extern SectorCollHitCounts g_sector_coll_hit_counts;

#define SECTOR_COLL_STACK_CAP        0x80
#define SECTOR_PORTAL_CELL_IDX_MASK  0x0FFF0000
#define SECTOR_PORTAL_SKIP_FLAG      0x10000000

typedef enum SectorCellFlags {
    SECTOR_CELL_FLAG_HAS_AABB = 0x1000
} SectorCellFlags;

typedef enum SectorFaceFlags {
    SECTOR_FACE_FLAG_SOLID = 0x0004
} SectorFaceFlags;

typedef enum SectorCollHitFlags {
    SECTOR_HIT_FLAG_GEOM           = 0x0002,
    SECTOR_HIT_FLAG_FACE           = 0x0004,
    SECTOR_HIT_FLAG_EDGE_VERT      = 0x0018,
    SECTOR_HIT_FLAG_PORTAL         = 0x0020,
    SECTOR_HIT_FLAG_PORTAL_OR_WALL = 0x0021,
    SECTOR_HIT_FLAG_CELL_LINK      = 0x0040
} SectorCollHitFlags;

typedef enum SectorCollQueryFlags {
    SECTOR_QFLAG_SKIP_PORTAL_WALK = 0x0002,
    SECTOR_QFLAG_SKIP_FACES       = 0x0004,
    SECTOR_QFLAG_FILTER_ONE_SIDED = 0x0010,
    SECTOR_QFLAG_WALLS_ONLY       = 0x0200,
    SECTOR_QFLAG_ALLOW_BACKFACE   = 0x0400,
    SECTOR_QFLAG_FLOORS_ONLY      = 0x2000,
    SECTOR_QFLAG_ALT_VISIT        = 0x8000
} SectorCollQueryFlags;

typedef enum WorldCollMaskFlags {
    WORLD_COLL_MASK_TERRAIN = 0x0020,
    WORLD_COLL_MASK_STATIC  = 0x0040,
    WORLD_COLL_MASK_ACTORS  = 0x0080,
    WORLD_COLL_MASK_WALLS   = 0x0100,
    WORLD_COLL_MASK_FLOORS  = 0x0200
} WorldCollMaskFlags;

typedef enum ActorModelCollFlags {
    ACTOR_MODEL_FLAG_NO_COLL      = 0x0010,
    ACTOR_MODEL_FLAG_FORCE_SWEEP  = 0x0040,
    ACTOR_COLL_FLAG_HIT_THIS_STEP = 0x0040
} ActorModelCollFlags;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    u32 flags;
    u16 norm_idx;
    u16 vert_idx;
} SectorCollFace;
typedef struct {
    u16 flags;
    u16 face_idx;
    u8 face_count;
    u8 pad5[0xB];
    u16 obj_idx;
    u8 pad12[0x10];
    s16 max_x; /* 0x22 */
    s16 max_y; /* 0x24 */
    s16 max_z; /* 0x26 */
    s16 min_x; /* 0x28 */
    s16 min_y; /* 0x2A */
    s16 min_z; /* 0x2C */
} SectorCollCell;
typedef struct {
    u8 pad0[4];
    s32 verts;
    F5_PTR_CELL(Vec3s) normals;     /* 0x08 */
    F5_PTR_CELL(SectorCollFace) faces;  /* 0x0C */
    F5_PTR_CELL(u8) objs_base;      /* 0x10 */
    u32 cell_count;
    F5_PTR_CELL(s32) obj_list;      /* 0x18 */
} SectorCollWorld;
typedef struct {
    s32 flags;          /* 0x00 */
    s32 extra_flags;           /* 0x04 */
    F5_PTR_CELL(SectorCollFace) face;   /* 0x08 */
    s32 obj_entry;      /* 0x0C */
    Vec3f norm;         /* 0x10 */
    f32 dist;           /* 0x1C */
    u8 consumed;           /* 0x20 */
    u8 pad21[3];
    Vec3f hit_pos;      /* 0x24 */
    F5_PTR_CELL(SectorCollCell) cell;   /* 0x30 */
} SectorCollHitRec;
typedef struct {
    u16 flags;
    u8 pad2[0x20];
    s16 minX;
    s16 minY;
    s16 minZ;
    s16 maxX;
    s16 maxY;
    s16 maxZ;
    u8 pad2E[0x16];
} MoveCollCell;
typedef struct {
    s32 type;
    u8 pad4[0x8];
    s32 cellInfo;
    u8 pad10[0xC];
    f32 dist;
    s8 used;
    u8 pad21[0x13];
} MoveCollHit;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(MoveCollCell) cells;
} MoveCollWorld;
typedef struct {
    s32 hit_type;
    Vec3f pos;
    u8 pad10[0xC];
    f32 t;
} StopPosHit;
typedef struct {
    s32 hit_type;
    Vec3f pos;
    Vec3f norm;
    f32 t;
    f32 dist;
    f32 target_rad_sqrt;
} SphereSweepHit;
typedef struct {
    Vec3f pos;
    f32 rad_sq;
} CraftCollSphere;
typedef struct {
    u8 pad0[0x64];
    s32 has_coll_boxes;
} ActorModelData;
typedef struct {
    F5_PTR_CELL(ActorModelData) model_data;
    u8 pad4[4];
    u16 flags8;
    u8 padA[4];
    u16 area;
} ActorModelNode;
typedef struct {
    u8 pad0[0x24];
    Vec3f vel;
} ActorKinematics;
typedef struct {
    u8 pad0[8];
    u32 flags8;
} ActorCollFlags;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(ActorKinematics) kinematics;
    F5_PTR_CELL(ActorModelNode) model_node;
    F5_PTR_CELL(ActorCollFlags) coll_flags;
    s32 id14;
} MovingActorEntry;
typedef struct {
    Vec3f vec;
    f32 timer;
    s32 active;
    s32 priority;
} CraftPushImpulse;
typedef struct {
    Vec3f pos;            /* 0x000 */
    u8 pad0C[0x18];
    Vec3f vel24;          /* 0x024 */
    F5_PTR_CELL(ActorModelNode) model_node;    /* 0x030 */
    u8 pad34[0x2F8];
    s32 actor_id;           /* 0x32C */
    u8 pad330[0xB8];
    CraftPushImpulse slots[5]; /* 0x3E8 */
} CraftCollState;
typedef struct {
    s32 hit_type;
    Vec3f pos;            /* 0x04 */
    Vec3f normal;         /* 0x10 */
    u8 pad1C[0x14];
    s32 obj_id;           /* 0x30 */
} CraftCollHitInfo;
typedef struct {
    s32 attacker_id;             /* 0x00 */
    s32 sender;           /* 0x04 */
    s16 type;             /* 0x08 */
    u16 dmg;              /* 0x0A */
    Vec3f knockback;      /* 0x0C */
    F5_PTR_CELL(CraftCollHitInfo) hit;   /* 0x18 */
    s32 sfx;              /* 0x1C */
} CraftCollDamageMsg;
typedef struct {
    u8 pad0[0x120];
    u32 flags120;
} PlayerCraftCollSlot;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(PlayerCraftCollSlot) slots[2];
} PlayerCraftCollMgr;
typedef struct {
    s32 vals[3];
} EntityTypeFilter;
typedef struct {
    f32 x, y, z;
} SweepVec3;
typedef struct {
    SweepVec3 pos;
    f32 r2;
} ActorSweepSphere;
typedef struct {
    u8 pad0[0x64];
    s32 has_mesh;
} ActorSweepModelData;
typedef struct {
    F5_PTR_CELL(ActorSweepModelData) model;
    u8 pad4[4];
    u16 flags;      /* 0x08 */
    u8 padA[4];
    u16 vis_id;     /* 0x0E */
} ActorSweepNode;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(ActorSweepNode) node; /* 0x0C */
    u8 pad10[4];
    s32 obj_id;       /* 0x14 */
} ActorSweepEntry;
typedef struct {
    s16 type;         /* 0x00 */
    u8 pad2[0x1A];
    f32 t;            /* 0x1C */
    f32 dist;         /* 0x20 */
    f32 rad;          /* 0x24 */
    u8 pad28[8];
    s32 obj_id;       /* 0x30 */
} ActorSweepHit;
typedef struct {
    Vec3f center;
    f32 rad_sq;
} OverlapSphere;
typedef struct {
    u8 pad0[0x24];
    Vec3f vel;
} OverlapActorState;
typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[4];
    u16 sector_id;
} OverlapActorModel;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(OverlapActorState) state;
    F5_PTR_CELL(OverlapActorModel) model;
    s32 coll_flags;
    s32 id;
} OverlapActorEntry;
typedef struct {
    u16 type;
    u16 pad2;
    Vec3f pos;
    Vec3f norm;
    u8 pad1C[0x14];
    s32 target_id;
    s32 extra;
} OverlapHitInfo;
typedef struct {
    u32 attacker_id;
    s32 sender_id;
    u16 damage_type;
    u16 damage;
    Vec3f vel;
    F5_PTR_CELL(OverlapHitInfo) hit;
    s32 sfx_id;
} OverlapDamageMsg;
typedef struct {
    s32 vals[3];
} OverlapTypeFilter;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} Vec3Pad;
typedef struct {
    u8 pad0[0x12];
    u16 numCells;
    u8 pad14[0x20];
    f32 offX;
    f32 offY;
    f32 offZ;
} SweepWorldHdr;
typedef struct {
    u8 pad0[0x44];
} SweepWorldCell;
typedef struct {
    s32 type;
    u8 pad4[0x8];
    s32 cellInfo;
    Vec3f norm;
    f32 dist;
    s8 used;
    u8 pad21[3];
    Vec3f hitPos;
    u8 pad30[4];
} SweepSectorHit;
typedef struct {
    F5_PTR_CELL(SweepWorldHdr) hdr;
    u8 pad4[0xC];
    F5_PTR_CELL(SweepWorldCell) cells;
} SweepWorldData;
typedef struct {
    s16 hit_type;
    u16 pad2;
    Vec3f pos;
    Vec3f norm;
    f32 t;
    f32 dist;
    u8 pad24[8];
    u16 cellIdx;
    u16 pad2E;
    s32 obj_id;
} SectorSweepOutHit;
typedef struct {
    u8 pad0[0x12];
    u16 numCells;
    u8 pad14[0x20];
    f32 offX;
    f32 offY;
    f32 offZ;
} SlideWorldHdr;
typedef struct {
    u16 flags;
    u8 pad2[0x20];
    s16 minX;
    s16 minY;
    s16 minZ;
    s16 maxX;
    s16 maxY;
    s16 maxZ;
    u8 pad2E[0x16];
} SlideWorldCell;
typedef struct {
    s32 type;
    u8 pad4[0x8];
    s32 cellInfo;
    Vec3f norm;
    f32 dist;
    s8 used;
    u8 pad21[0x13];
} SlideSectorHit;
typedef struct {
    F5_PTR_CELL(SlideWorldHdr) hdr;
    u8 pad4[0xC];
    F5_PTR_CELL(SlideWorldCell) cells;
} SlideWorldData;
typedef struct {
    f32 x, y, z;
} RayVec3;
typedef struct {
    s16 hit_type;
    u8 pad2[2];
    RayVec3 pos;
    RayVec3 norm;
    f32 t;
    f32 dist;
    u8 pad24[8];
    u16 sector_id;
    u8 pad2E[2];
    s32 obj_id;
} SectorRayOutHit;
typedef struct {
    s32 head_words[7];
    f32 t;
    s32 tail_words[5];
} WorldSweepHit;
typedef struct {
    s32 type;
    u8 pad4[8];
    s32 cell_info;
    u8 pad10[0xC];
    f32 dist;
    s8 consumed;
    u8 pad21[0x13];
} TraverseHitRec;
typedef struct {
    u8 pad0[0x10];
    s32 cells_base;
} TraverseWorldData;

extern s32 g_poly_coll_verts;
extern s32 g_poly_coll_indices;
extern f32 g_poly_coll_vert_scale;
extern Vec3f g_poly_coll_normal;
extern Vec3f g_poly_coll_hit_pos;
extern s32 g_sector_coll_stack_depth;
extern u8 g_sector_move_collided;
extern u8 g_is_indoor_sector_level;
extern PlayerCraftCollMgr g_player_craft_mgr;
extern s32 g_entity_list_shields;
extern const OverlapTypeFilter k_indoor_overlap_entity_lists;
extern u8 g_current_level_id;
extern u8 g_has_heightmap_terrain;

extern s32 world_face_get_vert_indices(SectorCollFace *);
extern s32 poly_coll_sweep_sphere_vs_poly(Vec3f *, Vec3f *, f32, f32, f32 *, Vec3f *, s32);
extern s32 poly_coll_sweep_portal_poly(Vec3f *, Vec3f *, f32, f32, s32, f32 *, s32);
extern f32 vec3_normalize(Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern s32 actor_list_iter_begin(s32, s32 *);
extern s32 actor_list_iter_next(s32 *);
extern void sound_play_3d_weapon_sfx(Vec3f *, s32);
extern s32 coll_sphere_sweep_meshes(void *, Vec3f *, f32, WorldSweepHit *, f32);
extern s32 static_obj_sphere_sweep(void *, Vec3f *, f32, WorldSweepHit *, f32);
extern s32 obb_raycast_terrain_grid(void *, Vec3f *, f32, WorldSweepHit *, u16);
f32 sector_coll_visit_cell(u32 cell, u32 origin, u32 dir, f32 max_t, f32 radius, s32 coll_flags);
void sector_coll_stack_reset_frame(void);
s32 sector_coll_mark_cell_visited(void *cell);
s32 sector_coll_is_cell_visited(void *cell);

extern F5Ptr32 g_world_sector;
extern u8 g_sector_coll_hits[];
extern s32 coll_sphere_sweep_model_boxes(void *, void *, void *, f32, void *, f32);
extern void *hob_inst_get_bounds(void *);
extern u32 world_pvs_prefetch_sector(u16);
extern s32 actor_send_msg(u32, s32, s32);
extern void *actor_get_entry(u32);
extern u8 g_entity_type_lists[];

static inline u8 has_obj_entry(s32 entry) {
    extern F5_PTR_CELL(void) g_sector_coll_visited_cells[][128];

    u32 i;
    void *ptr = (void *)((((u32)(entry & SECTOR_PORTAL_CELL_IDX_MASK) >> 16) * 0x44) + (u32)F5_PTR_GET(F5_PTR(SectorCollWorld, g_world_sector)->objs_base, u8));
    for (i = 0; i < g_sector_coll_visited_counts.u_arr[g_sector_coll_stack_depth]; i++) {
        if (F5_PTR_GET(g_sector_coll_visited_cells[g_sector_coll_stack_depth][i], void) == ptr) {
            return 1;
        }
    }
    return 0;
}

static inline void push_face_hit(s32 flags, f32 dist, SectorCollFace *face, SectorCollCell *cell, Vec3f *norm) {

    s32 idx = g_sector_coll_hit_counts.s_arr[g_sector_coll_stack_depth];
    if (idx != 128) {
        SectorCollHitRec *rec;
        g_sector_coll_hit_counts.s_arr[g_sector_coll_stack_depth] = idx + 1;
        rec = &((SectorCollHitRec (*)[128])g_sector_coll_hits)[g_sector_coll_stack_depth][idx];
        rec->extra_flags = 0;
        rec->consumed = 0;
        rec->flags = flags;
        rec->dist = dist;
        F5_PTR_SET(rec->face, SectorCollFace, face);
        F5_PTR_SET(rec->cell, SectorCollCell, cell);
        rec->norm.x = norm->x;
        rec->norm.y = norm->y;
        rec->norm.z = norm->z;
        rec->hit_pos.x = g_poly_coll_hit_pos.x;
        rec->hit_pos.y = g_poly_coll_hit_pos.y;
        rec->hit_pos.z = g_poly_coll_hit_pos.z;
    }
}

static inline void push_obj_hit(s32 flags, f32 dist, s32 entry) {

    s32 idx = g_sector_coll_hit_counts.s_arr[g_sector_coll_stack_depth];
    if (idx != 128) {
        SectorCollHitRec *rec;
        g_sector_coll_hit_counts.s_arr[g_sector_coll_stack_depth] = idx + 1;
        rec = &((SectorCollHitRec (*)[128])g_sector_coll_hits)[g_sector_coll_stack_depth][idx];
        rec->extra_flags = 0;
        rec->consumed = 0;
        rec->flags = flags;
        rec->dist = dist;
        F5_PTR_SET(rec->face, SectorCollFace, NULL);
        rec->obj_entry = entry;
    }
}

void sector_coll_test_cell_faces_and_portals(SectorCollCell *cell, Vec3f *origin, Vec3f *dir, f32 max_t, f32 radius, s32 coll_flags) {

    Vec3f norm;
    Vec3f end_pos;
    f32 hit_t;
    f32 portal_t;
    SectorCollFace *face;
    s32 i;

    end_pos.x = origin->x + dir->x * max_t;
    end_pos.y = origin->y + dir->y * max_t;
    end_pos.z = origin->z + dir->z * max_t;

    if ((cell->flags & SECTOR_CELL_FLAG_HAS_AABB) &&
        (f32)cell->max_z * FX_INV_256 < end_pos.z - radius &&
        (f32)cell->max_y * FX_INV_256 < end_pos.y - radius &&
        (f32)cell->max_x * FX_INV_256 < end_pos.x - radius &&
        end_pos.x + radius < (f32)cell->min_x * FX_INV_256 &&
        end_pos.y + radius < (f32)cell->min_y * FX_INV_256 &&
        end_pos.z + radius < (f32)cell->min_z * FX_INV_256) {
        return;
    }

    g_poly_coll_vert_scale = FX_INV_256;
    face = &F5_PTR_GET(F5_PTR(SectorCollWorld, g_world_sector)->faces, SectorCollFace)[cell->face_idx];
    g_poly_coll_verts = F5_PTR(SectorCollWorld, g_world_sector)->verts;

    for (i = 0; i < cell->face_count; i++, face++) {
        u32 fflags = face->flags;
        if ((fflags & SECTOR_FACE_FLAG_SOLID) && !(coll_flags & SECTOR_QFLAG_SKIP_FACES) && (!(coll_flags & SECTOR_QFLAG_FILTER_ONE_SIDED) || !((fflags ^ 1) & 1))) {
            Vec3s *n;
            g_poly_coll_indices = world_face_get_vert_indices(face);
            n = &F5_PTR_GET(F5_PTR(SectorCollWorld, g_world_sector)->normals, Vec3s)[face->norm_idx & MASK_14BIT];
            g_poly_coll_normal.x = (f32)n->x * 0.000061035156f;
            g_poly_coll_normal.y = (f32)n->y * 0.000061035156f;
            g_poly_coll_normal.z = (f32)n->z * 0.000061035156f;

            if ((coll_flags & SECTOR_QFLAG_FLOORS_ONLY) && g_poly_coll_normal.z < 0.7f) {
                continue;
            }
            if ((coll_flags & SECTOR_QFLAG_WALLS_ONLY) && g_poly_coll_normal.z >= 0.7f) {
                continue;
            }
            {
                s32 hit_type = poly_coll_sweep_sphere_vs_poly(origin, dir, max_t, radius, &hit_t, &norm, coll_flags);
                if (hit_type != 0 &&
                    ((coll_flags & SECTOR_QFLAG_ALLOW_BACKFACE) || (dir->x * norm.x + dir->y * norm.y + dir->z * norm.z < 0.0f))) {
                    push_face_hit(hit_type | SECTOR_HIT_FLAG_GEOM, hit_t, face, cell, &norm);
                }
            }
        }
    }

    if (cell->obj_idx != INVALID_IDX_U16) {
        s32 *p = &F5_PTR_GET(F5_PTR(SectorCollWorld, g_world_sector)->obj_list, s32)[cell->obj_idx];
        s32 entry;
        do {
            entry = *p++;
            if (!(entry & SECTOR_PORTAL_SKIP_FLAG)) {
                if (poly_coll_sweep_portal_poly(origin, dir, max_t, radius, entry, &hit_t, coll_flags) != 0) {
                    s32 mask5 = coll_flags & 5;
                    if (mask5 != 5) {
                        if (!has_obj_entry(entry)) {
                            push_obj_hit(SECTOR_HIT_FLAG_CELL_LINK, hit_t, entry);
                        }
                    }
                    if (!(coll_flags & SECTOR_QFLAG_SKIP_PORTAL_WALK) && poly_coll_sweep_portal_poly(origin, dir, max_t, 0.0f, entry, &portal_t, coll_flags) != 0) {
                        if (mask5 == 5) {
                            if (!has_obj_entry(entry)) {
                                push_obj_hit(SECTOR_HIT_FLAG_CELL_LINK, hit_t, entry);
                            }
                        }
                        push_obj_hit(SECTOR_HIT_FLAG_PORTAL, portal_t, entry);
                    }
                }
            }
        } while (entry >= 0);
    }
}

void *sector_coll_pop_nearest_hit(void) {

    f32 cur_dist;
    f32 best_dist;
    SectorCollHitRec *rec;
    SectorCollHitRec *best_rec;
    s32 hit_count;
    u32 idx;

    idx = 0;
    rec = ((SectorCollHitRec (*)[128])g_sector_coll_hits)[g_sector_coll_stack_depth];
    hit_count = (&g_sector_coll_hit_counts.scalar)[g_sector_coll_stack_depth];
    best_dist = 1e30f;
    best_rec = NULL;
    if (hit_count != 0) {
        do {
            if (rec->consumed == 0) {
                cur_dist = rec->dist;
                if (cur_dist < best_dist) {
                    best_rec = rec;
                    best_dist = cur_dist;
                } else if ((cur_dist == best_dist) && (best_rec->flags & SECTOR_HIT_FLAG_EDGE_VERT) && (rec->flags & SECTOR_HIT_FLAG_FACE)) {
                    best_rec = rec;
                }
            }
            idx += 1;
            rec += 1;
        } while (idx < (u32)hit_count);
    }
    if (best_rec != NULL) {
        best_rec->consumed = 1;
    } else {
        (&g_sector_coll_hit_counts.scalar)[g_sector_coll_stack_depth] = 0;
        (&g_sector_coll_visited_counts.scalar)[g_sector_coll_stack_depth] = 0;
    }
    return best_rec;
}

static inline f32 raycast_cells(MoveCollCell *cell, Vec3f *origin, Vec3f *dir, f32 dist, f32 radius, s32 flags) {

    u32 i;
    MoveCollHit *item;

    g_sector_coll_stack_depth++;
    sector_coll_stack_reset_frame();
    dist = sector_coll_visit_cell(cell, origin, dir, dist, radius, flags);
    item = ((MoveCollHit (*)[0x80])g_sector_coll_hits)[g_sector_coll_stack_depth];
    for (i = 0; i < g_sector_coll_hit_counts.u_arr[g_sector_coll_stack_depth]; i++, item++) {
        if (item->type == SECTOR_HIT_FLAG_CELL_LINK) {
            if ((flags & SECTOR_QFLAG_ALLOW_BACKFACE) || (item->dist <= dist)) {
                dist = sector_coll_visit_cell(&F5_PTR_GET(F5_PTR(MoveCollWorld, g_world_sector)->cells, MoveCollCell)[(item->cellInfo & SECTOR_PORTAL_CELL_IDX_MASK) >> 16], origin, dir, dist, radius, flags);
            }
            item->used = 1;
        }
    }
    return dist;
}

MoveCollCell *sector_coll_move_sphere(MoveCollCell *terrain, Vec3f *origin_2, Vec3f *vec, f32 radius_2) {

    Vec3f dir;
    f32 dist;
    MoveCollCell *cell;
    MoveCollHit *hit;

    g_sector_move_collided = 0;
    if (terrain->flags & SECTOR_CELL_FLAG_HAS_AABB) {
        f32 r = radius_2 + 0.001f;
        if ((f32)terrain->minZ * FX_INV_256 < vec->z - r &&
            (f32)terrain->minY * FX_INV_256 < vec->y - r &&
            (f32)terrain->minX * FX_INV_256 < vec->x - r &&
            vec->x + r < (f32)terrain->maxX * FX_INV_256 &&
            vec->y + r < (f32)terrain->maxY * FX_INV_256 &&
            vec->z + r < (f32)terrain->maxZ * FX_INV_256) {
            return terrain;
        }
    }

    dir.x = vec->x - origin_2->x;
    dir.y = vec->y - origin_2->y;
    dir.z = vec->z - origin_2->z;
    dist = vec3_normalize(&dir);
    cell = terrain;

    raycast_cells(cell, origin_2, &dir, dist, radius_2, 1);

    while ((hit = sector_coll_pop_nearest_hit()) != NULL) {
        if (hit->type & SECTOR_HIT_FLAG_PORTAL) {
            cell = &F5_PTR_GET(F5_PTR(MoveCollWorld, g_world_sector)->cells, MoveCollCell)[(hit->cellInfo & SECTOR_PORTAL_CELL_IDX_MASK) >> 16];
        } else {
            vec->x = origin_2->x + dir.x * hit->dist;
            vec->y = origin_2->y + dir.y * hit->dist;
            vec->z = origin_2->z + dir.z * hit->dist;
            g_sector_move_collided = 1;
            break;
        }
    }

    g_sector_coll_stack_depth--;
    return cell;
}

static inline s32 vis_check_sector(u16 a, s32 b, u8 *mask) {
    s32 res = 0;
    if (a == (u16)b || ((mask[(u16)b >> 3] >> (b & 7)) & 1)) {
        res = 1;
    }
    return res;
}

static inline void vec3_sub(Vec3f *a, Vec3f *b) {
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

static inline f32 vec3_len(Vec3f *v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void vec3_scale(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void vec3_add(Vec3f *a, Vec3f *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

void coll_compute_sphere_stop_pos(Vec3f *start_pos, Vec3f *end_pos, f32 radius, f32 hit_dist, StopPosHit *hit) {
    Vec3f diff;
    f32 dist;
    f32 t;

    diff = *end_pos;
    vec3_sub(&diff, start_pos);
    dist = vec3_len(&diff);
    t = (dist - (radius - hit_dist)) / dist;
    if (t >= 1.0) {
        hit->t = 1.0f;
        hit->pos = *end_pos;
    } else if (t <= 0.0) {
        hit->t = 0.0f;
        hit->pos = *start_pos;
    } else {
        vec3_scale(&diff, t);
        hit->pos = *start_pos;
        vec3_add(&hit->pos, &diff);
        hit->t = t;
    }
}

static inline s32 vec3_is_zero(Vec3f *v) {
    return v->x == 0.0f && v->y == 0.0f && v->z == 0.0f;
}

static inline void vec3_negate(Vec3f *v) {
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static inline void vec3_add_u4(Vec3f *dst, Vec3f *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static inline void vec3_add_scaled(Vec3f *dst, Vec3f *src, f32 s) {
    dst->x += s * src->x;
    dst->y += s * src->y;
    dst->z += s * src->z;
}

static inline f32 vec3_len_sq(Vec3f *v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

s32 coll_sweep_sphere_vs_sphere(Vec3f *start_pos, Vec3f *sweep_dir, f32 src_radius, Vec3f *target_pos, f32 target_radius, SphereSweepHit *out_hit) {
    Vec3f dir;
    Vec3f diff;
    Vec3f closest;
    Vec3f delta;
    f32 rSum;
    f32 rSumSq;
    f32 rayLen;
    f32 distSq;

    rSum = src_radius + target_radius;
    dir = *sweep_dir;
    rayLen = vec3_normalize(sweep_dir);
    rSumSq = rSum * rSum;

    diff = *target_pos;
    diff.x -= start_pos->x;
    diff.y -= start_pos->y;
    diff.z -= start_pos->z;

    if (rayLen == 0.0f) {
        distSq = vec3_len_sq(&diff);
        if (distSq < rSumSq) {
            if (out_hit != NULL) {
                out_hit->dist = 0.0f;
                if (!vec3_is_zero(&diff)) {
                    out_hit->norm = diff;
                    vec3_normalize(&diff);
                    out_hit->pos = out_hit->norm;
                    vec3_negate(&out_hit->pos);
                    vec3_add_u4(&out_hit->pos, start_pos);
                } else {
                    out_hit->norm.x = 0.0f;
                    out_hit->norm.y = 0.0f;
                    out_hit->norm.z = 1.0f;
                    out_hit->pos = *target_pos;
                }
                out_hit->t = 0.0f;
                out_hit->target_rad_sqrt = sqrtf(target_radius);
            }
            return 1;
        }
        return 0;
    } else {
        f32 proj = three_component_dot_product(sweep_dir, &diff);
        if (!(proj < 0.0f) && !(rayLen + rSum < proj)) {
            closest = *start_pos;
            vec3_add_scaled(&closest, &dir, proj);

            delta = *target_pos;
            delta.x -= closest.x;
            delta.y -= closest.y;
            delta.z -= closest.z;
            distSq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            if (distSq < rSumSq) {
                f32 hitDist = proj - sqrtf(rSumSq - distSq);
                if (hitDist < 0.0f) {
                    if (out_hit != NULL) {
                        out_hit->dist = 0.0f;
                        if (!vec3_is_zero(&diff)) {
                            out_hit->norm = diff;
                        } else {
                            out_hit->norm = *sweep_dir;
                        }
                        vec3_normalize(&out_hit->norm);
                        vec3_negate(&out_hit->norm);
                        out_hit->t = 0.0f;
                        out_hit->pos = *start_pos;
                        out_hit->target_rad_sqrt = sqrtf(target_radius);
                    }
                    return 1;
                }
                if (!(rayLen < hitDist)) {
                    if (out_hit != NULL) {
                        out_hit->dist = hitDist;
                        out_hit->norm = diff;
                        vec3_normalize(&out_hit->norm);
                        vec3_negate(&out_hit->norm);
                        out_hit->t = hitDist / rayLen;
                        out_hit->pos = closest;
                        out_hit->target_rad_sqrt = sqrtf(target_radius);
                    }
                    return 1;
                }
            }
        }
        return 0;
    }
}

static inline PlayerCraftCollSlot *get_player(PlayerCraftCollMgr *ctx, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(ctx->slots[idx], PlayerCraftCollSlot);
}

static inline s32 vec3_near_zero(Vec3f *v) {
    f32 eps = 0.00001f;
    if (fabsf(v->x) < eps && fabsf(v->y) < eps && fabsf(v->z) < eps) {
        return 1;
    }
    return 0;
}

static inline s32 area_visible(u16 area1, u8 *vis, u16 area2) {
    if (area2 == INVALID_IDX_U16) {
        return 1;
    }
    return area1 == area2 || ((vis[area2 >> 3] >> (area2 & 7)) & 1);
}

static inline void vec3_copy(Vec3f *dst, Vec3f *src) {
    *dst = *src;
}

static inline void add_push_slot(CraftCollState *craft, s32 active, Vec3f *v, f32 timer, s32 priority) {
    u32 j;
    for (j = 0; j < 5U; j++) {
        if (craft->slots[j].timer <= 0.0f && craft->slots[j].active == 0) {
            craft->slots[j].active = active;
            __builtin_memcpy(&craft->slots[j].vec, v, sizeof(Vec3f));
            craft->slots[j].timer = timer;
            craft->slots[j].priority = priority;
            break;
        }
    }
}

static inline f32 vec3_dot(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void vec3_add_inplace(Vec3f *a, Vec3f *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void vec3_sub_inplace(Vec3f *a, Vec3f *b) {
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

static inline void vec3_scale_inplace(Vec3f *a, f32 s) {
    a->x *= s;
    a->y *= s;
    a->z *= s;
}

static inline void vec3_negate_inplace(Vec3f *a) {
    a->x = -a->x;
    a->y = -a->y;
    a->z = -a->z;
}

static const EntityTypeFilter s_list = { { 1, 4, 0xFFFF } };

s32 coll_check_craft_vs_moving_actors(CraftCollState *craft, f32 radius, f32 dt) {

    EntityTypeFilter list;
    Vec3f end_pos;
    Vec3f start_pos;
    Vec3f disp;
    CraftCollHitInfo hit;
    Vec3f center;
    Vec3f to_arg0;
    s32 iter;
    f32 min_x, max_x, min_y, max_y, min_z, max_z;
    u8 *vis_ptr;
    u16 area;
    s32 hit_any;
    s32 i;
    void *p;
    vis_ptr = NULL;
    p = F5_PTR_GET(craft->model_node, ActorModelNode);
    area = ((ActorModelNode *)p)->area;
    list = s_list;
    min_x = craft->pos.x - radius;
    max_x = craft->pos.x + radius;
    min_y = craft->pos.y - radius;
    max_y = craft->pos.y + radius;
    min_z = craft->pos.z - radius;
    max_z = craft->pos.z + radius;
    hit_any = 0;
    {
        s32 vis_en = g_is_indoor_sector_level;
        f32 dead_f = radius + radius;
        s32 dead_i1 = (s32)craft + 1;
        s32 dead_i2 = (s32)craft + 2;
        if (vis_en != 0 && area != INVALID_IDX_U16) {
            if (((u32)area << 1) & 1U) {
                craft->pos.y = min_z;
                craft->pos.z = dead_f;
                craft->actor_id = dead_i1;
                craft->slots[0].active = dead_i2;
            }
            vis_ptr = world_pvs_prefetch_sector(area);
        }
    }

    for (i = 0; list.vals[i] != INVALID_IDX_U16; i++) {
        s32 id = actor_list_iter_begin(((s32 *)g_entity_type_lists)[list.vals[i]], &iter);
        while (id != INVALID_IDX_U16) {
            MovingActorEntry *obj = actor_get_entry(id);
            if (obj != NULL && (craft->actor_id == INVALID_IDX_U16 || craft->actor_id != obj->id14)) {
                ActorModelNode *objc = F5_PTR_GET(obj->model_node, ActorModelNode);
                if (objc != NULL && !(objc->flags8 & ACTOR_MODEL_FLAG_NO_COLL)) {
                    if (F5_PTR_GET(obj->coll_flags, ActorCollFlags) != NULL) {
                        F5_PTR_GET(obj->coll_flags, ActorCollFlags)->flags8 &= ~ACTOR_COLL_FLAG_HIT_THIS_STEP;
                    }
                    if (!vec3_is_zero(&F5_PTR_GET(obj->kinematics, ActorKinematics)->vel)) {
                        objc = F5_PTR_GET(obj->model_node, ActorModelNode);
                        {
                            s32 dst_id;
                            if (g_is_indoor_sector_level == 0 || area == INVALID_IDX_U16 ||
                                (u16)(dst_id = objc->area) == INVALID_IDX_U16 ||
                                vis_check_sector(area, dst_id, vis_ptr)) {
                            CraftCollSphere *sph = hob_inst_get_bounds(objc);
                            f32 rad_sq;
                            center = sph->pos;
                            rad_sq = sph->rad_sq;
                            to_arg0 = craft->pos;
                            vec3_sub_inplace(&to_arg0, &center);
                            disp = F5_PTR_GET(obj->kinematics, ActorKinematics)->vel;
                            vec3_scale_inplace(&disp, dt);
                            end_pos = center;
                            vec3_add_inplace(&end_pos, &disp);
                            start_pos = center;

                            if (!(vec3_dot(&disp, &to_arg0) < 0.0f)) {
                                f32 r = sqrtf(rad_sq);
                                f32 lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;

                                if (start_pos.x < end_pos.x) {
                                    lo_x = start_pos.x;
                                    hi_x = end_pos.x;
                                } else {
                                    lo_x = end_pos.x;
                                    hi_x = start_pos.x;
                                }
                                if (start_pos.y < end_pos.y) {
                                    lo_y = start_pos.y;
                                    hi_y = end_pos.y;
                                } else {
                                    lo_y = end_pos.y;
                                    hi_y = start_pos.y;
                                }
                                if (start_pos.z < end_pos.z) {
                                    lo_z = start_pos.z;
                                    hi_z = end_pos.z;
                                } else {
                                    lo_z = end_pos.z;
                                    hi_z = start_pos.z;
                                }

                                lo_x -= r;
                                hi_x += r;
                                lo_y -= r;
                                hi_y += r;
                                lo_z -= r;
                                hi_z += r;

                                if (!(hi_x < min_x) && !(max_x < lo_x) && !(hi_y < min_y) && !(max_y < lo_y) && !(hi_z < min_z) && !(max_z < lo_z)) {
                                    if (F5_PTR_GET(F5_PTR_GET(obj->model_node, ActorModelNode)->model_data, ActorModelData)->has_coll_boxes != 0 && !vec3_near_zero(&disp)) {
                                        if (coll_sphere_sweep_model_boxes(F5_PTR_GET(craft->model_node, ActorModelNode), &start_pos, &disp, r, &hit, 1.0f) != 0) {
                                            CraftCollDamageMsg msg;
                                            Vec3f norm_disp;
                                            f32 d;
                                            f32 proj;

                                            hit.obj_id = obj->id14;
                                            msg.attacker_id = 0xFFFF;
                                            msg.sender = craft->actor_id;
                                            msg.type = 0xE;
                                            norm_disp = disp;
                                            vec3_normalize(&norm_disp);
                                            d = vec3_dot(&hit.normal, &norm_disp);
                                            if (d < -0.85f) {
                                                d = -d;
                                            } else {
                                                d = 0.0f;
                                            }
                                            msg.dmg = (u32)d;
                                            F5_PTR_SET(msg.hit, CraftCollHitInfo, &hit);
                                            msg.knockback = F5_PTR_GET(obj->kinematics, ActorKinematics)->vel;
                                            vec3_negate_inplace(&msg.knockback);
                                            if (vec3_dot(&craft->vel24, &to_arg0) < 0.0f) {
                                                vec3_add_inplace(&msg.knockback, &craft->vel24);
                                            }
                                            vec3_scale_inplace(&msg.knockback, 20.0f);
                                            msg.sfx = -2;
                                            actor_send_msg(hit.obj_id, ACTOR_MSG_DAMAGE, &msg);
                                            if (msg.sfx >= 0) {
                                                sound_play_3d_weapon_sfx(&hit.pos, msg.sfx);
                                            }
                                            vec3_normalize(&to_arg0);
                                            proj = vec3_dot(&disp, &to_arg0);
                                            if (F5_PTR_GET(obj->coll_flags, ActorCollFlags) != NULL && proj > 0.0f && vec3_dot(&craft->vel24, &to_arg0) < 0.0f) {
                                                vec3_scale_inplace(&to_arg0, proj);
                                                add_push_slot(craft, 1, &to_arg0, 0.1f, 1);
                                            }
                                            {
                                                PlayerCraftCollMgr *g = &g_player_craft_mgr;
                                                {
                                                    s32 da = hit.obj_id ^ craft->actor_id;
                                                    s32 db = da ^ hit_any;
                                                    da ^= db;
                                                }
                                                if (get_player(g, 0)->flags120 & 4) {
                                                    s32 dmg = msg.dmg;
                                                    if (dmg < 10) {
                                                        dmg = 10;
                                                    }
                                                    msg.dmg = dmg;
                                                } else {
                                                    msg.dmg = 0;
                                                }
                                            }
                                            msg.sfx = -2;
                                            msg.sender = hit.obj_id;
                                            actor_send_msg(craft->actor_id, ACTOR_MSG_DAMAGE, &msg);
                                            if (msg.sfx >= 0) {
                                                sound_play_3d_weapon_sfx(&hit.pos, msg.sfx);
                                            }
                                            hit_any = 1;
                                            if (F5_PTR_GET(obj->coll_flags, ActorCollFlags) != NULL) {
                                                F5_PTR_GET(obj->coll_flags, ActorCollFlags)->flags8 |= ACTOR_COLL_FLAG_HIT_THIS_STEP;
                                            }
                                        }
                                    } else {
                                        if (coll_sweep_sphere_vs_sphere(&start_pos, &disp, r, craft, radius, &hit) != 0) {
                                            CraftCollDamageMsg msg;
                                            Vec3f norm_disp;
                                            f32 d;
                                            f32 proj;

                                            hit.obj_id = obj->id14;
                                            msg.attacker_id = 0xFFFF;
                                            msg.sender = craft->actor_id;
                                            msg.type = 0xE;
                                            norm_disp = disp;
                                            vec3_normalize(&norm_disp);
                                            d = vec3_dot(&hit.normal, &norm_disp);
                                            if (d < -0.85f) {
                                                d = -d;
                                            } else {
                                                d = 0.0f;
                                            }
                                            F5_PTR_SET(msg.hit, CraftCollHitInfo, &hit);
                                            msg.knockback = F5_PTR_GET(obj->kinematics, ActorKinematics)->vel;
                                            vec3_negate_inplace(&msg.knockback);
                                            if (vec3_dot(&craft->vel24, &to_arg0) < 0.0f) {
                                                vec3_add_inplace(&msg.knockback, &craft->vel24);
                                            }
                                            vec3_scale_inplace(&msg.knockback, 20.0f);
                                            msg.sfx = -2;
                                            actor_send_msg(hit.obj_id, ACTOR_MSG_DAMAGE, &msg);
                                            if (msg.sfx >= 0) {
                                                sound_play_3d_weapon_sfx(&hit.pos, msg.sfx);
                                            }
                                            vec3_normalize(&to_arg0);
                                            proj = vec3_dot(&disp, &to_arg0);
                                            if (F5_PTR_GET(obj->coll_flags, ActorCollFlags) != NULL && proj > 0.0f && vec3_dot(&craft->vel24, &to_arg0) < 0.0f) {
                                                vec3_scale_inplace(&to_arg0, proj);
                                                add_push_slot(craft, 1, &to_arg0, 0.1f, 1);
                                            }
                                            {
                                                PlayerCraftCollMgr *g = &g_player_craft_mgr;
                                                {
                                                    s32 da = hit.obj_id ^ craft->actor_id;
                                                    s32 db = da ^ hit_any;
                                                    da ^= db;
                                                }
                                                if (get_player(g, 0)->flags120 & 4) {
                                                    s32 dmg = msg.dmg;
                                                    if (dmg < 10) {
                                                        dmg = 10;
                                                    }
                                                    msg.dmg = dmg;
                                                } else {
                                                    msg.dmg = 0;
                                                }
                                            }
                                            msg.sfx = -2;
                                            msg.sender = hit.obj_id;
                                            actor_send_msg(craft->actor_id, ACTOR_MSG_DAMAGE, &msg);
                                            if (msg.sfx >= 0) {
                                                sound_play_3d_weapon_sfx(&hit.pos, msg.sfx);
                                            }
                                            hit_any = 1;
                                            p = F5_PTR_GET(obj->coll_flags, ActorCollFlags);
                                            if (p != NULL) {
                                                ((ActorCollFlags *)p)->flags8 |= ACTOR_COLL_FLAG_HIT_THIS_STEP;
                                            }
                                        }
                                    }
                                }
                            }
                            }
                        }
                    }
                }
            }
            id = actor_list_iter_next(&iter);
        }
    }

    {
        s32 da = (s32)((s32 *)g_entity_type_lists) ^ hit_any;
        s32 db = da ^ (s32)craft;
        da ^= db;
    }
    if (((u32)hit_any << 1) & 1U) {
        dt = -dt;
        craft->pos.x = dt;
    }
    return hit_any;
}

static inline s32 is_zero_vec(SweepVec3 *v) {
    f32 eps = 0.00001f;
    if (fabsf(v->x) < eps && fabsf(v->y) < eps && fabsf(v->z) < eps) {
        return 1;
    }
    return 0;
}

s32 coll_sweep_sphere_vs_actors(u16 sector_id, s32 ignore_actor_id, SweepVec3 *start_pos, SweepVec3 *sweep_delta, f32 radius, ActorSweepHit *hit) {

    ActorSweepHit best_hit;
    ActorSweepHit cur_hit;
    SweepVec3 end_pos;
    SweepVec3 sphere_pos;
    SweepVec3 delta;
    s32 iter;
    f32 r_sq;
    f32 min_x, max_x, min_y, max_y, min_z, max_z;
    f32 best_t;
    s32 list_id;
    s32 found;
    u8 *vis;
    s32 cur_id;
    s32 dst_id;

    if (sweep_delta->x * sweep_delta->x + sweep_delta->y * sweep_delta->y + sweep_delta->z * sweep_delta->z < 0.0001f) {
        return 0;
    }

    end_pos = *start_pos;
    end_pos.x += sweep_delta->x;
    end_pos.y += sweep_delta->y;
    end_pos.z += sweep_delta->z;

    found = 0;
    list_id = g_entity_list_shields;
    r_sq = radius * radius;

    if (start_pos->x < end_pos.x) {
        min_x = start_pos->x;
        max_x = end_pos.x;
    } else {
        min_x = end_pos.x;
        max_x = start_pos->x;
    }
    if (start_pos->y < end_pos.y) {
        min_y = start_pos->y;
        max_y = end_pos.y;
    } else {
        min_y = end_pos.y;
        max_y = start_pos->y;
    }
    if (start_pos->z < end_pos.z) {
        min_z = start_pos->z;
        max_z = end_pos.z;
    } else {
        min_z = end_pos.z;
        max_z = start_pos->z;
    }

    min_x -= radius;
    max_x += radius;
    min_y -= radius;
    max_y += radius;
    min_z -= radius;
    max_z += radius;

    vis = NULL;
    if (g_is_indoor_sector_level != 0 && sector_id != INVALID_IDX_U16) {
        vis = world_pvs_prefetch_sector(sector_id);
    }

    best_t = 2.0f;
    cur_hit.dist = 9999999.0f;

    cur_id = actor_list_iter_begin(list_id, &iter);
    while (cur_id != INVALID_IDX_U16) {
        ActorSweepEntry *obj = actor_get_entry(cur_id);
        if (obj != NULL && (ignore_actor_id == INVALID_IDX_U16 || ignore_actor_id != obj->obj_id)) {
            ActorSweepNode *node = F5_PTR_GET(obj->node, ActorSweepNode);
            if (node != NULL && !(node->flags & ACTOR_MODEL_FLAG_NO_COLL)) {
                if (g_is_indoor_sector_level == 0 || sector_id == INVALID_IDX_U16 ||
                    (u16)(dst_id = node->vis_id) == INVALID_IDX_U16 ||
                    vis_check_sector(sector_id, dst_id, vis)) {
                    ActorSweepSphere *sp = hob_inst_get_bounds(node);
                    f32 r2;
                    sphere_pos = sp->pos;
                    r2 = sp->r2;
                    delta = sphere_pos;
                    delta.x -= start_pos->x;
                    delta.y -= start_pos->y;
                    delta.z -= start_pos->z;

                    if ((node->flags & ACTOR_MODEL_FLAG_FORCE_SWEEP) ||
                        !(((sphere_pos.x - start_pos->x) * (sphere_pos.x - start_pos->x) +
                           (sphere_pos.y - start_pos->y) * (sphere_pos.y - start_pos->y) +
                           (sphere_pos.z - start_pos->z) * (sphere_pos.z - start_pos->z)) > r2 + r_sq) ||
                        !((sweep_delta->x * delta.x + sweep_delta->y * delta.y + sweep_delta->z * delta.z) < 0.0f)) {
                        f32 rad = sqrtf(r2);
                        f32 sx0 = sphere_pos.x - rad;
                        f32 sx1 = sphere_pos.x + rad;
                        f32 sy0 = sphere_pos.y - rad;
                        f32 sy1 = sphere_pos.y + rad;
                        f32 sz0 = sphere_pos.z - rad;
                        f32 sz1 = sphere_pos.z + rad;
                        if (!(max_x < sx0) && !(sx1 < min_x) &&
                            !(max_z < sz0) && !(sz1 < min_z) &&
                            !(max_y < sy0) && !(sy1 < min_y)) {
                            if (F5_PTR_GET(F5_PTR_GET(obj->node, ActorSweepNode)->model, ActorSweepModelData)->has_mesh != 0 && !is_zero_vec(sweep_delta)) {
                                if (coll_sphere_sweep_model_boxes(F5_PTR_GET(obj->node, ActorSweepNode), start_pos, sweep_delta, radius, &cur_hit, 1.0f) != 0) {
                                    if (cur_hit.t < best_t) {
                                        best_t = cur_hit.t;
                                        cur_hit.type = 4;
                                        cur_hit.rad = rad;
                                        cur_hit.obj_id = obj->obj_id;
                                        best_hit = cur_hit;
                                        found = 1;
                                    }
                                }
                            } else {
                                if (coll_sweep_sphere_vs_sphere(start_pos, sweep_delta, radius, &sphere_pos, rad, &cur_hit) != 0) {
                                    coll_compute_sphere_stop_pos(start_pos, &end_pos, radius, cur_hit.dist, &cur_hit);
                                    if (cur_hit.t < best_t) {
                                        best_t = cur_hit.t;
                                        cur_hit.type = 4;
                                        cur_hit.obj_id = obj->obj_id;
                                        best_hit = cur_hit;
                                        found = 1;
                                        cur_hit.rad = rad;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        cur_id = actor_list_iter_next(&iter);
    }

    if (hit != NULL && found != 0) {
        *hit = best_hit;
    }
    return found;
}

static inline s32 vec3_is_zero_u7(Vec3f *v) {
    if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f) {
        return 1;
    }
    return 0;
}

static inline s32 vis_check(u16 a, s32 b, u8 *mask) {
    s32 res = 0;
    if (a == (u16)b || ((mask[(u16)b >> 3] >> (b & 7)) & 1)) {
        res = 1;
    }
    return res;
}

s32 coll_check_indoor_actor_overlap(u16 idx_2, s32 actor_id, Vec3f *vec, f32 val) {

    OverlapTypeFilter list;
    OverlapHitInfo hit;
    Vec3f zero_vec;
    Vec3f center;
    Vec3f diff;
    OverlapDamageMsg msg;
    s32 iter;
    u8 *vis_mask;
    f32 min_x, max_x, min_z, max_z;
    s32 ret;
    s32 i;
    const s32 *arr;

    if (g_is_indoor_sector_level == 0) {
        return 0;
    }

    ret = 0;
    min_x = vec->x;
    max_x = min_x;
    min_x -= val;
    max_x += val;
    min_z = vec->z;
    max_z = min_z;
    min_z -= val;
    max_z += val;
    vis_mask = NULL;
    list = k_indoor_overlap_entity_lists;

    if (idx_2 != INVALID_IDX_U16) {
        vis_mask = world_pvs_prefetch_sector(idx_2);
    }

    zero_vec.x = 0.0f;
    zero_vec.y = 0.0f;
    zero_vec.z = 0.0f;

    for (i = 0; list.vals[i] != INVALID_IDX_U16; i++) {
        s32 list_id;
        u32 handle;
        arr = ((const s32 *)g_entity_type_lists);
        list_id = arr[i];
        handle = actor_list_iter_begin(list_id, &iter);
        arr = (const s32 *)handle;
        while (handle != INVALID_IDX_U16) {
            OverlapActorEntry *obj = actor_get_entry(handle);
            if (obj != NULL && (actor_id == INVALID_IDX_U16 || actor_id != obj->id)) {
                OverlapActorModel *model = F5_PTR_GET(obj->model, OverlapActorModel);
                if (model != NULL && !(model->flags & ACTOR_MODEL_FLAG_NO_COLL)) {
                    if (!vec3_is_zero_u7(&F5_PTR_GET(obj->state, OverlapActorState)->vel)) {
                        s32 sector;
                        if (g_is_indoor_sector_level == 0 || idx_2 == INVALID_IDX_U16 ||
                            (u16)(sector = model->sector_id) == INVALID_IDX_U16 ||
                            vis_check(idx_2, sector, vis_mask)) {
                            OverlapSphere *sp = hob_inst_get_bounds(model);
                            f32 rad;
                            f32 bx0, bx1, bz0, bz1;

                            center = sp->center;
                            rad = sqrtf(sp->rad_sq);
                            diff = center;
                            diff.x -= vec->x;
                            diff.y -= vec->y;
                            diff.z -= vec->z;
                            bx0 = center.x - rad;
                            bx1 = center.x + rad;
                            bz0 = center.z - rad;
                            bz1 = center.z + rad;

                            if (!(max_x < bx0) && !(bx1 < min_x) &&
                                !(max_z < bz0) && !(bz1 < min_z)) {
                                if (coll_sweep_sphere_vs_sphere(vec, &zero_vec, val, &center, rad, &hit) != 0) {
                                    s32 target_id = obj->id;
                                    msg.attacker_id = 0xFFFF;
                                    msg.sender_id = actor_id;
                                    msg.damage_type = 0xE;
                                    msg.damage = 0xA;
                                    F5_PTR_SET(msg.hit, OverlapHitInfo, &hit);
                                    hit.target_id = target_id;
                                    msg.vel = F5_PTR_GET(obj->state, OverlapActorState)->vel;
                                    msg.vel.x *= -20.0f;
                                    msg.vel.y *= -20.0f;
                                    msg.vel.z *= -20.0f;
                                    msg.sfx_id = -2;
                                    actor_send_msg(target_id, ACTOR_MSG_DAMAGE, &msg);
                                    if (msg.sfx_id >= 0) {
                                        sound_play_3d_weapon_sfx(&hit.pos, msg.sfx_id);
                                    }
                                    msg.sfx_id = -2;
                                    msg.sender_id = hit.target_id;
                                    actor_send_msg(actor_id, ACTOR_MSG_DAMAGE, &msg);
                                    if (msg.sfx_id >= 0) {
                                        sound_play_3d_weapon_sfx(&hit.pos, msg.sfx_id);
                                    }
                                    ret = 1;
                                }
                            }
                        }
                    }
                }
            }
            handle = actor_list_iter_next(&iter);
        }
    }

    {
        s32 da = (s32)((const s32 *)g_entity_type_lists) ^ ret;
        s32 db = da ^ (s32)vec;
        da ^= db;
    }
    return ret;
}

static inline void vec3_norm_inline(Vec3f *v) {
    f32 invLen = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= invLen;
    v->y *= invLen;
    v->z *= invLen;
}

static inline void world_to_knar_vec(Vec3f *dst, Vec3f *src) {
    dst->x = src->x;
    dst->y = src->z;
    dst->z = -src->y;
}

static inline void knar_to_world_vec(Vec3f *dst, Vec3f *src) {
    dst->x = src->x;
    dst->y = -src->z;
    dst->z = src->y;
}

static inline void knar_to_world_pos(Vec3f *dst, Vec3f *src) {

    SweepWorldHdr *hdr = F5_PTR_GET(F5_PTR(SweepWorldData, g_world_sector)->hdr, SweepWorldHdr);
    dst->x = src->x * 10.0f - hdr->offX * 10.0f;
    dst->y = -src->z * 10.0f + hdr->offZ * 10.0f;
    dst->z = src->y * 10.0f - hdr->offY * 10.0f;
}

static inline f32 raycast_cells_u8(SweepWorldCell *cell, Vec3f *origin, Vec3f *dir, f32 dist, f32 radius, s32 flags) {

    u32 i = 0;
    SweepSectorHit *item;

    g_sector_coll_stack_depth++;
    sector_coll_stack_reset_frame();
    dist = sector_coll_visit_cell(cell, origin, dir, dist, radius, flags);
    item = ((SweepSectorHit (*)[0x80])g_sector_coll_hits)[g_sector_coll_stack_depth];
    while (i < g_sector_coll_hit_counts.u_arr[g_sector_coll_stack_depth]) {
            if (item->type == SECTOR_HIT_FLAG_CELL_LINK) {
                if ((flags & SECTOR_QFLAG_ALLOW_BACKFACE) || (item->dist <= dist)) {
                    dist = sector_coll_visit_cell(&F5_PTR_GET(F5_PTR(SweepWorldData, g_world_sector)->cells, SweepWorldCell)[(item->cellInfo & SECTOR_PORTAL_CELL_IDX_MASK) >> 16], origin, dir, dist, radius, flags);
                }
                item->used = 1;
            }
            i++;
            item++;
    }
    return dist;
}

s32 sector_coll_sphere_sweep(u16 sector_id, Vec3f *start_pos, Vec3f *delta, f32 radius, SectorSweepOutHit *out_hit, u16 coll_mask) {

    Vec3Pad normDir;
    Vec3Pad p0;
    Vec3Pad dir;
    SweepWorldCell *cell;
    SweepWorldHdr *hdr;
    f32 len;
    f32 rad;
    s32 flags;
    s32 hitFound;
    u16 curCell;
    SweepSectorHit *hit;

    if (sector_id >= F5_PTR_GET(F5_PTR(SweepWorldData, g_world_sector)->hdr, SweepWorldHdr)->numCells) {
        if (out_hit != NULL) {
            out_hit->cellIdx = sector_id;
        }
        return 0;
    }

    cell = &F5_PTR_GET(F5_PTR(SweepWorldData, g_world_sector)->cells, SweepWorldCell)[sector_id];
    normDir.v = *delta;
    vec3_norm_inline(&normDir.v);
    len = sqrtf(delta->x * delta->x + delta->y * delta->y + delta->z * delta->z);

    hdr = F5_PTR_GET(F5_PTR(SweepWorldData, g_world_sector)->hdr, SweepWorldHdr);
    p0.v.x = start_pos->x / 10.0f + hdr->offX;
    p0.v.y = start_pos->z / 10.0f + hdr->offY;
    p0.v.z = -start_pos->y / 10.0f + hdr->offZ;

    rad = radius / 10.0f;
    world_to_knar_vec(&dir.v, &normDir.v);

    if (!(coll_mask & WORLD_COLL_MASK_WALLS)) {
        if (coll_mask & WORLD_COLL_MASK_FLOORS) {
            flags = SECTOR_QFLAG_FLOORS_ONLY | SECTOR_QFLAG_SKIP_PORTAL_WALK;
        } else {
            flags = SECTOR_QFLAG_SKIP_PORTAL_WALK;
        }
    } else {
        flags = SECTOR_QFLAG_WALLS_ONLY | SECTOR_QFLAG_SKIP_PORTAL_WALK;
    }

    raycast_cells_u8(cell, &p0.v, &dir.v, len, rad, flags);

    hitFound = 0;
    curCell = sector_id;
    while ((hit = sector_coll_pop_nearest_hit()) != NULL) {
        if (hit->type & SECTOR_HIT_FLAG_PORTAL) {
            curCell = (u16)((hit->cellInfo & SECTOR_PORTAL_CELL_IDX_MASK) >> 16);
        }
        if ((hit->type & SECTOR_HIT_FLAG_PORTAL_OR_WALL) == 0) {
            if (!(len / 10.0f < hit->dist)) {
                hitFound = 1;
            }
            break;
        }
    }

    if (out_hit != NULL) {
        out_hit->cellIdx = curCell;
        out_hit->obj_id = 0xFFFF;
    }
    g_sector_coll_stack_depth--;
    if (hitFound != 0 && hit != NULL) {
        f32 t;
        f32 clamped;
        knar_to_world_vec(&out_hit->norm, &hit->norm);
        out_hit->dist = hit->dist * 10.0f;
        if (fabsf(out_hit->dist) < 0.00001f) {
            out_hit->dist = 0.0f;
        }
        t = out_hit->dist / len;
        if (t < 1.0f) {
            clamped = t;
        } else {
            clamped = 1.0f;
        }
        out_hit->t = clamped;
        knar_to_world_pos(&out_hit->pos, &hit->hitPos);
        out_hit->hit_type = 1;
        out_hit->obj_id = 0xFFFF;
        return 1;
    }
    return 0;
}

static inline f32 raycast_cells_u9(SlideWorldCell *cell, Vec3f *origin, Vec3f *dir, f32 dist, f32 radius, s32 flags) {

    u32 i = 0;
    SlideSectorHit *item;

    g_sector_coll_stack_depth++;
    sector_coll_stack_reset_frame();
    dist = sector_coll_visit_cell(cell, origin, dir, dist, radius, flags);
    item = ((SlideSectorHit (*)[0x80])g_sector_coll_hits)[g_sector_coll_stack_depth];
    if (g_sector_coll_hit_counts.u_arr[g_sector_coll_stack_depth] != 0) {
        do {
            if (item->type == SECTOR_HIT_FLAG_CELL_LINK) {
                if ((flags & SECTOR_QFLAG_ALLOW_BACKFACE) || (item->dist <= dist)) {
                    dist = sector_coll_visit_cell(&F5_PTR_GET(F5_PTR(SlideWorldData, g_world_sector)->cells, SlideWorldCell)[(item->cellInfo & SECTOR_PORTAL_CELL_IDX_MASK) >> 16], origin, dir, dist, radius, flags);
                }
                item->used = 1;
            }
            i++;
            item++;
        } while (i < g_sector_coll_hit_counts.u_arr[g_sector_coll_stack_depth]);
    }
    return dist;
}

static inline void knar_to_world_pos_u9(Vec3f *dst, Vec3f *src) {

    SlideWorldHdr *hdr = F5_PTR_GET(F5_PTR(SlideWorldData, g_world_sector)->hdr, SlideWorldHdr);
    dst->x = src->x * 10.0f - hdr->offX * 10.0f;
    dst->y = -src->z * 10.0f + hdr->offZ * 10.0f;
    dst->z = src->y * 10.0f - hdr->offY * 10.0f;
}

s32 sector_coll_slide_move(u16 idx_2, Vec3f *vec, Vec3f *dst_2, u16 *ptr, f32 val, Vec3f *dst_3, s32 flags_2) {

    Vec3f dir;
    Vec3f p0;
    Vec3f p1;
    s32 ret;
    SlideWorldData *world = F5_PTR(SlideWorldData, g_world_sector);
    SlideWorldCell *cell;
    SlideWorldCell *c;
    f32 rad;
    SlideSectorHit *hit;

    if (idx_2 >= F5_PTR_GET(world->hdr, SlideWorldHdr)->numCells) {
        *ptr = idx_2;
        return 0;
    }

    p0.x = vec->x / 10.0f + F5_PTR_GET(world->hdr, SlideWorldHdr)->offX;
    p0.y = vec->z / 10.0f + F5_PTR_GET(world->hdr, SlideWorldHdr)->offY;
    p0.z = -vec->y / 10.0f + F5_PTR_GET(world->hdr, SlideWorldHdr)->offZ;

    p1.x = dst_2->x / 10.0f + F5_PTR_GET(world->hdr, SlideWorldHdr)->offX;
    p1.y = dst_2->z / 10.0f + F5_PTR_GET(world->hdr, SlideWorldHdr)->offY;
    p1.z = -dst_2->y / 10.0f + F5_PTR_GET(world->hdr, SlideWorldHdr)->offZ;

    ret = 0;
    *ptr = idx_2;
    cell = &F5_PTR_GET(world->cells, SlideWorldCell)[idx_2];
    rad = val / 10.0f;

    c = cell;
    if (c->flags & SECTOR_CELL_FLAG_HAS_AABB) {
        if ((f32)c->minZ * FX_INV_256 < p1.z - rad &&
            (f32)c->minY * FX_INV_256 < p1.y - rad &&
            (f32)c->minX * FX_INV_256 < p1.x - rad &&
            p1.x + rad < (f32)c->maxX * FX_INV_256 &&
            p1.y + rad < (f32)c->maxY * FX_INV_256 &&
            p1.z + rad < (f32)c->maxZ * FX_INV_256) {
            return 0;
        }
    }

    dir.x = p1.x - p0.x;
    dir.y = p1.y - p0.y;
    dir.z = p1.z - p0.z;
    raycast_cells_u9(cell, &p0, &dir, vec3_normalize(&dir), rad, flags_2);

    while ((hit = sector_coll_pop_nearest_hit()) != NULL) {
        if (hit->type & SECTOR_HIT_FLAG_PORTAL) {
            *ptr = (u16)((hit->cellInfo & SECTOR_PORTAL_CELL_IDX_MASK) >> 16);
            c = &F5_PTR_GET(F5_PTR(SlideWorldData, g_world_sector)->cells, SlideWorldCell)[(hit->cellInfo & SECTOR_PORTAL_CELL_IDX_MASK) >> 16];
        } else {
            p1.x = p0.x + dir.x * hit->dist;
            p1.y = p0.y + dir.y * hit->dist;
            p1.z = p0.z + dir.z * hit->dist;
            if (dst_3 != NULL) {
                knar_to_world_vec(dst_3, &hit->norm);
            }
            ret = 1;
            break;
        }
    }

    g_sector_coll_stack_depth--;
    knar_to_world_pos_u9(dst_2, &p1);
    return ret;
}

s32 sector_coll_raycast(u16 sector_id, RayVec3 *origin, RayVec3 *delta, SectorRayOutHit *hit, u16 coll_mask) {
    RayVec3 end_pos;
    RayVec3 hit_norm;
    u16 hit_sector_id;
    f32 hit_len;
    RayVec3 *end_ptr;

    end_pos = *origin;
    end_pos.x += delta->x;
    end_ptr = &end_pos;
    end_ptr->y += delta->y;
    end_ptr->z += delta->z;
    if (sector_coll_slide_move(sector_id, origin, &end_pos, &hit_sector_id, 0, &hit_norm, (coll_mask & WORLD_COLL_MASK_FLOORS) ? (SECTOR_QFLAG_FLOORS_ONLY | 1) : 1) == 0) {
        if (hit != NULL) {
            hit->sector_id = hit_sector_id;
        }
        return 0;
    }
    if (hit != NULL) {
        RayVec3 hit_delta;
        hit->pos = end_pos;
        hit->norm = hit_norm;
        hit_delta = end_pos;
        hit_delta.x -= origin->x;
        hit_delta.y -= origin->y;
        hit_delta.z -= origin->z;
        hit_len = sqrtf((hit_delta.x * hit_delta.x) + (hit_delta.y * hit_delta.y) + (hit_delta.z * hit_delta.z));
        hit->dist = hit_len;
        hit->hit_type = 1;
        hit->obj_id = 0xFFFF;
        hit->sector_id = hit_sector_id;
        hit->t = hit_len / sqrtf((delta->x * delta->x) + (delta->y * delta->y) + (delta->z * delta->z));
    }
    return 1;
}

s32 world_coll_sphere_sweep(u16 sector_id, void *ignore_actor_id, void *start_pos, Vec3f *delta, f32 radius, WorldSweepHit *out_hit, u16 coll_mask) {
    WorldSweepHit hit;
    WorldSweepHit best;
    Vec3f dir;
    s32 ret = 0;

    dir = *delta;

    if (coll_mask & WORLD_COLL_MASK_TERRAIN) {
        if (g_is_indoor_sector_level != 0) {
            if (sector_coll_sphere_sweep(sector_id, start_pos, &dir, radius, &hit, coll_mask) != 0) {
                f32 t = hit.t;
                dir.x *= t;
                dir.y *= t;
                dir.z *= t;
                best = hit;
                ret = 1;
                if (hit.t == 0.0f) {
                    goto done;
                }
            }
        } else if (g_has_heightmap_terrain != 0) {
            if (obb_raycast_terrain_grid(start_pos, &dir, radius, &hit, coll_mask) != 0) {
                f32 t = hit.t;
                dir.x *= t;
                dir.y *= t;
                dir.z *= t;
                best = hit;
                ret = 1;
                if (hit.t == 0.0f) {
                    goto done;
                }
            }
        }
    }

    if (coll_mask & WORLD_COLL_MASK_STATIC) {
        if (g_current_level_id == LEVEL_DROID_CONTROL_SHIP) {
            if (coll_sphere_sweep_meshes(start_pos, &dir, radius, &hit, 1.0f) != 0) {
                f32 t = hit.t;
                dir.x *= t;
                dir.y *= t;
                dir.z *= t;
                best = hit;
                ret = 1;
                if (hit.t == 0.0f) {
                    goto done;
                }
            }
        }
        if (g_is_indoor_sector_level != 0 || g_has_heightmap_terrain == 0) {
            if (static_obj_sphere_sweep(start_pos, &dir, radius, &hit, 1.0f) != 0) {
                f32 t = hit.t;
                dir.x *= t;
                dir.y *= t;
                dir.z *= t;
                best = hit;
                ret = 1;
                if (hit.t == 0.0f) {
                    goto done;
                }
            }
        }
    }

    if (coll_mask & WORLD_COLL_MASK_ACTORS) {
        if (coll_sweep_sphere_vs_actors(sector_id, ignore_actor_id, start_pos, &dir, radius, &hit) != 0) {
            best = hit;
            ret = 1;
        }
    }

done:
    if (out_hit != NULL && ret != 0) {
        *out_hit = best;
    }
    return ret;
}

void sector_coll_noop(void) {
}

f32 sector_coll_traverse_cells(s32 start_cell, s32 origin, s32 dir, f32 max_dist, f32 radius, s32 coll_flags) {

    u32 i = 0;
    TraverseHitRec *item;

    g_sector_coll_stack_depth++;
    sector_coll_stack_reset_frame();
    max_dist = sector_coll_visit_cell(start_cell, origin, dir, max_dist, radius, coll_flags);
    item = ((TraverseHitRec (*)[0x80])g_sector_coll_hits)[g_sector_coll_stack_depth];
    if (g_sector_coll_hit_counts.u_arr[g_sector_coll_stack_depth] != 0) {
        do {
            if (item->type == SECTOR_HIT_FLAG_CELL_LINK) {
                if ((coll_flags & SECTOR_QFLAG_ALLOW_BACKFACE) || (item->dist <= max_dist)) {
                    max_dist = sector_coll_visit_cell(F5_PTR(TraverseWorldData, g_world_sector)->cells_base + (((item->cell_info & SECTOR_PORTAL_CELL_IDX_MASK) >> 0x10) * 0x44),
                                         origin, dir, max_dist, radius, coll_flags);
                }
                item->consumed = 1;
            }
            i++;
            item++;
        } while (i < g_sector_coll_hit_counts.u_arr[g_sector_coll_stack_depth]);
    }
    return max_dist;
}

f32 sector_coll_visit_cell(u32 cell, u32 origin, u32 dir, f32 max_t, f32 radius, s32 coll_flags) {
    if (sector_coll_is_cell_visited(cell) == 0) {
        if (sector_coll_mark_cell_visited(cell) != 0) {
            if (coll_flags & SECTOR_QFLAG_ALT_VISIT) {
                sector_coll_test_cell_faces_and_portals(cell, origin, dir, max_t, radius, coll_flags);
                return max_t;
            }
            sector_coll_test_cell_faces_and_portals(cell, origin, dir, max_t, radius, coll_flags);
        }
    }
    return max_t;
}

void sector_coll_stack_reset_frame(void) {

    g_sector_coll_hit_counts.s_arr[g_sector_coll_stack_depth] = 0;
    g_sector_coll_visited_counts.s_arr[g_sector_coll_stack_depth] = 0;
}

s32 sector_coll_mark_cell_visited(void *cell) {
    extern F5_PTR_CELL(void) g_sector_coll_visited_cells[][SECTOR_COLL_STACK_CAP];

    if (g_sector_coll_visited_counts.s_arr[g_sector_coll_stack_depth] == SECTOR_COLL_STACK_CAP) {
        return 0;
    }
    F5_PTR_SET(g_sector_coll_visited_cells[g_sector_coll_stack_depth][g_sector_coll_visited_counts.s_arr[g_sector_coll_stack_depth]++], void, cell);
    return 1;
}

s32 sector_coll_is_cell_visited(void *cell) {
    extern F5_PTR_CELL(void) g_sector_coll_visited_cells[][SECTOR_COLL_STACK_CAP];

    u32 i;

    for (i = 0; i < g_sector_coll_visited_counts.u_arr[g_sector_coll_stack_depth]; i++) {
        if (F5_PTR_GET(g_sector_coll_visited_cells[g_sector_coll_stack_depth][i], void) == cell) {
            return 1;
        }
    }
    return 0;
}
