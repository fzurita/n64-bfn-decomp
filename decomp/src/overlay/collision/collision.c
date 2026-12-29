/* Merged Pure-C TU: overlay/sys/opkg_mgr (13 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

#define COLL_ACTOR_FLAG_NO_RAYCAST 0x10
#define COLL_POLY_FLAG_QUAD        0x08
#define COLL_POLY_OFF_MASK         0xFC

typedef struct {
    f32 m[4][3];
} Mat34;
typedef struct {
    Mat34 m[2];
    u8 pad[0x20];
} Mat2Buf;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} PaddedVec3f;
typedef struct {
    u8 type;        /* 0x00 */
    u8 nodeIdx;     /* 0x01 */
    u16 pad02;      /* 0x02 */
    Vec3f min;      /* 0x04 (center for cyl) */
    Vec3f max;      /* 0x10 (x=height, y=radiusSq for cyl) */
} CollPrim;
typedef struct {
    u8 flag;        /* 0x00 */
    u8 pad01[8];    /* 0x01..0x08 */
    u8 nodeIdx;     /* 0x09 */
} CollTag;
typedef struct {
    u8 pad00[0x2C];
    F5_PTR_CELL(CollTag) tags;  /* 0x2C */
    u8 pad30[0x34];
    F5_PTR_CELL(CollPrim) prims;/* 0x64 */
} CollModelHdr;
typedef struct CollNode {
    u32 flags;              /* 0x00 */
    F5_PTR_CELL(struct CollNode) parent;/* 0x04 */
    u8 pad08[0x0C];         /* 0x08..0x13 */
    Mat34 mat;              /* 0x14..0x43 */
} CollNode;
typedef struct {
    F5_PTR_CELL(CollModelHdr) hdr;   /* 0x00 */
    u8 pad04[0x0C]; /* 0x04..0x0F */
    CollNode nodes[1]; /* 0x10 */
} CollInst;
typedef struct {
    u32 flags;      /* 0x00 */
    Vec3f pos;      /* 0x04 */
    Vec3f normal;   /* 0x10 */
    f32 t;          /* 0x1C */
    f32 dist;       /* 0x20 */
    f32 volume;     /* 0x24 */
    F5_PTR_CELL(CollTag) tag;   /* 0x28 */
} CollRayHit;
typedef struct 
{
    Vec3f center;
    f32 radiusSq;
} Sphere;
typedef struct 
{
    u8 pad0[0x54];
    u8 bounds_data[0x10];
    s32 prims_ptr;
} CollModelBounds;
typedef struct 
{
    F5_PTR_CELL(CollModelBounds) model;
    u8 pad4[0x4];
    u16 flags;
} CollObjRef;
typedef struct 
{
    u8 pad0[0x4];
    Vec3f hitPos;
    Vec3f normal;
    f32 t;
    f32 dist;
    f32 volume;
    s32 tag_ptr;
} HitInfo;
typedef struct {
    s32 a;
    s32 b;
} AxisPair;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} VecBuf;
typedef struct {
    Vec3f v[8];
    u8 pad[0x20];
} CornersBuf;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 r2;
} CollSphere;
typedef struct {
    u8 type;
    u8 node_idx;
    u16 pad02;
    Vec3f min;
    Vec3f max;
} CollBox;
typedef struct {
    u8 pad00[0x64];
    F5_PTR_CELL(CollBox) boxes;
} CollBoxModel;
typedef struct CollBoxNode {
    u32 flags;
    F5_PTR_CELL(struct CollBoxNode) parent;
    u8 pad08[0x0C];
    Mat34 mat;
} CollBoxNode;
typedef struct {
    F5_PTR_CELL(CollBoxModel) model;
    u8 pad04[0x0C];
    CollBoxNode nodes[1];
} CollBoxInst;
typedef struct {
    u32 flags;
    Vec3f hitPos;
    Vec3f normal;
    f32 frac;
    f32 dist;
    f32 radius;
} CollSweepHit;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad[0x40 - 12];
} CollVec3f64;
typedef struct {
    f32 m[3][4];
} Mat3x4;
typedef struct {
    Mat3x4 m;
    u8 pad[0x40 - 0x30];
} PaddedMat34;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct MeshChunk {
    F5_PTR_CELL(struct MeshChunk) next;
    u32 pad4;
    F5_PTR_CELL(u8) polys;
    u32 poly_count;
} MeshChunk;
typedef struct {
    u8 pad0[0x20];
    F5_PTR_CELL(MeshChunk) chunks;
    F5_PTR_CELL(Vec3s) verts;
    u8 pad28[0x1C];
    u16 vert_count;
} Part;
typedef struct {
    F5_PTR_CELL(Part) part;
    u32 tag_flags;
    u32 tag_extra;
} SkipEntry;
typedef struct {
    u16 count;
    u16 pad2;
    F5_PTR_CELL(Part) parts[1];
} LodTable;
typedef struct {
    u8 pad0[0x18];
    F5_PTR_CELL(LodTable) lod_table;
    u8 pad1C[0x14];
    F5_PTR_CELL(SkipEntry) skip_list;
} Model;
typedef struct {
    F5_PTR_CELL(Model) model;
    u8 pad4[0x20];
    Mat3x4 mat;
} ObjInst;
typedef struct {
    F5_PTR_CELL(Vec3f) v[4];
    Vec3f normal;
} CollPoly;
typedef struct CollMeshLink {
    F5_PTR_CELL(struct CollMesh) next;
} CollMeshLink;
typedef struct CollMesh {
    s32 id;
    Vec3f min;
    Vec3f max;
    u32 pad1C;
    u32 poly_count;
    F5_PTR_CELL(CollPoly) polys;
    u32 vert_count;
    F5_PTR_CELL(Vec3f) verts;
    CollMeshLink link;
} CollMesh;
typedef struct {
    F5_PTR_CELL(void) verts[4];  /* 0x00..0x10 */
    Vec3f normal;    /* 0x10..0x1C */
} CollMeshFace;
typedef struct CollMeshObj {
    s32 id;          /* 0x00 */
    Vec3f min;       /* 0x04 */
    Vec3f max;       /* 0x10 */
    u8 pad1C[4];
    u32 faceCount;   /* 0x20 */
    F5_PTR_CELL(CollMeshFace) faces; /* 0x24 */
    u8 pad28[8];
    F5_PTR_CELL(struct CollMeshObj) next; /* 0x30 */
} CollMeshObj;
typedef struct {
    s16 type;        /* 0x00 */
    u16 hit_sub_id;        /* 0x02 */
    Vec3f hitPos;    /* 0x04 */
    Vec3f normal;    /* 0x10 */
    f32 frac;        /* 0x1C */
    f32 dist;        /* 0x20 */
    f32 volume;      /* 0x24 */
    u8 pad28[8];
    s32 objId;       /* 0x30 */
} CollMeshHit;
typedef struct {
    u32 flags;
    union {
        u32 word;
        struct {
#ifdef PC_PORT
            /* PC_PORT: HOB polygon headers store layout at +0x04 as a 32-bit word swapped to
             * host little-endian by pc_asset_endian.c. N64 R4300 is big-endian, so the upper
             * 16 bits (vertex-index offset) sit at +0x04 before pad06 at +0x06. On little-endian
             * x86-64 the upper 16 bits sit at +0x06, so reverse the halfword order; otherwise
             * coll_mesh_build() reads the lower 16 bits as idx_off and indexes garbage vertices. */
            u16 pad06;
            u16 idx_off;
#else
            u16 idx_off;
            u16 pad06;
#endif
        } half;
    } layout;
} MeshPolyHdr;
typedef struct {
    u8 pad0[0x58];
    Vec3f center;
} CollModelCenter;
typedef struct {
    F5_PTR_CELL(CollModelCenter) model;
    u8 pad4[0x20];
    Mat3x4 mat;
} CollCenterInst;
typedef struct CollMeshNode {
    s32 id;
    u8 pad4[0x2C];
    F5_PTR_CELL(struct CollMeshNode) next;
} CollMeshNode;

extern AxisPair k_coll_proj_axes[];
extern s32 g_coll_poly_vert_count;
extern Vec3f g_coll_last_hit_pos;
extern s32 g_coll_behind_plane;

extern f32 vec3_normalize(Vec3f *);
extern f32 vec3_normalize_copy(Vec3f *, Vec3f *);
extern void mtx34_mul(Mat34 *, Mat34 *, Mat34 *);
extern void pc_hle_idle_forever(void);
extern unsigned int pc_hle_running_thread(void);
extern CollSphere *hob_inst_get_bounds(CollBoxInst *);
extern void *heap_alloc(u32, s32);

extern void mtx34_transform_point(void *, void *, void *);
extern void *hob_inst_ray_sphere_test(void *, void *, void *, void *);
extern u32 g_coll_poly_normal[];
extern F5_PTR_CELL(Vec3f) g_coll_poly_verts[];
extern u32 g_coll_mesh_count;
extern CollMeshLink g_coll_mesh_list;
extern void heap_free(void *);

