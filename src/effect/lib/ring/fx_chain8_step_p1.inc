/* Copied from fx_chain8_step: same code, other callee/type names. */
/*
 * One frame of the eight-chain effect of b006 and b013 (the b001 family's chain step with eight chains and a grid
 * of 8 x 32 motes): moves the end point to the host's, restarts every idle chain at the source, places and draws the
 * chains, the mote grid and (from stage 5) the 128 pairs, the motes and the orbs on a scratch area on the stack,
 * lights the scene (fading the light in from stage 5 and out when the effect closes) and advances the state: the
 * chain growth (it wraps), the progress of every ring and of the mote grid, and the finale's two 128-mote groups.
 * At stage 0xFFFF the effect closes; with both groups done the stage is 0x10000 and the effect is over.
 */
struct FxChainWork_fxchainplacer4;
struct FxChainScratch_fxchainplacer4;
struct FxGrid4Work_fxgrid4x96placer1;
struct FxGrid4Scratch_fxgrid4x96placer1;
struct FxPairs128Work_fxpairs128placer1;
struct FxPairs128Scratch_fxpairs128placer1;
struct FxMotes128bWork_fxmotes128bplacer1;
struct FxMotes128bScratch_fxmotes128bplacer1;
struct FxChainWork_fxchaindrawr1;
struct FxChainScratch_fxchaindrawr1;
struct FxGrid4Work_fxgrid4x96drawr1;
struct FxGrid4Scratch_fxgrid4x96drawr1;
struct FxPairs128DrawWork_fxpairs128drawr3;
struct FxPairs128DrawScratch_fxpairs128drawr3;
struct FxOrbs3Work_fxorbs3drawr1;
struct FxOrbs3Scratch_fxorbs3drawr1;
static void fx_chain_place_r4(void* unused, struct FxChainWork_fxchainplacer4* w, struct FxChainScratch_fxchainplacer4* s);
static void fx_grid4x96_place_r1(void* unused, struct FxGrid4Work_fxgrid4x96placer1* w, struct FxGrid4Scratch_fxgrid4x96placer1* s);
static void fx_pairs128_place_r1(void* unused, struct FxPairs128Work_fxpairs128placer1* w, struct FxPairs128Scratch_fxpairs128placer1* s);
static void fx_motes128b_place_r1(void* unused, struct FxMotes128bWork_fxmotes128bplacer1* w, struct FxMotes128bScratch_fxmotes128bplacer1* s);
static void fx_chain_draw_r1(FxOrbView* view3d, struct FxChainWork_fxchaindrawr1* w, struct FxChainScratch_fxchaindrawr1* s);
static void fx_grid4x96_draw_r1(FxOrbView* view3d, struct FxGrid4Work_fxgrid4x96drawr1* w, struct FxGrid4Scratch_fxgrid4x96drawr1* s);
static void fx_pairs128_draw_r3(FxWaveHost230* host, struct FxPairs128DrawWork_fxpairs128drawr3* w, struct FxPairs128DrawScratch_fxpairs128drawr3* s);
static void fx_orbs3_draw_r1(FxOrbView* view3d, struct FxOrbs3Work_fxorbs3drawr1* w, struct FxOrbs3Scratch_fxorbs3drawr1* s);

/* the start points of the chain bodies' scratch area (8 chains of 8 points at +0x20) */
typedef struct FxChain8Scr {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ Vec pts[8][8];
} FxChain8Scr;

