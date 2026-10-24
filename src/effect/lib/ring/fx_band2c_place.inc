/*
 * The two-band placement of fx_band2_place at the offsets of the b048 family: band j has its origin at the
 * effect centre (the second one at the end point) and two circles of 17 points whose radii come from the band
 * radius and progress (the second circle scaled by k630, both by `amp`; the circle angles are turned by `ph`
 * on odd frames), as sine and cosine tables.
 */
typedef struct FxBand2cWork {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x610 - 0x24];
    /* 0x610 */ Vec org[2];
    /* 0x628 */ f32 r[2];
    /* 0x630 */ f32 k630;
    /* 0x634 */ s32 ph;
    /* 0x638 */ f32 amp;
    /* 0x63C */ s32 prog[2];
    /* 0x644 */ u8 pad644[0x848 - 0x644];
    /* 0x848 */ Vec center;
} FxBand2cWork;

typedef struct FxBand2cScratch {
    /* 0x0000 */ u8 pad0[0xC];
    /* 0x000C */ Vec dst;
    /* 0x0018 */ u8 pad18[0x4FA8 - 0x18];
    /* 0x4FA8 */ f32 zr[2];
    /* 0x4FB0 */ f32 sin_t[2][2][17];
    /* 0x50C0 */ f32 cos_t[2][2][17];
} FxBand2cScratch;

static void fx_band2c_place(void* unused, FxBand2cWork* w, FxBand2cScratch* s)
{
    s32 j;
    s32 off = 0;
    s32 rr;
    s32 k;
    s32 t;
    f32 f;
    f32 amp = 1.0f;

    if (w->frame % 2 != 0) {
        off = w->ph;
        amp = w->amp;
    }
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            w->org[j] = w->center;
        } else {
            w->org[j] = s->dst;
        }
        f = (w->r[j] * (f32)w->prog[j]) / 16384.0f;
        for (rr = 0; rr < 2; rr++) {
            if (rr != 0) {
                f *= w->k630;
                s->zr[j] = f;
            }
            f *= amp;
            for (k = 0; k <= 16; k++) {
                t = off + (k * 0x10000) / 16;
                s->sin_t[j][rr][k] = f * fn_800A99F4(t);
                s->cos_t[j][rr][k] = f * fn_800A99F4(t + 0x4000);
            }
        }
    }
}
