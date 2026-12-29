/* Merged Pure-C TU: overlay/world/medal_info (8 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "ovl_enums.h"

typedef struct {
    /* 0x00 */ f32 time_sec;
    /* 0x04 */ u16 enemies;
#ifdef PC_PORT
    /* PC_PORT: medal_info stores accuracy/friendlies/bonuses as u16 and lives as u32
     * (matching MedalLoadReq below). On big-endian N64, GCC optimized narrow loads to
     * lbu at +0x07/+0x09/+0x0B/+0x0F (low bytes); on little-endian PC those offsets
     * hold the high bytes (0x00). Read the full swapped u16/u32 fields directly. */
    /* 0x06 */ u16 accuracy;
    /* 0x08 */ u16 friendlies;
    /* 0x0A */ u16 bonuses;
    /* 0x0C */ u32 lives;
#else
    /* 0x06 */ u8 pad_06;
    /* 0x07 */ u8 accuracy;
    /* 0x08 */ u8 pad_08;
    /* 0x09 */ u8 friendlies;
    /* 0x0A */ u8 pad_0a;
    /* 0x0B */ u8 bonuses;
    /* 0x0C */ u8 pad_0c[3];
    /* 0x0F */ u8 lives;
#endif
} MedalEvalReq;
typedef struct {
    /* 0x00 */ u32 time_frames;
    /* 0x04 */ u16 enemies;
    /* 0x06 */ u8 accuracy;
    /* 0x07 */ u8 friendlies;
    /* 0x08 */ u8 bonuses;
    /* 0x09 */ u8 lives;
} MedalEvalThresh;
typedef struct {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 time_frames;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ u16 enemies;
    /* 0x12 */ u8 friendlies;
    /* 0x13 */ u8 bonuses;
    /* 0x14 */ s8 lives;
} MedalMissionStats;
typedef struct {
    /* 0x00 */ f32 time_sec;
    /* 0x04 */ u16 enemies;
    /* 0x06 */ u16 accuracy;
    /* 0x08 */ u16 friendlies;
    /* 0x0A */ u16 bonuses;
    /* 0x0C */ u32 lives;
} MedalLoadReq;
typedef struct {
    /* 0x00 */ union {
        u32 u;
        u16 h[2];
    } time_frames;
    /* 0x04 */ u16 enemies;
    /* 0x06 */ u8 accuracy;
    /* 0x07 */ u8 friendlies;
    /* 0x08 */ u8 bonuses;
    /* 0x09 */ u8 lives;
} MedalLoadThresh;
typedef struct BfnMedalReq {
    u32 time_frames;
    u16 score;
    u8 acc;
    u8 friendlies;
    u8 bonuses;
    u8 lives;
} BfnMedalReq;
typedef struct BfnLevelStats {
    u8 pad_00[4];
    u32 time_frames;
    u8 pad_08[8];
    u16 score;
    u8 friendlies;
    u8 bonuses;
    s8 lives;
} BfnLevelStats;
typedef struct MedalAccuracyStats {
    u8 pad_00[8];
    u32 denom;
    u32 num;
} MedalAccuracyStats;

extern s32 k_str_medal_info;

extern void *asset_load_file();
u8 medal_calc_accuracy_pct(MedalAccuracyStats *stats);

extern u8 g_medal_cur_thresh[];
extern F5_PTR_CELL(u8) g_medal_req_table;

static inline void load_thresh(u8 level, u8 medal) {

#ifdef PC_PORT
    /* PC_PORT: medal_info in ROM is 0x4C0 bytes (76 entries = 19 levels x 4 tiers).
     * N64 RDRAM tolerates out-of-range reads (e.g. level 19 / LEVEL_SPECIAL_DARK)
     * into adjacent heap bytes, whereas host bounds/unmapped pages risk UB or crash. */
    s32 idx = (s32)level * 4 + (s32)medal - 1;
    if (F5_PTR_GET(g_medal_req_table, void) == 0 || idx < 0 || idx >= 76) {
        ((MedalEvalThresh *)g_medal_cur_thresh)->time_frames = 0;
        ((MedalEvalThresh *)g_medal_cur_thresh)->enemies = 0;
        ((MedalEvalThresh *)g_medal_cur_thresh)->accuracy = 0;
        ((MedalEvalThresh *)g_medal_cur_thresh)->friendlies = 0;
        ((MedalEvalThresh *)g_medal_cur_thresh)->bonuses = 0;
        ((MedalEvalThresh *)g_medal_cur_thresh)->lives = 0;
        return;
    }
#endif
    MedalEvalReq *req = &((MedalEvalReq *)F5_PTR_GET(g_medal_req_table, void))[level * 4 + medal - 1];
    ((MedalEvalThresh *)g_medal_cur_thresh)->time_frames = (u32)(req->time_sec * 60.0f);
    ((MedalEvalThresh *)g_medal_cur_thresh)->enemies = req->enemies;
    ((MedalEvalThresh *)g_medal_cur_thresh)->accuracy = req->accuracy;
    ((MedalEvalThresh *)g_medal_cur_thresh)->friendlies = req->friendlies;
    ((MedalEvalThresh *)g_medal_cur_thresh)->bonuses = req->bonuses;
    ((MedalEvalThresh *)g_medal_cur_thresh)->lives = req->lives;
}

