/* Merged Pure-C TU: overlay/game/shockwave_fx (26 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "f5_shared_types.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"

#define SFX_POLY_STRIDE_MASK         0x3F000000
#define PARTICLE_FLAG_ANIMATED       0x08
#define PARTICLE_FLAG_COLOR_RAMP     0x10
#define PARTICLE_FLAG_TRAIL_DEFAULT  0x18
#define PARTICLE_FLAG_CLEAR_RAMP_U16 0xFFEF
#define PARTICLE_RENDER_FLAG_ADD     0x09000000

#define SHOCKWAVE_TYPE_MASK          0xFF
#define SHOCKWAVE_FLAG_PULSE_SINE    0x8000
#define SHOCKWAVE_RENDER_CLEAR_MASK  0xF03FFFFF
#define SHOCKWAVE_RENDER_SET_MASK    0x09100000

#define SMOKE_MODE_MASK              0xF
#define SMOKE_FLAG_USE_PALETTE       0x10
#define SMOKE_FLAG_NO_GRAVITY        0x20
#define SMOKE_FLAG_ALT_TEX           0x40
#define SMOKE_UV_TILE_MASK           0xC

#define FLARE_GROUP_MAX              32
#define FLARE_SPRITE_MAX             64
#define FLARE_TAG_PREFIX_MASK        (~0xFF)
#define FLARE_TAG_GLW_PREFIX         0x676C7700 /* "glw\0" */
#define FLARE_OBJ_FLAG_STATIC_CACHE  0x20
#define FLARE_OBJ_FLAG_DETACH        0x2000
#define FLARE_TYPE_DYN_LIGHT         0x1A

#define RAND_MASK_6BIT               0x3F
#define RAND_MASK_7BIT               0x7F
#define RAND_MASK_8BIT               0xFF
#define RAND_MASK_9BIT               0x1FF
#define RAND_MASK_11BIT              0x7FF
#define RAND_MASK_12BIT              0xFFF

typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(void) polys;
    s32 poly_count;
} SfxPolyHdr;
typedef struct {
    s32 list_next;
    u8 pad4[4];
    u32 flags;
    u8 padC[4];
    s32 pad10;
    u8 pad14[4];
    s32 pad18;
    u8 pad1C[4];
    F5_PTR_CELL(void) poly_hdr;
    u8 pad24[0x44 - 0x24];
} SfxMeshRec;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(SfxMeshRec) rec;
} SfxGeomHolder;
typedef struct {
    u8 pad0[0x18];
    F5_PTR_CELL(SfxGeomHolder) holder;
} SfxModelAsset;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;
typedef struct {
    u8 pad0[0x3C];
    f32 scale;
} ModelInfo;
typedef struct {
    F5_PTR_CELL(ModelInfo) info;
    u8 pad4[0xA];
    u16 room_idx;
    u8 pad10[0x14];
    u8 mtx[0x10];
} ModelInst;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    F5_PTR_CELL(ModelInst) model;
    Vec3f spinAxis;
    f32 spinSpeed;
    f32 bounce_timer;
    f32 restitution;
    f32 gravity;
    f32 drag;
    f32 life;
    f32 scale;
    s32 emitter;
} DebrisData;
typedef struct {
    u8 pad0[0x4];
    F5_PTR_CELL(DebrisData) data;
    F5_PTR_CELL(DebrisData) pose_ptr;
    u8 padC[0x8];
    s32 objId;
} DebrisObj;
typedef struct {
    F5_PTR_CELL(Vec3f) pos;
    F5_PTR_CELL(Vec3f) vel;
    f32 trail_life;
    f32 trail_rate;
    f32 size;
    u16 room_idx;
} DebrisInit;
typedef struct {
    u8 pad0[0x10];
    Vec3f init_vel;
    u8 pad1C[0x1C];
    f32 spawn_radius;
    s16 spread_yaw;
    s16 spread_pitch;
    f32 emit_rate;
    u8 pad44[0x8];
    f32 life_base;
    u8 pad50[0x4];
    f32 drag;
    f32 vel_damp;
    u8 pad5C[0x8];
    F5_PTR_CELL(void) tex_table;
    F5_PTR_CELL(u8) color_table;
    u8 tex_count;
    u8 color_count;
    s16 anim_fps;
    f32 start_scale;
    f32 end_scale;
    u8 pad78[0x4];
    u32 render_flags_cfg;
    u16 flags;
    u8 pad82[0x2];
} ParticleCfg;
typedef struct {
    u8 pad0[0x10];
    Vec3f normal;
    u8 pad1C[0x4];
} HitInfo;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad[0x40 - 0xC];
} PaddedVec3f;
typedef struct {
    u8 pad[0x40];
} Mat40;
typedef struct {
    F5_PTR_CELL(Mat3x4) basis;
    F5_PTR_CELL(Color4) color;
    u32 type_flags;
    f32 start_size;
    f32 end_size;
    f32 duration;
} ShockwaveInit;
typedef struct {
    u8 pad0[0x24];
    Mat3x4 mtx;
    u8 pad54[4];
    F5_PTR_CELL(void) geom;
    u32 render_flags;
    u8 pad60[0x38];
    Mat3x4 basis;
    Color4 color;
    u32 type_flags;
    f32 base_scale;
    f32 scale_range;
    f32 life;
    f32 life_rate;
    f32 spin_speed;
    f32 spin_angle;
} ShockwaveData;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(ShockwaveData) data;
    F5_PTR_CELL(Mat3x4) pose_ptr;
    u8 padC[8];
    s32 id;
} ShockwaveActor;
typedef struct {
    u8 pad0[0x28];
    F5_PTR_CELL(void) list_targetable;
} EntityTypeListsA;
typedef struct {
    Vec3f v;
    u8 padC[0x34];
} Vec3f64;
typedef struct {
    Vec3f a;
    Vec3f b;
    Vec3f c;
    u8 pad24[0x40 - 0x24];
} Pose64;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vtx8;
typedef struct {
    Vtx8 v;
    u8 pad8[0x38];
} Vtx64;
typedef struct {
    f32 m[16];
} Mat4f;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4u8;
typedef struct {
    u8 pad0[0xC];
    s16 vtx0;
    s16 vtx1;
    s16 vtx2;
    s16 vtx3;
    u8 pad14[2];
    s16 uv_u0;
    u8 pad18[2];
    s16 uv_u1;
    u8 pad1C[2];
    s16 uv_u2;
    u8 pad20[2];
    s16 uv_u3;
    Color4u8 c[4];
} RibbonQuad;
typedef struct {
    Vtx8 pair[2];
} RibbonPair;
typedef struct {
    s32 objId;          /* 0x00 */
    u16 count;          /* 0x04 */
    u16 life;           /* 0x06 */
    u8 active;          /* 0x08 */
    u8 detached;            /* 0x09 */
    u8 fadeRate;        /* 0x0A */
    u8 attachType;      /* 0x0B */
    s32 attachIdx;      /* 0x0C */
    f32 halfWidth;      /* 0x10 */
    f32 segAcc;         /* 0x14 */
    f32 invSegLen;      /* 0x18 */
    Vec3f origin;       /* 0x1C */
    Vec3f prevPos;      /* 0x28 */
    Vec3f offset;       /* 0x34 */
    Color4u8 baseCol;   /* 0x40 */
    F5_PTR_CELL(Color4u8) gradCols; /* 0x44 */
    F5_PTR_CELL(void) drawNext;     /* 0x48 */
    u8 pad4C[0x8];      /* 0x4C */
    F5_PTR_CELL(void) xform_ptr;    /* 0x54 */
    F5_PTR_CELL(void) render_node;  /* 0x58 */
    u8 mtx[0x30];       /* 0x5C */
    u8 node_hdr[0x20];  /* 0x8C */
    F5_PTR_CELL(void) mesh_desc;    /* 0xAC */
    F5_PTR_CELL(void) vtx_ptr;      /* 0xB0 */
    u8 padB4[0x1C];     /* 0xB4 */
    u8 mesh_hdr[0x8];   /* 0xD0 */
    F5_PTR_CELL(void) poly_ptr;     /* 0xD8 */
    s32 numQuads;       /* 0xDC */
    RibbonQuad quads[7];/* 0xE0 .. 0x24C (7 * 0x34 = 0x16C) */
    RibbonPair pairs[8];/* 0x24C .. 0x2CC (8 * 0x10 = 0x80) */
} RibbonState;
typedef struct {
    u8 pad0[0x4];
    F5_PTR_CELL(RibbonState) state;
    u8 pad8[0xC];
    s32 id;
} RibbonEnt;
typedef struct {
    s32 objId;
    s16 segLen;
    u8 attachType;
    u8 pad7;
    s32 attachIdx;
    f32 halfWidth;
    F5_PTR_CELL(Vec3f) offset;
    F5_PTR_CELL(void) col;
    u8 pad18;
    u8 useGrad;
} RibbonInitArg;
typedef struct {
    F5_PTR_CELL(void) cam;
    F5_PTR_CELL(Vec3f) camPos;
    u8 pad8[0xC];
    F5_PTR_CELL(void) drawList;
} RibbonRenderArg;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(void) model_inst;
} ObjInfo;
typedef struct {
    Vec3f pos;
    Vec3f dir;
} ObjPose;
typedef struct {
    u8 pad0[0x28];
    F5_PTR_CELL(void) list_targetable;
} EntityTypeListsB;
typedef struct 
{
    Vec3f v;
    u8 pad[0x34];
} SmokePaddedVec3;
typedef struct 
{
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} ColorRGBA;
typedef struct 
{
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} Transform30;
typedef struct 
{
    u8 pad0[0x5];
    u8 red_a;
    u8 grn_a;
    u8 blu_a;
    u8 red_b;
    u8 grn_b;
    u8 blu_b;
    u8 padB[0x39];
} TileEntry;
typedef struct 
{
    u8 pad0[0x10];
    F5_PTR_CELL(TileEntry) tiles;
} TileTable;
typedef struct
{
  u8 pad[8];
} SmokeVert;
typedef struct
{
    s16 a;
    s16 b;
} SmokePair16;
typedef struct
{
    SmokeVert verts_small[128];
    SmokeVert verts_large[128];
    ColorRGBA colors[4];
    SmokePair16 scales[4];
} SmokeTexBuf;
typedef struct
{
    u8 pad0[0x1C];
    u16 smoke_tex_id;
    u8 pad1E[4];
    u16 ribbon_tex_id;
    u16 flare_tex_id;
    u16 smoke_alt_tex_id;
} TexIdTable;
typedef struct 
{
    F5_PTR_CELL(void) next;
    u8 pad4[8];
    F5_PTR_CELL(void) xform_ptr;
    F5_PTR_CELL(void) render_node;
    u8 mtx[0x30];
    u8 node_hdr[8];
    s32 render_flags;
    u8 pad50[0x14];
    F5_PTR_CELL(void) desc_ptr;
    F5_PTR_CELL(void) verts;
    u8 pad6C[0x1C];
    F5_PTR_CELL(void) desc_flags;
    u16 tex_id;
    s16 alpha;
    f32 size_x;
    f32 size_y;
    ColorRGBA drawCol;
    F5_PTR_CELL(void) colors;
    F5_PTR_CELL(void) scales;
    s16 color_count;
    s16 scale_count;
    f32 radius;
    f32 cull_radius;
    u8 padB0[0x38];
    Transform30 xform;
    Vec3f scale;
    Vec3f accel;
    f32 timer;
    f32 rate;
    f32 maxScale;
    ColorRGBA baseCol;
    F5_PTR_CELL(ColorRGBA) palette;
    u8 shade;
    u8 flags;
    u8 pad146[2];
} SmokeObj;
typedef struct 
{
    u8 pad0[4];
    F5_PTR_CELL(SmokeObj) obj;
    u8 pad8[0xC];
    s32 id;
} SmokeTask;
typedef union 
{
    struct 
    {
        F5_PTR_CELL(Transform30) xform;
        F5_PTR_CELL(ColorRGBA) color;
        Vec3f scale;
        f32 life;
        f32 radius;
        f32 particle_size;
        u16 tileIdx;
        u16 mode;
        F5_PTR_CELL(Vec3f) accel;
        F5_PTR_CELL(ColorRGBA) palette;
    } init;
    struct 
    {
        f32 dt;
        u8 pad4[0x10];
        F5_PTR_CELL(void) render_list;
    } upd;
} SmokeArg2;
typedef struct {
    u8 pad0[0x46];
    u16 flare_group_id;
} FlareModelHdr;
typedef struct {
    F5_PTR_CELL(FlareModelHdr) model;
    u8 pad4[6];
    u8 flare_inst_id;
} FlareModelInst;
typedef struct {
    u8 count;
    u8 types[8];
    u8 indices[8];
} FlareGroupEntry;
typedef struct {
    u8 tag;
    u8 pad[0x13];
} FlareTypeDef;
typedef struct {
    u8 group_idx;
    u8 slots[8];
} FlareInstSlot;
typedef union {
    u32 word;
    u8 bytes[0x40];
} FlareHardpointName;
typedef struct 
{
    s32 period;
    f32 speed;
    f32 threshold;
    f32 width;
    f32 phase;
    f32 intensity;
} FlareAnim;
typedef struct 
{
    u8 count;
    u8 animIdx;
    u8 pad2[2];
    f32 size;
    f32 zOff;
    f32 dotBias;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} FlareType;
