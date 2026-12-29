/* Merged Pure-C TU: overlay/fx/font_atlas (14 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"

#include "bfn_constants.h"

typedef struct {
    /* 0x00 */ u32 pixels;
    /* 0x04 */ u32 aux_pixels;
    /* 0x08 */ u32 mip2_pixels;
    /* 0x0c */ u8 pad_0c[0xc];
    /* 0x18 */ u32 mip6_pixels;
    /* 0x1c */ u8 pad_1c[0x4];
    /* 0x20 */ u32 palette;
    /* 0x24 */ F5_PTR_CELL(char) name_ptr;
    /* 0x28 */ u16 tile_w;
    /* 0x2a */ u16 tile_h;
    /* 0x2c */ s8 mips;
    /* 0x2d */ u8 pad_2d[0x3];
    /* 0x30 */ s32 flags;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ u8 pad_38[0x4];
    /* 0x3c */ s32 jpeg_info_ptr;
} FontTexDesc;

typedef struct {
    /* 0x00 */ u16 offset;
    /* 0x02 */ u8 width;
    /* 0x03 */ u8 height;
    /* 0x04 */ s8 y_offset;
    /* 0x05 */ s8 char_width;
    /* 0x06 */ s8 tex_delta;
    /* 0x07 */ u8 pad7;
} FontGlyphDesc;

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 flags;
    /* 0x24 */ F5_PTR_CELL(FontGlyphDesc) glyphs;
    /* 0x28 */ s32 tex_bytes;
    /* 0x2c */ s16 base_tex;
    /* 0x2e */ s8 char_spacing;
    /* 0x2f */ s8 line_spacing;
} FontAtlasObj;

typedef struct {
    u8 pad0[6];
    u8 tex_delta;
    u8 pad7;
} FontUploadSub;

typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(FontUploadSub) glyphs;
    u8 pad28[4];
    u16 base_tex;
} FontUploadObj;

typedef struct {
    u16 offset;
    u8 width;
    u8 height;
    s8 y_offset;
    u8 pad5[3];
} FontUploadGlyph;

typedef struct {
    u8 pad0[8];
    u32 tex_off;
    u8 padC[0x18];
    F5_PTR_CELL(u8) dl_ptr;
} FontTexInstRec;

typedef struct {
    u16 flags;
    u16 inst_idx;
} FontTexMatSlot;

typedef struct {
    u8 pad0;
    u8 line_height;
    u8 pad2[2];
    s8 y_offset;
    s8 width;
    u8 tile_delta;
    u8 extra_flags;
} FontLayoutGlyph;

typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(FontLayoutGlyph) glyphs;
    u8 pad28[0x4];
    u16 base_tile;
    s8 char_spacing;
    s8 line_spacing;
} FontLayoutCtx;

typedef struct {
    u8 pad0[0x4];
    s16 count;
    u8 pad6[0x3A];
    F5_PTR_CELL(void) out_pos;
    F5_PTR_CELL(s16) out_idx;
} FontLayoutOut;

typedef struct {
    u16 x;
    s16 y;
} FontGlyphPos2s;

typedef struct {
    u8 pad0[5];
    u8 char_width;
    u8 pad6[2];
} FontAdjustGlyph;

typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(FontAdjustGlyph) glyphs;
} FontAdjustObj;

typedef struct {
    u8 b[4];
} TextBoxColor4;

typedef struct {
    u8 pad0[0x28];
    TextBoxColor4 color;
} TextBoxColorView;

typedef struct {
    u8 r, g, b, a;
} TextBoxGradColor4;

typedef struct {
    u8 pad0[0x28];
    TextBoxGradColor4 stops[3];
} TextBoxGradView;

typedef struct {
    u8 pad0[6];
    s16 enabled;
    u32 tiles;
    u32 coords;
    s32 flags;
    u8 pad14[0xC];
    f32 scale_x;
    f32 scale_y;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad2C[0xC];
    s8 shadow_dx;
    s8 shadow_dy;
    u8 shadow_alpha;
    u8 pad3B;
    s16 glyph_cap;
    u8 pad3E[2];
    u32 coord_buf;
    u32 tile_buf;
} TextBoxObj;

typedef struct {
    u8 pad0[0x20];
    f32 scale_x;
    f32 scale_y;
} TextBoxScaleView;

typedef struct {
    u8 pad0[0x8];
    s16 w;
    s16 h;
} FontDisplayCfg;

typedef struct {
    u8 pad0[0xA];
    s16 height;
} FontDisplayHeightView;

typedef struct {
    u8 pad0[4];
    s8 glyph_valid;
    s8 char_advance;
    u8 tile_delta;
    u8 pad7;
} FontTileGlyph;

typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(FontTileGlyph) glyphs;
    u8 pad28[4];
    u16 tile_base;
    u8 pad2e[2];
} FontTileLookupCtx;

typedef struct {
    u8 pad0[4];
    s8 y_offset;
    u8 pad5;
    u8 tex_delta;
    u8 pad7;
} FontCharTileGlyph;

typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(FontCharTileGlyph) glyphs;
    u8 pad28[4];
    u16 base_tex;
} FontCharTileCtx;

typedef struct {
    u8 pad0[4];
    s8 y_offset;
    u8 pad5[3];
} FontHasCharGlyph;

typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(FontHasCharGlyph) glyphs;
} FontHasCharCtx;

typedef struct {
    u8 pad0[0x14];
    f32 pos_x;
    f32 pos_y;
} TextBoxPosView;

extern char k_str_fonts_sd[];
extern char k_str_sd2_d3[];
extern u32 texmat_table;
extern u32 inst_rec_tbl;
extern FontDisplayCfg g_display_cfg;

extern void mem_zero_dcache(void *, s32);
extern s32 sprintf(char *, char *, ...);
extern void c_memcpy(void *, void *, s32);
extern char *name_table_entry_walk(void *, char *);
extern s32 tex_desc_relay(void *, FontTexDesc *);
extern void heap_free(void *);
extern s32 texture_upload_mip_levels_swizzled(s32, s32, u8, u8, s32, F5Ptr32 *, u8 *);
extern s32 dl_timg_texture_load_commands_emit(void *, void *, s32, s32, s32, s16 *, s32 *, s32, F5Ptr32 *);
extern s32 strlen(u8 *);

extern void *heap_alloc(u32, u16);
extern u32 asset_load_file(s32, u16);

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
            tex_desc.pixels = (u32)(raw_data + (glyph->offset + 0x80A));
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

s32 font_atlas_upload_vram(FontUploadObj *atlas, s32 vram_dst) {

    s16 mip_level;
    F5Ptr32 pixel_ptr;
    s32 tex_off;
    F5Ptr32 dl_tail_ptr;
    u8 *raw_data;
    u16 glyph_idx;

    raw_data = asset_load_file(atlas, 0);
    for (glyph_idx = 0; glyph_idx < 0x100; glyph_idx++) {
        FontUploadGlyph *entry = (FontUploadGlyph *)(raw_data + glyph_idx * 8);
        if (entry->y_offset != -1) {
            FontTexInstRec *inst_rec;
            FontUploadSub *sub = &F5_PTR_GET(atlas->glyphs, FontUploadSub)[glyph_idx];
            pixel_ptr = (F5Ptr32)(u32)(raw_data + (entry->offset + 0x80A));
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

f32 font_atlas_layout_string(u8 *text, f32 x_frac, f32 y_frac, FontLayoutCtx *atlas, FontLayoutOut *out_box, s32 layout_flags) {
    FontLayoutGlyph *glyphs;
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
    FontLayoutGlyph *glyph;

    glyphs = F5_PTR_GET(atlas->glyphs, FontLayoutGlyph);
    out_tiles = F5_PTR_GET(out_box->out_idx, s16);
    out_positions = F5_PTR_GET(out_box->out_pos, FontGlyphPos2s);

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
                cur_y += (f32)(glyphs[0x101].line_height + atlas->line_spacing);
            }
        } else {
            glyph = &glyphs[ch];
            if (glyph->y_offset != -1) {
                out_tiles[glyph_count] = glyph->tile_delta + atlas->base_tile;
                if (layout_flags & 0x20) {
                    out_positions[glyph_count].x = (s16)(s32)(cur_x + (f32)(atlas->char_spacing - glyph->width) * 0.5f);
                } else {
                    out_positions[glyph_count].x = (s16)(s32)cur_x;
                }
                {
                    FontLayoutGlyph *glyph_y = &glyphs[ch];
                    out_positions[glyph_count].y = (s16)(s32)(cur_y - (f32)glyph_y->y_offset);
                }
                glyph_count++;
            }
            {
                s32 spacing = atlas->char_spacing;
                f32 next_x;
                if (!(layout_flags & 0x20)) {
                    FontLayoutGlyph *glyph_w = &glyphs[ch];
                    next_x = cur_x + (f32)(glyph_w->width + spacing);
                } else {
                    next_x = cur_x + (f32)spacing;
                }
                cur_x = next_x;
            }
        }
    }

    out_box->count = glyph_count;
    return cur_x;
}

