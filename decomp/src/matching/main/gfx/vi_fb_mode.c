/* Merged Pure-C TU: main/gfx/vi_fb_mode (6 TUs, profile=gcc2951_w32_o2_r4k_asn64) */
#include "f5_main_types.h"
#include "f5_main_ext_types.h"
#include "types.h"
#ifdef PC_PORT
/* PC_PORT: declares pc_gfx_readback_fb_to_rdram(); N64 renders directly into unified RDRAM, whereas RT64 renders in GPU VRAM and needs an explicit readback hook. */
#include "pc_gfx.h"
#endif

#include "bfn_constants.h"
#include "n64_hw.h"

/* VI mode tweak bitflags written via attract_state_word_set_a / _b */
#define VI_TWEAK_FB_SLOT_SEL      0x01
#define VI_TWEAK_GAMMA            0x02
#define VI_TWEAK_DITHER_FILTER    0x04
#define VI_TWEAK_MODE_CODE        0x08
#define VI_TWEAK_DIVOT            0x10
#define VI_TWEAK_MODE_RELOAD_MASK (VI_TWEAK_FB_SLOT_SEL | VI_TWEAK_MODE_CODE)

/* N64 libultra osViSetSpecialFeatures() bitflags */
#define OS_VI_GAMMA_ON            0x01
#define OS_VI_GAMMA_OFF           0x02
#define OS_VI_DIVOT_ON            0x10
#define OS_VI_DIVOT_OFF           0x20
#define OS_VI_DITHER_FILTER_ON    0x40
#define OS_VI_DITHER_FILTER_OFF   0x80

/* N64 VI / RDP / RSP hardware register bitmasks & event IDs */
#define VI_YSCALE_OFFSET_MASK     0xFFFF0000
#define VI_CTRL_AA_MODE_LO_BIT    0x100
#define VI_SCISSOR_FIELD_EVEN     0x02000000U
#define VI_SCISSOR_FIELD_ODD      0x03000000U
#define VI_SCISSOR_FIELD_MASK     0x03000000U
#define DPC_CLR_PERF_COUNTERS     0x1C0
#define SP_CLR_INTR_SSTEP         0x28
#define OS_EVENT_SP_ID            4
#define OS_EVENT_DP_ID            9
#define OS_EVENT_SP_BREAK_ID      11

typedef enum ViFbSlotState {
    VI_SLOT_FREE      = 0,
    VI_SLOT_DRAWING   = 1,
    VI_SLOT_DRAWN     = 2,
    VI_SLOT_QUEUED    = 3,
    VI_SLOT_SWAPPING  = 4,
    VI_SLOT_DISPLAYED = 5
} ViFbSlotState;
typedef struct SlotRec {
    u32 dl_word0;
    u32 dl_word1;
} SlotRec;
typedef struct FbModeBlock {
    u32 words[0x14];
} FbModeBlock;
typedef struct ViLatchCfg {
    u32 type;
    u32 flags;
    u32 ucode_boot;
    u32 ucode_boot_size;
    u32 ucode;
    u32 ucode_size;
    u32 ucode_data;
    u32 pad_1c[5];
    u32 data_ptr;
} ViLatchCfg;
typedef struct {
    u32 ctrl;
    u32 width;
    u32 burst;
    u32 vSync;
    u32 hSync;
    u32 leap;
    u32 hStart;
    u32 xScale;
    u32 vCurrent;
} OSViCommonRegs;
typedef struct {
    u32 origin;
    u32 yScale;
    u32 vStart;
    u32 vBurst;
    u32 vIntr;
} OSViFieldRegs;
typedef struct {
    u32 type;
    OSViCommonRegs comRegs;
    OSViFieldRegs fldRegs[2];
} OSViMode;
typedef struct {
    u32 origin;
    u32 yScale;
    u16 vStartHi;
    u16 vStartLo;
    u32 vBurst;
    u32 vIntr;
} ViFieldRegs;
typedef struct {
    u32 type;
    u32 comRegs[9];
    ViFieldRegs fldRegs[2];
} ViMode;

