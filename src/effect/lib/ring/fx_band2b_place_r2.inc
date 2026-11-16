/*
 * The 13-point variant of fx_band2b_place (z270, z299): both circles have 13 points (a full turn in 12 steps).
 * A library body for N items instantiated with N = 1 (the [1] arrays; the slf discs bodies are the N = 10 form).
 */
typedef struct FxBand2bPlaceR2Work {
    /* 0x000 */ u8 pad0[0x3C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0xDC - 0x40];
    /* 0x0DC */ Vec org[1];
    /* 0x0E8 */ f32 radius[1];
    /* 0x0EC */ f32 outer_scale;
    /* 0x0F0 */ s32 phase;
    /* 0x0F4 */ f32 amp;
    /* 0x0F8 */ s32 grow[1];
} FxBand2bPlaceR2Work;

typedef struct FxBand2bPlaceR2Scratch {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ Vec org[1];
    /* 0x010 */ f32 zr[1];
    /* 0x014 */ f32 sin_t[1][2][13];
    /* 0x07C */ f32 cos_t[1][2][13];
} FxBand2bPlaceR2Scratch;

static void fx_band2b_place_r2(void* unused, FxBand2bPlaceR2Work* w, FxBand2bPlaceR2Scratch* s)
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
        w->org[i] = s->org[i];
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
