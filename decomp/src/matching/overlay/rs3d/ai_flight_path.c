/* Merged Pure-C TU: overlay/rs3d/ai_flight_path (33 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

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
    f32 dist;
    u16 event_flags;
    u16 id;
} PathEventPt;
typedef struct {
    u8 pad0[0x10];
    Vec3f basePos;
    s32 count;          /* 0x1C */
    u8 pad20[0x4];
    F5_PTR_CELL(f32) pts;           /* 0x24 */
    u32 eventCount;     /* 0x28 */
    F5_PTR_CELL(PathEventPt) events;  /* 0x2C */
} SplinePathDef;
typedef struct {
    Vec3f pos;          /* 0x00 */
    Vec3f fwd;          /* 0x0C */
    Vec3f up;           /* 0x18 */
} PathActorPose;
typedef struct {
    f32 bank_x;             /* 0x00 (actor+0x0C) */
    f32 bank_y;             /* 0x04 */
    f32 bank_z;             /* 0x08 */
    f32 ground_norm_x;      /* 0x0C */
    f32 ground_norm_y;      /* 0x10 */
    f32 ground_norm_z;      /* 0x14 */
    s32 num_knots;          /* 0x18 (actor+0x24) */
    F5_PTR_CELL(f32) knots; /* 0x1C (actor+0x28) */
    s32 end_knot;           /* 0x20 */
    Vec3f spline_pos;       /* 0x24 */
    u8 pad30[0x18];         /* 0x30 */
    Vec3f spline_fwd;       /* 0x48 */
    Vec3f spline_up;        /* 0x54 */
    f32 y_offset_init;      /* 0x60 */
    s32 spline_seg;         /* 0x64 */
    s32 spline_prev_seg;    /* 0x68 */
    F5_PTR_CELL(SplinePathDef) path;     /* 0x6C */
    F5_PTR_CELL(void) next_path;        /* 0x70 */
    f32 speed;          /* 0x74 */
    f32 cur_dist;          /* 0x78 */
    f32 speed_start;          /* 0x7C */
    f32 speed_target;          /* 0x80 */
    u8 pad84[0x8];      /* 0x84 */
    s8 speed_active;           /* 0x8C */
    u8 pad8D[0x2];      /* 0x8D */
    s8 rot_flags;           /* 0x8F */
    u8 pad90[0x28];     /* 0x90 */
    s8 boost_flags;           /* 0xB8 */
    u8 padB9[0x17];     /* 0xB9 */
    F5_PTR_CELL(void) seg_count;        /* 0xD0 */
    f32 y_offset;          /* 0xD4 */
    s32 eventIdx;       /* 0xD8 */
    f32 nextEventDist;  /* 0xDC */
    f32 base_y_offset;          /* 0xE0 */
    f32 turb_amp;          /* 0xE4 */
    s32 turb_override;          /* 0xE8 */
    s32 turb_cur;          /* 0xEC */
    s32 turb_rate;          /* 0xF0 */
    f32 turb_ramp_time;          /* 0xF4 */
    f32 turb_rad_step;          /* 0xF8 */
    f32 turb_ang_step;          /* 0xFC */
    f32 turb_damp;         /* 0x100 */
    f32 turb_rad_cur;         /* 0x104 */
    f32 turb_rad_tgt;         /* 0x108 */
    s32 turb_rad_timer;         /* 0x10C */
    u8 pad110[0x4];     /* 0x110 */
    s32 turb_rad_delta;         /* 0x114 */
    u8 pad118[0x4];     /* 0x118 */
    s32 turb_ang_cur;         /* 0x11C */
    s32 turb_ang_tgt;         /* 0x120 */
    s32 turb_ang_timer;         /* 0x124 */
    u8 pad128[0x4];     /* 0x128 */
    s32 turb_ang_delta;         /* 0x12C */
    u8 pad130[0x4];     /* 0x130 */
    f32 prev_vel_x;         /* 0x134 */
    f32 prev_vel_y;         /* 0x138 */
    f32 prev_vel_z;         /* 0x13C */
    u8 cur_quat[0x10];    /* 0x140 */
    f32 max_slerp;         /* 0x150 */
    Vec3f world_pos;       /* 0x154 */
    f32 roll_radius;         /* 0x160 */
    f32 roll_angle;         /* 0x164 */
    u8 pad168[0x4];     /* 0x168 */
    f32 bob_amp;         /* 0x16C */
    u8 pad170[0xC];     /* 0x170 */
    f32 wave_amp;         /* 0x17C */
    u8 pad180[0x4];     /* 0x180 */
    f32 wave_t;         /* 0x184 */
    u8 pad188[0x1];     /* 0x188 */
    s8 wave_active;          /* 0x189 */
    u8 pad18A[0x2];     /* 0x18A */
    s32 pitch_rate;         /* 0x18C */
    s32 pitch_t;         /* 0x190 */
    s8 trail_r;          /* 0x194 */
    u8 pad195[0x1];     /* 0x195 */
    s8 trail_b;          /* 0x196 */
    u8 pad197[0x5];     /* 0x197 */
    f32 trail_width;         /* 0x19C */
} PathFollowSub;
typedef struct {
    u8 pad0[0xC];
    PathFollowSub sub;
    u8 pad1AC[0x2];
    u8 move_mode;          /* 0x1AE */
    s8 saved_mode;          /* 0x1AF */
    u8 pad1B0[0x7C];
    u32 id;             /* 0x22C */
} PathAttachActor;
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
    u8 pad0[0x74];
    f32 speed;
    s32 cur_dist;
    f32 speed_start;
    f32 speed_target;
    u8 pad84[0x48];
    u8 wait_flag;
} PathInitSub;
typedef struct {
    u8 pad0[0xC];
    PathInitSub sub;
} PathInitActor;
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
    u8 pad0[0x58];
    s32 no_branch_flag;
    PathBranchRule rules[4];
} PathBranchDef;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(PathBranchDef) state;
    F5_PTR_CELL(void) result;
} PathBranchCtrl;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} VecBuf;
typedef struct {
    f32 x, y, z, w;
} Quat;
typedef struct {
    Quat q;
    u8 pad[0x30];
} QuatBuf;
typedef struct {
    u8 pad0[8];
    f32 bank_z;           /* 0x08 */
    u8 padC[0x68];
    f32 speed;          /* 0x74 */
    u8 pad78[0x6C];
    f32 turb_amp;          /* 0xE4 */
    f32 turb_override;          /* 0xE8 */
    f32 turb_cur;          /* 0xEC */
    f32 turb_rate;          /* 0xF0 */
    f32 turb_ramp_time;          /* 0xF4 */
    f32 turb_rad_step;          /* 0xF8 */
    f32 turb_ang_step;          /* 0xFC */
    f32 turb_damp;         /* 0x100 */
    f32 turb_rad_cur;         /* 0x104 */
    f32 turb_rad_tgt;         /* 0x108 */
    f32 turb_rad_timer;         /* 0x10C */
    f32 turb_rad_t;         /* 0x110 */
    f32 turb_rad_delta;         /* 0x114 */
    f32 turb_rad_start;         /* 0x118 */
    f32 turb_ang_cur;         /* 0x11C */
    f32 turb_ang_tgt;         /* 0x120 */
    f32 turb_ang_timer;         /* 0x124 */
    f32 turb_ang_t;         /* 0x128 */
    f32 turb_ang_delta;         /* 0x12C */
    f32 turb_ang_start;         /* 0x130 */
    Vec3f prevVel;      /* 0x134 */
    Quat curQuat;       /* 0x140 */
    f32 maxSlerp;       /* 0x150 */
} PathTurbCtrl;
typedef struct {
    Vec3f pos;          /* 0x00 */
    Vec3f fwd;          /* 0x0C */
    Vec3f up;           /* 0x18 */
    Vec3f vel;          /* 0x24 */
} PathTurbPose;
typedef struct {
    f32 pos;
    s32 tag;
} EventWaypoint;
typedef struct {
    u8 pad0[0x28];
    s32 count;          /* 0x28 */
    F5_PTR_CELL(EventWaypoint) pts;   /* 0x2C */
} EventPathDef;
typedef struct {
    f32 x, y, z, w;
} EventQuat;
typedef struct {
    u8 pad0[0x78];
    F5_PTR_CELL(EventPathDef) path;    /* 0x78 */
    u8 pad7C[4];
    f32 speed;          /* 0x80 */
    f32 curPos;         /* 0x84 */
    u8 pad88[0x13];
    u8 flags9B;         /* 0x9B */
    EventQuat qStart;   /* 0x9C */
    EventQuat qCur;     /* 0xAC */
    f32 rotStart;       /* 0xBC */
    f32 rotRate;        /* 0xC0 */
    u8 padC4[0x20];
    s32 curIdx;         /* 0xE4 */
    u8 padE8[0x148];
    F5_PTR_CELL(void) spawn_def; /* 0x230 */
} EventPathActor;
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
    f32 pos;
    s32 tag;
} UpdateWaypoint;
typedef struct {
    u8 pad00[0x10];
    Vec3f origin;       /* 0x10 */
    s32 numKnots;       /* 0x1C */
    u8 pad20[0x04];
    F5_PTR_CELL(s32) knots;         /* 0x24 */
    s32 eventCount;     /* 0x28 */
    F5_PTR_CELL(UpdateWaypoint) events;/* 0x2C */
    u8 pad30[0x14];
    s32 counterId;      /* 0x44 */
    s32 counterDelta;   /* 0x48 */
    s32 flagId;         /* 0x4C */
    s32 flagOp;         /* 0x50 */
    s32 scriptOff;      /* 0x54 */
} UpdatePathDef;
typedef struct {
    s32 numKnots;       /* 0x00 (ctrl+0x18) */
    F5_PTR_CELL(s32) knots;         /* 0x04 (ctrl+0x1C) */
    s32 endVal;         /* 0x08 (ctrl+0x20) */
    Vec3f pos;          /* 0x0C (ctrl+0x24) */
    u8 pad18[0x18];
    Vec3f fwd;          /* 0x30 (ctrl+0x48) */
    Vec3f up;           /* 0x3C (ctrl+0x54) */
    u8 pad48[0x04];
    s32 curSeg;         /* 0x4C (ctrl+0x64) */
} SplineCursor;
typedef struct {
    u8 pad00[0x0C];
    Vec3f groundNorm;   /* 0x0C */
    SplineCursor spline; /* 0x18..0x68 */
    u8 pad68[0x04];
    F5_PTR_CELL(UpdatePathDef) curPath; /* 0x6C */
    F5_PTR_CELL(UpdatePathDef) nextPath;/* 0x70 */
    f32 speed;          /* 0x74 */
    f32 curPos;         /* 0x78 */
    f32 speedStart;     /* 0x7C */
    f32 speedTarget;    /* 0x80 */
    f32 speedT;         /* 0x84 */
    f32 speedRate;      /* 0x88 */
    u8 speedActive;     /* 0x8C */
    u8 speedMode;       /* 0x8D */
    u8 pad8E;
    u8 rotFlags;        /* 0x8F */
    Quat qStart;        /* 0x90 */
    Quat qEnd;          /* 0xA0 */
    f32 rotT;           /* 0xB0 */
    f32 rotRate;        /* 0xB4 */
    u8 boostFlags;      /* 0xB8 */
    u8 padB9[0x03];
    f32 boostT;         /* 0xBC */
    f32 boostRate;      /* 0xC0 */
    f32 boostRamp;      /* 0xC4 */
    f32 boostAmt;       /* 0xC8 */
    u8 waitFlag;        /* 0xCC */
    u8 padCD[0x03];
    s32 segCount;       /* 0xD0 */
    f32 yOffset;        /* 0xD4 */
    s32 curEventIdx;    /* 0xD8 */
    f32 nextEventPos;   /* 0xDC */
    u8 padE0[0x74];
    Vec3f worldPos;     /* 0x154 */
    f32 rollRadius;     /* 0x160 */
    f32 rollAngle;      /* 0x164 */
    f32 bobAngle;       /* 0x168 */
    f32 bobAmp;         /* 0x16C */
    f32 bobT;           /* 0x170 */
    f32 bobRate;        /* 0x174 */
    f32 bobRamp;        /* 0x178 */
    f32 waveAmp;        /* 0x17C */
    f32 waveRate;       /* 0x180 */
    f32 waveT;          /* 0x184 */
    u8 waveMode;        /* 0x188 */
    u8 waveActive;      /* 0x189 */
    u8 pad18A[0x02];
    union {
        f32 f;
        s32 i;
    } pitchRate;        /* 0x18C */
    f32 pitchT;         /* 0x190 */
} PathUpdateCtrl;
typedef struct {
    u8 pad00[0x08];
    u32 flags08;        /* 0x08 */
    PathUpdateCtrl ctrl; /* 0x0C..0x1A0 */
    u8 pad1A0[0x0C];
    u16 path_flags;     /* 0x1AC */
    u8 move_mode;       /* 0x1AE */
    u8 pad1AF[0x7D];
    s32 objId;          /* 0x22C */
    F5_PTR_CELL(void) spawn_def; /* 0x230 */
} PathUpdateActor;
typedef struct {
    Vec3f pos;          /* 0x00 */
    Vec3f fwd;          /* 0x0C */
    Vec3f up;           /* 0x18 */
    Vec3f vel;          /* 0x24 */
} PathUpdatePose;
typedef struct {
    u8 pad00[0x08];
    u16 flags08;        /* 0x08 */
} PathHobInst;
typedef struct {
    u8 pad00[0x0C];
    F5_PTR_CELL(PathHobInst) sub0C; /* 0x0C */
} PathActorEntry;
typedef struct {
    u8 pad0[0xB8];
    u8 boost_flags;
    u8 padB9[3];
    f32 boost_t;
    f32 boost_rate;
    f32 boost_ramp;
    f32 boost_amt;
    u8 padCC[0x9C];
    f32 bob_angle;
    f32 bob_amp;
    f32 bob_t;
    f32 bob_rate;
    f32 bob_ramp;
} EvadePathSub;
typedef struct {
    u8 pad0[0xC];
    EvadePathSub sub;
    u8 pad188[(0x230 - 0xC) - sizeof(EvadePathSub)];
    F5_PTR_CELL(void) spawn_def;
    Vec3f pos;
    Vec3f fwd;
} EvadeActor;
typedef struct {
    s32 proj_id;
    s32 attacker_id;
} EvadeHitMsg;
typedef struct {
    f32 boost_amt;
    f32 boost_dur;
    f32 bob_amp;
    f32 bob_dur;
} EvadeScriptCfg;
typedef struct {
    s32 data[12];
} PoseBackup48;
typedef struct {
    u8 pad_00[0xC4];
    u8 boost_flags;
    u8 pad_C5[0x1AE - 0xC5];
    u8 move_mode;
    u8 pad_1AF[0x22C - 0x1AF];
    s32 actor_id;
    F5_PTR_CELL(void) spawn_def;
    PoseBackup48 pose;
    f32 reticle_alpha;
} MoveUpdateActor;
typedef struct {
    s32 proj_id;
    s32 attacker_id;
    s16 weapon_type;
    u8 padA[0x16];
} EvadeThreatMsg;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(void) model_inst;
    u8 pad10[4];
    s32 actor_id;
} MoveActorEntry;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} SphereWanderPose;
typedef struct {
    u8 pad0[0x10];
    Vec3f center;
    f32 radius;
} SphereWanderZone;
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
    F5_PTR_CELL(SphereWanderZone) zone; /* 0x30 */
    u8 turning;             /* 0x34 */
    u8 turn_done;           /* 0x35 */
} SphereWanderSub;
typedef struct {
    u8 pad0[0xC];
    SphereWanderSub sub;
    u8 pad44[0x168];
    u16 flags;          /* 0x1AC */
    u8 pad1AE[0x7E];
    s32 id;             /* 0x22C */
} SphereWanderActor;
typedef struct {
    u8 pad0[0x10];
    Vec3f minPos;       /* 0x10 */
    u8 pad1C[0xC];
    Vec3f size;         /* 0x28 */
} BoxWanderBounds;
typedef struct {
    Vec3f pos;          /* 0x00 */
    Vec3f fwd;          /* 0x0C */
    Vec3f up;           /* 0x18 */
    Vec3f vel;          /* 0x24 */
} BoxWanderPose;
typedef struct {
    Vec3f targetDir;    /* 0x00 (actor+0x0C) */
    f32 turnSpeed;      /* 0x0C */
    f32 curTurnSpeed;   /* 0x10 */
    f32 moveSpeed;      /* 0x14 */
    f32 wanderTimer;    /* 0x18 */
    f32 wanderAngBase;  /* 0x1C */
    f32 wanderAngVar;   /* 0x20 */
    f32 wanderTimeBase; /* 0x24 */
    f32 wanderTimeVar;  /* 0x28 */
    f32 wanderTurnSpd;  /* 0x2C */
    F5_PTR_CELL(BoxWanderBounds) bounds; /* 0x30 */
    u8 turning;         /* 0x34 */
    u8 turnDone;        /* 0x35 */
} BoxWanderSub;
typedef struct {
    u8 pad0[0xC];
    BoxWanderSub sub;  /* 0x0C..0x44 */
    u8 pad44[0x168];
    u16 flags1AC;       /* 0x1AC */
    u8 pad1AE[0x7E];
    s32 id;             /* 0x22C */
} BoxWanderActor;
typedef struct {
    u16 prev;
    u16 next;
    s32 actor_id;
} PathOccupantNode;
typedef struct {
    u8 pad0[0x30];
    s32 occupant_head;
} LevelPathEntry;
typedef struct {
    u32 max_occupants;
    u8 pad4[0x14];
    u32 path_count;
    F5_PTR_CELL(LevelPathEntry *) paths;
} LevelPathData;
typedef struct {
    u16 prev;
    u16 next;
    s32 actor_id;
} PathOccupantLink;
typedef struct {
    u8 pad0[0x30];
    s32 head;
} PathOccupantList;
typedef struct {
    Vec3f center;
    f32 radiusSq;
} CrashStartSphere;
typedef struct {
    Vec3f pos;
    Vec3f dir;
} CrashStartPose;
typedef struct {
    u8 pad0[0x8];
    F5_PTR_CELL(void) pose;
    F5_PTR_CELL(void) model_inst;
} CrashStartEntry;
typedef struct {
    s8 done;
    s8 crash_phase;
    u8 pad2[0x2];
    s32 flags;
    u8 pad8[0x14];
    Vec3f axis;
    s32 trail_emitter;
    s32 aux_emitter;
} CrashStartSub;
typedef struct {
    u8 pad0[0xC];
    CrashStartSub sub;
    u8 pad3C[0x172];
    s8 move_mode;
    u8 pad1AF[0x7D];
    s32 id;
    u8 pad230[0x4];
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} CrashStartActor;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(CrashStartPose) camTr;
} CrashPlayerShip;
typedef struct {
    Vec3f center;
    f32 radiusSq;
} CrashUpdateSphere;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(void) pose;
    F5_PTR_CELL(void) model_inst;
} CrashUpdateEntry;
typedef struct {
    u8 done;       /* 0x00 (0x0C) */
    u8 state;      /* 0x01 (0x0D) */
    u8 pad2[2];
    u32 flags;     /* 0x04 (0x10) */
    f32 timer;     /* 0x08 (0x14) */
    u8 padC[0x10];
    Vec3f axis;    /* 0x1C (0x28) */
    s32 sfxHandle; /* 0x28 (0x34) */
} CrashUpdateSub;
typedef struct {
    u8 pad0[0xC];
    CrashUpdateSub sub;  /* 0x0C..0x38 */
    u8 pad38[0x1AE - 0x38];
    u8 move_mode;        /* 0x1AE */
    u8 pad1AF[0x22C - 0x1AF];
    s32 id;              /* 0x22C */
    u8 pad230[4];
    Vec3f pos;           /* 0x234 */
    Vec3f fwd;           /* 0x240 */
    Vec3f up;            /* 0x24C */
    Vec3f vel;           /* 0x258 */
} CrashUpdateActor;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} ImpulseVec3;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad[0x34];
} ImpulseVecBuf;
typedef struct {
    u8 pad_00[0x8];
    f32 bank_z;
    u8 pad_0C[0x15C];
    f32 bob_angle;
    f32 bob_amp;
    f32 bob_t;
    f32 bob_rate;
} ImpulsePathSub;
typedef struct {
    u8 pad_00[0xC];
    ImpulsePathSub sub;
    u8 pad_184[0x1A0 - 0x184];
    u8 r;
    u8 g;
    u8 b;
    u8 pad_1a3;
    s32 trail_param;
    f32 trail_scale;
    u8 pad_1ac[2];
    u8 move_mode;
    u8 pad_1af[0x22C - 0x1AF];
    s32 actor_id;
} ImpulsePathActor;
typedef struct {
    u8 pad_00[0x1AE];
    u8 move_mode;
    u8 saved_mode;
    u8 pad_1B0[0x258 - 0x1B0];
    s32 vel_words[3];
} ModeSwitchActor;
typedef struct {
    u8 pad_00[0xE0];
    f32 hover_offset;
    u8 pad_e4[0x1AC - 0xE4];
    u16 path_flags;
    u8 move_mode;
} HoverPathActor;
typedef struct {
    f32 wave_amp;
    f32 wave_rate;
    f32 wave_t;
    u8 wave_mode;
    u8 wave_active;
} WaveMotionSub;
typedef struct {
    u8 pad_00[0x188];
    WaveMotionSub sub;
    u8 pad_198[0x1AE - 0x198];
    u8 move_mode;
} WaveMotionActor;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SphereInitVec3;
typedef struct {
    u8 pad_00[0xC];
    SphereInitVec3 pos;
} SphereInitPose;
typedef struct {
    SphereInitVec3 pos;
    f32 turn_speed;
    f32 cur_turn_rate;
    f32 move_speed;
    f32 wander_timer;
    f32 wander_ang_base;
    f32 wander_ang_var;
    f32 wander_time_base;
    f32 wander_time_var;
    f32 wander_turn_spd;
    F5_PTR_CELL(void) zone_ptr;
    u8 turning;
    u8 turn_done;
} SphereInitSub;
typedef struct {
    u8 pad_00[0xC];
    SphereInitSub sub;
    u8 pad_44[0x1AE - 0x44];
    u8 move_mode;
    u8 pad_1af[0x22C - 0x1AF];
    s32 actor_id;
} SphereInitActor;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BoxInitVec3;
typedef struct {
    u8 pad_00[0xC];
    BoxInitVec3 pos;
} BoxInitPose;
typedef struct {
    BoxInitVec3 pos;
    f32 turn_speed;
    f32 cur_turn_rate;
    f32 move_speed;
    f32 wander_timer;
    f32 wander_ang_base;
    f32 wander_ang_var;
    f32 wander_time_base;
    f32 wander_time_var;
    f32 wander_turn_spd;
    F5_PTR_CELL(void) bounds_ptr;
    u8 turning;
    u8 turn_done;
} BoxInitSub;
typedef struct {
    u8 pad_00[0xC];
    BoxInitSub sub;
    u8 pad_44[0x1AE - 0x44];
    u8 move_mode;
    u8 pad_1af[0x22C - 0x1AF];
    s32 actor_id;
} BoxInitActor;
typedef struct {
    u16 prev;
    u16 next;
    s32 actor_id;
} PathAddNode;
typedef struct {
    u8 pad_00[0x30];
    u32 head;
} PathAddList;
typedef struct {
    u8 pad_00[0x22C];
    s32 id;
} PathAddActor;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SectorMoveVec3;
typedef struct {
    u8 pad_00[0xE];
    u16 sector_id;
} SectorHobInst;
typedef struct {
    u8 pad_00[0xC];
    F5_PTR_CELL(SectorHobInst) inner;
} SectorActorEntry;
typedef struct {
    u8 pad_00[0x22C];
    s32 id;
    u32 pad_230;
    SectorMoveVec3 pos;
} SectorMoveActor;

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
extern void matrix_to_quat(void *, EventQuat *);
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
extern void mtx34_rotate_vec3(f32 (*)[4], ImpulseVec3 *, ImpulseVecBuf *);
extern void mtx_inverse_3x3(f32 (*)[4], f32 (*)[4]);
extern f32 __sinf(f32);
extern void pose_to_mtx34_scaled(f32 (*)[4], void *, f32);
extern void sector_coll_slide_move(u16, f32 *, f32 *, u16 *, f32, void *, s32);
extern void quat_to_matrix_convert(void *, void *);
extern void matrix_scatter_copy_orthonormalize(void *, void *);
void ai_path_trigger_event(EventPathActor *ai_state, s32 event_id);
void ai_wander_sphere_update(SphereWanderActor *ai_state, f32 dt);
void ai_wander_box_update(BoxWanderActor *ai_state, f32 dt);
void ai_path_occupant_remove(PathOccupantList *path_list, PathAddActor *ai_state);
void ai_crash_spiral_update(CrashUpdateActor *ai_state, f32 dt);
void ai_path_update_flags(PathUpdateActor *ai_state, u16 set_flags, u16 clear_flags);
void ai_path_set_speed(PathUpdateActor *ai_state, f32 target_speed, f32 ramp_span, s32 by_distance);
f32 ai_path_set_hover_height(HoverPathActor *ai_state, f32 hover_offset);
void ai_path_occupant_add(PathAddList *path_list, PathAddActor *ai_state);
void ai_movement_update_sector(SectorMoveActor *ai_state, SectorMoveVec3 *prev_pos);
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

