/*
 * Places the two bands of a two-band effect: band j has its origin at the effect centre (the second one at
 * the end point), and two circles of 17 points whose radii come from the band radius and progress (the second
 * circle scaled by `outer_scale`, both by `amp`; the circle sizes are turned by `ph` on odd frames), as sine and
 * cosine tables; the second circle's radius is also kept for the depth bias.
 */
typedef struct FxBand2Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x46C - 0x24];
    /* 0x46C */ Vec org[2];
    /* 0x484 */ f32 r[2];
    /* 0x48C */ f32 outer_scale;
    /* 0x490 */ s32 ph;
    /* 0x494 */ f32 amp;
    /* 0x498 */ s32 prog[2];
    /* 0x4A0 */ u8 pad4a0[0x674 - 0x4A0];
    /* 0x674 */ Vec center;
} FxBand2Work;

typedef struct FxBand2Scratch {
    /* 0x0000 */ u8 pad0[0xC];
    /* 0x000C */ Vec dst;
    /* 0x0018 */ u8 pad18[0x38B4 - 0x18];
    /* 0x38B4 */ f32 zr[2];
    /* 0x38BC */ f32 sin_t[2][2][17];
    /* 0x39CC */ f32 cos_t[2][2][17];
} FxBand2Scratch;

static void fx_band2_place(void* unused, FxBand2Work* w, FxBand2Scratch* s)
{
    s32 j;
    s32 phase = 0;
    s32 circle;
    s32 k;
    s32 angle;
    f32 radius;
    f32 amp = 1.0f;

    if (w->frame % 2 != 0) {
        phase = w->ph;
        amp = w->amp;
    }
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            w->org[j] = w->center;
        } else {
            w->org[j] = s->dst;
        }
        radius = (w->r[j] * (f32)w->prog[j]) / 16384.0f;
        for (circle = 0; circle < 2; circle++) {
            if (circle != 0) {
                radius *= w->outer_scale;
                s->zr[j] = radius;
            }
            radius *= amp;
            for (k = 0; k <= 16; k++) {
                angle = phase + (k * 0x10000) / 16;
                s->sin_t[j][circle][k] = radius * math_sin(angle);
                s->cos_t[j][circle][k] = radius * math_sin(angle + 0x4000);
            }
        }
    }
}
