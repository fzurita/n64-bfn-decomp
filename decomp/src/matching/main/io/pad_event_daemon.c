/* MATCHING TIER-1 GROUP TU (16 fns): pad_motor_ramp_tick_all_channels + pad_press_record_author + sync_acquire_release_cycle + pad_pak_eeprom_reset_all_channels + pad_controllers_reset_all + event_gate_service_daemon + pad_records_zero_and_event_service_spawn + pad_records_pump + drive_mount_cells_store + get_pad_record_active_flag + pad_record_flags_clear_by_channel + set_pad_gate_flag_and_release_active_pad_records + post_to_event_service_queue_if_active + event_gate_idle_stop_thread + event_gate_reset_start_thread + pad_gate_msgq_init
   union 0x400026e0..0x40003330 (3152 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_main_types.h"
#include "f5_main_ext_types.h"

/* --- member 0 (head): pad_motor_ramp_tick_all_channels --- */
/* improved: dw 75 -> 101 (dist 0.349% -> 9.864%, penalty 23717 -> 21272, branch=0, 32/42 BBs MATCH, rodata=MATCH) | 9.864% (21272 penalty) | gcc295_fpfix_o2_r4k_cop1_gas0 | rodata=0x40044cc0:4 */


extern PadRecord pad_record_entries[4];
extern PadType pad_type_entries[4];
extern u8 pad_motor_ramp_tick_all_channels_msgq[];

extern f32 vi_time_ratio_sample(void);
extern s32 osMotorInit();
extern s32 osMotorStop();
extern s32 osMotorStart(PadRecord *);

extern volatile u8 pad_gate_open_flag;
extern volatile s32 pad_press_record_author_msgq;
extern volatile s32 g_pad_motor_seq_id_counter;
extern s32 osRecvMesg();
extern s32 osSendMesg();
extern s32 event_gate_msgq_buf_first;
extern s32 g_pad_connected_bitmask;
extern s32 g_pad_eeprom_probe_result;
extern s32 event_gate_msgq;
extern s32 event_gate_msgq_buf_second;
extern volatile u8 event_service_thread_running_flag;
extern JoybusPadReply joybus_pad_reply_records[4];
extern void osCreateMesgQueue();
extern void osSetEventMesg(s32, void *, s32);
extern void osContInit(void *, void *, void *);
extern s32 osEepromProbe(void *);
extern void osYieldThread();
extern void osContStartQuery(void *);
extern void osContGetQuery(void *);
extern void osContStartReadData(void *);
extern void osContGetReadData(void *);
extern void post_to_event_service_queue_if_active();
extern s32 audio_callback_slot_claim(s32 val);
extern void osCreateThread(void *t, s32 id, void *entry, void *arg, void *sp, s32 p);
extern void osStartThread();
extern volatile s32 event_gate_thread;
extern u32 drive_mount_base_w;
extern volatile u8 event_service_stop_requested_flag;
extern void osStopThread();
extern volatile s32 pad_gate_msgq_msgq_buf;

typedef struct {
    u16 device_type;
    u8 status_byte;
    u8 type_byte;
} PadStatusEntry;

typedef struct {
    u16 hdr_word;
    u8 hdr_byte;
    u8 flag_byte;
    s8 pad_rec_type;
    u8 reserved;
} PadReplyRecord;

