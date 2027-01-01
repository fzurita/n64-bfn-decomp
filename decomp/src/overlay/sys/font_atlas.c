/* Merged Pure-C TU: overlay/sys/font_atlas (14 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "ovl_types.h"
#include "bfn_constants.h"
#include "bfn_funcs.h"

typedef struct {
    /* 0x00 */ u32 pixels;
    /* 0x04 */ u32 aux_pixels;
    /* 0x08 */ u32 mip_pixels[5];
    /* 0x1C */ u8 pad_1c[0x4];
    /* 0x20 */ u32 palette;
    /* 0x24 */ F5_PTR_CELL(char) name_ptr;
    /* 0x28 */ u16 tile_w;
    /* 0x2A */ u16 tile_h;
    /* 0x2C */ s8 mips;
    /* 0x30 */ s32 flags;
    /* 0x34 */ u8 pad_34[0x8];
    /* 0x3C */ s32 jpeg_info_ptr;
} FontTexDesc;

typedef struct {
    /* 0x00 */ union {
        u16 offset;
        struct {
            u8 low_byte;
            u8 line_height;
        } hdr;
    } u;
    /* 0x02 */ u8 width;
    /* 0x03 */ u8 height;
    /* 0x04 */ s8 y_offset;
    /* 0x05 */ s8 char_width;
    /* 0x06 */ u8 tex_delta;
    /* 0x07 */ u8 extra_flags;
} FontGlyphDesc;

typedef struct {
    /* 0x00 */ char name[0x20];
    /* 0x20 */ s32 flags;
    /* 0x24 */ F5_PTR_CELL(FontGlyphDesc) glyphs;
    /* 0x28 */ s32 tex_bytes;
    /* 0x2C */ u16 base_tex;
    /* 0x2E */ s8 char_spacing;
    /* 0x2F */ s8 line_spacing;
} FontAtlasObj;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u32 tex_off;
    /* 0x0C */ u8 pad_0c[0x18];
    /* 0x24 */ F5_PTR_CELL(u8) dl_ptr;
} FontTexInstRec;

typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 inst_idx;
} FontTexMatSlot;

typedef struct {
    /* 0x00 */ u16 x;
    /* 0x02 */ s16 y;
} FontGlyphPos2s;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 glyph_count;
    /* 0x06 */ s16 enabled;
    /* 0x08 */ F5_PTR_CELL(s16) tiles;
    /* 0x0C */ F5_PTR_CELL(FontGlyphPos2s) coords;
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 pos_x;
    /* 0x18 */ f32 pos_y;
    /* 0x1C */ u8 pad_1c[0x4];
    /* 0x20 */ f32 scale_x;
    /* 0x24 */ f32 scale_y;
    /* 0x28 */ ColorRGBA colors[3];
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ s8 shadow_dx;
    /* 0x39 */ s8 shadow_dy;
    /* 0x3A */ u8 shadow_alpha;
    /* 0x3C */ s16 glyph_cap;
    /* 0x40 */ F5_PTR_CELL(FontGlyphPos2s) coord_buf;
    /* 0x44 */ F5_PTR_CELL(s16) tile_buf;
} TextBoxObj;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s16 w;
    /* 0x0A */ s16 h;
} FontDisplayCfg;

extern char *name_table_entry_walk(void *, char *);
extern void *heap_alloc(u32, u16);
extern void mem_zero_dcache(void *, s32);
extern void c_memcpy(void *, void *, s32);
extern s32 tex_desc_relay(void *, FontTexDesc *);
extern void heap_free(void *);
extern F5_RET_ABI(void *, u32) asset_load_file(F5_RET_ABI(const char *, s32), F5_RET_ABI(u32, u16));
extern char k_str_fonts_sd[];
extern char k_str_sd2_d3[];
extern u32 texmat_table;
extern u32 inst_rec_tbl;
extern FontDisplayCfg g_display_cfg;

extern s32 sprintf(char *, char *, ...);
extern s32 texture_upload_mip_levels_swizzled(F5_RET_ABI(u32, s32), s32, F5_RET_ABI(u32, u8), F5_RET_ABI(u32, u8), s32, F5Ptr32 *, u8 *);
extern s32 dl_timg_texture_load_commands_emit(void *, void *, s32, s32, s32, s16 *, s32 *, s32, F5Ptr32 *);
extern s32 strlen(u8 *);


