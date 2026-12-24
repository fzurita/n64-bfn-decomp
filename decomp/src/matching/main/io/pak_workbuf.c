/* Merged Pure-C TU: main/io/pak_workbuf (3 TUs, profile=gcc2951_w32_o2_r4k_asn64) */
#include "f5_main_ext_types.h"
#include "types.h"

typedef enum PakPfsErr {
    PAK_PFS_OK               = 0,
    PAK_PFS_ERR_NOPACK       = 1,
    PAK_PFS_ERR_NEW_PACK     = 2,
    PAK_PFS_ERR_INCONSISTENT = 3,
    PAK_PFS_ERR_CONTRFAIL    = 4,
    PAK_PFS_ERR_INVALID      = 5,
    PAK_PFS_ERR_BAD_DATA     = 6,
    PAK_PFS_DATA_FULL        = 7,
    PAK_PFS_DIR_FULL         = 8,
    PAK_PFS_ERR_EXIST        = 9,
    PAK_PFS_ERR_ID_FATAL     = 10,
    PAK_PFS_ERR_DEVICE       = 11
} PakPfsErr;

typedef enum PakCbAction {
    PAK_CB_ABORT  = 0,
    PAK_CB_RETRY  = 1,
    PAK_CB_REPAIR = 2
} PakCbAction;

typedef enum PakUiErr {
    PAK_UI_ERR_NOPACK       = 1,
    PAK_UI_ERR_FULL         = 2,
    PAK_UI_ERR_NOT_FOUND    = 3,
    PAK_UI_ERR_BAD_DATA     = 4,
    PAK_UI_ERR_DELETE_FAIL  = 5,
    PAK_UI_ERR_EXISTS       = 6,
    PAK_UI_ERR_NEW_PACK     = 7,
    PAK_UI_ERR_ID_FATAL     = 8,
    PAK_UI_ERR_CORRUPT      = 9,
    PAK_UI_ERR_INVALID_CHAN = 10,
    PAK_UI_ERR_UNPLUGGED    = 11,
    PAK_UI_ERR_BAD_PAK      = 12,
    PAK_UI_ERR_DEVICE       = 13
} PakUiErr;

#define PAK_CONT_TYPE_NORMAL      0x05
#define PAK_CONT_NO_RESPONSE_ERR  0x08
#define PAK_WORKHDR_SIZE          8
#define PAK_PFS_PAGE_MASK         0xFF
#define PAK_EEPROM_ADDR_MASK      0xFF
#define PAK_PFS_EXT_CHAR_BASE     0x11
#define PAK_PFS_ALIGN_LEN(len)    (((len) + PAK_WORKHDR_SIZE + PAK_PFS_PAGE_MASK) & ~PAK_PFS_PAGE_MASK)

typedef struct {
    u32 crc;
    s32 pad_04;
    u8 payload[1];
} WorkHdr;
typedef struct {
    u16 type;
    u8 status;
    u8 errno;
} OSContStatus;
typedef struct {
    int status;
    F5_PTR_CELL(void) queue;
    int channel;
    u8 id[32];
    u8 label[32];
    int version;
    int dir_size;
    int inode_table;
    int minode_table;
    int dir_table;
    int inode_start_page;
    u8 banks;
    u8 activebank;
} OSPfs;
typedef struct PakCfgMempak {
    u32 game_code;
    s32 eeprom_data_size;
    u32 crc_len;
    u16 company_code;
    u16 entry_count;
    u8 game_name[16];
} PakCfgMempak;

extern u32 engine_event_cb_pp;
extern u8 g_pak_workbuf_initialized;
extern s32 g_pak_eeprom_entry_stride;
extern u32 g_pak_io_workbuf_ptr;
extern s32 g_pak_dispatch_mode;
extern u32 pak_resp_queue_h_w;
extern u8 g_pak_eeprom_present;
extern u8 pak_workbuf_eeprom_format_flag[];
extern s32 pad_motor_ramp_tick_all_channels_msgq;
extern s32 pad_type_entries;
extern s32 g_pad_connected_bitmask;
extern s32 drive_payload_data_len;
extern OSPfs pak_pfs_entries[4];

