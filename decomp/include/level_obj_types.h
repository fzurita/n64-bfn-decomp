#ifndef BFN_LEVEL_OBJ_TYPES_H
#define BFN_LEVEL_OBJ_TYPES_H

/* Level object record type IDs (first u16 of level object definitions). */
typedef enum LevelObjType {
    LEVEL_OBJ_PLAYER_SPAWN        = 0x03,
    LEVEL_OBJ_DESTRUCTIBLE        = 0x08,
    LEVEL_OBJ_DROID_FIGHTER       = 0x09,
    LEVEL_OBJ_DROID_BOMBER        = 0x0A,
    LEVEL_OBJ_MISSION_OBJ         = 0x0B,
    LEVEL_OBJ_TRIGGER_SPHERE      = 0x0C,
    LEVEL_OBJ_TRIGGER_BOX         = 0x0D,
    LEVEL_OBJ_TRIGGER_CYLINDER    = 0x0E,
    LEVEL_OBJ_TRIGGER_CAPSULE     = 0x0F,
    LEVEL_OBJ_BDROID              = 0x14,
    LEVEL_OBJ_WINDMILL            = 0x15,
    LEVEL_OBJ_DROIDEKA            = 0x16,
    LEVEL_OBJ_HUD_SCRIPT          = 0x17,
    LEVEL_OBJ_STAP                = 0x18,
    LEVEL_OBJ_AAT                 = 0x19,
    LEVEL_OBJ_MISSION_OBJ_ALT     = 0x1B,
    LEVEL_OBJ_SPAWNER             = 0x1C,
    LEVEL_OBJ_TURRET_LASER        = 0x1E,
    LEVEL_OBJ_TURRET_LASER_WALL   = 0x1F,
    LEVEL_OBJ_TURRET_LASER_SPACE  = 0x20,
    LEVEL_OBJ_TURRET_MISSILE      = 0x21,
    LEVEL_OBJ_TURRET_MISSILE_WALL = 0x22,
    LEVEL_OBJ_MINE                = 0x24,
    LEVEL_OBJ_CROWD_PERSON        = 0x25,
    LEVEL_OBJ_DSPHERE             = 0x27,
    LEVEL_OBJ_POWERUP             = 0x28,
    LEVEL_OBJ_CONTROL_CORE        = 0x29,
    LEVEL_OBJ_STATIC_CONTROL_CORE = 0x2A,
    LEVEL_OBJ_TURRET_QUAD_LASER   = 0x2B,
    LEVEL_OBJ_AI_CRAFT            = 0x2C,
    LEVEL_OBJ_SMUGGLER_FIGHTER    = 0x2F,
    LEVEL_OBJ_BANNER              = 0x30,
    LEVEL_OBJ_EXPLO_TRIGGER       = 0x32,
    LEVEL_OBJ_COMM_TOWER          = 0x33,
    LEVEL_OBJ_DEBRIS_TRIGGER      = 0x34
} LevelObjType;

#endif /* BFN_LEVEL_OBJ_TYPES_H */
