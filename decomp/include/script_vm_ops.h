#ifndef BFN_SCRIPT_VM_OPS_H
#define BFN_SCRIPT_VM_OPS_H

/* Script VM condition opcodes (ScriptCmd.op in rule conditions) */
typedef enum ScriptCondOp {
    SCRIPT_COND_RANDOM_CHANCE  = 1,
    SCRIPT_COND_PLAYER_LIVES   = 2,
    SCRIPT_COND_TARGET_IN_SET  = 3,
    SCRIPT_COND_PLAYER_CRAFT   = 4,
    SCRIPT_COND_ENTITY_HP_PCT  = 5,
    SCRIPT_COND_ENTITY_FACING  = 6,
    SCRIPT_COND_LOGICAL_OR     = 7,
    SCRIPT_COND_TIMER_EXPIRED  = 8,
    SCRIPT_COND_VAR_COMPARE    = 9,
    SCRIPT_COND_FLAG_OR_DIFF   = 10
} ScriptCondOp;

/* Script VM variable comparison operators (SCRIPT_COND_VAR_COMPARE) */
typedef enum ScriptCmpOp {
    SCRIPT_CMP_EQ = 0,
    SCRIPT_CMP_NE = 1,
    SCRIPT_CMP_LT = 2,
    SCRIPT_CMP_LE = 3,
    SCRIPT_CMP_GT = 4,
    SCRIPT_CMP_GE = 5
} ScriptCmpOp;

/* Script VM action opcodes (ScriptCmd.op in rule actions & actor_script_cmd_dispatch) */
typedef enum ScriptActionOp {
    SCRIPT_ACT_HIDE_DCS_SKY_OBJ    = 0x00,
    SCRIPT_ACT_CUTSCENE_WHITELIST  = 0x01,
    SCRIPT_ACT_LOGO_PASS_DISABLE   = 0x02,
    SCRIPT_ACT_LOGO_PASS_ENABLE    = 0x03,
    SCRIPT_ACT_SKY_FADE            = 0x04,
    SCRIPT_ACT_LEVEL_START         = 0x05,
    SCRIPT_ACT_CUTSCENE_LOCK       = 0x06,
    SCRIPT_ACT_SPAWN_FX            = 0x07,
    SCRIPT_ACT_WORLD_SHIFT_RESET   = 0x08,
    SCRIPT_ACT_WORLD_SHIFT_SET     = 0x09,
    SCRIPT_ACT_SET_SPLINE_TIME     = 0x0A,
    SCRIPT_ACT_SET_VISIBLE         = 0x0B,
    SCRIPT_ACT_CUTSCENE_QUEUE      = 0x0C,
    SCRIPT_ACT_CUTSCENE_START      = 0x0D,
    SCRIPT_ACT_SET_FOG             = 0x0E,
    SCRIPT_ACT_SET_PATH            = 0x0F,
    SCRIPT_ACT_SET_HOVER_HEIGHT    = 0x10,
    SCRIPT_ACT_SET_PATH_SPEED      = 0x11,
    SCRIPT_ACT_PLAY_SFX            = 0x12,
    SCRIPT_ACT_MUSIC_STINGER       = 0x13,
    SCRIPT_ACT_MUSIC_LEAVE_ZONE    = 0x14,
    SCRIPT_ACT_MUSIC_ENTER_ZONE    = 0x15,
    SCRIPT_ACT_MUSIC_PLAY_BASE     = 0x16,
    SCRIPT_ACT_PLAY_SPEECH         = 0x17,
    SCRIPT_ACT_SPEECH_POOL_ADD     = 0x19,
    SCRIPT_ACT_MARK_OBJ_TARGET     = 0x1A,
    SCRIPT_ACT_SET_OBJECTIVE_BIT   = 0x1B,
    SCRIPT_ACT_HUD_CRAFT_TRIGGER   = 0x1C,
    SCRIPT_ACT_SET_FAIL_REASON     = 0x1D,
    SCRIPT_ACT_LEVEL_EXIT          = 0x1E,
    SCRIPT_ACT_ACTOR_SHOT_LIMIT    = 0x1F,
    SCRIPT_ACT_FORCE_FIRE          = 0x20,
    SCRIPT_ACT_SET_FORCED_TARGET   = 0x21,
    SCRIPT_ACT_TRIGGER_SPAWNER     = 0x22,
    SCRIPT_ACT_SET_SEARCH_RADIUS   = 0x23,
    SCRIPT_ACT_SET_FACTION         = 0x24,
    SCRIPT_ACT_REACTIVATE_OBJ      = 0x25,
    SCRIPT_ACT_DEACTIVATE_OBJ      = 0x26,
    SCRIPT_ACT_MODIFY_HP           = 0x27,
    SCRIPT_ACT_SET_ALERT_STATE     = 0x28,
    SCRIPT_ACT_SET_PATROL_MODE     = 0x29,
    SCRIPT_ACT_SET_FOCUS_ENTITY    = 0x2A,
    SCRIPT_ACT_SET_ION_DRAIN       = 0x2B,
    SCRIPT_ACT_WARP_PLAYER_CRAFT   = 0x2C,
    SCRIPT_ACT_KEEP_RULE_ACTIVE    = 0x2F,
    SCRIPT_ACT_TIMER_CLEAR         = 0x30,
    SCRIPT_ACT_TIMER_START         = 0x31,
    SCRIPT_ACT_VAR_SET             = 0x32,
    SCRIPT_ACT_VAR_ADD_SUB         = 0x33,
    SCRIPT_ACT_FLAG_SET            = 0x34
} ScriptActionOp;

/* Droid patrol / behavior modes passed by SCRIPT_ACT_SET_PATROL_MODE */
typedef enum ScriptPatrolMode {
    SCRIPT_PATROL_IDLE   = 0,
    SCRIPT_PATROL_MARCH  = 1,
    SCRIPT_PATROL_COMBAT = 2
} ScriptPatrolMode;

/* Script FX trigger types (SCRIPT_ACT_SPAWN_FX -> script_fx_trigger 0..2) */
typedef enum ScriptFxTriggerType {
    SCRIPT_FX_SPAWN_DEBRIS_SHOWER  = 4,
    SCRIPT_FX_SPAWN_FIREWORK_BLAST = 5,
    SCRIPT_FX_SPAWN_SHOCK_SEQUENCE = 6
} ScriptFxTriggerType;

/* Script looping SFX commands (SCRIPT_ACT_PLAY_SFX) */
typedef enum ScriptLoopSfxCmd {
    SCRIPT_LOOP_SFX_START_A = 2,
    SCRIPT_LOOP_SFX_STOP_A  = 3,
    SCRIPT_LOOP_SFX_START_B = 7,
    SCRIPT_LOOP_SFX_STOP_B  = 8
} ScriptLoopSfxCmd;

/* Boot/title overlay pass indices (SCRIPT_ACT_LOGO_PASS_*) */
typedef enum ScriptLogoPass {
    SCRIPT_LOGO_PASS_NINTENDO = 0,
    SCRIPT_LOGO_PASS_FACTOR5  = 1
} ScriptLogoPass;

/* AI weapon aim result returned by ai_aim_weapon_at_target() */
typedef enum AiAimResult {
    AI_AIM_LOST_TARGET = 0,
    AI_AIM_READY_FIRE  = 1,
    AI_AIM_NEED_TURN   = 3
} AiAimResult;

#endif /* BFN_SCRIPT_VM_OPS_H */
