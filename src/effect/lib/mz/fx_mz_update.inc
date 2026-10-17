/*
 * One frame of the multi-target motes burst (FxMzWork): places the band, the 40 streams, the shell and the 48 motes
 * once, then draws the disc, the streams, the swarm and the shell for every target model of the second mask (the
 * controller sits at the model's attachment point, scaled by the larger of its width and depth over 4), and advances
 * the state: the light fades in until stage 5 and out from 0xFFFF, the band grows from stage 1 (stage 5 sets it to
 * 0x8000, 0xFFFF pulls it back), the shell grows from stage 5, the streams orbit from stage 5 and count laps, the
 * 48 motes follow their rate until stage 2.
 */
static void fx_mz_update(FxWaveCtl* ctl, s32 unused, FxMzWork* w)
{
    FxMzScratch sc;
    Vec sz;
    GfxOT* ot;
    s32 i;
    s32 l;
    f32 f;

    ot = fn_800A1998();
    sc.pos.x = 0.0f;
    sc.pos.y = 0.0f;
    sc.pos.z = 0.0f;
    fx_band2b_place_r2(ctl, (struct FxBand2bWork_fxband2bplacer2*)w, (struct FxBand2bScratch_fxband2bplacer2*)&sc);
    fx_orbit64b_place_r5(ctl, (struct FxOrbit64bWork_fxorbit64bplacer5*)w, (struct FxOrbit64bScratch_fxorbit64bplacer5*)&sc);
    fx_mz_place(ctl, w, &sc);
    fx_motes128e_place_r1(ctl, (struct FxMotes128eWork_fxmotes128eplacer1*)w, (struct FxMotes128eScratch_fxmotes128eplacer1*)&sc);
    for (i = 0; i < ((FxTargets*)ctl)->nb; i++) {
        w->idx = i;
        w->cur = w->tgt[i];
        fn_800A5828(model_get_index(((FxTargets*)ctl)->b[i]), (f32*)&sz);
        if (sz.x < sz.z) {
            f = sz.z / 40.0f;
        } else {
            f = sz.x / 40.0f;
        }
        ctl->pos = w->cur;
        ctl->rx = 0;
        ctl->ry = 0;
        ctl->rz = 0;
        ctl->scale.x = f;
        ctl->scale.y = f;
        ctl->scale.z = f;
        fx_beam_mtx(ctl);
        PSMTXCopy(ctl->full, w->view);
        fx_disc_draw_n1(ctl, (struct FxDiscDrawWork_fxdiscdrawr1_fxdiscdrawn1*)w, (struct FxDiscDrawScratch_fxdiscdrawr1_fxdiscdrawn1*)&sc);
        fx_orbit64_draw_r5((FxWaveHost230*)ctl, (struct FxOrbit64DrawWork_fxorbit64drawr2_fxorbit64drawr5*)w, (struct FxOrbit64Scratch_fxorbit64drawr2_fxorbit64drawr5*)&sc);
        fx_swarm128f_draw_r4((FxWaveHost230*)ctl, (struct FxSwarm128fWork_fxswarm128fdrawr4*)w, (struct FxSwarm128fScratch_fxswarm128fdrawr4*)&sc);
        fx_mz_draw(ctl, w, &sc);
    }
    gfx_queue_tex_capture(3, ot, 0);
    if (w->stage >= 0) {
        l = w->light;
        if (w->stage >= 5) {
            ctl->running = 1;
        }
        if (w->stage < 5) {
            l += w->light_rate;
            if (w->light_max <= l) {
                l = w->light_max;
            }
        } else if (0xFFFF <= w->stage) {
            l -= w->light_rate;
            if (l <= 0) {
                l = 0;
                ctl->running = 0;
            }
        }
        w->light = l;
        if (w->stage >= 2) {
            w->s274c += w->r2750;
        }
        if (w->stage >= 3) {
            w->tc0 += w->rc4;
            if (w->tc0 >= 0x4000) {
                w->tc0 = 0x4000;
            }
        }
        for (i = 0; i < 48; i++) {
            if (w->s2724 != 0 && w->p48[i] < 0) {
                w->p48[i] = 0x4000;
            } else if (w->stage < 2) {
                w->p48[i] = w->r2728 + w->r272c * w->frame + w->p48[i];
            }
            if (w->stage < 1) {
                if (w->p48[i] >= 0x4000) {
                    w->p48[i] -= 0x4000;
                    w->l48[i] = 1;
                }
            } else if (w->stage < 2 && w->p48[i] >= 0x2000) {
                w->p48[i] = 0x2000;
                w->l48[i] = 2;
            }
        }
    }
    if (w->stage >= 1) {
        if (w->stage < 0xFFFF) {
            w->tF8 += w->rFC;
            if (w->tF8 >= 0x4000) {
                w->tF8 = 0x4000;
            }
            if (w->stage >= 5) {
                w->tF8 = 0x8000;
            }
        } else {
            w->tF8 -= w->rFC * 2;
            if (w->tF8 < 0) {
                w->tF8 = 0;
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
        for (i = 0; i < 40; i += 2) {
            w->p40[i] += w->r2408;
            if (w->p40[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->p40[i] -= 0x4000;
                    w->l40[i]++;
                } else {
                    w->p40[i] = 0x4000;
                }
            }
            w->p40[i + 1] += w->r2408;
            if (w->p40[i + 1] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->p40[i + 1] -= 0x4000;
                    w->l40[i + 1]++;
                } else {
                    w->p40[i + 1] = 0x4000;
                }
            }
        }
    }
    w->frame++;
}
