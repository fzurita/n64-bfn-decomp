/* Merged Pure-C TU: overlay/rs3d/actor_ai_lifecycle (13 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"

#include "bfn_constants.h"
#include "ovl_enums.h"

/* AiInitState / AiDestroyState status bitflags (offset +0x08) */
enum {
    AI_STATE_FLAG_FROM_SPAWNER    = 0x01,
    AI_STATE_FLAG_ALIVE           = 0x02,
    AI_STATE_FLAG_PENDING_DESPAWN = 0x04,
    AI_STATE_FLAG_RANGE_DESPAWN   = 0x08,
    AI_STATE_FLAG_DESPAWN_MASK    = AI_STATE_FLAG_ALIVE | AI_STATE_FLAG_RANGE_DESPAWN,
    AI_STATE_FLAG_ENEMY_SIDE      = 0x20
};

/* AiLevelSpawnDef / SpawnerTemplateItem flags (offset +0x3C) */
enum {
    SPAWN_DEF_FLAG_TEMPLATE         = 0x0004,
    SPAWN_DEF_FLAG_FROM_SPAWNER     = 0x0100,
    SPAWN_DEF_FLAG_SPAWNER_INIT     = SPAWN_DEF_FLAG_FROM_SPAWNER | SPAWN_DEF_FLAG_TEMPLATE,
    SPAWN_DEF_FLAG_DESTROYED        = 0x0400,
    SPAWN_DEF_FLAG_NO_GRID_REINSERT = 0x0800
};

/* Script variable reference decoding constants */
enum {
    AI_SCRIPT_REF_TYPE_VAR = 3,
    AI_SCRIPT_VAR_IDX_MASK = 0x7F
};

