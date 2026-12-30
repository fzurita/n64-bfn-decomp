/* Merged Pure-C TU: overlay/ui/ui_backdrop (5 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_gfx_flags.h"
#include "f5_shared_types.h"
#include "bfn_engine_structs.h"

enum {
    JPEG_OPT_SKIP_DIV_CHECK = 0x10,
    JPEG_OPT_CROP_TILES     = 0x20
};

typedef struct {
    u32 fmt;
    u32 pal_fmt;
    u16 w;
    u16 h;
    u32 reserved;
    u8 data[1];
} BdTexInfo;
typedef struct {
    u8 pad_00[0x2C];
    u16 w;
    u16 h;
} BdJpegTex;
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
    F5_PTR_CELL(u8) buf;         /* 0x00 (sp90) */
    u8 pad_04[0x1C];
    F5_PTR_CELL(void) pal_ptr;   /* 0x20 (spB0) */
    F5_PTR_CELL(char) name_ptr;  /* 0x24 (spB4) */
    u16 tile_w;                  /* 0x28 (spB8) */
    u16 tile_h;                  /* 0x2A (spBA) */
    u8 tiled;                    /* 0x2C (spBC) */
    u32 fmt;                     /* 0x30 (spC0) */
    u32 pal_size;                /* 0x34 (spC4) */
} BdTiledSlot;
typedef struct {
    u32 header;        /* 0x00 (spD0) */
    char name[0x10];   /* 0x04 (spD4) */
} BdTiledNameRec;
typedef struct {
    /* 0x00 */ s32 idx;
    /* 0x04 */ BdTiledNameRec name_rec;
    /* 0x18 */ BdTiledSlot tex_slot;
    /* 0x50 */ F5_PTR_CELL(BdJpegTex) tex;
} BdTileStream;
typedef struct {
    u32 w0;
    u16 h4;
} BdNameTemplate;
typedef struct BfLayerAnimArg {
               F5_PTR_CELL(BfnUiLayer) first;
               F5_PTR_CELL(BfnUiLayer) second;
               F5_PTR_CELL(BfnUiLayer) base;
    /* 0x0C */ f32 shadow_size;
    /* 0x10 */ u16 width;
    /* 0x12 */ u16 height;
} BfLayerAnimArg;
typedef struct BackdropPage {
    /* 0x00 */ u16 tile_w;
    /* 0x02 */ u16 tile_h;
    /* 0x04 */ u16 bpp_half;
    /* 0x08 */ s32 num_tiles;
               F5_PTR_CELL(BfnUiLayer) layer;
               F5_PTR_CELL(BdTexInfo) info;
               F5_PTR_CELL(u16) tile_ids;
    /* 0x18 */ u8 page_id;
    /* 0x19 */ u8 bpp;
    /* 0x1C */ BfLayerAnimArg anim;
    /* 0x30 */ u16 crop_w;
    /* 0x32 */ u16 crop_h;
} BackdropPage;
#if defined(F5_HOST_LP64) || defined(PC_PORT)
typedef struct {
    u16 id;
    u8 pad_02[2];
    char name[0x10];
} BdGradDescRaw;
typedef struct {
    F5_PTR_CELL(u8) buf0;
    F5_PTR_CELL(u8) buf1;
    u32 pad_08[7];
    F5_PTR_CELL(const char) name;
    u16 w;
    u16 h;
    u8 tiled;
    u32 flags;
    u32 pal_size;
} BdGradTexInfo;
#else
typedef struct {
    u8 *buf0;
    u8 *buf1;
    u32 pad_08[7];
    const char *name;
    u16 w;
    u16 h;
    u8 tiled;
    u32 flags;
    u32 pal_size;
} BdGradTexInfo;
#endif

extern const char k_str_backdrop_s[];
extern const BdNameTemplate k_str_p;
extern u8 g_backdrop_seq_id;
extern const char k_str_d3[];

