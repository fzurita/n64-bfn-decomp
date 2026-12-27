/* Merged Pure-C TU: overlay/game/engine_exhaust (5 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"

#include "bfn_constants.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec3s;
typedef Vec3s ExhaustPt;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s8 c;
    s8 d;
} ExhaustVert;
typedef struct {
    s16 a;
    s16 b;
    s8 c;
    u8 pad5[3];
} ExhaustVel;
typedef struct {
    s16 a;
    s16 b;
} ExhaustScalePair;
typedef struct ExhaustLayer {
    s32 tag;
    s32 flags;
    F5_PTR_CELL(struct ExhaustLayer) next;
    F5_PTR_CELL(ExhaustVel) vels;
    F5_PTR_CELL(ExhaustPt) pts;
    F5_PTR_CELL(void) user_data;
    ExhaustVert verts[32];
} ExhaustLayer;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(void) xform_ptr;
    F5_PTR_CELL(void) render_node;
    u8 pad14[0x30];
    s32 node_hdr;
    s32 node_pad48;
    s32 render_flags;
    u8 pad50[0x14];
    F5_PTR_CELL(void) emitter_desc;
    u8 pad68[0x20];
    s32 emit_flags;
    u16 tex_id;
    s16 emit_alpha;
    f32 size_x;
    f32 size_y;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    F5_PTR_CELL(void) color_ramp;
    F5_PTR_CELL(ExhaustScalePair) scale_pairs;
    s16 ramp_len;
    s16 pair_count;
    f32 life_min;
    f32 life_max;
    F5_PTR_CELL(ExhaustLayer) layer_head;
    s32 layer_flags;
    s16 spawn_x;
    s16 spawn_y;
    s16 spawn_z;
    u8 padBE[0x12];
    Vec3s spread_max;
    Vec3s spread_min;
    u8 padE0[8];
    ExhaustLayer layers[4];
    ExhaustVel vels[4][32];
    ExhaustScalePair pairs[4];
    ExhaustPt pts[32];
} ExhaustSlot;
typedef struct {
    u8 pad0[0x38];
    ExhaustSlot slots[4];
} ExhaustRoot;
typedef struct {
    u8 pad0[0x1C];
    u16 exhaust_tex_id;
} ExhaustTexTable;
typedef struct {
    s32 data[12];
} ExhaustXform;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;
typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(Vec3s16) verts;
} ExhaustEngMesh;
typedef struct {
    F5_PTR_CELL(ExhaustEngMesh) mesh;
    u8 pad4[7];
    u8 node_idx;
} ExhaustEngTag;
typedef struct {
    u8 raw[0x44];
} ExhaustModelNode;
typedef struct {
    u8 pad0[0x10];
    ExhaustModelNode nodes[1];
} ExhaustModelInst;
typedef struct {
    F5_PTR_CELL(ExhaustModelInst) model_inst;
    ExhaustXform xform;
    s32 craft_id;
    u8 pad38[0x2998 - 0x38];
    F5_PTR_CELL(ExhaustModelNode) eng_nodes[4];
    Vec3s16 eng_centers[4];
    u8 eng_count;
    u8 pad29C1[0x29C8 - 0x29C1];
} ExhaustCreateState;
typedef struct {
    Vec3f pos;
    Vec3f right;
    Vec3f up;
    Vec3f scale;
    u8 pad30[0x10];
} ExhaustBasis;
typedef struct ExhaustRenderItem {
    F5_PTR_CELL(struct ExhaustRenderItem) next;
    u8 pad4[0x10];
    ExhaustBasis mtx;
    u8 pad54[0xB4 - 0x54];
    f32 time;
    u8 padB8[0xA58 - 0xB8];
} ExhaustRenderItem;
typedef struct {
    F5_PTR_CELL(ExhaustModelInst) model_inst;
    Vec3f pos;
    Vec3f right;
    Vec3f up;
    Vec3f scale;
    u8 pad34[4];
    ExhaustRenderItem items[4];
    F5_PTR_CELL(ExhaustModelNode) eng_nodes[4];
    Vec3s16 eng_centers[4];
    s8 count;
    u8 pad29C1[3];
    s32 state;
} ExhaustMgr;
typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(ExhaustRenderItem) head;
    u8 pad18[0x260 - 0x18];
    f32 time;
} ExhaustRenderCtx;

extern F5_PTR_CELL(ExhaustTexTable) g_particle_tex_table;
extern s32 k_exhaust_color_ramp;
extern u8 g_is_low_ram_4mb;
extern u8 g_current_level_id;

extern void node_pending_pair_clear(void *);
extern void obj_texture_instance_coldtbl_register(void *);
extern f32 fx_rand_float(void);
extern s32 fx_rand_int(void);
extern void *heap_alloc(s32, s32);
extern void mem_zero_dcache(void *, s32);
extern s32 sprintf(char *, const char *, ...);
extern ExhaustEngTag *hob_inst_find_tag_by_name(void *, char *, void **);
extern void heap_free(void *);
extern void mtx34_transform_point(ExhaustBasis *, Vec3f *, Vec3f *);
extern void pose_to_mtx34_vec_scale(ExhaustBasis *, Vec3f *, Vec3f *);
extern void matrix_scatter_copy_orthonormalize(Vec3f *, ExhaustBasis *);
extern s32 pose_rotate_axis_angle(Vec3f *, Vec3f *, f32, s32);
extern void hob_node_eval_world_mtx(ExhaustBasis *, void *);

#define ROOT (F5_PTR_GET(((F5_PTR_CELL(ExhaustRoot) *)&g_engine_exhaust_state)[0], ExhaustRoot))
extern F5_PTR_CELL(void) g_engine_exhaust_state;

static inline void vec3s_set(Vec3s *v, s16 x, s16 y, s16 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void vec3s_set_x(Vec3s *v, s16 x) {
    v->x = x;
}

static inline void vec3s_set_yz(Vec3s *v, s16 y, s16 z) {
    v->y = y;
    v->z = z;
}

void engine_exhaust_particle_init(void) {

    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 32; k++) {
                f32 x = 2.0f * (fx_rand_float() - 0.5f) * 256.0f;
                f32 y = 2.0f * (fx_rand_float() - 0.5f) * 256.0f;
                f32 z = fx_rand_float() * 256.0f;
                ROOT->slots[i].layers[j].verts[k].x = (s16)(s32) x;
                ROOT->slots[i].layers[j].verts[k].y = (s16)(s32) y;
                ROOT->slots[i].layers[j].verts[k].z = (s16)(s32) z;
                ROOT->slots[i].layers[j].verts[k].d = 0;
                ROOT->slots[i].layers[j].verts[k].c = fx_rand_int() & 3;
                ROOT->slots[i].vels[j][k].a = fx_rand_int() & 0x3FF;
                ROOT->slots[i].vels[j][k].b = (fx_rand_int() & 0x5FF) + 0x600;
                ROOT->slots[i].vels[j][k].c = 0;
            }
            F5_PTR_SET(ROOT->slots[i].layers[j].pts, ExhaustPt, ROOT->slots[i].pts);
            F5_PTR_SET(ROOT->slots[i].layers[j].user_data, void, NULL);
            ROOT->slots[i].layers[j].tag = -1;
            F5_PTR_SET(ROOT->slots[i].layers[j].vels, ExhaustVel, ROOT->slots[i].vels[j]);
            F5_PTR_SET(ROOT->slots[i].layers[j].next, struct ExhaustLayer, &ROOT->slots[i].layers[j + 1]);
        }
        F5_PTR_SET(ROOT->slots[i].layers[j - 1].next, struct ExhaustLayer, NULL);

        for (k = 0; k < 4; k++) {
            ROOT->slots[i].pairs[k].b = 0x7FFF;
            ROOT->slots[i].pairs[k].a = 0x7FFF;
        }

        for (k = 0; k < 32; k++) {
            s16 x = (fx_rand_int() & 0x7FF) - 0x3FF;
            s16 y;
            vec3s_set_x(&ROOT->slots[i].pts[k], x);
            y = (fx_rand_int() & 0x7FF) - 0x3FF;
            vec3s_set_yz(&ROOT->slots[i].pts[k], y, 0x1000);
        }

        ROOT->slots[i].emit_flags = 0x223;
        ROOT->slots[i].tex_id = F5_PTR_GET(g_particle_tex_table, ExhaustTexTable)->exhaust_tex_id;
        ROOT->slots[i].size_x = ROOT->slots[i].size_y = 10.0f;
        ROOT->slots[i].emit_alpha = 0x80;
        ROOT->slots[i].r = ROOT->slots[i].g = ROOT->slots[i].b = 0xFF;
        ROOT->slots[i].a = 0x80;
        F5_PTR_SET(ROOT->slots[i].color_ramp, void, &k_exhaust_color_ramp);
        F5_PTR_SET(ROOT->slots[i].scale_pairs, ExhaustScalePair, ROOT->slots[i].pairs);
        ROOT->slots[i].pair_count = 4;
        ROOT->slots[i].ramp_len = 0x40;
        ROOT->slots[i].life_min = 1.5f;
        ROOT->slots[i].life_max = 2.0f;
        F5_PTR_SET(ROOT->slots[i].layer_head, ExhaustLayer, ROOT->slots[i].layers);
        ROOT->slots[i].spawn_z = 0;
        ROOT->slots[i].spawn_y = 0;
        ROOT->slots[i].spawn_x = 0;
        vec3s_set(&ROOT->slots[i].spread_max, 0x1FF, 0x1FF, 0x1F);
        vec3s_set(&ROOT->slots[i].spread_min, -0xFF, -0xFF, 0xF);
        node_pending_pair_clear(&ROOT->slots[i].node_hdr);
        F5_PTR_SET(ROOT->slots[i].xform_ptr, void, &ROOT->slots[i].render_node);
        F5_PTR_SET(ROOT->slots[i].render_node, void, &ROOT->slots[i].node_hdr);
        ROOT->slots[i].render_flags = 0x320200;
        F5_PTR_SET(ROOT->slots[i].emitter_desc, void, &ROOT->slots[i].emit_flags);
        obj_texture_instance_coldtbl_register(&ROOT->slots[i].node_hdr);
    }
}

void engine_exhaust_create(ExhaustModelInst *model_inst, ExhaustXform *pose, s32 craft_id) {

    char tag_name[0x40];
    void *out_item;
    s32 i;
    s32 j;
    s32 sx, sy, sz;
    ExhaustEngTag *found;

    if (g_is_low_ram_4mb != 0 || g_current_level_id == LEVEL_DISRUPTION_OF_COMM_4 || g_current_level_id == LEVEL_DROID_CONTROL_SHIP) {
        F5_PTR_SET(g_engine_exhaust_state, void, NULL);
        return;
    }
    F5_PTR_SET(g_engine_exhaust_state, void, (ExhaustCreateState *)heap_alloc(sizeof(ExhaustCreateState), 0));
    if (F5_PTR_GET(g_engine_exhaust_state, ExhaustCreateState) != NULL) {
        mem_zero_dcache(F5_PTR_GET(g_engine_exhaust_state, ExhaustCreateState), sizeof(ExhaustCreateState));
        F5_PTR_GET(g_engine_exhaust_state, ExhaustCreateState)->xform = *pose;
        F5_PTR_SET(F5_PTR_GET(g_engine_exhaust_state, ExhaustCreateState)->model_inst, ExhaustModelInst, model_inst);
        F5_PTR_GET(g_engine_exhaust_state, ExhaustCreateState)->craft_id = craft_id;
        engine_exhaust_particle_init();
        i = 0;
        do {
            Vec3s16 *v;

            sprintf(tag_name, "eng_%c", (u8)('a' + i));
            found = hob_inst_find_tag_by_name(F5_PTR_GET(F5_PTR_GET(g_engine_exhaust_state, ExhaustCreateState)->model_inst, ExhaustModelInst), tag_name, &out_item);
            if (found == NULL) {
                break;
            }
            sx = sy = sz = 0;
            F5_PTR_SET(F5_PTR_GET(g_engine_exhaust_state, ExhaustCreateState)->eng_nodes[i], ExhaustModelNode, &F5_PTR_GET(F5_PTR_GET(g_engine_exhaust_state, ExhaustCreateState)->model_inst, ExhaustModelInst)->nodes[found->node_idx]);
            F5_PTR_GET(g_engine_exhaust_state, ExhaustCreateState)->eng_count++;
            v = F5_PTR_GET(F5_PTR_GET(found->mesh, ExhaustEngMesh)->verts, Vec3s16);
            for (j = 0; j < 4; j++, v++) {
                sx += v->x;
                sy += v->y;
                sz += v->z;
            }
            F5_PTR_GET(g_engine_exhaust_state, ExhaustCreateState)->eng_centers[i].x = (s16)(sx * 0.25f);
            F5_PTR_GET(g_engine_exhaust_state, ExhaustCreateState)->eng_centers[i].y = (s16)(sy * 0.25f);
            F5_PTR_GET(g_engine_exhaust_state, ExhaustCreateState)->eng_centers[i].z = (s16)(sz * 0.25f);
            i++;
        } while (i < 4);
    }
}

void engine_exhaust_submit(ExhaustRenderCtx *render_ctx) {

    ExhaustBasis exhaust_scale;
    ExhaustBasis node_mtx;
    ExhaustBasis center_offset;
    s32 i;

    if (F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr) == NULL) {
        return;
    }
    if (F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->state != 0) {
        s32 prev = F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->state;
        F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->state = 1;
        if (prev == 3) {
            heap_free(F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr));
            F5_PTR_SET(g_engine_exhaust_state, void, NULL);
        }
        return;
    }
    exhaust_scale.pos.y = 0.3f;
    exhaust_scale.pos.x = 0.3f;
    exhaust_scale.pos.z = 1.2f;
    for (i = 0; i < F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->count; i++) {
        hob_node_eval_world_mtx(&node_mtx, F5_PTR_GET(F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->eng_nodes[i], ExhaustModelNode));
        matrix_scatter_copy_orthonormalize(&F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->pos, &node_mtx);
        center_offset.pos.x = F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->eng_centers[i].x * FX_INV_256;
        center_offset.pos.y = F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->eng_centers[i].y * FX_INV_256;
        center_offset.pos.z = F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->eng_centers[i].z * FX_INV_256;
        mtx34_transform_point(&node_mtx, &center_offset.pos, &F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->pos);
        pose_rotate_axis_angle(&F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->pos, &F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->up, 180.0f, 0);
        F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->items[i].time = render_ctx->time;
        pose_to_mtx34_vec_scale(&F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->items[i].mtx, &F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->pos, &exhaust_scale.pos);
        F5_PTR_SET(F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->items[i].next, struct ExhaustRenderItem, F5_PTR_GET(render_ctx->head, ExhaustRenderItem));
        F5_PTR_SET(render_ctx->head, ExhaustRenderItem, &F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->items[i]);
    }
}

void engine_exhaust_shutdown(void) {

    if (F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr) != NULL) {
        F5_PTR_GET(g_engine_exhaust_state, ExhaustMgr)->state = 1;
    }
}

void engine_exhaust_camera_update(void) {
}
