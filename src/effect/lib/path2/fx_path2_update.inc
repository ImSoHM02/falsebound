/*
 * One frame of a path stream of the second kind (z037). The end of the path moves along the corners of the path (bpos) by `seg_t` / 0x4000 of
 * the current segment (once `moving` is set; nseg counts the segments that rings B and C already cover); the three
 * rings are placed into the scratch (ring A: fx_path2_place_a, rings B and C: fx_path2_place_bc) and drawn, then
 * every sprite's progress advances by its ring's rate. While the effect runs (stage below 0xFFFE/0xFFFF) a sprite
 * that arrives at 0x4000 starts again; afterwards it stays at the end and is counted, and the counts decide when
 * ring A (128 sprites), ring B (18 per segment) and ring C (108 per segment) are over (sub 2, 3 and stage 0x10000).
 */
static void fx_path2_update(FxOrb64Ctl* ctl, s32 cmd, FxPath2Work* w)
{
    FxPath2Scratch sc;
    Vec seg_dir;
    s32 i;
    s32 j;
    s32 k;
    s32 q;
    s32 seg_t;
    s32 seg;
    s32 finished;
    s32 done;

    gfx_get_ot();
    seg_t = w->t;
    finished = 0;
    seg = w->seg;
    w->path_start = ctl->src;
    if (seg_t < 0) {
        seg_t = 0;
    } else if (seg_t > 0x4000) {
        seg_t = 0x4000;
    }
    if (ctl->nb <= 1) {
        w->cur = w->bpos[0];
        w->nseg = 1;
    } else {
        PSVECSubtract(&w->bpos[seg + 1], &w->bpos[seg], &seg_dir);
        w->cur.x = seg_dir.x * (f32)seg_t / 16384.0f;
        w->cur.y = seg_dir.y * (f32)seg_t / 16384.0f;
        w->cur.z = seg_dir.z * (f32)seg_t / 16384.0f;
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
        if (FX_STAGE_CLOSE <= w->stage && w->prog_a[i] < 0) {
            w->prog_a[i] = 0x4000;
        } else {
            w->prog_a[i] += w->rate_a;
        }
        if (w->prog_a[i] >= 0x4000) {
            if (w->stage < FX_STAGE_CLOSE) {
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
        finished = 1;
        w->sub = 2;
    }
    if (w->sub >= 1) {
        done = 0;
        for (j = 0; j < w->nseg; j++) {
            for (k = 0; k < 18; k++) {
                w->prog_b[j][k] += w->rate_b;
                if (w->prog_b[j][k] >= 0x4000) {
                    if (w->stage < FX_STAGE_END) {
                        w->prog_b[j][k] -= 0x4000;
                    } else {
                        w->prog_b[j][k] = 0x4000;
                        done++;
                    }
                }
            }
        }
        if (ctl->nb * 0x12 <= done) {
            finished++;
            w->sub = 3;
        }
        done = 0;
        if (w->sub < 3) {
            ctl->running = 1;
        }
        for (j = 0; j < w->nseg; j++) {
            for (k = 0; k < 18; k++) {
                for (q = 0; q < 6; q++) {
                    w->prog_c[j][k][q] += w->rate_c;
                    if (w->prog_c[j][k][q] >= 0x4000) {
                        if (finished < 2) {
                            w->prog_c[j][k][q] -= 0x4000;
                            w->live_c[j][k][q] = 0;
                        } else {
                            w->prog_c[j][k][q] = 0x4000;
                            done++;
                        }
                    }
                }
            }
        }
        if (ctl->nb * 0x6C <= done) {
            finished++;
        }
    }
    w->frame++;
    if (finished == 3) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}