typedef struct ActorAiPoolSlab ActorAiPoolSlab;
typedef struct {
    F5_PTR_CELL(ActorAiPoolSlab) pool;
    u8 count;
    u8 index;
    u8 data[0x272];
} ActorAiPoolSlot;
struct ActorAiPoolSlab {
    u8 free_count;
    u8 used[4];
    u8 pad_05[3];
    F5_PTR_CELL(ActorAiPoolSlab) prev;
    F5_PTR_CELL(ActorAiPoolSlab) next;
    ActorAiPoolSlot slots[4];
};
typedef struct ActorAiSlabHdr {
    /* 0x00 */ u8 count;
    /* 0x01 */ u8 slots[7];
               F5_PTR_CELL(struct ActorAiSlabHdr) prev;
               F5_PTR_CELL(struct ActorAiSlabHdr) next;
} ActorAiSlabHdr;
typedef struct ActorAiSlotHdr {
               F5_PTR_CELL(ActorAiSlabHdr) node;
    /* 0x04 */ u8 len;
    /* 0x05 */ u8 start;
} ActorAiSlotHdr;
typedef struct {
    f32 x, y, z;
    f32 fx, fy, fz;
} ReticleCamPose;
typedef struct {
    u8 pad_00[0x6C];
    F5_PTR_CELL(ReticleCamPose) cam;
} ReticlePlayerShip;
typedef struct {
    u8 pad_00[0x234];
    f32 x, y, z;
    u8 pad_240[0x264 - 0x240];
    f32 alpha;
} ReticleAiUnit;
typedef struct {
    u8 pad_00[0x10];
    F5_PTR_CELL(ReticleAiUnit) ai_unit;
} ReticleActorEntry;
typedef struct {
    f32 x, y, z;
    u8 pad[0x34];
} ReticleVec3Buf;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} AiInitVec3;
typedef struct {
    u8 pad_00[0x10];
    AiInitVec3 pos;
    f32 ax;
    f32 ay;
    f32 az;
    u8 pad_28[0x3C - 0x28];
    s32 flags;
    u8 pad_40[8];
    u8 init_alert_state;
} AiLevelSpawnDef;
typedef struct {
    u8 pad_00[8];
    F5_PTR_CELL(AiInitVec3) pose_ptr;
    u8 pad_0c[4];
    F5_PTR_CELL(void) ai_state;
    s32 actor_id;
} AiTaskEntry;
typedef struct {
    s32 despawn_enabled;
    u8 pad_04[0x0C];
    s32 death_script_off;
    u8 pad_14[0x04];
    s32 faction;
} AiSpawnScriptDef;
typedef struct {
    u8 pad_00[8];
    s32 flags;
    u8 pad_0c[0x1AC - 0xC];
    s16 path_state_flags;
    u8 path_mode;
    u8 path_alt_mode;
    u8 pad_1b0[0x1C4 - 0x1B0];
    s16 forced_target_0;
    s16 forced_target_1;
    u8 pad_1c8[4];
    u8 has_target;
    u8 targeting_enabled;
    u8 pad_1ce[0x1E8 - 0x1CE];
    s32 weapon0_cb;
    u8 pad_1ec[0x214 - 0x1EC];
    s32 weapon1_cb;
    u8 pad_218[0x228 - 0x218];
    s32 hp;
    s32 actor_id;
    F5_PTR_CELL(AiLevelSpawnDef) spawn_def;
    AiInitVec3 pos;
    u8 pad_240[0x258 - 0x240];
    AiInitVec3 vel;
    s32 reticle_alpha_i;
    s16 faction;
    u8 pad_26a[6];
    u8 offscreen_timer;
    u8 alert_state;
    u8 pad_272[2];
    F5_PTR_CELL(void) extra_data;
} AiInitState;
typedef struct {
    u8 pad_00[0x04];
    u16 path_id;
} AiPathRef;
typedef struct {
    u8 pad_00[0x10];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_1C[0x38 - 0x1C];
    s32 spawn_actor_id;
    u32 flags;
} AiDestroySpawnDef;
typedef struct {
    u8 pad_00[0x30];
    s32 counter_var_ref;
} AiDestroySpawner;
typedef struct {
    union {
        s32 i;
        f32 f;
    } path_id;
    f32 saved_speed;
    u8 pad_08[0x10];
    f32 path_progress;
} AiSavedPathState;
typedef struct {
    u8 pad_00[0x08];
    u32 flags;
    u8 pad_0C[0x24 - 0x0C];
    s32 path_seg_count;
    F5_PTR_CELL(f32) path_seg_dists;
    u8 pad_2C[0x78 - 0x2C];
    F5_PTR_CELL(AiPathRef) cur_path;
    u8 pad_7C[0x80 - 0x7C];
    f32 cur_speed;
    f32 path_dist;
    u8 pad_88[0x8C - 0x88];
    f32 base_speed;
    u8 pad_90[0x98 - 0x90];
    u8 speed_override;
    u8 pad_99[0xD8 - 0x99];
    u8 speed_locked;
    u8 pad_D9[0x1AE - 0xD9];
    u8 path_mode;
    u8 path_alt_mode;
    u8 pad_1B0[0x230 - 0x1B0];
    F5_PTR_CELL(AiDestroySpawnDef) spawn_def;
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_240[0x26C - 0x240];
    F5_PTR_CELL(AiDestroySpawner) spawner;
} AiDestroyState;
typedef struct {
    u8 pad_00[0x30];
    s32 counter_var_ref;
    s32 ids[5];
} ActorSpawnerDef;
typedef struct {
    u8 pad_00[0x26C];
    F5_PTR_CELL(ActorSpawnerDef) spawner;
} ActorSpawnerAiSub;
typedef struct {
    u8 pad_00[0x10];
    F5_PTR_CELL(ActorSpawnerAiSub) ai_sub;
} ActorSpawnerEntry;
typedef struct ActorAiPoolLink {
    u8 pad_0[0xC];
    F5_PTR_CELL(struct ActorAiPoolLink) next;
} ActorAiPoolLink;
typedef struct AiSectorState {
    u8 pad_0[0x22C];
    s32 actor_id;
    u8 pad_1[0x4];
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
} AiSectorState;
typedef struct SectorModelDef {
    u8 pad_00[0x58];
    AiInitVec3 bounds_center;
} SectorModelDef;
typedef struct SectorModelInst {
    F5_PTR_CELL(SectorModelDef) model_def;
    u8 pad_04[0x0A];
    s16 sector_id;
    u8 pad_10[0x14];
    u8 world_mtx[0x30];
} SectorModelInst;
typedef struct SectorActorEntry {
    u8 pad_00[0x0C];
    F5_PTR_CELL(SectorModelInst) model_inst;
} SectorActorEntry;
typedef struct WorldSectorOrigin {
    u8 pad_0[0x34];
    f32 origin_x;
    f32 origin_y;
    f32 origin_z;
} WorldSectorOrigin;
typedef struct WorldSectorHolder {
    F5_PTR_CELL(WorldSectorOrigin) origin;
} WorldSectorHolder;
typedef struct {
    u8 pad_00[0x3C];
    u32 flags;
} SpawnerTemplateItem;
typedef union {
    struct {
        u8 pad_00[0x24];
        s32 mask;
        u32 pad_28;
        s32 offset;
        u32 pad_30;
        u32 entries[5];
    } f;
    u32 words[18];
} ActorSpawnerInitDef;

extern s32 g_entity_list_units;
extern F5_PTR_CELL(ReticlePlayerShip) g_player_ship;
extern u8 g_current_level_id;
extern s32 g_script_vars[];
extern u8 g_is_indoor_sector_level;
extern F5_PTR_CELL(WorldSectorHolder) g_world_sector;

extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern f32 vec3_normalize(ReticleVec3Buf *);
extern s32 actor_list_iter_begin(s32, s32 *);
extern s32 actor_list_iter_next(s32 *);
extern void mem_zero_dcache(void *, s32);
extern void pose_set_euler(AiInitVec3 *, f32, f32, f32);
extern void ai_set_faction(AiInitState *, s32);
extern s32 level_obj_get_max_health(AiLevelSpawnDef *);
extern void ai_clear_target(AiDestroyState *);
extern void ai_path_occupant_remove(AiPathRef *, AiDestroyState *);
extern void spawn_grid_insert_obj(AiDestroySpawnDef *);
extern AiSavedPathState *level_obj_get_ai_data(AiDestroySpawnDef *);
extern s32 level_obj_check_spawn_cond(void *);
extern s32 level_obj_spawn_immediate(void *);
extern s32 level_obj_in_despawn_range(void *);
extern s32 fx_rand_int(void);
extern s32 ai_path_occupant_pool_init();
extern s32 script_eval_rules();
extern s32 actor_entry_mark_dead();
extern s32 cutscene_start_death_cam();
extern s32 cutscene_actor_whitelist_has();
extern void math_scalar_util_5();
extern s32 world_find_sector();
extern s32 actor_destroy();
extern void script_register_deferred(void *, s32, ActorSpawnerInitDef *);

extern F5_PTR_CELL(void) g_actor_ai_pool_avail;
extern F5_PTR_CELL(void) g_actor_ai_pool_full;
extern void *actor_get_entry(u32);
extern void *level_obj_get_spawn_cond(void *);
extern void *level_obj_get_by_index(u16);

void *actor_ai_pool_alloc(s32 allocation_size) {

    ActorAiPoolSlab *pool;
    ActorAiPoolSlab *prev;
    s32 slot_idx;
    s32 slots_needed;
    s32 start_idx;
    s32 run_len;
    ActorAiPoolSlot *slot;

    if (((ActorAiPoolSlab *)F5_PTR_GET(g_actor_ai_pool_avail, void)) == NULL) {
        F5_PTR_SET(g_actor_ai_pool_avail, void, (void *)(heap_alloc(sizeof(ActorAiPoolSlab), 0)));
        if (((ActorAiPoolSlab *)F5_PTR_GET(g_actor_ai_pool_avail, void)) == NULL) {
            return NULL;
        }
        F5_PTR_SET(((ActorAiPoolSlab *)F5_PTR_GET(g_actor_ai_pool_avail, void))->prev, ActorAiPoolSlab, NULL);
        F5_PTR_SET(((ActorAiPoolSlab *)F5_PTR_GET(g_actor_ai_pool_avail, void))->next, ActorAiPoolSlab, NULL);
        ((ActorAiPoolSlab *)F5_PTR_GET(g_actor_ai_pool_avail, void))->free_count = 4;
        for (slots_needed = 0; slots_needed < 4; slots_needed++) {
            ((ActorAiPoolSlab *)F5_PTR_GET(g_actor_ai_pool_avail, void))->used[slots_needed] = 1;
        }
    }

    slots_needed = (u32)(allocation_size + 0x277) / sizeof(ActorAiPoolSlot);
    pool = ((ActorAiPoolSlab *)F5_PTR_GET(g_actor_ai_pool_avail, void));
    prev = NULL;

    while (pool != NULL) {
        if (pool->free_count >= slots_needed) {
            for (start_idx = 0; start_idx < 4 - slots_needed; start_idx++) {
                if (pool->used[start_idx] != 0) {
                    for (slot_idx = start_idx, run_len = 0; slot_idx < start_idx + slots_needed; slot_idx++) {
                        if (pool->used[slot_idx] == 1) {
                            run_len++;
                        }
                    }
                    if (run_len == slots_needed) {
                        goto found;
                    }
                }
            }
        }
        prev = pool;
        pool = F5_PTR_GET(pool->next, ActorAiPoolSlab);
    }

    pool = heap_alloc(sizeof(ActorAiPoolSlab), 0);
    pool->free_count = 4;
    for (slot_idx = 0; slot_idx < 4; slot_idx++) {
        pool->used[slot_idx] = 1;
    }
    F5_PTR_SET(pool->next, ActorAiPoolSlab, NULL);
    F5_PTR_SET(pool->prev, ActorAiPoolSlab, prev);
    F5_PTR_SET(prev->next, ActorAiPoolSlab, pool);
    start_idx = 0;

found:
    for (slot_idx = start_idx; slot_idx < start_idx + slots_needed; slot_idx++) {
        pool->used[slot_idx] = 0;
    }

    pool->free_count -= slots_needed;
    if (pool->free_count == 0) {
        if (F5_PTR_GET(pool->prev, ActorAiPoolSlab) != NULL) {
            F5_PTR_SET(F5_PTR_GET(pool->prev, ActorAiPoolSlab)->next, ActorAiPoolSlab, F5_PTR_GET(pool->next, ActorAiPoolSlab));
        }
        if (F5_PTR_GET(pool->next, ActorAiPoolSlab) != NULL) {
            F5_PTR_SET(F5_PTR_GET(pool->next, ActorAiPoolSlab)->prev, ActorAiPoolSlab, F5_PTR_GET(pool->prev, ActorAiPoolSlab));
        }
        if (pool == ((ActorAiPoolSlab *)F5_PTR_GET(g_actor_ai_pool_avail, void))) {
            F5_PTR_SET(g_actor_ai_pool_avail, void, (void *)(F5_PTR_GET(pool->next, ActorAiPoolSlab)));
        }
        F5_PTR_SET(pool->prev, ActorAiPoolSlab, NULL);
        if (((ActorAiPoolSlab *)F5_PTR_GET(g_actor_ai_pool_full, void)) != NULL) {
            F5_PTR_SET(pool->next, ActorAiPoolSlab, ((ActorAiPoolSlab *)F5_PTR_GET(g_actor_ai_pool_full, void)));
            F5_PTR_SET(((ActorAiPoolSlab *)F5_PTR_GET(g_actor_ai_pool_full, void))->prev, ActorAiPoolSlab, pool);
        } else {
            F5_PTR_SET(pool->next, ActorAiPoolSlab, NULL);
        }
        F5_PTR_SET(g_actor_ai_pool_full, void, (void *)(pool));
    }

    slot = &pool->slots[start_idx];
    F5_PTR_SET(slot->pool, ActorAiPoolSlab, pool);
    slot->count = slots_needed;
    slot->index = start_idx;
    return slot;
}

