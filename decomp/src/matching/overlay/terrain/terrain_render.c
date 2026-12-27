/* Merged Pure-C TU: overlay/terrain/terrain_render (19 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "f5_gbi.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

enum {
    TERRAIN_WATER_DL_CHUNK_CAP    = 0x20,
    TERRAIN_WATER_DL_FLUSH_2_CMDS = 0x1F,
    TERRAIN_WATER_DL_FLUSH_3_CMDS = 0x1E,
    TERRAIN_WATER_DL_FLUSH_8_CMDS = 0x19,
    TERRAIN_WATER_MODE_TEXTURED   = 0x8078,
    TERRAIN_TEXMAT_FLAG_HAS_INST  = 1,
    TERRAIN_TILE_X_MASK           = 0x0F,
    TERRAIN_CLEAR_MAT_BIT         = 0x80,
    TERRAIN_STRIP_DMEM_BASE       = 0xC68,
    TERRAIN_STRIP_DMEM_FLAG       = 0x8000,
    TERRAIN_DL_BYTE_MASK          = 0xFF,
    TERRAIN_DL_HALF_MASK          = 0xFFFF,
    TERRAIN_DL_ADDR24_MASK        = 0xFFFFFF,
    TERRAIN_DL_CMD_STRIP          = 0x09,
    TERRAIN_DL_CMD_WATER_STRIP    = 0x0C,
    TERRAIN_DL_CMD_SETUP          = 0x0F,
    TERRAIN_RENDER_OPT_MORPH      = 1
};

typedef union TerrainRowBounds {
    s32 pair[2];
    s32 lod[1];
    s32 lod0;
} TerrainRowBounds;

extern TerrainRowBounds g_terrain_row_start;
extern TerrainRowBounds g_terrain_row_end;

typedef struct {
    F5_PTR_CELL(void) hdr;
} TerrainState;


typedef struct {
    u8 pad0[0x14];
    f32 origin_y;
    u8 pad18[0x8];
    f32 scale_y;
} TerrainClipHdr;

typedef struct {
    u8 pad0[0x80];
    Vec3f origin;
    Vec3f pts[4];
} TerrainCamFrustum;

typedef struct {
    Vec3f origin;
    Vec3f pts[4];
} TerrainClippedFrustum;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    s32 top_idx;
    s32 vert_count;
    s32 bot_idx;
    s32 bot_idx_dup;
} HullInfo;

typedef union {
    struct {
        u32 w0;
        u32 w1;
    } words;
    u64 force_align;
} GfxCmd;

typedef struct {
    s32 head;
    s32 base;
    F5_PTR_CELL(GfxCmd) cur;
} TerrainWaterDlBuf;

typedef struct {
    u16 head;
    u16 inst_idx;
} TexMatEntry;

typedef struct {
    u8 pad[0x28];
} InstRec;

typedef struct {
    u8 head[0x78];
    F5_PTR_CELL(GfxCmd) terrain_dl;
    F5_PTR_CELL(GfxCmd) water_dl;
} TerrainDlDrawNode;

typedef struct {
    f32 x;
    f32 y;
} Vec2;

typedef struct {
    s16 min;
    s16 max;
} Span;

typedef struct {
    u16 width;
    u8 pad02[0xE];
    Vec3 origin;
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
} TerrainHdr;

typedef struct {
    F5_PTR_CELL(TerrainHdr) hdr;
    u32 flags;
    f32 scaleX;
    u32 inv_scale_y;
    f32 scaleZ;
    Vec3 negOrigin;
} TerrainGlobals;

typedef struct {
    u32 node_next;
    u32 flags;
    u32 node_flags;
    F5_PTR_CELL(void) mtx_ptr_ptr;
    F5_PTR_CELL(void) mtx_hdr_ptr;
    u8 mtx[0x30];
    u8 mtx_hdr[0x10];
} DrawCtx;

typedef struct {
    u32 hi;
    u32 lo;
} Gfx;

typedef struct {
    s32 cell_flags;
    u8 grid[16];
} TerrainCell;

typedef struct {
    u8 pad00[4];
    u16 width;
    u8 pad06[0x4E];
    F5_PTR_CELL(TerrainCell) cells;
} TerrainInfo;

typedef struct {
    u16 flags;
    u16 idx;
} TerrainTileTexMat;

typedef struct {
    u8 pad00[4];
    u8 w;
    u8 h;
    u8 pad06[0x22];
} TerrainTileInstRec;

typedef struct {
    u32 head;
    F5_PTR_CELL(GfxCmd) base;
    F5_PTR_CELL(GfxCmd) cur;
} TerrainWaterMatDl;

typedef struct {
    u8 pad0[4];
    u8 tex_w;
    u8 tex_h;
    u8 pad6[10];
    u8 mip_levels;
} TerrainWaterTexInfo;

typedef struct {
    s16 min;
    s16 max;
} Span16;

typedef struct {
    u32 head;
    F5_PTR_CELL(Gfx) base;
    F5_PTR_CELL(Gfx) cur;
} GfxBuf;

typedef struct {
    u8 c[3];
    u8 pad[0x3D];
} Color3Pad;

typedef struct {
    GfxCmd g;
    u8 pad[0x38];
} GfxPad;

typedef struct {
    f32 base_h;
    f32 amp0;
    f32 amp1;
} WaterInfo;

typedef struct {
    u8 pad00[0x60];
    F5_PTR_CELL(WaterInfo) water;
} TerrainWaterStateHdr;

typedef struct {
    F5_PTR_CELL(TerrainWaterStateHdr) hdr;
    F5_PTR_CELL(void) pad4;
    f32 inv_scale_x;
} TerrainUniformGlobals;

typedef struct {
    u8 pad00[0x88];
    f32 lod_near;
    f32 lod_fade;
    u8 pad90[0x0C];
    f32 draw_dist;
} RenderCfg;

typedef struct {
    s32 head;
    F5_PTR_CELL(GfxCmd) base;
    F5_PTR_CELL(GfxCmd) cur;
} DlChain;

typedef struct {
    u8 pad0[0x90];
    f32 lod_dists[8];
} TerrainLodDistCfg;

typedef struct {
    u32 head;
    F5_PTR_CELL(GfxCmd) base;
    F5_PTR_CELL(GfxCmd) cur;
} TerrainLodWaterDl;

typedef struct {
    u32 w0;
    u32 w1;
} TerrainLodGfxCmd;

typedef struct {
    s32 head;
    F5_PTR_CELL(TerrainLodGfxCmd) base;
    F5_PTR_CELL(TerrainLodGfxCmd) cur;
} TerrainLodDlChain;

typedef struct {
    s16 minX;
    s16 maxX;
    u8 pad[0x3C];
} RangePad;

typedef struct {
    s16 minX;
    s16 maxX;
} Range16;

typedef struct {
    u16 width;
    u16 height;
} TerrainLodDimHdr;

typedef struct {
    s16 min;
    s16 max;
} TerrainCircleSpan;

typedef struct {
    f32 x;
    f32 y;
} TerrainCircleVec2;

typedef struct {
    u8 pad00[0x94];
    f32 lod0_radius;
} TerrainSplitCfg;

typedef struct {
    f32 x;
    f32 y;
} Vec2f;

typedef struct {
    s16 lo;
    s16 hi;
} TerrainRastSpan;

typedef struct {
    u8 pad0[2];
    u16 height;
} TerrainRastDimHdr;

typedef struct {
    u32 w0;
    u32 w1;
} TerrainFrameGfx;

typedef struct {
    F5_PTR_CELL(void) next;
} TerrainDrawNodeLink;

typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(void) frustum;
    u8 pad8[4];
    F5_PTR_CELL(TerrainDrawNodeLink) draw_node;
    F5_PTR_CELL(TerrainDrawNodeLink) draw_node_b;
    u8 pad14[0x24C];
    f32 water_anim;
} TerrainFrameInit;

typedef struct {
    u8 pad0[0x10];
    Vec3f origin;
} TerrainInitHdr;

typedef struct {
    F5_PTR_CELL(TerrainInitHdr) hdr;
    u8 pad4[0x60];
    s32 node_hdr;
    s32 node_pad;
    u32 rsp_flags;
    u8 pad70[0xF0];
} TerrainInitState;

extern u8 g_has_water;
extern u16 g_water_texmat_id[];
extern u8 g_terrain_rsp_state_b;
extern u8 g_terrain_rsp_state_a;
extern u8 g_terrain_water_anim_frame;
extern f32 g_frame_dt;
extern f32 g_world_shift_start_time;
extern f32 g_world_shift_end_time;
extern u8 g_world_shift_enabled;
extern s32 g_terrain_cam_grid_x;
extern s32 g_terrain_cam_grid_z;
extern u16 g_terrain_cur_mat_id;
extern u16 g_terrain_cur_water_mode;
extern u16 g_terrain_cur_tex_w;
extern u16 g_terrain_cur_tex_h;
extern u16 g_terrain_cur_tile_mode;
extern F5_PTR_CELL(u32) g_hmap_water_buf_a;
extern F5_PTR_CELL(u32) g_hmap_water_buf_b;
extern s32 g_hmap_vtx_plane_size;
extern f32 g_target_fps;
extern u8 g_is_low_res_mode;
extern u32 g_water_wave_lut;
extern f32 g_water_scroll_u;
extern f32 g_water_scroll_v;
extern f32 g_terrain_morph_pulse;
extern u8 g_is_low_ram_4mb;
extern F5_PTR_CELL(u32) g_hmap_ring_ptr;
extern s32 g_hmap_ring_wrap_row;
extern f32 g_terrain_circle_rad_sq;
extern f32 g_terrain_circle_dist_sq[2];
extern f32 g_terrain_circle_dx[2];
extern f32 g_terrain_circle_dy;
extern TerrainDrawNodeLink g_water_draw_node;
extern f32 g_terrain_water_anim_timer;
extern u8 g_has_heightmap_terrain;
extern u8 g_level_started;

extern u16 *heap_alloc(u32, s32);
extern GfxCmd *rsp_render_state_block_build(GfxCmd *, s32, u8 *, u8 *);
extern GfxCmd *material_stamp_pair_emit(GfxCmd *, u16, s32, s32, u8 *, s32, s32 *, s32);
extern void terrain_tex_reset_counter(void);
extern void matrix_scale_init(void *, f32, f32, f32);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void tpool_io_lock(void);
extern void terrain_dl_begin(TerrainDlDrawNode *);
extern u16 terrain_tex_get_loaded_id(u16);
extern Gfx *bucket_dl_emit(Gfx *, u16, u32, s32, u8 *, u8 *, s32, Gfx **, s32);
extern Gfx *dl_chunk_new(Gfx **);
extern void dl_chunk_chain_append(GfxBuf *);
extern void water_mask_spans(s32, s32, s32, s32, s32 *, s32 *);
extern void fog_params_eval(u8 *, u8 *, f32 *, f32 *, s32 *, s32 *, f32);
extern void terrain_lod_circle_init(TerrainCircleSpan *, s32, f32);
extern void terrain_lod_circle_step(Span *, s32);
extern f32 sinf(f32);
extern void tpool_io_unlock(void);
extern void terrain_tex_stream_update(void);
extern void dl_chunk_chain_splice(void *);
extern void node_pending_pair_clear(void *);
extern void mem_zero_dcache(void *, s32);
extern void heightmap_init_default(void);
extern void heightmap_load_level(void);
extern void terrain_dynlight_init(void);
extern void water_init(void);
extern void terrain_lighting_noop(void);
extern void water_shutdown(void);
extern void heightmap_shutdown_noop(void);
extern void heap_free(void *);

extern F5_PTR_CELL(void) g_terrain_tri_lut;
extern u32 g_terrain_state[];
extern F5Ptr32 texmat_table;
extern F5Ptr32 inst_rec_tbl;
extern F5_PTR_CELL(GfxCmd) g_terrain_dl_cur;
extern F5_PTR_CELL(void) g_terrain_dl_end;
extern u32 g_terrain_rsp_flags;
extern u32 g_terrain_water_rsp_flags;
extern F5_PTR_CELL(void) g_terrain_water_tex_rec;
extern u8 g_world_shift_offset[];
extern u8 g_world_shift_start_offset[];
extern u8 g_world_shift_alt_offset[];
extern u8 g_terrain_base_origin[];
extern u8 g_terrain_cam_grid_pos[];
extern Span g_terrain_x_bounds[2];
extern F5_PTR_CELL(u32) g_hmap_vtx_buf;
extern u8 g_hmap_vtx_stride[];
extern u8 g_terrain_cam_row[];
extern F5_PTR_CELL(void) g_terrain_detail_spans;
extern u32 g_render_opt_flags;
extern F5_PTR_CELL(void) g_terrain_lod0_spans;
extern F5_PTR_CELL(void) g_terrain_lod1_spans[2];

void terrain_build_tri_lut(void) {

    u16 tri_a[4][4] = {
        { 2, 1, 0, 0 },
        { 2, 3, 1, 0 },
        { 4, 3, 2, 0 },
        { 4, 5, 3, 0 },
    };
    u16 tri_b[4][4] = {
        { 0, 3, 2, 0 },
        { 0, 1, 3, 0 },
        { 2, 5, 4, 0 },
        { 2, 3, 5, 0 },
    };
    u16 idx_lut[6] = { 0, 1, 10, 11, 20, 21 };
    s32 stride = 20;
    s32 i, j, k;

    F5_PTR_SET(g_terrain_tri_lut, void, (void *)(heap_alloc(0xF0, 0)));

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 3; k++) {
                u16 *base = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void));
                s32 a = tri_a[j][k] + 6;
                s32 b;
                base[i * stride + j * 4 + 1 + k] = idx_lut[(a - i * 2) % 6] * 2;
                b = tri_b[j][k] + 6;
                base[(i + 3) * stride + j * 4 + 1 + k] = idx_lut[(b - i * 2) % 6] * 2;
            }
        }
        ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[i * stride + 0] = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[i * stride + 5] * 2 + 0xA88;
        ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[i * stride + 4] = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[i * stride + 9] * 2 + 0xA88;
        ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[i * stride + 8] = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[i * stride + 5] * 20 + 0x600;
        ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[i * stride + 12] = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[i * stride + 9] * 20 + 0x600;
        ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[i * stride + 16] = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[i * stride + 3] * 2 + 0xA88;
        ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[i * stride + 17] = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[i * stride + 9] * 2 + 0xA88;
        ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[i * stride + 18] = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[i * stride + 9] * 2 + 0xA88;
        ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[i * stride + 19] = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[i * stride + 9] * 2 + 0xA88;

        ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[(i + 3) * stride + 0] = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[(i + 3) * stride + 11] * 2 + 0xA88;
        ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[(i + 3) * stride + 4] = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[(i + 3) * stride + 13] * 2 + 0xA88;
        ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[(i + 3) * stride + 8] = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[(i + 3) * stride + 11] * 20 + 0x600;
        ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[(i + 3) * stride + 12] = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[(i + 3) * stride + 13] * 20 + 0x600;
        ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[(i + 3) * stride + 16] = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[(i + 3) * stride + 11] * 2 + 0xA88;
        ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[(i + 3) * stride + 17] = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[(i + 3) * stride + 11] * 2 + 0xA88;
        ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[(i + 3) * stride + 18] = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[(i + 3) * stride + 11] * 2 + 0xA88;
        ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[(i + 3) * stride + 19] = ((u16 *)F5_PTR_GET(g_terrain_tri_lut, void))[(i + 3) * stride + 1] * 2 + 0xA88;
    }
}

void terrain_clip_frustum_y(TerrainCamFrustum *cam_frustum, TerrainClippedFrustum *out_frustum) {

    f32 min_y;
    f32 max_y;
    s32 above;
    s32 below;
    s32 i;
    f32 plane_y;

    min_y = (F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainClipHdr)->scale_y * (-128.0f)) + F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainClipHdr)->origin_y;
    max_y = (F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainClipHdr)->scale_y * 127.0f) + F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainClipHdr)->origin_y;
    above = 0;
    below = 0;
    for (i = 0; i < 4; i++) {
        if (cam_frustum->pts[i].y < min_y) {
            below++;
        } else if (cam_frustum->pts[i].y > max_y) {
            above++;
        }
    }

    out_frustum->origin = cam_frustum->origin;
    if ((((below != 4) && (above != 4)) || (cam_frustum->origin.y <= min_y)) || (cam_frustum->origin.y >= max_y)) {
        Vec3f *src = cam_frustum->pts;
        Vec3f *dst = out_frustum->pts;
        for (i = 0; i < 4; i++) {
            *(dst++) = *(src++);
        }
        return;
    }

    if (i) {
        plane_y = (below == 4) ? min_y : max_y;
    } else {
        plane_y = (below == 4) ? min_y : max_y;
    }

    {
        Vec3f *dst = out_frustum->pts;
        Vec3f *src = cam_frustum->pts;
        s32 j;
        for (j = 0; j < 4; j++, dst++) {
            Vec3f diff;
            f32 t;
            diff.x = src->x - out_frustum->origin.x;
            diff.y = src->y - out_frustum->origin.y;
            diff.z = src->z - out_frustum->origin.z;
            src++;
            t = (plane_y - out_frustum->origin.y) / diff.y;
            dst->x = out_frustum->origin.x + (t * diff.x);
            dst->y = out_frustum->origin.y + (t * diff.y);
            dst->z = out_frustum->origin.z + (t * diff.z);
        }
        {
            u32 p0 = (u32)src ^ 3U;
            if ((p0 << 1) & 1U) {
                do {
                    do {
                        *(u32 *)cam_frustum = p0 + (u32)cam_frustum;
                        *((u32 *)cam_frustum + 1) = (u32)cam_frustum;
                    } while (0);
                } while (0);
            }
        }
    }
}

static inline s32 is_ccw(Vec3 *a, Vec3 *b, Vec3 *c) {
    return ((a->x - b->x) * (c->z - b->z)) < ((a->z - b->z) * (c->x - b->x));
}

void terrain_frustum_convex_hull(Vec3 *frustum_pts, s32 *hull_indices, HullInfo *hull_info) {
    s32 top1;
    s32 bot1;
    s32 bot2;
    s32 top2;
    s32 n;
    s32 prev;
    s32 cur;
    s32 cand;

    if ((frustum_pts[1].x - frustum_pts[4].x) * (frustum_pts[1].x - frustum_pts[4].x) +
        (frustum_pts[1].z - frustum_pts[4].z) * (frustum_pts[1].z - frustum_pts[4].z) < 1e-5) {
        frustum_pts[1].x = frustum_pts[4].x;
        frustum_pts[1].z = frustum_pts[4].z;
    }

    if ((frustum_pts[2].x - frustum_pts[3].x) * (frustum_pts[2].x - frustum_pts[3].x) +
        (frustum_pts[2].z - frustum_pts[3].z) * (frustum_pts[2].z - frustum_pts[3].z) < 1e-5) {
        frustum_pts[2].x = frustum_pts[3].x;
        frustum_pts[2].z = frustum_pts[3].z;
    }

    top2 = 0;
    top1 = 0;
    bot2 = 0;
    bot1 = 0;
    for (n = 1; n < 5; n++) {
        if (frustum_pts[n].z >= frustum_pts[top1].z) {
            if (frustum_pts[n].z == frustum_pts[top1].z && frustum_pts[n].x <= frustum_pts[top1].x) {
                if (frustum_pts[n].x == frustum_pts[top1].x) {
                    top2 = n;
                }
            } else {
                top2 = n;
                top1 = n;
            }
        }
        if (frustum_pts[n].z <= frustum_pts[bot1].z) {
            if (frustum_pts[n].z == frustum_pts[bot1].z && frustum_pts[n].x == frustum_pts[bot1].x) {
                bot2 = n;
            } else {
                bot2 = n;
                bot1 = n;
            }
        }
    }

    n = 1;
    prev = -1;
    cur = top1;
    hull_indices[0] = top1;
    do {
        s32 best;
        if (cur == 0) {
            best = 1;
            for (cand = 2; cand < 5; cand++) {
                if (cand != prev && is_ccw(&frustum_pts[cand], &frustum_pts[cur], &frustum_pts[best])) {
                    best = cand;
                }
            }
        } else {
            best = 0;
            cand = (cur == 1) ? 4 : cur - 1;
            if (cand != prev && is_ccw(&frustum_pts[cand], &frustum_pts[cur], &frustum_pts[best])) {
                best = cand;
            }
            cand = (cur == 4) ? 1 : cur + 1;
            if (cand != prev && is_ccw(&frustum_pts[cand], &frustum_pts[cur], &frustum_pts[best])) {
                best = cand;
            }
        }

        if (best == bot1 || best == bot2) {
            hull_info->bot_idx_dup = n;
            hull_info->bot_idx = n;
        }
        hull_indices[n] = best;
        n++;
        prev = cur;
        cur = best;
    } while (cur != top1 && cur != top2);

    hull_info->top_idx = 0;
    hull_info->vert_count = n - 1;
}

extern DlChain g_terrain_water_dl;

void terrain_dl_begin(TerrainDlDrawNode *draw_node) {

    u8 rsp_state_a;
    u8 rsp_state_b;
    s32 water_dl_end;

    F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(dl_chunk_new(&g_terrain_dl_end)));
    if (g_has_water != 0) {
        g_terrain_water_dl.head = 0;
        dl_chunk_chain_append(&g_terrain_water_dl);
    }
    F5_PTR_SET(draw_node->terrain_dl, GfxCmd, F5_PTR_GET(g_terrain_dl_cur, GfxCmd));
    F5_PTR_SET(draw_node->water_dl, GfxCmd, F5_PTR_GET(g_terrain_water_dl.cur, GfxCmd));
    if (g_has_water != 0) {
        water_dl_end = (s32)(unsigned long)(F5_PTR_GET(g_terrain_water_dl.base, u8) + 0x100);
        F5_PTR_SET(g_terrain_water_dl.cur, GfxCmd, rsp_render_state_block_build(F5_PTR_GET(g_terrain_water_dl.cur, GfxCmd), g_terrain_water_rsp_flags, &rsp_state_a, &rsp_state_b));
        {
            GfxCmd *g = F5_PTR_POSTINC(g_terrain_water_dl.cur, GfxCmd);
            g->words.w0 = G_SETGEOMETRYMODE;
            g->words.w1 = 0x2000;
        }
        F5_PTR_SET(g_terrain_water_tex_rec, void, (void *)(&F5_PTR(InstRec, inst_rec_tbl)[F5_PTR(TexMatEntry, texmat_table)[g_water_texmat_id[0]].inst_idx]));
        {
            GfxCmd *g = F5_PTR_POSTINC(g_terrain_water_dl.cur, GfxCmd);
            g->words.w0 = F5_GBI_CMD(G_MOVEWORD, 0x000590);
            g->words.w1 = 0x1010;
        }
#ifdef PC_PORT
        /* PC_PORT: Clamp g_terrain_water_anim_frame to the 12-frame water animation cycle before
         * indexing g_water_texmat_id[0..15]. N64 runs at a fixed hardware frame cadence so single-
         * frame dt never spikes past 1.2s; on PC, any unexpected dt spike or out-of-range frame
         * reads past g_water_texmat_id into k_weather_color_table (0xFFFF/0xDFE7), which indexes
         * texmat_table out of bounds into unused inst_rec_tbl (0xFFFFFFFF) and faults in
         * coldtbl_find_instance(0xFFFF) on x86-64. */
        F5_PTR_SET(g_terrain_water_dl.cur, GfxCmd, material_stamp_pair_emit(F5_PTR_GET(g_terrain_water_dl.cur, GfxCmd), g_water_texmat_id[(g_terrain_water_anim_frame < 12) ? g_terrain_water_anim_frame : 0], g_terrain_water_rsp_flags, 0, &rsp_state_b, 0, &water_dl_end, 0));
