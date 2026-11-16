/*
 * Places 2 groups of 2 concentric circles of 17 points (the circle points as x and z, the height comes from the
 * draw): the group's origin is the work area's start point, the radius is `radius` * `grow` / 16384, the second circle is
 * outer_scale times larger (its radius is stored for the draw) and all circles are scaled by the odd-frame factor; the
 * point angle is the point index in sixteenths of a turn, advanced by a phase angle on odd frames.
 */
typedef struct FxRings2x2Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x3D4 - 0x24];
    /* 0x3D4 */ Vec org[2];
    /* 0x3EC */ f32 radius[2];
    /* 0x3F4 */ f32 outer_scale;
    /* 0x3F8 */ s32 odd_base;
    /* 0x3FC */ f32 odd_mul;
    /* 0x400 */ s32 grow[2];
    /* 0x408 */ u8 pad408[0x444 - 0x408];
    /* 0x444 */ Vec start;
} FxRings2x2Work;

typedef struct FxRings2x2Scratch {
    /* 0x0000 */ u8 pad0[0xC];
    /* 0x000C */ Vec alt;
    /* 0x0018 */ u8 pad18[0x352C - 0x18];
    /* 0x352C */ f32 rad[2];
    /* 0x3534 */ f32 x[2][2][17];
    /* 0x3644 */ f32 z[2][2][17];
} FxRings2x2Scratch;

static void fx_rings2x2_place(void* unused, FxRings2x2Work* w, FxRings2x2Scratch* s)
{
    s32 i;
    s32 phase = 0;
    s32 j;
    s32 k;
    s32 angle;
    f32 radius;
    f32 mul = 1.0f;

    if (w->frame % 2 != 0) {
        phase = w->odd_base;
        mul = w->odd_mul;
    }
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            w->org[i] = w->start;
        } else {
            w->org[i] = s->alt;
        }
        radius = (w->radius[i] * (f32)w->grow[i]) / 16384.0f;
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                radius = radius * w->outer_scale;
                s->rad[i] = radius;
            }
            radius = radius * mul;
            for (k = 0; k <= 16; k++) {
                angle = phase + (k * 0x10000) / 16;
                s->x[i][j][k] = radius * math_sin(angle);
                s->z[i][j][k] = radius * math_sin(angle + 0x4000);
            }
        }
    }
}
