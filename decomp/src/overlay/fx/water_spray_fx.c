/* Merged Pure-C TU: overlay/game/water_spray_fx (61 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"

typedef enum WaterSprayKind {
    WATER_SPRAY_ATTACHED = 0,
    WATER_SPRAY_RING     = 1,
    WATER_SPRAY_WAVE     = 2,
    WATER_SPRAY_TINTED   = 3
} WaterSprayKind;

typedef enum BoxFaceAxis {
    BOX_FACE_Z = 0,
    BOX_FACE_Y = 1,
    BOX_FACE_X = 2
} BoxFaceAxis;

typedef enum DelayedFxKind {
    DELAYED_FX_FLARE_BURST  = 0,
    DELAYED_FX_SHOCK_MAIN   = 1,
    DELAYED_FX_SHOCK_RED    = 2,
    DELAYED_FX_RING_WHITE   = 3,
    DELAYED_FX_RING_WARM    = 4,
    DELAYED_FX_RING_ROSE    = 5,
    DELAYED_FX_RING_DUSK    = 6,
    DELAYED_FX_SMOKE_WHEEL  = 7,
    DELAYED_FX_LOGO_BURSTS  = 8
} DelayedFxKind;

typedef enum ScriptFxTriggerId {
    SCRIPT_FX_DEBRIS_SHOWER  = 0,
    SCRIPT_FX_FIREWORK_BLAST = 1,
    SCRIPT_FX_SHOCK_SEQUENCE = 2,
    SCRIPT_FX_FACTOR5_LOGO   = 3
} ScriptFxTriggerId;

typedef enum FireworkStageId {
    FIREWORK_STAGE_ASCENT_FIRST   = 0,
    FIREWORK_STAGE_ASCENT_SECOND  = 1,
    FIREWORK_STAGE_MAIN_BURST     = 2,
    FIREWORK_STAGE_CRACKLE_FIRST  = 3,
    FIREWORK_STAGE_CRACKLE_SECOND = 4,
    FIREWORK_STAGE_GRAND_FINALE   = 5,
    FIREWORK_STAGE_INACTIVE       = INVALID_IDX_U8
} FireworkStageId;

#define SPARK_RENDER_FLAGS_INIT       0x49000000
#define SPARK_SPRITE_FLAGS_INIT       0x0300
#define SPARK_SPRITE_RAND_ORIENT_MASK 0x1C00
#define SPARK_BURST_FLAG_COLOR_RAMP   0x10
#define SPARK_BURST_COUNT_ALIGN_MASK  0x1F
#define SPARK_BURST_COUNT_MIN         0x100

#define WAKE_RENDER_MODE_CLEAR_MASK   0xF03FFFFF
#define WAKE_RENDER_FLAGS_WATER       0x09110000

#define FX_RAND_MASK_8BIT             0xFF
#define FX_RAND_MASK_9BIT             0x1FF
#define FX_RAND_INT_MASK              0x7FFF
#define FX_RAND_LCG_MULT              0x41A7
#define FX_RAND_LCG_REM_MULT          0x0B14
#define FX_RAND_LCG_MODULUS           0x7FFFFFFF

typedef struct {
    u8 pad0[0xC];
    s32 count;
    f32 interval;
    s32 timer;
    u8 pad18[0x20 - 0x18];
    u8 active;
    u8 pad21[0x30 - 0x21];
} SprayTimer;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} PaddedVec3f;
typedef struct {
    u8 r, g, b, a;
} ColorRGBA;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} Transform30;
typedef struct {
    u8 pad0[0x50];
    f32 radius;
} MeshData;
typedef struct {
    F5_PTR_CELL(MeshData) data;
    u8 pad4[0x20];
    u8 mtx[0x30];
} MeshInst;
typedef struct {
    Transform30 xform;  /* 0x00 .. 0x30 */
    F5_PTR_CELL(MeshInst) mesh;     /* 0x30 */
    Vec3f scale;        /* 0x34 .. 0x40 */
    ColorRGBA col;      /* 0x40 .. 0x44 */
    f32 radius;         /* 0x44 */
    f32 timer;          /* 0x48 */
    f32 wave_b;          /* 0x4C */
    f32 wave_a;          /* 0x50 */
    f32 base_y;          /* 0x54 */
    f32 intensity;          /* 0x58 */
    f32 extra_height;          /* 0x5C */
    f32 rate;           /* 0x60 */
    s32 parentId;       /* 0x64 */
    u8 type;            /* 0x68 */
    u8 flag69;          /* 0x69 */
    u8 pad6A[2];
} SprayObj;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(SprayObj) obj;
    u8 pad8[0xC];
    s32 id;
} SprayTask;
typedef union {
    struct {
        F5_PTR_CELL(Vec3f) scale;
        F5_PTR_CELL(Vec3f) pos;
        F5_PTR_CELL(ColorRGBA) col;
        f32 extra_height;
        f32 rate;
        u8 pad14[4];
        f32 amplitude;
        s32 parentId;
        u16 type;
    } init;
    struct {
        f32 dt;
    } upd;
} SprayArg2;
typedef struct {
    f32 cull_radius;
    Vec3f pos;
    f32 init_vel_x;
    f32 init_vel_y;
    f32 init_vel_z;
    f32 vel_var;
    f32 emit_fwd_x;
    f32 emit_fwd_y;
    f32 emit_fwd_z;
    f32 emit_right_x;
    f32 emit_right_y;
    f32 emit_right_z;
    f32 spawn_radius;
    s16 spread_yaw;
    s16 spread_pitch;
    f32 emit_rate;
    f32 emit_rate_var;
    f32 emit_rate_decay;
    f32 life_base;
    f32 life_var;
    f32 drag;
    f32 vel_damp;
    f32 bounce;
    u8 pad60[4];
    F5_PTR_CELL(void) tex_table;
    F5_PTR_CELL(void) color_table;
    u8 tex_count;
    u8 color_count;
    u16 anim_fps;
    f32 start_scale;
    f32 end_scale;
    u16 max_particles;
    u16 pad7A;
    u32 render_flags_cfg;
    u16 flags;
    u8 pad82[0xC0 - 0x82];
} ParticleDesc;
typedef struct {
    f32 cull_radius;
    Vec3f pos;
    f32 init_vel_x;
    f32 init_vel_y;
    f32 init_vel_z;
    f32 vel_var;
    f32 emit_fwd_x;
    f32 emit_fwd_y;
    f32 emit_fwd_z;
    f32 emit_right_x;
    f32 emit_right_y;
    f32 emit_right_z;
    f32 spawn_radius;
    s16 spread_yaw;
    s16 spread_pitch;
    f32 emit_rate;
    f32 emit_rate_var;
    f32 emit_rate_decay;
    f32 life_base;
    f32 life_var;
    f32 drag;
    f32 vel_damp;
    f32 bounce;
    s32 actor_handler;
    F5_PTR_CELL(void) tex_table;
    F5_PTR_CELL(void) color_table;
    u8 tex_count;
    u8 color_count;
    s16 anim_fps;
    f32 start_scale;
    f32 end_scale;
    u16 max_particles;
    u8 pad7A[2];
    u32 render_flags_cfg;
    s16 flags;
    u8 pad82[0xC0 - 0x82];
} EmitterDesc;
typedef struct {
    u16 surface_type;
    u16 pad2;
    f32 x;
    f32 y;
    f32 z;
    u8 pad10[0x30];
} HitInfo;
typedef struct {
    Vec3f pos;
    Vec3f dir;
    s32 hit_flag;
    f32 hit_dist;
    s32 hit_mat;
    Vec3f hit_normal;
    u8 pad30[0x10];
} MatInfo;
typedef struct {
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    u8 padC[0x34];
} SubArg;
typedef struct {
    F5_PTR_CELL(SubArg) scale_ptr;
    F5_PTR_CELL(Vec3f) pos_ptr;
    s32 pad8;
    f32 color_a;
    f32 color_b;
    s32 pad14;
    f32 rate;
    s32 owner_id;
    s16 on_water;
    u8 pad22[0x40 - 0x22];
    SubArg scale;
} SpawnArg;
typedef struct {
    f32 m[4][4];
} Mat4f;
typedef struct {
    u8 pad0[0x68];
    Vec3f bbox_min;
    Vec3f bbox_max;
} LocalPosGeom;
typedef struct {
    F5_PTR_CELL(LocalPosGeom) geom;
    u8 pad4[0x20];
    f32 rot[3][3];
} LocalPosModel;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(LocalPosModel) model;
} LocalPosActor;
typedef struct {
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 anim_frame;
    s32 node_a;
    s32 node_b;
    s32 node_c;
    F5_PTR_CELL(void) xform_ptr;
    F5_PTR_CELL(void) render_node;
    u8 mtx[0x30];
    s32 node_hdr;
    s32 node_pad;
    u32 render_flags;
    s32 draw_group;
    s32 sort_key;
    u8 pad68[0xC];
    F5_PTR_CELL(void) sprite_ptr;
    u8 pad78[0x20];
    f32 size_x;
    f32 size_y;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u16 tex_id;
    u16 sprite_flags;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 padAE[0x12];
    s32 sprite_pad;
    f32 age;
    f32 alpha_f;
    f32 base_size;
    f32 cur_size;
    f32 size_delta;
    f32 life;
    f32 local_offset[3];
    s32 owner_id;
} SparkArcData;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(SparkArcData) obj;
    u8 pad8[0xC];
    s32 id;
} SparkArcActor;
typedef struct {
    f32 dt;
    f32 size;
    s32 owner_id;
} SparkArcArg;
typedef struct {
    f32 q[16];
} Quat40;
typedef struct {
    u8 pad0[0xC];
    Vec3f fwd;
    Vec3f up;
} CamBasisA;
typedef struct {
    f32 size_x;
    f32 size_y;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u16 tex_id;
    u16 sprite_flags;
    s16 sx;
    s16 sy;
    s16 sz;
    u8 pad16[0xE];
    s16 rot_a;
    s16 rot_b;
    F5_PTR_CELL(void) render_next;
    Vec3f pos;
    f32 start_size;
    f32 speed;
    f32 grow;
    f32 scale_x;
    f32 scale_y;
    f32 fade_rate;
    f32 size_range;
    f32 cur_x;
    f32 cur_y;
    f32 t;
    f32 fade_start;
} GlowPulseData;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(GlowPulseData) obj;
    u8 pad8[0xC];
    s32 id;
} GlowPulseActor;
typedef struct {
    F5_PTR_CELL(Vec3f) pos;
    f32 start_size;
    f32 end_size;
    f32 speed;
    f32 grow;
    f32 scale_x;
    f32 scale_y;
    f32 fade_rate;
    f32 fade_start;
} GlowPulseInit;
typedef union {
    struct {
        F5_PTR_CELL(Vec3f) pos;
        f32 start_size;
        f32 end_size;
        f32 speed;
        f32 grow;
        f32 scale_x;
        f32 scale_y;
        f32 fade_rate;
        f32 fade_start;
    } init;
    struct {
        f32 dt;
        F5_PTR_CELL(Vec3f) cam;
        u8 pad8[0xC0];
        F5_PTR_CELL(void) render_list;
    } upd;
} GlowPulseArg;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} CamBasisB;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad[0x40 - 12];
} MatVec;
typedef struct {
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    s32 z0;
    s32 z1;
    s32 z2;
    u8 pad[0x10];
} HitBasisInfo;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad[0x3D];
} ColorBuf;
typedef struct {
    u8 pad0[4];
    Vec3f pos;
    Vec3f vel;
} WeaponHitImpact;
typedef struct {
    u8 pad0[8];
    u16 dmg;
    u8 padA[0xE];
    F5_PTR_CELL(WeaponHitImpact) impact;
} WeaponHitMsg;
typedef struct {
    u8 pad0[4];
    Vec3f pos;
    Vec3f normal;
} CraftDmgImpact;
typedef struct {
    u8 pad0[0x18];
    F5_PTR_CELL(CraftDmgImpact) impact;
} CraftDmgMsg;
typedef struct {
    Vec3f pos;
    Vec3f up;
    Vec3f right;
    Vec3f vel;
    u8 pad30[0x40 - 0x30];
} CraftDmgBasis;
typedef struct {
    Vec3f scale;
    u8 padC[0x40 - 0xC];
} CraftDmgScale;
typedef struct {
    f32 x, y, z, w;
} Quat;
typedef struct {
    Quat q;
    u8 pad[0x30];
} PaddedQuat;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    u8 pad24[0xC];
} WakeTransform;
typedef struct {
    u8 pad0[0x50];
    f32 radius;
} SubData;
typedef struct {
    F5_PTR_CELL(SubData) info;
    u8 pad4[0x20];
    u8 mtx[0x34];
    s32 geom;
    u32 render_flags;
    u8 pad60[0x38];
} WakeMeshInst;
typedef struct {
    WakeTransform left_xform;     /* 0x000 .. 0x030 */
    WakeTransform right_xform;     /* 0x030 .. 0x060 */
    WakeMeshInst m0;        /* 0x060 .. 0x0F8 */
    WakeMeshInst m1;        /* 0x0F8 .. 0x190 */
    Vec3f scale;        /* 0x190 .. 0x19C */
    Vec3f scaleVel;     /* 0x19C .. 0x1A8 */
    u8 r;               /* 0x1A8 */
    u8 g;               /* 0x1A9 */
    u8 b;               /* 0x1AA */
    u8 a;               /* 0x1AB */
    f32 cull_radius;         /* 0x1AC */
    f32 rate;           /* 0x1B0 */
    f32 timer;          /* 0x1B4 */
    u8 mode;            /* 0x1B8 */
    u8 pad1B9[3];
} DualFxObj;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(DualFxObj) obj;
    u8 pad8[0xC];
    s32 id;
} DualFxTask;
typedef union {
    struct {
        F5_PTR_CELL(WakeTransform) src;
        F5_PTR_CELL(Vec3f) offset;
        F5_PTR_CELL(u8) color;
        u8 padC[4];
        f32 spread;
        f32 width;
        f32 roll;
        f32 pitch;
        f32 yaw;
        f32 rate;
        u8 pad28[0xC];
        f32 ground_follow;
        u8 mode;
    } init;
    struct {
        f32 dt;
    } upd;
} DualFxArg2;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec3s16Pad;
typedef struct {
    u8 pad0[0x18];
    Vec3s16Pad offsets[32];
} RippleGroup;
typedef struct {
    s16 phase;
    s16 speed;
    s16 pad4;
    s16 pad6;
} RippleSlot;
typedef struct {
    RippleGroup groups[4];
    RippleSlot slots[4][32];
    Vec3s16Pad verts_a[32];
    Vec3s16Pad verts_b[32];
    s16 count_a;
    s16 count_b;
    u8 padA64[0xB60 - 0xA64];
} RippleTable;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 u;
    u8 v;
} BurstDirVert;
typedef struct {
    BurstDirVert elems[256];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s16 scale_a;
    s16 scale_b;
} BurstDirTable;
typedef struct 
{
  s32 w[12];
} PoseWords;
typedef struct 
{
    u8 pad0[0x18];
    u16 dust_tex_ids[2];
    u16 smoke_tex_id;
    u16 spark_tex_id;
    u16 glow_tex_id;
} ParticleTexTable;
typedef union 
{
    s32 i;
    F5_PTR_CELL(void) p;
    u8 raw[4];
} MoveWordArg;
typedef struct 
{
    F5_PTR_CELL(void) next;
    u8 pad4[8];
    F5_PTR_CELL(void) xform_ptr;
    F5_PTR_CELL(void) render_node;
    u8 mtx[0x30];
    u8 node_hdr[8];
    MoveWordArg render_flags;
    u8 pad50[0x14];
    F5_PTR_CELL(void) desc_ptr;
    MoveWordArg verts;
    u8 pad6C[0x1C];
    MoveWordArg desc_flags;
    u16 tex_id;
    u16 alpha;
    f32 size_x;
    f32 size_y;
    ColorRGBA color;
    F5_PTR_CELL(void) colors;
    F5_PTR_CELL(void) scales;
    s16 color_count;
    s16 scale_count;
    f32 radius;
    f32 cull_radius;
    u8 padB0[0x38];
    union 
    {
        PoseWords raw;
        struct 
        {
            Vec3f pos;
            u8 padF4[0x18];
            Vec3f vel;
        } s;
    } pose;
    f32 base_scale;
    f32 size_base;
    f32 size_range;
    f32 gravity;
    f32 t;
    f32 t_rate;
    f32 cull_scale;
    u8 pad134[4];
    u8 burst_flags;
    u8 pad139[3];
} SparkBurstData;
typedef struct 
{
    u8 pad0[4];
    F5_PTR_CELL(SparkBurstData) obj;
    u8 pad8[0xC];
    s32 id;
} SparkBurstActor;
typedef struct 
{
    union 
    {
        PoseWords raw;
        struct 
        {
            f32 dt;
            u8 pad4[0x10];
            F5_PTR_CELL(void) render_list;
        } s;
    } u;
    F5_PTR_CELL(ColorRGBA) color;
    f32 scale;
    f32 size_start;
    f32 size_end;
    f32 gravity;
    f32 duration;
    u16 alpha;
} SparkBurstArg;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    u8 pad[0x40];
} Mat40;
typedef struct {
    F5_PTR_CELL(Mat3x4) basis;
    s32 owner_id;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    f32 size;
    f32 life;
    f32 scale_x;
    f32 scale_z;
    f32 scale_y;
    s32 ring_count;
    f32 speed;
    f32 off_x;
    f32 off_y;
    f32 off_z;
} WakeRippleDesc;
typedef struct {
    F5_PTR_CELL(void) desc;
} WakeRippleInitMsg;
typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(void) render_list;
} WakeRippleRenderMsg;
typedef struct WakeRipplePart {
    s32 state;
    u8 pad4[4];
    F5_PTR_CELL(struct WakeRipplePart) next;
    F5_PTR_CELL(void) verts;
    F5_PTR_CELL(void) verts_a;
    F5_PTR_CELL(void) verts_b;
    u8 pad18[0x118 - 0x18];
} WakeRipplePart;
typedef struct {
    s32 mode_flags;
    u16 tex_id;
    s16 count;
    f32 size_x;
    f32 size_y;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    F5_PTR_CELL(s32) palette;
    F5_PTR_CELL(u8) scales;
    s16 pal_len;
    s16 slot_id;
    f32 cull_radius;
    f32 radius;
    F5_PTR_CELL(WakeRipplePart) parts;
    f32 dt_scaled;
    s16 off_x;
    s16 off_y;
    s16 off_z;
    u8 pad36[0x60 - 0x36];
} WakeRippleEmitter;
typedef struct {
    F5_PTR_CELL(void) next;
    u8 pad4[8];
    F5_PTR_CELL(void) xform_ptr;
    F5_PTR_CELL(void) render_node;
    Mat3x4 mtx;
    s32 node_hdr;
    s32 node_pad;
    s32 render_flags;
    u8 pad50[0x14];
    F5_PTR_CELL(void) desc_ptr;
    u8 pad68[0x20];
    WakeRippleEmitter desc;
    Mat3x4 basis;
    WakeRipplePart parts[4];
    RippleSlot part_verts[4][32];
    Vec3f scale;
    f32 speed;
    f32 timeout;
    u8 fade_ticks;
    u8 ring_count;
    u8 pad98E[2];
    s32 owner_id;
    Vec3f local_x;
    Vec3f local_y;
    Vec3f local_z;
    u8 pad9B8[0x9C4 - 0x9B8];
} WakeRippleData;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(WakeRippleData) data;
    F5_PTR_CELL(Mat3x4) pose_ptr;
    u8 padC[8];
    s32 id;
} WakeRippleActor;
typedef struct {
    u8 pad0[0x1C];
    u16 ripple_tex_id;
} RippleTexTable;
typedef struct {
    u8 pad0[0x28];
    F5_PTR_CELL(void) list_targetable;
} EntityTypeListsW;
typedef struct {
    u8 pad0[0x24];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
} WakeRippleOwner;
typedef struct {
    u8 pad0[0x3C];
    f32 scale;
} ModelInfo;
typedef struct {
    F5_PTR_CELL(ModelInfo) info;
    u8 pad4[0xA];
    u16 room_idx;
    u8 pad10[0x14];
    u8 mtx[0x40];
} ModelInst;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    F5_PTR_CELL(ModelInst) model;
    Vec3f spin_axis;
    f32 spin_speed;
    s32 bounce_timer;
    f32 restitution;
    f32 gravity;
    f32 drag;
    f32 life;
    f32 scale;
} ScrapDebrisData;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(ScrapDebrisData) obj;
    F5_PTR_CELL(ScrapDebrisData) pose_ptr;
    u8 padC[8];
    s32 id;
} ScrapDebrisActor;
typedef union {
    struct {
        F5_PTR_CELL(Vec3f) pos;
        F5_PTR_CELL(Vec3f) vel;
        u8 pad8[8];
        f32 size;
        u16 room_idx;
    } init;
    struct {
        f32 dt;
    } upd;
} ScrapDebrisArg;
typedef struct {
    F5_PTR_CELL(Vec3f) pos;
    f32 start_size;
    f32 end_size;
    f32 speed;
    f32 grow;
    f32 scale_x;
    f32 scale_y;
    f32 fade_rate;
    f32 fade_start;
    s32 owner_id;
} SpawnCfg0;
typedef struct {
    s16 id;
    u8 vol;
    u8 pri;
    f32 dist;
    f32 falloff;
} SoundCfg;
typedef struct {
    f32 delay;          /* 0x00 */
    f32 timer;          /* 0x04 */
    f32 subTimer;       /* 0x08 */
    u32 type;           /* 0x0C */
    Vec3f pos;          /* 0x10 .. 0x1C */
    Vec3f dir;          /* 0x1C .. 0x28 */
    Vec3f axis;         /* 0x28 .. 0x34 */
    Transform30 xform;  /* 0x34 .. 0x64 */
} DelayFxObj;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(DelayFxObj) obj;
    u8 pad8[0xC];
    s32 id;
} DelayFxTask;
typedef union {
    struct {
        f32 delay;
        u32 type;
        F5_PTR_CELL(Vec3f) pos;
        F5_PTR_CELL(Vec3f) dir;
        F5_PTR_CELL(Vec3f) axis;
        F5_PTR_CELL(Transform30) xform;
    } init;
    struct {
        f32 dt;
    } upd;
} DelayFxArg2;
typedef struct {
    u8 pad0[0xC];
    Vec3f fwd;
    Vec3f up;
} CamObj;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} Vec3Pad;
typedef struct {
    f32 x, y, z, w;
    u8 pad[0x30];
} QuatPad;
typedef struct {
    F5_PTR_CELL(Vec3f) pos;
    F5_PTR_CELL(Vec3f) vel;
    f32 trail_life;
    s32 trail_rate;
    f32 size;
    u16 room_idx;
    u8 pad16[0x40 - 0x16];
} DebrisDesc;
typedef struct {
    s16 id;
    u8 vol;
    u8 pri;
    f32 dist;
    f32 falloff;
    u8 padC[0x40 - 0xC];
} SfxDesc;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    u8 pad30[0x10];
} XformPad;
typedef struct {
    u8 pad[0x40];
} SprayScratch64;
typedef struct {
    f32 delay;
    s32 mode;
    F5_PTR_CELL(Vec3f) pos;
    F5_PTR_CELL(Vec3f) dir;
    F5_PTR_CELL(Vec3f) extra;
    F5_PTR_CELL(void) user_data;
    u8 pad18[0x40 - 0x18];
} SpawnDesc;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} CamData;
typedef struct {
    F5_PTR_CELL(char) name;
} ObjNameWrap;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(CamData) xform;
    F5_PTR_CELL(ObjNameWrap) name_ptr;
} ObjData;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad[0x34];
} PaddedVec40;
typedef struct {
    s16 a;
    s16 b;
} Pair16;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec3s;
typedef struct {
    Pair16 scales[64];
    Vec3s verts_a[32];
    Vec3s verts_b[32];
    s16 active_count;
} CloudPuffPool;
typedef struct {
    Pair16 scales[64];
    Vec3s verts_a[32];
    Vec3s verts_b[32];
    u16 active_count;
} CloudPuffPoolB;
typedef struct {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} ChunkPt;
typedef struct {
    s16 phase;
    u16 speed;
    s32 pad4;
} ItemSlot;
typedef struct Chunk {
    s32 state;
    s32 pad4;
    F5_PTR_CELL(struct Chunk) next;
    F5_PTR_CELL(ItemSlot) items;
    F5_PTR_CELL(Vec3s) verts_a;
    F5_PTR_CELL(Vec3s) verts_b;
    ChunkPt pts[32]; /* 0x18 .. 0x118 */
} Chunk;
typedef union {
    s16 s;
    u8 raw[2];
} HalfAs0;
typedef union {
    F5_PTR_CELL(void) p;
    u8 raw[4];
} PtrAs0;
typedef struct {
    s32 mode_flags;
    u16 tex_id;
    HalfAs0 count;
    f32 size_x;
    f32 size_y;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    F5_PTR_CELL(void) palette;
    F5_PTR_CELL(Pair16) scales;
    s16 pal_len;
    s16 slot_count;
    f32 cull_radius;
    f32 radius;
    F5_PTR_CELL(Chunk) chunks;
    f32 dt; /* 0xB4 */
    u8 pad30[0x18];
    s16 spread_x;
    s16 spread_y;
    s16 spread_z;
    s16 pad4E;
    s16 min_x;
    s16 min_y;
    s16 min_z;
    u8 pad56[0xA];
} CloudAttr;
typedef struct {
    F5_PTR_CELL(void) next;
    u8 pad4[8];
    F5_PTR_CELL(void) xform_ptr;
    F5_PTR_CELL(void) render_node;
    u8 mtx[0x30];
    u8 node_hdr[8];
    s32 render_flags;
    u8 pad50[0x14];
    PtrAs0 attr_ptr;
    u8 pad68[0x20];
    CloudAttr attr;             /* 0x88 .. 0xE8 */
    Vec3f pos;                  /* 0xE8 .. 0xF4 */
    Vec3f fwd;                  /* 0xF4 .. 0x100 */
    Vec3f up;                   /* 0x100 .. 0x10C */
    u8 pad10C[0xC];
    Chunk chunks[0x60];         /* 0x118 .. 0x6A18 */
    union {
        ItemSlot items[0x60][32];      /* 0x6A18 .. 0xCA18 */
        struct {
            u16 pad0;
            struct {
                u16 speed;
                u8 pad2[6];
            } d[0x60 * 32 - 1];
        } off2;
    } u_items;
    f32 scale_xz;
    f32 scale_y;
    s32 owner_id;
    u8 fade_ticks;
    u8 padCA25[3];
} CloudObj;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(CloudObj) obj;
    F5_PTR_CELL(Vec3f) pose_ptr;
    u8 padC[8];
    s32 id;
} CloudTask;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 owner_id;
    f32 y_off;
    f32 scale_xz;
    f32 scale_y;
} CloudInitArg;
typedef struct {
    f32 dt;
    u8 pad4[0x10];
    F5_PTR_CELL(void) render_list;
} CloudUpdArg;
typedef struct {
    s32 time;
    s32 sfx_idx;
    f32 duration;
    u8 pan_start;
    u8 pan_end;
    u8 surround_start;
    u8 surround_end;
    u8 volume;
    u8 doppler;
} FireworkShowEvent;
typedef struct {
    f32 time;
    F5_PTR_CELL(FireworkShowEvent) event;
    s32 sfx_handle;
    f32 pan;
    f32 surround;
} FireworkSlot;
typedef struct {
    u16 sfx_id;
    u8 priority;
    u8 pad3[9];
} WeaponSfxEntry;
typedef struct {
    f32 time;
    u8 tex_idx;
    u8 pad5[3];
} FireworkStage;
typedef struct {
    F5_PTR_CELL(u8) tex;
    s32 spawn_timer;
    f32 spawn_interval;
    u8 active;
    u8 padD[3];
    FireworkStage entries[15];
    f32 elapsed;
} FireworkStateInit;
typedef struct {
    f32 time;
    u8 pad4[0x10];
} FireworkSlotInit;
typedef union
{
    u32 w;
    F5_PTR_CELL(void) p;
    u16 h[2];
} FireworkWordArg;
typedef struct 
{
    u8 pad0[0x8];
    s32 flags;
    u32 padC[5];
    F5_PTR_CELL(void) desc;
    FireworkWordArg moveword_arg;
    u8 pad28[0x1C];
} HobNodeLite;
typedef struct 
{
    F5_PTR_CELL(void) next;
    u8 pad4[8];
    F5_PTR_CELL(void) xform_ptr;
    F5_PTR_CELL(void) render_node;
    u8 mtx[0x30];
    HobNodeLite node;
    s32 desc_flags;
    u16 tex_id;
    s16 alpha;
    f32 size_x;
    f32 size_y;
    ColorRGBA color;
    F5_PTR_CELL(void) colors;
    F5_PTR_CELL(void) scales;
    s16 color_count;
    s16 scale_count;
    f32 radius;
    f32 cull_radius;
    u8 padB0[0x38];
    union 
    {
        PoseWords raw;
        struct 
        {
            Vec3f pos;
            u8 padF4[0x18];
            Vec3f vel;
        } s;
    } pose;
    Vec3f scale;
    Vec3f accel;
    f32 t;
    f32 t_rate;
    f32 cull_scale;
    F5_PTR_CELL(ColorRGBA) palette;
} FireworkData;
typedef struct 
{
    u8 pad0[4];
    F5_PTR_CELL(FireworkData) obj;
    u8 pad8[0xC];
    s32 id;
} FireworkActor;
typedef union 
{
    struct 
    {
        F5_PTR_CELL(PoseWords) mat;
        s32 tex;
        Vec3f scale;
        f32 duration;
        f32 radius;
        f32 size;
        s32 accel_ptr;
        F5_PTR_CELL(ColorRGBA) palette;
    } init;
    struct 
    {
        f32 dt;
        u8 pad4[0x10];
        F5_PTR_CELL(void) render_list;
    } upd;
} FireworkArg;
typedef struct {
    Vec3f v;
    u8 padC[0x40 - 0xC];
} Vec3f64;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    u8 pad10[0x40 - 0x10];
} Quat64;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} Pose48;
typedef struct {
    Pose48 pose;
    u8 pad30[0x40 - 0x30];
} Pose64;
typedef struct {
    f32 dt;
    F5_PTR_CELL(Pose48) pose;
} UpdateArg;
typedef struct {
    u8 pad[0x100];
} FireworkTex;
typedef struct {
    F5_PTR_CELL(Pose48) pose;
    F5_PTR_CELL(FireworkTex) tex;
    Vec3f scale;
    f32 duration;
    f32 radius;
    f32 size;
    F5_PTR_CELL(Vec3f) axis;
    F5_PTR_CELL(FireworkTex) palette;
    u8 pad[0x40 - 0x28];
} TaskArg;
typedef struct {
    f32 time;
    u8 stage;
    u8 pad5[3];
} StageEntry;
typedef struct {
    F5_PTR_CELL(FireworkTex) texBase;
    f32 spawnTimer;
    f32 spawnInterval;
    u8 active;
    u8 padD[3];
    StageEntry entries[15];
    f32 elapsed;
} FireworkStateUpd;
typedef struct {
    f32 time;
    s32 sfx_idx;
    f32 duration;
    u8 pan_start;
    u8 pan_end;
    u8 surround_start;
    u8 surround_end;
    u8 volume;
    u8 doppler;
    u8 pad12[2];
} FireworkShowEventB;
typedef struct {
    f32 time;
    F5_PTR_CELL(FireworkShowEventB) event;
    s32 sfx_handle;
    f32 pan;
    f32 surround;
} FireworkSlotB;
typedef struct {
    u8 pad0[4];
    f32 scale_y;
} SprayScale;
typedef struct {
    F5_PTR_CELL(SprayScale) scale_ptr;
    F5_PTR_CELL(void) pos_ptr;
    u8 pad8[0xC - 8];
    f32 color_a;
    f32 color_b;
    u8 pad14[0x18 - 0x14];
    f32 rate;
    s32 owner_id;
    s16 on_water;
    u8 pad22[0x40 - 0x22];
} SpraySpawnArgActor;
typedef struct {
    F5_PTR_CELL(Vec3f) scale_ptr;
    F5_PTR_CELL(Vec3f) pos_ptr;
    u8 pad8[0xC - 8];
    f32 color_a;
    f32 color_b;
    u8 pad14[0x18 - 0x14];
    f32 rate;
    s32 owner_id;
    s16 on_water;
    u8 pad22[0x40 - 0x22];
} SpraySpawnArgSplash;
typedef struct DistTarget {
    f32 x;
    f32 y;
    f32 z;
} DistTarget;
typedef struct DistCamera {
    f32 x;
    f32 y;
    f32 z;
} DistCamera;
typedef struct {
    f32 dt;
    f32 size;
    s32 owner_id;
    u8 pad[0x40 - 0xC];
} SparkArcSpawnArg;
typedef struct {
    u8 r, g, b, a;
} Color4;
typedef struct {
    Color4 color;
    u8 pad[0x3C];
} GroundShockArg;
typedef struct {
    F5_PTR_CELL(void) pos_ptr;
    f32 start_size;
    f32 end_size;
    f32 speed;
    f32 grow;
    f32 scale_x;
    f32 scale_y;
    f32 fade_rate;
    f32 fade_start;
    s32 owner_id;
    u8 pad[0x40 - 0x28];
} GlowPulseSpawnArg;
typedef struct {
    F5_PTR_CELL(void) pos_ptr;
    f32 start_size;
    f32 end_size;
    f32 speed;
    f32 grow;
    f32 scale_x;
    f32 scale_y;
    f32 fade_rate;
    f32 fade_start;
    s32 owner_id;
    u8 pad[0x40 - 0x28];
} GlowPulseSpawnArgB;
typedef struct {
    s32 flags;
    Vec3f pos;
    Vec3f vel;
} PredictTarget;
typedef struct {
    u8 pad[0x40];
} ScratchWorldBuf;
typedef struct {
    u8 pad0[0x24];
    f32 vel[3];
} WakeOwner;
typedef struct {
    F5_PTR_CELL(WakeOwner) owner;
    s32 pad4;
    F5_PTR_CELL(void) color_ramp;
    s32 color_blend;
    f32 width;
    f32 speed;
    f32 len_a;
    f32 len_b;
    f32 drift;
    f32 inv_rate;
    f32 alpha;
    f32 fade;
    s32 owner_id;
    f32 timer;
    u8 active;
    u8 pad39[0x40 - 0x39];
} WakeSpawnArg;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
} DustTrailOwner;
typedef struct {
    f32 cull_radius;
    Vec3f pos;
    f32 init_vel_x;
    f32 init_vel_y;
    f32 init_vel_z;
    f32 vel_var;
    f32 emit_fwd_x;
    f32 emit_fwd_y;
    f32 emit_fwd_z;
    f32 emit_right_x;
    f32 emit_right_y;
    f32 emit_right_z;
    f32 spawn_radius;
    s16 spread_yaw;
    s16 spread_pitch;
    f32 emit_rate;
    f32 emit_rate_var;
    f32 emit_rate_decay;
    f32 life_base;
    f32 life_var;
    f32 drag;
    f32 vel_damp;
    f32 bounce;
    s32 actor_handler;
    F5_PTR_CELL(void) tex_table;
    F5_PTR_CELL(void) color_table;
    u8 tex_count;
    u8 color_count;
    u8 pad6E[2];
    f32 start_scale;
    f32 end_scale;
    s16 max_particles;
    u8 pad7A[2];
    u32 render_flags_cfg;
    s16 flags;
    u8 pad82[0xC0 - 0x82];
} DustEmitterDesc;
typedef struct {
    F5_PTR_CELL(Vec3f) owner;
    s32 pad4;
    F5_PTR_CELL(void) color_ramp;
    F5_PTR_CELL(void) color_blend;
    f32 width;
    f32 speed;
    f32 len_a;
    f32 len_b;
    f32 drift;
    f32 inv_rate;
    f32 alpha;
    f32 fade;
    s32 owner_id;
    f32 timer;
    u8 active;
    u8 pad39[7];
} WakeSpawnArgAlt;
typedef struct {
    Transform30 mat;
    F5_PTR_CELL(void) color;
    f32 scale;
    f32 size_start;
    f32 size_end;
    f32 gravity;
    f32 duration;
    s16 alpha;
    u16 tex_mode;
    u8 pad4C[0x80 - 0x4C];
} SparkBurstSpawnArg;
typedef struct {
    Mat3x4 mat;
    F5_PTR_CELL(void) color;
    f32 scale;
    f32 size_start;
    f32 size_end;
    f32 gravity;
    f32 duration;
    s16 alpha;
    u16 tex_mode;
    u8 pad4C[0x80 - 0x4C];
} SparkBurstSpawnArgMtx;
typedef struct {
    F5_PTR_CELL(void) basis;
    s16 owner_id;
    u8 pad[0x40 - 6];
} WakeRippleSpawnArg;
typedef struct {
    Vec3f pos;
    u8 padC[0x40 - 0xC];
} PaddedPosA;
typedef struct {
    Vec3f pos;
    u8 padC[0x40 - 0xC];
} PaddedPosB;
typedef struct {
    u8 pad0[0xE];
    u16 room_idx;
} GroundFollowModel;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} GroundFollowPos;
typedef struct {
    u8 pad0[0x8];
    F5_PTR_CELL(GroundFollowPos) pos;
    F5_PTR_CELL(GroundFollowModel) model;
} GroundFollowActor;
typedef struct {
    u8 pad0[0xE];
    u16 room_idx;
} GroundFollowModelB;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} GroundFollowPosB;
typedef struct {
    u8 pad0[0x8];
    F5_PTR_CELL(GroundFollowPosB) pos;
    F5_PTR_CELL(GroundFollowModelB) model;
} GroundFollowActorB;
typedef struct {
    u16 val;
    u8 pad[0x40 - 2];
} GroundFollowPad;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;
typedef struct {
    Vec3 pos;
    s32 owner_id;
    f32 y_off;
    f32 scale_xz;
    f32 scale_y;
    u8 pad[0x40 - 0x1C];
} CloudPuffSpawnArg;
typedef struct {
    u8 pad0[0x300];
    u16 active_count;
} CloudPuffPoolCount;
typedef struct {
    F5_PTR_CELL(void) tex_base;
    u8 pad[8];
    s8 active;
} FireworkStateFree;
typedef struct {
    F5_PTR_CELL(void) pose;
    F5_PTR_CELL(void) tex;
    Vec3 scale;
    f32 duration;
    f32 radius;
    f32 size;
    F5_PTR_CELL(void) axis;
    F5_PTR_CELL(void) palette;
    u8 pad[0x40 - 0x28];
} FireworkSpawnArg;