extern volatile u32 mix_tweak_word_b_w;
extern volatile u32 mix_tweak_word_a_w;
extern ColdTblState coldtbl_ptr;
extern FbModeBlock g_vi_configured_modes[2];
extern FbModeBlock fb_mode_block;
extern FbModeBlock fb_mode_block_first;
extern u8 vi_mode_record_table[4];
extern u8 vi_mode_record_table_first[4];
extern u8 vi_mode_record_table_second[4];
extern u8 vi_mode_record_table_third[4];
extern u8 vi_mode_record_table_fourth[4];
extern u8 vi_mode_record_table_fifth[4];
extern s32 vi_mode_record_thread_stack;
extern s32 vi_fb_slot_thread;
extern s32 vi_mode_record_thread;
extern s32 g_dl_seg_buckets;
extern s32 ai_done_rsp_thread;
extern FrameRecTbl vi_frame_record_table;
extern EngineMsg8 g_vi_gfx_task_msg;
extern ViLatchCfg vi_latch_cfg_entries;
extern OSViMode vi_display_mode_tables[];
extern ViMode vi_mode_block;
extern s32 ai_done_response_ring;
extern volatile u8 g_vi_retrace_wait_pending;
extern s32 l7_service_gate;
extern volatile u8 g_vi_reset_halt_flag;
extern s32 vi_framebuffer_best_slot_msgq_buf;
extern volatile s32 l7_audio_cmd_worker_port;
extern s32 l7_audio_cmd_worker_buf;
extern s32 audio_cmd_ring_lock;
extern volatile u8 g_vi_current_field;
extern volatile s32 g_vi_retrace_timestamp;
extern u8 ai_done_rsp_msgq_first;
extern s32 ai_done_rsp_msgq_buf_second[];
extern u8 present_barrier_and_frame_record_drain_msgq[];
extern s32 ai_done_rsp_msgq_buf_first[];
extern u8 ai_done_rsp_msgq[];
extern s32 ai_done_rsp_msgq_buf[];
extern s32 ai_done_rsp_last_msg_payload;
extern u8 ai_done_rsp_flag;
extern s32 ai_done_rsp_pending_task_ptr;
extern u32 g_rsp_active_gfx_task_ptr;
extern u16 g_dl_fb_patch_cmd_count;
extern u32 g_dl_fb_patch_cmd_ptrs[];
extern u16 g_dl_segment_stack_count;
extern u32 dl_segment_addr_stack[];
extern u32 dl_cursor_snapshot_w;
extern u8 gspF5Indi_Naboo_ucode_start[];
extern u8 gspF5Indi_Naboo_ucode_data[];
extern EngineMsg8 vi_ring_type2_msg_msgq;
extern s32 audio_cmd_ring_lock_buf;
extern s32 rs3d_park_event_msgq;
extern s32 rs3d_overlay_park_msgq_buf;
extern s32 present_barrier_msgq;
extern s32 present_barrier_msgq_buf;
extern u32 scene_bundle_arm_p;
extern s32 vi_mode_record_thread_stack_b;
extern s32 g_dp_event_thread;
extern s32 g_dp_event_thread_stack;
extern s32 g_dp_event_msgq;
extern s32 g_dp_event_msgq_buf;

extern u8 get_disk_complete_flag(void);
extern void coldtbl_f64_slots_zero_all(void);
extern void mem_zero_dcache(void *, s32);
extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
extern void osStartThread(void *);
extern void os_writeback_dcache(void *, s32);
extern void heap_tertiary_region_ptr_zero(void);
extern void frame_time_delta_latch(void);
extern void osViSetEvent(void *mq, s32 m, u32 retraceCount);
extern u32 osViGetCurrentField(void);
extern u64 osGetTime(void);
extern void osSpTaskYield(void);
extern void osSpTaskLoad(void *);
extern s32 osSpTaskYielded(void *);
extern void osInvalDCache(void);
extern s32 __osSpDeviceBusy(void);
extern s32 __osSpRawStartDma(s32, s32, s32, s32);
extern void osDpSetStatus(u32);
extern void prof_start(u8 id);
extern u32 prof_end(u8 id);
extern void sp_status_set(u32);
void frame_record_table_scan(u8 swap_delay);
void vi_framebuffer_best_slot_install_loop(void);
void ai_done_rsp_task_launch_loop(void);
void vring_slot_broadcast_and_vi_latch_arm(u32 fb_addr);
void dc0_lock_round(void);
void vi_mutex_acquire(void);
void sync_release_pair_post_b(void);
u32 vi_slot_claim_wait_value(u8 nonblock);
void present_head_barrier(void);
void vi_mutex_static_init(void);
void msg_delivery_launch_poll_cycle(void);
void rs3d_overlay_park_dispatch_daemon(void);
void dp_event_daemon(void);

extern void osCreateMesgQueue(void *, s32, s32);
extern s32 osRecvMesg(void *, void *, s32);
extern void osSetEventMesg(s32, void *, s32);

