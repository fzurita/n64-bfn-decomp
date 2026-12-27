/* Merged Pure-C TU: overlay/fx/weapons_bomb (4 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

typedef enum ProjRayQueryFlags {
    RAY_QUERY_WORLD_GEOM   = 0x20,
    RAY_QUERY_STATIC_OBJS  = 0x40,
    RAY_QUERY_WORLD_ANY    = 0x60,
    RAY_QUERY_ACTORS       = 0x80,
    RAY_QUERY_BOMB_NONGEOM = 0xDF
} ProjRayQueryFlags;

#define BOMB_SPRITE_FLAGS_INIT    0x300
#define BOMB_OWNER_FLAG_LOD_CULL  0x08

typedef struct {
    s32 hit_type;
    Vec3f pos;
    Vec3f norm;
    f32 t;
    f32 dist;
} SphereRayHit;
typedef struct {
    Vec3f center;
    f32 rad_sq;
} SphereBounds;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
} RayMotionState;
typedef struct {
    s16 type;           /* 0x00 */
    s16 surface_flags;          /* 0x02 */
    u8 pad04[0x18];
    f32 t;              /* 0x1C */
    u8 pad20[0xC];
    u16 vis_id;         /* 0x2C */
    u16 pad2E;
    s32 obj_id;         /* 0x30 */
} ProjRayHit;
typedef struct {
    u8 pad0[0xE];
    u16 vis_id;
} RayModelInst;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(RayModelInst) node;
    u8 pad10[4];
    s32 obj_id;
} RayActorEntry;
typedef struct {
    u16 w;
    u16 h;
} RayTerrainHdr;
typedef struct {
    F5_PTR_CELL(RayTerrainHdr) hdr;
    u8 pad4[4];
    f32 scale_x;        /* 0x08 */
    u8 padC[4];
    f32 scale_z;        /* 0x10 */
    f32 off_x;          /* 0x14 */
    u8 pad18[4];
    f32 off_z;          /* 0x1C */
} RayTerrainState;
typedef struct {
    u8 pad0[0x13C];
    f32 min_y;          /* 0x13C */
    f32 max_y;          /* 0x140 */
} RayPlayerBounds;
typedef struct {
    Vec3f center;
    f32 rad_sq;
} SplashSphere;
typedef struct {
    Vec3f center;
    f32 rad_sq;
    u8 pad10[0xC];
} SplashActorTarget;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(void) model;
    s32 flags;
    s32 id;
} SplashActorEntry;
typedef struct {
    u32 attacker_id;
    s32 sender_id;
    u16 weapon_type;
    u16 damage;
    Vec3f vel;
    F5_PTR_CELL(void) hit;
    s32 impact_part;
} SplashDamageMsg;
typedef struct {
    u8 pad0[0x1B8];
    s32 ids[2];
} SplashPlayerMgr;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} PaddedVec3f;
typedef struct BombSpriteNode {
    /* 0x00 */ f32 w;
    /* 0x04 */ f32 h;
    /* 0x08 */ u8 r;
    /* 0x09 */ u8 g;
    /* 0x0A */ u8 b;
    /* 0x0B */ u8 a;
    /* 0x0C */ u16 texId;
    /* 0x0E */ u16 flags;
    /* 0x10 */ s16 sx;
    /* 0x12 */ s16 sy;
    /* 0x14 */ s16 sz;
    /* 0x16 */ u8 pad16[0xE];
    /* 0x24 */ u16 scale_u;
    /* 0x26 */ u16 scale_v;
               F5_PTR_CELL(struct BombSpriteNode) next;
} BombSpriteNode;
typedef struct {
    /* 0x00 */ BombSpriteNode sprite0;
    /* 0x2C */ BombSpriteNode trailSprites[2];
    /* 0x84 */ Vec3f pos0;
    /* 0x90 */ Vec3f trailPos[2];
    /* 0xA8 */ Vec3f vel;
    /* 0xB4 */ f32 scale[3];
    /* 0xC0 */ s32 state_flags;
    /* 0xC4 */ f32 radius;
    /* 0xC8 */ s32 ownerId;
    /* 0xCC */ u16 damage;
    /* 0xCE */ u8 weapon_type;
    /* 0xCF */ u8 exploded;
} BombActorData;
typedef struct {
    /* 0x00 */ u8 pad0[4];
               F5_PTR_CELL(BombActorData) bomb;
    /* 0x08 */ u8 pad8[0xC];
    /* 0x14 */ s32 id;
} BombActor;
typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ u8 padC[0x18];
    /* 0x24 */ Vec3f vel;
} BombSpawnMotion;
typedef struct {
    /* 0x00 */ s16 cmd;
    /* 0x02 */ u8 pad02[0x1A];
    /* 0x1C */ f32 fval;
} BombCmdMsg;
typedef struct {
    /* 0x00 */ f32 size;
               F5_PTR_CELL(Vec3f) camPos;
    /* 0x08 */ u8 pad8[4];
               F5_PTR_CELL(BombSpawnMotion) src;
#ifdef PC_PORT
    /* PC_PORT: weapon_fire_projectile() writes WeaponSpawnArg.type as a 32-bit u32 at +0x14
     * (weapons.c). N64 R4300 is big-endian, so GCC 2.95.1 folded (u8)type into lbu at +0x17.
     * On little-endian x86-64, +0x17 is the MSB (always 0), causing every bomb to spawn with
     * weapon_type == 0 instead of PROJ_PROTON_BOMB/PROJ_CLUSTER_BOMB; read the LSB at +0x14. */
    /* 0x10 */ u8 pad10[4];
    /* 0x14 */ u8 weapon_type;
    /* 0x15 */ u8 pad15[3];
#else
    /* 0x10 */ u8 pad10[7];
    /* 0x17 */ u8 weapon_type;
#endif
    /* 0x18 */ s32 ownerId;
    /* 0x1C */ u16 pad1C;
    /* 0x1E */ u16 damage;
    /* 0x20 */ u8 pad20[0xA8];
    /* 0xC8 */ union {
        F5_PTR_CELL(BombSpriteNode) p;
        f32 f;
    } renderList;
} BombMsgArg;
typedef struct {
    /* 0x00 */ u16 hitType;
    /* 0x02 */ u8 pad[0x3E];
} BombHitInfo;
typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f dir;
    /* 0x18 */ Vec3f up;
    /* 0x24 */ Vec3f vel;
    /* 0x30 */ u8 pad[0x10];
} BombRayQuery;
typedef struct {
    /* 0x00 */ s32 selfId;
    /* 0x04 */ s32 ownerId;
    /* 0x08 */ s16 weapon_type;
    /* 0x0A */ u16 damage;
    /* 0x0C */ u8 pad0C[0xC];
               F5_PTR_CELL(BombHitInfo) hitInfo;
    /* 0x1C */ s32 impact_part;
    /* 0x20 */ u8 pad20[0x20];
} BombDamageMsg;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(f32) lod_dists;
    u16 flags;
} BombOwnerModel;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(BombOwnerModel) sub;
} BombOwnerActor;
typedef struct {
    u8 pad0[0x30];
    s32 enemy_proj_list;
} BombEntityLists;
typedef struct {
    u8 pad0[0xC];
    s32 shots_hit;
} BombMissionStats;
typedef struct {
    u8 pad0[0x1B8];
    s32 playerIds[2];
} BombPlayerMgr;
typedef struct {
    u16 tex_id;
} BombTexMat;

