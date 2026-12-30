/* Merged Pure-C TU: main/gfx/coldtbl_tex (3 TUs, profile=gcc2951_w32_o2_r4k_asn64) */
#include "f5_main_ext_types.h"
#include "f5_main_types.h"
#include "types.h"

#include "bfn_constants.h"
#include "f5_gfx_flags.h"
#include "f5_gbi.h"

/* TU-local texture format/flag & GBI packing constants */
#define F5_TEX_FLAG_COLOR_KEY    0x40000000
#define F5_TEX_FLAG_MIP_OR_ZMODE 0xAC000000U
#define F5_G_TILE_LOAD_IDX       0x07000000U
#define F5_G_TILE_LOAD_W1        0x07080200U
#define F5_G_TILE1_IDX           0x01000000U
#define F5_G_TILE_PAL15          0xF00000U
#define F5_G_TLUT_RGBA16         0x8000U
#define F5_G_SETTIMG_RGBA16      F5_GBI_CMD(G_SETTIMG, 0x100000U)
#define F5_G_SETTIMG_RGBA32      F5_GBI_CMD(G_SETTIMG, 0x180000U)
#define F5_G_SETTIMG_CI16        F5_GBI_CMD(G_SETTIMG, 0x500000U)
#define F5_G_SETTIMG_IA16        F5_GBI_CMD(G_SETTIMG, 0x700000U)
#define F5_G_SETTIMG_I16         F5_GBI_CMD(G_SETTIMG, 0x900000U)
#define F5_G_MW_MODRGBA          F5_GBI_CMD(G_MOVEWORD, 0x0005A8U)
#define F5_G_MW_TEXSUBDL         F5_GBI_CMD(G_MOVEWORD, 0x00058CU)
#define F5_G_MW_ENVMAP_SCALE     F5_GBI_CMD(G_MOVEWORD, 0x0000ECU)
#define F5_G_SETTILE_RGBA16      F5_GBI_CMD(G_SETTILE, 0x100000U)
#define F5_G_SETTILE_RGBA32      F5_GBI_CMD(G_SETTILE, 0x180000U)
#define F5_G_SETTILE_CI4         F5_GBI_CMD(G_SETTILE, 0x400000U)
#define F5_G_SETTILE_CI8         F5_GBI_CMD(G_SETTILE, 0x480000U)
#define F5_G_SETTILE_CI16        F5_GBI_CMD(G_SETTILE, 0x500000U)
#define F5_G_SETTILE_IA8         F5_GBI_CMD(G_SETTILE, 0x680000U)
#define F5_G_SETTILE_IA16        F5_GBI_CMD(G_SETTILE, 0x700000U)
#define F5_G_SETTILE_I4          F5_GBI_CMD(G_SETTILE, 0x800000U)
#define F5_G_SETTILE_I8          F5_GBI_CMD(G_SETTILE, 0x880000U)
#define F5_G_SETTILE_I16         F5_GBI_CMD(G_SETTILE, 0x900000U)
#define F5_G_SETTILE_TLUT_CI4    F5_GBI_CMD(G_SETTILE, 0x0001F0U)
#define F5_G_SETTILE_TLUT_CI8    F5_GBI_CMD(G_SETTILE, 0x000100U)
#define F5_G_LOADTLUT_CI4_W1     0x0703C000U
#define F5_G_LOADTLUT_CI8_W1     0x073FC000U
#define F5_G_TEXTURE_ENABLE      F5_GBI_CMD(G_TEXTURE, 0x000002U)
#define F5_G_OTHERMODE_TEXLOD    F5_GBI_CMD(G_SETOTHERMODE_H, 0x000F00U)
#define F5_G_TD_SHARPEN          0x20000U
#define F5_G_TD_DETAIL           0x40000U
#define F5_G_SETCOMBINE_FOG_HI   F5_GBI_CMD(G_SETCOMBINE, 0x121A24U)
#define F5_G_SETCOMBINE_FOG_LO   0xFF37F9FCU
#define F5_G_TILE_PARAM_MASK     0xF
#define F5_G_TMEM_MASK           0x1FF
#define F5_G_COORD_12BIT_MASK    0xFFF
#define F5_G_LOADBLOCK_LIMIT     0x800
#define F5_G_LOADBLOCK_MAX_CNT   0x7FF
#define F5_TEX_ALIGN16_ROUND     0xF
#define F5_TEX_ALIGN16_MASK      0xFFF0
#define F5_TEX_ALIGN16_MASK_U    0xFFF0U
#define F5_TEX_ALIGN8_MASK       0xFFF8
#define F5_TEX_ALIGN4_MASK       0xFFFC
#define F5_TEX_U16_MASK          0xFFFF
#define F5_DCACHE_LINE_SIZE      0x10
#define F5_TEX_NAME_MAX_LEN      0x10
#define F5_PAL_CI4_ENTRIES       0x10
#define F5_PAL_CI8_ENTRIES       0x100
#define F5_PAL_PTR_SEG_MASK      0xF0000000U
#define F5_TEX_NIBBLE_HI_MASK    0xF0
#define F5_TEX_ALPHA_OPAQUE      0xFF
#define F5_RGBA5551_R_MASK       0xF800
#define F5_RGBA5551_G_MASK       0x7C0
#define F5_RGBA5551_B_MASK       0x3E
#define F5_TEX_STATE_ALT_BIT     0x80
#define F5_TEX_STATE_MODE_MASK   0x7F
#define F5_TEX_STATE_ALT_2CYCLE  0x82
#define F5_TEX_TBL_IDX_MASK      0x3F
#define F5_TEX_TBL_FLAG_2CYCLE   0x40
#define F5_TEX_TBL_FLAG_MODE2    0x80
#define F5_TEX_TBL_FLAG_ACUT     0x20
#define F5_TEX_TBL_FLAG_ABLEND   0x10
#define F5_TEX_TBL_FLAG_MIP_DUAL 0xA
#define F5_TEX_ALPHA_CUT_THRESH  0x3F
#define F5_TEX_ALPHA_DEF_THRESH  0x80
#define F5_TEX_FLAG_NO_DEDUP     0x100
#define F5_TEX_FLAG_NO_PAL_LOAD  0x10000
#define F5_TEX_FLAG_ALIAS_MAT    0x200000
#define F5_TEX_FLAG_LOD_FILT     0x100600U
#define F5_TEX_FLAG_LOD_TRILIN   0x100400U
#define F5_TEX_FLAG_ZMODE_DECAL  0xA0000000U
#define F5_TEX_FLAG_ALPHA_KEY    0x40004000U
#define F5_OBJ_DL_FLAG_SUB_A     0x200
#define F5_OBJ_DL_FLAG_REG       0x400
#define F5_OBJ_DL_FLAG_REG_CLR   0xFFFFFBFFU
#define F5_OBJ_DL_FLAG_NO_ALT    0x10000
#define F5_OBJ_DL_FLAG_SUB_B     0x40000800
#define F5_INST_CHAIN_POOL_CAP   0x800
#define F5_COLDTBL_MAX_AGE       0x384U
typedef struct PoolEntry {
    u16 next;
    u16 node_idx;
} PoolEntry;
typedef struct 
{
    u8 red;
    u8 green;
    u8 blue;
} Color3;
typedef struct TexRegisterRenderNode {
    u8 pad_00[0x08];
    u32 dl_cmd;
    s32 flags;
    u32 pad_10;
    u32 color;
    u32 pad_18;
    u32 alloc_byte_view;
    u32 owner;
    u32 verts;
    u8 pad_28[0x06];
    u16 inst_head;
    u8 pad_30[0x14];
} TexRegisterRenderNode;
typedef struct TexMatSlot {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 inst_idx;
} TexMatSlot;
typedef void (*LatchObjCb)(u32, u32);
typedef struct LatchObj {
    F5_FPTR_CELL(LatchObjCb) cb;
    s32 msgq;
} LatchObj;
typedef struct TexDesc {
    /* 0x00 */ u32 pixels;
    /* 0x04 */ u32 aux_pixels;
    /* 0x08 */ u8 pad_08[0x18];
    /* 0x20 */ u32 palette;
    /* 0x24 */ u32 name_ptr;
    /* 0x28 */ u16 tile_w;
    /* 0x2a */ u16 tile_h;
    /* 0x2c */ s8 mips;
    /* 0x2d */ u8 fmt;
    /* 0x30 */ s32 flags;
    /* 0x34 */ F5ColorRGBA color;
    /* 0x38 */ u8 pad_38[0x4];
    /* 0x3c */ s32 ref_count;
} TexDesc;

extern F5Ptr32 palette_table;
extern u32 inst_entry_ptrs;
extern u16 inst_rec_count;
extern u32 inst_node_pool_pp;
extern u32 inst_node_freelist_pp;
extern u32 inst_rec_tbl;
extern ColdTblState coldtbl_ptr;
extern u32 os_running_thread;
extern u32 g_dl_lane_head_ptr_slots[2];
extern u32 g_dl_parity_chunk_heads[2];
extern u32 g_coldtbl_tex_notify_ctx_ptr;
extern u8 tex_state_id_edc;
extern PoolEntry tex_instance_chain_entries[];
extern u32 g_dl_lane_tail_ptr_slots[2];
extern u8 dl_tex_blend_mode;
extern u8 g_dl_modrgba_reset_latch;
extern s8 g_dl_tex_cur_fmt;
extern f32 g_dl_tex_coord_scale;
extern u16 inst_rec_tbl_w;
extern u8 g_coldtbl_tex_state_alt_flag;
extern u32 texmat_table;
extern u16 palette_entry_count_h;
extern u16 palette_entry_count;
extern u16 inst_rec_alloc_cursor;
extern s32 texel_rewind_cur;
extern u32 ci_palette_rewind_cur;
extern u8 tex_subdl_cmd_writer_table[];
extern Gfx pair_table[];

extern void * dl_chunk_new();
extern void os_writeback_dcache(void *, s32);
extern void * heap_alloc(u32, u32);
extern void mem_zero_dcache(void *ptr, u32);
extern void coldtbl_sync_acquire_gate(void);
extern void free_list_pair_unlink();
extern void coldtbl_sync_release_gate(void);
extern s32 string_compare_max_len_bound(s8 *, s8 *, s32);
extern void record_name_field_copy(s8 *, s8 *, s32);
extern void osRecvMesg(s32, s32, s32);
extern void osSendMesg(s32, s32, s32);
Gfx *tex_subdl_cmd_writer(Gfx *cur, u16 rec_idx, s32 mode, u8 *out_state, F5Ptr32 *wm);
u32 dl_cursor_refill_prev_chunk_when_past_end(u32 dlCursor,u32 *dlEndPtr);
void tex_record_alloc_gate(s32 texmatIndex, TexMatSlot *texRecordOut, TexDesc *texDesc);
void inst_rec_pool_free_list_build(void);
u16 instpool_pop(void);
void instance_row_store_and_notify(InstRec *rec, s32 cachedPtrVal, u32 notifyNode, u32 notifyKind, u8 shouldNotify);
void coldtbl_evict_unlink(InstNode *node);

u16 *texture_rec_fill_from_format(u16 *dst, s32 fmt, u8 *src, s16 pixelCountWord, Color3 *key)
{
  s32 count = pixelCountWord;
 do {
 } while (0);
  if (fmt < 0)
  {
    if (count > 0)
    {
      do
      {
        if (src[3] != 0)
        {
          *dst = F5_BE16(((((src[0] << 8) & (~0x7FF)) | ((src[1] << 3) & 0x7C0)) | ((src[2] >> 2) & F5_RGBA5551_B_MASK)) | 1);
        }
        else
        {
          *dst = F5_BE16((((src[0] << 8) & (~0x7FF)) | ((src[1] << 3) & 0x7C0)) | ((src[2] >> 2) & F5_RGBA5551_B_MASK));
        }
        count--;
        dst++;
        src += 4;
      }
      while (count != 0);
    }
  }
  else
    if (fmt & F5_TEX_FLAG_COLOR_KEY)
  {
    u8 kr = key->red;
    u8 kg = key->green;
    u8 kb = key->blue;
    if (count > 0)
    {
      do
      {
        u8 sb = src[2];
        if ((kr == src[0]) && (kg == src[1]))
        {
          if (kb == sb)
          {
            goto key_match;
          }
        }
        *dst = F5_BE16(((((src[0] << 8) & (~0x7FF)) | ((src[1] << 3) & 0x7C0)) | ((sb >> 2) & F5_RGBA5551_B_MASK)) | 1);
        goto next_px;
        key_match:
        *dst = F5_BE16(((u8) ((kb >> 2) & F5_RGBA5551_B_MASK)) | (((src[0] << 8) & (~0x7FF)) | ((src[1] << 3) & 0x7C0)));

        next_px:
        count--;

        dst++;
        src += 3;
      }
      while (count != 0);
    }
  }
  else
    if (count > 0)
  {
    do
    {
      count--;
      *dst = F5_BE16(((((src[0] << 8) & (~0x7FF)) | ((src[1] << 3) & 0x7C0)) | ((src[2] >> 2) & F5_RGBA5551_B_MASK)) | 1);
      src += 3;
      dst++;
    }
    while (count != 0);
  }
  return dst;
}

inline static s32 get_shift_s(InstRec *rec, s8 sh)
{
  return (rec->flags & F5_TEX_FLAG_HALF_S) ? ((sh - 1) & F5_G_TILE_PARAM_MASK) : (sh);
}

inline static s32 get_shift_t(InstRec *rec, s8 sh)
{
  return (rec->flags & F5_TEX_FLAG_HALF_T) ? ((sh - 1) & F5_G_TILE_PARAM_MASK) : (sh);
}

inline static u32 make_tile_w1(u32 tile, u32 pal_ct, u32 maskt, s32 shiftt, u32 cs, u32 masks, s32 shifts)
{
  return (((((((tile & 7) << 24) | pal_ct) | ((maskt & F5_G_TILE_PARAM_MASK) << 14)) | ((shiftt & F5_G_TILE_PARAM_MASK) << 10)) | cs) | ((masks & F5_G_TILE_PARAM_MASK) << 4)) | (shifts & F5_G_TILE_PARAM_MASK);
}

inline static u32 make_tile_w1_mf(u32 tile, u32 pal_ct, u32 maskt, s32 shiftt, u32 cs, u32 masks, s32 shifts)
{
  return (((((((tile & 7) << 24) | pal_ct) | ((maskt & F5_G_TILE_PARAM_MASK) << 14)) | ((shiftt & F5_G_TILE_PARAM_MASK) << 10)) | cs) | ((masks & F5_G_TILE_PARAM_MASK) << 4)) | (shifts & F5_G_TILE_PARAM_MASK);
}

