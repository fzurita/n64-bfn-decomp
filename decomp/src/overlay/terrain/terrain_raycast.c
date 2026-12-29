/* Merged Pure-C TU: overlay/terrain/terrain_tex (6 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

typedef enum RayCellEntryEdge {
    RAY_CELL_EDGE_NEG_Z = 0,
    RAY_CELL_EDGE_POS_X = 1,
    RAY_CELL_EDGE_POS_Z = 2,
    RAY_CELL_EDGE_NEG_X = 3
} RayCellEntryEdge;

enum {
    RAYCAST_SCRIPT_FLAG_COUNT     = 0x80,
    RAYCAST_SCRIPT_FLAG_MAX_IDX   = 0x7F,
    RAYCAST_SCRIPT_FLAG_BIT_MASK  = 0x1F,
    RAYCAST_SCRIPT_FLAG_WORD_MASK = 3,
    RAYCAST_SCRIPT_FLAG_ID_MASK   = 0x7F,
    RAYCAST_OBJ_FLAG_ACTIVE       = 1,
    WATER_WAVE_LUT_MASK           = 0xFF,
    TERRAIN_CELL_OBJ_ID_MASK      = 0xFFF,
    TERRAIN_CELL_MASK_POS_Z       = 0x1000,
    TERRAIN_CELL_MASK_NEG_X       = 0x2000,
    TERRAIN_CELL_MASK_NEG_Z       = 0x4000,
    TERRAIN_CELL_MASK_POS_X       = 0x8000,
    RAY_FLAG_HIT_POS              = 0x001,
    RAY_FLAG_HIT_NORMAL           = 0x002,
    RAY_FLAG_NORM_UNIT            = 0x004,
    RAY_FLAG_HIT_DIST             = 0x008,
    RAY_FLAG_HIT_VOLUME           = 0x010,
    RAY_FLAG_STATIC_ONLY          = 0x040,
    RAY_FLAG_TEST_WATER           = 0x400
};

typedef struct {
    u16 width;
    u16 height;
    u8 pad04[0x10];
    f32 origin_y;
    u8 pad18[0x04];
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    u8 pad28[0x28];
    F5_PTR_CELL(s8) heights;
} TerrainMap;
typedef struct {
    F5_PTR_CELL(TerrainMap) map;
    u8 pad04[0x04];
    f32 inv_scale_x;
    u8 pad0C[0x04];
    f32 inv_scale_z;
    f32 offset_x;
    u8 pad18[0x04];
    f32 offset_z;
} TerrainGlobals;
typedef struct {
    u8 pad00[0x04];
    f32 x;
    f32 y;
    f32 z;
    f32 nx;
    f32 ny;
    f32 nz;
} TerrainHit;
typedef struct {
    u8 r, g, b, a;
} Color32;
typedef struct {
    s16 minX;
    s16 maxX;
} WaterSpan;
typedef struct {
    f32 baseH;
    f32 amp0;
    f32 amp1;
    s32 scroll_u_speed;
    s32 scroll_v_speed;
    F5_PTR_CELL(u16) rowOffs;
    F5_PTR_CELL(WaterSpan) spans;
} WaterInfo;
typedef struct {
    u16 width;
    u16 height;
    u8 pad04[0x18];
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    u8 pad28[0x28];
    F5_PTR_CELL(s8) heightMap;
    u8 pad54[0x0C];
    F5_PTR_CELL(WaterInfo) water;
} TerrainInfo;
typedef struct {
    F5_PTR_CELL(TerrainInfo) info;
    f32 flags;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    f32 offX;
    f32 offset_y;
    f32 offZ;
} TerrainWaterQueryGlobals;
typedef struct {
    f32 x, y, z;
} Vec3;
typedef struct {
    s16 type;
    Vec3 pos;
    Vec3 norm;
} HitInfo;
typedef struct {
    Vec3 v;
    u8 pad[0x34];
} VecPad;
typedef struct {
    F5_PTR_CELL(TerrainInfo) info;
    F5_PTR_CELL(u16) cellLists;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    f32 offX;
    f32 offset_y;
    f32 offZ;
} TerrainCellRayGlobals;
typedef struct {
    u8 pad00[0x16];
    u8 flags;
    u8 cond_flag;
    u8 pad18[0x04];
} SceneObj;
typedef struct {
    Vec3 center;
    f32 halfExt[3];
    Vec3 axis[3];
} Obb;
typedef struct {
    s16 type;
    s16 objId;
    Vec3 pos;
    Vec3 norm;
    f32 t;
    f32 dist;
    f32 vol;
} RayHit;
typedef struct {
    u8 pad0[0x10];
    Vec3f normal;
    f32 t;
} TerrainQuadRayHit;
typedef struct {
    u16 cell_list_off;
    s8 min_y;
    u8 pad03[0x11];
} TerrainTile;
typedef struct {
    u16 hm_size;
    u16 pad02;
    u16 width;
    u16 height;
    u8 pad08[0x48];
    F5_PTR_CELL(s8) heightmap;
    F5_PTR_CELL(TerrainTile) tiles;
} TerrainData;
typedef struct {
    F5_PTR_CELL(TerrainData) data;
    u32 pad04;
    Vec3f scale;
    Vec3f offset;
} TerrainState;
typedef struct {
    u8 pad00[0x16];
    u8 flags;
    u8 cond_flag;
    u8 pad18[0x04];
} ObbActorRec;
typedef struct {
    Vec3f center;
    f32 halfExt[3];
    Vec3f axes[3];
} ActorObbBox;
typedef struct {
    s16 hit_type;
    s16 actor_id;
    Vec3f pos;
    Vec3f normal;
    f32 distT;
    f32 distLen;
    f32 vol;
} ActorObbRayHit;

extern u8 g_has_water;
extern u8 g_is_low_ram_4mb;
extern F5_PTR_CELL(Color32) g_hmap_water_buf_a;
extern s32 g_hmap_vtx_stride;
extern F5_PTR_CELL(Color32) g_hmap_ring_ptr;
extern s32 g_hmap_vtx_plane_size;
extern s32 g_hmap_ring_wrap_row;
extern s32 g_hmap_cam_tile_x;
extern s32 g_hmap_cam_tile_z;
extern F5_PTR_CELL(s8) g_water_wave_lut;
extern f32 g_water_scroll_u;
extern f32 g_water_scroll_v;
extern F5_PTR_CELL(s8) g_raycast_heights;
extern s32 g_raycast_hmap_stride;
extern u32 g_script_flags[];
extern u8 g_has_heightmap_terrain;

extern s32 ai_difficulty_to_index(s32);
extern s32 static_obj_raycast(Vec3f *origin, Vec3f *direction, s32 hit, f32 max_distance);

extern u32 g_terrain_state[];
extern F5Ptr32 g_actor_entries;
extern s32 ray_sphere_intersect(void *, void *, void *);
extern u32 static_obj_get_cached_obbs(s32, void *);

f32 terrain_get_height_raw(f32 world_x, f32 world_z, TerrainHit *out_hit) {

    f32 x = (world_x + ((TerrainGlobals *)g_terrain_state)->offset_x) * ((TerrainGlobals *)g_terrain_state)->inv_scale_x;
    f32 z = (world_z + ((TerrainGlobals *)g_terrain_state)->offset_z) * ((TerrainGlobals *)g_terrain_state)->inv_scale_z;
    s32 stride;
    s32 ix, iz;
    f32 fx, fz;
    s8 *p;
    f32 base, dh;

    if (x < 0.0f) {
        x = 0.0f;
    } else if (x > (f32)(F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->map, TerrainMap)->width * 4)) {
        x = (f32)(F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->map, TerrainMap)->width * 4);
    }

    if (z < 0.0f) {
        z = 0.0f;
    } else if (z > (f32)(F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->map, TerrainMap)->height * 4)) {
        z = (f32)(F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->map, TerrainMap)->height * 4);
    }

    z *= 0.25f;
    x *= 0.25f;
    stride = F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->map, TerrainMap)->width + 1;
    iz = (s32)z;
    ix = (s32)x;
    fx = x - (f32)ix;
    fz = z - (f32)iz;
    p = F5_PTR_GET(F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->map, TerrainMap)->heights, s8) + (ix + iz * stride);

    if (fx - fz >= 0.0f) {
        f32 t;
        base = (f32)p[1];
        x = (f32)p[0] - base;
        do {
            t = (1.0f - fx) * x;
        } while (0);
        z = base - (f32)p[stride + 1];
        dh = t - fz * z;
    } else {
        s8 *p2 = p + stride;
        f32 t;
        base = (f32)p2[0];
        z = (f32)p[0] - base;
        do {
            t = (1.0f - fz) * z;
        } while (0);
        x = base - (f32)p2[1];
        dh = t - fx * x;
    }

    do {
        fz = dh + base;
    } while (0);
    fx = F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->map, TerrainMap)->scale_y;
    fz = fz * fx + F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->map, TerrainMap)->origin_y;

    if (out_hit != NULL) {
        f32 scale_z = F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->map, TerrainMap)->scale_z;
        f32 scale_x;
        x *= fx * scale_z;
        scale_x = F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->map, TerrainMap)->scale_x;
        z *= fx * scale_x;
        fx = scale_x * 4.0f * scale_z;
        scale_z = 1.0f / sqrtf(x * x + fx * fx + z * z);
        out_hit->x = world_x;
        out_hit->y = fz;
        out_hit->z = world_z;
        out_hit->nx = x * scale_z;
        out_hit->ny = fx * scale_z;
        out_hit->nz = z * scale_z;
    }

    return fz;
}

static inline void vec3_set(Vec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void vec3_normalize(Vec3 *v) {
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static inline s32 floor_to_int(f32 x) {
    s32 neg = 0;
    if (!(x >= 0.0f)) {
        neg = 1;
    }
    return (s32)x - neg;
}

f32 terrain_get_height_with_water(f32 world_x, f32 world_z, HitInfo *out_hit) {

    f32 dTerr[16];
    f32 dWat[16];
    f32 gx, gz;
    f32 maxX, maxZ;
    s32 ix, iz;
    s32 upperTri;
    f32 baseOff;
    s32 hasWater;
    f32 h00, watH00, h11, hMid;
    f32 result;
    f32 scaleY;

    gx = (world_x + ((TerrainWaterQueryGlobals *)g_terrain_state)->offX) * ((TerrainWaterQueryGlobals *)g_terrain_state)->scaleX * 0.25f;
    gz = (world_z + ((TerrainWaterQueryGlobals *)g_terrain_state)->offZ) * ((TerrainWaterQueryGlobals *)g_terrain_state)->scaleZ * 0.25f;

    maxX = (f32)F5_PTR_GET(((TerrainWaterQueryGlobals *)g_terrain_state)->info, TerrainInfo)->width - 0.001f;
    if (gx < 0.0f) {
        gx = 0.0f;
    } else if (gx > maxX) {
        gx = maxX;
    }

    maxZ = (f32)F5_PTR_GET(((TerrainWaterQueryGlobals *)g_terrain_state)->info, TerrainInfo)->height - 0.001f;
    if (gz < 0.0f) {
        gz = 0.0f;
    } else if (gz > maxZ) {
        gz = maxZ;
    }

    ix = floor_to_int(gx);
    iz = floor_to_int(gz);
    upperTri = ((gx - (f32)ix) > (gz - (f32)iz)) ? 1 : 0;

    baseOff = 0.0f;
    hasWater = g_has_water != 0;
    g_raycast_hmap_stride = F5_PTR_GET(((TerrainWaterQueryGlobals *)g_terrain_state)->info, TerrainInfo)->width + 1;
    F5_PTR_SET(g_raycast_heights, s8, F5_PTR_GET(F5_PTR_GET(((TerrainWaterQueryGlobals *)g_terrain_state)->info, TerrainInfo)->heightMap, s8) + (ix + iz * g_raycast_hmap_stride));

    if (hasWater) {
        WaterInfo *w = F5_PTR_GET(F5_PTR_GET(((TerrainWaterQueryGlobals *)g_terrain_state)->info, TerrainInfo)->water, WaterInfo);
        u16 *rowOffs = F5_PTR_GET(w->rowOffs, u16);
        s32 count = rowOffs[iz + 1] - rowOffs[iz];
        WaterSpan *spans = F5_PTR_GET(w->spans, WaterSpan);
        s32 i;
        for (i = 0; i < count; i++) {
            if (spans[rowOffs[iz] + i].maxX >= ix) {
                break;
            }
        }
        if (i == count || ix < spans[rowOffs[iz] + i].minX) {
            hasWater = 0;
        } else {
            s32 phase_u = (s32)g_water_scroll_u;
            s32 phase_v = (s32)g_water_scroll_v;
            WaterInfo *w2 = F5_PTR_GET(F5_PTR_GET(((TerrainWaterQueryGlobals *)g_terrain_state)->info, TerrainInfo)->water, WaterInfo);
            f32 amp_u = w2->amp0 * FX_INV_128;
            f32 amp_v = w2->amp1 * FX_INV_128;
            Color32 *c0;
            Color32 *c1;
            Color32 *c0b;
            Color32 *c1b;
            s32 row;

            if (g_is_low_ram_4mb != 0) {
                s32 stride = g_hmap_vtx_stride;
                s32 q = stride / 4;
                s32 e0 = g_hmap_ring_wrap_row;
                s32 half = q / 2;
                s32 wrap = ((e0 + half) % q) * 4 + 3;
                s32 col;
                {
                    s32 iz3 = iz - 3;
                    row = iz3 - (g_hmap_cam_tile_z + half) * 4;
                }
                col = ix - (g_hmap_cam_tile_x - half) * 4;
                if (row > 0 || row < -stride) {
                    row = 0;
                }
                c0 = F5_PTR_GET(g_hmap_ring_ptr, Color32) + (g_hmap_vtx_plane_size * 2 + col - row * g_hmap_vtx_stride);
                c1 = c0 - g_hmap_vtx_stride;
                if (wrap + row < 0) {
                    c0 -= g_hmap_vtx_stride * g_hmap_vtx_stride;
                }
                {
                    s32 wrap1 = wrap + 1;
                    if (wrap1 + row < 0) {
                        c1 -= g_hmap_vtx_stride * g_hmap_vtx_stride;
                    }
                }
            } else {
                row = F5_PTR_GET(((TerrainWaterQueryGlobals *)g_terrain_state)->info, TerrainInfo)->height - iz;
                c0 = F5_PTR_GET(g_hmap_water_buf_a, Color32) + (ix + row * g_hmap_vtx_stride);
                c1 = c0 - g_hmap_vtx_stride;
            }
            {
                s32 dc = g_hmap_vtx_plane_size;
                f32 w00a = amp_u * F5_PTR_GET(g_water_wave_lut, s8)[(c0[0].a + phase_u) & WATER_WAVE_LUT_MASK];
                f32 w11a;
                f32 w00b;
                s8 s00b;
                c0b = (Color32 *)((u32)(dc << 2) + (u32)c0);
                s00b = F5_PTR_GET(g_water_wave_lut, s8)[(c0b[0].a + phase_v) & WATER_WAVE_LUT_MASK];
                w11a = amp_u * F5_PTR_GET(g_water_wave_lut, s8)[(c1[1].a + phase_u) & WATER_WAVE_LUT_MASK];
                c1b = (Color32 *)((u32)(dc << 2) + (u32)c1);
                w00b = amp_v * s00b;
                h11 = w11a + amp_v * F5_PTR_GET(g_water_wave_lut, s8)[(c1b[1].a + phase_v) & WATER_WAVE_LUT_MASK];
                watH00 = w00a + w00b;
            }
            if (upperTri) {
                hMid = amp_u * F5_PTR_GET(g_water_wave_lut, s8)[(c0[1].a + phase_u) & WATER_WAVE_LUT_MASK] + amp_v * F5_PTR_GET(g_water_wave_lut, s8)[(c0b[1].a + phase_v) & WATER_WAVE_LUT_MASK];
                dWat[0] = hMid - watH00;
                dWat[1] = h11 - hMid;
            } else {
                hMid = amp_u * F5_PTR_GET(g_water_wave_lut, s8)[(c1[0].a + phase_u) & WATER_WAVE_LUT_MASK] + amp_v * F5_PTR_GET(g_water_wave_lut, s8)[(c1b[0].a + phase_v) & WATER_WAVE_LUT_MASK];
                dWat[0] = h11 - hMid;
                dWat[1] = hMid - watH00;
            }
        }
    }

    {
        s8 *r0 = F5_PTR_GET(g_raycast_heights, s8);
        s8 *r1 = (s8 *)((u32)g_raycast_hmap_stride + (u32)r0);
        h00 = r0[0];
        h11 = r1[1];
        if (upperTri) {
            hMid = r0[1];
            dTerr[0] = hMid - h00;
            dTerr[1] = h11 - hMid;
        } else {
            hMid = r1[0];
            dTerr[0] = h11 - hMid;
            dTerr[1] = hMid - h00;
        }
    }

    if (hasWater && ((F5_PTR_GET(F5_PTR_GET(((TerrainWaterQueryGlobals *)g_terrain_state)->info, TerrainInfo)->water, WaterInfo)->baseH + watH00) - h00 < (dTerr[0] - dWat[0]) * (gx - (f32)ix) + (dTerr[1] - dWat[1]) * (gz - (f32)iz))) {
        baseOff = F5_PTR_GET(F5_PTR_GET(((TerrainWaterQueryGlobals *)g_terrain_state)->info, TerrainInfo)->water, WaterInfo)->baseH;
        h00 = watH00;
        dTerr[0] = dWat[0];
        dTerr[1] = dWat[1];
    } else {
        hasWater = 0;
    }

    scaleY = F5_PTR_GET(((TerrainWaterQueryGlobals *)g_terrain_state)->info, TerrainInfo)->scale_y;
    result = (baseOff + (dTerr[0] * (gx - (f32)ix) + dTerr[1] * (gz - (f32)iz) + h00)) * scaleY;

    if (out_hit != NULL) {
        TerrainInfo *info;
        f32 scale_x, scale_z;
        out_hit->type = hasWater ? SURFACE_WATER : SURFACE_TERRAIN;
        info = F5_PTR_GET(((TerrainWaterQueryGlobals *)g_terrain_state)->info, TerrainInfo);
        scale_x = info->scale_x;
        scale_z = info->scale_z;
        vec3_set(&out_hit->pos, world_x, result, world_z);
        vec3_set(&out_hit->norm, -scaleY * scale_x * dTerr[0], scale_x * 4.0f * scale_z, -scale_x * scaleY * dTerr[1]);
        vec3_normalize(&out_hit->norm);
    }
    return result;
}

static __inline__ s32 floor_to_int_u2(f32 x) {
    s32 neg = 0;
    if (!(x >= 0.0f)) {
        neg = 1;
    }
    return (s32)x - neg;
}

static __inline__ void vec3_copy(Vec3 *dst, Vec3 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void vec3_neg(Vec3 *dst, Vec3 *src) {
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
}

static __inline__ void vec3_madd(Vec3 *dst, Vec3 *a, Vec3 *b, f32 s) {
    dst->x = a->x + s * b->x;
    dst->y = a->y + s * b->y;
    dst->z = a->z + s * b->z;
}

static __inline__ void vec3_sub(Vec3 *dst, Vec3 *a, Vec3 *b) {
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ f32 vec3_dot(Vec3 *a, Vec3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ f32 vec3_len(Vec3 *v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void vec3_normalize_u2(Vec3 *v) {
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static __inline__ s32 check_flag(u32 id) {
    if (id >= 1 && id < RAYCAST_SCRIPT_FLAG_COUNT) {
        u32 *p = &g_script_flags[(id >> 5) & RAYCAST_SCRIPT_FLAG_WORD_MASK];
        u32 bit = 1U << (id & RAYCAST_SCRIPT_FLAG_BIT_MASK);
        return (*p & bit) != 0;
    }
    return ai_difficulty_to_index(id - RAYCAST_SCRIPT_FLAG_COUNT);
}

static __inline__ s32 clip_axis(f32 numer, f32 denom, f32 ext, f32 *tMin, f32 *tMax, s32 *hitFace, s32 k) {
    if (denom == 0.0f) {
        return (numer <= ext && -ext <= numer);
    } else {
        f32 t_pos = (ext - numer) / denom;
        if (denom < 0.0f) {
            if (*tMax < t_pos) {
                return 0;
            } else {
                f32 t_neg;
                if (*tMin < t_pos) {
                    *tMin = t_pos;
                    *hitFace = k + 1;
                }
                t_neg = (-ext - numer) / denom;
                if (t_neg < *tMin) {
                    return 0;
                } else {
                    if (t_neg < *tMax) {
                        *tMax = t_neg;
                    }
                    return 1;
                }
            }
        } else {
            if (t_pos < *tMin) {
                return 0;
            } else {
                f32 t_neg;
                if (t_pos < *tMax) {
                    *tMax = t_pos;
                }
                t_neg = (-ext - numer) / denom;
                if (*tMax < t_neg) {
                    return 0;
                } else {
                    if (*tMin < t_neg) {
                        *tMin = t_neg;
                        *hitFace = -(k + 1);
                    }
                    return 1;
                }
            }
        }
    }
}

s32 terrain_raycast_cell_actors(Vec3 *origin, Vec3 *dir, s32 cell_count, u16 *cell_list, u16 *cell_masks, s32 has_terrain_hit, RayHit *out_hit, u16 flags) {

    VecPad diff;
    VecPad delta;
    Obb *obbs;
    Obb *obb;
    s32 bestObbIdx;
    s32 mask;
    u16 bestObjId;
    s32 hitObj;
    s32 bestFace;
    s32 i, j, k;
    s32 hitFace;
    s32 nObbs;
    s32 objId;
    f32 tMin = 0.0f;
    f32 tMax;

    if (has_terrain_hit != 0) {
        tMax = out_hit->t;
    } else {
        tMax = 1.0f;
    }

    mask = 0;
    hitObj = 0;

    for (i = 0; i < cell_count; i++) {
        u16 cell = cell_list[i];
        if (cell != 0) {
            s32 idx;
            for (idx = 1; idx <= F5_PTR_GET(((TerrainCellRayGlobals *)g_terrain_state)->cellLists, u16)[cell]; idx++) {
                u16 entry = F5_PTR_GET(((TerrainCellRayGlobals *)g_terrain_state)->cellLists, u16)[cell + idx];
                SceneObj *obj = &F5_PTR(SceneObj, g_actor_entries)[entry & TERRAIN_CELL_OBJ_ID_MASK];
                if (!(entry & mask)) {
                    if (!((obj->flags ^ RAYCAST_OBJ_FLAG_ACTIVE) & RAYCAST_OBJ_FLAG_ACTIVE)) {
                        if (obj->cond_flag == 0 || !check_flag(obj->cond_flag)) {
                            if (ray_sphere_intersect(obj, origin, dir) != 0) {
                                objId = entry & TERRAIN_CELL_OBJ_ID_MASK;
                                nObbs = static_obj_get_cached_obbs(objId, &obbs);
                                obb = obbs;
                                for (j = 0; j < nObbs; j++, obb++) {
                                    f32 savedTMax = tMax;
                                    hitFace = 0;
                                    vec3_sub(&diff.v, origin, &obb->center);

                                    for (k = 0; k < 3; k++) {
                                        Vec3 *ax = &obb->axis[k];
                                        f32 ext = obb->halfExt[k];
                                        f32 numer = vec3_dot(ax, &diff.v);
                                        f32 denom = vec3_dot(ax, dir);

                                        {
                                            s32 ok = clip_axis(numer, denom, ext, &tMin, &tMax, &hitFace, k);
                                            u32 reg_guard = (u32)ok ^ 3U;
                                            if (!ok) {
                                                break;
                                            }
                                            if ((reg_guard << 1) & 1U) {
                                                out_hit->type = (s16)reg_guard;
                                            }
                                        }
                                    }
                                    tMax = savedTMax;
                                    if (k == 3) {
                                        tMax = tMin;
                                        hitObj = 1;
                                        bestObbIdx = j;
                                        bestObjId = objId;
                                        bestFace = hitFace;
                                    }
                                    tMin = 0.0f;
                                }
                            }
                        }
                    }
                }
            }
            mask = cell_masks[i];
        }
    }

    if (has_terrain_hit != 0 || hitObj != 0) {
        out_hit->t = tMax;
        if (flags & RAY_FLAG_HIT_POS) {
            vec3_madd(&out_hit->pos, origin, dir, tMax);
        }
        if (hitObj != 0) {
            out_hit->type = 2;
            out_hit->objId = bestObjId;
            static_obj_get_cached_obbs(bestObjId, &obbs);
            obb = &obbs[bestObbIdx];
            if (flags & RAY_FLAG_HIT_NORMAL) {
                if (bestFace == 0) {
                    vec3_copy(&out_hit->norm, dir);
                    if (flags & RAY_FLAG_NORM_UNIT) {
                        vec3_normalize_u2(&out_hit->norm);
                    }
                } else if (bestFace > 0) {
                    k = bestFace - 1;
                    vec3_copy(&out_hit->norm, &obb->axis[k]);
                } else {
                    k = ~bestFace;
                    vec3_neg(&out_hit->norm, &obb->axis[k]);
                }
            }
            if (flags & RAY_FLAG_HIT_VOLUME) {
                out_hit->vol = obb->halfExt[0] * 8.0f * obb->halfExt[1] * obb->halfExt[2];
            }
        } else {
            out_hit->type = SURFACE_TERRAIN;
            if ((flags & RAY_FLAG_TEST_WATER) && g_has_water != 0) {
                f32 gx = (out_hit->pos.x + ((TerrainCellRayGlobals *)g_terrain_state)->offX) * ((TerrainCellRayGlobals *)g_terrain_state)->scaleX * 0.25f;
                s32 ix = floor_to_int_u2(gx);
                f32 gz = (out_hit->pos.z + ((TerrainCellRayGlobals *)g_terrain_state)->offZ) * ((TerrainCellRayGlobals *)g_terrain_state)->scaleZ * 0.25f;
                s32 iz = floor_to_int_u2(gz);
                WaterInfo *w = F5_PTR_GET(F5_PTR_GET(((TerrainCellRayGlobals *)g_terrain_state)->info, TerrainInfo)->water, WaterInfo);
                u16 *rowOffs = F5_PTR_GET(w->rowOffs, u16);
                s32 count = rowOffs[iz + 1] - rowOffs[iz];
                WaterSpan *spans = F5_PTR_GET(w->spans, WaterSpan);
                s32 idx;
                for (idx = 0; idx < count; idx++) {
                    if (spans[rowOffs[iz] + idx].maxX >= ix) {
                        break;
                    }
                }
                if (idx != count && ix >= spans[rowOffs[iz] + idx].minX) {
                    if (dir->y != 0.0f) {
                        f32 tw = (F5_PTR_GET(F5_PTR_GET(((TerrainCellRayGlobals *)g_terrain_state)->info, TerrainInfo)->water, WaterInfo)->baseH * F5_PTR_GET(((TerrainCellRayGlobals *)g_terrain_state)->info, TerrainInfo)->scale_y - origin->y) / dir->y;
                        if (tw > 0.0f && tw < out_hit->t) {
                            out_hit->t = tw;
                            out_hit->norm.z = 0.0f;
                            out_hit->norm.x = 0.0f;
                            vec3_madd(&out_hit->pos, origin, dir, tw);
                            out_hit->type = SURFACE_WATER;
                        }
                    }
                }
            }
            if (flags & RAY_FLAG_HIT_NORMAL) {
                out_hit->norm.x *= F5_PTR_GET(((TerrainCellRayGlobals *)g_terrain_state)->info, TerrainInfo)->scale_y * F5_PTR_GET(((TerrainCellRayGlobals *)g_terrain_state)->info, TerrainInfo)->scale_z;
                out_hit->norm.y = F5_PTR_GET(((TerrainCellRayGlobals *)g_terrain_state)->info, TerrainInfo)->scale_x * 16.0f * F5_PTR_GET(((TerrainCellRayGlobals *)g_terrain_state)->info, TerrainInfo)->scale_z;
                out_hit->norm.z *= F5_PTR_GET(((TerrainCellRayGlobals *)g_terrain_state)->info, TerrainInfo)->scale_x * F5_PTR_GET(((TerrainCellRayGlobals *)g_terrain_state)->info, TerrainInfo)->scale_y;
                if (flags & RAY_FLAG_NORM_UNIT) {
                    vec3_normalize_u2(&out_hit->norm);
                }
            }
            if (out_hit->t < 0.0f) {
                out_hit->t = 0.0f;
            }
        }
        if (flags & RAY_FLAG_HIT_DIST) {
            vec3_sub(&delta.v, &out_hit->pos, origin);
            out_hit->dist = vec3_len(&delta.v);
        }
    } else {
        out_hit->type = 0;
    }

    return (has_terrain_hit != 0 || hitObj != 0);
}

static __inline__ s32 test_edge_x(Vec3f *orig, Vec3f *dir, f32 exit_t, f32 exit_y, f32 x0, f32 ha, f32 hb) {
    return (ha + (hb - ha) * 4.0f * ((orig->x - x0) + dir->x * exit_t)) <= exit_y;
}

static __inline__ s32 test_edge_z(Vec3f *orig, Vec3f *dir, f32 exit_t, f32 exit_y, f32 z0, f32 ha, f32 hb) {
    return (ha + (hb - ha) * 4.0f * ((orig->z - z0) + dir->z * exit_t)) <= exit_y;
}

static __inline__ s32 test_diag(Vec3f *orig, Vec3f *dir, f32 x0, f32 z0, f32 h00, f32 h11) {
    if (dir->z != dir->x) {
        f32 d;
        if (fabsf(dir->z) > fabsf(dir->x)) {
            f32 slope = (h11 - h00) * 4.0f;
            f32 oz = orig->z - z0;
            d = (dir->z - dir->x) * ((orig->y - h00) - slope * oz)
                - (slope * dir->z - dir->y) * ((orig->x - x0) - oz);
        } else {
            f32 slope = (h11 - h00) * 4.0f;
            f32 ox = orig->x - x0;
            d = (dir->z - dir->x) * ((orig->y - h00) - slope * ox)
                - (slope * dir->x - dir->y) * (ox - (orig->z - z0));
        }
        if (dir->x < dir->z) {
            return d >= 0.0f;
        } else {
            return d <= 0.0f;
        }
    }
    return 0;
}

static __inline__ f32 calc_tri_hit(Vec3f *orig, Vec3f *dir, f32 x0, f32 z0, f32 h00, f32 nx, f32 nz, Vec3f *out_norm) {
    f32 num, den;
    out_norm->x = nx;
    out_norm->y = 1.0f;
    out_norm->z = nz;
    num = nx * (x0 - orig->x) + (h00 - orig->y) + nz * (z0 - orig->z);
    den = nx * dir->x + dir->y + nz * dir->z;
    return num / den;
}

static __inline__ void copy_vec3(Vec3f *dst, Vec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

s32 terrain_raycast_quad_tris(Vec3f *origin, Vec3f *dir, f32 exit_t, f32 exit_y, s32 cell_x, s32 cell_z, s32 enter_edge, s32 exit_edge, TerrainQuadRayHit *out_hit, u16 flags) {
    Vec3f normal;
    f32 t;
    f32 h00 = (f32)F5_PTR_GET(g_raycast_heights, s8)[cell_x + cell_z * g_raycast_hmap_stride];
    f32 h10 = (f32)F5_PTR_GET(g_raycast_heights, s8)[cell_x + cell_z * g_raycast_hmap_stride + 1];
    f32 h01 = (f32)(F5_PTR_GET(g_raycast_heights, s8) + (cell_x + (cell_z + 1) * g_raycast_hmap_stride))[0];
    f32 h11 = (f32)(F5_PTR_GET(g_raycast_heights, s8) + (cell_x + (cell_z + 1) * g_raycast_hmap_stride))[1];
    f32 x0 = (f32)cell_x * 0.25f;
    f32 z0 = (f32)cell_z * 0.25f;

    switch (enter_edge) {
    case RAY_CELL_EDGE_NEG_Z:
        if (exit_edge == 2) {
            if (test_edge_x(origin, dir, exit_t, exit_y, x0, h00, h10)) {
                t = calc_tri_hit(origin, dir, x0, z0, h00, (h00 - h10) * 4.0f, (h10 - h11) * 4.0f, &normal);
                break;
            }
            return 0;
        } else if (test_diag(origin, dir, x0, z0, h00, h11)) {
            t = calc_tri_hit(origin, dir, x0, z0, h00, (h00 - h10) * 4.0f, (h10 - h11) * 4.0f, &normal);
            break;
        } else if (exit_edge == 0) {
            if (test_edge_z(origin, dir, exit_t, exit_y, z0, h00, h01)) {
                t = calc_tri_hit(origin, dir, x0, z0, h00, (h01 - h11) * 4.0f, (h00 - h01) * 4.0f, &normal);
                break;
            }
        } else {
            if (test_edge_x(origin, dir, exit_t, exit_y, x0, h01, h11)) {
                t = calc_tri_hit(origin, dir, x0, z0, h00, (h01 - h11) * 4.0f, (h00 - h01) * 4.0f, &normal);
                break;
            }
        }
        return 0;
    case RAY_CELL_EDGE_NEG_X:
        if (exit_edge == 1) {
            if (test_edge_z(origin, dir, exit_t, exit_y, z0, h10, h11)) {
                t = calc_tri_hit(origin, dir, x0, z0, h00, (h00 - h10) * 4.0f, (h10 - h11) * 4.0f, &normal);
                break;
            }
        } else if (test_diag(origin, dir, x0, z0, h00, h11)) {
            t = calc_tri_hit(origin, dir, x0, z0, h00, (h00 - h10) * 4.0f, (h10 - h11) * 4.0f, &normal);
            break;
        } else if (exit_edge == 3) {
            if (test_edge_x(origin, dir, exit_t, exit_y, x0, h01, h11)) {
                t = calc_tri_hit(origin, dir, x0, z0, h00, (h01 - h11) * 4.0f, (h00 - h01) * 4.0f, &normal);
                break;
            }
        } else {
            if (test_edge_z(origin, dir, exit_t, exit_y, z0, h00, h01)) {
                t = calc_tri_hit(origin, dir, x0, z0, h00, (h01 - h11) * 4.0f, (h00 - h01) * 4.0f, &normal);
                break;
            }
        }
        return 0;
    case RAY_CELL_EDGE_POS_X:
        if (exit_edge == 3) {
            if (test_edge_x(origin, dir, exit_t, exit_y, x0, h01, h11)) {
                t = calc_tri_hit(origin, dir, x0, z0, h00, (h01 - h11) * 4.0f, (h00 - h01) * 4.0f, &normal);
                break;
            }
        } else if (test_diag(origin, dir, x0, z0, h00, h11)) {
            t = calc_tri_hit(origin, dir, x0, z0, h00, (h01 - h11) * 4.0f, (h00 - h01) * 4.0f, &normal);
            break;
        } else if (exit_edge == 1) {
            if (test_edge_z(origin, dir, exit_t, exit_y, z0, h10, h11)) {
                t = calc_tri_hit(origin, dir, x0, z0, h00, (h00 - h10) * 4.0f, (h10 - h11) * 4.0f, &normal);
                break;
            }
            return 0;
        } else {
            if (test_edge_x(origin, dir, exit_t, exit_y, x0, h00, h10)) {
                t = calc_tri_hit(origin, dir, x0, z0, h00, (h00 - h10) * 4.0f, (h10 - h11) * 4.0f, &normal);
                break;
            }
            return 0;
        }
        return 0;
    case RAY_CELL_EDGE_POS_Z:
        if (exit_edge == 0) {
            if (test_edge_z(origin, dir, exit_t, exit_y, z0, h00, h01)) {
                t = calc_tri_hit(origin, dir, x0, z0, h00, (h01 - h11) * 4.0f, (h00 - h01) * 4.0f, &normal);
                break;
            }
        } else if (test_diag(origin, dir, x0, z0, h00, h11)) {
            t = calc_tri_hit(origin, dir, x0, z0, h00, (h01 - h11) * 4.0f, (h00 - h01) * 4.0f, &normal);
            break;
        } else if (exit_edge == 2) {
            if (test_edge_x(origin, dir, exit_t, exit_y, x0, h00, h10)) {
                t = calc_tri_hit(origin, dir, x0, z0, h00, (h00 - h10) * 4.0f, (h10 - h11) * 4.0f, &normal);
                break;
            }
        } else {
            if (test_edge_z(origin, dir, exit_t, exit_y, z0, h10, h11)) {
                t = calc_tri_hit(origin, dir, x0, z0, h00, (h00 - h10) * 4.0f, (h10 - h11) * 4.0f, &normal);
                break;
            }
        }
        return 0;
    }

    if (t > 1.0f) {
        return 0;
    }
    if (out_hit != NULL) {
        out_hit->t = t;
        if (flags & RAY_FLAG_HIT_NORMAL) {
            copy_vec3(&out_hit->normal, &normal);
        }
    }
    return 1;
}

static inline void vec3_add(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static inline void vec3_mul(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x * b->x;
    dst->y = a->y * b->y;
    dst->z = a->z * b->z;
}

static inline s32 min4_s32(s32 a, s32 b, s32 c, s32 d) {
    s32 m0 = (a < b) ? a : b;
    s32 m1 = (c < d) ? c : d;
    return (m0 < m1) ? m0 : m1;
}

s32 terrain_raycast(Vec3f *origin, Vec3f *direction, u32 out_hit, u16 flags) {

    Vec3f start;
    Vec3f dir;
    u16 cells[128];
    u16 cell_masks[128];
    f32 inv_dx;
    f32 inv_dz;
    f32 dy_dx;
    f32 dy_dz;
    f32 sub_dy_x;
    f32 next_yx;
    s32 in_subgrid;
    s32 num_cells;
    s32 step_x_pos;
    s32 step_z_pos;
    s32 tile_x;
    s32 tile_z;
    f32 tx;
    f32 tz;
    f32 sub_dt_x;
    f32 sub_dt_z;
    f32 sub_dy_z;
    f32 cur_y;
    f32 next_yz;
    f32 cur_t;
    s32 first_tile;
    s32 last_macro_edge;
    s32 sub_x;
    s32 sub_z;
    f32 sub_tx;
    f32 sub_tz;
    f32 sub_next_yx;
    f32 sub_next_yz;
    f32 sub_cur_y;
    s32 enter_edge;
    s32 h0, h1, h2, h3, m0, m1;
    f32 seg_max_y;

    if (g_has_heightmap_terrain == 0) {
        if (flags & RAY_FLAG_STATIC_ONLY) {
            return static_obj_raycast(origin, direction, out_hit, 1.0f);
        }
        return 0;
    }

    vec3_add(&start, origin, &((TerrainState *)g_terrain_state)->offset);
    {
        Vec3f *scale = &((TerrainState *)g_terrain_state)->scale;
        vec3_mul(&start, &start, scale);

        start.x *= 0.0625f;
        start.z *= 0.0625f;

        if (start.x < 0.0f || start.x >= (f32)F5_PTR_GET(((TerrainState *)g_terrain_state)->data, TerrainData)->width ||
            start.z < 0.0f || start.z >= (f32)F5_PTR_GET(((TerrainState *)g_terrain_state)->data, TerrainData)->height) {
            return 0;
        }

        dir.x = direction->x * scale->x;
        dir.y = direction->y * scale->y;
        dir.z = direction->z * scale->z;
        dir.x *= 0.0625f;
        dir.z *= 0.0625f;
    }

    step_x_pos = (dir.x >= 0.0f) ? 1 : 0;
    step_z_pos = (dir.z >= 0.0f) ? 1 : 0;

    if (dir.x != 0.0f) {
        inv_dx = 1.0f / dir.x;
    } else {
        inv_dx = 1.0e12f;
    }
    if (dir.z != 0.0f) {
        inv_dz = 1.0f / dir.z;
    } else {
        inv_dz = 1.0e12f;
    }

    dy_dx = dir.y * inv_dx;
    dy_dz = dir.y * inv_dz;

    tile_x = (s32)start.x;
    tx = ((f32)(tile_x + step_x_pos) - start.x) * inv_dx;
    tile_z = (s32)start.z;
    tz = ((f32)(tile_z + step_z_pos) - start.z) * inv_dz;

    sub_dt_x = inv_dx * 0.25f;
    sub_dy_x = dir.y * sub_dt_x;
    sub_dt_z = inv_dz * 0.25f;
    sub_dy_z = dir.y * sub_dt_z;

    first_tile = 1;
    in_subgrid = 0;
    num_cells = 0;

    cur_t = 0.0f;
    next_yx = start.y + dir.y * tx;
    next_yz = start.y + dir.y * tz;
    cur_y = start.y;

    F5_PTR_SET(g_raycast_heights, s8, F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->data, TerrainData)->heightmap, s8));
    g_raycast_hmap_stride = F5_PTR_GET(((TerrainState *)g_terrain_state)->data, TerrainData)->hm_size + 1;

    while (1) {
        while (tx <= tz) {
            f32 max_y;

            cells[num_cells] = F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->data, TerrainData)->tiles, TerrainTile)[tile_x + tile_z * F5_PTR_GET(((TerrainState *)g_terrain_state)->data, TerrainData)->width].cell_list_off;
            cell_masks[num_cells++] = step_x_pos ? TERRAIN_CELL_MASK_POS_X : TERRAIN_CELL_MASK_NEG_X;

            max_y = (cur_y < next_yx) ? next_yx : cur_y;
            if (max_y < (f32)F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->data, TerrainData)->tiles, TerrainTile)[tile_x + tile_z * F5_PTR_GET(((TerrainState *)g_terrain_state)->data, TerrainData)->width].min_y) {
                first_tile = 0;
                in_subgrid = 0;
            } else {
                if (!in_subgrid) {
                    if (first_tile) {
                        f32 sx4 = start.x * 4.0f;
                        f32 sz4 = start.z * 4.0f;
                        sub_x = (s32)sx4;
                        sub_tx = ((f32)(sub_x + step_x_pos) - sx4) * sub_dt_x;
                        sub_z = (s32)sz4;
                        sub_tz = ((f32)(sub_z + step_z_pos) - sz4) * sub_dt_z;
                        if (start.x - start.z < (f32)(sub_x - sub_z) * 0.25f) {
                            if (sub_tx <= sub_tz) {
                                enter_edge = (step_x_pos == 0) ? 2 : 1;
                            } else {
                                enter_edge = (step_z_pos == 0) ? 2 : 1;
                            }
                        } else {
                            if (sub_tx <= sub_tz) {
                                if (step_x_pos == 0) {
                                    enter_edge = 0;
                                } else {
                                    enter_edge = 3;
                                }
                            } else {
                                if (step_z_pos == 0) {
                                    enter_edge = 0;
                                } else {
                                    enter_edge = 3;
                                }
                            }
                        }
                        first_tile = 0;
                    } else {
                        if (last_macro_edge < 2) {
                            sub_x = tile_x * 4;
                            if (!step_x_pos) {
                                sub_x += 3;
                            }
                            sub_z = (s32)((start.z + dir.z * cur_t) * 4.0f);
                        } else {
                            sub_x = (s32)((start.x + dir.x * cur_t) * 4.0f);
                            sub_z = tile_z * 4;
                            if (!step_z_pos) {
                                sub_z += 3;
                            }
                        }
                        sub_tx = ((f32)(sub_x + step_x_pos) - start.x * 4.0f) * sub_dt_x;
                        sub_tz = ((f32)(sub_z + step_z_pos) - start.z * 4.0f) * sub_dt_z;
                        enter_edge = last_macro_edge;
                    }
                    sub_next_yx = start.y + dir.y * sub_tx;
                    sub_next_yz = start.y + dir.y * sub_tz;
                    sub_cur_y = cur_y;
                    in_subgrid = 1;
                }

                while (1) {
                    while (sub_tx <= sub_tz) {
                        h0 = F5_PTR_GET(g_raycast_heights, s8)[sub_x + sub_z * g_raycast_hmap_stride];
                        h1 = F5_PTR_GET(g_raycast_heights, s8)[sub_x + sub_z * g_raycast_hmap_stride + 1];
                        h2 = F5_PTR_GET(g_raycast_heights, s8)[sub_x + (sub_z + 1) * g_raycast_hmap_stride];
                        h3 = F5_PTR_GET(g_raycast_heights, s8)[sub_x + (sub_z + 1) * g_raycast_hmap_stride + 1];
                        seg_max_y = (sub_cur_y < sub_next_yx) ? sub_next_yx : sub_cur_y;
                        m0 = (h0 < h1) ? h0 : h1;
                        m1 = (h2 < h3) ? h2 : h3;
                        if (m0 < m1) {
                            m1 = m0;
                        }
                        if ((f32)m1 <= seg_max_y) {
                            if (terrain_raycast_quad_tris(&start, &dir, sub_tx, sub_next_yx, sub_x, sub_z, enter_edge, step_x_pos, out_hit, flags) != 0) {
                                goto hit;
                            }
                        }
                        if (sub_tx > 1.0f) {
                            goto miss;
                        }
                        enter_edge = step_x_pos;
                        sub_cur_y = sub_next_yx;
                        if (step_x_pos) {
                            sub_tx += sub_dt_x;
                            sub_next_yx += sub_dy_x;
                            sub_x++;
                            if (sub_x == (tile_x + 1) * 4) {
                                goto next_macro_x;
                            }
                        } else {
                            sub_tx -= sub_dt_x;
                            sub_next_yx -= sub_dy_x;
                            sub_x--;
                            if (sub_x == tile_x * 4 - 1) {
                                goto next_macro_x;
                            }
                        }
                    }

                    while (sub_tz <= sub_tx) {
                        h0 = F5_PTR_GET(g_raycast_heights, s8)[sub_x + sub_z * g_raycast_hmap_stride];
                        h1 = F5_PTR_GET(g_raycast_heights, s8)[sub_x + sub_z * g_raycast_hmap_stride + 1];
                        h2 = F5_PTR_GET(g_raycast_heights, s8)[sub_x + (sub_z + 1) * g_raycast_hmap_stride];
                        h3 = F5_PTR_GET(g_raycast_heights, s8)[sub_x + (sub_z + 1) * g_raycast_hmap_stride + 1];
                        seg_max_y = (sub_cur_y < sub_next_yz) ? sub_next_yz : sub_cur_y;
                        m0 = (h0 < h1) ? h0 : h1;
                        m1 = (h2 < h3) ? h2 : h3;
                        if (m0 < m1) {
                            m1 = m0;
                        }
                        if ((f32)m1 <= seg_max_y) {
                            if (terrain_raycast_quad_tris(&start, &dir, sub_tz, sub_next_yz, sub_x, sub_z, enter_edge, step_z_pos + 2, out_hit, flags) != 0) {
                                goto hit;
                            }
                        }
                        if (sub_tz > 1.0f) {
                            goto miss;
                        }
                        enter_edge = step_z_pos + 2;
                        sub_cur_y = sub_next_yz;
                        if (step_z_pos) {
                            sub_tz += sub_dt_z;
                            sub_next_yz += sub_dy_z;
                            sub_z++;
                        } else {
                            sub_tz -= sub_dt_z;
                            sub_next_yz -= sub_dy_z;
                            sub_z--;
                        }
                    }
                }
            }

        next_macro_x:
            if (tx > 1.0f) {
                goto miss;
            }
            last_macro_edge = step_x_pos;
            cur_t = tx;
            cur_y = next_yx;
            if (step_x_pos) {
                tx += inv_dx;
                next_yx += dy_dx;
                tile_x++;
            } else {
                tx -= inv_dx;
                next_yx -= dy_dx;
                tile_x--;
            }
            if (tile_x < 0 || tile_x >= F5_PTR_GET(((TerrainState *)g_terrain_state)->data, TerrainData)->width) {
                goto miss;
            }
        }

        while (tz <= tx) {
            f32 max_y;

            cells[num_cells] = F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->data, TerrainData)->tiles, TerrainTile)[tile_x + tile_z * F5_PTR_GET(((TerrainState *)g_terrain_state)->data, TerrainData)->width].cell_list_off;
            cell_masks[num_cells++] = step_z_pos ? TERRAIN_CELL_MASK_POS_Z : TERRAIN_CELL_MASK_NEG_Z;

            max_y = (cur_y < next_yz) ? next_yz : cur_y;
            if (max_y < (f32)F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->data, TerrainData)->tiles, TerrainTile)[tile_x + tile_z * F5_PTR_GET(((TerrainState *)g_terrain_state)->data, TerrainData)->width].min_y) {
                first_tile = 0;
                in_subgrid = 0;
            } else {
                if (!in_subgrid) {
                    if (first_tile) {
                        f32 sx4 = start.x * 4.0f;
                        f32 sz4 = start.z * 4.0f;
                        sub_x = (s32)sx4;
                        sub_tx = ((f32)(sub_x + step_x_pos) - sx4) * sub_dt_x;
                        sub_z = (s32)sz4;
                        sub_tz = ((f32)(sub_z + step_z_pos) - sz4) * sub_dt_z;
                        if (start.x - start.z < (f32)(sub_x - sub_z) * 0.25f) {
                            if (sub_tx <= sub_tz) {
                                enter_edge = (step_x_pos == 0) ? 2 : 1;
                            } else {
                                enter_edge = (step_z_pos == 0) ? 2 : 1;
                            }
                        } else {
                            if (sub_tx <= sub_tz) {
                                if (step_x_pos == 0) {
                                    enter_edge = 0;
                                } else {
                                    enter_edge = 3;
                                }
                            } else {
                                if (step_z_pos == 0) {
                                    enter_edge = 0;
                                } else {
                                    enter_edge = 3;
                                }
                            }
                        }
                        first_tile = 0;
                    } else {
                        if (last_macro_edge < 2) {
                            sub_x = tile_x * 4;
                            if (!step_x_pos) {
                                sub_x += 3;
                            }
                            sub_z = (s32)((start.z + dir.z * cur_t) * 4.0f);
                        } else {
                            sub_x = (s32)((start.x + dir.x * cur_t) * 4.0f);
                            sub_z = tile_z * 4;
                            if (!step_z_pos) {
                                sub_z += 3;
                            }
                        }
                        sub_tx = ((f32)(sub_x + step_x_pos) - start.x * 4.0f) * sub_dt_x;
                        sub_tz = ((f32)(sub_z + step_z_pos) - start.z * 4.0f) * sub_dt_z;
                        enter_edge = last_macro_edge;
                    }
                    sub_next_yx = start.y + dir.y * sub_tx;
                    sub_next_yz = start.y + dir.y * sub_tz;
                    sub_cur_y = cur_y;
                    in_subgrid = 1;
                }

                while (1) {
                    while (sub_tx <= sub_tz) {
                        h0 = F5_PTR_GET(g_raycast_heights, s8)[sub_x + sub_z * g_raycast_hmap_stride];
                        h1 = F5_PTR_GET(g_raycast_heights, s8)[sub_x + sub_z * g_raycast_hmap_stride + 1];
                        h2 = F5_PTR_GET(g_raycast_heights, s8)[sub_x + (sub_z + 1) * g_raycast_hmap_stride];
                        h3 = F5_PTR_GET(g_raycast_heights, s8)[sub_x + (sub_z + 1) * g_raycast_hmap_stride + 1];
                        seg_max_y = (sub_cur_y < sub_next_yx) ? sub_next_yx : sub_cur_y;
                        m0 = (h0 < h1) ? h0 : h1;
                        m1 = (h2 < h3) ? h2 : h3;
                        if (m0 < m1) {
                            m1 = m0;
                        }
                        if ((f32)m1 <= seg_max_y) {
                            if (terrain_raycast_quad_tris(&start, &dir, sub_tx, sub_next_yx, sub_x, sub_z, enter_edge, step_x_pos, out_hit, flags) != 0) {
                                goto hit;
                            }
                        }
                        if (sub_tx > 1.0f) {
                            goto miss;
                        }
                        enter_edge = step_x_pos;
                        sub_cur_y = sub_next_yx;
                        if (step_x_pos) {
                            sub_tx += sub_dt_x;
                            sub_next_yx += sub_dy_x;
                            sub_x++;
                        } else {
                            sub_tx -= sub_dt_x;
                            sub_next_yx -= sub_dy_x;
                            sub_x--;
                        }
                    }

                    while (sub_tz <= sub_tx) {
                        h0 = F5_PTR_GET(g_raycast_heights, s8)[sub_x + sub_z * g_raycast_hmap_stride];
                        h1 = F5_PTR_GET(g_raycast_heights, s8)[sub_x + sub_z * g_raycast_hmap_stride + 1];
                        h2 = F5_PTR_GET(g_raycast_heights, s8)[sub_x + (sub_z + 1) * g_raycast_hmap_stride];
                        h3 = F5_PTR_GET(g_raycast_heights, s8)[sub_x + (sub_z + 1) * g_raycast_hmap_stride + 1];
                        seg_max_y = (sub_cur_y < sub_next_yz) ? sub_next_yz : sub_cur_y;
                        m0 = (h0 < h1) ? h0 : h1;
                        m1 = (h2 < h3) ? h2 : h3;
                        if (m0 < m1) {
                            m1 = m0;
                        }
                        if ((f32)m1 <= seg_max_y) {
                            if (terrain_raycast_quad_tris(&start, &dir, sub_tz, sub_next_yz, sub_x, sub_z, enter_edge, step_z_pos + 2, out_hit, flags) != 0) {
                                goto hit;
                            }
                        }
                        if (sub_tz > 1.0f) {
                            goto miss;
                        }
                        enter_edge = step_z_pos + 2;
                        sub_cur_y = sub_next_yz;
                        if (step_z_pos) {
                            sub_tz += sub_dt_z;
                            sub_next_yz += sub_dy_z;
                            sub_z++;
                            if (sub_z == (tile_z + 1) * 4) {
                                goto next_macro_z;
                            }
                        } else {
                            sub_tz -= sub_dt_z;
                            sub_next_yz -= sub_dy_z;
                            sub_z--;
                            if (sub_z == tile_z * 4 - 1) {
                                goto next_macro_z;
                            }
                        }
                    }
                }
            }

        next_macro_z:
            if (tz > 1.0f) {
                goto miss;
            }
            last_macro_edge = step_z_pos + 2;
            cur_t = tz;
            cur_y = next_yz;
            if (step_z_pos) {
                tz += inv_dz;
                next_yz += dy_dz;
                tile_z++;
            } else {
                tz -= inv_dz;
                next_yz -= dy_dz;
                tile_z--;
            }
            if (tile_z < 0 || tile_z >= F5_PTR_GET(((TerrainState *)g_terrain_state)->data, TerrainData)->height) {
                goto miss;
            }
        }
    }

miss:
    return terrain_raycast_cell_actors(origin, direction, num_cells, cells, cell_masks, 0, out_hit, flags);

hit:
    return terrain_raycast_cell_actors(origin, direction, num_cells, cells, cell_masks, 1, out_hit, flags);
}

static inline s32 test_flag(u8 id) {
    if ((u32)(id - 1) < RAYCAST_SCRIPT_FLAG_MAX_IDX) {
        return (g_script_flags[(id & RAYCAST_SCRIPT_FLAG_ID_MASK) >> 5] & (1 << (id & RAYCAST_SCRIPT_FLAG_BIT_MASK))) != 0;
    }
    return ai_difficulty_to_index(id - RAYCAST_SCRIPT_FLAG_COUNT);
}

static inline void vec3_sub_u5(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static inline f32 vec3_dot_u5(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void vec3_madd_u5(Vec3f *dst, Vec3f *a, Vec3f *b, f32 t) {
    dst->x = a->x + t * b->x;
    dst->y = a->y + t * b->y;
    dst->z = a->z + t * b->z;
}

static inline void vec3_copy_u5(Vec3f *dst, Vec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void vec3_neg_u5(Vec3f *dst, Vec3f *src) {
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
}

static inline void vec3_norm(Vec3f *v) {
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static inline f32 vec3_len_u5(Vec3f *v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline s32 slab_clip(f32 dirDot, f32 origDot, f32 halfExt, f32 *tMin, f32 *tMax, s32 *face, s32 axis) {
    if (dirDot == 0.0f) {
        return (origDot <= halfExt && origDot >= -halfExt);
    } else {
        f32 t = (halfExt - origDot) / dirDot;
        if (dirDot < 0.0f) {
            if (t > *tMax) {
                return 0;
            }
            if (t > *tMin) {
                *tMin = t;
                *face = axis + 1;
            }
            t = (-halfExt - origDot) / dirDot;
            if (t < *tMin) {
                return 0;
            }
            if (t < *tMax) {
                *tMax = t;
            }
            return 1;
        } else {
            if (t < *tMin) {
                return 0;
            }
            if (t < *tMax) {
                *tMax = t;
            }
            t = (-halfExt - origDot) / dirDot;
            if (t > *tMax) {
                return 0;
            }
            if (t > *tMin) {
                *tMin = t;
                *face = -(axis + 1);
            }
            return 1;
        }
    }
}

s32 terrain_raycast_actor_obb(s32 object_id, Vec3f *origin, Vec3f *dir, f32 max_t, ActorObbRayHit *out_hit, u16 flags) {

    Vec3f rel_pos;
    Vec3f hit_delta;
    ActorObbBox *out_obbs;
    s32 hit = 0;
    f32 tMin = 0.0f;
    f32 tMax = max_t;
    ObbActorRec *ent = &F5_PTR(ObbActorRec, g_actor_entries)[object_id];
    s32 count;
    s32 i;
    s32 j;
    s32 bestIdx;
    s32 bestFace;
    ActorObbBox *obb;

    if (!((ent->flags ^ RAYCAST_OBJ_FLAG_ACTIVE) & RAYCAST_OBJ_FLAG_ACTIVE)) {
        if (ent->cond_flag != 0) {
            if (test_flag(ent->cond_flag) != 0) {
                return 0;
            }
        }
        if (ray_sphere_intersect(ent, origin, dir) == 0) {
            return 0;
        }
    } else {
        return 0;
    }
    count = static_obj_get_cached_obbs(object_id, &out_obbs);
    obb = out_obbs;
    for (i = 0; i < count; i++, obb++) {
        f32 savedMax = tMax;
        s32 face = 0;
        vec3_sub_u5(&rel_pos, origin, &obb->center);
        for (j = 0; j < 3; j++) {
            f32 *ext = &obb->halfExt[j];
            f32 e = vec3_dot_u5(&obb->axes[j], &rel_pos);
            f32 d = vec3_dot_u5(&obb->axes[j], dir);
            if (!slab_clip(d, e, *ext, &tMin, &tMax, &face, j)) {
                break;
            }
        }
        tMax = savedMax;
        if (j == 3) {
            tMax = tMin;
            hit = 1;
            bestIdx = i;
            bestFace = face;
        }
        tMin = 0.0f;
    }

    if (hit != 0) {
        out_hit->distT = tMax;
        if (flags & RAY_FLAG_HIT_POS) {
            vec3_madd_u5(&out_hit->pos, origin, dir, tMax);
        }
        if (flags & RAY_FLAG_HIT_DIST) {
            vec3_sub_u5(&hit_delta, &out_hit->pos, origin);
            out_hit->distLen = vec3_len_u5(&hit_delta);
        }
        out_hit->hit_type = 2;
        out_hit->actor_id = object_id;
        obb = &out_obbs[bestIdx];
        if (flags & RAY_FLAG_HIT_NORMAL) {
            if (bestFace == 0) {
                vec3_copy_u5(&out_hit->normal, dir);
                if (flags & RAY_FLAG_NORM_UNIT) {
                    vec3_norm(&out_hit->normal);
                }
            } else if (bestFace > 0) {
                j = bestFace - 1;
                vec3_copy_u5(&out_hit->normal, &obb->axes[j]);
            } else {
                j = -bestFace - 1;
                vec3_neg_u5(&out_hit->normal, &obb->axes[j]);
            }
        }
        if (flags & RAY_FLAG_HIT_VOLUME) {
            out_hit->vol = obb->halfExt[0] * 8.0f * obb->halfExt[1] * obb->halfExt[2];
        }
    }
    return hit;
}