extern SprayTimer g_spray_timer_b;
extern SprayTimer g_spray_timer_c;
extern f32 g_target_fps;
extern u8 g_water_fx_ready;
extern u8 g_current_level_id;
extern s32 g_water_spray_tex_ids;
extern s32 g_water_spray_variants;
extern s32 g_water_spray_model;
extern s32 g_wake_model;
extern char k_str_wtrspray[];
extern u8 g_is_indoor_sector_level;
extern u8 g_explo_texmat_ids[];
extern u8 g_has_heightmap_terrain;
extern f32 g_frame_dt;
extern s32 g_player_actor_id;
extern s32 g_dust_ramp_primary;
extern u16 g_ion_exp2_texmat_ids[];
extern s32 k_hit_spark_color_ramp;
extern s32 g_quad_particle_palettes;
extern ColorRGBA k_water_spray_red_rgba;
extern s32 g_script_fx_actor_id;
extern s32 g_entity_list_units;
extern s32 g_actor_free_top;
extern u8 g_is_low_ram_4mb;
extern s32 k_cloud_color_ramp;
extern s32 g_fx_rand_seed;
extern WeaponSfxEntry k_weapon_sfx_table[];
extern f32 k_firework_palette_times[];
extern s32 g_firework_event_idx;
extern f32 k_firework_pitches[];
extern f32 k_firework_yaws[];
extern FireworkShowEventB k_firework_show_events[];
extern Color4 k_water_spray_cyan_rgba;
extern u8 k_wake_color_ramp[];
extern u8 g_dust_ramp_blend[];

extern void hob_model_load(const char *, s32, s32, s32, s32, s32, s32);
extern s32 hob_model_find_simple(const char *);
extern void tex_load_pack(const char *, const char *, void *, s32, s32);
extern void sfx_model_clone_variants(void *, const char *, void *, s32);
extern f32 math_asinf(f32);
extern f32 sinf(f32);
extern MeshInst *hob_inst_create_cloned_mesh(char *);
extern void hob_inst_tint_vertex_colors(MeshInst *, ColorRGBA *);
extern void hob_inst_update_mesh_flags(MeshInst *, s32, s32, s32, s32, s32);
extern void actor_destroy(s32);
extern void particle_emitter_add_force_field(s32, void *);
extern void smoke_puff_spawn(void *, f32, void *, f32);
extern s32 shadow_spawn_scorch_decal(f32, f32, f32, f32, u16, f32);
extern void mtx3_orthonormalize_up(void *);
extern void smoke_column_spawn_pair(s32, f32, s32, s32, s32);
extern void mtx_inverse_3x3(Mat4f *, Mat4f *);
extern void node_pending_pair_clear(void *);
extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern f32 __cosf(f32);
extern void ion_spark_spawn(void *, f32, void *);
extern void hob_inst_create_simple(s32, WakeMeshInst *);
extern void hob_inst_set_rgba_clamped(WakeMeshInst *, u8 *);
extern void mem_zero_dcache(void *, s32);
extern void *heap_alloc(s32, s32);
extern void c_memcpy(void *, void *, s32);
extern void mtx34_transform_point(Mat40 *, void *, Vec3f *);
extern void mtx34_rotate_vec3(Mat40 *, void *, Vec3f *);
extern s32 smoke_column_spawn(Transform30 *, f32, Vec3f *, Vec3f *, f32, void *, s32);
extern s32 string_compare_strlen_bound(const char *, const char *);
extern s32 actor_list_iter_begin(s32, s32 *);
extern s32 actor_list_iter_next(s32 *);
extern void obj_texture_instance_coldtbl_register(void *);
extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
extern s32 sndFXStartEx(u16, u8, u8, s32);
extern s32 sndFXCheck(s32);
extern void sndFXPanning(s32, u8);
extern void sndFXSurroundPanning(s32, u8);
extern void sndFXDoppler(s32, s32);
extern void sndFXVolume(s32, u8);
extern u8 *res_load_by_name(char *, s32);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern void quat_from_unit_axis_angle(Quat64 *, Vec3f *, f32);
extern void pose_rotate_axis_angle(Pose48 *, Vec3f *, f32, s32);
extern void sound_play_3d_weapon_sfx(Pose48 *, s32);
extern void random_cone_dir_offset(Vec3f *, Vec3f *, f32, s32, s32, s32, s32);
extern void actor_send_msg(s32, s32, s32);
void burst_dir_table_init(void);
s32 cloud_puff_pool_init(void);
f32 fx_rand_float(void);
s32 fx_rand_int(void);
f32 fx_dist_to_camera(DistTarget *target);
void spark_arc_spawn_tmp(s32 actor_id, void *out_local, f32 radius_scale);
f32 ground_follow_height(GroundFollowActor *actor, GroundFollowPos *query_pos, s32 include_water);
void firework_spawn(void *pose, f32 duration, Vec3 *scale, void *axis, f32 radius, void *palette);

extern f32 g_water_spray_count;
extern u8 g_spray_timer_a[];
extern u8 g_wake_variants[];
extern void *hob_inst_create(void *, void *);
extern void hob_inst_destroy(void *);
extern s32 hob_inst_submit_visible(void *, void *, s32, f32, s32);
extern u32 actor_list_add(u32, void *);
extern void *actor_get_pose(s32);
extern void pose_to_mtx34_vec_scale(void *, void *, void *);
extern f32 terrain_get_height_raw(f32, f32, void *);
extern s32 shockwave_spawn_oriented(void *, void *, s32, f32, f32, f32);
extern s32 g_entity_type_lists[];
extern s32 particle_emitter_create(s32);
extern void particle_emitter_attach_actor(s32, s32, void *, f32);
extern F5_PTR_CELL(void) g_particle_tex_table;
extern F5Ptr32 g_particle_palettes;
extern f32 terrain_get_height_with_water(f32, f32, void *);
extern void explosion_spawn(void *, f32, s32, f32, s32);
extern void debris_chunk_spawn(void *, void *, f32, f32, f32, s32);
extern s32 actor_create(s32, s32, s32, u8);
extern LocalPosActor *actor_get_entry(s32);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern s32 hob_sphere_frustum_cull(void *, void *, f32);
extern u8 g_entity_list_targetable[];
extern void *camera_get_active(s32);
extern void quat_multiply(void *, void *, void *);
extern f32 vec3_length(void *);
extern f32 vec3_normalize(void *);
extern void drive_trig_pair_step(void *, void *, f32);
extern void quat_rotate_vector(void *, void *, void *);
extern void basis_orthonormalize(F5_RET_ABI(void *, s32));
extern void smoke_column_spawn_burst(void *, f32, void *, f32, void *, s32);
extern void ion_flash_spawn(void *, f32, f32, void *);
extern ColorRGBA k_spray_color_ramp[];
extern F5_PTR_CELL(void) g_wake_ripple_table;
extern F5_PTR_CELL(void) g_burst_dir_table;
extern s32 pose_rotate_by_quat(s32, s32, s32);
extern s32 sound_play_3d_oneshot(s32, void *);
extern void shockwave_spawn(s32, void *, void *, void *, f32, f32, f32, f32);
extern F5_PTR_CELL(u8) g_cloud_puff_pool;
extern u8 g_firework_slots[];
extern void heap_free(void *);
extern u32 g_firework_state[];
extern f32 world_get_ground_height(void *, u16, void *);
extern s32 sector_coll_slide_move(u16, void *, void *, void *, f32, void *, s32);

void water_fx_assets_init(void) {

    g_water_spray_count = 0;
    ((SprayTimer *)g_spray_timer_a)->active = 0;
    ((SprayTimer *)g_spray_timer_a)->interval = g_target_fps * 2.0f;
    ((SprayTimer *)g_spray_timer_a)->count = 0;
    ((SprayTimer *)g_spray_timer_a)->timer = 0;
    g_spray_timer_b.active = 0;
    g_spray_timer_b.count = 0;
    g_spray_timer_b.timer = 0;
    g_spray_timer_b.interval = g_target_fps * 1.5f;
    g_spray_timer_c.active = 0;
    g_spray_timer_c.count = 0;
    g_spray_timer_c.timer = 0;
    g_spray_timer_c.interval = g_target_fps * 0.5f;
    burst_dir_table_init();
    hob_model_load("genrc/wtrspr", 0, 0, 0, 0, 0, 0);
    g_water_spray_model = hob_model_find_simple("wtrspray");
    tex_load_pack("genrc/wtrspr_ANM", "waterspray", &g_water_spray_tex_ids, 0, 0);
    sfx_model_clone_variants(&g_water_spray_variants, "wtrspray", &g_water_spray_tex_ids, 6);
    g_wake_model = hob_model_find_simple("wake");
    sfx_model_clone_variants(((s32 *)g_wake_variants), "wake", &g_water_spray_tex_ids, 6);
    g_water_fx_ready = 1;
    if (g_current_level_id == LEVEL_ESCAPE_FROM_THEED || g_current_level_id == LEVEL_BATTLE_FOR_NABOO_THEED) {
        cloud_puff_pool_init();
    }
}

