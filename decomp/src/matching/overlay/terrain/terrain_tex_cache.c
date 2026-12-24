/* Merged Pure-C TU: overlay/terrain/terrain_tex_cache (10 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_vec3f.h"


typedef struct {
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
} RectI;

typedef struct {
    s32 x0;
    s32 x1;
    s32 z0;
    s32 z1;
} TerrainTileRect;

typedef struct {
    s32 flags;
    u8 cells[16];
} TerrainTileCells;

typedef struct {
    u16 tile_w;
    u16 tile_h;
    u16 grid_w;
    u16 grid_h;
    u16 tex_count;
    u8 pad0A[0x4A];
    F5_PTR_CELL(TerrainTileCells) tiles;
    u8 pad58[4];
    F5_PTR_CELL(u16) texmat_ids;
} TerrainHeader;

typedef struct {
    F5_PTR_CELL(TerrainHeader) hdr;
    s32 flags;
    f32 inv_scale_x;
    f32 inv_scale_y;
    f32 inv_scale_z;
    f32 offset_x;
    f32 offset_y;
    f32 offset_z;
    u8 pad20[0x44];
    u8 coldtbl_ctx[0x10];
    u8 pad74[0x34];
    f32 stream_radius;
} TerrainState;

typedef struct {
    u16 tag;
    u16 pad2;
    s32 flags;
} TerrainTexPackEntry;

extern u16 g_terrain_tex_refcounts[];
extern u32 g_terrain_tex_loaded_bits[];
extern u8 g_current_level_id;
extern u8 g_is_low_ram_4mb;
extern const char k_str_level_ld2_tex[];
extern s32 g_terrain_tex_stream_flag;

extern void tpool_io_lock(void);
extern void tpool_io_unlock(void);
extern void obj_texture_instance_coldtbl_unregister(void *, u16);
extern Vec3f *camera_get_active(s32);
extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern void mem_zero_dcache(void *, s32);
extern void sprintf(char *, const char *, ...);
extern void *tpool_register_texture(void *);
extern TerrainTexPackEntry *tpool_tex_data_ptr(void *);
extern u16 tpool_get_texmat_id(void *);
extern TerrainTexPackEntry *asset_load_file(char *, s32);

extern u32 g_terrain_state[];
extern u8 g_terrain_tex_wanted_bits[];
extern void obj_texture_instance_coldtbl_register_slot(void *, u16, s32);
extern u8 g_terrain_tex_cur_rect[];

void terrain_tex_ref_col(s32 y0, s32 y1, s32 x) {

    s32 y = y0;
    u16 grid_w = F5_PTR_LOAD(g_terrain_state, TerrainHeader)->grid_w;
    TerrainTileCells *tile = &F5_PTR_GET(F5_PTR_LOAD(g_terrain_state, TerrainHeader)->tiles, TerrainTileCells)[(x >> 2) + ((y >> 2) * grid_w)];
    s32 cell_y = y & 3;
    s32 cell_x = x & 3;
    u8 *cell_ptr;

    if (cell_y == 0) {
        tile -= grid_w;
    }
    cell_ptr = &tile->cells[cell_x + (cell_y * 4)];
    if (y1 >= y) {
        do {
            s32 tex_idx;
            if (!(y & 3)) {
                tile += F5_PTR_LOAD(g_terrain_state, TerrainHeader)->grid_w;
                cell_ptr = &tile->cells[cell_x];
            }
            tex_idx = *cell_ptr;
            if (tex_idx != 0) {
                if (++g_terrain_tex_refcounts[tex_idx] == 1) {
                    ((u32 *)g_terrain_tex_wanted_bits)[tex_idx >> 5] |= 1 << (tex_idx & 0x1F);
                }
            }
            y += 1;
            cell_ptr += 4;
        } while (y1 >= y);
    }
}

static inline void add_row(s32 x0, s32 x1, s32 y) {

    s32 x;
    s32 row_off;
    TerrainTileCells *tile;
    u8 *cell_ptr;

    x = x0;
    tile = &F5_PTR_GET(F5_PTR_LOAD(g_terrain_state, TerrainHeader)->tiles, TerrainTileCells)[(x >> 2) + (y >> 2) * F5_PTR_LOAD(g_terrain_state, TerrainHeader)->grid_w];
    if ((x & 3) == 0) {
        tile--;
    }
    row_off = (y & 3) * 4;
    cell_ptr = &tile->cells[(x & 3) + row_off];
    for (; x <= x1; x++, cell_ptr++) {
        s32 tex_idx;
        if ((x & 3) == 0) {
            tile++;
            cell_ptr = &tile->cells[row_off];
        }
        tex_idx = *cell_ptr;
        if (tex_idx != 0) {
            if (++g_terrain_tex_refcounts[tex_idx] == 1) {
                ((F5Ptr32 *)g_terrain_tex_wanted_bits)[tex_idx >> 5] |= 1 << (tex_idx & 0x1F);
            }
        }
    }
}

void terrain_tex_ref_rect(RectI *rect) {
    s32 i;

    if ((rect->x1 - rect->x0) > (rect->y1 - rect->y0)) {
        for (i = rect->y0; i <= rect->y1; i++) {
            add_row(rect->x0, rect->x1, i);
        }
    } else {
        for (i = rect->x0; i <= rect->x1; i++) {
            terrain_tex_ref_col(rect->y0, rect->y1, i);
        }
    }
}

void terrain_tex_unref_col(s32 y0, s32 y1, s32 x) {

    s32 y = y0;
    u16 grid_w = F5_PTR_LOAD(g_terrain_state, TerrainHeader)->grid_w;
    TerrainTileCells *tile = &F5_PTR_GET(F5_PTR_LOAD(g_terrain_state, TerrainHeader)->tiles, TerrainTileCells)[(x >> 2) + ((y >> 2) * grid_w)];
    s32 cell_y = y & 3;
    s32 cell_x = x & 3;
    u8 *cell_ptr;

    if (cell_y == 0) {
        tile -= grid_w;
    }
    cell_ptr = &tile->cells[cell_x + (cell_y * 4)];
    if (y1 >= y) {
        do {
            s32 tex_idx;
            if (!(y & 3)) {
                tile += F5_PTR_LOAD(g_terrain_state, TerrainHeader)->grid_w;
                cell_ptr = &tile->cells[cell_x];
            }
            tex_idx = *cell_ptr;
            if (tex_idx != 0) {
                if (--g_terrain_tex_refcounts[tex_idx] == 0) {
                    ((u32 *)g_terrain_tex_wanted_bits)[tex_idx >> 5] &= ~(1 << (tex_idx & 0x1F));
                }
            }
            y += 1;
            cell_ptr += 4;
        } while (y1 >= y);
    }
}

static inline void sub_row(s32 x0, s32 x1, s32 y) {

    s32 x;
    s32 row_off;
    TerrainTileCells *tile;
    u8 *cell_ptr;

    x = x0;
    tile = &F5_PTR_GET(F5_PTR_LOAD(g_terrain_state, TerrainHeader)->tiles, TerrainTileCells)[(x >> 2) + (y >> 2) * F5_PTR_LOAD(g_terrain_state, TerrainHeader)->grid_w];
    if ((x & 3) == 0) {
        tile--;
    }
    row_off = (y & 3) * 4;
    cell_ptr = &tile->cells[(x & 3) + row_off];
    for (; x <= x1; x++, cell_ptr++) {
        s32 tex_idx;
        if ((x & 3) == 0) {
            tile++;
            cell_ptr = &tile->cells[row_off];
        }
        tex_idx = *cell_ptr;
        if (tex_idx != 0) {
            if (--g_terrain_tex_refcounts[tex_idx] == 0) {
                ((F5Ptr32 *)g_terrain_tex_wanted_bits)[tex_idx >> 5] &= ~(1 << (tex_idx & 0x1F));
            }
        }
    }
}

void terrain_tex_unref_rect(RectI *rect) {
    s32 i;

    if ((rect->x1 - rect->x0) > (rect->y1 - rect->y0)) {
        for (i = rect->y0; i <= rect->y1; i++) {
            sub_row(rect->x0, rect->x1, i);
        }
    } else {
        for (i = rect->x0; i <= rect->x1; i++) {
            terrain_tex_unref_col(rect->y0, rect->y1, i);
        }
    }
}

void terrain_tex_sync_coldtbl(s32 max_loads) {

    s32 base_idx;
    s32 bit_idx;
    u32 loaded_word;
    u32 wanted_word;

    for (base_idx = 0; base_idx <= F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainHeader)->tex_count; base_idx += 0x20) {
        loaded_word = g_terrain_tex_loaded_bits[base_idx >> 5];
        if (loaded_word != 0) {
            wanted_word = ((u32 *)g_terrain_tex_wanted_bits)[base_idx >> 5];
            if (loaded_word & ~wanted_word) {
                bit_idx = 0;
                while (loaded_word != 0) {
                    if (loaded_word & ((wanted_word & 1) ^ 1)) {
                        tpool_io_lock();
                        g_terrain_tex_loaded_bits[base_idx >> 5] &= ~(1 << bit_idx);
                        obj_texture_instance_coldtbl_unregister(((TerrainState *)g_terrain_state)->coldtbl_ctx, F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainHeader)->texmat_ids, u16)[base_idx + bit_idx - 1]);
                        tpool_io_unlock();
                    }
                    bit_idx++;
                    loaded_word >>= 1;
                    wanted_word >>= 1;
                }
            }
        }
    }

    for (base_idx = 0; base_idx <= F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainHeader)->tex_count; base_idx += 0x20) {
        wanted_word = ((u32 *)g_terrain_tex_wanted_bits)[base_idx >> 5];
        if (wanted_word != 0) {
            loaded_word = g_terrain_tex_loaded_bits[base_idx >> 5];
            if (wanted_word & ~loaded_word) {
                bit_idx = 0;
                while (wanted_word != 0) {
                    if (wanted_word & ((loaded_word & 1) ^ 1)) {
                        max_loads--;
                        tpool_io_lock();
                        g_terrain_tex_loaded_bits[base_idx >> 5] |= 1 << bit_idx;
                        obj_texture_instance_coldtbl_register_slot(((TerrainState *)g_terrain_state)->coldtbl_ctx, F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainHeader)->texmat_ids, u16)[base_idx + bit_idx - 1], 0);
                        tpool_io_unlock();
                        if (max_loads <= 0) {
                            break;
                        }
                    }
                    bit_idx++;
                    wanted_word >>= 1;
                    loaded_word >>= 1;
                }
            }
        }
    }
}

s32 terrain_rect_subtract(TerrainTileRect *src, TerrainTileRect *clip, TerrainTileRect *out_rects) {
    TerrainTileRect rem;
    s32 count = 0;

    if (src->x1 < clip->x0 || src->x0 > clip->x1 || src->z1 < clip->z0 || src->z0 > clip->z1) {
        *out_rects = *src;
        return 1;
    }
    if (src->x0 == clip->x0 && src->x1 == clip->x1 && src->z0 == clip->z0 && src->z1 == clip->z1) {
        return 0;
    }

    rem = *src;
    if (rem.x0 < clip->x0) {
        out_rects->x0 = rem.x0;
        out_rects->x1 = clip->x0 - 1;
        out_rects->z0 = rem.z0;
        out_rects->z1 = rem.z1;
        count = 1;
        out_rects++;
        rem.x0 = clip->x0;
    }
    if (rem.x1 > clip->x1) {
        count++;
        out_rects->x0 = clip->x1 + 1;
        out_rects->x1 = rem.x1;
        out_rects->z0 = rem.z0;
        out_rects->z1 = rem.z1;
        out_rects++;
        rem.x1 = clip->x1;
    }
    if (rem.z0 < clip->z0) {
        count++;
        out_rects->z0 = rem.z0;
        out_rects->z1 = clip->z0 - 1;
        out_rects->x0 = rem.x0;
        out_rects->x1 = rem.x1;
        out_rects++;
        rem.z0 = clip->z0;
    }
    if (rem.z1 > clip->z1) {
        out_rects->z0 = clip->z1 + 1;
        out_rects->z1 = rem.z1;
        out_rects->x0 = rem.x0;
        out_rects->x1 = rem.x1;
        count++;
        rem.z1 = clip->z1;
    }
    return count;
}

void terrain_tex_stream_update(void) {

    s32 unused_buf[32];
    RectI new_rect;
    RectI diff_rects[4];
    Vec3f *cam;
    f32 cam_tile_x;
    f32 cam_tile_z;
    s32 diff_count;
    s32 j;

    cam = camera_get_active(0);
    cam_tile_x = (cam->x + ((TerrainState *)g_terrain_state)->offset_x) * ((TerrainState *)g_terrain_state)->inv_scale_x * 0.25f;
    cam_tile_z = (cam->z + ((TerrainState *)g_terrain_state)->offset_z) * ((TerrainState *)g_terrain_state)->inv_scale_z * 0.25f;
    new_rect.x1 = (s32)(cam_tile_x + ((TerrainState *)g_terrain_state)->stream_radius);
    new_rect.y0 = (s32)(cam_tile_z - ((TerrainState *)g_terrain_state)->stream_radius);
    new_rect.y1 = (s32)(cam_tile_z + ((TerrainState *)g_terrain_state)->stream_radius);
    new_rect.x0 = (s32)(cam_tile_x - ((TerrainState *)g_terrain_state)->stream_radius);
    if (new_rect.x0 < 0) {
        new_rect.x0 = 0;
    }
    if (new_rect.x0 < F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainHeader)->tile_w && new_rect.x1 >= 0) {
        if (new_rect.x1 >= F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainHeader)->tile_w) {
            new_rect.x1 = F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainHeader)->tile_w - 1;
        }
        if (new_rect.y0 < 0) {
            new_rect.y0 = 0;
        }
        if (new_rect.y0 < F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainHeader)->tile_h && new_rect.y1 >= 0) {
            if (new_rect.y1 >= F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainHeader)->tile_h) {
                new_rect.y1 = F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainHeader)->tile_h - 1;
            }
            if (((RectI *)g_terrain_tex_cur_rect)->x0 < 0) {
                terrain_tex_ref_rect(&new_rect);
                terrain_tex_sync_coldtbl(100);
                (*(RectI *)g_terrain_tex_cur_rect) = new_rect;
            } else {
                diff_count = terrain_rect_subtract(((TerrainTileRect *)g_terrain_tex_cur_rect), (TerrainTileRect *)&new_rect, (TerrainTileRect *)diff_rects);
                if (diff_count > 0) {
                    for (diff_count--; diff_count >= 0; diff_count--) {
                        terrain_tex_unref_rect(&diff_rects[diff_count]);
                    }
                }
                diff_count = terrain_rect_subtract((TerrainTileRect *)&new_rect, ((TerrainTileRect *)g_terrain_tex_cur_rect), (TerrainTileRect *)diff_rects);
                if (diff_count > 0) {
                    for (diff_count--; diff_count >= 0; diff_count--) {
                        terrain_tex_ref_rect(&diff_rects[diff_count]);
                    }
                }
                (*(RectI *)g_terrain_tex_cur_rect) = new_rect;
            }
            terrain_tex_sync_coldtbl(1);
            for (j = 0; j < F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainHeader)->tex_count; j++) {
            }
        }
    }
    (void)unused_buf;
}

void terrain_tex_cache_init(void) {

    char file_path[0x40];
    s32 tex_idx;
    TerrainTexPackEntry *tex_pack_base;
    TerrainTexPackEntry *tex_entry;

    mem_zero_dcache(g_terrain_tex_loaded_bits, 0x20);
    mem_zero_dcache(((u32 *)g_terrain_tex_wanted_bits), 0x20);
    mem_zero_dcache(g_terrain_tex_refcounts, 0x200);
    (*(s32 *)g_terrain_tex_cur_rect) = -1;
    F5_PTR_SET(F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainHeader)->texmat_ids, u16, heap_alloc(F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainHeader)->tex_count * 2, 0));
    tex_idx = 0;
    sprintf(file_path, k_str_level_ld2_tex, g_current_level_id);
    tex_pack_base = asset_load_file(file_path, 0);
    tex_entry = tex_pack_base;
    if (tex_pack_base->tag != 0) {
        do {
            s32 flags = tex_entry->flags | 0x40000;
            tex_entry->flags = flags;
            if (flags & 0x400) {
                tex_entry->flags = flags | 0x03000000;
            } else {
                tex_entry->flags = flags & 0xFCFFFFFF;
            }
            F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainHeader)->texmat_ids, u16)[tex_idx] = tpool_get_texmat_id(tpool_register_texture(tex_entry));
            if (g_is_low_ram_4mb == 0) {
                s32 word_idx;
                s32 bit;
                obj_texture_instance_coldtbl_register_slot(((TerrainState *)g_terrain_state)->coldtbl_ctx, F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainHeader)->texmat_ids, u16)[tex_idx], 0);
                word_idx = tex_idx >> 5;
                g_terrain_tex_loaded_bits[word_idx] |= (bit = 1 << (tex_idx & 0x1F));
                g_terrain_tex_refcounts[tex_idx] = 1;
                ((u32 *)g_terrain_tex_wanted_bits)[word_idx] |= bit;
            }
            tex_entry = tpool_tex_data_ptr(tex_entry);
            tex_idx += 1;
        } while (tex_entry->tag != 0);
    }
    heap_free(tex_pack_base);
}

u16 terrain_tex_get_loaded_id(u16 tex_idx) {

    u32 idx = tex_idx;

    if (g_terrain_tex_loaded_bits[idx >> 5] & (1 << (idx & 0x1F))) {
        return F5_PTR_GET(F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainHeader)->texmat_ids, u16)[idx - 1];
    }
    return 0;
}

void terrain_tex_reset_counter(void) {
    g_terrain_tex_stream_flag = 0;
}
