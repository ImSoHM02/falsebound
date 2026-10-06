// Adapted from doldecomp/melee src/sysdolphin/baselib/spline.h @ 3a2a8c0
#ifndef SYSDOLPHIN_BASELIB_SPLINE_H
#define SYSDOLPHIN_BASELIB_SPLINE_H

#include <dat_macros.h>
#include <dolphin/mtx.h>

typedef struct HSD_Spline {
    /*  +0 */ u8 type;
    /*  +2 */ s16 numcv;
    /*  +4 */ f32 tension;
    /// Control points: as many as the curve type reads (splGetSplinePoint).
    /*  +8 */ Vec3* cv DAT_COUNT(type == 0 ? numcv : type == 1 ? (numcv - 1) * 3 + 1 : numcv + 2);
    /*  +C */ f32 totalLength;
    /* +10 */ f32* segLength DAT_COUNT(numcv);
    /* +14 */ f32 (*segPoly)[5] DAT_COUNT(numcv - 1);
} HSD_Spline;

f32 splGetHelmite(f32, f32, f32, f32, f32, f32);
void splGetSplinePoint(Vec3*, HSD_Spline*, f32);
f32 splArcLengthGetParameter(HSD_Spline*, f32);
void splArcLengthPoint(Vec3*, HSD_Spline*, f32);

#endif
