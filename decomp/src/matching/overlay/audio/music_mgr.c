/* Merged Pure-C TU: overlay/audio/music_mgr (16 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"

#include "bfn_constants.h"
#include "ovl_enums.h"
typedef enum MusicChannelIdx {
    MUSIC_CHANNEL_BASE = 0,
    MUSIC_CHANNEL_ZONE = 1
} MusicChannelIdx;

/* Bitflags shared between g_music_mgr.flags and per-channel slot->flags */
enum {
    MUSIC_FLAG_BASE_ACTIVE      = 0x00000001,
    MUSIC_FLAG_ZONE_ACTIVE      = 0x00000002,
    MUSIC_FLAG_STINGER_ACTIVE   = 0x00000004,
    MUSIC_FLAG_STINGER_RESUME   = 0x00000010,
    MUSIC_FLAG_REQ_ZONE_ENTER   = 0x00000100,
    MUSIC_FLAG_REQ_STINGER      = 0x00000200,
    MUSIC_FLAG_REQ_ZONE_LEAVE   = 0x00000400,
    MUSIC_FLAG_REQ_BASE_SONG    = 0x00000800,
    MUSIC_FLAG_REQ_ZONE_CHANGE  = 0x00001000,
    MUSIC_FLAG_REQ_STINGER_STOP = 0x00002000,
    MUSIC_FLAG_TRANS_ENTER_ZONE = 0x00010000,
    MUSIC_FLAG_TRANS_STINGER    = 0x00020000,
    MUSIC_FLAG_TRANS_LEAVE_ZONE = 0x00040000,
    MUSIC_FLAG_SEQ_PLAYING      = 0x01000000,
    MUSIC_FLAG_FADING           = 0x04000000,
    MUSIC_FLAG_CROSSFADING      = 0x08000000,
    MUSIC_FLAG_STATE_MASK       = 0x0F000000
};

#define MUSIC_SONG_END_DEFAULT     0x43
#define MUSIC_SONG_ATTRACT_THEED   0x44
#define MUSIC_MAX_VOL              0x7F
#define MUSIC_STINGER_STOP_FADE_MS 500

typedef struct {
    u8 pad_00[0x60];
    s32 song_list_off;
} MusicLevelDataHdr;

