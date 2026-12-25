/* Merged Pure-C TU: overlay/sys/opkg_stream (12 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"

#include "bfn_constants.h"
#include "ovl_enums.h"

/* OpkgCache slot state flags */
enum {
    OPKG_SLOT_LOADED     = 0x0001,
    OPKG_SLOT_REQUESTED  = 0x0002,
    OPKG_SLOT_LOADING    = 0x0004,
    OPKG_SLOT_PINNED     = 0x0008,
    OPKG_SLOT_STATE_MASK = 0x000F
};

/* OpkgModel flags44 / model_flags bits */
enum {
    OPKG_MODEL_FLAG_REGISTERED = 0x4000,
    OPKG_MODEL_FLAG_RESIDENT   = 0x8000
};

/* g_io_activity_flags bits for OPKG streaming */
enum {
    IO_ACT_OPKG_LOAD  = 0x0100,
    IO_ACT_OPKG_OPEN  = 0x0200,
    IO_ACT_OPKG_READ  = 0x0400,
    IO_ACT_OPKG_CLOSE = 0x0800
};

/* OpkgChunkRec / OpkgLoadChunk flags & mesh masks */
enum {
    OPKG_CHUNK_TYPE_GEOM      = 0x00,
    OPKG_CHUNK_TYPE_VERTS     = 0x01,
    OPKG_CHUNK_TYPE_MASK      = 0x3F,
    OPKG_CHUNK_FLAG_GEOM_ALT  = 0x80,
    OPKG_NODE_FLAG_ALT_POLY   = 0x0004,
    OPKG_NODE_FLAG_STREAMED   = 0x0008
};

