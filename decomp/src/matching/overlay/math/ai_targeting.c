/* Merged Pure-C TU: overlay/math/ai_targeting (45 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"

typedef enum AiTargetQueryMode {
    AI_TARGET_CLEAR              = 0,
    AI_TARGET_PLAYER_ONLY        = 1,
    AI_TARGET_AIR_UNITS          = 2,
    AI_TARGET_GROUND_UNITS       = 3,
    AI_TARGET_TURRETS            = 4,
    AI_TARGET_ALL_HOSTILE        = 5,
    AI_TARGET_BUILDINGS          = 6,
    AI_TARGET_PLAYER_ALLY_CHECK  = 7,
    AI_TARGET_AIR_ALLY_CHECK     = 8,
    AI_TARGET_GROUND_ALLY_CHECK  = 9,
    AI_TARGET_TURRET_ALLY_CHECK  = 10
} AiTargetQueryMode;

typedef enum AiWeaponSlotSel {
    AI_WEAPON_SLOT_PRIMARY   = 0,
    AI_WEAPON_SLOT_SECONDARY = 1
} AiWeaponSlotSel;

typedef enum AiDifficultyTier {
    AI_DIFFICULTY_NORMAL = 1,
    AI_DIFFICULTY_HARD   = 2
} AiDifficultyTier;

/* Actor entry & AI state bitflags */
enum {
    AI_STATE_FLAG_ALERTABLE   = 0x0010,
    ACTOR_ENTRY_FLAG_DEAD     = 0x0040,
    ACTOR_ENTRY_FACTION_SHIFT = 9,
    ACTOR_ENTRY_FACTION_MASK  = 0x0600,
    ACTOR_ENTRY_FACTION_CLEAR = 0xF9FF,
    ACTOR_ENTRY_FLAG_CONE_SKIP = 0x0800,
    AI_ALERT_STATE_MASK       = 0xFF
};
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

typedef struct {
    Vec3f v;
    u8 pad[0x34];
} VecBuf;
typedef struct {
    Vec3f pos;          /* 0x00 */
    Vec3f fwd;          /* 0x0C */
} AiPose;
typedef struct {
    u8 pad0[0x54];
    F5_PTR_CELL(s32) group_lists;
} AiLevelData;
typedef struct {
    u8 pad0[0x38];
    s32 id;
    u8 pad3C[0x4];
    s32 hp;
} AiGroupEntry;
typedef struct {
    u8 pad0[0x18];
    u16 flags;
} AiEntityFlags;
typedef struct {
    f32 minCos;         /* 0x00 (actor+0x1B0) */
    f32 maxDist;        /* 0x04 */
    f32 altMinCos;      /* 0x08 */
    f32 altMaxDist;     /* 0x0C */
    f32 timer;          /* 0x10 */
    u16 forcedTarget;   /* 0x14 */
    u16 forcedTargetB;  /* 0x16 */
    s32 target;         /* 0x18 */
    u8 hasTarget;       /* 0x1C */
    u8 enabled;         /* 0x1D */
    s8 isAllyMode;      /* 0x1E */
    u8 playerTargetToggle; /* 0x1F */
} AiTargetSys;
typedef struct {
    u8 pad0[0x1B0];
    AiTargetSys sys;  /* 0x1B0 */
    u8 pad1D0[0x5C];
    s32 id;             /* 0x22C */
    u8 pad230[0x4];
    Vec3f pos;          /* 0x234 */
    Vec3f dir;          /* 0x240 */
    u8 pad24C[0x1C];
    s16 team;           /* 0x268 */
    u8 pad26A[7];
    u8 alert_state;     /* 0x271 */
} ActorTarget;
typedef struct {
    u8 pad0[0x1B8];
    s32 playerId;       /* 0x1B8 */
} AiPlayerCraftMgr;
typedef struct {
    Vec3f pos;
    Vec3f dir;
} AiAltConePose;
typedef struct {
    f32 min_cos;
    f32 max_dist;
    f32 alt_min_cos;
    f32 alt_max_dist;
    u8 pad10[8];
    s32 handle;
    u8 has_target;
    u8 enabled;
    u16 pad1E;
} AiAltLockOn;
typedef struct {
    u8 pad0[0x1B0];
    AiAltLockOn lock;
    u8 pad1D0[0x64];
    AiAltConePose xf;
    u8 pad24C[0x25];
    u8 alert_state;
} AiAltLockActor;
typedef struct {
    u8 pad0[0x40];
    s32 hp;
} TargetNeg;
typedef struct {
    u8 pad0[0x18];
    u16 flags;
} TargetPos;
typedef struct {
    Vec3f pos;
    Vec3f dir;
} AiConePose;
typedef struct {
    f32 min_cos;
    f32 max_dist;
    f32 alt_min_cos;
    f32 alt_max_dist;
    u8 pad10[8];
    s32 handle;
    u8 has_target;
    u8 enabled;
    u16 pad1E;
} AiConeLockOn;
typedef struct {
    u8 pad0[0x1B0];
    AiConeLockOn lock;
    u8 pad1D0[0x64];
    AiConePose xf;
} AiConeLockActor;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
} AiTargetPoseBuf;
typedef struct {
    u8 pad0[0x1C];
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
} AiStaticTargetDef;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(void) pose;
    F5_PTR_CELL(void) model_inst;
} AiEntityPoseRef;
typedef s32 (*AiWeaponBurstCb)(void *, s32);
typedef struct {
    f32 burst_period;
    f32 cooldown_time;
    f32 fire_jitter;
    f32 fire_timer;
    f32 sub_delay_timer;
    f32 rate_scale;
    F5_FPTR_CELL(AiWeaponBurstCb) cb;
    s16 burst_count;
    s16 burst_shot_idx;
    s32 lof_dist;
    s16 max_range;
    s16 proj_speed;
    u8 sub_shot_idx;
    u8 hit_flag;
    s8 spread_byte;
    u8 burst_active;
} AiWeaponBurst;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;
typedef struct {
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
} AiTurnPose;
typedef struct {
    u8 pad0[0x18];
    s32 handle;
    u8 has_target;
    u8 enabled;
} AiTurnLockOn;
typedef struct {
    u8 pad0[0x1B0];
    AiTurnLockOn lock;
} AiTurnActor;
typedef struct {
    Vec3f pos;
    Vec3f dir;
} SpatialRay;
typedef struct {
    u8 pad0[0x1C];
    f32 dist;
    u8 pad20[0x20];
} HitInfo;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(void) model_inst;
} SpatialRayEntity;
typedef struct {
    s16 count;
    u16 pad2;
    s32 handles[8];
    f32 range;
    s16 done;
    u16 pad2A;
    f32 cur_dist;
    f32 dists[8];
    u32 iter;
    Vec3f scaled_dir;
    Vec3f origin;
} RayQuery;
typedef struct {
    Vec3f pos;
    Vec3f dir;
    f32 fov_deg;
    f32 max_dist;
    f32 min_dist;
    F5_PTR_CELL(u8) types;
    s32 ignore_handle;
    u8 skip_flag;
    u8 pad2D[3];
    s32 results[32];
} ConeQuery;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(Vec3f) pose;
    F5_PTR_CELL(void) model_inst;
    u8 pad10[8];
    u16 flags;
} SpatialConeEntity;
typedef struct {
    u8 pad0[0x1CE];
    u8 avoid_friendlies;
    u8 pad1CF[0x21];
    f32 slot0_lof_dist;
    s16 slot0_range;
    u8 pad1F6[0x3];
    char slot0_hit_flag;
    u8 pad1FA[0x22];
    f32 slot1_lof_dist;
    s16 slot1_range;
    u8 pad222[0x3];
    char slot1_hit_flag;
    u8 pad226[0x6];
    s32 actor_id;
    u8 pad230[0x38];
    s16 faction;
} AiLineOfFireActor;
typedef struct {
    u8 pad0[0x20];
    f32 lof_dist;
    s16 max_range;
    u8 pad26[0x3];
    char hit_flag;
} AiLineOfFireSlot;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(AiLineOfFireActor) actor;
    u8 pad14[0x4];
    u16 flags;
} AiLineOfFireObj;
typedef struct {
    s32 count;
    s32 hits[8];
    f32 dist;
    u8 pad38[0x50];
} AiLineOfFireRayRes;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
} TargetState;
typedef struct {
    Vec3f pos;
    f32 r2;
} AiLeadSphere;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(TargetState) pose;
    F5_PTR_CELL(void) model_inst;
} HandleObj;
typedef struct {
    u8 pad0[0x1C8];
    u32 target_id;
    u8 pad1CC[0x74];
    Vec3f fwd;
} AiShooterActor;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} AiAimPose;
typedef struct {
    Vec3f center;
    f32 radiusSq;
} AiAimSphere;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(void) model_inst;
} AiAimEntity;
typedef struct {
    u8 pad0[0x1C8];
    s32 targetId;
} AiAimActor;
typedef struct {
    u8 pad0[0x10];
    u16 kills;
} AiMissionOutcome;
typedef struct {
    Vec3f pos;
    Vec3f dir;
} ConeRay3D;
typedef struct {
    Vec3f pos;
    Vec3f dir;
} ConeRayXZ;
typedef struct {
    s32 class_id;
    s32 slot_flags;
    F5_PTR_CELL(Vec3f) pose;
} NearbyEntityEntry;
typedef struct {
    s32 forced_target_word;
    f32 cone_deg;
    f32 max_dist;
    f32 alt_cone_deg;
    f32 alt_max_dist;
    f32 burst_period;
    s32 burst_count;
    f32 fire_jitter;
    s32 unused_field;
    f32 cooldown_time;
} AiScriptWeaponDef;
typedef struct {
    u8 pad0[0x18];
    s32 target_id;
    u8 has_target;
    u8 enabled;
} AiLockCheckSub;
typedef struct {
    u8 pad0[0x1B0];
    AiLockCheckSub target_sys;
} AiLockCheckActor;
typedef struct {
    u8 pad0[0x40];
    s32 hp;
} AiStaticTargetHp;
typedef struct {
    u8 pad0[0x18];
    u16 flags;
} AiEntityFlagRef;
typedef struct {
    f32 burst_period;
    f32 cooldown_time;
    f32 fire_jitter;
    s32 fire_timer;
    f32 sub_delay_timer;
    f32 rate_scale;
    s32 fire_cb;
    s16 burst_count;
    s16 burst_shot_idx;
    s32 lof_dist;
    s16 max_range;
    s16 proj_speed;
    u8 sub_shot_idx;
    u8 hit_flag;
    s8 spread_byte;
    u8 burst_active;
} AiWeaponSlotCfg;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SpreadVec3;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} SpreadQuat;
typedef struct {
    SpreadVec3 pos;
    SpreadVec3 fwd;
    SpreadVec3 up;
} SpreadPose;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    u8 pad18[0x18];
} AiOffsetPose;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} LeadVec3;
typedef struct {
    LeadVec3 pos;
    u8 padC[0x18];
    LeadVec3 vel;
} LeadTargetState;
typedef struct {
    Vec3f pos;
    f32 radius_sq;
} AiTargetOffsetSphere;
typedef struct {
    Vec3f pos;
    u8 padC[0x24];
} AiTargetOffsetPose;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(AiTargetOffsetPose) pose;
    F5_PTR_CELL(void) model_inst;
} AiTargetOffsetEntity;
typedef struct {
    u8 pad0[0x1C8];
    s32 target_id;
} AiTargetOffsetActor;
typedef struct {
    Vec3f pos;
    f32 radius_sq;
} AiRadiusSphere;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(void) model_inst;
} AiRadiusEntity;
typedef struct {
    u8 pad0[0x234];
    u8 pos_start;
} AiDistActor;