void pad_motor_ramp_tick_all_channels(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (pad_record_entries[i].motor_active != 0) {
            PadRamp *ramp = F5_PTR(PadRamp, pad_record_entries[i].ramp);
            if (pad_record_entries[i].ramp_elapsed < (f32)ramp->duration && !(pad_record_entries[i].state_flags & 2)) {
                s32 last = ramp->count;
                f32 pos = (pad_record_entries[i].ramp_elapsed / (f32)ramp->duration) * (f32)last;
                s32 idx;
                f32 frac;
                last--;
                idx = (s32)pos;
                frac = pos - (f32)idx;
                if (idx >= last) {
                    pad_record_entries[i].on_dur = (f32)F5_PTR(u16, ramp->on_table)[last];
                    pad_record_entries[i].off_dur = (f32)F5_PTR(u16, ramp->off_table)[last];
                } else {
                    pad_record_entries[i].on_dur = (f32)F5_PTR(u16, ramp->on_table)[idx] * (1.0f - frac) + (f32)F5_PTR(u16, ramp->on_table)[idx + 1] * frac;
                    pad_record_entries[i].off_dur = (f32)F5_PTR(u16, ramp->off_table)[idx] * (1.0f - frac) + (f32)F5_PTR(u16, ramp->off_table)[idx + 1] * frac;
                }
                pad_record_entries[i].ramp_elapsed += vi_time_ratio_sample();
            } else {
                u8 pad_type = pad_type_entries[i].type_byte;
                pad_record_entries[i].motor_active = 0;
                pad_record_entries[i].sync_latch_id = -1;
                if (pad_type != 8 && pad_type != 4) {
                    if (pad_record_entries[i].pad_ready != 0) {
                        if (osMotorInit(pad_motor_ramp_tick_all_channels_msgq, &pad_record_entries[i], i) == 0) {
                            osMotorStop(&pad_record_entries[i]);
                        } else {
                            pad_record_entries[i].pad_ready = 0;
                        }
                        pad_record_entries[i].motor_on = 0;
                    }
                } else {
                    goto no_pad;
                }
            }
        }
        {
            u8 pad_type = pad_type_entries[i].type_byte;
            if (pad_type != 8 && pad_type != 4) {
                if (pad_record_entries[i].pad_ready == 0 && pad_record_entries[i].probe_tried == 0) {
                    pad_record_entries[i].pad_ready = (osMotorInit(pad_motor_ramp_tick_all_channels_msgq, &pad_record_entries[i], i) == 0);
                    if (pad_record_entries[i].pad_ready != 0) {
                        pad_record_entries[i].motor_on = 0;
                        pad_record_entries[i].phase_timer = 0.0f;
                    }
                    pad_record_entries[i].probe_tried = 1;
                }
                if (pad_record_entries[i].motor_active != 0 && pad_record_entries[i].pad_ready != 0) {
                    if (pad_record_entries[i].phase_timer <= 0.0f) {
                        if (pad_record_entries[i].state_flags & 1) {
                            pad_record_entries[i].state_flags &= ~1;
                            if (pad_record_entries[i].motor_on != 0) {
                                goto do_sample;
                            }
                        }
                        if (pad_record_entries[i].motor_on == 0) {
                            if (osMotorStart(&pad_record_entries[i]) == 0) {
                            do_sample:
                                pad_record_entries[i].motor_on = 1;
                                pad_record_entries[i].phase_timer = pad_record_entries[i].on_dur;
                            } else {
                                pad_record_entries[i].state_flags |= 2;
                            }
                        } else {
                            if (osMotorStop(&pad_record_entries[i]) == 0) {
                                pad_record_entries[i].motor_on = 0;
                                pad_record_entries[i].phase_timer = pad_record_entries[i].off_dur;
                            } else {
                                pad_record_entries[i].state_flags |= 2;
                            }
                        }
                    }
                    pad_record_entries[i].phase_timer -= vi_time_ratio_sample();
                }
            } else {
            no_pad:
                pad_record_entries[i].probe_tried = 0;
            }
        }
    }
}

/* --- member 1: pad_press_record_author --- */


s32 pad_press_record_author(u8 pad_idx, s32 ramp_ptr) {
    if (pad_gate_open_flag == 0) {
        osRecvMesg(((s32 *)(&pad_press_record_author_msgq)), 0, 1);
        pad_record_entries[pad_idx].motor_active = 1;
        pad_record_entries[pad_idx].state_flags = 1;
        pad_record_entries[pad_idx].ramp = (u32)(ramp_ptr);
        pad_record_entries[pad_idx].phase_timer = 0;
        pad_record_entries[pad_idx].ramp_elapsed = 0;
        pad_record_entries[pad_idx].sync_latch_id = (*(s32 *)(&g_pad_motor_seq_id_counter))++;
        if ((*(s32 *)(&g_pad_motor_seq_id_counter)) == -1) {
            g_pad_motor_seq_id_counter = 0;
        }
        osSendMesg(((s32 *)(&pad_press_record_author_msgq)), 0, 0);
        return pad_record_entries[pad_idx].sync_latch_id;
    }
    return -1;
}
/* --- member 2: sync_acquire_release_cycle --- */

s32 sync_acquire_release_cycle(s32 sync_id) {
    PadRecord *rec;
    s32 pad_idx;

    if (pad_gate_open_flag == 0) {
        osRecvMesg(((s32 *)(&pad_press_record_author_msgq)), 0, 1);
        pad_idx = 0;
        rec = pad_record_entries;
loop_next:
        pad_idx += 1;
        if ((rec->motor_active != 0) && (sync_id == rec->sync_latch_id)) {
            rec->state_flags = (u8)(rec->state_flags | 2);
            osSendMesg(((s32 *)(&pad_press_record_author_msgq)), 0, 0);
            return 1;
        }
        rec++;
        if (pad_idx >= 4) {
            osSendMesg(((s32 *)(&pad_press_record_author_msgq)), 0, 0);
            return 0;
        }
        goto loop_next;
    }
    return 0;
}

/* --- member 3: pad_pak_eeprom_reset_all_channels --- */


