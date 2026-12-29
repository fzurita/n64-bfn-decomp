/* Merged Pure-C TU: overlay/sector/world_sector (30 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_types.h"
#include "f5_fpu_intrinsics.h"

/* World sector & render-node bitflags */
enum {
    WORLD_SECT_FLAG_UNDERWATER      = 0x0002,
    WORLD_SECT_FLAG_SKY_VISIBLE     = 0x0200,
    WORLD_SECT_FLAG_HAS_TRANSLUCENT = 0x0800
};

enum {
    WORLD_NODE_FLAG8_BASE       = 0x00000088,
    WORLD_NODE_FLAG8_OPAQUE     = 0x00040088,
    WORLD_NODE_FLAG8_LOW_RES    = 0x30000000,
    WORLD_NODE_FLAGC_INIT       = 0x0005,
    WORLD_NODE_FLAGC_TRANSLUCENT = 0x0200,
    WORLD_RNODE_FLAG_UNLIT      = 0x0008,
    WORLD_RNODE_FLAG_TINTED     = 0x0400
};

/* Face descriptor & polygon batch header flags/masks */
enum {
    WORLD_FACE_TEX_MASK        = 0x03FF,
    WORLD_FACE_TEX_NONE        = 0x03FF,
    WORLD_FACE_FLAG_TRANSLUCENT = 0x0400,
    WORLD_FACE_FLAG_TWO_SIDED  = 0x0800,
    WORLD_FACE_VCOUNT_MASK     = 0x003F,
    WORLD_POLY_HDR_DEFAULT     = 0x0854,
    WORLD_POLY_HDR_TWOSIDED    = 0x08D4,
    WORLD_POLY_HDR_TRANSLUCENT = 0x0002,
    WORLD_POLY_PACK_BASE       = 0x3000
};

/* Portal list entry bitflags & index masks */
enum {
    WORLD_PLST_PORTAL_IDX_MASK  = 0x0000FFFF,
    WORLD_PLST_SECT_IDX_MASK    = 0x00000FFF,
    WORLD_PLST_FLAG_SKIP_COLL   = 0x10000000,
    WORLD_PLST_FLAG_CLOSED_MASK = 0x30000000,
    WORLD_PLST_FLAG_FLIP_NORMAL = 0x40000000
};
#define WORLD_PLST_FLAG_LAST        0x80000000U

/* g_io_activity_flags bits for world sector streaming */
enum {
    IO_ACT_WORLD_THREAD = 0x0001,
    IO_ACT_WORLD_STALL  = 0x0010,
    IO_ACT_WORLD_LOAD   = 0x0020
};

/* Sector vertex-index / cache / queue / eviction masks & limits */
#define WORLD_SECTOR_VCOUNT_MASK     0x1FFF
#define WORLD_SECTOR_VIDX_HI_BIT     0x8000
#define WORLD_VIDX_MASK              0x7FFF
#define WORLD_VIDX_FLAG_BIT          0x8000
#define WORLD_FACE_VIDX_HI_MASK      0xC000
#define WORLD_BITWORD_MASK           0x1F
#define WORLD_PORTAL_SLOT_MASK       0x3F
#define WORLD_PORTAL_SLOT_NONE       0x40
#define WORLD_ALIGN16_MASK           0xF
#define WORLD_VIDX_CACHE_SLOTS       0x80
#define WORLD_EVICT_SCAN_BATCH       0x80
#define WORLD_EVICT_MIN_AGE          0x12D
#define WORLD_EVICT_COLDTBL_THRESH   0x257FFU
#define WORLD_STREAM_COLDTBL_MIN     0xF000

typedef struct {
    u8 pad0[0x4];
    s32 vert_count;     /* 0x04 */
    u32 face_count;     /* 0x08 */
    s32 vert_off;       /* 0x0C */
    u16 pad10;          /* 0x10 */
    u16 sector_count;   /* 0x12 */
    u16 tmat_count;     /* 0x14 */
    u8 pad16[0x1A];     /* 0x16..0x2F */
    f32 fog_far;        /* 0x30 */
    Vec3f offset;       /* 0x34 */
} WrldHeader;
typedef struct {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} SrcVert;
typedef struct {
    u16 x;
    u16 y;
    u16 z;
} DstVert;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    s8 r;
    s8 g;
    s8 b;
} Color3;
typedef struct {
    u16 u;
    u16 v;
    u16 color_packed;
} WorldPntsVert;
typedef struct {
    u16 u;
    u16 v;
} WorldUv;
typedef struct {
    f32 minX;
    f32 maxX;
    f32 minY;
    f32 maxY;
} Rect4f;
typedef struct {
    Rect4f r;
    u8 pad[0x30];
} PaddedRect4f;
typedef struct {
    u8 c[3];
    u8 pad[0x3D];
} PaddedRgb3;
typedef struct {
    s8 c[3];
    u8 pad[0x3D];
} PaddedS8_3;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} PaddedVec3f;
typedef struct {
    Vec3s v;
    s16 pad[29];
} Vec3sBuf;
typedef struct {
    u16 flags;              /* 0x00 */
    u16 face_start;         /* 0x02 */
    u8 face_count;          /* 0x04 */
    u8 amb_r;               /* 0x05 */
    u8 amb_g;               /* 0x06 */
    u8 amb_b;               /* 0x07 */
    u8 pad08[6];            /* 0x08..0x0D */
    u16 vert_start;         /* 0x0E */
    u16 portal_start;       /* 0x10 */
    u16 vidx_off_lo;        /* 0x12 */
    u16 vidx_count_flags;   /* 0x14 */
    s16 minX;               /* 0x16 */
    s16 minY;               /* 0x18 */
    s16 minZ;               /* 0x1A */
    s16 maxX;               /* 0x1C */
    s16 maxY;               /* 0x1E */
    s16 maxZ;               /* 0x20 */
    u8 pad22[0x0E];         /* 0x22..0x2F */
    s16 centerX;            /* 0x30 */
    s16 centerY;            /* 0x32 */
    s16 centerZ;            /* 0x34 */
    u8 pad36[0x0A];         /* 0x36..0x3F */
    s32 extra_flags;        /* 0x40 */
} WorldSector;
typedef union {
    F5_PTR_CELL(void) p;
    u8 b[4];
} WorldAnyPtr;
typedef struct WorldRenderNode {
    F5_PTR_CELL(struct WorldRenderNode) next; /* 0x00 */
    s32 next_idx;                   /* 0x04 */
    u32 flags8;                     /* 0x08 */
    u32 flagsC;                     /* 0x0C */
    s32 frame_id;                   /* 0x10 */
    ColorRGBA color;                /* 0x14 */
    F5_PTR_CELL(Rect4f) rect;       /* 0x18 */
    s8 wave_amp;                    /* 0x1C */
    F5_PTR_CELL(void) batch_hdr;    /* 0x20 */
    WorldAnyPtr verts;              /* 0x24 */
    F5_PTR_CELL(void) next_batch;   /* 0x28 */
    u8 pad2C[0x18];                 /* 0x2C..0x43 */
} WorldRenderNode;
typedef struct {
    u32 mat_key;
    u32 render_flags;
    F5_PTR_CELL(void) ptr8;
    s32 countC;
} WorldBatchHdr;
typedef struct {
    u8 flags;           /* 0x00 */
    u16 normIdx;        /* 0x02 */
    u16 pad04;
    u16 vertIdx;        /* 0x06 */
} WorldPortal;
typedef struct {
    u32 flags;
    u16 vidx_hi;
    u8 cache_slot;
    u8 vidx_lo;
} WorldFaceRec;
typedef struct {
    u8 pad0[0x80];
    u16 slot_count;
    u16 entry_stride;
    s32 pvs_file;
    u16 lru_tick;
    F5_PTR_CELL(u16) sector_offsets;
    F5_PTR_CELL(u8) data_buf;
    u32 used_mask[1];
    u16 slot_age[20];
    u16 slot_sector[20];
    u8 sector_to_slot[1];
} WorldPvsCache;
typedef struct {
    u8 loaded_bits[0x120];          /* 0x000 */
    u8 wanted_bits[0x120];          /* 0x120 */
    u16 pvs_byte_len;               /* 0x240 */
    u16 timers[0x900];              /* 0x242 */
    u16 frame_tick;                 /* 0x1442 */
    s16 scan_cursor;                /* 0x1444 */
    F5_PTR_CELL(void) sync_gate;    /* 0x1448 */
    F5_PTR_CELL(void) sync_mutex;   /* 0x144C */
    F5_PTR_CELL(void) mutex_mq;     /* 0x1450 */
    s32 fileA;                      /* 0x1454 */
    s32 fileB;                      /* 0x1458 */
    u8 ready_flag;                  /* 0x145C */
} WorldStream;
typedef struct {
    F5_PTR_CELL(WrldHeader) wrld;               /* 0x0000 */
    F5_PTR_CELL(Vec3s) verts;                   /* 0x0004 */
    F5_PTR_CELL(Vec3s) norms;                   /* 0x0008 */
    F5_PTR_CELL(WorldFaceRec) esrf;             /* 0x000C */
    F5_PTR_CELL(WorldSector) sect;              /* 0x0010 */
    F5_PTR_CELL(u16) port;                      /* 0x0014 */
    F5_PTR_CELL(u32) plst;                      /* 0x0018 */
    F5_PTR_CELL(void) vert_remap;               /* 0x001C */
    F5_PTR_CELL(void) tmat_table;               /* 0x0020 */
    u8 pad24[4];                                /* 0x0024 */
    u8 vis_out_hdr[0x0C];                       /* 0x0028 */
    F5_PTR_CELL(void) render_list_head;         /* 0x0034 */
    F5_PTR_CELL(WorldRenderNode) head;          /* 0x0038 */
    f32 world_mtx[12];                          /* 0x003C */
    F5_PTR_CELL(WorldRenderNode) draw_node_pools[2]; /* 0x006C */
    F5_PTR_CELL(void) vis_entries;              /* 0x0074 */
    s32 vis_count;                              /* 0x0078 */
    u16 node_idx[0x900];                        /* 0x007C */
    u32 node_bitmap[8];                         /* 0x127C */
    F5_PTR_CELL(WorldPvsCache) pvs_cache;       /* 0x129C */
    F5_PTR_CELL(WorldStream) stream;            /* 0x12A0 */
    u8 ambient_r;                               /* 0x12A4 */
    u8 ambient_g;                               /* 0x12A5 */
    u8 ambient_b;                               /* 0x12A6 */
    u8 pad12A7;                                 /* 0x12A7 */
    u8 ambient_scale;                           /* 0x12A8 */
    u8 scaled_r;                                /* 0x12A9 */
    u8 scaled_g;                                /* 0x12AA */
    u8 scaled_b;                                /* 0x12AB */
    u16 cur_sector;                             /* 0x12AC */
    u16 free_draw_nodes;                        /* 0x12AE */
    u32 vis_bits[0x48];                         /* 0x12B0 */
    F5_PTR_CELL(void) trst;                     /* 0x13D0 */
    f32 fog_scale;                              /* 0x13D4 */
} WorldState;
typedef struct {
    u8 pad00[4];
    s32 visible_lights;     /* 0x04 */
    u8 pad08[8];
    s16 view_width;         /* 0x10 */
    s16 view_height;        /* 0x12 */
    u8 pad14[4];            /* 0x14 */
    f32 fov;                /* 0x18 */
} WorldCamInfo;
typedef struct {
    f32 posX;       /* 0x00 */
    f32 posY;       /* 0x04 */
    f32 posZ;       /* 0x08 */
    f32 fwdX;       /* 0x0C */
    f32 fwdY;       /* 0x10 */
    f32 fwdZ;       /* 0x14 */
    f32 upX;        /* 0x18 */
    f32 upY;        /* 0x1C */
    f32 upZ;        /* 0x20 */
} WorldCamPose;
typedef struct {
    F5_PTR_CELL(WorldCamInfo) info; /* 0x00 */
    F5_PTR_CELL(WorldCamPose) pose; /* 0x04 */
    u8 pad08[0x258];
    f32 delta_time;                 /* 0x260 */
} WorldCamArg;
typedef struct {
    u8 pad00[0x3E];
    u16 crop_top;
    u16 crop_bottom;
} WorldDisplayCfg;
typedef struct {
    u8 pad00[0x1934];
    s32 frameId;
} WorldFrameState;
typedef struct {
    u8 pad_0[4];
    s16 scale_x;
    s16 scale_y;
    F5_PTR_CELL(void) parent;
    u8 pad_1[4];
    s32 tex_handle;
    u8 pad_2[8];
    f32 depth;
    u8 pad_3[8];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad_2C[0x10];
} WorldBgLayerItem;
typedef struct {
    s16 hob_handle;
    u8 pad_0[1];
    u8 count;
    F5_PTR_CELL(WorldBgLayerItem) items;
} WorldBgLayerHdr;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(WorldState) world;
} WorldThreadWaitRes;
typedef struct {
    u8 pad0[0xC];
    u16 cmd;
} WorldThreadGate;
typedef struct {
    s16 count;
    u16 capacity_entries;
    F5_PTR_CELL(u32) entries;
    s32 capacity;
    s32 total;
    u32 shift;
    u32 mask;
} FreeList;
typedef struct {
    s16 count;
    u16 capacity;
    F5_PTR_CELL(u8) entries;
} LruList;
typedef struct {
    u32 bitmask[4];
    u16 slot_to_id[128];
    u8 id_to_slot[0x900];
    F5_PTR_CELL(FreeList) freelist;
    u16 slot_off[128];
    u16 slot_sz[128];
    F5_PTR_CELL(u8) base_ptr;
    F5_PTR_CELL(LruList) lru;
} WorldVidxCache;
typedef struct {
    Vec3f pos;
    f32 fwd_x;
    f32 fwd_y;
    f32 fwd_z;
    f32 up_x;
    f32 up_y;
    f32 up_z;
    u8 pad24[0x3C];
    F5_PTR_CELL(u16) face_first_vert;
} WorldCollState;
typedef struct {
    u8 pad0[0x58];
    Vec3f center;
} WorldCullHobModel;
typedef struct {
    F5_PTR_CELL(WorldCullHobModel) model;
    u8 pad04[0xA];
    u16 sector;
    u8 pad10[0x14];
    f32 rot[3][3];
    Vec3f pos;
} WorldCullObj;
typedef struct {
    u8 pad0[0x450];
    u8 r;
    u8 g;
    u8 b;
} WorldSkyRgb;

