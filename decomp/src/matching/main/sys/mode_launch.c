/* Merged Pure-C TU: main/sys/mode_launch (7 TUs, profile=gcc2951_w32_o2_r4k_asn64) */
#include "n64_hw.h"
#include "f5_main_ext_types.h"
#include "f5_main_types.h"

typedef struct LevelBufRec1D {
    u32 a;
    u8 b;
    u8 pad[3];
} LevelBufRec1D;

extern s32 dslot_dev_base_w;
extern u8 level_load_inverted_mode_bit11_flag;
extern u32 mode_starter_fptr_pp;
extern u32 boot_type_flag_w;
extern u8 g_overlay_rom_start[];
extern u8 boot_thread_entry_byte_buffer[];
extern u8 mode_flag_first[];
extern u8 mode_last_msg_type[];
extern FbInfo fb0_base_w;
extern const char boot_thread_entry_buffer[];
extern s32 engine_task_roster;
extern u32 scene_bundle_arm_p;
extern u32 scene_seal_handle_p;
extern u8 g_boot_snd_initialized;
extern s32 vi_retrace_event_port;
extern s32 vi_retrace_event_msgq_buf;
extern volatile u8 g_vi_reset_halt_flag;
extern ColdTblState coldtbl_ptr;
extern u32 g_vi_ticks_per_frame;
extern s32 osTvType;
extern s32 g_vi_boot_blank_mode_pal;
extern s32 vi_display_mode_tables;
extern s32 g_vi_boot_blank_mode_mpal;
extern s32 g_boot_os_finalrom_flag;
extern s32 __osExceptionPreamble[4];
extern u64 g_boot_os_clock_rate;
extern s32 vi_period_seed_w;
extern s32 osResetType;
extern u8 osAppNMIBuffer[0x40];
extern s32 ai_done_rsp_msgq;
extern s32 boot_threads_then_yield_thread;
extern s32 boot_threads_then_yield_thread_stack;
extern s32 g_dl_emit_stat_count;
extern s32 boot_threads_then_yield_thread_first;
extern s32 hw_hooks_fn_table;
extern u32 os_running_thread;
extern s32 dl_arena_owner;
extern s32 g_tlb_pager_lru_head;
extern s32 g_tlb_pager_lru_tail;
extern s32 g_tlb_pager_active_pages;
extern s32 g_tlb_pager_miss_count;
extern s32 g_tlb_pager_page_table;
extern s32 level_load_buffers_level_value;
extern s32 g_tlb_pager_pool_page_count;
extern s32 level_load_buffers_mode_value;
extern u8 level_load_buffers_buffer;
extern u8 boot_bss_clear_len[];
extern s32 g_sith_puppet_strafe_right_anim;
extern s32 boot_config_zero_aux_thread;
extern s32 ai_done_rsp_msgq_buf;
extern u8 cast_walk_enable_latch;
extern u8 msx_synthInfo_voiceNum;
extern u8 msx_synthInfo_maxMusic;
extern u8 msx_synthInfo_maxSFX;
extern s32 voice_rate_factor_h;
extern u8 synthIdleWaitActive;
extern unsigned char sndActive;

