/* Merged Pure-C TU: overlay/terrain/heightmap (12 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "f5_fpu_intrinsics.h"
#include "types.h"
#include "bfn_vec3f.h"

typedef struct {
    F5_PTR_CELL(void) hdr;
} TerrainState;

typedef struct {
    u16 width;
    u8 pad2[0x1A];
    f32 sx;
    f32 sy;
    f32 sz;
    u8 pad28[0x28];
    F5_PTR_CELL(s8) heights;
} HmapNormalData;


typedef struct {
    u8 r, g, b;
    s8 a;
} TerrCol;

typedef struct {
    u16 width;
    u16 height;
    u16 maxX;
    u16 maxZ;
    u8 pad8[0x48];
    F5_PTR_CELL(u8) heights;
} HmapBakeData;

typedef struct {
    f32 x;
    f32 y;
} Vec2f;

typedef struct {
    u8 r, g, b, a;
} Color4;

typedef struct {
    u16 width;
    u16 height;
    u16 tiles_x;
    u16 tiles_z;
    u8 pad8[0x48];
    F5_PTR_CELL(u8) heights;
} HmapLodHdr;

typedef struct {
    u8 pad0[8];
    f32 inv_scale_x;
    f32 padC;
    f32 inv_scale_z;
    f32 offset_x;
    f32 pad18;
    f32 offset_z;
} HmapRingUpdateState;

typedef struct {
    u8 pad0[0x80];
    f32 cam_x;
    u8 pad84[4];
    f32 cam_z;
} HmapRingCamera;

typedef struct {
    u8 pad0[0x44C];
    f32 light_color;
    u8 light_r;
    u8 light_g;
    u8 light_b;
} EnvLightingState;

typedef struct {
    f32 x, y, z;
} HmapRingVec3f;

typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(void) camera;
    HmapRingVec3f inv_scale;
    HmapRingVec3f offset;
} HmapRingUpdateView;

typedef struct {
    f32 x;
    f32 z;
} HmapVec2f;

typedef struct {
    HmapVec2f pos;
    u8 pad8[0x38];
} HmapPosPad;

typedef struct {
    f32 x, y, z;
} HmapLoadVec3f;

typedef struct {
    u8 pad0[0x14];
    u32 row_offs;
    u32 spans_off;
} HmapWaterHdr;

typedef struct {
    u8 pad0[0xA];
    u16 water_count;
    u8 padC[4];
    HmapLoadVec3f origin;
    HmapLoadVec3f scale;
    HmapLoadVec3f offset2;
    HmapLoadVec3f ambient;
    HmapLoadVec3f light;
    Color4 color;
    F5_PTR_CELL(void) heights;
    F5_PTR_CELL(void) tiles;
    u8 pad58[8];
    F5_PTR_CELL(HmapWaterHdr) water;
    F5_PTR_CELL(void) palettes;
    F5_PTR_CELL(void) lights;
    F5_PTR_CELL(void) light_cell_offs;
    F5_PTR_CELL(void) light_lists;
} HmapFileHdr;

typedef struct {
    F5_PTR_CELL(HmapFileHdr) hdr;
    u32 pad4;
    HmapLoadVec3f inv_scale;
    HmapLoadVec3f offset;
} HmapLoadState;

typedef struct {
    F5_PTR_CELL(u16) dims;
    u32 pad4;
    f32 inv_scale_x;
    f32 padC;
    f32 inv_scale_z;
    f32 offset_x;
    f32 pad18;
    f32 offset_z;
} HmapAllocState;

typedef struct {
    f32 x;
    f32 z;
    u8 pad8[0x38];
} HmapAllocPosPad;

extern s32 g_hmap_vtx_plane_size;
extern s32 g_hmap_ring_width;
extern s32 g_hmap_ring_origin_x;
extern s32 g_hmap_ring_origin_z;
extern s32 g_hmap_ring_mask_west;
extern s32 g_hmap_ring_mask_east;
extern s32 g_hmap_ring_mask_south;
extern s32 g_hmap_ring_mask_north;
extern s32 g_hmap_ring_tiles;
extern u8 g_is_low_ram_4mb;
extern u8 g_has_water;
extern u8 g_env_lighting_state[];
extern s32 g_hmap_dummy_data;
extern s32 g_hmap_dummy_hdr;
extern s32 g_data_drive;
extern u8 g_current_level_id;
extern const char k_str_level_lv_w_hmp[];
extern const char k_str_level_ld2_hmp[];
extern s32 g_hmap_vtx_initialized;
extern s32 g_hmap_vtx_unlit_buf;
extern s32 g_hmap_water_buf_a;
extern s32 g_hmap_water_buf_b;
extern s32 g_hmap_vtx_rows[2];

extern void terrain_light_tile_bake(TerrCol *, s32, s32, s32, s32, void *);
extern void terrain_dynlight_clear_prev(void);
extern Color4 *heap_alloc(u32, s32);
extern void heap_free(void *);
extern void mem_zero_dcache();
extern s32 drive_ring_post_open(s32, s32, char *, s32);
extern void drive_ring_post_close(s32);
extern void drive_ring_post_read(s32, s32, s32, s32, void *);
extern s32 drive_entry_stored_size(s32, char *);
extern void sprintf(char *, char *, ...);
extern void terrain_tex_cache_init(void);

extern u32 g_terrain_state[];
extern F5Ptr32 g_hmap_normal_scratch;
extern F5_PTR_CELL(void) g_hmap_vtx_buf[2];
extern F5_PTR_CELL(void) g_hmap_ring_ptr[2];
extern s32 g_hmap_ring_wrap_row[2];
extern u8 g_hmap_cam_tile_x[];
extern u8 g_hmap_cam_tile_z[];
extern u8 g_hmap_prev_cam_xz[];

void heightmap_calc_tile_normals(s32 tile_x, s32 tile_z, s32 lod_shift) {

    s32 cur_z;
    f32 dz_f;
    s32 step = 1 << lod_shift;
    HmapNormalData *hm = F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapNormalData);
    s32 x0 = step * (tile_x << 2);
    HmapNormalData *hm_cur;
    f32 sxy = (double)(hm->sx * hm->sy);
    f32 syz = hm->sy * hm->sz;
    f32 ny = (((f32)(step * 8)) * hm->sx) * hm->sz;
    int zero;
    s32 z = step * (tile_z << 2);
    Vec3f *base = F5_PTR(Vec3f, g_hmap_normal_scratch);
    s32 stride = hm->width + 1;
    s32 row;
    s32 col;
    for (row = 0; row < 4; row++) {
        s32 x = x0;
        for (col = 0; col < 4; col++) {
            s32 xm = 0;
            s32 zm;
            s32 h_left;
            s32 h_right;
            s32 h_down;
            s32 h_up;
            f32 nx;
            f32 nz;
            f32 inv_len;
            Vec3f *out = &base[(row * 4) + col];
            if ((x - step) > 0) {
                xm = x - step;
            }
            hm_cur = hm;
            h_left = F5_PTR_GET(hm_cur->heights, s8)[xm + (z * stride)];
            zero = 0;
            h_right = F5_PTR_GET(hm_cur->heights, s8)[(x + step) + (z * stride)];
            zm = 0;
            cur_z = z;
            if ((cur_z - step) > zero) {
                zm = cur_z - step;
            }
            h_down = F5_PTR_GET(hm_cur->heights, s8)[x + (zm * stride)];
            h_up = F5_PTR_GET(hm_cur->heights, s8)[x + ((cur_z + step) * stride)];
            nx = (out->x = ((f32)(h_left - h_right)) * syz);
            out->y = ny;
            dz_f = (f32)(h_down - h_up);
            nz = (out->z = dz_f * sxy);
            inv_len = 1.0f / sqrtf(((nx * nx) + (ny * ny)) + (nz * nz));
            out->x = out->x * inv_len;
            out->y = ny * inv_len;
            out->z = out->z * inv_len;
            x += step;
        }
        z += step;
    }
}

void heightmap_bake_tile(TerrCol *dst_vtx, s32 lod_level, s32 wrap_row, s32 row_stride, s32 tile_x, s32 tile_z, s32 lod_shift) {

    TerrCol tmp_lit[16];
    TerrCol tmp_unlit[16];
    s32 i;
    s32 off;

    if (tile_x >= 0 && tile_x <= F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapBakeData)->maxX && tile_z >= 0 && tile_z <= F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapBakeData)->maxZ) {
        if (tile_x < F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapBakeData)->maxX && tile_z < F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapBakeData)->maxZ) {
            heightmap_calc_tile_normals(tile_x, tile_z, lod_shift);
            terrain_light_tile_bake(dst_vtx, lod_level, row_stride, tile_x, tile_z, F5_PTR(void, g_hmap_normal_scratch));
        } else if (tile_x == F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapBakeData)->maxX) {
            TerrCol *src = dst_vtx - 1;
            for (i = 0; i < (tile_z < F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapBakeData)->maxZ ? 4 : 1); i++) {
                s32 raw_h = F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapBakeData)->heights, u8)[tile_x * 4 + (tile_z * 4 + i) * (F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapBakeData)->width + 1)];
                s8 h_bias = (s8)(raw_h - 128);
                off = (3 - i) * row_stride;
                tmp_lit[0] = src[off];
                tmp_lit[0].a = h_bias;
                dst_vtx[off] = tmp_lit[0];
                if (lod_level == 0) {
                    tmp_unlit[0] = dst_vtx[g_hmap_vtx_plane_size + off];
                    tmp_unlit[0].a = h_bias;
                    dst_vtx[g_hmap_vtx_plane_size + off] = tmp_unlit[0];
                }
            }
            {
                s32 da = off ^ row_stride;
                s32 db = da ^ tile_x;
                da ^= db;
            }
        } else {
            TerrCol *src;
            dst_vtx += row_stride * 3;
            src = dst_vtx + row_stride;
            if (wrap_row != 0) {
                src -= g_hmap_ring_width * g_hmap_ring_width;
            }
            for (i = 0; i < 4; i++) {
                s32 raw_h = F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapBakeData)->heights, u8)[tile_x * 4 + i + tile_z * 4 * (F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapBakeData)->width + 1)];
                s8 h_bias = (s8)(raw_h - 128);
                tmp_lit[0] = src[i];
                tmp_lit[0].a = h_bias;
                dst_vtx[i] = tmp_lit[0];
                if (lod_level == 0) {
                    tmp_unlit[0] = src[g_hmap_vtx_plane_size + i];
                    tmp_unlit[0].a = h_bias;
                    dst_vtx[g_hmap_vtx_plane_size + i] = tmp_unlit[0];
                }
            }
        }
    }
}

static inline s32 floor_f32(f32 value) {
    s32 neg = 0;
    if (!(value >= 0.0f)) {
        neg = 1;
    }
    return (s32)value - neg;
}

void heightmap_ring_init(Vec2f *cam_grid_pos) {

    s32 half;
    s32 cam_tile_x;
    s32 cam_tile_z;
    s32 tz;
    s32 tx;
    s32 ew_mask;
    s32 ns_mask;

    terrain_dynlight_clear_prev();
    F5_PTR_SET(g_hmap_ring_ptr[0], void, F5_PTR_GET(g_hmap_vtx_buf[0], u32) + *F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, u16));
    half = g_hmap_ring_tiles / 2;
    g_hmap_ring_origin_x = half;
    g_hmap_ring_origin_z = half;
    g_hmap_ring_wrap_row[0] = half;

    cam_tile_x = floor_f32(cam_grid_pos->x) / 4;
    cam_tile_z = floor_f32(cam_grid_pos->y) / 4;
    (*(s32 *)g_hmap_cam_tile_x) = cam_tile_x;
    (*(s32 *)g_hmap_cam_tile_z) = cam_tile_z;

    for (tz = 0; tz < g_hmap_ring_tiles; tz++) {
        for (tx = 0; tx < g_hmap_ring_tiles; tx++) {
            s32 world_tx = cam_tile_x - g_hmap_ring_origin_x + tx;
            s32 world_tz = cam_tile_z - g_hmap_ring_origin_z + tz;
            heightmap_bake_tile(
                F5_PTR_GET(g_hmap_ring_ptr[0], u32) + tx * 4 + ((g_hmap_ring_tiles - 1 - tz) << 2) * g_hmap_ring_width,
                0,
                0,
                g_hmap_ring_width,
                world_tx,
                world_tz,
                0
            );
        }
    }

    ew_mask = (1 << (g_hmap_ring_tiles - 2)) - 1;
    g_hmap_ring_mask_east = ew_mask;
    g_hmap_ring_mask_west = ew_mask;
    ns_mask = (1 << g_hmap_ring_tiles) - 1;
    g_hmap_ring_mask_south = ns_mask;
    g_hmap_ring_mask_north = ns_mask;
    (*(Vec2f *)g_hmap_prev_cam_xz) = *cam_grid_pos;
}

static inline u32 *wrap_row_a(u32 *base, s32 row, s32 wrap_limit) {
    s32 shifted = row << 2;
    s32 w = g_hmap_ring_width;
    s32 off = shifted * w;
    return base + ((wrap_limit < row) ? (off - w * w) : off);
}

static inline u32 *wrap_row_b(u32 *base, s32 row, s32 wrap_limit) {
    s32 w = g_hmap_ring_width;
    s32 off = row << 2;
    off *= w;
    return base + ((wrap_limit < row) ? (off - w * w) : off);
}

void heightmap_ring_step_edge(s32 is_vertical, s32 enabled, s32 reverse_dir, s32 *edge_mask, s32 tile_count, s32 start_tx, s32 start_tz, s32 ring_offset, s32 wrap_limit) {

    s32 full_mask;
    s32 wrap_flag;
    s32 tile_x;
    s32 tile_z;
    u32 *dst_vtx;

    if (!enabled) {
        return;
    }

    full_mask = (1 << tile_count) - 1;
    if (*edge_mask == full_mask) {
        return;
    }

    if (reverse_dir) {
        s32 bit;
        s32 slot_idx;
        s32 mask = *edge_mask;

        for (bit = tile_count - 1; bit >= 0; bit--) {
            if (((mask >> bit) ^ 1) & 1) {
                break;
            }
        }
        bit++;
        slot_idx = tile_count - bit;
        dst_vtx = F5_PTR_GET(g_hmap_ring_ptr[0], u32) + ring_offset;
        *edge_mask |= (1 << tile_count) >> (slot_idx + 1);

        if (is_vertical) {
            tile_x = start_tx;
            tile_z = start_tz - (tile_count - slot_idx);
            dst_vtx = wrap_row_a(dst_vtx, tile_count - slot_idx, wrap_limit);
            wrap_flag = (wrap_limit == (tile_count - slot_idx));
        } else {
            tile_x = start_tx + slot_idx;
            tile_z = start_tz;
            dst_vtx += slot_idx * 4;
            wrap_flag = 0;
        }
    } else {
        s32 bit;
        s32 mask = *edge_mask;

        for (bit = 0; bit < tile_count; bit++) {
            if (((mask >> bit) ^ 1) & 1) {
                break;
            }
        }
        dst_vtx = F5_PTR_GET(g_hmap_ring_ptr[0], u32) + ring_offset;
        *edge_mask |= 1 << bit;

        if (is_vertical) {
            s32 row;
            tile_z = start_tz - (bit + 1);
            row = bit + 1;
            tile_x = start_tx;
            dst_vtx = wrap_row_b(dst_vtx, row, wrap_limit);
            wrap_flag = (wrap_limit == row);
        } else {
            s32 next = bit + 1;
            s32 col = tile_count - next;
            tile_x = start_tx + col;
            tile_z = start_tz;
            dst_vtx += col * 4;
            wrap_flag = 0;
        }
    }

    heightmap_bake_tile(dst_vtx, 0, wrap_flag, g_hmap_ring_width, tile_x, tile_z, 0);
}

void heightmap_ring_stream_edges(s32 cam_tx, s32 cam_tz, s32 move_east, s32 move_north) {
    s32 ring_tiles = g_hmap_ring_tiles;
    s32 half = ring_tiles / 2;
    s32 wrap_limit = (g_hmap_ring_origin_z + half) % ring_tiles;

    heightmap_ring_step_edge(1, move_east, move_north ^ 1, &g_hmap_ring_mask_east, ring_tiles - 2, cam_tx + half, cam_tz + half, ring_tiles * 4 - 4, wrap_limit);
    heightmap_ring_step_edge(1, move_east ^ 1, move_north ^ 1, &g_hmap_ring_mask_west, ring_tiles - 2, cam_tx - half, cam_tz + half, 0, wrap_limit);
    heightmap_ring_step_edge(0, move_north, move_east ^ 1, &g_hmap_ring_mask_north, ring_tiles, cam_tx - half, cam_tz + half, 0, wrap_limit);
    heightmap_ring_step_edge(0, move_north ^ 1, move_east ^ 1, &g_hmap_ring_mask_south, ring_tiles, cam_tx - half, cam_tz - half,
                  (wrap_limit == ring_tiles - 1) ? (wrap_limit * (g_hmap_ring_width << 2)) : -(g_hmap_ring_width << 2), wrap_limit);
}

void heightmap_bake_full_lod(s32 lod_level) {
    extern s32 g_hmap_vtx_stride[];

    s32 tx, tz;

    if (lod_level == 1) {
        Color4 *tile_buf = heap_alloc(0x40, 0);

        for (tz = 0; tz < F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->tiles_z; tz++) {
            for (tx = 0; tx < F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->tiles_x; tx++) {
                s32 tz2;
                heightmap_bake_tile(tile_buf, 1, 0, 4, tx, tz, 0);
                F5_PTR_GET(g_hmap_vtx_buf[1], Color4)[tx * 2 + (((F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->height >> 1) - (tz2 = tz * 2 + 2)) + 2) * g_hmap_vtx_stride[1]] = tile_buf[12];
                F5_PTR_GET(g_hmap_vtx_buf[1], Color4)[tx * 2 + (((F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->height >> 1) - tz2) + 2) * g_hmap_vtx_stride[1] + 1] = tile_buf[14];
                F5_PTR_GET(g_hmap_vtx_buf[1], Color4)[tx * 2 + (((F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->height >> 1) - tz2) + 1) * g_hmap_vtx_stride[1]] = tile_buf[4];
                F5_PTR_GET(g_hmap_vtx_buf[1], Color4)[tx * 2 + (((F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->height >> 1) - tz2) + 1) * g_hmap_vtx_stride[1] + 1] = tile_buf[6];

                {
                    s32 tiles_z = F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->tiles_z;
                    if (tz == tiles_z - 1) {
                        s32 h_bl = F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->heights, u8)[tx * 4 + tiles_z * ((F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->width + 1) << 2)] - 0x80;
                        s32 h_bm;
                        tile_buf[0].a = h_bl;
                        h_bm = F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->heights, u8)[tx * 4 + tiles_z * ((F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->width + 1) << 2) + 2] - 0x80;
                        tile_buf[2].a = h_bm;
                        F5_PTR_GET(g_hmap_vtx_buf[1], Color4)[tx * 2 + ((F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->height >> 1) - tz2) * g_hmap_vtx_stride[1]] = tile_buf[0];
                        F5_PTR_GET(g_hmap_vtx_buf[1], Color4)[tx * 2 + ((F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->height >> 1) - tz2) * g_hmap_vtx_stride[1] + 1] = tile_buf[2];
                    }
                }

                if (tx == F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->tiles_x - 1) {
                    s32 h_tr = F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->heights, u8)[tx * 4 + tz * ((F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->width + 1) << 2) + 4] - 0x80;
                    s32 h_mr;
                    tile_buf[15].a = h_tr;
                    h_mr = F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->heights, u8)[tx * 4 + (tz * 4 + 2) * (F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->width + 1) + 4] - 0x80;
                    tile_buf[7].a = h_mr;
                    F5_PTR_GET(g_hmap_vtx_buf[1], Color4)[tx * 2 + (((F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->height >> 1) - tz2) + 2) * g_hmap_vtx_stride[1] + 2] = tile_buf[15];
                    F5_PTR_GET(g_hmap_vtx_buf[1], Color4)[tx * 2 + (((F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->height >> 1) - tz2) + 1) * g_hmap_vtx_stride[1] + 2] = tile_buf[7];
                }
            }
        }

        {
            s32 h_corner = F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->heights, u8)[tx * 4 + tz * ((F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->width + 1) << 2)] - 0x80;
            tile_buf[3].a = h_corner;
        }
        F5_PTR_GET(g_hmap_vtx_buf[1], Color4)[tx * 2 + ((F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->height >> 1) - tz * 2) * g_hmap_vtx_stride[1]] = tile_buf[3];
        heap_free(tile_buf);
    } else {
        for (tz = 0; tz <= F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->tiles_z; tz++) {
            for (tx = 0; tx <= F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->tiles_x; tx++) {
                s32 tz_next = tz + 1;
                heightmap_bake_tile(F5_PTR_GET(g_hmap_vtx_buf[0], Color4) + tx * 4 + ((F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, HmapLodHdr)->tiles_z - tz_next) * 4 + 1) * g_hmap_vtx_stride[0], 0, 0, g_hmap_vtx_stride[0], tx, tz, 0);
            }
        }
    }
}

void heightmap_ring_scroll(s32 new_tx, s32 new_tz, s32 move_east, s32 move_north) {

    g_hmap_ring_ptr[1] = g_hmap_ring_ptr[0];
    if (new_tx != (*(s32 *)g_hmap_cam_tile_x)) {
        if (move_east != 0) {
            F5_PTR_ADD(g_hmap_ring_ptr[0], u8, 0x10);
            g_hmap_ring_origin_x += 1;
            g_hmap_ring_mask_east = 0;
            g_hmap_ring_mask_west = (1 << (g_hmap_ring_tiles - 2)) - 1;
            g_hmap_ring_mask_north = (g_hmap_ring_mask_north << 1) & ((1 << g_hmap_ring_tiles) - 1);
            g_hmap_ring_mask_south = (g_hmap_ring_mask_south << 1) & ((1 << g_hmap_ring_tiles) - 1);
        } else {
            F5_PTR_ADD(g_hmap_ring_ptr[0], u8, -0x10);
            g_hmap_ring_origin_x -= 1;
            g_hmap_ring_mask_west = 0;
            g_hmap_ring_mask_east = (1 << (g_hmap_ring_tiles - 2)) - 1;
            g_hmap_ring_mask_north >>= 1;
            g_hmap_ring_mask_south >>= 1;
        }
    }
    if (new_tz != (*(s32 *)g_hmap_cam_tile_z)) {
        if (move_north != 0) {
            g_hmap_ring_origin_z += 1;
            if (g_hmap_ring_origin_z == g_hmap_ring_tiles) {
                g_hmap_ring_origin_z = 0;
            }
            F5_PTR_ADD(g_hmap_ring_ptr[0], u8, -(g_hmap_ring_width * 16));
            if (g_hmap_ring_origin_z == g_hmap_ring_tiles / 2 + 1) {
                F5_PTR_ADD(g_hmap_ring_ptr[0], u8, g_hmap_ring_width * g_hmap_ring_width * 4);
            }
            g_hmap_ring_mask_north = 0;
            g_hmap_ring_mask_south = (g_hmap_ring_mask_west & ((1 << (g_hmap_ring_tiles - 3)) << 2))
                       | ((1 << (g_hmap_ring_tiles - 1)) - 2)
                       | ((g_hmap_ring_mask_east & (1 << (g_hmap_ring_tiles - 3))) >> (g_hmap_ring_tiles - 3));
            g_hmap_ring_mask_west = (g_hmap_ring_mask_west << 1) & ((1 << (g_hmap_ring_tiles - 2)) - 1);
            g_hmap_ring_mask_east = (g_hmap_ring_mask_east << 1) & ((1 << (g_hmap_ring_tiles - 2)) - 1);
        } else {
            g_hmap_ring_origin_z -= 1;
            if (g_hmap_ring_origin_z < 0) {
                g_hmap_ring_origin_z = g_hmap_ring_tiles - 1;
            }
            F5_PTR_ADD(g_hmap_ring_ptr[0], u8, g_hmap_ring_width * 16);
            if (g_hmap_ring_origin_z == g_hmap_ring_tiles / 2) {
                F5_PTR_ADD(g_hmap_ring_ptr[0], u8, -(g_hmap_ring_width * g_hmap_ring_width * 4));
            }
            g_hmap_ring_mask_south = 0;
            g_hmap_ring_mask_north = ((g_hmap_ring_mask_west & 1) << (g_hmap_ring_tiles - 1))
                       | ((1 << (g_hmap_ring_tiles - 1)) - 2)
                       | (g_hmap_ring_mask_east & 1);
            g_hmap_ring_mask_west >>= 1;
            g_hmap_ring_mask_east >>= 1;
        }
    }
    g_hmap_ring_wrap_row[1] = g_hmap_ring_wrap_row[0];
    g_hmap_ring_wrap_row[0] = g_hmap_ring_origin_z;
}

void heightmap_ring_update(HmapRingUpdateView *view) {

    HmapPosPad cam_grid;
    HmapRingCamera *cam = (HmapRingCamera *)F5_PTR_GET(view->camera, void);
    f32 grid_x = (cam->cam_x + ((HmapRingUpdateState *)g_terrain_state)->offset_x) * ((HmapRingUpdateState *)g_terrain_state)->inv_scale_x * 0.25f;
    f32 grid_z;
    s32 move_east;
    s32 move_north;
    s32 neg;
    s32 floor_x;
    s32 floor_z;
    s32 tile_x;
    s32 tile_z;
    s32 prev_tx;
    s32 prev_tz;

    cam_grid.pos.x = grid_x;
    grid_z = (cam->cam_z + ((HmapRingUpdateState *)g_terrain_state)->offset_z) * ((HmapRingUpdateState *)g_terrain_state)->inv_scale_z * 0.25f;
    move_east = 1;
    cam_grid.pos.z = grid_z;
    if (!(((HmapVec2f *)g_hmap_prev_cam_xz)->x < grid_x)) {
        move_east = 0;
    }
    move_north = 1;
    if (!(((HmapVec2f *)g_hmap_prev_cam_xz)->z < grid_z)) {
        move_north = 0;
    }
    neg = 0;
    if (!(grid_x >= 0.0f)) {
        neg = 1;
    }
    floor_x = (s32)grid_x - neg;
    if (floor_x < 0) {
        floor_x += 3;
    }
    tile_x = floor_x >> 2;
    neg = 0;
    if (!(grid_z >= 0.0f)) {
        neg = 1;
    }
    floor_z = (s32)grid_z - neg;
    if (floor_z < 0) {
        floor_z += 3;
    }
    tile_z = floor_z >> 2;
    if (g_is_low_ram_4mb != 0) {
        heightmap_ring_scroll(tile_x, tile_z, move_east, move_north);
    }
    prev_tx = ((s32 *)g_hmap_cam_tile_x)[0];
    prev_tz = ((s32 *)g_hmap_cam_tile_z)[0];
    ((s32 *)g_hmap_cam_tile_x)[0] = tile_x;
    ((s32 *)g_hmap_cam_tile_z)[0] = tile_z;
    ((s32 *)g_hmap_cam_tile_x)[1] = prev_tx;
    ((s32 *)g_hmap_cam_tile_z)[1] = prev_tz;
    (*(HmapVec2f *)g_hmap_prev_cam_xz) = cam_grid.pos;
    if (g_is_low_ram_4mb != 0) {
        heightmap_ring_stream_edges(tile_x, tile_z, move_east, move_north);
        heightmap_ring_stream_edges(tile_x, tile_z, move_east, move_north);
    }
}

static __inline__ void vec_set(HmapLoadVec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void heightmap_init_default(void) {

    HmapFileHdr *dummy_hdr;
    f32 *inv_scale_ptr;
    f32 zero;

    mem_zero_dcache(&g_hmap_dummy_data, 0x50);
    dummy_hdr = (HmapFileHdr *)&g_hmap_dummy_hdr;
    mem_zero_dcache(dummy_hdr, 0x74);
    F5_PTR_SET(dummy_hdr->tiles, void, &g_hmap_dummy_data);
    F5_PTR_SET(dummy_hdr->heights, void, &g_hmap_dummy_data);
    inv_scale_ptr = (f32 *)&((HmapLoadState *)g_terrain_state)->inv_scale;
    F5_PTR_STORE(inv_scale_ptr - 2, HmapFileHdr, dummy_hdr);
    g_has_water = 0;

    zero = 0.0f;

    dummy_hdr->color.a = 0xFF;
    dummy_hdr->color.b = 0xFF;
    dummy_hdr->color.g = 0xFF;
    dummy_hdr->color.r = 0xFF;
    ((EnvLightingState *)g_env_lighting_state)->light_b = 0xFF;
    ((EnvLightingState *)g_env_lighting_state)->light_g = 0xFF;
    ((EnvLightingState *)g_env_lighting_state)->light_r = 0xFF;

    vec_set(&dummy_hdr->origin, zero, zero, zero);
    vec_set(&dummy_hdr->scale, 1.5f, 1.0f, 1.5f);

    dummy_hdr->offset2.x = 255.0f;
    dummy_hdr->offset2.y = 255.0f;
    dummy_hdr->offset2.z = 255.0f;

    dummy_hdr->light.x = 255.0f;
    dummy_hdr->light.y = 255.0f;
    dummy_hdr->light.z = 255.0f;

    vec_set(&dummy_hdr->ambient, zero, 1.0f, zero);

    vec_set(&((HmapLoadState *)g_terrain_state)->inv_scale, 1.0f, 1.0f, 1.0f);
    vec_set(&((HmapLoadState *)g_terrain_state)->offset, zero, zero, zero);
    ((EnvLightingState *)g_env_lighting_state)->light_color = zero;
}

const char k_str_level_lv_w_hmp[16] = "level/lv_w/hmp";
const char k_str_level_ld2_hmp[16] = "level/l%02d/hmp";

static __inline__ void vec_set_u9(HmapLoadVec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void heightmap_load_level(void) {

    char path_buf[0x40];
    s32 file_size;
    s32 file_handle;
    u32 hdr_base;
    s32 i;

    sprintf(path_buf, (g_current_level_id == 0) ? k_str_level_lv_w_hmp : k_str_level_ld2_hmp, g_current_level_id);
    file_size = drive_entry_stored_size(g_data_drive, path_buf);
    F5_PTR_SET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr, heap_alloc(file_size, 0));
    file_handle = drive_ring_post_open(0, g_data_drive, path_buf, 0);
    drive_ring_post_read(0, file_handle, 0, file_size, F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr));
    drive_ring_post_close(file_handle);

    hdr_base = (u32)F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr);
    vec_set_u9(&((HmapLoadState *)g_terrain_state)->inv_scale,
            1.0f / F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->scale.x,
            1.0f / F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->scale.y,
            1.0f / F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->scale.z);
    vec_set_u9(&((HmapLoadState *)g_terrain_state)->offset,
            -F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->origin.x,
            -F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->origin.y,
            -F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->origin.z);

    if (F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->heights, void) != NULL) {
        F5_PTR_SET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->heights, void, (void *)((u32)F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->heights, void) + hdr_base));
    }
    if (F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->tiles, void) != NULL) {
        F5_PTR_SET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->tiles, void, (void *)((u32)F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->tiles, void) + hdr_base));
    }
    if (F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->palettes, void) != NULL) {
        F5_PTR_SET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->palettes, void, (void *)((u32)F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->palettes, void) + hdr_base));
    }
    if (F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->lights, void) != NULL) {
        F5_PTR_SET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->lights, void, (void *)((u32)F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->lights, void) + hdr_base));
    }
    if (F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->light_cell_offs, void) != NULL) {
        F5_PTR_SET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->light_cell_offs, void, (void *)((u32)F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->light_cell_offs, void) + hdr_base));
    }
    if (F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->light_lists, void) != NULL) {
        F5_PTR_SET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->light_lists, void, (void *)((u32)F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->light_lists, void) + hdr_base));
    }

    g_has_water = (F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->water_count != 0);
    if (F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->scale.x > 10.0f) {
        g_has_water = 0;
    }
    if (F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->water, HmapWaterHdr) != NULL) {
        F5_PTR_SET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->water, HmapWaterHdr, (HmapWaterHdr *)((u32)F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->water, HmapWaterHdr) + hdr_base));
    }
    for (i = 0; i < F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->water_count; i++) {
        if (F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->water, HmapWaterHdr)[i].row_offs != 0) {
            F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->water, HmapWaterHdr)[i].row_offs += hdr_base;
        }
        if (F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->water, HmapWaterHdr)[i].spans_off != 0) {
            F5_PTR_GET(F5_PTR_GET(((HmapLoadState *)g_terrain_state)->hdr, HmapFileHdr)->water, HmapWaterHdr)[i].spans_off += hdr_base;
        }
    }
    terrain_tex_cache_init();
    g_hmap_vtx_initialized = 0;
}

void heightmap_alloc_vtx_buffers(f32 *cam_pos) {
    extern s32 g_hmap_vtx_stride[2];

    HmapAllocPosPad grid_pos;

    if (g_hmap_vtx_initialized == 0) {
        s32 lod1_stride;
        s32 lod1_rows;
        s32 normal_buf = heap_alloc(0xC0, 0);
        g_hmap_normal_scratch = normal_buf;
        lod1_stride = ((F5_PTR_GET(((HmapAllocState *)g_terrain_state)->dims, u16)[0] >> 1) + 2) & ~1;
        lod1_rows = (F5_PTR_GET(((HmapAllocState *)g_terrain_state)->dims, u16)[1] >> 1) + 1;
        g_hmap_vtx_stride[1] = lod1_stride;
        g_hmap_vtx_rows[1] = lod1_rows;
        F5_PTR_SET(g_hmap_vtx_buf[1], void, (void *)heap_alloc(lod1_stride * (lod1_rows << 2), 0));
        heightmap_bake_full_lod(1);
        if (g_is_low_ram_4mb != 0) {
            s32 plane_size;
            s32 alloc_bytes;
            s32 ring_buf;
            g_hmap_ring_width = 0x4C;
            g_hmap_vtx_stride[0] = 0x4C;
            g_hmap_ring_tiles = 0x13;
            g_hmap_vtx_plane_size = (F5_PTR_GET(((HmapAllocState *)g_terrain_state)->dims, u16)[0] * 2) + 0x1690;
            plane_size = g_hmap_vtx_plane_size;
            if (g_has_water != 0) {
                alloc_bytes = plane_size * 0x10;
            } else {
                alloc_bytes = plane_size * 8;
            }
            ring_buf = heap_alloc(alloc_bytes, 0);
            F5_PTR_SET(g_hmap_vtx_buf[0], void, (void *)ring_buf);
            g_hmap_water_buf_a = ring_buf + (g_hmap_vtx_plane_size * 8);
            g_hmap_water_buf_b = ring_buf + (g_hmap_vtx_plane_size * 0xC);
        } else {
            s32 lod0_stride = (F5_PTR_GET(((HmapAllocState *)g_terrain_state)->dims, u16)[0] + 2) & ~1;
            s32 lod0_rows = F5_PTR_GET(((HmapAllocState *)g_terrain_state)->dims, u16)[1] + 1;
            s32 lod0_plane = lod0_stride * lod0_rows;
            s32 lod0_buf;
            g_hmap_vtx_stride[0] = lod0_stride;
            g_hmap_vtx_rows[0] = lod0_rows;
            g_hmap_vtx_plane_size = lod0_plane;
            lod0_buf = heap_alloc(lod0_plane * 8, 0);
            F5_PTR_SET(g_hmap_vtx_buf[0], void, (void *)lod0_buf);
            g_hmap_vtx_unlit_buf = lod0_buf + (g_hmap_vtx_plane_size * 4);
            if (g_has_water != 0) {
                s32 water_buf = heap_alloc(g_hmap_vtx_plane_size * 8, 0);
                g_hmap_water_buf_a = water_buf;
                g_hmap_water_buf_b = water_buf + (g_hmap_vtx_plane_size * 4);
            }
            heightmap_bake_full_lod(0);
        }
        g_hmap_vtx_initialized = 1;
    }
    if (g_is_low_ram_4mb != 0) {
        grid_pos.x = (cam_pos[0] + ((HmapAllocState *)g_terrain_state)->offset_x) * ((HmapAllocState *)g_terrain_state)->inv_scale_x * 0.25f;
        grid_pos.z = (cam_pos[2] + ((HmapAllocState *)g_terrain_state)->offset_z) * ((HmapAllocState *)g_terrain_state)->inv_scale_z * 0.25f;
        heightmap_ring_init(&grid_pos);
    }
}

void heightmap_shutdown_noop(void) {
}
