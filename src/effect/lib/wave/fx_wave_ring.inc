/*
 * The 64 points of the wave ring's helix: the point k lies on a circle of
 * radius amp * prog / 16384 at angles that advance by fixed steps per point
 * (starting from frame-dependent offsets), and is moved to the ring's
 * origin (the outer work area's, or the scratch's own). amp is scaled by
 * 1.05 on even frames. live is 0 while prog is negative.
 * As fx_helix64b_place, the original is a library body for N rings with
 * N = 1 (`origin[1]`, `ring[1][64]`, the `sel` loop) and a running point
 * counter from 7 that drives both seeds (0x2B8A3 = 7 * 0x6385,
 * 0x407BC = 7 * 0x9364).
 */
static void fx_wave_ring(FxWaveOuter* a, FxWaveWork* w, FxWaveScratch* s)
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
            s->origin[sel] = s->rec[0].dst;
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