#else
        F5_PTR_SET(g_terrain_water_dl.cur, GfxCmd, material_stamp_pair_emit(F5_PTR_GET(g_terrain_water_dl.cur, GfxCmd), g_water_texmat_id[g_terrain_water_anim_frame], g_terrain_water_rsp_flags, 0, &rsp_state_b, 0, &water_dl_end, 0));
#endif
        {
            GfxCmd *g = F5_PTR_POSTINC(g_terrain_water_dl.cur, GfxCmd);
            g->words.w0 = G_SETENVCOLOR;
            g->words.w1 = 0xFFFFFF80;
        }
    }
    F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(rsp_render_state_block_build(F5_PTR_GET(g_terrain_dl_cur, GfxCmd), g_terrain_rsp_flags, &g_terrain_rsp_state_a, &g_terrain_rsp_state_b)));
    {
        GfxCmd *g = F5_PTR_POSTINC(g_terrain_dl_cur, GfxCmd);
        g->words.w0 = G_SETGEOMETRYMODE;
        g->words.w1 = 0x2000;
    }
}

static inline void vec3_copy(Vec3 *dst, Vec3 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void vec3_add(Vec3 *dst, Vec3 *a, Vec3 *b) {
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static inline void vec3_neg(Vec3 *dst, Vec3 *src) {
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
}

static inline s32 floor_s32(f32 v) {
    s32 d = 0;
    if (!(v >= 0.0f)) {
        d = 1;
    }
    d = (s32)v - d;
    return d;
}

static inline s32 min_s32(s32 a, s32 b) {
    return (a < b) ? a : b;
}

static inline s32 max_s32(s32 a, s32 b) {
    return (b < a) ? a : b;
}

void terrain_frame_setup(DrawCtx *draw_node, Vec3 *frustum_pts, s32 *hull_indices, HullInfo *hull_info, Vec2 *hull_grid_pts) {

    s32 i;

    if (g_world_shift_enabled != 0) {
        f32 elapsed = g_frame_dt - g_world_shift_start_time;
        f32 dur = g_world_shift_end_time - g_world_shift_start_time;
        if (dur <= elapsed || dur == 0.0f) {
            vec3_copy(((Vec3 *)g_world_shift_offset), ((Vec3 *)g_world_shift_alt_offset));
        } else {
            f32 t = elapsed / dur;
            ((Vec3 *)g_world_shift_offset)->x = ((Vec3 *)g_world_shift_start_offset)->x + (((Vec3 *)g_world_shift_alt_offset)->x - ((Vec3 *)g_world_shift_start_offset)->x) * t;
            ((Vec3 *)g_world_shift_offset)->y = ((Vec3 *)g_world_shift_start_offset)->y + (((Vec3 *)g_world_shift_alt_offset)->y - ((Vec3 *)g_world_shift_start_offset)->y) * t;
            ((Vec3 *)g_world_shift_offset)->z = ((Vec3 *)g_world_shift_start_offset)->z + (((Vec3 *)g_world_shift_alt_offset)->z - ((Vec3 *)g_world_shift_start_offset)->z) * t;
        }
    } else {
        ((Vec3 *)g_world_shift_offset)->x = ((Vec3 *)g_world_shift_offset)->y = ((Vec3 *)g_world_shift_offset)->z = 0.0f;
    }

    vec3_copy(&F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->hdr, TerrainHdr)->origin, ((Vec3 *)g_terrain_base_origin));
    vec3_add(&F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->hdr, TerrainHdr)->origin, &F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->hdr, TerrainHdr)->origin, ((Vec3 *)g_world_shift_offset));
    vec3_neg(&((TerrainGlobals *)g_terrain_state)->negOrigin, &F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->hdr, TerrainHdr)->origin);

    ((Vec2 *)g_terrain_cam_grid_pos)->x = (frustum_pts[0].x + ((TerrainGlobals *)g_terrain_state)->negOrigin.x) * ((TerrainGlobals *)g_terrain_state)->scaleX * 0.25f;
    ((Vec2 *)g_terrain_cam_grid_pos)->y = (frustum_pts[0].z + ((TerrainGlobals *)g_terrain_state)->negOrigin.z) * ((TerrainGlobals *)g_terrain_state)->scaleZ * 0.25f;

    for (i = 0; i <= hull_info->vert_count; i++) {
        hull_grid_pts[i].x = (frustum_pts[hull_indices[i]].x + ((TerrainGlobals *)g_terrain_state)->negOrigin.x) * ((TerrainGlobals *)g_terrain_state)->scaleX * 0.25f;
        hull_grid_pts[i].y = (frustum_pts[hull_indices[i]].z + ((TerrainGlobals *)g_terrain_state)->negOrigin.z) * ((TerrainGlobals *)g_terrain_state)->scaleZ * 0.25f;
    }

    g_terrain_cam_grid_x = floor_s32(((Vec2 *)g_terrain_cam_grid_pos)->x);
    g_terrain_cam_grid_z = floor_s32(((Vec2 *)g_terrain_cam_grid_pos)->y);

    g_terrain_x_bounds[0].min = floor_s32(hull_grid_pts[hull_info->vert_count].x);
    for (i = hull_info->bot_idx; i < hull_info->vert_count; i++) {
        g_terrain_x_bounds[0].min = min_s32(g_terrain_x_bounds[0].min, floor_s32(hull_grid_pts[i].x));
    }
    g_terrain_x_bounds[0].min = max_s32(g_terrain_x_bounds[0].min, 0);

    g_terrain_x_bounds[0].max = floor_s32(hull_grid_pts[hull_info->bot_idx].x);
    for (i = hull_info->top_idx; i < hull_info->bot_idx; i++) {
        g_terrain_x_bounds[0].max = max_s32(g_terrain_x_bounds[0].max, floor_s32(hull_grid_pts[i].x));
    }
    g_terrain_x_bounds[0].max = min_s32(g_terrain_x_bounds[0].max, F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->hdr, TerrainHdr)->width - 1);
