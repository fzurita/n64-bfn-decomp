#ifndef BFN_OVL_ENUMS_H
#define BFN_OVL_ENUMS_H

/*
 * Canonical game-wide enums for BFN64 (NNAE, N64).
 *
 * NOTE for GCC 2.95.1 byte-matching:
 * Keep underlying struct fields / local variables at their exact storage types
 * (u8, u16, s32, etc.) and use these enum constants in switch/case, comparisons,
 * and assignments so code generation remains 100% byte-identical.
 */

#include "actor_messages.h"

#include "craft_types.h"

#include "level_ids.h"

#include "level_obj_types.h"

/* Entity group container record type (20-member scriptable object group) */
enum {
    LEVEL_OBJ_ENTITY_GROUP = 0x1A
};

#include "n64_pad.h"

/* Mission medal tiers (1..4) */
typedef enum MedalTier {
    MEDAL_NONE     = 0,
    MEDAL_BRONZE   = 1,
    MEDAL_SILVER   = 2,
    MEDAL_GOLD     = 3,
    MEDAL_PLATINUM = 4
} MedalTier;

/* Medal evaluation bitmask flags (6 criteria -> 0x3F = all met) */
typedef enum MedalCriteriaBits {
    MEDAL_CRIT_TIME       = 0x01,
    MEDAL_CRIT_ENEMIES    = 0x02,
    MEDAL_CRIT_ACCURACY   = 0x04,
    MEDAL_CRIT_FRIENDLIES = 0x08,
    MEDAL_CRIT_BONUSES    = 0x10,
    MEDAL_CRIT_LIVES      = 0x20,
    MEDAL_CRIT_ALL        = 0x3F
} MedalCriteriaBits;

/* Controller button & virtual stick bitmasks returned by input_pressed_buttons() */
typedef enum PadButtonMask {
    PAD_BTN_C_RIGHT    = 0x000001,
    PAD_BTN_C_LEFT     = 0x000002,
    PAD_BTN_C_DOWN     = 0x000004,
    PAD_BTN_C_UP       = 0x000008,
    PAD_BTN_R          = 0x000010,
    PAD_BTN_L          = 0x000020,
    PAD_BTN_D_RIGHT    = 0x000100,
    PAD_BTN_D_LEFT     = 0x000200,
    PAD_BTN_D_DOWN     = 0x000400,
    PAD_BTN_D_UP       = 0x000800,
    PAD_BTN_START      = 0x001000,
    PAD_BTN_Z          = 0x002000,
    PAD_BTN_B          = 0x004000,
    PAD_BTN_A          = 0x008000,
    PAD_STICK_DOWN     = F5_STICK_DOWN,
    PAD_STICK_UP       = F5_STICK_UP,
    PAD_STICK_RIGHT    = F5_STICK_RIGHT,
    PAD_STICK_LEFT     = F5_STICK_LEFT,
    PAD_DIR_UP_ANY     = F5_PAD_UP_ANY,
    PAD_DIR_DOWN_ANY   = F5_PAD_DOWN_ANY,
    PAD_DIR_LEFT_ANY   = F5_PAD_LEFT_ANY,
    PAD_DIR_RIGHT_ANY  = F5_PAD_RIGHT_ANY
} PadButtonMask;

/* Global mission state bitflags in g_mission_flags */
typedef enum MissionFlagBits {
    MISSION_FLAG_PAUSED          = 0x00000001,
    MISSION_FLAG_SLOWMO_HOLD     = 0x00000002,
    MISSION_FLAG_OBJ_ACTIVE      = 0x00000100,
    MISSION_FLAG_HUD_HIDDEN      = 0x00000200,
    MISSION_FLAG_HANGAR_ACTIVE   = 0x00001000,
    MISSION_FLAG_HANGAR_INTERIOR = 0x00002000,
    MISSION_FLAG_FAILED          = 0x00004000,
    MISSION_FLAG_SUCCEEDED       = 0x00008000,
    MISSION_FLAG_END_TRIGGERED   = 0x00010000,
    MISSION_FLAG_SKIP_BRIEFING   = 0x00020000,
    MISSION_FLAG_BONUS_MODE      = 0x00040000
} MissionFlagBits;

/* Pause / cutscene transition request bitflags in g_pause_request_flags */
typedef enum PauseRequestFlags {
    PAUSE_REQ_EXIT           = 0x00000020,
    PAUSE_REQ_CUTSCENE_START = 0x00000040,
    PAUSE_REQ_CUTSCENE_END   = 0x00000080
} PauseRequestFlags;

