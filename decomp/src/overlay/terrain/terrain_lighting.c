/* Merged Pure-C TU: overlay/terrain/terrain_lighting (8 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "f5_shared_types.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"
#include "bfn_engine_structs.h"

typedef struct {
    F5ColorRGBA c;
    u8 pad_04[0x3C];
} ColorPad;

typedef struct {
    u8 grid[36];
    u8 pad_24[0x40 - 36];
} WaterGrid;

typedef struct {
    s16 min_x;
    s16 max_x;
} WaterSpan;

typedef struct {
    f32 base_h;
    f32 amp0;
    f32 amp1;
    s32 scroll_u_speed;
    s32 scroll_v_speed;
    F5_PTR_CELL(u16) row_offs;
    F5_PTR_CELL(WaterSpan) spans;
} WaterInfo;

typedef struct {
    Vec3f pos;
    f32 radius;
    u8 r, g, b;
    u8 flags;
} PointLight;

typedef struct {
    u8 pad_00[2];
    s8 min_height;
    u8 pad_03;
    u8 indices[16];
} TerrainTileCell;

typedef struct {
    u8 r, g, b;
} Rgb3;

typedef union {
    Rgb3 c[4];
    u8 raw[12];
} TilePalette;

typedef struct {
    u16 width;
    u16 height;
    u16 tiles_x;
    u16 tiles_z;
    u8 pad_08[4];
    u16 has_lights;
    Vec3f origin;
    Vec3f scale;
    f32 amb_r, amb_g, amb_b;
    Vec3f sun_dir;
    f32 sun_r, sun_g, sun_b;
    u8 pad_4c[4];
    F5_PTR_CELL(s8) heights;
    F5_PTR_CELL(TerrainTileCell) tiles;
    u8 pad_58[8];
    F5_PTR_CELL(WaterInfo) water;
    F5_PTR_CELL(TilePalette) palettes;
    F5_PTR_CELL(PointLight) lights;
    F5_PTR_CELL(u16) light_cell_offs;
    F5_PTR_CELL(u16) light_lists;
} TerrainHeader;

extern u8 g_is_low_ram_4mb;
extern s32 g_hmap_vtx_stride;
extern s32 g_hmap_vtx_plane_size;
extern s32 g_dynlight_tile_count;
extern F5_PTR_CELL(u8) g_dynlight_tile_map;
extern F5_PTR_CELL(u16) g_dynlight_tile_coords;
extern s32 g_dynlight_prev_count;
extern F5_PTR_CELL(u16) g_dynlight_prev_coords;
extern u8 g_current_level_id;
extern u8 g_has_water;
extern F5_PTR_CELL(F5ColorRGBA) g_hmap_vtx_buf;
extern F5_PTR_CELL(F5ColorRGBA) g_hmap_water_buf_a;
extern F5ColorRGBA k_water_tint_by_level[];

extern void pc_hle_idle_forever(void);
extern unsigned int pc_hle_running_thread(void);
extern s32 fx_rand_int(void);
extern u8 *heap_alloc(s32, s32);
extern void mem_zero_dcache(void *, s32);

extern u32 g_terrain_state[];
extern F5Ptr32 g_hmap_vtx_unlit_buf;
extern F5_PTR_CELL(void) g_hmap_ring_ptr[];
extern u8 g_hmap_ring_wrap_row[];
extern u8 g_hmap_cam_tile_x[];
extern u8 g_hmap_cam_tile_z[];
extern F5_PTR_CELL(void) g_dynlight_prev_tile_map;
extern F5_PTR_CELL(void) g_dynlight_tile_buf;
extern F5_PTR_CELL(void) g_dynlight_prev_buf;

inline static void vec3_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

inline static void vec3_mul(Vec3f *a, Vec3f *b) {
    a->x *= b->x;
    a->y *= b->y;
    a->z *= b->z;
}

inline static void vec3_add(Vec3f *a, Vec3f *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

inline static f32 vec3_dist_sq(Vec3f *a, Vec3f *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return ((dx * dx) + (dy * dy)) + (dz * dz);
}

inline static f32 min_f32(f32 a, f32 b) {
    return (a < b) ? (a) : (b);
}

void terrain_dynlight_shade_tile(PointLight *light, s32 tile_x, s32 tile_z) {

    F5Vec3fPadded vtx_pos;
    F5ColorRGBA *src_base;
    F5ColorRGBA *dst_base;
    s32 stride;
    s32 x0;
    s32 z;
    s32 x;
    u8 *slot_ptr;
    u8 slot_idx;
    f32 rad_sq;
    slot_ptr = &F5_PTR_GET(g_dynlight_tile_map, u8)[tile_x + (tile_z * F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->tiles_x)];
    slot_idx = *slot_ptr;
    if (slot_idx != 0) {
        stride = 4;
        src_base = &((F5ColorRGBA *)F5_PTR_GET(g_dynlight_tile_buf, void))[(slot_idx - 1) * 16];
        dst_base = src_base;
    } else {
        u8 prev_slot;
        if (g_dynlight_tile_count >= 0x32) {
            return;
        }
        *slot_ptr = ((u8)g_dynlight_tile_count) + 1;
        F5_PTR_GET(g_dynlight_tile_coords, u16)[g_dynlight_tile_count] = (tile_z << 8) | tile_x;
        slot_idx = ((u8 *)F5_PTR_GET(g_dynlight_prev_tile_map, void))[tile_x + (tile_z * F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->tiles_x)];
        dst_base = &((F5ColorRGBA *)F5_PTR_GET(g_dynlight_tile_buf, void))[g_dynlight_tile_count * 16];
        prev_slot = slot_idx;
        g_dynlight_tile_count++;
        if (prev_slot != 0) {
            stride = 4;
            src_base = &((F5ColorRGBA *)F5_PTR_GET(g_dynlight_prev_buf, void))[(prev_slot - 1) * 16];
        } else {
            if (g_is_low_ram_4mb != 0) {
                s32 ring_tiles = g_hmap_vtx_stride / 4;
                s32 wrap_row = (*(s32 *)g_hmap_ring_wrap_row);
                s32 half = ring_tiles / 2;
                s32 mod = (wrap_row + half) % ring_tiles;
                s32 wrap_vtx_off = (mod * 4) + 3;
                s32 dx;
                s32 dz;
                s32 cam_z_top;
                dx = (tile_x - ((*(s32 *)g_hmap_cam_tile_x) - half)) * 4;
                cam_z_top = ((*(s32 *)g_hmap_cam_tile_z) + half) * 4;
                dz = (tile_z * 4) - cam_z_top;
                {
                    F5ColorRGBA *p = &F5_PTR_GET(g_hmap_ring_ptr[0], F5ColorRGBA)[(g_hmap_vtx_plane_size + dx) - (dz * g_hmap_vtx_stride)];
                    if ((wrap_vtx_off + dz) < 0) {
                        p -= g_hmap_vtx_stride * g_hmap_vtx_stride;
                    }
                    src_base = p;
                }
                x0 = tile_x * 4;
            } else {
                s32 next_z = tile_z + 1;
                s32 row = (((F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->tiles_z - next_z) * 4) + 1) * g_hmap_vtx_stride;
                s32 col = tile_x * 4;
                src_base = &F5_PTR(F5ColorRGBA, g_hmap_vtx_unlit_buf)[col + row];
            }
            stride = g_hmap_vtx_stride;
        }
    }
    {
        s32 z0 = tile_z * 4;
        x0 = tile_x * 4;
        rad_sq = light->radius * light->radius;
        for (z = z0; z < (z0 + 4); z++) {
            for (x = x0; x < (x0 + 4); x++) {
                F5ColorRGBA *src = (src_base + ((3 - (z - z0)) * stride)) + (x - x0);
                F5ColorRGBA *dst = (dst_base + ((3 - (z - z0)) * 4)) + (x - x0);
                f32 dist_sq;
                vec3_set((Vec3f *)&vtx_pos, (f32)(x * 4), (f32)F5_PTR_GET(F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->heights, s8)[x + (z * (F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->width + 1))], (f32)(z * 4));
                vec3_mul((Vec3f *)&vtx_pos, &F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->scale);
                vec3_add((Vec3f *)&vtx_pos, &F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->origin);
                dist_sq = vec3_dist_sq(&light->pos, (Vec3f *)&vtx_pos);
                if (dist_sq < rad_sq) {
                    f32 atten = 1.0f - (dist_sq / rad_sq);
                    f32 add_r = atten * ((f32)light->r);
                    f32 add_g = atten * ((f32)light->g);
                    f32 add_b = atten * ((f32)light->b);
                    dst->r = (u8)min_f32(((f32)src->r) + add_r, 255.0f);
                    dst->g = (u8)min_f32(((f32)src->g) + add_g, 255.0f);
                    dst->b = (u8)min_f32(((f32)src->b) + add_b, 255.0f);
                    dst->a = src->a;
                } else {
                    *dst = *src;
                }
            }
        }
    }
}

static __inline__ void vec_add(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static __inline__ void vec_mul(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x * b->x;
    dst->y = a->y * b->y;
    dst->z = a->z * b->z;
}

static __inline__ void vec_scale(Vec3f *dst, Vec3f *a, f32 s) {
    dst->x = s * a->x;
    dst->y = s * a->y;
    dst->z = s * a->z;
}

void terrain_dynlight_apply(PointLight *light) {

    F5Vec3fPadded center_tile;
    F5Vec3fPadded extent_tile;
    s32 min_tx;
    s32 min_tz;
    s32 max_tx;
    s32 max_tz;
    s32 tz, tx;

    vec_add((Vec3f *)&center_tile, &light->pos, &((BfnTerrainState *)g_terrain_state)->neg_origin);
    vec_mul((Vec3f *)&center_tile, (Vec3f *)&center_tile, &((BfnTerrainState *)g_terrain_state)->inv_scale);
    center_tile.x *= 0.0625f;
    center_tile.z *= 0.0625f;
    vec_scale((Vec3f *)&extent_tile, &((BfnTerrainState *)g_terrain_state)->inv_scale, light->radius);
    extent_tile.x *= 0.0625f;
    extent_tile.z *= 0.0625f;

    min_tx = 0;
    if ((s32)(center_tile.x - extent_tile.x) > 0) {
        min_tx = (s32)(center_tile.x - extent_tile.x);
    }
    min_tz = 0;
    if ((s32)(center_tile.z - extent_tile.z) > 0) {
        min_tz = (s32)(center_tile.z - extent_tile.z);
    }
    max_tx = F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->tiles_x - 1;
    if ((s32)(center_tile.x + extent_tile.x) < max_tx) {
        max_tx = (s32)(center_tile.x + extent_tile.x);
    }
    max_tz = F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->tiles_z - 1;
    if ((s32)(center_tile.z + extent_tile.z) < max_tz) {
        max_tz = (s32)(center_tile.z + extent_tile.z);
    }
    tz = min_tz;
    if (max_tz >= tz) {
        do {
            tx = min_tx;
            if (max_tx >= tx) {
                do {
                    s32 dx_cam = tx - (*(s32 *)g_hmap_cam_tile_x);
                    if (dx_cam < 0) {
                        dx_cam = (*(s32 *)g_hmap_cam_tile_x) - tx;
                    }
                    if (dx_cam < 8) {
                        s32 dz_cam = tz - (*(s32 *)g_hmap_cam_tile_z);
                        if (dz_cam < 0) {
                            dz_cam = (*(s32 *)g_hmap_cam_tile_z) - tz;
                        }
                        if (dz_cam < 8 && (f32)(s32)F5_PTR_GET(F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->tiles, TerrainTileCell)[tx + (tz * F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->tiles_x)].min_height < (center_tile.y + extent_tile.y)) {
                            terrain_dynlight_shade_tile(light, tx, tz);
                        }
                    }
                    tx++;
                } while (max_tx >= tx);
            }
            tz++;
        } while (max_tz >= tz);
    }
}

static inline F5ColorRGBA *get_dst(s32 tile_x, u32 tile_z, s32 ring_idx) {

    if (g_is_low_ram_4mb != 0) {
        s32 stride = g_hmap_vtx_stride;
        s32 ring_tiles = stride / 4;
        s32 *wrap_row_ptr = &((s32 *)g_hmap_ring_wrap_row)[ring_idx];
        s32 half = ring_tiles / 2;
        s32 rem = ((*wrap_row_ptr + half) % ring_tiles) * 4 + 3;
        s32 dx = (tile_x - (((s32 *)g_hmap_cam_tile_x)[ring_idx] - half)) * 4;
        s32 dz = ((s32)tile_z - (((s32 *)g_hmap_cam_tile_z)[ring_idx] + half)) * 4;
        F5ColorRGBA *dst = F5_PTR_GET(g_hmap_ring_ptr[ring_idx], F5ColorRGBA) + (g_hmap_vtx_plane_size + dx - dz * stride);
        if (rem + dz < 0) {
            dst -= stride * stride;
        }
        return dst;
    } else {
        s32 next_z = tile_z + 1;
        return F5_PTR(F5ColorRGBA, g_hmap_vtx_unlit_buf) + (tile_x * 4 + ((F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->tiles_z - next_z) * 4 + 1) * g_hmap_vtx_stride);
    }
}

void terrain_dynlight_swap_buffers(void) {

    s32 vx, vz;
    s32 i;
    s32 tile_x;
    u32 tile_z;
    F5ColorRGBA *tile_ptr;
    u8 *tmp_map;
    F5ColorRGBA *tmp_buf;
    u16 *tmp_coords;

    i = 0;
    if (g_dynlight_prev_count > 0) {
        s32 prev_count;
        do {
            u16 packed = F5_PTR_GET(g_dynlight_prev_coords, u16)[i];
            F5ColorRGBA *dst;
            tile_ptr = &((F5ColorRGBA *)F5_PTR_GET(g_dynlight_prev_buf, void))[i * 16];
            tile_x = packed & 0xFF;
            tile_z = packed >> 8;
            dst = get_dst(tile_x, tile_z, 1);

            for (vx = 0; vx < 4; vx++) {
                for (vz = 0; vz < 4; vz++) {
                    dst[vx + vz * g_hmap_vtx_stride] = tile_ptr[vx + vz * 4];
                }
            }

            ((u8 *)F5_PTR_GET(g_dynlight_prev_tile_map, void))[tile_x + tile_z * F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->tiles_x] = 0;
            prev_count = g_dynlight_prev_count;
            do {
                i++;
            } while (0);
        } while (i < prev_count);
    }

    {
        u32 p0 = (u32)i ^ 3U;
        if ((p0 << 1) & 1U) {
            u32 a = (u32)i + 5U;
            u32 b = (u32)i + 7U;
            u32 c = (u32)i + 9U;
            u32 d = (u32)i + 11U;
            *(u8 *)((a ^ b) + (c ^ d) + p0 + (u32)((u8 *)F5_PTR_GET(g_dynlight_prev_tile_map, void)) + (u32)((F5ColorRGBA *)F5_PTR_GET(g_dynlight_prev_buf, void)) + (u32)F5_PTR_GET(g_dynlight_prev_coords, u16)) = 0;
        }
    }

    {
        s32 j;
        for (j = 0; j < g_dynlight_tile_count; j++) {
            u16 packed = F5_PTR_GET(g_dynlight_tile_coords, u16)[j];
            F5ColorRGBA *src;
            tile_x = packed & 0xFF;
            tile_z = packed >> 8;
            tile_ptr = get_dst(tile_x, tile_z, 0);
            src = &((F5ColorRGBA *)F5_PTR_GET(g_dynlight_tile_buf, void))[j * 16];

            for (vx = 0; vx < 4; vx++) {
                for (vz = 0; vz < 4; vz++) {
                    F5ColorRGBA saved_color = tile_ptr[vx + vz * g_hmap_vtx_stride];
                    tile_ptr[vx + vz * g_hmap_vtx_stride] = src[vx + vz * 4];
                    src[vx + vz * 4] = saved_color;
                }
            }
        }
        {
            u32 p0 = (u32)j ^ 3U;
            if ((p0 << 1) & 1U) {
                u32 a = (u32)j + 5U;
                u32 b = (u32)j + 7U;
                u32 c = (u32)j + 9U;
                u32 d = (u32)j + 11U;
                *(u8 *)((a ^ b) + (c ^ d) + p0) = 0;
            }
        }
    }

    tmp_map = F5_PTR_GET(g_dynlight_tile_map, u8);
    F5_PTR_SET(g_dynlight_tile_map, u8, ((u8 *)F5_PTR_GET(g_dynlight_prev_tile_map, void)));
    F5_PTR_SET(g_dynlight_prev_tile_map, void, (void *)(tmp_map));

    tmp_buf = ((F5ColorRGBA *)F5_PTR_GET(g_dynlight_tile_buf, void));
    F5_PTR_SET(g_dynlight_tile_buf, void, (void *)(((F5ColorRGBA *)F5_PTR_GET(g_dynlight_prev_buf, void))));
    F5_PTR_SET(g_dynlight_prev_buf, void, (void *)(tmp_buf));

    tmp_coords = F5_PTR_GET(g_dynlight_tile_coords, u16);
    F5_PTR_SET(g_dynlight_tile_coords, u16, F5_PTR_GET(g_dynlight_prev_coords, u16));
    F5_PTR_SET(g_dynlight_prev_coords, u16, tmp_coords);

    g_dynlight_prev_count = g_dynlight_tile_count;
    g_dynlight_tile_count = 0;
}

static __inline__ u8 clamp_u8(f32 x) {
    f32 v = (x < 255.0f) ? x : 255.0f;
    f32 c = (v > 0.0f) ? v : 0.0f;
    return (u32)c;
}

static __inline__ void vec3_set_u3(Vec3f *dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void vec_mul_u3(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x * b->x;
    dst->y = a->y * b->y;
    dst->z = a->z * b->z;
}

static __inline__ void vec3_sub(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ f32 vec3_dot(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void terrain_light_tile_bake(F5ColorRGBA *dst_vtx, s32 lod_level, s32 row_stride, s32 tile_x, s32 tile_z, Vec3f *normals) {

    F5Vec3fPadded vtx_pos;
    F5Vec3fPadded light_diff;
    WaterGrid water_grid;
    ColorPad lit_col;
    ColorPad unlit_col;
    s32 base_z = tile_z * 4;
    s32 base_x = tile_x * 4;
    s32 z, x, next_z;
    s32 water_thresh;
    F5ColorRGBA *water_dst;
    s8 height_val;

    if (g_has_water != 0) {
        WaterInfo *water = F5_PTR_GET(F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->water, WaterInfo);
        u16 *row_offs;
        WaterSpan *spans;
        water_dst = (F5ColorRGBA *)((u8 *)F5_PTR_GET(g_hmap_water_buf_a, F5ColorRGBA) + ((u8 *)dst_vtx - (u8 *)F5_PTR_GET(g_hmap_vtx_buf, F5ColorRGBA)));
        water_thresh = ((s32)(water->base_h * 256.0f + 255.0f) << 16) >> 24;
        row_offs = F5_PTR_GET(water->row_offs, u16);
        spans = F5_PTR_GET(water->spans, WaterSpan);

        for (z = base_z - 1; z <= base_z + 4; ) {
            next_z = z + 1;
            for (x = base_x - 1; x <= base_x + 4; x++) {
                s32 wz6;
                {
                    s32 da = (s32)(F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)) + x, db = x + 7;
                    da = (da ^ z) + db;
                    db = (db ^ da) + z;
                }
                wz6 = (next_z - base_z) * 6;
                if (x < 0 || x > F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->width || z < 0 || z > F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->height) {
                    s32 x1 = x + 1;
                    water_grid.grid[(x1 - base_x) + wz6] = 0;
                } else {
                    s32 span_count = row_offs[z + 1] - row_offs[z];
                    s32 i;
                    s32 x1;
                    u8 *cell;
                    for (i = 0; i < span_count; i++) {
                        if (spans[row_offs[z] + i].max_x >= x) {
                            break;
                        }
                    }
                    height_val = F5_PTR_GET(F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->heights, s8)[x + z * (F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->width + 1)];
                    x1 = x + 1;
                    cell = &water_grid.grid[(x1 - base_x) + wz6];
                    *cell = (i != span_count && x >= spans[row_offs[z] + i].min_x && water_thresh < height_val);
                }
            }
            z = next_z;
        }
    }

    for (z = base_z; z < base_z + 4; ) {
        x = base_x;
        next_z = z + 1;
        for (; x < base_x + 4; ) {
            f32 ndotl;
            f32 r, g, b;
            s32 dst_idx;

            height_val = F5_PTR_GET(F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->heights, s8)[x + z * (F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->width + 1)];
            vec3_set_u3((Vec3f *)&vtx_pos, (f32)(x * 4), (f32)height_val, (f32)(z * 4));
            vec_mul_u3((Vec3f *)&vtx_pos, (Vec3f *)&vtx_pos, &F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->scale);

            r = F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->amb_r;
            g = F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->amb_g;
            b = F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->amb_b;
            ndotl = vec3_dot(&normals[(z - base_z) * 4 + (x - base_x)], &F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->sun_dir);
            if (ndotl > 0.0f) {
                r += ndotl * F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->sun_r;
                g += ndotl * F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->sun_g;
                b += ndotl * F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->sun_b;
            }

            if (F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->has_lights != 0) {
                TerrainHeader *terrain_info = F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader);
                s32 list_off = F5_PTR_GET(terrain_info->light_cell_offs, u16)[tile_x + tile_z * terrain_info->tiles_x];
                u16 *light_list = (u16 *)((u32)(list_off * 2) + (u32)F5_PTR_GET(terrain_info->light_lists, u16));
                s32 light_count = *light_list;
                s32 i;
                for (i = 0; i < light_count; i++) {
                    PointLight *pt_light = &F5_PTR_GET(terrain_info->lights, PointLight)[light_list[i + 1]];
                    f32 radius = pt_light->radius;
                    f32 rad_sq;
                    f32 dist_sq;
                    f32 atten;
                    vec3_sub((Vec3f *)&light_diff, (Vec3f *)&vtx_pos, &pt_light->pos);
                    rad_sq = radius * radius;
                    if (pt_light->flags & 2) {
                        f32 abs_z = fabsf(light_diff.z);
                        f32 abs_x = fabsf(light_diff.x);
                        f32 max_axis;
                        if (abs_z < abs_x) {
                            do {
                                max_axis = abs_x;
                            } while (0);
                        } else {
                            max_axis = abs_z;
                        }
                        do {
                            dist_sq = max_axis * max_axis;
                        } while (0);
                        if (dist_sq >= rad_sq) {
                            continue;
                        }
                        atten = 1.0f - (dist_sq / rad_sq);
                    } else {
                        f32 dp;
                        dist_sq = light_diff.x * light_diff.x + light_diff.y * light_diff.y + light_diff.z * light_diff.z;
                        if (dist_sq >= rad_sq) {
                            continue;
                        }
                        dp = vec3_dot(&normals[(z - base_z) * 4 + (x - base_x)], (Vec3f *)&light_diff);
                        if (dp <= 0.0f) {
                            continue;
                        }
                        atten = ((1.0f - (dist_sq / rad_sq)) * dp) / sqrtf(dist_sq);
                    }
                    if (pt_light->flags & 1) {
                        atten = -atten;
                    }
                    r += atten * (f32)pt_light->r;
                    g += atten * (f32)pt_light->g;
                    b += atten * (f32)pt_light->b;
                }
            }

            dst_idx = (x - base_x) + (3 - (z - base_z)) * row_stride;
            if (lod_level == 0) {
                unlit_col.c.r = clamp_u8(r);
                unlit_col.c.g = clamp_u8(g);
                unlit_col.c.b = clamp_u8(b);
                unlit_col.c.a = height_val - 0x80;
                dst_vtx[g_hmap_vtx_plane_size + dst_idx] = unlit_col.c;
            }

            if (g_has_water != 0 &&
                water_grid.grid[((x - base_x) + 1) + ((z - base_z) + 1) * 6] != 0 &&
                water_grid.grid[(x - base_x) + ((z - base_z) + 1) * 6] != 0 &&
                water_grid.grid[((x - base_x) + 2) + ((z - base_z) + 1) * 6] != 0 &&
                water_grid.grid[((x - base_x) + 1) + (z - base_z) * 6] != 0 &&
                water_grid.grid[((x - base_x) + 1) + ((z - base_z) + 2) * 6] != 0) {
                r *= (f32)k_water_tint_by_level[g_current_level_id].r / 255.0f;
                g *= (f32)k_water_tint_by_level[g_current_level_id].g / 255.0f;
                b *= (f32)k_water_tint_by_level[g_current_level_id].b / 255.0f;
                lit_col.c.a = water_thresh - 0x80;
            } else {
                f32 tex_b = 0.0f;
                f32 tex_g = 0.0f;
                f32 tex_r = 0.0f;
                s32 quad_idx;
                for (quad_idx = 0; quad_idx < 4; quad_idx++) {
                    s32 sx = x - (quad_idx & 1);
                    s32 sz = z - ((quad_idx & 2) >> 1);
                    s32 corner = quad_idx - ((u32)sx >> 31);
                    s32 cx, cz;
                    s32 pal_idx;
                    if (sz < 0) {
                        corner -= 2;
                    }
                    corner += (sx >= F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->width);
                    if (sz >= F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->height) {
                        corner += 2;
                    }
                    cx = 0;
                    if (sx > 0) {
                        cx = sx;
                    }
                    do {
                        do {
                            do {
                                do {
                        cz = 0;
                        if (sz > 0) {
                            cz = sz;
                        }
                                } while (0);
                            } while (0);
                        } while (0);
                    } while (0);
                    pal_idx = F5_PTR_GET(F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->tiles, TerrainTileCell)[(cx / 4) + (cz / 4) * F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->tiles_x].indices[(cx & 3) + (cz & 3) * 4];
                    tex_r += (f32)F5_PTR_GET(F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->palettes, TilePalette)[pal_idx].c[corner].r;
                    tex_g += (f32)F5_PTR_GET(F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->palettes, TilePalette)[pal_idx].c[corner].g;
                    tex_b += (f32)F5_PTR_GET(F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->palettes, TilePalette)[pal_idx].c[corner].b;
                }
                r *= tex_r / 1020.0f;
                g *= tex_g / 1020.0f;
                b *= tex_b / 1020.0f;
                if (g_has_water != 0 && water_grid.grid[((x - base_x) + 1) + ((z - base_z) + 1) * 6] != 0) {
                    lit_col.c.a = water_thresh - 0x80;
                } else {
                    lit_col.c.a = height_val - 0x80;
                }
            }

            lit_col.c.r = clamp_u8(r);
            lit_col.c.g = clamp_u8(g);
            lit_col.c.b = clamp_u8(b);
            dst_vtx[dst_idx] = lit_col.c;

            if (lod_level == 0 && g_has_water != 0) {
                lit_col.c.a = fx_rand_int() >> 7;
                unlit_col.c.a = fx_rand_int() >> 7;
                water_dst[dst_idx] = lit_col.c;
                water_dst[g_hmap_vtx_plane_size + dst_idx] = unlit_col.c;
            }
            x++;
        }
        z = next_z;
    }
}

void terrain_dynlight_init(void) {

    s32 tile_count = F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->tiles_x * F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader)->tiles_z;
    s32 alloc_size = (tile_count + 0xCE4) * 2;
    u8 *slab = heap_alloc(alloc_size, 0);

    mem_zero_dcache(slab, alloc_size);
    g_dynlight_prev_count = 0;
    g_dynlight_tile_count = 0;
    F5_PTR_SET(g_dynlight_tile_buf, void, (void *)((u32 *)slab));
    F5_PTR_SET(g_dynlight_prev_buf, void, (void *)((u32 *)(slab + 0xC80)));
    F5_PTR_SET(g_dynlight_tile_coords, u16, (u16 *)(slab + 0x1900));
    F5_PTR_SET(g_dynlight_prev_coords, u16, (u16 *)(slab + 0x1964));
    F5_PTR_SET(g_dynlight_tile_map, u8, slab + 0x19C8);
    F5_PTR_SET(g_dynlight_prev_tile_map, void, (void *)(F5_PTR_GET(g_dynlight_tile_map, u8) + tile_count));
}

void terrain_sample_ground_color(f32 world_x, f32 world_z, u8 *out_rgb) {

    f32 frac[16];
    f32 grid_pos[16];
    s32 cell_x;
    s32 cell_z;
    TerrainHeader *terrain_data;
    u8 *pal_rgb;

    s32 neg_x;
    s32 neg_z;

    grid_pos[0] = (world_x + ((BfnTerrainState *)g_terrain_state)->neg_origin.x) * ((BfnTerrainState *)g_terrain_state)->inv_scale.x * 0.25f;
    grid_pos[1] = (world_z + ((BfnTerrainState *)g_terrain_state)->neg_origin.z) * ((BfnTerrainState *)g_terrain_state)->inv_scale.z * 0.25f;
    neg_x = 0;
    if (!(grid_pos[0] >= 0.0f)) {
        neg_x = 1;
    }
    cell_x = (s32)grid_pos[0] - neg_x;
    neg_z = 0;
    if (!(grid_pos[1] >= 0.0f)) {
        neg_z = 1;
    }
    cell_z = (s32)grid_pos[1] - neg_z;
    frac[0] = grid_pos[0] - (f32)cell_x;
    frac[1] = frac[1] - (f32)cell_z;

    terrain_data = F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader);
    pal_rgb = F5_PTR_GET(terrain_data->palettes, TilePalette)[F5_PTR_GET(terrain_data->tiles, TerrainTileCell)[(cell_x / 4) + (cell_z / 4) * terrain_data->tiles_x].indices[(cell_x & 3) + (cell_z & 3) * 4]].raw;

    if (frac[1] < frac[0]) {
        out_rgb[0] = (u8)(u32)(((1.0f - frac[0]) * pal_rgb[0]) + ((frac[0] - frac[1]) * pal_rgb[3]) + (frac[1] * pal_rgb[9]));
        out_rgb[1] = (u8)(u32)(((1.0f - frac[0]) * pal_rgb[1]) + ((frac[0] - frac[1]) * pal_rgb[4]) + (frac[1] * pal_rgb[10]));
        out_rgb[2] = (u8)(u32)(((1.0f - frac[0]) * pal_rgb[2]) + ((frac[0] - frac[1]) * pal_rgb[5]) + (frac[1] * pal_rgb[11]));
    } else {
        out_rgb[0] = (u8)(u32)(((1.0f - frac[1]) * pal_rgb[0]) + ((frac[1] - frac[0]) * pal_rgb[6]) + (frac[0] * pal_rgb[9]));
        out_rgb[1] = (u8)(u32)(((1.0f - frac[1]) * pal_rgb[1]) + ((frac[1] - frac[0]) * pal_rgb[7]) + (frac[0] * pal_rgb[10]));
        out_rgb[2] = (u8)(u32)(((1.0f - frac[1]) * pal_rgb[2]) + ((frac[1] - frac[0]) * pal_rgb[8]) + (frac[0] * pal_rgb[11]));
    }
}

void terrain_dynlight_clear_prev(void) {

    TerrainHeader *hdr = F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, TerrainHeader);
    mem_zero_dcache(F5_PTR_GET(g_dynlight_prev_tile_map, void), hdr->tiles_x * hdr->tiles_z);
    g_dynlight_prev_count = 0;
}

void terrain_lighting_noop(void) {
}
