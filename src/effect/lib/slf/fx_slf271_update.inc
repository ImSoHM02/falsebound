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
    Vec d2;
    HSD_LightPointDesc desc;
    FxSlf271Scratch sc;
    FxSlf271Scratch* sp;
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
    s32 k;
    s32 t;
    s32 st;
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
                w->a[k].y = w->a[k].y + 150.0f;
                w->b[k] = w->path[i];
            } else {
                w->a[k] = w->path[i];
                w->a[k].y = w->a[k].y + 150.0f;
                w->b[k] = w->path[i];
            }
            PSVECSubtract(&w->b[k], &w->a[k], &sp->dir[k][i]);
            sp->mag[k][i] = PSVECMag(&sp->dir[k][i]);
            a2 = w->a[k];
            b2 = w->b[k];
            PSVECSubtract(&b2, &a2, &d);
            len = fx_sqrtf(d.x * d.x + d.z * d.z);
            ctl->rx = (s32)(32768.0f * fx_atan2(len, d.y) / 3.1415927f);
            ctl->ry = (s32)(32768.0f * fx_atan2(d.x, d.z) / 3.1415927f);
            ctl->rz = 0;
            ctl->pos = w->a[k];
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
            PSMTXCopy(ctl->full, w->mtx[k][i]);
        }
    }
    fx_strands64_place_slf271((FxOrb64Ctl*)ctl, (FxSlf271StrandsWork*)w, (FxSlf271StrandsScratch*)&sc);
    fx_discs12_place_slf271(ctl, (FxSlf271DiscsWork*)w, (FxSlf271DiscsScratch*)&sc);
    fx_orbit32_place_slf271(ctl, (FxSlf271OrbitWork*)w, (FxSlf271OrbitScratch*)&sc);
    fx_streams64_draw_slf271((FxOrb64Ctl*)ctl, (FxSlf271StrandsWork*)w, (FxSlf271StrandsScratch*)&sc);
    fx_discs12_draw_slf271((FxOrb64Ctl*)ctl, (FxSlf271DiscsWork*)w, (FxSlf271DiscsScratch*)&sc);
    fx_orbit32_draw_slf271((FxOrb64Ctl*)ctl, (FxSlf271OrbitWork*)w, (FxSlf271OrbitScratch*)&sc);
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
        col.a = 0xFF;
        col.b = w->light_rgb[2] * w->light_level / 16384;
        light_set_point(w->light_slot, w->light_type, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage >= 1) {
        lim = w->lag_s * 6 + 0x4000;
        for (i = 0; i < 32; i++) {
            w->prog_s[i] += w->rate_s;
            if (lim <= w->prog_s[i]) {
                if (w->stage < 0xFFFE) {
                    w->prog_s[i] -= lim;
                    w->laps_s[i] += 1;
                } else {
                    w->prog_s[i] = lim;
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
        lim = w->lag_i * 64 + 0x4000;
        for (i = 0; i < 64; i++) {
            if (0xFFFE <= w->stage && w->prog_i[i] < 0) {
                w->prog_i[i] = lim;
            } else {
                w->prog_i[i] += w->rate_i;
            }
            if (lim <= w->prog_i[i]) {
                if (w->stage < 0xFFFE) {
                    w->prog_i[i] -= lim;
                    w->laps_i[i] = 1;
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
        for (i = 0; i < 12; i++) {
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
            w->w928 += w->w92c;
            if (w->w928 > 0x4000) {
                w->w928 = 0x4000;
                w->w930 = 1;
            }
        } else {
            w->w928 = 0x4000;
            w->w934 += w->w92c / 4;
            if (0x4000 <= w->w934) {
                w->w934 = 0x4000;
            }
        }
    }
    if (w->stage >= 3) {
        w->w974 += w->w978;
        if (w->w974 > 0x4000) {
            w->w974 = 0x4000;
        }
    }
    if (w->stage >= 0xFFFF) {
        w->fade += w->rate_end;
        if (0x4000 <= w->fade) {
            w->fade = 0x4000;
            w->stage = 0x10000;
            ctl->running = 0;
        }
    }
    w->frame += 1;
}
