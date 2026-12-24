#include "types.h"
#include "ovl_enums.h"
#include "script_vm_ops.h"

typedef struct {
    u8 cmd;             /* 0x00 */
    u8 pad_01[3];
    union {
        u8 u8_val;
        u16 u16_val;
        f32 f32_val;
    } value;            /* 0x04 */
    f32 accel_time;     /* 0x08 */
    u8 is_absolute;     /* 0x0C */
} ActorScriptCmd;

typedef struct {
    u8 cmd;             /* 0x00 */
    u8 pad_01[3];
    u16 target_id;      /* 0x04 */
    u8 clear_target;    /* 0x06 */
} ActorTargetScriptCmd;

typedef struct {
    u8 pad_00[0x08];
    u32 flags;          /* 0x08 */
    u8 pad_0C[0x70];
    s32 path_ptr;       /* 0x7C */
    f32 max_speed;      /* 0x80 */
    u8 pad_84[0x12A];
    u8 ai_mode;         /* 0x1AE */
} ActorUnitSub;

typedef struct {
    u8 pad_00[0x10];
    F5_PTR_CELL(ActorUnitSub) sub;  /* 0x10 */
} ActorTaskEntry;

typedef struct {
    u8 msg_type;        /* 0x00 */
    u8 msg_subtype;     /* 0x01 */
    u8 pad_02[2];
    F5_PTR_CELL(void) cmd_ptr;      /* 0x04 */
    u8 pad_08[0x38];
} ActorScriptMsg;       /* sizeof == 0x40 */

extern void actor_list_add(s32, ActorTaskEntry *);
extern s32 actor_list_remove(s32, ActorTaskEntry *);
extern void actor_send_msg(s32, s32, ActorScriptMsg *);
extern void actor_destroy(s32);
extern ActorTaskEntry *actor_get_entry(s32);
extern void ai_set_faction(ActorUnitSub *, s32);
extern void ai_set_forced_target(ActorUnitSub *, s32, s32);
extern void ai_update_weapon(ActorUnitSub *, f32, f32, s32);
extern void ai_set_alert_state(ActorUnitSub *, s32);
extern void ai_path_set_speed(ActorUnitSub *, f32, f32, s32);
extern void ai_path_set_hover_height(ActorUnitSub *, f32);
extern u32 level_obj_get_by_index(u16);

extern s32 g_entity_type_lists[];
extern u8 g_is_indoor_sector_level;
extern u8 k_faction_swap_list_pairs[];

