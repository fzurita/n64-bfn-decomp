/* Merged Pure-C TU: main/io/drive_mount (2 TUs, profile=gcc2951_w32_o2_r4k_asn64) */
#include "f5_main_types.h"
#include "f5_main_ext_types.h"

/* Drive DMA, directory-entry, ring-slot, and command constants */
#define DRIVE_DMA_MAX_CHUNK         0x4000
#define DRIVE_PI_MGR_PRI            0x96
#define DRIVE_DIR_HEAP_FLAGS        0x80
#define DRIVE_WORKER_STACK_SIZE     0x1000
#define DRIVE_WORKER_TASK_PRI       0x20
#define DRIVE_DCACHE_LINE_SIZE      0x10
#define DRIVE_DCACHE_LINE_MASK      0xF
#define DRIVE_DCACHE_LINE_MASK_U    0xFU
#define DRIVE_DIR_NAME_MAX_LEN      0x10
#define DRIVE_DIR_FLAG_SUBDIR       0x80
#define DRIVE_DIR_FLAG_UNCOMP_EXT   0x44
#define DRIVE_ODD_BUF_SIZE          0x10
#define DRIVE_ZLIB_CHUNK_SIZE       0x1000
#define DRIVE_ZLIB_CHUNK_SIZE_U     0x1000U
#define DRIVE_ZLIB_CHUNK_OVERFLOW_U 0x1001U
#define DRIVE_ZSTREAM_SIZE          0x38
#define DRIVE_HDR_SIZE_MASK         0x7FFFFFFF
#define DRIVE_MSGQ_ALLOC_SIZE       0x1C
#define DRIVE_MSGQ_BUF_OFFSET       0x18

#define DRIVE_SLOT_FLAG_OUT_INIT    0x0200
#define DRIVE_SLOT_FLAG_TAIL_DMA    0x0400
#define DRIVE_SLOT_FLAG_TAIL_PEND   0x0800
#define DRIVE_SLOT_FLAG_SEEK_START  0x1000
#define DRIVE_SLOT_FLAG_INFLATE     0x2000
#define DRIVE_SLOT_FLAG_ZLIB_INIT   0x4000
#define DRIVE_SLOT_FLAG_DMA_ACTIVE  0x8000
#define DRIVE_SLOT_FLAG_DMA_TAIL    (DRIVE_SLOT_FLAG_DMA_ACTIVE | DRIVE_SLOT_FLAG_TAIL_DMA)
#define DRIVE_SLOT_CLEAR_OUT_INIT   0xFDFF
#define DRIVE_SLOT_CLEAR_TAIL_DMA   0xFBFF
#define DRIVE_SLOT_CLEAR_TAIL_PEND  0xF7FF
#define DRIVE_SLOT_CLEAR_INFLATE    0xDFFF
#define DRIVE_SLOT_CLEAR_DMA_ACTIVE 0x7FFF

#define DRIVE_CMD_OP_OPEN           0x8000
#define DRIVE_CMD_OP_CLOSE          0x8001
#define DRIVE_CMD_OP_READ           0x8002
#define DRIVE_REPLY_STATUS_SYNC     0x80FF
#define DRIVE_REPLY_STATUS_ASYNC    0xFFFF

extern u32 drive_max_chunk_w;
extern MsgQ spawn_boot_asset_tasks_msgq[8];
extern s32 spawn_boot_asset_tasks_msgq_buf_first[8];
extern s32 boot_asset_task_msgq;
extern s32 spawn_boot_asset_tasks_msgq_buf_second;
extern s32 g_pi_mgr_cmd_queue;
extern s32 g_pi_mgr_cmd_buf;
extern DriveHandle drive_handle_table[16];
extern s32 boot_asset_idx;
extern s32 drive_slot_countdown_w;
extern volatile u8 g_drive_dma_busy_flag;
extern u32 drive_dir_table_base;
extern u8 boot_asset_tasks_byte_buffer[];
extern u8 g_drive_dir_table_rom_addr[];
extern u8 g_drive_blob_data_rom_addr[];
extern u32 drive_blob_data_base;
extern u32 drive_ring_handle;
extern u8 g_drive_worker_task_name[];
extern s32 rom_read_complete_sync;
extern s32 rom_read_complete_msgq_buf;
extern u32 drive_boot_tasks_table[8];
extern u32 drive_dma_slot_request_table[8];
extern u32 drive_boot_tasks_table_first[8];
extern u32 g_drive_dma_slot_rem_bytes[8];
extern u32 drive_slot_read_offsets[8];
extern u32 drive_slot_transferred_bytes[8];
extern MsgQ msg_q_table[8];
extern u8 dir_tree_entry_name_byte_buffer[];
extern signed char g_drive_task_ring_tail_idx;
extern u8 drive_dispatch_counter;
extern DriveRingSlot g_drive_task_ring_slots[];
extern s8 drive_worker_head_index;
extern s32 inst_rec_table_author_ptr_value;
extern u8 drive_free_slot_count;
extern DriveCmdRec drive_cmd_stage_records_tbl[8];
extern s32 rom_dma_request_queue;