#define OPKG_SCRATCH_SIZE_DEFAULT    0x8400
#define OPKG_SCRATCH_SIZE_DARK       0x10000
#define OPKG_PAGE_SLOT_MASK          0x3F
#define OPKG_STR_ARENA_BLOCK_SIZE    0x400
#define OPKG_POLY_HDR_SIZE_MASK      0x3F000000
#define OPKG_DMA_ALIGN_MASK          0xF
#define OPKG_FILE_ALIGN_MASK         7
#define OPKG_COLDTBL_MIN_FREE_BYTES  0xA000U
typedef struct {
    u32 pad0;
    s32 name_tag;
} OpkgTask;
typedef struct {
    F5_PTR_CELL(u8) str_ptrs[0x20];
    F5_PTR_CELL(void) pages[4];
    s32 last_str;
    s32 last_tex_table;
    u16 str_idx;
    u16 str_off;
    u16 num_chunks_hi;
    u16 num_entries;
    F5_PTR_CELL(OpkgTask) task;
    s32 total_bytes_init;
    u8 mqA8[0x1C];
    u8 mqC4[0x1C];
    F5_PTR_CELL(void) cur_entry;
    s32 flush_pending;
} PageCacheCtx;
typedef struct {
    u8 pad0[0x4C];
    u16 touched_flag;
} OpkgModelState;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(OpkgModelState) model;
    s32 chunk_span;
    u16 slot_flags;
    s16 slot_age;
} OpkgLruSlot;
typedef struct {
    u8 pad0[0x80];
    F5_PTR_CELL(OpkgLruSlot) pages[7];
    u16 num_chunks_hi;
    u16 count;
    u8 padA0[0x24];
    u8 mq[0x1C];
    F5_PTR_CELL(OpkgLruSlot) cur_slot;
} OpkgLruMgr;
typedef struct {
    s32 str;
    s32 tex_table;
    F5_PTR_CELL(u8) obj;
    u16 first_chunk;
    s16 chunk_count;
    volatile u16 flags;
    s16 age;
} OpkgPageEntryVol;
typedef struct {
    F5_PTR_CELL(u8) str_ptrs[0x10];
    F5_PTR_CELL(void) chunks[0x10];
    F5_PTR_CELL(OpkgPageEntryVol) pages[4];
    s32 last_str;
    s32 last_tex_table;
    u16 str_idx;
    u16 str_off;
    u16 num_chunks;
    u16 num_entries;
    F5_PTR_CELL(void) task;
    s32 total_bytes;
    u8 mqA8[0x1C];
    u8 mqC4[0x1C];
    F5_PTR_CELL(OpkgPageEntryVol) cur_entry;
    volatile s32 flush_pending;
} OpkgCacheFlushCtx;
typedef struct {
    u8 pad0[0xC];
    u32 node_flags;
    u8 pad10[0x10];
    s32 geom_off;
    s32 verts_off;
    s32 extra_verts_off;
    u8 pad2C[0x18];
    u16 vert_count;
    u16 extra_vert_count;
} OpkgRegNode;
typedef struct {
    u16 count;
    u16 pad2;
    F5_PTR_CELL(OpkgRegNode) nodes[1];
} OpkgRegNodeList;
typedef struct {
    F5_PTR_CELL(OpkgRegNode) node;
    u32 tag;
    s32 extra;
} OpkgRegSkipEntry;
typedef struct {
    u8 pad0[0x18];
    F5_PTR_CELL(OpkgRegNodeList) lists[5];
    u8 pad2C[0x4];
    F5_PTR_CELL(OpkgRegSkipEntry) entries;
    u8 pad34[0x10];
    u16 flags44;
} OpkgRegModel;
typedef struct {
    F5_PTR_CELL(char) name;
    s32 tex_table;
    F5_PTR_CELL(OpkgRegModel) model;
    u16 first_chunk;
    u16 chunk_count;
    s16 slot_flags;
    s16 slot_age;
} OpkgRegEntry;
typedef struct {
    u8 pad0[0x80];
    F5_PTR_CELL(OpkgRegEntry) pages[4];
    F5_PTR_CELL(char) lastName;
    u8 pad94[0x8];
    u16 num_chunks_hi;
    u16 count;
    u8 padA0[0x4];
    s32 total_bytes_init;
} OpkgRegMgr;
typedef struct {
    F5_PTR_CELL(u8) ptrs[0x26];
    u16 idx;
    u16 off;
} StrArena;
typedef struct {
    F5_PTR_CELL(u8) ptrs[0x25];
    F5_PTR_CELL(u16) last_str;
    u16 idx;
    u16 off;
} StrArena2;
typedef struct {
    F5_PTR_CELL(void) ptr;
    s32 tag;
    s32 extra;
} OpkgEvictSkipEntry;
typedef struct {
    u16 count;
    u16 pad2;
    F5_PTR_CELL(void) ptrs[1];
} OpkgEvictNodeList;
typedef struct {
    u8 pad0[0x18];
    F5_PTR_CELL(OpkgEvictNodeList) lod_lists[5];
    u8 pad2C[4];
    F5_PTR_CELL(OpkgEvictSkipEntry) skip_entries;
    u8 pad34[0x10];
    u16 model_flags;
} OpkgEvictModel;
typedef struct {
    s32 str;
    s32 tex_table;
    F5_PTR_CELL(OpkgEvictModel) obj;
    u16 first_chunk;
    s16 chunk_count;
    u16 flags;
    s16 age;
} OpkgEvictEntry;
typedef struct 
{
    u32 poly_flags;
    u32 poly_hdr;
    u16 mat_idx;
    u16 padA;
} OpkgSubPoly;
typedef struct 
{
    u8 pad0[0x8];
    F5_PTR_CELL(u8) poly_data;
    s32 poly_count;
} OpkgMeshChunk;
typedef struct 
{
    u8 pad0[0x8];
    u32 flags8;
    u8 padC[0x14];
    s32 geom_off;
    s32 verts_off;
    s32 extra_verts_off;
} OpkgLoadNode;
typedef struct 
{
    u16 count;
    u16 pad2;
    F5_PTR_CELL(OpkgLoadNode) nodes[1];
} OpkgLoadNodeList;
typedef struct 
{
    F5_PTR_CELL(OpkgLoadNode) node;
    u32 tag;
    s32 extra;
} OpkgLoadSkipEntry;
typedef struct 
{
    u8 pad0[0x18];
    F5_PTR_CELL(OpkgLoadNodeList) lists[5];
    u8 pad2C[0x4];
    F5_PTR_CELL(OpkgLoadSkipEntry) entries;
} OpkgLoadModel;
typedef struct 
{
    F5_PTR_CELL(char) name;
    F5_PTR_CELL(u16) texTable;
    F5_PTR_CELL(OpkgLoadModel) model;
    u16 first_chunk;
    u16 chunk_count;
} OpkgLoadEntry;
typedef struct 
{
    u8 flags;
    u8 pad1;
    u16 size;
    s32 offset;
    F5_PTR_CELL(s32) ptr;
} OpkgLoadChunk;
typedef struct {
    s32 str;
    s32 tex_table;
    F5_PTR_CELL(u8) obj;
    u16 first_chunk;
    s16 chunk_count;
    u16 flags;
    s16 age;
} OpkgWorkerEntry;
typedef struct {
    F5_PTR_CELL(u8) str_ptrs[0x10];
    F5_PTR_CELL(void) chunks[0x10];
    F5_PTR_CELL(OpkgWorkerEntry) pages[4];
    s32 last_str;
    s32 last_tex_table;
    u16 str_idx;
    u16 str_off;
    u16 num_chunks;
    u16 num_entries;
    F5_PTR_CELL(void) task;
    s32 total_bytes;
    u8 mqA8[0x1C];
    u8 mqC4[0x1C];
    F5_PTR_CELL(OpkgWorkerEntry) cur_entry;
    volatile s32 flush_pending;
} OpkgWorkerCtx;
typedef struct {
    s32 str;
    s32 tex_table;
    F5_PTR_CELL(u8) obj;
    u16 first_chunk;
    s16 chunk_count;
    u16 flags;
    s16 age;
} OpkgTouchEntry;
typedef struct {
    F5_PTR_CELL(u8) str_ptrs[0x10];
    F5_PTR_CELL(void) chunks[0x10];
    F5_PTR_CELL(OpkgTouchEntry) pages[4];
    s32 last_str;
    s32 last_tex_table;
    u16 str_idx;
    u16 str_off;
    u16 num_chunks;
    u16 num_entries;
    F5_PTR_CELL(void) task;
    s32 total_bytes;
    u8 mqA8[0x1C];
    u8 mqC4[0x1C];
    F5_PTR_CELL(void) cur_entry;
    s32 flush_pending;
} OpkgTouchCtx;
typedef struct {
    u8 chunk_flags;
    u8 align_pad;
    u16 chunk_size;
    s32 file_offset;
    F5_PTR_CELL(void) target_ptr;
} OpkgChunkRec;
typedef struct {
    F5_PTR_CELL(u8) str_ptrs[0x10];
    F5_PTR_CELL(OpkgChunkRec) chunks[0x10];
    F5_PTR_CELL(void) pages[4];
    s32 last_str;
    s32 last_tex_table;
    u16 str_idx;
    u16 str_off;
    u16 num_chunks;
    u16 num_entries;
    F5_PTR_CELL(void) task;
    s32 total_bytes;
} OpkgChunkCtx;

