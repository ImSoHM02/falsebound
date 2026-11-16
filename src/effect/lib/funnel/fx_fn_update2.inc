/*
 * One frame of the funnel effect (b000 and six siblings), second part: takes the source and target points,
 * places the sparks, the orbiting streams and the model shells and draws them (the depth slot is first
 * cleared with -1 and reset to 0 afterwards), then advances the progress of everything: sparks and orbs restart
 * at the source (stage 1 holds them at the end, closing stops them), the streams and the shells count
 * laps, and from stage 2 the first helix runs. The "all shells finished" test counts 8 but is compared with 2
 * (a bug of the original: the effect ends through stage 0x10000 set elsewhere).
 */
typedef struct FxFnUpd2Work {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ Vec center;
    /* 0x0020 */ Vec dst;
    /* 0x002C */ u8 pad2c[0x3C - 0x2C];
    /* 0x003C */ s32 frame;
    /* 0x0040 */ s32 stage;
    /* 0x0044 */ Vec src;
    /* 0x0050 */ u8 pad50[0x7C - 0x50];
    /* 0x007C */ s32 fade_prog;
    /* 0x0080 */ s32 fade_rate;
    /* 0x0084 */ u8 pad84[0x8C - 0x84];
    /* 0x008C */ s32 grow_prog;
    /* 0x0090 */ s32 grow_rate;
    /* 0x0094 */ s16 grown;
    /* 0x0096 */ u8 pad96[2];
    /* 0x0098 */ s32 close_prog;
    /* 0x009C */ u8 pad9c[0xC4 - 0x9C];
    /* 0x00C4 */ s32 prog64[64];
    /* 0x01C4 */ s32 laps[64];
    /* 0x02C4 */ s32 rate64;
    /* 0x02C8 */ u8 pad2c8[0x45C - 0x2C8];
    /* 0x045C */ Vec org8[8];
    /* 0x04BC */ u8 pad4bc[0x96C - 0x4BC];
    /* 0x096C */ s32 prog8[8];
    /* 0x098C */ s32 rate8;
    /* 0x0990 */ u8 pad990[0x998 - 0x990];
    /* 0x0998 */ Vec pos40[40];
    /* 0x0B78 */ s32 prog40[40];
    /* 0x0C18 */ u8 padc18[4];
    /* 0x0C1C */ s32 rate40;
    /* 0x0C20 */ u8 padc20[0xC6C - 0xC20];
    /* 0x0C6C */ Vec pos128[128];
    /* 0x126C */ s32 prog128[128];
    /* 0x146C */ u8 pad146c[0x1570 - 0x146C];
    /* 0x1570 */ s32 rate128;
} FxFnUpd2Work;

typedef struct FxFnOrbScratch {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ Vec origin;
#ifdef TARGET_PC
    /* 0x0010 */ u8 pad10[0x2CF8 - 0x10]; /* PC: the callees' views reach 0x2CF8; the console frame has that room as padding */
#else
    /* 0x0010 */ u8 pad10[0x2CE0 - 0x10];
#endif
} FxFnOrbScratch;

static void fx_fn_update2(FxWaveCtl* ctl, s32 unused, FxFnUpd2Work* w)
{
    FxFnOrbScratch sc;
    FxFnOrbScratch* sp = &sc;
    GfxOT* ot;
    s32 fin;
    s32 done;
    s32 i;

    ot = gfx_get_ot();
    fin = 0;
    w->src = ctl->src;
    w->center = ctl->src;
    w->dst = ctl->dst;
    if (w->stage < 2) {
        sp->origin = w->center;
    } else {
        sp->origin = w->dst;
    }
    gfx_queue_tex_capture(3, ot, -1);
    fx_funnel_orbs40(ctl, (FxFn40Work*)w, (FxFn40Scratch*)sp);
    fx_funnel_orbs(ctl, (FxFnWork*)w, (FxFnScratch*)sp);
    fx_orbit64_place(ctl, (FxOrbit64Work*)w, (FxOrbit64Scratch*)sp);
    fx_fnmodel8_mtx(ctl, (FxFnModel8Work*)w, (FxFnModel8Scratch*)sp);
    fx_swarm40_draw((FxWaveHost230*)ctl, (FxSwarm40DrawWork*)w, (FxFn40Scratch*)sp);
    fx_swarm128f_draw((FxWaveHost230*)ctl, (FxSwarm128fWork*)w, (FxSwarm128fScratch*)sp);
    fx_orbit64_draw((FxWaveHost230*)ctl, (FxOrbit64DrawWork*)w, (FxOrbit64Scratch*)sp);
    fx_fnscreen_draw(ctl, (FxFnScreenDrawWork*)w, (FxFnScreenScratch*)sp);
    gfx_queue_tex_capture(3, ot, 0);
    for (i = 0; i < 40; i++) {
        w->prog40[i] += w->rate40;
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
        w->prog128[i] += w->rate128;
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
        /* a one-pass loop (probably a loop over a part count that is 1 in this library) */
        for (i = 0; i < 1; i++) {
            if (w->stage < FX_STAGE_END) {
                w->fade_prog = 0x4000;
            } else {
                w->fade_prog -= w->fade_rate;
                if (w->fade_prog < 0) {
                    w->fade_prog = 0;
                }
            }
        }
    }
    if (w->stage >= 2) {
        for (i = 0; i < 64; i++) {
            w->prog64[i] += w->rate64;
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
            w->grow_prog += w->grow_rate;
            if (w->grow_prog > 0x4000) {
                w->grow_prog = 0x4000;
                w->grown = 1;
            }
        } else {
            w->grow_prog = 0x4000;
            w->close_prog += w->grow_rate / 4;
            if (w->close_prog >= 0x4000) {
                w->close_prog = 0x4000;
            }
        }
    }
    done = 0;
    if (w->stage >= 2) {
        for (i = 0; i < 8; i++) {
            w->prog8[i] += w->rate8;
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
