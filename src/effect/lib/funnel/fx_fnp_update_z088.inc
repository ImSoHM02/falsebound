/*
 * One frame of z088's path funnel (fn_24_21A8; Blue-Eyes Ultimate Dragon's special attack): fx_fnp_update_z164 on the
 * z088 layout, but the funnel transform and its ten place/draw calls run once for each of three source points
 * (w->att[], the first target's attachment points, copied into w->a while the stage is below 0x10000; w->ke4 is the
 * pass counter, w->ke8 = 3 the count): three funnels from the three heads to the walker point w->b.
 */
typedef struct FxFnPScratch_z088 {
    /* 0x000 */ Vec dir;
    /* 0x00C */ f32 unit;
#ifndef TARGET_PC
    /* 0x010 */ u8 pad10[0x14C0 - 0x10]; /* the original frame (0x118..0x15D8, then the int-to-float temporaries) */
#else
    /* 0x010 */ u8 pad10[0x2088 - 0x10]; /* PC: as large as FxFnScratch, the largest callee view type */
#endif
} FxFnPScratch_z088;

static void fx_fnp_update_z088(FxOrb64Ctl* ctl, s32 unused, FxFnPWork_z088* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxFnPScratch_z088 sc;
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx local_mtx;
    Mtx rot_mtx;
    Vec seg_dir;
    HSD_LightPointDesc desc;
    Vec dst_pt;
    Vec src_pt;
    Vec aim;
    Vec rot;
    GXColor col;
    f32 len;
    f32 limit;
    s32 seg;
    s32 seg_prog;
    FxWaveCtl* wc;
    FxFnPScratch_z088* sp;

    sp = &sc;
    wc = (FxWaveCtl*)ctl;
    seg_prog = w->t;
    seg = w->seg;
    w->a = ctl->src;
    if (seg_prog < 0) {
        seg_prog = 0;
    } else if (seg_prog > 0x4000) {
        seg_prog = 0x4000;
    }
    if (ctl->nb <= 1) {
        w->b = w->path[0];
        w->cnt = 1;
    } else {
        PSVECSubtract(&w->path[seg + 1], &w->path[seg], &seg_dir);
        w->b.x = (seg_dir.x * (f32)seg_prog) / 16384.0f;
        w->b.y = (seg_dir.y * (f32)seg_prog) / 16384.0f;
        w->b.z = (seg_dir.z * (f32)seg_prog) / 16384.0f;
        PSVECAdd(&w->path[seg], &w->b, &w->b);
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
        if (w->moving == 0) {
            w->cnt = 1;
        } else {
            w->cnt2 += w->rate;
            if (w->cnt2 >= 0x4000) {
                if (w->cnt < ctl->nb) {
                    w->cnt2 -= 0x4000;
                    w->cnt++;
                } else {
                    w->cnt2 = 0x4000;
                }
            }
        }
    }
    for (w->edge_scale = 0; w->edge_scale < w->total; w->edge_scale++) {
        if (w->stage < 0x10000) {
            w->a = w->att[w->edge_scale];
        }
        PSVECSubtract(&w->b, &w->a, &sp->dir);
        sp->unit = PSVECMag(&sp->dir);
        wc->pos = w->a;
        src_pt = w->a;
        dst_pt = w->b;
        PSVECSubtract(&dst_pt, &src_pt, &aim);
        len = fx_sqrtf(aim.x * aim.x + aim.z * aim.z);
        wc->rx = (s32)(32768.0f * fx_atan2(len, aim.y) / 3.1415927f);
        wc->ry = (s32)(32768.0f * fx_atan2(aim.x, aim.z) / 3.1415927f);
        wc->rz = 0;
        wc->scale.x = 1.0f;
        wc->scale.y = 1.0f;
        wc->scale.z = 1.0f;
        if (wc->flags & 1) {
            PSMTXCopy(wc->base, local_mtx);
            if (wc->flags & 2) {
                math_mtx_scale_apply(local_mtx, &wc->scale);
            }
            math_mtx_translate_apply(local_mtx, &wc->pos);
            PSMTXConcat(wc->view, local_mtx, wc->full);
            if (wc->flags & 4) {
                MTXRotRad(rot_mtx, 'z', 3.1415927f * (f32)wc->rz / 32768.0f);
                PSMTXConcat(wc->full, rot_mtx, wc->full);
            }
        } else {
            PSMTXCopy(wc->view, view_mtx);
            rot.x = 3.1415927f * (f32)wc->rx / 32768.0f;
            rot.y = 3.1415927f * (f32)wc->ry / 32768.0f;
            rot.z = 3.1415927f * (f32)wc->rz / 32768.0f;
            math_build_srt(srt_mtx, &wc->scale, &rot, &wc->pos);
            PSMTXConcat(view_mtx, srt_mtx, wc->full);
        }
        wc->flags = 0;
        PSMTXCopy(wc->full, w->view);
        fx_funnel_rings2_r3(ctl, (struct FxFunnelRings2R3Work*)w, (struct FxFnRingsScratch*)sp);
        fx_funnel_line_r3(ctl, (struct FxFunnelLineR3Work*)w, (struct FxFnLineScratch*)sp);
        fx_funnel_mesh_r2(ctl, (struct FxFunnelMeshR2Work*)w, (struct FxFnScratch*)sp);
        fx_shells2_place_r3(ctl, (struct FxShells2PlaceR3Work*)w, (struct FxShells2PlaceR3Scratch*)sp);
        fx_funnel_lattice_r4(ctl, (struct FxFunnelLatticeR4Work*)w, (struct FxFnLatticeScratch*)sp);
        fx_fnfl_rings_draw_n1(ctl, (struct FxFnflRingsDrawN1Work*)w, (struct FxFnflRingsDrawN1Scratch*)sp);
        fx_fnline_draw_n5((FxWaveHost230*)ctl, (struct FxFnlineDrawN5Work*)w, (struct FxFnLineScratch*)sp);
        fx_fnband_draw_n4(ctl, (struct FxFnbandDrawN4Work*)w, (struct FxFnScratch*)sp);
        fx_fnhelix_draw_n3((FxWaveHost230*)ctl, (struct FxFnhelixDrawN3Work*)w, (struct FxFnHelixScratch*)sp);
        fx_lattice5_draw_r4((FxWaveHost230*)ctl, (struct FxLattice5DrawR4Work*)w, (struct FxFnLatticeScratch*)sp);
    }
    if (w->stage < 0x10000) {
        desc = desc_tpl;
        w->light_pos = ctl->src;
        if (w->stage < 1) {
            if (w->n20C < 0x1000) {
                w->n20C += 0x400;
                if (w->n20C > 0x1000) {
                    w->n20C = 0x1000;
                }
            }
        } else if (w->stage < 4) {
            if (w->n20C < 0x1800) {
                w->n20C += 0x800;
                if (w->n20C > 0x1800) {
                    w->n20C = 0x1800;
                }
            }
        } else if (w->stage < 0xFFFF) {
            if (w->stage < 5) {
                w->n20C = 0x2000;
            } else {
                w->n20C = 0x4000;
            }
        } else if (w->n20C > 0) {
            w->n20C -= 0x200;
            if (w->n20C < 0) {
                w->n20C = 0;
            }
        }
        col.r = (w->lcol[0] * w->n20C) / 16384;
        col.g = (w->lcol[1] * w->n20C) / 16384;
        col.b = (w->lcol[2] * w->n20C) / 16384;
        col.a = 0xFF;
        light_set_point(w->n210, w->n214, &col, &w->light_pos, &desc);
        light_begin(w->n210);
    }
    if (w->stage >= 4) {
        w->nE8 += w->nEC;
        if (w->nE8 >= 0x4000) {
            w->nE8 = 0x4000;
            if (w->stage < 5) {
                w->stage = 5;
            }
        }
    }
    if (0xFFFE <= w->stage) {
        w->nF0 += w->nF4;
        if (w->nF0 >= 0x4000) {
            w->nF0 = 0x4000;
        }
    }
    if (w->stage >= 0) {
        w->nF8 += w->n100;
        if (w->nF8 >= 0x4000) {
            w->nF8 = 0x4000;
        }
    }
    if (w->stage >= 4) {
        if (w->stage < 5) {
            w->nFC = 0x4000;
        } else {
            w->nFC = (s32)(16384.0f * w->fE4);
        }
    }
    if (0xFFFF <= w->stage) {
        w->nF8 -= w->n100;
        if (w->nF8 < 0) {
            w->nF8 = 0;
        }
        w->nFC = (s32)((f32)w->nFC + (f32)w->n100 * w->fE4);
        limit = 32768.0f * w->fE4;
        if (limit <= (f32)w->nFC) {
            w->nFC = (s32)limit;
        }
        w->n11C -= w->n120;
        if (w->n11C < 0) {
            w->n11C = 0;
        }
    }
    if (w->stage >= 1) {
        w->n168[0] += w->n170;
        if (w->n168[0] > 0x4000) {
            w->n168[0] = 0x4000;
        }
    }
    if (0xFFFD <= w->stage) {
        w->n174[0] -= w->n17C;
        if (w->n174[0] < 0) {
            w->n174[0] = 0;
        }
    }
    if (w->stage >= 5) {
        w->n168[1] += w->n170;
        if (w->n168[1] > 0x4000) {
            w->n168[1] = 0x4000;
        }
    }
    if (0xFFFF <= w->stage) {
        w->n168[1] += w->n17C;
        if (0x8000 <= w->n168[1]) {
            w->n168[1] = 0x8000;
        }
        w->n174[1] -= w->n17C;
        if (w->n174[1] < 0) {
            w->n174[1] = 0;
        }
    }
    if (w->stage >= 1) {
        w->n1F4[0] += w->n208;
        if (w->n1F4[0] > 0x4000) {
            w->n1F4[0] = 0x4000;
        }
    }
    if (w->stage >= 5 && w->stage <= 0xFFFF) {
        wc->running = 1;
    }
    w->frame++;
}