extern u32 g_opkg_scratch_buf;
extern u8 g_current_level_id;
extern u16 g_world_max_draw_nodes;
extern u16 g_world_max_vis_sectors;
extern u16 g_world_tmat_handles[];
extern s32 g_data_drive;
extern u8 g_is_low_res_mode;
extern WorldDisplayCfg g_display_cfg;
extern f32 g_frame_dt;
extern u16 g_screen_dim[2];
extern u16 g_world_sector_to_vis_idx[];
extern f32 g_world_proj_cot_y;
extern f32 g_world_proj_aspect_scale;
extern Rect4f g_world_portal_queue_rects[];
extern u64 g_world_portal_slot_mask;
extern u16 g_world_unstreamed_vis_count;
extern f32 g_world_cam_mtx[12];
extern u32 g_world_portal_queue_keys[];
extern f32 g_world_portal_queue_dist_sq[];
extern u64 g_world_portal_mask_a[];
extern u64 g_world_portal_mask_b[];
extern u64 g_world_portal_out_masks[];
extern u32 g_world_vis_sector_bits[];
extern u8 g_world_sector_queue_slot[];
extern const char k_str_wbg[];
extern u16 g_tpool_free_pages;
extern u16 g_io_activity_flags;
extern u8 g_world_stream_exit_msg[];
extern s32 g_boot_arg_ptr;
extern s32 g_world_sync_stream_count;
extern Rect4f k_world_fullscreen_rect;
extern u8 g_is_indoor_sector_level;
extern WorldSkyRgb g_env_lighting_state;
extern const char k_str_level_md2_pvsd[];
extern const char k_str_level_md2_pvsl[];
extern const char k_str_level_md2_pnts[];
extern const char k_str_level_md2_gsrf[];
extern u8 g_world_frame_counter;
extern u8 g_world_prev_frame_counter;

extern s32 sprintf(char *, const char *, ...);
extern u16 tpool_register_texture(void *);
extern void *tpool_tex_data_ptr(void *);
extern u32 drive_entry_stored_size(s32, const char *);
extern void matrix_identity_init(void *);
extern void dyn_light_mgr_reset(void);
extern void tpool_io_lock(void);
extern void node_pending_pair_clear(void *);
extern void record_emit_driver(void *);
extern void tpool_io_unlock(void);
extern s32 tpool_is_translucent(u16);
extern F5_RET_ABI(u16, u32) tpool_get_texmat_id(u16);
extern f32 __cosf(f32);
extern f32 sinf(f32);
extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern s32 sector_portal_in_frustum(Vec3s *, f32 *, WorldPortal *, Rect4f *);
extern s32 sector_queue_slot_remove(s32);
extern s32 sector_queue_slot_alloc(void);
extern void sector_portal_chain_build(WorldState *, u16, s32, u32);
extern void sector_queue_link_propagate(u32, s32, s32);
extern s32 sector_queue_best_slot_pick(s32);
extern s32 dyn_light_test_sector_lit(WorldSector *);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern s32 tex_load_single(void *, s32, s32);
extern void pvs_cache_rle_decode(void *, u8 *, u8 *);
extern void c_memcpy(void *, void *, u16);
extern u32 coldtbl_record_bytes_total(void);
extern void desc_chunk_list_append(WorldRenderNode *);
extern WorldThreadWaitRes *drive_sync_wait_result(void *);
extern WorldThreadGate *queue_sync_acquire_gate(void *);
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
extern void drive_completion_release(void *, F5_RET_ABI(u32, s32), void *, s32);
extern void basis_orthonormalize(WorldCollState *);
extern void mtx34_transform_point(void *, Vec3f *, Vec3f *);
extern s32 drive_ring_post_open(s32, s32, char *, s32);
extern s32 engine_mutex_create(void);
extern void pose_to_mtx34_scaled(void *, s32, f32);
extern s32 dyn_light_collect_visible(s32, void *);
extern void dyn_light_update_all(f32);
void world_sector_build_face(WorldState *world, u32 **out_batch_ptr, u32 face_desc, u32 *out_face_count, u8 *out_has_translucent, s8 *out_unused_flag);
void *world_pvs_cache_fetch(void *world, WorldPvsCache *cache, u16 sector_idx);
void world_sector_evict_stale(WorldState *state, u16 sector_idx);
void world_vidx_cache_init(u32 cache_bytes);
void *world_pvs_cache_init(WorldState *world, u8 level_id, u16 slot_count);
void world_pvs_cache_shutdown(WorldPvsCache *cache);
void world_sector_stream_init(WorldState *world, u8 level_id, s32 unused_param);
void world_sector_preload_pvs(WorldStream *stream, u16 sector_idx);
void world_sector_stream_shutdown(WorldState *world);
void world_freelist_reset(FreeList *list, s32 total_blocks);
void world_sector_set_face_cache_slot(WorldSector *sector, u8 cache_slot);
s32 world_find_sector(Vec3f *point, u16 hint_sector);

extern F5_PTR_CELL(void) g_world_opaque_batch_buf;
extern F5Ptr32 g_world_trans_batch_buf;
extern F5Ptr32 g_world_face_read_buf;
extern F5_PTR_CELL(void) g_world_sector;
extern F5_PTR_CELL(void) g_world_vis_rects;
extern F5_PTR_CELL(u16) g_world_vis_sector_ids;
extern void *heap_alloc(u32, u16);
extern void heap_free(void *);
extern u32 asset_load_file(s32, u16);
extern u32 g_world_face_vert_cursor;
extern F5_PTR_CELL(void) g_world_pnts_vert_buf;
extern F5_PTR_CELL(void) g_world_pnts_idx_buf;
extern u8 drive_ring_post_read(void *, s32, s32, s32, void *);
extern void mtx_inverse_3x3(void *, void *);
extern F5_PTR_CELL(void) g_world_cam_pos_ptr;
extern u8 g_world_cam_inv_mtx[];
extern F5Ptr32 g_light_mgr;
extern void drive_ring_post_close(s32);
extern F5Ptr32 g_world_vidx_cache;
extern F5_PTR_CELL(void) g_world_coll_state;

void world_sector_load(s32 level_id) {
    extern void mem_zero_dcache(void *, s32);
    extern void mem_fill_byte_fast(void *, s32, s32);

    char path[64];
    WorldState *lvl;
    f32 ratio;
    u16 *tmat;
    u16 *tmatCur;
    u16 *tmatOut;
    u32 vertCount;
    SrcVert *srcVerts;
    s32 i;

    F5_PTR_SET(g_world_opaque_batch_buf, void, (void *)(g_opkg_scratch_buf));
    g_world_trans_batch_buf = g_opkg_scratch_buf + 0x4000;
    g_world_face_read_buf = g_opkg_scratch_buf + 0x6000;

    lvl = heap_alloc(0x13D8, 0);
    mem_zero_dcache(lvl, 0x13D8);

    if (g_current_level_id == LEVEL_ESCAPE_FROM_THEED) {
        g_world_max_draw_nodes = 0xC0;
        g_world_max_vis_sectors = 0xC0;
    } else if (g_current_level_id == LEVEL_BATTLE_FOR_NABOO_THEED) {
        g_world_max_draw_nodes = 0xC0;
        g_world_max_vis_sectors = 0x96;
    } else {
        g_world_max_draw_nodes = 0x100;
        g_world_max_vis_sectors = 0x12C;
    }
#ifdef PC_PORT
    /* PC_PORT: Widescreen frustums expose more simultaneous sectors than N64 4:3
     * (Theed caps vis sectors at 150/192 and draw nodes at 192 with no bounds check
     * on g_world_vis_rects / g_world_vis_sector_ids). Raise vis capacity to 512 and
     * draw nodes to 256 (the full capacity of the 256-bit bitmap[8]) on PC. */
    if (g_world_max_vis_sectors < 0x200) {
        g_world_max_vis_sectors = 0x200;
    }
    if (g_world_max_draw_nodes < 0x100) {
        g_world_max_draw_nodes = 0x100;
    }
#endif

    F5_PTR_SET(g_world_sector, void, (void *)(lvl));
    lvl->free_draw_nodes = g_world_max_draw_nodes;

    sprintf(path, "level/m%02d/wrld", level_id);
    F5_PTR_SET(lvl->wrld, WrldHeader, asset_load_file(path, 0));
    {
        f32 clamped;
        ratio = 120.0f / F5_PTR_GET(lvl->wrld, WrldHeader)->fog_far;
        clamped = (ratio < 1.0f) ? 1.0f : ((ratio > 8.0f) ? 8.0f : ratio);
        lvl->fog_scale = clamped;
    }

    F5_PTR_SET(lvl->tmat_table, void, heap_alloc(F5_PTR_GET(lvl->wrld, WrldHeader)->tmat_count * 0xC, 0));

    sprintf(path, "level/m%02d/tmat", level_id);
    tmat = asset_load_file(path, 0);
    tmatCur = tmat;
    for (i = 0; *tmatCur != 0; i++) {
        g_world_tmat_handles[i] = tpool_register_texture(tmatCur);
        tmatCur = tpool_tex_data_ptr(tmatCur);
    }
    heap_free(tmat);

    sprintf(path, "level/m%02d/vert", level_id);
    vertCount = drive_entry_stored_size(g_data_drive, path) >> 3;
    F5_PTR_SET(lvl->verts, DstVert, heap_alloc(vertCount * 6, 0));
    srcVerts = asset_load_file(path, 0);
    if (vertCount != 0) {
        SrcVert *sv = srcVerts;
        DstVert *dv = F5_PTR_GET(lvl->verts, DstVert);
        i = vertCount;
        do {
            dv->x = sv->x;
            dv->y = sv->y;
            dv->z = sv->z;
            sv++;
            dv++;
        } while (--i != 0);
    }
    heap_free(srcVerts);

    sprintf(path, "level/m%02d/norm", level_id);
    F5_PTR_SET(lvl->norms, void, asset_load_file(path, 0));

    sprintf(path, "level/m%02d/esrf", level_id);
    F5_PTR_SET(lvl->esrf, void, asset_load_file(path, 0));

    sprintf(path, "level/m%02d/sect", level_id);
    F5_PTR_SET(lvl->sect, void, asset_load_file(path, 0));

    sprintf(path, "level/m%02d/port", level_id);
    F5_PTR_SET(lvl->port, void, asset_load_file(path, 0));

    sprintf(path, "level/m%02d/trst", level_id);
    F5_PTR_SET(lvl->trst, void, asset_load_file(path, 0));

    sprintf(path, "level/m%02d/plst", level_id);
    F5_PTR_SET(lvl->plst, void, asset_load_file(path, 0));

    mem_zero_dcache(&lvl->head, 0x34);
    matrix_identity_init(lvl->world_mtx);

    for (i = 0; i < 1; i++) {
        F5_PTR_SET(lvl->draw_node_pools[i], void, heap_alloc(g_world_max_draw_nodes * 0x44, 0));
        mem_zero_dcache(F5_PTR_GET(lvl->draw_node_pools[i], void), g_world_max_draw_nodes * 0x44);
    }

    F5_PTR_SET(g_world_vis_rects, void, (void *)(heap_alloc(g_world_max_vis_sectors * 0x10, 0)));
    mem_zero_dcache(((void *)F5_PTR_GET(g_world_vis_rects, void)), g_world_max_vis_sectors * 0x10);

#ifdef PC_PORT
    /* PC_PORT: Allocate +1 slot for the trailing INVALID_IDX_U16 sentinel at [visCount]. */
    F5_PTR_SET(g_world_vis_sector_ids, u16, (u16 *)heap_alloc((g_world_max_vis_sectors + 1) * 2, 0));
    mem_fill_byte_fast(F5_PTR_GET(g_world_vis_sector_ids, u16), 0xFF, (g_world_max_vis_sectors + 1) * 2);
#else
    F5_PTR_SET(g_world_vis_sector_ids, u16, (u16 *)heap_alloc(g_world_max_vis_sectors * 2, 0));
    mem_fill_byte_fast(F5_PTR_GET(g_world_vis_sector_ids, u16), 0xFF, g_world_max_vis_sectors * 2);
#endif

    mem_fill_byte_fast(lvl->node_idx, 0xFF, 0x1200);

    F5_PTR_SET(lvl->vert_remap, void, heap_alloc(F5_PTR_GET(lvl->wrld, WrldHeader)->vert_count * 2, 0));
    mem_zero_dcache(F5_PTR_GET(lvl->vert_remap, void), F5_PTR_GET(lvl->wrld, WrldHeader)->vert_count * 2);

    F5_PTR_SET(lvl->vis_entries, void, heap_alloc(g_world_max_vis_sectors * 8, 0));
    F5_PTR_SET(lvl->pvs_cache, void, world_pvs_cache_init((WorldState *)lvl, (u8)level_id, 0x14));

    lvl->ambient_r = 0xFF;
    lvl->ambient_g = 0xFF;
    lvl->ambient_b = 0xFF;
    lvl->ambient_scale = 0xFF;
    F5_PTR_SET(lvl->render_list_head, void, &lvl->head);
    lvl->vis_count = 0;

    if (g_current_level_id == LEVEL_ATTRACT_THEED) {
        lvl->ambient_r = 0x7F;
        lvl->ambient_g = 0x7F;
        lvl->ambient_b = 0x7F;
    }

    F5_PTR_SET(g_world_sector, void, (void *)(lvl));
    world_sector_stream_init(lvl, (u8)level_id, 3);
    world_vidx_cache_init(0x4000);
    dyn_light_mgr_reset();
}

