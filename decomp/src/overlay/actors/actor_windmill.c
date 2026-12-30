/* Merged Pure-C TU: overlay/actors/actor_windmill (2 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "bfn_engine_structs.h"
#include "actor_messages.h"

typedef struct {
    Vec3f v;
    f32 rad;
} WindmillBounds;
typedef struct {
    u32 header;
    u8 mtx34[0x30];
} WindmillMtxBuf;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(WindmillMtxBuf) mtx_buf;
} WindmillBladeNode;
typedef struct {
    u8 pad0[0x8];
    F5_PTR_CELL(WindmillBladeNode) blade_node;
} WindmillPartList;
typedef struct {
    u32 flags;
    Vec3f pos;
} WindmillHitInfo;
typedef struct {
    union {
        f32 f;
        s32 i;
    } dt;
    union {
        s32 attacker_id;
        F5_PTR_CELL(Vec3f) listener_pos;
    } src;
    u16 weapon_type;
    u16 damage;
    s32 pad_0c;
    union {
        Vec3f pos;
        struct {
            u8 pad_00[8];
            F5_PTR_CELL(WindmillHitInfo) hit_info;
        } hit;
    } payload;
    Vec3f rot;
    f32 scale_x;
    u8 pad_2c[0x10];
    u32 obj_flags;
    s32 health;
    u8 rgba[0xC];
    u8 lod_data[0x18];
    s32 rot_var_tag;
} WindmillEventArg;
typedef struct {
    Vec3f pos;
    u8 basis[0x18];
    Vec3f vel;
} WindmillPose;
typedef struct {
    F5_PTR_CELL(BfnHobInst) model_inst;
    F5_PTR_CELL(WindmillEventArg) spawn_def;
    f32 bound_radius;
    f32 model_scale;
    s32 group_idx;
    WindmillPose pose;
    u8 sfx_emitter[0x44];
    u8 sfx_active;
} WindmillState;

extern BfnEntityLists g_entity_type_lists;
extern s32 g_frame_count;
extern s32 g_script_vars[];
extern BfnPlayerCraftMgr g_player_craft_mgr;
extern f32 g_windmill_angles[4];
extern s32 g_windmill_last_frame[4];
extern u8 g_windmill_var_ids[4];
extern s32 g_windmill_group_count;
extern f32 k_sfx_windmill_range;

extern s32 model_asset_load_by_name(const char *);
extern BfnHobInst *hob_inst_create(const char *, s32);
extern void hob_inst_set_destroyed_lod(BfnHobInst *);
extern void actor_list_add(s32, BfnActorEntry *);
extern void static_obj_compute_lighting(WindmillEventArg *, Vec3f *, s32);
extern void hob_inst_set_rgba_clamped(BfnHobInst *, void *);
extern void pose_set_euler(Vec3f *, f32, f32, f32);
extern void pose_to_mtx34_scaled(void *, Vec3f *, f32);
extern void sndRemoveEmitter(void *);
extern void hob_inst_destroy(BfnHobInst *);
extern void spawn_grid_insert_obj(WindmillEventArg *);
extern s32 level_obj_in_despawn_range(Vec3f *);
extern void actor_destroy(s32);
extern s32 hob_inst_submit_visible(WindmillEventArg *, BfnHobInst *, s32, f32, s32);
extern void rot_matrix_y_deg(void *, f32);
extern void spark_burst_spawn(void *, f32, f32, f32, f32, void *, s32, f32);
extern s32 fx_rand_int(void);
extern WindmillBounds *hob_inst_get_bounds(BfnHobInst *);
extern void explosion_cluster_spawn(void *, f32, s32, s32, f32, f32);
extern void dust_cloud_emitter_spawn(Vec3f *, s32, f32, f32, f32, f32);
extern void debris_chunks_spawn_random(Vec3f *, f32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32);
extern void actor_list_remove(s32, BfnActorEntry *);
extern void sound_emitter_start_actor(void *, void *, void *, s32);
extern void sound_emitter_update_actor(void *, void *, void *, s32);
void actor_windmill_update_sfx(WindmillState *sfx_state, WindmillPose *pose, WindmillEventArg *event_data);

static __inline__ s32 is_player(BfnPlayerCraftMgr *g, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (id == g->actor_ids[i]) {
            return 1;
        }
    }
    return 0;
}

static __inline__ s32 unpack_tag(s32 val) {
    s32 ok = (val != 0 && (val & 0xFFFF) != 0xFFFF && (val >> 16) == 3);
    return ok ? (val & 0x7F) : 0;
}

static __inline__ void emit_explosion_fx(BfnHobInst *m, Vec3f *pos, s32 has_debris) {
    F5Vec3fPadded work;
    *(Vec3f *)&work = hob_inst_get_bounds(m)->v;
    explosion_cluster_spawn(&work, 5.0f, 7, 0xE, 0.1f, 0.2f);
    if (has_debris) {
        hob_inst_set_destroyed_lod(m);
    }
    dust_cloud_emitter_spawn(pos, 0xFFFF, 3.5f, 4.2f, 2.0f, 3.0f);
    debris_chunks_spawn_random(pos, 2.0f, 6, 0xA, 10.0f, 5.0f, 2.0f, 1.0f, 5.0f, 2.0f, 20.0f, 8.0f, 0x14, 0x32, m->sector_id);
}

s32 actor_windmill_handler(BfnActorEntry *actor_obj, u16 msg_id, WindmillEventArg *event_data) {
    WindmillState *state = F5_PTR_GET(actor_obj->state, WindmillState);
    s32 i;

    switch (msg_id) {
    case ACTOR_MSG_PRELOAD:
        model_asset_load_by_name("windmill");
        g_windmill_group_count = 0;
        break;
    case ACTOR_MSG_INIT: {
        BfnHobInst *model_inst;
        s32 var_tag;
        u8 tag;
        F5_PTR_SET(state->spawn_def, WindmillEventArg, event_data);
        model_inst = hob_inst_create("windmill", 0);
        F5_PTR_SET(state->model_inst, BfnHobInst, model_inst);
        F5_PTR_SET(actor_obj->model, BfnHobInst, model_inst);
        F5_PTR_SET(actor_obj->pose, WindmillPose, &state->pose);
        model_inst->flags |= 8;
        if ((F5_PTR_GET(state->spawn_def, WindmillEventArg)->obj_flags & 0x2000) != 0) {
            hob_inst_set_destroyed_lod(model_inst);
        } else {
            actor_list_add(g_entity_type_lists.list_collidable, actor_obj);
        }
        actor_list_add(g_entity_type_lists.list_prop, actor_obj);
        static_obj_compute_lighting(F5_PTR_GET(state->spawn_def, WindmillEventArg), &F5_PTR_GET(state->spawn_def, WindmillEventArg)->payload.pos, 0xFFFF);
        hob_inst_set_rgba_clamped(F5_PTR_GET(state->model_inst, BfnHobInst), F5_PTR_GET(state->spawn_def, WindmillEventArg)->rgba);
        state->sfx_active = 0;
        {
            BfnHobInst *inst = F5_PTR_GET(actor_obj->model, BfnHobInst);
            WindmillEventArg *spawn_def = F5_PTR_GET(state->spawn_def, WindmillEventArg);
            BfnHobModelDef *def = F5_PTR_GET(inst->def, BfnHobModelDef);
            f32 scale = def->model_scale * spawn_def->scale_x;
            state->model_scale = scale;
            state->bound_radius = scale * def->bound_radius;
            F5_PTR_SET(inst->lod_dists, void, spawn_def->lod_data);
        }
        state->group_idx = 4;
        var_tag = event_data->rot_var_tag;
        tag = (u8)unpack_tag(var_tag);
        if (tag != 0) {
            for (i = 0; i < 4 && g_windmill_var_ids[i] != tag; i++) {
                if (i >= g_windmill_group_count) {
                    g_windmill_angles[i] = 0.0f;
                    g_windmill_last_frame[i] = 0;
                    g_windmill_var_ids[i] = tag;
                    g_windmill_group_count++;
                    break;
                }
            }
            state->group_idx = i;
        }
        pose_set_euler(&state->pose.pos, event_data->rot.x, event_data->rot.y, event_data->rot.z);
        state->pose.pos = event_data->payload.pos;
        state->pose.vel.x = state->pose.vel.y = state->pose.vel.z = 0.0f;
        pose_to_mtx34_scaled(F5_PTR_GET(state->model_inst, BfnHobInst)->world_mtx, &state->pose.pos, state->model_scale);
        return 1;
    }
    case ACTOR_MSG_FREE:
        if (state->sfx_active != 0) {
            sndRemoveEmitter(state->sfx_emitter);
        }
        hob_inst_destroy(F5_PTR_GET(actor_obj->model, BfnHobInst));
        spawn_grid_insert_obj(F5_PTR_GET(state->spawn_def, WindmillEventArg));
        return 1;
    case ACTOR_MSG_UPDATE:
        i = state->group_idx;
        if (i < 4 && g_windmill_last_frame[i] != g_frame_count) {
            u8 idx = g_windmill_var_ids[i];
            s32 rate = g_script_vars[idx & 0x7F];
            g_windmill_angles[i] += (f32)rate * event_data->dt.f;
            g_windmill_last_frame[i] = g_frame_count;
        }
        if ((F5_PTR_GET(state->spawn_def, WindmillEventArg)->obj_flags & 0x2000) == 0) {
            actor_windmill_update_sfx(state, F5_PTR_GET(actor_obj->pose, WindmillPose), event_data);
        }
        if (level_obj_in_despawn_range(&state->pose.pos) == 0) {
            actor_destroy(actor_obj->id);
        }
        return 1;
    case ACTOR_MSG_DRAW:
        if (hob_inst_submit_visible(event_data, F5_PTR_GET(actor_obj->model, BfnHobInst), 0, state->bound_radius, 3) != 0) {
            if ((F5_PTR_GET(state->spawn_def, WindmillEventArg)->obj_flags & 0x2000) == 0) {
                i = state->group_idx;
                if (i < 4) {
                    rot_matrix_y_deg(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(state->model_inst, BfnHobInst)->node_child, WindmillPartList)->blade_node, WindmillBladeNode)->mtx_buf, WindmillMtxBuf)->mtx34, g_windmill_angles[i]);
                }
            }
        }
        return 1;
    case ACTOR_MSG_DAMAGE: {
        WindmillHitInfo *hit = F5_PTR_GET(event_data->payload.hit.hit_info, WindmillHitInfo);
        if (hit != NULL) {
            spark_burst_spawn(&hit->pos, 0.8f, 1.0f, 2.0f, 0.5f, 0, F5_PTR_GET(actor_obj->model, BfnHobInst)->sector_id, 25.0f);
        }
        F5_PTR_GET(state->spawn_def, WindmillEventArg)->health -= event_data->damage;
        if (F5_PTR_GET(state->spawn_def, WindmillEventArg)->health <= 0) {
            if (state->sfx_active != 0) {
                state->sfx_active = 0;
                sndRemoveEmitter(state->sfx_emitter);
            }
            hob_inst_set_destroyed_lod(F5_PTR_GET(state->model_inst, BfnHobInst));
            F5_PTR_GET(state->spawn_def, WindmillEventArg)->obj_flags |= 0x2000;
            fx_rand_int();
            is_player(&g_player_craft_mgr, event_data->src.attacker_id);
            emit_explosion_fx(F5_PTR_GET(state->model_inst, BfnHobInst), &F5_PTR_GET(state->spawn_def, WindmillEventArg)->payload.pos, 0);
            actor_list_remove(g_entity_type_lists.list_collidable, actor_obj);
        }
        return 1;
    }
    default:
        return 0;
    }
    return 1;
}

void actor_windmill_update_sfx(WindmillState *sfx_state, WindmillPose *pose, WindmillEventArg *event_data) {
    Vec3f *listener_pos;
    Vec3f *actor_pos;
    f32 dist_sq;
    f32 delta;

    listener_pos = F5_PTR_GET(event_data->src.listener_pos, Vec3f);
    actor_pos = &pose->pos;
    dist_sq = actor_pos->x - listener_pos->x;
    dist_sq *= dist_sq;
    delta = actor_pos->y - listener_pos->y;
    dist_sq += delta * delta;
    delta = actor_pos->z - listener_pos->z;
    dist_sq += delta * delta;
    delta = k_sfx_windmill_range;
    delta *= delta;
    if (sfx_state->sfx_active != 0) {
        if (dist_sq > delta + 50.0f) {
            sfx_state->sfx_active = 0;
            sndRemoveEmitter(sfx_state->sfx_emitter);
            return;
        }
        sound_emitter_update_actor(sfx_state->sfx_emitter, pose, &pose->vel, 0xB);
        return;
    }
    if (dist_sq < delta) {
        sfx_state->sfx_active = 1;
        sound_emitter_start_actor(sfx_state->sfx_emitter, pose, &pose->vel, 0xB);
    }
}