typedef struct {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u16 cur_song_id;
    /* 0x06 */ u16 next_song_id;
    /* 0x08 */ s32 seq_id;
    /* 0x0C */ s32 next_seq_id;
    /* 0x10 */ u8 pad_10[0x0D];
    /* 0x1D */ u8 cur_vol;
    /* 0x1E */ u8 next_vol;
    /* 0x1F */ u8 pad_1F;
} MusicSeqSlot;
typedef struct {
    /* 0x00 */ u32 flags;
    /* 0x04 */ MusicSeqSlot slots[3];
} MusicSeqMgr;
typedef struct {
    s32 flags;
    u16 cur_song_id;
    u16 next_song_id;
    s32 seq_handle;
    s32 fade_handle;
    f32 priority;
    f32 fade_out;
    f32 fade_in;
    u8 crossfade;
    u8 cur_vol;
    u8 next_vol;
    u8 pad_1F;
} MusicChannel;
typedef struct {
    s32 flags;
    MusicChannel slots[3];
} MusicMgrView;
typedef struct {
    u32 flags;          /* 0x00 */
    u16 pad_04;         /* 0x04 */
    u16 seq_id;         /* 0x06 */
    s32 handle;         /* 0x08 */
    s32 fade_handle;    /* 0x0C */
    u32 pad_10;         /* 0x10 */
    f32 fade_out;       /* 0x14 */
    f32 fade_in;        /* 0x18 */
    u8 crossfade;       /* 0x1C */
    u8 pad_1D;          /* 0x1D */
    u8 vol;             /* 0x1E */
    u8 pad_1F;          /* 0x1F */
} MusicTransSlot;
typedef struct {
    s32 flags;          /* 0x00 */
    u8 pad_04[0x0A];
    u16 fade_in;        /* 0x0E */
    u8 vol;             /* 0x10 */
    u8 pad_11[0x2F];
} MusicPlayParams;
typedef struct {
    s32 old_handle;     /* 0x00 */
    u16 fade_out;       /* 0x04 */
    u16 pad_06;         /* 0x06 */
    s32 new_handle;     /* 0x08 */
    u16 fade_in;        /* 0x0C */
    u16 pad_0E;         /* 0x0E */
    s32 song_data;      /* 0x10 */
    s16 group_id;       /* 0x14 */
    u16 seq_id;         /* 0x16 */
    u8 vol;             /* 0x18 */
    u8 pad_19[0x0D];
    u8 mode;            /* 0x26 */
    u8 pad_27[0x19];
} MusicXFadeParams;
typedef struct {
    u32 flags;
    u16 cur_song_id;
    u16 pad_06;
    s32 seq_id;
    u8 pad_0c[0x14];
} MusicStopSlot;
typedef struct {
    u32 flags;
    MusicStopSlot slots[2];
} MusicStopMgr;
typedef struct MusicChannelState {
    s32 flags;
    u16 cur_song_id;
    s16 next_song_id;
    s32 seq_handle;
    s32 fade_handle;
    f32 priority;
    f32 fade_out;
    f32 fade_in;
    u8 crossfade;
    u8 cur_vol;
    s8 next_vol;
    u8 pad_1F;
} MusicChannelState;
typedef struct {
    s32 flags;
    u16 cur_song_id;
    u16 next_song_id;
    s32 seq_handle;
    s32 fade_handle;
    f32 priority;
    f32 fade_out;
    f32 fade_in;
    u8 crossfade;
    u8 cur_vol;
    u8 next_vol;
    u8 pad_1F;
} MusicBaseCh;
typedef struct {
    s32 flags;
    u16 cur_song_id;
    s16 next_song_id;
    s32 seq_handle;
    s32 fade_handle;
    f32 priority;
    f32 fade_out;
    f32 fade_in;
    u8 crossfade;
    u8 cur_vol;
    s8 next_vol;
    u8 pad_1F;
} MusicStingerCh;
typedef struct {
    s32 flags;
    u16 cur_song_id;
    s16 next_song_id;
    s32 seq;
    u8 pad_0c[0xC];
    f32 fade;
} MusicResumeCh;
typedef struct {
    s32 flags;
    u8 pad_04[0xA];
    s16 fade_in_ms;
    u8 vol;
    u8 pad_11[0x2B];
} MusicResumeParams;

extern u8 g_current_level_id;
extern u8 g_is_low_ram_4mb;
extern s32 g_mission_flags;
extern s32 k_level_aux_reverb_cfg[];
extern u32 g_level_data;
extern MusicMgrView g_music_mgr;
extern const char k_str_error_can_t_change_song_while_changi[];
extern const char k_str_error_can_t_leave_music_zone_because[];

extern void mem_zero_dcache(void *, s32);
extern void sndAddStudioInput(s32, s32);
extern void sound_push_song_group(s32);
extern void sound_load_song_data(s32);
extern s32 sndSeqGetValid(s32);
extern s32 sndSeqCrossFadeDone(s32 *);
extern void sndSeqVolume(s32, u16, s32, s32);
extern void sndSeqCrossFade(MusicXFadeParams *, s32 *);
extern s16 sound_get_song_group_id(u16);
extern s32 sound_get_song_data(u16);
extern void sndSeqStop(s32);
extern void sndSeqContinue(s32);
void music_leave_zone_apply(void);
void music_transition_channel(MusicTransSlot *old_slot, MusicTransSlot *new_slot, s32 crossfade);
void music_stop_channel(s32 channel_index);
void music_enter_zone_apply(void);
void music_base_song_apply(void);
void music_stinger_apply(void);
void music_resume_channel(MusicResumeCh *channel);
void music_log_error_noop(const char *fmt, ...);

extern s32 sound_song_play(u16, s32);