inline static u32 make_tile_w1_full(u32 tile, u32 cmt, u32 maskt, s32 shiftt, u32 cms, u32 masks, s32 shifts)
{
  return (((((((tile & 7) << 24) | ((cmt & 3) << 18)) | ((maskt & F5_G_TILE_PARAM_MASK) << 14)) | ((shiftt & F5_G_TILE_PARAM_MASK) << 10)) | ((cms & 3) << 8)) | ((masks & F5_G_TILE_PARAM_MASK) << 4)) | (shifts & F5_G_TILE_PARAM_MASK);
}

inline static u32 make_tile_w1_t1(u32 cmt, u32 maskt, s32 shiftt, u32 cms, u32 masks, s32 shifts)
{
    u32 _c = (cmt & 3) << 18;
    u32 _m = ((maskt & F5_G_TILE_PARAM_MASK) << 14) | F5_G_TILE1_IDX;
    return ((((_c | _m) | ((shiftt & F5_G_TILE_PARAM_MASK) << 10)) | ((cms & 3) << 8)) | ((masks & F5_G_TILE_PARAM_MASK) << 4)) | (shifts & F5_G_TILE_PARAM_MASK);
}

Gfx *tex_subdl_emitter(Gfx *cur, InstRec *rec, s32 shift, u32 startLvl, u8 loadPal, u16 *pTmem, u32 *pTexOff, F5Ptr32 *wm)
{
    u32 tex_off;
    u32 clamp_s;
    u32 clamp_t;
    u8 mask_s;
    u8 mask_t;
    u16 tmem;
    u32 lvl;
    u32 w;
    u16 h;
    u16 w_orig;
    if (((rec->flags >> 5) & 1) & (startLvl == 1))
    {
        return cur;
    }
    tex_off = *pTexOff;
    tmem = *pTmem;
    if (rec->flags & F5_TEX_FLAG_WRAP_S)
    {
        clamp_s = (rec->flags >> 23) & 1;
        lvl = (((s32) rec->w) >> shift) - 1;
        mask_s = 0;
        while (lvl != 0)
        {
            lvl >>= 1;
            mask_s++;
        }

    }
    else
    {
        clamp_s = 2;
        mask_s = 0;
    }
    if (rec->flags & F5_TEX_FLAG_WRAP_T)
    {
        clamp_t = (rec->flags >> 22) & 1;
        lvl = (((s32) rec->h) >> shift) - 1;
        mask_t = 0;
        while (lvl != 0)
        {
            lvl >>= 1;
            mask_t++;
        }

    }
    else
    {
        clamp_t = 2;
        mask_t = 0;
    }
    if (startLvl != 0)
    {
        if (rec->flags & F5_TEX_FLAG_MIP_FMT4)
        {
            goto emit_fmt_i4;
        }
        if (rec->flags & F5_TEX_FLAG_MIP_FMT5)
        {
            goto emit_fmt_i8;
        }
    }
    switch (rec->flags & F5_TEX_FMT_MASK)
    {
        case F5_TEX_FMT_CI4:
            if (loadPal != 0)
        {
            if (cur >= (Gfx *)(*wm))
            {
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                cur = dl_chunk_new(wm);
            }
            ;
            {
                Gfx *_g = cur++;
                _g->words.dl_cmd_word = G_RDPLOADSYNC;
                _g->words.dl_arg_word = 0;
            }
            ;
            if (cur >= (Gfx *)(*wm))
            {
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                cur = dl_chunk_new(wm);
            }
            ;
            {
                Gfx *_g = cur++;
                _g->words.dl_cmd_word = F5_G_SETTIMG_RGBA16;
                _g->words.dl_arg_word = ((u32 *)palette_table)[rec->pal_id];
            }
            ;
            if (cur >= (Gfx *)(*wm))
            {
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                cur = dl_chunk_new(wm);
            }
            ;
            {
                Gfx *_g = cur++;
                _g->words.dl_cmd_word = G_RDPTILESYNC;
                _g->words.dl_arg_word = 0;
            }
            ;
            if (cur >= (Gfx *)(*wm))
            {
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                cur = dl_chunk_new(wm);
            }
            ;
            {
                Gfx *_g = cur++;
                _g->words.dl_cmd_word = F5_G_SETTILE_TLUT_CI4;
                _g->words.dl_arg_word = F5_G_TILE_LOAD_IDX;
            }
            ;
            if (cur >= (Gfx *)(*wm))
            {
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                cur = dl_chunk_new(wm);
            }
            ;
            {
                Gfx *_g = cur++;
                _g->words.dl_cmd_word = G_LOADTLUT;
                _g->words.dl_arg_word = F5_G_LOADTLUT_CI4_W1;
            }
            ;
            if (cur >= (Gfx *)(*wm))
            {
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                cur = dl_chunk_new(wm);
            }
            ;
            {
                Gfx *_g = cur++;
                _g->words.dl_cmd_word = F5_G_OTHERMODE_TEXFILT;
                _g->words.dl_arg_word = F5_G_TLUT_RGBA16;
            }
            ;
        }
            w = ((((s32) rec->w) >> shift) + F5_TEX_ALIGN16_ROUND) & F5_TEX_ALIGN16_MASK;
            h = ((s32) rec->h) >> shift;
            w_orig = ((s32) rec->w) >> shift;
            if (rec->flags & F5_TEX_FLAG_TRILINEAR)
        {
            Gfx *_g;
            if (cur >= (Gfx *)(*wm))
            {
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                cur = dl_chunk_new(wm);
            }
            ;
            _g = cur++;
            _g->words.dl_cmd_word = (F5_G_SETTILE_CI4 | (((w >> 4) & F5_G_TMEM_MASK) << 9)) | (tmem & F5_G_TMEM_MASK);
            _g->words.dl_arg_word = ((((((startLvl & 7) << 24) | F5_G_TILE_PAL15) | ((mask_t & F5_G_TILE_PARAM_MASK) << 14)) | (((rec->flags & F5_TEX_FLAG_WRAP_T) ? (F5_G_TILE_PARAM_MASK) : (0)) << 10)) | ((mask_s & F5_G_TILE_PARAM_MASK) << 4)) | ((rec->flags & F5_TEX_FLAG_WRAP_S) ? (F5_G_TILE_PARAM_MASK) : (0));
            if (cur >= (Gfx *)(*wm))
            {
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                cur = dl_chunk_new(wm);
            }
            ;
            {
                Gfx *_g = cur++;
                _g->words.dl_cmd_word = G_SETTILESIZE;
                _g->words.dl_arg_word = (((startLvl & 7) << 24) | ((((w - 1) * 4) & F5_G_COORD_12BIT_MASK) << 12)) | (((h - 1) * 4) & F5_G_COORD_12BIT_MASK);
            }
            ;
            startLvl += 1;
        }
            lvl = startLvl;
            if (lvl < ((u32) (rec->fmt + startLvl)))
        {
            do
            {
                Gfx *_g;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = G_RDPLOADSYNC;
                    _g->words.dl_arg_word = 0;
                }
                ;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = F5_G_SETTIMG_CI16;
                    _g->words.dl_arg_word = tex_off;
                }
                ;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = F5_G_SETTILE_CI16 | (tmem & F5_G_TMEM_MASK);
                    _g->words.dl_arg_word = F5_G_TILE_LOAD_W1;
                }
                ;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    s32 _c;
                    _g->words.dl_cmd_word = G_LOADBLOCK;
                    _c = (((s32) (w * h)) >> 2) - 1;
                    if (_c >= F5_G_LOADBLOCK_LIMIT)
                    {
                        _c = F5_G_LOADBLOCK_MAX_CNT;
                    }
                    _g->words.dl_arg_word = ((_c & F5_G_COORD_12BIT_MASK) << 12) | F5_G_TILE_LOAD_IDX;
                }
                ;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                _g = cur++;
                _g->words.dl_cmd_word = (F5_G_SETTILE_CI4 | (((w >> 4) & F5_G_TMEM_MASK) << 9)) | (tmem & F5_G_TMEM_MASK);
                {
                    s32 _t = get_shift_s(rec, shift);
                    s32 _s = _t;
                    s32 _s2 = _s;
                    u32 _fl = rec->flags;
                    s8 _sh = shift;
                    Gfx *_g2;
                    do {
                        if (_fl & F5_TEX_FLAG_HALF_T) {
                            _t = (_sh - 1) & F5_G_TILE_PARAM_MASK;
                            _s2 = _s;
                        } else {
                            _t = _sh;
                        }
                        _g2 = _g;
                    } while (0);
                    _g2->words.dl_arg_word = make_tile_w1(lvl, (clamp_t << 18) | F5_G_TILE_PAL15, mask_t, _s2, clamp_s << 8, mask_s, _t);
                }
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                rec->aux_off = (F5Ptr32)(u32)cur;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = G_SETTILESIZE;
                    _g->words.dl_arg_word = (((lvl & 7) << 24) | ((((w_orig - 1) * 4) & F5_G_COORD_12BIT_MASK) << 12)) | (((h - 1) * 4) & F5_G_COORD_12BIT_MASK);
                }
                ;
                tex_off += ((s32) (w * h)) >> 1;
                tmem += ((s32) (w * h)) >> 4;
                w = ((w >> 1) + F5_TEX_ALIGN16_ROUND) & F5_TEX_ALIGN16_MASK;
                h >>= 1;
                w_orig >>= 1;
                lvl++;
                shift++;
                mask_s--;
                mask_t--;
            }
            while (lvl < ((u32) (rec->fmt + startLvl)));
        }
            break;

        case F5_TEX_FMT_I4:
            emit_fmt_i4:
        h = ((s32) rec->h) >> shift;

            if ((rec->flags & F5_TEX_FLAG_ZMODE_MASK) && (!(rec->flags & F5_TEX_FLAG_DECAL)))
        {
            w = ((((s32) rec->w) >> shift) + 7) & F5_TEX_ALIGN8_MASK;
            lvl = startLvl;
            if (lvl < ((u32) (rec->fmt + startLvl)))
            {
                do
                {
                    Gfx *_g;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = G_RDPLOADSYNC;
                        _g->words.dl_arg_word = 0;
                    }
                    ;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = F5_G_SETTILE_IA16 | (tmem & F5_G_TMEM_MASK);
                        _g->words.dl_arg_word = F5_G_TILE_LOAD_W1;
                    }
                    ;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = F5_G_SETTIMG_IA16;
                        _g->words.dl_arg_word = tex_off;
                    }
                    ;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        s32 _c;
                        _g->words.dl_cmd_word = G_LOADBLOCK;
                        _c = (((s32) (w * h)) >> 1) - 1;
                        if (_c >= F5_G_LOADBLOCK_LIMIT)
                        {
                            _c = F5_G_LOADBLOCK_MAX_CNT;
                        }
                        _g->words.dl_arg_word = ((_c & F5_G_COORD_12BIT_MASK) << 12) | F5_G_TILE_LOAD_IDX;
                    }
                    ;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    _g = cur++;
                    _g->words.dl_cmd_word = (F5_G_SETTILE_IA8 | (((w >> 3) & F5_G_TMEM_MASK) << 9)) | (tmem & F5_G_TMEM_MASK);
                    {
                        s32 _t = get_shift_s(rec, shift);
                    s32 _s = _t;
                    s32 _s2 = _s;
                    u32 _fl = rec->flags;
                    s8 _sh = shift;
                    Gfx *_g2;
                    do {
                        if (_fl & F5_TEX_FLAG_HALF_T) {
                            _t = (_sh - 1) & F5_G_TILE_PARAM_MASK;
                            _s2 = _s;
                        } else {
                            _t = _sh;
                        }
                        _g2 = _g;
                    } while (0);
                    _g2->words.dl_arg_word = make_tile_w1(lvl, clamp_t << 18, mask_t, _s2, clamp_s << 8, mask_s, _t);
                    }
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    rec->aux_off = (F5Ptr32)(u32)cur;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = G_SETTILESIZE;
                        _g->words.dl_arg_word = (((lvl & 7) << 24) | ((((w - 1) * 4) & F5_G_COORD_12BIT_MASK) << 12)) | (((h - 1) * 4) & F5_G_COORD_12BIT_MASK);
                    }
                    ;
                    tex_off += w * h;
                    tmem += ((s32) (w * h)) >> 3;
                    w = ((w >> 1) + 7) & F5_TEX_ALIGN8_MASK;
                    h >>= 1;
                    lvl++;
                    shift++;
                    mask_s--;
                    mask_t--;
                }
                while (lvl < ((u32) (rec->fmt + startLvl)));
            }
        }
        else
        {
            w = ((((s32) rec->w) >> shift) + F5_TEX_ALIGN16_ROUND) & F5_TEX_ALIGN16_MASK;
            if (rec->flags & F5_TEX_FLAG_TRILINEAR)
            {
                Gfx *_g;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                _g = cur++;
                _g->words.dl_cmd_word = (F5_G_SETTILE_I4 | (((w >> 4) & F5_G_TMEM_MASK) << 9)) | (tmem & F5_G_TMEM_MASK);
                _g->words.dl_arg_word = (((((startLvl & 7) << 24) | ((mask_t & F5_G_TILE_PARAM_MASK) << 14)) | (((rec->flags & F5_TEX_FLAG_WRAP_T) ? (F5_G_TILE_PARAM_MASK) : (0)) << 10)) | ((mask_s & F5_G_TILE_PARAM_MASK) << 4)) | ((rec->flags & F5_TEX_FLAG_WRAP_S) ? (F5_G_TILE_PARAM_MASK) : (0));
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = G_SETTILESIZE;
                    _g->words.dl_arg_word = (((startLvl & 7) << 24) | ((((w - 1) * 4) & F5_G_COORD_12BIT_MASK) << 12)) | (((h - 1) * 4) & F5_G_COORD_12BIT_MASK);
                }
                ;
                startLvl += 1;
            }
            lvl = startLvl;
            if (lvl < ((u32) (rec->fmt + startLvl)))
            {
                do
                {
                    Gfx *_g;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = G_RDPLOADSYNC;
                        _g->words.dl_arg_word = 0;
                    }
                    ;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = F5_G_SETTIMG_I16;
                        _g->words.dl_arg_word = tex_off;
                    }
                    ;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = F5_G_SETTILE_I16 | (tmem & F5_G_TMEM_MASK);
                        _g->words.dl_arg_word = F5_G_TILE_LOAD_W1;
                    }
                    ;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        s32 _c;
                        _g->words.dl_cmd_word = G_LOADBLOCK;
                        _c = (((s32) (w * h)) >> 2) - 1;
                        if (_c >= F5_G_LOADBLOCK_LIMIT)
                        {
                            _c = F5_G_LOADBLOCK_MAX_CNT;
                        }
                        _g->words.dl_arg_word = ((_c & F5_G_COORD_12BIT_MASK) << 12) | F5_G_TILE_LOAD_IDX;
                    }
                    ;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    _g = cur++;
                    _g->words.dl_cmd_word = (F5_G_SETTILE_I4 | (((w >> 4) & F5_G_TMEM_MASK) << 9)) | (tmem & F5_G_TMEM_MASK);
                    {
                        s32 _t = get_shift_s(rec, shift);
                    s32 _s = _t;
                    s32 _s2 = _s;
                    u32 _fl = rec->flags;
                    s8 _sh = shift;
                    Gfx *_g2;
                    do {
                        if (_fl & F5_TEX_FLAG_HALF_T) {
                            _t = (_sh - 1) & F5_G_TILE_PARAM_MASK;
                            _s2 = _s;
                        } else {
                            _t = _sh;
                        }
                        _g2 = _g;
                    } while (0);
                    _g2->words.dl_arg_word = make_tile_w1(lvl, clamp_t << 18, mask_t, _s2, clamp_s << 8, mask_s, _t);
                    }
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    rec->aux_off = (F5Ptr32)(u32)cur;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = G_SETTILESIZE;
                        _g->words.dl_arg_word = (((lvl & 7) << 24) | ((((w - 1) * 4) & F5_G_COORD_12BIT_MASK) << 12)) | (((h - 1) * 4) & F5_G_COORD_12BIT_MASK);
                    }
                    ;
                    tex_off += ((s32) (w * h)) >> 1;
                    tmem += ((s32) (w * h)) >> 4;
                    w = ((w >> 1) + F5_TEX_ALIGN16_ROUND) & F5_TEX_ALIGN16_MASK;
                    h >>= 1;
                    lvl++;
                    shift++;
                    mask_s--;
                    mask_t--;
                }
                while (lvl < ((u32) (rec->fmt + startLvl)));
            }
        }
            if (loadPal != 0)
            {
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = F5_G_OTHERMODE_TEXFILT;
                    _g->words.dl_arg_word = 0;
                }
            }
            break;

        case F5_TEX_FMT_CI8:
            if (loadPal != 0)
        {
            if (cur >= (Gfx *)(*wm))
            {
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                cur = dl_chunk_new(wm);
            }
            ;
            {
                Gfx *_g = cur++;
                _g->words.dl_cmd_word = G_RDPLOADSYNC;
                _g->words.dl_arg_word = 0;
            }
            ;
            if (cur >= (Gfx *)(*wm))
            {
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                cur = dl_chunk_new(wm);
            }
            ;
            {
                Gfx *_g = cur++;
                _g->words.dl_cmd_word = F5_G_SETTIMG_RGBA16;
                _g->words.dl_arg_word = ((u32 *)palette_table)[rec->pal_id];
            }
            ;
            if (cur >= (Gfx *)(*wm))
            {
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                cur = dl_chunk_new(wm);
            }
            ;
            {
                Gfx *_g = cur++;
                _g->words.dl_cmd_word = G_RDPTILESYNC;
                _g->words.dl_arg_word = 0;
            }
            ;
            if (cur >= (Gfx *)(*wm))
            {
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                cur = dl_chunk_new(wm);
            }
            ;
            {
                Gfx *_g = cur++;
                _g->words.dl_cmd_word = F5_G_SETTILE_TLUT_CI8;
                _g->words.dl_arg_word = F5_G_TILE_LOAD_IDX;
            }
            ;
            if (cur >= (Gfx *)(*wm))
            {
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                cur = dl_chunk_new(wm);
            }
            ;
            {
                Gfx *_g = cur++;
                _g->words.dl_cmd_word = G_LOADTLUT;
                _g->words.dl_arg_word = F5_G_LOADTLUT_CI8_W1;
            }
            ;
            if (cur >= (Gfx *)(*wm))
            {
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                cur = dl_chunk_new(wm);
            }
            ;
            {
                Gfx *_g = cur++;
                _g->words.dl_cmd_word = F5_G_OTHERMODE_TEXFILT;
                _g->words.dl_arg_word = F5_G_TLUT_RGBA16;
            }
            ;
        }
            w = ((((s32) rec->w) >> shift) + 7) & F5_TEX_ALIGN8_MASK;
            h = ((s32) rec->h) >> shift;
            lvl = startLvl;
            if (lvl < ((u32) (rec->fmt + startLvl)))
        {
            do
            {
                Gfx *_g;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = G_RDPLOADSYNC;
                    _g->words.dl_arg_word = 0;
                }
                ;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = F5_G_SETTILE_CI16 | (tmem & F5_G_TMEM_MASK);
                    _g->words.dl_arg_word = F5_G_TILE_LOAD_W1;
                }
                ;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = F5_G_SETTIMG_CI16;
                    _g->words.dl_arg_word = tex_off;
                }
                ;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    s32 _c;
                    _g->words.dl_cmd_word = G_LOADBLOCK;
                    _c = (((s32) (w * h)) >> 1) - 1;
                    if (_c >= F5_G_LOADBLOCK_LIMIT)
                    {
                        _c = F5_G_LOADBLOCK_MAX_CNT;
                    }
                    _g->words.dl_arg_word = ((_c & F5_G_COORD_12BIT_MASK) << 12) | F5_G_TILE_LOAD_IDX;
                }
                ;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                _g = cur++;
                _g->words.dl_cmd_word = (F5_G_SETTILE_CI8 | (((w >> 3) & F5_G_TMEM_MASK) << 9)) | (tmem & F5_G_TMEM_MASK);
                {
                    s32 _t = get_shift_s(rec, shift);
                    s32 _s = _t;
                    s32 _s2 = _s;
                    u32 _fl = rec->flags;
                    s8 _sh = shift;
                    Gfx *_g2;
                    do {
                        if (_fl & F5_TEX_FLAG_HALF_T) {
                            _t = (_sh - 1) & F5_G_TILE_PARAM_MASK;
                            _s2 = _s;
                        } else {
                            _t = _sh;
                        }
                        _g2 = _g;
                    } while (0);
                    _g2->words.dl_arg_word = make_tile_w1(lvl, clamp_t << 18, mask_t, _s2, clamp_s << 8, mask_s, _t);
                }
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                rec->aux_off = (F5Ptr32)(u32)cur;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = G_SETTILESIZE;
                    _g->words.dl_arg_word = (((lvl & 7) << 24) | ((((w - 1) * 4) & F5_G_COORD_12BIT_MASK) << 12)) | (((h - 1) * 4) & F5_G_COORD_12BIT_MASK);
                }
                ;
                tex_off += w * h;
                tmem += ((s32) (w * h)) >> 3;
                w = ((w >> 1) + 7) & F5_TEX_ALIGN8_MASK;
                h >>= 1;
                lvl++;
                shift++;
                mask_s--;
                mask_t--;
            }
            while (lvl < ((u32) (rec->fmt + startLvl)));
        }
            break;

        case F5_TEX_FMT_I8:
            emit_fmt_i8:
        h = ((s32) rec->h) >> shift;

            if ((rec->flags & F5_TEX_FLAG_ZMODE_MASK) && (!(rec->flags & F5_TEX_FLAG_DECAL)))
        {
            w = ((((s32) rec->w) >> shift) + 3) & F5_TEX_ALIGN4_MASK;
            lvl = startLvl;
            if (lvl < ((u32) (rec->fmt + startLvl)))
            {
                do
                {
                    Gfx *_g;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = G_RDPLOADSYNC;
                        _g->words.dl_arg_word = 0;
                    }
                    ;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = F5_G_SETTILE_IA16 | (tmem & F5_G_TMEM_MASK);
                        _g->words.dl_arg_word = F5_G_TILE_LOAD_W1;
                    }
                    ;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = F5_G_SETTIMG_IA16;
                        _g->words.dl_arg_word = tex_off;
                    }
                    ;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        s32 _c;
                        _g->words.dl_cmd_word = G_LOADBLOCK;
                        _c = (w * h) - 1;
                        if (_c >= F5_G_LOADBLOCK_LIMIT)
                        {
                            _c = F5_G_LOADBLOCK_MAX_CNT;
                        }
                        _g->words.dl_arg_word = ((_c & F5_G_COORD_12BIT_MASK) << 12) | F5_G_TILE_LOAD_IDX;
                    }
                    ;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    _g = cur++;
                    _g->words.dl_cmd_word = (F5_G_SETTILE_IA16 | (((w >> 2) & F5_G_TMEM_MASK) << 9)) | (tmem & F5_G_TMEM_MASK);
                    {
                        s32 _t = get_shift_s(rec, shift);
                        s32 _s = _t;
                        _t = get_shift_t(rec, shift);
                        _g->words.dl_arg_word = make_tile_w1_mf(lvl, clamp_t << 18, mask_t, _s, clamp_s << 8, mask_s, _t);
                    }
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    rec->aux_off = (F5Ptr32)(u32)cur;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = G_SETTILESIZE;
                        _g->words.dl_arg_word = (((lvl & 7) << 24) | ((((w - 1) * 4) & F5_G_COORD_12BIT_MASK) << 12)) | (((h - 1) * 4) & F5_G_COORD_12BIT_MASK);
                    }
                    ;
                    tex_off += (w * h) * 2;
                    tmem += ((s32) (w * h)) >> 2;
                    w = ((w >> 1) + 3) & F5_TEX_ALIGN4_MASK;
                    h >>= 1;
                    lvl++;
                    shift++;
                    mask_s--;
                    mask_t--;
                }
                while (lvl < ((u32) (rec->fmt + startLvl)));
            }
        }
        else
        {
            w = ((((s32) rec->w) >> shift) + 7) & F5_TEX_ALIGN8_MASK;
            lvl = startLvl;
            if (lvl < ((u32) (rec->fmt + startLvl)))
            {
                do
                {
                    Gfx *_g;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = G_RDPLOADSYNC;
                        _g->words.dl_arg_word = 0;
                    }
                    ;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = F5_G_SETTILE_I16 | (tmem & F5_G_TMEM_MASK);
                        _g->words.dl_arg_word = F5_G_TILE_LOAD_W1;
                    }
                    ;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = F5_G_SETTIMG_I16;
                        _g->words.dl_arg_word = tex_off;
                    }
                    ;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        s32 _c;
                        _g->words.dl_cmd_word = G_LOADBLOCK;
                        _c = (((s32) (w * h)) >> 1) - 1;
                        if (_c >= F5_G_LOADBLOCK_LIMIT)
                        {
                            _c = F5_G_LOADBLOCK_MAX_CNT;
                        }
                        _g->words.dl_arg_word = ((_c & F5_G_COORD_12BIT_MASK) << 12) | F5_G_TILE_LOAD_IDX;
                    }
                    ;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    _g = cur++;
                    _g->words.dl_cmd_word = (F5_G_SETTILE_I8 | (((w >> 3) & F5_G_TMEM_MASK) << 9)) | (tmem & F5_G_TMEM_MASK);
                    {
                        s32 _t = get_shift_s(rec, shift);
                    s32 _s = _t;
                    s32 _s2 = _s;
                    u32 _fl = rec->flags;
                    s8 _sh = shift;
                    Gfx *_g2;
                    do {
                        if (_fl & F5_TEX_FLAG_HALF_T) {
                            _t = (_sh - 1) & F5_G_TILE_PARAM_MASK;
                            _s2 = _s;
                        } else {
                            _t = _sh;
                        }
                        _g2 = _g;
                    } while (0);
                    _g2->words.dl_arg_word = make_tile_w1(lvl, clamp_t << 18, mask_t, _s2, clamp_s << 8, mask_s, _t);
                    }
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    rec->aux_off = (F5Ptr32)(u32)cur;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = G_SETTILESIZE;
                        _g->words.dl_arg_word = (((lvl & 7) << 24) | ((((w - 1) * 4) & F5_G_COORD_12BIT_MASK) << 12)) | (((h - 1) * 4) & F5_G_COORD_12BIT_MASK);
                    }
                    ;
                    tex_off += w * h;
                    tmem += ((s32) (w * h)) >> 3;
                    w = ((w >> 1) + 7) & F5_TEX_ALIGN8_MASK;
                    h >>= 1;
                    lvl++;
                    shift++;
                    mask_s--;
                    mask_t--;
                }
                while (lvl < ((u32) (rec->fmt + startLvl)));
            }
        }
            if (loadPal != 0)
            {
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = F5_G_OTHERMODE_TEXFILT;
                    _g->words.dl_arg_word = 0;
                }
            }
            break;

        case F5_TEX_FMT_RGBA16:
            w = ((((s32) rec->w) >> shift) + 3) & F5_TEX_ALIGN4_MASK;
            h = ((s32) rec->h) >> shift;
            if (rec->flags & F5_TEX_FLAG_TRILINEAR)
        {
            Gfx *_g;
            if (cur >= (Gfx *)(*wm))
            {
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                cur = dl_chunk_new(wm);
            }
            ;
            _g = cur++;
            _g->words.dl_cmd_word = (F5_G_SETTILE_RGBA16 | (((w >> 2) & F5_G_TMEM_MASK) << 9)) | (tmem & F5_G_TMEM_MASK);
            _g->words.dl_arg_word = (((((startLvl & 7) << 24) | ((mask_t & F5_G_TILE_PARAM_MASK) << 14)) | (((rec->flags & F5_TEX_FLAG_WRAP_T) ? (F5_G_TILE_PARAM_MASK) : (0)) << 10)) | ((mask_s & F5_G_TILE_PARAM_MASK) << 4)) | ((rec->flags & F5_TEX_FLAG_WRAP_S) ? (F5_G_TILE_PARAM_MASK) : (0));
            if (cur >= (Gfx *)(*wm))
            {
                cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                cur->words.dl_arg_word = 0;
                cur = dl_chunk_new(wm);
            }
            ;
            {
                Gfx *_g = cur++;
                _g->words.dl_cmd_word = G_SETTILESIZE;
                _g->words.dl_arg_word = (((startLvl & 7) << 24) | ((((w - 1) * 4) & F5_G_COORD_12BIT_MASK) << 12)) | (((h - 1) * 4) & F5_G_COORD_12BIT_MASK);
            }
            ;
            startLvl += 1;
        }
            lvl = startLvl;
            if (lvl < ((u32) (rec->fmt + startLvl)))
        {
            do
            {
                Gfx *_g;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = G_RDPLOADSYNC;
                    _g->words.dl_arg_word = 0;
                }
                ;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = F5_G_SETTILE_RGBA16 | (tmem & F5_G_TMEM_MASK);
                    _g->words.dl_arg_word = F5_G_TILE_LOAD_W1;
                }
                ;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = F5_G_SETTIMG_RGBA16;
                    _g->words.dl_arg_word = tex_off;
                }
                ;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    s32 _c;
                    _g->words.dl_cmd_word = G_LOADBLOCK;
                    _c = (w * h) - 1;
                    if (_c >= F5_G_LOADBLOCK_LIMIT)
                    {
                        _c = F5_G_LOADBLOCK_MAX_CNT;
                    }
                    _g->words.dl_arg_word = ((_c & F5_G_COORD_12BIT_MASK) << 12) | F5_G_TILE_LOAD_IDX;
                }
                ;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                _g = cur++;
                _g->words.dl_cmd_word = (F5_G_SETTILE_RGBA16 | (((w >> 2) & F5_G_TMEM_MASK) << 9)) | (tmem & F5_G_TMEM_MASK);
                {
                    s32 _t = get_shift_s(rec, shift);
                    s32 _s = _t;
                    _t = get_shift_t(rec, shift);
                    _g->words.dl_arg_word = make_tile_w1_full(lvl, clamp_t, mask_t, _s, clamp_s, mask_s, _t);
                }
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                rec->aux_off = (F5Ptr32)(u32)cur;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = G_SETTILESIZE;
                    _g->words.dl_arg_word = (((lvl & 7) << 24) | ((((w - 1) * 4) & F5_G_COORD_12BIT_MASK) << 12)) | (((h - 1) * 4) & F5_G_COORD_12BIT_MASK);
                }
                ;
                if (rec->flags & F5_TEX_FLAG_NO_MIP1)
                {
                    Gfx *_g;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    _g = cur++;
                    _g->words.dl_cmd_word = (F5_G_SETTILE_RGBA16 | (((w >> 2) & F5_G_TMEM_MASK) << 9)) | (tmem & F5_G_TMEM_MASK);
                    {
                        s32 _t = get_shift_s(rec, shift);
                        s32 _s = _t;
                        _t = get_shift_t(rec, shift);
                        _g->words.dl_arg_word = make_tile_w1_t1(clamp_t, mask_t, _s, clamp_s, mask_s, _t);
                    }
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = G_SETTILESIZE;
                        _g->words.dl_arg_word = (F5_G_TILE1_IDX | ((((w - 1) * 4) & F5_G_COORD_12BIT_MASK) << 12)) | (((h - 1) * 4) & F5_G_COORD_12BIT_MASK);
                    }
                    ;
                }
                tex_off += (w * h) * 2;
                tmem += ((s32) (w * h)) >> 2;
                w = ((w >> 1) + 3) & F5_TEX_ALIGN4_MASK;
                h >>= 1;
                lvl++;
                mask_s--;
                mask_t--;
                shift++;
            }
            while (lvl < ((u32) (rec->fmt + startLvl)));
        }
            if (loadPal != 0)
            {
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = F5_G_OTHERMODE_TEXFILT;
                    _g->words.dl_arg_word = 0;
                }
            }
            break;

        case F5_TEX_FMT_RGBA32:
            w = ((((s32) rec->w) >> shift) + 3) & F5_TEX_ALIGN4_MASK;
            h = ((s32) rec->h) >> shift;
            lvl = startLvl;
            if (lvl < ((u32) (rec->fmt + startLvl)))
        {
            do
            {
                Gfx *_g;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = G_RDPLOADSYNC;
                    _g->words.dl_arg_word = 0;
                }
                ;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = F5_G_SETTILE_RGBA32 | (tmem & F5_G_TMEM_MASK);
                    _g->words.dl_arg_word = F5_G_TILE_LOAD_W1;
                }
                ;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = F5_G_SETTIMG_RGBA32;
                    _g->words.dl_arg_word = tex_off;
                }
                ;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                {
                    Gfx *_g = cur++;
                    s32 _c;
                    _g->words.dl_cmd_word = G_LOADBLOCK;
                    _c = (w * h) - 1;
                    if (_c >= F5_G_LOADBLOCK_LIMIT)
                    {
                        _c = F5_G_LOADBLOCK_MAX_CNT;
                    }
                    _g->words.dl_arg_word = ((_c & F5_G_COORD_12BIT_MASK) << 12) | F5_G_TILE_LOAD_IDX;
                }
                ;
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                _g = cur++;
                _g->words.dl_cmd_word = (F5_G_SETTILE_RGBA32 | (((w >> 2) & F5_G_TMEM_MASK) << 9)) | (tmem & F5_G_TMEM_MASK);
                {
                    s32 _t = get_shift_s(rec, shift);
                    s32 _s = _t;
                    _t = get_shift_t(rec, shift);
                    _g->words.dl_arg_word = make_tile_w1_full(lvl, clamp_t, mask_t, _s, clamp_s, mask_s, _t);
                }
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                ;
                rec->aux_off = (F5Ptr32)(u32)cur;
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = G_SETTILESIZE;
                    _g->words.dl_arg_word = (((lvl & 7) << 24) | ((((w - 1) * 4) & F5_G_COORD_12BIT_MASK) << 12)) | (((h - 1) * 4) & F5_G_COORD_12BIT_MASK);
                }
                ;
                if (rec->flags & F5_TEX_FLAG_NO_MIP1)
                {
                    Gfx *_g;
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    _g = cur++;
                    _g->words.dl_cmd_word = (F5_G_SETTILE_RGBA32 | (((w >> 2) & F5_G_TMEM_MASK) << 9)) | (tmem & F5_G_TMEM_MASK);
                    {
                        s32 _t = get_shift_s(rec, shift);
                        s32 _s = _t;
                        _t = get_shift_t(rec, shift);
                        _g->words.dl_arg_word = make_tile_w1_t1(clamp_t, mask_t, _s, clamp_s, mask_s, _t);
                    }
                    if (cur >= (Gfx *)(*wm))
                    {
                        cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                        cur->words.dl_arg_word = 0;
                        cur = dl_chunk_new(wm);
                    }
                    ;
                    {
                        Gfx *_g = cur++;
                        _g->words.dl_cmd_word = G_SETTILESIZE;
                        _g->words.dl_arg_word = (F5_G_TILE1_IDX | ((((w - 1) * 4) & F5_G_COORD_12BIT_MASK) << 12)) | (((h - 1) * 4) & F5_G_COORD_12BIT_MASK);
                    }
                    ;
                }
                tex_off += (w * h) * 2;
                tmem += ((s32) (w * h)) >> 2;
                w = ((w >> 1) + 3) & F5_TEX_ALIGN4_MASK;
                h >>= 1;
                lvl++;
                mask_s--;
                mask_t--;
                shift++;
            }
            while (lvl < ((u32) (rec->fmt + startLvl)));
        }
            if (loadPal != 0)
            {
                if (cur >= (Gfx *)(*wm))
                {
                    cur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                    cur->words.dl_arg_word = 0;
                    cur = dl_chunk_new(wm);
                }
                {
                    Gfx *_g = cur++;
                    _g->words.dl_cmd_word = F5_G_OTHERMODE_TEXFILT;
                    _g->words.dl_arg_word = 0;
                }
            }
            break;

    }

    *pTmem = tmem;
    *pTexOff = tex_off;
    return cur;
}

