/*
 * One frame of the double path (z111). The two stream ends move along the corners of the path (bpos) by their
 * t / 0x4000 of the current segment (once `moving` is set; nseg counts the segments the stream covers); ring A (256
 * motes along the first stream), ring B (128 motes) and ring C (256 sparks) are placed into the scratch and drawn, then
 * every counter advances by its ring's rate. While the effect runs (stage below 0xFFFF) a counter that arrives at
 * 0x4000 starts again (a ring A mote at the controller's start point, ring B and C at the second stream's end);
 * afterwards it stays at the end and is counted, and the counts decide when the rings are over (stage 0x10000).
 */
static void fx_dpath_step(FxOrb64Ctl* ctl, s32 cmd, FxDPathWork* w)
{
    FxDPathScratch sc;
    Vec d;
    Vec* p;
    s32 i;
    s32 fin;
    s32 sw;
    s32 done;
    s32 ta;
    s32 sa;
    s32 sb;
    s32 tb;

    fn_800A1998();
    ta = w->t_a;
    fin = 0;
    sa = w->seg_a;
    sw = 0;
    sb = w->seg_b;
    tb = w->t_b;
    w->v78 = ctl->src;
    if (ta < 0) {
        ta = 0;
    } else if (ta > 0x4000) {
        ta = 0x4000;
    }
    if (tb < 0) {
        tb = 0;
    } else if (tb > 0x4000) {
        tb = 0x4000;
    }
    if (ctl->nb <= 1) {
        w->cur_a = w->bpos[0];
        w->nseg_a = 1;
        w->cur_b = w->bpos[0];
        w->nseg_b = 1;
    } else {
        PSVECSubtract(&w->bpos[sa + 1], &w->bpos[sa], &d);
        p = &w->bpos[sa];
        w->cur_a.x = d.x * (f32)ta / 16384.0f;
        w->cur_a.y = d.y * (f32)ta / 16384.0f;
        w->cur_a.z = d.z * (f32)ta / 16384.0f;
        PSVECAdd(p, &w->cur_a, &w->cur_a);
        if (w->moving_a != 0) {
            w->t_a += w->rate_pa;
        }
        if (w->t_a >= 0x4000) {
            if (w->seg_a < ctl->nb - 2) {
                w->t_a -= 0x4000;
                w->seg_a++;
            } else {
                w->t_a = 0x4000;
            }
        }
        if (w->moving_a == 0) {
            w->nseg_a = 1;
        } else {
            w->tail_a += w->rate_pa;
            if (w->tail_a >= 0x4000) {
                if (w->nseg_a < ctl->nb) {
                    w->tail_a -= 0x4000;
                    w->nseg_a++;
                } else {
                    w->tail_a = 0x4000;
                }
            }
        }
        PSVECSubtract(&w->bpos[sb + 1], &w->bpos[sb], &d);
        p = &w->bpos[sb];
        w->cur_b.x = d.x * (f32)tb / 16384.0f;
        w->cur_b.y = d.y * (f32)tb / 16384.0f;
        w->cur_b.z = d.z * (f32)tb / 16384.0f;
        PSVECAdd(p, &w->cur_b, &w->cur_b);
        if (w->moving_b != 0) {
            w->t_b += w->rate_pb;
        }
        if (w->t_b >= 0x4000) {
            if (w->seg_b < ctl->nb - 2) {
                w->t_b -= 0x4000;
                w->seg_b++;
            } else {
                w->t_b = 0x4000;
            }
        }
        if (w->moving_b == 0) {
            w->nseg_b = 1;
        } else {
            w->tail_b += w->rate_pb;
            if (w->tail_b >= 0x4000) {
                if (w->nseg_b < ctl->nb) {
                    w->tail_b -= 0x4000;
                    w->nseg_b++;
                } else {
                    w->tail_b = 0x4000;
                }
            }
        }
    }
    fx_dpath_place_a(ctl, w, &sc);
    fx_motes128d_place_r1(ctl, (struct FxMotes128dWork_fxmotes128dplacer1*)w, (struct FxMotes128dScratch_fxmotes128dplacer1*)&sc);
    fx_dpath_swarm_place(ctl, w, &sc);
    fx_dpath_draw_a(ctl, w, &sc);
    fx_orbs256_draw_n4((FxOrbView*)ctl, (struct FxOrbs256Work_fxorbs256drawn4*)w, (struct FxOrbs256Scratch_fxorbs256drawn4*)&sc);
    fx_orbs_draw_a_r2((FxOrbView*)ctl, (struct FxOrbWorkA_fxorbsdrawar2*)w, (struct FxOrbScratchA_fxorbsdrawar2*)&sc);
    done = 0;
    for (i = 0; i < 256; i++) {
        if (0xFFFF <= w->stage && w->prog[i] < 0) {
            w->prog[i] = 0x4000;
        } else {
            w->prog[i] += w->rate;
        }
        if (w->prog[i] >= 0x4000) {
            if (w->stage < 0xFFFF) {
                w->prog[i] -= 0x4000;
            } else {
                done++;
                w->prog[i] = 0x4000;
            }
            w->start[i] = ctl->src;
            w->end[i] = w->cur_a;
        }
    }
    if (done >= 0x100) {
        fin = 1;
        sw = 1;
    }
    done = 0;
    if (w->stage >= 1) {
        for (i = 0; i < 128; i++) {
            if (sw != 0 && w->prog_b[i] < 0) {
                w->prog_b[i] = 0x4000;
            } else {
                w->prog_b[i] += w->rate_b + w->step_b * w->frame;
            }
            if (w->prog_b[i] >= 0x4000) {
                if (sw == 0) {
                    w->prog_b[i] -= 0x4000;
                    w->org_b[i] = w->cur_b;
                    w->live_b[i] = w->live_b[i] + 1;
                } else {
                    done++;
                    w->prog_b[i] = 0x4000;
                }
            }
        }
        if (done == 0x80) {
            fin++;
        }
        done = 0;
        for (i = 0; i < 256; i++) {
            if (sw != 0 && w->prog_c[i] < 0) {
                w->prog_c[i] = 0x4000;
            } else {
                w->prog_c[i] += w->rate_c + w->step_c * w->frame;
            }
            if (w->prog_c[i] >= 0x4000) {
                if (sw == 0) {
                    w->prog_c[i] -= 0x4000;
                    w->org_c[i] = w->cur_b;
                    w->live_c[i] = w->live_c[i] + 1;
                } else {
                    done++;
                    w->prog_c[i] = 0x4000;
                }
            }
        }
        if (done == 0x100) {
            fin++;
        }
    }
    w->frame++;
    if (w->stage >= 1 && sw == 0) {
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
