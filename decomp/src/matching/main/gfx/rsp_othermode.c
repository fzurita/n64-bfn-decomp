#include "f5_gbi.h"
/* MATCHING TIER-1 GROUP TU (2 fns): rsp_othermode_cond_write + rsp_othermode_state_write
   union 0x400196f0..0x40019ba8 (1208 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_main_types.h"

/* --- member 0 (head): rsp_othermode_cond_write --- */

typedef struct RspDlCmd {
    u32 dl_cmd_word;
    u32 dl_arg_word;
} RspDlCmd;

extern ColdTblState coldtbl_ptr;
extern u8 dl_tex_blend_mode;
extern u8 tex_state_id_edc;
extern RspDlCmd rsp_othermode_template_words_a[];
extern RspDlCmd rsp_othermode_template_words_b[];

extern void * dl_chunk_new(void *);

/* Object / render-mode flags & emit option bits */
#define F5_RM_FLAG_FORCE_XLU     0x00004000
#define F5_OBJ_FLAG_NO_FOG       0x00010000
#define F5_RM_FLAG_LAYER_FILTER  0x00020000
#define F5_RM_FLAG_LAYER_BLEND   0x00040000

#define F5_EMIT_OPT_NO_FOG_BLEND 0x02
#define F5_EMIT_OPT_BLEND_MASK   0x0A

#define F5_TEX_STATE_MODE_MASK   0x7F
#define F5_TEX_STATE_2CYCLE      2

/* Othermode template table index bits (64-entry LUT) */
#define F5_OM_IDX_FILTER         0x01
#define F5_OM_IDX_BLEND          0x02
#define F5_OM_IDX_EMIT_MODE      0x04
#define F5_OM_IDX_FOG            0x08
#define F5_OM_IDX_2CYCLE         0x10
#define F5_OM_IDX_2CYCLE_FOG     (F5_OM_IDX_2CYCLE | F5_OM_IDX_FOG)
#define F5_OM_IDX_AA             0x20

/* N64 RDP OtherMode L / H bit masks and presets */
#define RDP_RM_Z_UPD             0x00000020U
#define RDP_RM_IM_RD             0x00000040U
#define RDP_RM_CLR_CVG_SAVE      0x00000380U
#define RDP_RM_ALPHA_CVG_SEL     0x00002000U
#define RDP_RM_BL_M1B1_FOG       0x01000000U
#define RDP_RM_BL_M1B1_MASK      0xFCFFFFFFU
#define RDP_RM_ALL_BITS          0xFFFFFFFFU
#define RDP_CYC_1CYCLE           0U
#define RDP_CYC_2CYCLE           0x00100000U
#define F5_RM_XLU_1CYC           0x00504E50U
#define F5_RM_FOG_XLU_2CYC       0xC8104E50U
#define F5_G_OTHERMODE_L_MAIN    F5_GBI_CMD(G_SETOTHERMODE_L, 0x04001CU)
#define F5_G_OTHERMODE_L_ALT     F5_GBI_CMD(G_SETOTHERMODE_L, 0x84001CU)

#define DL_CHECK_END(cur, wm) \
    if ((cur) >= (RspDlCmd *)*(wm)) { \
        (cur)->dl_cmd_word = F5_G_CHUNK_LINK; \
        (cur)->dl_arg_word = 0; \
        (cur) = (RspDlCmd *)dl_chunk_new((wm)); \
    }

#define EMIT_GFX(cur, hi, lo) \
    { \
        RspDlCmd *_g = (cur)++; \
        _g->dl_cmd_word = (hi); \
        _g->dl_arg_word = (lo); \
    }

