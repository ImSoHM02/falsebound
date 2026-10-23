/*
 * One frame of the 192-spark grid effect (b015, z039): places the sparks (fx_gi24_place) and the grid, draws the
 * sparks and the grid, then advances the progress of everything. A spark that passes the end (0x4000) restarts
 * at the next path point (flying along the line from path[2], scaled to reach the target) while the effect runs
 * (stage below 0xFFFF) and otherwise stops there and counts as done; the grid's 24 rows and 384 points do the
 * same once k54 is set. The effect ends (stage 0x10000) when the sparks, the rows and the points are all done, and
 * the fade-out starts after 200 frames.
 */
static void fx_gi24_update(FxWaveCtl* ctl, s32 unused, FxGi24Work* w)
{
    FxGi24Scratch sc;
    Vec e;
    Vec b;
    Vec a;
    Vec d;
    f32 t;
    f32 mag;
    s32 i;
    s32 j;
    s32 n;
    s32 done;
    s32 fin;

    fn_800A1998();
    fin = 0;
    if (w->npts == 0) {
        w->npts = 1;
    }
    fx_gi24_place(ctl, w, &sc);
    fx_grid24_place_r1((FxGridTop*)ctl, (struct FxGridWork_fxgrid24placer1*)w, (struct FxGridScratch_fxgrid24placer1*)&sc);
    fx_sprites64_draw_r1((FxWaveHost230*)ctl, (struct FxSprites64Work_fxsprites64drawr1*)w, (struct FxSprites64Scratch_fxsprites64drawr1*)&sc);
    fx_grid24_draw_r1((FxOrbView*)ctl, (struct FxGridWork_fxgrid24drawr1*)w, (struct FxGridScratch_fxgrid24drawr1*)&sc);
    done = 0;
    for (n = 0; n < 192; n++) {
        if (0xFFFF <= w->stage && w->prog[n] < 0) {
            w->prog[n] = 0x4000;
        } else {
            w->prog[n] += w->rate;
        }
        if (w->prog[n] > 0x4000) {
            if (w->stage < 0xFFFF) {
                w->prog[n] -= 0x4000;
            } else {
                done++;
                w->prog[n] = 0x4000;
            }
            w->start[n] = w->path[FX_MOD(n, w->npts)];
            b = w->path[2];
            a = w->path[FX_MOD(n, w->npts)];
            PSVECSubtract(&a, &b, &d);
            mag = PSVECMag(&d);
            PSVECSubtract(&ctl->dst, &w->path[FX_MOD(n, w->npts)], &e);
            t = PSVECMag(&e) / mag;
            w->end[n].x = d.x * t;
            w->end[n].y = e.y;
            w->end[n].z = d.z * t;
            PSVECAdd(&w->start[n], &w->end[n], &w->end[n]);
        }
    }
    if (done >= 192) {
        fin = 1;
    }
    if (w->k54 >= 1) {
        n = 0;
        for (i = 0; i < 24; i++) {
            w->row_prog[i] += w->row_rate;
            if (w->row_prog[i] > 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->row_prog[i] -= 0x4000;
                } else {
                    w->row_prog[i] = 0x4000;
                    n++;
                }
            }
        }
        if (n >= 24) {
            fin++;
        }
        n = 0;
        for (i = 0; i < 24; i++) {
            for (j = 0; j < 16; j++) {
                w->prog_b[i][j] += w->grid_rate;
                if (w->prog_b[i][j] > 0x4000) {
                    if (fin < 2) {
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
            fin++;
        }
    }
    w->frame++;
    if (w->k54 >= 1) {
        ctl->running = 1;
    }
    if (w->frame >= 200) {
        w->stage = 0xFFFF;
    }
    if (fin == 3) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}
