/* Merged Pure-C TU: overlay/world/level_script (42 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_shared_types.h"

/* Save EEPROM / game-context bitmasks & packing constants */
#define SAVE_CTL_MAGIC              0x7B
#define SAVE_SLOT_ACTIVE_MASK       0x03
#define SAVE_SLOT_ACTIVE_CLEAR_MASK 0xFC
#define SAVE_SLOT_VALID_MASK        0x1C
#define SAVE_NAME_CHAR_MASK         0x1F
#define SAVE_NAME_SYM_BANG          0x1A
#define SAVE_NAME_SYM_QMARK         0x1B
#define SAVE_NAME_SYM_AMP           0x1C
#define SAVE_MEDAL_BITS_MASK        0x07
#define SAVE_MEDAL_COUNT_MASK       0x1F
#define SAVE_MEDAL_WEIGHT_1_MASK    0x3E
#define SAVE_MEDAL_WEIGHT_2_MASK    0x7C
#define SAVE_MEDAL_WEIGHT_3_MASK    0xF8
#define SAVE_GAIN_5BIT_MASK         0x1F
#define SAVE_GAIN_CHAN1_MASK        0x3E0
#define SAVE_GAIN_CHAN2_MASK        0x7C00
#define SAVE_GAIN_UNPACK_MASK       0x7C
#define SAVE_GAIN_HIGH_HALF         0x40
#define SAVE_GAIN_LO_FILL           0x03
#define SAVE_GAIN_MAX               0x7F
#define SAVE_EXPANSION_PAK_BASE     0x400000U
#define GAME_OPT2_SEASICK_MODE      1U
#define SAVE_BYTE_MASK              0xFF
#define CHEAT_CODE_COUNT            0x1B
#define CRC32_INIT_SEED             0xFAC5FAC5U
#define CRC32_POLY_REVERSED         0xEDB88320U
#define CRC32_TABLE_SIZE            0x100

typedef enum SavePackedSymCode {
    SAVE_SYM_BANG = 0x5B,
    SAVE_SYM_QMARK = 0x5C,
    SAVE_SYM_AMP  = 0x5D
} SavePackedSymCode;

typedef enum CheatCodeSlot {
    CHEAT_UNLOCK_ALL_LEVELS       = 0,  /* Unlock all main missions */
    CHEAT_UNLOCK_BONUS_1          = 1,  /* "LEC&FIVE" - Bonus level 1 */
    CHEAT_UNLOCK_BONUS_2          = 2,  /* "BYENABOO" - Bonus level 2 */
    CHEAT_UNLOCK_BONUS_3          = 3,  /* "BADTEMPR" - Bonus level 3 */
    CHEAT_PINK_SHIPS              = 4,  /* "RUAGIRL?" - Pink craft tint */
    CHEAT_UNLOCK_ALL_CRAFT        = 5,  /* Unlock all standard craft */
    CHEAT_INFINITE_LIVES          = 6,  /* Infinite lives */
    CHEAT_DOUBLE_WEAPONS          = 7,  /* "LCK&LOAD" - Double secondary weapons */
    CHEAT_EXPERT_MODE             = 8,  /* "NASTYMDE" - Expert mode */
    CHEAT_TEAM_PHOTO              = 9,  /* "LOVEHUTT" - Developer team photo */
    CHEAT_DEV_COMMENTARY          = 10, /* "TALKTOME" - Developer commentary */
    CHEAT_SECRET_CAR              = 11, /* Secret Buick / racing car (rcar) */
    CHEAT_ART_GALLERY             = 12, /* "KOOLSTUF" - Art gallery (persisted) */
    CHEAT_CONCERT_HALL            = 13, /* "WAKEUP"   - Concert hall (persisted) */
    CHEAT_RAPID_FIRE              = 14, /* "OVERLOAD" - Rapid-fire lasers */
    CHEAT_ADV_BOMBS               = 15, /* "BOOM!?"   - Advanced bombs */
    CHEAT_ADV_BLASTERS            = 16, /* "ADEGAN"   - Advanced blasters */
    CHEAT_HOMING_MISSILES         = 17, /* "CANTMISS" - Homing missiles/torpedoes */
    CHEAT_CLUSTER_MISSILES        = 18, /* "&OVRKILL" - Homing cluster missiles */
    CHEAT_ADV_MISSILES            = 19, /* "?NUNAPWR" - Advanced missiles */
    CHEAT_CREDITS                 = 20, /* "MEMEME!"  - View credits */
    CHEAT_UNLOCK_AAT_TANK         = 21, /* Unlock AAT Tank */
    CHEAT_UNLOCK_SITH_INFILTRATOR = 22, /* Unlock Sith Infiltrator */
    CHEAT_UNLOCK_SWAMP_SPEEDER    = 23, /* "RHUBARB!" - Unlock Swamp Speeder */
    CHEAT_ONE_HIT_KILLS           = 24, /* "EWERDEAD" - One-hit kills */
    CHEAT_ADV_SHIELDS             = 25, /* "DROIDEKA" - Advanced shields */
    CHEAT_SEASICK_MODE            = 26  /* "DRJEKYLL" - Rough water / crazy camera */
} CheatCodeSlot;

