/* MATCHING TIER-1 GROUP TU (20 fns): hwDaemonThread + hwSpawnDaemon + hwSetAiFrequency + hwInitCaches + hwInitSampleCache + hwAllocSampleBlock + hwInitStreamCache + hwAllocStreamBlock + hwFetchStreamSegments + hwFreeSampleCache + hwTickSampleCache + hwFreeStreamCache + hwFreeVoiceTable + hwWaitRspDone + hwStartSampleDma + hwResetDmaQueue + hwAllocStudioBuf + hwInitStudioRates + hwFreeStudioBuf + hwFreeAllStudios
   union 0x400305b0..0x40031ab8 (5384 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"

/* --- member 0 (head): hwDaemonThread --- */


extern u8 audio_voice_count_is_24_flag;
extern u32 msx_daem_frq;
extern u16 audio_voice_count_h;
extern u32 global_alloc_fptr_w;
extern u32 audio_voice_dma_buffer_ptrs[24];
extern void mem_zero_dcache(void *, s32);
extern void os_writeback_dcache(void *, s32);
extern volatile u8 msx_hw_ai_buf_idx;
extern void osAiSetNextBuffer(void *, s32);
extern u8 msx_daem_mq[];
extern s32 osRecvMesg(void *, void *, s32);
extern u8 msx_hw_ai_paused;

extern SAL_HOOKS_N64 msx_hw_hooks;
extern u8 msx_daem_msg;
extern u8 msx_daem_mq_buf[0x10];
extern u32 audiod_tcb_spbase_w;
extern u8 msx_daem_tcb[0x1C0];
extern void osCreateMesgQueue(void *, void *, s32);
extern void osSetEventMesg(u32, void *, void *);
extern s32 osAiSetFrequency();
extern void osCreateThread(void *, s32, DAEMON_FN_N64, void *, void *, s32);
extern void osStartThread(void *);
extern u16 msx_hw_sample_cache_num;
extern u32 voice_rt_tbl_pp;
extern u8 msx_hw_rsp_done_msgq[];
extern u8 msx_hw_rsp_done_msgq_buf[];
extern volatile u8 msx_hw_rsp_busy;
extern void hwInitSampleCache();
extern void hwInitStreamCache(u16 count);
extern u16 hw_caches_table[];
extern void os_inval_dcache(void *, s32);
extern u32 audio_blk_tbl_pp;
extern u32 audio_blk_buf_pp;
extern u32 audio_node_list_head_pp;
extern u32 audio_node_alloc_cursor_pp;
extern u32 msx_smp_latch;
extern u32 audio_sample_cache_block_ptr;
extern u32 voice_rt_walk_ptr_w;
extern u32 dcache_create_dirty_range(u32, u32);
extern u16 voice_rec_count_h;
extern u32 msx_strm_blk_buf;
extern u32 msx_strm_blk_tbl;
extern u32 ctrl_blk_free_head_pp;
extern u32 ctrl_blk_free_tail_pp;
extern u32 ctrl_blk_alloc_cursor_pp;
extern s32 osYieldThread();
extern s32 msx_hw_hooks_dmaCb;
extern u32 msx_hw_studio_bases[4];
extern f32 hwPitchLookup(s32);
extern u32 msx_hw_studio_sample_pos[4];
extern u32 msx_hw_studio_bufs[4];
extern u32 voice_rate_factor_h;
extern u32 msx_hw_studio_lens[4];
extern void hwYieldWait(void);


/* --- member 16: hwAllocStudioBuf --- */
/* @rodata_f32 0x477fff00=kRodata_hw_studio_object_build_from_input_65535_f32,kHwAllocStudioBuf_PitchScaleMax 0x4f000000=kHwAllocStudioBuf_UintToFloatBias,kRodata_hw_studio_object_build_from_input_two31_f32 */


void hwAllocStudioBuf(u8 idx, STUDIO_IN_N64 *in) {
    if ((void *)msx_hw_studio_bases[idx] != 0) {
        u32 n = (in->dur_ms * msx_daem_frq) / 1000;
        STUDIO_OBJ_N64 *obj;
        u32 i;
        n = (n / 192) * 192 + 192;
        obj = (STUDIO_OBJ_N64 *)((void *(*)(u32, u32))(u32)global_alloc_fptr_w)(0x48, 0);
        obj->buf_base =(u32)( (void *)msx_hw_studio_bases[idx]);
        mem_zero_dcache(F5_PTR(void, obj->buf_base), n * 2);
        os_writeback_dcache(F5_PTR(void, obj->buf_base), n * 2);
        obj->num_samples = n;
        obj->mix_level_q8 = in->mix_level << 8;
        obj->count = in->count;
        for (i = 0; i < in->count; ++i) {
            obj->delays[i] = (((msx_daem_frq * in->delay_ms[i]) / 1000) + 3) & 0xFFFC;
            obj->level_q8[i] = in->level[i] << 8;
        }
        obj->pitch_a = (u32)(hwPitchLookup(in->pitch_a << 16) * 65535.0f);
        obj->pitch_b = (u32)(hwPitchLookup(in->pitch_b << 16) * 65535.0f);
        if (in->coeffs_on == 1) {
            for (i = 0; i < 4; ++i) {
                obj->coeff[i] = in->coeff[i];
            }
        } else {
            obj->coeff[0] = 0;
            obj->coeff[1] = 0;
            obj->coeff[2] = 0;
            obj->coeff[3] = 0x7FFF;
        }
        os_writeback_dcache(obj, 0x48);
        msx_hw_studio_sample_pos[idx] = 0;
        msx_hw_studio_bufs[idx] = (u32)obj;
    }
}

/* --- member 17: hwInitStudioRates --- */
/* musyx: hardware.c (hwInitStudioRates, iso:hwInitStudioRates, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(2)

#pragma pack()


void hwInitStudioRates(u32 mixFrq, u16 *rates) {
  u32 i;
  for (i = 0; i < voice_rate_factor_h; ++i) {
    if (rates[i] != 0) {
      u32 n = (mixFrq * rates[i]) / 1000;
      n = (n / 192) * 192 + 192;
      msx_hw_studio_lens[i] = n;
      msx_hw_studio_bufs[i] = NULL;
      msx_hw_studio_bases[i] = (u32)SAL_MALLOC(msx_hw_hooks, n * 2, 0);
    } else {
      msx_hw_studio_bases[i] = NULL;
    }
  }
}


/* --- member 18: hwFreeStudioBuf --- */
/* musyx: hardware.c (hwFreeStudioBuf, iso:hwFreeStudioBuf, n64_ijim) */


void hwFreeStudioBuf(u8 i) {
  if ((void *)msx_hw_studio_bufs[i] != NULL) {
    hwYieldWait();
    SAL_FREE(msx_hw_hooks, (void *)msx_hw_studio_bufs[i]);
    msx_hw_studio_bufs[i] = NULL;
  }
}


/* --- member 19: hwFreeAllStudios --- */
/* musyx: hardware.c (hwFreeAllStudios, iso:hwFreeAllStudios, n64_ijim) */


void hwFreeAllStudios(void) {
  u8 i;
  for (i = 0; i < voice_rate_factor_h; ++i) {
    if ((void *)msx_hw_studio_bufs[i] != NULL) {
      hwYieldWait();
      SAL_FREE(msx_hw_hooks, (void *)msx_hw_studio_bufs[i]);
      msx_hw_studio_bufs[i] = NULL;
    }
  }
  if ((void **)msx_hw_studio_bases != NULL) {
    SAL_FREE(msx_hw_hooks, (void *)msx_hw_studio_bases);
  }
}