void fb_mode_apply_tweak_words(void) {
    extern void osViSetMode();
    extern void osViSetSpecialFeatures();

    if (mix_tweak_word_b_w & VI_TWEAK_FB_SLOT_SEL) {
        coldtbl_ptr.fb_slot_sel = 0;
    }
    if (mix_tweak_word_b_w & VI_TWEAK_MODE_CODE) {
        coldtbl_ptr.mode_code_u8 = 0;
    }
    if (mix_tweak_word_a_w & VI_TWEAK_FB_SLOT_SEL) {
        coldtbl_ptr.fb_slot_sel = 1;
    }
    if (mix_tweak_word_a_w & VI_TWEAK_MODE_CODE) {
        coldtbl_ptr.mode_code_u8 = 1;
    }
    if ((mix_tweak_word_b_w | mix_tweak_word_a_w) & VI_TWEAK_MODE_RELOAD_MASK) {
        FbModeBlock *blk;
        if (coldtbl_ptr.mode_code_u8 == 0 || coldtbl_ptr.dup_fb_flag != 0) {
            blk = (coldtbl_ptr.fb_slot_sel != 0) ? &g_vi_configured_modes[0] : &g_vi_configured_modes[1];
        } else {
            blk = (coldtbl_ptr.fb_slot_sel != 0) ? &fb_mode_block : &fb_mode_block_first;
        }
        osViSetMode(blk);
        if (!((mix_tweak_word_a_w | mix_tweak_word_b_w) & VI_TWEAK_GAMMA)) {
            osViSetSpecialFeatures((coldtbl_ptr.status_mask_sel_d != 0) ? OS_VI_GAMMA_ON : OS_VI_GAMMA_OFF);
        }
        if (!((mix_tweak_word_a_w | mix_tweak_word_b_w) & VI_TWEAK_DITHER_FILTER)) {
            osViSetSpecialFeatures((coldtbl_ptr.status_mask_sel_b != 0) ? OS_VI_DITHER_FILTER_ON : OS_VI_DITHER_FILTER_OFF);
        }
        if (!((mix_tweak_word_a_w | mix_tweak_word_b_w) & VI_TWEAK_DIVOT)) {
            osViSetSpecialFeatures((coldtbl_ptr.status_mask_sel_c != 0) ? OS_VI_DIVOT_ON : OS_VI_DIVOT_OFF);
        }
    }
    if (mix_tweak_word_b_w & VI_TWEAK_GAMMA) {
        osViSetSpecialFeatures(OS_VI_GAMMA_OFF);
        coldtbl_ptr.status_mask_sel_d = 0;
    }
    if (mix_tweak_word_b_w & VI_TWEAK_DITHER_FILTER) {
        osViSetSpecialFeatures(OS_VI_DITHER_FILTER_OFF);
        coldtbl_ptr.status_mask_sel_b = 0;
    }
    if (mix_tweak_word_b_w & VI_TWEAK_DIVOT) {
        osViSetSpecialFeatures(OS_VI_DIVOT_OFF);
        coldtbl_ptr.status_mask_sel_c = 0;
    }
    if (mix_tweak_word_a_w & VI_TWEAK_GAMMA) {
        osViSetSpecialFeatures(OS_VI_GAMMA_ON);
        coldtbl_ptr.status_mask_sel_d = 1;
    }
    if (mix_tweak_word_a_w & VI_TWEAK_DITHER_FILTER) {
        osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
        coldtbl_ptr.status_mask_sel_b = 1;
    }
    if (mix_tweak_word_a_w & VI_TWEAK_DIVOT) {
        osViSetSpecialFeatures(OS_VI_DIVOT_ON);
        coldtbl_ptr.status_mask_sel_c = 1;
    }
    mix_tweak_word_b_w = mix_tweak_word_a_w = 0;
}

