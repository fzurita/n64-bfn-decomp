/* Merged Pure-C TU: overlay/game/space_skybox (4 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "ovl_types.h"
#include "f5_shared_types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

typedef struct {
    s16 x, y, z;
    u8 u, v;
} StarVtx;

typedef struct {
    s16 a, b;
} StarPair;

typedef struct {
    /* 0x0000 */ StarVtx stars[0xC80];
    /* 0x6400 */ ColorRGBA colors[0x20];
    /* 0x6480 */ StarPair pairs[0x20];
    /* 0x6500 */ F5_PTR_CELL(void) next;
    /* 0x6504 */ u8 pad_6504[0x8];
    /* 0x650C */ F5_PTR_CELL(void) xform_ptr;
    /* 0x6510 */ F5_PTR_CELL(void) render_node;
    /* 0x6514 */ u8 mtx[0x30];
    /* 0x6544 */ u8 node_hdr[8];
    /* 0x654C */ s32 render_flags;
    /* 0x6550 */ u8 pad_6550[8];
    /* 0x6558 */ ColorRGBA prim_col;
    /* 0x655C */ u8 pad_655c[8];
    /* 0x6564 */ F5_PTR_CELL(void) star_desc_ptr;
    /* 0x6568 */ F5_PTR_CELL(void) stars_ptr;
    /* 0x656C */ u8 pad_656c[0x1C];
    /* 0x6588 */ s32 star_flags;
    /* 0x658C */ u16 tex_id;
    /* 0x658E */ u16 star_count;
    /* 0x6590 */ f32 size_x;
    /* 0x6594 */ f32 size_y;
    /* 0x6598 */ ColorRGBA env_col;
    /* 0x659C */ F5_PTR_CELL(ColorRGBA) colors_ptr;
    /* 0x65A0 */ F5_PTR_CELL(StarPair) scales_ptr;
    /* 0x65A4 */ s16 color_count;
    /* 0x65A6 */ s16 scale_count;
    /* 0x65A8 */ f32 twinkle_rate;
    /* 0x65AC */ f32 twinkle_amp;
    /* 0x65B0 */ s32 twinkle_phase;
    /* 0x65B4 */ u8 pad_65b4[0x65E8 - 0x65B4];
} StarField;

typedef struct {
    /* 0x00 */ s32 size;
    /* 0x04 */ F5_PTR_CELL(u8) data;
    /* 0x08 */ u8 pad_08[0x20];
    /* 0x28 */ F5_PTR_CELL(char) name;
    /* 0x2C */ u8 pad_2c[8];
    /* 0x34 */ u32 flags;
} TexEntry;

typedef struct {
    s16 x, y, z, pad_06;
} GridVtx;

typedef struct {
    u32 flags;
    u32 poly_mode;
    u32 tex;
    s16 vert0;
    s16 vert1;
    s16 vert2;
    s16 vert3;
    s16 uv[8];
    ColorRGBA col;
} GridQuad;

typedef struct {
    u16 id;
    u16 pad_02;
    char name[0x3C];
} TexDesc;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} CameraData;

typedef struct {
    u8 pad_00[0x6C];
    F5_PTR_CELL(CameraData) cam;
} GlobalCtx;

typedef struct StarParticle {
    /* 0x00 */ f32 scaleX;
    /* 0x04 */ f32 scaleY;
    /* 0x08 */ ColorRGBA col;
    /* 0x0C */ u16 tex_id;
    /* 0x0E */ u16 render_mode;
    /* 0x10 */ s16 x;
    /* 0x12 */ s16 y;
    /* 0x14 */ s16 z;
    /* 0x16 */ u8 pad_16[2];
    /* 0x18 */ s16 life;
    /* 0x1A */ s16 fadeStep;
    /* 0x1C */ s16 fade;
    /* 0x1E */ u8 pad_1e[0xA];
    /* 0x28 */ F5_PTR_CELL(void) next;
} StarParticle;

