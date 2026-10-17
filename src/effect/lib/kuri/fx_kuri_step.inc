/*
 * One frame of Kuriboh's chain effect (z034, fn_12_1708): fx_chain8_step for FxKuriWork. The end point is the
 * first-frame target point; the chains run from the source to the target points in turn (fx_kuri_chain_place); from
 * stage 5 the spark pairs and motes are placed once and drawn once per target, each target with the effect's
 * matrix moved onto its point (scale 1, no turn) and kept in the work area for the draws. Then the light, the chain
 * growth, the mote grid, the chains (a chain that finishes restarts at the source until stage 0xFFFE) and the
 * finale's two groups of 80; with both groups done the stage is 0x10000.
 */
static void fx_kuri_step(FxSlfCtl* ctl, s32 unused, FxKuriWork* w)
{
    FxKuriScratch sc;
    FxKuriScratch* scp = &sc;
    Vec rot;
    Mtx m4;
    Mtx m3;
    Mtx m1;
    Mtx m2;
    GfxOT* ot;
    s32 i;
    s32 g;
    s32 k;
    s32 fin;
    s32 done;
    s32 fin3;
    u32 u;

    ot = fn_800A1998();
    fin = 0;
    done = 0;
    w->dst = ctl->p20;
    fx_kuri_chain_place(ctl, w, scp);
    fx_grid4x96_place_r2(ctl, (struct FxGrid4Work_fxgrid4x96placer2*)w, (struct FxGrid4Scratch_fxgrid4x96placer2*)scp);
    if (w->stage >= 5) {
        fx_kuri_pairs_place(ctl, w, scp);
        fx_kuri_motes_place(ctl, w, scp);
    }
    fx_chain_draw_r2((FxOrbView*)ctl, (struct FxChainWork_fxchaindrawr2*)w, (struct FxChainScratch_fxchaindrawr2*)&sc);
    fx_grid4x96_draw_r2((FxOrbView*)ctl, (struct FxGrid4Work_fxgrid4x96drawr2*)w, (struct FxGrid4Scratch_fxgrid4x96drawr2*)&sc);
    if (w->stage >= 5) {
        for (i = 0; i < ctl->nb; i++) {
            w->cur = i;
            ctl->rx = 0;
            ctl->ry = 0;
            ctl->rz = 0;
            ctl->pos = w->bpos[i];
            ctl->scale.x = 1.0f;
            ctl->scale.y = 1.0f;
            ctl->scale.z = 1.0f;
            if (ctl->flags & 1) {
                PSMTXCopy(ctl->base, m1);
                if (ctl->flags & 2) {
                    math_mtx_scale_apply(m1, &ctl->scale);
                }
                math_mtx_translate_apply(m1, &ctl->pos);
                PSMTXConcat(ctl->view, m1, ctl->full);
                if (ctl->flags & 4) {
                    MTXRotRad(m2, 'z', 3.1415927f * (f32)ctl->rz / 32768.0f);
                    PSMTXConcat(ctl->full, m2, ctl->full);
                }
            } else {
                PSMTXCopy(ctl->view, m3);
                rot.x = 3.1415927f * (f32)ctl->rx / 32768.0f;
                rot.y = 3.1415927f * (f32)ctl->ry / 32768.0f;
                rot.z = 3.1415927f * (f32)ctl->rz / 32768.0f;
                math_build_srt(m4, &ctl->scale, &rot, &ctl->pos);
                PSMTXConcat(m3, m4, ctl->full);
            }
            ctl->flags = 0;
            PSMTXCopy(ctl->full, w->mtx[i]);
            fx_kuri_pairs_draw(ctl, w, &sc);
            fx_kuri_orbs_draw(ctl, w, &sc);
        }
    }
    if (w->stage < 0x10000) {
        HSD_LightPointDesc desc = { 0.99f, 3.5f, 2 };
        GXColor col;

        w->light_pos = w->dst;
        if (w->light_ph == 1) {
            if (w->light_lv <= 0x4000) {
                w->light_lv += 0x1000;
                if (w->light_lv >= 0x4000) {
                    w->light_lv = 0x4000;
                }
            }
        } else if (w->light_ph == 2) {
            if (w->light_lv >= 0) {
                w->light_lv -= 0x300;
                if (w->light_lv <= 0) {
                    w->light_lv = 0;
                    w->light_ph = 0;
                }
            }
        }
        col.r = (w->lr * w->light_lv) / 16384;
        col.g = (w->lg * w->light_lv) / 16384;
        col.b = (w->lb * w->light_lv) / 16384;
        col.a = 0xFF;
        fn_800A46E4(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    for (i = 0; i < w->count; i++) {
        w->grow[i] += w->rate_c;
        if (0x8000 <= w->grow[i]) {
            w->grow[i] -= 0x8000;
        }
    }
    for (g = 0; g < w->count; g++) {
        if (w->prog_c[g][0] > 0) {
            for (u = 0; u < 32; u++) {
                w->prog[g][u] += w->rate_g;
                if (w->prog[g][u] >= 0x4000) {
                    if (w->prog_c[g][0] >= 0x4000) {
                        w->prog[g][u] = 0x4000;
                    } else {
                        w->prog[g][u] -= 0x4000;
                    }
                    w->start[g][u] = scp->pts[g][(s32)u % 4];
                }
            }
        }
    }
    for (g = 0; g < w->count; g++) {
        for (k = 0; k < 8; k++) {
            w->prog_c[g][k] += w->rate_c;
            if (k == 0) {
                if (0x8000 <= w->prog_c[g][k]) {
                    w->prog_c[g][k] = 0x8000;
                }
            } else if (0x4000 <= w->prog_c[g][k]) {
                w->prog_c[g][k] = 0x4000;
            }
        }
        if (w->stage < 0xFFFE && 0x8000 <= w->prog_c[g][0]) {
            w->from[g] = ctl->src;
            w->prog_c[g][0] = 0;
            for (k = 1; k < 8; k++) {
                w->prog_c[g][k] = (k * -w->ring_step) / 8;
            }
            for (u = 0; u < 32; u++) {
                w->prog[g][u] = ((s32)(u * -0x4000)) / 32;
            }
        }
    }
    if (w->stage >= 5) {
        ctl->running = 1;
        if (0xFFFF <= w->stage) {
            ctl->running = 0;
        }
        if (0xFFFF <= w->stage) {
            w->light_ph = 2;
        } else if (w->light_ph == 0) {
            w->light_ph = 1;
        }
        for (i = 0; i < 80; i++) {
            if (0xFFFF <= w->stage && w->prog2[i] < 0) {
                w->prog2[i] = 0x4000;
            } else {
                w->prog2[i] = w->prog2[i] + (w->step2 * w->tick + w->rate2);
            }
            if (w->prog2[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog2[i] -= 0x4000;
                    w->start2[i] = w->dst;
                    w->lap2[i] += 1;
                } else {
                    fin++;
                    w->prog2[i] = 0x4000;
                }
            }
        }
        if (fin == 80) {
            done = 1;
        }
        fin3 = 0;
        for (i = 0; i < 80; i++) {
            if (0xFFFF <= w->stage && w->prog3[i] < 0) {
                w->prog3[i] = 0x4000;
            } else {
                w->prog3[i] = w->prog3[i] + (w->step3 * w->tick + w->rate3);
            }
            if (w->prog3[i] > 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog3[i] -= 0x4000;
                    w->lap3[i] += 1;
                } else {
                    fin3++;
                    w->prog3[i] = 0x4000;
                }
            }
        }
        if (fin3 == 80) {
            done++;
        }
    }
    w->tick++;
    if (done == 2) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}