extern void *heap_alloc(u32, s32);
extern void heap_free(void *);
extern void event_gate_idle_stop_thread(void);
extern void event_gate_reset_start_thread(void);
extern s32 osEepromProbe(s32);
extern s32 osEepromLongRead(void *, u8, void *, int);
extern s32 bcmp(void *, void *, s32);
extern void mem_zero_dcache(void *, s32);
extern s32 osEepromLongWrite(void *, u8, void *, int);
extern s32 osPfsInitPak(void *, OSPfs *, s32);
extern s32 osPfsRepairId(OSPfs *);
extern s32 osContStartQuery(void *);
extern void osContGetQuery(OSContStatus *);
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osPfsAllocateFile(OSPfs *, u16, u32, u8 *, u8 *, s32, s32 *);
extern s32 osPfsDeleteFile(OSPfs *, u16, u32, u8 *, u8 *);
extern s32 osPfsFindFile(OSPfs *, u16, u32, u8 *, u8 *, s32 *);
extern s32 osPfsReadWriteFile(OSPfs *, s32, u8, s32, s32, u8 *);
extern void mem_fill_byte_fast(void *, s32, s32);
s32 invoke_engine_event_cb_if_set(s32 ev);
void pak_workbuf_globals_bind(void);
s32 drive_workbuf_copy_tag_dispatch(s32 slot_idx, void *src_data, s32 copy_len);
s32 drive_workbuf_read_crc_verify_copy(s32 slot_idx, void *dst_buf, s32 copy_len);

extern u8 pak_eeprom_cfg_block[];
extern F5Ptr32 g_pak_pad_bitmask_ptr;
extern F5_PTR_CELL(void) g_pak_pad_status_ptr;

