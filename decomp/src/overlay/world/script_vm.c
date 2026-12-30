/* Merged Pure-C TU: overlay/sector/script_vm (12 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "craft_types.h"
#include "script_vm_ops.h"
#include "bfn_engine_structs.h"

/* Script VM local bitflags & limits */
enum {
    SCRIPT_ITEM_FLAG_STATIC_HIT = 0x0008,
    SCRIPT_ITEM_FLAG_OBJ_TARGET = 0x1000,
    SHIP_FLAG_ION_DRAIN         = 0x0040
};

#define SCRIPT_FLAG_IS_SCRIPT_BIT   0x80
#define SCRIPT_VAR_IDX_MASK         0x7F
#define SCRIPT_FLAG_BIT_MASK        0x1F
#define SCRIPT_TIMER_MAX            0x20U
#define SCRIPT_DEFERRED_MAX         0x20U
#define SCRIPT_GROUP_MAX_MEMBERS    0x14
#define SCRIPT_SPEECH_HIGH_PRI      0x40
#define SCRIPT_SPEECH_VOL_SCALE     0x73
#define SCRIPT_MUSIC_MAX_VOL        0x7F
#define SCRIPT_SFX_PAN_CENTER       0x40
#define SCRIPT_SFX_TABLE_COUNT      0xBU
#define SCRIPT_SFX_ION_DRAIN        0x1E
#define SCRIPT_SFX_LOOP_A           0x1F
#define SCRIPT_SFX_LOOP_B           0x28

typedef struct {
    /* 0x00 */ s32 attacker_handle;
    /* 0x04 */ s32 source_handle;
    /* 0x08 */ s16 dmg_type;
    /* 0x0A */ u16 dmg_amt;
    /* 0x0C */ f32 hit_x;
    /* 0x10 */ f32 hit_y;
    /* 0x14 */ f32 hit_z;
    /* 0x18 */ s32 param;
    /* 0x1C */ u8 pad_1c[0x24];
} ScriptDamageEvt;

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ f32 hp;
    /* 0x38 */ u8 pad_38[0x430];
    /* 0x468 */ s32 god_mode_flag;
} ScriptPlayerSub;

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f fwd;
} ObjTransform;

typedef struct {
    /* 0x00 */ u16 type;
    /* 0x02 */ u8 pad_02[0xE];
    /* 0x10 */ Vec3f pos;
    /* 0x1C */ u8 pad_1c[0x1C];
    /* 0x38 */ s32 obj_id;
    /* 0x3C */ u32 flags;
    /* 0x40 */ s32 hp;
    /* 0x44 */ u8 pad_44[4];
    /* 0x48 */ u8 alert_state;
    /* 0x49 */ u8 pad_49[0x1B];
    /* 0x64 */ union {
        struct {
            u8 pad_64[0x44];
            s32 patrol_mode;
        } unit;
        s32 member_ids[0x14];
    } ext;
} ScriptItem;

typedef struct {
    /* 0x00 */ s32 obj_count;
    /* 0x04 */ F5_PTR_CELL(ScriptItem *) arr;
    /* 0x08 */ u8 pad_08[0x48];
    /* 0x50 */ s32 count;
    /* 0x54 */ F5_PTR_CELL(ScriptItem *) tbl;
} ScriptLevelData;

typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 num_conds;
    /* 0x02 */ u8 num_acts;
    /* 0x03 */ u8 word_len;
} ScriptRule;

typedef struct {
    /* 0x00 */ u8 op;
    /* 0x01 */ u8 word_len;
    /* 0x02 */ union {
        struct {
            u8 b2;
            u8 b3;
        } b;
        u16 h2;
    } u2;
    /* 0x04 */ union {
        s32 w4;
        f32 arg_f0;
        struct {
            u8 b4;
            u8 b5;
            u8 b6;
            u8 b7;
        } b;
        struct {
            u16 amount;
            u8 is_heal;
            u8 is_target_hp;
        } hp;
    } u4;
    /* 0x08 */ union {
        f32 arg_f1;
        u8 b8;
    } u8_;
    /* 0x0C */ f32 arg_f2;
    /* 0x10 */ f32 arg_f3;
} ScriptCmd;

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 faction;
} ScriptActorDef;

typedef struct {
    /* 0x00 */ u8 data[0xC];
} SoundEntry;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(ScriptRule) rules;
    /* 0x04 */ F5_PTR_CELL(ScriptItem) item_ctx;
    /* 0x08 */ s32 keep_active;
} ScriptDeferredEntry;

extern u16 g_script_speech_pool_count;
extern u16 g_script_speech_pool_ids[];
extern f32 g_script_search_radius;
extern u8 g_is_indoor_sector_level;
extern u8 g_current_level_id;
extern u8 g_mission_objectives[];
extern f32 g_frame_dt;
extern s32 g_script_vars[];
extern u32 g_script_flags[];
extern f32 g_level_timer_values[];
extern u32 g_level_timer_a;
extern u32 g_level_timer_b;
extern u8 g_mission_fail_reason_idx;
extern u8 g_level_started;
extern f32 g_sky_fade_end_time;
extern f32 g_sky_fade_start_time;
extern u8 g_sky_fade_to_rgb[3];
extern u8 g_sky_fade_from_rgb[3];
extern u8 g_boot_logo_pass0_enabled;
extern u8 g_boot_logo_pass1_enabled;
extern SoundEntry k_script_sfx_table[];
extern Vec3f g_world_shift_offset;
extern Vec3f g_world_shift_start_offset;
extern Vec3f g_world_shift_alt_offset;
extern f32 g_world_shift_start_time;
extern f32 g_world_shift_end_time;
extern u8 g_world_shift_enabled;
extern u8 g_dcs_sky_obj_visible;
extern BfnPlayerCraftMgr g_player_craft_mgr;
extern F5_PTR_CELL(ScriptItem) g_script_focus_entity;
extern f32 g_boot_logo_fade_start_time;
extern f32 g_boot_logo_fade_end_time;
extern u8 g_cutscene_script_lock;
extern u8 g_script_deferred_count;
extern s32 g_script_group_depth;

