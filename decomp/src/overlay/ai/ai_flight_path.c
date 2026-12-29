/* Merged Pure-C TU: overlay/rs3d/ai_flight_path (33 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "ovl_types.h"

typedef enum AiPathCmpOp {
    AI_PATH_CMP_GE = 0,
    AI_PATH_CMP_GT = 1,
    AI_PATH_CMP_EQ = 2,
    AI_PATH_CMP_NE = 3,
    AI_PATH_CMP_LT = 4,
    AI_PATH_CMP_LE = 5
} AiPathCmpOp;

typedef enum AiPathFlagOp {
    AI_PATH_FLAG_CLEAR  = 0,
    AI_PATH_FLAG_SET    = 1,
    AI_PATH_FLAG_TOGGLE = 2
} AiPathFlagOp;

typedef enum AiPathEventType {
    AI_PATH_EVT_SCRIPT = 17,
    AI_PATH_EVT_SPEED  = 18,
    AI_PATH_EVT_ORIENT = 19
} AiPathEventType;

typedef enum AiPathWaveMode {
    AI_PATH_WAVE_FULL_SINE = 0,
    AI_PATH_WAVE_HALF_SINE = 1
} AiPathWaveMode;

enum {
    AI_PATH_SCRIPT_FLAG_COUNT   = 0x80,
    AI_PATH_SCRIPT_FLAG_MAX_IDX = 0x7F,
    AI_PATH_SCRIPT_BIT_MASK     = 0x1F,
    AI_PATH_REF_TYPE_FLAG       = 2,
    AI_PATH_REF_TYPE_VAR        = 3
};

/* Path orientation transition flags (flags9B / rotFlags) */
enum {
    AI_PATH_ROT_ACTIVE       = 0x01,
    AI_PATH_ROT_BY_DIST      = 0x02,
    AI_PATH_ROT_FROM_SPLINE  = 0x10,
    AI_PATH_ROT_TO_SPLINE    = 0x20,
    AI_PATH_ROT_SPLINE_CLEAR = 0xCF,
    AI_PATH_ROT_HOLD         = 0x40
};

/* Path controller flags (path_flags / flags1AC), boost, HOB, and crash spin masks */
enum {
    AI_PATH_FLAG_FOLLOW_TERRAIN = 0x0004,
    AI_PATH_FLAG_ALIGN_NORMAL   = 0x0010,
    AI_PATH_FLAG_HOVER_MASK     = AI_PATH_FLAG_FOLLOW_TERRAIN | AI_PATH_FLAG_ALIGN_NORMAL,
    AI_PATH_FLAG_LOCK_ORIENT    = 0x0100,
    AI_PATH_BOOST_ACTIVE        = 0x02,
    AI_PATH_HOB_CLEAR_MASK      = 0xFC7F,
    AI_CRASH_SPIN_ROLL          = 0x04,
    AI_CRASH_SPIN_PITCH         = 0x08,
    AI_CRASH_SPIN_MASK          = AI_CRASH_SPIN_ROLL | AI_CRASH_SPIN_PITCH
};

typedef enum AiMoveMode {
    AI_MOVE_STOP         = 0,
    AI_MOVE_PATH         = 1,
    AI_MOVE_WANDER_SPHERE = 2,
    AI_MOVE_WANDER_BOX   = 3,
    AI_MOVE_SLIDE        = 4,
    AI_MOVE_CRASH_SPIRAL = 6
} AiMoveMode;

typedef enum AiBoxWallMask {
    AI_WALL_POS_X       = 1,
    AI_WALL_NEG_X       = 2,
    AI_WALL_POS_Z       = 4,
    AI_WALL_POS_X_POS_Z = 5,
    AI_WALL_NEG_X_POS_Z = 6,
    AI_WALL_NEG_Z       = 8,
    AI_WALL_POS_X_NEG_Z = 9,
    AI_WALL_NEG_X_NEG_Z = 10
} AiBoxWallMask;

typedef enum AiCrashState {
    AI_CRASH_FALLING = 0,
    AI_CRASH_SKIDDING = 1,
    AI_CRASH_SPIRAL  = 2
} AiCrashState;

typedef struct {
    u16 type_hi;
    u16 entry_id;
} EntryId;
typedef struct {
    s32 flagRef;
    s32 varRef;
    u32 cmpOp;
    s32 cmpVal;
    union {
        s32 raw;
        EntryId id;
    } target;
} PathBranchRule;
typedef struct {
    f32 pos;
    s32 tag;
} UpdateWaypoint;
typedef struct {
    u8 pad00[0x10];
    Vec3f origin;                       /* 0x10 */
    s32 numKnots;                       /* 0x1C */
    u8 pad20[0x04];
    F5_PTR_CELL(s32) knots;             /* 0x24 */
    s32 eventCount;                     /* 0x28 */
    F5_PTR_CELL(UpdateWaypoint) events; /* 0x2C */
    s32 occupant_head;                  /* 0x30 */
    u8 pad34[0x10];
    s32 counterId;                      /* 0x44 */
    s32 counterDelta;                   /* 0x48 */
    s32 flagId;                         /* 0x4C */
    s32 flagOp;                         /* 0x50 */
    s32 scriptOff;                      /* 0x54 */
    s32 no_branch_flag;                 /* 0x58 */
    PathBranchRule rules[4];            /* 0x5C */
} UpdatePathDef;
typedef UpdatePathDef PathBranchDef;
typedef UpdatePathDef PathOccupantList;
typedef UpdatePathDef PathAddList;
typedef struct {
    Vec3f pos;          /* 0x00 */
    Vec3f fwd;          /* 0x0C */
    Vec3f up;           /* 0x18 */
    Vec3f vel;          /* 0x24 */
} PathUpdatePose;
typedef PathUpdatePose PathTurbPose;
typedef struct {
    s32 data[12];
} PoseBackup48;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} VecBuf;
typedef struct {
    Quat q;
    u8 pad[0x30];
} QuatBuf;
typedef struct {
    s32 numKnots;       /* 0x00 (ctrl+0x18) */
    F5_PTR_CELL(s32) knots; /* 0x04 (ctrl+0x1C) */
    s32 endVal;         /* 0x08 (ctrl+0x20) */
    Vec3f pos;          /* 0x0C (ctrl+0x24) */
    u8 pad18[0x18];
    Vec3f fwd;          /* 0x30 (ctrl+0x48) */
    Vec3f up;           /* 0x3C (ctrl+0x54) */
    f32 y_offset_init;  /* 0x48 (ctrl+0x60) */
    s32 curSeg;         /* 0x4C (ctrl+0x64) */
} SplineCursor;
typedef struct {
    Vec3f bank;                         /* 0x00 */
    Vec3f groundNorm;                   /* 0x0C */
    SplineCursor spline;                /* 0x18..0x67 */
    s32 splinePrevSeg;                  /* 0x68 */
    F5_PTR_CELL(UpdatePathDef) curPath; /* 0x6C */
    F5_PTR_CELL(UpdatePathDef) nextPath;/* 0x70 */
    f32 speed;                          /* 0x74 */
    f32 curPos;                         /* 0x78 */
    f32 speedStart;                     /* 0x7C */
    f32 speedTarget;                    /* 0x80 */
    f32 speedT;                         /* 0x84 */
    f32 speedRate;                      /* 0x88 */
    u8 speedActive;                     /* 0x8C */
    u8 speedMode;                       /* 0x8D */
    u8 pad8E;
    u8 rotFlags;                        /* 0x8F */
    Quat qStart;                        /* 0x90 */
    Quat qEnd;                          /* 0xA0 */
    f32 rotT;                           /* 0xB0 */
    f32 rotRate;                        /* 0xB4 */
    u8 boostFlags;                      /* 0xB8 */
    u8 padB9[0x03];
    f32 boostT;                         /* 0xBC */
    f32 boostRate;                      /* 0xC0 */
    f32 boostRamp;                      /* 0xC4 */
    f32 boostAmt;                       /* 0xC8 */
    u8 waitFlag;                        /* 0xCC */
    u8 padCD[0x03];
    s32 segCount;                       /* 0xD0 */
    f32 yOffset;                        /* 0xD4 */
    s32 curEventIdx;                    /* 0xD8 */
    f32 nextEventPos;                   /* 0xDC */
    f32 base_y_offset;                  /* 0xE0 */
    f32 turb_amp;                       /* 0xE4 */
    union { f32 f; s32 i; } turb_override;  /* 0xE8 */
    union { f32 f; s32 i; } turb_cur;       /* 0xEC */
    union { f32 f; s32 i; } turb_rate;      /* 0xF0 */
    f32 turb_ramp_time;                 /* 0xF4 */
    f32 turb_rad_step;                  /* 0xF8 */
    f32 turb_ang_step;                  /* 0xFC */
    f32 turb_damp;                      /* 0x100 */
    f32 turb_rad_cur;                   /* 0x104 */
    f32 turb_rad_tgt;                   /* 0x108 */
    union { f32 f; s32 i; } turb_rad_timer; /* 0x10C */
    f32 turb_rad_t;                     /* 0x110 */
    union { f32 f; s32 i; } turb_rad_delta; /* 0x114 */
    f32 turb_rad_start;                 /* 0x118 */
    union { f32 f; s32 i; } turb_ang_cur;   /* 0x11C */
    union { f32 f; s32 i; } turb_ang_tgt;   /* 0x120 */
    union { f32 f; s32 i; } turb_ang_timer; /* 0x124 */
    f32 turb_ang_t;                     /* 0x128 */
    union { f32 f; s32 i; } turb_ang_delta; /* 0x12C */
    f32 turb_ang_start;                 /* 0x130 */
    Vec3f prevVel;                      /* 0x134 */
    Quat curQuat;                       /* 0x140 */
    f32 maxSlerp;                       /* 0x150 */
    Vec3f worldPos;                     /* 0x154 */
    f32 rollRadius;                     /* 0x160 */
    f32 rollAngle;                      /* 0x164 */
    f32 bobAngle;                       /* 0x168 */
    f32 bobAmp;                         /* 0x16C */
    f32 bobT;                           /* 0x170 */
    f32 bobRate;                        /* 0x174 */
    f32 bobRamp;                        /* 0x178 */
    f32 waveAmp;                        /* 0x17C */
    f32 waveRate;                       /* 0x180 */
    f32 waveT;                          /* 0x184 */
    u8 waveMode;                        /* 0x188 */
    u8 waveActive;                      /* 0x189 */
    u8 pad18A[0x02];
    union {
        f32 f;
        s32 i;
    } pitchRate;                        /* 0x18C */
    f32 pitchT;                         /* 0x190 */
    u8 trail_r;                         /* 0x194 */
    u8 trail_g;                         /* 0x195 */
    u8 trail_b;                         /* 0x196 */
    u8 pad197;
    s32 trail_param;                    /* 0x198 */
    f32 trail_width;                    /* 0x19C */
} PathUpdateCtrl;
typedef struct {
    f32 wave_amp;
    f32 wave_rate;
    f32 wave_t;
    u8 wave_mode;
    u8 wave_active;
} WaveMotionSub;
typedef PathUpdateCtrl PathBranchCtrl;
typedef PathUpdateCtrl PathTurbCtrl;
typedef struct {
    u8 pad00[0x08];
    u32 flags08;                        /* 0x08 */
    PathUpdateCtrl ctrl;                /* 0x0C..0x1AC */
    u16 path_flags;                     /* 0x1AC */
    u8 move_mode;                       /* 0x1AE */
    u8 saved_mode;                      /* 0x1AF */
    u8 pad1B0[0x7C];
    s32 objId;                          /* 0x22C */
    F5_PTR_CELL(void) spawn_def;        /* 0x230 */
    union {
        PathUpdatePose p;
        PoseBackup48 raw;
    } pose;                             /* 0x234..0x264 */
    f32 reticle_alpha;                  /* 0x264 */
} PathUpdateActor;
typedef PathUpdateActor EventPathActor;
typedef PathUpdateActor PathAddActor;
typedef struct {
    s32 path_ref;
    f32 speed;
    s32 wait_flag_ref;
    u8 padC[4];
    f32 roll_radius;
    f32 roll_angle;
    f32 start_progress;
    f32 y_offset;
    f32 hover_height;
} ScriptPathCfg;
typedef struct {
    u16 type;           /* 0x00 */
    u8 pad2[0x1A];
    f32 rotX;           /* 0x1C */
    f32 rotY;           /* 0x20 */
    f32 rotZ;           /* 0x24 */
    u8 pad28[0x40];
    s32 condFlag;       /* 0x68 */
    s32 condCounter;    /* 0x6C */
    s32 condMin;        /* 0x70 */
    union {
        s32 i;
        f32 f;
    } arg_a;            /* 0x74 */
    s32 arg_b;          /* 0x78 */
    union {
        s32 i;
        f32 f;
    } arg_c;            /* 0x7C */
    s32 arg_d;          /* 0x80 */
    s32 scriptOff;      /* 0x84 */
} PathEventDef;
typedef struct {
    u8 pad00[0x10];
    Vec3f normal;
    u8 pad1C[0x24];
} TerrainNormalHit;
typedef struct {
    u8 pad00[0x08];
    u16 flags08;        /* 0x08 */
    u8 pad0A[0x04];
    u16 sector_id;      /* 0x0E */
} PathHobInst;
typedef PathHobInst SectorHobInst;
typedef struct {
    u8 pad00[0x08];
    F5_PTR_CELL(void) pose;          /* 0x08 */
    F5_PTR_CELL(PathHobInst) sub0C;  /* 0x0C */
    u8 pad10[4];
    s32 actor_id;                    /* 0x14 */
} PathActorEntry;
typedef struct {
    s32 proj_id;
    s32 attacker_id;
    s16 weapon_type;
    u8 padA[0x16];
} EvadeThreatMsg;
typedef struct {
    f32 boost_amt;
    f32 boost_dur;
    f32 bob_amp;
    f32 bob_dur;
} EvadeScriptCfg;
typedef struct {
    u8 pad0[0x10];
    Vec3f origin;       /* 0x10 (sphere center or box minPos) */
    f32 radius;         /* 0x1C */
    u8 pad20[0x8];
    Vec3f size;         /* 0x28 */
} WanderBounds;
typedef struct {
    Vec3f targetDir;        /* 0x00 */
    f32 turn_speed;         /* 0x0C */
    f32 turnRate;           /* 0x10 */
    f32 speed;              /* 0x14 */
    f32 timer;              /* 0x18 */
    f32 wander_ang_base;    /* 0x1C */
    f32 wander_ang_var;     /* 0x20 */
    f32 wander_time_base;   /* 0x24 */
    f32 wander_time_var;    /* 0x28 */
    f32 wander_turn_spd;    /* 0x2C */
    F5_PTR_CELL(WanderBounds) zone; /* 0x30 */
    u8 turning;             /* 0x34 */
    u8 turn_done;           /* 0x35 */
} WanderSub;
typedef struct {
    u8 pad0[0xC];
    WanderSub sub;          /* 0x0C..0x44 */
    u8 pad44[0x168];
    u16 flags;              /* 0x1AC */
    u8 move_mode;           /* 0x1AE */
    u8 pad1AF[0x7D];
    s32 id;                 /* 0x22C */
} WanderActor;
typedef struct {
    u16 prev;
    u16 next;
    s32 actor_id;
} PathOccupantNode;
typedef struct {
    u32 max_occupants;
    u8 pad4[0x14];
    u32 path_count;
    F5_PTR_CELL(UpdatePathDef *) paths;
} LevelPathData;
typedef struct {
    Vec3f center;
    f32 radiusSq;
} PathSphere;
typedef struct {
    u8 done;        /* 0x00 (0x0C) */
    u8 state;       /* 0x01 (0x0D) */
    u32 flags;      /* 0x04 (0x10) */
    f32 timer;      /* 0x08 (0x14) */
    u8 padC[0x10];
    Vec3f axis;     /* 0x1C (0x28) */
    s32 sfxHandle;  /* 0x28 (0x34) */
    s32 aux_emitter;/* 0x2C (0x38) */
} CrashSub;
typedef struct {
    u8 pad0[0xC];
    CrashSub sub;   /* 0x0C..0x3C */
    u8 pad3C[0x1AE - 0x3C];
    u8 move_mode;   /* 0x1AE */
    u8 pad1AF[0x22C - 0x1AF];
    s32 id;         /* 0x22C */
    u8 pad230[4];
    PathUpdatePose pose; /* 0x234 */
} CrashActor;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(PathUpdatePose) camTr;
} CrashPlayerShip;

extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern u32 g_script_flags[];
extern s32 g_script_vars[];
extern s32 g_player_actor_id;
extern F5_PTR_CELL(LevelPathData) g_level_data;
extern u16 g_path_occupant_free_head;
extern F5_PTR_CELL(CrashPlayerShip) g_player_ship;

extern ScriptPathCfg *level_obj_get_ai_data(s32);
extern s32 ai_difficulty_to_index(s32);
extern f32 fx_rand_float(void);
extern f32 __cosf(f32);
extern f32 float_fmod_wrap(f32, f32);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void quat_slerp_step(Quat *, Quat *, f32, Quat *);
extern void sincos_rotate_buffer_apply(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void rot_matrix_angle_scaled_call(void *, f32);
extern void matrix_to_quat(void *, Quat *);
extern f32 sinf(f32);
extern f32 terrain_get_height_with_water(f32, f32, TerrainNormalHit *);
extern EvadeScriptCfg *level_obj_get_path_data(void *);
extern void mem_zero_dcache(void *, s32);
extern void trigger_volume_update(void *, void *);
extern void actor_coll_slide_move(s32, void *, void *, f32, f32);
extern s32 fx_rand_int(void);
extern f32 terrain_get_height_raw(f32, f32, s32);
extern void *heap_alloc(u32, s32);
extern void explosion_spawn_delayed_burst(Vec3f *, s32, f32, f32, f32, f32, s32);
extern s32 debris_trail_emitter_create(s32, Vec3f *, f32, f32, f32);
extern void particle_emitter_destroy(s32);
extern s32 smoke_trail_emitter_spawn(Vec3f *, s32, f32, f32, f32, f32);
extern void vec3_normalize_copy(Vec3f *, Vec3f *);
extern void random_cone_dir(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void debris_chunk_spawn(Vec3f *, Vec3f *, f32, f32, f32, s32);
extern f32 math_atan2_pos(f32, f32);
extern void mtx34_rotate_vec3(f32 (*)[4], Vec3f *, VecBuf *);
extern void mtx_inverse_3x3(f32 (*)[4], f32 (*)[4]);
extern f32 __sinf(f32);
extern void pose_to_mtx34_scaled(f32 (*)[4], void *, f32);
extern void sector_coll_slide_move(u16, f32 *, f32 *, u16 *, f32, void *, s32);
extern void quat_to_matrix_convert(void *, void *);
extern void matrix_scatter_copy_orthonormalize(void *, void *);
void ai_path_trigger_event(PathUpdateActor *ai_state, s32 event_id);
void ai_wander_sphere_update(WanderActor *ai_state, f32 dt);
void ai_wander_box_update(WanderActor *ai_state, f32 dt);
void ai_path_occupant_remove(UpdatePathDef *path_list, PathUpdateActor *ai_state);
void ai_crash_spiral_update(CrashActor *ai_state, f32 dt);
void ai_path_update_flags(PathUpdateActor *ai_state, u16 set_flags, u16 clear_flags);
void ai_path_set_speed(PathUpdateActor *ai_state, f32 target_speed, f32 ramp_span, s32 by_distance);
f32 ai_path_set_hover_height(PathUpdateActor *ai_state, f32 hover_offset);
void ai_path_occupant_add(UpdatePathDef *path_list, PathUpdateActor *ai_state);
void ai_movement_update_sector(PathUpdateActor *ai_state, Vec3f *prev_pos);
void pose_set_from_quat(void *pose_out, void *quat_in);
void quat_from_fwd_up(f32 *out_quat, f32 *fwd, f32 *up);

extern void *actor_get_pose(u32);
extern void spline_eval_bspline(void *, void *, f32);
extern void quat_from_cardinal_axis_angle(void *, u8, f32);
extern void *level_obj_get_by_index(u16);
extern void quat_from_unit_axis_angle(void *, void *, f32);
extern void quat_rotate_vector(void *, void *, void *);
extern f32 vec3_length(void *);
extern f32 vec3_normalize(void *);
extern void basis_orthonormalize(void *);
extern s32 script_eval_rules(void *, s32, void *, void *);
extern void drive_trig_pair_step(void *, void *, f32);
extern PathActorEntry *actor_get_entry(s32);
extern F5_PTR_CELL(u8) g_path_occupant_nodes;
extern void *hob_inst_get_bounds(void *);

static __inline__ void vec3_add(Vec3f *out, Vec3f *a, Vec3f *b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void vec3_copy(Vec3f *out, Vec3f *in) {
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void vec3_cross_inline(Vec3f *out, Vec3f *a, Vec3f *b) {
    out->x = a->y * b->z - b->y * a->z;
    out->y = b->x * a->z - a->x * b->z;
    out->z = a->x * b->y - b->x * a->y;
}

s32 ai_path_attach_ex(PathUpdateActor *ai_state, UpdatePathDef *path_def, f32 speed, f32 start_progress, f32 roll_radius, f32 roll_angle, f32 y_offset, u8 reset_state) {

    PathUpdateCtrl *sub = &ai_state->ctrl;
    PathUpdatePose *pose;
    f32 zero;

    ai_state->saved_mode = 1;
    ai_state->move_mode = 1;
    sub->spline.numKnots = path_def->numKnots;
    F5_PTR_SET(sub->curPath, UpdatePathDef, path_def);
    F5_PTR_SET(sub->nextPath, UpdatePathDef, NULL);
    F5_PTR_STORE(&sub->segCount, void, NULL);
    F5_PTR_SET(sub->spline.knots, s32, F5_PTR_GET(path_def->knots, s32));
    {
        s32 cnt = path_def->numKnots;
        {
            s32 end_knot = F5_PTR_GET(path_def->knots, s32)[cnt - 2];
            zero = 0.0f;
            sub->bank.z = zero;
            sub->bank.y = zero;
            sub->spline.y_offset_init = y_offset;
            sub->bank.x = zero;
            sub->groundNorm.z = zero;
            sub->groundNorm.x = zero;
            sub->groundNorm.y = 1.0f;
            sub->speedTarget = speed;
            sub->speedStart = speed;
            sub->speed = speed;
            sub->trail_width = zero;
            sub->spline.curSeg = 0;
            sub->splinePrevSeg = -1;
            sub->speedActive = 0;
            sub->rotFlags = 0;
            sub->boostFlags = 0;
            sub->spline.endVal = end_knot;
        }
    }
    sub->trail_r = 0;
    sub->trail_b = 0;

    if (start_progress > 1.0f) {
        sub->curPos = zero;
    } else {
        sub->curPos = start_progress * ((f32 *)F5_PTR_GET(ai_state->ctrl.spline.knots, s32))[ai_state->ctrl.spline.numKnots - 3];
    }

    if (path_def->eventCount != 0) {
        sub->nextEventPos = F5_PTR_GET(path_def->events, UpdateWaypoint)[0].pos;
    } else {
        sub->nextEventPos = 1e7f;
    }
    {
        u32 actor_id = ai_state->objId;
        sub->curEventIdx = 0;
        sub->base_y_offset = y_offset;
        sub->yOffset = 0.0f;
        pose = actor_get_pose(actor_id);
    }
    spline_eval_bspline(&sub->spline, &sub->spline.pos, sub->curPos);

    vec3_add(&pose->pos, &sub->spline.pos, &F5_PTR_GET(sub->curPath, UpdatePathDef)->origin);
    vec3_copy(&pose->fwd, &sub->spline.fwd);
    vec3_cross_inline(&pose->up, &sub->spline.fwd, &sub->spline.up);

    if (reset_state != 0) {
        f32 z2;
        sub->turb_amp = 0.0f;
        z2 = sub->turb_amp;
        sub->turb_override.i = 0;
        sub->turb_cur.i = 0;
        sub->turb_rate.i = 0;
        sub->turb_rad_timer.i = 0;
        sub->turb_ang_cur.i = 0;
        sub->turb_ang_tgt.i = 0;
        sub->turb_ang_timer.i = 0;
        sub->turb_rad_delta.i = 0;
        sub->turb_ang_delta.i = 0;
        sub->turb_ramp_time = 2.0f;
        sub->turb_rad_step = 0.05f;
        sub->turb_ang_step = 0.022f;
        sub->turb_rad_cur = 0.5f;
        sub->turb_rad_tgt = 0.5f;
        quat_from_cardinal_axis_angle(&sub->curQuat, 2, z2);
        sub->prevVel.x = z2;
        sub->prevVel.y = z2;
        sub->prevVel.z = z2;
        sub->turb_damp = z2;
        sub->rollRadius = roll_radius;
        sub->maxSlerp = 360.0f;
        sub->rollAngle = roll_angle;
        sub->worldPos = pose->pos;
        sub->bobAmp = z2;
        sub->waveActive = 0;
        sub->waveT = z2;
        sub->waveAmp = z2;
    }

    sub->pitchRate.i = 0;
    *(s32 *)&sub->pitchT = 0;
    ai_path_occupant_add(F5_PTR_GET(sub->curPath, UpdatePathDef), ai_state);

    while (sub->curPos >= sub->nextEventPos) {
        u16 *ev = level_obj_get_by_index(F5_U32_LO16(&F5_PTR_GET(F5_PTR_GET(sub->curPath, UpdatePathDef)->events, UpdateWaypoint)[sub->curEventIdx].tag));
        if (ev != NULL && *ev == AI_PATH_EVT_ORIENT) {
            ai_path_trigger_event(ai_state, F5_PTR_GET(F5_PTR_GET(sub->curPath, UpdatePathDef)->events, UpdateWaypoint)[sub->curEventIdx].tag);
        }
        {
            UpdatePathDef *cur_path = F5_PTR_GET(sub->curPath, UpdatePathDef);
            s32 next_idx = sub->curEventIdx + 1;
            s32 event_cnt = cur_path->eventCount;
            sub->curEventIdx = next_idx;
            if (next_idx < event_cnt) {
                sub->nextEventPos = F5_PTR_GET(cur_path->events, UpdateWaypoint)[next_idx].pos;
            } else {
                sub->nextEventPos = 1000000.0f;
            }
        }
    }
    return 1;
}

s32 ai_path_init_from_script(PathUpdateActor *ai_state, s32 spawn_def) {

    f32 scale = 10.0f;
    PathUpdateCtrl *sub;
    ScriptPathCfg *cfg;

    if (g_is_indoor_sector_level != 0) {
        scale = 1.0f;
    }
    cfg = level_obj_get_ai_data(spawn_def);
    sub = &ai_state->ctrl;
    if (cfg != NULL) {
        f32 path_speed = cfg->speed * scale;
        f32 roll_radius = cfg->roll_radius * scale;
        s32 path_ref = cfg->path_ref;
        f32 start_progress = cfg->start_progress;
        f32 roll_angle = cfg->roll_angle;
        f32 y_offset = cfg->y_offset;
        s32 attached;
        s32 has_id = 0;

        if (path_ref != 0) {
            has_id = (path_ref & INVALID_IDX_U16) != INVALID_IDX_U16;
        }
        if (has_id != 0) {
            UpdatePathDef *path_def = level_obj_get_by_index(path_ref & INVALID_IDX_U16);
            if (path_def != NULL) {
                attached = ai_path_attach_ex(ai_state, path_def, path_speed, start_progress, roll_radius, roll_angle, y_offset, 1) != 0;
            } else {
                attached = 0;
            }
        } else {
            attached = 0;
        }
        if (attached != 0) {
            s32 wait_ref;
            s32 wait_flag;
            if (cfg->hover_height != 0.0f && g_has_heightmap_terrain != 0) {
                ai_path_update_flags(ai_state, AI_PATH_FLAG_HOVER_MASK, 0);
                ai_path_set_hover_height(ai_state, cfg->hover_height * scale);
            }
            wait_ref = cfg->wait_flag_ref;
            if (wait_ref != 0 && (u16)wait_ref != INVALID_IDX_U16) {
                if ((wait_ref >> 16) == AI_PATH_REF_TYPE_FLAG) {
                    wait_flag = wait_ref & AI_PATH_SCRIPT_FLAG_MAX_IDX;
                } else {
                    wait_flag = (wait_ref & AI_PATH_SCRIPT_FLAG_MAX_IDX) + AI_PATH_SCRIPT_FLAG_COUNT;
                }
            } else {
                wait_flag = 0;
            }
            sub->waitFlag = wait_flag;
            if ((u8)wait_flag != 0) {
                sub->speedTarget = sub->speed;
                sub->speedStart = sub->speed = 0.0f;
            }
            return 1;
        }
    }
    return 0;
}

static __inline__ s32 get_flag_bit(s32 fidx) {
    return (g_script_flags[(fidx >> 5) & 3] & (1 << (fidx & AI_PATH_SCRIPT_BIT_MASK))) != 0;
}

static __inline__ s32 ref_is_valid(s32 ref) {
    return ref != 0 && (ref & INVALID_IDX_U16) != INVALID_IDX_U16;
}

s32 ai_path_select_next_branch(void *unused_actor, PathUpdateCtrl *branch_ctrl) {

    UpdatePathDef *branch_def = F5_PTR_GET(branch_ctrl->curPath, UpdatePathDef);
    PathBranchRule *rule;
    s32 matched;
    s32 i;
    s32 fallback_count;
    s32 idx;
    union {
        s32 raw;
        EntryId id;
    } fallbacks[4];

    if (branch_def->no_branch_flag != 0) {
        return 0;
    }

    rule = branch_def->rules;
    matched = 0;
    i = 0;
    fallback_count = 0;
    for (; i < 4; i++, rule++) {
        if (ref_is_valid(rule->target.raw)) {
            s32 fref = rule->flagRef;
            s32 is_var;
            s32 vref;

            if (fref != 0 && (fref & INVALID_IDX_U16) != INVALID_IDX_U16) {
                if ((fref >> 16) == AI_PATH_REF_TYPE_FLAG) {
                    idx = fref & AI_PATH_SCRIPT_FLAG_MAX_IDX;
                } else {
                    idx = (fref & AI_PATH_SCRIPT_FLAG_MAX_IDX) + AI_PATH_SCRIPT_FLAG_COUNT;
                }
            } else {
                idx = 0;
            }

            if (idx != 0) {
                s32 ok;
                if (idx >= 1 && idx < AI_PATH_SCRIPT_FLAG_COUNT) {
                    ok = get_flag_bit(idx);
                } else {
                    ok = ai_difficulty_to_index(idx - AI_PATH_SCRIPT_FLAG_COUNT);
                }
                if (!ok) {
                    continue;
                }
                matched = 1;
            }

            vref = rule->varRef;
            is_var = (vref != 0 && (vref & INVALID_IDX_U16) != INVALID_IDX_U16 && (vref >> 16) == AI_PATH_REF_TYPE_VAR);
            if (is_var) {
                idx = vref & AI_PATH_SCRIPT_FLAG_MAX_IDX;
            } else {
                idx = 0;
            }

            if (idx != 0) {
                idx = g_script_vars[idx & AI_PATH_SCRIPT_FLAG_MAX_IDX];
                switch (rule->cmpOp) {
                case AI_PATH_CMP_GE:
                    matched = (idx >= rule->cmpVal);
                    break;
                case AI_PATH_CMP_GT:
                    matched = (idx > rule->cmpVal);
                    break;
                case AI_PATH_CMP_EQ:
                    matched = (idx == rule->cmpVal);
                    break;
                case AI_PATH_CMP_NE:
                    matched = (idx != rule->cmpVal);
                    break;
                case AI_PATH_CMP_LT:
                    matched = (idx < rule->cmpVal);
                    break;
                case AI_PATH_CMP_LE:
                    matched = (idx <= rule->cmpVal);
                    break;
                }
                if (!matched) {
                    continue;
                }
            }

            if (matched) {
                UpdatePathDef *res = level_obj_get_by_index(rule->target.id.entry_id);
                F5_PTR_SET(branch_ctrl->nextPath, UpdatePathDef, res);
                if (res != NULL) {
                    return 1;
                }
                matched = 0;
            } else {
                fallbacks[fallback_count].raw = rule->target.raw;
                fallback_count++;
            }
        }
    }

    if (fallback_count > 0) {
        UpdatePathDef *res;
        idx = (s32)(fx_rand_float() * (f32)fallback_count);
        if (idx >= fallback_count) {
            idx = fallback_count - 1;
        }
        res = level_obj_get_by_index(fallbacks[idx].id.entry_id);
        F5_PTR_SET(branch_ctrl->nextPath, UpdatePathDef, res);
        if (res != NULL) {
            return 1;
        }
    }

    F5_PTR_SET(branch_ctrl->nextPath, UpdatePathDef, F5_PTR_GET(branch_ctrl->curPath, UpdatePathDef));
    return 1;
}

void ai_path_update_turbulence(void *ai_state, PathUpdateCtrl *turb, PathUpdatePose *pose, f32 dt) {

    QuatBuf roll_quat;
    VecBuf turb_offset;
    VecBuf local_offset;
    VecBuf vel_delta;
    VecBuf eff_vel;
    VecBuf turn_axis;
    QuatBuf turn_quat;
    QuatBuf slerp_quat;

    if (turb->turb_amp != 0.0f || turb->turb_override.f != 0.0f || turb->turb_cur.f != 0.0f) {
        {
            f32 target = (turb->turb_override.f == 0.0f) ? turb->turb_amp : turb->turb_override.f;
            if (turb->turb_cur.f != target) {
                if (turb->turb_rate.f == 0.0f) {
                    if (turb->turb_ramp_time != 0.0f) {
                        turb->turb_rate.f = fabsf(target - turb->turb_cur.f) / turb->turb_ramp_time;
                    } else {
                        turb->turb_rate.f = 100000.0f;
                    }
                }
                if (turb->turb_cur.f < target) {
                    turb->turb_cur.f += turb->turb_rate.f * dt;
                    if (turb->turb_cur.f > target - 0.01f) {
                        turb->turb_cur.f = target;
                        turb->turb_rate.f = 0.0f;
                    }
                } else {
                    turb->turb_cur.f -= turb->turb_rate.f * dt;
                    if (turb->turb_cur.f < target + 0.01f) {
                        turb->turb_cur.f = target;
                        turb->turb_rate.f = 0.0f;
                    }
                }
            }
        }

        turb->turb_rad_timer.f -= dt;
        if (turb->turb_rad_timer.f <= 0.0f) {
            f32 delta;
            turb->turb_rad_timer.f = 120.0f;
            delta = fabsf(2.0f * (fx_rand_float() - 0.5f) * 0.4f) + 0.1f;
            if (turb->turb_rad_delta.f > 0.0f) {
                turb->turb_rad_tgt -= delta;
                if (turb->turb_rad_tgt < 0.0f) {
                    turb->turb_rad_tgt = 0.0f;
                }
            } else {
                turb->turb_rad_tgt += delta;
                if (turb->turb_rad_tgt > 1.0f) {
                    turb->turb_rad_tgt = 1.0f;
                }
            }
            turb->turb_rad_t = 0.0f;
            turb->turb_rad_start = turb->turb_rad_cur;
            turb->turb_rad_delta.f = turb->turb_rad_tgt - turb->turb_rad_cur;
        }

        if (turb->turb_rad_cur != turb->turb_rad_tgt) {
            turb->turb_rad_t += turb->turb_rad_step * (turb->speed * 0.25f);
            if (turb->turb_rad_t >= 1.0f) {
                turb->turb_rad_cur = turb->turb_rad_tgt;
                turb->turb_rad_timer.f = 0.0f;
            } else {
                turb->turb_rad_cur = turb->turb_rad_start + (1.0f - __cosf(turb->turb_rad_t * PI_F)) * 0.5f * turb->turb_rad_delta.f;
            }
        } else {
            turb->turb_rad_timer.f = 0.0f;
        }

        turb->turb_ang_timer.f -= dt;
        if (turb->turb_ang_timer.f <= 0.0f) {
            f32 range = 170.0f;
            f32 cur_delta = turb->turb_ang_delta.f;
            f32 diff;
            turb->turb_ang_timer.f = 120.0f;
            {
                f32 min_step = 10.0f;
                if (cur_delta < 0.0f) {
                    diff = fabsf(2.0f * (fx_rand_float() - 0.5f) * range) + min_step;
                } else {
                    diff = -(fabsf(2.0f * (fx_rand_float() - 0.5f) * range) + min_step);
                }
                diff *= turb->speed * 0.25f;
                turb->turb_ang_tgt.f = float_fmod_wrap(turb->turb_ang_cur.f + diff + 360.0f, 360.0f);
            }
            turb->turb_ang_t = 0.0f;
            diff = fabsf(turb->turb_ang_tgt.f - turb->turb_ang_cur.f);
            turb->turb_ang_start = turb->turb_ang_cur.f;
            if (diff > 180.0f) {
                diff = 360.0f - diff;
            }
            range = float_fmod_wrap(turb->turb_ang_cur.f + diff, 360.0f);
            if (range < turb->turb_ang_tgt.f - 1.0f || range > turb->turb_ang_tgt.f + 1.0f) {
                diff = -diff;
            }
            turb->turb_ang_delta.f = diff;
        }

        if (turb->turb_ang_cur.f != turb->turb_ang_tgt.f) {
            turb->turb_ang_t += turb->turb_ang_step;
            if (turb->turb_ang_t >= 1.0f) {
                turb->turb_ang_cur.f = turb->turb_ang_tgt.f;
                turb->turb_ang_timer.f = 0.0f;
            } else {
                turb->turb_ang_cur.f = turb->turb_ang_start + (1.0f - __cosf(turb->turb_ang_t * PI_F)) * 0.5f * turb->turb_ang_delta.f;
            }
        } else {
            turb->turb_ang_timer.f = 0.0f;
        }

        turb->turb_ang_cur.f = float_fmod_wrap(turb->turb_ang_cur.f, 360.0f);

        {
            f32 damp;
            local_offset.v.x = 0.0f;
            local_offset.v.y = __cosf(turb->turb_rad_cur * PI_F) * turb->turb_cur.f;
            damp = turb->bank.z * (turb->turb_damp * (turb->speed * 0.25f));
            if (damp < 90.0f) {
                local_offset.v.y *= __cosf(damp * DEG2RAD_F);
            } else {
                local_offset.v.y = 0.0f;
            }
            local_offset.v.z = 0.0f;
            local_offset.v.y *= turb->speed * 0.25f;
        }

        quat_from_unit_axis_angle(&roll_quat, &pose->fwd, -turb->turb_ang_cur.f);
        quat_rotate_vector(&roll_quat, &local_offset.v, &turb_offset.v);

        pose->pos.x += turb_offset.v.x;
        pose->pos.y += turb_offset.v.y;
        pose->pos.z += turb_offset.v.z;

        eff_vel.v.x = pose->vel.x + turb_offset.v.x;
        eff_vel.v.y = pose->vel.y + turb_offset.v.y;
        eff_vel.v.z = pose->vel.z + turb_offset.v.z;

        vel_delta.v.x = eff_vel.v.x - turb->prevVel.x;
        vel_delta.v.y = eff_vel.v.y - turb->prevVel.y;
        vel_delta.v.z = eff_vel.v.z - turb->prevVel.z;

        turb->prevVel.x = eff_vel.v.x;
        turb->prevVel.y = eff_vel.v.y;
        turb->prevVel.z = eff_vel.v.z;

        if (vec3_length(&eff_vel.v) > 0.00001f && vec3_length(&vel_delta.v) > 0.00001f) {
            f32 turn_ang;
            vec3_normalize(&eff_vel.v);
            vec3_normalize(&vel_delta.v);
            vec3_cross(&turn_axis.v, &vel_delta.v, &pose->fwd);
            turn_ang = math_acos_via_asin_complement(three_component_dot_product(&eff_vel.v, &pose->fwd)) * RAD2DEG_F;
            turn_ang *= turb->speed * 0.25f;
            quat_from_unit_axis_angle(&turn_quat, &turn_axis.v, -turn_ang);
            if (turb->maxSlerp < turn_ang) {
                quat_slerp_step(&turb->curQuat, &turn_quat.q, turb->maxSlerp / turn_ang, &slerp_quat.q);
                turn_quat.q = slerp_quat.q;
            }
            turb->curQuat = turn_quat.q;
            quat_rotate_vector(&turn_quat, &pose->fwd, &vel_delta.v);
            pose->fwd = vel_delta.v;
            quat_rotate_vector(&turn_quat, &pose->up, &vel_delta.v);
            pose->up = vel_delta.v;
            basis_orthonormalize(pose);
        }
    } else {
        quat_from_cardinal_axis_angle(&turb->curQuat, 2, 0.0f);
        turb->prevVel.x = 0.0f;
        turb->prevVel.y = 0.0f;
        turb->prevVel.z = 0.0f;
    }
}

static __inline__ s32 is_id_type(s32 ref_id, s32 type) {
    s32 ok = 0;
    if (ref_id != 0 && (ref_id & INVALID_IDX_U16) != INVALID_IDX_U16) {
        s32 hi = ref_id >> 16;
        ok = (hi == type);
    }
    return ok;
}

static __inline__ s32 check_flag(s32 flag_id) {
    if (flag_id >= 1 && flag_id < AI_PATH_SCRIPT_FLAG_COUNT) {
        return (g_script_flags[(flag_id >> 5) & 3] & (1 << (flag_id & AI_PATH_SCRIPT_BIT_MASK))) != 0;
    }
    return ai_difficulty_to_index(flag_id - AI_PATH_SCRIPT_FLAG_COUNT);
}

static __inline__ s32 get_flag_idx(s32 ref_id) {
    if (ref_id != 0 && (ref_id & INVALID_IDX_U16) != INVALID_IDX_U16) {
        if ((ref_id >> 16) == AI_PATH_REF_TYPE_FLAG) {
            return ref_id & AI_PATH_SCRIPT_FLAG_MAX_IDX;
        }
        return (ref_id & AI_PATH_SCRIPT_FLAG_MAX_IDX) + AI_PATH_SCRIPT_FLAG_COUNT;
    }
    return 0;
}

static __inline__ s32 get_counter_idx(s32 ref_id) {
    s32 is_var = (ref_id != 0 && (ref_id & INVALID_IDX_U16) != INVALID_IDX_U16 && (ref_id >> 16) == AI_PATH_REF_TYPE_VAR);
    if (is_var) {
        return ref_id & AI_PATH_SCRIPT_FLAG_MAX_IDX;
    }
    return 0;
}

static __inline__ s32 get_counter(s32 idx) {
    return g_script_vars[idx & AI_PATH_SCRIPT_FLAG_MAX_IDX];
}

static __inline__ void set_flag(s32 id, s32 op) {
    u32 bit_idx = is_id_type(id, AI_PATH_REF_TYPE_FLAG) ? (id & AI_PATH_SCRIPT_FLAG_MAX_IDX) : 0;
    if (bit_idx != 0) {
        switch (op) {
        case AI_PATH_FLAG_CLEAR:
            g_script_flags[bit_idx >> 5] &= ~(1 << (bit_idx & AI_PATH_SCRIPT_BIT_MASK));
            break;
        case AI_PATH_FLAG_SET:
            g_script_flags[bit_idx >> 5] |= (1 << (bit_idx & AI_PATH_SCRIPT_BIT_MASK));
            break;
        case AI_PATH_FLAG_TOGGLE:
            g_script_flags[bit_idx >> 5] ^= (1 << (bit_idx & AI_PATH_SCRIPT_BIT_MASK));
            break;
        }
    }
}

static __inline__ void add_counter(s32 id, s32 delta) {
    s32 dst_cnt = get_counter_idx(id);
    if (dst_cnt != 0) {
        g_script_vars[dst_cnt] += delta;
    }
}

void ai_path_trigger_event(PathUpdateActor *ai_state, s32 event_id) {

    u8 rot_mtx[0x3C];
    PathEventDef *ev = level_obj_get_by_index(event_id);
    s32 idx;

    if (ev == NULL) {
        return;
    }

    idx = get_flag_idx(ev->condFlag);
    if (idx != 0) {
        if (check_flag(idx) == 0) {
            return;
        }
    }

    idx = get_counter_idx(ev->condCounter);
    if (idx != 0) {
        if (get_counter(idx) < ev->condMin) {
            return;
        }
    }

    switch (ev->type) {
    case AI_PATH_EVT_SCRIPT:
        set_flag(ev->arg_a.i, ev->arg_b);
        add_counter(ev->arg_c.i, ev->arg_d);
        if (ev->scriptOff != 0) {
            script_eval_rules((u8 *)ev + ev->scriptOff, 1, ev, F5_PTR_GET(ai_state->spawn_def, void));
        }
        break;

    case AI_PATH_EVT_SPEED: {
        f32 spd;
        if (ev->arg_b != 0) {
            spd = ai_state->ctrl.speed * ev->arg_a.f;
        } else {
            if (g_is_indoor_sector_level != 0) {
                spd = ev->arg_a.f;
            } else {
                spd = ev->arg_a.f * 10.0f;
            }
        }
        if (ev->arg_d == 0) {
            ai_path_set_speed(ai_state, spd, ev->arg_c.f, 0);
        } else {
            for (idx = ai_state->ctrl.curEventIdx; idx < F5_PTR_GET(ai_state->ctrl.curPath, UpdatePathDef)->eventCount; idx++) {
                if (F5_PTR_GET(F5_PTR_GET(ai_state->ctrl.curPath, UpdatePathDef)->events, UpdateWaypoint)[idx].tag == ev->arg_d) {
                    break;
                }
            }
            if (idx < F5_PTR_GET(ai_state->ctrl.curPath, UpdatePathDef)->eventCount) {
                ai_path_set_speed(ai_state, spd, F5_PTR_GET(F5_PTR_GET(ai_state->ctrl.curPath, UpdatePathDef)->events, UpdateWaypoint)[idx].pos, 1);
            }
        }
        break;
    }

    case AI_PATH_EVT_ORIENT:
        if (ev->arg_b == 0) {
            ai_state->ctrl.qStart.x = ai_state->ctrl.qEnd.x;
            ai_state->ctrl.qStart.y = ai_state->ctrl.qEnd.y;
            ai_state->ctrl.qStart.z = ai_state->ctrl.qEnd.z;
            ai_state->ctrl.qStart.w = ai_state->ctrl.qEnd.w;
            ai_state->ctrl.rotFlags &= AI_PATH_ROT_SPLINE_CLEAR;
            if (ev->arg_a.i != 0) {
                ai_state->ctrl.rotFlags |= AI_PATH_ROT_TO_SPLINE;
            } else {
                if (ai_state->ctrl.rotFlags == 0) {
                    ai_state->ctrl.rotFlags |= AI_PATH_ROT_FROM_SPLINE;
                }
                sincos_rotate_buffer_apply(rot_mtx, ev->rotX);
                rot_matrix_angle_neg_call(rot_mtx, ev->rotY);
                rot_matrix_angle_scaled_call(rot_mtx, ev->rotZ);
                matrix_to_quat(rot_mtx, &ai_state->ctrl.qEnd);
            }
            if (ev->arg_d == 0) {
                f32 dur = ev->arg_c.f;
                if (dur == 0.0f) {
                    ai_state->ctrl.rotRate = 1e9f;
                } else {
                    ai_state->ctrl.rotRate = 1.0f / dur;
                }
                ai_state->ctrl.rotT = 0.0f;
                ai_state->ctrl.rotFlags &= ~AI_PATH_ROT_BY_DIST;
            } else {
                for (idx = ai_state->ctrl.curEventIdx; idx < F5_PTR_GET(ai_state->ctrl.curPath, UpdatePathDef)->eventCount; idx++) {
                    if (F5_PTR_GET(F5_PTR_GET(ai_state->ctrl.curPath, UpdatePathDef)->events, UpdateWaypoint)[idx].tag == ev->arg_d) {
                        break;
                    }
                }
                if (idx < F5_PTR_GET(ai_state->ctrl.curPath, UpdatePathDef)->eventCount) {
                    f32 dst = F5_PTR_GET(F5_PTR_GET(ai_state->ctrl.curPath, UpdatePathDef)->events, UpdateWaypoint)[idx].pos;
                    f32 rem = dst - ai_state->ctrl.curPos;
                    if (rem <= 0.0f) {
                        ai_state->ctrl.rotT = 0.0f;
                        ai_state->ctrl.rotRate = 1e9f;
                        ai_state->ctrl.rotFlags &= ~AI_PATH_ROT_BY_DIST;
                    } else {
                        ai_state->ctrl.rotT = dst;
                        ai_state->ctrl.rotRate = rem;
                        ai_state->ctrl.rotFlags |= AI_PATH_ROT_BY_DIST;
                    }
                } else {
                    return;
                }
            }
            ai_state->ctrl.rotFlags = (ai_state->ctrl.rotFlags | AI_PATH_ROT_ACTIVE) & ~AI_PATH_ROT_HOLD;
        }
        break;
    }
}

static __inline__ s32 check_flag_u5(u32 flag_id) {
    if (flag_id - 1 < (u32)AI_PATH_SCRIPT_FLAG_MAX_IDX) {
        return (g_script_flags[(flag_id >> 5) & 3] & (1 << (flag_id & AI_PATH_SCRIPT_BIT_MASK))) != 0;
    }
    return ai_difficulty_to_index(flag_id - AI_PATH_SCRIPT_FLAG_COUNT);
}

static __inline__ f32 calc_envelope(f32 t, f32 ramp) {
    if (ramp < 0.5f) {
        if (t < ramp) {
            return (1.0f - __cosf((t / ramp) * PI_F)) * 0.5f;
        }
        if (t > 1.0f - ramp) {
            return (1.0f - __cosf((((t - (1.0f - ramp)) / ramp) * PI_F) + PI_F)) * 0.5f;
        }
        return 1.0f;
    }
    return (1.0f - __cosf(t * 2.0f * PI_F)) * 0.5f;
}

static __inline__ void vec3_add_out(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static __inline__ void vec3_copy_f(Vec3f *dst, Vec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void vec3_cross_u5(Vec3f *a, Vec3f *b, Vec3f *dst) {
    dst->x = a->y * b->z - b->y * a->z;
    dst->y = b->x * a->z - a->x * b->z;
    dst->z = a->x * b->y - b->x * a->y;
}

s32 ai_path_update(PathUpdateActor *ai_state, f32 dt) {

    VecBuf oldPos;
    QuatBuf slerpQ;
    VecBuf rollOff;
    VecBuf rollVec;
    QuatBuf rollQ;
    VecBuf bobVec;
    QuatBuf bobQ;
    VecBuf pitchTmp;
    QuatBuf pitchQ;
    TerrainNormalHit hitInfo;
    VecBuf alignTmp;
    QuatBuf alignQ;

    PathUpdateCtrl *ctrl = &ai_state->ctrl;
    PathUpdatePose *phys = actor_get_pose(ai_state->objId);
    SplineCursor *spl;
    f32 step;
    f32 yOff;
    f32 t;

    oldPos.v = ctrl->worldPos;

    if (ctrl->waitFlag != 0) {
        if (check_flag_u5(ctrl->waitFlag) != 0) {
            ctrl->waitFlag = 0;
            ctrl->speedActive = 1;
            ctrl->speedMode = 0;
            ctrl->speedT = 0.0f;
            ctrl->speedRate = 1.0f;
        }
    }

    if (ctrl->speedActive != 0) {
        if (ctrl->speedMode == 0) {
            ctrl->speedT += ctrl->speedRate * dt;
            t = ctrl->speedT;
        } else {
            f32 dur = ctrl->speedRate;
            t = (dur - (ctrl->speedT - ctrl->curPos)) / dur;
        }
        if (t >= 1.0f) {
            ctrl->speedActive = 0;
            ctrl->speed = ctrl->speedTarget;
        } else {
            ctrl->speed = ctrl->speedStart + t * (ctrl->speedTarget - ctrl->speedStart);
        }
    }

    if (ctrl->rotFlags != 0 && !(ctrl->rotFlags & AI_PATH_ROT_BY_DIST)) {
        ctrl->rotT += ctrl->rotRate * dt;
    }

    step = ctrl->speed * dt;
    if (ctrl->boostFlags & AI_PATH_BOOST_ACTIVE) {
        f32 bt = ctrl->boostT + ctrl->boostRate * dt;
        ctrl->boostT = bt;
        if (bt >= 1.0f) {
            ctrl->boostFlags &= ~AI_PATH_BOOST_ACTIVE;
        } else {
            f32 env = calc_envelope(bt, ctrl->boostRamp);
            f32 bonus = (ctrl->boostAmt * env) * step;
            bonus += step;
            step = bonus;
        }
    }

    spl = &ctrl->spline;
    if (ctrl->nextEventPos <= ctrl->curPos + step) {
        do {
            UpdatePathDef *p;
            s32 nextIdx;
            s32 cnt;
            ai_path_trigger_event((EventPathActor *)ai_state, F5_PTR_GET(F5_PTR_GET(ctrl->curPath, UpdatePathDef)->events, UpdateWaypoint)[ctrl->curEventIdx].tag);
            p = F5_PTR_GET(ctrl->curPath, UpdatePathDef);
            nextIdx = ctrl->curEventIdx + 1;
            cnt = p->eventCount;
            ctrl->curEventIdx = nextIdx;
            if (nextIdx < cnt) {
                ctrl->nextEventPos = F5_PTR_GET(p->events, UpdateWaypoint)[nextIdx].pos;
            } else {
                ctrl->nextEventPos = 1000000.0f;
            }
        } while (ctrl->nextEventPos <= ctrl->curPos + step);
    }

    ctrl->curPos += step;
    if (ctrl->curPos > ((f32 *)F5_PTR_GET(spl->knots, s32))[ctrl->spline.numKnots - 3]) {
        UpdatePathDef *p = F5_PTR_GET(ctrl->curPath, UpdatePathDef);
        s32 cid = p->counterId;
        s32 fid;
        s32 fIdx;
        {
            s32 delta = p->counterDelta;
            s32 ok1 = 0;
            s32 cIdx;
            ctrl->segCount++;
            if (cid != 0 && (cid & INVALID_IDX_U16) != INVALID_IDX_U16) {
                s32 hi = cid >> 16;
                ok1 = (hi == AI_PATH_REF_TYPE_VAR);
            }
            cIdx = ok1 ? (cid & AI_PATH_SCRIPT_FLAG_MAX_IDX) : 0;
            if (cIdx != 0) {
                do {
                    g_script_vars[cIdx] += delta;
                } while (0);
            }
        }
        fid = p->flagId;
        fIdx = is_id_type(fid, AI_PATH_REF_TYPE_FLAG) ? (fid & AI_PATH_SCRIPT_FLAG_MAX_IDX) : 0;
        if (fIdx != 0) {
            switch ((u32)p->flagOp) {
            case AI_PATH_FLAG_CLEAR:
                g_script_flags[(u32)fIdx >> 5] &= ~(1 << (fIdx & AI_PATH_SCRIPT_BIT_MASK));
                break;
            case AI_PATH_FLAG_SET:
                g_script_flags[(u32)fIdx >> 5] |= (1 << (fIdx & AI_PATH_SCRIPT_BIT_MASK));
                break;
            case AI_PATH_FLAG_TOGGLE:
                g_script_flags[(u32)fIdx >> 5] ^= (1 << (fIdx & AI_PATH_SCRIPT_BIT_MASK));
                break;
            }
        }
        {
            s32 soff = p->scriptOff;
            if (soff != 0) {
                script_eval_rules((void *)(soff + (ulong)p), 1, p, F5_PTR_GET(ai_state->spawn_def, void));
            }
        }
        ai_path_occupant_remove((PathOccupantList *)F5_PTR_GET(ctrl->curPath, UpdatePathDef), (PathAddActor *)ai_state);
        if (F5_PTR_GET(ctrl->nextPath, UpdatePathDef) != NULL || ai_path_select_next_branch(ai_state, (PathBranchCtrl *)ctrl) != 0) {
            UpdatePathDef *np = F5_PTR_GET(ctrl->nextPath, UpdatePathDef);
            f32 oldLen = ((f32 *)F5_PTR_GET(spl->knots, s32))[ctrl->spline.numKnots - 3];
            s32 n = np->numKnots;
            ctrl->spline.numKnots = n;
            F5_PTR_SET(ctrl->spline.knots, s32, F5_PTR_GET(np->knots, s32));
            ctrl->spline.endVal = F5_PTR_GET(np->knots, s32)[n - 2];
            ctrl->spline.curSeg = 0;
            F5_PTR_SET(ctrl->nextPath, UpdatePathDef, NULL);
            F5_PTR_SET(ctrl->curPath, UpdatePathDef, np);
            ctrl->curPos -= oldLen;
            if (actor_get_entry(ai_state->objId) != NULL) {
                PathHobInst *sub = F5_PTR_GET(actor_get_entry(ai_state->objId)->sub0C, PathHobInst);
                if (sub != NULL) {
                    sub->flags08 &= AI_PATH_HOB_CLEAR_MASK;
                }
            }
            ai_path_occupant_add((PathAddList *)F5_PTR_GET(ctrl->curPath, UpdatePathDef), (PathAddActor *)ai_state);
        } else {
            ai_state->flags08 = (ai_state->flags08 | 4) & ~2;
            return 0;
        }
        {
            UpdatePathDef *cp = F5_PTR_GET(ctrl->curPath, UpdatePathDef);
            s32 cnt = cp->eventCount;
            ctrl->curEventIdx = 0;
            ctrl->nextEventPos = (cnt != 0) ? F5_PTR_GET(cp->events, UpdateWaypoint)[0].pos : 1e7f;
        }
    }

    spline_eval_bspline(spl, &ctrl->spline.pos, ctrl->curPos);
    vec3_add_out(&ctrl->worldPos, &ctrl->spline.pos, &F5_PTR_GET(ctrl->curPath, UpdatePathDef)->origin);

    if (!(ai_state->path_flags & AI_PATH_FLAG_LOCK_ORIENT)) {
        if (ctrl->rotFlags != 0) {
            if (ctrl->rotFlags & AI_PATH_ROT_HOLD) {
                pose_set_from_quat(phys, &ctrl->qEnd);
            } else {
                Quat *qOut;
                if (ctrl->rotFlags & AI_PATH_ROT_FROM_SPLINE) {
                    quat_from_fwd_up((f32 *)&ctrl->qStart, (f32 *)&ctrl->spline.fwd, (f32 *)&ctrl->spline.up);
                    qOut = &ctrl->qEnd;
                } else {
                    qOut = &ctrl->qEnd;
                    if (ctrl->rotFlags & AI_PATH_ROT_TO_SPLINE) {
                        quat_from_fwd_up((f32 *)qOut, (f32 *)&ctrl->spline.fwd, (f32 *)&ctrl->spline.up);
                    }
                }
                if (ctrl->rotFlags & AI_PATH_ROT_BY_DIST) {
                    f32 diff = ctrl->rotT - ctrl->curPos;
                    f32 dur = ctrl->rotRate;
                    t = (dur - diff) / dur;
                } else {
                    t = ctrl->rotT;
                }
                if (t >= 1.0f) {
                    if (ctrl->rotFlags & AI_PATH_ROT_TO_SPLINE) {
                        ctrl->rotFlags = 0;
                    } else {
                        ctrl->rotFlags = (ctrl->rotFlags & AI_PATH_ROT_SPLINE_CLEAR) | AI_PATH_ROT_HOLD;
                    }
                    pose_set_from_quat(phys, qOut);
                } else {
                    quat_slerp_step(&ctrl->qStart, qOut, t, &slerpQ.q);
                    pose_set_from_quat(phys, &slerpQ.q);
                }
            }
        } else {
            vec3_copy_f(&phys->fwd, &ctrl->spline.fwd);
            vec3_cross_u5(&ctrl->spline.fwd, &ctrl->spline.up, &phys->up);
        }
    }

    phys->vel.x = (ctrl->worldPos.x - oldPos.v.x) / dt;
    phys->vel.y = (ctrl->worldPos.y - oldPos.v.y) / dt;
    phys->vel.z = (ctrl->worldPos.z - oldPos.v.z) / dt;

    if (ctrl->rollRadius > 0.0f) {
        rollVec.v.x = 0.0f;
        rollVec.v.y = ctrl->rollRadius;
        rollVec.v.z = 0.0f;
        quat_from_unit_axis_angle(&rollQ.q, &phys->fwd, -ctrl->rollAngle);
        quat_rotate_vector(&rollQ.q, &rollVec.v, &rollOff.v);
        phys->pos.x = ctrl->worldPos.x + rollOff.v.x;
        phys->pos.y = ctrl->worldPos.y + rollOff.v.y;
        phys->pos.z = ctrl->worldPos.z + rollOff.v.z;
    } else {
        phys->pos = ctrl->worldPos;
    }

    if (ctrl->bobAmp > 0.0f) {
        f32 bt = ctrl->bobT + dt * ctrl->bobRate;
        ctrl->bobT = bt;
        if (bt < 1.0f) {
            f32 env;
            bobVec.v.z = 0.0f;
            bobVec.v.x = 0.0f;
            env = calc_envelope(bt, ctrl->bobRamp);
            bobVec.v.y = -ctrl->bobAmp * env;
            quat_from_unit_axis_angle(&bobQ.q, &phys->fwd, ctrl->bobAngle);
            quat_rotate_vector(&bobQ.q, &bobVec.v, &bobVec.v);
            phys->pos.x += bobVec.v.x;
            phys->pos.y += bobVec.v.y;
            phys->pos.z += bobVec.v.z;
        } else {
            ctrl->bobAmp = 0.0f;
        }
    }

    ai_path_update_turbulence(ai_state, (PathTurbCtrl *)ctrl, (PathTurbPose *)phys, dt);

    {
        f32 pr = ctrl->pitchRate.f;
        if (ctrl->pitchT != 0.0f || pr != 0.0f) {
            if (pr > 0.0f) {
                ctrl->pitchT += pr * dt;
                if (ctrl->pitchT > 1.0f) {
                    ctrl->pitchT = 1.0f;
                    ctrl->pitchRate.f = 0.0f;
                }
            } else if (pr < 0.0f) {
                ctrl->pitchT += pr * dt;
                if (ctrl->pitchT < 0.0f) {
                    ctrl->pitchT = 0.0f;
                    ctrl->pitchRate.f = 0.0f;
                }
            }
            vec3_cross(&pitchTmp.v, &phys->up, &phys->fwd);
            quat_from_unit_axis_angle(&pitchQ.q, &pitchTmp.v,
                          math_acos_via_asin_complement(__cosf(ctrl->pitchT * PI_F)) * RAD2DEG_F * 0.5f);
            quat_rotate_vector(&pitchQ.q, &phys->fwd, &pitchTmp.v);
            phys->fwd = pitchTmp.v;
            quat_rotate_vector(&pitchQ.q, &phys->up, &pitchTmp.v);
            phys->up = pitchTmp.v;
        }
    }

    if (ctrl->waveActive != 0) {
        ctrl->waveT += ctrl->waveRate * dt;
        if (ctrl->waveT > 1.0f) {
            ctrl->waveT -= 1.0f;
        }
        switch (ctrl->waveMode) {
        case AI_PATH_WAVE_FULL_SINE:
            yOff = sinf(2.0f * (ctrl->waveT * PI_F)) * ctrl->waveAmp;
            break;
        case AI_PATH_WAVE_HALF_SINE:
            yOff = sinf(ctrl->waveT * PI_F) * ctrl->waveAmp - ctrl->waveAmp * 0.5f;
            break;
        default:
            yOff = 0.0f;
            break;
        }
        yOff = ctrl->yOffset - yOff;
    } else {
        yOff = ctrl->yOffset;
    }

    if (ai_state->path_flags & AI_PATH_FLAG_FOLLOW_TERRAIN) {
        if (!(ai_state->path_flags & AI_PATH_FLAG_ALIGN_NORMAL)) {
            phys->pos.y = terrain_get_height_with_water(phys->pos.x, phys->pos.z, NULL) - yOff;
        } else {
            f32 ang;
            phys->pos.y = terrain_get_height_with_water(phys->pos.x, phys->pos.z, &hitInfo) - yOff;
            ang = math_acos_via_asin_complement(three_component_dot_product(&ctrl->groundNorm, &hitInfo.normal)) * RAD2DEG_F;
            if (ang > 0.0001f) {
                f32 maxAng = dt * 30.0f;
                if (maxAng < ang) {
                    ang = maxAng;
                }
                vec3_cross(&alignTmp.v, &ctrl->groundNorm, &hitInfo.normal);
                drive_trig_pair_step(&alignQ.q, &alignTmp.v, ang);
                quat_rotate_vector(&alignQ.q, &ctrl->groundNorm, &alignTmp.v);
                ctrl->groundNorm = alignTmp.v;
            } else {
                ctrl->groundNorm = hitInfo.normal;
            }
            ang = math_acos_via_asin_complement(three_component_dot_product(&ctrl->groundNorm, &phys->up)) * RAD2DEG_F;
            if (ang > 0.0001f) {
                vec3_cross(&alignTmp.v, &phys->up, &ctrl->groundNorm);
                drive_trig_pair_step(&alignQ.q, &alignTmp.v, ang);
                quat_rotate_vector(&alignQ.q, &phys->fwd, &alignTmp.v);
                phys->fwd = alignTmp.v;
                quat_rotate_vector(&alignQ.q, &phys->up, &alignTmp.v);
                phys->up = alignTmp.v;
            }
        }
    } else {
        phys->pos.y += yOff;
    }

    return 0;
}

void ai_path_trigger_evade(PathUpdateActor *ai_state, EvadeThreatMsg *hit_msg) {

    f32 dir[4];
    Vec3f *src_pos;
    EvadeScriptCfg *cfg;
    f32 zero;
    PathUpdateCtrl *sub;
    f32 dot;
    f32 oct_f;
    f32 c_half;
    f32 half;
    s32 oct;

    if (hit_msg->attacker_id == INVALID_IDX_U16) {
        return;
    }
    src_pos = actor_get_pose(hit_msg->attacker_id);
    if (src_pos == NULL) {
        return;
    }
    cfg = level_obj_get_path_data(F5_PTR_GET(ai_state->spawn_def, void));
    if (cfg == NULL) {
        return;
    }
    dir[0] = src_pos->x - ai_state->pose.p.pos.x;
    dir[1] = src_pos->y - ai_state->pose.p.pos.y;
    dir[2] = src_pos->z - ai_state->pose.p.pos.z;
    sub = &ai_state->ctrl;
    vec3_normalize(dir);
    dot = ((dir[0] * ai_state->pose.p.fwd.x) + (dir[1] * ai_state->pose.p.fwd.y)) + (dir[2] * ai_state->pose.p.fwd.z);
    if (((ai_state->pose.p.fwd.x * dir[2]) - (dir[0] * ai_state->pose.p.fwd.z)) < 0.0f) {
        oct_f = 2.0f - (2.0f * dot);
    } else {
        oct_f = (2.0f * dot) + 6.0f;
    }
    c_half = 0.5f;
    oct = ((((s32)(oct_f + c_half)) & 7) + 4) & 7;
    zero = 0.0f;
    half = c_half;
    if (oct != 6 && oct != 2 && cfg->boost_amt > zero && cfg->boost_dur > 0.0f) {
        sub->boostT = 0.0f;
        sub->boostRate = 1.0f / cfg->boost_dur;
        sub->boostAmt = cfg->boost_amt;
        if (((oct + 2) & 7) >= 4) {
            sub->boostAmt = -sub->boostAmt;
        }
        do {
            if (!(cfg->boost_dur > 1.0f)) {
                goto set_half;
            }
            sub->boostRamp = sub->boostRate * half;
            half = 0.0f;
            goto boost_ramp_ready;
        } while (0);
set_half:
        sub->boostRamp = c_half;
boost_ramp_ready:
        sub->boostFlags |= 2;
    }
    if (cfg->bob_amp > 0.0f && cfg->bob_dur > 0.0f) {
        if (oct >= 5) {
            sub->bobT = 0.0f;
            sub->bobAmp = cfg->bob_amp;
            sub->bobAngle = 270.0f;
            c_half = 1.0f / cfg->bob_dur;
            sub->bobRate = c_half;
            half = (cfg->bob_dur > 2.0f) ? c_half : 0.5f;
            sub->bobRamp = half;
        } else if (oct >= 1 && oct <= 3) {
            sub->bobT = 0.0f;
            sub->bobAmp = cfg->bob_amp;
            sub->bobAngle = 90.0f;
            c_half = 1.0f / cfg->bob_dur;
            sub->bobRate = c_half;
            half = (cfg->bob_dur > 2.0f) ? c_half : 0.5f;
            sub->bobRamp = half;
        }
    }
}

void ai_movement_update(PathUpdateActor *ai_state, f32 dt) {

    PoseBackup48 prev_pose;
    EvadeThreatMsg threat_msg;
    PathActorEntry *actor_entry;

    actor_get_entry(ai_state->objId);
    switch (ai_state->move_mode) {
    case AI_MOVE_PATH:
        prev_pose = ai_state->pose.raw;
        ai_path_update(ai_state, dt);
        ai_movement_update_sector(ai_state, (Vec3f *)&prev_pose);
        if (ai_state->reticle_alpha > 0.9f && ai_state->ctrl.boostFlags == 0) {
            mem_zero_dcache(&threat_msg, 0x20);
            threat_msg.proj_id = 0xFFFF;
            threat_msg.weapon_type = 0xE;
            threat_msg.attacker_id = g_player_actor_id;
            ai_path_trigger_evade(ai_state, &threat_msg);
        }
        break;
    case AI_MOVE_WANDER_SPHERE:
        ai_wander_sphere_update((WanderActor *)ai_state, dt);
        break;
    case AI_MOVE_WANDER_BOX:
        ai_wander_box_update((WanderActor *)ai_state, dt);
        break;
    case AI_MOVE_SLIDE:
        actor_entry = actor_get_entry(ai_state->objId);
        if (actor_entry != NULL && F5_PTR_GET(actor_entry->sub0C, PathHobInst) != NULL) {
            actor_coll_slide_move(actor_entry->actor_id, F5_PTR_GET(actor_entry->sub0C, PathHobInst), &ai_state->pose.raw, dt, 1.8f);
        }
        break;
    case AI_MOVE_CRASH_SPIRAL:
        prev_pose = ai_state->pose.raw;
        ai_crash_spiral_update((CrashActor *)ai_state, dt);
        ai_movement_update_sector(ai_state, (Vec3f *)&prev_pose);
        break;
    default:
        return;
    }
    trigger_volume_update(F5_PTR_GET(ai_state->spawn_def, void), &ai_state->pose.raw);
}

void ai_wander_sphere_update(WanderActor *ai_state, f32 dt) {

    VecBuf offset_from_center;
    VecBuf dir_from_center;
    VecBuf turn_quat;
    VecBuf inward_axis;
    VecBuf steer_axis;
    WanderSub *sub = &ai_state->sub;
    PathUpdatePose *pose = actor_get_pose(ai_state->id);
    f32 len;
    f32 angle;
    f32 max_turn;

    {
        f32 vx = pose->vel.x;
        offset_from_center.v.x = (pose->pos.x + vx) - F5_PTR_GET(sub->zone, WanderBounds)->origin.x;
    }
    {
        f32 vy = pose->vel.y;
        offset_from_center.v.y = (pose->pos.y + vy) - F5_PTR_GET(sub->zone, WanderBounds)->origin.y;
    }
    {
        f32 vz = pose->vel.z;
        offset_from_center.v.z = (pose->pos.z + vz) - F5_PTR_GET(sub->zone, WanderBounds)->origin.z;
    }

    len = vec3_length(&offset_from_center.v);
    {
        f32 one = 1.0f;
        if (len == 0.0f) {
            len = one;
        }
        dir_from_center.v.x = offset_from_center.v.x / len;
        dir_from_center.v.y = offset_from_center.v.y / len;
        dir_from_center.v.z = offset_from_center.v.z / len;

        angle = math_acos_via_asin_complement(three_component_dot_product(&dir_from_center.v, &pose->fwd)) * RAD2DEG_F;
        len = vec3_length(&offset_from_center.v);

        if (F5_PTR_GET(sub->zone, WanderBounds)->radius <= len) {
            if (sub->turning == 0) {
                if (sub->turn_done == 0) {
                    quat_from_unit_axis_angle(&turn_quat, &dir_from_center.v, 180.0f);
                    quat_rotate_vector(&turn_quat, &pose->fwd, &dir_from_center.v);
                    sub->targetDir.x = -dir_from_center.v.x;
                    sub->targetDir.y = -dir_from_center.v.y;
                    sub->targetDir.z = -dir_from_center.v.z;
                    sub->turning = 1;
                    sub->turn_done = 0;
                    sub->turnRate = sub->turn_speed;
                } else if (angle < 112.5f) {
                    vec3_cross(&inward_axis.v, &dir_from_center.v, &pose->fwd);
                    drive_trig_pair_step(&turn_quat, &inward_axis.v, 180.0f - angle);
                    quat_rotate_vector(&turn_quat, &pose->fwd, &sub->targetDir);
                    sub->turning = 1;
                    sub->turn_done = 0;
                    sub->turnRate = sub->turn_speed;
                }
            } else if (F5_PTR_GET(sub->zone, WanderBounds)->radius + one <= len) {
                sub->turning = 0;
                sub->turn_done = 0;
            }
        } else {
        if (sub->wander_time_base != 0.0f) {
            sub->timer -= dt;
            if (sub->turning == 0 && sub->timer <= 0.0f) {
                sub->timer = sub->wander_time_base + fabsf(2.0f * (fx_rand_float() - 0.5f) * sub->wander_time_var);
                angle = sub->wander_ang_base + fabsf(2.0f * (fx_rand_float() - 0.5f) * sub->wander_ang_var);
                quat_from_unit_axis_angle(&turn_quat, &pose->up, ((~fx_rand_int()) & 1) ? -angle : angle);
                quat_rotate_vector(&turn_quat, &pose->fwd, &sub->targetDir);
                sub->turning = 1;
                sub->turnRate = sub->wander_turn_spd;
            }
        }
        sub->turn_done = 0;
        }
    }

    max_turn = sub->turnRate * 30.0f * dt;
    if (ai_state->flags & 4) {
        sub->targetDir.y = 0.0f;
        vec3_normalize(&sub->targetDir);
    }

    if (sub->turning != 0) {
        angle = math_acos_via_asin_complement(three_component_dot_product(&sub->targetDir, &pose->fwd)) * RAD2DEG_F;
        if (angle > 0.01f) {
            vec3_cross(&steer_axis.v, &pose->fwd, &sub->targetDir);
            if (angle > max_turn) {
                angle = max_turn;
            }
            drive_trig_pair_step(&turn_quat, &steer_axis.v, angle);
            quat_rotate_vector(&turn_quat, &pose->fwd, &dir_from_center.v);
            pose->fwd = dir_from_center.v;
            quat_rotate_vector(&turn_quat, &pose->up, &dir_from_center.v);
            pose->up = dir_from_center.v;
            basis_orthonormalize(pose);
        } else {
            pose->fwd = sub->targetDir;
            sub->turning = 0;
            sub->turn_done = 1;
        }
    }

    pose->vel.x = pose->fwd.x * sub->speed;
    pose->vel.y = pose->fwd.y * sub->speed;
    pose->vel.z = pose->fwd.z * sub->speed;
    pose->pos.x += pose->vel.x * dt;
    pose->pos.y += pose->vel.y * dt;
    pose->pos.z += pose->vel.z * dt;

    if (ai_state->flags & 4) {
        pose->pos.y = terrain_get_height_raw(pose->pos.x, pose->pos.z, 0);
    }
}

void ai_wander_box_update(WanderActor *ai_state, f32 dt) {

    VecBuf relPos;
    VecBuf toCenter;
    VecBuf wallNorm;
    VecBuf quat;
    VecBuf axis1;
    VecBuf axis2;
    WanderSub *sub = &ai_state->sub;
    PathUpdatePose *pose = actor_get_pose(ai_state->id);
    s32 mask;
    f32 maxTurn;
    f32 ang;

    {
        f32 vx = pose->vel.x;
        relPos.v.x = (pose->pos.x + vx) - F5_PTR_GET(sub->zone, WanderBounds)->origin.x;
    }
    {
        f32 vy = pose->vel.y;
        relPos.v.y = (pose->pos.y + vy) - F5_PTR_GET(sub->zone, WanderBounds)->origin.y;
    }
    {
        f32 vz = pose->vel.z;
        relPos.v.z = (pose->pos.z + vz) - F5_PTR_GET(sub->zone, WanderBounds)->origin.z;
    }

    toCenter.v.x = pose->pos.x - (F5_PTR_GET(sub->zone, WanderBounds)->origin.x + F5_PTR_GET(sub->zone, WanderBounds)->size.x * 0.5f);
    toCenter.v.y = pose->pos.y - (F5_PTR_GET(sub->zone, WanderBounds)->origin.y + F5_PTR_GET(sub->zone, WanderBounds)->size.y * 0.5f);
    toCenter.v.z = pose->pos.z - (F5_PTR_GET(sub->zone, WanderBounds)->origin.z + F5_PTR_GET(sub->zone, WanderBounds)->size.z * 0.5f);
    vec3_normalize(&toCenter.v);

    mask = 0;
    if (relPos.v.x < 0.0f) {
        mask = 1;
    } else if (F5_PTR_GET(sub->zone, WanderBounds)->size.x < relPos.v.x) {
        mask = 2;
    }
    if (relPos.v.z < 0.0f) {
        mask |= 4;
    } else if (F5_PTR_GET(sub->zone, WanderBounds)->size.z < relPos.v.z) {
        mask |= 8;
    }

    if (mask != 0) {
        wallNorm.v.y = 0.0f;
        switch (mask) {
        case AI_WALL_POS_X:
            wallNorm.v.z = 0.0f;
            wallNorm.v.x = 1.0f;
            break;
        case AI_WALL_NEG_X:
            wallNorm.v.z = 0.0f;
            wallNorm.v.x = -1.0f;
            break;
        case AI_WALL_POS_X_POS_Z:
            wallNorm.v.z = INV_SQRT2_F;
            wallNorm.v.x = INV_SQRT2_F;
            break;
        case AI_WALL_NEG_X_POS_Z:
            wallNorm.v.x = -INV_SQRT2_F;
            wallNorm.v.z = INV_SQRT2_F;
            break;
        case AI_WALL_POS_Z:
            wallNorm.v.x = 0.0f;
            wallNorm.v.z = 1.0f;
            break;
        case AI_WALL_NEG_Z:
            wallNorm.v.x = 0.0f;
            wallNorm.v.z = -1.0f;
            break;
        case AI_WALL_POS_X_NEG_Z:
            wallNorm.v.x = INV_SQRT2_F;
            wallNorm.v.z = -INV_SQRT2_F;
            break;
        case AI_WALL_NEG_X_NEG_Z:
            wallNorm.v.z = -INV_SQRT2_F;
            wallNorm.v.x = -INV_SQRT2_F;
            break;
        }

        ang = math_acos_via_asin_complement(three_component_dot_product(&toCenter.v, &pose->fwd)) * RAD2DEG_F;
        if (sub->turning == 0) {
            if (sub->turn_done == 0) {
                quat_from_unit_axis_angle(&quat, &wallNorm.v, 180.0f);
                quat_rotate_vector(&quat, &pose->fwd, &toCenter.v);
                sub->turning = 1;
                sub->turn_done = 0;
                sub->targetDir.x = -toCenter.v.x;
                sub->targetDir.y = -toCenter.v.y;
                sub->targetDir.z = -toCenter.v.z;
                sub->turnRate = sub->turn_speed;
            } else if (ang < 112.5f) {
            turn_inward:
                vec3_cross(&axis1.v, &toCenter.v, &pose->fwd);
                drive_trig_pair_step(&quat, &axis1.v, 180.0f - ang);
                quat_rotate_vector(&quat, &pose->fwd, &sub->targetDir);
                sub->turning = 1;
                sub->turn_done = 0;
                sub->turnRate = sub->turn_speed;
            }
        } else if (relPos.v.x < -1.0f || F5_PTR_GET(sub->zone, WanderBounds)->size.x + 1.0f < relPos.v.x ||
                   relPos.v.z < -1.0f || F5_PTR_GET(sub->zone, WanderBounds)->size.z + 1.0f < relPos.v.z) {
            goto turn_inward;
        }
    } else {
        if (sub->wander_time_base != 0.0f) {
            sub->timer -= dt;
            if (sub->turning == 0 && sub->timer <= 0.0f) {
                sub->timer = sub->wander_time_base + fabsf(2.0f * (fx_rand_float() - 0.5f) * sub->wander_time_var);
                ang = sub->wander_ang_base + fabsf(2.0f * (fx_rand_float() - 0.5f) * sub->wander_ang_var);
                quat_from_unit_axis_angle(&quat, &pose->up, ((~fx_rand_int()) & 1) ? -ang : ang);
                quat_rotate_vector(&quat, &pose->fwd, &sub->targetDir);
                sub->turning = 1;
                sub->turnRate = sub->wander_turn_spd;
            }
        }
        sub->turn_done = 0;
    }

    maxTurn = sub->turnRate * 30.0f * dt;
    if (ai_state->flags & AI_PATH_FLAG_FOLLOW_TERRAIN) {
        sub->targetDir.y = 0.0f;
        vec3_normalize(&sub->targetDir);
    }

    if (sub->turning != 0) {
        ang = math_acos_via_asin_complement(three_component_dot_product(&sub->targetDir, &pose->fwd)) * RAD2DEG_F;
        if (ang > 0.01f) {
            vec3_cross(&axis2.v, &pose->fwd, &sub->targetDir);
            if (maxTurn < ang) {
                ang = maxTurn;
            }
            drive_trig_pair_step(&quat, &axis2.v, ang);
            quat_rotate_vector(&quat, &pose->fwd, &toCenter.v);
            pose->fwd = toCenter.v;
            quat_rotate_vector(&quat, &pose->up, &toCenter.v);
            pose->up = toCenter.v;
            basis_orthonormalize(pose);
        } else {
            pose->fwd = sub->targetDir;
            sub->turning = 0;
            sub->turn_done = 1;
        }
    }

    pose->vel.x = pose->fwd.x * sub->speed;
    pose->vel.y = pose->fwd.y * sub->speed;
    pose->vel.z = pose->fwd.z * sub->speed;
    pose->pos.x += pose->vel.x * dt;
    pose->pos.y += pose->vel.y * dt;
    pose->pos.z += pose->vel.z * dt;

    if (ai_state->flags & AI_PATH_FLAG_FOLLOW_TERRAIN) {
        pose->pos.y = terrain_get_height_raw(pose->pos.x, pose->pos.z, 0);
    }
}

void ai_path_occupant_pool_init(void) {

    u32 i;

    F5_PTR_SET(g_path_occupant_nodes, void, (void *)(heap_alloc(F5_PTR_GET(g_level_data, LevelPathData)->max_occupants * sizeof(PathOccupantNode), 0)));
    for (i = 0; i < F5_PTR_GET(g_level_data, LevelPathData)->max_occupants; i++) {
        ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[i].prev = i - 1;
        ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[i].next = i + 1;
        ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[i].actor_id = 0xFFFF;
    }
    ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[0].prev = 0xFFFF;
    ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[i - 1].next = 0xFFFF;
    g_path_occupant_free_head = 0;
    for (i = 0; i < F5_PTR_GET(g_level_data, LevelPathData)->path_count; i++) {
        F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(g_level_data, LevelPathData)->paths, UpdatePathDef *), i, UpdatePathDef)->occupant_head = 0xFFFF;
    }
}

void ai_path_occupant_remove(UpdatePathDef *path_list, PathUpdateActor *ai_state) {

    s32 cur;

    cur = path_list->occupant_head;
    if (cur != INVALID_IDX_U16) {
        do {
            if (((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].actor_id == ai_state->objId) {
                if (((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].prev == INVALID_IDX_U16) {
                    path_list->occupant_head = ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].next;
                } else {
                    ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].prev].next = ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].next;
                }
                if (((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].next != INVALID_IDX_U16) {
                    ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].next].prev = ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].prev;
                }
                ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].next = g_path_occupant_free_head;
                if (g_path_occupant_free_head != INVALID_IDX_U16) {
                    ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[g_path_occupant_free_head].prev = cur;
                }
                ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].prev = 0xFFFF;
                ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].actor_id = 0xFFFF;
                g_path_occupant_free_head = cur;
                return;
            }
            cur = ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].next;
        } while (cur != INVALID_IDX_U16);
    }
}