extern s32 osSendMesg();
extern void osCreatePiManager(s32, void *, void *, s32);
extern void * heap_alloc(u32, u16);
extern void secondary_task_bootstrap(void);
extern void *engine_task_alloc_thunk(u32, s32, u8, void (*)(void *), void *);
extern void engine_task_start(void *);
extern void osYieldThread(void);
extern s32 drive_dma_completion_release_cycle(void);
extern void name_table_entry_walk(u8 *, DriveSlot *);
extern s32 get_string_length(u8 *);
extern void dir_name_entry_walk(u8 *, u8 *);
extern u8 *str_char_search(u8 *, s32);
extern void record_name_field_copy(u8 *, u8 *, s32);
extern s32 string_compare_max_len_bound(u8 *, u8 *, s32);
extern void heap_free();
extern void c_memcpy(void *, const void *, s32);
extern void inflateEnd(void *);
extern void inflateInit_(void *, void *, s32);
extern s32 inflate(void *, s32);
extern s32 queue_sync_acquire_gate(void *);
extern s32 string_compare_strlen_bound(u8 *, u8 *);
extern void *engine_task_self(void);
extern void mem_zero_dcache();
s32 drive_dma_read_slot_request(u32 slotCmdWord, u8 *pBuf, u32 byteCountWord);
void drive_dma_remainder_chunk_pump(s32 slot);
/* [pc_port H18] GNU ld --wrap does not intercept intra-TU calls */
extern s32 __wrap_drive_dma_read_slot_request(u32 slotCmdWord, u8 *pBuf, u32 byteCountWord);
extern void __wrap_drive_dma_remainder_chunk_pump(s32 slot);
void drive_task_ring_worker_loop(s32 *pQueueWord);
s32 drive_handle_position_compute(s32 handleIdx);
void msgq_sync_init_pair(void *queue_base);

void spawn_boot_asset_tasks(void)
{
        extern DriveSlot drive_slot_entries[];
        extern s32 drive_dir_entry_count;
        extern s32 drive_task_completion_msgq;
        extern void osCreateMesgQueue(void *, void *, s32);

    u32 i;
    s32 slot;
    drive_max_chunk_w = DRIVE_DMA_MAX_CHUNK;
    for (i = 0; (s32)i < 8; i++)
    {
        osCreateMesgQueue(&spawn_boot_asset_tasks_msgq[i], &spawn_boot_asset_tasks_msgq_buf_first[i], 1);
    }

    osCreateMesgQueue(&boot_asset_task_msgq, &spawn_boot_asset_tasks_msgq_buf_second, 1);
    osSendMesg(&boot_asset_task_msgq, 1, 0);
    osCreatePiManager(DRIVE_PI_MGR_PRI, &g_pi_mgr_cmd_queue, &g_pi_mgr_cmd_buf, 8);
    for (i = 1; (s32)i >= 0; i--)
    {
        drive_slot_entries[i].active = 0;
    }

    for (i = 15; (s32)i >= 0; i--)
    {
        drive_handle_table[i].active = 0;
    }

    i = (u32) boot_asset_tasks_byte_buffer;
    boot_asset_idx = 0;
    drive_slot_countdown_w = 8;
    g_drive_dma_busy_flag = 0;
    drive_dir_entry_count = i >> 5;
    drive_dir_table_base = (u32)heap_alloc(i, DRIVE_DIR_HEAP_FLAGS);
    slot = __wrap_drive_dma_read_slot_request(g_drive_dir_table_rom_addr, (void *)drive_dir_table_base, i);
    __wrap_drive_dma_remainder_chunk_pump(slot);
    drive_blob_data_base = (u32)g_drive_blob_data_rom_addr;
    msgq_sync_init_pair(&drive_task_completion_msgq);
    secondary_task_bootstrap();
    drive_ring_handle = F5_PTR_ADDR(engine_task_alloc_thunk(8, DRIVE_WORKER_STACK_SIZE, DRIVE_WORKER_TASK_PRI, drive_task_ring_worker_loop, g_drive_worker_task_name));
    engine_task_start(F5_PTR(void, drive_ring_handle));
    osCreateMesgQueue(&rom_read_complete_sync, &rom_read_complete_msgq_buf, 1);
}

s32 drive_dma_read_slot_request(u32 slotCmdWord, u8 *pBuf, u32 byteCountWord) {
    extern s32 osRecvMesg();
    extern void os_writeback_dcache(void *, u32);
    extern void os_inval_dcache(void *, u32);
    extern s32 osPiStartDma(void *, s32, s32, u32, void *, u32, void *);

    s32 slot;
    u32 chunk;

    osRecvMesg(&boot_asset_task_msgq, 0, 1);
    slot = boot_asset_idx;
    boot_asset_idx = (slot + 1) % 8;
    chunk = byteCountWord;
    if (drive_max_chunk_w < chunk) {
        chunk = drive_max_chunk_w;
    }
    drive_boot_tasks_table[slot] = (u32)pBuf;
    drive_dma_slot_request_table[slot] = byteCountWord;
    drive_boot_tasks_table_first[slot] = slotCmdWord;
    g_drive_dma_slot_rem_bytes[slot] = byteCountWord;
    drive_slot_read_offsets[slot] = 0;
    drive_slot_transferred_bytes[slot] = chunk;
    while (drive_dma_completion_release_cycle() != 0) {
        osYieldThread();
    }
    g_drive_dma_busy_flag = 0;
    if (chunk & DRIVE_DCACHE_LINE_MASK) {
        os_writeback_dcache(pBuf + (chunk & ~DRIVE_DCACHE_LINE_MASK_U), DRIVE_DCACHE_LINE_SIZE);
    }
    os_inval_dcache(pBuf, chunk);
    osPiStartDma(&msg_q_table[slot], 0, 0, slotCmdWord, pBuf, chunk, &spawn_boot_asset_tasks_msgq[slot]);
    g_drive_dma_busy_flag = 1;
    drive_slot_countdown_w--;
    osSendMesg(&boot_asset_task_msgq, 1, 1);
    return slot;
}

