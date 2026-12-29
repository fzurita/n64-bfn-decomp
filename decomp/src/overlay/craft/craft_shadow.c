/* Merged Pure-C TU: overlay/game/craft_shadow (14 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"

typedef enum ShadowTexSlot {
    SHADOW_TEX_N1_STARFIGHTER     = 0,
    SHADOW_TEX_ROUND_BLOB         = 1,
    SHADOW_TEX_RCAR_RECT          = 2,
    SHADOW_TEX_SCORCH_MARK        = 3,
    SHADOW_TEX_STAP               = 4,
    SHADOW_TEX_GIAN_SPEEDER       = 5,
    SHADOW_TEX_AAT_TANK           = 6,
    SHADOW_TEX_SITH_INFILTRATOR   = 7,
    SHADOW_TEX_TF_GUNBOAT         = 8,
    SHADOW_TEX_POLICE_CRUISER     = 9,
    SHADOW_TEX_FLASH_SPEEDER      = 10,
    SHADOW_TEX_SWAMP_SPEEDER      = 11,
    SHADOW_TEX_NABOO_BOMBER       = 12,
    SHADOW_TEX_SMUGGLER_FREIGHTER = 13,
    SHADOW_TEX_UNUSED_14          = 14,
    SHADOW_TEX_DROID_FIGHTER      = 15,
    SHADOW_TEX_DROID_BOMBER       = 16,
    SHADOW_TEX_SMUGGLER_FIGHTER   = 17
} ShadowTexSlot;

typedef struct {
    s16 tex_type;
    u8 pad2[2];
    s8 flags;
    u8 pad5[3];
} ShadowTexDesc;

typedef struct {
    u8 pad0[0x34];
    s32 flags;
} ShadowTexHeader;

typedef struct {
    Vec3f v;
    u8 pad[0x34];
} Vec3Pad;

typedef Vec3Pad ShadowSubmitVec3Pad;

typedef struct {
    Vec3f pos; /* 0x00 */
    Vec3f fwd; /* 0x0C */
    Vec3f up;  /* 0x18 */
} ShadowSubmitBasis;

typedef struct {
    u8 pad_00[0x04];
    F5_PTR_CELL(Vec3f) cam_pos;   /* 0x04 */
    u8 pad_08[0x04];
    F5_PTR_CELL(void) list_head;  /* 0x0C */
} ShadowRenderCtx;

typedef struct ShadowGridPoly {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u32 tex_id;
    /* 0x0C */ u8 pad_0c[0x8];
    /* 0x14 */ s16 uv_u0;
    /* 0x16 */ u16 pad_16;
    /* 0x18 */ s16 uv_v0;
    /* 0x1A */ u16 pad_1a;
    /* 0x1C */ s16 uv_u1;
    /* 0x1E */ u16 pad_1e;
    /* 0x20 */ s16 uv_v1;
    /* 0x22 */ u16 pad_22;
    /* 0x24 */ u8 color_rgb[3];
    /* 0x27 */ u8 alpha;
} ShadowGridPoly;

typedef struct {
    /* 0x00 */ s32 poly_pad_a8;
    /* 0x04 */ s32 poly_flags;
    /* 0x08 */ F5_PTR_CELL(ShadowGridPoly) poly_ptr;
    /* 0x0C */ u32 poly_count;
} ShadowMeshBuf;

typedef struct ShadowMeshObj {
    /* 0x00 */ f32 offset_x;
    /* 0x04 */ f32 offset_z;
    /* 0x08 */ f32 half_w;
    /* 0x0C */ f32 half_h;
    /* 0x10 */ f32 sun_proj_scale;
    /* 0x14 */ f32 max_height;
    /* 0x18 */ f32 opacity;
    /* 0x1C */ s16 fade;
    /* 0x1E */ s8 raycast_timer;
    /* 0x1F */ u8 pad_1f;
    /* 0x20 */ F5_PTR_CELL(void) list_next;
    /* 0x24 */ s32 node_pad24;
    /* 0x28 */ s32 node_flags;
    /* 0x2C */ F5_PTR_CELL(void) xform_ptr;
    /* 0x30 */ F5_PTR_CELL(void) render_node;
    /* 0x34 */ f32 mtx[9];
    /* 0x58 */ Vec3f pos;
    /* 0x64 */ s32 pending_next;
    /* 0x68 */ s32 pending_prev;
    /* 0x6C */ u32 render_flags;
    /* 0x70 */ s32 draw_group;
    /* 0x74 */ s32 sort_key;
    /* 0x78 */ s32 sort_pad78;
    /* 0x7C */ s32 draw_order;
    /* 0x80 */ s32 mesh_flags;
    /* 0x84 */ union {
        F5_PTR_CELL(void) p;
        s32 w;
    } mesh_hdr;
    /* 0x88 */ F5_PTR_CELL(void) vtx_buf;
    /* 0x8C */ s32 vtx_flags;
    /* 0x90 */ u8 pad_90[0x18];
    /* 0xA8 */ ShadowMeshBuf mesh;
    /* 0xB8 */ ShadowGridPoly polys[4];
    /* 0x158 */ Vec3f verts[9];
} ShadowMeshObj;

typedef ShadowMeshObj ShadowSubmitObj;

typedef struct {
    u8 pad_00[0x34];
    Vec3f sun_dir; /* 0x34 */
} ShadowTerrainEnv;

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ F5_PTR_CELL(ShadowMeshObj) mesh;
    /* 0x10 */ f32 alpha;
    /* 0x14 */ f32 fade_rate;
} DecalActorData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x04];
    /* 0x04 */ F5_PTR_CELL(DecalActorData) data;
    /* 0x08 */ u8 pad_08[0x0C];
    /* 0x14 */ s32 id;
} DecalActor;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
    /* 0x08 */ f32 half_w;
    /* 0x0C */ f32 half_h;
    /* 0x10 */ f32 fade_rate;
    /* 0x14 */ u16 tex_id;
    /* 0x16 */ u8 pad[0x40 - 0x16];
} ScorchDecalSpawnArg;

