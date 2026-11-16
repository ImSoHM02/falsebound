/*
 * One frame of z151's surge (fn_33_E30; fx_surge_step with a walking target point and 16 bursts). The burst target
 * walks along the path of the second mask's attachment points: with one point it stays there; otherwise it sits
 * walk / 16384 of the way along the current segment, and once the module sets `moving` the walk advances by walk_rate
 * a frame, moving to the next segment at 0x4000 until the last one (a second counter, seg_n, counts the points
 * reached at the same rate). Then the streak, pulses, sparks and bursts are placed and drawn, the light alternates
 * between the walker (odd frames) and the source, and the sparks and bursts advance as in fx_surge_step (bursts restart
 * at the walker until stage 0xFFFE; the effect ends when all sparks and all 16 x 112 burst elements are done).
 */
static void fx_surge16_step(FxOrb64Ctl* ctl, s32 unused, FxSurge16Work* w)
{
    FxSurge16Scratch sc;
    Vec seg_dir;
    s32 fin = 0;
    s32 done = 0;
    s32 p = w->walk;
    s32 seg = w->seg;
    s32 i;
    u32 j;
    s32 k;

    w->src = ctl->src;
    w->dst = ctl->p20;
    w->src2 = ctl->src;
    if (p < 0) {
        p = 0;
    } else if (p > 0x4000) {
        p = 0x4000;
    }
    if (ctl->nb <= 1) {
        w->dst = w->path[0];
        w->seg_n = 1;
    } else {
        PSVECSubtract(&w->path[seg + 1], &w->path[seg], &seg_dir);
        w->dst.x = (seg_dir.x * (f32)p) / 16384.0f;
        w->dst.y = (seg_dir.y * (f32)p) / 16384.0f;
        w->dst.z = (seg_dir.z * (f32)p) / 16384.0f;
        PSVECAdd(&w->path[seg], &w->dst, &w->dst);
        if (w->moving != 0) {
            w->walk += w->walk_rate;
        }
        if (w->walk >= 0x4000) {
            if (w->seg < ctl->nb - 2) {
                w->walk -= 0x4000;
                w->seg++;
            } else {
                w->walk = 0x4000;
            }
        }
        if (w->moving == 0) {
            w->seg_n = 1;
        } else {
            w->seg_prog += w->walk_rate;
            if (w->seg_prog >= 0x4000) {
                if (w->seg_n < ctl->nb) {
                    w->seg_prog -= 0x4000;
                    w->seg_n++;
                } else {
                    w->seg_prog = 0x4000;
                }
            }
        }
    }
    if (w->stage < FX_STAGE_CLOSE) {
        fx_streak1_place_r1(ctl, (struct FxStreak1PlaceR1Work*)w, (struct FxStreak1PlaceR1Scratch*)&sc);
    }
    fx_pulses4_step_r1(ctl, (struct FxPulses4StepR1Work*)w, &sc);
    fx_surge_sparks_place_r1((FxWaveCtl*)ctl, (struct FxSurgeSparksPlaceR1Work*)w, (FxSurgeScratch*)&sc);
    fx_surge16_bursts_place((FxWaveCtl*)ctl, w, &sc);
    if (w->stage < FX_STAGE_CLOSE) {
        fx_surge_streak_draw_r1((FxWaveHost230*)ctl, (struct FxSurgeStreakDrawR1Work*)w, (FxSurgeScratch*)&sc);
    }
    fx_surge_pulses_draw_r1((FxWaveHost230*)ctl, (struct FxSurgePulsesDrawR1Work*)w, (FxSurgeScratch*)&sc);
    fx_surge16_sparks_draw((FxWaveHost230*)ctl, w, &sc);
    fx_surge16_bursts_draw((FxWaveHost230*)ctl, w, &sc);
    if (w->stage < FX_STAGE_DONE) {
        HSD_LightPointDesc desc = { 0.99f, 3.5f, 2 };
        GXColor col;

        if (w->frame % 2 != 0) {
            w->light_pos = w->dst;
        } else {
            w->light_pos = w->src2;
        }
        if (w->light_state == 1) {
            if (w->light_lv <= 0x4000) {
                w->light_lv += 0x4000;
                if (w->light_lv >= 0x4000) {
                    w->light_lv = 0x4000;
                }
            }
        } else if (w->light_state == 2) {
            if (w->light_lv >= 0) {
                w->light_lv -= 0x4000;
                if (w->light_lv <= 0) {
                    w->light_lv = 0;
                    w->light_state = 0;
                }
            }
        }
        col.r = (w->lcol[0] * w->light_lv) / 16384;
        col.g = (w->lcol[1] * w->light_lv) / 16384;
        col.b = (w->lcol[2] * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    for (i = 0; i < 128; i++) {
        if (FX_STAGE_END <= w->stage && w->prog[i] < 0) {
            w->prog[i] = 0x4000;
        } else if (w->kind[i] == 0) {
            w->prog[i] += w->rate_f * w->frame + w->rate;
        } else {
            w->prog[i] += w->rate;
        }
        if (w->prog[i] >= 0x4000) {
            if (w->stage < FX_STAGE_CLOSE) {
                w->prog[i] -= 0x4000;
                w->start[i] = w->src;
            } else if (w->stage < FX_STAGE_END) {
                w->prog[i] -= 0x4000;
                w->start[i] = w->src;
                w->kind[i] = 1;
            } else {
                fin++;
                w->prog[i] = 0x4000;
            }
        }
    }
    if (fin == 0x80) {
        done = 1;
    }
    i = 0;
    if (w->pflag != 0) {
        ctl->running = 1;
        for (k = 0; k < 16; k++) {
            for (j = 0; j < 16; j++) {
                w->rprog[k][j] += w->rrate;
            }
            for (j = 0; j < 96; j++) {
                w->gprog[k][j] += w->grate;
            }
            if (w->stage < FX_STAGE_CLOSE) {
                w->light_state = 1;
                if (w->rprog[k][15] >= 0x4000) {
                    for (j = 0; j < 16; j++) {
                        w->rprog[k][j] = (s32)(j * -0x1000) / 16;
                    }
                    for (j = 0; j < 96; j++) {
                        w->gprog[k][j] = (s32)(j * -0x1000) / 96;
                    }
                    w->ctr[k] = w->dst;
                    w->seed[k] += 0x7576;
                }
            } else {
                w->light_state = 2;
                for (j = 0; j < 16; j++) {
                    if (w->rprog[k][j] >= 0x4000) {
                        w->rprog[k][j] = 0x4000;
                        i++;
                    }
                }
                for (j = 0; j < 96; j++) {
                    if (w->gprog[k][j] >= 0x4000) {
                        w->gprog[k][j] = 0x4000;
                        i++;
                    }
                }
            }
        }
        if (i == 0x700) {
            done++;
            ctl->running = 0;
        }
    }
    w->frame++;
    if (done == 2) {
        w->stage = FX_STAGE_DONE;
    }
}
