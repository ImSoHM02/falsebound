/*
 * One frame of b137's wave part (fn_138_1530): fx_wave_update for twelve rings with b137's parts (the sprite place
 * fn_138_2160 and the arc draw fn_138_2584 instead of the ring points and the ring draw). The rings' life wraps
 * (life - step) instead of restarting at 0; a ring turns its field on when its life first passes 0x4000, and its helix
 * on the next time; at the end only the rings and the fields are counted (fin == 2), the helices stop by themselves.
 */
static void fx_wave_update_b137(FxWaveCtl* ctl, s32 unused, FxWaveWork_b137* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    FxWaveScratch_b137 sc;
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
    sc.u.r0.src = ctl->src;
    fin = 0;
    ctl->pos = ctl->src;
    sc.u.r0.dst = ctl->dst;
    PSVECSubtract(&ctl->dst, &ctl->src, &delta);
    PSVECSubtract(&ctl->dst, &ctl->pos, &sc.u.r0.dir);
    w->center = ctl->pos;
    sc.u.r0.k24 = PSVECMag(&sc.u.r0.dir);
    a = sc.u.r0.src;
    b = sc.u.r0.dst;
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
    fx_wave_twist12_b137(ctl, w, (FxWaveScratch*)&sc);
    fx_wave_rings12_b137(ctl, (struct FxWaveWork_b137r*)w, (struct FxWaveScratch_b137r*)&sc);
    fx_wave_fields_b137(ctl, (struct FxWaveWork_b137f*)w, (struct FxWaveScratch_b137f*)&sc);
    fx_wave_helices_b137(ctl, (struct FxWaveWork_b137h*)w, (struct FxWaveScratch_b137h*)&sc);
    fx_wave_table_v((s32)ctl, (struct FxWaveTblWork*)w, (struct FxWaveTblScratch*)&sc);
    fx_wave_ring_r1((FxWaveOuter*)ctl, (struct FxWaveWork_fxwaveringr1*)w, (struct FxWaveScratch_fxwaveringr1*)&sc);
    fx_halo33_place_r3(ctl, (struct FxHalo33Work_fxhalo33placer3*)w, (struct FxHalo33Scratch_fxhalo33placer3*)&sc);
    fx_arc_draw_b137((FxWaveHost*)ctl, w, (FxWaveScratch*)&sc);
    fx_b7_disc_draw_b137((FxWaveHost*)ctl, (struct FxB137DiscWork*)w, (struct FxB137DiscScratch*)&sc);
    fx_wave_fields_draw_r1((FxWaveHost*)ctl, (struct FxWaveWork_fxwavefieldsdrawr1*)w,
                           (struct FxWaveScratch_fxwavefieldsdrawr1*)&sc);
    fx_rite_w_draw_b137((FxWaveHost*)ctl, (struct FxRiteWork_fxritewdrawb137*)w, (struct FxRiteScratch_fxritewdrawb137*)&sc);
    fx_wave_table_draw_b137((FxWaveHost230*)ctl, (struct FxWaveWork_fxwavetabledrawr1_fxwavetabledrawb137*)w,
                            (struct FxWaveScratch_fxwavetabledrawr1_fxwavetabledrawb137*)&sc);
    fx_wave_ring_draw_r2((FxWaveHost230*)ctl, (struct FxWaveWork_fxwaveringdrawr2*)w,
                         (struct FxWaveScratch_fxwaveringdrawr2*)&sc);
    fx_halo33_draw_r4((FxWaveHost230*)ctl, (struct FxHalo33DrawWork_fxhalo33drawr4*)w,
                      (struct FxHalo33Scratch_fxhalo33drawr4*)&sc);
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
        for (e = 0; e < 12; e++) {
            if (w->stage >= 0xFFFF && w->life16[e] < 0) {
                w->life16[e] = step16;
            } else {
                w->life16[e] += w->rate_life;
            }
            if (w->life16[e] > 0x4000) {
                if (w->active[e] == 0) {
                    w->active[e] = 1;
                    w->valid[e] = 0;
                    w->prog58c[e] = 0;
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
            if (step16 <= w->life16[e]) {
                if (w->stage >= 0xFFFF) {
                    w->life16[e] = step16;
                    cnt++;
                    w->prog16[e] = 0x4000;
                } else {
                    w->life16[e] -= step16;
                    w->active[e] = 0;
                    w->prog16[e] = 0;
                }
            }
        }
        if (cnt == 12) {
            fin = 1;
        }
        cnt = 0;
        for (i = 0; i < 4; i++) {
            if (w->valid[i * 3] == 1) {
                w->prog58c[i * 3] += w->rate_val;
                if (w->prog58c[i * 3] >= 0x4000) {
                    w->prog58c[i * 3] = 0;
                    w->valid[i * 3] = 2;
                }
            }
            if (w->stage >= 0xFFFF && w->valid[i * 3] == 2) {
                cnt++;
            }
            if (w->valid[i * 3 + 1] == 1) {
                w->prog58c[i * 3 + 1] += w->rate_val;
                if (w->prog58c[i * 3 + 1] >= 0x4000) {
                    w->prog58c[i * 3 + 1] = 0;
                    w->valid[i * 3 + 1] = 2;
                }
            }
            if (w->stage >= 0xFFFF && w->valid[i * 3 + 1] == 2) {
                cnt++;
            }
            if (w->valid[i * 3 + 2] == 1) {
                w->prog58c[i * 3 + 2] += w->rate_val;
                if (w->prog58c[i * 3 + 2] >= 0x4000) {
                    w->prog58c[i * 3 + 2] = 0;
                    w->valid[i * 3 + 2] = 2;
                }
            }
            if (w->stage >= 0xFFFF && w->valid[i * 3 + 2] == 2) {
                cnt++;
            }
        }
        if (cnt == 12) {
            fin++;
        }
        for (e = 0; e < 12; e++) {
            if (w->mark[e] == 1) {
                w->n16[e] += w->rate_n16;
                if (w->n16[e] > 0x4000) {
                    w->n16[e] = 0;
                    if (w->stage >= 0xFFFF) {
                        w->mark[e] = 2;
                    } else {
                        w->mark[e] = 0;
                    }
                }
            }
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
    if (w->stage >= 5 && w->stage <= 0xFFFF) {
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
        if (ctl->frame >= 0x12C && w->stage < 0xFFFF) {
            w->stage = 0xFFFF;
        }
        if (w->stage == 0xFFFF) {
            w->fade += 0x400;
        }
    }
    if (w->fade >= 0x8000 && fin == 2) {
        w->fade = 0x8000;
        w->stage = 0x10000;
        ctl->running = 0;
    }
    w->frame++;
}