typedef struct {
    F5_PTR_CELL(void) pose_ptr;
    union {
        f32 f;
        s32 bits;
    } half_w;
    union {
        f32 f;
        s32 bits;
    } half_h;
    union {
        u16 u;
        s16 s;
    } tex_id;
    u8 pad[0x40 - 0xE];
} StaticDecalSpawnArg;

typedef struct {
    u8 pad_00[0x08];
    u32 poly0_tex;
    u8 pad_0C[0x24];
    u32 poly1_tex;
    u8 pad_34[0x1C];
    s32 mesh_hdr_pad;
    s32 mesh_hdr_flags;
    F5_PTR_CELL(void) poly_ptr;
    s32 poly_count;
    s32 pending_pair[2];
    s32 render_flags;
    s32 draw_group;
    u8 pad70[0x10];
    F5_PTR_CELL(void) mesh_hdr;
    F5_PTR_CELL(void) vtx_ptr;
    u8 pad88[0x1C];
} ShadowQuadTemplate;

typedef struct {
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 is_prio;
    /* 0x08 */ s32 dirty;
    /* 0x0C */ s32 cache_ground_y;
    /* 0x10 */ f32 offset_x;
    /* 0x14 */ f32 offset_z;
    /* 0x18 */ f32 scale_x;
    /* 0x1C */ f32 scale_z;
    /* 0x20 */ f32 sun_proj_scale;
    /* 0x24 */ f32 max_height;
    /* 0x28 */ f32 opacity;
    /* 0x2C */ s16 fade;
    /* 0x2E */ s8 raycast_timer;
    /* 0x2F */ u8 pad_2f;
    /* 0x30 */ union {
        f32 f;
        s32 bits;
    } ground_y;
    /* 0x34 */ Vec3f prev_pos;
    /* 0x40 */ Vec3f prev_fwd;
    /* 0x4C */ F5_PTR_CELL(void) render_node;
    /* 0x50 */ f32 mtx[12];
    /* 0x80 */ F5_PTR_CELL(void) list_next;
    /* 0x84 */ s32 node_pad84;
    /* 0x88 */ s32 node_flags;
    /* 0x8C */ F5_PTR_CELL(void) xform_ptr;
    /* 0x90 */ s32 pending_next;
    /* 0x94 */ F5_PTR_CELL(void) quad_node;
    /* 0x98 */ u32 render_flags;
    /* 0x9C */ s32 draw_group;
    /* 0xA0 */ u8 pad_a0[7];
    /* 0xA7 */ u8 alpha;
    /* 0xA8 */ u8 pad_a8[0x2C];
} ShadowPoolSlot;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} Pose30;

typedef struct {
    Pose30 p;
    u8 pad[0x10];
} Pose30Pad;

typedef struct {
    u8 pad00[0x10];
    Vec3f normal;
    u8 pad1C[0x24];
} HitInfo;

extern const char k_str_pl_crafts_shd2[];
extern ShadowGridPoly k_shadow_grid_polys[4];
extern u16 g_shadow_cur_sector_id;
extern s32 g_frame_count;
extern u8 g_is_indoor_sector_level;
extern u16 g_shadow_raycast_frame_cnt;
extern s32 g_shadow_raycast_last_frame;
extern u32 g_entity_list_targetable[];
extern u8 k_shadow_quad_template[0x50];
extern s32 k_shadow_quad_verts;
extern s32 g_shadow_active_flag;
extern u8 g_has_heightmap_terrain;
extern u8 g_current_level_id;
extern s32 g_entity_list_decals[];

extern u16 tex_desc_relay(ShadowTexDesc *, s8 *);
extern u32 get_palette_texel_cursor_gap(void);
extern void sprintf(char *, const char *, s32);
extern s8 *asset_load_file(char *, s32);
extern void tex_hdr_relocate(s8 *, s8 *);
extern f32 terrain_get_height_raw(f32, f32, s32);
extern void *heap_alloc(s32, s32);
extern void node_pending_pair_clear(void *);
extern void cast_walk_rec_init_triple(f32 *, f32, f32, f32);
extern Vec3f *camera_get_active(s32);
extern s32 fx_rand_int(void);
extern void actor_destroy(s32);
extern void mem_zero_dcache(void *, s32);
extern f32 vec3_normalize(Vec3f *);
extern void pose_to_mtx34_vec_scale(void *, void *, Vec3f *);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern s32 actor_create(void *, void *, s32, s32);
void shadow_pool_alloc(void);
s32 actor_static_decal_handler(DecalActor *actor_obj, u16 msg_id, StaticDecalSpawnArg *event_data);

const char k_str_pl_crafts_shd2[20] = "pl_crafts/sh%02d";

extern void heap_free(void *);
extern void c_memcpy(void *, void *, s32);
extern s32 hob_sphere_frustum_cull(void *, void *, f32);
extern f32 terrain_get_height_with_water(f32, f32, void *);
extern s32 terrain_raycast(void *, void *, s32, u16);
extern f32 world_get_ground_height(void *, u16, void *);
extern s32 sector_coll_raycast(u16, void *, void *, void *, u16);
extern F5Ptr32 g_terrain_state;
extern F5_PTR_CELL(void) g_shadow_cur_pose;
extern u32 actor_list_add(u32, void *);
extern ShadowQuadTemplate g_shadow_quad_meshes[0x12];
extern F5_PTR_CELL(void) g_shadow_slot_pool;
extern u32 g_shadow_normal_count;
extern u32 g_shadow_prio_count;

