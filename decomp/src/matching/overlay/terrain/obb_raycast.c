/* Merged Pure-C TU: overlay/terrain/obb_raycast (4 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

#define OBB_SCRIPT_FLAG_WORD_MASK 3
#define OBB_SCRIPT_FLAG_BIT_MASK  0x1F
#define OBB_SCRIPT_FLAG_MAX_IDX   0x7F
#define OBB_SCRIPT_FLAG_MAX_IDX_U 0x7FU
#define OBB_SCRIPT_DIFF_BASE      0x80
#define OBB_OBJ_FLAG_ACTIVE       1
#define OBB_CELL_OBJ_ID_MASK      0xFFF
#define OBB_CELL_MASK_POS_Z       0x1000
#define OBB_CELL_MASK_NEG_X       0x2000
#define OBB_CELL_MASK_NEG_Z       0x4000
#define OBB_CELL_MASK_POS_X       0x8000
#define OBB_RAY_FLAG_HIT_POS      0x01
#define OBB_RAY_FLAG_HIT_NORMAL   0x02
#define OBB_RAY_FLAG_NORM_UNIT    0x04
#define OBB_RAY_FLAG_HIT_DIST     0x08

typedef struct {
    Vec3f v;
    u8 pad[0x34];
} Vec3Pad;
typedef struct {
    f32 f[3];
    u8 pad[0x34];
} Float3Pad;
typedef struct {
    Vec3f pos;
    f32 radSq;
    u8 pad10[0x06];
    u8 flags;
    u8 cond_flag;
    u8 pad18[0x04];
} ObjEntry;
typedef struct {
    Vec3f center;
    f32 halfExt[3];
    Vec3f axis[3];
} Obb;
typedef struct {
    s16 hit_type;
    s16 actor_id;
    Vec3f hitPos;
    Vec3f normal;
    f32 t;
    f32 dist;
} HitInfo;
typedef struct {
    f32 x, y, z;
} ObbVec3f;
typedef struct {
    u32 hdr_ptr;
    F5_PTR_CELL(u16) list;
} ObbCellGrid;
typedef struct {
    u8 pad0[0x16];
    u8 flags;   /* 0x16 */
    u8 cond;    /* 0x17 */
    u8 pad18[4];
} ObbActorEntry;
typedef struct {
    ObbVec3f center;   /* 0x00 */
    f32 half[3];    /* 0x0C */
    ObbVec3f axis[3];  /* 0x18 */
} ObbBox;
typedef struct {
    s16 type;       /* 0x00 */
    s16 obj_id;     /* 0x02 */
    ObbVec3f pos;      /* 0x04 */
    ObbVec3f norm;     /* 0x10 */
    f32 t;          /* 0x1C */
    f32 dist;       /* 0x20 */
} ObbHitResult;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} GridVec3f;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[0x34];
} GridVec3Pad;
typedef struct {
    u16 list_off;
    u8 pad2[0x12];
} GridCellHead;
typedef struct {
    u16 list_off;
    u16 grid_h_pad;
    u16 w;
    u16 h;
    u8 pad8[0x4C];
    F5_PTR_CELL(GridCellHead) cells;
} GridTerrainHdr;
typedef struct {
    F5_PTR_CELL(GridTerrainHdr) hdr;
    u32 flags;
    GridVec3f scale;
    GridVec3f offset;
} GridTerrainCfg;

extern f32 vec3_length(Vec3f *);
extern s32 ai_difficulty_to_index(s32);

extern F5Ptr32 g_actor_entries;
extern u32 static_obj_get_cached_obbs(s32, void *);
extern u32 g_terrain_state[];