#ifdef PC_PORT
    /* PC_PORT: Terrain strip DL commands pack camera-relative grid offsets into signed 8-bit
     * fields ([-128, +127]). In 21:9/32:9 ultrawide, far frustum corners can exceed ±127 grid
     * cells and wrap by 256 cells. Clamp X bounds to ±110 cells (still beyond draw/fog range). */
    g_terrain_x_bounds[0].min = max_s32(g_terrain_x_bounds[0].min, g_terrain_cam_grid_x - 110);
    g_terrain_x_bounds[0].max = min_s32(g_terrain_x_bounds[0].max, g_terrain_cam_grid_x + 110);
#endif

    terrain_tex_reset_counter();

    F5_PTR_SET(draw_node->mtx_hdr_ptr, void, draw_node->mtx_hdr);
    matrix_scale_init(draw_node->mtx,
                  F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->hdr, TerrainHdr)->scale_x * 4.0f,
                  (F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->hdr, TerrainHdr)->scale_y * 2.0f) * 2.0f,
                  F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->hdr, TerrainHdr)->scale_z * 4.0f);
    vec3_add_inplace(draw_node->mtx,
                  F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->hdr, TerrainHdr)->origin.x + ((f32)g_terrain_cam_grid_x * F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->hdr, TerrainHdr)->scale_x) * 4.0f,
                  F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->hdr, TerrainHdr)->origin.y - F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->hdr, TerrainHdr)->scale_y * 128.0f,
                  F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->hdr, TerrainHdr)->origin.z + ((f32)g_terrain_cam_grid_z * F5_PTR_GET(((TerrainGlobals *)g_terrain_state)->hdr, TerrainHdr)->scale_z) * 4.0f);

    draw_node->node_flags = 0;
    draw_node->flags = 0;
    draw_node->node_next = 0;
    F5_PTR_SET(draw_node->mtx_ptr_ptr, void, &draw_node->mtx_hdr_ptr);
    tpool_io_lock();
    terrain_dl_begin((TerrainDlDrawNode *)draw_node);
    g_terrain_cur_mat_id = 0xFFFF;
    g_terrain_cur_water_mode = 0xFFFF;
}

void terrain_emit_tile_materials(s32 step_x, s32 row_parity, s32 start_x, s32 base_row, u32 *tex_mask, u32 *clear_mask) {

    u32 mask = tex_mask[0] | clear_mask[0] | tex_mask[1] | clear_mask[1];
    s32 bit = 0x80;

    while (mask != 0) {
        s32 x_mod;
        s32 next_bit;
        s32 next_x;
        s32 row = row_parity;
        s32 i;
        next_x = start_x + step_x;
        next_bit = bit >> 1;
        x_mod = start_x & 3;

        for (i = 0; i < 2; i++, row ^= 1) {
            s32 clear_mat = 0;
            Gfx *saved_dl = F5_PTR_GET(g_terrain_dl_cur, Gfx);

            if (tex_mask[i] & bit) {
                TerrainInfo *info = F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainInfo);
                s32 tx = start_x / 4;
                s32 row_z = base_row + row;
                s32 tz = row_z / 4;
                TerrainCell *cell = &F5_PTR_GET(info->cells, TerrainCell)[tx + tz * info->width];
                s32 cell_off = x_mod + ((row_z & 3) << 2);
                u8 *grid = cell->grid;
                s32 mat_id = 0;

                if (grid[cell_off] != 0) {
                    mat_id = terrain_tex_get_loaded_id(grid[cell_off]);
                }

                if (mat_id == g_terrain_cur_mat_id) {
                    saved_dl = (Gfx *)0;
                } else {
                    clear_mat = (mat_id == 0);
                    if (!clear_mat) {
                        g_terrain_cur_tex_w = (F5_PTR(TerrainTileTexMat, texmat_table)[mat_id].flags & TERRAIN_TEXMAT_FLAG_HAS_INST) ? F5_PTR(TerrainTileInstRec, inst_rec_tbl)[F5_PTR(TerrainTileTexMat, texmat_table)[mat_id].idx].w : 0;
                        g_terrain_cur_tex_h = (F5_PTR(TerrainTileTexMat, texmat_table)[mat_id].flags & TERRAIN_TEXMAT_FLAG_HAS_INST) ? F5_PTR(TerrainTileInstRec, inst_rec_tbl)[F5_PTR(TerrainTileTexMat, texmat_table)[mat_id].idx].h : 0;
                        F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(bucket_dl_emit(F5_PTR_GET(g_terrain_dl_cur, Gfx), mat_id, g_terrain_rsp_flags, 0, &g_terrain_rsp_state_b, &g_terrain_rsp_state_a, 0, &g_terrain_dl_end, 0)));
                        g_terrain_cur_tile_mode = 0x78;
                        g_terrain_cur_mat_id = mat_id;
                    }
                }
            }

            if ((clear_mask[i] & bit) || clear_mat) {
                if (g_terrain_cur_mat_id == 0) {
                    tex_mask[i] &= ~bit;
                    clear_mask[i] &= ~bit;
                } else {
                    F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(bucket_dl_emit(F5_PTR_GET(g_terrain_dl_cur, Gfx), 0, g_terrain_rsp_flags, 0, &g_terrain_rsp_state_b, &g_terrain_rsp_state_a, 0, &g_terrain_dl_end, 0)));
                    g_terrain_cur_tile_mode = 0;
                    g_terrain_cur_mat_id = 0;
                }
            }

            if (F5_PTR_GET(g_terrain_dl_cur, Gfx) != saved_dl) {
                Gfx *dl;
                if (F5_PTR_GET(g_terrain_dl_cur, Gfx) >= ((Gfx *)F5_PTR_GET(g_terrain_dl_end, void))) {
                    F5_PTR_GET(g_terrain_dl_cur, Gfx)->hi = F5_G_CHUNK_LINK;
                    F5_PTR_GET(g_terrain_dl_cur, Gfx)->lo = 0;
                    F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(dl_chunk_new(&g_terrain_dl_end)));
                }
                dl = (Gfx *)F5_PTR_POSTINC(g_terrain_dl_cur, GfxCmd);
                dl->hi = G_LOAD_UCODE | g_terrain_cur_tile_mode;
                dl->lo = ((g_terrain_cur_tex_w - 1) << 21) | (u16)((g_terrain_cur_tex_h - 1) << 5);
            }
        }

        start_x = next_x;
        mask &= ~bit;
        bit = next_bit;
    }
}

static inline GfxCmd *alloc_gfx(void) {
    GfxCmd *c = F5_PTR_GET(g_terrain_water_dl.cur, GfxCmd);
    if ((c - F5_PTR_GET(g_terrain_water_dl.base, GfxCmd)) == TERRAIN_WATER_DL_CHUNK_CAP) {
        c->words.w0 = F5_G_CHUNK_LINK;
        c->words.w1 = 0;
        dl_chunk_chain_append(&g_terrain_water_dl);
    }
    return F5_PTR_POSTINC(g_terrain_water_dl.cur, GfxCmd);
}

void terrain_emit_water_materials(s32 step_x, s32 row_parity, s32 start_x, s32 base_row, u32 *water_mask, u32 *detail_mask) {

    u32 active;
    s32 mask;

    detail_mask[0] &= water_mask[0];
    detail_mask[1] &= water_mask[1];
    water_mask[0] &= detail_mask[0];
    water_mask[1] &= detail_mask[1];
    active = water_mask[0] | water_mask[1];
    mask = 0x80;

    while (active != 0) {
        s32 i;
        s32 not_mask = ~mask;
        s32 next_mask = mask >> 1;

        for (i = 0; i < 2; i++) {
            if (water_mask[i] & mask) {
                u16 water_mode = 0;
                if (detail_mask[i] & mask) {
                    water_mode = TERRAIN_WATER_MODE_TEXTURED;
                }
                if (water_mode == TERRAIN_WATER_MODE_TEXTURED || water_mode != g_terrain_cur_water_mode) {
                    if (water_mode != g_terrain_cur_water_mode) {
                        {
                            GfxCmd *dl = alloc_gfx();
                            dl->words.w0 = G_RDPPIPESYNC;
                            dl->words.w1 = 0;
                        }
                        if (water_mode == TERRAIN_WATER_MODE_TEXTURED) {
                            GfxCmd *dl = alloc_gfx();
                            dl->words.w0 = F5_GBI_CMD(G_TEXTURE, 0x000002) | (((((TerrainWaterTexInfo *)F5_PTR_GET(g_terrain_water_tex_rec, void))->mip_levels - 1) & 7) << 11);
                            dl->words.w1 = 0;
                        } else {
                            {
                                GfxCmd *dl = alloc_gfx();
                                dl->words.w0 = 0xFCFFFFFF;
                                dl->words.w1 = 0xFFFE793C;
                            }
                            {
                                GfxCmd *dl = alloc_gfx();
                                dl->words.w0 = G_TEXTURE;
                                dl->words.w1 = 0;
                            }
                        }
                    }
                    {
                        GfxCmd *dl = alloc_gfx();
                        dl->words.w0 = G_LOAD_UCODE | water_mode;
                        dl->words.w1 = (((TerrainWaterTexInfo *)F5_PTR_GET(g_terrain_water_tex_rec, void))->tex_w << 21) | (((TerrainWaterTexInfo *)F5_PTR_GET(g_terrain_water_tex_rec, void))->tex_h << 5);
                    }
                    g_terrain_cur_water_mode = water_mode;
                    detail_mask[i] |= mask;
                }
            }
        }
        active &= not_mask;
        mask = next_mask;
    }
}

static inline void clamp_span(Span16 *dst, Span16 *clip, Span16 *src, s32 neg_base_x) {
    s16 smin = src->min;
    s16 mn = clip->min;
    s16 mx;
    s16 smax;
    if (mn < smin) {
        mn = smin;
    }
    dst->min = mn + neg_base_x;
    mx = clip->max;
    smax = src->max;
    if (smax < mx) {
        mx = smax;
    }
    dst->max = mx + neg_base_x;
}

static inline void merge_span2(Span16 *dst, Span16 *a, Span16 *b) {
    if (a->min > a->max) {
        *dst = *b;
    } else if (b->min > b->max) {
        *dst = *a;
    } else {
        s16 mn = b->min;
        s16 mx = b->max;
        if (a->min < mn) {
            mn = a->min;
        }
        dst->min = mn;
        if (mx < a->max) {
            mx = a->max;
        }
        dst->max = mx;
    }
}

static inline void merge_span_into(Span16 *dst, Span16 *b) {
    if (dst->min > dst->max) {
        *dst = *b;
    } else if (b->min <= b->max) {
        s32 mn = b->min;
        s32 mx;
        if (dst->min < mn) {
            mn = dst->min;
        }
        dst->min = mn;
        mx = b->max;
        if (mx < dst->max) {
            mx = dst->max;
        }
        dst->max = mx;
    }
}

static inline s32 build_mask(Span16 *s, s32 start, s32 step) {
    s32 x = start;
    s32 m;
    s32 i;
    if (s->min > s->max) {
        return 0;
    }
    m = 0;
    for (i = 0; i < 8; i++) {
        m <<= 1;
        if (x >= s->min && x <= s->max) {
            m |= 1;
        }
        x += step;
    }
    return m;
}

