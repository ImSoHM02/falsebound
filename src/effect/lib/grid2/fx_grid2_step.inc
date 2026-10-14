/*
 * One frame of the mote grid (z039): places the 192 motes, the ring sprites and the grid points into the scratch, draws
 * them (the motes once, the rings and the grid once for every target model) and advances the progress counters. While
 * the effect runs (stage below 0xFFFF) a counter that arrives at 0x4000 starts again (a mote at its attachment point);
 * afterwards it stays at the end and is counted, and the counts decide when the motes (192), the ring sprites (24) and
 * the grid (24 x 16 = 384 points) are over (stage 0x10000 once all three are).
 */
static void fx_grid2_step(FxOrb64Ctl* ctl, s32 cmd, FxGrid2Work* w)
{
    FxGrid2Scratch sc;
    s32 i;
    s32 j;
    s32 k;
    s32 fin;
    s32 done;

    fn_800A1998();
    fin = 0;
    if (w->nbpos == 0) {
        w->nbpos = 1;
    }
    fx_grid2_motes_place(ctl, w, &sc);
    fx_grid2_place(ctl, w, &sc);
    fx_sprites64_draw_r2((FxWaveHost230*)ctl, (struct FxSprites64Work_fxsprites64drawr2*)w, (struct FxSprites64Scratch_fxsprites64drawr2*)&sc);
    for (j = 0; j < ctl->nb; j++) {
        w->cur = j;
        fx_grid2_draw(ctl, w, &sc);
    }
    done = 0;
    for (i = 0; i < 192; i++) {
        if (w->stage >= 0xFFFF && w->prog[i] < 0) {
            w->prog[i] = 0x4000;
        } else {
            w->prog[i] += w->rate_a;
        }
        if (w->prog[i] > 0x4000) {
            if (w->stage < 0xFFFF) {
                w->prog[i] -= 0x4000;
            } else {
                done++;
                w->prog[i] = 0x4000;
            }
            fx_grid2_restart(ctl, w, i);
        }
    }
    if (done >= 0xC0) {
        fin = 1;
    }
    if (w->sub >= 1) {
        done = 0;
        for (i = 0; i < 24; i++) {
            w->row_prog[i] += w->row_rate;
            if (w->row_prog[i] > 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->row_prog[i] -= 0x4000;
                } else {
                    w->row_prog[i] = 0x4000;
                    done++;
                }
            }
        }
        if (done >= 0x18) {
            fin++;
        }
        done = 0;
        for (i = 0; i < 24; i++) {
            for (k = 0; k < 16; k++) {
                w->prog_b[i][k] += w->grid_rate;
                if (w->prog_b[i][k] > 0x4000) {
                    if (fin < 2) {
                        w->prog_b[i][k] -= 0x4000;
                    } else {
                        w->prog_b[i][k] = 0x4000;
                        done++;
                    }
                    w->prog_a[i][k] = w->row_prog[i];
                }
            }
        }
        if (done >= 0x180) {
            fin++;
        }
    }
    w->frame++;
    if (w->sub >= 1) {
        ctl->running = 1;
    }
    if (w->frame >= 0xC8) {
        w->stage = 0xFFFF;
    }
    if (fin == 3) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}
