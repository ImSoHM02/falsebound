/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "motes burst" effects (src/effect/lib/mb, b096, b151 and the modules that share its bodies): a beam of
 * orbiting motes with a shell of 16 rings of 33 points round the first target, two swarms of motes, a disc and
 * a set of bands. FxMbWork is the main work area (at +0x30C of the controller; the flare part follows at +0x27AC and
 * a third, never-updated part at +0x2860). Only the fields that the bodies in src/effect/lib/mb use are named.
 */
#ifndef EFFECT_LIB_FXMB_H
#define EFFECT_LIB_FXMB_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxMbWork {
    /* 0x0000 */ GameTexBuf* tex[5];
    /* 0x0014 */ Vec a;            /* the beam's start (follows the source until the effect ends) */
    /* 0x0020 */ Vec b;            /* the beam's end */
    /* 0x002C */ Vec dir;          /* b - a */
    /* 0x0038 */ s32 w38;
    /* 0x003C */ s32 frame;
    /* 0x0040 */ s32 stage;        /* 1..6 while it runs, 0xFFFF starts the end */
    /* 0x0044 */ Vec src;          /* the source point of this frame */
    /* 0x0050 */ s32 n50;
    /* 0x0054 */ s32 n54;
    /* 0x0058 */ f32 f58;
    /* 0x005C */ f32 f5c;
    /* 0x0060 */ u8 pad60[0x6C - 0x60];
    /* 0x006C */ f32 f6c;
    /* 0x0070 */ f32 f70;
    /* 0x0074 */ s32 n74;
    /* 0x0078 */ f32 f78;
    /* 0x007C */ s32 t7c;          /* end progress of the beam */
    /* 0x0080 */ s32 r80;          /* its rate */
    /* 0x0084 */ u8 col84[4];
    /* 0x0088 */ u8 col88[4];
    /* 0x008C */ s32 mode;        /* non-zero: the shell uses the additive blend */
    /* 0x0090 */ Mtx view;         /* the controller's full matrix of this frame */
    /* 0x00C0 */ s32 tc0;          /* progress of the first band */
    /* 0x00C4 */ s32 rc4;
    /* 0x00C8 */ s32 tc8;          /* fade of the shell */
    /* 0x00CC */ s32 rcc;
    /* 0x00D0 */ f32 ta[16][33];   /* the shell's ring points: x of the outer edge, y, x of the inner edge, y */
    /* 0x0910 */ f32 tb[16][33];
    /* 0x1150 */ f32 tc[16][33];
    /* 0x1990 */ f32 td[16][33];
    /* 0x21D0 */ s32 s21d0;        /* wobble phase of the shell */
    /* 0x21D4 */ s32 m21d4;
    /* 0x21D8 */ s32 r21d8;
    /* 0x21DC */ f32 f21dc;        /* radius of the shell at progress 1 */
    /* 0x21E0 */ f32 f21e0;
    /* 0x21E4 */ s32 s21e4;        /* growth of the shell */
    /* 0x21E8 */ s32 m21e8;
    /* 0x21EC */ s32 r21ec;
    /* 0x21F0 */ u8 shell_col[4];  /* the fourth byte is the largest alpha */
    /* 0x21F4 */ u8 ramp[17];      /* alpha of the 16 rings (and the one that closes them) */
    /* 0x2205 */ u8 pad2205[3];
    /* 0x2208 */ s32 p64[64];
    /* 0x2308 */ s32 l64[64];
    /* 0x2408 */ s32 r2408;
    /* 0x240C */ s32 n240c;
    /* 0x2410 */ f32 f2410;
    /* 0x2414 */ f32 f2414;
    /* 0x2418 */ u8 c2418[4];
    /* 0x241C */ s32 w241c;
    /* 0x2420 */ s32 p128[128];
    /* 0x2620 */ s16 l128[128];
    /* 0x2720 */ f32 f2720;
    /* 0x2724 */ s32 s2724;
    /* 0x2728 */ s32 r2728;
    /* 0x272C */ s32 r272c;
    /* 0x2730 */ s32 n2730;
    /* 0x2734 */ s32 n2734;
    /* 0x2738 */ f32 f2738;
    /* 0x273C */ f32 f273c;
    /* 0x2740 */ f32 f2740;
    /* 0x2744 */ f32 f2744;
    /* 0x2748 */ f32 f2748;
    /* 0x274C */ s32 s274c;
    /* 0x2750 */ s32 r2750;
    /* 0x2754 */ f32 f2754;
    /* 0x2758 */ u8 b2758;
    /* 0x2759 */ u8 b2759;
    /* 0x275A */ u8 b275a;
    /* 0x275B */ u8 light;         /* current light level */
    /* 0x275C */ u8 light_max;
    /* 0x275D */ u8 light_rate;
    /* 0x275E */ u8 pad275e[2];
    /* 0x2760 */ s32 n2760;
    /* 0x2764 */ f32 f2764;
    /* 0x2768 */ f32 f2768;
    /* 0x276C */ s16 cx[8];        /* texture cells of the mote sprites: x0[4], y0[4] */
    /* 0x277C */ s16 cw[8];        /* and their widths and heights */
    /* 0x278C */ s32 n278c;
    /* 0x2790 */ s32 n2790;
    /* 0x2794 */ s32 n2794;
    /* 0x2798 */ s32 n2798;
    /* 0x279C */ u8 b279c[3];
    /* 0x279F */ u8 pad279f[0x27AC - 0x279F];
} FxMbWork; /* size 0x27AC */