void terrain_emit_strip_column(
    s32 forward_x, s32 forward_y, s32 start_row, s32 strip_rel_x,
    s32 strip_rel_z, s32 lod, s32 cam_rem_x, s32 cam_rem_z,
    s32 cam_grid_z, s32 ring_wrap_dist, Span16 *col_clip, Span16 *row_spans,
    u32 *vtx_row_ptr
) {

    s32 detail_mask[2];
    s32 vis_mask[2];
    s32 clear_mask[2];
    s32 water_mask[2];
    Span16 total;
    Span16 spans[4];
    Span16 detail_spans[2];
    s32 row;
    s32 step_shift;
    s32 row_end;
    s32 base_x;
    s32 dx;
    s32 dy;
    s32 row2_off;
    s32 row3_off;
    s32 tile_x;
    s32 start_x;
    s32 slot_idx;
    s32 slot_base;
    s32 x_dir;
    s32 b0, b1, b2, b3;
    u32 dl1_acc;

    step_shift = 1 << lod;
    dx = -1;
    if (forward_x != 0) {
        dx = 1;
    }
    dy = -2;
    if (forward_y != 0) {
        dy = 2;
    }
    row2_off = -1;
    if (forward_y != 0) {
        row2_off = 2;
    }
    row3_off = -2;
    if (forward_y != 0) {
        row3_off = 3;
    }
    x_dir = -1;
    if (forward_x != 0) {
        x_dir = 1;
    }
    slot_idx = 3;
    if (forward_y != 0) {
        slot_idx = 0;
    }
    slot_base = slot_idx;

    if (forward_y != 0) {
        s32 b = ((s32 *)g_terrain_cam_row)[lod] - (cam_grid_z & 1);
        s32 a = g_terrain_row_end.pair[lod];
        if (b < a) {
            a = b;
        }
        row_end = a;
    } else {
        s32 t = ((s32 *)g_terrain_cam_row)[lod] + 1;
        s32 a = g_terrain_row_start.pair[lod];
        s32 b = t - (cam_grid_z & 1);
        if (a < b) {
            a = b;
        }
        row_end = a;
    }

    row = start_row;
    base_x = (s16)(col_clip->min & ~1);

    while (forward_y ? (row <= row_end) : (row >= row_end)) {
        clamp_span(&spans[0], col_clip, &row_spans[row], -base_x);
        clamp_span(&spans[1], col_clip, &row_spans[row + 1], -base_x);
        clamp_span(&spans[2], col_clip, &row_spans[row + row2_off], -base_x);
        clamp_span(&spans[3], col_clip, &row_spans[row + row3_off], -base_x);

        merge_span2(&total, &spans[0], &spans[1]);
        start_x = ((forward_x != 0) ? total.min : total.max) & TERRAIN_TILE_X_MASK;
        merge_span_into(&total, &spans[2]);
        merge_span_into(&total, &spans[3]);

        if (total.max >= total.min) {
            Gfx *dl;
            u32 addr;

            total.min = total.min & ~1;
            total.max = (total.max + 2) & ~1;
            tile_x = strip_rel_x + total.min;

            if (forward_y != 0) {
                s32 mn = spans[1].min;
                s32 mx;
                if (spans[0].min < mn) {
                    mn = spans[0].min;
                }
                b0 = mn & ~1;
                b2 = total.min;
                mx = spans[1].max;
                if (mx < spans[0].max) {
                    mx = spans[0].max;
                }
                b1 = (mx - b0) + 2;
                b3 = (total.max - b2) + 1;
            } else {
                s32 mn = spans[1].min;
                s32 mx;
                b0 = total.min;
                if (spans[0].min < mn) {
                    mn = spans[0].min;
                }
                b2 = mn & ~1;
                b1 = (total.max - b0) + 1;
                mx = spans[1].max;
                if (mx < spans[0].max) {
                    mx = spans[0].max;
                }
                b3 = (mx - b2) + 2;
            }
            if (b1 < 2) {
                b1 = 0;
            }
            if (b3 < 2) {
                b3 = 0;
            }

            vis_mask[0] = build_mask(&spans[0], start_x, dx);
            vis_mask[1] = build_mask(&spans[1], start_x, dx);

            if (lod == 0) {
                clamp_span(&detail_spans[0], col_clip, &((Span16 *)F5_PTR_GET(g_terrain_detail_spans, void))[row], -base_x);
                clamp_span(&detail_spans[1], col_clip, &((Span16 *)F5_PTR_GET(g_terrain_detail_spans, void))[row + 1], -base_x);
                detail_mask[0] = build_mask(&detail_spans[0], start_x, dx);
                detail_mask[1] = build_mask(&detail_spans[1], start_x, dx);
            } else {
                detail_mask[0] = 0;
                detail_mask[1] = 0;
            }

            if (forward_y == 0) {
                s32 swap_mask = vis_mask[0];
                vis_mask[0] = vis_mask[1];
                vis_mask[1] = swap_mask;
                swap_mask = detail_mask[0];
                detail_mask[0] = detail_mask[1];
                detail_mask[1] = swap_mask;
            }

            clear_mask[1] = 0;
            clear_mask[0] = detail_mask[1] >> 1;
            if (g_terrain_cur_mat_id != 0) {
                clear_mask[0] |= TERRAIN_CLEAR_MAT_BIT;
                clear_mask[1] = ~vis_mask[0] & TERRAIN_CLEAR_MAT_BIT;
            }
            clear_mask[0] &= vis_mask[0] & ~detail_mask[0];
            clear_mask[1] &= vis_mask[1] & ~detail_mask[1];

            if (ring_wrap_dist == 0) {
                Gfx *g;
                if (F5_PTR_GET(g_terrain_dl_cur, Gfx) >= ((Gfx *)F5_PTR_GET(g_terrain_dl_end, void))) {
                    F5_PTR_GET(g_terrain_dl_cur, Gfx)->hi = F5_G_CHUNK_LINK;
                    F5_PTR_GET(g_terrain_dl_cur, Gfx)->lo = 0;
                    F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(dl_chunk_new(&g_terrain_dl_end)));
                }
                g = (Gfx *)F5_PTR_POSTINC(g_terrain_dl_cur, GfxCmd);
                g->hi = F5_GBI_CMD(G_MOVEWORD, 0x000DBA);
                g->lo = (((s32 *)g_hmap_vtx_stride)[0] - 1) * -(((s32 *)g_hmap_vtx_stride)[0] * 4);
                if (g_has_water != 0) {
                    Gfx *g2;
                    if ((F5_PTR_GET(g_terrain_water_dl.cur, Gfx) - F5_PTR_GET(g_terrain_water_dl.base, Gfx)) == TERRAIN_WATER_DL_CHUNK_CAP) {
                        F5_PTR_GET(g_terrain_water_dl.cur, Gfx)->hi = F5_G_CHUNK_LINK;
                        F5_PTR_GET(g_terrain_water_dl.cur, Gfx)->lo = 0;
                        dl_chunk_chain_append(&g_terrain_water_dl);
                    }
                    g2 = (Gfx *)F5_PTR_POSTINC(g_terrain_water_dl.cur, GfxCmd);
                    g2->hi = F5_GBI_CMD(G_MOVEWORD, 0x000DBA);
                    g2->lo = (((s32 *)g_hmap_vtx_stride)[0] - 1) * -(((s32 *)g_hmap_vtx_stride)[0] * 4);
                }
            }

            if (F5_PTR_GET(g_terrain_dl_cur, Gfx) + 2 >= ((Gfx *)F5_PTR_GET(g_terrain_dl_end, void))) {
                F5_PTR_GET(g_terrain_dl_cur, Gfx)->hi = F5_G_CHUNK_LINK;
                F5_PTR_GET(g_terrain_dl_cur, Gfx)->lo = 0;
                F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(dl_chunk_new(&g_terrain_dl_end)));
            }
            dl = F5_PTR_GET(g_terrain_dl_cur, Gfx);
            F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(dl + 3));

            if ((detail_mask[0] | clear_mask[0] | detail_mask[1] | clear_mask[1]) != 0) {
                s32 ry = ((s32 *)g_terrain_cam_row)[lod] - 1;
                terrain_emit_tile_materials(dx, forward_y, base_x + start_x, (ry - row) + cam_grid_z, detail_mask, clear_mask);
            }

            {
                u32 w0lo;
                u32 w0part;
                dl[0].hi = F5_G_TRI_BATCH | (((start_x * 2) & TERRAIN_DL_BYTE_MASK) << 16) | ((((slot_idx * 40) + TERRAIN_STRIP_DMEM_BASE) | TERRAIN_STRIP_DMEM_FLAG) & TERRAIN_DL_HALF_MASK);
                w0lo = (((tile_x * step_shift) - cam_rem_x) << 24) | (((x_dir * 2) & TERRAIN_DL_BYTE_MASK) << 16);
                w0part = (((strip_rel_z * step_shift) - cam_rem_z) & TERRAIN_DL_BYTE_MASK) << 8;
                dl[1].hi = ((b0 & TERRAIN_DL_BYTE_MASK) << 24) | ((b1 & TERRAIN_DL_BYTE_MASK) << 16) | ((b2 & TERRAIN_DL_BYTE_MASK) << 8) | (b3 & TERRAIN_DL_BYTE_MASK);
                do {
                    w0lo |= w0part;
                } while (0);
                dl[0].lo = w0lo | TERRAIN_DL_CMD_STRIP;
            }
            dl1_acc = ((detail_mask[0] | clear_mask[0]) << 24) | (((u8)vis_mask[0]) << 16);
            dl1_acc |= (((detail_mask[1] | clear_mask[1]) & TERRAIN_DL_BYTE_MASK) << 8);
            dl1_acc |= ((u8)vis_mask[1]);
            dl[1].lo = dl1_acc;
            dl[2].hi = (total.min << 26) | (addr = (u32)vtx_row_ptr & TERRAIN_DL_ADDR24_MASK);
            {
                u32 lo_word;
                dl1_acc = total.max << 26;
                if (lod == 0) {
                    lo_word = dl1_acc | ((u32)(vtx_row_ptr + g_hmap_vtx_plane_size) & TERRAIN_DL_ADDR24_MASK);
                } else {
                    lo_word = dl1_acc | addr;
                }
                dl[2].lo = lo_word;
            }
            if (lod == 0 && g_has_water != 0) {
                s32 wx = base_x + start_x;
                s32 off;

                {
                    s32 ry = ((s32 *)g_terrain_cam_row)[0] - 1;
                    water_mask_spans(forward_x, forward_y, wx, (ry - row) + cam_grid_z, vis_mask, water_mask);
                }
                if ((F5_PTR_GET(g_terrain_water_dl.cur, Gfx) - F5_PTR_GET(g_terrain_water_dl.base, Gfx)) >= TERRAIN_WATER_DL_FLUSH_3_CMDS) {
                    F5_PTR_GET(g_terrain_water_dl.cur, Gfx)->hi = F5_G_CHUNK_LINK;
                    F5_PTR_GET(g_terrain_water_dl.cur, Gfx)->lo = 0;
                    dl_chunk_chain_append(&g_terrain_water_dl);
                }
                dl = F5_PTR_GET(g_terrain_water_dl.cur, Gfx);
                F5_PTR_SET(g_terrain_water_dl.cur, GfxCmd, (GfxCmd *)(dl + 3));
                if ((water_mask[0] | water_mask[1]) != 0) {
                    s32 ry = ((s32 *)g_terrain_cam_row)[0] - 1;
                    terrain_emit_water_materials(dx, forward_y, wx, (ry - row) + cam_grid_z, water_mask, detail_mask);
                }
                off = (vtx_row_ptr - F5_PTR_GET(g_hmap_vtx_buf, u32));
                dl[0].hi = F5_G_TRI_BATCH | (((start_x * 2) & TERRAIN_DL_BYTE_MASK) << 16) | ((((slot_idx * 40) + TERRAIN_STRIP_DMEM_BASE) | TERRAIN_STRIP_DMEM_FLAG) & TERRAIN_DL_HALF_MASK);
                dl[0].lo = (tile_x << 24) | (((x_dir * 2) & TERRAIN_DL_BYTE_MASK) << 16) | ((strip_rel_z & TERRAIN_DL_BYTE_MASK) << 8) | TERRAIN_DL_CMD_WATER_STRIP;
                dl[1].hi = ((b0 & TERRAIN_DL_BYTE_MASK) << 24) | ((b1 & TERRAIN_DL_BYTE_MASK) << 16) | ((b2 & TERRAIN_DL_BYTE_MASK) << 8) | (b3 & TERRAIN_DL_BYTE_MASK);
                dl[1].lo = (((u8)detail_mask[0]) << 24) | (((u8)water_mask[0]) << 16) | (((u8)detail_mask[1]) << 8) | ((u8)water_mask[1]);
                dl[2].hi = (total.min << 26) | ((u32)(F5_PTR_GET(g_hmap_water_buf_a, u32) + off) & TERRAIN_DL_ADDR24_MASK);
                dl[2].lo = (total.max << 26) | ((u32)(F5_PTR_GET(g_hmap_water_buf_b, u32) + off) & TERRAIN_DL_ADDR24_MASK);
            }
        }

        if (ring_wrap_dist == 0) {
            Gfx *g;
            if (F5_PTR_GET(g_terrain_dl_cur, Gfx) >= ((Gfx *)F5_PTR_GET(g_terrain_dl_end, void))) {
                F5_PTR_GET(g_terrain_dl_cur, Gfx)->hi = F5_G_CHUNK_LINK;
                F5_PTR_GET(g_terrain_dl_cur, Gfx)->lo = 0;
                F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(dl_chunk_new(&g_terrain_dl_end)));
            }
            g = (Gfx *)F5_PTR_POSTINC(g_terrain_dl_cur, GfxCmd);
            g->hi = F5_GBI_CMD(G_MOVEWORD, 0x000DBA);
            g->lo = ((s32 *)g_hmap_vtx_stride)[0] * 4;
            if (g_has_water != 0) {
                Gfx *g2;
                if ((F5_PTR_GET(g_terrain_water_dl.cur, Gfx) - F5_PTR_GET(g_terrain_water_dl.base, Gfx)) == TERRAIN_WATER_DL_CHUNK_CAP) {
                    F5_PTR_GET(g_terrain_water_dl.cur, Gfx)->hi = F5_G_CHUNK_LINK;
                    F5_PTR_GET(g_terrain_water_dl.cur, Gfx)->lo = 0;
                    dl_chunk_chain_append(&g_terrain_water_dl);
                }
                g2 = (Gfx *)F5_PTR_POSTINC(g_terrain_water_dl.cur, GfxCmd);
                g2->hi = F5_GBI_CMD(G_MOVEWORD, 0x000DBA);
                g2->lo = ((s32 *)g_hmap_vtx_stride)[0] * 4;
            }
        }

        strip_rel_z -= dy;
        ring_wrap_dist -= dy;
        slot_idx = ((slot_idx + 1) % 3) + slot_base;
        vtx_row_ptr += dy * ((s32 *)g_hmap_vtx_stride)[lod];
        if (ring_wrap_dist == -1) {
            vtx_row_ptr -= ((s32 *)g_hmap_vtx_stride)[0] * ((s32 *)g_hmap_vtx_stride)[0];
        } else if (ring_wrap_dist == 0) {
            vtx_row_ptr += ((s32 *)g_hmap_vtx_stride)[0] * ((s32 *)g_hmap_vtx_stride)[0];
        }
        row += dy;
    }
}

inline static GfxCmd *alloc_wdl(void) {
    GfxCmd *c = F5_PTR_GET(g_terrain_water_dl.cur, GfxCmd);
    if ((c - F5_PTR_GET(g_terrain_water_dl.base, GfxCmd)) == TERRAIN_WATER_DL_CHUNK_CAP) {
        c->words.w0 = F5_G_CHUNK_LINK;
        c->words.w1 = 0;
        dl_chunk_chain_append(&g_terrain_water_dl);
    }
    return F5_PTR_POSTINC(g_terrain_water_dl.cur, GfxCmd);
}

