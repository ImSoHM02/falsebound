// Adapted from doldecomp/melee src/sysdolphin/baselib/mtx.c @ 3a2a8c0
#include "mtx.h"

#include <math.h>

#include "debug.h"

double sin(double);
double cos(double);
double asin(double);
double atan2(double, double);

#define EPSILON 0.0000000001f
#define FLOAT_MIN 1.1754943E-38f

HSD_ObjAllocData HSD_Mtx_804C2310;
HSD_ObjAllocData HSD_Mtx_804C233C;

/// Calculates the determinant of the top 3x3 section of a 3x4 matrix
static inline f32 HSD_CalcDeterminantMatrix3x4(Mtx m)
{
    return m[0][0] * m[1][1] * m[2][2] + m[0][1] * m[1][2] * m[2][0] +
           m[0][2] * m[1][0] * m[2][1] - m[2][0] * m[1][1] * m[0][2] -
           m[1][0] * m[0][1] * m[2][2] - m[0][0] * m[2][1] * m[1][2];
}

int HSD_MtxInverseConcat(Mtx inv, Mtx src, Mtx dest)
{
    Mtx m;
    f32 det;
    f32 i00, i01, i02;
    f32 i10, i11, i12;
    f32 i20, i21, i22;
    f32 t0, t1, t2;

    /* The determinant is written out here instead of calling
       HSD_CalcDeterminantMatrix3x4, and the inverse is computed in row-major
       order (Melee's decomp orders these statements differently): GC/1.3.2
       only reproduces the original's FP register assignment this way. */
    det = inv[0][0] * inv[1][1] * inv[2][2] +
          inv[0][1] * inv[1][2] * inv[2][0] +
          inv[0][2] * inv[1][0] * inv[2][1] -
          inv[2][0] * inv[1][1] * inv[0][2] -
          inv[1][0] * inv[0][1] * inv[2][2] -
          inv[0][0] * inv[2][1] * inv[1][2];

    if (det == 0.0f) {
        return 0;
    }

    det = 1.0f / det;
    i00 = ((inv[1][1] * inv[2][2]) - (inv[2][1] * inv[1][2])) * det;
    i01 = (-((inv[0][1] * inv[2][2]) - (inv[2][1] * inv[0][2]))) * det;
    i02 = ((inv[0][1] * inv[1][2]) - (inv[1][1] * inv[0][2])) * det;
    i10 = (-((inv[1][0] * inv[2][2]) - (inv[2][0] * inv[1][2]))) * det;
    i11 = ((inv[0][0] * inv[2][2]) - (inv[2][0] * inv[0][2])) * det;
    i12 = (-((inv[0][0] * inv[1][2]) - (inv[1][0] * inv[0][2]))) * det;
    i20 = ((inv[1][0] * inv[2][1]) - (inv[2][0] * inv[1][1])) * det;
    i21 = (-((inv[0][0] * inv[2][1]) - (inv[2][0] * inv[0][1]))) * det;
    i22 = ((inv[0][0] * inv[1][1]) - (inv[1][0] * inv[0][1])) * det;
    t0 = -((i02 * inv[2][3]) - (((-i00) * inv[0][3]) - (i01 * inv[1][3])));
    t1 = -((i12 * inv[2][3]) - (((-i10) * inv[0][3]) - (i11 * inv[1][3])));
    t2 = -((i22 * inv[2][3]) - (((-i20) * inv[0][3]) - (i21 * inv[1][3])));

    if (inv == dest || src == dest) {
        m[0][0] = i02 * src[2][0] + (i00 * src[0][0] + i01 * src[1][0]);
        m[0][1] = i02 * src[2][1] + (i00 * src[0][1] + i01 * src[1][1]);
        m[0][2] = i02 * src[2][2] + (i00 * src[0][2] + i01 * src[1][2]);
        m[0][3] = i02 * src[2][3] +
                  (i00 * src[0][3] + i01 * src[1][3]) + t0;
        m[1][0] = i12 * src[2][0] + (i10 * src[0][0] + i11 * src[1][0]);
        m[1][1] = i12 * src[2][1] + (i10 * src[0][1] + i11 * src[1][1]);
        m[1][2] = i12 * src[2][2] + (i10 * src[0][2] + i11 * src[1][2]);
        m[1][3] = i12 * src[2][3] +
                  (i10 * src[0][3] + i11 * src[1][3]) + t1;
        m[2][0] = i22 * src[2][0] + (i20 * src[0][0] + i21 * src[1][0]);
        m[2][1] = i22 * src[2][1] + (i20 * src[0][1] + i21 * src[1][1]);
        m[2][2] = i22 * src[2][2] + (i20 * src[0][2] + i21 * src[1][2]);
        m[2][3] = i22 * src[2][3] +
                  (i20 * src[0][3] + i21 * src[1][3]) + t2;

        MTXCopy(m, dest);
    } else {
        dest[0][0] =
            i02 * src[2][0] + (i00 * src[0][0] + i01 * src[1][0]);
        dest[0][1] =
            i02 * src[2][1] + (i00 * src[0][1] + i01 * src[1][1]);
        dest[0][2] =
            i02 * src[2][2] + (i00 * src[0][2] + i01 * src[1][2]);
        dest[0][3] = i02 * src[2][3] +
                     (i00 * src[0][3] + i01 * src[1][3]) + t0;
        dest[1][0] =
            i12 * src[2][0] + (i10 * src[0][0] + i11 * src[1][0]);
        dest[1][1] =
            i12 * src[2][1] + (i10 * src[0][1] + i11 * src[1][1]);
        dest[1][2] =
            i12 * src[2][2] + (i10 * src[0][2] + i11 * src[1][2]);
        dest[1][3] = i12 * src[2][3] +
                     (i10 * src[0][3] + i11 * src[1][3]) + t1;
        dest[2][0] =
            i22 * src[2][0] + (i20 * src[0][0] + i21 * src[1][0]);
        dest[2][1] =
            i22 * src[2][1] + (i20 * src[0][1] + i21 * src[1][1]);
        dest[2][2] =
            i22 * src[2][2] + (i20 * src[0][2] + i21 * src[1][2]);
        dest[2][3] = i22 * src[2][3] +
                     (i20 * src[0][3] + i21 * src[1][3]) + t2;
    }
    return 1;
}

