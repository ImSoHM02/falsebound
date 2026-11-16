/*
 * One frame of b137's wave part (fn_138_1530): fx_wave_update for twelve rings with b137's parts (the sprite place
 * fn_138_2160 and the arc draw fn_138_2584 instead of the ring points and the ring draw). The rings' life wraps
 * (life - step) instead of restarting at 0; a ring turns its field on when its life first passes 0x4000, and its helix
 * on the next time; at the end only the rings and the fields are counted (finished == 2), the helices stop by
 * themselves.
 */
static void fx_wave_update_b137(FxWaveCtl* ctl, s32 unused, FxWaveB137Work* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    FxWaveB137Scratch sc;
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
    s32 done_cnt;
    s32 cur_stage;
    s32 fade_c;
    s32 scale_left;
    s32 alpha_left;
    f32 horiz_len;

    life_reset = w->step * 16 + 0x4000;
    sc.u.r0.src = ctl->src;
    finished = 0;
    ctl->pos = ctl->src;
    sc.u.r0.dst = ctl->dst;
    PSVECSubtract(&ctl->dst, &ctl->src, &delta);
    PSVECSubtract(&ctl->dst, &ctl->pos, &sc.u.r0.dir);
    w->center = ctl->pos;
    sc.u.r0.k24 = PSVECMag(&sc.u.r0.dir);
    src_pt = sc.u.r0.src;
    dst_pt = sc.u.r0.dst;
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
    fx_wave_twist12_b137(ctl, w, (FxWaveScratch*)&sc);
    fx_wave_rings12_b137(ctl, (struct FxWaveRings12B137Work*)w, (struct FxWaveRings12B137Scratch*)&sc);
    fx_wave_fields_b137(ctl, (struct FxWaveFieldsB137Work*)w, (struct FxWaveFieldsB137Scratch*)&sc);
    fx_wave_helices_b137(ctl, (struct FxWaveHelicesB137Work*)w, (struct FxWaveHelicesB137Scratch*)&sc);
    fx_wave_table_v((s32)ctl, (struct FxWaveTblWork*)w, (struct FxWaveTblScratch*)&sc);
    fx_wave_ring_r1((FxWaveOuter*)ctl, (struct FxWaveRingR1Work*)w, (struct FxWaveRingR1Scratch*)&sc);
    fx_halo33_place_r3(ctl, (struct FxHalo33PlaceR3Work*)w, (struct FxHalo33PlaceR3Scratch*)&sc);
    fx_arc_draw_b137((FxWaveHost*)ctl, w, (FxWaveScratch*)&sc);
    fx_b7_disc_draw_b137((FxWaveHost*)ctl, (struct FxB137DiscWork*)w, (struct FxB137DiscScratch*)&sc);
    fx_wave_fields_draw_r1((FxWaveHost*)ctl, (struct FxWaveFieldsDrawR1Work*)w,
                           (struct FxWaveFieldsDrawR1Scratch*)&sc);
    fx_rite_w_draw_b137((FxWaveHost*)ctl, (struct FxRiteWDrawB137Work*)w, (struct FxRiteWDrawB137Scratch*)&sc);
    fx_wave_table_draw_b137((FxWaveHost230*)ctl, (struct FxWaveTableDrawR1B137Work*)w,
                            (struct FxWaveTableDrawR1B137Scratch*)&sc);
    fx_wave_ring_draw_r2((FxWaveHost230*)ctl, (struct FxWaveRingDrawR2Work*)w,
                         (struct FxWaveRingDrawR2Scratch*)&sc);
    fx_halo33_draw_r4((FxWaveHost230*)ctl, (struct FxHalo33DrawR4Work*)w,
                      (struct FxHalo33DrawR4Scratch*)&sc);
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
        for (e = 0; e < 12; e++) {
            if (FX_STAGE_END <= w->stage && w->life16[e] < 0) {
                w->life16[e] = life_reset;
            } else {
                w->life16[e] += w->rate_life;
            }
            if (w->life16[e] > 0x4000) {
                if (w->active[e] == 0) {
                    w->active[e] = 1;
                    w->valid[e] = 0;
                    w->field_prog[e] = 0;
                } else if (w->active[e] == 1) {
                    w->active[e] = 2;
                }
                if (w->stage == 4) {
                    w->stage = 5;
                }
                w->prog16[e] += w->rate_prog;
                if (w->prog16[e] > 0x4000) {
                    w->prog16[e] = 0x4000;
                }
            }
            if (life_reset <= w->life16[e]) {
                if (FX_STAGE_END <= w->stage) {
                    w->life16[e] = life_reset;
                    done_cnt++;
                    w->prog16[e] = 0x4000;
                } else {
                    w->life16[e] -= life_reset;
                    w->active[e] = 0;
                    w->prog16[e] = 0;
                }
            }
        }
        if (done_cnt == 12) {
            finished = 1;
        }
        done_cnt = 0;
        for (e = 0; e < 12; e++) {
            if (w->valid[e] == 1) {
                w->field_prog[e] += w->rate_val;
                if (w->field_prog[e] >= 0x4000) {
                    w->field_prog[e] = 0;
                    w->valid[e] = 2;
                }
            }
            if (FX_STAGE_END <= w->stage && w->valid[e] == 2) {
                done_cnt++;
            }
        }
        if (done_cnt == 12) {
            finished++;
        }
        for (e = 0; e < 12; e++) {
            if (w->mark[e] == 1) {
                w->n16[e] += w->rate_n16;
                if (w->n16[e] > 0x4000) {
                    w->n16[e] = 0;
                    if (FX_STAGE_END <= w->stage) {
                        w->mark[e] = 2;
                    } else {
                        w->mark[e] = 0;
                    }
                }
            }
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
    if (w->stage >= 5 && w->stage <= FX_STAGE_END) {
        ctl->running = 1;
    }
    if (w->autop < 0) {
        if (ctl->frame >= 0x50 && w->stage < 1) {
            w->stage = 1;
        }
        if (ctl->frame >= 0x58 && w->stage < 2) {
            w->stage = 2;
        }
        if (ctl->frame >= 0x64 && w->stage < 3) {
            w->stage = 4;
        }
        if (ctl->frame >= 0x12C && w->stage < FX_STAGE_END) {
            w->stage = FX_STAGE_END;
        }
        if (w->stage == FX_STAGE_END) {
            w->fade += 0x400;
        }
    }
    if (0x8000 <= w->fade && finished == 2) {
        w->fade = 0x8000;
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
    w->frame++;
}