static __inline__ f32 vec3_len(Vec3f *v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ f32 mat_col_len2(Mat34 *m, s32 col) {
    return m->m[0][col] * m->m[0][col] + m->m[1][col] * m->m[1][col] + m->m[2][col] * m->m[2][col];
}

s32 coll_ray_vs_model_prims(CollInst *inst, Vec3f *origin, Vec3f *dir, CollRayHit *hit, f32 max_t) {

    Mat2Buf mats;
    PaddedVec3f rel_min;
    PaddedVec3f rel_max;
    Mat34 *mat;
    CollPrim *prim;
    CollNode *node;
    s32 toggle;
    u8 curNode;
    u8 firstIdx;
    f32 axis_x, axis_y, axis_z;
    f32 dir_proj;
    f32 slab_t;
    f32 tMin, tMax;
    s32 axis;

    curNode = 0;
    mat = &inst->nodes[0].mat;
    prim = F5_PTR_GET(F5_PTR_GET(inst->hdr, CollModelHdr)->prims, CollPrim);

    firstIdx = prim->nodeIdx;
    if (firstIdx != INVALID_IDX_U8) {
        do {
            u8 nodeIdx = prim->nodeIdx;
            if (nodeIdx != curNode) {
                Mat34 *matBase;

                curNode = nodeIdx;
                {
                    u32 off = curNode * sizeof(CollNode) + (u32)inst;
                    off += 0x10;
                    node = (CollNode *)off;
                }
                toggle = 0;
                matBase = mats.m;
                if (F5_PTR_GET(node->parent, struct CollNode) == NULL) {
                    mat = &node->mat;
                } else {
                    Mat34 *src = &node->mat;
                    Mat34 *dst;
                    node = F5_PTR_GET(node->parent, struct CollNode);
                    do {
                        toggle++;
                        dst = &matBase[toggle & 1];
                        mtx34_mul(&node->mat, src, dst);
                        node = F5_PTR_GET(node->parent, struct CollNode);
                        src = dst;
                    } while (node != NULL);
                    mat = dst;
                }
            }

            if (prim->type == 0) {
                mtx34_transform_point(mat, &prim->min, &rel_min.v);
                rel_min.v.x -= origin->x;
                rel_min.v.y -= origin->y;
                rel_min.v.z -= origin->z;
                mtx34_transform_point(mat, &prim->max, &rel_max.v);
                rel_max.v.x -= origin->x;
                rel_max.v.y -= origin->y;
                rel_max.v.z -= origin->z;

                axis_z = 1.0f / sqrtf(mat_col_len2(mat, 0));
                axis_x = mat->m[0][0] * axis_z;
                axis_y = mat->m[1][0] * axis_z;
                axis_z = axis_z * mat->m[2][0];
                dir_proj = axis_x * dir->x + axis_y * dir->y + axis_z * dir->z;
                if (dir_proj != 0.0f) {
                    if (dir_proj >= 0.0f) {
                        axis = 0;
                        tMin = (axis_x * rel_min.v.x + axis_y * rel_min.v.y + axis_z * rel_min.v.z) / dir_proj;
                        tMax = (axis_x * rel_max.v.x + axis_y * rel_max.v.y + axis_z * rel_max.v.z) / dir_proj;
                    } else {
                        axis = 3;
                        tMax = (axis_x * rel_min.v.x + axis_y * rel_min.v.y + axis_z * rel_min.v.z) / dir_proj;
                        tMin = (axis_x * rel_max.v.x + axis_y * rel_max.v.y + axis_z * rel_max.v.z) / dir_proj;
                    }
                } else {
                    slab_t = axis_x * rel_min.v.x + axis_y * rel_min.v.y + axis_z * rel_min.v.z;
                    dir_proj = axis_x * rel_max.v.x + axis_y * rel_max.v.y + axis_z * rel_max.v.z;
                    if ((slab_t >= 0.0f && dir_proj >= 0.0f) || (slab_t < 0.0f && dir_proj < 0.0f)) {
                        continue;
                    }
                    tMax = 10000.0f;
                    tMin = -10000.0f;
                    axis = 2;
                    if (dir->y != 0.0f) {
                        axis = 1;
                    }
                }

                axis_z = 1.0f / sqrtf(mat_col_len2(mat, 1));
                axis_x = mat->m[0][1] * axis_z;
                axis_y = mat->m[1][1] * axis_z;
                axis_z = axis_z * mat->m[2][1];
                dir_proj = axis_x * dir->x + axis_y * dir->y + axis_z * dir->z;
                if (dir_proj != 0.0f) {
                    if (dir_proj >= 0.0f) {
                        slab_t = (axis_x * rel_min.v.x + axis_y * rel_min.v.y + axis_z * rel_min.v.z) / dir_proj;
                        if (tMin < slab_t) {
                            tMin = slab_t;
                            axis = 1;
                        }
                        dir_proj = (axis_x * rel_max.v.x + axis_y * rel_max.v.y + axis_z * rel_max.v.z) / dir_proj;
                        if (dir_proj < tMax) {
                            tMax = dir_proj;
                        }
                    } else {
                        slab_t = (axis_x * rel_min.v.x + axis_y * rel_min.v.y + axis_z * rel_min.v.z) / dir_proj;
                        if (slab_t < tMax) {
                            tMax = slab_t;
                        }
                        dir_proj = (axis_x * rel_max.v.x + axis_y * rel_max.v.y + axis_z * rel_max.v.z) / dir_proj;
                        if (tMin < dir_proj) {
                            tMin = dir_proj;
                            axis = 4;
                        }
                    }
                    if (tMax < tMin) {
                        continue;
                    }
                } else {
                    slab_t = axis_x * rel_min.v.x + axis_y * rel_min.v.y + axis_z * rel_min.v.z;
                    dir_proj = axis_x * rel_max.v.x + axis_y * rel_max.v.y + axis_z * rel_max.v.z;
                    if ((slab_t >= 0.0f && dir_proj >= 0.0f) || (slab_t < 0.0f && dir_proj < 0.0f)) {
                        continue;
                    }
                }

                axis_z = 1.0f / sqrtf(mat_col_len2(mat, 2));
                axis_x = mat->m[0][2] * axis_z;
                axis_y = mat->m[1][2] * axis_z;
                axis_z = axis_z * mat->m[2][2];
                dir_proj = axis_x * dir->x + axis_y * dir->y + axis_z * dir->z;
                if (dir_proj != 0.0f) {
                    if (dir_proj >= 0.0f) {
                        slab_t = (axis_x * rel_min.v.x + axis_y * rel_min.v.y + axis_z * rel_min.v.z) / dir_proj;
                        if (tMin < slab_t) {
                            tMin = slab_t;
                            axis = 2;
                        }
                        dir_proj = (axis_x * rel_max.v.x + axis_y * rel_max.v.y + axis_z * rel_max.v.z) / dir_proj;
                        if (dir_proj < tMax) {
                            tMax = dir_proj;
                        }
                    } else {
                        slab_t = (axis_x * rel_min.v.x + axis_y * rel_min.v.y + axis_z * rel_min.v.z) / dir_proj;
                        if (slab_t < tMax) {
                            tMax = slab_t;
                        }
                        dir_proj = (axis_x * rel_max.v.x + axis_y * rel_max.v.y + axis_z * rel_max.v.z) / dir_proj;
                        if (tMin < dir_proj) {
                            tMin = dir_proj;
                            axis = 5;
                        }
                    }
                } else {
                    slab_t = axis_x * rel_min.v.x + axis_y * rel_min.v.y + axis_z * rel_min.v.z;
                    dir_proj = axis_x * rel_max.v.x + axis_y * rel_max.v.y + axis_z * rel_max.v.z;
                    if ((slab_t >= 0.0f && dir_proj >= 0.0f) || (slab_t < 0.0f && dir_proj < 0.0f)) {
                        continue;
                    }
                }

                if (tMin < tMax && tMin <= max_t && tMax >= 0.0f) {
                    if (hit != NULL) {
                        if (tMin < 0.0f) {
                            tMin = 0.0f;
                            vec3_normalize_copy(&hit->normal, dir);
                            hit->pos = *origin;
                            hit->dist = 0.0f;
                            hit->t = 0.0f;
                        } else {
                            if (axis >= 3) {
                                axis -= 3;
                                axis_z = -1.0f / sqrtf(mat_col_len2(mat, axis));
                            } else {
                                axis_z = 1.0f / sqrtf(mat_col_len2(mat, axis));
                            }
                            hit->normal.x = -mat->m[0][axis] * axis_z;
                            hit->normal.y = -mat->m[1][axis] * axis_z;
                            hit->normal.z = -mat->m[2][axis] * axis_z;
                            hit->t = tMin;
                            hit->pos.x = origin->x + dir->x * tMin;
                            hit->pos.y = origin->y + dir->y * tMin;
                            hit->pos.z = origin->z + dir->z * tMin;
                        }
                        hit->dist = tMin * vec3_len(dir);
                        rel_min.v.x = (prim->max.x - prim->min.x) * sqrtf(mat_col_len2(mat, 0));
                        rel_min.v.y = (prim->max.y - prim->min.y) * sqrtf(mat_col_len2(mat, 1));
                        rel_min.v.z = (prim->max.z - prim->min.z) * sqrtf(mat_col_len2(mat, 2));
                        hit->volume = rel_min.v.x * rel_min.v.y * rel_min.v.z;
                    fill_tag:
                        {
                            CollTag *tag = F5_PTR_GET(F5_PTR_GET(inst->hdr, CollModelHdr)->tags, CollTag);
                            F5_PTR_SET(hit->tag, CollTag, NULL);
                            if (tag != NULL) {
                                while (tag->flag != 0) {
                                    if (tag->nodeIdx == curNode) {
                                        F5_PTR_SET(hit->tag, CollTag, tag);
                                        break;
                                    }
                                    tag++;
                                }
                            }
                            return 1;
                        }
                    }
                    return 1;
                }
            } else if (prim->type == 1) {
                mtx34_transform_point(mat, &prim->min, &rel_max.v);
                rel_min.v.x = rel_max.v.x - origin->x;
                rel_min.v.y = rel_max.v.y - origin->y;
                rel_min.v.z = rel_max.v.z - origin->z;

                axis_z = prim->max.y * mat_col_len2(mat, 0);
                axis_y = sqrtf(mat_col_len2(mat, 1));
                axis_y = rel_min.v.y + prim->max.x * axis_y;

                if (dir->y != 0.0f) {
                    slab_t = rel_min.v.y / dir->y;
                    dir_proj = axis_y / dir->y;
                    if (slab_t < dir_proj) {
                        tMin = slab_t;
                        tMax = dir_proj;
                    } else {
                        tMin = dir_proj;
                        tMax = slab_t;
                    }
                    if (tMin > 0.0f && tMin < max_t) {
                        axis_x = rel_min.v.x - dir->x * tMin;
                        axis_y = rel_min.v.z - dir->z * tMin;
                        axis_x = axis_x * axis_x + axis_y * axis_y;
                        if (axis_x < axis_z) {
                            if (hit != NULL) {
                                f32 ny;
                                hit->t = tMin;
                                hit->pos.x = origin->x + dir->x * tMin;
                                hit->pos.y = origin->y + dir->y * tMin;
                                hit->pos.z = origin->z + dir->z * tMin;
                                hit->normal.x = 0.0f;
                                hit->normal.z = 0.0f;
                                ny = -1.0f;
                                if (dir->y < 0.0f) {
                                    ny = 1.0f;
                                }
                                hit->normal.y = ny;
                                hit->dist = tMin * vec3_len(dir);
                                hit->volume = axis_z * PI_F * prim->max.x * sqrtf(mat_col_len2(mat, 1));
                                goto fill_tag;
                            }
                            return 1;
                        }
                    }
                } else {
                    if (rel_min.v.y > 0.0f || axis_y < 0.0f) {
                        continue;
                    }
                    tMin = -1000.0f;
                    tMax = 1000.0f;
                }

                slab_t = rel_min.v.x * dir->x + rel_min.v.z * dir->z;
                dir_proj = rel_min.v.x * rel_min.v.x + rel_min.v.z * rel_min.v.z;
                if (dir_proj < axis_z && rel_min.v.y < 0.0f && axis_y >= 0.0f) {
                    if (hit != NULL) {
                        f32 nx = -rel_min.v.x;
                        f32 nz = -rel_min.v.z;
                        hit->dist = 0.0f;
                        hit->t = 0.0f;
                        hit->pos = *origin;
                        hit->normal.x = nx;
                        hit->normal.z = nz;
                        hit->normal.y = 0.0f;
                        vec3_normalize(&hit->normal);
                        hit->volume = axis_z * PI_F * (axis_y - rel_min.v.y);
                        goto fill_tag;
                    }
                    return 1;
                }

                if (axis_z < dir_proj && slab_t < 0.0f) {
                    continue;
                }

                axis_x = dir->x * dir->x + dir->z * dir->z;
                if (axis_x != 0.0f) {
                    dir_proj = (axis_z - dir_proj) + (slab_t * slab_t) / axis_x;
                    if (dir_proj > 0.0f) {
                        axis_x = sqrtf(axis_x);
                        axis_y = sqrtf(dir_proj);
                        slab_t = ((slab_t / axis_x) - axis_y) / axis_x;
                        if (slab_t >= 0.0f && slab_t < max_t && tMin < slab_t && slab_t < tMax) {
                            if (hit != NULL) {
                                hit->t = slab_t;
                                hit->pos.x = origin->x + dir->x * slab_t;
                                hit->pos.y = origin->y + dir->y * slab_t;
                                hit->pos.z = origin->z + dir->z * slab_t;
                                hit->normal.x = hit->pos.x - rel_max.v.x;
                                hit->normal.y = 0.0f;
                                hit->normal.z = hit->pos.z - rel_max.v.z;
                                vec3_normalize(&hit->normal);
                                hit->dist = slab_t * vec3_len(dir);
                                hit->volume = axis_z * PI_F * prim->max.x * sqrtf(mat_col_len2(mat, 1));
                                goto fill_tag;
                            }
                            return 1;
                        }
                    }
                }
            } else {
                break;
            }
        } while ((++prim)->nodeIdx != INVALID_IDX_U8);
    }
    return 0;
}


s32 coll_ray_vs_model(CollObjRef *actor, Vec3f *origin, Vec3f *dir, HitInfo *hit, f32 max_t)
{

    f32 vlen_tmp;
    Vec3f *center;
    Sphere *sph;
    if (actor->flags & COLL_ACTOR_FLAG_NO_RAYCAST)
    {
        return 0;
    }
    sph = hob_inst_ray_sphere_test(actor, F5_PTR_GET(actor->model, CollModelBounds)->bounds_data, origin, dir);
    if (sph != ((void *) 0))
    {
        if (F5_PTR_GET(actor->model, CollModelBounds)->prims_ptr == 0)
        {
            if (hit != ((void *) 0))
            {
                f32 dx = sph->center.x - origin->x;
                f32 dy = sph->center.y - origin->y;
                f32 dz = sph->center.z - origin->z;
                f32 dot = ((dx * dir->x) + (dy * dir->y)) + (dz * dir->z);
                f32 dlenSq = ((dx * dx) + (dy * dy)) + (dz * dz);
                f32 dot2 = dot * dot;
                f32 vlen = ((dir->x * dir->x) + (dir->y * dir->y)) + (dir->z * dir->z);
                f32 proj = dot2 / vlen;
                f32 root;
                f32 t;
                f32 hx;
                f32 hy;
                f32 hz;
                vlen = sqrtf(vlen);
                center = &sph->center;
                dlenSq = (sph->radiusSq - dlenSq) + proj;
                root = sqrtf(dlenSq);
                vlen_tmp = vlen;
                dot = (dot / vlen) - root;
                t = dot / vlen_tmp;
                hit->t = t;
                hx = origin->x + (dir->x * t);
                hit->hitPos.x = hx;
                hy = origin->y + (dir->y * t);
                hit->hitPos.y = hy;
                hz = origin->z + (dir->z * t);
                hit->hitPos.z = hz;
                hit->normal.x = center->x - hx;
                hit->normal.y = center->y - hy;
                hit->normal.z = center->z - hz;
                vec3_normalize(&hit->normal);
                hit->dist = sqrtf(((((dir->x * dir->x) + (dir->y * dir->y)) + (dir->z * dir->z)) * hit->t) * hit->t);
                hit->volume = (sph->radiusSq * 4.1887903f) * sqrtf(sph->radiusSq);
                hit->tag_ptr = 0;
            }
            return 1;
        }
        if (coll_ray_vs_model_prims(actor, origin, dir, hit, max_t) != 0)
        {
            return 1;
        }
    }
    return 0;
}

static __inline__ void pick_axes(s32 *u_out, s32 *v_out) {

    s32 axis;
    f32 val;
    f32 ax = fabsf(((f32 *)g_coll_poly_normal)[0]);
    f32 ay = fabsf(((f32 *)g_coll_poly_normal)[1]);
    f32 az = fabsf(((f32 *)g_coll_poly_normal)[2]);

    if (ax > ay) {
        if (ax > az) {
            axis = 0;
            val = ((f32 *)g_coll_poly_normal)[0];
        } else {
            axis = 2;
            val = ((f32 *)g_coll_poly_normal)[2];
        }
    } else if (ay > az) {
        axis = 1;
        val = ((f32 *)g_coll_poly_normal)[1];
    } else {
        axis = 2;
        val = ((f32 *)g_coll_poly_normal)[2];
    }
    if (val > 0.0f) {
        *u_out = k_coll_proj_axes[axis].a;
        *v_out = k_coll_proj_axes[axis].b;
    } else {
        *u_out = k_coll_proj_axes[axis].b;
        *v_out = k_coll_proj_axes[axis].a;
    }
}

static __inline__ f32 get_axis(f32 *v, s32 axis) {
    if (axis == 0) {
        return v[0];
    }
    if (axis == 1) {
        return v[1];
    }
    return v[2];
}

s32 coll_point_in_poly_2d(f32 *point, f32 radius, u32 *out_edge_mask) {

    f32 pt2d[16];
    f32 edge2d[16];
    f32 rel2d[16];
    s32 axis_u;
    s32 axis_v;
    s32 i;
    u32 mask;

    if (out_edge_mask != NULL) {
        *out_edge_mask = 0;
    }
    pick_axes(&axis_u, &axis_v);
    pt2d[0] = get_axis(point, axis_u);
    pt2d[1] = get_axis(point, axis_v);
    i = 0;
    mask = 1;
    {
        s32 next;
        do {
            next = i + 1;
            if (i == g_coll_poly_vert_count - 1) {
                next = 0;
            }
            edge2d[0] = rel2d[0] = -get_axis(F5_PTR_IDX_LOAD(g_coll_poly_verts, i, f32), axis_u);
            edge2d[1] = -get_axis(F5_PTR_IDX_LOAD(g_coll_poly_verts, i, f32), axis_v);
            rel2d[1] = edge2d[1] + pt2d[1];
            rel2d[0] += pt2d[0];
            edge2d[0] += get_axis(F5_PTR_IDX_LOAD(g_coll_poly_verts, next, f32), axis_u);
            edge2d[1] += get_axis(F5_PTR_IDX_LOAD(g_coll_poly_verts, next, f32), axis_v);
            if (rel2d[0] * edge2d[1] - rel2d[1] * edge2d[0] < 0.0f) {
                if (radius == 0.0f) {
                    return 0;
                }
                *out_edge_mask |= mask;
            }
            mask <<= 1;
            i++;
        } while (next != 0);
    }
    return *out_edge_mask == 0;
}

static __inline__ void vec3_sub(Vec3f *dst, Vec3f *b) {
    dst->x -= b->x;
    dst->y -= b->y;
    dst->z -= b->z;
}

static __inline__ void vec3_madd(Vec3f *dst, f32 s, Vec3f *b) {
    dst->x += s * b->x;
    dst->y += s * b->y;
    dst->z += s * b->z;
}

static __inline__ f32 vec3_dot(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void vec3_cross(Vec3f *a, Vec3f *b, Vec3f *dst) {
    dst->x = a->y * b->z - a->z * b->y;
    dst->y = a->z * b->x - a->x * b->z;
    dst->z = a->x * b->y - a->y * b->x;
}

static __inline__ f32 vec3_dist2(Vec3f *a, Vec3f *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

s32 coll_sphere_sweep_poly_edges(Vec3f *origin, Vec3f *dir, f32 max_t, f32 radius, u32 edge_mask, f32 *out_t, Vec3f *out_normal) {

    PaddedVec3f edge_start;
    PaddedVec3f edge_end;
    PaddedVec3f edge_perp;
    PaddedVec3f rel_origin;
    PaddedVec3f hit_pt;
    PaddedVec3f edge_closest;
    PaddedVec3f edge_dir;
    PaddedVec3f endpt;
    s32 res;
    s32 i;
    s32 next;
    f32 best_t;

    res = 0;
    i = 0;
    next = 1;
    while (edge_mask != 0) {
        if (!((edge_mask ^ 1) & 1)) {
            f32 dist;
            f32 rad2;
            f32 edge_len;
            f32 dist2;
            f32 t;
            f32 proj;
            s32 use_endpt;

            next = i + 1;
            if (i == g_coll_poly_vert_count - 1) {
                next = 0;
            }
            edge_start.v = *F5_PTR_IDX_LOAD(g_coll_poly_verts, i, Vec3f);
            edge_end.v = *F5_PTR_IDX_LOAD(g_coll_poly_verts, next, Vec3f);
            edge_dir.v = edge_end.v;
            vec3_sub(&edge_dir.v, &edge_start.v);
            vec3_cross(&edge_dir.v, dir, &edge_perp.v);
            if (vec3_normalize(&edge_perp.v) != 0.0f) {
                rel_origin.v = *origin;
                vec3_sub(&rel_origin.v, &edge_start.v);
                dist = vec3_dot(&edge_perp.v, &rel_origin.v);
                if (dist < 0.0f) {
                    dist = -dist;
                }
                if (dist < radius) {
                    f32 denom;

                    dist2 = dist * dist;
                    rad2 = radius * radius;
                    edge_len = vec3_normalize(&edge_dir.v);
                    vec3_cross(&edge_dir.v, &edge_perp.v, &hit_pt.v);
                    proj = rad2 - dist2;
                    proj = sqrtf(proj);
                    denom = -vec3_dot(&hit_pt.v, dir);
                    t = vec3_dot(&hit_pt.v, &rel_origin.v) / denom;
                    proj /= denom;
                    t -= proj;
                    if (t < 0.0f && t > -1.0f) {
                        t = 0.0f;
                    }
                    if (!(max_t < t)) {
                        if (t < 0.0f) {
                            dist = vec3_dot(&edge_dir.v, &rel_origin.v);

                            hit_pt.v = edge_start.v;
                            vec3_madd(&hit_pt.v, dist, &edge_dir.v);
                            dist2 = vec3_dist2(origin, &hit_pt.v);
                            if (rad2 < dist2) {
                                goto next_iter;
                            } else {
                                s32 hit = 1;
                                if (dist > edge_len || dist < 0.0f) {
                                    if (dist < -radius) {
                                        hit = 0;
                                    } else if (dist > edge_len + radius) {
                                        hit = 0;
                                    } else if (vec3_dist2(origin, &edge_start.v) > rad2 && vec3_dist2(origin, &edge_end.v) > rad2) {
                                        hit = 0;
                                    }
                                }
                                if (hit) {
                                    *out_t = 0.0f;
                                    *out_normal = (*(Vec3f *)g_coll_poly_normal);
                                    g_coll_last_hit_pos = hit_pt.v;
                                    return 2;
                                }
                                hit_pt.v = *origin;
                            }
                        } else {
                            hit_pt.v = *origin;
                            vec3_madd(&hit_pt.v, t, dir);
                        }
                        vec3_sub(&hit_pt.v, &edge_start.v);
                        proj = vec3_dot(&edge_dir.v, &hit_pt.v);
                        use_endpt = 0;
                        if (proj < 0.0f) {
                            endpt.v = edge_start.v;
                            use_endpt = 1;
                        } else if (proj > edge_len) {
                            endpt.v = edge_end.v;
                            use_endpt = 1;
                        }
                        if (use_endpt) {
                            hit_pt.v = endpt.v;
                            vec3_sub(&hit_pt.v, origin);
                            dist = vec3_dot(dir, &hit_pt.v);
                            if (!(dist < 0.0f) && !(max_t < dist)) {
                                hit_pt.v = *origin;
                                vec3_madd(&hit_pt.v, dist, dir);
                                dist2 = vec3_dist2(&hit_pt.v, &endpt.v);
                                if (dist2 < rad2) {
                                    proj = rad2 - dist2;
                                    proj = sqrtf(proj);
                                    t = dist - proj;
                                    if (t < 0.0f && t > -1.0f) {
                                        t = 0.0f;
                                    }
                                    if (res == 0 || t < best_t) {
                                        best_t = t;
                                        hit_pt.v = *origin;
                                        vec3_madd(&hit_pt.v, best_t, dir);
                                        *out_normal = hit_pt.v;
                                        vec3_sub(out_normal, &endpt.v);
                                        vec3_normalize(out_normal);
                                        res = 3;
                                        g_coll_last_hit_pos = hit_pt.v;
                                    }
                                }
                            }
                        } else if (res == 0 || t < best_t) {
                            best_t = t;
                            hit_pt.v = *origin;
                            vec3_madd(&hit_pt.v, best_t, dir);
                            edge_closest.v = edge_start.v;
                            vec3_madd(&edge_closest.v, proj, &edge_dir.v);
                            *out_normal = hit_pt.v;
                            vec3_sub(out_normal, &edge_closest.v);
                            vec3_normalize(out_normal);
                            res = 2;
                            g_coll_last_hit_pos = hit_pt.v;
                        }
                    }
                }
            }
        }
    next_iter:
        i++;
        edge_mask >>= 1;
        if (next == 0) {
            break;
        }
    }
    if (res != 0) {
        *out_t = best_t;
    }
    return res;
}

static __inline__ void vec3_add_scaled(Vec3f *dst, Vec3f *src, f32 s) {
    dst->x += s * src->x;
    dst->y += s * src->y;
    dst->z += s * src->z;
}

static __inline__ f32 plane_dist(Vec3f *n, Vec3f *p, Vec3f *plane_pt) {
    return n->x * (p->x - plane_pt->x) + n->y * (p->y - plane_pt->y) + n->z * (p->z - plane_pt->z);
}

s32 coll_sphere_sweep_poly(Vec3f *origin, Vec3f *dir, f32 max_t, f32 radius, f32 *out_t, Vec3f *out_normal, s32 flags) {

    VecBuf plane_hit;
    VecBuf vert0;
    VecBuf end_pt;
    u32 edge_mask;

    if (((Vec3f *)g_coll_poly_normal)->x * (origin->x - F5_PTR_GET(g_coll_poly_verts[0], Vec3f)->x) +
        ((Vec3f *)g_coll_poly_normal)->y * (origin->y - F5_PTR_GET(g_coll_poly_verts[0], Vec3f)->y) +
        ((Vec3f *)g_coll_poly_normal)->z * (origin->z - F5_PTR_GET(g_coll_poly_verts[0], Vec3f)->z) < -0.04f) {
        g_coll_behind_plane = 1;
    }

    {
        f32 dot = vec3_dot(dir, ((Vec3f *)g_coll_poly_normal));
        if (dot >= 0.0f) {
            return 0;
        }
        vert0.v = *F5_PTR_GET(g_coll_poly_verts[0], Vec3f);
        end_pt.v = *origin;
        vec3_add_scaled(&end_pt.v, dir, max_t);
        if (radius < plane_dist(((Vec3f *)g_coll_poly_normal), &end_pt.v, &vert0.v)) {
            return 0;
        }
        {
            f32 startDist = ((Vec3f *)g_coll_poly_normal)->x * (origin->x - vert0.v.x) +
                            ((Vec3f *)g_coll_poly_normal)->y * (origin->y - vert0.v.y) +
                            ((Vec3f *)g_coll_poly_normal)->z * (origin->z - vert0.v.z);
            f32 t;
            s32 hit;

            if (startDist < -0.04f) {
                g_coll_behind_plane = 1;
                hit = 0;
            } else {
                startDist -= radius;
                if (max_t < startDist) {
                    hit = 0;
                } else if (startDist < -0.01f) {
                    t = 0.0f;
                    hit = 1;
                } else {
                    f32 negDot = -dot;
                    if (negDot <= 0.0f) {
                        hit = 0;
                    } else if (negDot * max_t < startDist) {
                        hit = 0;
                    } else {
                        t = startDist / negDot;
                        t = !(t < 0.0f) ? t : 0.0f;
                        t = !(max_t < t) ? t : max_t;
                        hit = 1;
                    }
                }
            }

            if ((u8)hit != 0) {
                f32 proj;
                if (t != 0.0f) {
                    plane_hit.v = *origin;
                    vec3_add_scaled(&plane_hit.v, dir, t);
                } else {
                    plane_hit.v = *origin;
                }

                proj = ((Vec3f *)g_coll_poly_normal)->x * (plane_hit.v.x - vert0.v.x) +
                       ((Vec3f *)g_coll_poly_normal)->y * (plane_hit.v.y - vert0.v.y) +
                       ((Vec3f *)g_coll_poly_normal)->z * (plane_hit.v.z - vert0.v.z);
                if (fabsf(proj) < 0.0001f) {
                    proj = 0.0f;
                }
                if (proj != 0.0f) {
                    vec3_add_scaled(&plane_hit.v, ((Vec3f *)g_coll_poly_normal), -proj);
                }

                if (coll_point_in_poly_2d(&plane_hit.v, radius, &edge_mask) != 0) {
                    *out_normal = (*(Vec3f *)g_coll_poly_normal);
                    *out_t = t;
                    g_coll_last_hit_pos = plane_hit.v;
                    return 1;
                }

                if (edge_mask != 0) {
                    s32 res = coll_sphere_sweep_poly_edges(origin, dir, max_t, radius, edge_mask, out_t, out_normal);
                    if ((u32)(res - 2) < 2U) {
                        if (vec3_dot(out_normal, dir) < 0.0f) {
                            f32 d2c;
                            proj = plane_dist(out_normal, &g_coll_last_hit_pos, &vert0.v);
                            if (fabsf(proj) < 0.0001f) {
                                d2c = 0.0f;
                            } else {
                                d2c = proj;
                            }
                            if (d2c != 0.0f) {
                                vec3_add_scaled(&g_coll_last_hit_pos, out_normal, -d2c);
                            }
                            return res;
                        }
                    }
                    return 0;
                }
            } else {
                return 0;
            }
        }
    }
    return 0;
}

static __inline__ void vec3_set(Vec3f *dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void vec3_copy(Vec3f *dst, Vec3f *src) {
    *(s32 *)&dst->x = *(s32 *)&src->x;
    *(s32 *)&dst->y = *(s32 *)&src->y;
    *(s32 *)&dst->z = *(s32 *)&src->z;
}

static __inline__ void vec3_neg(Vec3f *v) {
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

s32 coll_sphere_sweep_model_boxes(CollBoxInst *inst, Vec3f *origin, Vec3f *delta, f32 radius, CollSweepHit *hit) {

    VecBuf bbMin;
    VecBuf bbMax;
    Mat2Buf mats;
    VecBuf tmpMin;
    VecBuf tmpMax;
    VecBuf tmpPt;
    CornersBuf corners;
    VecBuf axisZ;
    VecBuf axisY;
    VecBuf axisX;
    VecBuf dir;
    VecBuf tmpNorm;
    VecBuf bestNorm;
    VecBuf bestHitPos;
    f32 hitDist;
    CollSphere *sph;
    f32 rad;
    s32 curNode;
    s32 gotHit;
    f32 bestDist;
    f32 rayLen;
    CollBox *box;
    Mat34 *mat;

    sph = hob_inst_get_bounds(inst);
    rad = sqrtf(sph->r2);

    {
        Vec3f *pMin = &bbMin.v;
        if (delta->x > 0.0f) {
            bbMin.v.x = origin->x;
            bbMax.v.x = origin->x + delta->x;
        } else {
            bbMax.v.x = origin->x;
            bbMin.v.x = origin->x + delta->x;
        }
        if (delta->y > 0.0f) {
            pMin->y = origin->y;
            bbMax.v.y = origin->y + delta->y;
        } else {
            pMin->y = origin->y + delta->y;
            bbMax.v.y = origin->y;
        }
        if (delta->z > 0.0f) {
            pMin->z = origin->z;
            bbMax.v.z = origin->z + delta->z;
        } else {
            pMin->z = origin->z + delta->z;
            bbMax.v.z = origin->z;
        }

        pMin->x -= radius;
        bbMax.v.x += radius;
        pMin->y -= radius;
        bbMax.v.y += radius;
        pMin->z -= radius;
        bbMax.v.z += radius;
    }

    if ((sph->x + rad) < bbMin.v.x) {
        return 0;
    }
    if (bbMax.v.x < (sph->x - rad)) {
        return 0;
    }
    if ((sph->z + rad) < bbMin.v.z) {
        return 0;
    }
    if (bbMax.v.z < (sph->z - rad)) {
        return 0;
    }

    gotHit = 0;
    dir.v = *delta;
    rayLen = vec3_normalize(&dir.v);
    curNode = 0;
    bestDist = 99999.0f;

    mat = &inst->nodes[0].mat;
    if (F5_PTR_GET(F5_PTR_GET(inst->model, CollBoxModel)->boxes, CollBox) != NULL) {
        box = F5_PTR_GET(F5_PTR_GET(inst->model, CollBoxModel)->boxes, CollBox);
        while (box->node_idx != INVALID_IDX_U8) {
            u32 insideCount = 0;
            if (box->node_idx != curNode) {
                CollBoxNode *node;
                s32 toggle;
                Mat34 *matBase;
                curNode = box->node_idx;
                {
                    u32 off = curNode * sizeof(CollBoxNode);
                    off += (u32)inst;
                    off += 0x10;
                    node = (CollBoxNode *)off;
                }
                toggle = 0;
                matBase = mats.m;
                if (F5_PTR_GET(node->parent, struct CollBoxNode) == NULL) {
                    mat = &node->mat;
                } else {
                    Mat34 *src = &node->mat;
                    Mat34 *dst;
                    node = F5_PTR_GET(node->parent, struct CollBoxNode);
                    do {
                        toggle++;
                        dst = &matBase[toggle & 1];
                        mtx34_mul(&node->mat, src, dst);
                        node = F5_PTR_GET(node->parent, struct CollBoxNode);
                        src = dst;
                    } while (node != NULL);
                    mat = dst;
                }
            }
            if (box->type == 0) {
                mtx34_transform_point(mat, &box->min, &tmpMin.v);
                mtx34_transform_point(mat, &box->max, &tmpMax.v);

                tmpPt.v.x = box->min.x;
                tmpPt.v.y = box->min.y;
                g_coll_poly_vert_count = 4;
                tmpPt.v.z = box->min.z;
                mtx34_transform_point(mat, &tmpPt.v, &corners.v[0]);
                tmpPt.v.x = box->min.x;
                tmpPt.v.y = box->max.y;
                tmpPt.v.z = box->min.z;
                mtx34_transform_point(mat, &tmpPt.v, &corners.v[1]);
                tmpPt.v.x = box->max.x;
                tmpPt.v.y = box->max.y;
                tmpPt.v.z = box->min.z;
                mtx34_transform_point(mat, &tmpPt.v, &corners.v[2]);
                tmpPt.v.x = box->max.x;
                tmpPt.v.y = box->min.y;
                tmpPt.v.z = box->min.z;
                mtx34_transform_point(mat, &tmpPt.v, &corners.v[3]);
                tmpPt.v.x = box->min.x;
                tmpPt.v.y = box->min.y;
                tmpPt.v.z = box->max.z;
                mtx34_transform_point(mat, &tmpPt.v, &corners.v[4]);
                tmpPt.v.x = box->min.x;
                tmpPt.v.y = box->max.y;
                tmpPt.v.z = box->max.z;
                mtx34_transform_point(mat, &tmpPt.v, &corners.v[5]);
                tmpPt.v.x = box->max.x;
                tmpPt.v.y = box->max.y;
                tmpPt.v.z = box->max.z;
                mtx34_transform_point(mat, &tmpPt.v, &corners.v[6]);
                tmpPt.v.x = box->max.x;
                tmpPt.v.y = box->min.y;
                tmpPt.v.z = box->max.z;
                mtx34_transform_point(mat, &tmpPt.v, &corners.v[7]);

                axisZ.v.x = mat->m[0][2];
                axisZ.v.y = mat->m[1][2];
                axisZ.v.z = mat->m[2][2];
                vec3_normalize(&axisZ.v);
                axisY.v.x = mat->m[0][1];
                axisY.v.y = mat->m[1][1];
                axisY.v.z = mat->m[2][1];
                vec3_normalize(&axisY.v);
                axisX.v.x = mat->m[0][0];
                axisX.v.y = mat->m[1][0];
                axisX.v.z = mat->m[2][0];
                vec3_normalize(&axisX.v);

                F5_PTR_IDX_STORE(g_coll_poly_verts, 0, Vec3f, &corners.v[0]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 1, Vec3f, &corners.v[1]);
                g_coll_behind_plane = 0;
                F5_PTR_IDX_STORE(g_coll_poly_verts, 2, Vec3f, &corners.v[2]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 3, Vec3f, &corners.v[3]);
                (*(Vec3f *)g_coll_poly_normal) = axisZ.v;
                vec3_neg(((Vec3f *)g_coll_poly_normal));
                if (coll_sphere_sweep_poly(origin, &dir.v, rayLen, radius, &hitDist, &tmpNorm.v, 0) != 0) {
                    if (hitDist < bestDist && hitDist <= rayLen) {
                        bestDist = hitDist;
                        gotHit = 1;
                        bestNorm.v = tmpNorm.v;
                        bestHitPos.v = g_coll_last_hit_pos;
                        if (bestDist == 0.0f) {
                            break;
                        }
                    }
                }
                if (g_coll_behind_plane != 0) {
                    insideCount++;
                }

                F5_PTR_IDX_STORE(g_coll_poly_verts, 0, Vec3f, &corners.v[7]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 1, Vec3f, &corners.v[6]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 2, Vec3f, &corners.v[5]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 3, Vec3f, &corners.v[4]);
                g_coll_behind_plane = 0;
                (*(Vec3f *)g_coll_poly_normal) = axisZ.v;
                if (coll_sphere_sweep_poly(origin, &dir.v, rayLen, radius, &hitDist, &tmpNorm.v, 0) != 0) {
                    if (hitDist < bestDist && hitDist <= rayLen) {
                        bestDist = hitDist;
                        gotHit = 1;
                        bestNorm.v = tmpNorm.v;
                        bestHitPos.v = g_coll_last_hit_pos;
                        if (bestDist == 0.0f) {
                            break;
                        }
                    }
                }
                if (g_coll_behind_plane != 0) {
                    insideCount++;
                }

                F5_PTR_IDX_STORE(g_coll_poly_verts, 0, Vec3f, &corners.v[3]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 1, Vec3f, &corners.v[2]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 2, Vec3f, &corners.v[6]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 3, Vec3f, &corners.v[7]);
                g_coll_behind_plane = 0;
                (*(Vec3f *)g_coll_poly_normal) = axisX.v;
                if (coll_sphere_sweep_poly(origin, &dir.v, rayLen, radius, &hitDist, &tmpNorm.v, 0) != 0) {
                    if (hitDist < bestDist && hitDist <= rayLen) {
                        bestDist = hitDist;
                        gotHit = 1;
                        bestNorm.v = tmpNorm.v;
                        bestHitPos.v = g_coll_last_hit_pos;
                        if (bestDist == 0.0f) {
                            break;
                        }
                    }
                }
                if (g_coll_behind_plane != 0) {
                    insideCount++;
                }

                F5_PTR_IDX_STORE(g_coll_poly_verts, 0, Vec3f, &corners.v[4]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 1, Vec3f, &corners.v[5]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 2, Vec3f, &corners.v[1]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 3, Vec3f, &corners.v[0]);
                g_coll_behind_plane = 0;
                (*(Vec3f *)g_coll_poly_normal) = axisX.v;
                vec3_neg(((Vec3f *)g_coll_poly_normal));
                if (coll_sphere_sweep_poly(origin, &dir.v, rayLen, radius, &hitDist, &tmpNorm.v, 0) != 0) {
                    if (hitDist < bestDist && hitDist <= rayLen) {
                        bestDist = hitDist;
                        gotHit = 1;
                        bestNorm.v = tmpNorm.v;
                        bestHitPos.v = g_coll_last_hit_pos;
                        if (bestDist == 0.0f) {
                            break;
                        }
                    }
                }
                if (g_coll_behind_plane != 0) {
                    insideCount++;
                }

                F5_PTR_IDX_STORE(g_coll_poly_verts, 0, Vec3f, &corners.v[0]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 1, Vec3f, &corners.v[3]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 2, Vec3f, &corners.v[7]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 3, Vec3f, &corners.v[4]);
                g_coll_behind_plane = 0;
                (*(Vec3f *)g_coll_poly_normal) = axisY.v;
                vec3_neg(((Vec3f *)g_coll_poly_normal));
                if (coll_sphere_sweep_poly(origin, &dir.v, rayLen, radius, &hitDist, &tmpNorm.v, 0) != 0) {
                    if (hitDist < bestDist && hitDist <= rayLen) {
                        bestDist = hitDist;
                        gotHit = 1;
                        bestNorm.v = tmpNorm.v;
                        bestHitPos.v = g_coll_last_hit_pos;
                        if (bestDist == 0.0f) {
                            break;
                        }
                    }
                }
                if (g_coll_behind_plane != 0) {
                    insideCount++;
                }

                F5_PTR_IDX_STORE(g_coll_poly_verts, 0, Vec3f, &corners.v[1]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 1, Vec3f, &corners.v[5]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 2, Vec3f, &corners.v[6]);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 3, Vec3f, &corners.v[2]);
                g_coll_behind_plane = 0;
                (*(Vec3f *)g_coll_poly_normal) = axisY.v;
                if (coll_sphere_sweep_poly(origin, &dir.v, rayLen, radius, &hitDist, &tmpNorm.v, 0) != 0) {
                    if (hitDist < bestDist && hitDist <= rayLen) {
                        bestDist = hitDist;
                        gotHit = 1;
                        bestNorm.v = tmpNorm.v;
                        bestHitPos.v = g_coll_last_hit_pos;
                        if (bestDist == 0.0f) {
                            break;
                        }
                    }
                }
                if (g_coll_behind_plane != 0) {
                    insideCount++;
                }

                if (insideCount >= 6) {
                    s32 isZero;
                    bestNorm.v = *origin;
                    bestNorm.v.x -= mat->m[3][0];
                    bestNorm.v.y -= mat->m[3][1];
                    bestNorm.v.z -= mat->m[3][2];
                    bestDist = 0.0f;
                    gotHit = 1;
                    bestHitPos.v = *origin;
                    isZero = (bestNorm.v.x == 0.0f && bestNorm.v.y == 0.0f && bestNorm.v.z == 0.0f);
                    if (isZero == 0) {
                        vec3_normalize(&bestNorm.v);
                    } else {
                        bestNorm.v.x = 0.0f;
                        bestNorm.v.z = 0.0f;
                        bestNorm.v.y = -1.0f;
                    }
                    break;
                }
            }
            box++;
        }
    }

    if (gotHit != 0) {
        if (hit != NULL) {
            hit->dist = bestDist;
            hit->frac = bestDist / rayLen;
            hit->radius = rad;
            hit->normal = bestNorm.v;
            hit->hitPos = bestHitPos.v;
        }
        return 1;
    }
    return 0;
}

static inline void coll_vec3_set(Vec3f *dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static inline void coll_vec3_cross(CollVec3f64 *a, CollVec3f64 *b, Vec3f *dst) {
    dst->x = a->y * b->z - b->y * a->z;
    dst->y = b->x * a->z - a->x * b->z;
    dst->z = a->x * b->y - b->x * a->y;
}

void coll_mesh_register(s32 mesh_id, ObjInst *actor) {

    PaddedMat34 mtx;
    union {
        Vec3f v;
        Vec3s *p[16];
    } local_vert;
    CollVec3f64 world_vert;
    CollVec3f64 edge1;
    CollVec3f64 edge2;
    CollMesh *mesh;
    u32 vert_count;
    u32 poly_count;
    LodTable *lod;
    u32 g;
    s32 flat_idx;
    s32 poly_idx;
    Part *part;

    mesh = (CollMesh *)heap_alloc(sizeof(CollMesh), 0);
    vert_count = 0;
    poly_count = 0;
    mesh->id = mesh_id;

    lod = F5_PTR_GET(F5_PTR_GET(actor->model, Model)->lod_table, LodTable);
    if (lod != NULL) {
        s32 k;
        flat_idx = 0;
        for (g = 0; g < lod->count; ) {
            while (F5_PTR_GET(lod->parts[flat_idx], Part) != NULL) {
                part = F5_PTR_GET(lod->parts[flat_idx], Part);
                for (k = 0; F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(actor->model, Model)->skip_list, SkipEntry)[k].part, Part) != NULL && F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(actor->model, Model)->skip_list, SkipEntry)[k].part, Part) != part; k++) {
                }
                if (F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(actor->model, Model)->skip_list, SkipEntry)[k].part, Part) == NULL) {
                    vert_count += part->vert_count;
                    poly_count += F5_PTR_GET(part->chunks, MeshChunk)->poly_count;
                }
                flat_idx++;
            }
            g++;
            flat_idx++;
        }
    }

    mesh->poly_count = poly_count;
    F5_PTR_SET(mesh->polys, CollPoly, (CollPoly *)heap_alloc(poly_count * sizeof(CollPoly), 0));
    mesh->vert_count = vert_count;
    F5_PTR_SET(mesh->verts, Vec3f, (Vec3f *)heap_alloc(vert_count * sizeof(Vec3f), 0));

    poly_idx = 0;
    mtx.m = actor->mat;

    coll_vec3_set(&mesh->min, 999999.0f, 999999.0f, 999999.0f);
    coll_vec3_set(&mesh->max, -999999.0f, -999999.0f, -999999.0f);

    lod = F5_PTR_GET(F5_PTR_GET(actor->model, Model)->lod_table, LodTable);
    if (lod != NULL) {
        u32 k;
        flat_idx = 0;
        for (g = 0; g < lod->count; ) {
            while (F5_PTR_GET(lod->parts[flat_idx], Part) != NULL) {
                part = F5_PTR_GET(lod->parts[flat_idx], Part);
                for (k = 0; F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(actor->model, Model)->skip_list, SkipEntry)[k].part, Part) != NULL && F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(actor->model, Model)->skip_list, SkipEntry)[k].part, Part) != part; k++) {
                }
                if (F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(actor->model, Model)->skip_list, SkipEntry)[k].part, Part) == NULL) {
                    MeshChunk *chunk;
                    if (F5_PTR_GET(part->chunks, MeshChunk) != NULL) {
                        chunk = F5_PTR_GET(part->chunks, MeshChunk);
                        do {
                            u8 *poly;
                            if (F5_PTR_GET(chunk->polys, u8) != NULL) {
                                poly = F5_PTR_GET(chunk->polys, u8);
                                for (k = 0; k < chunk->poly_count; k++) {
                                    MeshPolyHdr *poly_hdr = (MeshPolyHdr *)poly;
                                    u32 vi;
                                    u16 *indices = (u16 *)(poly + (poly_hdr->layout.half.idx_off & COLL_POLY_OFF_MASK));
                                    for (vi = 0; vi < 4; vi++) {
                                        u16 vidx;
                                        if (vi == 3 && !(poly_hdr->flags & COLL_POLY_FLAG_QUAD)) {
                                            F5_PTR_SET(F5_PTR_GET(mesh->polys, CollPoly)[poly_idx].v[3], Vec3f, NULL);
                                            break;
                                        }
                                        vidx = indices[vi];
                                        local_vert.v.x = (f32)F5_PTR_GET(part->verts, Vec3s)[vidx].x * FX_INV_256;
                                        local_vert.v.y = (f32)F5_PTR_GET(part->verts, Vec3s)[vidx].y * FX_INV_256;
                                        local_vert.v.z = (f32)F5_PTR_GET(part->verts, Vec3s)[vidx].z * FX_INV_256;
                                        mtx34_transform_point(&mtx.m, &local_vert, &world_vert);
                                        F5_PTR_GET(mesh->verts, Vec3f)[vidx] = *(Vec3f *)&world_vert;
                                        F5_PTR_SET(F5_PTR_GET(mesh->polys, CollPoly)[poly_idx].v[vi], Vec3f, &F5_PTR_GET(mesh->verts, Vec3f)[vidx]);
                                        if (world_vert.x < mesh->min.x) {
                                            mesh->min.x = world_vert.x;
                                        } else if (world_vert.x > mesh->max.x) {
                                            mesh->max.x = world_vert.x;
                                        }
                                        if (world_vert.y < mesh->min.y) {
                                            mesh->min.y = world_vert.y;
                                        } else if (world_vert.y > mesh->max.y) {
                                            mesh->max.y = world_vert.y;
                                        }
                                        if (world_vert.z < mesh->min.z) {
                                            mesh->min.z = world_vert.z;
                                        } else if (world_vert.z > mesh->max.z) {
                                            mesh->max.z = world_vert.z;
                                        }
                                    }
                                    *(Vec3f *)&edge1 = *F5_PTR_GET(F5_PTR_GET(mesh->polys, CollPoly)[poly_idx].v[1], Vec3f);
                                    edge1.x -= F5_PTR_GET(F5_PTR_GET(mesh->polys, CollPoly)[poly_idx].v[0], Vec3f)->x;
                                    edge1.y -= F5_PTR_GET(F5_PTR_GET(mesh->polys, CollPoly)[poly_idx].v[0], Vec3f)->y;
                                    edge1.z -= F5_PTR_GET(F5_PTR_GET(mesh->polys, CollPoly)[poly_idx].v[0], Vec3f)->z;
                                    *(Vec3f *)&edge2 = *F5_PTR_GET(F5_PTR_GET(mesh->polys, CollPoly)[poly_idx].v[2], Vec3f);
                                    edge2.x -= F5_PTR_GET(F5_PTR_GET(mesh->polys, CollPoly)[poly_idx].v[0], Vec3f)->x;
                                    edge2.y -= F5_PTR_GET(F5_PTR_GET(mesh->polys, CollPoly)[poly_idx].v[0], Vec3f)->y;
                                    edge2.z -= F5_PTR_GET(F5_PTR_GET(mesh->polys, CollPoly)[poly_idx].v[0], Vec3f)->z;
                                    coll_vec3_cross(&edge1, &edge2, &F5_PTR_GET(mesh->polys, CollPoly)[poly_idx].normal);
                                    vec3_normalize(&F5_PTR_GET(mesh->polys, CollPoly)[poly_idx].normal);
                                    poly_idx++;
                                    poly += (poly_hdr->layout.word >> 22) & COLL_POLY_OFF_MASK;
                                }
                            }
                            chunk = F5_PTR_GET(chunk->next, struct MeshChunk);
                        } while (chunk != NULL);
                    }
                }
                flat_idx++;
            }
            g++;
            flat_idx++;
        }
    }

    {
        F5_PTR_SET(mesh->link.next, struct CollMesh, F5_PTR_GET(g_coll_mesh_list.next, struct CollMesh));
        F5_PTR_SET(g_coll_mesh_list.next, struct CollMesh, mesh);
        g_coll_mesh_count++;
    }
}