s32 ai_path_attach_ex(PathAttachActor *ai_state, SplinePathDef *path_def, f32 speed, f32 start_progress, f32 roll_radius, f32 roll_angle, f32 y_offset, u8 reset_state) {

    PathFollowSub *sub = &ai_state->sub;
    PathActorPose *pose;
    f32 zero;

    ai_state->saved_mode = 1;
    ai_state->move_mode = 1;
    sub->num_knots = path_def->count;
    F5_PTR_SET(sub->path, SplinePathDef, path_def);
    F5_PTR_SET(sub->next_path, void, 0);
    F5_PTR_SET(sub->seg_count, void, 0);
    F5_PTR_SET(sub->knots, f32, F5_PTR_GET(path_def->pts, f32));
    {
        s32 cnt = path_def->count;
        {
            s32 end_knot = ((s32 *)F5_PTR_GET(path_def->pts, f32))[cnt - 2];
            zero = 0.0f;
            sub->bank_z = zero;
            sub->bank_y = zero;
            sub->y_offset_init = y_offset;
            sub->bank_x = zero;
            sub->ground_norm_z = zero;
            sub->ground_norm_x = zero;
            sub->ground_norm_y = 1.0f;
            sub->speed_target = speed;
            sub->speed_start = speed;
            sub->speed = speed;
            sub->trail_width = zero;
            sub->spline_seg = 0;
            sub->spline_prev_seg = -1;
            sub->speed_active = 0;
            sub->rot_flags = 0;
            sub->boost_flags = 0;
            sub->end_knot = end_knot;
        }
    }
    sub->trail_r = 0;
    sub->trail_b = 0;

    if (start_progress > 1.0f) {
        sub->cur_dist = zero;
    } else {
        sub->cur_dist = start_progress * F5_PTR_GET(ai_state->sub.knots, f32)[ai_state->sub.num_knots - 3];
    }

    if (path_def->eventCount != 0) {
        sub->nextEventDist = F5_PTR_GET(path_def->events, PathEventPt)[0].dist;
    } else {
        sub->nextEventDist = 1e7f;
    }
    {
        u32 actor_id = ai_state->id;
        sub->eventIdx = 0;
        sub->base_y_offset = y_offset;
        sub->y_offset = 0.0f;
        pose = actor_get_pose(actor_id);
    }
    spline_eval_bspline(&sub->num_knots, &sub->spline_pos, sub->cur_dist);

    vec3_add(&pose->pos, &sub->spline_pos, &F5_PTR_GET(sub->path, SplinePathDef)->basePos);
    vec3_copy(&pose->fwd, &sub->spline_fwd);
    vec3_cross_inline(&pose->up, &sub->spline_fwd, &sub->spline_up);

    if (reset_state != 0) {
        f32 z2;
        sub->turb_amp = 0.0f;
        z2 = sub->turb_amp;
        sub->turb_override = 0;
        sub->turb_cur = 0;
        sub->turb_rate = 0;
        sub->turb_rad_timer = 0;
        sub->turb_ang_cur = 0;
        sub->turb_ang_tgt = 0;
        sub->turb_ang_timer = 0;
        sub->turb_rad_delta = 0;
        sub->turb_ang_delta = 0;
        sub->turb_ramp_time = 2.0f;
        sub->turb_rad_step = 0.05f;
        sub->turb_ang_step = 0.022f;
        sub->turb_rad_cur = 0.5f;
        sub->turb_rad_tgt = 0.5f;
        quat_from_cardinal_axis_angle(sub->cur_quat, 2, z2);
        sub->prev_vel_x = z2;
        sub->prev_vel_y = z2;
        sub->prev_vel_z = z2;
        sub->turb_damp = z2;
        sub->roll_radius = roll_radius;
        sub->max_slerp = 360.0f;
        sub->roll_angle = roll_angle;
        sub->world_pos = pose->pos;
        sub->bob_amp = z2;
        sub->wave_active = 0;
        sub->wave_t = z2;
        sub->wave_amp = z2;
    }

    sub->pitch_rate = 0;
    sub->pitch_t = 0;
    ai_path_occupant_add((PathAddList *)F5_PTR_GET(sub->path, SplinePathDef), (PathAddActor *)ai_state);

    while (sub->cur_dist >= sub->nextEventDist) {
        u16 *ev = level_obj_get_by_index(F5_U32_LO16(&F5_PTR_GET(F5_PTR_GET(sub->path, SplinePathDef)->events, PathEventPt)[sub->eventIdx].event_flags));
        if (ev != NULL && *ev == AI_PATH_EVT_ORIENT) {
            ai_path_trigger_event((EventPathActor *)ai_state, *(s32 *)&F5_PTR_GET(F5_PTR_GET(sub->path, SplinePathDef)->events, PathEventPt)[sub->eventIdx].event_flags);
        }
        {
            SplinePathDef *cur_path = F5_PTR_GET(sub->path, SplinePathDef);
            s32 next_idx = sub->eventIdx + 1;
            s32 event_cnt = cur_path->eventCount;
            sub->eventIdx = next_idx;
            if (next_idx < event_cnt) {
                sub->nextEventDist = F5_PTR_GET(cur_path->events, PathEventPt)[next_idx].dist;
            } else {
                sub->nextEventDist = 1000000.0f;
            }
        }
    }
    return 1;
}

