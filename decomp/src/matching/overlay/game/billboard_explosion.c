/* Merged Pure-C TU: overlay/game/billboard_explosion (5 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"

#define BILLBOARD_EXPLO_FRAME_COUNT 39

typedef struct {
    s32 flags;
    s32 poly_mode;
    s32 tex_id;
    s16 vert0;
    s16 vert1;
    s16 vert2;
    s16 vert3;
    s16 tex_s0;
    s16 tex_t0;
    s16 tex_s1;
    s16 tex_t1;
    s16 tex_s2;
    s16 tex_t2;
    s16 tex_s3;
    s16 tex_t3;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} ExploGridQuad;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(void) poly_ptr;
    s32 poly_count;
    F5_PTR_CELL(void) verts;
    F5_PTR_CELL(void) quads;
    F5_PTR_CELL(u16) tex_ids;
    u8 pad1C[0x40 - 0x1C];
} ExploGridMesh;
typedef struct {
    u8 pad0[0x40];
} ExploScratchPad;
typedef struct {
    u8 pad0[8];
    s32 render_flags;
    s32 draw_group;
    u8 pad10[4];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad18[8];
    F5_PTR_CELL(void) mesh_hdr;
    F5_PTR_CELL(void) vtx_buf;
    u8 pad28[0x44 - 0x28];
} ExploRenderNode;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad30[0x40 - 0x30];
} ExploBillboardPose;
typedef struct {
    u8 pad0[0xC];
    Vec3f fwd;
    Vec3f up;
} ExploCamBasis;
typedef struct {
    F5_PTR_CELL(Vec3f) pos;
    f32 scale;
    f32 delay;
    s32 sfx_id;
    u8 pad10[3];
    u8 variant;
} ExploSpawnParams;
typedef struct {
    f32 dt;
    F5_PTR_CELL(ExploCamBasis) cam;
    u8 pad8[0xC];
    F5_PTR_CELL(void) render_list;
} ExploRenderCtx;
typedef struct ExploActorData {
    F5_PTR_CELL(struct ExploActorData) next;
    u8 pad4[8];
    F5_PTR_CELL(void) xform_ptr;
    s32 render_node;
    u8 mtx[0x40];
    Vec3f pos;
    f32 frame_acc;
    f32 roll_deg;
    f32 scale;
    f32 delay;
    s32 sfx_id;
    u8 frame_idx;
    u8 variant;
    u8 pad76[2];
} ExploActorData;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(ExploActorData) data;
    u8 pad8[0x14 - 8];
    s32 id;
} ExploActor;
typedef struct {
    u8 pad0[0x138];
    s32 nodes_primary[BILLBOARD_EXPLO_FRAME_COUNT];
    s32 nodes_alt[BILLBOARD_EXPLO_FRAME_COUNT];
} ExploAssetTable;
typedef struct {
    s32 pos_ptr;
    f32 scale;
    f32 delay;
    s32 sfx_id;
    s32 variant;
    u8 pad[0x40 - 0x14];
} ExploSpawnArg;

extern s32 g_entity_list_targetable;
extern u8 g_is_low_ram_4mb;
extern s32 k_str_explob_imgs;
extern s32 k_str_bexplotex;

extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern void node_pending_pair_clear(void *);
extern void record_emit_driver(void *);
extern void c_memcpy(void *, void *, s32);
extern void mem_zero_dcache(void *, s32);
extern s32 fx_rand_int(void);
extern void actor_list_add(s32, ExploActor *);
extern void sound_play_3d_weapon_sfx(Vec3f *, s32);
extern void actor_destroy(s32);
extern s32 hob_sphere_frustum_cull(void *, Vec3f *, f32);
extern void drive_trig_pair_step(void *, Vec3f *, f32);
extern void quat_rotate_vector(void *, Vec3f *, Vec3f *);
extern void pose_to_mtx34_scaled(void *, ExploBillboardPose *, f32);
extern s32 tex_load_pack();
extern s32 actor_create(void *, void *, s32, s32);

extern u8 g_billboard_explo_data[];

void billboard_explo_build_mesh(s16 img_width, s16 img_height, s16 tile_width, s16 tile_height, void *tex_id_table, F5_PTR_CELL(ExploRenderNode) *out_primary_node, F5_PTR_CELL(ExploRenderNode) *out_alt_node) {
    ExploScratchPad scratch_a;
    ExploScratchPad scratch_b;
    ExploGridMesh grid_mesh;
    ExploGridMesh *mesh = &grid_mesh;
    s16 cols;
    s16 rows;
    s16 vcols;
    s16 vrows;
    s16 nquads;
    s16 nverts;
    s32 i;
    s32 j;
    Vec3f *vtx;
    f32 y;
    ExploRenderNode *primary_node;
    ExploRenderNode *alt_node;
    ExploGridQuad *quad;

    mem_zero_dcache(mesh, 0x1C);
    cols = img_width / tile_width;
    rows = img_height / tile_height;
    vcols = cols + 1;
    vrows = rows + 1;
    nverts = vcols * vrows;
    nquads = cols * rows;

    F5_PTR_SET(mesh->verts, void, (Vec3f *)heap_alloc(nverts * 0xC, 0));
    F5_PTR_SET(mesh->quads, void, (ExploGridQuad *)heap_alloc(nquads * 0x28, 0));
    F5_PTR_SET(mesh->tex_ids, u16, (u16 *)heap_alloc(nquads * 2, 0));

    mem_zero_dcache(&scratch_a, 0x38);
    mem_zero_dcache(&scratch_b, 0x14);
    c_memcpy(F5_PTR_GET(mesh->tex_ids, u16), tex_id_table, nquads * 2);

    vtx = F5_PTR_GET(mesh->verts, void);
    y = -(vrows * 0.5f) + 0.5f;
    for (i = 0; i < vrows; i++) {
        f32 x = -(vcols * 0.5f) + 0.5f;
        for (j = 0; j < vcols; j++) {
            vtx->x = x;
            vtx->y = y;
            vtx->z = 0.0f;
            vtx++;
            x += 1.0f;
        }
        y += 1.0f;
    }

    primary_node = (ExploRenderNode *)heap_alloc(0x44, 0);
    mem_zero_dcache(primary_node, 0x44);
    alt_node = (ExploRenderNode *)heap_alloc(0x44, 0);
    mem_zero_dcache(alt_node, 0x44);

    mesh->poly_count = nquads;
    F5_PTR_SET(mesh->poly_ptr, void, F5_PTR_GET(mesh->quads, void));

    node_pending_pair_clear(primary_node);
    primary_node->render_flags = 0x09120009;
    F5_PTR_SET(primary_node->mesh_hdr, void, mesh);
    F5_PTR_SET(primary_node->vtx_buf, void, F5_PTR_GET(mesh->verts, void));
    primary_node->draw_group = 0;
    primary_node->r = 0xFF;
    primary_node->g = 0xFF;
    primary_node->b = 0xFF;
    primary_node->a = 0xFF;

    node_pending_pair_clear(alt_node);
    alt_node->render_flags = 0x09160009;
    F5_PTR_SET(alt_node->mesh_hdr, void, mesh);
    F5_PTR_SET(alt_node->vtx_buf, void, F5_PTR_GET(mesh->verts, void));
    alt_node->draw_group = 0;
    alt_node->r = 0xFF;
    alt_node->g = 0xFF;
    alt_node->b = 0xFF;
    alt_node->a = 0xFF;

    quad = (ExploGridQuad *)F5_PTR_GET(mesh->quads, void);
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            s32 row0_base = vcols * i;
            s32 row1_base = vcols * (i + 1);
            s32 idx_tl;
            s32 idx_bl;
            quad->flags = 0xE;
            quad->poly_mode = 0x0A0C9005;
            quad->tex_id = F5_PACK_MAT_ONLY(F5_PTR_GET(mesh->tex_ids, u16)[i * cols + j]);
            idx_tl = row0_base + j;
            idx_bl = row1_base + j;
            quad->vert2 = idx_bl + 1;
            quad->vert3 = idx_tl + 1;
            quad->tex_s0 = -0x10;
            quad->tex_t0 = -0x10;
            quad->tex_s1 = -0x10;
            quad->tex_t1 = 0x530;
            quad->tex_s2 = 0x4F0;
            quad->tex_t2 = 0x530;
            quad->tex_s3 = 0x4F0;
            quad->tex_t3 = -0x10;
            quad->r = 0xFF;
            quad->g = 0xFF;
            quad->b = 0xFF;
            quad->a = 0xFF;
            quad->vert0 = idx_tl;
            quad->vert1 = idx_bl;
            quad++;
        }
    }

    record_emit_driver(primary_node);
    record_emit_driver(alt_node);
    heap_free(F5_PTR_GET(mesh->verts, void));
    heap_free(F5_PTR_GET(mesh->quads, void));
    heap_free(F5_PTR_GET(mesh->tex_ids, u16));
    F5_PTR_SET(*out_primary_node, ExploRenderNode, primary_node);
    F5_PTR_SET(*out_alt_node, ExploRenderNode, alt_node);
}

s32 actor_billboard_explo_handler(ExploActor *actor_obj, u16 msg_id, void *event_data) {

    ExploBillboardPose billboard_pose;
    ExploBillboardPose roll_quat_buf;
    ExploActorData *state = F5_PTR_GET(actor_obj->data, ExploActorData);

    switch (msg_id) {
    case ACTOR_MSG_INIT:
        {
            ExploSpawnParams *init = (ExploSpawnParams *)event_data;
            mem_zero_dcache(state, sizeof(ExploActorData));
            F5_PTR_SET(state->xform_ptr, void, &state->render_node);
            state->pos = *F5_PTR_GET(init->pos, Vec3f);
            state->scale = init->scale;
            state->sfx_id = init->sfx_id;
            state->frame_acc = 0.0f;
            state->delay = init->delay;
            state->roll_deg = (f32)((fx_rand_int() >> 8) & 3) * 90.0f;
            state->variant = init->variant;
            actor_list_add(g_entity_list_targetable, actor_obj);
        }
        break;
    case ACTOR_MSG_UPDATE:
        state->delay -= *(f32 *)event_data;
        if (state->delay <= 0.0f) {
            if (state->sfx_id != -1) {
                sound_play_3d_weapon_sfx(&state->pos, state->sfx_id);
                state->sfx_id = -1;
            }
            state->frame_acc += *(f32 *)event_data * 40.0f;
            state->frame_idx = (u8)state->frame_acc;
            if (state->frame_idx >= BILLBOARD_EXPLO_FRAME_COUNT) {
                actor_destroy(actor_obj->id);
            }
        }
        break;
    case ACTOR_MSG_DRAW:
        {
            ExploRenderCtx *render_ctx = (ExploRenderCtx *)event_data;
            if (state->delay <= 0.0f && hob_sphere_frustum_cull(render_ctx, &state->pos, 1.0f) != 0) {
                billboard_pose.pos = state->pos;
                billboard_pose.fwd = F5_PTR_GET(render_ctx->cam, ExploCamBasis)->fwd;
                drive_trig_pair_step(&roll_quat_buf, &billboard_pose.fwd, state->roll_deg);
                quat_rotate_vector(&roll_quat_buf, &F5_PTR_GET(render_ctx->cam, ExploCamBasis)->up, &billboard_pose.up);
                billboard_pose.vel.x = 0.0f;
                billboard_pose.vel.y = 0.0f;
                billboard_pose.vel.z = 0.0f;
                if (state->variant == 0) {
                    state->render_node = ((ExploAssetTable *)g_billboard_explo_data)->nodes_primary[state->frame_idx];
                } else {
                    state->render_node = ((ExploAssetTable *)g_billboard_explo_data)->nodes_alt[state->frame_idx];
                }
                pose_to_mtx34_scaled(state->mtx, &billboard_pose, state->scale);
                F5_PTR_SET(state->next, struct ExploActorData, (ExploActorData *)F5_PTR_GET(render_ctx->render_list, void));
                F5_PTR_SET(render_ctx->render_list, void, state);
            }
        }
        break;
    case ACTOR_MSG_FREE:
        break;
    }
    return 1;
}

void billboard_explo_init(void) {

    s32 *tex_pair;
    s32 *primary_slot;
    s32 *alt_slot;
    s32 frame_rem;

    if (g_is_low_ram_4mb == 0) {
        tex_load_pack(&k_str_explob_imgs, &k_str_bexplotex, ((s32 *)g_billboard_explo_data), 0x2000, 0);
        alt_slot = ((s32 *)g_billboard_explo_data) + 0x75;
        primary_slot = ((s32 *)g_billboard_explo_data) + 0x4E;
        tex_pair = ((s32 *)g_billboard_explo_data);
        frame_rem = BILLBOARD_EXPLO_FRAME_COUNT - 1;
        do {
            billboard_explo_build_mesh(80, 84, 40, 42, tex_pair, primary_slot, alt_slot);
            alt_slot += 1;
            primary_slot += 1;
            frame_rem -= 1;
            tex_pair += 2;
        } while (frame_rem >= 0);
    }
}

s32 billboard_explo_spawn(s32 pos_ptr, f32 scale, f32 delay, s32 sfx_id) {
    ExploSpawnArg init_data;

    if (g_is_low_ram_4mb != 0) {
        return INVALID_IDX_U16;
    }
    init_data.pos_ptr = pos_ptr;
    init_data.sfx_id = sfx_id;
    init_data.delay = delay;
    init_data.scale = scale;
    init_data.variant = 0;
    return actor_create(&actor_billboard_explo_handler, &init_data, 2, 0xA);
}

s32 billboard_explo_spawn_alt(s32 pos_ptr, f32 scale, f32 delay, s32 sfx_id) {
    ExploSpawnArg init_data;

    if (g_is_low_ram_4mb != 0) {
        return INVALID_IDX_U16;
    }
    init_data.pos_ptr = pos_ptr;
    init_data.sfx_id = sfx_id;
    init_data.delay = delay;
    init_data.scale = scale;
    init_data.variant = 1;
    return actor_create(&actor_billboard_explo_handler, &init_data, 2, 0xA);
}
