/*
 * Places the 128 motes of one cloud of b141's second state (FxDP1bWork): like fx_motes128d_place, but the glow size is
 * the progress sine times (kC + kB * sin(seed)) without a base and the alpha is not halved on the odd frames of a
 * flickering cloud. A mote that restarts takes the one source point of the work area.
 */
static void fx_dp1b_place(void* unused, FxDP1bWork* w, FxDP1bScratch* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 progress;
    s32 tilt = 0x5863;
    s32 turn = 0x2356;
    s32 wob_angle = 0x5423;
    f32 tmp;
    f32 lift;
    f32 flat;
    f32 glow_span;

    for (i = 0; i < 128; i++) {
        progress = w->prog[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
            w->org[i] = w->src;
        }
        tmp = w->kA * math_sin(progress);
        lift = tmp * math_sin(tilt + 0x4000);
        flat = tmp * math_sin(tilt);
        glow_span = w->kB * math_sin(wob_angle);
        glow_span = w->kC + glow_span;
        tmp = math_sin(progress);
        tmp = tmp * glow_span;
        s->size[i] = tmp;
        s->pts[i].x = flat * math_sin(turn);
        s->pts[i].y = lift;
        s->pts[i].z = flat * math_sin(turn + 0x4000);
        PSVECAdd(&w->org[i], &s->pts[i], &s->pts[i]);
        if (progress < 0x2000) {
            s->alpha[i] = w->col[3];
        } else {
            s->alpha[i] = (w->col[3] * (0x4000 - progress)) / 8192;
        }
        if (w->flicker != zero) {
            if (w->frame % 2 != 0) {
                s->size[i] *= 1.4f;
            }
        }
        wob_angle += 0x5853;
        tilt += 0x2358;
        turn += 0x5358;
    }
}
