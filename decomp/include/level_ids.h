#ifndef BFN_LEVEL_IDS_H
#define BFN_LEVEL_IDS_H

/* Level IDs stored in g_current_level_id (1-based; index into k_level_configs = id - 1). */
typedef enum BFNLevelId {
    LEVEL_ESCAPE_FROM_THEED      = 1,  /* indoor PVS, Flash Speeder */
    LEVEL_NEMOIDIAN_PLUNDER      = 2,  /* outdoor, STAP */
    LEVEL_NABOO_BAYOU            = 3,  /* outdoor, Police Cruiser */
    LEVEL_SMUGGLER_ALLIANCE      = 4,  /* outdoor, Flash Speeder */
    LEVEL_HUTTS_RETREAT          = 5,  /* outdoor, Flash Speeder */
    LEVEL_DISRUPTION_OF_COMM_4   = 6,  /* space, N-1 Starfighter */
    LEVEL_GLACIAL_GRAVE          = 7,  /* outdoor, N-1 Starfighter */
    LEVEL_ANDREVEA_RIVER         = 8,  /* outdoor, TF Gunboat */
    LEVEL_SANCTUARY              = 9,  /* outdoor, TF Gunboat */
    LEVEL_SEARCH_FOR_KAEL        = 10, /* outdoor, Flash Speeder */
    LEVEL_BORVO_THE_HUTT         = 11, /* outdoor, N-1 Starfighter */
    LEVEL_LIBERATION_OF_CAMP_4   = 12, /* outdoor, N-1 Starfighter (part 1 -> 13) */
    LEVEL_QUEENS_GAMBIT          = 13, /* outdoor, Heavy STAP (part 2) */
    LEVEL_PANAKAS_DIVERSION      = 14, /* outdoor, Gian Speeder */
    LEVEL_BATTLE_FOR_NABOO_THEED = 15, /* indoor PVS, Gian Speeder */
    LEVEL_DROID_CONTROL_SHIP     = 16, /* space, N-1 Starfighter */
    LEVEL_BONUS_1                = 17, /* bonus mission 1, N-1 Starfighter */
    LEVEL_BONUS_2                = 18, /* bonus mission 2 (indoor PVS), N-1 Starfighter */
    LEVEL_BONUS_3_SITH           = 19, /* bonus mission 3, Sith Infiltrator */
    LEVEL_SPECIAL_DARK           = 20, /* 0x14: black-sky special level */
    LEVEL_ATTRACT_THEED          = 21, /* 0x15: indoor PVS attract/intro */
    LEVEL_FRONTEND_HANGAR        = 22, /* 0x16: hangar/craft viewer */
    LEVEL_FRONTEND_MENU          = 23  /* 0x17: main frontend menu */
} BFNLevelId;

#endif /* BFN_LEVEL_IDS_H */