typedef struct StarCluster {
    /* 0x00 */ F5_PTR_CELL(struct StarCluster) next;
    /* 0x04 */ u8 pad_04[0x8];
    /* 0x0C */ F5_PTR_CELL(void) xform_ptr;
    /* 0x10 */ F5_PTR_CELL(void) render_node;
    /* 0x14 */ u8 mtx[0x30];
    /* 0x44 */ u8 node_hdr[8];
    /* 0x4C */ u32 render_flags;
    /* 0x50 */ u8 pad_50[0x14];
    /* 0x64 */ F5_PTR_CELL(void) head;
    /* 0x68 */ u8 pad_68[0x20];
    /* 0x88 */ Vec3f pos;
    /* 0x94 */ u8 firstIdx;
} StarCluster;

typedef struct {
    /* 0x0000 */ StarParticle particles[50];
    /* 0x0898 */ u8 freeStack[50];
    /* 0x08CA */ u8 nextIdx[50];
    /* 0x08FC */ u8 freeCount;
    /* 0x0900 */ StarCluster clusters[4];
    /* 0x0B60 */ u16 debris_tex_id;
    /* 0x0B62 */ u8 spawnTimer;
    /* 0x0B63 */ u8 curCluster;
    /* 0x0B64 */ F5_PTR_CELL(void) skyNext;
    /* 0x0B68 */ u8 pad_b68[0x8];
    /* 0x0B70 */ F5_PTR_CELL(void) sky_xform_ptr;
    /* 0x0B74 */ F5_PTR_CELL(void) sky_render_node;
    /* 0x0B78 */ u8 skyMtx[0x30];
    /* 0x0BA8 */ F5_PTR_CELL(void) sky_node_hdr;
    /* 0x0BAC */ u8 pad_bac[4];
    /* 0x0BB0 */ u32 sky_render_flags;
    /* 0x0BB4 */ u8 pad_bb4[0x14];
    /* 0x0BC8 */ F5_PTR_CELL(u8) mesh_hdr_ptr;
    /* 0x0BCC */ F5_PTR_CELL(GridVtx) verts_ptr;
    /* 0x0BD0 */ u8 pad_bd0[0x1C];
    /* 0x0BEC */ u8 mesh_hdr[8];
    /* 0x0BF4 */ F5_PTR_CELL(GridQuad) quads_ptr;
    /* 0x0BF8 */ s32 quad_count;
    /* 0x0BFC */ GridQuad quads[64];
    /* 0x15FC */ GridVtx verts[81];
    /* 0x1884 */ f32 skyScale;
    /* 0x1888 */ f32 skyYOff;
} SpaceSkyboxState;

typedef struct {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ F5_PTR_CELL(Vec3f) camPos;
    /* 0x08 */ F5_PTR_CELL(void) list8;
    /* 0x0C */ F5_PTR_CELL(void) listC;
    /* 0x10 */ u8 pad_10[0x250];
    /* 0x260 */ f32 dt;
} FrameCtx;

extern u8 g_current_level_id;
extern const char k_str_debris[];
extern u16 g_space_debris_tex_id;
extern s32 g_data_drive;
extern u8 k_naboo_plane_tile_flags[64];
extern F5_PTR_CELL(GlobalCtx) g_player_ship;
extern s32 g_space_dust_expired_cnt;