void world_sector_stream_load(WorldState *world, u16 sector_idx) {
    extern void mem_zero_dcache(void *, s32);

    s32 counts[16];
    s32 ids[16];
    void *ptrs[16];
    WorldBatchHdr batches[4];
    void *nodePtrs[16];
    u8 flagA;
    s8 flagB;
    WorldSector *sec = &F5_PTR_GET(world->sect, WorldSector)[sector_idx];
    u32 u14a = sec->vidx_count_flags;
    s32 vCount = u14a & WORLD_SECTOR_VCOUNT_MASK;
    u32 i;
    s32 vIdxBytes;
    s32 vBytes;
    s32 vIdx;
    void *pnts_buf;
    u32 slab;
    u32 slab2;
    u32 slot;
    WrldHeader *hdr;
    u32 p0;

    if (vCount == 0 || (u32)sec->face_count == 0) {
        world->node_idx[sector_idx] = INVALID_IDX_U16;
        return;
    }

    mem_zero_dcache(batches, 0x20);
    slab = 0;

    for (i = 0; i < 2; i++) {
        u32 bit;
        u32 word;
        for (bit = 0; bit < g_world_max_draw_nodes; bit++) {
            if ((bit & WORLD_BITWORD_MASK) == 0) {
                word = world->node_bitmap[bit >> 5];
                if (word == INVALID_HANDLE_U32) {
                    bit += 31;
                    continue;
                }
            }
            if (!(word & (1 << (bit & WORLD_BITWORD_MASK)))) {
                break;
            }
        }
        ids[i] = (u16)bit;
        world->node_bitmap[bit >> 5] |= (1 << (bit & WORLD_BITWORD_MASK));
        world->free_draw_nodes--;
    }

    vIdxBytes = vCount * 2;
    vBytes = vCount * 6;
    g_world_face_vert_cursor = 0;
    pnts_buf = heap_alloc(vIdxBytes + vBytes + 0x10, 0);
    F5_PTR_SET(g_world_pnts_vert_buf, void, (void *)(pnts_buf));
    F5_PTR_SET(g_world_pnts_idx_buf, void, (void *)((void *)(((u32)pnts_buf + vBytes + WORLD_ALIGN16_MASK) & ~WORLD_ALIGN16_MASK)));

    {
        u32 u12 = sec->vidx_off_lo;
        u32 u14 = sec->vidx_count_flags;
        vIdx = u12 | ((u14 & WORLD_SECTOR_VIDX_HI_BIT) << 1);
    }
    drive_ring_post_read(0, F5_PTR_GET(world->stream, WorldStream)->fileA, vIdx * 2, vIdxBytes, ((void *)F5_PTR_GET(g_world_pnts_idx_buf, void)));
    drive_ring_post_read(0, F5_PTR_GET(world->stream, WorldStream)->fileA, ((hdr = F5_PTR_GET(world->wrld, WrldHeader), p0 = (u32)hdr ^ ((u32)hdr << 2), hdr)->vert_off + vIdx * 3) * 2, vBytes, ((void *)F5_PTR_GET(g_world_pnts_vert_buf, void)));
    drive_ring_post_read(0, F5_PTR_GET(world->stream, WorldStream)->fileB, sec->face_start * 4, sec->face_count * 4, F5_PTR(u32, g_world_face_read_buf));

    slab2 = slab;
    for (i = 0; i < 2; i++) {
        nodePtrs[i] = &((WorldRenderNode *)F5_PTR_GET(world->draw_node_pools[slab2], void))[ids[i]];
        F5_PTR_SET(((WorldRenderNode *)nodePtrs[i])->verts.p, void, &F5_PTR_GET(world->verts, DstVert)[sec->vert_start]);
        F5_PTR_SET(((WorldRenderNode *)nodePtrs[i])->next_batch, void, 0);
        F5_PTR_SET(((WorldRenderNode *)nodePtrs[i])->batch_hdr, void, &batches[i]);
        ((WorldRenderNode *)nodePtrs[i])->flags8 = (i == 0) ? WORLD_NODE_FLAG8_OPAQUE : WORLD_NODE_FLAG8_BASE;
        if (g_is_low_res_mode != 0) {
            ((WorldRenderNode *)nodePtrs[i])->flags8 |= WORLD_NODE_FLAG8_LOW_RES;
        }
        ((WorldRenderNode *)nodePtrs[i])->flagsC = WORLD_NODE_FLAGC_INIT;
    }

    if ((p0 << 1) & 1U) {
        slot = (u16)p0;
        *(u16 *)p0 = slot;
    }

    counts[1] = 0;
    counts[0] = 0;
    flagB = 0;
    flagA = 0;
    ptrs[0] = ((void *)F5_PTR_GET(g_world_opaque_batch_buf, void));
    ptrs[1] = F5_PTR(void, g_world_trans_batch_buf);

    for (i = 0; i < sec->face_count; i++) {
        slot = (F5_PTR(u32, g_world_face_read_buf)[i] >> 10) & 1;
        world_sector_build_face(world, (u32 **)&ptrs[slot], F5_PTR(u32, g_world_face_read_buf)[i], (u32 *)&counts[slot], &flagA, &flagB);
    }

    for (i = 0; i < 2; i++) {
        if (counts[i] != 0) {
            F5_PTR_SET(batches[i].ptr8, void, (void *)(u32)((i != 0) ? F5_PTR(void, g_world_trans_batch_buf) : ((void *)F5_PTR_GET(g_world_opaque_batch_buf, void))));
            batches[i].countC = counts[i];
            if ((u32)flagA != 0) {
                sec->flags |= WORLD_SECT_FLAG_HAS_TRANSLUCENT;
                ((WorldRenderNode *)nodePtrs[i])->flagsC |= WORLD_NODE_FLAGC_TRANSLUCENT;
            }
            tpool_io_lock();
            node_pending_pair_clear(nodePtrs[i]);
            record_emit_driver(nodePtrs[i]);
            tpool_io_unlock();
        } else {
            u16 id = (u16)ids[i];
            if (world->node_bitmap[id >> 5] & (1 << (id & WORLD_BITWORD_MASK))) {
                world->node_bitmap[id >> 5] ^= (1 << (id & WORLD_BITWORD_MASK));
                world->free_draw_nodes++;
            }
        }
    }

    {
        s32 has1 = (counts[1] != 0);
        WorldRenderNode *n;
        if (counts[0] == 0 && !has1) {
            world->node_idx[sector_idx] = INVALID_IDX_U16;
        } else if (counts[0] != 0 && !has1) {
            n = &((WorldRenderNode *)F5_PTR_GET(world->draw_node_pools[slab], void))[ids[0]];
            world->node_idx[sector_idx] = (u16)ids[0];
            n->next_idx = INVALID_IDX_U16;
        } else if (counts[0] == 0) {
            n = &((WorldRenderNode *)F5_PTR_GET(world->draw_node_pools[slab], void))[ids[1]];
            world->node_idx[sector_idx] = (u16)ids[1];
            n->next_idx = INVALID_IDX_U16;
        } else {
            n = &((WorldRenderNode *)F5_PTR_GET(world->draw_node_pools[slab], void))[ids[0]];
            world->node_idx[sector_idx] = (u16)ids[0];
            n->next_idx = ids[1];
        }
    }

    heap_free(((void *)F5_PTR_GET(g_world_pnts_vert_buf, void)));
}

void world_sector_build_face(WorldState *world, u32 **out_batch_ptr, u32 face_desc, u32 *out_face_count, u8 *out_has_translucent, s8 *out_unused_flag) {
    extern void mem_zero_dcache(void *, s32);

    u32 buf[3];
    u32 tex;
    u32 count;
    u32 *hdr;
    u32 w0, w1, w2;
    u32 i;
    u16 *p_idx;
    WorldUv *p_uv;
    ColorRGBA *p_col;

    mem_zero_dcache(buf, 0xC);
    tex = face_desc & WORLD_FACE_TEX_MASK;
    count = (face_desc >> 12) & WORLD_FACE_VCOUNT_MASK;
    if (tex == WORLD_FACE_TEX_NONE) {
        tex = 0;
    } else {
        if (tpool_is_translucent(g_world_tmat_handles[tex]) != 0) {
            *out_has_translucent = 1;
        }
        tex = tpool_get_texmat_id(g_world_tmat_handles[tex]);
    }
    hdr = *out_batch_ptr;
    hdr[0] = WORLD_POLY_HDR_DEFAULT;
    w0 = count + 3;
    w1 = w0 + ((count + 1) >> 1);
    w2 = w1 + count;
    hdr[1] = (w0 << 18) | w1 | (w2 << 24) | WORLD_POLY_PACK_BASE;
    hdr[2] = F5_PACK_MAT_NVERTS(tex, count - 2);
    if (face_desc & WORLD_FACE_FLAG_TWO_SIDED) {
        hdr[0] = WORLD_POLY_HDR_TWOSIDED;
    }
    if (face_desc & WORLD_FACE_FLAG_TRANSLUCENT) {
        hdr[0] |= WORLD_POLY_HDR_TRANSLUCENT;
    }
    p_idx = (u16 *)(hdr + w0);
    p_uv = (WorldUv *)(hdr + w1);
    p_col = (ColorRGBA *)(hdr + 3);
    for (i = 0; i < count; i++) {
        u32 vi = g_world_face_vert_cursor;
        u16 col;

        p_idx[i] = ((u16 *)F5_PTR_GET(g_world_pnts_idx_buf, void))[vi] & WORLD_VIDX_MASK;
        p_uv[i].u = ((WorldPntsVert *)F5_PTR_GET(g_world_pnts_vert_buf, void))[vi].u;
        p_uv[i].v = ((WorldPntsVert *)F5_PTR_GET(g_world_pnts_vert_buf, void))[vi].v;
        col = ((WorldPntsVert *)F5_PTR_GET(g_world_pnts_vert_buf, void))[vi].color_packed;
        p_col[i].a = 0xFF;
        p_col[i].r = (col >> 8) | 7;
        p_col[i].g = (col >> 3) | 3;
        p_col[i].b = (col << 3) | 3;
        g_world_face_vert_cursor++;
    }
    *out_batch_ptr += w2;
    (*out_face_count)++;
}

