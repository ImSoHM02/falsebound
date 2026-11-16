/*
 * One frame of the stream burst effect (b099, b100, b048, b082): sets up the transform of the effect for the whole
 * beam and, twice, for the two segments (a: the start of the beam up by 100 and the start itself; b: the end of the
 * beam up by 150 and the end itself; the matrices are kept in the work area), places and draws the fourteen
 * parts (the orbiting streams of set G, the streams S and I, the bands, rings, spheres, halos, discs and the
 * helix) on a scratch area on the stack whose first words are the start, the end, their difference and its
 * length, lights the scene (stages 0..2 grow the light, 3 raises it, 4 follows the beam, the end fades it) and
 * advances the progress of every part by its rate: parts that pass 0x4000 start over and count a lap while the
 * stage is below the part's closing stage and otherwise stop at 0x4000. The stage is advanced by the effect
 * function.
 */
static void fx_streams_update(FxWaveCtl* ctl, s32 cmd, FxStreamsWork* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    Vec d2;
    HSD_LightPointDesc desc;
    FxStreamsScratch sc;
    FxStreamsScratch* sp;
    Vec to;
    Vec from;
    Vec to2;
    Vec from2;
    GXColor col;
    s32 i;
    s32 k;
    s32 t;
    s32 cur_stage;

    sp = &sc;
    w->src = ctl->src;
    sc.src = ctl->src;
    sc.dst = ctl->dst;
    ctl->pos = sc.src;
    PSVECSubtract(&sc.dst, &sc.src, &sc.dir);
    sc.len = PSVECMag(&sc.dir);
    from = sc.src;
    to = sc.dst;
    fx_beam_aim(ctl, &from, &to);
    fx_beam_mtx(ctl);
    for (k = 0; k < 2; k++) {
        if (k == 0) {
            w->a[k] = sp->src;
            w->b[k] = sp->src;
            w->b[k].y += 100.0f;
        } else {
            w->a[k] = sp->dst;
            w->a[k].y += 150.0f;
            w->b[k] = sp->dst;
        }
        ctl->pos = w->a[k];
        PSVECSubtract(&w->b[k], &w->a[k], &w->dir[k]);
        w->len[k] = PSVECMag(&w->dir[k]);
        from2 = w->a[k];
        to2 = w->b[k];
        fx_beam_aim(ctl, &from2, &to2);
        fx_beam_mtx(ctl);
        PSMTXCopy(ctl->full, w->mat[k]);
    }
    fx_orbit64c_place_r2(ctl, (struct FxOrbit64cPlaceR2Work*)w, (struct FxOrbit64cPlaceR2Scratch*)&sc);
    fx_streams80_place(ctl, w, &sc);
    fx_band2c_place(ctl, (struct FxBand2cWork*)w, (struct FxBand2cScratch*)&sc);
    fx_rings16x2_place(ctl, (struct FxRings16x2Work*)w, (struct FxRings16x2Scratch*)&sc);
    fx_streams32_place(ctl, w, &sc);
    fx_sphere64_place(ctl, (struct FxSphere64Work*)w, (struct FxSphere64Scratch*)&sc);
    fx_halo33b_place(ctl, (struct FxHalo33bWork*)w, (struct FxHalo33bScratch*)&sc);
    fx_orbit64c_draw_r3((FxWaveHost230*)ctl, (struct FxOrbit64cDrawR3Work*)w, (struct FxOrbit64cDrawR3Scratch*)&sc);
    fx_streams80_draw((FxWaveHost230*)ctl, (struct FxStreams80Work*)w, (struct FxStreams80Scratch*)&sc);
    fx_streams32_draw(ctl, w, &sc);
    fx_halo33_draw_r3((FxWaveHost230*)ctl, (struct FxHalo33DrawR3Work*)w, (struct FxHalo33DrawR3Scratch*)&sc);
    fx_band2_draw_r1((FxWaveHost230*)ctl, (struct FxBand2DrawR1Work*)w, (struct FxBand2DrawR1Scratch*)&sc);
    fx_discs16_draw_r1((FxWaveHost230*)ctl, (struct FxDiscs16DrawR1Work*)w, (struct FxDiscs16DrawR1Scratch*)&sc);
    fx_helix64b_draw_r3((FxWaveHost230*)ctl, (struct FxHelix64bDrawR3Work*)w, (struct FxHelix64bDrawR3Scratch*)&sc);
    if (w->stage < FX_STAGE_DONE) {
        desc = desc_tpl;
        w->light_pos = sp->src;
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
            w->wa04 += w->rate_i;
            t = w->wa04;
            if (t < 0) {
                t = 0;
            } else if (0x8000 <= t) {
                t = 0x8000;
            }
            PSVECSubtract(&sp->dst, &sp->src, &d2);
            w->light_pos.x = sp->src.x + (d2.x * (f32)t) / 32768.0f;
            w->light_pos.y = sp->src.y + (d2.y * (f32)t) / 32768.0f;
            w->light_pos.z = sp->src.z + (d2.z * (f32)t) / 32768.0f;
            w->light_level = 0x4000;
        } else if (cur_stage < FX_STAGE_END) {
            w->light_pos = sp->dst;
            w->light_level = 0x4000;
        } else {
            w->light_pos = sp->dst;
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
        for (i = 0; i < 80; i++) {
            w->prog_s[i] += w->rate_s;
            if (w->prog_s[i] >= 0x4000) {
                if (w->stage < FX_STAGE_CLOSE) {
                    w->prog_s[i] -= 0x4000;
                    w->laps_s[i] += 1;
                } else {
                    w->prog_s[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 2) {
        /* Written this way to match the original build; see docs/hard-functions.md, fx_mb_update. */
        for (i = 0; i < 1; i++) {
            if (w->stage < FX_STAGE_CLOSE) {
                w->band2c_prog += w->rate_w;
                if (0x4000 <= w->band2c_prog) {
                    w->band2c_prog = 0x4000;
                    break;
                }
            } else {
                w->band2c_prog -= w->rate_end;
                if (w->band2c_prog < 0) {
                    w->band2c_prog = 0;
                }
            }
        }
    }
    if (w->stage >= 4) {
        for (i = 0; i < 32; i++) {
            w->prog_i[i] += w->rate_i;
            if (0x8000 <= w->prog_i[i]) {
                if (w->stage < FX_STAGE_CLOSE) {
                    w->prog_i[i] -= 0x8000;
                    w->laps_i[i] += 1;
                } else {
                    w->prog_i[i] = 0x8000;
                }
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage < FX_STAGE_END) {
            ctl->running = 1;
        }
        for (i = 0; i < 100; i++) {
            w->prog_g[i] += w->rate_g;
            if (w->prog_g[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog_g[i] -= 0x4000;
                    w->laps_g[i] += 1;
                } else {
                    w->prog_g[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage < FX_STAGE_END) {
            w->w640 += w->rate_w;
            if (0x4000 <= w->w640) {
                w->w640 = 0x4000;
            }
        } else {
            w->w640 -= w->rate_end;
            if (w->w640 < 0) {
                w->w640 = 0;
            }
        }
    }
    if (w->stage >= 5) {
        for (i = 0; i < 16; i++) {
            w->prog_h[i] += w->rate_h;
            if (w->stage < FX_STAGE_END) {
                if (w->prog_h[i] >= 0x4000) {
                    w->prog_h[i] -= 0x4000;
                    w->laps_h[i] += 1;
                }
            } else if (0x4000 <= w->prog_h[i]) {
                w->prog_h[i] = 0x4000;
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
