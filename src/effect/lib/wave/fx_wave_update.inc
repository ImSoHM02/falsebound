/*
 * One frame of the wave effect (b018 and its nine siblings): sets up the transform of the effect from the
 * two end points (the direction of the line between them as two angles, the matrix the draws use), runs all
 * the placement functions and all the draw functions on a scratch area on the stack, lights the scene,
 * then advances the effect's state: phase 0 grows the first disc, phase 1 the table, phase 2 the shape,
 * phase 4 and up the rings, shape rings and helices (counting how many of each have finished); with
 * `autop` negative the phase follows the host's frame counter, at 0xFFFF the effect closes (fading
 * everything out) and at 0x10000 it is done.
 */
static const HSD_LightPointDesc fx_wave_light_desc = { 0.99f, 3.5f, 2 };

static void fx_wave_update(FxWaveCtl* ctl, s32 unused, FxWaveWork* w)
{
    FxWaveScratch sc;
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
    s32 finished;
    s32 e;
    s32 i;
    s32 done_cnt;
    s32 cur_stage;
    s32 fade_c;
    s32 scale_left;
    s32 alpha_left;
    f32 horiz_len;

    life_reset = w->step * 16 + 0x4000;
    sc.rec[0].src = ctl->src;
    finished = 0;
    ctl->pos = ctl->src;
    sc.rec[0].dst = ctl->dst;
    PSVECSubtract(&ctl->dst, &ctl->src, &delta);
    PSVECSubtract(&ctl->dst, &ctl->pos, &sc.rec[0].dir);
    w->center = ctl->pos;
    sc.rec[0].k24 = PSVECMag(&sc.rec[0].dir);
    src_pt = sc.rec[0].src;
    dst_pt = sc.rec[0].dst;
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
    fx_wave_rings16_pts(ctl, w, &sc);
    fx_wave_rings16(ctl, w, &sc);
    fx_wave_fields(ctl, w, &sc);
    fx_wave_helices(ctl, w, &sc);
    fx_wave_table(ctl, w, &sc);
    fx_wave_ring((FxWaveOuter*)ctl, w, &sc);
    fx_wave_shape(ctl, w, &sc);
    fx_wave_rings16_draw((FxWaveHost*)ctl, w, &sc);
    fx_wave_discs_draw((FxWaveHost*)ctl, w, &sc);
    fx_wave_fields_draw((FxWaveHost*)ctl, w, &sc);
    fx_wave_helices_draw((FxWaveHost*)ctl, w, &sc);
    fx_wave_table_draw((FxWaveHost230*)ctl, w, &sc);
    fx_wave_ring_draw((FxWaveHost230*)ctl, w, &sc);
    fx_wave_shape_draw((FxWaveHost230*)ctl, w, &sc);
    if (w->stage < FX_STAGE_DONE) {
        GXColor col;

        desc = fx_wave_light_desc;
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
