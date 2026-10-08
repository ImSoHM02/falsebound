/* Retargeted from fx_band2b_place (same code at other offsets and constants). */
/*
 * Places the two circles of a ring effect: both are 17 points on a circle (a full turn in 16 steps, turned by
 * k74 on odd frames) of the radii k6c * k7c / 16384 and that times k70, both scaled by `amp` (k78) on odd
 * frames, as sine and cosine tables. The effect position is copied from the scratch.
 */
typedef struct FxBand2bWork_fxband2bplacer1 {
    /* 0x000 */ u8 pad0[0x6C];
    /* 0x06C */ f32 k6c;
    /* 0x070 */ u8 pad70[0xC];
    /* 0x07C */ s32 k7c;
    /* 0x080 */ u8 pad80[0x18];
    /* 0x098 */ s32 frame;
    /* 0x09C */ u8 pad9C[0x20];
    /* 0x0BC */ Vec org;
    /* 0x0C8 */ u8 padC8[0x4];
    /* 0x0CC */ f32 k70;
    /* 0x0D0 */ s32 k74;
    /* 0x0D4 */ f32 k78;
} FxBand2bWork_fxband2bplacer1;

typedef struct FxBand2bScratch_fxband2bplacer1 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ Vec org;
    /* 0x010 */ f32 zr;
    /* 0x014 */ u8 pad14[0x1220];
    /* 0x1234 */ f32 sin_t[2][17];
    /* 0x12BC */ f32 cos_t[2][17];
} FxBand2bScratch_fxband2bplacer1;

static void fx_band2b_place_r1(void* unused, FxBand2bWork_fxband2bplacer1* w, FxBand2bScratch_fxband2bplacer1* s)
{
    s32 off = 0;
    s32 j;
    s32 k;
    s32 t;
    f32 amp = 1.0f;
    f32 f;

    if (w->frame % 2 != 0) {
        off = w->k74;
        amp = w->k78;
    }
    w->org = s->org;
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