RspDlCmd *rsp_othermode_cond_write(RspDlCmd *cur, u32 flags, u32 mode, F5Ptr32 *wm) {
    u32 idx = 0;
    u32 mask;
    u32 w0, w4, c_w0, c_w1;
    if (!(flags & F5_OBJ_FLAG_NO_FOG)) {
        idx = (coldtbl_ptr.alt_othermode_en != 0) * F5_OM_IDX_FOG;
    }
    mask = (dl_tex_blend_mode != 0) ? ~RDP_RM_ALPHA_CVG_SEL : RDP_RM_ALL_BITS;
    if ((mode & F5_EMIT_OPT_BLEND_MASK) == F5_EMIT_OPT_NO_FOG_BLEND) {
        idx |= F5_OM_IDX_EMIT_MODE;
    }
    if (coldtbl_ptr.othermode_state != 0) {
        idx |= F5_OM_IDX_AA;
        if (coldtbl_ptr.othermode_state == 2) {
            mask &= ~RDP_RM_IM_RD;
        }
    }
    if (flags & F5_RM_FLAG_LAYER_FILTER) {
        idx |= F5_OM_IDX_FILTER;
    }
    if (flags & F5_RM_FLAG_LAYER_BLEND) {
        idx |= F5_OM_IDX_BLEND;
    }
    DL_CHECK_END(cur, wm);
    if ((tex_state_id_edc & F5_TEX_STATE_MODE_MASK) == F5_TEX_STATE_2CYCLE) {
        EMIT_GFX(cur, F5_G_OTHERMODE_CYCLE, RDP_CYC_2CYCLE);
        if (!(flags & F5_OBJ_FLAG_NO_FOG) && coldtbl_ptr.alt_othermode_en != 0) {
            idx |= F5_OM_IDX_2CYCLE_FOG;
        } else {
            idx |= F5_OM_IDX_2CYCLE;
        }
    } else {
        EMIT_GFX(cur, F5_G_OTHERMODE_CYCLE, RDP_CYC_1CYCLE);
    }
    if ((cur + 1) >= (RspDlCmd *)*wm) {
        cur->dl_cmd_word = F5_G_CHUNK_LINK;
        cur->dl_arg_word = 0;
        cur = (RspDlCmd *)dl_chunk_new(wm);
    }
    w4 = (rsp_othermode_template_words_b[idx].dl_arg_word & mask) | (rsp_othermode_template_words_a[idx].dl_arg_word & RDP_RM_Z_UPD);
    if (coldtbl_ptr.alt_othermode_en != 0 && !(mode & F5_EMIT_OPT_NO_FOG_BLEND)) {
        w0 = rsp_othermode_template_words_a[idx].dl_cmd_word & mask;
        w4 = (w4 & RDP_RM_BL_M1B1_MASK) | RDP_RM_BL_M1B1_FOG;
    } else {
        w0 = (rsp_othermode_template_words_b[idx].dl_cmd_word & mask) | (rsp_othermode_template_words_a[idx].dl_cmd_word & RDP_RM_Z_UPD);
    }
    c_w0 = rsp_othermode_template_words_a[idx].dl_cmd_word & mask;
    c_w1 = rsp_othermode_template_words_a[idx].dl_arg_word & mask;
    if (coldtbl_ptr.othermode_state == 1 && dl_tex_blend_mode != 0) {
        c_w0 |= RDP_RM_CLR_CVG_SAVE;
        c_w1 |= RDP_RM_CLR_CVG_SAVE;
    }
    cur[1].dl_cmd_word = F5_G_OTHERMODE_L_MAIN;
    cur[1].dl_arg_word = c_w0 | c_w1;
    cur[0].dl_cmd_word = F5_G_OTHERMODE_L_ALT;
    cur[0].dl_arg_word = w0 | w4;
    return cur + 2;
}

/* --- member 1: rsp_othermode_state_write --- */


RspDlCmd *rsp_othermode_state_write(RspDlCmd *cur, u32 flags, u32 mode, F5Ptr32 *wm) {
    u32 idx = 0;
    if (!(flags & F5_OBJ_FLAG_NO_FOG)) {
        idx = (coldtbl_ptr.alt_othermode_en != 0) * F5_OM_IDX_FOG;
    }
    if ((mode & F5_EMIT_OPT_BLEND_MASK) == F5_EMIT_OPT_NO_FOG_BLEND) {
        idx |= F5_OM_IDX_EMIT_MODE;
    }
    if (coldtbl_ptr.othermode_state != 0) {
        idx |= F5_OM_IDX_AA;
    }
    if (flags & F5_RM_FLAG_LAYER_FILTER) {
        idx |= F5_OM_IDX_FILTER;
    }
    if (flags & F5_RM_FLAG_LAYER_BLEND) {
        idx |= F5_OM_IDX_BLEND;
    }
    DL_CHECK_END(cur, wm);
    if ((tex_state_id_edc & F5_TEX_STATE_MODE_MASK) == F5_TEX_STATE_2CYCLE) {
        EMIT_GFX(cur, F5_G_OTHERMODE_CYCLE, RDP_CYC_2CYCLE);
        if (!(flags & F5_OBJ_FLAG_NO_FOG) && coldtbl_ptr.alt_othermode_en != 0) {
            idx |= F5_OM_IDX_2CYCLE_FOG;
        } else {
            idx |= F5_OM_IDX_2CYCLE;
        }
    } else {
        EMIT_GFX(cur, F5_G_OTHERMODE_CYCLE, RDP_CYC_1CYCLE);
    }
    DL_CHECK_END(cur, wm);
    if (flags & F5_RM_FLAG_FORCE_XLU) {
        if (!(flags & F5_OBJ_FLAG_NO_FOG) && coldtbl_ptr.alt_othermode_en != 0) {
            EMIT_GFX(cur, F5_G_OTHERMODE_RENDER, F5_RM_FOG_XLU_2CYC);
        } else {
            EMIT_GFX(cur, F5_G_OTHERMODE_RENDER, F5_RM_XLU_1CYC);
        }
    } else {
        EMIT_GFX(cur, F5_G_OTHERMODE_RENDER, rsp_othermode_template_words_b[idx].dl_cmd_word | rsp_othermode_template_words_b[idx].dl_arg_word);
    }
    return cur;
}