extern void mem_zero_dcache(void *, s32);
extern char *strcpy(char *, const char *);
extern BdJpegTex *jpeg_open(char *, BdJpegOpts *, s32 *);
extern void c_memcpy(void *, void *, s32);
extern void *memcpy(void *, const void *, u32);
extern BdTexInfo *res_load_by_name(char *, s32);
extern s32 name_table_entry_walk(char *, char *);
extern u16 tex_desc_relay(void *, void *);
extern f32 math_ease_in_out_quad(f32);
extern void jpeg_decode_tile(void *jpeg_ctx, void *tile_buf, s32 mode);
extern s32 jpeg_destroy_context(void *jpeg_ctx);
extern void ui_layer_list_insert_sorted(s32, BfnUiLayer *, u8);
extern F5_RET_ABI(u8, s32) ui_layer_list_is_visible(s32, BfnUiLayer *);
extern void ui_layer_list_set_visible(s32, BfnUiLayer *, s32);
void backdrop_jpeg_decode_tiles(BackdropPage *owner, BdTileStream *tile_rec, u16 count);
void backdrop_jpeg_close(BdTileStream *tile_rec);
BackdropPage *backdrop_page_alloc(s32 tex_fmt, s16 tile_w, s16 tile_h);
void ui_layer_shadow_create(s32 layer_list, BfLayerAnimArg *shadow, void *base_layer, u16 width, u16 height, f32 shadow_size, u8 priority);
void ui_layer_shadow_update(s32 lookup_list, s32 target_list, BfLayerAnimArg *shadow, f32 offset);

extern void *heap_alloc(u32, u16);
extern int sprintf(void *, void *, ...);
extern void heap_free(void *);
extern F5_PTR_CELL(void) g_backdrop_tile_heights;
extern u16 g_grad_tex_h;
extern u16 g_grad_tex_v;

