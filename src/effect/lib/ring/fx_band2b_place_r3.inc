/*
 * The 13-point variant of fx_band2b_place_r2 at other offsets (z299, z257): both circles have 13 points (a full turn in 12 steps).
 * A library body for N items instantiated with N = 1 (the [1] arrays; the slf discs bodies are the N = 10 form):
 * the loop's code motion puts the pool loads in the target's order.
 * The position is copied from the work area's +0x14 (fx_band2b_place_r2 copies the scratch's).
 */
typedef struct FxBand2bWork_fxband2bplacer2_fxband2bplacer3 {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec pos[1];            /* the effect position (the original copies this, not the scratch's) */
    /* 0x020 */ u8 pad20[0x1C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x1D0];
    /* 0x210 */ Vec org[1];
    /* 0x21C */ f32 k6c[1];
    /* 0x220 */ f32 k70;
    /* 0x224 */ s32 k74;
    /* 0x228 */ f32 k78;
    /* 0x22C */ s32 k7c[1];
} FxBand2bWork_fxband2bplacer2_fxband2bplacer3;

typedef struct FxBand2bScratch_fxband2bplacer2_fxband2bplacer3 {
    /* 0x000 */ u8 pad0[0x247C];
    /* 0x247C */ f32 zr[1];
    /* 0x2480 */ f32 sin_t[1][2][13];
    /* 0x24E8 */ f32 cos_t[1][2][13];
} FxBand2bScratch_fxband2bplacer2_fxband2bplacer3;

static void fx_band2b_place_r3(void* unused, FxBand2bWork_fxband2bplacer2_fxband2bplacer3* w, FxBand2bScratch_fxband2bplacer2_fxband2bplacer3* s)
{
    s32 off = 0;
    s32 j;
    s32 k;
    s32 t;
    s32 i;
    f32 f;
    f32 amp = 1.0f;

    if (w->frame % 2 != 0) {
        off = w->k74;
        amp = w->k78;
    }
    for (i = 0; i < 1; i++) {
        w->org[i] = w->pos[i];
        f = (w->k6c[i] * (f32)w->k7c[i]) / 16384.0f;
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                f *= w->k70;
                s->zr[i] = f;
            }
            f *= amp;
            for (k = 0; k <= 12; k++) {
                t = off + (k * 0x10000) / 12;
                s->sin_t[i][j][k] = f * math_sin(t);
                s->cos_t[i][j][k] = f * math_sin(t + 0x4000);
            }
        }
    }
}