s32 actor_water_spray_handler(SprayTask *actor_obj, u16 msg_id, SprayArg2 *event_data) {

    PaddedVec3f shock_pos;
    PaddedVec3f draw_scale;
    SprayObj *spray = F5_PTR_GET(actor_obj->obj, SprayObj);

    switch (msg_id) {
        case ACTOR_MSG_INIT: {
            f32 maxS;
            u8 type;
            Vec3f *sc = F5_PTR_GET(event_data->init.scale, Vec3f);
            spray->parentId = event_data->init.parentId;
            spray->scale = *sc;
            maxS = (spray->scale.y < spray->scale.x) ? spray->scale.x : spray->scale.y;
            if (maxS < spray->scale.z) {
                maxS = spray->scale.z;
            }
            type = event_data->init.type;
            spray->type = type;
            switch (type) {
                case WATER_SPRAY_ATTACHED: {
                    f32 r1, r2;
                    F5_PTR_SET(spray->mesh, MeshInst, hob_inst_create(k_str_wtrspray, 0));
                    hob_inst_update_mesh_flags(F5_PTR_GET(spray->mesh, MeshInst), 0, 0x09010000, 0, 0, 0);
                    spray->xform = *(Transform30 *)actor_get_pose(spray->parentId);
                    spray->xform.pos.y = terrain_get_height_raw(spray->xform.pos.x, spray->xform.pos.z, 0);
                    spray->xform.vel.x = spray->xform.vel.y = spray->xform.vel.z = 0.0f;
                    spray->radius = F5_PTR_GET(F5_PTR_GET(spray->mesh, MeshInst)->data, MeshData)->radius * maxS;
                    r1 = fx_rand_float();
                    spray->base_y = spray->scale.y;
                    spray->wave_a = fabsf(2.0f * (r1 - 0.5f));
                    r2 = fx_rand_float();
                    spray->flag69 = 1;
                    spray->intensity = 1.0f;
                    spray->wave_b = fabsf(2.0f * (r2 - 0.5f));
                    break;
                }
                case WATER_SPRAY_RING:
                case WATER_SPRAY_WAVE:
                case WATER_SPRAY_TINTED:
                    F5_PTR_SET(spray->mesh, MeshInst, hob_inst_create_cloned_mesh(k_str_wtrspray));
                    hob_inst_update_mesh_flags(F5_PTR_GET(spray->mesh, MeshInst), 0, 0x09010000, 0, 0, 0);
                    spray->xform.pos = *F5_PTR_GET(event_data->init.pos, Vec3f);
                    spray->xform.fwd.x = 0.0f;
                    spray->xform.fwd.y = 0.0f;
                    spray->xform.fwd.z = 1.0f;
                    spray->xform.up.x = 0.0f;
                    spray->xform.up.y = 1.0f;
                    spray->xform.up.z = 0.0f;
                    spray->xform.vel.x = spray->xform.vel.y = spray->xform.vel.z = 0.0f;
                    spray->extra_height = event_data->init.extra_height;
                    spray->rate = event_data->init.rate;
                    spray->timer = 0.0f;
                    if (spray->type == WATER_SPRAY_TINTED) {
                        spray->col = *F5_PTR_GET(event_data->init.col, ColorRGBA);
                    } else {
                        spray->col.r = 0xFF;
                        spray->col.g = 0xFF;
                        spray->col.b = 0xFF;
                        spray->col.a = 0xFF;
                    }
                    hob_inst_tint_vertex_colors(F5_PTR_GET(spray->mesh, MeshInst), &spray->col);
                    spray->radius = F5_PTR_GET(F5_PTR_GET(spray->mesh, MeshInst)->data, MeshData)->radius * maxS;
                    if (spray->type == WATER_SPRAY_WAVE || spray->type == WATER_SPRAY_TINTED) {
                        spray->wave_b = event_data->init.amplitude;
                        spray->wave_a = math_asinf(spray->scale.y / spray->wave_b);
                        spray->flag69 = 0;
                        spray->base_y = PI_F - spray->wave_a;
                        spray->intensity = spray->scale.x + spray->extra_height;
                    }
                    break;
            }
            actor_list_add(g_entity_type_lists[10], actor_obj);
            break;
        }
        case ACTOR_MSG_FREE:
            if (F5_PTR_GET(spray->mesh, MeshInst) != NULL) {
                switch (spray->type) {
                    case WATER_SPRAY_ATTACHED:
                        hob_inst_destroy(F5_PTR_GET(spray->mesh, MeshInst));
                        break;
                    case WATER_SPRAY_RING:
                    case WATER_SPRAY_WAVE:
                    case WATER_SPRAY_TINTED:
                        hob_inst_destroy(F5_PTR_GET(spray->mesh, MeshInst));
                        break;
                }
            }
            break;
        case ACTOR_MSG_UPDATE: {
            f32 dt = event_data->upd.dt;
            switch (spray->type) {
                case WATER_SPRAY_ATTACHED:
                    if (actor_get_pose(spray->parentId) != NULL) {
                        spray->xform = *(Transform30 *)actor_get_pose(spray->parentId);
                        spray->xform.fwd.x = 0.0f;
                        spray->xform.fwd.y = 0.0f;
                        spray->xform.fwd.z = 1.0f;
                        spray->xform.up.x = 0.0f;
                        spray->xform.up.y = 1.0f;
                        spray->xform.up.z = 0.0f;
                        spray->xform.pos.y = terrain_get_height_raw(spray->xform.pos.x, spray->xform.pos.z, 0);
                        spray->flag69 = 0;
                        spray->intensity -= 2.0f * dt;
                        if (spray->intensity <= 0.0f) {
                            spray->intensity = 0.0f;
                        }
                        {
                            f32 one = 1.0f;
                            spray->wave_a += dt;
                            if (spray->wave_a >= one) {
                                spray->wave_a -= one;
                            }
                            spray->wave_b += dt * 1.6f;
                            if (spray->wave_b >= one) {
                                spray->wave_b -= one;
                            }
                            {
                                f32 a = sinf(2.0f * (spray->wave_a * PI_F));
                                f32 b = sinf(2.0f * (spray->wave_b * PI_F));
                                spray->scale.y = spray->base_y + (((a + 1.0f) * 0.5f) * (2.0f * ((b + 1.0f) * 0.5f)));
                            }
                            if (spray->scale.y <= 0.0f) {
                                spray->scale.y = 0.0001f;
                                one = dt;
                            }
                        }
                    } else {
                        actor_destroy(actor_obj->id);
                        return 1;
                    }
                    break;
                case WATER_SPRAY_RING:
                case WATER_SPRAY_WAVE:
                case WATER_SPRAY_TINTED:
                    spray->timer += spray->rate * dt;
                    if (spray->timer < 1.0f) {
                        f32 ds = spray->extra_height * spray->rate * dt;
                        spray->scale.x += ds;
                        spray->scale.z += ds;
                        spray->col.a = (u32)(255.0f - (spray->timer * 255.0f));
                        hob_inst_tint_vertex_colors(F5_PTR_GET(spray->mesh, MeshInst), &spray->col);
                        if (spray->type == WATER_SPRAY_WAVE || spray->type == WATER_SPRAY_TINTED) {
                            spray->wave_a += spray->base_y * spray->rate * dt;
                            spray->scale.y = sinf(spray->wave_a) * spray->wave_b;
                            if (spray->scale.y <= 0.0f) {
                                spray->scale.y = 0.01f;
                            }
                        }
                        if (spray->type == WATER_SPRAY_WAVE) {
                            if (spray->flag69 == 0) {
                                if (spray->timer > 0.4f) {
                                    spray->flag69 = 1;
                                    shock_pos.v.x = spray->xform.pos.x;
                                    shock_pos.v.y = spray->xform.pos.y - 0.05f;
                                    shock_pos.v.z = spray->xform.pos.z;
                                    shockwave_spawn_oriented(&shock_pos.v, 0, 0, 0.01f, spray->intensity * 0.6f, (1.0f / spray->rate) * 2.2f);
                                }
                            }
                        }
                    } else {
                        actor_destroy(actor_obj->id);
                        return 1;
                    }
                    break;
            }
            break;
        }
        case ACTOR_MSG_DRAW: {
            s32 type = spray->type;
            if (type == WATER_SPRAY_ATTACHED) {
                draw_scale.v.x = spray->scale.x;
                draw_scale.v.y = spray->scale.y * spray->intensity;
                draw_scale.v.z = spray->scale.z;
                if (spray->intensity > 0.0f) {
                    pose_to_mtx34_vec_scale(F5_PTR_GET(spray->mesh, MeshInst)->mtx, &spray->xform, &draw_scale.v);
                    hob_inst_submit_visible(event_data, F5_PTR_GET(spray->mesh, MeshInst), &spray->xform, spray->radius, 3);
                }
                return 1;
            }
            if (type >= 0) {
                if (type < 4) {
                    pose_to_mtx34_vec_scale(F5_PTR_GET(spray->mesh, MeshInst)->mtx, &spray->xform, &spray->scale);
                    hob_inst_submit_visible(event_data, F5_PTR_GET(spray->mesh, MeshInst), &spray->xform, spray->radius, 3);
                }
            }
            break;
        }
        default:
            return 1;
    }
    return 1;
}

s32 dust_cloud_emitter_spawn(Vec3f *origin, s32 owner_id, f32 radius_scale, f32 size, f32 rise_speed, f32 duration) {

    ParticleDesc init_data;
    f32 start_scale;
    f32 end_scale;
    s32 emitter_handle;

    start_scale = size / 90.0f;
    if (g_is_indoor_sector_level != 0) {
        start_scale *= 0.25f;
    }
    end_scale = size / 70.0f;
    if (g_is_indoor_sector_level != 0) {
        end_scale *= 0.25f;
    }

    init_data.cull_radius = g_target_fps * 5.0f;
    init_data.pos = *origin;
    init_data.init_vel_x = 0.0f;
    init_data.init_vel_y = -rise_speed * g_target_fps;
    init_data.init_vel_z = 0.0f;
    init_data.vel_var = 0.0f;
    init_data.emit_fwd_x = 0.0f;
    init_data.emit_fwd_y = 0.0f;
    init_data.emit_fwd_z = 1.0f;
    init_data.emit_right_x = 1.0f;
    init_data.emit_right_y = 0.0f;
    init_data.emit_right_z = 0.0f;
    init_data.spawn_radius = radius_scale * 0.1f;
    init_data.spread_yaw = 0;
    init_data.spread_pitch = 0;
    init_data.emit_rate = radius_scale * 4.0f;
    init_data.emit_rate_var = 0.0f;
    init_data.emit_rate_decay = radius_scale * 0.5f;
    init_data.life_base = init_data.spawn_radius / rise_speed;
    init_data.life_var = 0.0f;
    init_data.drag = 0.8f;
    init_data.vel_damp = 1.0f;
    init_data.bounce = 0.0f;
    F5_PTR_SET(init_data.tex_table, void, F5_PTR_GET(g_particle_tex_table, ParticleTexTable)->dust_tex_ids);
    init_data.tex_count = 2;
    F5_PTR_SET(init_data.color_table, void, F5_PTR(void, g_particle_palettes));
    init_data.color_count = 0x10;
    init_data.start_scale = start_scale;
    init_data.end_scale = end_scale;
    init_data.max_particles = (u16)(init_data.emit_rate * duration);
    init_data.render_flags_cfg = 0x09000000;
    init_data.flags = 3;
    emitter_handle = particle_emitter_create(&init_data);
    if (owner_id != INVALID_IDX_U16) {
        particle_emitter_attach_actor(emitter_handle, owner_id, NULL, 0);
    }
    return emitter_handle;
}

s32 ground_dust_burst_spawn(Vec3f *origin, f32 size, f32 rise_speed) {

    ParticleDesc init_data;
    f32 end_scale;
    f32 start_scale;
    s32 emitter_handle;

    size = size * (fx_dist_to_camera((DistTarget *)origin) / 45.0f);
    start_scale = size * 0.5f;
    if (g_is_indoor_sector_level != 0) {
        start_scale *= 0.25f;
    }
    end_scale = (size * 3.0f) * 0.5f;
    if (g_is_indoor_sector_level != 0) {
        end_scale *= 0.25f;
    }

    init_data.init_vel_x = 0.0f;
    init_data.init_vel_z = 0.0f;
    init_data.vel_var = 0.0f;
    init_data.emit_fwd_x = 0.0f;
    init_data.emit_fwd_y = 0.0f;
    init_data.emit_right_y = 0.0f;
    init_data.emit_right_z = 0.0f;
    init_data.spread_yaw = 30;
    init_data.spread_pitch = 30;
    init_data.emit_rate_var = 0.0f;
    init_data.emit_rate_decay = 0.0f;
    init_data.life_base = 0.5f;
    init_data.life_var = 0.0f;
    init_data.bounce = 0.0f;
    init_data.tex_count = 1;
    init_data.pos = *origin;
    init_data.cull_radius = g_target_fps * 5.0f;
    init_data.emit_fwd_z = 1.0f;
    init_data.emit_right_x = 1.0f;
    init_data.emit_rate = 60.0f;
    init_data.drag = 0.05f;
    {
        u16 *tex_ptr = &F5_PTR_GET(g_particle_tex_table, ParticleTexTable)->smoke_tex_id;
        u8 *pal_ptr = F5_PTR(u8, g_particle_palettes) + 0x80;
        init_data.init_vel_y = (-rise_speed) * g_target_fps;
        init_data.vel_damp = 1.0f;
        init_data.spawn_radius = g_target_fps * 0.025f;
        F5_PTR_SET(init_data.tex_table, void, tex_ptr);
        F5_PTR_SET(init_data.color_table, void, pal_ptr);
    }
    init_data.color_count = 0x10;
    init_data.start_scale = start_scale;
    init_data.end_scale = end_scale;
    if (end_scale < 2.0f) {
        init_data.max_particles = 20;
    } else {
        init_data.max_particles = 5;
    }
    init_data.render_flags_cfg = 0x09000000;
    init_data.flags = 3;
    emitter_handle = particle_emitter_create(&init_data);
    particle_emitter_add_force_field(emitter_handle, g_spray_timer_a);
    return emitter_handle;
}

s32 smoke_trail_emitter_spawn(Vec3f *origin, s32 owner_id, f32 radius_scale, f32 size, f32 rise_speed, f32 duration) {

    EmitterDesc init_data;
    f32 start_scale;
    f32 end_scale;
    s32 id;

    if (owner_id == INVALID_IDX_U16) {
        return 0xFFFF;
    }
    if (rise_speed == 0.0f) {
        rise_speed = 1.0f;
    }
    init_data.init_vel_x = 0.0f;
    init_data.init_vel_y = -rise_speed;
    init_data.init_vel_z = 0.0f;
    init_data.vel_var = 0.0f;
    init_data.emit_fwd_x = 0.0f;
    init_data.emit_fwd_y = 0.0f;
    init_data.emit_right_y = 0.0f;
    init_data.emit_right_z = 0.0f;
    init_data.emit_rate_var = 0.0f;
    init_data.emit_rate_decay = 0.0f;
    init_data.life_var = 0.0f;
    init_data.bounce = 0.0f;
    init_data.spread_yaw = 0;
    init_data.spread_pitch = 0;
    F5_PTR_SET(init_data.tex_table, void, g_explo_texmat_ids);
    init_data.tex_count = 0x14;
    init_data.anim_fps = 0x1400;
    F5_PTR_SET(init_data.color_table, void, NULL);
    init_data.color_count = 0;
    init_data.cull_radius = 5.0f;
    init_data.pos = *origin;
    {
        f32 spawn_rad = radius_scale * 0.1f;
        f32 emit_rate = radius_scale * 4.0f;
        init_data.emit_fwd_z = 1.0f;
        init_data.emit_right_x = 1.0f;
        init_data.spawn_radius = spawn_rad;
        init_data.drag = 0.8f;
        init_data.vel_damp = 1.0f;
        init_data.emit_rate = emit_rate;
        init_data.life_base = spawn_rad / rise_speed;
        start_scale = size / 70.0f;
        if (g_is_indoor_sector_level != 0) {
            start_scale *= 0.25f;
        }
        init_data.start_scale = start_scale;
        end_scale = size / 50.0f;
        if (g_is_indoor_sector_level != 0) {
            end_scale *= 0.25f;
        }
        init_data.end_scale = end_scale;
        init_data.max_particles = (u16)(emit_rate * duration);
    }
    init_data.render_flags_cfg = 0x09000000;
    init_data.flags = 0xB;
    id = particle_emitter_create(&init_data);
    if (owner_id != INVALID_IDX_U16) {
        particle_emitter_attach_actor(id, owner_id, 0, 0);
    }
    return id;
}

s32 weapon_impact_fx_spawn(Vec3f *impact_pos, Vec3f *impact_dir, s32 shooter_id, s32 unused_arg, u16 room_idx, s32 smoke_xform) {

    HitInfo hit_info;
    f32 debris_vel[16];
    MatInfo surface_basis;
    PaddedVec3f water_pos;
    SpawnArg spawn_def;
    f32 y;
    s16 surface_kind;

    if ((g_is_indoor_sector_level + g_has_heightmap_terrain) == 0) {
        return 3;
    }

    surface_kind = 2;
    if (g_has_heightmap_terrain != 0) {
        y = terrain_get_height_with_water(impact_pos->x, impact_pos->z, &hit_info);
        surface_kind = (hit_info.surface_type == SURFACE_WATER);
    }

    if (surface_kind == 0) {
        explosion_spawn(impact_pos, 0.02f, 0, 0.0f, -1);
        smoke_puff_spawn(impact_pos, 0.01f, &g_dust_ramp_primary, 0.0f);
        if (shooter_id == g_player_actor_id) {
            if ((g_water_spray_count + 0.1f) < g_frame_dt) {
                g_water_spray_count = g_frame_dt;
                shadow_spawn_scorch_decal(impact_pos->x, impact_pos->z, 1.5f, 1.5f, 3, 0.5f);
            }
            surface_kind = fx_rand_int() % 100;
            if (surface_kind < 4) {
                debris_vel[0] = -impact_dir->z;
                debris_vel[1] = -5.0f - (fx_rand_float() * 8.0f);
                debris_vel[2] = -impact_dir->x;
                debris_chunk_spawn(impact_pos, debris_vel, 20.0f, 1.5f, 0.7f, room_idx);
            } else if (surface_kind < 0xE) {
                dust_cloud_emitter_spawn((Vec3f *)impact_pos, 0xFFFF, 2.5f, 3.0f, 2.0f, 0.5f);
            }
        }
        return 0;
    }

    if (surface_kind == 1) {
        water_pos.v.x = hit_info.x;
        water_pos.v.y = y;
        water_pos.v.z = hit_info.z;
        ground_dust_burst_spawn((Vec3f *)&water_pos.v, 0.01f, 0.6f);
        surface_basis.pos = water_pos.v;
        surface_basis.hit_flag = 0;
        surface_basis.hit_mat = 0;
        surface_basis.hit_dist = 1.0f;
        surface_basis.dir = *impact_dir;
        mtx3_orthonormalize_up(&surface_basis);
        surface_basis.hit_normal.x = surface_basis.hit_normal.y = surface_basis.hit_normal.z = 0.0f;
        water_pos.v.y -= 0.2f;
        {
            SpawnArg *arg = &spawn_def;
            f32 base_xz = 0.5f;
            f32 rate_val = 10.0f;
            if (g_water_fx_ready != 0) {
                f32 rate_b = 2.5f;
                f32 extra_h = 3.5f;
                arg->scale.scale_x = base_xz;
                arg->scale.scale_z = base_xz;
                arg->owner_id = 0xFFFF;
                arg->on_water = surface_kind;
                F5_PTR_SET(arg->pos_ptr, Vec3f, &water_pos.v);
                arg->scale.scale_y = rate_val;
                F5_PTR_SET(arg->scale_ptr, SubArg, &arg->scale);
                arg->rate = rate_val;
                arg->color_b = rate_b;
                arg->color_a = extra_h;
                actor_create(&actor_water_spray_handler, arg, 1, 0xF);
            }
        }
        return 1;
    }

    smoke_column_spawn_pair(smoke_xform, 1.0f, 0, 0, room_idx);
    return 2;
}

static __inline__ f32 col_len(f32 a, f32 b, f32 c) {
    return sqrtf(a * a + b * b + c * c);
}

void actor_local_to_world_pos(s32 actor_id, Vec3f *out_extents, Vec3f *out_center) {

    Mat4f inv_mtx;
    Mat4f actor_mtx;
    PaddedVec3f world_min;
    PaddedVec3f world_max;
    LocalPosModel *model = F5_PTR_GET(actor_get_entry(actor_id)->model, LocalPosModel);
    LocalPosGeom *geom = F5_PTR_GET(model->geom, LocalPosGeom);
    f32 *rot_mtx = &model->rot[0][0];
    Vec3f *bbox_min = &geom->bbox_min;
    Vec3f *bbox_max = &geom->bbox_max;

    mtx34_transform_point((Mat40 *)rot_mtx, bbox_min, (Vec3f *)&world_min.v);
    mtx34_transform_point((Mat40 *)rot_mtx, bbox_max, (Vec3f *)&world_max.v);

    out_extents->x = (bbox_max->x - bbox_min->x) * col_len(rot_mtx[0], rot_mtx[3], rot_mtx[6]);
    out_extents->y = (bbox_max->y - bbox_min->y) * col_len(rot_mtx[1], rot_mtx[4], rot_mtx[7]);
    out_extents->z = (bbox_max->z - bbox_min->z) * col_len(rot_mtx[2], rot_mtx[5], rot_mtx[8]);

    if (out_center != NULL) {
        out_center->x = world_min.v.x + (world_max.v.x - world_min.v.x) * 0.5f;
        out_center->y = world_min.v.y + (world_max.v.y - world_min.v.y) * 0.5f;
        out_center->z = world_min.v.z + (world_max.v.z - world_min.v.z) * 0.5f;
        pose_to_mtx34_scaled(&actor_mtx, actor_get_pose(actor_id), 1.0f);
        mtx_inverse_3x3(&inv_mtx, &actor_mtx);
        mtx34_transform_point((Mat40 *)&inv_mtx, out_center, (Vec3f *)out_center);
    }
}

s32 actor_spark_arc_handler(SparkArcActor *actor_obj, u16 msg_id, SparkArcArg *event_data) {

    f32 owner_mtx[16];
    SparkArcData *spark;
    void *node_hdr;

    spark = F5_PTR_GET(actor_obj->obj, SparkArcData);
    switch (msg_id) {
        case ACTOR_MSG_INIT: {
            f32 init_size;
            f32 end_size;
            f32 size_eps;
            f32 init_age;
            f32 anim_frame;
            f32 alpha_val;
            s32 rand_bits;
            F5_PTR_SET(actor_obj->obj, SparkArcData, (SparkArcData *)heap_alloc(0xEC, 0));
            spark = F5_PTR_GET(actor_obj->obj, SparkArcData);
            node_hdr = &spark->node_hdr;
            spark->node_c = 0;
            spark->node_b = 0;
            spark->node_a = 0;
            F5_PTR_SET(spark->xform_ptr, void, &spark->render_node);
            F5_PTR_SET(spark->render_node, void, node_hdr);
            spark->node_hdr = 0;
            spark->node_pad = 0;
            spark->render_flags = SPARK_RENDER_FLAGS_INIT;
            spark->draw_group = 0;
            spark->sort_key = 0;
            F5_PTR_SET(spark->sprite_ptr, void, &spark->size_x);
            spark->sprite_pad = 0;
            spark->rot_z = 0;
            spark->rot_y = 0;
            spark->rot_x = 0;
            spark->sprite_flags = SPARK_SPRITE_FLAGS_INIT;
            rand_bits = fx_rand_int();
            spark->b = 0xFF;
            spark->g = 0xFF;
            spark->r = 0xFF;
            spark->a = 0xFF;
            spark->alpha_f = 255.0f;
            spark->sprite_flags |= (rand_bits & SPARK_SPRITE_RAND_ORIENT_MASK);
            spark->base_size = event_data->size;
            init_size = (fabsf(2.0f * (fx_rand_float() - 0.5f) * 0.25f) + 0.625f) * spark->base_size;
            end_size = 2.0f * init_size;
            size_eps = init_size + 0.0001f;
            spark->tex_id = g_ion_exp2_texmat_ids[0];
            spark->cur_size = init_size;
            spark->size_y = size_eps;
            spark->size_x = size_eps;
            spark->size_delta = end_size - init_size;
            node_pending_pair_clear(node_hdr);
            spark->pos_x = -100.0f;
            spark->pos_y = -100.0f;
            spark->pos_z = -100.0f;
            init_age = fabsf(2.0f * (fx_rand_float() - 0.5f) * 0.4f);
            anim_frame = init_age * 16.0f;
            alpha_val = 255.0f - (2.0f * (init_age * 255.0f));
            spark->owner_id = event_data->owner_id;
            spark->age = init_age;
            spark->anim_frame = anim_frame;
            spark->alpha_f = alpha_val;
            spark->life = event_data->dt;
            actor_list_add(((s32 *)g_entity_list_targetable)[0], actor_obj);
            spark_arc_spawn_tmp(spark->owner_id, spark->local_offset, spark->life);
            return 1;
        }
        case ACTOR_MSG_FREE:
            return 1;
        case ACTOR_MSG_UPDATE:
            if (actor_get_entry(spark->owner_id) != 0) {
                f32 age = spark->age + event_data->dt;
                f32 alpha_val;
                spark->anim_frame = age * 16.0f;
                alpha_val = 255.0f - (2.0f * (age * 255.0f));
                spark->age = age;
                spark->alpha_f = alpha_val;
                spark->cur_size += 2.0f * (spark->size_delta * event_data->dt);
                spark->size_y = spark->base_size;
                spark->size_x = spark->base_size;
                if (age <= 0.5f) {
                    spark->a = (u8)(u32)alpha_val;
                } else {
                    f32 next_size;
                    spark->alpha_f = 255.0f;
                    spark->age = 0.0f;
                    spark->anim_frame = 0.0f;
                    spark_arc_spawn_tmp(spark->owner_id, spark->local_offset, spark->life);
                    next_size = (fabsf(2.0f * (fx_rand_float() - 0.5f) * 0.25f) + 0.625f) * spark->base_size;
                    spark->cur_size = next_size;
                    spark->size_y = next_size;
                    spark->size_x = next_size;
                    spark->size_delta = (2.0f * next_size) - next_size;
                }
                pose_to_mtx34_scaled(owner_mtx, actor_get_pose(spark->owner_id), 1.0f);
                mtx34_transform_point((Mat40 *)owner_mtx, spark->local_offset, (Vec3f *)spark);
            } else {
                actor_destroy(actor_obj->id);
            }
            return 1;
        case ACTOR_MSG_DRAW:
            cast_walk_rec_init_triple(spark->mtx, spark->pos_x, spark->pos_y, spark->pos_z);
            spark->tex_id = g_ion_exp2_texmat_ids[(s32)spark->anim_frame % 8];
            hob_sphere_frustum_cull(event_data, spark, 1.0f);
            return 1;
        default:
            return 1;
    }
}