void actor_ai_pool_free(ActorAiSlotHdr *slot) {

    ActorAiSlabHdr *slab = F5_PTR_GET(slot->node, ActorAiSlabHdr);
    u8 len = slot->len;
    u8 old_count = slab->count;
    s32 i;
    s32 was_empty;
    F5_PTR_CELL(void) *list_head;

    if ((old_count + len) == 4) {
        if (old_count == 0) {
            list_head = &g_actor_ai_pool_full;
        } else {
            list_head = &g_actor_ai_pool_avail;
        }
        if (F5_PTR_GET(slab->prev, struct ActorAiSlabHdr) != NULL) {
            F5_PTR_SET(F5_PTR_GET(slab->prev, struct ActorAiSlabHdr)->next, struct ActorAiSlabHdr, F5_PTR_GET(slab->next, struct ActorAiSlabHdr));
        }
        if (F5_PTR_GET(slab->next, struct ActorAiSlabHdr) != NULL) {
            F5_PTR_SET(F5_PTR_GET(slab->next, struct ActorAiSlabHdr)->prev, struct ActorAiSlabHdr, F5_PTR_GET(slab->prev, struct ActorAiSlabHdr));
        }
        if (slab == F5_PTR_GET(*list_head, ActorAiSlabHdr)) {
            F5_PTR_SET(*list_head, void, F5_PTR_GET(slab->next, struct ActorAiSlabHdr));
        }
        heap_free(slab);
    } else {
        was_empty = (old_count == 0);
        for (i = 0; i < slot->len; i++) {
            slab->slots[slot->start + i] = 1;
        }
        slab->count += slot->len;
        if (was_empty == 1) {
            if (F5_PTR_GET(slab->prev, struct ActorAiSlabHdr) != NULL) {
                F5_PTR_SET(F5_PTR_GET(slab->prev, struct ActorAiSlabHdr)->next, struct ActorAiSlabHdr, F5_PTR_GET(slab->next, struct ActorAiSlabHdr));
            }
            if (F5_PTR_GET(slab->next, struct ActorAiSlabHdr) != NULL) {
                F5_PTR_SET(F5_PTR_GET(slab->next, struct ActorAiSlabHdr)->prev, struct ActorAiSlabHdr, F5_PTR_GET(slab->prev, struct ActorAiSlabHdr));
            }
            if (slab == ((ActorAiSlabHdr *)F5_PTR_GET(g_actor_ai_pool_full, void))) {
                F5_PTR_SET(g_actor_ai_pool_full, void, (void *)(F5_PTR_GET(slab->next, struct ActorAiSlabHdr)));
            }
            F5_PTR_SET(slab->prev, struct ActorAiSlabHdr, NULL);
            if (((ActorAiSlabHdr *)F5_PTR_GET(g_actor_ai_pool_avail, void)) != NULL) {
                F5_PTR_SET(slab->next, struct ActorAiSlabHdr, ((ActorAiSlabHdr *)F5_PTR_GET(g_actor_ai_pool_avail, void)));
                F5_PTR_SET(((ActorAiSlabHdr *)F5_PTR_GET(g_actor_ai_pool_avail, void))->prev, struct ActorAiSlabHdr, slab);
                F5_PTR_SET(g_actor_ai_pool_avail, void, (void *)(slab));
            } else {
                F5_PTR_SET(g_actor_ai_pool_avail, void, (void *)(slab));
                F5_PTR_SET(slab->next, struct ActorAiSlabHdr, NULL);
            }
        }
    }
}

