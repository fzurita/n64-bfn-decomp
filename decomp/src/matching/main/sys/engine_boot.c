/* Merged Pure-C TU: main/sys/engine_boot (3 TUs, profile=gcc2951_w32_o2_r4k_asn64) */
#include "f5_main_ext_types.h"
#include "f5_main_types.h"
#include "types.h"

#include "f5_gbi.h"

typedef struct DbgFontChar
{
    s16 x;
    s16 y;
    u8 ch;
    u8 pad_05;
} DbgFontChar;
typedef struct DbgFontAsset
{
    u32 flags;
    u32 pad_04;
    u16 tile_w;
    u16 tile_h;
    u8 pad_0c[4];
    u8 palette[0x30];
    u8 pixels[1];
} DbgFontAsset;
typedef struct TexMatSlot
{
    u16 flags;
    u16 inst_idx;
} TexMatSlot;
typedef struct TexDesc
{
    F5_PTR_CELL(void) pixels;
    F5_PTR_CELL(void) aux_pixels;
    u32 pad_08;
    u8 pad_0c[0xC];
    u32 pad_18;
    u8 pad_1c[0x4];
    F5_PTR_CELL(void) palette;
    F5_PTR_CELL(const char) name_ptr;
    u16 tile_w;
    u16 tile_h;
    s8 mips;
    u8 fmt;
    u8 pad_2e[0x2];
    s32 flags;
    F5ColorRGBA color;
    u8 pad_38[0x4];
    s32 ref_count;
} TexDesc;

extern F5_PTR_CELL(Gfx) dl_capacity_watermark;
extern s16 g_dbg_font_char_count;
extern u8 g_dbg_font_ready;
extern DbgFontChar g_dbg_font_chars[2048];
extern s16 g_dbg_font_cursor_x;
extern s16 g_dbg_font_y;
extern u16 g_boot_texmat_slot_index;
extern u32 texmat_table;
extern F5_PTR_CELL(const char) s_dbg_font_charset;
extern s16 g_dbg_font_cursor_y;

extern Gfx *dl_chunk_new(Gfx **end_out);
extern Gfx *dl_instance_material_state_emit(Gfx *, u16, u32, u32, Gfx **, s32);
extern char *strchr(const char *, int);
extern s32 drive_mount_load(const char *name);
extern s32 drive_entry_stored_size(s32 drive, const char *name);
extern void *heap_alloc(u32 size, u32 flags);
extern void heap_free(void *ptr);
extern s32 drive_ring_post_open(void *async_reply, s32 drive_idx, const char *name, u16 flags);
extern u8 drive_ring_post_read(void *async_reply, s32 fd, s32 offset, s32 size, void *buf);
extern void drive_ring_post_close(s32 fd);
extern void drive_mount_release(s32 drive);
extern u16 tex_desc_relay(TexRelayArg *relay, TexDesc *desc);

