/* Same code as fx_rings2_pair_place, with other field offsets and constants. */
/*
 * Places one group of 2 concentric circles of 17 points (as x and z): the origin is the scratch's end point
 * (+4), the radius is `radius` * tab[idx] / 16384, the second circle is outer_scale times larger (its radius is stored)
 * and both are scaled by the odd-frame factor; the point angle is the point index in sixteenths of a turn, advanced by
 * a phase angle on odd frames.
 */
typedef struct FxRings2PairPlaceR1Work {
    /* 0x000 */ u8 pad0[0xAC];
    /* 0x0AC */ s32 idx;
    /* 0x0B0 */ u8 padB0[0x58];
    /* 0x108 */ s32 frame;
    /* 0x10C */ u8 pad10C[0xB4];
    /* 0x1C0 */ Vec org;
    /* 0x1CC */ f32 radius;
    /* 0x1D0 */ f32 outer_scale;
    /* 0x1D4 */ s32 odd_base;
    /* 0x1D8 */ f32 odd_mul;
    /* 0x1DC */ s32 tab[8];
} FxRings2PairPlaceR1Work;

typedef struct FxRings2PairPlaceR1Scratch {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ Vec end;
    /* 0x010 */ u8 pad10[0x1A20];
    /* 0x1A30 */ f32 rad;
    /* 0x1A34 */ f32 x[2][17];
    /* 0x1ABC */ f32 z[2][17];
} FxRings2PairPlaceR1Scratch;

static void fx_rings2_pair_place_r1(void* unused, FxRings2PairPlaceR1Work* w, FxRings2PairPlaceR1Scratch* s)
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
