/* Merged Pure-C TU: overlay/terrain/sky_weather (6 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "actor_messages.h"
#include "level_ids.h"
#include "bfn_vec3f.h"

typedef enum AmbientSfxVariant {
    AMBIENT_SFX_VAR_0 = 0,
    AMBIENT_SFX_VAR_1 = 1,
    AMBIENT_SFX_VAR_2 = 2
} AmbientSfxVariant;

enum {
    WEATHER_PARTICLE_TOTAL    = 0xC00,
    WEATHER_VEL_XZ_MASK       = 0x3F,
    WEATHER_VEL_XZ_BIAS       = 0x20,
    WEATHER_BUCKET_PART_MASK  = 0x1F,
    WEATHER_BOX_Y_MASK        = 0x1FFF,
    WEATHER_TABLE_OFF_MASK    = 0x0C,
    WEATHER_NODE_FLAG_RAIN    = 0x300200,
    WEATHER_NODE_FLAG_SNOW    = 0x320200,
    WEATHER_NODE_FLAG_CONFETTI = 0x360200,
    WEATHER_RENDER_FLAGS_BASE = 0x220F,
    WEATHER_RAND_U8_MASK      = 0xFF,
    WEATHER_SFX_PAN_MASK      = 0x7F,
    WEATHER_SFX_PAN_CENTER    = 0x40,
    WEATHER_SFX_VOL_MAX       = 0x7F,
    WEATHER_REVERB_ATTEN_BASE = 0xBF,
    WEATHER_BONUS2_REVERB     = 0x50,
    SKY_DOME_MESH_FLAGS       = 0x3D0088,
    SKY_POLY_FLAG_QUAD        = 0x08,
    SKY_SKIRT_POLY_HDR        = 0x090C5000,
    SKY_SKIRT_POLY_FLAGS      = 0x98,
    SKY_OCTANT_MASK           = 7,
    SKY_REVERB_ATTEN_MIN      = 0x41,
    AMBIENT_SURROUND_THRESH   = 0x20
};

#define SKY_POLY_IDX_OFF_MASK 0x00FC0000U
#define SKY_POLY_SIZE_MASK    0x3F000000U

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 size_off;
    u8 color_off;
} WeatherParticle;
typedef struct WeatherBucket {
    s32 state_id;
    s32 flags;
    F5_PTR_CELL(struct WeatherBucket) next;
    F5_PTR_CELL(void) wind_lut;
    F5_PTR_CELL(void) vel_table;
    s32 count;
    WeatherParticle particles[32];
} WeatherBucket;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
} WeatherVel;
typedef struct {
    WeatherBucket buckets[96];
    u8 wind_lut[0x100];
    WeatherVel vel[32];
    s32 render_flags;
    s16 tex_handle;
    s16 pad6B06;
    f32 size_x;
    f32 size_y;
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 color_a;
    F5_PTR_CELL(void) color_table;
    F5_PTR_CELL(void) size_table;
    s16 color_count;
    s16 size_count;
    f32 fall_speed;
    f32 fall_scale;
    F5_PTR_CELL(void) bucket_head;
    u8 pad6B2C[0xC];
    s16 box_min_x;
    s16 box_min_y;
    s16 box_min_z;
    s16 pad6B3E;
    s16 box_size_x;
    s16 box_size_y;
    s16 box_size_z;
    u8 pad6B46[0x26];
    F5_PTR_CELL(void) node_next_ptr;
    F5_PTR_CELL(void) node_hdr_ptr;
    u8 pad6B74[0x30];
    u8 node_hdr_data[8];
    s32 node_flags;
    u8 pad6BB0[0x14];
    F5_PTR_CELL(void) params_ptr;
    u8 pad6BC8[0x2C];
} WeatherSys;
typedef struct {
    u8 r, g, b, a;
} SkyColor4;
typedef struct {
    s16 x, y, z;
} Vec3s;
typedef struct {
    u32 flags;
    u32 hdr;
} SkyPolyHdr;
typedef struct {
    u32 flags;      /* 0x00 */
    u32 hdr;        /* 0x04 */
    u32 tex_off;       /* 0x08 */
    s16 idx[4];     /* 0x0C */
    SkyColor4 col[4]; /* 0x14 */
} SkySkirtPoly;
typedef struct {
    u32 next_ptr;
    u32 prev_ptr;
    F5_PTR_CELL(void) polys;    /* 0x08 */
    u32 poly_count; /* 0x0C */
} SkySubMesh;
typedef struct {
    u32 next_ptr;       /* 0x00 */
    u32 prev_ptr;       /* 0x04 */
    u32 flags;      /* 0x08 */
    u32 mat_flags;       /* 0x0C */
    u8 pad10[0x10];
    F5_PTR_CELL(SkySubMesh) sub; /* 0x20 */
    u32 verts;          /* 0x24 */
    u8 pad28[0x1C];
} SkyMesh;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(SkyMesh *) meshes;
} SkyModelInner;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(SkyModelInner) inner;
} SkyModel;
typedef struct {
    u8 pad0[0x10];
    f32 max_y;              /* 0x10 */
    f32 max_x;              /* 0x14 */
    u8 pad18[8];
    SkyMesh meshes[16];  /* 0x20..0x460 */
    SkySubMesh subs[16]; /* 0x460..0x560 */
    SkySkirtPoly skirt_polys[30]; /* 0x560..0x998 */
    Vec3s skirt_verts[30][4]; /* 0x998.. */
} SkyDome;
typedef struct {
    f32 m[4][4];
} Mtx4x4;
typedef struct {
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
} SkyBasis;
typedef struct SkyOctant {
    F5_PTR_CELL(struct SkyOctant) next;
    u8 pad04[0x40];
} SkyOctant;
typedef struct {
    F5_PTR_CELL(SkyOctant) octant_head;     /* 0x00 */
    Mtx4x4 mtx;                      /* 0x04 */
} SkyXform;
typedef struct SkyRenderNode {
    F5_PTR_CELL(struct SkyRenderNode) next; /* 0x00 */
    u8 pad04[8];
    F5_PTR_CELL(SkyXform) xform;            /* 0x0C */
} SkyRenderNode;
typedef struct {
    u8 pad00[0x3C];
    f32 radius;
} SkyMeshModel;
typedef struct {
    F5_PTR_CELL(SkyMeshModel) model; /* 0x00 */
    u8 pad04[0xC];
    SkyRenderNode render;       /* 0x10 */
} SkyMeshObj;
typedef struct {
    u8 pad00[0x23B4];
    F5_PTR_CELL(void) buf;                       /* 0x23B4 */
} SkyExtraBuf;
typedef struct SkyListNode {
    F5_PTR_CELL(struct SkyListNode) next;
} SkyListNode;
typedef struct {
    u8 pad00[0x6B2C];
    f32 dt;                          /* 0x6B2C */
    s16 vx;                          /* 0x6B30 */
    s16 vy;                          /* 0x6B32 */
    s16 vz;                          /* 0x6B34 */
    u8 pad6B36[0x2A];
    SkyListNode node;           /* 0x6B60 */
    u8 pad6B64[0x10];
    Mtx4x4 mtx;                      /* 0x6B74 */
    u8 pad6BB4[0x34];
    Vec3f prev_pos;                  /* 0x6BE8 */
} SkyWeatherInst;
typedef struct {
    s32 frame;                       /* 0x000 */
    f32 scale;                       /* 0x004 */
    f32 y_off;                       /* 0x008 */
    f32 y_div;                       /* 0x00C */
    u8 pad010[8];
    s32 is_space;                    /* 0x018 */
    F5_PTR_CELL(SkyMeshObj) sky;            /* 0x01C */
    SkyOctant octants[16];      /* 0x020..0x45F */
    u8 pad460[0x808];
    F5_PTR_CELL(SkyMeshObj) planets[2];     /* 0xC68..0xC6F */
    u8 padC70[4];
    s32 num_planets;                 /* 0xC74 */
    Vec3f planet_pos[3];             /* 0xC78..0xC9B */
    f32 planet_scale[2];             /* 0xC9C..0xCA3 */
    u8 padCA4[4];
    F5_PTR_CELL(SkyExtraBuf) extra;            /* 0xCA8 */
    u8 padCAC[0xC];
    F5_PTR_CELL(SkyWeatherInst) weather;        /* 0xCB8 */
    u8 padCBC[8];
} SkyState;
typedef struct {
    u8 pad00[4];
    F5_PTR_CELL(SkyState) state;
} SkyActorHandle;
typedef struct {
    Vec3f pos;                       /* 0x00 */
    Vec3f dir;                       /* 0x0C */
} SkyCam;
typedef struct {
    u8 pad00[4];
    F5_PTR_CELL(SkyCam) cam;                /* 0x04 */
    F5_PTR_CELL(SkyRenderNode) sky_list;    /* 0x08 */
    F5_PTR_CELL(SkyRenderNode) space_list;  /* 0x0C */
    u8 pad10[4];
    F5_PTR_CELL(SkyListNode) weather_list;  /* 0x14 */
    u8 pad18[0x248];
    f32 dt;                          /* 0x260 */
} SkyRenderCtx;
typedef struct {
    u8 pad0[0x95C];
    u16 theed_attract_sfx;
    u8 theed_attract_vol;
    u8 pad95F[9];
    u16 bayou_sfx;
    u8 bayou_vol;
    u8 pad96B[9];
    u16 theed_sfx;
    u8 theed_vol;
    u8 pad977[0x39];
    u16 hutt_sfx;
    u8 hutt_vol;
    u8 pad9B3[0x519];
    u16 andrevea_sfx;
    u8 andrevea_vol;
} WeatherSfxInitTable;
typedef struct {
    u8 pad0[0xCB8];
    F5_PTR_CELL(WeatherSys) weather_sys;
    s32 ambient_voice;
    f32 sfx_timer;
} WeatherEnvInitState;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} WeatherConfettiSize;
typedef struct {
    u16 id;
    u8 vol;
    u8 pad[9];
} WeatherSfxEntry;
typedef struct {
    u8 pad0[0x980];
    WeatherSfxEntry bayou_ambient;
    WeatherSfxEntry theed_ambient[3];
    u8 pad9B0[0x168];
    WeatherSfxEntry plunder_ambient[3];
    u8 padB3C[0x39C];
    WeatherSfxEntry andrevea_ambient[3];
} WeatherSfxUpdateTable;
typedef struct {
    u8 pad0[0xCBC];
    s32 ambient_voice;
    f32 sfx_timer;
} WeatherEnvState;

