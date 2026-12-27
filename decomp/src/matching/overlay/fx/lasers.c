/* Merged Pure-C TU: overlay/fx/lasers (9 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"

#define LASER_WPN_TYPE_MASK       0x1F
#define LASER_RAY_MASK_U16        0xFFFF
#define LASER_POOL_COUNT          0x20
#define LASER_POOL_HALF           0x10
#define LASER_SLOT_NODE_FLAGS     0x100188
#define LASER_SLOT_MAT_FLAGS      0x11
#define LASER_QUAD_HDR            0x0A0C9005
#define LASER_QUAD_FLAGS          0x8E
#define LASER_QUAD_UV_MAX         0x1000

typedef enum LaserFlagBits {
    LASER_FLAG_POOL1       = 0x01,
    LASER_FLAG_HIT_WORLD   = 0x20,
    LASER_FLAG_HIT_TERRAIN = 0x40,
    LASER_FLAG_HIT_STATIC  = 0x80,
    LASER_FLAG_HIT_ANY     = 0xE0
} LaserFlagBits;

typedef enum LaserRayQueryFlags {
    LASER_RAY_QUERY_INDOOR  = 0x0020,
    LASER_RAY_QUERY_DYNAMIC = 0x009F,
    LASER_RAY_QUERY_IMPACT  = 0x045F,
    LASER_RAY_QUERY_PREDICT = 0x047F,
    LASER_RAY_QUERY_SPAWN   = 0x04FF
} LaserRayQueryFlags;

#define LASER_SLOT_FLAG_ALPHA_FADE 0x01
#define LASER_FLYBY_SLOT0_BIT      0x01
#define LASER_FLYBY_SLOT1_BIT      0x02

typedef struct {
    u8 pad0[0x2180];
    u8 pool0[0x10];
    u8 head0;
    u8 tail0;
    u8 pool1[0x10];
    u8 head1;
    u8 tail1;
} LaserPoolAllocView;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} LaserVec3Pad;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    u8 pad18[0x18];
    f32 cur_len;
    f32 max_len;
    f32 width;
    f32 speed;
    f32 life;
    u8 pad44[8];
    u16 slot_idx;
    u16 sector_id;
    s16 alpha_fade;
    u8 flags;
} LaserMeshProj;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(Vec3f) cam_pos;
    u8 pad8[0xC];
    F5_PTR_CELL(void) list_head;
} LaserMeshDrawCtx;
typedef struct LaserMeshSlot {
    F5_PTR_CELL(struct LaserMeshSlot) next;
    u8 pad4[0x10];
    u8 mtx[0x3C];
    u32 flags;
    u8 pad54[7];
    u8 alpha;
    u8 pad5C[0x8C];
    Vec3s verts[6];
} LaserMeshSlot;
typedef struct {
    LaserMeshSlot slots[32]; /* 32 * 0x10C = 0x2180 */
    u8 pad2180[0x24];
    F5_PTR_CELL(LaserMeshProj) ptrs[32]; /* 0x21A4..0x2224 */
    u8 count;             /* 0x2224 */
} LaserMeshPool;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} LaserPoseState;
typedef struct {
    LaserPoseState state;
    u8 pad30[0x14];
    s32 owner_id;
    s32 damage;
    u16 slot_idx;
    u16 sector_id;
    u8 pad50[3];
    u8 wpn_type;
} LaserImpactProj;
typedef struct {
    u16 type;
    u16 pad2;
    Vec3f pos;
    Vec3f norm;
    u8 pad1C[0x10];
    u16 sector_id;
    u16 pad2E;
    F5_PTR_CELL(void) target_actor;
} LaserImpactHit;
typedef struct {
    u32 actor_id;
    s32 owner_id;
    u16 wpn_type;
    u16 damage;
    Vec3f vel;
    F5_PTR_CELL(LaserImpactHit) hit;
    s32 sfx_id;
} LaserDamageMsg;
typedef struct {
    u8 pad0[0xC];
    u8 padC_arg;
} LaserActorPoseHdr;
typedef struct {
    u8 pad0[0xE];
    u16 sector_id;
} LaserActorModelHdr;
typedef struct {
    u32 flags;
    F5_PTR_CELL(LaserImpactProj) proj;
    F5_PTR_CELL(LaserActorPoseHdr) pose_hdr;
    F5_PTR_CELL(LaserActorModelHdr) model_hdr;
    u32 flags10;
    u32 actor_id;
} LaserImpactActor;
typedef struct {
    u8 pad0[0x1B8];
    s32 ids[2];
} LaserPlayerIdsMgr;
typedef struct {
    u8 pad0[0xC];
    s32 shots_hit;
} LaserMissionOutcome;
typedef struct {
    f32 w;
    f32 x;
    f32 y;
    f32 z;
} Quat;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(Vec3f) pose;
    F5_PTR_CELL(void) model;
} LaserHomingTarget;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    u8 pad18[0x40];
    s32 target;
    Vec3f orig_fwd;
    f32 min_cos;
    f32 turn_rate;
} LaserHomingProj;
typedef struct {
    u8 pad0[0x44];
    u8 vol;
    u8 pad45[3];
} LaserFlybyEmitter;
typedef struct {
    u16 sfx_id;
    u8 vol;
    u8 pri;
    f32 min_dist;
    f32 max_dist;
} LaserFlybySfxCfg;
typedef struct {
    u8 pad0[0x2B8];
    LaserFlybySfxCfg sub;
} LaserWeaponSfxTable;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} LaserBoltPose;
typedef struct {
    LaserBoltPose state;
    f32 cur_len;
    f32 max_len;
    f32 width;
    f32 speed;
    f32 life;
    s32 owner_id;
    s32 damage;
    u16 slot_idx;
    u16 sector_id;
    s16 alpha_fade;
    u8 flags;
    u8 wpn_type;
    u16 hit_actor_id;
    u16 pad56;
    s32 target_id;
    Vec3f orig_fwd;
    f32 min_cos;
    f32 turn_rate;
    f32 dist_scale;
    u8 flyby_slot;
    u8 pad75[3];
} LaserBoltState;
typedef struct {
    u16 type;
    u16 hit_actor_id;
    Vec3f pos;
    Vec3f norm;
    f32 hit_t;
    u8 pad20[0xC];
    u16 sector_id;
    u16 pad2E;
    F5_PTR_CELL(void) target_actor;
} LaserBoltHit;
typedef struct {
    u8 pad0[0xE];
    u16 sector_id;
} LaserOwnerModel;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(Vec3f) pose;
    F5_PTR_CELL(LaserOwnerModel) model;
    s32 has_model;
} LaserOwnerEntry;
typedef struct {
    u32 flags;
    F5_PTR_CELL(LaserBoltState) proj;
    F5_PTR_CELL(LaserBoltPose) pose_ptr;
    F5_PTR_CELL(void) model;
    u32 flags10;
    s32 actor_id;
} LaserBoltActor;
typedef struct {
    f32 width;
    f32 height;
    f32 length;
    F5_PTR_CELL(LaserBoltPose) pose;
    f32 speed;
    s32 wpn_type;
    s32 owner_id;
    u16 extra;
    u16 damage;
} LaserBoltInitArg;
typedef struct {
    f32 dt;
    F5_PTR_CELL(Vec3f) camPos;
} LaserBoltUpdateArg;
typedef struct {
    s16 cmd;
    s16 pad2;
    s32 target_id;
    u8 pad8[8];
    f32 turn_rate;
    f32 max_angle_deg;
} LaserBoltAimArg;
typedef struct {
    u8 pad0[0x2C];
    s32 player_lasers;
    s32 enemy_lasers;
    u8 pad34[0x10];
    s32 shields;
} LaserEntityTypeLists;
typedef struct {
    u8 pad0[0x2180];
    s8 pool0[0x11];
    u8 tail0;
    s8 pool1[0x11];
    u8 tail1;
} LaserPoolFreeQueues;
typedef struct {
    u8 pad0[0x44];
    u8 vol;
    u8 pad45[3];
} LaserEmitterSlot;
typedef struct {
    u32 flags;
    u32 hdr;
    u32 tex_id;
    u16 vtx0;
    u16 vtx1;
    u16 vtx2;
    u16 vtx3;
    u16 uv[8];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} LaserQuadPoly;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(u8 *) mtx_ptr_ptr;
    F5_PTR_CELL(u8) mtx_ptr;
    u8 pad14[0x30];
    u8 mtx_hdr[8];
    s32 node_flags;
    s32 mat_flags;
    u8 pad54[4];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad5C[8];
    F5_PTR_CELL(u8) sub_ptr;
    F5_PTR_CELL(u8) verts_ptr;
    u8 pad6C[0x1C];
    u8 sub_hdr[8];
    F5_PTR_CELL(LaserQuadPoly) polys;
    s32 poly_count;
    LaserQuadPoly q0;
    LaserQuadPoly q1;
    u8 verts_buf[0x24];
} LaserRenderSlot;
typedef struct {
    LaserRenderSlot slots[0x20];
    u8 pool0[0x10];
    u8 head0;
    u8 tail0;
    u8 pool1[0x10];
    u8 head1;
    u8 tail1;
    u8 pad21A4[0x80];
    u8 count;
    u8 pad2225[3];
} LaserPool;
typedef struct {
    u8 pad0[0x21A4];
    u32 items[0x20];
    u8 count;
} LaserPoolFlushView;
typedef struct {
    s32 pad0;
    s32 cam_pos;
    u8 pad8[0x240];
} LaserFlushDrawCtx;