void actor_ai_update_reticle_fade(void) {

    ReticleVec3Buf delta;
    s32 iter;
    ReticleCamPose *cam;
    s32 actor_id;

    cam = F5_PTR_GET(F5_PTR_GET(g_player_ship, ReticlePlayerShip)->cam, ReticleCamPose);
    actor_id = actor_list_iter_begin(g_entity_list_units, &iter);
    if (actor_id != INVALID_IDX_U16) {
        do {
            ReticleActorEntry *entry = actor_get_entry(actor_id);
            if (entry != NULL) {
                ReticleAiUnit *ai_unit = F5_PTR_GET(entry->ai_unit, ReticleAiUnit);
                if (ai_unit != NULL) {
                    f32 dot;
                    f32 target_alpha;
                    f32 cur_alpha;

                    delta.x = ai_unit->x - cam->x;
                    delta.y = ai_unit->y - cam->y;
                    delta.z = ai_unit->z - cam->z;
                    dot = delta.x * cam->fx + delta.y * cam->fy + delta.z * cam->fz;
                    target_alpha = 0.0f;
                    if (dot > 0.0f) {
                        f32 dist = vec3_normalize(&delta);
                        if (dist > 0.0f) {
                            dot /= dist;
                            if (dot > 0.95f && dist < 30.0f) {
                                target_alpha = dot;
                            }
                        }
                    }
                    cur_alpha = ai_unit->alpha;
                    if (target_alpha < cur_alpha) {
                        ai_unit->alpha = cur_alpha + (target_alpha - cur_alpha) * 0.1f;
                    } else {
                        ai_unit->alpha = cur_alpha + (target_alpha - cur_alpha) * 0.025f;
                    }
                }
            }
            actor_id = actor_list_iter_next(&iter);
        } while (actor_id != INVALID_IDX_U16);
    }
}

s32 actor_ai_create(F5_PTR_CELL(AiInitState) *out_state, AiTaskEntry *task_entry, AiLevelSpawnDef *spawn_def, s32 allocation_size, void (*init_callback)(AiTaskEntry *, void *, s32), s32 callback_data) {

    AiInitState *ai_state = actor_ai_pool_alloc(allocation_size + 0x278);

    if (ai_state != NULL) {
        AiSpawnScriptDef *spawn_cond;
        s32 actor_id;

        F5_PTR_SET(*out_state, AiInitState, ai_state);
        mem_zero_dcache(&ai_state->flags, 0x26C);
        actor_id = task_entry->actor_id;
        F5_PTR_SET(ai_state->spawn_def, AiLevelSpawnDef, spawn_def);
        ai_state->offscreen_timer = 10;
        ai_state->flags = AI_STATE_FLAG_ALIVE;
        ai_state->reticle_alpha_i = 0;
        F5_PTR_SET(task_entry->pose_ptr, AiInitVec3, &ai_state->pos);
        ai_state->actor_id = actor_id;
        ai_state->pos = spawn_def->pos;
        pose_set_euler(&ai_state->pos, spawn_def->ax, spawn_def->ay, spawn_def->az);
        ai_state->vel.x = ai_state->vel.y = ai_state->vel.z = 0.0f;
        if (spawn_def->flags & SPAWN_DEF_FLAG_FROM_SPAWNER) {
            ai_state->flags = (ai_state->flags & ~AI_STATE_FLAG_DESPAWN_MASK) | AI_STATE_FLAG_FROM_SPAWNER;
            ai_state->hp = level_obj_get_max_health(spawn_def);
        }
        ai_state->path_alt_mode = 0;
        ai_state->path_mode = 0;
        ai_state->path_state_flags = 0;
        ai_state->has_target = 0;
        ai_state->targeting_enabled = 0;
        ai_state->forced_target_1 = 0;
        ai_state->forced_target_0 = 0;
        ai_state->weapon0_cb = 0;
        ai_state->weapon1_cb = 0;
        ai_state->alert_state = spawn_def->init_alert_state;
        F5_PTR_SET(task_entry->ai_state, void, ai_state);
        spawn_cond = level_obj_get_spawn_cond(spawn_def);
        if (spawn_cond != NULL) {
            if (spawn_cond->despawn_enabled != 0 && ((ai_state->flags ^ AI_STATE_FLAG_FROM_SPAWNER) & AI_STATE_FLAG_FROM_SPAWNER)) {
                ai_state->flags |= AI_STATE_FLAG_DESPAWN_MASK;
            }
            ai_set_faction(ai_state, spawn_cond->faction);
        } else {
            ai_state->faction = 3;
            ai_state->flags |= AI_STATE_FLAG_DESPAWN_MASK;
        }
        F5_PTR_SET(ai_state->extra_data, void, ai_state + 1);
        if (init_callback != NULL) {
            init_callback(task_entry, F5_PTR_GET(ai_state->extra_data, void), callback_data);
        }
        if (g_current_level_id == LEVEL_BONUS_3_SITH) {
            if (spawn_cond->faction != AI_FACTION_ENEMY) {
                ai_state->flags |= AI_STATE_FLAG_ENEMY_SIDE;
            } else {
                ai_state->flags &= ~AI_STATE_FLAG_ENEMY_SIDE;
            }
        } else if (spawn_cond->faction == AI_FACTION_ENEMY) {
            ai_state->flags |= AI_STATE_FLAG_ENEMY_SIDE;
        } else {
            ai_state->flags &= ~AI_STATE_FLAG_ENEMY_SIDE;
        }
        return 1;
    }
    return 0;
}

