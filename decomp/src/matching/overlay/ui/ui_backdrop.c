/* Merged Pure-C TU: overlay/ui/ui_backdrop (5 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_gfx_flags.h"
#include "f5_shared_types.h"

enum {
    JPEG_OPT_SKIP_DIV_CHECK = 0x10,
    JPEG_OPT_CROP_TILES     = 0x20
};

typedef struct {
    u32 fmt;
    u32 pal_fmt;
    u16 w;
    u16 h;
} BdJpegTexInfo;
typedef struct {
    u32 header;
    u16 cols;
    u16 rows;
    F5_PTR_CELL(u16) tiles;
    u8 pad_0C[0x14];
    f32 sx;
    f32 sy;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} BdJpegGrid;
typedef struct {
    u16 tile_w;
    u16 tile_h;
    u16 bpp_half;
    u16 pad_06;
    u32 num_tiles;
    F5_PTR_CELL(BdJpegGrid) grid;
    F5_PTR_CELL(BdJpegTexInfo) info;
    F5_PTR_CELL(u16) tile_ids;
    u8 idx;
    u8 pad_19[0x17];
    u16 crop_w;
    u16 crop_h;
} BdJpegDesc;
typedef struct {
    u8 pad_00[0x2C];
    u16 w;
    u16 h;
} BdJpegTex;
typedef struct {
    u8 pad_00[0x08];
    char name[0x10];
    F5_PTR_CELL(void) buf;
    u8 pad_1C[0x20];
    F5_PTR_CELL(char) name_ptr;
    u16 tile_w;
    u16 tile_h;
    u8 tiled;
    u8 pad_45[3];
    u32 fmt;
    u32 pal_size;
    F5_PTR_CELL(BdJpegTex) tex;
} BdJpegSlot;
typedef struct {
    u8 tile_w;
    u8 tile_h;
    u8 flags;
    u8 fmt;
    u8 crop_w;
    u8 crop_h;
    u8 quality;
    u8 pad_07[0x39];
} BdJpegOpts;
typedef struct {
    u32 fmt;
    u32 pal_fmt;
    u16 w;
    u16 h;
    u32 reserved;
    u8 data[1];
} BdTiledTexInfo;
typedef struct {
    u32 header;
    u16 cols;
    u16 rows;
    F5_PTR_CELL(u16) tiles;
    u8 pad_0C[0x14];
    f32 sx;
    f32 sy;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} BdTiledGrid;
typedef struct {
    u16 tile_w;
    u16 tile_h;
    u16 bpp_half;
    u16 pad_06;
    s32 num_tiles;
    F5_PTR_CELL(BdTiledGrid) grid;
    F5_PTR_CELL(BdTiledTexInfo) info;
    F5_PTR_CELL(u16) tile_ids;
    u8 idx;
    u8 pad_19[0x1B];
} BdTiledDesc;
typedef struct {
    F5_PTR_CELL(u8) buf;         /* 0x00 (sp90) */
    u8 pad_04[0x1C];
    F5_PTR_CELL(void) pal_ptr;     /* 0x20 (spB0) */
    F5_PTR_CELL(char) name_ptr;    /* 0x24 (spB4) */
    u16 tile_w;        /* 0x28 (spB8) */
    u16 tile_h;        /* 0x2A (spBA) */
    u8 tiled;         /* 0x2C (spBC) */
    u8 pad_2D[3];
    u32 fmt;           /* 0x30 (spC0) */
    u32 pal_size;        /* 0x34 (spC4) */
} BdTiledSlot;
typedef struct {
    u32 header;        /* 0x00 (spD0) */
    char name[0x10];   /* 0x04 (spD4) */
} BdTiledNameRec;
typedef struct {
    u32 w0;
    u16 h4;
} BdNameTemplate;
typedef struct BfLayerRec {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
               F5_PTR_CELL(void) tile_table;
    /* 0x0C */ u8 pad_0c[0x4];
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 pos_x;
    /* 0x18 */ f32 pos_y;
    /* 0x1C */ u8 pad_1c[0x4];
    /* 0x20 */ f32 scale_x;
    /* 0x24 */ f32 scale_y;
    /* 0x28 */ u8 r;
    /* 0x29 */ u8 g;
    /* 0x2A */ u8 b;
    /* 0x2B */ u8 a;
    /* 0x2C */ u8 pad_2c[0x10];
} BfLayerRec;
typedef struct BfTextPageObj {
    /* 0x00 */ u16 tile_w;
    /* 0x02 */ u16 tile_h;
    /* 0x04 */ u8 pad_04[0x6];
    /* 0x0A */ u16 tile_count;
               F5_PTR_CELL(BfLayerRec) layer;
               F5_PTR_CELL(TextPageDim) dim;
               F5_PTR_CELL(u16) tile_table;
    /* 0x18 */ u8 page_id;
    /* 0x19 */ u8 bpp;
    /* 0x1A */ u8 pad_1a[0x16];
    /* 0x30 */ s16 dim_w;
    /* 0x32 */ s16 dim_h;
} BfTextPageObj;
typedef struct BfTextPageTileRec {
    /* 0x00 */ s32 idx;
    /* 0x04 */ u8 header_bytes[6];
    /* 0x0A */ char name[0xE];
    /* 0x18 */ F5_PTR_CELL(void) tile_buf;
    /* 0x1C */ u8 pad_1c[0x34];
    /* 0x50 */ F5_PTR_CELL(void) jpeg_ctx;
} BfTextPageTileRec;
typedef struct BfLayerAnimArg {
               F5_PTR_CELL(BfLayerRec) first;
               F5_PTR_CELL(BfLayerRec) second;
               F5_PTR_CELL(BfLayerRec) base;
    /* 0x0C */ f32 shadow_size;
    /* 0x10 */ u16 width;
    /* 0x12 */ u16 height;
} BfLayerAnimArg;
typedef struct BfTextPageObjShadow {
    /* 0x00 */ u16 tile_w;
    /* 0x02 */ u16 tile_h;
    /* 0x04 */ u8 pad_04[0x6];
    /* 0x0A */ u16 tile_count;
               F5_PTR_CELL(BfLayerRec) layer;
               F5_PTR_CELL(TextPageDim) dim;
               F5_PTR_CELL(u16) tile_table;
    /* 0x18 */ u8 page_id;
    /* 0x19 */ u8 bpp;
    /* 0x1A */ u8 pad_1a[0x2];
    /* 0x1C */ BfLayerAnimArg anim;
    /* 0x30 */ s16 dim_w;
    /* 0x32 */ s16 dim_h;
} BfTextPageObjShadow;