void music_init(void) {
    s32 aux_reverb;
    s32 song_list_off;
    u16 *song_entry;
    u16 song_id;
    MusicSeqMgr *mgr;

    if (!(g_mission_flags & MISSION_FLAG_END_TRIGGERED)) {
        song_list_off = F5_PTR(MusicLevelDataHdr, g_level_data)->song_list_off;
        if ((song_list_off != 0) && (song_entry = (u16 *)(song_list_off + g_level_data), song_id = *song_entry, (song_id != INVALID_IDX_U16))) {
            do {
                if (song_id != 0) {
                    sound_push_song_group((song_id - 1) & INVALID_IDX_U16);
                    sound_load_song_data(*song_entry - 1);
                }
                song_entry += 1;
                song_id = *song_entry;
            } while (song_id != INVALID_IDX_U16);
        }
    } else if (g_current_level_id == LEVEL_ATTRACT_THEED) {
        sound_push_song_group(MUSIC_SONG_ATTRACT_THEED);
        sound_load_song_data(MUSIC_SONG_ATTRACT_THEED);
    } else {
        sound_push_song_group(MUSIC_SONG_END_DEFAULT);
        sound_load_song_data(MUSIC_SONG_END_DEFAULT);
    }
    mgr = (MusicSeqMgr *)&g_music_mgr;
    mem_zero_dcache(mgr, 0x64);
    mgr->slots[2].cur_song_id = INVALID_IDX_U16;
    mgr->slots[1].cur_song_id = INVALID_IDX_U16;
    mgr->slots[0].cur_song_id = INVALID_IDX_U16;
    aux_reverb = k_level_aux_reverb_cfg[g_current_level_id];
    mgr->slots[2].next_seq_id = -1;
    mgr->slots[1].next_seq_id = -1;
    mgr->slots[0].next_seq_id = -1;
    mgr->slots[2].seq_id = -1;
    mgr->slots[1].seq_id = -1;
    mgr->slots[0].seq_id = -1;
    if (aux_reverb != 0) {
        if (g_is_low_ram_4mb == 0) {
            sndAddStudioInput(0, aux_reverb);
        }
    }
}