void backdrop_jpeg_open_tiles(BackdropPage *desc, BdTileStream *slot, char *name) {

    char path[0x40];
    BdJpegOpts opts;
    s32 err_out;

    opts.tile_w = desc->tile_w;
    opts.tile_h = desc->tile_h;
    opts.crop_w = desc->crop_w;
    opts.crop_h = desc->crop_h;
    opts.fmt = F5_PTR_GET(desc->info, BdTexInfo)->fmt;
    opts.quality = 0;
    opts.flags = JPEG_OPT_SKIP_DIV_CHECK;
    mem_zero_dcache(slot, 0x58);

    if (desc->crop_w != 0 && desc->crop_h != 0) {
        opts.flags |= JPEG_OPT_CROP_TILES;
    }

    sprintf(path, "backdrop/%s", name);
    F5_PTR_SET(slot->tex, BdJpegTex, jpeg_open(path, &opts, &err_out));

    if (F5_PTR_GET(desc->info, BdTexInfo)->w == 0) {
        u32 i;
        F5_PTR_GET(desc->info, BdTexInfo)->w = (opts.flags & JPEG_OPT_CROP_TILES) ? desc->crop_w : F5_PTR_GET(slot->tex, BdJpegTex)->w;
        F5_PTR_GET(desc->info, BdTexInfo)->h = (opts.flags & JPEG_OPT_CROP_TILES) ? desc->crop_h : F5_PTR_GET(slot->tex, BdJpegTex)->h;

        switch (F5_PTR_GET(desc->info, BdTexInfo)->fmt) {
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

        desc->num_tiles = (((F5_PTR_GET(desc->info, BdTexInfo)->w + desc->tile_w) - 1) / desc->tile_w) *
                          (((F5_PTR_GET(desc->info, BdTexInfo)->h + desc->tile_h) - 1) / desc->tile_h);
        F5_PTR_SET(desc->tile_ids, u16, heap_alloc((u32)desc->num_tiles * 2, 0));
        for (i = 0; i < (u32)desc->num_tiles; i++) {
            F5_PTR_GET(desc->tile_ids, u16)[i] = INVALID_IDX_U16;
        }

        if (F5_PTR_GET(desc->layer, BfnUiLayer) == NULL) {
            F5_PTR_SET(desc->layer, BfnUiLayer, heap_alloc(0x3C, 0));
            mem_zero_dcache(F5_PTR_GET(desc->layer, BfnUiLayer), 0x3C);
        }

        {
            BfnUiLayer *grid = F5_PTR_GET(desc->layer, BfnUiLayer);
            BdTexInfo *info = F5_PTR_GET(desc->info, BdTexInfo);
            F5_PTR_SET(grid->tex_or_flags, u16, F5_PTR_GET(desc->tile_ids, u16));
            grid->w = (u32)info->w / (u32)desc->tile_w;
            grid->h = (u32)info->h / (u32)desc->tile_h;
            grid->color.r = 0xFF;
            grid->color.g = 0xFF;
            grid->color.b = 0xFF;
            grid->color.a = 0xFF;
            grid->sy = 1.0f;
            grid->sx = 1.0f;
        }
    }

    strcpy(slot->name_rec.name, "P____");
    slot->name_rec.name[1] = desc->page_id + 'A';
    slot->tex_slot.tile_w = desc->tile_w;
    slot->tex_slot.tile_h = desc->tile_h;
    slot->tex_slot.tiled = 1;
    F5_PTR_SET(slot->tex_slot.name_ptr, char, slot->name_rec.name);
    slot->tex_slot.fmt = F5_PTR_GET(desc->info, BdTexInfo)->fmt;
    F5_PTR_SET(slot->tex_slot.buf, u8, heap_alloc((desc->tile_w * desc->tile_h * desc->bpp_half) >> 1, 0));
}

BackdropPage *backdrop_load_tiled(char *name, s32 tile_w, s32 tile_h, u8 enable_flag) {

    char name_tmpl[0x40];
    char path[0x40];
    BdTiledSlot slot;
    BdTiledNameRec name_rec;
    BackdropPage *desc;
    BfnUiLayer *grid;
    s32 pal_entries;
    s32 i;
    u32 y;
    u8 *pixels;
    u32 fmt_bits;
    u32 fmt;

    desc = heap_alloc(0x34, 0);
    mem_zero_dcache(desc, 0x34);
    sprintf(path, k_str_backdrop_s, name);
    F5_PTR_SET(desc->info, BdTexInfo, res_load_by_name(path, 0));
    desc->tile_w = tile_w;
    desc->tile_h = tile_h;
    desc->page_id = g_backdrop_seq_id++;

    pal_entries = 0x100;
    desc->bpp_half = 2;
    fmt_bits = F5_PTR_GET(desc->info, BdTexInfo)->fmt & F5_TEX_FMT_MASK;
    if (fmt_bits == F5_TEX_FMT_CI4 || fmt_bits == F5_TEX_FMT_I4) {
        desc->bpp_half = 1;
        pal_entries = 0x10;
    }
    if ((F5_PTR_GET(desc->info, BdTexInfo)->fmt & F5_TEX_FMT_MASK) == F5_TEX_FMT_RGBA16) {
        desc->bpp_half = 4;
    }
    if ((F5_PTR_GET(desc->info, BdTexInfo)->fmt & F5_TEX_FMT_MASK) == F5_TEX_FMT_RGBA32) {
        desc->bpp_half = 8;
    }

    desc->num_tiles = (((F5_PTR_GET(desc->info, BdTexInfo)->w + desc->tile_w) - 1) / desc->tile_w);
    desc->num_tiles *= (((F5_PTR_GET(desc->info, BdTexInfo)->h + desc->tile_h) - 1) / desc->tile_h);

    F5_PTR_SET(desc->tile_ids, u16, heap_alloc(desc->num_tiles * 2, 0));
    for (i = 0; i < desc->num_tiles; i++) {
        F5_PTR_GET(desc->tile_ids, u16)[i] = INVALID_IDX_U16;
    }

    grid = heap_alloc(0x3C, 0);
    F5_PTR_SET(desc->layer, BfnUiLayer, grid);
    mem_zero_dcache(grid, 0x3C);
    F5_PTR_SET(F5_PTR_GET(desc->layer, BfnUiLayer)->tex_or_flags, u16, F5_PTR_GET(desc->tile_ids, u16));

    memcpy(name_tmpl, &k_str_p, 6);
    name_tmpl[1] = desc->page_id + 'A';
    mem_zero_dcache(&name_rec, 0x14);
    mem_zero_dcache(&slot, 0x38);
    name_table_entry_walk(name_rec.name, name_tmpl);

    slot.tile_w = desc->tile_w;
    slot.tile_h = desc->tile_h;
    slot.tiled = 1;
    F5_PTR_SET(slot.name_ptr, char, name_rec.name);
    fmt = F5_PTR_GET(desc->info, BdTexInfo)->fmt;
    if (enable_flag != 0) {
        fmt |= F5_TEX_FLAG_DECAL;
    }
    slot.fmt = fmt;
    F5_PTR_SET(slot.pal_ptr, void, F5_PTR_GET(desc->info, BdTexInfo)->data);
    F5_PTR_SET(slot.buf, u8, heap_alloc((desc->tile_w * desc->tile_h * desc->bpp_half) >> 1, 0));

    {
        u8 *pixel_start = F5_PTR_GET(desc->info, BdTexInfo)->data + (((s32)F5_PTR_GET(desc->info, BdTexInfo)->fmt < 0) ? (pal_entries * 4) : (pal_entries * 3));
        fmt_bits = F5_PTR_GET(desc->info, BdTexInfo)->fmt & F5_TEX_FMT_MASK;
        pixels = pixel_start;
        if (fmt_bits == F5_TEX_FMT_I4 || fmt_bits == F5_TEX_FMT_I8 || fmt_bits == F5_TEX_FMT_RGBA16 || fmt_bits == F5_TEX_FMT_RGBA32) {
            pixels = F5_PTR_GET(desc->info, BdTexInfo)->data;
        }
    }

    for (i = 0; i < desc->num_tiles; i++) {
        u32 tile_off;

        sprintf(&name_rec.name[2], "%03ld", i);
        sprintf(&F5_PTR_GET(slot.name_ptr, char)[2], "%03ld", i);
        tile_off = (i % (u16)(F5_PTR_GET(desc->info, BdTexInfo)->w / desc->tile_w)) * desc->tile_w;
        tile_off += (i / (u16)(F5_PTR_GET(desc->info, BdTexInfo)->w / desc->tile_w)) * desc->tile_h * F5_PTR_GET(desc->info, BdTexInfo)->w;
        tile_off *= desc->bpp_half;
        tile_off >>= 1;
        for (y = 0; y < desc->tile_h; y++) {
            c_memcpy(
                &F5_PTR_GET(slot.buf, u8)[(y * desc->tile_w * desc->bpp_half) >> 1],
                pixels + (tile_off + ((y * F5_PTR_GET(desc->info, BdTexInfo)->w * desc->bpp_half) >> 1)),
                (desc->tile_w * desc->bpp_half) / 2
            );
        }
        if (((u16 *)F5_PTR_GET(g_backdrop_tile_heights, void)) != NULL) {
            slot.tile_h = ((u16 *)F5_PTR_GET(g_backdrop_tile_heights, void))[i];
        }
        F5_PTR_GET(desc->tile_ids, u16)[i] = tex_desc_relay(&name_rec, &slot);
    }

    heap_free(F5_PTR_GET(slot.buf, u8));
    grid->w = F5_PTR_GET(desc->info, BdTexInfo)->w / desc->tile_w;
    grid->h = F5_PTR_GET(desc->info, BdTexInfo)->h / desc->tile_h;
    grid->color.r = 0xFF;
    grid->color.g = 0xFF;
    grid->color.b = 0xFF;
    grid->color.a = 0xFF;
    grid->sy = 1.0f;
    grid->sx = 1.0f;
    heap_free(F5_PTR_GET(desc->info, BdTexInfo));
    F5_PTR_SET(g_backdrop_tile_heights, void, (void *)(NULL));
    return desc;
}

void backdrop_gradient_tex_init(f32 max_alpha) {

    u8 buf0[64][8];
    u8 buf1[64][8];
    u8 buf2[8][64];
#if defined(F5_HOST_LP64) || defined(PC_PORT)
    /* F5_HOST_LP64: retail N64 uses 32-bit pointers and big-endian {0, 1} raw bytes; 64-bit little-endian PC uses 4-byte F5_PTR_CELL slots and host-endian u16 id = 1. */
    BdGradDescRaw desc0_raw = { 1, { 0, 0 }, "GRAD1" };
    BdGradDescRaw desc1_raw = { 1, { 0, 0 }, "GRAD2" };
    BdGradTexInfo info0 = {
        0, 0, { 0, 0, 0, 0, 0, 0, 0 }, 0, 64, 8, 1, 0x04000005, 0
    };
    BdGradTexInfo info1 = {
        0, 0, { 0, 0, 0, 0, 0, 0, 0 }, 0, 8, 64, 1, 0x04000005, 0
    };
#else
    u8 desc0_raw[0x14] = { 0, 1, 0, 0, 'G', 'R', 'A', 'D', '1', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    u8 desc1_raw[0x14] = { 0, 1, 0, 0, 'G', 'R', 'A', 'D', '2', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    BdGradTexInfo info0 = {
        NULL, NULL, { 0, 0, 0, 0, 0, 0, 0 }, "GRAD1A", 64, 8, 1, 0x04000005, 0
    };
    BdGradTexInfo info1 = {
        NULL, NULL, { 0, 0, 0, 0, 0, 0, 0 }, "GRAD2A", 8, 64, 1, 0x04000005, 0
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
#if defined(F5_HOST_LP64) || defined(PC_PORT)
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

BackdropPage *backdrop_jpeg_create(u32 name, s32 tex_fmt, s16 tile_w, s16 tile_h, s16 crop_w, s16 crop_h) {
    u8 tile_rec_buf[128];
    BackdropPage *obj;
    BdTexInfo *dim;
    BfnUiLayer *layer;

    obj = backdrop_page_alloc(tex_fmt, tile_w, tile_h);
    if (crop_w != 0) {
        if (crop_h != 0) {
            obj->crop_w = crop_w;
            obj->crop_h = crop_h;
        }
    }
    backdrop_jpeg_open_tiles(obj, (BdTileStream *)tile_rec_buf, (char *)name);
    backdrop_jpeg_decode_tiles(obj, (BdTileStream *)tile_rec_buf, (u16)obj->num_tiles);
    dim = F5_PTR_GET(obj->info, BdTexInfo);
    layer = F5_PTR_GET(obj->layer, BfnUiLayer);
    layer->w = (u16)((s32)dim->w / tile_w);
    layer->h = (u16)((s32)dim->h / tile_h);
    layer->color.r = 0xFF;
    layer->color.g = 0xFF;
    layer->color.b = 0xFF;
    layer->color.a = 0xFF;
    layer->sy = 1.0f;
    layer->sx = 1.0f;
    backdrop_jpeg_close((BdTileStream *)tile_rec_buf);
    return obj;
}

void backdrop_jpeg_decode_tiles(BackdropPage *owner, BdTileStream *tile_rec, u16 count) {

    u32 i;
    for (i = 0; i < count; i++) {
        u16 tex_id;
        sprintf(&tile_rec->name_rec.name[2], k_str_d3, tile_rec->idx);
        jpeg_decode_tile(F5_PTR_GET(tile_rec->tex, void), F5_PTR_GET(tile_rec->tex_slot.buf, void), 0);
        tex_id = tex_desc_relay(&tile_rec->name_rec, &tile_rec->tex_slot);
        F5_PTR_GET(owner->tile_ids, u16)[tile_rec->idx] = tex_id;
        tile_rec->idx++;
    }
}

void backdrop_jpeg_close(BdTileStream *tile_rec) {

    heap_free(F5_PTR_GET(tile_rec->tex_slot.buf, void));
    jpeg_destroy_context(F5_PTR_GET(tile_rec->tex, void));
}

BackdropPage *backdrop_page_alloc(s32 tex_fmt, s16 tile_w, s16 tile_h) {

    BackdropPage *page;
    BdTexInfo *dim;
    u8 page_id;

    page = (BackdropPage *)heap_alloc(sizeof(BackdropPage), 0);
    mem_zero_dcache(page, sizeof(BackdropPage));
    dim = (BdTexInfo *)heap_alloc(0x14, 0);
    F5_PTR_SET(page->info, BdTexInfo, dim);
    mem_zero_dcache(dim, 0x14);
    page->tile_w = (u16)tile_w;
    page->tile_h = (u16)tile_h;
    F5_PTR_GET(page->info, BdTexInfo)->fmt = tex_fmt;
    page_id = g_backdrop_seq_id;
    g_backdrop_seq_id = page_id + 1;
    page->page_id = page_id;
    return page;
}

void backdrop_shadow_create(u32 layer_list, BackdropPage *page, f32 shadow_size, u8 priority) {
    BdTexInfo *dim = F5_PTR_GET(page->info, BdTexInfo);
    void *layer = F5_PTR_GET(page->layer, BfnUiLayer);
    ui_layer_shadow_create(layer_list, &page->anim, layer, dim->w, dim->h, shadow_size, priority);
}

void ui_layer_shadow_create(s32 layer_list, BfLayerAnimArg *shadow, void *base_layer, u16 width, u16 height, f32 shadow_size, u8 priority) {

    BfnUiLayer *horiz_layer;
    BfnUiLayer *vert_layer;
    horiz_layer = heap_alloc(0x3C, 0);
    F5_PTR_SET(shadow->first, BfnUiLayer, horiz_layer);
    vert_layer = heap_alloc(0x3C, 0);
    F5_PTR_SET(shadow->second, BfnUiLayer, vert_layer);
    mem_zero_dcache(horiz_layer, 0x3C);
    mem_zero_dcache(vert_layer, 0x3C);
    F5_PTR_SET(shadow->base, BfnUiLayer, base_layer);
    shadow->width = width;
    shadow->shadow_size = shadow_size;
    shadow->height = height;
    F5_PTR_SET(horiz_layer->tex_or_flags, u16, &g_grad_tex_h);
    F5_PTR_SET(vert_layer->tex_or_flags, u16, &g_grad_tex_v);
    vert_layer->user_data = 0x23;
    horiz_layer->user_data = 0x23;
    vert_layer->h = 1;
    vert_layer->w = 1;
    horiz_layer->h = 1;
    horiz_layer->w = 1;
    ui_layer_list_insert_sorted(layer_list, horiz_layer, priority);
    ui_layer_list_insert_sorted(layer_list, vert_layer, priority);
}

void backdrop_shadow_update(u32 lookup_list, u32 target_list, BackdropPage *page, f32 offset) {
    ui_layer_shadow_update(lookup_list, target_list, &page->anim, offset);
}

void ui_layer_shadow_update(s32 lookup_list, s32 target_list, BfLayerAnimArg *shadow, f32 offset) {
    BfnUiLayer *horiz_layer = F5_PTR_GET(shadow->first, BfnUiLayer);
    BfnUiLayer *vert_layer;
    BfnUiLayer *base_layer;
    u8 base_alpha;
    s32 is_visible;

    horiz_layer->sx = ((f32)shadow->width + shadow->shadow_size) * 0.015625f;
    horiz_layer->sy = shadow->shadow_size * 0.125f * 1.25f;
    vert_layer = F5_PTR_GET(shadow->second, BfnUiLayer);
    vert_layer->sx = shadow->shadow_size * 0.125f;
    vert_layer->sy = ((f32)shadow->height + (shadow->shadow_size * 0.0f) * 0.5f) * 0.015625f;
    base_layer = F5_PTR_GET(shadow->base, BfnUiLayer);
    horiz_layer->sx *= base_layer->sx;
    vert_layer->sx *= base_layer->sx;
    horiz_layer->sy *= base_layer->sy;
    vert_layer->sy *= base_layer->sy;
    horiz_layer->x = base_layer->x + offset;
    horiz_layer->y = (base_layer->y + offset) + ((f32)shadow->height * base_layer->sy);
    vert_layer->x = (base_layer->x + offset) + ((f32)shadow->width * base_layer->sx);
    vert_layer->y = base_layer->y + offset;
    base_alpha = base_layer->color.a;
    vert_layer->color.a = base_alpha;
    horiz_layer->color.a = base_alpha;
    if (base_alpha != 0) {
        is_visible = ui_layer_list_is_visible(lookup_list, base_layer);
    } else {
        is_visible = 0;
    }
    ui_layer_list_set_visible(target_list, horiz_layer, is_visible);
    ui_layer_list_set_visible(target_list, vert_layer, is_visible);
}