typedef struct 
{
    u8 count;
    u8 flareType[8];
    u8 boneIdx[8];
} FlareGroupDef;
typedef struct 
{
    u8 groupIdx;
    u8 cacheSlot[8];
} FlareInst;
typedef struct FlareSprite
{
    f32 scaleX;
    f32 scaleY;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u16 texId;
    s16 flags;
    s16 x;
    s16 y;
    s16 z;
    u8 pad16[0xA];
    f32 angle;
    s16 u_off;
    s16 v_off;
    F5_PTR_CELL(struct FlareSprite) next;
} FlareSprite;
typedef struct 
{
    u8 pad0[0xA0];
    FlareSprite farHead;
    u8 padCC[0x18];
    FlareSprite nearHead;
    u8 pad110[0x150];
    f32 dt;
} FrameCtx;
typedef struct 
{
    u8 pad0[8];
    u16 flags;
    u8 instIdx;
    u8 brightness;
} FlareObj;
typedef struct {
    f32 rate;
    u8 pad4[0xC];
    f32 phase;
    s32 frame;
} FlareAnimState;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad[0x40 - 12];
} SfxPaddedVec3;
typedef struct {
    s32 flags;
    s32 poly_mode;
    s32 tex_id;
    u8 padC[8];
    s16 uv_u0;
    s16 uv_v0;
    s16 uv_u1;
    s16 uv_v1;
    s16 uv_u2;
    s16 uv_v2;
    s16 uv_u3;
    s16 uv_v3;
    u8 rgba[16];
} RibbonPoly;
typedef struct {
    s32 next;
    s32 pad4;
    s32 pad8;
    s32 padC;
    F5_PTR_CELL(void) render_node;
    u8 mtx[0x30];
    s32 node_hdr;
    s32 node_pad48;
    s32 render_flags;
    s32 draw_group;
    s32 sort_key;
    u8 pad58[0xC];
    F5_PTR_CELL(void) mesh_desc;
    s32 mesh_pad68;
    s32 mesh_pad6C;
    u8 pad70[0x18];
    s32 mesh_flags;
    s32 mesh_pad8C;
    F5_PTR_CELL(RibbonPoly) polys_ptr;
    s32 poly_count;
    RibbonPoly polys[7];
} RibbonTemplate;
typedef struct {
    u8 pad0[0x22];
    u16 ribbon_tex_id;
} RibbonTexTable;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 u;
    u8 v;
} SmokeSpriteVert;
typedef struct {
    s16 a;
    s16 b;
} Pair16;
typedef struct {
    SmokeSpriteVert verts_small[128];
    SmokeSpriteVert verts_large[128];
    Color4 colors[4];
    Pair16 scales[4];
} SmokeSpriteBuf;
typedef struct {
    u8 pad0[0x10];
    f32 init_vel_x;
    f32 init_vel_y;
    f32 init_vel_z;
    u8 pad1C[0x38 - 0x1C];
    f32 spawn_radius;
    s16 spread_yaw;
    s16 spread_pitch;
    f32 emit_rate;
    u8 pad44[0x4C - 0x44];
    f32 life_base;
    u8 pad50[0x54 - 0x50];
    f32 drag;
    f32 vel_damp;
    u8 pad5C[0x64 - 0x5C];
    F5_PTR_CELL(void) tex_table;
    F5_PTR_CELL(u8) color_table;
    u8 tex_count;
    u8 color_count;
    u16 anim_fps;
    f32 start_scale;
    f32 end_scale;
    u8 pad78[0x7C - 0x78];
    u32 render_flags_cfg;
    u16 flags;
    u8 pad82[0xC0 - 0x82];
} DebrisTrailCfg;
typedef struct {
    F5_PTR_CELL(Vec3f) pos_ptr;
    F5_PTR_CELL(Vec3f) vel_ptr;
    f32 trail_life;
    f32 trail_rate;
    f32 size;
    u16 room_idx;
    u8 pad[0x40 - 0x16];
} DebrisSpawnArg;
typedef struct {
    f32 m[3][3];
    u8 pad24[0x40 - 0x24];
} RotMat;
typedef struct {
    f32 m[3][3];
    u8 pad[0x40 - 0x24];
} Mtx3x3Pad;
typedef struct {
    F5_PTR_CELL(void) basis;
    F5_PTR_CELL(void) color;
    s32 type_flags;
    f32 start_size;
    f32 end_size;
    f32 duration;
    u8 pad[0x40 - 0x18];
} ShockwaveSpawnArgRaw;
typedef struct {
    Vec3f pos;
    Vec3f right;
    Vec3f up;
    Vec3f scale;
    u8 pad30[0x10];
} ShockwaveBasis;
typedef struct {
    F5_PTR_CELL(ShockwaveBasis) basis;
    F5_PTR_CELL(void) color;
    s32 type_flags;
    f32 start_size;
    f32 end_size;
    f32 duration;
    u8 pad18[0x40 - 0x18];
} ShockwaveSpawnArg;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(void) model_inst;
    u8 pad10[0x1D - 0x10];
    u8 priority;
} RibbonOwnerA;
typedef struct {
    s32 owner_id;
    s16 seg_count;
    u8 attach_type;
    u8 pad7;
    s32 attach_idx;
    f32 width;
    F5_PTR_CELL(void) offset;
    F5_PTR_CELL(void) color;
    u8 fade_flag;
    u8 tail_flag;
    u8 pad1A[0x40 - 0x1A];
} RibbonSpawnArg;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(void) model_inst;
    u8 pad10[0x1D - 0x10];
    u8 priority;
} RibbonOwnerB;
typedef struct {
    s32 owner_id;
    s16 seg_count;
    u8 attach_type;
    u8 pad7;
    s32 attach_idx;
    f32 width;
    F5_PTR_CELL(void) offset;
    F5_PTR_CELL(void) color;
    u8 fade_flag;
    u8 tail_flag;
    u8 pad1A[0x40 - 0x1A];
} RibbonHardpointArg;
typedef struct {
    F5_PTR_CELL(void) xform;
    F5_PTR_CELL(void) color;
    Vec3f scale;
    f32 life;
    f32 radius;
    f32 particle_size;
    u16 tile_idx;
    s16 mode;
    F5_PTR_CELL(void) accel;
    F5_PTR_CELL(void) palette;
    u8 pad[0x40 - 0x2C];
} SmokeSpawnArgPair;
typedef struct {
    F5_PTR_CELL(void) xform;
    F5_PTR_CELL(void) color;
    Vec3f scale;
    f32 life;
    f32 radius;
    f32 particle_size;
    u16 tile_idx;
    s16 mode;
    F5_PTR_CELL(void) accel;
    F5_PTR_CELL(void) palette;
    u8 pad[0x40 - 0x2C];
} SmokeSpawnArg;
typedef struct {
    F5_PTR_CELL(void) xform;
    F5_PTR_CELL(void) color;
    Vec3f scale;
    f32 life;
    f32 radius;
    f32 particle_size;
    u16 tile_idx;
    s16 mode;
    F5_PTR_CELL(void) accel;
    F5_PTR_CELL(void) palette;
    u8 pad[0x40 - 0x2C];
} SmokeSpawnArgBurst;
typedef struct {
    u8 pad0[0xA];
    u8 flare_inst_id;
} FlareDetachInst;
typedef struct {
    u8 count;
    u8 pad1[0x10];
} FlareDetachGroup;
typedef struct {
    u8 type;
    u8 items[8];
} FlareDetachSlot;

extern s32 g_entity_list_targetable;
extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern f32 k_shockwave_scale_by_type[];
extern F5_PTR_CELL(void) g_shock_sph_variants[];
extern s32 g_ribbon_active_count;
extern F5_PTR_CELL(TileTable) g_world_sector;
extern ColorRGBA g_dust_ramp_primary;
extern ColorRGBA g_quad_particle_palettes[];
extern ColorRGBA k_exhaust_color_ramp[];
extern s32 g_flare_group_count;
extern u8 g_flare_inst_free_stack[];
extern u8 g_flare_inst_free_count;
extern s32 g_frame_count;
extern s32 g_flare_anim_frame;
extern FlareInst g_flare_insts_base[];
extern s32 g_flare_sprite_count;
extern FlareSprite g_flare_sprites[];
extern F5_PTR_CELL(Transform30) g_flare_cam;
extern F5_PTR_CELL(u16) g_flare_xform_free_stack;
extern u16 g_flare_xform_free_count;
extern u8 g_current_level_id;
extern u32 k_sfx_model_names[];

extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern void c_memcpy(void *, void *, s32);
extern void tpool_io_lock(void);
extern void node_pending_pair_clear(void *);
extern void record_emit_driver(void *);
extern void tpool_io_unlock(void);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern f32 vec3_normalize(Vec3f *);
extern f32 math_scalar_util_2(Vec3f *, Vec3f *);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern ModelInst *hob_inst_create(const char *, s32);
extern void hob_inst_destroy(ModelInst *);
extern void actor_destroy(s32);
extern void basis_orthonormalize(DebrisData *);
extern f32 terrain_get_height_raw(f32, f32, HitInfo *);
extern void sector_coll_slide_move(u16, DebrisData *, Vec3f *, u16 *, f32, void *, s32);
extern s32 sector_coll_raycast(u16, DebrisData *, Vec3f *, HitInfo *, s32);
extern s32 fx_rand_int(void);
extern void rot_matrix_angle_fill_b(Mat40 *, f32);
extern void math_scalar_util_3(Mat3x4 *, Mat40 *, Mat3x4 *);
extern f32 sinf(f32);
extern void hob_inst_create_simple(void *, ShockwaveData *);
extern void hob_inst_set_rgba_clamped(ShockwaveData *, Color4 *);
extern ObjPose *actor_get_pose(s32);
extern void matrix_scale_init(void *, f32, f32, f32);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern void math_scalar_util_4(void *, Vec3f *, Vec3f *);
extern s32 frustum_sphere_test(void *, s32, Vec3f *, f32, void *);
extern void pc_hle_idle_forever(void);
extern unsigned int pc_hle_running_thread(void);
extern void mem_zero_dcache(void *, s32);
extern s32 hob_sphere_frustum_cull(void *, Vec3f *, f32);
extern s32 hob_hardpoint_iter_begin(FlareModelInst *, FlareHardpointName *);
extern s32 hob_hardpoint_iter_next(FlareHardpointName *);
extern Transform30 *camera_get_active(s32);
extern void dyn_light_spawn_attached(Transform30 *, f32, u8 *, s32, s32, f32);
extern void matrix_identity_init(void *);
extern void hob_model_load(const char *, s32, s32, s32, s32, s32, s32);
extern void dsphere_assets_init(void);
extern void quad_particle_palettes_init(void);
extern void sincos_rotate_buffer_scaled(RotMat *, f32);
extern void matrix_scale_mul(Mtx3x3Pad *, f32, f32, f32);
extern void math_scalar_util_5(Mtx3x3Pad *, void *, void *);
extern void mtx3_orthonormalize_up(ShockwaveBasis *);
extern void actor_send_msg(s32, s32, s32);

typedef union FlareAnimsUnion {
    FlareAnim anims[6];
    FlareAnimState states[1];
} FlareAnimsUnion;
extern FlareAnimsUnion k_flare_anims;

extern SfxModelAsset *hob_model_find_simple(void *);
extern s32 particle_emitter_create(s32);
extern void particle_emitter_attach_actor(s32, s32, void *, f32);
extern void particle_emitter_cfg_init(void *, void *, s32);
extern u8 g_explo_texmat_ids[];
extern F5Ptr32 g_particle_palettes;
extern s32 hob_inst_submit_visible(void *, void *, s32, f32, s32);
extern u32 actor_list_add(u32, void *);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern s32 g_entity_type_lists[];
extern F5_PTR_CELL(void) g_sfx_models[];
extern void pose_to_mtx34_vec_scale(void *, void *, void *);
extern ObjInfo *actor_get_entry(s32);
extern s32 hob_inst_get_hardpoint_indexed(void *, void *, s32, void *, void *, void *, s32);
extern u32 g_ribbon_template[];
extern u8 g_particle_tex_table[];
extern F5_PTR_CELL(void) g_smoke_tex_buf;
extern u8 g_flare_groups[];
extern u8 k_flare_types[];
extern u8 g_flare_insts[];
extern F5_PTR_CELL(void) g_flare_xforms;
extern s32 actor_create(s32, s32, s32, u8);
extern void sincos_rotate_buffer_apply(void *, f32);
extern void rot_matrix_angle_neg_call(s32, f32);