void music_update(void) {
    MusicSeqSlot *slot;

    if (!(((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_STINGER_ACTIVE)) {
        slot = &((MusicSeqMgr *)&g_music_mgr)->slots[0];
        if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_ZONE_ACTIVE) {
            slot = &((MusicSeqMgr *)&g_music_mgr)->slots[1];
        }
    } else {
        slot = &((MusicSeqMgr *)&g_music_mgr)->slots[2];
    }

    if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_FADING) {
        u32 set_mask = 0;
        u32 clr_mask = 0;

        if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_TRANS_LEAVE_ZONE) {
            if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_CROSSFADING) {
                if (sndSeqCrossFadeDone(&((MusicSeqMgr *)&g_music_mgr)->slots[0].seq_id) != 0) {
                    clr_mask = MUSIC_FLAG_CROSSFADING | MUSIC_FLAG_FADING | MUSIC_FLAG_TRANS_LEAVE_ZONE | MUSIC_FLAG_STINGER_ACTIVE | MUSIC_FLAG_ZONE_ACTIVE;
                    slot->next_seq_id = -1;
                    slot->seq_id = -1;
                    ((MusicSeqMgr *)&g_music_mgr)->slots[0].flags &= ~(MUSIC_FLAG_CROSSFADING | MUSIC_FLAG_FADING | MUSIC_FLAG_TRANS_LEAVE_ZONE | MUSIC_FLAG_STINGER_ACTIVE | MUSIC_FLAG_ZONE_ACTIVE);
                }
            } else if (sndSeqGetValid(slot->seq_id) == 0) {
                slot->next_seq_id = -1;
                slot->seq_id = -1;
                clr_mask = MUSIC_FLAG_FADING | MUSIC_FLAG_SEQ_PLAYING | MUSIC_FLAG_TRANS_ENTER_ZONE | MUSIC_FLAG_STINGER_ACTIVE | MUSIC_FLAG_ZONE_ACTIVE;
                if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_BASE_ACTIVE) {
                    set_mask = MUSIC_FLAG_REQ_BASE_SONG;
                    ((MusicSeqMgr *)&g_music_mgr)->slots[0].next_song_id = ((MusicSeqMgr *)&g_music_mgr)->slots[0].cur_song_id;
                    ((MusicSeqMgr *)&g_music_mgr)->slots[0].next_vol = ((MusicSeqMgr *)&g_music_mgr)->slots[0].cur_vol;
                }
                ((MusicSeqMgr *)&g_music_mgr)->slots[0].flags &= ~(MUSIC_FLAG_FADING | MUSIC_FLAG_SEQ_PLAYING | MUSIC_FLAG_TRANS_ENTER_ZONE | MUSIC_FLAG_STINGER_ACTIVE | MUSIC_FLAG_ZONE_ACTIVE);
            }
        } else if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_TRANS_ENTER_ZONE) {
            if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_CROSSFADING) {
                if (sndSeqCrossFadeDone(&slot->next_seq_id) != 0) {
                    s32 next = slot->next_seq_id;
                    clr_mask = MUSIC_FLAG_CROSSFADING | MUSIC_FLAG_FADING | MUSIC_FLAG_TRANS_ENTER_ZONE;
                    slot->next_seq_id = -1;
                    slot->seq_id = next;
                    slot->cur_vol = slot->next_vol;
                    slot->cur_song_id = slot->next_song_id;
                    ((MusicSeqMgr *)&g_music_mgr)->slots[1].flags &= ~(MUSIC_FLAG_CROSSFADING | MUSIC_FLAG_FADING | MUSIC_FLAG_TRANS_ENTER_ZONE);
                }
            } else if (sndSeqGetValid(slot->seq_id) == 0) {
                clr_mask = MUSIC_FLAG_FADING | MUSIC_FLAG_SEQ_PLAYING | MUSIC_FLAG_TRANS_ENTER_ZONE;
                set_mask = MUSIC_FLAG_REQ_BASE_SONG;
                if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_ZONE_ACTIVE) {
                    set_mask = MUSIC_FLAG_REQ_ZONE_CHANGE;
                }
                ((MusicSeqMgr *)&g_music_mgr)->slots[1].flags &= ~(MUSIC_FLAG_FADING | MUSIC_FLAG_SEQ_PLAYING | MUSIC_FLAG_TRANS_ENTER_ZONE);
            }
        } else if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_TRANS_STINGER) {
            if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_CROSSFADING) {
                if (sndSeqCrossFadeDone(&slot->next_seq_id) != 0) {
                    s32 next = slot->next_seq_id;
                    clr_mask = MUSIC_FLAG_CROSSFADING | MUSIC_FLAG_FADING | MUSIC_FLAG_TRANS_STINGER;
                    slot->next_seq_id = -1;
                    slot->seq_id = next;
                    slot->cur_vol = slot->next_vol;
                    slot->cur_song_id = slot->next_song_id;
                    ((MusicSeqMgr *)&g_music_mgr)->slots[2].flags &= ~(MUSIC_FLAG_CROSSFADING | MUSIC_FLAG_FADING | MUSIC_FLAG_TRANS_STINGER);
                }
            }
        } else if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_CROSSFADING) {
            if (sndSeqCrossFadeDone(&slot->next_seq_id) != 0) {
                s32 next = slot->next_seq_id;
                clr_mask = MUSIC_FLAG_CROSSFADING | MUSIC_FLAG_FADING;
                slot->next_seq_id = -1;
                slot->seq_id = next;
                slot->cur_song_id = slot->next_song_id;
                slot->cur_vol = slot->next_vol;
            }
        } else if (sndSeqGetValid(slot->seq_id) == 0) {
            clr_mask = MUSIC_FLAG_FADING | MUSIC_FLAG_SEQ_PLAYING;
            set_mask = MUSIC_FLAG_REQ_BASE_SONG;
            if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_ZONE_ACTIVE) {
                set_mask = MUSIC_FLAG_REQ_ZONE_CHANGE;
            }
        }

        ((MusicSeqMgr *)&g_music_mgr)->flags = (((MusicSeqMgr *)&g_music_mgr)->flags & ~clr_mask) | set_mask;
        slot->flags = (slot->flags & ~clr_mask) | set_mask;
    } else if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_STINGER_ACTIVE) {
        if (sndSeqGetValid(slot->seq_id) == 0) {
            if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_STINGER_RESUME) {
                if ((((MusicSeqMgr *)&g_music_mgr)->flags & (MUSIC_FLAG_REQ_ZONE_CHANGE | MUSIC_FLAG_REQ_ZONE_LEAVE)) && (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_ZONE_ACTIVE)) {
                    music_stop_channel(1);
                    ((MusicSeqMgr *)&g_music_mgr)->flags &= ~MUSIC_FLAG_REQ_ZONE_LEAVE;
                }
                if ((((MusicSeqMgr *)&g_music_mgr)->flags & (MUSIC_FLAG_REQ_BASE_SONG | MUSIC_FLAG_BASE_ACTIVE)) == (MUSIC_FLAG_REQ_BASE_SONG | MUSIC_FLAG_BASE_ACTIVE)) {
                    music_stop_channel(0);
                }
                if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_ZONE_ACTIVE) {
                    music_resume_channel((MusicResumeCh *)&((MusicSeqMgr *)&g_music_mgr)->slots[1]);
                } else if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_BASE_ACTIVE) {
                    music_resume_channel((MusicResumeCh *)&((MusicSeqMgr *)&g_music_mgr)->slots[0]);
                }
            }
            ((MusicSeqMgr *)&g_music_mgr)->flags &= ~(MUSIC_FLAG_REQ_STINGER_STOP | MUSIC_FLAG_STINGER_RESUME | MUSIC_FLAG_STINGER_ACTIVE);
            slot->flags &= ~(MUSIC_FLAG_REQ_STINGER_STOP | MUSIC_FLAG_STINGER_RESUME | MUSIC_FLAG_STINGER_ACTIVE);
        }
        if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_REQ_STINGER_STOP) {
            ((MusicSeqMgr *)&g_music_mgr)->flags &= ~MUSIC_FLAG_REQ_STINGER_STOP;
            sndSeqVolume(0, MUSIC_STINGER_STOP_FADE_MS, slot->seq_id, 1);
        }
    }

    if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_REQ_STINGER) {
        music_stinger_apply();
    } else if (((MusicSeqMgr *)&g_music_mgr)->flags & (MUSIC_FLAG_REQ_ZONE_CHANGE | MUSIC_FLAG_REQ_ZONE_ENTER)) {
        music_enter_zone_apply();
    } else if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_REQ_ZONE_LEAVE) {
        music_leave_zone_apply();
    } else if (((MusicSeqMgr *)&g_music_mgr)->flags & MUSIC_FLAG_REQ_BASE_SONG) {
        music_base_song_apply();
    }
}

