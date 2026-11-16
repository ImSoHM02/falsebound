/*
 * Places Kuriboh's 80 two-layer motes (z034, fn_12_316C): fx_motes128b_place for FxKuriWork without the origin (the
 * draws use the current target's matrix), plus a second point per mote at 1.2 times the first's radius on angles
 * 0x4358 further (layer 2); layer 1's alpha fades from 0x2200 as in fx_motes128b_place, layer 2's is full up to
 * 0x3000 and fades over the last quarter.
 */
static void fx_kuri_motes_place(FxSlfCtl* unused, FxKuriWork* w, FxKuriScratch* s)
{
    f32 outer_k = 1.2f;
    s32 i;
    s32 progress;
    s32 fade_left;
    s32 tilt = 0x5863;
    s32 turn = 0x2356;
    s32 wob_angle = 0x5423;
    f32 tmp;
    f32 lift;
    f32 flat;
    f32 outer_flat;
    f32 glow_span;

    for (i = 0; i < 80; i++) {
        progress = w->prog3[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
        }
        tmp = w->r3 * math_sin(progress);
        lift = tmp * math_sin(tilt + 0x4000);
        flat = tmp * math_sin(tilt);
        glow_span = w->size_wobble3 * math_sin(wob_angle);
        glow_span = w->size_swing3 + glow_span;
        tmp = math_sin(progress);
        tmp = tmp * glow_span;
        s->mote_size[i] = w->size3 + tmp;
        s->mote[i].x = flat * math_sin(turn);
        s->mote[i].y = lift;
        s->mote[i].z = flat * math_sin(turn + 0x4000);
        outer_flat = outer_k * flat;
        s->mote2[i].x = outer_flat * math_sin(turn + 0x4358);
        s->mote2[i].y = outer_k * lift;
        s->mote2[i].z = outer_flat * math_sin(turn + 0x8358);
        if (progress < 0x2200) {
            s->mote_a1[i] = w->col3[3];
        } else {
            fade_left = 0x3200 - progress;
            if (fade_left < 0) {
                fade_left = 0;
            }
            s->mote_a1[i] = (w->col3[3] * fade_left) / 3584;
        }
        if (progress < 0x3000) {
            s->mote_a2[i] = w->col3[7];
        } else {
            s->mote_a2[i] = (w->col3[7] * (0x4000 - progress)) / 4096;
        }
        wob_angle += 0x5853;
        tilt += 0x2358;
        turn += 0x5358;
    }
}