static __inline__ u32 skip_dl(u32 dl, u32 *end, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dl = dl_cursor_refill_prev_chunk_when_past_end(dl, end) + 8;
    }
    return dl;
}

#define EMIT_TIMG(dl, end, cmd, addr) { \
    u32 _ptr = (dl); \
    u32 _end = *(end); \
    if (_ptr >= _end) { \
        DisplayListChunk *_next = F5_PTR(DisplayListChunk, ((DisplayListChunk *)_end - 1)->next); \
        _ptr = (u32)_next->cmds; \
        *(end) = (u32)(_next + 1); \
    } \
    (dl) = _ptr; \
    ((Gfx *)(dl))->words.dl_cmd_word = (cmd); \
    ((Gfx *)(dl))->words.dl_arg_word = (addr); \
    (dl) += 8; \
    os_writeback_dcache((void *)_ptr, F5_DCACHE_LINE_SIZE); \
}
u32 dl_timg_texture_load_commands_emit(u32 dl, InstRec *rec, s32 mip, u32 start_lv, u8 load_pal, u16 *tmem, s32 *tex_off_p, s32 pal_addr, u32 *dl_end) {
    s32 tex_off;
    u16 tmem_off;
    u32 lv;
    u16 stride;
    u32 h;
    s32 area;

    if (((rec->flags >> 5) & 1) & (start_lv == 1)) {
        return dl;
    }
    tex_off = *tex_off_p;
    tmem_off = *tmem;
    if (start_lv != 0) {
        if (rec->flags & F5_TEX_FLAG_MIP_FMT4) {
            goto do_case4;
        }
        if (rec->flags & F5_TEX_FLAG_MIP_FMT5) {
            goto do_case5;
        }
    }

    switch (rec->flags & F5_TEX_FMT_MASK) {
    case F5_TEX_FMT_CI4:
        if (load_pal != 0) {
            dl = skip_dl(dl, dl_end, 1);
            if (pal_addr != 0) {
                u32 _ptr = dl;
                u32 _end = *dl_end;
                if (_ptr >= _end) {
                    DisplayListChunk *_next = F5_PTR(DisplayListChunk, ((DisplayListChunk *)_end - 1)->next);
                    _ptr = (u32)_next->cmds;
                    *dl_end = (u32)(_next + 1);
                }
                dl = _ptr;
                ((Gfx *)dl)->words.dl_cmd_word = F5_G_SETTIMG_RGBA16;
                ((Gfx *)dl)->words.dl_arg_word = pal_addr;
                os_writeback_dcache((void *)_ptr, F5_DCACHE_LINE_SIZE);
            }
            dl = skip_dl(dl + 8, dl_end, 4);
        }
        stride = (((s32)rec->w >> mip) + F5_TEX_ALIGN16_ROUND) & F5_TEX_ALIGN16_MASK;
        h = ((s32)rec->h >> mip) & F5_TEX_U16_MASK;
        if (rec->flags & F5_TEX_FLAG_TRILINEAR) {
            dl = skip_dl(dl, dl_end, 2);
        }
        for (lv = start_lv; lv < (u32)(rec->fmt + start_lv); lv++) {
            dl = skip_dl(dl, dl_end, 1);
            EMIT_TIMG(dl, dl_end, F5_G_SETTIMG_CI16, tex_off);
            dl = skip_dl(dl, dl_end, 4);
            area = stride * h;
            stride = (((u32)stride >> 1) + F5_TEX_ALIGN16_ROUND) & F5_TEX_ALIGN16_MASK_U;
            tex_off += area >> 1;
            tmem_off = (tmem_off + (area >> 4)) & F5_TEX_U16_MASK;
            h = (h >> 1) & F5_TEX_U16_MASK;
        }
        break;

    case F5_TEX_FMT_I4:
    do_case4:
        h = ((s32)rec->h >> mip) & F5_TEX_U16_MASK;
        if ((rec->flags & F5_TEX_FLAG_ZMODE_MASK) && !(rec->flags & F5_TEX_FLAG_DECAL)) {
            stride = (((s32)rec->w >> mip) + 7) & F5_TEX_ALIGN8_MASK;
            for (lv = start_lv; lv < (u32)(rec->fmt + start_lv); lv++) {
                dl = skip_dl(dl, dl_end, 2);
                EMIT_TIMG(dl, dl_end, F5_G_SETTIMG_IA16, tex_off);
                dl = skip_dl(dl, dl_end, 3);
                tex_off += (s32)(stride * h);
                tmem_off = (tmem_off + ((s32)(stride * h) >> 3)) & F5_TEX_U16_MASK;
                stride = ((stride >> 1) + 7) & ~7;
                h = (h >> 1) & F5_TEX_U16_MASK;
            }
        } else {
            if (rec->flags & F5_TEX_FLAG_TRILINEAR) {
                dl = skip_dl(dl, dl_end, 2);
            }
            stride = (((s32)rec->w >> mip) + F5_TEX_ALIGN16_ROUND) & F5_TEX_ALIGN16_MASK;
            for (lv = start_lv; lv < (u32)(rec->fmt + start_lv); lv++) {
                dl = skip_dl(dl, dl_end, 1);
                EMIT_TIMG(dl, dl_end, F5_G_SETTIMG_I16, tex_off);
                dl = skip_dl(dl, dl_end, 4);
                area = stride * h;
                stride = ((stride >> 1) + F5_TEX_ALIGN16_ROUND) & ~F5_TEX_ALIGN16_ROUND;
                tex_off += area >> 1;
                tmem_off = (tmem_off + (area >> 4)) & F5_TEX_U16_MASK;
                h = (h >> 1) & F5_TEX_U16_MASK;
            }
        }
        if (load_pal != 0) {
            dl = skip_dl(dl, dl_end, 1);
        }
        break;

    case F5_TEX_FMT_CI8:
        if (load_pal != 0) {
            dl = skip_dl(dl, dl_end, 1);
            if (pal_addr != 0) {
                u32 _ptr = dl;
                u32 _end = *dl_end;
                if (_ptr >= _end) {
                    DisplayListChunk *_next = F5_PTR(DisplayListChunk, ((DisplayListChunk *)_end - 1)->next);
                    _ptr = (u32)_next->cmds;
                    *dl_end = (u32)(_next + 1);
                }
                dl = _ptr;
                ((Gfx *)dl)->words.dl_cmd_word = F5_G_SETTIMG_RGBA16;
                ((Gfx *)dl)->words.dl_arg_word = pal_addr;
                os_writeback_dcache((void *)_ptr, F5_DCACHE_LINE_SIZE);
            }
            dl = skip_dl(dl + 8, dl_end, 4);
        }
        stride = (((s32)rec->w >> mip) + 7) & F5_TEX_ALIGN8_MASK;
        h = ((s32)rec->h >> mip) & F5_TEX_U16_MASK;
        for (lv = start_lv; lv < (u32)(rec->fmt + start_lv); lv++) {
            dl = skip_dl(dl, dl_end, 2);
            EMIT_TIMG(dl, dl_end, F5_G_SETTIMG_CI16, tex_off);
            dl = skip_dl(dl, dl_end, 3);
            tex_off += (s32)(stride * h);
            tmem_off = (tmem_off + ((s32)(stride * h) >> 3)) & F5_TEX_U16_MASK;
            stride = ((stride >> 1) + 7) & ~7;
            h = (h >> 1) & F5_TEX_U16_MASK;
        }
        break;

    case F5_TEX_FMT_I8:
    do_case5:
        {
            u32 flags = rec->flags;
        h = ((s32)rec->h >> mip) & F5_TEX_U16_MASK;
        if ((flags & F5_TEX_FLAG_ZMODE_MASK) && !(flags & F5_TEX_FLAG_DECAL)) {
            stride = (((s32)rec->w >> mip) + 3) & F5_TEX_ALIGN4_MASK;
            for (lv = start_lv; lv < (u32)(rec->fmt + start_lv); lv++) {
                dl = skip_dl(dl, dl_end, 2);
                EMIT_TIMG(dl, dl_end, F5_G_SETTIMG_IA16, tex_off);
                dl = skip_dl(dl, dl_end, 3);
                area = stride * h;
                stride = ((stride >> 1) + 3) & ~3;
                tex_off += area * 2;
                tmem_off = (tmem_off + (area >> 2)) & F5_TEX_U16_MASK;
                h = (h >> 1) & F5_TEX_U16_MASK;
            }
        } else {
            stride = (((s32)rec->w >> mip) + 7) & F5_TEX_ALIGN8_MASK;
            for (lv = start_lv; lv < (u32)(rec->fmt + start_lv); lv++) {
                dl = skip_dl(dl, dl_end, 2);
                EMIT_TIMG(dl, dl_end, F5_G_SETTIMG_I16, tex_off);
                dl = skip_dl(dl, dl_end, 3);
                tex_off += (s32)(stride * h);
                tmem_off = (tmem_off + ((s32)(stride * h) >> 3)) & F5_TEX_U16_MASK;
                stride = ((stride >> 1) + 7) & ~7;
                h = (h >> 1) & F5_TEX_U16_MASK;
            }
        }
        }
        if (load_pal != 0) {
            dl = skip_dl(dl, dl_end, 1);
        }
        break;

    case F5_TEX_FMT_RGBA16:
        stride = (((s32)rec->w >> mip) + 3) & F5_TEX_ALIGN4_MASK;
        h = ((s32)rec->h >> mip) & F5_TEX_U16_MASK;
        if (rec->flags & F5_TEX_FLAG_TRILINEAR) {
            dl = skip_dl(dl, dl_end, 2);
        }
        for (lv = start_lv; lv < (u32)(rec->fmt + start_lv); lv++) {
            dl = skip_dl(dl, dl_end, 2);
            EMIT_TIMG(dl, dl_end, F5_G_SETTIMG_RGBA16, tex_off);
            dl = skip_dl(dl, dl_end, 3);
            area = stride * h;
            stride = ((stride >> 1) + 3) & ~3;
            tex_off += area * 2;
            tmem_off = (tmem_off + (area >> 2)) & F5_TEX_U16_MASK;
            h = (h >> 1) & F5_TEX_U16_MASK;
        }
        if (load_pal != 0) {
            dl = skip_dl(dl, dl_end, 1);
        }
        break;

    case F5_TEX_FMT_RGBA32:
        stride = (((s32)rec->w >> mip) + 3) & F5_TEX_ALIGN4_MASK;
        h = ((s32)rec->h >> mip) & F5_TEX_U16_MASK;
        for (lv = start_lv; lv < (u32)(rec->fmt + start_lv); lv++) {
            dl = skip_dl(dl, dl_end, 2);
            EMIT_TIMG(dl, dl_end, F5_G_SETTIMG_RGBA32, tex_off);
            dl = skip_dl(dl, dl_end, 3);
            if (rec->flags & F5_TEX_FLAG_NO_MIP1) {
                dl = skip_dl(dl, dl_end, 2);
            }
            area = stride * h;
            stride = ((stride >> 1) + 3) & ~3;
            tex_off += area * 2;
            tmem_off = (tmem_off + (area >> 2)) & F5_TEX_U16_MASK;
            h = (h >> 1) & F5_TEX_U16_MASK;
        }
        if (load_pal != 0) {
            dl = skip_dl(dl, dl_end, 1);
        }
        break;
    }

    *tmem = tmem_off;
    *tex_off_p = tex_off;
    return dl;
}