FontAtlasObj *font_atlas_load(char *name, u8 lang, s32 flags) {

    char name_buf[0x40];
    FontTexDesc tex_desc;
    u8 tex_ctx[0x40];
    FontAtlasObj *atlas;
    u8 *raw_data;
    s32 base_tex;
    u16 glyph_idx;

    atlas = (FontAtlasObj *)heap_alloc(0x30, 0);
    mem_zero_dcache(atlas, 0x30);
    mem_zero_dcache(tex_ctx, 0x14);
    mem_zero_dcache(&tex_desc, 0x38);
    F5_PTR_SET(atlas->glyphs, FontGlyphDesc, (FontGlyphDesc *)heap_alloc(0x80A, 0));
    sprintf(name_buf, k_str_fonts_sd, name, lang);
    raw_data = asset_load_file(name_buf, 0);
    c_memcpy(F5_PTR_GET(atlas->glyphs, FontGlyphDesc), raw_data, 0x80A);
    base_tex = 0xFFFF;
    name_table_entry_walk(atlas, name_buf);
    atlas->flags = flags;
    tex_desc.flags = 0x20000104;
    tex_desc.mips = 1;
    F5_PTR_SET(tex_desc.name_ptr, char, name_buf);
    if (flags & 1) {
        tex_desc.flags = 0x20020104;
    }
    for (glyph_idx = 0; glyph_idx < 0x100; glyph_idx++) {
        FontGlyphDesc *glyph = &F5_PTR_GET(atlas->glyphs, FontGlyphDesc)[glyph_idx];
        if (glyph->y_offset != -1) {
            s32 tex_id;
            sprintf(name_buf, k_str_sd2_d3, name, lang, glyph_idx);
            tex_desc.tile_w = glyph->width;
            tex_desc.tile_h = glyph->height;
            tex_desc.pixels = (u32)(raw_data + (glyph->u.offset + 0x80A));
            tex_id = tex_desc_relay(tex_ctx, &tex_desc);
            atlas->tex_bytes += (((glyph->width + 7) & 0xFFF8) * glyph->height) >> 1;
            if (base_tex == INVALID_IDX_U16) {
                base_tex = tex_id;
                glyph->tex_delta = 0;
            } else {
                glyph->tex_delta = tex_id - base_tex;
            }
        }
    }
    atlas->base_tex = base_tex;
    heap_free(raw_data);
    return atlas;
}

s32 font_atlas_upload_vram(FontAtlasObj *atlas, s32 vram_dst) {

    s16 mip_level;
    F5Ptr32 pixel_ptr;
    s32 tex_off;
    F5Ptr32 dl_tail_ptr;
    u8 *raw_data;
    u16 glyph_idx;

    raw_data = asset_load_file(atlas, 0);
    for (glyph_idx = 0; glyph_idx < 0x100; glyph_idx++) {
        FontGlyphDesc *entry = (FontGlyphDesc *)(raw_data + glyph_idx * 8);
        if (entry->y_offset != -1) {
            FontTexInstRec *inst_rec;
            FontGlyphDesc *sub = &F5_PTR_GET(atlas->glyphs, FontGlyphDesc)[glyph_idx];
            pixel_ptr = (F5Ptr32)(u32)(raw_data + (entry->u.offset + 0x80A));
            inst_rec = &((FontTexInstRec *)inst_rec_tbl)[((FontTexMatSlot *)texmat_table)[(u16)(sub->tex_delta + atlas->base_tex)].inst_idx];
            inst_rec->tex_off = vram_dst;
            vram_dst = texture_upload_mip_levels_swizzled(vram_dst, 4, entry->width, entry->height, 1, &pixel_ptr, 0);
            if (F5_PTR_GET(inst_rec->dl_ptr, u8) != NULL) {
                u8 *dl_buf = F5_PTR_GET(inst_rec->dl_ptr, u8);
                dl_tail_ptr = (F5Ptr32)(u32)(dl_buf + 0xF8);
                mip_level = 0;
                tex_off = inst_rec->tex_off;
                dl_timg_texture_load_commands_emit(dl_buf, inst_rec, 0, 0, 1, &mip_level, &tex_off, 0, &dl_tail_ptr);
            }
        }
    }
    heap_free(raw_data);
    return vram_dst;
}

