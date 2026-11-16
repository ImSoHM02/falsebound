/*
 * Places one group of 2 concentric circles of 17 points (as x and z): the origin is the scratch's end point
 * (+4), the radius is `radius` * tab[idx] / 16384, the second circle is outer_scale times larger (its radius is stored)
 * and both are scaled by the odd-frame factor; the point angle is the point index in sixteenths of a turn, advanced by
 * a phase angle on odd frames.
 */
typedef struct FxRings2PairWork {
    /* 0x000 */ u8 pad0[0xE8];
    /* 0x0E8 */ s32 idx;
    /* 0x0EC */ u8 padec[0x144 - 0xEC];
    /* 0x144 */ s32 frame;
    /* 0x148 */ u8 pad148[0x1FC - 0x148];
    /* 0x1FC */ Vec org;
    /* 0x208 */ f32 radius;
    /* 0x20C */ f32 outer_scale;
    /* 0x210 */ s32 odd_base;
    /* 0x214 */ f32 odd_mul;
    /* 0x218 */ s32 tab[8];
} FxRings2PairWork;

typedef struct FxRings2PairScratch {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ Vec end;
    /* 0x0010 */ u8 pad10[0x1A30 - 0x10];
    /* 0x1A30 */ f32 rad;
    /* 0x1A34 */ f32 x[2][17];
    /* 0x1ABC */ f32 z[2][17];
} FxRings2PairScratch;

static void fx_rings2_pair_place(void* unused, FxRings2PairWork* w, FxRings2PairScratch* s)
{
    s32 idx = w->idx;
    s32 phase = 0;
    f32 radius;
    s32 j;
    s32 k;
    s32 angle;
    f32 mul = 1.0f;

    if (w->frame % 2 != 0) {
        phase = w->odd_base;
        mul = w->odd_mul;
    }
    w->org = s->end;
    radius = (w->radius * (f32)w->tab[idx]) / 16384.0f;
    for (j = 0; j < 2; j++) {
        if (j != 0) {
            radius = radius * w->outer_scale;
            s->rad = radius;
        }
        radius = radius * mul;
        for (k = 0; k <= 16; k++) {
            angle = phase + (k * 0x10000) / 16;
            s->x[j][k] = radius * math_sin(angle);
            s->z[j][k] = radius * math_sin(angle + 0x4000);
        }
    }
}
