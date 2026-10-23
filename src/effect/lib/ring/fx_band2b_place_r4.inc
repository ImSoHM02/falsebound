/* Retargeted from fx_band2b_place (same code at other offsets and constants). */
/*
 * Places the two circles of a ring effect: both are 17 points on a circle (a full turn in 16 steps, turned by
 * k74 on odd frames) of the radii k6c * k7c / 16384 and that times k70, both scaled by `amp` (k78) on odd
 * frames, as sine and cosine tables. The effect position is copied from the work area's +0x18 (z269).
 */
typedef struct FxBand2bWork_fxband2bplacer4 {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ Vec pos;            /* the effect position (the original copies this, not the scratch's) */
    /* 0x024 */ u8 pad24[0x28];
    /* 0x04C */ s32 frame;
    /* 0x050 */ u8 pad50[0x390];
    /* 0x3E0 */ Vec org;
    /* 0x3EC */ f32 k6c;
    /* 0x3F0 */ f32 k70;
    /* 0x3F4 */ s32 k74;
    /* 0x3F8 */ f32 k78;
    /* 0x3FC */ s32 k7c;
} FxBand2bWork_fxband2bplacer4;

typedef struct FxBand2bScratch_fxband2bplacer4 {
    /* 0x000 */ u8 pad0[0x4E44];
    /* 0x4E44 */ f32 zr;
    /* 0x4E48 */ f32 sin_t[2][17];
    /* 0x4ED0 */ f32 cos_t[2][17];
} FxBand2bScratch_fxband2bplacer4;

static void fx_band2b_place_r4(void* unused, FxBand2bWork_fxband2bplacer4* w, FxBand2bScratch_fxband2bplacer4* s)
{
    s32 off = 0;
    s32 j;
    s32 k;
    s32 t;
    f32 f;
    f32 amp = 1.0f;

    if (w->frame % 2 != 0) {
        off = w->k74;
        amp = w->k78;
    }
    w->org = w->pos;
    f = (w->k6c * (f32)w->k7c) / 16384.0f;
    for (j = 0; j < 2; j++) {
        if (j != 0) {
            f *= w->k70;
            s->zr = f;
        }
        f *= amp;
        for (k = 0; k <= 16; k++) {
            t = off + (k * 0x10000) / 16;
            s->sin_t[j][k] = f * fn_800A99F4(t);
            s->cos_t[j][k] = f * fn_800A99F4(t + 0x4000);
        }
    }
}