void shadow_load_texture(s32 slot_idx) {
    extern u16 g_shadow_tex_ids[];

    ShadowTexDesc tex_desc;
    char file_path[64];
    s8 *tex_hdr;
    u16 *tex_ids = g_shadow_tex_ids;
    u16 *slot_entry = &tex_ids[slot_idx];
    s8 *file_buf;

    if (*slot_entry == INVALID_IDX_U16) {
        if (get_palette_texel_cursor_gap() < 0x2000U) {
            *slot_entry = tex_ids[SHADOW_TEX_ROUND_BLOB];
        } else {
            sprintf(file_path, k_str_pl_crafts_shd2, slot_idx);
            file_buf = asset_load_file(file_path, 0);
            tex_hdr = file_buf + 4;
            tex_hdr_relocate(tex_hdr, tex_hdr);
            tex_desc.tex_type = 1;
            ((ShadowTexHeader *)file_buf)->flags |= 0x20000000;
            tex_desc.flags = 0;
            *slot_entry = tex_desc_relay(&tex_desc, tex_hdr);
            heap_free(file_buf);
        }
        if (g_shadow_tex_ids[SHADOW_TEX_ROUND_BLOB] == INVALID_IDX_U16) {
            shadow_load_texture(SHADOW_TEX_ROUND_BLOB);
        }
        if (g_shadow_tex_ids[SHADOW_TEX_RCAR_RECT] == INVALID_IDX_U16) {
            shadow_load_texture(SHADOW_TEX_RCAR_RECT);
        }
        if (g_shadow_tex_ids[SHADOW_TEX_SCORCH_MARK] == INVALID_IDX_U16) {
            shadow_load_texture(SHADOW_TEX_SCORCH_MARK);
        }
    }
}

void shadow_project_grid_verts(Vec3f *ground_pos, ShadowMeshObj *grid_mesh, ShadowSubmitBasis *pose, s32 flat_y) {
    Vec3Pad right;
    Vec3f *verts = grid_mesh->verts;
    f32 w = grid_mesh->half_w;
    f32 h = grid_mesh->half_h;

    if (pose->up.y >= 0.0f) {
        right.v.x = (pose->up.y * pose->fwd.z - pose->up.z * pose->fwd.y) * w;
        right.v.y = (pose->up.z * pose->fwd.x - pose->up.x * pose->fwd.z) * w;
        right.v.z = (pose->up.x * pose->fwd.y - pose->up.y * pose->fwd.x) * w;
    } else {
        right.v.x = -(pose->up.y * pose->fwd.z - pose->up.z * pose->fwd.y) * w;
        right.v.y = -(pose->up.z * pose->fwd.x - pose->up.x * pose->fwd.z) * w;
        right.v.z = -(pose->up.x * pose->fwd.y - pose->up.y * pose->fwd.x) * w;
    }

    verts[0].x = pose->fwd.x * h - right.v.x;
    verts[0].z = pose->fwd.z * h - right.v.z;
    verts[2].x = pose->fwd.x * h + right.v.x;
    verts[2].z = pose->fwd.z * h + right.v.z;
    verts[6].x = -pose->fwd.x * h - right.v.x;
    verts[6].z = -pose->fwd.z * h - right.v.z;
    verts[8].x = -pose->fwd.x * h + right.v.x;
    verts[8].z = -pose->fwd.z * h + right.v.z;

    if (flat_y != 0) {
        verts[0].y = 0.0f;
        verts[2].y = 0.0f;
        verts[6].y = 0.0f;
        verts[8].y = 0.0f;
    } else {
        verts[0].y = terrain_get_height_raw(ground_pos->x + verts[0].x, ground_pos->z + verts[0].z, 0) - ground_pos->y;
        verts[2].y = terrain_get_height_raw(ground_pos->x + verts[2].x, ground_pos->z + verts[2].z, 0) - ground_pos->y;
        verts[6].y = terrain_get_height_raw(ground_pos->x + verts[6].x, ground_pos->z + verts[6].z, 0) - ground_pos->y;
        verts[8].y = terrain_get_height_raw(ground_pos->x + verts[8].x, ground_pos->z + verts[8].z, 0) - ground_pos->y;
    }

    verts[1].x = verts[0].x + (verts[2].x - verts[0].x) * 0.5f;
    verts[1].z = verts[0].z + (verts[2].z - verts[0].z) * 0.5f;
    verts[3].x = verts[0].x + (verts[6].x - verts[0].x) * 0.5f;
    verts[3].z = verts[0].z + (verts[6].z - verts[0].z) * 0.5f;
    verts[4].x = verts[0].x + (verts[8].x - verts[0].x) * 0.5f;
    verts[4].z = verts[0].z + (verts[8].z - verts[0].z) * 0.5f;
    verts[5].x = verts[8].x + (verts[2].x - verts[8].x) * 0.5f;
    verts[5].z = verts[8].z + (verts[2].z - verts[8].z) * 0.5f;
    verts[7].x = verts[8].x + (verts[6].x - verts[8].x) * 0.5f;
    verts[7].z = verts[8].z + (verts[6].z - verts[8].z) * 0.5f;

    if (flat_y != 0) {
        verts[1].y = 0.0f;
        verts[3].y = 0.0f;
        verts[4].y = 0.0f;
        verts[5].y = 0.0f;
        verts[7].y = 0.0f;
    } else {
        verts[1].y = terrain_get_height_raw(ground_pos->x + verts[1].x, ground_pos->z + verts[1].z, 0) - ground_pos->y;
        verts[3].y = terrain_get_height_raw(ground_pos->x + verts[3].x, ground_pos->z + verts[3].z, 0) - ground_pos->y;
        verts[4].y = terrain_get_height_raw(ground_pos->x + verts[4].x, ground_pos->z + verts[4].z, 0) - ground_pos->y;
        verts[5].y = terrain_get_height_raw(ground_pos->x + verts[5].x, ground_pos->z + verts[5].z, 0) - ground_pos->y;
        verts[7].y = terrain_get_height_raw(ground_pos->x + verts[7].x, ground_pos->z + verts[7].z, 0) - ground_pos->y;
    }
}