typedef struct BfnGameState {
    u8 pad_00;
    u8 seg_idx;
    u8 pad_02[2];
    union {
        u32 w;
        u32 flags[1];
    } opt_flags;
    u32 opt_flags2;
    u8 gain_b[3];
    u8 alt_mode_flag;
    u8 pad_ready_flag;
    s8 pak_write_latch;
    u16 score_u16;
    u8 name_code[4];
    u8 level_medals[0x14];
    u8 max_level;
    u8 pad_2d[9];
    u8 cur_pad;
    u8 slot_uid;
} BfnGameState;
typedef struct BfnSaveSlot {
    u16 score_u16;
    u8 pad_02[2];
    u8 packed_medals[8];
    u16 level_flags;
    u16 packed_name;
    u8 max_level;
    u8 slot_uid;
    u8 pad_12[2];
} BfnSaveSlot;
typedef struct BfnScoreEntry {
    u16 packed_name;
    u8 rank;
    u8 pad_03;
    s32 packed_medals;
    u8 slot_uid;
    u8 pad_09[3];
} BfnScoreEntry;
typedef struct BfnSaveCtl {
    BfnSaveSlot slots[3];
    BfnScoreEntry scores[10];
    u8 slot_flags;
    u8 magic;
    u16 packed_gain;
    u8 opt_flags_lo;
    u8 seg_idx;
    u8 unlock_bitmap[0xA];
} BfnSaveCtl;
typedef struct {
    u16 packed_name;
    u8 rank;
    u8 pad_03;
    s32 packed_medals;
    u8 slot_uid;
    u8 pad_09[3];
} SaveScoreEntry;
typedef struct {
    u8 pad_00[0x3C];
    SaveScoreEntry entries[10];
} SaveScoreTable;
typedef struct {
    u8 pad_00[0x18];
    u8 level_medals[20];
    u8 pad_2C[0xB];
    u8 slot_uid;
} SaveGameMedalsView;
typedef struct {
    u16 packed_name;
    u8 rank;
    u8 pad_03;
    s32 packed_medals;
    u8 slot_uid;
    u8 pad_09[3];
} SaveScoreWriteEntry;
typedef struct {
    u8 pad_00[0x3C];
    SaveScoreWriteEntry entries[1];
} SaveScoreWriteTable;
typedef struct {
    /* 0x00 */ u16 packed_name;
    /* 0x02 */ u8 rank;
    /* 0x03 */ u8 pad_03;
    /* 0x04 */ s32 score;
    /* 0x08 */ u32 pad_08;
} SaveDefaultScore;
typedef struct {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ SaveDefaultScore scores[10];
} SaveDefaultTable;
typedef struct BfnGameStateLoadView {
    u8 pad_00;
    u8 seg_idx;
    u8 pad_02[2];
    union {
        u32 w;
        struct {
#if defined(__mips__) || defined(_MIPS_SZPTR)
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
#else
            u8 b3;
            u8 b2;
            u8 b1;
            u8 b0;
#endif
        } bytes;
    } opt_flags;
    u32 opt_flags2;
    u8 gain_b[3];
    u8 alt_mode_flag;
    u8 pad_ready_flag;
    s8 pak_write_latch;
    u16 score_u16;
    u8 name_code[4];
    u8 level_medals[0x14];
    u8 max_level;
    u8 pad_2d[9];
    u8 cur_pad;
    u8 slot_uid;
} BfnGameStateLoadView;
typedef struct BfnGameStateCommitView {
    u8 pad_00;
    u8 seg_idx;
    u8 pad_02[2];
    union {
        u32 w;
        struct {
#if defined(__mips__) || defined(_MIPS_SZPTR)
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
#else
            u8 b3;
            u8 b2;
            u8 b1;
            u8 b0;
#endif
        } bytes;
    } opt_flags;
    u32 opt_flags2;
    u8 gain_b[3];
    u8 alt_mode_flag;
    u8 pad_ready_flag;
    s8 pak_write_latch;
    u16 score_u16;
    u8 name_code[4];
    u8 level_medals[0x14];
    u8 max_level;
    u8 pad_2d[9];
    u8 cur_pad;
    u8 slot_uid;
} BfnGameStateCommitView;
typedef struct {
    s32 packed_medals;
    u8 slot_uid;
    u8 pad_05[7];
} SaveWeightedEntry;
typedef struct {
    u8 pad_00[0x40];
    SaveWeightedEntry entries[1];
} SaveWeightedTable;
typedef struct BfnCanvasCtx {
    u8 pad_00[0x10];
    u16 width;
    u16 height;
    s16 half_width;
    s16 half_height;
    f32 fov;
    f32 near_z;
    f32 far_z;
    f32 mtx[4][4];
    u8 pad_74[0x4C];
} BfnCanvasCtx;
typedef struct BfnModeGfxCfg {
    u8 pad_00[8];
    u16 w;
    u16 h;
} BfnModeGfxCfg;

extern s32 g_data_drive;
extern s32 k_str_data_2;
extern s32 k_str_gamesave;
extern u8 g_eeprom_needs_format;
extern s32 g_eeprom_async_task;
extern u8 g_game_ctx_name_code[];
extern F5_PTR_CELL(const u8) k_default_highscore_names[];
extern u8 g_game_ctx_pak_write_latch;
extern s32 g_game_ctx_level_medals;
extern u8 g_current_level_id;
extern u8 g_game_ctx_slot_uid;
extern BfnModeGfxCfg g_display_cfg;
extern s32 k_str_eep;
extern s32 g_eeprom_async_mutex;
extern s32 g_boot_arg_ptr;
extern s32 k_cheat_code_crc32_table[];

extern s32 drive_mount_load(void *);
extern void drive_mount_release(s32);
extern s32 pak_workbuf_eeprom_format_verify(void *, void *);
extern void *asset_load_file(void *, s32);
extern s32 pad_is_connected(s32);
extern void mem_zero_dcache(void *, s32);
extern s32 pak_workbuf_write_gated_dispatch();
extern s32 name_table_entry_walk();
extern void c_memcpy(void *, const void *, s32);
extern F5_RET_ABI(u8, s32) get_disk_complete_flag(void);
extern void pad_records_pump(void);
extern void ring_cursor_zeroer(void);
extern void dc0_retry_wait(void);
extern void color_rgb_bytes_store(s32, s32, s32);
extern void dl_clear_pass_enable_set(s32);
extern void dl_append_rect_arg_b_set(s32);
extern void dl_append_rect_arg_a_set(s32);
extern void dl_ushort_table_ptr_set(s32);
extern void matrix_identity_init(void *);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(u32);
extern void dl_segment_begin(BfnCanvasCtx *);
extern s32 pak_workbuf_read_gated_dispatch();
extern s32 engine_mutex_create();
extern s32 engine_task_alloc_thunk();
extern s32 engine_task_start();
extern void engine_task_destroy();
extern s32 osRecvMesg();
extern s32 osSendMesg();
extern s32 drive_completion_release();
extern u32 drive_sync_wait_result();
extern u32 get_dslot_dev_base_offset();
extern void sndMasterVolume(u8, s32, s32, s32);
extern void sndOutputMode(s32);
extern void speech_set_master_volume(u8);
void save_highscore_set_entry(u8 entry_idx, s32 packed_medals, u8 rank_level);
u32 save_options_load(void);
void save_slot_write(BfnSaveSlot *src_slot, u8 slot_idx);
void save_name_unpack(u16 packed, u8 *dst);
void save_name_pack(u16 *dst, u8 *in);
void save_medals_unpack(u32 *src, u8 *dst, u8 *counts);
void save_medals_pack(u32 *dst, u8 *src);
u8 save_alloc_slot_uid(void);
s32 save_highscore_weighted_score(u8 entry_idx);
void save_factory_reset(void);
void save_boot_blank_frames(s32 count);
s32 eeprom_read_save_ctl(void);
void eeprom_write_save_ctl(u8 force_sync);
s32 eeprom_format_verify_cb(s32 verify_event);
void eeprom_async_request_write(void);
void eeprom_async_task_main(u32 *req_ptr);
s32 gain_bytes_word_pack(void);
void gain_bytes_word_unpack(u16 packed_gain);
void save_game_ctx_init(void);
void menu_state_zero_and_reset(void *state);
void game_options_reset_defaults(void);
void audio_options_reset_defaults(void);
u32 hashed_ring_slot_find(const char *code);
u32 crc32_hash_8bytes(const u32 *crc_table, const u8 *code);
u32 *crc32_table_build(void);

