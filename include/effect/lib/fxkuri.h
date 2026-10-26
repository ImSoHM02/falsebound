/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The effect of Kuriboh's special attack (z034, src/effect/lib/kuri): a variant of the eight-chain effect (b006, b013;
 * FxChain8Top) whose chains run from the source to the target points in turn, with a mote grid along the chains and,
 * from stage 5, 80 spark pairs and 80 two-layer motes drawn once per target (each target with its own matrix), plus
 * a full-screen fade (FxFadeWork, fx_fade_init_p1) that follows the chain part. The controller is FxSlfCtl
 * (fxslf.h). The module's controller (0x30C bytes) is followed by FxKuriWork (0x1DDC bytes) and the fade state.
 */
#ifndef EFFECT_LIB_FXKURI_H
#define EFFECT_LIB_FXKURI_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxKuriWork {
    /* 0x0000 */ GameTexBuf* tex[6];
    /* 0x0018 */ s32 w18;
    /* 0x001C */ s32 tick;
    /* 0x0020 */ s32 stage;    /* 5 from the finale, 0xFFFE/0xFFFF while it ends, 0x10000 when it is over */
    /* 0x0024 */ s32 count;    /* number of chains (8) */
    /* 0x0028 */ Vec from[8];  /* start point of each chain (the source when the chain restarts) */
    /* 0x0088 */ u8 pad88[0x94 - 0x88];
    /* 0x0094 */ s32 on[8];
    /* 0x00B4 */ Vec bpos[6];  /* the target points (taken on the first frame) */
    /* 0x00FC */ Vec dst;      /* the first-frame target point */
    /* 0x0108 */ s32 cur;      /* the target whose matrix the per-target draws use */
    /* 0x010C */ s32 w10c;
    /* 0x0110 */ s32 w110;
    /* 0x0114 */ s32 w114;
    /* 0x0118 */ s32 w118;
    /* 0x011C */ s32 w11c;
    /* 0x0120 */ s32 grow[8];
    /* 0x0140 */ s32 rate_c;
    /* 0x0144 */ s32 prog_c[8][8];
    /* 0x0244 */ s32 ring_step;
    /* 0x0248 */ u8 pad248[0x2A8 - 0x248];
    /* 0x02A8 */ f32 width[2];
    /* 0x02B0 */ f32 taper[8];
    /* 0x02D0 */ f32 grow_k;
    /* 0x02D4 */ u8 col[11][3];
    /* 0x02F5 */ u8 pad2f5[3];
    /* the mote grid: 8 x 32 */
    /* 0x02F8 */ Vec start[8][32];
    /* 0x0EF8 */ s32 prog[8][32];
    /* 0x12F8 */ s16 lap[8][32];
    /* 0x14F8 */ s32 rate_g;
    /* 0x14FC */ s32 g14fc;
    /* 0x1500 */ s32 spin;
    /* 0x1504 */ f32 k1504[6];
    /* 0x151C */ u8 col_g[4];
    /* 0x1520 */ s32 cells;
    /* 0x1524 */ f32 tex_w;
    /* 0x1528 */ f32 tex_h;
    /* 0x152C */ s16 tx[4];
    /* 0x1534 */ s16 ty[4];
    /* 0x153C */ s16 tw[4];
    /* 0x1544 */ s16 th[4];
    /* the 80 spark pairs */
    /* 0x154C */ Vec start2[80];
    /* 0x190C */ s32 prog2[80];
    /* 0x1A4C */ s16 lap2[80];
    /* 0x1AEC */ f32 flick2;   /* non-zero: odd frames halve the alphas */
    /* 0x1AF0 */ s32 rate2;
    /* 0x1AF4 */ s32 step2;
    /* 0x1AF8 */ s32 g1af8;
    /* 0x1AFC */ s32 g1afc;
    /* 0x1B00 */ f32 r2;       /* sphere radius */
    /* 0x1B04 */ f32 size2;
    /* 0x1B08 */ f32 k1b08;
    /* 0x1B0C */ f32 k1b0c;
    /* 0x1B10 */ u8 col2[4];   /* the fourth byte is the largest alpha */
    /* 0x1B14 */ f32 tw2;
    /* 0x1B18 */ f32 th2;
    /* 0x1B1C */ s16 cx2;
    /* 0x1B1E */ s16 cy2;
    /* 0x1B20 */ s16 cw2;
    /* 0x1B22 */ s16 ch2;
    /* 0x1B24 */ Mtx mtx[3];   /* per target (the original writes target i's matrix here for every target: a fourth
                                * target would land on prog3) */
    /* the 80 two-layer motes */
    /* 0x1BB4 */ s32 prog3[80];
    /* 0x1CF4 */ s16 lap3[80];
    /* 0x1D94 */ s32 rate3;
    /* 0x1D98 */ s32 step3;
    /* 0x1D9C */ s32 g1d9c;
    /* 0x1DA0 */ s32 spin3;
    /* 0x1DA4 */ f32 r3;
    /* 0x1DA8 */ f32 size3;
    /* 0x1DAC */ f32 k1dac;
    /* 0x1DB0 */ f32 k1db0;
    /* 0x1DB4 */ u8 col3[8];   /* layer 1 colour and alpha, layer 2 colour and largest alpha */
    /* the light */
    /* 0x1DBC */ s32 light_ph;
    /* 0x1DC0 */ s32 light_lv;
    /* 0x1DC4 */ s32 light_slot;
    /* 0x1DC8 */ s32 light_flags;
    /* 0x1DCC */ u8 lr;
    /* 0x1DCD */ u8 lg;
    /* 0x1DCE */ u8 lb;
    /* 0x1DCF */ u8 pad1dcf;
    /* 0x1DD0 */ Vec light_pos;
} FxKuriWork; /* size 0x1DDC */