static inline s32 is_script_var_ref(s32 id) {
    s32 res = 0;
    if (id != 0 && (id & INVALID_IDX_U16) != INVALID_IDX_U16) {
        s32 hi = id >> 16;
        res = (hi == AI_SCRIPT_REF_TYPE_VAR);
    }
    return res;
}

static inline s32 get_script_var_idx(s32 id) {
    return is_script_var_ref(id) ? (id & AI_SCRIPT_VAR_IDX_MASK) : 0;
}

s32 actor_ai_destroy(F5_PTR_CELL(AiDestroyState) *state_ptr) {
    AiDestroyState *ai_state = F5_PTR_GET(*state_ptr, AiDestroyState);

    ai_clear_target(ai_state);
    if (ai_state->path_mode == 1 || ai_state->path_alt_mode == 1) {
        ai_path_occupant_remove(F5_PTR_GET(ai_state->cur_path, AiPathRef), ai_state);
    }
    if ((ai_state->flags ^ AI_STATE_FLAG_FROM_SPAWNER) & AI_STATE_FLAG_FROM_SPAWNER) {
        AiDestroySpawnDef *spawn_def = F5_PTR_GET(ai_state->spawn_def, AiDestroySpawnDef);
        if (spawn_def != NULL) {
            spawn_def->spawn_actor_id = INVALID_IDX_U16;
        }
    }
    if (ai_state->flags & AI_STATE_FLAG_FROM_SPAWNER) {
        AiDestroySpawner *spawner = F5_PTR_GET(ai_state->spawner, AiDestroySpawner);
        if (spawner != NULL) {
            s32 var_idx = get_script_var_idx(spawner->counter_var_ref);
            if (var_idx != 0) {
                g_script_vars[var_idx]--;
            }
        }
    }
    if (ai_state->flags & AI_STATE_FLAG_ALIVE) {
        AiDestroySpawnDef *spawn_def = F5_PTR_GET(ai_state->spawn_def, AiDestroySpawnDef);
        spawn_def->pos_x = ai_state->pos_x;
        spawn_def->pos_y = ai_state->pos_y;
        spawn_def->pos_z = ai_state->pos_z;
        if (ai_state->path_mode == 1) {
            AiSavedPathState *saved_path = level_obj_get_ai_data(spawn_def);
            if (saved_path != NULL) {
                saved_path->path_id.i = F5_PTR_GET(ai_state->cur_path, AiPathRef)->path_id;
                saved_path->path_progress = ai_state->path_dist / F5_PTR_GET(ai_state->path_seg_dists, f32)[ai_state->path_seg_count - 3];
                if (ai_state->speed_locked == 0) {
                    f32 speed;
                    if (ai_state->speed_override != 0) {
                        ai_state->cur_speed = ai_state->base_speed;
                    }
                    speed = ai_state->cur_speed;
                    if (g_is_indoor_sector_level == 0) {
                        speed *= 0.1f;
                    }
                    saved_path->saved_speed = speed;
                }
            }
        }
        spawn_def = F5_PTR_GET(ai_state->spawn_def, AiDestroySpawnDef);
        if (!(spawn_def->flags & SPAWN_DEF_FLAG_NO_GRID_REINSERT)) {
            spawn_grid_insert_obj(spawn_def);
        }
    } else if ((ai_state->flags ^ AI_STATE_FLAG_FROM_SPAWNER) & AI_STATE_FLAG_FROM_SPAWNER) {
        AiDestroySpawnDef *spawn_def = F5_PTR_GET(ai_state->spawn_def, AiDestroySpawnDef);
        if (spawn_def != NULL) {
            spawn_def->flags |= SPAWN_DEF_FLAG_DESTROYED;
        }
    }
    actor_ai_pool_free(F5_PTR_GET(*state_ptr, ActorAiSlotHdr));
    return 1;
}

