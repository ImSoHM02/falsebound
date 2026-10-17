/*
 * One frame of the funnel effect's second part in b002: as fx_fn_update2 (the work area has a loop counter and
 * three points inserted at +0x14, everything behind sits 0x28 bytes higher), but before stage 2 the
 * sparks, streams, swarms and the first part of the draws run three times, once per point of the list
 * (the origin is that point), and only the four draws that do not need the model run in the loop.
 */
struct FxFn40Work_fxfunnelorbs40r1;
struct FxFnWork_fxfunnelorbsr1;
struct FxOrbit64Work_fxorbit64placer1;
struct FxModel8Work_fxmodel8mtxr1;
struct FxModel8Scratch_fxmodel8mtxr1;
struct FxWaveCtl_fxmodel8mtxr1;
struct FxSwarm40DrawWork_fxswarm40drawr1;
struct FxSwarm128fWork_fxswarm128fdrawr1;
struct FxOrbit64DrawWork_fxorbit64drawr1;
struct FxFnScreenDrawWork_fxfnscreendrawr1;
static void fx_funnel_orbs40_r1(void* unused, struct FxFn40Work_fxfunnelorbs40r1* w, FxFn40Scratch* s);
static void fx_funnel_orbs_r1(void* unused, struct FxFnWork_fxfunnelorbsr1* w, FxFnScratch* s);
static void fx_orbit64_place_r1(void* unused, struct FxOrbit64Work_fxorbit64placer1* w, FxOrbit64Scratch* s);
static void fx_model8_mtx_r1(struct FxWaveCtl_fxmodel8mtxr1* ctl, struct FxModel8Work_fxmodel8mtxr1* w, struct FxModel8Scratch_fxmodel8mtxr1* s);
static void fx_swarm40_draw_r1(FxWaveHost230* host, struct FxSwarm40DrawWork_fxswarm40drawr1* w, FxFn40Scratch* s);
static void fx_swarm128f_draw_r1(FxWaveHost230* host, struct FxSwarm128fWork_fxswarm128fdrawr1* w, FxSwarm128fScratch* s);
static void fx_orbit64_draw_r1(FxWaveHost230* host, struct FxOrbit64DrawWork_fxorbit64drawr1* w, FxOrbit64Scratch* s);
static void fx_fnscreen_draw_r1(void* unused, struct FxFnScreenDrawWork_fxfnscreendrawr1* w, FxFnScreenScratch* s);

typedef struct FxFnUpd2bWork {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ s32 j;
    /* 0x0018 */ Vec pt[3];
    /* 0x003C */ Vec center;
    /* 0x0048 */ Vec dst;
    /* 0x0054 */ u8 pad2c[0x64 - 0x54];
    /* 0x0064 */ s32 frame;
    /* 0x0068 */ s32 stage;
    /* 0x006C */ Vec p44;
    /* 0x0078 */ u8 pad50[0xA4 - 0x78];
    /* 0x00A4 */ s32 t7c;
    /* 0x00A8 */ s32 r80;
    /* 0x00AC */ u8 pad84[0xB4 - 0xAC];
    /* 0x00B4 */ s32 t8c;
    /* 0x00B8 */ s32 r90;
    /* 0x00BC */ s16 f94;
    /* 0x00BE */ u8 pad96[2];
    /* 0x00C0 */ s32 t98;
    /* 0x00C4 */ u8 pad9c[0xEC - 0xC4];
    /* 0x00EC */ s32 prog64[64];
    /* 0x01EC */ s32 laps[64];
    /* 0x02EC */ s32 rate64;
    /* 0x02F0 */ u8 pad2c8[0x484 - 0x2F0];
    /* 0x0484 */ Vec org8[8];
    /* 0x04E4 */ u8 pad4bc[0x994 - 0x4E4];
    /* 0x0994 */ s32 prog8[8];
    /* 0x09B4 */ s32 rate8;
    /* 0x09B8 */ u8 pad990[0x9C0 - 0x9B8];
    /* 0x09C0 */ Vec pos40[40];
    /* 0x0BA0 */ s32 prog40[40];
    /* 0x0C40 */ u8 padc18[4];
    /* 0x0C44 */ s32 rate40;
    /* 0x0C48 */ u8 padc20[0xC94 - 0xC48];
    /* 0x0C94 */ Vec pos128[128];
    /* 0x1294 */ s32 prog128[128];
    /* 0x1494 */ u8 pad146c[0x1598 - 0x1494];
    /* 0x1598 */ s32 rate128;
} FxFnUpd2bWork;

typedef struct FxFnOrbScratch_r1 {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ Vec origin;
#ifdef TARGET_PC
    /* 0x0010 */ u8 pad10[0x2CF8 - 0x10]; /* PC: the callees' views reach 0x2CF8; the console frame has that room as padding */
#else
    /* 0x0010 */ u8 pad10[0x2CE0 - 0x10];
#endif
} FxFnOrbScratch_r1;