void drive_dma_remainder_chunk_pump(s32 slot) {
    extern s32 osRecvMesg();
    extern void os_writeback_dcache(void *, u32);
    extern void os_inval_dcache(void *, u32);
    extern s32 osPiStartDma(void *, s32, s32, u32, void *, u32, void *);

    do {
        u32 rem;
        u32 off;
        u32 chunk;
        u8 *dst;
        u32 src;

        osRecvMesg(&spawn_boot_asset_tasks_msgq[slot], 0, 1);
        g_drive_dma_busy_flag = 0;
        rem = g_drive_dma_slot_rem_bytes[slot] - drive_slot_transferred_bytes[slot];
        off = drive_slot_read_offsets[slot] + drive_slot_transferred_bytes[slot];
        g_drive_dma_slot_rem_bytes[slot] = rem;
        drive_slot_read_offsets[slot] = off;
        if (rem == 0) {
            break;
        }
        chunk = rem;
        if (drive_max_chunk_w < chunk) {
            chunk = drive_max_chunk_w;
        }
        drive_slot_transferred_bytes[slot] = chunk;
        dst = ((u8 *)drive_boot_tasks_table[slot]) + off;
        src = drive_boot_tasks_table_first[slot] + off;
        while (drive_dma_completion_release_cycle() != 0) {
            osYieldThread();
        }
        if (chunk & DRIVE_DCACHE_LINE_MASK) {
            os_writeback_dcache(dst + (chunk & ~DRIVE_DCACHE_LINE_MASK_U), DRIVE_DCACHE_LINE_SIZE);
        }
        os_inval_dcache(dst, chunk);
        osPiStartDma(&msg_q_table[slot], 0, 0, src, dst, chunk, &spawn_boot_asset_tasks_msgq[slot]);
        g_drive_dma_busy_flag = 1;
    } while (g_drive_dma_slot_rem_bytes[slot] != 0);
    drive_slot_countdown_w++;
    drive_dma_completion_release_cycle();
}

s32 drive_dma_single_chunk_step(s32 slot) {
    extern s32 osRecvMesg();
    extern void os_writeback_dcache(void *, u32);
    extern void os_inval_dcache(void *, u32);
    extern s32 osPiStartDma(void *, s32, s32, u32, void *, u32, void *);

    if (osRecvMesg(&spawn_boot_asset_tasks_msgq[slot], 0, 1) != -1) {
        u32 rem;
        u32 off;
        g_drive_dma_busy_flag = 0;
        rem = g_drive_dma_slot_rem_bytes[slot] - drive_slot_transferred_bytes[slot];
        off = drive_slot_read_offsets[slot] + drive_slot_transferred_bytes[slot];
        g_drive_dma_slot_rem_bytes[slot] = rem;
        drive_slot_read_offsets[slot] = off;
        if (rem != 0) {
            u32 chunk = rem;
            u8 *dst;
            u32 src;
            if (drive_max_chunk_w < chunk) {
                chunk = drive_max_chunk_w;
            }
            dst = ((u8 *)drive_boot_tasks_table[slot]) + off;
            src = drive_boot_tasks_table_first[slot] + off;
            drive_slot_transferred_bytes[slot] = chunk;
            while (drive_dma_completion_release_cycle() != 0) {
                osYieldThread();
            }
            if (chunk & DRIVE_DCACHE_LINE_MASK) {
                os_writeback_dcache(dst + (chunk & ~DRIVE_DCACHE_LINE_MASK_U), DRIVE_DCACHE_LINE_SIZE);
            }
            os_inval_dcache(dst, chunk);
            osPiStartDma(&msg_q_table[slot], 0, 0, src, dst, chunk, &spawn_boot_asset_tasks_msgq[slot]);
            g_drive_dma_busy_flag = 1;
            return 0;
        }
        drive_slot_countdown_w++;
        drive_dma_completion_release_cycle();
        return 1;
    }
    return 0;
}

DirNode *dir_tree_find_entry_by_name(s32 dirIdxWord, u8 *pNameToFind) {
    extern DriveSlot drive_slot_entries[];

    u8 buf[256];
    u8 part[64];
    DirNode *dir;
    s32 rem;
    u8 *cur;
    u8 *slash;

    name_table_entry_walk(buf, &drive_slot_entries[dirIdxWord]);
    if (buf[0] != 0 && buf[get_string_length(buf) - 1] != '/') {
        dir_name_entry_walk(buf, dir_tree_entry_name_byte_buffer);
    }
    dir_name_entry_walk(buf, pNameToFind);
    dir_name_entry_walk(buf, dir_tree_entry_name_byte_buffer);

    dir = F5_PTR(void, drive_slot_entries[dirIdxWord].image_buf);
    rem = drive_slot_entries[dirIdxWord].node_count;
    cur = buf;
    slash = str_char_search(cur, '/');
    record_name_field_copy(part, cur, slash - cur);
    part[slash - cur] = 0;
    cur = slash + 1;

    do {
        if (string_compare_max_len_bound(part, dir->name, DRIVE_DIR_NAME_MAX_LEN) != 0) {
            if (dir->flags & DRIVE_DIR_FLAG_SUBDIR) {
                u32 skip = dir->size >> 5;
                dir += skip;
                rem -= skip;
            } else {
                dir++;
                rem--;
            }
        } else {
            if (dir->flags & DRIVE_DIR_FLAG_SUBDIR) {
                rem = dir->size >> 5;
                slash = str_char_search(cur, '/');
                dir++;
                record_name_field_copy(part, cur, slash - cur);
                part[slash - cur] = 0;
                cur = slash + 1;
                rem--;
            } else {
                return dir;
            }
        }
    } while (rem > 0);
    return 0;
}

s32 drive_task_ring_stage_by_kind(TaskArg *taskArgPtr) {
    signed char idx = g_drive_task_ring_tail_idx;

    g_drive_task_ring_tail_idx = (idx + 1) % 8;
    drive_dispatch_counter--;
    g_drive_task_ring_slots[idx].active = 1;
    g_drive_task_ring_slots[idx].slot_seq_no = 0;
    F5_PTR_STORE(&g_drive_task_ring_slots[idx].req, TaskArg, taskArgPtr);
    switch (taskArgPtr->kind) {
    case DRIVE_TASK_OPEN:
        g_drive_task_ring_slots[idx].kind = 0;
        break;
    case DRIVE_TASK_CLOSE:
        g_drive_task_ring_slots[idx].kind = 1;
        break;
    case DRIVE_TASK_READ:
        g_drive_task_ring_slots[idx].kind = 2;
        g_drive_task_ring_slots[idx].flags = 0;
        g_drive_task_ring_slots[idx].buf48 = 0;
        break;
    }
    return 1;
}

