/*
 * Like fx_rings2x2_place (2 groups of 2 concentric circles of 17 points), but the groups' origins are the two end
 * points kept at the start of the scratch (the first group takes the first, the second group the second).
 */
typedef struct FxRings2x2bWork {
    /* 0x000 */ u8 pad0[0x24];
    /* 0x024 */ s32 frame;
    /* 0x028 */ u8 pad28[0xDB8 - 0x28];
    /* 0xDB8 */ Vec org[2];
    /* 0xDD0 */ f32 radius[2];
    /* 0xDD8 */ f32 outer_scale;
    /* 0xDDC */ s32 odd_base;
    /* 0xDE0 */ f32 odd_mul;
    /* 0xDE4 */ s32 grow[2];
} FxRings2x2bWork;

typedef struct FxRings2x2bScratch {
    /* 0x0000 */ Vec p0;
    /* 0x000C */ Vec p1;
    /* 0x0018 */ u8 pad18[0x3B4C - 0x18];
    /* 0x3B4C */ f32 rad[2];
    /* 0x3B54 */ f32 x[2][2][17];
    /* 0x3C64 */ f32 z[2][2][17];
} FxRings2x2bScratch;

static void fx_rings2x2b_place(void* unused, FxRings2x2bWork* w, FxRings2x2bScratch* s)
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
            w->org[i] = s->p0;
        } else {
            w->org[i] = s->p1;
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