void sfx_model_clone_variants(F5_PTR_CELL(SfxMeshRec) *out_variants, void *model_name, u16 *tex_ids, s32 variant_count) {

    SfxMeshRec *src = F5_PTR_GET(F5_PTR_GET(hob_model_find_simple(model_name)->holder, SfxGeomHolder)->rec, SfxMeshRec);
    s32 sz = ((s32 *)src)[-1];
    SfxMeshRec *clone_buf;
    s32 i;

    F5_PTR_SET(out_variants[0], SfxMeshRec, (SfxMeshRec *)heap_alloc(variant_count * sizeof(SfxMeshRec), 0));
    clone_buf = (SfxMeshRec *)heap_alloc(sz, 0);
    for (i = 0; i < variant_count; i++) {
        SfxPolyHdr *sub;
        s32 cnt;
        u32 *p;

        F5_PTR_SET(out_variants[i], SfxMeshRec, &F5_PTR_GET(out_variants[0], SfxMeshRec)[i]);
        c_memcpy(clone_buf, src, sz);
        F5_PTR_SET(clone_buf->poly_hdr, void, (u8 *)clone_buf + ((u8 *)F5_PTR_GET(clone_buf->poly_hdr, void) - (u8 *)src));
        clone_buf->list_next = 0;
        clone_buf->pad18 = 0;
        clone_buf->pad10 = 0;
        F5_PTR_SET(((SfxPolyHdr *)F5_PTR_GET(clone_buf->poly_hdr, void))->polys, void, (u8 *)clone_buf + ((u8 *)F5_PTR_GET(((SfxPolyHdr *)F5_PTR_GET(clone_buf->poly_hdr, void))->polys, void) - (u8 *)src));
        clone_buf->flags |= 8;
        sub = (SfxPolyHdr *)F5_PTR_GET(clone_buf->poly_hdr, void);
        cnt = sub->poly_count;
        p = (u32 *)F5_PTR_GET(sub->polys, void);
        while (cnt > 0) {
            cnt--;
            p[2] = F5_PACK_MAT_ONLY(tex_ids[i]);
            p = (u32 *)((u8 *)p + (((p[1] & SFX_POLY_STRIDE_MASK) >> 24) * 4));
        }
        c_memcpy(F5_PTR_GET(out_variants[i], SfxMeshRec), clone_buf, sizeof(SfxMeshRec));
        tpool_io_lock();
        node_pending_pair_clear(F5_PTR_GET(out_variants[i], SfxMeshRec));
        record_emit_driver(F5_PTR_GET(out_variants[i], SfxMeshRec));
        tpool_io_unlock();
    }
    heap_free(clone_buf);
}

static inline void vec3_scale(Vec3f *dst, Vec3f *src, f32 s) {
    dst->x = s * src->x;
    dst->y = s * src->y;
    dst->z = s * src->z;
}

static inline void vec3_madd(Vec3f *dst, Vec3f *a, Vec3f *b, f32 s) {
    dst->x = a->x;
    dst->y = a->y;
    dst->z = a->z;
    dst->x += s * b->x;
    dst->y += s * b->y;
    dst->z += s * b->z;
}

static inline s32 create_trail_emitter(DebrisData *data, s32 objId, f32 trail_life, f32 trail_rate, f32 size) {

    ParticleCfg cfg;
    s32 handle;
    f32 start_scale;
    f32 end_scale;

    particle_emitter_cfg_init(&cfg, data, 0);
    F5_PTR_SET(cfg.tex_table, void, ((s32 *)g_explo_texmat_ids));
    cfg.tex_count = 0xB;
    cfg.anim_fps = 0x1E00;
    F5_PTR_SET(cfg.color_table, u8, F5_PTR(u8, g_particle_palettes) + 0x40);
    cfg.color_count = 0x10;
    cfg.flags |= PARTICLE_FLAG_TRAIL_DEFAULT;
    if (trail_life < 0.0f) {
        cfg.tex_count = 0x14;
        trail_life = -trail_life;
        cfg.anim_fps = 0;
        F5_PTR_SET(cfg.color_table, u8, NULL);
        cfg.color_count = 0;
        cfg.flags &= ~PARTICLE_FLAG_COLOR_RAMP;
    }
    start_scale = size / 70.0f;
    if (g_is_indoor_sector_level != 0) {
        start_scale *= 0.25f;
    }
    cfg.start_scale = start_scale;
    end_scale = size / 60.0f;
    if (g_is_indoor_sector_level != 0) {
        end_scale *= 0.25f;
    }
    cfg.end_scale = end_scale;
    cfg.spread_yaw = 0;
    cfg.spread_pitch = 0;
    cfg.vel_damp = 1.0f;
    cfg.init_vel.z = 0.0f;
    cfg.init_vel.x = 0.0f;
    cfg.init_vel.y = 0.0f;
    cfg.spawn_radius = 0.0f;
    cfg.drag = 0.8f;
    cfg.emit_rate = trail_rate;
    cfg.life_base = trail_life;
    cfg.render_flags_cfg |= PARTICLE_RENDER_FLAG_ADD;
    handle = particle_emitter_create(&cfg);
    if (objId != INVALID_IDX_U16) {
        Vec3f zero;
        zero.x = 0.0f;
        zero.z = 0.0f;
        zero.y = 0.0f;
        particle_emitter_attach_actor(handle, objId, &zero, 0.0f);
    }
    return handle;
}

s32 actor_debris_chunk_handler(DebrisObj *obj, u16 msg, void *event_data) {

    DebrisData *data = F5_PTR_GET(obj->data, DebrisData);
    Vec3f tmpVec;

    switch (msg) {
        case ACTOR_MSG_INIT: {
            DebrisInit *init = (DebrisInit *)event_data;

            data->pos = *F5_PTR_GET(init->pos, Vec3f);
            data->vel = *F5_PTR_GET(init->vel, Vec3f);
            data->fwd = data->vel;
            data->fwd.z = 0.0f;
            if (data->fwd.x == 0.0f) {
                data->fwd.x = 0.0f;
                data->fwd.y = 0.0f;
                data->fwd.z = 1.0f;
                data->spinSpeed = 360.0f;
            } else {
                data->spinSpeed = vec3_normalize(&data->fwd) * 360.0f;
            }
            data->up.x = 0.0f;
            data->up.y = 1.0f;
            data->up.z = 0.0f;
            F5_PTR_SET(obj->pose_ptr, DebrisData, data);
            data->spinAxis.x = -data->vel.z;
            data->spinAxis.y = 0.0f;
            data->spinAxis.z = data->vel.x;
            if (data->spinAxis.x == 0.0f && data->spinAxis.z == 0.0f) {
                data->spinAxis.x = 1.0f;
            }
            vec3_normalize(&data->spinAxis);
            data->drag = 0.0f;
            data->bounce_timer = 0.0f;
            data->gravity = 20.0f;
            data->restitution = 0.5f;
            data->life = 2.0f;
            data->scale = init->size * 0.33333334f;
            if (data->scale < 0.0f || (fx_rand_int() & 3) == 0) {
                if (data->scale < 0.0f) {
                    init->size = -init->size;
                }
                data->gravity = 0.0f;
                F5_PTR_SET(data->model, ModelInst, NULL);
                data->drag = 0.8f;
                data->life *= 0.5f;
            } else {
                ModelInst *m = hob_inst_create("debris1", 0);
                F5_PTR_SET(data->model, ModelInst, m);
                m->room_idx = init->room_idx;
                data->scale *= F5_PTR_GET(m->info, ModelInfo)->scale;
            }
            actor_list_add(g_entity_list_targetable, obj);
            data->emitter = create_trail_emitter(F5_PTR_GET(obj->pose_ptr, DebrisData), obj->objId, (F5_PTR_GET(data->model, ModelInst) == NULL) ? -init->trail_life : init->trail_life, init->trail_rate, init->size);
            break;
        }
        case ACTOR_MSG_FREE:
            if (F5_PTR_GET(data->model, ModelInst) != NULL) {
                hob_inst_destroy(F5_PTR_GET(data->model, ModelInst));
            }
            break;
        case ACTOR_MSG_UPDATE: {
            f32 dt = *(f32 *)event_data;
            HitInfo hit;
            Quat q;
            s32 hitFlag;

            if (data->life >= 0.0f) {
                data->life -= dt;
                if (data->life < 0.0f) {
                    actor_destroy(obj->objId);
                    return 1;
                }
            }
            data->bounce_timer += dt;
            if (g_is_indoor_sector_level != 0) {
                if (F5_PTR_GET(data->model, ModelInst) != NULL && F5_PTR_GET(data->model, ModelInst)->room_idx != INVALID_IDX_U16) {
                    vec3_scale(&tmpVec, &data->vel, dt);
                    hitFlag = sector_coll_raycast(F5_PTR_GET(data->model, ModelInst)->room_idx, data, &tmpVec, &hit, 0xFF);
                    if (hitFlag != 0) {
                        hit.normal.x = -hit.normal.x;
                        hit.normal.y = -hit.normal.y;
                        hit.normal.z = -hit.normal.z;
                    }
                } else {
                    hitFlag = (data->pos.y > 0.0f) ? 1 : 0;
                    if (hitFlag != 0) {
                        hit.normal.z = 0.0f;
                        hit.normal.x = 0.0f;
                        hit.normal.y = 1.0f;
                    }
                }
            } else {
                hitFlag = 0;
                if (g_has_heightmap_terrain != 0) {
                    hitFlag = (terrain_get_height_raw(data->pos.x, data->pos.z, &hit) < data->pos.y) ? 1 : 0;
                }
            }
            if (hitFlag != 0) {
                f32 speed = math_scalar_util_2(&tmpVec, &data->vel);
                f32 twoDot = 2.0f * (tmpVec.x * hit.normal.x + tmpVec.y * hit.normal.y + tmpVec.z * hit.normal.z);
                if (twoDot > 0.0f) {
                    f32 bounce;
                    if (data->bounce_timer < 0.25f) {
                        if (data->vel.x * data->vel.x + data->vel.z * data->vel.z < 0.040000003f) {
                            speed = 0.0f;
                        }
                    }
                    bounce = speed * data->restitution;
                    data->bounce_timer = 0.0f;
                    if (bounce < 0.01f) {
                        data->vel.x = data->vel.y = data->vel.z = 0.0f;
                    } else if (data->life < data->bounce_timer && (data->life += 1.0f, data->life >= data->bounce_timer)) {
                        data->life = data->bounce_timer;
                        return 1;
                    } else {
                        data->vel.x = (tmpVec.x - twoDot * hit.normal.x) * bounce;
                        data->vel.y = (tmpVec.y - twoDot * hit.normal.y) * bounce;
                        data->vel.z = (tmpVec.z - twoDot * hit.normal.z) * bounce;
                    }
                }
            }
            if (g_is_indoor_sector_level != 0) {
                if (F5_PTR_GET(data->model, ModelInst) != NULL && F5_PTR_GET(data->model, ModelInst)->room_idx != INVALID_IDX_U16) {
                    Vec3f nextPos;
                    vec3_madd(&nextPos, &data->pos, &data->vel, dt);
                    sector_coll_slide_move(F5_PTR_GET(data->model, ModelInst)->room_idx, data, &nextPos, &F5_PTR_GET(data->model, ModelInst)->room_idx, 0, 0, 1);
                }
            }
            data->pos.x += data->vel.x * dt;
            data->pos.y += data->vel.y * dt;
            data->pos.z += data->vel.z * dt;
            data->vel.y += data->gravity * dt;
            data->vel.x -= data->vel.x * data->drag * dt;
            data->vel.y -= data->vel.y * data->drag * dt;
            data->vel.z -= data->vel.z * data->drag * dt;
            quat_from_unit_axis_angle(&q, &data->spinAxis, data->spinSpeed * dt);
            tmpVec = data->fwd;
            quat_rotate_vector(&q, &tmpVec, &data->fwd);
            tmpVec = data->up;
            quat_rotate_vector(&q, &tmpVec, &data->up);
            basis_orthonormalize(data);
            break;
        }
        case ACTOR_MSG_DRAW:
            if (F5_PTR_GET(data->model, ModelInst) != NULL) {
                pose_to_mtx34_scaled(&F5_PTR_GET(data->model, ModelInst)->mtx, data, data->scale);
                hob_inst_submit_visible(event_data, F5_PTR_GET(data->model, ModelInst), data, 1.0f, 3);
            }
            break;
    }
    return 1;
}

const char k_str_shock_sml[12] = "shock_sml";
const char k_str_shock_big[12] = "shock_big";
const char k_str_shock_sph[12] = "shock_sph";

