/*
 * The clock of the b019 family (b019, z010): splits the running time into hours (counted in 12-minute steps of the
 * day, i.e. the hour hand's 60 positions), minutes and seconds, sets the count of minutes left to the end time (in
 * 5-minute steps when the minute hand jumps by 5; 0 once the end time is reached, which also moves the clock to mode 1)
 * and turns each hand: step 5 = twelve jumps per turn, n = 60 / n jumps, 0 = smooth. The plate (hand 0) does not turn.
 * Once the clock breaks up (mode 2) every hand also spins by `spin` and drifts from the centre on a sphere of radius
 * 0.8 * amp * sin(shake_angle). The alpha of all four is amax * alpha_prog / 16384.
 */
static void fx_b19_clock_place(void* unused, FxB19Work* w, FxB19Scratch* s)
{
    s32 i;
    s32 tilt;
    s32 turn;
    f32 radius;
    f32 lift;
    f32 flat;
    Vec offset;
    s32 day_sec;

    radius = 0.8f * (w->amp * math_sin(w->shake_angle));
    tilt = 0x5863;
    turn = 0x2356;
    day_sec = w->time % 86400;
    w->sec = day_sec % 60;
    w->min = day_sec / 60 % 60;
    w->hour = day_sec / 60 / 12 % 1440;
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
            lift = radius * math_sin(tilt + 0x4000);
            flat = radius * math_sin(tilt);
            offset.x = flat * math_sin(turn);
            offset.y = lift;
            offset.z = flat * math_sin(turn + 0x4000);
            s->hpos[i] = w->org;
            PSVECAdd(&offset, &s->hpos[i], &s->hpos[i]);
            tilt += 0x6358;
            turn += 0x5358;
        } else {
            s->hpos[i] = w->org;
        }
        s->halpha[i] = (w->col[3] * w->alpha_prog) / 16384;
    }
}
