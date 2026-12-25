/* Merged Pure-C TU: overlay/sys/font_mgr (21 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"

typedef s16 (*FontIndentCb)(s16);

typedef struct {
    s16 x;
    s16 y;
} Vec2s;

typedef struct {
    u8 pad0[4];
    u16 glyph_count;
    u16 pad6;
    F5_PTR_CELL(u16) glyph_tiles;
    F5_PTR_CELL(Vec2s) glyph_pos;
    s32 flags;
    f32 pos_x;
    f32 pos_y;
    s32 pad1C;
    f32 scale_x;
    f32 scale_y;
    u8 pad28[0x14];
} FontTextSlotScale;

typedef struct {
    u8 pad0[4];
    u8 line_height;
    u8 pad5[0xB];
    F5_PTR_CELL(Vec2s) slot_origins;
    F5_PTR_CELL(FontTextSlotScale) slots;
    u8 pad18[0x14];
    F5_PTR_CELL(void) atlas;
} FontBankScale;

typedef struct {
    u8 pad0[4];
    s8 y_offset;    /* 0x04 */
    u8 pad5[3];
} FontGlyphInfo;

typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(FontGlyphInfo) glyphs; /* 0x24 */
    u8 pad28[6];
    s8 char_spacing;    /* 0x2E */
    s8 line_spacing;    /* 0x2F */
} FontAtlasData;

typedef struct {
    u8 pad0[4];
    u8 line_height;     /* 0x04 */
    u8 pad5[0x1F];
    F5_PTR_CELL(s16) tab_stops;      /* 0x24 */
    s16 tab_count;      /* 0x28 */
    u8 pad2A[2];
    F5_PTR_CELL(FontAtlasData) atlas; /* 0x2C */
} FontBankLayout;

typedef struct {
    s16 x;
    s16 y;
} FontCharPos;

typedef struct {
    u8 pad0[4];
    s16 glyph_count;        /* 0x04 */
    u8 pad6[2];
    F5_PTR_CELL(u16) glyph_tiles;    /* 0x08 */
    F5_PTR_CELL(FontCharPos) glyph_pos; /* 0x0C */
    u8 pad10[4];
    f32 pos_x;              /* 0x14 */
    f32 pos_y;              /* 0x18 */
} FontTextLayout;

typedef struct {
    u8 pad0[4];
    u16 glyph_count;
    u16 pad6;
    F5_PTR_CELL(u16) glyph_tiles;
    F5_PTR_CELL(Vec2s) glyph_pos;
    u32 flags;
    u8 pad14[0x28];
} TextSlot;

typedef struct {
    u8 pad0[8];
    u32 active_mask;
    F5_PTR_CELL(Vec2s) pos_pool;
    F5_PTR_CELL(Vec2s) slot_origins;
    F5_PTR_CELL(TextSlot) slots;
    F5_PTR_CELL(void) layer_list;
    F5_PTR_CELL(u16) glyph_pool;
    u16 max_chars;
} TextMgr;

typedef struct {
    u8 active_slot;
    s8 fade_dir;
    u16 pad2;
    f32 fade_alpha;
    u8 bank_idx;
    u8 slot_base;
    s16 pos_x;
    s16 pos_y;
    u8 fade_speed;
    u8 padF;
    F5_PTR_CELL(void) cur_str;
    F5_PTR_CELL(void) layer_list;
} FadeText;

typedef struct {
    s32 next_link;
    u16 glyph_count;
    s16 enabled;
    F5_PTR_CELL(void) glyph_tiles;
    F5_PTR_CELL(void) glyph_pos;
    s32 flags;
    u8 pad14[0x17];
    u8 alpha;
    u8 pad2C[0x10];
} FontTextEntry;

typedef struct {
    s32 name_ptr;
    u8 line_height;
    s8 char_spacing;
    s8 line_spacing;
    u8 pad7;
    s32 active_mask;
    F5_PTR_CELL(void) pos_pool;
    F5_PTR_CELL(void) slot_origins;
    F5_PTR_CELL(FontTextEntry) slots;
    F5_PTR_CELL(void) layer_list;
    F5_PTR_CELL(void) glyph_pool;
    u16 max_chars;
    u8 slot_count;
    u8 pad23;
    F5_PTR_CELL(s16) tab_stops;
    u8 pad28[4];
    u32 atlas;
} FontBank;

typedef struct {
    u8 active_slot;
    s8 fade_dir;
    u8 pad2[2];
    f32 fade_alpha;
    u8 bank_idx;
    u8 slot_base;
    u8 padA[4];
    u8 fade_speed;
} FadeTextUpdate;

