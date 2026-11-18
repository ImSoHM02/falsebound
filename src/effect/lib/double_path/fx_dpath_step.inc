/*
 * One frame of the double path (z111). The two stream ends move along the corners of the path (bpos) by their
 * t / 0x4000 of the current segment (once `moving` is set; nseg counts the segments the stream covers). Ring A (256
 * motes along the first stream), ring B (128 motes) and ring C (256 sparks) are placed into the scratch and drawn, then
 * every counter advances by its ring's rate. While the effect runs (stage below 0xFFFF) a counter that arrives at
 * 0x4000 starts again (a ring A mote at the controller's start point, ring B and C at the second stream's end);
 * afterwards it stays at the end and is counted, and the counts decide when the rings are over (stage 0x10000).
 */
static void fx_dpath_step(FxOrb64Ctl* ctl, s32 cmd, FxDPathWork* w)
{
    FxDPathScratch sc;
    Vec seg_dir;
    Vec* p;
    s32 i;
    s32 fin;
    s32 stopping;
    s32 done;
    s32 seg_ta;
    s32 seg_ia;
    s32 seg_ib;
    s32 seg_tb;

    gfx_get_ot();
    seg_ta = w->t_a;
    fin = 0;
    seg_ia = w->seg_a;
    stopping = 0;
    seg_ib = w->seg_b;
    seg_tb = w->t_b;
    w->origin = ctl->src;
    if (seg_ta < 0) {
        seg_ta = 0;
    } else if (seg_ta > 0x4000) {
        seg_ta = 0x4000;
    }
    if (seg_tb < 0) {
        seg_tb = 0;
    } else if (seg_tb > 0x4000) {
        seg_tb = 0x4000;
    }
    if (ctl->nb <= 1) {
        w->cur_a = w->bpos[0];
        w->nseg_a = 1;
        w->cur_b = w->bpos[0];
        w->nseg_b = 1;
    } else {
        PSVECSubtract(&w->bpos[seg_ia + 1], &w->bpos[seg_ia], &seg_dir);
        p = &w->bpos[seg_ia];
        w->cur_a.x = seg_dir.x * (f32)seg_ta / 16384.0f;
        w->cur_a.y = seg_dir.y * (f32)seg_ta / 16384.0f;
        w->cur_a.z = seg_dir.z * (f32)seg_ta / 16384.0f;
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
        PSVECSubtract(&w->bpos[seg_ib + 1], &w->bpos[seg_ib], &seg_dir);
        p = &w->bpos[seg_ib];
        w->cur_b.x = seg_dir.x * (f32)seg_tb / 16384.0f;
        w->cur_b.y = seg_dir.y * (f32)seg_tb / 16384.0f;
        w->cur_b.z = seg_dir.z * (f32)seg_tb / 16384.0f;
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
    fx_motes128d_place_r1(ctl, (struct FxMotes128dPlaceR1Work*)w, (struct FxMotes128dPlaceR1Scratch*)&sc);
    fx_dpath_swarm_place(ctl, w, &sc);
    fx_dpath_draw_a(ctl, w, &sc);
    fx_orbs256_draw_n4((FxOrbView*)ctl, (struct FxOrbs256DrawN4Work*)w, (struct FxOrbs256DrawN4Scratch*)&sc);
    fx_orbs_draw_a_r2((FxOrbView*)ctl, (struct FxOrbsDrawAR2Work*)w, (struct FxOrbsDrawAR2Scratch*)&sc);
    done = 0;
    for (i = 0; i < 256; i++) {
        if (FX_STAGE_END <= w->stage && w->prog[i] < 0) {
            w->prog[i] = 0x4000;
        } else {
            w->prog[i] += w->rate;
        }
        if (w->prog[i] >= 0x4000) {
            if (w->stage < FX_STAGE_END) {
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
        stopping = 1;
    }
    done = 0;
    if (w->stage >= 1) {
        for (i = 0; i < 128; i++) {
            if (stopping != 0 && w->prog_b[i] < 0) {
                w->prog_b[i] = 0x4000;
            } else {
                w->prog_b[i] += w->rate_b + w->step_b * w->frame;
            }
            if (w->prog_b[i] >= 0x4000) {
                if (stopping == 0) {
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
            if (stopping != 0 && w->prog_c[i] < 0) {
                w->prog_c[i] = 0x4000;
            } else {
                w->prog_c[i] += w->rate_c + w->step_c * w->frame;
            }
            if (w->prog_c[i] >= 0x4000) {
                if (stopping == 0) {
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
    if (w->stage >= 1 && stopping == 0) {
        ctl->running = 1;
    }
    if (w->frame >= 0xC8) {
        w->stage = FX_STAGE_END;
    }
    if (fin == 3) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}