s32 obb_sweep_sphere_edges(f32 *local_origin, f32 *local_dir, f32 radius, f32 *half_ext, f32 *out_hit_pt, f32 *inout_t, s32 *out_face) {
    f32 clamped[16];
    f32 hit_pos[16];
    s32 free_axis;
    s32 outside;
    s32 i;
    f32 best_t;
    f32 b;
    f32 c;
    f32 a;
    f32 disc;
    f32 t;
    f32 d;

    free_axis = -1;
    outside = 0;
    best_t = 0.0f;
    for (i = 0; i < 3; i++) {
        f32 p = local_origin[i] + ((*inout_t) * local_dir[i]);
        hit_pos[i] = p;
        if (p > half_ext[i]) {
            clamped[i] = half_ext[i];
            outside++;
        } else if (p < (-half_ext[i])) {
            clamped[i] = -half_ext[i];
            outside++;
        } else {
            free_axis = i;
        }
    }

    if (outside < 2) {
        return 1;
    }
    if ((*out_face) == 0) {
        f32 dist_sq = 0.0f;
        for (i = 0; i < 3; i++) {
            if (i != free_axis) {
                f32 delta = local_origin[i] - clamped[i];
                dist_sq += delta * delta;
            }
        }

        if (dist_sq <= (radius * radius)) {
            return 1;
        }
    }
    if (outside == 3) {
        for (i = 0; i < 3; i++) {
            if (local_dir[i] != 0.0f) {
                t = (clamped[i] - hit_pos[i]) / local_dir[i];
                if ((t >= 0.0f) && ((free_axis == (-1)) || (t < best_t))) {
                    best_t = t;
                    free_axis = i;
                }
            }
        }

        for (i = 0; i < 3; i++) {
            d = local_origin[i] - clamped[i];
            if (i == 0) {
                c = d * d;
                b = d * local_dir[i];
                a = local_dir[i] * local_dir[i];
            } else {
                c += d * d;
                b += d * local_dir[i];
                a += local_dir[i] * local_dir[i];
            }
        }

        if (b >= 0.0f) {
            return 0;
        }
        disc = (b * b) - (a * (c - (radius * radius)));
        best_t += *inout_t;
        if (disc >= 0.0f) {
            f32 best_proj = -((a * best_t) + b);
            if ((best_proj <= 0.0f) || ((best_proj * best_proj) <= disc)) {
                free_axis = -1;
                goto hit;
            }
        }
        clamped[free_axis] = -clamped[free_axis];
    } else {
        clamped[free_axis] = (local_dir[free_axis] > 0.0f) ? (half_ext[free_axis]) : (-half_ext[free_axis]);
    }
    for (i = 0; i < 3; i++) {
        if (i != free_axis) {
            d = local_origin[i] - clamped[i];
            if ((i == 0) || ((i == 1) && (free_axis == 0))) {
                c = d * d;
                b = d * local_dir[i];
                a = local_dir[i] * local_dir[i];
            } else {
                c += d * d;
                b += d * local_dir[i];
                a += local_dir[i] * local_dir[i];
            }
        }
    }

    if (b >= 0.0f) {
        return 0;
    }
    disc = (b * b) - (a * (c - (radius * radius)));
    if (disc >= 0.0f) {
        if (local_dir[free_axis] != 0.0f) {
            f32 edge_proj;
            t = ((clamped[free_axis] - hit_pos[free_axis]) / local_dir[free_axis]) + (*inout_t);
            edge_proj = -((a * t) + b);
            if ((edge_proj <= 0.0f) || ((edge_proj * edge_proj) <= disc)) {
                f32 best_proj = -((a * best_t) + b);
                if (!(best_proj >= 0.0f) || !(disc <= (best_proj * best_proj))) {
                    return 0;
                }
            } else {
                d = local_origin[free_axis] - clamped[free_axis];
                c += d * d;
                b += d * local_dir[free_axis];
                a += local_dir[free_axis] * local_dir[free_axis];
                disc = (b * b) - (a * (c - (radius * radius)));
                if (!(disc >= 0.0f)) {
                    return 0;
                }
                free_axis = -1;
            }
        }
    } else {
        return 0;
    }
hit:
    best_t = ((-b) - sqrtf(disc)) / a;

    if (best_t > 1.0f) {
        return 0;
    }
    *inout_t = best_t;
    *out_face = 4;
    for (i = 0; i < 3; i++) {
        if (i != free_axis) {
            out_hit_pt[i] = clamped[i];
        } else {
            out_hit_pt[i] = local_origin[i] + (best_t * local_dir[i]);
        }
    }

    return 1;
}

static inline s32 check_vis(u8 flag) {
    extern u32 g_script_flags[];

    if ((u32)(flag - 1) < OBB_SCRIPT_FLAG_MAX_IDX) {
        return (g_script_flags[(flag >> 5) & OBB_SCRIPT_FLAG_WORD_MASK] & (1 << (flag & OBB_SCRIPT_FLAG_BIT_MASK))) != 0;
    }
    return ai_difficulty_to_index(flag - OBB_SCRIPT_DIFF_BASE);
}