void free_list_pair_push(u32 count) {
    u32 i;
    inst_node_pool_pp = (u32)heap_alloc(count * sizeof(InstNode), 0);
    mem_zero_dcache((InstNode **)inst_entry_ptrs, inst_rec_count * 4);
    inst_node_freelist_pp = (u32)inst_node_pool_pp;
    ((InstNode *)inst_node_pool_pp)[0].prev = 0;
    for (i = 1; i < count; i++) {
        ((InstNode *)inst_node_pool_pp)[i].prev = (u32)&((InstNode *)inst_node_pool_pp)[i - 1];
        ((InstNode *)inst_node_pool_pp)[i - 1].next = (u32)&((InstNode *)inst_node_pool_pp)[i];
    }
    ((InstNode *)inst_node_pool_pp)[i - 1].next = 0;
    inst_rec_pool_free_list_build();
}

InstNode *coldtbl_find_instance(u16 rec_idx, s32 mode, u16 *head_idx_p, u8 force_pin) {
#ifdef PC_PORT
    /* PC_PORT: Reject out-of-bounds rec_idx (e.g. 0xFFFF sentinel) before indexing
     * inst_entry_ptrs[rec_idx]. N64 has no MMU fault if KSEG0 memory past inst_entry_ptrs
     * happens to read zero, whereas x86-64 immediately SIGSEGVs dereferencing garbage words
     * loaded from 256 KB past inst_entry_ptrs. */
    if (rec_idx >= inst_rec_count) {
        return 0;
    }
#endif
    InstNode *cur = (InstNode *)((F5Ptr32 *)inst_entry_ptrs)[rec_idx];
    while (cur != 0) {
        if (cur->mode_bits == (mode & 3)) {
            u8 st = cur->tex_state;
            if (((st & F5_TEX_STATE_MODE_MASK) == 2 && (tex_state_id_edc & F5_TEX_STATE_ALT_BIT)) ||
                (st == cur->tex_state_copy && !(tex_state_id_edc & F5_TEX_STATE_ALT_BIT))) {
                cur->age = 0;
                if (head_idx_p != 0) {
                    s32 lane = (coldtbl_ptr.owner_thread != F5_RUNNING_THREAD());
                    F5Ptr32 *arr = (F5Ptr32 *)g_dl_lane_head_ptr_slots;
                    void *head_target = &g_dl_parity_chunk_heads[coldtbl_ptr.dl_parity];
                    if ((void *)arr[lane] != head_target || force_pin != 0) {
                        u16 slot = instpool_pop();
                        InstRec *rec;
                        tex_instance_chain_entries[slot].next = *head_idx_p;
                        *head_idx_p = slot;
                        tex_instance_chain_entries[slot].node_idx = (u16)(cur - (InstNode *)inst_node_pool_pp);
                        cur->pinned++;
                        rec = &((InstRec *)inst_rec_tbl)[rec_idx];
                        if (g_coldtbl_tex_notify_ctx_ptr != 0 && (rec->flags & (F5_TEX_FLAG_DYNAMIC | F5_TEX_FLAG_TEX_ANIM))) {
                            instance_row_store_and_notify(rec, &F5_PTR(u8, cur->block_ptr)[8], cur, 0, 1);
                        }
                    }
                }
                return cur;
            }
        }
        cur = F5_PTR(struct InstNode, cur->next);
    }
    return 0;
}

