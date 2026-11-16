/*
 * The 13-point variant of fx_band2b_place_r2 at other offsets (z299, z257): both circles have 13 points (a full turn in 12 steps).
 * A library body for N items instantiated with N = 1 (the [1] arrays; the slf discs bodies are the N = 10 form).
 * The position is copied from the work area's +0x14 (fx_band2b_place_r2 copies the scratch's).
 */
typedef struct FxBand2bPlaceR2R3Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec pos[1];            /* the effect position (the original copies this, not the scratch's) */
    /* 0x020 */ u8 pad20[0x1C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x1D0];
    /* 0x210 */ Vec org[1];
    /* 0x21C */ f32 radius[1];
    /* 0x220 */ f32 outer_scale;
    /* 0x224 */ s32 phase;
    /* 0x228 */ f32 amp;
    /* 0x22C */ s32 grow[1];
} FxBand2bPlaceR2R3Work;

typedef struct FxBand2bPlaceR2R3Scratch {
    /* 0x000 */ u8 pad0[0x247C];
    /* 0x247C */ f32 zr[1];
    /* 0x2480 */ f32 sin_t[1][2][13];
    /* 0x24E8 */ f32 cos_t[1][2][13];
} FxBand2bPlaceR2R3Scratch;

static void fx_band2b_place_r3(void* unused, FxBand2bPlaceR2R3Work* w, FxBand2bPlaceR2R3Scratch* s)
{
    s32 phase = 0;
    s32 j;
    s32 k;
    s32 angle;
    s32 i;
    f32 radius;
    f32 amp = 1.0f;

    if (w->frame % 2 != 0) {
        phase = w->phase;
        amp = w->amp;
    }
    for (i = 0; i < 1; i++) {
        w->org[i] = w->pos[i];
        radius = (w->radius[i] * (f32)w->grow[i]) / 16384.0f;
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                radius *= w->outer_scale;
                s->zr[i] = radius;
            }
            radius *= amp;
            for (k = 0; k <= 12; k++) {
                angle = phase + (k * 0x10000) / 12;
                s->sin_t[i][j][k] = radius * math_sin(angle);
                s->cos_t[i][j][k] = radius * math_sin(angle + 0x4000);
            }
        }
    }
}
