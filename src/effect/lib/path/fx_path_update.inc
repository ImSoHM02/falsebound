/*
 * One frame of a path stream. The end of the path moves along the corners of the path (bpos) by `t` / 0x4000 of
 * the current segment (once `moving` is set; nseg counts the segments that rings B and C already cover); the three
 * rings are placed into the scratch (ring A: fx_motes128f_place_n1, rings B and C: fx_path_place_bc) and drawn, then
 * every sprite's progress advances by its ring's rate. While the effect runs (stage below 0xFFFE/0xFFFF) a sprite
 * that arrives at 0x4000 starts again; afterwards it stays at the end and is counted, and the counts decide when
 * ring A (128 sprites), ring B (24 per segment) and ring C (240 per segment) are over (sub 2, 3 and stage 0x10000).
 */
static void fx_path_update(FxOrb64Ctl* ctl, s32 cmd, FxPathWork* w)
{
    FxPathScratch sc;
    Vec d;
    Vec* p;
    s32 m;
    s32 i;
    s32 j;
    s32 k;
    s32 t;
    s32 seg;
    s32 fin;
    s32 done;

    fn_800A1998();
    t = w->t;
    fin = 0;
    seg = w->seg;
    w->v78 = ctl->src;
    if (t < 0) {
        t = 0;
    } else if (t > 0x4000) {
        t = 0x4000;
    }
    if (ctl->nb <= 1) {
        w->cur = w->bpos[0];
        w->nseg = 1;
    } else {
        PSVECSubtract(&w->bpos[seg + 1], &w->bpos[seg], &d);
        w->cur.x = d.x * (f32)t / 16384.0f;
        w->cur.y = d.y * (f32)t / 16384.0f;
        w->cur.z = d.z * (f32)t / 16384.0f;
        PSVECAdd(&w->bpos[seg], &w->cur, &w->cur);
        if (w->moving != 0) {
            w->t += w->rate;
        }
        if (w->t >= 0x4000) {
            if (w->seg < ctl->nb - 2) {
                w->t -= 0x4000;
                w->seg++;
            } else {
                w->t = 0x4000;
            }
        }
        if (w->moving == 0) {
            w->nseg = 1;
        } else {
            w->tail_t += w->rate;
            if (w->tail_t >= 0x4000) {
                if (w->nseg < ctl->nb) {
                    w->tail_t -= 0x4000;
                    w->nseg++;
                } else {
                    w->tail_t = 0x4000;
                }
            }
        }
    }
    fx_motes128f_place_n1(ctl, w, &sc);
    fx_path_place_bc(ctl, w, &sc);
    fx_path_draw_a(ctl, w, &sc);
    fx_path_draw_bc(ctl, w, &sc);
    done = 0;
    for (i = 0; i < 128; i++) {
        if (0xFFFE <= w->stage && w->prog_a[i] < 0) {
            w->prog_a[i] = 0x4000;
        } else {
            w->prog_a[i] += w->rate_a;
        }
        if (w->prog_a[i] >= 0x4000) {
            if (w->stage < 0xFFFE) {
                w->prog_a[i] -= 0x4000;
                w->live_a[i] = 0;
            } else {
                done++;
                w->prog_a[i] = 0x4000;
            }
        }
    }
    if (w->prog_a[0] > 0x3000 && w->sub == 0) {
        w->sub = 1;
    }
    if (done >= 0x80) {
        fin = 1;
        w->sub = 2;
    }
    if (w->sub >= 1) {
        done = 0;
        for (j = 0; j < w->nseg; j++) {
            for (k = 0; k < 24; k++) {
                w->prog_b[j][k] += w->rate_b;
                if (w->prog_b[j][k] >= 0x4000) {
                    if (w->stage < 0xFFFF) {
                        w->prog_b[j][k] -= 0x4000;
                    } else {
                        w->prog_b[j][k] = 0x4000;
                        done++;
                    }
                }
            }
        }
        if (ctl->nb * 0x18 <= done) {
            fin++;
            w->sub = 3;
        }
        done = 0;
        if (w->sub < 3) {
            ctl->running = 1;
        }
        for (j = 0; j < w->nseg; j++) {
            for (k = 0; k < 24; k++) {
                for (m = 0; m < 10; m++) {
                    w->prog_c[j][k][m] += w->rate_c;
                    if (w->prog_c[j][k][m] >= 0x4000) {
                        if (fin < 2) {
                            w->prog_c[j][k][m] -= 0x4000;
                            w->live_c[j][k][m] = 0;
                        } else {
                            w->prog_c[j][k][m] = 0x4000;
                            done++;
                        }
                    }
                }
            }
        }
        if (ctl->nb * 0xF0 <= done) {
            fin++;
        }
    }
    w->frame++;
    if (fin == 3) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}