void music_leave_zone_apply(void) {
    MusicChannel *ch = &g_music_mgr.slots[1];
    MusicMgrView *mgr = &g_music_mgr;

    if (!(mgr->flags & MUSIC_FLAG_STINGER_ACTIVE)) {
        if (((mgr->flags ^ MUSIC_FLAG_BASE_ACTIVE) & MUSIC_FLAG_BASE_ACTIVE) || sndSeqGetValid(mgr->slots[0].seq_handle) == 0) {
            ch->fade_out = mgr->slots[0].fade_out;
            music_transition_channel((MusicTransSlot *)ch, NULL, 0);
            mgr->flags = (mgr->flags & ~MUSIC_FLAG_REQ_ZONE_LEAVE) | MUSIC_FLAG_TRANS_LEAVE_ZONE;
        } else {
            mgr->slots[0].next_song_id = mgr->slots[0].cur_song_id;
            mgr->slots[0].next_vol = mgr->slots[0].cur_vol;
            mgr->slots[0].fade_handle = mgr->slots[0].seq_handle;
            music_transition_channel((MusicTransSlot *)ch, (MusicTransSlot *)&mgr->slots[0], 0);
            mgr->flags = (mgr->flags & ~MUSIC_FLAG_REQ_ZONE_LEAVE) | MUSIC_FLAG_TRANS_LEAVE_ZONE;
        }
    }
}