void ai_crash_spiral_start(CrashActor *ai_state, s32 *hit_proj_id, s32 spin_flags_mask) {

    VecBuf right_axis;
    VecBuf blast_center;
    VecBuf roll_quat;
    CrashSub *sub = &ai_state->sub;
    PathActorEntry *entry;
    s32 head_on;
    s32 near_cam;
    f32 max_dist;
    PathUpdatePose *pose;
    f32 dx, dy, dz;

    ai_state->move_mode = 6;
    sub->done = 1;
    sub->aux_emitter = 0xFFFF;
    sub->sfxHandle = 0xFFFF;

    entry = actor_get_entry(ai_state->id);
    if (entry != NULL && F5_PTR_GET(entry->sub0C, PathHobInst) != NULL && F5_PTR_GET(entry->pose, void) != NULL) {
        head_on = 0;
        if (*hit_proj_id != INVALID_IDX_U16) {
            pose = actor_get_pose(*hit_proj_id);
            if (pose != NULL) {
                f32 dot = three_component_dot_product(&pose->fwd, &ai_state->pose.fwd);
                if (dot < -0.9396926f) {
                    head_on = 1;
                }
            }
        }

        near_cam = 0;
        pose = F5_PTR_GET(F5_PTR_GET(g_player_ship, CrashPlayerShip)->camTr, PathUpdatePose);
        if (g_is_indoor_sector_level == 0) {
            max_dist = (g_has_heightmap_terrain != 0) ? 20.0f : 40.0f;
        } else {
            max_dist = 10.0f;
        }
        {
            Vec3f *pos = &ai_state->pose.pos;
            dx = pose->pos.x - pos->x;
            dy = pose->pos.y - pos->y;
            dz = pose->pos.z - pos->z;
            if (sqrtf(dx * dx + dy * dy + dz * dz) < max_dist) {
                near_cam = 1;
            }

            if (vec3_length(&ai_state->pose.vel) < 20.0f || (s16)(fx_rand_int() % 100) < 40) {
                PathSphere *sph = hob_inst_get_bounds(F5_PTR_GET(entry->sub0C, PathHobInst));
                blast_center.v = sph->center;
                explosion_spawn_delayed_burst(&blast_center.v, 5, sqrtf(sph->radiusSq) * 0.5f, 0.1f, 0.05f, 0.1f, -1);
                sub->done = 1;
            } else {
                s32 rand_spin = fx_rand_int() & AI_CRASH_SPIN_MASK;
                sub->flags = rand_spin & spin_flags_mask;
                if (head_on && near_cam) {
                    sub->sfxHandle = debris_trail_emitter_create(ai_state->id, pos, 0.5f, 50.0f, 1.5f);
                    vec3_cross_inline(&right_axis.v, &ai_state->pose.up, &ai_state->pose.fwd);
                    quat_from_unit_axis_angle(&roll_quat, &ai_state->pose.fwd, 30.0f);
                    quat_rotate_vector(&roll_quat, &right_axis.v, &sub->axis);
                    sub->state = 2;
                } else {
                    sub->state = 0;
                }
                sub->done = 0;
            }
        }
    }
}