void HSD_MtxInverse(Mtx src, Mtx dest)
{
    Mtx tempMatrix;
    Mtx* m;
    f32 det = HSD_CalcDeterminantMatrix3x4(src);

    if (fabsf_bitwise(det) < EPSILON) {
        MTXIdentity(dest);
        return;
    }

    if (src == dest) {
        MTXCopy(src, tempMatrix);
        m = &tempMatrix;
    } else {
        m = (Mtx*) src;
    }

    det = 1.0f / det;

    dest[0][0] = ((*m)[1][1] * (*m)[2][2] - (*m)[2][1] * (*m)[1][2]) * det;
    dest[0][1] = -((*m)[0][1] * (*m)[2][2] - (*m)[2][1] * (*m)[0][2]) * det;
    dest[0][2] = ((*m)[0][1] * (*m)[1][2] - (*m)[1][1] * (*m)[0][2]) * det;
    dest[1][0] = -((*m)[1][0] * (*m)[2][2] - (*m)[2][0] * (*m)[1][2]) * det;
    dest[1][1] = ((*m)[0][0] * (*m)[2][2] - (*m)[2][0] * (*m)[0][2]) * det;
    dest[1][2] = -((*m)[0][0] * (*m)[1][2] - (*m)[1][0] * (*m)[0][2]) * det;
    dest[2][0] = ((*m)[1][0] * (*m)[2][1] - (*m)[2][0] * (*m)[1][1]) * det;
    dest[2][1] = -((*m)[0][0] * (*m)[2][1] - (*m)[2][0] * (*m)[0][1]) * det;
    dest[2][2] = ((*m)[0][0] * (*m)[1][1] - (*m)[1][0] * (*m)[0][1]) * det;

    dest[0][3] = -(dest[0][2] * src[2][3] -
                   (-dest[0][0] * src[0][3] - dest[0][1] * src[1][3]));
    dest[1][3] = -(dest[1][2] * src[2][3] -
                   (-dest[1][0] * src[0][3] - dest[1][1] * src[1][3]));
    dest[2][3] = -(dest[2][2] * src[2][3] -
                   (-dest[2][0] * src[0][3] - dest[2][1] * src[1][3]));
}

