/* Merged Pure-C TU: overlay/ui/ui_jpeg_screen (2 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"

typedef struct BfTexStreamCfg {
    /* 0x00 */ u8 w;
    /* 0x01 */ u8 h;
    /* 0x02 */ u8 mode;
    /* 0x03 */ u8 color_fmt;
    /* 0x04 */ u16 pad_04;
    /* 0x06 */ u8 flags_byte;
    /* 0x07 */ u8 pad_07;
    /* 0x08 */ u8 pad_08[0x18];
} BfTexStreamCfg;
typedef struct BfTexStreamReq {
    /* 0x00 */ u16 count;
    /* 0x02 */ u16 pad_02;
               F5_PTR_CELL(void) name_ptr;
    /* 0x08 */ u16 w;
    /* 0x0A */ u16 h;
    /* 0x0C */ u32 flags;
    /* 0x10 */ u32 aux_src;
    /* 0x14 */ u16 base_idx;
    /* 0x16 */ u16 pad_16;
} BfTexStreamReq;
typedef struct BfTexStreamMsg {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 kind;
    /* 0x10 */ s32 seq;
               F5_PTR_CELL(BfTexStreamReq) req;
} BfTexStreamMsg;
typedef struct BfTexMatEntry {
    /* 0x00 */ u16 pad_00;
    /* 0x02 */ u16 inst_idx;
} BfTexMatEntry;
typedef struct BfInstRec {
    /* 0x00 */ u8 pad_00[0x8];
               F5_PTR_CELL(u8) buf;
    /* 0x0C */ u8 pad_0c[0x1C];
} BfInstRec;

extern s32 g_boot_arg_ptr;
extern u8 g_jpeg_stream_exit_msg[0xC];
extern s32 g_jpeg_stream_task;
extern BfTexStreamMsg g_jpeg_stream_start_msg;
extern BfTexStreamMsg g_jpeg_stream_req_msg;
extern BfTexStreamMsg g_jpeg_stream_quit_msg;
extern s32 g_jpeg_stream_done_queue;
extern F5_PTR_CELL(u16) g_ui_string_table_offsets;
extern F5_PTR_CELL(BfTexMatEntry) texmat_table;
extern F5_PTR_CELL(BfInstRec) inst_rec_tbl;
extern s32 g_jpeg_stream_next_seq;
extern s32 g_jpeg_stream_done_seq;

