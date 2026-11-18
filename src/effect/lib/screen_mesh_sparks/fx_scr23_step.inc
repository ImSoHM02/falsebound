/*
 * One frame of b023's effect (fn_73_14A4; fx_scrmesh_step with b023's parts): follows the source until the effect
 * closes, builds the effect's transform from source and target, takes the nearer end's depth as the sort priority,
 * places and draws the streams, sparks, disc tables, motes, discs and rings, then advances: the 128 motes restart at
 * attachment point i % 2 until the module sets flag_m. The 96 sparks run while the stage is below 4 (wrapping until
 * stage 1, later only finishing), restart with the second size set while the stage is 4 and run again from stage 5
 * (wrapping until 0xFFFF). The disc progress rises at three rates by stage. From stage 4 the sparks' centre moves
 * along the line (stage 5 when it arrives). The streams wrap until 0xFFFF. From stage 5 the eight discs restart at
 * the second point (ending when all eight are done at 0xFFFF). The rings fade in and out. The spark loop also counts
 * its finished sparks in fin, which nothing tests (fin is reset for the discs).
 */
static void fx_scr23_step(FxWaveCtl* ctl, s32 unused, FxScr23Top* w)
{
    FxScr23Scratch sc;
    Vec beam_dst;
    Vec beam_src;
    FxPrim1 dead;
    f32 end_depth[2];
    GfxOT* ot;
    int i;
    int lim;
    s32 thr;
    s32 fin;
    s32 done;

    ot = gfx_get_ot();
    fin = 0;
    done = 0;
    w->ctr = ctl->src;
    w->dst = ctl->dst;
    if (w->stage < FX_STAGE_END) {
        w->src = ctl->src;
    }
    PSVECSubtract(&w->dst, &w->src, &w->dir);
    sc.len = PSVECMag(&w->dir);
    beam_src = w->src;
    beam_dst = w->dst;
    fx_beam_aim(ctl, &beam_src, &beam_dst);
    ctl->pos = w->src;
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    fx_beam_mtx(ctl);
    PSMTXCopy(ctl->full, w->mtx);
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    math_world_to_view(&w->src, ctl->view, &dead.pos, &end_depth[0]);
    math_world_to_view(&w->dst, ctl->view, &dead.pos, &end_depth[1]);
    if (end_depth[0] < end_depth[1]) {
        w->prio = end_depth[0];
    } else {
        w->prio = 0.0f;
    }
    gfx_queue_tex_capture(3, ot, -1);
    fx_orbit64b_place_r1(ctl, (struct FxOrbit64bPlaceR1Work*)w, (struct FxOrbit64bPlaceR1Scratch*)&sc);
    fx_scr23_sparks_place(ctl, w, &sc);
    fx_disc_tables_place_r1(ctl, (struct FxDiscTablesPlaceR1Work*)w, (struct FxDiscTablesPlaceR1Scratch*)&sc);
    fx_scr23_motes_place(ctl, w, &sc);
    fx_model8_mtx_r2(ctl, (struct FxModel8MtxR2Work*)w, (struct FxModel8MtxR2Scratch*)&sc);
    fx_scr9_place_r1(ctl, (struct FxScr9PlaceR1Work*)w, (struct FxScr9PlaceR1Scratch*)&sc);
    fx_orbit64b_draw_r1((FxWaveHost230*)ctl, (struct FxOrbit64bDrawR1Work*)w, (struct FxOrbit64bDrawR1Scratch*)&sc);
    fx_orbs256_draw_n2((FxOrbView*)ctl, (struct FxOrbs256DrawN2Work*)w, (struct FxOrbs256DrawN2Scratch*)&sc);
    fx_scr23_sparks_draw((FxOrbView*)ctl, w, &sc);
    fx_scrgrid_draw_r1(ctl, (struct FxScrgridDrawR1Work*)w, (struct FxScrgridDrawR1Scratch*)&sc);
    fx_model8_draw_r1(ctl, (struct FxModel8DrawR1Work*)w, (struct FxModel8DrawR1Scratch*)&sc);
    gfx_queue_tex_capture(3, ot, (u32)(4.0f * w->prio));
    if (w->stage >= 0) {
        for (i = 0; i < 128; i++) {
            if (w->flag_m != 0 && w->pm[i] < 0) {
                w->pm[i] = 0x4000;
            } else {
                w->pm[i] += w->rate_mf * w->tick + w->rate_m;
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
                    w->pa[i] += w->rate_af * w->tick + w->rate_a;
                }
                if (w->pa[i] > 0x4000) {
                    if (w->stage < thr) {
                        w->pa[i] -= 0x4000;
                        w->lapa[i] += 1;
                    } else {
                        fin++;
                        w->pa[i] = 0x4000;
                    }
                }
            }
        } else {
            for (i = 0; i < 96; i++) {
                w->pa[i] = (i * -0x4000) / 96;
                w->lapa[i] = 0;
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
            w->disc_prog += w->r1;
            if (w->lim1 <= w->disc_prog) {
                w->disc_prog = w->lim1;
            }
        } else if (w->stage < 5) {
            w->disc_prog += w->r2;
            if (w->lim2 <= w->disc_prog) {
                w->disc_prog = w->lim2;
            }
        } else {
            w->disc_prog += w->r3;
            if (w->lim3 <= w->disc_prog) {
                w->disc_prog = w->lim3;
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
    if (w->stage < FX_STAGE_END) {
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
                if (w->stage < FX_STAGE_END) {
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
        if (w->stage < FX_STAGE_END) {
            ctl->running = 1;
        }
        for (i = 0; i < 8; i++) {
            w->pd[i] += w->rate_d;
            if (w->pd[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->pd[i] -= 0x4000;
                    w->disc_org[i] = ctl->p2;
                } else {
                    fin++;
                    w->pd[i] = 0x4000;
                }
            }
        }
        if (fin == 8) {
            done = 1;
        }
    }
    if (w->stage >= 1) {
        if (w->stage < FX_STAGE_END) {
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
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}
