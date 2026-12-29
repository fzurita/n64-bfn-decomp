/* Merged Pure-C TU: overlay/actors/actor_control_core (7 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "f5_shared_types.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

typedef enum CoreBoxFaceAxis {
    CORE_FACE_AXIS_Z = 0,
    CORE_FACE_AXIS_Y = 1,
    CORE_FACE_AXIS_X = 2
} CoreBoxFaceAxis;

typedef struct {
    f32 m[12];
} Mtx3x4;
typedef struct {
    u8 pad0[0x3C];
    f32 model_scale;
} CoreModelDef;
typedef struct {
    u8 pad0[0xC];
    u32 flags;
} CoreModelPart;
typedef struct {
    u32 header;
    u8 mtx34[0x30];
} CoreMtxBuf;
typedef struct {
    F5_PTR_CELL(CoreModelDef) model_def;
    F5_PTR_CELL(void) lod_info;
    u8 pad8[0x14];
    F5_PTR_CELL(CoreMtxBuf) mtx_buf;
    F5_PTR_CELL(CoreModelPart) part;
    Mtx3x4 world_mtx;
} CoreModelInst;
typedef struct {
    Vec3f pos;
    f32 rad_sq;
} CoreBounds;
typedef struct {
    u8 pad0[0x8];
    u16 weapon_type;
    u8 padA[0x6];
    Vec3f pos;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    f32 scale_x;
    u8 pad2C[0x10];
    u32 obj_flags;
    u8 pad40[0xC];
    F5_PTR_CELL(const char) model_name;
    u8 lod_data[0x10];
} CoreEventArg;
typedef struct {
    F5_PTR_CELL(CoreEventArg) spawn_def;
    u8 inst_mem[0x98];
    f32 model_scale;
    f32 bound_radius;
    Vec3f pos;
    u8 pose_basis[0x18];
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    Vec3f bound_center;
} ControlCoreState;
typedef struct {
    s32 actor_flags;
    F5_PTR_CELL(ControlCoreState) state;
    F5_PTR_CELL(Vec3f) pose;
    F5_PTR_CELL(CoreModelInst) model_inst;
    s32 actor_type;
    s32 actor_id;
} ControlCoreActor;
typedef struct {
    s32 spark_actor_id;
    u16 static_obj_id;
    u16 hit_count;
    s8 destroyed;
    u8 pad9[3];
} CoreTargetEntry;
typedef struct {
    u16 static_obj_id;
    u8 target_idx;
    u8 pad[0x3D];
} CoreSparkInitMsg;
typedef struct {
    u8 pad0[0x68];
    Vec3f bbox_min;
    Vec3f bbox_max;
} BboxModelDefA;
typedef struct {
    F5_PTR_CELL(BboxModelDefA) model_def;
    u8 pad4[0x20];
    f32 m[3][3];
} BboxModelInstA;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} SparkWorkVec;
typedef struct {
    Vec3f pos;
    Vec3f axis1;
    Vec3f axis2;
} SparkBboxPose;
typedef struct {
    u16 target_idx;
    u16 static_obj_id;
    f32 spark_timer;
} CoreSparkState;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(CoreSparkState) state;
    u8 pad8[0xC];
    s32 actor_id;
} CoreSparkActor;
typedef struct {
    u8 pad0[4];
    Vec3f pos;
    Vec3f fwd;
} CoreSparkPose;
typedef struct {
    u8 pad0[0x18];
    F5_PTR_CELL(CoreSparkPose) pose;
} CoreSparkActorInit;
typedef struct {
    u8 pad0[6];
    s16 hit_count;
    u8 destroyed;
    u8 pad9[3];
} CoreTargetSpark;
typedef struct {
    u8 pad0[0x68];
    Vec3f bbox_min;
    Vec3f bbox_max;
} BboxModelDefB;
typedef struct {
    F5_PTR_CELL(BboxModelDefB) model_def;
    u8 pad4[0x20];
    f32 m[3][3];
} BboxModelInstB;
typedef struct {
    Vec3f pos;
    Vec3f dir1;
    Vec3f dir2;
    Vec3f scale;
} BboxWorldPose;
typedef struct {
    u8 b[4];
} CoreSparkColor;
typedef struct {
    CoreSparkColor color;
    u8 pad4[0x3C];
} CoreSparkColorBuf;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad30[0x10];
} CoreHitPoseBuf;
typedef struct {
    Vec3f scale;
    u8 padC[0x34];
} CoreHitScaleBuf;
typedef struct {
    u8 pad0[0xC];
    f32 rad_sq;
    F5_PTR_CELL(const u8) model_name;
    u8 pad14[2];
    u8 flags;
    u8 pad17[5];
} CoreStaticEnt;
typedef struct {
    u8 pad0[0x3C];
    u32 obj_flags;
    s32 health;
    u8 pad44[0x24];
    s32 keep_coll;
} CoreStaticDef;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(void) hob_inst;
    f32 destroy_timer;
} CoreLruEntry;
typedef struct {
    u8 pad0[0xC];
    Vec3f fwd;
} CoreCamState;
typedef struct {
    u8 pad0[4];
    s32 attacker_id;
    u8 pad8[2];
    u16 damage;
    u8 padC[0x40];
    F5_PTR_CELL(const char) model_name;
    u8 pad50[0x210];
    f32 dt;
} CoreStaticEventArg;
typedef struct {
    u8 pad0[0x10];
    u16 core_kills;
} CoreMissionOutcome;

extern u32 g_entity_list_units;
extern u8 g_is_cutscene_active;
extern s32 g_entity_list_targetable;
extern CoreSparkColor k_actor_ctrl_green_rgba;
extern s32 g_ion_spark_green_pal;
extern F5_PTR_CELL(CoreStaticEnt) g_actor_entries;
extern F5_PTR_CELL(void) g_map_obj_defs;
extern s32 g_player_actor_id;
extern CoreMissionOutcome g_mission_outcome;

extern s32 sprintf(char *, const char *, ...);
extern void *hob_model_find_simple(const char *);
extern CoreModelInst *hob_inst_create_simple(void *, void *);
extern void pose_set_euler(Vec3f *, f32, f32, f32);
extern CoreBounds *hob_inst_get_bounds(CoreModelInst *);
extern CoreModelInst *hob_inst_create(const char *, s32);
extern void coll_mesh_register(s32, CoreModelInst *);
extern void hob_inst_destroy(CoreModelInst *);
extern s32 string_compare_strlen_bound(const char *, const char *);
extern s32 actor_create(void (*)(void), void *, s32, s32);
extern void coll_mesh_remove_by_id(s32);
extern void spawn_grid_insert_obj(CoreEventArg *);
extern void hob_inst_submit_visible(CoreEventArg *, CoreModelInst *, Vec3f *, f32, s32);
extern void mtx34_transform_point(void *, void *, void *);
extern void mtx_inverse_3x3(void *, void *);
extern f32 vec3_length(Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern s32 fx_rand_int(void);
extern f32 fx_rand_float(void);
extern void ion_flash_spawn(void *, f32, f32, s32);
extern f32 vec3_normalize(void *);
extern void basis_orthonormalize(void *);
extern void ion_spark_spawn(void *, f32, void *);
extern void smoke_column_spawn_burst(void *, f32, void *, f32, void *, s32);
extern void vec3_perpendicular(void *, void *);
extern f32 fx_dist_to_camera(void *);
extern s32 hob_inst_set_destroyed_lod(void *);
extern s32 model_flares_detach(void *);
extern s32 shockwave_spawn_raw(s32, Vec3f *, s32, f32, f32, f32);
extern s32 explosion_cluster_spawn(Vec3f *, f32, s32, s32, f32, f32);
extern s32 shockwave_spawn(s32, Vec3f *, s32, s32, f32, f32, f32, f32);
extern s32 explosion_spawn(Vec3f *, f32, s32, f32, s32);
extern s32 sound_play_3d_weapon_sfx(CoreStaticEnt *, s32);
s32 actor_control_core_spark_handler(CoreSparkActor *actor_obj, u16 msg_id, void *event_data);
void hob_inst_get_world_bbox_pose(BboxModelInstB *bounds, BboxWorldPose *pose);

extern CoreTargetEntry g_control_core_targets[];
extern s32 model_asset_load_by_name(void *);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern u32 actor_list_add(u32, void *);
extern void weapon_hit_fx_spawn(void *, s32);
extern void *camera_get_active(s32);
extern void actor_destroy(u32);
extern CoreLruEntry *static_obj_get_cache_entry(u32);

static __inline__ void copy_vec3(Vec3f *dst, Vec3f *src) {
    *dst = *src;
}

s32 actor_control_core_handler(ControlCoreActor *actor_obj, u16 msg_id, CoreEventArg *event_data) {

    ControlCoreState *state = F5_PTR_GET(actor_obj->state, ControlCoreState);

    switch (msg_id) {
    case ACTOR_MSG_PRELOAD: {
        char buf[0x40];
        sprintf(buf, "cg%s", F5_PTR_GET(event_data->model_name, const char));
        model_asset_load_by_name(buf);
        return 0;
    }
    case ACTOR_MSG_INIT: {
        CoreModelInst *model_inst;
        CoreBounds *bounds;
        F5_PTR_SET(state->spawn_def, CoreEventArg, event_data);
        model_inst = hob_inst_create_simple(hob_model_find_simple(F5_PTR_GET(event_data->model_name, const char)), state->inst_mem);
        F5_PTR_SET(actor_obj->model_inst, CoreModelInst, model_inst);
        state->model_scale = F5_PTR_GET(model_inst->model_def, CoreModelDef)->model_scale * event_data->scale_x;
        F5_PTR_SET(actor_obj->pose, Vec3f, &state->pos);
        pose_set_euler(&state->pos, event_data->rot_x, event_data->rot_y, event_data->rot_z);
        state->pos = event_data->pos;
        state->vel_x = state->vel_y = state->vel_z = 0.0f;
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(actor_obj->model_inst, CoreModelInst)->mtx_buf, CoreMtxBuf)->mtx34, F5_PTR_GET(actor_obj->pose, Vec3f), state->model_scale);
        F5_PTR_SET(F5_PTR_GET(actor_obj->model_inst, CoreModelInst)->lod_info, void, event_data->lod_data);
        bounds = hob_inst_get_bounds(F5_PTR_GET(actor_obj->model_inst, CoreModelInst));
        copy_vec3(&state->bound_center, &bounds->pos);
        state->bound_radius = bounds->rad_sq;
        {
            u32 *part_flags = &F5_PTR_GET(F5_PTR_GET(actor_obj->model_inst, CoreModelInst)->part, CoreModelPart)->flags;
            *part_flags |= 8;
        }
        state->bound_radius = sqrtf(state->bound_radius);
        actor_list_add(g_entity_list_units, actor_obj);
        if (g_is_cutscene_active == 0) {
            char buf[0x40];
            CoreModelInst *cg;
            sprintf(buf, "cg%s", F5_PTR_GET(event_data->model_name, const char));
            cg = hob_inst_create(buf, 0);
            if (cg != NULL) {
                cg->world_mtx = F5_PTR_GET(actor_obj->model_inst, CoreModelInst)->world_mtx;
                coll_mesh_register(actor_obj->actor_id, cg);
                hob_inst_destroy(cg);
            }
            if (string_compare_strlen_bound(F5_PTR_GET(event_data->model_name, const char), "core") == 0) {
                CoreSparkInitMsg msg;
                s32 i;
                for (i = 0; i < 5; i++) {
                    if (i != 2) {
                        g_control_core_targets[i].hit_count = 0;
                        msg.static_obj_id = g_control_core_targets[i].static_obj_id;
                        msg.target_idx = i;
                        g_control_core_targets[i].spark_actor_id = actor_create(actor_control_core_spark_handler, &msg, 1, 0x64);
                    }
                }
            }
        }
        return 1;
    }
    case ACTOR_MSG_FREE:
        if (g_is_cutscene_active == 0) {
            coll_mesh_remove_by_id(actor_obj->actor_id);
        }
        hob_inst_destroy(F5_PTR_GET(actor_obj->model_inst, CoreModelInst));
        if ((F5_PTR_GET(state->spawn_def, CoreEventArg)->obj_flags & 0xC00) == 0) {
            spawn_grid_insert_obj(F5_PTR_GET(state->spawn_def, CoreEventArg));
        }
        return 1;
    case ACTOR_MSG_DRAW:
        hob_inst_submit_visible(event_data, F5_PTR_GET(actor_obj->model_inst, CoreModelInst), &state->bound_center, state->bound_radius, 3);
        return 1;
    case ACTOR_MSG_DAMAGE:
        if (event_data->weapon_type != INVALID_IDX_U16) {
            weapon_hit_fx_spawn(event_data, 0);
        }
        return 1;
    }
    return 1;
}

void hob_inst_get_local_bbox_extents(BboxModelInstA *model_inst, void *pose, Vec3f *out_extents, Vec3f *out_center) {

    F5Vec3fPadded inv_mtx;
    F5Vec3fPadded pose_mtx;
    F5Vec3fPadded world_min;
    F5Vec3fPadded world_max;
    f32 (*m)[3] = model_inst->m;
    BboxModelDefA *model_def = F5_PTR_GET(model_inst->model_def, BboxModelDefA);
    Vec3f *bbox_min = &model_def->bbox_min;
    Vec3f *bbox_max;

    mtx34_transform_point(m, bbox_min, &world_min);
    bbox_max = &model_def->bbox_max;
    mtx34_transform_point(m, bbox_max, &world_max);

    out_extents->x = (bbox_max->x - bbox_min->x) * sqrtf((m[0][0] * m[0][0]) + (m[1][0] * m[1][0]) + (m[2][0] * m[2][0]));
    out_extents->y = (bbox_max->y - bbox_min->y) * sqrtf((m[0][1] * m[0][1]) + (m[1][1] * m[1][1]) + (m[2][1] * m[2][1]));
    out_extents->z = (bbox_max->z - bbox_min->z) * sqrtf((m[0][2] * m[0][2]) + (m[1][2] * m[1][2]) + (m[2][2] * m[2][2]));

    if (out_center != NULL) {
        out_center->x = world_min.x + ((world_max.x - world_min.x) * 0.5f);
        out_center->y = world_min.y + ((world_max.y - world_min.y) * 0.5f);
        out_center->z = world_min.z + ((world_max.z - world_min.z) * 0.5f);
        pose_to_mtx34_scaled(&pose_mtx, pose, 1.0f);
        mtx_inverse_3x3(&inv_mtx, &pose_mtx);
        mtx34_transform_point(&inv_mtx, out_center, out_center);
    }
}

void control_core_pick_spark_point(void *model_inst, SparkBboxPose *bbox_pose, Vec3f *out_world_pt, Vec3f *out_local_pt, f32 face_inset) {

    SparkWorkVec extents_dir;
    SparkWorkVec local_pt;
    SparkWorkVec local_center;
    f32 mtx[16];
    Vec3f *cam;
    f32 dot_z, dot_y, dot_x;

    cam = camera_get_active(0);
    extents_dir.v.x = bbox_pose->pos.x - cam->x;
    extents_dir.v.y = bbox_pose->pos.y - cam->y;
    extents_dir.v.z = bbox_pose->pos.z - cam->z;
    dot_z = vec3_length(&extents_dir.v);
    if (dot_z == 0.0f) {
        *out_world_pt = bbox_pose->pos;
        return;
    }
    extents_dir.v.x /= dot_z;
    extents_dir.v.y /= dot_z;
    extents_dir.v.z /= dot_z;
    dot_z = three_component_dot_product(&bbox_pose->axis1, &extents_dir.v);
    dot_y = three_component_dot_product(&bbox_pose->axis2, &extents_dir.v);
    vec3_cross(&local_pt.v, &bbox_pose->axis2, &bbox_pose->axis1);
    dot_x = three_component_dot_product(&local_pt.v, &extents_dir.v);
    hob_inst_get_local_bbox_extents(model_inst, bbox_pose, &extents_dir.v, &local_center.v);
    switch ((s16)(fx_rand_int() % 3)) {
    case CORE_FACE_AXIS_Z:
        local_pt.v.x = (fx_rand_float() - 0.5f) * 2.0f * (extents_dir.v.x * 0.5f * face_inset);
        local_pt.v.y = (fx_rand_float() - 0.5f) * 2.0f * (extents_dir.v.y * 0.5f * face_inset);
        if (dot_z >= 0.0f) {
            local_pt.v.z = extents_dir.v.z * -0.5f * face_inset;
        } else {
            local_pt.v.z = extents_dir.v.z * 0.5f * face_inset;
        }
        break;
    case CORE_FACE_AXIS_Y:
        local_pt.v.x = (fx_rand_float() - 0.5f) * 2.0f * (extents_dir.v.x * 0.5f * face_inset);
        if (dot_y >= 0.0f) {
            local_pt.v.y = extents_dir.v.y * -0.5f * face_inset;
        } else {
            local_pt.v.y = extents_dir.v.y * 0.5f * face_inset;
        }
        local_pt.v.z = (fx_rand_float() - 0.5f) * 2.0f * (extents_dir.v.z * 0.5f * face_inset);
        break;
    case CORE_FACE_AXIS_X:
        if (dot_x >= 0.0f) {
            local_pt.v.x = extents_dir.v.x * -0.5f * face_inset;
        } else {
            local_pt.v.x = extents_dir.v.x * 0.5f * face_inset;
        }
        local_pt.v.y = (fx_rand_float() - 0.5f) * 2.0f * (extents_dir.v.y * 0.5f * face_inset);
        local_pt.v.z = (fx_rand_float() - 0.5f) * 2.0f * (extents_dir.v.z * 0.5f * face_inset);
        break;
    }
    local_pt.v.x = local_center.v.x + local_pt.v.x;
    local_pt.v.y = local_center.v.y + local_pt.v.y;
    local_pt.v.z = local_center.v.z + local_pt.v.z;
    if (out_local_pt != NULL) {
        *out_local_pt = local_pt.v;
    }
    pose_to_mtx34_scaled(mtx, bbox_pose, 1.0f);
    mtx34_transform_point(mtx, &local_pt.v, out_world_pt);
}

s32 actor_control_core_spark_handler(CoreSparkActor *actor_obj, u16 msg_id, void *event_data) {

    s32 bbox_pose[0x10];
    s32 spark_pos[0x10];
    CoreSparkState *spark_state = F5_PTR_GET(actor_obj->state, CoreSparkState);

    switch (msg_id) {
    case ACTOR_MSG_INIT:
        spark_state->target_idx = ((CoreSparkInitMsg *)event_data)->target_idx;
        spark_state->spark_timer = 0.0f;
        spark_state->static_obj_id = ((CoreSparkInitMsg *)event_data)->static_obj_id;
        actor_list_add(g_entity_list_targetable, actor_obj);
        return 1;
    case ACTOR_MSG_FREE:
        return 1;
    case ACTOR_MSG_UPDATE: {
        CoreTargetSpark *tbl = (CoreTargetSpark *)g_control_core_targets;
        CoreTargetSpark *target = &tbl[spark_state->target_idx];
        if (target->destroyed != 0) {
            actor_destroy(actor_obj->actor_id);
        } else if (target->hit_count != 0) {
            spark_state->spark_timer -= *(f32 *)event_data;
            if (spark_state->spark_timer <= 0.0f) {
                if (spark_state->target_idx != 4) {
                    spark_state->spark_timer = 2.0f / (f32)tbl[spark_state->target_idx].hit_count;
                    if (spark_state->spark_timer < 0.04f) {
                        spark_state->spark_timer = 0.04f;
                    }
                } else {
                    s16 hit_tier = tbl[spark_state->target_idx].hit_count / 10;
                    if (hit_tier != 0) {
                        spark_state->spark_timer = 2.0f / (f32)hit_tier;
                    } else {
                        spark_state->spark_timer = 1.0f;
                    }
                    if (spark_state->spark_timer < 0.04f) {
                        spark_state->spark_timer = 0.04f;
                    }
                }
                {
                    CoreLruEntry *cache_entry = static_obj_get_cache_entry(spark_state->static_obj_id);
                    if (cache_entry != NULL) {
                        hob_inst_get_world_bbox_pose(F5_PTR_GET(cache_entry->hob_inst, BboxModelInstB), (BboxWorldPose *)bbox_pose);
                        control_core_pick_spark_point(F5_PTR_GET(cache_entry->hob_inst, void), (SparkBboxPose *)bbox_pose, (Vec3f *)spark_pos, 0, 0.98f);
                        ion_flash_spawn(spark_pos, 0.03f, 0.055f, 0);
                    }
                }
            }
        }
        return 1;
    }
    case ACTOR_MSG_DRAW:
        return 1;
    default:
        return 1;
    }
}

void hob_inst_get_world_bbox_pose(BboxModelInstB *model_inst, BboxWorldPose *pose) {
    F5Vec3fPadded world_min;
    F5Vec3fPadded world_max;
    f32 (*m)[3] = model_inst->m;
    BboxModelDefB *model_def = F5_PTR_GET(model_inst->model_def, BboxModelDefB);
    Vec3f *bbox_min = &model_def->bbox_min;
    Vec3f *bbox_max;

    mtx34_transform_point(m, bbox_min, &world_min);
    bbox_max = &model_def->bbox_max;
    mtx34_transform_point(m, bbox_max, &world_max);

    pose->dir1.x = m[0][2];
    pose->dir1.y = m[1][2];
    pose->dir1.z = m[2][2];
    vec3_normalize(&pose->dir1);

    pose->dir2.x = m[0][1];
    pose->dir2.y = m[1][1];
    pose->dir2.z = m[2][1];
    vec3_normalize(&pose->dir2);

    pose->scale.x = (bbox_max->x - bbox_min->x) * sqrtf((m[0][0] * m[0][0]) + (m[1][0] * m[1][0]) + (m[2][0] * m[2][0]));
    pose->scale.y = (bbox_max->y - bbox_min->y) * sqrtf((m[0][1] * m[0][1]) + (m[1][1] * m[1][1]) + (m[2][1] * m[2][1]));
    pose->scale.z = (bbox_max->z - bbox_min->z) * sqrtf((m[0][2] * m[0][2]) + (m[1][2] * m[1][2]) + (m[2][2] * m[2][2]));

    pose->pos.x = world_min.x + ((world_max.x - world_min.x) * 0.5f);
    pose->pos.y = world_min.y + ((world_max.y - world_min.y) * 0.5f);
    pose->pos.z = world_min.z + ((world_max.z - world_min.z) * 0.5f);
}

const u32 k_ro_green_rgba_word[1] = { 0x00FF00FFU };

static __inline__ void vec_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void control_core_spawn_hit_sparks(CoreSparkActorInit *hit_event, s32 target_idx) {
    CoreSparkColorBuf spark_color;
    CoreHitPoseBuf burst_pose;
    CoreHitScaleBuf burst_scale;
    f32 cam_scale;
    f32 width_scale;
    CoreSparkPose *hit_pose;

    spark_color.color = k_actor_ctrl_green_rgba;
    ion_spark_spawn(&F5_PTR_GET(hit_event->pose, CoreSparkPose)->pos, 0.01f, &spark_color);
    cam_scale = fx_dist_to_camera(&F5_PTR_GET(hit_event->pose, CoreSparkPose)->pos);
    if (cam_scale < 16.0f) {
        cam_scale = 1.0f;
    } else {
        cam_scale *= 0.0625f;
        if (cam_scale > 6.0f) {
            cam_scale = 6.0f;
        }
    }
    hit_pose = F5_PTR_GET(hit_event->pose, CoreSparkPose);
    burst_pose.pos = hit_pose->pos;
    burst_pose.fwd.x = -hit_pose->fwd.x;
    burst_pose.fwd.y = -hit_pose->fwd.y;
    burst_pose.fwd.z = -hit_pose->fwd.z;
    vec3_perpendicular(&burst_pose.up, &burst_pose.fwd);
    width_scale = 2.0f * cam_scale;
    burst_pose.vel.x = 0;
    burst_pose.vel.y = 0;
    burst_pose.vel.z = 0;
    burst_scale.scale.x = width_scale;
    burst_scale.scale.z = width_scale;
    burst_scale.scale.y = cam_scale * 4.0f;
    basis_orthonormalize(&burst_pose);
    vec_set(&burst_scale.scale, 8.0f, 8.0f, 8.0f);
    smoke_column_spawn_burst(&burst_pose, 1.0f, &burst_scale, cam_scale, &g_ion_spark_green_pal, 0xFFFF);
}

s32 static_obj_control_core_handler(s32 actor_obj, u16 msg_id, CoreStaticEventArg *event_data) {

    CoreLruEntry *cache_entry;

    CoreStaticEnt *static_ent = &F5_PTR_GET(g_actor_entries, CoreStaticEnt)[actor_obj];
    CoreStaticDef *static_def = F5_PTR_IDX_LOAD(F5_PTR_GET(g_map_obj_defs, void), actor_obj, CoreStaticDef);

    switch (msg_id) {
    case ACTOR_MSG_PRELOAD:
        model_asset_load_by_name(F5_PTR_GET(event_data->model_name, const char));
        return 0;
    case ACTOR_MSG_INIT: {
        static_ent->flags |= 0x10;
        if (static_def->obj_flags & 0x2000) {
            static_ent->flags &= 0xF0;
            cache_entry = static_obj_get_cache_entry(actor_obj);
            if (cache_entry != NULL && hob_inst_set_destroyed_lod(F5_PTR_GET(cache_entry->hob_inst, void)) != 0) {
                static_ent->flags |= 2;
                if (static_def->keep_coll != 0) {
                    static_ent->flags |= 1;
                }
                model_flares_detach(F5_PTR_GET(cache_entry->hob_inst, void));
            }
        }
        if (string_compare_strlen_bound(F5_PTR_GET(static_ent->model_name, const u8), "tractor01_ft") == 0 ||
            string_compare_strlen_bound(F5_PTR_GET(static_ent->model_name, const u8), "tractor02_ft") == 0 ||
            string_compare_strlen_bound(F5_PTR_GET(static_ent->model_name, const u8), "tractor04_ft") == 0) {
            u32 ci = F5_PTR_GET(static_ent->model_name, const u8)[8] - '1';
            g_control_core_targets[ci].static_obj_id = actor_obj;
            if (static_def->obj_flags & 0x2000) {
                g_control_core_targets[ci].destroyed = 1;
            } else {
                g_control_core_targets[ci].destroyed = 0;
            }
        } else if (string_compare_strlen_bound(F5_PTR_GET(static_ent->model_name, const u8), "deckbase2") == 0) {
            g_control_core_targets[4].static_obj_id = actor_obj;
            if (static_def->obj_flags & 0x2000) {
                g_control_core_targets[4].destroyed = 1;
            } else {
                g_control_core_targets[4].destroyed = 0;
            }
        }
        return 1;
    }
    case ACTOR_MSG_DRAW: {
        cache_entry = static_obj_get_cache_entry(actor_obj);
        cache_entry->destroy_timer -= event_data->dt;
        if (cache_entry->destroy_timer <= 0.0f) {
            static_ent->flags &= 0xE0;
            if (hob_inst_set_destroyed_lod(F5_PTR_GET(cache_entry->hob_inst, void)) != 0) {
                static_ent->flags |= 2;
                if (static_def->keep_coll != 0) {
                    static_ent->flags |= 1;
                }
                model_flares_detach(F5_PTR_GET(cache_entry->hob_inst, void));
            }
        }
        return 1;
    }
    case ACTOR_MSG_DAMAGE: {
        s32 is_core = 0;
        s32 idx;
        u16 id = actor_obj;
        if (g_control_core_targets[0].static_obj_id == id) {
            idx = 0;
            is_core = 1;
        } else if (g_control_core_targets[1].static_obj_id == id) {
            idx = 1;
            is_core = 1;
        } else if (g_control_core_targets[3].static_obj_id == id) {
            idx = 3;
            is_core = 1;
        } else if (g_control_core_targets[4].static_obj_id == id) {
            idx = 4;
            is_core = 1;
        }
        if (static_def->health <= 0) {
            is_core = 0;
        }
        if (!is_core) {
            weapon_hit_fx_spawn(event_data, 0);
        } else {
            g_control_core_targets[idx].hit_count++;
            control_core_spawn_hit_sparks((CoreSparkActorInit *)event_data, idx);
        }
        if (static_def->health > 0) {
            static_def->health -= event_data->damage;
            if (static_def->health <= 0) {
                Vec3f pos;
                cache_entry = static_obj_get_cache_entry(actor_obj);
                if (cache_entry != NULL) {
                    cache_entry->destroy_timer = 0.4f;
                    static_ent->flags |= 8;
                }
                static_def->obj_flags |= 0x2000;
                if (static_def->keep_coll == 0) {
                    static_ent->flags &= 0xFE;
                }
                hob_inst_get_world_bbox_pose(F5_PTR_GET(static_obj_get_cache_entry(actor_obj)->hob_inst, BboxModelInstB), (BboxWorldPose *)&pos);
                if (is_core) {
                    if (g_control_core_targets[idx].spark_actor_id != INVALID_IDX_U16) {
                        g_control_core_targets[idx].destroyed = 1;
                        actor_destroy(g_control_core_targets[idx].spark_actor_id);
                        g_control_core_targets[idx].spark_actor_id = 0xFFFF;
                    }
                    if (idx == 4) {
                        f32 rad = sqrtf(static_ent->rad_sq);
                        Vec3f blast_pos;
                        CoreCamState *cam;
                        Vec3f *p = &pos;
                        shockwave_spawn_raw(0x8002, p, 0, 0.6f, 1.0f, 0.8f);
                        rad *= 0.5f;
                        explosion_cluster_spawn(p, rad, 0xE, 0x16, 1.5f, 2.0f);
                        shockwave_spawn(1, p, 0, 0, 40.0f, 200.0f, 1.0f, 1.0f);
                        cam = camera_get_active(0);
                        blast_pos.x = pos.x - cam->fwd.x * rad;
                        blast_pos.y = p->y - cam->fwd.y * rad;
                        blast_pos.z = p->z - cam->fwd.z * rad;
                    } else {
                        goto normal_exp;
                    }
                } else {
                normal_exp:
                    {
                        f32 rad = sqrtf(static_ent->rad_sq);
                        Vec3f blast_pos;
                        CoreCamState *cam;
                        Vec3f *p = &pos;
                        shockwave_spawn_raw(0x8002, p, 0, 0.6f, 1.0f, 0.8f);
                        rad *= 0.5f;
                        explosion_cluster_spawn(p, rad, 0xA, 0x10, 0.5f, 1.0f);
                        cam = camera_get_active(0);
                        blast_pos.x = pos.x - cam->fwd.x * rad;
                        blast_pos.y = p->y - cam->fwd.y * rad;
                        blast_pos.z = p->z - cam->fwd.z * rad;
                        explosion_spawn(&blast_pos, rad * 0.05f, 1, 0.3f, -1);
                    }
                }
                sound_play_3d_weapon_sfx(static_ent, 0x30);
                {
                    s32 player_id = g_player_actor_id;
                    if (event_data->attacker_id == player_id) {
                        g_mission_outcome.core_kills++;
                    }
                }
            }
        }
        break;
    }
    default:
        return 0;
    }
    return 1;
}
