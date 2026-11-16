/* Same code as fx_swirl2_update, with other field offsets and constants. */
/*
 * One frame of the second part of effect b118: until stage 2 the height of the squares follows the source point;
 * places and draws the 64 squares, then advances them (progress += rate; a square past one lap restarts at the
 * source point and is marked as started, or, once the effect closes (stage 0xFFFF), stays at the end). When all 64
 * have reached the end the part is done (stage 0x10000) and the controller stops running.
 */
static void fx_swirl2_update_r1(FxWaveCtl* ctl, s32 unused, FxSwirl2Work* w)
{
    FxSwirl2Scratch sc;
    s32 cnt;
    s32 fin;
    s32 i;

    gfx_get_ot();
    cnt = 0;
    fin = 0;
    if (w->stage <= 2) {
        w->src_y = ctl->src.y;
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
        if (w->prog[i] > 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog[i] -= 0x4000;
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
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}