extern const char k_str_backdrop_s[];
extern const BdNameTemplate k_str_p;
extern u8 g_backdrop_seq_id;
extern const char k_str_d3[];

extern void mem_zero_dcache(void *, s32);
extern char *strcpy(char *, const char *);
extern BdJpegTex *jpeg_open(char *, BdJpegOpts *, s32 *);
extern void c_memcpy(void *, void *, s32);
extern void *memcpy(void *, const void *, u32);
extern BdTiledTexInfo *res_load_by_name(char *, s32);
extern s32 name_table_entry_walk(char *, char *);
extern u16 tex_desc_relay(void *, void *);
extern f32 math_ease_in_out_quad(f32);
extern void jpeg_decode_tile(void *jpeg_ctx, void *tile_buf, s32 mode);
extern s32 jpeg_destroy_context(void *jpeg_ctx);
extern void ui_layer_list_insert_sorted(s32, BfLayerRec *, u8);
extern F5_RET_ABI(u8, s32) ui_layer_list_is_visible(s32, BfLayerRec *);
extern void ui_layer_list_set_visible(s32, BfLayerRec *, s32);
void backdrop_jpeg_decode_tiles(BfTextPageObj *owner, BfTextPageTileRec *tile_rec, u16 count);
void backdrop_jpeg_close(BfTextPageTileRec *tile_rec);
BfTextPageObjShadow *backdrop_page_alloc(s32 tex_fmt, s16 tile_w, s16 tile_h);
void ui_layer_shadow_create(s32 layer_list, BfLayerAnimArg *shadow, void *base_layer, u16 width, u16 height, f32 shadow_size, u8 priority);
void ui_layer_shadow_update(s32 lookup_list, s32 target_list, BfLayerAnimArg *shadow, f32 offset);