typedef struct {
    u8 pad0[0x40];
    s32 hp;
} AiHealthSubView;
typedef struct {
    u8 pad0[4];
    s32 target_id;
    u8 pad8[2];
    u16 damage;
} AiDamageEventView;
typedef struct {
#ifdef PC_PORT
    /* PC_PORT: AiScriptWeaponDef.forced_target_word at +0x00 is a 32-bit s32 (swapped as u32
     * by pc_asset_endian.c). N64 R4300 is big-endian, so GCC 2.95.1 folded (u16)forced_target_word
     * into lhu at +0x02. On little-endian x86-64 the low 16 bits sit at +0x00, so swap order. */
    u16 flags;
    u16 pad2;
#else
    u8 pad0[2];
    u16 flags;
#endif
} AiScriptWeaponHighView;
typedef struct {
    u8 pad0[8];
    s32 flags;
    u8 padC[0x1A2];
    u8 evade;
    u8 pad1AF[1];
    AiTargetSys target_sys;
    AiWeaponSlotCfg weapon_slots[2];
    s32 hp;
    s32 actor_id;
    F5_PTR_CELL(AiHealthSubView) sub;
    u8 pad234[0x34];
    s16 faction;
    u8 pad26A[7];
    u8 alert_state;
} AiTargetingActorView;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(AiTargetingActorView) ai_ctx;
    u8 pad14[4];
    u16 flags;
} AiActorEntryView;

extern F5_PTR_CELL(AiLevelData) g_level_data;
extern s32 g_entity_type_lists[];
extern s32 g_ai_aggression_level;
extern s32 k_ai_player_target_chance[];
extern s32 k_ai_player_override_chance[];
extern AiPlayerCraftMgr g_player_craft_mgr;
extern AiTargetPoseBuf g_ai_target_pose_scratch;
extern s32 g_entity_list_shields;
extern s32 g_player_actor_id;
extern AiMissionOutcome g_mission_outcome;
extern f32 g_ai_aim_jitter_pitch;
extern f32 g_ai_aim_jitter_yaw;

extern s32 script_expand_entity_group(AiGroupEntry **, s32, s32, s32);
extern Vec3f *static_obj_get_entry_by_id(s32);
extern s32 fx_rand_int(void);
extern void pose_set_euler(void *, f32, f32, f32);
extern f32 fx_rand_float(void);
extern f32 math_acos_via_asin_complement(f32);
extern s32 coll_ray_vs_model(void *, Vec3f *, Vec3f *, HitInfo *, f32);
extern f32 __cosf(f32);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void ai_path_trigger_evade(void *, void *);
extern void actor_ai_on_death(void *);
extern AiScriptWeaponDef *level_obj_get_extra_data(s32);
extern F5_RET_ABI(s32, void) weapon_fire_projectile(s32, s32, s32, s32, s32, f32, f32);
extern void quat_multiply(SpreadQuat *, SpreadQuat *, SpreadQuat *);
extern void quat_from_unit_axis_angle(SpreadQuat *, SpreadVec3 *, f32);
extern f32 actor_mine_calc_yaw_to_target(void *, void *);
s16 ai_get_faction(AiTargetingActorView *actor);
void ai_clear_target(AiTargetingActorView *actor);
void ai_weapon_slot_init(AiWeaponSlotCfg *weapon, f32 burst_period, f32 cooldown_time, f32 burst_count, f32 fire_jitter, s32 fire_cb, f32 proj_speed, f32 max_range, f32 spread_deg);
s16 actor_get_faction(s32 actor_id);
void ai_predict_target_pos(LeadVec3 *origin, LeadTargetState *target_state, f32 proj_speed, LeadVec3 *out_pos);

extern f32 vec3_length(void *);
extern u32 actor_get_pose(u32);
extern AiActorEntryView *actor_get_entry();
extern s32 actor_list_iter_begin(u32, void *);
extern s32 actor_list_iter_next(void *);
extern u32 static_obj_get_def_by_id(s32);
extern void c_memcpy(void *, void *, s32);
extern Vec3f *hob_inst_get_bounds(void *);
extern void vec3_cross(void *, void *, void *);
extern f32 vec3_normalize(void *);
extern void drive_trig_pair_step(void *, void *, f32);
extern void quat_rotate_vector(void *, void *, void *);
extern void ai_get_dist_to_target_unused(s32, s32, s32, s32, s32);

static __inline__ s32 check_target(Vec3f *selfPos, ActorTarget *actor, Vec3f *tgtPos, f32 maxDist, f32 minCos, f32 *outDist) {

    VecBuf diff;
    f32 dist;

    diff.v.x = tgtPos->x - selfPos->x;
    diff.v.y = tgtPos->y - selfPos->y;
    diff.v.z = tgtPos->z - selfPos->z;
    dist = vec3_length(&diff.v);
    if (dist > maxDist || dist < 0.001f) {
        return 0;
    }
    if (three_component_dot_product(&actor->dir, &diff.v) / (vec3_length(&actor->dir) * dist) < minCos) {
        return 0;
    }
    *outDist = dist;
    return 1;
}

s32 ai_find_target_in_group(ActorTarget *actor, s32 group_idx) {

    AiGroupEntry *list[32];
    s32 i;
    f32 bestDist;
    s32 bestId;

    i = script_expand_entity_group(list, 0x14, F5_PTR_GET(F5_PTR_GET(g_level_data, AiLevelData)->group_lists, s32)[group_idx - 1], 0);
    if (i <= 0) {
        return 0xFFFF;
    }

    bestDist = 0.0f;
    i--;
    bestId = 0xFFFF;
    for (; i >= 0; i--) {
        AiGroupEntry *e = list[i];
        s32 id = e->id;
        if (id != INVALID_IDX_U16) {
            f32 dist;
            if (id < 0) {
                if (e->hp > 0) {
                    Vec3f *pos = static_obj_get_entry_by_id(id);
                    if (pos != NULL && check_target(&actor->pos, actor, pos, actor->sys.maxDist, actor->sys.minCos, &dist)) {
                        if (bestId == INVALID_IDX_U16 || dist < bestDist) {
                            bestId = id;
                            bestDist = dist;
                        }
                    }
                }
            } else {
                AiPose *tr = actor_get_pose(id);
                if (tr != NULL && !(actor_get_entry(id)->flags & ACTOR_ENTRY_FLAG_DEAD)) {
                    if (check_target(&actor->pos, actor, &tr->pos, actor->sys.maxDist, actor->sys.minCos, &dist)) {
                        if (bestId == INVALID_IDX_U16 || dist < bestDist) {
                            bestId = id;
                            bestDist = dist;
                        }
                    }
                }
            }
        }
    }
    return bestId;
}

static __inline__ s32 is_valid_id(u16 id) {
    s32 ok = 0;
    if (id != 0) {
        ok = (id != INVALID_IDX_U16);
    }
    return ok;
}

static __inline__ s32 check_cone(ActorTarget *self, s32 cand, f32 *maxDistPtr, f32 *minCosPtr, f32 *outDist) {

    VecBuf diff;
    AiPose *selfTr = actor_get_pose(self->id);
    AiPose *candTr = actor_get_pose(cand);
    f32 maxDist;
    f32 minCos;
    f32 dist;

#ifdef PC_PORT
    /* PC_PORT: Entity-list actors can lack a pose; N64 reads VA 0 silently while x86-64 SIGSEGVs. */
    if (selfTr == NULL || candTr == NULL) {
        return 0;
    }
#endif
    diff.v.x = candTr->pos.x - selfTr->pos.x;
    diff.v.y = candTr->pos.y - selfTr->pos.y;
    diff.v.z = candTr->pos.z - selfTr->pos.z;
    maxDist = *maxDistPtr;
    minCos = *minCosPtr;
    dist = vec3_length(&diff.v);
    if (dist > maxDist) {
        return 0;
    }
    if (dist < 0.001f) {
        return 0;
    }
    {
        f32 dot = three_component_dot_product(&selfTr->fwd, &diff.v);
        f32 cosAng = dot / (vec3_length(&selfTr->fwd) * dist);
        if (cosAng < minCos) {
            return 0;
        }
        *outDist = dist;
        return 1;
    }
}