typedef union BfnGameCtxUnion {
    BfnGameState state;
    SaveGameMedalsView medals_view;
    u8 raw[1];
    BfnGameStateLoadView load_view;
    BfnGameStateCommitView commit_view;
    u8 raw_byte;
} BfnGameCtxUnion;

extern BfnGameCtxUnion g_game_ctx;

extern void *heap_alloc(u32, u16);
extern F5_PTR_CELL(void) g_save_ctl;

void save_system_init(void) {
    extern void heap_free(void *);

    s32 verify_ret;
    BfnSaveCtl *save_ctl;
    void *loaded_asset;

    g_eeprom_needs_format = 0;
    g_eeprom_async_task = 0;
    save_boot_blank_frames(0x10);
    save_ctl = heap_alloc(sizeof(BfnSaveCtl), 0x80);
    F5_PTR_SET(g_save_ctl, void, (void *)save_ctl);
    mem_zero_dcache(save_ctl, sizeof(BfnSaveCtl));
    save_game_ctx_init();
    g_data_drive = drive_mount_load(&k_str_data_2);
    loaded_asset = asset_load_file(&k_str_gamesave, 0);
    verify_ret = pak_workbuf_eeprom_format_verify(loaded_asset, &eeprom_format_verify_cb);
    heap_free(loaded_asset);
    drive_mount_release(g_data_drive);
    if (verify_ret == 0) {
        g_game_ctx.state.pak_write_latch = 1;
    }
    if ((g_eeprom_needs_format != 0) || (eeprom_read_save_ctl() == 0) || (((BfnSaveCtl *)F5_PTR_GET(g_save_ctl, void))->magic != SAVE_CTL_MAGIC)) {
        save_factory_reset();
        g_eeprom_needs_format = 0;
    }
    save_boot_blank_frames(0x20);
    g_game_ctx.state.pad_ready_flag = (s8)(pad_is_connected(0) == 0);
    save_options_load();
}

void save_highscore_submit(u8 rank_level) {

    u8 counts[0x40];
    SaveScoreEntry swap_entry;
    s32 i;
    s32 j;
    s32 score;
    s32 found;

    mem_zero_dcache(counts, 4);
    for (i = 0; i < 20; i++) {
        if (g_game_ctx.medals_view.level_medals[i] != 0) {
            counts[g_game_ctx.medals_view.level_medals[i] - 1]++;
        }
    }

    score = counts[0] | (counts[1] << 5) | (counts[2] << 10) | (counts[3] << 15);
    found = -1;
    for (i = 0; i < 10; i++) {
        if (((SaveScoreTable *)F5_PTR_GET(g_save_ctl, void))->entries[i].slot_uid == g_game_ctx.medals_view.slot_uid) {
            found = i;
            break;
        }
    }

    if (found != -1) {
        save_highscore_set_entry(found, score, rank_level);
    } else {
        for (i = 0; i < 10; i++) {
            if (score >= save_highscore_weighted_score(i)) {
                for (j = 8; j >= i; j--) {
                    __builtin_memcpy(&((SaveScoreTable *)F5_PTR_GET(g_save_ctl, void))->entries[j + 1], &((SaveScoreTable *)F5_PTR_GET(g_save_ctl, void))->entries[j], sizeof(SaveScoreEntry));
                }
                save_highscore_set_entry(i, score, rank_level);
                break;
            }
        }
    }

    for (i = 0; i < 10; i++) {
        for (j = i + 1; j < 10; j++) {
            if (save_highscore_weighted_score(i) < save_highscore_weighted_score(j)) {
                __builtin_memcpy(&swap_entry, &((SaveScoreTable *)F5_PTR_GET(g_save_ctl, void))->entries[i], sizeof(SaveScoreEntry));
                __builtin_memcpy(&((SaveScoreTable *)F5_PTR_GET(g_save_ctl, void))->entries[i], &((SaveScoreTable *)F5_PTR_GET(g_save_ctl, void))->entries[j], sizeof(SaveScoreEntry));
                __builtin_memcpy(&((SaveScoreTable *)F5_PTR_GET(g_save_ctl, void))->entries[j], &swap_entry, sizeof(SaveScoreEntry));
            }
        }
    }
}