void music_transition_channel(MusicTransSlot *old_slot, MusicTransSlot *new_slot, s32 crossfade) {

    MusicPlayParams play_params;
    MusicXFadeParams xfade;

    if (new_slot == NULL) {
        sndSeqVolume(0, (u16)(u32)(old_slot->fade_out * 1000.0f), old_slot->handle, (crossfade != 0) ? 2 : 1);
        old_slot->flags |= MUSIC_FLAG_FADING;
        ((MusicTransSlot *)&g_music_mgr)->flags |= MUSIC_FLAG_FADING;
        return;
    }
    if (old_slot == NULL || sndSeqGetValid(old_slot->handle) == 0) {
        mem_zero_dcache(&play_params, 0x20);
        play_params.flags = 4;
        play_params.vol = new_slot->vol;
        play_params.fade_in = (u16)(u32)(new_slot->fade_in * 1000.0f);
        new_slot->handle = sound_song_play(new_slot->seq_id, &play_params);
        new_slot->flags |= MUSIC_FLAG_SEQ_PLAYING;
        return;
    }
    if (new_slot->crossfade != 0) {
        s32 mode;
        mem_zero_dcache(&xfade, 0x28);
        xfade.old_handle = old_slot->handle;
        xfade.new_handle = new_slot->fade_handle;
        xfade.fade_out = (u16)(u32)(new_slot->fade_out * 1000.0f);
        xfade.fade_in = (u16)(u32)(new_slot->fade_in * 1000.0f);
        xfade.song_data = sound_get_song_data(new_slot->seq_id);
        xfade.group_id = sound_get_song_group_id(new_slot->seq_id);
        xfade.seq_id = new_slot->seq_id;
        xfade.vol = new_slot->vol;
        mode = (sndSeqGetValid(xfade.new_handle) != 0) ? 2 : 0;
        if (crossfade != 0) {
            mode |= 1;
        }
        new_slot->flags |= (MUSIC_FLAG_CROSSFADING | MUSIC_FLAG_FADING);
        xfade.mode = mode;
        ((MusicTransSlot *)&g_music_mgr)->flags |= (MUSIC_FLAG_CROSSFADING | MUSIC_FLAG_FADING);
        sndSeqCrossFade(&xfade, &new_slot->fade_handle);
        return;
    }
    sndSeqVolume(0, (u16)(u32)(new_slot->fade_out * 1000.0f), old_slot->handle, (crossfade != 0) ? 2 : 1);
    new_slot->flags |= MUSIC_FLAG_FADING;
    ((MusicTransSlot *)&g_music_mgr)->flags |= MUSIC_FLAG_FADING;
}

const char k_str_error_can_t_change_song_while_changi[64] = "ERROR : Can't change song while changing song is in progress!";
const char k_str_error_can_t_leave_music_zone_because[60] = "ERROR : Can't leave music zone because I was not in one!";

void music_stop_channel(s32 channel_index) {
    u32 mask = 0;

    switch (channel_index) {
        case MUSIC_CHANNEL_BASE:
            mask = MUSIC_FLAG_BASE_ACTIVE;
            break;
        case MUSIC_CHANNEL_ZONE:
            mask = MUSIC_FLAG_ZONE_ACTIVE;
            break;
    }

    if (sndSeqGetValid(((MusicStopMgr *)&g_music_mgr)->slots[channel_index].seq_id) != 0) {
        sndSeqStop(((MusicStopMgr *)&g_music_mgr)->slots[channel_index].seq_id);
        ((MusicStopMgr *)&g_music_mgr)->slots[channel_index].seq_id = -1;
        ((MusicStopMgr *)&g_music_mgr)->slots[channel_index].cur_song_id = INVALID_IDX_U16;
    }

    ((MusicStopMgr *)&g_music_mgr)->flags &= ~mask;
    ((MusicStopMgr *)&g_music_mgr)->slots[channel_index].flags &= ~(MUSIC_FLAG_STATE_MASK | mask);

    if (channel_index == 0 && (((MusicStopMgr *)&g_music_mgr)->flags & MUSIC_FLAG_REQ_BASE_SONG)) {
        ((MusicStopMgr *)&g_music_mgr)->flags = (((MusicStopMgr *)&g_music_mgr)->flags & ~MUSIC_FLAG_REQ_BASE_SONG) | MUSIC_FLAG_REQ_ZONE_LEAVE;
    }
    if (channel_index == 1 && (((MusicStopMgr *)&g_music_mgr)->flags & MUSIC_FLAG_REQ_ZONE_CHANGE)) {
        ((MusicStopMgr *)&g_music_mgr)->flags = (((MusicStopMgr *)&g_music_mgr)->flags & ~MUSIC_FLAG_REQ_ZONE_CHANGE) | MUSIC_FLAG_REQ_ZONE_ENTER;
    }
}

void music_shutdown_noop(void) {
}

