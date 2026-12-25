/* Merged Pure-C TU: overlay/actors/actor_crowd_person (5 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"

typedef struct {
    s32 list_0;
    s32 list_enemy_a;
    u8 pad8[8];
    s32 list_ally_a;
    u8 pad14[8];
    s32 list_neutral_a;
    u8 pad20[0x24];
    s32 list_collidable;
    s32 list_enemy_b;
    s32 list_ally_b;
    s32 list_neutral_b;
} CrowdEntityLists;

typedef struct {
    u8 pad0[0x04];
    s32 mesh_data;
} CrowdMeshSlot;

typedef struct {
    u8 pad0[0x18];
    F5_PTR_CELL(CrowdMeshSlot) mesh_slot;
    u8 pad1C[0x20];
    f32 model_scale;
    u8 pad40[0x10];
    f32 bound_radius;
} CrowdModelDef;

typedef struct {
    F5_PTR_CELL(CrowdModelDef) model_def;
    F5_PTR_CELL(void) lod_info;
    u16 flags;
    u8 padA[0x16];
    F5_PTR_CELL(CrowdMeshSlot) active_mesh;
} CrowdModelInst;

typedef struct {
    u8 pad0[0x18];
    f32 alpha;
} CrowdShadow;

typedef struct {
    u8 pad0[0x28];
    f32 scale_x;
    u8 pad2C[0x24];
    u8 lod_data[0x30];
    s32 variant_idx;
    s32 has_weapon;
    u8 pad88[0x20];
    f32 lead_factor;
} CrowdSpawnDef;

typedef struct {
    u8 pad0[0x260];
    f32 dt;
} CrowdDrawCtx;

typedef struct {
    s32 proj_id;
} CrowdDamageMsg;

typedef struct {
    u8 pad0[0x08];
    u32 flags;
    u8 padC[0x224];
    F5_PTR_CELL(CrowdSpawnDef) spawn_def;
} CrowdAiCtx;

typedef struct {
    F5_PTR_CELL(CrowdSpawnDef) spawn_def;
    F5_PTR_CELL(CrowdAiCtx) ai_ctx;
    u8 state_flags;
    u8 variant_idx;
    u8 padA[2];
    f32 bound_radius;
    f32 model_scale;
    F5_PTR_CELL(CrowdShadow) shadow;
    s32 hardpoint_gun;
    union {
        f32 f;
        s32 i;
    } anim_frame;
    f32 anim_speed;
} CrowdState;

typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(CrowdState) state;
    F5_PTR_CELL(void) pose;
    F5_PTR_CELL(CrowdModelInst) model_inst;
    F5_PTR_CELL(CrowdAiCtx) ai_ctx;
    s32 actor_id;
} CrowdActor;

extern u8 g_has_heightmap_terrain;
extern s32 k_str_s_d;
extern s32 k_str_crowd_gn1;
extern u32 k_crowd_model_names[];
extern s32 g_crowd_anim_meshes[][2];
extern CrowdEntityLists g_entity_type_lists;
extern s32 k_crowd_blaster_scale;

extern s32 heap_free();
extern void name_table_entry_walk();
extern void sprintf();
extern CrowdModelDef *hob_model_find();
extern CrowdModelInst *hob_inst_create();
extern s32 hob_inst_destroy();
extern s32 hob_inst_submit_scaled_visible(void *, CrowdModelInst *, void *, f32, f32, s32);
extern s32 hob_inst_get_hardpoint_count();
extern s32 actor_destroy();
extern s32 ai_apply_damage();
extern s32 ai_path_init_from_script();
extern s32 actor_ai_create(void *, void *, void *, s32, void *, s32);
extern s32 actor_ai_destroy();
extern void actor_ai_update_sector();
extern s32 actor_ai_check_active();
extern s32 model_asset_load_by_name();
extern CrowdShadow *shadow_mesh_alloc(f32, f32, s32);
extern s32 shadow_mesh_submit();
extern void actor_list_add();
extern F5_RET_ABI(s16, s32) ai_get_faction();
extern void ai_weapon_init_from_script(void *, void *, s32, f32, f32, f32);
extern s32 ai_acquire_target(void *, u32, u32, f32);
extern s32 ai_is_target_in_alt_cone();
extern void ai_update_weapon(void *, f32, f32, s32);
extern void ai_movement_update(void *, f32);
extern void c_memcpy();
extern void hob_inst_get_hardpoint_indexed(void *, void *, s32, void *, void *, void *, s32);
extern void ai_turn_toward_lead_target(void *, void *, f32, f32);
extern s32 ai_check_line_of_fire();
extern void ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
extern void ai_apply_aim_spread();
void actor_crowd_person_ai_init(CrowdActor *actor);
s32 actor_crowd_person_update(CrowdState *state, CrowdActor *actor, f32 *delta_time);
s32 actor_crowd_person_fire_blaster(CrowdActor *actor);

s32 actor_crowd_person_handler(CrowdActor *actor, u16 msg_id, void *event_data) {
    char model_name_buf[0x80];
    f32 next_frame;
    f32 shadow_radius;
    f32 model_scale;
    s32 proj_id;
    s32 msg;
    u32 model_name;
    s32 frame_idx;
    u32 variant_byte;
    CrowdShadow *shadow;
    void *lod_data;
    CrowdState *state;
    CrowdModelInst *model_inst;
    CrowdShadow *new_shadow;
    CrowdModelDef *model_def;

    msg = msg_id;
    state = F5_PTR_GET(actor->state, CrowdState);
    switch (msg) {
    case ACTOR_MSG_PRELOAD: {
        CrowdSpawnDef *spawn_def = (CrowdSpawnDef *)event_data;
        model_name = k_crowd_model_names[spawn_def->variant_idx];
        if (model_asset_load_by_name(model_name, msg) > 0) {
            for (frame_idx = 0; frame_idx < 2; frame_idx++) {
                if (frame_idx == 0) {
                    name_table_entry_walk(model_name_buf, model_name);
                } else {
                    sprintf(model_name_buf, &k_str_s_d, model_name, frame_idx);
                }
                g_crowd_anim_meshes[spawn_def->variant_idx][frame_idx] = F5_PTR_GET(hob_model_find(model_name_buf)->mesh_slot, CrowdMeshSlot)->mesh_data;
            }
        }
        return 0;
    }
    case ACTOR_MSG_INIT: {
        CrowdSpawnDef *spawn_def = (CrowdSpawnDef *)event_data;
        F5_PTR_SET(state->spawn_def, CrowdSpawnDef, spawn_def);
        variant_byte = F5_U32_B3(&spawn_def->variant_idx);
        state->variant_idx = variant_byte;
        model_inst = hob_inst_create(k_crowd_model_names[state->variant_idx], 0);
        model_def = F5_PTR_GET(model_inst->model_def, CrowdModelDef);
        model_scale = model_def->model_scale * spawn_def->scale_x;
        lod_data = spawn_def->lod_data;
        state->model_scale = model_scale;
        F5_PTR_SET(actor->model_inst, CrowdModelInst, model_inst);
        F5_PTR_SET(model_inst->lod_info, void, lod_data);
        model_inst->flags |= 8;
        state->bound_radius = model_scale * model_def->bound_radius;
        hob_inst_get_hardpoint_count(model_inst, &k_str_crowd_gn1, &state->hardpoint_gun);
        actor_ai_create(&state->ai_ctx, actor, spawn_def, 0, &actor_crowd_person_ai_init, 0);
        ai_path_init_from_script(F5_PTR_GET(state->ai_ctx, CrowdAiCtx), spawn_def);
        actor_ai_update_sector(F5_PTR_GET(state->ai_ctx, CrowdAiCtx));
        if (g_has_heightmap_terrain != 0) {
            shadow_radius = state->bound_radius;
            new_shadow = shadow_mesh_alloc(shadow_radius, shadow_radius, 1);
            F5_PTR_SET(state->shadow, CrowdShadow, new_shadow);
            new_shadow->alpha = 0.5f;
        } else {
            F5_PTR_SET(state->shadow, CrowdShadow, NULL);
        }
    }
    default:
        return 1;
    case ACTOR_MSG_FREE:
        shadow = F5_PTR_GET(state->shadow, CrowdShadow);
        if (shadow != NULL) {
            heap_free(shadow, msg);
        }
        actor_ai_destroy(&state->ai_ctx);
        hob_inst_destroy(F5_PTR_GET(actor->model_inst, CrowdModelInst));
        return 1;
    case ACTOR_MSG_UPDATE:
        if ((actor_crowd_person_update(state, actor, (f32 *)event_data) == 0) || (actor_ai_check_active(F5_PTR_GET(state->ai_ctx, CrowdAiCtx)) == 0)) {
destroy_actor:
            actor_destroy(actor->actor_id);
            return 1;
        }
        return 1;
    case ACTOR_MSG_DRAW: {
        CrowdDrawCtx *draw_ctx = (CrowdDrawCtx *)event_data;
        if (hob_inst_submit_scaled_visible(draw_ctx, F5_PTR_GET(actor->model_inst, CrowdModelInst), F5_PTR_GET(actor->pose, void), state->model_scale, 2.0f * state->model_scale, 3) != 0) {
            if (F5_PTR_GET(state->shadow, CrowdShadow) != NULL) {
                shadow_mesh_submit(draw_ctx, F5_PTR_GET(actor->pose, void), F5_PTR_GET(state->shadow, CrowdShadow), 0xFFFF, 0);
            }
            next_frame = state->anim_frame.f + (state->anim_speed * draw_ctx->dt);
            state->anim_frame.f = next_frame;
            if (next_frame >= 2.0f) {
                state->anim_frame.f = next_frame - 2.0f;
            }
            F5_PTR_GET(F5_PTR_GET(actor->model_inst, CrowdModelInst)->active_mesh, CrowdMeshSlot)->mesh_data = g_crowd_anim_meshes[state->variant_idx][(s32)state->anim_frame.f];
        }
        return 1;
    }
    case ACTOR_MSG_DAMAGE: {
        CrowdDamageMsg *damage_msg = (CrowdDamageMsg *)event_data;
        if (state->state_flags != 4) {
            if (ai_apply_damage(F5_PTR_GET(state->ai_ctx, CrowdAiCtx), damage_msg) == 0) {
                proj_id = damage_msg->proj_id;
                if (proj_id != INVALID_IDX_U16) {
                    actor_destroy(proj_id);
                }
                return 1;
            }
            goto destroy_actor;
        }
        return 1;
    }
    }
}

s32 actor_crowd_person_load_meshes(CrowdSpawnDef *spawn_def) {
    char model_name_buf[0x80];
    u32 model_name;
    s32 frame_idx;

    model_name = k_crowd_model_names[spawn_def->variant_idx];
    if (model_asset_load_by_name(model_name) > 0) {
        for (frame_idx = 0; frame_idx < 2; frame_idx++) {
            if (frame_idx == 0) {
                name_table_entry_walk(model_name_buf, model_name);
            } else {
                sprintf(model_name_buf, &k_str_s_d, model_name, frame_idx);
            }
            g_crowd_anim_meshes[spawn_def->variant_idx][frame_idx] = F5_PTR_GET(hob_model_find(model_name_buf)->mesh_slot, CrowdMeshSlot)->mesh_data;
        }
    }
    return 0;
}

void actor_crowd_person_ai_init(CrowdActor *actor) {
    CrowdState *state = F5_PTR_GET(actor->state, CrowdState);
    ai_weapon_init_from_script(F5_PTR_GET(actor->ai_ctx, CrowdAiCtx), &actor_crowd_person_fire_blaster, 0, 100.0f, 450.0f, 0);
    switch (ai_get_faction(F5_PTR_GET(actor->ai_ctx, CrowdAiCtx))) {
    case AI_FACTION_ALLY:
        actor_list_add(g_entity_type_lists.list_ally_a, actor);
        actor_list_add(g_entity_type_lists.list_ally_b, actor);
        break;
    case AI_FACTION_ENEMY:
        actor_list_add(g_entity_type_lists.list_enemy_a, actor);
        actor_list_add(g_entity_type_lists.list_enemy_b, actor);
        break;
    default:
        actor_list_add(g_entity_type_lists.list_ally_a, actor);
        actor_list_add(g_entity_type_lists.list_neutral_b, actor);
        break;
    }
    actor_list_add(g_entity_type_lists.list_collidable, actor);
    state->state_flags = 1;
    state->anim_frame.i = 0;
    state->anim_speed = 6.0f;
}

s32 actor_crowd_person_update(CrowdState *state, CrowdActor *actor, f32 *delta_time) {
    u8 unused[0xC0];

    ai_movement_update(F5_PTR_GET(state->ai_ctx, CrowdAiCtx), *delta_time);
    if (F5_PTR_GET(state->spawn_def, CrowdSpawnDef)->has_weapon != 0) {
        ai_acquire_target(F5_PTR_GET(state->ai_ctx, CrowdAiCtx), 5, 0, *delta_time);
        if (ai_is_target_in_alt_cone(F5_PTR_GET(state->ai_ctx, CrowdAiCtx), 0) != 0) {
            ai_update_weapon(F5_PTR_GET(state->ai_ctx, CrowdAiCtx), *delta_time, 0, 0);
        }
    }
    return 1;
}

s32 actor_crowd_person_fire_blaster(CrowdActor *actor) {
    s32 hardpoint_pose[0x10];
    f32 range_dist;
    s32 proj_type;
    f32 lead_factor;
    CrowdState *state;

    state = F5_PTR_GET(actor->state, CrowdState);
    if (state->hardpoint_gun >= 0) {
        hob_inst_get_hardpoint_indexed(F5_PTR_GET(actor->model_inst, CrowdModelInst), 0, 0, &state->hardpoint_gun, hardpoint_pose, 0, 0);
    } else {
        c_memcpy(hardpoint_pose, F5_PTR_GET(actor->pose, void), 0x30);
    }
    lead_factor = F5_PTR_GET(F5_PTR_GET(state->ai_ctx, CrowdAiCtx)->spawn_def, CrowdSpawnDef)->lead_factor;
    if (lead_factor > 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(state->ai_ctx, CrowdAiCtx), hardpoint_pose, 100.0f, lead_factor);
    }
    ai_apply_aim_spread(F5_PTR_GET(state->ai_ctx, CrowdAiCtx), hardpoint_pose, 0);
    if (ai_check_line_of_fire(F5_PTR_GET(state->ai_ctx, CrowdAiCtx), hardpoint_pose, 0, &range_dist) != 0) {
        proj_type = 2;
        if (F5_PTR_GET(state->ai_ctx, CrowdAiCtx)->flags & 0x20) {
            proj_type = 3;
        }
        ai_fire_projectile(F5_PTR_GET(state->ai_ctx, CrowdAiCtx), proj_type, hardpoint_pose, &k_crowd_blaster_scale, 1, 100.0f, range_dist);
    }
    return 0;
}
