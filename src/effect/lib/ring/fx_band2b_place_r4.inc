/* Same code as fx_band2b_place, with other field offsets and constants. */
/*
 * Places the two circles of a ring effect: both are 17 points on a circle (a full turn in 16 steps, turned by
 * `phase` on odd frames) of the radii `radius` * `grow` / 16384 and that times `outer_scale`, both scaled by `amp` on
 * odd frames, as sine and cosine tables. The effect position is copied from the work area's +0x18 (z269).
 */
typedef struct FxBand2bPlaceR4Work {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ Vec pos;            /* the effect position (the original copies this, not the scratch's) */
    /* 0x024 */ u8 pad24[0x28];
    /* 0x04C */ s32 frame;
    /* 0x050 */ u8 pad50[0x390];
    /* 0x3E0 */ Vec org;
    /* 0x3EC */ f32 radius;
    /* 0x3F0 */ f32 outer_scale;
    /* 0x3F4 */ s32 phase;
    /* 0x3F8 */ f32 amp;
    /* 0x3FC */ s32 grow;
} FxBand2bPlaceR4Work;

typedef struct FxBand2bPlaceR4Scratch {
    /* 0x000 */ u8 pad0[0x4E44];
    /* 0x4E44 */ f32 zr;
    /* 0x4E48 */ f32 sin_t[2][17];
    /* 0x4ED0 */ f32 cos_t[2][17];
} FxBand2bPlaceR4Scratch;

static void fx_band2b_place_r4(void* unused, FxBand2bPlaceR4Work* w, FxBand2bPlaceR4Scratch* s)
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
    w->org = w->pos;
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
