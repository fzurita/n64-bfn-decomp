/* Merged Pure-C TU: overlay/audio/sound_bank (33 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "level_ids.h"
#include "bfn_vec3f.h"

#define SND_VOLGROUP_DEFAULT_MUSIC 0xFD
#define SND_VOLGROUP_DEFAULT_FX    0xFE
#define SND_VOL_MAX                0x7F
#define SND_PAN_CENTER             0x40
#define SND_PITCHBEND_LIMIT        0x4000
#define SND_PITCHBEND_MAX          MASK_14BIT
#define SND_SONG_SLOT_COUNT        16

typedef union PushedSoundGroups {
    u16 head;
    u16 ids[1];
} PushedSoundGroups;

extern PushedSoundGroups g_pushed_sound_groups;

typedef struct {
    s32 song_id;
    s32 max_dist;
} SongSlotInit;
typedef struct CamBasis {
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
} CamBasis;
typedef struct {
    u16 id;
    u16 group;
} SongGroupMap;
typedef struct {
    s32 id;
    F5_PTR_CELL(void) data;
} SongSlot;
typedef struct {
    u16 id;
    u16 group;
} SongGroupMapLoad;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SndVec3f;
typedef struct {
    SndVec3f pos;
    SndVec3f dir;
    SndVec3f up;
} SndCamBasis;
typedef struct {
    u8 pad_00[0x80];
    f32 doppler_speed;
} SndListenerObj;
typedef struct {
    u16 song_id;
    u8 vol;
    u8 pri;
    f32 max_dist;
    f32 min_dist;
    u8 pad_0c[0x16 - 0x0C];
    u16 fx_ex_id;
} ActorSfxEntry;
typedef struct 
{
    f32 x;
    f32 y;
    f32 z;
} EmitVec3f;
typedef struct 
{
    EmitVec3f origin;
    EmitVec3f pos;
    EmitVec3f vel;
} EmitObj;
typedef struct 
{
    u8 pad_00[2];
    u8 vol;
    u8 pad_03[9];
    f32 min_speed;
    f32 range;
    u8 pad_14[4];
} ActorSfxSpeedCfg;
typedef struct SongGroupPair {
    u16 id;
    u16 val;
} SongGroupPair;
typedef struct {
    u16 key;
    u16 val;
} SongGroupKey;
typedef struct {
    s32 id;
    s32 val;
} SongSlotPlay;
typedef struct SongSlotFree {
    s32 id;
    s32 ptr;
} SongSlotFree;
typedef struct SndEngineAudio {
    u8 pad_00[0x88];
    u8 emitter[0x88];
    u8 active;
} SndEngineAudio;
typedef struct SndPlayerCraft {
    u8 pad_00[0x6C];
    F5_PTR_CELL(SndEngineAudio) engine_audio;
} SndPlayerCraft;
typedef struct SndPlayerCraftMgr {
    u8 pad_0[0x1B0];
    F5_PTR_CELL(SndPlayerCraft) ships[2];
} SndPlayerCraftMgr;
typedef struct Sfx3dDesc {
    u16 sfx_id;
    u8 vol;
    u8 pri;
    f32 max_dist;
    f32 min_dist;
} Sfx3dDesc;
typedef struct ActorSfxVolEntry {
    u8 pad_0[2];
    u8 vol;
    u8 pad_3[0x15];
} ActorSfxVolEntry;
typedef struct {
    u8 pad_00[0x18];
    f32 vx;
    f32 vy;
    f32 vz;
} EmitVelObj;
typedef struct {
    u8 pad_00[0x0C];
    f32 min_speed;
    f32 speed_range;
    u16 max_pitch;
    u16 fx_ex_id;
} ActorSfxPitchCfg;

extern s32 g_data_drive;
extern s32 k_str_sound_proj;
extern s32 k_str_sound_pool;
extern s32 k_str_sound_sdir;
extern s32 k_str_sound_samp;
extern s32 g_sound_samp_handle;
extern u32 g_sound_proj_data;
extern u32 g_sound_pool_data;
extern u32 g_sound_sdir_data;
extern u8 g_sound_reverb_u8;
extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern u8 g_is_cutscene_active;
extern const char k_str_sound_s_d3[];
extern u8 g_current_level_id;
extern f32 g_sound_reverb_level;
extern SndPlayerCraftMgr g_player_craft_mgr;
extern s32 k_sound_zero_vel;
extern s32 g_loop_sfx_active;
extern s32 g_loop_sfx_id;

extern void sndVolume(s32, s32, s32);
extern u32 asset_load_file(void *, s32);
extern void audio_options_apply(void);
extern void sndAddListener(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32, f32, f32, s32, s32);
extern void *heap_alloc(s32, s32);
extern void drive_ring_post_close(s32);
extern void drive_ring_post_read(s32, s32, s32, s32, void *);
extern s32 drive_entry_stored_size(s32, char *);
extern void sprintf(char *, const char *, ...);
extern f32 vec3_length(SndVec3f *);
extern void sndUpdateListener(SndListenerObj *, SndVec3f *, SndVec3f *, SndVec3f *, SndVec3f *, s32);
extern f32 player_craft_get_ambient_brightness(s32);
extern void sndAddEmitterEx(s32, s32, s32, f32, f32, s32, u16, u16, u8, u8);
extern void pc_hle_idle_forever(void);
extern unsigned int pc_hle_running_thread(void);
extern s32 sndRemoveListener();
extern void heap_free(s32);
extern void sndSilence(void);
extern s32 sndIsIdle(void);
extern s32 sndSeqPlayEx(u16, u16, s32, s32, s32);
extern void sndFXReverb(s32, u8);
extern s32 sndFXStartEx();
extern s32 sndFXPitchbend(s32, u16);
extern s32 sndFXCheck();
extern void sndFXKeyOff(s32);
f32 sound_level_dist_scale_get(void);

typedef union LoadedSongTable {
    SongSlotInit init[16];
    SongSlot load[16];
    SongSlotPlay play[1];
    SongSlotFree free[16];
    s32 raw;
} LoadedSongTable;

typedef union ActorSfxTable {
    ActorSfxEntry entries[1];
    ActorSfxSpeedCfg speed_cfg[1];
    s32 raw;
    ActorSfxVolEntry vol_cfg[1];
    ActorSfxPitchCfg pitch_cfg[1];
} ActorSfxTable;

typedef union SongGroupMapTable {
    SongGroupMap push_map[1];
    SongGroupMapLoad load_map[1];
    SongGroupPair lookup_map[1];
    SongGroupKey play_map[1];
} SongGroupMapTable;

extern LoadedSongTable g_loaded_songs;
extern ActorSfxTable k_actor_sfx_table;
extern SongGroupMapTable k_song_group_map;

extern s32 drive_ring_post_open(void *, s32, void *, u16);
extern s32 sndPushGroup(void *, u16, void *, void *, void *);
extern void *camera_get_active(s32);
extern u8 g_listener_pos[];
extern u8 g_listener_up[];
extern u8 g_listener_dir[];
extern u8 g_listener_vel[];
extern u8 g_sound_listener[];
extern u8 g_listener_prev_pos[];
extern s32 sndAddEmitter(void *, void *, void *, f32, f32, u32, s32, u8, u8);
extern s32 sndEmitterVoiceID();
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern u8 k_weapon_sfx_table[];
extern s32 g_loop_sfx_voice;

void sound_bank_init(void) {

    s32 i;

    for (i = 0; i < 16; i++) {
        g_loaded_songs.init[i].song_id = -1;
    }
    g_pushed_sound_groups.head = INVALID_IDX_U16;
    g_sound_proj_data = asset_load_file(&k_str_sound_proj, 0);
    g_sound_pool_data = asset_load_file(&k_str_sound_pool, 0);
    g_sound_sdir_data = asset_load_file(&k_str_sound_sdir, 0);
    g_sound_samp_handle = drive_ring_post_open(0, g_data_drive, &k_str_sound_samp, 0);
    sndPushGroup(g_sound_proj_data, 0, g_sound_samp_handle, g_sound_sdir_data, g_sound_pool_data);
    sndVolume(0, 0, SND_VOLGROUP_DEFAULT_FX);
    sndVolume(0, 0, SND_VOLGROUP_DEFAULT_MUSIC);
    audio_options_apply();
    g_sound_reverb_u8 = 0;
}

void sound_listener_init(void) {

    f32 dist_scale = sound_level_dist_scale_get();
    f32 max_dist;
    CamBasis *cam;
    f32 doppler_vel;

    if (g_is_cutscene_active == 0) {
        if (g_has_heightmap_terrain != 0) {
            max_dist = 420.0f;
        } else if (g_is_indoor_sector_level != 0) {
            max_dist = 500.0f;
        } else {
            max_dist = 1000.0f;
        }
    } else {
        max_dist = 1650.0f;
    }

    cam = camera_get_active(0);
    ((Vec3f *)g_listener_pos)->x = cam->pos.x;
    ((Vec3f *)g_listener_pos)->y = cam->pos.y;
    ((Vec3f *)g_listener_pos)->z = cam->pos.z;
    ((Vec3f *)g_listener_dir)->x = cam->dir.x;
    ((Vec3f *)g_listener_dir)->y = cam->dir.y;
    ((Vec3f *)g_listener_dir)->z = cam->dir.z;
    ((Vec3f *)g_listener_up)->x = -cam->up.x;
    ((Vec3f *)g_listener_up)->y = -cam->up.y;
    ((Vec3f *)g_listener_up)->z = -cam->up.z;
    ((Vec3f *)g_listener_vel)->x = 0.0f;
    ((Vec3f *)g_listener_vel)->y = 0.0f;
    ((Vec3f *)g_listener_vel)->z = 0.0f;
    doppler_vel = dist_scale * 50.0f;
    sndAddListener(((s32 *)g_sound_listener), ((Vec3f *)g_listener_pos), ((Vec3f *)g_listener_dir), ((Vec3f *)g_listener_dir), ((Vec3f *)g_listener_up), doppler_vel, doppler_vel, max_dist, 0, SND_VOL_MAX);
}

const char k_str_sound_s_d3[16] = "sound/s_%03d";

void sound_push_song_group(u16 song_id) {

    s32 i;
    u16 group;

    for (i = 0; k_song_group_map.push_map[i].id != INVALID_IDX_U16; i++) {
        if (k_song_group_map.push_map[i].id == song_id) {
            break;
        }
    }
    group = k_song_group_map.push_map[i].group;
    for (i = 0; g_pushed_sound_groups.ids[i] != INVALID_IDX_U16; i++) {
        if (g_pushed_sound_groups.ids[i] == group) {
            return;
        }
    }
    g_pushed_sound_groups.ids[i] = group;
    g_pushed_sound_groups.ids[i + 1] = INVALID_IDX_U16;
    sndPushGroup(g_sound_proj_data, group, g_sound_samp_handle, g_sound_sdir_data, g_sound_pool_data);
}

s32 sound_load_song_data(s32 song_id) {

    char entryNamePtr[0x40];
    s32 i;
    s32 j;

    for (i = 0; i < 16; i++) {
        if (g_loaded_songs.load[i].id == song_id) {
            return 1;
        }
    }
    for (i = 0; i < 16; i++) {
        if (g_loaded_songs.load[i].id == -1) {
            for (j = 0; k_song_group_map.load_map[j].id != INVALID_IDX_U16; j++) {
                if (k_song_group_map.load_map[j].id == song_id) {
                    s32 sz;
                    s32 fd;

                    sprintf(entryNamePtr, k_str_sound_s_d3, j);
                    sz = drive_entry_stored_size(g_data_drive, entryNamePtr);
                    F5_PTR_SET(g_loaded_songs.load[i].data, void, heap_alloc(sz, 0));
                    fd = drive_ring_post_open(0, g_data_drive, entryNamePtr, 0);
                    drive_ring_post_read(0, fd, 0, sz, F5_PTR_GET(g_loaded_songs.load[i].data, void));
                    drive_ring_post_close(fd);
                    g_loaded_songs.load[i].id = song_id;
                    return 1;
                }
            }
        }
    }
    return 0;
}

void sound_listener_update(f32 delta_time) {

    SndCamBasis *cam = camera_get_active(0);
    f32 px;
    f32 py;
    f32 pz;

    (*(SndVec3f *)g_listener_prev_pos) = (*(SndVec3f *)g_listener_pos);

    px = cam->pos.x;
    ((SndVec3f *)g_listener_pos)->x = px;
    py = cam->pos.y;
    ((SndVec3f *)g_listener_pos)->y = py;
    pz = cam->pos.z;
    ((SndVec3f *)g_listener_pos)->z = pz;

    ((SndVec3f *)g_listener_dir)->x = cam->dir.x;
    ((SndVec3f *)g_listener_dir)->y = cam->dir.y;
    ((SndVec3f *)g_listener_dir)->z = cam->dir.z;

    ((SndVec3f *)g_listener_up)->x = -cam->up.x;
    ((SndVec3f *)g_listener_up)->y = -cam->up.y;
    ((SndVec3f *)g_listener_up)->z = -cam->up.z;

    if (delta_time > 0.0f) {
        ((SndVec3f *)g_listener_vel)->x = (px - ((SndVec3f *)g_listener_prev_pos)->x) / delta_time;
        ((SndVec3f *)g_listener_vel)->y = (py - ((SndVec3f *)g_listener_prev_pos)->y) / delta_time;
        ((SndVec3f *)g_listener_vel)->z = (pz - ((SndVec3f *)g_listener_prev_pos)->z) / delta_time;
    } else {
        ((SndVec3f *)g_listener_vel)->z = 0.0f;
        ((SndVec3f *)g_listener_vel)->y = 0.0f;
        ((SndVec3f *)g_listener_vel)->x = 0.0f;
    }

    if (vec3_length(((SndVec3f *)g_listener_vel)) > (((SndListenerObj *)g_sound_listener)->doppler_speed * 0.98f)) {
        ((SndVec3f *)g_listener_vel)->x = ((SndVec3f *)g_listener_vel)->y = ((SndVec3f *)g_listener_vel)->z = 0.0f;
    }

    sndUpdateListener(((SndListenerObj *)g_sound_listener), ((SndVec3f *)g_listener_pos), ((SndVec3f *)g_listener_vel), ((SndVec3f *)g_listener_dir), ((SndVec3f *)g_listener_up), SND_VOL_MAX);
}

void sound_reverb_update(f32 delta_time) {
    f32 target;
    u8 reverb_u8;

    switch (g_current_level_id) {
        case LEVEL_ESCAPE_FROM_THEED:
        case LEVEL_BATTLE_FOR_NABOO_THEED: {
            f32 brightness = player_craft_get_ambient_brightness(0);
            if (brightness < 0.34f) {
                target = 1.0f;
            } else if (brightness < 0.58f) {
                target = 0.8f;
            } else {
                target = 0.0f;
            }
            if (g_current_level_id == LEVEL_BATTLE_FOR_NABOO_THEED) {
                target *= 0.7f;
            }
            break;
        }
        case LEVEL_ANDREVEA_RIVER:
            target = 0.8f;
            break;
        default:
            target = 0.0f;
            break;
    }

    if (g_sound_reverb_level != target) {
        if (g_sound_reverb_level < target) {
            g_sound_reverb_level += delta_time * 3.0f;
            if (g_sound_reverb_level > target) {
                g_sound_reverb_level = target;
            }
        } else {
            g_sound_reverb_level -= delta_time * 3.0f;
            if (g_sound_reverb_level < target) {
                g_sound_reverb_level = target;
            }
        }
    }
    reverb_u8 = (u8)(g_sound_reverb_level * 127.0f);
    g_sound_reverb_u8 = reverb_u8;
}

static inline f32 sound_level_sfx_scale(void) {
    switch (g_current_level_id) {
        case LEVEL_ESCAPE_FROM_THEED: case LEVEL_BATTLE_FOR_NABOO_THEED: case LEVEL_BONUS_2: case LEVEL_ATTRACT_THEED: return 0.4f;
        case LEVEL_SPECIAL_DARK: return 5.0f;
        default: return 1.0f;
    }
}

void sound_emitter_start_actor(u32 emitter, u32 position, u32 direction, s32 sfx_id) {

    ActorSfxEntry *entry = &k_actor_sfx_table.entries[sfx_id];
    u16 fx_ex_id = (&k_actor_sfx_table.entries[0].fx_ex_id)[sfx_id * (sizeof(ActorSfxEntry) / sizeof(u16))];

    if (fx_ex_id != 0) {
        sndAddEmitterEx(
            emitter, position, direction,
            entry->max_dist * sound_level_sfx_scale(),
            entry->min_dist,
            15,
            entry->song_id,
            fx_ex_id,
            entry->vol,
            entry->pri
        );
    } else {
        sndAddEmitter(
            emitter, position, direction,
            entry->max_dist * sound_level_sfx_scale(),
            entry->min_dist,
            15,
            entry->song_id,
            entry->vol,
            entry->pri
        );
    }
}


inline static f32 sound_vec3_length(EmitVec3f *v)
{
  return sqrtf(((v->x * v->x) + (v->y * v->y)) + (v->z * v->z));
}

s32 sound_emitter_update_speed_vol(EmitObj *emitter, s32 sfx_id, u8 min_volume, u8 max_volume, f32 *volume, f32 volume_step)
{

    ActorSfxSpeedCfg *cfg = &k_actor_sfx_table.speed_cfg[sfx_id];
    f32 speed;
    f32 speed_norm;
    s32 vol_scaled;
    if (sndEmitterVoiceID(emitter) == (-1))
    {
        return 0;
    }
    speed = sqrtf(((emitter->vel.x * emitter->vel.x) + (emitter->vel.y * emitter->vel.y)) + (emitter->vel.z * emitter->vel.z));
    speed_norm = speed;
    speed_norm = (speed_norm - k_actor_sfx_table.speed_cfg[sfx_id].min_speed) / k_actor_sfx_table.speed_cfg[sfx_id].range;
    if (volume != ((void *) 0))
    {
        if ((*volume) < speed_norm)
        {
            *volume += volume_step * 0.6f;
            if ((*volume) > speed_norm)
            {
                *volume = speed_norm;
            }
        }
        else
        {
            *volume -= volume_step * 0.6f;
            if ((*volume) < speed_norm)
            {
                *volume = speed_norm;
            }
        }
        speed_norm = *volume;
    }
    vol_scaled = min_volume + ((s32) (((f32) (max_volume - min_volume)) * speed_norm));
    vol_scaled = (vol_scaled > SND_VOL_MAX) ? (SND_VOL_MAX) : ((vol_scaled < 0) ? (0) : (vol_scaled));
    return sndUpdateEmitter(emitter, &emitter->pos, &emitter->vel, (u8) ((u32) (((f32) (cfg->vol * vol_scaled)) * (1.0f / 127.0f))));
}

void sound_listener_remove(void) {

    sndRemoveListener(((s32 *)g_sound_listener));
}

void sound_bank_shutdown(void) {
    sndSilence();
    do {
    } while (sndIsIdle() == 0);
    heap_free(g_sound_proj_data);
    heap_free(g_sound_pool_data);
    heap_free(g_sound_sdir_data);
}

u16 sound_get_song_group_id(u16 song_id) {

    s32 i = 0;

    while (k_song_group_map.lookup_map[i].id != INVALID_IDX_U16 && k_song_group_map.lookup_map[i].id != song_id) {
        i++;
    }
    return k_song_group_map.lookup_map[i].val;
}

s32 sound_song_play(u16 song_id, s32 play_params) {

    s32 i;

    for (i = 0; i < 16; i++) {
        if (g_loaded_songs.play[i].id == song_id) {
            s32 j;
            for (j = 0; k_song_group_map.play_map[j].key != INVALID_IDX_U16 && k_song_group_map.play_map[j].key != song_id; j++) {
            }
            return sndSeqPlayEx(k_song_group_map.play_map[j].val, song_id, g_loaded_songs.play[i].val, play_params, 0);
        }
    }
    return -1;
}

void sound_free_song_data(s32 song_id) {

    s32 i;

    if (song_id == -1) {
        for (i = 0; i < 16; i++) {
            if (g_loaded_songs.free[i].id != -1) {
                heap_free(g_loaded_songs.free[i].ptr);
                g_loaded_songs.free[i].id = -1;
            }
        }
    } else {
        for (i = 0; i < 16; i++) {
            if (g_loaded_songs.free[i].id == song_id) {
                heap_free(g_loaded_songs.free[i].ptr);
                g_loaded_songs.free[i].id = -1;
            }
        }
    }
}

s32 sound_get_song_data(s32 song_id) {
    SongSlotPlay *slot;
    s32 idx;

    idx = 0;
    slot = g_loaded_songs.play;
    do {
        idx += 1;
        if (slot->id == song_id) {
            if (slot) {
                return slot->val;
            } else {
                return slot->val;
            }
        }
        slot += 1;
    } while ((idx < SND_SONG_SLOT_COUNT) & INVALID_IDX_U8);
    return 0;
}

void sound_listener_snap_to_camera(void) {

    f32 pos_x;
    f32 pos_z;
    f32 pos_y;
    CamBasis *cam;

    cam = camera_get_active(0);
    if (cam != NULL) {
        pos_x = cam->pos.x;
        ((Vec3f *)g_listener_prev_pos)->x = pos_x;
        ((Vec3f *)g_listener_pos)->x = pos_x;
        pos_y = cam->pos.y;
        ((Vec3f *)g_listener_prev_pos)->y = pos_y;
        ((Vec3f *)g_listener_pos)->y = pos_y;
        pos_z = cam->pos.z;
        ((Vec3f *)g_listener_prev_pos)->z = pos_z;
        ((Vec3f *)g_listener_pos)->z = pos_z;
    }
}

void sound_reverb_set(u8 reverb_level) {
    g_sound_reverb_u8 = reverb_level;
}

u8 sound_reverb_get(void) {
    return g_sound_reverb_u8;
}

f32 sound_level_dist_scale_get(void) {
    switch (g_current_level_id) {
        case LEVEL_ESCAPE_FROM_THEED:
        case LEVEL_BATTLE_FOR_NABOO_THEED:
        case LEVEL_BONUS_2:
        case LEVEL_ATTRACT_THEED:
            return 0.4f;
        case LEVEL_SPECIAL_DARK:
            return 5.0f;
        default:
            return 1.0f;
    }
}

void sound_player_engine_apply_reverb(u32 craft_index) {

    SndPlayerCraftMgr *mgr = &g_player_craft_mgr;
    SndPlayerCraft *craft;
    SndEngineAudio *audio;
    if (craft_index >= 2U) {
        craft = NULL;
    } else {
        craft = F5_PTR_GET(mgr->ships[craft_index], SndPlayerCraft);
    }
    audio = F5_PTR_GET(craft->engine_audio, SndEngineAudio);
    if (audio->active != 0) {
        if (g_current_level_id == LEVEL_ESCAPE_FROM_THEED) {
            sndFXReverb(sndEmitterVoiceID(audio->emitter, audio), g_sound_reverb_u8);
        }
    }
}

void sound_play_3d_oneshot(u32 position, Sfx3dDesc *sfx_desc) {

    f32 dist_scale;

    switch (g_current_level_id) {
    case LEVEL_ESCAPE_FROM_THEED:
    case LEVEL_BATTLE_FOR_NABOO_THEED:
    case LEVEL_BONUS_2:
    case LEVEL_ATTRACT_THEED:
        dist_scale = 0.4f;
        break;
    case LEVEL_SPECIAL_DARK:
        dist_scale = 5.0f;
        break;
    default:
        dist_scale = 1.0f;
        break;
    }
    sndAddEmitter(0, position, &k_sound_zero_vel, sfx_desc->max_dist * dist_scale, sfx_desc->min_dist, 0, sfx_desc->sfx_id, sfx_desc->vol, sfx_desc->pri);
}

s32 sound_play_3d_reverb(u32 position, Sfx3dDesc *sfx_desc) {

    f32 dist_scale;
    s32 voice_id;

    switch (g_current_level_id) {
    case LEVEL_ESCAPE_FROM_THEED:
    case LEVEL_BATTLE_FOR_NABOO_THEED:
    case LEVEL_BONUS_2:
    case LEVEL_ATTRACT_THEED:
        dist_scale = 0.4f;
        break;
    case LEVEL_SPECIAL_DARK:
        dist_scale = 5.0f;
        break;
    default:
        dist_scale = 1.0f;
        break;
    }
    voice_id = sndAddEmitter(0, position, &k_sound_zero_vel, sfx_desc->max_dist * dist_scale, sfx_desc->min_dist, 0, sfx_desc->sfx_id, sfx_desc->vol, sfx_desc->pri);
    if ((voice_id != -1) && (g_sound_reverb_u8 != 0)) {
        sndFXReverb(voice_id, g_sound_reverb_u8);
    }
    return voice_id;
}

s32 sound_play_3d_weapon_sfx(u32 position, s32 sfx_id) {

    f32 dist_scale;
    s32 voice_id;
    Sfx3dDesc *sfx_entry = &((Sfx3dDesc *)k_weapon_sfx_table)[sfx_id];

    switch (g_current_level_id) {
    case LEVEL_ESCAPE_FROM_THEED:
    case LEVEL_BATTLE_FOR_NABOO_THEED:
    case LEVEL_BONUS_2:
    case LEVEL_ATTRACT_THEED:
        dist_scale = 0.4f;
        break;
    case LEVEL_SPECIAL_DARK:
        dist_scale = 5.0f;
        break;
    default:
        dist_scale = 1.0f;
        break;
    }
    voice_id = sndAddEmitter(0, position, &k_sound_zero_vel, sfx_entry->max_dist * dist_scale, sfx_entry->min_dist, 0, sfx_entry->sfx_id, sfx_entry->vol, sfx_entry->pri);
    if ((voice_id != -1) && (g_sound_reverb_u8 != 0)) {
        sndFXReverb(voice_id, g_sound_reverb_u8);
    }
    return voice_id;
}

void sound_play_2d_weapon_sfx(u8 pan, s32 sfx_id) {

    Sfx3dDesc *entry = &((Sfx3dDesc *)k_weapon_sfx_table)[sfx_id];
    sndFXStartEx(entry->sfx_id, entry->vol, pan, 0);
}

void sound_play_2d_sfx_entry(u8 pan, Sfx3dDesc *sfx_entry) {
    sndFXStartEx(sfx_entry->sfx_id, sfx_entry->vol, pan, 0);
}

void sound_play_2d_actor_sfx(u8 pan, s32 sfx_id) {
    ActorSfxEntry *entry = &k_actor_sfx_table.entries[sfx_id];
    sndFXStartEx(entry->song_id, entry->vol, pan, 0);
}

void sound_emitter_update_actor(u32 emitter, u32 position, u32 direction, s32 sfx_id) {

    ActorSfxVolEntry *entry = &k_actor_sfx_table.vol_cfg[sfx_id];
    sndUpdateEmitter(emitter, position, direction, entry->vol);
}

s32 sound_emitter_update_speed_pitch(EmitVelObj *emitter, s32 sfx_id) {

    ActorSfxPitchCfg *cfg = &k_actor_sfx_table.pitch_cfg[sfx_id];
    s32 voice;
    f32 speed;
    f32 speed_norm;
    s32 pitch;
    s32 clamped_pitch;

    voice = sndEmitterVoiceID(emitter);
    if (voice == -1) {
        return 0;
    }
    speed = sqrtf(((emitter->vx * emitter->vx) + (emitter->vy * emitter->vy)) + (emitter->vz * emitter->vz));
    speed_norm = (speed - k_actor_sfx_table.pitch_cfg[sfx_id].min_speed) / k_actor_sfx_table.pitch_cfg[sfx_id].speed_range;
    pitch = (s32)((f32)(&k_actor_sfx_table.pitch_cfg[0].max_pitch)[sfx_id * (sizeof(ActorSfxPitchCfg) / sizeof(u16))] * speed_norm);
    if (pitch >= 0) {
        clamped_pitch = pitch;
        if (clamped_pitch >= SND_PITCHBEND_LIMIT) {
            clamped_pitch = SND_PITCHBEND_MAX;
        }
    } else {
        clamped_pitch = 0;
    }
    return sndFXPitchbend(voice, (u16)clamped_pitch);
}

s32 sound_emitter_set_pitch(s32 emitter, u16 pitch) {

    s32 voice_id = sndEmitterVoiceID(emitter);

    if (voice_id == -1) {
        return 0;
    }
    return sndFXPitchbend(voice_id, pitch);
}

void sound_loop_sfx_reset(void) {
    g_loop_sfx_active = 0;
}

void sound_loop_sfx_start(s32 sfx_id) {

    ActorSfxEntry *entry;

    if (g_loop_sfx_active == 0) {
        g_loop_sfx_id = sfx_id;
        entry = &k_actor_sfx_table.entries[sfx_id];
        g_loop_sfx_voice = sndFXStartEx(entry->song_id, entry->vol, SND_PAN_CENTER, 0);
        g_loop_sfx_active = 1;
    }
}

void sound_loop_sfx_update(void) {

    ActorSfxEntry *entry;

    if (g_loop_sfx_active != 0) {
        if (sndFXCheck(g_loop_sfx_voice) == -1) {
            entry = &k_actor_sfx_table.entries[g_loop_sfx_id];
            g_loop_sfx_voice = sndFXStartEx(entry->song_id, entry->vol, SND_PAN_CENTER, 0);
            g_loop_sfx_active = 1;
        }
    }
}

void sound_loop_sfx_stop(void) {

    if (g_loop_sfx_active != 0) {
        sndFXKeyOff(g_loop_sfx_voice);
        g_loop_sfx_active = 0;
    }
}

void sound_loop_sfx_shutdown(void) {

    if (g_loop_sfx_active != 0) {
        sndFXKeyOff(g_loop_sfx_voice);
        g_loop_sfx_active = 0;
    }
}
