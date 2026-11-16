/*
 * One frame of the rite effect (b046 and four siblings): the effect centre follows the source point (and
 * slides to the target while closing), the transform is built from the two end points as in the wave effect,
 * the six parts are placed and drawn (the rings and the columns only while their size is above 0), the scene
 * is lit, and the state advances: stage 0 grows the bands, 1 the first helix and the glowing helices, 4 the
 * ring and spins the columns, 5 the second helix, 0xFFFF fades everything out and 0x10000 is done. With
 * `autop` negative the stage follows the frame counter (4 at frame 0x50, closing at 0xC8).
 */
static void fx_rite_update(FxWaveCtl* ctl, s32 unused, FxRiteWork* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    FxRiteScratch sc;
    Vec delta;
    HSD_LightPointDesc desc;
    Vec beam_b;
    Vec beam_a;
    Vec beam_dir;
    Vec rot;
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx local_mtx;
    Mtx rot_mtx;
    GXColor col;
    s32 fade_c;
    s32 fade_t;
    s32 i;
    f32 len;

    sc.src = ctl->src;
    ctl->pos = ctl->src;
    sc.dst = ctl->dst;
    PSVECSubtract(&ctl->dst, &ctl->src, &delta);
    if (FX_STAGE_END <= w->stage) {
        fade_c = w->fade;
        if (fade_c > 0x4000) {
            fade_c = 0x4000;
        }
        ctl->pos.x = ctl->src.x + (delta.x * (f32)fade_c) / 16384.0f;
        ctl->pos.y = ctl->src.y + (delta.y * (f32)fade_c) / 16384.0f;
        ctl->pos.z = ctl->src.z + (delta.z * (f32)fade_c) / 16384.0f;
    }
    PSVECSubtract(&ctl->dst, &ctl->pos, &sc.dir);
    w->center = ctl->pos;
    sc.height = PSVECMag(&sc.src + 2);
    beam_a = sc.src;
    beam_b = sc.dst;
    PSVECSubtract(&beam_b, &beam_a, &beam_dir);
    len = fx_sqrtf(beam_dir.x * beam_dir.x + beam_dir.z * beam_dir.z);
    ctl->rx = (s32)(32768.0f * fx_atan2(len, beam_dir.y) / 3.1415927f);
    ctl->ry = (s32)(32768.0f * fx_atan2(beam_dir.x, beam_dir.z) / 3.1415927f);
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
    fx_rite_u_place(ctl, w, &sc);
    fx_rite_l_place(ctl, w, &sc);
    fx_rite_b_place(ctl, w, &sc);
    fx_rite_v_place(ctl, w, &sc);
    fx_rite_w_place(ctl, w, &sc);
    fx_rite_h_place(ctl, w, &sc);
    if (0.0f < w->rmax_u) {
        fx_rite_u_draw((FxWaveHost*)ctl, w, &sc);
    }
    fx_rite_l_draw((FxWaveHost230*)ctl, w, &sc);
    fx_rite_b_draw((FxWaveHost230*)ctl, w, &sc);
    if (0.0f < w->dvmax1) {
        fx_rite_v_draw((FxWaveHost*)ctl, w, &sc);
    }
    fx_rite_w_draw((FxWaveHost230*)ctl, w, &sc);
    fx_rite_h_draw((FxWaveHost230*)ctl, w, &sc);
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
            w->light_pos = w->org[1];
            if (w->stage < 5) {
                w->light_lv = 0x2000;
            } else {
                w->light_lv = 0x4000;
            }
        } else {
            w->light_pos = w->org[1];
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
        w->ra[0] = (w->ra_max * (f32)w->prog_b) / 16384.0f;
        w->rb[0] = (w->rb_max * (f32)w->prog_b) / 16384.0f;
        w->prog_b += w->rate_b;
        if (w->prog_b > 0x4000) {
            w->prog_b = 0x4000;
            if (w->stage <= 0) {
                w->stage++;
            }
        }
    }
    if (w->stage >= 1) {
        w->prog_w[0] += w->rate_w;
        if (w->prog_w[0] > 0x4000) {
            w->prog_w[0] = 0x4000;
            w->wave0_full = 1;
            if (w->stage <= 1) {
                w->stage++;
            }
        }
    }
    if (w->stage >= 1) {
        w->prog_h[0] += w->rate_h;
        if (w->prog_h[0] > 0x4000) {
            w->prog_h[0] = 0x4000;
        }
    }
    if (w->stage == 4) {
        w->ra[0] = w->ra_max;
        w->rb[0] = w->rb_max;
        w->ra[1] = w->ra_max;
        w->rb[1] = w->rb_max;
        w->prog_l += w->rate_l;
        if (w->prog_l > 0x4000) {
            w->prog_l = 0x4000;
        }
        w->prog_u += w->rate_u;
        if (w->prog_u > 0x4000) {
            w->prog_u = 0x4000;
            if (w->stage <= 4) {
                w->stage++;
            }
        }
    }
    if (w->stage >= 4) {
        for (i = 0; i < 8; i++) {
            w->prog_v[i] += w->rate_v;
            if (0x8000 < w->prog_v[i]) {
                w->prog_v[i] -= 0x8000;
            }
        }
    }
    if (w->stage == 5) {
        w->ra[1] = w->ra_max * w->size;
        w->rb[1] = w->rb_max * w->size;
        w->prog_w[1] += w->rate_w;
        if (w->prog_w[1] > 0x4000) {
            w->prog_w[1] = 0x4000;
            w->wave1_full = 1;
            w->stage++;
        }
    }
    if (FX_STAGE_END <= w->stage) {
        fade_c = w->fade;
        fade_t = w->fade;
        if (0x4000 <= fade_c) {
            fade_c = 0x4000;
        }
        if (0x7000 <= fade_t) {
            fade_t = 0x7000;
        }
        i = 0x4000 - fade_c;
        w->ra[0] = (w->ra_max * (f32)i) / 16384.0f;
        w->rb[0] = (w->rb_max * (f32)i) / 16384.0f;
        w->ra[1] = w->size * ((w->ra_max * (f32)(fade_c + 0x4000)) / 16384.0f);
        w->rb[1] = w->size * ((w->rb_max * (f32)(fade_c + 0x4000)) / 16384.0f);
        w->wa_w[0] = (w->wamax_w * (f32)i) / 16384.0f;
        w->wb_w[0] = (w->wbmax_w * (f32)i) / 16384.0f;
        w->rad_w[1] = w->size * ((w->rmax_w * (f32)(fade_c + 0x4000)) / 16384.0f);
        w->wa_w[1] = w->size * ((w->wamax_w * (f32)(fade_c + 0x4000)) / 16384.0f);
        w->wb_w[1] = w->size * ((w->wbmax_w * (f32)(fade_c + 0x4000)) / 16384.0f);
        w->wl = (w->wlmax * (f32)i) / 16384.0f;
        w->radius_u = (w->rmax_u * (f32)i) / 16384.0f;
        w->dv0 = (w->dvmax0 * (f32)i) / 16384.0f;
        w->dv1 = (w->dvmax1 * (f32)i) / 16384.0f;
        if (w->fade >= 0x4000) {
            fade_c = 0x4000 - (w->fade - 0x4000);
            w->amax_w = (w->amax_w_max * (0x3000 - (fade_t - 0x4000))) / 12288;
            w->cb1[3] = (w->cb1_max * fade_c) / 16384;
            w->cb2[3] = (w->cb2_max * fade_c) / 16384;
            w->cv1[3] = (w->cv1[4] * fade_c) / 16384;
            w->cv2[3] = (w->cv2[4] * fade_c) / 16384;
        }
    }
    if (w->stage >= 5 && w->stage <= FX_STAGE_END) {
        ctl->running = 1;
    }
    if (w->autop < 0) {
        if (w->frame >= 0x50 && w->stage < 4) {
            w->stage = 4;
        }
        if (w->frame >= 0xC8 && w->stage < FX_STAGE_END) {
            w->fade += 0x100;
            w->stage = FX_STAGE_END;
        }
        if (w->stage == FX_STAGE_END) {
            w->fade += 0x10;
        }
    }
    if (0x8000 <= w->fade) {
        w->fade = 0x8000;
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
    w->frame++;
}
