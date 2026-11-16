/*
 * Places b105's 64 streams of 49 points. Each point lags the one before by `lag` of progress. During the flight
 * (progress below 0x4000) a point lies on the line from the stream's start to the target, pushed sideways by a wobble
 * whose radius grows and shrinks with the progress (8 + 3 sin of the stream's angle, plus a lift of 16 sin(2p));
 * after it the points coil round the target on a sphere whose radius grows to `coil` (1.5 x coil vertically) over
 * the next 0x8000, each stream turning at its own speed; the wobble fades out until 0x8000.
 */
static void fx_b105_streams_place(FxWaveCtl* ctl, B105Work* w, B105Scratch* s)
{
    Vec* pt;
    Vec org;
    Vec dst;
    Vec span;
    Vec off;
    f32 amp;
    f32 amp2;
    f32 coil_turn;
    f32 coil_elev;
    f32 turn_rate;
    f32 elev_rate;
    f32 coil_r;
    f32 coil_y;
    f32 wob_r;
    f32 lift;
    f32 coil_xz;
    f32 ang;
    int i;
    int k;
    s32 p;
    s32 lift_prog;
    s32 coil_prog;
    s32 turn_base;
    s32 elev_base;
    s32 wob_seed;

    wob_r = w->coil;
    amp = wob_r;
    turn_rate = 0.0f;
    amp2 = 1.5f * wob_r;
    elev_rate = turn_rate;
    ang = turn_rate;
    turn_base = 0;
    elev_base = 0;
    for (i = 0; i < 64; i++) {
        p = w->prog[i];
        wob_seed = i * 0x7635;
        if (p < 0) {
            p = 0;
        }
        ang += 43107.0f;
        lift_prog = p * 2;
        if (p <= 0) {
            w->org[i] = ctl->src;
        }
        for (k = 0; k <= 0x30; k++) {
            pt = &s->pts[i][k];
            org = w->org[i];
            dst = ctl->dst;
            PSVECSubtract(&dst, &org, &span);
            if (p < 0x4000) {
                wob_r = math_sin(p) * (8.0f + 3.0f * math_sin((s32)ang));
                lift = 16.0f * math_sin(lift_prog);
                off.x = wob_r * math_sin(wob_seed);
                off.y = lift + wob_r * math_sin(wob_seed + 0x4000);
                off.z = 0.0f;
                pt->x = span.x * (f32)p / 16384.0f;
                pt->y = span.y * (f32)p / 16384.0f;
                pt->z = span.z * (f32)p / 16384.0f;
                PSVECAdd(&org, pt, pt);
                PSVECAdd(&off, pt, pt);
            } else {
                coil_prog = p - 0x4000;
                if (coil_prog < 0x8000) {
                    coil_r = amp * (f32)coil_prog / 32768.0f;
                    coil_y = amp2 * (f32)coil_prog / 32768.0f;
                } else {
                    coil_r = amp;
                    coil_y = amp2;
                }
                coil_elev = (f32)elev_base + (f32)coil_prog * elev_rate;
                coil_turn = (f32)turn_base + (f32)coil_prog * turn_rate;
                coil_y = coil_y * math_sin((s32)coil_elev);
                coil_xz = coil_r * math_sin((s32)(16384.0f + coil_elev));
                pt->x = coil_xz * math_sin((s32)coil_turn);
                pt->y = coil_y;
                pt->z = coil_xz * math_sin((s32)(16384.0f + coil_turn));
                PSVECAdd(&dst, pt, pt);
                if (p < 0x8000) {
                    wob_r = math_sin(p) * (8.0f + 3.0f * math_sin((s32)ang));
                    off.x = wob_r * math_sin(wob_seed);
                    off.y = wob_r * math_sin(wob_seed + 0x4000);
                    off.z = 0.0f;
                    PSVECAdd(&off, pt, pt);
                }
            }
            p -= w->lag;
            if (p < 0) {
                p = 0;
            }
            lift_prog = p * 2;
        }
        elev_base += 0x4654;
        turn_base += 0xA876;
        elev_rate = 0.5f + (1.5f + 1.5f * math_sin(elev_base));
        turn_rate = 1.0f + (3.0f + 3.0f * math_sin(turn_base));
    }
}
