/*
 * One frame of the Slifer effects (z163, z181; fn_35_18B4 / fn_38_18B0): for every target point builds the two beams
 * (a: from the source up by 100, with its end's z set to 0 (as the original does); b: from the target point up by 150
 * down to the point itself; z181 400 and 500), keeps each beam's direction and length in the scratch and its matrix
 * (the effect transform aimed along the beam, as in fx_beam_aim and fx_beam_mtx, written out in the loop) in the work
 * area, then places and draws the fourteen parts on the scratch, lights the scene (stages 0..2 grow the light,
 * 3 raises it, 4 moves it along the line to the first-frame target point, then it sits there and fades at the end)
 * and advances the progress of every set by its rate (streams from stage 1, rings from 2 and 5, strands from 4,
 * orbiting sprites and discs from 5): items that pass their wrap point start over and count a lap while the stage
 * is below the set's closing stage and otherwise stop there. From stage 0xFFFF the fade grows; at 0x4000 the stage
 * becomes 0x10000 (over).
 */
#ifndef SLF_BEAM_A_UP
#define SLF_BEAM_A_UP 100.0f /* z181: 400 */
#endif
#ifndef SLF_BEAM_B_UP
#define SLF_BEAM_B_UP 150.0f /* z181: 500 */
#endif

static void fx_slf_update(FxSlfCtl* ctl, s32 cmd, FxSlfWork* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    Vec light_line;
    HSD_LightPointDesc desc;
    FxSlfScratch sc;
    FxSlfScratch* sp;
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
                w->a[k] = sp->src;
                w->b[k] = sp->src;
                w->b[k].z = 0.0f;
                w->b[k].y += SLF_BEAM_A_UP;
            } else {
                w->a[k] = w->path[i];
                w->a[k].y += SLF_BEAM_B_UP;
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
    fx_streams48_place_slf(ctl, (FxSlfStreamsWork*)w, (FxSlfStreamsScratch*)&sc);
    fx_rings2x2b_place_n1(ctl, (struct FxRings2x2bPlaceN1Work*)w,
                          (struct FxRings2x2bPlaceN1Scratch*)&sc);
    fx_strands40_place_slf((FxOrb64Ctl*)ctl, (FxSlfStrandsWork*)w, (FxSlfStrandsScratch*)&sc);
    fx_helix64b_place_n1(ctl, (struct FxHelix64bPlaceN1Work*)w,
                         (struct FxHelix64bPlaceN1Scratch*)&sc);
    fx_wave_shape_n1(ctl, (struct FxWaveShapeN1Work*)w, (struct FxWaveShapeN1Scratch*)&sc);
    fx_discs10_place_slf(ctl, (FxSlfDiscsWork*)w, (FxSlfDiscsScratch*)&sc);
    fx_orbit64e_place_slf(ctl, (FxSlfOrbitWork*)w, (FxSlfOrbitScratch*)&sc);
    fx_streams80_draw_r2((FxWaveHost230*)ctl, (struct FxStreams80DrawR2Work*)w,
                         (struct FxStreams80DrawR2Scratch*)&sc);
    fx_streams40_draw_slf((FxOrb64Ctl*)ctl, (FxSlfStrandsWork*)w, (FxSlfStrandsScratch*)&sc);
    fx_halo33_draw_r7((FxWaveHost230*)ctl, (struct FxHalo33DrawR7Work*)w,
                      (struct FxHalo33DrawR7Scratch*)&sc);
    fx_helix64b_draw_r5((FxWaveHost230*)ctl, (struct FxHelix64bDrawR5Work*)w,
                        (struct FxHelix64bDrawR5Scratch*)&sc);
    fx_rings2x2_draw_slf((FxOrb64Ctl*)ctl, (FxSlfRingsWork*)w, (FxSlfRingsScratch*)&sc);
    fx_discs10_draw_slf((FxOrb64Ctl*)ctl, (FxSlfDiscsWork*)w, (FxSlfDiscsScratch*)&sc);
    fx_orbit64e_draw_slf((FxOrb64Ctl*)ctl, (FxSlfOrbitWork*)w, (FxSlfOrbitScratch*)&sc);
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
        for (i = 0; i < 48; i++) {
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
        lim = w->lag_i * 40 + 0x4000;
        for (i = 0; i < 40; i++) {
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
        for (i = 0; i < 64; i++) {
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