extern s32 g_entity_list_shields;
extern u8 g_has_heightmap_terrain;
extern LaserMissionOutcome g_mission_outcome;
extern LaserPlayerIdsMgr g_player_craft_mgr;
extern u8 g_current_level_id;
extern s32 k_lasers_zero_buf;
extern LaserWeaponSfxTable k_weapon_sfx_table;
extern u8 g_laser_flyby_mask;
extern LaserEntityTypeLists g_entity_type_lists;
extern u8 g_is_indoor_sector_level;
extern s32 k_laser_zero_vel;
extern s32 g_player_actor_id;
extern u16 g_laser_texmat_ids[4];

extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern f32 vec3_normalize(Vec3f *);
extern s32 weapon_impact_fx_spawn(Vec3f *, void *, s32, u16, u32, LaserPoseState *);
extern void static_obj_apply_hit_from_coll(LaserDamageMsg *);
extern s32 actor_send_msg(void *, s32, LaserDamageMsg *);
extern void sound_play_3d_weapon_sfx(LaserImpactProj *, s32);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern f32 vec3_length(Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern void pose_rotate_by_quat(LaserHomingProj *, Quat *, s32);
extern f32 sound_level_dist_scale_get(void);
extern void sndAddEmitter(void *, s32, void *, f32, f32, s32, s32, s32, s32);
extern void mem_zero_dcache(void *, s32);
extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
extern f32 __cosf(f32);
extern f32 vec3_length_overlay(Vec3f *);
extern s32 hob_sphere_frustum_cull(void *, Vec3f *, f32);
extern void actor_list_add(s32, LaserBoltActor *);
extern void actor_destroy(s32);
extern s32 sndCheckEmitter(LaserEmitterSlot *);
extern void sndRemoveEmitter(LaserEmitterSlot *);
extern void sndUpdateEmitter(LaserEmitterSlot *, LaserBoltState *, void *, u8);
extern void tex_load_pack(const char *, const char *, u16 *, u32, s32);
extern void *heap_alloc(s32, s32);
extern u32 camera_get_active(s32);

extern F5_PTR_CELL(void) g_laser_pool;
extern s32 projectile_raycast_world_and_actors(u16, void *, f32, s32, s32, s32, void *, u16, void *);
extern void *actor_get_entry(u32);
extern Vec3f *hob_inst_get_bounds(void *);
extern u8 g_laser_flyby_emitters[];

s32 laser_slot_alloc(s32 use_pool1) {

    u8 idx;
    u8 val;

    if (use_pool1 != 0) {
        if (((LaserPoolAllocView *)F5_PTR_GET(g_laser_pool, void))->head1 == ((LaserPoolAllocView *)F5_PTR_GET(g_laser_pool, void))->tail1) {
            return -1;
        }
        idx = ((LaserPoolAllocView *)F5_PTR_GET(g_laser_pool, void))->head1;
        val = ((LaserPoolAllocView *)F5_PTR_GET(g_laser_pool, void))->pool1[idx];
        ((LaserPoolAllocView *)F5_PTR_GET(g_laser_pool, void))->head1 = (((LaserPoolAllocView *)F5_PTR_GET(g_laser_pool, void))->head1 + 1) % 16;
    } else {
        if (((LaserPoolAllocView *)F5_PTR_GET(g_laser_pool, void))->head0 == ((LaserPoolAllocView *)F5_PTR_GET(g_laser_pool, void))->tail0) {
            return -1;
        }
        idx = ((LaserPoolAllocView *)F5_PTR_GET(g_laser_pool, void))->head0;
        val = ((LaserPoolAllocView *)F5_PTR_GET(g_laser_pool, void))->pool0[idx];
        ((LaserPoolAllocView *)F5_PTR_GET(g_laser_pool, void))->head0 = (((LaserPoolAllocView *)F5_PTR_GET(g_laser_pool, void))->head0 + 1) % 16;
    }
    return val;
}

static inline void vec3_sub(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static inline void vec3_mul_s(Vec3f *dst, Vec3f *src, f32 s) {
    dst->x = s * src->x;
    dst->y = s * src->y;
    dst->z = s * src->z;
}

static inline void vec3_scale(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void laser_slot_build_mesh(LaserMeshDrawCtx *draw_ctx, LaserMeshProj *proj, s32 queue_only) {

    LaserVec3Pad beam_vec;
    LaserVec3Pad side_vec;
    Vec3f *cam = F5_PTR_GET(draw_ctx->cam_pos, Vec3f);
    s32 idx;
    LaserMeshSlot *slot;

    idx = proj->slot_idx;
    if (idx == INVALID_IDX_U16) {
        idx = laser_slot_alloc(proj->flags & LASER_FLAG_POOL1);
        if (idx < 0) {
            return;
        }
        proj->slot_idx = idx;
    }

    slot = &((LaserMeshPool *)F5_PTR_GET(g_laser_pool, void))->slots[idx];
    if (queue_only != 0) {
        cast_walk_rec_init_triple(slot->mtx, proj->pos.x, proj->pos.y, proj->pos.z);
        F5_PTR_SET(slot->next, struct LaserMeshSlot, F5_PTR_GET(draw_ctx->list_head, void));
        F5_PTR_SET(draw_ctx->list_head, void, slot);
        F5_PTR_SET(((LaserMeshPool *)F5_PTR_GET(g_laser_pool, void))->ptrs[((LaserMeshPool *)F5_PTR_GET(g_laser_pool, void))->count], LaserMeshProj, proj);
        ((LaserMeshPool *)F5_PTR_GET(g_laser_pool, void))->count++;
    } else {
        f32 scale;
        f32 a;
        f32 b;
        u8 alpha;
        Vec3s *verts;

        vec3_sub(&beam_vec.v, &proj->pos, cam);
        vec3_cross(&side_vec.v, &proj->fwd, &beam_vec.v);
        vec3_normalize(&side_vec.v);

        scale = proj->width;
        if (side_vec.v.x > 0.0f) {
            scale = -scale;
        }
        vec3_scale(&side_vec.v, scale);

        verts = slot->verts;
        verts[0].x = (s16)(s32)(-side_vec.v.x * 256.0f);
        verts[0].y = (s16)(s32)(-side_vec.v.y * 256.0f);
        verts[0].z = (s16)(s32)(-side_vec.v.z * 256.0f);
        verts[1].x = (s16)(s32)(side_vec.v.x * 256.0f);
        verts[1].y = (s16)(s32)(side_vec.v.y * 256.0f);
        verts[1].z = (s16)(s32)(side_vec.v.z * 256.0f);

        if (proj->life > 0.0f) {
            a = proj->max_len * 0.5f;
            if (proj->cur_len < a) {
                a = proj->cur_len;
            }
            if (a < proj->cur_len) {
                b = proj->cur_len;
            } else {
                b = a;
            }
        } else {
            b = proj->cur_len;
            a = b - proj->max_len * 0.5f;
            if (a < 0.0f) {
                a = 0.0f;
            }
        }

        vec3_mul_s(&beam_vec.v, &proj->fwd, -a);
        verts[2].x = (s16)(s32)((beam_vec.v.x - side_vec.v.x) * 256.0f);
        verts[2].y = (s16)(s32)((beam_vec.v.y - side_vec.v.y) * 256.0f);
        verts[2].z = (s16)(s32)((beam_vec.v.z - side_vec.v.z) * 256.0f);
        verts[3].x = (s16)(s32)((beam_vec.v.x + side_vec.v.x) * 256.0f);
        verts[3].y = (s16)(s32)((beam_vec.v.y + side_vec.v.y) * 256.0f);
        verts[3].z = (s16)(s32)((beam_vec.v.z + side_vec.v.z) * 256.0f);

        vec3_mul_s(&beam_vec.v, &proj->fwd, -b);
        verts[4].x = (s16)(s32)((beam_vec.v.x - side_vec.v.x) * 256.0f);
        verts[4].y = (s16)(s32)((beam_vec.v.y - side_vec.v.y) * 256.0f);
        verts[4].z = (s16)(s32)((beam_vec.v.z - side_vec.v.z) * 256.0f);
        verts[5].x = (s16)(s32)((beam_vec.v.x + side_vec.v.x) * 256.0f);
        verts[5].y = (s16)(s32)((beam_vec.v.y + side_vec.v.y) * 256.0f);
        verts[5].z = (s16)(s32)((beam_vec.v.z + side_vec.v.z) * 256.0f);

        alpha = F5_U16_LO8(&proj->alpha_fade);
        slot->alpha = alpha;
        if (alpha < 0xFFU) {
            slot->flags |= LASER_SLOT_FLAG_ALPHA_FADE;
        } else {
            slot->flags &= ~LASER_SLOT_FLAG_ALPHA_FADE;
        }
    }
}

static inline void vec3_add(Vec3f *dst, Vec3f *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static inline void vec3_copy(Vec3f *dst, Vec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline s32 is_player_id(s32 id) {
    LaserPlayerIdsMgr *g = &g_player_craft_mgr;
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (id == g->ids[i]) {
            return 1;
        }
    }
    return 0;
}

void laser_on_impact(LaserImpactActor *laser_actor, f32 step_time, LaserImpactHit *hit_info) {

    LaserImpactHit hit;
    LaserPoseState tmp_state;
    LaserDamageMsg msg;
    s32 hit_actor_id;
    LaserImpactProj *proj;

    proj = F5_PTR_GET(laser_actor->proj, LaserImpactProj);
    if (hit_info == NULL) {
        if (projectile_raycast_world_and_actors(proj->sector_id, proj, step_time + 1.0f, INVALID_IDX_U16, proj->owner_id, g_entity_list_shields, &hit_actor_id, LASER_RAY_QUERY_IMPACT, &hit) == 0) {
            vec3_mul_s(&hit.pos, &proj->state.vel, step_time);
            vec3_add(&hit.pos, &proj->state.pos);
            vec3_copy(&hit.norm, &proj->state.fwd);
            hit.type = 1;
        } else {
            proj->sector_id = hit.sector_id;
        }
        hit_info = &hit;
    }

    msg.actor_id = laser_actor->actor_id;
    msg.owner_id = proj->owner_id;
    msg.wpn_type = proj->wpn_type;
    msg.damage = F5_U32_LO16(&proj->damage);
    F5_PTR_SET(msg.hit, LaserImpactHit, hit_info);
    msg.vel = proj->state.vel;
    msg.sfx_id = -1;

    if (hit_info->type == 1 || hit_info->type == 3) {
        f32 vy;
        tmp_state = proj->state;
        vec3_copy(&tmp_state.pos, &hit_info->pos);
        vy = (g_has_heightmap_terrain != 0) ? -5.0f : -0.01f;
        tmp_state.vel.x = 0.0f;
        tmp_state.vel.y = vy;
        tmp_state.vel.z = 0.0f;
        weapon_impact_fx_spawn(&hit_info->pos, &F5_PTR_GET(laser_actor->pose_hdr, LaserActorPoseHdr)->padC_arg, msg.owner_id, hit_info->type,
                      (F5_PTR_GET(laser_actor->model_hdr, LaserActorModelHdr) != NULL) ? F5_PTR_GET(laser_actor->model_hdr, LaserActorModelHdr)->sector_id : INVALID_IDX_U16, &tmp_state);
        msg.sfx_id = 0x39;
    } else if (hit_info->type == 2) {
        msg.sfx_id = 0x26;
        static_obj_apply_hit_from_coll(&msg);
        if (is_player_id(proj->owner_id)) {
            g_mission_outcome.shots_hit++;
        }
    } else if (hit_info->type == 4) {
        msg.sfx_id = 0x26;
        actor_send_msg(F5_PTR_GET(hit_info->target_actor, void), ACTOR_MSG_DAMAGE, &msg);
        if (is_player_id(proj->owner_id)) {
            g_mission_outcome.shots_hit++;
        }
    }

    if (msg.sfx_id >= 0) {
        sound_play_3d_weapon_sfx(proj, msg.sfx_id);
    }
}

void laser_update_homing(LaserHomingProj *proj, f32 dt) {

    Vec3f target_center;
    Vec3f diff;
    Vec3f axis;
    Quat quat;
    LaserHomingTarget *ent;
    Vec3f *pos;
    f32 dot;
    f32 len2;
    f32 deg;

    if (proj->target == INVALID_IDX_U16) {
        return;
    }
    ent = actor_get_entry(proj->target);
    if (ent != NULL) {
        if (F5_PTR_GET(ent->model, void) != NULL) {
            Vec3f *p = &target_center;
            *p = *hob_inst_get_bounds(F5_PTR_GET(ent->model, void));
            pos = p;
        } else {
            pos = F5_PTR_GET(ent->pose, Vec3f);
        }

        diff.x = pos->x - proj->pos.x;
        diff.y = pos->y - proj->pos.y;
        diff.z = pos->z - proj->pos.z;

        vec3_cross(&axis, &proj->fwd, &diff);
        len2 = axis.x * axis.x + axis.y * axis.y + axis.z * axis.z;
        if (len2 > 0.00001f) {
            dot = three_component_dot_product(&diff, &proj->fwd);
            if (dot >= 0.0f) {
                dot /= vec3_length(&diff);
                deg = math_acos_via_asin_complement(dot) * RAD2DEG_F;
                if (deg > proj->turn_rate) {
                    deg = proj->turn_rate;
                }
                len2 = 1.0f / sqrtf(len2);
                axis.x *= len2;
                axis.y *= len2;
                axis.z *= len2;
                deg *= proj->turn_rate * dt;
                quat_from_unit_axis_angle(&quat, &axis, deg);
                pose_rotate_by_quat(proj, &quat, 1);
                if (three_component_dot_product(&proj->fwd, &proj->orig_fwd) < proj->min_cos) {
                    proj->target = INVALID_IDX_U16;
                }
            } else {
                proj->target = INVALID_IDX_U16;
            }
        }
    } else {
        proj->target = INVALID_IDX_U16;
    }
}

const u32 k_ro_lasers_zero_buf[6] = { 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U };

s32 laser_flyby_emitter_start(s32 pos) {

    s32 slot_idx;

    if (g_current_level_id == LEVEL_SPECIAL_DARK) {
        return INVALID_IDX_U8;
    }
    if (g_laser_flyby_mask & LASER_FLYBY_SLOT0_BIT) {
        slot_idx = INVALID_IDX_U8;
        if (!(g_laser_flyby_mask & LASER_FLYBY_SLOT1_BIT)) {
            slot_idx = 1;
        }
    } else {
        slot_idx = 0;
    }
    if (slot_idx != INVALID_IDX_U8 && ((((s32)g_laser_flyby_mask >> slot_idx) ^ 1) & 1)) {
        LaserFlybyEmitter *slot = &((LaserFlybyEmitter *)g_laser_flyby_emitters)[slot_idx];
        LaserWeaponSfxTable *base = &k_weapon_sfx_table;
        LaserFlybySfxCfg *cfg = &base->sub;
        sndAddEmitter(slot, pos, &k_lasers_zero_buf, cfg->min_dist * sound_level_dist_scale_get(), cfg->max_dist, 1, base->sub.sfx_id, cfg->vol, cfg->pri);
        slot->vol = cfg->vol;
        g_laser_flyby_mask |= 1 << slot_idx;
    }
    return slot_idx;
}

static inline void vec3_madd(Vec3f *dst, Vec3f *src, f32 s) {
    dst->x += s * src->x;
    dst->y += s * src->y;
    dst->z += s * src->z;
}

static inline s32 is_player_id_u5(LaserPlayerIdsMgr *g, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (id == g->ids[i]) {
            return 1;
        }
    }
    return 0;
}

static inline void free_emitter(u8 idx) {

    if (idx != INVALID_IDX_U8 && (((s32)g_laser_flyby_mask >> idx) & 1)) {
        LaserEmitterSlot *slot;
        hwDisableIrq();
        slot = &((LaserEmitterSlot *)g_laser_flyby_emitters)[idx];
        if (sndCheckEmitter(slot) != 0) {
            sndRemoveEmitter(slot);
        }
        hwEnableIrq();
        g_laser_flyby_mask &= ~(1 << idx);
    }
}

static inline void push_slot(s32 slot) {

    if (slot >= LASER_POOL_HALF) {
        ((LaserPoolFreeQueues *)F5_PTR_GET(g_laser_pool, void))->tail1 = (((LaserPoolFreeQueues *)F5_PTR_GET(g_laser_pool, void))->tail1 + 1) % 16;
        ((LaserPoolFreeQueues *)F5_PTR_GET(g_laser_pool, void))->pool1[((LaserPoolFreeQueues *)F5_PTR_GET(g_laser_pool, void))->tail1] = slot;
    } else {
        ((LaserPoolFreeQueues *)F5_PTR_GET(g_laser_pool, void))->tail0 = (((LaserPoolFreeQueues *)F5_PTR_GET(g_laser_pool, void))->tail0 + 1) % 16;
        ((LaserPoolFreeQueues *)F5_PTR_GET(g_laser_pool, void))->pool0[((LaserPoolFreeQueues *)F5_PTR_GET(g_laser_pool, void))->tail0] = slot;
    }
}

s32 laser_actor_handler(LaserBoltActor *actor_obj, u16 msg_id, void *event_data) {

    LaserBoltState *proj = F5_PTR_GET(actor_obj->proj, LaserBoltState);
    Vec3f tmp_vec;
    LaserBoltPose ray;
    LaserBoltHit hit;
    LaserBoltPose tmp_state;
    Vec3f delta;
    Vec3f diff;
    s32 hit_actor_id;

    switch (msg_id) {
    case ACTOR_MSG_INIT: {
        LaserBoltInitArg *init = (LaserBoltInitArg *)event_data;
        s32 type = init->wpn_type & LASER_WPN_TYPE_MASK;
        s32 is_small;
        LaserOwnerEntry *ent;
        f32 dist_scale;
        f32 t;
        s32 list;

        mem_zero_dcache(proj, 0x78);
        is_small = (type == 0 || type == 1);
        F5_PTR_SET(actor_obj->pose_ptr, LaserBoltPose, &proj->state);
        proj->flyby_slot = INVALID_IDX_U8;
        dist_scale = 0.6944444f;
        if (g_is_indoor_sector_level != 0) {
            dist_scale = 6.2499995f;
        }
        proj->dist_scale = dist_scale;
        proj->state = *F5_PTR_GET(init->pose, LaserBoltPose);
        vec3_mul_s(&proj->state.vel, &proj->state.fwd, init->speed);
        {
            f32 spd;
            proj->target_id = INVALID_IDX_U16;
            proj->alpha_fade = 0xFF;
            proj->slot_idx = INVALID_IDX_U16;
            proj->owner_id = init->owner_id;
            proj->damage = init->damage;
            spd = init->speed;
            proj->cur_len = 0.0f;
            proj->life = 1.0f;
            proj->wpn_type = type;
            proj->speed = spd;
        }
        if (init->width > 2.0f) {
            if (g_is_indoor_sector_level != 0) {
                proj->width = 0.15f;
                proj->max_len = 15.0f;
                proj->speed *= 2.0f;
                vec3_mul_s(&proj->state.vel, &proj->state.fwd, proj->speed);
            } else if (g_has_heightmap_terrain != 0) {
                proj->width = 0.4f;
                proj->max_len = 30.0f;
                proj->speed *= 2.0f;
                vec3_mul_s(&proj->state.vel, &proj->state.fwd, proj->speed);
            } else {
                proj->width = 0.4f;
                proj->max_len = 30.0f;
                proj->speed *= 2.0f;
                vec3_mul_s(&proj->state.vel, &proj->state.fwd, proj->speed);
            }
        } else {
            proj->width = init->width;
            proj->max_len = init->length;
        }
        if (g_current_level_id == LEVEL_SPECIAL_DARK) {
            proj->width *= 2.0f;
            proj->max_len *= 4.0f;
            if (proj->max_len > 127.0f) {
                proj->max_len = 127.0f;
            }
            proj->speed *= 4.0f;
            vec3_mul_s(&proj->state.vel, &proj->state.fwd, proj->speed);
        }
        ent = actor_get_entry(proj->owner_id);
#ifdef PC_PORT
        /* PC_PORT: Guard stale/negative owner_id or missing owner model/pose before spawn raycast
         * (N64 silently reads VA 0; x86-64 SIGSEGVs). */
        if ((g_is_indoor_sector_level != 0 || (is_small && g_has_heightmap_terrain != 0)) &&
            ent != NULL && F5_PTR_GET(ent->model, LaserOwnerModel) != NULL &&
            (ent->has_model != 0 || F5_PTR_GET(ent->pose, Vec3f) != NULL)) {
#else
        if (g_is_indoor_sector_level != 0 || (is_small && g_has_heightmap_terrain != 0)) {
#endif
            if (ent->has_model != 0) {
                ray.pos = *hob_inst_get_bounds(F5_PTR_GET(ent->model, LaserOwnerModel));
                vec3_sub(&ray.vel, &proj->state.pos, &ray.pos);
            } else {
                vec3_copy(&ray.pos, F5_PTR_GET(ent->pose, Vec3f));
                vec3_sub(&ray.vel, &proj->state.pos, &ray.pos);
            }
            if (projectile_raycast_world_and_actors(F5_PTR_GET(ent->model, LaserOwnerModel)->sector_id, &ray, 1.0f, actor_obj->actor_id, proj->owner_id, g_entity_type_lists.shields, &hit_actor_id, LASER_RAY_QUERY_SPAWN, &hit) != 0) {
                laser_on_impact(actor_obj, 1.0f, &hit);
                actor_destroy(actor_obj->actor_id);
                return 1;
            }
            proj->sector_id = hit.sector_id;
        } else {
            proj->sector_id = INVALID_IDX_U16;
        }
        if (type == 1 || type == 2 || type == 4) {
            proj->flags |= LASER_FLAG_POOL1;
        }
        if (g_has_heightmap_terrain == 0 && g_is_indoor_sector_level == 0) {
            if (is_player_id_u5(&g_player_craft_mgr, proj->owner_id)) {
                t = 1.5f;
            } else {
                t = 1.85f;
            }
        } else {
            t = 1.125f;
        }
        proj->life = t;
        if (type != 4 && type != 5) {
            if (projectile_raycast_world_and_actors(proj->sector_id, &proj->state, t, actor_obj->actor_id, proj->owner_id, g_entity_type_lists.shields, &hit_actor_id, LASER_RAY_QUERY_PREDICT, &hit) != 0) {
                if (hit.type == 2) {
                    proj->hit_actor_id = hit.hit_actor_id;
                    proj->flags |= LASER_FLAG_HIT_STATIC;
                } else if (hit.type == 3) {
                    proj->flags |= LASER_FLAG_HIT_TERRAIN;
                } else {
                    proj->flags |= LASER_FLAG_HIT_WORLD;
                }
                proj->life = t * hit.hit_t;
            }
        }
        if (type < 6) {
            if (type >= 2) {
                list = g_entity_type_lists.enemy_lasers;
                goto add_list;
            }
        }
        list = g_entity_type_lists.player_lasers;
    add_list:
        actor_list_add(list, actor_obj);
        return 1;
    }
    case ACTOR_MSG_FREE: {
        free_emitter(proj->flyby_slot);
        if (proj->slot_idx != INVALID_IDX_U16) {
            push_slot(proj->slot_idx);
        }
        break;
    }
    case ACTOR_MSG_UPDATE: {
        LaserBoltUpdateArg *upd = (LaserBoltUpdateArg *)event_data;
        f32 dt = upd->dt;
        s32 mask;

        laser_update_homing(proj, dt);
        if (proj->life > 0.0f) {
            proj->life -= dt;
            if (proj->life <= 0.0f) {
                dt += proj->life;
                if (proj->flags & LASER_FLAG_HIT_ANY) {
                    tmp_state = *F5_PTR_GET(actor_obj->pose_ptr, LaserBoltPose);
                    laser_on_impact(actor_obj, dt, NULL);
                    if (proj->flags & LASER_FLAG_HIT_TERRAIN) {
                        s32 m2 = LASER_RAY_QUERY_SPAWN;
                        if (proj->wpn_type != 4 && proj->wpn_type != 5) {
                            m2 = LASER_RAY_QUERY_DYNAMIC;
                        }
                        if (projectile_raycast_world_and_actors(proj->sector_id, &tmp_state, 0.3f, actor_obj->actor_id, proj->owner_id, g_entity_list_shields, &hit_actor_id, m2, &hit) != 0 && hit.type == 4) {
                            laser_on_impact(actor_obj, dt, &hit);
                        }
                    }
                }
                goto do_move;
            }
        }
        if (proj->life <= 0.0f) {
            if (proj->flags & LASER_FLAG_HIT_ANY) {
                proj->cur_len -= proj->speed * dt;
                if (proj->cur_len <= 0.0f) {
                    actor_destroy(actor_obj->actor_id);
                }
                return 1;
            } else {
                proj->alpha_fade -= (s32)(dt * 512.0f);
                if (proj->alpha_fade < 0) {
                    actor_destroy(actor_obj->actor_id);
                }
                if (proj->damage >= 2) {
                    proj->damage--;
                }
            }
        }
    do_move:
        mask = LASER_RAY_QUERY_SPAWN;
        if (proj->wpn_type != 4 && proj->wpn_type != 5) {
            mask = LASER_RAY_QUERY_DYNAMIC;
        }
        if (g_is_indoor_sector_level != 0) {
            mask |= LASER_RAY_QUERY_INDOOR;
        }
        if (projectile_raycast_world_and_actors(proj->sector_id, &proj->state, dt, actor_obj->actor_id, proj->owner_id, g_entity_list_shields, &hit_actor_id, mask & LASER_RAY_MASK_U16, &hit) != 0 && hit.type != 1 && hit.type != 3) {
            f32 dist;
            f32 maxd;
            laser_on_impact(actor_obj, dt, &hit);
            vec3_sub(&delta, &proj->state.pos, &hit.pos);
            dist = vec3_length_overlay(&delta);
            proj->state.pos = hit.pos;
            proj->life = 0.0f;
            proj->flags |= LASER_FLAG_HIT_ANY;
            maxd = proj->speed * dt;
            if (maxd < dist) {
                dist = maxd;
            }
            proj->cur_len += dist;
            if (proj->cur_len > proj->max_len) {
                proj->cur_len = proj->max_len;
            }
        } else {
            vec3_mul_s(&tmp_vec, &proj->state.vel, dt);
            vec3_add(&proj->state.pos, &tmp_vec);
            proj->cur_len += proj->speed * dt;
            if (proj->cur_len > proj->max_len) {
                proj->cur_len = proj->max_len;
            }
        }
        {
            s32 pid = g_player_actor_id;
            if (proj->owner_id != pid) {
                vec3_sub(&diff, &proj->state.pos, F5_PTR_GET(upd->camPos, Vec3f));
                if ((diff.x * diff.x + diff.y * diff.y + diff.z * diff.z) * proj->dist_scale <= 81.0f) {
                    if (proj->flyby_slot == INVALID_IDX_U8) {
                        proj->flyby_slot = laser_flyby_emitter_start(proj);
                        break;
                    } else {
                        u8 idx = proj->flyby_slot;
                        if (idx != INVALID_IDX_U8 && (((s32)g_laser_flyby_mask >> idx) & 1)) {
                            LaserEmitterSlot *slot = &((LaserEmitterSlot *)g_laser_flyby_emitters)[idx];
                            sndUpdateEmitter(slot, proj, &k_laser_zero_vel, slot->vol);
                            return 1;
                        }
                        break;
                    }
                }
                free_emitter(proj->flyby_slot);
                proj->flyby_slot = INVALID_IDX_U8;
                break;
            }
        }
        return 1;
    }
    case ACTOR_MSG_DRAW: {
        s32 slot;
        f32 half_len = proj->cur_len * 0.5f;
        f32 neg_half;
        vec3_copy(&tmp_vec, &proj->state.pos);
        neg_half = -half_len;
        vec3_madd(&tmp_vec, &proj->state.fwd, neg_half);
        if (hob_sphere_frustum_cull(event_data, &tmp_vec, half_len) != 0) {
            laser_slot_build_mesh(event_data, proj, 1);
            return 1;
        }
        if (proj->slot_idx != INVALID_IDX_U16) {
            push_slot(proj->slot_idx);
            proj->slot_idx = INVALID_IDX_U16;
        }
        break;
    }
    case ACTOR_MSG_CUSTOM_CMD: {
        LaserBoltAimArg *aim = (LaserBoltAimArg *)event_data;
        if (aim->cmd == PROJ_CMD_SET_HOMING) {
            s32 tgt = aim->target_id;
            proj->orig_fwd = proj->state.fwd;
            proj->target_id = tgt;
            proj->min_cos = __cosf(aim->max_angle_deg * DEG2RAD_F);
            proj->turn_rate = aim->turn_rate;
        }
        return 1;
    }
    case ACTOR_MSG_DAMAGE:
    case ACTOR_MSG_PRELOAD:
    case ACTOR_MSG_SCRIPT_CMD:
        break;
    }
    return 1;
}

void laser_pool_init(void) {

    s32 i;
    LaserRenderSlot *s;

    tex_load_pack("genrc/laser", NULL, g_laser_texmat_ids, 0, 0);
    F5_PTR_SET(g_laser_pool, void, (void *)(heap_alloc(sizeof(LaserPool), 0)));
    mem_zero_dcache(((LaserPool *)F5_PTR_GET(g_laser_pool, void)), sizeof(LaserPool));

    s = ((LaserPool *)F5_PTR_GET(g_laser_pool, void))->slots;
    for (i = 0; i < LASER_POOL_COUNT; i++, s++) {
        F5_PTR_SET(s->mtx_ptr_ptr, u8 *, (u8 **)&s->mtx_ptr);
        F5_PTR_SET(s->mtx_ptr, u8, s->mtx_hdr);
        s->node_flags = LASER_SLOT_NODE_FLAGS;
        s->mat_flags = LASER_SLOT_MAT_FLAGS;
        F5_PTR_SET(s->sub_ptr, u8, s->sub_hdr);
        F5_PTR_SET(s->verts_ptr, u8, s->verts_buf);
        s->a = 0xFF;
        s->b = 0xFF;
        s->g = 0xFF;
        s->r = 0xFF;
        F5_PTR_SET(s->polys, LaserQuadPoly, &s->q0);
        s->poly_count = 2;

        s->q0.hdr = LASER_QUAD_HDR;
        s->q0.tex_id = 0;
        s->q0.flags = LASER_QUAD_FLAGS;
        s->q0.b = 0xFF;
        s->q0.g = 0xFF;
        s->q0.r = 0xFF;
        s->q0.a = 0x7F;
        s->q0.vtx0 = 0;
        s->q0.vtx2 = 3;
        s->q0.vtx1 = 1;
        s->q0.vtx2 = 3;
        s->q0.vtx3 = 2;
        s->q0.uv[0] = 0;
        s->q0.uv[1] = 0;
        s->q0.uv[2] = 0;
        s->q0.uv[3] = LASER_QUAD_UV_MAX;
        s->q0.uv[4] = LASER_QUAD_UV_MAX;
        s->q0.uv[5] = LASER_QUAD_UV_MAX;
        s->q0.uv[6] = LASER_QUAD_UV_MAX;
        s->q0.uv[7] = 0;

        s->q1.hdr = LASER_QUAD_HDR;
        s->q1.tex_id = 0;
        s->q1.flags = LASER_QUAD_FLAGS;
        s->q1.b = 0xFF;
        s->q1.g = 0xFF;
        s->q1.r = 0xFF;
        s->q1.a = 0x7F;
        s->q1.vtx0 = 2;
        s->q1.vtx1 = 3;
        s->q1.vtx2 = 5;
        s->q1.vtx3 = 4;
        s->q1.uv[0] = 0;
        s->q1.uv[1] = 0;
        s->q1.uv[2] = 0;
        s->q1.uv[3] = LASER_QUAD_UV_MAX;
        s->q1.uv[4] = LASER_QUAD_UV_MAX;
        s->q1.uv[5] = LASER_QUAD_UV_MAX;
        s->q1.uv[6] = LASER_QUAD_UV_MAX;
        s->q1.uv[7] = 0;

        if (i >= LASER_POOL_HALF) {
            s->q0.tex_id = F5_PACK_MAT_ONLY(g_laser_texmat_ids[2]);
            s->q1.tex_id = F5_PACK_MAT_ONLY(g_laser_texmat_ids[3]);
            ((LaserPool *)F5_PTR_GET(g_laser_pool, void))->pool1[i - LASER_POOL_HALF] = i;
        } else {
            s->q0.tex_id = F5_PACK_MAT_ONLY(g_laser_texmat_ids[0]);
            s->q1.tex_id = F5_PACK_MAT_ONLY(g_laser_texmat_ids[1]);
            ((LaserPool *)F5_PTR_GET(g_laser_pool, void))->pool0[i] = i;
        }
    }

    ((LaserPool *)F5_PTR_GET(g_laser_pool, void))->head0 = 0;
    ((LaserPool *)F5_PTR_GET(g_laser_pool, void))->tail0 = LASER_POOL_HALF - 1;
    ((LaserPool *)F5_PTR_GET(g_laser_pool, void))->head1 = 0;
    ((LaserPool *)F5_PTR_GET(g_laser_pool, void))->tail1 = LASER_POOL_HALF - 1;
    ((LaserPool *)F5_PTR_GET(g_laser_pool, void))->count = 0;
}

void laser_flyby_reset(void) {
    g_laser_flyby_mask = 0;
}

void laser_pool_flush_meshes(void) {

    LaserFlushDrawCtx msg;
    s32 i = 0;

    msg.cam_pos = camera_get_active(0);
    if (((LaserPoolFlushView *)F5_PTR_GET(g_laser_pool, void))->count != 0) {
        do {
            laser_slot_build_mesh(&msg, ((LaserPoolFlushView *)F5_PTR_GET(g_laser_pool, void))->items[i], 0);
            i++;
        } while (i < ((LaserPoolFlushView *)F5_PTR_GET(g_laser_pool, void))->count);
    }
    ((LaserPoolFlushView *)F5_PTR_GET(g_laser_pool, void))->count = 0;
}