ShadowMeshObj *shadow_mesh_alloc(f32 half_w, f32 half_h, u16 tex_slot) {
    extern u16 g_shadow_tex_ids[];

    ShadowMeshObj *obj;
    u32 idx;
    u16 tex;
    u32 tex_hi;

    obj = heap_alloc(sizeof(ShadowMeshObj), 0);
    idx = tex_slot & 0xFF;
    shadow_load_texture(idx);
    tex = g_shadow_tex_ids[idx];
    F5_PTR_SET(obj->xform_ptr, void, &obj->render_node);
    obj->render_flags = 0x02960001;
    obj->node_flags = 0;
    F5_PTR_SET(obj->list_next, void, NULL);
    F5_PTR_SET(obj->render_node, void, &obj->pending_next);
    obj->pending_next = 0;
    obj->pending_prev = 0;
    obj->draw_group = 0;
    obj->draw_order = 0;
    obj->sort_key = 0;
    F5_PTR_SET(obj->mesh_hdr.p, void, &obj->mesh.poly_pad_a8);
    F5_PTR_SET(obj->vtx_buf, void, obj->verts);
    obj->vtx_flags = 0;
    node_pending_pair_clear(&obj->pending_next);
    obj->mesh.poly_flags = 0;
    obj->mesh.poly_pad_a8 = 0;
    F5_PTR_SET(obj->mesh.poly_ptr, ShadowGridPoly, obj->polys);
    obj->mesh.poly_count = 4;
    c_memcpy(obj->polys, k_shadow_grid_polys, sizeof(obj->polys));
    tex_hi = F5_PACK_MAT_ONLY(tex);
    obj->polys[3].tex_id = tex_hi;
    obj->polys[2].tex_id = tex_hi;
    obj->polys[1].tex_id = tex_hi;
    obj->polys[0].tex_id = tex_hi;
    if (tex == g_shadow_tex_ids[SHADOW_TEX_SCORCH_MARK]) {
        obj->polys[3].uv_v0 = 0x800;
        obj->polys[3].uv_u0 = 0x800;
        obj->polys[2].uv_v1 = 0x800;
        obj->polys[2].uv_u1 = 0x800;
        obj->polys[1].uv_v0 = 0x800;
        obj->polys[1].uv_u0 = 0x800;
        obj->polys[0].uv_v1 = 0x800;
        obj->polys[0].uv_u1 = 0x800;
        obj->polys[3].uv_v1 = 0x1000;
        obj->polys[3].uv_u1 = 0x1000;
        obj->polys[1].uv_v1 = 0x1000;
        obj->polys[1].uv_u1 = 0x1000;
    }
    g_shadow_cur_sector_id = 0xFFFF;
    obj->half_w = half_w;
    obj->half_h = half_h;
    obj->offset_x = obj->offset_z = 0.0f;
    obj->max_height = 100.0f;
    switch (idx) {
    case SHADOW_TEX_N1_STARFIGHTER:
    case SHADOW_TEX_STAP:
    case SHADOW_TEX_GIAN_SPEEDER:
    case SHADOW_TEX_AAT_TANK:
    case SHADOW_TEX_SITH_INFILTRATOR:
    case SHADOW_TEX_POLICE_CRUISER:
    case SHADOW_TEX_FLASH_SPEEDER:
    case SHADOW_TEX_NABOO_BOMBER:
    case SHADOW_TEX_UNUSED_14:
    case SHADOW_TEX_DROID_FIGHTER:
        obj->opacity = 0.5f;
        break;
    default:
        obj->opacity = 1.0f;
        break;
    }
    obj->raycast_timer = 0;
    obj->fade = 0xFF;
    obj->sun_proj_scale = 0.5f;
    return obj;
}

static inline void set_mesh_alpha(ShadowMeshBuf *mesh, u8 alpha) {
    u32 i;
    ShadowGridPoly *vtx = F5_PTR_GET(mesh->poly_ptr, ShadowGridPoly);
    for (i = 0; i < mesh->poly_count; i++) {
        vtx->alpha = alpha;
        vtx++;
    }
}

static inline s32 iabs(s32 x) {
    return (x < 0) ? -x : x;
}

