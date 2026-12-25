/* Merged Pure-C TU: overlay/sys/tpool (12 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_gfx_flags.h"
#include "f5_main_types.h"

#define TPOOL_MAX_ENTRIES        0x200
#define TPOOL_PAGE_BYTES         0x200
#define TPOOL_PENDING_BIT_MASK   0x1F
#define TPOOL_FMT_PAGES_MASK     0x0F
#define TPOOL_FMT_MIP_MASK       0x70
#define TPOOL_FMT_MIP_SHIFT      4
#define TPOOL_TEX_FLAG_MIPMAPPED 0x00100000U
#define TPOOL_SLOT_PENDING       0x8000
#define IO_ACTIVITY_TPOOL_READ   0x1000
#define TPOOL_BLK_FLAG_USED      0x01
#define TPOOL_BLK_FLAG_TAIL      0x80
#define TPOOL_NOTIFY_TAG_UNLOAD  0x357

typedef enum TpoolTexFmt {
    TPOOL_TEX_FMT_CI4 = 0,
    TPOOL_TEX_FMT_CI8 = 1
} TpoolTexFmt;

typedef struct {
    u16 tex_id;
    u8 pad[0xE];
} TpoolEntryInit;
typedef struct {
    F5_PTR_CELL(void) cb;
    s32 mutex;
} NotifyCtx;
typedef struct {
    u16 tex_id;
    u16 texmat_id;
    s32 rom_off;
    s32 pal_data;
    u8 is_translucent;
    u8 padD[3];
} TpoolEntryPending;
typedef struct {
    u16 flags;
    u16 inst_idx;
} TexMatEntry2;
typedef struct {
    u8 b[4];
} Bytes4;
typedef struct {
    u16 tex_id;
    s16 texmat_id;
    s32 rom_off;
    Bytes4 pal_data;
    s8 is_translucent;
    u8 padD[3];
} TpoolEntryReg;
typedef struct {
    u8 pad0[5];
    u8 page_count;
    u16 page_slot;
    u16 entry_idx;
    u16 padA;
    u32 dl_ptr;
} TpoolInstMeta;
typedef struct {
    u16 tex_id;
    u8 texmat_id;
    u8 height;
    u32 tex_flags;
    s32 rom_off;
    u8 pal_data[4];
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 fmt_bits;
    u8 pixel_data;
} TpoolTexRegArg;
typedef struct {
    s32 tex_id;
    char name[16];
} TexDescHdr;
typedef struct {
    u8 pad0[0x20];
    F5_PTR_CELL(u8) data_ptr;
    F5_PTR_CELL(char) name_ptr;
    s16 tex_w;
    s16 tex_h;
    s8 mip_levels;
    s8 zero_flag;
    u8 pad2E[2];
    u32 tex_flags;
    union {
        u8 pal[4];
        u8 rgb[4];
    } color;
} TexDescBody;
typedef struct {
    u8 tex_id[5];
    u8 pages;
    u16 slot;
    u16 idx;
    u16 padA;
    u32 dl;
} PageReq;
typedef struct {
    u16 tex_id;
    u16 rom_idx;
    s32 rom_off;
} TexAssetDesc;
typedef struct {
    u16 prev;
    u16 next;
    u16 size;
    u16 flags;
} BlockNode;
typedef struct {
    u16 prev;
    u16 next;
    u16 size;
    u16 flags;
} TpoolInitBlockNode;
typedef struct {
    u8 pad0[5];
    u8 page_count;
    u16 page_slot;
    u16 entry_idx;
} TpoolNotifyMeta;
typedef struct {
    u8 pad0[0x18];
    TpoolNotifyMeta tpool_meta;
    u8 pad22[6];
} TpoolNotifyInst;
typedef struct {
    u8 pad0[8];
    u16 notify_tag;
    u16 inst_idx;
} TpoolNotifyArg;
typedef struct {
    u8 pad0[0x10];
} TpoolNotifyEntry;
typedef struct {
    u16 tex_id;
    u16 texmat_id;
    u32 size_flags;
} TpoolBlockLink;
typedef struct {
    u32 header_word;
    s32 tex_flags;
    u8 pad8[0x0C];
    u8 payload[1];
} TpoolTexChunkHdr;

extern s32 g_data_drive;
extern s32 k_str_tpool;
extern s32 g_tpool_entry_count;
extern s32 g_tpool_drive_handle;
extern s32 g_tpool_aux_drive_handle;
extern s32 g_tpool_notify_mutex;
extern s32 g_tpool_io_mutex;
extern s32 g_tpool_aux_mutex;
extern u16 g_io_activity_flags;
extern NotifyCtx g_tpool_notify_ctx;
extern u16 g_tpool_free_pages;
extern u32 palette_table;
extern u16 g_tpool_total_pages;

extern s32 drive_ring_post_open(s32, s32, void *, s32);
extern s32 engine_mutex_create(void);
extern void mem_zero_dcache(void *, s32);
extern s32 level_config_get_tpool_pages(void);
extern s32 tex_desc_relay(TexDescHdr *, TexDescBody *);
extern void sprintf(char *, const char *, ...);
extern F5_RET_ABI(u8, s32) drive_ring_post_read(void *, s32, s32, s32, void *);
extern u32 dl_timg_texture_load_commands_emit(u32, InstRec *, s32, u32, u8, u16 *, s32 *, s32, u32 *);
extern u8 fx_rand_int(void);
extern s32 osRecvMesg(s32, s32, s32);
extern s32 osSendMesg(s32, s32, s32);
s32 tpool_load_texture_pages(PageReq *req, TexAssetDesc *tex);
s32 tpool_page_alloc(s32 num_pages);
void tpool_allocator_init(s32 total_pages);
void tpool_io_lock(void);
void tpool_io_unlock(void);
void tpool_instance_notify_cb(TpoolNotifyArg *arg, s32 event_type);

extern void *heap_alloc(u32, u16);
extern void instance_notify_ctx_ptr_store(u32);
extern F5_PTR_CELL(void) g_tpool_entries;
extern u32 g_tpool_pending_mask[];
extern F5Ptr32 texmat_table;
extern F5Ptr32 inst_rec_tbl;
extern F5_PTR_CELL(void) g_tpool_ram_base;
extern F5_PTR_CELL(void) g_tpool_ram_offset_base;
extern F5_PTR_CELL(void) g_tpool_blocks;

void tpool_init(void) {

    s32 i;

    tpool_allocator_init(level_config_get_tpool_pages() * 2);
    F5_PTR_SET(g_tpool_entries, void, (void *)(heap_alloc(0x2000, 0)));
    mem_zero_dcache(g_tpool_pending_mask, 0x40);
    g_tpool_entry_count = 0;
    for (i = 0; i < TPOOL_MAX_ENTRIES; i++) {
        ((TpoolEntryInit *)F5_PTR_GET(g_tpool_entries, void))[i].tex_id = 0;
    }
    g_tpool_notify_mutex = engine_mutex_create();
    g_tpool_io_mutex = engine_mutex_create();
    g_tpool_aux_mutex = engine_mutex_create();
    F5_PTR_SET(g_tpool_notify_ctx.cb, void, tpool_instance_notify_cb);
    g_tpool_notify_ctx.mutex = g_tpool_notify_mutex;
    instance_notify_ctx_ptr_store(&g_tpool_notify_ctx);
    g_tpool_drive_handle = drive_ring_post_open(0, g_data_drive, &k_str_tpool, 0);
    g_tpool_aux_drive_handle = -1;
    g_io_activity_flags = 0;
}

void tpool_update_pending_loads(void) {

    if (g_tpool_free_pages >= 4) {
        s32 cnt = 0;
        s32 i = 0;
        u32 bits;

        while (i < g_tpool_entry_count) {
            if ((i & TPOOL_PENDING_BIT_MASK) == 0) {
                bits = g_tpool_pending_mask[i >> 5];
                if (bits == 0) {
                    i += 32;
                    continue;
                }
            }
            if (bits & 1) {
                TpoolEntryPending *ent;
                InstRec *rec;
                cnt++;
                tpool_io_lock();
                g_tpool_pending_mask[i >> 5] &= ~(1 << (i & TPOOL_PENDING_BIT_MASK));
                ent = &((TpoolEntryPending *)F5_PTR_GET(g_tpool_entries, void))[i];
                rec = &((InstRec *)inst_rec_tbl)[((TexMatEntry2 *)texmat_table)[ent->texmat_id].inst_idx];
                tpool_load_texture_pages(rec->u_name.name, ent);
                tpool_io_unlock();
                if (cnt >= 2) {
                    break;
                }
            }
            bits >>= 1;
            i++;
        }
    }
}

u16 tpool_register_texture(TpoolTexRegArg *tex) {

    TexDescBody texDescWord;
    TexDescHdr texRecordKindWord;
    s32 i = 0;
    u16 free_idx = TPOOL_MAX_ENTRIES;
    TpoolEntryReg *ent = ((TpoolEntryReg *)F5_PTR_GET(g_tpool_entries, void));
    u32 val;
    s32 res;
    InstRec *rec;

    for (; i < TPOOL_MAX_ENTRIES; i++, ent++) {
        if (ent->tex_id == tex->tex_id) {
            return i;
        }
        if (ent->tex_id == 0 && free_idx == TPOOL_MAX_ENTRIES) {
            free_idx = i;
        }
    }
    g_tpool_entry_count++;
    mem_zero_dcache(&texRecordKindWord, 0x14);
    sprintf(texRecordKindWord.name, "%04x", tex->tex_id);
    mem_zero_dcache(&texDescWord, 0x38);
    F5_PTR_SET(texDescWord.data_ptr, u8, &tex->pixel_data);
    F5_PTR_SET(texDescWord.name_ptr, char, texRecordKindWord.name);
    texDescWord.zero_flag = 0;
    texDescWord.tex_w = tex->texmat_id;
    texDescWord.tex_h = tex->height;
    val = (tex->fmt_bits & TPOOL_FMT_MIP_MASK) >> TPOOL_FMT_MIP_SHIFT;
    texDescWord.mip_levels = val;
    texDescWord.tex_flags = tex->tex_flags | (F5_TEX_FLAG_DYNAMIC | F5_TEX_FLAG_TEX_ANIM);
    if (val >= 2U) {
        texDescWord.tex_flags |= TPOOL_TEX_FLAG_MIPMAPPED;
    }
    if ((u32)((texDescWord.tex_flags & F5_TEX_FMT_MASK) - 4) < 2U) {
        if (*(s32 *)tex->pal_data != 0) {
            texDescWord.tex_flags |= F5_TEX_FLAG_TINT;
        }
    }
    if (texDescWord.tex_flags & F5_TEX_FLAG_TINT) {
        *(Bytes4 *)texDescWord.color.pal = *(Bytes4 *)tex->pal_data;
    } else {
        texDescWord.color.rgb[3] = 0;
        texDescWord.color.rgb[0] = tex->color_r;
        texDescWord.color.rgb[1] = tex->color_g;
        texDescWord.color.rgb[2] = tex->color_b;
    }
    res = tex_desc_relay(&texRecordKindWord, &texDescWord);
    ent = &((TpoolEntryReg *)F5_PTR_GET(g_tpool_entries, void))[free_idx];
    ent->tex_id = tex->tex_id;
    ent->texmat_id = res;
    ent->rom_off = tex->rom_off;
    ent->pal_data = *(Bytes4 *)tex->pal_data;
    ent->is_translucent = (tex->tex_flags >> 15) & 1;
    rec = &F5_PTR(InstRec, inst_rec_tbl)[F5_PTR(TexMatEntry2, texmat_table)[res].inst_idx];
    {
        TpoolInstMeta *sub = (TpoolInstMeta *)rec->u_name.name;
        sub->page_slot = 0;
        sub->page_count = (tex->fmt_bits & TPOOL_FMT_PAGES_MASK) + 1;
        sub->entry_idx = free_idx;
        sub->dl_ptr = 0;
    }
    return free_idx;
}

s32 tpool_load_texture_pages(PageReq *req, TexAssetDesc *tex) {

    u16 tmem;
    u32 tex_off;
    u32 dl_end;
    u16 page;
    InstRec *rec;
    s32 pal;

    page = tpool_page_alloc((req->pages + 1) >> 1);
    if (page == 0) {
        req->slot = TPOOL_SLOT_PENDING;
        tex_off = (F5_PTR_ADDR(F5_PTR_GET(g_tpool_ram_base, void)));
        g_tpool_pending_mask[req->idx >> 5] |= 1 << (req->idx & TPOOL_PENDING_BIT_MASK);
    } else {
        req->slot = page;
        g_io_activity_flags |= IO_ACTIVITY_TPOOL_READ;
        tex_off = (F5_PTR_ADDR(F5_PTR_GET(g_tpool_ram_offset_base, void))) + (page << 9);
        drive_ring_post_read(0, g_tpool_drive_handle, tex->rom_off, req->pages << 8, tex_off);
        g_io_activity_flags &= ~IO_ACTIVITY_TPOOL_READ;
    }
    {
        u32 dl = req->dl;
        if (dl != 0) {
            u32 dl2;
            rec = &((InstRec *)inst_rec_tbl)[((TexMatEntry2 *)texmat_table)[tex->rom_idx].inst_idx];
            dl_end = dl + 0xF8;
            tmem = 0;
            if (rec->pal_id != INVALID_IDX_U16) {
                pal = ((s32 *)palette_table)[rec->pal_id];
            } else {
                pal = 0;
            }
            dl2 = dl_timg_texture_load_commands_emit(dl, rec, 0, 0, 1, &tmem, &tex_off, pal, &dl_end);
            if (rec->flags & (F5_TEX_FLAG_MIP_FMT5 | F5_TEX_FLAG_MIP_FMT4)) {
                dl_timg_texture_load_commands_emit(dl2, rec, rec->levels, 1, 0, &tmem, &tex_off, 0, &dl_end);
            }
        }
    }
    return 0;
}

s32 tpool_page_alloc(s32 num_pages) {

    BlockNode *node;
    BlockNode *adj;
    u16 next_idx;
    u16 cur;
    u16 blk;
    s32 bin;

    bin = (num_pages < 4) ? (num_pages + 1) : 5;
    for (; bin < 6; bin++) {
        blk = ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[bin].next;
        while (blk != INVALID_IDX_U16) {
            node = &((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[blk];
            if (node->size >= num_pages) {
                next_idx = node->next;
                if (next_idx != INVALID_IDX_U16) {
                    ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[next_idx].prev = node->prev;
                }
                ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[node->prev].next = next_idx;

                if (num_pages < node->size) {
                    next_idx = blk + num_pages;
                    adj = &((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[next_idx];
                    if ((adj->size = node->size - num_pages) >= 2) {
                        adj[adj->size - 1].prev = next_idx;
                    }
                    if (adj->size < 4) {
                        cur = adj->size + 1;
                    } else {
                        cur = node->prev;
                        if (cur != INVALID_IDX_U16 && adj->size < ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[cur].size) {
                            do {
                                cur = ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[cur].prev;
                            } while (cur != INVALID_IDX_U16 && adj->size < ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[cur].size);
                        }
                    }
                    if ((adj->next = ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[cur].next) != INVALID_IDX_U16) {
                        ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[adj->next].prev = next_idx;
                    }
                    adj->prev = cur;
                    ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[cur].next = next_idx;
                    adj->flags = (num_pages == 1) ? TPOOL_BLK_FLAG_TAIL : 0;
                }

                if (num_pages >= 2) {
                    adj = &node[num_pages - 1];
                    adj->prev = blk;
                    adj->next = INVALID_IDX_U16;
                    adj->size = num_pages;
                    adj->flags = TPOOL_BLK_FLAG_TAIL;
                    node->flags = TPOOL_BLK_FLAG_USED;
                } else {
                    node->flags = TPOOL_BLK_FLAG_TAIL | TPOOL_BLK_FLAG_USED;
                }
                node->size = num_pages;
                if ((node->next = ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[0].next) != INVALID_IDX_U16) {
                    ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[node->next].prev = blk;
                }
                node->prev = 0;
                ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[0].next = blk;
                g_tpool_free_pages -= num_pages;
                return blk;
            }
            blk = node->next;
        }
    }
    return 0;
}

void tpool_page_free(s32 idx, s32 size) {

    BlockNode *node = &((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[idx];
    BlockNode *adj;
    u16 next_idx;
    u16 cur;

    g_tpool_free_pages += size;
    if ((((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[node->prev].next = node->next) != INVALID_IDX_U16) {
        ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[node->next].prev = node->prev;
    }

    next_idx = node->size + idx;
    if (next_idx < g_tpool_total_pages + 7) {
        adj = &((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[next_idx];
        if (!(adj->flags & TPOOL_BLK_FLAG_USED)) {
            if ((((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[adj->prev].next = adj->next) != INVALID_IDX_U16) {
                ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[adj->next].prev = adj->prev;
            }
            size += adj->size;
        }
    }

    if (idx >= 8) {
        cur = (node[-1].size >= 2) ? node[-1].prev : (u16)(idx - 1);
        adj = &((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[cur];
        if (!(adj->flags & TPOOL_BLK_FLAG_USED)) {
            if ((((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[adj->prev].next = adj->next) != INVALID_IDX_U16) {
                ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[adj->next].prev = adj->prev;
            }
            idx = cur;
            size += adj->size;
            node = &((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[cur];
        }
    }

    node->size = size;
    if ((u16)size >= 2) {
        adj = &node[size - 1];
        adj->prev = idx;
        adj->next = INVALID_IDX_U16;
        adj->size = size;
        adj->flags = TPOOL_BLK_FLAG_TAIL;
        node->flags = 0;
    } else {
        node->flags = TPOOL_BLK_FLAG_TAIL;
    }

    if (size < 5) {
        cur = size + 1;
        if ((node->next = ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[cur].next) != INVALID_IDX_U16) {
            ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[node->next].prev = idx;
        }
        node->prev = cur;
        ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[cur].next = idx;
    } else {
        cur = ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[6].prev;
        if (size < ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[cur].size) {
            do {
                cur = ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[cur].prev;
            } while (size < ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[cur].size);
        }
        node->next = ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[cur].next;
        ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[node->next].prev = idx;
        node->prev = cur;
        ((BlockNode *)F5_PTR_GET(g_tpool_blocks, void))[cur].next = idx;
    }
}

void tpool_allocator_init(s32 total_pages) {

    s32 i = 0;
    u16 end;
    TpoolInitBlockNode *n;

    g_tpool_total_pages = total_pages;
    F5_PTR_SET(g_tpool_blocks, void, (void *)(heap_alloc((g_tpool_total_pages + 7) * 8, 0)));
    F5_PTR_SET(g_tpool_ram_base, void, (void *)(heap_alloc(g_tpool_total_pages * TPOOL_PAGE_BYTES, 0)));
    F5_PTR_SET(g_tpool_ram_offset_base, void, (void *)(F5_PTR_GET(g_tpool_ram_base, u8) - 0xE00));
    for (; i < g_tpool_total_pages * TPOOL_PAGE_BYTES; i++) {
        F5_PTR_GET(g_tpool_ram_base, u8)[i] = fx_rand_int();
    }
    for (i = 0; i < 7; i++) {
        ((TpoolInitBlockNode *)F5_PTR_GET(g_tpool_blocks, void))[i].next = INVALID_IDX_U16;
        ((TpoolInitBlockNode *)F5_PTR_GET(g_tpool_blocks, void))[i].prev = INVALID_IDX_U16;
        ((TpoolInitBlockNode *)F5_PTR_GET(g_tpool_blocks, void))[i].size = 0;
        ((TpoolInitBlockNode *)F5_PTR_GET(g_tpool_blocks, void))[i].flags = 0;
    }
    end = g_tpool_total_pages + 7;
    n = &((TpoolInitBlockNode *)F5_PTR_GET(g_tpool_blocks, void))[7];
    ((TpoolInitBlockNode *)F5_PTR_GET(g_tpool_blocks, void))[7].prev = 5;
    n->next = 6;
    n->size = end - 7;
    n->flags = 0;
    ((TpoolInitBlockNode *)F5_PTR_GET(g_tpool_blocks, void))[end - 1].prev = 7;
    ((TpoolInitBlockNode *)F5_PTR_GET(g_tpool_blocks, void))[end - 1].next = INVALID_IDX_U16;
    ((TpoolInitBlockNode *)F5_PTR_GET(g_tpool_blocks, void))[end - 1].size = end - 7;
    ((TpoolInitBlockNode *)F5_PTR_GET(g_tpool_blocks, void))[end - 1].flags = TPOOL_BLK_FLAG_TAIL;
    ((TpoolInitBlockNode *)F5_PTR_GET(g_tpool_blocks, void))[5].next = 7;
    ((TpoolInitBlockNode *)F5_PTR_GET(g_tpool_blocks, void))[6].prev = 7;
    g_tpool_free_pages = g_tpool_total_pages;
}

void tpool_shutdown(void) {

    instance_notify_ctx_ptr_store(0);
}

void *tpool_tex_data_ptr(TpoolTexChunkHdr *tex_hdr) {
    s32 size;

    switch (tex_hdr->tex_flags & F5_TEX_FMT_MASK) {
        case TPOOL_TEX_FMT_CI4:
            size = 0x10;
            break;
        case TPOOL_TEX_FMT_CI8:
            size = 0x100;
            break;
        default:
            return tex_hdr->payload;
    }
    if (tex_hdr->tex_flags < 0) {
        size *= 4;
    } else {
        size *= 3;
    }
    return tex_hdr->payload + size;
}

u16 tpool_get_texmat_id(u16 entry_idx) {

    return F5_PTR_GET(g_tpool_entries, TpoolEntryPending)[entry_idx].texmat_id;
}

s32 tpool_is_translucent(u16 entry_idx) {

    return F5_PTR_GET(g_tpool_entries, TpoolEntryPending)[entry_idx].is_translucent != 0;
}

void tpool_io_lock(void) {
    osRecvMesg(g_tpool_io_mutex, 0, 1);
}

void tpool_io_unlock(void) {
    osSendMesg(g_tpool_io_mutex, 0, 0);
}

void tpool_aux_lock(void) {
    osRecvMesg(g_tpool_aux_mutex, 0, 1);
}

void tpool_aux_unlock(void) {
    osSendMesg(g_tpool_aux_mutex, 0, 0);
}

void tpool_instance_notify_cb(TpoolNotifyArg *arg, s32 event_type) {

    TpoolNotifyMeta *sub = &F5_PTR(TpoolNotifyInst, inst_rec_tbl)[arg->inst_idx].tpool_meta;
    TpoolNotifyEntry *tbl = &((TpoolNotifyEntry *)F5_PTR_GET(g_tpool_entries, void))[sub->entry_idx];

    if (event_type == 0) {
        if (sub->page_slot == 0) {
            tpool_load_texture_pages(sub, tbl);
        }
    } else if (event_type == 1) {
        arg->notify_tag = TPOOL_NOTIFY_TAG_UNLOAD;
        if (sub->page_slot & TPOOL_SLOT_PENDING) {
            sub->page_slot = 0;
        } else if (sub->page_slot != 0) {
            tpool_page_free(sub->page_slot, (u32)(sub->page_count + 1) >> 1);
            sub->page_slot = 0;
        }
    }
}

void tpool_validate_free_lists(void) {

    s32 i;

    for (i = 0; i < 7; i++) {
        u16 idx = ((TpoolBlockLink *)F5_PTR_GET(g_tpool_blocks, void))[i].texmat_id;
        while (idx != INVALID_IDX_U16) {
            idx = ((TpoolBlockLink *)F5_PTR_GET(g_tpool_blocks, void))[idx].texmat_id;
        }
    }
}
