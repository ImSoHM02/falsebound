/* Same code as fx_band2b_place, with other field offsets and constants. */
/*
 * Places the two circles of a ring effect: both are 17 points on a circle (a full turn in 16 steps, turned by
 * `phase` on odd frames) of the radii `radius` * `grow` / 16384 and that times `outer_scale`, both scaled by `amp` on odd
 * frames, as sine and cosine tables. The effect position is copied from the scratch.
 */
typedef struct FxBand2bPlaceR1Work {
    /* 0x000 */ u8 pad0[0x98];
    /* 0x098 */ s32 frame;
    /* 0x09C */ u8 pad9C[0x20];
    /* 0x0BC */ Vec org;
    /* 0x0C8 */ f32 radius;
    /* 0x0CC */ f32 outer_scale;
    /* 0x0D0 */ s32 phase;
    /* 0x0D4 */ f32 amp;
    /* 0x0D8 */ s32 grow;
} FxBand2bPlaceR1Work;

typedef struct FxBand2bPlaceR1Scratch {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ Vec org;
    /* 0x010 */ u8 pad10[0x1220];
    /* 0x1230 */ f32 zr;
    /* 0x1234 */ f32 sin_t[2][17];
    /* 0x12BC */ f32 cos_t[2][17];
} FxBand2bPlaceR1Scratch;

static void fx_band2b_place_r1(void* unused, FxBand2bPlaceR1Work* w, FxBand2bPlaceR1Scratch* s)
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
