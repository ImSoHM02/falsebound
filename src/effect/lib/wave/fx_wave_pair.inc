/*
 * Two sine/cosine tables of 17 points (a circle in steps of 0x1000, shifted
 * by `phase` and scaled by `amp` on odd frames). The first circle has the
 * radius r0 * t / 16384 * amp; the second one that times `rscale`, which is
 * also stored in the scratch. The work area's position is set from the
 * scratch's first Vec.
 */
static void fx_wave_pair(void* unused, FxWavePairWork* w, FxWavePairScratch* s)
{
    f32 rad;
    f32 amp;
    s32 base;
    s32 j;
    s32 k;
    s32 a;

    base = 0;
    amp = 1.0f;
    if (w->frame % 2 != 0) {
        base = w->phase;
        amp = w->amp;
    }
    w->pos = s->v;
    rad = w->r0 * (f32)w->t / 16384.0f;
    for (j = 0; j < 2; j++) {
        if (j != 0) {
            rad = rad * w->rscale;
            s->rad1 = rad;
        }
        rad = rad * amp;
        for (k = 0; k <= 16; k++) {
            a = base + (k << 16) / 16;
            s->sin_tab[j][k] = rad * fn_800A99F4(a);
            s->cos_tab[j][k] = rad * fn_800A99F4(a + 0x4000);
        }
    }
}