extern u8 g_current_level_id;
extern s32 k_str_opk;
extern s32 g_opkg_scratch_size;
extern u8 g_has_heightmap_terrain;
extern u16 g_io_activity_flags;
extern s32 g_data_drive;
extern F5_PTR_CELL(OpkgLoadChunk) g_opkg_chunk_pages[];
extern u8 g_is_indoor_sector_level;
extern s32 g_opkg_worker_mq;

extern void *heap_alloc(s32, s32);
extern void msgq_sync_init_pair(void *);
extern void *engine_task_alloc(s32, s32, s32, void *);
extern void mem_zero_dcache(void *, s32);
extern void terrain_tex_sync_coldtbl(s32);
extern s32 string_compare_strlen_bound(const char *, const char *);
extern s32 strlen(const char *);
extern void c_memcpy(void *, const void *, s32);
extern void tpool_io_lock(void);
extern void tpool_io_unlock(void);
extern void desc_chunk_list_append(void *);
extern void pc_hle_idle_forever(void);
extern unsigned int pc_hle_running_thread(void);
extern s32 drive_ring_post_open(s32, s32, char *, s32);
extern F5_RET_ABI(u8, s32) drive_ring_post_read(void *, s32, s32, u16, void *);
extern void drive_ring_post_close(s32);
extern void record_emit_driver(OpkgLoadNode *);
extern u32 coldtbl_record_bytes_total(void);
extern void osSendMesg(void *, s32, s32);
extern void world_sector_stream_sync_step(void);
extern s32 engine_task_destroy();
extern void engine_task_start(void *);
u8 *opkg_str_arena_alloc(const char *str);
u16 *opkg_tex_table_intern(u16 *tex_table);
void opkg_cache_evict_entry(OpkgEvictEntry *actor);
void opkg_worker_thread(void);
void opkg_chunk_register(u8 chunk_flags, u16 chunk_size, s32 file_offset, void *target_ptr);

extern u32 g_opkg_cache[];
extern F5_PTR_CELL(void) g_opkg_scratch_buf;
extern s32 osRecvMesg(void *, void *, s32);

void opkg_cache_init(void) {

    mem_zero_dcache(((PageCacheCtx *)g_opkg_cache), sizeof((*(PageCacheCtx *)g_opkg_cache)));
    g_opkg_scratch_size = (g_current_level_id == LEVEL_SPECIAL_DARK) ? OPKG_SCRATCH_SIZE_DARK : OPKG_SCRATCH_SIZE_DEFAULT;
    F5_PTR_SET(g_opkg_scratch_buf, void, (void *)(heap_alloc(g_opkg_scratch_size, 0)));
    mem_zero_dcache(((void *)F5_PTR_GET(g_opkg_scratch_buf, void)), g_opkg_scratch_size);
    msgq_sync_init_pair(((PageCacheCtx *)g_opkg_cache)->mqA8);
    msgq_sync_init_pair(((PageCacheCtx *)g_opkg_cache)->mqC4);
    osRecvMesg(((PageCacheCtx *)g_opkg_cache)->mqC4, NULL, 1);
    F5_PTR_SET(((PageCacheCtx *)g_opkg_cache)->task, OpkgTask, engine_task_alloc(2, 0x1000, 4, opkg_worker_thread));
    F5_PTR_GET(((PageCacheCtx *)g_opkg_cache)->task, OpkgTask)->name_tag = k_str_opk;
}

