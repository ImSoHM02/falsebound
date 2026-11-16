/*
 * One frame of the Ra sparks (fx_ra_sparks_init): follows the source point, places and draws the sparks, then
 * advances them; a spark past the end restarts at its attachment point and counts a lap, or stays at the end once
 * the effect closes (stage 0xFFFF; sparks that had not started jump to the end). When all 256 are at the end the
 * part is over (stage 0x10000).
 */
static void fx_ra_sparks_update(FxWaveCtl* ctl, s32 unused, FxRaSparkWork* w)
{
    FxRaSparkScratch sc;
    s32 cnt;
    s32 fin;
    s32 i;

    cnt = 0;
    fin = 0;
    w->src = ctl->src;
    fx_ra_sparks_place(ctl, w, &sc);
    fx_ra_sparks_draw((FxOrbView*)ctl, w, &sc);
    for (i = 0; i < 256; i++) {
        if (FX_STAGE_END <= w->stage && w->prog[i] < 0) {
            w->prog[i] = 0x4000;
        } else {
            w->prog[i] += w->rate;
        }
        if (w->prog[i] >= 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog[i] -= 0x4000;
                w->org[i] = w->pts5[i % 5];
                w->laps[i]++;
            } else {
                cnt++;
                w->prog[i] = 0x4000;
            }
        }
    }
    if (cnt == 256) {
        fin = 1;
    }
    w->frame++;
    if (fin == 1) {
        w->stage = FX_STAGE_DONE;
    }
}
