/*
 * Two sine/cosine tables of 17 points (a circle in steps of 0x1000, shifted
 * by `phase` and scaled by `amp` on odd frames). The first circle has the
 * radius r0 * t / 16384 * amp; the second one that times `rscale`, which is
 * also stored in the scratch. The work area's position is set from the
 * scratch's first Vec.
 */
static void fx_wave_pair(void* unused, FxWavePairWork* w, FxWavePairScratch* s)
{
    f32 radius;
    f32 amp;
    s32 ang_base;
    s32 j;
    s32 k;
    s32 angle;

    ang_base = 0;
    amp = 1.0f;
    if (w->frame % 2 != 0) {
        ang_base = w->phase;
        amp = w->amp;
    }
    w->pos = s->v;
    radius = w->r0 * (f32)w->t / 16384.0f;
    for (j = 0; j < 2; j++) {
        if (j != 0) {
            radius = radius * w->rscale;
            s->rad1 = radius;
        }
        radius = radius * amp;
        for (k = 0; k <= 16; k++) {
            angle = ang_base + (k << 16) / 16;
            s->sin_tab[j][k] = radius * math_sin(angle);
            s->cos_tab[j][k] = radius * math_sin(angle + 0x4000);
        }
    }
}
