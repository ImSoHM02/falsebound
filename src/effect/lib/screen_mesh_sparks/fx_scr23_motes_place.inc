/*
 * Places b023's 128 motes (fn_73_30AC; fx_motes128d_place_r1 at this work area's offsets): a mote whose progress has
 * not started takes attachment point i % 2 of the first target as its start. Glow size size_m0 + sin(progress) *
 * (size_m1 + wob_m * sin(seed)), 1.4 times as big on odd ticks while `pulse` is set.
 */
static void fx_scr23_motes_place(void* unused, FxScr23Top* w, FxScr23Scratch* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 progress;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;
    f32 radius;
    f32 pt_y;
    f32 pt_xz;
    f32 grow;

    for (i = 0; i < 128; i++) {
        progress = w->pm[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
            w->posm[i] = w->sel[i % 2];
        }
        radius = w->rad_m * math_sin(progress);
        pt_y = radius * math_sin(elev_seed + 0x4000);
        pt_xz = radius * math_sin(elev_seed);
        grow = w->wob_m * math_sin(size_seed);
        grow = w->size_m1 + grow;
        radius = math_sin(progress);
        radius = radius * grow;
        s->size_m[i] = w->size_m0 + radius;
        s->pts_m[i].x = pt_xz * math_sin(turn_seed);
        s->pts_m[i].y = pt_y;
        s->pts_m[i].z = pt_xz * math_sin(turn_seed + 0x4000);
        PSVECAdd(&w->posm[i], &s->pts_m[i], &s->pts_m[i]);
        if (progress < 0x2000) {
            s->alpha_m[i] = w->col_m[3];
        } else {
            s->alpha_m[i] = (w->col_m[3] * (0x4000 - progress)) / 8192;
        }
        if (w->pulse != zero) {
            if (w->tick % 2 != 0) {
                s->size_m[i] *= 1.4f;
            }
        }
        size_seed += 0x5853;
        elev_seed += 0x2358;
        turn_seed += 0x5358;
    }
}