void coldtbl_reclaim_one(void) {
    u32 i;
    InstNode *best = 0;
    coldtbl_sync_acquire_gate();
    for (i = 0; i < inst_rec_count; i++) {
        InstNode *cur = (InstNode *)((F5Ptr32 *)inst_entry_ptrs)[i];
        while (cur != 0) {
#ifdef PC_PORT
            /* PC_PORT: inst_bucket_insert() links a newly allocated node with block_ptr == 0 before calling dl_chunk_new(), which can re-enter coldtbl_reclaim_one(); N64 has no MMU NULL-page fault in free_list_pair_unlink(), whereas x86-64 immediately SIGSEGVs. */
            if (cur->age != 0 && cur->pinned == 0 && cur->block_ptr != 0 && (best == 0 || cur->age >= best->age)) {
#else
            if (cur->age != 0 && cur->pinned == 0 && (best == 0 || cur->age >= best->age)) {
#endif
                best = cur;
            }
            cur = F5_PTR(struct InstNode, cur->next);
        }
    }
    if (best != 0) {
        InstRec *rec = &((InstRec *)inst_rec_tbl)[best->rec_idx];
        if (rec->flags & F5_TEX_FLAG_DYNAMIC) {
            rec->u_name.cached_view.cached_ptr = 0;
        }
        free_list_pair_unlink(F5_PTR(void, best->block_ptr));
        if (best->prev != 0) {
            F5_PTR(struct InstNode, best->prev)->next = best->next;
        } else {
            ((F5Ptr32 *)inst_entry_ptrs)[best->rec_idx] = (F5Ptr32)(u32)best->next;
        }
        if (best->next != 0) {
            F5_PTR(struct InstNode, best->next)->prev = best->prev;
        }
        best->next = (InstNode *)inst_node_freelist_pp;
        if (inst_node_freelist_pp != 0) {
            ((InstNode *)inst_node_freelist_pp)->prev = (u32)best;
        }
        best->prev = 0;
        inst_node_freelist_pp = (u32)(best);
    }
    coldtbl_sync_release_gate();
}

static __inline__ InstNode *alloc_node(u16 rec_idx) {
    InstNode *n = (InstNode *)inst_node_freelist_pp;
    if (n != 0) {
        InstNode *head;
        inst_node_freelist_pp = (u32)F5_PTR(struct InstNode, n->next);
        if (inst_node_freelist_pp != 0) {
            ((InstNode *)inst_node_freelist_pp)->prev = 0;
        }
        head = (InstNode *)((F5Ptr32 *)inst_entry_ptrs)[rec_idx];
        n->next = (u32)head;
        if (head != 0) {
            head->prev = (u32)n;
        }
        ((F5Ptr32 *)inst_entry_ptrs)[rec_idx] = (F5Ptr32)(u32)n;
    }
    return n;
}

InstNode *inst_bucket_insert(u16 rec_idx, s32 mode, u16 *head_idx_p, u8 force_pin) {
    InstNode *node = alloc_node(rec_idx);
    if (node == 0) {
        coldtbl_reclaim_one();
        node = alloc_node(rec_idx);
    }
    if (node != 0) {
        s32 lane;
        F5Ptr32 *head_save_p;
        F5Ptr32 *tail_save_p;
        F5Ptr32 saved_head;
        F5Ptr32 saved_tail;
        F5Ptr32 end_p;
        InstRec *rec;

        lane = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
        if (head_idx_p != 0 && (((void *)g_dl_lane_head_ptr_slots[lane] != &g_dl_parity_chunk_heads[coldtbl_ptr.dl_parity]) | (force_pin != 0))) {
            u16 slot = instpool_pop();
            tex_instance_chain_entries[slot].next = *head_idx_p;
            *head_idx_p = slot;
            tex_instance_chain_entries[slot].node_idx = (u16)(node - (InstNode *)inst_node_pool_pp);
            node->pinned = 1;
        } else {
            node->pinned = 0;
        }
        node->block_ptr = (F5Ptr32)0;
        {
            s32 l2 = coldtbl_ptr.owner_thread != F5_RUNNING_THREAD();
            head_save_p = (F5Ptr32 *)&g_dl_lane_head_ptr_slots[l2];
            saved_head = *head_save_p;
            tail_save_p = (F5Ptr32 *)&g_dl_lane_tail_ptr_slots[l2];
            saved_tail = *tail_save_p;
            *head_save_p = (F5Ptr32)(u32)&node->block_ptr;
        }
        {
            F5Ptr32 tail_tmp;
            *tail_save_p = (F5Ptr32)(u32)&tail_tmp;
            tex_subdl_cmd_writer(dl_chunk_new(&end_p), rec_idx, mode, &node->tex_state_copy, &end_p);
        }
        node->age = 0;
        node->rec_idx = rec_idx;
        *head_save_p = saved_head;
        *tail_save_p = saved_tail;
        node->mode_bits = mode & 3;
        node->tex_state = tex_state_id_edc;
        node->accum_w_save = dl_tex_blend_mode;
        rec = &((InstRec *)inst_rec_tbl)[rec_idx];
        if (g_coldtbl_tex_notify_ctx_ptr != 0 && (rec->flags & (F5_TEX_FLAG_DYNAMIC | F5_TEX_FLAG_TEX_ANIM))) {
            instance_row_store_and_notify(rec, &F5_PTR(u8, node->block_ptr)[8], node, 0, node->pinned == 1);
        }
    }
    return node;
}

Gfx *dl_instance_material_state_emit(Gfx *pGfxCur, u16 instIdxWord, s32 instKeyBWord, s32 instKeyCWord, F5Ptr32 *ppGfxLimit, u8 stateModeWord) {
    InstNode *inst;

#ifdef PC_PORT
    /* PC_PORT: Reject out-of-bounds instIdxWord (e.g. 0xFFFF) before acquiring the gate and
     * indexing inst_entry_ptrs / inst_rec_tbl. N64 has no MMU protection on KSEG0 reads, whereas
     * x86-64 immediately faults dereferencing unmapped addresses loaded from OOB table slots. */
    if (instIdxWord >= inst_rec_count) {
        return pGfxCur;
    }
#endif
    coldtbl_sync_acquire_gate();
    inst = coldtbl_find_instance(instIdxWord, instKeyBWord, F5_PTR(u16, instKeyCWord), 0);
    if (inst == 0) {
        inst = inst_bucket_insert(instIdxWord, instKeyBWord, F5_PTR(u16, instKeyCWord), 0);
        if (inst == 0) {
            goto done;
        }
    }

    if (stateModeWord == 0) {
        InstRec *rec = &((InstRec *)inst_rec_tbl)[instIdxWord];
        if (pGfxCur >= (Gfx *)*ppGfxLimit) {
            pGfxCur->words.dl_cmd_word = F5_G_CHUNK_LINK;
            pGfxCur->words.dl_arg_word = 0;
            pGfxCur = dl_chunk_new(ppGfxLimit);
        }
        if (rec->flags & F5_TEX_FLAG_TINT) {
            {
                Gfx *_g = pGfxCur++;
                _g->words.dl_cmd_word = F5_G_MW_MODRGBA;
                _g->words.dl_arg_word = (rec->p0 << 24) | (rec->p1 << 16) | (rec->p2 << 8) | F5_TEX_ALPHA_OPAQUE;
            }
            g_dl_modrgba_reset_latch = 1;
        } else if (g_dl_modrgba_reset_latch != 0) {
            {
                Gfx *_g = pGfxCur++;
                _g->words.dl_cmd_word = F5_G_MW_MODRGBA;
                _g->words.dl_arg_word = -1;
            }
            g_dl_modrgba_reset_latch = 0;
        }

        if (g_dl_tex_cur_fmt != rec->fmt) {
            if (pGfxCur >= (Gfx *)*ppGfxLimit) {
                pGfxCur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                pGfxCur->words.dl_arg_word = 0;
                pGfxCur = dl_chunk_new(ppGfxLimit);
            }
            {
                Gfx *_g = pGfxCur++;
                _g->words.dl_cmd_word = (((rec->fmt - 1) & 7) << 11) | F5_G_TEXTURE_ENABLE;
                _g->words.dl_arg_word = 0;
            }
            g_dl_tex_cur_fmt = rec->fmt;
        }

        if (rec->flags & F5_TEX_FLAG_ENV_MAP) {
            if (pGfxCur >= (Gfx *)*ppGfxLimit) {
                pGfxCur->words.dl_cmd_word = F5_G_CHUNK_LINK;
                pGfxCur->words.dl_arg_word = 0;
                pGfxCur = dl_chunk_new(ppGfxLimit);
            }
            {
                Gfx *_g = pGfxCur++;
                _g->words.dl_cmd_word = F5_G_MW_ENVMAP_SCALE;
                _g->words.dl_arg_word = ((s32)((f32)rec->w * g_dl_tex_coord_scale * 32.0f) << 16) |
                         (s32)((f32)rec->h * g_dl_tex_coord_scale * 32.0f);
            }
        }

        if (pGfxCur >= (Gfx *)*ppGfxLimit) {
            pGfxCur->words.dl_cmd_word = F5_G_CHUNK_LINK;
            pGfxCur->words.dl_arg_word = 0;
            pGfxCur = dl_chunk_new(ppGfxLimit);
        }
        {
            Gfx *_g = pGfxCur++;
            _g->words.dl_cmd_word = F5_G_MW_TEXSUBDL;
            _g->words.dl_arg_word = (u32)inst->block_ptr;
        }
    } else {
        Gfx *p = pGfxCur;
        u32 i;
        for (i = 0; i < 2; i++) {
            p = ((Gfx *)dl_cursor_refill_prev_chunk_when_past_end(p, ppGfxLimit)) + 1;
        }
        p->words.dl_arg_word = (u32)inst->block_ptr;
        pGfxCur = p;
    }

    tex_state_id_edc = inst->tex_state;
    dl_tex_blend_mode = inst->accum_w_save;
done:
    coldtbl_sync_release_gate();
    return pGfxCur;
}

void coldtbl_instance_row_flush(u16 *coldSlotPtr) {
    InstRec *instRecPtr;
    ColdTblChainEntry *pChainEntry;
    InstNode *nodeRecNotifyPtr;
    InstNode *nodeRecPtr;

    if (*coldSlotPtr != INVALID_IDX_U16) {
        coldtbl_sync_acquire_gate();
        pChainEntry = &((ColdTblChainEntry *)tex_instance_chain_entries)[*coldSlotPtr];
        do {
            nodeRecPtr = F5_PTR(InstNode, (pChainEntry->node_idx * sizeof(InstNode)) + inst_node_pool_pp);
            nodeRecPtr->pinned--;
            if (nodeRecPtr->pinned == 0) {
                F5_PTR(InstNode, (pChainEntry->node_idx * sizeof(InstNode)) + inst_node_pool_pp)->age = 0;
                nodeRecNotifyPtr = F5_PTR(InstNode, (pChainEntry->node_idx * sizeof(InstNode)) + inst_node_pool_pp);
                instRecPtr = &((InstRec *)inst_rec_tbl)[nodeRecNotifyPtr->rec_idx];
                if ((g_coldtbl_tex_notify_ctx_ptr != 0) && (instRecPtr->flags & (F5_TEX_FLAG_DYNAMIC | F5_TEX_FLAG_TEX_ANIM))) {
                    instance_row_store_and_notify(instRecPtr, 0, (u32)nodeRecNotifyPtr, 1, 1);
                }
            }
            if (pChainEntry->next_idx == INVALID_IDX_U16) {
                break;
            }
            pChainEntry = &((ColdTblChainEntry *)tex_instance_chain_entries)[pChainEntry->next_idx];
        } while (1);
        pChainEntry->next_idx = (u16) inst_rec_tbl_w;
        inst_rec_tbl_w = *coldSlotPtr;
        *coldSlotPtr = INVALID_IDX_U16;
        coldtbl_sync_release_gate();
    }
}

void obj_texture_instance_coldtbl_register(TexRegisterRenderNode *obj) {
    u8 saved_state;
    ColdTblFlaggedTexOwner *flagged_owner;
    ColdTblTexOwner *tex_owner;
    s32 mode;
    u16 tex_idx;
    s32 rec_idx;
    u16 *head_p;

    coldtbl_sync_acquire_gate();
    saved_state = tex_state_id_edc;
    if (!(obj->dl_cmd & F5_OBJ_DL_FLAG_NO_ALT) && g_coldtbl_tex_state_alt_flag != 0) {
        tex_state_id_edc = F5_TEX_STATE_ALT_2CYCLE;
    } else {
        tex_state_id_edc = 1;
    }
    flagged_owner = 0;
    tex_owner = 0;
    mode = 2;
    if (obj->dl_cmd & F5_OBJ_DL_FLAG_SUB_A) {
        tex_owner = F5_PTR(ColdTblTexOwner, obj->owner);
        tex_idx = tex_owner->tex_idx;
    } else if (obj->dl_cmd & F5_OBJ_DL_FLAG_SUB_B) {
        flagged_owner = F5_PTR(ColdTblFlaggedTexOwner, obj->owner);
        tex_idx = flagged_owner->tex_idx;
    }
    rec_idx = ((TexMatSlot *)texmat_table)[tex_idx].inst_idx;
    {
        InstRec *tbl = (InstRec *)inst_rec_tbl;
        InstRec *rec = &tbl[rec_idx];
        if ((rec->flags) & F5_TEX_FLAG_MIP_OR_ZMODE) {
            mode = 3;
        }
    }
    if (tex_owner != 0 || (flagged_owner != 0 && (flagged_owner->flags & 1))) {
        mode |= 8;
    }
    head_p = &obj->inst_head;
    if (coldtbl_find_instance((u16)rec_idx, mode, head_p, 1) == 0) {
        inst_bucket_insert((u16)rec_idx, mode, head_p, 1);
    }
    obj->dl_cmd |= F5_OBJ_DL_FLAG_REG;
    tex_state_id_edc = saved_state;
    coldtbl_sync_release_gate();
}

static __inline__ void instance_row_store_and_notify_inline(InstRec *rec, s32 cachedPtrVal, u32 notifyNode, u32 notifyKind, u8 shouldNotify) {
    if ((F5_PTR_LOAD((&g_coldtbl_tex_notify_ctx_ptr), LatchObj))->msgq != 0) {
        osRecvMesg((F5_PTR_LOAD((&g_coldtbl_tex_notify_ctx_ptr), LatchObj))->msgq, 0, 1);
    }
    if (rec->flags & F5_TEX_FLAG_DYNAMIC) {
        rec->u_name.cached_view.cached_ptr = cachedPtrVal;
    }
    if (shouldNotify != 0 && (rec->flags & F5_TEX_FLAG_TEX_ANIM)) {
        F5_FPTR_GET((F5_PTR_LOAD((&g_coldtbl_tex_notify_ctx_ptr), LatchObj))->cb, LatchObjCb)(notifyNode, notifyKind);
    }
    if ((F5_PTR_LOAD((&g_coldtbl_tex_notify_ctx_ptr), LatchObj))->msgq != 0) {
        osSendMesg((F5_PTR_LOAD((&g_coldtbl_tex_notify_ctx_ptr), LatchObj))->msgq, 0, 0);
    }
}

void obj_texture_instance_coldtbl_unregister(TexRegisterRenderNode *obj, u16 tex_idx) {
    PoolEntry *prev;
    PoolEntry *entry;
    u16 rec_idx;
    InstNode *node;
    u16 *head_p;

    coldtbl_sync_acquire_gate();
    prev = NULL;
    rec_idx = ((TexMatSlot *)texmat_table)[tex_idx].inst_idx;
    head_p = &obj->inst_head;
    entry = &tex_instance_chain_entries[*head_p];
    do {
        node = &((InstNode *)inst_node_pool_pp)[entry->node_idx];
        if (node->rec_idx == rec_idx) {
            node->pinned--;
            if (node->pinned == 0) {
                InstRec *rec;
                node->age = 0;
                rec = &((InstRec *)inst_rec_tbl)[rec_idx];
                if (g_coldtbl_tex_notify_ctx_ptr != 0 && (rec->flags & (F5_TEX_FLAG_DYNAMIC | F5_TEX_FLAG_TEX_ANIM))) {
                    instance_row_store_and_notify_inline(rec, 0, (u32)node, 1, 1);
                }
            }
            if (prev != NULL) {
                prev->next = entry->next;
            } else {
                *head_p = entry->next;
            }
            entry->next = inst_rec_tbl_w;
            inst_rec_tbl_w = (u16)(entry - tex_instance_chain_entries);
            if (*head_p == INVALID_IDX_U16) {
                obj->dl_cmd &= ~F5_OBJ_DL_FLAG_REG;
            }
            break;
        }
        prev = entry;
        if (entry->next == INVALID_IDX_U16) {
            break;
        }
        entry = &tex_instance_chain_entries[entry->next];
    } while (1);
    coldtbl_sync_release_gate();
}

u8 *texture_upload_mip_levels_swizzled(u8 *dst, u32 flags, u32 w, u32 h, u32 levels, F5Ptr32 *src_ptrs, u8 *pal_key) {
    u32 lv;
    u32 y;
    u32 x;
    u32 swiz;
    u16 stride;
    u32 last16 = 0;
    u32 key_s0;
    u8 *src;
    u32 off;

    if (((flags >> 5) & 1) & (levels == 1)) {
        return dst;
    }

    switch (flags & F5_TEX_FMT_MASK) {
    case F5_TEX_FMT_I4:
        if ((s32)flags < 0) {
            stride = (w + 7) & F5_TEX_ALIGN8_MASK;
            for (lv = 0; lv < levels; lv++) {
                src = (u8 *)src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 4;
                    for (x = 0; x < w; x++) {
                        dst[x ^ swiz] = *src++;
                    }
                    for (; (s32)x < stride; x++) {
                        dst[x ^ swiz] = 0;
                    }
                    dst += stride;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 7) & F5_TEX_ALIGN8_MASK;
            }
        } else if (flags & F5_TEX_FLAG_COLOR_KEY) {
            stride = (w + 7) & F5_TEX_ALIGN8_MASK;
            for (lv = 0; lv < levels; lv++) {
                src = (u8 *)src_ptrs[lv];
                key_s0 = pal_key[0] & F5_TEX_NIBBLE_HI_MASK;
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 4;
                    for (x = 0; x < w; x++) {
                        u8 raw = (x & 1) ? ((*src++ & F5_G_TILE_PARAM_MASK) * 16) : (*src & F5_TEX_NIBBLE_HI_MASK);
                        u8 *p;
                        u32 out;
                        last16 = raw;
                        p = &dst[x ^ swiz];
                        out = last16;
                        if (last16 != (u16)key_s0) {
                            out = last16 | F5_G_TILE_PARAM_MASK;
                        }
                        *p = out;
                    }
                    for (; (s32)x < stride; x++) {
                        dst[x ^ swiz] = 0;
                    }
                    dst += stride;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 7) & F5_TEX_ALIGN8_MASK;
            }
        } else {
            stride = (w + F5_TEX_ALIGN16_ROUND) & F5_TEX_ALIGN16_MASK;
            for (lv = 0; lv < levels; lv++) {
                src = (u8 *)src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 4;
                    for (x = 0; x < ((w + 1) >> 1); x++) {
                        dst[x ^ swiz] = *src++;
                    }
                    for (; (s32)x < (u16)(stride >> 1); x++) {
                        dst[x ^ swiz] = 0;
                    }
                    dst += (u16)(stride >> 1);
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + F5_TEX_ALIGN16_ROUND) & F5_TEX_ALIGN16_MASK;
            }
        }
        return dst;

    case F5_TEX_FMT_CI4:
        stride = (w + F5_TEX_ALIGN16_ROUND) & F5_TEX_ALIGN16_MASK;
        for (lv = 0; lv < levels; lv++) {
            src = (u8 *)src_ptrs[lv];
            for (y = 0; y < h; y++) {
                swiz = (y & 1) * 4;
                for (x = 0; x < ((w + 1) >> 1); x++) {
                    dst[x ^ swiz] = *src++;
                }
                for (; (s32)x < (u16)(stride >> 1); x++) {
                    dst[x ^ swiz] = 0;
                }
                dst += (u16)(stride >> 1);
            }
            w >>= 1;
            h >>= 1;
            stride = ((stride >> 1) + F5_TEX_ALIGN16_ROUND) & F5_TEX_ALIGN16_MASK;
        }
        return dst;

    case F5_TEX_FMT_I8:
        if ((s32)flags < 0) {
            stride = (w + 3) & F5_TEX_ALIGN4_MASK;
            for (lv = 0; lv < levels; lv++) {
                src = (u8 *)src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 2;
                    for (x = 0; x < w; x++) {
                        u8 *p = dst + (x ^ swiz) * 2;
                        p[0] = *src++;
                        p[1] = *src++;
                    }
                    for (; (s32)x < stride; x++) {
                        u16 *p = &((u16 *)dst)[x ^ swiz];
                        *p = 0;
                    }
                    dst += stride * 2;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 3) & F5_TEX_ALIGN4_MASK;
            }
        } else if (flags & F5_TEX_FLAG_COLOR_KEY) {
            key_s0 = pal_key[0];
            stride = (w + 3) & F5_TEX_ALIGN4_MASK;
            for (lv = 0; lv < levels; lv++) {
                src = (u8 *)src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 2;
                    for (x = 0; x < w; x++) {
                        u8 *p = dst + (x ^ swiz) * 2;
                        p[0] = *src;
                        p[1] = (key_s0 != *src) ? F5_TEX_ALPHA_OPAQUE : 0;
                        src++;
                    }
                    for (; (s32)x < stride; x++) {
                        u16 *p = &((u16 *)dst)[x ^ swiz];
                        *p = 0;
                    }
                    dst += stride * 2;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 3) & F5_TEX_ALIGN4_MASK;
            }
        } else {
            stride = (w + 7) & F5_TEX_ALIGN8_MASK;
            for (lv = 0; lv < levels; lv++) {
                src = (u8 *)src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 4;
                    for (x = 0; x < w; x++) {
                        dst[x ^ swiz] = *src++;
                    }
                    for (; (s32)x < stride; x++) {
                        dst[x ^ swiz] = src[-1];
                    }
                    dst += stride;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 7) & F5_TEX_ALIGN8_MASK;
            }
        }
        return dst;

    case F5_TEX_FMT_CI8:
        stride = (w + 7) & F5_TEX_ALIGN8_MASK;
        for (lv = 0; lv < levels; lv++) {
            src = (u8 *)src_ptrs[lv];
            for (y = 0; y < h; y++) {
                swiz = (y & 1) * 4;
                for (x = 0; x < w; x++) {
                    dst[x ^ swiz] = *src++;
                }
                for (; (s32)x < stride; x++) {
                    dst[x ^ swiz] = 0;
                }
                dst += stride;
            }
            w >>= 1;
            h >>= 1;
            stride = ((stride >> 1) + 7) & F5_TEX_ALIGN8_MASK;
        }
        return dst;

    case F5_TEX_FMT_RGBA16:
        stride = (w + 3) & F5_TEX_ALIGN4_MASK;
        for (lv = 0; lv < levels; lv++) {
            src = (u8 *)src_ptrs[lv];
            if ((flags & ((u32)1 << 31))) {
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 2;
                    for (x = 0; x < w;) {
                        u16 *p = &((u16 *)dst)[x ^ swiz];
                        u8 b0, b1;
                        u32 val;
                        x++;
                        b0 = src[0];
                        b1 = src[1];
                        src += 2;
                        val = (b0 >> 7) | ((b0 << 9) | (b1 << 1));
                        last16 = F5_BE16(val & F5_TEX_U16_MASK);
                        *p = F5_BE16(val);
                    }
                    for (; (s32)x < stride; x++) {
                        u16 *p = &((u16 *)dst)[x ^ swiz];
                        *p = last16;
                    }
                    dst += stride * 2;
                }
            } else if (flags & F5_TEX_FLAG_COLOR_KEY) {
                u32 tmp_k = ((pal_key[0] << 8) & F5_RGBA5551_R_MASK) | ((pal_key[1] * 8) & F5_RGBA5551_G_MASK);
                s32 key16 = ((pal_key[2] >> 2) & F5_RGBA5551_B_MASK) | tmp_k;
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 2;
                    for (x = 0; x < w;) {
                        u16 *p = &((u16 *)dst)[x ^ swiz];
                        u8 b0, b1;
                        x++;
                        b0 = src[0];
                        b1 = src[1];
                        src += 2;
                        last16 = ((b0 << 9) | (b1 << 1)) & F5_TEX_U16_MASK;
                        *p = F5_BE16(last16 | (last16 != key16));
                    }
                    {
                        {
                            u32 nz = (last16 != key16);
                            last16 = (u16)F5_BE16(last16 | nz);
                        }
                        for (; (s32)x < stride; x++) {
                            u16 *p = &((u16 *)dst)[x ^ swiz];
                            *p = last16;
                        }
                    }
                    dst += stride * 2;
                }
            } else {
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 2;
                    for (x = 0; x < w;) {
                        u16 *p = &((u16 *)dst)[x ^ swiz];
                        u8 b0, b1;
                        u32 val;
                        x++;
                        b0 = src[0];
                        b1 = src[1];
                        src += 2;
                        val = (b0 << 9) | (b1 << 1) | 1;
                        last16 = F5_BE16(val & F5_TEX_U16_MASK);
                        *p = F5_BE16(val);
                    }
                    for (; (s32)x < stride; x++) {
                        u16 *p = &((u16 *)dst)[x ^ swiz];
                        *p = last16;
                    }
                    dst += stride * 2;
                }
            }
            w >>= 1;
            h >>= 1;
            stride = ((stride >> 1) + 3) & F5_TEX_ALIGN4_MASK;
        }
        return dst;

    case F5_TEX_FMT_RGBA32:
        stride = (w + 3) & F5_TEX_ALIGN4_MASK;
        for (lv = 0; lv < levels; lv++) {
            src = (u8 *)src_ptrs[lv];
            if ((flags & ((u32)1 << 31))) {
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 2;
                    for (x = 0; x < w; x++) {
                        u8 b0;
                        u8 *p;
                        off = (x ^ swiz) * 4;
                        b0 = *src++;
                        p = dst + off;
                        p[0] = b0;
                        p[1] = *src++;
                        p[2] = *src++;
                        p += 3;
                        *p = *src++;
                    }
                    for (; (s32)x < stride; x++) {
                        u32 *p = (u32 *)(dst + (x ^ swiz) * 4);
                        *p = 0;
                    }
                    dst += stride * 4;
                }
            } else if (flags & F5_TEX_FLAG_COLOR_KEY) {
                u8 k0;
                u8 k2;
                key_s0 = pal_key[1];
                k0 = pal_key[0];
                k2 = pal_key[2];
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 2;
                    for (x = 0; x < w; x++) {
                        u8 b0;
                        u8 *p;
                        off = (x ^ swiz) * 4;
                        b0 = *src++;
                        p = dst + off;
                        p[0] = b0;
                        p[1] = *src++;
                        p[2] = *src++;
                        p += 3;
                        *p = (src[0] == k0 && src[1] == key_s0 && src[2] == k2) ? 0 : 0xFF;
                    }
                    for (; (s32)x < stride; x++) {
                        u32 *p = (u32 *)(dst + (x ^ swiz) * 4);
                        *p = 0;
                    }
                    dst += stride * 4;
                }
            } else {
                for (y = 0; y < h; y++) {
                    swiz = (y & 1) * 2;
                    for (x = 0; x < w; x++) {
                        u8 b0;
                        u8 *p;
                        off = (x ^ swiz) * 4;
                        b0 = *src++;
                        p = dst + off;
                        p[0] = b0;
                        p[1] = *src++;
                        p[2] = *src++;
                        p += 3;
                        *p = 0xFF;
                    }
                    for (; (s32)x < stride; x++) {
                        u32 *p = (u32 *)(dst + (x ^ swiz) * 4);
                        *p = F5_BE_BYTES32(0xFF);
                    }
                    dst += stride * 4;
                }
            }
            w >>= 1;
            h >>= 1;
            stride = ((stride >> 1) + 3) & F5_TEX_ALIGN4_MASK;
        }
        return dst;
    }

    return dst;
}