void terrain_emit_frame_uniforms(RenderCfg *cfg, f32 fog_time) {

    Color3Pad fog_col0;
    Color3Pad fog_col1;
    GfxPad cc_terrain;
    GfxPad cc_water;
    f32 fog_dist_a;
    f32 fog_dist_b;
    s32 fog_alpha_a;
    s32 fog_alpha_b;
    f32 lod_near_sq;
    f32 lod_fade_sq;
    f32 draw_dist_grid;
    f32 dx;
    f32 dy;
    f32 fog_a_grid;
    f32 fog_b_grid;
    s32 fix_dx;
    s32 fix_dy;
    s32 fix_fade_sq;
    s32 fix_inv_lod;
    s32 fix_inv_draw;
    s32 fix_fog_a;
    s32 fix_fog_b;
    s32 hi_fade_sq;
    s32 hi_inv_lod;
    s32 hi_inv_draw;
    s32 hi_fog_a;
    s32 hi_fog_b;
    u32 w_xy;
    u32 w_fade_sq;
    u32 w_inv_lod;
    u32 w_fog_a;
    u32 w_fog_b;
    u32 w_inv_draw;
    GfxCmd *g;

    lod_near_sq = cfg->lod_near * cfg->lod_near;
    dx = ((f32 *)g_terrain_cam_grid_pos)[0] - ((f32)g_terrain_cam_grid_x);
    dy = ((f32 *)g_terrain_cam_grid_pos)[1] - ((f32)g_terrain_cam_grid_z);
    lod_fade_sq = cfg->lod_fade * cfg->lod_fade;
    dx *= 65536.0f;
    dy *= 65536.0f;
    fix_dx = (s32)dx;
    fix_dy = (s32)dy;
    fix_fade_sq = (s32)(lod_fade_sq * 65536.0f);
    fix_inv_lod = (s32)((32767.0f / (lod_near_sq - lod_fade_sq)) * (-65536.0f));
    draw_dist_grid = (((cfg->draw_dist * g_target_fps) * ((TerrainUniformGlobals *)g_terrain_state)->inv_scale_x) * 0.25f) + 5.0f;
    fix_inv_draw = (s32)((32767.0f / ((draw_dist_grid * draw_dist_grid) - 0.0f)) * 65536.0f);
    fog_params_eval(fog_col0.c, fog_col1.c, &fog_dist_a, &fog_dist_b, &fog_alpha_a, &fog_alpha_b, fog_time);
    fog_a_grid = ((fog_dist_a * g_target_fps) * ((TerrainUniformGlobals *)g_terrain_state)->inv_scale_x) * 0.25f;
    fog_b_grid = ((fog_dist_b * g_target_fps) * ((TerrainUniformGlobals *)g_terrain_state)->inv_scale_x) * 0.25f;
    hi_fade_sq = fix_fade_sq >> 16;
    hi_inv_lod = fix_inv_lod >> 16;
    hi_inv_draw = fix_inv_draw >> 16;
    fix_fog_a = (s32)((((f32)fog_alpha_a) / ((fog_a_grid * fog_a_grid) - 0.0f)) * (-65536.0f));
    hi_fog_a = fix_fog_a >> 16;
    fix_fog_b = (s32)((((f32)fog_alpha_b) / ((fog_b_grid * fog_b_grid) - 0.0f)) * (-65536.0f));
    hi_fog_b = fix_fog_b >> 16;
    if ((F5_PTR_GET(g_terrain_dl_cur, GfxCmd) + 8) > ((GfxCmd *)F5_PTR_GET(g_terrain_dl_end, void))) {
        F5_PTR_GET(g_terrain_dl_cur, GfxCmd)->words.w0 = F5_G_CHUNK_LINK;
        F5_PTR_GET(g_terrain_dl_cur, GfxCmd)->words.w1 = 0;
        F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(dl_chunk_new(&g_terrain_dl_end)));
    }
    g = F5_PTR_GET(g_terrain_dl_cur, GfxCmd);
    g[0].words.w0 = F5_G_TRI_BATCH;
    g[0].words.w1 = ((F5_PTR_ADDR(F5_PTR_GET(g_terrain_tri_lut, void)) & TERRAIN_DL_ADDR24_MASK) << 8) | TERRAIN_DL_CMD_SETUP;
    w_xy = (((u32)fix_dx) << 16) | (((u32)fix_dy) & TERRAIN_DL_HALF_MASK);
    g[1].words.w0 = w_xy;
    g[1].words.w1 = 0;
    w_fade_sq = (((u32)fix_fade_sq) << 16) | (((u32)hi_fade_sq) & TERRAIN_DL_HALF_MASK);
    g[2].words.w0 = w_fade_sq;
    w_inv_lod = (((u32)fix_inv_lod) << 16) | (((u32)hi_inv_lod) & TERRAIN_DL_HALF_MASK);
    g[2].words.w1 = w_inv_lod;
    g[3].words.w0 = 0;
    w_fog_a = (((u32)fix_fog_a) << 16) | (((u32)hi_fog_a) & TERRAIN_DL_HALF_MASK);
    g[3].words.w1 = w_fog_a;
    g[4].words.w0 = 0;
    w_fog_b = (((u32)fix_fog_b) << 16) | (((u32)hi_fog_b) & TERRAIN_DL_HALF_MASK);
    g[4].words.w1 = w_fog_b;
    g[5].words.w0 = ((((u32)fog_col0.c[0]) << 24) | (((u32)fog_col0.c[1]) << 16)) | (((u32)fog_col0.c[2]) << 8);
    g[5].words.w1 = ((((u32)fog_col1.c[0]) << 24) | (((u32)fog_col1.c[1]) << 16)) | (((u32)fog_col1.c[2]) << 8);
    g[6].words.w0 = ((fog_alpha_a & TERRAIN_DL_HALF_MASK) << 16) | (fog_alpha_b & TERRAIN_DL_HALF_MASK);
    g[6].words.w1 = 0;
    g[7].words.w0 = 0;
    w_inv_draw = (((u32)fix_inv_draw) << 16) | (((u32)hi_inv_draw) & TERRAIN_DL_HALF_MASK);
    g[7].words.w1 = w_inv_draw;
    F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(g + 8));
    cc_terrain.g.words.w0 = F5_GBI_CMD(G_SETCOMBINE, 0x127E8B);
    cc_terrain.g.words.w1 = 0xF0FFFE3F;
    {
        GfxCmd *cmd;
        if (F5_PTR_GET(g_terrain_dl_cur, GfxCmd) >= ((GfxCmd *)F5_PTR_GET(g_terrain_dl_end, void))) {
            F5_PTR_GET(g_terrain_dl_cur, GfxCmd)->words.w0 = F5_G_CHUNK_LINK;
            F5_PTR_GET(g_terrain_dl_cur, GfxCmd)->words.w1 = 0;
            F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(dl_chunk_new(&g_terrain_dl_end)));
        }
        cmd = F5_PTR_POSTINC(g_terrain_dl_cur, GfxCmd);
        cmd->words.w0 = F5_GBI_CMD(G_MOVEWORD, 0x000E64);
        cmd->words.w1 = (g_is_low_res_mode != 0) ? (0x0C192068) : (0x0C192220);
    }
    {
        GfxCmd *cmd;
        if (F5_PTR_GET(g_terrain_dl_cur, GfxCmd) >= ((GfxCmd *)F5_PTR_GET(g_terrain_dl_end, void))) {
            F5_PTR_GET(g_terrain_dl_cur, GfxCmd)->words.w0 = F5_G_CHUNK_LINK;
            F5_PTR_GET(g_terrain_dl_cur, GfxCmd)->words.w1 = 0;
            F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(dl_chunk_new(&g_terrain_dl_end)));
        }
        cmd = F5_PTR_POSTINC(g_terrain_dl_cur, GfxCmd);
        cmd->words.w0 = F5_GBI_CMD(G_MOVEWORD, 0x000E68);
        cmd->words.w1 = cc_terrain.g.words.w0;
    }
    {
        GfxCmd *cmd;
        if (F5_PTR_GET(g_terrain_dl_cur, GfxCmd) >= ((GfxCmd *)F5_PTR_GET(g_terrain_dl_end, void))) {
            F5_PTR_GET(g_terrain_dl_cur, GfxCmd)->words.w0 = F5_G_CHUNK_LINK;
            F5_PTR_GET(g_terrain_dl_cur, GfxCmd)->words.w1 = 0;
            F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(dl_chunk_new(&g_terrain_dl_end)));
        }
        cmd = F5_PTR_POSTINC(g_terrain_dl_cur, GfxCmd);
        cmd->words.w0 = F5_GBI_CMD(G_MOVEWORD, 0x000E6C);
        cmd->words.w1 = cc_terrain.g.words.w1;
    }
    if (g_has_water != 0) {
        WaterInfo *water_info = F5_PTR_GET(F5_PTR_GET(((TerrainUniformGlobals *)g_terrain_state)->hdr, TerrainWaterStateHdr)->water, WaterInfo);
        s32 amp0_fix = (s32)((water_info->amp0 * 2.0f) * 65536.0f);
        s32 hi_amp0 = amp0_fix >> 16;
        s32 amp1_fix = (s32)((water_info->amp1 * 2.0f) * 65536.0f);
        s32 hi_amp1 = amp1_fix >> 16;
        f32 water_base_h = (water_info->base_h + 128.0f) * 256.0f;
        {
            GfxCmd *c = F5_PTR_GET(g_terrain_water_dl.cur, GfxCmd);
            if ((c - F5_PTR_GET(g_terrain_water_dl.base, GfxCmd)) >= TERRAIN_WATER_DL_FLUSH_8_CMDS) {
                c->words.w0 = F5_G_CHUNK_LINK;
                c->words.w1 = 0;
                dl_chunk_chain_append(&g_terrain_water_dl);
            }
        }
        {
            u32 hi = (((s32)g_water_scroll_u) & TERRAIN_DL_BYTE_MASK) << 16;
            u32 lo = (((s32)water_base_h) & TERRAIN_DL_HALF_MASK) | F5_G_TRI_BATCH;
            GfxCmd *g2 = F5_PTR_GET(g_terrain_water_dl.cur, GfxCmd);
            g2[0].words.w0 = hi | lo;
            g2[0].words.w1 = ((F5_PTR_ADDR(F5_PTR_GET(g_terrain_tri_lut, void)) & TERRAIN_DL_ADDR24_MASK) << 8) | TERRAIN_DL_CMD_SETUP;
            g2[1].words.w0 = w_xy;
            g2[1].words.w1 = g_water_wave_lut & TERRAIN_DL_ADDR24_MASK;
            g2[2].words.w0 = w_fade_sq;
            g2[2].words.w1 = w_inv_lod;
            g2[3].words.w0 = 0;
            g2[3].words.w1 = w_fog_a;
            g2[4].words.w0 = 0;
            g2[4].words.w1 = w_fog_b;
            g2[5].words.w0 = (((((u32)fog_col0.c[0]) << 24) | (((u32)fog_col0.c[1]) << 16)) | (((u32)fog_col0.c[2]) << 8)) | (((s32)g_water_scroll_v) & TERRAIN_DL_BYTE_MASK);
            g2[5].words.w1 = (((((u32)fog_col1.c[0]) << 24) | (((u32)fog_col1.c[1]) << 16)) | (((u32)fog_col1.c[2]) << 8)) | (hi_amp0 & TERRAIN_DL_BYTE_MASK);
            g2[6].words.w0 = ((fog_alpha_a & TERRAIN_DL_HALF_MASK) << 16) | (fog_alpha_b & TERRAIN_DL_HALF_MASK);
            g2[6].words.w1 = ((u32)amp0_fix) << 16;
            g2[7].words.w0 = (((u32)amp1_fix) << 16) | (((u32)hi_amp1) & TERRAIN_DL_HALF_MASK);
            g2[7].words.w1 = w_inv_draw;
        }
        F5_PTR_ADD(g_terrain_water_dl.cur, GfxCmd, 8);
        {
            GfxCmd *cmd = alloc_wdl();
            cmd->words.w0 = F5_GBI_CMD(G_MOVEWORD, 0x000E64);
            cmd->words.w1 = (g_is_low_res_mode != 0) ? (0x0C192058) : (0x0C192210);
        }
        {
            GfxCmd *cmd = alloc_wdl();
            cmd->words.w0 = F5_GBI_CMD(G_MOVEWORD, 0x000E68);
            cmd->words.w1 = cc_terrain.g.words.w0;
        }
        {
            GfxCmd *cmd = alloc_wdl();
            cmd->words.w0 = F5_GBI_CMD(G_MOVEWORD, 0x000E6C);
            cmd->words.w1 = cc_terrain.g.words.w1;
        }
        cc_water.g.words.w0 = F5_GBI_CMD(G_SETCOMBINE, 0x121A24);
        cc_water.g.words.w1 = 0xFF37F9FC;
        {
            GfxCmd *cmd = alloc_wdl();
            cmd->words.w0 = F5_GBI_CMD(G_MOVEWORD, 0x000E74);
            cmd->words.w1 = (g_is_low_res_mode != 0) ? (0x00552058) : (0x00552210);
        }
        {
            GfxCmd *cmd = alloc_wdl();
            cmd->words.w0 = F5_GBI_CMD(G_MOVEWORD, 0x000E78);
            cmd->words.w1 = cc_water.g.words.w0;
        }
        {
            GfxCmd *cmd = alloc_wdl();
            cmd->words.w0 = F5_GBI_CMD(G_MOVEWORD, 0x000E7C);
            cmd->words.w1 = cc_water.g.words.w1;
        }
    }
}

