/*
 * One frame of the funnel-and-flare effect (b149, b157, b130), funnel part: as fx_fn_update (b000's funnel) it
 * follows the source point until the effect closes (stage 0xFFFE), builds the transform from the two end points and
 * lights the scene, but it runs the placing and drawing once for every path point (idx counts up to npts; the first
 * helix is drawn alone while more points follow) and the stream and mote tables restart at the source point (stage
 * under 5) or at the end point. Stage 1 holds the streams at the end, 0xFFFF closes the effect (fading the parts out),
 * 0x10000 is done; stage 4 starts the sweep, 5 means it ran in.
 */
static void fx_fnfl_update(FxWaveCtl* ctl, s32 unused, FxFnFlWork* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxFnFlScratch sc;
    HSD_LightPointDesc desc;
    Vec pb;
    Vec pa;
    Vec d;
    Vec rot;
    Mtx m4;
    Mtx m3;
    Mtx m1;
    Mtx m2;
    GXColor col;
    f32 len;
    f32 f1;
    s32 i;
    FxFnFlScratch* sp;

    sp = &sc;
    w->idx = 0;
    while (w->idx < w->npts) {
        if (w->stage < 0xFFFE) {
            w->a = w->path[w->idx];
            w->b = ctl->dst;
        }
        PSVECSubtract(&w->b, &w->a, &sp->dir);
        sp->unit = PSVECMag(&sp->dir);
        ctl->pos = w->a;
        pa = w->a;
        pb = w->b;
        PSVECSubtract(&pb, &pa, &d);
        len = fx_sqrtf(d.x * d.x + d.z * d.z);
        ctl->rx = (s32)(32768.0f * fx_atan2(len, d.y) / 3.1415927f);
        ctl->ry = (s32)(32768.0f * fx_atan2(d.x, d.z) / 3.1415927f);
        ctl->rz = 0;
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
        PSMTXCopy(ctl->full, w->view);
        if (w->stage < 5) {
            sp->org = ctl->src;
        } else {
            sp->org = w->b;
        }
        fx_funnel_rings2_r2(ctl, (struct FxFnRingsWork_fxfunnelrings2r2*)w, (struct FxFnRingsScratch_fxfunnelrings2r2*)sp);
        fx_funnel_line_r2(ctl, (struct FxFnLineWork_fxfunnelliner2*)w, (struct FxFnLineScratch_fxfunnelliner2*)sp);
        fx_lattice9_place(ctl, (struct FxLattice9Work*)w, (struct FxLattice9Scratch*)sp);
        fx_shells2_place_r1(ctl, (struct FxShells2Work_fxshells2placer1*)w, (struct FxShells2Scratch_fxshells2placer1*)sp);
        fx_funnel_lattice_r2(ctl, (struct FxFnLatticeWork_fxfunnellatticer2*)w, (struct FxFnLatticeScratch_fxfunnellatticer2*)sp);
        fx_fnfl_rings_draw(ctl, w, (FxFnFlRingsScratch*)sp);
        fx_fnline_draw_n1((FxWaveHost230*)ctl, (struct FxFnLineDrawWork_fxfnlinedrawn1*)w, (struct FxFnLineScratch_fxfnlinedrawn1*)sp);
        fx_fnband_draw_n1(ctl, (struct FxFnBandDrawWork_fxfnbanddrawn1*)w, (struct FxFnScratch_fxfnbanddrawn1*)sp);
        fx_fnhelix_draw_n4((FxWaveHost230*)ctl, (struct FxFnHelixDrawWork_fxfnhelixdrawn3_fxfnhelixdrawn4*)w, (struct FxFnHelixScratch_fxfnhelixdrawn4*)sp);
        fx_lattice5_draw_r3((FxWaveHost230*)ctl, (struct FxLat5DrawWork_fxlattice5drawr3*)w, (struct FxFnLatticeScratch_fxlattice5drawr3*)sp);
        w->idx++;
    }
    if (w->stage < 0x10000) {
        desc = desc_tpl;
        w->light_pos = ctl->src;
        if (w->stage < 1) {
            if (w->light_lv < 0x1000) {
                w->light_lv += 0x400;
                if (w->light_lv > 0x1000) {
                    w->light_lv = 0x1000;
                }
            }
        } else if (w->stage < 4) {
            if (w->light_lv < 0x1800) {
                w->light_lv += 0x800;
                if (w->light_lv > 0x1800) {
                    w->light_lv = 0x1800;
                }
            }
        } else if (w->stage < 0xFFFF) {
            if (w->stage < 5) {
                w->light_lv = 0x2000;
            } else {
                w->light_lv = 0x4000;
            }
        } else if (w->light_lv > 0) {
            w->light_lv -= 0x200;
            if (w->light_lv < 0) {
                w->light_lv = 0;
            }
        }
        col.r = (w->light_rgb[0] * w->light_lv) / 16384;
        col.g = (w->light_rgb[1] * w->light_lv) / 16384;
        col.b = (w->light_rgb[2] * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage >= 4) {
        w->t9c += w->ra0;
        if (w->t9c >= 0x4000) {
            w->t9c = 0x4000;
            if (w->stage < 5) {
                w->stage = 5;
            }
        }
    }
    if (0xFFFE <= w->stage) {
        w->ta4 += w->ra8;
        if (w->ta4 >= 0x4000) {
            w->ta4 = 0x4000;
        }
    }
    if (w->stage >= 0) {
        w->tac += w->rb4;
        if (w->tac >= 0x4000) {
            w->tac = 0x4000;
        }
    }
    if (w->stage >= 4) {
        if (w->stage < 5) {
            w->tb0 = 0x4000;
        } else {
            w->tb0 = (s32)(16384.0f * w->k98);
        }
    }
    if (0xFFFF <= w->stage) {
        w->tac -= w->rb4;
        if (w->tac < 0) {
            w->tac = 0;
        }
        w->tb0 = (s32)((f32)w->tb0 + (f32)w->rb4 * w->k98);
        f1 = 32768.0f * w->k98;
        if (f1 <= (f32)w->tb0) {
            w->tb0 = (s32)f1;
        }
        w->td0 -= w->rd4;
        if (w->td0 < 0) {
            w->td0 = 0;
        }
    }
    if (w->stage >= 1) {
        w->n[0] += w->k124;
        if (w->n[0] > 0x4000) {
            w->n[0] = 0x4000;
        }
    }
    if (0xFFFD <= w->stage) {
        w->fade[0] -= w->k130;
        if (w->fade[0] < 0) {
            w->fade[0] = 0;
        }
    }
    if (w->stage >= 5) {
        w->n[1] += w->k124;
        if (w->n[1] > 0x4000) {
            w->n[1] = 0x4000;
        }
    }
    if (0xFFFF <= w->stage) {
        w->n[1] += w->k130;
        if (0x8000 <= w->n[1]) {
            w->n[1] = 0x8000;
        }
        w->fade[1] -= w->k130;
        if (w->fade[1] < 0) {
            w->fade[1] = 0;
        }
    }
    if (w->stage >= 1) {
        w->t1a8[0] += w->k1bc;
        if (w->t1a8[0] > 0x4000) {
            w->t1a8[0] = 0x4000;
        }
    }
    for (i = 0; i < 40; i++) {
        w->prog40[i] += w->k444;
        if (w->prog40[i] >= 0x4000) {
            if (w->stage == 1) {
                w->prog40[i] = 0x4000;
            } else if (w->stage < 0xFFFF) {
                w->prog40[i] -= 0x4000;
                w->org40[i] = sp->org;
            } else {
                w->prog40[i] = 0x4000;
            }
        }
    }
    for (i = 0; i < 128; i++) {
        w->prog128[i] += w->kd98;
        if (w->prog128[i] >= 0x4000) {
            if (w->stage == 1) {
                w->prog128[i] = 0x4000;
            } else if (w->stage < 0xFFFF) {
                w->prog128[i] -= 0x4000;
                w->org128[i] = sp->org;
            } else {
                w->prog128[i] = 0x4000;
            }
        }
    }
    if (w->stage >= 5 && w->stage <= 0xFFFF) {
        ctl->running = 1;
    }
    w->frame++;
}
