/*
 * Two pairs of 17-point circles of the funnel effect: for each of the two
 * stages j, the base height is s->unit * rise / 16384 (rise = t84 for stage 0 and t7c
 * for stage 1, clamped to 0..0x4000), and the two circles of the stage get
 * radii k[j][i] * grow[j] / 16384 (grow clamped at 0; scaled by kodd on odd
 * frames); the tables hold radius * sin / cos for angle steps of 0x1000
 * (shifted by phase on odd frames). The stage alphas are the work area's
 * two alphas scaled by `fade` / 16384.
 */
static void fx_funnel_rings2(void* unused, FxFnRingsWork* w, FxFnRingsScratch* s)
{
    s32 j;
    s32 i;
    s32 k;
    s32 base;
    s32 angle;
    s32 rise;
    s32 grow;
    f32 radius;

    base = 0;
    if (w->frame % 2 != 0) {
        base = w->phase;
    }
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            rise = w->sweep_start;
        } else {
            rise = w->sweep_end;
        }
        if (rise < 0) {
            rise = 0;
        } else if (rise > 0x4000) {
            rise = 0x4000;
        }
        grow = w->m[j];
        if (grow < 0) {
            grow = 0;
        }
        s->stage[j].x = 0.0f;
        s->stage[j].y = s->unit * (f32)rise / 16384.0f;
        s->stage[j].z = 0.0f;
        for (i = 0; i < 2; i++) {
            radius = w->k[j][i] * (f32)grow / 16384.0f;
            if (w->frame % 2 != 0) {
                radius = radius * w->kodd;
            }
            for (k = 0; k <= 16; k++) {
                angle = base + (k << 16) / 16;
                s->sin_tab[j][i][k] = radius * math_sin(angle);
                s->cos_tab[j][i][k] = radius * math_sin(angle + 0x4000);
            }
        }
        s->alpha[0][j] = w->alpha_a * w->fade / 16384;
        s->alpha[1][j] = w->alpha_b * w->fade / 16384;
    }
}
