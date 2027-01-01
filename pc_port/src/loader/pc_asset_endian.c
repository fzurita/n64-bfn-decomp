/* pc_asset_endian.c — Centralized, format-aware big-endian -> host-endian
 * asset-boundary converter for the native PC port.
 *
 * Architecture:
 *   - PI-DMA (boot_main.c) delivers raw big-endian ROM bytes verbatim, so
 *     zlib/inflate.c decompresses DEFLATE streams natively, libjpeg/f5jpeg.c
 *     decodes JPEG streams natively, and raw byte/texel/sample streams need
 *     zero per-function workarounds in make_compat_copies.py.
 *   - Structured binary assets are converted ONCE, cleanly, at the exact
 *     load boundary via GNU ld --wrap hooks:
 *       1. spawn_boot_asset_tasks           -> root DriveDirEntry[] table
 *       2. drive_dma_read_slot_request /
 *          drive_dma_remainder_chunk_pump   -> volume 8B hdr + DirNode[] TOC
 *       3. res_load_by_name                 -> named resources by format
 *       4. drive_ring_post_read             -> direct readers (txt_*, idx, ...)
 *       5. rom_block_read_wait              -> direct ROM block readers
 */
#define _GNU_SOURCE
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#ifndef _WIN32
#include <dlfcn.h>
#include <zlib.h>
#endif

#include "../../../decomp/include/ovl_enums.h"
#include "../../../decomp/include/script_vm_ops.h"
#include "../../../decomp/include/f5_gfx_flags.h"
#include "../../../decomp/include/bfn_constants.h"

/* ---------------- asset-format record tags & enums ----------------------- */

/* Additional DAT level object record types (ai_flight_path.c / level_objects.c / hud_radar_arrow.c) */
typedef enum PcLevelObjExtType {
    PC_LEVEL_OBJ_PATH_EVT_SCRIPT = 17,   /* 0x11: AI_PATH_EVT_SCRIPT */
    PC_LEVEL_OBJ_PATH_EVT_SPEED  = 18,   /* 0x12: AI_PATH_EVT_SPEED */
    PC_LEVEL_OBJ_PATH_EVT_ORIENT = 19,   /* 0x13: AI_PATH_EVT_ORIENT */
    PC_LEVEL_OBJ_ENTITY_GROUP    = 0x1A, /* 26: 20-member entity group */
    PC_LEVEL_OBJ_HANGAR          = 0x23, /* 35: Hangar craft-select pad (RADAR_HANGAR_MAP_OBJ_ID) */
    PC_LEVEL_OBJ_AMBIENT_FX_26   = 0x26  /* 38: Ambient FX emitter (4 x f32 @+0x64..+0x73) */
} PcLevelObjExtType;

/* LevelDatHeader object list indices (level_objects.c) */
typedef enum PcLevelDatListKind {
    PC_DAT_LIST_MAP_OBJ     = 0, /* LevelMapObj (actors, destructibles, craft, etc.) */
    PC_DAT_LIST_POINT_OBJ   = 1, /* LevelPointObj */
    PC_DAT_LIST_SPLINE_OBJ  = 2, /* LevelSplineObj / UpdatePathDef */
    PC_DAT_LIST_TRIGGER_A   = 3, /* LevelTriggerObj (list A) */
    PC_DAT_LIST_TRIGGER_B   = 4, /* LevelTriggerObj (list B) */
    PC_DAT_LIST_PATH_REGION = 5, /* LevelPathObj / TriggerRegionObj (BSP triggers) */
    PC_DAT_LIST_DIRECT      = 6, /* Header-relative offset list */
    PC_DAT_LIST_COUNT       = 7
} PcLevelDatListKind;

/* Trigger volume geometry shape codes (trigger_volume.c TriggerRegionObj.shape) */
typedef enum PcTriggerShape {
    PC_TRIGGER_SHAPE_BOX    = 6,
    PC_TRIGGER_SHAPE_SPHERE = 7,
    PC_TRIGGER_SHAPE_BSP    = 8
} PcTriggerShape;

/* Trigger BSP node sentinel indices (trigger_volume.c) */
typedef enum PcTriggerBspSentinel {
    PC_TRIGGER_BSP_OUTSIDE = 0xFFFE,
    PC_TRIGGER_BSP_INSIDE  = 0xFFFF
} PcTriggerBspSentinel;

/* Factor 5 N64 texture pixel formats (mirrors F5TexFmt in f5_shared_types.h) */
typedef enum PcTexFmt {
    PC_TEX_FMT_CI4    = 0,
    PC_TEX_FMT_CI8    = 1,
    PC_TEX_FMT_RGBA16 = 2,
    PC_TEX_FMT_RGBA32 = 3,
    PC_TEX_FMT_I4     = 4,
    PC_TEX_FMT_I8     = 5
} PcTexFmt;

/* MusyX sound project group types (sound/proj GROUP_DATA.type) */
typedef enum PcSoundProjGroupType {
    PC_SND_PROJ_GROUP_SONG = 0,
    PC_SND_PROJ_GROUP_FX   = 1
} PcSoundProjGroupType;

/* MusyX song track pattern command sentinels (mirrors SEQ_TRACK_CMD) */
typedef enum PcSeqTrackCmd {
    PC_SEQ_TRACK_LOOP = 0xFFFE,
    PC_SEQ_TRACK_END  = 0xFFFF
} PcSeqTrackCmd;

/* HOB LOD final group index (hob_model_load) */
#define PC_HOB_LOD_LAST_IDX 4u

/* ---------------- scalar swap helpers ------------------------------------ */

static inline uint16_t rd16be(const uint8_t *p)
{
    return (uint16_t)(((uint16_t)p[0] << 8) | p[1]);
}

static inline uint32_t rd32be(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  | (uint32_t)p[3];
}

static inline void wr32le(uint8_t *p, uint32_t v)
{
    memcpy(p, &v, 4);
}

static inline void swap16_at(uint8_t *base, size_t sz, size_t off)
{
    if (off + 2 > sz) return;
    uint16_t v;
    memcpy(&v, base + off, 2);
    v = __builtin_bswap16(v);
    memcpy(base + off, &v, 2);
}

static inline void swap32_at(uint8_t *base, size_t sz, size_t off)
{
    if (off + 4 > sz) return;
    uint32_t v;
    memcpy(&v, base + off, 4);
    v = __builtin_bswap32(v);
    memcpy(base + off, &v, 4);
}

static inline void swap16_span(uint8_t *base, size_t sz, size_t off, size_t count)
{
    for (size_t i = 0; i < count && off + (i + 1) * 2 <= sz; i++)
        swap16_at(base, sz, off + i * 2);
}

static inline void swap32_span(uint8_t *base, size_t sz, size_t off, size_t count)
{
    for (size_t i = 0; i < count && off + (i + 1) * 4 <= sz; i++)
        swap32_at(base, sz, off + i * 4);
}

static int trace_enabled(void)
{
    static int v = -1;
    if (v < 0) {
        const char *e = getenv("PC_ASSET_TRACE");
        v = (e && e[0] == '1') ? 1 : 0;
    }
    return v;
}

/* ---------------- guest mirror globals (from data_symbols.S) ------------- */

typedef struct {
    uint8_t  name[24];
    int32_t  entry_state_s32;
    uint32_t blob_off;
} pc_drive_dir_entry_t; /* sizeof == 0x20 */

typedef struct {
    int32_t  file_off;
    int32_t  raw_size;
    uint32_t stored_size;
    uint8_t  flags;
    uint8_t  pad_d;
    uint16_t size;
    uint8_t  name[16];
} pc_dir_node_t; /* sizeof == 0x20 */

typedef struct {
    uint8_t  mount_load_byte_f0;
    uint8_t  pad_1[0x1F];
    uint32_t image_buf;
    uint32_t blob_base;
    uint32_t node_count;
    uint16_t read_inhibit;
    uint8_t  active;
    uint8_t  pad_2f;
} pc_drive_slot_t; /* sizeof == 0x30 */

typedef struct {
    uint8_t  active;
    uint8_t  pad_1[3];
    uint32_t file;
    int32_t  slot_idx;
} pc_drive_handle_t; /* sizeof == 0x0C */

extern uint32_t         drive_dir_entry_count;
extern uint32_t         drive_dir_table_base;
extern uint32_t         drive_blob_data_base;
extern pc_drive_slot_t  drive_slot_entries[2];
extern pc_drive_handle_t drive_handle_table[16];
extern int32_t          drive_ring_active_slot;
extern uint8_t          drive_dir_seg_count[];
extern uint16_t         drive_xfer_str_count;
extern uint32_t         world_ptr;
extern uint8_t          g_hud_tex_decomp_scratch_buf;

extern int32_t drive_entry_stored_size(int32_t slot, const char *name);
extern int32_t g_data_drive;
extern uint16_t g_string_table_count;

/* Reconstruct full path (e.g. "level/l00/wrld" or "txt_frontend") from a
 * live drive handle by walking its DriveSlot TOC cleanly (lock-free, works
 * for both sync and async opens). */
/* [pcPortPerf] Per-fd cache keyed on (image_buf, file): eliminates O(idx)
 * DirNode tree scan on sequential reads from the same open ROM handle.
 * File-static so save-state restore can invalidate stale cached paths. */
static pthread_mutex_t   g_dma_mu = PTHREAD_MUTEX_INITIALIZER;

static struct {
    uint32_t image_buf;
    uint32_t file;
    char path[96];
    uint8_t len;
} s_fd_cache[16];

static int fd_resolve_path(int32_t fd, char *out, size_t out_sz)
{
    if (fd < 0 || fd >= 16) return 0;
    const pc_drive_handle_t *h = &drive_handle_table[fd];
    if (!h->active || h->slot_idx < 0 || h->slot_idx >= 2) return 0;
    const pc_drive_slot_t *ds = &drive_slot_entries[h->slot_idx];
    if (!ds->active || !ds->image_buf || !h->file) return 0;
    if (h->file < ds->image_buf) return 0;
    pthread_mutex_lock(&g_dma_mu);
    if (s_fd_cache[fd].file == h->file && s_fd_cache[fd].image_buf == ds->image_buf &&
        s_fd_cache[fd].len > 0) {
        size_t n = s_fd_cache[fd].len;
        if (n >= out_sz) n = out_sz - 1;
        memcpy(out, s_fd_cache[fd].path, n);
        out[n] = '\0';
        pthread_mutex_unlock(&g_dma_mu);
        return 1;
    }
    pthread_mutex_unlock(&g_dma_mu);
    uint32_t idx = (h->file - ds->image_buf) / sizeof(pc_dir_node_t);
    if (idx >= ds->node_count) return 0;

    const pc_dir_node_t *nodes = (const pc_dir_node_t *)(uintptr_t)ds->image_buf;
    const char *parts[8];
    uint32_t end_stack[8];
    int depth = 0;

    for (uint32_t i = 0; i <= idx; i++) {
        while (depth > 0 && i >= end_stack[depth - 1])
            depth--;
        if (i == idx) {
            size_t pos = 0;
            for (int d = 0; d < depth; d++) {
                size_t n = strnlen(parts[d], 16);
                if (pos + n + 2 >= out_sz) break;
                memcpy(out + pos, parts[d], n);
                pos += n;
                out[pos++] = '/';
            }
            size_t n = strnlen((const char *)nodes[i].name, 16);
            if (pos + n + 1 < out_sz) {
                memcpy(out + pos, nodes[i].name, n);
                pos += n;
            }
            out[pos] = '\0';
            if (pos > 0 && pos < sizeof(s_fd_cache[fd].path)) {
                pthread_mutex_lock(&g_dma_mu);
                s_fd_cache[fd].image_buf = ds->image_buf;
                s_fd_cache[fd].file = h->file;
                memcpy(s_fd_cache[fd].path, out, pos + 1);
                s_fd_cache[fd].len = (uint8_t)pos;
                pthread_mutex_unlock(&g_dma_mu);
            }
            return 1;
        }
        if (nodes[i].flags & 0x80) {
            if (depth < 8) {
                parts[depth] = (const char *)nodes[i].name;
                end_stack[depth] = i + ((uint32_t)nodes[i].size >> 5);
                depth++;
            }
        }
    }
    return 0;
}

/* ---------------- 1. Root directory table & mounted TOC ------------------ */

extern void __real_spawn_boot_asset_tasks(void);
void __wrap_spawn_boot_asset_tasks(void)
{
    __real_spawn_boot_asset_tasks();
    if (drive_dir_table_base && drive_dir_entry_count > 0 &&
        drive_dir_entry_count <= 64) {
        uint8_t *base = (uint8_t *)(uintptr_t)drive_dir_table_base;
        size_t total = (size_t)drive_dir_entry_count * sizeof(pc_drive_dir_entry_t);
        for (uint32_t i = 0; i < drive_dir_entry_count; i++) {
            size_t off = (size_t)i * sizeof(pc_drive_dir_entry_t);
            swap32_at(base, total, off + 0x18); /* entry_state_s32 */
            swap32_at(base, total, off + 0x1C); /* blob_off */
        }
        if (trace_enabled())
            fprintf(stderr, "[pc_asset] root DriveDirEntry[%u] converted @0x%08x\n",
                    drive_dir_entry_count, drive_dir_table_base);
    }
}

typedef struct {
    uint32_t cart_addr;
    uint8_t *buf;
    uint32_t len;
} pc_dma_slot_rec_t;

static pc_dma_slot_rec_t g_dma_slots[8];

extern int32_t __real_drive_dma_read_slot_request(uint32_t cart, uint8_t *buf, uint32_t len);
int32_t __wrap_drive_dma_read_slot_request(uint32_t cart, uint8_t *buf, uint32_t len)
{
    int32_t slot = __real_drive_dma_read_slot_request(cart, buf, len);
    if (slot >= 0 && slot < 8) {
        pthread_mutex_lock(&g_dma_mu);
        g_dma_slots[slot].cart_addr = cart;
        g_dma_slots[slot].buf       = buf;
        g_dma_slots[slot].len       = len;
        pthread_mutex_unlock(&g_dma_mu);
    }
    return slot;
}

extern void __real_drive_dma_remainder_chunk_pump(int32_t slot);
void __wrap_drive_dma_remainder_chunk_pump(int32_t slot)
{
    __real_drive_dma_remainder_chunk_pump(slot);
    if (slot < 0 || slot >= 8) return;

    pc_dma_slot_rec_t rec;
    pthread_mutex_lock(&g_dma_mu);
    rec = g_dma_slots[slot];
    g_dma_slots[slot].buf = NULL;
    pthread_mutex_unlock(&g_dma_mu);
    if (!rec.buf || rec.len == 0) return;

    /* Case A: 8-byte volume header read in drive_mount_load */
    if (rec.len == 8 && drive_dir_table_base && drive_dir_entry_count > 0) {
        const pc_drive_dir_entry_t *ents =
            (const pc_drive_dir_entry_t *)(uintptr_t)drive_dir_table_base;
        for (uint32_t i = 0; i < drive_dir_entry_count; i++) {
            if (rec.cart_addr == drive_blob_data_base + ents[i].blob_off) {
                swap32_span(rec.buf, 8, 0, 2);
                if (trace_enabled()) {
                    uint32_t d_off, d_sz;
                    memcpy(&d_off, rec.buf, 4);
                    memcpy(&d_sz,  rec.buf + 4, 4);
                    fprintf(stderr, "[pc_asset] volume hdr '%.*s' -> d_off=0x%x d_sz=0x%x\n",
                            24, ents[i].name, d_off, d_sz & 0x7FFFFFFFu);
                }
                return;
            }
        }
    }

    /* Case B: mounted volume TOC (DirNode[]) read in drive_mount_load */
    for (int s = 0; s < 2; s++) {
        if (drive_slot_entries[s].active &&
            drive_slot_entries[s].image_buf == (uint32_t)(uintptr_t)rec.buf &&
            drive_slot_entries[s].node_count * sizeof(pc_dir_node_t) == rec.len) {
            uint32_t n = drive_slot_entries[s].node_count;
            for (uint32_t i = 0; i < n; i++) {
                size_t off = (size_t)i * sizeof(pc_dir_node_t);
                swap32_at(rec.buf, rec.len, off + 0x00); /* file_off */
                swap32_at(rec.buf, rec.len, off + 0x04); /* raw_size */
                swap32_at(rec.buf, rec.len, off + 0x08); /* stored_size */
                /* +0x0C flags (u8), +0x0D pad_d (u8) raw */
                swap16_at(rec.buf, rec.len, off + 0x0E); /* size (u16) */
                /* +0x10..+0x1F name[16] raw */
            }
            pthread_mutex_lock(&g_dma_mu);
            memset(s_fd_cache, 0, sizeof(s_fd_cache));
            pthread_mutex_unlock(&g_dma_mu);
            if (trace_enabled())
                fprintf(stderr, "[pc_asset] TOC slot=%d DirNode[%u] converted @0x%08x\n",
                        s, n, drive_slot_entries[s].image_buf);
            return;
        }
    }
}

/* ---------------- 2. Format-specific asset converters -------------------- */

/* gamesave: PakCfg (32 B) */
static void swap_gamesave(uint8_t *buf, size_t sz)
{
    if (sz < 0x10) return;
    /* +0x00 u32 f0 ("NIJE" magic - check if byte or word),
     * +0x04 s32 eeprom_data_size, +0x08 u32 entry_data_size,
     * +0x0C u16 fc, +0x0E u16 entry_count */
    swap32_at(buf, sz, 0x00);
    swap32_at(buf, sz, 0x04);
    swap32_at(buf, sz, 0x08);
    swap16_at(buf, sz, 0x0C);
    swap16_at(buf, sz, 0x0E);
}

/* fonts/*: 256 x GlyphDesc (8 B: u16 offset, 6 x u8) + 10 B tail + raw pixels */
static void swap_font(uint8_t *buf, size_t sz)
{
    for (size_t i = 0; i < 256 && i * 8 + 2 <= sz; i++)
        swap16_at(buf, sz, i * 8);
}

/* backdrop/*: JPEG (FF D8) raw; non-JPEG = 16 B TextPageDim header + raw texels */
static void swap_backdrop(uint8_t *buf, size_t sz)
{
    if (sz >= 2 && buf[0] == 0xFF && buf[1] == 0xD8)
        return; /* JPEG: libjpeg/f5jpeg reads raw BE bytes natively */
    if (sz < 16)
        return;
    swap32_at(buf, sz, 0x00); /* flags */
    swap32_at(buf, sz, 0x04); /* unk / pad */
    swap16_at(buf, sz, 0x08); /* w */
    swap16_at(buf, sz, 0x0A); /* h */
    /* +0x0C..+0x0F: TexRmFileHdr stores raw { u8 r, g, b, padF }; keep in byte order. */
}

/* sound/sdir: SDIR_DATA[n] (28 B each) terminated by id == 0xFFFF */
static void swap_sound_sdir(uint8_t *buf, size_t sz)
{
    size_t off = 0;
    while (off + 2 <= sz) {
        uint16_t id = rd16be(buf + off);
        if (id == 0xFFFFu)
            break;
        if (off + 28 > sz)
            break;
        swap16_at(buf, sz, off + 0x00); /* id */
        swap16_at(buf, sz, off + 0x02); /* ref_cnt */
        swap32_at(buf, sz, off + 0x04); /* offset */
        swap32_at(buf, sz, off + 0x08); /* addr */
        swap32_at(buf, sz, off + 0x0C); /* header.info */
        swap32_at(buf, sz, off + 0x10); /* header.length */
        swap32_at(buf, sz, off + 0x14); /* header.loopOffset */
        swap32_at(buf, sz, off + 0x18); /* header.loopLength */
        off += 28;
    }
}

/* sound/pool: POOL_DATA header + macro/curve/keymap/layer MEM_DATA chains */
static void swap_sound_pool(uint8_t *buf, size_t sz)
{
    if (sz < 16) return;
    uint32_t macro_off  = rd32be(buf + 0x00);
    uint32_t curve_off  = rd32be(buf + 0x04);
    uint32_t keymap_off = rd32be(buf + 0x08);
    uint32_t layer_off  = rd32be(buf + 0x0C);
    swap32_span(buf, sz, 0, 4);

    /* 1. macro chain: MEM_DATA hdr (8 B) + MSTEP[] (u32 para[2]) */
    size_t cur = macro_off;
    while (cur + 4 <= sz) {
        uint32_t nxt = rd32be(buf + cur);
        if (nxt == 0xFFFFFFFFu) break;
        if (nxt < 8 || cur + nxt > sz) break;
        swap32_at(buf, sz, cur + 0);
        swap16_at(buf, sz, cur + 4);
        swap16_at(buf, sz, cur + 6);
        swap32_span(buf, sz, cur + 8, (nxt - 8) / 4);
        cur += nxt;
    }

    /* 2. curve chain: MEM_DATA hdr (8 B) + payload.
     * MusyX stores 8-byte ADSR tables (nxt == 16) in LE in ROM and
     * synthmacros.c:1206-1209 unconditionally byte-swaps all 4 u16 fields;
     * swap them here so synthmacros.c's bswap yields host-LE on x86_64.
     * 128-byte volume curves (nxt == 136) are raw u8[128]. */
    cur = curve_off;
    while (cur + 4 <= sz) {
        uint32_t nxt = rd32be(buf + cur);
        if (nxt == 0xFFFFFFFFu) break;
        if (nxt < 8 || cur + nxt > sz) break;
        swap32_at(buf, sz, cur + 0);
        swap16_at(buf, sz, cur + 4);
        swap16_at(buf, sz, cur + 6);
        if (nxt == 16u) {
            swap16_span(buf, sz, cur + 8, 4);
        }
        cur += nxt;
    }

    /* 3. keymap chain: MEM_DATA hdr (8 B) + 128 x KEYMAP (8 B each) */
    cur = keymap_off;
    while (cur + 4 <= sz) {
        uint32_t nxt = rd32be(buf + cur);
        if (nxt == 0xFFFFFFFFu) break;
        if (nxt < 8 || cur + nxt > sz) break;
        swap32_at(buf, sz, cur + 0);
        swap16_at(buf, sz, cur + 4);
        swap16_at(buf, sz, cur + 6);
        for (size_t p = cur + 8; p + 8 <= cur + nxt; p += 8) {
            swap16_at(buf, sz, p + 0); /* id */
            /* +2 transpose (s8), +3 panning (u8) raw */
            swap16_at(buf, sz, p + 4); /* prioOffset */
            /* +6..+7 reserved raw */
        }
        cur += nxt;
    }

    /* 4. layer chain: MEM_DATA hdr (8 B) + u32 num + num x LAYER (12 B each) */
    cur = layer_off;
    while (cur + 4 <= sz) {
        uint32_t nxt = rd32be(buf + cur);
        if (nxt == 0xFFFFFFFFu) break;
        if (nxt < 12 || cur + nxt > sz) break;
        uint32_t num = rd32be(buf + cur + 8);
        swap32_at(buf, sz, cur + 0);
        swap16_at(buf, sz, cur + 4);
        swap16_at(buf, sz, cur + 6);
        swap32_at(buf, sz, cur + 8);
        for (uint32_t i = 0; i < num; i++) {
            size_t p = cur + 12 + (size_t)i * 12;
            if (p + 12 > cur + nxt) break;
            swap16_at(buf, sz, p + 0); /* id */
            /* +2 keyLow, +3 keyHigh, +4 transpose, +5 volume raw */
            swap16_at(buf, sz, p + 6); /* prioOffset */
            /* +8 panning, +9..+11 reserved raw */
        }
        cur += nxt;
    }
}