extern void speech_queue_back(u16, u8, f32, s32);
extern f32 fx_rand_float(void);
extern s32 level_obj_group_collect_actors(s32 *, s32, ScriptItem *, s32);
extern void *actor_get_entry(s32);
extern void actor_send_msg(s32, s32, ScriptDamageEvt *);
extern void static_obj_apply_hit(s32, ScriptDamageEvt *);
extern void explosion_spawn_cluster_debris(f32 *, f32, s32, s32, s32, s32);
extern void script_fx_trigger(s32, f32 *);
extern void sound_loop_sfx_start(s32);
extern void sound_loop_sfx_stop(void);
extern void level_request_exit(s32);
extern s32 ai_difficulty_to_index(u8);
extern void actor_spawner_trigger(ScriptItem *, s32);
extern void actor_script_cmd_dispatch(s32, ScriptCmd *);
extern void sound_play_3d_reverb(Vec3f *, SoundEntry *);
extern void sound_play_2d_sfx_entry(u8, SoundEntry *);
extern void music_play_base_song(u16, u8, f32);
extern void music_enter_zone(u16, f32, u8, f32);
extern void music_leave_zone(u8, f32);
extern void music_play_stinger(u16, s32, s32);
extern void fog_params_set(ScriptCmd *);
extern ScriptActorDef *level_obj_get_spawn_cond(ScriptItem *);
extern void level_obj_deactivate(ScriptItem *);
extern void level_obj_reactivate(ScriptItem *);
extern ScriptItem *level_obj_get_by_index(u16);
extern void player_craft_warp_to_spawn_cfg(BfnPlayerCraftMgr *, s32, ScriptItem *);
extern void hud_craft_script_c(ScriptItem *);
extern void level_obj_set_visible(u16, u8);
extern void cutscene_start(s32);
extern void cutscene_actor_whitelist_add(ScriptItem *);
extern void level_obj_set_spline_time(u16, f32);
extern void cutscene_request_pending(s32, f32, s32);
s32 script_expand_entity_group(ScriptItem **out_items, s32 max_count, ScriptItem *item, s32 out_count);

typedef union ScriptDeferredQueue {
    ScriptDeferredEntry entries[1];
    s32 raw_word;
} ScriptDeferredQueue;

extern ScriptDeferredQueue g_script_deferred_queue;

extern u32 g_mission_flags;
extern F5Ptr32 g_player_ship;
extern u32 actor_get_pose(u32);
extern F5Ptr32 g_level_data;
extern s32 level_obj_get_max_health(void *);

s32 script_cmd_play_speech(ScriptCmd *cmd) {

    u16 count;
    s32 idx;

    if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
        return 0;
    }
    count = cmd->u2.h2;
    if (count == 0) {
        return 0;
    }
    g_script_speech_pool_ids[g_script_speech_pool_count++] = count - 1;
    idx = (s32)(fx_rand_float() * (f32)g_script_speech_pool_count);
    if (idx >= g_script_speech_pool_count) {
        idx = g_script_speech_pool_count - 1;
    }
    if (cmd->u8_.b8 < SCRIPT_SPEECH_HIGH_PRI) {
        speech_queue_back(g_script_speech_pool_ids[idx], (cmd->u8_.b8 * SCRIPT_SPEECH_VOL_SCALE) / 127, cmd->u4.arg_f0, 0);
    } else {
        speech_queue_back(g_script_speech_pool_ids[idx], (cmd->u8_.b8 * SCRIPT_SPEECH_VOL_SCALE) / 127, cmd->u4.arg_f0, 3);
    }
    g_script_speech_pool_count = 0;
    return 0;
}

s32 script_cond_check_player_craft(ScriptCmd *craft) {

    s32 val = F5_PTR(BfnPlayerCraftSlot, g_player_ship)->craft_type;
    switch (craft->u2.b.b3) {
        case AI_CRAFT_STAP: return val == CRAFT_STAP;
        case AI_CRAFT_GIAN_SPEEDER: return val == CRAFT_GIAN_SPEEDER;
        case AI_CRAFT_FLASH_SPEEDER: return val == CRAFT_FLASH_SPEEDER;
        case AI_CRAFT_N1_STARFIGHTER: return val == CRAFT_N1_STARFIGHTER;
        case AI_CRAFT_TF_GUNBOAT: return val == CRAFT_TF_GUNBOAT;
        case AI_CRAFT_POLICE_CRUISER: return val == CRAFT_POLICE_CRUISER;
        case AI_CRAFT_NABOO_BOMBER: return val == CRAFT_NABOO_BOMBER;
        case AI_CRAFT_AAT_TANK: return val == CRAFT_AAT_TANK;
        case AI_CRAFT_SWAMP_SPEEDER: return val == CRAFT_SWAMP_SPEEDER;
        case AI_CRAFT_SITH_INFILTRATOR: return val == CRAFT_ROYAL_STARFIGHTER;
        case AI_CRAFT_SITH_INFILTRATOR_ALT: return val == CRAFT_SITH_INFILTRATOR;
    }
    return 0;
}

s32 script_resolve_actor_ids(s32 *out_ids, s32 max_count, s32 item_id, ScriptItem *default_item) {

    ScriptItem *target;
    Vec3f *v;
    f32 x, z;
    f32 radSq;
    s32 n;
    F5_PTR_CELL(ScriptItem) *p;
    s32 count;
    s32 ok = 0;

    if (item_id != 0) {
        ok = (item_id & INVALID_IDX_U16) != INVALID_IDX_U16;
    }
    if (ok != 0) {
        target = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR(ScriptLevelData, g_level_data)->tbl, ScriptItem *), item_id - 1, ScriptItem);
    } else if (default_item != NULL) {
        target = default_item;
    } else {
        return 0;
    }
    if (g_script_search_radius == 0.0f) {
        return level_obj_group_collect_actors(out_ids, max_count, target, 0);
    }
    if (target->obj_id == INVALID_IDX_U16 || (v = actor_get_pose(target->obj_id)) == NULL) {
        x = target->pos.x;
        z = target->pos.z;
    } else {
        x = v->x;
        z = v->z;
    }
    count = 0;
    radSq = g_script_search_radius * g_script_search_radius;
    n = F5_PTR(ScriptLevelData, g_level_data)->obj_count;
    p = (F5_PTR_CELL(ScriptItem) *)F5_PTR_GET(F5_PTR(ScriptLevelData, g_level_data)->arr, ScriptItem *);
    if (n > 0) {
        do {
            ScriptItem *item = F5_PTR_GET(*p, ScriptItem);
            if (item->type == target->type && item->obj_id != INVALID_IDX_U16) {
                Vec3f *pos = actor_get_pose(item->obj_id);
                if (pos != NULL) {
                    f32 dx = pos->x - x;
                    f32 dz = pos->z - z;
                    if (!(dx * dx + dz * dz > radSq)) {
                        out_ids[count] = item->obj_id;
                        count++;
                        if (count >= max_count) {
                            break;
                        }
                    }
                }
            }
            n--;
            p++;
        } while (n > 0);
    }
    return count;
}