static inline s32 slab_test(f32 p, f32 d, f32 e, f32 *tmin, f32 *tmax, s32 axis, s32 *face) {
    f32 t_pos, t_neg;
    if (d == 0.0f) {
        if (p <= e && -e <= p) {
            return 1;
        }
        return 0;
    }
    t_pos = (e - p) / d;
    if (d < 0.0f) {
        if (t_pos > *tmax) {
            return 0;
        }
        if (t_pos > *tmin) {
            *tmin = t_pos;
            *face = axis + 1;
        }
        t_neg = (-e - p) / d;
        if (t_neg < *tmin) {
            return 0;
        }
        if (t_neg < *tmax) {
            *tmax = t_neg;
        }
        return 1;
    } else {
        if (t_pos < *tmin) {
            return 0;
        }
        if (t_pos < *tmax) {
            *tmax = t_pos;
        }
        t_neg = (-e - p) / d;
        if (t_neg > *tmax) {
            return 0;
        }
        if (t_neg > *tmin) {
            *tmin = t_neg;
            *face = -(axis + 1);
        }
        return 1;
    }
}

static inline void vec3_madd_out(Vec3f *dst, Vec3f *a, Vec3f *b, f32 s) {
    dst->x = a->x + s * b->x;
    dst->y = a->y + s * b->y;
    dst->z = a->z + s * b->z;
}