s32 pak_workbuf_eeprom_format_verify(void *init_cfg, void *event_cb)
{
        extern void c_memcpy();
        extern u32 adler32();

    u32 header_words[16];
    s32 read_err;
    s32 i;
    WorkHdr *entry;
    u32 crc;
    engine_event_cb_pp = (u32)event_cb;
    c_memcpy(((PakCfg *)pak_eeprom_cfg_block), init_cfg, 0x20);
    g_pak_workbuf_initialized = 1;
    pak_workbuf_globals_bind();
    g_pak_eeprom_entry_stride = ((PakCfg *)pak_eeprom_cfg_block)->entry_data_size + 8;
    g_pak_io_workbuf_ptr = (u32)heap_alloc(((PakCfg *)pak_eeprom_cfg_block)->entry_data_size + 0x108, 0x80);
    g_pak_dispatch_mode = (((PakCfg *)pak_eeprom_cfg_block)->eeprom_data_size != 0) ? SAVE_DEV_EEPROM : SAVE_DEV_MEMPAK;
    event_gate_idle_stop_thread();
    g_pak_eeprom_present = 0 != osEepromProbe(pak_resp_queue_h_w);
    event_gate_reset_start_thread();
    if (((PakCfg *)pak_eeprom_cfg_block)->eeprom_data_size != 0)
    {
        if (g_pak_eeprom_present == 0)
        {
            invoke_engine_event_cb_if_set(PAK_UI_ERR_ID_FATAL);
            return 0;
        }
        if (g_pak_eeprom_present == 1)
        {
            header_words[1] = (((u32) ((u16) ((PakCfg *)pak_eeprom_cfg_block)->entry_data_size)) << 16) | ((PakCfg *)pak_eeprom_cfg_block)->entry_count;
            header_words[0] = adler32(adler32(0, 0, 0), &header_words[1], 4);
        retry:
            event_gate_idle_stop_thread();

            read_err = osEepromLongRead(((u32)pak_resp_queue_h_w), 0, pak_workbuf_eeprom_format_flag, 8);
            event_gate_reset_start_thread();
            if (read_err != 0)
            {
                if (invoke_engine_event_cb_if_set(PAK_UI_ERR_CORRUPT) == PAK_CB_RETRY)
                {
                    goto retry;
                }
                g_pak_eeprom_present = 0;
                g_pak_dispatch_mode = SAVE_DEV_MEMPAK;
                return 0;
            }
            if (bcmp(header_words, pak_workbuf_eeprom_format_flag, 8) == 0)
            {
                return 1;
            }
            {
                s32 cb_action = invoke_engine_event_cb_if_set(PAK_UI_ERR_ID_FATAL);
                if (cb_action == PAK_CB_RETRY)
                {
                    goto retry;
                }
                if (cb_action != PAK_CB_REPAIR)
                {
                    return 0;
                }
            }
            if (((u32) ((PakCfg *)pak_eeprom_cfg_block)->eeprom_data_size) < ((u32) ((((PakCfg *)pak_eeprom_cfg_block)->entry_count * g_pak_eeprom_entry_stride) + 8)))
            {
                invoke_engine_event_cb_if_set(PAK_UI_ERR_FULL);
                return 0;
            }
            {
                u8 *buf;
                buf = (u8 *) heap_alloc(((PakCfg *)pak_eeprom_cfg_block)->eeprom_data_size, 8);
                mem_zero_dcache(buf, ((PakCfg *)pak_eeprom_cfg_block)->eeprom_data_size);
                for (i = 0; i < ((s32) ((PakCfg *)pak_eeprom_cfg_block)->entry_count); i++)
                {
                    entry = (WorkHdr *)&buf[(i * (((PakCfg *)pak_eeprom_cfg_block)->entry_data_size + 8)) + 8];
                    crc = adler32(adler32(0, 0, 0), entry->payload, ((PakCfg *)pak_eeprom_cfg_block)->entry_data_size);
                    entry->crc = crc;
                }

            send_loop:
                event_gate_idle_stop_thread();

                if (osEepromLongWrite(((u32)pak_resp_queue_h_w), 0, buf, ((PakCfg *)pak_eeprom_cfg_block)->eeprom_data_size) != 0)
                {
                    event_gate_reset_start_thread();
                    if (invoke_engine_event_cb_if_set(PAK_UI_ERR_CORRUPT) == PAK_CB_RETRY)
                    {
                        goto send_loop;
                    }
                    g_pak_eeprom_present = 0;
                    g_pak_dispatch_mode = SAVE_DEV_MEMPAK;
                    heap_free(buf);
                    return 0;
                }
                else
                {
                    read_err = osEepromLongWrite(((u32)pak_resp_queue_h_w), 0, header_words, 8);
                    event_gate_reset_start_thread();
                    if (read_err == 0)
                    {
                        goto retry_free;
                    }
                }
                if (invoke_engine_event_cb_if_set(PAK_UI_ERR_CORRUPT) == PAK_CB_RETRY)
                {
                    goto send_loop;
                }
                g_pak_eeprom_present = 0;
                g_pak_dispatch_mode = SAVE_DEV_MEMPAK;
                heap_free(buf);
                return 0;
            retry_free:
                heap_free(buf);
                goto retry;
            }
        }
    }
    return 1;

}