void HSD_MtxInverseTranspose(Mtx src, Mtx dest)
{
    Mtx* m;
    Mtx tempMatrix;
    f32 det = HSD_CalcDeterminantMatrix3x4(src);

    m = (Mtx*) src;

    if (fabsf_bitwise(det) < EPSILON) {
        if (*m != dest) {
            MTXCopy(*m, dest);
        }
    } else {
        if (*m == dest) {
            MTXCopy(*m, tempMatrix);
            m = &tempMatrix;
        }

        det = 1.0f / det;

        // This needs to be in a different order than in HSD_MtxInverse for
        // some reason
        dest[0][0] =
            (((*m)[1][1] * (*m)[2][2]) - ((*m)[2][1] * (*m)[1][2])) * det;
        dest[1][0] =
            -(((*m)[0][1] * (*m)[2][2]) - ((*m)[2][1] * (*m)[0][2])) * det;
        dest[2][0] =
            (((*m)[0][1] * (*m)[1][2]) - ((*m)[1][1] * (*m)[0][2])) * det;
        dest[0][1] =
            -(((*m)[1][0] * (*m)[2][2]) - ((*m)[2][0] * (*m)[1][2])) * det;
        dest[1][1] =
            (((*m)[0][0] * (*m)[2][2]) - ((*m)[2][0] * (*m)[0][2])) * det;
        dest[2][1] =
            -(((*m)[0][0] * (*m)[1][2]) - ((*m)[1][0] * (*m)[0][2])) * det;
        dest[0][2] =
            (((*m)[1][0] * (*m)[2][1]) - ((*m)[2][0] * (*m)[1][1])) * det;
        dest[1][2] =
            -(((*m)[0][0] * (*m)[2][1]) - ((*m)[2][0] * (*m)[0][1])) * det;
        dest[2][2] =
            (((*m)[0][0] * (*m)[1][1]) - ((*m)[1][0] * (*m)[0][1])) * det;
        dest[0][3] = 0;
        dest[1][3] = 0;
        dest[2][3] = 0;
    }
}

static inline f32 calcVal(f32 x, f32 y)
{
    if (x == 0.0F) {
        if (y >= 0.0F) {
            return 1.5707964F;
        } else {
            return -1.5707964F;
        }
    } else {
        return atan2(y, x);
    }
}

void HSD_MtxGetRotation(Mtx m, Vec3* vec)
{
    f32 length0;
    f32 length1;
    f32 length2;
    f32 testVal_1;
    f32 val_01;
    f32 cosY;

    length0 = sqrtf(m[0][0] * m[0][0] + m[1][0] * m[1][0] + m[2][0] * m[2][0]);
    if (!(length0 < FLOAT_MIN)) {
        length1 =
            sqrtf(m[0][1] * m[0][1] + m[1][1] * m[1][1] + m[2][1] * m[2][1]);
        if (!(length1 < FLOAT_MIN)) {
            length2 = sqrtf(m[0][2] * m[0][2] + m[1][2] * m[1][2] +
                            m[2][2] * m[2][2]);
            if (!(length2 < FLOAT_MIN)) {
                testVal_1 = -m[2][0];
                testVal_1 /= length0;

                if (testVal_1 >= 1.0f) {
                    val_01 = 1.5707964F;
                } else if (testVal_1 <= -1.0f) {
                    val_01 = -1.5707964F;
                } else {
                    val_01 = asin(testVal_1);
                }

                vec->y = val_01;

                cosY = cos(vec->y);
                if (cosY >= FLOAT_MIN) {
                    f32 testVal_2_pre = m[2][2] / length2;
                    f32 testVal_3_pre = m[2][1] / length1;

                    vec->x = calcVal(testVal_2_pre, testVal_3_pre);
                    vec->z = calcVal(m[0][0], m[1][0]);
                    return;
                }

                vec->x = calcVal(m[1][1], m[0][1]);
                vec->z = 0;
                return;
            }
        }
    }

    vec->x = 0;
    vec->y = 0;
    vec->z = 0;
}

/// These parameters may not be right
void HSD_MtxGetTranslate(Mtx mat, Vec3* vec)
{
    vec->x = mat[0][3];
    vec->y = mat[1][3];
    vec->z = mat[2][3];
}