void opkg_cache_tick_lru(void) {

    s32 i;
    s32 max_val = 0;
    s32 best_idx;
    u8 unused[0x80];

    (void)unused;
    for (i = 0; i < ((OpkgLruMgr *)g_opkg_cache)->count; i++) {
        OpkgLruSlot *slot = &F5_PTR_GET(((OpkgLruMgr *)g_opkg_cache)->pages[i / 64], OpkgLruSlot)[i % 64];

        if (F5_PTR_GET(slot->model, OpkgModelState)->touched_flag == 0) {
            if (slot->slot_flags & OPKG_SLOT_LOADED) {
                slot->slot_age++;
                if (slot->slot_age > max_val) {
                    max_val = slot->slot_age;
                    best_idx = i;
                }
            } else if ((slot->slot_flags & (OPKG_SLOT_REQUESTED | OPKG_SLOT_LOADING)) == OPKG_SLOT_REQUESTED) {
                slot->slot_flags &= ~OPKG_SLOT_REQUESTED;
            }
        } else {
            F5_PTR_GET(slot->model, OpkgModelState)->touched_flag = 0;
            if ((slot->slot_flags ^ OPKG_SLOT_LOADED) & OPKG_SLOT_LOADED) {
                if (!(slot->slot_flags & OPKG_SLOT_REQUESTED)) {
                    slot->slot_flags |= OPKG_SLOT_REQUESTED;
                    slot->slot_age = 0;
                } else {
                    slot->slot_age--;
                    if (slot->slot_age < -10) {
                        F5_PTR_SET(((OpkgLruMgr *)g_opkg_cache)->cur_slot, OpkgLruSlot, slot);
                        osRecvMesg(((OpkgLruMgr *)g_opkg_cache)->mq, NULL, 1);
                    }
                }
            } else {
                slot->slot_age = 0;
            }
        }
    }
    if (max_val >= 21) {
        opkg_cache_evict_entry(&F5_PTR_GET(((OpkgLruMgr *)g_opkg_cache)->pages[best_idx / 64], OpkgLruSlot)[best_idx % 64]);
    }
}

void opkg_cache_flush_sync(void) {

    s32 i;
    OpkgPageEntryVol *ent;

    for (i = 0; i < ((OpkgCacheFlushCtx *)g_opkg_cache)->num_entries; i++) {
        ent = &F5_PTR_GET(((OpkgCacheFlushCtx *)g_opkg_cache)->pages[i / 64], OpkgPageEntryVol)[i % 64];
        if (ent->age >= 2) {
            opkg_cache_evict_entry(ent);
        }
    }
    for (i = 0; i < ((OpkgCacheFlushCtx *)g_opkg_cache)->num_entries; i++) {
        ent = &F5_PTR_GET(((OpkgCacheFlushCtx *)g_opkg_cache)->pages[i / 64], OpkgPageEntryVol)[i % 64];
        if ((ent->flags & OPKG_SLOT_REQUESTED) && ((ent->flags ^ OPKG_SLOT_LOADED) & OPKG_SLOT_LOADED)) {
            F5_PTR_SET(((OpkgCacheFlushCtx *)g_opkg_cache)->cur_entry, OpkgPageEntryVol, ent);
            osRecvMesg(((OpkgCacheFlushCtx *)g_opkg_cache)->mqC4, 0, 1);
        }
    }
    ((OpkgCacheFlushCtx *)g_opkg_cache)->flush_pending = 1;
    osRecvMesg(((OpkgCacheFlushCtx *)g_opkg_cache)->mqC4, 0, 1);
    if (g_has_heightmap_terrain != 0) {
        terrain_tex_sync_coldtbl(0x64);
    }
}

