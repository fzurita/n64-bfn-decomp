/* Merged Pure-C TU: overlay/audio/speech_mgr (15 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"

#define SPEECH_SLOT_COUNT      8
#define SPEECH_QUEUE_CAPACITY  16
#define SPEECH_QUEUE_LAST_IDX  (SPEECH_QUEUE_CAPACITY - 1)
#define SPEECH_PAN_CENTER      0x40
#define SPEECH_MAX_VOLUME      0x7F
#define SPEECH_STREAM_INVALID  (-1)

typedef enum SpeechQueueFlags {
    SPEECH_FLAG_DUCK_MASK   = 0x06,
    SPEECH_FLAG_IF_EMPTY    = 0x08,
    SPEECH_FLAG_FLUSH       = 0x10,
    SPEECH_FLAG_LOCK        = 0x20,
    SPEECH_FLAG_BYPASS_LOCK = 0x40,
    SPEECH_FLAG_PLAY_PAUSED = 0x80
} SpeechQueueFlags;

typedef struct {
    f32 delay;
    s16 stream_id;
    u16 flags;
    u8 volume;
} SpeechQueueEntry;
typedef struct {
    f32 delay;
    u16 stream_id;
    u16 flags;
    u8 volume;
} SpeechQueueEntryU;

extern s32 g_data_drive;
extern s32 k_speech_bank_paths[];
extern u8 g_speech_ducking_active;
extern s32 g_speech_drive_handle;
extern s32 g_speech_stream_ids[];
extern s16 g_speech_next_slot;
extern u8 g_speech_q_head;
extern u8 g_speech_q_tail;
extern u8 g_speech_q_free;
extern u8 g_speech_active_slot;
extern f32 g_speech_master_vol;
extern f32 g_speech_eff_vol;
extern f32 g_speech_vol_scale;
extern u8 g_speech_locked;
extern u8 g_speech_paused;
extern u8 g_speech_disabled;
extern u8 g_speech_slot_vols[];
extern s32 g_mission_flags;
extern u16 g_speech_active_id;

extern s32 drive_ring_post_open();
extern s32 streamSetTable();
extern void streamInit(s32);
extern s32 sndStreamAlloc(s32, s32, s32, u8, s32, s32, s32, s32);
extern void sndStreamMixParameter(s32, u8, s32, s32, s32);
extern void sndPauseVolume(s32, s32, s32);
extern void streamExit(void);
extern void drive_ring_post_close(s32);
extern f32 sndStreamGetPos(s32, f32 *);

extern f32 g_speech_delay_timer;
extern f32 g_speech_fade_timer;
extern void sndStreamFree(u32);
extern u8 g_speech_queue[];

s32 speech_init(u8 bank_idx, u8 master_vol) {

    s32 ret;
    s32 slot_idx;

    streamInit(0);
    g_speech_q_tail = 0;
    g_speech_q_head = 0;
    g_speech_q_free = SPEECH_QUEUE_CAPACITY;
    g_speech_active_slot = 0;
    g_speech_delay_timer = 0.0f;
    g_speech_fade_timer = 0.0f;
    g_speech_master_vol = g_speech_eff_vol = (f32)master_vol / 127.0f;
    g_speech_vol_scale = 1.0f;
    g_speech_drive_handle = drive_ring_post_open(0, g_data_drive, k_speech_bank_paths[bank_idx], 1);
    ret = streamSetTable(g_speech_drive_handle, 0);
    for (slot_idx = 0; slot_idx < SPEECH_SLOT_COUNT; slot_idx++) {
        g_speech_stream_ids[slot_idx] = SPEECH_STREAM_INVALID;
    }
    g_speech_next_slot = 0;
    g_speech_ducking_active = 0;
    g_speech_locked = 0;
    g_speech_paused = 0;
    g_speech_disabled = 0;
    return ret;
}

static __inline__ void free_slot(u8 slot_idx) {
    extern s32 sndStreamCheck(s32);

    if (g_speech_stream_ids[slot_idx] != SPEECH_STREAM_INVALID) {
        if (sndStreamCheck(g_speech_stream_ids[slot_idx]) != 0) {
            sndStreamFree(g_speech_stream_ids[slot_idx]);
        }
        g_speech_stream_ids[slot_idx] = SPEECH_STREAM_INVALID;
    }
}

static __inline__ void free_slot_checked(u8 slot_idx) {
    extern s32 sndStreamCheck(s32);

    if (slot_idx < (u32)SPEECH_SLOT_COUNT) {
        if (g_speech_stream_ids[slot_idx] != SPEECH_STREAM_INVALID) {
            if (sndStreamCheck(g_speech_stream_ids[slot_idx]) != 0) {
                sndStreamFree(g_speech_stream_ids[slot_idx]);
            }
            g_speech_stream_ids[slot_idx] = SPEECH_STREAM_INVALID;
        }
    }
}

s32 speech_play_stream(s32 stream_id, u8 volume) {
    s32 alloc_handle;

    if (stream_id >= 0) {
        g_speech_next_slot = (g_speech_next_slot + 1) % SPEECH_SLOT_COUNT;
        free_slot(g_speech_next_slot);
        alloc_handle = sndStreamAlloc(stream_id, 0, INVALID_IDX_U8, (u8)(g_speech_eff_vol * (f32)volume), SPEECH_PAN_CENTER, 0, 0, 0);
        if (alloc_handle != SPEECH_STREAM_INVALID) {
            g_speech_stream_ids[g_speech_next_slot] = alloc_handle;
            g_speech_slot_vols[g_speech_next_slot] = volume;
            return (u8)((u8)g_speech_next_slot + 1);
        }
    }
    return 0;
}

void speech_set_volume_scale(f32 scale) {
    extern s32 sndStreamCheck(s32);

    u8 slot_num;
    g_speech_vol_scale = scale;
    g_speech_eff_vol = g_speech_master_vol * scale;
    for (slot_num = 1; slot_num < SPEECH_SLOT_COUNT + 1; slot_num++) {
        s32 is_active = (slot_num != 0 && g_speech_stream_ids[slot_num - 1] != SPEECH_STREAM_INVALID) ? sndStreamCheck(g_speech_stream_ids[slot_num - 1]) : 0;
        if ((u8)is_active == 1) {
            u8 mixed_vol = (f32)g_speech_slot_vols[slot_num - 1] * g_speech_eff_vol;
            if (g_speech_stream_ids[slot_num - 1] != SPEECH_STREAM_INVALID) {
                sndStreamMixParameter(g_speech_stream_ids[slot_num - 1], mixed_vol, SPEECH_PAN_CENTER, 0, 0);
            }
        }
    }
}

void speech_queue_back(s32 stream_id, u8 volume, f32 delay, u16 flags) {

    if (g_speech_disabled != 0) {
        return;
    }
    if ((g_speech_locked != 0 && !(flags & SPEECH_FLAG_BYPASS_LOCK)) || (g_speech_q_free != SPEECH_QUEUE_CAPACITY && (flags & SPEECH_FLAG_IF_EMPTY)) || g_speech_master_vol <= 0.0f) {
        return;
    }
    if (flags & SPEECH_FLAG_FLUSH) {
        free_slot_checked(g_speech_active_slot - 1);
        g_speech_q_tail = 0;
        g_speech_q_head = 0;
        g_speech_q_free = SPEECH_QUEUE_CAPACITY;
        g_speech_active_slot = 0;
        g_speech_delay_timer = 0.0f;
        g_speech_fade_timer = 0.0f;
    }
    if (g_speech_q_free != 0) {
        if (g_speech_q_free == SPEECH_QUEUE_CAPACITY) {
            if (delay < 0.5f && g_speech_ducking_active == 0 && (flags & SPEECH_FLAG_DUCK_MASK)) {
                delay = 0.5f;
            }
            g_speech_delay_timer = delay;
        }
        ((SpeechQueueEntry *)g_speech_queue)[g_speech_q_tail].stream_id = stream_id;
        ((SpeechQueueEntry *)g_speech_queue)[g_speech_q_tail].flags = flags;
        ((SpeechQueueEntry *)g_speech_queue)[g_speech_q_tail].volume = volume;
        ((SpeechQueueEntry *)g_speech_queue)[g_speech_q_tail].delay = delay;
        g_speech_q_tail = (g_speech_q_tail + 1) % SPEECH_QUEUE_CAPACITY;
        g_speech_q_free--;
    }
    if (flags & SPEECH_FLAG_LOCK) {
        g_speech_locked = 1;
    }
}

void speech_queue_front(s32 stream_id, u8 volume, f32 delay, u16 flags) {

    if (g_speech_disabled != 0) {
        return;
    }
    if ((g_speech_locked != 0 && !(flags & SPEECH_FLAG_BYPASS_LOCK)) || (g_speech_q_free != SPEECH_QUEUE_CAPACITY && (flags & SPEECH_FLAG_IF_EMPTY)) || g_speech_master_vol <= 0.0f) {
        return;
    }
    if (flags & SPEECH_FLAG_FLUSH) {
        free_slot_checked(g_speech_active_slot - 1);
        g_speech_q_tail = 0;
        g_speech_q_head = 0;
        g_speech_q_free = SPEECH_QUEUE_CAPACITY;
        g_speech_active_slot = 0;
        g_speech_delay_timer = 0.0f;
        g_speech_fade_timer = 0.0f;
    }
    if (g_speech_q_free != 0) {
        s32 prev_head = (g_speech_q_head + SPEECH_QUEUE_LAST_IDX) % SPEECH_QUEUE_CAPACITY;
        if (delay < 0.5f && g_speech_ducking_active == 0 && (flags & SPEECH_FLAG_DUCK_MASK)) {
            delay = 0.5f;
        }
        g_speech_delay_timer = delay;
        ((SpeechQueueEntry *)g_speech_queue)[prev_head].stream_id = stream_id;
        ((SpeechQueueEntry *)g_speech_queue)[prev_head].flags = flags;
        ((SpeechQueueEntry *)g_speech_queue)[prev_head].volume = volume;
        ((SpeechQueueEntry *)g_speech_queue)[prev_head].delay = delay;
        g_speech_q_head = prev_head;
        g_speech_q_free--;
    }
    if (flags & SPEECH_FLAG_LOCK) {
        g_speech_locked = 1;
    }
}

static __inline__ s32 stream_active(u8 slot_num) {
    extern s32 sndStreamCheck(s32);

    s32 slot_id = slot_num;
    if (slot_id != 0) {
        s32 stream_handle = g_speech_stream_ids[slot_id - 1];
        if (stream_handle != SPEECH_STREAM_INVALID) {
            return sndStreamCheck(stream_handle);
        }
    }
    return 0;
}

static __inline__ void set_mix(u8 slot_num, u8 vol) {
    if (g_speech_stream_ids[slot_num - 1] != SPEECH_STREAM_INVALID) {
        sndStreamMixParameter(g_speech_stream_ids[slot_num - 1], vol, SPEECH_PAN_CENTER, 0, 0);
    }
}

void speech_update(f32 dt) {

    if (g_speech_q_tail != g_speech_q_head || g_speech_q_free != SPEECH_QUEUE_CAPACITY) {
        if ((u8)stream_active(g_speech_active_slot) == 0 && (g_speech_paused == 0 || (g_speech_fade_timer <= 0.0f && (((SpeechQueueEntryU *)g_speech_queue)[g_speech_q_head].flags & SPEECH_FLAG_PLAY_PAUSED)))) {
            if (g_speech_delay_timer <= 0.0f) {
                g_speech_active_slot = speech_play_stream(((SpeechQueueEntryU *)g_speech_queue)[g_speech_q_head].stream_id, ((SpeechQueueEntryU *)g_speech_queue)[g_speech_q_head].volume);
                g_speech_active_id = ((SpeechQueueEntryU *)g_speech_queue)[g_speech_q_head].stream_id;
                g_speech_q_head = (g_speech_q_head + 1) % SPEECH_QUEUE_CAPACITY;
                g_speech_q_free++;
                if (g_speech_q_tail != g_speech_q_head) {
                    g_speech_delay_timer = ((SpeechQueueEntryU *)g_speech_queue)[g_speech_q_head].delay;
                } else {
                    g_speech_delay_timer = 0.0f;
                }
            } else if (g_speech_ducking_active == 0 && (((SpeechQueueEntryU *)g_speech_queue)[g_speech_q_head].flags & SPEECH_FLAG_DUCK_MASK)) {
                g_speech_delay_timer -= dt;
                if (g_speech_delay_timer < 0.5f) {
                    sndPauseVolume(0x46, 0x258, 0xFD);
                    if (!(g_mission_flags & MISSION_FLAG_HANGAR_ACTIVE)) {
                        sndPauseVolume(0x5A, 0x258, 0xFE);
                    }
                    g_speech_ducking_active = 1;
                }
            } else {
                g_speech_delay_timer -= dt;
                if (g_speech_delay_timer < 0.0f) {
                    g_speech_delay_timer = 0.0f;
                }
            }
        }
    } else if (g_speech_ducking_active != 0) {
        if ((u8)stream_active(g_speech_active_slot) == 0) {
            g_speech_delay_timer += dt;
            if (g_speech_delay_timer >= 0.25f) {
                sndPauseVolume(SPEECH_MAX_VOLUME, 0x12C, INVALID_IDX_U8);
                g_speech_ducking_active = 0;
            }
        }
    }
    if (g_speech_fade_timer > 0.0f) {
        g_speech_fade_timer -= 2.0f * dt;
        if (g_speech_fade_timer < 0.0f) {
            g_speech_fade_timer = 0.0f;
            free_slot_checked(g_speech_active_slot - 1);
        }
        if ((u8)stream_active(g_speech_active_slot) != 0) {
            set_mix(g_speech_active_slot, (f32)g_speech_slot_vols[g_speech_active_slot - 1] * g_speech_eff_vol * g_speech_fade_timer);
        }
    }
}

void speech_stop_and_lock(void) {
    extern s32 sndStreamCheck(s32);

    u8 slot_idx = g_speech_active_slot - 1;

    if (slot_idx < SPEECH_SLOT_COUNT) {
        if (g_speech_stream_ids[slot_idx] != SPEECH_STREAM_INVALID) {
            if (sndStreamCheck(g_speech_stream_ids[slot_idx]) != 0) {
                sndStreamFree(g_speech_stream_ids[slot_idx]);
            }
            g_speech_stream_ids[slot_idx] = SPEECH_STREAM_INVALID;
        }
    }
    g_speech_q_tail = 0;
    g_speech_q_head = 0;
    g_speech_q_free = SPEECH_QUEUE_CAPACITY;
    g_speech_active_slot = 0;
    g_speech_delay_timer = 0;
    g_speech_fade_timer = 0;
    g_speech_disabled = 1;
}

s32 speech_shutdown(void) {
    streamExit();
    drive_ring_post_close(g_speech_drive_handle);
    return 1;
}

void speech_stop_slot(s32 slot_num) {
    extern s32 sndStreamCheck(s32);

    u32 slot_idx = (slot_num - 1) & 0xFF;

    if (slot_idx < (u32)SPEECH_SLOT_COUNT) {
        if (g_speech_stream_ids[slot_idx] != SPEECH_STREAM_INVALID) {
            if (sndStreamCheck(g_speech_stream_ids[slot_idx]) != 0) {
                sndStreamFree(g_speech_stream_ids[slot_idx]);
            }
            g_speech_stream_ids[slot_idx] = SPEECH_STREAM_INVALID;
        }
    }
}

s32 speech_is_slot_active(u8 slot_num) {
    extern s32 sndStreamCheck();

    s32 stream_handle;
    s32 slot_id;

    slot_id = slot_num;
    if (slot_id != 0) {
        stream_handle = g_speech_stream_ids[slot_id - 1];
        if (stream_handle != SPEECH_STREAM_INVALID) {
            return sndStreamCheck(stream_handle);
        }
        return 0;
    }
    return 0;
}

void speech_set_master_volume(u8 master_vol) {
    g_speech_master_vol = (f32)master_vol / 127.0f;
    speech_set_volume_scale(g_speech_vol_scale);
}

s32 speech_is_idle(void) {
    if (g_speech_q_tail == g_speech_q_head) {
        if ((u8)stream_active(g_speech_active_slot) == 0) {
            return 1;
        }
    }
    return 0;
}

void speech_fade_out_and_lock(void) {

    u8 saved_slot;

    g_speech_q_tail = 0;
    g_speech_q_head = 0;
    g_speech_q_free = SPEECH_QUEUE_CAPACITY;
    g_speech_delay_timer = 0;
    saved_slot = g_speech_active_slot;
    g_speech_locked = 1;
    g_speech_active_slot = saved_slot;
    g_speech_fade_timer = 1.0f;
}

void speech_unlock(void) {
    g_speech_locked = 0;
    g_speech_disabled = 0;
}

void speech_pause(void) {

    g_speech_paused = 1;
    g_speech_fade_timer = 1.0f;
}

void speech_resume(void) {
    g_speech_paused = 0;
}

s32 speech_get_current_remaining(f32 *remaining_out) {
    if ((u8)stream_active(g_speech_active_slot) != 0) {
        if (remaining_out != NULL) {
            f32 total_len;
            f32 cur_pos = sndStreamGetPos(g_speech_stream_ids[g_speech_active_slot - 1], &total_len);
            *remaining_out = total_len - cur_pos;
        }
        return g_speech_active_id;
    }
    return SPEECH_STREAM_INVALID;
}