void HSD_MtxGetScale(Mtx arg0, Vec3* arg1)
{
    f64 scale;

    u8 _[8];

    Vec3 vec1;
    Vec3 vec2;
    Vec3 vec3;
    Vec3 vec4;

    vec1.x = arg0[0][0];
    vec1.y = arg0[1][0];
    vec1.z = arg0[2][0];

    arg1->x = VECMag(&vec1);
    VECNormalize(&vec1, &vec1);

    vec2.x = arg0[0][1];
    vec2.y = arg0[1][1];
    vec2.z = arg0[2][1];

    VECScale(&vec1, &vec4, VECDotProduct(&vec1, &vec2));
    VECSubtract(&vec2, &vec4, &vec2);
    arg1->y = VECMag(&vec2);
    VECNormalize(&vec2, &vec2);

    vec3.x = arg0[0][2];
    vec3.y = arg0[1][2];
    vec3.z = arg0[2][2];

    VECScale(&vec2, &vec4, VECDotProduct(&vec2, &vec3));
    VECSubtract(&vec3, &vec4, &vec3);
    VECScale(&vec1, &vec4, VECDotProduct(&vec1, &vec3));
    VECSubtract(&vec3, &vec4, &vec3);
    arg1->z = VECMag(&vec3);
    VECNormalize(&vec3, &vec3);
    VECCrossProduct(&vec2, &vec3, &vec4);

    if (VECDotProduct(&vec1, &vec4) < 0.0) {
        scale = -1.0;
        arg1->x *= scale;
        arg1->y *= scale;
        arg1->z *= scale;
    }
}

void HSD_MkRotationMtx(Mtx arg0, Vec3* arg1)
{
    f32 sinX;
    f32 cosX;
    f32 sinY;
    f32 cosY;
    f32 sinZ;
    f32 cosZ;
    f32 temp1;
    f32 temp2;

    sinX = sin(arg1->x);
    cosX = cos(arg1->x);
    sinY = sin(arg1->y);
    cosY = cos(arg1->y);
    sinZ = sin(arg1->z);
    cosZ = cos(arg1->z);

    temp1 = sinX * sinY;
    arg0[0][0] = cosY * cosZ;
    arg0[1][0] = cosY * sinZ;
    arg0[2][0] = -sinY;
    temp2 = cosX * sinY;
    arg0[0][1] = (cosZ * temp1) - (cosX * sinZ);
    arg0[1][1] = (sinZ * temp1) + (cosX * cosZ);
    arg0[2][1] = sinX * cosY;
    arg0[0][2] = (cosZ * temp2) + (sinX * sinZ);
    arg0[1][2] = (sinZ * temp2) - (sinX * cosZ);
    arg0[2][2] = cosX * cosY;
    arg0[0][3] = 0;
    arg0[1][3] = 0;
    arg0[2][3] = 0;
}

void HSD_MtxQuat(Mtx arg0, Quaternion* arg1)
{
    MTXQuat(arg0, arg1);
}

void HSD_MtxSRT(Mtx m, Vec3* vec1, Vec3* vec2, Vec3* vec3, Vec3* vec4)
{
    f32 sinX = sin(vec2->x);
    f32 cosX = cos(vec2->x);
    f32 sinY = sin(vec2->y);
    f32 cosY = cos(vec2->y);
    f32 sinZ = sin(vec2->z);
    f32 cosZ = cos(vec2->z);

    f32 vec1x_2;
    f32 vec1y_2;
    f32 vec1z_2;
    f32 vec1x_1;
    f32 vec1y_1;
    f32 vec1z_1;
    f32 vec1x;
    f32 vec1y;
    f32 vec1z;

    vec1x_2 = vec1x_1 = vec1x = vec1->x;
    vec1y_2 = vec1y_1 = vec1y = vec1->y;
    vec1z_2 = vec1z_1 = vec1z = vec1->z;

    if (vec4 != NULL) {
        f32 temp1 = 1.0 / vec4->x;
        f32 temp2 = 1.0 / vec4->y;
        f32 temp3 = 1.0 / vec4->z;

        vec1y_2 *= vec4->y * temp1;
        vec1z_2 *= vec4->z * temp1;
        vec1x_1 *= vec4->x * temp2;
        vec1z_1 *= vec4->z * temp2;
        vec1x *= vec4->x * temp3;
        vec1y *= vec4->y * temp3;
    }

    m[0][0] = cosZ * (vec1x_2 * cosY);
    m[1][0] = sinZ * (vec1x_1 * cosY);
    m[2][0] = -vec1x * sinY;
    m[0][1] = vec1y_2 * ((cosZ * (sinX * sinY)) - (cosX * sinZ));
    m[1][1] = vec1y_1 * ((sinZ * (sinX * sinY)) + (cosX * cosZ));
    m[2][1] = cosY * (vec1y * sinX);
    m[0][2] = vec1z_2 * ((cosZ * (cosX * sinY)) + (sinX * sinZ));
    m[1][2] = vec1z_1 * ((sinZ * (cosX * sinY)) - (sinX * cosZ));
    m[2][2] = cosY * (vec1z * cosX);
    m[0][3] = vec3->x;
    m[1][3] = vec3->y;
    m[2][3] = vec3->z;
}