/* Helper: mark swapped byte ranges to prevent double-swapping shared tables */
static void swap_u16_list_until_ffff(uint8_t *buf, uint8_t *vis, size_t sz, uint32_t off)
{
    size_t p = off;
    while (p + 2 <= sz) {
        if (vis[p]) break;
        uint16_t v = rd16be(buf + p);
        vis[p] = 1;
        if (v == 0xFFFFu) break;
        swap16_at(buf, sz, p);
        p += 2;
    }
}

/* sound/proj: GROUP_DATA chain + ID lists + FX_DATA/FX_TAB + PAGE_N64 + MIDISETUP_N64 */
static void swap_sound_proj(uint8_t *buf, size_t sz)
{
    uint8_t *vis = calloc(sz ? sz : 1, 1);
    if (!vis) return;

    size_t off = 0;
    while (off + 4 <= sz) {
        uint32_t nxt = rd32be(buf + off);
        if (nxt == 0xFFFFFFFFu) break;
        if (off + 32 > sz || nxt <= off || nxt > sz) break;

        uint16_t gtype  = rd16be(buf + off + 0x06);
        uint32_t mac_o  = rd32be(buf + off + 0x08);
        uint32_t smp_o  = rd32be(buf + off + 0x0C);
        uint32_t crv_o  = rd32be(buf + off + 0x10);
        uint32_t kmp_o  = rd32be(buf + off + 0x14);
        uint32_t lyr_o  = rd32be(buf + off + 0x18);

        swap32_at(buf, sz, off + 0x00); /* nextOff */
        swap16_at(buf, sz, off + 0x04); /* id */
        swap16_at(buf, sz, off + 0x06); /* type */
        swap32_span(buf, sz, off + 0x08, 5);

        swap_u16_list_until_ffff(buf, vis, sz, mac_o);
        swap_u16_list_until_ffff(buf, vis, sz, smp_o);
        swap_u16_list_until_ffff(buf, vis, sz, crv_o);
        swap_u16_list_until_ffff(buf, vis, sz, kmp_o);
        swap_u16_list_until_ffff(buf, vis, sz, lyr_o);

        if (gtype == PC_SND_PROJ_GROUP_FX) {
            /* FX group: tableOff -> FX_DATA { u16 num, u16 res, FX_TAB fx[num] } */
            uint32_t tbl_o = rd32be(buf + off + 0x1C);
            swap32_at(buf, sz, off + 0x1C);
            if (tbl_o + 4 <= sz && !vis[tbl_o]) {
                uint16_t num = rd16be(buf + tbl_o);
                vis[tbl_o] = 1;
                swap16_at(buf, sz, tbl_o + 0);
                swap16_at(buf, sz, tbl_o + 2);
                for (uint32_t i = 0; i < num; i++) {
                    size_t fp = tbl_o + 4 + (size_t)i * 10; /* sizeof(FX_TAB) == 10 */
                    if (fp + 10 > sz) break;
                    swap16_at(buf, sz, fp + 0); /* id */
                    swap16_at(buf, sz, fp + 2); /* macro */
                    /* +4..+9: 6 x u8 raw */
                }
            }
        } else if (gtype == PC_SND_PROJ_GROUP_SONG && off + 40 <= sz) {
            /* Song group: normpageOff, drumpageOff, midiSetupOff */
            uint32_t norm_o = rd32be(buf + off + 0x1C);
            uint32_t drum_o = rd32be(buf + off + 0x20);
            uint32_t midi_o = rd32be(buf + off + 0x24);
            swap32_span(buf, sz, off + 0x1C, 3);

            uint32_t pages[2] = { norm_o, drum_o };
            for (int k = 0; k < 2; k++) {
                size_t p = pages[k];
                if (p == 0 || p >= nxt || vis[p]) continue;
                vis[p] = 1;
                while (p + 6 <= nxt) {
                    uint8_t idx = buf[p + 4]; /* PAGE_N64.index */
                    swap16_at(buf, sz, p + 0); /* macro */
                    p += 6;
                    if (idx == 0xFFu) break;
                }
            }
            if (midi_o != 0 && midi_o < nxt && !vis[midi_o]) {
                vis[midi_o] = 1;
                size_t p = midi_o;
                while (p + 84 <= nxt) {
                    uint16_t sid = rd16be(buf + p);
                    if (sid == 0xFFFFu) break;
                    swap16_at(buf, sz, p + 0); /* songId */
                    swap16_at(buf, sz, p + 2); /* reserved */
                    /* +4..+83: 16 x 5 u8 channel defaults raw */
                    p += 84;
                }
            }
        }
        off = nxt;
    }
    free(vis);
}

/* sound/s_XXX: MusyX ARR_N64 song file (verified against musyx/runtime/seq.c) */
static void swap_sound_song(uint8_t *buf, size_t sz)
{
    if (sz < 24) return;
    uint32_t tTab   = rd32be(buf + 0x00);
    uint32_t pTab   = rd32be(buf + 0x04);
    /* tmTab (+0x08) points to 38 raw u8 MIDI channel indices — DO NOT swap! */
    uint32_t mTrack = rd32be(buf + 0x0C);
    /* +0x10 info (bpm), +0x14 loopPoint */
    swap32_span(buf, sz, 0, 6);

    uint8_t *vis = calloc(sz ? sz : 1, 1);
    if (!vis) return;

    int32_t max_pat = -1;

    /* tTab: 64 x u32 track offsets -> TENTRY_N64[] (12 B each, end pattern==0xFFFF) */
    if (tTab && tTab + 64 * 4 <= sz) {
        for (int i = 0; i < 64; i++) {
            uint32_t toff = rd32be(buf + tTab + i * 4);
            swap32_at(buf, sz, tTab + i * 4);
            if (toff && toff < sz && !vis[toff]) {
                vis[toff] = 1;
                size_t p = toff;
                while (p + 12 <= sz) {
                    uint16_t pat = rd16be(buf + p + 8);
                    swap32_at(buf, sz, p + 0); /* time */
                    /* +4 prgChange (u8), +5 velocity (u8) raw */
                    swap16_at(buf, sz, p + 6); /* pad (u16) */
                    swap16_at(buf, sz, p + 8); /* pattern (u16) */
                    if (pat == PC_SEQ_TRACK_END) {
                        break;
                    } else if (pat == PC_SEQ_TRACK_LOOP) {
                        /* Loop-back terminator entry: *(u16 *)&te->transpose is u16 target index */
                        swap16_at(buf, sz, p + 10);
                        break;
                    } else {
                        if ((int32_t)pat > max_pat)
                            max_pat = (int32_t)pat;
                        /* +10 transpose (s8), +11 velocityAdd (s8) raw */
                    }
                    p += 12;
                }
            }
        }
    }

    /* mTrack: MTRACK_DATA_N64[] (u32 time, u32 bpm), terminated by time==0xFFFFFFFF */
    if (mTrack && mTrack < sz) {
        size_t p = mTrack;
        while (p + 4 <= sz) {
            uint32_t t = rd32be(buf + p);
            if (t == 0xFFFFFFFFu) break;
            if (p + 8 > sz) break;
            swap32_at(buf, sz, p + 0);
            swap32_at(buf, sz, p + 4);
            p += 8;
        }
    }

    /* pTab: pattern offset table -> u32[n_pats] -> SEQ_PATTERN { u32 headerLen,
     * u32 pitchBend (raw byte stream), u32 modulation (raw byte stream),
     * NOTE_DATA noteData[] starting at +12 } */
    if (pTab && pTab < sz && max_pat >= 0) {
        size_t n_slots = (size_t)(max_pat + 1);
        for (size_t idx = 0; idx < n_slots && (size_t)pTab + (idx + 1) * 4 <= sz; idx++) {
            uint32_t poff = rd32be(buf + pTab + idx * 4);
            swap32_at(buf, sz, pTab + idx * 4);
            if (poff >= 24 && (size_t)poff + 12 <= sz && !vis[poff]) {
                vis[poff] = 1;
                swap32_span(buf, sz, poff, 3); /* headerLen, pitchBend, modulation */
                size_t np = poff + 12;
                while (np + 4 <= sz) {
                    uint8_t k = buf[np + 2];
                    uint8_t v = buf[np + 3];
                    swap16_at(buf, sz, np + 0); /* NOTE_DATA.time */
                    if (k == 0xFFu && v == 0xFFu)
                        break;
                    if (((k & 0x80u) && (v == 0u || v == 1u || (v & 0x80u))) ||
                        (k == 0u && v == 0u)) {
                        np += 4;
                    } else {
                        swap16_at(buf, sz, np + 4); /* NOTE_DATA.length */
                        np += 6;
                    }
                }
            }
        }
    }
    free(vis);
}

static void swap_ai_script_weapon(uint8_t *buf, size_t sz, uint32_t off,
                                  uint32_t extra_off)
{
    if (extra_off > sz - off || sz - off - extra_off < 0x28)
        return;
    uint32_t p = off + extra_off;
    /* AiScriptWeaponDef.forced_target_word (+0x00) is a 32-bit word also read via
     * AiScriptWeaponHighView.flags (low 16 bits, fixed under #ifdef PC_PORT in ai_targeting.c).
     * Swap all 4 bytes as a normal u32 so 0x0000FFFF tests match N64 semantics. */
    swap32_at(buf, sz, p + 0x00);
    for (uint32_t q = 0x04; q < 0x28; q += 4)
        swap32_at(buf, sz, p + q);
}

static void swap_script_rules(uint8_t *buf, const uint8_t *raw, size_t sz);

static void swap_script_rules_at(uint8_t *buf, const uint8_t *raw, size_t sz,
                                 uint8_t *script_vis, uint32_t abs_off)
{
    if (abs_off == 0 || abs_off >= sz || script_vis[abs_off])
        return;
    script_vis[abs_off] = 1;
    swap_script_rules(buf + abs_off, raw + abs_off, sz - abs_off);
}

static void swap_trigger_region_body(uint8_t *buf, const uint8_t *raw, size_t sz,
                                     uint8_t *vis, uint8_t *script_vis,
                                     uint32_t off, uint16_t obj_type,
                                     int header_already_swapped)
{
    uint32_t td_off = 0;
    switch (obj_type) {
    case LEVEL_OBJ_TRIGGER_SPHERE:
        td_off = 0x28;
        break;
    case LEVEL_OBJ_TRIGGER_BOX:
        td_off = 0x3c;
        break;
    case LEVEL_OBJ_TRIGGER_CYLINDER:
    case LEVEL_OBJ_TRIGGER_CAPSULE:
        td_off = 0x34;
        break;
    default:
        return;
    }
    if (!header_already_swapped) {
        swap16_at(buf, sz, off + 0x00);
        swap16_at(buf, sz, off + 0x04); /* obj_id (1-based list6 index) */
        swap16_at(buf, sz, off + 0x06);
        swap32_at(buf, sz, off + 0x0c);
    }
    uint8_t shape = raw[off + 0x02];
    for (uint32_t p = 0x10; p < 0x1c; p += 4)
        swap32_at(buf, sz, off + p); /* pos */
    if (!header_already_swapped) {
        swap32_at(buf, sz, off + 0x1c); /* radius or planes rel */
        swap32_at(buf, sz, off + 0x24); /* data24 (BSP nodes rel) */
    }
    if (shape == PC_TRIGGER_SHAPE_BOX && off + 0x34 <= sz) {
        for (uint32_t p = 0x28; p < 0x34; p += 4)
            swap32_at(buf, sz, off + p); /* box_size */
    } else if (obj_type == LEVEL_OBJ_TRIGGER_CAPSULE && off + 0x2c <= sz) {
        swap32_at(buf, sz, off + 0x28); /* poly_off */
    }
    if (shape == PC_TRIGGER_SHAPE_BSP && off + 0x28 <= sz) {
        uint32_t planes_rel = rd32be(raw + off + 0x1c);
        uint32_t nodes_rel = rd32be(raw + off + 0x24);
        uint32_t max_plane = 0;
        int has_plane = 0;
        if (nodes_rel != 0 && nodes_rel <= sz - off) {
            size_t nbase = (size_t)off + nodes_rel;
            size_t p = nbase;
            size_t max_node = 0;
            while (p + 4 <= sz) {
                uint16_t pidx = rd16be(raw + p);
                uint16_t fidx = rd16be(raw + p + 2);
                if (!vis[p]) {
                    vis[p] = 1;
                    swap16_at(buf, sz, p);
                    swap16_at(buf, sz, p + 2);
                }
                if (pidx != PC_TRIGGER_BSP_INSIDE && pidx != PC_TRIGGER_BSP_OUTSIDE) {
                    if (!has_plane || pidx > max_plane) {
                        max_plane = pidx;
                        has_plane = 1;
                    }
                    if (fidx != PC_TRIGGER_BSP_INSIDE && fidx != PC_TRIGGER_BSP_OUTSIDE &&
                        fidx > max_node)
                        max_node = fidx;
                    p += 4;
                } else {
                    size_t cur_idx = (p - nbase) / 4;
                    if (cur_idx >= max_node)
                        break;
                    p += 4;
                }
            }
            if (obj_type == LEVEL_OBJ_TRIGGER_CAPSULE && off + 0x2c <= sz) {
                uint32_t poly_off = rd32be(raw + off + 0x28);
                if (poly_off <= (sz - nbase) / 4) {
                    size_t poly_abs = nbase + (size_t)poly_off * 4u;
                    if (poly_abs + 4 <= sz && !vis[poly_abs]) {
                        uint32_t cnt = rd32be(raw + poly_abs);
                        vis[poly_abs] = 1;
                        swap32_at(buf, sz, poly_abs);
                        if (cnt <= (sz - poly_abs - 4) / 12u) {
                            for (uint32_t j = 0; j < cnt * 3u; j++)
                                swap32_at(buf, sz, poly_abs + 4 + (size_t)j * 4u);
                        }
                    }
                }
            }
        }
        if (has_plane && planes_rel != 0 && planes_rel <= sz - off) {
            size_t pbase = (size_t)off + planes_rel;
            size_t nplanes = (size_t)max_plane + 1u;
            if (nplanes <= (sz - pbase) / 16u) {
                for (size_t j = 0; j < nplanes; j++) {
                    size_t pa = pbase + j * 16u;
                    if (!vis[pa]) {
                        vis[pa] = 1;
                        for (size_t k = 0; k < 16u; k += 4)
                            swap32_at(buf, sz, pa + k);
                    }
                }
            }
        }
    }
    if (off + td_off + 0x38 <= sz) {
        for (uint32_t p = 0; p < 0x38; p += 4)
            swap32_at(buf, sz, off + td_off + p);
        uint32_t enter_msg = rd32be(raw + off + td_off + 0x20);
        uint32_t exit_msg = rd32be(raw + off + td_off + 0x34);
        if (enter_msg != 0 && enter_msg <= sz - off)
            swap_script_rules_at(buf, raw, sz, script_vis, off + enter_msg);
        if (exit_msg != 0 && exit_msg <= sz - off)
            swap_script_rules_at(buf, raw, sz, script_vis, off + exit_msg);
    }
    if (obj_type == LEVEL_OBJ_TRIGGER_CAPSULE && off + 0x78 <= sz) {
        for (uint32_t p = 0x6c; p < 0x78; p += 4)
            swap32_at(buf, sz, off + p); /* wall_mode, wall_flag, wall_ref */
    }
}

