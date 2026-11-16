/*
 * One frame of z061's wave effect (fn_18_15BC): fx_wave_update with one beam per target: for each target the
 * direction and length from the source to the target's point go to the scratch and the effect transform aimed along
 * it (written out as in fx_beam_aim and fx_beam_mtx) to w->mtx[i]. The ring draws use the matrix of each ring's
 * target. The rest (light, ring life, helices, closing fade, automatic stages) is fx_wave_update's.
 */
static void fx_wave_update_z061(FxWaveCtl* ctl, s32 unused, FxWaveZ061Work* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    FxWaveZ061Scratch sc;
    FxWaveZ061Scratch* s;
    Vec delta;
    HSD_LightPointDesc desc;
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx base_mtx;
    Mtx rotz_mtx;
    Vec dst_pt;
    Vec src_pt;
    Vec line_dir;
    Vec rot;
    s32 life_reset;
    s32 i;
    s32 finished;
    s32 e;
    s32 done_cnt;
    s32 cur_stage;
    s32 fade_c;
    s32 scale_left;
    s32 alpha_left;
    f32 horiz_len;

    s = &sc;
    life_reset = w->step * 16 + 0x4000;
    s->u.hdr.src = ctl->src;
    finished = 0;
    ctl->pos = ctl->src;
    PSVECSubtract(&ctl->dst, &ctl->src, &delta);
    w->center = ctl->pos;
    for (i = 0; i < w->ntarg; i++) {
        PSVECSubtract(&w->pts30[i], &s->u.hdr.src, &s->u.hdr.dir[i]);
        s->u.hdr.mag[i] = PSVECMag(&s->u.hdr.dir[i]);
        src_pt = s->u.hdr.src;
        dst_pt = w->pts30[i];
        PSVECSubtract(&dst_pt, &src_pt, &line_dir);
        horiz_len = fx_sqrtf(line_dir.x * line_dir.x + line_dir.z * line_dir.z);
        ctl->rx = (s32)(32768.0f * fx_atan2(horiz_len, line_dir.y) / 3.1415927f);
        ctl->ry = (s32)(32768.0f * fx_atan2(line_dir.x, line_dir.z) / 3.1415927f);
        ctl->rz = 0;
        if (ctl->flags & 1) {
            PSMTXCopy(ctl->base, base_mtx);
            if (ctl->flags & 2) {
                math_mtx_scale_apply(base_mtx, &ctl->scale);
            }
            math_mtx_translate_apply(base_mtx, &ctl->pos);
            PSMTXConcat(ctl->view, base_mtx, ctl->full);
            if (ctl->flags & 4) {
                MTXRotRad(rotz_mtx, 'z', 3.1415927f * (f32)ctl->rz / 32768.0f);
                PSMTXConcat(ctl->full, rotz_mtx, ctl->full);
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
    fx_wave_rings16_pts_z061(ctl, (struct FxWaveRings16PtsZ061Work*)w, (struct FxWaveRings16PtsZ061Scratch*)&sc);
    fx_wave_rings16_r1(ctl, (struct FxWaveRings16R1Work*)w, (struct FxWaveRings16R1Scratch*)&sc);
    fx_wave_fields_r1(ctl, (struct FxWaveFieldsR1Work*)w, (struct FxWaveFieldsR1Scratch*)&sc);
    fx_wave_helices_r1(ctl, (struct FxWaveHelicesR1Work*)w, (struct FxWaveHelicesR1Scratch*)&sc);
    fx_wave_table_v((s32)ctl, (struct FxWaveTblWork*)w, (struct FxWaveTblScratch*)&sc);
    fx_wave_ring_z061((FxWaveOuter*)ctl, (struct FxWaveRingZ061Work*)w, (struct FxWaveRingZ061Scratch*)&sc);
    fx_halo33_place_r4(ctl, (struct FxHalo33PlaceR4Work*)w, (struct FxHalo33PlaceR4Scratch*)&sc);
    fx_wave_rings16_draw_z061((FxWaveHost*)ctl, (struct FxWaveRings16DrawZ061Work*)w, (struct FxWaveRings16DrawZ061Scratch*)&sc);
    fx_wave_discs_draw_z061((FxWaveHost*)ctl, (struct FxWaveDiscsDrawZ061Work*)w,
                            (struct FxWaveDiscsDrawZ061Scratch*)&sc);
    fx_wave_fields_draw_z061((FxWaveHost*)ctl, (struct FxWaveFieldsDrawZ061Work*)w,
                             (struct FxWaveFieldsDrawZ061Scratch*)&sc);
    fx_wave_helices_draw_z061((FxWaveHost*)ctl, (struct FxWaveHelicesDrawZ061Work*)w,
                              (struct FxWaveHelicesDrawZ061Scratch*)&sc);
    fx_wave_table_draw_r1((FxWaveHost230*)ctl, (struct FxWaveTableDrawR1Work*)w,
                          (struct FxWaveTableDrawR1Scratch*)&sc);
    fx_wave_ring_draw_r1((FxWaveHost230*)ctl, (struct FxWaveRingDrawR1Work*)w,
                         (struct FxWaveRingDrawR1Scratch*)&sc);
    fx_halo33_draw_r5((FxWaveHost230*)ctl, (struct FxHalo33DrawR5Work*)w,
                      (struct FxHalo33DrawR5Scratch*)&sc);
    if (w->stage < FX_STAGE_DONE) {
        GXColor col;

        desc = desc_tpl;
        w->light_pos = ctl->src;
        cur_stage = w->stage;
        if (cur_stage < 1) {
            if (w->light_lv < 0x1000) {
                w->light_lv += 0x400;
                if (w->light_lv > 0x1000) {
                    w->light_lv = 0x1000;
                }
            }
        } else if (cur_stage < 4) {
            if (w->light_lv < 0x1800) {
                w->light_lv += 0x800;
                if (w->light_lv > 0x1800) {
                    w->light_lv = 0x1800;
                }
            }
        } else if (cur_stage < FX_STAGE_END) {
            w->light_pos = *(Vec*)&w->radius0;
            if (w->stage < 5) {
                w->light_lv = 0x2000;
            } else {
                w->light_lv = 0x4000;
            }
        } else {
            w->light_pos = *(Vec*)&w->radius0;
            if (w->light_lv > 0) {
                w->light_lv -= 0x200;
                if (w->light_lv < 0) {
                    w->light_lv = 0;
                }
            }
        }
        col.r = (w->lr * w->light_lv) / 16384;
        col.g = (w->lg * w->light_lv) / 16384;
        col.b = (w->lb * w->light_lv) / 16384;
        col.a = 0xFF;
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
        done_cnt = 0;
        for (e = 0; e < 16; e++) {
            if (FX_STAGE_END <= w->stage && w->life16[e] < 0) {
                w->life16[e] = life_reset;
            } else {
                w->life16[e] += w->rate_life;
            }
            if (w->life16[e] >= 0x4000) {
                if (w->active[e] <= 1) {
                    if (w->active[e] == 1) {
                        w->n16[e] = 0;
                        w->field_prog[e] = 0;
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
            if (life_reset <= w->life16[e] && w->prog16[e] >= 0x4000) {
                if (FX_STAGE_END <= w->stage) {
                    w->life16[e] = life_reset;
                    w->prog16[e] = 0x4000;
                    w->active[e] = 0xA;
                } else {
                    w->life16[e] = 0;
                    w->active[e] = 0;
                    w->prog16[e] = 0;
                }
            }
            if (w->active[e] == 0xA) {
                done_cnt++;
            }
        }
        if (done_cnt == 16) {
            finished = 1;
        }
        done_cnt = 0;
        for (e = 0; e < 16; e++) {
            if (w->valid[e] == 1) {
                w->field_prog[e] += w->rate_val;
                if (w->field_prog[e] >= 0x4000) {
                    w->field_prog[e] = 0;
                    if (FX_STAGE_END <= w->stage) {
                        w->valid[e] = 2;
                    } else {
                        w->valid[e] = 0;
                    }
                }
            }
            if (w->valid[e] == 2) {
                done_cnt++;
            }
        }
        if (done_cnt == 16) {
            finished++;
        }
        done_cnt = 0;
        for (e = 0; e < 16; e++) {
            if (w->mark[e] == 1) {
                w->n16[e] += w->rate_n16;
                if (w->n16[e] >= 0x4000) {
                    w->n16[e] = 0;
                    if (FX_STAGE_END <= w->stage) {
                        w->mark[e] = 2;
                    } else {
                        w->mark[e] = 0;
                    }
                }
            }
            if (FX_STAGE_END <= w->stage && w->mark[e] == 0) {
                w->mark[e] = 2;
            }
            if (w->mark[e] == 2) {
                done_cnt++;
            }
        }
        if (done_cnt == 16) {
            finished++;
        }
    }
    if (FX_STAGE_END <= w->stage) {
        fade_c = w->fade;
        if (fade_c >= 0x4000) {
            fade_c = 0x4000;
        }
        scale_left = 0x4000 - fade_c;
        w->radius0 = w->rbase0 * (f32)scale_left / 16384.0f;
        w->radius1 = w->rbase1 * (f32)scale_left / 16384.0f;
        w->swa = w->swa0 * (f32)scale_left / 16384.0f;
        w->swb = w->swb0 * (f32)scale_left / 16384.0f;
        if (w->fade >= 0x4000) {
            alpha_left = 0x4000 - (w->fade - 0x4000);
            w->flag = (w->flag_max * alpha_left) / 16384;
            w->d0a = (w->d0a_max * alpha_left) / 16384;
            w->d1a = (w->d1a_max * alpha_left) / 16384;
        }
    }
    if (w->stage >= 5 && w->stage < FX_STAGE_END) {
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
        if (ctl->frame >= 0xDE && w->stage < FX_STAGE_END) {
            w->stage = FX_STAGE_END;
        }
        if (w->stage == FX_STAGE_END) {
            w->fade += 0x400;
        }
    }
    if (0x8000 <= w->fade && finished == 3) {
        w->fade = 0x8000;
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
    w->frame++;
}
