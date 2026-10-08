/*
 * Places the two bands of a two-band effect: band j has its origin at the effect centre (the second one at
 * the end point), and two circles of 17 points whose radii come from the band radius and progress (the second
 * circle scaled by k48c, both by `amp`; the circle sizes are turned by `ph` on odd frames), as sine and
 * cosine tables; the second circle's radius is also kept for the depth bias.
 */
typedef struct FxBand2Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x46C - 0x24];
    /* 0x46C */ Vec org[2];
    /* 0x484 */ f32 r[2];
    /* 0x48C */ f32 k48c;
    /* 0x490 */ s32 ph;
    /* 0x494 */ f32 amp;
    /* 0x498 */ s32 prog[2];
    /* 0x4A0 */ u8 pad4a0[0x674 - 0x4A0];
    /* 0x674 */ Vec center;
} FxBand2Work;

typedef struct FxBand2Scratch {
    /* 0x0000 */ u8 pad0[0xC];
    /* 0x000C */ Vec dst;
    /* 0x0018 */ u8 pad18[0x38B4 - 0x18];
    /* 0x38B4 */ f32 zr[2];
    /* 0x38BC */ f32 sin_t[2][2][17];
    /* 0x39CC */ f32 cos_t[2][2][17];
} FxBand2Scratch;

static void fx_band2_place(void* unused, FxBand2Work* w, FxBand2Scratch* s)
{
    s32 off = 0;
    s32 j;
    s32 rr;
    s32 k;
    s32 t;
    f32 amp = 1.0f;
    f32 f;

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
                f *= w->k48c;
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