void vi_mode_record_setup(
    s16 width, s16 height, u16 vTop, u16 vBot,
    u8 fbSlotSelFlag, u8 statusMaskSelB, u8 statusMaskSelC, u8 statusMaskSelD,
    u8 interlaceFlag, u8 dupFbFlag, u8 fieldSelFlag, F5_PTR_CELL(void) *fbPtrs,
    u8 fieldOffsetWord, u8 skipThreadSpawnFlag
) {
    extern void osViSetMode(void *);
    extern void osViSetSpecialFeatures(u32);

    OSViMode modes[4];
    void *fb0;
    s32 fbSize;
    s32 palOff;
    u16 bot;
    f32 scale;
    f32 invScale;
    u16 i;
    u16 *vs;

    vi_frame_record_table.states[2] = 0;
    vi_frame_record_table.states[1] = 0;
    vi_frame_record_table.states[0] = 0;
    {
        u32 *fbAddrs = (u32 *)fbPtrs;
        vi_frame_record_table.addrs[0] = fbAddrs[0];
        if (dupFbFlag != 0) {
            vi_frame_record_table.addrs[1] = fbAddrs[0];
        } else {
            vi_frame_record_table.addrs[1] = fbAddrs[1];
        }
    }
    {
        void *fb2 = F5_PTR_IDX_LOAD(fbPtrs, 2, void);
        vi_frame_record_table.addrs[2] = (u32)fb2;
        if (fb2 != 0) {
            vi_frame_record_table.count = 3;
        } else {
            vi_frame_record_table.count = 2;
        }
    }
    vi_frame_record_table.def_val = (fieldOffsetWord + fbSlotSelFlag) - fbSlotSelFlag;
    vi_frame_record_table.limit = 0;
    vi_mutex_static_init();

    if (skipThreadSpawnFlag == 0) {
        coldtbl_f64_slots_zero_all();
        osCreateThread(&vi_fb_slot_thread, 0, vi_framebuffer_best_slot_install_loop, 0, &vi_mode_record_thread_stack, 0x75);
        osStartThread(&vi_fb_slot_thread);
        osCreateThread(&ai_done_rsp_thread, 0, ai_done_rsp_task_launch_loop, 0, &g_dl_seg_buckets, 0x7A);
        osStartThread(&ai_done_rsp_thread);
        osCreateThread(&vi_mode_record_thread, 0, rs3d_overlay_park_dispatch_daemon, 0, &vi_mode_record_thread_stack_b, 0x7A);
        osStartThread(&vi_mode_record_thread);
        osCreateThread(&g_dp_event_thread, 0, dp_event_daemon, 0, &g_dp_event_thread_stack, 0xFA);
        osStartThread(&g_dp_event_thread);
    }

    fb0 = vi_slot_claim_wait_value(0);
    fbSize = width * height * 2;
    mem_zero_dcache(fb0, fbSize);
    os_writeback_dcache(fb0, fbSize);
#ifdef PC_PORT
    /* PC_PORT: N64 VI only scans out the scissored 4:3 active window, which the RDP clears before swap; on PC (RT64 widescreen), un-scissored outer pixels on secondary FB slots would show stale RDRAM unless all slots are zeroed on mode switch. */
    {
        u32 si;
        for (si = 0; si < vi_frame_record_table.count; si++) {
            void *fbi = F5_PTR(void, vi_frame_record_table.addrs[si]);
            if (fbi != 0 && fbi != fb0) {
                mem_zero_dcache(fbi, fbSize);
            }
        }
    }
#endif
    present_head_barrier();
    frame_record_table_scan(INVALID_IDX_U8);

    if (get_disk_complete_flag() == 1) {
        scale = 0.84f;
        invScale = 1.1904762f;
        palOff = 0x17;
        bot = (vBot != 0) ? (vBot + 2) : vBot;
    } else {
        palOff = 0;
        scale = 1.0f;
        invScale = 1.0f;
        bot = vBot;
    }

    if (interlaceFlag != 0) {
        modes[1] = vi_display_mode_tables[vi_mode_record_table_fifth[get_disk_complete_flag()]];
        modes[0] = vi_display_mode_tables[vi_mode_record_table_fourth[get_disk_complete_flag()]];
        modes[3] = vi_display_mode_tables[vi_mode_record_table_third[get_disk_complete_flag()]];
        modes[2] = vi_display_mode_tables[vi_mode_record_table_second[get_disk_complete_flag()]];

        for (i = 0; i < 4; i++) {
            vs = (u16 *)&modes[i].fldRegs[0].vStart;
            F5_U32_HI16(vs) += (u32)((f32)vTop * invScale);
            F5_U32_LO16(vs) -= (u32)((f32)bot * invScale);
            F5_U32_HI16(vs) -= palOff * 2;
            F5_U32_LO16(vs) += palOff * 2;
            vs = (u16 *)&modes[i].fldRegs[1].vStart;
            F5_U32_HI16(vs) += (u32)((f32)vTop * invScale);
            F5_U32_LO16(vs) -= (u32)((f32)bot * invScale);
            modes[i].fldRegs[0].origin = width * 2;
            modes[i].fldRegs[1].origin = width * 4;
            modes[i].comRegs.xScale = (width << 10) / 640;
            F5_U32_HI16(vs) -= palOff * 2;
            F5_U32_LO16(vs) += palOff * 2;
            modes[i].fldRegs[0].yScale &= VI_YSCALE_OFFSET_MASK;
            modes[i].fldRegs[1].yScale &= VI_YSCALE_OFFSET_MASK;

            if (dupFbFlag != 0) {
                modes[i].comRegs.width = width * 2;
                modes[i].fldRegs[0].yScale |= (u16)(u32)(scale * (f32)((height << 9) / (s32)(240 - ((u32)(vTop + vBot) >> 1))));
                modes[i].fldRegs[1].yScale |= (u16)(u32)(scale * (f32)((height << 9) / (s32)(240 - ((u32)(vTop + vBot) >> 1))));
            } else {
                modes[i].comRegs.width = width;
                modes[i].fldRegs[0].yScale |= (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - ((u32)(vTop + vBot) >> 1))));
                modes[i].fldRegs[1].yScale |= (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - ((u32)(vTop + vBot) >> 1))));
            }
        }
    } else {
        modes[1] = vi_display_mode_tables[vi_mode_record_table_first[get_disk_complete_flag()]];
        modes[3] = modes[1];
        modes[0] = vi_display_mode_tables[vi_mode_record_table[get_disk_complete_flag()]];
        modes[2] = modes[0];

        for (i = 0; i < 4; i++) {
            vs = (u16 *)&modes[i].fldRegs[0].vStart;
            F5_U32_HI16(vs) += (u16)(u32)((f32)vTop * invScale) * 2;
            F5_U32_LO16(vs) -= (u16)(u32)((f32)bot * invScale) * 2;
            F5_U32_HI16(vs) -= palOff * 2;
            F5_U32_LO16(vs) += palOff * 2;
            vs = (u16 *)&modes[i].fldRegs[1].vStart;
            F5_U32_HI16(vs) += (u16)(u32)((f32)vTop * invScale) * 2;
            F5_U32_LO16(vs) -= (u16)(u32)((f32)bot * invScale) * 2;
            F5_U32_HI16(vs) -= palOff * 2;
            F5_U32_LO16(vs) += palOff * 2;

            modes[i].fldRegs[1].origin = modes[i].fldRegs[0].origin = (vTop != 0) ? (width * 2) : 0;
            modes[i].comRegs.width = width;
            modes[i].comRegs.xScale = (width << 10) / 640;
            modes[i].fldRegs[1].yScale = modes[i].fldRegs[0].yScale = (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - (vTop + vBot))));
        }
        if (width > 320) {
            modes[0].comRegs.ctrl &= ~VI_CTRL_AA_MODE_LO_BIT;
            modes[2].comRegs.ctrl &= ~VI_CTRL_AA_MODE_LO_BIT;
        }
    }

    dc0_lock_round();
    for (i = 0; i < 4; i++) {
        ((OSViMode *)g_vi_configured_modes)[i] = modes[i];
    }

    {
        OSViMode *sel;
        if ((fieldSelFlag == 0) || (dupFbFlag != 0)) {
            sel = (fbSlotSelFlag != 0) ? &((OSViMode *)g_vi_configured_modes)[0] : &((OSViMode *)g_vi_configured_modes)[1];
        } else {
            sel = (fbSlotSelFlag != 0) ? &((OSViMode *)g_vi_configured_modes)[2] : &((OSViMode *)g_vi_configured_modes)[3];
        }
        osViSetMode(sel);
    }
    osViSetSpecialFeatures(statusMaskSelB != 0 ? OS_VI_DITHER_FILTER_ON : OS_VI_DITHER_FILTER_OFF);
    osViSetSpecialFeatures(statusMaskSelC != 0 ? OS_VI_DIVOT_ON : OS_VI_DIVOT_OFF);
    osViSetSpecialFeatures(statusMaskSelD != 0 ? OS_VI_GAMMA_ON : OS_VI_GAMMA_OFF);
}

