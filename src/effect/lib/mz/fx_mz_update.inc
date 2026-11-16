/*
 * One frame of the multi-target motes burst (FxMzWork): places the band, the 40 streams, the shell and the 48 motes
 * once, then draws the disc, the streams, the swarm and the shell for every target model of the second mask (the
 * controller sits at the model's attachment point, scaled by the larger of its width and depth over 4), and advances
 * the state: the light fades in until stage 5 and out from 0xFFFF, the band grows from stage 1 (stage 5 sets it to
 * 0x8000, 0xFFFF pulls it back), the shell grows from stage 5, the streams orbit from stage 5 and count laps, the
 * 48 motes follow their rate until stage 2.
 */
static void fx_mz_update(void* arg, s32 unused, FxMzWork* w)
{
    FxWaveCtl* ctl = arg;
    FxMzScratch sc;
    Vec mon_size;
    GfxOT* ot;
    s32 i;
    s32 light_lv;
    f32 fit;

    ot = gfx_get_ot();
    sc.pos.x = 0.0f;
    sc.pos.y = 0.0f;
    sc.pos.z = 0.0f;
    fx_band2b_place_r2(ctl, (struct FxBand2bPlaceR2Work*)w, (struct FxBand2bPlaceR2Scratch*)&sc);
    fx_orbit64b_place_r5(ctl, (struct FxOrbit64bPlaceR5Work*)w, (struct FxOrbit64bPlaceR5Scratch*)&sc);
    fx_mz_place(ctl, w, &sc);
    fx_motes128e_place_r1(ctl, (struct FxMotes128ePlaceR1Work*)w, (struct FxMotes128ePlaceR1Scratch*)&sc);
    for (i = 0; i < ((FxTargets*)arg)->nb; i++) {
        w->idx = i;
        w->cur = w->tgt[i];
        monster_get_size(model_get_index(((FxTargets*)arg)->b[i]), (f32*)&mon_size);
        if (mon_size.x < mon_size.z) {
            fit = mon_size.z / 40.0f;
        } else {
            fit = mon_size.x / 40.0f;
        }
        ctl->pos = w->cur;
        ctl->rx = 0;
        ctl->ry = 0;
        ctl->rz = 0;
        ctl->scale.x = fit;
        ctl->scale.y = fit;
        ctl->scale.z = fit;
        fx_beam_mtx(ctl);
        PSMTXCopy(ctl->full, w->view);
        fx_disc_draw_n1(ctl, (struct FxDiscDrawR1N1Work*)w, (struct FxDiscDrawR1N1Scratch*)&sc);
        fx_orbit64_draw_r5((FxWaveHost230*)ctl, (struct FxOrbit64DrawR2R5Work*)w, (struct FxOrbit64DrawR2R5Scratch*)&sc);
        fx_swarm128f_draw_r4((FxWaveHost230*)ctl, (struct FxSwarm128fDrawR4Work*)w, (struct FxSwarm128fDrawR4Scratch*)&sc);
        fx_mz_draw(ctl, w, &sc);
    }
    gfx_queue_tex_capture(3, ot, 0);
    if (w->stage >= 0) {
        light_lv = w->light;
        if (w->stage >= 5) {
            ctl->running = 1;
        }
        if (w->stage < 5) {
            light_lv += w->light_rate;
            if (w->light_max <= light_lv) {
                light_lv = w->light_max;
            }
        } else if (FX_STAGE_END <= w->stage) {
            light_lv -= w->light_rate;
            if (light_lv <= 0) {
                light_lv = 0;
                ctl->running = 0;
            }
        }
        w->light = light_lv;
        if (w->stage >= 2) {
            w->wobble_phase += w->wobble_rate;
        }
        if (w->stage >= 3) {
            w->band_prog += w->band_rate;
            if (w->band_prog >= 0x4000) {
                w->band_prog = 0x4000;
            }
        }
        for (i = 0; i < 48; i++) {
            if (w->swarm_flag != 0 && w->motes128e_prog48[i] < 0) {
                w->motes128e_prog48[i] = 0x4000;
            } else if (w->stage < 2) {
                w->motes128e_prog48[i] = w->swarm_rate + w->swarm_step * w->frame + w->motes128e_prog48[i];
            }
            if (w->stage < 1) {
                if (w->motes128e_prog48[i] >= 0x4000) {
                    w->motes128e_prog48[i] -= 0x4000;
                    w->l48[i] = 1;
                }
            } else if (w->stage < 2 && w->motes128e_prog48[i] >= 0x2000) {
                w->motes128e_prog48[i] = 0x2000;
                w->l48[i] = 2;
            }
        }
    }
    if (w->stage >= 1) {
        /* Written this way to match the original build; see docs/hard-functions.md, fx_mz_update. */
        for (i = 0; i < 1; i++) {
            if (w->stage < FX_STAGE_END) {
                w->beam_prog += w->beam_rate;
                if (w->beam_prog >= 0x4000) {
                    w->beam_prog = 0x4000;
                }
                if (w->stage >= 5) {
                    w->beam_prog = 0x8000;
                }
            } else {
                w->beam_prog -= w->beam_rate * 2;
                if (w->beam_prog < 0) {
                    w->beam_prog = i;
                }
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage >= 6) {
            w->shell_wobble += w->shell_wobble_rate;
            if (w->shell_wobble_max <= w->shell_wobble) {
                w->shell_wobble = w->shell_wobble_max;
            }
        }
        w->shell_grow += w->shell_grow_rate;
        if (w->shell_grow_max <= w->shell_grow) {
            w->shell_grow = w->shell_grow_max;
        }
        if (w->stage < FX_STAGE_END) {
            w->shell_fade += w->shell_fade_rate * 2;
            if (w->shell_fade >= 0x4000) {
                w->shell_fade = 0x4000;
            }
        } else {
            w->shell_fade -= w->shell_fade_rate;
            if (w->shell_fade <= 0) {
                w->shell_fade = 0;
            }
        }
    }
    if (w->stage >= 5) {
        for (i = 0; i < 40; i++) {
            w->prog40[i] += w->stream_rate;
            if (w->prog40[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog40[i] -= 0x4000;
                    w->laps40[i]++;
                } else {
                    w->prog40[i] = 0x4000;
                }
            }
        }
    }
    w->frame++;
}