static const Vec3f sUpVec = { 0.0f, 1.0f, 0.0f };

void fx_random_dir_toward_camera(Vec3f *out_scaled, Vec3f *out_dir, f32 magnitude, s32 angle_span_deg, s32 angle_min_deg, u8 use_up_cone) {

    Quat40 q_rot;
    Quat40 q_yaw;
    Quat40 q_roll;
    PaddedVec3f right_vec;
    PaddedVec3f up_vec;
    PaddedVec3f ortho_up;
    CamBasisA *cam = camera_get_active(0);

    if (use_up_cone == 0) {
        if (angle_span_deg == 0) {
            quat_from_unit_axis_angle((Quat64 *)&q_rot, (Vec3f *)&cam->up, (f32)angle_min_deg);
        } else {
            quat_from_unit_axis_angle((Quat64 *)&q_yaw, (Vec3f *)&cam->up, (f32)(angle_min_deg + (fx_rand_int() % angle_span_deg)));
            quat_from_unit_axis_angle((Quat64 *)&q_roll, (Vec3f *)&cam->fwd, (f32)fx_rand_int());
            quat_multiply(&q_roll, &q_yaw, &q_rot);
        }
        quat_rotate_vector(&q_rot, &cam->fwd, out_dir);
    } else if (angle_span_deg == 0) {
        f32 len;

        up_vec.v = sUpVec;
        vec3_cross((Vec3f *)&right_vec.v, (Vec3f *)&cam->up, (Vec3f *)&cam->fwd);
        vec3_cross((Vec3f *)&ortho_up.v, (Vec3f *)&up_vec.v, (Vec3f *)&cam->fwd);
        len = vec3_length(&ortho_up.v);
        if (len > 0.00001f) {
            ortho_up.v.x /= len;
            ortho_up.v.y /= len;
            ortho_up.v.z /= len;
            vec3_cross((Vec3f *)&up_vec.v, (Vec3f *)&cam->fwd, (Vec3f *)&ortho_up.v);
            vec3_normalize(&up_vec.v);
            quat_from_unit_axis_angle((Quat64 *)&q_rot, (Vec3f *)&cam->fwd, -math_asinf(three_component_dot_product((Vec3f *)&right_vec.v, (Vec3f *)&up_vec.v)) * RAD2DEG_F);
            quat_rotate_vector(&q_rot, &cam->up, &ortho_up.v);
        }
        vec3_cross((Vec3f *)&right_vec.v, (Vec3f *)&ortho_up.v, (Vec3f *)&cam->fwd);
        if (vec3_length(&right_vec.v) > 0.00001f) {
            drive_trig_pair_step(&q_rot, &right_vec.v, (f32)angle_min_deg);
            quat_rotate_vector(&q_rot, &ortho_up.v, out_dir);
        }
    } else {
        quat_from_unit_axis_angle((Quat64 *)&q_yaw, (Vec3f *)&cam->fwd, (f32)(angle_min_deg + (fx_rand_int() % angle_span_deg)));
        quat_from_unit_axis_angle((Quat64 *)&q_roll, (Vec3f *)&cam->up, (f32)fx_rand_int());
        quat_multiply(&q_roll, &q_yaw, &q_rot);
        quat_rotate_vector(&q_rot, &cam->up, out_dir);
    }
    if (out_scaled != NULL) {
        out_scaled->x = out_dir->x * magnitude;
        out_scaled->y = out_dir->y * magnitude;
        out_scaled->z = out_dir->z * magnitude;
    }
}

const u32 k_ro_water_spray_cyan_rgba[1] = { 0xE7FAFFFFU };

s32 actor_glow_pulse_handler(GlowPulseActor *actor_obj, u16 msg_id, GlowPulseArg *event_data) {

    PaddedVec3f to_cam;
    GlowPulseData *glow;

    glow = F5_PTR_GET(actor_obj->obj, GlowPulseData);
    switch (msg_id) {
        case ACTOR_MSG_INIT: {
            GlowPulseInit *init = (GlowPulseInit *)event_data;
            glow->r = 0xFF;
            glow->g = 0xFF;
            glow->b = 0xFF;
            glow->a = 0xFF;
            glow->rot_b = 0;
            glow->rot_a = 0;
            glow->sprite_flags = 0x300;
            glow->start_size = init->start_size;
            glow->grow = init->grow;
            glow->tex_id = F5_PTR_GET(g_particle_tex_table, ParticleTexTable)->glow_tex_id;
            glow->pos = *F5_PTR_GET(init->pos, Vec3f);
            glow->t = 0.0f;
            glow->speed = init->speed;
            glow->size_range = init->end_size - init->start_size;
            glow->fade_rate = init->fade_rate;
            glow->scale_x = init->scale_x;
            glow->scale_y = init->scale_y;
            glow->fade_start = init->fade_start;
            if (glow->fade_start >= 1.0f) {
                glow->fade_start = 2.0f;
            }
            actor_list_add((*(s32 *)g_entity_list_targetable), actor_obj);
            return 1;
        }
        case ACTOR_MSG_FREE:
            return 1;
        case ACTOR_MSG_UPDATE: {
            f32 dt = event_data->upd.dt;
            glow->t += glow->speed * dt;
            if (glow->t < 1.0f) {
                f32 delta = (1.0f - __cosf(glow->t * PI_F * 0.5f)) * glow->size_range;
                f32 grow = glow->grow;
                f32 start_size = glow->start_size;
                glow->cur_x = (start_size + (delta * (grow * 3.0f))) * glow->scale_x;
                glow->cur_y = (start_size + (delta * (grow * 0.25f))) * glow->scale_y;
                glow->size_x = glow->cur_x;
                if (glow->size_x < 0.001f) {
                    glow->size_x = 0.001f;
                }
                glow->size_y = glow->cur_y;
                if (glow->size_y < 0.001f) {
                    glow->size_y = 0.001f;
                }
                if (glow->t > glow->fade_start) {
                    glow->a = 255 - (u32)(((glow->t - glow->fade_start) / (1.0f - glow->fade_start)) * 255.0f);
                }
                if (glow->fade_rate > 0.0f) {
                    Vec3f *cam = F5_PTR_GET(event_data->upd.cam, Vec3f);
                    f32 rate;
                    to_cam.v.x = cam->x - glow->pos.x;
                    to_cam.v.y = cam->y - glow->pos.y;
                    to_cam.v.z = cam->z - glow->pos.z;
                    rate = glow->fade_rate;
                    glow->pos.x += to_cam.v.x * rate * dt;
                    glow->pos.y += to_cam.v.y * rate * dt;
                    glow->pos.z += to_cam.v.z * rate * dt;
                }
            } else {
                actor_destroy(actor_obj->id);
            }
            return 1;
        }
        case ACTOR_MSG_DRAW:
            if (hob_sphere_frustum_cull(event_data, &glow->pos, (glow->cur_y < glow->cur_x) ? glow->cur_x : glow->cur_y) != 0) {
                Vec3f *cam = F5_PTR_GET(event_data->upd.cam, Vec3f);
                glow->sx = (s16)(s32)((glow->pos.x - cam->x) * 256.0f);
                glow->sy = (s16)(s32)((glow->pos.y - cam->y) * 256.0f);
                glow->sz = (s16)(s32)((glow->pos.z - cam->z) * 256.0f);
                F5_PTR_SET(glow->render_next, void, F5_PTR_GET(event_data->upd.render_list, void));
                F5_PTR_SET(event_data->upd.render_list, void, glow);
            }
            return 1;
        default:
            return 1;
    }
}

void spark_arc_spawn(s32 actor_id, Vec3f *out_world, Vec3f *out_local, f32 radius_scale) {

    PaddedVec3f extents;
    PaddedVec3f local_pt;
    PaddedVec3f center;
    Mat4f actor_mtx;
    CamBasisB *cam = camera_get_active(0);
    CamBasisB *obj = actor_get_pose(actor_id);
    f32 d1, d2, d3;

    extents.v.x = obj->pos.x - cam->pos.x;
    extents.v.y = obj->pos.y - cam->pos.y;
    extents.v.z = obj->pos.z - cam->pos.z;
    d1 = vec3_length(&extents.v);
    if (d1 == 0.0f) {
        *out_world = obj->pos;
        return;
    }
    extents.v.x /= d1;
    extents.v.y /= d1;
    extents.v.z /= d1;
    d1 = three_component_dot_product((Vec3f *)&obj->fwd, (Vec3f *)&extents.v);
    d2 = three_component_dot_product((Vec3f *)&obj->up, (Vec3f *)&extents.v);
    vec3_cross((Vec3f *)&local_pt.v, (Vec3f *)&obj->up, (Vec3f *)&obj->fwd);
    d3 = three_component_dot_product((Vec3f *)&local_pt.v, (Vec3f *)&extents.v);
    actor_local_to_world_pos(actor_id, (Vec3f *)&extents.v, (Vec3f *)&center.v);
    switch ((s16)(fx_rand_int() % 3)) {
    case BOX_FACE_Z:
        local_pt.v.x = 2.0f * (fx_rand_float() - 0.5f) * (extents.v.x * 0.5f * radius_scale);
        local_pt.v.y = 2.0f * (fx_rand_float() - 0.5f) * (extents.v.y * 0.5f * radius_scale);
        if (d1 >= 0.0f) {
            local_pt.v.z = extents.v.z * -0.5f * radius_scale;
        } else {
            local_pt.v.z = extents.v.z * 0.5f * radius_scale;
        }
        break;
    case BOX_FACE_Y:
        local_pt.v.x = 2.0f * (fx_rand_float() - 0.5f) * (extents.v.x * 0.5f * radius_scale);
        if (d2 >= 0.0f) {
            local_pt.v.y = extents.v.y * -0.5f * radius_scale;
        } else {
            local_pt.v.y = extents.v.y * 0.5f * radius_scale;
        }
        local_pt.v.z = 2.0f * (fx_rand_float() - 0.5f) * (extents.v.z * 0.5f * radius_scale);
        break;
    case BOX_FACE_X:
        if (d3 >= 0.0f) {
            local_pt.v.x = extents.v.x * -0.5f * radius_scale;
        } else {
            local_pt.v.x = extents.v.x * 0.5f * radius_scale;
        }
        local_pt.v.y = 2.0f * (fx_rand_float() - 0.5f) * (extents.v.y * 0.5f * radius_scale);
        local_pt.v.z = 2.0f * (fx_rand_float() - 0.5f) * (extents.v.z * 0.5f * radius_scale);
        break;
    }
    local_pt.v.x = center.v.x + local_pt.v.x;
    local_pt.v.y = center.v.y + local_pt.v.y;
    local_pt.v.z = center.v.z + local_pt.v.z;
    if (out_local != NULL) {
        *out_local = local_pt.v;
    }
    pose_to_mtx34_scaled(&actor_mtx, obj, 1.0f);
    mtx34_transform_point((Mat40 *)&actor_mtx, &local_pt.v, (Vec3f *)out_world);
}

void spark_arc_spawn_between(s32 actor_id, Vec3f *out_origin, Vec3f *out_u_edge, Vec3f *out_v_edge, f32 radius_scale) {

    MatVec extents;
    MatVec center;
    MatVec corner;
    MatVec actor_mtx;

    pose_to_mtx34_scaled(&actor_mtx, actor_get_pose(actor_id), 1.0f);
    actor_local_to_world_pos(actor_id, (Vec3f *)&extents, (Vec3f *)&center);
    corner.x = center.x - ((extents.x * 0.5f) * radius_scale);
    corner.y = center.y + ((extents.y * 0.5f) * radius_scale);
    corner.z = center.z - ((extents.z * 0.5f) * radius_scale);
    mtx34_transform_point((Mat40 *)&actor_mtx, &corner, (Vec3f *)out_origin);
    corner.x = center.x + ((extents.x * 0.5f) * radius_scale);
    corner.y = center.y + ((extents.y * 0.5f) * radius_scale);
    corner.z = center.z - ((extents.z * 0.5f) * radius_scale);
    mtx34_transform_point((Mat40 *)&actor_mtx, &corner, (Vec3f *)&corner);
    out_u_edge->x = corner.x - out_origin->x;
    out_u_edge->y = corner.y - out_origin->y;
    out_u_edge->z = corner.z - out_origin->z;
    corner.x = center.x - ((extents.x * 0.5f) * radius_scale);
    corner.y = center.y + ((extents.y * 0.5f) * radius_scale);
    corner.z = center.z + ((extents.z * 0.5f) * radius_scale);
    mtx34_transform_point((Mat40 *)&actor_mtx, &corner, (Vec3f *)&corner);
    out_v_edge->x = corner.x - out_origin->x;
    out_v_edge->y = corner.y - out_origin->y;
    out_v_edge->z = corner.z - out_origin->z;
}

static inline void vec3_sub(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

void weapon_hit_fx_spawn(WeaponHitMsg *hit, s32 hit_style) {

    PaddedVec3f hit_pos;
    HitBasisInfo hit_basis;
    PaddedVec3f burst_scale;
    PaddedVec3f cam_delta;
    ColorBuf flash_color;
    Vec3f *cam;
    f32 dist_scale;
    f32 dist;
    f32 minScale;
    void *pal;

    if (F5_PTR_GET(hit->impact, WeaponHitImpact) == NULL) {
        return;
    }

    {
        WeaponHitImpact *sub = F5_PTR_GET(hit->impact, WeaponHitImpact);
        Vec3f *p = &hit_pos.v;
        f32 s = 0.2f;
        p->x = sub->pos.x + (s * sub->vel.x);
        p->y = sub->pos.y + (s * sub->vel.y);
        p->z = sub->pos.z + (s * sub->vel.z);
    }

    {
        s32 proj_type = hit->dmg;
        if (proj_type >= PROJ_PROTON_BOMB) {
            if (proj_type < PROJ_PROTON_TORPEDO) {
                return;
            }
        }
    }

    cam = camera_get_active(0);
    vec3_sub(&cam_delta.v, &hit_pos.v, cam);
    dist = vec3_length(&cam_delta.v);
    dist_scale = dist;
    if (dist_scale < 16.0f) {
        dist_scale = 1.0f;
    } else {
        dist_scale = dist_scale * 0.0625f;
        if (dist_scale > 6.0f) {
            dist_scale = 6.0f;
        }
    }

    {
        WeaponHitImpact *sub;
        hit_basis.pos = hit_pos.v;
        sub = F5_PTR_GET(hit->impact, WeaponHitImpact);
        hit_basis.dir.x = -sub->vel.x;
        hit_basis.dir.y = -sub->vel.y;
        hit_basis.dir.z = -sub->vel.z;
        hit_basis.up.x = hit_basis.dir.y;
        hit_basis.up.y = hit_basis.dir.z;
        hit_basis.up.z = hit_basis.dir.x;
        if (hit_basis.dir.y != 0.0f) {
            hit_basis.up.x = -hit_basis.dir.y;
        } else if (hit_basis.dir.z != 0.0f) {
            hit_basis.up.y = -hit_basis.dir.z;
        } else if (hit_basis.dir.x != 0.0f) {
            hit_basis.up.z = -hit_basis.dir.x;
        } else {
            hit_basis.up.x = 1.0f;
        }
    }

    hit_basis.z0 = 0;
    hit_basis.z1 = 0;
    hit_basis.z2 = 0;
    burst_scale.v.x = 2.0f * dist_scale;
    burst_scale.v.z = 2.0f * dist_scale;
    burst_scale.v.y = dist_scale * 4.0f;
    basis_orthonormalize(&hit_basis);

    if (hit_style == 0) {
        smoke_column_spawn_burst(&hit_basis, 1.0f, &burst_scale.v, dist_scale, NULL, 0xFFFF);
        explosion_spawn(&hit_basis, dist_scale * 0.015f, 1, 0, -1);
        return;
    }

    if (hit_style != 2) {
        pal = &k_hit_spark_color_ramp;
        flash_color.b = 0xFF;
        flash_color.g = 0xFF;
        flash_color.r = 0xFF;
    } else {
        pal = ((s32 *)k_spray_color_ramp);
        flash_color.r = 0xFF;
        flash_color.g = 0xC8;
        flash_color.b = 0xC8;
    }

    minScale = 0.25f;
    if (g_current_level_id == LEVEL_DISRUPTION_OF_COMM_4) {
        minScale = 1.0f;
    }
    dist = dist / 300.0f;
    if (dist < minScale) {
        dist = minScale;
    }

    hit_basis.pos = F5_PTR_GET(hit->impact, WeaponHitImpact)->pos;
    ion_flash_spawn(&hit_basis, dist * 0.02f, dist * 0.04f, &flash_color);
    ion_spark_spawn(&hit_basis, dist * 0.005f, &flash_color);
    burst_scale.v.x = dist * 8.0f;
    burst_scale.v.y = dist * 16.0f;
    burst_scale.v.z = dist * 8.0f;
    smoke_column_spawn_burst(&hit_basis, 1.0f, &burst_scale.v, dist_scale, pal, 0xFFFF);
}

static __inline__ void vec_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void craft_damage_fx_spawn(CraftDmgMsg *hit) {

    CraftDmgBasis dmg_basis;
    CraftDmgScale burst_scale;
    CraftDmgImpact *impact = F5_PTR_GET(hit->impact, CraftDmgImpact);

    if (impact != NULL) {
        dmg_basis.pos = impact->pos;
        dmg_basis.up.x = -impact->normal.x;
        dmg_basis.up.y = -impact->normal.y;
        dmg_basis.up.z = -impact->normal.z;
        dmg_basis.right.x = dmg_basis.up.y;
        dmg_basis.right.y = dmg_basis.up.z;
        dmg_basis.right.z = dmg_basis.up.x;
        if (dmg_basis.up.y != 0.0f) {
            dmg_basis.right.x = -dmg_basis.up.y;
        } else if (dmg_basis.up.z != 0.0f) {
            dmg_basis.right.y = -dmg_basis.up.z;
        } else if (dmg_basis.up.x != 0.0f) {
            dmg_basis.right.z = -dmg_basis.up.x;
        } else {
            dmg_basis.right.x = 1.0f;
        }
        vec_set(&burst_scale.scale, 1.0f, 2.0f, 1.0f);
        dmg_basis.vel.x = 0.0f;
        dmg_basis.vel.y = 0.0f;
        dmg_basis.vel.z = 0.0f;
        basis_orthonormalize(&dmg_basis);
        smoke_column_spawn_burst(&dmg_basis, 1.0f, &burst_scale, 2.0f, 0, 0xFFFF);
        explosion_spawn(&dmg_basis, 0.008f, 1, 0, -1);
    }
}

static inline void vec3_add(Vec3f *dst, Vec3f *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static inline s32 clamp_idx(s32 x) {
    if (x < 5) {
        return x;
    }
    return 5;
}

s32 actor_craft_wake_handler(DualFxTask *actor_obj, u16 msg_id, DualFxArg2 *event_data) {

    PaddedVec3f cross;
    PaddedQuat quat;
    PaddedQuat quat_2;
    PaddedQuat quat_3;
    DualFxObj *wake = F5_PTR_GET(actor_obj->obj, DualFxObj);

    switch (msg_id) {
        case ACTOR_MSG_INIT: {
            Vec3f *off;
            WakeTransform *src;
            wake = (DualFxObj *)heap_alloc(0x1BC, 0);
            F5_PTR_SET(actor_obj->obj, DualFxObj, wake);
            hob_inst_create_simple(g_wake_model, &wake->m0);
            wake->m0.render_flags = (wake->m0.render_flags & WAKE_RENDER_MODE_CLEAR_MASK) | WAKE_RENDER_FLAGS_WATER;
            hob_inst_create_simple(g_wake_model, &wake->m1);
            src = F5_PTR_GET(event_data->init.src, WakeTransform);
            wake->m1.render_flags = (wake->m1.render_flags & WAKE_RENDER_MODE_CLEAR_MASK) | WAKE_RENDER_FLAGS_WATER;

            wake->left_xform = *src;
            off = F5_PTR_GET(event_data->init.offset, Vec3f);
            if (off != NULL) {
                vec3_add(&wake->left_xform.pos, off);
            }
            vec3_cross((Vec3f *)&cross.v, (Vec3f *)&wake->left_xform.up, (Vec3f *)&wake->left_xform.fwd);
            wake->left_xform.pos.x -= cross.v.x * event_data->init.spread;
            wake->left_xform.pos.y -= cross.v.y * event_data->init.spread;
            wake->left_xform.pos.z -= cross.v.z * event_data->init.spread;
            quat_from_unit_axis_angle((Quat64 *)&quat.q, (Vec3f *)&cross.v, event_data->init.yaw);
            quat_from_unit_axis_angle((Quat64 *)&quat_2.q, (Vec3f *)&wake->left_xform.fwd, -event_data->init.pitch);
            quat_multiply(&quat_2.q, &quat.q, &quat_3.q);
            quat_2.q = quat_3.q;
            quat_from_unit_axis_angle((Quat64 *)&quat_3.q, (Vec3f *)&wake->left_xform.up, -event_data->init.roll);
            quat_multiply(&quat_3.q, &quat_2.q, &quat.q);
            quat_rotate_vector(&quat.q, &wake->left_xform.fwd, &wake->left_xform.fwd);
            quat_rotate_vector(&quat.q, &wake->left_xform.up, &wake->left_xform.up);
            if (event_data->init.ground_follow != 0.0f) {
                wake->left_xform.pos.y += (ground_follow_height((GroundFollowActor *)actor_obj, (GroundFollowPos *)&wake->left_xform, 1) - wake->left_xform.pos.y) * event_data->init.ground_follow;
            }

            wake->right_xform = *F5_PTR_GET(event_data->init.src, WakeTransform);
            off = F5_PTR_GET(event_data->init.offset, Vec3f);
            if (off != NULL) {
                vec3_add(&wake->right_xform.pos, off);
            }
            wake->right_xform.pos.x += cross.v.x * event_data->init.spread;
            wake->right_xform.pos.y += cross.v.y * event_data->init.spread;
            wake->right_xform.pos.z += cross.v.z * event_data->init.spread;
            quat_from_unit_axis_angle((Quat64 *)&quat.q, (Vec3f *)&cross.v, event_data->init.yaw);
            quat_from_unit_axis_angle((Quat64 *)&quat_2.q, (Vec3f *)&wake->right_xform.fwd, event_data->init.pitch);
            quat_multiply(&quat_2.q, &quat.q, &quat_3.q);
            quat_2.q = quat_3.q;
            quat_from_unit_axis_angle((Quat64 *)&quat_3.q, (Vec3f *)&wake->right_xform.up, event_data->init.roll);
            quat_multiply(&quat_3.q, &quat_2.q, &quat.q);
            quat_rotate_vector(&quat.q, &wake->right_xform.fwd, &wake->right_xform.fwd);
            quat_rotate_vector(&quat.q, &wake->right_xform.up, &wake->right_xform.up);
            if (event_data->init.ground_follow != 0.0f) {
                wake->right_xform.pos.y += (ground_follow_height((GroundFollowActor *)actor_obj, (GroundFollowPos *)&wake->right_xform, 1) - wake->right_xform.pos.y) * event_data->init.ground_follow;
            }

            wake->mode = event_data->init.mode;
            if (F5_PTR_GET(event_data->init.color, u8) != NULL) {
                wake->r = F5_PTR_GET(event_data->init.color, u8)[0];
                wake->g = F5_PTR_GET(event_data->init.color, u8)[1];
                wake->b = F5_PTR_GET(event_data->init.color, u8)[2];
            } else {
                wake->r = wake->g = wake->b = 0xFF;
            }
            wake->a = 0xFF;
            wake->cull_radius = F5_PTR_GET(wake->m0.info, SubData)->radius * 1.5f;
            wake->scale.x = 0.6f;
            wake->scale.y = 0.6f;
            wake->scale.z = event_data->init.width * 0.6f;
            wake->scaleVel.x = 1.2f;
            wake->scaleVel.y = 1.2f;
            wake->scaleVel.z = event_data->init.width * 2.0f;
            wake->timer = 0.0f;
            wake->rate = event_data->init.rate;
            actor_list_add(g_entity_type_lists[10], actor_obj);
            break;
        }
        case ACTOR_MSG_FREE:
            break;
        case ACTOR_MSG_UPDATE: {
            f32 dt = event_data->upd.dt;
            wake->timer += dt * wake->rate;
            if (wake->timer < 1.0f) {
                s32 idx;
                wake->a = (u32)(255.0f - (wake->timer * 255.0f));
                hob_inst_set_rgba_clamped(&wake->m0, &wake->r);
                hob_inst_set_rgba_clamped(&wake->m1, &wake->r);
                idx = (s32)(wake->timer * 6.0f);
                wake->m0.geom = ((s32 *)g_wake_variants)[clamp_idx(idx)];
                wake->m1.geom = ((s32 *)g_wake_variants)[clamp_idx(idx)];
                wake->scale.x += wake->scaleVel.x * dt * wake->rate;
                wake->scale.y += wake->scaleVel.y * dt * wake->rate;
                wake->scale.z += wake->scaleVel.z * dt * wake->rate;
                wake->left_xform.pos.y += dt * 0.2f;
                wake->right_xform.pos.y += dt * 0.2f;
            } else {
                actor_destroy(actor_obj->id);
            }
            break;
        }
        case ACTOR_MSG_DRAW:
            if (wake->mode != 2) {
                pose_to_mtx34_vec_scale(wake->m0.mtx, &wake->left_xform, &wake->scale);
                hob_inst_submit_visible(event_data, &wake->m0, &wake->left_xform, wake->cull_radius, 3);
            }
            if (wake->mode != 1) {
                pose_to_mtx34_vec_scale(wake->m1.mtx, &wake->right_xform, &wake->scale);
                hob_inst_submit_visible(event_data, &wake->m1, &wake->right_xform, wake->cull_radius, 3);
            }
            break;
        default:
            return 1;
    }
    return 1;
}

void wake_ripple_table_init(void) {

    s32 i, j;
    f32 prev;
    Vec3s16Pad *p;

    F5_PTR_SET(g_wake_ripple_table, void, (void *)((RippleTable *)heap_alloc(sizeof(RippleTable), 0)));
    mem_zero_dcache(((RippleTable *)F5_PTR_GET(g_wake_ripple_table, void)), sizeof(RippleTable));
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 32; j++) {
            Vec3s16Pad *q = &((RippleTable *)F5_PTR_GET(g_wake_ripple_table, void))->groups[i].offsets[j];
            f32 speed_f;

            q->x = (s16)((f32)(fx_rand_int() - MASK_14BIT) * 0.000061035156f * 256.0f);
            q->y = (s16)((f32)(fx_rand_int() & FX_RAND_MASK_8BIT) * -0.000061035156f * 256.0f);
            q->z = (s16)(((f32)fx_rand_int() / -1638.4f) * 256.0f);
            speed_f = 4096.0f / (fx_rand_float() * 1.7f + 0.5f);
            ((RippleTable *)F5_PTR_GET(g_wake_ripple_table, void))->slots[i][j].speed = (speed_f < 1.0f) ? 1 : ((speed_f > 32767.0f) ? FX_RAND_INT_MASK : (u32)speed_f);
            ((RippleTable *)F5_PTR_GET(g_wake_ripple_table, void))->slots[i][j].phase = fx_rand_int() & FX_RAND_MASK_8BIT;
        }
    }
    p = ((RippleTable *)F5_PTR_GET(g_wake_ripple_table, void))->verts_a;
    prev = 0.0f;
    for (i = 1; i <= 32; i++, p++) {
        f32 s = sinf((f32)i * 0.03125f * PI_F);
        f32 d = (s - prev) * 4096.0f;
        prev = s;
        p->x = 0;
        p->z = 0;
        p->y = -(s32)d;
    }
    p = ((RippleTable *)F5_PTR_GET(g_wake_ripple_table, void))->verts_b;
    for (i = 0; i < 32; i++, p++) {
        f32 v = 2.0f * (fx_rand_float() - 0.5f) * 0.2f * 256.0f;
        p->y = 0;
        p->z = 0;
        p->x = (s16)v;
    }
    ((RippleTable *)F5_PTR_GET(g_wake_ripple_table, void))->count_a = 0x147;
    ((RippleTable *)F5_PTR_GET(g_wake_ripple_table, void))->count_b = 0x147;
}