static void swap_level_dat_obj(uint8_t *buf, const uint8_t *raw, size_t sz,
                               uint8_t *vis, uint8_t *script_vis,
                               uint32_t off, uint32_t kind)
{
    if (off >= sz || vis[off]) return;
    vis[off] = 1;
    uint16_t obj_type = rd16be(raw + off);
    int player_start = 0;
    if (obj_type == LEVEL_OBJ_PLAYER_SPAWN && off + 0x10 <= sz) {
        uint32_t name_off = rd32be(raw + off + 0x0c);
        if (name_off != 0 && name_off <= sz - off &&
            sizeof("player_StartPosition") <= sz - off - name_off &&
            memcmp(raw + off + name_off, "player_StartPosition",
                   sizeof("player_StartPosition")) == 0) {
            player_start = 1;
        }
    }
    switch (kind) {
    case PC_DAT_LIST_MAP_OBJ: /* LevelMapObj */
        if (off + 0x64 > sz) return;
        swap16_at(buf, sz, off + 0x00);
        swap16_at(buf, sz, off + 0x04); /* obj_id (1-based list6 index) */
        swap32_at(buf, sz, off + 0x0c); /* name_ptr */
        for (uint32_t p = 0x10; p < 0x1c; p += 4)
            swap32_at(buf, sz, off + p); /* pos */
        swap32_at(buf, sz, off + 0x34); /* extra_ptr (trigger list) */
        {
            uint32_t extra_rel = rd32be(raw + off + 0x34);
            if (extra_rel != 0 && extra_rel <= sz - off) {
                for (size_t p = (size_t)off + extra_rel; p + 4 <= sz; p += 4) {
                    uint32_t v = rd32be(raw + p);
                    if (!vis[p]) {
                        vis[p] = 1;
                        swap32_at(buf, sz, p);
                    }
                    if (v == INVALID_HANDLE_U32)
                        break;
                }
            }
        }
        swap32_at(buf, sz, off + 0x38); /* actor_id */
        swap32_at(buf, sz, off + 0x3c); /* flags */
        swap32_at(buf, sz, off + 0x40); /* max_health */
        swap32_at(buf, sz, off + 0x4c); /* name */
        /* InitMapObjDef overlays the nominal padding at 0x1c..0x33:
         * rotX/rotY/rotZ and scaleX/scaleY/scaleZ are all big-endian
         * floats, not padding. */
        for (uint32_t p = 0x1c; p <= 0x30; p += 4)
            swap32_at(buf, sz, off + p);
        for (uint32_t p = 0x50; p < 0x64; p += 4)
            swap32_at(buf, sz, off + p); /* lod[5] */
        if (player_start) {
            /* RespawnStartObj/LevelStartObj overlay: bounds and script
             * offset are big-endian fields in the DAT record. */
            swap32_at(buf, sz, off + 0x64); /* min_y */
            swap32_at(buf, sz, off + 0x68); /* max_y */
            swap32_at(buf, sz, off + 0x70); /* script_offset */
            if (off + 0x74 <= sz) {
                uint32_t soff = rd32be(raw + off + 0x70);
                if (soff != 0 && soff <= sz - off)
                    swap_script_rules_at(buf, raw, sz, script_vis, off + soff);
            }
        }
        /* level_obj_get_spawn_cond(): common 0x1C-byte spawn_cond/AI header at
         * +0x64..+0x7F (def_flags, script offsets, max_health @+0x78, faction @+0x7C)
         * for all 21 actor/destructible LevelMapObj types. */
        switch (obj_type) {
        case LEVEL_OBJ_DESTRUCTIBLE:
        case LEVEL_OBJ_DROID_FIGHTER:
        case LEVEL_OBJ_DROID_BOMBER:
        case LEVEL_OBJ_MISSION_OBJ:
        case LEVEL_OBJ_BDROID:
        case LEVEL_OBJ_DROIDEKA:
        case LEVEL_OBJ_STAP:
        case LEVEL_OBJ_AAT:
        case LEVEL_OBJ_MISSION_OBJ_ALT:
        case LEVEL_OBJ_TURRET_LASER:
        case LEVEL_OBJ_TURRET_LASER_WALL:
        case LEVEL_OBJ_TURRET_LASER_SPACE:
        case LEVEL_OBJ_TURRET_MISSILE:
        case LEVEL_OBJ_TURRET_MISSILE_WALL:
        case PC_LEVEL_OBJ_HANGAR:
        case LEVEL_OBJ_MINE:
        case LEVEL_OBJ_CROWD_PERSON:
        case LEVEL_OBJ_DSPHERE:
        case LEVEL_OBJ_POWERUP:
        case LEVEL_OBJ_TURRET_QUAD_LASER:
        case LEVEL_OBJ_AI_CRAFT:
        case LEVEL_OBJ_SMUGGLER_FIGHTER:
            for (uint32_t p = 0x64; p < 0x80; p += 4)
                swap32_at(buf, sz, off + p);
            if (off + 0x78 <= sz) {
                uint32_t soff = rd32be(raw + off + 0x74);
                if (soff != 0 && soff <= sz - off)
                    swap_script_rules_at(buf, raw, sz, script_vis, off + soff);
            }
            if (obj_type == LEVEL_OBJ_DESTRUCTIBLE && off + 0x8c <= sz) {
                /* DestructMapObjDef: vis_rule @+0x80, destruct_type @+0x84, keep_coll @+0x88 */
                swap32_at(buf, sz, off + 0x80);
                swap32_at(buf, sz, off + 0x84);
                swap32_at(buf, sz, off + 0x88);
            } else if (obj_type == PC_LEVEL_OBJ_HANGAR && off + 0x84 <= sz) {
                /* RadarMedalFlagInfo (0x23 Hangar): enable/script flag id @+0x80 */
                swap32_at(buf, sz, off + 0x80);
            } else if (obj_type == LEVEL_OBJ_DSPHERE && off + 0x84 <= sz) {
                /* InitMsg27 (LEVEL_OBJ_DSPHERE): link_word @+0x80 */
                swap32_at(buf, sz, off + 0x80);
            }
            break;
        case PC_LEVEL_OBJ_AMBIENT_FX_26:
            /* Type 0x26: 4 x f32 parameters @+0x64..+0x73 */
            if (off + 0x74 <= sz) {
                for (uint32_t p = 0x64; p < 0x74; p += 4)
                    swap32_at(buf, sz, off + p);
            }
            break;
        case PC_LEVEL_OBJ_PATH_EVT_SCRIPT:
            /* PathEventDef (AI_PATH_EVT_SCRIPT): +0x68..+0x84 (0x88 bytes) */
            for (uint32_t p = 0x68; p < 0x88; p += 4)
                swap32_at(buf, sz, off + p);
            if (off + 0x88 <= sz) {
                uint32_t soff = rd32be(raw + off + 0x84);
                if (soff != 0 && soff <= sz - off)
                    swap_script_rules_at(buf, raw, sz, script_vis, off + soff);
            }
            break;
        case PC_LEVEL_OBJ_PATH_EVT_SPEED:
        case PC_LEVEL_OBJ_PATH_EVT_ORIENT:
            /* PathEventDef (AI_PATH_EVT_SPEED/ORIENT): +0x68..+0x80 (0x84 bytes) */
            for (uint32_t p = 0x68; p < 0x84; p += 4)
                swap32_at(buf, sz, off + p);
            break;
        case PC_LEVEL_OBJ_ENTITY_GROUP:
            /* Entity group: 20 s32 member indices at +0x64..+0xB3 */
            if (off + 0xb4 <= sz) {
                for (uint32_t p = 0x64; p < 0xb4; p += 4)
                    swap32_at(buf, sz, off + p);
            }
            break;
        case LEVEL_OBJ_WINDMILL:
            /* WindmillEventArg: max_health @+0x64, rot_var_tag @+0x68 */
            if (off + 0x6c <= sz) {
                swap32_at(buf, sz, off + 0x64);
                swap32_at(buf, sz, off + 0x68);
            }
            break;
        case LEVEL_OBJ_STATIC_CONTROL_CORE:
            /* CoreStaticDef: max_health @+0x64, keep_coll @+0x68 */
            if (off + 0x6c <= sz) {
                swap32_at(buf, sz, off + 0x64);
                swap32_at(buf, sz, off + 0x68);
            }
            break;
        case LEVEL_OBJ_BANNER:
            /* BannerClothDef: f32 wind_scale @+0x68 */
            if (off + 0x6c <= sz)
                swap32_at(buf, sz, off + 0x68);
            break;
        case LEVEL_OBJ_COMM_TOWER:
            /* TowerSpawn: max_health @+0x64 + 9 f32/s32 fields (rot0_base..light_id) @+0x68..+0x8B */
            if (off + 0x8c <= sz) {
                for (uint32_t p = 0x64; p < 0x8c; p += 4)
                    swap32_at(buf, sz, off + p);
            }
            break;
        case LEVEL_OBJ_EXPLO_TRIGGER:
            /* ExploTriggerArg / DestructExploCfg: max_health @+0x64, delay @+0x68 + 20 s32/f32 @+0x6C..+0xBB */
            if (off + 0xbc <= sz) {
                for (uint32_t p = 0x64; p < 0xbc; p += 4)
                    swap32_at(buf, sz, off + p);
            }
            break;
        case LEVEL_OBJ_DEBRIS_TRIGGER:
            /* DebrisTriggerSpawn / DestructDebrisCfg: delay @+0x68, link_idx @+0x6C,
             * spark/chunk/burn/dust/smoke/splash s32/f32 fields @+0x74..+0xDB */
            if (off + 0xdc <= sz) {
                for (uint32_t p = 0x68; p < 0xdc; p += 4)
                    swap32_at(buf, sz, off + p);
            }
            break;
        case 0x04: /* WarpSpawnCfg: s32 craft_type @+0x64 */
        case 0x07: /* Static prop: s32 coll_enabled @+0x64 */
            if (off + 0x68 <= sz)
                swap32_at(buf, sz, off + 0x64);
            break;
        default: break;
        }
        if (obj_type == LEVEL_OBJ_CROWD_PERSON && off + 0x88 <= sz) {
            /* LEVEL_OBJ_CROWD_PERSON: model_idx @+0x80, has_weapon @+0x84 */
            swap32_at(buf, sz, off + 0x80);
            swap32_at(buf, sz, off + 0x84);
        }
        if (obj_type == LEVEL_OBJ_POWERUP && off + 0x94 <= sz) {
            /* PowerupSpawnDef: powerup_type, drop_height, drop_speed, bob_amp, bob_speed @+0x80..+0x93 */
            for (uint32_t p = 0x80; p < 0x94; p += 4)
                swap32_at(buf, sz, off + p);
        }
        if (obj_type == LEVEL_OBJ_MINE && off + 0xa8 <= sz) {
            /* MineDef: has_weapon..light_scale (10 x u32/s32/f32) @+0x80..+0xA7 */
            for (uint32_t p = 0x80; p < 0xa8; p += 4)
                swap32_at(buf, sz, off + p);
        }
        if (obj_type == LEVEL_OBJ_BDROID && off + 0xbc <= sz) {
            /* Bdroid: init_mode, aggro_dist, is_red, is_standing, is_kneeling @+0xA8..+0xBB */
            for (uint32_t p = 0xa8; p < 0xbc; p += 4)
                swap32_at(buf, sz, off + p);
        }
        if (obj_type == LEVEL_OBJ_DROIDEKA && off + 0xb0 <= sz) {
            /* Droideka: init_mode @+0xA8, shield_hp @+0xAC */
            swap32_at(buf, sz, off + 0xa8);
            swap32_at(buf, sz, off + 0xac);
        }
        if (obj_type == LEVEL_OBJ_MISSION_OBJ && off + 0x8c <= sz) {
            /* MissionEventArg (static): scale_extra @+0x80, sound_idx @+0x84 */
            swap32_at(buf, sz, off + 0x80);
            swap32_at(buf, sz, off + 0x84);
        }
        if (obj_type == LEVEL_OBJ_MISSION_OBJ_ALT && off + 0x98 <= sz) {
            /* MissionEventArg (animated): sound_offset @+0x80, initial_clip @+0x84,
             * clip_start @+0x8A (u16), clip_end @+0x8E (u16), anim_fps @+0x90,
             * anim_ref_speed @+0x94 */
            swap32_at(buf, sz, off + 0x80);
            swap32_at(buf, sz, off + 0x84);
            swap16_at(buf, sz, off + 0x88);
            swap16_at(buf, sz, off + 0x8a);
            swap16_at(buf, sz, off + 0x8c);
            swap16_at(buf, sz, off + 0x8e);
            swap32_at(buf, sz, off + 0x90);
            swap32_at(buf, sz, off + 0x94);
        }
        if (obj_type == LEVEL_OBJ_AI_CRAFT && off + 0xac <= sz) {
            /* AiCraftEventArg fields embedded in the map-object extension.
             * +0x28 (scale_x) already swapped in 0x1c..0x30 loop above;
             * +0xa8 (path_speed) swapped below as part of ai_off=0x88..0xab. */
            swap32_at(buf, sz, off + 0x80); /* craft_kind */
            swap32_at(buf, sz, off + 0x84); /* scale_extra */
        }
        /* level_obj_get_path_data(): EvadeScriptCfg (4 x f32 = 0x10 B) */
        {
            uint32_t evade_off = 0;
            switch (obj_type) {
            case LEVEL_OBJ_DROID_FIGHTER:
            case LEVEL_OBJ_DROID_BOMBER:
            case LEVEL_OBJ_STAP:
            case LEVEL_OBJ_SMUGGLER_FIGHTER:
                evade_off = 0xa8;
                break;
            case LEVEL_OBJ_MISSION_OBJ:     evade_off = 0xb4;
            break;
            case LEVEL_OBJ_MISSION_OBJ_ALT: evade_off = 0xc0;
            break;
            case LEVEL_OBJ_AI_CRAFT:        evade_off = 0xb0;
            break;
            default: break;
            }
            if (evade_off != 0 && evade_off + 0x10 <= sz - off) {
                for (uint32_t p = 0; p < 0x10; p += 4)
                    swap32_at(buf, sz, off + evade_off + p);
            }
        }
        /* Homing/turn/yaw/pitch tail floats after AiScriptWeapon */
        switch (obj_type) {
        case LEVEL_OBJ_DROID_FIGHTER:
        case LEVEL_OBJ_DROID_BOMBER:
        case LEVEL_OBJ_SMUGGLER_FIGHTER:
            if (off + 0xe8 <= sz) {
                swap32_at(buf, sz, off + 0xe0); /* homing_str */
                swap32_at(buf, sz, off + 0xe4); /* turn_rate */
            }
            break;
        case LEVEL_OBJ_MISSION_OBJ:
            if (off + 0xf4 <= sz) {
                swap32_at(buf, sz, off + 0xec); /* homing_str */
                swap32_at(buf, sz, off + 0xf0); /* turn_rate */
            }
            break;
        case LEVEL_OBJ_TURRET_QUAD_LASER:
            /* Only variant 4 (LEVEL_OBJ_TURRET_QUAD_LASER, min_size 0xB8) has
             * TurretFireCfg/TurretDef tail floats (homing_str, turn_rate, maxYaw,
             * maxPitch) at +0xA8..+0xB7.  The other 5 turret types (0x1E..0x22)
             * end at +0xA8 (after AiScriptWeapon), so swapping +0xA8..+0xB7 on
             * them corrupts the next DAT object header. */
            if (off + 0xb8 <= sz) {
                for (uint32_t p = 0xa8; p < 0xb8; p += 4)
                    swap32_at(buf, sz, off + p);
            }
            break;
        default: break;
        }
        /* level_obj_get_ai_data(): ScriptPathCfg (9 x u32/f32 = 0x24 B) */
        {
            uint32_t ai_off = 0;
            switch (obj_type) {
            case LEVEL_OBJ_DROID_FIGHTER:
            case LEVEL_OBJ_DROID_BOMBER:
            case LEVEL_OBJ_BDROID:
            case LEVEL_OBJ_DROIDEKA:
            case LEVEL_OBJ_STAP:
            case LEVEL_OBJ_AAT:
            case LEVEL_OBJ_SMUGGLER_FIGHTER:
                ai_off = 0x80;
                break;
            case LEVEL_OBJ_MISSION_OBJ:     ai_off = 0x8c;
            break;
            case LEVEL_OBJ_MISSION_OBJ_ALT: ai_off = 0x98;
            break;
            case LEVEL_OBJ_MINE:            ai_off = 0xd0;
            break;
            case LEVEL_OBJ_CROWD_PERSON:    ai_off = 0xb0;
            break;
            case LEVEL_OBJ_AI_CRAFT:        ai_off = 0x88;
            break;
            default: break;
            }
            if (ai_off != 0 && ai_off + 0x24 <= sz - off) {
                for (uint32_t p = 0; p < 0x24; p += 4)
                    swap32_at(buf, sz, off + ai_off + p);
            }
        }
        {
            uint32_t weapon_off = 0;
            switch (obj_type) {
            case LEVEL_OBJ_DROID_FIGHTER:
            case LEVEL_OBJ_DROID_BOMBER:
            case LEVEL_OBJ_STAP:
            case LEVEL_OBJ_SMUGGLER_FIGHTER:
                weapon_off = 0xb8;
                break;
            case LEVEL_OBJ_MISSION_OBJ:     weapon_off = 0xc4;
            break;
            case LEVEL_OBJ_MISSION_OBJ_ALT: weapon_off = 0xd0;
            break;
            case LEVEL_OBJ_BDROID:          weapon_off = 0xbc;
            break;
            case LEVEL_OBJ_DROIDEKA:        weapon_off = 0xb0;
            break;
            case LEVEL_OBJ_TURRET_LASER:
            case LEVEL_OBJ_TURRET_LASER_WALL:
            case LEVEL_OBJ_TURRET_LASER_SPACE:
            case LEVEL_OBJ_TURRET_MISSILE:
            case LEVEL_OBJ_TURRET_MISSILE_WALL:
            case LEVEL_OBJ_TURRET_QUAD_LASER:
                weapon_off = 0x80;
                break;
            case LEVEL_OBJ_AAT:
            case LEVEL_OBJ_MINE:
                weapon_off = 0xa8;
                break;
            case LEVEL_OBJ_CROWD_PERSON:    weapon_off = 0x88;
            break;
            case LEVEL_OBJ_AI_CRAFT:        weapon_off = 0xc0;
            break;
            default: break;
            }
            if (weapon_off != 0)
                swap_ai_script_weapon(buf, sz, off, weapon_off);
        }
        break;
    case PC_DAT_LIST_POINT_OBJ: /* LevelPointObj */
        if (off + 0x1c > sz) return;
        swap16_at(buf, sz, off + 0x00);
        swap16_at(buf, sz, off + 0x04); /* obj_id (1-based list6 index) */
        swap32_at(buf, sz, off + 0x0c);
        for (uint32_t p = 0x10; p < 0x1c; p += 4)
            swap32_at(buf, sz, off + p);
        break;
    case PC_DAT_LIST_SPLINE_OBJ: /* LevelSplineObj / UpdatePathDef */
        if (off + 0x34 > sz) return;
        swap16_at(buf, sz, off + 0x00); /* type; persist/script flags stay bytes */
        swap16_at(buf, sz, off + 0x04); /* path_id / obj_id (1-based list6 index; saved by actor_ai_destroy) */
        swap32_at(buf, sz, off + 0x0c); /* name_ptr */
        for (uint32_t p = 0x10; p < 0x1c; p += 4)
            swap32_at(buf, sz, off + p); /* pos */
        swap32_at(buf, sz, off + 0x1c); /* spline_count */
        swap32_at(buf, sz, off + 0x20); /* spline_pad */
        swap32_at(buf, sz, off + 0x24); /* knots_ptr */
        swap32_at(buf, sz, off + 0x28); /* seg_count */
        swap32_at(buf, sz, off + 0x2c); /* segs_ptr */
        swap32_at(buf, sz, off + 0x30); /* actor_id */
        if (off + 0x58 <= sz) {
            /* UpdatePathDef tail: counterId, counterDelta, flagId, flagOp, scriptOff */
            for (uint32_t p = 0x44; p < 0x58; p += 4)
                swap32_at(buf, sz, off + p);
            uint32_t soff = rd32be(raw + off + 0x54);
            if (soff != 0 && soff <= sz - off)
                swap_script_rules_at(buf, raw, sz, script_vis, off + soff);
        }
        if (off + 0xac <= sz) {
            /* PathBranchDef / CutsceneSplineNode: no_branch_flag @+0x58 +
             * 4 x 0x14 B branch rules @+0x5C..+0xAB (flagRef, varRef, cmpOp, cmpVal, target).
             * ai_flight_path reads target.id.entry_id (u16 @+0x12) while cutscene.c reads
             * (u16)next_obj_ref (low u16 @+0x10 on LE); mirror non-sentinel IDs into both
             * halves so both readers see the exact object index. */
            swap32_at(buf, sz, off + 0x58);
            for (uint32_t r = 0; r < 4; r++) {
                uint32_t ro = off + 0x5c + r * 0x14;
                swap32_at(buf, sz, ro + 0x00);
                swap32_at(buf, sz, ro + 0x04);
                swap32_at(buf, sz, ro + 0x08);
                swap32_at(buf, sz, ro + 0x0c);
                uint32_t tgt = rd32be(raw + ro + 0x10);
                uint32_t out_tgt = tgt;
                if (tgt != 0 && tgt != 0xFFFFFFFFu) {
                    uint32_t lo = tgt & 0xFFFFu;
                    out_tgt = (lo << 16) | lo;
                }
                wr32le(buf + ro + 0x10, out_tgt);
            }
        }
        break;
    case PC_DAT_LIST_TRIGGER_A:
    case PC_DAT_LIST_TRIGGER_B: /* LevelTriggerObj */
        if (off + 0x10 > sz) return;
        swap16_at(buf, sz, off + 0x00);
        swap16_at(buf, sz, off + 0x04); /* obj_id (1-based list6 index) */
        swap16_at(buf, sz, off + 0x06);
        swap32_at(buf, sz, off + 0x0c);
        if (obj_type == PC_LEVEL_OBJ_PATH_EVT_SCRIPT ||
            obj_type == PC_LEVEL_OBJ_PATH_EVT_SPEED ||
            obj_type == PC_LEVEL_OBJ_PATH_EVT_ORIENT) {
            uint32_t end_off = (obj_type == PC_LEVEL_OBJ_PATH_EVT_SCRIPT) ? 0x88u : 0x84u;
            if (off + end_off <= sz) {
                for (uint32_t p = 0x1c; p < 0x28; p += 4)
                    swap32_at(buf, sz, off + p); /* rotX, rotY, rotZ */
                for (uint32_t p = 0x68; p < end_off; p += 4)
                    swap32_at(buf, sz, off + p); /* condFlag..param80/scriptOff */
                if (obj_type == PC_LEVEL_OBJ_PATH_EVT_SCRIPT) {
                    uint32_t soff = rd32be(raw + off + 0x84);
                    if (soff != 0 && soff <= sz - off)
                        swap_script_rules_at(buf, raw, sz, script_vis, off + soff);
                }
            }
        } else if (obj_type >= LEVEL_OBJ_TRIGGER_SPHERE && obj_type <= LEVEL_OBJ_TRIGGER_CAPSULE) {
            swap32_at(buf, sz, off + 0x1c); /* radius or planes rel */
            swap32_at(buf, sz, off + 0x24); /* data24 (BSP nodes rel) */
            swap_trigger_region_body(buf, raw, sz, vis, script_vis, off, obj_type, 1);
        } else if (obj_type == LEVEL_OBJ_HUD_SCRIPT && off + 0x50 <= sz) {
            /* LEVEL_OBJ_HUD_SCRIPT (Waypoint): pos@+0x10..+0x1B, ent_id..dis_val@+0x2C..+0x4F */
            for (uint32_t p = 0x10; p < 0x1c; p += 4)
                swap32_at(buf, sz, off + p);
            for (uint32_t p = 0x2c; p < 0x50; p += 4)
                swap32_at(buf, sz, off + p);
        } else if (obj_type == PC_LEVEL_OBJ_ENTITY_GROUP && off + 0xb4 <= sz) {
            /* Entity group: 20 s32 member indices at +0x64..+0xB3 */
            for (uint32_t p = 0x64; p < 0xb4; p += 4)
                swap32_at(buf, sz, off + p);
        } else if (obj_type == LEVEL_OBJ_SPAWNER && off + 0x48 <= sz) {
            /* LEVEL_OBJ_SPAWNER (ActorSpawnerInitDef): pos@+0x10..+0x1B, mask..entries[5]@+0x24..+0x47, script@+0x2C */
            for (uint32_t p = 0x10; p < 0x1c; p += 4)
                swap32_at(buf, sz, off + p);
            for (uint32_t p = 0x24; p < 0x48; p += 4)
                swap32_at(buf, sz, off + p);
            uint32_t soff = rd32be(raw + off + 0x2c);
            if (soff != 0 && soff <= sz - off)
                swap_script_rules_at(buf, raw, sz, script_vis, off + soff);
        }
        break;
    case PC_DAT_LIST_PATH_REGION: /* LevelPathObj / TriggerRegionObj (BSP triggers) */
        if (off + 0x28 > sz) return;
        swap16_at(buf, sz, off + 0x00);
        swap16_at(buf, sz, off + 0x04); /* obj_id (1-based list6 index) */
        swap32_at(buf, sz, off + 0x0c);
        swap32_at(buf, sz, off + 0x1c);
        swap32_at(buf, sz, off + 0x24);
        if (obj_type >= LEVEL_OBJ_TRIGGER_SPHERE && obj_type <= LEVEL_OBJ_TRIGGER_CAPSULE) {
            swap_trigger_region_body(buf, raw, sz, vis, script_vis, off, obj_type, 1);
        }
        break;
    default:
        break;
    }
}

/* level/lXX/spl: a sequence of 0x6C-byte Catmull-Rom segment records.
 * Each record contains four Vec3f control points followed by fifteen
 * big-endian Chebyshev coefficients.  The file has no header. */
static void swap_level_spl(uint8_t *buf, size_t sz)
{
    for (size_t off = 0; off + 0x6c <= sz; off += 0x6c)
        swap32_span(buf, sz, off, 0x6c / 4);
}

/* ScriptRule/ScriptCmd streams use byte-sized headers and command lengths.
 * The condition and action opcode namespaces overlap, so conversion must use
 * the command's position in the rule as well as its opcode.  In particular,
 * op 7 is a branch in a condition but a float spawn command in an action. */
static void script_swap16(uint8_t *buf, size_t sz, size_t cmd, size_t step, size_t off)
{
    if (off + 2 <= step)
        swap16_at(buf, sz, cmd + off);
}

static void script_swap32(uint8_t *buf, size_t sz, size_t cmd, size_t step, size_t off)
{
    if (off + 4 <= step)
        swap32_at(buf, sz, cmd + off);
}