static inline s32 is_valid_spawn_id(s32 id) {
    return (id != 0 && (id & INVALID_IDX_U16) != INVALID_IDX_U16);
}

static inline s32 is_spawner_var_ref(s32 id) {
    s32 res = 0;
    if (id != 0 && (id & INVALID_IDX_U16) != INVALID_IDX_U16) {
        s32 hi = id >> 16;
        res = (hi == AI_SCRIPT_REF_TYPE_VAR);
    }
    return res;
}

static inline s32 get_spawner_var_idx(s32 id) {
    return is_spawner_var_ref(id) ? (id & AI_SCRIPT_VAR_IDX_MASK) : 0;
}

s32 actor_spawner_trigger(ActorSpawnerDef *spawner_def, s32 entry_index) {

    AiLevelSpawnDef *candidates[16];
    s32 count = 0;
    s32 idx;
    AiLevelSpawnDef *spawn_def;
    AiSpawnScriptDef *spawn_cond;
    s32 actor_id;
    ActorSpawnerEntry *actor_entry;
    s32 var_idx;

    for (idx = 0; idx < 5; idx++) {
        if (is_valid_spawn_id(((s32 *)spawner_def + idx)[13])) {
            candidates[count] = level_obj_get_by_index((u16)((s32 *)spawner_def + idx)[13]);
            if (idx == entry_index) {
                idx = count;
                break;
            }
            count++;
        }
    }
    if (idx >= 5 && entry_index < 0) {
        if (count >= 2) {
            idx = fx_rand_int() % count;
        } else {
            idx = 0;
        }
    }
    if (idx >= 5) {
        return 0;
    }
    spawn_def = candidates[idx];
#ifdef PC_PORT
    /* PC_PORT: If count == 0 or candidate slot was OOB, spawn_def is uninitialized/NULL. */
    if (count == 0 || spawn_def == NULL) {
        return 0;
    }
#endif
    spawn_cond = level_obj_get_spawn_cond(spawn_def);
    if (spawn_cond != NULL && spawn_cond->despawn_enabled != 0 && level_obj_in_despawn_range(&spawn_def->pos) == 0) {
        return 0;
    }
    if (level_obj_check_spawn_cond(candidates[idx]) == 0) {
        return 0;
    }
    actor_id = level_obj_spawn_immediate(candidates[idx]);
    if (actor_id == INVALID_IDX_U16) {
        return 0;
    }
    actor_entry = actor_get_entry(actor_id);
    if (actor_entry == NULL) {
        return 0;
    }
    F5_PTR_SET(F5_PTR_GET(actor_entry->ai_sub, ActorSpawnerAiSub)->spawner, ActorSpawnerDef, spawner_def);
    var_idx = get_spawner_var_idx(spawner_def->counter_var_ref);
    if (var_idx != 0) {
        g_script_vars[var_idx]++;
    }
    return 1;
}

void actor_ai_pool_init(void) {

    F5_PTR_SET(g_actor_ai_pool_full, void, (void *)(0));
    F5_PTR_SET(g_actor_ai_pool_avail, void, (void *)(0));
    ai_path_occupant_pool_init();
}

void actor_ai_pool_shutdown(void) {

    while (((ActorAiPoolLink *)F5_PTR_GET(g_actor_ai_pool_avail, void)) != NULL) {
        ActorAiPoolLink *cur = ((ActorAiPoolLink *)F5_PTR_GET(g_actor_ai_pool_avail, void));
        F5_PTR_SET(g_actor_ai_pool_avail, void, (void *)(F5_PTR_GET(cur->next, struct ActorAiPoolLink)));
        heap_free(cur);
    }
    while (((ActorAiPoolLink *)F5_PTR_GET(g_actor_ai_pool_full, void)) != NULL) {
        ActorAiPoolLink *cur = ((ActorAiPoolLink *)F5_PTR_GET(g_actor_ai_pool_full, void));
        F5_PTR_SET(g_actor_ai_pool_full, void, (void *)(F5_PTR_GET(cur->next, struct ActorAiPoolLink)));
        heap_free(cur);
    }
}