void font_atlas_adjust_glyph_y(FontAdjustObj *atlas, u8 *adjust_pairs) {
    while (*adjust_pairs != 0) {
        FontAdjustGlyph *entry = &F5_PTR_GET(atlas->glyphs, FontAdjustGlyph)[*adjust_pairs];
        u8 cur = entry->char_width;
        u8 delta = adjust_pairs[1];
        adjust_pairs += 2;
        entry->char_width = (u8)(cur + delta);
    }
}

void text_box_set_color(TextBoxColorView *text_box, TextBoxColor4 *rgba) {
    text_box->color = *rgba;
}

static inline u8 clamp_u8(u32 value) {
    if (value > 255) {
        value = 255;
    }
    return value;
}

void text_box_set_gradient_colors(TextBoxGradView *text_box, TextBoxGradColor4 *stops) {
    text_box->stops[0].r = clamp_u8(stops[0].r);
    text_box->stops[0].g = clamp_u8(stops[0].g);
    text_box->stops[0].b = clamp_u8(stops[0].b);
    text_box->stops[1].r = clamp_u8(stops[1].r);
    text_box->stops[1].g = clamp_u8(stops[1].g);
    text_box->stops[1].b = clamp_u8(stops[1].b);
    text_box->stops[2].r = clamp_u8(stops[2].r);
    text_box->stops[2].g = clamp_u8(stops[2].g);
    text_box->stops[2].b = clamp_u8(stops[2].b);
}

void font_atlas_set_spacing(FontAtlasObj *atlas, s8 char_spacing, s8 line_spacing) {
    atlas->char_spacing = char_spacing;
    atlas->line_spacing = line_spacing;
}

TextBoxObj *text_box_create(s32 max_glyphs, u8 has_shadow, s32 shadow_dx, s32 shadow_dy) {

    u32 coord_buf_addr;
    s32 alloc_size;
    u32 tile_buf_addr;
    TextBoxObj *text_box;

    alloc_size = (max_glyphs * 6) + sizeof(TextBoxObj);
    text_box = (TextBoxObj *)heap_alloc(alloc_size, 0U);
    mem_zero_dcache(text_box, alloc_size);
    coord_buf_addr = (u32)(text_box + 1);
    text_box->glyph_cap = (s16)max_glyphs;
    tile_buf_addr = coord_buf_addr + (max_glyphs * 4);
    text_box->coord_buf = coord_buf_addr;
    text_box->tile_buf = tile_buf_addr;
    text_box->enabled = 1;
    text_box->tiles = tile_buf_addr;
    text_box->coords = coord_buf_addr;
    text_box->flags = 0x51;
    text_box->r = 0xFF;
    text_box->g = 0xFF;
    text_box->b = 0xFF;
    text_box->a = 0xFF;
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

void text_box_set_scale(TextBoxScaleView *text_box, f32 scale_x, f32 scale_y) {
    text_box->scale_x = (f32)((scale_x * (f32)(s16)((FontDisplayCfg *)&g_display_cfg)->w) / 320.0f);
    text_box->scale_y = (f32)((scale_y * (f32)((FontDisplayHeightView *)&g_display_cfg)->height) / 224.0f);
}

s8 font_atlas_get_char_width(FontAtlasObj *atlas, u8 ch) {
    FontGlyphDesc *glyph = &F5_PTR_GET(atlas->glyphs, FontGlyphDesc)[ch];
    if (glyph->y_offset != -1) {
        return glyph->char_width;
    }
    return 0;
}

s32 font_atlas_get_tile_width(FontTileLookupCtx *atlas, u16 tile_id) {
    u32 glyph_idx;

    for (glyph_idx = 0; glyph_idx < 0x100; glyph_idx++) {
        FontTileGlyph *glyph = &F5_PTR_GET(atlas->glyphs, FontTileGlyph)[glyph_idx];
        if (glyph->glyph_valid != -1 && (glyph->tile_delta + atlas->tile_base) == tile_id) {
            return glyph->char_advance;
        }
    }
    return 0;
}

u16 font_atlas_get_char_tile_id(FontCharTileCtx *atlas, u8 ch) {
    FontCharTileGlyph *glyph = &F5_PTR_GET(atlas->glyphs, FontCharTileGlyph)[ch];
    if (glyph->y_offset != -1) {
        return glyph->tex_delta + atlas->base_tex;
    }
    return atlas->base_tex;
}

s32 font_atlas_has_char(FontHasCharCtx *atlas, u8 ch) {
    FontHasCharGlyph *glyph = &F5_PTR_GET(atlas->glyphs, FontHasCharGlyph)[ch];
    return glyph->y_offset != -1;
}

void text_box_set_pos(TextBoxPosView *text_box, f32 x_frac, f32 y_frac) {
    text_box->pos_x = (x_frac - 0.5f) * 512.0f;
    text_box->pos_y = (y_frac - 0.5f) * 224.0f;
}