void opkg_cache_register_model(OpkgRegModel *model, const char *pkg_name, s32 file_base, s32 data_base, u32 tex_table) {

    OpkgRegEntry *entry;
    s32 lod;

    ((OpkgRegMgr *)g_opkg_cache)->total_bytes_init = 0;
    if (F5_PTR_GET(((OpkgRegMgr *)g_opkg_cache)->pages[((OpkgRegMgr *)g_opkg_cache)->count >> 6], OpkgRegEntry) == NULL) {
        F5_PTR_SET(((OpkgRegMgr *)g_opkg_cache)->pages[((OpkgRegMgr *)g_opkg_cache)->count >> 6], OpkgRegEntry, heap_alloc(0x500, 0));
    }
    entry = &F5_PTR_GET(((OpkgRegMgr *)g_opkg_cache)->pages[((OpkgRegMgr *)g_opkg_cache)->count >> 6], OpkgRegEntry)[((OpkgRegMgr *)g_opkg_cache)->count & OPKG_PAGE_SLOT_MASK];

    if (F5_PTR_GET(((OpkgRegMgr *)g_opkg_cache)->lastName, char) == NULL || string_compare_strlen_bound(pkg_name, F5_PTR_GET(((OpkgRegMgr *)g_opkg_cache)->lastName, char)) != 0) {
        F5_PTR_SET(((OpkgRegMgr *)g_opkg_cache)->lastName, char, opkg_str_arena_alloc(pkg_name));
        F5_PTR_SET(entry->name, char, F5_PTR_GET(((OpkgRegMgr *)g_opkg_cache)->lastName, char));
    } else {
        F5_PTR_SET(entry->name, char, F5_PTR_GET(((OpkgRegMgr *)g_opkg_cache)->lastName, char));
    }

    entry->tex_table = opkg_tex_table_intern(tex_table);
    entry->first_chunk = ((OpkgRegMgr *)g_opkg_cache)->num_chunks_hi;
    F5_PTR_SET(entry->model, OpkgRegModel, model);
    entry->slot_flags = 0;
    entry->slot_age = 0;

    for (lod = 0; lod < 5; lod++) {
        OpkgRegNodeList *list = F5_PTR_GET(model->lists[lod], OpkgRegNodeList);
        if (list != NULL) {
            s32 group = 0;
            s32 idx = 0;
            while (group < list->count) {
                while (F5_PTR_GET(list->nodes[idx], OpkgRegNode) != NULL) {
                    OpkgRegNode *node = F5_PTR_GET(list->nodes[idx], OpkgRegNode);
                    s32 k = 0;
                    while (F5_PTR_GET(F5_PTR_GET(model->entries, OpkgRegSkipEntry)[k].node, OpkgRegNode) != NULL && F5_PTR_GET(F5_PTR_GET(model->entries, OpkgRegSkipEntry)[k].node, OpkgRegNode) != node) {
                        k++;
                    }
                    if (F5_PTR_GET(F5_PTR_GET(model->entries, OpkgRegSkipEntry)[k].node, OpkgRegNode) == NULL) {
                        s32 off;
                        s32 len;
                        off = node->geom_off - data_base;
                        len = (((s32 *)node)[-1] + (s32)node - file_base) - off;
                        opkg_chunk_register((node->node_flags & OPKG_NODE_FLAG_ALT_POLY) ? OPKG_CHUNK_FLAG_GEOM_ALT : OPKG_CHUNK_TYPE_GEOM, len, off, &node->geom_off);
                        off = node->verts_off - data_base;
                        opkg_chunk_register(OPKG_CHUNK_TYPE_VERTS, (u16)(node->vert_count * 6), off, &node->verts_off);
                        if (node->extra_verts_off != 0) {
                            off = node->extra_verts_off - data_base;
                            opkg_chunk_register(OPKG_CHUNK_TYPE_VERTS, (u16)(node->extra_vert_count * 6), off, &node->extra_verts_off);
                        }
                        node->geom_off = 0;
                        node->verts_off = 0;
                        node->extra_verts_off = 0;
                    }
                    idx++;
                }
                if (lod == 4) {
                    break;
                }
                group++;
                idx++;
            }
        }
    }

    entry->chunk_count = ((OpkgRegMgr *)g_opkg_cache)->num_chunks_hi - entry->first_chunk;
    model->flags44 = (model->flags44 & ~OPKG_MODEL_FLAG_RESIDENT) | OPKG_MODEL_FLAG_REGISTERED;
    ((OpkgRegMgr *)g_opkg_cache)->count++;
}

