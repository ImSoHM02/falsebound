/*
 * One frame of a path stream of the second kind (z037). The end of the path moves along the corners of the path (bpos) by `t` / 0x4000 of
 * the current segment (once `moving` is set; nseg counts the segments that rings B and C already cover); the three
 * rings are placed into the scratch (ring A: fx_path2_place_a, rings B and C: fx_path2_place_bc) and drawn, then
 * every sprite's progress advances by its ring's rate. While the effect runs (stage below 0xFFFE/0xFFFF) a sprite
 * that arrives at 0x4000 starts again; afterwards it stays at the end and is counted, and the counts decide when
 * ring A (128 sprites), ring B (18 per segment) and ring C (108 per segment) are over (sub 2, 3 and stage 0x10000).
 */
static void fx_path2_update(FxOrb64Ctl* ctl, s32 cmd, FxPath2Work* w)
{
    FxPath2Scratch sc;
    Vec d;
    Vec* p;
    s32 a;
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
    w->v7c = ctl->src;
    if (t < 0) {
        t = 0;
    } else if (t > 0x4000) {
        t = 0x4000;
    }
    if (ctl->nb <= 1) {
        w->cur = w->bpos[0];
        w->nseg = 1;
    } else {
        p = &w->bpos[seg];
        PSVECSubtract(&w->bpos[seg + 1], p, &d);
        w->cur.x = d.x * (f32)t / 16384.0f;
        w->cur.y = d.y * (f32)t / 16384.0f;
        w->cur.z = d.z * (f32)t / 16384.0f;
        PSVECAdd(p, &w->cur, &w->cur);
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
        if (w->moving <= 1) {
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
    fx_path2_place_a(ctl, w, &sc);
    fx_path2_place_bc(ctl, w, &sc);
    fx_path2_draw_a(ctl, w, &sc);
    fx_path2_draw_bc(ctl, w, &sc);
    done = 0;
    for (i = 0; i < 128; i++) {
        if (0xFFFE <= w->stage && w->prog_a[i] < 0) {
            w->prog_a[i] = 0x4000;
        } else {
            w->prog_a[i] += w->rate_a;
        }
        if (w->prog_a[i] >= 0x4000) {
            if (w->stage < 0xFFFE) {
                w->prog_a[i] -= 0x4400;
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
            for (k = 0; k < 18; k++) {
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
        if (ctl->nb * 0x12 <= done) {
            fin++;
            w->sub = 3;
        }
        a = 0;
        if (w->sub < 3) {
            ctl->running = 1;
        }
        for (j = 0; j < w->nseg; j++) {
            for (i = 0; i < 18; i++) {
                for (k = 0; k < 6; k++) {
                    w->prog_c[j][i][k] += w->rate_c;
                    if (w->prog_c[j][i][k] >= 0x4000) {
                        if (fin < 2) {
                            w->prog_c[j][i][k] -= 0x4000;
                            w->live_c[j][i][k] = 0;
                        } else {
                            w->prog_c[j][i][k] = 0x4000;
                            a++;
                        }
                    }
                }
            }
        }
        if (ctl->nb * 0x6C <= a) {
            fin++;
        }
    }
    w->frame++;
    if (fin == 3) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}