extern u8 g_current_level_id;
extern u8 k_weather_color_table[];
extern u8 k_confetti_color_table[];
extern u8 k_snow_size_table[];
extern u8 k_rain_size_table[];
extern SkyColor4 g_sky_horizon_color;
extern char k_str_sky[];
extern u32 g_mission_flags;
extern u8 g_dcs_sky_obj_visible;
extern u8 g_is_cutscene_active;

extern void mem_zero_dcache(void *, s32);
extern s32 fx_rand_int(void);
extern s16 tex_load_single(const char *, s32, s32);
extern void fireworks_init(void);
extern void level_config_get_sky_zenith_rgba(SkyColor4 *);
extern void level_config_get_sky_horizon_rgb(SkyColor4 *);
extern SkyModel *hob_model_find_simple(const char *);
extern void *heap_alloc(u32, s32);
extern void heap_free(void *);
extern f32 math_scalar_util_1(f32, f32);
extern void c_memcpy(void *, void *, u32);
extern F5_RET_ABI(s16, s32) level_config_get_sky_skirt_height(void);
extern void node_pending_pair_clear(SkyMesh *);
extern void sprintf(char *, const char *, ...);
extern void hob_model_load(const char *, s32, s32, s32, s32, s32, s32);
extern SkyMeshObj *hob_inst_create(const char *, s32);
extern f32 level_config_get_sky_y_off(void);
extern f32 level_config_get_sky_y_div(void);
extern void space_skybox_init(void);
extern void matrix_scale_init(Mtx4x4 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mtx4x4 *, f32);
extern void rot_matrix_angle_scaled_call(Mtx4x4 *, f32);
extern void rot_matrix_angle_neg_call(Mtx4x4 *, f32);
extern void math_scalar_util_5(Mtx4x4 *, Vec3f *, Vec3f *);
extern void hob_inst_destroy(SkyMeshObj *);
extern void fireworks_shutdown(void);
extern void space_skybox_render(SkyRenderCtx *);
extern void basis_orthonormalize(SkyBasis *);
extern void pose_to_mtx34_scaled(Mtx4x4 *, SkyBasis *, f32);
extern void vec3_add_inplace(Mtx4x4 *, f32, f32, f32);
extern s32 sndFXStartEx(u16, u8, s32, s32);
extern F5_RET_ABI(u8, u32) sound_reverb_get(void);
#ifdef PC_PORT
/* PC_PORT: Explicit float prototype required on x86-64 ABI so callers read
 * %xmm0 instead of defaulting to implicit int (%eax). Not compiled on N64. */