void terrain_emit_lod_params(TerrainLodDistCfg *cfg, s32 lod, s32 cam_rem_x, s32 cam_rem_z) {

    int step_lo;
    s32 step;
    s32 morph_scale;
    s32 scale;
    f32 scale_f;
    f32 d0;
    f32 d1;
    f32 d0sq;
    s32 fix_d0sq;
    s32 fix_inv_span;
    s32 hi_d0sq;
    s32 hi_inv_span;
    u32 step_word;
    u32 stride_cmd;
    u32 w1;
    GfxCmd *dl;

    morph_scale = 0xB000;
    step = 1 << lod;
    if (lod == 1) {
        morph_scale = 0xD000;
    }
    if (g_render_opt_flags & TERRAIN_RENDER_OPT_MORPH) {
        morph_scale = (s32)(((f32)morph_scale) * g_terrain_morph_pulse);
    }
    scale = 0;
    if (lod <= 0) {
        scale = 0x7FFF;
    }
    d0 = cfg->lod_dists[lod] + (((f32)step) * sqrtf(2.0f));
    d1 = cfg->lod_dists[lod + 1];
    d0sq = d0 * d0;
    fix_d0sq = (s32)(d0sq * 65536.0f);
    scale_f = (f32)scale;
    fix_inv_span = (s32)((((f32)scale) / ((d1 * d1) - d0sq)) * (-65536.0f));
    hi_inv_span = fix_inv_span >> 16;
    hi_d0sq = fix_d0sq >> 16;
    if ((F5_PTR_GET(g_terrain_dl_cur, GfxCmd) + 1) >= ((GfxCmd *)F5_PTR_GET(g_terrain_dl_end, void))) {
        F5_PTR_GET(g_terrain_dl_cur, GfxCmd)->words.w0 = F5_G_CHUNK_LINK;
        F5_PTR_GET(g_terrain_dl_cur, GfxCmd)->words.w1 = 0;
        F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(dl_chunk_new(&g_terrain_dl_end)));
    }
    step_lo = step & TERRAIN_DL_BYTE_MASK;
    if (((u32)step_lo << 1) & 1U) {
        g_has_water = (u8)step_lo;
    }
    {
        u32 tab_lo = (((u32 *)g_hmap_vtx_stride)[lod] * 4) & TERRAIN_DL_HALF_MASK;
        step_word = step_lo << 16;
        stride_cmd = tab_lo | F5_G_TRI_BATCH;
    }
    dl = F5_PTR_GET(g_terrain_dl_cur, GfxCmd);
    dl[0].words.w0 = step_word | stride_cmd;
    dl[1].words.w0 = (fix_d0sq << 16) | (hi_d0sq & TERRAIN_DL_HALF_MASK);
    dl[1].words.w1 = (fix_inv_span << 16) | (hi_inv_span & TERRAIN_DL_HALF_MASK);
    w1 = (((step * step) << 24) | ((morph_scale & TERRAIN_DL_HALF_MASK) << 8)) | TERRAIN_DL_CMD_SETUP;
    dl[0].words.w1 = w1;
    dl += 2;
    F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(dl));
    if ((lod == 0) && (g_has_water != 0)) {
        s32 water_inv_fix = (s32)((scale_f / 24.0f) * (-65536.0f));
        s32 water_inv_hi = water_inv_fix >> 16;
        if (((s32)(F5_PTR_GET(g_terrain_water_dl.cur, GfxCmd) - F5_PTR_GET(g_terrain_water_dl.base, GfxCmd))) >= TERRAIN_WATER_DL_FLUSH_2_CMDS) {
            GfxCmd *p = F5_PTR_GET(g_terrain_water_dl.cur, GfxCmd);
            p->words.w0 = F5_G_CHUNK_LINK;
            p->words.w1 = 0;
            dl_chunk_chain_append(&g_terrain_water_dl);
        }
        {
            u32 water_stride_cmd = ((((u32 *)g_hmap_vtx_stride)[0] * 4) & TERRAIN_DL_HALF_MASK) | F5_G_TRI_BATCH;
            GfxCmd *p = F5_PTR_GET(g_terrain_water_dl.cur, GfxCmd);
            p[0].words.w0 = step_word | water_stride_cmd;
            p[0].words.w1 = w1;
            p[1].words.w0 = 0x19;
            p[1].words.w1 = (water_inv_fix << 16) | (water_inv_hi & TERRAIN_DL_HALF_MASK);
            F5_PTR_ADD(g_terrain_water_dl.cur, GfxCmd, 2);
        }
    }
}

static __inline__ s32 split_cse2(s32 a, s32 live, s32 v) {
    s32 b = 1;
    s32 c = 1;
    if (a) {
        b = 0;
    }
    if (b == 0 && live != 0) {
        c = 0;
    }
    if (c == 0 && live != 0) {
        v ^= 2;
    }
    return v;
}

void terrain_emit_all_lods(RenderCfg *cfg, f32 fog_time) {

    RangePad col_clip;

    s32 y0, y1;
    s32 cx, rx, ry;
    s32 x_base;
    s32 ring_tiles;
    s32 wrap0, wrap1;
    u32 *row0;
    u32 *row1;
    s32 lod;
    s32 cy;
    s32 x_off;
    u32 *vtx0;
    u32 *vtx1;
    Span16 *spans_ptr;
    s32 da = 0, db = 0;
    s32 shx, shy;

    terrain_emit_frame_uniforms(cfg, fog_time);

    for (lod = 1; lod >= 0; lod--) {
        s32 x = g_terrain_cam_grid_x;
        s32 y = g_terrain_cam_grid_z;
        cx = x >> lod;
        cy = y >> lod;
        shx = cx << lod;
        rx = x - shx;
        shy = cy << lod;
        ry = y - shy;
        terrain_emit_lod_params((TerrainLodDistCfg *)cfg, lod, rx, ry);

        x_base = cx + (cx & 1);
        y0 = ((s32 *)g_terrain_cam_row)[lod] - g_terrain_row_start.lod[lod] - 1;
        x_off = -(((x_base - g_terrain_x_bounds[lod].min) + 7) & ~7);
        y1 = ((s32 *)g_terrain_cam_row)[lod] - g_terrain_row_end.lod[lod];

        if (lod == 0 && g_is_low_ram_4mb != 0) {
            s32 stride = ((s32 *)g_hmap_vtx_stride)[0];
            s32 half;
            s32 x_delta, cy_sub, tmp_row, row_off;
            s32 mod4, row_sub, diff;
            ring_tiles = stride / 4;
            half = ring_tiles / 2;
            x_delta = half * 4 + (cx & 3) + (cx & 1) + x_off;
            cy_sub = (cy & 3) - 3;
            tmp_row = (half * 4 - cy_sub) - 1;
            row_off = tmp_row - y0;
            mod4 = ((g_hmap_ring_wrap_row + half) % ring_tiles) * 4;
            row_sub = row_off - 3;
            wrap0 = mod4 - row_sub;
            y = wrap0 + 1;
            diff = g_terrain_row_end.lod[0] - g_terrain_row_start.lod[0];
            wrap1 = y - diff;
            vtx0 = F5_PTR_GET(g_hmap_ring_ptr, u32) + x_delta + row_off * stride;
            vtx1 = vtx0 + (diff - 1) * stride;
            if (wrap0 < 0) {
                vtx0 -= stride * stride;
            }
            if (wrap1 < 0) {
                vtx1 -= stride * stride;
            }
            row0 = vtx0 - x_delta;
            row1 = vtx1 - x_delta;
        } else {
            u32 *base;
            s32 h, cy1;
#ifdef PC_PORT
            /* PC_PORT: In 8 MB mode there is no ring-buffer wrap; N64 used 100 as a
             * "never hits 0" sentinel because 4:3 frustums span < 100 heightmap rows.
             * Widescreen/ultrawide frustums on PC can exceed 100 rows, so use a large
             * sentinel that never triggers a spurious ring-wrap pointer rewind. */
            wrap1 = 0x10000;
            wrap0 = 0x10000;
#else
            wrap1 = 100;
            wrap0 = 100;
#endif
            base = F5_PTR_GET((&g_hmap_vtx_buf)[lod], u32) + x_base;
            h = F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainLodDimHdr)->height >> lod;
            cy1 = cy + 1;
            vtx0 = base + x_off + ((h - cy1 - y0) * ((s32 *)g_hmap_vtx_stride)[lod]);
            vtx1 = vtx0 + ((g_terrain_row_end.lod[lod] - g_terrain_row_start.lod[lod] - 1) * ((s32 *)g_hmap_vtx_stride)[lod]);
        }

        if (lod != 0) {
            spans_ptr = F5_PTR_GET(g_terrain_lod1_spans[0], Span16);
        } else {
            spans_ptr = F5_PTR_GET(g_terrain_lod0_spans, Span16);
        }

        {
            for (; x_off < 0; x_off += 8, vtx0 += 8, vtx1 += 8) {
                s32 t = x_base + x_off;
                t += 7;
                {
                    s32 lim = cx - 1;
                    if (t < lim) {
                        lim = t;
                    }
                    da = split_cse2(0, (s32)spans_ptr, da);
                    {
                        RangePad *rp = &col_clip;
                        s32 arg_x;
                        s32 cur_x = x_base + x_off;
                        col_clip.minX = cur_x;
                        rp->maxX = lim;
                        da = cur_x ^ db;
                        db = (s32)spans_ptr ^ da;
                        arg_x = x_off + (cx & 1);
                        if (cy & 1) {
                            terrain_emit_strip_column(1, 1, g_terrain_row_start.lod[lod], arg_x, y0, lod, rx, ry, cy, wrap0, (Span16 *)rp, spans_ptr, vtx0);
                            terrain_emit_strip_column(1, 0, g_terrain_row_end.lod[lod], arg_x, y1, lod, rx, ry, cy, wrap1, (Span16 *)rp, spans_ptr, vtx1);
                        } else {
                            terrain_emit_strip_column(1, 0, g_terrain_row_end.lod[lod], arg_x, y1, lod, rx, ry, cy, wrap1, (Span16 *)rp, spans_ptr, vtx1);
                            terrain_emit_strip_column(1, 1, g_terrain_row_start.lod[lod], arg_x, y0, lod, rx, ry, cy, wrap0, (Span16 *)rp, spans_ptr, vtx0);
                        }
                    }
                }
            }
        }

        x_base = cx - (cx & 1);
        x_off = (g_terrain_x_bounds[lod].max - x_base) & ~7;
        if (lod == 0 && g_is_low_ram_4mb != 0) {
            vtx0 = row0 + (ring_tiles / 2) * 4 + (cx & 3) - (cx & 1) + x_off;
            x = (cx & 1) << 2;
            vtx1 = (u32 *)((u8 *)(row1 + (ring_tiles / 2) * 4 + (cx & 3)) - x) + x_off;
        } else {
            u32 *base = F5_PTR_GET((&g_hmap_vtx_buf)[lod], u32) + x_base;
            s32 h = F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainLodDimHdr)->height >> lod;
            s32 cy1 = cy + 1;
            vtx0 = base + x_off + ((h - cy1 - y0) * ((s32 *)g_hmap_vtx_stride)[lod]);
            vtx1 = vtx0 + ((g_terrain_row_end.lod[lod] - g_terrain_row_start.lod[lod] - 1) * ((s32 *)g_hmap_vtx_stride)[lod]);
        }

        if (lod != 0) {
            spans_ptr = F5_PTR_GET(g_terrain_lod1_spans[1], Span16);
        } else {
            spans_ptr = F5_PTR_GET(g_terrain_lod0_spans, Span16);
        }

        for (; x_off >= 0; x_off -= 8, vtx0 -= 8, vtx1 -= 8) {
            s32 start_x = (x_off > 0) ? (x_base + x_off) : cx;
            RangePad *rp = &col_clip;
            col_clip.minX = start_x;
            rp->maxX = x_base + x_off + 7;
            {
                s32 arg_x = x_off - (cx & 1);
                if (cy & 1) {
                    terrain_emit_strip_column(0, 1, g_terrain_row_start.lod[lod], arg_x, y0, lod, rx, ry, cy, wrap0, (Span16 *)rp, spans_ptr, vtx0);
                    terrain_emit_strip_column(0, 0, g_terrain_row_end.lod[lod], arg_x, y1, lod, rx, ry, cy, wrap1, (Span16 *)rp, spans_ptr, vtx1);
                } else {
                    terrain_emit_strip_column(0, 0, g_terrain_row_end.lod[lod], arg_x, y1, lod, rx, ry, cy, wrap1, (Span16 *)rp, spans_ptr, vtx1);
                    terrain_emit_strip_column(0, 1, g_terrain_row_start.lod[lod], arg_x, y0, lod, rx, ry, cy, wrap0, (Span16 *)rp, spans_ptr, vtx0);
                }
            }
        }
    }

    if (F5_PTR_GET(g_terrain_dl_cur, TerrainLodGfxCmd) >= ((TerrainLodGfxCmd *)F5_PTR_GET(g_terrain_dl_end, void))) {
        F5_PTR_GET(g_terrain_dl_cur, TerrainLodGfxCmd)->w0 = F5_G_CHUNK_LINK;
        F5_PTR_GET(g_terrain_dl_cur, TerrainLodGfxCmd)->w1 = 0;
        F5_PTR_SET(g_terrain_dl_cur, GfxCmd, (GfxCmd *)(dl_chunk_new(&g_terrain_dl_end)));
    }
    {
        TerrainLodGfxCmd *g = (TerrainLodGfxCmd *)F5_PTR_POSTINC(g_terrain_dl_cur, GfxCmd);
        g->w0 = F5_G_TRI_BATCH;
        g->w1 = 0x4F;
    }

    if (g_has_water != 0) {
        TerrainLodGfxCmd *g;
        if (F5_PTR_GET(g_terrain_water_dl.cur, TerrainLodGfxCmd) - F5_PTR_GET(g_terrain_water_dl.base, TerrainLodGfxCmd) == TERRAIN_WATER_DL_CHUNK_CAP) {
            F5_PTR_GET(g_terrain_water_dl.cur, TerrainLodGfxCmd)->w0 = F5_G_CHUNK_LINK;
            F5_PTR_GET(g_terrain_water_dl.cur, TerrainLodGfxCmd)->w1 = 0;
            dl_chunk_chain_append(&g_terrain_water_dl);
        }
        g = (TerrainLodGfxCmd *)F5_PTR_POSTINC(g_terrain_water_dl.cur, GfxCmd);
        g->w0 = F5_G_TRI_BATCH;
        g->w1 = 0x4F;
        {
            u32 p0 = (u32)&g_terrain_water_dl ^ 3U;
            if ((p0 << 1) & 1U) {
                shy = (s32)(p0 + 1U);
                rx = (s32)(p0 + 2U);
                cx = (s32)(p0 + 3U);
                cy = (s32)(p0 + 4U);
                shx = (s32)(p0 + 5U);
                ry = (s32)(p0 + 6U);
                F5_PTR_SET(g_terrain_water_dl.base, GfxCmd, (GfxCmd *)((TerrainLodGfxCmd *)(((((shx ^ shy) ^ rx) ^ ry) ^ cx) ^ cy)));
            }
        }
    }
}