void music_enter_zone_apply(void) {
    MusicChannelState *ch = (MusicChannelState *)&g_music_mgr.slots[1];
    if (!(g_music_mgr.flags & (MUSIC_FLAG_TRANS_STINGER | MUSIC_FLAG_STINGER_ACTIVE))) {
        if (g_music_mgr.flags & MUSIC_FLAG_REQ_ZONE_ENTER) {
            music_transition_channel((MusicTransSlot *)(ch - 1), (MusicTransSlot *)ch, 1);
            g_music_mgr.flags = (g_music_mgr.flags & ~MUSIC_FLAG_REQ_ZONE_ENTER) | (MUSIC_FLAG_TRANS_ENTER_ZONE | MUSIC_FLAG_ZONE_ACTIVE);
        } else {
            music_transition_channel((MusicTransSlot *)ch, (MusicTransSlot *)ch, 0);
            g_music_mgr.flags &= ~MUSIC_FLAG_REQ_ZONE_CHANGE;
        }
    }
}

void music_base_song_apply(void) {
    MusicBaseCh *ch = (MusicBaseCh *)&g_music_mgr.slots[0];

    if (!(g_music_mgr.flags & (MUSIC_FLAG_TRANS_STINGER | MUSIC_FLAG_TRANS_ENTER_ZONE | MUSIC_FLAG_STINGER_ACTIVE | MUSIC_FLAG_ZONE_ACTIVE))) {
        g_music_mgr.flags &= ~MUSIC_FLAG_REQ_BASE_SONG;
        if (((g_music_mgr.flags ^ MUSIC_FLAG_BASE_ACTIVE) & MUSIC_FLAG_BASE_ACTIVE) || sndSeqGetValid(ch->seq_handle) == 0) {
            ch->cur_song_id = ch->next_song_id;
            ch->cur_vol = ch->next_vol;
            music_transition_channel(NULL, (MusicTransSlot *)ch, 0);
            g_music_mgr.flags |= MUSIC_FLAG_BASE_ACTIVE;
            ch->flags |= MUSIC_FLAG_SEQ_PLAYING;
        } else {
            music_transition_channel((MusicTransSlot *)ch, (MusicTransSlot *)ch, 0);
        }
    }
}

void music_stinger_apply(void) {
    MusicStingerCh *ch = (MusicStingerCh *)&g_music_mgr.slots[2];
    MusicStingerCh *src;
    s32 flags = g_music_mgr.flags;
    s32 pause_prev;

    g_music_mgr.flags = flags & ~MUSIC_FLAG_REQ_STINGER;
    if (!(flags & MUSIC_FLAG_STINGER_ACTIVE)) {
        if (flags & MUSIC_FLAG_ZONE_ACTIVE) {
            src = ch - 1;
        } else {
            src = ch - 2;
        }
    } else {
        src = ch;
    }

    if (g_music_mgr.flags & MUSIC_FLAG_STINGER_ACTIVE) {
        pause_prev = 0;
    } else if (g_music_mgr.flags & MUSIC_FLAG_STINGER_RESUME) {
        pause_prev = 1;
    } else {
        pause_prev = 0;
    }

    music_transition_channel((MusicTransSlot *)src, (MusicTransSlot *)ch, pause_prev);

    g_music_mgr.flags = (g_music_mgr.flags & MUSIC_FLAG_FADING) ? (g_music_mgr.flags | (MUSIC_FLAG_TRANS_STINGER | MUSIC_FLAG_STINGER_ACTIVE)) : (g_music_mgr.flags | MUSIC_FLAG_STINGER_ACTIVE);
}

void music_resume_channel(MusicResumeCh *channel) {

    MusicResumeParams play_params;

    if (sndSeqGetValid(channel->seq) != 0) {
        sndSeqContinue(channel->seq);
        sndSeqVolume(MUSIC_MAX_VOL, (u32)(channel->fade * 1000.0f), channel->seq, 0);
        return;
    }
    mem_zero_dcache(&play_params, 0x20);
    play_params.flags = 4;
    play_params.vol = MUSIC_MAX_VOL;
    play_params.fade_in_ms = (u32)(channel->fade * 1000.0f);
    channel->seq = sound_song_play(channel->cur_song_id, &play_params);
    channel->flags |= MUSIC_FLAG_SEQ_PLAYING;
}