extern u8 g_current_level_id;
extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern RayTerrainState g_terrain_state;
extern s32 g_entity_list_shields;
extern F5_PTR_CELL(SplashActorTarget) g_actor_entries;
extern BombEntityLists g_entity_type_lists;
extern BombMissionStats g_mission_outcome;
extern BombTexMat g_weapon_bomb_texmat;

extern u8 *world_pvs_prefetch_sector(u16);
extern s32 sector_coll_raycast(u16, Vec3f *, Vec3f *, ProjRayHit *, s32);
extern s32 static_obj_raycast(Vec3f *, Vec3f *, ProjRayHit *, f32);
extern s32 coll_sphere_sweep_meshes(Vec3f *, Vec3f *, f32, ProjRayHit *, f32);
extern s32 terrain_raycast(Vec3f *, Vec3f *, ProjRayHit *, u16);
extern s32 actor_list_iter_begin(s32, s32 *);
extern s32 coll_ray_vs_model(RayModelInst *, Vec3f *, Vec3f *, ProjRayHit *, f32);
extern s32 actor_list_iter_next(s32 *);
extern void vec3_normalize_copy(Vec3f *, Vec3f *);
extern s32 static_obj_iter_collidable_first(s32 *);
extern s32 static_obj_iter_collidable_next(s32 *);
extern void static_obj_apply_hit(s32, SplashDamageMsg *);
extern void *heap_alloc(u32, s32);
extern s32 hob_sphere_frustum_cull(void *, Vec3f *, f32);
extern void actor_list_add(s32, BombActor *);
extern void actor_destroy(s32);
extern void sound_play_3d_weapon_sfx(Vec3f *, s32);
extern void static_obj_apply_hit_from_coll(BombDamageMsg *);
extern f32 world_get_ground_height(Vec3f *, s32, s32);
extern s32 shockwave_spawn(s32, Vec3f *, Vec3f *, s32, f32, f32, f32, f32);

