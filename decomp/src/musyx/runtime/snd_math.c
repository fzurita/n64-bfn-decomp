#include "musyx_types.h"
#include "types.h"

void salInvertMatrix(SND_FMATRIX *out, SND_FMATRIX *in) {
    f32 c0;
    f32 c1;
    f32 c2;
    f32 invDet;
    f32 nInvDet;
    f32 m00, m01, m02;
    f32 m10, m11, m12;
    f32 m20, m21, m22;

    c0 = in->m[1][1] * in->m[2][2] - in->m[2][1] * in->m[1][2];
    c1 = -(in->m[1][0] * in->m[2][2] - in->m[2][0] * in->m[1][2]);
    c2 = in->m[1][0] * in->m[2][1] - in->m[2][0] * in->m[1][1];
    invDet = 1.0f / (in->m[0][0] * c0 + in->m[0][1] * c1 + in->m[0][2] * c2);

    m00 = invDet * c0;
    m10 = invDet * c1;
    m20 = invDet * c2;
    out->m[0][0] = m00;
    out->m[1][0] = m10;
    out->m[2][0] = m20;

    nInvDet = -invDet;
    m01 = nInvDet * (in->m[0][1] * in->m[2][2] - in->m[2][1] * in->m[0][2]);
    out->m[0][1] = m01;
    m11 = invDet * (in->m[0][0] * in->m[2][2] - in->m[2][0] * in->m[0][2]);
    out->m[1][1] = m11;
    m21 = nInvDet * (in->m[0][0] * in->m[2][1] - in->m[2][0] * in->m[0][1]);
    out->m[2][1] = m21;

    m02 = invDet * (in->m[0][1] * in->m[1][2] - in->m[1][1] * in->m[0][2]);
    out->m[0][2] = m02;
    m12 = nInvDet * (in->m[0][0] * in->m[1][2] - in->m[1][0] * in->m[0][2]);
    out->m[1][2] = m12;
    m22 = invDet * (in->m[0][0] * in->m[1][1] - in->m[1][0] * in->m[0][1]);
    out->m[2][2] = m22;

    out->t[0] = -in->t[0] * m00 - in->t[1] * m01 - in->t[2] * m02;
    out->t[1] = -in->t[0] * m10 - in->t[1] * m11 - in->t[2] * m12;
    out->t[2] = -in->t[0] * m20 - in->t[1] * m21 - in->t[2] * m22;
}

void salApplyMatrix(SND_FMATRIX *mat, SND_FVECTOR *in, SND_FVECTOR *out) {
    out->x = mat->m[0][0] * in->x + mat->m[0][1] * in->y + mat->m[0][2] * in->z + mat->t[0];
    out->y = mat->m[1][0] * in->x + mat->m[1][1] * in->y + mat->m[1][2] * in->z + mat->t[1];
    out->z = mat->m[2][0] * in->x + mat->m[2][1] * in->y + mat->m[2][2] * in->z + mat->t[2];
}