s32 pak_mempak_probe_init(s32 channel) {

    s32 err;
    s32 cb_ret;

retry_top:
    for (;;) {
        err = 0;
        if (((*F5_PTR(u8, g_pak_pad_bitmask_ptr) >> channel) & 1) == 0) {
            goto err_unplugged;
        }
        if ((((OSContStatus *)F5_PTR_GET(g_pak_pad_status_ptr, void))[channel].type & PAK_CONT_TYPE_NORMAL) != PAK_CONT_TYPE_NORMAL) {
            goto err_bad_pak;
        }
        switch (osPfsInitPak((void *)pak_resp_queue_h_w, &pak_pfs_entries[channel], channel)) {
        case PAK_PFS_OK:
            return 0;
        case PAK_PFS_ERR_NOPACK:
            osContStartQuery((void *)pak_resp_queue_h_w);
            osRecvMesg((void *)pak_resp_queue_h_w, NULL, 1);
            osContGetQuery(((OSContStatus *)F5_PTR_GET(g_pak_pad_status_ptr, void)));
            if (((OSContStatus *)F5_PTR_GET(g_pak_pad_status_ptr, void))[channel].errno == PAK_CONT_NO_RESPONSE_ERR) {
                goto err_unplugged;
            }
            err = PAK_UI_ERR_NOPACK;
            break;
        case PAK_PFS_ERR_NEW_PACK:
            err = PAK_UI_ERR_NEW_PACK;
            break;
        case PAK_PFS_ERR_CONTRFAIL:
            err = PAK_UI_ERR_CORRUPT;
            break;
        case PAK_PFS_ERR_ID_FATAL:
            cb_ret = (engine_event_cb_pp != 0) ? ((s32 (*)(s32))(u32)engine_event_cb_pp)(PAK_UI_ERR_ID_FATAL) : 0;
            switch (cb_ret) {
            case PAK_CB_RETRY:
                goto retry_top;
            case PAK_CB_REPAIR:
                osPfsRepairId(&pak_pfs_entries[channel]);
                continue;
            case PAK_CB_ABORT:
                return 0;
            }
            break;
        case PAK_PFS_ERR_DEVICE:
            if (engine_event_cb_pp != 0) {
                ((s32 (*)(s32))(u32)engine_event_cb_pp)(PAK_UI_ERR_DEVICE);
            }
            return PAK_UI_ERR_DEVICE;
        }
        cb_ret = (engine_event_cb_pp != 0) ? ((s32 (*)(s32))(u32)engine_event_cb_pp)(err) : 0;
        switch (cb_ret) {
        case PAK_CB_RETRY:
        case PAK_CB_REPAIR:
            continue;
        case PAK_CB_ABORT:
        default:
            goto out_err;
        }
    }
err_bad_pak:
    if (engine_event_cb_pp != 0) {
        ((s32 (*)(s32))(u32)engine_event_cb_pp)(PAK_UI_ERR_BAD_PAK);
    }
    return PAK_UI_ERR_BAD_PAK;
err_unplugged:
    if (engine_event_cb_pp != 0) {
        ((s32 (*)(s32))(u32)engine_event_cb_pp)(PAK_UI_ERR_UNPLUGGED);
    }
    return PAK_UI_ERR_UNPLUGGED;
out_err:
    return err;
}

