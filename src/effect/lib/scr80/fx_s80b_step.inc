/*
 * One frame of b027's second part: takes the host's destination, places and draws the rising column, raises it by
 * rise_rate (to 0x4000) and advances every sprite of the rings that have started (a sprite that passes 0x4000 starts
 * over and is placed anew until the stage reaches 0xFFFF, then it is counted); from stage 1 the ring B timers run the
 * same way until stage 2. When all 160 column sprites and all 240 timers are over the stage becomes 0x10000.
 */
static void fx_s80b_step(FxWaveCtl* ctl, s32 cmd, FxS80BWork* w)
{
    FxS80BScratch sc;
    s32 i;
    s32 j;
    s32 n;
    s32 m;
    s32 fin;

    fn_800A1998();
    fin = 0;
    w->dst = ctl->dst;
    fx_s80b_place(ctl, w, &sc);
    fx_s80b_draw(ctl, w, &sc);
    n = 0;
    if (w->sub >= 0) {
        w->rise += w->rise_rate;
        if (w->rise >= 0x4000) {
            w->rise = 0x4000;
        }
        for (i = 0; i < 16; i++) {
            if (w->rise - (i * 0x4000) / 16 >= 0) {
                for (j = 0; j < 10; j++) {
                    w->prog_c[i][j] += w->rate_c;
                    if (w->prog_c[i][j] >= 0x4000) {
                        if (w->stage < 0xFFFF) {
                            w->prog_c[i][j] -= 0x4000;
                            w->live_c[i][j] = 0;
                        } else {
                            w->prog_c[i][j] = 0x4000;
                            n++;
                        }
                    }
                }
            }
        }
    }
    if (n >= 0xA0) {
        fin = 1;
    }
    m = 0;
    if (w->stage >= 1) {
        for (i = 0; i < 12; i++) {
            for (j = 0; j < 20; j++) {
                w->prog_b[i][j] += w->rate_b;
                if (w->prog_b[i][j] >= 0x4000) {
                    if (w->stage < 2) {
                        w->prog_b[i][j] -= 0x4000;
                        w->live_b[i][j] = 0;
                    } else {
                        w->prog_b[i][j] = 0x4000;
                        m++;
                    }
                }
            }
        }
    }
    if (m >= 0xF0) {
        fin++;
    }
    w->frame++;
    if (fin == 2) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}
