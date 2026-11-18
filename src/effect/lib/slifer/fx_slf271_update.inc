/*
 * One frame of effect z271 (fn_45_1154; fx_slf_update with z271's parts): for every target point builds the two beams
 * (both from the target point up by 150 down to the point itself: the two branches of the original are the same),
 * keeps each beam's direction and length in the scratch and its matrix in the work area, then places and draws the
 * strands, discs and orbiting streams, lights the scene (as in Slifer) and advances the sets: S from stage 1, the
 * ring growth from 2 and 5, the strands from 4 (a strand that passes its wrap point sets its lap flag to 1; while the
 * effect ends a strand that has not started yet jumps to the end), the orbiting streams and discs from 5. From stage
 * 0xFFFF the fade grows; at 0x4000 the stage becomes 0x10000 (over).
 */
static void fx_slf271_update(FxSlfCtl* ctl, s32 cmd, FxSlf271Work* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    Vec light_line;
    HSD_LightPointDesc desc;
    FxSlf271Scratch sc;
    FxSlf271Scratch* sp;
    Vec beam_b;
    Vec beam_a;
    Vec beam_dir;
    Vec rot;
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx local_mtx;
    Mtx rot_mtx;
    GXColor col;
    f32 len;
    s32 k;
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
        for (k = 0; k < 2; k++) {
            if (k == 0) {
                w->a[k] = w->path[i];
                w->a[k].y += 150.0f;
                w->b[k] = w->path[i];
            } else {
                w->a[k] = w->path[i];
                w->a[k].y += 150.0f;
                w->b[k] = w->path[i];
            }
            PSVECSubtract(&w->b[k], &w->a[k], &sp->dir[k][i]);
            sp->mag[k][i] = PSVECMag(&sp->dir[k][i]);
            beam_a = w->a[k];
            beam_b = w->b[k];
            PSVECSubtract(&beam_b, &beam_a, &beam_dir);
            len = fx_sqrtf(beam_dir.x * beam_dir.x + beam_dir.z * beam_dir.z);
            ctl->rx = (s32)(32768.0f * fx_atan2(len, beam_dir.y) / 3.1415927f);
            ctl->ry = (s32)(32768.0f * fx_atan2(beam_dir.x, beam_dir.z) / 3.1415927f);
            ctl->rz = 0;
            ctl->pos = w->a[k];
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
            PSMTXCopy(ctl->full, w->mtx[k][i]);
        }
    }
    fx_strands64_place_slf271((FxOrb64Ctl*)ctl, (FxSlf271StrandsWork*)w, (FxSlf271StrandsScratch*)&sc);
    fx_discs12_place_slf271(ctl, (FxSlf271DiscsWork*)w, (FxSlf271DiscsScratch*)&sc);
    fx_orbit32_place_slf271(ctl, (FxSlf271OrbitWork*)w, (FxSlf271OrbitScratch*)&sc);
    fx_streams64_draw_slf271((FxOrb64Ctl*)ctl, (FxSlf271StrandsWork*)w, (FxSlf271StrandsScratch*)&sc);
    fx_discs12_draw_slf271((FxOrb64Ctl*)ctl, (FxSlf271DiscsWork*)w, (FxSlf271DiscsScratch*)&sc);
    fx_orbit32_draw_slf271((FxOrb64Ctl*)ctl, (FxSlf271OrbitWork*)w, (FxSlf271OrbitScratch*)&sc);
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
            PSVECSubtract(&sp->dst, &sp->src, &light_line);
            w->light_pos.x = sc.src.x + (light_line.x * (f32)light_prog) / 32768.0f;
            w->light_pos.y = sc.src.y + (light_line.y * (f32)light_prog) / 32768.0f;
            w->light_pos.z = sc.src.z + (light_line.z * (f32)light_prog) / 32768.0f;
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
        lim = w->lag_s * 6 + 0x4000;
        for (i = 0; i < 32; i++) {
            w->prog_s[i] += w->rate_s;
            if (lim <= w->prog_s[i]) {
                if (w->stage < FX_STAGE_CLOSE) {
                    w->prog_s[i] -= lim;
                    w->laps_s[i] += 1;
                } else {
                    w->prog_s[i] = lim;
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
        lim = w->lag_i * 64 + 0x4000;
        for (i = 0; i < 64; i++) {
            if (FX_STAGE_CLOSE <= w->stage && w->prog_i[i] < 0) {
                w->prog_i[i] = lim;
            } else {
                w->prog_i[i] += w->rate_i;
            }
            if (lim <= w->prog_i[i]) {
                if (w->stage < FX_STAGE_CLOSE) {
                    w->prog_i[i] -= lim;
                    w->laps_i[i] = 1;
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
        for (i = 0; i < 12; i++) {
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
