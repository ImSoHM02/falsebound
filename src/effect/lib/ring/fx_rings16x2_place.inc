/*
 * Places 16 groups of 2 concentric circles of 17 points (the circle points as x and z, the height comes from the
 * draw), like fx_rings2x2_place: the group's origin (in the work area) is the scratch's end point moved by a wobble of radius 24 on two
 * angle seeds that advance per group and by the group's lap count, the radius is kA[i] * progress / 16384, the
 * second circle is k750 times larger (its radius is stored) and all circles are scaled by the odd-frame factor; the
 * alphas are constant until the progress reaches 0x3000, then fade over the rest.
 */
typedef struct FxRings16x2Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x650 - 0x24];
    /* 0x650 */ Vec org[16];      /* group origins (read by the draw, fx_discs16_draw_r1) */
    /* 0x710 */ f32 ka[16];
    /* 0x750 */ f32 k750;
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
    f32 mul = 1.0f;
    s32 base = 0;
    s32 c1 = 0;
    s32 i;
    s32 j;
    s32 k;
    s32 q;
    s32 t;
    s32 c2 = 0;
    s32 ta;
    s32 tb;
    f32 r;
    f32 a;
    f32 b;

    if (w->frame % 2 != 0) {
        base = w->odd_base;
        mul = w->odd_mul;
    }
    for (i = 0; i < 16; i++) {
        q = w->prog[i];
        ta = c1 + w->lap[i] * 0x7863;
        tb = c2 + w->lap[i] * 0x7956;
        if (q <= 0) {
            q = 0;
        } else if (q >= 0x4000) {
            q = 0x4000;
        }
        w->org[i] = s->alt;
        a = 24.0f * fn_800A99F4(ta + 0x4000);
        b = 24.0f * fn_800A99F4(ta);
        w->org[i].x = w->org[i].x + b * fn_800A99F4(tb);
        w->org[i].y = w->org[i].y + a;
        w->org[i].z = w->org[i].z + b * fn_800A99F4(tb + 0x4000);
        r = (w->ka[i] * (f32)q) / 16384.0f;
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                r = r * w->k750;
                s->rad[i] = r;
            }
            r = r * mul;
            for (k = 0; k <= 16; k++) {
                t = base + (k * 0x10000) / 16;
                s->x[i][j][k] = r * fn_800A99F4(t);
                s->z[i][j][k] = r * fn_800A99F4(t + 0x4000);
            }
        }
        if (q < 0x3000) {
            s->alpha1[i] = w->amax1;
            s->alpha2[i] = w->amax2;
        } else {
            s->alpha1[i] = (w->amax1 * (0x4000 - q)) / 4096;
            s->alpha2[i] = (w->amax2 * (0x4000 - q)) / 4096;
        }
        c1 += 0x5863;
        c2 += 0x2356;
    }
}