extern ModeCfg *display_mode_latch_ff_screen_cfg_ptr_getter(s32 mode_idx);
extern s32 exception_vector_install_entry(void);
extern void osMapTLB(s32 index, s32 page_mask, s32 vaddr, s32 even_paddr, s32 odd_paddr, s32 asid);
extern s32 __osPiRawStartDma(s32 direction, u32 devAddr, void *dramAddr, u32 size);
extern u32 osPiGetStatus(void);
extern void heap_region_init_reserve_desc_blocks(s32 descCountWord, void *pPinEntries, void *pHeapRegionStart, s32 pHeapRegionEnd);
extern void engine_task_roster_and_id_counter_zero(void);
extern void spawn_boot_asset_tasks(void);
extern void tv_boot_flag_latch_apply(void);
extern void coldtbl_scene_state_init(void);
extern void vi_mode_apply_with_coldtbl(s16 width, s16 height, u16 h_extra_a, u16 h_extra_b, void *fb_info, s32 pool_end, s32 arena_base, s32 arena_bytes, void *stream_pair_ptr, s32 texel_base, s32 pal_bytes, s32 fb_base, s32 fb_bytes, u32 mode_flags, u8 with_coldtbl, u16 texmat_count, u16 texchan_id, u16 texhash_bytes, u16 emitstat_count_word, u16 xform_count_word, u16 emitstat_count);
extern s32 engine_task_alloc_thunk(u32 queue_count_arg, s32 data_size_arg, u8 alloc_flags, void (*entry_cb)(void), const char *name);
extern void engine_task_start(s32 task);
extern s32 queue_sync_acquire_gate(s32);
extern void present_barrier_and_frame_record_drain(void);
extern void snd_exit_if_active();
extern s32 os_disable_interrupts(void);
extern void entry_point_init_pass(void);
extern void os_enable_interrupts(s32);
extern void heap_region_reinit_and_reserve_descs(s32, s32, u32, s32);
extern void vi_mode_reinit_with_coldtbl(s32, s32, u16, u16, FbInfo *, s32, s32, s32, s32 *, s32, s32, s32, s32, u32, u8, u16, u16, u16, u16, u16, u16);
extern void snd_init_ai_freq_variant(s32 frqSlot, u8 voiceCount, u8 musicVoices, u8 sfxVoices, u16 studioCount, s32 hwFlags, s32 rateFactor);
extern void osCreateMesgQueue(s32, s32, s32);
extern void osSetEventMesg(s32, s32, s32);
extern void pad_pak_eeprom_reset_all_channels(void);
extern void osSetTime(u64);
extern s32 vi_ready_slot_fetch(s32 *, s16 *, s16 *);
extern void mem_fill_byte_fast(s32, s32, s32);
extern void osInvalDCache(void);
extern u64 osGetTime(void);
extern void osViSetMode(s32);
extern void osViBlack(u8);
extern void osSpTaskYield(void);
extern s32 __osGetSR(void);
extern void __osSetSR(s32);
extern void __osSetFpcCsr(s32);
extern s32 __osSiRawReadIo(s32, s32 *);
extern s32 __osSiRawWriteIo(s32, s32);
extern void os_writeback_dcache(void *, s32);
extern void osInvalICache(void *, s32);
extern void __osPiRawReadIo(s32, s32 *);
extern void bzero(void *, s32);
extern void osCreateThread(void *, s32, void *, void *, void *, s32);
extern s32 osStartThread();
extern s32 osCreateViManager();
extern s32 osYieldThread();
extern void pad_gate_msgq_init(void);
extern void sndInit(s32 synthHandleSlot, u8 voiceCountArg, u8 musicCountArg, u8 sfxCountArg, u16 aramSizeArg, s32 hwFlagsArg, s32 voiceRateFactorArg);
extern void mem_zero_dcache(s32, s32);
extern s32 boot_bss_clear();
extern void hwInit(s32 *, u16, u16, s32);
extern void dataInitStack(void);
extern void dataInit(void);
extern void seqInit(void);
extern void synthInit(s32);
extern void hwStreamClearVoices(void);
extern void hwInitEx(s32 *, u16, u16, s32);
extern int hwExit();
extern void debug_font_init(void);
s32 fb_mode_cursor_reserve(u32 *pOutAvailPair, u32 *pOutAvail, s16 fbWidth, s16 fbHeight, u8 extraFbFlag);
void mode_starter_task_entry_sndinit_dispatch(s32 starterArg);
void level_load_buffers_zero_init(ModeCfg *modeCfgPtr);
void tlb_pager_page_table_init(LevelBufRec1D *p, u32 count);
void boot_threads_spawn_then_yield_loop(void);
void vi_retrace_boot_gate_release_thread_entry(void);

extern void osDestroyThread(s32);
extern void sndSetHooks(s32);

