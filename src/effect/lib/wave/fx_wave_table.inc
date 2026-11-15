/*
 * Fills the two 17-entry sine/cosine tables of the wave ring: entry k of
 * ring j is radius_j * sin / cos of the angle ang_base + k * 0x1000 (a full
 * turn over the 16 steps), where radius0/radius1 are scaled by `amp` and the
 * angle shifted by `phase` on odd frames. Also snapshots the centre.
 */
static void fx_wave_table(void* unused, FxWaveWork* w, FxWaveScratch* s)
{
    f32 radius;
    s32 j;
    f32 amp;
    s32 k;
    s32 angle;
    s32 ang_base;

    amp = 1.0f;
    ang_base = 0;
    if (w->frame % 2 != 0) {
        ang_base = w->phase;
        amp = w->amp;
    }
    w->center2 = w->center;
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            radius = w->radius0 * amp;
        } else {
            radius = w->radius1 * amp;
        }
        for (k = 0; k <= 16; k++) {
            angle = ang_base + (k << 16) / 16;
            s->sin_tab[j][k] = radius * math_sin(angle);
            s->cos_tab[j][k] = radius * math_sin(angle + 0x4000);
        }
    }
}
