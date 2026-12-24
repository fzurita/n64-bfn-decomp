#include "types.h"
#include "actor_messages.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} CubeVec3f;

typedef struct {
    CubeVec3f v;
    u8 pad[0x34];
} CubeVec3Pad;

typedef struct {
    u8 pad_00[0xE];
    s16 sector_id;
    u8 pad_10[0x38];
    CubeVec3f pos;
} CubeModelInst;

typedef struct {
    CubeVec3f pos;
    f32 fwd_x;
    f32 fwd_y;
    f32 fwd_z;
    f32 up_x;
    f32 up_y;
    f32 up_z;
    CubeVec3f vel;
    F5_PTR_CELL(CubeModelInst) model;
    s32 flags;
    f32 anim_timer;
    f32 health;
} MikesCubeState; /* sizeof == 0x40 */

typedef struct {
    u8 pad_00[4];
    F5_PTR_CELL(MikesCubeState) data;
    F5_PTR_CELL(MikesCubeState) data2;
    F5_PTR_CELL(CubeModelInst) model;
    u8 pad_10[4];
    s32 actor_id;
} MikesCubeActor;

typedef struct {
    u8 pad_00[0x6C];
    F5_PTR_CELL(CubeVec3f) pos;
} CubePlayerCraft;

typedef struct {
    u8 pad_00[0x34];
    CubeVec3f offset;
} CubeWorldSector;

typedef struct {
    f32 dt;
    u8 pad_04[8];
    CubeVec3f knock;
} CubeEventArg;

typedef struct {
    u8 pad_00[4];
    s32 list_a;
    u8 pad_08[0x3C];
    s32 list_b;
} CubeEntityLists;

extern void *heap_alloc(s32, s32);
extern CubeModelInst *hob_inst_create(const char *, s32);
extern void hob_inst_destroy(CubeModelInst *);
extern CubeVec3f *hob_inst_get_bounds(CubeModelInst *);
extern s16 world_find_sector(CubeVec3f *, s32);
extern void actor_list_add(s32, MikesCubeActor *);
extern void actor_coll_slide_move(s32, CubeModelInst *, MikesCubeState *, f32, f32);
extern void anim_apply_pose_blend(CubeModelInst *, f32, f32, f32, s32);
extern f32 anim_get_start_frame(CubeModelInst *);
extern f32 anim_get_end_frame(CubeModelInst *);

extern CubeEntityLists g_entity_type_lists;
extern u8 g_is_indoor_sector_level;
extern F5_PTR_CELL(void) g_world_sector;
extern s32 g_mikes_cube_anim_inited;
extern f32 g_mikes_cube_phase;
extern F5_PTR_CELL(CubePlayerCraft) g_player_ship;
extern f32 g_mikes_cube_anim_frame;

static __inline__ void cube_vec3_scale(CubeVec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

s32 actor_mikes_cube_handler(MikesCubeActor *actor_obj, u16 msg_id, CubeEventArg *event_data) {
    CubeVec3Pad sector_pos;
    CubeVec3Pad bounds_pos;
    MikesCubeState *data = F5_PTR_GET(actor_obj->data, MikesCubeState);

    switch (msg_id) {
    case ACTOR_MSG_INIT: {
        CubeModelInst *m;

        F5_PTR_SET(actor_obj->data, MikesCubeState, heap_alloc(0x40, 0));
        data = F5_PTR_GET(actor_obj->data, MikesCubeState);
        data->fwd_x = 0.0f;
        data->fwd_y = 0.0f;
        data->fwd_z = 1.0f;
        data->up_x = 0.0f;
        data->up_y = 1.0f;
        data->up_z = 0.0f;
        data->pos = *F5_PTR_GET(F5_PTR_GET(g_player_ship, CubePlayerCraft)->pos, CubeVec3f);
        data->vel.x = data->vel.y = data->vel.z = data->fwd_x;
        data->flags = 0;
        data->anim_timer = data->fwd_x;
        data->pos.z -= 8.0f;
        data->pos.y -= 1.0f;
        data->health = 100.0f;
        F5_PTR_SET(actor_obj->data2, MikesCubeState, data);

        m = hob_inst_create("mikes_cube", 0);
        m->pos.x = data->pos.x;
        m->pos.y = data->pos.y;
        m->pos.z = data->pos.z;
        F5_PTR_SET(data->model, CubeModelInst, m);
        F5_PTR_SET(actor_obj->model, CubeModelInst, m);
        if (g_is_indoor_sector_level != 0) {
            bounds_pos.v = *hob_inst_get_bounds(m);
            sector_pos.v.x = bounds_pos.v.x / 10.0f + F5_PTR_LOAD(F5_PTR_GET(g_world_sector, void), CubeWorldSector)->offset.x;
            sector_pos.v.y = bounds_pos.v.z / 10.0f + F5_PTR_LOAD(F5_PTR_GET(g_world_sector, void), CubeWorldSector)->offset.y;
            sector_pos.v.z = -bounds_pos.v.y / 10.0f + F5_PTR_LOAD(F5_PTR_GET(g_world_sector, void), CubeWorldSector)->offset.z;
            F5_PTR_GET(data->model, CubeModelInst)->sector_id = world_find_sector(&sector_pos.v, 0);
        }
        actor_list_add(g_entity_type_lists.list_a, actor_obj);
        actor_list_add(g_entity_type_lists.list_b, actor_obj);
        break;
    }
    case ACTOR_MSG_FREE:
        hob_inst_destroy(F5_PTR_GET(data->model, CubeModelInst));
        break;
    case ACTOR_MSG_UPDATE:
        data->vel.y += 1.0f;
        actor_coll_slide_move(actor_obj->actor_id, F5_PTR_GET(data->model, CubeModelInst), data, event_data->dt, 1.8f);
        if (g_mikes_cube_anim_inited == 0) {
            g_mikes_cube_anim_frame = anim_get_start_frame(F5_PTR_GET(data->model, CubeModelInst));
            g_mikes_cube_anim_inited = 1;
        }
        anim_apply_pose_blend(F5_PTR_GET(data->model, CubeModelInst), g_mikes_cube_anim_frame, 0.0f, 0.0f, 1);
        g_mikes_cube_phase = (f32)((f64)g_mikes_cube_phase + 0.02);
        if (g_mikes_cube_phase > 1.0f) {
            g_mikes_cube_phase = 0.0f;
        }
        g_mikes_cube_anim_frame += event_data->dt * 24.0f;
        if (g_mikes_cube_anim_frame >= anim_get_end_frame(F5_PTR_GET(data->model, CubeModelInst))) {
            g_mikes_cube_anim_frame = anim_get_start_frame(F5_PTR_GET(data->model, CubeModelInst));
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