u8 medal_eval_level_tier(u8 level, MedalMissionStats *stats) {

    s32 medal;

    for (medal = MEDAL_PLATINUM; medal > MEDAL_NONE; medal--) {
        u8 acc;
        u8 mask;

        load_thresh(level, medal);
        acc = medal_calc_accuracy_pct(stats);
        mask = MEDAL_CRIT_ALL;
        if (stats->time_frames > ((MedalEvalThresh *)g_medal_cur_thresh)->time_frames) {
            mask &= ~MEDAL_CRIT_TIME;
        }
        if (stats->enemies < ((MedalEvalThresh *)g_medal_cur_thresh)->enemies) {
            mask &= ~MEDAL_CRIT_ENEMIES;
        }
        if (acc < ((MedalEvalThresh *)g_medal_cur_thresh)->accuracy) {
            mask &= ~MEDAL_CRIT_ACCURACY;
        }
        if (stats->friendlies < ((MedalEvalThresh *)g_medal_cur_thresh)->friendlies) {
            mask &= ~MEDAL_CRIT_FRIENDLIES;
        }
        if (stats->bonuses < ((MedalEvalThresh *)g_medal_cur_thresh)->bonuses) {
            mask &= ~MEDAL_CRIT_BONUSES;
        }
        if (stats->lives < ((MedalEvalThresh *)g_medal_cur_thresh)->lives) {
            mask &= ~MEDAL_CRIT_LIVES;
        }
        if (mask == MEDAL_CRIT_ALL) {
            break;
        }
    }
    return medal;
}

void medal_info_load(void) {

    F5_PTR_SET(g_medal_req_table, void, (void *)(asset_load_file(&k_str_medal_info, 0)));
}

MedalLoadThresh *medal_load_tier_threshold(u8 level, u8 medal) {

#ifdef PC_PORT
    /* PC_PORT: medal_info in ROM is 0x4C0 bytes (76 entries = 19 levels x 4 tiers).
     * Guard against out-of-range level/medal indices (such as LEVEL_SPECIAL_DARK)
     * reading past the end of the loaded medal_info heap buffer on host. */
    s32 idx = (s32)level * 4 + (s32)medal - 1;
    if (F5_PTR_GET(g_medal_req_table, void) == 0 || idx < 0 || idx >= 76) {
        MedalLoadThresh *zero_dst = (MedalLoadThresh *)g_medal_cur_thresh;
        zero_dst->time_frames.u = 0;
        zero_dst->enemies = 0;
        zero_dst->accuracy = 0;
        zero_dst->friendlies = 0;
        zero_dst->bonuses = 0;
        zero_dst->lives = 0;
        return zero_dst;
    }
#endif
    MedalLoadReq *req = &((MedalLoadReq *)F5_PTR_GET(g_medal_req_table, void))[level * 4 + medal - 1];
    MedalLoadThresh *dst;
    u16 enemies;
    ((MedalLoadThresh *)g_medal_cur_thresh)->time_frames.u = (u32)(req->time_sec * 60.0f);
    enemies = req->enemies;
    do {
        do {
            dst = ((MedalLoadThresh *)g_medal_cur_thresh);
        } while (0);
    } while (0);
    dst->enemies = enemies;
    dst->accuracy = req->accuracy;
    dst->friendlies = req->friendlies;
    dst->bonuses = req->bonuses;
    dst->lives = req->lives;
    return dst;
}

u32 medal_eval_criteria_mask(BfnMedalReq *req, BfnLevelStats *stats) {
    u32 acc = medal_calc_accuracy_pct(stats);
    u32 mask = MEDAL_CRIT_ALL;

    if (stats->time_frames > req->time_frames) {
        mask = MEDAL_CRIT_ALL & ~MEDAL_CRIT_TIME;
    }
    if (stats->score < req->score) {
        mask &= (0xFF & ~MEDAL_CRIT_ENEMIES);
    }
    if (acc < req->acc) {
        mask &= (0xFF & ~MEDAL_CRIT_ACCURACY);
    }
    if (stats->friendlies < req->friendlies) {
        mask &= (0xFF & ~MEDAL_CRIT_FRIENDLIES);
    }
    if (stats->bonuses < req->bonuses) {
        mask &= (0xFF & ~MEDAL_CRIT_BONUSES);
    }
    if (stats->lives < req->lives) {
        mask &= (0xFF & ~MEDAL_CRIT_LIVES);
    }
    return mask;
}

u8 medal_calc_accuracy_pct(MedalAccuracyStats *stats) {
    u8 pct;

    if (stats->denom != 0) {
        pct = (stats->num * 100) / stats->denom;
        if (pct > 100) {
            pct = 100;
        }
    } else {
        pct = 0;
    }
    return pct;
}

u32 medal_calc_rank_from_levels(u8 *level_medals) {
    u8 platinum_count = 0;
    u8 sum = 0;
    u8 i = 0;

    do {
        if (level_medals[i] != MEDAL_NONE) {
            sum += 1 << (level_medals[i] - 1);
            if (level_medals[i] == MEDAL_PLATINUM) {
                platinum_count++;
            }
        }
        i++;
    } while (i < 0x14);
    sum = (sum * 0xB) / 72;
    if (sum >= 0xC) {
        sum = 0xB;
    }
    if (platinum_count == 0x12) {
        sum = 0xC;
    }
    return sum;
}

u32 medal_calc_rank_from_counts(u8 *tier_counts) {
    u8 i = 0;
    u8 sum = 0;

    do {
        sum += tier_counts[i] << i;
        i++;
    } while (i < 4);
    sum = (sum * 0xB) / 72;
    if (sum >= 0xC) {
        sum = 0xB;
    }
    if (tier_counts[3] == 0x12) {
        sum = 0xC;
    }
    return sum;
}

s32 medal_has_min_tier_up_to(u8 min_tier, u8 max_level, u8 *level_medals) {
    u8 i;

    for (i = 1; i <= max_level; i++) {
        if (i != 0xC && level_medals[i] < min_tier) {
            return 0;
        }
    }
    return 1;
}