void *world_sector_traverse_portals(WorldCamArg *cam_arg) {
    extern void mem_zero_dcache(void *, s32);

    PaddedVec3f diff;
    PaddedRect4f skyRect;
    PaddedRgb3 tint;
    PaddedS8_3 amb;
    PaddedRect4f portalRect;
    PaddedVec3f norm;
    PaddedVec3f vert;
    WorldCamPose *pose;
    WorldCamInfo *cam;
    s32 isUnderwater;
    s32 pvsIdx;
    s32 waveAmp;
    s32 plIdx;
    s32 startSect;
    s32 visCount;
    s32 queueCount;
    s32 curSlot;
    f32 curMinX;
    f32 curMaxX;
    f32 curMaxY;
    f32 curMinY;
    Rect4f *pSky;
    F5_PTR_CELL(WorldRenderNode) *headPtr;
    WorldStream *sub;
    WorldSector *sect;
    s32 curSect;

    u64 portalMask;
    s32 r, g, b;

    pose = F5_PTR_GET(cam_arg->pose, WorldCamPose);
    g_world_cam_mtx[0] = (pose->upZ * -pose->fwdY) - (-pose->upY * pose->fwdZ);
    g_world_cam_mtx[3] = (-pose->upY * pose->fwdX) - (pose->upX * -pose->fwdY);
    g_world_cam_mtx[6] = (pose->upX * pose->fwdZ) - (pose->upZ * pose->fwdX);
    g_world_cam_mtx[1] = pose->upX;
    g_world_cam_mtx[4] = pose->upZ;
    g_world_cam_mtx[7] = -pose->upY;
    g_world_cam_mtx[2] = pose->fwdX;
    g_world_cam_mtx[5] = pose->fwdZ;
    g_world_cam_mtx[8] = -pose->fwdY;
    g_world_unstreamed_vis_count = 0;
    sub = F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->stream, WorldStream);
    g_world_cam_mtx[9] = (pose->posX / 10.0f) + F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.x;
    g_world_cam_mtx[10] = (pose->posZ / 10.0f) + F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.y;
    g_world_cam_mtx[11] = (-pose->posY / 10.0f) + F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.z;
    mtx_inverse_3x3(((f32 *)g_world_cam_inv_mtx), g_world_cam_mtx);

    cam = F5_PTR_GET(cam_arg->info, WorldCamInfo);
    F5_PTR_SET(g_world_cam_pos_ptr, void, (void *)((Vec3f *)&g_world_cam_mtx[9]));
    cast_walk_rec_init_triple(((WorldState *)F5_PTR_GET(g_world_sector, void))->world_mtx, -F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.x, -F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.y, -F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.z);
    matrix_scale_mul(((WorldState *)F5_PTR_GET(g_world_sector, void))->world_mtx, 10.0f, 10.0f, 10.0f);
    sincos_rotate_buffer_scaled(((WorldState *)F5_PTR_GET(g_world_sector, void))->world_mtx, 90.0f);

    startSect = world_find_sector(((Vec3f *)F5_PTR_GET(g_world_cam_pos_ptr, void)), ((WorldState *)F5_PTR_GET(g_world_sector, void))->cur_sector);
    if (startSect != INVALID_IDX_U16) {
        pvsIdx = world_pvs_cache_fetch(((WorldState *)F5_PTR_GET(g_world_sector, void)), F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->pvs_cache, WorldPvsCache), (u16)startSect);
    }

    curSect = startSect;
    curSlot = WORLD_PORTAL_SLOT_NONE;
    visCount = 0;
    F5_PTR_SET(((WorldState *)F5_PTR_GET(g_world_sector, void))->head, WorldRenderNode, NULL);
    headPtr = &((WorldState *)F5_PTR_GET(g_world_sector, void))->head;
    mem_zero_dcache(F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->vert_remap, void), F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->vert_count * 2);
    queueCount = 0;
    mem_zero_dcache(g_world_vis_sector_bits, ((F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->sector_count >> 5) + 1) * 4);
    curMinY = -1.0f;
    curMaxY = 1.0f;
    mem_zero_dcache(g_world_sector_queue_slot, F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->sector_count);

    g_world_proj_cot_y = cam->fov * 0.008726646f;
    curMinX = -1.0f;
    curMaxX = curMaxY;
    *F5_PTR_GET(g_world_vis_sector_ids, u16) = INVALID_IDX_U16;
    g_world_proj_cot_y = __cosf(g_world_proj_cot_y) / sinf(g_world_proj_cot_y);
    {
        s32 num = cam->view_height * g_screen_dim[0];
        s32 h = g_screen_dim[1] + g_display_cfg.crop_top + g_display_cfg.crop_bottom;
        pSky = &skyRect.r;
        g_world_proj_aspect_scale = (f32)num / (((f32)cam->view_width * 1.3333334f) * (f32)h);
        g_world_portal_slot_mask = 0ULL;
        pSky->minY = 2.0f;
        skyRect.r.minX = 2.0f;
        pSky->maxY = -2.0f;
        pSky->maxX = -2.0f;
    }
    if (curSect == INVALID_IDX_U16) {
        return NULL;
    }

    {
        WorldSector *s = &F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->sect, WorldSector)[curSect];
        u16 pStart = s->portal_start;
        s32 pCnt = 0;
        if (pStart != INVALID_IDX_U16) {
            pCnt = 1;
            if (!(F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->plst, u32)[pStart] & WORLD_PLST_FLAG_LAST)) {
                while (!(F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->plst, u32)[pStart + pCnt++] & WORLD_PLST_FLAG_LAST)) {
                }
            }
        }
        portalMask = ((u64)1 << pCnt) - 1;
    }

    if (startSect == INVALID_IDX_U16) {
        return NULL;
    }

    world_sector_evict_stale(((WorldState *)F5_PTR_GET(g_world_sector, void)), (u16)startSect);
    ((WorldState *)F5_PTR_GET(g_world_sector, void))->cur_sector = (u16)startSect;
    sect = &F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->sect, WorldSector)[startSect];
    isUnderwater = (sect->flags >> 1) & 1;
    tint.c[0] = 0xA5;
    tint.c[1] = 0xD2;
    tint.c[2] = 0xFF;
    if (isUnderwater != 0) {
        r = tint.c[0];
        g = tint.c[1];
        b = tint.c[2];
    } else {
        b = 0xFF;
        g = 0xFF;
        r = 0xFF;
    }
    waveAmp = (s32)((sinf(g_frame_dt * 0.5f) * 0.06f + 0.5f) * 255.0f);
    ((WorldState *)F5_PTR_GET(g_world_sector, void))->scaled_r = (u8)(((((WorldState *)F5_PTR_GET(g_world_sector, void))->ambient_r * r) >> 8) * ((WorldState *)F5_PTR_GET(g_world_sector, void))->ambient_scale >> 8);
    ((WorldState *)F5_PTR_GET(g_world_sector, void))->scaled_g = (u8)(((((WorldState *)F5_PTR_GET(g_world_sector, void))->ambient_g * g) >> 8) * ((WorldState *)F5_PTR_GET(g_world_sector, void))->ambient_scale >> 8);
    ((WorldState *)F5_PTR_GET(g_world_sector, void))->scaled_b = (u8)(((((WorldState *)F5_PTR_GET(g_world_sector, void))->ambient_b * b) >> 8) * ((WorldState *)F5_PTR_GET(g_world_sector, void))->ambient_scale >> 8);

    mem_zero_dcache(((WorldState *)F5_PTR_GET(g_world_sector, void))->vis_bits, ((F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->sector_count >> 5) + 1) * 4);
    ((WorldState *)F5_PTR_GET(g_world_sector, void))->vis_bits[(u32)startSect >> 5] |= 1 << (startSect & WORLD_BITWORD_MASK);

    do {
        sect = &F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->sect, WorldSector)[curSect];
        plIdx = sect->portal_start - 1;

        if (!(curMinX >= curMaxX) && !(curMinY >= curMaxY)) {
            Rect4f *rc;
            if (g_world_vis_sector_bits[(u32)curSect >> 5] & (1 << (curSect & WORLD_BITWORD_MASK))) {
                rc = &((Rect4f *)F5_PTR_GET(g_world_vis_rects, void))[g_world_sector_to_vis_idx[curSect]];
                if (curMinX < rc->minX) {
                    rc->minX = curMinX;
                }
                if (curMinY < rc->minY) {
                    rc->minY = curMinY;
                }
                if (rc->maxX < curMaxX) {
                    rc->maxX = curMaxX;
                }
                if (rc->maxY < curMaxY) {
                    rc->maxY = curMaxY;
                }
            } else {
#ifdef PC_PORT
                /* PC_PORT: Guard against overflowing g_world_vis_rects / g_world_vis_sector_ids
                 * if an extreme ultrawide frustum ever exceeds g_world_max_vis_sectors. */
                if (visCount < g_world_max_vis_sectors) {
#endif
                g_world_vis_sector_bits[(u32)curSect >> 5] |= 1 << (curSect & WORLD_BITWORD_MASK);
                rc = &((Rect4f *)F5_PTR_GET(g_world_vis_rects, void))[visCount];
                F5_PTR_GET(g_world_vis_sector_ids, u16)[visCount] = (u16)curSect;
                g_world_sector_to_vis_idx[curSect] = (u16)visCount++;
                rc->minX = curMinX;
                rc->minY = curMinY;
                rc->maxX = curMaxX;
                rc->maxY = curMaxY;
#ifdef PC_PORT
                }
#endif

                if (sect->flags & WORLD_SECT_FLAG_SKY_VISIBLE) {
                    if (curMinX < pSky->minX) {
                        pSky->minX = curMinX;
                    }
                    if (curMinY < pSky->minY) {
                        pSky->minY = curMinY;
                    }
                    if (pSky->maxX < curMaxX) {
                        pSky->maxX = curMaxX;
                    }
                    if (pSky->maxY < curMaxY) {
                        pSky->maxY = curMaxY;
                    }
                }

                if (((F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->stream, WorldStream)->loaded_bits[(u32)curSect >> 3] >> (curSect & 7)) ^ 1) & 1) {
                    amb.c[0] = (s8)(sect->amb_r >> 2);
                    amb.c[1] = (s8)(sect->amb_g >> 2);
                    amb.c[2] = (s8)(sect->amb_b >> 2);
                    g_world_unstreamed_vis_count++;
                } else {
                    u16 nodeId = ((WorldState *)F5_PTR_GET(g_world_sector, void))->node_idx[curSect];
                    if (nodeId != INVALID_IDX_U16) {
                        s32 visFlag = 1;
                        WorldRenderNode *rn;
                        if (!(sect->flags & WORLD_SECT_FLAG_HAS_TRANSLUCENT)) {
                            visFlag = dyn_light_test_sector_lit(sect);
                        }
                        rn = &F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->draw_node_pools[0], WorldRenderNode)[nodeId];
                        rn->frame_id = F5_PTR(WorldFrameState, g_light_mgr)->frameId;
                        if (visFlag != 0) {
                            rn->flagsC &= ~WORLD_RNODE_FLAG_UNLIT;
                        } else {
                            rn->flagsC |= WORLD_RNODE_FLAG_UNLIT;
                        }
                        sub->timers[curSect] = sub->frame_tick;
                        if ((sect->flags & WORLD_SECT_FLAG_UNDERWATER) && isUnderwater == 0) {
                            r = (((WorldState *)F5_PTR_GET(g_world_sector, void))->scaled_r * tint.c[0]) >> 8;
                            g = (((WorldState *)F5_PTR_GET(g_world_sector, void))->scaled_g * tint.c[1]) >> 8;
                            b = (((WorldState *)F5_PTR_GET(g_world_sector, void))->scaled_b * tint.c[2]) >> 8;
                            rn->color.a = 0xFF;
                            rn->flagsC |= WORLD_RNODE_FLAG_TINTED;
                            rn->color.r = (u8)r;
                            rn->wave_amp = (s8)waveAmp;
                            rn->color.g = (u8)g;
                            rn->color.b = (u8)b;
                        } else {
                            u8 bv;
                            rn->color.r = ((WorldState *)F5_PTR_GET(g_world_sector, void))->scaled_r;
                            rn->color.g = ((WorldState *)F5_PTR_GET(g_world_sector, void))->scaled_g;
                            bv = ((WorldState *)F5_PTR_GET(g_world_sector, void))->scaled_b;
                            rn->color.a = 0xFF;
                            rn->flagsC |= WORLD_RNODE_FLAG_TINTED;
                            rn->wave_amp = (s8)((waveAmp * 5) >> 2);
                            rn->color.b = bv;
                        }
                        if (rn->next_idx != INVALID_IDX_U16) {
                            WorldRenderNode *sib = &F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->draw_node_pools[0], WorldRenderNode)[rn->next_idx];
                            sib->color = rn->color;
                            F5_PTR_SET(sib->rect, Rect4f, rc);
                            sib->flagsC = rn->flagsC;
                            F5_PTR_SET(sib->next, struct WorldRenderNode, F5_PTR_GET(*headPtr, WorldRenderNode));
                            F5_PTR_SET(*headPtr, WorldRenderNode, sib);
                        }
                        F5_PTR_SET(rn->rect, Rect4f, rc);
                        F5_PTR_SET(rn->next, struct WorldRenderNode, F5_PTR_GET(*headPtr, WorldRenderNode));
                        F5_PTR_SET(*headPtr, WorldRenderNode, rn);
                    }
                }

                while (portalMask != 0) {
                    u64 bit;
                    plIdx++;
                    bit = portalMask;
                    portalMask >>= 1;
                    if (!(((u32)bit ^ 1) & 1)) {
                        u32 entry = F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->plst, u32)[plIdx];
                        if (!(entry & WORLD_PLST_FLAG_CLOSED_MASK)) {
                            WorldPortal *pr = (WorldPortal *)&F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->port, u16)[entry & WORLD_PLST_PORTAL_IDX_MASK];
                            u32 nextSect = (entry >> 16) & WORLD_PLST_SECT_IDX_MASK;
                            if (!((pr->flags ^ 1) & 1)) {
                                f32 pMinY, pMinX, pMaxY, pMaxX;
                                if (F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->sect, WorldSector)[nextSect].extra_flags != 0) {
                                    ((WorldState *)F5_PTR_GET(g_world_sector, void))->vis_bits[nextSect >> 5] |= 1 << (nextSect & WORLD_BITWORD_MASK);
                                }
                                if (curSect == startSect) {
                                    Vec3s *n = &F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->norms, Vec3s)[pr->normIdx];
                                    Vec3s *v = &F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->verts, Vec3s)[pr->vertIdx];
                                    norm.v.x = (f32)n->x * 0.000061035156f;
                                    norm.v.y = (f32)n->y * 0.000061035156f;
                                    norm.v.z = (f32)n->z * 0.000061035156f;
                                    vert.v.x = (f32)v->x * FX_INV_256;
                                    vert.v.y = (f32)v->y * FX_INV_256;
                                    vert.v.z = (f32)v->z * FX_INV_256;
                                    if (fabsf(norm.v.x * (((Vec3f *)F5_PTR_GET(g_world_cam_pos_ptr, void))->x - vert.v.x) +
                                              norm.v.y * (((Vec3f *)F5_PTR_GET(g_world_cam_pos_ptr, void))->y - vert.v.y) +
                                              norm.v.z * (((Vec3f *)F5_PTR_GET(g_world_cam_pos_ptr, void))->z - vert.v.z)) < 0.002f) {
                                        pMinY = -1.0f;
                                        pMaxY = 1.0f;
                                        pMinX = -1.0f;
                                        pMaxX = 1.0f;
                                        goto clip_portal;
                                    }
                                }
                                if (sector_portal_in_frustum(F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->verts, Vec3s), ((f32 *)g_world_cam_inv_mtx), pr, &portalRect.r) != 0) {
                                    pMinX = portalRect.r.minX;
                                    pMinY = portalRect.r.minY;
                                    pMaxX = portalRect.r.maxX;
                                    pMaxY = portalRect.r.maxY;
                                    if (!(pMaxX < curMinX) && !(pMaxY < curMinY) && !(curMaxX < pMinX) && !(curMaxY < pMinY)) {
                                        u8 *qSlotPtr;
                                        s32 slot;
                                    clip_portal:
                                        if (pMinX < curMinX) {
                                            pMinX = curMinX;
                                        }
                                        if (pMinY < curMinY) {
                                            pMinY = curMinY;
                                        }
                                        if (curMaxX < pMaxX) {
                                            pMaxX = curMaxX;
                                        }
                                        if (curMaxY < pMaxY) {
                                            pMaxY = curMaxY;
                                        }
                                        qSlotPtr = &g_world_sector_queue_slot[nextSect];
                                        slot = *qSlotPtr;
                                        if (slot != 0) {
                                            Rect4f *qr = &g_world_portal_queue_rects[slot - 1];
                                            if (pMinX < qr->minX) {
                                                qr->minX = pMinX;
                                            }
                                            if (pMinY < qr->minY) {
                                                qr->minY = pMinY;
                                            }
                                            if (qr->maxX < pMaxX) {
                                                qr->maxX = pMaxX;
                                            }
                                            if (qr->maxY < pMaxY) {
                                                qr->maxY = pMaxY;
                                            }
                                        } else {
                                            slot = sector_queue_slot_alloc();
#ifdef PC_PORT
                                            /* PC_PORT: Widescreen frustums can push >64 sectors into the
                                             * portal BFS frontier simultaneously; guard slot/queueCount < 64
                                             * so [64] never overwrites g_world_portal_slot_mask in BSS. */
                                            if (slot >= 64 || queueCount >= 64) {
                                                continue;
                                            }
#endif
                                            g_world_portal_queue_keys[queueCount] = (nextSect << 16) | slot;
                                            *qSlotPtr = (u8)(slot + 1);
                                            sect = &F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->sect, WorldSector)[nextSect];
                                            diff.v.x = (f32)sect->centerX * FX_INV_256 - ((Vec3f *)F5_PTR_GET(g_world_cam_pos_ptr, void))->x;
                                            queueCount++;
                                            diff.v.y = (f32)sect->centerY * FX_INV_256 - ((Vec3f *)F5_PTR_GET(g_world_cam_pos_ptr, void))->y;
                                            diff.v.z = (f32)sect->centerZ * FX_INV_256 - ((Vec3f *)F5_PTR_GET(g_world_cam_pos_ptr, void))->z;
                                            g_world_portal_mask_a[slot] = (g_world_portal_mask_b[slot] = 0ULL);
                                            g_world_portal_queue_rects[slot].minX = pMinX;
                                            g_world_portal_queue_rects[slot].minY = pMinY;
                                            g_world_portal_queue_rects[slot].maxX = pMaxX;
                                            g_world_portal_queue_rects[slot].maxY = pMaxY;
                                            g_world_portal_queue_dist_sq[slot] = diff.v.x * diff.v.x + diff.v.y * diff.v.y + diff.v.z * diff.v.z;
                                            sector_portal_chain_build(((WorldState *)F5_PTR_GET(g_world_sector, void)), sect->portal_start, pvsIdx, (nextSect << 16) | (queueCount << 8) | slot);
                                            sector_queue_link_propagate(nextSect, queueCount, slot);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        if (sector_queue_slot_remove(curSlot) != 0) {
            break;
        }
        {
            u32 *best = &g_world_portal_queue_keys[sector_queue_best_slot_pick(queueCount)];
            curSect = *best;
            curSlot = curSect & WORLD_PORTAL_SLOT_MASK;
            queueCount--;
            portalMask = g_world_portal_out_masks[curSlot];
            curMinX = g_world_portal_queue_rects[curSlot].minX;
            curMinY = g_world_portal_queue_rects[curSlot].minY;
            curMaxX = g_world_portal_queue_rects[curSlot].maxX;
            curMaxY = g_world_portal_queue_rects[curSlot].maxY;
            curSect = (u32)curSect >> 16;
            g_world_sector_queue_slot[curSect] = 0;
            *best = g_world_portal_queue_keys[queueCount];
        }
    } while (1);

    F5_PTR_GET(g_world_vis_sector_ids, u16)[visCount] = INVALID_IDX_U16;
    return ((WorldState *)F5_PTR_GET(g_world_sector, void))->vis_out_hdr;
}