void drive_handle_slot_allocate(u32 *handleIdxOut) {
    u32 slotIdx;
    DriveRingReq *mountRecPtr;

    for (slotIdx = 0; slotIdx < 16; slotIdx++) {
        if (drive_handle_table[slotIdx].active == 0) {
            break;
        }
    }
    drive_handle_table[slotIdx].active = 1;
    mountRecPtr = ((DriveRingReq *)g_drive_task_ring_slots[drive_worker_head_index].req);
    drive_handle_table[slotIdx].file = mountRecPtr->part.handle_idx;
    drive_handle_table[slotIdx].slot_idx = mountRecPtr->part.arg_word;
    *handleIdxOut = slotIdx;
}

s32 inst_rec_table_author_family(u8 *pStatusOutByte) {
    extern DriveSlot drive_slot_entries[];

    s32 head = drive_worker_head_index;
    DriveRingReq *req = F5_PTR(DriveRingReq, g_drive_task_ring_slots[head].req);
    DriveRingSlot *slot;
    DriveReqPart *req_part;
    DriveHandle *handle;
    DriveFile *file;
    u8 *p;

    handle = &drive_handle_table[req->part.handle_idx];
    *pStatusOutByte = 0;
    slot = &g_drive_task_ring_slots[head];
    req_part = &req->part;
    file = (F5_PTR_LOAD(&handle->file, DriveFile));
    if (file->stored_size == -1 || (file->flags & 4)) {
        if (drive_slot_entries[handle->slot_idx].read_inhibit != 0) {
            return 0;
        }
        if (slot->flags & DRIVE_SLOT_FLAG_DMA_ACTIVE) {
            if (drive_dma_single_chunk_step(slot->dma_slot) == 1) {
                if (slot->odd_flag == 0) {
                    return 1;
                }
                if (slot->flags & DRIVE_SLOT_FLAG_TAIL_DMA) {
                    c_memcpy(F5_PTR(u8, req_part->buf_ptr_u.p), F5_PTR(const void, slot->buf48), 1);
                    heap_free(slot->buf48);
                    slot->buf48 = 0;
                    return 1;
                }
                slot->flags = (slot->flags & DRIVE_SLOT_CLEAR_DMA_ACTIVE) | DRIVE_SLOT_FLAG_TAIL_PEND;
                return 0;
            }
            return 0;
        }
        if (slot->flags & DRIVE_SLOT_FLAG_TAIL_PEND) {
            DriveFile *odd_file;
            s32 sidx;
            u32 len;
            u32 buf = heap_alloc(DRIVE_ODD_BUF_SIZE, 8U);
            u32 off = req_part->arg_word - 1;
            slot->buf48 = buf;
            len = req_part->len;
            p = F5_PTR(u8, req_part->buf_ptr_u.p);
            odd_file = (F5_PTR_LOAD(&handle->file, DriveFile));
            req_part->arg_word = off + len;
            sidx = handle->slot_idx;
            p = p + (len - 1);
            req_part->buf_ptr_u.p = (u32)p;
            slot->flags |= DRIVE_SLOT_FLAG_DMA_TAIL;
            slot->dma_slot = __wrap_drive_dma_read_slot_request(
                drive_slot_entries[sidx].blob_base + odd_file->file_off + req_part->arg_word,
                slot->buf48, 8);
        } else {
            slot->odd_flag = req_part->len & 1;
            if (req_part->len == 1) {
                u32 buf = heap_alloc(DRIVE_ODD_BUF_SIZE, 8U);
                u16 fl = slot->flags;
                s32 addr = drive_slot_entries[handle->slot_idx].blob_base + (F5_PTR_LOAD(&handle->file, DriveFile))->file_off + req_part->arg_word;
                slot->buf48 = buf;
                slot->flags = fl | DRIVE_SLOT_FLAG_DMA_TAIL;
                slot->dma_slot = __wrap_drive_dma_read_slot_request(addr, buf, 8);
            } else {
                slot->flags |= DRIVE_SLOT_FLAG_DMA_ACTIVE;
                slot->dma_slot = __wrap_drive_dma_read_slot_request(
                    drive_slot_entries[handle->slot_idx].blob_base + file->file_off + req_part->arg_word,
                    *(u32 *)&req_part->buf_ptr_u.p, req_part->len - slot->odd_flag);
            }
        }
        return 0;
    }

    if (drive_slot_entries[handle->slot_idx].read_inhibit != 0) {
        return 0;
    }
    {
    u16 fl = slot->flags;
    if (!(fl & DRIVE_SLOT_FLAG_ZLIB_INIT)) {
        DriveFile *zfile;
        s32 odd;
        u32 buf;
        slot->flags = fl | DRIVE_SLOT_FLAG_ZLIB_INIT;
        buf = heap_alloc(DRIVE_ZLIB_CHUNK_SIZE, 8U);
        zfile = (F5_PTR_LOAD(&handle->file, DriveFile));
        slot->rom_pos = drive_slot_entries[handle->slot_idx].blob_base + zfile->file_off;
        slot->dma_off = 0;
        odd = zfile->stored_size & 1;
        slot->odd_flag = odd;
        slot->dma_rem = ((zfile->stored_size + 1) >> 1) * 2;
        slot->buf48 = buf;
        slot->last_dma = 0;
        slot->out_pos = 0;
        slot->prev_total_out = 0;
        slot->out_rem = F5_PTR(DriveRingReq, slot->req)->part.len;
        if (req_part->arg_word != 0) {
            slot->flags |= DRIVE_SLOT_FLAG_SEEK_START;
        } else {
            slot->flags |= DRIVE_SLOT_FLAG_OUT_INIT;
        }
        slot->zalloc = 0;
        slot->zfree = 0;
        slot->z_opaque = 0;
        inflateInit_(&slot->next_in, &inst_rec_table_author_ptr_value, DRIVE_ZSTREAM_SIZE);
        fl = slot->flags;
    }
    if (fl & DRIVE_SLOT_FLAG_INFLATE) {
        DriveRingReq *r2 = F5_PTR(DriveRingReq, slot->req);
        u32 out_pos = slot->out_pos;
        u32 target = r2->part.arg_word;
        u32 req_len = r2->part.len;
        if (out_pos < target) {
            s32 ok;
            s32 total_out;
            if (!(fl & DRIVE_SLOT_FLAG_TAIL_PEND)) {
                u32 rem = target - out_pos;
                if (req_len < rem) {
                    rem = req_len;
                }
                slot->chunk_len = rem;
                if (rem >= DRIVE_ZLIB_CHUNK_OVERFLOW_U) {
                    slot->chunk_len = DRIVE_ZLIB_CHUNK_SIZE_U;
                }
                slot->next_out =(u32)( F5_PTR(DriveRingReq, slot->req)->part.buf_ptr_u.p);
                slot->avail_out = slot->chunk_len;
            } else {
                slot->flags = fl & DRIVE_SLOT_CLEAR_TAIL_PEND;
            }
            if (slot->flags & DRIVE_SLOT_FLAG_TAIL_DMA) {
                slot->flags &= DRIVE_SLOT_CLEAR_TAIL_DMA;
                slot->next_out =(u32)( F5_PTR(DriveRingReq, slot->req)->part.buf_ptr_u.p);
                slot->avail_out = slot->chunk_len;
            }
            ok = (u32)inflate(&slot->next_in, 1) < 2U;
            total_out = slot->total_out;
            slot->out_pos += total_out - slot->prev_total_out;
            slot->prev_total_out = total_out;
            if (ok) {
                if (slot->avail_in == 0) {
                    if (slot->avail_out != 0) {
                        slot->flags |= DRIVE_SLOT_FLAG_TAIL_PEND;
                    }
                    slot->flags &= DRIVE_SLOT_CLEAR_INFLATE;
                }
                if (slot->avail_out == 0) {
                    slot->next_out =(u32)( F5_PTR(DriveRingReq, slot->req)->part.buf_ptr_u.p);
                    slot->avail_out = slot->chunk_len;
                }
                if (slot->out_pos >= target) {
                    slot->flags |= DRIVE_SLOT_FLAG_OUT_INIT;
                }
                return 0;
            }
        } else {
            s32 zret;
            s32 total_out;
            s32 delta;
            if (fl & DRIVE_SLOT_FLAG_OUT_INIT) {
                slot->flags = fl & DRIVE_SLOT_CLEAR_OUT_INIT;
                p = F5_PTR(u8, r2->part.buf_ptr_u.p);
                slot->next_out =(u32)( p);
            }
            if (slot->avail_out == 0) {
                u32 rem = slot->out_rem;
                if (rem >= DRIVE_ZLIB_CHUNK_OVERFLOW_U) {
                    rem = DRIVE_ZLIB_CHUNK_SIZE;
                }
                slot->avail_out = rem;
            }
            zret = inflate(&slot->next_in, 1);
            total_out = slot->total_out;
            delta = total_out - slot->prev_total_out;
            slot->out_rem -= delta;
            slot->out_pos += delta;
            slot->prev_total_out = total_out;
            if ((u32)zret < 2U) {
                if (slot->avail_in == 0) {
                    slot->flags &= DRIVE_SLOT_CLEAR_INFLATE;
                }
                if (zret != 0) {
                    inflateEnd(&slot->next_in);
                    return 1;
                }
                return 0;
            }
        }
    }
    if (!(slot->flags & DRIVE_SLOT_FLAG_DMA_ACTIVE)) {
        u32 rem = slot->dma_rem;
        slot->flags |= DRIVE_SLOT_FLAG_DMA_ACTIVE;
        if (rem >= DRIVE_ZLIB_CHUNK_SIZE_U) {
            slot->last_dma = DRIVE_ZLIB_CHUNK_SIZE_U;
        } else {
            slot->last_dma = rem;
        }
        slot->dma_slot = __wrap_drive_dma_read_slot_request(slot->rom_pos + slot->dma_off, slot->buf48, slot->last_dma);
        slot->dma_rem -= slot->last_dma;
        if (slot->dma_rem == 0 && slot->odd_flag != 0) {
            slot->last_dma -= 1;
        }
        slot->dma_off += slot->last_dma;
        slot->next_in =(u32)( (u8 *)slot->buf48);
        slot->avail_in = slot->last_dma;
    } else if (drive_dma_single_chunk_step(slot->dma_slot) == 1) {
        slot->flags = (slot->flags & DRIVE_SLOT_CLEAR_DMA_ACTIVE) | DRIVE_SLOT_FLAG_INFLATE;
    }
    }
    return 0;
}