s32 pak_mempak_write(s32 channel, s32 fileIdx, s32 unused, void *srcData, s32 copyLen) {
    extern void c_memcpy(void *, const void *, s32);
    extern u32 adler32(u32, const void *, s32);

    u8 ext_name[4];
    s32 file_no;
    s32 aligned_len;
    s32 probe_ret;
    s32 err;
    s32 cb_ret;

retry:
    probe_ret = pak_mempak_probe_init(channel);
    if (probe_ret != 0) {
        goto out_ret;
    }
    mem_fill_byte_fast(ext_name, 0, 4);
    ext_name[0] = (fileIdx != 0) ? (u8)(fileIdx + PAK_PFS_EXT_CHAR_BASE) : 0;
    aligned_len = PAK_PFS_ALIGN_LEN(copyLen);

alloc_retry:
    switch (osPfsAllocateFile(&pak_pfs_entries[channel], ((PakCfgMempak *)pak_eeprom_cfg_block)->company_code, ((PakCfgMempak *)pak_eeprom_cfg_block)->game_code, ((PakCfgMempak *)pak_eeprom_cfg_block)->game_name, ext_name, aligned_len, &file_no)) {
    case PAK_PFS_OK:
        err = 0;
        break;
    case PAK_PFS_ERR_NOPACK:
        osContStartQuery((void *)pak_resp_queue_h_w);
        osRecvMesg((void *)pak_resp_queue_h_w, NULL, 1);
        osContGetQuery(((OSContStatus *)F5_PTR_GET(g_pak_pad_status_ptr, void)));
        if (((OSContStatus *)F5_PTR_GET(g_pak_pad_status_ptr, void))[channel].errno == PAK_CONT_NO_RESPONSE_ERR) {
            if (engine_event_cb_pp != 0) {
                ((s32 (*)(s32))(u32)engine_event_cb_pp)(PAK_UI_ERR_UNPLUGGED);
            }
            return PAK_UI_ERR_UNPLUGGED;
        }
        err = PAK_UI_ERR_NOPACK;
        break;
    case PAK_PFS_ERR_NEW_PACK:
        err = PAK_UI_ERR_NEW_PACK;
        break;
    case PAK_PFS_ERR_INCONSISTENT:
    case PAK_PFS_ERR_CONTRFAIL:
    case PAK_PFS_ERR_INVALID:
    case PAK_PFS_ERR_BAD_DATA:
    default:
        err = PAK_UI_ERR_CORRUPT;
        break;
    case PAK_PFS_DATA_FULL:
    case PAK_PFS_DIR_FULL:
        err = PAK_UI_ERR_FULL;
        break;
    case PAK_PFS_ERR_EXIST:
        err = PAK_UI_ERR_EXISTS;
        break;
    }

    if (err != 0) {
        cb_ret = (engine_event_cb_pp != 0) ? ((s32 (*)(s32))(u32)engine_event_cb_pp)(err) : 0;
        switch (err) {
        case PAK_UI_ERR_NOPACK:
        case PAK_UI_ERR_CORRUPT:
            if (cb_ret != 0) {
                goto alloc_retry;
            }
            break;
        case PAK_UI_ERR_NEW_PACK:
            if (cb_ret != 0) {
                goto retry;
            }
            break;
        case PAK_UI_ERR_EXISTS:
            if (cb_ret != 0) {
                if (osPfsDeleteFile(&pak_pfs_entries[channel], ((PakCfgMempak *)pak_eeprom_cfg_block)->company_code, ((PakCfgMempak *)pak_eeprom_cfg_block)->game_code, ((PakCfgMempak *)pak_eeprom_cfg_block)->game_name, ext_name) == 0) {
                    goto alloc_retry;
                }
                err = PAK_UI_ERR_DELETE_FAIL;
                if (engine_event_cb_pp != 0) {
                    ((s32 (*)(s32))(u32)engine_event_cb_pp)(PAK_UI_ERR_DELETE_FAIL);
                }
            }
            break;
        case PAK_UI_ERR_FULL:
        case PAK_UI_ERR_NOT_FOUND:
        case PAK_UI_ERR_BAD_DATA:
        case PAK_UI_ERR_DELETE_FAIL:
        case PAK_UI_ERR_ID_FATAL:
        default:
            break;
        }
        return err;
    }

    {
        WorkHdr *hdr = (WorkHdr *)g_pak_io_workbuf_ptr;
        void *payload = hdr->payload;
        mem_fill_byte_fast(hdr, 0, aligned_len);
        c_memcpy(payload, srcData, copyLen);
        hdr->crc = adler32(adler32(0, 0, 0), payload, ((PakCfgMempak *)pak_eeprom_cfg_block)->crc_len);
        if (osPfsReadWriteFile(&pak_pfs_entries[channel], file_no, 1, 0, aligned_len, (u8 *)g_pak_io_workbuf_ptr) != 0) {
            cb_ret = (engine_event_cb_pp != 0) ? ((s32 (*)(s32))(u32)engine_event_cb_pp)(PAK_UI_ERR_DELETE_FAIL) : 0;
            if (cb_ret != 0) {
                goto retry;
            }
            return PAK_UI_ERR_DELETE_FAIL;
        }
    }
out_ret:
    return probe_ret;
}