static __inline__ void vec3_add_scaled(Vec3f *dst, Vec3f *src, f32 s) {
    dst->x += s * src->x;
    dst->y += s * src->y;
    dst->z += s * src->z;
}

static __inline__ f32 get_sphere_radsq(void *model_inst, Vec3f *out) {

    PathSphere *sph = hob_inst_get_bounds(model_inst);
    *out = sph->center;
    return sph->radiusSq;
}

static __inline__ void vec3_add_u13(Vec3f *dst, Vec3f *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

void ai_crash_spiral_update(CrashActor *ai_state, f32 dt) {

    VecBuf blast_center;
    VecBuf work_vec;
    VecBuf rot_quat;
    CrashSub *sub = &ai_state->sub;
    f32 rad_sq;

    if (sub->done == 0) {
        PathActorEntry *entry = actor_get_entry(ai_state->id);
        if (entry == NULL || F5_PTR_GET(entry->sub0C, PathHobInst) == NULL || F5_PTR_GET(entry->pose, void) == NULL) {
            sub->done = 1;
            return;
        }
        switch (sub->state) {
        case AI_CRASH_FALLING:
            ai_state->pose.vel.y += dt * 5.0f;
            vec3_add_scaled(&ai_state->pose.pos, &ai_state->pose.vel, dt);
            if (terrain_get_height_raw(ai_state->pose.pos.x, ai_state->pose.pos.z, 0) < ai_state->pose.pos.y) {
                sub->state = 1;
                sub->timer = fabsf(2.0f * (fx_rand_float() - 0.5f)) + 0.2f;
                if (sub->sfxHandle != INVALID_IDX_U16) {
                    particle_emitter_destroy(sub->sfxHandle);
                }
                sub->sfxHandle = smoke_trail_emitter_spawn(&ai_state->pose.pos, ai_state->id, 20.0f, 2.0f, 20.0f, 5.0f);
            } else {
                vec3_normalize_copy(&ai_state->pose.fwd, &ai_state->pose.vel);
                basis_orthonormalize(&ai_state->pose.pos);
            }
            break;

        case AI_CRASH_SKIDDING:
            vec3_add_scaled(&ai_state->pose.pos, &ai_state->pose.vel, dt);
            ai_state->pose.pos.y = terrain_get_height_raw(ai_state->pose.pos.x, ai_state->pose.pos.z, 0);
            sub->timer -= dt;
            if (sub->timer <= 0.0f) {
                f32 rad;
                f32 chunk_speed, chunk_scale, chunk_life;
                rad_sq = get_sphere_radsq(F5_PTR_GET(entry->sub0C, PathHobInst), &blast_center.v);
                rad = sqrtf(rad_sq);
                random_cone_dir(&blast_center.v, &work_vec.v, rad * 0.5f, 0x1E, 0, 0);
                vec3_add_u13(&blast_center.v, &ai_state->pose.pos);
                vec3_scale_random_range(&work_vec.v, 8.0f, 12.0f);
                chunk_speed = fabsf(2.0f * (fx_rand_float() - 0.5f) * 5.0f) + 15.0f;
                chunk_scale = fabsf(2.0f * (fx_rand_float() - 0.5f) * 0.3f) + 0.5f;
                chunk_life = fabsf(2.0f * (fx_rand_float() - 0.5f) * 0.2f) + 0.7f;
                debris_chunk_spawn(&blast_center.v, &work_vec.v, chunk_speed, chunk_scale, chunk_life, 0xFFFF);
                explosion_spawn_delayed_burst(&blast_center.v, 10, rad, 0.1f, 0.05f, 0.1f, -1);
                sub->done = 1;
            } else {
                ai_state->pose.fwd.y += 0.5f;
                basis_orthonormalize(&ai_state->pose.pos);
            }
            break;

        case AI_CRASH_SPIRAL:
            quat_from_unit_axis_angle(&rot_quat, &sub->axis, dt * 60.0f);
            quat_rotate_vector(&rot_quat, &ai_state->pose.vel, &work_vec.v);
            ai_state->pose.vel = work_vec.v;
            vec3_normalize_copy(&ai_state->pose.fwd, &work_vec.v);
            basis_orthonormalize(&ai_state->pose.pos);
            if (ai_state->pose.fwd.y < -0.7f) {
                f32 rad;
                rad_sq = get_sphere_radsq(F5_PTR_GET(entry->sub0C, PathHobInst), &blast_center.v);
                rad = sqrtf(rad_sq);
                explosion_spawn_delayed_burst(&blast_center.v, 5, rad * 0.5f, 0.1f, 0.05f, 0.1f, -1);
                sub->done = 1;
            } else {
                vec3_add_scaled(&ai_state->pose.pos, &ai_state->pose.vel, dt);
            }
            break;
        }

        if (sub->flags & AI_CRASH_SPIN_ROLL) {
            quat_from_unit_axis_angle(&rot_quat, &ai_state->pose.fwd, dt * 320.0f);
            quat_rotate_vector(&rot_quat, &ai_state->pose.up, &ai_state->pose.up);
            vec3_normalize(&ai_state->pose.up);
        }
        if (sub->flags & AI_CRASH_SPIN_PITCH) {
            vec3_cross_inline(&work_vec.v, &ai_state->pose.up, &ai_state->pose.fwd);
            quat_from_unit_axis_angle(&rot_quat, &work_vec.v, dt * 480.0f);
            quat_rotate_vector(&rot_quat, &ai_state->pose.up, &ai_state->pose.fwd);
            vec3_normalize(&ai_state->pose.fwd);
        }
    }
}

s32 ai_path_attach(PathUpdateActor *ai_state, UpdatePathDef *path_def, f32 speed, f32 start_progress, f32 roll_radius, f32 roll_angle, f32 y_offset) {
    return ai_path_attach_ex(ai_state, path_def, speed, start_progress, roll_radius, roll_angle, y_offset, 1) != 0;
}

s32 ai_path_attach_keep_state(PathUpdateActor *ai_state, UpdatePathDef *path_def, f32 speed, f32 start_progress, f32 roll_radius, f32 roll_angle, f32 y_offset) {
    return ai_path_attach_ex(ai_state, path_def, speed, start_progress, roll_radius, roll_angle, y_offset, 0) != 0;
}

s32 ai_path_set_turbulence(PathUpdateActor *ai_state, f32 turb_amp, f32 turb_damp, f32 max_slerp) {
    if (ai_state->move_mode == 1) {
        PathUpdateCtrl *sub = &ai_state->ctrl;
        sub->turb_amp = turb_amp;
        sub->turb_damp = turb_damp;
        sub->maxSlerp = max_slerp;
        return 1;
    }
    return 0;
}

void ai_path_apply_impulse(PathUpdateActor *ai_state, Vec3f *impulse) {

    if (ai_state->move_mode == 1) {
        PathUpdateCtrl *sub = &ai_state->ctrl;
        if (sub->bobAmp == 0.0f) {
            f32 world_mtx[4][4];
            f32 inv_mtx[4][4];
            VecBuf local_imp;

            pose_to_mtx34_scaled(world_mtx, actor_get_pose(ai_state->objId), 1.0f);
            mtx_inverse_3x3(inv_mtx, world_mtx);
            mtx34_rotate_vec3(inv_mtx, impulse, &local_imp);
            if (local_imp.v.x != 0.0f || local_imp.v.y != 0.0f) {
                f32 imp_angle;
                f32 yaw_delta;

                vec3_normalize(&local_imp);
                imp_angle = math_atan2_pos(local_imp.v.x, local_imp.v.y);
                yaw_delta = __sinf(2.0f * imp_angle) * 45.0f;
                sub->bobAngle = imp_angle * 57.29578f;
                sub->bobAmp = vec3_length(impulse);
                sub->bobT = 0.0f;
                sub->bobRate = 0.5f;
                sub->bank.z += yaw_delta;
            }
        }
    }
}

s32 ai_path_set_trail_params(PathUpdateActor *ai_state, f32 trail_scale, u8 color_r, u8 color_g, u8 color_b, s32 trail_param) {
    if (ai_state->move_mode == 1) {
        ai_state->ctrl.trail_width = trail_scale;
        ai_state->ctrl.trail_r = color_r;
        ai_state->ctrl.trail_g = color_g;
        ai_state->ctrl.trail_b = color_b;
        ai_state->ctrl.trail_param = trail_param;
        return 1;
    }
    return 0;
}

void ai_path_update_flags(PathUpdateActor *ai_state, u16 set_flags, u16 clear_flags) {
    ai_state->path_flags = (u16)((set_flags | ai_state->path_flags) & ~clear_flags);
}

void ai_path_trigger_pitch_up(PathUpdateActor *ai_state) {
    if (ai_state->move_mode == 1) {
        ai_state->ctrl.pitchRate.i = 0;
        ai_state->ctrl.pitchT = 1.0f;
    }
}

static __inline__ void zero_vel_vec(s32 *v) {
    v[0] = 0;
    v[1] = 0;
    v[2] = 0;
}

s32 ai_movement_set_mode(PathUpdateActor *ai_state, u8 move_mode) {
    switch (move_mode) {
    case AI_MOVE_STOP:
        zero_vel_vec(&ai_state->pose.raw.data[9]);
    case AI_MOVE_SLIDE:
        ai_state->move_mode = move_mode;
        return 1;
    case AI_MOVE_PATH:
        if (ai_state->saved_mode != move_mode) {
            ai_movement_set_mode(ai_state, 0);
            return 0;
        }
        ai_state->move_mode = ai_state->saved_mode;
        return 1;
    default:
        return 0;
    }
}

void ai_path_set_speed(PathUpdateActor *ai_state, f32 target_speed, f32 ramp_span, s32 by_distance) {
    f32 cur_speed;
    f32 rem_dist;
    u8 move_mode;

    move_mode = ai_state->move_mode;
    if (move_mode == 1) {
        cur_speed = ai_state->ctrl.speed;
        ai_state->ctrl.speedTarget = target_speed;
        if (target_speed != cur_speed) {
            ai_state->ctrl.speedStart = cur_speed;
            if (by_distance == 0) {
                if (ramp_span <= 0.0f) {
                    ai_state->ctrl.speedRate = 1e9f;
                } else {
                    ai_state->ctrl.speedRate = 1.0f / ramp_span;
                }
                ai_state->ctrl.speedT = 0.0f;
                ai_state->ctrl.speedMode = 0U;
            } else {
                rem_dist = ramp_span - ai_state->ctrl.curPos;
                if (rem_dist <= 0.0f) {
                    ai_state->ctrl.speedT = 0.0f;
                    ai_state->ctrl.speedMode = 0U;
                    ai_state->ctrl.speedRate = 1e9f;
                } else {
                    ai_state->ctrl.speedT = ramp_span;
                    ai_state->ctrl.speedRate = rem_dist;
                    ai_state->ctrl.speedMode = move_mode;
                }
            }
            ai_state->ctrl.speedActive = 1;
        }
    }
}

f32 ai_path_get_speed(PathUpdateActor *ai_state) {
    f32 ret = 0.0f;

    if (ai_state->move_mode == 1) {
        ret = ai_state->ctrl.speed;
    }
    return ret;
}

void ai_movement_stop(PathUpdateActor *ai_state) {
    ai_state->move_mode = 0;
}

f32 ai_path_set_hover_height(PathUpdateActor *ai_state, f32 hover_offset) {
    f32 ret = 0.0f;

    if (g_has_heightmap_terrain == 0) {
        return 0.0f;
    }
    if (ai_state->move_mode == 1) {
        ret = ai_state->ctrl.yOffset;
        if (hover_offset == 0.0f) {
            ai_state->ctrl.yOffset = hover_offset;
            ai_state->path_flags &= ~AI_PATH_FLAG_HOVER_MASK;
        } else {
            ai_state->ctrl.yOffset = hover_offset;
            ai_state->path_flags |= AI_PATH_FLAG_HOVER_MASK;
        }
    }
    return ret;
}

void ai_path_set_wave_motion(PathUpdateActor *ai_state, s32 wave_mode, f32 wave_amp, f32 wave_period, f32 wave_phase) {
    if (ai_state->move_mode == 1) {
        WaveMotionSub *sub = (WaveMotionSub *)&ai_state->ctrl.waveAmp;
        sub->wave_active = 1;
        sub->wave_mode = wave_mode;
        if (wave_mode == 0) {
            sub->wave_t = wave_phase;
        } else if (wave_mode == 1) {
            sub->wave_t = float_fmod_wrap(wave_phase + 0.166667f, 1.0f);
        }
        sub->wave_amp = wave_amp;
        sub->wave_rate = 1.0f / wave_period;
    }
}

s32 ai_wander_sphere_init(WanderActor *ai_state, void *zone_ptr, f32 move_speed, f32 turn_rate) {

    PathUpdatePose *pose;
    WanderSub *sub = &ai_state->sub;

    ai_state->move_mode = 2;
    pose = actor_get_pose(ai_state->id);
    sub->targetDir = pose->fwd;
    sub->timer = 0.0f;
    F5_PTR_SET(sub->zone, WanderBounds, (WanderBounds *)zone_ptr);
    sub->speed = move_speed;
    sub->turnRate = turn_rate;
    sub->turn_speed = turn_rate;
    sub->turn_done = 0;
    sub->turning = 0;
    sub->wander_turn_spd = sub->wander_ang_base = sub->wander_ang_var = sub->wander_time_base = sub->wander_time_var = sub->timer;
    return 1;
}

s32 ai_wander_sphere_set_random(WanderActor *ai_state, f32 time_base, f32 time_var, f32 ang_base, f32 ang_var, f32 turn_speed) {
    if (ai_state->move_mode == 2) {
        WanderSub *sub = &ai_state->sub;
        sub->timer = 0.0f;
        sub->wander_time_base = time_base;
        sub->wander_time_var = time_var;
        sub->wander_ang_base = ang_base;
        sub->wander_ang_var = ang_var;
        sub->wander_turn_spd = turn_speed;
        return 1;
    }
    return 0;
}

s32 ai_wander_box_init(WanderActor *ai_state, void *bounds_ptr, f32 move_speed, f32 turn_rate) {

    PathUpdatePose *pose;
    WanderSub *sub = &ai_state->sub;

    ai_state->move_mode = 3;
    pose = actor_get_pose(ai_state->id);
    sub->targetDir = pose->fwd;
    sub->timer = 0.0f;
    F5_PTR_SET(sub->zone, WanderBounds, (WanderBounds *)bounds_ptr);
    sub->speed = move_speed;
    sub->turnRate = turn_rate;
    sub->turn_speed = turn_rate;
    sub->turn_done = 0;
    sub->turning = 0;
    sub->wander_turn_spd = sub->wander_ang_base = sub->wander_ang_var = sub->wander_time_base = sub->wander_time_var = sub->timer;
    return 1;
}

s32 ai_wander_box_set_random(WanderActor *ai_state, f32 time_base, f32 time_var, f32 ang_base, f32 ang_var, f32 turn_speed) {
    if (ai_state->move_mode == 3) {
        WanderSub *sub = &ai_state->sub;
        sub->timer = 0.0f;
        sub->wander_time_base = time_base;
        sub->wander_time_var = time_var;
        sub->wander_ang_base = ang_base;
        sub->wander_ang_var = ang_var;
        sub->wander_turn_spd = turn_speed;
        return 1;
    }
    return 0;
}

void ai_path_occupant_add(UpdatePathDef *path_list, PathUpdateActor *ai_state) {

    u16 idx = g_path_occupant_free_head;

    g_path_occupant_free_head = ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[idx].next;
    if (g_path_occupant_free_head != INVALID_IDX_U16) {
        ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[g_path_occupant_free_head].prev = 0xFFFF;
    }

    ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[idx].next = path_list->occupant_head;
    if (((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[idx].next != INVALID_IDX_U16) {
        ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[idx].next].prev = idx;
    }

    path_list->occupant_head = idx;
    ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[idx].prev = 0xFFFF;
    ((PathOccupantNode *)F5_PTR_GET(g_path_occupant_nodes, void))[idx].actor_id = ai_state->objId;
}

void ai_movement_update_sector(PathUpdateActor *ai_state, Vec3f *prev_pos) {

    if (g_is_indoor_sector_level != 0) {
        PathActorEntry *entry = actor_get_entry(ai_state->objId);
        if (entry != NULL) {
            PathHobInst *model_inst = F5_PTR_GET(entry->sub0C, PathHobInst);
            if (model_inst != NULL && model_inst->sector_id != INVALID_IDX_U16) {
                f32 start_pos[16];
                f32 end_pos[16];
                f32 *start_ptr = start_pos;
                f32 end_y;

                start_pos[0] = prev_pos->x;
                start_ptr[1] = prev_pos->y - 1.0f;
                start_ptr[2] = prev_pos->z;
                end_y = ai_state->pose.p.pos.y - 1.0f;
                end_pos[0] = ai_state->pose.p.pos.x;
                end_pos[1] = end_y;
                end_pos[2] = ai_state->pose.p.pos.z;
                sector_coll_slide_move(model_inst->sector_id, start_pos, end_pos, &model_inst->sector_id, 0, 0, 1);
            }
        }
    }
}

s32 ai_crash_spiral_is_done(CrashActor *ai_state) {
    if (ai_state->move_mode == 6 && ai_state->sub.done != 0) {
        return 1;
    }
    return 0;
}

void pose_set_from_quat(void *pose_out, void *quat_in) {
    f32 mat[4][4];

    quat_to_matrix_convert(quat_in, mat);
    matrix_scatter_copy_orthonormalize(pose_out, mat);
}

void quat_from_fwd_up(f32 *out_quat, f32 *fwd, f32 *up) {
    f32 up_z = up[2];
    f32 cy;
    f32 cx;
    f32 cz;
    f32 s;
    f32 inv;

    cy = (fwd[2] * up[0]) - (fwd[0] * up_z);
    cx = (fwd[0] * up[1]) - (fwd[1] * up[0]);
    cz = (fwd[1] * up_z) - (fwd[2] * up[1]);
    inv = (up[0] + cy) + fwd[2];
    s = sqrtf(inv + 1.0f);
    out_quat[0] = s * 0.5f;
    inv = 0.5f / s;
    out_quat[1] = (cx - fwd[1]) * inv;
    out_quat[2] = (fwd[0] - up[2]) * inv;
    out_quat[3] = (up[1] - cz) * inv;
}