/*
 * The third part of the motes burst modules (at +0x2860, 0x12D8 bytes): 256 motes with their own sprite cells. The
 * original initialises it and only ever reads its stage and sets its attachment points; its step and draw are not
 * in the module.
 */
typedef struct FxMcWork {
    /* 0x0000 */ GameTexBuf* tex[3];
    /* 0x000C */ s32 stage;
    /* 0x0010 */ s32 w10;
    /* 0x0014 */ s32 w14;
    /* 0x0018 */ u8 pad18[0x24 - 0x18];
    /* 0x0024 */ Vec p1;          /* the second attachment point of the first target */
    /* 0x0030 */ Vec p2;          /* and the third */
    /* 0x003C */ u8 pad3c[0x84 - 0x3C];
    /* 0x0084 */ s32 n84;
    /* 0x0088 */ u8 pad88[0xC88 - 0x88];
    /* 0x0C88 */ s32 prog[256];
    /* 0x1088 */ s16 lap[256];
    /* 0x1288 */ f32 f1288;
    /* 0x128C */ s32 n128c;
    /* 0x1290 */ s32 n1290;
    /* 0x1294 */ s32 n1294;
    /* 0x1298 */ s32 n1298;
    /* 0x129C */ f32 f129c;
    /* 0x12A0 */ f32 f12a0;
    /* 0x12A4 */ f32 f12a4;
    /* 0x12A8 */ u8 col[4];
    /* 0x12AC */ s32 n12ac;
    /* 0x12B0 */ f32 f12b0;
    /* 0x12B4 */ f32 f12b4;
    /* 0x12B8 */ s16 cx[8];
    /* 0x12C8 */ s16 cw[8];
} FxMcWork; /* size 0x12D8 */

/* fx_mc_init (lib/mb/fx_mc_init.inc) has no prototype here: the modules declare it after their .init pragma, since it
 * is compiled after _unresolved in .init (CodeWarrior binds a function's section at its first declaration). */

/* The per-frame scratch of the update: the beam length, the position of the first band, the origin of the shell (+0x124),
 * then whatever the swarm and band bodies put in it (the callees see it through their own types). */
typedef struct FxMbScratch {
    /* 0x000 */ f32 len;
    /* 0x004 */ Vec pos;
    /* 0x010 */ u8 pad10[0x124 - 0x10];
    /* 0x124 */ Vec org;
    /* 0x130 */ u8 pad130[0x2604 - 0x130];
} FxMbScratch; /* size 0x2604 */

struct FxBand2bWork;
struct FxBand2bScratch;
struct FxOrbit64bWork_fxorbit64bplacer3;
struct FxOrbit64bScratch_fxorbit64bplacer3;
struct FxMotes128eWork;
struct FxMotes128eScratch;
struct FxOrbView;
struct FxDiscDrawWork_fxdiscdrawr1;
struct FxDiscDrawScratch_fxdiscdrawr1;
struct FxOrbit64DrawWork_fxorbit64drawr2;
struct FxOrbit64Scratch_fxorbit64drawr2;
struct FxSwarm128fWork_fxswarm128gdraw;
struct FxSwarm128fScratch_fxswarm128gdraw;
static void fx_band2b_place(void* unused, struct FxBand2bWork* w, struct FxBand2bScratch* s);
static void fx_orbit64b_place_r3(void* unused, struct FxOrbit64bWork_fxorbit64bplacer3* w, struct FxOrbit64bScratch_fxorbit64bplacer3* s);
static void fx_motes128e_place(void* unused, struct FxMotes128eWork* w, struct FxMotes128eScratch* s);
static void fx_disc_draw_r1(struct FxOrbView* view3d, struct FxDiscDrawWork_fxdiscdrawr1* w, void* sv);
static void fx_orbit64_draw_r2(FxWaveHost230* host, struct FxOrbit64DrawWork_fxorbit64drawr2* w, struct FxOrbit64Scratch_fxorbit64drawr2* s);
static void fx_swarm128g_draw(FxWaveHost230* host, struct FxSwarm128fWork_fxswarm128gdraw* w, struct FxSwarm128fScratch_fxswarm128gdraw* s);
static void fx_mb_place(FxWaveCtl* ctl, FxMbWork* w, FxMbScratch* s);
static void fx_mb_draw(void* unused, FxMbWork* w, FxMbScratch* s);
static void fx_mb_update(FxWaveCtl* ctl, s32 unused, FxMbWork* w);

/* fx_mb_init (b096, b151) is declared by its modules after the .init pragma (it follows _unresolved in .init). */
static s32 fx_mb_init_p1(FxWaveCtl* ctl, s32 cmd, FxMbWork* w);

#endif /* EFFECT_LIB_FXMB_H */