/* Player options & cheat/unlock bitflags in g_game_ctx.opt_flags.w */
typedef enum GameOptFlags {
    GAME_OPT_MONO_AUDIO                   = 0x00000001,
    GAME_OPT_DEFAULT_MASK                 = 0x0000003E,
    GAME_OPT_CHEAT_ART_GALLERY            = 0x00000040,
    GAME_OPT_CHEAT_CONCERT_HALL           = 0x00000080,
    GAME_OPT_UNLOCK_ALL_LEVELS            = 0x00000100,
    GAME_OPT_UNLOCK_BONUS_1               = 0x00000200,
    GAME_OPT_UNLOCK_BONUS_2               = 0x00000400,
    GAME_OPT_UNLOCK_BONUS_3               = 0x00000800,
    GAME_OPT_CHEAT_PINK_SHIPS             = 0x00001000,
    GAME_OPT_CHEAT_UNLOCK_ALL_CRAFT       = 0x00002000,
    GAME_OPT_CHEAT_INFINITE_LIVES         = 0x00004000,
    GAME_OPT_CHEAT_DOUBLE_WEAPONS         = 0x00008000,
    GAME_OPT_CHEAT_EXPERT_MODE            = 0x00010000,
    GAME_OPT_CHEAT_CREDITS                = 0x00020000,
    GAME_OPT_CHEAT_DEV_COMMENTARY         = 0x00040000,
    GAME_OPT_CHEAT_SECRET_CAR             = 0x00080000,
    GAME_OPT_CHEAT_RAPID_FIRE             = 0x00100000,
    GAME_OPT_CHEAT_ADV_BOMBS              = 0x00200000,
    GAME_OPT_CHEAT_ADV_BLASTERS           = 0x00400000,
    GAME_OPT_CHEAT_HOMING_MISSILES        = 0x00800000,
    GAME_OPT_CHEAT_CLUSTER_MISSILES       = 0x01000000,
    GAME_OPT_CHEAT_ADV_MISSILES           = 0x02000000,
    GAME_OPT_CHEAT_JUKEBOX                = 0x04000000,
    GAME_OPT_CHEAT_UNLOCK_AAT_TANK        = 0x08000000,
    GAME_OPT_CHEAT_UNLOCK_SITH_INFILTRATOR = 0x10000000,
    GAME_OPT_CHEAT_UNLOCK_SWAMP_SPEEDER   = 0x20000000,
    GAME_OPT_CHEAT_ONE_HIT_KILLS          = 0x40000000
} GameOptFlags;
#define GAME_OPT_CHEAT_ADV_SHIELDS 0x80000000U

/* Camera view mode values in g_camera_mode / camera_init_mode() */
typedef enum CameraMode {
    CAM_MODE_FREE        = 0,
    CAM_MODE_CHASE       = 1,
    CAM_MODE_CHASE_CLOSE = 2,
    CAM_MODE_CHASE_FAR   = 3,
    CAM_MODE_TOPDOWN     = 4,
    CAM_MODE_COCKPIT     = 5,
    CAM_MODE_COCKPIT_ALT = 6,
    CAM_MODE_TURRET      = 7,
    CAM_MODE_ORBIT       = 8,
    CAM_MODE_CUTSCENE    = 9,
    CAM_MODE_ALT_CHASE   = 10,
    CAM_MODE_DEATH_ORBIT = 11,
    CAM_MODE_FLYBY       = 12
} CameraMode;

/* Player secondary weapon IDs (k_craft_secondary_weapons / hud_target / hud_craft_overlay) */
typedef enum SecondaryWeaponType {
    SEC_WPN_STAP_CHARGE    = 1,
    SEC_WPN_TORPEDO        = 2,
    SEC_WPN_SEEKER_TORPEDO = 3,
    SEC_WPN_BOMB           = 4,
    SEC_WPN_MISSILE        = 5,
    SEC_WPN_ION_PULSE      = 7,
    SEC_WPN_SEEKER_MISSILE = 8,
    SEC_WPN_ION_HOMING     = 9,
    SEC_WPN_CLUSTER_BOMB   = 10
} SecondaryWeaponType;

/* AI faction IDs returned by ai_get_faction() / actor_get_faction() */
typedef enum AiFaction {
    AI_FACTION_ALLY    = 0,
    AI_FACTION_ENEMY   = 1,
    AI_FACTION_NEUTRAL = 2
} AiFaction;

/* Ground/terrain surface material types */
typedef enum SurfaceType {
    SURFACE_TERRAIN = 1,
    SURFACE_ROCK    = 2,
    SURFACE_WATER   = 3,
    SURFACE_METAL   = 4
} SurfaceType;

/* HOB DAG node transform flag bits & combinations */
typedef enum HobXformFlags {
    HOB_XFORM_PIVOT       = 1,
    HOB_XFORM_SCALE       = 2,
    HOB_XFORM_ROT         = 4,
    HOB_XFORM_TRANS       = 8,
    HOB_XFORM_TRANS_PIVOT = 9
} HobXformFlags;

/* Weapon projectile types passed to weapon_fire_projectile() / weapon_get_base_damage() */
typedef enum ProjectileType {
    PROJ_LASER_PLAYER_0     = 0,
    PROJ_LASER_PLAYER_1     = 1,
    PROJ_LASER_ENEMY_0      = 2,
    PROJ_LASER_ENEMY_1      = 3,
    PROJ_LASER_ALT_0        = 4,
    PROJ_LASER_ALT_1        = 5,
    PROJ_LASER_SCRIPT       = 6,
    PROJ_PROTON_BOMB        = 7,
    PROJ_ENEMY_BOMB         = 8,
    PROJ_PROTON_TORPEDO     = 9,
    PROJ_ENEMY_MISSILE      = 10,
    PROJ_CONCUSSION_MISSILE = 11,
    PROJ_ION_TORPEDO        = 12,
    PROJ_CLUSTER_BOMB       = 13
} ProjectileType;

/* Custom commands sent to missile/bomb actors via ACTOR_MSG_CUSTOM_CMD */
typedef enum ProjectileCmd {
    PROJ_CMD_SET_HOMING           = 0,
    PROJ_CMD_SCALE_DAMAGE         = 1,
    PROJ_CMD_SET_SPEED_AND_DAMAGE = 3,
    PROJ_CMD_SET_ARM_DELAY        = 4,
    PROJ_CMD_MARK_SUBMUNITION     = 5,
    PROJ_CMD_SET_BLAST_RADIUS     = 6
} ProjectileCmd;

/* Cardinal 3D axis indices (positive and negative) */
typedef enum Axis3D {
    AXIS_X     = 0,
    AXIS_Y     = 1,
    AXIS_Z     = 2,
    AXIS_NEG_X = 3,
    AXIS_NEG_Y = 4,
    AXIS_NEG_Z = 5
} Axis3D;

#endif /* BFN_OVL_ENUMS_H */