const char k_str_wbg[4] = "wbg";

void *world_bg_layer_alloc(u32 item_count, s32 tex_handle) {
    extern void mem_zero_dcache(void *, s32);

    s32 sz;
    WorldBgLayerHdr *hdr;
    u32 i;

    sz = item_count * sizeof(WorldBgLayerItem) + 8;
    hdr = heap_alloc(sz, 0);
    mem_zero_dcache(hdr, sz);
    F5_PTR_SET(hdr->items, WorldBgLayerItem, (WorldBgLayerItem *)(hdr + 1));
    hdr->count = item_count;
    for (i = 0; i < item_count; i++) {
        F5_PTR_SET(F5_PTR_GET(hdr->items, WorldBgLayerItem)[i].parent, void, hdr);
        F5_PTR_GET(hdr->items, WorldBgLayerItem)[i].scale_x = 1;
        F5_PTR_GET(hdr->items, WorldBgLayerItem)[i].scale_y = 1;
        F5_PTR_GET(hdr->items, WorldBgLayerItem)[i].depth = 126.94312f;
        F5_PTR_GET(hdr->items, WorldBgLayerItem)[i].tex_handle = tex_handle;
        F5_PTR_GET(hdr->items, WorldBgLayerItem)[i].r = 0xFF;
        F5_PTR_GET(hdr->items, WorldBgLayerItem)[i].g = 0x80;
        F5_PTR_GET(hdr->items, WorldBgLayerItem)[i].b = 0;
        F5_PTR_GET(hdr->items, WorldBgLayerItem)[i].a = 0xFF;
    }
    hdr->hob_handle = tex_load_single(&k_str_wbg, 0, 0);
    return hdr;
}

const char k_str_level_md2_pvsd[20] = "level/m%02d/pvsd";
const char k_str_level_md2_pvsl[20] = "level/m%02d/pvsl";
const char k_str_level_md2_pnts[20] = "level/m%02d/pnts";
const char k_str_level_md2_gsrf[20] = "level/m%02d/gsrf";

void *world_pvs_cache_fetch(void *world, WorldPvsCache *cache, u16 sector_idx) {
    extern void mem_zero_dcache(void *, s32);

    u8 slot = cache->sector_to_slot[sector_idx];

    if (slot == INVALID_IDX_U8) {
        u16 min_age = INVALID_IDX_U16;
        u32 bit = 0;
        u32 i;
        u32 bits;
        u8 best;
        u32 off0;
        u32 off1;

        for (i = 0; i < cache->slot_count; i++, bit++) {
            bit &= WORLD_BITWORD_MASK;
            if (bit == 0) {
                bits = cache->used_mask[i >> 5];
            }
            if (!(bits & (1 << bit))) {
                slot = i;
                break;
            }
            if (cache->slot_age[i] < min_age) {
                min_age = cache->slot_age[i];
                best = i;
            }
        }
        if (i == cache->slot_count) {
            slot = best;
            cache->sector_to_slot[cache->slot_sector[slot]] = INVALID_IDX_U8;
        } else {
            cache->used_mask[slot >> 5] |= 1 << (slot & WORLD_BITWORD_MASK);
        }
        off0 = F5_PTR_GET(cache->sector_offsets, u16)[sector_idx] << 1;
        off1 = F5_PTR_GET(cache->sector_offsets, u16)[sector_idx + 1] << 1;
        drive_ring_post_read(0, cache->pvs_file, off0, off1 - off0, cache);
        pvs_cache_rle_decode(cache, F5_PTR_GET(cache->data_buf, u8) + slot * cache->entry_stride, F5_PTR_GET(cache->data_buf, u8) + (slot + 1) * cache->entry_stride);
        cache->sector_to_slot[sector_idx] = slot;
        cache->slot_sector[slot] = sector_idx;
    }
    cache->slot_age[slot] = cache->lru_tick++;
    if (cache->lru_tick == 0) {
        mem_zero_dcache(cache->slot_age, 0x20);
    }
    return F5_PTR_GET(cache->data_buf, u8) + slot * cache->entry_stride;
}

