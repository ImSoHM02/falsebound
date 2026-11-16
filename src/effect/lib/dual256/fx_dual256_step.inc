/*
 * One frame of the double 256-mote cloud (the b091 family's cloud twice, z111 and three more modules): places and draws
 * both clouds (fx_motes256_place + fx_swarm256_place, then the two draws) and advances the progress counters. Cloud 1
 * (motes) starts again at one of the nbpos source points (round robin), cloud 2 (swarm) at the effect position, while
 * the stage is below 0xFFFF. Afterwards the counters stay at the end and are counted, and with both clouds done the
 * effect is over (stage 0x10000).
 */
static void fx_dual256_step(FxOrb64Ctl* ctl, s32 cmd, FxDual256Work* w)
{
    u8 sc[0x2A00];
    s32 i;
    s32 done;
    s32 fin;

    fin = 0;
    done = 0;
    w->pos = ctl->src;
    fx_motes256_place(ctl, (struct FxMotes256Work*)w, (struct FxMotes256Scratch*)sc);
    fx_swarm256_place(ctl, (struct FxSwarm256Work*)w, (struct FxSwarm256Scratch*)sc);
    fx_orbs256_draw((FxOrbView*)ctl, (struct FxOrbs256Work*)w, (struct FxOrbs256Scratch*)sc);
    fx_orbs_draw_a_r1((FxOrbView*)ctl, (struct FxOrbsDrawAR1Work*)w, (struct FxOrbsDrawAR1Scratch*)sc);
    for (i = 0; i < 256; i++) {
        if (FX_STAGE_END <= w->stage && w->prog_a[i] < 0) {
            w->prog_a[i] = 0x4000;
        } else {
            w->prog_a[i] += w->rate1 + w->step1 * w->frame;
        }
        if (w->prog_a[i] >= 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog_a[i] -= 0x4000;
                w->start[i] = w->src[FX_MOD(i, w->nbpos)];
                w->live_a[i] = w->live_a[i] + 1;
            } else {
                done++;
                w->prog_a[i] = 0x4000;
            }
        }
    }
    if (done == 0x100) {
        fin = 1;
    }
    done = 0;
    for (i = 0; i < 256; i++) {
        if (FX_STAGE_END <= w->stage && w->prog_b[i] < 0) {
            w->prog_b[i] = 0x4000;
        } else {
            w->prog_b[i] += w->rate2 + w->step2 * w->frame;
        }
        if (w->prog_b[i] > 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog_b[i] -= 0x4000;
                w->org[i] = w->pos;
                w->live_b[i] = w->live_b[i] + 1;
            } else {
                done++;
                w->prog_b[i] = 0x4000;
            }
        }
    }
    if (done == 0x100) {
        fin++;
    }
    w->frame++;
    if (fin == 2) {
        w->stage = FX_STAGE_DONE;
    }
}