void save_highscore_set_entry(u8 entry_idx, s32 packed_medals, u8 rank_level) {

    u8 encoded_chars[0x40];
    u8 *src_name = g_game_ctx_name_code;
    u8 i;
    u16 *packed_name_dst = (u16 *)((ulong)(entry_idx * sizeof(SaveScoreWriteEntry)) + (ulong)F5_PTR_GET(g_save_ctl, SaveScoreWriteTable));
    packed_name_dst = &((SaveScoreWriteTable *)packed_name_dst)->entries[0].packed_name;

    for (i = 0; i < 3; i++) {
        switch (src_name[i]) {
        case '!':
            encoded_chars[i] = SAVE_NAME_SYM_BANG;
            break;
        case '?':
            encoded_chars[i] = SAVE_NAME_SYM_QMARK;
            break;
        case '&':
            encoded_chars[i] = SAVE_NAME_SYM_AMP;
            break;
        default:
            encoded_chars[i] = (src_name[i] - 'A') & SAVE_NAME_CHAR_MASK;
            break;
        }
    }

    *packed_name_dst = encoded_chars[0] | (encoded_chars[1] << 5) | (encoded_chars[2] << 10);
    ((SaveScoreWriteTable *)F5_PTR_GET(g_save_ctl, void))->entries[entry_idx].rank = rank_level;
    ((SaveScoreWriteTable *)F5_PTR_GET(g_save_ctl, void))->entries[entry_idx].packed_medals = packed_medals;
    ((SaveScoreWriteTable *)F5_PTR_GET(g_save_ctl, void))->entries[entry_idx].slot_uid = g_game_ctx.state.slot_uid;
}

static inline void pack_highscore_name(const u8 *src, u16 *dst) {
    u8 ch[64];
    u8 j;

    for (j = 0; j < 3; j++) {
        switch (src[j]) {
        case '!':
            ch[j] = SAVE_NAME_SYM_BANG;
            break;
        case '?':
            ch[j] = SAVE_NAME_SYM_QMARK;
            break;
        case '&':
            ch[j] = SAVE_NAME_SYM_AMP;
            break;
        default:
            ch[j] = (src[j] - 'A') & SAVE_NAME_CHAR_MASK;
            break;
        }
    }
    *dst = ch[0] | (ch[1] << 5) | (ch[2] << 10);
}

void save_highscore_reset_defaults(s32 write_eeprom) {

    s8 i;

    for (i = 0; i < 10; i++) {
        pack_highscore_name(F5_PTR_GET(k_default_highscore_names[i], const u8), &((SaveDefaultTable *)F5_PTR_GET(g_save_ctl, void))->scores[i].packed_name);
        ((SaveDefaultTable *)F5_PTR_GET(g_save_ctl, void))->scores[i].score = 9 - i;
        ((SaveDefaultTable *)F5_PTR_GET(g_save_ctl, void))->scores[i].rank = 10 - i;
    }
    if (write_eeprom != 0) {
        eeprom_async_request_write();
    }
}

u32 save_options_load(void) {

    BfnSaveCtl *ctl;
    u32 opt_lo;
    u32 ctrl_preset;
    u32 opt2;

    gain_bytes_word_unpack(((BfnSaveCtl *)F5_PTR_GET(g_save_ctl, void))->packed_gain);
    {
        u32 p0 = (u32)gain_bytes_word_unpack ^ 3U;
        if ((p0 << 1) & 1U) {
            ctl = (BfnSaveCtl *)p0;
            *(u32 *)ctl = 0;
            opt_lo = p0 + 4;
            ctrl_preset = p0 + 8;
            *(u32 *)opt_lo = ctrl_preset;
            *(u32 *)ctrl_preset = opt_lo;
        }
    }
    ctl = ((BfnSaveCtl *)F5_PTR_GET(g_save_ctl, void));
    opt_lo = ctl->opt_flags_lo;
    g_game_ctx.load_view.opt_flags.w = opt_lo;
    ctrl_preset = ctl->seg_idx;
    opt2 = g_game_ctx.load_view.opt_flags2 & ~GAME_OPT2_SEASICK_MODE;
    g_game_ctx.load_view.opt_flags2 = opt2;
    g_game_ctx.load_view.seg_idx = ctrl_preset;
    return opt2;
}

void save_options_commit(void) {

    u8 buf[0x40];
    u32 packed_gain = gain_bytes_word_pack();

    if (packed_gain != ((BfnSaveCtl *)F5_PTR_GET(g_save_ctl, void))->packed_gain || g_game_ctx.commit_view.opt_flags.w != ((BfnSaveCtl *)F5_PTR_GET(g_save_ctl, void))->opt_flags_lo || ((BfnSaveCtl *)F5_PTR_GET(g_save_ctl, void))->seg_idx != g_game_ctx.commit_view.seg_idx) {
        ((BfnSaveCtl *)F5_PTR_GET(g_save_ctl, void))->packed_gain = packed_gain;
        ((BfnSaveCtl *)F5_PTR_GET(g_save_ctl, void))->opt_flags_lo = g_game_ctx.commit_view.opt_flags.bytes.b3;
        ((BfnSaveCtl *)F5_PTR_GET(g_save_ctl, void))->seg_idx = g_game_ctx.commit_view.seg_idx;
        ((BfnSaveCtl *)F5_PTR_GET(g_save_ctl, void))->magic = SAVE_CTL_MAGIC;
        if (g_eeprom_async_task == 0) {
            if (pak_workbuf_write_gated_dispatch(1, 0, 0, buf, F5_PTR_GET(g_save_ctl, BfnSaveCtl), sizeof(BfnSaveCtl)) & SAVE_BYTE_MASK) {
                g_game_ctx.commit_view.pak_write_latch = 1;
            }
            if (pak_workbuf_write_gated_dispatch(1, 0, 1, buf, F5_PTR_GET(g_save_ctl, BfnSaveCtl), sizeof(BfnSaveCtl)) & SAVE_BYTE_MASK) {
                g_game_ctx.commit_view.pak_write_latch = 1;
            }
        } else {
            eeprom_async_request_write();
        }
    }
}