f32 font_atlas_layout_string(u8 *text, f32 x_frac, f32 y_frac, FontAtlasObj *atlas, TextBoxObj *out_box, s32 layout_flags) {
    FontGlyphDesc *glyphs;
    s16 *out_tiles;
    FontGlyphPos2s *out_positions;
    f32 cur_x;
    f32 cur_y;
    f32 line_base_x;
    s32 glyph_count;
    f32 line_width;
    s32 line_start;
    s32 text_len;
    s32 char_idx;
    u8 ch;
    s16 align_shift;
    FontGlyphDesc *glyph;

    glyphs = F5_PTR_GET(atlas->glyphs, FontGlyphDesc);
    out_tiles = F5_PTR_GET(out_box->tile_buf, s16);
    out_positions = F5_PTR_GET(out_box->coord_buf, FontGlyphPos2s);

    if (!(layout_flags & 0x10)) {
        cur_x = (x_frac - 0.5f) * 512.0f;
        cur_y = (y_frac - 0.5f) * 224.0f;
    } else {
        cur_x = 0.0f;
        cur_y = 0.0f;
    }

    glyph_count = 0;
    line_start = 0;
    line_base_x = cur_x;
    text_len = strlen(text);
    for (char_idx = 0; char_idx <= text_len; char_idx++) {
        ch = text[char_idx];
        if (ch == '\n' || ch == '\0') {
            if (layout_flags & 5) {
                line_width = cur_x - line_base_x;
                if (layout_flags & 1) {
                    align_shift = (s16)(line_width * 0.5f);
                } else {
                    align_shift = (s16)line_width;
                }
                {
                    s32 k;
                    for (k = line_start; k < glyph_count; k++) {
                        out_positions[k].x -= align_shift;
                    }
                }
            }
            line_start = glyph_count;
            if (ch != '\0') {
                cur_x = line_base_x;
                cur_y += (f32)(glyphs[0x101].u.hdr.line_height + atlas->line_spacing);
            }
        } else {
            glyph = &glyphs[ch];
            if (glyph->y_offset != -1) {
                out_tiles[glyph_count] = glyph->tex_delta + atlas->base_tex;
                if (layout_flags & 0x20) {
                    out_positions[glyph_count].x = (s16)(s32)(cur_x + (f32)(atlas->char_spacing - glyph->char_width) * 0.5f);
                } else {
                    out_positions[glyph_count].x = (s16)(s32)cur_x;
                }
                {
                    FontGlyphDesc *glyph_y = &glyphs[ch];
                    out_positions[glyph_count].y = (s16)(s32)(cur_y - (f32)glyph_y->y_offset);
                }
                glyph_count++;
            }
            {
                s32 spacing = atlas->char_spacing;
                f32 next_x;
                if (!(layout_flags & 0x20)) {
                    FontGlyphDesc *glyph_w = &glyphs[ch];
                    next_x = cur_x + (f32)(glyph_w->char_width + spacing);
                } else {
                    next_x = cur_x + (f32)spacing;
                }
                cur_x = next_x;
            }
        }
    }

    out_box->glyph_count = glyph_count;
    return cur_x;
}

void font_atlas_adjust_glyph_y(FontAtlasObj *atlas, u8 *adjust_pairs) {
    while (*adjust_pairs != 0) {
        FontGlyphDesc *entry = &F5_PTR_GET(atlas->glyphs, FontGlyphDesc)[*adjust_pairs];
        u8 cur = (u8)entry->char_width;
        u8 delta = adjust_pairs[1];
        adjust_pairs += 2;
        entry->char_width = (s8)(u8)(cur + delta);
    }
}

void text_box_set_color(TextBoxObj *text_box, ColorRGBA *rgba) {
    text_box->colors[0] = *rgba;
}

static inline u8 clamp_u8(u32 value) {
    if (value > 255) {
        value = 255;
    }
    return value;
}

void text_box_set_gradient_colors(TextBoxObj *text_box, ColorRGBA *stops) {
    text_box->colors[0].r = clamp_u8(stops[0].r);
    text_box->colors[0].g = clamp_u8(stops[0].g);
    text_box->colors[0].b = clamp_u8(stops[0].b);
    text_box->colors[1].r = clamp_u8(stops[1].r);
    text_box->colors[1].g = clamp_u8(stops[1].g);
    text_box->colors[1].b = clamp_u8(stops[1].b);
    text_box->colors[2].r = clamp_u8(stops[2].r);
    text_box->colors[2].g = clamp_u8(stops[2].g);
    text_box->colors[2].b = clamp_u8(stops[2].b);
}