void shadow_mesh_submit(ShadowRenderCtx *render_ctx, ShadowSubmitBasis *pose, ShadowSubmitObj *shadow_obj, u16 sector_id, s32 force_flat) {

    ShadowSubmitVec3Pad ground_pos;
    ShadowSubmitVec3Pad ray_dir;
    u8 hit[0x40];
    ShadowSubmitVec3Pad cam;
    f32 dy;

    g_shadow_cur_sector_id = sector_id;
    F5_PTR_SET(g_shadow_cur_pose, void, (void *)(pose));

    if (pose != NULL) {
        f32 x = pose->pos.x + pose->fwd.x * shadow_obj->offset_z
            + (pose->up.y * pose->fwd.z - pose->up.z * pose->fwd.y) * shadow_obj->offset_x;
        f32 z = pose->pos.z + pose->fwd.z * shadow_obj->offset_z
            + (pose->up.x * pose->fwd.y - pose->up.y * pose->fwd.x) * shadow_obj->offset_x;
        ground_pos.v.x = x;
        ground_pos.v.z = z;
        if (g_is_indoor_sector_level != 0) {
            ground_pos.v.y = pose->pos.y;
            ground_pos.v.y = world_get_ground_height(&ground_pos.v, g_shadow_cur_sector_id, 0);
            if (ground_pos.v.y == -690000.0f) {
                return;
            }
        } else {
            ground_pos.v.y = terrain_get_height_with_water(x, z, 0);
            dy = (ground_pos.v.y - pose->pos.y) * shadow_obj->sun_proj_scale;
            ground_pos.v.x += F5_PTR(ShadowTerrainEnv, g_terrain_state)->sun_dir.x * dy;
            ground_pos.v.z += F5_PTR(ShadowTerrainEnv, g_terrain_state)->sun_dir.z * dy;
            ground_pos.v.y = terrain_get_height_with_water(ground_pos.v.x, ground_pos.v.z, 0);
        }
    } else {
        ground_pos.v.x = shadow_obj->pos.x;
        ground_pos.v.y = shadow_obj->pos.y;
        ground_pos.v.z = shadow_obj->pos.z;
    }

    if (render_ctx == NULL || hob_sphere_frustum_cull(render_ctx, &ground_pos.v, (shadow_obj->half_h < shadow_obj->half_w) ? shadow_obj->half_w : shadow_obj->half_h) != 0) {
        if (render_ctx == NULL) {
            cam.v = *camera_get_active(0);
        } else {
            cam.v = *F5_PTR_GET(render_ctx->cam_pos, Vec3f);
        }

        shadow_obj->raycast_timer--;
        if (shadow_obj->raycast_timer <= 0) {
            if (g_shadow_raycast_last_frame != g_frame_count) {
                g_shadow_raycast_frame_cnt = 0;
                g_shadow_raycast_last_frame = g_frame_count;
            }
            if (g_shadow_raycast_frame_cnt < 3) {
                g_shadow_raycast_frame_cnt++;
                ray_dir.v.x = cam.v.x - ground_pos.v.x;
                ray_dir.v.y = cam.v.y - ground_pos.v.y;
                ray_dir.v.z = cam.v.z - ground_pos.v.z;
                if (g_is_indoor_sector_level != 0) {
                    if (sector_coll_raycast(g_shadow_cur_sector_id, &ground_pos.v, &ray_dir.v, hit, 0x20) != 0) {
                        shadow_obj->fade = -iabs(shadow_obj->fade);
                    } else if (shadow_obj->fade <= 0) {
                        shadow_obj->fade = (shadow_obj->fade == 0) ? 1 : -shadow_obj->fade;
                    }
                } else {
                    if (terrain_raycast(&ground_pos.v, &ray_dir.v, hit, 0x20) != 0) {
                        shadow_obj->fade = -iabs(shadow_obj->fade);
                    } else if (shadow_obj->fade <= 0) {
                        shadow_obj->fade = (shadow_obj->fade == 0) ? 1 : -shadow_obj->fade;
                    }
                }
                shadow_obj->raycast_timer = (fx_rand_int() & 7) + 4;
            } else {
                shadow_obj->raycast_timer = fx_rand_int() & 7;
            }
        }

        if (shadow_obj->fade != 0) {
            if (shadow_obj->fade < 0) {
                shadow_obj->fade += 0x20;
                if (shadow_obj->fade >= 0) {
                    shadow_obj->fade = 0;
                }
            } else {
                shadow_obj->fade += 0x20;
                if (shadow_obj->fade >= 0x100) {
                    shadow_obj->fade = 0xFF;
                }
            }

            if (pose == NULL) {
                set_mesh_alpha(&shadow_obj->mesh, (u8)(u32)(shadow_obj->opacity * (f32)iabs(shadow_obj->fade)));
            } else {
                dy = 1.0f - ((ground_pos.v.y - pose->pos.y) / shadow_obj->max_height);
                if (dy < 0.0f) {
                    dy = 0.0f;
                }
                if (dy > 1.0f) {
                    dy = 1.0f;
                }
                set_mesh_alpha(&shadow_obj->mesh, (u8)(u32)(dy * shadow_obj->opacity * (f32)iabs(shadow_obj->fade)));
                shadow_project_grid_verts(&ground_pos.v, shadow_obj, pose, (g_is_indoor_sector_level != 0 || force_flat != 0));
                cast_walk_rec_init_triple(shadow_obj->mtx, ground_pos.v.x, ground_pos.v.y, ground_pos.v.z);
            }

            if (render_ctx != NULL) {
                void *old = F5_PTR_GET(render_ctx->list_head, void);
                F5_PTR_SET(render_ctx->list_head, void, &shadow_obj->list_next);
                F5_PTR_SET(shadow_obj->list_next, void, old);
            }
        }
    }
}

s32 actor_scorch_decal_handler(DecalActor *obj, u16 msg, void *event_data) {

    DecalActorData *data = F5_PTR_GET(obj->data, DecalActorData);

    switch (msg) {
    case ACTOR_MSG_INIT: {
        ScorchDecalSpawnArg *p = (ScorchDecalSpawnArg *)event_data;
        ShadowMeshObj *mesh;
        ShadowSubmitBasis xf;

        data->alpha = 1.0f;
        data->fade_rate = p->fade_rate;
        mesh = shadow_mesh_alloc(p->half_w, p->half_h, p->tex_id);
        F5_PTR_SET(data->mesh, ShadowMeshObj, mesh);
        if (mesh == NULL) {
            actor_destroy(obj->id);
            return 1;
        }
        mesh->opacity = data->alpha;
        mesh->max_height = 100.0f;
        mesh->sun_proj_scale = 0.0f;
        xf.pos.x = p->x;
        xf.pos.y = 0.0f;
        xf.pos.z = p->z;
        xf.fwd.x = 0.0f;
        xf.fwd.y = 0.0f;
        xf.fwd.z = 1.0f;
        xf.up.x = 0.0f;
        xf.up.y = 1.0f;
        xf.up.z = 0.0f;
        shadow_mesh_submit(NULL, &xf, mesh, 0xFFFF, 0);
        mesh->render_flags = (mesh->render_flags & 0xF1FFFFFF) | 0x08000000;
        data->pos.x = mesh->pos.x;
        data->pos.y = mesh->pos.y;
        data->pos.z = mesh->pos.z;
        actor_list_add(g_entity_list_targetable[0], obj);
        return 1;
    }
    case ACTOR_MSG_FREE:
        heap_free(F5_PTR_GET(data->mesh, ShadowMeshObj));
        return 1;
    case ACTOR_MSG_UPDATE:
        data->alpha -= data->fade_rate * (*(f32 *)event_data);
        if (data->alpha <= 0.0f) {
            actor_destroy(obj->id);
            return 1;
        }
        F5_PTR_GET(data->mesh, ShadowMeshObj)->opacity = data->alpha;
        break;
    case ACTOR_MSG_DRAW:
        shadow_mesh_submit(event_data, NULL, F5_PTR_GET(data->mesh, ShadowMeshObj), 0xFFFF, 0);
        break;
    }
    return 1;
}

