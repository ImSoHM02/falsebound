/*
 * Places the 16 small discs of a disc effect: disc i has an origin at the effect's end point, moved by a small
 * offset that circles with the lap count and the disc number (radius 24), and two circles of 17 points of the
 * radii k56c[i] * progress / 16384 (the second scaled by `outer_scale`, both by `amp`; the angles turned by k5b0 on odd
 * frames) as sine and cosine tables. The two alphas are full until the progress reaches 0x3000, then fade.
 */
typedef struct FxDiscs16Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x4AC - 0x24];
    /* 0x4AC */ Vec org[16];
    /* 0x56C */ f32 r[16];
    /* 0x5AC */ f32 outer_scale;
    /* 0x5B0 */ s32 ph;
    /* 0x5B4 */ f32 amp;
    /* 0x5B8 */ s32 prog[16];
    /* 0x5F8 */ u8 pad5f8[4];
    /* 0x5FC */ s32 laps[16];
    /* 0x63C */ u8 pad63c[3];
    /* 0x63F */ u8 alpha_a;
    /* 0x640 */ u8 pad640[3];
    /* 0x643 */ u8 alpha_b;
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
    s32 i;
    s32 j;
    s32 k;
    s32 progress;
    s32 tilt;
    s32 turn;
    s32 angle;
    s32 phase = 0;
    f32 amp = 1.0f;
    f32 lift;
    f32 flat;
    f32 radius;

    if (w->frame % 2 != 0) {
        phase = w->ph;
        amp = w->amp;
    }
    for (i = 0; i < 16; i++) {
        progress = w->prog[i];
        tilt = i * 0x5863 + w->laps[i] * 0x7863;
        turn = i * 0x2356 + w->laps[i] * 0x7956;
        if (progress <= 0) {
            progress = 0;
        } else if (progress >= 0x4000) {
            progress = 0x4000;
        }
        w->org[i] = s->dst;
        lift = 24.0f * math_sin(tilt + 0x4000);
        flat = 24.0f * math_sin(tilt);
        w->org[i].x = w->org[i].x + flat * math_sin(turn);
        w->org[i].y = w->org[i].y + lift;
        w->org[i].z = w->org[i].z + flat * math_sin(turn + 0x4000);
        radius = (w->r[i] * (f32)progress) / 16384.0f;
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                radius *= w->outer_scale;
                s->zr[i] = radius;
            }
            radius *= amp;
            for (k = 0; k <= 16; k++) {
                angle = phase + (k * 0x10000) / 16;
                s->sin_t[i][j][k] = radius * math_sin(angle);
                s->cos_t[i][j][k] = radius * math_sin(angle + 0x4000);
            }
        }
        if (progress < 0x3000) {
            s->alpha_a[i] = w->alpha_a;
            s->alpha_b[i] = w->alpha_b;
        } else {
            progress = 0x4000 - progress;
            s->alpha_a[i] = (w->alpha_a * progress) / 4096;
            s->alpha_b[i] = (w->alpha_b * progress) / 4096;
        }
    }
}
