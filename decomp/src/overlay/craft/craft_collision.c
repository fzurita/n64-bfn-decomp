/* Merged Pure-C TU: overlay/fx/craft_collision (7 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_types.h"
#include "bfn_engine_structs.h"
#include "f5_fpu_intrinsics.h"

typedef struct {
    Vec3f p[4];
    u8 pad30[0x10];
} SlidePlanesPad;

typedef struct {
    Vec3f p[5];
    u8 pad[4];
} ActorSlidePlanes;

typedef struct {
    F5Vec3fPadded vel;
    F5Vec3fPadded pos;
    F5Vec3fPadded saved_vel;
    F5Vec3fPadded orig_vel;
    ActorSlidePlanes planes;
} ActorSlideState;

typedef struct {
    /* 0x00 */ u16 type;
    /* 0x02 */ u16 surfId;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f norm;
    /* 0x1C */ f32 t;
    /* 0x20 */ f32 dist;
    /* 0x24 */ f32 target_rad;
    /* 0x28 */ u8 pad28[0x08];
    /* 0x30 */ s32 objId;
} HitInfo;

typedef struct {
    HitInfo h;
    u8 pad34[0x0C];
} CraftHitInfoPad;

typedef struct {
    HitInfo h;
    u8 pad34[0x8C];
} CraftHitInfoWide;

typedef struct {
    /* 0x00 */ s32 objId;
    /* 0x04 */ s32 srcId;
    /* 0x08 */ s16 weap;
    /* 0x0A */ s16 dmg;
    /* 0x0C */ Vec3f vel;
    /* 0x18 */ F5_PTR_CELL(HitInfo) hit;
    /* 0x1C */ s32 sfx_id;
    /* 0x20 */ u8 pad20[0x20];
} CraftDamageMsg;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} CraftMotion;

typedef struct {
    CraftMotion m;
    u8 pad30[0x10];
} CraftMotionPad;

typedef struct {
    f32 m[3][4];
    u8 pad30[0x10];
} CraftMtx34Pad;

typedef struct {
    Vec3f center;
    f32 radius;
} CollSphere;

typedef struct {
    /* 0x00 */ Vec3f vel;
    /* 0x0C */ f32 timer;
    /* 0x10 */ s32 active;
    /* 0x14 */ s32 spin_flag;
} PushSlot;

typedef struct {
    /* 0x000 */ Vec3f pos;
    /* 0x00C */ Vec3f fwd;
    /* 0x018 */ Vec3f up;
    /* 0x024 */ Vec3f vel;
    /* 0x030 */ F5_PTR_CELL(BfnHobInst) model;
    /* 0x034 */ u8 pad34[0x10];
    /* 0x044 */ Vec3f right;
    /* 0x050 */ Vec3f euler;
    /* 0x05C */ u8 pad5C[0x0C];
    /* 0x068 */ Quat quat;
    /* 0x078 */ f32 speed;
    /* 0x07C */ u8 pad7C[0xD4];
    /* 0x150 */ f32 slerp_timer;
    /* 0x154 */ Quat targetQuat;
    /* 0x164 */ u8 pad164[0x1C8];
    /* 0x32C */ u32 actor_id;
    /* 0x330 */ u8 pad330[0x10];
    /* 0x340 */ f32 model_scale;
    /* 0x344 */ u8 pad344[0xA4];
    /* 0x3E8 */ PushSlot pushes[5];
    /* 0x460 */ u8 pad460[0x14];
    /* 0x474 */ s32 lastObjId;
    /* 0x478 */ s32 lastSurfId;
} PlayerCraftState;

typedef struct {
    /* 0x000 */ u8 pad0[0x28];
    /* 0x028 */ Vec3f hover_pts[4];
    /* 0x058 */ f32 hover_radii[4];
    /* 0x068 */ u32 count;
    /* 0x06C */ F5_PTR_CELL(PlayerCraftState) ship;
    /* 0x070 */ f32 minSpeed;
    /* 0x074 */ f32 maxSpeed;
    /* 0x078 */ f32 cruiseSpeed;
    /* 0x07C */ u8 pad7C[0x78];
    /* 0x0F4 */ f32 hover_height;
    /* 0x0F8 */ u8 padF8[0x28];
    /* 0x120 */ u32 flags;
} PlayerCraftSlot;

typedef struct {
    /* 0x00 */ u8 pad0[0x08];
    /* 0x08 */ u32 axisType;
    /* 0x0C */ u32 negMask;
    /* 0x10 */ u32 posMask;
    /* 0x14 */ f32 btnScale;
    /* 0x18 */ u8 pad18[0x58];
    /* 0x70 */ f32 deadzone_x;
    /* 0x74 */ f32 deadzone_y;
    /* 0x78 */ u8 pad78[0x8];
    /* 0x80 */ f32 sens_x;
    /* 0x84 */ f32 sens_y;
} CraftCtrlCfg;

typedef struct {
    Vec3f pos;
    u8 padC[0x10];
} CollActorPos;

extern u8 g_is_indoor_sector_level;
extern u8 g_game_paused;
extern PadSlotRec g_pad_slots[];
extern u8 g_current_level_id;
extern u8 g_has_heightmap_terrain;
extern s32 g_craft_shore_blocked_alt;
extern s32 g_craft_shore_blocked;
extern const f64 k_clip_floor_normal_y;

extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void mtx34_transform_point(F5Mtx3x4 *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void quat_to_matrix_convert(Quat *, F5Mtx3x3Padded *);
extern void quat_slerp_step(Quat *, Quat *, f32, Quat *);
extern f32 vec3_normalize(Vec3f *);
extern void matrix_to_quat(CraftMtx34Pad *, Quat *);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern s32 actor_send_msg(s32, s32, CraftDamageMsg *);
extern BfnActorEntry *actor_get_entry(s32);
extern s32 ai_get_hp(void *);
extern void sound_play_3d_weapon_sfx(void *, s32);
extern void static_obj_apply_hit_from_coll(CraftDamageMsg *);
extern f32 terrain_get_height_with_water(f32, f32, BfnRayHit *);
extern void mtx33_to_euler_deg(F5Mtx3x3Padded *, Vec3f *);
extern s32 craft_check_water_shoreline(PlayerCraftState *, Vec3f *, Vec3f *);
extern void coll_check_indoor_actor_overlap(u16, s32, PlayerCraftState *, f32);
extern s32 obb_raycast_terrain_grid(Vec3f *, Vec3f *, f32, CraftHitInfoWide *, s32);
extern s32 sector_coll_sphere_sweep(u16, Vec3f *, Vec3f *, f32, CraftHitInfoWide *, s32);
f32 ctrl_cfg_get_deadzone_x_cl(CraftCtrlCfg *cfg_2);
f32 ctrl_cfg_get_deadzone_y_cl(CraftCtrlCfg *cfg_2);
f32 ctrl_cfg_get_sens_x_cl(CraftCtrlCfg *cfg_2);
f32 ctrl_cfg_get_sens_y_cl(CraftCtrlCfg *cfg_2);

extern s32 world_coll_sphere_sweep(u16, void *, void *, void *, f32, void *, u16);
extern u8 g_terrain_state[];
extern u8 g_player_craft_mgr[];
extern CollSphere *hob_inst_get_bounds(void *);
extern s32 sector_coll_slide_move(u16, void *, void *, void *, f32, void *, s32);
extern F5Ptr32 g_actor_entries;

void craft_coll_noop_frame(void) {
    u8 a[384];
    u16 x0;
    u16 x1;
    u16 x2;
    u16 x3;
    u16 x4;
    u16 x5;
    u16 x6;
    u16 x7;
    u16 x8;
    (void)&a;
    (void)&x0;
    (void)&x1;
    (void)&x2;
    (void)&x3;
    (void)&x4;
    (void)&x5;
    (void)&x6;
    (void)&x7;
    (void)&x8;
}

static inline void get_sphere(PlayerCraftSlot *obj, u32 idx, F5Mtx3x4 *mtx, Vec3f *outPos, f32 *outRad) {
    if (idx < obj->count) {
        mtx34_transform_point(mtx, &obj->hover_pts[idx], outPos);
        *outRad = obj->hover_radii[idx];
    }
}

s32 craft_coll_sweep_spheres(PlayerCraftSlot *slot, Vec3f *start_pos, Vec3f *delta, HitInfo *out_hit, u32 coll_mask) {

    PlayerCraftState *sub = F5_PTR_GET(slot->ship, PlayerCraftState);
    HitInfo hit;
    HitInfo best;
    F5Mtx3x4 mtx;
    Vec3f pos;
    f32 bestDist;
    f32 rad;
    u32 i;

    if (slot->count == 1) {
        if (g_is_indoor_sector_level != 0 && (slot->flags & 8)) {
            if (world_coll_sphere_sweep(F5_PTR_GET(sub->model, BfnHobInst)->sector_id, sub->actor_id, start_pos, delta, slot->hover_radii[0], out_hit, (u16)coll_mask) != 0) {
                return 1;
            }
            return world_coll_sphere_sweep(F5_PTR_GET(sub->model, BfnHobInst)->sector_id, sub->actor_id, start_pos, delta, 0.2f, out_hit, 0x23F);
        }
        return world_coll_sphere_sweep(F5_PTR_GET(sub->model, BfnHobInst)->sector_id, sub->actor_id, start_pos, delta, slot->hover_radii[0], out_hit, (u16)coll_mask);
    }

    pose_to_mtx34_scaled(&mtx, sub, 1.0f);
    bestDist = 1000.0f;
    for (i = 0; i < slot->count; i++) {
        get_sphere(slot, i, &mtx, &pos, &rad);
        if (world_coll_sphere_sweep(F5_PTR_GET(sub->model, BfnHobInst)->sector_id, sub->actor_id, &pos, delta, rad, &hit, (u16)coll_mask) != 0) {
            if (hit.t == 0.0f) {
                *out_hit = hit;
                return 1;
            }
            if (hit.t < bestDist) {
                bestDist = hit.t;
                best = hit;
            }
        }
    }
    if (bestDist != 1000.0f) {
        *out_hit = best;
        return 1;
    }
    return 0;
}

static __inline__ s32 has_flag(PlayerCraftSlot *p, u32 mask) {
    return (p->flags & mask) == mask;
}

static __inline__ s32 has_bit_byte(PlayerCraftSlot *p) {
    return F5_U32_B2(&p->flags) & 1;
}

static __inline__ f32 vec3_dot(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ f32 vec3_len(Vec3f *v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void vec3_copy(Vec3f *dst, Vec3f *src) {
    f32 x = src->x;
    f32 y = src->y;
    f32 z = src->z;
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void vec3_mul(Vec3f *dst, Vec3f *src) {
    dst->x *= src->x;
    dst->y *= src->y;
    dst->z *= src->z;
}

static __inline__ s32 clamp_max(s32 limit, s32 val) {
    return (limit < val) ? limit : val;
}

static __inline__ void update_ship_basis(PlayerCraftState *ship) {
    F5Mtx3x3Padded rotMtx;
    quat_to_matrix_convert(&ship->quat, &rotMtx);
    ship->fwd.x = rotMtx.m[0][2];
    ship->fwd.y = rotMtx.m[1][2];
    ship->fwd.z = rotMtx.m[2][2];
    vec3_normalize(&ship->fwd);
    ship->up.x = rotMtx.m[0][1];
    ship->up.y = rotMtx.m[1][1];
    ship->up.z = rotMtx.m[2][1];
    vec3_normalize(&ship->up);
    vec3_cross(&ship->right, &ship->up, &ship->fwd);
    vec3_normalize(&ship->right);
    mtx33_to_euler_deg(&rotMtx, &ship->euler);
    if (F5_PTR_GET(ship->model, BfnHobInst) != NULL) {
        pose_to_mtx34_scaled(F5_PTR_GET(F5_PTR_GET(ship->model, BfnHobInst)->xform_data, u8) + 4, ship, ship->model_scale);
    }
}

static __inline__ s32 trace_ship(PlayerCraftSlot *p, Vec3f *pos, Vec3f *step, HitInfo *hit) {
    return craft_coll_sweep_spheres((PlayerCraftSlot *)p, pos, step, (HitInfo *)hit, (g_is_indoor_sector_level != 0 && (p->flags & 4)) ? 0xFF : 0x1FF);
}

static __inline__ void vec3_scale(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void vec3_neg(Vec3f *v) {
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void vec3_add(Vec3f *dst, Vec3f *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static __inline__ void vec3_sub(Vec3f *dst, Vec3f *src) {
    dst->x -= src->x;
    dst->y -= src->y;
    dst->z -= src->z;
}

static __inline__ void vec3_zero(Vec3f *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ s32 vec3_is_near_zero(Vec3f *v, f32 eps) {
    if (fabsf(v->x) < eps && fabsf(v->y) < eps && fabsf(v->z) < eps) {
        return 1;
    }
    return 0;
}

static __inline__ s32 vec3_is_zero(Vec3f *v) {
    if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void vec3_assign(Vec3f *dst, Vec3f *src) {
    *dst = *src;
}

static __inline__ void add_push(PlayerCraftState *ship, Vec3f *dir, f32 dur, s32 flag1, s32 flag2) {
    u32 k;
    for (k = 0; k < 5U; k++) {
        if (ship->pushes[k].timer <= 0.0f && ship->pushes[k].active == 0) {
            ship->pushes[k].active = flag1;
            __builtin_memcpy(&ship->pushes[k].vel, dir, sizeof(Vec3f));
            ship->pushes[k].timer = dur;
            ship->pushes[k].spin_flag = flag2;
            break;
        }
    }
}

static __inline__ void get_bounds(Vec3f *min, Vec3f *max, Vec3f *half) {

    BfnTerrainHeader *dim = F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, BfnTerrainHeader);
    f32 maxX = (((dim->width - ((BfnTerrainState *)g_terrain_state)->neg_origin.x) * 4.0f) / ((BfnTerrainState *)g_terrain_state)->inv_scale.x) - 10.0f;
    f32 minX = ((-((BfnTerrainState *)g_terrain_state)->neg_origin.x * 4.0f) / ((BfnTerrainState *)g_terrain_state)->inv_scale.x) + 10.0f;
    f32 maxZ = (((dim->height - ((BfnTerrainState *)g_terrain_state)->neg_origin.z) * 4.0f) / ((BfnTerrainState *)g_terrain_state)->inv_scale.z) - 10.0f;
    f32 minZ = ((-((BfnTerrainState *)g_terrain_state)->neg_origin.z * 4.0f) / ((BfnTerrainState *)g_terrain_state)->inv_scale.z) + 10.0f;
    min->x = minX;
    min->y = ((BfnPlayerCraftMgr *)g_player_craft_mgr)->min_y;
    min->z = minZ;
    max->x = maxZ;
    max->y = ((BfnPlayerCraftMgr *)g_player_craft_mgr)->max_y;
    max->z = maxZ;
    half->x = (maxX - minX) * 0.5f;
    half->y = ((BfnPlayerCraftMgr *)g_player_craft_mgr)->min_y * 0.5f;
    half->z = (maxZ - minZ) * 0.5f;
}

static __inline__ s32 in_bounds(f32 x, f32 z) {
    F5Vec3fPadded min;
    F5Vec3fPadded max;
    F5Vec3fPadded half;

    if (g_has_heightmap_terrain != 0) {
        get_bounds((Vec3f *)&min, (Vec3f *)&max, (Vec3f *)&half);
        if (x < min.x || z < min.z || x > max.x || z > max.z) {
            return 0;
        }
    }
    return 1;
}

static __inline__ u16 calc_collision_damage(PlayerCraftSlot *player, Vec3f *vel, HitInfo *hit) {

    F5Vec3fPadded velDir;
    f32 speed;
    f32 ang;

    *(Vec3f *)&velDir = *vel;
    speed = vec3_normalize((Vec3f *)&velDir);
    ang = fabsf(math_acos_via_asin_complement(-vec3_dot((Vec3f *)&velDir, &hit->norm)) * RAD2DEG_F);

    if (player->flags & 4) {
        f32 scale;
        if (ang > 45.0f) {
            ang = 45.0f;
        }
        scale = ang / 45.0f;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        scale = 1.0f - scale;
        if (ang > 15.0f) {
            scale *= speed / player->maxSpeed;
        }
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        if (hit->type != 4 && scale < 0.2f) {
            scale = 0.2f;
        }
        if ((g_has_heightmap_terrain != 0 || g_is_indoor_sector_level != 0) && ang > 5.0f) {
            scale *= 0.2f;
        }
        scale *= 512.0f;
        return (u16)(u32)scale;
    }

    if (g_is_indoor_sector_level != 0) {
        return 0;
    }
    if ((player->flags & 8) && hit->type == 2 && hit->norm.y <= -0.9f) {
        return 0;
    }
    if (hit->type != 4 && speed > player->cruiseSpeed && ang <= 45.0f) {
        f32 ratio = ang / 45.0f;
        f32 scale;
        if (ratio > 1.0f) {
            ratio = 1.0f;
        }
        scale = (1.0f - ratio) * (speed / player->maxSpeed);
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        scale *= 102.4f;
        return (u16)(u32)scale;
    }
    if (g_current_level_id == LEVEL_PANAKAS_DIVERSION && hit->type == 4 && hit->objId != INVALID_IDX_U16) {
        BfnActorEntry *ent2 = actor_get_entry(hit->objId);
        if (ent2 != NULL && ent2->ai_sub != 0 && F5_PTR_GET(ent2->model, BfnHobInst) != NULL && F5_PTR_GET(F5_PTR_GET(ent2->model, BfnHobInst)->def, BfnHobModelDef)->anim_extra != 0) {
            F5Vec3fPadded tmp7a0;
            CollSphere *br = hob_inst_get_bounds(F5_PTR_GET(ent2->model, BfnHobInst));
            *(Vec3f *)&tmp7a0 = br->center;
            if (br->radius > 100.0f) {
                return 5;
            }
        }
    }
    return 0;
}

static __inline__ s32 clip_velocity(Vec3f *in, Vec3f *normal, Vec3f *out, f32 overbounce) {
    s32 blocked = 0;
    f32 backoff;
    F5Vec3fPadded change;

    if ((f64)normal->y <= -0.8) {
        blocked |= 1;
    } else if (normal->y == 0.0f) {
        blocked |= 2;
    } else {
        blocked |= 4;
    }

    backoff = vec3_dot(in, normal) * overbounce;
    *(Vec3f *)&change = *normal;
    vec3_scale((Vec3f *)&change, backoff);
    out->x = in->x - change.x;
    out->y = in->y - change.y;
    out->z = in->z - change.z;

    if (out->x > -0.001f && out->x < 0.001f) {
        out->x = 0.0f;
    }
    if (out->y > -0.001f && out->y < 0.001f) {
        out->y = 0.0f;
    }
    if (out->z > -0.001f && out->z < 0.001f) {
        out->z = 0.0f;
    }
    vec3_scale(out, 0.99f);
    return blocked;
}

static __inline__ f32 read_axis_pad(CraftCtrlCfg *cfg, PadSlotRec *pad) {
    if (g_game_paused != 0 || pad->status != 1) {
        return 0.0f;
    } else {
        f32 val = 0.0f;
        if (cfg->negMask != 0 && (pad->btns & cfg->negMask)) {
            val -= cfg->btnScale;
        }
        if (cfg->posMask != 0 && (pad->btns & cfg->posMask)) {
            val += cfg->btnScale;
        }
        if (cfg->axisType != 0) {
            if (cfg->axisType == 0x10000) {
                s8 raw = pad->stick_x;
                f32 dz = ctrl_cfg_get_deadzone_x_cl(cfg) * 128.0f;
                f32 v = (f32)(s32)raw;
                f32 s;
                if (fabsf(v) <= dz) {
                    s = 0.0f;
                } else if (v < 0.0f) {
                    v = (v + dz) / ((127.0f - dz) * 0.6f);
                    s = (v < -1.0f) ? -1.0f : v;
                } else {
                    v = (v - dz) / ((127.0f - dz) * 0.6f);
                    s = (v > 1.0f) ? 1.0f : v;
                }
                if (s != 0.0f) {
                    if (fabsf(s) < 0.55f) {
                        s *= 0.8f;
                    }
                    s *= fabsf(s);
                    val += s * ctrl_cfg_get_sens_x_cl(cfg);
                }
            } else if (cfg->axisType == 0x20000) {
                s8 raw = pad->stick_y;
                f32 dz = ctrl_cfg_get_deadzone_y_cl(cfg) * 128.0f;
                f32 v = (f32)(s32)raw;
                f32 s;
                if (fabsf(v) <= dz) {
                    s = 0.0f;
                } else if (v < 0.0f) {
                    v = (v + dz) / ((127.0f - dz) * 0.6f);
                    s = (v < -1.0f) ? -1.0f : v;
                } else {
                    v = (v - dz) / ((127.0f - dz) * 0.6f);
                    s = (v > 1.0f) ? 1.0f : v;
                }
                if (s != 0.0f) {
                    if (fabsf(s) < 0.55f) {
                        s *= 0.8f;
                    }
                    s *= fabsf(s);
                    val += s * ctrl_cfg_get_sens_y_cl(cfg);
                }
            }
        }
        return val;
    }
}

s32 craft_coll_slide_move(BfnPlayerCraftMgr *craft, u32 idx_2, f32 dt) {

    struct {
        F5Vec3fPadded vel;
        F5Vec3fPadded pos;
        F5Vec3fPadded savedVel;
        F5Vec3fPadded origVel;
        SlidePlanesPad planes;
    } st;
    F5Vec3fPadded nextPos;
    F5Vec3fPadded creaseDir;
    F5Vec3fPadded clipVel;
    F5Vec3fPadded step;
    CraftHitInfoWide hit;
    F5Vec3fPadded modelBounds;
    s32 blocked = 0;
    u32 numPlanes = 0;
    s32 invId = 0xFFFF;
    s32 neg1 = -1;
    s32 skipDmg;
    f32 timeLeft = dt;
    u32 bumpCount;
    s32 _da = 0;
    s32 _db = 0;
    PlayerCraftSlot *player = F5_PTR_GET(craft->slots[idx_2], PlayerCraftSlot);
    PlayerCraftState *ship = F5_PTR_GET(player->ship, PlayerCraftState);

    *(Vec3f *)&st.vel = ship->vel;
    *(Vec3f *)&st.pos = ship->pos;
    *(Vec3f *)&st.savedVel = *(Vec3f *)&st.vel;
    *(Vec3f *)&st.origVel = *(Vec3f *)&st.vel;
    vec3_zero((Vec3f *)&clipVel);
    *(Vec3f *)&modelBounds = hob_inst_get_bounds(F5_PTR_GET(ship->model, BfnHobInst))->center;
    player->flags &= ~0x40000;

    _da ^= g_craft_shore_blocked_alt;
    bumpCount = 0;
    do {
        s32 hitFlag;
        u32 i;
        u32 j;

        *(Vec3f *)&step = *(Vec3f *)&st.vel;
        vec3_scale((Vec3f *)&step, timeLeft);
        if (vec3_dot((Vec3f *)&step, (Vec3f *)&step) < 0.000001f) {
            vec3_zero(&ship->vel);
            coll_check_indoor_actor_overlap(F5_PTR_GET(ship->model, BfnHobInst)->sector_id, craft->actor_ids[idx_2], ship, 2.0f);
            break;
        }

        *(Vec3f *)&nextPos = *(Vec3f *)&st.pos;
        vec3_add((Vec3f *)&nextPos, (Vec3f *)&step);

        if (g_is_indoor_sector_level == 0 && has_flag(player, 0x10000)) {
            vec3_copy(&ship->pos, (Vec3f *)&nextPos);
            ship->vel = *(Vec3f *)&st.vel;
            break;
        }

        if (!in_bounds(st.pos.x, st.pos.z)) {
            vec3_copy(&ship->pos, (Vec3f *)&nextPos);
            break;
        }

        hitFlag = trace_ship(player, (Vec3f *)&st.pos, (Vec3f *)&step, &hit.h);
        {
        Vec3f *posPtr = (Vec3f *)&st.pos;
        HitInfo *hitPtr = &hit.h;
        if (hitFlag == 0) {
            _da ^= g_craft_shore_blocked;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            _db ^= _da;
            _da += _db;
            g_craft_shore_blocked = 0;
            if (g_has_heightmap_terrain != 0 && has_flag(player, 8) && !has_flag(player, 0x100) && !has_flag(player, 0x40000000)) {
                BfnRayHit surf;
                F5Vec3fPadded surfNorm;
                f32 groundY = terrain_get_height_with_water(nextPos.x, nextPos.z, &surf);
                *(Vec3f *)&surfNorm = surf.normal;
                vec3_neg((Vec3f *)&surfNorm);
                if ((u16)surf.type == 1 && surfNorm.y >= 0.8f && (groundY - st.pos.y) < (2.0f * player->hover_height)) {
                    surfNorm.y = 0.0f;
                    if (!vec3_is_near_zero((Vec3f *)&surfNorm, 0.00001f)) {
                        vec3_normalize((Vec3f *)&surfNorm);
                        if (vec3_dot((Vec3f *)&st.vel, (Vec3f *)&surfNorm) < 0.0f) {
                            hit.h.objId = invId;
                            hit.h.t = 0.0f;
                            hit.h.norm = *(Vec3f *)&surfNorm;
                            hit.h.pos = ship->pos;
                            hit.h.dist = 0.0f;
                            hit.h.type = 1;
                            g_craft_shore_blocked = 1;
                            if (st.vel.y < 0.0f) {
                                st.vel.y = 0.0f;
                            }
                        }
                    }
                }
            } else if (has_flag(player, 0x100)) {
                if (craft_check_water_shoreline(ship, (Vec3f *)&st.vel, &hit.h.norm) != 0) {
                    if (vec3_dot((Vec3f *)&st.vel, &hit.h.norm) > 0.0f) {
                        vec3_neg(&hit.h.norm);
                        hit.h.objId = invId;
                        hit.h.t = 0.0f;
                        g_craft_shore_blocked_alt = 1;
                        hit.h.pos = ship->pos;
                        hit.h.dist = 0.0f;
                        hit.h.type = 1;
                        if (st.vel.y < 0.0f) {
                            st.vel.y = 0.0f;
                        }
                    }
                }
            }

            if (g_craft_shore_blocked == 0) {
                if (g_is_indoor_sector_level != 0) {
                    BfnHobInst *m = F5_PTR_GET(ship->model, BfnHobInst);
                    sector_coll_slide_move(m->sector_id, posPtr, (Vec3f *)&nextPos, &m->sector_id, 0.0f, NULL, 1);
                }
                vec3_copy(&ship->pos, (Vec3f *)&nextPos);
                ship->vel = *(Vec3f *)&st.vel;
                break;
            }
        }

        if (g_is_indoor_sector_level != 0 && hit.h.type == 1 && (f64)fabsf(hit.h.norm.y) < 0.9 && hit.h.t != 0.0f) {
            hit.h.norm.y = 0.0f;
            vec3_normalize(&hit.h.norm);
        }

        if (has_bit_byte(player) && hit.h.norm.y > 0.0f && hit.h.t != 0.0f &&
            fabsf(hit.h.norm.x) > 0.0001f && fabsf(hit.h.norm.z) > 0.0001f) {
            hit.h.norm.y = 0.0f;
            vec3_normalize(&hit.h.norm);
            if (st.vel.y < 0.0f) {
                st.vel.y = 0.0f;
            }
        }

        if (hit.h.objId != INVALID_IDX_U16 && hit.h.type == 4 && hit.h.objId != ship->lastObjId) {
            BfnActorEntry *ent;
            CraftDamageMsg ev;
            F5Vec3fPadded dir;
            f32 d;
            s32 dmg;

            ship->lastObjId = hit.h.objId;
            ent = actor_get_entry(hit.h.objId);
            *(Vec3f *)&dir = *(Vec3f *)&st.vel;
            vec3_normalize((Vec3f *)&dir);
            ev.objId = 0xFFFF;
            ev.srcId = craft->actor_ids[idx_2];
            ev.weap = 0xE;
            d = vec3_dot(&hit.h.norm, (Vec3f *)&dir);
            if (d < -0.85f) {
                d = -d;
            } else {
                d = 0.0f;
            }
            ev.dmg = (u16)(u32)d;
            F5_PTR_SET(ev.hit, HitInfo, hitPtr);
            ev.vel = ship->vel;
            vec3_scale(&ev.vel, 20.0f);
            ev.sfx_id = -2;

#ifdef PC_PORT
            /* PC_PORT: Guard ent/ship NULL before reading colliding actor's velocity. */
            if (ent == NULL || F5_PTR_GET(ent->pose, PlayerCraftState) == NULL || vec3_is_zero(&F5_PTR_GET(ent->pose, PlayerCraftState)->vel)) {
#else
            if (vec3_is_zero(&F5_PTR_GET(ent->pose, PlayerCraftState)->vel)) {
#endif
                ev.dmg = 0;
            } else if (ent->ai_sub != 0) {
                f32 pushDot;
                *(Vec3f *)&dir = hit.h.norm;
                pushDot = vec3_dot(&hit.h.norm, &F5_PTR_GET(ent->pose, PlayerCraftState)->vel);
                if (pushDot > 0.0f && vec3_dot((Vec3f *)&st.vel, &hit.h.norm) < 0.0f) {
                    vec3_scale((Vec3f *)&dir, pushDot);
                    add_push(ship, (Vec3f *)&dir, 0.1f, 1, 1);
                }
            }

            actor_send_msg(hit.h.objId, ACTOR_MSG_DAMAGE, &ev);
            if (ev.sfx_id >= 0) {
                sound_play_3d_weapon_sfx(&hit.h.pos, ev.sfx_id);
            }

            dmg = (u16)ev.dmg;
            if (player->flags & 4) {
                if (dmg < 10) {
                    dmg = 10;
                }
                ev.dmg = dmg;
            } else {
                typedef struct {
                    u8 v;
                } U8Wrap;
                ev.dmg = clamp_max(5, dmg);
                if (((U8Wrap *)&g_is_indoor_sector_level)->v != 0) {
                    ev.dmg = 0;
                }
            }

            ev.sfx_id = -2;
            ev.srcId = hit.h.objId;
            actor_send_msg(craft->actor_ids[idx_2], ACTOR_MSG_DAMAGE, &ev);
            if (ev.sfx_id >= 0) {
                sound_play_3d_weapon_sfx(&hit.h.pos, ev.sfx_id);
            }

#ifdef PC_PORT
            /* PC_PORT: Re-check ent after ACTOR_MSG_DAMAGE in case the actor destroyed itself. */
            ent = actor_get_entry(hit.h.objId);
            if (ent != NULL && ent->ai_sub != 0 && ai_get_hp(F5_PTR_GET(ent->ai_sub, void)) <= 0) {
#else
            if (ent->ai_sub != 0 && ai_get_hp(F5_PTR_GET(ent->ai_sub, void)) <= 0) {
#endif
                goto next_bump;
            }
        }

        if (g_is_indoor_sector_level == 0 && g_has_heightmap_terrain == 0) {
            if (hit.h.type == 2 || (hit.h.type == 4 && (player->hover_radii[0] * 10.0f) < hit.h.target_rad)) {
                CraftDamageMsg ev;
                s32 surfId = (s32)hit.h.surfId;
                ev.objId = invId;
                ev.weap = 0x10;
                ev.dmg = (s16)neg1;
                F5_PTR_SET(ev.hit, HitInfo, hitPtr);
                ev.srcId = surfId;
                ev.vel = ship->vel;
                ev.sfx_id = -2;
                vec3_scale(&ev.vel, -20.0f);
                actor_send_msg(((BfnPlayerCraftMgr *)g_player_craft_mgr)->actor_ids[idx_2], ACTOR_MSG_DAMAGE, &ev);
                if (ev.sfx_id >= 0) {
                    sound_play_3d_weapon_sfx(ship, ev.sfx_id);
                }
                if (has_flag(player, 0x100000) || has_flag(player, 0x80000)) {
                    ship->pos = *(Vec3f *)&st.pos;
                    vec3_zero(&ship->vel);
                    break;
                }
            }
        }

        if (g_is_indoor_sector_level == 0 && g_has_heightmap_terrain != 0) {
            if (hit.h.t == 0.0f && hit.h.type == 2) {
                CraftHitInfoPad hit2;
                F5Vec3fPadded tmpPos;
                CollActorPos *node = &F5_PTR(CollActorPos, g_actor_entries)[hit.h.surfId];
                u32 entId;

                f32 rad;
                *(Vec3f *)&tmpPos = *(Vec3f *)&st.pos;
                entId = craft->actor_ids[idx_2];
                tmpPos.y -= 0.5f;
                rad = 2.0f;
                if (world_coll_sphere_sweep(F5_PTR_GET(ship->model, BfnHobInst)->sector_id, entId, (Vec3f *)&tmpPos, (Vec3f *)&step, rad, &hit2.h, 0x1FF) == 0) {
                    ship->pos = *(Vec3f *)&tmpPos;
                    vec3_add(&ship->pos, (Vec3f *)&step);
                    ship->vel = *(Vec3f *)&st.vel;
                    break;
                }
                if (hit.h.t != 0.0f) {
                    F5Vec3fPadded tmpDir;
                    *hitPtr = hit2.h;
                    *(Vec3f *)&tmpDir = *(Vec3f *)&step;
                    vec3_normalize((Vec3f *)&tmpDir);
                    vec3_scale((Vec3f *)&tmpDir, 0.3f);
                    hit.h.t -= 0.3f / vec3_len((Vec3f *)&step);
                    if (hit.h.t < 0.0f) {
                        hit.h.t = 0.0f;
                    }
                } else {
                    f32 invLen;
                    hit.h.norm = *(Vec3f *)&st.pos;
                    vec3_sub(&hit.h.norm, &node->pos);
                    hit.h.norm.y = 0.0f;
                    invLen = 1.0f / sqrtf(hit.h.norm.x * hit.h.norm.x + hit.h.norm.y * hit.h.norm.y + hit.h.norm.z * hit.h.norm.z);
                    vec3_scale(&hit.h.norm, invLen);
                    if (three_component_dot_product(&hit.h.norm, (Vec3f *)&st.vel) > 0.01f) {
                        if (g_is_indoor_sector_level != 0) {
                            BfnHobInst *m = F5_PTR_GET(ship->model, BfnHobInst);
                            sector_coll_slide_move(m->sector_id, posPtr, (Vec3f *)&nextPos, &m->sector_id, 0.0f, NULL, 1);
                        }
                        vec3_copy(&ship->pos, (Vec3f *)&nextPos);
                        ship->vel = *(Vec3f *)&st.vel;
                        break;
                    }
                    *(Vec3f *)&st.vel = hit.h.norm;
                    vec3_mul((Vec3f *)&st.vel, &ship->vel);
                    *(Vec3f *)&st.savedVel = *(Vec3f *)&st.vel;
                }
            } else {
                F5Vec3fPadded tmpDir2;
                *(Vec3f *)&tmpDir2 = *(Vec3f *)&step;
                vec3_normalize((Vec3f *)&tmpDir2);
                vec3_scale((Vec3f *)&tmpDir2, 0.3f);
                hit.h.t -= 0.3f / vec3_len((Vec3f *)&step);
                if (hit.h.t < 0.0f) {
                    hit.h.t = 0.0f;
                }
            }
        }

        skipDmg = 0;
        if ((player->flags & 8) && hit.h.type == 2 && hit.h.norm.y <= -0.9f) {
            skipDmg = 1;
        } else {
            player->flags |= 0x40000;
        }

        if (hit.h.t > 0.0f) {
            F5Vec3fPadded oldPos;
            F5Vec3fPadded normOff;
            F5Vec3fPadded newPos;
            f32 invLen;

            u8 d89;
            vec3_scale((Vec3f *)&step, hit.h.t);
            *(Vec3f *)&normOff = hit.h.norm;
            invLen = 1.0f / sqrtf(normOff.x * normOff.x + normOff.y * normOff.y + normOff.z * normOff.z);
            vec3_scale((Vec3f *)&normOff, invLen);
            *(Vec3f *)&oldPos = *(Vec3f *)&st.pos;
            vec3_scale((Vec3f *)&normOff, 0.01f);
            vec3_add((Vec3f *)&st.pos, (Vec3f *)&step);
            d89 = g_is_indoor_sector_level;
            *(Vec3f *)&newPos = *(Vec3f *)&st.pos;
            numPlanes = 0;
            if (d89 != 0) {
                BfnHobInst *m = F5_PTR_GET(ship->model, BfnHobInst);
                sector_coll_slide_move(m->sector_id, (Vec3f *)&oldPos, (Vec3f *)&newPos, &m->sector_id, 0.0f, NULL, 1);
            }
            *(Vec3f *)&st.savedVel = *(Vec3f *)&st.vel;
        }

        if (numPlanes >= 4U) {
            blocked = 3;
            vec3_copy(&ship->pos, (Vec3f *)&st.pos);
            vec3_zero(&ship->vel);
            break;
        }

        timeLeft -= timeLeft * hit.h.t;
        __builtin_memcpy(&st.planes.p[numPlanes++], &hit.h.norm, sizeof(Vec3f));

        for (i = 0; i < numPlanes; i++) {
            if (has_flag(player, 0x100000) || has_flag(player, 0x80000)) {
                break;
            }
            *(Vec3f *)&clipVel = *(Vec3f *)&st.savedVel;
            if (vec3_dot((Vec3f *)&clipVel, &st.planes.p[i]) < 0.0f) {
                F5Vec3fPadded saved_vel_copy;
                u16 dmg;

                *(Vec3f *)&saved_vel_copy = *(Vec3f *)&st.savedVel;
                dmg = calc_collision_damage(player, (Vec3f *)&st.vel, &hit.h);

                if (dmg != 0 && skipDmg == 0) {
                    CraftDamageMsg ev;
                    ev.objId = 0xFFFF;
                    ev.weap = 0x10;
                    ev.dmg = dmg;
                    ev.srcId = (s32)hit.h.surfId;
                    if (hit.h.type == 1 && has_bit_byte(player)) {
                        ev.dmg = (u16)(u32)((f32)(u16)ev.dmg * 0.05f);
                    }
                    {
                        f32 s = -20.0f;
                        ev.vel = *(Vec3f *)&st.vel;
                        ev.vel.x *= s;
                        F5_PTR_SET(ev.hit, HitInfo, hitPtr);
                        ev.vel.y *= s;
                        ev.sfx_id = -2;
                        ev.vel.z *= s;
                    }
                    actor_send_msg(((BfnPlayerCraftMgr *)g_player_craft_mgr)->actor_ids[idx_2], ACTOR_MSG_DAMAGE, &ev);
                    if (ev.sfx_id >= 0) {
                        sound_play_3d_weapon_sfx(&hit.h.pos, ev.sfx_id);
                    }
                    if (hit.h.type == 2 && (s32)hit.h.surfId != ship->lastSurfId) {
                        ship->lastSurfId = (s32)hit.h.surfId;
                        ev.weap = 0xE;
                        ev.srcId = ship->actor_id;
                        vec3_neg(&ev.vel);
                        static_obj_apply_hit_from_coll(&ev);
                        ev.sfx_id = -2;
                    }
                    if (has_flag(player, 0x100000) || has_flag(player, 0x80000)) {
                        ship->pos = *(Vec3f *)&st.pos;
                        vec3_zero(&ship->vel);
                        break;
                    }
                } else if (g_is_indoor_sector_level != 0 && hit.h.type == 2 && skipDmg == 0 && (s32)hit.h.surfId != ship->lastSurfId) {
                    CraftDamageMsg ev;
                    ship->lastSurfId = (s32)hit.h.surfId;
                    ev.objId = 0xFFFF;
                    ev.weap = 0x10;
                    ev.srcId = ship->actor_id;
                    ev.dmg = (u16)(u32)(2.0f * fabsf(ship->speed));
                    ev.vel = *(Vec3f *)&st.vel;
                    F5_PTR_SET(ev.hit, HitInfo, hitPtr);
                    vec3_scale(&ev.vel, 20.0f);
                    ev.sfx_id = -2;
                    static_obj_apply_hit_from_coll(&ev);
                    if (ev.sfx_id >= 0) {
                        sound_play_3d_weapon_sfx(&hit.h.pos, ev.sfx_id);
                    }
                    ev.srcId = 0xFFFF;
                    ev.dmg = 0;
                    actor_send_msg(((BfnPlayerCraftMgr *)g_player_craft_mgr)->actor_ids[idx_2], ACTOR_MSG_DAMAGE, &ev);
                    if (ev.sfx_id >= 0) {
                        sound_play_3d_weapon_sfx(&hit.h.pos, ev.sfx_id);
                    }
                }

                blocked |= clip_velocity((Vec3f *)&clipVel, &st.planes.p[i], (Vec3f *)&clipVel, 1.2f);
                if (g_is_indoor_sector_level == 0 && !(player->flags & 8) && fabsf(hit.h.norm.y) < 0.8f) {
                    f32 spd = ship->speed;
                    f32 minSpd = player->minSpeed;
                    f32 sp = (spd < minSpd) ? minSpd : spd;
                    clipVel.y = (hit.h.norm.y > 0.0f) ? sp : -sp;
                    ship->slerp_timer = 0.3f;
                }
            }

            for (j = 0; j < numPlanes; j++) {
                if (j != i && vec3_dot((Vec3f *)&clipVel, &st.planes.p[j]) < 0.0f) {
                    break;
                }
            }
            if (j == numPlanes) {
                break;
            }
        }

        if (has_flag(player, 0x100000) || has_flag(player, 0x80000)) {
            break;
        }

        if (i != numPlanes) {
            *(Vec3f *)&st.vel = *(Vec3f *)&clipVel;
            *(Vec3f *)&st.savedVel = *(Vec3f *)&clipVel;
        } else {
            if (numPlanes != 2U) {
                blocked = 3;
                vec3_copy(&ship->pos, (Vec3f *)&st.pos);
                vec3_zero(&ship->vel);
                break;
            }
            creaseDir.x = st.planes.p[0].y * st.planes.p[1].z - st.planes.p[1].y * st.planes.p[0].z;
            creaseDir.y = st.planes.p[1].x * st.planes.p[0].z - st.planes.p[0].x * st.planes.p[1].z;
            creaseDir.z = st.planes.p[0].x * st.planes.p[1].y - st.planes.p[1].x * st.planes.p[0].y;
            vec3_scale((Vec3f *)&creaseDir, vec3_dot((Vec3f *)&creaseDir, (Vec3f *)&st.vel));
            *(Vec3f *)&st.vel = *(Vec3f *)&creaseDir;
        }

        if ((player->flags & 8) && vec3_dot((Vec3f *)&st.vel, (Vec3f *)&st.origVel) < 0.0f) {
            blocked = 3;
            vec3_copy(&ship->pos, (Vec3f *)&st.pos);
            vec3_zero(&ship->vel);
            break;
        }
        }
        next_bump:
        bumpCount++;
    } while (bumpCount < 4U);

    if (bumpCount == 4U) {
        ship->pos = *(Vec3f *)&st.pos;
        ship->vel = *(Vec3f *)&st.vel;
    }

    if (!has_flag(player, 0x40000)) {
        ship->lastObjId = 0xFFFF;
        ship->lastSurfId = 0xFFFF;
    }

    if (has_flag(player, 0x40000) && !(player->flags & 8) && !has_flag(player, 0x10000)) {
        if (vec3_dot(&ship->vel, &ship->vel) < 1.0f) {
            CraftDamageMsg ev;
            ev.objId = 0xFFFF;
            ev.srcId = 0xFFFF;
            ev.weap = 6;
            ev.dmg = 100;
            F5_PTR_SET(ev.hit, HitInfo, NULL);
            ev.vel = ship->vel;
            ev.sfx_id = -2;
            vec3_scale(&ev.vel, -20.0f);
            actor_send_msg(((BfnPlayerCraftMgr *)g_player_craft_mgr)->actor_ids[idx_2], ACTOR_MSG_DAMAGE, &ev);
        }
    }

    if (has_flag(player, 0x100000) || has_flag(player, 0x80000)) {
        return blocked != 0;
    }

    if ((g_is_indoor_sector_level != 0 && (player->flags & 8)) || (player->flags & 0x100)) {
        ship->speed = sqrtf(ship->vel.x * ship->vel.x + ship->vel.z * ship->vel.z);
    } else {
        ship->speed = vec3_len(&ship->vel);
    }

    if ((blocked & 7) && ship->speed > 1.0f) {
        f32 turn = read_axis_pad((CraftCtrlCfg *)craft->ctrl[idx_2], &g_pad_slots[idx_2]);
        s32 doAlign = 1;
        F5Vec3fPadded rightVec;

        if (turn != 0.0f) {
            vec3_cross((Vec3f *)&rightVec, &ship->up, &ship->fwd);
            if (three_component_dot_product((Vec3f *)&rightVec, &ship->vel) > 0.0f) {
                if (turn < 0.0f) {
                    doAlign = 0;
                }
            } else if (turn > 0.0f) {
                doAlign = 0;
            }
        }

        if (doAlign) {
            CraftMotionPad tmpShip;
            CraftMtx34Pad mtx;
            F5Vec4fPadded targetQuat;
            F5Vec4fPadded slerpedQuat;
            f32 invLen;

            tmpShip.m = *(CraftMotion *)ship;
            tmpShip.m.fwd = ship->vel;
            vec3_normalize(&tmpShip.m.fwd);
            if (fabsf(tmpShip.m.fwd.y) > 0.9f) {
                tmpShip.m.fwd.x = ship->fwd.x;
                tmpShip.m.fwd.z = ship->fwd.z;
                vec3_normalize(&tmpShip.m.fwd);
            }
            vec3_cross((Vec3f *)&rightVec, &ship->up, &tmpShip.m.fwd);
            if (g_is_indoor_sector_level == 0 && !(player->flags & 8)) {
                vec3_cross(&tmpShip.m.up, &tmpShip.m.fwd, (Vec3f *)&rightVec);
            } else {
                vec3_cross(&tmpShip.m.fwd, (Vec3f *)&rightVec, &ship->up);
            }
            pose_to_mtx34_scaled(&mtx, &tmpShip, 1.0f);
            matrix_to_quat(&mtx, (Quat *)&targetQuat);
            quat_slerp_step(&ship->quat, (Quat *)&targetQuat, 0.1f, (Quat *)&slerpedQuat);
            ship->targetQuat = *(Quat *)&targetQuat;
            ship->quat = *(Quat *)&slerpedQuat;
            invLen = 1.0f / sqrtf(ship->quat.x * ship->quat.x + ship->quat.y * ship->quat.y +
                                  ship->quat.z * ship->quat.z + ship->quat.w * ship->quat.w);
            if (invLen < 1.0f) {
                ship->quat.x *= invLen;
                ship->quat.y *= invLen;
                ship->quat.z *= invLen;
                ship->quat.w *= invLen;
            }
            update_ship_basis(ship);
        }
    }
    return blocked == 0;
}

static inline void get_world_bounds(Vec3f *minB, Vec3f *maxB, Vec3f *halfSize) {

    BfnTerrainHeader *hdr = F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, BfnTerrainHeader);
    f32 maxX = (((f32)hdr->width - ((BfnTerrainState *)g_terrain_state)->neg_origin.x) * 4.0f) / ((BfnTerrainState *)g_terrain_state)->inv_scale.x - 10.0f;
    f32 minX = (-((BfnTerrainState *)g_terrain_state)->neg_origin.x * 4.0f) / ((BfnTerrainState *)g_terrain_state)->inv_scale.x + 10.0f;
    f32 maxZ = (((f32)hdr->height - ((BfnTerrainState *)g_terrain_state)->neg_origin.z) * 4.0f) / ((BfnTerrainState *)g_terrain_state)->inv_scale.z - 10.0f;
    f32 minZ = (-((BfnTerrainState *)g_terrain_state)->neg_origin.z * 4.0f) / ((BfnTerrainState *)g_terrain_state)->inv_scale.z + 10.0f;
    minB->x = minX;
    minB->y = ((BfnPlayerCraftMgr *)g_player_craft_mgr)->min_y;
    minB->z = minZ;
    maxB->x = maxZ;
    maxB->y = ((BfnPlayerCraftMgr *)g_player_craft_mgr)->max_y;
    maxB->z = maxZ;
    halfSize->x = (maxX - minX) * 0.5f;
    halfSize->y = ((BfnPlayerCraftMgr *)g_player_craft_mgr)->min_y * 0.5f;
    halfSize->z = (maxZ - minZ) * 0.5f;
}

static inline s32 check_bounds(f32 x, f32 z) {
    if (g_has_heightmap_terrain == 0) {
        return 1;
    } else {
        Vec3f minB;
        Vec3f maxB;
        Vec3f halfSize;

        get_world_bounds(&minB, &maxB, &halfSize);
        if (x < minB.x || z < minB.z || x > maxB.x || z > maxB.z) {
            return 0;
        }
        return 1;
    }
}

static inline void clip_velocity_damp(Vec3f *vel, Vec3f *normal, f32 overbounce) {
    f32 backoff;
    Vec3f change;

    backoff = (vel->x * normal->x + vel->y * normal->y + vel->z * normal->z) * overbounce;
    change = *normal;
    change.x *= backoff;
    change.y *= backoff;
    change.z *= backoff;

    vel->x -= change.x;
    vel->y -= change.y;
    vel->z -= change.z;

    if (vel->x > -0.001f && vel->x < 0.001f) {
        vel->x = 0.0f;
    }
    if (vel->y > -0.001f && vel->y < 0.001f) {
        vel->y = 0.0f;
    }
    if (vel->z > -0.001f && vel->z < 0.001f) {
        vel->z = 0.0f;
    }
    vel->x *= 0.8f;
    vel->y *= 0.8f;
    vel->z *= 0.8f;
}

static inline void vec3_copy_u2(Vec3f *dst, Vec3f *src) {
    *dst = *src;
}

static inline void vec3_copy_f(Vec3f *dst, Vec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void vec3_zero_f(Vec3f *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline f32 vec3_dot_xyz(f32 x, f32 y, f32 z, Vec3f *b) {
    return x * b->x + y * b->y + z * b->z;
}

static inline f32 vec3_dot_u2(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline s32 collide_check(u16 vis_id, u32 actor_id, Vec3f *pos, Vec3f *step, f32 rad, CraftHitInfoWide *hit, s32 mask, s32 flag) {

    s32 res = world_coll_sphere_sweep(vis_id, actor_id, pos, step, rad, hit, mask);
    if (flag) {
        return 1;
    }
    return res;
}

s32 actor_coll_slide_move(s32 actor_id, BfnHobInst *model, PlayerCraftState *pose, f32 dt, f32 overbounce) {

    ActorSlideState ms;
    Vec3f end_pos;
    Vec3f crease_vel;
    Vec3f new_vel;
    Vec3f step;
    CraftHitInfoWide hit;
    Vec3f center;
    Vec3f offset;
    CollSphere *sb;
    f32 rad;
    s32 blocked;
    u32 num_planes;
    u32 bump;
    f32 time_left;

    if (vec3_dot_u2(&pose->vel, &pose->vel) < 0.0001f) {
        return 1;
    }

    time_left = dt;
    *(u32 *)&new_vel.x = 0;
    *(u32 *)&new_vel.y = 0;
    *(u32 *)&new_vel.z = 0;

    *(Vec3f *)&ms.vel = pose->vel;
    *(Vec3f *)&ms.pos = pose->pos;
    *(Vec3f *)&ms.saved_vel = *(Vec3f *)&ms.vel;
    *(Vec3f *)&ms.orig_vel = *(Vec3f *)&ms.vel;

    sb = hob_inst_get_bounds(model);
    blocked = 0;
    num_planes = 0;
    bump = 0;
    center = sb->center;
    rad = sb->radius;
    offset = pose->pos;
    *(Vec3f *)&ms.pos = center;
    offset.x -= center.x;
    offset.y -= center.y;
    offset.z -= center.z;

    for (; bump < 4U; bump++) {
        s32 in_bounds;
        u32 i;

        step = *(Vec3f *)&ms.vel;
        step.x *= time_left;
        step.y *= time_left;
        step.z *= time_left;

        if (step.x * step.x + step.y * step.y + step.z * step.z < 0.000001f) {
            break;
        }

        end_pos = *(Vec3f *)&ms.pos;
        end_pos.x += step.x;
        end_pos.y += step.y;
        end_pos.z += step.z;

        in_bounds = check_bounds(ms.pos.x, ms.pos.z);
        if (!in_bounds) {
            end_pos.x += offset.x;
            end_pos.y += offset.y;
            end_pos.z += offset.z;
            vec3_copy_f(&pose->pos, &end_pos);
            break;
        }

        if (collide_check(model->sector_id, actor_id, (Vec3f *)&ms.pos, &step, rad, &hit, 0xFF, 0) == 0) {
            if (g_is_indoor_sector_level != 0) {
                sector_coll_slide_move(model->sector_id, (Vec3f *)&ms.pos, &end_pos, &model->sector_id, 0.0f, 0, 1);
            }
            end_pos.x += offset.x;
            end_pos.y += offset.y;
            end_pos.z += offset.z;
            pose->vel = *(Vec3f *)&ms.vel;
            vec3_copy_f(&pose->pos, &end_pos);
            break;
        }

        if (hit.h.t > 0.0f) {
            Vec3f old_pos;
            Vec3f norm_nudge;
            Vec3f new_pos;
            f32 inv;

            step.x *= hit.h.t;
            step.y *= hit.h.t;
            step.z *= hit.h.t;

            norm_nudge = hit.h.norm;
            inv = 1.0f / sqrtf(norm_nudge.x * norm_nudge.x + norm_nudge.y * norm_nudge.y + norm_nudge.z * norm_nudge.z);
            norm_nudge.x = norm_nudge.x * inv * 0.01f;
            norm_nudge.y = norm_nudge.y * inv * 0.01f;
            norm_nudge.z = norm_nudge.z * inv * 0.01f;

            old_pos = *(Vec3f *)&ms.pos;
            ms.pos.x += step.x;
            ms.pos.y += step.y;
            ms.pos.z += step.z;
            new_pos = *(Vec3f *)&ms.pos;
            num_planes = 0;

            if (g_is_indoor_sector_level != 0) {
                sector_coll_slide_move(model->sector_id, &old_pos, &new_pos, &model->sector_id, 0.0f, 0, 1);
            }
            *(Vec3f *)&ms.saved_vel = *(Vec3f *)&ms.vel;
        }

        if (g_is_indoor_sector_level == 0 && g_has_heightmap_terrain != 0 && hit.h.t == 0.0f) {
            Vec3f push;
            CollActorPos *poly;
            f32 inv1, inv2;

            hit.h.norm = *(Vec3f *)&ms.pos;
            poly = &F5_PTR(CollActorPos, g_actor_entries)[hit.h.surfId];
            hit.h.norm.x -= poly->pos.x;
            hit.h.norm.y -= poly->pos.y;
            hit.h.norm.z -= poly->pos.z;
            hit.h.norm.y = 0.0f;
            inv1 = 1.0f / sqrtf(hit.h.norm.x * hit.h.norm.x + hit.h.norm.y * hit.h.norm.y + hit.h.norm.z * hit.h.norm.z);
            hit.h.norm.x *= inv1;
            hit.h.norm.y *= inv1;
            hit.h.norm.z *= inv1;

            push = hit.h.norm;
            inv2 = 1.0f / sqrtf(push.x * push.x + push.y * push.y + push.z * push.z);
            push.x *= inv2;
            push.y *= inv2;
            push.z *= inv2;
            push.x *= 0.1f;
            push.y *= 0.1f;
            push.z *= 0.1f;

            ms.pos.x += push.x;
            ms.pos.y += push.y;
            ms.pos.z += push.z;
        }

        if (num_planes >= 4U) {
            blocked = 3;
            ms.pos.x += offset.x;
            ms.pos.y += offset.y;
            ms.pos.z += offset.z;
            vec3_copy_f(&pose->pos, (Vec3f *)&ms.pos);
            vec3_zero_f(&pose->vel);
            break;
        }

        time_left -= time_left * hit.h.t;
        __builtin_memcpy(&ms.planes.p[num_planes++], &hit.h.norm, sizeof(Vec3f));

        for (i = 0; i < num_planes; i++) {
            u32 j;
            f32 zero = 0.0f;
            u32 da = i, db = num_planes;
            new_vel = *(Vec3f *)&ms.saved_vel;
            da ^= db;
            db ^= da;
            da ^= db;
            db ^= da;
            da ^= db;
            db ^= da;
            da ^= db;
            db ^= da;
            da ^= db;
            db ^= da;
            if (vec3_dot_u2(&new_vel, &ms.planes.p[i]) < zero) {
                clip_velocity_damp(&new_vel, &ms.planes.p[i], overbounce);
            }
            for (j = 0; j < num_planes; j++) {
                if (j != i) {
                    if (vec3_dot_u2(&new_vel, &ms.planes.p[j]) < 0.0f) {
                        break;
                    }
                }
            }
            if (j == num_planes) {
                break;
            }
        }

        if (i != num_planes) {
            *(Vec3f *)&ms.vel = new_vel;
            *(Vec3f *)&ms.saved_vel = new_vel;
        } else {
            f32 cx, cy, cz, d;
            if (num_planes != 2U) {
                blocked = 3;
                ms.pos.x += offset.x;
                ms.pos.y += offset.y;
                ms.pos.z += offset.z;
                vec3_copy_f(&pose->pos, (Vec3f *)&ms.pos);
                vec3_zero_f(&pose->vel);
                break;
            }
            cx = ms.planes.p[0].y * ms.planes.p[1].z - ms.planes.p[1].y * ms.planes.p[0].z;
            cy = ms.planes.p[1].x * ms.planes.p[0].z - ms.planes.p[0].x * ms.planes.p[1].z;
            cz = ms.planes.p[0].x * ms.planes.p[1].y - ms.planes.p[1].x * ms.planes.p[0].y;
            d = vec3_dot_xyz(cx, cy, cz, (Vec3f *)&ms.vel);
            crease_vel.x = cx * d;
            crease_vel.y = cy * d;
            crease_vel.z = cz * d;
            *(Vec3f *)&ms.vel = crease_vel;
        }
    }

    return blocked == 0;
}

static inline void get_world_bounds_u3(Vec3f *minB, Vec3f *maxB, Vec3f *halfSize) {

    f32 maxX = (((f32)F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, BfnTerrainHeader)->width - ((BfnTerrainState *)g_terrain_state)->neg_origin.x) * 4.0f) / ((BfnTerrainState *)g_terrain_state)->inv_scale.x - 10.0f;
    minB->x = (-((BfnTerrainState *)g_terrain_state)->neg_origin.x * 4.0f) / ((BfnTerrainState *)g_terrain_state)->inv_scale.x + 10.0f;
    maxB->x = (((f32)F5_PTR_GET(((BfnTerrainState *)g_terrain_state)->hdr, BfnTerrainHeader)->height - ((BfnTerrainState *)g_terrain_state)->neg_origin.z) * 4.0f) / ((BfnTerrainState *)g_terrain_state)->inv_scale.z - 10.0f;
    minB->z = (-((BfnTerrainState *)g_terrain_state)->neg_origin.z * 4.0f) / ((BfnTerrainState *)g_terrain_state)->inv_scale.z + 10.0f;
    minB->y = ((BfnPlayerCraftMgr *)g_player_craft_mgr)->min_y;
    maxB->z = maxB->x;
    maxB->y = ((BfnPlayerCraftMgr *)g_player_craft_mgr)->max_y;
    halfSize->x = (maxX - minB->x) * 0.5f;
    halfSize->y = minB->y * 0.5f;
    halfSize->z = (maxB->z - minB->z) * 0.5f;
}

static inline s32 check_bounds_u3(f32 x, f32 z) {
    if (g_has_heightmap_terrain == 0) {
        return 1;
    } else {
        Vec3f minB;
        Vec3f maxB;
        Vec3f halfSize;

        get_world_bounds_u3(&minB, &maxB, &halfSize);
        if (x < minB.x || z < minB.z || x > maxB.x || z > maxB.z) {
            return 0;
        }
        return 1;
    }
}

static inline s32 clip_velocity_u3(Vec3f *vel, Vec3f *normal, f32 overbounce) {
    s32 blocked = 0;
    f32 backoff;
    Vec3f change;

    if ((f64)normal->y <= k_clip_floor_normal_y) {
        blocked |= 1;
    } else if (normal->y == 0.0f) {
        blocked |= 2;
    } else {
        blocked |= 4;
    }

    backoff = (vel->x * normal->x + vel->y * normal->y + vel->z * normal->z) * overbounce;
    change = *normal;
    change.x *= backoff;
    change.y *= backoff;
    change.z *= backoff;

    vel->x -= change.x;
    vel->y -= change.y;
    vel->z -= change.z;

    if (vel->x > -0.001f && vel->x < 0.001f) {
        vel->x = 0.0f;
    }
    if (vel->y > -0.001f && vel->y < 0.001f) {
        vel->y = 0.0f;
    }
    if (vel->z > -0.001f && vel->z < 0.001f) {
        vel->z = 0.0f;
    }
    return blocked;
}

static inline void vec3_copy_u3(Vec3f *dst, Vec3f *src) {
    *dst = *src;
}

static inline void vec3_zero_i(Vec3f *v) {
    *(u32 *)&v->x = 0;
    *(u32 *)&v->y = 0;
    *(u32 *)&v->z = 0;
}

static inline f32 vec3_dot_u3(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

s32 sphere_coll_slide_move(PlayerCraftState *pose, u16 *vis_id_ptr, f32 dt, f32 radius, f32 overbounce) {

    ActorSlideState ms;
    Vec3f end_pos;
    Vec3f crease_vel;
    Vec3f new_vel;
    Vec3f step;
    CraftHitInfoWide hit;
    s32 blocked;
    u32 num_planes;
    u32 bump;
    f32 time_left;

    if (vec3_dot_u3(&pose->vel, &pose->vel) < 0.0001f) {
        return 1;
    }

    blocked = 0;
    num_planes = 0;
    time_left = dt;

    *(u32 *)&new_vel.x = 0;
    *(u32 *)&new_vel.y = 0;
    *(u32 *)&new_vel.z = 0;

    *(Vec3f *)&ms.vel = pose->vel;
    *(Vec3f *)&ms.pos = pose->pos;
    *(Vec3f *)&ms.saved_vel = *(Vec3f *)&ms.vel;
    *(Vec3f *)&ms.orig_vel = *(Vec3f *)&ms.vel;

    for (bump = 0; bump < 4U; bump++) {
        s32 in_bounds;
        s32 hit_res;
        u32 i;

        step = *(Vec3f *)&ms.vel;
        step.x *= time_left;
        step.y *= time_left;
        step.z *= time_left;

        if (step.x * step.x + step.y * step.y + step.z * step.z < 0.000001f) {
            break;
        }

        end_pos = *(Vec3f *)&ms.pos;
        end_pos.x += step.x;
        end_pos.y += step.y;
        end_pos.z += step.z;

        in_bounds = check_bounds_u3(ms.pos.x, ms.pos.z);
        if (!in_bounds) {
            vec3_copy_f(&pose->pos, &end_pos);
            break;
        }

        if (g_is_indoor_sector_level != 0) {
            hit_res = sector_coll_sphere_sweep(*vis_id_ptr, (Vec3f *)&ms.pos, &step, radius, &hit, 0xFF);
        } else {
            hit_res = obb_raycast_terrain_grid((Vec3f *)&ms.pos, &step, radius, &hit, 0xFF);
        }

        if (hit_res == 0) {
            if (g_is_indoor_sector_level != 0) {
                sector_coll_slide_move(*vis_id_ptr, (Vec3f *)&ms.pos, &end_pos, vis_id_ptr, 0.0f, 0, 1);
            }
            vec3_copy_f(&pose->pos, &end_pos);
            pose->vel = *(Vec3f *)&ms.vel;
            break;
        }

        if (hit.h.t > 0.0f) {
            Vec3f old_pos;
            Vec3f norm_nudge;
            Vec3f new_pos;
            f32 inv;

            step.x *= hit.h.t;
            step.y *= hit.h.t;
            step.z *= hit.h.t;

            norm_nudge = hit.h.norm;
            inv = 1.0f / sqrtf(norm_nudge.x * norm_nudge.x + norm_nudge.y * norm_nudge.y + norm_nudge.z * norm_nudge.z);
            norm_nudge.x = norm_nudge.x * inv * 0.01f;
            norm_nudge.y = norm_nudge.y * inv * 0.01f;
            norm_nudge.z = norm_nudge.z * inv * 0.01f;

            old_pos = *(Vec3f *)&ms.pos;
            ms.pos.x += step.x;
            ms.pos.y += step.y;
            ms.pos.z += step.z;
            new_pos = *(Vec3f *)&ms.pos;
            num_planes = 0;

            if (g_is_indoor_sector_level != 0) {
                sector_coll_slide_move(*vis_id_ptr, &old_pos, &new_pos, vis_id_ptr, 0.0f, 0, 1);
            }
            *(Vec3f *)&ms.saved_vel = *(Vec3f *)&ms.vel;
        }

        if (g_is_indoor_sector_level == 0 && g_has_heightmap_terrain != 0 && hit.h.t == 0.0f) {
            Vec3f push;
            CollActorPos *poly;
            f32 inv1, inv2;

            hit.h.norm = *(Vec3f *)&ms.pos;
            poly = &F5_PTR(CollActorPos, g_actor_entries)[hit.h.surfId];
            hit.h.norm.x -= poly->pos.x;
            hit.h.norm.y -= poly->pos.y;
            hit.h.norm.z -= poly->pos.z;
            hit.h.norm.y = 0.0f;
            inv1 = 1.0f / sqrtf(hit.h.norm.x * hit.h.norm.x + hit.h.norm.y * hit.h.norm.y + hit.h.norm.z * hit.h.norm.z);
            hit.h.norm.x *= inv1;
            hit.h.norm.y *= inv1;
            hit.h.norm.z *= inv1;

            push = hit.h.norm;
            inv2 = 1.0f / sqrtf(push.x * push.x + push.y * push.y + push.z * push.z);
            push.x *= inv2;
            push.y *= inv2;
            push.z *= inv2;
            push.x *= 0.1f;
            push.y *= 0.1f;
            push.z *= 0.1f;

            ms.pos.x += push.x;
            ms.pos.y += push.y;
            ms.pos.z += push.z;
        }

        if (num_planes >= 4U) {
            blocked = 3;
            vec3_copy_f(&pose->pos, (Vec3f *)&ms.pos);
            vec3_zero_f(&pose->vel);
            break;
        }

        time_left -= time_left * hit.h.t;
        __builtin_memcpy(&ms.planes.p[num_planes++], &hit.h.norm, sizeof(Vec3f));

        for (i = 0; i < num_planes; i++) {
            u32 j;
            new_vel = *(Vec3f *)&ms.saved_vel;
            if (vec3_dot_u3(&new_vel, &ms.planes.p[i]) < 0.0f) {
                blocked |= clip_velocity_u3(&new_vel, &ms.planes.p[i], overbounce);
            }
            for (j = 0; j < num_planes; j++) {
                if (j != i) {
                    if (vec3_dot_u3(&new_vel, &ms.planes.p[j]) < 0.0f) {
                        break;
                    }
                }
            }
            if (j == num_planes) {
                break;
            }
        }

        if (i != num_planes) {
            *(Vec3f *)&ms.vel = new_vel;
            *(Vec3f *)&ms.saved_vel = new_vel;
        } else {
            f32 cx, cy, cz, d;
            if (num_planes != 2U) {
                blocked = 3;
                vec3_copy_f(&pose->pos, (Vec3f *)&ms.pos);
                vec3_zero_f(&pose->vel);
                break;
            }
            cx = ms.planes.p[0].y * ms.planes.p[1].z - ms.planes.p[1].y * ms.planes.p[0].z;
            cy = ms.planes.p[1].x * ms.planes.p[0].z - ms.planes.p[0].x * ms.planes.p[1].z;
            cz = ms.planes.p[0].x * ms.planes.p[1].y - ms.planes.p[1].x * ms.planes.p[0].y;
            d = vec3_dot_xyz(cx, cy, cz, (Vec3f *)&ms.vel);
            crease_vel.x = cx * d;
            crease_vel.y = cy * d;
            crease_vel.z = cz * d;
            *(Vec3f *)&ms.vel = crease_vel;
        }

        if (vec3_dot_u3((Vec3f *)&ms.vel, (Vec3f *)&ms.orig_vel) < 0.0f) {
            blocked = 3;
            vec3_copy_f(&pose->pos, (Vec3f *)&ms.pos);
            vec3_zero_f(&pose->vel);
            break;
        }
    }

    return blocked == 0;
}

const u32 k_ro_fx_neg_0p8_f64_pad[3] = { 0x00000000U, 0xBFE99999U, 0x9999999AU };

f32 ctrl_cfg_get_deadzone_x_cl(CraftCtrlCfg *cfg_2) {
    return cfg_2->deadzone_x;
}

f32 ctrl_cfg_get_deadzone_y_cl(CraftCtrlCfg *cfg_2) {
    return cfg_2->deadzone_y;
}

f32 ctrl_cfg_get_sens_x_cl(CraftCtrlCfg *cfg_2) {
    return cfg_2->sens_x;
}

f32 ctrl_cfg_get_sens_y_cl(CraftCtrlCfg *cfg_2) {
    return cfg_2->sens_y;
}

s32 coll_clip_velocity(s32 unused_mgr, Vec3f *vel, Vec3f *normal, f32 overbounce) {
    Vec3f proj;
    f32 scale;
    s32 clip_flags;

    if (normal->y <= -0.8) {
        clip_flags = 1;
    } else if (normal->y != 0.0f) {
        clip_flags = 4;
    } else {
        clip_flags = 2;
    }
    scale = ((vel->x * normal->x) + (vel->y * normal->y) + (vel->z * normal->z)) * overbounce;
    proj = *normal;
    proj.x *= scale;
    proj.y *= scale;
    proj.z *= scale;
    vel->x -= proj.x;
    vel->y -= proj.y;
    vel->z -= proj.z;
    if ((vel->x > -0.001f) && (vel->x < 0.001f)) {
        vel->x = 0.0f;
    }
    if ((vel->y > -0.001f) && (vel->y < 0.001f)) {
        vel->y = 0.0f;
    }
    if ((vel->z > -0.001f) && (vel->z < 0.001f)) {
        vel->z = 0.0f;
    }
    return clip_flags;
}

s32 model_coll_sphere_sweep(BfnHobInst *model, void *actor_id, void *start_pos, void *delta, f32 radius, void *out_hit, u32 coll_mask) {

    return world_coll_sphere_sweep(model->sector_id, actor_id, start_pos, delta, radius, out_hit, (u16)coll_mask);
}