void frame_record_table_scan(u8 swap_delay) {
    extern void osViSwapBuffer();

    s32 i;
    vi_mutex_acquire();
    for (i = 0; i < vi_frame_record_table.count; i++) {
        if (vi_frame_record_table.states[i] == VI_SLOT_DRAWN) {
            s32 j;
            vi_frame_record_table.flags[i] = (swap_delay == INVALID_IDX_U8) ? vi_frame_record_table.def_val : swap_delay;
            for (j = 0; j < vi_frame_record_table.count; j++) {
                if (vi_frame_record_table.states[j] == VI_SLOT_DISPLAYED) {
                    if (vi_frame_record_table.limit < vi_frame_record_table.flags[j] - 1) {
                        vi_frame_record_table.states[i] = VI_SLOT_QUEUED;
                        vi_frame_record_table.counters[i] = 0;
                        goto done;
                    }
                    break;
                }
            }
            osViSwapBuffer(vi_frame_record_table.addrs[i]);
            vi_frame_record_table.states[i] = VI_SLOT_SWAPPING;
            break;
        }
    }
done:
    sync_release_pair_post_b();
}

void vi_slot_claim_dispatch(void) {
    extern s32 osSendMesg(void *, void *, s32);

    if (coldtbl_ptr.sealed_frame_pending != 0) {
        s32 slot;
        s32 i = 0;
        if (vi_frame_record_table.count != 0) {
            do {
                if (vi_frame_record_table.states[i] == VI_SLOT_FREE) {
                    vi_frame_record_table.states[i] = VI_SLOT_DRAWING;
                    heap_tertiary_region_ptr_zero();
                    slot = vi_frame_record_table.addrs[i];
                    goto found;
                }
                i++;
            } while (i < vi_frame_record_table.count);
        }
        slot = 0;
    found:
        if (slot != 0) {
            coldtbl_ptr.sealed_frame_pending = 0;
            frame_time_delta_latch();
            vring_slot_broadcast_and_vi_latch_arm(slot);
            g_vi_gfx_task_msg.kind = RSP_SCHED_MSG_GFX_TASK;
            g_vi_gfx_task_msg.msg_ptr_u.ptr = (u32)&vi_latch_cfg_entries;
            osSendMesg(&ai_done_response_ring, &g_vi_gfx_task_msg, 0);
            osDpSetStatus(DPC_CLR_PERF_COUNTERS);
        }
    }
}