s32 script_resolve_level_items(ScriptItem **out_items, s32 max_count, s32 item_id, ScriptItem *default_item) {

    ScriptItem *target;
    Vec3f *v;
    f32 x, z;
    f32 radSq;
    s32 n;
    F5_PTR_CELL(ScriptItem) *p;
    s32 count;
    s32 ok = 0;

    if (item_id != 0) {
        ok = (item_id & INVALID_IDX_U16) != INVALID_IDX_U16;
    }
    if (ok != 0) {
        target = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR(ScriptLevelData, g_level_data)->tbl, ScriptItem *), item_id - 1, ScriptItem);
    } else if (default_item != NULL) {
        target = default_item;
    } else {
        return 0;
    }
    if (g_script_search_radius == 0.0f) {
        return script_expand_entity_group(out_items, max_count, target, 0);
    }
    if (target->obj_id == INVALID_IDX_U16 || (v = actor_get_pose(target->obj_id)) == NULL) {
        x = target->pos.x;
        z = target->pos.z;
    } else {
        x = v->x;
        z = v->z;
    }
    count = 0;
    radSq = g_script_search_radius * g_script_search_radius;
    n = F5_PTR(ScriptLevelData, g_level_data)->obj_count;
    p = (F5_PTR_CELL(ScriptItem) *)F5_PTR_GET(F5_PTR(ScriptLevelData, g_level_data)->arr, ScriptItem *);
    if (n > 0) {
        do {
            ScriptItem *item = F5_PTR_GET(*p, ScriptItem);
            if (item->type == target->type) {
                f32 dx, dz;
                Vec3f *pos;
                if (item->obj_id != INVALID_IDX_U16 && (pos = actor_get_pose(item->obj_id)) != NULL) {
                    dx = pos->x - x;
                    dz = pos->z - z;
                } else {
                    dx = item->pos.x - x;
                    dz = item->pos.z - z;
                }
                if (!(dx * dx + dz * dz > radSq)) {
                    out_items[count] = item;
                    count++;
                    if (count >= max_count) {
                        break;
                    }
                }
            }
            n--;
            p++;
        } while (n > 0);
    }
    return count;
}

s32 script_cmd_modify_hp(ScriptCmd *cmd, s32 unused_ctx, void *default_item) {

    ScriptItem *items[0x20];
    ScriptDamageEvt evt;
    s32 i;
    s32 val;

    i = script_resolve_level_items(items, SCRIPT_GROUP_MAX_MEMBERS, cmd->u2.h2, default_item);
    if (i <= 0) {
        return 0;
    }
    i--;
    val = cmd->u4.hp.amount;
    evt.attacker_handle = INVALID_IDX_U16;
    evt.source_handle = INVALID_IDX_U16;
    evt.dmg_type = PROJ_LASER_SCRIPT;
    evt.param = 0;
    evt.hit_x = evt.hit_y = evt.hit_z = 0.0f;
    if (i >= 0) {
        do {
            ScriptItem *item = items[i];
            if (cmd->u8_.b8 != 0) {
                val = level_obj_get_max_health(item);
                if (val <= 0) {
                    i--;
                    continue;
                }
                val = (val * cmd->u4.hp.amount) / 100;
            }
            if (cmd->u4.hp.is_heal == 0) {
                if (cmd->u4.hp.is_target_hp != 0) {
                    val = item->hp - val;
                }
                if (val > 0) {
                    if (item->obj_id != INVALID_IDX_U16 && actor_get_entry(item->obj_id) != NULL) {
                        evt.dmg_amt = val;
                        actor_send_msg(item->obj_id, ACTOR_MSG_DAMAGE, &evt);
                    } else if ((item->flags & SCRIPT_ITEM_FLAG_STATIC_HIT) && item->obj_id != INVALID_IDX_U16) {
                        evt.dmg_amt = val;
                        static_obj_apply_hit(item->obj_id, &evt);
                    } else {
                        item->hp -= val;
                    }
                }
            } else {
                if (cmd->u4.hp.is_target_hp != 0) {
                    val -= item->hp;
                }
                if (val > 0) {
                    item->hp += val;
                }
            }
            i--;
        } while (i >= 0);
    }
    return 0;
}

s32 script_cmd_spawn_fx(ScriptCmd *spawn_def) {
    f32 fx_pos[3];
    f32 fx_scale;

    fx_pos[0] = spawn_def->u4.arg_f0;
    fx_scale = spawn_def->arg_f3;
    fx_pos[1] = spawn_def->u8_.arg_f1;
    fx_pos[2] = spawn_def->arg_f2;
    if (g_is_indoor_sector_level == 0) {
        fx_pos[0] *= 10.0f;
        fx_pos[1] *= 10.0f;
        fx_pos[2] *= 10.0f;
        fx_scale *= 10.0f;
    }
    if (spawn_def->u2.b.b3 == 3 && g_current_level_id == LEVEL_SPECIAL_DARK) {
        script_fx_trigger(3, fx_pos);
        return 0;
    }
    switch (spawn_def->u2.b.b3) {
        default:
            explosion_spawn_cluster_debris(fx_pos, fx_scale, spawn_def->u2.b.b3, 0, 0, 0);
            break;
        case SCRIPT_FX_SPAWN_DEBRIS_SHOWER:
            script_fx_trigger(0, fx_pos);
            break;
        case SCRIPT_FX_SPAWN_FIREWORK_BLAST:
            script_fx_trigger(1, fx_pos);
            break;
        case SCRIPT_FX_SPAWN_SHOCK_SEQUENCE:
            script_fx_trigger(2, fx_pos);
            break;
    }
    return 0;
}

s32 script_cmd_set_ion_drain(ScriptCmd *cmd) {

    s32 enable = (cmd->u2.b.b3 == 1);
    s32 mask;
    {
        BfnPlayerCraftSlot *g = F5_PTR(BfnPlayerCraftSlot, g_player_ship);
        mask = ~SHIP_FLAG_ION_DRAIN;
        if (F5_PTR_GET(g->state, ScriptPlayerSub)->god_mode_flag == 0) {
            if (enable) {
                g->flags |= SHIP_FLAG_ION_DRAIN;
                g->shield_rate = g->max_shield * 0.06f;
            } else {
                g->flags &= mask;
            }
        }
    }
    if (cmd->u2.b.b3 == 1) {
        sound_loop_sfx_start(SCRIPT_SFX_ION_DRAIN);
    } else {
        sound_loop_sfx_stop();
    }
    return 0;
}

s32 script_cmd_set_objective_bit(ScriptCmd *cmd) {

    u8 mode;

    if (g_mission_flags & MISSION_FLAG_SUCCEEDED) {
        return 0;
    }
    mode = cmd->u2.b.b3;
    if (mode == 2) {
        g_mission_objectives[9] |= (1 << cmd->u2.b.b2);
    } else if (mode == 0) {
        g_mission_objectives[0xA] |= (1 << cmd->u2.b.b2);
    } else if (mode == 1) {
        g_mission_objectives[0xA] &= ~(1 << cmd->u2.b.b2);
    }
    return 0;
}