static __inline__ void release_slot_bit(u16 id, WorldState *state) {
    u32 idx = id;
    u32 word_idx = idx >> 5;
    if (state->node_bitmap[word_idx] & (1 << (idx & WORLD_BITWORD_MASK))) {
        state->node_bitmap[word_idx] ^= (1 << (idx & WORLD_BITWORD_MASK));
        state->free_draw_nodes++;
    }
}

void world_sector_evict_stale(WorldState *state, u16 sector_idx) {
    extern void mem_zero_dcache(void *, s32);

    WorldStream *cache = F5_PTR_GET(state->stream, WorldStream);
    s32 urgent;
    s32 i;

    if (sector_idx != state->cur_sector) {
        c_memcpy(cache->wanted_bits, world_pvs_cache_fetch(state, F5_PTR_GET(state->pvs_cache, WorldPvsCache), sector_idx), cache->pvs_byte_len);
    }

    tpool_io_lock();
    urgent = 0;
    if (coldtbl_record_bytes_total() <= WORLD_EVICT_COLDTBL_THRESH || state->free_draw_nodes < 8 || g_tpool_free_pages < 0x14) {
        urgent = 1;
    }

    for (i = 0; i < WORLD_EVICT_SCAN_BATCH; i++) {
        s32 idx = cache->scan_cursor + i;
        if (!(i & 7) && (cache->loaded_bits[idx >> 3] == 0 || cache->wanted_bits[idx >> 3] == INVALID_IDX_U8)) {
            i += 7;
            continue;
        }
        if ((((s32)cache->wanted_bits[idx >> 3] >> (idx & 7)) ^ 1) & 1) {
            if (((cache->loaded_bits[idx >> 3] >> (idx & 7)) & 1) && ((cache->frame_tick - cache->timers[idx]) >= WORLD_EVICT_MIN_AGE || urgent)) {
                s32 slot = state->node_idx[idx];
                if (slot != INVALID_IDX_U16) {
                    WorldRenderNode *chunks = F5_PTR_GET(state->draw_node_pools[0], WorldRenderNode);
                    s32 nextSlot = chunks[slot].next_idx;
                    desc_chunk_list_append(&chunks[slot]);
                    if (nextSlot != INVALID_IDX_U16) {
                        desc_chunk_list_append(&F5_PTR_GET(state->draw_node_pools[0], WorldRenderNode)[nextSlot]);
                    }
                    state->node_idx[idx] = INVALID_IDX_U16;
                    release_slot_bit((u16)slot, state);
                    if (nextSlot != INVALID_IDX_U16) {
                        release_slot_bit((u16)nextSlot, state);
                    }
                }
                cache->loaded_bits[idx >> 3] &= ~(1 << (idx & 7));
            }
        }
    }

    tpool_io_unlock();
    cache->scan_cursor += WORLD_EVICT_SCAN_BATCH;
    if (cache->scan_cursor >= (s16)F5_PTR_GET(state->wrld, WrldHeader)->sector_count) {
        cache->scan_cursor = 0;
    }
    cache->frame_tick++;
    if (cache->frame_tick == 0) {
        mem_zero_dcache(cache->timers, (u16)F5_PTR_GET(state->wrld, WrldHeader)->sector_count * 2);
    }
}

void world_sector_stream_thread(void **sync) {
    extern void mem_zero_dcache(void *, s32);

    WorldState *g = F5_PTR_GET(drive_sync_wait_result(F5_PTR_LOAD(sync, void))->world, WorldState);
    WorldStream *sub = F5_PTR_GET(g->stream, WorldStream);

    g_io_activity_flags |= IO_ACT_WORLD_THREAD;
    while (1) {
        WorldThreadGate *gate = queue_sync_acquire_gate(F5_PTR_GET(sub->sync_gate, void));
        u32 i;

        if (gate != NULL && gate->cmd == 1) {
            goto done;
        }
        osRecvMesg(F5_PTR_GET(sub->mutex_mq, void), NULL, 1);
        for (i = 0; i < F5_PTR_GET(g->wrld, WrldHeader)->sector_count; i++) {
            u32 byte_idx = i >> 3;
            u32 bit_idx = i & 7;
            u32 mask;

            if (bit_idx == 0) {
                if (sub->wanted_bits[byte_idx] == 0 || sub->loaded_bits[byte_idx] == INVALID_IDX_U8) {
                    i += 7;
                    continue;
                }
            }
            mask = 1 << bit_idx;
            if ((sub->wanted_bits[byte_idx] & mask) && !(sub->loaded_bits[byte_idx] & mask)) {
                if (coldtbl_record_bytes_total() > WORLD_STREAM_COLDTBL_MIN && g->free_draw_nodes >= 2) {
                    g_io_activity_flags |= IO_ACT_WORLD_LOAD;
                    world_sector_stream_load(g, i);
                    g_io_activity_flags &= ~IO_ACT_WORLD_LOAD;
                    sub->timers[i] = sub->frame_tick;
                    sub->loaded_bits[byte_idx] |= mask;
                } else {
                    g_io_activity_flags |= IO_ACT_WORLD_STALL;
                }
            }
        }
        osSendMesg(F5_PTR_GET(sub->mutex_mq, void), NULL, 0);
    }
done:
    drive_ring_post_close(sub->fileA);
    mem_zero_dcache(g_world_stream_exit_msg, 0xC);
    drive_completion_release(F5_PTR_GET(sub->sync_gate, void), g_boot_arg_ptr, g_world_stream_exit_msg, 0);
    F5_IDLE_FOREVER();
}

void world_sector_stream_sync_step(void) {

    WorldState *g = ((WorldState *)F5_PTR_GET(g_world_sector, void));
    WorldStream *sub = F5_PTR_GET(g->stream, WorldStream);
    u32 i;

    osRecvMesg(F5_PTR_GET(sub->mutex_mq, void), NULL, 1);
    for (i = 0; i < F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->sector_count; i++) {
        u32 byte_idx = i >> 3;
        u32 bit_idx = i & 7;
        u32 mask;

        if (bit_idx == 0) {
            if (sub->wanted_bits[byte_idx] == 0 || sub->loaded_bits[byte_idx] == INVALID_IDX_U8) {
                i += 7;
                continue;
            }
        }
        mask = 1 << bit_idx;
        if ((sub->wanted_bits[byte_idx] & mask) && !(sub->loaded_bits[byte_idx] & mask)) {
            if (coldtbl_record_bytes_total() > WORLD_STREAM_COLDTBL_MIN && ((WorldState *)F5_PTR_GET(g_world_sector, void))->free_draw_nodes >= 2) {
                g_io_activity_flags |= IO_ACT_WORLD_LOAD;
                world_sector_stream_load(g, i);
                g_io_activity_flags &= ~IO_ACT_WORLD_LOAD;
                sub->timers[i] = sub->frame_tick;
                sub->loaded_bits[byte_idx] |= mask;
            } else {
                g_io_activity_flags |= IO_ACT_WORLD_STALL;
            }
        }
    }
    osSendMesg(F5_PTR_GET(sub->mutex_mq, void), NULL, 0);
    g_world_sync_stream_count++;
}

void world_freelist_free(FreeList *list, u32 block_addr, u32 block_count) {
    s32 next_idx;
    s32 prev_idx;
    s32 i;
    u32 prev_addr;
    u32 prev_sz;
    u32 next_sz;

    if (block_count == 0) {
        return;
    }
    next_idx = -1;
    prev_idx = -1;
    for (i = 0; i < list->count; i++) {
        u32 ent = F5_PTR_GET(list->entries, u32)[i];
        u32 sz = (ent >> list->shift) + 1;
        u32 addr = ent & list->mask;

        if (addr + sz == block_addr) {
            prev_idx = i;
            prev_sz = sz;
            prev_addr = addr;
            if (next_idx != -1) {
                break;
            }
        }
        if (addr == block_addr + block_count) {
            next_idx = i;
            next_sz = sz;
            if (prev_idx != -1) {
                break;
            }
        }
    }
    if (prev_idx == -1) {
        if (next_idx == -1) {
            F5_PTR_GET(list->entries, u32)[list->count++] = block_addr | ((block_count - 1) << list->shift);
        } else {
            F5_PTR_GET(list->entries, u32)[next_idx] = block_addr | (((next_sz + block_count) - 1) << list->shift);
        }
    } else if (next_idx == -1) {
        F5_PTR_GET(list->entries, u32)[prev_idx] = prev_addr | (((prev_sz + block_count) - 1) << list->shift);
    } else {
        F5_PTR_GET(list->entries, u32)[prev_idx] = prev_addr | (((prev_sz + next_sz + block_count) - 1) << list->shift);
        list->count--;
        F5_PTR_GET(list->entries, u32)[next_idx] = F5_PTR_GET(list->entries, u32)[list->count];
    }
    list->total += block_count;
}

void world_vidx_cache_init(u32 cache_bytes) {
    extern void mem_zero_dcache();
    extern void mem_fill_byte_fast();

    u32 block_count;
    u32 face_idx;
    WorldVidxCache *cache;
    LruList *lru;
    FreeList *freelist;
    WorldFaceRec *face;

    block_count = cache_bytes >> 4;
    cache = heap_alloc((block_count * 0x10) + 0xC30, 0);
    mem_zero_dcache(cache, 0xC20);
    F5_PTR_SET(cache->base_ptr, u8, (u8 *)(((unsigned long)(cache + 1) + 0x13UL) & ~(unsigned long)WORLD_ALIGN16_MASK));
    lru = heap_alloc(0x88, 0);
    lru->capacity = WORLD_VIDX_CACHE_SLOTS;
    lru->count = 0;
    F5_PTR_SET(lru->entries, u8, (u8 *)(lru + 1));
    F5_PTR_SET(cache->lru, LruList, lru);
    freelist = heap_alloc(0x218, 0);
    F5_PTR_SET(freelist->entries, u32, (u32 *)(freelist + 1));
    freelist->capacity_entries = WORLD_VIDX_CACHE_SLOTS;
    freelist->shift = 0x10;
    freelist->mask = INVALID_IDX_U16;
    world_freelist_reset((FreeList *)freelist, block_count);
    F5_PTR_SET(cache->freelist, FreeList, freelist);
    mem_fill_byte_fast(cache->slot_to_id, INVALID_IDX_U8, 0x100);
    mem_fill_byte_fast(cache->id_to_slot, INVALID_IDX_U8, 0x900);
    mem_fill_byte_fast(cache->slot_off, INVALID_IDX_U8, 0x100);
    mem_fill_byte_fast(cache->slot_sz, INVALID_IDX_U8, 0x100);
    face_idx = 0;
    face = F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->esrf, WorldFaceRec);
    while (face_idx < F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->face_count) {
        face->cache_slot = INVALID_IDX_U8;
        face_idx += 1;
        face += 1;
    }
    g_world_vidx_cache = (F5Ptr32)(unsigned long)cache;
}

static inline void lru_touch(LruList *lru, u8 slot) {
    if (lru->count >= 2) {
        s32 i;
        for (i = 0; i < lru->count; i++) {
            if (F5_PTR_GET(lru->entries, u8)[i] == slot) {
                break;
            }
        }
        if (i != 0) {
            s32 j;
            for (j = i - 1; j >= 0; j--) {
                F5_PTR_GET(lru->entries, u8)[j + 1] = F5_PTR_GET(lru->entries, u8)[j];
            }
            F5_PTR_GET(lru->entries, u8)[0] = slot;
        }
    }
}

static inline void lru_push_front(LruList *lru, u8 slot) {
    s32 j;
    for (j = lru->count; j > 0; j--) {
        F5_PTR_GET(lru->entries, u8)[j] = F5_PTR_GET(lru->entries, u8)[j - 1];
    }
    F5_PTR_GET(lru->entries, u8)[0] = slot;
    lru->count++;
}