static void swap_script_cmd(uint8_t *buf, size_t sz, size_t cmd,
                            uint8_t op, uint8_t cw, int is_action)
{
    size_t step = (size_t)cw * 4u;
    if (step < 4)
        return;

    if (!is_action) {
        switch (op) {
        case SCRIPT_COND_TARGET_IN_SET:  /* level-group condition: u16 target */
        case SCRIPT_COND_ENTITY_HP_PCT:  /* health condition: u16 target */
        case SCRIPT_COND_ENTITY_FACING:  /* direction condition: u16 target */
            script_swap16(buf, sz, cmd, step, 0x02);
            break;
        case SCRIPT_COND_VAR_COMPARE:    /* script-variable comparison: s32 rhs */
            script_swap32(buf, sz, cmd, step, 0x04);
            break;
        default:
            break;
        }
        return;
    }

    switch (op) {
    case SCRIPT_ACT_CUTSCENE_WHITELIST:
    case SCRIPT_ACT_SET_SPLINE_TIME:
    case SCRIPT_ACT_SET_VISIBLE:
    case SCRIPT_ACT_SET_PATH:
    case SCRIPT_ACT_SET_HOVER_HEIGHT:
    case SCRIPT_ACT_SET_PATH_SPEED:
    case SCRIPT_ACT_PLAY_SFX:
    case SCRIPT_ACT_PLAY_SPEECH:
    case SCRIPT_ACT_SPEECH_POOL_ADD:
    case SCRIPT_ACT_MARK_OBJ_TARGET:
    case SCRIPT_ACT_HUD_CRAFT_TRIGGER:
    case SCRIPT_ACT_ACTOR_SHOT_LIMIT:
    case SCRIPT_ACT_FORCE_FIRE:
    case SCRIPT_ACT_SET_FORCED_TARGET:
    case SCRIPT_ACT_TRIGGER_SPAWNER:
    case SCRIPT_ACT_SET_FACTION:
    case SCRIPT_ACT_REACTIVATE_OBJ:
    case SCRIPT_ACT_DEACTIVATE_OBJ:
    case SCRIPT_ACT_MODIFY_HP:
    case SCRIPT_ACT_SET_ALERT_STATE:
    case SCRIPT_ACT_SET_PATROL_MODE:
    case SCRIPT_ACT_SET_FOCUS_ENTITY:
    case SCRIPT_ACT_WARP_PLAYER_CRAFT:
    case SCRIPT_ACT_VAR_ADD_SUB:
        /* ScriptCmd.u2.h2 is a big-endian object ID.  Byte-pair
         * opcodes deliberately do not appear in this list. */
        script_swap16(buf, sz, cmd, step, 0x02);
        break;
    default:
        break;
    }

    switch (op) {
    case SCRIPT_ACT_LOGO_PASS_ENABLE:    /* boot-logo duration */
    case SCRIPT_ACT_SKY_FADE:            /* sky-fade duration */
    case SCRIPT_ACT_CUTSCENE_QUEUE:      /* cutscene request delay */
    case SCRIPT_ACT_MUSIC_LEAVE_ZONE:    /* music leave */
    case SCRIPT_ACT_MUSIC_PLAY_BASE:     /* music base */
    case SCRIPT_ACT_PLAY_SPEECH:         /* speech value */
    case SCRIPT_ACT_SET_SEARCH_RADIUS:   /* search radius */
    case SCRIPT_ACT_TIMER_START:         /* timer value */
    case SCRIPT_ACT_VAR_SET:             /* script variable value */
        script_swap32(buf, sz, cmd, step, 0x04);
        break;
    case SCRIPT_ACT_SPAWN_FX:            /* spawn-fx position and scale */
    case SCRIPT_ACT_WORLD_SHIFT_SET:     /* world-shift vector and times */
        script_swap32(buf, sz, cmd, step, 0x04);
        script_swap32(buf, sz, cmd, step, 0x08);
        script_swap32(buf, sz, cmd, step, 0x0c);
        script_swap32(buf, sz, cmd, step, 0x10);
        break;
    case SCRIPT_ACT_SET_SPLINE_TIME:
        script_swap32(buf, sz, cmd, step, 0x04);
        break;
    case SCRIPT_ACT_SET_FOG:             /* FogParams near/far/blend */
        script_swap32(buf, sz, cmd, step, 0x04);
        script_swap32(buf, sz, cmd, step, 0x08);
        script_swap32(buf, sz, cmd, step, 0x0c);
        break;
    case SCRIPT_ACT_SET_PATH:            /* actor path target ID */
    case SCRIPT_ACT_SET_FORCED_TARGET:   /* actor target ID */
    case SCRIPT_ACT_ACTOR_SHOT_LIMIT:    /* actor shot limit (u16) */
    case SCRIPT_ACT_MODIFY_HP:           /* HP value (u16, not the surrounding bytes) */
        script_swap16(buf, sz, cmd, step, 0x04);
        break;
    case SCRIPT_ACT_SET_HOVER_HEIGHT:    /* actor hover height */
        script_swap32(buf, sz, cmd, step, 0x04);
        break;
    case SCRIPT_ACT_SET_PATH_SPEED:      /* actor speed and path parameter */
        script_swap32(buf, sz, cmd, step, 0x04);
        script_swap32(buf, sz, cmd, step, 0x08);
        break;
    case SCRIPT_ACT_MUSIC_ENTER_ZONE:    /* music zone and fade */
        script_swap32(buf, sz, cmd, step, 0x04);
        script_swap32(buf, sz, cmd, step, 0x08);
        break;
    default:
        break;
    }
}

static void swap_script_rules(uint8_t *buf, const uint8_t *raw, size_t sz)
{
    size_t off = 0;
    while (off + 4 <= sz) {
        uint8_t nconds = raw[off + 1];
        uint8_t nacts = raw[off + 2];
        size_t cmd;
        unsigned i, total;

        if (nconds == 0 && nacts == 0)
            break;
        cmd = off + 4;
        total = (unsigned)nconds + (unsigned)nacts;
        for (i = 0; i < total; i++) {
            uint8_t op, cw;
            size_t step;
            if (cmd + 2 > sz)
                return;
            op = raw[cmd];
            cw = raw[cmd + 1];
            step = (size_t)cw * 4u;
            if (step < 4 || step > sz - cmd)
                return;
            swap_script_cmd(buf, sz, cmd, op, cw, i >= nconds);
            cmd += step;
        }
        /* Advance to the actual end of the rule's commands rather than
         * off + 4 + raw[off + 3] * 4: Factor 5's level compiler stores
         * word_len in a u8, which wraps mod 256 on large cutscene rules
         * (256..448 words in l08, l09, l16, l19, l21). */
        off = cmd;
    }
}

/* level/lXX/dat: LevelDatHeader plus offset arrays and their objects. */
static void swap_level_dat(uint8_t *buf, size_t sz)
{
    static const uint8_t count_offs[] = {
        0x00, 0x10, 0x18, 0x30, 0x38, 0x40, 0x50
    };
    static const uint8_t list_offs[] = {
        0x04, 0x14, 0x1c, 0x34, 0x3c, 0x44, 0x54
    };
    if (sz < 0x58) return;
    uint8_t *raw = malloc(sz);
    uint8_t *vis = calloc(sz, 1);
    uint8_t *knot_vis = calloc(sz, 1);
    uint8_t *script_vis = calloc(sz, 1);
    if (!raw || !vis || !knot_vis || !script_vis) {
        free(raw);
        free(vis);
        free(knot_vis);
        free(script_vis);
        return;
    }
    memcpy(raw, buf, sz);
    for (size_t k = 0; k < sizeof(count_offs) / sizeof(count_offs[0]); k++) {
        swap32_at(buf, sz, count_offs[k]);
        swap32_at(buf, sz, list_offs[k]);
    }
    for (uint32_t kind = PC_DAT_LIST_MAP_OBJ; kind < PC_DAT_LIST_COUNT; kind++) {
        uint32_t count = rd32be(raw + count_offs[kind]);
        uint32_t rel = rd32be(raw + list_offs[kind]);
        if (count == 0 || rel == 0) continue;
        if (rel > sz || count > (sz - rel) / 4) continue;
        for (uint32_t i = 0; i < count; i++) {
            uint32_t entry = rel + i * 4;
            uint32_t obj = rd32be(raw + entry);
            swap32_at(buf, sz, entry);
            if (obj != 0 && kind != PC_DAT_LIST_DIRECT) {
                /* Lists 0..5 store offsets relative to their list base;
                 * list6 entries are instead relative to the DAT header. */
                uint32_t obj_abs = rel + obj;
                if (obj_abs < sz)
                    swap_level_dat_obj(buf, raw, sz, vis, script_vis, obj_abs, kind);
            }
        }
    }

    /* Spline objects (list2: LevelSplineObj / SplinePathDef / UpdatePathDef)
     * carry their knot/time array at +0x24 (knots_count f32s) AND an optional
     * waypoint-event array at +0x2c (event_count x { f32 dist; u32 tag; }).
     * Convert both inline arrays before level_objects_load relocates them. */
    {
        uint32_t count = rd32be(raw + 0x18);
        uint32_t rel = rd32be(raw + 0x1c);
        if (count != 0 && rel != 0 && rel <= sz &&
            count <= (sz - rel) / 4) {
            for (uint32_t i = 0; i < count; i++) {
                uint32_t entry = rel + i * 4;
                uint32_t obj_rel = rd32be(raw + entry);
                uint32_t obj = rel + obj_rel;
                if (obj_rel == 0 || obj > sz || sz - obj < 0x34)
                    continue;
                uint32_t knots_count = rd32be(raw + obj + 0x1c);
                uint32_t knots_rel = rd32be(raw + obj + 0x24);
                uint32_t event_count = rd32be(raw + obj + 0x28);
                uint32_t events_rel = rd32be(raw + obj + 0x2c);
                if (knots_rel != 0 && knots_count >= 1 &&
                    knots_rel <= sz - obj) {
                    size_t knots = (size_t)obj + knots_rel;
                    if (knots <= sz && knots_count <= (sz - knots) / 4) {
                        for (uint32_t j = 0; j < knots_count; j++) {
                            size_t p = knots + (size_t)j * 4;
                            if (!knot_vis[p]) {
                                knot_vis[p] = 1;
                                swap32_at(buf, sz, p);
                            }
                        }
                    }
                }
                if (event_count != 0 && events_rel != 0 &&
                    events_rel <= sz - obj) {
                    size_t evs = (size_t)obj + events_rel;
                    if (evs <= sz && event_count <= (sz - evs) / 8) {
                        for (uint32_t j = 0; j < event_count; j++) {
                            size_t p = evs + (size_t)j * 8;
                            if (!knot_vis[p]) {
                                knot_vis[p] = 1;
                                swap32_at(buf, sz, p + 0); /* f32 dist */
                                swap32_at(buf, sz, p + 4); /* u32 tag */
                            }
                        }
                    }
                }
            }
        }
    }

    /* LevelDataHdr overlays the DAT header: cutscene_count and cutscenes
     * live at 0x58/0x5c, while list6 starts at 0x64. */
    uint32_t cut_count = rd32be(raw + 0x58);
    uint32_t cut_rel = rd32be(raw + 0x5c);
    swap32_at(buf, sz, 0x58);
    swap32_at(buf, sz, 0x5c);

    /* The DAT header also contains the level's song-group list at 0x60.
     * music_init walks this u16 list until 0xFFFF; both the offset and its
     * entries must be converted from the ROM's big-endian representation. */
    uint32_t song_rel = rd32be(raw + 0x60);
    swap32_at(buf, sz, 0x60);
    if (song_rel != 0 && song_rel < sz) {
        size_t song_end = song_rel;
        while (song_end + 1 < sz && rd16be(raw + song_end) != 0xFFFF)
            song_end += 2;
        if (song_end + 1 < sz) {
            for (size_t p = song_rel; p <= song_end; p += 2)
                swap16_at(buf, sz, p);
        }
    }

    uint8_t *cut_vis = calloc(sz, 1);
    if (!cut_vis) {
        free(cut_vis);
        free(script_vis);
        free(raw);
        free(vis);
        free(knot_vis);
        return;
    }
    if (cut_rel != 0 && cut_rel <= sz &&
        cut_count <= (sz - cut_rel) / 0x58) {
        for (uint32_t i = 0; i < cut_count; i++) {
            uint32_t rec = cut_rel + i * 0x58;
            if (rec + 0x58 > sz || cut_vis[rec]) continue;
            cut_vis[rec] = 1;
            for (uint32_t p = 0; p < 0x24; p += 4)
                swap32_at(buf, sz, rec + p); /* camera position/fwd/up */
            swap32_at(buf, sz, rec + 0x24); /* cam_fov */
            swap16_at(buf, sz, rec + 0x28); /* spline_obj_id */
            swap16_at(buf, sz, rec + 0x2a); /* target_obj_id */
            swap32_at(buf, sz, rec + 0x2c); /* duration */
            uint32_t actor_rel = rd32be(raw + rec + 0x30);
            uint32_t prop_rel = rd32be(raw + rec + 0x34);
            uint16_t actor_count = rd16be(raw + rec + 0x38);
            uint16_t prop_count = rd16be(raw + rec + 0x3a);
            uint32_t events_rel = rd32be(raw + rec + 0x3c);
            uint16_t event_count = rd16be(raw + rec + 0x40);
            uint16_t player_obj_id = rd16be(raw + rec + 0x44);
            uint16_t craft_count = rd16be(raw + rec + 0x46);
            uint32_t craft_rel = rd32be(raw + rec + 0x48);
            uint32_t keys_rel = rd32be(raw + rec + 0x50);
            uint16_t key_count = rd16be(raw + rec + 0x54);
            swap32_at(buf, sz, rec + 0x30); /* actor_ids */
            swap32_at(buf, sz, rec + 0x34); /* prop_ids */
            swap16_at(buf, sz, rec + 0x38); /* actor_count */
            swap16_at(buf, sz, rec + 0x3a); /* prop_count */
            swap32_at(buf, sz, rec + 0x3c); /* events */
            swap16_at(buf, sz, rec + 0x40); /* event_count */
            swap16_at(buf, sz, rec + 0x44); /* player_obj_id */
            swap16_at(buf, sz, rec + 0x46); /* craft_obj_count */
            swap32_at(buf, sz, rec + 0x48); /* craft_obj_ids */
            swap32_at(buf, sz, rec + 0x50); /* keys */
            swap16_at(buf, sz, rec + 0x54); /* key_count */
            (void)player_obj_id;
            if (actor_rel != 0 && cut_rel + actor_rel <= sz &&
                actor_count <= (sz - cut_rel - actor_rel) / 2) {
                for (uint32_t j = 0; j < actor_count; j++)
                    swap16_at(buf, sz, cut_rel + actor_rel + j * 2);
            }
            if (prop_rel != 0 && cut_rel + prop_rel <= sz &&
                prop_count <= (sz - cut_rel - prop_rel) / 2) {
                for (uint32_t j = 0; j < prop_count; j++)
                    swap16_at(buf, sz, cut_rel + prop_rel + j * 2);
            }
            if (craft_rel != 0 && cut_rel + craft_rel <= sz &&
                craft_count <= (sz - cut_rel - craft_rel) / 2) {
                for (uint32_t j = 0; j < craft_count; j++)
                    swap16_at(buf, sz, cut_rel + craft_rel + j * 2);
            }
            if (events_rel != 0 && cut_rel + events_rel <= sz &&
                event_count <= (sz - cut_rel - events_rel) / 0x20) {
                for (uint32_t j = 0; j < event_count; j++) {
                    size_t ev = (size_t)cut_rel + events_rel + (size_t)j * 0x20;
                    if (ev + 0x20 > sz || cut_vis[ev]) continue;
                    cut_vis[ev] = 1;
                    swap32_at(buf, sz, ev + 0x00); /* time */
                    swap32_at(buf, sz, ev + 0x04); /* script */
                    swap32_at(buf, sz, ev + 0x08); /* spline_t */
                    swap16_at(buf, sz, ev + 0x0c); /* target_obj_id */
                    swap16_at(buf, sz, ev + 0x0e); /* spline_obj_id */
                    swap32_at(buf, sz, ev + 0x10); /* fov_from */
                    swap32_at(buf, sz, ev + 0x14); /* fov_to */
                    swap32_at(buf, sz, ev + 0x18); /* fov_duration */
                    uint32_t script_rel = rd32be(raw + ev + 0x04);
                    if (script_rel != 0 && cut_rel <= sz &&
                        script_rel <= sz - cut_rel) {
                        uint32_t script_abs = cut_rel + script_rel;
                        if (script_abs < sz && !script_vis[script_abs]) {
                            script_vis[script_abs] = 1;
                            swap_script_rules(buf + script_abs, raw + script_abs,
                                              sz - script_abs);
                        }
                    }
                }
            }
            if (keys_rel != 0 && cut_rel + keys_rel <= sz &&
                key_count <= (sz - cut_rel - keys_rel) / 0x2c) {
                for (uint32_t j = 0; j < key_count; j++) {
                    size_t key = (size_t)cut_rel + keys_rel + (size_t)j * 0x2c;
                    if (key + 0x2c > sz || cut_vis[key]) continue;
                    cut_vis[key] = 1;
                    /* CutsceneKey/CutsceneKeyRec share a 0x2c-byte
                     * all-float record: time/padding, look_mode, look_offset,
                     * and the four cubic coefficients. */
                    for (uint32_t p = 0; p < 0x2c; p += 4)
                        swap32_at(buf, sz, key + p);
                }
            }
        }
    }
    free(cut_vis);
    free(script_vis);
    free(raw);
    free(vis);
    free(knot_vis);
}

/* level/lXX/hmp heightmap header.  The first eight u16 fields include the
 * dimensions and tile counts; the following vectors are big-endian f32s and
 * the pointer fields are file-relative offsets. */
static void swap_hmp(uint8_t *buf, size_t sz)
{
    if (sz < 0x74) return;
    uint16_t height = rd16be(buf + 0x02);
    uint16_t tiles_x = rd16be(buf + 0x04);
    uint16_t tiles_z = rd16be(buf + 0x06);
    uint16_t water_count = rd16be(buf + 0x0a);
    uint16_t has_lights = rd16be(buf + 0x0c);
    uint32_t heights_off = rd32be(buf + 0x50);
    uint32_t tiles_off = rd32be(buf + 0x54);
    uint32_t water_off = rd32be(buf + 0x60);
    uint32_t palettes_off = rd32be(buf + 0x64);
    uint32_t lights_off = rd32be(buf + 0x68);
    uint32_t light_cell_offs = rd32be(buf + 0x6c);
    uint32_t light_lists_off = rd32be(buf + 0x70);

    for (uint32_t o = 0; o < 0x10; o += 2)
        swap16_at(buf, sz, o);
    for (uint32_t o = 0x10; o < 0x4c; o += 4)
        swap32_at(buf, sz, o);
    static const uint8_t ptr_offs[] = {
        0x50, 0x54, 0x60, 0x64, 0x68, 0x6c, 0x70
    };
    for (size_t k = 0; k < sizeof(ptr_offs) / sizeof(ptr_offs[0]); k++)
        swap32_at(buf, sz, ptr_offs[k]);

    /* TerrainTile[tiles_x * tiles_z]: { u16 cell_list_off; s8 min_y; u8 pad; u8 grid[16]; } (20 B). */
    if (tiles_off != 0) {
        size_t ntiles = (size_t)tiles_x * (size_t)tiles_z;
        for (size_t i = 0; i < ntiles; i++) {
            size_t t = (size_t)tiles_off + i * 20u;
            if (t + 20u > sz) break;
            swap16_at(buf, sz, t);
        }
    }

    /* WaterInfo[water_count] (0x1C B each): 5 f32/s32 words + row_offs ptr + spans_off ptr,
     * plus u16 row_offs[height + 2] and WaterSpan { s16 minX, maxX }[]. */
    if (water_off != 0) {
        for (uint32_t i = 0; i < water_count; i++) {
            size_t w = (size_t)water_off + (size_t)i * 0x1cu;
            if (w + 0x1cu > sz) break;
            uint32_t row_offs = rd32be(buf + w + 0x14);
            uint32_t spans_off = rd32be(buf + w + 0x18);
            for (size_t o = 0; o < 0x1cu; o += 4u)
                swap32_at(buf, sz, w + o);
            uint32_t max_spans = 0;
            if (row_offs != 0 && (size_t)row_offs < sz) {
                /* row_offs has (height + 1) entries (prefix-sum endpoints for rows 0..height-1);
                 * using height + 2 overran by 2 bytes into spans_off[0].minX and double-swapped it. */
                size_t nrows = (size_t)height + 1u;
                for (size_t r = 0; r < nrows; r++) {
                    size_t ro = (size_t)row_offs + r * 2u;
                    if (ro + 2u > sz) break;
                    uint16_t v = rd16be(buf + ro);
                    if (v > max_spans) max_spans = v;
                    swap16_at(buf, sz, ro);
                }
            }
            if (spans_off != 0 && max_spans > 0 && (size_t)spans_off < sz) {
                size_t n16 = (size_t)max_spans * 2u;
                for (size_t s = 0; s < n16; s++) {
                    size_t so = (size_t)spans_off + s * 2u;
                    if (so + 2u > sz) break;
                    swap16_at(buf, sz, so);
                }
            }
        }
    }

    /* Baked terrain point lights: lightCellOffs[tiles_x * tiles_z] (u16),
     * lightLists (u16[]), and PointLight[] ({ f32 x, y, z, radius; u8 r,g,b,flags; } = 20 B). */
    if (has_lights != 0) {
        const uint32_t sec_offs[] = {
            heights_off, tiles_off, water_off, palettes_off,
            lights_off, light_cell_offs, light_lists_off
        };
        if (light_cell_offs != 0 && (size_t)light_cell_offs < sz) {
            size_t ncells = (size_t)tiles_x * (size_t)tiles_z;
            for (size_t i = 0; i < ncells; i++) {
                size_t o = (size_t)light_cell_offs + i * 2u;
                if (o + 2u > sz) break;
                swap16_at(buf, sz, o);
            }
        }
        if (light_lists_off != 0 && (size_t)light_lists_off < sz) {
            size_t end_off = sz;
            for (size_t k = 0; k < sizeof(sec_offs) / sizeof(sec_offs[0]); k++) {
                if (sec_offs[k] > light_lists_off && sec_offs[k] < end_off)
                    end_off = sec_offs[k];
            }
            for (size_t o = (size_t)light_lists_off; o + 2u <= end_off; o += 2u)
                swap16_at(buf, sz, o);
        }
        if (lights_off != 0 && (size_t)lights_off < sz) {
            size_t end_off = sz;
            for (size_t k = 0; k < sizeof(sec_offs) / sizeof(sec_offs[0]); k++) {
                if (sec_offs[k] > lights_off && sec_offs[k] < end_off)
                    end_off = sec_offs[k];
            }
            size_t max_cnt = (end_off - (size_t)lights_off) / 20u;
            size_t cnt = (size_t)has_lights < max_cnt ? (size_t)has_lights : max_cnt;
            for (size_t i = 0; i < cnt; i++) {
                size_t lo = (size_t)lights_off + i * 20u;
                swap32_at(buf, sz, lo + 0u);
                swap32_at(buf, sz, lo + 4u);
                swap32_at(buf, sz, lo + 8u);
                swap32_at(buf, sz, lo + 12u);
            }
        }
    }
}

