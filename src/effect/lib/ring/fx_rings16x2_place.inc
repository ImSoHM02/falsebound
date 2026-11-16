/*
 * Places 16 groups of 2 concentric circles of 17 points (the circle points as x and z, the height comes from the
 * draw), like fx_rings2x2_place: the group's origin (in the work area) is the scratch's end point moved by a wobble of
 * radius 24 on two angle seeds that advance per group and by the group's lap count, the radius is `radius[i]` *
 * progress / 16384, the second circle is outer_scale times larger (its radius is stored) and all circles are scaled by
 * the odd-frame factor; the alphas are constant until the progress reaches 0x3000, then fade over the rest.
 */
typedef struct FxRings16x2Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x650 - 0x24];
    /* 0x650 */ Vec org[16];      /* group origins (read by the draw, fx_discs16_draw_r1) */
    /* 0x710 */ f32 radius[16];
    /* 0x750 */ f32 outer_scale;
    /* 0x754 */ s32 odd_base;
    /* 0x758 */ f32 odd_mul;
    /* 0x75C */ s32 prog[16];
    /* 0x79C */ u8 pad79c[4];
    /* 0x7A0 */ s32 lap[16];
    /* 0x7E0 */ u8 pad7e0[3];
    /* 0x7E3 */ u8 amax1;
    /* 0x7E4 */ u8 pad7e4[3];
    /* 0x7E7 */ u8 amax2;
} FxRings16x2Work;

typedef struct FxRings16x2Scratch {
    /* 0x0000 */ u8 pad0[0xC];
    /* 0x000C */ Vec alt;
    /* 0x0018 */ u8 pad18[0x51D0 - 0x18];
    /* 0x51D0 */ f32 rad[16];
    /* 0x5210 */ f32 x[16][2][17];
    /* 0x5A90 */ f32 z[16][2][17];
    /* 0x6310 */ u8 alpha1[16];
    /* 0x6320 */ u8 alpha2[16];
} FxRings16x2Scratch;

static void fx_rings16x2_place(void* unused, FxRings16x2Work* w, FxRings16x2Scratch* s)
{
    s32 i;
    s32 j;
    s32 k;
    s32 progress;
    s32 tilt;
    s32 turn;
    s32 angle;
    s32 phase = 0;
    f32 mul = 1.0f;
    f32 lift;
    f32 flat;
    f32 radius;

    if (w->frame % 2 != 0) {
        phase = w->odd_base;
        mul = w->odd_mul;
    }
    for (i = 0; i < 16; i++) {
        progress = w->prog[i];
        tilt = i * 0x5863 + w->lap[i] * 0x7863;
        turn = i * 0x2356 + w->lap[i] * 0x7956;
        if (progress <= 0) {
            progress = 0;
        } else if (progress >= 0x4000) {
            progress = 0x4000;
        }
        w->org[i] = s->alt;
        lift = 24.0f * math_sin(tilt + 0x4000);
        flat = 24.0f * math_sin(tilt);
        w->org[i].x = w->org[i].x + flat * math_sin(turn);
        w->org[i].y = w->org[i].y + lift;
        w->org[i].z = w->org[i].z + flat * math_sin(turn + 0x4000);
        radius = (w->radius[i] * (f32)progress) / 16384.0f;
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                radius *= w->outer_scale;
                s->rad[i] = radius;
            }
            radius *= mul;
            for (k = 0; k <= 16; k++) {
                angle = phase + (k * 0x10000) / 16;
                s->x[i][j][k] = radius * math_sin(angle);
                s->z[i][j][k] = radius * math_sin(angle + 0x4000);
            }
        }
        if (progress < 0x3000) {
            s->alpha1[i] = w->amax1;
            s->alpha2[i] = w->amax2;
        } else {
            progress = 0x4000 - progress;
            s->alpha1[i] = (w->amax1 * progress) / 4096;
            s->alpha2[i] = (w->amax2 * progress) / 4096;
        }
    }
}