typedef struct {
    s32 next_link;
    s16 glyph_count;
    s16 enabled;
    s32 glyph_tiles;
    s32 glyph_pos;
    s32 flags;
    u8 pad14[0xC];
    f32 scale_x;
    f32 scale_y;
    u8 pad28[0x14];
} FontTextEntryInit;

typedef struct {
    s32 name_ptr;
    u8 lang_id;
    s8 char_spacing;
    s8 line_spacing;
    u8 pad7;
    s32 active_mask;
    F5_PTR_CELL(void) pos_pool;
    F5_PTR_CELL(void) slot_origins;
    F5_PTR_CELL(FontTextEntryInit) slots;
    u32 layer_list;
    F5_PTR_CELL(void) glyph_pool;
    u16 max_chars;
    u8 slot_count;
    u8 pad23;
    s32 tab_stops;
    u8 pad28[4];
    u32 atlas;
} FontBankInit;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} ColorRGBA;

typedef struct {
    u8 pad0[0x10];
    u32 flags;
    u8 pad14[0x18];
    ColorRGBA palette[4];
} FontTextColorEntry;

typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(FontTextColorEntry) slots;
} FontBankColor;

typedef struct {
    u8 r, g, b, a;
} Color4;

typedef struct {
    u8 pad0[0x10];
    s32 flags;
    u8 pad14[0x20];
    Color4 shadow_color;
    s8 shadow_dx;
    s8 shadow_dy;
    u8 shadow_alpha;
    u8 pad3B;
} FontTextShadowEntry;

typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(FontTextShadowEntry) slots;
    u8 pad18[0xA];
    u8 slot_count;
} FontBankShadow;

typedef struct {
    s16 x;
    s16 y;
} Pair16;

typedef struct {
    s32 next_link;
    u16 glyph_count;
    s16 enabled;
    F5_PTR_CELL(void) glyph_tiles;
    F5_PTR_CELL(void) glyph_pos;
    s32 flags;
    u8 pad14[0xC];
    f32 scale_x;
    f32 scale_y;
    u8 pad28[0x14];
} FontTextSetEntry;

typedef struct {
    s32 name_ptr;
    u8 line_height;
    s8 char_spacing;
    s8 line_spacing;
    u8 pad7;
    s32 active_mask;
    F5_PTR_CELL(void) pos_pool;
    F5_PTR_CELL(Pair16) slot_origins;
    F5_PTR_CELL(FontTextSetEntry) slots;
    F5_PTR_CELL(void) layer_list;
    F5_PTR_CELL(void) glyph_pool;
    u16 max_chars;
    u8 slot_count;
    u8 pad23;
    s32 tab_stops;
    u8 pad28[4];
    u32 atlas;
} FontBankSet;

typedef struct {
    u8 pad0[4];
    u16 glyph_count;
    u8 pad6[6];
    F5_PTR_CELL(u16) glyph_coords;
    u8 pad10[0x14];
    f32 scale_y;
    u8 pad28[0x14];
} FontTextHeightEntry;

typedef struct {
    u8 pad0[4];
    u8 line_height;
    u8 pad5[0xF];
    F5_PTR_CELL(FontTextHeightEntry) slots;
} FontBankHeight;

typedef struct {
    s32 item_id;
    u8 priority;
    u8 visible;
    u16 pad6;
} UiLayerEntry;

typedef struct {
    F5_PTR_CELL(UiLayerEntry) entries;
    u16 count;
    u16 capacity;
} UiLayerList;

typedef struct UiLayerDrawObj {
    F5_PTR_CELL(struct UiLayerDrawObj) next;
    u16 glyph_count;
    u16 enabled;
    u8 pad8[8];
    u32 flags;
    u8 pad14[0x17];
    u8 alpha;
} UiLayerDrawObj;

typedef struct {
    F5_PTR_CELL(UiLayerDrawObj) obj;
    u8 priority;
    u8 visible;
    u16 pad6;
} UiLayerDrawItem;

typedef struct {
    F5_PTR_CELL(UiLayerDrawItem) items;
    u16 count;
} UiLayerDrawList;

extern s16 g_font_align_width;
extern s16 g_font_wrap_width;
extern u8 g_is_low_ram_4mb;

extern F5_RET_ABI(s8, s32) font_atlas_get_char_width(FontAtlasData *, u8);
extern F5_RET_ABI(u16, s32) font_atlas_get_char_tile_id(FontAtlasData *, u8);
extern void mem_zero_dcache(void *, s32);
extern s32 font_atlas_load(s32, u8, s32);
extern void font_atlas_set_spacing(s32, s8, s8);
void font_fadetext_update(FadeTextUpdate *fade_text, f32 alpha_scale, f32 dt);
void ui_layer_list_insert_sorted(UiLayerList *list, s32 item_id, u8 priority);
void ui_layer_list_set_visible(UiLayerList *list, s32 item_id, u8 visible);

