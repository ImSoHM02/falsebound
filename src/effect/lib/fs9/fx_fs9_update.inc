/*
 * One frame of z009's flames (work area at +0x30C of the controller): takes the targets' first-frame centre,
 * places and draws the four particle sets and advances their counters. Set C grows row by row (c_grow) and its
 * flames restart at 0x4000 until stage 0xFFFF; set A runs from stage 1 and restarts until stage 2; the target
 * sparks B and D run from stage 3 (keeping the effect running until stage 0xFFFF) with a rate that grows by
 * accel per frame. From stage 0xFFFF (A: from 2) a counter that reaches 0x4000 stays there, and one that has not
 * started yet jumps to the end; once all four sets are over the stage becomes 0x10000 (done).
 */
static void fx_fs9_c_place(void* unused, FxFs9Work* w, FxFs9Scratch* s);
static void fx_fs9_a_place(void* unused, FxFs9Work* w, FxFs9Scratch* s);
static void fx_fs9_b_place(FxOrb64Ctl* ctl, FxFs9Work* w, FxFs9Scratch* s);
static void fx_fs9_d_place(FxOrb64Ctl* ctl, FxFs9Work* w, FxFs9Scratch* s);
static void fx_fs9_c_draw(FxOrb64Ctl* ctl, FxFs9Work* w, FxFs9Scratch* s);
static void fx_fs9_a_draw(FxOrb64Ctl* ctl, FxFs9Work* w, FxFs9Scratch* s);
static void fx_fs9_b_draw(FxOrb64Ctl* ctl, FxFs9Work* w, FxFs9Scratch* s);
static void fx_fs9_d_draw(FxOrb64Ctl* ctl, FxFs9Work* w, FxFs9Scratch* s);

static void fx_fs9_update(FxOrb64Ctl* ctl, s32 unused, FxFs9Work* w)
{
    FxFs9Scratch sc;
    s32 over;
    s32 n;
    s32 i;
    s32 k;
    s32 j;

    gfx_get_ot();
    over = 0;
    w->centre = ctl->p20;
    fx_fs9_c_place(ctl, w, &sc);
    fx_fs9_a_place(ctl, w, &sc);
    fx_fs9_b_place(ctl, w, &sc);
    fx_fs9_d_place(ctl, w, &sc);
    fx_fs9_c_draw(ctl, w, &sc);
    fx_fs9_a_draw(ctl, w, &sc);
    fx_fs9_b_draw(ctl, w, &sc);
    fx_fs9_d_draw(ctl, w, &sc);
    n = 0;
    if (w->k1C >= 0) {
        w->c_grow += w->c_grow_rate;
        if (w->c_grow >= 0x4000) {
            w->c_grow = 0x4000;
        }
        for (i = 0; i < 16; i++) {
            if (w->c_grow - (i * 0x4000) / 16 >= 0) {
                for (j = 0; j < 10; j++) {
                    w->c_prog[i][j] += w->c_rate;
                    if (w->c_prog[i][j] >= 0x4000) {
                        if (w->stage < FX_STAGE_END) {
                            w->c_prog[i][j] -= 0x4000;
                            w->c_live[i][j] = 0;
                        } else {
                            w->c_prog[i][j] = 0x4000;
                            n++;
                        }
                    }
                }
            }
        }
    }
    if (n >= 0xA0) {
        over = 1;
    }
    n = 0;
    if (w->stage >= 1) {
        for (i = 0; i < 12; i++) {
            for (j = 0; j < 20; j++) {
                w->a_prog[i][j] += w->a_rate;
                if (w->a_prog[i][j] >= 0x4000) {
                    if (w->stage < 2) {
                        w->a_prog[i][j] -= 0x4000;
                        w->a_live[i][j] = 0;
                    } else {
                        w->a_prog[i][j] = 0x4000;
                        n++;
                    }
                }
            }
        }
    }
    if (n >= 0xF0) {
        over++;
    }
    n = 0;
    if (w->stage >= 3) {
        if (w->stage < FX_STAGE_END) {
            ctl->running = 1;
        }
        for (k = 0; k < ctl->nb; k++) {
            for (j = 0; j < 80; j++) {
                if (FX_STAGE_END <= w->stage && w->b_prog[k][j] < 0) {
                    w->b_prog[k][j] = 0x4000;
                } else {
                    w->b_prog[k][j] += w->b_accel * w->frame + w->b_rate;
                }
                if (w->b_prog[k][j] >= 0x4000) {
                    if (w->stage < FX_STAGE_END) {
                        w->b_prog[k][j] -= 0x4000;
                    } else {
                        n++;
                        w->b_prog[k][j] = 0x4000;
                    }
                }
            }
        }
    }
    if (ctl->nb * 0x50 <= n) {
        over++;
    }
    n = 0;
    if (w->stage >= 3) {
        for (k = 0; k < ctl->nb; k++) {
            for (j = 0; j < 80; j++) {
                if (FX_STAGE_END <= w->stage && w->d_prog[k][j] < 0) {
                    w->d_prog[k][j] = 0x4000;
                } else {
                    w->d_prog[k][j] += w->d_accel * w->frame + w->d_rate;
                }
                if (w->d_prog[k][j] > 0x4000) {
                    if (w->stage < FX_STAGE_END) {
                        w->d_prog[k][j] -= 0x4000;
                    } else {
                        n++;
                        w->d_prog[k][j] = 0x4000;
                    }
                }
            }
        }
    }
    if (ctl->nb * 0x50 <= n) {
        over++;
    }
    w->frame++;
    if (over == 4) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}