void vi_framebuffer_best_slot_install_loop(void) {
    extern s32 osSendMesg(void *, void *, s32);
    extern void osViSwapBuffer(u32);

    s32 i;
    s32 j;
    s32 best;

    osCreateMesgQueue(&l7_service_gate, &vi_framebuffer_best_slot_msgq_buf, 1);
    osViSetEvent(&l7_service_gate, 0, 1);
    osCreateMesgQueue((void *)&l7_audio_cmd_worker_port, &l7_audio_cmd_worker_buf, 1);

    for (;;) {
        osRecvMesg(&l7_service_gate, 0, 1);
        if (g_vi_reset_halt_flag != 0) {
            continue;
        }

        {
            u32 field = osViGetCurrentField();
            s32 t;
            g_vi_current_field = field;
            t = (s32)osGetTime();
            g_vi_retrace_timestamp = t;
        }
        if (mix_tweak_word_b_w != 0 || mix_tweak_word_a_w != 0) {
            fb_mode_apply_tweak_words();
        }
        osRecvMesg(&audio_cmd_ring_lock, 0, 1);

        vi_frame_record_table.limit++;
        for (i = 0; i < vi_frame_record_table.count; i++) {
            if (vi_frame_record_table.states[i] == VI_SLOT_SWAPPING) {
                for (j = 0; j < vi_frame_record_table.count; j++) {
                    if (vi_frame_record_table.states[j] == VI_SLOT_DISPLAYED) {
                        vi_frame_record_table.states[j] = VI_SLOT_FREE;
                        break;
                    }
                }
                vi_frame_record_table.states[i] = VI_SLOT_DISPLAYED;
                vi_frame_record_table.limit = 0;
            }
        }

        best = -1;
        for (i = 0; i < vi_frame_record_table.count; i++) {
            if (vi_frame_record_table.states[i] == VI_SLOT_QUEUED) {
                vi_frame_record_table.counters[i]++;
                if (best == -1) {
                    best = i;
                } else if (vi_frame_record_table.counters[best] < vi_frame_record_table.counters[i]) {
                    best = i;
                }
            }
        }

        if (best != -1) {
            for (j = 0; j < vi_frame_record_table.count; j++) {
                if (vi_frame_record_table.states[j] == VI_SLOT_DISPLAYED) {
                    if (vi_frame_record_table.limit < vi_frame_record_table.flags[j] - 1) {
                        goto skip_swap;
                    }
                    break;
                }
            }
            vi_frame_record_table.states[best] = VI_SLOT_SWAPPING;
            osViSwapBuffer(vi_frame_record_table.addrs[best]);
        }
skip_swap:
        vi_slot_claim_dispatch();
        osSendMesg(&audio_cmd_ring_lock, 0, 0);
        if (g_vi_retrace_wait_pending != 0) {
            osSendMesg((void *)&l7_audio_cmd_worker_port, 0, 1);
        }
        prof_start(6);
        for (i = 0; i < 2; i++) {
            if (coldtbl_ptr.u64_view.cbs[i] != 0) {
                ((F5ColdCallback)(u32)coldtbl_ptr.u64_view.cbs[i])();
            }
        }
        prof_end(6);
    }
}

void ai_done_rsp_task_launch_loop(void) {
    extern s32 osSendMesg(void *, void *, s32);
    extern void osSpTaskStartGo(s32);

    EngineMsg8 *msg;

    ai_done_rsp_msgq_first = RSP_SCHED_MSG_SP_DONE;
    osCreateMesgQueue(&ai_done_response_ring, ai_done_rsp_msgq_buf_second, 8);
    osSetEventMesg(OS_EVENT_SP_ID, &ai_done_response_ring, (s32)&ai_done_rsp_msgq_first);
    osCreateMesgQueue(present_barrier_and_frame_record_drain_msgq, ai_done_rsp_msgq_buf_first, 1);
    osCreateMesgQueue(ai_done_rsp_msgq, ai_done_rsp_msgq_buf, 1);
    ai_done_rsp_last_msg_payload = 0;
    ai_done_rsp_flag = 0;
    ai_done_rsp_pending_task_ptr = 0;
    coldtbl_ptr.rsp_task2_pending = 0;

    while (1) {
        osRecvMesg(&ai_done_response_ring, &msg, 1);
        if (g_vi_reset_halt_flag != 0) {
            continue;
        }
        switch (msg->kind) {
        case RSP_SCHED_MSG_GFX_TASK:
            if (coldtbl_ptr.rsp_task_active == 0 && coldtbl_ptr.rsp_task2_pending == 0) {
                g_rsp_active_gfx_task_ptr = msg->msg_ptr_u.ptr_s;
                ai_done_rsp_flag = 1;
                coldtbl_ptr.rsp_task_active = 1;
                prof_start(1);
                msg_delivery_launch_poll_cycle();
            } else {
                ai_done_rsp_last_msg_payload = msg->msg_ptr_u.ptr_s;
            }
            break;
        case RSP_SCHED_MSG_AUDIO_TASK:
            if (coldtbl_ptr.rsp_task2_pending == 0) {
                coldtbl_ptr.rsp_task2_pending = 1;
                if (coldtbl_ptr.rsp_task_active != 0) {
                    osSpTaskYield();
                    ai_done_rsp_pending_task_ptr = msg->msg_ptr_u.ptr_s;
                } else {
                    coldtbl_ptr.rsp_task_state = 2;
                    coldtbl_ptr.rsp_task_active = 1;
                    prof_start(2);
                    osSpTaskLoad(F5_PTR(void, msg->msg_ptr_u.ptr_s));
                    osSpTaskStartGo(msg->msg_ptr_u.ptr_s);
                }
            }
            break;
        case RSP_SCHED_MSG_SP_DONE:
            if (ai_done_rsp_pending_task_ptr != 0) {
                u32 res;
                do {
                    res = osSpTaskYielded(&vi_latch_cfg_entries);
                } while (res >= 2U);
                prof_start(2);
                osSpTaskLoad((void *)((u32)ai_done_rsp_pending_task_ptr));
                osSpTaskStartGo(ai_done_rsp_pending_task_ptr);
                ai_done_rsp_pending_task_ptr = 0;
                if (res == 0) {
                    coldtbl_ptr.rsp_task_state = 0;
                } else {
                    coldtbl_ptr.rsp_task_state = 1;
                }
            } else {
                if (coldtbl_ptr.rsp_task_state == 1) {
                    coldtbl_ptr.rsp_task2_pending = 0;
                    osSendMesg(ai_done_rsp_msgq, 0, 1);
                    prof_end(2);
                    msg_delivery_launch_poll_cycle();
                    coldtbl_ptr.rsp_task_state = 0;
                    continue;
                }
                if (coldtbl_ptr.rsp_task_state == 0) {
                    if (ai_done_rsp_flag != 0) {
                        prof_end(1);
                        ai_done_rsp_flag = 0;
                        osSendMesg(present_barrier_and_frame_record_drain_msgq, 0, 0);
                    }
                    if (coldtbl_ptr.rsp_task2_pending != 0) {
                        prof_end(2);
                        coldtbl_ptr.rsp_task2_pending = 0;
                        osSendMesg(ai_done_rsp_msgq, 0, 0);
                    }
                } else {
                    prof_end(2);
                    coldtbl_ptr.rsp_task2_pending = 0;
                    osSendMesg(ai_done_rsp_msgq, 0, 0);
                    coldtbl_ptr.rsp_task_state = 0;
                }
                if (ai_done_rsp_last_msg_payload != 0) {
                    g_rsp_active_gfx_task_ptr = ai_done_rsp_last_msg_payload;
                    ai_done_rsp_last_msg_payload = 0;
                    prof_start(1);
                    msg_delivery_launch_poll_cycle();
                    ai_done_rsp_flag = 1;
                } else {
                    coldtbl_ptr.rsp_task_active = 0;
                }
            }
            break;
        }
    }
}