void pad_pak_eeprom_reset_all_channels(void) {
    s32 channel_idx;

    pad_gate_open_flag = 1;
    for (channel_idx = 0; channel_idx < 4; channel_idx++) {
        u8 pad_type;
        pad_record_entries[channel_idx].motor_active = 0;
        pad_record_entries[channel_idx].sync_latch_id = -1;
        pad_type = pad_type_entries[channel_idx].type_byte;
        if (pad_type != 8 && pad_type != 4) {
            if (pad_record_entries[channel_idx].pad_ready != 0) {
                osMotorInit(pad_motor_ramp_tick_all_channels_msgq, &pad_record_entries[channel_idx], channel_idx);
                osMotorStop(&pad_record_entries[channel_idx]);
            }
        }
    }
}

/* --- member 4: pad_controllers_reset_all --- */


void pad_controllers_reset_all(void) {
    PadType *pad_types;
    s32 i;

    osRecvMesg(((s32 *)(&pad_press_record_author_msgq)), 0, 1);
    pad_types = pad_type_entries;
    for (i = 0; i < 4; i++) {
        u8 pad_type;
        pad_record_entries[i].motor_active = 0;
        pad_record_entries[i].sync_latch_id = -1;
        pad_type = pad_types[i].type_byte;
        if (pad_type != 8 && pad_type != 4) {
            if (pad_record_entries[i].pad_ready != 0) {
                if (osMotorInit(pad_motor_ramp_tick_all_channels_msgq, &pad_record_entries[i], i) == 0) {
                    osMotorStop(&pad_record_entries[i]);
                } else {
                    pad_record_entries[i].pad_ready = 0;
                }
                pad_record_entries[i].motor_on = 0;
            }
        }
    }
    osSendMesg(((s32 *)(&pad_press_record_author_msgq)), 0, 0);
}

/* --- member 5: event_gate_service_daemon --- */


void event_gate_service_daemon(void) {
    s32 i;
    osCreateMesgQueue(((s32 *)pad_motor_ramp_tick_all_channels_msgq), &event_gate_msgq_buf_first, 1);
    osSetEventMesg(5, ((s32 *)pad_motor_ramp_tick_all_channels_msgq), 0);
    osContInit(((s32 *)pad_motor_ramp_tick_all_channels_msgq), &g_pad_connected_bitmask, pad_type_entries);
    for (i = 0; i < 3; i++) {
        g_pad_eeprom_probe_result = osEepromProbe(((s32 *)pad_motor_ramp_tick_all_channels_msgq));
    }
    osCreateMesgQueue(&event_gate_msgq, &event_gate_msgq_buf_second, 1);
    while (1) {
        osRecvMesg(&event_gate_msgq, 0, 1);
        osYieldThread();
        osRecvMesg(((s32 *)(&pad_press_record_author_msgq)), 0, 1);
        event_service_thread_running_flag = 1;
        osContStartQuery(((s32 *)pad_motor_ramp_tick_all_channels_msgq));
        osRecvMesg(((s32 *)pad_motor_ramp_tick_all_channels_msgq), 0, 1);
        osYieldThread();
        osContGetQuery(pad_type_entries);
        osContStartReadData(((s32 *)pad_motor_ramp_tick_all_channels_msgq));
        osRecvMesg(((s32 *)pad_motor_ramp_tick_all_channels_msgq), 0, 1);
        osYieldThread();
        osContGetReadData(joybus_pad_reply_records);
        pad_motor_ramp_tick_all_channels();
        event_service_thread_running_flag = 0;
        osSendMesg(((s32 *)(&pad_press_record_author_msgq)), 0, 0);
    }
}

/* --- member 6: pad_records_zero_and_event_service_spawn --- */

void pad_records_zero_and_event_service_spawn(void) {
    s32 no_response = 8;
    PadRecord *rec = pad_record_entries;
    s32 i;

    for (i = 0; i < 4; i++) {
        rec->probe_tried = 0;
        rec->pad_ready = 0;
        rec->motor_active = 0;
        rec++;
        ((PadReplyRecord *)joybus_pad_reply_records)[i].pad_rec_type = no_response;
    }
    event_service_thread_running_flag = 0;
    osCreateThread(((s32 *)(&event_gate_thread)), 0, &event_gate_service_daemon, 0, ((u8 *)(&event_gate_msgq)) + 0x5D0, 0x76);
    osStartThread(((s32 *)(&event_gate_thread)));
    audio_callback_slot_claim((s32)&post_to_event_service_queue_if_active);
}

/* --- member 7: pad_records_pump --- */

