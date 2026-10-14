/* Retargeted from fx_swirl_c_place (same code at other offsets and constants). */
/*
 * Places the 16 rings of 16 points of the swirl (ring C): point k of ring j lies on a circle round the axis at
 * the radius sin(p) * (kc1 + |kc0 * sin(a2)|), at a height that adds a wave of the progress p, and is
 * pushed in z by kc5 * sin(1.7 p); the glow size is kc3 + |kc2 * sin(a)|. The ring's alpha is full until
 * p reaches 0x3000, then fades out.
 */
typedef struct FxSwirlWork_fxswirlcplacer1 {
    /* 0x000 */ u8 pad0[0x11C];
    /* 0x11C */ s32 progC[16];
    /* 0x15C */ u8 pad15C[0x44];
    /* 0x1A0 */ f32 kc[6];
    /* 0x1B8 */ u8 pad1B8[0xF];
    /* 0x1C7 */ u8 amaxC;
} FxSwirlWork_fxswirlcplacer1;

typedef struct FxSwirlScratch_fxswirlcplacer1 {
    /* 0x000 */ u8 pad0[0x24];
    /* 0x024 */ f32 k24;
    /* 0x028 */ f32 k28;
    /* 0x02C */ u8 pad2C[0x34C4];
    /* 0x34F0 */ Vec ringC[16][16];
    /* 0x40F0 */ f32 sizeC[16][16];
    /* 0x44F0 */ u8 alphaC[16];
} FxSwirlScratch_fxswirlcplacer1;

static void fx_swirl_c_place_r1(void* unused, FxSwirlWork_fxswirlcplacer1* w, FxSwirlScratch_fxswirlcplacer1* s)
{
    s32 j;
    s32 k;
    s32 q;
    s32 a;
    s32 p;
    s32 a2 = 0x423;
    f32 k17 = 1.7f;
    f64 f;
    f32 r;
    f32 zz;
    f32 h;

    for (j = 0; j < 16; j++) {
        p = w->progC[j];
        if (p > 0x4000) {
            p = 0x4000;
        } else if (p < 0) {
            p = 0;
        }
        q = (s32)(k17 * (f32)p);
        for (k = 0; k < 16; k++) {
            a = (k * 0x10000) / 16 + j * 0x7538;
            f = __fabs(w->kc[2] * fn_800A99F4(a));
            s->sizeC[j][k] = w->kc[3] + (f32)f;
            f = __fabs(w->kc[0] * fn_800A99F4(a2));
            r = fn_800A99F4(p);
            r = r * (w->kc[1] + (f32)f);
            h = w->kc[0] * fn_800A99F4(p);
            s->ringC[j][k].x = r * fn_800A99F4(a);
            s->ringC[j][k].y = s->k24 + (s->k28 + (h * fn_800A99F4(a2) + w->kc[4] * fn_800A99F4(p)));
            zz = w->kc[5] * fn_800A99F4(q);
            s->ringC[j][k].z = r * fn_800A99F4(a + 0x4000) - zz;
            a2 += 0x1853;
        }
        if (p < 0x3000) {
            s->alphaC[j] = w->amaxC;
        } else {
            s->alphaC[j] = (w->amaxC * (0x4000 - p)) / 4096;
        }
    }
}
