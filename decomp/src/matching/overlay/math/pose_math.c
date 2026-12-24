/* Merged Pure-C TU: overlay/math/pose_math (9 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"


typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ActorPose;

typedef struct {
    f32 m[3][3];
    Vec3f pos;
} Mtx34f;

typedef struct {
    Vec3f r0;
    Vec3f r1;
    Vec3f r2;
} Mtx3f;

typedef struct {
    f32 m[3][3];
} RotMat3f;

typedef struct {
    Vec3f v;
    u8 pad[0x34];
} Vec3fPadded;

extern void drive_trig_pair_step(void *, s32, f32);
extern void sincos_rotate_buffer_apply(void *, f32);
extern void rot_matrix_angle_neg_call(f32 (*)[3], f32);
extern void rot_matrix_angle_scaled_call(f32 (*)[3], f32);
extern f32 math_scalar_util_1(f32, f32);
extern void rot_matrix_angle_fill_b(RotMat3f *, f32);
extern void math_scalar_util_4(RotMat3f *, Vec3f *, Vec3f *);
void basis_orthonormalize(ActorPose *pose);

extern f32 vec3_normalize(void *);
extern void vec3_cross(void *, void *, void *);
extern void quat_rotate_vector(void *, void *, void *);

void pose_orthonormalize_clamp(ActorPose *pose) {

    Vec3f right;
    Vec3f *fwd;
    Vec3f *up;

    fwd = &pose->fwd;
    vec3_normalize(fwd);
    up = &pose->up;
    vec3_cross(&right, up, fwd);
    vec3_normalize(&right);
    vec3_cross(up, fwd, &right);
    if (fabsf(pose->fwd.x) < 1e-7f) {
        pose->fwd.x = 0.0f;
    }
    if (fabsf(pose->fwd.y) < 1e-7f) {
        pose->fwd.y = 0.0f;
    }
    if (fabsf(pose->fwd.z) < 1e-7f) {
        pose->fwd.z = 0.0f;
    }
    if (fabsf(pose->up.x) < 1e-7f) {
        pose->up.x = 0.0f;
    }
    if (fabsf(pose->up.y) < 1e-7f) {
        pose->up.y = 0.0f;
    }
    if (fabsf(pose->up.z) < 1e-7f) {
        pose->up.z = 0.0f;
    }
}

void pose_to_mtx34_scaled(Mtx34f *out_mtx, ActorPose *pose, f32 uniform_scale) {
    out_mtx->m[0][0] = ((pose->up.y * pose->fwd.z) - (pose->up.z * pose->fwd.y)) * uniform_scale;
    out_mtx->m[1][0] = ((pose->up.z * pose->fwd.x) - (pose->up.x * pose->fwd.z)) * uniform_scale;
    out_mtx->m[2][0] = ((pose->up.x * pose->fwd.y) - (pose->up.y * pose->fwd.x)) * uniform_scale;
    out_mtx->m[0][1] = pose->up.x * uniform_scale;
    out_mtx->m[1][1] = pose->up.y * uniform_scale;
    out_mtx->m[2][1] = pose->up.z * uniform_scale;
    out_mtx->m[0][2] = pose->fwd.x * uniform_scale;
    out_mtx->m[1][2] = pose->fwd.y * uniform_scale;
    out_mtx->m[2][2] = pose->fwd.z * uniform_scale;
    out_mtx->pos.x = pose->pos.x;
    out_mtx->pos.y = pose->pos.y;
    out_mtx->pos.z = pose->pos.z;
}

void pose_to_mtx34_vec_scale(Mtx34f *out_mtx, ActorPose *pose, Vec3f *scale_vec) {
    out_mtx->m[0][0] = ((pose->up.y * pose->fwd.z) - (pose->up.z * pose->fwd.y)) * scale_vec->x;
    out_mtx->m[1][0] = ((pose->up.z * pose->fwd.x) - (pose->up.x * pose->fwd.z)) * scale_vec->x;
    out_mtx->m[2][0] = ((pose->up.x * pose->fwd.y) - (pose->up.y * pose->fwd.x)) * scale_vec->x;
    out_mtx->m[0][1] = pose->up.x * scale_vec->y;
    out_mtx->m[1][1] = pose->up.y * scale_vec->y;
    out_mtx->m[2][1] = pose->up.z * scale_vec->y;
    out_mtx->m[0][2] = pose->fwd.x * scale_vec->z;
    out_mtx->m[1][2] = pose->fwd.y * scale_vec->z;
    out_mtx->m[2][2] = pose->fwd.z * scale_vec->z;
    out_mtx->pos.x = pose->pos.x;
    out_mtx->pos.y = pose->pos.y;
    out_mtx->pos.z = pose->pos.z;
}

void matrix_scatter_copy_orthonormalize(ActorPose *out_pose, Mtx34f *src_mtx) {
    out_pose->pos.x = src_mtx->pos.x;
    out_pose->pos.y = src_mtx->pos.y;
    out_pose->pos.z = src_mtx->pos.z;
    out_pose->fwd.x = src_mtx->m[0][2];
    out_pose->fwd.y = src_mtx->m[1][2];
    out_pose->fwd.z = src_mtx->m[2][2];
    out_pose->up.x = src_mtx->m[0][1];
    out_pose->up.y = src_mtx->m[1][1];
    out_pose->up.z = src_mtx->m[2][1];
    basis_orthonormalize(out_pose);
}

void basis_orthonormalize(ActorPose *pose) {

    Vec3f *fwd;
    Vec3fPadded right;

    fwd = &pose->fwd;
    vec3_normalize(fwd);
    vec3_cross(&right.v, &pose->up, fwd);
    vec3_normalize(&right.v);
    vec3_cross(&pose->up, fwd, &right.v);
}

void mtx3_orthonormalize_up(Mtx3f *mtx) {

    Vec3f side;
    f32 len_sq;

    vec3_normalize(&mtx->r2.x);
    vec3_cross(&side.x, &mtx->r2.x, &mtx->r1.x);
    len_sq = side.x * side.x + side.y * side.y + side.z * side.z;
    if (len_sq > 0.0f) {
        len_sq = 1.0f / sqrtf(len_sq);
        side.x *= len_sq;
        side.y *= len_sq;
        side.z *= len_sq;
        vec3_cross(&mtx->r1.x, &side.x, &mtx->r2.x);
    }
}

ActorPose *pose_rotate_by_quat(ActorPose *pose, void *quat, s32 rotate_vel) {

    Vec3fPadded right;
    Vec3f *fwd;
    Vec3f *up;
    Vec3f *vel;

    fwd = &pose->fwd;
    quat_rotate_vector(quat, fwd, fwd);
    up = &pose->up;
    quat_rotate_vector(quat, up, up);
    vel = &pose->vel;
    if (rotate_vel != 0) {
        quat_rotate_vector(quat, vel, vel);
    }
    vec3_normalize(fwd);
    vec3_cross(&right.v, up, fwd);
    vec3_normalize(&right.v);
    vec3_cross(up, fwd, &right.v);
    return pose;
}

static __inline__ ActorPose *pose_rotate_by_quat_inline(ActorPose *pose, void *quat, s32 rotate_vel) {

    Vec3fPadded right;
    Vec3f *fwd;
    Vec3f *up;
    Vec3f *vel;

    fwd = &pose->fwd;
    quat_rotate_vector(quat, fwd, fwd);
    up = &pose->up;
    quat_rotate_vector(quat, up, up);
    vel = &pose->vel;
    if (rotate_vel != 0) {
        quat_rotate_vector(quat, vel, vel);
    }
    vec3_normalize(fwd);
    vec3_cross(&right.v, up, fwd);
    vec3_normalize(&right.v);
    vec3_cross(up, fwd, &right.v);
    return pose;
}

ActorPose *pose_rotate_axis_angle(ActorPose *pose, s32 axis, f32 angle, s32 rotate_vel) {
    u8 quat_buf[64];

    drive_trig_pair_step(quat_buf, axis, angle);
    return pose_rotate_by_quat_inline(pose, quat_buf, rotate_vel);
}

void pose_set_euler(ActorPose *pose, f32 pitch_deg, f32 yaw_deg, f32 roll_deg) {
    f32 rot[3][3];

    sincos_rotate_buffer_apply(rot, pitch_deg);
    rot_matrix_angle_neg_call(rot, yaw_deg);
    rot_matrix_angle_scaled_call(rot, roll_deg);
    pose->fwd.x = rot[0][2];
    pose->fwd.y = rot[1][2];
    pose->fwd.z = rot[2][2];
    pose->up.x = rot[0][1];
    pose->up.y = rot[1][1];
    pose->up.z = rot[2][1];
}

void pose_to_euler(ActorPose *pose, Vec3f *euler_out) {
    Vec3f rot_fwd;
    Vec3f rot_up;
    RotMat3f inv_rot;
    f32 yaw;
    f32 pitch;

    yaw = math_scalar_util_1(pose->fwd.x, pose->fwd.z) * RAD2DEG_F;
    euler_out->y = yaw;
    rot_matrix_angle_fill_b(&inv_rot, -yaw);
    math_scalar_util_4(&inv_rot, &pose->fwd, &rot_fwd);
    math_scalar_util_4(&inv_rot, &pose->up, &rot_up);
    rot_fwd.x = 0.0f;
    pitch = math_scalar_util_1(rot_fwd.y, rot_fwd.z) * RAD2DEG_F;
    euler_out->x = -pitch;
    sincos_rotate_buffer_apply(&inv_rot, pitch);
    math_scalar_util_4(&inv_rot, &rot_up, &rot_fwd);
    if (rot_fwd.y >= 0.0f) {
        euler_out->z = 0.0f;
    } else {
        euler_out->z = 180.0f;
        euler_out->x = -euler_out->x;
        euler_out->y = -euler_out->y;
    }
}
