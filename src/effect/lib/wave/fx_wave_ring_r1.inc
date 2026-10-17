/* Retargeted from fx_wave_ring (same code at other offsets and constants). */
/*
 * The 64 points of the wave ring's helix: the point k lies on a circle of
 * radius amp * n / 16384 at angles that advance by fixed steps per point
 * (starting from frame-dependent offsets), and is moved to the ring's
 * origin (the outer work area's, or the scratch's own). amp is scaled by
 * 1.05 on even frames. live is 0 while n is negative.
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
    /* 0x429C */ Vec origin;
    /* 0x42A8 */ Vec ring[64];
    /* 0x45A8 */ s32 live;
    /* 0x45AC */ u8 flag;
} FxWaveScratch_fxwaveringr1;

static void fx_wave_ring_r1(FxWaveOuter* a, FxWaveWork_fxwaveringr1* w, FxWaveScratch_fxwaveringr1* s)
{
    f32 amp;
    f32 rad;
    f32 sa;
    f32 sb;
    s32 n;
    s32 sel;
    s32 k;
    s32 a1;
    s32 a2;

    sel = 0;
    a1 = w->spin * w->frame + 0x2B8A3;
    a2 = w->spin / 4 * w->frame + 0x407BC;
    if (w->frame % 2 != 0) {
        amp = w->amp2;
    } else {
        amp = 1.05f * w->amp2;
    }
    n = w->n;
    if (n < 0) {
        s->live = 0;
        n = 0;
    } else {
        s->live = 1;
    }
    if (sel == 0) {
        s->origin = a->origin;
    } else {
        s->origin = s->dst; /* dead: sel is always 0 */
    }
    rad = amp * (f32)n / 16384.0f;
    for (k = 0; k < 64; k++) {
        sb = rad * fn_800A99F4(a1);
        sa = rad * fn_800A99F4(a1 + 0x4000);
        s->ring[k].x = sa * fn_800A99F4(a2);
        s->ring[k].y = sb;
        s->ring[k].z = sa * fn_800A99F4(a2 + 0x4000);
        PSVECAdd(&s->origin, &s->ring[k], &s->ring[k]);
        a1 += 0x6385;
        a2 += 0x9364;
    }
    s->flag = w->flag;
}