void vring_slot_broadcast_and_vi_latch_arm(u32 fb_addr) {
    u32 i;
    u32 bits;
    for (i = 0; i < g_dl_fb_patch_cmd_count; i++) {
        ((SlotRec *)g_dl_fb_patch_cmd_ptrs[i])->dl_word1 = fb_addr;
    }
    bits = VI_SCISSOR_FIELD_EVEN | ((g_vi_current_field != 0) ? VI_SCISSOR_FIELD_ODD : 0);
    for (i = 0; i < g_dl_segment_stack_count; i++) {
        ((SlotRec *)dl_segment_addr_stack[i])->dl_word1 &= ~VI_SCISSOR_FIELD_MASK;
        ((SlotRec *)dl_segment_addr_stack[i])->dl_word1 |= bits;
    }
    osInvalDCache();
    vi_latch_cfg_entries.ucode_boot = (u32)gspF5Indi_Naboo_ucode_start;
    vi_latch_cfg_entries.ucode = (u32)gspF5Indi_Naboo_ucode_start;
    vi_latch_cfg_entries.ucode_boot_size = 0x1000;
    vi_latch_cfg_entries.ucode_data = (u32)gspF5Indi_Naboo_ucode_data;
    coldtbl_ptr.rsp_done_msg_pending = 1;
    coldtbl_ptr.park_msg_pending = 1;
    vi_latch_cfg_entries.data_ptr = dl_cursor_snapshot_w - 8;
}

void attract_state_word_set_a(s32 stored_word)
{
  mix_tweak_word_a_w = stored_word;
}

void attract_state_word_set_b(s32 stored_word)
{
  mix_tweak_word_b_w = stored_word;
}

void fb_display_mode_reinit_cycle(void) {
    extern void osViSetMode();

    ViMode *dst = &vi_mode_block;
    u8 *modes_base = (u8 *)((ViMode *)g_vi_configured_modes);
    s32 mode_byte_off;
    u16 *vstart;

    if (coldtbl_ptr.mode_code_u8 == 0 || coldtbl_ptr.dup_fb_flag != 0) {
        mode_byte_off = (coldtbl_ptr.fb_slot_sel == 0) ? (s32)sizeof(ViMode) : 0;
    } else {
        mode_byte_off = (coldtbl_ptr.fb_slot_sel == 0) ? (s32)(3 * sizeof(ViMode)) : (s32)(2 * sizeof(ViMode));
    }
    *dst = *(ViMode *)(modes_base + mode_byte_off);
    vstart = &vi_mode_block.fldRegs[0].vStartHi;
    F5_U32_LO16(vstart) = F5_U32_HI16(vstart);
    vstart += 10;
    F5_U32_LO16(vstart) = F5_U32_HI16(vstart);
    osViSetMode(&vi_mode_block);
}

void dc0_lock_round(void) {

    g_vi_retrace_wait_pending = 1;
    osRecvMesg(&l7_audio_cmd_worker_port, 0, 1);
    g_vi_retrace_wait_pending = 0;
}

s32 vi_ready_slot_fetch(s32 *out_slot, u16 *out_w, u16 *out_h) {
    s32 i;
    for (i = 0; i < vi_frame_record_table.count; i++) {
        if (vi_frame_record_table.states[i] == VI_SLOT_DISPLAYED) {
            *out_slot = vi_frame_record_table.addrs[i];
            *out_w = coldtbl_ptr.w;
            *out_h = coldtbl_ptr.h;
#ifdef PC_PORT
            /* PC_PORT: N64 RDP renders directly into unified RDRAM so the CPU sees framebuffer pixels immediately; RT64 renders in GPU VRAM, so copy the displayed frame back to guest RDRAM for CPU framebuffer effects. */
            pc_gfx_readback_fb_to_rdram((u32)vi_frame_record_table.addrs[i],
                                        (u32)vi_frame_record_table.addrs[1 - i],
                                        coldtbl_ptr.w, coldtbl_ptr.h);
#endif
            return vi_frame_record_table.addrs[1 - i];
        }
    }
    return 0;
}