static __inline__ void clear_target(AiTargetSys *sys) {
    if (sys->hasTarget == 1 && sys->target != INVALID_IDX_U16) {
        sys->target = INVALID_IDX_U16;
        sys->hasTarget = 0;
    }
}

s32 ai_acquire_target(ActorTarget *actor, u32 query_mode, u32 fallback_mode, f32 dt) {

    s32 groups[16];
    AiTargetSys *sys = &actor->sys;
    s32 iter;
    s32 ally_only;
    s32 groupCount;
    s32 skipPlayer;
    s32 best;
    f32 bestDist;
    f32 candDist;

    if (sys->enabled != 0 && actor->alert_state >= 3) {
        sys->timer -= dt;
        if (!(sys->timer > 0.0f)) {
            sys->timer = 1.0f;

retry:
            groupCount = 1;
            skipPlayer = 0;
            ally_only = 0;

            switch (query_mode) {
            case AI_TARGET_PLAYER_ALLY_CHECK:
                ally_only = 1;
            case AI_TARGET_PLAYER_ONLY:
                groups[0] = 0;
                skipPlayer = 1;
                break;
            case AI_TARGET_AIR_ALLY_CHECK:
                skipPlayer = 1;
                ally_only = 1;
            case AI_TARGET_AIR_UNITS:
                if (actor->team == 1) {
                    groups[0] = 6;
                } else {
                    groups[0] = 3;
                }
                break;
            case AI_TARGET_GROUND_ALLY_CHECK:
                skipPlayer = 1;
                ally_only = 1;
            case AI_TARGET_GROUND_UNITS:
                if (actor->team == 1) {
                    groups[0] = 4;
                } else {
                    groups[0] = 1;
                }
                break;
            case AI_TARGET_TURRET_ALLY_CHECK:
                skipPlayer = 1;
                ally_only = 1;
            case AI_TARGET_TURRETS:
                if (actor->team == 1) {
                    groups[0] = 5;
                } else {
                    groups[0] = 2;
                }
                break;
            case AI_TARGET_BUILDINGS:
                if (actor->team == 1) {
                    groups[0] = 15;
                } else {
                    groups[0] = 16;
                }
                break;
            case AI_TARGET_ALL_HOSTILE:
                if (actor->team == 1) {
                    groups[0] = 15;
                    groups[1] = 4;
                    groups[2] = 6;
                    groups[3] = 5;
                    groupCount = 4;
                } else if (actor->team == 0) {
                    groups[0] = 16;
                    groups[1] = 1;
                    groups[2] = 3;
                    groups[3] = 2;
                    groupCount = 4;
                } else {
                    groupCount = 0;
                }
                break;
            case AI_TARGET_CLEAR:
                clear_target(sys);
                return 0;
            }

            best = INVALID_IDX_U16;
            bestDist = 0.0f;
            if (is_valid_id(sys->forcedTarget)) {
                best = ai_find_target_in_group(actor, sys->forcedTarget);
            } else {
                s32 g;
                for (g = 0; g < groupCount; g++) {
                    s32 cand = actor_list_iter_begin(g_entity_type_lists[groups[g]], &iter);
                    while (cand != INVALID_IDX_U16) {
                        if ((ally_only == 0 || actor_get_faction(cand) == AI_FACTION_ALLY) && !(actor_get_entry(cand)->flags & ACTOR_ENTRY_FLAG_DEAD)) {
                            if (check_cone(actor, cand, &sys->maxDist, &sys->minCos, &candDist) == 1) {
                                if (best == INVALID_IDX_U16 || candDist < bestDist) {
                                    bestDist = candDist;
                                    best = cand;
                                }
                            }
                        }
                        cand = actor_list_iter_next(&iter);
                    }
                }
            }

            if (best == INVALID_IDX_U16 && fallback_mode != 0) {
                query_mode = fallback_mode;
                fallback_mode = 0;
                goto retry;
            }

            if (skipPlayer == 0 && actor->team == 1) {
                s32 forceOverride = 0;
                s32 doSearch = 0;
                f32 maxD, minC;

                if (best == INVALID_IDX_U16) {
                    doSearch = 1;
                } else if ((s16)(fx_rand_int() % 100) < k_ai_player_target_chance[g_ai_aggression_level]) {
                    doSearch = 1;
                }

                if ((s16)(fx_rand_int() % 100) < k_ai_player_override_chance[g_ai_aggression_level]) {
                    doSearch = 1;
                    forceOverride = 1;
                    maxD = sys->altMaxDist;
                    minC = sys->altMinCos;
                } else {
                    maxD = sys->maxDist;
                    minC = sys->minCos;
                }

                if (doSearch == 1) {
                    s32 cand = actor_list_iter_begin(g_entity_type_lists[0], &iter);
                    while (cand != INVALID_IDX_U16 && !(actor_get_entry(cand)->flags & ACTOR_ENTRY_FLAG_DEAD)) {
                        if (check_cone(actor, cand, &maxD, &minC, &candDist) == 1) {
                            if (forceOverride == 1) {
                                forceOverride = 0;
                                best = INVALID_IDX_U16;
                            }
                            if (best == INVALID_IDX_U16 || candDist < bestDist) {
                                bestDist = candDist;
                                best = cand;
                                ally_only = 1;
                            }
                        }
                        cand = actor_list_iter_next(&iter);
                    }
                }
            }

            if (best == g_player_craft_mgr.playerId || sys->playerTargetToggle == 1) {
                sys->playerTargetToggle = (sys->playerTargetToggle == 0);
                sys->timer = 5.0f;
            }
            sys->isAllyMode = ally_only;
            clear_target(sys);
            if (best != INVALID_IDX_U16) {
                sys->target = best;
                sys->hasTarget = 1;
                return 0;
            }
        }
    }
    return 0;
}

static inline u8 check_lock(AiAltLockOn *lock) {

    if (lock->enabled != 0 && lock->has_target != 0) {
        s32 inv = INVALID_IDX_U16;
        if (lock->handle != inv) {
            if (lock->handle < 0) {
                TargetNeg *t = static_obj_get_def_by_id(lock->handle);
                if (t != NULL) {
                    if (t->hp > 0) {
                        goto ok;
                    }
                }
            } else {
                TargetPos *t = actor_get_entry(lock->handle);
                if (t != NULL && !(t->flags & ACTOR_ENTRY_FLAG_DEAD)) {
                    goto ok;
                }
            }
            if (lock->has_target == 1 && lock->handle != inv) {
                lock->handle = inv;
                lock->has_target = 0;
            }
        }
    }
    return 0;
ok:
    return 1;
}

static inline s32 in_cone(AiAltConePose *xf, f32 max_dist, f32 min_cos, Vec3f *pos) {

    Vec3f diff;
    f32 len;
    f32 xz2;
    f32 dot;
    f32 len0;
    f32 cos_a;

    diff.x = pos->x - xf->pos.x;
    diff.y = pos->y - xf->pos.y;
    diff.z = pos->z - xf->pos.z;
    len = vec3_length(&diff);
    xz2 = diff.x * diff.x + diff.z * diff.z;
    if (xz2 > max_dist * max_dist) {
        return 0;
    }
    if (len < 0.001f) {
        return 1;
    }
    dot = three_component_dot_product(&xf->dir, &diff);
    len0 = vec3_length(&xf->dir);
    cos_a = dot / (len0 * vec3_length(&diff));
    if (xz2 < 1.0f && cos_a >= 0.0f) {
        return 1;
    }
    if (cos_a < min_cos) {
        return 0;
    }
    return 1;
}

s32 ai_is_target_in_alt_cone(AiAltLockActor *actor, AiAltConePose *pose) {

    AiAltLockOn *lock = &actor->lock;

    if (pose == NULL) {
        pose = &actor->xf;
    }
    if (check_lock(lock) == 0) {
        return 0;
    }
    if (actor->alert_state < 3) {
        return 0;
    }
    if (lock->handle < 0) {
        Vec3f *pos = static_obj_get_entry_by_id(lock->handle);
#ifdef PC_PORT
        /* PC_PORT: Guard NULL pose from static_obj_get_entry_by_id/actor_get_pose. */
        if (pos == NULL) {
            return 0;
        }
#endif
        return in_cone(pose, lock->alt_max_dist, lock->alt_min_cos, pos);
    } else {
        Vec3f *pos = actor_get_pose(lock->handle);
#ifdef PC_PORT
        if (pos == NULL) {
            return 0;
        }
#endif
        return in_cone(pose, lock->alt_max_dist, lock->alt_min_cos, pos);
    }
}

static inline u8 check_lock_u2(AiConeLockOn *lock) {

    if (lock->enabled != 0 && lock->has_target != 0) {
        s32 inv = INVALID_IDX_U16;
        if (lock->handle != inv) {
            if (lock->handle < 0) {
                TargetNeg *t = static_obj_get_def_by_id(lock->handle);
                if (t != NULL) {
                    if (t->hp > 0) {
                        goto ok;
                    }
                }
            } else {
                TargetPos *t = actor_get_entry(lock->handle);
                if (t != NULL && !(t->flags & ACTOR_ENTRY_FLAG_DEAD)) {
                    goto ok;
                }
            }
            if (lock->has_target == 1 && lock->handle != inv) {
                lock->handle = inv;
                lock->has_target = 0;
            }
        }
    }
    return 0;
ok:
    return 1;
}

static inline s32 in_cone_u2(AiConePose *xf, f32 max_dist, f32 min_cos, Vec3f *pos) {

    Vec3f diff;
    f32 len;
    f32 xz2;
    f32 dot;
    f32 len0;
    f32 cos_a;

    diff.x = pos->x - xf->pos.x;
    diff.y = pos->y - xf->pos.y;
    diff.z = pos->z - xf->pos.z;
    len = vec3_length(&diff);
    xz2 = diff.x * diff.x + diff.z * diff.z;
    if (xz2 > max_dist * max_dist) {
        return 0;
    }
    if (len < 0.001f) {
        return 1;
    }
    dot = three_component_dot_product(&xf->dir, &diff);
    len0 = vec3_length(&xf->dir);
    cos_a = dot / (len0 * vec3_length(&diff));
    if (xz2 < 1.0f && cos_a >= 0.0f) {
        return 1;
    }
    if (cos_a < min_cos) {
        return 0;
    }
    return 1;
}