u8 *opkg_str_arena_alloc(const char *str) {

    s32 len = strlen(str) + 1;
    u8 *dst;
    if (((StrArena *)g_opkg_cache)->off + len >= (OPKG_STR_ARENA_BLOCK_SIZE + 1)) {
        ((StrArena *)g_opkg_cache)->idx++;
    }
    if (F5_PTR_GET(((StrArena *)g_opkg_cache)->ptrs[((StrArena *)g_opkg_cache)->idx], u8) == NULL) {
        F5_PTR_SET(((StrArena *)g_opkg_cache)->ptrs[((StrArena *)g_opkg_cache)->idx], u8, heap_alloc(OPKG_STR_ARENA_BLOCK_SIZE, 0));
        ((StrArena *)g_opkg_cache)->off = 0;
    }
    dst = F5_PTR_GET(((StrArena *)g_opkg_cache)->ptrs[((StrArena *)g_opkg_cache)->idx], u8) + ((StrArena *)g_opkg_cache)->off;
    ((StrArena *)g_opkg_cache)->off += len;
    c_memcpy(dst, str, len);
    return dst;
}

u16 *opkg_tex_table_intern(u16 *tex_table) {

    s32 len = 0;
    s32 sz;
    u16 *dst;

    while (tex_table[len] != INVALID_IDX_U16) {
        len++;
    }
    len++;
    if (F5_PTR_GET(((StrArena2 *)g_opkg_cache)->last_str, u16) != NULL) {
        s32 i;
        for (i = 0; i < len && F5_PTR_GET(((StrArena2 *)g_opkg_cache)->last_str, u16)[i] == tex_table[i]; i++) {
        }
        if (i >= len) {
            return F5_PTR_GET(((StrArena2 *)g_opkg_cache)->last_str, u16);
        }
    }
    if (((StrArena2 *)g_opkg_cache)->off & 1) {
        ((StrArena2 *)g_opkg_cache)->off++;
    }
    sz = len * 2;
    if (((StrArena2 *)g_opkg_cache)->off + sz >= (u32)(OPKG_STR_ARENA_BLOCK_SIZE + 1)) {
        ((StrArena2 *)g_opkg_cache)->idx++;
    }
    if (F5_PTR_GET(((StrArena2 *)g_opkg_cache)->ptrs[((StrArena2 *)g_opkg_cache)->idx], u8) == NULL) {
        F5_PTR_SET(((StrArena2 *)g_opkg_cache)->ptrs[((StrArena2 *)g_opkg_cache)->idx], u8, heap_alloc(OPKG_STR_ARENA_BLOCK_SIZE, 0));
        ((StrArena2 *)g_opkg_cache)->off = 0;
    }
    dst = (u16 *)(F5_PTR_GET(((StrArena2 *)g_opkg_cache)->ptrs[((StrArena2 *)g_opkg_cache)->idx], u8) + ((StrArena2 *)g_opkg_cache)->off);
    ((StrArena2 *)g_opkg_cache)->off += sz;
    c_memcpy(dst, tex_table, sz);
    F5_PTR_SET(((StrArena2 *)g_opkg_cache)->last_str, u16, dst);
    return dst;
}

void opkg_cache_evict_entry(OpkgEvictEntry *actor) {
    s32 i;

    tpool_io_lock();
    for (i = 0; i < 5; i++) {
        OpkgEvictNodeList *list = F5_PTR_GET(F5_PTR_GET(actor->obj, OpkgEvictModel)->lod_lists[i], OpkgEvictNodeList);
        if (list != NULL) {
            s32 n = 0;
            s32 idx = 0;
            if (list->count != 0) {
                do {
                    while (F5_PTR_GET(list->ptrs[idx], void) != NULL) {
                        void *p = F5_PTR_GET(list->ptrs[idx], void);
                        OpkgEvictSkipEntry *ent = F5_PTR_GET(F5_PTR_GET(actor->obj, OpkgEvictModel)->skip_entries, OpkgEvictSkipEntry);
                        while (F5_PTR_GET(ent->ptr, void) != NULL && F5_PTR_GET(ent->ptr, void) != p) {
                            ent++;
                        }
                        if (F5_PTR_GET(ent->ptr, void) == NULL) {
                            desc_chunk_list_append(p);
                        }
                        idx++;
                    }
                    if (i == 4) {
                        break;
                    }
                    n++;
                    idx++;
                } while (n < list->count);
            }
        }
    }
    actor->flags &= ~(OPKG_SLOT_LOADED | OPKG_SLOT_PINNED);
    F5_PTR_GET(actor->obj, OpkgEvictModel)->model_flags &= ~OPKG_MODEL_FLAG_RESIDENT;
    tpool_io_unlock();
}