void coldtbl_init(u16 n_recs, u16 n_pals, u32 n_nodes) {
    s32 i;
    inst_rec_count = n_recs;
    palette_entry_count_h = n_pals;
    inst_rec_tbl = (u32)heap_alloc(inst_rec_count * sizeof(InstRec), 0);
    palette_table = (F5Ptr32)(u32)heap_alloc(palette_entry_count_h * 4, 0);
    inst_entry_ptrs = (u32)heap_alloc(inst_rec_count * 4, 0);
    mem_zero_dcache((InstRec *)inst_rec_tbl, inst_rec_count * sizeof(InstRec));
    mem_zero_dcache((u32 *)palette_table, palette_entry_count_h * 4);
    for (i = 0; i < (s32)inst_rec_count; i++) {
        ((InstRec *)inst_rec_tbl)[i].flags = INVALID_HANDLE_U32;
    }
    palette_entry_count = 0;
    inst_rec_alloc_cursor = 0;
    texel_rewind_cur = coldtbl_ptr.texel_base;
    ci_palette_rewind_cur = coldtbl_ptr.pal_base;
    free_list_pair_push(n_nodes);
}

static __inline__ u16 alloc_pal(u32 paletteWord, u32 texFormatWord, u8 *pPaletteBuf) {
    if (!(paletteWord & F5_PAL_PTR_SEG_MASK)) {
        return (u16)paletteWord;
    }
    {
        s32 n_entries;
        u16 p;
        if ((texFormatWord & F5_TEX_FMT_MASK) == 0) {
            n_entries = F5_PAL_CI4_ENTRIES;
        } else if ((texFormatWord & F5_TEX_FMT_MASK) == 1) {
            n_entries = F5_PAL_CI8_ENTRIES;
        } else {
            return INVALID_IDX_U16;
        }
        p = palette_entry_count++;
        if (texFormatWord & F5_TEX_FLAG_NO_PAL_LOAD) {
            return p;
        }
        ci_palette_rewind_cur -= (n_entries * 2);
        ((u32 *)palette_table)[p] = ci_palette_rewind_cur;
        texture_rec_fill_from_format(ci_palette_rewind_cur, texFormatWord, paletteWord, n_entries, pPaletteBuf);
        return p;
    }
}