s32 pak_mempak_read(s32 channel, s32 fileIdx, void *dstData, s32 copyLen) {
    extern void c_memcpy(void *, const void *, s32);
    extern u32 adler32(u32, const void *, s32);

    u8 ext_name[4];
    s32 file_no;
    s32 aligned_len;
    s32 probe_ret;
    s32 err;
    s32 cb_ret;

retry:
    probe_ret = pak_mempak_probe_init(channel);
    if (probe_ret != 0) {
        goto out_ret;
    }
    mem_fill_byte_fast(ext_name, 0, 4);
    ext_name[0] = (fileIdx != 0) ? (u8)(fileIdx + PAK_PFS_EXT_CHAR_BASE) : 0;
    aligned_len = PAK_PFS_ALIGN_LEN(copyLen);

    switch (osPfsFindFile(&pak_pfs_entries[channel], ((PakCfgMempak *)pak_eeprom_cfg_block)->company_code, ((PakCfgMempak *)pak_eeprom_cfg_block)->game_code, ((PakCfgMempak *)pak_eeprom_cfg_block)->game_name, ext_name, &file_no)) {
    case PAK_PFS_OK:
        err = 0;
        break;
    case PAK_PFS_ERR_NOPACK:
        osContStartQuery((void *)pak_resp_queue_h_w);
        osRecvMesg((void *)pak_resp_queue_h_w, NULL, 1);
        osContGetQuery(((OSContStatus *)F5_PTR_GET(g_pak_pad_status_ptr, void)));
        err = (((OSContStatus *)F5_PTR_GET(g_pak_pad_status_ptr, void))[channel].errno == PAK_CONT_NO_RESPONSE_ERR) ? PAK_UI_ERR_UNPLUGGED : PAK_UI_ERR_NOPACK;
        break;
    case PAK_PFS_ERR_NEW_PACK:
        err = PAK_UI_ERR_NEW_PACK;
        break;
    case PAK_PFS_ERR_INCONSISTENT:
    case PAK_PFS_ERR_CONTRFAIL:
    default:
        err = PAK_UI_ERR_CORRUPT;
        break;
    case PAK_PFS_ERR_INVALID:
        err = PAK_UI_ERR_NOT_FOUND;
        break;
    }

    if (err != 0) {
        return err;
    }
    if (osPfsReadWriteFile(&pak_pfs_entries[channel], file_no, 0, 0, aligned_len, (u8 *)g_pak_io_workbuf_ptr) != 0) {
        cb_ret = (engine_event_cb_pp != 0) ? ((s32 (*)(s32))(u32)engine_event_cb_pp)(PAK_UI_ERR_BAD_DATA) : 0;
        if (cb_ret != 0) {
            goto retry;
        }
        return PAK_UI_ERR_BAD_DATA;
    }
    {
        WorkHdr *hdr = (WorkHdr *)g_pak_io_workbuf_ptr;
        void *payload = hdr->payload;
        if (hdr->crc != adler32(adler32(0, 0, 0), payload, ((PakCfgMempak *)pak_eeprom_cfg_block)->crc_len)) {
            return PAK_UI_ERR_BAD_DATA;
        }
        c_memcpy(dstData, payload, copyLen);
    }
out_ret:
    return probe_ret;
}

void set_engine_event_callback(s32 event_callback_value) {
    engine_event_cb_pp = event_callback_value;
}

s32 pak_workbuf_write_gated_dispatch(s32 dispatch_mode, u32 channel, s32 slot_idx, s32 unused_arg, u32 src_data_ptr, s32 copy_len) {
    s32 ret = 0;

    if (dispatch_mode == 0) {
        dispatch_mode = g_pak_dispatch_mode;
    }
    event_gate_idle_stop_thread();
    switch (dispatch_mode) {
    case SAVE_DEV_EEPROM:
        ret = drive_workbuf_copy_tag_dispatch(slot_idx, (void *)src_data_ptr, copy_len);
        break;
    case SAVE_DEV_MEMPAK:
        if (channel >= 4) {
            return PAK_UI_ERR_INVALID_CHAN;
        }
        ret = pak_mempak_write(channel, slot_idx, unused_arg, (void *)src_data_ptr, copy_len);
        break;
    default:
        ret = PAK_UI_ERR_NOPACK;
        break;
    }
    event_gate_reset_start_thread();
    return ret;
}