s32 ai_is_target_in_cone(AiConeLockActor *actor, AiConePose *pose) {

    AiConeLockOn *lock = &actor->lock;

    if (pose == NULL) {
        pose = &actor->xf;
    }
    if (check_lock_u2(lock) == 0) {
        return 0;
    }
    if (lock->handle < 0) {
        Vec3f *pos = static_obj_get_entry_by_id(lock->handle);
#ifdef PC_PORT
        /* PC_PORT: Guard NULL pose from static_obj_get_entry_by_id/actor_get_pose. */
        if (pos == NULL) {
            return 0;
        }
#endif
        return in_cone_u2(pose, lock->max_dist, lock->min_cos, pos);
    } else {
        Vec3f *pos = actor_get_pose(lock->handle);
#ifdef PC_PORT
        if (pos == NULL) {
            return 0;
        }
#endif
        return in_cone_u2(pose, lock->max_dist, lock->min_cos, pos);
    }
}

void *ai_get_target_pose(AiTargetingActorView *actor, AiTargetPoseBuf *pose) {

    s32 id;

    id = actor->target_sys.target;
    if (id != INVALID_IDX_U16) {
        if (id < 0) {
            AiStaticTargetDef *def = static_obj_get_def_by_id(id);
            if (def != NULL) {
                if (pose != NULL) {
                    pose_set_euler(pose, def->rot_x, def->rot_y, def->rot_z);
                    pose->pos = *static_obj_get_entry_by_id(actor->target_sys.target);
                    pose->vel_x = pose->vel_y = pose->vel_z = 0.0f;
                    return pose;
                } else {
                    pose_set_euler(&g_ai_target_pose_scratch, def->rot_x, def->rot_y, def->rot_z);
                    g_ai_target_pose_scratch.pos = *static_obj_get_entry_by_id(actor->target_sys.target);
                    g_ai_target_pose_scratch.vel_x = g_ai_target_pose_scratch.vel_y = g_ai_target_pose_scratch.vel_z = 0.0f;
                    return &g_ai_target_pose_scratch;
                }
            }
        } else {
            AiEntityPoseRef *entry = actor_get_entry(id);
            if (entry != NULL) {
                if (pose == NULL) {
                    return F5_PTR_GET(entry->pose, void);
                }
                if (entry->model_inst == 0) {
                    return F5_PTR_GET(entry->pose, void);
                }
                c_memcpy(pose, F5_PTR_GET(entry->pose, void), 0x30);
                pose->pos = *hob_inst_get_bounds(F5_PTR_GET(entry->model_inst, void));
                return pose;
            }
            return NULL;
        }
    }
    return NULL;
}

void ai_weapon_burst_update(AiTargetingActorView *actor, AiWeaponBurst *weapon, f32 dt, f32 unused_scale) {

    if (F5_FPTR_GET(weapon->cb, AiWeaponBurstCb) != NULL) {
        weapon->fire_timer -= dt;
        if (weapon->fire_timer <= 0.0f || weapon->sub_delay_timer > 0.0f) {
            if (weapon->sub_delay_timer > 0.0f) {
                weapon->sub_delay_timer -= dt;
                if (weapon->sub_delay_timer <= 0.0f && weapon->burst_active != 0) {
                    weapon->sub_shot_idx++;
                    weapon->sub_delay_timer = 0.0f;
                    if (F5_FPTR_GET(weapon->cb, AiWeaponBurstCb)(actor_get_entry(actor->actor_id), (s8)weapon->sub_shot_idx) != 0) {
                        F5_FPTR_SET(weapon->cb, AiWeaponBurstCb, NULL);
                    }
                }
            } else if (weapon->burst_active != 0) {
                weapon->sub_shot_idx = 0;
                weapon->sub_delay_timer = 0.0f;
                if (F5_FPTR_GET(weapon->cb, AiWeaponBurstCb)(actor_get_entry(actor->actor_id), 0) != 0) {
                    F5_FPTR_SET(weapon->cb, AiWeaponBurstCb, NULL);
                }
                weapon->burst_shot_idx++;
                if (weapon->burst_shot_idx >= weapon->burst_count && weapon->cooldown_time != 0.0f) {
                    weapon->burst_active = 0;
                    weapon->fire_timer = weapon->cooldown_time;
                } else {
                    if (weapon->burst_shot_idx >= weapon->burst_count) {
                        weapon->burst_shot_idx = 0;
                    }
                    weapon->fire_timer = weapon->burst_period / (f32)weapon->burst_count;
                    if (weapon->fire_jitter != 0.0f) {
                        weapon->fire_timer += fabsf(2.0f * (fx_rand_float() - 0.5f) * weapon->fire_jitter);
                    }
                }
            } else {
                weapon->fire_timer = 0.0f;
                weapon->burst_active = 1;
                weapon->burst_shot_idx = 0;
                weapon->sub_delay_timer = 0.0f;
                weapon->sub_shot_idx = 0;
            }
        }
    }
}

static inline u8 check_lock_u5(AiTurnLockOn *lock) {

    if (lock->enabled != 0 && lock->has_target != 0) {
        s32 inv = INVALID_IDX_U16;
        if (lock->handle != inv) {
            if (lock->handle < 0) {
                TargetNeg *t = static_obj_get_def_by_id(lock->handle);
                if (t != NULL) {
                    if (t->hp > 0) {
                        goto ok;
                    }
                }
            } else {
                TargetPos *t = actor_get_entry(lock->handle);
                if (t != NULL && !(t->flags & ACTOR_ENTRY_FLAG_DEAD)) {
                    goto ok;
                }
            }
            if (lock->has_target == 1 && lock->handle != inv) {
                lock->handle = inv;
                lock->has_target = 0;
            }
        }
    }
    return 0;
ok:
    return 1;
}

static inline f32 get_angle_and_axis(AiTurnPose *xf, Vec3f *target, Vec3f *out_axis) {

    Vec3f diff;
    Vec3f axis;
    f32 dot;
    f32 len0;
    f32 ang;

    diff.x = target->x - xf->pos.x;
    diff.y = target->y - xf->pos.y;
    diff.z = target->z - xf->pos.z;
    dot = three_component_dot_product(&xf->dir, &diff);
    len0 = vec3_length(&xf->dir);
    ang = math_acos_via_asin_complement(dot / (len0 * vec3_length(&diff))) * RAD2DEG_F;
    vec3_cross(&axis, &xf->dir, &diff);
    if (vec3_length(&axis) != 0.0f) {
        vec3_normalize(&axis);
    }
    *out_axis = axis;
    return ang;
}

void ai_turn_toward_lead_target(AiTurnActor *actor, AiTurnPose *pose, f32 proj_speed, f32 max_turn_deg) {

    Vec3f target_pos;
    Vec3f lead_pos;
    f32 ang;

    if (check_lock_u5(&actor->lock) == 0) {
        return;
    }
    ai_predict_target_pos(pose, ai_get_target_pose(actor, &target_pos), proj_speed, &lead_pos);
    target_pos = lead_pos;
    ang = get_angle_and_axis(pose, &target_pos, &lead_pos);
    if (fabsf(ang) > 0.1f) {
        Quat q;
        if (ang > max_turn_deg) {
            ang = max_turn_deg;
        } else if (ang < -max_turn_deg) {
            ang = -max_turn_deg;
        }
        drive_trig_pair_step(&q, &lead_pos, ang);
        quat_rotate_vector(&q, &pose->dir, &pose->dir);
        quat_rotate_vector(&q, &pose->up, &pose->up);
    }
}

static __inline__ void swap_kv(f32 *keys, s32 *vals, s32 i, s32 j) {
    f32 tf = keys[i];
    s32 tv;

    keys[i] = keys[j];
    keys[j] = tf;
    tv = vals[i];
    vals[i] = vals[j];
    vals[j] = tv;
}

void quicksort_f32_s32_pairs(f32 *keys, s32 *vals, s32 left, s32 right) {
    s32 i;
    s32 last;

    if (left >= right) {
        return;
    }
    swap_kv(keys, vals, left, (left + right) / 2);
    last = left;
    for (i = left + 1; i <= right; i++) {
        if (keys[i] < keys[left]) {
            swap_kv(keys, vals, ++last, i);
        }
    }
    swap_kv(keys, vals, left, last);
    quicksort_f32_s32_pairs(keys, vals, left, last - 1);
    quicksort_f32_s32_pairs(keys, vals, last + 1, right);
}

static inline s32 next_hit_start(RayQuery *q, s32 list_handle) {

    s32 handle = actor_list_iter_begin(list_handle, &q->iter);
    while (handle != INVALID_IDX_U16) {
        SpatialRayEntity *h = actor_get_entry(handle);
        if (h != NULL && F5_PTR_GET(h->model_inst, void) != NULL) {
            HitInfo hit;
            if (coll_ray_vs_model(F5_PTR_GET(h->model_inst, void), &q->origin, &q->scaled_dir, &hit, 1.0f) != 0) {
                q->cur_dist = hit.dist;
                return handle;
            }
        }
        handle = actor_list_iter_next(&q->iter);
    }
    q->done = 1;
    return 0xFFFF;
}

static inline s32 next_hit_step(RayQuery *q) {

    if (q->done == 0) {
        s32 handle = actor_list_iter_next(&q->iter);
        while (handle != INVALID_IDX_U16) {
            SpatialRayEntity *h = actor_get_entry(handle);
            if (h != NULL && F5_PTR_GET(h->model_inst, void) != NULL) {
                HitInfo hit;
                if (coll_ray_vs_model(F5_PTR_GET(h->model_inst, void), &q->origin, &q->scaled_dir, &hit, 1.0f) != 0) {
                    q->cur_dist = hit.dist;
                    return handle;
                }
            }
            handle = actor_list_iter_next(&q->iter);
        }
        q->done = 1;
    }
    return 0xFFFF;
}