void burst_dir_table_init(void) {

    f32 dir[3];
    BurstDirVert *elem;
    s32 i;
    BurstDirTable *p;

    wake_ripple_table_init();
    F5_PTR_SET(g_burst_dir_table, void, (void *)(heap_alloc(0x808, 0)));
    elem = ((BurstDirTable *)F5_PTR_GET(g_burst_dir_table, void))->elems;
    for (i = 0; i < 256; i++) {
        dir[0] = (f32)(fx_rand_int() & FX_RAND_MASK_9BIT) - 256.0f;
        dir[1] = (f32)(fx_rand_int() & FX_RAND_MASK_9BIT) - 256.0f;
        dir[2] = (f32)(fx_rand_int() & FX_RAND_MASK_9BIT) - 256.0f;
        vec3_normalize(dir);
        elem->x = dir[0] * 256.0f;
        elem->y = dir[1] * 256.0f;
        elem->z = dir[2] * 256.0f;
        elem->v = 0;
        elem->u = 0;
        elem++;
    }
    p = ((BurstDirTable *)F5_PTR_GET(g_burst_dir_table, void));
    p->a = 0xFF;
    p->b = 0xFF;
    p->g = 0xFF;
    p->r = 0xFF;
    ((BurstDirTable *)F5_PTR_GET(g_burst_dir_table, void))->scale_b = 0x7FFF;
    ((BurstDirTable *)F5_PTR_GET(g_burst_dir_table, void))->scale_a = 0x7FFF;
}

inline static void vec3_add_scaled(Vec3f *dst, Vec3f *vel, f32 dt)
{
    dst->x += dt * vel->x;
    dst->y += dt * vel->y;
    dst->z += dt * vel->z;
}

inline static void vec3_set_all(Vec3f *dst, f32 v)
{
    dst->x = v;
    dst->y = v;
    dst->z = v;
}

s32 actor_spark_burst_handler(SparkBurstActor *actor_obj, u16 msg_id, SparkBurstArg *event_data)
{

    Vec3f draw_scale;
    SparkBurstData *burst;
    SparkBurstData *alloc_burst;
    burst = F5_PTR_GET(actor_obj->obj, SparkBurstData);
    switch (msg_id)
    {
        case ACTOR_MSG_INIT:
        {
            f32 t;
            ColorRGBA *c;
            ParticleTexTable *tbl;
            BurstDirTable *dir_tbl;
            s32 flags;
            void *col_ptr;
            u32 alpha_val;
            alloc_burst = (SparkBurstData *) heap_alloc(0x13C, 0);
            F5_PTR_SET(actor_obj->obj, SparkBurstData, alloc_burst);
            burst = alloc_burst;
            mem_zero_dcache(burst, 0x13C);
            F5_PTR_SET(burst->xform_ptr, void, &burst->render_node);
            burst->desc_flags.i = 0;
            F5_PTR_SET(burst->desc_ptr, void, &burst->desc_flags);
            dir_tbl = F5_PTR_GET(g_burst_dir_table, BurstDirTable);
            F5_PTR_SET(burst->render_node, void, burst->node_hdr);
            flags = (burst->render_flags.i = 0x320200);
            F5_PTR_SET(burst->verts.p, void, dir_tbl);
            tbl = F5_PTR_GET(g_particle_tex_table, ParticleTexTable);
            col_ptr = &dir_tbl->r;
            F5_PTR_SET(burst->colors, void, col_ptr);
            F5_PTR_SET(burst->scales, void, &dir_tbl->scale_a);
            burst->base_scale = event_data->scale;
            alpha_val = event_data->alpha;
            burst->alpha = alpha_val;
            burst->color_count = 1;
            burst->scale_count = 1;
            burst->tex_id = tbl->spark_tex_id;
            burst->pose.raw = event_data->u.raw;
            alloc_burst->burst_flags = 0;
            alloc_burst->t = 0.0f;
            alloc_burst->t_rate = 1.0f / event_data->duration;
            alloc_burst->cull_scale = alloc_burst->base_scale;
            t = event_data->size_start;
            alloc_burst->size_base = t;
            c = F5_PTR_GET(event_data->color, ColorRGBA);
            alloc_burst->size_range = event_data->size_end - t;
            alloc_burst->gravity = event_data->gravity;
            if (c == ((void *) 0))
            {
                alloc_burst->burst_flags = 0x10;
            }
            else
            {
                burst->color = *c;
            }
            alloc_burst->radius = 3.5f;
            alloc_burst->cull_radius = 4.666667f;
            actor_list_add(g_entity_type_lists[10], actor_obj);
            {
                u32 p0 = ((u32) alloc_burst) ^ 3U;
                if ((p0 << 1) & 1U)
                {
                    alpha_val = p0 + 2;
                    alloc_burst->tex_id = alpha_val;
                    flags = (s32) p0;
                    alloc_burst->render_flags.i = flags;
                }
            }
            return 1;
        }

        case ACTOR_MSG_FREE:
            return 1;

        case ACTOR_MSG_UPDATE:
            burst->t += burst->t_rate * event_data->u.s.dt;
            if (burst->t >= 1.0f)
        {
            actor_destroy(actor_obj->id);
        }
        else
        {
            vec3_add_scaled(&burst->pose.s.pos, &burst->pose.s.vel, event_data->u.s.dt);
            burst->pose.s.vel.y += burst->gravity * event_data->u.s.dt;
        }
            return 1;

        case ACTOR_MSG_DRAW:
        {
            f32 s = sinf((burst->t * PI_F) * 0.5f);
            f32 sc = s * burst->base_scale;
            Vec3f *p = &draw_scale;
            vec3_set_all(p, sc);
            if (hob_sphere_frustum_cull(event_data, &burst->pose, burst->cull_scale * s) != 0)
            {
                void *prev;
                pose_to_mtx34_vec_scale(burst->mtx, &burst->pose, p);
                prev = F5_PTR_GET(event_data->u.s.render_list, void);
                F5_PTR_SET(event_data->u.s.render_list, void, burst);
                F5_PTR_SET(burst->next, void, prev);
                if (burst->burst_flags & SPARK_BURST_FLAG_COLOR_RAMP)
                {
                    unsigned long byte_off = (unsigned long)((s32)(burst->t * 64.0f)) * sizeof(ColorRGBA);
                    burst->color = ((ColorRGBA *)((unsigned long)k_spray_color_ramp + byte_off))[0];
                }
                burst->size_x = (burst->size_y = burst->size_base + (s * burst->size_range));
            }
            return 1;
        }

        default:
            return 1;

    }

}

