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
    step_x = (w->dir.x * (f32)w->tc0) / 16384.0f;
    scratch.pos.x = w->a.x + step_x;
    scratch.pos.y = w->a.y + ((w->dir.y * (f32)w->tc0) / 16384.0f) + w->f273c * math_sin(w->tc0 * 4);
    scratch.pos.z = w->a.z + ((w->dir.z * (f32)w->tc0) / 16384.0f);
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
        } else if (0xFFFF <= w->stage) {
            light_lv -= w->light_rate;
            if (light_lv <= 0) {
                light_lv = 0;
                ctl->running = 0;
            }
        }
        w->light = light_lv;
        if (w->stage >= 2) {
            w->s274c += w->r2750;
        }
        if (w->stage >= 3) {
            w->tc0 += w->rc4;
            if (w->tc0 >= 0x4000) {
                w->tc0 = 0x4000;
            }
        }
        for (i = 0; i < 128; i++) {
            if (w->s2724 != 0 && w->p128[i] < 0) {
                w->p128[i] = 0x4000;
            } else if (w->stage < 2) {
                w->p128[i] = w->r2728 + w->r272c * w->frame + w->p128[i];
            }
            if (w->stage < 1) {
                if (w->p128[i] >= 0x4000) {
                    w->p128[i] -= 0x4000;
                    w->l128[i] = 1;
                }
            } else if (w->stage < 2 && w->p128[i] >= 0x2000) {
                w->p128[i] = 0x2000;
                w->l128[i] = 2;
            }
        }
    }
    if (w->stage >= 1) {
        /* Written this way to match the original build; see docs/hard-functions.md, fx_mb_update. */
        for (i = 0; i < 1; i++) {
            if (w->stage < 0xFFFF) {
                w->t7c += w->r80;
                if (w->t7c >= 0x4000) {
                    w->t7c = 0x4000;
                }
                if (w->stage >= 5) {
                    w->t7c = 0x8000;
                }
            } else {
                w->t7c -= w->r80 * 2;
                if (w->t7c < 0) {
                    w->t7c = i;
                }
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage >= 6) {
            w->s21d0 += w->r21d8;
            if (w->m21d4 <= w->s21d0) {
                w->s21d0 = w->m21d4;
            }
        }
        w->s21e4 += w->r21ec;
        if (w->m21e8 <= w->s21e4) {
            w->s21e4 = w->m21e8;
        }
        if (w->stage < 0xFFFF) {
            w->tc8 += w->rcc * 2;
            if (w->tc8 >= 0x4000) {
                w->tc8 = 0x4000;
            }
        } else {
            w->tc8 -= w->rcc;
            if (w->tc8 <= 0) {
                w->tc8 = 0;
            }
        }
    }
    if (w->stage >= 5) {
        for (i = 0; i < 64; i++) {
            w->p64[i] += w->r2408;
            if (w->p64[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->p64[i] -= 0x4000;
                    w->l64[i]++;
                } else {
                    w->p64[i] = 0x4000;
                }
            }
        }
    }
    w->frame++;
}