void drive_task_ring_worker_loop(s32 *pQueueWord) {
    extern s32 drive_task_completion_msgq;
    extern s32 osRecvMesg();
    extern u8 drive_cmd_slot_index_w;
    extern DriveReply *drive_sync_wait_result(void *);
    extern s32 drive_completion_release(void *, void *, void *, u16);

    s32 i;
    s32 busy;
    u8 read_status;
    s32 open_handle;

    for (i = 0; i < 8; i++) {
        g_drive_task_ring_slots[i].active = 0;
    }
    busy = 0;
    g_drive_task_ring_tail_idx = 0;
    drive_cmd_slot_index_w = 0;
    drive_dispatch_counter = drive_free_slot_count = 8;
    drive_worker_head_index = 0;

    while (1) {
        if (busy == 0) {
            busy = 1;
            drive_task_ring_stage_by_kind(drive_sync_wait_result(F5_PTR(void, (u32)*pQueueWord)));
        } else {
            s32 msg = queue_sync_acquire_gate(F5_PTR(void, (u32)*pQueueWord));
            if (msg != 0) {
                drive_task_ring_stage_by_kind(((u32)msg));
                busy = 1;
            }
            {
                DriveRingSlot *slot = &g_drive_task_ring_slots[drive_worker_head_index];
                if (slot->active != 0) {
                    s32 done;
                    switch (slot->kind) {
                        case DRIVE_TASK_OPEN:
                            drive_handle_slot_allocate(&open_handle);
                            F5_PTR(DriveReply, F5_PTR(DriveRingReq, slot->req)->reply)->u_result.result = open_handle;
                            done = 1;
                            break;
                        case DRIVE_TASK_CLOSE:
                            drive_handle_table[F5_PTR(DriveRingReq, g_drive_task_ring_slots[drive_worker_head_index].req)->part.handle_idx].active = 0;
                            done = 1;
                            break;
                        case DRIVE_TASK_READ: {
                            s32 read_done = inst_rec_table_author_family(&read_status);
                            done = read_done;
                            if (read_done == 1) {
                                heap_free(((void *)slot->buf48));
                                F5_PTR(DriveReply, F5_PTR(DriveRingReq, slot->req)->reply)->u_result.result = read_status;
                            }
                            break;
                        }
                        default:
                            done = 1;
                            break;
                    }
                    if (done == 1) {
                        drive_completion_release( (void *)drive_ring_handle, F5_PTR(DriveRingReq, slot->req)->task, F5_PTR(DriveReply, F5_PTR(DriveRingReq, slot->req)->reply), 1);
                        g_drive_task_ring_slots[drive_worker_head_index].active = 0;
                        drive_worker_head_index = (drive_worker_head_index + 1) % 8;
                        drive_dispatch_counter++;
                        osRecvMesg(((u8 *)(&drive_task_completion_msgq)), 0, 1);
                        drive_free_slot_count++;
                        osSendMesg(((u8 *)(&drive_task_completion_msgq)), 0, 0);
                    }
                    if (g_drive_task_ring_slots[drive_worker_head_index].active == 0) {
                        busy = 0;
                    }
                }
            }
            osYieldThread();
        }
    }
}