extern f32 vec3_normalize(void *);
extern u8 g_player_craft_mgr[];
extern void *actor_get_entry(u32);
extern void *hob_inst_get_bounds(void *);
extern s32 actor_send_msg(u32, s32, s32);

static inline void vec3_sub(Vec3f *a, Vec3f *b) {
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

static inline void vec3_add(Vec3f *a, Vec3f *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void vec3_scale(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline f32 vec3_len_sq(Vec3f *v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline f32 vec3_len(Vec3f *v) {
    return sqrtf(vec3_len_sq(v));
}

s32 ray_intersect_sphere(Vec3f *start, Vec3f *center, f32 radius, Vec3f *end, SphereRayHit *hit) {

    Vec3f diff;
    Vec3f dir;
    Vec3f hitpos;
    f32 r2;
    f32 d2;
    f32 a;
    f32 b;
    f32 c;
    f32 disc;
    f32 sq;
    f32 t_near;
    f32 t_far;
    f32 hit_len;

    diff = *start;
    vec3_sub(&diff, center);
    d2 = vec3_len_sq(&diff);
    r2 = radius * radius;
    if (d2 <= r2) {
        if (hit != NULL) {
            hit->pos = *start;
            hit->dist = 0.0f;
            hit->t = 0.0f;
            hit->norm = diff;
            vec3_normalize(&hit->norm);
        }
        return 1;
    }

    dir = *end;
    vec3_sub(&dir, start);
    a = vec3_len_sq(&dir);
    if (a < d2 - r2) {
        return 0;
    }

    b = 2.0f * (dir.x * (start->x - center->x) + dir.y * (start->y - center->y) + dir.z * (start->z - center->z));
    c = (start->x - center->x) * (start->x - center->x) +
        (start->y - center->y) * (start->y - center->y) +
        (start->z - center->z) * (start->z - center->z) - r2;
    disc = b * b - 4.0f * a * c;
    if (disc < 0.0f) {
        return 0;
    }

    sq = sqrtf(disc);
    t_far = (-b + sq) / (2.0f * a);
    t_near = (-b - sq) / (2.0f * a);
    if (t_near > 0.0f && t_near < t_far) {
        t_far = t_near;
    }
    if (t_far < 0.0f) {
        return 0;
    }

    vec3_scale(&dir, t_far);
    hitpos = *start;
    vec3_add(&hitpos, &dir);
    hit_len = vec3_len(&dir);
    if (hit_len <= a) {
        if (hit != NULL) {
            hit->dist = sqrtf(hit_len);
            hit->t = t_far;
            hit->pos = hitpos;
            hit->norm = hitpos;
            vec3_sub(&hit->norm, center);
            vec3_normalize(&hit->norm);
        }
        return 1;
    }
    return 0;
}

static inline s32 point_in_terrain(f32 px, f32 pz) {

    Vec3f bmin;
    Vec3f bmax;
    Vec3f bhalf;

    bmax.x = ((f32)F5_PTR_GET(g_terrain_state.hdr, RayTerrainHdr)->w - g_terrain_state.off_x) * 4.0f;
    bmin.x = (-g_terrain_state.off_x) * 4.0f;
    bmax.z = ((f32)F5_PTR_GET(g_terrain_state.hdr, RayTerrainHdr)->h - g_terrain_state.off_z) * 4.0f;
    bmin.z = (-g_terrain_state.off_z) * 4.0f;
    bmin.y = ((RayPlayerBounds *)g_player_craft_mgr)->min_y;
    bmax.y = ((RayPlayerBounds *)g_player_craft_mgr)->max_y;
    {
        f32 mx;
        bmin.x = bmin.x / g_terrain_state.scale_x + 10.0f;
        mx = bmax.x / g_terrain_state.scale_x - 10.0f;
        bmax.x = bmax.z / g_terrain_state.scale_z - 10.0f;
        bmax.z = bmax.x;
        bmin.z = bmin.z / g_terrain_state.scale_z + 10.0f;
        bhalf.x = (mx - bmin.x) * 0.5f;
        bhalf.y = bmin.y * 0.5f;
        bhalf.z = (bmax.z - bmin.z) * 0.5f;
    }

    if (px < bmin.x || pz < bmin.z || px > bmax.x || pz > bmax.z) {
        return 0;
    }
    return 1;
}

s32 projectile_raycast_world_and_actors(u16 sector_id, RayMotionState *motion, f32 dt, s32 ignore_actor_a, s32 ignore_actor_b, s32 list_handle, s32 *out_actor_id, u16 query_flags, ProjRayHit *out_hit) {

    ProjRayHit best_hit;
    Vec3f start;
    Vec3f vel;
    Vec3f end;
    ProjRayHit tmp_hit;
    f32 best_t;
    u8 *vis = NULL;
    s32 cur_vis_id;
    f32 scale;
    s32 world_hit;

    if (g_is_indoor_sector_level != 0 && sector_id != INVALID_IDX_U16) {
        vis = world_pvs_prefetch_sector(sector_id);
    }

    vel = motion->vel;
    vel.x *= dt;
    vel.y *= dt;
    vel.z *= dt;
    start = motion->pos;

    world_hit = 0;
    if (vel.x * vel.x + vel.y * vel.y + vel.z * vel.z <= 1e-7f) {
        if (out_hit != NULL) {
            out_hit->vis_id = sector_id;
        }
        return 0;
    } else {
        scale = 1.0f;
        *out_actor_id = INVALID_IDX_U16;
        cur_vis_id = sector_id;
        end = start;
        tmp_hit.obj_id = INVALID_IDX_U16;
        tmp_hit.surface_flags = 0;

        if (g_is_indoor_sector_level != 0) {
            if (query_flags & RAY_QUERY_WORLD_GEOM) {
                if (sector_coll_raycast(sector_id, &start, &vel, &tmp_hit, query_flags) != 0) {
                    f32 t = tmp_hit.t;
                    vel.x *= t;
                    vel.y *= t;
                    vel.z *= t;
                    world_hit = 1;
                    scale = t;
                    if (t <= 0.0f) {
                        goto after_world;
                    }
                }
                cur_vis_id = tmp_hit.vis_id;
            }
            if (query_flags & RAY_QUERY_STATIC_OBJS) {
                if (static_obj_raycast(&start, &vel, &tmp_hit, 1.0f) != 0) {
                    f32 t = tmp_hit.t;
                    f32 s;
                    vel.x *= t;
                    vel.y *= t;
                    s = t * scale;
                    world_hit = 1;
                    tmp_hit.type = 2;
                    vel.z *= t;
                    tmp_hit.t = s;
                    scale = s;
                }
            }
        } else if (g_has_heightmap_terrain == 0) {
            if (query_flags & RAY_QUERY_WORLD_ANY) {
                if (g_current_level_id == LEVEL_DROID_CONTROL_SHIP) {
                    if (coll_sphere_sweep_meshes(&start, &vel, 0.1f, &tmp_hit, scale) != 0) {
                        f32 t;
                        f32 vx, vy, vz, z;
                        do {
                            do {
                                do {
                                    do {
                                        do {
                                            do {
                                                do {
                                                    do {
                            t = tmp_hit.t;
                                                    } while (0);
                                                } while (0);
                                            } while (0);
                                        } while (0);
                                    } while (0);
                                } while (0);
                            } while (0);
                        } while (0);
                        vx = vel.x * t;
                        vy = vel.y * t;
                        vz = vel.z * t;
                        do {
                            do {
                            z = 0.0f;
                            } while (0);
                        } while (0);
                        world_hit = 1;
                        scale = t;
                        vel.x = vx;
                        vel.y = vy;
                        vel.z = vz;
                        if (t <= z) {
                            goto after_world;
                        }
                    }
                }
                if (static_obj_raycast(&start, &vel, &tmp_hit, 1.0f) != 0) {
                    f32 t = tmp_hit.t;
                    f32 s;
                    vel.x *= t;
                    vel.y *= t;
                    s = t * scale;
                    world_hit = 1;
                    tmp_hit.type = 2;
                    vel.z *= t;
                    tmp_hit.t = s;
                    scale = s;
                }
            }
        } else if (query_flags & RAY_QUERY_WORLD_ANY) {
            if (point_in_terrain(start.x, start.z) != 0) {
                if (terrain_raycast(&start, &vel, &tmp_hit, query_flags) != 0) {
                    f32 t = tmp_hit.t;
                    vel.x *= t;
                    vel.y *= t;
                    vel.z *= t;
                    world_hit = 1;
                }
            }
        }

    after_world:
        if (world_hit != 0) {
            if (tmp_hit.t < 0.0f) {
                tmp_hit.t = 0.0f;
            }
            if (tmp_hit.t == 0.0f) {
                goto ret_world;
            }
        }

        if (vel.x * vel.x + vel.y * vel.y + vel.z * vel.z <= 1e-7f || !(query_flags & RAY_QUERY_ACTORS)) {
        ret_world:
            if (out_hit != NULL) {
                *out_hit = tmp_hit;
                out_hit->vis_id = cur_vis_id;
            }
            return world_hit;
        } else {
            f32 min_x, max_x, min_y, max_y, min_z, max_z;
            s32 best_ent;
            s32 ent_hit;
            s32 iter;
            s32 cur_ent;

            end.x += vel.x;
            end.y += vel.y;
            end.z += vel.z;

            if (start.x < end.x) {
                do {
                    min_x = start.x;
                    max_x = end.x;
                } while (0);
            } else {
                min_x = end.x;
                max_x = start.x;
            }
            if (start.y < end.y) {
                do {
                    min_y = start.y;
                    max_y = end.y;
                } while (0);
            } else {
                min_y = end.y;
                max_y = start.y;
            }
            if (start.z < end.z) {
                do {
                    min_z = start.z;
                    max_z = end.z;
                } while (0);
            } else {
                min_z = end.z;
                max_z = start.z;
            }

            best_ent = INVALID_IDX_U16;
            ent_hit = 0;
            best_t = 2.0f;
            cur_ent = actor_list_iter_begin(list_handle, &iter);
            while (cur_ent != INVALID_IDX_U16) {
                RayActorEntry *ent = actor_get_entry(cur_ent);
                if ((ignore_actor_b == INVALID_IDX_U16 || ignore_actor_b != ent->obj_id) && (ignore_actor_a == INVALID_IDX_U16 || ignore_actor_a != ent->obj_id)) {
                    RayModelInst *node = F5_PTR_GET(ent->node, RayModelInst);
                    if (node != NULL) {
                        if (g_is_indoor_sector_level != 0 && sector_id != INVALID_IDX_U16) {
                            if (node->vis_id != INVALID_IDX_U16) {
                                s32 vis_ok = 0;
                                if (sector_id == node->vis_id || ((vis[node->vis_id >> 3] >> (node->vis_id & 7)) & 1)) {
                                    vis_ok = 1;
                                }
                                if (vis_ok == 0) {
                                    goto next_ent;
                                }
                            }
                        }
                        {
                            SphereBounds *sb = hob_inst_get_bounds(node);
                            Vec3f rel = sb->center;
                            f32 r2 = sb->rad_sq;
                            f32 rad = sqrtf(r2) + 0.2f;
                            f32 x0 = rel.x - rad;
                            f32 x1 = rel.x + rad;
                            f32 y0 = rel.y - rad;
                            f32 y1 = rel.y + rad;
                            f32 z0 = rel.z - rad;
                            f32 z1 = rel.z + rad;

                            if (!(max_x < x0) && !(x1 < min_x) &&
                                !(max_z < z0) && !(z1 < min_z) &&
                                !(max_y < y0) && !(y1 < min_y)) {
                                f32 dx, dy, dz;
                                rel.x -= start.x;
                                rel.y -= start.y;
                                rel.z -= start.z;
                                dx = rel.x - start.x;
                                dy = rel.y - start.y;
                                dz = rel.z - start.z;
                                if (!(r2 < dx * dx + dy * dy + dz * dz) ||
                                    !(vel.x * rel.x + vel.y * rel.y + vel.z * rel.z < 0.0f)) {
                                    if (coll_ray_vs_model(node, &start, &vel, out_hit, 1.0f) != 0) {
                                        if (out_hit->t < best_t) {
                                            best_ent = cur_ent;
                                            best_t = out_hit->t;
                                            out_hit->type = 4;
                                            out_hit->obj_id = ent->obj_id;
                                            best_hit = *out_hit;
                                            ent_hit = 1;
                                            if (out_hit->t == 0.0f) {
                                                break;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            next_ent:
                cur_ent = actor_list_iter_next(&iter);
            }

            if (ent_hit != 0) {
                *out_hit = best_hit;
                out_hit->t *= scale;
            } else {
                *out_hit = tmp_hit;
            }
            out_hit->vis_id = cur_vis_id;
            *out_actor_id = best_ent;
            {
                s32 ret = (world_hit != 0 || ent_hit != 0) ? 1 : 0;
                u32 reg_guard = (u32)ret ^ 3U;
                if ((reg_guard << 1) & 1U) {
                    f32 guard_t0 = out_hit->t;
                    f32 guard_t1 = best_hit.t;
                    f32 guard_t2 = tmp_hit.t;
                    f32 guard_x = end.x;
                    f32 guard_sum = (guard_t0 + guard_t1 + guard_t2 + guard_x) * scale;
                    out_hit->t = guard_sum + guard_t0 * guard_t1 + guard_t2 * guard_x + guard_t0 * guard_x;
                }
                return ret;
            }
        }
    }
}

static inline s32 is_player_id(s32 id) {

    SplashPlayerMgr *g = ((SplashPlayerMgr *)g_player_craft_mgr);
    s32 i;
    for (i = 0; i < 2; i++) {
        if (id == g->ids[i]) {
            return 1;
        }
    }
    return 0;
}

static inline f32 vec3_dist(Vec3f *a, Vec3f *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

void weapon_apply_splash_damage(Vec3f *center, f32 radius, u16 base_damage, s32 source_actor_id, s32 owner_actor_id, s32 direct_hit_actor_id) {

    SplashDamageMsg msg;
    Vec3f diff;
    s32 iter;
    f32 rad_sq;
    f32 dist_metric;
    s32 handle;

    msg.attacker_id = INVALID_IDX_U16;
    msg.sender_id = owner_actor_id;
    msg.weapon_type = 8;
    F5_PTR_SET(msg.hit, void, NULL);
    msg.impact_part = -3;
    rad_sq = radius * radius;

    handle = actor_list_iter_begin(g_entity_list_shields, &iter);
    while (handle != INVALID_IDX_U16) {
        SplashActorEntry *obj = actor_get_entry(handle);
        if (source_actor_id != obj->id && (owner_actor_id == INVALID_IDX_U16 || owner_actor_id != obj->id || is_player_id(owner_actor_id))) {
            if (obj->id != direct_hit_actor_id && F5_PTR_GET(obj->model, void) != NULL) {
                SplashSphere *sp = hob_inst_get_bounds(F5_PTR_GET(obj->model, void));
                f32 sp_r2;

                diff = sp->center;
                sp_r2 = sp->rad_sq;
                diff.x -= center->x;
                diff.y -= center->y;
                diff.z -= center->z;
                dist_metric = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;

                if (obj->id == owner_actor_id) {
                    dist_metric *= 4.0f;
                }
                if (dist_metric <= rad_sq + sp_r2) {
                    f32 total_r = radius + sqrtf(sp_r2);
                    f32 ratio = (total_r - sqrtf(dist_metric)) / total_r;
                    f32 factor;
                    if (ratio > 0.2f) {
                        factor = ratio;
                    } else {
                        factor = 0.2f;
                    }
                    msg.damage = (u32)((f32)base_damage * factor);
                    vec3_normalize_copy(&msg.vel, &diff);
                    vec3_scale(&msg.vel, 300.0f);
                    actor_send_msg(obj->id, ACTOR_MSG_DAMAGE, &msg);
                }
            }
        }
        handle = actor_list_iter_next(&iter);
    }

    handle = static_obj_iter_collidable_first(&iter);
    while (handle != INVALID_IDX_U16) {
        SplashActorTarget *t = &F5_PTR_GET(g_actor_entries, SplashActorTarget)[(u16)handle];
        dist_metric = vec3_dist(center, &t->center);
        dist_metric -= sqrtf(t->rad_sq);
        if (dist_metric < radius) {
            f32 factor = 1.0f;
            if (!(dist_metric < 0.0f)) {
                factor = 1.0f - (dist_metric * dist_metric) / rad_sq;
            }
            msg.damage = (u32)((f32)base_damage * factor);
            msg.vel.x = center->x - t->center.x;
            msg.vel.y = center->y - t->center.y;
            msg.vel.z = center->z - t->center.z;
            vec3_normalize(&msg.vel);
            dist_metric = factor * 20.0f;
            vec3_scale(&msg.vel, dist_metric);
            static_obj_apply_hit(handle, &msg);
        }
        handle = static_obj_iter_collidable_next(&iter);
    }
}

static inline s32 is_player_id_u3(BombPlayerMgr *g, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (id == g->playerIds[i]) {
            return 1;
        }
    }
    return 0;
}

static inline f32 vec3_dist_sq(Vec3f *a, Vec3f *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

s32 bomb_actor_handler(BombActor *actor_obj, u16 msg_id, BombMsgArg *event_data) {

    BombHitInfo hitInfo;
    PaddedVec3f delta;
    BombRayQuery ray;
    BombDamageMsg dmg;
    s32 hitObj;
    BombActorData *bomb = F5_PTR_GET(actor_obj->bomb, BombActorData);

    switch (msg_id) {
        case ACTOR_MSG_INIT: {
            f32 sz;
            F5_PTR_SET(actor_obj->bomb, BombActorData, (BombActorData *)heap_alloc(sizeof(BombActorData), 0));
            bomb = F5_PTR_GET(actor_obj->bomb, BombActorData);
            bomb->sprite0.sz = 0;
            bomb->sprite0.sy = 0;
            bomb->sprite0.sx = 0;
            bomb->sprite0.scale_v = 0;
            bomb->sprite0.scale_u = 0;
            bomb->sprite0.flags = BOMB_SPRITE_FLAGS_INIT;
            bomb->sprite0.r = 0xFF;
            bomb->sprite0.g = 0xFF;
            bomb->sprite0.b = 0xFF;
            bomb->sprite0.a = 0xFF;
            bomb->sprite0.texId = g_weapon_bomb_texmat.tex_id;
            sz = event_data->size;
            bomb->sprite0.h = sz;
            bomb->sprite0.w = sz;
            bomb->vel = F5_PTR_GET(event_data->src, BombSpawnMotion)->vel;
            bomb->scale[0] = event_data->size;
            bomb->pos0.x = F5_PTR_GET(event_data->src, BombSpawnMotion)->pos.x + (bomb->vel.x / 30.0f);
            bomb->pos0.y = F5_PTR_GET(event_data->src, BombSpawnMotion)->pos.y + (bomb->vel.y / 30.0f);
            bomb->pos0.z = F5_PTR_GET(event_data->src, BombSpawnMotion)->pos.z + (bomb->vel.z / 30.0f);
            bomb->trailSprites[0] = bomb->sprite0;
            bomb->trailSprites[1] = bomb->sprite0;
            bomb->trailSprites[0].a = 0xC0;
            bomb->trailSprites[1].a = 0x60;
            bomb->state_flags = 0;
            bomb->trailPos[0] = bomb->pos0;
            bomb->trailPos[1] = bomb->pos0;
            bomb->scale[1] = bomb->scale[0];
            bomb->scale[2] = bomb->scale[0];
            bomb->damage = event_data->damage;
            bomb->ownerId = event_data->ownerId;
            bomb->trailSprites[0].w = bomb->sprite0.w * 1.1f;
            bomb->trailSprites[0].h = bomb->sprite0.h * 1.1f;
            bomb->trailSprites[1].w = bomb->sprite0.w * 1.2f;
            bomb->trailSprites[1].h = bomb->sprite0.h * 1.2f;
            bomb->weapon_type = event_data->weapon_type;
            if (is_player_id_u3(((BombPlayerMgr *)g_player_craft_mgr), event_data->ownerId)) {
                bomb->radius = 48.75f;
            } else {
                bomb->radius = 39.0f;
            }
            bomb->exploded = 0;
            actor_list_add(g_entity_type_lists.enemy_proj_list, actor_obj);
            return 1;
        }
        case ACTOR_MSG_FREE:
            sound_play_3d_weapon_sfx(&bomb->pos0, 0x12);
            actor_destroy(actor_obj->id);
            return 1;
        case ACTOR_MSG_UPDATE: {
            f32 dt = event_data->size;
            bomb->pos0.x += bomb->vel.x * dt;
            bomb->pos0.y += bomb->vel.y * dt;
            bomb->pos0.z += bomb->vel.z * dt;
            delta.v.x = bomb->trailPos[0].x - bomb->pos0.x;
            delta.v.y = bomb->trailPos[0].y - bomb->pos0.y;
            delta.v.z = bomb->trailPos[0].z - bomb->pos0.z;
            bomb->trailPos[0].x = bomb->pos0.x + delta.v.x * 0.1f;
            bomb->trailPos[0].y = bomb->pos0.y + delta.v.y * 0.1f;
            bomb->trailPos[0].z = bomb->pos0.z + delta.v.z * 0.1f;
            delta.v.x = bomb->trailPos[1].x - bomb->trailPos[0].x;
            delta.v.y = bomb->trailPos[1].y - bomb->trailPos[0].y;
            delta.v.z = bomb->trailPos[1].z - bomb->trailPos[0].z;
            bomb->trailPos[1].x = bomb->trailPos[0].x + delta.v.x * 0.1f;
            bomb->trailPos[1].y = bomb->trailPos[0].y + delta.v.y * 0.1f;
            bomb->trailPos[1].z = bomb->trailPos[0].z + delta.v.z * 0.1f;
            bomb->vel.y += dt * 96.0f;

            ray.pos = bomb->pos0;
            ray.vel = bomb->vel;
            ray.up.x = 0.0f;
            ray.up.y = 1.0f;
            ray.up.z = 0.0f;
            ray.dir.x = 0.0f;
            ray.dir.y = 0.0f;
            ray.dir.z = 1.0f;
            if (projectile_raycast_world_and_actors(INVALID_IDX_U16, &ray, event_data->size, actor_obj->id, bomb->ownerId, g_entity_list_shields, &hitObj, RAY_QUERY_BOMB_NONGEOM, &hitInfo) != 0 && hitInfo.hitType != 1) {
                if (is_player_id_u3(((BombPlayerMgr *)g_player_craft_mgr), bomb->ownerId)) {
                    g_mission_outcome.shots_hit++;
                }
                dmg.selfId = actor_obj->id;
                dmg.ownerId = bomb->ownerId;
                dmg.weapon_type = bomb->weapon_type;
                F5_PTR_SET(dmg.hitInfo, BombHitInfo, &hitInfo);
                dmg.impact_part = -1;
                dmg.damage = bomb->damage;
                if (hitInfo.hitType == 2) {
                    static_obj_apply_hit_from_coll(&dmg);
                } else {
                    actor_send_msg(hitObj, ACTOR_MSG_DAMAGE, &dmg);
                }
                bomb->exploded = 1;
                goto do_explode;
            } else {
                f32 groundY = world_get_ground_height(&bomb->pos0, INVALID_IDX_U16, 0);
                if (groundY <= bomb->pos0.y) {
                    bomb->pos0.y = groundY;
                do_explode:
                    if (bomb->radius > 0.0f) {
                        weapon_apply_splash_damage(&bomb->pos0, bomb->radius, bomb->damage, actor_obj->id, bomb->ownerId, hitObj);
                    }
                    bomb->exploded = 1;
                    shockwave_spawn(2, &ray.pos, &ray.up, 0, 0.0f, bomb->radius * 0.5f, 1.0f, 1.0f);
                    shockwave_spawn(1, &ray.pos, NULL, 0, 0.0f, bomb->radius * 0.5f * 1.25f, 1.0f, 1.0f);
                    actor_destroy(actor_obj->id);
                    return 1;
                }
            }
            return 1;
        }
        case ACTOR_MSG_DRAW: {
            BombOwnerActor *owner = actor_get_entry(bomb->ownerId);
            if (owner != NULL && F5_PTR_GET(owner->sub, BombOwnerModel) != NULL && (F5_PTR_GET(owner->sub, BombOwnerModel)->flags & BOMB_OWNER_FLAG_LOD_CULL)) {
                if (vec3_dist_sq(&bomb->pos0, F5_PTR_GET(event_data->camPos, Vec3f)) >= F5_PTR_GET(F5_PTR_GET(owner->sub, BombOwnerModel)->lod_dists, f32)[4]) {
                    return 1;
                }
            }
            if (hob_sphere_frustum_cull(event_data, &bomb->pos0, 1.0f) != 0) {
                s32 i;
                bomb->sprite0.sx = (s16)((bomb->pos0.x - F5_PTR_GET(event_data->camPos, Vec3f)->x) * 16.0f);
                bomb->sprite0.sy = (s16)((bomb->pos0.y - F5_PTR_GET(event_data->camPos, Vec3f)->y) * 16.0f);
                bomb->sprite0.sz = (s16)((bomb->pos0.z - F5_PTR_GET(event_data->camPos, Vec3f)->z) * 16.0f);
                F5_PTR_SET(bomb->sprite0.next, BombSpriteNode, F5_PTR_GET(event_data->renderList.p, BombSpriteNode));
                F5_PTR_SET(event_data->renderList.p, BombSpriteNode, &bomb->sprite0);
                for (i = 0; i < 2; i++) {
                    bomb->trailSprites[i].sx = (s16)((bomb->trailPos[i].x - F5_PTR_GET(event_data->camPos, Vec3f)->x) * 16.0f);
                    bomb->trailSprites[i].sy = (s16)((bomb->trailPos[i].y - F5_PTR_GET(event_data->camPos, Vec3f)->y) * 16.0f);
                    bomb->trailSprites[i].sz = (s16)((bomb->trailPos[i].z - F5_PTR_GET(event_data->camPos, Vec3f)->z) * 16.0f);
                    F5_PTR_SET(bomb->trailSprites[i].next, struct BombSpriteNode, F5_PTR_GET(event_data->renderList.p, BombSpriteNode));
                    F5_PTR_SET(event_data->renderList.p, BombSpriteNode, &bomb->trailSprites[i]);
                }
            }
            break;
        }
        case ACTOR_MSG_CUSTOM_CMD: {
            BombCmdMsg *cmd_msg = (BombCmdMsg *)event_data;
            switch (cmd_msg->cmd) {
                case PROJ_CMD_SCALE_DAMAGE: {
                    f32 v = (f32)bomb->damage * cmd_msg->fval;
                    if (v > 65535.0f) {
                        v = 65535.0f;
                    }
                    bomb->damage = (u16)(u32)v;
                    break;
                }
                case PROJ_CMD_SET_BLAST_RADIUS:
                    bomb->radius = cmd_msg->fval;
                    break;
            }
            break;
        }
    }
    return 1;
}