/* level/lXX/tex is an array of TpoolTexRegArg records.  Each has a 0x14-byte
 * header followed by inline pixels for formats 0 and 1.  Convert the header
 * fields while preserving the byte-wide color/format fields and pixel data. */
static void swap_level_tex_atlas(uint8_t *buf, size_t sz)
{
    size_t off = 0;
    while (off + 0x14 <= sz && rd16be(buf + off) != 0) {
        uint32_t flags = rd32be(buf + off + 4);
        swap16_at(buf, sz, off);       /* tex_id */
        swap32_at(buf, sz, off + 4);  /* rom_off_or_flags */
        swap32_at(buf, sz, off + 8);  /* slot_or_rom_off */

        uint32_t format = flags & F5_TEX_FMT_MASK;
        size_t step = 0x14;
        if (format == PC_TEX_FMT_CI4 || format == PC_TEX_FMT_CI8) {
            size_t unit = (format == PC_TEX_FMT_CI4) ? 0x10 : 0x100;
            unit *= ((int32_t)flags < 0) ? 4u : 3u;
            step += unit;
        }
        if (step < 0x14 || step > sz - off) break;
        off += step;
    }
}

static int pc_asset_looks_tex_pack(const uint8_t *buf, size_t sz)
{
    size_t off = 0;
    if (sz < 0x38) return 0;
    /* TexPackHdr.ptrs[0] is the header size (0x38).  Validate the first
     * record and, when present, the next one so raw palettes and arbitrary
     * assets are not mistaken for texture packs. */
    for (uint32_t i = 0; i < 2 && off + 0x38 <= sz; i++) {
        uint32_t rec_size = rd32be(buf + off);
        if (rec_size < 0x38u || (uint64_t)rec_size > sz - off) return 0;
        uint32_t p0 = rd32be(buf + off + 4);
        uint32_t pal = rd32be(buf + off + 0x24);
        if (p0 < 0x38u || p0 >= rec_size) return 0;
        if (p0 != 0x38u && pal != 0x38u) return 0;
        size_t step = ((size_t)rec_size + 7u) & ~(size_t)3u;
        /* The final record may end with up to three bytes of alignment
         * padding outside the stored buffer (TexPackFile.size is not
         * necessarily the aligned on-disk extent). */
        if (step < 0x38u || step > sz - off + 3u) return 0;
        off += step;
    }
    return 1;
}

/* ov/* icon files contain UiIconFileChunk records.  Their 0x28-byte texture
 * header has the same pointer palette/name layout as tex_hdr_relocate, but
 * width/height/fmt/bpp/flags are separate chunk fields and texel bytes are
 * raw.  Convert metadata only, using an immutable copy for chunk traversal. */
static int icon_file_looks_valid(const uint8_t *buf, size_t sz)
{
    if (sz < 0x38) return 0;
    uint32_t chunk_size = rd32be(buf);
    uint32_t first_ptr = rd32be(buf + 4);
    return chunk_size >= 0x38 && chunk_size <= sz && first_ptr <= sz;
}

static void swap_icon_file(uint8_t *buf, size_t sz)
{
    uint8_t *raw = malloc(sz);
    if (!raw) return;
    memcpy(raw, buf, sz);
    size_t pos = 0;
    while (pos + 0x38 <= sz) {
        uint32_t chunk_size = rd32be(raw + pos);
        if (chunk_size < 0x38 || chunk_size > sz - pos) break;
        swap32_at(buf, sz, pos + 0x00); /* chunk size */
        for (uint32_t p = 0x04; p <= 0x20; p += 4)
            swap32_at(buf, sz, pos + p); /* hdr.ptrs[8] */
        swap32_at(buf, sz, pos + 0x24); /* hdr.palette */
        swap32_at(buf, sz, pos + 0x28); /* hdr.name */
        swap16_at(buf, sz, pos + 0x2c); /* width */
        swap16_at(buf, sz, pos + 0x2e); /* height */
        /* fmt/bpp at +0x30/+0x31 and all texel bytes remain raw. */
        swap32_at(buf, sz, pos + 0x34); /* flags */
        pos += ((size_t)chunk_size + 7u) & ~(size_t)3u;
    }
    free(raw);
}

/* TexPackFile records used by tex_load_pack.  Each record starts with a
 * big-endian size, followed by TexPackHdr (eight offsets, palette, name,
 * dimensions, mip count, and flags).  The record payload is self-delimiting;
 * do not swap texture bytes here, only the metadata consumed by the loader. */
static void swap_tex_pack(uint8_t *buf, size_t sz)
{
    size_t off = 0;
    while (off + 0x10 < sz) {
        uint32_t rec_size = rd32be(buf + off);
        if (rec_size < 0x38u || (uint64_t)rec_size > sz - off) break;
        size_t step = ((size_t)rec_size + 7u) & ~(size_t)3u;
        if (step < 0x38u || step > sz - off + 3u) break;

        swap32_at(buf, sz, off); /* record size */
        for (uint32_t k = 0; k < 8; k++)
            swap32_at(buf, sz, off + 0x04 + k * 4); /* hdr.ptrs */
        swap32_at(buf, sz, off + 0x24); /* hdr.palette */
        swap32_at(buf, sz, off + 0x28); /* hdr.name */
        swap16_at(buf, sz, off + 0x2c); /* hdr.width */
        swap16_at(buf, sz, off + 0x2e); /* hdr.height */
        /* TexDesc reads mips and fmt as adjacent bytes at hdr+0x2c/0x2d.
         * Keep that word in file byte order; swapping the whole u32 would
         * move the format byte into the mip-level count. */
        swap32_at(buf, sz, off + 0x34); /* hdr.flags */
        off += step;
    }
}

/* BFN HMT: u16 matCount, u16 pad, u32 texTbl, HmtMatRec[matCount],
 * followed by a table of matCount 32-bit offsets to HmtTexRec records.
 * The table entries are offsets, not a count-prefixed HmtTable. */
static void swap_hmt(uint8_t *buf, size_t sz)
{
    if (sz < 8) return;
    uint16_t mat_count = rd16be(buf + 0);
    uint32_t hmt_tbl = rd32be(buf + 4);
    /* HMT also carries the trailing TpoolTexRegArg records used by the
     * no-texture-animation path.  Convert their scalar header fields before
     * relocating the material table; pixel bytes remain in file order. */
    if (hmt_tbl != 0) {
        size_t extra_off = (size_t)hmt_tbl;
        while (extra_off + 4 <= sz && rd32be(buf + extra_off) != 0)
            extra_off += 4;
        if (extra_off + 4 <= sz) {
            extra_off += 4;
            swap_level_tex_atlas(buf + extra_off, sz - extra_off);
        }
    }
    swap16_at(buf, sz, 0);
    swap16_at(buf, sz, 2);
    swap32_at(buf, sz, 4);

    for (uint32_t i = 0; i < mat_count; i++) {
        size_t off = 8 + (size_t)i * 0x14;
        if (off + 0x14 > sz) break;
        swap16_at(buf, sz, off + 0); /* flags */
        swap16_at(buf, sz, off + 2); /* texIdx */
    }

    if (!hmt_tbl) return;
    /* Walk the NULL-terminated texTbl (not bounded by mat_count) and
     * deduplicate shared TexDesc targets so none are double-swapped. */
    uint32_t seen[256];
    uint32_t n_seen = 0;
    for (size_t tab = (size_t)hmt_tbl; tab + 4 <= sz; tab += 4) {
        uint32_t rel = rd32be(buf + tab);
        swap32_at(buf, sz, tab);
        if (rel == 0) break;
        if ((uint64_t)rel + 0x34 > sz) continue;
        int dup = 0;
        for (uint32_t s = 0; s < n_seen; s++) {
            if (seen[s] == rel) {
                dup = 1;
                break;
            }
        }
        if (dup) continue;
        if (n_seen < 256) seen[n_seen++] = rel;
        for (uint32_t k = 0; k < 8; k++)
            swap32_at(buf, sz, rel + k * 4); /* mips[8] */
        swap32_at(buf, sz, rel + 0x20);      /* palette / aux_data */
        swap32_at(buf, sz, rel + 0x24);      /* name_ptr / extra_data */
        swap16_at(buf, sz, rel + 0x28);      /* tile_w */
        swap16_at(buf, sz, rel + 0x2a);      /* tile_h */
        /* +0x2c..+0x2f: mips/fmt bytes stay in file order */
        swap32_at(buf, sz, rel + 0x30);      /* flags */
    }
}

/* BFN HOB records use 32-bit offsets from the HOB base.  Keep an immutable
 * big-endian copy for traversal: animation and LOD records can share words,
 * and converting one view must not change the offsets read through another. */
typedef struct {
    uint8_t *buf;
    const uint8_t *raw;
    size_t sz;
    uint8_t *vis;
} bfn_hob_ctx_t;

static int bfn_hob_range(const bfn_hob_ctx_t *c, uint32_t off, size_t n)
{
    return off <= c->sz && n <= c->sz - off;
}

static void bfn_hob_subpolys(bfn_hob_ctx_t *c, uint32_t off, uint32_t count)
{
    uint32_t p = off;
    for (uint32_t i = 0; i < count; i++) {
        if (!bfn_hob_range(c, p, 0x0c)) break;
        uint32_t flags = rd32be(c->raw + p + 0x00);
        uint32_t layout = rd32be(c->raw + p + 0x04);
        uint32_t step = (layout & 0x3F000000u) >> 22;
        if (step < 0x0c || p > c->sz || step > c->sz - p) break;

        swap32_at(c->buf, c->sz, p + 0x00); /* def_or_head / flags */
        swap32_at(c->buf, c->sz, p + 0x04); /* dist_or_src / layout */
        swap32_at(c->buf, c->sz, p + 0x08); /* flags_or_val / texmat */

        /* MeshSubDesc's layout word describes the streams following the
         * 12-byte header.  Vertex, normal, and UV indices are big-endian
         * u16 arrays; colors are byte RGBA and must remain untouched. */
        uint32_t nv = (flags & 0x800u) ? ((uint32_t)c->raw[p + 10] + 2u)
                                      : ((flags & 8u) ? 4u : 3u);
        uint32_t vtx_off = (layout >> 16) & 0xFCu;
        uint32_t nrm_off = (layout & 0xFC0u) >> 4;
        uint32_t aux_off = (layout & 0x3Fu) << 2;
        if (vtx_off >= 0x0c && vtx_off + nv * 2 <= step)
            swap16_span(c->buf, c->sz, p + vtx_off, nv);
        if ((flags & 0x40u) && nrm_off >= 0x0c && nrm_off != vtx_off) {
            uint32_t nn = (flags & 0x20u) ? nv : 1u;
            if (nrm_off + nn * 2 <= step)
                swap16_span(c->buf, c->sz, p + nrm_off, nn);
        }
        if ((flags & 4u) && aux_off >= 0x0c && aux_off + nv * 4 <= step)
            swap16_span(c->buf, c->sz, p + aux_off, nv * 2);
        p += step;
    }
}

/* Streamed _HOB chunk converter for opkg_cache_load_entry().
 * opkg_cache_register_model records chunks in g_opkg_chunk_pages (12B each:
 * u8 flags, u8 pad1, u16 size, s32 offset, u32 ptr).  flags&0x3F==0 is an
 * OpkgMeshChunk + OpkgSubPoly stream; flags&0x3F!=0 is a u16/s16 vertex/normal
 * array. */
static void swap_opkg_hob_chunk(const char *path, uint8_t *buf, size_t sz, int32_t file_offset)
{
    extern uint32_t g_opkg_cache[];
    extern uint32_t g_opkg_chunk_pages[];
    uint16_t num_chunks = *(const uint16_t *)((const uint8_t *)g_opkg_cache + 0x9C);
    uint16_t num_entries = *(const uint16_t *)((const uint8_t *)g_opkg_cache + 0x9E);
    const uint32_t *entry_pages = (const uint32_t *)((const uint8_t *)g_opkg_cache + 0x80);
    /* First search chunks belonging specifically to the entry whose name matches path. */
    const uint8_t *matched = NULL;
    const uint8_t *matched_ent = NULL;
    for (uint32_t e = 0; e < num_entries && !matched; e++) {
        uint32_t ep = entry_pages[e >> 6];
        if (!ep) break;
        const uint8_t *ent = (const uint8_t *)(uintptr_t)ep + (e & 63u) * 20u;
        uint32_t name_va = *(const uint32_t *)(ent + 0);
        if (!name_va || strcmp((const char *)(uintptr_t)name_va, path) != 0)
            continue;
        uint16_t first = *(const uint16_t *)(ent + 12);
        uint16_t cnt   = *(const uint16_t *)(ent + 14);
        for (uint32_t idx = first; idx < (uint32_t)first + cnt && idx < num_chunks; idx++) {
            uint32_t page_va = g_opkg_chunk_pages[idx >> 6];
            if (!page_va) break;
            const uint8_t *ch = (const uint8_t *)(uintptr_t)page_va + (idx & 63u) * 12u;
            uint16_t ch_sz = *(const uint16_t *)(ch + 2);
            int32_t ch_off = *(const int32_t *)(ch + 4);
            if (ch_off == file_offset && (size_t)ch_sz == sz) {
                matched = ch;
                matched_ent = ent;
                break;
            }
        }
    }
    for (uint32_t idx = 0; idx < num_chunks && !matched; idx++) {
        uint32_t page_va = g_opkg_chunk_pages[idx >> 6];
        if (!page_va) break;
        const uint8_t *ch = (const uint8_t *)(uintptr_t)page_va + (idx & 63u) * 12u;
        uint16_t ch_sz = *(const uint16_t *)(ch + 2);
        int32_t ch_off = *(const int32_t *)(ch + 4);
        if (ch_off == file_offset && (size_t)ch_sz == sz) {
            matched = ch;
            for (uint32_t e = 0; e < num_entries; e++) {
                uint32_t ep = entry_pages[e >> 6];
                if (!ep) break;
                const uint8_t *ent = (const uint8_t *)(uintptr_t)ep + (e & 63u) * 20u;
                uint16_t first = *(const uint16_t *)(ent + 12);
                uint16_t cnt   = *(const uint16_t *)(ent + 14);
                if (idx >= first && idx < (uint32_t)first + cnt) {
                    matched_ent = ent;
                    break;
                }
            }
            break;
        }
    }
    if (!matched) {
        /* Fallback: vertex/normal chunks are pure s16 triples */
        swap16_span(buf, sz, 0, sz / 2);
        return;
    }
    uint8_t flags = matched[0];
    uint8_t pad1  = matched[1];
    if (flags & 0x3Fu) {
        /* opkg_stream.c registers BOTH node->verts_off (s16[3]) and node->extra_verts_off
         * (raw s8[3] normals when flagsC & 0x80, f32[3] when flags8 & 2, else s16[3]) with
         * OPKG_CHUNK_TYPE_VERTS (1). Check chunk->ptr against &node->extra_verts_off so
         * s8[3] normal arrays are never scrambled by swap16_span. */
        uint32_t target_va = *(const uint32_t *)(matched + 8);
        if (matched_ent != NULL && target_va != 0) {
            uint32_t model_va = *(const uint32_t *)(matched_ent + 8);
            if (model_va != 0) {
                for (uint32_t lod = 0; lod < 5u; lod++) {
                    uint32_t list_va = *(const uint32_t *)(uintptr_t)(model_va + 0x18u + lod * 4u);
                    if (!list_va) continue;
                    uint16_t gcnt = *(const uint16_t *)(uintptr_t)list_va;
                    uint32_t grp = 0;
                    uint32_t ni = 0;
                    while (grp < gcnt) {
                        uint32_t node_va;
                        while ((node_va = *(const uint32_t *)(uintptr_t)(list_va + 4u + ni * 4u)) != 0) {
                            if (node_va + 0x28u == target_va) {
                                uint32_t flags8 = *(const uint32_t *)(uintptr_t)(node_va + 0x08u);
                                uint32_t flagsC = *(const uint32_t *)(uintptr_t)(node_va + 0x0Cu);
                                if (flagsC & 0x80u) {
                                    /* Raw s8[3] normals: leave byte order untouched. */
                                    return;
                                }
                                if (flags8 & 2u) {
                                    if (pad1 < sz)
                                        swap32_span(buf, sz, pad1, (sz - pad1) / 4);
                                    return;
                                }
                                if (pad1 < sz)
                                    swap16_span(buf, sz, pad1, (sz - pad1) / 2);
                                return;
                            }
                            ni++;
                        }
                        if (lod == 4u) break;
                        grp++;
                        ni++;
                    }
                }
            }
        }
        /* Vertex / normal s16 triples starting at pad1 */
        if (pad1 < sz)
            swap16_span(buf, sz, pad1, (sz - pad1) / 2);
        return;
    }
    /* Mesh chunk: OpkgMeshChunk at pad1 (16 B), followed by count OpkgSubPoly records. */
    if ((size_t)pad1 + 0x10u > sz) return;
    uint8_t *raw = malloc(sz);
    if (!raw) return;
    memcpy(raw, buf, sz);
    uint32_t sub_file_off = rd32be(raw + pad1 + 0x08);
    uint32_t count = rd32be(raw + pad1 + 0x0c);
    swap32_at(buf, sz, pad1 + 0x00);
    swap32_at(buf, sz, pad1 + 0x04);
    swap32_at(buf, sz, pad1 + 0x08);
    swap32_at(buf, sz, pad1 + 0x0c);
    if (sub_file_off >= (uint32_t)file_offset) {
        uint32_t p = sub_file_off - (uint32_t)file_offset;
        for (uint32_t i = 0; i < count; i++) {
            if (p + 0x0cu > sz) break;
            uint32_t sp_flags = rd32be(raw + p + 0x00);
            uint32_t layout = rd32be(raw + p + 0x04);
            uint32_t step = (layout & 0x3F000000u) >> 22;
            if (step < 0x0cu || p > sz || step > sz - p) break;
            swap32_at(buf, sz, p + 0x00); /* poly_flags */
            swap32_at(buf, sz, p + 0x04); /* layout */
            swap16_at(buf, sz, p + 0x08); /* model_or_extra (u16 tex index!) */
            swap16_at(buf, sz, p + 0x0a); /* padA */
            uint32_t nv = (sp_flags & 0x800u) ? ((uint32_t)raw[p + 10] + 2u)
                                              : ((sp_flags & 8u) ? 4u : 3u);
            uint32_t vtx_off = (layout >> 16) & 0xFCu;
            uint32_t nrm_off = (layout & 0xFC0u) >> 4;
            uint32_t aux_off = (layout & 0x3Fu) << 2;
            if (vtx_off >= 0x0c && vtx_off + nv * 2 <= step)
                swap16_span(buf, sz, p + vtx_off, nv);
            if ((sp_flags & 0x40u) && nrm_off >= 0x0c && nrm_off != vtx_off) {
                uint32_t nn = (sp_flags & 0x20u) ? nv : 1u;
                if (nrm_off + nn * 2 <= step)
                    swap16_span(buf, sz, p + nrm_off, nn);
            }
            if ((sp_flags & 4u) && aux_off >= 0x0c && aux_off + nv * 4 <= step)
                swap16_span(buf, sz, p + aux_off, nv * 2);
            p += step;
        }
    }
    free(raw);
}

static void bfn_hob_mesh(bfn_hob_ctx_t *c, uint32_t off)
{
    while (off && bfn_hob_range(c, off, 0x10) && !c->vis[off]) {
        c->vis[off] = 1;
        uint32_t next = rd32be(c->raw + off);
        uint32_t flags = rd32be(c->raw + off + 0x08);
        uint32_t count = rd32be(c->raw + off + 0x0c);
        swap32_at(c->buf, c->sz, off + 0x00); /* next */
        swap32_at(c->buf, c->sz, off + 0x04); /* dist_or_src */
        swap32_at(c->buf, c->sz, off + 0x08); /* flags_or_val */
        swap32_at(c->buf, c->sz, off + 0x0c); /* lod_or_flags */
        if (flags && count) bfn_hob_subpolys(c, flags, count);
        off = next;
    }
}

static void bfn_hob_mesh_list(bfn_hob_ctx_t *c, uint32_t off)
{
    while (off && bfn_hob_range(c, off, 0x2c) && !c->vis[off]) {
        c->vis[off] = 1;
        uint32_t next = rd32be(c->raw + off);
        uint32_t mesh = rd32be(c->raw + off + 0x20);
        if (off >= 4 && !c->vis[off - 4]) {
            c->vis[off - 4] = 1;
            swap32_at(c->buf, c->sz, off - 4); /* backlink */
        }
        swap32_at(c->buf, c->sz, off + 0x00); /* next */
        swap32_at(c->buf, c->sz, off + 0x08); /* flags8 */
        swap32_at(c->buf, c->sz, off + 0x0c); /* flagsC */
        swap32_at(c->buf, c->sz, off + 0x20); /* mesh */
        uint32_t flags8    = rd32be(c->raw + off + 0x08);
        uint32_t flagsC    = rd32be(c->raw + off + 0x0c);
        uint32_t verts_off = rd32be(c->raw + off + 0x24);
        uint32_t extra_off = rd32be(c->raw + off + 0x28);
        uint16_t vert_cnt  = bfn_hob_range(c, off, 0x48) ? rd16be(c->raw + off + 0x44) : 0;
        uint16_t extra_cnt = bfn_hob_range(c, off, 0x48) ? rd16be(c->raw + off + 0x46) : 0;
        swap32_at(c->buf, c->sz, off + 0x24); /* extra_data / verts_off */
        swap32_at(c->buf, c->sz, off + 0x28); /* aux_ptr / extra_verts_off */
        if (bfn_hob_range(c, off, 0x48)) {
            swap16_at(c->buf, c->sz, off + 0x44); /* vert_count */
            swap16_at(c->buf, c->sz, off + 0x46); /* extra_vert_count */
        }
        if (verts_off && vert_cnt && bfn_hob_range(c, verts_off, (size_t)vert_cnt * 6) && !c->vis[verts_off]) {
            c->vis[verts_off] = 1;
            swap16_span(c->buf, c->sz, verts_off, (size_t)vert_cnt * 3);
        }
        if (extra_off && extra_cnt && !(flagsC & 0x80u) && !c->vis[extra_off]) {
            if (flags8 & 2u) {
                if (bfn_hob_range(c, extra_off, (size_t)extra_cnt * 12)) {
                    c->vis[extra_off] = 1;
                    swap32_span(c->buf, c->sz, extra_off, (size_t)extra_cnt * 3);
                }
            } else if (bfn_hob_range(c, extra_off, (size_t)extra_cnt * 6)) {
                c->vis[extra_off] = 1;
                swap16_span(c->buf, c->sz, extra_off, (size_t)extra_cnt * 3);
            }
        }
        if (mesh) bfn_hob_mesh(c, mesh);
        off = next;
    }
}