void terrain_lod_circle_init(TerrainCircleSpan *out_span, s32 lod_shift, f32 radius) {

    s32 step;
    s32 x;
    f32 half;
    f32 px;
    f32 dist0;
    f32 dy;
    f32 dx0;
    f32 dx1;

    step = 1 << lod_shift;
    x = g_terrain_cam_grid_x & -step;
    px = ((TerrainCircleVec2 *)g_terrain_cam_grid_pos)->x;
    half = (f32)step * 0.5f;
    dy = ((f32)(((*(s32 *)g_terrain_cam_row) - g_terrain_row_start.lod0) + 1) - half) - (((TerrainCircleVec2 *)g_terrain_cam_grid_pos)->y - (f32)g_terrain_cam_grid_z);
    dx0 = ((f32)x - half) - px;
    out_span->min = x;
    out_span->max = x - 1;
    dist0 = dx0 * dx0 + dy * dy;
    g_terrain_circle_rad_sq = radius * radius;
    dx1 = ((f32)x + half) - px;
    g_terrain_circle_dx[0] = dx0;
    g_terrain_circle_dx[1] = dx1;
    g_terrain_circle_dy = dy;
    g_terrain_circle_dist_sq[0] = dist0;
    g_terrain_circle_dist_sq[1] = dx1 * dx1 + dy * dy;
}

void terrain_lod_circle_step(Span *span, s32 lod_shift) {
    s32 step = 1 << lod_shift;
    s32 step_sq = step * step;
    s32 align_x = g_terrain_cam_grid_x & -step;
    f32 next;

    while (g_terrain_circle_dist_sq[0] < g_terrain_circle_rad_sq) {
        g_terrain_circle_dist_sq[0] -= (f32)(step * 2) * g_terrain_circle_dx[0] - (f32)step_sq;
        g_terrain_circle_dx[0] -= (f32)step;
        span->min -= step;
    }

    while (span->min < align_x) {
        next = g_terrain_circle_dist_sq[0] + (f32)(step * 2) * g_terrain_circle_dx[0] + (f32)step_sq;
        if (next < g_terrain_circle_rad_sq) {
            break;
        }
        g_terrain_circle_dist_sq[0] = next;
        span->min += step;
        g_terrain_circle_dx[0] += (f32)step;
    }

    while (g_terrain_circle_dist_sq[1] < g_terrain_circle_rad_sq) {
        g_terrain_circle_dist_sq[1] += (f32)(step * 2) * g_terrain_circle_dx[1] + (f32)step_sq;
        g_terrain_circle_dx[1] += (f32)step;
        span->max += step;
    }

    while (span->max >= align_x && !((next = g_terrain_circle_dist_sq[1] - ((f32)(step * 2) * g_terrain_circle_dx[1] - (f32)step_sq)) < g_terrain_circle_rad_sq)) {
        span->max -= step;
        g_terrain_circle_dist_sq[1] = next;
        g_terrain_circle_dx[1] -= (f32)step;
    }

    {
        f32 dy = (f32)(step * 2) * g_terrain_circle_dy - (f32)step_sq;
        g_terrain_circle_dy -= (f32)step;
        g_terrain_circle_dist_sq[0] -= dy;
        g_terrain_circle_dist_sq[1] -= dy;
    }
}

inline static s32 imin(s32 a, s32 b) {
    return (a < b) ? (a) : (b);
}

inline static s32 imax(s32 a, s32 b) {
    return (a > b) ? (a) : (b);
}

inline static void span_union(Span *dst, Span *a, Span *b) {
    if (a->min > a->max) {
        *dst = *b;
    } else if (b->min > b->max) {
        *dst = *a;
    } else {
        dst->min = imin(a->min, b->min);
        dst->max = imax(a->max, b->max);
    }
}

inline static void span_intersect(Span *dst, Span *src) {
    s32 smin = src->min;
    s32 dmin = dst->min;
    s32 smax;
    s32 dmax;
    dst->min = (smin < dmin) ? (dmin) : (smin);
    smax = src->max;
    dmax = dst->max;
    dst->max = (dmax < smax) ? (dmax) : (smax);
}

inline static void halve_span(Span *dst, Span s) {
    dst->min = s.min >> 1;
    dst->max = s.max >> 1;
}

void terrain_split_lod_spans(TerrainSplitCfg *cfg) {

    u32 lmax;
    s32 empty_counts[2];
    Span circle_span;
    Span lod0_x_bounds;
    Span pair_union;
    s32 side = 1;
    s32 out_idx;
    s32 row;

    empty_counts[1] = 0;
    empty_counts[0] = 0;
    lod0_x_bounds.min = 0x1000;
    lod0_x_bounds.max = 0;
    terrain_lod_circle_init((TerrainCircleSpan *)&circle_span, 1, cfg->lod0_radius + sqrtf(2.0f));
    out_idx = 3;
    for (row = g_terrain_row_start.pair[0]; row <= g_terrain_row_end.pair[0]; row += 2, out_idx++) {
        s32 smin;
        s32 smax;
        terrain_lod_circle_step(&circle_span, 1);
        if (lod0_x_bounds.min > lod0_x_bounds.max) {
            lod0_x_bounds = circle_span;
        } else if (circle_span.min <= circle_span.max) {
            lod0_x_bounds.min = imin(lod0_x_bounds.min, circle_span.min);
            lod0_x_bounds.max = imax(lod0_x_bounds.max, circle_span.max);
        }
        span_union(&pair_union, &((Span *)F5_PTR_GET(g_terrain_lod0_spans, void))[row], &((Span *)F5_PTR_GET(g_terrain_lod0_spans, void))[row + 1]);
        span_intersect(&((Span *)F5_PTR_GET(g_terrain_lod0_spans, void))[row], &circle_span);
        span_intersect(&((Span *)F5_PTR_GET(g_terrain_lod0_spans, void))[row + 1], &circle_span);
        {
            F5_PTR_CELL(void) *out = g_terrain_lod1_spans;
            s32 lmin = circle_span.min;
            smin = lmin;
            if (pair_union.min < lmin) {
                lmin = pair_union.min;
            }
            lmax = smin - 1;
            F5_PTR_GET(g_terrain_lod1_spans[0], Span)[out_idx].min = lmin;
            F5_PTR_GET(g_terrain_lod1_spans[0], Span)[out_idx].max = lmax;
            smax = circle_span.max;
            {
                s32 rmax = (smax < pair_union.max) ? (pair_union.max) : (smax);
                F5_PTR_GET(out[1], Span)[out_idx].min = smax + 1;
                F5_PTR_GET(out[1], Span)[out_idx].max = rmax;
            }
        }
        span_intersect(&F5_PTR_GET(g_terrain_lod1_spans[0], Span)[out_idx], &pair_union);
        span_intersect(&F5_PTR_GET(g_terrain_lod1_spans[1], Span)[out_idx], &pair_union);
        F5_PTR_GET(g_terrain_lod1_spans[0], Span)[out_idx].min >>= 1;
        F5_PTR_GET(g_terrain_lod1_spans[0], Span)[out_idx].max >>= 1;
        F5_PTR_GET(g_terrain_lod1_spans[1], Span)[out_idx].min >>= 1;
        F5_PTR_GET(g_terrain_lod1_spans[1], Span)[out_idx].max >>= 1;
        if ((row == ((s32 *)g_terrain_cam_row)[0]) || ((row + 1) == ((s32 *)g_terrain_cam_row)[0])) {
            ((s32 *)g_terrain_cam_row)[1] = out_idx;
            side = 0;
        } else if (((Span *)F5_PTR_GET(g_terrain_lod0_spans, void))[row + side].min > ((Span *)F5_PTR_GET(g_terrain_lod0_spans, void))[row + side].max) {
            empty_counts[side] += 2;
        }
    }

    for (row = 0; row < 3; row++) {
        s32 k = 2 - row;
        F5_PTR_GET(g_terrain_lod1_spans[0], Span)[k].min = 0x1000;
        F5_PTR_GET(g_terrain_lod1_spans[0], Span)[k].max = 0;
        (&F5_PTR_GET(g_terrain_lod1_spans[0], Span)[2 - k])[out_idx].min = 0x1000;
        (&F5_PTR_GET(g_terrain_lod1_spans[0], Span)[2 - k])[out_idx].max = 0;
        F5_PTR_GET(g_terrain_lod1_spans[1], Span)[k].min = 0x1000;
        F5_PTR_GET(g_terrain_lod1_spans[1], Span)[k].max = 0;
        (&F5_PTR_GET(g_terrain_lod1_spans[1], Span)[2 - k])[out_idx].min = 0x1000;
        (&F5_PTR_GET(g_terrain_lod1_spans[1], Span)[2 - k])[out_idx].max = 0;
    }

    g_terrain_row_start.pair[1] = (((u32)(g_terrain_cam_grid_z - (g_terrain_row_start.pair[0] - ((s32 *)g_terrain_cam_row)[0]))) >> 1) & 1;
    g_terrain_row_end.pair[1] = out_idx + ((((u32)(g_terrain_cam_grid_z - (g_terrain_row_end.pair[0] - ((s32 *)g_terrain_cam_row)[0]))) >> 1) & 1);
    {
        s32 d1 = (empty_counts[1] - 2) & (~2);
        s32 add = 0;
        if (d1 > 0) {
            add = d1;
        }
        g_terrain_row_start.pair[0] += add;
    }
    {
        s32 d0 = (empty_counts[0] - 2) & (~2);
        s32 sub = 0;
        if (d0 > 0) {
            sub = d0;
        }
        g_terrain_row_end.pair[0] -= sub;
    }
    halve_span(&g_terrain_x_bounds[1], g_terrain_x_bounds[0]);
    g_terrain_x_bounds[0] = lod0_x_bounds;
}

void terrain_hull_edge_init(
    s32 side, s32 *hull_meta, Vec2f *hull_pts, f32 *t_next_x,
    f32 *t_next_y, f32 *t_step_x, f32 *t_step_y, s32 *cur_x,
    s32 *prev_x, s32 *cur_y_ptr, s32 *step_dir, s32 *vert_idx
) {
    f32 p0[16];
    f32 dp[16];
    s32 prev;
    s32 next;
    s32 dir;

    if (vert_idx[side] == -1) {
        f32 fx;
        f32 fy;
        s32 neg1;
        s32 neg2;
        vert_idx[side] = hull_meta[1 - side];
        fx = hull_pts[vert_idx[side]].x;
        neg1 = 0;
        if (!(fx >= 0.0f)) {
            neg1 = 1;
        }
        neg1 = (s32)fx - neg1;
        prev_x[side] = neg1;
        cur_x[side] = neg1;
        fy = hull_pts[vert_idx[side]].y;
        neg2 = 0;
        if (!(fy >= 0.0f)) {
            neg2 = 1;
        }
        neg2 = (s32)fy - neg2;
        *cur_y_ptr = neg2;
    }

    prev = vert_idx[side];
    if (side != 0) {
        next = ++vert_idx[side];
    } else {
        next = --vert_idx[0];
    }

    if (prev == hull_meta[2]) {
        t_next_x[side] = t_next_y[side] = t_step_y[side] = 0.0f;
        return;
    }

    p0[0] = hull_pts[prev].x;
    p0[1] = hull_pts[prev].y;
    dp[0] = hull_pts[next].x - p0[0];
    dp[1] = hull_pts[next].y - p0[1];
    dir = 1;
    if (!(dp[0] > 0.0f)) {
        dir = 0;
    }

    if (dir != step_dir[side]) {
        prev_x[side] = cur_x[side];
        step_dir[side] = dir;
    }

    if (dp[0] == 0.0f) {
        t_step_x[side] = 0.0f;
        t_next_x[side] = 1.0f;
    } else {
        f32 inv = 1.0f / dp[0];
        t_step_x[side] = inv;
        t_next_x[side] = ((f32)(cur_x[side] + dir) - p0[0]) * inv;
    }

    if (dp[1] == 0.0f) {
        t_step_y[side] = 0.0f;
        t_next_y[side] = 1.0f;
    } else {
        f32 inv = 1.0f / dp[1];
        f32 t = ((f32)(*cur_y_ptr) - p0[1]) * inv;
        f32 clamped;
        t_step_y[side] = inv;
        clamped = (t < 1.0f) ? t : 1.0f;
        t_next_y[side] = clamped;
    }

    t_step_x[side] = fabsf(t_step_x[side]);
    t_step_y[side] = fabsf(t_step_y[side]);
}

static __inline__ s32 max_s32_u15(s32 a, s32 b) {
    if (a < b) {
        a = b;
    }
    return a;
}

static __inline__ s32 min_s32_u15(s32 a, s32 b) {
    if (b < a) {
        a = b;
    }
    return a;
}

static __inline__ s32 min_tern(s32 a, s32 b) {
    return (a < b) ? a : b;
}

static __inline__ s32 max_tern(s32 a, s32 b) {
    return (a > b) ? a : b;
}

static __inline__ f32 min_f32(f32 a, f32 b) {
    return (a < b) ? a : b;
}

