/* Merged Pure-C TU: main/math/math_lib (7 TUs, profile=gcc2951_w32_o2_r4k_asn64) */
#include "f5_fpu_intrinsics.h"
#include "types.h"
#include "bfn_constants.h"
#include "f5_main_ext_types.h"
#include "ovl_enums.h"

typedef struct CastWalkRec {
    f32 identity_mat3[3][3];
    f32 triple_a;
    f32 triple_b;
    f32 triple_c;
} CastWalkRec;
typedef struct F5Mat3x4 {
    f32 m[3][3];
    f32 t[3];
} F5Mat3x4;
typedef struct FrustumCam {
    u8 pad_00[0x10];
    s16 w;
    s16 h;
    u8 pad_14[0x4];
    f32 fov;
    f32 near_z;
    f32 far_z;
    f32 view_mtx[12];
} FrustumCam;

extern s16 rsp_current_matrix_coeff_words[3];
extern ColdTblState coldtbl_ptr;
extern u8 matrix_to_quat_nxt[4];
extern f32 g_math_camera_fov_cache[2];
extern f32 k_math_unit_diagonal[3];

extern void mtx_inverse_3x3(void *, void *);
extern void mem_zero_dcache();
extern void math_scalar_util_3();
extern f32 math_sin(f32);
extern f32 math_cos(f32);
extern f32 __cosf(f32);
extern void math_scalar_util_4(f32 *mtx, f32 *in, f32 *out);
extern void math_scalar_util_5(f32 *mtx, f32 *in, f32 *out);
extern f32 sinf(f32);
void matrix_scale_init(f32 *m, f32 sx, f32 sy, f32 sz);
void sincos_rotate_buffer_apply(f32 *m, f32 deg);
void rot_matrix_angle_fill_b(f32 *m, f32 deg);
void rot_matrix_angle_fill(f32 *m, f32 deg);

f32 math_scalar_util(f32 x) {
    f32 y = x;
    f32 res;
    s32 is_in_range;
    if (x > 0.999999f) {
        return HALF_PI_F;
    }
    if (x < -0.999999f) {
        return -HALF_PI_F;
    }
    is_in_range = (x < INV_SQRT2_F) & (x > -INV_SQRT2_F);
    if (!is_in_range) {
        f32 sq = x * x;
        if (x < 0.0f) {
            y = -sqrtf(1.0f - sq);
        } else {
            y = sqrtf(1.0f - sq);
        }
    }
    if ((y < 0.001f) & (y > -0.001f)) {
        res = y;
    } else {
        f32 y2 = y * y;
        f32 y3 = y * y2;
        f32 y5 = y3 * y2;
        f32 y7 = y5 * y2;
        f32 y9 = y7 * y2;
        res = y + y3 * 0.16666667f + y5 * 0.075f + y7 * 0.04464286f + y9 * 0.047446f;
    }
    if (!is_in_range) {
        if (x < 0.0f) {
            return -HALF_PI_F - res;
        }
        return HALF_PI_F - res;
    }
    return res;
}

f32 math_scalar_util_1(f32 x, f32 y)
{
    f32 len = (x * x) + (y * y);
    f32 out;
    if (len > 0.0f)
    {
        f32 ny;
        len = sqrtf(len);
        ny = y / len;
        len = x / len;
        if (fabsf(len) < fabsf(ny))
        {
            if (len >= 0.0f)
            {
                if (ny >= 0.0f)
                {
                    return math_scalar_util(len);
                }
                out = PI_F - math_scalar_util(len);
            }
            else if (ny >= 0.0f)
            {
                out = TWO_PI_F - math_scalar_util(-len);
            }
            else
            {
                out = math_scalar_util(-len) + PI_F;
            }
        }
        else if (len >= 0.0f)
        {
            if (ny >= 0.0f)
            {
                out = HALF_PI_F - math_scalar_util(ny);
            }
            else
            {
                out = math_scalar_util(-ny) + HALF_PI_F;
            }
        }
        else if (ny >= 0.0f)
        {
            out = math_scalar_util(ny) + 4.712389f;
        }
        else
        {
            out = 4.712389f - math_scalar_util(-ny);
        }
    }
    else
    {
        out = 0.0f;
    }
    return out;
}

