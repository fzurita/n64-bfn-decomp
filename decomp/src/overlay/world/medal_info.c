/* Merged Pure-C TU: overlay/world/medal_info (8 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "ovl_enums.h"
#include "bfn_engine_structs.h"

typedef struct {
    /* 0x00 */ f32 time_sec;
    /* 0x04 */ u16 enemies;
    /* 0x06 */ u16 accuracy;
    /* 0x08 */ u16 friendlies;
    /* 0x0A */ u16 bonuses;
    /* 0x0C */ u32 lives;
} MedalReq;

typedef struct {
    /* 0x00 */ u32 time_frames;
    /* 0x04 */ u16 enemies;
    /* 0x06 */ u8 accuracy;
    /* 0x07 */ u8 friendlies;
    /* 0x08 */ u8 bonuses;
    /* 0x09 */ u8 lives;
} MedalThresh;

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

extern s32 k_str_medal_info;

extern void *asset_load_file();
u8 medal_calc_accuracy_pct(BfnMissionOutcome *stats);

extern u8 g_medal_cur_thresh[];
extern F5_PTR_CELL(u8) g_medal_req_table;

static inline void load_thresh(u8 level, u8 medal) {

#ifdef PC_PORT
    /* PC_PORT: medal_info in ROM is 0x4C0 bytes (76 entries = 19 levels x 4 tiers).
     * N64 RDRAM tolerates out-of-range reads (e.g. level 19 / LEVEL_SPECIAL_DARK)
     * into adjacent heap bytes, whereas host bounds/unmapped pages risk UB or crash. */
    s32 idx = (s32)level * 4 + (s32)medal - 1;
    if (F5_PTR_GET(g_medal_req_table, void) == 0 || idx < 0 || idx >= 76) {
        ((MedalThresh *)g_medal_cur_thresh)->time_frames = 0;
        ((MedalThresh *)g_medal_cur_thresh)->enemies = 0;
        ((MedalThresh *)g_medal_cur_thresh)->accuracy = 0;
        ((MedalThresh *)g_medal_cur_thresh)->friendlies = 0;
        ((MedalThresh *)g_medal_cur_thresh)->bonuses = 0;
        ((MedalThresh *)g_medal_cur_thresh)->lives = 0;
        return;
    }
#endif
    MedalReq *req = &((MedalReq *)F5_PTR_GET(g_medal_req_table, void))[level * 4 + medal - 1];
    ((MedalThresh *)g_medal_cur_thresh)->time_frames = (u32)(req->time_sec * 60.0f);
    ((MedalThresh *)g_medal_cur_thresh)->enemies = req->enemies;
    ((MedalThresh *)g_medal_cur_thresh)->accuracy = req->accuracy;
    ((MedalThresh *)g_medal_cur_thresh)->friendlies = req->friendlies;
    ((MedalThresh *)g_medal_cur_thresh)->bonuses = req->bonuses;
    ((MedalThresh *)g_medal_cur_thresh)->lives = req->lives;
}

u8 medal_eval_level_tier(u8 level, BfnMissionOutcome *stats) {

    s32 medal;

    for (medal = MEDAL_PLATINUM; medal > MEDAL_NONE; medal--) {
        u8 acc;
        u8 mask;

        load_thresh(level, medal);
        acc = medal_calc_accuracy_pct(stats);
        mask = MEDAL_CRIT_ALL;
        if (stats->time > ((MedalThresh *)g_medal_cur_thresh)->time_frames) {
            mask &= ~MEDAL_CRIT_TIME;
        }
        if (stats->kills < ((MedalThresh *)g_medal_cur_thresh)->enemies) {
            mask &= ~MEDAL_CRIT_ENEMIES;
        }
        if (acc < ((MedalThresh *)g_medal_cur_thresh)->accuracy) {
            mask &= ~MEDAL_CRIT_ACCURACY;
        }
        if (stats->accuracy < ((MedalThresh *)g_medal_cur_thresh)->friendlies) {
            mask &= ~MEDAL_CRIT_FRIENDLIES;
        }
        if (stats->bonus < ((MedalThresh *)g_medal_cur_thresh)->bonuses) {
            mask &= ~MEDAL_CRIT_BONUSES;
        }
        if (stats->lives_remaining < ((MedalThresh *)g_medal_cur_thresh)->lives) {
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
    MedalReq *req = &((MedalReq *)F5_PTR_GET(g_medal_req_table, void))[level * 4 + medal - 1];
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

u32 medal_eval_criteria_mask(MedalThresh *req, BfnMissionOutcome *stats) {
    u32 acc = medal_calc_accuracy_pct(stats);
    u32 mask = MEDAL_CRIT_ALL;

    if (stats->time > req->time_frames) {
        mask = MEDAL_CRIT_ALL & ~MEDAL_CRIT_TIME;
    }
    if (stats->kills < req->enemies) {
        mask &= (0xFF & ~MEDAL_CRIT_ENEMIES);
    }
    if (acc < req->accuracy) {
        mask &= (0xFF & ~MEDAL_CRIT_ACCURACY);
    }
    if (stats->accuracy < req->friendlies) {
        mask &= (0xFF & ~MEDAL_CRIT_FRIENDLIES);
    }
    if (stats->bonus < req->bonuses) {
        mask &= (0xFF & ~MEDAL_CRIT_BONUSES);
    }
    if (stats->lives_remaining < req->lives) {
        mask &= (0xFF & ~MEDAL_CRIT_LIVES);
    }
    return mask;
}

u8 medal_calc_accuracy_pct(BfnMissionOutcome *stats) {
    u8 pct;

    if (stats->shots_fired != 0) {
        pct = ((u32)stats->shots_hit * 100U) / (u32)stats->shots_fired;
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