void mode_starter_boot_thread_entry(void)
{
    s32 fbModeReserveWord;
    s16 w;
    s16 h;
    u16 h_extra_a;
    u16 h_extra_b;
    u32 n_pages;
    u32 i;
    u32 vaddr;
    u32 paddr;
    u32 len;
    mode_starter_fptr_pp = (u32)(display_mode_latch_ff_screen_cfg_ptr_getter(0));
    level_load_inverted_mode_bit11_flag = ((((ModeCfg *)mode_starter_fptr_pp)->mode_flags >> 11) ^ 1) & 1;
    dslot_dev_base_w = (((ModeCfg *)mode_starter_fptr_pp)->mode_flags & 0x400) ? (0x80400000U) : (boot_type_flag_w | KSEG0_U);
    if (level_load_inverted_mode_bit11_flag != 0)
    {
        exception_vector_install_entry();
        level_load_buffers_zero_init((ModeCfg *)mode_starter_fptr_pp);
    }
    else
    {
        len = (u32) boot_thread_entry_byte_buffer;
        n_pages = (len + 0x1FFFFU) >> 17;
        len = n_pages << 17;
        vaddr = 0x41000000U;
        i = 0;
        dslot_dev_base_w -= len;
        paddr = dslot_dev_base_w + KSEG0_U;
        for (; i < n_pages; i++)
        {
            osMapTLB(i + 1, 0x1E000, vaddr, paddr, paddr + 0x10000U, -1);
            paddr += 0x20000U;
            vaddr += 0x20000U;
        }

        __osPiRawStartDma(0, (u32) g_overlay_rom_start, (void *) ((u32)dslot_dev_base_w), (u32) boot_thread_entry_byte_buffer);
        while ((osPiGetStatus() & 3) != 0)
        {
        }
    }
    w = ((ModeCfg *)mode_starter_fptr_pp)->w;
    h = ((ModeCfg *)mode_starter_fptr_pp)->h;
    h_extra_a = ((ModeCfg *)mode_starter_fptr_pp)->h_extra_a;
    h_extra_b = ((ModeCfg *)mode_starter_fptr_pp)->h_extra_b;
    {
        void *heap_base = mode_last_msg_type;
        if (fb_mode_cursor_reserve((u32 *)mode_flag_first, (u32 *)&fbModeReserveWord, w, h, ((((ModeCfg *)mode_starter_fptr_pp)->mode_flags >> 9) ^ 1) & 1) != 0)
        {
            heap_region_init_reserve_desc_blocks(1, mode_flag_first, heap_base, ((s32)fb0_base_w.pool_end));
        }
        else
        {
            heap_region_init_reserve_desc_blocks(0, 0, heap_base, fbModeReserveWord);
        }
    }
    engine_task_roster_and_id_counter_zero();
    spawn_boot_asset_tasks();
    tv_boot_flag_latch_apply();
    coldtbl_scene_state_init();
    vi_mode_apply_with_coldtbl(w, h, h_extra_a, h_extra_b, &fb0_base_w, ((s32)fb0_base_w.pool_end), ((s32)fb0_base_w.arena_base), (((ModeCfg *)mode_starter_fptr_pp)->arena_bytes + 0xF) & (~0xF), ((u8 *)&fb0_base_w.stream_pair_0), ((s32)fb0_base_w.texel_base), (((ModeCfg *)mode_starter_fptr_pp)->pal_delta + 0xF) & (~0xF), ((s32)fb0_base_w.fb_base), (((ModeCfg *)mode_starter_fptr_pp)->fb_offset + 0xF) & (~0xF), ((ModeCfg *)mode_starter_fptr_pp)->mode_flags, ((ModeCfg *)mode_starter_fptr_pp)->with_coldtbl_u8, ((ModeCfg *)mode_starter_fptr_pp)->texmat_count_word, ((ModeCfg *)mode_starter_fptr_pp)->texchan_id, ((ModeCfg *)mode_starter_fptr_pp)->texhash_bytes, ((ModeCfg *)mode_starter_fptr_pp)->emitstat_count_word, ((ModeCfg *)mode_starter_fptr_pp)->xform_count_word, ((ModeCfg *)mode_starter_fptr_pp)->emitstat_count);
    if (((ModeCfg *)mode_starter_fptr_pp)->sndinit_task_on != 0)
    {
        engine_task_start(engine_task_alloc_thunk(8, 0x4000, 10, mode_starter_task_entry_sndinit_dispatch, boot_thread_entry_buffer));
    }
    for (;;)
    {
    }
}

