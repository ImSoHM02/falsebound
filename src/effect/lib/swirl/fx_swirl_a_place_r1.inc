/* Retargeted from fx_swirl_a_place (same code at other offsets and constants). */
/*
 * Places the two rings of 48 points of the swirl (ring A): ring 1 lies higher by span * phase / 16384; the
 * point k of a ring is at the radius sin(progress[k]) * (ka1 + |ka0 * sin(a2)|) round the axis, with
 * its glow size ka3 + |ka2 * sin(a)|; the angles advance by fixed steps per point (a2 keeps counting over the
 * second ring).
 */
typedef struct FxSwirlWork_fxswirlaplacer1 {
    /* 0x000 */ u8 pad0[0x40];
    /* 0x040 */ s32 phase;
    /* 0x044 */ u8 pad44[0x188];
    /* 0x1CC */ s32 progA[48];
    /* 0x28C */ u8 pad28C[0x4];
    /* 0x290 */ f32 ka[4];
} FxSwirlWork_fxswirlaplacer1;

typedef struct FxSwirlScratch_fxswirlaplacer1 {
    /* 0x000 */ u8 pad0[0x24];
    /* 0x024 */ f32 k24;
    /* 0x028 */ f32 k28;
    /* 0x02C */ u8 pad2C[0x44D4];
    /* 0x4500 */ Vec ringA[2][48];
    /* 0x4980 */ f32 sizeA[2][48];
} FxSwirlScratch_fxswirlaplacer1;

static void fx_swirl_a_place_r1(void* unused, FxSwirlWork_fxswirlaplacer1* w, FxSwirlScratch_fxswirlaplacer1* s)
{
    s32 j;
    s32 a;
    s32 k;
    s32 a2;
    s32 p;
    f32 y;
    f64 f;
    f32 r;

    a2 = 0x423;
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            y = s->k24;
        } else {
            y = s->k24 + (s->k28 * (f32)w->phase) / 16384.0f;
        }
        a = j * 0x7538;
        for (k = 0; k < 48; k++) {
            p = w->progA[k];
            if (p > 0x4000) {
                p = 0x4000;
            } else if (p < 0) {
                p = 0;
            }
            f = __fabs(w->ka[2] * fn_800A99F4(a));
            s->sizeA[j][k] = w->ka[3] + (f32)f;
            f = __fabs(w->ka[0] * fn_800A99F4(a2));
            r = fn_800A99F4(p);
            r = r * (w->ka[1] + (f32)f);
            s->ringA[j][k].x = r * fn_800A99F4(a);
            s->ringA[j][k].y = y;
            s->ringA[j][k].z = r * fn_800A99F4(a + 0x4000);
            a2 += 0x1853;
            a += 0x6983;
        }
    }
}
