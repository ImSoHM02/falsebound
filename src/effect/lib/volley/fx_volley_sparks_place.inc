/*
 * Places the 128 impact sparks of the volley family as pairs of points (the head and a tail 0xD00 of progress
 * behind it) on a sphere round the spark's start point (reset to the target while the progress is 0 or less) whose
 * radius grows with the progress. The glow size is a base plus sin(progress) times a wobbling rate, the alpha fades
 * over the second half.
 */
static void fx_volley_sparks_place(FxWaveCtl* ctl, FxVolleyWork* w, FxVolleyScratch* sc)
{
    s32 i;
    s32 k;
    s32 progress;
    s32 tail_prog;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 wob_seed = 0x5423;
    f32 wob_rate;
    f32 radius;
    f32 pt_y;

    for (i = 0; i < 128; i++) {
        progress = w->prog_m[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
            w->start_m[i] = w->dst;
        }
        wob_rate = w->size_swing_m + w->size_wobble_m * math_sin(wob_seed);
        radius = math_sin(progress);
        radius = radius * wob_rate;
        sc->size_m[i] = w->size_base_m + radius;
        tail_prog = progress;
        for (k = 0; k < 2; k++, tail_prog -= 0xD00) {
            radius = (w->radius_m * (f32)tail_prog) / 16384.0f;
            if (tail_prog < 0) {
                tail_prog = 0;
            } else if (tail_prog > 0x4000) {
                tail_prog = 0x4000;
            }
            pt_y = radius * math_sin(elev_seed + 0x4000);
            radius = radius * math_sin(elev_seed);
            sc->pts_m[i][k].x = radius * math_sin(turn_seed);
            sc->pts_m[i][k].y = pt_y;
            sc->pts_m[i][k].z = radius * math_sin(turn_seed + 0x4000);
            PSVECAdd(&w->start_m[i], &sc->pts_m[i][k], &sc->pts_m[i][k]);
        }
        if (progress < 0x2000) {
            sc->alpha_m[i] = w->col_m[3];
        } else {
            sc->alpha_m[i] = (w->col_m[3] * (0x4000 - progress)) / 8192;
        }
        wob_seed += 0x5853;
        elev_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
