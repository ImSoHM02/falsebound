/* Same code as fx_rings2x2b_place, with other field offsets and constants. */
/*
 * Like fx_rings2x2_place (2 groups of 2 concentric circles of 17 points), but the groups' origins are the two end
 * points kept at the start of the scratch (the first group takes the first, the second group the second).
 */
typedef struct FxRings2x2bPlaceN2Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x428];
    /* 0x44C */ Vec org[2];
    /* 0x464 */ f32 radius[2];
    /* 0x46C */ f32 outer_scale;
    /* 0x470 */ s32 odd_base;
    /* 0x474 */ f32 odd_mul;
    /* 0x478 */ s32 grow[2];
} FxRings2x2bPlaceN2Work;

typedef struct FxRings2x2bPlaceN2Scratch {
    /* 0x000 */ Vec p0;
    /* 0x00C */ Vec p1;
    /* 0x018 */ u8 pad18[0x23BC];
    /* 0x23D4 */ f32 rad[2];
    /* 0x23DC */ f32 x[2][2][17];
    /* 0x24EC */ f32 z[2][2][17];
} FxRings2x2bPlaceN2Scratch;

static void fx_rings2x2b_place_n2(void* unused, FxRings2x2bPlaceN2Work* w, FxRings2x2bPlaceN2Scratch* s)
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