static __inline__ s32 vec3_is_zero(Vec3f *v) {
    f32 eps = 0.00001f;
    if (fabsf(v->x) < eps && fabsf(v->y) < eps && fabsf(v->z) < eps) {
        return 1;
    }
    return 0;
}

static __inline__ void vec3_scale(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void vec3_add(Vec3f *dst, Vec3f *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

s32 coll_sphere_sweep_meshes(Vec3f *origin, Vec3f *delta, f32 radius, CollMeshHit *hit) {

    VecBuf dir;
    VecBuf tmpNorm;
    VecBuf bestNorm;
    VecBuf bbMin;
    VecBuf bbMax;
    f32 hitDist;
    s32 gotHit;
    f32 bestDist;
    f32 rayLen;
    CollMeshObj *obj;
    CollMeshObj *bestObj;
    u32 objIdx;

    if (g_coll_mesh_count == 0) {
        return 0;
    }
    if (vec3_is_zero(delta)) {
        return 0;
    }

    bestDist = 99999.0f;
    dir.v = *delta;
    rayLen = vec3_normalize(&dir.v);
    gotHit = 0;

    bbMin.v = *origin;
    bbMax.v = *origin;
    if (delta->x < 0.0f) {
        bbMin.v.x += delta->x - 0.1f;
    } else {
        bbMax.v.x += delta->x + 0.1f;
    }
    if (delta->y < 0.0f) {
        bbMin.v.y += delta->y - 0.1f;
    } else {
        bbMax.v.y += delta->y + 0.1f;
    }
    if (delta->z < 0.0f) {
        bbMin.v.z += delta->z - 0.1f;
    } else {
        bbMax.v.z += delta->z + 0.1f;
    }

    bestObj = NULL;
    obj = F5_PTR_GET(g_coll_mesh_list.next, CollMeshObj);
    for (objIdx = 0; objIdx < g_coll_mesh_count; objIdx++, obj = F5_PTR_GET(obj->next, struct CollMeshObj)) {
        if (!(bbMax.v.x < obj->min.x) && !(bbMin.v.x > obj->max.x) &&
            !(bbMax.v.y < obj->min.y) && !(bbMin.v.y > obj->max.y) &&
            !(bbMax.v.z < obj->min.z) && !(bbMin.v.z > obj->max.z)) {
            u32 fIdx;
            for (fIdx = 0; fIdx < obj->faceCount; fIdx++) {
                void *v3;
                F5_PTR_IDX_STORE(g_coll_poly_verts, 0, void, F5_PTR_GET(F5_PTR_GET(obj->faces, CollMeshFace)[fIdx].verts[0], void));
                F5_PTR_IDX_STORE(g_coll_poly_verts, 1, void, F5_PTR_GET(F5_PTR_GET(obj->faces, CollMeshFace)[fIdx].verts[1], void));
                F5_PTR_IDX_STORE(g_coll_poly_verts, 2, void, F5_PTR_GET(F5_PTR_GET(obj->faces, CollMeshFace)[fIdx].verts[2], void));
                v3 = F5_PTR_GET(F5_PTR_GET(obj->faces, CollMeshFace)[fIdx].verts[3], void);
                F5_PTR_IDX_STORE(g_coll_poly_verts, 3, void, v3);
                if (v3 == NULL) {
                    g_coll_poly_vert_count = 3;
                } else {
                    g_coll_poly_vert_count = 4;
                }
                {
                    Vec3f *n;
                    *(s32 *)&((Vec3f *)g_coll_poly_normal)->x = *(s32 *)&F5_PTR_GET(obj->faces, CollMeshFace)[fIdx].normal.x;
                    n = &F5_PTR_GET(obj->faces, CollMeshFace)[fIdx].normal;
                    *(s32 *)&((Vec3f *)g_coll_poly_normal)->y = *(s32 *)&n->y;
                    *(s32 *)&((Vec3f *)g_coll_poly_normal)->z = *(s32 *)&n->z;
                }
                g_coll_behind_plane = 0;
                if (coll_sphere_sweep_poly(origin, &dir.v, rayLen, radius, &hitDist, &tmpNorm.v, 0) != 0) {
                    if (hitDist < bestDist && hitDist <= rayLen) {
                        bestDist = hitDist;
                        gotHit = 1;
                        bestNorm.v = tmpNorm.v;
                        bestObj = obj;
                        if (bestDist == 0.0f) {
                            goto done;
                        }
                    }
                }
            }
        }
    }

done:
    if (gotHit != 0) {
        if (hit != NULL) {
            f32 frac;
            f32 vol;
            hit->dist = bestDist;
            frac = bestDist / rayLen;
            hit->frac = frac;
            hit->normal = bestNorm.v;
            vol = fabsf(bestObj->max.x - bestObj->min.x) *
                  fabsf(bestObj->max.y - bestObj->min.y) *
                  fabsf(bestObj->max.z - bestObj->min.z);
            hit->type = 4;
            hit->hit_sub_id = INVALID_IDX_U16;
            hit->objId = bestObj->id;
            hit->volume = vol;
            hit->hitPos = *delta;
            vec3_scale(&hit->hitPos, frac);
            vec3_add(&hit->hitPos, origin);
        }
        return 1;
    }

    return 0;
}

f32 coll_ray_vs_model_sphere_t(CollObjRef *inst, Vec3f *origin, Vec3f *dir) {

    CollSphere *s = hob_inst_ray_sphere_test(inst, F5_PTR_GET(inst->model, CollModelBounds)->bounds_data, origin, dir);

    if (s != NULL) {
        f32 dx = s->x - origin->x;
        f32 dy = s->y - origin->y;
        f32 dz = s->z - origin->z;
        f32 b = dx * dir->x + dy * dir->y + dz * dir->z;
        f32 d2 = dx * dx + dy * dy + dz * dz;
        f32 b2 = b * b;
        f32 v2 = dir->x * dir->x + dir->y * dir->y + dir->z * dir->z;
        d2 = (s->r2 - d2) + b2 / v2;
        v2 = sqrtf(v2);
        b = b / v2 - sqrtf(d2);
        return b / v2;
    }
    return -1.0f;
}

void coll_model_world_center_get(CollCenterInst *inst, Vec3f *out_center) {

    mtx34_transform_point(&inst->mat, &F5_PTR_GET(inst->model, CollModelCenter)->center, out_center);
}

s32 coll_sphere_sweep_plane(Vec3f *origin, Vec3f *dir, f32 max_t, f32 radius, Vec3f *normal, Vec3f *plane_pt, f32 *out_t) {
    f32 nx = normal->x;
    f32 ny = normal->y;
    f32 nz = normal->z;
    f32 dist;
    f32 denom;

    dist = nx * (origin->x - plane_pt->x) + ny * (origin->y - plane_pt->y) + nz * (origin->z - plane_pt->z);
    if (dist < -0.04f) {
        g_coll_behind_plane = 1;
        return 0;
    }
    dist -= radius;
    if (dist > max_t) {
        return 0;
    }
    if (dist < -0.01f) {
        *out_t = 0.0f;
        return 1;
    }
    denom = -(nx * dir->x + ny * dir->y + nz * dir->z);
    if (denom <= 0.0f) {
        return 0;
    }
    if (denom * max_t < dist) {
        return 0;
    }
    *out_t = dist / denom;
    *out_t = (*out_t < 0.0f) ? 0.0f : *out_t;
    *out_t = (*out_t > max_t) ? max_t : *out_t;
    return 1;
}

void coll_mesh_list_init(void) {

    g_coll_mesh_count = 0;
    F5_PTR_SET(g_coll_mesh_list.next, struct CollMesh, NULL);
}

void coll_mesh_list_clear(void) {

    CollMesh *next_mesh;
    CollMesh *cur;
    CollPoly *polys;
    Vec3f *verts;

    if (g_coll_mesh_count != 0) {
        cur = F5_PTR_GET(g_coll_mesh_list.next, CollMesh);
        if (cur != NULL) {
            do {
                polys = F5_PTR_GET(cur->polys, CollPoly);
                next_mesh = F5_PTR_GET(cur->link.next, struct CollMesh);
                if (polys != NULL) {
                    heap_free(polys);
                }
                verts = F5_PTR_GET(cur->verts, Vec3f);
                if (verts != NULL) {
                    heap_free(verts);
                }
                heap_free(cur);
                cur = next_mesh;
            } while (cur != NULL);
        }
        g_coll_mesh_count = 0;
        F5_PTR_SET(g_coll_mesh_list.next, struct CollMesh, NULL);
    }
}

void coll_mesh_remove_by_id(s32 mesh_id) {

    CollMeshNode *cur;
    CollMeshNode *prev;
    if (g_coll_mesh_count != 0 && mesh_id != INVALID_IDX_U16) {
        cur = F5_PTR_GET(g_coll_mesh_list.next, CollMeshNode);
        prev = NULL;
        while (cur != NULL) {
            if (cur->id == mesh_id) {
                if (prev != NULL) {
                    F5_PTR_SET(prev->next, struct CollMeshNode, F5_PTR_GET(cur->next, struct CollMeshNode));
                } else {
                    F5_PTR_SET(g_coll_mesh_list.next, struct CollMesh, (CollMesh *)F5_PTR_GET(cur->next, struct CollMeshNode));
                }
                heap_free(cur);
                g_coll_mesh_count--;
                break;
            }
            prev = cur;
            cur = F5_PTR_GET(cur->next, struct CollMeshNode);
        }
    }
}
