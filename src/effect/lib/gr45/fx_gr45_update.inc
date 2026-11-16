/*
 * One frame of b045's spark grid (fn_92_AB8; fx_gi24_update with 384 sparks): places the sparks and the grid, draws
 * them, then advances the progress of everything. A spark that passes the end (0x4000) restarts at the next path
 * point, flying straight to the controller's second point, while the effect runs (stage below 0xFFFF) and otherwise
 * stops and counts as done. The rows and grid points start once the first spark is three quarters along. The effect
 * ends (stage 0x10000) when the sparks, the rows and the points are all done; the fade-out starts after 200 frames.
 */
static void fx_gr45_update(FxWaveCtl* ctl, s32 unused, FxGr45Work* w)
{
    FxGr45Scratch sc;
    s32 finished;
    s32 i;
    s32 j;
    s32 n;
    s32 done;

    gfx_get_ot();
    finished = 0;
    if (w->npts == 0) {
        w->npts = 1;
    }
    fx_gr45_place(ctl, w, &sc);
    fx_gr45_grid_place(ctl, w, &sc);
    fx_gr45_sprites_draw(ctl, w, &sc);
    fx_gr45_grid_draw(ctl, w, &sc);
    done = 0;
    for (n = 0; n < 384; n++) {
        if (FX_STAGE_END <= w->stage && w->prog[n] < 0) {
            w->prog[n] = 0x4000;
        } else {
            w->prog[n] += w->rate;
        }
        if (w->prog[n] > 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog[n] -= 0x4000;
            } else {
                done++;
                w->prog[n] = 0x4000;
            }
            w->start[n] = w->path[FX_MOD(n, w->npts)];
            w->end[n] = ctl->p2;
        }
    }
    if (w->prog[0] > 0x3000 && w->grid_on == 0) {
        w->grid_on = 1;
    }
    if (done >= 384) {
        finished = 1;
    }
    if (w->grid_on >= 1) {
        n = 0;
        for (i = 0; i < 24; i++) {
            w->row_prog[i] += w->row_rate;
            if (w->row_prog[i] > 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->row_prog[i] -= 0x4000;
                } else {
                    w->row_prog[i] = 0x4000;
                    n++;
                }
            }
        }
        if (n >= 24) {
            finished++;
        }
        n = 0;
        for (i = 0; i < 24; i++) {
            for (j = 0; j < 16; j++) {
                w->prog_b[i][j] += w->grid_rate;
                if (w->prog_b[i][j] > 0x4000) {
                    if (finished < 2) {
                        w->prog_b[i][j] -= 0x4000;
                    } else {
                        w->prog_b[i][j] = 0x4000;
                        n++;
                    }
                    w->prog_a[i][j] = w->row_prog[i];
                }
            }
        }
        if (n >= 384) {
            finished++;
        }
    }
    w->frame++;
    if (w->grid_on >= 1) {
        ctl->running = 1;
    }
    if (w->frame >= 200) {
        w->stage = FX_STAGE_END;
    }
    if (finished == 3) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}
