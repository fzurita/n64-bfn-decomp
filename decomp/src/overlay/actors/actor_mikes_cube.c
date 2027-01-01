#include "types.h"
#include "bfn_engine_structs.h"
#include "actor_messages.h"
#include "bfn_globals.h"

typedef struct {
    Vec3f pos;
    f32 fwd_x;
    f32 fwd_y;
    f32 fwd_z;
    f32 up_x;
    f32 up_y;
    f32 up_z;
    Vec3f vel;
    F5_PTR_CELL(BfnHobInst) model;
    s32 flags;
    f32 anim_timer;
    f32 health;
} MikesCubeState; /* sizeof == 0x40 */

typedef struct {
    f32 dt;
    u8 pad_04[8];
    Vec3f knock;
} CubeEventArg;

extern void *heap_alloc(s32, s32);
extern BfnHobInst *hob_inst_create(const char *, s32);
extern void hob_inst_destroy(BfnHobInst *);
extern Vec3f *hob_inst_get_bounds(BfnHobInst *);
extern F5_RET_ABI(s32, s16) world_find_sector(Vec3f *, F5_RET_ABI(u16, s32));
extern void actor_list_add(s32, BfnActorEntry *);
extern void actor_coll_slide_move(s32, BfnHobInst *, MikesCubeState *, f32, f32);
extern void anim_apply_pose_blend(BfnHobInst *, f32, f32, f32, s32);
extern f32 anim_get_start_frame(BfnHobInst *);
extern f32 anim_get_end_frame(BfnHobInst *);

extern BfnEntityLists g_entity_type_lists;
extern F5_PTR_CELL(void) g_world_sector;
extern s32 g_mikes_cube_anim_inited;
extern f32 g_mikes_cube_phase;
extern F5_PTR_CELL(BfnPlayerCraftSlot) g_player_ship;
extern f32 g_mikes_cube_anim_frame;

static __inline__ void cube_vec3_scale(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

s32 actor_mikes_cube_handler(BfnActorEntry *actor_obj, u16 msg_id, CubeEventArg *event_data) {
    F5Vec3fPadded sector_pos;
    F5Vec3fPadded bounds_pos;
    MikesCubeState *data = F5_PTR_GET(actor_obj->state, MikesCubeState);

    switch (msg_id) {
    case ACTOR_MSG_INIT: {
        BfnHobInst *m;

        F5_PTR_SET(actor_obj->state, MikesCubeState, heap_alloc(0x40, 0));
        data = F5_PTR_GET(actor_obj->state, MikesCubeState);
        data->fwd_x = 0.0f;
        data->fwd_y = 0.0f;
        data->fwd_z = 1.0f;
        data->up_x = 0.0f;
        data->up_y = 1.0f;
        data->up_z = 0.0f;
        data->pos = *F5_PTR_LOAD(&F5_PTR_GET(g_player_ship, BfnPlayerCraftSlot)->state, Vec3f);
        data->vel.x = data->vel.y = data->vel.z = data->fwd_x;
        data->flags = 0;
        data->anim_timer = data->fwd_x;
        data->pos.z -= 8.0f;
        data->pos.y -= 1.0f;
        data->health = 100.0f;
        F5_PTR_SET(actor_obj->pose, MikesCubeState, data);

        m = hob_inst_create("mikes_cube", 0);
        m->world_pos.x = data->pos.x;
        m->world_pos.y = data->pos.y;
        m->world_pos.z = data->pos.z;
        F5_PTR_SET(data->model, BfnHobInst, m);
        F5_PTR_SET(actor_obj->model, BfnHobInst, m);
        if (g_is_indoor_sector_level != 0) {
            *(Vec3f *)&bounds_pos = *hob_inst_get_bounds(m);
            sector_pos.x = bounds_pos.x / 10.0f + F5_PTR_LOAD(F5_PTR_GET(g_world_sector, void), BfnWorldHeader)->offset.x;
            sector_pos.y = bounds_pos.z / 10.0f + F5_PTR_LOAD(F5_PTR_GET(g_world_sector, void), BfnWorldHeader)->offset.y;
            sector_pos.z = -bounds_pos.y / 10.0f + F5_PTR_LOAD(F5_PTR_GET(g_world_sector, void), BfnWorldHeader)->offset.z;
            F5_PTR_GET(data->model, BfnHobInst)->sector_id = (u16)world_find_sector((Vec3f *)&sector_pos, 0);
        }
        actor_list_add(g_entity_type_lists.list_enemy_a, actor_obj);
        actor_list_add(g_entity_type_lists.list_collidable, actor_obj);
        break;
    }
    case ACTOR_MSG_FREE:
        hob_inst_destroy(F5_PTR_GET(data->model, BfnHobInst));
        break;
    case ACTOR_MSG_UPDATE:
        data->vel.y += 1.0f;
        actor_coll_slide_move(actor_obj->id, F5_PTR_GET(data->model, BfnHobInst), data, event_data->dt, 1.8f);
        if (g_mikes_cube_anim_inited == 0) {
            g_mikes_cube_anim_frame = anim_get_start_frame(F5_PTR_GET(data->model, BfnHobInst));
            g_mikes_cube_anim_inited = 1;
        }
        anim_apply_pose_blend(F5_PTR_GET(data->model, BfnHobInst), g_mikes_cube_anim_frame, 0.0f, 0.0f, 1);
        g_mikes_cube_phase = (f32)((f64)g_mikes_cube_phase + 0.02);
        if (g_mikes_cube_phase > 1.0f) {
            g_mikes_cube_phase = 0.0f;
        }
        g_mikes_cube_anim_frame += event_data->dt * 24.0f;
        if (g_mikes_cube_anim_frame >= anim_get_end_frame(F5_PTR_GET(data->model, BfnHobInst))) {
            g_mikes_cube_anim_frame = anim_get_start_frame(F5_PTR_GET(data->model, BfnHobInst));
        }
        break;
    case ACTOR_MSG_DRAW:
        break;
    case ACTOR_MSG_DAMAGE:
        data->vel = event_data->knock;
        cube_vec3_scale(&data->vel, 0.2f);
        data->vel.y = -10.0f;
        break;
    }
    return 1;
}