s32 pad_records_pump(void) {
    s32 i;
    if (drive_mount_base_w != 0) {
        osRecvMesg(((s32 *)(&pad_press_record_author_msgq)), 0, 1);
        for (i = 0; i < 4; i++) {
            u8 stat_type = pad_type_entries[i].type_byte;
            if (((stat_type != 8) & (stat_type != 4)) && (((PadStatusEntry *)pad_type_entries)[i].device_type & 1)) {
                u8 rec_type = ((PadReplyRecord *)joybus_pad_reply_records)[i].pad_rec_type;
                if ((rec_type != 8) & (rec_type != 4)) {
                    PadReplyRecord *dst_hdr_rec = &((PadReplyRecord *)drive_mount_base_w)[i];
                    PadReplyRecord *dst_flag_rec;
                    PadReplyRecord *dst_state_rec;
                    dst_hdr_rec->hdr_word = ((PadReplyRecord *)joybus_pad_reply_records)[i].hdr_word;
                    dst_hdr_rec->hdr_byte = ((PadReplyRecord *)joybus_pad_reply_records)[i].hdr_byte;
                    dst_flag_rec = &((PadReplyRecord *)drive_mount_base_w)[i];
                    dst_flag_rec->flag_byte = ((PadReplyRecord *)joybus_pad_reply_records)[i].flag_byte;
                    dst_state_rec = &((PadReplyRecord *)drive_mount_base_w)[i];
                    dst_state_rec->pad_rec_type = 1;
                    continue;
                }
            }
            {
                PadReplyRecord *dst_clear_rec = &((PadReplyRecord *)drive_mount_base_w)[i];
                dst_clear_rec->pad_rec_type = 0;
            }
        }
        osSendMesg(((s32 *)(&pad_press_record_author_msgq)), 0, 0);
    }
    return 1;
}

/* --- member 8: drive_mount_cells_store --- */


s32 drive_mount_cells_store(u8 mode, u32 mount_base) {
    s32 i;
    if (mode == 1) {
        drive_mount_base_w = mount_base;
        for (i = 0; i < 4; i++) {
            PadReplyRecord *rec = &((PadReplyRecord *)drive_mount_base_w)[i];
            rec->pad_rec_type = 0;
        }
        return 1;
    }
    return 0;
}

/* --- member 9: get_pad_record_active_flag --- */


u8 get_pad_record_active_flag(u8 pad_idx) {
    if (pad_idx >= 4) {
        return 0;
    }
    {
        PadRecord *tbl = pad_record_entries;
        return tbl[pad_idx].motor_active;
    }
}
/* --- member 10: pad_record_flags_clear_by_channel --- */

s32 pad_record_flags_clear_by_channel(s32 channel_idx) {
    u32 ch = channel_idx & 0xFF;
    PadRecord *tbl;
    PadRecord *rec;

    if (ch >= 4U) {
        return 0;
    }
    tbl = pad_record_entries;
    rec = &tbl[ch];
    if (rec->probe_tried != 0) {
        rec->probe_tried = 0U;
        rec->pad_ready = 0;
    }
    return 1;
}

/* --- member 11: set_pad_gate_flag_and_release_active_pad_records --- */


s32 set_pad_gate_flag_and_release_active_pad_records(u8 gate_closed) {
    if (pad_gate_open_flag == 0) {
        if (gate_closed != 0) {
            s32 i;
            for (i = 0; i < 4; i++) {
                if (pad_record_entries[i].motor_active != 0) {
                    sync_acquire_release_cycle(pad_record_entries[i].sync_latch_id);
                }
            }
        }
    }
    pad_gate_open_flag = gate_closed;
    return 1;
}

/* --- member 12: post_to_event_service_queue_if_active --- */


void post_to_event_service_queue_if_active(void) {
    if (event_service_stop_requested_flag == 0) {
        osSendMesg(&event_gate_msgq, 0, 0);
    }
}

/* --- member 13: event_gate_idle_stop_thread --- */

void event_gate_idle_stop_thread(void)

{
  while (event_service_thread_running_flag != 0) {
    osYieldThread();
  }
  event_service_stop_requested_flag = 1;
  osStopThread(((s32)&event_gate_thread));
  return;
}

/* --- member 14: event_gate_reset_start_thread --- */

void event_gate_reset_start_thread(void) {
    event_service_stop_requested_flag = 0;
    osStartThread(&event_gate_thread);
}

/* --- member 15: pad_gate_msgq_init --- */

void pad_gate_msgq_init(void)

{
  event_service_stop_requested_flag = 0;
  drive_mount_base_w = 0;
  g_pad_motor_seq_id_counter = 0;
  pad_gate_open_flag = 0;
  osCreateMesgQueue(((s32)&pad_press_record_author_msgq),((s32)&pad_gate_msgq_msgq_buf),1);
  osSendMesg(((s32)&pad_press_record_author_msgq),0,0);
  pad_records_zero_and_event_service_spawn();
  return;
}