s32 actor_wake_ripple_handler(WakeRippleActor *actor_obj, u16 msg_id, void *event_data) {

    WakeRippleData *data = F5_PTR_GET(actor_obj->data, WakeRippleData);
    s32 i;

    switch (msg_id) {
    case ACTOR_MSG_INIT: {
        WakeRippleInitMsg *init_msg = (WakeRippleInitMsg *)event_data;
        WakeRippleEmitter *sub;

        F5_PTR_SET(actor_obj->data, WakeRippleData, (WakeRippleData *)heap_alloc(0x9C4, 0));
        data = F5_PTR_GET(actor_obj->data, WakeRippleData);
        F5_PTR_SET(actor_obj->pose_ptr, Mat3x4, &data->basis);
        mem_zero_dcache(data, 0x9C4);
        F5_PTR_SET(data->xform_ptr, void, &data->render_node);
        F5_PTR_SET(data->render_node, void, &data->node_hdr);
        data->render_flags = 0x320200;
        sub = &data->desc;
        F5_PTR_SET(data->desc_ptr, void, sub);
        sub->mode_flags = 0x10A3;
        sub->tex_id = F5_PTR_GET(g_particle_tex_table, RippleTexTable)->ripple_tex_id;
        sub->size_x = ((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->size;
        sub->count = ((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->ring_count * 32;
        sub->size_y = ((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->size;
        sub->r = ((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->r;
        sub->g = ((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->g;
        sub->b = ((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->b;
        sub->a = ((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->a;
        F5_PTR_SET(sub->palette, s32, &g_quad_particle_palettes);
        F5_PTR_SET(sub->scales, u8, (u8 *)&F5_PTR_GET(g_wake_ripple_table, RippleTable)->count_a);
        sub->pal_len = 0x40;
        sub->slot_id = msg_id;
        sub->radius = ((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->life;
        sub->cull_radius = sub->radius * 1.3333334f;
        F5_PTR_SET(sub->parts, WakeRipplePart, data->parts);
        sub->off_x = (s16)(((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->off_x * 256.0f);
        sub->off_y = (s16)(((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->off_y * 256.0f);
        sub->off_z = (s16)(((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->off_z * 256.0f);
        data->ring_count = ((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->ring_count;
        data->scale.x = ((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->scale_x;
        data->scale.z = ((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->scale_z;
        data->scale.y = ((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->scale_y;
        data->speed = ((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->speed;
        c_memcpy(data->parts, F5_PTR_GET(g_wake_ripple_table, RippleTable)->groups, data->ring_count * sizeof(RippleGroup));
        c_memcpy(data->part_verts, F5_PTR_GET(g_wake_ripple_table, RippleTable)->slots, data->ring_count << 8);
        for (i = 0; i < data->ring_count; i++) {
            data->parts[i].state = -1;
            F5_PTR_SET(data->parts[i].verts_a, void, F5_PTR_GET(g_wake_ripple_table, RippleTable)->verts_a);
            F5_PTR_SET(data->parts[i].verts_b, void, F5_PTR_GET(g_wake_ripple_table, RippleTable)->verts_b);
            F5_PTR_SET(data->parts[i].verts, void, data->part_verts[i]);
            if (i < data->ring_count - 1) {
                F5_PTR_SET(data->parts[i].next, struct WakeRipplePart, &data->parts[i + 1]);
            }
        }
        data->basis = *F5_PTR_GET(((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->basis, Mat3x4);
        data->owner_id = ((WakeRippleDesc *)F5_PTR_GET(init_msg->desc, void))->owner_id;
        if (data->owner_id != INVALID_IDX_U16) {
            Mat40 inv_mtx;
            Mat40 owner_mtx;
            pose_to_mtx34_scaled(&owner_mtx, actor_get_pose(data->owner_id), 1.0f);
            mtx_inverse_3x3((Mat4f *)&inv_mtx, (Mat4f *)&owner_mtx);
            mtx34_transform_point(&inv_mtx, &data->basis, &data->local_x);
            mtx34_rotate_vec3(&inv_mtx, &data->basis.m[3], &data->local_y);
            mtx34_rotate_vec3(&inv_mtx, &data->basis.m[6], &data->local_z);
        }
        data->fade_ticks = 0;
        data->timeout = 10.0f;
        actor_list_add(g_entity_type_lists[10], actor_obj);
        return 1;
    }
    case ACTOR_MSG_FREE:
        break;
    case ACTOR_MSG_UPDATE: {
        s32 active = 0;
        for (i = 0; i < data->ring_count; i++) {
            active |= data->parts[i].state;
        }
        if (active == 0 || data->fade_ticks != 0) {
            data->fade_ticks++;
            if (data->fade_ticks == 4) {
                actor_destroy(actor_obj->id);
                return 1;
            }
        } else if (data->owner_id != INVALID_IDX_U16) {
            WakeRippleOwner *tgt = actor_get_pose(data->owner_id);
            if (tgt != NULL) {
                Mat40 owner_mtx;
                pose_to_mtx34_scaled(&owner_mtx, tgt, 1.0f);
                mtx34_transform_point(&owner_mtx, &data->local_x, (Vec3f *)&data->basis.m[0]);
                mtx34_rotate_vec3(&owner_mtx, &data->local_y, (Vec3f *)&data->basis.m[3]);
                mtx34_rotate_vec3(&owner_mtx, &data->local_z, (Vec3f *)&data->basis.m[6]);
                ((s32 *)&data->basis.m[9])[0] = tgt->pos_x;
                ((s32 *)&data->basis.m[9])[1] = tgt->pos_y;
                ((s32 *)&data->basis.m[9])[2] = tgt->pos_z;
            } else {
                data->fade_ticks = 1;
            }
        }
        data->desc.dt_scaled = *(f32 *)event_data * data->speed;
        break;
    }
    case ACTOR_MSG_DRAW: {
        WakeRippleRenderMsg *render_msg = (WakeRippleRenderMsg *)event_data;
        if (data->fade_ticks == 0) {
            void *prev;
            pose_to_mtx34_vec_scale(&data->mtx, &data->basis, &data->scale);
            prev = F5_PTR_GET(render_msg->render_list, void);
            F5_PTR_SET(render_msg->render_list, void, data);
            F5_PTR_SET(data->next, void, prev);
        }
        break;
    }
    }
    return 1;
}

s32 actor_scrap_debris_handler(ScrapDebrisActor *actor_obj, u16 msg_id, ScrapDebrisArg *event_data) {

    char model_name[0x40];
    f32 spin_quat[16];
    ScrapDebrisData *debris;

    debris = F5_PTR_GET(actor_obj->obj, ScrapDebrisData);
    switch (msg_id) {
        case ACTOR_MSG_INIT: {
            f32 fwd_len;
            ModelInst *m;
            debris->pos = *F5_PTR_GET(event_data->init.pos, Vec3f);
            debris->vel = *F5_PTR_GET(event_data->init.vel, Vec3f);
            debris->fwd.x = 0.0f;
            debris->fwd.y = 0.0f;
            debris->fwd.z = 1.0f;
            fwd_len = vec3_normalize(&debris->fwd);
            debris->up.x = 0.0f;
            debris->up.y = 1.0f;
            debris->up.z = 0.0f;
            F5_PTR_SET(actor_obj->pose_ptr, ScrapDebrisData, debris);
            debris->spin_axis.y = 0.0f;
            debris->spin_axis.x = -debris->vel.z;
            debris->spin_axis.z = debris->vel.x;
            debris->spin_speed = fwd_len * 360.0f;
            if (debris->spin_axis.x == debris->up.x && debris->spin_axis.z == debris->up.x) {
                debris->spin_axis.x = 1.0f;
            }
            vec3_normalize(&debris->spin_axis);
            debris->drag = 0.0f;
            debris->bounce_timer = 0;
            debris->gravity = 20.0f;
            debris->restitution = 0.5f;
            debris->life = 2.0f;
            debris->scale = event_data->init.size * 0.33333334f;
            __builtin_memcpy(model_name, "n_crap_X", 9);
            model_name[7] = (fx_rand_int() % 7) + '1';
            m = hob_inst_create(model_name, 0);
            m->room_idx = event_data->init.room_idx;
            F5_PTR_SET(debris->model, ModelInst, m);
            debris->scale *= F5_PTR_GET(m->info, ModelInfo)->scale;
            actor_list_add((*(s32 *)g_entity_list_targetable), actor_obj);
            return 1;
        }
        case ACTOR_MSG_FREE:
            if (F5_PTR_GET(debris->model, ModelInst) != NULL) {
                hob_inst_destroy(F5_PTR_GET(debris->model, ModelInst));
            }
            return 1;
        case ACTOR_MSG_UPDATE: {
            f32 dt = event_data->upd.dt;
            if (debris->life >= 0.0f) {
                debris->life -= dt;
                if (debris->life < 0.0f) {
                    actor_destroy(actor_obj->id);
                    return 1;
                }
            }
            debris->scale -= 2.0f * dt;
            if (debris->scale < 0.1f) {
                debris->scale = 0.1f;
            }
            {
                f32 vx = debris->vel.x;
                f32 vy = debris->vel.y;
                f32 vz = debris->vel.z;
                f32 drag = debris->drag;
                debris->pos.x += vx * dt;
                debris->pos.y += vy * dt;
                debris->pos.z += vz * dt;
                vy += debris->gravity * dt;
                debris->vel.x = vx - vx * drag * dt;
                debris->vel.y = vy - vy * drag * dt;
                debris->vel.z = vz - vz * drag * dt;
            }
            quat_from_unit_axis_angle((Quat64 *)spin_quat, (Vec3f *)&debris->spin_axis, debris->spin_speed * dt);
            pose_rotate_by_quat(debris, spin_quat, 0);
            basis_orthonormalize(debris);
            return 1;
        }
        case ACTOR_MSG_DRAW:
            if (F5_PTR_GET(debris->model, ModelInst) != NULL) {
                pose_to_mtx34_scaled(F5_PTR_GET(debris->model, ModelInst)->mtx, debris, debris->scale);
                hob_inst_submit_visible(event_data, F5_PTR_GET(debris->model, ModelInst), debris, 1.0f, 3);
            }
            return 1;
        default:
            return 1;
    }
}

const u32 k_ro_water_spray_red_rgba[1] = { 0xD20000C8U };

static inline void vec3_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void spawn_glow_pulse_inline(Vec3f *pos, s32 owner_id, f32 start_size, f32 end_size, f32 grow, f32 scale_x, f32 scale_y, f32 fade_rate, f32 fade_start, f32 duration) {

    SpawnCfg0 cfg;

    F5_PTR_SET(cfg.pos, Vec3f, pos);
    cfg.owner_id = owner_id;
    cfg.fade_rate = fade_rate;
    cfg.speed = 1.0f;
    if (duration > 0.0f) {
        cfg.speed = 1.0f / duration;
    }
    cfg.start_size = start_size;
    cfg.end_size = end_size;
    cfg.grow = grow;
    cfg.scale_x = scale_x;
    cfg.scale_y = scale_y;
    cfg.fade_start = fade_start;
    actor_create(&actor_glow_pulse_handler, &cfg, 1, 0x64);
}

s32 actor_delayed_fx_handler(DelayFxTask *actor_obj, u16 msg_id, DelayFxArg2 *event_data) {

    DelayFxObj *fx_obj = F5_PTR_GET(actor_obj->obj, DelayFxObj);

    switch (msg_id) {
        case ACTOR_MSG_INIT: {
            f32 delay = event_data->init.delay;
            u32 fx_type = event_data->init.type;
            Vec3f *init_pos = F5_PTR_GET(event_data->init.pos, Vec3f);
            fx_obj->delay = delay;
            fx_obj->type = fx_type;
            if (init_pos != NULL) {
                fx_obj->pos = *init_pos;
            }
            if (F5_PTR_GET(event_data->init.dir, Vec3f) != NULL) {
                fx_obj->dir = *F5_PTR_GET(event_data->init.dir, Vec3f);
            }
            if (F5_PTR_GET(event_data->init.axis, Vec3f) != NULL) {
                fx_obj->axis = *F5_PTR_GET(event_data->init.axis, Vec3f);
            }
            if (F5_PTR_GET(event_data->init.xform, Transform30) != NULL) {
                fx_obj->xform = *F5_PTR_GET(event_data->init.xform, Transform30);
            }
            fx_obj->timer = -1.0f;
            actor_list_add(g_entity_type_lists[10], actor_obj);
            return 1;
        }
        case ACTOR_MSG_UPDATE:
            fx_obj->delay -= event_data->upd.dt;
            if (fx_obj->delay <= 0.0f) {
                switch (fx_obj->type) {
                    case DELAYED_FX_FLARE_BURST:
                        spawn_glow_pulse_inline(&fx_obj->pos, 0xFFFF, 5.0f, 38.0f, 1.3333334f, 0.1f, 0.15f, 0.0f, 0.85f, 0.3f);
                        break;
                    case DELAYED_FX_SHOCK_MAIN:
                        shockwave_spawn(1, &fx_obj->pos, &fx_obj->dir, NULL, 200.0f, 1000.0f, 0.8f, 0.4f);
                        break;
                    case DELAYED_FX_SHOCK_RED: {
                        ColorRGBA col = k_water_spray_red_rgba;
                        shockwave_spawn(1, &fx_obj->pos, NULL, &col, 40.0f, 180.0f, 5.5f, 0.6f);
                        shockwave_spawn(1, &fx_obj->pos, NULL, &col, 100.0f, 200.0f, 5.7f, 0.5f);
                        break;
                    }
                    case DELAYED_FX_RING_WHITE:
                        shockwave_spawn(0, &fx_obj->pos, &fx_obj->dir, NULL, 200.0f, 900.0f, 1.0f, 0.4f);
                        break;
                    case DELAYED_FX_RING_WARM: {
                        ColorRGBA col = { 255, 240, 230, 240 };
                        shockwave_spawn(0, &fx_obj->pos, &fx_obj->dir, &col, 180.0f, 750.0f, 1.0f, 0.5f);
                        break;
                    }
                    case DELAYED_FX_RING_ROSE: {
                        ColorRGBA col = { 230, 210, 215, 220 };
                        shockwave_spawn(0, &fx_obj->pos, &fx_obj->dir, &col, 160.0f, 500.0f, 1.0f, 0.8f);
                        break;
                    }
                    case DELAYED_FX_RING_DUSK: {
                        ColorRGBA col = { 200, 160, 160, 200 };
                        shockwave_spawn(0, &fx_obj->pos, &fx_obj->dir, &col, 100.0f, 300.0f, 1.0f, 1.1f);
                        break;
                    }
                    case DELAYED_FX_SMOKE_WHEEL: {
                        if (g_script_fx_actor_id != INVALID_IDX_U16) {
                            Transform30 xf;
                            Vec3f sc;
                            Vec3f vel;
                            Quat q;
                            CamObj *cam = camera_get_active(0);
                            s32 i;
                            xf.pos = fx_obj->pos;
                            xf.up = cam->up;
                            vec3_cross((Vec3f *)&sc, (Vec3f *)&cam->up, (Vec3f *)&cam->fwd);
                            xf.fwd = sc;
                            xf.vel.x = -xf.fwd.x * 200.0f;
                            xf.vel.y = -xf.fwd.y * 0.0f;
                            xf.vel.z = -xf.fwd.z * 200.0f;
                            vel.x = -xf.fwd.x * 100.0f;
                            vel.y = -xf.fwd.y * 0.0f;
                            vel.z = -xf.fwd.z * 100.0f;
                            basis_orthonormalize(&xf);
                            vec3_set(&sc, 100.0f, 80.0f, 100.0f);
                            smoke_column_spawn(&xf, 1.0f, &sc, &vel, 3.0f, 0, 0xFFFF);
                            drive_trig_pair_step(&q, &cam->fwd, 60.0f);
                            for (i = 0; i < 5; i++) {
                                quat_rotate_vector(&q, &vel, &vel);
                                pose_rotate_by_quat(&xf, &q, 1);
                                smoke_column_spawn(&xf, 1.0f, &sc, &vel, 3.0f, 0, 0xFFFF);
                            }
                        }
                        break;
                    }
                    case DELAYED_FX_LOGO_BURSTS: {
                        if (fx_obj->timer < 0.0f) {
                            fx_obj->subTimer = 0.0f;
                            fx_obj->timer = 0.0f;
                        }
                        fx_obj->timer += event_data->upd.dt;
                        if (fx_obj->timer < 3.0f) {
                            fx_obj->subTimer -= event_data->upd.dt;
                            if (fx_obj->subTimer <= 0.0f) {
                                Vec3f burst_pos;
                                Transform30 xf;
                                Vec3f sc;
                                Vec3f vel;
                                SoundCfg snd;
                                f32 r1, r2;
                                fx_obj->subTimer += 0.2f;
                                r1 = 2.0f * (fx_rand_float() - 0.5f) * (fx_obj->dir.x * 0.4f);
                                r2 = 2.0f * (fx_rand_float() - 0.5f) * (fx_obj->dir.y * 0.4f);
                                burst_pos.x = fx_obj->pos.x + (fx_obj->axis.x * r1) + (fx_obj->xform.up.x * r2);
                                burst_pos.y = fx_obj->pos.y + (fx_obj->axis.y * r1) + (fx_obj->xform.up.y * r2);
                                burst_pos.z = fx_obj->pos.z + (fx_obj->axis.z * r1) + (fx_obj->xform.up.z * r2);
                                xf = fx_obj->xform;
                                xf.pos = burst_pos;
                                vec3_set(&sc, 100.0f, 100.0f, 100.0f);
                                vec3_set(&vel, 0.0f, 0.0f, 0.0f);
                                smoke_column_spawn(&xf, 2.0f, &sc, &vel, 5.0f, 0, 0xFFFF);
                                snd.falloff = 0.0f;
                                snd.pri = 0x50;
                                snd.dist = 100000.0f;
                                snd.vol = 0x7F - (u32)((fx_obj->timer * 27.0f) / 3.0f);
                                snd.id = 6;
                                sound_play_3d_oneshot(&burst_pos, &snd);
                            }
                            return 1;
                        }
                        break;
                    }
                    default:
                        break;
                }
                actor_destroy(actor_obj->id);
            }
            return 1;
        default:
            return 1;
    }
}

static __inline__ void rand_unit_vec(Vec3f *v) {

    do {
        v->x = 2.0f * (fx_rand_float() - 0.5f);
        v->y = 2.0f * (fx_rand_float() - 0.5f);
        v->z = 2.0f * (fx_rand_float() - 0.5f);
    } while (v->x * v->x + v->y * v->y + v->z * v->z <= 0.00001f);
    vec3_normalize(v);
}

static __inline__ void spawn_debris(Vec3f *pos, Vec3f *vel, f32 trail_life, s32 trail_rate, f32 size) {

    DebrisDesc desc;
    F5_PTR_SET(desc.pos, Vec3f, pos);
    F5_PTR_SET(desc.vel, Vec3f, vel);
    desc.trail_life = trail_life;
    desc.trail_rate = trail_rate;
    desc.room_idx = 0xFFFF;
    desc.size = size;
    actor_create(&actor_scrap_debris_handler, &desc, 1, 0xF);
}

static __inline__ void spawn_effect(f32 delay, s32 mode, Vec3f *pos, Vec3f *dir, Vec3f *extra, void *user_data) {

    SpawnDesc desc;
    desc.mode = mode;
    desc.delay = delay;
    F5_PTR_SET(desc.pos, Vec3f, pos);
    F5_PTR_SET(desc.dir, Vec3f, dir);
    F5_PTR_SET(desc.extra, Vec3f, extra);
    F5_PTR_SET(desc.user_data, void, user_data);
    actor_create(&actor_delayed_fx_handler, &desc, 1, 0x64);
}

static __inline__ void spawn_explosions(Vec3f *pos, s32 count, f32 radius, f32 min_sc, f32 max_sc) {

    Vec3Pad dir;
    s32 i;
    if (g_actor_free_top > count + 10) {
        for (i = 0; i < count; i++) {
            f32 r;
            f32 sc;
            rand_unit_vec(&dir.v);
            r = 2.0f * (fx_rand_float() - 0.5f) * radius;
            dir.v.x = dir.v.x * r + pos->x;
            dir.v.y = dir.v.y * r + pos->y;
            dir.v.z = dir.v.z * r + pos->z;
            sc = min_sc + fx_rand_float() * (max_sc - min_sc);
            explosion_spawn(&dir.v, sc, i == 0, fx_rand_float() * 0.2f, -1);
        }
    }
}

void script_fx_trigger(s32 trigger_id, Vec3f *origin) {

    Vec3Pad dir_vec;
    Vec3Pad spawn_pos;
    Vec3Pad side_axis;
    QuatPad quat;
    s32 i;
    CamData *cam;
    f32 scale;

    switch (trigger_id) {
    case SCRIPT_FX_DEBRIS_SHOWER: {
        g_script_fx_actor_id = 0xFFFF;
        for (i = 0; i < 60; i++) {
            rand_unit_vec(&dir_vec.v);
            scale = fx_rand_float() * 60.0f + 20.0f;
            dir_vec.v.x *= scale;
            dir_vec.v.y *= scale;
            dir_vec.v.z *= scale;
            spawn_debris(origin, &dir_vec.v, 1.0f, 0, fx_rand_float() * 10.0f + 5.0f);
            {
                SfxDesc sfx_desc;
                sfx_desc.falloff = 0.0f;
                sfx_desc.pri = 0x50;
                sfx_desc.vol = 0x7F;
                sfx_desc.id = 7;
                sfx_desc.dist = 100000.0f;
                sound_play_3d_oneshot(origin, &sfx_desc);
                sfx_desc.id = 3;
                sound_play_3d_oneshot(origin, &sfx_desc);
            }
        }
        break;
    }
    case SCRIPT_FX_FIREWORK_BLAST: {
        SfxDesc blast_sfx;
        cam = camera_get_active(0);
        scale = origin->x + origin->y;

        for (i = 0; i < 2; i++) {
            f32 start_r, end_r, expand_rate;
            quat_from_unit_axis_angle((Quat64 *)&quat, (Vec3f *)&cam->fwd, (f32)((s16)(fx_rand_int() % 20) * 18));
            quat_rotate_vector(&quat, &cam->up, &side_axis.v);
            scale = fx_rand_float() * 5.0f + 6.0f;
            spawn_pos.v.x = origin->x + scale * side_axis.v.x;
            spawn_pos.v.y = origin->y + scale * side_axis.v.y;
            spawn_pos.v.z = origin->z + scale * side_axis.v.z;
            rand_unit_vec(&dir_vec.v);
            start_r = 2.0f * (fx_rand_float() - 0.5f) * 4.0f + 12.0f;
            end_r = 2.0f * fx_rand_float() + 20.0f;
            expand_rate = 2.0f * (fx_rand_float() - 0.5f) * 0.05f + 1.0f;
            shockwave_spawn(0x8002, &spawn_pos.v, &dir_vec.v, 0, start_r, end_r, expand_rate, fx_rand_float() * 0.2f + 1.0f);
        }
        blast_sfx.falloff = 0.0f;
        blast_sfx.pri = 0x50;
        blast_sfx.vol = 0x7F;
        blast_sfx.id = 6;
        blast_sfx.dist = 100000.0f;
        sound_play_3d_oneshot(origin, &blast_sfx);
        blast_sfx.id = 0x12;
        sound_play_3d_oneshot(origin, &blast_sfx);
        spawn_explosions(origin, 6, 32.0f, 0.3f, 0.4f);
        explosion_spawn(origin, 1.0f, 0, 0.0f, -1);
        {
            XformPad fw_pose;
            Vec3Pad fw_scale;
            SprayScratch64 work;
            fw_pose.pos = *origin;
            vec3_set(&fw_pose.fwd, 0.0f, 0.0f, 1.0f);
            vec3_set(&fw_pose.up, 0.0f, 1.0f, 0.0f);
            fw_pose.vel_x = 0.0f;
            fw_pose.vel_y = 0.0f;
            fw_pose.vel_z = 0.0f;
            vec3_set(&fw_scale.v, 40.0f, 40.0f, 40.0f);
            firework_spawn(&fw_pose, 1.0f, (Vec3 *)&fw_scale.v, &work, 8.0f, ((s32 *)k_spray_color_ramp));
        }
        break;
    }
    case SCRIPT_FX_SHOCK_SEQUENCE: {
        cam = camera_get_active(0);

        spawn_pos.v.x = cam->pos.x + cam->fwd.x * 20.0f;
        spawn_pos.v.y = cam->pos.y + cam->fwd.y * 20.0f;
        spawn_pos.v.z = cam->pos.z + cam->fwd.z * 20.0f;
        spawn_effect(0.6f, 0, &spawn_pos.v, NULL, NULL, NULL);

        vec3_cross((Vec3f *)&side_axis.v, (Vec3f *)&cam->up, (Vec3f *)&cam->fwd);
        drive_trig_pair_step(&quat, &side_axis.v, 10.0f);
        quat_rotate_vector(&quat, &cam->up, &dir_vec.v);
        vec3_normalize(&dir_vec.v);

        spawn_pos.v.x = origin->x - cam->up.x * 30.0f;
        spawn_pos.v.y = origin->y - cam->up.y * 30.0f;
        spawn_pos.v.z = origin->z - cam->up.z * 30.0f;
        spawn_effect(0.62f, 1, &spawn_pos.v, &dir_vec.v, NULL, NULL);
        spawn_effect(1.0f, 2, origin, NULL, NULL, NULL);
        spawn_effect(1.55f, 7, &spawn_pos.v, NULL, NULL, NULL);
        spawn_effect(1.2f, 3, &spawn_pos.v, &dir_vec.v, NULL, NULL);
        spawn_effect(1.4f, 4, &spawn_pos.v, &dir_vec.v, NULL, NULL);
        spawn_effect(1.7f, 5, &spawn_pos.v, &dir_vec.v, NULL, NULL);
        spawn_effect(2.1f, 6, &spawn_pos.v, &dir_vec.v, NULL, NULL);
        break;
    }
    case SCRIPT_FX_FACTOR5_LOGO: {
        Vec3Pad logo_size;
        Vec3Pad logo_center;
        Vec3Pad logo_right;
        SfxDesc logo_sfx;
        s32 iter;
        s32 id;

        id = actor_list_iter_begin(g_entity_list_units, &iter);
        while (id != INVALID_IDX_U16) {
            ObjData *obj = (ObjData *)actor_get_entry(id);
            if (obj != NULL && F5_PTR_GET(obj->name_ptr, ObjNameWrap) != NULL && string_compare_strlen_bound(F5_PTR_GET(F5_PTR_GET(obj->name_ptr, ObjNameWrap)->name, char), "factor5_logo") == 0) {
                CamData *xf;
                s32 j;

                g_script_fx_actor_id = id;
                actor_local_to_world_pos(id, (Vec3f *)&logo_size.v, (Vec3f *)&logo_center.v);
                xf = F5_PTR_GET(obj->xform, CamData);
                logo_center.v.x *= 10.0f;
                logo_center.v.y *= 10.0f;
                logo_center.v.z *= 10.0f;
                logo_center.v.x += xf->pos.x;
                logo_center.v.y += xf->pos.y;
                logo_center.v.z += xf->pos.z;
                logo_center.v.x -= xf->fwd.x * logo_size.v.z;
                logo_center.v.y -= xf->fwd.y * logo_size.v.z;
                logo_center.v.z -= xf->fwd.z * logo_size.v.z;
                vec3_cross((Vec3f *)&logo_right.v, (Vec3f *)&xf->up, (Vec3f *)&xf->fwd);
                for (j = 0; j < 40; j++) {
                    f32 rx = 2.0f * (fx_rand_float() - 0.5f) * (logo_size.v.x * 0.5f);
                    f32 ry = 2.0f * (fx_rand_float() - 0.5f) * (logo_size.v.y * 0.5f);
                    CamData *xf2 = F5_PTR_GET(obj->xform, CamData);
                    f32 sc;

                    spawn_pos.v.x = logo_center.v.x + logo_right.v.x * rx + xf2->up.x * ry;
                    spawn_pos.v.y = logo_center.v.y + logo_right.v.y * rx + xf2->up.y * ry;
                    spawn_pos.v.z = logo_center.v.z + logo_right.v.z * rx + xf2->up.z * ry;
                    sc = fx_rand_float() * 0.3f + 0.9f;
                    explosion_spawn(&spawn_pos.v, sc, 0, fx_rand_float() * 0.5f, -1);
                }
                logo_sfx.falloff = 0.0f;
                logo_sfx.pri = 0x50;
                logo_sfx.vol = 0x7F;
                logo_sfx.id = 3;
                logo_sfx.dist = 100000.0f;
                sound_play_3d_oneshot(&logo_center.v, &logo_sfx);
                spawn_effect(0.0f, 8, &logo_center.v, &logo_size.v, &logo_right.v, F5_PTR_GET(obj->xform, CamData));
                break;
            }
            id = actor_list_iter_next(&iter);
        }
        break;
    }
    }
}

s32 cloud_puff_pool_init(void) {

    PaddedVec40 dir;
    s32 i;
    s32 scale_val;

    if (g_is_low_ram_4mb != 0) {
        F5_PTR_SET(g_cloud_puff_pool, void, (void *)(NULL));
    } else {
        F5_PTR_SET(g_cloud_puff_pool, void, (void *)(heap_alloc(0x302, 0)));
        if (((CloudPuffPool *)F5_PTR_GET(g_cloud_puff_pool, void)) != NULL) {
            Pair16 *p = ((CloudPuffPool *)F5_PTR_GET(g_cloud_puff_pool, void))->scales;
            scale_val = 0x6000;
            for (i = 0; i < 64; i++) {
                p->b = scale_val;
                p->a = scale_val;
                p++;
                scale_val -= 0x82;
            }

            for (i = 0; i < 32; i++) {
                dir.x = (f32)(u8)fx_rand_int() * 0.0039f - 0.5f;
                dir.y = 0.0f;
                dir.z = (f32)(u8)fx_rand_int() * 0.0039f - 0.5f;
                vec3_normalize(&dir);
                dir.x *= (f32)(u8)fx_rand_int() * 0.0039f * 0.7f;
                dir.y = -((f32)(u8)fx_rand_int() * 0.0039f) * 0.25f;
                {
                    u32 r = fx_rand_int();
                    f32 fy = (f32)i * 0.03125f;
                    CloudPuffPool *pool_off;
                    Vec3s *vert_a;
                    Vec3s *vert_b;
                    dir.z *= (f32)(u8)r * 0.0039f * 0.7f;
                    fy -= 0.4f;
                    pool_off = (CloudPuffPool *)((unsigned long)(i * sizeof(Vec3s)) + (unsigned long)F5_PTR_GET(g_cloud_puff_pool, CloudPuffPool));
                    vert_a = &pool_off->verts_a[0];
                    vert_b = &pool_off->verts_b[0];
                    vert_a->x = (s16)(dir.x * 4096.0f);
                    vert_a->y = (s16)(dir.y * 4096.0f);
                    vert_a->z = (s16)(dir.z * 4096.0f);
                    vert_b->x = 0;
                    vert_b->y = (s16)(fy * 4096.0f);
                    vert_b->z = 0;
                }
            }
            ((CloudPuffPool *)F5_PTR_GET(g_cloud_puff_pool, void))->active_count = 0;
            return 1;
        }
    }
    return 0;
}

s32 actor_cloud_puff_handler(CloudTask *actor_obj, u16 msg_id, void *event_data) {

    PaddedVec3f draw_scale;
    CloudObj *cloud;
    f32 f_y;

    cloud = F5_PTR_GET(actor_obj->obj, CloudObj);
    switch (msg_id) {
        case ACTOR_MSG_INIT: {
            CloudInitArg *init = (CloudInitArg *)event_data;
            CloudAttr *attr;
            RippleTexTable *tex_tbl;
            s16 c00;
            u16 tex_id;
            f32 f_z;
            s32 i, j;
            F5_PTR_SET(actor_obj->obj, CloudObj, (CloudObj *)heap_alloc(0xCA28, 0));
            cloud = F5_PTR_GET(actor_obj->obj, CloudObj);
            F5_PTR_SET(actor_obj->pose_ptr, Vec3f, &cloud->pos);
            mem_zero_dcache(cloud, 0xCA28);
            vec3_set(&cloud->fwd, 0.0f, 0.0f, 1.0f);
            vec3_set(&cloud->up, 0.0f, 1.0f, 0.0f);
            F5_PTR_SET(cloud->render_node, void, cloud->node_hdr);
            cloud->render_flags = 0x320200;
            attr = &cloud->attr;
            F5_PTR_SET(cloud->xform_ptr, void, &cloud->render_node);
            cloud->pos.x = init->x;
            attr->mode_flags = 0x4663;
            tex_tbl = F5_PTR_GET(((F5_PTR_CELL(RippleTexTable) *)&g_particle_tex_table)[0], RippleTexTable);
            f_y = init->y;
            f_y = f_y + init->y_off;
            cloud->pos.y = f_y;
            f_z = init->z;
            F5_PTR_SET(cloud->attr_ptr.p, void, attr);
            c00 = 0xC00;
            tex_id = tex_tbl->ripple_tex_id;
            attr->count.s = c00;
            F5_PTR_SET(attr->palette, void, &k_cloud_color_ramp);
            cloud->pos.z = f_z;
            attr->tex_id = tex_id;
            attr->size_x = attr->size_y = 0.01f;
            attr->r = attr->g = attr->b = attr->a = 0xFF;
            F5_PTR_SET(attr->scales, Pair16, ((CloudPuffPoolB *)F5_PTR_GET(g_cloud_puff_pool, void))->scales);
            attr->pal_len = 0x40;
            attr->slot_count = 0x40;
            attr->cull_radius = 127.0f;
            attr->radius = 169.33334f;
            F5_PTR_SET(attr->chunks, Chunk, cloud->chunks);
            attr->spread_x = 0x1FF;
            attr->spread_y = 0x1F;
            attr->spread_z = 0x1FF;
            attr->min_x = -0x100;
            attr->min_y = -0x14;
            attr->min_z = -0x100;
            for (i = 0; i < 0x60; i++) {
                CloudPuffPoolB *pool;
                cloud->chunks[i].state = -1;
                pool = ((CloudPuffPoolB *)F5_PTR_GET(g_cloud_puff_pool, void));
                F5_PTR_SET(cloud->chunks[i].items, ItemSlot, cloud->u_items.items[i]);
                F5_PTR_SET(cloud->chunks[i].next, struct Chunk, &cloud->chunks[i + 1]);
                F5_PTR_SET(cloud->chunks[i].verts_a, Vec3s, pool->verts_a);
                F5_PTR_SET(cloud->chunks[i].verts_b, Vec3s, pool->verts_b);
                for (j = 0; j < 32; j++) {
                    cloud->chunks[i].pts[j].a = (fx_rand_int() & FX_RAND_MASK_9BIT) - FX_RAND_MASK_8BIT;
                    cloud->chunks[i].pts[j].c = (fx_rand_int() & FX_RAND_MASK_9BIT) - FX_RAND_MASK_8BIT;
                    {
                        u16 speed_val = (u16)(4096.0f / (((f32)(fx_rand_int() & FX_RAND_MASK_8BIT) * 0.0039f) + 0.9f));
                        cloud->u_items.off2.d[i * 32 + j].speed = speed_val;
                    }
                }
            }
            F5_PTR_SET(cloud->chunks[i - 1].next, struct Chunk, NULL);
            cloud->fade_ticks = 0;
            cloud->scale_xz = init->scale_xz;
            cloud->owner_id = init->owner_id;
            cloud->scale_y = init->scale_y;
            node_pending_pair_clear(cloud->node_hdr);
            obj_texture_instance_coldtbl_register(cloud->node_hdr);
            actor_list_add(g_entity_type_lists[10], actor_obj);
            return 1;
        }
        case ACTOR_MSG_FREE:
            ((CloudPuffPoolB *)F5_PTR_GET(g_cloud_puff_pool, void))->active_count -= 1;
            break;
        case ACTOR_MSG_UPDATE:
            if (cloud->fade_ticks != 0) {
                cloud->fade_ticks++;
                if (cloud->fade_ticks == 4) {
                    actor_destroy(actor_obj->id);
                    break;
                }
            } else {
                if (cloud->owner_id != INVALID_IDX_U16 && actor_get_entry(cloud->owner_id) == 0) {
                    cloud->fade_ticks = 1;
                    cloud->owner_id = INVALID_IDX_U16;
                }
            }
            cloud->attr.dt = ((CloudUpdArg *)event_data)->dt;
            break;
        case ACTOR_MSG_DRAW: {
            if ((F5_PTR_ADDR(cloud) << 1) & 1U) {
                s32 t = (s32)(unsigned long)cloud + 0x134;
                t = (t ^ 3) + (s32)(unsigned long)cloud;
                t = (t ^ 10) + (s32)(unsigned long)cloud;
                f_y = ((CloudInitArg *)event_data)->y;
                cloud->render_flags = t;
                cloud->pos.x = f_y;
            }
        }
            if (cloud->fade_ticks == 0) {
                CloudUpdArg *upd = (CloudUpdArg *)event_data;
                void *prev;
                draw_scale.v.x = draw_scale.v.z = cloud->scale_xz;
                draw_scale.v.y = cloud->scale_y;
                pose_to_mtx34_vec_scale(cloud->mtx, &cloud->pos, &draw_scale.v);
                prev = F5_PTR_GET(upd->render_list, void);
                F5_PTR_SET(upd->render_list, void, cloud);
                F5_PTR_SET(cloud->next, void, prev);
            }
            break;
        case ACTOR_MSG_FX_FADE_OUT:
            cloud->fade_ticks = 1;
            break;
        default:
            return 1;
    }
    return 1;
}

f32 fx_rand_float(void) {
    s32 next_seed;

    next_seed = ((g_fx_rand_seed % 127773) * FX_RAND_LCG_MULT) - ((g_fx_rand_seed / 127773) * FX_RAND_LCG_REM_MULT);
    g_fx_rand_seed = next_seed;
    if (next_seed < 0) {
        g_fx_rand_seed = next_seed + FX_RAND_LCG_MODULUS;
    }
    return (f32) g_fx_rand_seed * 4.656613e-10f;
}

s32 fx_rand_int(void) {
    s32 next_seed;

    next_seed = ((g_fx_rand_seed % 127773) * FX_RAND_LCG_MULT) - ((g_fx_rand_seed / 127773) * FX_RAND_LCG_REM_MULT);
    g_fx_rand_seed = next_seed;
    if (next_seed < 0) {
        g_fx_rand_seed = next_seed + FX_RAND_LCG_MODULUS;
    }
    return ((s32) g_fx_rand_seed >> 6) & FX_RAND_INT_MASK;
}

void firework_palette_update(f32 dt) {

    u32 i;

    for (i = 0; i < 6U; i++) {
        FireworkSlot *slot = &((FireworkSlot *)g_firework_slots)[i];
        if (slot->time >= 0.0f) {
            FireworkShowEvent *ev = F5_PTR_GET(slot->event, FireworkShowEvent);
            f32 t = slot->time / ev->duration;
            f32 inv = 1.0f - t;
            slot->pan = ((f32)ev->pan_start * inv) + ((f32)ev->pan_end * t);
            slot->surround = ((f32)ev->surround_start * inv) + ((f32)ev->surround_end * t);
            if (slot->sfx_handle == -1) {
                WeaponSfxEntry *fx = &k_weapon_sfx_table[ev->sfx_idx];
                hwDisableIrq();
                slot->sfx_handle = sndFXStartEx(fx->sfx_id, fx->priority, (u8)(u32)slot->pan, 0);
                sndFXVolume(slot->sfx_handle, F5_PTR_GET(slot->event, FireworkShowEvent)->volume);
                sndFXDoppler(slot->sfx_handle, (F5_PTR_GET(slot->event, FireworkShowEvent)->doppler << 7) + (fx_rand_int() & FX_RAND_MASK_8BIT));
                sndFXSurroundPanning(slot->sfx_handle, (u8)(u32)slot->surround);
                hwEnableIrq();
            } else {
                if (sndFXCheck(slot->sfx_handle) != -1) {
                    hwDisableIrq();
                    sndFXPanning(slot->sfx_handle, (u8)(u32)slot->pan);
                    sndFXSurroundPanning(slot->sfx_handle, (u8)(u32)slot->surround);
                    hwEnableIrq();
                } else {
                    slot->time = -1.0f;
                }
            }
            if (slot->time >= 0.0f) {
                slot->time += dt;
                if (F5_PTR_GET(slot->event, FireworkShowEvent)->duration <= slot->time) {
                    slot->time = -1.0f;
                }
            }
        }
    }
}

void fireworks_init(void) {

    u8 *pal;
    s32 col;
    s32 i;
    u32 slot_idx;

    mem_zero_dcache(((FireworkStateInit *)g_firework_state), sizeof((*(FireworkStateInit *)g_firework_state)));
    F5_PTR_SET(((FireworkStateInit *)g_firework_state)->tex, u8, heap_alloc(0x1000, 0));
    ((FireworkStateInit *)g_firework_state)->spawn_interval = 5.0f;
    pal = res_load_by_name("firework_PAL", 0);
    for (i = 0; i < 16; i++) {
        f32 pal_pos = 0.0f;
        for (col = 0; col < 64; col++) {
            s32 idx = (s32)pal_pos;
            ColorRGBA *dst = (ColorRGBA *)((unsigned long)(((i * 64) + col) * sizeof(ColorRGBA)) + (unsigned long)F5_PTR_GET(((FireworkStateInit *)g_firework_state)->tex, u8));
            s32 frac = (s32)((pal_pos - ((f32)idx)) * 256.0f);
            if (frac == 0) {
                ColorRGBA *src = (ColorRGBA *)((unsigned long)(idx * sizeof(ColorRGBA)) + (unsigned long)(pal + i * 64));
                dst->r = src->r;
                dst->g = src->g;
                dst->b = src->b;
            } else {
                ColorRGBA *src_a = (ColorRGBA *)((unsigned long)(idx * sizeof(ColorRGBA)) + (unsigned long)(pal + i * 64));
                ColorRGBA *src_b = src_a + 1;
                dst->r = src_a->r + (((src_b->r - src_a->r) * frac) >> 8);
                dst->g = src_a->g + (((src_b->g - src_a->g) * frac) >> 8);
                dst->b = src_a->b + (((src_b->b - src_a->b) * frac) >> 8);
            }
            pal_pos += 15.0f / 63.0f;
        }
        for (col = 0; col < 64; col++) {
            F5_PTR_GET(((FireworkStateInit *)g_firework_state)->tex, ColorRGBA)[(i * 64) + col].a = F5_PTR_GET(((FireworkStateInit *)g_firework_state)->tex, ColorRGBA)[col].r;
        }
    }

    heap_free(pal);
    ((FireworkStateInit *)g_firework_state)->elapsed = -4.0f;
    for (i = 0; i < 15; i++) {
        ((FireworkStateInit *)g_firework_state)->entries[i].tex_idx = 0;
        ((FireworkStateInit *)g_firework_state)->entries[i].time = k_firework_palette_times[i];
    }

    ((FireworkStateInit *)g_firework_state)->active = 1;
    g_firework_event_idx = 0;
    for (slot_idx = 0; slot_idx < 6; slot_idx++) {
        ((FireworkSlotInit *)g_firework_slots)[slot_idx].time = -1.0f;
    }
}

inline static void vec3_scale(Vec3f *dst, Vec3f *src, f32 s)
{
    dst->x = s * src->x;
    dst->y = s * src->y;
    dst->z = s * src->z;
}

inline static void vec3_zero(Vec3f *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

s32 actor_firework_handler(FireworkActor *actor_obj, u16 msg_id, FireworkArg *event_data)
{

    PaddedVec3f draw_scale;
    FireworkData *fw;
    fw = F5_PTR_GET(actor_obj->obj, FireworkData);
    switch (msg_id)
    {
        case ACTOR_MSG_INIT:
        {
            FireworkData *alloc_fw;
            f32 max_yz;
            f32 radius;
            ParticleTexTable *tex_tbl;
            BurstDirTable *dir_tbl;
            alloc_fw = (FireworkData *) heap_alloc(0x140, 0);
            F5_PTR_SET(actor_obj->obj, FireworkData, alloc_fw);
            fw = alloc_fw;
            mem_zero_dcache(fw, 0x140);

            F5_PTR_SET(fw->xform_ptr, void, &fw->render_node);
            F5_PTR_SET(fw->render_node, void, &fw->node);
            fw->node.flags = 0x320200;
            fw->desc_flags = 0;
            dir_tbl = F5_PTR_GET(g_burst_dir_table, BurstDirTable);
            F5_PTR_SET(fw->node.desc, void, &fw->desc_flags);
            fw->alpha = 0x100;
            fw->color_count = 4;
            fw->scale_count = 4;
            F5_PTR_SET(fw->node.moveword_arg.p, void, dir_tbl);
            tex_tbl = F5_PTR_GET(g_particle_tex_table, ParticleTexTable);
            F5_PTR_SET(fw->colors, void, &dir_tbl->r);
            F5_PTR_SET(fw->scales, void, &dir_tbl->scale_a);
            fw->tex_id = tex_tbl->spark_tex_id;
            fw->color.r = fw->color.g = fw->color.b = fw->color.a = 0xFF;

            fw->scale = event_data->init.scale;
            fw->pose.raw = *F5_PTR_GET(event_data->init.mat, PoseWords);
            vec3_zero(&alloc_fw->accel);
            alloc_fw->t = 0.0f;
            alloc_fw->t_rate = 1.0f / event_data->init.duration;
            {
                f32 z = alloc_fw->scale.z;
                f32 y = alloc_fw->scale.y;
                f32 x;
                f32 max_xyz;
                max_yz = (z < y) ? (y) : (z);
                x = alloc_fw->scale.x;
                max_xyz = (max_yz < x) ? (x) : (max_yz);
                alloc_fw->cull_scale = max_xyz;
            }
            alloc_fw->size_x = (alloc_fw->size_y = event_data->init.size);
            radius = event_data->init.radius;
            F5_PTR_SET(alloc_fw->palette, ColorRGBA, F5_PTR_GET(event_data->init.palette, ColorRGBA));
            alloc_fw->radius = radius;
            alloc_fw->cull_radius = radius * 1.3333334f;
            actor_list_add(g_entity_type_lists[10], actor_obj);
            return 1;
        }

        case ACTOR_MSG_FREE:
            return 1;

        case ACTOR_MSG_UPDATE:
            fw->t += fw->t_rate * event_data->upd.dt;
            if (fw->t >= 1.0f)
        {
            actor_destroy(actor_obj->id);
        }
        else
        {
            vec3_add_scaled(&fw->pose.s.pos, &fw->pose.s.vel, event_data->upd.dt);
            vec3_add_scaled(&fw->pose.s.vel, &fw->accel, event_data->upd.dt);
        }
            return 1;

        case ACTOR_MSG_DRAW:
        {
            f32 s = sinf((fw->t * PI_F) * 0.5f);
            vec3_scale(&draw_scale.v, &fw->scale, s);
            if (hob_sphere_frustum_cull(event_data, &fw->pose, fw->cull_scale * s) != 0)
            {
                void *prev;
                f32 fi;
                pose_to_mtx34_vec_scale(fw->mtx, &fw->pose, &draw_scale.v);
                fi = fw->t * 64.0f;
                prev = F5_PTR_GET(event_data->upd.render_list, void);
                F5_PTR_SET(event_data->upd.render_list, void, fw);
                F5_PTR_SET(fw->next, void, prev);
                fw->color = F5_PTR_GET(fw->palette, ColorRGBA)[(s32) fi];
            }
            return 1;
        }

        default:
            return 1;

    }

}

static inline f32 rand_signed(void) {
    return 2.0f * (fx_rand_float() - 0.5f);
}

static inline void vec3_scale_inplace(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void vec3_add3(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static inline void firework_spawn_inline(Pose48 *pose, f32 duration, Vec3f *scale, Vec3f *axis, f32 radius, FireworkTex *tex) {

    TaskArg arg;

    F5_PTR_SET(arg.pose, Pose48, pose);
    arg.duration = duration;
    F5_PTR_SET(arg.axis, Vec3f, axis);
    F5_PTR_SET(arg.tex, FireworkTex, tex);
    F5_PTR_SET(arg.palette, FireworkTex, tex);
    arg.scale = *scale;
    arg.radius = radius;
    arg.size = 5.0f;
    actor_create(&actor_firework_handler, &arg, 4, 0xA);
}

void fireworks_update(UpdateArg *upd_arg) {

    Vec3f64 dir;
    Vec3f64 axis;
    Quat64 qPitch;
    Quat64 qYaw;
    Quat64 qTotal;
    Pose48 *pose;
    u32 i;
    f32 pitch;
    f32 yaw;

    if (((FireworkStateUpd *)g_firework_state)->active == 0) {
        return;
    }

    if (((FireworkStateUpd *)g_firework_state)->elapsed < 36.0f) {
        ((FireworkStateUpd *)g_firework_state)->spawnTimer -= upd_arg->dt;
        while (((FireworkStateUpd *)g_firework_state)->spawnTimer <= 0.0f) {
            Pose64 localPose;
            f32 duration;
            f32 radius;

            ((FireworkStateUpd *)g_firework_state)->spawnTimer += ((FireworkStateUpd *)g_firework_state)->spawnInterval * 0.05f;
            ((FireworkStateUpd *)g_firework_state)->spawnInterval -= upd_arg->dt * 0.2f;
            if (((FireworkStateUpd *)g_firework_state)->spawnInterval < 1.0f) {
                ((FireworkStateUpd *)g_firework_state)->spawnInterval = 1.0f;
            }

            pose = F5_PTR_GET(upd_arg->pose, Pose48);
            dir.v.x = pose->fwd.x;
            dir.v.y = 0.0f;
            dir.v.z = pose->fwd.z;
            vec3_normalize(&dir.v);

            pitch = math_acos_via_asin_complement(three_component_dot_product(&dir.v, &pose->fwd)) * RAD2DEG_F;
            pitch = (pitch + 6.0f) + (2.0f * (fx_rand_float() - 0.5f) * 10.0f);
            yaw = 2.0f * (fx_rand_float() - 0.5f) * 30.0f;

            vec3_cross(&axis.v, &pose->up, &pose->fwd);
            quat_from_unit_axis_angle(&qPitch, &axis.v, pitch);
            axis.v.x = axis.v.z = 0.0f;
            axis.v.y = 1.0f;
            quat_from_unit_axis_angle(&qYaw, &axis.v, yaw);
            quat_multiply(&qYaw, &qPitch, &qTotal);
            quat_rotate_vector(&qTotal, &dir.v, &dir.v);

            vec3_scale_inplace(&dir.v, 200.0f);
            vec3_add3(&dir.v, &dir.v, &pose->pos);

            localPose.pose = *pose;
            localPose.pose.vel.x = 0.0f;
            localPose.pose.vel.y = 0.0f;
            localPose.pose.vel.z = 0.0f;
            localPose.pose.pos = dir.v;

            rand_unit_vec(&axis.v);
            pose_rotate_axis_angle(&localPose.pose, &axis.v, 2.0f * (fx_rand_float() - 0.5f) * 90.0f, 0);

            pitch = (fx_rand_float() * 10.0f) + 6.0f;
            vec3_set(&dir.v, pitch, pitch, pitch);
            vec3_set(&axis.v, 0.0f, 2.0f * (fx_rand_float() - 0.5f) * 0.5f, 0.0f);

            duration = fx_rand_float() + 0.6f;
            radius = (fx_rand_float() * 2.0f) + 2.0f;
            firework_spawn_inline(&localPose.pose, duration, &dir.v, &axis.v, radius, &F5_PTR_GET(((FireworkStateUpd *)g_firework_state)->texBase, FireworkTex)[(s16)(fx_rand_int() % 15) + 1]);
            sound_play_3d_weapon_sfx(&localPose.pose, 0x2A);
        }
    }

    pose = F5_PTR_GET(upd_arg->pose, Pose48);
    for (i = 0; i < 15U; i++) {
        if ((((FireworkStateUpd *)g_firework_state)->entries[i].stage != FIREWORK_STAGE_INACTIVE) && (((FireworkStateUpd *)g_firework_state)->entries[i].time <= ((FireworkStateUpd *)g_firework_state)->elapsed)) {
            f32 duration;
            f32 scale;
            s32 texIdx;
            Pose64 localPose;

            switch (((FireworkStateUpd *)g_firework_state)->entries[i].stage) {
                case FIREWORK_STAGE_ASCENT_FIRST:
                case FIREWORK_STAGE_ASCENT_SECOND:
                    ((FireworkStateUpd *)g_firework_state)->entries[i].stage++;
                    ((FireworkStateUpd *)g_firework_state)->entries[i].time += 0.4f;
                    duration = 3.0f;
                    scale = 24.0f;
                    texIdx = 5;
                    break;
                case FIREWORK_STAGE_MAIN_BURST:
                    duration = 1.9f;
                    scale = 48.0f;
                    texIdx = 0;
                    if (i != 0) {
                        ((FireworkStateUpd *)g_firework_state)->entries[i].stage = FIREWORK_STAGE_INACTIVE;
                    } else {
                        ((FireworkStateUpd *)g_firework_state)->entries[0].stage++;
                        ((FireworkStateUpd *)g_firework_state)->entries[0].time += 0.3f;
                    }
                    break;
                case FIREWORK_STAGE_CRACKLE_FIRST:
                case FIREWORK_STAGE_CRACKLE_SECOND:
                    ((FireworkStateUpd *)g_firework_state)->entries[i].stage++;
                    ((FireworkStateUpd *)g_firework_state)->entries[i].time += 0.2f;
                    duration = 0.8f;
                    scale = 50.0f;
                    texIdx = 2;
                    break;
                case FIREWORK_STAGE_GRAND_FINALE:
                    texIdx = 3;
                    duration = 0.5f;
                    scale = 70.0f;
                    ((FireworkStateUpd *)g_firework_state)->entries[i].stage = FIREWORK_STAGE_INACTIVE;
                    break;
            }

            if (i == 0) {
                texIdx = 4;
                scale *= 1.8f;
            }

            dir.v.x = pose->fwd.x;
            dir.v.y = 0.0f;
            dir.v.z = pose->fwd.z;
            vec3_normalize(&dir.v);
            math_acos_via_asin_complement(three_component_dot_product(&dir.v, &pose->fwd));

            pitch = k_firework_pitches[i];
            yaw = k_firework_yaws[i];
            if (i != 0) {
                pitch += 10.0f;
            }

            vec3_cross(&axis.v, &pose->up, &pose->fwd);
            quat_from_unit_axis_angle(&qPitch, &axis.v, pitch);
            axis.v.x = axis.v.z = 0.0f;
            axis.v.y = 1.0f;
            quat_from_unit_axis_angle(&qYaw, &axis.v, yaw);
            quat_multiply(&qYaw, &qPitch, &qTotal);
            quat_rotate_vector(&qTotal, &dir.v, &dir.v);

            vec3_scale_inplace(&dir.v, 200.0f);
            vec3_add3(&dir.v, &dir.v, &pose->pos);

            localPose.pose = *pose;
            localPose.pose.vel.x = 0.0f;
            localPose.pose.vel.y = 0.0f;
            localPose.pose.vel.z = 0.0f;
            localPose.pose.pos = dir.v;

            rand_unit_vec(&axis.v);
            pose_rotate_axis_angle(&localPose.pose, &axis.v, 2.0f * (fx_rand_float() - 0.5f) * 90.0f, 0);

            vec3_set(&dir.v, scale, scale, scale);
            vec3_set(&axis.v, 0.0f, 0.15f, 0.0f);

            if (i != 0) {
                firework_spawn_inline(&localPose.pose, duration, &dir.v, &axis.v, fx_rand_float() + 3.0f, &F5_PTR_GET(((FireworkStateUpd *)g_firework_state)->texBase, FireworkTex)[texIdx]);
                sound_play_3d_weapon_sfx(&localPose.pose, 0x2B);
            } else {
                firework_spawn_inline(&localPose.pose, duration, &dir.v, &axis.v, 4.5f, &F5_PTR_GET(((FireworkStateUpd *)g_firework_state)->texBase, FireworkTex)[texIdx]);
                sound_play_3d_weapon_sfx(&localPose.pose, 0x2C);
            }
        }
    }

    while (k_firework_show_events[g_firework_event_idx].time <= (((FireworkStateUpd *)g_firework_state)->elapsed + 4.0f)) {
        FireworkShowEventB *ev = &k_firework_show_events[g_firework_event_idx];
        u32 j;
        g_firework_event_idx++;
        for (j = 0; j < 6U; j++) {
            if (((FireworkSlotB *)g_firework_slots)[j].time < 0.0f) {
                ((FireworkSlotB *)g_firework_slots)[j].time = 0.0f;
                F5_PTR_SET(((FireworkSlotB *)g_firework_slots)[j].event, FireworkShowEventB, ev);
                ((FireworkSlotB *)g_firework_slots)[j].sfx_handle = -1;
                break;
            }
        }
    }

    firework_palette_update(upd_arg->dt);
    ((FireworkStateUpd *)g_firework_state)->elapsed += upd_arg->dt;
}

Vec3f *fx_rand_unit_vec(Vec3f *out_dir) {

    do {
        out_dir->x = 2.0f * (fx_rand_float() - 0.5f);
        out_dir->y = 2.0f * (fx_rand_float() - 0.5f);
        out_dir->z = 2.0f * (fx_rand_float() - 0.5f);
    } while (((out_dir->x * out_dir->x) + (out_dir->y * out_dir->y) + (out_dir->z * out_dir->z)) <= 0.00001f);
    vec3_normalize(out_dir);
    return out_dir;
}

void vec3_perpendicular(Vec3f *out_perp, Vec3f *in_vec) {
    f32 vx;
    f32 vz;
    f32 vy;

    vy = in_vec->y;
    out_perp->x = vy;
    vz = in_vec->z;
    out_perp->y = vz;
    vx = in_vec->x;
    out_perp->z = vx;
    if (vy != 0.0f) {
        out_perp->x = (f32) -vy;
        return;
    }
    if (vz != 0.0f) {
        out_perp->y = (f32) -vz;
        return;
    }
    if (vx != 0.0f) {
        out_perp->z = (f32) -vx;
        return;
    }
    out_perp->x = 1.0f;
}

s32 water_spray_spawn_at_actor(s32 actor_id, SprayScale *spray_scale) {

    SpraySpawnArgActor init_data;

    if (g_water_fx_ready != 0) {
        init_data.owner_id = 0xFFFF;
        init_data.on_water = 2;
        F5_PTR_SET(init_data.pos_ptr, void, actor_get_pose(actor_id));
        F5_PTR_SET(init_data.scale_ptr, SprayScale, spray_scale);
        init_data.rate = spray_scale->scale_y + spray_scale->scale_y;
        init_data.color_b = 1.0f;
        init_data.color_a = 20.0f;
        return actor_create(&actor_water_spray_handler, &init_data, 1, 0xF);
    }
    return 0xFFFF;
}

void water_splash_spawn(Vec3f *origin, f32 inner_radius, f32 outer_radius, f32 height_scale, f32 spread_rate, f32 duration) {

    SpraySpawnArgSplash init_data;
    Vec3f splash_vec;

    if (g_water_fx_ready != 0) {
        init_data.owner_id = 0xFFFF;
        init_data.on_water = 2;
        F5_PTR_SET(init_data.pos_ptr, Vec3f, origin);
        F5_PTR_SET(init_data.scale_ptr, Vec3f, &splash_vec);
        init_data.color_b = 1.0f / duration;
        splash_vec.x = inner_radius * 300.0f;
        splash_vec.y = height_scale * 5.0f;
        splash_vec.z = splash_vec.x;
        init_data.rate = spread_rate * 5.0f;
        init_data.color_a = (outer_radius - inner_radius) * 20.0f;
        actor_create(&actor_water_spray_handler, &init_data, 1, 0xF);
        ground_dust_burst_spawn((Vec3f *)origin, outer_radius * 0.75f, spread_rate * 0.4f);
        splash_vec.x = origin->x;
        splash_vec.z = origin->z;
        splash_vec.y = origin->y - 0.05f;
        shockwave_spawn_oriented(&splash_vec, 0, 0, inner_radius * 100.0f, outer_radius * 100.0f, duration * 2.2f);
    }
}

f32 fx_dist_to_camera(DistTarget *target) {

    f32 delta[3];
    DistCamera *cam;
    cam = camera_get_active(0);
    delta[0] = target->x - cam->x;
    delta[1] = target->y - cam->y;
    delta[2] = target->z - cam->z;
    return vec3_length(delta);
}

void spark_arc_actor_spawn(void *flash_pos, s32 owner_id, f32 size, u8 spawn_arcs) {

    SparkArcSpawnArg init_data;

    if (flash_pos != NULL) {
        ion_flash_spawn(flash_pos, size, 2.0f * size, 0);
    }
    if (spawn_arcs) {
        init_data.owner_id = owner_id;
        init_data.size = size;
        init_data.dt = 0.6f;
        actor_create(&actor_spark_arc_handler, &init_data, 4, 0xA);
    }
}

void ground_shockwave_spawn(Vec3f *origin, f32 radius_scale) {

    GroundShockArg shock_color;

    shock_color.color = k_water_spray_cyan_rgba;
    shockwave_spawn(3, origin, 0, &shock_color, radius_scale * 0.1f, radius_scale * 0.7f, radius_scale * 0.7f, radius_scale * 0.37f);
    shockwave_spawn(1, origin, 0, &shock_color, radius_scale * 0.15f, radius_scale * 1.5f, radius_scale * 0.5f, radius_scale * 0.7f);
    if (g_has_heightmap_terrain != 0) {
        terrain_get_height_raw(origin->x, origin->z, 0);
    }
}

void glow_pulse_spawn(void *pos_ptr, s32 owner_id, f32 start_size, f32 end_size, f32 grow, f32 scale_x, f32 scale_y, f32 fade_rate, f32 fade_start, f32 duration) {

    GlowPulseSpawnArg init_data;

    F5_PTR_SET(init_data.pos_ptr, void, pos_ptr);
    init_data.speed = 1.0f;
    if (duration > 0.0f) {
        init_data.speed = 1.0f / duration;
    }
    init_data.owner_id = owner_id;
    init_data.grow = grow;
    init_data.scale_x = scale_x;
    init_data.scale_y = scale_y;
    init_data.start_size = start_size;
    init_data.end_size = end_size;
    init_data.fade_start = fade_start;
    init_data.fade_rate = fade_rate;
    actor_create(&actor_glow_pulse_handler, &init_data, 1, 0x64);
}

static inline void glow_pulse_spawn_inline(void *pos_ptr, s32 owner_id, f32 start_size, f32 end_size, f32 grow, f32 scale_x, f32 scale_y, f32 fade_rate, f32 fade_start, f32 duration) {

    GlowPulseSpawnArgB init_data;

    F5_PTR_SET(init_data.pos_ptr, void, pos_ptr);
    init_data.speed = 1.0f;
    if (duration > 0.0f) {
        init_data.speed = 1.0f / duration;
    }
    init_data.owner_id = owner_id;
    init_data.grow = grow;
    init_data.scale_x = scale_x;
    init_data.scale_y = scale_y;
    init_data.start_size = start_size;
    init_data.end_size = end_size;
    init_data.fade_rate = fade_rate;
    init_data.fade_start = fade_start;
    actor_create(&actor_glow_pulse_handler, &init_data, 1, 0x64);
}

void glow_pulse_spawn_simple(void *pos_ptr, s32 owner_id, f32 start_size, f32 end_size, f32 duration) {
    glow_pulse_spawn_inline(pos_ptr, owner_id, start_size, end_size, 4.0f / 3.0f, 1.0f, 1.0f, 3.0f, 0.5f, duration);
}

void fx_predict_position(PredictTarget *target, Vec3f *fallback_pos, Vec3f *out_pos, f32 lead_time) {
    if (target != NULL) {
        out_pos->x = target->pos.x + (target->vel.x * lead_time);
        out_pos->y = target->pos.y + (target->vel.y * lead_time);
        out_pos->z = target->pos.z + (target->vel.z * lead_time);
    } else {
        *out_pos = *fallback_pos;
    }
}

void spark_arc_spawn_simple(s32 actor_id, void *out_world, f32 radius_scale) {
    spark_arc_spawn(actor_id, (Vec3f *)out_world, NULL, radius_scale);
}

void spark_arc_spawn_tmp(s32 actor_id, void *out_local, f32 radius_scale) {
    ScratchWorldBuf scratch_world;

    spark_arc_spawn(actor_id, (Vec3f *)&scratch_world, (Vec3f *)out_local, radius_scale);
}

void craft_wake_spawn(s32 owner_id, WakeOwner *owner_pose, f32 width, f32 len_a, f32 len_b, f32 speed, f32 duration, s32 unused_flags, f32 alpha) {

    WakeSpawnArg init_data;

    if (speed > 0.0f && vec3_length(owner_pose->vel) > 0.0f) {
        init_data.drift = -0.5f;
        F5_PTR_SET(init_data.owner, WakeOwner, owner_pose);
        init_data.width = width * 0.5f;
        init_data.speed = speed;
        init_data.len_a = len_a;
        init_data.len_b = len_b;
        init_data.inv_rate = 1.0f / duration;
        init_data.owner_id = owner_id;
        init_data.alpha = alpha;
        F5_PTR_SET(init_data.color_ramp, void, k_wake_color_ramp);
        init_data.fade = 0.3f;
        init_data.color_blend = 0;
        init_data.timer = 0.0f;
        init_data.pad4 = 0;
        init_data.active = 0;
        actor_create(&actor_craft_wake_handler, &init_data, 4, 0xF);
    }
}

static __inline__ void spawn_emitter(s32 owner_id, DustTrailOwner *owner, f32 duration, f32 scale, u8 is_indoor, void *palette) {

    DustEmitterDesc init_data;
    f32 start_scale;
    f32 end_scale;
    f32 inv_dur;
    s32 emitter_id;

    inv_dur = 1.0f / duration;
    start_scale = scale * 0.5f;
    if (is_indoor != 0) {
        start_scale *= 0.25f;
    }
    end_scale = scale * 3.0f * 0.5f;
    if (is_indoor != 0) {
        end_scale *= 0.25f;
    }
    init_data.init_vel_x = 0.0f;
    init_data.init_vel_z = 0.0f;
    init_data.vel_var = 0.0f;
    init_data.emit_fwd_x = 0.0f;
    init_data.emit_fwd_y = 0.0f;
    init_data.emit_fwd_z = 1.0f;
    init_data.emit_right_x = 1.0f;
    init_data.emit_right_y = 0.0f;
    init_data.emit_right_z = 0.0f;
    init_data.spread_yaw = 30;
    init_data.spread_pitch = 30;
    init_data.emit_rate_var = 0.0f;
    init_data.emit_rate_decay = 0.0f;
    init_data.life_var = 0.0f;
    init_data.vel_damp = 1.0f;
    init_data.bounce = 0.0f;

    init_data.cull_radius = 5.0f;
    init_data.pos = owner->pos;
    init_data.emit_rate = 20.0f;
    init_data.life_base = 0.2f;
    init_data.init_vel_y = inv_dur * -2.0f;
    init_data.spawn_radius = g_target_fps * 0.06f;
    init_data.drag = 0.05f;
    F5_PTR_SET(init_data.tex_table, void, &F5_PTR_GET(g_particle_tex_table, ParticleTexTable)->smoke_tex_id);
    init_data.tex_count = 1;
    if (palette == NULL) {
        F5_PTR_SET(init_data.color_table, void, F5_PTR(void, g_particle_palettes));
    } else {
        F5_PTR_SET(init_data.color_table, void, palette);
    }
    init_data.color_count = 0x10;
    init_data.start_scale = start_scale;
    init_data.end_scale = end_scale;
    init_data.max_particles = 5;
    init_data.render_flags_cfg = 0x09000000;
    init_data.flags = 3;
    emitter_id = particle_emitter_create(&init_data);
    if (owner_id != INVALID_IDX_U16) {
        particle_emitter_attach_actor(emitter_id, owner_id, 0, 0);
    }
}

F5_RET_ABI(void, s32) craft_dust_trail_spawn(s32 owner_id, DustTrailOwner *owner, F5_RET_ABI(f32, s32) unused_width, F5_RET_ABI(f32, s32) unused_len_a, F5_RET_ABI(f32, s32) unused_len_b, f32 speed, f32 duration, s32 unused_flags, f32 scale) {

    if (g_water_fx_ready == 0) {
        return;
    }
    if (!(speed > 0.0f)) {
        return;
    }
    if (!(vec3_length(&owner->vel) > 0.0f)) {
        return;
    }
    spawn_emitter(owner_id, owner, duration, scale, g_is_indoor_sector_level, g_dust_ramp_blend);
}

static __inline__ void spawn_origin_emitter(s32 owner_id, Vec3f *origin, f32 duration, f32 scale, void *palette) {

    DustEmitterDesc init_data;
    f32 start_scale;
    f32 end_scale;
    f32 inv_dur;
    s32 emitter_id;

    inv_dur = 1.0f / duration;
    start_scale = scale * 0.5f;
    if (g_is_indoor_sector_level != 0) {
        start_scale *= 0.25f;
    }
    end_scale = scale * 3.0f * 0.5f;
    if (g_is_indoor_sector_level != 0) {
        end_scale *= 0.25f;
    }

    init_data.cull_radius = 5.0f;
    init_data.pos = *origin;
    init_data.init_vel_x = 0.0f;
    init_data.init_vel_y = inv_dur * -2.0f;
    init_data.init_vel_z = 0.0f;
    init_data.vel_var = 0.0f;
    init_data.emit_fwd_x = 0.0f;
    init_data.emit_fwd_y = 0.0f;
    init_data.emit_fwd_z = 1.0f;
    init_data.emit_right_x = 1.0f;
    init_data.emit_right_y = 0.0f;
    init_data.emit_right_z = 0.0f;
    init_data.spawn_radius = g_target_fps * 0.06f;
    init_data.spread_yaw = 30;
    init_data.spread_pitch = 30;
    init_data.emit_rate = 20.0f;
    init_data.emit_rate_var = 0.0f;
    init_data.emit_rate_decay = 0.0f;
    init_data.life_base = 0.2f;
    init_data.life_var = 0.0f;
    init_data.drag = 0.05f;
    init_data.vel_damp = 1.0f;
    init_data.bounce = 0.0f;
    F5_PTR_SET(init_data.tex_table, void, &F5_PTR_GET(g_particle_tex_table, ParticleTexTable)->smoke_tex_id);
    init_data.tex_count = 1;
    if (palette == NULL) {
        F5_PTR_SET(init_data.color_table, void, F5_PTR(void, g_particle_palettes));
    } else {
        F5_PTR_SET(init_data.color_table, void, palette);
    }
    init_data.color_count = 0x10;
    init_data.start_scale = start_scale;
    init_data.end_scale = end_scale;
    init_data.max_particles = 5;
    init_data.render_flags_cfg = 0x09000000;
    init_data.flags = 3;
    emitter_id = particle_emitter_create(&init_data);
    if (owner_id != INVALID_IDX_U16) {
        particle_emitter_attach_actor(emitter_id, owner_id, 0, 0);
    }
}

void craft_wake_spawn_alt(s32 palette_mode, s32 owner_id, Vec3f *origin, f32 width, f32 len_a, f32 len_b, f32 speed, f32 duration, s32 wake_flags, f32 scale) {

    WakeSpawnArgAlt init_data;

    if (g_water_fx_ready == 0) {
        return;
    }

    if (palette_mode == 0) {
        F5_PTR_SET(init_data.color_blend, void, g_dust_ramp_blend);
        F5_PTR_SET(init_data.color_ramp, void, g_dust_ramp_blend);
    } else {
        F5_PTR_SET(init_data.color_ramp, void, NULL);
        F5_PTR_SET(init_data.color_blend, void, NULL);
    }

    if (speed > 0.0f) {
        F5_PTR_SET(init_data.owner, Vec3f, origin);
        init_data.width = width * 0.5f;
        init_data.speed = speed;
        init_data.len_a = len_a;
        init_data.len_b = len_b;
        init_data.drift = -5.0f;
        init_data.inv_rate = 1.0f / duration;
        init_data.owner_id = owner_id;
        init_data.alpha = scale;
        init_data.fade = 0.3f;
        init_data.timer = 0.5f;
        init_data.pad4 = wake_flags;
        init_data.active = 0;
        actor_create(&actor_craft_wake_handler, &init_data, 4, 0xF);
    }

    spawn_origin_emitter(owner_id, origin, duration, scale, F5_PTR_GET(init_data.color_ramp, void));
}

s32 spark_burst_spawn(Vec3f *origin, f32 duration, f32 scale, f32 size_start, f32 size_end, void *color_ptr, u16 tex_mode, f32 gravity) {

    SparkBurstSpawnArg init_data;
    s32 alpha_val;

    init_data.mat.pos = *origin;
    init_data.mat.up.z = 0.0f;
    init_data.mat.fwd.x = 0.0f;
    init_data.mat.fwd.y = 0.0f;
    init_data.mat.fwd.z = 1.0f;
    init_data.mat.up.x = 0.0f;
    init_data.mat.up.y = 1.0f;
    init_data.mat.vel.x = 0.0f;
    init_data.mat.vel.y = 0.0f;
    init_data.mat.vel.z = 0.0f;
    init_data.duration = duration;
    init_data.size_start = size_start;
    F5_PTR_SET(init_data.color, void, color_ptr);
    init_data.scale = scale;
    init_data.size_end = size_end;
    init_data.tex_mode = tex_mode;
    if (gravity < 0.0f) {
        init_data.gravity = (scale / 10.0f) * 15.0f;
    } else {
        init_data.gravity = gravity;
    }
    alpha_val = ((s32)(scale * 16.0f) + SPARK_BURST_COUNT_ALIGN_MASK) & ~SPARK_BURST_COUNT_ALIGN_MASK;
    if (alpha_val < SPARK_BURST_COUNT_MIN) {
        alpha_val = SPARK_BURST_COUNT_MIN;
    }
    init_data.alpha = alpha_val;
    return actor_create(&actor_spark_burst_handler, &init_data, 4, 0xA);
}

s32 spark_burst_spawn_mtx(Mat3x4 *mtx, f32 duration, f32 scale, f32 size_start, f32 size_end, void *color_ptr, u16 tex_mode, f32 gravity) {

    SparkBurstSpawnArgMtx init_data;
    s32 alpha_val;

    init_data.mat = *mtx;
    init_data.duration = duration;
    init_data.scale = scale;
    init_data.size_start = size_start;
    init_data.tex_mode = tex_mode;
    F5_PTR_SET(init_data.color, void, color_ptr);
    init_data.size_end = size_end;
    if (gravity < 0.0f) {
        init_data.gravity = (scale / 10.0f) * 15.0f;
    } else {
        init_data.gravity = gravity;
    }
    alpha_val = ((s32)(scale * 16.0f) + SPARK_BURST_COUNT_ALIGN_MASK) & ~SPARK_BURST_COUNT_ALIGN_MASK;
    if (alpha_val < SPARK_BURST_COUNT_MIN) {
        alpha_val = SPARK_BURST_COUNT_MIN;
    }
    init_data.alpha = alpha_val;
    return actor_create(&actor_spark_burst_handler, &init_data, 4, 0xA);
}

void wake_ripple_spawn_random(void *basis_ptr, s16 owner_id) {

    WakeRippleSpawnArg init_data;

    F5_PTR_SET(init_data.basis, void, basis_ptr);
    init_data.owner_id = owner_id;
    actor_create(&actor_wake_ripple_handler, &init_data, 4, 0x64);
}

static __inline__ s32 rand_range(s32 lo, s32 hi) {
    if (hi - lo > 0) {
        return lo + (fx_rand_int() % (hi - lo));
    }
    return lo;
}

static __inline__ void rand_unit_vec_expl(Vec3f *v) {

    do {
        v->x = (fx_rand_float() - 0.5f) * 2.0f;
        v->y = (fx_rand_float() - 0.5f) * 2.0f;
        v->z = (fx_rand_float() - 0.5f) * 2.0f;
    } while (v->x * v->x + v->y * v->y + v->z * v->z <= 0.00001f);
    vec3_normalize(v);
}

void explosion_cluster_spawn(Vec3f *origin, f32 radius, s32 min_count, s32 max_count, f32 min_scale, f32 max_scale) {

    PaddedPosA spawn_pt;
    s32 count;
    s32 i;

    if (max_count + 10 >= g_actor_free_top) {
        return;
    }
    count = rand_range(min_count, max_count);
    i = 0;
    if (count > 0) {
        Vec3f *v = &spawn_pt.pos;
        while (i < count) {
            f32 r;
            f32 scale;
            s32 first = (i == 0);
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
                i++;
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

            rand_unit_vec_expl(v);
            r = (fx_rand_float() - 0.5f) * 2.0f * radius;
            spawn_pt.pos.x = spawn_pt.pos.x * r + origin->x;
            spawn_pt.pos.y = spawn_pt.pos.y * r + origin->y;
            spawn_pt.pos.z = spawn_pt.pos.z * r + origin->z;
            scale = min_scale + fx_rand_float() * (max_scale - min_scale);
            explosion_spawn(&spawn_pt.pos, scale, first, fx_rand_float() * 0.2f, -1);
        }
    }
}

void debris_chunks_spawn_random(Vec3f *origin, f32 radius, s32 min_count, s32 max_count, f32 life_base, f32 life_var, f32 size_base, f32 size_var, f32 spin_base, f32 spin_var, f32 speed_base, f32 speed_var, s32 cone_max_deg, s32 cone_min_deg, u16 chunk_type) {

    PaddedPosB chunk_pos;
    PaddedPosB chunk_vel;
    s32 count;
    s32 i;

    if (g_actor_free_top > max_count * 2 + 10) {
        i = max_count - min_count;
        count = min_count;
        if (i != 0) {
            count += fx_rand_int() % i;
        }
        for (i = count; i > 0; i--) {
            f32 speed;
            f32 life;
            f32 size;
            f32 spin;

            random_cone_dir_offset(&chunk_pos.pos, &chunk_vel.pos, fx_rand_float() * radius, cone_min_deg, cone_max_deg, 0, 0);
            chunk_pos.pos.x += origin->x;
            chunk_pos.pos.y += origin->y;
            chunk_pos.pos.z += origin->z;
            speed = speed_base + fx_rand_float() * speed_var;
            chunk_vel.pos.x *= speed;
            chunk_vel.pos.y *= speed;
            chunk_vel.pos.z *= speed;
            life = life_base + fx_rand_float() * life_var;
            size = size_base + fx_rand_float() * size_var;
            spin = spin_base + fx_rand_float() * spin_var;
            debris_chunk_spawn(&chunk_pos.pos, &chunk_vel.pos, life, size, spin, chunk_type);
        }
    }
}

f32 ground_follow_height(GroundFollowActor *actor, GroundFollowPos *query_pos, s32 include_water) {

    u16 dst_room;
    u16 room_idx;
    GroundFollowPos *actor_pos;
    GroundFollowModel *model;

    if (g_has_heightmap_terrain != 0) {
        if (include_water != 0) {
            return terrain_get_height_with_water(query_pos->x, query_pos->z, 0);
        }
        return terrain_get_height_raw(query_pos->x, query_pos->z, 0);
    }
    if (g_is_indoor_sector_level != 0 && (actor_pos = F5_PTR_GET(actor->pos, GroundFollowPos)) != NULL) {
        if (actor_pos == query_pos) {
            model = F5_PTR_GET(actor->model, GroundFollowModel);
            room_idx = 0xFFFF;
            if (model != NULL) {
                room_idx = model->room_idx;
            }
            return world_get_ground_height(query_pos, room_idx, 0);
        } else {
            sector_coll_slide_move(F5_PTR_GET(actor->model, GroundFollowModel)->room_idx, actor_pos, query_pos, &dst_room, 0, 0, 1);
            return world_get_ground_height(query_pos, dst_room, 0);
        }
    }
    return query_pos->y;
}

static inline f32 ground_follow_height_inline(GroundFollowActorB *actor, GroundFollowPosB *query_pos, s32 include_water) {

    GroundFollowPad room_out;
    u16 room_idx;
    GroundFollowPosB *actor_pos;
    GroundFollowModelB *model;

    if (g_has_heightmap_terrain != 0) {
        if (include_water != 0) {
            return terrain_get_height_with_water(query_pos->x, query_pos->z, 0);
        }
        return terrain_get_height_raw(query_pos->x, query_pos->z, 0);
    }
    if (g_is_indoor_sector_level != 0 && (actor_pos = F5_PTR_GET(actor->pos, GroundFollowPosB)) != NULL) {
        if (actor_pos == query_pos) {
            model = F5_PTR_GET(actor->model, GroundFollowModelB);
            room_idx = 0xFFFF;
            if (model != NULL) {
                room_idx = model->room_idx;
            }
            return world_get_ground_height(query_pos, room_idx, 0);
        } else {
            sector_coll_slide_move(F5_PTR_GET(actor->model, GroundFollowModelB)->room_idx, actor_pos, query_pos, &room_out.val, 0, 0, 1);
            return world_get_ground_height(query_pos, room_out.val, 0);
        }
    }
    return query_pos->y;
}

f32 ground_follow_height_default(GroundFollowActorB *actor, s32 include_water) {
    return ground_follow_height_inline(actor, F5_PTR_GET(actor->pos, GroundFollowPosB), include_water);
}

f32 ground_height_sample(f32 x, f32 z, s32 include_water) {

    if (include_water != 0) {
        return terrain_get_height_with_water(x, z, 0);
    }
    return terrain_get_height_raw(x, z, 0);
}

s32 surface_type_class(s32 proj_type) {
    switch (proj_type) {
        default:
            return 0;
        case PROJ_LASER_PLAYER_0:
        case PROJ_LASER_PLAYER_1:
        case PROJ_LASER_ENEMY_0:
        case PROJ_LASER_ENEMY_1:
        case PROJ_LASER_ALT_0:
        case PROJ_LASER_ALT_1:
            return 1;
        case PROJ_PROTON_BOMB:
        case PROJ_ENEMY_BOMB:
            return 3;
        case PROJ_PROTON_TORPEDO:
        case PROJ_ENEMY_MISSILE:
        case PROJ_CONCUSSION_MISSILE:
        case PROJ_ION_TORPEDO:
        case PROJ_CLUSTER_BOMB:
            return 2;
    }
}

void cloud_puff_pool_free(void) {

    if (F5_PTR_GET(g_cloud_puff_pool, void) != NULL) {
        heap_free(F5_PTR_GET(g_cloud_puff_pool, void));
        F5_PTR_SET(g_cloud_puff_pool, void, NULL);
    }
}

s32 cloud_puff_spawn(Vec3 *origin, s32 owner_id, f32 scale_xz, f32 scale_y, f32 y_off) {

    CloudPuffSpawnArg init_data;
    s32 actor_id;

    if (((CloudPuffPoolCount *)F5_PTR_GET(g_cloud_puff_pool, void)) == NULL) {
        return 0xFFFF;
    }
    init_data.owner_id = owner_id;
    init_data.scale_xz = scale_xz;
    init_data.scale_y = scale_y;
    init_data.pos = *origin;
    init_data.y_off = y_off;
    actor_id = actor_create(&actor_cloud_puff_handler, &init_data, 4, 0xA);
    ((CloudPuffPoolCount *)F5_PTR_GET(g_cloud_puff_pool, void))->active_count++;
    return actor_id;
}

void actor_send_kill_msg(s32 actor_id) {
    actor_send_msg(actor_id, ACTOR_MSG_FX_FADE_OUT, 0);
}

void fx_rand_seed_set(s32 seed) {
    g_fx_rand_seed = seed;
}

void fx_rand_seed_set_alt(s32 seed) {
    g_fx_rand_seed = seed;
}

void fireworks_shutdown(void) {

    ((FireworkStateFree *)g_firework_state)->active = 0;
    heap_free(F5_PTR_GET(((FireworkStateFree *)g_firework_state)->tex_base, void));
}

void firework_spawn(void *pose, f32 duration, Vec3 *scale, void *axis, f32 radius, void *palette) {

    FireworkSpawnArg init_data;

    F5_PTR_SET(init_data.pose, void, pose);
    init_data.duration = duration;
    F5_PTR_SET(init_data.axis, void, axis);
    F5_PTR_SET(init_data.tex, void, palette);
    F5_PTR_SET(init_data.palette, void, palette);
    init_data.scale = *scale;
    init_data.radius = radius;
    init_data.size = 5.0f;
    actor_create(&actor_firework_handler, &init_data, 4, 0xA);
}