void shadow_system_init(void) {
    extern u16 g_shadow_tex_ids[0x12];

    s32 i;

    for (i = 0; i < 0x12; i++) {
        g_shadow_tex_ids[i] = 0xFFFF;
    }
    mem_zero_dcache(g_shadow_quad_meshes, sizeof(g_shadow_quad_meshes));
    for (i = 0; i < 0x12; i++) {
        c_memcpy(&g_shadow_quad_meshes[i], k_shadow_quad_template, 0x50);
        g_shadow_quad_meshes[i].poly_count = 2;
        F5_PTR_SET(g_shadow_quad_meshes[i].poly_ptr, void, &g_shadow_quad_meshes[i]);
        g_shadow_quad_meshes[i].render_flags = 0x02960008;
        g_shadow_quad_meshes[i].draw_group = 1;
        F5_PTR_SET(g_shadow_quad_meshes[i].mesh_hdr, void, &g_shadow_quad_meshes[i].mesh_hdr_pad);
        F5_PTR_SET(g_shadow_quad_meshes[i].vtx_ptr, void, &k_shadow_quad_verts);
        node_pending_pair_clear(g_shadow_quad_meshes[i].pending_pair);
    }
    g_shadow_active_flag = 0;
    shadow_pool_alloc();
}

void shadow_pool_alloc(void) {

    u8 *mem;
    ShadowPoolSlot *slot_hdr;
    u32 i;

    if (g_has_heightmap_terrain == 0 && g_is_indoor_sector_level == 0) {
        F5_PTR_SET(g_shadow_slot_pool, void, (void *)(NULL));
        g_shadow_normal_count = 0;
        g_shadow_prio_count = 0;
        return;
    }
    mem = heap_alloc(0x2120, 0);
    F5_PTR_SET(g_shadow_slot_pool, void, (void *)(mem));
    mem_zero_dcache(mem, 0x2120);
    slot_hdr = F5_PTR_GET(g_shadow_slot_pool, ShadowPoolSlot);
    for (i = 0; i < 0x28U; i++) {
        slot_hdr->active = 0;
        slot_hdr->is_prio = 0;
        slot_hdr++;
    }
    g_shadow_normal_count = 0;
    g_shadow_prio_count = 0;
}