s32 script_eval_rules(ScriptRule *rules, s32 keep_active, s32 ctx_arg, ScriptItem *default_item) {

    u8 next_active = (u8)keep_active;
    ScriptItem *items_c3[0x20];
    ScriptRule *rule = rules;

    g_script_speech_pool_count = 0;

    while (rule->num_conds != 0 || rule->num_acts != 0) {
        if (rule->active != 0) {
            s32 n = rule->num_conds;
            ScriptCmd *cmd = (ScriptCmd *)(rule + 1);
            s32 cond = 1;

            while (n > 0) {
                if (cond != 0 || cmd->op == SCRIPT_COND_LOGICAL_OR) {
                    switch (cmd->op) {
                    case SCRIPT_COND_FLAG_OR_DIFF: {
                        u8 idx = cmd->u2.b.b2;
                        s32 val;
                        if (idx & SCRIPT_FLAG_IS_SCRIPT_BIT) {
                            val = (g_script_flags[(idx >> 5) & 3] & (1 << (idx & SCRIPT_FLAG_BIT_MASK))) != 0;
                        } else {
                            val = ai_difficulty_to_index(idx);
                        }
                        if (cmd->u2.b.b3 == 0) {
                            val ^= 1;
                        }
                        cond = val;
                        break;
                    }
                    case SCRIPT_COND_VAR_COMPARE: {
                        s32 *ptr = &g_script_vars[cmd->u2.b.b2 & SCRIPT_VAR_IDX_MASK];
                        s32 rhs = cmd->u4.w4;
                        switch (cmd->u2.b.b3) {
                        case SCRIPT_CMP_EQ: cond = (*ptr == rhs);
                        break;
                        case SCRIPT_CMP_NE: cond = (*ptr != rhs);
                        break;
                        case SCRIPT_CMP_LT: cond = (*ptr < rhs);
                        break;
                        case SCRIPT_CMP_LE: cond = (*ptr <= rhs);
                        break;
                        case SCRIPT_CMP_GT: cond = (*ptr > rhs);
                        break;
                        case SCRIPT_CMP_GE: cond = (*ptr >= rhs);
                        break;
                        default: cond = 0;
                        break;
                        }
                        break;
                    }
                    case SCRIPT_COND_TIMER_EXPIRED:
                        if (cmd->u2.b.b2 < SCRIPT_TIMER_MAX) {
                            if (cmd->u2.b.b3 != 0) {
                                if (g_level_timer_b & (1 << cmd->u2.b.b2)) {
                                    cond = 1;
                                } else {
                                    cond = 0;
                                }
                            } else {
                                if (g_level_timer_b & (1 << cmd->u2.b.b2)) {
                                    cond = 0;
                                } else {
                                    cond = 1;
                                }
                            }
                        } else {
                            cond = 0;
                        }
                        break;
                    case SCRIPT_COND_ENTITY_FACING: {
                        ScriptItem *item;
                        if (cmd->u2.h2 != 0) {
                            item = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR(ScriptLevelData, g_level_data)->tbl, ScriptItem *), cmd->u2.h2 - 1, ScriptItem);
                        } else if (default_item != NULL) {
                            item = default_item;
                        } else {
                            cond = 0;
                            break;
                        }
                        if (item->obj_id != INVALID_IDX_U16) {
                            ObjTransform *tr = actor_get_pose(item->obj_id);
                            if (tr != NULL) {
                                f32 fx = tr->fwd.x;
                                f32 fz = tr->fwd.z;
                                f32 ratio = fz / sqrtf(fx * fx + fz * fz);
                                f32 ang;
                                s32 dir;
                                if (fx > 0.0f) {
                                    ang = 1.0f - ratio;
                                } else {
                                    ang = ratio + 3.0f;
                                }
                                if (cmd->u4.b.b4 < 4U) {
                                    dir = (s32)(ang + 0.5f) & 3;
                                } else {
                                    dir = ((s32)(2.0f * ang + 0.5f) & 7) + 4;
                                }
                                cond = (dir == cmd->u4.b.b4);
                            } else {
                                cond = 0;
                            }
                        } else {
                            cond = 0;
                        }
                        break;
                    }
                    case SCRIPT_COND_ENTITY_HP_PCT: {
                        ScriptItem *item;
                        s32 max_hp;
                        if (cmd->u2.h2 != 0) {
                            item = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR(ScriptLevelData, g_level_data)->tbl, ScriptItem *), cmd->u2.h2 - 1, ScriptItem);
                        } else if (default_item != NULL) {
                            item = default_item;
                        } else {
                            cond = 0;
                            break;
                        }
                        max_hp = level_obj_get_max_health(item);
                        if (max_hp > 0) {
                            s32 res;
                            if (item->type == LEVEL_OBJ_PLAYER_SPAWN) {
                                max_hp = (s32)(F5_PTR_GET(F5_PTR(BfnPlayerCraftSlot, g_player_ship)->state, ScriptPlayerSub)->hp * 100.0f) / max_hp;
                            } else {
                                max_hp = (item->hp * 100) / max_hp;
                            }
                            if (cmd->u4.b.b4 != 0) {
                                res = (max_hp < cmd->u4.b.b5);
                            } else {
                                res = (max_hp >= cmd->u4.b.b5);
                            }
                            cond = res;
                        } else {
                            cond = 0;
                        }
                        break;
                    }
                    case SCRIPT_COND_TARGET_IN_SET: {
                        s32 i = script_resolve_level_items(items_c3, SCRIPT_GROUP_MAX_MEMBERS, cmd->u2.h2, default_item);
                        if (i > 0) {
                            i--;
                            for (; i >= 0; i--) {
                                if (items_c3[i] == default_item) {
                                    cond = 1;
                                    goto c3_done;
                                }
                            }
                            cond = 0;
                        c3_done:;
                        } else {
                            cond = 0;
                        }
                        break;
                    }
                    case SCRIPT_COND_PLAYER_CRAFT:
                        cond = script_cond_check_player_craft(cmd);
                        break;
                    case SCRIPT_COND_RANDOM_CHANCE: {
                        s32 r = (s32)(fx_rand_float() * 100.0f);
                        cond = (r < cmd->u2.b.b3);
                        break;
                    }
                    case SCRIPT_COND_PLAYER_LIVES:
                        if (F5_PTR_GET(g_player_craft_mgr.slots[0], BfnPlayerCraftSlot) != NULL) {
                            s32 v = g_player_craft_mgr.lives[0];
                            s32 res;
                            if (cmd->u2.b.b2 != 0) {
                                res = (v < cmd->u2.b.b3);
                            } else {
                                res = (v >= cmd->u2.b.b3);
                            }
                            cond = res;
                        } else {
                            cond = 0;
                        }
                        break;
                    case SCRIPT_COND_LOGICAL_OR:
                        if (cond != 0) {
                            while (n >= 2) {
                                n--;
                                cmd = (ScriptCmd *)((u32 *)cmd + cmd->word_len);
                            }
                        } else {
                            cond = (n >= 2);
                        }
                        break;
                    default:
                        cond = 0;
                        break;
                    }
                }
                n--;
                cmd = (ScriptCmd *)((u32 *)cmd + cmd->word_len);
            }

            if (cond != 0) {
                g_script_search_radius = 0.0f;
                rule->active = next_active;
                n = rule->num_acts;
                while (n > 0) {
                    switch (cmd->op) {
                    case SCRIPT_ACT_FLAG_SET: {
                        u32 idx = cmd->u2.b.b3 & SCRIPT_VAR_IDX_MASK;
                        if (cmd->u2.b.b2 != 0) {
                            g_script_flags[idx >> 5] |= (1 << (idx & SCRIPT_FLAG_BIT_MASK));
                        } else {
                            g_script_flags[idx >> 5] &= ~(1 << (idx & SCRIPT_FLAG_BIT_MASK));
                        }
                        cond = 0;
                        break;
                    }
                    case SCRIPT_ACT_VAR_SET:
                        g_script_vars[cmd->u2.b.b3 & SCRIPT_VAR_IDX_MASK] = cmd->u4.w4;
                        cond = 0;
                        break;
                    case SCRIPT_ACT_VAR_ADD_SUB:
                        if (cmd->u4.b.b4 == 0) {
                            g_script_vars[cmd->u4.b.b5 & SCRIPT_VAR_IDX_MASK] += cmd->u2.h2;
                        } else {
                            g_script_vars[cmd->u4.b.b5 & SCRIPT_VAR_IDX_MASK] -= cmd->u2.h2;
                        }
                        cond = 0;
                        break;
                    case SCRIPT_ACT_TIMER_START:
                        if (cmd->u2.b.b3 < SCRIPT_TIMER_MAX) {
                            g_level_timer_values[cmd->u2.b.b3] = cmd->u4.arg_f0;
                            g_level_timer_a |= (1 << cmd->u2.b.b3);
                            g_level_timer_b &= ~(1 << cmd->u2.b.b3);
                        }
                        cond = 0;
                        break;
                    case SCRIPT_ACT_TIMER_CLEAR:
                        if (cmd->u2.b.b3 < SCRIPT_TIMER_MAX) {
                            g_level_timer_a &= ~(1 << cmd->u2.b.b3);
                            g_level_timer_b &= ~(1 << cmd->u2.b.b3);
                        }
                        cond = 0;
                        break;
                    case SCRIPT_ACT_SET_PATROL_MODE: {
                        ScriptItem *items[0x20];
                        s32 i = script_resolve_level_items(items, SCRIPT_GROUP_MAX_MEMBERS, cmd->u2.h2, default_item);
                        if (i <= 0) {
                            cond = 0;
                            break;
                        }
                        i--;
                        for (; i >= 0; i--) {
                            ScriptItem *it = items[i];
                            switch (cmd->u4.b.b4) {
                            case SCRIPT_PATROL_IDLE:
                                it->alert_state = 0;
                                break;
                            case SCRIPT_PATROL_MARCH:
                                it->alert_state = 0;
                                break;
                            case SCRIPT_PATROL_COMBAT:
                                it->alert_state = 3;
                                break;
                            }
                            if (it->type == LEVEL_OBJ_BDROID || it->type == LEVEL_OBJ_DROIDEKA) {
                                it->ext.unit.patrol_mode = cmd->u4.b.b4;
                            }
                            if (it->obj_id != INVALID_IDX_U16) {
                                actor_script_cmd_dispatch(it->obj_id, cmd);
                            }
                        }
                        cond = 0;
                        break;
                    }
                    case SCRIPT_ACT_SET_ALERT_STATE: {
                        ScriptItem *items[0x20];
                        s32 i = script_resolve_level_items(items, SCRIPT_GROUP_MAX_MEMBERS, cmd->u2.h2, default_item);
                        if (i <= 0) {
                            cond = 0;
                            break;
                        }
                        i--;
                        for (; i >= 0; i--) {
                            ScriptItem *it = items[i];
                            it->alert_state = cmd->u4.b.b4;
                            if (it->obj_id != INVALID_IDX_U16 && actor_get_entry(it->obj_id) != NULL) {
                                actor_script_cmd_dispatch(it->obj_id, cmd);
                            }
                        }
                        cond = 0;
                        break;
                    }
                    case SCRIPT_ACT_SET_SEARCH_RADIUS:
                        g_script_search_radius = cmd->u4.arg_f0;
                        cond = 0;
                        break;
                    case SCRIPT_ACT_MODIFY_HP:
                        cond = script_cmd_modify_hp(cmd, ctx_arg, default_item);
                        break;
                    case SCRIPT_ACT_TRIGGER_SPAWNER: {
                        ScriptItem *it;
                        u16 id = cmd->u2.h2;
                        s32 ok = 0;
                        if (id != 0) {
                            ok = (id != INVALID_IDX_U16);
                        }
                        if (ok != 0) {
                            it = level_obj_get_by_index(id);
                        } else {
                            ScriptItem *a = default_item;
                            if (a != NULL && a->type == LEVEL_OBJ_SPAWNER) {
                                it = a;
                            } else {
                                cond = 0;
                                break;
                            }
                        }
#ifdef PC_PORT
                        /* PC_PORT: Guard NULL if spawner ID is OOB (N64 ignores VA 0). */
                        if (it != NULL) {
                            actor_spawner_trigger(it, cmd->u4.b.b4 - 1);
                        }
#else
                        actor_spawner_trigger(it, cmd->u4.b.b4 - 1);
#endif
                        cond = 0;
                        break;
                    }
                    case SCRIPT_ACT_SET_FORCED_TARGET: {
                        s32 ids[0x20];
                        s32 i = script_resolve_actor_ids(ids, SCRIPT_GROUP_MAX_MEMBERS, cmd->u2.h2, default_item);
                        if (i <= 0) {
                            cond = 0;
                        } else {
                            i--;
                            for (; i >= 0; i--) {
                                actor_script_cmd_dispatch(ids[i], cmd);
                            }
                        }
                        cond = 0;
                        break;
                    }
                    case SCRIPT_ACT_SET_FACTION: {
                        ScriptItem *items[0x20];
                        s32 i = script_resolve_level_items(items, SCRIPT_GROUP_MAX_MEMBERS, cmd->u2.h2, default_item);
                        if (i <= 0) {
                            cond = 0;
                            break;
                        }
                        i--;
                        for (; i >= 0; i--) {
                            ScriptItem *it = items[i];
                            ScriptActorDef *sub = level_obj_get_spawn_cond(it);
                            if (sub != NULL) {
                                sub->faction = cmd->u4.b.b4;
                                if (it->obj_id != INVALID_IDX_U16 && actor_get_entry(it->obj_id) != NULL) {
                                    actor_script_cmd_dispatch(it->obj_id, cmd);
                                }
                            }
                        }
                        cond = 0;
                        break;
                    }
                    case SCRIPT_ACT_DEACTIVATE_OBJ: {
                        ScriptItem *items[0x20];
                        s32 i = script_resolve_level_items(items, SCRIPT_GROUP_MAX_MEMBERS, cmd->u2.h2, default_item);
                        if (i <= 0) {
                            cond = 0;
                            break;
                        }
                        if (g_current_level_id == LEVEL_DROID_CONTROL_SHIP && items[0]->type == LEVEL_OBJ_CONTROL_CORE) {
                            s32 j = F5_PTR(ScriptLevelData, g_level_data)->count;
                            F5_PTR_CELL(ScriptItem) *p = (F5_PTR_CELL(ScriptItem) *)F5_PTR_GET(F5_PTR(ScriptLevelData, g_level_data)->tbl, ScriptItem *);
                            while (j > 0) {
                                ScriptItem *it = F5_PTR_GET(*p, ScriptItem);
                                j--;
                                if ((u32)(it->type - LEVEL_OBJ_CONTROL_CORE) < 3U) {
                                    level_obj_deactivate(it);
                                }
                                p++;
                            }
                        } else {
                            i--;
                            for (; i >= 0; i--) {
                                level_obj_deactivate(items[i]);
                            }
                        }
                        cond = 0;
                        break;
                    }
                    case SCRIPT_ACT_REACTIVATE_OBJ: {
                        ScriptItem *items[0x20];
                        s32 i = script_resolve_level_items(items, SCRIPT_GROUP_MAX_MEMBERS, cmd->u2.h2, default_item);
                        if (i <= 0) {
                            cond = 0;
                            break;
                        }
                        if (g_current_level_id == LEVEL_DROID_CONTROL_SHIP && items[0]->type == LEVEL_OBJ_CONTROL_CORE) {
                            s32 j = F5_PTR(ScriptLevelData, g_level_data)->count;
                            F5_PTR_CELL(ScriptItem) *p = (F5_PTR_CELL(ScriptItem) *)F5_PTR_GET(F5_PTR(ScriptLevelData, g_level_data)->tbl, ScriptItem *);
                            while (j > 0) {
                                ScriptItem *it = F5_PTR_GET(*p, ScriptItem);
                                j--;
                                if ((u32)(it->type - LEVEL_OBJ_CONTROL_CORE) < 3U) {
                                    level_obj_reactivate(it);
                                }
                                p++;
                            }
                        } else {
                            i--;
                            for (; i >= 0; i--) {
                                level_obj_reactivate(items[i]);
                            }
                        }
                        cond = 0;
                        break;
                    }
                    case SCRIPT_ACT_FORCE_FIRE: {
                        s32 ids[0x20];
                        s32 i = script_resolve_actor_ids(ids, SCRIPT_GROUP_MAX_MEMBERS, cmd->u2.h2, default_item);
                        if (i <= 0) {
                            cond = 0;
                        } else {
                            i--;
                            for (; i >= 0; i--) {
                                actor_script_cmd_dispatch(ids[i], cmd);
                            }
                        }
                        cond = 0;
                        break;
                    }
                    case SCRIPT_ACT_ACTOR_SHOT_LIMIT: {
                        s32 ids[0x20];
                        s32 i = script_resolve_actor_ids(ids, SCRIPT_GROUP_MAX_MEMBERS, cmd->u2.h2, default_item);
                        if (i <= 0) {
                            cond = 0;
                        } else {
                            i--;
                            for (; i >= 0; i--) {
                                actor_script_cmd_dispatch(ids[i], cmd);
                            }
                        }
                        cond = 0;
                        break;
                    }
                    case SCRIPT_ACT_SPEECH_POOL_ADD:
                        if (!(g_mission_flags & MISSION_FLAG_END_TRIGGERED)) {
                            u16 id = cmd->u2.h2;
                            if (id != 0 && g_script_speech_pool_count < 8U) {
                                g_script_speech_pool_ids[g_script_speech_pool_count++] = id - 1;
                            }
                        }
                        cond = 0;
                        break;
                    case SCRIPT_ACT_PLAY_SPEECH:
                        cond = script_cmd_play_speech(cmd);
                        break;
                    case SCRIPT_ACT_MUSIC_PLAY_BASE:
                        if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
                            cond = 0;
                            break;
                        }
                        if (cmd->u2.b.b2 == 0) {
                            cond = 0;
                            break;
                        }
                        music_play_base_song(cmd->u2.b.b2 - 1, cmd->u2.b.b3, cmd->u4.arg_f0);
                        cond = 0;
                        break;
                    case SCRIPT_ACT_MUSIC_ENTER_ZONE:
                        if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
                            cond = 0;
                            break;
                        }
                        if (cmd->u2.b.b2 == 0) {
                            cond = 0;
                            break;
                        }
                        music_enter_zone(cmd->u2.b.b2 - 1, cmd->u4.arg_f0, cmd->u2.b.b3, cmd->u8_.arg_f1);
                        cond = 0;
                        break;
                    case SCRIPT_ACT_MUSIC_LEAVE_ZONE:
                        if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
                            cond = 0;
                            break;
                        }
                        music_leave_zone(cmd->u2.b.b3, cmd->u4.arg_f0);
                        cond = 0;
                        break;
                    case SCRIPT_ACT_MUSIC_STINGER:
                        if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
                            cond = 0;
                            break;
                        }
                        music_play_stinger(cmd->u2.b.b2 - 1, cmd->u2.b.b3 != 0, SCRIPT_MUSIC_MAX_VOL);
                        cond = 0;
                        break;
                    case SCRIPT_ACT_PLAY_SFX:
                        switch (cmd->u4.b.b4) {
                        case SCRIPT_LOOP_SFX_START_A:
                            sound_loop_sfx_start(SCRIPT_SFX_LOOP_A);
                            break;
                        case SCRIPT_LOOP_SFX_START_B:
                            sound_loop_sfx_start(SCRIPT_SFX_LOOP_B);
                            break;
                        case SCRIPT_LOOP_SFX_STOP_A:
                        case SCRIPT_LOOP_SFX_STOP_B:
                            sound_loop_sfx_stop();
                            break;
                        default: {
                            ScriptItem *it;
                            Vec3f *pos;
                            if (cmd->u2.h2 != 0) {
                                it = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR(ScriptLevelData, g_level_data)->tbl, ScriptItem *), cmd->u2.h2 - 1, ScriptItem);
                            } else if (cmd->u2.h2 != 0) {
                                it = NULL;
                            } else {
                                if (cmd->u4.b.b4 < SCRIPT_SFX_TABLE_COUNT) {
                                    sound_play_2d_sfx_entry(SCRIPT_SFX_PAN_CENTER, &k_script_sfx_table[cmd->u4.b.b4]);
                                }
                                break;
                            }
                            if (it->obj_id == INVALID_IDX_U16 || (pos = (Vec3f *)actor_get_pose(it->obj_id)) == NULL) {
                                pos = &it->pos;
                            }
                            if (cmd->u4.b.b4 < SCRIPT_SFX_TABLE_COUNT) {
                                sound_play_3d_reverb(pos, &k_script_sfx_table[cmd->u4.b.b4]);
                            }
                            break;
                        }
                        }
                        cond = 0;
                        break;
                    case SCRIPT_ACT_LEVEL_EXIT:
                        if (g_mission_flags & MISSION_FLAG_SUCCEEDED) {
                            cond = 0;
                            break;
                        }
                        level_request_exit(cmd->u2.b.b3 == 0);
                        cond = 0;
                        break;
                    case SCRIPT_ACT_SET_FAIL_REASON:
                        if (g_mission_flags & MISSION_FLAG_SUCCEEDED) {
                            cond = 0;
                            break;
                        }
                        g_mission_fail_reason_idx = cmd->u2.b.b3;
                        cond = 0;
                        break;
                    case SCRIPT_ACT_HUD_CRAFT_TRIGGER: {
                        ScriptItem *items[0x20];
                        s32 i = script_resolve_level_items(items, SCRIPT_GROUP_MAX_MEMBERS, cmd->u2.h2, default_item);
                        if (i <= 0) {
                            cond = 0;
                            break;
                        }
                        i--;
                        for (; i >= 0; i--) {
                            hud_craft_script_c(items[i]);
                        }
                        cond = 0;
                        break;
                    }
                    case SCRIPT_ACT_MARK_OBJ_TARGET: {
                        ScriptItem *items[0x20];
                        s32 i = script_resolve_level_items(items, SCRIPT_GROUP_MAX_MEMBERS, cmd->u2.h2, default_item);
                        if (i <= 0) {
                            cond = 0;
                            break;
                        }
                        i--;
                        for (; i >= 0; i--) {
                            items[i]->flags |= SCRIPT_ITEM_FLAG_OBJ_TARGET;
                        }
                        cond = 0;
                        break;
                    }
                    case SCRIPT_ACT_SET_OBJECTIVE_BIT:
                        cond = script_cmd_set_objective_bit(cmd);
                        break;
                    case SCRIPT_ACT_SET_FOG:
                        fog_params_set(cmd);
                        cond = 0;
                        break;
                    case SCRIPT_ACT_SET_PATH_SPEED: {
                        s32 ids[0x20];
                        s32 i = script_resolve_actor_ids(ids, SCRIPT_GROUP_MAX_MEMBERS, cmd->u2.h2, default_item);
                        if (i <= 0) {
                            cond = 0;
                        } else {
                            i--;
                            for (; i >= 0; i--) {
                                actor_script_cmd_dispatch(ids[i], cmd);
                            }
                        }
                        cond = 0;
                        break;
                    }
                    case SCRIPT_ACT_SET_HOVER_HEIGHT: {
                        s32 ids[0x20];
                        s32 i = script_resolve_actor_ids(ids, SCRIPT_GROUP_MAX_MEMBERS, cmd->u2.h2, default_item);
                        if (i <= 0) {
                            cond = 0;
                        } else {
                            i--;
                            for (; i >= 0; i--) {
                                actor_script_cmd_dispatch(ids[i], cmd);
                            }
                        }
                        cond = 0;
                        break;
                    }
                    case SCRIPT_ACT_SET_PATH: {
                        s32 ids[0x20];
                        s32 i = script_resolve_actor_ids(ids, SCRIPT_GROUP_MAX_MEMBERS, cmd->u2.h2, default_item);
                        if (i <= 0) {
                            cond = 0;
                        } else {
                            i--;
                            for (; i >= 0; i--) {
                                actor_script_cmd_dispatch(ids[i], cmd);
                            }
                        }
                        cond = 0;
                        break;
                    }
                    case SCRIPT_ACT_CUTSCENE_START:
                        if (g_mission_flags & (MISSION_FLAG_END_TRIGGERED | MISSION_FLAG_SUCCEEDED)) {
                            cond = 0;
                            break;
                        }
                        cutscene_start(cmd->u2.b.b3 - 1);
                        cond = 0;
                        break;
                    case SCRIPT_ACT_CUTSCENE_QUEUE:
                        if (g_mission_flags & (MISSION_FLAG_END_TRIGGERED | MISSION_FLAG_SUCCEEDED)) {
                            cond = 0;
                            break;
                        }
                        cutscene_request_pending(cmd->u2.b.b3 - 1, cmd->u4.arg_f0, 0);
                        cond = 0;
                        break;
                    case SCRIPT_ACT_WORLD_SHIFT_SET:
                        g_world_shift_start_offset.x = g_world_shift_alt_offset.x;
                        g_world_shift_start_offset.y = g_world_shift_alt_offset.y;
                        g_world_shift_start_offset.z = g_world_shift_alt_offset.z;
                        g_world_shift_alt_offset.x = cmd->u4.arg_f0;
                        g_world_shift_alt_offset.y = cmd->u8_.arg_f1;
                        g_world_shift_alt_offset.z = cmd->arg_f2;
                        g_world_shift_start_time = g_frame_dt;
                        g_world_shift_end_time = g_frame_dt + cmd->arg_f3;
                        g_world_shift_enabled = 1;
                        cond = 0;
                        break;
                    case SCRIPT_ACT_WORLD_SHIFT_RESET:
                        g_world_shift_alt_offset.z = 0.0f;
                        g_world_shift_alt_offset.y = 0.0f;
                        g_world_shift_alt_offset.x = 0.0f;
                        g_world_shift_start_offset.z = 0.0f;
                        g_world_shift_start_offset.y = 0.0f;
                        g_world_shift_start_offset.x = 0.0f;
                        g_world_shift_offset.z = 0.0f;
                        g_world_shift_offset.y = 0.0f;
                        g_world_shift_offset.x = 0.0f;
                        g_world_shift_end_time = 0.0f;
                        g_world_shift_start_time = 0.0f;
                        g_world_shift_enabled = 0;
                        cond = 0;
                        break;
                    case SCRIPT_ACT_SPAWN_FX:
                        cond = script_cmd_spawn_fx(cmd);
                        break;
                    case SCRIPT_ACT_CUTSCENE_LOCK:
                        g_cutscene_script_lock = 1;
                        cond = 0;
                        break;
                    case SCRIPT_ACT_LEVEL_START:
                        g_level_started = 1;
                        cond = 0;
                        break;
                    case SCRIPT_ACT_SKY_FADE:
                        g_sky_fade_start_time = g_frame_dt;
                        g_sky_fade_end_time = g_frame_dt + cmd->u4.arg_f0;
                        g_sky_fade_from_rgb[0] = g_sky_fade_to_rgb[0];
                        g_sky_fade_from_rgb[1] = g_sky_fade_to_rgb[1];
                        g_sky_fade_from_rgb[2] = g_sky_fade_to_rgb[2];
                        g_sky_fade_to_rgb[0] = cmd->u2.b.b2;
                        g_sky_fade_to_rgb[1] = cmd->u2.b.b3;
                        g_sky_fade_to_rgb[2] = cmd->u8_.b8;
                        cond = 0;
                        break;
                    case SCRIPT_ACT_LOGO_PASS_DISABLE:
                        switch (cmd->u2.b.b3) {
                        case SCRIPT_LOGO_PASS_NINTENDO:
                            g_boot_logo_pass0_enabled = 0;
                            break;
                        case SCRIPT_LOGO_PASS_FACTOR5:
                            g_boot_logo_pass1_enabled = 0;
                            break;
                        }
                        cond = 0;
                        break;
                    case SCRIPT_ACT_LOGO_PASS_ENABLE:
                        switch (cmd->u2.b.b3) {
                        case SCRIPT_LOGO_PASS_NINTENDO: {
                            f32 dur = cmd->u4.arg_f0;
                            g_boot_logo_pass0_enabled = 1;
                            g_boot_logo_fade_start_time = g_frame_dt;
                            g_boot_logo_fade_end_time = g_frame_dt + dur;
                            break;
                        }
                        case SCRIPT_LOGO_PASS_FACTOR5:
                            g_boot_logo_pass1_enabled = 1;
                            break;
                        }
                        cond = 0;
                        break;
                    case SCRIPT_ACT_SET_SPLINE_TIME:
                        level_obj_set_spline_time(cmd->u2.h2, cmd->u4.arg_f0);
                        cond = 0;
                        break;
                    case SCRIPT_ACT_SET_VISIBLE:
                        level_obj_set_visible(cmd->u2.h2, cmd->u4.b.b4);
                        cond = 0;
                        break;
                    case SCRIPT_ACT_CUTSCENE_WHITELIST:
                        if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
                            cond = 0;
                            break;
                        }
                        if (!(g_mission_flags & MISSION_FLAG_SUCCEEDED)) {
                            cutscene_actor_whitelist_add(level_obj_get_by_index(cmd->u2.h2));
                            cond = 0;
                            break;
                        }
                        cond = 0;
                        break;
                    case SCRIPT_ACT_WARP_PLAYER_CRAFT:
                        if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
                            cond = 0;
                            break;
                        }
                        if (!(g_mission_flags & MISSION_FLAG_SUCCEEDED)) {
#ifdef PC_PORT
                            /* PC_PORT: Guard NULL if warp spawn ID is 0/0xFFFF/OOB. */
                            void *warp_cfg = level_obj_get_by_index(cmd->u2.h2);
                            if (warp_cfg != NULL) {
                                player_craft_warp_to_spawn_cfg(&g_player_craft_mgr, 0, warp_cfg);
                            }
#else
                            player_craft_warp_to_spawn_cfg(&g_player_craft_mgr, 0, level_obj_get_by_index(cmd->u2.h2));
#endif
                            cond = 0;
                            break;
                        }
                        cond = 0;
                        break;
                    case SCRIPT_ACT_SET_FOCUS_ENTITY:
                        F5_PTR_SET(g_script_focus_entity, ScriptItem, level_obj_get_by_index(cmd->u2.h2));
                        cond = 0;
                        break;
                    case SCRIPT_ACT_SET_ION_DRAIN:
                        cond = script_cmd_set_ion_drain(cmd);
                        break;
                    case SCRIPT_ACT_HIDE_DCS_SKY_OBJ:
                        if (g_current_level_id == LEVEL_DROID_CONTROL_SHIP) {
                            g_dcs_sky_obj_visible = 0;
                        }
                        cond = 0;
                        break;
                    case SCRIPT_ACT_KEEP_RULE_ACTIVE:
                        cond = 1;
                        break;
                    default:
                        cond = 0;
                        break;
                    }
                    if (cond != 0) {
                        rule->active = 1;
                    }
                    n--;
                    cmd = (ScriptCmd *)((u32 *)cmd + cmd->word_len);
                }
            }
        }
