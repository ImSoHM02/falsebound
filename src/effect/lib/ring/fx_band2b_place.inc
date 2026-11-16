/*
 * Places the two circles of a ring effect: both are 17 points on a circle (a full turn in 16 steps, turned by
 * `phase` on odd frames) of the radii `radius` * `grow` / 16384 and that times `outer_scale`, both scaled by `amp` on odd
 * frames, as sine and cosine tables. The effect position is copied from the scratch.
 */
typedef struct FxBand2bWork {
    /* 0x00 */ u8 pad0[0x3C];
    /* 0x3C */ s32 frame;
    /* 0x40 */ u8 pad40[0x60 - 0x40];
    /* 0x60 */ Vec org;
    /* 0x6C */ f32 radius;
    /* 0x70 */ f32 outer_scale;
    /* 0x74 */ s32 phase;
    /* 0x78 */ f32 amp;
    /* 0x7C */ s32 grow;
} FxBand2bWork;

typedef struct FxBand2bScratch {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ Vec org;
    /* 0x10 */ f32 zr;
    /* 0x14 */ f32 sin_t[2][17];
    /* 0x9C */ f32 cos_t[2][17];
} FxBand2bScratch;

static void fx_band2b_place(void* unused, FxBand2bWork* w, FxBand2bScratch* s)
{
    s32 phase = 0;
    s32 j;
    s32 k;
    s32 angle;
    f32 radius;
    f32 amp = 1.0f;

    if (w->frame % 2 != 0) {
        phase = w->phase;
        amp = w->amp;
    }
    w->org = s->org;
    radius = (w->radius * (f32)w->grow) / 16384.0f;
    for (j = 0; j < 2; j++) {
        if (j != 0) {
            radius *= w->outer_scale;
            s->zr = radius;
        }
        radius *= amp;
        for (k = 0; k <= 16; k++) {
            angle = phase + (k * 0x10000) / 16;
            s->sin_t[j][k] = radius * math_sin(angle);
            s->cos_t[j][k] = radius * math_sin(angle + 0x4000);
        }
    }
}
