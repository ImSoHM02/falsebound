/*
 * One frame of b023's effect (fn_73_14A4; fx_scrmesh_step with b023's parts): follows the source until the effect
 * closes, builds the effect's transform from source and target, takes the nearer end's depth as the sort priority,
 * places and draws the streams, sparks, disc tables, motes, discs and rings, then advances: the 128 motes restart at
 * attachment point i % 2 until the module sets flag_m; the 96 sparks run while the stage is below 4 (wrapping until
 * stage 1, later only finishing), restart with the second size set while the stage is 4 and run again from stage 5
 * (wrapping until 0xFFFF); the disc progress rises at three rates by stage; from stage 4 the sparks' centre moves
 * along the line (stage 5 when it arrives); the streams wrap until 0xFFFF; from stage 5 the eight discs restart at
 * the second point (ending when all eight are done at 0xFFFF); the rings fade in and out.
 */
static void fx_scr23_step(FxWaveCtl* ctl, s32 unused, FxScr23Top* w)
{
    FxScr23Scratch sc;
    Vec a;
    Vec b;
    GfxPrim dead;
    Vec vp;
    f32 d1;
    f32 d2;
    GfxOT* ot;
    s32 i;
    s32 lim;
    s32 thr;
    u32 u;
    s32 fin;
    s32 done;

    ot = fn_800A1998();
    done = 0;
    w->ctr = ctl->src;
    w->dst = ctl->dst;
    if (w->stage < 0xFFFF) {
        w->src = ctl->src;
    }
    PSVECSubtract(&w->dst, &w->src, &w->dir);
    sc.len = PSVECMag(&w->dir);
    a = w->src;
    b = w->dst;
    fx_beam_aim(ctl, &a, &b);
    ctl->pos = w->src;
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    fx_beam_mtx(ctl);
    PSMTXCopy(ctl->full, w->mtx);
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    math_world_to_view(&w->src, ctl->view, &vp, &d1);
    math_world_to_view(&w->dst, ctl->view, &vp, &d2);
    if (d1 < d2) {
        w->prio = d1;
    } else {
        w->prio = 0.0f;
    }
    gfx_queue_tex_capture(3, ot, -1);
    fx_orbit64b_place_r1(ctl, (struct FxOrbit64bWork_fxorbit64bplacer1*)w, (struct FxOrbit64bScratch_fxorbit64bplacer1*)&sc);
    fx_scr23_sparks_place(ctl, w, &sc);
    fx_disc_tables_place_r1(ctl, (struct FxDiscTabWork_fxdisctablesplacer1*)w, (struct FxDiscTabScratch_fxdisctablesplacer1*)&sc);
    fx_scr23_motes_place(ctl, w, &sc);
    fx_model8_mtx_r2(ctl, (struct FxModel8Work_fxmodel8mtxr2*)w, (struct FxModel8Scratch_fxmodel8mtxr2*)&sc);
    fx_scr9_place_r1(ctl, (struct FxScr9Work_fxscr9placer1*)w, (struct FxScr9Scratch_fxscr9placer1*)&sc);
    fx_orbit64b_draw_r1((FxWaveHost230*)ctl, (struct FxOrbit64bDrawWork_fxorbit64bdrawr1*)w, (struct FxOrbit64bScratch_fxorbit64bdrawr1*)&sc);
    fx_orbs256_draw_n2((FxOrbView*)ctl, (struct FxOrbs256Work_fxorbs256drawn2*)w, (struct FxOrbs256Scratch_fxorbs256drawn2*)&sc);
    fx_scr23_sparks_draw((FxOrbView*)ctl, w, &sc);
    fx_scrgrid_draw_r1(ctl, (struct FxScrGridWork_fxscrgriddrawr1*)w, (struct FxScrGridScratch_fxscrgriddrawr1*)&sc);
    fx_model8_draw_r1(ctl, (struct FxModel8DrawWork_fxmodel8drawr1*)w, (struct FxModel8Scratch_fxmodel8drawr1*)&sc);
    gfx_queue_tex_capture(3, ot, (u32)(4.0f * w->prio));
    if (w->stage >= 0) {
        for (i = 0; i < 128; i++) {
            if (w->flag_m != 0 && w->pm[i] < 0) {
                w->pm[i] = 0x4000;
            } else {
                w->pm[i] = (w->rate_mf * w->tick + w->pm[i]) + w->rate_m;
            }
            if (w->pm[i] >= 0x4000) {
                if (w->flag_m == 0) {
                    w->pm[i] -= 0x4000;
                    w->posm[i] = w->sel[i % 2];
                    w->lapm[i] += 1;
                } else {
                    w->pm[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 0) {
        lim = 4;
        thr = 1;
        if (w->stage >= 5) {
            lim = 0x10000;
            thr = 0xFFFF;
        }
        if (w->stage < lim) {
            for (i = 0; i < 96; i++) {
                if (thr <= w->stage && w->pa[i] < 0) {
                    w->pa[i] = 0x4000;
                } else {
                    w->pa[i] = (w->rate_af * w->tick + w->pa[i]) + w->rate_a;
                }
                if (w->pa[i] > 0x4000) {
                    if (w->stage < thr) {
                        w->pa[i] -= 0x4000;
                        w->lapa[i] += 1;
                    } else {
                        w->pa[i] = 0x4000;
                    }
                }
            }
        } else {
            for (u = 0; u < 96; u++) {
                w->pa[u] = ((s32)(u * -0x4000)) / 96;
                w->lapa[u] = 0;
            }
            w->col_a[0] = 0x80;
            w->col_a[1] = 0x80;
            w->col_a[2] = 0x80;
            w->col_a[3] = 0x80;
            w->rate_a = 0x400;
            w->rate_af = 0;
            w->rad_a = w->rad_b;
            w->size_a0 = w->size_b0;
            w->wob_a = w->wob_b;
            w->size_a1 = w->size_b1;
            w->tex_w = w->tex_wb;
            w->tex_h = w->tex_hb;
            w->cell[0] = w->cellb[0];
            w->cell[1] = w->cellb[1];
            w->cell[2] = w->cellb[2];
            w->cell[3] = w->cellb[3];
        }
    }
    if (w->stage >= 0) {
        if (w->stage < 2) {
            w->a21b4 += w->r1;
            if (w->lim1 <= w->a21b4) {
                w->a21b4 = w->lim1;
            }
        } else if (w->stage < 5) {
            w->a21b4 += w->r2;
            if (w->lim2 <= w->a21b4) {
                w->a21b4 = w->lim2;
            }
        } else {
            w->a21b4 += w->r3;
            if (w->lim3 <= w->a21b4) {
                w->a21b4 = w->lim3;
            }
        }
        if (w->stage >= 4) {
            w->fc += w->rfc;
            if (w->fc >= 0x4000) {
                w->fc = 0x4000;
                if (w->stage < 5) {
                    w->stage = 5;
                }
            }
        }
    }
    if (w->stage < 0xFFFF) {
        w->fade = 0x4000;
    } else {
        w->fade -= w->rfade;
        if (w->fade <= 0) {
            w->fade = 0;
        }
    }
    if (w->stage >= 1) {
        for (i = 0; i < 48; i++) {
            w->pb[i] += w->rate_b;
            if (w->pb[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->pb[i] -= 0x4000;
                    w->lapb[i] += 1;
                } else {
                    w->pb[i] = 0x4000;
                }
            }
        }
    }
    fin = 0;
    if (w->stage >= 5) {
        if (w->stage < 0xFFFF) {
            ctl->running = 1;
        }
        for (i = 0; i < 4; i++) {
            w->pd[i * 2] += w->rate_d;
            if (w->pd[i * 2] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->pd[i * 2] -= 0x4000;
                    w->disc_org[i * 2] = ctl->p2;
                } else {
                    fin++;
                    w->pd[i * 2] = 0x4000;
                }
            }
            w->pd[i * 2 + 1] += w->rate_d;
            if (w->pd[i * 2 + 1] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->pd[i * 2 + 1] -= 0x4000;
                    w->disc_org[i * 2 + 1] = ctl->p2;
                } else {
                    fin++;
                    w->pd[i * 2 + 1] = 0x4000;
                }
            }
        }
        if (fin == 8) {
            done = 1;
        }
    }
    if (w->stage >= 1) {
        if (w->stage < 0xFFFF) {
            w->fade_e += w->rfade_e;
            if (w->fade_e >= 0x4000) {
                w->fade_e = 0x4000;
            }
        } else {
            w->fade_e -= w->rfade_e;
            if (w->fade_e < 0) {
                w->fade_e = 0;
            }
        }
    }
    w->tick++;
    if (done == 2) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}