extern void *heap_alloc(s32, s32);
extern void mem_zero_dcache(void *, s32);
extern void matrix_identity_init(void *);
extern void sincos_rotate_buffer_apply(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void mtx34_rotate_vec3(void *, f32 *, f32 *);
extern s32 fx_rand_int(void);
extern u16 tex_load_single(char *, s32, s32);
extern void heap_free(void *);
extern s32 drive_ring_post_open(s32, s32, const char *, s32);
extern void drive_ring_post_close(s32);
extern void drive_ring_post_read(s32, s32, s32, s32, void *);
extern s32 drive_entry_stored_size(s32, const char *);
extern u16 tex_desc_relay(u16 *, void *);
extern s32 sprintf(char *, const char *, ...);
extern void tex_hdr_relocate(void *, void *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void matrix_scale_init(void *, f32, f32, f32);
extern f32 vec3_normalize(Vec3f *);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
void space_naboo_plane_init(void);

extern F5_PTR_CELL(void) g_space_skybox_state;
extern F5_PTR_CELL(void) g_space_starfield;

StarField *space_starfield_create(StarField *field, u16 tex_id) {
    f32 base_dir[16];
    f32 rot_dir[16];
    f32 rot_mtx[16];
    StarField *starfield;
    StarVtx *star_vtx;
    f32 pitch_span_deg;
    f32 pitch_min_deg;
    s32 i;
    s32 star_scale;

    if (field == NULL) {
        starfield = (StarField *)heap_alloc(0x65E8, 0);
    } else {
        starfield = field;
    }
    mem_zero_dcache(starfield, 0x65E8);
    F5_PTR_SET(starfield->xform_ptr, void, &starfield->render_node);
    F5_PTR_SET(starfield->render_node, void, starfield->node_hdr);
    matrix_identity_init(starfield->mtx);
    starfield->render_flags = 0x160200;
    starfield->prim_col.a = 0xFF;
    starfield->prim_col.b = 0xFF;
    starfield->prim_col.g = 0xFF;
    starfield->prim_col.r = 0xFF;
    F5_PTR_SET(starfield->star_desc_ptr, void, &starfield->star_flags);
    F5_PTR_SET(starfield->stars_ptr, void, starfield);
    starfield->star_flags = 0;
    starfield->tex_id = tex_id;
    starfield->star_count = 3200;
    starfield->size_y = 0.005f;
    starfield->size_x = 0.005f;
    starfield->env_col.a = 0xFF;
    starfield->env_col.b = 0xFF;
    starfield->env_col.g = 0xFF;
    starfield->env_col.r = 0xFF;
    F5_PTR_SET(starfield->colors_ptr, ColorRGBA, starfield->colors);
    F5_PTR_SET(starfield->scales_ptr, StarPair, starfield->pairs);
    starfield->color_count = 32;
    starfield->scale_count = 32;
    starfield->twinkle_amp = 2.0f;
    starfield->twinkle_rate = 1.7142808f;
    starfield->twinkle_phase = 0;

    if (g_current_level_id == LEVEL_DROID_CONTROL_SHIP) {
        pitch_span_deg = 140.0f;
        pitch_min_deg = 50.0f;
    } else {
        pitch_span_deg = 110.0f;
        pitch_min_deg = 20.0f;
    }

    i = 0;
    star_vtx = starfield->stars;
    base_dir[0] = base_dir[1] = 0.0f;
    base_dir[2] = 1.0f;
    do {
        f32 t = (f32)fx_rand_int() * FX_INV_32768;
        sincos_rotate_buffer_apply(rot_mtx, (t * t * pitch_span_deg) - pitch_min_deg);
        rot_matrix_angle_neg_call(rot_mtx, ((f32)i * 360.0f) / 3200.0f);
        mtx34_rotate_vec3(rot_mtx, base_dir, rot_dir);
        star_vtx->x = (s16)(s32)(rot_dir[0] * 256.0f);
        star_vtx->y = (s16)(s32)(rot_dir[1] * 256.0f);
        star_vtx->z = (s16)(s32)(rot_dir[2] * 256.0f);
        star_vtx->u = (fx_rand_int() & 0x1F) * 4;
        star_vtx->v = (fx_rand_int() & 0x1F) * 4;
        star_vtx++;
        i++;
    } while (i < 3200);

    for (i = 0; i < 32; i++) {
        s32 blue = (fx_rand_int() % 156) + 0x40;
        u8 rg;
        starfield->colors[i].b = blue;
        rg = ((u8)blue >> 1) + ((u8)blue >> 2);
        starfield->colors[i].g = rg;
        starfield->colors[i].r = rg;
        starfield->colors[i].a = 0xFF;
        star_scale = 0x7FFF - (i * 1000);
        starfield->pairs[i].b = star_scale;
        starfield->pairs[i].a = star_scale;
    }

    return starfield;
}

const char k_str_debris[8] = "debris";

void space_skybox_init(void) {

    s32 i;

    g_space_debris_tex_id = tex_load_single(k_str_debris, 0, 0);
    if (g_current_level_id == LEVEL_ANDREVEA_RIVER || g_current_level_id == LEVEL_BONUS_2) {
        F5_PTR_SET(g_space_skybox_state, void, (void *)(NULL));
    } else {
        F5_PTR_SET(g_space_skybox_state, void, (void *)(heap_alloc(sizeof(SpaceSkyboxState), 0)));
        mem_zero_dcache(((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void)), sizeof(SpaceSkyboxState));
        ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->debris_tex_id = tex_load_single(k_str_debris, 0, 0);
        for (i = 0; i < 50; i++) {
            StarParticle *item = &((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->particles[i];
            item->render_mode = 0x300;
            item->tex_id = ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->debris_tex_id;
            item->col.a = 0xFF;
            item->col.b = 0xFF;
            item->col.g = 0xFF;
            item->col.r = 0xFF;
            ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->freeStack[i] = i;
        }
        ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->freeCount = 50;
        for (i = 0; i < 4; i++) {
            F5_PTR_SET(((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->clusters[i].xform_ptr, void, &((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->clusters[i].render_node);
            F5_PTR_SET(((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->clusters[i].render_node, void, &((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->clusters[i].node_hdr);
            ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->clusters[i].render_flags = 0x40160000;
            F5_PTR_SET(((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->clusters[i].head, void, NULL);
            ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->clusters[i].firstIdx = INVALID_IDX_U8;
        }
        ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->spawnTimer = 0;
        ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->curCluster = 0;
        space_naboo_plane_init();
    }
    F5_PTR_SET(g_space_starfield, void, (void *)(space_starfield_create(0, g_space_debris_tex_id)));
}

void space_naboo_plane_init(void) {

    u16 tile_tex_ids[64];
    TexDesc tex_desc;
    s32 file_size;
    u8 *file_buf;
    TexEntry *tex_entry;
    s32 fd;
    s32 byte_off;
    u8 *tile_flags;
    s32 i;
    s32 x, y;
    GridVtx *vtx;
    GridQuad *quad;

    file_size = drive_entry_stored_size(g_data_drive, "theeds/naboo_p");
    file_buf = (u8 *)heap_alloc(file_size, 4);
    if (file_buf == NULL) {
        file_buf = (u8 *)heap_alloc(file_size, 0);
    }
    fd = drive_ring_post_open(0, g_data_drive, "theeds/naboo_p", 0);
    drive_ring_post_read(0, fd, 0, file_size, file_buf);
    drive_ring_post_close(fd);

    tex_entry = (TexEntry *)file_buf;
    byte_off = 0;
    tile_flags = k_naboo_plane_tile_flags;
    tex_desc.id = 1;
    for (i = 0; i < 64; i++, tile_flags++) {
        if (*tile_flags == 0) {
            tile_tex_ids[i] = 0;
        } else {
            tex_hdr_relocate(&tex_entry->data, &tex_entry->data);
            if (*tile_flags == 1) {
                tex_entry->flags |= 0x80000000;
            } else {
                u8 *src = F5_PTR_GET(tex_entry->data, u8);
                u8 *dst = src;
                for (x = 0; x < 0x1000; x++) {
                    if ((x & 3) != 3) {
                        *dst++ = *src;
                    }
                    src++;
                }
                tex_entry->flags &= 0x7FFFFFFF;
            }
            sprintf(tex_desc.name, "npl%d", i);
            F5_PTR_SET(tex_entry->name, char, tex_desc.name);
            tile_tex_ids[i] = tex_desc_relay(&tex_desc.id, &tex_entry->data);
        }
        byte_off += (tex_entry->size + 7) & ~3;
        tex_entry = (TexEntry *)(file_buf + byte_off);
    }

    heap_free(file_buf);

    vtx = ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->verts;
    for (y = 0; y < 9; y++) {
        for (x = 0; x < 9; x++, vtx++) {
            vtx->x = x * 0x100 - 0x400;
            vtx->z = y * 0x100 - 0x400;
            vtx->y = 0;
        }
    }

    tile_flags = k_naboo_plane_tile_flags;
    quad = ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->quads;
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++, tile_flags++, quad++) {
            u16 tex_id;
            s32 idx_tl, idx_bl;
            quad->flags = 0xC;
            quad->poly_mode = 0x0A0C9005;
            quad->tex = 0;
            if (*tile_flags == 0) {
                quad->flags = 0x10C;
            }
            if (*tile_flags == 1) {
                quad->flags |= 2;
            }
            tex_id = tile_tex_ids[y * 8 + x];
            idx_tl = x + y * 9;
            idx_bl = x + (y + 1) * 9;
            quad->vert1 = y * 9 + x + 1;
            quad->vert2 = (y + 1) * 9 + x + 1;
            quad->uv[0] = 0;
            quad->uv[1] = 0;
            quad->uv[2] = 0x1000;
            quad->uv[3] = 0;
            quad->uv[4] = 0x1000;
            quad->uv[5] = 0x1000;
            quad->uv[6] = 0;
            quad->uv[7] = 0x1000;
            quad->col.a = 0xFF;
            quad->col.b = 0xFF;
            quad->col.g = 0xFF;
            quad->col.r = 0xFF;
            quad->vert0 = idx_tl;
            quad->vert3 = idx_bl;
            quad->tex = F5_PACK_MAT_ONLY(tex_id);
        }
    }

    F5_PTR_SET(((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->sky_xform_ptr, void, &((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->sky_render_node);
    F5_PTR_SET(((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->sky_render_node, void, &((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->sky_node_hdr);
    ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->sky_render_flags = 0x1F0008;
    F5_PTR_SET(((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->verts_ptr, GridVtx, ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->verts);
    F5_PTR_SET(((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->mesh_hdr_ptr, u8, ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->mesh_hdr);
    F5_PTR_SET(((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->quads_ptr, GridQuad, ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->quads);
    ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->quad_count = 64;
    ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->skyScale = 50.0f;
    ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->skyYOff = 70.0f;
    if (g_current_level_id == LEVEL_DROID_CONTROL_SHIP) {
        ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->skyYOff = 130.0f;
    }
}

void space_skybox_render(FrameCtx *frame_ctx) {

    F5Vec3fPadded dust_dir;
    F5Vec3fPadded plane_pos;
    f32 scale;
    F5Vec3fPadded cam_right;
    CameraData *cam = F5_PTR_GET(F5_PTR_GET(g_player_ship, GlobalCtx)->cam, CameraData);
    StarCluster *cluster;
    StarParticle *particle;
    s32 i;
    s32 idx;
    f32 rand_off;

    if (((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void)) != NULL) {
        cluster = &((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->clusters[((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->curCluster];
        if (((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->spawnTimer == 0) {
            i = (((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->curCluster + 1) % 4;
            if (((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->clusters[i].firstIdx == INVALID_IDX_U8) {
                ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->curCluster = i;
                cluster = &((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->clusters[i];
                ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->spawnTimer = 10;
                cluster->pos = cam->pos;
                matrix_scale_init(cluster->mtx, 16.0f, 16.0f, 16.0f);
                vec3_add_inplace(cluster->mtx, cluster->pos.x, cluster->pos.y, cluster->pos.z);
            }
        }
        if (((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->freeCount != 0) {
            i = ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->freeStack[--((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->freeCount];
            ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->nextIdx[i] = cluster->firstIdx;
            cluster->firstIdx = i;
            *(Vec3f *)&dust_dir = cam->fwd;
            particle = &((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->particles[i];
            vec3_cross((Vec3f *)&cam_right, &cam->fwd, &cam->up);
            rand_off = ((((f32)fx_rand_int()) * 0.5f) * (1.0f / 32768.0f)) - 0.25f;
            dust_dir.x += cam->up.x * rand_off;
            dust_dir.y += cam->up.y * rand_off;
            dust_dir.z += cam->up.z * rand_off;
            rand_off = ((((f32)fx_rand_int()) * 0.5f) * (1.0f / 32768.0f)) - 0.25f;
            dust_dir.x += cam_right.x * rand_off;
            dust_dir.y += cam_right.y * rand_off;
            dust_dir.z += cam_right.z * rand_off;
            vec3_normalize((Vec3f *)&dust_dir);
            scale = 175.0f;
            particle->life = 1000;
            particle->fadeStep = 16;
            particle->fade = 0;
            particle->x = (s16)((((cam->pos.x + (dust_dir.x * scale)) - cluster->pos.x) * 256.0f) * (1.0f / 16.0f));
            particle->y = (s16)((((cam->pos.y + (dust_dir.y * scale)) - cluster->pos.y) * 256.0f) * (1.0f / 16.0f));
            particle->z = (s16)((((cam->pos.z + (dust_dir.z * scale)) - cluster->pos.z) * 256.0f) * (1.0f / 16.0f));
            scale = ((((f32)fx_rand_int()) * 0.002f) * (1.0f / 32768.0f)) + 0.003f;
            particle->scaleY = scale;
            particle->scaleX = scale;
            idx = (fx_rand_int() & 0x7F) + 0x80;
            particle->col.b = idx;
            particle->col.g = idx;
            particle->col.r = idx;
            particle->col.a = 0;
            if (((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->spawnTimer != 0) {
                ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->spawnTimer--;
            }
        }
        {
            s32 dt_ms = (s32)(frame_ctx->dt * 1000.0f);
            cluster = ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->clusters;
            for (i = 4; i > 0; i--, cluster++) {
                s32 prev = INVALID_IDX_U8;
                F5_PTR_SET(cluster->head, void, NULL);
                for (idx = cluster->firstIdx; idx != INVALID_IDX_U8; idx = ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->nextIdx[idx]) {
                    particle = &((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->particles[idx];
                    particle->life -= dt_ms;
                    if (particle->life <= 0) {
                        particle->fade -= particle->fadeStep;
                        if (particle->fade <= 0) {
                            if (prev == INVALID_IDX_U8) {
                                cluster->firstIdx = ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->nextIdx[idx];
                            } else {
                                ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->nextIdx[prev] = ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->nextIdx[idx];
                            }
                            ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->freeStack[((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->freeCount++] = idx;
                            g_space_dust_expired_cnt++;
                            continue;
                        }
                    } else if (particle->col.a < 0xFF) {
                        particle->fade += particle->fadeStep;
                        if (particle->fade >= 0x100) {
                            particle->fade = 0xFF;
                        }
                    }
                    particle->col.a = particle->fade;
                    F5_PTR_SET(particle->next, void, F5_PTR_GET(cluster->head, void));
                    F5_PTR_SET(cluster->head, void, particle);
                    prev = idx;
                }

                if (F5_PTR_GET(cluster->head, void) != NULL) {
                    F5_PTR_SET(cluster->next, struct StarCluster, F5_PTR_GET(frame_ctx->listC, void));
                    F5_PTR_SET(frame_ctx->listC, void, cluster);
                }
            }
        }
        plane_pos.x = F5_PTR_GET(frame_ctx->camPos, Vec3f)->x;
        plane_pos.y = (F5_PTR_GET(frame_ctx->camPos, Vec3f)->y / 1.01f) + ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->skyYOff;
        plane_pos.z = F5_PTR_GET(frame_ctx->camPos, Vec3f)->z;
        matrix_scale_init(((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->skyMtx, ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->skyScale, ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->skyScale, ((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->skyScale);
        vec3_add_inplace(((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->skyMtx, plane_pos.x, plane_pos.y, plane_pos.z);
        F5_PTR_SET(((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->skyNext, void, F5_PTR_GET(frame_ctx->listC, void));
        F5_PTR_SET(frame_ctx->listC, void, &((SpaceSkyboxState *)F5_PTR_GET(g_space_skybox_state, void))->skyNext);
    }
    matrix_scale_init(((StarField *)F5_PTR_GET(g_space_starfield, void))->mtx, 1500.0f, 1500.0f, 1500.0f);
    vec3_add_inplace(((StarField *)F5_PTR_GET(g_space_starfield, void))->mtx, F5_PTR_GET(frame_ctx->camPos, Vec3f)->x, F5_PTR_GET(frame_ctx->camPos, Vec3f)->y, F5_PTR_GET(frame_ctx->camPos, Vec3f)->z);
    F5_PTR_SET(((StarField *)F5_PTR_GET(g_space_starfield, void))->next, void, F5_PTR_GET(frame_ctx->list8, void));
    F5_PTR_SET(frame_ctx->list8, void, &((StarField *)F5_PTR_GET(g_space_starfield, void))->next);
}
