/*
 * One frame of the second part of effect b118: until stage 2 the height of the squares follows the source point;
 * places and draws the 64 squares, then advances them (progress += rate; a square past one lap restarts at the
 * source point and is marked as started, or, once the effect closes (stage 0xFFFF), stays at the end). When all 64
 * have reached the end the part is done (stage 0x10000) and the controller stops running.
 */
static void fx_swirl2_update(FxWaveCtl* ctl, s32 unused, FxSwirl2Work* w)
{
    FxSwirl2Scratch sc;
    s32 cnt = 0;
    s32 fin = 0;
    s32 i;
    s32 t;

    fn_800A1998();
    if (w->stage <= 2) {
        w->k48 = ctl->src.y;
        if (w->stage == 2) {
            w->stage = 3;
        }
    }
    sc.k = 15.0f;
    fx_swirl2_place(ctl, w, &sc);
    fx_swirl2_draw(ctl, w, &sc);
    for (i = 0; i < 64; i++) {
        if (w->stage >= 2 && w->prog[i] < 0) {
            w->hit[i] = 1;
        }
        w->prog[i] += w->rate;
        t = w->prog[i];
        if (t > 0x4000) {
            if (w->stage < 0xFFFF) {
                w->prog[i] = t - 0x4000;
                w->pos[i] = ctl->src;
                if (w->stage >= 2) {
                    w->hit[i] = 1;
                }
            } else {
                cnt++;
                w->prog[i] = 0x4000;
            }
        }
    }
    if (cnt == 64) {
        fin = 1;
    }
    w->frame++;
    if (fin == 1) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}