#define K0BASE ((u32)1 << 31)
void level_load_core_dispatch(ModeCfg *pModeCfg) {
    s32 fbHeapEndWord;
    u8 *cfg_at_08;
    u8 *cfg_at_10;
    u8 *cfg_at_24;
    s32 task;
    s32 ie;
    s16 w;
    s16 h;
    u16 h_extra_a;
    u16 h_extra_b;
    u32 arena;

    task = engine_task_roster;
    mode_starter_fptr_pp = (u32)(pModeCfg);
    scene_bundle_arm_p = 0;
    scene_seal_handle_p = 0;
    cfg_at_08 = (u8 *)pModeCfg + 8;
    cfg_at_24 = (u8 *)pModeCfg + 0x24;
    cfg_at_10 = (u8 *)pModeCfg + 0x10;
    while (task != 0) {
        while (queue_sync_acquire_gate(task) != 0) {
        }
        task = F5_PTR(EngineTaskRec, task)->next;
    }
    present_barrier_and_frame_record_drain();
    snd_exit_if_active();
    if (level_load_inverted_mode_bit11_flag != 0) {
        dslot_dev_base_w = (((ModeCfg *)mode_starter_fptr_pp)->mode_flags & 0x400) ? (s32)(K0BASE | 0x400000) : (boot_type_flag_w | (s32)K0BASE);
        ie = os_disable_interrupts();
        entry_point_init_pass();
        level_load_buffers_zero_init((ModeCfg *)mode_starter_fptr_pp);
        os_enable_interrupts(ie);
    }
    w = ((ModeCfg *)mode_starter_fptr_pp)->w;
    h = ((ModeCfg *)mode_starter_fptr_pp)->h;
    h_extra_a = ((ModeCfg *)mode_starter_fptr_pp)->h_extra_a;
    h_extra_b = ((ModeCfg *)mode_starter_fptr_pp)->h_extra_b;
    arena = (u32)mode_last_msg_type;
    if (fb_mode_cursor_reserve(((s32 *)mode_flag_first), &fbHeapEndWord, w, h, ((((ModeCfg *)((u8 *)cfg_at_24 - 0x24))->mode_flags >> 9) ^ 1) & 1) != 0) {
        heap_region_reinit_and_reserve_descs(1, (s32)((s32 *)mode_flag_first), arena, fb0_base_w.pool_end);
    } else {
        heap_region_reinit_and_reserve_descs(0, 0, arena, fbHeapEndWord);
    }
    vi_mode_reinit_with_coldtbl(
        w, h, h_extra_a, h_extra_b,
        &fb0_base_w, fb0_base_w.pool_end, fb0_base_w.arena_base,
        (((ModeCfg *)((u8 *)cfg_at_24 - 0x24))->arena_bytes + 0xF) & ~0xF,
        &fb0_base_w.stream_pair_0, fb0_base_w.texel_base,
        (((ModeCfg *)((u8 *)cfg_at_24 - 0x24))->pal_delta + 0xF) & ~0xF,
        fb0_base_w.fb_base,
        (((ModeCfg *)((u8 *)cfg_at_24 - 0x24))->fb_offset + 0xF) & ~0xF,
        ((ModeCfg *)((u8 *)cfg_at_24 - 0x24))->mode_flags, ((ModeCfg *)((u8 *)cfg_at_08 - 8))->with_coldtbl_u8,
        ((ModeCfg *)((u8 *)cfg_at_24 - 0x24))->texmat_count_word, ((ModeCfg *)((u8 *)cfg_at_24 - 0x24))->texchan_id,
        ((ModeCfg *)((u8 *)cfg_at_24 - 0x24))->texhash_bytes, ((ModeCfg *)((u8 *)cfg_at_24 - 0x24))->emitstat_count_word,
        ((ModeCfg *)((u8 *)cfg_at_24 - 0x24))->xform_count_word, ((ModeCfg *)((u8 *)cfg_at_24 - 0x24))->emitstat_count);
    if (g_boot_snd_initialized != 0 && ((ModeSndCfg *)cfg_at_10)->voice_num != 0) {
        snd_init_ai_freq_variant(((ModeSndCfg *)cfg_at_10)->snd_freq, ((ModeSndCfg *)cfg_at_10)->voice_num, ((ModeSndCfg *)cfg_at_10)->max_music, ((ModeSndCfg *)cfg_at_10)->max_sfx, ((ModeSndCfg *)cfg_at_10)->poly_count, ((ModeSndCfg *)cfg_at_10)->freq_variant_s32, ((ModeSndCfg *)cfg_at_10)->flags);
    }
}

