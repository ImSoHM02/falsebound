/*
 * The 64 points of the wave ring's helix: the point k lies on a circle of
 * radius amp * n / 16384 at angles that advance by fixed steps per point
 * (starting from frame-dependent offsets), and is moved to the ring's
 * origin (the outer work area's, or the scratch's own). amp is scaled by
 * 1.05 on even frames. live is 0 while n is negative.
 * As fx_helix64b_place, the original is a library body for N rings with
 * N = 1 (`origin[1]`, `ring[1][64]`, the `sel` loop) and a running point
 * counter from 7 that drives both seeds (0x2B8A3 = 7 * 0x6385,
 * 0x407BC = 7 * 0x9364).
 */
static void fx_wave_ring(FxWaveOuter* a, FxWaveWork* w, FxWaveScratch* s)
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
            s->origin[sel] = s->rec[0].dst;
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