void opkg_cache_load_entry(OpkgLoadEntry *actor)
{

    s32 handle;
    u32 dst;
    s32 idx;
    s32 end;
    s32 lod;
    tpool_io_lock();
    g_io_activity_flags |= IO_ACT_OPKG_OPEN;
    handle = drive_ring_post_open(0, g_data_drive, F5_PTR_GET(actor->name, char), 0);
    g_io_activity_flags &= ~IO_ACT_OPKG_OPEN;
    dst = (F5_PTR_ADDR(F5_PTR_GET(g_opkg_scratch_buf, void)));
    idx = actor->first_chunk;
    end = idx + actor->chunk_count;
    for (; idx < end; idx++)
    {
        OpkgLoadChunk *chunk = &F5_PTR_GET(g_opkg_chunk_pages[idx / 64], OpkgLoadChunk)[idx % 64];
        u8 flags;
        g_io_activity_flags |= IO_ACT_OPKG_READ;
        drive_ring_post_read(0, handle, chunk->offset, chunk->size, dst);
        g_io_activity_flags &= ~IO_ACT_OPKG_READ;
        *F5_PTR_GET(chunk->ptr, s32) = dst + chunk->pad1;
        ;
        if (!(chunk->flags & OPKG_CHUNK_TYPE_MASK))
        {
            OpkgMeshChunk *mesh = (OpkgMeshChunk *) (dst + chunk->pad1);
            s32 count = mesh->poly_count;
            u8 *p = (u8 *) ((dst + ((s32) F5_PTR_GET(mesh->poly_data, u8))) - chunk->offset);
            s32 bit = ((chunk->flags & OPKG_CHUNK_FLAG_GEOM_ALT) != 0) << 6;
            F5_PTR_SET(mesh->poly_data, u8, p);
            while (count > 0)
            {
                OpkgSubPoly *sp = (OpkgSubPoly *) p;
                count--;
                sp->poly_flags |= bit;
                *((u32 *) (&sp->mat_idx)) = F5_PACK_MAT_ONLY(F5_PTR_GET(actor->texTable, u16)[sp->mat_idx]);
                p += (sp->poly_hdr & OPKG_POLY_HDR_SIZE_MASK) >> 22;
            }

        }
        dst += (chunk->size + OPKG_DMA_ALIGN_MASK) & (~OPKG_DMA_ALIGN_MASK);
    }

    g_io_activity_flags |= IO_ACT_OPKG_CLOSE;
    drive_ring_post_close(handle);
    g_io_activity_flags &= ~IO_ACT_OPKG_CLOSE;
    tpool_io_unlock();
    for (lod = 0; lod < 5; lod++)
    {
        OpkgLoadNodeList *list = F5_PTR_GET(F5_PTR_GET(actor->model, OpkgLoadModel)->lists[lod], OpkgLoadNodeList);
        if (list != ((void *) 0))
        {
            s32 group = 0;
            s32 i = 0;
            while (group < list->count)
            {
                while (F5_PTR_GET(list->nodes[i], OpkgLoadNode) != ((void *) 0))
                {
                    OpkgLoadNode *node = F5_PTR_GET(list->nodes[i], OpkgLoadNode);
                    OpkgLoadSkipEntry *tags = F5_PTR_GET(F5_PTR_GET(actor->model, OpkgLoadModel)->entries, OpkgLoadSkipEntry);
                    while ((F5_PTR_GET(tags->node, OpkgLoadNode) != ((void *) 0)) && (F5_PTR_GET(tags->node, OpkgLoadNode) != node))
                    {
                        tags++;
                    }

                    if (F5_PTR_GET(tags->node, OpkgLoadNode) == ((void *) 0))
                    {
                        node->flags8 |= OPKG_NODE_FLAG_STREAMED;
                        tpool_io_lock();
                        record_emit_driver(node);
                        tpool_io_unlock();
                        node->geom_off = 0;
                        node->verts_off = 0;
                        node->extra_verts_off = 0;
                    }
                    i++;
                }

                if (lod == 4)
                {
                    break;
                }
                group++;
                i++;
            }

        }
    }

}