void music_play_base_song(u16 song_id, u8 crossfade, f32 fade_time) {
    MusicChannelState *ch = (MusicChannelState *)&g_music_mgr.slots[0];
    f32 fade_out;

    if (ch->flags & MUSIC_FLAG_FADING) {
        music_log_error_noop(k_str_error_can_t_change_song_while_changi);
        return;
    }
    if (ch->cur_song_id != song_id) {
        if (crossfade != 0) {
            fade_out = fade_time * 0.25f;
            ch->fade_in = fade_time;
            ch->fade_out = fade_out;
        } else {
            fade_out = fade_time * 0.5f;
            ch->fade_in = fade_out;
            ch->fade_out = fade_out;
        }
        ch->next_song_id = song_id;
        ch->next_vol = MUSIC_MAX_VOL;
        ch->crossfade = crossfade;
        ch->priority = 10.0f;
        g_music_mgr.flags |= MUSIC_FLAG_REQ_BASE_SONG;
    }
}

void music_enter_zone(u16 song_id, f32 priority, u8 crossfade, f32 fade_time) {
    MusicChannelState *ch = (MusicChannelState *)&g_music_mgr.slots[1];
    f32 fade_out;

    if (ch->flags & MUSIC_FLAG_FADING) {
        music_log_error_noop(k_str_error_can_t_change_song_while_changi);
        return;
    }
    ch->crossfade = crossfade;
    if (crossfade != 0) {
        fade_out = fade_time * 0.25f;
        ch->fade_in = fade_time;
        ch->fade_out = fade_out;
    } else {
        fade_out = fade_time * 0.5f;
        ch->fade_in = fade_out;
        ch->fade_out = fade_out;
    }
    ch->next_vol = MUSIC_MAX_VOL;
    ch->next_song_id = song_id;
    ch->priority = priority;
    g_music_mgr.flags &= ~MUSIC_FLAG_REQ_ZONE_LEAVE;
    if (!(g_music_mgr.flags & MUSIC_FLAG_ZONE_ACTIVE)) {
        g_music_mgr.flags |= MUSIC_FLAG_REQ_ZONE_ENTER;
    } else if (ch->cur_song_id != song_id) {
        g_music_mgr.flags |= MUSIC_FLAG_REQ_ZONE_CHANGE;
    }
}

void music_leave_zone(u8 crossfade, f32 fade_time) {
    MusicChannelState *ch = (MusicChannelState *)&g_music_mgr.slots[0];
    f32 fade_out;

    if (!(g_music_mgr.flags & MUSIC_FLAG_ZONE_ACTIVE)) {
        music_log_error_noop(k_str_error_can_t_leave_music_zone_because);
        return;
    }
    if (!(ch->flags & MUSIC_FLAG_FADING)) {
        ch->crossfade = crossfade;
        if (crossfade != 0) {
            fade_out = fade_time * 0.25f;
            ch->fade_in = fade_time;
            ch->fade_out = fade_out;
        } else {
            fade_out = fade_time * 0.5f;
            ch->fade_in = fade_out;
            ch->fade_out = fade_out;
        }
        g_music_mgr.flags |= MUSIC_FLAG_REQ_ZONE_LEAVE;
    }
}

void music_play_stinger(s16 song_id, s32 immediate, s8 volume) {
    MusicChannelState *ch = (MusicChannelState *)&g_music_mgr.slots[2];
    s32 mgr_flags = g_music_mgr.flags;

    ch->crossfade = 1;
    ch->fade_out = 0.0f;
    ch->fade_in = 0.0f;
    ch->next_song_id = song_id;
    ch->next_vol = volume;
    g_music_mgr.flags = mgr_flags | MUSIC_FLAG_REQ_STINGER;
    if (immediate != 0) {
        g_music_mgr.flags = mgr_flags | (MUSIC_FLAG_REQ_STINGER | MUSIC_FLAG_STINGER_RESUME);
    }
}

void music_stop_stinger(void) {
    if (g_music_mgr.flags & MUSIC_FLAG_STINGER_ACTIVE) {
        g_music_mgr.flags |= MUSIC_FLAG_REQ_STINGER_STOP;
        return;
    }
    if (g_music_mgr.flags & MUSIC_FLAG_REQ_STINGER) {
        g_music_mgr.flags &= ~MUSIC_FLAG_REQ_STINGER;
    }
}

void music_log_error_noop(const char *fmt, ...) {
}