extern float pc_widescreen_aspect_scale(void);
#endif
extern void sndFXVolume(s32, u8);
extern void sndFXSurroundPanning(s32, s32);
extern void sndFXKeyOff(s32, void *);
void weather_env_init(WeatherEnvInitState *state);
void weather_env_update(WeatherEnvState *state, f32 dt);
void weather_env_shutdown(WeatherEnvState *state);

typedef union WeatherConfettiSizeTable {
    u8 raw_bytes[1];
    WeatherConfettiSize entries[4];
} WeatherConfettiSizeTable;

extern WeatherConfettiSizeTable g_confetti_size_table;

extern u8 g_env_lighting_state[];
extern void sound_reverb_set();

WeatherSys *weather_particles_create(s32 is_rain) {

    WeatherSys *sys;
    s32 i;

    sys = heap_alloc(sizeof(WeatherSys), 0);
    mem_zero_dcache(sys, sizeof(WeatherSys));

    for (i = 0; i < 96; i++) {
        F5_PTR_SET(sys->buckets[i].wind_lut, void, sys->wind_lut);
        F5_PTR_SET(sys->buckets[i].vel_table, void, sys->vel);
        F5_PTR_SET(sys->buckets[i].next, struct WeatherBucket, &sys->buckets[i + 1]);
        sys->buckets[i].state_id = -1;
    }
    F5_PTR_SET(sys->buckets[i - 1].next, struct WeatherBucket, NULL);

    if (is_rain != 0) {
        for (i = 0; i < 32; i++) {
            sys->vel[i].x = (fx_rand_int() & WEATHER_VEL_XZ_MASK) - WEATHER_VEL_XZ_BIAS;
            sys->vel[i].y = i * 50 + 1000;
            sys->vel[i].z = (fx_rand_int() & WEATHER_VEL_XZ_MASK) - WEATHER_VEL_XZ_BIAS;
        }
    } else {
        for (i = 0; i < 32; i++) {
            sys->vel[i].x = (fx_rand_int() & WEATHER_VEL_XZ_MASK) - WEATHER_VEL_XZ_BIAS;
            sys->vel[i].y = i * 10 + 100;
            sys->vel[i].z = (fx_rand_int() & WEATHER_VEL_XZ_MASK) - WEATHER_VEL_XZ_BIAS;
        }
    }

    sys->node_flags = WEATHER_NODE_FLAG_RAIN;
    F5_PTR_SET(sys->node_next_ptr, void, &sys->node_hdr_ptr);
    F5_PTR_SET(sys->node_hdr_ptr, void, sys->node_hdr_data);
    F5_PTR_SET(sys->params_ptr, void, &sys->render_flags);
    sys->render_flags = WEATHER_RENDER_FLAGS_BASE;

    if (is_rain != 0) {
        sys->tex_handle = tex_load_single("rain", 0, 0);
        F5_PTR_SET(sys->size_table, void, k_rain_size_table);
        sys->size_y = 2.5f;
        sys->size_x = 2.5f;
        sys->fall_speed = 6.0f;
    } else if (g_current_level_id == LEVEL_ATTRACT_THEED) {
        sys->node_flags = WEATHER_NODE_FLAG_CONFETTI;
        sys->tex_handle = tex_load_single("conf", 0, 0);
        F5_PTR_SET(sys->size_table, void, g_confetti_size_table.raw_bytes);
        sys->size_y = 0.1f;
        sys->size_x = 0.1f;
        sys->fall_speed = 6.0f;
        fireworks_init();
    } else {
        sys->node_flags = WEATHER_NODE_FLAG_SNOW;
        sys->tex_handle = tex_load_single("flake", 0, 0);
        F5_PTR_SET(sys->size_table, void, k_snow_size_table);
        sys->size_y = 0.01f;
        sys->size_x = 0.01f;
        sys->fall_speed = 4.0f;
    }

    sys->color_count = 4;
    sys->size_count = 4;
    F5_PTR_SET(sys->color_table, void, (g_current_level_id == LEVEL_ATTRACT_THEED) ? k_confetti_color_table : k_weather_color_table);
    sys->color_a = 0xFF;
    sys->color_b = 0xFF;
    sys->color_g = 0xFF;
    sys->color_r = 0xFF;
    sys->box_min_z = -0x2000;
    sys->box_min_x = -0x2000;
    sys->box_min_y = -0x800;
    F5_PTR_SET(sys->bucket_head, void, sys);
    sys->box_size_z = 0x4000;
    sys->box_size_x = 0x4000;
    sys->box_size_y = 0x2000;
    sys->fall_scale = sys->fall_speed * (4.0f / 3.0f);

    for (i = 0; i < WEATHER_PARTICLE_TOTAL; i++) {
        WeatherParticle *part = &sys->buckets[i >> 5].particles[i & WEATHER_BUCKET_PART_MASK];
        part->x = (fx_rand_int() & MASK_14BIT) - 0x2000;
        part->y = ((fx_rand_int() >> 1) & WEATHER_BOX_Y_MASK) - 0x800;
        part->z = (fx_rand_int() & MASK_14BIT) - 0x2000;
        part->color_off = fx_rand_int() & WEATHER_TABLE_OFF_MASK;
        part->size_off = fx_rand_int() & WEATHER_TABLE_OFF_MASK;
    }

    return sys;
}