static void fx_chain8_step_p1(FxWaveCtl* ctl, s32 unused, FxChain8Top* w)
{
    u8 sc[0x2E68];
    u8* scp = sc;
    GfxOT* ot;
    s32 i;
    s32 g;
    s32 k;
    s32 fin;
    s32 done;
    s32 fin3;
    u32 u;

    ot = gfx_get_ot();
    fin = 0;
    done = 0;
    w->dst = ctl->dst;
    for (i = 0; i < w->count; i++) {
        if (w->prog_c[i][0] <= 0) {
            w->org[i] = ctl->src;
        }
        PSVECSubtract(&w->dst, &w->org[i], &w->dir);
    }
    fx_chain_place_r4(ctl, (struct FxChainWork_fxchainplacer4*)w, (struct FxChainScratch_fxchainplacer4*)sc);
    fx_grid4x96_place_r1(ctl, (struct FxGrid4Work_fxgrid4x96placer1*)w, (struct FxGrid4Scratch_fxgrid4x96placer1*)sc);
    if (w->stage >= 5) {
        fx_pairs128_place_r1(ctl, (struct FxPairs128Work_fxpairs128placer1*)w, (struct FxPairs128Scratch_fxpairs128placer1*)sc);
        fx_motes128b_place_r1(ctl, (struct FxMotes128bWork_fxmotes128bplacer1*)w, (struct FxMotes128bScratch_fxmotes128bplacer1*)sc);
    }
    fx_chain_draw_r1((FxOrbView*)ctl, (struct FxChainWork_fxchaindrawr1*)w, (struct FxChainScratch_fxchaindrawr1*)sc);
    fx_grid4x96_draw_r1((FxOrbView*)ctl, (struct FxGrid4Work_fxgrid4x96drawr1*)w, (struct FxGrid4Scratch_fxgrid4x96drawr1*)sc);
    if (w->stage >= 5) {
        fx_pairs128_draw_r3((FxWaveHost230*)ctl, (struct FxPairs128DrawWork_fxpairs128drawr3*)w, (struct FxPairs128DrawScratch_fxpairs128drawr3*)sc);
        fx_orbs3_draw_r1((FxOrbView*)ctl, (struct FxOrbs3Work_fxorbs3drawr1*)w, (struct FxOrbs3Scratch_fxorbs3drawr1*)sc);
    }
    if (w->stage < 0x10000) {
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
        col.r = (w->lr * w->light_lv) / 16384;
        col.g = (w->lg * w->light_lv) / 16384;
        col.b = (w->lb * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    for (i = 0; i < w->count; i++) {
        w->grow[i] += w->rate_c;
        if (0x8000 <= w->grow[i]) {
            w->grow[i] -= 0x8000;
        }
    }
    for (g = 0; g < w->count; g++) {
        if (w->prog_c[g][0] > 0) {
            for (u = 0; u < 32; u++) {
                w->prog[g][u] += w->rate_g;
                if (w->prog[g][u] >= 0x4000) {
                    if (w->prog_c[g][0] >= 0x4000) {
                        w->prog[g][u] = 0x4000;
                    } else {
                        w->prog[g][u] -= 0x4000;
                    }
                    w->start[g][u] = ((FxChain8Scr*)scp)->pts[g][(s32)u % 4];
                }
            }
        }
    }
    for (g = 0; g < w->count; g++) {
        for (k = 0; k < 8; k++) {
            w->prog_c[g][k] += w->rate_c;
            if (k == 0) {
                if (0x8000 <= w->prog_c[g][k]) {
                    w->prog_c[g][k] = 0x8000;
                }
            } else if (0x4000 <= w->prog_c[g][k]) {
                w->prog_c[g][k] = 0x4000;
            }
        }
        if (w->stage < 0xFFFE && 0x8000 <= w->prog_c[g][0]) {
            w->org[g] = ctl->src;
            w->prog_c[g][0] = 0;
            for (k = 1; k < 8; k++) {
                w->prog_c[g][k] = (k * -w->ring_step) / 8;
            }
            for (u = 0; u < 32; u++) {
                w->prog[g][u] = ((s32)(u * -0x4000)) / 32;
            }
        }
    }
    if (w->stage >= 5) {
        ctl->running = 1;
        if (0xFFFF <= w->stage) {
            ctl->running = 0;
        }
        if (0xFFFF <= w->stage) {
            w->light_ph = 2;
        } else if (w->light_ph == 0) {
            w->light_ph = 1;
        }
        for (i = 0; i < 128; i++) {
            if (0xFFFF <= w->stage && w->prog2[i] < 0) {
                w->prog2[i] = 0x4000;
            } else {
                w->prog2[i] = w->prog2[i] + (w->step2 * w->tick + w->rate2);
            }
            if (w->prog2[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog2[i] -= 0x4000;
                    w->start2[i] = w->dst;
                    w->lap2[i] += 1;
                } else {
                    fin++;
                    w->prog2[i] = 0x4000;
                }
            }
        }
        if (fin == 128) {
            done = 1;
        }
        fin3 = 0;
        for (i = 0; i < 128; i++) {
            if (0xFFFF <= w->stage && w->prog3[i] < 0) {
                w->prog3[i] = 0x4000;
            } else {
                w->prog3[i] = w->prog3[i] + (w->step3 * w->tick + w->rate3);
            }
            if (w->prog3[i] > 0x4000) {
                if (w->stage < 0xFFFF) {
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
        w->stage = 0x10000;
        ctl->running = 0;
    }
}
