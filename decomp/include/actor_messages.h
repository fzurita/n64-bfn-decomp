#ifndef BFN_ACTOR_MESSAGES_H
#define BFN_ACTOR_MESSAGES_H

/* Standard actor dispatch message IDs used by actor message handlers. */
typedef enum ActorMsg {
    ACTOR_MSG_INIT       = 1,
    ACTOR_MSG_FREE       = 2,
    ACTOR_MSG_UPDATE     = 3,
    ACTOR_MSG_DRAW       = 4,
    ACTOR_MSG_DAMAGE     = 5,
    ACTOR_MSG_PRELOAD     = 6,
    ACTOR_MSG_SCRIPT_CMD  = 7,
    ACTOR_MSG_CUSTOM_CMD  = 8,
    ACTOR_MSG_HUD_RESET   = 9,
    ACTOR_MSG_ALERT       = 0x1000,
    ACTOR_MSG_FX_FADE_OUT = 0x2000,
    ACTOR_MSG_NOOP_EXT    = 0x10000
} ActorMsg;

#endif /* BFN_ACTOR_MESSAGES_H */