static inline void vec3_sub_out(Vec3f *dst, Vec3f *a, Vec3f *b) {
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static inline void vec3_copy_f(Vec3f *dst, Vec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void vec3_neg_out(Vec3f *dst, Vec3f *src) {
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
}

static inline void vec3_norm_inline(Vec3f *v) {
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static inline f32 vec3_dot(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline f32 vec3_dot_x(Vec3f *a, f32 bx, Vec3f *b) {
    return a->x * bx + a->y * b->y + a->z * b->z;
}

s32 obb_raycast_actor(s32 object_id, Vec3f *origin, Vec3f *dir, f32 radius, f32 max_t, HitInfo *out_hit, u16 flags) {

    f32 half_ext[3];
    f32 hit_pt[3];
    f32 local_pos[3];
    f32 local_dir[3];
    Vec3f rel_pos;
    Vec3f diff;
    Obb *obbs;
    f32 tmin;
    s32 face;
    ObjEntry *entry = &F5_PTR(ObjEntry, g_actor_entries)[object_id];
    s32 hit_idx;
    s32 hit_face;
    s32 hit;
    f32 best_t;
    s32 num_obbs;
    s32 i;
    s32 j;
    Obb *obb;

    if (!((entry->flags ^ OBB_OBJ_FLAG_ACTIVE) & OBB_OBJ_FLAG_ACTIVE)) {
        if (entry->cond_flag != 0 && check_vis(entry->cond_flag) != 0) {
            return 0;
        }
        {
            f32 dx = origin->x - entry->pos.x;
            f32 dy = origin->y - entry->pos.y;
            f32 dz = origin->z - entry->pos.z;
            tmin = sqrtf(dx * dx + dy * dy + dz * dz);
        }
        if (vec3_length(dir) + radius + sqrtf(entry->radSq) < tmin) {
            return 0;
        }
    } else {
        return 0;
    }

    best_t = max_t;
    tmin = 0.0f;
    hit = 0;
    num_obbs = static_obj_get_cached_obbs(object_id, &obbs);
    obb = obbs;
    for (i = 0; i < num_obbs; i++, obb++) {
        f32 saved_t = best_t;
        f32 cur_tmin;

        rel_pos.x = origin->x - obb->center.x;
        rel_pos.y = origin->y - obb->center.y;
        rel_pos.z = origin->z - obb->center.z;
        face = 0;

        {
            f32 dir_x = dir->x;
            for (j = 0, cur_tmin = tmin; j < 3; j++) {
                f32 *ext = &obb->halfExt[j];
                local_pos[j] = vec3_dot(&obb->axis[j], &rel_pos);
                local_dir[j] = vec3_dot_x(&obb->axis[j], dir_x, dir);
                half_ext[j] = *ext;
                if (!slab_test(local_pos[j], local_dir[j], half_ext[j] + radius, &cur_tmin, &best_t, j, &face)) {
                    break;
                }
            }
        }
        tmin = cur_tmin;
        if (j == 3 && obb_sweep_sphere_edges(local_pos, local_dir, radius, half_ext, hit_pt, &tmin, &face) != 0) {
            best_t = tmin;
            hit = 1;
            hit_idx = i;
            hit_face = face;
        } else {
            best_t = saved_t;
        }
        tmin = 0.0f;
    }

    if (hit != 0) {
        out_hit->t = best_t;
        if (flags & OBB_RAY_FLAG_HIT_POS) {
            vec3_madd_out(&out_hit->hitPos, origin, dir, best_t);
        }
        if (flags & OBB_RAY_FLAG_HIT_DIST) {
            vec3_sub_out(&diff, &out_hit->hitPos, origin);
            out_hit->dist = sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        }
        out_hit->hit_type = 2;
        out_hit->actor_id = object_id;
        if (flags & OBB_RAY_FLAG_HIT_NORMAL) {
            obb = &obbs[hit_idx];
            if (hit_face == 0 || hit_face == 4) {
                if (hit_face == 0) {
                    vec3_copy_f(&out_hit->normal, dir);
                } else {
                    local_pos[0] = obb->axis[0].x * hit_pt[0] + obb->axis[1].x * hit_pt[1] + obb->axis[2].x * hit_pt[2];
                    local_pos[1] = obb->axis[0].y * hit_pt[0] + obb->axis[1].y * hit_pt[1] + obb->axis[2].y * hit_pt[2];
                    local_pos[2] = obb->axis[0].z * hit_pt[0] + obb->axis[1].z * hit_pt[1] + obb->axis[2].z * hit_pt[2];
                    local_pos[0] += obb->center.x;
                    local_pos[1] += obb->center.y;
                    local_pos[2] += obb->center.z;
                    out_hit->normal.x = out_hit->hitPos.x - local_pos[0];
                    out_hit->normal.y = out_hit->hitPos.y - local_pos[1];
                    out_hit->normal.z = out_hit->hitPos.z - local_pos[2];
                }
                if (flags & OBB_RAY_FLAG_NORM_UNIT) {
                    vec3_norm_inline(&out_hit->normal);
                }
            } else if (hit_face > 0) {
                j = hit_face - 1;
                vec3_copy_f(&out_hit->normal, &obb->axis[j]);
            } else {
                j = -hit_face - 1;
                vec3_neg_out(&out_hit->normal, &obb->axis[j]);
            }
        }
    }
    return hit;
}

static inline void obb_vec3_copy(ObbVec3f *dst, ObbVec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void obb_vec3_neg(ObbVec3f *dst, ObbVec3f *src) {
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
}

static inline void obb_vec3_madd(ObbVec3f *dst, ObbVec3f *a, ObbVec3f *b, f32 s) {
    dst->x = a->x + s * b->x;
    dst->y = a->y + s * b->y;
    dst->z = a->z + s * b->z;
}

static inline void obb_vec3_sub(ObbVec3f *dst, ObbVec3f *a, ObbVec3f *b) {
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static inline f32 obb_vec3_len(ObbVec3f *v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void obb_vec3_norm(ObbVec3f *v) {
    f32 inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static inline f32 obb_vec3_dot(ObbVec3f *a, ObbVec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline f32 obb_vec3_dot_dir(ObbVec3f *a, f32 bx, ObbVec3f *b) {
    return a->x * bx + a->y * b->y + a->z * b->z;
}

static inline s32 obb_slab_test(f32 p, f32 d, f32 e, f32 *tmin, f32 *tmax, s32 axis, s32 *face) {
    f32 t_pos, t_neg;
    if (d == 0.0f) {
        if (p <= e && -e <= p) {
            return 1;
        }
        return 0;
    }
    t_pos = (e - p) / d;
    if (d < 0.0f) {
        if (t_pos > *tmax) {
            return 0;
        }
        if (t_pos > *tmin) {
            *tmin = t_pos;
            *face = axis + 1;
        }
        t_neg = (-e - p) / d;
        if (t_neg < *tmin) {
            return 0;
        }
        if (t_neg < *tmax) {
            *tmax = t_neg;
        }
        return 1;
    } else {
        if (t_pos < *tmin) {
            return 0;
        }
        if (t_pos < *tmax) {
            *tmax = t_pos;
        }
        t_neg = (-e - p) / d;
        if (t_neg > *tmax) {
            return 0;
        }
        if (t_neg > *tmin) {
            *tmin = t_neg;
            *face = -(axis + 1);
        }
        return 1;
    }
}

static inline s32 obb_check_cond(u8 cond) {
    extern u32 g_script_flags[4];

    if ((u32)(cond - 1) < OBB_SCRIPT_FLAG_MAX_IDX_U) {
        return (g_script_flags[(cond >> 5) & OBB_SCRIPT_FLAG_WORD_MASK] & (1 << (cond & OBB_SCRIPT_FLAG_BIT_MASK))) != 0;
    }
    return ai_difficulty_to_index(cond - OBB_SCRIPT_DIFF_BASE);
}

s32 obb_raycast_cell_list(ObbVec3f *origin, ObbVec3f *dir, f32 radius, s32 cell_count, u16 *cell_list, u16 *cell_masks, ObbHitResult *out_hit, u16 flags) {

    f32 half_ext[3];
    ObbVec3f hit_local;
    f32 orig_local[3];
    f32 dir_local[3];
    ObbVec3f delta;
    ObbVec3f diff;
    ObbBox *obbs;
    f32 t_min;
    s32 hit_face;
    f32 best_t = 1.0f;
    s32 i;
    s32 best_obb_idx;
    u16 mask = 0;
    u16 cell;
    s32 best_obj_id;
    s32 best_face;
    s32 found = 0;
    s32 j, k, m;

    t_min = 0.0f;

    for (i = 0; i < cell_count; i++) {
        cell = cell_list[i];
        if (cell != 0) {
            for (j = 1; j <= F5_PTR_GET(((ObbCellGrid *)g_terrain_state)->list, u16)[cell]; j++) {
                u16 entry_raw = F5_PTR_GET(((ObbCellGrid *)g_terrain_state)->list, u16)[cell + j];
                ObbActorEntry *ent = &F5_PTR(ObbActorEntry, g_actor_entries)[entry_raw & OBB_CELL_OBJ_ID_MASK];
                if (!(entry_raw & mask) && !((ent->flags ^ OBB_OBJ_FLAG_ACTIVE) & OBB_OBJ_FLAG_ACTIVE)) {
                    if (ent->cond == 0 || !obb_check_cond(ent->cond)) {
                        s32 obb_cnt;
                        ObbBox *obb;

                        obb_cnt = static_obj_get_cached_obbs(entry_raw & OBB_CELL_OBJ_ID_MASK, &obbs);
                        obb = obbs;
                        for (k = 0; k < obb_cnt; k++, obb++) {
                            f32 saved_best_t = best_t;
                            f32 cur_tmin;
                            f32 dir_x;

                            delta.x = origin->x - obb->center.x;
                            delta.y = origin->y - obb->center.y;
                            delta.z = origin->z - obb->center.z;
                            hit_face = 0;
                            dir_x = dir->x;

                            for (m = 0, cur_tmin = t_min; m < 3; m++) {
                                f32 *ext = &obb->half[m];
                                orig_local[m] = obb_vec3_dot(&obb->axis[m], &delta);
                                dir_local[m] = obb_vec3_dot_dir(&obb->axis[m], dir_x, dir);
                                half_ext[m] = *ext;
                                {
                                    f32 d = dir_local[m];
                                    f32 p = orig_local[m];
                                    f32 e = half_ext[m] + radius;
                                    f32 t_pos, t_neg;
                                    s32 ok;
                                    if (d == 0.0f) {
                                        if (p <= e && -e <= p) {
                                            u32 reg_guard = (u32)&orig_local[m] ^ 3U;
                                            if ((reg_guard << 1) & 1U) {
                                                ((ObbHitResult *)reg_guard)->type = (s16)(u32)&orig_local[m];
                                                ((ObbHitResult *)reg_guard)->obj_id = (s16)(u32)&orig_local[m];
                                                ((ObbHitResult *)reg_guard + 1)->type = (s16)(u32)&orig_local[m];
                                                ((ObbHitResult *)reg_guard + 1)->obj_id = (s16)(u32)&orig_local[m];
                                            }
                                            ok = 1;
                                        } else {
                                            ok = 0;
                                        }
                                    } else {
                                        t_pos = (e - p) / d;
                                        if (d < 0.0f) {
                                            if (t_pos > best_t) {
                                                ok = 0;
                                            } else {
                                                if (t_pos > cur_tmin) {
                                                    cur_tmin = t_pos;
                                                    hit_face = m + 1;
                                                }
                                                t_neg = (-e - p) / d;
                                                if (t_neg < cur_tmin) {
                                                    ok = 0;
                                                } else {
                                                    if (t_neg < best_t) {
                                                        best_t = t_neg;
                                                    }
                                                    ok = 1;
                                                }
                                            }
                                        } else {
                                            if (t_pos < cur_tmin) {
                                                ok = 0;
                                            } else {
                                                if (t_pos < best_t) {
                                                    best_t = t_pos;
                                                }
                                                t_neg = (-e - p) / d;
                                                if (t_neg > best_t) {
                                                    ok = 0;
                                                } else {
                                                    if (t_neg > cur_tmin) {
                                                        cur_tmin = t_neg;
                                                        hit_face = -(m + 1);
                                                    }
                                                    ok = 1;
                                                }
                                            }
                                        }
                                    }
                                    if (!ok) {
                                        break;
                                    }
                                }
                            }

                            t_min = cur_tmin;
                            if (m == 3 && obb_sweep_sphere_edges((ObbVec3f *)orig_local, (ObbVec3f *)dir_local, radius, half_ext, &hit_local, &t_min, &hit_face) != 0) {
                                best_t = t_min;
                                found = 1;
                                best_obb_idx = k;
                                best_obj_id = entry_raw & OBB_CELL_OBJ_ID_MASK;
                                best_face = hit_face;
                            } else {
                                best_t = saved_best_t;
                            }
                            t_min = 0.0f;
                        }
                    }
                }
            }
            mask = cell_masks[i];
        }
    }

    if (found != 0) {
        ObbBox *obb;

        out_hit->t = best_t;
        static_obj_get_cached_obbs(best_obj_id, &obbs);
        obb = &obbs[best_obb_idx];

        if (flags & OBB_RAY_FLAG_HIT_POS) {
            obb_vec3_madd(&out_hit->pos, origin, dir, best_t);
        }
        if (flags & OBB_RAY_FLAG_HIT_DIST) {
            obb_vec3_sub(&diff, &out_hit->pos, origin);
            out_hit->dist = obb_vec3_len(&diff);
        }
        out_hit->type = 2;
        out_hit->obj_id = best_obj_id;

        if (flags & OBB_RAY_FLAG_HIT_NORMAL) {
            if (best_face == 0 || best_face == 4) {
                if (best_face == 0) {
                    obb_vec3_copy(&out_hit->norm, dir);
                } else {
                    orig_local[0] = obb->axis[0].x * hit_local.x + obb->axis[1].x * hit_local.y + obb->axis[2].x * hit_local.z;
                    orig_local[1] = obb->axis[0].y * hit_local.x + obb->axis[1].y * hit_local.y + obb->axis[2].y * hit_local.z;
                    orig_local[2] = obb->axis[0].z * hit_local.x + obb->axis[1].z * hit_local.y + obb->axis[2].z * hit_local.z;
                    orig_local[0] += obb->center.x;
                    orig_local[1] += obb->center.y;
                    orig_local[2] += obb->center.z;
                    out_hit->norm.x = out_hit->pos.x - orig_local[0];
                    out_hit->norm.y = out_hit->pos.y - orig_local[1];
                    out_hit->norm.z = out_hit->pos.z - orig_local[2];
                }
                if (flags & OBB_RAY_FLAG_NORM_UNIT) {
                    obb_vec3_norm(&out_hit->norm);
                }
            } else if (best_face > 0) {
                m = best_face - 1;
                obb_vec3_copy(&out_hit->norm, &obb->axis[m]);
            } else {
                m = -best_face - 1;
                obb_vec3_neg(&out_hit->norm, &obb->axis[m]);
            }
        }
    } else {
        out_hit->type = 0;
    }

    return found;
}

static inline void vec3_add(GridVec3f *dst, GridVec3f *a, GridVec3f *b) {
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static inline void vec3_mul_inplace(GridVec3f *a, GridVec3f *b) {
    a->x *= b->x;
    a->y *= b->y;
    a->z *= b->z;
}

static inline void vec3_mul(GridVec3f *dst, GridVec3f *a, GridVec3f *b) {
    dst->x = a->x * b->x;
    dst->y = a->y * b->y;
    dst->z = a->z * b->z;
}

s32 obb_raycast_terrain_grid(GridVec3f *origin, GridVec3f *dir, f32 radius, void *out_hit, u16 flags) {

    GridVec3Pad p;
    GridVec3Pad d;
    u16 cells[128];
    u16 cell_masks[128];
    s32 step_x;
    s32 step_z;
    f32 dt_x;
    f32 dt_z;
    s32 count;
    s32 ix;
    s32 iz;
    f32 t_x;
    f32 t_z;
    s32 cur_step_x;

    vec3_add((GridVec3f *)&p, origin, &((GridTerrainCfg *)g_terrain_state)->offset);
    vec3_mul_inplace((GridVec3f *)&p, &((GridTerrainCfg *)g_terrain_state)->scale);

    p.x *= 0.0625f;
    vec3_mul((GridVec3f *)&d, dir, &((GridTerrainCfg *)g_terrain_state)->scale);
    d.x *= 0.0625f;
    d.z *= 0.0625f;
    p.z *= 0.0625f;

    step_x = (d.x >= 0.0f) ? 1 : 0;
    step_z = (d.z >= 0.0f) ? 1 : 0;
    dt_x = (d.x != 0.0f) ? (1.0f / d.x) : 1e12f;
    dt_z = (d.z != 0.0f) ? (1.0f / d.z) : 1e12f;

    count = 0;
    ix = (s32)p.x;
    t_x = ((f32)(ix + step_x) - p.x) * dt_x;
    iz = (s32)p.z;
    t_z = ((f32)(iz + step_z) - p.z) * dt_z;

    while (1) {
        while (t_x <= t_z) {
            cells[count] = F5_PTR_GET(F5_PTR_GET(((GridTerrainCfg *)g_terrain_state)->hdr, GridTerrainHdr)->cells, GridCellHead)[ix + iz * F5_PTR_GET(((GridTerrainCfg *)g_terrain_state)->hdr, GridTerrainHdr)->w].list_off;
            cell_masks[count++] = step_x ? OBB_CELL_MASK_POS_X : OBB_CELL_MASK_NEG_X;
            cur_step_x = step_x;
            if (t_x > 1.0f) {
                goto done;
            }
            if (cur_step_x) {
                ix++;
                t_x += dt_x;
            } else {
                ix--;
                t_x -= dt_x;
            }
            if (ix < 0 || ix >= F5_PTR_GET(((GridTerrainCfg *)g_terrain_state)->hdr, GridTerrainHdr)->w) {
                goto done;
            }
        }
        while (t_z <= t_x) {
            cells[count] = F5_PTR_GET(F5_PTR_GET(((GridTerrainCfg *)g_terrain_state)->hdr, GridTerrainHdr)->cells, GridCellHead)[ix + iz * F5_PTR_GET(((GridTerrainCfg *)g_terrain_state)->hdr, GridTerrainHdr)->w].list_off;
            cell_masks[count++] = step_z ? OBB_CELL_MASK_POS_Z : OBB_CELL_MASK_NEG_Z;
            if (t_z > 1.0f) {
                goto done;
            }
            if (step_z) {
                iz++;
                t_z += dt_z;
            } else {
                iz--;
                t_z -= dt_z;
            }
            if (iz < 0 || iz >= F5_PTR_GET(((GridTerrainCfg *)g_terrain_state)->hdr, GridTerrainHdr)->h) {
                goto done;
            }
        }
    }

done:
    {
        s32 da = cur_step_x ^ (s32)out_hit;
        s32 db = da ^ (s32)flags;
        da ^= db;
    }
    return obb_raycast_cell_list(origin, dir, radius, count, cells, cell_masks, out_hit, flags);
}