s32 drive_mount_load(u8 *mountEntryName) {
    extern s32 drive_dir_entry_count;
    extern DriveSlot drive_slot_entries[2];

    s32 i;
    s32 slot;
    u32 off;
    u32 *hdr;
    u32 d_off;
    u32 d_sz;
    void *buf;
    s32 req;
    u32 base;
    DriveSlot *ds;

    for (i = 0; i < drive_dir_entry_count; i++) {
        if (string_compare_strlen_bound(((DriveDirEntry *)drive_dir_table_base)[i].name, mountEntryName) == 0) {
            break;
        }
    }
    off = ((DriveDirEntry *)drive_dir_table_base)[i].blob_off;
    for (slot = 0; slot < 2; slot++) {
        if (drive_slot_entries[slot].active == 0) {
            break;
        }
    }
    hdr = (u32 *)heap_alloc(8, 8);
    ds = &drive_slot_entries[slot];
    if (((DriveDirEntry *)drive_dir_table_base)[i].entry_state_s32 == 0) {
        req = __wrap_drive_dma_read_slot_request(drive_blob_data_base + off, hdr, 8);
        __wrap_drive_dma_remainder_chunk_pump(req);
        d_off = hdr[0];
        d_sz = hdr[1] & DRIVE_HDR_SIZE_MASK;
        heap_free(hdr);
        buf = heap_alloc(d_sz, 8);
        ds->image_buf =(u32)( buf);
        ds->active = 1;
        ds->mount_prefix = 0;
        ds->node_count = d_sz >> 5;
        ds->read_inhibit = 0;
        base = drive_blob_data_base + off;
        ds->blob_base = base;
        req = __wrap_drive_dma_read_slot_request(base + d_off, buf, d_sz);
        __wrap_drive_dma_remainder_chunk_pump(req);
    }
    return slot;
}

s32 drive_mount_release(s32 mountIdx) {
    extern DriveSlot drive_slot_entries[2];

    if (mountIdx == -1) {
        for (mountIdx = 0; (u32)mountIdx < 2; mountIdx++) {
            DriveSlot *m = &drive_slot_entries[mountIdx];
            if (m->active == 1) {
                u32 j;
                for (j = 0; j < 16; j++) {
                    if (drive_handle_table[j].active == 1 && drive_handle_table[j].slot_idx == mountIdx) {
                        drive_handle_table[j].active = 0;
                    }
                }
                heap_free(F5_PTR(void, m->image_buf));
                m->active = 0;
            }
        }
    } else {
        DriveSlot *m = &drive_slot_entries[mountIdx];
        u32 j;
        for (j = 0; j < 16; j++) {
            if (drive_handle_table[j].active == 1 && drive_handle_table[j].slot_idx == mountIdx) {
                drive_handle_table[j].active = 0;
            }
        }
        heap_free(F5_PTR(void, m->image_buf));
        m->active = 0;
    }
    return 1;
}

static __inline__ void *find_drive_entry(s32 *drive_idx, char *name) {
    extern DriveSlot drive_slot_entries[2];

    if (*drive_idx == -1) {
        u32 i;
        for (i = 0; i < 2; i++) {
            if (drive_slot_entries[i].active) {
                void *ent = dir_tree_find_entry_by_name(i, name);
                if (ent != 0) {
                    *drive_idx = i;
                    return ent;
                }
            }
        }
        return 0;
    }
    return dir_tree_find_entry_by_name(*drive_idx, name);
}

