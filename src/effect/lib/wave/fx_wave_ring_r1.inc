/* Retargeted from fx_wave_ring (same code at other offsets and constants). */
/*
 * The 64 points of the wave ring's helix: the point k lies on a circle of
 * radius amp * n / 16384 at angles that advance by fixed steps per point
 * (starting from frame-dependent offsets), and is moved to the ring's
 * origin (the outer work area's, or the scratch's own). amp is scaled by
 * 1.05 on even frames. live is 0 while n is negative.
 * Same library body for N = 1 as fx_wave_ring (the sel loop, the point
 * counter from 7).
 */
typedef struct FxWaveWork_fxwaveringr1 {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x674];
    /* 0x698 */ s32 n;
    /* 0x69C */ u8 pad69C[0x8];
    /* 0x6A4 */ s32 spin;
    /* 0x6A8 */ u8 pad6A8[0xC];
    /* 0x6B4 */ f32 amp2;
    /* 0x6B8 */ u8 pad6B8[0x1A];
    /* 0x6D2 */ u8 flag;
} FxWaveWork_fxwaveringr1;

typedef struct FxWaveScratch_fxwaveringr1 {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ Vec dst;
    /* 0x018 */ u8 pad18[0x429C - 0x18];
    /* 0x429C */ Vec origin[1];
    /* 0x42A8 */ Vec ring[1][64];
    /* 0x45A8 */ s32 live;
    /* 0x45AC */ u8 flag;
} FxWaveScratch_fxwaveringr1;

static void fx_wave_ring_r1(FxWaveOuter* a, FxWaveWork_fxwaveringr1* w, FxWaveScratch_fxwaveringr1* s)
{
    f32 amp;
    f32 sb;
    f32 sa;
    f32 f;
    s32 a1;
    s32 a2;
    s32 b1;
    s32 b2;
    s32 k;
    s32 n;
    s32 sel;
    s32 p;

    a2 = w->spin / 4 * w->frame;
    a1 = w->spin * w->frame;
    n = 7;
    for (sel = 0; sel < 1; sel++) {
        if (w->frame % 2 != 0) {
            amp = w->amp2;
        } else {
            amp = 1.05f * w->amp2;
        }
        p = w->n;
        if (p < 0) {
            s->live = 0;
            p = 0;
        } else {
            s->live = 1;
        }
        if (sel == 0) {
            s->origin[sel] = a->origin;
        } else {
            s->origin[sel] = s->dst;
        }
        for (k = 0; k < 64; k++) {
            b1 = a1 + n * 0x6385;
            b2 = a2 + n * 0x9364;
            f = (amp * (f32)p) / 16384.0f;
            sb = f * math_sin(b1);
            sa = f * math_sin(b1 + 0x4000);
            s->ring[sel][k].x = sa * math_sin(b2);
            s->ring[sel][k].y = sb;
            s->ring[sel][k].z = sa * math_sin(b2 + 0x4000);
            PSVECAdd(&s->origin[sel], &s->ring[sel][k], &s->ring[sel][k]);
            n++;
        }
        s->flag = w->flag;
    }
}
