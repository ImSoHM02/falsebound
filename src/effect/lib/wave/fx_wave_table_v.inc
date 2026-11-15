/*
 * Variant of fx_wave_table (wave/fx_wave_table.inc) for the modules whose work area is laid out
 * differently (z061, b137): same code, but the fields sit at other offsets. The module source defines
 * FxWaveTblWork and FxWaveTblScratch (only the fields below) before including this file.
 */
static void fx_wave_table_v(s32 unused, FxWaveTblWork* w, FxWaveTblScratch* s)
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