static void fx_fn_update2_r1(FxWaveCtl* ctl, s32 unused, FxFnUpd2bWork* w)
{
    FxFnOrbScratch_r1 sc;
    FxFnOrbScratch_r1* sp = &sc;
    GfxOT* ot;
    s32 fin;
    s32 done;
    s32 i;

    ot = fn_800A1998();
    fin = 0;
    if (w->stage < 2) {
        for (w->j = 0; w->j < 3; w->j++) {
            w->p44 = ctl->src;
            w->center = ctl->src;
            w->dst = ctl->dst;
            sp->origin = w->pt[w->j];
            gfx_queue_tex_capture(3, ot, -1);
            fx_funnel_orbs40_r1(ctl, (struct FxFn40Work_fxfunnelorbs40r1*)w, (FxFn40Scratch*)sp);
            fx_funnel_orbs_r1(ctl, (struct FxFnWork_fxfunnelorbsr1*)w, (FxFnScratch*)sp);
            fx_swarm40_draw_r1((FxWaveHost230*)ctl, (struct FxSwarm40DrawWork_fxswarm40drawr1*)w, (FxFn40Scratch*)sp);
            fx_swarm128f_draw_r1((FxWaveHost230*)ctl, (struct FxSwarm128fWork_fxswarm128fdrawr1*)w, (FxSwarm128fScratch*)sp);
        }
    } else {
        w->p44 = ctl->src;
        w->center = ctl->src;
        w->dst = ctl->dst;
        sp->origin = w->dst;
        gfx_queue_tex_capture(3, ot, -1);
        fx_funnel_orbs40_r1(ctl, (struct FxFn40Work_fxfunnelorbs40r1*)w, (FxFn40Scratch*)sp);
        fx_funnel_orbs_r1(ctl, (struct FxFnWork_fxfunnelorbsr1*)w, (FxFnScratch*)sp);
        fx_orbit64_place_r1(ctl, (struct FxOrbit64Work_fxorbit64placer1*)w, (FxOrbit64Scratch*)sp);
        fx_model8_mtx_r1((struct FxWaveCtl_fxmodel8mtxr1*)ctl, (struct FxModel8Work_fxmodel8mtxr1*)w, (struct FxModel8Scratch_fxmodel8mtxr1*)sp);
        fx_swarm40_draw_r1((FxWaveHost230*)ctl, (struct FxSwarm40DrawWork_fxswarm40drawr1*)w, (FxFn40Scratch*)sp);
        fx_swarm128f_draw_r1((FxWaveHost230*)ctl, (struct FxSwarm128fWork_fxswarm128fdrawr1*)w, (FxSwarm128fScratch*)sp);
        fx_orbit64_draw_r1((FxWaveHost230*)ctl, (struct FxOrbit64DrawWork_fxorbit64drawr1*)w, (FxOrbit64Scratch*)sp);
        fx_fnscreen_draw_r1(ctl, (struct FxFnScreenDrawWork_fxfnscreendrawr1*)w, (FxFnScreenScratch*)sp);
    }
    gfx_queue_tex_capture(3, ot, 0);
    for (i = 0; i < 40; i++) {
        w->prog40[i] += w->rate40;
        if (w->prog40[i] >= 0x4000) {
            if (w->stage == 1) {
                w->prog40[i] = 0x4000;
            } else if (w->stage < 0xFFFF) {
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
            } else if (w->stage < 0xFFFF) {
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
            if (w->stage < 0xFFFF) {
                w->t7c = 0x4000;
            } else {
                w->t7c -= w->r80;
                if (w->t7c < 0) {
                    w->t7c = 0;
                }
            }
        }
    }
    if (w->stage >= 2) {
        for (i = 0; i < 64; i++) {
            w->prog64[i] += w->rate64;
            if (w->prog64[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog64[i] -= 0x4000;
                    w->laps[i]++;
                } else {
                    w->prog64[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 2) {
        if (w->stage < 0xFFFF) {
            w->t8c += w->r90;
            if (w->t8c > 0x4000) {
                w->t8c = 0x4000;
                w->f94 = 1;
            }
        } else {
            w->t8c = 0x4000;
            w->t98 += w->r90 / 4;
            if (w->t98 >= 0x4000) {
                w->t98 = 0x4000;
            }
        }
    }
    done = 0;
    if (w->stage >= 2) {
        for (i = 0; i < 8; i++) {
            w->prog8[i] += w->rate8;
            if (w->prog8[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog8[i] -= 0x4000;
                    w->org8[i] = ctl->dst;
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
    if (w->stage >= 2 && w->stage < 0xFFFF) {
        ctl->running = 1;
    }
    w->frame++;
    if (fin == 2) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}