void save_unlock_flag_set(u8 flag_idx) {

    u8 buf[0x30];

    if (!((((BfnSaveCtl *)F5_PTR_GET(g_save_ctl, void))->unlock_bitmap[flag_idx >> 3] >> (flag_idx & 7)) & 1)) {
        ((BfnSaveCtl *)F5_PTR_GET(g_save_ctl, void))->unlock_bitmap[flag_idx >> 3] |= 1 << (flag_idx & 7);
        ((BfnSaveCtl *)F5_PTR_GET(g_save_ctl, void))->magic = SAVE_CTL_MAGIC;
        if (g_eeprom_async_task == 0) {
            if (pak_workbuf_write_gated_dispatch(1, 0, 0, buf, F5_PTR_GET(g_save_ctl, BfnSaveCtl), sizeof(BfnSaveCtl)) & SAVE_BYTE_MASK) {
                g_game_ctx_pak_write_latch = 1;
            }
            if (pak_workbuf_write_gated_dispatch(1, 0, 1, buf, F5_PTR_GET(g_save_ctl, BfnSaveCtl), sizeof(BfnSaveCtl)) & SAVE_BYTE_MASK) {
                g_game_ctx_pak_write_latch = 1;
            }
        } else {
            eeprom_async_request_write();
        }
    }
}

void save_slot_new_game(u8 slot_idx, const char *player_name) {

    BfnGameState *game_state;

    mem_zero_dcache(&g_game_ctx_level_medals, 0x14);
    game_state = (BfnGameState *)(&g_game_ctx_level_medals - 6);
    g_current_level_id = LEVEL_ESCAPE_FROM_THEED;
    game_state->max_level = 1;
    game_state->score_u16 = 0;
    game_state->cur_pad = slot_idx;
    game_state->slot_uid = save_alloc_slot_uid();
    name_table_entry_walk(&g_game_ctx_level_medals - 1, player_name);
}

void save_slot_load(u8 slot_idx) {

    BfnSaveSlot *slot = &F5_PTR_GET(g_save_ctl, BfnSaveCtl)->slots[slot_idx];
    u32 level_bits = slot->level_flags;

    level_bits >>= 11;
    g_current_level_id = level_bits;
    g_game_ctx.state.max_level = slot->max_level;
    g_game_ctx.state.score_u16 = slot->score_u16;
    g_game_ctx.state.cur_pad = slot_idx;
    g_game_ctx.state.slot_uid = slot->slot_uid;
    save_name_unpack(slot->packed_name, g_game_ctx.state.name_code);
    save_medals_unpack(slot->packed_medals, g_game_ctx.state.level_medals, 0);
    if ((F5_PTR_GET(g_save_ctl, BfnSaveCtl)->slot_flags & SAVE_SLOT_ACTIVE_MASK) != slot_idx) {
        F5_PTR_GET(g_save_ctl, BfnSaveCtl)->slot_flags &= SAVE_SLOT_ACTIVE_CLEAR_MASK;
        F5_PTR_GET(g_save_ctl, BfnSaveCtl)->slot_flags |= slot_idx;
        eeprom_write_save_ctl(0);
    }
}

void save_slot_save(u8 slot_idx) {

    BfnSaveSlot pkt;

    mem_zero_dcache(&pkt, sizeof(BfnSaveSlot));
    pkt.level_flags = ((u16)g_current_level_id) << 11;
    pkt.score_u16 = g_game_ctx.state.score_u16;
    pkt.max_level = g_game_ctx.state.max_level;
    pkt.slot_uid = g_game_ctx.state.slot_uid;
    save_name_pack(&pkt.packed_name, g_game_ctx.state.name_code);
    save_medals_pack(pkt.packed_medals, g_game_ctx.state.level_medals);
    save_slot_write(&pkt, slot_idx);
}

BfnSaveSlot *save_slot_get_ptr(u8 slot_idx) {

    s32 idx = slot_idx;
    if (!((F5_PTR_GET(g_save_ctl, BfnSaveCtl)->slot_flags >> (idx + 2)) & 1)) {
        return NULL;
    }
    return &F5_PTR_GET(g_save_ctl, BfnSaveCtl)->slots[idx];
}

void save_slot_write(BfnSaveSlot *src_slot, u8 slot_idx) {

    s32 idx = slot_idx & SAVE_BYTE_MASK;
    BfnSaveSlot *dst_slot = &F5_PTR_GET(g_save_ctl, BfnSaveCtl)->slots[idx];

    if (src_slot != dst_slot) {
        c_memcpy(dst_slot, src_slot, sizeof(BfnSaveSlot));
    }
    F5_PTR_GET(g_save_ctl, BfnSaveCtl)->slot_flags |= (1 << (idx + 2));
    F5_PTR_GET(g_save_ctl, BfnSaveCtl)->slot_flags &= SAVE_SLOT_ACTIVE_CLEAR_MASK;
    F5_PTR_GET(g_save_ctl, BfnSaveCtl)->slot_flags |= (slot_idx & SAVE_BYTE_MASK);
    eeprom_write_save_ctl(0U);
}

void save_slot_delete(u8 slot_idx) {

    s32 idx = slot_idx & SAVE_BYTE_MASK;

    mem_zero_dcache(&F5_PTR_GET(g_save_ctl, BfnSaveCtl)->slots[idx], sizeof(BfnSaveSlot));
    F5_PTR_GET(g_save_ctl, BfnSaveCtl)->slot_flags &= ~(1 << (idx + 2));
    eeprom_write_save_ctl(0U);
}

u32 save_slots_valid_mask_get(void) {

    s32 valid_bits = F5_PTR_GET(g_save_ctl, BfnSaveCtl)->slot_flags & SAVE_SLOT_VALID_MASK;
    return ((u32)valid_bits) >> 2;
}

s32 save_active_slot_idx_get(void) {

    return F5_PTR_GET(g_save_ctl, BfnSaveCtl)->slot_flags & SAVE_SLOT_ACTIVE_MASK;
}

void save_name_unpack(u16 packed, u8 *dst) {
    u32 i;

    dst[0] = (packed & SAVE_NAME_CHAR_MASK) + 'A';
    dst[1] = ((packed >> 5) & SAVE_NAME_CHAR_MASK) + 'A';
    dst[2] = ((packed >> 10) & SAVE_NAME_CHAR_MASK) + 'A';
    dst[3] = 0;

    for (i = 0; i < 3; i++) {
        if (dst[i] >= SAVE_SYM_BANG) {
            switch (dst[i]) {
            case SAVE_SYM_BANG:
                dst[i] = '!';
                break;
            case SAVE_SYM_QMARK:
                dst[i] = '?';
                break;
            case SAVE_SYM_AMP:
                dst[i] = '&';
                break;
            }
        }
    }
}

