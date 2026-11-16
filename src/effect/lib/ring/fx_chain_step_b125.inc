/* fx_chain_step for b125: the same code, calling b125's copy of the pairs draw (fx_pairs128_draw_r6). */
/*
 * One frame of the chain effect of the b001 family: moves the end point to the host's, restarts every idle
 * chain at the source, places and draws the chains, the 4 x 96 mote grid and (from stage 5) the 128 pairs, the
 * motes and the orbs on a scratch area on the stack, lights the scene (fading the light in from stage 5 and out
 * when the effect closes) and advances the state: the chain growth, the progress of every band and of the mote
 * grid, and the finale's two 128-mote groups. At stage 0xFFFF the effect closes; with both groups done the
 * stage is 0x10000 and the effect is over.
 */
struct FxPairs128Work;
struct FxPairs128Scratch;
struct FxPairs128DrawWork;
struct FxPairs128DrawScratch;
struct FxPairs128DrawR6Work;
struct FxPairs128DrawR6Scratch;
struct FxMotes128bWork;
struct FxMotes128bScratch;
struct FxGrid4Work;
struct FxGrid4Scratch;
static void fx_pairs128_place(void* unused, struct FxPairs128Work* w, struct FxPairs128Scratch* s);
static void fx_pairs128_draw_r6(FxWaveHost230* host, struct FxPairs128DrawR6Work* w, struct FxPairs128DrawR6Scratch* s);
static void fx_motes128b_place(void* unused, struct FxMotes128bWork* w, struct FxMotes128bScratch* s);
static void fx_grid4x96_place(void* unused, struct FxGrid4Work* w, struct FxGrid4Scratch* s);
static void fx_grid4x96_draw(FxOrbView* view3d, struct FxGrid4Work* w, struct FxGrid4Scratch* s);

static void fx_chain_step_b125(FxWaveCtl* ctl, s32 unused, FxChainTop* w)
{
    u8 scratch[0x36D8];
    u8* scratch_p = scratch;
    GfxOT* ot;
    s32 i;
    s32 chain;
    s32 k;
    s32 finished;
    s32 done;
    s32 fin3;

    ot = gfx_get_ot();
    finished = 0;
    done = 0;
    w->dst = ctl->dst;
    for (i = 0; i < 4; i++) {
        if (w->grow[i] <= 0) {
            w->org[i] = ctl->src;
        }
        PSVECSubtract(&w->dst, &w->org[i], &w->dir);
    }
    fx_chain_place(ctl, (FxChainWork*)w, (FxChainScratch*)scratch);
    fx_grid4x96_place(ctl, (struct FxGrid4Work*)w, (struct FxGrid4Scratch*)scratch);
    if (w->stage >= 5) {
        fx_pairs128_place(ctl, (struct FxPairs128Work*)w, (struct FxPairs128Scratch*)scratch);
        fx_motes128b_place(ctl, (struct FxMotes128bWork*)w, (struct FxMotes128bScratch*)scratch);
    }
    fx_chain_draw((FxOrbView*)ctl, (FxChainWork*)w, (FxChainScratch*)scratch);
    fx_grid4x96_draw((FxOrbView*)ctl, (struct FxGrid4Work*)w, (struct FxGrid4Scratch*)scratch);
    if (w->stage >= 5) {
        fx_pairs128_draw_r6((FxWaveHost230*)ctl, (struct FxPairs128DrawR6Work*)w, (struct FxPairs128DrawR6Scratch*)scratch);
        fx_orbs3_draw((FxOrbView*)ctl, (FxOrbs3Work*)w, (FxOrbs3Scratch*)scratch);
    }
    if (w->stage < FX_STAGE_DONE) {
        HSD_LightPointDesc desc = { 0.99f, 3.5f, 2 };
        GXColor col;

        w->light_pos = w->dst;
        if (w->light_ph == 1) {
            if (w->light_lv <= 0x4000) {
                w->light_lv += 0x1000;
                if (w->light_lv >= 0x4000) {
                    w->light_lv = 0x4000;
                }
            }
        } else if (w->light_ph == 2) {
            if (w->light_lv >= 0) {
                w->light_lv -= 0x300;
                if (w->light_lv <= 0) {
                    w->light_lv = 0;
                    w->light_ph = 0;
                }
            }
        }
        col.r = (w->light_r * w->light_lv) / 16384;
        col.g = (w->light_g * w->light_lv) / 16384;
        col.b = (w->light_b * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    for (i = 0; i < w->count; i++) {
        if (w->on[i] != 0) {
            w->grow[i] += w->rate_c;
            if (0x8000 <= w->grow[i]) {
                w->grow[i] = 0x8000;
            }
        }
    }
    for (chain = 0; chain < w->count; chain++) {
        if (w->on[chain] != 0) {
            for (k = 0; k < 16; k++) {
                w->prog_c[chain][k] += w->rate_c;
                if (k == 0) {
                    if (0x8000 <= w->prog_c[chain][k]) {
                        w->prog_c[chain][k] = 0x8000;
                    }
                } else if (0x4000 <= w->prog_c[chain][k]) {
                    w->prog_c[chain][k] = 0x4000;
                }
            }
        }
    }
    for (chain = 0; chain < w->count; chain++) {
        if (w->on[chain] != 0) {
            for (k = 0; k < 96; k++) {
                w->prog[chain][k] += w->rate_g;
                if (0x4000 <= w->prog[chain][k]) {
                    if (0x4000 <= w->prog_c[chain][0]) {
                        w->prog[chain][k] = 0x4000;
                    } else {
                        w->prog[chain][k] -= 0x4000;
                    }
                    w->start[chain][k] = ((FxChainScratch*)scratch_p)->pts[chain][0];
                }
            }
        }
    }
    if (w->stage >= 5) {
        ctl->running = 1;
        if (FX_STAGE_END <= w->stage) {
            ctl->running = 0;
        }
        if (FX_STAGE_END <= w->stage) {
            w->light_ph = 2;
        } else if (w->light_ph == 0) {
            w->light_ph = 1;
        }
        for (i = 0; i < 128; i++) {
            if (FX_STAGE_END <= w->stage && w->prog2[i] < 0) {
                w->prog2[i] = 0x4000;
            } else {
                w->prog2[i] += w->step2 * w->tick + w->rate2;
            }
            if (w->prog2[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog2[i] -= 0x4000;
                    w->start2[i] = w->dst;
                    w->lap2[i] += 1;
                } else {
                    finished++;
                    w->prog2[i] = 0x4000;
                }
            }
        }
        if (finished == 128) {
            done = 1;
        }
        fin3 = 0;
        for (i = 0; i < 128; i++) {
            if (FX_STAGE_END <= w->stage && w->prog3[i] < 0) {
                w->prog3[i] = 0x4000;
            } else {
                w->prog3[i] += w->step3 * w->tick + w->rate3;
            }
            if (w->prog3[i] > 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog3[i] -= 0x4000;
                    w->lap3[i] += 1;
                } else {
                    fin3++;
                    w->prog3[i] = 0x4000;
                }
            }
        }
        if (fin3 == 128) {
            done++;
        }
    }
    w->tick++;
    if (done == 2) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}
