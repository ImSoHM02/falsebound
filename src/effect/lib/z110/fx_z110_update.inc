/*
 * One frame of z110 (fn_27_1024): fx_slf_update (fxslf.h) with one beam per target, from the source straight to the
 * target point (its direction and length kept in the scratch, its matrix (the effect transform aimed along the beam,
 * written out as in fx_beam_aim and fx_beam_mtx) in the work area), then the fourteen place and draw calls, the light
 * and the progress of every set (the streams wrap at 0x4000, the strands at lag * 32 + 0x4000).
 */
static void fx_z110_update(FxSlfCtl* ctl, s32 cmd, FxZ110Work* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    Vec d2;
    HSD_LightPointDesc desc;
    FxZ110Scratch sc;
    FxZ110Scratch* sp;
    Vec b2;
    Vec a2;
    Vec d;
    Vec rot;
    Mtx m4;
    Mtx m3;
    Mtx m1;
    Mtx m2;
    GXColor col;
    f32 len;
    s32 i;
    s32 t;
    s32 st;
    s32 lim;

    sp = &sc;
    w->src = ctl->src;
    ctl->pos = ctl->src;
    sc.src = ctl->src;
    sc.dst = ctl->p20;
    for (i = 0; i < ctl->nb; i++) {
        PSVECSubtract(&w->path[i], &sp->src, &sp->dir[i]);
        sp->mag[i] = PSVECMag(&sp->dir[i]);
        a2 = sp->src;
        b2 = w->path[i];
        PSVECSubtract(&b2, &a2, &d);
        len = fx_sqrtf(d.x * d.x + d.z * d.z);
        ctl->rx = (s32)(32768.0f * fx_atan2(len, d.y) / 3.1415927f);
        ctl->ry = (s32)(32768.0f * fx_atan2(d.x, d.z) / 3.1415927f);
        ctl->rz = 0;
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
    }
    fx_streams48_place_z110(ctl, (struct FxSlfStreamsWork_fxstreams48placez110*)w,
                            (struct FxSlfStreamsScratch_fxstreams48placez110*)&sc);
    fx_rings2x2b_place_n2(ctl, (struct FxRings2x2bWork_fxrings2x2bplacen2*)w,
                          (struct FxRings2x2bScratch_fxrings2x2bplacen2*)&sc);
    fx_strands32_place_z110((FxOrb64Ctl*)ctl, (FxZ110StrandsWork*)w, (FxZ110StrandsScratch*)&sc);
    fx_helix64b_place_n2(ctl, (struct FxHelix64bWork_fxhelix64bplacen2*)w,
                         (struct FxHelix64bScratch_fxhelix64bplacen2*)&sc);
    fx_wave_shape_n1_r1(ctl, (struct FxWaveWork_fxwaveshapen1_fxwaveshapen1r1*)w,
                        (struct FxWaveScratch_fxwaveshapen1_fxwaveshapen1r1*)&sc);
    fx_discs10_place_z110(ctl, (struct FxSlfDiscsWork_fxdiscs10placez110*)w,
                          (struct FxSlfDiscsScratch_fxdiscs10placez110*)&sc);
    fx_orbit64e_place_z110(ctl, (struct FxSlfOrbitWork_fxorbit64eplacez110*)w,
                           (struct FxSlfOrbitScratch_fxorbit64eplacez110*)&sc);
    fx_streams80_draw_r1((FxWaveHost230*)ctl, (struct FxStreams80Work_fxstreams80drawr1*)w,
                         (struct FxStreams80Scratch_fxstreams80drawr1*)&sc);
    fx_streams32_draw_z110((FxOrb64Ctl*)ctl, (FxZ110StrandsWork*)w, (FxZ110StrandsScratch*)&sc);
    fx_halo33_draw_r6((FxWaveHost230*)ctl, (struct FxHalo33DrawWork_fxhalo33drawr6*)w,
                      (struct FxHalo33Scratch_fxhalo33drawr6*)&sc);
    fx_helix64b_draw_r4((FxWaveHost230*)ctl, (struct FxHelix64bDrawWork_fxhelix64bdrawr4*)w,
                        (struct FxHelix64bScratch_fxhelix64bdrawr4*)&sc);
    fx_rings2x2_draw_z110((FxOrb64Ctl*)ctl, (struct FxSlfRingsWork_fxrings2x2drawz110*)w,
                          (struct FxSlfRingsScratch_fxrings2x2drawz110*)&sc);
    fx_discs10_draw_z110((FxOrb64Ctl*)ctl, (struct FxSlfDiscsWork_fxdiscs10drawz110*)w,
                         (struct FxSlfDiscsScratch_fxdiscs10drawz110*)&sc);
    fx_orbit64e_draw_z110((FxOrb64Ctl*)ctl, (struct FxOrbitWork_z110*)w, (struct FxOrbitScratch_z110*)&sc);
    if (w->stage < 0x10000) {
        desc = desc_tpl;
        w->light_pos = sc.src;
        st = w->stage;
        if (st < 3) {
            w->light_level += 0x100;
            if (w->light_level > 0x100) {
                w->light_level = 0x100;
            }
        } else if (st < 4) {
            w->light_level += 0x800;
            if (w->light_level > 0x2000) {
                w->light_level = 0x2000;
            }
        } else if (st < 5) {
            w->light_t += w->rate_i;
            t = w->light_t;
            if (t < 0) {
                t = 0;
            } else if (0x8000 <= t) {
                t = 0x8000;
            }
            PSVECSubtract(&sp->dst, &sp->src, &d2);
            w->light_pos.x = sc.src.x + (d2.x * (f32)t) / 32768.0f;
            w->light_pos.y = sc.src.y + (d2.y * (f32)t) / 32768.0f;
            w->light_pos.z = sc.src.z + (d2.z * (f32)t) / 32768.0f;
            w->light_level = 0x4000;
        } else if (st < 0xFFFF) {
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
                if (w->stage < 0xFFFE) {
                    w->prog_s[i] -= 0x4000;
                    w->laps_s[i] += 1;
                } else {
                    w->prog_s[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 2) {
        if (w->stage < 0xFFFE) {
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
                if (w->stage < 0xFFFE) {
                    w->prog_i[i] -= lim;
                    w->laps_i[i] += 1;
                } else {
                    w->prog_i[i] = lim;
                }
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage < 0xFFFF) {
            ctl->running = 1;
        }
        for (i = 0; i < 32; i++) {
            w->prog_o[i] += w->rate_o;
            if (w->prog_o[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog_o[i] -= 0x4000;
                    w->laps_o[i] += 1;
                } else {
                    w->prog_o[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage < 0xFFFF) {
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
            if (w->stage < 0xFFFF) {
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
        if (w->stage < 0xFFFE) {
            w->w758 += w->w75c;
            if (w->w758 > 0x4000) {
                w->w758 = 0x4000;
                w->w760 = 1;
            }
        } else {
            w->w758 = 0x4000;
            w->w764 += w->w75c / 4;
            if (0x4000 <= w->w764) {
                w->w764 = 0x4000;
            }
        }
    }
    if (w->stage >= 3) {
        w->w7a4 += w->w7a8;
        if (w->w7a4 > 0x4000) {
            w->w7a4 = 0x4000;
        }
    }
    if (0xFFFF <= w->stage) {
        w->fade += w->rate_end;
        if (0x4000 <= w->fade) {
            w->fade = 0x4000;
            w->stage = 0x10000;
            ctl->running = 0;
        }
    }
    w->frame += 1;
}
