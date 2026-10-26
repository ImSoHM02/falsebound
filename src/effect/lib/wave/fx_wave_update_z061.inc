/*
 * One frame of z061's wave effect (fn_18_15BC): fx_wave_update with one beam per target: for each target the
 * direction and length from the source to the target's point go to the scratch and the effect transform aimed along
 * it (written out as in fx_beam_aim and fx_beam_mtx) to w->mtx[i]; the ring draws use the matrix of each ring's
 * target. The rest (light, ring life, helices, closing fade, automatic stages) is fx_wave_update's.
 */
static void fx_wave_update_z061(FxWaveCtl* ctl, s32 unused, FxWaveWork_z061* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    FxWaveScratch_z061 sc;
    Vec a;
    Vec b;
    Vec d;
    Vec rot;
    Vec delta;
    Mtx m1;
    Mtx m2;
    Mtx m3;
    Mtx m4;
    HSD_LightPointDesc desc;
    GXColor col;
    s32 step16;
    s32 fin;
    s32 e;
    s32 i;
    s32 cnt;
    s32 st;
    s32 f;
    s32 g;
    s32 h;
    f32 len;

    step16 = w->step * 16 + 0x4000;
    sc.u.hdr.src = ctl->src;
    fin = 0;
    ctl->pos = ctl->src;
    PSVECSubtract(&ctl->dst, &ctl->src, &delta);
    w->center = ctl->pos;
    for (i = 0; i < w->ntarg; i++) {
        PSVECSubtract(&w->pts30[i], &sc.u.hdr.src, &sc.u.hdr.dir[i]);
        sc.u.hdr.mag[i] = PSVECMag(&sc.u.hdr.dir[i]);
        a = sc.u.hdr.src;
        b = w->pts30[i];
        PSVECSubtract(&b, &a, &d);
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
    fx_wave_rings16_pts_z061(ctl, (struct FxWaveWork_z061pts*)w, (struct FxWaveScratch_z061pts*)&sc);
    fx_wave_rings16_r1(ctl, (struct FxWaveWork_fxwaverings16r1*)w, (struct FxWaveScratch_fxwaverings16r1*)&sc);
    fx_wave_fields_r1(ctl, (struct FxWaveWork_fxwavefieldsr1*)w, (struct FxWaveScratch_fxwavefieldsr1*)&sc);
    fx_wave_helices_r1(ctl, (struct FxWaveWork_fxwavehelicesr1*)w, (struct FxWaveScratch_fxwavehelicesr1*)&sc);
    fx_wave_table_v((s32)ctl, (struct FxWaveTblWork*)w, (struct FxWaveTblScratch*)&sc);
    fx_wave_ring_z061((FxWaveOuter*)ctl, (struct FxWaveWork_z061ring*)w, (struct FxWaveScratch_z061ring*)&sc);
    fx_halo33_place_r4(ctl, (struct FxHalo33Work_fxhalo33placer4*)w, (struct FxHalo33Scratch_fxhalo33placer4*)&sc);
    fx_wave_rings16_draw_z061((FxWaveHost*)ctl, (struct FxWaveWork_z061rd*)w, (struct FxWaveScratch_z061rd*)&sc);
    fx_wave_discs_draw_z061((FxWaveHost*)ctl, (struct FxWaveWork_fxwavediscsdrawz061*)w,
                            (struct FxWaveScratch_fxwavediscsdrawz061*)&sc);
    fx_wave_fields_draw_z061((FxWaveHost*)ctl, (struct FxWaveWork_fxwavefieldsdrawz061*)w,
                             (struct FxWaveScratch_fxwavefieldsdrawz061*)&sc);
    fx_wave_helices_draw_z061((FxWaveHost*)ctl, (struct FxWaveWork_fxwavehelicesdrawz061*)w,
                              (struct FxWaveScratch_fxwavehelicesdrawz061*)&sc);
    fx_wave_table_draw_r1((FxWaveHost230*)ctl, (struct FxWaveWork_fxwavetabledrawr1*)w,
                          (struct FxWaveScratch_fxwavetabledrawr1*)&sc);
    fx_wave_ring_draw_r1((FxWaveHost230*)ctl, (struct FxWaveWork_fxwaveringdrawr1*)w,
                         (struct FxWaveScratch_fxwaveringdrawr1*)&sc);
    fx_halo33_draw_r5((FxWaveHost230*)ctl, (struct FxHalo33DrawWork_fxhalo33drawr5*)w,
                      (struct FxHalo33Scratch_fxhalo33drawr5*)&sc);
    if (w->stage < 0x10000) {
        desc = desc_tpl;
        w->light_pos = ctl->src;
        st = w->stage;
        if (st < 1) {
            if (w->light_lv < 0x1000) {
                w->light_lv += 0x400;
                if (w->light_lv > 0x1000) {
                    w->light_lv = 0x1000;
                }
            }
        } else if (st < 4) {
            if (w->light_lv < 0x1800) {
                w->light_lv += 0x800;
                if (w->light_lv > 0x1800) {
                    w->light_lv = 0x1800;
                }
            }
        } else if (st < 0xFFFF) {
            w->light_pos.x = w->radius0;
            w->light_pos.y = w->radius1;
            w->light_pos.z = w->rbase0;
            if (w->stage < 5) {
                w->light_lv = 0x2000;
            } else {
                w->light_lv = 0x4000;
            }
        } else {
            w->light_pos.x = w->radius0;
            w->light_pos.y = w->radius1;
            w->light_pos.z = w->rbase0;
            if (w->light_lv > 0) {
                w->light_lv -= 0x200;
                if (w->light_lv < 0) {
                    w->light_lv = 0;
                }
            }
        }
        col.r = (w->lr * w->light_lv) / 16384;
        col.g = (w->lg * w->light_lv) / 16384;
        col.a = 0xFF;
        col.b = (w->lb * w->light_lv) / 16384;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage == 0) {
        w->radius0 = w->rbase0 * (f32)w->prog_a / 16384.0f;
        w->radius1 = w->rbase1 * (f32)w->prog_a / 16384.0f;
        w->prog_a += w->rate_a;
        if (w->prog_a > 0x4000) {
            w->prog_a = 0x4000;
        }
    }
    if (w->stage >= 1) {
        w->n += w->rate_n;
        if (w->n > 0x4000) {
            w->n = 0x4000;
            w->done_n = 1;
        }
    }
    if (w->stage >= 2) {
        w->t += w->rate_t;
        if (w->t > 0x4000) {
            w->t = 0x4000;
        }
    }
    if (w->stage >= 4) {
        cnt = 0;
        for (e = 0; e < 16; e++) {
            if (w->stage >= 0xFFFF && w->life16[e] < 0) {
                w->life16[e] = step16;
            } else {
                w->life16[e] += w->rate_life;
            }
            if (w->life16[e] >= 0x4000) {
                if (w->active[e] <= 1) {
                    if (w->active[e] == 1) {
                        w->n16[e] = 0;
                        w->prog58c[e] = 0;
                    }
                    w->active[e]++;
                }
                if (w->stage == 4) {
                    w->stage = 5;
                }
                w->prog16[e] += w->rate_prog;
                if (w->prog16[e] >= 0x4000) {
                    w->prog16[e] = 0x4000;
                }
            }
            if (step16 <= w->life16[e] && w->prog16[e] >= 0x4000) {
                if (w->stage >= 0xFFFF) {
                    w->life16[e] = step16;
                    w->prog16[e] = 0x4000;
                    w->active[e] = 0xA;
                } else {
                    w->life16[e] = 0;
                    w->active[e] = 0;
                    w->prog16[e] = 0;
                }
            }
            if (w->active[e] == 0xA) {
                cnt++;
            }
        }
        if (cnt == 16) {
            fin = 1;
        }
        cnt = 0;
        for (i = 0; i < 8; i++) {
            if (w->valid[i * 2] == 1) {
                w->prog58c[i * 2] += w->rate_val;
                if (w->prog58c[i * 2] >= 0x4000) {
                    w->prog58c[i * 2] = 0;
                    if (w->stage >= 0xFFFF) {
                        w->valid[i * 2] = 2;
                    } else {
                        w->valid[i * 2] = 0;
                    }
                }
            }
            if (w->valid[i * 2] == 2) {
                cnt++;
            }
            if (w->valid[i * 2 + 1] == 1) {
                w->prog58c[i * 2 + 1] += w->rate_val;
                if (w->prog58c[i * 2 + 1] >= 0x4000) {
                    w->prog58c[i * 2 + 1] = 0;
                    if (w->stage >= 0xFFFF) {
                        w->valid[i * 2 + 1] = 2;
                    } else {
                        w->valid[i * 2 + 1] = 0;
                    }
                }
            }
            if (w->valid[i * 2 + 1] == 2) {
                cnt++;
            }
        }
        if (cnt == 16) {
            fin++;
        }
        cnt = 0;
        for (e = 0; e < 16; e++) {
            if (w->mark[e] == 1) {
                w->n16[e] += w->rate_n16;
                if (w->n16[e] >= 0x4000) {
                    w->n16[e] = 0;
                    if (w->stage >= 0xFFFF) {
                        w->mark[e] = 2;
                    } else {
                        w->mark[e] = 0;
                    }
                }
            }
            if (w->stage >= 0xFFFF && w->mark[e] == 0) {
                w->mark[e] = 2;
            }
            if (w->mark[e] == 2) {
                cnt++;
            }
        }
        if (cnt == 16) {
            fin++;
        }
    }
    if (w->stage >= 0xFFFF) {
        f = w->fade;
        if (f >= 0x4000) {
            f = 0x4000;
        }
        g = 0x4000 - f;
        w->radius0 = w->rbase0 * (f32)g / 16384.0f;
        w->radius1 = w->rbase1 * (f32)g / 16384.0f;
        w->swa = w->swa0 * (f32)g / 16384.0f;
        w->swb = w->swb0 * (f32)g / 16384.0f;
        if (w->fade >= 0x4000) {
            h = 0x4000 - (w->fade - 0x4000);
            w->flag = (w->flag_max * h) / 16384;
            w->d0a = (w->d0a_max * h) / 16384;
            w->d1a = (w->d1a_max * h) / 16384;
        }
    }
    if (w->stage >= 5 && w->stage < 0xFFFF) {
        ctl->running = 1;
    }
    if (w->autop < 0) {
        if (ctl->frame >= 0x96 && w->stage < 1) {
            w->stage = 1;
        }
        if (ctl->frame >= 0x9E && w->stage < 2) {
            w->stage = 2;
        }
        if (ctl->frame >= 0xA2 && w->stage < 3) {
            w->stage = 4;
        }
        if (ctl->frame >= 0xDE && w->stage < 0xFFFF) {
            w->stage = 0xFFFF;
        }
        if (w->stage == 0xFFFF) {
            w->fade += 0x400;
        }
    }
    if (w->fade >= 0x8000 && fin == 3) {
        w->fade = 0x8000;
        w->stage = 0x10000;
        ctl->running = 0;
    }
    w->frame++;
}