static inline u8 freelist_has_space(FreeList *fl, u32 sz) {
    s32 i;
    for (i = 0; i < fl->count; i++) {
        if (((F5_PTR_GET(fl->entries, u32)[i] >> fl->shift) + 1) >= sz) {
            return 1;
        }
    }
    return 0;
}

static inline s32 freelist_alloc(FreeList *fl, s32 sz) {
    s32 i;
    if (fl->count == 0) {
        return -1;
    }
    if (fl->total < sz) {
        return -1;
    }
    for (i = 0; i < fl->count; i++) {
        u32 ent = F5_PTR_GET(fl->entries, u32)[i];
        s32 ent_sz = (ent >> fl->shift) + 1;
        if (ent_sz >= sz) {
            s32 rem = ent_sz - sz;
            s32 addr = ent & fl->mask;
            if (rem > 0) {
                F5_PTR_GET(fl->entries, u32)[i] = (addr + sz) | ((rem - 1) << fl->shift);
            } else {
                fl->count--;
                F5_PTR_GET(fl->entries, u32)[i] = F5_PTR_GET(fl->entries, u32)[fl->count];
            }
            fl->total -= sz;
            return addr;
        }
    }
    return -1;
}

u16 *world_vidx_cache_fetch(WorldVidxCache *cache, s32 idx) {

    u8 slot;
    s32 reused;
    u32 count;
    WorldSector *ent;
    u32 blocks;
    u32 word;
    s32 addr;
    u16 *out;
    u32 i;
    u32 vidx;
    u32 base;

    slot = cache->id_to_slot[idx];
    if (slot != INVALID_IDX_U8) {
        lru_touch(F5_PTR_GET(cache->lru, LruList), slot);
        return (u16 *)(F5_PTR_GET(cache->base_ptr, u8) + (cache->slot_off[slot] << 4));
    }

    reused = 0;
    ent = &F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->sect, WorldSector)[idx];
    count = ent->vidx_count_flags & WORLD_SECTOR_VCOUNT_MASK;
    blocks = (count * 2 + WORLD_ALIGN16_MASK) >> 4;

    for (slot = 0; slot < WORLD_VIDX_CACHE_SLOTS; slot++) {
        if ((slot & WORLD_BITWORD_MASK) == 0) {
            word = cache->bitmask[slot >> 5];
            if (word == INVALID_HANDLE_U32) {
                slot += WORLD_BITWORD_MASK;
                continue;
            }
        }
        if (!(word & (1 << (slot & WORLD_BITWORD_MASK)))) {
            break;
        }
    }

    if (slot == WORLD_VIDX_CACHE_SLOTS) {
    evict:
        while (1) {
            u16 old_id;
            slot = F5_PTR_GET(F5_PTR_GET(cache->lru, LruList)->entries, u8)[F5_PTR_GET(cache->lru, LruList)->count - 1];
            old_id = cache->slot_to_id[slot];
            world_freelist_free(F5_PTR_GET(cache->freelist, FreeList), cache->slot_off[slot], cache->slot_sz[slot]);
            world_sector_set_face_cache_slot(&F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->sect, WorldSector)[old_id], INVALID_IDX_U8);
            cache->id_to_slot[old_id] = INVALID_IDX_U8;
            if (freelist_has_space(F5_PTR_GET(cache->freelist, FreeList), blocks)) {
                lru_touch(F5_PTR_GET(cache->lru, LruList), slot);
                reused = 1;
                break;
            }
            cache->slot_to_id[slot] = INVALID_IDX_U16;
            cache->slot_off[slot] = INVALID_IDX_U16;
            cache->bitmask[slot >> 5] ^= (1 << (slot & WORLD_BITWORD_MASK));
            F5_PTR_GET(cache->lru, LruList)->count--;
        }
    }

    addr = freelist_alloc(F5_PTR_GET(cache->freelist, FreeList), blocks);
    if (addr == -1) {
        goto evict;
    }

    cache->slot_to_id[slot] = idx;
    cache->id_to_slot[idx] = slot;
    cache->slot_off[slot] = addr;
    cache->slot_sz[slot] = blocks;

    if (!reused) {
        cache->bitmask[slot >> 5] |= (1 << (slot & WORLD_BITWORD_MASK));
        lru_push_front(F5_PTR_GET(cache->lru, LruList), slot);
    }

    out = (u16 *)(F5_PTR_GET(cache->base_ptr, u8) + (addr << 4));
    drive_ring_post_read(0, F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->stream, WorldStream)->fileA, (ent->vidx_off_lo | ((ent->vidx_count_flags & WORLD_SECTOR_VIDX_HI_BIT) << 1)) << 1, count * 2, out);
    base = ent->vert_start;
    for (i = 0; i < count; i++) {
        vidx = out[i] & WORLD_VIDX_MASK;
        out[i] = (vidx + base) | (out[i] & WORLD_VIDX_FLAG_BIT);
    }
    world_sector_set_face_cache_slot(ent, slot);
    return out;
}

u16 *world_face_get_vert_indices(WorldFaceRec *entry) {

    WorldVidxCache *cache = F5_PTR(WorldVidxCache, g_world_vidx_cache);
    s32 inv;
    u32 sub = entry->vidx_lo | ((entry->vidx_hi & WORLD_FACE_VIDX_HI_MASK) >> 6);
    u16 *res;

    inv = INVALID_IDX_U8;
    if (entry->cache_slot == inv) {
        u32 idx = (u32)(entry - F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->esrf, WorldFaceRec));
        u32 lo = 0;
        u32 hi = F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->sector_count - 1;
        u32 prev;
        u32 mid;
        WorldSector *e;

        while (1) {
            mid = (((lo + hi) >> 1) == prev) ? (prev + 1) : ((lo + hi) >> 1);
            prev = mid;
            e = &F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->sect, WorldSector)[mid];
            if (idx >= e->face_start && idx < (u32)(e->face_start + e->face_count)) {
                break;
            }
            if (idx < e->face_start) {
                hi = mid;
            } else {
                lo = mid;
            }
        }
        res = world_vidx_cache_fetch(cache, mid) + sub;
    } else {
        res = &((u16 *)(F5_PTR_GET(cache->base_ptr, u8) + (cache->slot_off[entry->cache_slot] << 4)))[sub];
    }
    return res;
}

s32 world_point_in_sector(Vec3f *point, u16 sector_idx) {

    PaddedVec3f diff;
    Vec3sBuf p;
    WorldSector *sec;
    Vec3s *vert;
    Vec3s *norm;
    f32 inv;
    f32 dot;

    p.v.x = (s16)(s32)(point->x * 256.0f);
    p.v.y = (s16)(s32)(point->y * 256.0f);
    p.v.z = (s16)(s32)(point->z * 256.0f);

    sec = &F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->sect, WorldSector)[sector_idx];
    if (p.v.x < sec->minX || p.v.y < sec->minY || p.v.z < sec->minZ ||
        p.v.x > sec->maxX || p.v.y > sec->maxY || p.v.z > sec->maxZ) {
        return 0;
    }

    if (sec->portal_start != INVALID_IDX_U16) {
        u32 idx = sec->portal_start;
        u32 ref;
        u32 da = 0;
        u32 db = 0;
        do {
            ref = F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->plst, u32)[idx++];
            if (!(ref & WORLD_PLST_FLAG_SKIP_COLL)) {
                WorldPortal *portal = (WorldPortal *)&F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->port, u16)[ref & WORLD_PLST_PORTAL_IDX_MASK];
                f32 vx;
                f32 vy;
                f32 vz;
                f32 len;
                f32 rawDot;
                s32 intDot;
                s32 side;
                vert = &F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->verts, Vec3s)[portal->vertIdx];
                norm = &F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->norms, Vec3s)[portal->normIdx];
                vx = (f32)vert->x * FX_INV_256;
                vy = (f32)vert->y * FX_INV_256;
                vz = (f32)vert->z * FX_INV_256;
                intDot = norm->x * (vert->x - p.v.x) + norm->y * (vert->y - p.v.y) + norm->z * (vert->z - p.v.z);
                diff.v.x = point->x - vx;
                diff.v.y = point->y - vy;
                diff.v.z = point->z - vz;
                len = sqrtf(diff.v.x * diff.v.x + diff.v.y * diff.v.y + diff.v.z * diff.v.z);
                rawDot = (f32)norm->x * diff.v.x + (f32)norm->y * diff.v.y + (f32)norm->z * diff.v.z;
                inv = 0.00006103515625f / len;
                dot = rawDot * inv;
                if (dot < -0.002f || dot > 1.002f) {
                    side = 1;
                    da ^= db;
                    db ^= da;
                    da ^= db;
                    db ^= da;
                }
                side = (u32)~intDot >> 31;
                if (ref & WORLD_PLST_FLAG_FLIP_NORMAL) {
                    side = !side;
                }
                if (side != 0) {
                    return 0;
                }
            }
        } while (!(ref & WORLD_PLST_FLAG_LAST));
    }

    {
        u32 i;
        for (i = sec->face_start; i < sec->face_start + sec->face_count; i++) {
            f32 len;
            f32 rawDot;
            norm = &F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->norms, Vec3s)[F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->esrf, WorldFaceRec)[i].vidx_hi & MASK_14BIT];
            vert = &F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->verts, Vec3s)[F5_PTR_GET(((WorldCollState *)F5_PTR_GET(g_world_coll_state, void))->face_first_vert, u16)[i]];
            diff.v.x = point->x - (f32)vert->x * FX_INV_256;
            diff.v.y = point->y - (f32)vert->y * FX_INV_256;
            diff.v.z = point->z - (f32)vert->z * FX_INV_256;
            len = sqrtf(diff.v.x * diff.v.x + diff.v.y * diff.v.y + diff.v.z * diff.v.z);
            rawDot = (f32)norm->x * diff.v.x + (f32)norm->y * diff.v.y + (f32)norm->z * diff.v.z;
            inv = 0.00006103515625f / len;
            dot = rawDot * inv;
            if (dot < -0.002f || dot > 1.002f) {
                return 0;
            }
        }
    }

    return 1;
}

static __inline__ u16 find_sector(Vec3f *vec) {

    u32 i;

    for (i = 0; i < F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->sector_count; i++) {
        if (world_point_in_sector(vec, i) != 0) {
            return i;
        }
    }
    return INVALID_IDX_U16;
}

void world_sector_init_collision(Vec3f *vec) {
    extern void mem_zero_dcache(void *, s32);

    u32 i;

    F5_PTR_SET(g_world_coll_state, void, (void *)(heap_alloc(sizeof(WorldCollState), 0)));
    mem_zero_dcache(((WorldCollState *)F5_PTR_GET(g_world_coll_state, void)), sizeof(WorldCollState));
    F5_PTR_SET(((WorldCollState *)F5_PTR_GET(g_world_coll_state, void))->face_first_vert, u16, heap_alloc(F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->face_count * 2, 0));
    for (i = 0; i < F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->face_count; i++) {
        F5_PTR_GET(((WorldCollState *)F5_PTR_GET(g_world_coll_state, void))->face_first_vert, u16)[i] = *world_face_get_vert_indices(&F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->esrf, WorldFaceRec)[i]) & WORLD_VIDX_MASK;
    }
    ((WorldCollState *)F5_PTR_GET(g_world_coll_state, void))->pos = *vec;
    ((WorldCollState *)F5_PTR_GET(g_world_coll_state, void))->pos.z += 0.2f;
    ((WorldCollState *)F5_PTR_GET(g_world_coll_state, void))->fwd_x = 0.0f;
    ((WorldCollState *)F5_PTR_GET(g_world_coll_state, void))->fwd_y = 1.0f;
    ((WorldCollState *)F5_PTR_GET(g_world_coll_state, void))->fwd_z = 0.0f;
    ((WorldCollState *)F5_PTR_GET(g_world_coll_state, void))->up_x = 0.0f;
    ((WorldCollState *)F5_PTR_GET(g_world_coll_state, void))->up_y = 0.0f;
    ((WorldCollState *)F5_PTR_GET(g_world_coll_state, void))->up_z = 1.0f;
    basis_orthonormalize(((WorldCollState *)F5_PTR_GET(g_world_coll_state, void)));
    ((WorldState *)F5_PTR_GET(g_world_sector, void))->cur_sector = find_sector(vec);
}

