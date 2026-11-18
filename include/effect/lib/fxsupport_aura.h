/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The support aura of z261 (src/effect/lib/support_aura; the common effect of support monsters and cards, handbook 4.4): drawn
 * round every target of the second mask in turn, scaled by that target's model size: a flat disc of 4 coloured bands on
 * the ground, 8 rings that rise and fade one after the other, a textured dome of 8 x 10 quads, and 60 sparkles that
 * spiral up round the target. FxSupWork is the work area (+0x30C of the controller), FxSupScratch the per-frame
 * scratch of fx_sup_update. The start argument (fx_arg) picks the colour set of the disc, the rings and the dome and
 * the sparkle's cell in the texture: 0 orange-red, 1 yellow, 2 green, 3 violet. The double 256 cloud (+0x280 of the
 * work area, fx_dual256_init_z261) is started but never run: only its source point follows the first target.
 */
#ifndef EFFECT_LIB_FXSUPPORT_AURA_H
#define EFFECT_LIB_FXSUPPORT_AURA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* The controller as these effects use it (FxOrb64Ctl's target masks plus FxWaveCtl's transform). */
typedef struct FxSupCtl {
    /* 0x000 */ s32 frame;
    /* 0x004 */ s32 a[6];  /* model slots of the first target mask */
    /* 0x01C */ s32 b[6];  /* model slots of the second target mask */
    /* 0x034 */ s32 nb;
    /* 0x038 */ Vec src;   /* attachment point of a[0] */
    /* 0x044 */ Vec p2;    /* attachment point of b[0] */
    /* 0x050 */ Vec dir;   /* p2 - src */
    /* 0x05C */ Vec dirs;  /* dir scaled by t / 65536 */
    /* 0x068 */ Vec src0;  /* first-frame copies */
    /* 0x074 */ Vec p20;
    /* 0x080 */ Vec dir0;
    /* 0x08C */ u8 pad8c[0x20C - 0x8C];
    /* 0x20C */ Vec pos;
    /* 0x218 */ Vec scale;
    /* 0x224 */ s32 rx;
    /* 0x228 */ s32 ry;
    /* 0x22C */ s32 rz;
    /* 0x230 */ Mtx view;
    /* 0x260 */ Mtx base;
    /* 0x290 */ Mtx full;
    /* 0x2C0 */ s32 t;
    /* 0x2C4 */ u32 flags;
    /* 0x2C8 */ s32 done;
    /* 0x2CC */ s32 running;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
} FxSupCtl; /* size 0x30C */