void actor_ai_on_death(AiInitState *ai_state) {

    AiLevelSpawnDef *spawn_def;
    s32 death_script_off;
    AiSpawnScriptDef *spawn_cond;

    if (ai_state != NULL) {
        spawn_def = F5_PTR_GET(ai_state->spawn_def, AiLevelSpawnDef);
        if (spawn_def != NULL) {
            spawn_cond = level_obj_get_spawn_cond(spawn_def);
            if (spawn_cond != NULL) {
                death_script_off = spawn_cond->death_script_off;
                if (death_script_off != 0) {
                    script_eval_rules((u8 *)spawn_def + death_script_off, 0, spawn_def, 0);
                }
            }
        }
    }
    ai_state->flags = ai_state->flags & ~AI_STATE_FLAG_ALIVE;
    actor_entry_mark_dead(actor_get_entry(ai_state->actor_id));
    if (cutscene_actor_whitelist_has(F5_PTR_GET(ai_state->spawn_def, AiLevelSpawnDef)) != 0) {
        cutscene_start_death_cam(F5_PTR_GET(ai_state->spawn_def, AiLevelSpawnDef));
    }
}

void actor_ai_update_sector(AiSectorState *sector_state) {

    f32 world_offset[3];
    f32 sector_coords[3];
    SectorModelInst *model_inst;
    SectorActorEntry *actor_entry;
    WorldSectorOrigin *sector;
    if (g_is_indoor_sector_level != 0) {
        actor_entry = actor_get_entry(sector_state->actor_id);
        if (actor_entry != NULL) {
            model_inst = F5_PTR_GET(actor_entry->model_inst, SectorModelInst);
            if (model_inst != NULL) {
                math_scalar_util_5(model_inst->world_mtx, &F5_PTR_GET(model_inst->model_def, SectorModelDef)->bounds_center, world_offset);
                sector = F5_PTR_GET(F5_PTR_GET(g_world_sector, WorldSectorHolder)->origin, WorldSectorOrigin);
                sector_coords[0] = ((sector_state->pos_x + world_offset[0]) / 10.0f) + sector->origin_x;
                sector_coords[1] = ((sector_state->pos_z + world_offset[2]) / 10.0f) + sector->origin_y;
                sector_coords[2] = (-(sector_state->pos_y + world_offset[1]) / 10.0f) + sector->origin_z;
                F5_PTR_GET(actor_entry->model_inst, SectorModelInst)->sector_id = world_find_sector(sector_coords, INVALID_IDX_U16);
            }
        }
    }
}

void actor_ai_despawn_if_flagged(AiInitState *ai_state) {
    if (ai_state->flags & AI_STATE_FLAG_PENDING_DESPAWN) {
        actor_destroy(ai_state->actor_id);
    }
}

s32 actor_ai_check_active(AiInitState *ai_state) {
    s32 despawn_flag;
    if (ai_state->flags & AI_STATE_FLAG_RANGE_DESPAWN) {
        if (level_obj_in_despawn_range(&ai_state->pos) == 0) {
            s32 next_timer = ai_state->offscreen_timer - 1;
            ai_state->offscreen_timer = next_timer;
            if ((s8)next_timer == 0) {
                return 0;
            }
        } else {
            ai_state->offscreen_timer = 10;
        }
    }
    despawn_flag = ai_state->flags & AI_STATE_FLAG_PENDING_DESPAWN;
    return despawn_flag == 0;
}

void actor_spawner_init(ActorSpawnerInitDef *spawner_init) {

    s32 i = 0;
    s32 mask = 0;
    s32 bit = 1;
    u32 *entry_cursor = spawner_init->words;

    for (; i < 5; i++) {
        s32 ok = (entry_cursor[13] != 0) && ((entry_cursor[13] & INVALID_IDX_U16) != INVALID_IDX_U16);
        if (ok) {
            SpawnerTemplateItem *item = level_obj_get_by_index((u16)entry_cursor[13]);
            mask |= (bit << i);
#ifdef PC_PORT
            /* PC_PORT: Guard NULL if spawner template index is OOB. */
            if (item != NULL) {
                item->flags |= SPAWN_DEF_FLAG_SPAWNER_INIT;
            }
#else
            item->flags |= SPAWN_DEF_FLAG_SPAWNER_INIT;
#endif
        }
        entry_cursor++;
    }
    spawner_init->f.mask = mask;
    if (mask != 0 && spawner_init->f.offset != 0) {
        script_register_deferred((u8 *)spawner_init + spawner_init->f.offset, 0, spawner_init);
    }
}