s32 drive_ring_post_open(DriveReply *async_reply, s32 drive_idx, char *name, u16 flags) {
    extern s32 drive_task_completion_msgq;
    extern u8 drive_cmd_slot_index_w;
    extern s32 osRecvMesg(void *, void *, s32);
    extern s32 drive_completion_release(void *, void *, void *, u16);
    extern DriveReply *drive_sync_wait_result(void *);

    DriveReply reply;
    u32 task;
    void *ent;
    s8 slot;

    task = (u32)engine_task_self();
    ent = find_drive_entry(&drive_idx, name);
    if (ent == 0) {
        return 0;
    }
    osRecvMesg(&drive_task_completion_msgq, 0, 1);
    slot = drive_cmd_slot_index_w;
    drive_cmd_slot_index_w = (slot + 1) % 8;
    drive_free_slot_count--;
    osSendMesg(&drive_task_completion_msgq, 0, 0);
    if (slot == -1) {
        return 0;
    }
    drive_cmd_stage_records_tbl[slot].op = DRIVE_CMD_OP_OPEN;
    drive_cmd_stage_records_tbl[slot].task = task;
    drive_cmd_stage_records_tbl[slot].payload.open.entry =(u32)( ent);
    drive_cmd_stage_records_tbl[slot].payload.open.drive_idx = drive_idx;
    drive_cmd_stage_records_tbl[slot].payload.open.flags = flags;
    if (async_reply != 0) {
        async_reply->status = DRIVE_REPLY_STATUS_ASYNC;
        drive_cmd_stage_records_tbl[slot].reply =(u32)( async_reply);
        drive_completion_release(task, drive_ring_handle, &drive_cmd_stage_records_tbl[slot], 1);
        return -1;
    } else {
        drive_cmd_stage_records_tbl[slot].reply =(u32)( &reply);
        reply.status = DRIVE_REPLY_STATUS_SYNC;
        drive_completion_release(task, drive_ring_handle, &drive_cmd_stage_records_tbl[slot], 1);
        return drive_sync_wait_result(F5_PTR(void, (u32)task))->u_result.result;
    }
}

void drive_ring_post_close(s32 fd) {
    extern s32 drive_task_completion_msgq;
    extern u8 drive_cmd_slot_index_w;
    extern s32 osRecvMesg(void *, void *, s32);
    extern s32 drive_completion_release(void *, void *, void *, u16);
    extern DriveReply *drive_sync_wait_result(void *);

    DriveReply reply;
    u32 task;
    s8 slot;

    task = (u32)engine_task_self();
    osRecvMesg(&drive_task_completion_msgq, 0, 1);
    slot = drive_cmd_slot_index_w;
    drive_cmd_slot_index_w = (slot + 1) % 8;
    drive_free_slot_count--;
    osSendMesg(&drive_task_completion_msgq, 0, 0);
    drive_cmd_stage_records_tbl[slot].op = DRIVE_CMD_OP_CLOSE;
    drive_cmd_stage_records_tbl[slot].task = task;
    drive_cmd_stage_records_tbl[slot].reply =(u32)( &reply);
    drive_cmd_stage_records_tbl[slot].payload.close_view.drive_cmd_stage_records_tbl_sword32 = fd;
    reply.status = DRIVE_REPLY_STATUS_SYNC;
    drive_completion_release(task, drive_ring_handle, &drive_cmd_stage_records_tbl[slot], 1);
    drive_sync_wait_result(F5_PTR(void, (u32)task));
}

u8 drive_ring_post_read(DriveReply *async_reply, s32 fd, s32 offset, s32 size, void *buf) {
    extern s32 drive_task_completion_msgq;
    extern u8 drive_cmd_slot_index_w;
    extern s32 osRecvMesg(void *, void *, s32);
    extern s32 drive_completion_release(void *, void *, void *, u16);
    extern DriveReply *drive_sync_wait_result(void *);

    DriveReply reply;
    s8 slot;
    u32 task;

    osRecvMesg(&drive_task_completion_msgq, 0, 1);
    slot = drive_cmd_slot_index_w;
    drive_cmd_slot_index_w = (slot + 1) % 8;
    drive_free_slot_count--;
    osSendMesg(&drive_task_completion_msgq, 0, 0);
    task = (u32)engine_task_self();
    drive_cmd_stage_records_tbl[slot].op = DRIVE_CMD_OP_READ;
    drive_cmd_stage_records_tbl[slot].task = task;
    drive_cmd_stage_records_tbl[slot].payload.read_view.drive_cmd_stage_records_tbl_sword32 = fd;
    drive_cmd_stage_records_tbl[slot].payload.read_view.offset = offset;
    drive_cmd_stage_records_tbl[slot].payload.read_view.size = size;
    drive_cmd_stage_records_tbl[slot].payload.read_view.buf =(u32)( buf);
    if (async_reply == 0) {
        drive_cmd_stage_records_tbl[slot].reply =(u32)( &reply);
        reply.status = DRIVE_REPLY_STATUS_SYNC;
        drive_completion_release(task, drive_ring_handle, &drive_cmd_stage_records_tbl[slot], 1);
        return drive_sync_wait_result(F5_PTR(void, (u32)task))->u_result.err_view.err_code;
    } else {
        async_reply->status = DRIVE_REPLY_STATUS_ASYNC;
        drive_cmd_stage_records_tbl[slot].reply =(u32)( async_reply);
        drive_completion_release(task, drive_ring_handle, &drive_cmd_stage_records_tbl[slot], 1);
        return 0;
    }
}

s32 drive_entry_kind_lookup(s32 driveSlotIdx, const char *entryNamePtr) {
    extern DriveSlot drive_slot_entries[2];

    DriveFile *e;
    s32 *slot_p = &driveSlotIdx;

    if (driveSlotIdx == -1) {
        u32 i = 0;
        do {
            if (drive_slot_entries[i].active != 0) {
                DriveFile *found = dir_tree_find_entry_by_name(i, entryNamePtr);
                if (found != 0) {
                    *slot_p = (s32)i;
                    e = found;
                    goto got_e;
                }
            }
            i++;
        } while (i < 2);
        e = 0;
    } else {
        e = dir_tree_find_entry_by_name((u32)driveSlotIdx, entryNamePtr);
    }
got_e:
    if (e == 0) {
        return 0;
    }
    if (e->flags & DRIVE_DIR_FLAG_SUBDIR) {
        return 2;
    }
    return 1;
}