Gfx *debug_font_dl_flush(Gfx *dl)
{
    s16 i;

    if (g_dbg_font_char_count != 0)
    {
        if (dl >= F5_PTR_GET(dl_capacity_watermark, Gfx))
        {
            dl->words.dl_cmd_word = F5_G_CHUNK_LINK;
            dl->words.dl_arg_word = 0;
            dl = dl_chunk_new(&dl_capacity_watermark);
        }
        ;
        {
            Gfx *_g = dl++;
            _g->words.dl_cmd_word = G_RDPPIPESYNC;
            _g->words.dl_arg_word = 0;
        }
        ;
        dl = dl_instance_material_state_emit(dl, ((TexMatSlot *) texmat_table)[g_boot_texmat_slot_index].inst_idx, 0, 0, &dl_capacity_watermark, 0);
        if (dl >= F5_PTR_GET(dl_capacity_watermark, Gfx))
        {
            dl->words.dl_cmd_word = F5_G_CHUNK_LINK;
            dl->words.dl_arg_word = 0;
            dl = dl_chunk_new(&dl_capacity_watermark);
        }
        ;
        {
            Gfx *_g = dl++;
            _g->words.dl_cmd_word = F5_G_OTHERMODE_RENDER;
            _g->words.dl_arg_word = 0;
        }
        ;
        if (dl >= F5_PTR_GET(dl_capacity_watermark, Gfx))
        {
            dl->words.dl_cmd_word = F5_G_CHUNK_LINK;
            dl->words.dl_arg_word = 0;
            dl = dl_chunk_new(&dl_capacity_watermark);
        }
        ;
        {
            Gfx *_g = dl++;
            _g->words.dl_cmd_word = F5_G_OTHERMODE_CYCLE;
            _g->words.dl_arg_word = 0x00200000U;
        }
        ;
        if (dl >= F5_PTR_GET(dl_capacity_watermark, Gfx))
        {
            dl->words.dl_cmd_word = F5_G_CHUNK_LINK;
            dl->words.dl_arg_word = 0;
            dl = dl_chunk_new(&dl_capacity_watermark);
        }
        ;
        {
            Gfx *_g = dl++;
            _g->words.dl_cmd_word = F5_G_OTHERMODE_TLUT;
            _g->words.dl_arg_word = 0;
        }
        ;
        if (dl >= F5_PTR_GET(dl_capacity_watermark, Gfx))
        {
            dl->words.dl_cmd_word = F5_G_CHUNK_LINK;
            dl->words.dl_arg_word = 0;
            dl = dl_chunk_new(&dl_capacity_watermark);
        }
        ;
        {
            Gfx *_g = dl++;
            _g->words.dl_cmd_word = F5_G_OTHERMODE_PERSP;
            _g->words.dl_arg_word = 0;
        }
        ;
        if ((dl + 1) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
        {
            dl->words.dl_cmd_word = F5_G_CHUNK_LINK;
            dl->words.dl_arg_word = 0;
            dl = dl_chunk_new(&dl_capacity_watermark);
        }
        ;
        {
            Gfx *_g = dl++;
            _g->words.dl_cmd_word = F5_G_OTHERMODE_ALPHA;
            _g->words.dl_arg_word = 1;
        }
        ;
        if (dl >= F5_PTR_GET(dl_capacity_watermark, Gfx))
        {
            dl->words.dl_cmd_word = F5_G_CHUNK_LINK;
            dl->words.dl_arg_word = 0;
            dl = dl_chunk_new(&dl_capacity_watermark);
        }
        ;
        {
            Gfx *_g = dl++;
            _g->words.dl_cmd_word = G_SETBLENDCOLOR;
            _g->words.dl_arg_word = 0;
        }
        ;
        for (i = 0; i < g_dbg_font_char_count; i++)
        {
            u8 ch = g_dbg_font_chars[i].ch;
            char *found;
            if (((u32) (ch - 'a')) < 26U)
            {
                ch += 0xE0;
            }
            found = strchr(F5_PTR_GET(s_dbg_font_charset, const char), ch);
            if (found != ((void *) 0))
            {
                s32 row;
                u16 u;
                s32 v;
                ch = (u8) (((unsigned long) found) - ((unsigned long) F5_PTR_GET(s_dbg_font_charset, const char)));
                row = ch / 21U;
         u = ((u8) (ch % 21U)) * 8;
                v = ((u8) row) * 7;
                if ((dl + 1) >= F5_PTR_GET(dl_capacity_watermark, Gfx))
                {
                    dl->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    dl->words.dl_arg_word = 0;
                    dl = dl_chunk_new(&dl_capacity_watermark);
                }
                i = i;
                ;
                dl[0].words.dl_cmd_word = (G_TEXRECT | ((((g_dbg_font_chars[i].x + 7) * 4) & 0xFFF) << 12)) | (((g_dbg_font_chars[i].y + 6) * 4) & 0xFFF);
                dl[0].words.dl_arg_word = (((g_dbg_font_chars[i].x * 4) & 0xFFF) << 12) | ((g_dbg_font_chars[i].y * 4) & 0xFFF);
                dl[1].words.dl_cmd_word = (u << 21) | ((v << 5) & 0xFFFF);
                dl[1].words.dl_arg_word = 0x10000400U;
                dl += 2;
            }
        }

        g_dbg_font_char_count = 0;
    }
    g_dbg_font_cursor_x = 0x20;
    g_dbg_font_y = 0x10;

    return dl;
}

static __inline__ void dbg_putchar_inline(s16 x, s16 y, u8 ch) {
    if (g_dbg_font_char_count < 0x800 && g_dbg_font_ready != 0) {
        g_dbg_font_chars[g_dbg_font_char_count].x = x;
        g_dbg_font_chars[g_dbg_font_char_count].y = y;
        g_dbg_font_chars[g_dbg_font_char_count].ch = ch;
        g_dbg_font_char_count++;
    }
}

void debug_font_puts(u8 *str) {
    while (*str != '\0') {
        switch (*str) {
        case '\n':
            g_dbg_font_cursor_y += 8;
            g_dbg_font_cursor_x = 0x20;
            break;
        case '\t':
            g_dbg_font_cursor_x = ((((u16)g_dbg_font_cursor_x / 8U) & 0x1FF8U) + 8) * 8;
            break;
        case ' ':
            g_dbg_font_cursor_x += 8;
            break;
        default:
            dbg_putchar_inline(g_dbg_font_cursor_x, g_dbg_font_cursor_y, *str);
            g_dbg_font_cursor_x += 8;
            break;
        }
        str++;
    }
    g_dbg_font_cursor_y += 8;
    g_dbg_font_cursor_x = 0x20;
}

void debug_font_init(void) {
    s32 drive;
    s32 size;
    DbgFontAsset *font_asset;
    s32 fd;
    TexDesc desc;
    TexRelayArg relay;

    g_dbg_font_ready = 0;
    g_dbg_font_char_count = 0;
    drive = drive_mount_load("dbg_data");
    if (drive != -1) {
        size = drive_entry_stored_size(drive, "dbg_font");
        font_asset = (DbgFontAsset *)heap_alloc(size, 0);
        fd = drive_ring_post_open(0, drive, "dbg_font", 0);
        drive_ring_post_read(0, fd, 0, size, font_asset);
        drive_ring_post_close(fd);
        desc.tile_w = font_asset->tile_w;
        desc.tile_h = font_asset->tile_h;
        F5_PTR_SET(desc.pixels, void, font_asset->pixels);
        F5_PTR_SET(desc.palette, void, font_asset->palette);
        desc.mips = 1;
        desc.flags = font_asset->flags | 0x40000000U;
        F5_PTR_SET(desc.name_ptr, const char, "dbg_fonttex");
        desc.color.b = 0;
        desc.color.g = 0;
        desc.color.r = 0;
        g_boot_texmat_slot_index = tex_desc_relay(&relay, &desc);
        heap_free(font_asset);
        drive_mount_release(drive);
        g_dbg_font_cursor_x = 0x20;
        g_dbg_font_cursor_y = 0x10;
        g_dbg_font_ready = 1;
    }
}

void debug_font_set_cursor(s16 col, s16 row) {
    g_dbg_font_cursor_x = col * 8 + 0x20;
    g_dbg_font_cursor_y = row * 8 + 0x10;
}

void debug_font_putchar(s16 x, s16 y, u8 ch) {
    if (g_dbg_font_char_count < 0x800 && g_dbg_font_ready != 0) {
        g_dbg_font_chars[g_dbg_font_char_count].x = x;
        g_dbg_font_chars[g_dbg_font_char_count].y = y;
        g_dbg_font_chars[g_dbg_font_char_count].ch = ch;
        g_dbg_font_char_count++;
    }
}
