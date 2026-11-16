/*
 * Second part of the Ra effects (z164, z182): fx_fn_update2 with fixed rates and a second source point. The work
 * area keeps the source (+0x14), a point the entry function takes from the first target's second attachment point
 * (+0x20) and the target (+0x2C); before stage 2 the sparks start at the source and the second set at that point,
 * afterwards both at the target. Places and draws the parts, then advances them as fx_fn_update2 does (sparks
 * 0x480, orbs 0x487, streams 0x480, shells 0x300 per frame; the helix fades by 0x400, the screen pass rises by
 * 0x1000). The "all shells finished" test counts 8 but is compared with 2, as in fx_fn_update2.
 */
typedef struct FxFnOrbScratch_ra {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ Vec origin;
    /* 0x0010 */ Vec origin2;
#ifdef TARGET_PC
    /* 0x001C */ u8 pad1c[0x2D10 - 0x1C]; /* PC: room for the callees' views (the console frame has padding there) */
#else
    /* 0x001C */ u8 pad1c[0x2CF0 - 0x1C];
#endif
} FxFnOrbScratch_ra;

static void fx_fn_update2_ra(FxWaveCtl* ctl, s32 unused, FxFnUpd2Work_ra* w)
{
    FxFnOrbScratch_ra sc;
    FxFnOrbScratch_ra* sp = &sc;
    GfxOT* ot;
    s32 fin;
    s32 done;
    s32 i;

    ot = gfx_get_ot();
    fin = 0;
    w->p50 = ctl->src;
    w->center = ctl->src;
    w->dst = ctl->dst;
    if (w->stage < 2) {
        sp->origin = w->center;
        sp->origin2 = w->src2;
    } else {
        sp->origin = w->dst;
        sp->origin2 = w->dst;
    }
    gfx_queue_tex_capture(3, ot, -1);
    fx_funnel_orbs40_ra(ctl, (struct FxFn40Work_ra*)w, (struct FxFn40Scratch_ra*)sp);
    fx_funnel_orbs_ra(ctl, (struct FxFnWork_ra*)w, (struct FxFnScratch_ra*)sp);
    fx_orbit64_place_ra(ctl, (struct FxOrbit64Work_ra*)w, (struct FxOrbit64Scratch_ra*)sp);
    fx_fnmodel8_mtx_ra(ctl, (struct FxFnModel8Work_ra*)w, (struct FxFnModel8Scratch_ra*)sp);
    fx_swarm40_draw_ra((FxWaveHost230*)ctl, (struct FxSwarm40DrawWork_ra*)w, (struct FxFn40Scratch_ra*)sp);
    fx_swarm128f_draw_ra((FxWaveHost230*)ctl, (struct FxSwarm128fWork_ra*)w, (struct FxSwarm128fScratch_ra*)sp);
    fx_orbit64_draw_ra((FxWaveHost230*)ctl, (struct FxOrbit64DrawWork_ra*)w, (struct FxOrbit64Scratch_ra*)sp);
    fx_fnscreen_draw_ra(ctl, (struct FxFnScreenDrawWork_ra*)w, (struct FxFnScreenScratch_ra*)sp);
    gfx_queue_tex_capture(3, ot, 0);
    for (i = 0; i < 40; i++) {
        w->prog40[i] += 0x480;
        if (w->prog40[i] >= 0x4000) {
            if (w->stage == 1) {
                w->prog40[i] = 0x4000;
            } else if (w->stage < FX_STAGE_END) {
                w->prog40[i] -= 0x4000;
                w->pos40[i] = sp->origin;
            } else {
                w->prog40[i] = 0x4000;
            }
        }
    }
    for (i = 0; i < 128; i++) {
        w->prog128[i] += 0x487;
        if (w->prog128[i] >= 0x4000) {
            if (w->stage == 1) {
                w->prog128[i] = 0x4000;
            } else if (w->stage < FX_STAGE_END) {
                w->prog128[i] -= 0x4000;
                w->pos128[i] = sp->origin;
            } else {
                w->prog128[i] = 0x4000;
            }
        }
    }
    if (w->stage >= 2) {
        /* a one-pass loop, as in fx_fn_update2 */
        for (i = 0; i < 1; i++) {
            if (w->stage < FX_STAGE_END) {
                w->t68 = 0x4000;
            } else {
                w->t68 -= 0x400;
                if (w->t68 < 0) {
                    w->t68 = 0;
                }
            }
        }
    }
    if (w->stage >= 2) {
        for (i = 0; i < 64; i++) {
            w->prog64[i] += 0x480;
            if (w->prog64[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog64[i] -= 0x4000;
                    w->laps[i]++;
                } else {
                    w->prog64[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 2) {
        if (w->stage < FX_STAGE_END) {
            w->t6c += 0x1000;
            if (w->t6c > 0x4000) {
                w->t6c = 0x4000;
                w->f70 = 1;
            }
        } else {
            w->t6c = 0x4000;
            w->t74 += 0x400;
            if (w->t74 >= 0x4000) {
                w->t74 = 0x4000;
            }
        }
    }
    done = 0;
    if (w->stage >= 2) {
        for (i = 0; i < 8; i++) {
            w->prog8[i] += 0x300;
            if (w->prog8[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog8[i] -= 0x4000;
                    w->org8[i] = w->dst;
                } else {
                    done++;
                    w->prog8[i] = 0x4000;
                }
            }
        }
    }
    if (done == 8) {
        fin = 1;
    }
    if (w->stage >= 2 && w->stage < FX_STAGE_END) {
        ctl->running = 1;
    }
    w->frame++;
    if (fin == 2) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}