s16 spatial_raycast_entity_list(SpatialRay *ray, s32 list_handle, RayQuery *query) {
    s32 handle;

    query->done = 0;
    query->origin = ray->pos;
    query->cur_dist = 0.0f;
    query->scaled_dir.x = ray->dir.x * query->range;
    query->scaled_dir.y = ray->dir.y * query->range;
    query->scaled_dir.z = ray->dir.z * query->range;
    query->count = 0;

    handle = next_hit_start(query, list_handle);
    while (query->count < 8 && handle != INVALID_IDX_U16) {
        query->dists[query->count] = query->cur_dist;
        query->handles[query->count] = handle;
        query->count++;
        handle = next_hit_step(query);
    }

    if (query->count >= 3) {
        quicksort_f32_s32_pairs(query->dists, query->handles, 0, query->count - 1);
    } else if (query->count == 2) {
        if (query->dists[0] > query->dists[1]) {
            f32 td = query->dists[0];
            s32 th = query->handles[0];
            query->dists[0] = query->dists[1];
            query->dists[1] = td;
            query->handles[0] = query->handles[1];
            query->handles[1] = th;
        }
    }
    return query->count;
}

s32 spatial_cone_query_entities(ConeQuery *query) {

    Vec3f diff;
    f32 scores[32];
    u32 iter;
    f32 min_cos;
    s32 count = 0;
    s32 ti = 0;

    min_cos = __cosf(query->fov_deg * DEG2RAD_F);
    query->results[0] = INVALID_IDX_U16;
    while (F5_PTR_GET(query->types, u8)[ti] != INVALID_IDX_U8) {
        s32 handle;
        for (handle = actor_list_iter_begin(g_entity_type_lists[F5_PTR_GET(query->types, u8)[ti]], &iter);
             handle != INVALID_IDX_U16;
             handle = actor_list_iter_next(&iter)) {
            Vec3f *pdiff = &diff;
            if (handle != query->ignore_handle) {
                SpatialConeEntity *h = actor_get_entry(handle);
                if (query->skip_flag == 0 || !(h->flags & ACTOR_ENTRY_FLAG_CONE_SKIP)) {
                    Vec3f *pos;
                    if (F5_PTR_GET(h->model_inst, void) != NULL) {
                        *pdiff = *hob_inst_get_bounds(F5_PTR_GET(h->model_inst, void));
                        pos = pdiff;
                    } else {
                        pos = F5_PTR_GET(h->pose, Vec3f);
                        if (pos == NULL) {
                            continue;
                        }
                    }
                    {
                        f32 dist2;
                        diff.x = pos->x - query->pos.x;
                        diff.y = pos->y - query->pos.y;
                        diff.z = pos->z - query->pos.z;
                        dist2 = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
                        if (dist2 <= query->max_dist * query->max_dist && dist2 >= query->min_dist * query->min_dist) {
                            f32 dot = three_component_dot_product(&query->dir, &diff);
                            f32 cos_a = dot / vec3_length(&diff);
                            if (cos_a >= min_cos) {
                                query->results[count] = handle;
                                scores[count] = (1.0f - cos_a) * 100.0f + sqrtf(dist2);
                                count++;
                                if (count == 32) {
                                    goto done;
                                }
                            }
                        }
                    }
                }
            }
        }
        ti++;
    }
done:
    if (count >= 3) {
        quicksort_f32_s32_pairs(scores, query->results, 0, count - 1);
    } else if (count == 2) {
        if (scores[0] > scores[1]) {
            f32 ts = scores[0];
            s32 th = query->results[0];
            scores[0] = scores[1];
            scores[1] = ts;
            query->results[0] = query->results[1];
            query->results[1] = th;
        }
    }
    return count;
}

