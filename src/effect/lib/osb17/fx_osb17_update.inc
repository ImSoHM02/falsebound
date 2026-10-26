/*
 * One frame of z269's orbit-and-sphere burst (fn_43_1734; fx_osb_update with more parts): keeps the source point (and
 * its copy at height 0) until the effect closes, places and draws the sphere, the 64 streams, the band, the cylinders
 * and the spark pairs, runs the point light at the second point (rising from stage 1 on, falling from stage 0xFFFF on,
 * colour scaled by its level), then advances the progress counters: the 32 streams wrap with a lap counter until stage
 * 0xFFFE, the sphere grows from stage 1 on, the 64 streams wrap until stage 0xFFFF, the band grows and fades, the
 * cylinders and the spark pairs wrap at 0x4000; stage 0xFFFF fades the burst out and ends it.
 */
static void fx_osb17_update(FxOrb64Ctl* ctl, s32 cmd, FxOsb17Work* w)
{
    FxOsb17Scratch sc;
    FxOsb17Scratch* sp = &sc;
    GfxOT* ot;
    s32 done;
    s32 i;
    s32 lim;

    ot = gfx_get_ot();
    done = 0;
    w->src = ctl->src;
    w->p20 = ctl->p20;
    if (w->stage < 0xFFFF) {
        w->center = ctl->src;
        w->base = ctl->src;
        w->base.y = 0.0f;
    }
    fx_osb17_sphere_place(ctl, w, &sc);
    fx_orbit24_place_r1(ctl, (struct FxOrbit24Work_fxorbit24placer1*)w, (struct FxOrbit24Scratch_fxorbit24placer1*)&sc);
    fx_band2b_place_r4(ctl, (struct FxBand2bWork_fxband2bplacer4*)w, (struct FxBand2bScratch_fxband2bplacer4*)&sc);
    fx_cyls16_place_n1(ctl, (struct FxCyls16Work_fxcyls16placen1*)w, (struct FxCyls16Scratch_fxcyls16placen1*)sp);
    fx_pairs160_place_r1(ctl, (struct FxPairs160Work_fxpairs160placer1*)w, (struct FxPairs160Scratch_fxpairs160placer1*)sp);
    fx_osb17_sphere_draw((FxWaveHost230*)ctl, w, &sc);
    fx_orbit64_draw_r4((FxWaveHost230*)ctl, (struct FxOrbit64DrawWork_fxorbit64drawr4*)w, (struct FxOrbit64Scratch_fxorbit64drawr4*)&sc);
    fx_scrband2_draw_r1((FxWaveHost230*)ctl, (struct FxScrBand2Work_fxscrband2drawr1*)w, (struct FxScrBand2Scratch_fxscrband2drawr1*)&sc);
    fx_cyls16_draw_r1((FxOrbView*)ctl, (struct FxCyls16DrawWork_fxcyls16drawr1*)w, (struct FxCyls16Scratch_fxcyls16drawr1*)sp);
    fx_osb17_pairs_draw((FxOrbView*)ctl, w, sp);
    gfx_queue_tex_capture(3, ot, 0);
    if (w->stage < 0x10000) {
        HSD_LightPointDesc desc = { 0.99f, 3.5f, 2 };
        GXColor col;

        w->light_pos = w->p20;
        if (w->light_mode == 1) {
            if (w->light_lv <= 0x4000) {
                w->light_lv += w->sph_rate;
                if (w->light_lv >= 0x4000) {
                    w->light_lv = 0x4000;
                }
            }
        } else if (w->light_mode == 2) {
            if (w->light_lv >= 0) {
                w->light_lv -= w->fade_rate;
                if (w->light_lv <= 0) {
                    w->light_lv = 0;
                    w->light_mode = 0;
                }
            }
        }
        col.r = (w->lcol[0] * w->light_lv) / 16384;
        col.g = (w->lcol[1] * w->light_lv) / 16384;
        col.b = (w->lcol[2] * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage >= 1) {
        w->light_mode = 1;
    }
    if (0xFFFF <= w->stage) {
        w->light_mode = 2;
    }
    if (w->stage >= 0) {
        lim = w->rate2 * 16 + 0x4000;
        for (i = 0; i < 32; i++) {
            w->prog32[i] = w->prog32[i] + w->rate1;
            if (lim <= w->prog32[i]) {
                if (w->stage < 0xFFFE) {
                    w->prog32[i] = w->prog32[i] - lim;
                    w->laps32[i] = w->laps32[i] + 1;
                } else {
                    w->prog32[i] = lim;
                }
            }
        }
    }
    if (w->stage >= 1) {
        w->sph_prog = w->sph_prog + w->sph_rate;
        if (w->sph_prog >= 0x4000) {
            w->sph_prog = 0x4000;
        }
    }
    if (w->stage >= 1) {
        for (i = 0; i < 64; i++) {
            w->prog64[i] = w->prog64[i] + w->rate64;
            if (w->prog64[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog64[i] = w->prog64[i] - 0x4000;
                    w->laps64[i] = w->laps64[i] + 1;
                } else {
                    w->prog64[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 1) {
        if (w->stage < 0xFFFF) {
            w->band_prog = w->band_prog + w->band_rate;
            if (w->band_prog >= 0x4000) {
                w->band_prog = 0x4000;
            }
        } else {
            w->band_prog = w->band_prog - w->fade_rate;
            if (w->band_prog < 0) {
                w->band_prog = 0;
            }
        }
    }
    if (w->stage >= 0) {
        for (i = 0; i < 10; i++) {
            w->prog10[i] = w->prog10[i] + w->rate10;
            if (w->prog10[i] >= 0x4000) {
                w->prog10[i] = w->prog10[i] - 0x4000;
            }
        }
    }
    if (w->stage >= 0) {
        for (i = 0; i < 96; i++) {
            w->prog96[i] = w->prog96[i] + w->rate96;
            if (w->prog96[i] >= 0x4000) {
                w->prog96[i] = w->prog96[i] - 0x4000;
            }
        }
    }
    if (0xFFFF <= w->stage) {
        w->fade = w->fade - w->fade_rate;
        if (w->fade <= 0) {
            done = 10;
            w->fade = 0x4000;
        }
    }
    w->frame = w->frame + 1;
    if (done == 10) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}
