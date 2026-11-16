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
    Vec dst_pt;
    Vec src_pt;
    Vec aim;
    Vec rot;
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx local_mtx;
    Mtx rot_mtx;
    GXColor col;
    f32 len;
    f32 limit;
    s32 i;
    FxFnFlScratch* sp;

    sp = &sc;
    w->idx = 0;
    while (w->idx < w->npts) {
        if (w->stage < FX_STAGE_CLOSE) {
            w->a = w->path[w->idx];
            w->b = ctl->dst;
        }
        PSVECSubtract(&w->b, &w->a, &sp->dir);
        sp->unit = PSVECMag(&sp->dir);
        ctl->pos = w->a;
        src_pt = w->a;
        dst_pt = w->b;
        PSVECSubtract(&dst_pt, &src_pt, &aim);
        len = fx_sqrtf(aim.x * aim.x + aim.z * aim.z);
        ctl->rx = (s32)(32768.0f * fx_atan2(len, aim.y) / 3.1415927f);
        ctl->ry = (s32)(32768.0f * fx_atan2(aim.x, aim.z) / 3.1415927f);
        ctl->rz = 0;
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        if (ctl->flags & 1) {
            PSMTXCopy(ctl->base, local_mtx);
            if (ctl->flags & 2) {
                math_mtx_scale_apply(local_mtx, &ctl->scale);
            }
            math_mtx_translate_apply(local_mtx, &ctl->pos);
            PSMTXConcat(ctl->view, local_mtx, ctl->full);
            if (ctl->flags & 4) {
                MTXRotRad(rot_mtx, 'z', 3.1415927f * (f32)ctl->rz / 32768.0f);
                PSMTXConcat(ctl->full, rot_mtx, ctl->full);
            }
        } else {
            PSMTXCopy(ctl->view, view_mtx);
            rot.x = 3.1415927f * (f32)ctl->rx / 32768.0f;
            rot.y = 3.1415927f * (f32)ctl->ry / 32768.0f;
            rot.z = 3.1415927f * (f32)ctl->rz / 32768.0f;
            math_build_srt(srt_mtx, &ctl->scale, &rot, &ctl->pos);
            PSMTXConcat(view_mtx, srt_mtx, ctl->full);
        }
        ctl->flags = 0;
        PSMTXCopy(ctl->full, w->view);
        if (w->stage < 5) {
            sp->org = ctl->src;
        } else {
            sp->org = w->b;
        }
        fx_funnel_rings2_r2(ctl, (struct FxFunnelRings2R2Work*)w, (struct FxFunnelRings2R2Scratch*)sp);
        fx_funnel_line_r2(ctl, (struct FxFunnelLineR2Work*)w, (struct FxFunnelLineR2Scratch*)sp);
        fx_lattice9_place(ctl, (struct FxLattice9Work*)w, (struct FxLattice9Scratch*)sp);
        fx_shells2_place_r1(ctl, (struct FxShells2PlaceR1Work*)w, (struct FxShells2PlaceR1Scratch*)sp);
        fx_funnel_lattice_r2(ctl, (struct FxFunnelLatticeR2Work*)w, (struct FxFunnelLatticeR2Scratch*)sp);
        fx_fnfl_rings_draw(ctl, w, (FxFnFlRingsScratch*)sp);
        fx_fnline_draw_n1((FxWaveHost230*)ctl, (struct FxFnlineDrawN1Work*)w, (struct FxFnlineDrawN1Scratch*)sp);
        fx_fnband_draw_n1(ctl, (struct FxFnbandDrawN1Work*)w, (struct FxFnbandDrawN1Scratch*)sp);
        fx_fnhelix_draw_n4((FxWaveHost230*)ctl, (struct FxFnhelixDrawN3N4Work*)w, (struct FxFnhelixDrawN4Scratch*)sp);
        fx_lattice5_draw_r3((FxWaveHost230*)ctl, (struct FxLattice5DrawR3Work*)w, (struct FxLattice5DrawR3Scratch*)sp);
        w->idx++;
    }
    if (w->stage < FX_STAGE_DONE) {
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
        } else if (w->stage < FX_STAGE_END) {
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
        w->sweep_end += w->sweep_end_rate;
        if (w->sweep_end >= 0x4000) {
            w->sweep_end = 0x4000;
            if (w->stage < 5) {
                w->stage = 5;
            }
        }
    }
    if (FX_STAGE_CLOSE <= w->stage) {
        w->sweep_start += w->sweep_start_rate;
        if (w->sweep_start >= 0x4000) {
            w->sweep_start = 0x4000;
        }
    }
    if (w->stage >= 0) {
        w->ring_grow0 += w->ring_grow_rate;
        if (w->ring_grow0 >= 0x4000) {
            w->ring_grow0 = 0x4000;
        }
    }
    if (w->stage >= 4) {
        if (w->stage < 5) {
            w->ring_grow1 = 0x4000;
        } else {
            w->ring_grow1 = (s32)(16384.0f * w->outer_scale);
        }
    }
    if (FX_STAGE_END <= w->stage) {
        w->ring_grow0 -= w->ring_grow_rate;
        if (w->ring_grow0 < 0) {
            w->ring_grow0 = 0;
        }
        w->ring_grow1 = (s32)((f32)w->ring_grow1 + (f32)w->ring_grow_rate * w->outer_scale);
        limit = 32768.0f * w->outer_scale;
        if (limit <= (f32)w->ring_grow1) {
            w->ring_grow1 = (s32)limit;
        }
        w->ring_fade -= w->ring_fade_rate;
        if (w->ring_fade < 0) {
            w->ring_fade = 0;
        }
    }
    if (w->stage >= 1) {
        w->n[0] += w->helix_grow_rate;
        if (w->n[0] > 0x4000) {
            w->n[0] = 0x4000;
        }
    }
    if (FX_STAGE_CLOSE_EARLY <= w->stage) {
        w->fade[0] -= w->helix_fade_rate;
        if (w->fade[0] < 0) {
            w->fade[0] = 0;
        }
    }
    if (w->stage >= 5) {
        w->n[1] += w->helix_grow_rate;
        if (w->n[1] > 0x4000) {
            w->n[1] = 0x4000;
        }
    }
    if (FX_STAGE_END <= w->stage) {
        w->n[1] += w->helix_fade_rate;
        if (0x8000 <= w->n[1]) {
            w->n[1] = 0x8000;
        }
        w->fade[1] -= w->helix_fade_rate;
        if (w->fade[1] < 0) {
            w->fade[1] = 0;
        }
    }
    if (w->stage >= 1) {
        w->lattice_prog[0] += w->lattice_rate;
        if (w->lattice_prog[0] > 0x4000) {
            w->lattice_prog[0] = 0x4000;
        }
    }
    for (i = 0; i < 40; i++) {
        w->prog40[i] += w->rate40;
        if (w->prog40[i] >= 0x4000) {
            if (w->stage == 1) {
                w->prog40[i] = 0x4000;
            } else if (w->stage < FX_STAGE_END) {
                w->prog40[i] -= 0x4000;
                w->org40[i] = sp->org;
            } else {
                w->prog40[i] = 0x4000;
            }
        }
    }
    for (i = 0; i < 128; i++) {
        w->prog128[i] += w->rate128;
        if (w->prog128[i] >= 0x4000) {
            if (w->stage == 1) {
                w->prog128[i] = 0x4000;
            } else if (w->stage < FX_STAGE_END) {
                w->prog128[i] -= 0x4000;
                w->org128[i] = sp->org;
            } else {
                w->prog128[i] = 0x4000;
            }
        }
    }
    if (w->stage >= 5 && w->stage <= FX_STAGE_END) {
        ctl->running = 1;
    }
    w->frame++;
}