s32 fb_mode_cursor_reserve(u32 *pOutAvailPair, u32 *pOutAvail, s16 fbWidth, s16 fbHeight, u8 extraFbFlag) {
    u32 sz;
    u32 sz2;
    u32 pad_sz;
    u32 end;
    u32 cur;
    u32 rem;
    u32 avail;
    u32 arena_size;
    u32 pal_size;
    u32 fb_off_size;
    u32 xform_buf_size;
    u32 fb1_base;
    ModeCfg *cfg;

    sz = (u32)(fbWidth * fbHeight) * 2;
    sz2 = (extraFbFlag != 0) ? sz : 0;
    sz2 = (sz2 + 0x3F) & ~0x3F;
    sz = (sz + 0x3F) & ~0x3F;

    cfg = (ModeCfg *)mode_starter_fptr_pp;
    end = dslot_dev_base_w;
    fb0_base_w.pool_end = end - sz2;

    xform_buf_size = (u32)cfg->xform_count_word << 6;
    arena_size = (cfg->arena_bytes + 0xF) & ~0xF;
    fb_off_size = (cfg->fb_offset + 0xF) & ~0xF;
    pal_size = (cfg->pal_delta + 0xF) & ~0xF;
    if (sz2 == 0) {
        fb0_base_w.fb_bases[0] = fb0_base_w.pool_end - sz;
        cur = 0;
        rem = 0;
    } else {
        u32 fb0_offset = sz + 0x100000;
        fb0_base_w.fb_bases[0] = end - fb0_offset;
        cur = 0x100000 - sz2;
        rem = end - 0x100000;
    }

    fb1_base = fb0_base_w.fb_bases[0] - sz;
    fb0_base_w.fb_bases[1] = fb1_base;
    if (((ModeCfg *)mode_starter_fptr_pp)->fb2_enable != 0) {
        fb0_base_w.fb_bases[2] = fb1_base - sz;
    } else {
        fb0_base_w.fb_bases[2] = 0;
    }

    if ((((ModeCfg *)mode_starter_fptr_pp)->mode_flags & 0x80) != 0) {
        avail = fb0_base_w.fb_bases[0];
    } else {
        avail = fb0_base_w.fb_bases[2];
        if (avail == 0) {
            avail = fb0_base_w.fb_bases[1];
        }
    }

    if (xform_buf_size < cur) {
        fb0_base_w.stream_pair_0 = rem;
        rem += xform_buf_size;
        cur -= xform_buf_size;
    } else {
        avail -= xform_buf_size;
        fb0_base_w.stream_pair_0 = avail;
    }
    if (xform_buf_size < cur) {
        fb0_base_w.stream_pair_1 = rem;
        rem += xform_buf_size;
        cur -= xform_buf_size;
    } else {
        avail -= xform_buf_size;
        fb0_base_w.stream_pair_1 = avail;
    }
    if (arena_size < cur) {
        fb0_base_w.arena_base = rem;
        rem += arena_size;
        cur -= arena_size;
    } else {
        avail -= arena_size;
        fb0_base_w.arena_base = avail;
    }
    if (pal_size < cur) {
        fb0_base_w.texel_base = rem;
        rem += pal_size;
        cur -= pal_size;
    } else {
        avail -= pal_size;
        fb0_base_w.texel_base = avail;
    }
    if (fb_off_size < cur) {
        fb0_base_w.fb_base = rem;
        rem += fb_off_size;
    } else {
        avail -= fb_off_size;
        fb0_base_w.fb_base = avail;
    }

    if (rem != 0) {
        *pOutAvailPair = avail;
        pOutAvailPair[1] = rem - avail;
        return 1;
    }
    *pOutAvail = avail;
    return 0;
}

