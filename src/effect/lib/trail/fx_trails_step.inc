/*
 * One frame of the trail effects: copies the followed point from the host work
 * area, places and draws the trails (fx_trails_place, fx_trails_draw), then
 * advances the progress of all 128 trails by base + tick * speed. A trail that
 * passes the end of its path (0x4000 plus four lag steps) either stops there
 * (mode 0xFFFF) or wraps; its lap counter goes up either way. When every trail
 * has stopped, mode becomes 0x10000.
 */
static void fx_trails_step(FxTrailHost* host, s32 unused, FxTrailWork* w)
{
    FxTrailScratch sc;
    s32 end;
    s32 done;
    s32 i;
    s32 t;

    done = 0;
    end = w->step * 4 + 0x4000;
    w->center = host->pos;
    fx_trails_place(host, w, &sc);
    fx_trails_draw(host, w, &sc);
    for (i = 0; i < 128; i++) {
        w->prog[i] = (w->tick * w->speed + w->prog[i]) + w->base;
        t = w->prog[i];
        if (end < t) {
            if (w->mode == 0xFFFF) {
                w->prog[i] = end;
                done++;
                w->laps[i]++;
            } else {
                w->prog[i] = t - end;
                w->laps[i]++;
            }
        }
    }
    if (done == 128) {
        w->mode = 0x10000;
    }
    w->tick++;
}