extern s32 engine_task_alloc(s32, s32, u8, void *);
extern void engine_task_start(s32);
extern void drive_completion_release(F5_RET_ABI(u32, s32), F5_RET_ABI(u32, s32), void *, s32);
extern s32 drive_sync_wait_result(s32);
extern void engine_task_destroy(s32);
extern void *queue_sync_acquire_gate(s32);
extern void mem_zero_dcache(void *, s32);
extern void osCreateMesgQueue(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
extern void name_table_entry_walk(char *, void *);
extern s32 jpeg_open(char *, BfTexStreamCfg *, u8 *);
extern void jpeg_destroy_context(s32);
extern void jpeg_decode_tile(s32, u8 *, s32);
extern s32 fx_rand_int(void);

extern F5_PTR_CELL(void) g_jpeg_stream_done_buf;

void jpeg_stream_thread(s32 *sync) {

    char name[64];
    BfTexStreamCfg cfg;
    u32 info;
    s32 aux_ctx = 0;
    s32 main_ctx = 0;
    u16 idx = 0;
    s32 seq = 0;
    BfTexStreamReq *req;
    BfTexStreamMsg *msg;
    BfInstRec *rec;

    drive_sync_wait_result(*sync);
    mem_zero_dcache(&cfg, 0x20);
    cfg.flags_byte = 0;
    cfg.mode = 0x10;
    __builtin_memcpy(name, "<NONE>", 7);

    for (;;) {
        msg = (BfTexStreamMsg *)queue_sync_acquire_gate(*sync);
        if (msg != NULL) {
            if (msg->kind == 1) {
                goto done;
            }
            if (msg->kind == 2) {
                if (aux_ctx != 0) {
                    jpeg_destroy_context(aux_ctx);
                }
                if (main_ctx != 0) {
                    jpeg_destroy_context(main_ctx);
                }
                req = F5_PTR_GET(msg->req, BfTexStreamReq);
                cfg.color_fmt = ((req->flags & 7) != 0) ? (F5_U32_B3(&req->flags) & 7) : 2;
                cfg.w = F5_U16_LO8(&req->w);
                cfg.h = F5_U16_LO8(&req->h);
                name_table_entry_walk(name, F5_PTR_GET(req->name_ptr, void));
                main_ctx = jpeg_open(name, &cfg, (u8 *)&info);
                if (req->aux_src != 0) {
                    cfg.color_fmt = (req->flags & 0x08000000) ? 4 : 5;
                    aux_ctx = jpeg_open((char *)req->aux_src, &cfg, (u8 *)&info);
                }
                idx = 0;
                seq = msg->seq;
            }
        }
        if (main_ctx != 0) {
            rec = &F5_PTR_GET(inst_rec_tbl, BfInstRec)[F5_PTR_GET(texmat_table, BfTexMatEntry)[F5_PTR_GET(g_ui_string_table_offsets, u16)[req->base_idx + idx]].inst_idx];
            idx++;
            jpeg_decode_tile(main_ctx, F5_PTR_GET(rec->buf, u8), 1);
            if (aux_ctx != 0) {
                jpeg_decode_tile(aux_ctx, F5_PTR_GET(rec->buf, u8) + 0x800, 1);
            }
            if (idx == req->count) {
                if (aux_ctx != 0) {
                    jpeg_destroy_context(aux_ctx);
                }
                jpeg_destroy_context(main_ctx);
                aux_ctx = 0;
                main_ctx = 0;
                g_jpeg_stream_done_seq = seq;
                osSendMesg(&g_jpeg_stream_done_queue, ((void *)F5_PTR_GET(g_jpeg_stream_done_buf, void)), 0);
            }
        }
    }

done:
    if (aux_ctx != 0) {
        jpeg_destroy_context(aux_ctx);
    }
    if (main_ctx != 0) {
        jpeg_destroy_context(main_ctx);
    }
    mem_zero_dcache(g_jpeg_stream_exit_msg, 0xC);
    drive_completion_release(*sync, g_boot_arg_ptr, g_jpeg_stream_exit_msg, 0);
    while (1) {
    }
}

void jpeg_stream_start(u8 priority) {

    s32 task = engine_task_alloc(4, 0x800, priority, jpeg_stream_thread);
    g_jpeg_stream_task = task;
    engine_task_start(task);
    mem_zero_dcache(&g_jpeg_stream_done_queue, 0x18);
    mem_zero_dcache(&g_jpeg_stream_done_buf, 4);
    osCreateMesgQueue(&g_jpeg_stream_done_queue, &g_jpeg_stream_done_buf, 1);
    mem_zero_dcache(&g_jpeg_stream_start_msg, 0x18);
    g_jpeg_stream_start_msg.kind = 0;
    drive_completion_release(g_boot_arg_ptr, g_jpeg_stream_task, &g_jpeg_stream_start_msg, 0);
}

void jpeg_stream_stop(void) {
    g_jpeg_stream_quit_msg.kind = 1;
    drive_completion_release(g_boot_arg_ptr, g_jpeg_stream_task, &g_jpeg_stream_quit_msg, 0);
    drive_sync_wait_result(g_boot_arg_ptr);
    engine_task_destroy(g_jpeg_stream_task);
}

s32 jpeg_stream_request(BfTexStreamReq *tex) {
    extern s32 osRecvMesg(void *, void *, s32);

    s32 seq;

    while (osRecvMesg(&g_jpeg_stream_done_queue, &g_jpeg_stream_done_buf, 0) != -1) {
    }
    seq = g_jpeg_stream_next_seq;
    g_jpeg_stream_req_msg.kind = 2;
    F5_PTR_SET(g_jpeg_stream_req_msg.req, BfTexStreamReq, tex);
    g_jpeg_stream_req_msg.seq = seq;
    drive_completion_release(g_boot_arg_ptr, g_jpeg_stream_task, &g_jpeg_stream_req_msg, 0);
    g_jpeg_stream_next_seq += (fx_rand_int() & 0x3F) + 1;
    return seq;
}

s32 jpeg_stream_is_done(s32 req_seq) {
    return g_jpeg_stream_done_seq == req_seq;
}

void jpeg_stream_wait(void) {
    extern s32 osRecvMesg();

    osRecvMesg(&g_jpeg_stream_done_queue, &g_jpeg_stream_done_buf, 1);
}
