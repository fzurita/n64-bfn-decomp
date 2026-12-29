/* Merged Pure-C TU: overlay/actors/actor_banner (2 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"

typedef struct {
    s16 x, y, z;
} Vtx3s;
typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(Vtx3s) verts;
} BannerClothMesh;
typedef struct {
    u8 pad0[0x68];
    f32 wind_scale;
} BannerClothDef;
typedef struct {
    u32 model_inst;
    F5_PTR_CELL(BannerClothDef) spawn_def;
    u8 pad8[0x38];
    F5_PTR_CELL(BannerClothMesh) dyn_mesh;
    F5_PTR_CELL(BannerClothMesh) src_mesh;
    f32 phase1;
    f32 phase2;
    f32 gust_phase;
    u8 banner_kind;
} BannerClothState;
typedef struct {
    u8 pad0[0x3C];
    f32 model_scale;
    u8 pad40[0x10];
    f32 bound_radius;
} BannerModelDef;
typedef struct {
    s32 next;
    u8 pad4[4];
    u32 flags;
    u8 padC[0x18];
    F5_PTR_CELL(void) verts;
} BannerMeshNode;
typedef struct {
    s32 count;
    F5_PTR_CELL(BannerMeshNode) mesh;
} BannerModelPart;
typedef struct {
    F5_PTR_CELL(BannerModelDef) model_def;
    F5_PTR_CELL(void) lod_info;
    u16 flags;
    u8 padA[0x16];
    F5_PTR_CELL(BannerModelPart) part;
    u8 world_mtx[0x10];
} BannerModelInst;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    f32 scale_x;
    u8 pad2C[0x20];
    s32 model_name;
    u8 lod_data[0x210];
    f32 dt;
} BannerEventArg;
typedef struct {
    F5_PTR_CELL(BannerModelInst) model_inst;
    F5_PTR_CELL(BannerEventArg) spawn_def;
    f32 bound_radius;
    f32 model_scale;
    Vec3f pos;
    u8 pose_basis[0x18];
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    F5_PTR_CELL(BannerMeshNode) dyn_mesh;
    F5_PTR_CELL(BannerMeshNode) src_mesh;
    f32 phase1;
    f32 phase2;
    f32 gust_phase;
    u8 banner_kind;
} BannerState;
typedef struct {
    s32 actor_flags;
    F5_PTR_CELL(BannerState) state;
    F5_PTR_CELL(Vec3f) pose;
    F5_PTR_CELL(BannerModelInst) model_inst;
    s32 actor_type;
    s32 actor_id;
} BannerActor;

extern s32 g_entity_list_targetable;

extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern void model_asset_load_by_name(const char *);
extern BannerModelInst *hob_inst_create(s32, s32);
extern void actor_list_add(s32, BannerActor *);
extern void pose_set_euler(Vec3f *, f32, f32, f32);
extern void pose_to_mtx34_scaled(void *, Vec3f *, f32);
extern void *heap_alloc(s32, s32);
extern void c_memcpy(void *, void *, s32);
extern void node_pending_pair_clear(BannerMeshNode *);
extern s32 string_compare_strlen_bound(s32, const char *);
extern s32 fx_rand_int(void);
extern void tpool_io_lock(void);
extern void desc_chunk_list_append(BannerMeshNode *);
extern void tpool_io_unlock(void);
extern void heap_free(void *);
extern void hob_inst_destroy(BannerModelInst *);
extern void spawn_grid_insert_obj(BannerEventArg *);
extern s32 level_obj_in_despawn_range(Vec3f *);
extern void actor_destroy(s32);
extern s32 hob_inst_submit_visible(BannerEventArg *, BannerModelInst *, s32, f32, s32);

void actor_banner_animate_cloth(BannerClothState *cloth_state, f32 delta_time) {
    u32 rows, cols;
    f32 ampX, ampZ;
    f32 speed1, speed2;
    f32 d1, d2;
    u32 r, c;

    if (cloth_state->banner_kind != 1) {
        if (cloth_state->banner_kind == 2) {
            f32 scale = F5_PTR_GET(cloth_state->spawn_def, BannerClothDef)->wind_scale;
            ampX = scale * 1920.0f * 2.5f;
            ampZ = scale * 1440.0f * 2.5f;
            cols = 3;
            rows = 4;
            speed1 = 6.0f;
            speed2 = 4.3f;
        }
    } else {
        f32 scale = F5_PTR_GET(cloth_state->spawn_def, BannerClothDef)->wind_scale;
        ampX = scale * (165.0f * 1.2f) * 2.5f;
        ampZ = scale * 174.24f * 2.5f;
        speed1 = 4.0f;
        speed2 = __cosf(cloth_state->gust_phase) * 0.134f;
        cols = 3;
        rows = 8;
        cloth_state->gust_phase += delta_time * 0.1f;
        if (cloth_state->gust_phase > TWO_PI_F) {
            cloth_state->gust_phase -= TWO_PI_F;
        }
    }

    d1 = speed1 * delta_time;
    d2 = speed2 * delta_time;

    for (r = 0; r < rows; r++) {
        f32 row_wave = __sinf(cloth_state->phase1 + ((f32)r * (6.0f * TWO_PI_F)) / (f32)rows);
        for (c = 0; c < cols; c++) {
            u32 idx = r * cols + c;
            f32 col_wave = __sinf(cloth_state->phase1 + ((f32)idx * TWO_PI_F) / (f32)rows);
            F5_PTR_GET(F5_PTR_GET(cloth_state->dyn_mesh, BannerClothMesh)->verts, Vtx3s)[idx].z = (s16)((f32)F5_PTR_GET(F5_PTR_GET(cloth_state->src_mesh, BannerClothMesh)->verts, Vtx3s)[idx].z + row_wave * ampX + col_wave * ampZ);
        }
    }

    cloth_state->phase1 += d1;
    if (cloth_state->phase1 > TWO_PI_F) {
        cloth_state->phase1 -= TWO_PI_F;
    }
    cloth_state->phase2 += d2;
    if (cloth_state->phase2 > TWO_PI_F) {
        cloth_state->phase2 -= TWO_PI_F;
    }
}

s32 actor_banner_handler(BannerActor *actor_obj, u16 msg_id, BannerEventArg *event_data) {
    BannerState *banner = F5_PTR_GET(actor_obj->state, BannerState);

    switch (msg_id) {
    case ACTOR_MSG_PRELOAD:
        model_asset_load_by_name("banner");
        return 1;
    case ACTOR_MSG_INIT: {
        BannerModelInst *m;
        F5_PTR_SET(banner->spawn_def, BannerEventArg, event_data);
        m = hob_inst_create(event_data->model_name, 0);
        F5_PTR_SET(banner->model_inst, BannerModelInst, m);
        F5_PTR_SET(actor_obj->model_inst, BannerModelInst, m);
        F5_PTR_SET(actor_obj->pose, Vec3f, &banner->pos);
        m->flags |= 0x18;
        actor_list_add(g_entity_list_targetable, actor_obj);
        {
            BannerModelInst *model_inst = F5_PTR_GET(actor_obj->model_inst, BannerModelInst);
            BannerEventArg *spawn_def = F5_PTR_GET(banner->spawn_def, BannerEventArg);
            BannerModelDef *model_def = F5_PTR_GET(model_inst->model_def, BannerModelDef);
            f32 scale = model_def->model_scale * spawn_def->scale_x;
            banner->model_scale = scale;
            banner->bound_radius = scale * model_def->bound_radius;
            F5_PTR_SET(model_inst->lod_info, void, spawn_def->lod_data);
        }
        pose_set_euler(&banner->pos, event_data->rot_x, event_data->rot_y, event_data->rot_z);
        banner->pos = event_data->pos;
        banner->vel_x = banner->vel_y = banner->vel_z = 0.0f;
        pose_to_mtx34_scaled(F5_PTR_GET(banner->model_inst, BannerModelInst)->world_mtx, &banner->pos, banner->model_scale);
        F5_PTR_SET(banner->src_mesh, BannerMeshNode, F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(actor_obj->model_inst, BannerModelInst)->part, BannerModelPart)->mesh, BannerMeshNode));
        F5_PTR_SET(banner->dyn_mesh, BannerMeshNode, heap_alloc(0x44, 0));
        c_memcpy(F5_PTR_GET(banner->dyn_mesh, BannerMeshNode), F5_PTR_GET(banner->src_mesh, BannerMeshNode), 0x44);
        F5_PTR_GET(banner->dyn_mesh, BannerMeshNode)->next = 0;
        F5_PTR_STORE(&F5_PTR_GET(banner->dyn_mesh, BannerMeshNode)->verts, BannerMeshNode, heap_alloc(0xA2, 0));
        c_memcpy(F5_PTR_GET(F5_PTR_GET(banner->dyn_mesh, BannerMeshNode)->verts, void), F5_PTR_GET(F5_PTR_GET(banner->src_mesh, BannerMeshNode)->verts, void), 0xA2);
        {
            BannerMeshNode *mesh = F5_PTR_GET(banner->dyn_mesh, BannerMeshNode);
            F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(actor_obj->model_inst, BannerModelInst)->part, BannerModelPart)->mesh, BannerMeshNode, mesh);
            mesh->flags = (mesh->flags | 0x108) & ~0x10;
            node_pending_pair_clear(mesh);
        }
        if (string_compare_strlen_bound(F5_PTR_GET(banner->spawn_def, BannerEventArg)->model_name, "banner_new03") == 0) {
            banner->banner_kind = 1;
        } else {
            banner->banner_kind = 2;
        }
        banner->phase1 = (f32)(fx_rand_int() & 0xFFF) * 0.00306796166f;
        banner->phase2 = (f32)(fx_rand_int() & 0xFFF) * 0.00306796166f;
        banner->gust_phase = (f32)(fx_rand_int() & 0xFFF) * 0.00306796166f;
        break;
    }
    case ACTOR_MSG_FREE:
        tpool_io_lock();
        desc_chunk_list_append(F5_PTR_GET(banner->dyn_mesh, BannerMeshNode));
        tpool_io_unlock();
        heap_free(F5_PTR_GET(F5_PTR_GET(banner->dyn_mesh, BannerMeshNode)->verts, void));
        heap_free(F5_PTR_GET(banner->dyn_mesh, BannerMeshNode));
        F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(actor_obj->model_inst, BannerModelInst)->part, BannerModelPart)->mesh, BannerMeshNode, F5_PTR_GET(banner->src_mesh, BannerMeshNode));
        hob_inst_destroy(F5_PTR_GET(actor_obj->model_inst, BannerModelInst));
        spawn_grid_insert_obj(F5_PTR_GET(banner->spawn_def, BannerEventArg));
        return 1;
    case ACTOR_MSG_UPDATE:
        if (level_obj_in_despawn_range(&banner->pos) == 0) {
            actor_destroy(actor_obj->actor_id);
        }
        return 1;
    case ACTOR_MSG_DRAW:
        if (hob_inst_submit_visible(event_data, F5_PTR_GET(actor_obj->model_inst, BannerModelInst), 0, banner->bound_radius, 3) != 0) {
            actor_banner_animate_cloth(banner, event_data->dt);
        }
        return 1;
    default:
        return 0;
    }
    return 1;
}