/* The step's scratch on the stack (0x2954 bytes; the views of fx_chain_draw_r2 and fx_grid4x96_*_r2 are parts of it). */
typedef struct FxKuriScratch {
    /* 0x0000 */ u8 pad0[0x20];
    /* 0x0020 */ Vec pts[8][8];       /* chain points */
    /* 0x0320 */ f32 size[8][8][2];
    /* 0x0520 */ u8 col[8][8][3];
    /* 0x05E0 */ Vec gpts[8][32];     /* mote grid */
    /* 0x11E0 */ f32 gsize[8][32];
    /* 0x15E0 */ u8 galpha[8][32];
    /* 0x16E0 */ Vec pair[80][2];     /* spark pairs (relative to their start) */
    /* 0x1E60 */ f32 pair_size[80];
    /* 0x1FA0 */ u8 pair_alpha[80];
    /* 0x1FF0 */ Vec mote[80];        /* two-layer motes (relative to the target) */
    /* 0x23B0 */ Vec mote2[80];
    /* 0x2770 */ f32 mote_size[80];
    /* 0x28B0 */ u8 mote_a1[80];
    /* 0x2900 */ u8 mote_a2[80];
    /* 0x2950 */ u8 pad2950[4];
} FxKuriScratch;

/* The fade's scratch: the source point, the grown screen rectangle, the screen rectangle and the alpha. */
typedef struct FxKuriFadeScratch {
    /* 0x00 */ Vec src;
    /* 0x0C */ Vec grown[4];
    /* 0x3C */ Vec screen[4];
    /* 0x6C */ u8 alpha;
} FxKuriFadeScratch;

struct FxFadeWork;
struct FxSlfCtl;
struct FxChainWork_fxchaindrawr2;
struct FxChainScratch_fxchaindrawr2;
struct FxGrid4Work_fxgrid4x96placer2;
struct FxGrid4Scratch_fxgrid4x96placer2;
struct FxGrid4Work_fxgrid4x96drawr2;
struct FxGrid4Scratch_fxgrid4x96drawr2;

static void fx_chain_draw_r2(FxOrbView* view3d, struct FxChainWork_fxchaindrawr2* w, struct FxChainScratch_fxchaindrawr2* s);
static void fx_grid4x96_place_r2(void* unused, struct FxGrid4Work_fxgrid4x96placer2* w,
                                 struct FxGrid4Scratch_fxgrid4x96placer2* s);
static void fx_grid4x96_draw_r2(FxOrbView* view3d, struct FxGrid4Work_fxgrid4x96drawr2* w,
                                struct FxGrid4Scratch_fxgrid4x96drawr2* s);

static s32 fx_kuri_init(struct FxSlfCtl* ctl, s32 cmd, FxKuriWork* w);
static void fx_kuri_step(struct FxWaveCtl* ctl, s32 cmd, FxKuriWork* w);
static void fx_kuri_chain_place(struct FxSlfCtl* ctl, FxKuriWork* w, FxKuriScratch* s);
static void fx_kuri_pairs_place(struct FxSlfCtl* ctl, FxKuriWork* w, FxKuriScratch* s);
static void fx_kuri_pairs_draw(struct FxSlfCtl* ctl, FxKuriWork* w, FxKuriScratch* s);
static void fx_kuri_motes_place(struct FxSlfCtl* ctl, FxKuriWork* w, FxKuriScratch* s);
static void fx_kuri_orbs_draw(struct FxSlfCtl* ctl, FxKuriWork* w, FxKuriScratch* s);
static void fx_kuri_fade_update(struct FxSlfCtl* ctl, s32 cmd, struct FxFadeWork* w);
static void fx_kuri_fade_place(struct FxSlfCtl* ctl, struct FxFadeWork* w, FxKuriFadeScratch* s);
static void fx_kuri_fade_draw(FxWaveHost230* host, struct FxFadeWork* w, FxKuriFadeScratch* s);

#endif /* EFFECT_LIB_FXKURI_H */