extern void *heap_alloc(u32, u16);
extern int sprintf(void *, void *, ...);
extern void heap_free(void *);
extern F5_PTR_CELL(void) g_backdrop_tile_heights;
extern u16 g_grad_tex_h;
extern u16 g_grad_tex_v;

void backdrop_jpeg_open_tiles(BdJpegDesc *desc, BdJpegSlot *slot, char *name) {

    char path[0x40];
    BdJpegOpts opts;
    s32 err_out;

    opts.tile_w = desc->tile_w;
    opts.tile_h = desc->tile_h;
    opts.crop_w = desc->crop_w;
    opts.crop_h = desc->crop_h;
    opts.fmt = F5_PTR_GET(desc->info, BdJpegTexInfo)->fmt;
    opts.quality = 0;
    opts.flags = JPEG_OPT_SKIP_DIV_CHECK;
    mem_zero_dcache(slot, 0x58);

    if (desc->crop_w != 0 && desc->crop_h != 0) {
        opts.flags |= JPEG_OPT_CROP_TILES;
    }

    sprintf(path, "backdrop/%s", name);
    F5_PTR_SET(slot->tex, BdJpegTex, jpeg_open(path, &opts, &err_out));

    if (F5_PTR_GET(desc->info, BdJpegTexInfo)->w == 0) {
        u32 i;
        F5_PTR_GET(desc->info, BdJpegTexInfo)->w = (opts.flags & JPEG_OPT_CROP_TILES) ? desc->crop_w : F5_PTR_GET(slot->tex, BdJpegTex)->w;
        F5_PTR_GET(desc->info, BdJpegTexInfo)->h = (opts.flags & JPEG_OPT_CROP_TILES) ? desc->crop_h : F5_PTR_GET(slot->tex, BdJpegTex)->h;

        switch (F5_PTR_GET(desc->info, BdJpegTexInfo)->fmt) {
            case F5_TEX_FMT_RGBA16:
                desc->bpp_half = 4;
                break;
            case F5_TEX_FMT_RGBA32:
                desc->bpp_half = 8;
                break;
            case F5_TEX_FMT_I4:
                desc->bpp_half = 1;
                break;
            case F5_TEX_FMT_I8:
                desc->bpp_half = 2;
                break;
        }

        desc->num_tiles = (((F5_PTR_GET(desc->info, BdJpegTexInfo)->w + desc->tile_w) - 1) / desc->tile_w) *
                          (((F5_PTR_GET(desc->info, BdJpegTexInfo)->h + desc->tile_h) - 1) / desc->tile_h);
        F5_PTR_SET(desc->tile_ids, u16, heap_alloc(desc->num_tiles * 2, 0));
        for (i = 0; i < desc->num_tiles; i++) {
            F5_PTR_GET(desc->tile_ids, u16)[i] = INVALID_IDX_U16;
        }

        if (F5_PTR_GET(desc->grid, BdJpegGrid) == NULL) {
            F5_PTR_SET(desc->grid, BdJpegGrid, heap_alloc(0x3C, 0));
            mem_zero_dcache(F5_PTR_GET(desc->grid, BdJpegGrid), 0x3C);
        }

        {
            BdJpegGrid *grid = F5_PTR_GET(desc->grid, BdJpegGrid);
            BdJpegTexInfo *info = F5_PTR_GET(desc->info, BdJpegTexInfo);
            F5_PTR_SET(grid->tiles, u16, F5_PTR_GET(desc->tile_ids, u16));
            grid->cols = (u32)info->w / (u32)desc->tile_w;
            grid->rows = (u32)info->h / (u32)desc->tile_h;
            grid->r = 0xFF;
            grid->g = 0xFF;
            grid->b = 0xFF;
            grid->a = 0xFF;
            grid->sy = 1.0f;
            grid->sx = 1.0f;
        }
    }

    strcpy(slot->name, "P____");
    slot->name[1] = desc->idx + 'A';
    slot->tile_w = desc->tile_w;
    slot->tile_h = desc->tile_h;
    slot->tiled = 1;
    F5_PTR_SET(slot->name_ptr, char, slot->name);
    slot->fmt = F5_PTR_GET(desc->info, BdJpegTexInfo)->fmt;
    F5_PTR_SET(slot->buf, void, heap_alloc((desc->tile_w * desc->tile_h * desc->bpp_half) >> 1, 0));
}