#ifdef PC_PORT
        /* PC_PORT: Factor 5's level compiler stores ScriptRule.word_len in a u8, which
         * wraps mod 256 on large cutscene rules (256..448 words in l08/l09/l16/l19/l21).
         * On big-endian N64, (rule + wrapped_word_len + 1) accidentally landed on action
         * bytes whose third byte (num_acts) was 0 and hopped to a zero terminator; on
         * little-endian PC, swapped u16 object IDs place the non-zero ID byte into num_acts
         * and 0 into word_len. Walk the exact command count to reach the true next rule. */
        {
            ScriptCmd *end_cmd = (ScriptCmd *)(rule + 1);
            s32 total = (s32)rule->num_conds + (s32)rule->num_acts;
            while (total > 0 && end_cmd->word_len != 0) {
                end_cmd = (ScriptCmd *)((u32 *)end_cmd + end_cmd->word_len);
                total--;
            }
            rule = (ScriptRule *)end_cmd;
        }
#else
        rule = (rule + rule->word_len) + 1;
#endif
    }
    return 1;
}

s32 script_register_deferred(ScriptRule *rules, u8 keep_active, ScriptItem *item_ctx) {
    if (g_script_deferred_count >= SCRIPT_DEFERRED_MAX) {
        return 0;
    }
    F5_PTR_SET(g_script_deferred_queue.entries[g_script_deferred_count].rules, ScriptRule, rules);
    F5_PTR_SET(g_script_deferred_queue.entries[g_script_deferred_count].item_ctx, ScriptItem, item_ctx);
    g_script_deferred_queue.entries[g_script_deferred_count].keep_active = (keep_active != 0);
    g_script_deferred_count++;
    return 1;
}