void terrain_rasterize_frustum_spans(RenderCfg *cfg, s32 *hull_meta, Vec2f *hull_pts) {

    f32 t_next_x[16];
    f32 t_next_y[16];
    f32 t_step_x[16];
    f32 t_step_y[16];
    s32 cur_x[16];
    s32 prev_x[16];
    s32 step_dir[16];
    s32 vert_idx[16];
    TerrainRastSpan detail_circle[16];
    s32 cur_y;
    s32 count;
    s32 row;
    s32 i;
    s32 d0;
    s32 d1;
    s32 y0;
    s32 y1;
    f32 fy0;
    f32 fy1;
    s32 top;
    s32 bot;
    s32 clamped_y0;
    s32 clamped_y1;
    s32 da;
    s32 db;

    vert_idx[1] = -1;
    vert_idx[0] = -1;
    t_next_y[1] = 1.0f;
    t_next_x[1] = 1.0f;
    t_next_y[0] = 1.0f;
    t_next_x[0] = 1.0f;

    fy0 = hull_pts[hull_meta[1]].y;
    d0 = 0;
    if (!(fy0 >= 0.0f)) {
        d0 = 1;
    }
    y0 = (s32)fy0 - d0;

    fy1 = hull_pts[hull_meta[2]].y;
    d1 = 0;
    if (!(fy1 >= 0.0f)) {
        d1 = 1;
    }

    g_terrain_row_start.lod0 = 3;
    y1 = (s32)fy1 - d1;
#ifdef PC_PORT
    /* PC_PORT: Clamp Z grid rows to ±118 cells around the camera so 8-bit strip Z offsets
     * never wrap in ultrawide and count stays strictly inside the 512-entry span arrays. */
    if (y0 > g_terrain_cam_grid_z + 118) {
        y0 = g_terrain_cam_grid_z + 118;
    }
    if (y1 < g_terrain_cam_grid_z - 118) {
        y1 = g_terrain_cam_grid_z - 118;
    }
#endif
    (*(s32 *)g_terrain_cam_row) = (y0 - g_terrain_cam_grid_z) + 3;
    count = (y0 - y1) + 1;
#ifdef PC_PORT
    if (count > 504) {
        count = 504;
    }
#endif
    terrain_lod_circle_init((TerrainCircleSpan *)detail_circle, 0, cfg->lod_near + sqrtf(2.0f) * 0.5f);

    for (row = 3; row < count + 3; row++) {
        s32 lo;
        s32 hi;
        prev_x[0] = cur_x[0];
        prev_x[1] = cur_x[1];
        for (i = 0; i < 2; i++) {
            while (t_next_x[i] < t_next_y[i]) {
                t_next_x[i] += t_step_x[i];
                cur_x[i] += step_dir[i] * 2 - 1;
            }
            if (t_next_x[i] >= 1.0f && t_next_y[i] >= 1.0f) {
                terrain_hull_edge_init(i--, hull_meta, hull_pts, t_next_x, t_next_y, t_step_x, t_step_y, cur_x, prev_x, &cur_y, step_dir, vert_idx);
            }
        }
        lo = min_s32_u15(cur_x[0], prev_x[0]);
        hi = max_s32_u15(cur_x[1], prev_x[1]);
        ((TerrainRastSpan *)F5_PTR_GET(g_terrain_lod0_spans, void))[row].lo = lo;
        ((TerrainRastSpan *)F5_PTR_GET(g_terrain_lod0_spans, void))[row].hi = hi;
        terrain_lod_circle_step((Span *)detail_circle, 0);
        ((TerrainRastSpan *)F5_PTR_GET(g_terrain_detail_spans, void))[row] = detail_circle[0];

        ((TerrainRastSpan *)F5_PTR_GET(g_terrain_lod0_spans, void))[row].lo = max_s32_u15(g_terrain_x_bounds[0].min, ((TerrainRastSpan *)F5_PTR_GET(g_terrain_lod0_spans, void))[row].lo);
        ((TerrainRastSpan *)F5_PTR_GET(g_terrain_lod0_spans, void))[row].hi = min_s32_u15(g_terrain_x_bounds[0].max, ((TerrainRastSpan *)F5_PTR_GET(g_terrain_lod0_spans, void))[row].hi);
        ((TerrainRastSpan *)F5_PTR_GET(g_terrain_detail_spans, void))[row].lo = max_s32_u15(((TerrainRastSpan *)F5_PTR_GET(g_terrain_lod0_spans, void))[row].lo, ((TerrainRastSpan *)F5_PTR_GET(g_terrain_detail_spans, void))[row].lo);
        ((TerrainRastSpan *)F5_PTR_GET(g_terrain_detail_spans, void))[row].hi = min_s32_u15(((TerrainRastSpan *)F5_PTR_GET(g_terrain_lod0_spans, void))[row].hi, ((TerrainRastSpan *)F5_PTR_GET(g_terrain_detail_spans, void))[row].hi);

        t_next_y[0] = min_f32(t_next_y[0] + t_step_y[0], 1.0f);
        t_next_y[1] = min_f32(t_next_y[1] + t_step_y[1], 1.0f);
        cur_y--;
    }

    da = row + 1;
    db = da ^ y0;
    da ^= db;

    {
        s32 y0_plus1 = y0 + 1;
        top = max_s32_u15(3, (y0_plus1 - F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainRastDimHdr)->height) + 3);
#ifdef PC_PORT
        /* PC_PORT: Match the expanded 512-entry LOD0/detail span arrays in terrain_init()
         * (N64 4:3 allocates 0x64 = 100 entries because 4:3 frustums never exceed 94 rows). */
        top = min_tern(top, 0x1FC);
#else
        top = min_tern(top, 0x64);
#endif
    }

    bot = max_tern(min_s32_u15(row - 1, y0 + 3), 0);

    for (row = 1; row <= 3; row++) {
        ((TerrainRastSpan *)F5_PTR_GET(g_terrain_lod0_spans, void))[top - row].lo = 0x1000;
        ((TerrainRastSpan *)F5_PTR_GET(g_terrain_lod0_spans, void))[top - row].hi = 0;
        ((TerrainRastSpan *)F5_PTR_GET(g_terrain_lod0_spans, void))[bot + row].lo = 0x1000;
        ((TerrainRastSpan *)F5_PTR_GET(g_terrain_lod0_spans, void))[bot + row].hi = 0;
        ((TerrainRastSpan *)F5_PTR_GET(g_terrain_detail_spans, void))[top - row].lo = 0x1000;
        ((TerrainRastSpan *)F5_PTR_GET(g_terrain_detail_spans, void))[top - row].hi = 0;
        ((TerrainRastSpan *)F5_PTR_GET(g_terrain_detail_spans, void))[bot + row].lo = 0x1000;
        ((TerrainRastSpan *)F5_PTR_GET(g_terrain_detail_spans, void))[bot + row].hi = 0;
    }

    clamped_y0 = min_s32_u15(F5_PTR_GET(((TerrainState *)g_terrain_state)->hdr, TerrainRastDimHdr)->height - 1, y0);
    clamped_y1 = max_tern(y1, 0);
    if (clamped_y0 & 1) {
        g_terrain_row_start.lod0 = top - 2;
    } else {
        g_terrain_row_start.lod0 = top - 3;
    }

    if (clamped_y1 & 1) {
        g_terrain_row_end.lod0 = bot + 2;
    } else {
        g_terrain_row_end.lod0 = bot + 1;
    }

    terrain_split_lod_spans((TerrainSplitCfg *)cfg);
}

void terrain_render_frame(TerrainFrameInit *frame) {

    s32 hull_indices[0x10];
    s32 hull_info[0x10];
    s32 clipped_frustum[0x10];
    s32 hull_grid_pts[0x10];
    TerrainDrawNodeLink *node = &g_water_draw_node;
    void *prev_node;

    g_terrain_water_anim_timer += frame->water_anim * 10.0f;
#ifdef PC_PORT
    /* PC_PORT: Wrap g_terrain_water_anim_timer cleanly into [0, 12) with a loop and guard
     * against non-finite/negative/huge values. N64's single-if subtraction assumes dt < 1.2s,
     * which holds under fixed console cadence; on PC, a stall or timing jump can leave
     * g_terrain_water_anim_timer >= 16.0f after one subtraction, causing g_terrain_water_anim_frame
     * to read OOB past g_water_texmat_id[0..15] into k_weather_color_table (0xFFFF). */
    if (!(g_terrain_water_anim_timer >= 0.0f && g_terrain_water_anim_timer < 12000.0f)) {
        g_terrain_water_anim_timer = 0.0f;
    }
    while (g_terrain_water_anim_timer >= 12.0f) {
        g_terrain_water_anim_timer -= 12.0f;
    }
    g_terrain_water_anim_frame = (u8)(u32)g_terrain_water_anim_timer;
    if (g_terrain_water_anim_frame >= 12) {
        g_terrain_water_anim_frame = 0;
    }
#else
    if (g_terrain_water_anim_timer >= 12.0f) {
        g_terrain_water_anim_timer -= 12.0f;
    }
    g_terrain_water_anim_frame = (u8)(u32)g_terrain_water_anim_timer;
#endif
    if (g_render_opt_flags & TERRAIN_RENDER_OPT_MORPH) {
        g_terrain_morph_pulse = sinf(g_terrain_water_anim_timer * 0.5f) * 0.5f + 0.5f;
    }
    terrain_clip_frustum_y(F5_PTR_GET(frame->frustum, void), (TerrainClippedFrustum *)clipped_frustum);
    terrain_frustum_convex_hull((Vec3 *)clipped_frustum, hull_indices, (HullInfo *)hull_info);
    terrain_frame_setup((DrawCtx *)node, (Vec3 *)clipped_frustum, hull_indices, (HullInfo *)hull_info, (Vec2 *)hull_grid_pts);
    terrain_rasterize_frustum_spans((RenderCfg *)node, hull_info, (Vec2f *)hull_grid_pts);
    terrain_emit_all_lods((RenderCfg *)node, frame->water_anim);
    if (g_has_water != 0) {
        TerrainFrameGfx *g;
        F5_PTR_GET(g_terrain_dl_cur, TerrainFrameGfx)->w0 = G_ENDDL;
        F5_PTR_GET(g_terrain_dl_cur, TerrainFrameGfx)->w1 = 0;
        {
            u32 *water_dl = (u32 *)&g_terrain_water_dl;
            g = F5_PTR(TerrainFrameGfx, water_dl[2]);
            g->w0 = G_ENDDL;
            g->w1 = 0;
            dl_chunk_chain_splice(water_dl);
        }
    } else {
        F5_PTR_GET(g_terrain_dl_cur, TerrainFrameGfx)->w0 = G_ENDDL;
        F5_PTR_GET(g_terrain_dl_cur, TerrainFrameGfx)->w1 = 0;
    }
    tpool_io_unlock();
    prev_node = F5_PTR_GET(frame->draw_node, TerrainDrawNodeLink);
    F5_PTR_SET(frame->draw_node, TerrainDrawNodeLink, node);
    F5_PTR_SET(frame->draw_node_b, TerrainDrawNodeLink, node);
    F5_PTR_SET(node->next, void, prev_node);
    terrain_tex_stream_update();
}

void terrain_init(void) {

    u8 *span_slab;
    Vec3f *origin;

    g_world_shift_enabled = 0;
    g_level_started = 0;
    ((Vec3f *)g_world_shift_alt_offset)->x = ((Vec3f *)g_world_shift_alt_offset)->y = ((Vec3f *)g_world_shift_alt_offset)->z = 0.0f;
    ((Vec3f *)g_world_shift_start_offset)->x = ((Vec3f *)g_world_shift_start_offset)->y = ((Vec3f *)g_world_shift_start_offset)->z = 0.0f;
    ((Vec3f *)g_world_shift_offset)->x = ((Vec3f *)g_world_shift_offset)->y = ((Vec3f *)g_world_shift_offset)->z = 0.0f;
    g_world_shift_end_time = 0.0f;
    g_world_shift_start_time = 0.0f;
    g_terrain_water_anim_timer = 0.0f;
    mem_zero_dcache(((TerrainInitState *)g_terrain_state), 0x160);
    g_terrain_rsp_flags = (g_is_low_res_mode != 0) ? 0xB0040000U : 0x80040000U;
    g_terrain_water_rsp_flags = (g_is_low_res_mode != 0) ? 0xB0020000U : 0x80020000U;
    ((TerrainInitState *)g_terrain_state)->rsp_flags = g_terrain_rsp_flags;
    node_pending_pair_clear(&((TerrainInitState *)g_terrain_state)->node_hdr);
    if (g_has_heightmap_terrain != 0) {
#ifdef PC_PORT
        /* PC_PORT: N64 4:3 allocates 0x4E0 B = 100 LOD0 + 100 detail + 56 LOD1[0] + 56 LOD1[1]
         * 4-byte spans because a 4:3 frustum never projects onto > 94 heightmap Z rows.
         * Widescreen/ultrawide frustums on PC widen the projected hull beyond 100 rows (e.g.
         * level/l02), overflowing g_terrain_lod1_spans[1] by 0x00001000 into the adjacent heap
         * block header. Expand to 512 LOD0 + 512 detail + 272 LOD1[0] + 272 LOD1[1] (0x1880 B). */
        span_slab = F5_PTR_SET(g_terrain_lod0_spans, void, (void *)((u8 *)heap_alloc(0x1880, 0)));
        F5_PTR_SET(g_terrain_detail_spans, void, (void *)(span_slab + 0x800));
        F5_PTR_SET(g_terrain_lod1_spans[0], void, span_slab + 0x1000);
        F5_PTR_SET(g_terrain_lod1_spans[1], void, span_slab + 0x1440);
#else
        span_slab = F5_PTR_SET(g_terrain_lod0_spans, void, (void *)((u8 *)heap_alloc(0x4E0, 0)));
        F5_PTR_SET(g_terrain_detail_spans, void, (void *)(span_slab + 0x190));
        F5_PTR_SET(g_terrain_lod1_spans[0], void, span_slab + 0x320);
        F5_PTR_SET(g_terrain_lod1_spans[1], void, span_slab + 0x400);
#endif
        terrain_build_tri_lut();
        heightmap_load_level();
        water_init();
        terrain_dynlight_init();
    } else {
        heightmap_init_default();
    }
    origin = &F5_PTR_GET(((TerrainInitState *)g_terrain_state)->hdr, TerrainInitHdr)->origin;
    ((Vec3f *)g_terrain_base_origin)->x = origin->x;
    ((Vec3f *)g_terrain_base_origin)->y = origin->y;
    ((Vec3f *)g_terrain_base_origin)->z = origin->z;
}

void terrain_shutdown(void) {

    terrain_lighting_noop();
    water_shutdown();
    heightmap_shutdown_noop();
    heap_free(((void *)F5_PTR_GET(g_terrain_tri_lut, void)));
    heap_free(((void *)F5_PTR_GET(g_terrain_lod0_spans, void)));
}
