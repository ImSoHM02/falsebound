/*
 * Fills the two 17-entry sine/cosine tables of the wave ring: entry k of
 * ring j is radius_j * sin / cos of the angle base + k * 0x1000 (a full
 * turn over the 16 steps), where radius0/radius1 are scaled by `amp` and the
 * angle shifted by `phase` on odd frames. Also snapshots the centre.
 */
static void fx_wave_table(void* unused, FxWaveWork* w, FxWaveScratch* s)
{
    f32 rad;
    s32 j;
    f32 amp;
    s32 k;
    s32 a;
    s32 base;

    amp = 1.0f;
    base = 0;
    if (w->frame % 2 != 0) {
        base = w->phase;
        amp = w->amp;
    }
    w->center2 = w->center;
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            rad = w->radius0 * amp;
        } else {
            rad = w->radius1 * amp;
        }
        for (k = 0; k <= 16; k++) {
            a = base + (k << 16) / 16;
            s->sin_tab[j][k] = rad * fn_800A99F4(a);
            s->cos_tab[j][k] = rad * fn_800A99F4(a + 0x4000);
        }
    }
}