void font_atlas_set_spacing(FontAtlasObj *atlas, s8 char_spacing, s8 line_spacing) {
    atlas->char_spacing = char_spacing;
    atlas->line_spacing = line_spacing;
}

TextBoxObj *text_box_create(s32 max_glyphs, u8 has_shadow, s32 shadow_dx, s32 shadow_dy) {

    FontGlyphPos2s *coord_buf_ptr;
    s32 alloc_size;
    s16 *tile_buf_ptr;
    TextBoxObj *text_box;

    alloc_size = (max_glyphs * 6) + sizeof(TextBoxObj);
    text_box = (TextBoxObj *)heap_alloc(alloc_size, 0U);
    mem_zero_dcache(text_box, alloc_size);
    coord_buf_ptr = (FontGlyphPos2s *)(text_box + 1);
    text_box->glyph_cap = (s16)max_glyphs;
    tile_buf_ptr = (s16 *)((u8 *)coord_buf_ptr + (max_glyphs * 4));
    F5_PTR_SET(text_box->coord_buf, FontGlyphPos2s, coord_buf_ptr);
    F5_PTR_SET(text_box->tile_buf, s16, tile_buf_ptr);
    text_box->enabled = 1;
    F5_PTR_SET(text_box->tiles, s16, tile_buf_ptr);
    F5_PTR_SET(text_box->coords, FontGlyphPos2s, coord_buf_ptr);
    text_box->flags = 0x51;
    text_box->colors[0].r = 0xFF;
    text_box->colors[0].g = 0xFF;
    text_box->colors[0].b = 0xFF;
    text_box->colors[0].a = 0xFF;
    text_box->scale_y = 1.0f;
    text_box->scale_x = 1.0f;
    if (has_shadow & 0xFF) {
        text_box->flags = 0x291;
        text_box->shadow_dx = (s8)shadow_dx;
        text_box->shadow_dy = (s8)shadow_dy;
        text_box->shadow_alpha = 0xBE;
    }
    return text_box;
}

void text_box_set_scale(TextBoxObj *text_box, f32 scale_x, f32 scale_y) {
    text_box->scale_x = (f32)((scale_x * (f32)g_display_cfg.w) / 320.0f);
    text_box->scale_y = (f32)((scale_y * (f32)g_display_cfg.h) / 224.0f);
}

s8 font_atlas_get_char_width(FontAtlasObj *atlas, u8 ch) {
    FontGlyphDesc *glyph = &F5_PTR_GET(atlas->glyphs, FontGlyphDesc)[ch];
    if (glyph->y_offset != -1) {
        return glyph->char_width;
    }
    return 0;
}

s32 font_atlas_get_tile_width(FontAtlasObj *atlas, u16 tile_id) {
    u32 glyph_idx;

    for (glyph_idx = 0; glyph_idx < 0x100; glyph_idx++) {
        FontGlyphDesc *glyph = &F5_PTR_GET(atlas->glyphs, FontGlyphDesc)[glyph_idx];
        if (glyph->y_offset != -1 && (glyph->tex_delta + atlas->base_tex) == tile_id) {
            return glyph->char_width;
        }
    }
    return 0;
}

u16 font_atlas_get_char_tile_id(FontAtlasObj *atlas, u8 ch) {
    FontGlyphDesc *glyph = &F5_PTR_GET(atlas->glyphs, FontGlyphDesc)[ch];
    if (glyph->y_offset != -1) {
        return glyph->tex_delta + atlas->base_tex;
    }
    return atlas->base_tex;
}

s32 font_atlas_has_char(FontAtlasObj *atlas, u8 ch) {
    FontGlyphDesc *glyph = &F5_PTR_GET(atlas->glyphs, FontGlyphDesc)[ch];
    return glyph->y_offset != -1;
}

void text_box_set_pos(TextBoxObj *text_box, f32 x_frac, f32 y_frac) {
    text_box->pos_x = (x_frac - 0.5f) * 512.0f;
    text_box->pos_y = (y_frac - 0.5f) * 224.0f;
}