static __inline__ u16 find_sector_u15(Vec3f *pos, u16 prev) {

    u32 i;
    if (prev != INVALID_IDX_U16 && world_point_in_sector(pos, prev) != 0) {
        return prev;
    }
    for (i = 0; i < F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->sector_count; i++) {
        if (world_point_in_sector(pos, i) != 0) {
            return i;
        }
    }
    return prev;
}

s32 world_sector_cull_hob(WorldCullObj *mesh, Vec3f *pos_override, f32 radius) {

    PaddedVec3f cam_pos;
    PaddedVec3f world_pos;
    Rect4f *bounds;
    f32 invZ;
    f32 projR;
    f32 projY;
    f32 projX;

    if (pos_override == NULL) {
        mtx34_transform_point(mesh->rot, &F5_PTR_GET(mesh->model, WorldCullHobModel)->center, &cam_pos.v);
        world_pos.v.x = (cam_pos.v.x / 10.0f) + F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.x;
        world_pos.v.y = (cam_pos.v.z / 10.0f) + F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.y;
        world_pos.v.z = (-cam_pos.v.y / 10.0f) + F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.z;
    } else {
        world_pos.v.x = (pos_override->x / 10.0f) + F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.x;
        world_pos.v.y = (pos_override->z / 10.0f) + F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.y;
        world_pos.v.z = (-pos_override->y / 10.0f) + F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.z;
    }

    if (mesh->sector == INVALID_IDX_U16) {
        mesh->sector = find_sector_u15(&world_pos.v, mesh->sector);
    }

    {
        s32 sec = mesh->sector;
        if (sec != INVALID_IDX_U16) {
            if (!(g_world_vis_sector_bits[sec >> 5] & (1 << (sec & WORLD_BITWORD_MASK)))) {
                return 0;
            }
            bounds = &((Rect4f *)F5_PTR_GET(g_world_vis_rects, void))[g_world_sector_to_vis_idx[sec]];
        } else {
            bounds = &k_world_fullscreen_rect;
        }
    }

    mtx34_transform_point(((f32 (*)[4])g_world_cam_inv_mtx), &world_pos.v, &cam_pos.v);
    radius *= 0.1f;
    if (cam_pos.v.z + radius > 0.0f) {
        if (cam_pos.v.z != 0.0f) {
            invZ = g_world_proj_cot_y / cam_pos.v.z;
        } else {
            invZ = 100000.0f;
        }
        radius *= invZ;
        projY = cam_pos.v.y * invZ;
        if (projY + radius < bounds->minY) {
            return 0;
        }
        if (projY - radius > bounds->maxY) {
            return 0;
        }
        projX = cam_pos.v.x * invZ * g_world_proj_aspect_scale;
        if (projX + radius < bounds->minX) {
            return 0;
        }
        if (projX - radius > bounds->maxX) {
            return 0;
        }
        return 1;
    }
    return 0;
}

static __inline__ u16 find_sector_u16(Vec3f *pos, u16 prev) {

    u32 i;
    if (prev != INVALID_IDX_U16 && world_point_in_sector(pos, prev) != 0) {
        return prev;
    }
    for (i = 0; i < F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->sector_count; i++) {
        if (world_point_in_sector(pos, i) != 0) {
            return i;
        }
    }
    return prev;
}

s32 world_sector_cull_point(void *unused_ctx, WorldCullObj *actor, Vec3f *pos_override, f32 radius) {

    PaddedVec3f world_pos;
    PaddedVec3f cam_pos;
    u16 sector;

    if (pos_override == NULL) {
        world_pos.v.x = (actor->pos.x / 10.0f) + F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.x;
        world_pos.v.y = (actor->pos.z / 10.0f) + F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.y;
        world_pos.v.z = (-actor->pos.y / 10.0f) + F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.z;
    } else {
        world_pos.v.x = (pos_override->x / 10.0f) + F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.x;
        world_pos.v.y = (pos_override->z / 10.0f) + F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.y;
        world_pos.v.z = (-pos_override->y / 10.0f) + F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->offset.z;
    }

    sector = find_sector_u16(&world_pos.v, actor->sector);
    if (sector != INVALID_IDX_U16) {
        actor->sector = sector;
        if (g_world_vis_sector_bits[sector >> 5] & (1 << (sector & WORLD_BITWORD_MASK))) {
            mtx34_transform_point(((f32 (*)[4])g_world_cam_inv_mtx), &world_pos.v, &cam_pos.v);
            if (cam_pos.v.z + radius > 0.0f) {
                f32 invZ = g_world_proj_cot_y / cam_pos.v.z;
                f32 projY;
                f32 projX;
                Rect4f *bounds;
                radius *= (invZ / 10.0f);
                projY = cam_pos.v.y * invZ;
                bounds = &((Rect4f *)F5_PTR_GET(g_world_vis_rects, void))[g_world_sector_to_vis_idx[sector]];
                if (projY + radius < bounds->minY) {
                    return 0;
                }
                if (projY - radius > bounds->maxY) {
                    return 0;
                }
                projX = cam_pos.v.x * invZ * g_world_proj_aspect_scale;
                if (projX + radius < bounds->minX) {
                    return 0;
                }
                if (projX - radius > bounds->maxX) {
                    return 0;
                }
                return 1;
            }
        }
    }
    return 0;
}

void world_sector_get_ambient_rgb(u16 sector_idx, Color3 *out_color) {

    if (g_is_indoor_sector_level == 0 || sector_idx >= F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->sector_count) {
        out_color->r = g_env_lighting_state.r;
        out_color->g = g_env_lighting_state.g;
        out_color->b = g_env_lighting_state.b;
    } else {
        *out_color = *(Color3 *)&F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->sect, WorldSector)[sector_idx].amb_r;
    }
}

void world_sector_start_at_pos(void *start_pos) {

    world_sector_init_collision(start_pos);
    if (((WorldState *)F5_PTR_GET(g_world_sector, void))->cur_sector != INVALID_IDX_U16) {
        world_sector_preload_pvs(F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->stream, WorldStream), ((WorldState *)F5_PTR_GET(g_world_sector, void))->cur_sector);
    }
}

void world_sector_shutdown(void) {

    world_sector_stream_shutdown(F5_PTR_GET(g_world_sector, WorldState));
    world_pvs_cache_shutdown(F5_PTR_GET(F5_PTR_GET(g_world_sector, WorldState)->pvs_cache, WorldPvsCache));
}

void *world_pvs_cache_init(WorldState *world, u8 level_id, u16 slot_count) {
    extern void mem_zero_dcache(void *, s32);
    extern void mem_fill_byte_fast(void *, s32, s32);

    char path[0x40];
    WorldPvsCache *cache;

    cache = (WorldPvsCache *)heap_alloc(0x9E8, 0);
    cache->slot_count = slot_count;
    cache->entry_stride = (F5_PTR_GET(world->wrld, WrldHeader)->sector_count + 7) >> 3;
    cache->lru_tick = 0;
    mem_fill_byte_fast(cache->sector_to_slot, 0xFF, 0x900);
    cache->used_mask[0] = 0;
    mem_zero_dcache(cache->slot_age, 0x20);
    sprintf(path, k_str_level_md2_pvsd, level_id);
    cache->pvs_file = drive_ring_post_open(0, g_data_drive, path, 0);
    sprintf(path, k_str_level_md2_pvsl, level_id);
    F5_PTR_SET(cache->sector_offsets, u16, (u16 *)asset_load_file(path, 0));
    F5_PTR_SET(cache->data_buf, u8, (u8 *)heap_alloc(slot_count * (cache->entry_stride + 3), 0));
    return cache;
}

void world_pvs_cache_shutdown(WorldPvsCache *cache) {

    drive_ring_post_close(cache->pvs_file);
}

void *world_pvs_prefetch_sector(u16 sector_idx) {

    return world_pvs_cache_fetch(F5_PTR_GET(g_world_sector, WorldState), F5_PTR_GET(F5_PTR_GET(g_world_sector, WorldState)->pvs_cache, WorldPvsCache), sector_idx);
}

void world_sector_stream_init(WorldState *world, u8 level_id, s32 unused_param) {
    extern void mem_zero_dcache(void *, s32);

    char path[0x40];
    WorldStream *init;

    init = (WorldStream *)heap_alloc(0x1460, 0);
    F5_PTR_SET(world->stream, void, init);
    mem_zero_dcache(init, 0x1460);
    F5_PTR_SET(init->sync_mutex, void, engine_mutex_create());
    F5_PTR_SET(init->mutex_mq, void, engine_mutex_create());
    init->pvs_byte_len = (F5_PTR_GET(((WorldState *)world)->wrld, WrldHeader)->sector_count + 7) >> 3;
    sprintf(path, k_str_level_md2_pnts, level_id);
    init->fileA = drive_ring_post_open(0, g_data_drive, path, 0);
    sprintf(path, k_str_level_md2_gsrf, level_id);
    init->fileB = drive_ring_post_open(0, g_data_drive, path, 0);
    F5_PTR_SET(init->sync_gate, void, NULL);
}

void world_sector_preload_pvs(WorldStream *stream, u16 sector_idx) {

    void *src = world_pvs_cache_fetch(((WorldState *)F5_PTR_GET(g_world_sector, void)), F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->pvs_cache, WorldPvsCache), sector_idx);
    s32 i;

    c_memcpy(stream->wanted_bits, src, stream->pvs_byte_len);
    c_memcpy(stream->loaded_bits, src, stream->pvs_byte_len);
    stream->ready_flag = 0;
    for (i = 0; i < F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->sector_count; i++) {
        if ((stream->wanted_bits[i >> 3] >> (i & 7)) & 1) {
            world_sector_stream_load(((WorldState *)F5_PTR_GET(g_world_sector, void)), i);
        }
    }
}

void world_sector_stream_shutdown(WorldState *world) {

    WorldStream *stream;

    stream = F5_PTR_GET(world->stream, WorldStream);
    heap_free(F5_PTR_GET(stream->sync_mutex, void));
    heap_free(F5_PTR_GET(stream->mutex_mq, void));
    drive_ring_post_close(stream->fileA);
    drive_ring_post_close(stream->fileB);
}

void world_freelist_reset(FreeList *list, s32 total_blocks) {
    list->total = total_blocks;
    list->capacity = total_blocks;
    list->count = 1;
    F5_PTR_GET(list->entries, u32)[0] = (total_blocks - 1) << list->shift;
}

void world_sector_set_face_cache_slot(WorldSector *sector, u8 cache_slot) {

    u32 i;
    u8 face_count;
    WorldFaceRec *face;

    i = 0;
    face_count = sector->face_count;
    face = &F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->esrf, WorldFaceRec)[sector->face_start];
    if (face_count != 0) {
        do {
            face->cache_slot = cache_slot;
            i += 1;
            face += 1;
        } while (i < face_count);
    }
}

s32 world_find_sector(Vec3f *point, u16 hint_sector) {

    u32 i;
    s32 sector_idx;

    if ((hint_sector != INVALID_IDX_U16) && (world_point_in_sector(point, hint_sector) != 0)) {
        return hint_sector;
    }
    for (i = 0; i < F5_PTR_GET(((WorldState *)F5_PTR_GET(g_world_sector, void))->wrld, WrldHeader)->sector_count; i++) {
        sector_idx = i & INVALID_IDX_U16;
        if (world_point_in_sector(point, sector_idx) != 0) {
            return sector_idx;
        }
    }
    return hint_sector;
}

s32 world_sector_render_frame(WorldCamArg *cam_arg) {

    s32 ret;

    g_world_prev_frame_counter = g_world_frame_counter;
    g_world_frame_counter += 1;
    pose_to_mtx34_scaled(g_world_cam_mtx, (s32)(unsigned long)F5_PTR_GET(cam_arg->pose, void), 1.0f);
    mtx_inverse_3x3(((f32 *)g_world_cam_inv_mtx), g_world_cam_mtx);
    F5_PTR_SET(g_world_cam_pos_ptr, void, (void *)(&g_world_cam_mtx[9]));
    dyn_light_update_all(cam_arg->delta_time);
    ret = (s32)(unsigned long)world_sector_traverse_portals((WorldCamArg *)cam_arg);
    F5_PTR_GET(cam_arg->info, WorldCamInfo)->visible_lights = dyn_light_collect_visible(F5_PTR(void, g_light_mgr), cam_arg);
    return ret;
}
