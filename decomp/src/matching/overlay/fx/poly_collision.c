/* Merged Pure-C TU: overlay/fx/poly_collision (9 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

typedef struct {
    f32 x, y, z;
} PolySweepVec3f;
typedef struct {
    s16 x, y, z;
} Vec3s;
typedef s16 PolyS16Vec3[3];
typedef struct {
    u8 pad0[0x4];
    F5_PTR_CELL(PolyS16Vec3) verts;
    F5_PTR_CELL(PolyS16Vec3) norms;
    u8 padC[0x8];
    F5_PTR_CELL(u16) polys;
} PolyWorldSector;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} PolyEdgeVec3s;
typedef struct {
    s32 a;
    s32 b;
} PolyAxisPair;

extern F5_PTR_CELL(u16) g_poly_coll_indices;
extern f32 g_poly_coll_vert_scale;
extern u8 g_poly_coll_flip_winding;
extern u16 g_poly_coll_first_vidx;
extern F5_PTR_CELL(PolyWorldSector) g_world_sector;
extern PolyAxisPair k_poly_coll_axis_pairs[];

typedef enum PolyCollHitType {
    POLY_HIT_NONE = 0,
    POLY_HIT_FACE = 4,
    POLY_HIT_EDGE = 8,
    POLY_HIT_VERT = 0x10
} PolyCollHitType;

typedef enum PolyVertIdxBits {
    POLY_VIDX_MASK     = 0x7FFF,
    POLY_VIDX_END_FLAG = 0x8000
} PolyVertIdxBits;

typedef enum PolyCollFlags {
    POLY_COLL_FLAG_FLOOR_SNAP     = 0x0200,
    POLY_COLL_FLAG_ALLOW_BACKFACE = 0x0400,
    POLY_COLL_FLAG_FORCE_FACE_NRM = 0x2000
} PolyCollFlags;

#define PORTAL_POLY_IDX_MASK  0xFFFF
#define PORTAL_POLY_FLIP_FLAG 0x40000000

extern f32 vec3_normalize(Vec3f *);
s32 poly_coll_sweep_poly_edges(Vec3f *pos, Vec3f *dir, f32 max_t, f32 radius, u32 edge_mask, f32 *out_t, Vec3f *out_norm);
void poly_coll_get_dominant_axes(f32 *normal, s32 *out_axis_a, s32 *out_axis_b);

extern F5_PTR_CELL(void) g_poly_coll_verts;
extern u8 g_poly_coll_normal[];
extern u8 g_poly_coll_hit_pos[];

s32 poly_coll_closest_edge_point(Vec3f *point, f32 max_radius, u32 edge_mask, Vec3f *out_closest) {

    Vec3f vert_a;
    Vec3f vert_b;
    Vec3f diff;
    Vec3f edge;
    Vec3f closest;
    f32 best_dist;
    s32 i;
    s32 hit_result;

    hit_result = POLY_HIT_NONE;
    i = 0;
    best_dist = max_radius + 1.0f;
    while (edge_mask != 0) {
        if (((edge_mask ^ 1) & 1) == 0) {
            u32 idx_a = F5_PTR_GET(g_poly_coll_indices, u16)[i];
            u32 idx_b;
            s32 next;
            f32 len;
            f32 proj;
            s32 hit_type;
            f32 dx, dy, dz, dist;

            if (idx_a & POLY_VIDX_END_FLAG) {
                next = 0;
                idx_a &= POLY_VIDX_MASK;
            } else {
                next = i + 1;
            }
            idx_b = F5_PTR_GET(g_poly_coll_indices, u16)[next] & POLY_VIDX_MASK;
            if (g_poly_coll_flip_winding != 0) {
                idx_a ^= idx_b;
                idx_b ^= idx_a;
                idx_a ^= idx_b;
            }
            vert_a.x = (f32)((s16 (*)[3])F5_PTR_GET(g_poly_coll_verts, void))[idx_a][0] * g_poly_coll_vert_scale;
            vert_a.y = (f32)((s16 (*)[3])F5_PTR_GET(g_poly_coll_verts, void))[idx_a][1] * g_poly_coll_vert_scale;
            vert_a.z = (f32)((s16 (*)[3])F5_PTR_GET(g_poly_coll_verts, void))[idx_a][2] * g_poly_coll_vert_scale;

            vert_b.x = (f32)((s16 (*)[3])F5_PTR_GET(g_poly_coll_verts, void))[idx_b][0] * g_poly_coll_vert_scale;
            vert_b.y = (f32)((s16 (*)[3])F5_PTR_GET(g_poly_coll_verts, void))[idx_b][1] * g_poly_coll_vert_scale;
            vert_b.z = (f32)((s16 (*)[3])F5_PTR_GET(g_poly_coll_verts, void))[idx_b][2] * g_poly_coll_vert_scale;

            diff.x = point->x - vert_a.x;
            diff.y = point->y - vert_a.y;
            diff.z = point->z - vert_a.z;

            edge.x = vert_b.x - vert_a.x;
            edge.y = vert_b.y - vert_a.y;
            edge.z = vert_b.z - vert_a.z;

            len = vec3_normalize(&edge);
            proj = edge.x * diff.x + edge.y * diff.y + edge.z * diff.z;

            if (!(proj < -max_radius) && !(proj - max_radius > len)) {
                hit_type = POLY_HIT_VERT;
                if (proj < 0.0f) {
                    closest.x = vert_a.x;
                    closest.y = vert_a.y;
                    closest.z = vert_a.z;
                } else if (proj > len) {
                    closest.x = vert_b.x;
                    closest.y = vert_b.y;
                    closest.z = vert_b.z;
                } else {
                    hit_type = POLY_HIT_EDGE;
                    closest.x = vert_a.x + edge.x * proj;
                    closest.y = vert_a.y + edge.y * proj;
                    closest.z = vert_a.z + edge.z * proj;
                }
                dx = point->x - closest.x;
                dy = point->y - closest.y;
                dz = point->z - closest.z;
                dist = sqrtf(dx * dx + dy * dy + dz * dz);
                if (dist <= max_radius && dist < best_dist) {
                    hit_result = hit_type;
                    best_dist = dist;
                    if (out_closest != NULL) {
                        out_closest->x = closest.x;
                        out_closest->y = closest.y;
                        out_closest->z = closest.z;
                    }
                }
            }
        }
        edge_mask >>= 1;
        i++;
    }
    return hit_result;
}

static inline f32 vec3_dot(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

s32 poly_coll_sweep_sphere_vs_sphere(Vec3f *start_pos, Vec3f *dir, f32 max_dist, f32 radius_a, Vec3f *target_center, f32 radius_b, f32 *out_t, u8 allow_overlap, u32 flags) {
    Vec3f diff;
    Vec3f pt;
    f32 combined_r;
    f32 combined_r2;
    f32 dist_sq;

    diff.x = target_center->x - start_pos->x;
    diff.y = target_center->y - start_pos->y;
    diff.z = target_center->z - start_pos->z;

    combined_r = radius_a + radius_b;
    combined_r2 = combined_r * combined_r;

    if (max_dist != 0.0f) {
        f32 proj = vec3_dot(dir, &diff);
        if (proj < 0.0f) {
            if (allow_overlap == 0) {
                return 0;
            }
        } else {
            f32 dx, dy, dz;
            if (proj > max_dist + combined_r) {
                return 0;
            }
            pt.x = start_pos->x + dir->x * proj;
            pt.y = start_pos->y + dir->y * proj;
            pt.z = start_pos->z + dir->z * proj;
            dx = target_center->x - pt.x;
            dy = target_center->y - pt.y;
            dz = target_center->z - pt.z;
            dist_sq = dx * dx + dy * dy + dz * dz;
            if (dist_sq < combined_r2) {
                f32 hit_t = proj - sqrtf(combined_r2 - dist_sq);
                if (hit_t < 0.0f) {
                    *out_t = 0.0f;
                    return 1;
                }
                if (hit_t > max_dist) {
                    return 0;
                }
                *out_t = hit_t;
                return 1;
            }
            return 0;
        }
    }

    dist_sq = vec3_dot(&diff, &diff);
    if (dist_sq < combined_r2) {
        if (!(flags & POLY_COLL_FLAG_ALLOW_BACKFACE)) {
            *out_t = 0.0f;
        }
        return 1;
    }
    return 0;
}

s32 poly_coll_point_in_poly_2d(f32 *point, f32 margin, u32 *out_edge_mask) {

    Vec3f pt;
    Vec3f edge;
    Vec3f diff;
    s32 ax0;
    s32 ax1;
    s32 i;
    s32 next;
    u32 bit;

    if (out_edge_mask != NULL) {
        *out_edge_mask = 0;
    }

    poly_coll_get_dominant_axes(((Vec3f *)g_poly_coll_normal), &ax0, &ax1);

    pt.x = point[ax0];
    pt.y = point[ax1];

    i = 0;
    bit = 1;
    do {
        u32 idx_a = F5_PTR_GET(g_poly_coll_indices, u16)[i];
        u32 idx_b;
        if (idx_a & POLY_VIDX_END_FLAG) {
            next = 0;
            idx_a &= ~POLY_VIDX_END_FLAG;
        } else {
            next = i + 1;
        }
        idx_b = F5_PTR_GET(g_poly_coll_indices, u16)[next] & POLY_VIDX_MASK;
        if (g_poly_coll_flip_winding != 0) {
            idx_a ^= idx_b;
            idx_b ^= idx_a;
            idx_a ^= idx_b;
        }

        edge.x = (f32)(-((s16 (*)[3])F5_PTR_GET(g_poly_coll_verts, void))[idx_a][ax0]) * g_poly_coll_vert_scale;
        edge.y = (f32)(-((s16 (*)[3])F5_PTR_GET(g_poly_coll_verts, void))[idx_a][ax1]) * g_poly_coll_vert_scale;
        edge.z = 0.0f;

        diff.x = edge.x + pt.x;
        diff.y = edge.y + pt.y;

        edge.x += (f32)((s16 (*)[3])F5_PTR_GET(g_poly_coll_verts, void))[idx_b][ax0] * g_poly_coll_vert_scale;
        edge.y += (f32)((s16 (*)[3])F5_PTR_GET(g_poly_coll_verts, void))[idx_b][ax1] * g_poly_coll_vert_scale;

        if (diff.x * edge.y - diff.y * edge.x < edge.z) {
            if (margin == edge.z) {
                return 0;
            }
            *out_edge_mask |= bit;
        }

        bit <<= 1;
        i++;
    } while (next != 0);

    return *out_edge_mask == 0;
}

#define FABS_M(x) ((x) < 0.0f ? -(x) : (x))
s32 poly_coll_sweep_sphere_vs_poly(PolySweepVec3f *origin, PolySweepVec3f *dir, f32 max_t, f32 radius, f32 *out_t, PolySweepVec3f *out_norm, s32 flags) {

    PolySweepVec3f hit_pt;
    PolySweepVec3f vert0;
    PolySweepVec3f end_pt;
    s32 edge_mask;
    Vec3s *sv;
    f32 d_end, d_start, denom, t;
    s32 hit;
    s32 ret;

    g_poly_coll_flip_winding = 0;

    if (!(flags & POLY_COLL_FLAG_ALLOW_BACKFACE) && (dir->x * ((PolySweepVec3f *)g_poly_coll_normal)->x + dir->y * ((PolySweepVec3f *)g_poly_coll_normal)->y + dir->z * ((PolySweepVec3f *)g_poly_coll_normal)->z) >= 0.0f) {
        return 0;
    }

    g_poly_coll_first_vidx = F5_PTR_GET(g_poly_coll_indices, u16)[0];
    sv = &((Vec3s *)F5_PTR_GET(g_poly_coll_verts, void))[g_poly_coll_first_vidx];
    vert0.x = (f32)sv->x * g_poly_coll_vert_scale;
    vert0.y = (f32)sv->y * g_poly_coll_vert_scale;
    vert0.z = (f32)sv->z * g_poly_coll_vert_scale;

    end_pt.x = origin->x + dir->x * max_t;
    end_pt.y = origin->y + dir->y * max_t;
    end_pt.z = origin->z + dir->z * max_t;

    d_end = ((PolySweepVec3f *)g_poly_coll_normal)->x * (end_pt.x - vert0.x) + ((PolySweepVec3f *)g_poly_coll_normal)->y * (end_pt.y - vert0.y) + ((PolySweepVec3f *)g_poly_coll_normal)->z * (end_pt.z - vert0.z);
    if (d_end > radius) {
        return 0;
    }

    d_start = ((PolySweepVec3f *)g_poly_coll_normal)->x * (origin->x - vert0.x) + ((PolySweepVec3f *)g_poly_coll_normal)->y * (origin->y - vert0.y) + ((PolySweepVec3f *)g_poly_coll_normal)->z * (origin->z - vert0.z);
    if (d_start < -0.004f) {
        hit = 0;
    } else {
        d_start -= radius;
        if (d_start > max_t) {
            hit = 0;
        } else if (d_start < -0.001f) {
            t = 0.0f;
            if (flags & POLY_COLL_FLAG_ALLOW_BACKFACE) {
                t = radius;
            }
            hit = 1;
        } else {
            denom = -(((PolySweepVec3f *)g_poly_coll_normal)->x * dir->x + ((PolySweepVec3f *)g_poly_coll_normal)->y * dir->y + ((PolySweepVec3f *)g_poly_coll_normal)->z * dir->z);
            if (denom <= 0.0f) {
                hit = 0;
            } else if (denom * max_t < d_start) {
                hit = 0;
            } else {
                t = d_start / denom;
                t = !(t < 0.0f) ? t : 0.0f;
                t = !(max_t < t) ? t : max_t;
                hit = 1;
            }
        }
    }

    if ((u8)hit != 0) {
        f32 d;
        f32 res;

        if (t != 0.0f) {
            hit_pt.x = origin->x + dir->x * t;
            hit_pt.y = origin->y + dir->y * t;
            hit_pt.z = origin->z + dir->z * t;
        } else {
            hit_pt.x = origin->x;
            hit_pt.y = origin->y;
            hit_pt.z = origin->z;
        }

        d = ((PolySweepVec3f *)g_poly_coll_normal)->x * (hit_pt.x - vert0.x) + ((PolySweepVec3f *)g_poly_coll_normal)->y * (hit_pt.y - vert0.y) + ((PolySweepVec3f *)g_poly_coll_normal)->z * (hit_pt.z - vert0.z);
        if (d < 0.0f) {
            if (-d > 0.00001f) {
                goto keep_neg;
            }
            goto zero_snap;
        } else {
            if (d > 0.00001f) {
                res = d;
                goto out_snap;
            }
        }
zero_snap:
        res = 0.0f;
out_snap:
        {
            u32 reg_guard = (u32)origin ^ 3U;
            if ((reg_guard << 1) & 1U) {
                f32 *guard_ptr = (f32 *)((u8 *)origin + reg_guard);
                f32 guard_a = guard_ptr[0];
                f32 guard_b = guard_ptr[1];
                res = (guard_a + guard_b) + res;
            }
        }
        d = res;
        if (d != 0.0f) {
            hit_pt.x += ((PolySweepVec3f *)g_poly_coll_normal)->x * -d;
            hit_pt.y += ((PolySweepVec3f *)g_poly_coll_normal)->y * -d;
            hit_pt.z += ((PolySweepVec3f *)g_poly_coll_normal)->z * -d;
        }

        if (poly_coll_point_in_poly_2d(&hit_pt, radius, &edge_mask) != 0) {
            if (out_norm != NULL) {
                out_norm->x = ((PolySweepVec3f *)g_poly_coll_normal)->x;
                out_norm->y = ((PolySweepVec3f *)g_poly_coll_normal)->y;
                out_norm->z = ((PolySweepVec3f *)g_poly_coll_normal)->z;
            }
            *out_t = t;
            ((PolySweepVec3f *)g_poly_coll_hit_pos)->x = hit_pt.x;
            ((PolySweepVec3f *)g_poly_coll_hit_pos)->y = hit_pt.y;
            ((PolySweepVec3f *)g_poly_coll_hit_pos)->z = hit_pt.z;
            return POLY_HIT_FACE;
keep_neg:
            res = d;
            goto out_snap;
        }

        if (edge_mask != 0) {
            ret = poly_coll_sweep_poly_edges(origin, dir, max_t, radius, edge_mask, out_t, out_norm);
            if (ret == POLY_HIT_EDGE || ret == POLY_HIT_VERT) {
                if (((flags & POLY_COLL_FLAG_FLOOR_SNAP) && (((PolySweepVec3f *)g_poly_coll_normal)->z >= 0.98f)) || (flags & POLY_COLL_FLAG_FORCE_FACE_NRM)) {
                    out_norm->x = ((PolySweepVec3f *)g_poly_coll_normal)->x;
                    out_norm->y = ((PolySweepVec3f *)g_poly_coll_normal)->y;
                    out_norm->z = ((PolySweepVec3f *)g_poly_coll_normal)->z;
                }
                d = out_norm->x * (((PolySweepVec3f *)g_poly_coll_hit_pos)->x - vert0.x) + out_norm->y * (((PolySweepVec3f *)g_poly_coll_hit_pos)->y - vert0.y) + out_norm->z * (((PolySweepVec3f *)g_poly_coll_hit_pos)->z - vert0.z);
                if (!(FABS_M(d) > 0.00001f)) {
                    d = 0.0f;
                }
                if (d != 0.0f) {
                    ((PolySweepVec3f *)g_poly_coll_hit_pos)->x += out_norm->x * -d;
                    ((PolySweepVec3f *)g_poly_coll_hit_pos)->y += out_norm->y * -d;
                    ((PolySweepVec3f *)g_poly_coll_hit_pos)->z += out_norm->z * -d;
                }
                return ret;
            }
        }
    }

    return POLY_HIT_NONE;
}

static inline u8 plane_test(Vec3f *origin, Vec3f *dir, f32 max_dist, f32 radius, Vec3f *vert0, Vec3f *norm, f32 *out_t, u32 flags) {
    f32 dist = norm->x * (origin->x - vert0->x) +
               norm->y * (origin->y - vert0->y) +
               norm->z * (origin->z - vert0->z);
    f32 denom;

    if (dist < -0.004f) {
        return 0;
    }
    dist -= radius;
    if (dist > max_dist) {
        return 0;
    }
    if (dist < -0.001f) {
        if (flags & POLY_COLL_FLAG_ALLOW_BACKFACE) {
            *out_t = radius;
        } else {
            *out_t = 0.0f;
        }
        return 1;
    }
    denom = -(norm->x * dir->x + norm->y * dir->y + norm->z * dir->z);
    if (denom <= 0.0f) {
        return 0;
    }
    if (denom * max_dist < dist) {
        return 0;
    }
    *out_t = dist / denom;
    *out_t = (*out_t < 0.0f) ? 0.0f : *out_t;
    *out_t = (*out_t > max_dist) ? max_dist : *out_t;
    return 1;
}

static inline s32 test_poly_edges(Vec3f *p) {
    u32 mask;
    if (poly_coll_point_in_poly_2d(p, 0, &mask) == 0) {
        return POLY_HIT_NONE;
    }
    if (mask == 0) {
        return POLY_HIT_FACE;
    }
    return poly_coll_closest_edge_point(p, 0, mask, NULL);
}

s32 poly_coll_sweep_portal_poly(Vec3f *origin, Vec3f *dir, f32 max_dist, f32 radius, u32 portal_poly_info, f32 *out_t, u32 flags) {

    Vec3f pt;
    Vec3f vert0;
    u16 *poly;
    s16 (*verts)[3];
    s16 (*norms)[3];

    poly = &F5_PTR_GET(F5_PTR_GET(g_world_sector, PolyWorldSector)->polys, u16)[portal_poly_info & PORTAL_POLY_IDX_MASK];
    verts = F5_PTR_GET(F5_PTR_GET(g_world_sector, PolyWorldSector)->verts, PolyS16Vec3);
    vert0.x = (f32)verts[poly[3]][0] * g_poly_coll_vert_scale;
    vert0.y = (f32)verts[poly[3]][1] * g_poly_coll_vert_scale;
    vert0.z = (f32)verts[poly[3]][2] * g_poly_coll_vert_scale;

    norms = F5_PTR_GET(F5_PTR_GET(g_world_sector, PolyWorldSector)->norms, PolyS16Vec3);
    ((Vec3f *)g_poly_coll_normal)->x = (f32)norms[poly[1]][0] * 0.00006103515625f;
    ((Vec3f *)g_poly_coll_normal)->y = (f32)norms[poly[1]][1] * 0.00006103515625f;
    F5_PTR_SET(g_poly_coll_verts, void, verts);
    ((Vec3f *)g_poly_coll_normal)->z = (f32)norms[poly[1]][2] * 0.00006103515625f;

    F5_PTR_SET(g_poly_coll_indices, u16, &poly[3]);

    if (portal_poly_info & PORTAL_POLY_FLIP_FLAG) {
        ((Vec3f *)g_poly_coll_normal)->x = -((Vec3f *)g_poly_coll_normal)->x;
        ((Vec3f *)g_poly_coll_normal)->y = -((Vec3f *)g_poly_coll_normal)->y;
        ((Vec3f *)g_poly_coll_normal)->z = -((Vec3f *)g_poly_coll_normal)->z;
        g_poly_coll_flip_winding = 1;
    } else {
        g_poly_coll_flip_winding = 0;
    }

    if (!plane_test(origin, dir, max_dist, radius, &vert0, ((Vec3f *)g_poly_coll_normal), out_t, flags)) {
        g_poly_coll_flip_winding = 0;
        return POLY_HIT_NONE;
    }

    if (radius != 0.0f) {
        return POLY_HIT_FACE;
    }
    {
        f32 t = *out_t;
        if (t != 0.0f) {
            pt.x = origin->x + dir->x * t;
            pt.y = origin->y + dir->y * t;
            pt.z = origin->z + dir->z * t;
        } else {
            pt.x = origin->x;
            pt.y = origin->y;
            pt.z = origin->z;
        }
        return test_poly_edges(&pt);
    }
}

s32 poly_coll_sweep_poly_edges(Vec3f *origin, Vec3f *dir, f32 max_t, f32 radius, u32 edge_mask, f32 *out_t, Vec3f *out_norm) {

    Vec3f vert_a;
    Vec3f vert_b;
    Vec3f perp;
    Vec3f to_origin;
    Vec3f sweep_vec;
    Vec3f edge_pt;
    Vec3f edge;
    s32 hit_type = POLY_HIT_NONE;
    s32 i = 0;
    s32 next = 1;
    f32 best_t;

    while (edge_mask != 0) {
        if (((edge_mask ^ 1) & 1) == 0) {
            u16 idx = F5_PTR_GET(g_poly_coll_indices, u16)[i];
            u16 idx_next;

            if (idx & POLY_VIDX_END_FLAG) {
                idx &= POLY_VIDX_MASK;
                next = 0;
            } else {
                next = i + 1;
            }

            vert_a.x = (f32)((PolyEdgeVec3s *)F5_PTR_GET(g_poly_coll_verts, void))[idx].x * g_poly_coll_vert_scale;
            vert_a.y = (f32)((PolyEdgeVec3s *)F5_PTR_GET(g_poly_coll_verts, void))[idx].y * g_poly_coll_vert_scale;
            vert_a.z = (f32)((PolyEdgeVec3s *)F5_PTR_GET(g_poly_coll_verts, void))[idx].z * g_poly_coll_vert_scale;

            idx_next = F5_PTR_GET(g_poly_coll_indices, u16)[next] & POLY_VIDX_MASK;
            vert_b.x = (f32)((PolyEdgeVec3s *)F5_PTR_GET(g_poly_coll_verts, void))[idx_next].x * g_poly_coll_vert_scale;
            vert_b.y = (f32)((PolyEdgeVec3s *)F5_PTR_GET(g_poly_coll_verts, void))[idx_next].y * g_poly_coll_vert_scale;
            vert_b.z = (f32)((PolyEdgeVec3s *)F5_PTR_GET(g_poly_coll_verts, void))[idx_next].z * g_poly_coll_vert_scale;

            edge.x = vert_b.x - vert_a.x;
            edge.y = vert_b.y - vert_a.y;
            edge.z = vert_b.z - vert_a.z;

            perp.x = edge.y * dir->z - edge.z * dir->y;
            perp.y = edge.z * dir->x - edge.x * dir->z;
            perp.z = edge.x * dir->y - edge.y * dir->x;

            if (vec3_normalize(&perp) != 0.0f) {
                f32 dist;

                to_origin.x = origin->x - vert_a.x;
                to_origin.y = origin->y - vert_a.y;
                to_origin.z = origin->z - vert_a.z;

                dist = perp.x * to_origin.x + perp.y * to_origin.y + perp.z * to_origin.z;
                if (dist < 0.0f) {
                    dist = -dist;
                }

                if (dist < radius) {
                    f32 dist2 = dist * dist;
                    f32 r2 = radius * radius;
                    f32 denom;
                    f32 t;
                    f32 s;
                    f32 edge_len;

                    edge_len = vec3_normalize(&edge);

                    sweep_vec.x = edge.y * perp.z - edge.z * perp.y;
                    sweep_vec.y = edge.z * perp.x - edge.x * perp.z;
                    sweep_vec.z = edge.x * perp.y - edge.y * perp.x;

                    denom = -(sweep_vec.x * dir->x + sweep_vec.y * dir->y + sweep_vec.z * dir->z);
                    t = (sweep_vec.x * to_origin.x + sweep_vec.y * to_origin.y + sweep_vec.z * to_origin.z) / denom;
                    s = r2 - dist2;
                    s = sqrtf(s);
                    s /= denom;
                    t -= s;

                    if (t < 0.0f && t > -0.1f) {
                        t = 0.0f;
                    }

                    if (!(t > max_t) && !(t < 0.0f)) {
                        Vec3f *vert = NULL;

                        sweep_vec.x = (origin->x + dir->x * t) - vert_a.x;
                        sweep_vec.y = (origin->y + dir->y * t) - vert_a.y;
                        sweep_vec.z = (origin->z + dir->z * t) - vert_a.z;

                        s = edge.x * sweep_vec.x + edge.y * sweep_vec.y + edge.z * sweep_vec.z;
                        if (s < 0.0f) {
                            vert = &vert_a;
                        } else if (s > edge_len) {
                            vert = &vert_b;
                        }

                        if (vert != NULL) {
                            sweep_vec.x = vert->x - origin->x;
                            sweep_vec.y = vert->y - origin->y;
                            sweep_vec.z = vert->z - origin->z;
                            dist = dir->x * sweep_vec.x + dir->y * sweep_vec.y + dir->z * sweep_vec.z;
                            if (!(dist < 0.0f) && !(dist > max_t)) {
                                f32 dx, dy, dz;

                                sweep_vec.x = origin->x + dir->x * dist;
                                sweep_vec.y = origin->y + dir->y * dist;
                                sweep_vec.z = origin->z + dir->z * dist;
                                dx = sweep_vec.x - vert->x;
                                dy = sweep_vec.y - vert->y;
                                dz = sweep_vec.z - vert->z;
                                dist2 = dx * dx + dy * dy + dz * dz;
                                if (dist2 < r2) {
                                    s = r2 - dist2;
                                    s = sqrtf(s);
                                    t = dist - s;
                                    if (t < 0.0f && t > -0.1f) {
                                        t = 0.0f;
                                    }
                                    if (hit_type == POLY_HIT_NONE || t < best_t) {
                                        best_t = t;
                                        hit_type = POLY_HIT_VERT;
                                        if (out_norm != NULL) {
                                            sweep_vec.x = origin->x + dir->x * best_t;
                                            sweep_vec.y = origin->y + dir->y * best_t;
                                            sweep_vec.z = origin->z + dir->z * best_t;
                                            out_norm->x = sweep_vec.x - vert->x;
                                            out_norm->y = sweep_vec.y - vert->y;
                                            out_norm->z = sweep_vec.z - vert->z;
                                            vec3_normalize(out_norm);
                                            ((Vec3f *)g_poly_coll_hit_pos)->x = sweep_vec.x;
                                            ((Vec3f *)g_poly_coll_hit_pos)->y = sweep_vec.y;
                                            ((Vec3f *)g_poly_coll_hit_pos)->z = sweep_vec.z;
                                        }
                                    }
                                }
                            }
                        } else if (hit_type == POLY_HIT_NONE || t < best_t) {
                            best_t = t;
                            hit_type = POLY_HIT_EDGE;
                            if (out_norm != NULL) {
                                sweep_vec.x = origin->x + dir->x * best_t;
                                sweep_vec.y = origin->y + dir->y * best_t;
                                sweep_vec.z = origin->z + dir->z * best_t;
                                edge_pt.x = vert_a.x + edge.x * s;
                                edge_pt.y = vert_a.y + edge.y * s;
                                edge_pt.z = vert_a.z + edge.z * s;
                                out_norm->x = sweep_vec.x - edge_pt.x;
                                out_norm->y = sweep_vec.y - edge_pt.y;
                                out_norm->z = sweep_vec.z - edge_pt.z;
                                vec3_normalize(out_norm);
                                ((Vec3f *)g_poly_coll_hit_pos)->x = sweep_vec.x;
                                ((Vec3f *)g_poly_coll_hit_pos)->y = sweep_vec.y;
                                ((Vec3f *)g_poly_coll_hit_pos)->z = sweep_vec.z;
                            }
                        }
                    }
                }
            }
        }
        i++;
        edge_mask >>= 1;
        if (next == 0) {
            break;
        }
    }

    if (hit_type != POLY_HIT_NONE) {
        *out_t = best_t;
    }
    return hit_type;
}

s32 poly_coll_sweep_sphere_vs_plane(Vec3f *origin, Vec3f *dir, f32 max_t, f32 radius, Vec3f *norm, Vec3f *plane_pt, f32 *out_t, u32 flags) {
    f32 d = norm->x * (origin->x - plane_pt->x) + norm->y * (origin->y - plane_pt->y) + norm->z * (origin->z - plane_pt->z);
    f32 denom;

    if (d < -0.004f) {
        return 0;
    }
    d -= radius;
    if (d > max_t) {
        return 0;
    }
    if (d < -0.001f) {
        if (flags & POLY_COLL_FLAG_ALLOW_BACKFACE) {
            *out_t = radius;
        } else {
            *out_t = 0.0f;
        }
        return 1;
    }
    denom = -(norm->x * dir->x + norm->y * dir->y + norm->z * dir->z);
    if (denom <= 0.0f) {
        return 0;
    }
    if (denom * max_t < d) {
        return 0;
    }
    *out_t = d / denom;
    *out_t = (*out_t < 0.0f) ? 0.0f : *out_t;
    *out_t = (*out_t > max_t) ? max_t : *out_t;
    return 1;
}

s32 poly_coll_test_point_vs_poly(u32 point, f32 max_radius, u32 out_closest) {
    s32 edge_mask;
    s32 hit_result;

    if (poly_coll_point_in_poly_2d(point, max_radius, &edge_mask) == 0) {
        hit_result = POLY_HIT_NONE;
    } else if (edge_mask != 0) {
        return poly_coll_closest_edge_point(point, max_radius, edge_mask, out_closest);
    } else {
        hit_result = POLY_HIT_FACE;
    }
    return hit_result;
}

void poly_coll_get_dominant_axes(f32 *normal, s32 *out_axis_a, s32 *out_axis_b) {
    f32 x = normal[0];
    f32 y;
    f32 z;
    s32 idx;

    if (x < 0.0f) {
        x = -x;
    }
    y = normal[1];
    if (y < 0.0f) {
        y = -y;
    }
    z = normal[2];
    if (z < 0.0f) {
        z = -z;
    }
    if (y < x) {
        idx = (z < x) ? 0 : 2;
    } else {
        idx = (z < y) ? 1 : 2;
    }
    if (normal[idx] > 0.0f) {
        *out_axis_a = k_poly_coll_axis_pairs[idx].a;
        *out_axis_b = k_poly_coll_axis_pairs[idx].b;
        return;
    }
    *out_axis_a = k_poly_coll_axis_pairs[idx].b;
    *out_axis_b = k_poly_coll_axis_pairs[idx].a;
}