s32 actor_shockwave_handler(ShockwaveActor *actor_obj, u16 msg_id, void *event_data) {

    ShockwaveData *data = F5_PTR_GET(actor_obj->data, ShockwaveData);

    switch (msg_id) {
    case ACTOR_MSG_INIT: {
        ShockwaveInit *init = (ShockwaveInit *)event_data;
        u32 flags;
        f32 scale;

        data->basis = *F5_PTR_GET(init->basis, Mat3x4);
        F5_PTR_SET(actor_obj->pose_ptr, Mat3x4, &data->basis);
        flags = init->type_flags;
        data->type_flags = flags;
        hob_inst_create_simple(F5_PTR_GET(g_sfx_models[flags & SHOCKWAVE_TYPE_MASK], void), data);
        scale = k_shockwave_scale_by_type[data->type_flags & SHOCKWAVE_TYPE_MASK];
        data->base_scale = scale * init->start_size;
        data->scale_range = k_shockwave_scale_by_type[data->type_flags & SHOCKWAVE_TYPE_MASK] * (init->end_size - init->start_size);
        data->render_flags = (data->render_flags & SHOCKWAVE_RENDER_CLEAR_MASK) | SHOCKWAVE_RENDER_SET_MASK;
        data->spin_speed = 640.0f;
        data->spin_angle = 0.0f;
        data->life = 1.0f;
        data->life_rate = 1.0f / init->duration;
        if (F5_PTR_GET(init->color, Color4) == NULL) {
            data->color.r = 0xFF;
            data->color.g = 0xFF;
            data->color.b = 0xFF;
        } else {
            data->color = *F5_PTR_GET(init->color, Color4);
        }
        actor_list_add(g_entity_type_lists[10], actor_obj);
        return 1;
    }
    case ACTOR_MSG_FREE:
        break;
    case ACTOR_MSG_UPDATE: {
        f32 dt = *(f32 *)event_data;
        data->life -= dt * data->life_rate;
        if (data->life <= 0.0f) {
            actor_destroy(actor_obj->id);
            return 1;
        }
        data->spin_angle += data->spin_speed * dt;
        break;
    }
    case ACTOR_MSG_DRAW: {
        PaddedVec3f scaled_axis;
        Mat40 spin_mtx;
        f32 scale;

        data->color.a = (u8)(u32)(data->life * 255.0f);
        hob_inst_set_rgba_clamped(data, &data->color);
        if ((u8)data->type_flags == 2) {
            s32 idx = (s32)((1.0f - data->life) * 20.0f);
            if (idx >= 20) {
                idx = 19;
            }
            F5_PTR_SET(data->geom, void, F5_PTR_GET(g_shock_sph_variants[idx], void));
        }
        if (!(data->type_flags & SHOCKWAVE_FLAG_PULSE_SINE)) {
            scale = data->base_scale + sinf((1.0f - data->life) * PI_F * 0.5f) * data->scale_range;
        } else if (data->life > 0.5f) {
            scale = data->base_scale + sinf((1.0f - data->life) * PI_F) * data->scale_range;
        } else {
            scale = sinf((1.0f - data->life) * PI_F) * (data->base_scale + data->scale_range);
        }
        scaled_axis.x = data->basis.m[9] * scale;
        scaled_axis.y = data->basis.m[10] * scale;
        scaled_axis.z = data->basis.m[11] * scale;
        pose_to_mtx34_vec_scale(&data->mtx, &data->basis, &scaled_axis);
        rot_matrix_angle_fill_b(&spin_mtx, data->spin_angle);
        math_scalar_util_3(&data->mtx, &spin_mtx, &data->mtx);
        hob_inst_submit_visible(event_data, data, &data->basis, scale * 2.0f, 3);
        break;
    }
    }
    return 1;
}

s32 actor_ribbon_trail_handler(RibbonEnt *actor_obj, u16 msg_id, void *event_data) {

    Pose64 hp_pose;
    Vtx64 prev_left;
    Vtx64 prev_right;
    Vec3f64 rel_pos;
    Vec3f64 cross;
    Mat4f owner_mtx;

    RibbonState *st = F5_PTR_GET(actor_obj->state, RibbonState);
    s32 i;
    s32 tailIdx;
    Vtx8 *vp;
    RibbonQuad *q;
    f32 fade;

    switch (msg_id) {
    case ACTOR_MSG_INIT: {
        RibbonInitArg *init = (RibbonInitArg *)event_data;

        st = (RibbonState *)heap_alloc(sizeof(RibbonState), 0);
        F5_PTR_SET(actor_obj->state, RibbonState, st);
        st->objId = init->objId;
        c_memcpy(&st->drawNext, ((u8 *)g_ribbon_template), 0x204);
        F5_PTR_SET(st->xform_ptr, void, (void *)&st->render_node);
        F5_PTR_SET(st->render_node, void, (void *)st->node_hdr);
        F5_PTR_SET(st->mesh_desc, void, (void *)st->mesh_hdr);
        F5_PTR_SET(st->vtx_ptr, void, (void *)st->pairs);
        {
            Color4u8 *col = (Color4u8 *)F5_PTR_GET(init->col, void);
            F5_PTR_SET(st->poly_ptr, void, (void *)st->quads);
            if (col == NULL) {
                st->baseCol.b = 0xFF;
                st->baseCol.g = 0xFF;
                st->baseCol.r = 0xFF;
                st->baseCol.a = 0x80;
            } else {
                st->baseCol = *col;
            }
        }
        q = st->quads;
        for (i = 0; i < 7; i++) {
            q->c[0] = st->baseCol;
            q->c[1] = st->baseCol;
            q->c[2] = st->baseCol;
            q->c[3] = st->baseCol;
            q++;
        }
        st->active = 0;
        st->detached = 0;
        st->fadeRate = 0;
        F5_PTR_SET(st->gradCols, Color4u8, init->useGrad ? (Color4u8 *)F5_PTR_GET(init->col, void) : NULL);
        st->count = 0;
        st->life = 6;
        st->halfWidth = init->halfWidth;
        st->attachIdx = init->attachIdx;
        st->attachType = init->attachType;
        if (F5_PTR_GET(init->offset, Vec3f) != NULL) {
            st->offset = *F5_PTR_GET(init->offset, Vec3f);
        }
        st->segAcc = 0.0f;
        st->invSegLen = 7.0f / (f32)init->segLen;
        actor_list_add(g_entity_type_lists[10], actor_obj);
        g_ribbon_active_count++;
        break;
    }
    case ACTOR_MSG_FREE:
        g_ribbon_active_count--;
        break;
    case ACTOR_MSG_HUD_RESET:
        st->fadeRate = 0x80;
        break;
    case ACTOR_MSG_UPDATE: {
        f32 *dtp = (f32 *)event_data;
        if (st->detached != 0 || actor_get_entry(st->objId) == NULL || F5_PTR_GET(actor_get_entry(st->objId)->model_inst, void) == NULL) {
            if (--st->life == 0) {
kill:
                actor_destroy(actor_obj->id);
            }
            return 1;
        } else {
            st->active = 1;
            if (st->fadeRate != 0) {
                fade = (f32)st->fadeRate * 2.0f * *dtp;
                if ((f32)st->quads[0].c[0].a <= fade) {
                    goto kill;
                } else {
                    q = st->quads;
                    for (i = 7; i > 0; i--) {
                        q->c[0].a -= (u8)(u32)fade;
                        q->c[1].a -= (u8)(u32)fade;
                        q->c[2].a -= (u8)(u32)fade;
                        q->c[3].a -= (u8)(u32)fade;
                        q++;
                    }
                    return 1;
                }
            }
        }
        break;
    }
    case ACTOR_MSG_DRAW: {
        RibbonRenderArg *rarg = (RibbonRenderArg *)event_data;
        if (st->active != 0) {
            ObjPose *pose = actor_get_pose(st->objId);
            if (pose != NULL && actor_get_entry(st->objId) != NULL && F5_PTR_GET(actor_get_entry(st->objId)->model_inst, void) != NULL) {
                if (st->count == 0) {
                    st->origin = pose->pos;
                    matrix_scale_init(st->mtx, 4.0f, 4.0f, 4.0f);
                    vec3_add_inplace(st->mtx, st->origin.x, st->origin.y, st->origin.z);
                }
                if (st->attachIdx >= 0) {
                    hob_inst_get_hardpoint_indexed(F5_PTR_GET(actor_get_entry(st->objId)->model_inst, void), 0, st->attachType, &st->attachIdx, &hp_pose, 0, 0);
                    vec3_cross(&cross.v, &hp_pose.b, &hp_pose.c);
                    rel_pos.v = hp_pose.a;
                } else {
                    Vec3f *camPos;
                    pose_to_mtx34_scaled(&owner_mtx, pose, 1.0f);
                    math_scalar_util_4(&owner_mtx, &st->offset, &rel_pos.v);
                    camPos = F5_PTR_GET(rarg->camPos, Vec3f);
                    cross.v.x = rel_pos.v.x - camPos->x;
                    cross.v.y = rel_pos.v.y - camPos->y;
                    cross.v.z = rel_pos.v.z - camPos->z;
                    vec3_cross(&cross.v, &pose->dir, &cross.v);
                    vec3_normalize(&cross.v);
                    if (cross.v.x > 0.0f) {
                        cross.v.x = -cross.v.x;
                        cross.v.y = -cross.v.y;
                        cross.v.z = -cross.v.z;
                    }
                }

                rel_pos.v.x -= st->origin.x;
                rel_pos.v.y -= st->origin.y;
                rel_pos.v.z -= st->origin.z;

                if (rel_pos.v.x * rel_pos.v.x + rel_pos.v.y * rel_pos.v.y + rel_pos.v.z * rel_pos.v.z > 65536.0f) {
                    s32 dx, dy, dz;
                    vp = &st->pairs[0].pair[0];

                    hp_pose.a.x = (pose->pos.x - st->origin.x) * 64.0f;
                    hp_pose.a.y = (pose->pos.y - st->origin.y) * 64.0f;
                    hp_pose.a.z = (pose->pos.z - st->origin.z) * 64.0f;
                    rel_pos.v.x -= (pose->pos.x - st->origin.x);
                    rel_pos.v.y -= (pose->pos.y - st->origin.y);
                    rel_pos.v.z -= (pose->pos.z - st->origin.z);
                    st->prevPos.x -= (pose->pos.x - st->origin.x);
                    st->prevPos.y -= (pose->pos.y - st->origin.y);
                    st->prevPos.z -= (pose->pos.z - st->origin.z);
                    st->origin = pose->pos;
                    matrix_scale_init(st->mtx, 4.0f, 4.0f, 4.0f);
                    vec3_add_inplace(st->mtx, st->origin.x, st->origin.y, st->origin.z);
                    dx = (s32)hp_pose.a.x;
                    dy = (s32)hp_pose.a.y;
                    dz = (s32)hp_pose.a.z;
                    for (tailIdx = 16; tailIdx > 0; tailIdx--) {
                        vp->x -= dx;
                        vp->y -= dy;
                        vp->z -= dz;
                        vp++;
                    }
                }

                cross.v.x *= st->halfWidth;
                cross.v.y *= st->halfWidth;
                cross.v.z *= st->halfWidth;

                if (st->count == 0) {
                    vp = &st->pairs[0].pair[0];
                    vp[0].x = (s16)(s32)((rel_pos.v.x - cross.v.x) * 64.0f);
                    vp[0].y = (s16)(s32)((rel_pos.v.y - cross.v.y) * 64.0f);
                    vp[0].z = (s16)(s32)((rel_pos.v.z - cross.v.z) * 64.0f);
                    vp[1].x = (s16)(s32)((rel_pos.v.x + cross.v.x) * 64.0f);
                    vp[1].y = (s16)(s32)((rel_pos.v.y + cross.v.y) * 64.0f);
                    vp[1].z = (s16)(s32)((rel_pos.v.z + cross.v.z) * 64.0f);
                    st->segAcc = 0.0f;
                    st->count++;
                    st->prevPos = rel_pos.v;
                } else {
                    f32 dx = st->prevPos.x - rel_pos.v.x;
                    f32 dy = st->prevPos.y - rel_pos.v.y;
                    f32 dz = st->prevPos.z - rel_pos.v.z;
                    f32 acc;

                    st->prevPos = rel_pos.v;
                    acc = sqrtf(dx * dx + dy * dy + dz * dz);
                    acc *= st->invSegLen;
                    acc += st->segAcc;
                    if (acc > 1.0f) {
                        prev_left.v = ((RibbonPair *)((unsigned long)(((s32)(st->count - 1) % 8) * sizeof(RibbonPair)) + (unsigned long)st->pairs))->pair[0];
                        prev_right.v = ((RibbonPair *)((unsigned long)(((s32)(st->count - 1) % 8) * sizeof(RibbonPair)) + (unsigned long)st->pairs))->pair[1];
                        hp_pose.b.x = (rel_pos.v.x - cross.v.x) * 64.0f - (f32)prev_left.v.x;
                        hp_pose.b.y = (rel_pos.v.y - cross.v.y) * 64.0f - (f32)prev_left.v.y;
                        hp_pose.b.z = (rel_pos.v.z - cross.v.z) * 64.0f - (f32)prev_left.v.z;
                        hp_pose.c.x = (rel_pos.v.x + cross.v.x) * 64.0f - (f32)prev_right.v.x;
                        hp_pose.c.y = (rel_pos.v.y + cross.v.y) * 64.0f - (f32)prev_right.v.y;
                        hp_pose.c.z = (rel_pos.v.z + cross.v.z) * 64.0f - (f32)prev_right.v.z;
                        for (fade = 1.0f; acc - fade > 0.0f; fade += 1.0f) {
                            f32 frac = fade / acc;
                            vp = &st->pairs[st->count & 7].pair[0];
                            vp[0].x = prev_left.v.x + (s32)(hp_pose.b.x * frac);
                            vp[0].y = prev_left.v.y + (s32)(hp_pose.b.y * frac);
                            vp[0].z = prev_left.v.z + (s32)(hp_pose.b.z * frac);
                            vp[1].x = prev_right.v.x + (s32)(hp_pose.c.x * frac);
                            vp[1].y = prev_right.v.y + (s32)(hp_pose.c.y * frac);
                            vp[1].z = prev_right.v.z + (s32)(hp_pose.c.z * frac);
                            st->count++;
                        }
                        acc -= fade - 1.0f;
                    }
                    if (acc > 0.0f) {
                        vp = &st->pairs[st->count & 7].pair[0];
                        vp[0].x = (s16)(s32)((rel_pos.v.x - cross.v.x) * 64.0f);
                        vp[0].y = (s16)(s32)((rel_pos.v.y - cross.v.y) * 64.0f);
                        vp[0].z = (s16)(s32)((rel_pos.v.z - cross.v.z) * 64.0f);
                        vp[1].x = (s16)(s32)((rel_pos.v.x + cross.v.x) * 64.0f);
                        vp[1].y = (s16)(s32)((rel_pos.v.y + cross.v.y) * 64.0f);
                        vp[1].z = (s16)(s32)((rel_pos.v.z + cross.v.z) * 64.0f);
                    }
                    st->segAcc = acc;
                }
                st->active = 0;
            }
        }
        if (st->count >= 2 || (st->count != 0 && st->segAcc > 0.0f)) {
            s32 headIdx;

            if (st->segAcc > 0.0f) {
                headIdx = st->count;
                i = headIdx;
                if (st->life + 1 < i) {
                    i = st->life + 1;
                }
                tailIdx = headIdx - i;
                vp = &st->pairs[headIdx & 7].pair[0];
                if ((u32)headIdx > 8U) {
                    headIdx -= 8;
                }
            } else {
                s32 cnt = st->count;
                s32 life = st->life;
                do {
                    headIdx = cnt - 1;
                } while (0);
                i = headIdx;
                if (life < i) {
                    i = life;
                }
                tailIdx = headIdx - i;
                vp = &st->pairs[headIdx % 8].pair[0];
            }
            tailIdx %= 8;
            rel_pos.v.x = (f32)(st->pairs[tailIdx].pair[0].x - vp->x) * FX_INV_128;
            rel_pos.v.y = (f32)(st->pairs[tailIdx].pair[0].y - vp->y) * FX_INV_128;
            rel_pos.v.z = (f32)(st->pairs[tailIdx].pair[0].z - vp->z) * FX_INV_128;
            cross.v.x = (f32)vp->x * 0.015625f + st->origin.x + rel_pos.v.x;
            cross.v.y = (f32)vp->y * 0.015625f + st->origin.y + rel_pos.v.y;
            cross.v.z = (f32)vp->z * 0.015625f + st->origin.z + rel_pos.v.z;
            if (frustum_sphere_test(F5_PTR_GET(rarg->cam, void), 0, &cross.v, sqrtf(rel_pos.v.x * rel_pos.v.x + rel_pos.v.y * rel_pos.v.y + rel_pos.v.z * rel_pos.v.z), 0) != 0) {
                u16 u = 0x1000;
                Color4u8 *gc = F5_PTR_GET(st->gradCols, Color4u8);
                u16 uStep;
                q = st->quads;
                st->numQuads = i;
                uStep = 0x1000 / i;
                while (i > 0) {
                    q->vtx0 = tailIdx * 2;
                    q->vtx1 = tailIdx * 2 + 1;
                    tailIdx = (tailIdx + 1) % 8;
                    q->uv_u1 = u;
                    q->uv_u0 = u;
                    u -= uStep;
                    q->vtx3 = tailIdx * 2;
                    q->vtx2 = tailIdx * 2 + 1;
                    q->uv_u3 = u;
                    q->uv_u2 = u;
                    if (gc != NULL) {
                        q->c[0].r = q->c[1].r = gc->r;
                        q->c[0].g = q->c[1].g = gc->g;
                        q->c[0].b = q->c[1].b = gc->b;
                        gc++;
                        q->c[2].r = q->c[3].r = gc->r;
                        q->c[2].g = q->c[3].g = gc->g;
                        q->c[2].b = q->c[3].b = gc->b;
                    }
                    i--;
                    q++;
                }
                {
                    void *prev = F5_PTR_GET(rarg->drawList, void);
                    F5_PTR_SET(rarg->drawList, void, &st->drawNext);
                    F5_PTR_SET(st->drawNext, void, prev);
                }
            }
        }
        break;
    }
    default:
        break;
    }
    return 1;
}