#define POLY_IDX_OFF(h) (((h) & SKY_POLY_IDX_OFF_MASK) >> 16)
#define POLY_SIZE(h)    (((h) & SKY_POLY_SIZE_MASK) >> 22)
#define DIFF_LT_10(a, b) (((a) - (b) >= 0) ? ((a) - (b) < 10) : ((b) - (a) < 10))
void sky_dome_build_octants(SkyDome *dome) {
    u16 *buckets[16];
    u16 counts[16];
    Vec3s mid;
    SkyColor4 top_col;
    SkyModel *model;
    SkySubMesh *src_sub;
    Vec3s *src_verts;
    u8 *poly_ptr;
    u8 *poly_copy;
    u16 *vidx;
    u32 flags0;
    u32 flags1;
    s32 max_y;
    s32 max_x;
    u32 i;
    s32 j;
    s32 k;
    u16 total_bytes;
    s32 skirt_count;

    max_y = -20000;
    max_x = -20000;
    flags0 = SKY_DOME_MESH_FLAGS;
    flags1 = SKY_DOME_MESH_FLAGS;

    level_config_get_sky_zenith_rgba(&top_col);
    level_config_get_sky_horizon_rgb(&g_sky_horizon_color);
    model = hob_model_find_simple("sky");
    src_sub = F5_PTR_GET(F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(model->inner, SkyModelInner)->meshes, SkyMesh *), 0, SkyMesh)->sub, SkySubMesh);
    src_verts = (Vec3s *)F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(model->inner, SkyModelInner)->meshes, SkyMesh *), 0, SkyMesh)->verts;

    for (i = 0; i < 16; i++) {
        buckets[i] = heap_alloc(src_sub->poly_count * 2, 0);
        counts[i] = 0;
    }

    poly_ptr = F5_PTR_GET(src_sub->polys, void);
    for (i = 0; i < src_sub->poly_count; i++) {
        vidx = (u16 *)(poly_ptr + POLY_IDX_OFF(((SkyPolyHdr *)poly_ptr)->hdr));
        if (((SkyPolyHdr *)poly_ptr)->flags & SKY_POLY_FLAG_QUAD) {
            for (j = 0; j < 4; j++) {
                if (src_verts[vidx[j]].y > max_y) {
                    max_y = src_verts[vidx[j]].y;
                }
                if (src_verts[vidx[j]].x > max_x) {
                    max_x = src_verts[vidx[j]].x;
                }
            }
        }
        poly_ptr += POLY_SIZE(((SkyPolyHdr *)poly_ptr)->hdr);
    }

    dome->max_y = (f32)max_y * FX_INV_256;
    dome->max_x = (f32)max_x * FX_INV_256;

    skirt_count = 0;
    total_bytes = 0;
    poly_ptr = F5_PTR_GET(src_sub->polys, void);
    for (i = 0; i < src_sub->poly_count; i++) {
        vidx = (u16 *)(poly_ptr + POLY_IDX_OFF(((SkyPolyHdr *)poly_ptr)->hdr));

        mid.x = src_verts[vidx[0]].x + ((src_verts[vidx[1]].x + src_verts[vidx[2]].x) - src_verts[vidx[0]].x * 2) / 2;
        mid.z = src_verts[vidx[0]].z + ((src_verts[vidx[1]].z + src_verts[vidx[2]].z) - src_verts[vidx[0]].z * 2) / 2;
        j = (s32)(math_scalar_util_1((f32)mid.x, (f32)mid.z) / 0.7853982f) & SKY_OCTANT_MASK;
        buckets[j][counts[j]] = total_bytes;
        counts[j]++;

        if ((((SkyPolyHdr *)poly_ptr)->flags & SKY_POLY_FLAG_QUAD) && skirt_count < 30) {
            for (k = 0; k < 4; k++) {
                if (DIFF_LT_10(max_y, src_verts[vidx[k]].y)) {
                    buckets[j + 8][counts[j + 8]] = total_bytes;
                    counts[j + 8]++;
                    skirt_count++;
                    break;
                }
            }
        }

        total_bytes += POLY_SIZE(((SkyPolyHdr *)poly_ptr)->hdr);
        poly_ptr += POLY_SIZE(((SkyPolyHdr *)poly_ptr)->hdr);
    }

    poly_copy = heap_alloc(total_bytes, 0);
    c_memcpy(poly_copy, F5_PTR_GET(src_sub->polys, void), total_bytes);
    max_x = level_config_get_sky_skirt_height();
    poly_ptr = F5_PTR_GET(src_sub->polys, void);

    for (i = 0, skirt_count = 0; i < 16; i++) {
        c_memcpy(&dome->meshes[i], F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(model->inner, SkyModelInner)->meshes, SkyMesh *), 0, SkyMesh), sizeof(SkyMesh));
        dome->meshes[i].next_ptr = 0;
        if (i < 8) {
            dome->meshes[i].flags = flags0;
        } else {
            dome->meshes[i].flags = flags1;
        }
        dome->meshes[i].mat_flags = 0;
        F5_PTR_SET(dome->meshes[i].sub, SkySubMesh, &dome->subs[i]);
        node_pending_pair_clear(&dome->meshes[i]);

        dome->subs[i].prev_ptr = dome->subs[i].next_ptr = 0;
        F5_PTR_SET(dome->subs[i].polys, void, poly_ptr);
        dome->subs[i].poly_count = counts[i];

        if (i < 8) {
            for (j = 0; j < counts[i]; j++) {
                u8 *src_p = poly_copy + buckets[i][j];
                c_memcpy(poly_ptr, src_p, POLY_SIZE(((SkyPolyHdr *)src_p)->hdr));
                poly_ptr += POLY_SIZE(((SkyPolyHdr *)poly_ptr)->hdr);
            }
        } else {
            Vec3s *dst_v;
            F5_PTR_SET(dome->subs[i].polys, void, &dome->skirt_polys[skirt_count]);
            dome->subs[i].poly_count = counts[i];
            dst_v = dome->skirt_verts[skirt_count];
            dome->meshes[i].verts = (u32)dst_v;
            for (j = 0; j < counts[i]; ) {
                poly_ptr = poly_copy + buckets[i][j];
                vidx = (u16 *)(poly_ptr + POLY_IDX_OFF(((SkyPolyHdr *)poly_ptr)->hdr));
                poly_ptr = (u8 *)&dome->skirt_polys[skirt_count];

                ((SkySkirtPoly *)poly_ptr)->hdr = SKY_SKIRT_POLY_HDR;
                ((SkySkirtPoly *)poly_ptr)->tex_off = 0;
                ((SkySkirtPoly *)poly_ptr)->flags = SKY_SKIRT_POLY_FLAGS;
                ((SkySkirtPoly *)poly_ptr)->col[0] = g_sky_horizon_color;
                ((SkySkirtPoly *)poly_ptr)->col[1] = g_sky_horizon_color;
                ((SkySkirtPoly *)poly_ptr)->col[2] = top_col;
                ((SkySkirtPoly *)poly_ptr)->col[3] = top_col;
                ((SkySkirtPoly *)poly_ptr)->idx[0] = j * 4 + 3;
                ((SkySkirtPoly *)poly_ptr)->idx[1] = j * 4 + 2;
                ((SkySkirtPoly *)poly_ptr)->idx[2] = j * 4 + 1;
                ((SkySkirtPoly *)poly_ptr)->idx[3] = j * 4;

                for (k = 0; k < 4; k++) {
                    if (DIFF_LT_10(max_y, src_verts[vidx[k]].y)) {
                        dst_v[3] = src_verts[vidx[k]];
                        dst_v[0] = dst_v[3];
                        dst_v[2] = src_verts[vidx[k + 1]];
                        dst_v[1] = dst_v[2];
                        dst_v[2].y += max_x;
                        dst_v[3].y += max_x;
                        break;
                    }
                }
                dst_v += 4;
                j++;
                skirt_count++;
            }
        }
    }

    heap_free(poly_copy);
    for (i = 0; i < 16; i++) {
        heap_free(buckets[i]);
    }
}

