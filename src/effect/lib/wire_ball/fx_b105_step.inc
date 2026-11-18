/*
 * The frame of b105's main part: the foot point under the target, the streams and sparks placed and drawn, the
 * stream progress advanced (capped at 0x18000). From stage 1 the spark progress runs (wrapping at 0x4000 until stage 3,
 * then held at 0x4000). From stage 2 the stream alpha fades by 4 per frame. While the stage is 1..3 the effect reports
 * itself as running.
 */
static void fx_b105_step(FxWaveCtl* ctl, s32 cmd, B105Work* w)
{
    B105Scratch sc;
    int i;
    int j;
    s32 fade_a;

    w->target = ctl->dst;
    w->target.y = 0.0f;
    fx_b105_streams_place(ctl, w, &sc);
    fx_b105_sparks_place(ctl, w, &sc);
    fx_b105_streams_draw(ctl, w, &sc);
    fx_b105_sparks_draw(ctl, w, &sc);
    for (i = 0; i < 64; i++) {
        w->prog[i] += w->rate;
        if (0x18000 < w->prog[i]) {
            w->prog[i] = 0x18000;
        }
    }
    if (w->stage >= 1) {
        for (i = 0; i < 12; i++) {
            for (j = 0; j < 16; j++) {
                w->sprog[i][j] += w->srate;
                if (w->sprog[i][j] >= 0x4000) {
                    if (w->stage < 3) {
                        w->sprog[i][j] -= 0x4000;
                    } else {
                        w->sprog[i][j] = 0x4000;
                    }
                }
            }
        }
    }
    if (w->stage >= 2 && w->col[3] != 0) {
        fade_a = w->col[3] - 4;
        if (fade_a < 0) {
            fade_a = 0;
        }
        w->col[3] = fade_a;
    }
    if (w->stage >= 1 && w->stage < 4) {
        ctl->running = 1;
    }
    w->frame++;
}