#undef K0BASE
#define K0BASE ((u32)(1U << 31))
void boot_devinit_latches_and_vi_period_seed(void) {
    s32 siIoWord;
    s32 piIoWord;
    u32 val;
    s32 *exc_vec_080;
    s32 *exc_vec_100;
    s32 *exc_vec_180;

    g_boot_os_finalrom_flag = 1;
    __osSetSR(__osGetSR() | 0x20000000);
    __osSetFpcCsr(0x01000800);
    while (__osSiRawReadIo(PIF_RAM_CTRL_REG, &siIoWord) != 0) {
    }
    while (__osSiRawWriteIo(PIF_RAM_CTRL_REG, siIoWord | 8) != 0) {
    }
    exc_vec_080 = (s32 *)(K0BASE | 128);
    exc_vec_080[0] = __osExceptionPreamble[0];
    exc_vec_080[1] = __osExceptionPreamble[1];
    exc_vec_080[2] = __osExceptionPreamble[2];
    exc_vec_080[3] = __osExceptionPreamble[3];
    exc_vec_100 = (s32 *)(K0BASE | 0x100);
    exc_vec_100[0] = __osExceptionPreamble[0];
    exc_vec_100[1] = __osExceptionPreamble[1];
    exc_vec_100[2] = __osExceptionPreamble[2];
    exc_vec_100[3] = __osExceptionPreamble[3];
    exc_vec_180 = (s32 *)(K0BASE | 0x180);
    exc_vec_180[0] = __osExceptionPreamble[0];
    exc_vec_180[1] = __osExceptionPreamble[1];
    exc_vec_180[2] = __osExceptionPreamble[2];
    exc_vec_180[3] = __osExceptionPreamble[3];
    os_writeback_dcache((void *)K0BASE, 0x190);
    osInvalICache((void *)K0BASE, 0x190);
    piIoWord = 0;
    __osPiRawReadIo(4, &piIoWord);
    val = piIoWord & ~0xF;
    piIoWord = val;
    if (val != 0) {
        g_boot_os_clock_rate = val;
    }
    g_boot_os_clock_rate = g_boot_os_clock_rate * 3 / 4;
    if (osResetType == 0) {
        bzero(osAppNMIBuffer, 0x40);
    }
    if (osTvType == 0) {
        vi_period_seed_w = 0x02F5B2D2;
    } else if (osTvType == 2) {
        vi_period_seed_w = 0x02E6025C;
    } else {
        vi_period_seed_w = 0x02E6D354;
    }
}

void aux_completion_gate_acquire_once(void) {
    extern s32 osRecvMesg();

    osRecvMesg(&ai_done_rsp_msgq, 0, 1);
}

void mode_starter_task_entry_sndinit_dispatch(s32 starterArg) {

    ModeCfg *modeCfg;
    ModeSndCfg *sndCfg;

    osDestroyThread((s32) &boot_threads_then_yield_thread);
    dl_arena_owner = F5_RUNNING_THREAD();
    debug_font_init();
    pad_gate_msgq_init();
    modeCfg = (ModeCfg *)mode_starter_fptr_pp;
    if (((ModeSndCfg *)&modeCfg->snd_freq)->voice_num != 0) {
        sndSetHooks((s32) &hw_hooks_fn_table);
        sndCfg = (ModeSndCfg *)&modeCfg->snd_freq;
        sndInit(modeCfg->snd_freq,
                sndCfg->voice_num,
                sndCfg->max_music,
                sndCfg->max_sfx,
                (s32)sndCfg->poly_count,
                sndCfg->freq_variant_s32,
                (s32)sndCfg->flags);
        g_boot_snd_initialized = 1;
    }
    {
        typedef void (*_f5_fn_t)(s32);
        F5_FPTR_LOAD(mode_starter_fptr_pp, _f5_fn_t)(starterArg);
    }
}

