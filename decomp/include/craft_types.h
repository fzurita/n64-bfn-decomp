#ifndef BFN_CRAFT_TYPES_H
#define BFN_CRAFT_TYPES_H

/* Player craft IDs are 1-based in k_player_craft_model_names. */
typedef enum CraftType {
    CRAFT_NONE                 = 0,
    CRAFT_STAP                 = 1,
    CRAFT_GIAN_SPEEDER         = 2,
    CRAFT_FLASH_SPEEDER        = 3,
    CRAFT_N1_STARFIGHTER       = 4,
    CRAFT_TF_GUNBOAT           = 5,
    CRAFT_POLICE_CRUISER       = 6,
    CRAFT_NABOO_BOMBER         = 7,
    CRAFT_AAT_TANK             = 8,
    CRAFT_SWAMP_SPEEDER        = 9,
    CRAFT_ROYAL_STARFIGHTER    = 10,
    CRAFT_SITH_INFILTRATOR     = 11,
    CRAFT_RCAR                 = 12,
    CRAFT_RCAR_CND             = 13,
    CRAFT_SITH_INFILTRATOR_ALT = CRAFT_SITH_INFILTRATOR
} CraftType;

/* AI craft kinds are 0-based in k_craft_model_names and are not player IDs. */
typedef enum AiCraftKind {
    AI_CRAFT_STAP               = 0,
    AI_CRAFT_GIAN_SPEEDER       = 1,
    AI_CRAFT_FLASH_SPEEDER      = 2,
    AI_CRAFT_N1_STARFIGHTER     = 3,
    AI_CRAFT_TF_GUNBOAT         = 4,
    AI_CRAFT_POLICE_CRUISER     = 5,
    AI_CRAFT_NABOO_BOMBER       = 6,
    AI_CRAFT_AAT_TANK           = 7,
    AI_CRAFT_SWAMP_SPEEDER      = 8,
    AI_CRAFT_SITH_INFILTRATOR   = 9,
    AI_CRAFT_SITH_INFILTRATOR_ALT = 10
} AiCraftKind;

#endif /* BFN_CRAFT_TYPES_H */