void script_run_deferred_all(void) {
    ScriptDeferredEntry *entry;
    ScriptRule *rules;
    s32 keep_active;
    ScriptItem *item_ctx;
    u32 idx;

    idx = 0;
    if (g_script_deferred_count != 0) {
        entry = g_script_deferred_queue.entries;
        do {
            rules = F5_PTR_GET(entry->rules, ScriptRule);
            keep_active = entry->keep_active;
            item_ctx = F5_PTR_GET(entry->item_ctx, ScriptItem);
            entry++;
            script_eval_rules(rules, keep_active, (s32)item_ctx, item_ctx);
            idx += 1;
        } while (idx < (u8) g_script_deferred_count);
    }
}

void script_clear_deferred(void) {
    g_script_deferred_count = 0;
}

s32 script_expand_entity_group(ScriptItem **out_items, s32 max_count, ScriptItem *item, s32 out_count) {

    s32 i;
    s32 *member_ptr;

    if (item->type != LEVEL_OBJ_ENTITY_GROUP) {
        out_items[out_count] = item;
        return out_count + 1;
    }
    i = SCRIPT_GROUP_MAX_MEMBERS;
    member_ptr = item->ext.member_ids;
    do {
        s32 idx = *member_ptr;
        if (idx != 0) {
            ScriptItem *sub = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR(ScriptLevelData, g_level_data)->tbl, ScriptItem *), idx - 1, ScriptItem);
            if (sub->type == LEVEL_OBJ_ENTITY_GROUP) {
                if (++g_script_group_depth < 5) {
                    out_count = script_expand_entity_group(out_items, max_count, sub, out_count);
                }
                g_script_group_depth--;
            } else {
                out_items[out_count] = sub;
                out_count++;
            }
            if (out_count >= max_count) {
                return out_count;
            }
        }
        i--;
        member_ptr++;
    } while (i > 0);
    return out_count;
}