s32 ai_check_line_of_fire(AiLineOfFireActor *actor, void *ray, u32 slot_sel, f32 *out_dist) {

    AiLineOfFireRayRes res;
    f32 maxDist;
    char hitFlag;
    s32 count;
    s32 i;

    switch (slot_sel) {
    case AI_WEAPON_SLOT_PRIMARY:
        maxDist = (f32)actor->slot0_range;
        break;
    case AI_WEAPON_SLOT_SECONDARY:
        maxDist = (f32)actor->slot1_range;
        break;
    default:
        maxDist = (f32)((AiLineOfFireSlot *)slot_sel)->max_range;
        break;
    }

    hitFlag = 0;
    res.dist = maxDist;
    count = spatial_raycast_entity_list(ray, g_entity_list_shields, &res);

    if (res.dist != maxDist) {
        hitFlag = 1;
        if (out_dist != NULL) {
            *out_dist = res.dist;
        }
    } else if (out_dist != NULL) {
        *out_dist = 0.0f;
    }

    switch (slot_sel) {
    case AI_WEAPON_SLOT_PRIMARY:
        actor->slot0_lof_dist = res.dist;
        actor->slot0_hit_flag = hitFlag;
        break;
    case AI_WEAPON_SLOT_SECONDARY:
        actor->slot1_lof_dist = res.dist;
        actor->slot1_hit_flag = hitFlag;
        break;
    default:
        ((AiLineOfFireSlot *)slot_sel)->hit_flag = hitFlag;
        ((AiLineOfFireSlot *)slot_sel)->lof_dist = res.dist;
        break;
    }

    if (count == 0) {
        return 1;
    }

    if (actor->faction == AI_FACTION_ENEMY) {
        if (actor->avoid_friendlies == 0) {
            for (i = 0; i < count; i++) {
                if (res.hits[i] == actor->actor_id) {
                    if (i + 1 == count) {
                        return 1;
                    }
                } else {
                    AiLineOfFireObj *obj = actor_get_entry(res.hits[i]);
                    s32 team = (F5_PTR_GET(obj->actor, AiLineOfFireActor) != NULL) ? F5_PTR_GET(obj->actor, AiLineOfFireActor)->faction : (3 - ((obj->flags & ACTOR_ENTRY_FACTION_MASK) >> ACTOR_ENTRY_FACTION_SHIFT));
                    if (team != 1) {
                        return 1;
                    }
                    break;
                }
            }
        } else {
            for (i = 0; i < count; i++) {
                if (res.hits[i] == actor->actor_id) {
                    if (i + 1 == count) {
                        return 1;
                    }
                } else {
                    AiLineOfFireObj *obj = actor_get_entry(res.hits[i]);
                    s32 team = (F5_PTR_GET(obj->actor, AiLineOfFireActor) != NULL) ? F5_PTR_GET(obj->actor, AiLineOfFireActor)->faction : (3 - ((obj->flags & ACTOR_ENTRY_FACTION_MASK) >> ACTOR_ENTRY_FACTION_SHIFT));
                    if (team == 0) {
                        return 1;
                    }
                    break;
                }
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            if (res.hits[i] == actor->actor_id) {
                if (i + 1 == count) {
                    return 1;
                }
            } else {
                AiLineOfFireObj *obj = actor_get_entry(res.hits[i]);
                s32 team = (F5_PTR_GET(obj->actor, AiLineOfFireActor) != NULL) ? F5_PTR_GET(obj->actor, AiLineOfFireActor)->faction : (3 - ((obj->flags & ACTOR_ENTRY_FACTION_MASK) >> ACTOR_ENTRY_FACTION_SHIFT));
                if (team == 1) {
                    return 1;
                }
                break;
            }
        }
    }
    return 0;
}

static inline TargetState *get_target(u32 handle, TargetState *buf, Vec3f *offset_dir) {

    HandleObj *h;

    if (handle == INVALID_IDX_U16) {
        return NULL;
    }
    h = actor_get_entry(handle);
    if (h == NULL || F5_PTR_GET(h->pose, TargetState) == NULL) {
        return NULL;
    }
    if (F5_PTR_GET(h->model_inst, void) != NULL) {
        AiLeadSphere *sp;
        f32 r2;
        c_memcpy(buf, F5_PTR_GET(h->pose, TargetState), 0x30);
        sp = hob_inst_get_bounds(F5_PTR_GET(h->model_inst, void));
        buf->pos = sp->pos;
        r2 = sp->r2;
        if (offset_dir != NULL) {
            f32 r = sqrtf(r2);
            buf->pos.x += offset_dir->x * r;
            buf->pos.y += offset_dir->y * r;
            buf->pos.z += offset_dir->z * r;
        }
        return buf;
    }
    return F5_PTR_GET(h->pose, TargetState);
}

s32 ai_compute_lead_aim_dir(AiShooterActor *actor, Vec3f *origin, Vec3f *out_dir, f32 proj_speed, Vec3f *offset_dir) {

    TargetState buf;
    Vec3f lead_vec;
    TargetState *tgt;
    f32 dist;
    f32 t;

    tgt = get_target(actor->target_id, &buf, offset_dir);
    if (tgt == NULL) {
        *out_dir = actor->fwd;
        return 0;
    }

    lead_vec.x = tgt->pos.x - origin->x;
    lead_vec.y = tgt->pos.y - origin->y;
    lead_vec.z = tgt->pos.z - origin->z;
    dist = vec3_length(&lead_vec);
    t = dist;
    if (proj_speed > 0.0f) {
        t /= proj_speed;
    } else {
        t = 0.0f;
    }
    lead_vec.x = tgt->pos.x + tgt->vel.x * t;
    lead_vec.y = tgt->pos.y + tgt->vel.y * t;
    lead_vec.z = tgt->pos.z + tgt->vel.z * t;
    out_dir->x = lead_vec.x - origin->x;
    out_dir->y = lead_vec.y - origin->y;
    out_dir->z = lead_vec.z - origin->z;
    vec3_normalize(out_dir);
    return 1;
}

s32 ai_aim_weapon_at_target(AiAimActor *actor, AiAimPose *pose, f32 max_angle, f32 jitter_scale, f32 proj_speed) {

    VecBuf aim_dir;
    VecBuf aim_vec;
    VecBuf rot_quat;
    VecBuf target_pose_buf;
    VecBuf lead_pos;
    VecBuf to_target;
    VecBuf bounds_center;
    AiAimPose *tgt;

    tgt = ai_get_target_pose(actor, &target_pose_buf);
    if (tgt == NULL) {
        return 0;
    }

    {
        f32 dist;
        f32 leadTime;
        f32 angle;

        to_target.v.x = tgt->pos.x - pose->pos.x;
        to_target.v.y = tgt->pos.y - pose->pos.y;
        to_target.v.z = tgt->pos.z - pose->pos.z;
        dist = vec3_length(&to_target.v);
        if (proj_speed > 0.0f) {
            leadTime = (dist / proj_speed) * 0.75f;
        } else {
            leadTime = 0.0f;
        }

        lead_pos.v.x = tgt->pos.x + tgt->vel.x * leadTime;
        lead_pos.v.y = tgt->pos.y + tgt->vel.y * leadTime;
        lead_pos.v.z = tgt->pos.z + tgt->vel.z * leadTime;

        aim_dir.v.x = lead_pos.v.x - pose->pos.x;
        aim_dir.v.y = lead_pos.v.y - pose->pos.y;
        aim_dir.v.z = lead_pos.v.z - pose->pos.z;
        vec3_normalize(&aim_dir.v);

        angle = math_acos_via_asin_complement(three_component_dot_product(&pose->fwd, &aim_dir.v)) * RAD2DEG_F;
        if (max_angle < 0.0f) {
            max_angle = -max_angle;
            if (angle > max_angle) {
                angle = max_angle;
            }
        } else {
            if (angle > max_angle) {
                return 3;
            }
        }

        if (jitter_scale > 0.0f) {
            aim_vec.v.x = 0.5f - (f32)fx_rand_int() * FX_INV_32768;
            aim_vec.v.y = -1.0f;
            aim_vec.v.z = 0.5f - (f32)fx_rand_int() * FX_INV_32768;
            angle = jitter_scale / vec3_length(&aim_vec.v);
            aim_vec.v.x *= angle;
            aim_vec.v.y *= angle;
            aim_vec.v.z *= angle;
            if (actor->targetId >= 0) {
                AiAimEntity *obj = actor_get_entry(actor->targetId);
                if (obj != NULL && obj->model_inst != 0) {
                    AiAimSphere *sph = hob_inst_get_bounds(F5_PTR_GET(obj->model_inst, void));
                    f32 r;
                    bounds_center.v = sph->center;
                    r = sqrtf(sph->radiusSq);
                    lead_pos.v.x += aim_vec.v.x * r;
                    lead_pos.v.y += aim_vec.v.y * r;
                    lead_pos.v.z += aim_vec.v.z * r;
                }
            }
            aim_dir.v.x = lead_pos.v.x - pose->pos.x;
            aim_dir.v.y = lead_pos.v.y - pose->pos.y;
            aim_dir.v.z = lead_pos.v.z - pose->pos.z;
            vec3_normalize(&aim_dir.v);
            angle = math_acos_via_asin_complement(three_component_dot_product(&pose->fwd, &aim_dir.v)) * RAD2DEG_F;
            if (angle > max_angle) {
                angle = max_angle;
            }
        }

        vec3_cross(&aim_vec.v, &pose->fwd, &aim_dir.v);
        vec3_normalize(&aim_vec.v);
        drive_trig_pair_step(&rot_quat, &aim_vec.v, angle);
        quat_rotate_vector(&rot_quat, &pose->fwd, &pose->fwd);
        quat_rotate_vector(&rot_quat, &pose->up, &pose->up);
        return 1;
    }
}

s32 ai_get_hp(AiTargetingActorView *actor) {
    if (actor->flags & 1) {
        return actor->hp;
    }
    return F5_PTR_GET(actor->sub, AiHealthSubView)->hp;
}

s32 ai_sub_hp(AiTargetingActorView *actor, s32 amount) {
    if (actor->flags & 1) {
        return actor->hp -= amount;
    }
    return F5_PTR_GET(actor->sub, AiHealthSubView)->hp -= amount;
}

s32 ai_get_damage_taken(AiTargetingActorView *actor)
{
        extern s32 level_obj_get_max_health();

    if (!(actor->flags & 1))
    {
        return level_obj_get_max_health(F5_PTR_GET(actor->sub, AiHealthSubView)) - F5_PTR_GET(actor->sub, AiHealthSubView)->hp;
    }
    if (actor)
    {
        return level_obj_get_max_health(F5_PTR_GET(actor->sub, AiHealthSubView)) - actor->hp;
    }
    else
    {
        return level_obj_get_max_health(F5_PTR_GET(actor->sub, AiHealthSubView)) - actor->hp;
    }
}

f32 ai_get_hp_percent(AiTargetingActorView *actor) {
    extern s32 level_obj_get_max_health(void *);

    if (actor->flags & 1) {
        return ((f32)actor->hp * 100.0f) / (f32)level_obj_get_max_health(F5_PTR_GET(actor->sub, AiHealthSubView));
    } else {
        return ((f32)F5_PTR_GET(actor->sub, AiHealthSubView)->hp * 100.0f) / (f32)level_obj_get_max_health(F5_PTR_GET(actor->sub, AiHealthSubView));
    }
}

s32 ai_apply_damage(AiTargetingActorView *ai_state, AiDamageEventView *hit) {
    s32 hp;
    u16 dmg = hit->damage;

    if (ai_state->flags & 1) {
        ai_state->hp -= dmg;
        hp = ai_state->hp;
    } else {
        AiHealthSubView *sub = F5_PTR_GET(ai_state->sub, AiHealthSubView);
        sub->hp -= dmg;
        hp = sub->hp;
    }
    if (hp <= 0) {
        s32 target;
        actor_ai_on_death(ai_state);
        target = g_player_actor_id;
        if (hit->target_id == target && ai_get_faction(ai_state) == AI_FACTION_ENEMY) {
            g_mission_outcome.kills++;
        }
        return 1;
    }
    if ((ai_state->flags & AI_STATE_FLAG_ALERTABLE) && ai_state->alert_state != 0) {
        if (ai_state->evade == 1) {
            ai_path_trigger_evade(ai_state, hit);
            return 0;
        }
    }
    if (ai_state->alert_state == 2) {
        ai_state->alert_state = 3;
        return 0;
    }
    return 0;
}

s32 pose_point_in_xz_cone(AiPose *pose, f32 max_dist, f32 min_cos, Vec3f *point) {

    Vec3f diff;
    Vec3f *fwd;
    f32 distXZSq;
    f32 dist;
    f32 cosAng;
    f32 d;
    f32 l1;

    diff.x = point->x - pose->pos.x;
    diff.y = point->y - pose->pos.y;
    diff.z = point->z - pose->pos.z;
    dist = vec3_length(&diff);
    distXZSq = (diff.x * diff.x) + (diff.z * diff.z);
    if ((max_dist * max_dist) < distXZSq) {
        return 0;
    }
    if (dist < 0.001f) {
        return 1;
    }
    fwd = &pose->fwd;
    d = three_component_dot_product(fwd, &diff);
    l1 = vec3_length(fwd);
    cosAng = d / (l1 * vec3_length(&diff));
    if (distXZSq < 1.0f && cosAng >= 0.0f) {
        return 1;
    }
    if (cosAng < min_cos) {
        return 0;
    }
    return 1;
}

s32 ray_point_in_cone(ConeRay3D *ray3, f32 max_dist, f32 min_cos, Vec3f *point, f32 *out_dist) {

    Vec3f diff;
    f32 len;
    f32 dot;
    f32 cos_a;

    diff.x = point->x - ray3->pos.x;
    diff.y = point->y - ray3->pos.y;
    diff.z = point->z - ray3->pos.z;
    len = vec3_length(&diff);
    if (len > max_dist) {
        return 0;
    }
    if (len < 0.001f) {
        return 0;
    }
    dot = three_component_dot_product(&ray3->dir, &diff);
    cos_a = dot / (vec3_length(&ray3->dir) * len);
    if (cos_a < min_cos) {
        return 0;
    }
    *out_dist = len;
    return 1;
}

s32 ray_point_in_xz_cone_axis(ConeRayXZ *ray, f32 max_dist, f32 min_cos, Vec3f *point, s32 unused_arg, Vec3f *out_axis) {

    Vec3f diff;
    Vec3f axis;
    f32 dot;
    f32 len0;
    f32 cos_a;

    diff.x = point->x - ray->pos.x;
    diff.z = point->z - ray->pos.z;
    diff.y = point->y - ray->pos.y;
    if (diff.x * diff.x + diff.z * diff.z > max_dist * max_dist) {
        return 0;
    }
    vec3_normalize(&diff);
    dot = three_component_dot_product(&ray->dir, &diff);
    len0 = vec3_length(&ray->dir);
    cos_a = dot / (len0 * vec3_length(&diff));
    if (cos_a < min_cos) {
        return 0;
    }
    math_acos_via_asin_complement(cos_a);
    vec3_cross(&axis, &ray->dir, &diff);
    if (vec3_length(&axis) != 0.0f) {
        vec3_normalize(&axis);
    }
    *out_axis = axis;
    return 1;
}

f32 pose_angle_and_axis_to_point(AiPose *pose, Vec3f *point, Vec3f *out_axis) {

    Vec3f diff;
    Vec3f axis;
    Vec3f *fwd;
    f32 d;
    f32 l1;
    f32 ang;

    fwd = &pose->fwd;
    diff.x = point->x - pose->pos.x;
    diff.y = point->y - pose->pos.y;
    diff.z = point->z - pose->pos.z;
    d = three_component_dot_product(fwd, &diff);
    l1 = vec3_length(fwd);
    ang = math_acos_via_asin_complement(d / (l1 * vec3_length(&diff))) * RAD2DEG_F;
    vec3_cross(&axis, fwd, &diff);
    if (vec3_length(&axis) != 0.0f) {
        vec3_normalize(&axis);
    }
    *out_axis = axis;
    return ang;
}

f32 pose_angle_axis_dist_to_point(AiPose *pose, Vec3f *point, Vec3f *out_axis, f32 *out_dist) {

    Vec3f diff;
    Vec3f axis;
    Vec3f *fwd;
    f32 d;
    f32 l1;
    f32 ang;

    diff.x = point->x - pose->pos.x;
    diff.y = point->y - pose->pos.y;
    diff.z = point->z - pose->pos.z;
    *out_dist = vec3_length(&diff);
    fwd = &pose->fwd;
    d = three_component_dot_product(fwd, &diff);
    l1 = vec3_length(fwd);
    ang = math_acos_via_asin_complement(d / (l1 * vec3_length(&diff))) * RAD2DEG_F;
    vec3_cross(&axis, fwd, &diff);
    if (vec3_length(&axis) != 0.0f) {
        vec3_normalize(&axis);
    }
    *out_axis = axis;
    return ang;
}

s32 spatial_find_nearby_same_class(s32 *out_ids, s32 max_results, NearbyEntityEntry *actor, f32 radius, s32 list_handle) {

    s32 iter;
    f32 x;
    f32 z;
    f32 radSq;
    s32 cur;
    s32 count;
    Vec3f *selfPos;

    selfPos = F5_PTR_GET(actor->pose, Vec3f);
    F5_PTR_POSTINC(actor->pose, Vec3f);
    F5_PTR_POSTDEC(actor->pose, Vec3f);
    if (selfPos == NULL) {
        return 0;
    }
    x = selfPos->x;
    z = selfPos->z;
    radSq = radius * radius;
    cur = actor_list_iter_begin(list_handle, &iter);
    count = 0;
    if (cur != INVALID_IDX_U16) {
        do {
            NearbyEntityEntry *obj = actor_get_entry(cur);
            if (obj != NULL && obj->class_id == actor->class_id && obj != actor) {
                Vec3f *pos = actor_get_pose(cur);
                if (pos != NULL) {
                    f32 dx = x - pos->x;
                    f32 dz = z - pos->z;
                    if (!(dx * dx + dz * dz > radSq)) {
                        out_ids[count] = cur;
                        count++;
                        if (count >= max_results) {
                            break;
                        }
                    }
                }
            }
            cur = actor_list_iter_next(&iter);
        } while (cur != INVALID_IDX_U16);
    }
    return count;
}

void ai_set_faction(AiTargetingActorView *actor, s32 faction) {

    s32 clamped_faction;
    AiEntityFlags *actor_entry;

    clamped_faction = faction;
    if (clamped_faction >= 4) {
        clamped_faction = 3;
    }
    actor->faction = clamped_faction;
    actor_entry = actor_get_entry(actor->actor_id);
    actor_entry->flags = (u16)((actor_entry->flags & ACTOR_ENTRY_FACTION_CLEAR) | ((3 - clamped_faction) << ACTOR_ENTRY_FACTION_SHIFT));
}

void actor_entry_set_faction(AiEntityFlags *actor, s32 faction) {
    s32 clamped_faction;

    clamped_faction = faction;
    if (clamped_faction >= 4) {
        clamped_faction = 3;
    }
    actor->flags = (u16)((actor->flags & ACTOR_ENTRY_FACTION_CLEAR) | ((3 - clamped_faction) << ACTOR_ENTRY_FACTION_SHIFT));
}

s16 ai_get_faction(AiTargetingActorView *actor) {
    return actor->faction;
}

void ai_target_cone_init(AiTargetingActorView *actor, f32 cone_deg, f32 max_dist, f32 alt_cone_deg, f32 alt_max_dist) {
    f32 initial_timer;

    actor->target_sys.minCos = __cosf(cone_deg * DEG2RAD_F);
    actor->target_sys.maxDist = max_dist;
    actor->target_sys.altMinCos = __cosf(alt_cone_deg * DEG2RAD_F);
    actor->target_sys.altMaxDist = alt_max_dist;
    initial_timer = (f32)(s16)(fx_rand_int() % 30) * 0.033333335f;
    actor->target_sys.isAllyMode = 0;
    actor->target_sys.playerTargetToggle = 0;
    actor->target_sys.enabled = 1;
    actor->target_sys.timer = initial_timer;
}

void ai_weapon_init_from_script(AiTargetingActorView *actor, s32 fire_cb, s32 slot_idx, f32 proj_speed, f32 max_range, f32 spread_deg) {
    AiScriptWeaponDef *def;
    f32 max_dist;
    f32 alt_cone_deg;
    f32 alt_max_dist;
    s32 rnd;
    s32 has_forced;

    def = level_obj_get_extra_data(F5_PTR_GET(actor->sub, AiHealthSubView));
    if (def != NULL && def->burst_count > 0) {
        max_dist = def->max_dist;
        alt_cone_deg = def->alt_cone_deg;
        alt_max_dist = def->alt_max_dist;
        actor->target_sys.minCos = __cosf(def->cone_deg * DEG2RAD_F);
        actor->target_sys.maxDist = max_dist;
        actor->target_sys.altMinCos = __cosf(alt_cone_deg * DEG2RAD_F);
        actor->target_sys.altMaxDist = alt_max_dist;
        rnd = fx_rand_int();
        actor->target_sys.enabled = 1;
        actor->target_sys.isAllyMode = 0;
        actor->target_sys.playerTargetToggle = 0;
        actor->target_sys.timer = (f32)(s16)(rnd % 30) * 0.033333335f;
        has_forced = (def->forced_target_word != 0) && ((def->forced_target_word & INVALID_IDX_U16) != INVALID_IDX_U16);
        if (has_forced != 0) {
            actor->target_sys.forcedTarget = ((AiScriptWeaponHighView *)def)->flags;
        }
        ai_weapon_slot_init((slot_idx == 0) ? &actor->weapon_slots[0] : &actor->weapon_slots[1], def->burst_period, def->cooldown_time, (f32)def->burst_count, def->fire_jitter, fire_cb, proj_speed, max_range, spread_deg);
    }
}

void ai_set_forced_target(AiTargetingActorView *actor, s32 target_id, s32 slot_idx) {
    ai_clear_target(actor);
    if (target_id < 0) {
        actor->target_sys.enabled = 0;
        return;
    }
    if (slot_idx == 0) {
        actor->target_sys.forcedTarget = target_id;
    } else {
        actor->target_sys.forcedTargetB = target_id;
    }
}

s32 ai_has_valid_target(AiLockCheckActor *actor) {

    AiLockCheckSub *sub = &actor->target_sys;

    if (sub->enabled != 0) {
        if (sub->has_target != 0) {
            s32 invalid = INVALID_IDX_U16;
            if (sub->target_id != invalid) {
                if (sub->target_id < 0) {
                    AiStaticTargetHp *p = static_obj_get_def_by_id(sub->target_id);
                    if (p != NULL && p->hp > 0) {
                        goto target_valid;
                    }
                } else {
                    AiEntityFlagRef *p = actor_get_entry(sub->target_id);
                    if (p != NULL && !(p->flags & ACTOR_ENTRY_FLAG_DEAD)) {
                        goto target_valid;
                    }
                }
                if (sub->has_target == 1 && sub->target_id != invalid) {
                    sub->target_id = invalid;
                    sub->has_target = 0;
                }
            }
        }
    }
    return 0;
target_valid:
    return 1;
}

s32 ai_get_target_id(AiTargetingActorView *actor) {
    return actor->target_sys.target;
}

void ai_clear_target(AiTargetingActorView *actor) {
    AiTargetSys *target_sys;

    target_sys = &actor->target_sys;
    if ((target_sys->hasTarget == 1) && (target_sys->target != INVALID_IDX_U16)) {
        target_sys->target = INVALID_IDX_U16;
        target_sys->hasTarget = 0;
    }
}

void actor_entry_mark_dead(AiEntityFlags *actor) {
    actor->flags |= ACTOR_ENTRY_FLAG_DEAD;
}

void actor_entry_clear_dead(AiEntityFlags *actor) {
    actor->flags &= ~ACTOR_ENTRY_FLAG_DEAD;
}

void ai_weapon_slot_init(AiWeaponSlotCfg *weapon, f32 burst_period, f32 cooldown_time, f32 burst_count, f32 fire_jitter, s32 fire_cb, f32 proj_speed, f32 max_range, f32 spread_deg) {
    weapon->burst_period = burst_period;
    weapon->cooldown_time = cooldown_time;
    weapon->burst_count = (s32)burst_count;
    if (weapon->burst_count == 0) {
        weapon->burst_count++;
    }
    weapon->fire_jitter = fire_jitter;
    weapon->fire_cb = fire_cb;
    weapon->fire_timer = 0;
    weapon->burst_shot_idx = 0;
    weapon->sub_delay_timer = 0;
    weapon->sub_shot_idx = 0;
    weapon->burst_active = 1;
    weapon->max_range = (s32)max_range;
    weapon->proj_speed = (s32)proj_speed;
    weapon->rate_scale = 1.0f;
    if (spread_deg > 45.0f) {
        spread_deg = 45.0f;
    }
    weapon->hit_flag = 0;
    weapon->lof_dist = 0;
    weapon->spread_byte = (s32)(spread_deg * (127.0f / 45.0f));
}

void ai_set_weapon_slot(AiTargetingActorView *actor, f32 burst_period, f32 cooldown_time, f32 burst_count, f32 fire_jitter, s32 fire_cb, s32 slot_idx, f32 proj_speed, f32 max_range, f32 spread_deg) {
    AiWeaponSlotCfg *slot = (slot_idx == 0) ? &actor->weapon_slots[0] : &actor->weapon_slots[1];
    f32 clamped_spread = spread_deg;

    slot->burst_period = burst_period;
    slot->cooldown_time = cooldown_time;
    slot->burst_count = (s32)burst_count;
    if (slot->burst_count == 0) {
        slot->burst_count++;
    }
    slot->fire_jitter = fire_jitter;
    slot->fire_cb = fire_cb;
    slot->fire_timer = 0;
    slot->burst_shot_idx = 0;
    slot->sub_delay_timer = 0;
    slot->sub_shot_idx = 0;
    slot->burst_active = 1;
    slot->max_range = (s32)max_range;
    slot->proj_speed = (s32)proj_speed;
    slot->rate_scale = 1.0f;
    if (clamped_spread > 45.0f) {
        clamped_spread = 45.0f;
    }
    slot->hit_flag = 0;
    slot->lof_dist = 0;
    slot->spread_byte = (s32)(clamped_spread * (127.0f / 45.0f));
}

void ai_update_weapon(AiTargetingActorView *actor, f32 dt, f32 rate_scale, s32 slot_idx) {
    ai_weapon_burst_update(actor, (slot_idx == 0) ? (AiWeaponBurst *)&actor->weapon_slots[0] : (AiWeaponBurst *)&actor->weapon_slots[1], dt, rate_scale);
}

#ifdef PC_PORT
/* PC_PORT: Callers (e.g. actor_turret.c) read the projectile actor ID returned
 * by weapon_fire_projectile(). On N64 MIPS, a void wrapper still leaves $v0
 * intact from the jal; on x86-64, a void function has no return value guarantee. */
s32 ai_fire_projectile(AiTargetingActorView *actor, s32 weapon_type, s32 pose_ptr, s32 damage_val, s32 unused_arg, f32 proj_speed) {
    return weapon_fire_projectile(weapon_type, actor->actor_id, pose_ptr, damage_val, 0, proj_speed, 1.0f);
}
#else
void ai_fire_projectile(AiTargetingActorView *actor, s32 weapon_type, s32 pose_ptr, s32 damage_val, s32 unused_arg, f32 proj_speed) {
    weapon_fire_projectile(weapon_type, actor->actor_id, pose_ptr, damage_val, 0, proj_speed, 1.0f);
}
#endif

void ai_weapon_slot_set_sub_delay(AiWeaponSlotCfg *weapon, f32 delay) {
    if (weapon->fire_cb != 0 && weapon->burst_active != 0) {
        weapon->sub_delay_timer = delay;
    }
}

void ai_set_weapon_sub_delay(AiTargetingActorView *actor, f32 delay, s32 slot_idx) {
    AiWeaponSlotCfg *slot = (slot_idx == 0) ? &actor->weapon_slots[0] : &actor->weapon_slots[1];
    if (slot->fire_cb != 0 && slot->burst_active != 0) {
        slot->sub_delay_timer = delay;
    }
}

f32 ai_get_weapon_rate_scale(AiTargetingActorView *actor) {
    return actor->weapon_slots[0].rate_scale;
}

s32 ai_set_weapon_rate_scale(AiTargetingActorView *actor, f32 scale) {
    actor->weapon_slots[0].rate_scale = scale;
    return 1;
}

void ai_apply_aim_spread(AiTargetingActorView *actor, SpreadPose *pose, u8 reuse_jitter) {

    SpreadVec3 cross;
    SpreadQuat combined_q;
    SpreadQuat pitch_q;
    SpreadQuat yaw_q;
    SpreadVec3 *up_vec;
    SpreadVec3 *fwd_vec;
    f32 amp;

    if (actor->weapon_slots[0].spread_byte != 0) {
        up_vec = &pose->up;
        fwd_vec = &pose->fwd;
        vec3_cross(&cross, up_vec, fwd_vec);
        if (!reuse_jitter) {
            amp = (f32)actor->weapon_slots[0].spread_byte * 0.35433072f;
            g_ai_aim_jitter_pitch = 2.0f * (fx_rand_float() - 0.5f) * amp;
            g_ai_aim_jitter_yaw = 2.0f * (fx_rand_float() - 0.5f) * amp;
        }
        quat_from_unit_axis_angle(&pitch_q, &cross, g_ai_aim_jitter_pitch);
        quat_from_unit_axis_angle(&yaw_q, up_vec, g_ai_aim_jitter_yaw);
        quat_multiply(&yaw_q, &pitch_q, &combined_q);
        quat_rotate_vector(&combined_q, fwd_vec, fwd_vec);
        quat_rotate_vector(&combined_q, up_vec, up_vec);
    }
}

s16 actor_get_faction(s32 actor_id) {

    AiActorEntryView *actor_entry;
    AiTargetingActorView *ai_ctx;

#ifdef PC_PORT
    /* PC_PORT: Original MIPS omitted actor_id because $a0 still held it across the tail/call
     * boundary; x86-64 ABI requires explicitly passing actor_id (and guarding NULL on stale ID). */
    actor_entry = actor_get_entry(actor_id);
    if (actor_entry == NULL) {
        return 0;
    }
#else
    actor_entry = actor_get_entry();
#endif
    ai_ctx = F5_PTR_GET(actor_entry->ai_ctx, AiTargetingActorView);
    if (ai_ctx != NULL) {
        return ai_ctx->faction;
    }
    return 3 - ((u32)(actor_entry->flags & ACTOR_ENTRY_FACTION_MASK) >> ACTOR_ENTRY_FACTION_SHIFT);
}

void ai_check_line_of_fire_offset(AiLineOfFireActor *actor, void *pose_src, f32 forward_offset, u32 slot_sel, f32 *out_dist) {

    AiOffsetPose ray_pose;

    c_memcpy(&ray_pose, pose_src, 0x30);
    ray_pose.x += ray_pose.vx * forward_offset;
    ray_pose.y += ray_pose.vy * forward_offset;
    ray_pose.z += ray_pose.vz * forward_offset;
    ai_check_line_of_fire(actor, &ray_pose, slot_sel, out_dist);
}

void ai_predict_target_pos(LeadVec3 *origin, LeadTargetState *target_state, f32 proj_speed, LeadVec3 *out_pos) {

    LeadVec3 diff;
    f32 dist;
    f32 t;

    diff.x = target_state->pos.x - origin->x;
    diff.y = target_state->pos.y - origin->y;
    diff.z = target_state->pos.z - origin->z;
    dist = vec3_length(&diff);
    if (proj_speed > 0.0f) {
        t = (dist / proj_speed) * 0.75f;
    } else {
        t = 0.0f;
    }
    out_pos->x = target_state->pos.x + (target_state->vel.x * t);
    out_pos->y = target_state->pos.y + (target_state->vel.y * t);
    out_pos->z = target_state->pos.z + (target_state->vel.z * t);
}

void ai_targeting_nop(void) {
}

s32 ai_difficulty_to_index(s32 difficulty) {
    switch (difficulty) {
    case AI_DIFFICULTY_NORMAL:
        return 0;
    case AI_DIFFICULTY_HARD:
        return 1;
    default:
        return 0;
    }
}

AiTargetOffsetPose *ai_get_target_pose_offset(AiTargetOffsetActor *actor, AiTargetOffsetPose *pose, Vec3f *offset_dir) {

    AiTargetOffsetEntity *obj;
    AiTargetOffsetPose *out;

    if (actor->target_id == INVALID_IDX_U16) {
        return NULL;
    }
    obj = actor_get_entry(actor->target_id);
    if (obj == NULL) {
        return NULL;
    }
    out = F5_PTR_GET(obj->pose, AiTargetOffsetPose);
    if (out == NULL) {
        return NULL;
    }
    if (pose != NULL && F5_PTR_GET(obj->model_inst, void) != NULL) {
        AiTargetOffsetSphere *sph;
        f32 radSq;

        c_memcpy(pose, out, 0x30);
        sph = hob_inst_get_bounds(F5_PTR_GET(obj->model_inst, void));
        pose->pos = sph->pos;
        radSq = sph->radius_sq;
        if (offset_dir != NULL) {
            f32 r = sqrtf(radSq);
            pose->pos.x += offset_dir->x * r;
            pose->pos.y += offset_dir->y * r;
            pose->pos.z += offset_dir->z * r;
        }
        return pose;
    }
    return out;
}

void ai_offset_pos_by_actor_radius(Vec3f *pos, s32 actor_id, Vec3f *offset_dir) {

    AiRadiusEntity *obj;
    AiRadiusSphere *sph;
    Vec3f bounds_pos;
    Vec3f *p;
    f32 r;

    if (actor_id < 0) {
        return;
    }
    obj = actor_get_entry(actor_id);
    if (obj == NULL) {
        return;
    }
    if (F5_PTR_GET(obj->model_inst, void) == NULL) {
        return;
    }
    p = &bounds_pos;
    sph = hob_inst_get_bounds(F5_PTR_GET(obj->model_inst, void));
    *p = sph->pos;
    r = sqrtf(sph->radius_sq);
    pos->x += offset_dir->x * r;
    pos->y += offset_dir->y * r;
    pos->z += offset_dir->z * r;
}

f32 ai_get_dist_to_target(AiDistActor *actor) {
    u8 unused_buf[128];
    void *res;

    (void)unused_buf;
    if (0) {
        ai_get_dist_to_target_unused(0, 0, 0, 0, 0);
    }
    res = ai_get_target_pose(actor, NULL);
    if (res == NULL) {
        return 0.0f;
    }
    return actor_mine_calc_yaw_to_target(&actor->pos_start, res);
}

void ai_set_alert_state(AiTargetingActorView *actor, s32 alert_state) {
    AiTargetSys *target_sys;

    if ((actor->alert_state != alert_state) && (alert_state >= 0) && (alert_state < 5)) {
        actor->alert_state = (u8)alert_state;
        if ((u32)(alert_state & AI_ALERT_STATE_MASK) < 3U) {
            target_sys = &actor->target_sys;
            if ((target_sys->hasTarget == 1) && (target_sys->target != INVALID_IDX_U16)) {
                target_sys->target = INVALID_IDX_U16;
                target_sys->hasTarget = 0U;
            }
        }
    }
}