s32 drive_entry_stored_size(s32 driveSlotIdx, const char *entryNamePtr) {
    extern DriveSlot drive_slot_entries[2];

    DriveFile *e;
    s32 *slot_p = &driveSlotIdx;
    s32 extra;

    if (driveSlotIdx == -1) {
        u32 i = 0;
        do {
            if (drive_slot_entries[i].active != 0) {
                DriveFile *found = dir_tree_find_entry_by_name(i, entryNamePtr);
                if (found != 0) {
                    *slot_p = (s32)i;
                    e = found;
                    goto got_e;
                }
            }
            i++;
        } while (i < 2);
        e = 0;
    } else {
        e = dir_tree_find_entry_by_name((u32)driveSlotIdx, entryNamePtr);
    }
got_e:
    if (e == 0) {
        return 0;
    }
    extra = 0;
    if (((DriveSlot *)((u32)driveSlotIdx * sizeof(DriveSlot) + (u8 *)drive_slot_entries))->read_inhibit != 0 && e->stored_size != -1) {
        extra = ((e->flags & DRIVE_DIR_FLAG_UNCOMP_EXT) == 0) << 6;
    }
    return (e->flags & 4) ? (e->stored_size + extra) : (e->raw_size + extra);
}

s32 drive_entry_size_field_select(s32 driveSlotIdxArg, const char *entryNamePtr) {
    extern DriveSlot drive_slot_entries[2];

    DriveFile *e;
    s32 *slot_p = &driveSlotIdxArg;

    if (driveSlotIdxArg == -1) {
        u32 i = 0;
        do {
            if (drive_slot_entries[i].active != 0) {
                DriveFile *found = dir_tree_find_entry_by_name(i, entryNamePtr);
                if (found != 0) {
                    *slot_p = (s32)i;
                    e = found;
                    goto got_e;
                }
            }
            i++;
        } while (i < 2);
        e = 0;
    } else {
        e = dir_tree_find_entry_by_name((u32)driveSlotIdxArg, entryNamePtr);
    }
got_e:
    if (e == 0) {
        return 0;
    }
    return (e->flags & 4) ? e->stored_size : e->raw_size;
}

void rom_block_read_wait(s32 romHandle, s32 romOffsetBytes, s32 byteCount, u32 dstAddr) {
    extern s32 osRecvMesg(void *, void *, s32);
    extern void os_writeback_dcache(void *, u32);
    extern void os_inval_dcache(void *, u32);
    extern s32 osPiStartDma(void *, s32, s32, u32, void *, u32, void *);

    romOffsetBytes += drive_handle_position_compute(romHandle);
    if (byteCount & DRIVE_DCACHE_LINE_MASK) {
        os_writeback_dcache(dstAddr + (byteCount & ~DRIVE_DCACHE_LINE_MASK), DRIVE_DCACHE_LINE_SIZE);
    }
    os_inval_dcache(F5_PTR(void, dstAddr), byteCount);
    osPiStartDma(&rom_dma_request_queue, 0, 0, romOffsetBytes, F5_PTR(void, dstAddr), byteCount, &rom_read_complete_sync);
    osRecvMesg(&rom_read_complete_sync, 0, 1);
}

void drive_dma_slot_request_then_remainder_pump(u32 slotCmdWord, u8 *pBuf, u32 byteCountWord)

{
  u32 dmaSlotVal;
  
  dmaSlotVal = __wrap_drive_dma_read_slot_request(slotCmdWord, pBuf, byteCountWord);
  __wrap_drive_dma_remainder_chunk_pump(dmaSlotVal);
  return;
}

s32 drive_handle_position_compute(s32 handleIdx) {
    extern DriveSlot drive_slot_entries[2];

    return drive_slot_entries[drive_handle_table[handleIdx].slot_idx].blob_base + F5_PTR(DriveFile, drive_handle_table[handleIdx].file)->file_off;
}

void heap_alloc_with_fallback(u32 allocSize)

{
  u32 allocPtr;
  
  allocPtr = (u32)heap_alloc(allocSize,4);
  if (allocPtr == 0) {
    heap_alloc(allocSize,8);
  }
  return;
}

void heap_free_forward_arg_thunk(void *ptr)

{
  heap_free(ptr);
  return;
}

void *heap_sized_zero_alloc_with_flag_fallback(int elemCount, int elemSize)
{
    int wasNull;
    void *allocPtr;
    elemCount = elemCount * elemSize;
    allocPtr = heap_alloc((u32)elemCount, 4);
    wasNull = allocPtr == NULL;
    if (wasNull)
    {
        allocPtr = heap_alloc((u32)elemCount, 8);
    }
    if (allocPtr != NULL)
    {
        mem_zero_dcache(allocPtr, elemCount);
    }
    return allocPtr;
}

s32 get_drive_dma_busy_flag(void)
{
  return g_drive_dma_busy_flag;
}

void *engine_mutex_create(void)

{
    extern void osCreateMesgQueue(void *, void *, s32);

  u8 *msgq_blk_ptr;

  msgq_blk_ptr = (u8 *)heap_alloc(DRIVE_MSGQ_ALLOC_SIZE, 0);
  osCreateMesgQueue(msgq_blk_ptr, msgq_blk_ptr + DRIVE_MSGQ_BUF_OFFSET, 1);
  osSendMesg(msgq_blk_ptr, (void *)0, 0);
  return msgq_blk_ptr;
}

void msgq_sync_init_pair(void *queue_base)

{
    extern void osCreateMesgQueue(void *, void *, s32);

  osCreateMesgQueue(queue_base, (u8 *)queue_base + DRIVE_MSGQ_BUF_OFFSET, 1);
  osSendMesg(queue_base, (void *)0, 0);
  return;
}