void HSD_MtxSRTQuat(Mtx arg0, Vec3* arg1, Quaternion* arg2, Vec3* arg3,
                    Vec3* arg4)
{
    Mtx temp;

    MTXScale(arg0, arg1->x, arg1->y, arg1->z);

    if (arg4 != NULL) {
        MTXScale(temp, arg4->x, arg4->y, arg4->z);
        MTXConcat(temp, arg0, arg0);
    }

    MTXQuat(temp, arg2);
    MTXConcat(temp, arg0, arg0);

    if (arg4 != NULL) {
        MTXScale(temp, 1.0 / arg4->x, 1.0 / arg4->y, 1.0 / arg4->z);
        MTXConcat(temp, arg0, arg0);
    }

    PSMTXTrans(temp, arg3->x, arg3->y, arg3->z);
    MTXConcat(temp, arg0, arg0);
}

/// might be a fakematch?
void HSD_MtxScaledAdd(Mtx arg0, Mtx arg1, Mtx arg2, f32 arg3)
{
    f32* arr0 = (&arg0[0][0]);
    f32* arr1 = (&arg1[0][0]);
    f32* arr2 = (&arg2[0][0]);

    *arr2++ = *arr1++ + (arg3 * *arr0++);
    *arr2++ = *arr1++ + (arg3 * *arr0++);
    *arr2++ = *arr1++ + (arg3 * *arr0++);
    *arr2++ = *arr1++ + (arg3 * *arr0++);

    *arr2++ = *arr1++ + (arg3 * *arr0++);
    *arr2++ = *arr1++ + (arg3 * *arr0++);
    *arr2++ = *arr1++ + (arg3 * *arr0++);
    *arr2++ = *arr1++ + (arg3 * *arr0++);

    *arr2++ = *arr1++ + (arg3 * *arr0++);
    *arr2++ = *arr1++ + (arg3 * *arr0++);
    *arr2++ = *arr1++ + (arg3 * *arr0++);
    *arr2++ = *arr1++ + (arg3 * *arr0++);
}

void* HSD_VecAlloc(void)
{
    void* vec = HSD_ObjAlloc(&HSD_Mtx_804C2310);

    HSD_ASSERT(0x337, vec);

    return vec;
}

void HSD_VecFree(void* arg0)
{
    if (arg0 != NULL) {
        HSD_ObjFree(&HSD_Mtx_804C2310, arg0);
    }
}

void* HSD_MtxAlloc(void)
{
    void* mtx;

    mtx = HSD_ObjAlloc(&HSD_Mtx_804C233C);
    HSD_ASSERT(0x356, mtx);
    return mtx;
}

void HSD_MtxFree(void* arg0)
{
    if (arg0 != NULL) {
        HSD_ObjFree(&HSD_Mtx_804C233C, arg0);
    }
}

HSD_ObjAllocData* HSD_VecGetAllocData(void)
{
    return &HSD_Mtx_804C2310;
}

void HSD_VecInitAllocData(void)
{
    HSD_ObjAllocInit(HSD_VecGetAllocData(), sizeof(Vec), 4);
}

HSD_ObjAllocData* HSD_MtxGetAllocData(void)
{
    return &HSD_Mtx_804C233C;
}

void HSD_MtxInitAllocData(void)
{
    HSD_ObjAllocInit(HSD_MtxGetAllocData(), sizeof(Mtx), 4);
}