static void bfn_hob_tree(bfn_hob_ctx_t *c, uint32_t off)
{
    while (off && bfn_hob_range(c, off, 0x7c) && !c->vis[off]) {
        c->vis[off] = 1;
        uint32_t next = rd32be(c->raw + off);
        uint32_t child = rd32be(c->raw + off + 0x08);
        uint32_t state = rd32be(c->raw + off + 0x10);
        swap32_at(c->buf, c->sz, off + 0x00); /* next */
        swap32_at(c->buf, c->sz, off + 0x04); /* dist_or_src */
        swap32_at(c->buf, c->sz, off + 0x08); /* child */
        swap32_at(c->buf, c->sz, off + 0x0c); /* lod_or_flags */
        swap32_at(c->buf, c->sz, off + 0x10); /* state_10 */
        for (uint32_t p = 0x14; p < 0x44; p += 4)
            swap32_at(c->buf, c->sz, off + p); /* mtx */
        swap32_at(c->buf, c->sz, off + 0x44); /* flags */
        for (uint32_t p = 0x48; p < 0x7c; p += 4)
            swap32_at(c->buf, c->sz, off + p); /* pivot/scale/quat/pos */
        if (state) bfn_hob_mesh_list(c, state);
        if (child) bfn_hob_tree(c, child);
        off = next;
    }
}

static void bfn_hob_lod(bfn_hob_ctx_t *c, uint32_t off, uint32_t lod_idx)
{
    if (!bfn_hob_range(c, off, 4) || c->vis[off]) return;
    c->vis[off] = 1;
    uint32_t group_count = rd16be(c->raw + off);
    swap16_at(c->buf, c->sz, off + 0); /* groupCount */
    swap16_at(c->buf, c->sz, off + 2); /* pad */

    /* Each group is a NULL-terminated object-pointer array.  The retail
     * loader skips the NULL between groups; LOD 4 is the final group. */
    size_t p = (size_t)off + 4;
    uint32_t group = 0;
    while (group < group_count && bfn_hob_range(c, (uint32_t)p, 4)) {
        while (bfn_hob_range(c, (uint32_t)p, 4)) {
            uint32_t rel = rd32be(c->raw + p);
            if (!rel) break; /* leave p on the NULL separator */
            swap32_at(c->buf, c->sz, p);
            bfn_hob_mesh_list(c, rel);
            p += 4;
        }
        if (lod_idx == PC_HOB_LOD_LAST_IDX) break;
        group++;
        if (!bfn_hob_range(c, (uint32_t)p, 4)) break;
        p += 4; /* NULL separator */
    }
}

static void bfn_hob_anim(bfn_hob_ctx_t *c, uint32_t off)
{
    if (!bfn_hob_range(c, off, 4) || c->vis[off]) return;
    c->vis[off] = 1;
    uint16_t count0 = rd16be(c->raw + off);
    swap16_at(c->buf, c->sz, off + 0); /* nodeCount */
    swap16_at(c->buf, c->sz, off + 2); /* subCount */
    /* HobModelGeom entries start at +0x04: { u32 links; HobBoneSrcData *data; }[nodeCount].
     * links packs (parent<<24)|(child<<8)|next (1-based bone indices) read in hob_inst_create(). */
    for (uint32_t j = 0; j < count0 && bfn_hob_range(c, off + 4 + j * 8, 8); j++) {
        size_t p = (size_t)off + 4 + (size_t)j * 8;
        swap32_at(c->buf, c->sz, p + 0); /* links */
        swap32_at(c->buf, c->sz, p + 4); /* data */
    }
}

static void bfn_hob_hardpoints(bfn_hob_ctx_t *c, uint32_t off)
{
    while (off && bfn_hob_range(c, off, 8) && !c->vis[off]) {
        if (c->raw[off] == 0)
            break;
        c->vis[off] = 1;
        /* HardpointEntry: u8 name[6], u8 boneIdx, u8 count, then count * HardpointData (9 f32 = 36 B). */
        uint8_t count = c->raw[off + 7];
        size_t data_off = (size_t)off + 8;
        size_t data_bytes = (size_t)count * 36u;
        if (data_off + data_bytes > c->sz)
            break;
        for (size_t p = 0; p < data_bytes; p += 4)
            swap32_at(c->buf, c->sz, data_off + p);
        off = (uint32_t)(data_off + data_bytes);
    }
}

static void bfn_hob_tags(bfn_hob_ctx_t *c, uint32_t off)
{
    while (off && bfn_hob_range(c, off, 0x0c) && !c->vis[off]) {
        uint32_t rel = rd32be(c->raw + off);
        if (!rel) break;
        c->vis[off] = 1;
        swap32_at(c->buf, c->sz, off + 0); /* ptr */
        /* +0x04..+0x0A is a 7-byte ASCII tag name ("eng_a", "glw_a", "chrome", "wnd_a", ...)
         * and +0x0B is u8 node_idx (see hob_model.c / engine_exhaust.c / craft_thruster_fx.c).
         * Keep +0x04..+0x0B in raw byte order; hob_model_mark_glow_meshes() decodes the 3-char
         * prefix endian-safely via F5_BE_BYTES32(). */
        off += 0x0c;
    }
}

static void bfn_hob_anim_bind(bfn_hob_ctx_t *c, uint32_t off)
{
    if (!bfn_hob_range(c, off, 0x38) || c->vis[off]) return;
    c->vis[off] = 1;
    uint32_t count = rd32be(c->raw + off + 0x28);
    uint32_t entries = rd32be(c->raw + off + 0x2c);
    uint32_t event_count = rd32be(c->raw + off + 0x30);
    uint32_t events = rd32be(c->raw + off + 0x34);
    /* AnimPoseData floats: transScale (+0x14..+0x1F), startFrame (+0x20), endFrame (+0x24) */
    for (uint32_t p = 0x14; p < 0x28; p += 4)
        swap32_at(c->buf, c->sz, off + p);
    swap32_at(c->buf, c->sz, off + 0x28); /* count */
    swap32_at(c->buf, c->sz, off + 0x2c); /* entries */
    swap32_at(c->buf, c->sz, off + 0x30); /* event_cnt */
    swap32_at(c->buf, c->sz, off + 0x34); /* events */

    if (entries != 0 && off + entries <= c->sz &&
        count <= (c->sz - off - entries) / 0x20) {
        for (uint32_t i = 0; i < count; i++) {
            uint32_t tr = off + entries + i * 0x20;
            if (!bfn_hob_range(c, tr, 0x20) || c->vis[tr]) continue;
            c->vis[tr] = 1;
            uint32_t pos_count = rd32be(c->raw + tr + 0x10);
            uint32_t pos_keys = rd32be(c->raw + tr + 0x14);
            uint32_t rot_count = rd32be(c->raw + tr + 0x18);
            uint32_t rot_keys = rd32be(c->raw + tr + 0x1c);
            swap32_at(c->buf, c->sz, tr + 0x00); /* node_idx */
            swap32_at(c->buf, c->sz, tr + 0x10);
            swap32_at(c->buf, c->sz, tr + 0x14);
            swap32_at(c->buf, c->sz, tr + 0x18);
            swap32_at(c->buf, c->sz, tr + 0x1c);
            for (uint32_t which = 0; which < 2; which++) {
                uint32_t n = which == 0 ? pos_count : rot_count;
                uint32_t rel = which == 0 ? pos_keys : rot_keys;
                if (n == 0 || rel == 0 || off + rel > c->sz) continue;
                if (n > (c->sz - off - rel) / 0x40) n = (c->sz - off - rel) / 0x40;
                for (uint32_t j = 0; j < n; j++) {
                    size_t key = (size_t)off + rel + (size_t)j * 0x40;
                    if (key + 0x40 > c->sz || c->vis[key]) continue;
                    c->vis[key] = 1;
                    for (uint32_t k = 0; k < 16; k++)
                        swap32_at(c->buf, c->sz, key + k * 4);
                }
            }
        }
    }
    if (events != 0 && off + events <= c->sz &&
        event_count <= (c->sz - off - events) / 8) {
        for (uint32_t i = 0; i < event_count; i++) {
            size_t ev = (size_t)off + events + (size_t)i * 8;
            if (ev + 8 > c->sz || c->vis[ev]) continue;
            c->vis[ev] = 1;
            for (uint32_t k = 0; k < 4; k++)
                swap16_at(c->buf, c->sz, ev + k * 2);
        }
    }
}

static void bfn_hob_coll_prims(bfn_hob_ctx_t *c, uint32_t off)
{
    while (off && bfn_hob_range(c, off, 4) && !c->vis[off]) {
        uint8_t type = c->raw[off + 0];
        uint8_t node_idx = c->raw[off + 1];
        c->vis[off] = 1;
        /* CollPrim array terminates at nodeIdx == 0xFF (or unsupported type != 0/1). */
        if (node_idx == 0xFFu || (type != 0u && type != 1u)) {
            break;
        }
        if (!bfn_hob_range(c, off, 0x1Cu)) {
            break;
        }
        /* CollPrim (0x1C B): u8 type, u8 nodeIdx, u16 pad02, Vec3f min (+0x04), Vec3f max (+0x10). */
        swap16_at(c->buf, c->sz, off + 2);
        for (uint32_t p = 4; p < 0x1Cu; p += 4) {
            swap32_at(c->buf, c->sz, off + p);
        }
        off += 0x1Cu;
    }
}

static void swap_hob_bfn(uint8_t *buf, size_t sz)
{
    if (sz < 8) return;
    uint16_t count = rd16be(buf + 0);
    uint8_t *raw = malloc(sz);
    uint8_t *vis = calloc(sz, 1);
    if (!raw || !vis) {
        free(raw);
        free(vis);
        return;
    }
    memcpy(raw, buf, sz);
    swap16_at(buf, sz, 0);
    swap16_at(buf, sz, 2);
    swap32_at(buf, sz, 4); /* dataSize */

    bfn_hob_ctx_t c = { buf, raw, sz, vis };
    for (uint32_t i = 0; i < count; i++) {
        size_t base = 8 + (size_t)i * 0x80;
        if (base + 0x80 > sz) break;
        uint32_t root = rd32be(raw + base + 0x10);
        uint32_t anim = rd32be(raw + base + 0x14);
        uint32_t anim_extra = rd32be(raw + base + 0x40);
        uint32_t tags = rd32be(raw + base + 0x30);
        uint32_t hardpoints = rd32be(raw + base + 0x34);
        uint32_t coll_prims = rd32be(raw + base + 0x64);
        uint32_t lods[5];
        static const uint8_t ptr_offs[] = {
            0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28,
            0x2c, 0x30, 0x34, 0x40, 0x64
        };
        for (uint32_t k = 0; k < 5; k++)
            lods[k] = rd32be(raw + base + 0x18 + k * 4);
        for (size_t k = 0; k < sizeof(ptr_offs) / sizeof(ptr_offs[0]); k++)
            swap32_at(buf, sz, base + ptr_offs[k]);
        swap16_at(buf, sz, base + 0x44); /* flags44 */
        swap16_at(buf, sz, base + 0x46); /* state_idx */
        swap16_at(buf, sz, base + 0x4a); /* ref_count */
        /* Model scale and bounds are big-endian floats in the entry tail.
         * The +0x64 word is CollModelHdr.prims (CollPrim[] offset), already
         * swapped with the other pointers above and converted below. */
        for (uint32_t p = 0x38; p <= 0x3c; p += 4)
            swap32_at(buf, sz, base + p);
        for (uint32_t p = 0x50; p <= 0x60; p += 4)
            swap32_at(buf, sz, base + p);
        for (uint32_t p = 0x68; p <= 0x7c; p += 4)
            swap32_at(buf, sz, base + p);
        if (root) bfn_hob_tree(&c, root);
        if (anim) bfn_hob_anim(&c, anim);
        if (anim_extra) bfn_hob_anim_bind(&c, anim_extra);
        for (uint32_t k = 0; k < 5; k++)
            if (lods[k]) bfn_hob_lod(&c, lods[k], k);
        if (tags) bfn_hob_tags(&c, tags);
        if (hardpoints) bfn_hob_hardpoints(&c, hardpoints);
        if (coll_prims) bfn_hob_coll_prims(&c, coll_prims);
    }
    free(raw);
    free(vis);
}

/* Targeted HD seam-weld fixups for retail HOB models whose sub-parts have
 * sub-N64-pixel gaps that were invisible at 240p/300p but open into hairline
 * cracks at HD/4K resolutions.  Runs after swap_hob_bfn() on native-LE data. */
static void pc_hob_patch_known_seams(const char *name, uint8_t *buf, size_t sz)
{
    size_t nlen;
    uint16_t count;
    uint32_t lod0;
    uint32_t mesh0;
    uint32_t verts_off;
    uint16_t vert_cnt;
    int16_t *verts;
    size_t i;

    if (!name || !buf || sz < 8 + 0x80) {
        return;
    }
    nlen = strlen(name);
    if (nlen < 11 || strcmp(name + nlen - 11, "leclogo_HOB") != 0) {
        return;
    }
    memcpy(&count, buf, sizeof(count));
    if (count < 1 || memcmp(buf + 8, "lec\0", 4) != 0) {
        return;
    }
    memcpy(&lod0, buf + 8 + 0x18, sizeof(lod0));
    if (lod0 == 0 || (size_t)lod0 + 4 > sz) {
        return;
    }
    mesh0 = 0;
    {
        uint16_t group_count = 0;
        size_t p = (size_t)lod0 + 4;
        uint16_t g = 0;
        memcpy(&group_count, buf + lod0, sizeof(group_count));
        while (g < group_count && p + 4 <= sz && mesh0 == 0) {
            uint32_t rel = 0;
            memcpy(&rel, buf + p, sizeof(rel));
            p += 4;
            if (rel == 0) {
                g++;
            } else {
                mesh0 = rel;
            }
        }
    }
    if (mesh0 == 0 || (size_t)mesh0 + 0x48 > sz) {
        return;
    }
    memcpy(&verts_off, buf + mesh0 + 0x24, sizeof(verts_off));
    memcpy(&vert_cnt, buf + mesh0 + 0x44, sizeof(vert_cnt));
    if (vert_cnt != 418 || verts_off == 0 || (size_t)verts_off + (size_t)vert_cnt * 6 > sz) {
        return;
    }
    verts = (int16_t *)(buf + verts_off);
    /* Verify expected knee-gap signature (Y=3599 thigh bottom vs Y=3622 shin top). */
    if (verts[8 * 3 + 1] != 3599 || verts[2 * 3 + 1] != 3622 ||
        verts[24 * 3 + 1] != 3599 || verts[18 * 3 + 1] != 3622) {
        return;
    }
    {
        /* Weld opposing joint caps to their exact pairwise midpoint so the
         * knees (23-unit gap) and right-arm joints (2.5-6.3-unit gaps) stay
         * watertight at any HD/4K resolution. */
        static const uint16_t weld_pairs[][2] = {
            /* Right knee */
            { 2, 8 }, { 3, 9 }, { 4, 14 }, { 5, 15 },
            /* Left knee */
            { 18, 24 }, { 19, 25 }, { 20, 30 }, { 21, 31 },
            /* Right elbow */
            { 106, 116 }, { 107, 117 }, { 112, 118 }, { 113, 119 },
            /* Right wrist */
            { 98, 108 }, { 99, 109 }, { 104, 110 }, { 105, 111 }
        };
        static const uint16_t shoulder_verts[] = { 114, 115, 120, 121 };

        for (i = 0; i < sizeof(weld_pairs) / sizeof(weld_pairs[0]); i++) {
            uint16_t a = weld_pairs[i][0];
            uint16_t b = weld_pairs[i][1];
            int16_t mx = (int16_t)(((int32_t)verts[a * 3 + 0] + (int32_t)verts[b * 3 + 0]) / 2);
            int16_t my = (int16_t)(((int32_t)verts[a * 3 + 1] + (int32_t)verts[b * 3 + 1]) / 2);
            int16_t mz = (int16_t)(((int32_t)verts[a * 3 + 2] + (int32_t)verts[b * 3 + 2]) / 2);
            verts[a * 3 + 0] = mx;
            verts[a * 3 + 1] = my;
            verts[a * 3 + 2] = mz;
            verts[b * 3 + 0] = mx;
            verts[b * 3 + 1] = my;
            verts[b * 3 + 2] = mz;
        }
        /* Tuck the right shoulder 12 units inward so its 8-unit torso gap closes cleanly. */
        for (i = 0; i < sizeof(shoulder_verts) / sizeof(shoulder_verts[0]); i++) {
            uint16_t idx = shoulder_verts[i];
            verts[idx * 3 + 0] = (int16_t)(verts[idx * 3 + 0] - 12);
        }
    }
}

/* ---------------- 2b. Sector-engine level asset converters (level/mXX/*) - */

/* level/lXX/wrld (590 B = 0x24E B, verified across all 17 retail levels) */
/* level/mXX/wrld (64 B = 0x40 B in BFN) */
static void swap_level_wrld(uint8_t *buf, size_t sz)
{
    swap32_span(buf, sz, 0x00, 4);    /* 0x00..0x0F: pad0, vert_count, face_count, pnts_count */
    swap16_span(buf, sz, 0x10, 16);   /* 0x10..0x2F: u16 counts (sectorCount@+0x12, tmat_count@+0x14, ...) */
    swap32_span(buf, sz, 0x30, 4);    /* 0x30..0x3F: fog_far + Vec3f offset */
}

/* level/mXX/esrf: WorldFaceRec[] (8 B: u32 flags, u16 vidx_hi, u8 cache_slot, u8 vidx_lo) */
static void swap_level_esrf(uint8_t *buf, size_t sz)
{
    for (size_t off = 0; off + 8 <= sz; off += 8) {
        swap32_at(buf, sz, off + 0);
        swap16_at(buf, sz, off + 4);
        /* +6 cache_slot (u8), +7 vidx_lo (u8) raw */
    }
}

/* level/mXX/sect: BFN WorldSectorRec[] (68 B = 0x44 B) */
static void swap_level_sect(uint8_t *buf, size_t sz)
{
    for (size_t off = 0; off + 0x44 <= sz; off += 0x44) {
        swap16_at(buf, sz, off + 0x00);       /* flags */
        swap16_at(buf, sz, off + 0x02);       /* faceStart */
        /* +0x04..+0x0B: faceCount (u8), ambient RGB, tint RGBA raw */
        swap16_span(buf, sz, off + 0x0C, 22); /* +0x0C..+0x37: vertStart, portalStart, vidx, bbox, center */
        swap16_span(buf, sz, off + 0x38, 4);  /* +0x38..+0x3F: pad + Vec3s (+0x3A/+0x3C/+0x3E) */
        swap32_at(buf, sz, off + 0x40);       /* extra_flags (BFN +4B) */
    }
}

/* level/lXX/port: self-delimiting portal records (17/17 retail levels verified) */
static void swap_level_port(uint8_t *buf, size_t sz)
{
    size_t off = 0;
    while (off + 6 <= sz) {
        uint8_t flags = buf[off];
        /* +0 flags (u8), +1 f1 (u8) raw */
        swap16_at(buf, sz, off + 2);
        swap16_at(buf, sz, off + 4);
        if (flags == 0) {
            off += 6;
        } else {
            size_t p = off + 6;
            while (p + 2 <= sz) {
                uint16_t v = rd16be(buf + p);
                swap16_at(buf, sz, p);
                p += 2;
                if (v & 0x8000u)
                    break;
            }
            off = p;
        }
    }
}

/* Sector-engine level resource dispatcher */

/* ---------------- 3. res_load_by_name dispatcher ------------------------- */

extern void *pc_hle_current_thread_va(void);

/* Fiber-local res_load_by_name / asset_load_file nesting depth (keyed by
 * guest OSThread VA so concurrent cooperative fibers performing direct
 * drive_ring_post_read() never skip conversion while another fiber is yielded
 * inside asset_load_file()). */
#define PC_RESLOAD_SLOTS 64
static struct {
    uintptr_t tid;
    int depth;
} s_resload_depth[PC_RESLOAD_SLOTS];

static int resload_get_depth(void)
{
    uintptr_t tid = (uintptr_t)pc_hle_current_thread_va();
    if (!tid) tid = 1;
    for (int i = 0; i < PC_RESLOAD_SLOTS; i++) {
        if (s_resload_depth[i].tid == tid)
            return s_resload_depth[i].depth;
    }
    return 0;
}

static void resload_add_depth(int delta)
{
    uintptr_t tid = (uintptr_t)pc_hle_current_thread_va();
    if (!tid) tid = 1;
    int empty = -1;
    for (int i = 0; i < PC_RESLOAD_SLOTS; i++) {
        if (s_resload_depth[i].tid == tid) {
            s_resload_depth[i].depth += delta;
            if (s_resload_depth[i].depth <= 0) {
                s_resload_depth[i].depth = 0;
                s_resload_depth[i].tid = 0;
            }
            return;
        }
        if (empty < 0 && s_resload_depth[i].tid == 0)
            empty = i;
    }
    if (delta > 0 && empty >= 0) {
        s_resload_depth[empty].tid = tid;
        s_resload_depth[empty].depth = delta;
    }
}