static inline void place_planet(Vec3f *out, f32 rx, f32 ry, f32 rz) {
    Vec3f v;
    Mtx4x4 m;

    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
    matrix_scale_init(&m, 1000.0f, 1000.0f, 1000.0f);
    sincos_rotate_buffer_scaled(&m, rx);
    rot_matrix_angle_scaled_call(&m, ry);
    rot_matrix_angle_neg_call(&m, rz);
    math_scalar_util_5(&m, &v, out);
}

static inline void vec3_sub(Vec3f *out, Vec3f *a, Vec3f *b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

s32 sky_weather_actor_handler(SkyActorHandle *actor_obj, u16 msg_id, SkyRenderCtx *event_data) {

    SkyState *state = F5_PTR_GET(actor_obj->state, SkyState);
    s32 i;
    SkyRenderNode *rn;
    SkyXform *xf;

    switch (msg_id) {
    case ACTOR_MSG_INIT: {
        char path[0x40];
        s32 sky_idx;

        state = heap_alloc(0xCC4, 0);
        F5_PTR_SET(actor_obj->state, SkyState, state);
        mem_zero_dcache(state, 0xCC4);

        switch (g_current_level_id) {
        case LEVEL_DISRUPTION_OF_COMM_4:
        case LEVEL_ANDREVEA_RIVER:
        case LEVEL_DROID_CONTROL_SHIP:
        case LEVEL_BONUS_2:
            sky_idx = -1;
            state->is_space = 1;
            break;
        case LEVEL_PANAKAS_DIVERSION:
            sky_idx = 4;
            break;
        case LEVEL_BATTLE_FOR_NABOO_THEED:
            sky_idx = 1;
            break;
        case LEVEL_BONUS_3_SITH:
            sky_idx = 5;
            break;
        case LEVEL_SPECIAL_DARK:
            sky_idx = -1;
            break;
        case LEVEL_QUEENS_GAMBIT:
        case LEVEL_ATTRACT_THEED:
            sky_idx = 12;
            break;
        default:
            sky_idx = g_current_level_id;
            break;
        }

        if (sky_idx >= 0) {
            sprintf(path, "level/sky_l%02d", sky_idx);
            hob_model_load(path, 0, 2, 0, 0, 0, 0);
            F5_PTR_SET(state->sky, SkyMeshObj, hob_inst_create(k_str_sky, 0));
            state->y_off = level_config_get_sky_y_off();
            state->y_div = level_config_get_sky_y_div();
            state->scale = (f32)(F5_PTR_GET(F5_PTR_GET(state->sky, SkyMeshObj)->model, SkyMeshModel)->radius * 10.0);
            sky_dome_build_octants(state);
        }

        if (state->is_space != 0) {
            F5_PTR_SET(state->sky, SkyMeshObj, NULL);
            state->scale = 1.0f;
            state->y_off = 100.0f;
            state->y_div = 1.1f;
            space_skybox_init();
        }

        state->frame = 0;
        state->num_planets = 0;
        F5_PTR_SET(state->extra, SkyExtraBuf, NULL);

        if (g_current_level_id == LEVEL_DISRUPTION_OF_COMM_4 || g_current_level_id == LEVEL_DROID_CONTROL_SHIP) {
            hob_model_load("theeds/SpaceBG", 0, 0, 0x70000, 0, 0, 0);
            F5_PTR_SET(state->planets[0], SkyMeshObj, hob_inst_create("donutship", 0));
            F5_PTR_SET(state->planets[1], SkyMeshObj, hob_inst_create("moonspr", 0));

            if (g_current_level_id == LEVEL_DISRUPTION_OF_COMM_4) {
                place_planet(&state->planet_pos[0], 10.0f, 0.0f, 0.0f);
                place_planet(&state->planet_pos[1], 20.0f, 0.0f, 120.0f);
            } else {
                place_planet(&state->planet_pos[0], 10.0f, 0.0f, 140.0f);
                place_planet(&state->planet_pos[1], 20.0f, 0.0f, 260.0f);
            }

            state->planet_scale[0] = F5_PTR_GET(F5_PTR_GET(state->planets[0], SkyMeshObj)->model, SkyMeshModel)->radius * 12.0f;
            state->planet_scale[1] = F5_PTR_GET(F5_PTR_GET(state->planets[1], SkyMeshObj)->model, SkyMeshModel)->radius * 30.0f;
            state->num_planets = 2;
            g_dcs_sky_obj_visible = 1;
        }

        weather_env_init(state);
        break;
    }

    case ACTOR_MSG_FREE: {
        weather_env_shutdown(state);
        for (i = 0; i < state->num_planets; i++) {
            hob_inst_destroy(F5_PTR_GET(state->planets[i], SkyMeshObj));
        }
        if (F5_PTR_GET(state->sky, SkyMeshObj) != NULL) {
            hob_inst_destroy(F5_PTR_GET(state->sky, SkyMeshObj));
        }
        if (F5_PTR_GET(state->extra, SkyExtraBuf) != NULL) {
            heap_free(F5_PTR_GET(F5_PTR_GET(state->extra, SkyExtraBuf)->buf, void));
            heap_free(F5_PTR_GET(state->extra, SkyExtraBuf));
        }
        if (g_current_level_id == LEVEL_ATTRACT_THEED) {
            fireworks_shutdown();
        }
        break;
    }

    case ACTOR_MSG_DRAW: {
        Vec3f sky_pos;
        SkyWeatherInst *w;

        state->frame++;
        if (state->frame == 1) {
            if (F5_PTR_GET(state->weather, SkyWeatherInst) != NULL) {
                F5_PTR_GET(state->weather, SkyWeatherInst)->prev_pos = F5_PTR_GET(event_data->cam, SkyCam)->pos;
            }
        }
        if (state->is_space != 0) {
            space_skybox_render(event_data);
        }

        sky_pos.x = F5_PTR_GET(event_data->cam, SkyCam)->pos.x;
        sky_pos.y = F5_PTR_GET(event_data->cam, SkyCam)->pos.y / state->y_div + state->y_off;
        sky_pos.z = F5_PTR_GET(event_data->cam, SkyCam)->pos.z;

        for (i = 0; i < state->num_planets; i++) {
            if (i != 0 || g_current_level_id != LEVEL_DROID_CONTROL_SHIP || g_dcs_sky_obj_visible != 0) {
                SkyBasis basis;
                SkyMeshObj *pl;

                basis.pos.x = sky_pos.x + state->planet_pos[i].x;
                basis.pos.y = sky_pos.y + state->planet_pos[i].y;
                basis.pos.z = sky_pos.z + state->planet_pos[i].z;
                basis.dir.x = -(basis.pos.x - F5_PTR_GET(event_data->cam, SkyCam)->pos.x);
                basis.dir.y = -(basis.pos.y - F5_PTR_GET(event_data->cam, SkyCam)->pos.y);
                basis.dir.z = -(basis.pos.z - F5_PTR_GET(event_data->cam, SkyCam)->pos.z);

                pl = F5_PTR_GET(state->planets[i], SkyMeshObj);
                rn = &pl->render;
                xf = F5_PTR_GET(rn->xform, SkyXform);
                basis.up.x = 0.0f;
                basis.up.y = 1.0f;
                basis.up.z = 0.0f;

                basis_orthonormalize(&basis);
                pose_to_mtx34_scaled(&xf->mtx, &basis, state->planet_scale[i]);
                if (state->is_space != 0) {
                    F5_PTR_SET(rn->next, struct SkyRenderNode, F5_PTR_GET(event_data->space_list, SkyRenderNode));
                    F5_PTR_SET(event_data->space_list, SkyRenderNode, rn);
                } else {
                    F5_PTR_SET(rn->next, struct SkyRenderNode, F5_PTR_GET(event_data->sky_list, SkyRenderNode));
                    F5_PTR_SET(event_data->sky_list, SkyRenderNode, rn);
                }
            }
        }

        w = F5_PTR_GET(state->weather, SkyWeatherInst);
        if (w != NULL) {
            Vec3f delta;

            vec3_sub(&delta, &w->prev_pos, &F5_PTR_GET(event_data->cam, SkyCam)->pos);
            delta.x *= 64.0f;
            delta.y *= 64.0f;
            delta.z *= 64.0f;
            w->prev_pos = F5_PTR_GET(event_data->cam, SkyCam)->pos;
            w->vx = (s16)(s32)(delta.x / event_data->dt);
            w->vy = (s16)(s32)(delta.y / event_data->dt);
            w->vz = (s16)(s32)(delta.z / event_data->dt);
            matrix_scale_init(&w->mtx, 4.0f, 4.0f, 4.0f);
            vec3_add_inplace(&w->mtx, F5_PTR_GET(event_data->cam, SkyCam)->pos.x, F5_PTR_GET(event_data->cam, SkyCam)->pos.y, F5_PTR_GET(event_data->cam, SkyCam)->pos.z);
            w->dt = event_data->dt;
            if (F5_PTR_GET(event_data->weather_list, SkyListNode) == NULL) {
                F5_PTR_SET(w->node.next, struct SkyListNode, NULL);
                F5_PTR_SET(event_data->weather_list, SkyListNode, &w->node);
            } else {
                SkyListNode *cur = F5_PTR_GET(event_data->weather_list, SkyListNode);
                while (F5_PTR_GET(cur->next, struct SkyListNode) != NULL) {
                    cur = F5_PTR_GET(cur->next, struct SkyListNode);
                }
                F5_PTR_SET(cur->next, struct SkyListNode, &w->node);
                F5_PTR_SET(w->node.next, struct SkyListNode, NULL);
            }
        }

        if (F5_PTR_GET(state->sky, SkyMeshObj) != NULL) {
            SkyOctant *octs;
            s32 start, end;
            s32 k;

            rn = &F5_PTR_GET(state->sky, SkyMeshObj)->render;
            xf = F5_PTR_GET(rn->xform, SkyXform);
            if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR) {
                f32 sc = state->scale * 50.0f;
                matrix_scale_init(&xf->mtx, sc, sc, sc);
            } else {
                matrix_scale_init(&xf->mtx, state->scale, state->scale, state->scale);
            }
            vec3_add_inplace(&xf->mtx, sky_pos.x, sky_pos.y, sky_pos.z);

            octs = state->octants;
#ifdef PC_PORT
            /* PC_PORT: N64 4:3 only renders 5 of 8 sky octants at low pitch (90 deg tight-side
             * coverage). Widescreen FOV + camera bank/pitch exceeds 90 deg and exposes a missing
             * sky wedge in the corners; render all 8 octants whenever widescreen is active. */
            if (fabsf(F5_PTR_GET(event_data->cam, SkyCam)->dir.y) > 0.7f || pc_widescreen_aspect_scale() > 1.01f) {
#else
            if (fabsf(F5_PTR_GET(event_data->cam, SkyCam)->dir.y) > 0.7f) {
#endif
                start = 0;
                end = 7;
            } else {
                s32 oct = (s32)(math_scalar_util_1(F5_PTR_GET(event_data->cam, SkyCam)->dir.x, F5_PTR_GET(event_data->cam, SkyCam)->dir.z) / 0.7853982f) & SKY_OCTANT_MASK;
                start = oct - 2;
                end = oct + 2;
            }

            for (k = start; k <= end; k++) {
                s32 idx = k & SKY_OCTANT_MASK;
                F5_PTR_SET(octs[idx].next, struct SkyOctant, &octs[idx + 8]);
                if (k != end) {
                    F5_PTR_SET(octs[idx + 8].next, struct SkyOctant, &octs[(k + 1) & SKY_OCTANT_MASK]);
                } else {
                    F5_PTR_SET(octs[idx + 8].next, struct SkyOctant, NULL);
                }
            }

            F5_PTR_SET(rn->next, struct SkyRenderNode, F5_PTR_GET(event_data->sky_list, SkyRenderNode));
            F5_PTR_SET(event_data->sky_list, SkyRenderNode, rn);
            F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(state->sky, SkyMeshObj)->render.xform, SkyXform)->octant_head, SkyOctant, &state->octants[start & SKY_OCTANT_MASK]);
        }

        weather_env_update(state, event_data->dt);
        break;
    }
    }

    return 1;
}