s32 ai_path_init_from_script(PathInitActor *ai_state, s32 spawn_def) {

    f32 scale = 10.0f;
    PathInitSub *sub;
    ScriptPathCfg *cfg;

    if (g_is_indoor_sector_level != 0) {
        scale = 1.0f;
    }
    cfg = level_obj_get_ai_data(spawn_def);
    sub = &ai_state->sub;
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
            SplinePathDef *path_def = level_obj_get_by_index(path_ref & INVALID_IDX_U16);
            if (path_def != NULL) {
                attached = ai_path_attach_ex((PathAttachActor *)ai_state, path_def, path_speed, start_progress, roll_radius, roll_angle, y_offset, 1) != 0;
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
                ai_path_update_flags((PathUpdateActor *)ai_state, AI_PATH_FLAG_HOVER_MASK, 0);
                ai_path_set_hover_height((HoverPathActor *)ai_state, cfg->hover_height * scale);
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
            sub->wait_flag = wait_flag;
            if ((u8)wait_flag != 0) {
                sub->speed_target = sub->speed;
                sub->speed_start = sub->speed = 0.0f;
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

s32 ai_path_select_next_branch(void *unused_actor, PathBranchCtrl *branch_ctrl) {

    PathBranchDef *branch_def = F5_PTR_GET(branch_ctrl->state, PathBranchDef);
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
                void *res = level_obj_get_by_index(rule->target.id.entry_id);
                F5_PTR_SET(branch_ctrl->result, void, res);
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
        void *res;
        idx = (s32)(fx_rand_float() * (f32)fallback_count);
        if (idx >= fallback_count) {
            idx = fallback_count - 1;
        }
        res = level_obj_get_by_index(fallbacks[idx].id.entry_id);
        F5_PTR_SET(branch_ctrl->result, void, res);
        if (res != NULL) {
            return 1;
        }
    }

    F5_PTR_SET(branch_ctrl->result, void, F5_PTR_GET(branch_ctrl->state, PathBranchDef));
    return 1;
}

void ai_path_update_turbulence(void *ai_state, PathTurbCtrl *turb, PathTurbPose *pose, f32 dt) {

    QuatBuf roll_quat;
    VecBuf turb_offset;
    VecBuf local_offset;
    VecBuf vel_delta;
    VecBuf eff_vel;
    VecBuf turn_axis;
    QuatBuf turn_quat;
    QuatBuf slerp_quat;

    if (turb->turb_amp != 0.0f || turb->turb_override != 0.0f || turb->turb_cur != 0.0f) {
        {
            f32 target = (turb->turb_override == 0.0f) ? turb->turb_amp : turb->turb_override;
            if (turb->turb_cur != target) {
                if (turb->turb_rate == 0.0f) {
                    if (turb->turb_ramp_time != 0.0f) {
                        turb->turb_rate = fabsf(target - turb->turb_cur) / turb->turb_ramp_time;
                    } else {
                        turb->turb_rate = 100000.0f;
                    }
                }
                if (turb->turb_cur < target) {
                    turb->turb_cur += turb->turb_rate * dt;
                    if (turb->turb_cur > target - 0.01f) {
                        turb->turb_cur = target;
                        turb->turb_rate = 0.0f;
                    }
                } else {
                    turb->turb_cur -= turb->turb_rate * dt;
                    if (turb->turb_cur < target + 0.01f) {
                        turb->turb_cur = target;
                        turb->turb_rate = 0.0f;
                    }
                }
            }
        }

        turb->turb_rad_timer -= dt;
        if (turb->turb_rad_timer <= 0.0f) {
            f32 delta;
            turb->turb_rad_timer = 120.0f;
            delta = fabsf(2.0f * (fx_rand_float() - 0.5f) * 0.4f) + 0.1f;
            if (turb->turb_rad_delta > 0.0f) {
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
            turb->turb_rad_delta = turb->turb_rad_tgt - turb->turb_rad_cur;
        }

        if (turb->turb_rad_cur != turb->turb_rad_tgt) {
            turb->turb_rad_t += turb->turb_rad_step * (turb->speed * 0.25f);
            if (turb->turb_rad_t >= 1.0f) {
                turb->turb_rad_cur = turb->turb_rad_tgt;
                turb->turb_rad_timer = 0.0f;
            } else {
                turb->turb_rad_cur = turb->turb_rad_start + (1.0f - __cosf(turb->turb_rad_t * PI_F)) * 0.5f * turb->turb_rad_delta;
            }
        } else {
            turb->turb_rad_timer = 0.0f;
        }

        turb->turb_ang_timer -= dt;
        if (turb->turb_ang_timer <= 0.0f) {
            f32 range = 170.0f;
            f32 cur_delta = turb->turb_ang_delta;
            f32 diff;
            turb->turb_ang_timer = 120.0f;
            {
                f32 min_step = 10.0f;
                if (cur_delta < 0.0f) {
                    diff = fabsf(2.0f * (fx_rand_float() - 0.5f) * range) + min_step;
                } else {
                    diff = -(fabsf(2.0f * (fx_rand_float() - 0.5f) * range) + min_step);
                }
                diff *= turb->speed * 0.25f;
                turb->turb_ang_tgt = float_fmod_wrap(turb->turb_ang_cur + diff + 360.0f, 360.0f);
            }
            turb->turb_ang_t = 0.0f;
            diff = fabsf(turb->turb_ang_tgt - turb->turb_ang_cur);
            turb->turb_ang_start = turb->turb_ang_cur;
            if (diff > 180.0f) {
                diff = 360.0f - diff;
            }
            range = float_fmod_wrap(turb->turb_ang_cur + diff, 360.0f);
            if (range < turb->turb_ang_tgt - 1.0f || range > turb->turb_ang_tgt + 1.0f) {
                diff = -diff;
            }
            turb->turb_ang_delta = diff;
        }

        if (turb->turb_ang_cur != turb->turb_ang_tgt) {
            turb->turb_ang_t += turb->turb_ang_step;
            if (turb->turb_ang_t >= 1.0f) {
                turb->turb_ang_cur = turb->turb_ang_tgt;
                turb->turb_ang_timer = 0.0f;
            } else {
                turb->turb_ang_cur = turb->turb_ang_start + (1.0f - __cosf(turb->turb_ang_t * PI_F)) * 0.5f * turb->turb_ang_delta;
            }
        } else {
            turb->turb_ang_timer = 0.0f;
        }

        turb->turb_ang_cur = float_fmod_wrap(turb->turb_ang_cur, 360.0f);

        {
            f32 damp;
            local_offset.v.x = 0.0f;
            local_offset.v.y = __cosf(turb->turb_rad_cur * PI_F) * turb->turb_cur;
            damp = turb->bank_z * (turb->turb_damp * (turb->speed * 0.25f));
            if (damp < 90.0f) {
                local_offset.v.y *= __cosf(damp * DEG2RAD_F);
            } else {
                local_offset.v.y = 0.0f;
            }
            local_offset.v.z = 0.0f;
            local_offset.v.y *= turb->speed * 0.25f;
        }

        quat_from_unit_axis_angle(&roll_quat, &pose->fwd, -turb->turb_ang_cur);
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

void ai_path_trigger_event(EventPathActor *ai_state, s32 event_id) {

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
            spd = ai_state->speed * ev->arg_a.f;
        } else {
            if (g_is_indoor_sector_level != 0) {
                spd = ev->arg_a.f;
            } else {
                spd = ev->arg_a.f * 10.0f;
            }
        }
        if (ev->arg_d == 0) {
            ai_path_set_speed((PathUpdateActor *)ai_state, spd, ev->arg_c.f, 0);
        } else {
            for (idx = ai_state->curIdx; idx < F5_PTR_GET(ai_state->path, EventPathDef)->count; idx++) {
                if (F5_PTR_GET(F5_PTR_GET(ai_state->path, EventPathDef)->pts, EventWaypoint)[idx].tag == ev->arg_d) {
                    break;
                }
            }
            if (idx < F5_PTR_GET(ai_state->path, EventPathDef)->count) {
                ai_path_set_speed((PathUpdateActor *)ai_state, spd, F5_PTR_GET(F5_PTR_GET(ai_state->path, EventPathDef)->pts, EventWaypoint)[idx].pos, 1);
            }
        }
        break;
    }

    case AI_PATH_EVT_ORIENT:
        if (ev->arg_b == 0) {
            ai_state->qStart.x = ai_state->qCur.x;
            ai_state->qStart.y = ai_state->qCur.y;
            ai_state->qStart.z = ai_state->qCur.z;
            ai_state->qStart.w = ai_state->qCur.w;
            ai_state->flags9B &= AI_PATH_ROT_SPLINE_CLEAR;
            if (ev->arg_a.i != 0) {
                ai_state->flags9B |= AI_PATH_ROT_TO_SPLINE;
            } else {
                if (ai_state->flags9B == 0) {
                    ai_state->flags9B |= AI_PATH_ROT_FROM_SPLINE;
                }
                sincos_rotate_buffer_apply(rot_mtx, ev->rotX);
                rot_matrix_angle_neg_call(rot_mtx, ev->rotY);
                rot_matrix_angle_scaled_call(rot_mtx, ev->rotZ);
                matrix_to_quat(rot_mtx, &ai_state->qCur);
            }
            if (ev->arg_d == 0) {
                f32 dur = ev->arg_c.f;
                if (dur == 0.0f) {
                    ai_state->rotRate = 1e9f;
                } else {
                    ai_state->rotRate = 1.0f / dur;
                }
                ai_state->rotStart = 0.0f;
                ai_state->flags9B &= ~AI_PATH_ROT_BY_DIST;
            } else {
                for (idx = ai_state->curIdx; idx < F5_PTR_GET(ai_state->path, EventPathDef)->count; idx++) {
                    if (F5_PTR_GET(F5_PTR_GET(ai_state->path, EventPathDef)->pts, EventWaypoint)[idx].tag == ev->arg_d) {
                        break;
                    }
                }
                if (idx < F5_PTR_GET(ai_state->path, EventPathDef)->count) {
                    f32 dst = F5_PTR_GET(F5_PTR_GET(ai_state->path, EventPathDef)->pts, EventWaypoint)[idx].pos;
                    f32 rem = dst - ai_state->curPos;
                    if (rem <= 0.0f) {
                        ai_state->rotStart = 0.0f;
                        ai_state->rotRate = 1e9f;
                        ai_state->flags9B &= ~AI_PATH_ROT_BY_DIST;
                    } else {
                        ai_state->rotStart = dst;
                        ai_state->rotRate = rem;
                        ai_state->flags9B |= AI_PATH_ROT_BY_DIST;
                    }
                } else {
                    return;
                }
            }
            ai_state->flags9B = (ai_state->flags9B | AI_PATH_ROT_ACTIVE) & ~AI_PATH_ROT_HOLD;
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

void ai_path_trigger_evade(EvadeActor *ai_state, EvadeHitMsg *hit_msg) {

    f32 dir[4];
    Vec3f *src_pos;
    EvadeScriptCfg *cfg;
    f32 zero;
    EvadePathSub *sub;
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
    dir[0] = src_pos->x - ai_state->pos.x;
    dir[1] = src_pos->y - ai_state->pos.y;
    dir[2] = src_pos->z - ai_state->pos.z;
    sub = &ai_state->sub;
    vec3_normalize(dir);
    dot = ((dir[0] * ai_state->fwd.x) + (dir[1] * ai_state->fwd.y)) + (dir[2] * ai_state->fwd.z);
    if (((ai_state->fwd.x * dir[2]) - (dir[0] * ai_state->fwd.z)) < 0.0f) {
        oct_f = 2.0f - (2.0f * dot);
    } else {
        oct_f = (2.0f * dot) + 6.0f;
    }
    c_half = 0.5f;
    oct = ((((s32)(oct_f + c_half)) & 7) + 4) & 7;
    zero = 0.0f;
    half = c_half;
    if (oct != 6 && oct != 2 && cfg->boost_amt > zero && cfg->boost_dur > 0.0f) {
        sub->boost_t = 0.0f;
        sub->boost_rate = 1.0f / cfg->boost_dur;
        sub->boost_amt = cfg->boost_amt;
        if (((oct + 2) & 7) >= 4) {
            sub->boost_amt = -sub->boost_amt;
        }
        do {
            if (!(cfg->boost_dur > 1.0f)) {
                goto set_half;
            }
            sub->boost_ramp = sub->boost_rate * half;
            half = 0.0f;
            goto boost_ramp_ready;
        } while (0);
set_half:
        sub->boost_ramp = c_half;
boost_ramp_ready:
        sub->boost_flags |= 2;
    }
    if (cfg->bob_amp > 0.0f && cfg->bob_dur > 0.0f) {
        if (oct >= 5) {
            sub->bob_t = 0.0f;
            sub->bob_amp = cfg->bob_amp;
            sub->bob_angle = 270.0f;
            c_half = 1.0f / cfg->bob_dur;
            sub->bob_rate = c_half;
            half = (cfg->bob_dur > 2.0f) ? c_half : 0.5f;
            sub->bob_ramp = half;
        } else if (oct >= 1 && oct <= 3) {
            sub->bob_t = 0.0f;
            sub->bob_amp = cfg->bob_amp;
            sub->bob_angle = 90.0f;
            c_half = 1.0f / cfg->bob_dur;
            sub->bob_rate = c_half;
            half = (cfg->bob_dur > 2.0f) ? c_half : 0.5f;
            sub->bob_ramp = half;
        }
    }
}

void ai_movement_update(MoveUpdateActor *ai_state, f32 dt) {

    PoseBackup48 prev_pose;
    EvadeThreatMsg threat_msg;
    MoveActorEntry *actor_entry;

    actor_get_entry(ai_state->actor_id);
    switch (ai_state->move_mode) {
    case AI_MOVE_PATH:
        prev_pose = ai_state->pose;
        ai_path_update((PathUpdateActor *)ai_state, dt);
        ai_movement_update_sector((SectorMoveActor *)ai_state, (SectorMoveVec3 *)&prev_pose);
        if (ai_state->reticle_alpha > 0.9f && ai_state->boost_flags == 0) {
            mem_zero_dcache(&threat_msg, 0x20);
            threat_msg.proj_id = 0xFFFF;
            threat_msg.weapon_type = 0xE;
            threat_msg.attacker_id = g_player_actor_id;
            ai_path_trigger_evade((EvadeActor *)ai_state, (EvadeHitMsg *)&threat_msg);
        }
        break;
    case AI_MOVE_WANDER_SPHERE:
        ai_wander_sphere_update((SphereWanderActor *)ai_state, dt);
        break;
    case AI_MOVE_WANDER_BOX:
        ai_wander_box_update((BoxWanderActor *)ai_state, dt);
        break;
    case AI_MOVE_SLIDE:
        actor_entry = (MoveActorEntry *)actor_get_entry(ai_state->actor_id);
        if (actor_entry != NULL && F5_PTR_GET(actor_entry->model_inst, void) != NULL) {
            actor_coll_slide_move(actor_entry->actor_id, F5_PTR_GET(actor_entry->model_inst, void), &ai_state->pose, dt, 1.8f);
        }
        break;
    case AI_MOVE_CRASH_SPIRAL:
        prev_pose = ai_state->pose;
        ai_crash_spiral_update((CrashUpdateActor *)ai_state, dt);
        ai_movement_update_sector((SectorMoveActor *)ai_state, (SectorMoveVec3 *)&prev_pose);
        break;
    default:
        return;
    }
    trigger_volume_update(F5_PTR_GET(ai_state->spawn_def, void), &ai_state->pose);
}

void ai_wander_sphere_update(SphereWanderActor *ai_state, f32 dt) {

    VecBuf offset_from_center;
    VecBuf dir_from_center;
    VecBuf turn_quat;
    VecBuf inward_axis;
    VecBuf steer_axis;
    SphereWanderSub *sub = &ai_state->sub;
    SphereWanderPose *pose = actor_get_pose(ai_state->id);
    f32 len;
    f32 angle;
    f32 max_turn;

    {
        f32 vx = pose->vel.x;
        offset_from_center.v.x = (pose->pos.x + vx) - F5_PTR_GET(sub->zone, SphereWanderZone)->center.x;
    }
    {
        f32 vy = pose->vel.y;
        offset_from_center.v.y = (pose->pos.y + vy) - F5_PTR_GET(sub->zone, SphereWanderZone)->center.y;
    }
    {
        f32 vz = pose->vel.z;
        offset_from_center.v.z = (pose->pos.z + vz) - F5_PTR_GET(sub->zone, SphereWanderZone)->center.z;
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

        if (F5_PTR_GET(sub->zone, SphereWanderZone)->radius <= len) {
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
            } else if (F5_PTR_GET(sub->zone, SphereWanderZone)->radius + one <= len) {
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

void ai_wander_box_update(BoxWanderActor *ai_state, f32 dt) {

    VecBuf relPos;
    VecBuf toCenter;
    VecBuf wallNorm;
    VecBuf quat;
    VecBuf axis1;
    VecBuf axis2;
    BoxWanderSub *sub = &ai_state->sub;
    BoxWanderPose *pose = actor_get_pose(ai_state->id);
    s32 mask;
    f32 maxTurn;
    f32 ang;

    {
        f32 vx = pose->vel.x;
        relPos.v.x = (pose->pos.x + vx) - F5_PTR_GET(sub->bounds, BoxWanderBounds)->minPos.x;
    }
    {
        f32 vy = pose->vel.y;
        relPos.v.y = (pose->pos.y + vy) - F5_PTR_GET(sub->bounds, BoxWanderBounds)->minPos.y;
    }
    {
        f32 vz = pose->vel.z;
        relPos.v.z = (pose->pos.z + vz) - F5_PTR_GET(sub->bounds, BoxWanderBounds)->minPos.z;
    }

    toCenter.v.x = pose->pos.x - (F5_PTR_GET(sub->bounds, BoxWanderBounds)->minPos.x + F5_PTR_GET(sub->bounds, BoxWanderBounds)->size.x * 0.5f);
    toCenter.v.y = pose->pos.y - (F5_PTR_GET(sub->bounds, BoxWanderBounds)->minPos.y + F5_PTR_GET(sub->bounds, BoxWanderBounds)->size.y * 0.5f);
    toCenter.v.z = pose->pos.z - (F5_PTR_GET(sub->bounds, BoxWanderBounds)->minPos.z + F5_PTR_GET(sub->bounds, BoxWanderBounds)->size.z * 0.5f);
    vec3_normalize(&toCenter.v);

    mask = 0;
    if (relPos.v.x < 0.0f) {
        mask = 1;
    } else if (F5_PTR_GET(sub->bounds, BoxWanderBounds)->size.x < relPos.v.x) {
        mask = 2;
    }
    if (relPos.v.z < 0.0f) {
        mask |= 4;
    } else if (F5_PTR_GET(sub->bounds, BoxWanderBounds)->size.z < relPos.v.z) {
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
            if (sub->turnDone == 0) {
                quat_from_unit_axis_angle(&quat, &wallNorm.v, 180.0f);
                quat_rotate_vector(&quat, &pose->fwd, &toCenter.v);
                sub->turning = 1;
                sub->turnDone = 0;
                sub->targetDir.x = -toCenter.v.x;
                sub->targetDir.y = -toCenter.v.y;
                sub->targetDir.z = -toCenter.v.z;
                sub->curTurnSpeed = sub->turnSpeed;
            } else if (ang < 112.5f) {
            turn_inward:
                vec3_cross(&axis1.v, &toCenter.v, &pose->fwd);
                drive_trig_pair_step(&quat, &axis1.v, 180.0f - ang);
                quat_rotate_vector(&quat, &pose->fwd, &sub->targetDir);
                sub->turning = 1;
                sub->turnDone = 0;
                sub->curTurnSpeed = sub->turnSpeed;
            }
        } else if (relPos.v.x < -1.0f || F5_PTR_GET(sub->bounds, BoxWanderBounds)->size.x + 1.0f < relPos.v.x ||
                   relPos.v.z < -1.0f || F5_PTR_GET(sub->bounds, BoxWanderBounds)->size.z + 1.0f < relPos.v.z) {
            goto turn_inward;
        }
    } else {
        if (sub->wanderTimeBase != 0.0f) {
            sub->wanderTimer -= dt;
            if (sub->turning == 0 && sub->wanderTimer <= 0.0f) {
                sub->wanderTimer = sub->wanderTimeBase + fabsf(2.0f * (fx_rand_float() - 0.5f) * sub->wanderTimeVar);
                ang = sub->wanderAngBase + fabsf(2.0f * (fx_rand_float() - 0.5f) * sub->wanderAngVar);
                quat_from_unit_axis_angle(&quat, &pose->up, ((~fx_rand_int()) & 1) ? -ang : ang);
                quat_rotate_vector(&quat, &pose->fwd, &sub->targetDir);
                sub->turning = 1;
                sub->curTurnSpeed = sub->wanderTurnSpd;
            }
        }
        sub->turnDone = 0;
    }

    maxTurn = sub->curTurnSpeed * 30.0f * dt;
    if (ai_state->flags1AC & AI_PATH_FLAG_FOLLOW_TERRAIN) {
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
            sub->turnDone = 1;
        }
    }

    pose->vel.x = pose->fwd.x * sub->moveSpeed;
    pose->vel.y = pose->fwd.y * sub->moveSpeed;
    pose->vel.z = pose->fwd.z * sub->moveSpeed;
    pose->pos.x += pose->vel.x * dt;
    pose->pos.y += pose->vel.y * dt;
    pose->pos.z += pose->vel.z * dt;

    if (ai_state->flags1AC & AI_PATH_FLAG_FOLLOW_TERRAIN) {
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
        F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(g_level_data, LevelPathData)->paths, LevelPathEntry *), i, LevelPathEntry)->occupant_head = 0xFFFF;
    }
}

void ai_path_occupant_remove(PathOccupantList *path_list, PathAddActor *ai_state) {

    s32 cur;

    cur = path_list->head;
    if (cur != INVALID_IDX_U16) {
        do {
            if (((PathOccupantLink *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].actor_id == ai_state->id) {
                if (((PathOccupantLink *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].prev == INVALID_IDX_U16) {
                    path_list->head = ((PathOccupantLink *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].next;
                } else {
                    ((PathOccupantLink *)F5_PTR_GET(g_path_occupant_nodes, void))[((PathOccupantLink *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].prev].next = ((PathOccupantLink *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].next;
                }
                if (((PathOccupantLink *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].next != INVALID_IDX_U16) {
                    ((PathOccupantLink *)F5_PTR_GET(g_path_occupant_nodes, void))[((PathOccupantLink *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].next].prev = ((PathOccupantLink *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].prev;
                }
                ((PathOccupantLink *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].next = g_path_occupant_free_head;
                if (g_path_occupant_free_head != INVALID_IDX_U16) {
                    ((PathOccupantLink *)F5_PTR_GET(g_path_occupant_nodes, void))[g_path_occupant_free_head].prev = cur;
                }
                ((PathOccupantLink *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].prev = 0xFFFF;
                ((PathOccupantLink *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].actor_id = 0xFFFF;
                g_path_occupant_free_head = cur;
                return;
            }
            cur = ((PathOccupantLink *)F5_PTR_GET(g_path_occupant_nodes, void))[cur].next;
        } while (cur != INVALID_IDX_U16);
    }
}

void ai_crash_spiral_start(CrashStartActor *ai_state, s32 *hit_proj_id, s32 spin_flags_mask) {

    VecBuf right_axis;
    VecBuf blast_center;
    VecBuf roll_quat;
    CrashStartSub *sub = &ai_state->sub;
    CrashStartEntry *entry;
    s32 head_on;
    s32 near_cam;
    f32 max_dist;
    CrashStartPose *pose;
    f32 dx, dy, dz;

    ai_state->move_mode = 6;
    sub->done = 1;
    sub->aux_emitter = 0xFFFF;
    sub->trail_emitter = 0xFFFF;

    entry = (CrashStartEntry *)actor_get_entry(ai_state->id);
    if (entry != NULL && F5_PTR_GET(entry->model_inst, void) != NULL && F5_PTR_GET(entry->pose, void) != NULL) {
        head_on = 0;
        if (*hit_proj_id != INVALID_IDX_U16) {
            pose = actor_get_pose(*hit_proj_id);
            if (pose != NULL) {
                f32 dot = three_component_dot_product(&pose->dir, &ai_state->fwd);
                if (dot < -0.9396926f) {
                    head_on = 1;
                }
            }
        }

        near_cam = 0;
        pose = F5_PTR_GET(F5_PTR_GET(g_player_ship, CrashPlayerShip)->camTr, CrashStartPose);
        if (g_is_indoor_sector_level == 0) {
            max_dist = (g_has_heightmap_terrain != 0) ? 20.0f : 40.0f;
        } else {
            max_dist = 10.0f;
        }
        {
            Vec3f *pos = &ai_state->pos;
            dx = pose->pos.x - pos->x;
            dy = pose->pos.y - pos->y;
            dz = pose->pos.z - pos->z;
            if (sqrtf(dx * dx + dy * dy + dz * dz) < max_dist) {
                near_cam = 1;
            }

            if (vec3_length(&ai_state->vel) < 20.0f || (s16)(fx_rand_int() % 100) < 40) {
                CrashStartSphere *sph = hob_inst_get_bounds(F5_PTR_GET(entry->model_inst, void));
                blast_center.v = sph->center;
                explosion_spawn_delayed_burst(&blast_center.v, 5, sqrtf(sph->radiusSq) * 0.5f, 0.1f, 0.05f, 0.1f, -1);
                sub->done = 1;
            } else {
                s32 rand_spin = fx_rand_int() & AI_CRASH_SPIN_MASK;
                sub->flags = rand_spin & spin_flags_mask;
                if (head_on && near_cam) {
                    sub->trail_emitter = debris_trail_emitter_create(ai_state->id, pos, 0.5f, 50.0f, 1.5f);
                    vec3_cross_inline(&right_axis.v, &ai_state->up, &ai_state->fwd);
                    quat_from_unit_axis_angle(&roll_quat, &ai_state->fwd, 30.0f);
                    quat_rotate_vector(&roll_quat, &right_axis.v, &sub->axis);
                    sub->crash_phase = 2;
                } else {
                    sub->crash_phase = 0;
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

    CrashUpdateSphere *sph = hob_inst_get_bounds(model_inst);
    *out = sph->center;
    return sph->radiusSq;
}

static __inline__ void vec3_add_u13(Vec3f *dst, Vec3f *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

void ai_crash_spiral_update(CrashUpdateActor *ai_state, f32 dt) {

    VecBuf blast_center;
    VecBuf work_vec;
    VecBuf rot_quat;
    CrashUpdateSub *sub = &ai_state->sub;
    f32 rad_sq;

    if (sub->done == 0) {
        CrashUpdateEntry *entry = (CrashUpdateEntry *)actor_get_entry(ai_state->id);
        if (entry == NULL || F5_PTR_GET(entry->model_inst, void) == NULL || F5_PTR_GET(entry->pose, void) == NULL) {
            sub->done = 1;
            return;
        }
        switch (sub->state) {
        case AI_CRASH_FALLING:
            ai_state->vel.y += dt * 5.0f;
            vec3_add_scaled(&ai_state->pos, &ai_state->vel, dt);
            if (terrain_get_height_raw(ai_state->pos.x, ai_state->pos.z, 0) < ai_state->pos.y) {
                sub->state = 1;
                sub->timer = fabsf(2.0f * (fx_rand_float() - 0.5f)) + 0.2f;
                if (sub->sfxHandle != INVALID_IDX_U16) {
                    particle_emitter_destroy(sub->sfxHandle);
                }
                sub->sfxHandle = smoke_trail_emitter_spawn(&ai_state->pos, ai_state->id, 20.0f, 2.0f, 20.0f, 5.0f);
            } else {
                vec3_normalize_copy(&ai_state->fwd, &ai_state->vel);
                basis_orthonormalize(&ai_state->pos);
            }
            break;

        case AI_CRASH_SKIDDING:
            vec3_add_scaled(&ai_state->pos, &ai_state->vel, dt);
            ai_state->pos.y = terrain_get_height_raw(ai_state->pos.x, ai_state->pos.z, 0);
            sub->timer -= dt;
            if (sub->timer <= 0.0f) {
                f32 rad;
                f32 chunk_speed, chunk_scale, chunk_life;
                rad_sq = get_sphere_radsq(F5_PTR_GET(entry->model_inst, void), &blast_center.v);
                rad = sqrtf(rad_sq);
                random_cone_dir(&blast_center.v, &work_vec.v, rad * 0.5f, 0x1E, 0, 0);
                vec3_add_u13(&blast_center.v, &ai_state->pos);
                vec3_scale_random_range(&work_vec.v, 8.0f, 12.0f);
                chunk_speed = fabsf(2.0f * (fx_rand_float() - 0.5f) * 5.0f) + 15.0f;
                chunk_scale = fabsf(2.0f * (fx_rand_float() - 0.5f) * 0.3f) + 0.5f;
                chunk_life = fabsf(2.0f * (fx_rand_float() - 0.5f) * 0.2f) + 0.7f;
                debris_chunk_spawn(&blast_center.v, &work_vec.v, chunk_speed, chunk_scale, chunk_life, 0xFFFF);
                explosion_spawn_delayed_burst(&blast_center.v, 10, rad, 0.1f, 0.05f, 0.1f, -1);
                sub->done = 1;
            } else {
                ai_state->fwd.y += 0.5f;
                basis_orthonormalize(&ai_state->pos);
            }
            break;

        case AI_CRASH_SPIRAL:
            quat_from_unit_axis_angle(&rot_quat, &sub->axis, dt * 60.0f);
            quat_rotate_vector(&rot_quat, &ai_state->vel, &work_vec.v);
            ai_state->vel = work_vec.v;
            vec3_normalize_copy(&ai_state->fwd, &work_vec.v);
            basis_orthonormalize(&ai_state->pos);
            if (ai_state->fwd.y < -0.7f) {
                f32 rad;
                rad_sq = get_sphere_radsq(F5_PTR_GET(entry->model_inst, void), &blast_center.v);
                rad = sqrtf(rad_sq);
                explosion_spawn_delayed_burst(&blast_center.v, 5, rad * 0.5f, 0.1f, 0.05f, 0.1f, -1);
                sub->done = 1;
            } else {
                vec3_add_scaled(&ai_state->pos, &ai_state->vel, dt);
            }
            break;
        }

        if (sub->flags & AI_CRASH_SPIN_ROLL) {
            quat_from_unit_axis_angle(&rot_quat, &ai_state->fwd, dt * 320.0f);
            quat_rotate_vector(&rot_quat, &ai_state->up, &ai_state->up);
            vec3_normalize(&ai_state->up);
        }
        if (sub->flags & AI_CRASH_SPIN_PITCH) {
            vec3_cross_inline(&work_vec.v, &ai_state->up, &ai_state->fwd);
            quat_from_unit_axis_angle(&rot_quat, &work_vec.v, dt * 480.0f);
            quat_rotate_vector(&rot_quat, &ai_state->up, &ai_state->fwd);
            vec3_normalize(&ai_state->fwd);
        }
    }
}

s32 ai_path_attach(PathAttachActor *ai_state, SplinePathDef *path_def, f32 speed, f32 start_progress, f32 roll_radius, f32 roll_angle, f32 y_offset) {
    return ai_path_attach_ex(ai_state, path_def, speed, start_progress, roll_radius, roll_angle, y_offset, 1) != 0;
}

s32 ai_path_attach_keep_state(PathAttachActor *ai_state, SplinePathDef *path_def, f32 speed, f32 start_progress, f32 roll_radius, f32 roll_angle, f32 y_offset) {
    return ai_path_attach_ex(ai_state, path_def, speed, start_progress, roll_radius, roll_angle, y_offset, 0) != 0;
}

s32 ai_path_set_turbulence(PathAttachActor *ai_state, f32 turb_amp, f32 turb_damp, f32 max_slerp) {
    if (ai_state->move_mode == 1) {
        PathFollowSub *sub = &ai_state->sub;
        sub->turb_amp = turb_amp;
        sub->turb_damp = turb_damp;
        sub->max_slerp = max_slerp;
        return 1;
    }
    return 0;
}

void ai_path_apply_impulse(ImpulsePathActor *ai_state, ImpulseVec3 *impulse) {

    if (ai_state->move_mode == 1) {
        ImpulsePathSub *sub = &ai_state->sub;
        if (sub->bob_amp == 0.0f) {
            f32 world_mtx[4][4];
            f32 inv_mtx[4][4];
            ImpulseVecBuf local_imp;

            pose_to_mtx34_scaled(world_mtx, actor_get_pose(ai_state->actor_id), 1.0f);
            mtx_inverse_3x3(inv_mtx, world_mtx);
            mtx34_rotate_vec3(inv_mtx, impulse, &local_imp);
            if (local_imp.x != 0.0f || local_imp.y != 0.0f) {
                f32 imp_angle;
                f32 yaw_delta;

                vec3_normalize(&local_imp);
                imp_angle = math_atan2_pos(local_imp.x, local_imp.y);
                yaw_delta = __sinf(2.0f * imp_angle) * 45.0f;
                sub->bob_angle = imp_angle * 57.29578f;
                sub->bob_amp = vec3_length(impulse);
                sub->bob_t = 0.0f;
                sub->bob_rate = 0.5f;
                sub->bank_z += yaw_delta;
            }
        }
    }
}

s32 ai_path_set_trail_params(ImpulsePathActor *ai_state, f32 trail_scale, u8 color_r, u8 color_g, u8 color_b, s32 trail_param) {
    if (ai_state->move_mode == 1) {
        ai_state->trail_scale = trail_scale;
        ai_state->r = color_r;
        ai_state->g = color_g;
        ai_state->b = color_b;
        ai_state->trail_param = trail_param;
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

s32 ai_movement_set_mode(ModeSwitchActor *ai_state, u8 move_mode) {
    switch (move_mode) {
    case AI_MOVE_STOP:
        zero_vel_vec(ai_state->vel_words);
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

f32 ai_path_set_hover_height(HoverPathActor *ai_state, f32 hover_offset) {
    f32 ret = 0.0f;

    if (g_has_heightmap_terrain == 0) {
        return 0.0f;
    }
    if (ai_state->move_mode == 1) {
        ret = ai_state->hover_offset;
        if (hover_offset == 0.0f) {
            ai_state->hover_offset = hover_offset;
            ai_state->path_flags &= ~AI_PATH_FLAG_HOVER_MASK;
        } else {
            ai_state->hover_offset = hover_offset;
            ai_state->path_flags |= AI_PATH_FLAG_HOVER_MASK;
        }
    }
    return ret;
}

void ai_path_set_wave_motion(WaveMotionActor *ai_state, s32 wave_mode, f32 wave_amp, f32 wave_period, f32 wave_phase) {
    if (ai_state->move_mode == 1) {
        WaveMotionSub *sub = &ai_state->sub;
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

s32 ai_wander_sphere_init(SphereInitActor *ai_state, void *zone_ptr, f32 move_speed, f32 turn_rate) {

    SphereInitPose *pose;
    SphereInitSub *sub = &ai_state->sub;

    ai_state->move_mode = 2;
    pose = actor_get_pose(ai_state->actor_id);
    sub->pos = pose->pos;
    sub->wander_timer = 0.0f;
    F5_PTR_SET(sub->zone_ptr, void, zone_ptr);
    sub->move_speed = move_speed;
    sub->cur_turn_rate = turn_rate;
    sub->turn_speed = turn_rate;
    sub->turn_done = 0;
    sub->turning = 0;
    sub->wander_turn_spd = sub->wander_ang_base = sub->wander_ang_var = sub->wander_time_base = sub->wander_time_var = sub->wander_timer;
    return 1;
}

s32 ai_wander_sphere_set_random(SphereInitActor *ai_state, f32 time_base, f32 time_var, f32 ang_base, f32 ang_var, f32 turn_speed) {
    if (ai_state->move_mode == 2) {
        SphereInitSub *sub = &ai_state->sub;
        sub->wander_timer = 0.0f;
        sub->wander_time_base = time_base;
        sub->wander_time_var = time_var;
        sub->wander_ang_base = ang_base;
        sub->wander_ang_var = ang_var;
        sub->wander_turn_spd = turn_speed;
        return 1;
    }
    return 0;
}

s32 ai_wander_box_init(BoxInitActor *ai_state, void *bounds_ptr, f32 move_speed, f32 turn_rate) {

    BoxInitPose *pose;
    BoxInitSub *sub = &ai_state->sub;

    ai_state->move_mode = 3;
    pose = actor_get_pose(ai_state->actor_id);
    sub->pos = pose->pos;
    sub->wander_timer = 0.0f;
    F5_PTR_SET(sub->bounds_ptr, void, bounds_ptr);
    sub->move_speed = move_speed;
    sub->cur_turn_rate = turn_rate;
    sub->turn_speed = turn_rate;
    sub->turn_done = 0;
    sub->turning = 0;
    sub->wander_turn_spd = sub->wander_ang_base = sub->wander_ang_var = sub->wander_time_base = sub->wander_time_var = sub->wander_timer;
    return 1;
}

s32 ai_wander_box_set_random(BoxInitActor *ai_state, f32 time_base, f32 time_var, f32 ang_base, f32 ang_var, f32 turn_speed) {
    if (ai_state->move_mode == 3) {
        BoxInitSub *sub = &ai_state->sub;
        sub->wander_timer = 0.0f;
        sub->wander_time_base = time_base;
        sub->wander_time_var = time_var;
        sub->wander_ang_base = ang_base;
        sub->wander_ang_var = ang_var;
        sub->wander_turn_spd = turn_speed;
        return 1;
    }
    return 0;
}

void ai_path_occupant_add(PathAddList *path_list, PathAddActor *ai_state) {

    u16 idx = g_path_occupant_free_head;

    g_path_occupant_free_head = ((PathAddNode *)F5_PTR_GET(g_path_occupant_nodes, void))[idx].next;
    if (g_path_occupant_free_head != INVALID_IDX_U16) {
        ((PathAddNode *)F5_PTR_GET(g_path_occupant_nodes, void))[g_path_occupant_free_head].prev = 0xFFFF;
    }

    ((PathAddNode *)F5_PTR_GET(g_path_occupant_nodes, void))[idx].next = path_list->head;
    if (((PathAddNode *)F5_PTR_GET(g_path_occupant_nodes, void))[idx].next != INVALID_IDX_U16) {
        ((PathAddNode *)F5_PTR_GET(g_path_occupant_nodes, void))[((PathAddNode *)F5_PTR_GET(g_path_occupant_nodes, void))[idx].next].prev = idx;
    }

    path_list->head = idx;
    ((PathAddNode *)F5_PTR_GET(g_path_occupant_nodes, void))[idx].prev = 0xFFFF;
    ((PathAddNode *)F5_PTR_GET(g_path_occupant_nodes, void))[idx].actor_id = ai_state->id;
}

void ai_movement_update_sector(SectorMoveActor *ai_state, SectorMoveVec3 *prev_pos) {

    if (g_is_indoor_sector_level != 0) {
        SectorActorEntry *entry = (SectorActorEntry *)actor_get_entry(ai_state->id);
        if (entry != NULL) {
            SectorHobInst *model_inst = F5_PTR_GET(entry->inner, SectorHobInst);
            if (model_inst != NULL && model_inst->sector_id != INVALID_IDX_U16) {
                f32 start_pos[16];
                f32 end_pos[16];
                f32 *start_ptr = start_pos;
                f32 end_y;

                start_pos[0] = prev_pos->x;
                start_ptr[1] = prev_pos->y - 1.0f;
                start_ptr[2] = prev_pos->z;
                end_y = ai_state->pos.y - 1.0f;
                end_pos[0] = ai_state->pos.x;
                end_pos[1] = end_y;
                end_pos[2] = ai_state->pos.z;
                sector_coll_slide_move(model_inst->sector_id, start_pos, end_pos, &model_inst->sector_id, 0, 0, 1);
            }
        }
    }
}

s32 ai_crash_spiral_is_done(CrashUpdateActor *ai_state) {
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