u16 alloc_texture_records(u32 *pTexWordArr, u32 paletteWord, u16 texWidthWord, u16 texHeightWord, u32 texFormatWord, u8 texFmtByteWord, u8 mipLevelsWord, u8 *pPaletteBuf, s8 *pRecNameStr) {
    s32 recIdx;
    u16 idx;
    InstRec *rec;
    u32 off;

    if (!(texFormatWord & F5_TEX_FLAG_NO_DEDUP)) {
        for (recIdx = 0; recIdx < inst_rec_count; recIdx++) {
            if (((InstRec *)inst_rec_tbl)[recIdx].flags != INVALID_HANDLE_U32 && string_compare_max_len_bound(((InstRec *)inst_rec_tbl)[recIdx].u_name.name, pRecNameStr, F5_TEX_NAME_MAX_LEN) == 0) {
                return (u16)recIdx;
            }
        }
    }

    idx = inst_rec_alloc_cursor++;
    rec = &((InstRec *)inst_rec_tbl)[idx];
    rec->fmt = texFmtByteWord;
    rec->flags = texFormatWord;
    rec->w = (u8)texWidthWord;
    rec->h = (u8)texHeightWord;
    rec->aux_off = 0;
    rec->levels = mipLevelsWord;
    record_name_field_copy(rec->u_name.name, pRecNameStr, F5_TEX_NAME_MAX_LEN);
    if (pPaletteBuf != 0) {
        rec->p0 = pPaletteBuf[0];
        rec->p1 = pPaletteBuf[1];
        rec->p2 = pPaletteBuf[2];
    }

    off = texel_rewind_cur;
    if (!(texFormatWord & F5_TEX_FLAG_ALIAS_MAT)) {
        rec->tex_off = off;
        if (!(texFormatWord & F5_TEX_FLAG_DYNAMIC)) {
            off = texture_upload_mip_levels_swizzled(off, texFormatWord, texWidthWord, texHeightWord, texFmtByteWord, pTexWordArr, pPaletteBuf);
            if (texFormatWord & F5_TEX_FLAG_MIP_FMT4) {
                off = texture_upload_mip_levels_swizzled(off, 4, (u32)texWidthWord >> mipLevelsWord, (u32)texHeightWord >> mipLevelsWord, 1, pTexWordArr + 1, 0);
            } else if (texFormatWord & F5_TEX_FLAG_MIP_FMT5) {
                off = texture_upload_mip_levels_swizzled(off, 5, (u32)texWidthWord >> mipLevelsWord, (u32)texHeightWord >> mipLevelsWord, 1, pTexWordArr + 1, 0);
            } else if (texFormatWord & F5_TEX_FLAG_ALPHA_BLEND) {
                off = texture_upload_mip_levels_swizzled(off, texFormatWord, (u32)texWidthWord >> mipLevelsWord, (u32)texHeightWord >> mipLevelsWord, 1, pTexWordArr + 1, 0);
            }
            off = (off + F5_TEX_ALIGN16_ROUND) & ~F5_TEX_ALIGN16_ROUND;
        }
        texel_rewind_cur = off;
        rec->pal_id = alloc_pal(paletteWord, texFormatWord, pPaletteBuf);
    } else {
        u16 mid = ((TexMatSlot *)texmat_table)[*pTexWordArr].inst_idx;
        rec->tex_off = ((InstRec *)inst_rec_tbl)[mid].tex_off;
        rec->pal_id = ((InstRec *)inst_rec_tbl)[mid].pal_id;
    }
    return idx;
}

#define DL_CHECK_END(cur, wm) \
    if ((cur) >= (Gfx *)*(wm)) { \
        (cur)->words.dl_cmd_word = F5_G_CHUNK_LINK; \
        (cur)->words.dl_arg_word = 0; \
        (cur) = dl_chunk_new((wm)); \
    }
#define EMIT_GFX(cur, hi, lo) \
    { \
        Gfx *_g = (cur)++; \
        _g->words.dl_cmd_word = (hi); \
        _g->words.dl_arg_word = (lo); \
    }
Gfx *tex_subdl_cmd_writer(Gfx *cur, u16 rec_idx, s32 mode, u8 *out_state, F5Ptr32 *wm) {
    u16 timgAddrOutWord = 0;
    InstRec *rec = &((InstRec *)inst_rec_tbl)[rec_idx];
    u32 texOffWord = rec->tex_off;
    u32 tbl_idx;
    u8 st;

    cur = tex_subdl_emitter(cur, rec, 0, 0, 1, &timgAddrOutWord, &texOffWord, wm);
    if (rec->flags & (F5_TEX_FLAG_ALPHA_BLEND | F5_TEX_FLAG_MIP_FMT4 | F5_TEX_FLAG_MIP_FMT5)) {
        cur = tex_subdl_emitter(cur, rec, rec->levels, 1, 0, &timgAddrOutWord, &texOffWord, wm);
    }
    DL_CHECK_END(cur, wm);
    EMIT_GFX(cur, F5_G_OTHERMODE_TEXLOD, ((rec->flags & F5_TEX_FLAG_LOD_FILT) != 0) << 16);
    DL_CHECK_END(cur, wm);
    if (rec->flags & F5_TEX_FLAG_TRILINEAR) {
        cur->words.dl_cmd_word = F5_G_OTHERMODE_DETAIL;
        cur->words.dl_arg_word = F5_G_TD_DETAIL;
    } else if (rec->flags & F5_TEX_FLAG_POINT_FILT) {
        cur->words.dl_cmd_word = F5_G_OTHERMODE_DETAIL;
        cur->words.dl_arg_word = F5_G_TD_SHARPEN;
    } else {
        cur->words.dl_cmd_word = F5_G_OTHERMODE_DETAIL;
        cur->words.dl_arg_word = 0;
    }
    cur++;
    tbl_idx = ((rec->flags & F5_TEX_FLAG_LOD_TRILIN) != 0) * 4;
    if (rec->flags & F5_TEX_FLAG_ZMODE_DECAL) {
        tbl_idx = (tbl_idx | 2) & F5_TEX_U16_MASK;
    }
    if (rec->flags & F5_TEX_FLAG_ALPHA_BLEND) {
        tbl_idx |= F5_TEX_TBL_FLAG_ABLEND;
    }
    if (rec->flags & (F5_TEX_FLAG_MIP_FMT4 | F5_TEX_FLAG_MIP_FMT5)) {
        tbl_idx |= F5_TEX_TBL_FLAG_MIP_DUAL;
    }
    if (mode & 1) {
        tbl_idx |= 1;
    }
    if (mode & 2) {
        tbl_idx |= F5_TEX_TBL_FLAG_MODE2;
    }
    DL_CHECK_END(cur, wm);
    if (rec->flags & F5_TEX_FLAG_ALPHA_KEY) {
        if (tbl_idx & 1) {
            EMIT_GFX(cur, F5_G_OTHERMODE_ALPHA, 0);
            dl_tex_blend_mode = 0;
            tbl_idx |= 2;
        } else {
            u32 lo;
            EMIT_GFX(cur, F5_G_OTHERMODE_ALPHA, 1);
            dl_tex_blend_mode = 1;
            tbl_idx |= F5_TEX_TBL_FLAG_ACUT;
            DL_CHECK_END(cur, wm);
            lo = (rec->flags & F5_TEX_FLAG_ALPHA_CUT) ? F5_TEX_ALPHA_CUT_THRESH : F5_TEX_ALPHA_DEF_THRESH;
            EMIT_GFX(cur, G_SETBLENDCOLOR, lo);
        }
    } else {
        EMIT_GFX(cur, F5_G_OTHERMODE_ALPHA, 0);
        dl_tex_blend_mode = 0;
    }
    st = tex_subdl_cmd_writer_table[tbl_idx & F5_TEX_TBL_IDX_MASK];
    *out_state = st;
    if (!(tex_state_id_edc & F5_TEX_STATE_ALT_BIT)) {
        tex_state_id_edc = st;
        if ((st & F5_TEX_STATE_MODE_MASK) != 2) {
            if (rec->flags & F5_TEX_FLAG_ALPHA_BLEND) {
                tbl_idx |= F5_TEX_TBL_FLAG_2CYCLE;
            }
            if (rec->flags & (F5_TEX_FLAG_ALPHA_BLEND | F5_TEX_FLAG_MIP_FMT4 | F5_TEX_FLAG_MIP_FMT5)) {
                tex_state_id_edc = 2;
                *out_state = 2;
            }
        }
    } else {
        tbl_idx |= F5_TEX_TBL_FLAG_2CYCLE;
    }
    DL_CHECK_END(cur, wm);
    if ((rec->flags & (F5_TEX_FLAG_FOG_ENABLE | F5_TEX_FLAG_TEX_ANIM)) == F5_TEX_FLAG_FOG_ENABLE) {
        EMIT_GFX(cur, F5_G_SETCOMBINE_FOG_HI, F5_G_SETCOMBINE_FOG_LO);
    } else {
        cur->words = pair_table[tbl_idx].words;
        cur++;
    }
    if (rec->flags & F5_TEX_FLAG_FOG_ENABLE) {
        cur->words.dl_cmd_word = G_MOVEMEM;
        cur->words.dl_arg_word = 0;
    } else {
        cur->words.dl_cmd_word = G_ENDDL;
        cur->words.dl_arg_word = INVALID_HANDLE_U32;
    }
    return cur;
}

