/*
 * Places the 16 small discs of a disc effect: disc i has an origin at the effect's end point, moved by a small
 * offset that circles with the lap count and the disc number (radius 24), and two circles of 17 points of the
 * radii k56c[i] * progress / 16384 (the second scaled by k5ac, both by `amp`; the angles turned by k5b0 on odd
 * frames) as sine and cosine tables. The two alphas are full until the progress reaches 0x3000, then fade.
 */
typedef struct FxDiscs16Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x4AC - 0x24];
    /* 0x4AC */ Vec org[16];
    /* 0x56C */ f32 r[16];
    /* 0x5AC */ f32 k5ac;
    /* 0x5B0 */ s32 ph;
    /* 0x5B4 */ f32 amp;
    /* 0x5B8 */ s32 prog[16];
    /* 0x5F8 */ u8 pad5f8[4];
    /* 0x5FC */ s32 laps[16];
    /* 0x63C */ u8 pad63c[3];
    /* 0x63F */ u8 c63f;
    /* 0x640 */ u8 pad640[3];
    /* 0x643 */ u8 c643;
} FxDiscs16Work;

typedef struct FxDiscs16Scratch {
    /* 0x0000 */ u8 pad0[0xC];
    /* 0x000C */ Vec dst;
    /* 0x0018 */ u8 pad18[0x3ADC - 0x18];
    /* 0x3ADC */ f32 zr[16];
    /* 0x3B1C */ f32 sin_t[16][2][17];
    /* 0x439C */ f32 cos_t[16][2][17];
    /* 0x4C1C */ u8 alpha_a[16];
    /* 0x4C2C */ u8 alpha_b[16];
} FxDiscs16Scratch;

static void fx_discs16_place(void* unused, FxDiscs16Work* w, FxDiscs16Scratch* s)
{
    s32 off = 0;
    s32 i;
    s32 j;
    s32 k;
    s32 p;
    s32 a;
    s32 b;
    s32 c1 = 0;
    s32 c2 = 0;
    f32 amp = 1.0f;
    f32 f;
    f32 fa;
    f32 fb;

    if (w->frame % 2 != 0) {
        off = w->ph;
        amp = w->amp;
    }
    for (i = 0; i < 16; i++) {
        p = w->prog[i];
        a = c1 + w->laps[i] * 0x7863;
        b = c2 + w->laps[i] * 0x7956;
        if (p <= 0) {
            p = 0;
        } else if (p >= 0x4000) {
            p = 0x4000;
        }
        w->org[i] = s->dst;
        fa = 24.0f * fn_800A99F4(a + 0x4000);
        fb = 24.0f * fn_800A99F4(a);
        w->org[i].x = w->org[i].x + fb * fn_800A99F4(b);
        w->org[i].y = w->org[i].y + fa;
        w->org[i].z = w->org[i].z + fb * fn_800A99F4(b + 0x4000);
        f = (w->r[i] * (f32)p) / 16384.0f;
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                f *= w->k5ac;
                s->zr[i] = f;
            }
            f *= amp;
            for (k = 0; k <= 16; k++) {
                a = off + (k * 0x10000) / 16;
                s->sin_t[i][j][k] = f * fn_800A99F4(a);
                s->cos_t[i][j][k] = f * fn_800A99F4(a + 0x4000);
            }
        }
        if (p < 0x3000) {
            s->alpha_a[i] = w->c63f;
            s->alpha_b[i] = w->c643;
        } else {
            s->alpha_a[i] = (w->c63f * (0x4000 - p)) / 4096;
            s->alpha_b[i] = (w->c643 * (0x4000 - p)) / 4096;
        }
        c1 += 0x5863;
        c2 += 0x2356;
    }
}