s32 pak_workbuf_read_gated_dispatch(s32 dispatch_mode, u32 channel, s32 slot_idx, void *dst_buf, s32 copy_len) {
    s32 ret = 0;

    if (dispatch_mode == 0) {
        dispatch_mode = g_pak_dispatch_mode;
    }
    event_gate_idle_stop_thread();
    switch (dispatch_mode) {
    case SAVE_DEV_EEPROM:
        ret = drive_workbuf_read_crc_verify_copy(slot_idx, dst_buf, copy_len);
        break;
    case SAVE_DEV_MEMPAK:
        if (channel >= 4) {
            return PAK_UI_ERR_INVALID_CHAN;
        }
        ret = pak_mempak_read(channel, slot_idx, dst_buf, copy_len);
        break;
    default:
        ret = PAK_UI_ERR_NOPACK;
        break;
    }
    event_gate_reset_start_thread();
    return ret;
}

s32 invoke_engine_event_cb_if_set(s32 ev) {
    if (engine_event_cb_pp != 0) {
        return ((s32 (*)(s32))(u32)engine_event_cb_pp)(ev);
    }
    return 0;
}

void pak_workbuf_globals_bind(void)

{

  pak_resp_queue_h_w = ((s32)&pad_motor_ramp_tick_all_channels_msgq);
  g_pak_pad_bitmask_ptr = ((s32)&g_pad_connected_bitmask);
  F5_PTR_SET(g_pak_pad_status_ptr, void, (void *)(&pad_type_entries));
  return;
}

s32 drive_workbuf_copy_tag_dispatch(s32 slot_idx, void *src_data, s32 copy_len) {
    extern void c_memcpy();
    extern u32 adler32();

    WorkHdr *hdr = (WorkHdr *)g_pak_io_workbuf_ptr;
    u8 *payload;
    u32 crc_init;
    u32 crc;
    u8 block_addr;
    mem_zero_dcache(hdr, g_pak_eeprom_entry_stride);
    payload = hdr->payload;
    c_memcpy(payload, src_data, copy_len);
    crc_init = adler32(0, 0, 0);
    crc = adler32(crc_init, payload, drive_payload_data_len);
    block_addr = (u8)((u32)(slot_idx * g_pak_eeprom_entry_stride + 8) >> 3);
    hdr->crc = crc;
    osEepromLongWrite((void *)((u32)pak_resp_queue_h_w), block_addr, (void *)g_pak_io_workbuf_ptr, g_pak_eeprom_entry_stride);
    return 0;
}

s32 drive_workbuf_read_crc_verify_copy(s32 slot_idx, void *dst_buf, s32 copy_len) {
    extern void c_memcpy();
    extern u32 adler32();

    WorkHdr *hdr;
    u8 *payload;

    osEepromLongRead(((u32)pak_resp_queue_h_w), ((u32)((slot_idx * g_pak_eeprom_entry_stride) + PAK_WORKHDR_SIZE) >> 3) & PAK_EEPROM_ADDR_MASK, (void *)g_pak_io_workbuf_ptr, g_pak_eeprom_entry_stride);
    hdr = (WorkHdr *)g_pak_io_workbuf_ptr;
    payload = hdr->payload;
    if (hdr->crc != adler32(adler32(0U, 0, 0), payload, drive_payload_data_len)) {
        return PAK_UI_ERR_BAD_DATA;
    }
    c_memcpy(dst_buf, payload, copy_len);
    return 0;
}