typedef struct FxSupWork {
    /* 0x000 */ GameTexBuf* tex[4];   /* (unused), (unused), sparkle atlas, dome */
    /* 0x010 */ u8 pad10[4];
    /* 0x014 */ Vec bpos[6];          /* attachment points of the second mask's targets */
    /* 0x05C */ Vec pos;              /* the current target's point on the ground */
    /* 0x068 */ s32 cur;              /* the current target */
    /* 0x06C */ s32 blend;            /* mode of prim_set_blend_mode for the disc, the rings and the dome */
    /* 0x070 */ s32 stage;            /* 1: rings run, 2: dome grows, 3: rings stop, 0xFFFE/0xFFFF: closing, 0x10000: over */
    /* 0x074 */ s32 k74;
    /* 0x078 */ s32 frame;
    /* 0x07C */ s32 level;            /* alpha level, 0x4000 = full; falls by `fade` from stage 0xFFFF on */
    /* 0x080 */ s32 fade;
    /* 0x084 */ f32 size;             /* the current target's model size / 30 */
    /* disc: 5 rings of 17 points, 4 bands */
    /* 0x088 */ s32 grow;
    /* 0x08C */ s32 grow_rate;
    /* 0x090 */ f32 radius;
    /* 0x094 */ f32 step;
    /* 0x098 */ u8 dc0[4];
    /* 0x09C */ u8 dc1[4];
    /* rings: 8 rings of 3 x 17 points */
    /* 0x0A0 */ s32 rprog[8];
    /* 0x0C0 */ s32 rrate;
    /* 0x0C4 */ f32 rheight;
    /* 0x0C8 */ f32 rradius;
    /* 0x0CC */ f32 rstep;
    /* 0x0D0 */ u8 rc0[4];
    /* 0x0D4 */ u8 rc1[4];
    /* dome: 9 x 11 points */
    /* 0x0D8 */ s32 dome;
    /* 0x0DC */ s32 dome_rate;
    /* 0x0E0 */ s32 kE0;
    /* 0x0E4 */ f32 dome_r;
    /* 0x0E8 */ f32 dome_h;
    /* 0x0EC */ f32 kEC;
    /* 0x0F0 */ f32 kF0;
    /* 0x0F4 */ u8 cr[2];
    /* 0x0F6 */ u8 cg[2];
    /* 0x0F8 */ u8 cb[2];
    /* 0x0FA */ u8 ca[2];
    /* 0x0FC */ s16 tw;
    /* 0x0FE */ s16 th;
    /* 0x100 */ s16 u0;
    /* 0x102 */ s16 v0;
    /* 0x104 */ s16 du;
    /* 0x106 */ s16 dv;
    /* sparkles: 60 */
    /* 0x108 */ s32 mprog[60];
    /* 0x1F8 */ s32 mrate;
    /* 0x1FC */ s32 mspin;
    /* 0x200 */ s32 mwob;
    /* 0x204 */ s32 mturn;
    /* 0x208 */ f32 k208;
    /* 0x20C */ f32 mrad;
    /* 0x210 */ f32 mrad2;
    /* 0x214 */ f32 msize;
    /* 0x218 */ f32 mgrow;
    /* 0x21C */ f32 mwsize;
    /* 0x220 */ u8 mc[4];
    /* 0x224 */ s16 tex_w;
    /* 0x226 */ s16 tex_h;
    /* 0x228 */ s16 tx;
    /* 0x22A */ s16 ty;
    /* 0x22C */ s16 txw;
    /* 0x22E */ s16 txh;
    /* a part that only counts (nothing draws it) */
    /* 0x230 */ s32 kc[2];
    /* 0x238 */ s32 kc_rate;
    /* 0x23C */ s32 k23C;
    /* 0x240 */ f32 k240;
    /* 0x244 */ f32 k244;
    /* 0x248 */ f32 k248;
    /* 0x24C */ f32 k24C;
    /* 0x250 */ f32 k250;
    /* 0x254 */ u8 k254[4];
    /* 0x258 */ s16 k258[6];
    /* 0x264 */ u8 pad264[0x280 - 0x264];
} FxSupWork; /* size 0x280; FxDual256Work follows */

typedef struct FxSupScratch {
    /* 0x0000 */ Vec disc[5][17];
    /* 0x03FC */ u8 da[2];
    /* 0x03FE */ u8 pad3fe[2];
    /* 0x0400 */ Vec rings[8][3][17];
    /* 0x1720 */ u8 ra[2];
    /* 0x1722 */ u8 pad1722[2];
    /* 0x1724 */ Vec dome[9][11];
    /* 0x1BC8 */ u8 pad1bc8[0x1BEC - 0x1BC8];
    /* 0x1BEC */ u8 doa[2];
    /* 0x1BEE */ u8 pad1bee[2];
    /* 0x1BF0 */ Vec mpos[60];
    /* 0x1EC0 */ f32 msz[60];
    /* 0x1FB0 */ u8 ma[60];
    /* 0x1FEC */ u8 pad1fec[0x2028 - 0x1FEC];
} FxSupScratch; /* size 0x2028 (the update frame: sc at 0xE0, int-to-float temporaries from 0x2108) */

static s32 fx_sup_init(FxSupCtl* ctl, s32 cmd, FxSupWork* w);
static void fx_sup_update(void* arg, s32 cmd, FxSupWork* w);
static void fx_sup_disc_place(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s);
static void fx_sup_disc_draw(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s);
static void fx_sup_rings_place(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s);
static void fx_sup_rings_draw(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s);
static void fx_sup_dome_place(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s);
static void fx_sup_dome_draw(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s);
static void fx_sup_motes_place(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s);
static void fx_sup_motes_draw(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s);

#endif /* EFFECT_LIB_FXSUPPORT_AURA_H */
