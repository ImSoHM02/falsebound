/*
 * Places Kuriboh's 80 spark pairs (z034, fn_12_2B04): fx_pairs128_place for FxKuriWork. A spark at progress 0 or
 * less restarts at target point i mod nb. The two points are kept relative to the spark's start (the draws use the
 * target's own matrix), the glow size and the alpha fade (halved on odd frames while flick2 is set) as in
 * fx_pairs128_place.
 */
static void fx_kuri_pairs_place(FxSlfCtl* ctl, FxKuriWork* w, FxKuriScratch* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 k;
    s32 progress;
    s32 lag_prog;
    s32 tilt = 0x5863;
    s32 turn = 0x2356;
    s32 wob_angle = 0x5423;
    f32 tmp;
    f32 lift;
    f32 flat;
    f32 glow_span;

    for (i = 0; i < 80; i++) {
        progress = w->prog2[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
            w->start2[i] = w->bpos[FX_MOD(i, ctl->nb)];
        }
        glow_span = w->size_wobble2 * math_sin(wob_angle);
        glow_span = w->size_swing2 + glow_span;
        tmp = math_sin(progress);
        tmp = tmp * glow_span;
        lag_prog = progress;
        s->pair_size[i] = w->size2 + tmp;
        for (k = 0; k < 2; k++, lag_prog -= 0xD00) {
            tmp = (w->r2 * (f32)lag_prog) / 16384.0f;
            if (lag_prog < 0) {
                lag_prog = 0;
            } else if (lag_prog > 0x4000) {
                lag_prog = 0x4000;
            }
            lift = tmp * math_sin(tilt + 0x4000);
            flat = tmp * math_sin(tilt);
            s->pair[i][k].x = flat * math_sin(turn);
            s->pair[i][k].y = lift;
            s->pair[i][k].z = flat * math_sin(turn + 0x4000);
        }
        if (progress < 0x2000) {
            s->pair_alpha[i] = w->col2[3];
        } else {
            s->pair_alpha[i] = (w->col2[3] * (0x4000 - progress)) / 8192;
        }
        if (w->flick2 != zero) {
            if (w->tick % 2 != 0) {
                s->pair_alpha[i] *= 0.5f;
            }
        }
        wob_angle += 0x5853;
        tilt += 0x2358;
        turn += 0x5358;
    }
}
