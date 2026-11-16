/* Same code as fx_wave_ring, with other field offsets and constants. */
/*
 * The 64 points of the wave ring's helix: the point k lies on a circle of
 * radius amp * prog / 16384 at angles that advance by fixed steps per point
 * (starting from frame-dependent offsets), and is moved to the ring's
 * origin (the outer work area's, or the scratch's own). amp is scaled by
 * 1.05 on even frames. live is 0 while prog is negative.
 * Same library body for N = 1 as fx_wave_ring (the sel loop, the point
 * counter from 7).
 */
typedef struct FxWaveRingR1Work {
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
} FxWaveRingR1Work;

typedef struct FxWaveRingR1Scratch {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ Vec dst;
    /* 0x018 */ u8 pad18[0x429C - 0x18];
    /* 0x429C */ Vec origin[1];
    /* 0x42A8 */ Vec ring[1][64];
    /* 0x45A8 */ s32 live;
    /* 0x45AC */ u8 flag;
} FxWaveRingR1Scratch;

static void fx_wave_ring_r1(FxWaveOuter* a, FxWaveRingR1Work* w, FxWaveRingR1Scratch* s)
{
    f32 amp;
    f32 pt_y;
    f32 pt_xz;
    f32 radius;
    s32 turn_a;
    s32 turn_b;
    s32 ang_a;
    s32 ang_b;
    s32 k;
    s32 pt_seed;
    s32 sel;
    s32 prog;

    turn_b = w->spin / 4 * w->frame;
    turn_a = w->spin * w->frame;
    pt_seed = 7;
    for (sel = 0; sel < 1; sel++) {
        if (w->frame % 2 != 0) {
            amp = w->amp2;
        } else {
            amp = 1.05f * w->amp2;
        }
        prog = w->n;
        if (prog < 0) {
            s->live = 0;
            prog = 0;
        } else {
            s->live = 1;
        }
        if (sel == 0) {
            s->origin[sel] = a->origin;
        } else {
            s->origin[sel] = s->dst;
        }
        for (k = 0; k < 64; k++) {
            ang_a = turn_a + pt_seed * 0x6385;
            ang_b = turn_b + pt_seed * 0x9364;
            radius = (amp * (f32)prog) / 16384.0f;
            pt_y = radius * math_sin(ang_a);
            pt_xz = radius * math_sin(ang_a + 0x4000);
            s->ring[sel][k].x = pt_xz * math_sin(ang_b);
            s->ring[sel][k].y = pt_y;
            s->ring[sel][k].z = pt_xz * math_sin(ang_b + 0x4000);
            PSVECAdd(&s->origin[sel], &s->ring[sel][k], &s->ring[sel][k]);
            pt_seed++;
        }
        s->flag = w->flag;
    }
}
