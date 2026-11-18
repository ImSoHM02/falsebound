/*
 * One frame of z110 (fn_27_1024): fx_slf_update (fxslifer.h) with one beam per target, from the source straight to the
 * target point (its direction and length kept in the scratch, its matrix (the effect transform aimed along the beam,
 * written out as in fx_beam_aim and fx_beam_mtx) in the work area), then the fourteen place and draw calls, the light
 * and the progress of every set (the streams wrap at 0x4000, the strands at lag * 32 + 0x4000).
 */
static void fx_z110_update(FxSlfCtl* ctl, s32 cmd, FxZ110Work* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    Vec span;
    HSD_LightPointDesc desc;
    FxZ110Scratch sc;
    FxZ110Scratch* sp;
    Vec to;
    Vec from;
    Vec aim_dir;
    Vec rot;
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx local_mtx;
    Mtx rot_mtx;
    GXColor col;
    f32 len;
    s32 i;
    s32 light_prog;
    s32 cur_stage;
    s32 lim;

    sp = &sc;
    w->src = ctl->src;
    ctl->pos = ctl->src;
    sc.src = ctl->src;
    sc.dst = ctl->p20;
    for (i = 0; i < ctl->nb; i++) {
        PSVECSubtract(&w->path[i], &sp->src, &sp->dir[i]);
        sp->mag[i] = PSVECMag(&sp->dir[i]);
        from = sp->src;
        to = w->path[i];
        PSVECSubtract(&to, &from, &aim_dir);
        len = fx_sqrtf(aim_dir.x * aim_dir.x + aim_dir.z * aim_dir.z);
        ctl->rx = (s32)(32768.0f * fx_atan2(len, aim_dir.y) / 3.1415927f);
        ctl->ry = (s32)(32768.0f * fx_atan2(aim_dir.x, aim_dir.z) / 3.1415927f);
        ctl->rz = 0;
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
        PSMTXCopy(ctl->full, w->mtx[i]);
    }
    fx_streams48_place_z110(ctl, (struct FxStreams48PlaceZ110Work*)w,
                            (struct FxStreams48PlaceZ110Scratch*)&sc);
    fx_rings2x2b_place_n2(ctl, (struct FxRings2x2bPlaceN2Work*)w,
                          (struct FxRings2x2bPlaceN2Scratch*)&sc);
    fx_strands32_place_z110((FxOrb64Ctl*)ctl, (FxZ110StrandsWork*)w, (FxZ110StrandsScratch*)&sc);
    fx_helix64b_place_n2(ctl, (struct FxHelix64bPlaceN2Work*)w,
                         (struct FxHelix64bPlaceN2Scratch*)&sc);
    fx_wave_shape_n1_r1(ctl, (struct FxWaveShapeN1R1Work*)w,
                        (struct FxWaveShapeN1R1Scratch*)&sc);
    fx_discs10_place_z110(ctl, (struct FxDiscs10PlaceZ110Work*)w,
                          (struct FxDiscs10PlaceZ110Scratch*)&sc);
    fx_orbit64e_place_z110(ctl, (struct FxOrbit64ePlaceZ110Work*)w,
                           (struct FxOrbit64ePlaceZ110Scratch*)&sc);
    fx_streams80_draw_r1((FxWaveHost230*)ctl, (struct FxStreams80DrawR1Work*)w,
                         (struct FxStreams80DrawR1Scratch*)&sc);
    fx_streams32_draw_z110((FxOrb64Ctl*)ctl, (FxZ110StrandsWork*)w, (FxZ110StrandsScratch*)&sc);
    fx_halo33_draw_r6((FxWaveHost230*)ctl, (struct FxHalo33DrawR6Work*)w,
                      (struct FxHalo33DrawR6Scratch*)&sc);
    fx_helix64b_draw_r4((FxWaveHost230*)ctl, (struct FxHelix64bDrawR4Work*)w,
                        (struct FxHelix64bDrawR4Scratch*)&sc);
    fx_rings2x2_draw_z110((FxOrb64Ctl*)ctl, (struct FxRings2x2DrawZ110Work*)w,
                          (struct FxRings2x2DrawZ110Scratch*)&sc);
    fx_discs10_draw_z110((FxOrb64Ctl*)ctl, (struct FxDiscs10DrawZ110Work*)w,
                         (struct FxDiscs10DrawZ110Scratch*)&sc);
    fx_orbit64e_draw_z110((FxOrb64Ctl*)ctl, (struct FxOrbit64eDrawZ110Work*)w, (struct FxOrbit64eDrawZ110Scratch*)&sc);
    if (w->stage < FX_STAGE_DONE) {
        desc = desc_tpl;
        w->light_pos = sc.src;
        cur_stage = w->stage;
        if (cur_stage < 3) {
            w->light_level += 0x100;
            if (w->light_level > 0x100) {
                w->light_level = 0x100;
            }
        } else if (cur_stage < 4) {
            w->light_level += 0x800;
            if (w->light_level > 0x2000) {
                w->light_level = 0x2000;
            }
        } else if (cur_stage < 5) {
            w->light_t += w->rate_i;
            light_prog = w->light_t;
            if (light_prog < 0) {
                light_prog = 0;
            } else if (0x8000 <= light_prog) {
                light_prog = 0x8000;
            }
            PSVECSubtract(&sp->dst, &sp->src, &span);
            w->light_pos.x = sc.src.x + (span.x * (f32)light_prog) / 32768.0f;
            w->light_pos.y = sc.src.y + (span.y * (f32)light_prog) / 32768.0f;
            w->light_pos.z = sc.src.z + (span.z * (f32)light_prog) / 32768.0f;
            w->light_level = 0x4000;
        } else if (cur_stage < FX_STAGE_END) {
            w->light_pos = sc.dst;
            w->light_level = 0x4000;
        } else {
            w->light_pos = sc.dst;
            if (w->light_level > 0) {
                w->light_level -= w->rate_end;
                if (w->light_level < 0) {
                    w->light_level = 0;
                }
            }
        }
        col.r = w->light_rgb[0] * w->light_level / 16384;
        col.g = w->light_rgb[1] * w->light_level / 16384;
        col.b = w->light_rgb[2] * w->light_level / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_type, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage >= 1) {
        for (i = 0; i < 48; i++) {
            w->prog_s[i] += w->rate_s;
            if (w->prog_s[i] >= 0x4000) {
                if (w->stage < FX_STAGE_CLOSE) {
                    w->prog_s[i] -= 0x4000;
                    w->laps_s[i] += 1;
                } else {
                    w->prog_s[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 2) {
        if (w->stage < FX_STAGE_CLOSE) {
            w->grow_r1 += w->rate_r;
            if (0x4000 <= w->grow_r1) {
                w->grow_r1 = 0x4000;
            }
        } else {
            w->grow_r1 -= w->rate_end;
            if (w->grow_r1 < 0) {
                w->grow_r1 = 0;
            }
        }
    }
    if (w->stage >= 4) {
        lim = w->lag_i * 32 + 0x4000;
        for (i = 0; i < 32; i++) {
            w->prog_i[i] += w->rate_i;
            if (lim <= w->prog_i[i]) {
                if (w->stage < FX_STAGE_CLOSE) {
                    w->prog_i[i] -= lim;
                    w->laps_i[i] += 1;
                } else {
                    w->prog_i[i] = lim;
                }
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage < FX_STAGE_END) {
            ctl->running = 1;
        }
        for (i = 0; i < 32; i++) {
            w->prog_o[i] += w->rate_o;
            if (w->prog_o[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog_o[i] -= 0x4000;
                    w->laps_o[i] += 1;
                } else {
                    w->prog_o[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage < FX_STAGE_END) {
            w->grow_r2 += w->rate_r;
            if (0x4000 <= w->grow_r2) {
                w->grow_r2 = 0x4000;
            }
        } else {
            w->grow_r2 -= w->rate_end;
            if (w->grow_r2 < 0) {
                w->grow_r2 = 0;
            }
        }
    }
    if (w->stage >= 5) {
        for (i = 0; i < 10; i++) {
            w->prog_d[i] += w->rate_d;
            if (w->stage < FX_STAGE_END) {
                if (w->prog_d[i] >= 0x4000) {
                    w->prog_d[i] -= 0x4000;
                    w->laps_d[i] += 1;
                }
            } else if (0x4000 <= w->prog_d[i]) {
                w->prog_d[i] = 0x4000;
            }
        }
    }
    if (w->stage >= 3) {
        if (w->stage < FX_STAGE_CLOSE) {
            w->burst_prog += w->burst_rate;
            if (w->burst_prog > 0x4000) {
                w->burst_prog = 0x4000;
                w->burst_full = 1;
            }
        } else {
            w->burst_prog = 0x4000;
            w->burst_fade += w->burst_rate / 4;
            if (0x4000 <= w->burst_fade) {
                w->burst_fade = 0x4000;
            }
        }
    }
    if (w->stage >= 3) {
        w->stage3_prog += w->stage3_rate;
        if (w->stage3_prog > 0x4000) {
            w->stage3_prog = 0x4000;
        }
    }
    if (FX_STAGE_END <= w->stage) {
        w->fade += w->rate_end;
        if (0x4000 <= w->fade) {
            w->fade = 0x4000;
            w->stage = FX_STAGE_DONE;
            ctl->running = 0;
        }
    }
    w->frame += 1;
}