static inline void shadow_slot_vec_zero(Vec3f *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

ShadowPoolSlot *shadow_slot_acquire(f32 scale_x, f32 scale_z, u16 tex_slot, s32 cache_ground_y, s32 is_prio) {
    extern u16 g_shadow_tex_ids[];

    ShadowPoolSlot *slot;
    u32 i;
    u8 type;

    if (!g_has_heightmap_terrain && !g_is_indoor_sector_level) {
        return NULL;
    }
    if (g_current_level_id == LEVEL_SPECIAL_DARK) {
        return NULL;
    }

    slot = NULL;
    if (is_prio != 0 && g_shadow_prio_count < 10) {
        for (i = 30; i < 40; i++) {
            if (((ShadowPoolSlot *)F5_PTR_GET(g_shadow_slot_pool, void))[i].active == 0) {
                slot = &((ShadowPoolSlot *)F5_PTR_GET(g_shadow_slot_pool, void))[i];
                slot->is_prio = 1;
                g_shadow_prio_count++;
                break;
            }
        }
    } else if (g_shadow_normal_count < 30) {
        for (i = 0; i < 30; i++) {
            if (((ShadowPoolSlot *)F5_PTR_GET(g_shadow_slot_pool, void))[i].active == 0) {
                slot = &((ShadowPoolSlot *)F5_PTR_GET(g_shadow_slot_pool, void))[i];
                slot->is_prio = 0;
                g_shadow_normal_count++;
                break;
            }
        }
    }

    if (slot == NULL) {
        return NULL;
    }

    type = (u8)tex_slot;
    shadow_load_texture(type);

    F5_PTR_SET(slot->xform_ptr, void, &slot->render_node);
    F5_PTR_SET(slot->render_node, void, &slot->pending_next);
    slot->node_flags = 0;
    F5_PTR_SET(slot->list_next, void, NULL);
    slot->pending_next = 0;
    g_shadow_quad_meshes[type].poly0_tex = F5_PACK_MAT_ONLY(g_shadow_tex_ids[type]);
    g_shadow_quad_meshes[type].poly1_tex = F5_PACK_MAT_ONLY(g_shadow_tex_ids[type]);
    F5_PTR_SET(slot->quad_node, void, g_shadow_quad_meshes[type].pending_pair);
    slot->render_flags = 0x02960005;
    slot->draw_group = 1;
    node_pending_pair_clear(&slot->pending_next);

    slot->scale_x = scale_x;
    slot->scale_z = scale_z;
    slot->offset_x = slot->offset_z = 0.0f;
    slot->max_height = 20.0f;

    if (type == SHADOW_TEX_STAP || type == SHADOW_TEX_FLASH_SPEEDER || type == SHADOW_TEX_AAT_TANK ||
        type == SHADOW_TEX_POLICE_CRUISER || type == SHADOW_TEX_SITH_INFILTRATOR || type == SHADOW_TEX_NABOO_BOMBER ||
        type == SHADOW_TEX_ROUND_BLOB || type == SHADOW_TEX_SMUGGLER_FREIGHTER || type == SHADOW_TEX_SMUGGLER_FIGHTER ||
        type == SHADOW_TEX_GIAN_SPEEDER) {
        slot->opacity = 0.5f;
    } else {
        slot->opacity = 1.0f;
    }

    slot->fade = 0xFF;
    slot->active = 1;
    slot->dirty = 1;
    slot->raycast_timer = 0;
    slot->cache_ground_y = cache_ground_y;
    slot->ground_y.bits = 0;
    slot->sun_proj_scale = 0.5f;
    shadow_slot_vec_zero(&slot->prev_fwd);
    shadow_slot_vec_zero(&slot->prev_pos);

    return slot;
}

static __inline__ s32 v3_eq(Vec3f *a, Vec3f *b) {
    return a->x == b->x && a->y == b->y && a->z == b->z;
}

static __inline__ s32 iabs32(s32 x) {
    return (x < 0) ? -x : x;
}

static __inline__ void v3_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

#define BUILD_SHADOW_MTX(sh, ent, gpos_v, norm_v) do { \
    Vec3Pad right; \
    Pose30Pad pose; \
    Vec3Pad scale; \
    pose.p.up = (norm_v); \
    pose.p.fwd = (ent)->fwd; \
    pose.p.pos = (gpos_v); \
    vec3_cross(&right.v, &pose.p.up, &pose.p.fwd); \
    vec3_cross(&pose.p.up, &pose.p.fwd, &right.v); \
    vec3_normalize(&pose.p.up); \
    v3_set(&scale.v, (sh)->scale_x, 1.0f, (sh)->scale_z); \
    pose_to_mtx34_vec_scale((sh)->mtx, &pose.p, &scale.v); \
} while (0)
void shadow_slot_submit(ShadowRenderCtx *scene_ctx, ShadowSubmitBasis *ent_pose, ShadowPoolSlot *shadow, u16 sector_id) {

    Vec3Pad gpos;
    Vec3Pad ray;
    HitInfo hit;
    Vec3Pad norm;
    s32 need_update;
    s32 built;
    f32 dy;

    if (g_has_heightmap_terrain == 0 && g_is_indoor_sector_level == 0) {
        return;
    }

    need_update = 0;
    if (shadow->dirty != 0 ||
        !v3_eq(&ent_pose->pos, &shadow->prev_pos) ||
        !v3_eq(&ent_pose->fwd, &shadow->prev_fwd) ||
        ent_pose->pos.x != shadow->mtx[9] ||
        ent_pose->pos.z != shadow->mtx[11]) {
        need_update = 1;
    }

    g_shadow_cur_sector_id = sector_id;
    F5_PTR_SET(g_shadow_cur_pose, void, (void *)(ent_pose));

    if (ent_pose != NULL && need_update != 0) {
        gpos.v.x = ent_pose->pos.x + ent_pose->fwd.x * shadow->offset_z +
                   (ent_pose->up.y * ent_pose->fwd.z - ent_pose->up.z * ent_pose->fwd.y) * shadow->offset_x;
        gpos.v.z = ent_pose->pos.z + ent_pose->fwd.z * shadow->offset_z +
                   (ent_pose->up.x * ent_pose->fwd.y - ent_pose->up.y * ent_pose->fwd.x) * shadow->offset_x;
        if (g_is_indoor_sector_level != 0) {
            if (shadow->cache_ground_y == 0 || shadow->dirty != 0) {
                gpos.v.y = ent_pose->pos.y - 1.0f;
                gpos.v.y = world_get_ground_height(&gpos.v, g_shadow_cur_sector_id, &hit);
                if (gpos.v.y == -690000.0f) {
                    return;
                }
                norm.v = hit.normal;
            } else {
                gpos.v.y = shadow->ground_y.f;
                norm.v.x = shadow->mtx[1];
                norm.v.y = shadow->mtx[4];
                norm.v.z = shadow->mtx[7];
                vec3_normalize(&norm.v);
            }
        } else {
            gpos.v.y = terrain_get_height_with_water(gpos.v.x, gpos.v.z, &hit);
            dy = (gpos.v.y - ent_pose->pos.y) * shadow->sun_proj_scale;
            gpos.v.x += F5_PTR(ShadowTerrainEnv, g_terrain_state)->sun_dir.x * dy;
            gpos.v.z += F5_PTR(ShadowTerrainEnv, g_terrain_state)->sun_dir.z * dy;
            gpos.v.y = terrain_get_height_with_water(gpos.v.x, gpos.v.z, &hit);
            norm.v = hit.normal;
        }
        shadow->ground_y.f = gpos.v.y;
        shadow->prev_pos = ent_pose->pos;
        shadow->prev_fwd = ent_pose->fwd;
    } else {
        gpos.v.x = shadow->mtx[9];
        gpos.v.y = shadow->mtx[10];
        gpos.v.z = shadow->mtx[11];
    }

    built = 0;
    if (shadow->dirty != 0) {
        Vec3Pad right;
        Pose30Pad pose;
        Vec3Pad scale;
        pose.p.up = norm.v;
        pose.p.fwd = ent_pose->fwd;
        pose.p.pos = gpos.v;
        vec3_cross(&right.v, &pose.p.up, &pose.p.fwd);
        vec3_cross(&pose.p.up, &pose.p.fwd, &right.v);
        vec3_normalize(&pose.p.up);
        v3_set(&scale.v, shadow->scale_x, 1.0f, shadow->scale_z);
        pose_to_mtx34_vec_scale(shadow->mtx, &pose.p, &scale.v);
        built = 1;
    }
    shadow->dirty = 0;

    if (scene_ctx != NULL) {
        f32 rad = (shadow->scale_z < shadow->scale_x) ? shadow->scale_x : shadow->scale_z;
        if (hob_sphere_frustum_cull(scene_ctx, &gpos.v, rad) == 0) {
            return;
        }
    }

    if (--shadow->raycast_timer <= 0) {
        if (g_shadow_raycast_last_frame != g_frame_count) {
            g_shadow_raycast_frame_cnt = 0;
            g_shadow_raycast_last_frame = g_frame_count;
        }
        if (g_shadow_raycast_frame_cnt < 3U) {
            ray.v.x = F5_PTR_GET(scene_ctx->cam_pos, Vec3f)->x - gpos.v.x;
            ray.v.y = F5_PTR_GET(scene_ctx->cam_pos, Vec3f)->y - gpos.v.y;
            g_shadow_raycast_frame_cnt++;
            ray.v.z = F5_PTR_GET(scene_ctx->cam_pos, Vec3f)->z - gpos.v.z;
            if (g_is_indoor_sector_level != 0) {
                if (sector_coll_raycast(g_shadow_cur_sector_id, &gpos.v, &ray.v, &hit, 0x20) != 0) {
                    shadow->fade = -iabs32(shadow->fade);
                } else if (shadow->fade <= 0) {
                    shadow->fade = (shadow->fade == 0) ? 1 : -shadow->fade;
                }
            } else {
                if (terrain_raycast(&gpos.v, &ray.v, &hit, 0x20) != 0) {
                    shadow->fade = -iabs32(shadow->fade);
                } else if (shadow->fade <= 0) {
                    shadow->fade = (shadow->fade == 0) ? 1 : -shadow->fade;
                }
            }
            shadow->raycast_timer = (fx_rand_int() & 7) + 4;
        } else {
            shadow->raycast_timer = fx_rand_int() & 7;
        }
    }

    if (shadow->fade != 0) {
        if (shadow->fade < 0) {
            shadow->fade += 0x20;
            if (shadow->fade >= 0) {
                shadow->fade = 0;
            }
        } else {
            shadow->fade += 0x20;
            if (shadow->fade >= 0x100) {
                shadow->fade = 0xFF;
            }
        }

        if (ent_pose == NULL || need_update == 0) {
            shadow->alpha = (u8)(u32)(shadow->opacity * (f32)iabs32(shadow->fade));
        } else {
            dy = 1.0f - ((gpos.v.y - ent_pose->pos.y) / shadow->max_height);
            if (dy < 0.0f) {
                return;
            }
            if (dy > 1.0f) {
                dy = 1.0f;
            }
            shadow->alpha = (u8)(u32)(shadow->opacity * (f32)iabs32(shadow->fade));
            if (built == 0) {
                Vec3Pad right;
                Pose30Pad pose;
                pose.p.up = norm.v;
                pose.p.fwd = ent_pose->fwd;
                pose.p.pos = gpos.v;
                vec3_cross(&right.v, &pose.p.up, &pose.p.fwd);
                vec3_cross(&pose.p.up, &pose.p.fwd, &right.v);
                vec3_normalize(&pose.p.up);
                {
                    Vec3Pad scale;
                    v3_set(&scale.v, shadow->scale_x, 1.0f, shadow->scale_z);
                    pose_to_mtx34_vec_scale(shadow->mtx, &pose.p, &scale.v);
                }
            }
        }

        if (scene_ctx != NULL) {
            void *prev = F5_PTR_GET(scene_ctx->list_head, void);
            F5_PTR_SET(scene_ctx->list_head, void, &shadow->list_next);
            F5_PTR_SET(shadow->list_next, void, prev);
        }
    }
}