void weather_env_init(WeatherEnvInitState *state) {

    switch (g_current_level_id) {
    case LEVEL_ESCAPE_FROM_THEED:
    case LEVEL_BATTLE_FOR_NABOO_THEED:
        state->ambient_voice = sndFXStartEx(((WeatherSfxInitTable *)g_env_lighting_state)->theed_sfx, ((WeatherSfxInitTable *)g_env_lighting_state)->theed_vol, WEATHER_SFX_PAN_CENTER, 0);
        return;
    case LEVEL_HUTTS_RETREAT:
        F5_PTR_SET(state->weather_sys, WeatherSys, weather_particles_create(0));
        state->ambient_voice = sndFXStartEx(((WeatherSfxInitTable *)g_env_lighting_state)->hutt_sfx, ((WeatherSfxInitTable *)g_env_lighting_state)->hutt_vol, WEATHER_SFX_PAN_CENTER, 0);
        return;
    case LEVEL_NABOO_BAYOU:
        F5_PTR_SET(state->weather_sys, WeatherSys, weather_particles_create(1));
        state->ambient_voice = sndFXStartEx(((WeatherSfxInitTable *)g_env_lighting_state)->bayou_sfx, ((WeatherSfxInitTable *)g_env_lighting_state)->bayou_vol, WEATHER_SFX_PAN_CENTER, 0);
        state->sfx_timer = (f32)(fx_rand_int() & WEATHER_RAND_U8_MASK) * 0.039215688f;
        return;
    case LEVEL_ANDREVEA_RIVER:
        state->ambient_voice = sndFXStartEx(((WeatherSfxInitTable *)g_env_lighting_state)->andrevea_sfx, ((WeatherSfxInitTable *)g_env_lighting_state)->andrevea_vol, WEATHER_SFX_PAN_CENTER, 0);
    case LEVEL_NEMOIDIAN_PLUNDER:
        state->sfx_timer = 0.0f;
        return;
    case LEVEL_ATTRACT_THEED:
        F5_PTR_SET(state->weather_sys, WeatherSys, weather_particles_create(0));
        state->ambient_voice = sndFXStartEx(((WeatherSfxInitTable *)g_env_lighting_state)->theed_attract_sfx, ((WeatherSfxInitTable *)g_env_lighting_state)->theed_attract_vol, WEATHER_SFX_PAN_CENTER, 0);
        break;
    default:
        return;
    }
}

