/*
 * One frame of the motes burst (FxMbWork): follows the source point until the effect ends, builds the transform from
 * the two end points (the effect sits at the end point) and keeps it in the work area (+0x90), places and draws the
 * parts (first band, the 64-mote orbit, the shell, the 128-mote swarm, the disc, the orbit and swarm draws, the
 * shell draw), then advances the state: the light fades in until stage 5 and out from 0xFFFF, the beam grows from
 * stage 1 (stage 5 sets it to 0x8000, 0xFFFF pulls it back), the shell grows from stage 5, the 64 motes orbit from
 * stage 5 and count laps while the effect runs.
 */
static void fx_mb_update(FxWaveCtl* ctl, s32 unused, FxMbWork* w)
{
    FxMbScratch scratch;
    Vec to;
    Vec from;
    GfxOT* ot;
    s32 i;
    s32 light_lv;
    f32 step_x;

    ot = gfx_get_ot();
    w->src = ctl->src;
    w->b = ctl->dst;
    if (w->stage < 1) {
        w->a = ctl->src;
    }
    PSVECSubtract(&w->b, &w->a, &w->dir);
    scratch.len = PSVECMag(&w->dir);
    from = w->a;
    to = w->b;
    fx_beam_aim(ctl, &from, &to);
    ctl->pos = w->b;
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    fx_beam_mtx(ctl);
    PSMTXCopy(ctl->full, w->view);
    step_x = (w->dir.x * (f32)w->band_prog) / 16384.0f;
    scratch.pos.x = w->a.x + step_x;
    scratch.pos.y = w->a.y + ((w->dir.y * (f32)w->band_prog) / 16384.0f) + w->band_bob * math_sin(w->band_prog * 4);
    scratch.pos.z = w->a.z + ((w->dir.z * (f32)w->band_prog) / 16384.0f);
    fx_band2b_place(ctl, (struct FxBand2bWork*)w, (struct FxBand2bScratch*)&scratch);
    fx_orbit64b_place_r3(ctl, (struct FxOrbit64bPlaceR3Work*)w, (struct FxOrbit64bPlaceR3Scratch*)&scratch);
    fx_mb_place(ctl, w, &scratch);
    fx_motes128e_place(ctl, (struct FxMotes128eWork*)w, (struct FxMotes128eScratch*)&scratch);
    fx_disc_draw_r1((struct FxOrbView*)ctl, (struct FxDiscDrawR1Work*)w, (struct FxDiscDrawR1Scratch*)&scratch);
    fx_orbit64_draw_r2((FxWaveHost230*)ctl, (struct FxOrbit64DrawR2Work*)w, (struct FxOrbit64DrawR2Scratch*)&scratch);
    fx_swarm128g_draw((FxWaveHost230*)ctl, (struct FxSwarm128gDrawWork*)w, (struct FxSwarm128gDrawScratch*)&scratch);
    fx_mb_draw(ctl, w, &scratch);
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
        for (i = 0; i < 128; i++) {
            if (w->swarm_flag != 0 && w->motes128e_prog128[i] < 0) {
                w->motes128e_prog128[i] = 0x4000;
            } else if (w->stage < 2) {
                w->motes128e_prog128[i] = w->swarm_rate + w->swarm_step * w->frame + w->motes128e_prog128[i];
            }
            if (w->stage < 1) {
                if (w->motes128e_prog128[i] >= 0x4000) {
                    w->motes128e_prog128[i] -= 0x4000;
                    w->l128[i] = 1;
                }
            } else if (w->stage < 2 && w->motes128e_prog128[i] >= 0x2000) {
                w->motes128e_prog128[i] = 0x2000;
                w->l128[i] = 2;
            }
        }
    }
    if (w->stage >= 1) {
        /* Written this way to match the original build; see docs/hard-functions.md, fx_mb_update. */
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
        for (i = 0; i < 64; i++) {
            w->prog64[i] += w->stream_rate;
            if (w->prog64[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog64[i] -= 0x4000;
                    w->laps64[i]++;
                } else {
                    w->prog64[i] = 0x4000;
                }
            }
        }
    }
    w->frame++;
}