void level_load_buffers_zero_init(ModeCfg *modeCfgPtr) {
    u16 cnt;
    u16 cnt2;
    s32 base;

    cnt = modeCfgPtr->fill_rec_count;
    base = dslot_dev_base_w - (cnt * 8);
    cnt2 = modeCfgPtr->fill_rec_count2;
    level_load_buffers_mode_value = (s32)((u32)&(*(u32 *)g_overlay_rom_start) & PHYS_ADDR_MASK);
    g_tlb_pager_page_table = base;
    g_tlb_pager_pool_page_count = cnt2;
    level_load_buffers_level_value = (base - (cnt2 << 12)) + (s32)(1U << 31);
    tlb_pager_page_table_init((u32 *)((u32)base), cnt);
    dslot_dev_base_w = level_load_buffers_level_value | (s32)(1U << 31);
    mem_zero_dcache((s32)&level_load_buffers_buffer, 0x400);
    g_tlb_pager_lru_head = 0;
    g_tlb_pager_lru_tail = 0;
    g_tlb_pager_active_pages = 0;
    g_tlb_pager_miss_count = 0;
}

void tlb_pager_page_table_init(LevelBufRec1D *p, u32 count) {
    u32 i;
    for (i = 0; i < count; i++) {
        p[i].a = 0x1d;
        p[i].b = 0;
    }
}

void boot_config_zero_and_aux_pump_spawn(void) {
    boot_bss_clear(&g_sith_puppet_strafe_right_anim, (s32)boot_bss_clear_len);
    boot_devinit_latches_and_vi_period_seed();
    osCreateThread(&boot_config_zero_aux_thread, 0, &boot_threads_spawn_then_yield_loop, 0, &ai_done_rsp_msgq_buf, 0);
    osStartThread(&boot_config_zero_aux_thread);
}

void boot_threads_spawn_then_yield_loop(void) {
    osCreateViManager(0xFE);
    osViBlack(1);
    osCreateThread(&boot_threads_then_yield_thread_first, 0, &vi_retrace_boot_gate_release_thread_entry, 0, &g_dl_emit_stat_count, 0x7F);
    osStartThread(&boot_threads_then_yield_thread_first);
    osCreateThread(&boot_threads_then_yield_thread, 0, &mode_starter_boot_thread_entry, 0, &boot_threads_then_yield_thread_stack, 9);
    osStartThread(&boot_threads_then_yield_thread);
yield_forever:
    osYieldThread();
    goto yield_forever;
}

void vi_retrace_boot_gate_release_thread_entry(void) {
    extern s32 osRecvMesg(s32, s32, s32);

    osCreateMesgQueue((s32)&vi_retrace_event_port, (s32)&vi_retrace_event_msgq_buf, 1);
    osSetEventMesg(0xE, (s32)&vi_retrace_event_port, 0);
    osRecvMesg((s32)&vi_retrace_event_port, 0, 1);
    g_vi_reset_halt_flag = 1;
    pad_pak_eeprom_reset_all_channels();
    switch (osTvType) {
    case OS_TV_PAL:
        osViSetMode((s32)&g_vi_boot_blank_mode_pal);
        break;
    case OS_TV_NTSC:
        osViSetMode((s32)&vi_display_mode_tables);
        break;
    case OS_TV_MPAL:
        osViSetMode((s32)&g_vi_boot_blank_mode_mpal);
        break;
    }
    osViBlack(1);
    osSpTaskYield();
    for (;;) {
    }
}
