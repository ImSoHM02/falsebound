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
    FxMbScratch sc;
    Vec a;
    Vec b;
    GfxOT* ot;
    s32 i;
    s32 l;
    f32 fa;
    f32 fb;

    ot = fn_800A1998();
    w->src = ctl->src;
    w->b = ctl->dst;
    if (w->stage < 1) {
        w->a = ctl->src;
    }
    PSVECSubtract(&w->b, &w->a, &w->dir);
    sc.len = PSVECMag(&w->dir);
    a = w->a;
    b = w->b;
    fx_beam_aim(ctl, &a, &b);
    ctl->pos = w->b;
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    fx_beam_mtx(ctl);
    PSMTXCopy(ctl->full, w->view);
    fa = (w->dir.x * (f32)w->tc0) / 16384.0f;
    sc.pos.x = w->a.x + fa;
    fb = w->f273c * fn_800A99F4(w->tc0 * 4);
    sc.pos.y = w->a.y + ((w->dir.y * (f32)w->tc0) / 16384.0f) + fb;
    sc.pos.z = w->a.z + ((w->dir.z * (f32)w->tc0) / 16384.0f);
    fx_band2b_place(ctl, (struct FxBand2bWork*)w, (struct FxBand2bScratch*)&sc);
    fx_orbit64b_place_r3(ctl, (struct FxOrbit64bWork_fxorbit64bplacer3*)w, (struct FxOrbit64bScratch_fxorbit64bplacer3*)&sc);
    fx_mb_place(ctl, w, &sc);
    fx_motes128e_place(ctl, (struct FxMotes128eWork*)w, (struct FxMotes128eScratch*)&sc);
    fx_disc_draw_r1((struct FxOrbView*)ctl, (struct FxDiscDrawWork_fxdiscdrawr1*)w, (struct FxDiscDrawScratch_fxdiscdrawr1*)&sc);
    fx_orbit64_draw_r2((FxWaveHost230*)ctl, (struct FxOrbit64DrawWork_fxorbit64drawr2*)w, (struct FxOrbit64Scratch_fxorbit64drawr2*)&sc);
    fx_swarm128g_draw((FxWaveHost230*)ctl, (struct FxSwarm128fWork_fxswarm128gdraw*)w, (struct FxSwarm128fScratch_fxswarm128gdraw*)&sc);
    fx_mb_draw(ctl, w, &sc);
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
                w->t7c = 0;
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
        for (i = 0; i < 64; i += 2) {
            w->p64[i] += w->r2408;
            if (w->p64[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->p64[i] -= 0x4000;
                    w->l64[i]++;
                } else {
                    w->p64[i] = 0x4000;
                }
            }
            w->p64[i + 1] += w->r2408;
            if (w->p64[i + 1] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->p64[i + 1] -= 0x4000;
                    w->l64[i + 1]++;
                } else {
                    w->p64[i + 1] = 0x4000;
                }
            }
        }
    }
    w->frame++;
}