void weather_env_update(WeatherEnvState *state, f32 dt) {

    s16 variant;
    s32 i;
    WeatherConfettiSize first_entry;

    switch (g_current_level_id) {
    case LEVEL_ESCAPE_FROM_THEED:
    case LEVEL_BATTLE_FOR_NABOO_THEED: {
        u32 reverb = sound_reverb_get();
        if (reverb >= (u32)SKY_REVERB_ATTEN_MIN) {
            sndFXVolume(state->ambient_voice, (u8)(WEATHER_REVERB_ATTEN_BASE - reverb));
        } else {
            sndFXVolume(state->ambient_voice, WEATHER_SFX_VOL_MAX);
        }
        if (g_is_cutscene_active == 0) {
            state->sfx_timer -= dt;
            if (state->sfx_timer <= 0.0f) {
                s32 voice;
                variant = (s16)(fx_rand_int() >> 4) % 3;
                switch (variant) {
                case AMBIENT_SFX_VAR_0:
                    voice = sndFXStartEx(((WeatherSfxUpdateTable *)g_env_lighting_state)->theed_ambient[0].id, ((WeatherSfxUpdateTable *)g_env_lighting_state)->theed_ambient[0].vol, fx_rand_int() & WEATHER_SFX_PAN_MASK, 0);
                    break;
                case AMBIENT_SFX_VAR_1:
                    voice = sndFXStartEx(((WeatherSfxUpdateTable *)g_env_lighting_state)->theed_ambient[1].id, ((WeatherSfxUpdateTable *)g_env_lighting_state)->theed_ambient[1].vol, fx_rand_int() & WEATHER_SFX_PAN_MASK, 0);
                    break;
                case AMBIENT_SFX_VAR_2:
                    voice = sndFXStartEx(((WeatherSfxUpdateTable *)g_env_lighting_state)->theed_ambient[2].id, ((WeatherSfxUpdateTable *)g_env_lighting_state)->theed_ambient[2].vol, fx_rand_int() & WEATHER_SFX_PAN_MASK, 0);
                    break;
                }
                if ((fx_rand_int() & WEATHER_RAND_U8_MASK) < AMBIENT_SURROUND_THRESH) {
                    sndFXSurroundPanning(voice, WEATHER_SFX_VOL_MAX);
                }
                state->sfx_timer = (f32)(fx_rand_int() & WEATHER_RAND_U8_MASK) * (4.5f / 255.0f) + 2.0f;
            }
        }
        break;
    }
    case LEVEL_NEMOIDIAN_PLUNDER:
        state->sfx_timer -= dt;
        if (state->sfx_timer <= 0.0f) {
            s32 voice;
            variant = (s16)(fx_rand_int() >> 4) % 3;
            switch (variant) {
            case AMBIENT_SFX_VAR_0:
                voice = sndFXStartEx(((WeatherSfxUpdateTable *)g_env_lighting_state)->plunder_ambient[0].id, ((WeatherSfxUpdateTable *)g_env_lighting_state)->plunder_ambient[0].vol, fx_rand_int() & WEATHER_SFX_PAN_MASK, 0);
                break;
            case AMBIENT_SFX_VAR_1:
                voice = sndFXStartEx(((WeatherSfxUpdateTable *)g_env_lighting_state)->plunder_ambient[1].id, ((WeatherSfxUpdateTable *)g_env_lighting_state)->plunder_ambient[1].vol, fx_rand_int() & WEATHER_SFX_PAN_MASK, 0);
                break;
            case AMBIENT_SFX_VAR_2:
                voice = sndFXStartEx(((WeatherSfxUpdateTable *)g_env_lighting_state)->plunder_ambient[2].id, ((WeatherSfxUpdateTable *)g_env_lighting_state)->plunder_ambient[2].vol, fx_rand_int() & WEATHER_SFX_PAN_MASK, 0);
                break;
            }
            if ((fx_rand_int() & WEATHER_RAND_U8_MASK) < AMBIENT_SURROUND_THRESH) {
                sndFXSurroundPanning(voice, WEATHER_SFX_VOL_MAX);
            }
            state->sfx_timer = (f32)(fx_rand_int() & WEATHER_RAND_U8_MASK) * (4.5f / 255.0f) + 2.0f;
        }
        break;
    case LEVEL_NABOO_BAYOU:
        state->sfx_timer -= dt;
        if (state->sfx_timer <= 0.0f) {
            s32 voice;
            voice = sndFXStartEx(((WeatherSfxUpdateTable *)g_env_lighting_state)->bayou_ambient.id, ((WeatherSfxUpdateTable *)g_env_lighting_state)->bayou_ambient.vol, fx_rand_int() & WEATHER_SFX_PAN_MASK, 0);
            if ((fx_rand_int() & WEATHER_SFX_PAN_MASK) < AMBIENT_SURROUND_THRESH) {
                sndFXSurroundPanning(voice, WEATHER_SFX_VOL_MAX);
            }
            state->sfx_timer = (f32)(fx_rand_int() & WEATHER_RAND_U8_MASK) * (15.0f / 255.0f) + 2.0f;
        }
        break;
    case LEVEL_ANDREVEA_RIVER:
        state->sfx_timer -= dt;
        if (state->sfx_timer <= 0.0f) {
            s32 voice;
            variant = (s16)(fx_rand_int() >> 4) % 3;
            switch (variant) {
            case AMBIENT_SFX_VAR_0:
                voice = sndFXStartEx(((WeatherSfxUpdateTable *)g_env_lighting_state)->andrevea_ambient[0].id, ((WeatherSfxUpdateTable *)g_env_lighting_state)->andrevea_ambient[0].vol, fx_rand_int() & WEATHER_SFX_PAN_MASK, 0);
                break;
            case AMBIENT_SFX_VAR_1:
                voice = sndFXStartEx(((WeatherSfxUpdateTable *)g_env_lighting_state)->andrevea_ambient[1].id, ((WeatherSfxUpdateTable *)g_env_lighting_state)->andrevea_ambient[1].vol, fx_rand_int() & WEATHER_SFX_PAN_MASK, 0);
                break;
            case AMBIENT_SFX_VAR_2:
                voice = sndFXStartEx(((WeatherSfxUpdateTable *)g_env_lighting_state)->andrevea_ambient[2].id, ((WeatherSfxUpdateTable *)g_env_lighting_state)->andrevea_ambient[2].vol, fx_rand_int() & WEATHER_SFX_PAN_MASK, 0);
                break;
            }
            if ((fx_rand_int() & WEATHER_SFX_PAN_MASK) < AMBIENT_SURROUND_THRESH) {
                sndFXSurroundPanning(voice, WEATHER_SFX_VOL_MAX);
            }
            state->sfx_timer = (f32)(fx_rand_int() & WEATHER_RAND_U8_MASK) * (3.0f / 255.0f) + 1.0f;
        }
        break;
    case LEVEL_ATTRACT_THEED: {
        WeatherConfettiSize *entry;
        first_entry = g_confetti_size_table.entries[0];
        entry = g_confetti_size_table.entries;
        for (i = 2; i >= 0; i--) {
            entry[0] = entry[1];
            entry++;
        }
        g_confetti_size_table.entries[3] = first_entry;
        return;
    }
    case LEVEL_BONUS_2:
        sound_reverb_set(WEATHER_BONUS2_REVERB);
        break;
    }
}

void weather_env_shutdown(WeatherEnvState *state) {

    switch (g_current_level_id) {
    case LEVEL_ESCAPE_FROM_THEED:
    case LEVEL_NABOO_BAYOU:
    case LEVEL_HUTTS_RETREAT:
    case LEVEL_ANDREVEA_RIVER:
    case LEVEL_BATTLE_FOR_NABOO_THEED:
        sndFXKeyOff(state->ambient_voice, state);
        return;
    case LEVEL_BONUS_2:
        sound_reverb_set(0, state);
    default:
        return;
    }
}
