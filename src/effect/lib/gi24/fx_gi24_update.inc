/*
 * One frame of the 192-spark grid effect (b015, z039): places the sparks (fx_gi24_place) and the grid, draws the
 * sparks and the grid, then advances the progress of everything. A spark that passes the end (0x4000) restarts
 * at the next path point (flying along the line from path[2], scaled to reach the target) while the effect runs
 * (stage below 0xFFFF) and otherwise stops there and counts as done. The grid's 24 rows and 384 points do the
 * same once grid_on is set. The effect ends (stage 0x10000) when the sparks, the rows and the points are all done, and
 * the fade-out starts after 200 frames.
 */
static void fx_gi24_update(FxWaveCtl* ctl, s32 unused, FxGi24Work* w)
{
    FxGi24Scratch sc;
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
    if (w->npts == 0) {
        w->npts = 1;
    }
    fx_gi24_place(ctl, w, &sc);
    fx_grid24_place_r1((FxGridTop*)ctl, (struct FxGrid24PlaceR1Work*)w, (struct FxGrid24PlaceR1Scratch*)&sc);
    fx_sprites64_draw_r1((FxWaveHost230*)ctl, (struct FxSprites64DrawR1Work*)w, (struct FxSprites64DrawR1Scratch*)&sc);
    fx_grid24_draw_r1((FxOrbView*)ctl, (struct FxGrid24DrawR1Work*)w, (struct FxGrid24DrawR1Scratch*)&sc);
    done = 0;
    for (n = 0; n < 192; n++) {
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
            far = w->path[2];
            base = w->path[FX_MOD(n, w->npts)];
            PSVECSubtract(&base, &far, &far_span);
            mag = PSVECMag(&far_span);
            PSVECSubtract(&ctl->dst, &w->path[FX_MOD(n, w->npts)], &end_span);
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
    if (w->grid_on >= 1) {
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