inline static s32 get_tile_shade(u16 tileIdx)
{
    TileEntry *t = &F5_PTR_GET(F5_PTR_GET(g_world_sector, TileTable)->tiles, TileEntry)[tileIdx];
    s32 rg = (t->red_a + t->red_b) + (t->grn_a + t->grn_b);
    s32 b = t->blu_a + t->blu_b;
    s32 sum = b + rg;
    return 0x100 - ((sum + 0x60) / 3);
}

inline static void vec3_zero(Vec3f *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

inline static f32 vec3_max(Vec3f *v)
{
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 m;
    if (y < x)
    {
        m = (z < x) ? (x) : (z);
    }
    else
    {
        m = (z < y) ? (y) : (z);
    }
    return m;
}

inline static void vec3_add_scaled(Vec3f *src, Vec3f *dst, f32 s)
{
    dst->x += s * src->x;
    dst->y += s * src->y;
    dst->z += s * src->z;
}

inline static void vec3_scale_u4(Vec3f *dst, Vec3f *src, f32 s)
{
    dst->x = s * src->x;
    dst->y = s * src->y;
    dst->z = s * src->z;
}

s32 actor_smoke_column_handler(SmokeTask *actor_obj, u16 msg_id, SmokeArg2 *event_data)
{

    SmokePaddedVec3 cur_scale;
    SmokeObj *smoke = F5_PTR_GET(actor_obj->obj, SmokeObj);
    u32 flags_tmp;
    u32 alpha_max;
    s16 alpha_init;
    void *verts_ptr;
    void *prev;
    switch (msg_id)
    {
        case ACTOR_MSG_INIT:
        {
            s32 mode = event_data->init.mode & SMOKE_MODE_MASK;
            SmokeTexBuf *base;
            TexIdTable *tbl;
            void **tbl_ptr;
            s16 c4;
            f32 mx;
            SmokeObj *obj = (SmokeObj *) heap_alloc(0x148, 0);
            F5_PTR_SET(actor_obj->obj, SmokeObj, obj);
            smoke = obj;
            mem_zero_dcache(smoke, 0x148);
            F5_PTR_SET(smoke->xform_ptr, void, &smoke->render_node);
            F5_PTR_SET(smoke->render_node, void, smoke->node_hdr);
            flags_tmp = 0x320200;
            smoke->render_flags = flags_tmp;
            F5_PTR_SET(smoke->desc_ptr, void, &smoke->desc_flags);
            verts_ptr = ((SmokeTexBuf *)F5_PTR_GET(g_smoke_tex_buf, void))->verts_small;
            if (mode != 1)
            {
                do {
                    do {
                        do {
                            do {
                    verts_ptr = ((SmokeTexBuf *)F5_PTR_GET(g_smoke_tex_buf, void))->verts_large;
                            } while (0);
                        } while (0);
                    } while (0);
                } while (0);
            }
            {
                do
                {
                    alpha_init = 0x80;
                    smoke->alpha = alpha_init;
                    do {
                        do {
                            do {
                                do {
                                    do {
                                        do {
                                            do {
                                                do {
                                                    do {
                                                        do {
                                                            do {
                                                                do {
                        base = ((SmokeTexBuf *)F5_PTR_GET(g_smoke_tex_buf, void));
                                                                } while (0);
                                                            } while (0);
                                                        } while (0);
                                                    } while (0);
                                                } while (0);
                                            } while (0);
                                        } while (0);
                                    } while (0);
                                } while (0);
                            } while (0);
                        } while (0);
                    } while (0);
                }
                while (0);
                tbl_ptr = &((void * *)g_particle_tex_table)[0];
                F5_PTR_SET(smoke->verts, void, verts_ptr);
                do
                {
                    tbl = F5_PTR_LOAD(tbl_ptr, TexIdTable);
                    do
                    {
                        c4 = 4;
                    }
                    while (0);
                    F5_PTR_SET(smoke->desc_flags, void, 0);
                    smoke->color_count = c4;
                    smoke->scale_count = c4;
                }
                while (0);
                prev = base->colors;
                F5_PTR_SET(smoke->colors, void, prev);
                F5_PTR_SET(smoke->scales, void, base->scales);
                smoke->tex_id = tbl->smoke_tex_id;
            }
            smoke->drawCol.a = 0xFF;
            smoke->drawCol.b = 0xFF;
            smoke->drawCol.g = 0xFF;
            smoke->drawCol.r = 0xFF;
            smoke->scale = event_data->init.scale;
            {
                s32 da = (s32)&g_dust_ramp_primary;
                s32 db = da ^ (s32)smoke;
                da ^= db;
                (void)da;
            }
            smoke->xform = *F5_PTR_GET(event_data->init.xform, Transform30);
            alpha_init = (u8) event_data->init.mode;
            smoke->flags = alpha_init;
            if (F5_PTR_GET(event_data->init.accel, Vec3f) != ((void *) 0))
            {
                smoke->accel = *F5_PTR_GET(event_data->init.accel, Vec3f);
            }
            else
            {
                vec3_zero(&smoke->accel);
            }
            if (smoke->xform.vel.y == 0.0f)
            {
                smoke->flags |= SMOKE_FLAG_NO_GRAVITY;
            }
            smoke->timer = 0.0f;
            smoke->rate = 1.0f / event_data->init.life;
            mx = vec3_max(&smoke->scale);
            (*smoke).flags |= SMOKE_FLAG_USE_PALETTE;
            F5_PTR_SET(smoke->palette, ColorRGBA, F5_PTR_GET(event_data->init.palette, ColorRGBA));
            {
                ColorRGBA *col = F5_PTR_GET(event_data->init.color, ColorRGBA);
                smoke->maxScale = mx;
                if (col != ((void *) 0))
                {
                    smoke->baseCol = *col;
                }
                else
                    if (event_data->init.tileIdx != INVALID_IDX_U16)
                {
                    TileEntry *t = &F5_PTR_GET(F5_PTR_GET(g_world_sector, TileTable)->tiles, TileEntry)[event_data->init.tileIdx];
                    s32 v = ((t->red_a + t->red_b) + (t->grn_a + t->grn_b)) + (t->blu_a + t->blu_b);
                    v = 256 - ((v + 0x60) / 3);
                    if ((v >= 129) && (mode != 2))
                    {
                        smoke->shade = 0xFF;
                        smoke->flags &= ~SMOKE_FLAG_USE_PALETTE;
                    }
                    else
                        if (v >= 0)
                    {
                        if (v >= 256)
                        {
                            v = 0xFF;
                        }
                        smoke->shade = v;
                    }
                    else
                    {
                        smoke->shade = 0;
                    }
                }
            }
            if (mode == 1)
            {
                smoke->size_x = (smoke->size_y = event_data->init.particle_size);
                smoke->radius = event_data->init.radius;
                smoke->baseCol = g_dust_ramp_primary;
                smoke->shade = 0xFF;
                smoke->flags &= ~SMOKE_FLAG_USE_PALETTE;
            }
            else
            {
                s32 inv;
                alpha_max = 0xFF;
                inv = alpha_max - smoke->shade;
                smoke->size_x = (smoke->size_y = (g_is_indoor_sector_level != 0) ? (0.02f) : (0.01f));
                smoke->radius = (g_is_indoor_sector_level != 0) ? (10.0f) : (5.0f);
                smoke->baseCol.r = (g_dust_ramp_primary.r * inv) / 255;
                smoke->baseCol.g = (g_dust_ramp_primary.g * inv) / 255;
                smoke->baseCol.b = (g_dust_ramp_primary.b * inv) / 255;
                smoke->baseCol.a = alpha_max;
                smoke->flags |= SMOKE_FLAG_ALT_TEX;
            }
            smoke->cull_radius = smoke->radius * 1.3333334f;
            actor_list_add(g_entity_type_lists[10], actor_obj);
            break;
        }

        case ACTOR_MSG_FREE:
            break;

        case ACTOR_MSG_UPDATE:
            smoke->timer += smoke->rate * event_data->upd.dt;
            if (smoke->timer >= 1.0f)
        {
            actor_destroy(actor_obj->id);
        }
        else
        {
            do
            {
                vec3_add_scaled(&smoke->xform.vel, &smoke->xform.pos, event_data->upd.dt);
                verts_ptr = &smoke->xform.vel;
            }
            while (0);
            do {
                do {
                    do {
                        do {
                flags_tmp = smoke->flags;
                        } while (0);
                    } while (0);
                } while (0);
            } while (0);
            if (!(flags_tmp & SMOKE_FLAG_NO_GRAVITY))
            {
                smoke->xform.vel.y += event_data->upd.dt * 25.0f;
            }
            vec3_add_scaled(&smoke->accel, (Vec3f *) verts_ptr, event_data->upd.dt);
        }
            break;

        case ACTOR_MSG_DRAW:
        {
            f32 s = sinf((smoke->timer * PI_F) * 0.5f);
            vec3_scale_u4(&cur_scale.v, &smoke->scale, s);
            if (hob_sphere_frustum_cull(event_data, &smoke->xform.pos, smoke->maxScale * s) != 0)
            {
                ColorRGBA *c;
                pose_to_mtx34_vec_scale(smoke->mtx, &smoke->xform, &cur_scale.v);
                prev = F5_PTR_GET(event_data->upd.render_list, void);
                F5_PTR_SET(event_data->upd.render_list, void, smoke);
                F5_PTR_SET(smoke->next, void, prev);
                if (smoke->flags & SMOKE_FLAG_USE_PALETTE)
                {
                    s32 r;
                    s32 g;
                    s32 b;
                    s32 idx = (s32) (smoke->timer * 64.0f);
                    c = &g_quad_particle_palettes[idx];
                    alpha_max = c->a;
                    b = (u8) (alpha_max / 3);
                    r = b + smoke->baseCol.r;
                    if (r >= 256)
                    {
                        r = 0xFF;
                    }
                    g = b + smoke->baseCol.g;
                    if (g >= 256)
                    {
                        g = 0xFF;
                    }
                    b = b + smoke->baseCol.b;
                    if (b >= 256)
                    {
                        b = 0xFF;
                    }
                    smoke->drawCol.r = r;
                    smoke->drawCol.g = g;
                    smoke->drawCol.b = b;
                    smoke->drawCol.a = 0xFF;
                }
                else
                {
                    if (F5_PTR_GET(smoke->palette, ColorRGBA) == ((void *) 0))
                    {
                        c = &k_exhaust_color_ramp[(s32) (smoke->timer * 64.0f)];
                    }
                    else
                    {
                        c = &F5_PTR_GET(smoke->palette, ColorRGBA)[(s32) (smoke->timer * 64.0f)];
                    }
                    smoke->drawCol.r = (c->r * smoke->shade) / 255;
                    smoke->drawCol.g = (c->g * smoke->shade) / 255;
                    smoke->drawCol.b = (c->b * smoke->shade) / 255;
                    smoke->drawCol.a = c->a;
                }
                if (smoke->flags & SMOKE_FLAG_ALT_TEX)
                {
                    smoke->tex_id = F5_PTR_IDX_LOAD(g_particle_tex_table, 0, TexIdTable)->smoke_alt_tex_id;
                }
            }
            break;
        }

        default:
            return 1;

    }

    return 1;
}

s32 model_flares_attach(FlareModelInst *model_inst) {

    FlareHardpointName name;
    FlareModelHdr *model_hdr = F5_PTR_GET(model_inst->model, FlareModelHdr);
    u16 id = model_hdr->flare_group_id;
    FlareInstSlot *inst;

    if (id == INVALID_IDX_U16 || g_flare_inst_free_count == 0) {
        return 0;
    }
    if (id == 0) {
        FlareGroupEntry *entry;
        s32 flare_count;
        s32 hp_idx;

        if (g_flare_group_count >= FLARE_GROUP_MAX || hob_hardpoint_iter_begin(model_inst, &name) == 0) {
            model_hdr->flare_group_id = INVALID_IDX_U16;
            return 0;
        }
        flare_count = 0;
        hp_idx = 0;
        entry = &((FlareGroupEntry *)g_flare_groups)[g_flare_group_count];
        do {
            s32 type_idx = 0;
#ifdef PC_PORT
            /* PC_PORT: hob_hardpoint_iter_begin()/next() writes raw ASCII ("glwX") into name.bytes.
             * On big-endian N64, name.word places bytes[0..2] in bits 31..8 (FLARE_TAG_GLW_PREFIX =
             * 0x676C7700). On little-endian x86-64, name.word reverses the bytes, so byte-swap with
             * F5_BE_BYTES32() before masking so lens-flare/glow hardpoints attach properly. */
            if ((F5_BE_BYTES32(name.word) & FLARE_TAG_PREFIX_MASK) != FLARE_TAG_GLW_PREFIX) {
#else
            if ((name.word & FLARE_TAG_PREFIX_MASK) != FLARE_TAG_GLW_PREFIX) {
#endif
                hp_idx++;
            } else {
                while (((FlareTypeDef *)k_flare_types)[type_idx].tag != 0 && ((FlareTypeDef *)k_flare_types)[type_idx].tag != name.bytes[3]) {
                    type_idx++;
                }
                entry->indices[flare_count] = hp_idx++;
                entry->types[flare_count++] = type_idx;
                if (flare_count >= 8) {
                    break;
                }
            }
        } while (hob_hardpoint_iter_next(&name) != 0);
        if (flare_count == 0) {
            model_hdr->flare_group_id = INVALID_IDX_U16;
            return 0;
        }
        g_flare_group_count++;
        entry->count = flare_count;
        model_hdr->flare_group_id = (u16)g_flare_group_count;
    }
    inst = &((FlareInstSlot *)g_flare_insts)[g_flare_inst_free_stack[--g_flare_inst_free_count]];
    inst->group_idx = (u8)model_hdr->flare_group_id - 1;
    mem_zero_dcache(inst->slots, 8);
    model_inst->flare_inst_id = g_flare_inst_free_stack[g_flare_inst_free_count] + 1;
    return 1;
}

void model_flares_submit(FrameCtx *frame_ctx, FlareObj *model_instance)
{

    Transform30 hp_xform;
    Vec3f to_flare;
    s32 bone_idx;
    s32 i;
    FlareGroupDef *grp;
    FlareInst *inst = &g_flare_insts_base[model_instance->instIdx];
    if (g_flare_anim_frame != g_frame_count)
    {
        FlareAnim *a;
        g_flare_anim_frame = g_frame_count;
        g_flare_sprite_count = 0;
        F5_PTR_SET(g_flare_cam, Transform30, camera_get_active(0));
        a = k_flare_anims.anims;
        for (i = 0; i < 6; i++, a++)
        {
            f32 v;
            a->phase += frame_ctx->dt * a->speed;
            if (a->phase >= 2.0f)
            {
                a->phase = 0.0f;
            }
            if (a->phase > 1.0f)
            {
                v = 2.0f - a->phase;
            }
            else
            {
                v = a->phase;
            }
            v -= a->threshold;
            if (v > 0.0f)
            {
                if (v > a->width)
                {
                    a->intensity = 1.0f;
                }
                else
                {
                    a->intensity = v / a->width;
                }
            }
            else
            {
                a->intensity = 0.0f;
            }
        }

    }
    if (model_instance->flags & FLARE_OBJ_FLAG_DETACH)
    {
        if (model_instance->instIdx != 0)
        {
            FlareInst *in2 = &g_flare_insts_base[model_instance->instIdx];
            FlareGroupDef *g = &((FlareGroupDef *)g_flare_groups)[in2->groupIdx];
            s32 j;
            for (j = g->count - 1; j >= 0; j--)
            {
                if (in2->cacheSlot[j] != 0)
                {
                    F5_PTR_GET(g_flare_xform_free_stack, u16)[g_flare_xform_free_count++] = in2->cacheSlot[j] - 1;
                }
            }

            g_flare_inst_free_stack[g_flare_inst_free_count++] = model_instance->instIdx - 1;
            model_instance->instIdx = 0;
        }
    }
    else
    {
        grp = &((FlareGroupDef *)g_flare_groups)[inst->groupIdx];
        if (g_flare_sprite_count < FLARE_SPRITE_MAX)
        {
            FlareSprite *spr = &g_flare_sprites[g_flare_sprite_count];
            for (i = grp->count - 1; i >= 0; i--)
            {
                Transform30 *xf;
                FlareType *ft;
                f32 v;
                f32 size;
                f32 dist;
                f32 dot;
                s32 isFar;
                bone_idx = grp->boneIdx[i];
                ft = &((FlareType *)k_flare_types)[grp->flareType[i]];
                if (inst->cacheSlot[i] != 0)
                {
                    xf = &((Transform30 *)F5_PTR_GET(g_flare_xforms, void))[inst->cacheSlot[i] - 1];
                }
                else
                    if ((model_instance->flags & FLARE_OBJ_FLAG_STATIC_CACHE) && (g_flare_xform_free_count != 0))
                {
                    u8 slot = ((u8) F5_PTR_GET(g_flare_xform_free_stack, u16)[--g_flare_xform_free_count]) + 1;
                    inst->cacheSlot[i] = slot;
                    xf = &((Transform30 *)F5_PTR_GET(g_flare_xforms, void))[inst->cacheSlot[i] - 1];
                    hob_inst_get_hardpoint_indexed(model_instance, 0, 0, &bone_idx, xf, 0, 0);
                }
                else
                {
                    hob_inst_get_hardpoint_indexed(model_instance, 0, 0, &bone_idx, &hp_xform, 0, 0);
                    xf = &hp_xform;
                }
                to_flare.x = xf->pos.x - F5_PTR_GET(g_flare_cam, Transform30)->pos.x;
                to_flare.y = xf->pos.y - F5_PTR_GET(g_flare_cam, Transform30)->pos.y;
                v = xf->pos.z - F5_PTR_GET(g_flare_cam, Transform30)->pos.z;
                to_flare.z = v;
                size = ft->size;
                dist = (vec3_normalize(&to_flare) - ft->zOff) * 64.0f;
                isFar = (dist > 16384.0f) ? (1) : (0);
                if (isFar)
                {
                    size *= 0.03125f;
                    dist *= 0.25f;
                    if (dist > 32000.0f)
                    {
                        continue;
                    }
                }
                dot = (-(((xf->fwd.x * to_flare.x) + (xf->fwd.y * to_flare.y)) + (xf->fwd.z * to_flare.z))) + ft->dotBias;
                if (dot < 0.0f)
                {
                    v = 0.0f;
                }
                else
                    if (dot > 1.0f)
                {
                    v = 1.0f;
                }
                else
                {
                    v = dot;
                }
                dot = (v * ((f32) model_instance->brightness)) * (1.0f / 255.0f);
                dot *= k_flare_anims.anims[ft->animIdx].intensity;
                spr->a = (u32) (dot * ((f32) ft->a));
                if (spr->a < 4)
                {
                    continue;
                }
                spr->flags = (isFar) ? (0x300) : (0x301);
                spr->v_off = 0;
                spr->u_off = 0;
                spr->r = ft->r;
                spr->g = ft->g;
                spr->b = ft->b;
                spr->scaleX = (spr->scaleY = size);
                spr->texId = F5_PTR_LOAD(g_particle_tex_table, TexIdTable)->flare_tex_id;
                spr->x = (s16) ((u32) (to_flare.x * dist));
                spr->y = (s16) ((u32) (to_flare.y * dist));
                spr->z = (s16) ((u32) (to_flare.z * dist));
                dot = ((((to_flare.x * F5_PTR_GET(g_flare_cam, Transform30)->fwd.x) + (to_flare.y * F5_PTR_GET(g_flare_cam, Transform30)->fwd.y)) + (to_flare.z * F5_PTR_GET(g_flare_cam, Transform30)->fwd.z)) - 0.5f) * 2.0f;
                spr->angle = dot * 180.0f;
                if (grp->flareType[i] == FLARE_TYPE_DYN_LIGHT)
                {
                    if (g_is_indoor_sector_level != 0)
                    {
                        dyn_light_spawn_attached(xf, 40.0f, &spr->r, 0xFFFF, 0x10, 1.0f);
                    }
                    else
                    {
                        dyn_light_spawn_attached(xf, 10.0f, &spr->r, 0xFFFF, 0x10, 0.7f);
                    }
                }
                if (isFar)
                {
                    F5_PTR_SET(spr->next, struct FlareSprite, F5_PTR_GET(frame_ctx->farHead.next, struct FlareSprite));
                    F5_PTR_SET(frame_ctx->farHead.next, struct FlareSprite, spr);
                }
                else
                {
                    F5_PTR_SET(spr->next, struct FlareSprite, F5_PTR_GET(frame_ctx->nearHead.next, struct FlareSprite));
                    F5_PTR_SET(frame_ctx->nearHead.next, struct FlareSprite, spr);
                }
                g_flare_sprite_count++;
                spr++;
                if (g_flare_sprite_count >= FLARE_SPRITE_MAX)
                {
                    break;
                }
            }

        }
    }
}

void model_flares_init(void) {

    s32 i;
    u8 *p;

    g_flare_anim_frame = -1;
    g_flare_xform_free_count = 0x80;
    for (i = 0; i < 6; i++) {
        k_flare_anims.states[i].frame = 0;
        k_flare_anims.states[i].phase = k_flare_anims.states[i].rate;
    }
    i = 0x3F;
    p = &g_flare_inst_free_stack[i];
    do {
        *p-- = i;
        i--;
    } while (i >= 0);
    i = 0x40;
    g_flare_inst_free_count = i;
    if (g_flare_xform_free_count != 0) {
        F5_PTR_SET(g_flare_xforms, void, (void *)(heap_alloc(g_flare_xform_free_count * 0x30, 0)));
        F5_PTR_SET(g_flare_xform_free_stack, u16, heap_alloc(g_flare_xform_free_count * 2, 0));
        for (i = 0; i < g_flare_xform_free_count; i++) {
            F5_PTR_GET(g_flare_xform_free_stack, u16)[i] = i;
        }
    }
    g_flare_group_count = 0;
}

void sfx_assets_init(void) {

    SfxPaddedVec3 dir_vec;
    s32 i;
    SmokeSpriteBuf *buf;
    SmokeSpriteVert *v;
    RibbonPoly *p;

    hob_model_load("genrc/sfx", 0, 0, 0, 0, 0, 0);
    if (g_current_level_id == LEVEL_SPECIAL_DARK) {
        hob_model_load("genrc/sfx2", 0, 0, 0, 0, 0, 0);
    }

    for (i = 0; i < 4; i++) {
        F5_PTR_SET(g_sfx_models[i], void, (void *)hob_model_find_simple(k_sfx_model_names[i]));
    }

    sfx_model_clone_variants(g_shock_sph_variants, k_sfx_model_names[2], ((s32 *)g_explo_texmat_ids), 20);

    ((RibbonTemplate *)g_ribbon_template)->pad8 = 0;
    ((RibbonTemplate *)g_ribbon_template)->pad4 = 0;
    ((RibbonTemplate *)g_ribbon_template)->next = 0;
    F5_PTR_SET(((RibbonTemplate *)g_ribbon_template)->render_node, void, &((RibbonTemplate *)g_ribbon_template)->node_hdr);
    matrix_identity_init(&((RibbonTemplate *)g_ribbon_template)->mtx);

    ((RibbonTemplate *)g_ribbon_template)->render_flags = 0x100000;
    ((RibbonTemplate *)g_ribbon_template)->node_hdr = 0;
    ((RibbonTemplate *)g_ribbon_template)->node_pad48 = 0;
    ((RibbonTemplate *)g_ribbon_template)->draw_group = 0;
    ((RibbonTemplate *)g_ribbon_template)->sort_key = 0;
    F5_PTR_SET(((RibbonTemplate *)g_ribbon_template)->mesh_desc, void, &((RibbonTemplate *)g_ribbon_template)->mesh_flags);
    ((RibbonTemplate *)g_ribbon_template)->mesh_pad68 = 0;
    ((RibbonTemplate *)g_ribbon_template)->mesh_pad6C = 0;
    node_pending_pair_clear(&((RibbonTemplate *)g_ribbon_template)->node_hdr);

    ((RibbonTemplate *)g_ribbon_template)->mesh_pad8C = 0;
    ((RibbonTemplate *)g_ribbon_template)->mesh_flags = 0;
    F5_PTR_SET(((RibbonTemplate *)g_ribbon_template)->polys_ptr, RibbonPoly, ((RibbonTemplate *)g_ribbon_template)->polys);
    ((RibbonTemplate *)g_ribbon_template)->poly_count = 0;

    {
        s32 tex = (s32)F5_PACK_MAT_ONLY(F5_PTR_LOAD(g_particle_tex_table, TexIdTable)->ribbon_tex_id);

        p = ((RibbonTemplate *)g_ribbon_template)->polys;
        for (i = 0; i < 7; i++) {
            p->flags = 0x9E;
            p->poly_mode = 0x0D0C9005;
            p->tex_id = tex;
            p->uv_v0 = p->uv_v1 = ((7 - i) * 0x1000) / 7;
            p->uv_u0 = p->uv_u3 = 0;
            p->uv_u1 = p->uv_u2 = 0x1000;
            p->rgba[0] = 0xFF;
            p->rgba[1] = 0xFF;
            p->rgba[2] = 0xFF;
            p->rgba[3] = 0xFF;
            p->rgba[4] = 0xFF;
            p->rgba[5] = 0xFF;
            p->rgba[6] = 0xFF;
            p->rgba[7] = 0xFF;
            p->rgba[8] = 0xFF;
            p->rgba[9] = 0xFF;
            p->rgba[10] = 0xFF;
            p->rgba[11] = 0xFF;
            p->rgba[12] = 0xFF;
            p->rgba[13] = 0xFF;
            p->rgba[14] = 0xFF;
            p->rgba[15] = 0xFF;
            p->uv_v2 = p->uv_v3 = ((6 - i) * 0x1000) / 7;
            p++;
        }
    }

    g_ribbon_active_count = 0;
    model_flares_init();
    dsphere_assets_init();
    quad_particle_palettes_init();

    buf = (SmokeSpriteBuf *) heap_alloc(0x820, 0);
    F5_PTR_SET(g_smoke_tex_buf, void, (void *)(buf));
    v = buf->verts_large;
    for (i = 0; i < 128; i++, v++) {
        f32 s;

        dir_vec.x = ((f32) (fx_rand_int() & RAND_MASK_9BIT)) - 256.0f;
        dir_vec.y = ((f32) (fx_rand_int() & RAND_MASK_9BIT)) - 256.0f;
        dir_vec.z = ((f32) (fx_rand_int() & RAND_MASK_8BIT)) - 256.0f;
        vec3_normalize((Vec3f *)&dir_vec);
        v[-128].x = (s16) (dir_vec.x * 256.0f);
        v[-128].y = (s16) (dir_vec.y * 256.0f);
        v[-128].z = (s16) (dir_vec.z * 256.0f);
        v[-128].v = fx_rand_int() & SMOKE_UV_TILE_MASK;
        v[-128].u = fx_rand_int() & SMOKE_UV_TILE_MASK;

        dir_vec.x = ((f32) (fx_rand_int() & RAND_MASK_9BIT)) - 256.0f;
        dir_vec.y = ((f32) (fx_rand_int() & RAND_MASK_9BIT)) - 256.0f;
        dir_vec.z = ((f32) (fx_rand_int() & RAND_MASK_9BIT)) - 256.0f;
        vec3_normalize((Vec3f *)&dir_vec);
        s = (f32) ((fx_rand_int() & RAND_MASK_7BIT) + 128);
        v[0].x = (s16) (dir_vec.x * s);
        v[0].y = (s16) (dir_vec.y * s);
        v[0].z = (s16) (dir_vec.z * s);
        v[0].v = fx_rand_int() & SMOKE_UV_TILE_MASK;
        v[0].u = fx_rand_int() & SMOKE_UV_TILE_MASK;
    }

    for (i = 0; i < 4; i++) {
        ((SmokeSpriteBuf *)F5_PTR_GET(g_smoke_tex_buf, void))->colors[i].r = ((SmokeSpriteBuf *)F5_PTR_GET(g_smoke_tex_buf, void))->colors[i].g = ((SmokeSpriteBuf *)F5_PTR_GET(g_smoke_tex_buf, void))->colors[i].b = ~(fx_rand_int() & RAND_MASK_6BIT);
        ((SmokeSpriteBuf *)F5_PTR_GET(g_smoke_tex_buf, void))->colors[i].a = 0xFF;
        ((SmokeSpriteBuf *)F5_PTR_GET(g_smoke_tex_buf, void))->scales[i].a = ((SmokeSpriteBuf *)F5_PTR_GET(g_smoke_tex_buf, void))->scales[i].b = 0x7FFF - (fx_rand_int() & RAND_MASK_11BIT);
    }
}

s32 debris_trail_emitter_create(s32 owner_id, void *pose, f32 trail_life, f32 trail_rate, f32 size) {

    DebrisTrailCfg cfg;
    F5Vec3fPadded zero_offset;
    s32 emitter_handle;
    f32 start_scale, end_scale;

    particle_emitter_cfg_init(&cfg, pose, 0);
    F5_PTR_SET(cfg.tex_table, void, ((u8 *)g_explo_texmat_ids));
    cfg.tex_count = 0xB;
    cfg.anim_fps = 0x1E00;
    cfg.color_count = 0x10;
    F5_PTR_SET(cfg.color_table, u8, F5_PTR(u8, g_particle_palettes) + 0x40);
    cfg.flags |= PARTICLE_FLAG_TRAIL_DEFAULT;
    if (trail_life < 0.0f) {
        cfg.tex_count = 0x14;
        trail_life = -trail_life;
        cfg.anim_fps = 0;
        F5_PTR_SET(cfg.color_table, u8, NULL);
        cfg.color_count = 0;
        cfg.flags &= PARTICLE_FLAG_CLEAR_RAMP_U16;
    }
    start_scale = size / 70.0f;
    if (g_is_indoor_sector_level != 0) {
        start_scale *= 0.25f;
    }
    cfg.start_scale = start_scale;
    end_scale = size / 60.0f;
    if (g_is_indoor_sector_level != 0) {
        end_scale *= 0.25f;
    }
    cfg.end_scale = end_scale;
    cfg.init_vel_z = 0.0f;
    cfg.init_vel_x = 0.0f;
    cfg.init_vel_y = 0.0f;
    cfg.spread_yaw = 0;
    cfg.spread_pitch = 0;
    cfg.spawn_radius = 0.0f;
    cfg.emit_rate = trail_rate;
    cfg.life_base = trail_life;
    cfg.vel_damp = 1.0f;
    cfg.drag = 0.8f;
    cfg.render_flags_cfg |= PARTICLE_RENDER_FLAG_ADD;
    emitter_handle = particle_emitter_create(&cfg);
    if (owner_id != INVALID_IDX_U16) {
        zero_offset.x = 0.0f;
        zero_offset.z = 0.0f;
        zero_offset.y = 0.0f;
        particle_emitter_attach_actor(emitter_handle, owner_id, &zero_offset, 0.0f);
    }
    return emitter_handle;
}

void debris_chunk_spawn(Vec3f *origin, Vec3f *velocity, f32 trail_rate, f32 size, f32 trail_life, u16 room_idx) {

    DebrisSpawnArg init_data;

    F5_PTR_SET(init_data.pos_ptr, Vec3f, origin);
    F5_PTR_SET(init_data.vel_ptr, Vec3f, velocity);
    init_data.trail_rate = trail_rate;
    init_data.size = size;
    init_data.trail_life = trail_life;
    init_data.room_idx = room_idx;
    actor_create(&actor_debris_chunk_handler, &init_data, 1, 0xF);
}

void random_cone_dir(Vec3f *out_scaled, Vec3f *out_dir, f32 magnitude, s32 max_cone_deg, s32 pitch_deg, s32 yaw_deg) {

    RotMat mtx;
    f32 angle;

    if (max_cone_deg != 0) {
        angle = (f32)(fx_rand_int() % max_cone_deg);
    } else {
        angle = 0.0f;
    }
    sincos_rotate_buffer_apply(&mtx, angle);
    rot_matrix_angle_neg_call(&mtx, (f32)fx_rand_int());
    if (pitch_deg != 0) {
        sincos_rotate_buffer_scaled(&mtx, (f32)pitch_deg);
    }
    if (yaw_deg != 0) {
        rot_matrix_angle_neg_call(&mtx, (f32)yaw_deg);
    }
    out_dir->x = -mtx.m[0][1];
    out_dir->y = -mtx.m[1][1];
    out_dir->z = -mtx.m[2][1];
    out_scaled->x = out_dir->x * magnitude;
    out_scaled->y = out_dir->y * magnitude;
    out_scaled->z = out_dir->z * magnitude;
}

void random_cone_dir_offset(Vec3f *out_scaled, Vec3f *out_dir, f32 magnitude, s32 cone_span_deg, s32 cone_min_deg, s32 pitch_deg, s32 yaw_deg) {

    RotMat mtx;
    f32 angle;

    if (cone_span_deg != 0) {
        angle = (f32)(cone_min_deg + (fx_rand_int() % cone_span_deg));
    } else {
        angle = (f32)cone_min_deg;
    }
    sincos_rotate_buffer_apply(&mtx, angle);
    rot_matrix_angle_neg_call(&mtx, (f32)fx_rand_int());
    if (pitch_deg != 0) {
        sincos_rotate_buffer_scaled(&mtx, (f32)pitch_deg);
    }
    if (yaw_deg != 0) {
        rot_matrix_angle_neg_call(&mtx, (f32)yaw_deg);
    }
    if (out_dir != NULL) {
        out_dir->x = -mtx.m[0][1];
        out_dir->y = -mtx.m[1][1];
        out_dir->z = -mtx.m[2][1];
    }
    if (out_scaled != NULL) {
        out_scaled->x = -mtx.m[0][1] * magnitude;
        out_scaled->y = -mtx.m[1][1] * magnitude;
        out_scaled->z = -mtx.m[2][1] * magnitude;
    }
}

void vec3_scale_random_range(Vec3f *out_vec, f32 min_scale, f32 max_scale) {
    f32 rand_scale;

    rand_scale = (((f32) (fx_rand_int() & RAND_MASK_12BIT) * (max_scale - min_scale)) / 4095.0f) + min_scale;
    out_vec->x = out_vec->x * rand_scale;
    out_vec->y = out_vec->y * rand_scale;
    out_vec->z = out_vec->z * rand_scale;
}

void random_rotated_scaled_vec(Vec3f *out_vec, Vec3f *in_vec, s32 max_angle_deg, f32 min_scale, f32 max_scale) {

    Mtx3x3Pad mtx;
    f32 scale;
    f32 ang1;
    f32 ang2;

    scale = (((f32)(fx_rand_int() & RAND_MASK_12BIT) * (max_scale - min_scale)) / 4095.0f) + min_scale;
    if (max_angle_deg != 0) {
        ang1 = (f32)(fx_rand_int() % max_angle_deg);
    } else {
        ang1 = 0.0f;
    }
    sincos_rotate_buffer_apply(&mtx, ang1);
    if (max_angle_deg != 0) {
        ang2 = (f32)(fx_rand_int() % max_angle_deg);
    } else {
        ang2 = 0.0f;
    }
    rot_matrix_angle_neg_call(&mtx, ang2);
    matrix_scale_mul(&mtx, scale, scale, scale);
    math_scalar_util_5(&mtx, in_vec, out_vec);
}

void shockwave_spawn_raw(s32 type_flags, void *basis, void *color, f32 start_size, f32 end_size, f32 duration) {

    ShockwaveSpawnArgRaw init_data;

    init_data.type_flags = type_flags;
    F5_PTR_SET(init_data.basis, void, basis);
    F5_PTR_SET(init_data.color, void, color);
    init_data.start_size = start_size;
    init_data.end_size = end_size;
    init_data.duration = duration;
    actor_create(&actor_shockwave_handler, &init_data, 2, 0xF);
}

s32 shockwave_spawn(s32 type_flags, Vec3f *origin, Vec3f *up_normal, void *color, f32 start_size, f32 end_size, f32 y_scale, f32 duration) {

    ShockwaveBasis basis;
    ShockwaveSpawnArg init_data;

    basis.pos = *origin;
    if (up_normal != NULL) {
        basis.up = *up_normal;
    } else {
        basis.up.x = 0.0f;
        basis.up.z = 0.0f;
        basis.up.y = 1.0f;
    }
    basis.right.x = basis.up.y;
    basis.right.y = basis.up.z;
    basis.right.z = basis.up.x;
    if (basis.up.y != 0.0f) {
        basis.right.x = -basis.up.y;
    } else if (basis.up.z != 0.0f) {
        basis.right.y = -basis.up.z;
    } else if (basis.up.x != 0.0f) {
        basis.right.z = -basis.up.x;
    } else {
        basis.right.x = 1.0f;
    }
    basis.scale.y = y_scale;
    basis.scale.x = 1.0f;
    basis.scale.z = 1.0f;
    mtx3_orthonormalize_up(&basis);
    F5_PTR_SET(init_data.basis, ShockwaveBasis, &basis);
    F5_PTR_SET(init_data.color, void, color);
    init_data.type_flags = type_flags;
    init_data.start_size = start_size;
    init_data.end_size = end_size;
    init_data.duration = duration;
    return actor_create(&actor_shockwave_handler, &init_data, 2, 0xF);
}

s32 shockwave_spawn_oriented(Vec3f *origin, Vec3f *up_normal, void *color, f32 start_size, f32 end_size, f32 duration) {

    ShockwaveBasis basis;
    ShockwaveSpawnArg init_data;

    basis.pos = *origin;
    if (up_normal != NULL) {
        basis.up = *up_normal;
    } else {
        basis.up.x = 0.0f;
        basis.up.z = 0.0f;
        basis.up.y = 1.0f;
    }
    basis.right.x = basis.up.y;
    basis.right.y = basis.up.z;
    basis.right.z = basis.up.x;
    if (basis.up.y != 0.0f) {
        basis.right.x = -basis.up.y;
    } else if (basis.up.z != 0.0f) {
        basis.right.y = -basis.up.z;
    } else if (basis.up.x != 0.0f) {
        basis.right.z = -basis.up.x;
    } else {
        basis.right.x = 1.0f;
    }
    basis.scale.z = 1.0f;
    basis.scale.y = 1.0f;
    basis.scale.x = 1.0f;
    mtx3_orthonormalize_up(&basis);
    F5_PTR_SET(init_data.basis, ShockwaveBasis, &basis);
    F5_PTR_SET(init_data.color, void, color);
    init_data.type_flags = 0;
    init_data.start_size = start_size;
    init_data.end_size = end_size;
    init_data.duration = duration;
    return actor_create(&actor_shockwave_handler, &init_data, 2, 0xF);
}

static __inline__ s32 shockwave_spawn_inline(Vec3f *origin, Vec3f *up_normal, void *color, f32 start_size, f32 end_size, f32 duration) {

    ShockwaveBasis basis;
    ShockwaveSpawnArg init_data;
    basis.pos = *origin;
    if (up_normal != NULL) {
        basis.up = *up_normal;
    } else {
        basis.up.x = 0.0f;
        basis.up.z = 0.0f;
        basis.up.y = 1.0f;
    }
    basis.right.x = basis.up.y;
    basis.right.y = basis.up.z;
    basis.right.z = basis.up.x;
    if (basis.up.y != 0.0f) {
        basis.right.x = -basis.up.y;
    }
    else if (basis.up.z != 0.0f) {
        basis.right.y = -basis.up.z;
    }
    else if (basis.up.x != 0.0f) {
        basis.right.z = -basis.up.x;
    }
    else {
        basis.right.x = 1.0f;
    }
    basis.scale.z = 1.0f;
    basis.scale.y = 1.0f;
    basis.scale.x = 1.0f;
    mtx3_orthonormalize_up(&basis);
    F5_PTR_SET(init_data.basis, ShockwaveBasis, &basis);
    F5_PTR_SET(init_data.color, void, color);
    init_data.type_flags = 0;
    init_data.start_size = start_size;
    init_data.end_size = end_size;
    init_data.duration = duration;
    return actor_create(&actor_shockwave_handler, &init_data, 2, 0xF);
}

s32 shockwave_spawn_flat(Vec3f *origin, Vec3f *up_normal, void *color, f32 end_size, f32 duration) {
    return shockwave_spawn_inline(origin, up_normal, color, 0.0001f, end_size, duration);
}

s32 ribbon_trail_spawn(s32 actor_id, f32 width, s32 seg_count, void *offset, void *color, u8 fade_flag, u8 use_grad) {

    RibbonSpawnArg init_data;
    RibbonOwnerA *obj;

    obj = actor_get_entry(actor_id);
    if (obj != NULL && F5_PTR_GET(obj->model_inst, void) != NULL) {
        init_data.owner_id = actor_id;
        init_data.fade_flag = fade_flag;
        init_data.tail_flag = use_grad;
        F5_PTR_SET(init_data.offset, void, offset);
        init_data.seg_count = seg_count;
        if ((s16)seg_count <= 0) {
            init_data.seg_count = 1;
        }
        init_data.width = width;
        init_data.attach_idx = -1;
        F5_PTR_SET(init_data.color, void, color);
        return actor_create(&actor_ribbon_trail_handler, &init_data, 4, (u8)(obj->priority + 1));
    }
    return INVALID_IDX_U16;
}

s32 ribbon_trail_spawn_hardpoint(s32 actor_id, f32 width, s32 seg_count, u32 tag_name, u8 attach_type, void *color, u8 fade_flag) {

    RibbonHardpointArg init_data;
    u8 buf[0x40];
    RibbonOwnerB *obj;

    obj = actor_get_entry(actor_id);
    if (obj != NULL && F5_PTR_GET(obj->model_inst, void) != NULL) {
        if (hob_inst_get_hardpoint_indexed(F5_PTR_GET(obj->model_inst, void), tag_name, attach_type, &init_data.attach_idx, buf, 0, 0) != 0) {
            init_data.attach_type = attach_type;
            init_data.owner_id = actor_id;
            init_data.fade_flag = fade_flag;
            init_data.tail_flag = 0;
            F5_PTR_SET(init_data.offset, void, NULL);
            init_data.seg_count = seg_count;
            if ((s16)seg_count <= 0) {
                init_data.seg_count = 1;
            }
            init_data.width = width;
            F5_PTR_SET(init_data.color, void, color);
            return actor_create(&actor_ribbon_trail_handler, &init_data, 4, (u8)(obj->priority + 1));
        }
    }
    return INVALID_IDX_U16;
}

void ribbon_trail_stop(s32 actor_id) {
    if (actor_id != INVALID_IDX_U16) {
        actor_send_msg(actor_id, ACTOR_MSG_HUD_RESET, 0);
    }
}

void smoke_column_spawn_pair(void *xform, f32 life, Vec3f *scale, void *color, u16 tile_idx) {

    SmokeSpawnArgPair init_data;

    F5_PTR_SET(init_data.xform, void, xform);
    F5_PTR_SET(init_data.color, void, color);
    F5_PTR_SET(init_data.palette, void, NULL);
    init_data.life = life;
    if (scale == NULL) {
        init_data.scale.x = 4.0f;
        init_data.scale.y = 4.0f;
        init_data.scale.z = 4.0f;
    } else {
        init_data.scale = *scale;
    }
    init_data.tile_idx = tile_idx;
    F5_PTR_SET(init_data.accel, void, NULL);
    init_data.mode = 2;
    actor_create(&actor_smoke_column_handler, &init_data, 4, 0xA);
    {
        f32 s = 0.5f;
        init_data.scale.x *= s;
        init_data.scale.y *= s;
        init_data.scale.z *= s;
    }
    init_data.mode = 1;
    init_data.radius = 3.0f;
    init_data.particle_size = 0.0005f;
    actor_create(&actor_smoke_column_handler, &init_data, 4, 0xA);
}

void smoke_column_spawn(void *xform, f32 life, Vec3f *scale, void *accel, f32 radius, void *color, u16 tile_idx) {

    SmokeSpawnArg init_data;

    init_data.life = life;
    F5_PTR_SET(init_data.xform, void, xform);
    F5_PTR_SET(init_data.palette, void, NULL);
    F5_PTR_SET(init_data.accel, void, accel);
    F5_PTR_SET(init_data.color, void, color);
    if (scale == NULL) {
        init_data.scale.x = 4.0f;
        init_data.scale.y = 4.0f;
        init_data.scale.z = 4.0f;
    } else {
        init_data.scale = *scale;
    }
    init_data.radius = radius;
    init_data.tile_idx = tile_idx;
    init_data.mode = 1;
    init_data.particle_size = 5.0f;
    actor_create(&actor_smoke_column_handler, &init_data, 4, 0xA);
}

void smoke_column_spawn_burst(void *xform, f32 life, Vec3f *scale, f32 size_mult, void *color, u16 tile_idx) {

    SmokeSpawnArgBurst init_data;

    init_data.life = life;
    F5_PTR_SET(init_data.xform, void, xform);
    F5_PTR_SET(init_data.color, void, color);
    F5_PTR_SET(init_data.palette, void, color);
    if (scale == NULL) {
        init_data.scale.x = 4.0f;
        init_data.scale.y = 4.0f;
        init_data.scale.z = 4.0f;
    } else {
        init_data.scale = *scale;
    }
    init_data.tile_idx = tile_idx;
    F5_PTR_SET(init_data.accel, void, NULL);
    init_data.mode = 1;
    init_data.particle_size = size_mult * 0.0005f;
    {
        f32 s = 0.5f;
        init_data.scale.x *= s;
        init_data.scale.y *= s;
        init_data.scale.z *= s;
    }
    init_data.radius = 3.0f;
    actor_create(&actor_smoke_column_handler, &init_data, 4, 0xA);
}

void model_flares_detach(FlareDetachInst *inst) {

    FlareDetachSlot *slot;
    FlareDetachGroup *def;
    s32 i;

    if (inst->flare_inst_id != 0) {
        slot = &((FlareDetachSlot *)g_flare_insts)[inst->flare_inst_id - 1];
        def = &((FlareDetachGroup *)g_flare_groups)[slot->type];
        i = def->count - 1;
        for (; i >= 0; i--) {
            if (slot->items[i] != 0) {
                F5_PTR_GET(g_flare_xform_free_stack, u16)[g_flare_xform_free_count++] = slot->items[i] - 1;
            }
        }
        g_flare_inst_free_stack[g_flare_inst_free_count++] = inst->flare_inst_id - 1;
        inst->flare_inst_id = 0;
    }
}
