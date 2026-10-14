/*
 * The 13-point variant of fx_band2b_place (z270, z299): both circles have 13 points (a full turn in 12 steps).
 */
typedef struct FxBand2bWork_fxband2bplacer2 {
    /* 0x000 */ u8 pad0[0x3C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0xDC - 0x40];
    /* 0x0DC */ Vec org;
    /* 0x0E8 */ f32 k6c;
    /* 0x0EC */ f32 k70;
    /* 0x0F0 */ s32 k74;
    /* 0x0F4 */ f32 k78;
    /* 0x0F8 */ s32 k7c;
} FxBand2bWork_fxband2bplacer2;

typedef struct FxBand2bScratch_fxband2bplacer2 {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ Vec org;
    /* 0x010 */ f32 zr;
    /* 0x014 */ f32 sin_t[2][13];
    /* 0x07C */ f32 cos_t[2][13];
} FxBand2bScratch_fxband2bplacer2;

static void fx_band2b_place_r2(void* unused, FxBand2bWork_fxband2bplacer2* w, FxBand2bScratch_fxband2bplacer2* s)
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
    w->org = s->org;
    f = (w->k6c * (f32)w->k7c) / 16384.0f;
    for (j = 0; j < 2; j++) {
        if (j != 0) {
            f *= w->k70;
            s->zr = f;
        }
        f *= amp;
        for (k = 0; k <= 12; k++) {
            t = off + (k * 0x10000) / 12;
            s->sin_t[j][k] = f * fn_800A99F4(t);
            s->cos_t[j][k] = f * fn_800A99F4(t + 0x4000);
        }
    }
}