void pc_asset_endian_on_thread_destroy(void *thread_va)
{
    uintptr_t tid = (uintptr_t)thread_va;
    if (!tid) return;
    for (int i = 0; i < PC_RESLOAD_SLOTS; i++) {
        if (s_resload_depth[i].tid == tid) {
            s_resload_depth[i].tid = 0;
            s_resload_depth[i].depth = 0;
            return;
        }
    }
}

static int dispatch_level_res(const char *leaf, uint8_t *buf, size_t sz)
{
    /* Pure u16/s16 tables */
    if (strcmp(leaf, "vert") == 0 || strcmp(leaf, "norm") == 0 ||
        strcmp(leaf, "trlc") == 0 || strcmp(leaf, "pvsl") == 0 ||
        strcmp(leaf, "trst") == 0) {
        swap16_span(buf, sz, 0, sz / 2);
        return 1;
    }
    if (strcmp(leaf, "tmat") == 0) {
        swap_level_tex_atlas(buf, sz);
        return 1;
    }
    /* Pure u32/f32 tables */
    if (strcmp(leaf, "plst") == 0) {
        swap32_span(buf, sz, 0, sz / 4);
        return 1;
    }
    /* Pure raw u8 tables (BMP minimap) */
    if (strcmp(leaf, "map") == 0)
        return 1;

    /* Structured mixed-width sector-engine tables */
    if (strcmp(leaf, "wrld") == 0) {
        swap_level_wrld(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "esrf") == 0) {
        swap_level_esrf(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "sect") == 0) {
        swap_level_sect(buf, sz);
        return 1;
    }
    if (strcmp(leaf, "port") == 0) {
        swap_level_port(buf, sz);
        return 1;
    }
    return 0;
}

typedef struct {
    uintptr_t buf;
    size_t sz;
    uint32_t hash;
    uint32_t name_hash;
} pc_asset_converted_rec_t;

static pc_asset_converted_rec_t s_converted[32];
static size_t s_converted_next;

static uint32_t pc_asset_hash_bytes(const uint8_t *buf, size_t sz)
{
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < sz; i++) {
        h ^= buf[i];
        h *= 16777619u;
    }
    return h;
}

static uint32_t pc_asset_hash_name(const char *name)
{
    return pc_asset_hash_bytes((const uint8_t *)name, strlen(name));
}

static int pc_asset_conversion_seen(const char *name, const uint8_t *buf, size_t sz)
{
    uint32_t hash = pc_asset_hash_bytes(buf, sz);
    uint32_t name_hash = pc_asset_hash_name(name);
    for (size_t i = 0; i < sizeof(s_converted) / sizeof(s_converted[0]); i++) {
        if (s_converted[i].buf == (uintptr_t)buf && s_converted[i].sz == sz &&
            s_converted[i].hash == hash && s_converted[i].name_hash == name_hash)
            return 1;
    }
    return 0;
}

static void pc_asset_conversion_mark(const char *name, uint8_t *buf, size_t sz)
{
    size_t i = s_converted_next++ % (sizeof(s_converted) / sizeof(s_converted[0]));
    s_converted[i].buf = (uintptr_t)buf;
    s_converted[i].sz = sz;
    s_converted[i].hash = pc_asset_hash_bytes(buf, sz);
    s_converted[i].name_hash = pc_asset_hash_name(name);
}

static int is_hmt_path(const char *s)
{
    size_t n = s ? strlen(s) : 0;
    return (n >= 4 && strcmp(s + n - 4, "_HMT") == 0) ||
           (n >= 3 && strcmp(s + n - 3, "_HM") == 0);
}

static int is_hob_path(const char *s)
{
    size_t n = s ? strlen(s) : 0;
    return (n >= 4 && strcmp(s + n - 4, "_HOB") == 0) ||
           (n >= 3 && strcmp(s + n - 3, "_HO") == 0);
}

static void pc_asset_swap_by_name(const char *name, uint8_t *buf, size_t sz)
{
    if (!name || !buf || sz == 0) return;
    if (pc_asset_conversion_seen(name, buf, sz)) return;

    size_t nlen = strlen(name);
    if (strcmp(name, "gamesave") == 0) {
        swap_gamesave(buf, sz);
    } else if (strcmp(name, "fonts/starwars50") == 0) {
        /* fonts/starwars50 has a 16-byte TextPageDim header + 4-bit glyph bitmaps,
         * not a 256-entry GlyphDesc font table. */
        swap_backdrop(buf, sz);
    } else if (strncmp(name, "fonts/", 6) == 0) {
        swap_font(buf, sz);
    } else if (strncmp(name, "backdrop/", 9) == 0) {
        if (icon_file_looks_valid(buf, sz))
            swap_icon_file(buf, sz);
        else
            swap_backdrop(buf, sz);
    } else if (strcmp(name, "sound/sdir") == 0) {
        swap_sound_sdir(buf, sz);
    } else if (strcmp(name, "sound/pool") == 0) {
        swap_sound_pool(buf, sz);
    } else if (strcmp(name, "sound/proj") == 0) {
        swap_sound_proj(buf, sz);
    } else if (strncmp(name, "sound/s_", 8) == 0) {
        swap_sound_song(buf, sz);
    } else if (strcmp(name, "level/tpld") == 0) {
        swap16_span(buf, sz, 0, sz / 2);
    } else if (strcmp(name, "dust_PAL") == 0 ||
               strcmp(name, "firework_PAL") == 0 ||
               strcmp(name, "lght_PAL") == 0 ||
               strcmp(name, "lights_PAL") == 0 ||
               strcmp(name, "genrc/part_pal") == 0 ||
               strcmp(name, "genrc/qupa_pal") == 0) {
        /* These assets are byte-wide RGBA ramps and alpha tables.  Their
         * consumers index bytes directly; swapping words would destroy the
         * palette even though the buffer is big-endian on the N64. */
    } else if (strcmp(name, "weapon_info") == 0) {
        /* Eight WeaponInfoEntry records, eight bytes each.  The damage and
         * reserved fields are big-endian u16 values. */
        swap16_span(buf, sz, 0, sz / 2);
    } else if (strcmp(name, "medal_info") == 0) {
        /* MedalLoadReq[76]: 16 B each: f32 time_sec, u16 enemies, u16 accuracy,
         * u16 friendlies, u16 bonuses, u32 lives. */
        for (size_t off = 0; off + 0x10 <= sz; off += 0x10) {
            swap32_at(buf, sz, off + 0x00);
            swap16_at(buf, sz, off + 0x04);
            swap16_at(buf, sz, off + 0x06);
            swap16_at(buf, sz, off + 0x08);
            swap16_at(buf, sz, off + 0x0a);
            swap32_at(buf, sz, off + 0x0c);
        }
    } else if (strrchr(name, '/') != NULL &&
               strcmp(strrchr(name, '/') + 1, "dat") == 0) {
        swap_level_dat(buf, sz);
    } else if (strrchr(name, '/') != NULL &&
               strcmp(strrchr(name, '/') + 1, "hmp") == 0) {
        swap_hmp(buf, sz);
    } else if (strrchr(name, '/') != NULL &&
               strcmp(strrchr(name, '/') + 1, "tex") == 0) {
        swap_level_tex_atlas(buf, sz);
    } else if (strrchr(name, '/') != NULL &&
               strcmp(strrchr(name, '/') + 1, "spl") == 0) {
        swap_level_spl(buf, sz);
    } else if (strncmp(name, "level/", 6) == 0 && strchr(name + 6, '/') != NULL &&
               dispatch_level_res(strchr(name + 6, '/') + 1, buf, sz)) {
        /* Handled by dispatch_level_res */
    } else if (strncmp(name, "ov/", 3) == 0) {
        swap_icon_file(buf, sz);
    } else if (pc_asset_looks_tex_pack(buf, sz)) {
        swap_tex_pack(buf, sz);
    } else if (is_hmt_path(name)) {
        swap_hmt(buf, sz);
    } else if (is_hob_path(name)) {
        swap_hob_bfn(buf, sz);
        pc_hob_patch_known_seams(name, buf, sz);
    } else {
        /* Loud diagnostic for any newly encountered asset format so no
         * silent endian mismatch can ever slip past bring-up testing. */
        fprintf(stderr, "[pc_asset] UNHANDLED res_load_by_name '%s' sz=%zu "
                        "head=%02x%02x%02x%02x %02x%02x%02x%02x %02x%02x%02x%02x %02x%02x%02x%02x\n",
                name, sz,
                sz > 0  ? buf[0]  : 0, sz > 1  ? buf[1]  : 0,
                sz > 2  ? buf[2]  : 0, sz > 3  ? buf[3]  : 0,
                sz > 4  ? buf[4]  : 0, sz > 5  ? buf[5]  : 0,
                sz > 6  ? buf[6]  : 0, sz > 7  ? buf[7]  : 0,
                sz > 8  ? buf[8]  : 0, sz > 9  ? buf[9]  : 0,
                sz > 10 ? buf[10] : 0, sz > 11 ? buf[11] : 0,
                sz > 12 ? buf[12] : 0, sz > 13 ? buf[13] : 0,
                sz > 14 ? buf[14] : 0, sz > 15 ? buf[15] : 0);
        return;
    }

    pc_asset_conversion_mark(name, buf, sz);
    if (trace_enabled())
        fprintf(stderr, "[pc_asset] res_load_by_name '%s' sz=%zu converted\n", name, sz);
}

static void pc_asset_convert_loaded(char *name, void *buf)
{
    if (buf && name) {
        int32_t sz = drive_entry_stored_size(g_data_drive, name);
        if (trace_enabled())
            fprintf(stderr, "[pc_asset] loaded '%s' buf=%p sz=%d\n", name, buf, sz);
        if (sz > 0)
            pc_asset_swap_by_name(name, (uint8_t *)buf, (size_t)sz);
    }
}

extern void *__real_res_load_by_name(char *name, int32_t flags);
void *__wrap_res_load_by_name(char *name, int32_t flags)
{
    resload_add_depth(+1);
    void *buf = __real_res_load_by_name(name, flags);
    resload_add_depth(-1);
    if (resload_get_depth() == 0)
        pc_asset_convert_loaded(name, buf);
    return buf;
}

/* asset_load_file and res_load_by_name are aliases in the retail link map,
 * but the linker wrap facility does not rewrite calls through the other
 * alias.  Wrap both entry points with per-fiber nesting depth so every outer
 * asset load converts exactly once without suppressing concurrent fibers. */
extern void *__real_asset_load_file(char *name, int32_t flags);
void *__wrap_asset_load_file(char *name, int32_t flags)
{
    resload_add_depth(+1);
    void *buf = __real_asset_load_file(name, flags);
    resload_add_depth(-1);
    if (resload_get_depth() == 0)
        pc_asset_convert_loaded(name, buf);
    return buf;
}

/* [decompcharge] Deterministic guest decompress-work charges.
 * rc bills retired guest instructions (1 tick / 2 insns); pc runs
 * the same code natively and cannot count insns, but the dominant
 * boot burst is asset decompression whose work is an exact
 * function of input sizes (jpeg pixels, LZ output bytes). Charge
 * those here; the pending ticks flush at driver quiescence
 * (pc_hle_charge_add). Ks are milli-ticks per unit, calibrated
 * against recomp milestones. IJIM_DECOMPCHARGE=0 disables. */
static int pc_decompcharge_on(void)
{
    /* Default OFF (measured 2026-12-15): jpeg charge calibrates the
     * task850 field exactly (K=6300 -> 877 == rc) yet voice-steal
     * victims and dropout windows are invariant to it (guest-CPU
     * scheduling feedback, not global phase). Opt-in via
     * IJIM_DECOMPCHARGE=1 for continued forensics. */
    static int v = -1;
    if (v < 0) {
        const char *e = getenv("IJIM_DECOMPCHARGE");
        v = (e && e[0] == '1') ? 1 : 0;
    }
    return v;
}
static uint64_t pc_jpegcharge_k(void)
{
    static uint64_t k = 0;
    if (!k) {
        const char *e = getenv("IJIM_JPEGCHARGE_K");
        k = e ? strtoull(e, 0, 0) : 6300;
    } /* calibrated: pc task850 field 877 == rc 877 (rc ENTER-trace tick); K=0 -> 864 */
    return k;
}
static uint64_t pc_codeccharge_k(void)
{
    static uint64_t k = 0;
    if (!k) {
        const char *e = getenv("IJIM_CODECCHARGE_K");
        k = e ? strtoull(e, 0, 0) : 100;
    }
    return k;
}
extern void pc_hle_charge_add(uint64_t ticks);

/* ---------------- 4. Direct drive_ring_post_read wrapper ----------------- */

static int ends_with(const char *s, const char *suf)
{
    size_t sl = strlen(s), fl = strlen(suf);
    return sl >= fl && strcmp(s + sl - fl, suf) == 0;
}

/* The retail compressed-read state machine yields after every DMA/inflate
 * step.  On the host pthread scheduler that lets unrelated daemons starve the
 * drive worker, so a large texture read can wait for hundreds of virtual VIs.
 * Keep the same ROM and zlib formats, but service the compressed read directly
 * on the caller.  This is a host-side asset-boundary optimization; the matching
 * drive-ring implementation and its scheduler are unchanged. */
typedef struct {
    int32_t file_off;
    int32_t raw_size;
    uint32_t stored_size;
    uint8_t flags;
    uint8_t pad_d[3];
} pc_drive_file_t;

extern void *heap_alloc(int32_t size, uint8_t flags);
extern void heap_free(void *ptr);
extern int pc_boot_rom_read(uint32_t rom_offset, void *dst, uint32_t len);

#ifndef _WIN32
/* Resolve host libz in a separate namespace so its internal zlibVersion and
 * allocator calls cannot bind to the matched guest zlib symbols. */
typedef int (*pc_asset_uncompress_fn)(Bytef *, uLongf *, const Bytef *, uLong);
static pc_asset_uncompress_fn pc_asset_h_uncompress;
static pthread_once_t pc_asset_host_zlib_once = PTHREAD_ONCE_INIT;

static void pc_asset_host_zlib_init(void)
{
    int flags = RTLD_NOW | RTLD_LOCAL;
#ifdef RTLD_DEEPBIND
    flags |= RTLD_DEEPBIND;
#endif
    void *handle = NULL;
#ifdef LM_ID_NEWLM
    handle = dlmopen(LM_ID_NEWLM, "libz.so.1", flags);
#endif
    if (!handle) handle = dlopen("libz.so.1", flags);
    if (!handle) handle = dlopen("libz.so", flags);
    if (!handle) return;
    pc_asset_h_uncompress = (pc_asset_uncompress_fn)dlsym(handle, "uncompress");
}

/* Return 0 when a compressed read was completed, 1 when the normal ring path
 * should be used, and -1 when a direct attempt failed and the ring is the
 * fallback.  Only whole-file compressed reads are redirected; partial reads
 * retain the retail offset/skip semantics. */
static int pc_drive_compressed_read_sync(int32_t fd, int32_t size, void *buf)
{
    const pc_drive_handle_t *h;
    const pc_drive_slot_t *ds;
    const pc_drive_file_t *file;
    uLongf out_len;
    uint8_t *input;
    uint32_t stored, rom_offset;
    int rc, result = -1;

    if (fd < 0 || fd >= 16 || size <= 0 || !buf) return 1;
    h = &drive_handle_table[fd];
    if (!h->active || h->slot_idx < 0 || h->slot_idx >= 2 || !h->file) return 1;
    ds = &drive_slot_entries[h->slot_idx];
    if (!ds->active || ds->blob_base < 0xB0000000u) return 1;
    file = (const pc_drive_file_t *)(uintptr_t)h->file;
    if (file->file_off < 0 || (file->flags & 4) || file->stored_size == UINT32_MAX)
        return 1;
    stored = file->stored_size;
    if (stored == 0 || stored > 0x7FFFFFFFu) return 1;

    /* drive_slot_entries[].blob_base is the KSEG1 alias of the ROM cart
     * address.  The corresponding file offset is blob_base - 0xB0000000;
     * fetch the bytes directly instead of waiting for the PI relay. */
    rom_offset = ds->blob_base - 0xB0000000u + (uint32_t)file->file_off;
    input = (uint8_t *)heap_alloc((int32_t)stored, 8);
    if (!input) return -1;
    if (pc_boot_rom_read(rom_offset, input, stored) != 0) {
        if (trace_enabled()) fprintf(stderr, "[pc_asset] direct-read ROM fetch failed fd=%d rom_off=%x stored=%u\n", fd, rom_offset, stored);
        heap_free(input);
        return -1;
    }

    pthread_once(&pc_asset_host_zlib_once, pc_asset_host_zlib_init);
    if (!pc_asset_h_uncompress) {
        heap_free(input);
        return -1;
    }
    out_len = (uLongf)size;
    rc = pc_asset_h_uncompress((Bytef *)buf, &out_len, input, (uLong)stored);
    if (rc == Z_OK && out_len == (uLongf)size) result = 0;
    if (trace_enabled() && result != 0)
        fprintf(stderr, "[pc_asset] direct-read uncompress failed fd=%d rc=%d out=%lu expected=%d\n",
                fd, rc, (unsigned long)out_len, size);
    heap_free(input);
    return result;
}
#endif /* !_WIN32 */

extern uint8_t __real_drive_ring_post_read(void *async_reply, int32_t fd,
                                           int32_t offset, int32_t size, void *buf);
uint8_t __wrap_drive_ring_post_read(void *async_reply, int32_t fd,
                                    int32_t offset, int32_t size, void *buf)
{
    if (trace_enabled()) {
        char path[96] = "?";
        fd_resolve_path(fd, path, sizeof(path));
        fprintf(stderr, "[pc_asset] read-enter '%s' fd=%d off=%d size=%d buf=%p async=%p\n",
                path, fd, offset, size, buf, async_reply);
    }
    int direct = 1;
#ifndef _WIN32
    if (!async_reply && offset == 0 && resload_get_depth() == 0)
        direct = pc_drive_compressed_read_sync(fd, size, buf);
#endif
    uint8_t ret;
    if (direct == 0) {
        ret = 0;
        if (trace_enabled())
            fprintf(stderr, "[pc_asset] synchronous compressed read fd=%d size=%d\n",
                    fd, size);
    } else {
        if (direct < 0 && trace_enabled())
            fprintf(stderr, "[pc_asset] direct compressed read failed fd=%d size=%d; using ring\n",
                    fd, size);
        ret = __real_drive_ring_post_read(async_reply, fd, offset, size, buf);
    }
    /* BFN's debug-font volume is read directly rather than through
     * res_load_by_name.  Its header is big-endian in the ROM; convert the
     * scalar fields consumed by debug_font_init after a synchronous read. */
    if (!async_reply && buf && size > 0 && resload_get_depth() == 0) {
        char path[96] = "?";
        if (fd_resolve_path(fd, path, sizeof(path))) {
            size_t n = strlen(path);
            if ((strcmp(path, "txt_frontend") == 0 || strcmp(path, "txt_game") == 0) &&
                offset == 0 && size == 0x1C) {
                /* string_table_load's 28-byte header: two u16 counts and
                 * six big-endian language offsets. */
                int i;
                swap16_at((uint8_t *)buf, (size_t)size, 0x00);
                swap16_at((uint8_t *)buf, (size_t)size, 0x02);
                for (i = 0; i < 6; i++)
                    swap32_at((uint8_t *)buf, (size_t)size, 0x04 + i * 4);
                if (trace_enabled())
                    fprintf(stderr, "[pc_asset] string header converted '%s'\n", path);
            } else if ((strcmp(path, "txt_frontend") == 0 || strcmp(path, "txt_game") == 0) &&
                       offset > 0 && size > 0) {
                /* The language payload starts with string_count u16 offsets;
                 * the following XOR-encrypted string bytes stay raw. */
                size_t count = g_string_table_count;
                if (count > (size_t)size / 2)
                    count = (size_t)size / 2;
                swap16_span((uint8_t *)buf, (size_t)size, 0, count);
                if (trace_enabled())
                    fprintf(stderr, "[pc_asset] string offsets converted '%s' off=%d count=%zu\n",
                            path, offset, count);
            } else if (offset == 0 && strrchr(path, '/') != NULL &&
                       strcmp(strrchr(path, '/') + 1, "dat") == 0) {
                /* Use the marked named-entry point so the subsequent
                 * asset_load_file wrapper cannot convert this buffer again.
                 * Covers both level/lXX/dat and frontend/starwars/dat. */
                pc_asset_swap_by_name(path, (uint8_t *)buf, (size_t)size);
                if (trace_enabled())
                    fprintf(stderr, "[pc_asset] level dat converted '%s' sz=%d\n", path, size);
            } else if (offset == 0 && strncmp(path, "level/", 6) == 0 &&
                       strrchr(path, '/') != NULL && strcmp(strrchr(path, '/') + 1, "hmp") == 0) {
                pc_asset_swap_by_name(path, (uint8_t *)buf, (size_t)size);
                if (trace_enabled())
                    fprintf(stderr, "[pc_asset] heightmap converted '%s' sz=%d\n", path, size);
            } else if (offset == 0 && strncmp(path, "level/", 6) == 0 &&
                       strrchr(path, '/') != NULL && strcmp(strrchr(path, '/') + 1, "tex") == 0) {
                pc_asset_swap_by_name(path, (uint8_t *)buf, (size_t)size);
                if (trace_enabled())
                    fprintf(stderr, "[pc_asset] level texture atlas converted '%s' sz=%d\n",
                            path, size);
            } else if (offset == 0 && strrchr(path, '/') != NULL &&
                       strcmp(strrchr(path, '/') + 1, "spl") == 0) {
                /* Covers both level/lXX/spl and frontend/starwars/spl. */
                pc_asset_swap_by_name(path, (uint8_t *)buf, (size_t)size);
                if (trace_enabled())
                    fprintf(stderr, "[pc_asset] level spline converted '%s' sz=%d\n", path, size);
            } else if (offset > 0 && is_hob_path(path)) {
                swap_opkg_hob_chunk(path, (uint8_t *)buf, (size_t)size, offset);
            } else if (n >= 5 && strcmp(path + n - 5, "/pnts") == 0) {
                swap16_span((uint8_t *)buf, (size_t)size, 0, (size_t)size / 2);
            } else if (n >= 5 && strcmp(path + n - 5, "/gsrf") == 0) {
                swap32_span((uint8_t *)buf, (size_t)size, 0, (size_t)size / 4);
            } else if (offset == 0 && strncmp(path, "sound/s_", 8) == 0) {
                pc_asset_swap_by_name(path, (uint8_t *)buf, (size_t)size);
                if (trace_enabled())
                    fprintf(stderr, "[pc_asset] song converted '%s' sz=%d\n", path, size);
            } else if (offset == 0 && strncmp(path, "backdrop/", 9) == 0) {
                pc_asset_swap_by_name(path, (uint8_t *)buf, (size_t)size);
                if (trace_enabled())
                    fprintf(stderr, "[pc_asset] backdrop converted '%s' sz=%d\n", path, size);
            } else if (offset == 0 && strncmp(path, "ov/", 3) == 0) {
                pc_asset_swap_by_name(path, (uint8_t *)buf, (size_t)size);
                if (trace_enabled())
                    fprintf(stderr, "[pc_asset] icon file converted '%s' sz=%d\n", path, size);
            } else if (offset == 0 && pc_asset_looks_tex_pack((uint8_t *)buf, (size_t)size)) {
                /* tex_load_pack reads complete packs directly from the drive. */
                swap_tex_pack((uint8_t *)buf, (size_t)size);
                if (trace_enabled())
                    fprintf(stderr, "[pc_asset] texture pack converted '%s' sz=%d\n",
                            path, size);
            } else if (offset == 0 && (is_hmt_path(path) || is_hob_path(path))) {
                /* Model headers and their nested node/mesh records are read
                 * directly by hob_model_load, bypassing res_load_by_name. */
                pc_asset_swap_by_name(path, (uint8_t *)buf, (size_t)size);
                if (trace_enabled())
                    fprintf(stderr, "[pc_asset] model asset converted '%s' sz=%d\n",
                            path, size);
            } else if (strcmp(path, "dbg_font") == 0 ||
                       (n >= 9 && strcmp(path + n - 9, "/dbg_font") == 0)) {
                if (size >= 0xC) {
                    swap32_at((uint8_t *)buf, (size_t)size, 0x00);
                    swap16_at((uint8_t *)buf, (size_t)size, 0x08);
                    swap16_at((uint8_t *)buf, (size_t)size, 0x0A);
                }
                if (trace_enabled())
                    fprintf(stderr, "[pc_asset] dbg_font header converted '%s' sz=%d\n",
                            path, size);
            }
        }
    }
    return ret;
}