void save_name_pack(u16 *dst, u8 *in) {
    u8 buf[0x40];
    u8 i;

    for (i = 0; i < 3; i++) {
        switch (in[i]) {
        case '!':
            buf[i] = SAVE_NAME_SYM_BANG;
            break;
        case '?':
            buf[i] = SAVE_NAME_SYM_QMARK;
            break;
        case '&':
            buf[i] = SAVE_NAME_SYM_AMP;
            break;
        default:
            buf[i] = (in[i] - 'A') & SAVE_NAME_CHAR_MASK;
            break;
        }
    }
    *dst = buf[0] | (buf[1] << 5) | (buf[2] << 10);
}

void save_medals_unpack(u32 *src, u8 *dst, u8 *counts) {

    u32 i;
    u8 word_idx;
    u8 bit_off;

    if (counts != NULL) {
        mem_zero_dcache(counts, 4);
    }
    i = 0;
    word_idx = 0;
    bit_off = 0;
    do {
        u8 medal_tier;
        if (bit_off >= 0x20) {
            bit_off -= 0x20;
            word_idx++;
        }
        medal_tier = (src[word_idx] >> bit_off) & SAVE_MEDAL_BITS_MASK;
        if (bit_off >= 0x1E) {
            medal_tier |= (src[word_idx + 1] << (0x20 - bit_off)) & SAVE_MEDAL_BITS_MASK;
        }
        dst[i] = medal_tier;
#ifdef PC_PORT
        /* PC_PORT: Only tally earned medals (medal_tier != 0; tiers 1..4 map to counts[0..3]).
         * Original retail code omitted the != 0 guard (unlike save_highscore_submit() above)
         * and incremented counts[-1] for every unmedaled level. On N64 MIPS, active_slot in
         * ui_screen_level_select_saves_load() stays in a callee-saved register ($s4) and
         * medals[-1] is harmless unused stack padding (0x17($sp)); on x86-64 GCC/MinGW,
         * active_slot is spilled at 0x0c(%rsp) directly below medals[0] at 0x10(%rsp), so
         * counts[-1]++ corrupts the MSB of active_slot whenever a non-active slot 0 is
         * unpacked (as soon as a 2nd save exists), leaving scores[1].bg_str empty ("")
         * and hanging ui_screen_begin() on a black screen with a refused PI DMA. */
        if (counts != NULL && medal_tier != 0) {
            counts[medal_tier - 1]++;
        }
#else
        if (counts != NULL) {
            counts[medal_tier - 1]++;
        }
#endif
        i++;
        bit_off += 3;
    } while (i < 0x14);
}

void save_medals_pack(u32 *dst, u8 *src) {

    u32 i;
    u8 word_idx;
    u8 bit_off;

    mem_zero_dcache(dst, 8);
    i = 0;
    word_idx = 0;
    bit_off = 0;
    do {
        u32 medal_tier = src[i] & SAVE_MEDAL_BITS_MASK;
        if (bit_off >= 0x20) {
            bit_off -= 0x20;
            word_idx++;
        }
        dst[word_idx] |= medal_tier << bit_off;
        if (bit_off >= 0x1E) {
            dst[word_idx + 1] |= medal_tier >> (0x20 - bit_off);
        }
        i++;
        bit_off += 3;
    } while (i < 0x14);
}

BfnScoreEntry *save_highscores_get_ptr(void) {

    return F5_PTR_GET(g_save_ctl, BfnSaveCtl)->scores;
}

u8 save_alloc_slot_uid(void) {

    u8 id;
    s32 found;
    u8 i;

    id = 1;
    do {
        found = 0;
        for (i = 0; i < 10; i++) {
            if (((BfnSaveCtl *)F5_PTR_GET(g_save_ctl, void))->scores[i].slot_uid == id) {
                found = 1;
                break;
            }
        }
        if (!found) {
            break;
        }
        id++;
    } while (id < INVALID_IDX_U8);
    return id;
}

s32 save_highscore_weighted_score(u8 entry_idx) {

    s32 weighted;

    weighted = ((SaveWeightedTable *)F5_PTR_GET(g_save_ctl, void))->entries[entry_idx].packed_medals;
    weighted = (weighted & SAVE_MEDAL_COUNT_MASK)
             + ((weighted >> 4) & SAVE_MEDAL_WEIGHT_1_MASK)
             + ((weighted >> 8) & SAVE_MEDAL_WEIGHT_2_MASK)
             + ((weighted >> 12) & SAVE_MEDAL_WEIGHT_3_MASK);
    weighted *= 2;
    if (((SaveWeightedTable *)F5_PTR_GET(g_save_ctl, void))->entries[entry_idx].slot_uid == g_game_ctx_slot_uid) {
        weighted += 1;
    }
    return weighted;
}

void save_factory_reset(void) {

    mem_zero_dcache(F5_PTR_GET(g_save_ctl, BfnSaveCtl), sizeof(BfnSaveCtl));
    save_game_ctx_init();
    save_highscore_reset_defaults(0);
    save_options_commit();
}

void save_boot_blank_frames(s32 count) {

    BfnCanvasCtx desc;
    s32 i;

    mem_zero_dcache(&desc, 0x84);
    desc.width = g_display_cfg.w;
    desc.height = g_display_cfg.h;
    desc.half_width = (s16)g_display_cfg.w >> 1;
    desc.half_height = (s16)g_display_cfg.h >> 1;
    desc.fov = 45.0f;
    desc.near_z = 0.5f;
    desc.far_z = 10.0f;
    matrix_identity_init(desc.mtx);
    color_rgb_bytes_store(0, 0, 0);
    dl_clear_pass_enable_set(1);
    dl_append_rect_arg_a_set(1);
    dl_append_rect_arg_b_set(1);
    dl_ushort_table_ptr_set(0);
    for (i = 0; i < count; i++) {
        pad_records_pump();
        dc0_retry_wait();
        ring_cursor_zeroer();
        dl_segment_begin(&desc);
        dl_frame_seal();
        frame_post_seal_gc(0xFF);
        if (get_disk_complete_flag() == 1) {
            i = 0;
        }
    }
}

