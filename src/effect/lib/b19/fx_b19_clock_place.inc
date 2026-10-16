/*
 * The clock of the b019 family (b019, z010): splits the running time into hours (counted in 12-minute steps of the
 * day, i.e. the hour hand's 60 positions), minutes and seconds, sets the count of minutes left to the end time (in
 * 5-minute steps when the minute hand jumps by 5; 0 once the end time is reached, which also moves the clock to mode 1)
 * and turns each hand: step 5 = twelve jumps per turn, n = 60 / n jumps, 0 = smooth. The plate (hand 0) does not turn.
 * Once the clock breaks up (mode 2) every hand also spins by `spin` and drifts from the centre on a sphere of radius
 * 0.8 * amp * sin(k_fc); the alpha of all four is amax * alpha_prog / 16384.
 */
static void fx_b19_clock_place(void* unused, FxB19Work* w, FxB19Scratch* s)
{
    s32 i;
    s32 c1;
    s32 c2;
    f32 r;
    f32 a;
    f32 b;
    Vec d;
    s32 t;

    r = 0.8f * (w->amp * fn_800A99F4(w->k_fc));
    c1 = 0x5863;
    c2 = 0x2356;
    t = w->time % 86400;
    w->sec = t % 60;
    w->min = t / 60 % 60;
    w->hour = t / 60 / 12 % 1440;
    if (w->end_time - w->time <= 0) {
        if (w->mode == 0) {
            w->mode = 1;
        }
        w->count = 0;
    } else if (w->step_m == 5) {
        w->count = (w->end_time - (w->time + 1)) / 300 + 1;
    } else {
        w->count = (w->end_time - (w->time + 1)) / 60 + 1;
    }
    for (i = 0; i < 4; i++) {
        if (i == 3) {
            if (w->step_s == 5) {
                w->hand[i] = ((w->sec / 5) << 16) / 12;
            } else if (w->step_s != 0) {
                w->hand[i] = FX_DIV(FX_DIV(w->sec, w->step_s) << 16, FX_DIV(60, w->step_s));
            } else {
                w->hand[i] = (w->sec << 16) / 60;
            }
        }
        if (i == 1) {
            if (w->step_m == 5) {
                w->hand[i] = ((w->min / 5) << 16) / 12;
            } else if (w->step_m != 0) {
                w->hand[i] = FX_DIV(FX_DIV(w->min, w->step_m) << 16, FX_DIV(60, w->step_m));
            } else {
                w->hand[i] = (w->min << 16) / 60;
            }
        }
        if (i == 2) {
            if (w->step_h == 5) {
                w->hand[i] = ((w->hour / 5) << 16) / 12;
            } else if (w->step_h != 0) {
                w->hand[i] = FX_DIV(FX_DIV(w->hour, w->step_h) << 16, FX_DIV(60, w->step_h));
            } else {
                w->hand[i] = (w->hour << 16) / 60;
            }
        }
        if (i == 0) {
            w->hand[i] = 0;
        }
        if (w->mode > 1) {
            w->hand[i] += w->spin;
            a = r * fn_800A99F4(c1 + 0x4000);
            b = r * fn_800A99F4(c1);
            d.x = b * fn_800A99F4(c2);
            d.y = a;
            d.z = b * fn_800A99F4(c2 + 0x4000);
            s->hpos[i] = w->org;
            PSVECAdd(&d, &s->hpos[i], &s->hpos[i]);
            c1 += 0x6358;
            c2 += 0x5358;
        } else {
            s->hpos[i] = w->org;
        }
        s->halpha[i] = (w->col[3] * w->alpha_prog) / 16384;
    }
}