void mtx_inverse_3x3_rebuild(u8 *rec, f32 *m)
{
    f32 save[15];
    f32 x;
    f32 y;
    f32 z;
    s16 sx;
    s16 sy;
    s16 sz;
    mtx_inverse_3x3(rec + 0x24, m);
    x = m[9];
    y = m[10];
    z = m[11];
    sx = (s16) ((-x) * 256.0f);
    save[0] = m[9];
    sy = (s16) ((-y) * 256.0f);
    save[1] = y;
    sz = (s16) ((-z) * 256.0f);
    save[2] = z;
    rsp_current_matrix_coeff_words[0] = (s16) ((-x) * 256.0f);
    rsp_current_matrix_coeff_words[1] = (s16) ((-y) * 256.0f);
    rsp_current_matrix_coeff_words[2] = (s16) ((-z) * 256.0f);
    m[9] = x + (((f32) sx) * FX_INV_256);
    m[10] = y + (((f32) sy) * FX_INV_256);
    m[11] = z + (((f32) sz) * FX_INV_256);
    mtx_inverse_3x3(rec + 0x54, m);
    m[9] = save[0];
    m[10] = save[1];
    m[11] = save[2];
}

void quat_rotate_vector(f32 *q, f32 *v, f32 *out) {
    f32 tmp[16];
    f32 qx = q[1], vx = v[0], qy = q[2], vy = v[1], qz = q[3], vz = v[2], qw = q[0];
    f32 rw = -(qx * vx + qy * vy + qz * vz);
    f32 rx = (qw * vx + qy * vz) - qz * vy;
    f32 ry = (qw * vy + qz * vx) - qx * vz;
    f32 rz = (qw * vz + qx * vy) - qy * vx;
    out[0] = ((qw * rx - rw * qx) + rz * qy) - ry * qz;
    out[1] = ((q[0] * ry - rw * q[2]) + rx * q[3]) - rz * q[1];
    tmp[1] = rx;
    tmp[2] = ry;
    tmp[3] = rz;
    tmp[0] = rw;
    out[2] = ((q[0] * rz - rw * q[3]) + ry * q[1]) - rx * q[2];
}

void matrix_to_quat(F5Mat3x4 *mat, f32 *q) {
    f32 tr = mat->m[0][0] + mat->m[1][1] + mat->m[2][2];
    f32 s;

    if (tr > 0.0f) {
        s = sqrtf(tr + 1.0f);
        q[0] = s * 0.5f;
        s = 0.5f / s;
        q[1] = (mat->m[2][1] - mat->m[1][2]) * s;
        q[2] = (mat->m[0][2] - mat->m[2][0]) * s;
        q[3] = (mat->m[1][0] - mat->m[0][1]) * s;
    } else {
        s32 i = 0;
        s32 j;
        s32 k;
        f32 *qv = &q[1];
        if (mat->m[0][0] < mat->m[1][1]) {
            i = 1;
        }
        if (mat->m[i][i] < mat->m[2][2]) {
            i = 2;
        }
        j = matrix_to_quat_nxt[i];
        k = matrix_to_quat_nxt[j];
        s = sqrtf((mat->m[i][i] - (mat->m[j][j] + mat->m[k][k])) + 1.0f);
        qv[i] = s * 0.5f;
        s = 0.5f / s;
        q[0] = (mat->m[k][j] - mat->m[j][k]) * s;
        qv[j] = (mat->m[j][i] + mat->m[i][j]) * s;
        qv[k] = (mat->m[k][i] + mat->m[i][k]) * s;
    }
}