s32 eeprom_read_save_ctl(void) {

    s32 read_status;

    if (g_game_ctx_pak_write_latch != 0) {
        return 0;
    }
    read_status = pak_workbuf_read_gated_dispatch(1, 0, 0, F5_PTR_GET(g_save_ctl, BfnSaveCtl), sizeof(BfnSaveCtl)) & SAVE_BYTE_MASK;
    if (read_status != 0) {
        read_status = pak_workbuf_read_gated_dispatch(1, 0, 1, F5_PTR_GET(g_save_ctl, BfnSaveCtl), sizeof(BfnSaveCtl)) & SAVE_BYTE_MASK;
    }
    return read_status == 0;
}

void eeprom_write_save_ctl(u8 force_sync) {

    u8 poll_result;
    u8 poll_out_buf[64];

    F5_PTR_GET(g_save_ctl, BfnSaveCtl)->magic = SAVE_CTL_MAGIC;
    if ((g_eeprom_async_task == 0) || (force_sync != 0)) {
        poll_result = pak_workbuf_write_gated_dispatch(1, 0, 0, poll_out_buf, F5_PTR_GET(g_save_ctl, BfnSaveCtl), sizeof(BfnSaveCtl));
        if (poll_result != 0) {
            g_game_ctx_pak_write_latch = 1;
        }
        poll_result = pak_workbuf_write_gated_dispatch(1, 0, 1, poll_out_buf, F5_PTR_GET(g_save_ctl, BfnSaveCtl), sizeof(BfnSaveCtl));
        if (poll_result != 0) {
            g_game_ctx_pak_write_latch = 1;
        }
    } else {
        eeprom_async_request_write();
    }
}

s32 eeprom_format_verify_cb(s32 verify_event) {
    switch (verify_event) {
    case PAK_VERIFY_EVT_BAD_DATA:
    case PAK_VERIFY_EVT_IO_ERROR:
        return 1;
    case PAK_VERIFY_EVT_UNFORMATTED:
        g_eeprom_needs_format = 1;
        return 2;
    default:
        return 0;
    }
}

void eeprom_async_task_start(void) {
    g_eeprom_async_task = engine_task_alloc_thunk(4, 0x400, 9, &eeprom_async_task_main, &k_str_eep);
    g_eeprom_async_mutex = engine_mutex_create();
    engine_task_start(g_eeprom_async_task);
}

void eeprom_async_task_stop(void) {
    extern void heap_free();

    if (g_eeprom_async_task != 0) {
        osRecvMesg(g_eeprom_async_mutex, 0, 1);
        engine_task_destroy(g_eeprom_async_task);
        osSendMesg(g_eeprom_async_mutex, 0, 0);
        heap_free(g_eeprom_async_mutex);
    }
    g_eeprom_async_mutex = (g_eeprom_async_task = 0);
}

void eeprom_async_request_write(void) {

    void *req_block;

    req_block = heap_alloc(0xC, 0);
    mem_zero_dcache(req_block, 0xC);
    drive_completion_release(g_boot_arg_ptr, g_eeprom_async_task, req_block, 0);
}

void eeprom_async_task_main(u32 *req_ptr) {
    extern void heap_free();

    u32 req_buf;
    u8 write_res;
    u8 save_buf[64];

    mem_zero_dcache(save_buf, 0x10);
    do {
        req_buf = drive_sync_wait_result(*req_ptr);
        osRecvMesg(g_eeprom_async_mutex, 0, 1);
        write_res = pak_workbuf_write_gated_dispatch(1, 0, 0, save_buf, F5_PTR_GET(g_save_ctl, BfnSaveCtl), sizeof(BfnSaveCtl));
        if (write_res != 0) {
            g_game_ctx.state.pak_write_latch = 1;
        }
        write_res = pak_workbuf_write_gated_dispatch(1, 0, 1, save_buf, F5_PTR_GET(g_save_ctl, BfnSaveCtl), sizeof(BfnSaveCtl));
        if (write_res != 0) {
            g_game_ctx.state.pak_write_latch = 1;
        }
        heap_free(req_buf);
        osSendMesg(g_eeprom_async_mutex, 0, 0);
    } while (1);
}

s32 gain_bytes_word_pack(void) {

    return (((u8)g_game_ctx.state.gain_b[0] >> 2) & SAVE_GAIN_5BIT_MASK)
         | ((g_game_ctx.state.gain_b[1] * 8) & SAVE_GAIN_CHAN1_MASK)
         | ((g_game_ctx.state.gain_b[2] << 8) & SAVE_GAIN_CHAN2_MASK);
}

void gain_bytes_word_unpack(u16 packed_gain) {

    g_game_ctx.state.gain_b[0] = (packed_gain & SAVE_GAIN_5BIT_MASK) * 4;
    g_game_ctx.state.gain_b[1] = (packed_gain >> 3) & SAVE_GAIN_UNPACK_MASK;
    g_game_ctx.state.gain_b[2] = (packed_gain >> 8) & SAVE_GAIN_UNPACK_MASK;
    if (g_game_ctx.state.gain_b[0] >= SAVE_GAIN_HIGH_HALF) {
        g_game_ctx.state.gain_b[0] |= SAVE_GAIN_LO_FILL;
    }
    if (g_game_ctx.state.gain_b[1] >= SAVE_GAIN_HIGH_HALF) {
        g_game_ctx.state.gain_b[1] |= SAVE_GAIN_LO_FILL;
    }
    if (g_game_ctx.state.gain_b[2] >= SAVE_GAIN_HIGH_HALF) {
        g_game_ctx.state.gain_b[2] |= SAVE_GAIN_LO_FILL;
    }
}

void save_game_ctx_init(void) {

    menu_state_zero_and_reset(&g_game_ctx.state);
    g_game_ctx.state.alt_mode_flag = (u8)(get_dslot_dev_base_offset() > SAVE_EXPANSION_PAK_BASE);
    g_game_ctx.state.pak_write_latch = 0;
}