BdTiledDesc *backdrop_load_tiled(char *name, s32 tile_w, s32 tile_h, u8 enable_flag) {

    char name_tmpl[0x40];
    char path[0x40];
    BdTiledSlot slot;
    BdTiledNameRec name_rec;
    BdTiledDesc *desc;
    BdTiledGrid *grid;
    s32 pal_entries;
    s32 i;
    u32 y;
    u8 *pixels;
    u32 fmt_bits;
    u32 fmt;

    desc = heap_alloc(0x34, 0);
    mem_zero_dcache(desc, 0x34);
    sprintf(path, k_str_backdrop_s, name);
    F5_PTR_SET(desc->info, BdTiledTexInfo, res_load_by_name(path, 0));
    desc->tile_w = tile_w;
    desc->tile_h = tile_h;
    desc->idx = g_backdrop_seq_id++;

    pal_entries = 0x100;
    desc->bpp_half = 2;
    fmt_bits = F5_PTR_GET(desc->info, BdTiledTexInfo)->fmt & F5_TEX_FMT_MASK;
    if (fmt_bits == F5_TEX_FMT_CI4 || fmt_bits == F5_TEX_FMT_I4) {
        desc->bpp_half = 1;
        pal_entries = 0x10;
    }
    if ((F5_PTR_GET(desc->info, BdTiledTexInfo)->fmt & F5_TEX_FMT_MASK) == F5_TEX_FMT_RGBA16) {
        desc->bpp_half = 4;
    }
    if ((F5_PTR_GET(desc->info, BdTiledTexInfo)->fmt & F5_TEX_FMT_MASK) == F5_TEX_FMT_RGBA32) {
        desc->bpp_half = 8;
    }

    desc->num_tiles = (((F5_PTR_GET(desc->info, BdTiledTexInfo)->w + desc->tile_w) - 1) / desc->tile_w);
    desc->num_tiles *= (((F5_PTR_GET(desc->info, BdTiledTexInfo)->h + desc->tile_h) - 1) / desc->tile_h);

    F5_PTR_SET(desc->tile_ids, u16, heap_alloc(desc->num_tiles * 2, 0));
    for (i = 0; i < desc->num_tiles; i++) {
        F5_PTR_GET(desc->tile_ids, u16)[i] = INVALID_IDX_U16;
    }

    grid = heap_alloc(0x3C, 0);
    F5_PTR_SET(desc->grid, BdTiledGrid, grid);
    mem_zero_dcache(grid, 0x3C);
    F5_PTR_SET(F5_PTR_GET(desc->grid, BdTiledGrid)->tiles, u16, F5_PTR_GET(desc->tile_ids, u16));

    memcpy(name_tmpl, &k_str_p, 6);
    name_tmpl[1] = desc->idx + 'A';
    mem_zero_dcache(&name_rec, 0x14);
    mem_zero_dcache(&slot, 0x38);
    name_table_entry_walk(name_rec.name, name_tmpl);

    slot.tile_w = desc->tile_w;
    slot.tile_h = desc->tile_h;
    slot.tiled = 1;
    F5_PTR_SET(slot.name_ptr, char, name_rec.name);
    fmt = F5_PTR_GET(desc->info, BdTiledTexInfo)->fmt;
    if (enable_flag != 0) {
        fmt |= F5_TEX_FLAG_DECAL;
    }
    slot.fmt = fmt;
    F5_PTR_SET(slot.pal_ptr, void, F5_PTR_GET(desc->info, BdTiledTexInfo)->data);
    F5_PTR_SET(slot.buf, u8, heap_alloc((desc->tile_w * desc->tile_h * desc->bpp_half) >> 1, 0));

    {
        u8 *pixel_start = F5_PTR_GET(desc->info, BdTiledTexInfo)->data + (((s32)F5_PTR_GET(desc->info, BdTiledTexInfo)->fmt < 0) ? (pal_entries * 4) : (pal_entries * 3));
        fmt_bits = F5_PTR_GET(desc->info, BdTiledTexInfo)->fmt & F5_TEX_FMT_MASK;
        pixels = pixel_start;
        if (fmt_bits == F5_TEX_FMT_I4 || fmt_bits == F5_TEX_FMT_I8 || fmt_bits == F5_TEX_FMT_RGBA16 || fmt_bits == F5_TEX_FMT_RGBA32) {
            pixels = F5_PTR_GET(desc->info, BdTiledTexInfo)->data;
        }
    }

    for (i = 0; i < desc->num_tiles; i++) {
        u32 tile_off;

        sprintf(&name_rec.name[2], "%03ld", i);
        sprintf(&F5_PTR_GET(slot.name_ptr, char)[2], "%03ld", i);
        tile_off = (i % (u16)(F5_PTR_GET(desc->info, BdTiledTexInfo)->w / desc->tile_w)) * desc->tile_w;
        tile_off += (i / (u16)(F5_PTR_GET(desc->info, BdTiledTexInfo)->w / desc->tile_w)) * desc->tile_h * F5_PTR_GET(desc->info, BdTiledTexInfo)->w;
        tile_off *= desc->bpp_half;
        tile_off >>= 1;
        for (y = 0; y < desc->tile_h; y++) {
            c_memcpy(
                &F5_PTR_GET(slot.buf, u8)[(y * desc->tile_w * desc->bpp_half) >> 1],
                pixels + (tile_off + ((y * F5_PTR_GET(desc->info, BdTiledTexInfo)->w * desc->bpp_half) >> 1)),
                (desc->tile_w * desc->bpp_half) / 2
            );
        }
        if (((u16 *)F5_PTR_GET(g_backdrop_tile_heights, void)) != NULL) {
            slot.tile_h = ((u16 *)F5_PTR_GET(g_backdrop_tile_heights, void))[i];
        }
        F5_PTR_GET(desc->tile_ids, u16)[i] = tex_desc_relay(&name_rec, &slot);
    }

    heap_free(F5_PTR_GET(slot.buf, u8));
    grid->cols = F5_PTR_GET(desc->info, BdTiledTexInfo)->w / desc->tile_w;
    grid->rows = F5_PTR_GET(desc->info, BdTiledTexInfo)->h / desc->tile_h;
    grid->r = 0xFF;
    grid->g = 0xFF;
    grid->b = 0xFF;
    grid->a = 0xFF;
    grid->sy = 1.0f;
    grid->sx = 1.0f;
    heap_free(F5_PTR_GET(desc->info, BdTiledTexInfo));
    F5_PTR_SET(g_backdrop_tile_heights, void, (void *)(NULL));
    return desc;
}