s32 frustum_sphere_test(FrustumCam *cam, f32 *mtx, f32 *world_pos, f32 radius, f32 *out_z) {
    F5Vec3fPadded pos;
    F5Vec3fPadded scale_vec;
    s32 res;
    float inv_z;
    f32 px;
    f32 bot;
    f32 py;

    if (mtx == NULL) {
        mtx = cam->view_mtx;
    }
    math_scalar_util_4(mtx, world_pos, &pos.x);
    if (out_z != NULL) {
        *out_z = pos.z;
    }
    if (radius != 0.0f) {
        math_scalar_util_5(mtx, k_math_unit_diagonal, &scale_vec.x);
        radius *= sqrtf((scale_vec.x * scale_vec.x) + (scale_vec.y * scale_vec.y) + (scale_vec.z * scale_vec.z));
        res = 0;
        if (!((pos.x - radius) < -125.0f)) {
            if ((!((pos.y - radius) < -125.0f)) && (!((pos.z - radius) < -125.0f))) {
                if ((!(125.0f < (pos.x + radius))) && (!(125.0f < (pos.y + radius)))) {
                    f32 z_hi = pos.z + radius;
                    if ((!(125.0f < z_hi)) && (z_hi > 0.0f)) {
                        if (pos.z < cam->near_z) {
                            pos.z = cam->near_z;
                        }
                        if ((pos.z - radius) < cam->far_z) {
                            f32 aspect_scale;
                            f32 top;
                            f32 right;
                            f32 left;
                            if (cam->fov == g_math_camera_fov_cache[0]) {
                                inv_z = g_math_camera_fov_cache[1] / pos.z;
                            } else {
                                f32 half_rad;
                                g_math_camera_fov_cache[0] = cam->fov;
                                inv_z = cam->fov * 0.008726646f;
                                half_rad = inv_z;
                                g_math_camera_fov_cache[1] = (inv_z = __cosf(half_rad) / sinf(half_rad));
                                inv_z = inv_z / pos.z;
                            }
                            aspect_scale = ((((f32) cam->w) / ((f32) cam->h)) * (((f32) coldtbl_ptr.full_h) / ((f32) coldtbl_ptr.w))) * coldtbl_ptr.aspect;
                            py = pos.y * inv_z;
                            top = -1.0f;
                            top -= py;
                            px = pos.x * inv_z;
                            bot = 1.0f;
                            bot -= py;
                            right = aspect_scale;
                            left = -right;
                            right -= px;
                            left -= px;
                            radius *= inv_z;
                            if (right < 0.0f) {
                                if (bot < 0.0f) {
                                    return ((right * right) + (bot * bot)) < (radius * radius);
                                } else if (top > 0.0f) {
                                    return ((right * right) + (top * top)) < (radius * radius);
                                } else {
                                    return fabsf(right) < radius;
                                }
                            } else if (left > 0.0f) {
                                if (bot < 0.0f) {
                                    return ((left * left) + (bot * bot)) < (radius * radius);
                                } else if (top > 0.0f) {
                                    return ((left * left) + (top * top)) < (radius * radius);
                                } else {
                                    return left < radius;
                                }
                            } else if (bot < 0.0f) {
                                return fabsf(bot) < radius;
                            } else {
                                if (top > 0.0f) {
                                    return top < radius;
                                }
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    } else {
        res = 0;
        if (!(pos.x < -125.0f)) {
            if ((!(pos.y < -125.0f)) && (!(pos.z < -125.0f))) {
                if ((((!(125.0f < pos.x)) && (!(125.0f < pos.y))) && (!(125.0f < pos.z))) && (pos.z > 0.0f)) {
                    if (pos.z < cam->far_z) {
                        if (cam->fov == g_math_camera_fov_cache[0]) {
                            inv_z = g_math_camera_fov_cache[1] / pos.z;
                        } else {
                            f32 half_rad;
                            g_math_camera_fov_cache[0] = cam->fov;
                            inv_z = cam->fov * 0.008726646f;
                            half_rad = inv_z;
                            g_math_camera_fov_cache[1] = (inv_z = __cosf(half_rad) / sinf(half_rad));
                            inv_z = inv_z / pos.z;
                        }
                        px = (pos.x * inv_z) / (((((f32) cam->w) / ((f32) cam->h)) * (((f32) coldtbl_ptr.full_h) / ((f32) coldtbl_ptr.w))) * coldtbl_ptr.aspect);
                        py = pos.y * inv_z;
                        res = 0;
                        if ((px > -1.0f) & (px < 1.0f)) {
                            return (py > -1.0f) & (py < 1.0f);
                        }
                    }
                }
            }
        }
    }
    return res;
}

float float_fmod_wrap(float scalar_arg_1,float cast_walk_ptr)

{
  return (scalar_arg_1 / cast_walk_ptr - (float)(int)(scalar_arg_1 / cast_walk_ptr)) * cast_walk_ptr;
}

float math_acos_via_asin_complement(f32 cosVal)

{
  float asinVal;
  
  asinVal = (float)math_scalar_util(cosVal);
  return 1.5707963705062866f - asinVal;
}

f32 matrix_identity_init(f32 *m) {
    mem_zero_dcache(m, 0x30);
    m[8] = 1.0f;
    m[4] = 1.0f;
    m[0] = 1.0f;
    return 1.0f;
}

void vec3_add_inplace(f32 *m, f32 delta_x, f32 delta_y, f32 delta_z)
{
    m[9] += delta_x;
    m[10] += delta_y;
    m[11] += delta_z;
    return;
}

void matrix_scale_mul(s32 dst, f32 x, f32 y, f32 z) {
    f32 tmp_mtx[16];
    matrix_scale_init(tmp_mtx, x, y, z);
    math_scalar_util_3(tmp_mtx, dst, dst);
}

void sincos_rotate_buffer_scaled(s32 scalar_operand, f32 aux_operand)

{
  u8 tmp_mtx [64];
  
  sincos_rotate_buffer_apply(tmp_mtx,aux_operand);
  math_scalar_util_3(tmp_mtx,scalar_operand,scalar_operand);
  return;
}

void rot_matrix_angle_neg_call(s32 scalar_operand, f32 aux_operand)

{
  u8 tmp_mtx [64];
  
  rot_matrix_angle_fill_b(tmp_mtx,aux_operand);
  math_scalar_util_3(tmp_mtx,scalar_operand,scalar_operand);
  return;
}

void rot_matrix_angle_scaled_call(s32 dst, f32 deg) {
    f32 tmp_mtx[16];
    rot_matrix_angle_fill(tmp_mtx, deg);
    math_scalar_util_3(tmp_mtx, dst, dst);
}

void cast_walk_rec_init_triple(CastWalkRec *rec, f32 a, f32 b, f32 c) {
    f32 one = 1.0f;
    f32 zero = 0.0f;
    rec->triple_a = a;
    rec->triple_b = b;
    rec->triple_c = c;
    rec->identity_mat3[2][1] = zero;
    rec->identity_mat3[2][0] = zero;
    rec->identity_mat3[1][2] = zero;
    rec->identity_mat3[1][0] = zero;
    rec->identity_mat3[0][2] = zero;
    rec->identity_mat3[0][1] = zero;
    rec->identity_mat3[2][2] = one;
    rec->identity_mat3[1][1] = one;
    rec->identity_mat3[0][0] = one;
}

void matrix_scale_init(f32 *m, f32 sx, f32 sy, f32 sz) {
    mem_zero_dcache(m, 0x30);
    m[0] = sx;
    m[4] = sy;
    m[8] = sz;
}

void sincos_rotate_buffer_apply(f32 *m, f32 deg) {
    f32 rad = deg * DEG2RAD_F;
    f32 s = math_sin(rad);
    f32 c = math_cos(rad);
    f32 z = 0.0f;
    m[7] = s;
    m[5] = -s;
    m[4] = c;
    m[8] = c;
    m[11] = z;
    m[10] = z;
    m[6] = z;
    m[3] = z;
    m[9] = z;
    m[2] = z;
    m[1] = z;
    m[0] = 1.0f;
}

void rot_matrix_angle_fill_b(f32 *m, f32 deg) {
    f32 rad = deg * (0.0174532924f);
    f32 s = math_sin(rad);
    f32 c = math_cos(rad);
    f32 z = 0.0f;
    m[2] = s;
    m[6] = -s;
    m[0] = c;
    m[8] = c;
    m[11] = z;
    m[10] = z;
    m[7] = z;
    m[5] = z;
    m[9] = z;
    m[3] = z;
    m[1] = z;
    m[4] = (1.0f);
}

void rot_matrix_angle_fill(f32 *m, f32 deg) {
    f32 rad = deg * (0.0174532924f);
    f32 s = math_sin(rad);
    f32 c = math_cos(rad);
    f32 z = 0.0f;
    m[3] = s;
    m[1] = -s;
    m[0] = c;
    m[4] = c;
    m[11] = z;
    m[10] = z;
    m[7] = z;
    m[6] = z;
    m[9] = z;
    m[5] = z;
    m[2] = z;
    m[8] = (1.0f);
}

f32 coldtbl_ratio_scale_f32(f32 valueIn) {
    return (valueIn / coldtbl_ptr.aspect) * ((f32) coldtbl_ptr.full_h / (f32) coldtbl_ptr.h);
}

void drive_trig_pair_step(f32 *q, f32 *axis, f32 angle) {
    f32 x = axis[0];
    f32 y = axis[1];
    f32 half = angle * 0.008726646f;
    f32 z = axis[2];
    f32 len = sqrtf(x * x + y * y + z * z);
    if ((half != 0.0f) & (len != 0.0f)) {
        q[0] = __cosf(half);
        half = math_sin(half) / len;
        q[1] = axis[0] * half;
        q[2] = axis[1] * half;
        q[3] = axis[2] * half;
    } else {
        q[3] = 0.0f;
        q[2] = 0.0f;
        q[1] = 0.0f;
        q[0] = 1.0f;
    }
}

void quat_to_matrix_convert(f32 *q, f32 *m) {
    f32 s = 2.0f / ((q[1] * q[1]) + (q[2] * q[2]) + (q[3] * q[3]) + (q[0] * q[0]));
    f32 xs = q[1] * s;
    f32 ys = q[2] * s;
    f32 zs = q[3] * s;
    f32 wy = q[0] * ys;
    f32 wz = q[0] * zs;
    f32 yy = q[2] * ys;
    f32 zz = q[3] * zs;
    f32 xy = q[1] * ys;
    f32 xz = q[1] * zs;
    f32 xx = q[1] * xs;
    f32 wx = q[0] * xs;
    f32 yz = q[2] * zs;
    m[0] = 1.0f - (yy + zz);
    m[3] = xy + wz;
    m[6] = xz - wy;
    m[1] = xy - wz;
    m[4] = 1.0f - (xx + zz);
    m[7] = yz + wx;
    m[2] = xz + wy;
    m[5] = yz - wx;
    m[8] = 1.0f - (xx + yy);
    m[9] = m[10] = m[11] = 0.0f;
}

static inline void quat_to_mtx33(f32 *dst, f32 *q) {
    f32 s = 2.0f / ((q[1] * q[1]) + (q[2] * q[2]) + (q[3] * q[3]) + (q[0] * q[0]));
    f32 xs = q[1] * s;
    f32 ys = q[2] * s;
    f32 zs = q[3] * s;
    f32 wy = q[0] * ys;
    f32 wz = q[0] * zs;
    f32 yy = q[2] * ys;
    f32 zz = q[3] * zs;
    f32 xy = q[1] * ys;
    f32 xz = q[1] * zs;
    f32 xx = q[1] * xs;
    f32 wx = q[0] * xs;
    f32 yz = q[2] * zs;
    dst[0] = 1.0f - (yy + zz);
    dst[3] = xy + wz;
    dst[6] = xz - wy;
    dst[1] = xy - wz;
    dst[4] = 1.0f - (xx + zz);
    dst[7] = yz + wx;
    dst[2] = xz + wy;
    dst[5] = yz - wx;
    dst[8] = 1.0f - (xx + yy);
    dst[11] = 0.0f;
    dst[10] = 0.0f;
    dst[9] = 0.0f;
}

void quat_to_matrix_convert_b(void *pNodeMatrix, f32 *q) {
    f32 m[16];
    quat_to_mtx33(m, q);
    math_scalar_util_3(m, pNodeMatrix, pNodeMatrix);
}

void quat_slerp_step(f32 *q0, f32 *q1, f32 t, f32 *out) {
    f32 tmp[16];
    f32 *a = q0;
    f32 dot = a[1] * q1[1] + a[2] * q1[2] + a[3] * q1[3] + a[0] * q1[0];
    f32 scale0;
    f32 scale1;
    if (dot < 0.0f) {
        tmp[1] = -a[1];
        tmp[2] = -a[2];
        tmp[3] = -a[3];
        dot = -dot;
        tmp[0] = -a[0];
        a = tmp;
    }
    if (dot > 1.0f) {
        dot = 1.0f;
    }
    if (1.0f - dot > 0.00001f) {
        f32 theta = HALF_PI_F - math_scalar_util(dot);
        f32 sin_t = math_sin(theta);
        scale0 = math_sin((1.0f - t) * theta) / sin_t;
        scale1 = math_sin(t * theta) / sin_t;
    } else {
        scale0 = 1.0f - t;
        scale1 = t;
    }
    out[1] = scale0 * a[1] + scale1 * q1[1];
    out[2] = scale0 * a[2] + scale1 * q1[2];
    out[3] = scale0 * a[3] + scale1 * q1[3];
    out[0] = scale0 * a[0] + scale1 * q1[0];
}

f32 vec3_length(f32 *v) {
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

f32 vec3_normalize(f32 *v) {
    f32 x = v[0];
    f32 y = v[1];
    f32 z = v[2];
    f32 len_sq = x * x + y * y + z * z;
    if ((len_sq != 1.0f) & (len_sq != 0.0f)) {
        f32 inv;
        len_sq = sqrtf(len_sq);
        inv = 1.0f / len_sq;
        v[0] = x * inv;
        v[1] = y * inv;
        v[2] = z * inv;
    }
    return len_sq;
}

f32 math_scalar_util_2(f32 *dst, f32 *src) {
    f32 x = src[0];
    f32 y = src[1];
    f32 z = src[2];
    f32 len_sq = x * x + y * y + z * z;
    f32 inv;
    if ((len_sq != 1.0f) & (len_sq != 0.0f)) {
        len_sq = sqrtf(len_sq);
        inv = 1.0f / len_sq;
    } else {
        inv = 1.0f;
    }
    dst[0] = src[0] * inv;
    dst[1] = src[1] * inv;
    dst[2] = src[2] * inv;
    return len_sq;
}

void quat_from_unit_axis_angle(f32 *q, f32 *axis, f32 deg) {
    f32 half = deg * 0.008726646f;
    f32 s;
    q[0] = __cosf(half);
    s = math_sin(half);
    q[1] = axis[0] * s;
    q[2] = axis[1] * s;
    q[3] = axis[2] * s;
}

void quat_from_cardinal_axis_angle(f32 *q, u8 axis_idx, f32 deg) {
    f32 z = 0.0f;
    f32 half;
    q[3] = z;
    q[2] = z;
    q[1] = z;
    half = deg * 0.008726646f;
    switch (axis_idx) {
    case AXIS_X:
        q[1] = 1.0f;
        break;
    case AXIS_Y:
        q[2] = 1.0f;
        break;
    case AXIS_Z:
        q[3] = 1.0f;
        break;
    case AXIS_NEG_X:
        q[1] = -1.0f;
        break;
    case AXIS_NEG_Y:
        q[2] = -1.0f;
        break;
    case AXIS_NEG_Z:
        q[3] = -1.0f;
        break;
    }
    q[0] = __cosf(half);
    half = math_sin(half);
    q[1] *= half;
    q[2] *= half;
    q[3] *= half;
}

void perspective_matrix_build(f32 *m, f32 fov, f32 aspect, f32 near_z, f32 far_z) {
    f32 half_rad;
    f32 cot;
    f32 a;
    f32 b;
    f32 c;

    mem_zero_dcache(m, 0x40);
    half_rad = fov * 0.008726646f;
    cot = __cosf(half_rad) / math_sin(half_rad);
    a = -((near_z + far_z) / (near_z - far_z));
    b = (2.0f * near_z * far_z) / (near_z - far_z);
    c = cot / aspect;
    m[5] = cot;
    m[11] = b;
    m[14] = 1.0f;
    m[10] = a;
    m[0] = c;
}