void opkg_worker_thread(void) {

    s32 i;
    OpkgWorkerEntry *ent;

    for (;;) {
        osRecvMesg(&g_opkg_worker_mq, 0, 1);
        for (i = 0; i < ((OpkgWorkerCtx *)g_opkg_cache)->num_entries; i++) {
            if (F5_PTR_GET(((OpkgWorkerCtx *)g_opkg_cache)->cur_entry, OpkgWorkerEntry) != NULL) {
                ent = F5_PTR_GET(((OpkgWorkerCtx *)g_opkg_cache)->cur_entry, OpkgWorkerEntry);
            } else {
                if (((OpkgWorkerCtx *)g_opkg_cache)->flush_pending != 0) {
                    break;
                }
                ent = &F5_PTR_GET(((OpkgWorkerCtx *)g_opkg_cache)->pages[i / 64], OpkgWorkerEntry)[i % 64];
            }
            if (coldtbl_record_bytes_total() > OPKG_COLDTBL_MIN_FREE_BYTES) {
                if ((ent->flags & OPKG_SLOT_STATE_MASK) == OPKG_SLOT_REQUESTED) {
                    ent->flags |= OPKG_SLOT_LOADING;
                    g_io_activity_flags |= IO_ACT_OPKG_LOAD;
                    opkg_cache_load_entry(ent);
                    g_io_activity_flags &= ~IO_ACT_OPKG_LOAD;
                    ent->flags = (ent->flags & ~(OPKG_SLOT_REQUESTED | OPKG_SLOT_LOADING)) | OPKG_SLOT_LOADED;
                    ((OpkgRegModel *)F5_PTR_GET(ent->obj, u8))->flags44 |= OPKG_MODEL_FLAG_RESIDENT;
                }
            }
            if (F5_PTR_GET(((OpkgWorkerCtx *)g_opkg_cache)->cur_entry, OpkgWorkerEntry) != NULL) {
                F5_PTR_SET(((OpkgWorkerCtx *)g_opkg_cache)->cur_entry, OpkgWorkerEntry, NULL);
                osSendMesg(((OpkgWorkerCtx *)g_opkg_cache)->mqC4, 0, 0);
            }
        }
        if (g_is_indoor_sector_level != 0) {
            world_sector_stream_sync_step();
        }
        if (((OpkgWorkerCtx *)g_opkg_cache)->flush_pending != 0) {
            if (g_is_indoor_sector_level != 0) {
                world_sector_stream_sync_step();
            }
            ((OpkgWorkerCtx *)g_opkg_cache)->flush_pending = 0;
            osSendMesg(((OpkgWorkerCtx *)g_opkg_cache)->mqC4, 0, 0);
        }
        osSendMesg(&g_opkg_worker_mq, 0, 0);
    }
}

void opkg_cache_shutdown(void) {

    osRecvMesg(((PageCacheCtx *)g_opkg_cache)->mqA8, 0, 1);
    engine_task_destroy(F5_PTR_GET(((PageCacheCtx *)g_opkg_cache)->task, void));
}

void opkg_worker_start(void) {

    engine_task_start(F5_PTR_GET(((OpkgTouchCtx *)g_opkg_cache)->task, void));
}

void opkg_cache_touch_model(u8 *model_ptr) {

    s32 i;
    for (i = 0; i < ((OpkgTouchCtx *)g_opkg_cache)->num_entries; i++) {
        OpkgTouchEntry *ent = &F5_PTR_GET(((OpkgTouchCtx *)g_opkg_cache)->pages[i / 64], OpkgTouchEntry)[i % 64];
        if (model_ptr == F5_PTR_GET(ent->obj, u8)) {
            if (ent->flags & OPKG_SLOT_LOADED) {
                ent->flags &= (OPKG_SLOT_REQUESTED | OPKG_SLOT_PINNED);
                ((OpkgRegModel *)model_ptr)->flags44 |= OPKG_MODEL_FLAG_RESIDENT;
            } else {
                ent->flags |= OPKG_SLOT_REQUESTED;
            }
            return;
        }
    }
}

void opkg_chunk_register(u8 chunk_flags, u16 chunk_size, s32 file_offset, void *target_ptr) {

    OpkgChunkRec *ent;
    s16 sz;

    if (F5_PTR_GET(((OpkgChunkCtx *)g_opkg_cache)->chunks[((OpkgChunkCtx *)g_opkg_cache)->num_chunks >> 6], OpkgChunkRec) == NULL) {
        F5_PTR_SET(((OpkgChunkCtx *)g_opkg_cache)->chunks[((OpkgChunkCtx *)g_opkg_cache)->num_chunks >> 6], OpkgChunkRec, heap_alloc(0x300, 0));
    }
    ent = &F5_PTR_GET(((OpkgChunkCtx *)g_opkg_cache)->chunks[((OpkgChunkCtx *)g_opkg_cache)->num_chunks >> 6], OpkgChunkRec)[((OpkgChunkCtx *)g_opkg_cache)->num_chunks & OPKG_PAGE_SLOT_MASK];
    ((OpkgChunkCtx *)g_opkg_cache)->num_chunks++;
    ent->chunk_flags = chunk_flags;
    ent->align_pad = file_offset & OPKG_FILE_ALIGN_MASK;
    sz = (chunk_size + ent->align_pad + OPKG_FILE_ALIGN_MASK) & ~OPKG_FILE_ALIGN_MASK;
    ent->file_offset = file_offset & ~OPKG_FILE_ALIGN_MASK;
    ent->chunk_size = sz;
    F5_PTR_SET(ent->target_ptr, void, target_ptr);
    ((OpkgChunkCtx *)g_opkg_cache)->total_bytes += ent->chunk_size;
}