void shadow_spawn_static_decal(void *pose, s32 half_w_bits, s32 half_h_bits, s16 tex_slot) {
    StaticDecalSpawnArg init_data;

    F5_PTR_SET(init_data.pose_ptr, void, pose);
    init_data.half_w.bits = half_w_bits;
    init_data.half_h.bits = half_h_bits;
    init_data.tex_id.s = tex_slot;
    actor_create(&actor_static_decal_handler, &init_data, 1, 0xA);
}

s32 shadow_spawn_scorch_decal(f32 pos_x, f32 pos_z, f32 half_w, f32 half_h, u16 tex_slot, f32 fade_rate) {
    ScorchDecalSpawnArg init_data;

    if (g_has_heightmap_terrain == 0) {
        return 0xFFFF;
    }
    init_data.half_w = half_w;
    init_data.x = pos_x;
    init_data.z = pos_z;
    init_data.half_h = half_h;
    init_data.tex_id = tex_slot;
    init_data.fade_rate = fade_rate;
    return actor_create(&actor_scorch_decal_handler, &init_data, 1, 0xA);
}

void shadow_pool_free(void) {

    if (F5_PTR_GET(g_shadow_slot_pool, void) != NULL) {
        heap_free(F5_PTR_GET(g_shadow_slot_pool, void));
        F5_PTR_SET(g_shadow_slot_pool, void, NULL);
    }
    g_shadow_normal_count = 0;
    g_shadow_prio_count = 0;
}

void shadow_slot_release(ShadowPoolSlot *slot) {

    if (((g_has_heightmap_terrain != 0) || (g_is_indoor_sector_level != 0)) && (slot->active != 0)) {
        if (slot->is_prio != 0) {
            g_shadow_prio_count -= 1;
        } else {
            g_shadow_normal_count -= 1;
        }
        slot->active = 0;
    }
}

s32 actor_static_decal_handler(DecalActor *actor_obj, u16 msg_id, StaticDecalSpawnArg *event_data) {

    DecalActorData *decal_data = F5_PTR_GET(actor_obj->data, DecalActorData);
    ShadowMeshObj *decal_mesh;

    switch (msg_id) {
    case ACTOR_MSG_INIT:
        decal_mesh = shadow_mesh_alloc(event_data->half_w.f, event_data->half_h.f, event_data->tex_id.u);
        F5_PTR_SET(decal_data->mesh, ShadowMeshObj, decal_mesh);
        if (decal_mesh == NULL) {
            actor_destroy(actor_obj->id);
            return 1;
        }
        *(s32 *)&decal_mesh->sun_proj_scale = 0;
        decal_mesh->max_height = 100.0f;
        shadow_mesh_submit(NULL, F5_PTR_GET(event_data->pose_ptr, ShadowSubmitBasis), decal_mesh, 0xFFFF, 0);
        decal_mesh->render_flags = (decal_mesh->render_flags & 0xF1FFFFFF) | 0x08000000;
        decal_data->pos.x = decal_mesh->pos.x;
        decal_data->pos.y = decal_mesh->pos.y;
        decal_data->pos.z = decal_mesh->pos.z;
        actor_list_add(g_entity_list_decals[0], actor_obj);
        return 1;
    case ACTOR_MSG_FREE:
        heap_free(F5_PTR_GET(decal_data->mesh, ShadowMeshObj));
        return 1;
    case ACTOR_MSG_DRAW:
        shadow_mesh_submit((ShadowRenderCtx *)event_data, NULL, F5_PTR_GET(decal_data->mesh, ShadowMeshObj), 0xFFFF, 0);
        return 1;
    }
    return 1;
}