extern u8 g_font_banks[];
extern s32 font_atlas_get_tile_width(void *, u16);
extern u16 g_font_layout_flags;
extern F5_FPTR_CELL(FontIndentCb) g_font_indent_cb;
extern void *heap_alloc(u32, u16);
extern void heap_free(void *);

f32 font_slot_set_centered_scale(u16 bank_idx, u16 slot_idx, f32 target_scale) {

    s32 i;
    f32 min_x = 10000.0f;
    f32 max_y = -10000.0f;
    f32 min_y = 10000.0f;
    f32 max_x = -10000.0f;
    FontBankScale *bank = F5_PTR_IDX_LOAD(g_font_banks, bank_idx, FontBankScale);
    FontTextSlotScale *slot = &F5_PTR_GET(bank->slots, FontTextSlotScale)[slot_idx];
    f32 half_w;
    f32 inv_scale;
    f32 dy;

    for (i = 0; i < slot->glyph_count; i++) {
        s32 glyph_w = font_atlas_get_tile_width(F5_PTR_GET(F5_PTR_IDX_LOAD(g_font_banks, bank_idx, FontBankScale)->atlas, void), F5_PTR_GET(slot->glyph_tiles, u16)[i]);
        s16 x = F5_PTR_GET(slot->glyph_pos, Vec2s)[i].x;
        s16 y = F5_PTR_GET(slot->glyph_pos, Vec2s)[i].y;
        f32 x1 = x + glyph_w;
        f32 y1 = y + F5_PTR_IDX_LOAD(g_font_banks, bank_idx, FontBankScale)->line_height;

        if (x1 > max_x) {
            max_x = x1;
        }
        if ((f32)x < min_x) {
            min_x = (f32)x;
        }
        if (y1 > max_y) {
            max_y = y1;
        }
        if ((f32)y < min_y) {
            min_y = (f32)y;
        }
    }
    inv_scale = 1.0f - target_scale;
    half_w = (max_x - min_x) * 0.5f;
    dy = inv_scale * (max_y - min_y);
    slot->scale_x = target_scale;
    slot->scale_y = target_scale;
    slot->pos_x = (f32)F5_PTR_GET(bank->slot_origins, Vec2s)[slot_idx].x + inv_scale * (half_w + min_x);
    dy = dy * 0.5f;
    slot->pos_y = (f32)F5_PTR_GET(bank->slot_origins, Vec2s)[slot_idx].y + dy;
    return dy;
}