/* ---------------- 6. Direct rom_block_read_wait wrapper ------------------ */

extern void __real_rom_block_read_wait(int32_t romHandle, int32_t romOffsetBytes,
                                       int32_t byteCount, int32_t dstAddr);
void __wrap_rom_block_read_wait(int32_t romHandle, int32_t romOffsetBytes,
                                int32_t byteCount, int32_t dstAddr)
{
    __real_rom_block_read_wait(romHandle, romOffsetBytes, byteCount, dstAddr);
    if (byteCount <= 0 || dstAddr == 0) return;

    uint8_t *b = (uint8_t *)(uintptr_t)(uint32_t)dstAddr;
    size_t sz = (size_t)byteCount;
    char path[96] = "?";
    fd_resolve_path(romHandle, path, sizeof(path));

    if (ends_with(path, "/pvsd")) {
        /* Byte RLE stream -> raw */
        return;
    }
    if (ends_with(path, "/pnts")) {
        swap16_span(b, sz, 0, sz / 2);
        return;
    }
    if (ends_with(path, "/gsrf")) {
        swap32_span(b, sz, 0, sz / 4);
        return;
    }
    if (ends_with(path, "/spl")) {
        /* 4MB mode spline_fetch_segment() streams 0x6C-byte SplineSegment records
         * (27 big-endian f32s each) directly via rom_block_read_wait(). */
        swap32_span(b, sz, 0, sz / 4);
        return;
    }

    fprintf(stderr, "[pc_asset] UNHANDLED rom_block_read_wait '%s' off=0x%x sz=%d dst=0x%08x\n",
            path, romOffsetBytes, byteCount, (uint32_t)dstAddr);
}

/* ---------------- 7. Seamless 1-texel border padding for JPEG tile grids --
 * scene_bundle_build() splits 480x324 front backdrops into 12x9 independent
 * 40x36 RGBA16 tiles (and 240x162 back faces into 12x9 20x18 tiles) with
 * UV=[0 .. w-1] and no neighbor overlap. On upscaled HD displays with RT64
 * bilinear filtering, skipping the [w-1 .. w] inter-tile texel produces a
 * crisp 1px grid seam across every tile boundary (e.g. title artwork and
 * parchment menus).
 *
 * We pad each allocated tile to (cell_w + 4) x (cell_h + 2) (44x38 = 3344 B
 * <= 4096 B TMEM, 1672 texels <= 2048 LoadBlock limit), enable raw S10.5 UVs
 * (InstRec.flags |= 0x2000) with UV=[0.5 .. cell_w + 0.5] x [0.5 .. cell_h + 0.5],
 * and populate each tile's 1-pixel border from its decoded neighbors inside
 * __wrap_jpeg_decode_tile(). Zero edits to matching decomp sources. */

extern uint32_t texmat_table;
extern uint32_t inst_rec_tbl;
extern uint32_t os_running_thread;
extern void *heap_alloc(int32_t size, uint8_t flags);
extern void record_grid_emit_dispatch(void *node, uint32_t src_a, uint32_t src_b, uint8_t do_b);

#define TILEPAD_MAX_GRIDS 16
#define TILEPAD_MAX_TILES 108

typedef struct {
    int in_use;
    int cols;
    int rows;
    int cell_w;
    int cell_h;
    int pad_w;
    int pad_h;
    uint16_t inst_idx[TILEPAD_MAX_TILES];
    uint32_t tile_tex_off[TILEPAD_MAX_TILES];
    uint8_t  filled[TILEPAD_MAX_TILES];
    uint16_t *canvas; /* host-allocated (cols*cell_w) * (rows*cell_h) BE RGBA5551 */
} pc_tilepad_grid_t;

static pthread_mutex_t g_tilepad_mu = PTHREAD_MUTEX_INITIALIZER;
static pc_tilepad_grid_t g_tilepad_grids[TILEPAD_MAX_GRIDS];
static int g_tilepad_next_slot = 0;
static volatile uint32_t g_tilepad_build_owner = 0;

static void tilepad_write_tile_locked(const pc_tilepad_grid_t *g, int col, int row)
{
    int cols = g->cols;
    int rows = g->rows;
    int total_w = cols * g->cell_w;
    int total_h = rows * g->cell_h;
    uint32_t dst_addr = g->tile_tex_off[row * cols + col];
    if (!dst_addr || !g->canvas) return;
    uint16_t *dst16 = (uint16_t *)(uintptr_t)dst_addr;
    int min_x = col * g->cell_w;
    int max_x = min_x + g->cell_w - 1;
    int min_y = row * g->cell_h;
    int max_y = min_y + g->cell_h - 1;

    for (int ty = 0; ty < g->pad_h; ty++) {
        int sy0 = min_y + ty - 1;
        if (sy0 < 0) sy0 = 0;
        if (sy0 >= total_h) sy0 = total_h - 1;
        int nrow = sy0 / g->cell_h;
        int row_base = ty * g->pad_w;
        int swiz = (ty & 1) * 2;
        for (int tx = 0; tx < g->pad_w; tx++) {
            int sx = min_x + tx - 1;
            int sy = sy0;
            if (sx < 0) sx = 0;
            if (sx >= total_w) sx = total_w - 1;
            int ncol = sx / g->cell_w;
            if (!g->filled[nrow * cols + ncol]) {
                if (sx < min_x) sx = min_x;
                else if (sx > max_x) sx = max_x;
                if (sy < min_y) sy = min_y;
                else if (sy > max_y) sy = max_y;
            }
            dst16[row_base + (tx ^ swiz)] = g->canvas[sy * total_w + sx];
        }
    }
}

static int tilepad_upgrade_and_register_grid(const int16_t *tex_ids, int cols, int rows,
                                             int cell_w, int cell_h, int pad_w, int pad_h)
{
    int n = cols * rows;
    if (n <= 0 || n > TILEPAD_MAX_TILES || !texmat_table || !inst_rec_tbl) return 0;

    uint16_t tmp_inst[TILEPAD_MAX_TILES];
    uint32_t tmp_off[TILEPAD_MAX_TILES];
    const uint8_t *tmat = (const uint8_t *)(uintptr_t)texmat_table;
    uint8_t *irec = (uint8_t *)(uintptr_t)inst_rec_tbl;

    /* Count how many InstRecs still need padded buffers (shared b000..b107 may
     * already be upgraded by an earlier scene_bundle_build call). */
    int need_alloc = 0;
    for (int i = 0; i < n; i++) {
        uint16_t tid = (uint16_t)tex_ids[i];
        uint16_t inst_idx;
        memcpy(&inst_idx, tmat + (size_t)tid * 4u + 2u, 2);
        uint8_t *r = irec + (size_t)inst_idx * 0x28u;
        uint32_t rflags;
        memcpy(&rflags, r + 0x00, 4);
        if ((rflags & F5_TEX_FMT_MASK) != PC_TEX_FMT_RGBA16) return 0;
        tmp_inst[i] = inst_idx;
        if (!((rflags & F5_TEX_FLAG_RAW_UV) && r[4] == (uint8_t)pad_w && r[5] == (uint8_t)pad_h)) {
            need_alloc++;
        }
    }

    size_t tile_stride = (((size_t)pad_w * (size_t)pad_h * 2u) + 15u) & ~15u;
    uint32_t pool_cursor = 0;
    if (need_alloc > 0) {
        size_t total_bytes = (size_t)need_alloc * tile_stride + 16u;
        void *raw = heap_alloc((int32_t)total_bytes, 0u);
        if (!raw) return 0;
        memset(raw, 0, total_bytes);
        pool_cursor = ((uint32_t)(uintptr_t)raw + 15u) & ~15u;
    }

    for (int i = 0; i < n; i++) {
        uint8_t *r = irec + (size_t)tmp_inst[i] * 0x28u;
        uint32_t rflags, roff;
        memcpy(&rflags, r + 0x00, 4);
        memcpy(&roff,   r + 0x08, 4);
        if (!((rflags & F5_TEX_FLAG_RAW_UV) && r[4] == (uint8_t)pad_w && r[5] == (uint8_t)pad_h)) {
            rflags |= F5_TEX_FLAG_RAW_UV;
            roff = pool_cursor;
            pool_cursor += (uint32_t)tile_stride;
            memcpy(r + 0x00, &rflags, 4);
            r[4] = (uint8_t)pad_w;
            r[5] = (uint8_t)pad_h;
            memcpy(r + 0x08, &roff, 4);
        }
        tmp_off[i] = roff;
    }

    pthread_mutex_lock(&g_tilepad_mu);
    /* Reuse existing slot if the exact same tile-0 buffer is already tracked (e.g. shared b000..b107). */
    for (int s = 0; s < TILEPAD_MAX_GRIDS; s++) {
        if (g_tilepad_grids[s].in_use &&
            g_tilepad_grids[s].tile_tex_off[0] == tmp_off[0] &&
            g_tilepad_grids[s].cols == cols && g_tilepad_grids[s].rows == rows &&
            g_tilepad_grids[s].cell_w == cell_w && g_tilepad_grids[s].cell_h == cell_h) {
            pthread_mutex_unlock(&g_tilepad_mu);
            return 1;
        }
    }
    int slot = -1;
    for (int s = 0; s < TILEPAD_MAX_GRIDS; s++) {
        if (!g_tilepad_grids[s].in_use) {
            slot = s;
            break;
        }
    }
    if (slot < 0) {
        slot = g_tilepad_next_slot;
        g_tilepad_next_slot = (g_tilepad_next_slot + 1) % TILEPAD_MAX_GRIDS;
    }
    pc_tilepad_grid_t *g = &g_tilepad_grids[slot];
    size_t canvas_px = (size_t)(cols * cell_w) * (size_t)(rows * cell_h);
    uint16_t *new_canvas = (uint16_t *)realloc(g->canvas, canvas_px * sizeof(uint16_t));
    if (!new_canvas) {
        pthread_mutex_unlock(&g_tilepad_mu);
        return 0;
    }
    memset(new_canvas, 0, canvas_px * sizeof(uint16_t));
    g->canvas = new_canvas;
    g->in_use = 1;
    g->cols = cols;
    g->rows = rows;
    g->cell_w = cell_w;
    g->cell_h = cell_h;
    g->pad_w = pad_w;
    g->pad_h = pad_h;
    memcpy(g->inst_idx, tmp_inst, (size_t)n * sizeof(uint16_t));
    memcpy(g->tile_tex_off, tmp_off, (size_t)n * sizeof(uint32_t));
    memset(g->filled, 0, sizeof(g->filled));
    pthread_mutex_unlock(&g_tilepad_mu);
    return 1;
}

static void tilepad_patch_quad_uvs(uint8_t *quad_base, int n_quads, int cell_w, int cell_h)
{
    int16_t u0 = 16; /* 0.5 in S10.5 */
    int16_t v0 = 16;
    int16_t u1 = (int16_t)(cell_w * 32 + 16);
    int16_t v1 = (int16_t)(cell_h * 32 + 16);
    for (int i = 0; i < n_quads; i++) {
        int16_t *uv = (int16_t *)(quad_base + (size_t)i * 0x28u + 0x14u);
        for (int k = 0; k < 4; k++) {
            uv[k * 2 + 0] = (uv[k * 2 + 0] == 0) ? u0 : u1;
            uv[k * 2 + 1] = (uv[k * 2 + 1] == 0) ? v0 : v1;
        }
    }
}

extern void __real_record_emit_driver(int32_t emitRecordPtrWord);
void __wrap_record_emit_driver(int32_t emitRecordPtrWord)
{
    if (g_tilepad_build_owner != 0 && g_tilepad_build_owner == os_running_thread) {
        return; /* Deferred until after padded InstRec + quad UV patching. */
    }
    __real_record_emit_driver(emitRecordPtrWord);
}

/* ---------------- 8. JPEG decoded 16-bit tile byte-order converter -------
 * f5jpeg.c jpeg_decode_tile() writes out_fmt==4/5 as raw u8 bytes, and
 * out_fmt==2 (RGBA5551/ARGB1555) as host-LE u16 pixels. Convert out_fmt==2
 * tiles to big-endian bytes so 100% of textures in RDRAM use uniform raw
 * linear big-endian byte order for RT64 TMEM loads (and for coldtbl_tex.c
 * case-2 ARGB1555 byte readers when swizzle==0). */
extern int32_t __real_jpeg_decode_tile(void *ctx, uint8_t *dst, uint8_t swizzle);
int32_t __wrap_jpeg_decode_tile(void *ctx, uint8_t *dst, uint8_t swizzle)
{
    if (swizzle != 0 && ctx != NULL && dst != NULL && inst_rec_tbl != 0) {
        const uint8_t *c = (const uint8_t *)ctx;
        uint8_t tile_w = c[0];
        uint8_t tile_h = c[1];
        uint8_t out_fmt = c[3];
        if (out_fmt == PC_TEX_FMT_RGBA16 && tile_w > 0 && tile_h > 0) {
            uint32_t dst_addr = (uint32_t)(uintptr_t)dst;
            int found_slot = -1, found_idx = -1;
            pthread_mutex_lock(&g_tilepad_mu);
            const uint8_t *irec = (const uint8_t *)(uintptr_t)inst_rec_tbl;
            for (int s = 0; s < TILEPAD_MAX_GRIDS && found_slot < 0; s++) {
                pc_tilepad_grid_t *g = &g_tilepad_grids[s];
                if (!g->in_use || g->cell_w != (int)tile_w || g->cell_h != (int)tile_h)
                    continue;
                int n = g->cols * g->rows;
                for (int i = 0; i < n; i++) {
                    if (g->tile_tex_off[i] == dst_addr) {
                        const uint8_t *r = irec + (size_t)g->inst_idx[i] * 0x28u;
                        uint32_t rflags;
                        memcpy(&rflags, r + 0x00, 4);
                        /* Note: tier0_slot_pump() swaps r0->tex_off <-> r1->tex_off
                         * between two padded bundles on page flips, so check the
                         * InstRec's padded signature without requiring r->tex_off == dst_addr. */
                        if (rflags != INVALID_HANDLE_U32 && (rflags & F5_TEX_FLAG_RAW_UV) &&
                            r[4] == (uint8_t)g->pad_w && r[5] == (uint8_t)g->pad_h) {
                            found_slot = s;
                            found_idx = i;
                        }
                        break;
                    }
                }
            }
            pthread_mutex_unlock(&g_tilepad_mu);

            if (found_slot >= 0) {
                size_t count = (size_t)tile_w * (size_t)tile_h;
                uint16_t tmp_tile[2048];
                if (count <= 2048u) {
                    int32_t ret = __real_jpeg_decode_tile(ctx, (uint8_t *)tmp_tile, swizzle);
                    if (ret != 0) {
                        if (pc_decompcharge_on()) {
                            pc_hle_charge_add((uint64_t)count * pc_jpegcharge_k() / 1000ull);
                        }
                        swap16_span((uint8_t *)tmp_tile, count * 2u, 0, count);
                        pthread_mutex_lock(&g_tilepad_mu);
                        pc_tilepad_grid_t *g = &g_tilepad_grids[found_slot];
                        if (g->in_use && g->canvas != NULL &&
                            g->tile_tex_off[found_idx] == dst_addr) {
                            int cols = g->cols;
                            int rows = g->rows;
                            int col = found_idx % cols;
                            int row = found_idx / cols;
                            int total_w = cols * g->cell_w;
                            if (found_idx == 0) {
                                memset(g->filled, 0, sizeof(g->filled));
                            }
                            /* Unswizzle decoded tile into flat host canvas. */
                            for (int y = 0; y < g->cell_h; y++) {
                                int swiz = (y & 1) * 2;
                                int src_row = y * g->cell_w;
                                uint16_t *canv_row = g->canvas + (size_t)(row * g->cell_h + y) * (size_t)total_w + (size_t)(col * g->cell_w);
                                for (int x = 0; x < g->cell_w; x++) {
                                    canv_row[x] = tmp_tile[src_row + (x ^ swiz)];
                                }
                            }
                            g->filled[found_idx] = 1;
                            /* Rewrite this tile and any already-filled 8-neighbors with exact 1px overlap. */
                            for (int dy = -1; dy <= 1; dy++) {
                                int ny = row + dy;
                                if (ny < 0 || ny >= rows) continue;
                                for (int dx = -1; dx <= 1; dx++) {
                                    int nx = col + dx;
                                    if (nx < 0 || nx >= cols) continue;
                                    if (g->filled[ny * cols + nx]) {
                                        tilepad_write_tile_locked(g, nx, ny);
                                    }
                                }
                            }
                        }
                        pthread_mutex_unlock(&g_tilepad_mu);
                    }
                    return ret;
                }
            }
        }
    }

    int32_t ret = __real_jpeg_decode_tile(ctx, dst, swizzle);
    if (ret != 0 && ctx != NULL && pc_decompcharge_on()) {
        const uint8_t *c = (const uint8_t *)ctx;
        uint64_t px = (uint64_t)c[0] * (uint64_t)c[1];
        if (px) pc_hle_charge_add(px * pc_jpegcharge_k() / 1000ull); /* [decompcharge] */
    }
    if (ret != 0 && ctx != NULL && dst != NULL) {
        const uint8_t *c = (const uint8_t *)ctx;
        uint8_t tile_w = c[0];
        uint8_t tile_h = c[1];
        uint8_t out_fmt = c[3];
        if (out_fmt == PC_TEX_FMT_RGBA16 && tile_w > 0 && tile_h > 0) {
            size_t count = (size_t)tile_w * (size_t)tile_h;
            swap16_span(dst, count * 2u, 0, count);
        }
    }
    return ret;
}

/* [pc_port state] Save/restore asset endian-conversion host state
 * (tl_in_res_load TLS flag, in-flight g_dma_slots, and fd path cache). */
int pc_asset_endian_state_rw(int save, void *buf, unsigned int *io_len)
{
    typedef struct {
        int32_t in_res_load;
        uint32_t pad0;
        struct {
            uint32_t cart_addr;
            uint32_t len;
            uint64_t buf;
        } slots[8];
    } asset_wire_t;
    unsigned int need = (unsigned int)sizeof(asset_wire_t);
    if (!buf) {
        if (io_len) *io_len = need;
        return 0;
    }
    if (!io_len || *io_len < need) return -1;
    asset_wire_t w;
    pthread_mutex_lock(&g_dma_mu);
    if (save) {
        memset(&w, 0, sizeof(w));
        w.in_res_load = resload_get_depth();
        for (int i = 0; i < 8; i++) {
            w.slots[i].cart_addr = g_dma_slots[i].cart_addr;
            w.slots[i].len = g_dma_slots[i].len;
            w.slots[i].buf = (uint64_t)(uintptr_t)g_dma_slots[i].buf;
        }
        memcpy(buf, &w, sizeof(w));
    } else {
        memcpy(&w, buf, sizeof(w));
        memset(s_resload_depth, 0, sizeof(s_resload_depth));
        if (w.in_res_load > 0)
            resload_add_depth(w.in_res_load);
        for (int i = 0; i < 8; i++) {
            g_dma_slots[i].cart_addr = w.slots[i].cart_addr;
            g_dma_slots[i].len = w.slots[i].len;
            g_dma_slots[i].buf = (uint8_t *)(uintptr_t)w.slots[i].buf;
        }
        memset(s_fd_cache, 0, sizeof(s_fd_cache));
        memset(s_converted, 0, sizeof(s_converted));
        s_converted_next = 0;
    }
    pthread_mutex_unlock(&g_dma_mu);
    *io_len = need;
    return 0;
}