void actor_script_cmd_dispatch(s32 actor_handle, ActorScriptCmd *command) {
    ActorScriptMsg msg;
    ActorTaskEntry *actor_entry;
    ActorUnitSub *unit_sub;
    f32 scaled_val;

    F5_PTR_SET(msg.cmd_ptr, void, command);

    switch (command->cmd) {
        case SCRIPT_ACT_SET_PATROL_MODE:
            msg.msg_type = 0;
            switch (command->value.u8_val) {
                case SCRIPT_PATROL_IDLE:
                    msg.msg_subtype = 0;
                    actor_send_msg(actor_handle, ACTOR_MSG_SCRIPT_CMD, &msg);
                    break;
                case SCRIPT_PATROL_MARCH:
                    msg.msg_subtype = command->value.u8_val;
                    actor_send_msg(actor_handle, ACTOR_MSG_SCRIPT_CMD, &msg);
                    break;
                case SCRIPT_PATROL_COMBAT:
                    msg.msg_subtype = command->value.u8_val;
                    actor_send_msg(actor_handle, ACTOR_MSG_SCRIPT_CMD, &msg);
                    break;
            }
            break;

        case SCRIPT_ACT_SET_ALERT_STATE:
            actor_entry = actor_get_entry(actor_handle);
            if (actor_entry != NULL) {
                unit_sub = F5_PTR_GET(actor_entry->sub, ActorUnitSub);
                if (unit_sub != NULL) {
                    ai_set_alert_state(unit_sub, command->value.u8_val);
                }
            }
            break;

        case SCRIPT_ACT_DEACTIVATE_OBJ:
            actor_entry = actor_get_entry(actor_handle);
            if (actor_entry != NULL) {
                if (F5_PTR_GET(actor_entry->sub, ActorUnitSub) != NULL) {
                    F5_PTR_GET(actor_entry->sub, ActorUnitSub)->flags &= ~2;
                }
                actor_destroy(actor_handle);
            }
            break;

        case SCRIPT_ACT_SET_FORCED_TARGET:
            actor_entry = actor_get_entry(actor_handle);
            if (actor_entry != NULL) {
                unit_sub = F5_PTR_GET(actor_entry->sub, ActorUnitSub);
                if (unit_sub != NULL) {
                    ActorTargetScriptCmd *target_cmd = (ActorTargetScriptCmd *)command;
                    if (target_cmd->clear_target != 0) {
                        ai_set_forced_target(unit_sub, -1, 0);
                    } else {
                        ai_set_forced_target(unit_sub, target_cmd->target_id, 0);
                    }
                }
            }
            break;

        case SCRIPT_ACT_SET_FACTION:
            actor_entry = actor_get_entry(actor_handle);
            if (actor_entry != NULL) {
                s32 i = 0;
                while (k_faction_swap_list_pairs[i] != 0xFF) {
                    if (actor_list_remove(g_entity_type_lists[k_faction_swap_list_pairs[i]], actor_entry) != 0) {
                        actor_list_add(g_entity_type_lists[k_faction_swap_list_pairs[i + 1]], actor_entry);
                        break;
                    }
                    if (actor_list_remove(g_entity_type_lists[k_faction_swap_list_pairs[i + 1]], actor_entry) != 0) {
                        actor_list_add(g_entity_type_lists[k_faction_swap_list_pairs[i]], actor_entry);
                        break;
                    }
                    i += 2;
                }
                if (k_faction_swap_list_pairs[i] != 0xFF) {
                    if (actor_list_remove(g_entity_type_lists[18], actor_entry) != 0 ||
                        actor_list_remove(g_entity_type_lists[19], actor_entry) != 0 ||
                        actor_list_remove(g_entity_type_lists[20], actor_entry) != 0) {
                        switch (command->value.u8_val) {
                            case AI_FACTION_ALLY:
                                i = 19;
                                break;
                            case AI_FACTION_ENEMY:
                                i = 18;
                                break;
                            case AI_FACTION_NEUTRAL:
                                i = 20;
                                break;
                            default:
                                i = -1;
                                break;
                        }
                        if (i >= 0) {
                            actor_list_add(g_entity_type_lists[i], actor_entry);
                        }
                    }
                    if (F5_PTR_GET(actor_entry->sub, ActorUnitSub) != NULL) {
                        ai_set_faction(F5_PTR_GET(actor_entry->sub, ActorUnitSub), command->value.u8_val);
                    }
                }
            }
            break;

        case SCRIPT_ACT_FORCE_FIRE:
            actor_entry = actor_get_entry(actor_handle);
            if (actor_entry != NULL) {
                unit_sub = F5_PTR_GET(actor_entry->sub, ActorUnitSub);
                if (unit_sub != NULL) {
                    ai_update_weapon(unit_sub, 10.0f, 0, command->value.u8_val != 0);
                }
            }
            break;

        case SCRIPT_ACT_SET_PATH_SPEED:
            actor_entry = actor_get_entry(actor_handle);
            if (actor_entry != NULL) {
                unit_sub = F5_PTR_GET(actor_entry->sub, ActorUnitSub);
                if (unit_sub != NULL && unit_sub->ai_mode == 1) {
                    scaled_val = command->value.f32_val;
                    if (command->is_absolute == 0) {
                        scaled_val *= unit_sub->max_speed * 0.01f;
                    }
                    ai_path_set_speed(unit_sub, scaled_val, command->accel_time, 0);
                }
            }
            break;

        case SCRIPT_ACT_SET_HOVER_HEIGHT:
            actor_entry = actor_get_entry(actor_handle);
            if (actor_entry != NULL) {
                unit_sub = F5_PTR_GET(actor_entry->sub, ActorUnitSub);
                if (unit_sub != NULL && unit_sub->ai_mode == 1) {
                    scaled_val = command->value.f32_val;
                    if (g_is_indoor_sector_level == 0) {
                        scaled_val *= 10.0f;
                    }
                    ai_path_set_hover_height(unit_sub, scaled_val);
                }
            }
            break;

        case SCRIPT_ACT_SET_PATH:
            actor_entry = actor_get_entry(actor_handle);
            if (actor_entry != NULL) {
                unit_sub = F5_PTR_GET(actor_entry->sub, ActorUnitSub);
                if (unit_sub != NULL && unit_sub->ai_mode == 1) {
                    s32 path_obj = level_obj_get_by_index(command->value.u16_val);
                    if (path_obj != 0) {
                        unit_sub->path_ptr = path_obj;
                    }
                }
            }
            break;

        default:
            msg.msg_type = 2;
            actor_send_msg(actor_handle, ACTOR_MSG_SCRIPT_CMD, &msg);
            break;
    }
}