void backdrop_gradient_tex_init(f32 max_alpha) {

    u8 buf0[64][8];
    u8 buf1[64][8];
    u8 buf2[8][64];
#ifdef F5_HOST_LP64
    /* F5_HOST_LP64: retail N64 uses 32-bit pointers and big-endian {0, 1} raw bytes; 64-bit little-endian PC uses 4-byte F5_PTR_CELL slots and host-endian u16 id = 1. */
    struct {
        u16 id;
        u8 pad[2];
        char name[0x10];
    } desc0_raw = { 1, { 0, 0 }, "GRAD1" };
    struct {
        u16 id;
        u8 pad[2];
        char name[0x10];
    } desc1_raw = { 1, { 0, 0 }, "GRAD2" };
    struct {
        F5_PTR_CELL(u8) buf0;
        F5_PTR_CELL(u8) buf1;
        u32 pad_08[7];
        F5_PTR_CELL(const char) name;
        u16 w;
        u16 h;
        u8 tiled;
        u8 pad_2D[3];
        u32 flags;
        u32 pal_size;
    } info0 = {
        0, 0, { 0, 0, 0, 0, 0, 0, 0 }, 0, 64, 8, 1, { 0, 0, 0 }, 0x04000005, 0
    };
    struct {
        F5_PTR_CELL(u8) buf0;
        F5_PTR_CELL(u8) buf1;
        u32 pad_08[7];
        F5_PTR_CELL(const char) name;
        u16 w;
        u16 h;
        u8 tiled;
        u8 pad_2D[3];
        u32 flags;
        u32 pal_size;
    } info1 = {
        0, 0, { 0, 0, 0, 0, 0, 0, 0 }, 0, 8, 64, 1, { 0, 0, 0 }, 0x04000005, 0
    };
#else
    u8 desc0_raw[0x14] = { 0, 1, 0, 0, 'G', 'R', 'A', 'D', '1', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    u8 desc1_raw[0x14] = { 0, 1, 0, 0, 'G', 'R', 'A', 'D', '2', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    struct {
        u8 *buf0;
        u8 *buf1;
        u32 pad_08[7];
        const char *name;
        u16 w;
        u16 h;
        u8 tiled;
        u8 pad_2D[3];
        u32 flags;
        u32 pal_size;
    } info0 = {
        NULL, NULL, { 0, 0, 0, 0, 0, 0, 0 }, "GRAD1A", 64, 8, 1, { 0, 0, 0 }, 0x04000005, 0
    };
    struct {
        u8 *buf0;
        u8 *buf1;
        u32 pad_08[7];
        const char *name;
        u16 w;
        u16 h;
        u8 tiled;
        u8 pad_2D[3];
        u32 flags;
        u32 pal_size;
    } info1 = {
        NULL, NULL, { 0, 0, 0, 0, 0, 0, 0 }, "GRAD2A", 8, 64, 1, { 0, 0, 0 }, 0x04000005, 0
    };
#endif
    u32 x;
    u32 y;

    for (x = 0; x < 64; x++) {
        for (y = 0; y < 8; y++) {
            f32 alpha_val;
            buf0[x][y] = 0xFF;
            alpha_val = math_ease_in_out_quad((f32)x * 0.015625f) * 1746.0f;
            if (alpha_val > max_alpha) {
                alpha_val = max_alpha;
            }
            buf1[x][y] = (u8)(u32)alpha_val;
            buf2[y][x] = (u8)(u32)alpha_val;
        }
    }

    F5_PTR_SET(info1.buf0, u8, &buf0[0][0]);
    F5_PTR_SET(info1.buf1, u8, &buf1[0][0]);
    F5_PTR_SET(info0.buf0, u8, &buf0[0][0]);
    F5_PTR_SET(info0.buf1, u8, &buf2[0][0]);
#ifdef F5_HOST_LP64
    /* F5_HOST_LP64: populate 4-byte F5_PTR_CELL name fields at runtime (cannot statically initialize F5Ptr32 from a 64-bit string pointer). */
    F5_PTR_SET(info0.name, const char, "GRAD1A");
    F5_PTR_SET(info1.name, const char, "GRAD2A");
    g_grad_tex_h = tex_desc_relay(&desc0_raw, &info0);
    g_grad_tex_v = tex_desc_relay(&desc1_raw, &info1);
#else
    g_grad_tex_h = tex_desc_relay(desc0_raw, &info0);
    g_grad_tex_v = tex_desc_relay(desc1_raw, &info1);
#endif
}

void backdrop_tile_heights_clear(void) {

    F5_PTR_SET(g_backdrop_tile_heights, void, (void *)(0));
}

void backdrop_tile_heights_set(u32 heights_ptr) {

    F5_PTR_SET(g_backdrop_tile_heights, void, (void *)(heights_ptr));
}

BfTextPageObj *backdrop_jpeg_create(u32 name, s32 tex_fmt, s16 tile_w, s16 tile_h, s16 crop_w, s16 crop_h) {
    u8 tile_rec_buf[128];
    BfTextPageObj *obj;
    TextPageDim *dim;
    BfLayerRec *layer;

    obj = backdrop_page_alloc(tex_fmt, tile_w, tile_h);
    if (crop_w != 0) {
        if (crop_h != 0) {
            obj->dim_w = crop_w;
            obj->dim_h = crop_h;
        }
    }
    backdrop_jpeg_open_tiles(obj, tile_rec_buf, name);
    backdrop_jpeg_decode_tiles(obj, (BfTextPageTileRec *)tile_rec_buf, obj->tile_count);
    dim = F5_PTR_GET(obj->dim, TextPageDim);
    layer = F5_PTR_GET(obj->layer, BfLayerRec);
    layer->w = (s16)((s32)dim->w / tile_w);
    layer->h = (s16)((s32)dim->h / tile_h);
    layer->r = 0xFF;
    layer->g = 0xFF;
    layer->b = 0xFF;
    layer->a = 0xFF;
    layer->scale_y = 1.0f;
    layer->scale_x = 1.0f;
    backdrop_jpeg_close((BfTextPageTileRec *)tile_rec_buf);
    return obj;
}

void backdrop_jpeg_decode_tiles(BfTextPageObj *owner, BfTextPageTileRec *tile_rec, u16 count) {

    u32 i;
    for (i = 0; i < count; i++) {
        u16 tex_id;
        sprintf(tile_rec->name, k_str_d3, tile_rec->idx);
        jpeg_decode_tile(F5_PTR_GET(tile_rec->jpeg_ctx, void), F5_PTR_GET(tile_rec->tile_buf, void), 0);
        tex_id = tex_desc_relay(&tile_rec->header_bytes, &tile_rec->tile_buf);
        F5_PTR_GET(owner->tile_table, u16)[tile_rec->idx] = tex_id;
        tile_rec->idx++;
    }
}

void backdrop_jpeg_close(BfTextPageTileRec *tile_rec) {

    heap_free(F5_PTR_GET(tile_rec->tile_buf, void));
    jpeg_destroy_context(F5_PTR_GET(tile_rec->jpeg_ctx, void));
}

BfTextPageObjShadow *backdrop_page_alloc(s32 tex_fmt, s16 tile_w, s16 tile_h) {

    BfTextPageObjShadow *page;
    TextPageDim *dim;
    u8 page_id;

    page = (BfTextPageObjShadow *)heap_alloc(sizeof(BfTextPageObjShadow), 0);
    mem_zero_dcache(page, sizeof(BfTextPageObjShadow));
    dim = (TextPageDim *)heap_alloc(0x14, 0);
    F5_PTR_SET(page->dim, TextPageDim, dim);
    mem_zero_dcache(dim, 0x14);
    page->tile_w = (u16)tile_w;
    page->tile_h = (u16)tile_h;
    F5_PTR_GET(page->dim, TextPageDim)->flags = tex_fmt;
    page_id = g_backdrop_seq_id;
    g_backdrop_seq_id = page_id + 1;
    page->page_id = page_id;
    return page;
}

void backdrop_shadow_create(u32 layer_list, BfTextPageObjShadow *page, f32 shadow_size, u8 priority) {
    TextPageDim *dim = F5_PTR_GET(page->dim, TextPageDim);
    void *layer = F5_PTR_GET(page->layer, BfLayerRec);
    ui_layer_shadow_create(layer_list, &page->anim, layer, dim->w, dim->h, shadow_size, priority);
}

void ui_layer_shadow_create(s32 layer_list, BfLayerAnimArg *shadow, void *base_layer, u16 width, u16 height, f32 shadow_size, u8 priority) {

    BfLayerRec *horiz_layer;
    BfLayerRec *vert_layer;
    horiz_layer = heap_alloc(0x3C, 0);
    F5_PTR_SET(shadow->first, BfLayerRec, horiz_layer);
    vert_layer = heap_alloc(0x3C, 0);
    F5_PTR_SET(shadow->second, BfLayerRec, vert_layer);
    mem_zero_dcache(horiz_layer, 0x3C);
    mem_zero_dcache(vert_layer, 0x3C);
    F5_PTR_SET(shadow->base, BfLayerRec, base_layer);
    shadow->width = width;
    shadow->shadow_size = shadow_size;
    shadow->height = height;
    F5_PTR_SET(horiz_layer->tile_table, void, &g_grad_tex_h);
    F5_PTR_SET(vert_layer->tile_table, void, &g_grad_tex_v);
    vert_layer->flags = 0x23;
    horiz_layer->flags = 0x23;
    vert_layer->h = 1;
    vert_layer->w = 1;
    horiz_layer->h = 1;
    horiz_layer->w = 1;
    ui_layer_list_insert_sorted(layer_list, horiz_layer, priority);
    ui_layer_list_insert_sorted(layer_list, vert_layer, priority);
}

void backdrop_shadow_update(u32 lookup_list, u32 target_list, BfTextPageObjShadow *page, f32 offset) {
    ui_layer_shadow_update(lookup_list, target_list, &page->anim, offset);
}

void ui_layer_shadow_update(s32 lookup_list, s32 target_list, BfLayerAnimArg *shadow, f32 offset) {
    BfLayerRec *horiz_layer = F5_PTR_GET(shadow->first, BfLayerRec);
    BfLayerRec *vert_layer;
    BfLayerRec *base_layer;
    u8 base_alpha;
    s32 is_visible;

    horiz_layer->scale_x = ((f32)shadow->width + shadow->shadow_size) * 0.015625f;
    horiz_layer->scale_y = shadow->shadow_size * 0.125f * 1.25f;
    vert_layer = F5_PTR_GET(shadow->second, BfLayerRec);
    vert_layer->scale_x = shadow->shadow_size * 0.125f;
    vert_layer->scale_y = ((f32)shadow->height + (shadow->shadow_size * 0.0f) * 0.5f) * 0.015625f;
    base_layer = F5_PTR_GET(shadow->base, BfLayerRec);
    horiz_layer->scale_x *= base_layer->scale_x;
    vert_layer->scale_x *= base_layer->scale_x;
    horiz_layer->scale_y *= base_layer->scale_y;
    vert_layer->scale_y *= base_layer->scale_y;
    horiz_layer->pos_x = base_layer->pos_x + offset;
    horiz_layer->pos_y = (base_layer->pos_y + offset) + ((f32)shadow->height * base_layer->scale_y);
    vert_layer->pos_x = (base_layer->pos_x + offset) + ((f32)shadow->width * base_layer->scale_x);
    vert_layer->pos_y = base_layer->pos_y + offset;
    base_alpha = base_layer->a;
    vert_layer->a = base_alpha;
    horiz_layer->a = base_alpha;
    if (base_alpha != 0) {
        is_visible = ui_layer_list_is_visible(lookup_list, base_layer);
    } else {
        is_visible = 0;
    }
    ui_layer_list_set_visible(target_list, horiz_layer, is_visible);
    ui_layer_list_set_visible(target_list, vert_layer, is_visible);
}