void font_layout_string(u16 bank_idx, FontTextLayout *out_layout, s32 max_chars, u8 *text, f32 pos_x, f32 pos_y) {

    FontBankLayout *bank = F5_PTR_IDX_LOAD(g_font_banks, bank_idx, FontBankLayout);
    s32 cur_x;
    s32 cur_y;
    s32 count;
    s32 tab_idx;
    s32 str_idx;
    u16 *glyph_arr;
    s32 color_idx;
    FontCharPos *pos_arr;
    FontCharPos *pos_cur;

    if (g_font_layout_flags & 8) {
        cur_x = F5_FPTR_GET(g_font_indent_cb, FontIndentCb)(0);
    } else {
        cur_x = 0;
    }

    tab_idx = 0;
    cur_y = 0;
    count = 0;
    str_idx = 0;
    glyph_arr = F5_PTR_GET(out_layout->glyph_tiles, u16);
    color_idx = 0;
    pos_arr = F5_PTR_GET(out_layout->glyph_pos, FontCharPos);
    pos_cur = pos_arr;

    while (1) {
        u8 ch = text[str_idx++];
        if (ch == ' ') {
            cur_x += font_atlas_get_char_width(F5_PTR_GET(bank->atlas, FontAtlasData), ' ') + F5_PTR_GET(bank->atlas, FontAtlasData)->char_spacing;
        } else if (ch == '\t') {
            if (F5_PTR_GET(bank->tab_stops, s16) != NULL) {
                cur_x = F5_PTR_GET(bank->tab_stops, s16)[tab_idx];
                if (tab_idx < bank->tab_count - 1) {
                    tab_idx = (tab_idx + 1) & 0xFF;
                }
            }
        } else if (ch == '~') {
            cur_y += 1;
            if (g_font_layout_flags & 8) {
                cur_x = F5_FPTR_GET(g_font_indent_cb, FontIndentCb)(cur_y);
            } else {
                cur_x = 0;
            }
            tab_idx = 0;
        } else if (ch == '\n') {
            cur_y += bank->line_height + F5_PTR_GET(bank->atlas, FontAtlasData)->line_spacing;
            if (g_font_layout_flags & 8) {
                cur_x = F5_FPTR_GET(g_font_indent_cb, FontIndentCb)(cur_y);
            } else {
                cur_x = 0;
            }
            tab_idx = 0;
        } else if (ch == 0) {
            break;
        } else if ((u8)(ch - 1) < 4) {
            color_idx = ch - 1;
        } else {
            FontGlyphInfo *glyphs;
            u32 glyph_off;
            glyph_arr[count] = font_atlas_get_char_tile_id(F5_PTR_GET(bank->atlas, FontAtlasData), ch) | (color_idx << 14);
            pos_cur->x = cur_x;
            glyph_off = ch * sizeof(FontGlyphInfo);
            glyphs = F5_PTR_GET(F5_PTR_GET(bank->atlas, FontAtlasData)->glyphs, FontGlyphInfo);
            pos_cur->y = cur_y - ((FontGlyphInfo *)((u8 *)glyphs + glyph_off))->y_offset;
            count++;
            pos_cur++;
            cur_x += font_atlas_get_char_width(F5_PTR_GET(bank->atlas, FontAtlasData), ch) + F5_PTR_GET(bank->atlas, FontAtlasData)->char_spacing;
            if (g_font_layout_flags & 4) {
                if (g_font_wrap_width < cur_x) {
                    if (g_is_low_ram_4mb != 0) {
                        text[str_idx] = '\n';
                        break;
                    } else {
                        while (1) {
                            str_idx--;
                            pos_cur--;
                            count--;
                            if (text[str_idx] == ' ') {
                                text[str_idx] = '\n';
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    out_layout->glyph_count = count;
    out_layout->pos_x = pos_x;
    out_layout->pos_y = pos_y;

    if ((g_font_layout_flags & 0x12) && count > 0) {
        str_idx = 0;
        do {
            s16 line_end = str_idx;
            s16 line_w;
            while (line_end < count) {
                if (line_end++ < count - 1) {
                    if (pos_arr[line_end].x <= pos_arr[line_end - 1].x) {
                        break;
                    }
                }
            }
            line_w = pos_arr[line_end - 1].x + font_atlas_get_tile_width(F5_PTR_GET(F5_PTR_IDX_LOAD(g_font_banks, bank_idx, FontBankLayout)->atlas, FontAtlasData), glyph_arr[line_end - 1]);
            if ((s16)str_idx < line_end) {
                s16 k;
                for (k = (s16)str_idx; k < line_end; k++) {
                    s32 delta = g_font_align_width - line_w;
                    s32 x = pos_arr[k].x + delta;
                    if (g_font_layout_flags & 2) {
                        x = pos_arr[k].x + delta / 2;
                    }
                    pos_arr[k].x = x;
                }
            }
            str_idx = line_end;
        } while (str_idx < count);
    }
}

static inline void setup_slot(u16 bank_idx, u16 slot_idx, void *text, f32 x, f32 y) {

    TextMgr *mgr = F5_PTR_IDX_LOAD(g_font_banks, bank_idx, TextMgr);
    TextSlot *slot = &F5_PTR_GET(mgr->slots, TextSlot)[slot_idx];

    mgr->active_mask |= 1 << slot_idx;
    F5_PTR_SET(slot->glyph_pos, Vec2s, &F5_PTR_GET(mgr->pos_pool, Vec2s)[mgr->max_chars * slot_idx]);
    F5_PTR_SET(slot->glyph_tiles, u16, &F5_PTR_GET(mgr->glyph_pool, u16)[mgr->max_chars * slot_idx]);
    font_layout_string(bank_idx, (FontTextLayout *)slot, mgr->max_chars, text, x, y);
    if (F5_PTR_GET(mgr->layer_list, void) != NULL) {
        ui_layer_list_set_visible(F5_PTR_GET(mgr->layer_list, void), (s32)&F5_PTR_GET(mgr->slots, TextSlot)[slot_idx], slot->glyph_count != 0);
    }
    slot->flags |= 1;
    F5_PTR_GET(mgr->slot_origins, Vec2s)[slot_idx].x = (s16)x;
    F5_PTR_GET(mgr->slot_origins, Vec2s)[slot_idx].y = (s16)y;
}

FadeText *font_fadetext_create(u16 bank_idx, void *initial_str, u16 fade_speed, u16 slot_base, s16 pos_x, s16 pos_y) {

    TextMgr *mgr = F5_PTR_IDX_LOAD(g_font_banks, bank_idx, TextMgr);
    FadeText *fade_text;

    setup_slot(bank_idx, slot_base, initial_str, (f32)pos_x, (f32)pos_y);
    setup_slot(bank_idx, (u16)(slot_base + 1), initial_str, (f32)pos_x, (f32)pos_y);
    fade_text = heap_alloc(0x18, 0);
    mem_zero_dcache(fade_text, 0x18);
    fade_text->bank_idx = bank_idx;
    fade_text->slot_base = slot_base;
    fade_text->fade_speed = fade_speed;
    fade_text->pos_x = pos_x;
    fade_text->pos_y = pos_y;
    F5_PTR_SET(fade_text->layer_list, void, F5_PTR_GET(mgr->layer_list, void));
    F5_PTR_SET(fade_text->cur_str, void, initial_str);
    font_fadetext_update((FadeTextUpdate *)fade_text, 1.0f, 0);
    return fade_text;
}

u8 font_fadetext_set_string(FadeText *fade_text, void *next_str) {
    fade_text->active_slot = 1 - fade_text->active_slot;
    setup_slot(fade_text->bank_idx, (u16)(fade_text->active_slot + fade_text->slot_base), next_str, (f32)fade_text->pos_x, (f32)fade_text->pos_y);
    setup_slot(fade_text->bank_idx, (u16)(fade_text->slot_base + (u16)(1 - fade_text->active_slot)), F5_PTR_GET(fade_text->cur_str, void), (f32)fade_text->pos_x, (f32)fade_text->pos_y);
    if (fade_text->fade_dir != 0) {
        fade_text->fade_alpha = (fade_text->fade_dir != -1) ? 255.0f : 0.0f;
    }
    fade_text->fade_dir = (fade_text->fade_alpha == 255.0f) ? -1 : 1;
    F5_PTR_SET(fade_text->cur_str, void, next_str);
    return fade_text->active_slot + fade_text->slot_base;
}

static __inline__ void set_slot_fade(u16 bank_idx, u16 slot_idx, u8 alpha) {

    s32 slot_num = slot_idx;
    FontBank *bank = F5_PTR_IDX_LOAD(g_font_banks, bank_idx, FontBank);
    u8 fade = alpha;
    s32 bit = 1 << slot_num;

    if (bank->active_mask & bit) {
        FontTextEntry *ent = &F5_PTR_GET(bank->slots, FontTextEntry)[slot_num];
        ent->alpha = fade;
        if (F5_PTR_GET(bank->layer_list, void) != NULL) {
            s32 active = 0;
            if (fade != 0) {
                active = ent->glyph_count != 0;
            }
            ui_layer_list_set_visible(F5_PTR_GET(bank->layer_list, void), (s32)ent, active);
        }
    }
}

void font_fadetext_update(FadeTextUpdate *fade_text, f32 alpha_scale, f32 dt) {
    if (fade_text->fade_dir != 0) {
        fade_text->fade_alpha += (f32)(fade_text->fade_dir * fade_text->fade_speed) * dt * 30.0f;
        if (fade_text->fade_alpha < 0.0f || fade_text->fade_alpha > 255.0f) {
            fade_text->fade_dir = 0;
            if (fade_text->fade_alpha < 0.0f) {
                fade_text->fade_alpha = 0.0f;
            }
            if (fade_text->fade_alpha > 255.0f) {
                fade_text->fade_alpha = 255.0f;
            }
        }
    }
    set_slot_fade(fade_text->bank_idx, fade_text->slot_base, alpha_scale * (255.0f - fade_text->fade_alpha));
    set_slot_fade(fade_text->bank_idx, fade_text->slot_base + 1, alpha_scale * fade_text->fade_alpha);
}

void font_mgr_reset_all(void) {

    F5_PTR_CELL(FontBank) *bank_ptr;
    FontBank *bank;
    u32 bank_idx;

    bank_idx = 0;
    bank_ptr = (F5_PTR_CELL(FontBank) *)g_font_banks;
    do {
        bank = F5_PTR_GET(*bank_ptr, FontBank);
        bank_ptr += 1;
        bank_idx += 1;
        bank->slot_count = 0;
        bank->active_mask = 0;
        F5_PTR_SET(bank->slots, FontTextEntry, NULL);
        F5_PTR_SET(bank->pos_pool, void, NULL);
        F5_PTR_SET(bank->glyph_pool, void, NULL);
        F5_PTR_SET(bank->layer_list, void, NULL);
        F5_PTR_SET(bank->tab_stops, s16, NULL);
    } while (bank_idx < 9U);
    g_font_layout_flags = 1;
    g_font_align_width = 0x140;
    g_font_wrap_width = 0x140;
}

void font_bank_init(s32 layer_list, u16 bank_idx, u16 slot_count, u16 max_chars) {

    FontBankInit *bank = F5_PTR_IDX_LOAD(g_font_banks, bank_idx, FontBankInit);
    s32 slots_size;
    u32 i;

    bank->atlas = font_atlas_load(bank->name_ptr, bank->lang_id, 0);
    font_atlas_set_spacing(bank->atlas, bank->char_spacing, bank->line_spacing);
    slots_size = slot_count * sizeof(FontTextEntryInit);
    F5_PTR_SET(bank->slots, FontTextEntryInit, heap_alloc(slots_size, 0));
    F5_PTR_SET(bank->slot_origins, void, heap_alloc(slot_count * 4, 0));
    mem_zero_dcache(F5_PTR_GET(bank->slots, FontTextEntryInit), slots_size);
    for (i = 0; i < slot_count; i++) {
        F5_PTR_GET(bank->slots, FontTextEntryInit)[i].glyph_count = 0;
        F5_PTR_GET(bank->slots, FontTextEntryInit)[i].enabled = 1;
        F5_PTR_GET(bank->slots, FontTextEntryInit)[i].scale_y = 1.0f;
        F5_PTR_GET(bank->slots, FontTextEntryInit)[i].scale_x = 1.0f;
        F5_PTR_GET(bank->slots, FontTextEntryInit)[i].flags = 0x13;
    }
    bank->slot_count = slot_count;
    bank->active_mask = 0;
    bank->layer_list = layer_list;
    bank->tab_stops = 0;
    bank->max_chars = max_chars;
    F5_PTR_SET(bank->pos_pool, void, heap_alloc(max_chars * (slot_count << 2), 0));
    F5_PTR_SET(bank->glyph_pool, void, heap_alloc(max_chars * (slot_count << 1), 0));
}

void font_slot_set_color(u16 bank_idx, u16 slot_idx, u8 color_slot, u8 *rgb) {

    FontTextColorEntry *slot = &F5_PTR_GET(F5_PTR_IDX_LOAD(g_font_banks, bank_idx, FontBankColor)->slots, FontTextColorEntry)[slot_idx];
    slot->palette[color_slot - 1].r = rgb[0];
    slot->palette[color_slot - 1].g = rgb[1];
    slot->palette[color_slot - 1].b = rgb[2];
    slot->palette[color_slot - 1].a = 0xFF;
    slot->flags = (slot->flags & ~2) | 0x40;
}

void font_slot_set_alpha(u16 bank_idx, u16 slot_idx, u8 alpha) {

    s32 slot_num = slot_idx;
    FontBank *bank = F5_PTR_IDX_LOAD(g_font_banks, bank_idx, FontBank);
    u8 fade = alpha;
    s32 bit = 1 << slot_num;

    if (bank->active_mask & bit) {
        FontTextEntry *ent = &F5_PTR_GET(bank->slots, FontTextEntry)[slot_num];
        UiLayerList *layer_list;
        ent->alpha = fade;
        layer_list = F5_PTR_GET(bank->layer_list, UiLayerList);
        if (layer_list != NULL) {
            s32 visible = 0;
            if (fade != 0) {
                visible = ent->glyph_count != 0;
            }
            ui_layer_list_set_visible(layer_list, (s32)ent, visible);
        }
    }
}

void font_bank_register_layers(u16 bank_idx, u8 priority) {

    FontBank *bank;
    u32 i;

    bank = F5_PTR_IDX_LOAD(g_font_banks, bank_idx, FontBank);
    if (F5_PTR_GET(bank->layer_list, void) != NULL) {
        for (i = 0; i < bank->slot_count; i++) {
            ui_layer_list_insert_sorted(F5_PTR_GET(bank->layer_list, UiLayerList), (s32)&F5_PTR_GET(bank->slots, FontTextEntry)[i], priority);
        }
    }
}

void font_bank_set_shadow(u16 bank_idx, s8 shadow_dx, s8 shadow_dy, Color4 *shadow_color, u8 shadow_alpha) {

    s32 i;
    FontBankShadow *bank = F5_PTR_IDX_LOAD(g_font_banks, bank_idx, FontBankShadow);
    for (i = 0; i < bank->slot_count; i++) {
        FontTextShadowEntry *slot = &F5_PTR_GET(bank->slots, FontTextShadowEntry)[i];
        slot->shadow_dx = shadow_dx;
        slot->shadow_dy = shadow_dy;
        slot->flags |= 0x280;
        slot->shadow_color = *shadow_color;
        slot->shadow_alpha = shadow_alpha;
    }
}

FontTextSetEntry *font_slot_set_string(u16 bank_idx, u8 *text, u16 slot_idx, f32 pos_x, f32 pos_y) {

    FontBankSet *bank = F5_PTR_IDX_LOAD(g_font_banks, bank_idx, FontBankSet);
    FontTextSetEntry *slot = &F5_PTR_GET(bank->slots, FontTextSetEntry)[slot_idx];

    bank->active_mask |= 1 << slot_idx;
    F5_PTR_SET(slot->glyph_pos, void, &F5_PTR_GET(bank->pos_pool, Pair16)[bank->max_chars * slot_idx]);
    F5_PTR_SET(slot->glyph_tiles, void, &F5_PTR_GET(bank->glyph_pool, u16)[bank->max_chars * slot_idx]);
    font_layout_string(bank_idx, (FontTextLayout *)slot, bank->max_chars, text, pos_x, pos_y);
    if (F5_PTR_GET(bank->layer_list, UiLayerList) != NULL) {
        ui_layer_list_set_visible(F5_PTR_GET(bank->layer_list, UiLayerList), (s32)&F5_PTR_GET(bank->slots, FontTextSetEntry)[slot_idx], slot->glyph_count != 0);
    }
    slot->flags |= 1;
    F5_PTR_GET(bank->slot_origins, Pair16)[slot_idx].x = (s16)pos_x;
    F5_PTR_GET(bank->slot_origins, Pair16)[slot_idx].y = (s16)pos_y;
    return &F5_PTR_GET(bank->slots, FontTextSetEntry)[slot_idx];
}

void font_set_layout_params(u8 layout_flags, s16 align_width, s16 wrap_width) {

    g_font_layout_flags = layout_flags;
    g_font_align_width = align_width;
    g_font_wrap_width = wrap_width;
}

void font_set_indent_callback(FontIndentCb indent_cb) {

    F5_FPTR_SET(g_font_indent_cb, FontIndentCb, indent_cb);
}

s16 font_slot_get_height(u16 bank_idx, u16 slot_idx) {

    FontBankHeight *bank = F5_PTR_IDX_LOAD(g_font_banks, bank_idx, FontBankHeight);
    FontTextHeightEntry *slot = &F5_PTR_GET(bank->slots, FontTextHeightEntry)[slot_idx];
    s16 diff = F5_PTR_GET(slot->glyph_coords, u16)[slot->glyph_count * 2 - 1] - F5_PTR_GET(slot->glyph_coords, u16)[1] + bank->line_height;
    return (s16)(diff * slot->scale_y);
}

void ui_layer_list_insert_sorted(UiLayerList *list, s32 item_id, u8 priority) {
    u8 i;
    u8 j;
    for (i = 0; i < list->count; i++) {
        if (F5_PTR_GET(list->entries, UiLayerEntry)[i].item_id == item_id) {
            return;
        }
    }
    i = 0;
    while (i < list->count && F5_PTR_GET(list->entries, UiLayerEntry)[i].priority < priority) {
        i++;
    }
    for (j = list->count; j > i; j--) {
        F5_PTR_GET(list->entries, UiLayerEntry)[j].item_id = F5_PTR_GET(list->entries, UiLayerEntry)[j - 1].item_id;
        F5_PTR_GET(list->entries, UiLayerEntry)[j].priority = F5_PTR_GET(list->entries, UiLayerEntry)[j - 1].priority;
        F5_PTR_GET(list->entries, UiLayerEntry)[j].visible = F5_PTR_GET(list->entries, UiLayerEntry)[j - 1].visible;
    }
    F5_PTR_GET(list->entries, UiLayerEntry)[i].item_id = item_id;
    F5_PTR_GET(list->entries, UiLayerEntry)[i].priority = priority;
    F5_PTR_GET(list->entries, UiLayerEntry)[i].visible = 0;
    list->count++;
}

static __inline__ void remove_layer_item(UiLayerList *list, s32 item_id) {
    u8 i;

    if (list->count != 0) {
        for (i = 0; i < list->count && F5_PTR_GET(list->entries, UiLayerEntry)[i].item_id != item_id; i++) {
        }
        if (i != list->count) {
            u8 j;
            for (j = i; j < list->count - 1; j++) {
                F5_PTR_GET(list->entries, UiLayerEntry)[j].item_id = F5_PTR_GET(list->entries, UiLayerEntry)[j + 1].item_id;
                F5_PTR_GET(list->entries, UiLayerEntry)[j].priority = F5_PTR_GET(list->entries, UiLayerEntry)[j + 1].priority;
                F5_PTR_GET(list->entries, UiLayerEntry)[j].visible = F5_PTR_GET(list->entries, UiLayerEntry)[j + 1].visible;
            }
        }
        list->count--;
    }
}

void ui_layer_list_set_priority(UiLayerList *list, s32 item_id, u8 priority) {
    u8 i;

    for (i = 0; i < list->count; i++) {
        if (F5_PTR_GET(list->entries, UiLayerEntry)[i].item_id == item_id) {
            u8 saved_visible = F5_PTR_GET(list->entries, UiLayerEntry)[i].visible;
            u8 k;

            remove_layer_item(list, item_id);
            ui_layer_list_insert_sorted(list, item_id, priority);
            for (k = 0; k < list->count; k++) {
                if (F5_PTR_GET(list->entries, UiLayerEntry)[k].item_id == item_id) {
                    F5_PTR_GET(list->entries, UiLayerEntry)[k].visible = saved_visible;
                    break;
                }
            }
            break;
        }
    }
}

UiLayerDrawObj *ui_layer_list_build_active_chain(UiLayerDrawList *list, s32 override_alpha) {

    F5_PTR_CELL(UiLayerDrawObj) *active_objs;
    UiLayerDrawObj *obj;
    u8 i;
    u8 count;

    active_objs = heap_alloc(0x400, 0);
    count = 0;
    F5_PTR_SET(active_objs[0], UiLayerDrawObj, NULL);
    for (i = 0; i < list->count; i++) {
        if (F5_PTR_GET(list->items, UiLayerDrawItem)[i].visible != 0) {
            obj = F5_PTR_GET(F5_PTR_GET(list->items, UiLayerDrawItem)[i].obj, UiLayerDrawObj);
            if ((obj->flags & 1) && obj->alpha == 0 && override_alpha <= 0) {
                continue;
            }
            if (obj->glyph_count != 0 && obj->enabled != 0) {
                F5_PTR_SET(active_objs[count++], UiLayerDrawObj, F5_PTR_GET(F5_PTR_GET(list->items, UiLayerDrawItem)[i].obj, UiLayerDrawObj));
            }
        }
    }
    for (i = 0; i < count; i++) {
        F5_PTR_SET(F5_PTR_GET(active_objs[i], UiLayerDrawObj)->next, struct UiLayerDrawObj, (i == count - 1) ? NULL : F5_PTR_GET(active_objs[i + 1], UiLayerDrawObj));
        if (override_alpha != -1) {
            F5_PTR_GET(active_objs[i], UiLayerDrawObj)->alpha = override_alpha;
        }
    }
    obj = F5_PTR_GET(active_objs[0], UiLayerDrawObj);
    heap_free(active_objs);
    return obj;
}

UiLayerList *fade_record_create(u16 max_entries) {

    UiLayerList *list;
    UiLayerEntry *entries;

    list = heap_alloc(sizeof(UiLayerList), 0);
    entries = heap_alloc((u32)max_entries << 3, 0);
    list->capacity = max_entries;
    F5_PTR_SET(list->entries, UiLayerEntry, entries);
    list->count = 0;
    return list;
}

void ui_layer_list_destroy(UiLayerList *list) {

    heap_free(F5_PTR_GET(list->entries, UiLayerEntry));
    heap_free(list);
}

void ui_layer_list_remove(UiLayerList *list, s32 item_id) {
    u8 i;

    if (list->count != 0) {
        for (i = 0; i < list->count && F5_PTR_GET(list->entries, UiLayerEntry)[i].item_id != item_id; i++) {
        }
        if (i != list->count) {
            u8 j;
            for (j = i; j < list->count - 1; j++) {
                F5_PTR_GET(list->entries, UiLayerEntry)[j].item_id = F5_PTR_GET(list->entries, UiLayerEntry)[j + 1].item_id;
                F5_PTR_GET(list->entries, UiLayerEntry)[j].priority = F5_PTR_GET(list->entries, UiLayerEntry)[j + 1].priority;
                F5_PTR_GET(list->entries, UiLayerEntry)[j].visible = F5_PTR_GET(list->entries, UiLayerEntry)[j + 1].visible;
            }
        }
        list->count--;
    }
}

void ui_layer_list_set_visible(UiLayerList *list, s32 item_id, u8 visible) {
    u8 i = 0;
    while (i < list->count) {
        if (F5_PTR_GET(list->entries, UiLayerEntry)[i].item_id == item_id) {
            F5_PTR_GET(list->entries, UiLayerEntry)[i].visible = visible;
            break;
        }
        i++;
    }
}

u8 ui_layer_list_is_visible(UiLayerList *list, s32 item_id) {
    u8 i;
    for (i = 0; i < list->count; i++) {
        if (F5_PTR_GET(list->entries, UiLayerEntry)[i].item_id == item_id) {
            return F5_PTR_GET(list->entries, UiLayerEntry)[i].visible;
        }
    }
    return 0;
}