s32 tex_desc_relay(u32 texRecordKindWord, u32 texDescWord) {
    ColdTblState *pState = &coldtbl_ptr;
    s32 seq = (u16) pState->tex_rec_seq++;
    tex_record_alloc_gate(seq, texRecordKindWord, texDescWord);
    return seq;
}

s32 get_palette_texel_cursor_gap(void) {
    return ci_palette_rewind_cur - texel_rewind_cur;
}

void texmat_inst_palette_fill_from_format(u16 texmatIdx, s32 srcPixels, s32 pixelCount) {
    u16 palId;
    TexMatSlot *texmatEntryPtr;
    InstRec *instRecPtr;

    texmatEntryPtr = F5_PTR(TexMatSlot, ((texmatIdx & F5_TEX_U16_MASK) * sizeof(TexMatSlot)) + texmat_table);
    if (texmatEntryPtr->flags & 1) {
        instRecPtr = &((InstRec *)inst_rec_tbl)[texmatEntryPtr->inst_idx];
        palId = instRecPtr->pal_id;
        if (palId != INVALID_IDX_U16) {
            texture_rec_fill_from_format(((u16 *)((u32 *)palette_table)[palId]), (s32)instRecPtr->flags, F5_PTR(u8, srcPixels), (s32) (s16) pixelCount, 0);
        }
    }
}

void texmat_link_consumer_a(u32 rec_key, u32 stored_val)
{
    u16 inst_idx = ((TexMatSlot *)texmat_table)[rec_key & F5_TEX_U16_MASK].inst_idx;
    ((InstRec *)inst_rec_tbl)[inst_idx].tex_off = stored_val;
    return;
}

u32 texmat_get_palette_addr(u32 texmatIndexWord) {
    TexMatSlot *texmatRecPtr;
    InstRec *instRecPtr;
    u16 paletteIndexWord;

    texmatRecPtr = F5_PTR(TexMatSlot, ((texmatIndexWord & F5_TEX_U16_MASK) * sizeof(TexMatSlot)) + texmat_table);
    if (texmatRecPtr->flags & 1) {
        instRecPtr = &((InstRec *)inst_rec_tbl)[texmatRecPtr->inst_idx];
        paletteIndexWord = instRecPtr->pal_id;
        if (paletteIndexWord != INVALID_IDX_U16) {
            return ((u32 *)palette_table)[paletteIndexWord];
        }
    }
    return 0;
}

s32 texture_mip_chain_upload_with_extra_level(s32 dst, u32 flags, u32 w, u32 h, u32 levels, s32 levelShift, F5Ptr32 *srcPtrs, void *palKey) {
    dst = (s32)texture_upload_mip_levels_swizzled(F5_PTR(u8, dst), flags, w, h, levels, srcPtrs, palKey);
    if (flags & F5_TEX_FLAG_MIP_FMT4) {
        dst = texture_upload_mip_levels_swizzled(((u32)dst), F5_TEX_FMT_I4, w >> levelShift, h >> levelShift, 1, srcPtrs + 1, 0);
    } else if (flags & F5_TEX_FLAG_MIP_FMT5) {
        dst = texture_upload_mip_levels_swizzled(((u32)dst), F5_TEX_FMT_I8, w >> levelShift, h >> levelShift, 1, srcPtrs + 1, 0);
    } else if (flags & F5_TEX_FLAG_ALPHA_BLEND) {
        dst = texture_upload_mip_levels_swizzled(((u32)dst), flags, w >> levelShift, h >> levelShift, 1, srcPtrs + 1, 0);
    }
    return dst;
}

int dl_advance_cursor_by_count_refilling(int dlCursor,u32 dlEndPtr,u32 stepCount)

{
  u32 stepIdx;
  
  stepIdx = 0;
  if (stepCount != 0) {
    do {
      dlCursor = dl_cursor_refill_prev_chunk_when_past_end(dlCursor,dlEndPtr);
      dlCursor = dlCursor + 8;
      stepIdx = stepIdx + 1;
    } while (stepIdx < stepCount);
  }
  return dlCursor;
}

u32 dl_cursor_refill_prev_chunk_when_past_end(u32 dlCursor, u32 *dlEndPtr) {
    DisplayListChunk *nextChunk;

    if (*dlEndPtr <= dlCursor) {
        nextChunk = F5_PTR(DisplayListChunk, ((DisplayListChunk *)(*dlEndPtr) - 1)->next);
        dlCursor = (u32)nextChunk->cmds;
        *dlEndPtr = (u32)(nextChunk + 1);
    }
    return dlCursor;
}

void instance_notify_ctx_ptr_store(u32 ctxWord)

{
  g_coldtbl_tex_notify_ctx_ptr = ctxWord;
  return;
}

void coldtbl_instance_flush_and_clear_obj_flag(HobNode *objRec)
{
    coldtbl_sync_acquire_gate();
    coldtbl_instance_row_flush((u16 *)&objRec->u2c.slot.inst_slot_idx);
    objRec->flags &= F5_OBJ_DL_FLAG_REG_CLR;
    coldtbl_sync_release_gate();
}

void obj_texture_instance_coldtbl_register_slot(TexRegisterRenderNode *obj, u16 tex_idx, s32 mode) {
    u8 saved_state;
    s32 rec_idx;
    u16 *head_p;

    coldtbl_sync_acquire_gate();
    rec_idx = ((TexMatSlot *)texmat_table)[tex_idx].inst_idx;
    saved_state = tex_state_id_edc;
    if (!(obj->dl_cmd & F5_OBJ_DL_FLAG_NO_ALT) && g_coldtbl_tex_state_alt_flag != 0) {
        tex_state_id_edc = F5_TEX_STATE_ALT_2CYCLE;
    } else {
        tex_state_id_edc = 1;
    }
    head_p = &obj->inst_head;
    if (coldtbl_find_instance((u16)rec_idx, mode, head_p, 1) == 0) {
        inst_bucket_insert((u16)rec_idx, mode, head_p, 1);
    }
    obj->dl_cmd |= F5_OBJ_DL_FLAG_REG;
    tex_state_id_edc = saved_state;
    coldtbl_sync_release_gate();
}

void tex_record_alloc_gate(s32 texmatIndex, TexMatSlot *texRecordOut, TexDesc *texDesc) {
    TexMatSlot *texmatEntry;

    if (texDesc != NULL) {
        texRecordOut->inst_idx = alloc_texture_records(texDesc, texDesc->palette, texDesc->tile_w, texDesc->tile_h, texDesc->flags, (s32)(u8)texDesc->mips, (s32)texDesc->fmt, &texDesc->color, texDesc->name_ptr);
        texRecordOut->flags |= 1;
    }
    texmatEntry = F5_PTR(TexMatSlot, (u32)(texmatIndex * (s32)sizeof(TexMatSlot)) + texmat_table);
    texmatEntry->flags = (u16)(texRecordOut->flags | 2);
    texmatEntry->inst_idx = texRecordOut->inst_idx;
}

void inst_rec_pool_free_list_build(void) {
    u32 i;
    inst_rec_tbl_w = 0;
    for (i = 1; i < F5_INST_CHAIN_POOL_CAP; i++) {
        tex_instance_chain_entries[i - 1].next = i;
    }
    tex_instance_chain_entries[i - 1].next = INVALID_IDX_U16;
}

u16 instpool_pop(void) {
    u16 poppedIndexWord;

    poppedIndexWord = inst_rec_tbl_w;
    inst_rec_tbl_w = tex_instance_chain_entries[poppedIndexWord].next;
    return poppedIndexWord;
}

void instance_row_store_and_notify(InstRec *rec, s32 cachedPtrVal, u32 notifyNode, u32 notifyKind, u8 shouldNotify) {
    if ((F5_PTR_LOAD((&g_coldtbl_tex_notify_ctx_ptr), LatchObj))->msgq != 0) {
        osRecvMesg((F5_PTR_LOAD((&g_coldtbl_tex_notify_ctx_ptr), LatchObj))->msgq, 0, 1);
    }
    if (rec->flags & F5_TEX_FLAG_DYNAMIC) {
        rec->u_name.cached_view.cached_ptr = cachedPtrVal;
    }
    if (shouldNotify != 0 && (rec->flags & F5_TEX_FLAG_TEX_ANIM)) {
        F5_FPTR_GET((F5_PTR_LOAD((&g_coldtbl_tex_notify_ctx_ptr), LatchObj))->cb, LatchObjCb)(notifyNode, notifyKind);
    }
    if ((F5_PTR_LOAD((&g_coldtbl_tex_notify_ctx_ptr), LatchObj))->msgq != 0) {
        osSendMesg((F5_PTR_LOAD((&g_coldtbl_tex_notify_ctx_ptr), LatchObj))->msgq, 0, 0);
    }
}

void coldtbl_age_pump(void) {
    u16 entryAgeVal;
    u32 recIdx;
    InstNode *nextEntryPtr;
    InstNode *pNode;

    coldtbl_sync_acquire_gate();
    recIdx = 0;
    if (inst_rec_count != 0) {
        do {
            pNode = F5_PTR(InstNode, ((F5Ptr32 *)inst_entry_ptrs)[recIdx]);
            if (pNode != NULL) {
                do {
                    nextEntryPtr = F5_PTR(InstNode, pNode->next);
                    if (pNode->pinned == 0) {
                        entryAgeVal = pNode->age;
                        if (entryAgeVal < F5_COLDTBL_MAX_AGE) {
                            pNode->age = (u16) (entryAgeVal + 1);
                        } else {
                            coldtbl_evict_unlink(pNode);
                        }
                    }
                    pNode = nextEntryPtr;
                } while (pNode != NULL);
            }
            recIdx += 1;
        } while (recIdx < (u16) inst_rec_count);
    }
    coldtbl_sync_release_gate();
}

s32 inst_node_has_tex_state_for_mode(u16 rec_idx, s32 mode) {
    InstNode *cur = (InstNode *)((F5Ptr32 *)inst_entry_ptrs)[rec_idx];
    while (cur != 0) {
        if (cur->mode_bits == (mode & 3)) {
            u8 st = cur->tex_state;
            if (((st & F5_TEX_STATE_MODE_MASK) == 2 && (tex_state_id_edc & F5_TEX_STATE_ALT_BIT)) ||
                (st == cur->tex_state_copy && !(tex_state_id_edc & F5_TEX_STATE_ALT_BIT))) {
                return 1;
            }
        }
        cur = F5_PTR(struct InstNode, cur->next);
    }
    return 0;
}

InstNode *inst_node_alloc_from_freelist_link_at_head(u16 slotIndexValue) {
    InstNode *freelistNext;
    InstNode *freelistNode;
    InstNode *entry;

    freelistNode = (InstNode *)inst_node_freelist_pp;
    if (freelistNode != NULL) {
        freelistNext = F5_PTR(InstNode, freelistNode->next);
        inst_node_freelist_pp = (u32)freelistNext;
        if (freelistNext != NULL) {
            freelistNext->prev = 0;
        }
        entry = F5_PTR(InstNode, ((F5Ptr32 *)inst_entry_ptrs)[slotIndexValue]);
        freelistNode->next = (u32)entry;
        if (entry != NULL) {
            entry->prev = (u32)freelistNode;
        }
        ((F5Ptr32 *)inst_entry_ptrs)[slotIndexValue] = (F5Ptr32)(u32)freelistNode;
    }
    return freelistNode;
}

void coldtbl_evict_unlink(InstNode *node) {
    InstRec *rec = &((InstRec *)inst_rec_tbl)[node->rec_idx];
    if (rec->flags & F5_TEX_FLAG_DYNAMIC) {
        rec->u_name.cached_view.cached_ptr = 0;
    }
    free_list_pair_unlink(F5_PTR(void, node->block_ptr), rec);
    if (node->prev != 0) {
        F5_PTR(struct InstNode, node->prev)->next = node->next;
    } else {
        ((F5Ptr32 *)inst_entry_ptrs)[node->rec_idx] = (F5Ptr32)(u32)node->next;
    }
    if (node->next != 0) {
        F5_PTR(struct InstNode, node->next)->prev = node->prev;
    }
    node->next = (InstNode *)inst_node_freelist_pp;
    if (inst_node_freelist_pp != 0) {
        ((InstNode *)inst_node_freelist_pp)->prev = (u32)node;
    }
    node->prev = 0;
    inst_node_freelist_pp = (u32)(node);
}
