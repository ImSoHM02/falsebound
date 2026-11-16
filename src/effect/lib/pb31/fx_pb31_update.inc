/*
 * One frame of b031's stream (fx_path3_update without the path): the host's two points are copied into the work area,
 * the rings are placed into the scratch (ring A: fx_motes128f_place, rings B, C and D: fx_pb31_place_bc) and drawn,
 * then every sprite's progress advances by its ring's rate. While the effect runs (stage below 0xFFFE/0xFFFF) a sprite
 * that arrives at 0x4000 starts again. Afterwards it stays at the end and is counted, and the counts decide when ring A
 * (128 motes), ring B (20 sprites) and ring C (160 sprites) are over (sub 2, 3 and stage 0x10000).
 */
static void fx_pb31_update(FxOrb64Ctl* ctl, s32 cmd, FxPb31Work* w)
{
    FxPb31Scratch sc;
    s32 i;
    s32 k;
    s32 q;
    s32 fin;
    s32 done;

    gfx_get_ot();
    fin = 0;
    w->src = ctl->src;
    w->dst = ctl->p20;
    fx_motes128f_place(ctl, (struct FxMotes128fWork*)w, (struct FxMotes128fScratch*)&sc);
    fx_pb31_place_bc(ctl, w, &sc);
    fx_pb31_draw_a(ctl, w, &sc);
    fx_pb31_draw_bc(ctl, w, &sc);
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
        fin = 1;
        w->sub = 2;
    }
    if (w->sub >= 1) {
        done = 0;
        for (k = 0; k < 20; k++) {
            w->prog_b[k] += w->rate_b;
            if (w->prog_b[k] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog_b[k] -= 0x4000;
                } else {
                    w->prog_b[k] = 0x4000;
                    done++;
                }
            }
        }
        if (done >= 20) {
            fin++;
            w->sub = 3;
        }
        done = 0;
        if (w->sub < 3) {
            ctl->running = 1;
        }
        for (i = 0; i < 20; i++) {
            for (q = 0; q < 8; q++) {
                w->prog_c[i][q] += w->rate_c;
                if (w->prog_c[i][q] >= 0x4000) {
                    if (fin < 2) {
                        w->prog_c[i][q] -= 0x4000;
                        w->live_c[i][q] = 0;
                    } else {
                        w->prog_c[i][q] = 0x4000;
                        done++;
                    }
                }
            }
        }
        if (done >= 0xA0) {
            fin++;
        }
    }
    w->frame++;
    if (fin == 3) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}