s32 coldtbl_wh_frame_size_bytes(void) {
    return coldtbl_ptr.w * coldtbl_ptr.h * 2;
}

void vi_mutex_acquire(void) {

    osRecvMesg(&audio_cmd_ring_lock, 0, 1);
}

void sync_release_pair_post_b(void) {
    extern s32 osSendMesg();

    osSendMesg(&audio_cmd_ring_lock, 0, 0);
}

u32 vi_slot_claim_wait_value(u8 nonblock) {
    for (;;) {
        s32 i;
        for (i = 0; i < vi_frame_record_table.count; i++) {
            if (vi_frame_record_table.states[i] == VI_SLOT_FREE) {
                vi_frame_record_table.states[i] = VI_SLOT_DRAWING;
                heap_tertiary_region_ptr_zero();
                return vi_frame_record_table.addrs[i];
            }
        }
        if (nonblock == 1) {
            break;
        }
        dc0_lock_round();
    }
    return 0;
}

void present_head_barrier(void) {
    s32 i;
    for (i = 0; i < vi_frame_record_table.count; i++) {
        if (vi_frame_record_table.states[i] == VI_SLOT_DRAWING) {
            vi_frame_record_table.states[i] = VI_SLOT_DRAWN;
            break;
        }
    }
}

void mix_tweak_word_pair_zero(void) {
    mix_tweak_word_b_w = 0;
    mix_tweak_word_a_w = mix_tweak_word_b_w;
}

void fb_reinit_then_dc0_lock_sequence(void)

{
  fb_display_mode_reinit_cycle();
  dc0_lock_round();
  return;
}

void post_vi_ring_type2_msg(s32 msgPayload) {
    extern s32 osSendMesg();

    vi_ring_type2_msg_msgq.kind = RSP_SCHED_MSG_AUDIO_TASK;
    vi_ring_type2_msg_msgq.msg_ptr_u.ptr_s = msgPayload;
    osSendMesg(&ai_done_response_ring, &vi_ring_type2_msg_msgq, 1);
}

s32 vi_free_slot_wait_value(void) {
    while (1) {
        s32 slotIdx;
        for (slotIdx = 0; slotIdx < vi_frame_record_table.count; slotIdx++) {
            if (vi_frame_record_table.states[slotIdx] == VI_SLOT_FREE) {
                return vi_frame_record_table.addrs[slotIdx];
            }
        }
        dc0_lock_round();
    }
}

void vi_mutex_static_init(void) {
    extern s32 osSendMesg();

    osCreateMesgQueue(&audio_cmd_ring_lock, &audio_cmd_ring_lock_buf, 1);
    osSendMesg(&audio_cmd_ring_lock, 0, 0);
}

void msg_delivery_launch_poll_cycle(void) {
    extern void osSpTaskStartGo();

    osSpTaskLoad((TaskDesc *)g_rsp_active_gfx_task_ptr);
    while (__osSpDeviceBusy() != 0) {
    }
    while (__osSpRawStartDma(1, SP_DMEM_START, ((TaskDesc *)g_rsp_active_gfx_task_ptr)->dma_dram_addr_u32, ((TaskDesc *)g_rsp_active_gfx_task_ptr)->dma_xfer_len_u32) == -1) {
    }
    osSpTaskStartGo((TaskDesc *)g_rsp_active_gfx_task_ptr);
}

void rs3d_overlay_park_dispatch_daemon(void) {
    extern s32 osSendMesg();

    osCreateMesgQueue(&rs3d_park_event_msgq, &rs3d_overlay_park_msgq_buf, 1);
    osSetEventMesg(OS_EVENT_DP_ID, &rs3d_park_event_msgq, 0);
    osCreateMesgQueue(&present_barrier_msgq, &present_barrier_msgq_buf, 1);
    while (1) {
        osRecvMesg(&rs3d_park_event_msgq, 0, 1);
        if (coldtbl_ptr.park_msg_pending != 0) {
            osSendMesg(&present_barrier_msgq, 0, 0);
        }
        coldtbl_ptr.park_msg_flag = 0;
        if (scene_bundle_arm_p != 0) {
            F5_CALL_VOID_FN(scene_bundle_arm_p);
        }
    }
}

void dp_event_daemon(void) {

    osCreateMesgQueue(&g_dp_event_msgq, &g_dp_event_msgq_buf, 1);
    osSetEventMesg(OS_EVENT_SP_BREAK_ID, &g_dp_event_msgq, 0);
    while (1) {
        osRecvMesg(&g_dp_event_msgq, 0, 1);
        sp_status_set(SP_CLR_INTR_SSTEP);
    }
}
