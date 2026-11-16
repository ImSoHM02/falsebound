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
    Vec end_span;
    Vec far;
    Vec base;
    Vec far_span;
    f32 ratio;
    f32 mag;
    s32 i;
    s32 j;
    s32 n;
    s32 done;
    s32 fin;

    gfx_get_ot();
    fin = 0;
    if (w->nbpos == 0) {
        w->nbpos = 1;
    }
    fx_grid2_motes_place(ctl, w, &sc);
    fx_grid2_place(ctl, w, &sc);
    fx_sprites64_draw_r2((FxWaveHost230*)ctl, (struct FxSprites64DrawR2Work*)w, (struct FxSprites64DrawR2Scratch*)&sc);
    for (n = 0; n < ctl->nb; n++) {
        w->cur = n;
        fx_grid2_draw(ctl, w, &sc);
    }
    done = 0;
    for (n = 0; n < 192; n++) {
        if (FX_STAGE_END <= w->stage && w->prog[n] < 0) {
            w->prog[n] = 0x4000;
        } else {
            w->prog[n] += w->rate_a;
        }
        if (w->prog[n] > 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog[n] -= 0x4000;
            } else {
                done++;
                w->prog[n] = 0x4000;
            }
            w->start[n] = w->bpos[FX_MOD(n, w->nbpos)];
            far = w->far_pos;
            base = w->bpos[FX_MOD(n, w->nbpos)];
            PSVECSubtract(&base, &far, &far_span);
            mag = PSVECMag(&far_span);
            PSVECSubtract(&ctl->p20, &w->bpos[FX_MOD(n, w->nbpos)], &end_span);
            ratio = PSVECMag(&end_span) / mag;
            w->end[n].x = far_span.x * ratio;
            w->end[n].y = end_span.y;
            w->end[n].z = far_span.z * ratio;
            PSVECAdd(&w->start[n], &w->end[n], &w->end[n]);
        }
    }
    if (done >= 192) {
        fin = 1;
    }
    if (w->sub >= 1) {
        done = 0;
        for (i = 0; i < 24; i++) {
            w->row_prog[i] += w->row_rate;
            if (w->row_prog[i] > 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->row_prog[i] -= 0x4000;
                } else {
                    w->row_prog[i] = 0x4000;
                    done++;
                }
            }
        }
        if (done >= 24) {
            fin++;
        }
        done = 0;
        for (i = 0; i < 24; i++) {
            for (j = 0; j < 16; j++) {
                w->prog_b[i][j] += w->grid_rate;
                if (w->prog_b[i][j] > 0x4000) {
                    if (fin < 2) {
                        w->prog_b[i][j] -= 0x4000;
                    } else {
                        w->prog_b[i][j] = 0x4000;
                        done++;
                    }
                    w->prog_a[i][j] = w->row_prog[i];
                }
            }
        }
        if (done >= 384) {
            fin++;
        }
    }
    w->frame++;
    if (w->sub >= 1) {
        ctl->running = 1;
    }
    if (w->frame >= 200) {
        w->stage = FX_STAGE_END;
    }
    if (fin == 3) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}