s32 save_unlock_flag_get(u8 flag_idx) {

    u32 idx = flag_idx;
    return (((BfnSaveCtl *)F5_PTR_GET(g_save_ctl, void))->unlock_bitmap[idx >> 3] >> (idx & 7)) & 1;
}

void audio_options_apply(s32 unused_flags) {

    sndMasterVolume(g_game_ctx.state.gain_b[0], 0, 1, 0);
    sndMasterVolume(g_game_ctx.state.gain_b[1], 0, 0, 1);
    speech_set_master_volume(g_game_ctx.state.gain_b[2]);
    sndOutputMode(g_game_ctx.state.opt_flags.w & GAME_OPT_MONO_AUDIO);
}

s32 cheat_code_try_activate(const char *code) {

    s32 slot = hashed_ring_slot_find(code);

    switch (slot) {
    case CHEAT_UNLOCK_ALL_LEVELS:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_UNLOCK_ALL_LEVELS;
        break;
    case CHEAT_UNLOCK_BONUS_1:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_UNLOCK_BONUS_1;
        break;
    case CHEAT_UNLOCK_BONUS_2:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_UNLOCK_BONUS_2;
        break;
    case CHEAT_UNLOCK_BONUS_3:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_UNLOCK_BONUS_3;
        break;
    case CHEAT_PINK_SHIPS:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_PINK_SHIPS;
        break;
    case CHEAT_UNLOCK_ALL_CRAFT:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_UNLOCK_ALL_CRAFT;
        break;
    case CHEAT_INFINITE_LIVES:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_INFINITE_LIVES;
        break;
    case CHEAT_DOUBLE_WEAPONS:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_DOUBLE_WEAPONS;
        break;
    case CHEAT_EXPERT_MODE:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_EXPERT_MODE;
        break;
    case CHEAT_TEAM_PHOTO:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_CREDITS;
        break;
    case CHEAT_DEV_COMMENTARY:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_DEV_COMMENTARY;
        break;
    case CHEAT_SECRET_CAR:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_SECRET_CAR;
        break;
    case CHEAT_ART_GALLERY:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_ART_GALLERY;
        break;
    case CHEAT_CONCERT_HALL:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_CONCERT_HALL;
        break;
    case CHEAT_RAPID_FIRE:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_RAPID_FIRE;
        break;
    case CHEAT_ADV_BOMBS:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_ADV_BOMBS;
        break;
    case CHEAT_ADV_BLASTERS:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_ADV_BLASTERS;
        break;
    case CHEAT_HOMING_MISSILES:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_HOMING_MISSILES;
        break;
    case CHEAT_CLUSTER_MISSILES:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_CLUSTER_MISSILES;
        break;
    case CHEAT_ADV_MISSILES:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_ADV_MISSILES;
        break;
    case CHEAT_CREDITS:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_JUKEBOX;
        break;
    case CHEAT_UNLOCK_AAT_TANK:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_UNLOCK_AAT_TANK;
        break;
    case CHEAT_UNLOCK_SITH_INFILTRATOR:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_UNLOCK_SITH_INFILTRATOR;
        break;
    case CHEAT_UNLOCK_SWAMP_SPEEDER:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_UNLOCK_SWAMP_SPEEDER;
        break;
    case CHEAT_ONE_HIT_KILLS:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_ONE_HIT_KILLS;
        break;
    case CHEAT_ADV_SHIELDS:
        g_game_ctx.state.opt_flags.w |= GAME_OPT_CHEAT_ADV_SHIELDS;
        break;
    case CHEAT_SEASICK_MODE:
        g_game_ctx.state.opt_flags2 |= GAME_OPT2_SEASICK_MODE;
        break;
    }
    if ((u32)(slot - CHEAT_ART_GALLERY) < 2U) {
        save_options_commit();
    }
    return slot != -1;
}

void menu_state_zero_and_reset(void *state) {

    mem_zero_dcache(state, 0x38);
    game_options_reset_defaults();
    audio_options_reset_defaults();
}

void game_options_reset_defaults(void) {

    g_game_ctx.state.opt_flags.w |= GAME_OPT_DEFAULT_MASK;
    g_game_ctx.state.opt_flags.w &= ~GAME_OPT_CHEAT_ART_GALLERY;
    g_game_ctx.state.opt_flags.w &= ~GAME_OPT_CHEAT_CONCERT_HALL;
}

void audio_options_reset_defaults(void) {

    s32 opt_flags;

    g_game_ctx.state.gain_b[0] = SAVE_GAIN_MAX;
    g_game_ctx.state.gain_b[1] = SAVE_GAIN_MAX;
    g_game_ctx.state.gain_b[2] = SAVE_GAIN_MAX;
    opt_flags = (s32)g_game_ctx.state.opt_flags.w & ~GAME_OPT_MONO_AUDIO;
    g_game_ctx.state.opt_flags.w = opt_flags;
    audio_options_apply(opt_flags);
}

u32 hashed_ring_slot_find(const char *code) {
    extern void heap_free(void *);

    u32 *crc_table = crc32_table_build();
    s32 hash = crc32_hash_8bytes(crc_table, (const u8 *)code);
    u32 i;
    for (i = 0; i < CHEAT_CODE_COUNT; i++) {
        if (k_cheat_code_crc32_table[i] == hash) {
            break;
        }
    }
    heap_free(crc_table);
    return (i == CHEAT_CODE_COUNT) ? -1U : i;
}

u32 crc32_hash_8bytes(const u32 *crc_table, const u8 *code) {
    u32 hash = CRC32_INIT_SEED;
    u32 i = 0;
    do {
        u8 ch = code[i];
        i = i + 1;
        hash = crc_table[(hash ^ ch) & SAVE_BYTE_MASK] ^ (hash >> 8);
    } while (i < 8);
    return hash;
}

u32 *crc32_table_build(void) {

    u32 *table = heap_alloc(0x400, 0);
    u32 i;
    for (i = 0; i < CRC32_TABLE_SIZE; i++) {
        u32 crc = i;
        u32 j;
        for (j = 0; j < 8; j++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ CRC32_POLY_REVERSED;
            } else {
                crc >>= 1;
            }
        }
        table[i] = crc;
    }
    return table;
}
