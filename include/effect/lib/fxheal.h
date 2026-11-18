/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The healing aura of z273 (src/effect/lib/support_aura/fx_heal_*; healing and revival monsters and cards, handbook 4.4), a
 * sibling of the support aura (fxsupport_aura.h, same controller FxSupCtl and entry function): drawn round every target of the
 * second mask in turn, scaled by the target's model size / 20: a flat disc of 4 bands of 32 quads, a textured wall of 2
 * x 16 quads that rises out of a ring of 17 points, 48 sparkles that rise round the target and 32 streaks that climb in
 * pairs of points. The start argument (fx_arg) picks the colour of the disc and the wall and the sparkle's cell in the
 * atlas: 0 blue, 1 yellow, 2 red, 3 violet. FxHealWork is the work area (+0x30C of the controller; the
 * started-but-never-run double 256 cloud follows at +0x288), FxHealScratch the scratch of fx_heal_update.
 */
#ifndef EFFECT_LIB_FXHEAL_H
#define EFFECT_LIB_FXHEAL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <effect/lib/fxsupport_aura.h>

typedef struct FxHealWork {
    /* 0x000 */ GameTexBuf* tex[4];   /* (unused), wall, sparkle and streak atlas, (unused) */
    /* 0x010 */ u8 pad10[4];
    /* 0x014 */ Vec bpos[6];          /* attachment points of the second mask's targets */
    /* 0x05C */ Vec pos;              /* the current target's point on the ground */
    /* 0x068 */ f32 size;             /* the current target's model size / 20 */
    /* 0x06C */ s32 stage;            /* 1: wall rises and sparkles run, 0xFFFF: closing, 0x10000: over */
    /* 0x070 */ s32 k70;
    /* 0x074 */ s32 frame;
    /* 0x078 */ s32 level;            /* alpha level, 0x4000 = full; falls by `fade` from stage 0xFFFF on */
    /* 0x07C */ s32 fade;
    /* disc: 5 rings of 33 points, 4 bands */
    /* 0x080 */ s32 grow;
    /* 0x084 */ s32 grow_rate;
    /* 0x088 */ f32 radius;
    /* 0x08C */ f32 step;
    /* 0x090 */ u8 dc0[4];
    /* 0x094 */ u8 dc1[4];
    /* wall: a ring of 17 points, three heights */
    /* 0x098 */ s32 wall;
    /* 0x09C */ s32 wall_rate;
    /* 0x0A0 */ s32 kA0;
    /* 0x0A4 */ f32 wall_r;
    /* 0x0A8 */ f32 wall_h;
    /* 0x0AC */ f32 kAC;
    /* 0x0B0 */ f32 kB0;
    /* 0x0B4 */ u8 cr[2];
    /* 0x0B6 */ u8 cg[2];
    /* 0x0B8 */ u8 cb[2];
    /* 0x0BA */ u8 ca[2];
    /* 0x0BC */ s16 tw;
    /* 0x0BE */ s16 th;
    /* 0x0C0 */ s16 u0;
    /* 0x0C2 */ s16 v0;
    /* 0x0C4 */ s16 du;
    /* 0x0C6 */ s16 dv;
    /* sparkles: 48 */
    /* 0x0C8 */ s32 mprog[48];
    /* 0x188 */ s32 mrate;
    /* 0x18C */ s32 mspin;
    /* 0x190 */ s32 mwob;
    /* 0x194 */ s32 mturn;
    /* 0x198 */ f32 mheight;
    /* 0x19C */ f32 mrad;
    /* 0x1A0 */ f32 mrad2;
    /* 0x1A4 */ f32 msize;
    /* 0x1A8 */ f32 mgrow;
    /* 0x1AC */ f32 mwsize;
    /* 0x1B0 */ u8 mc[4];
    /* 0x1B4 */ s16 tex_w;
    /* 0x1B6 */ s16 tex_h;
    /* 0x1B8 */ s16 tx;
    /* 0x1BA */ s16 ty;
    /* 0x1BC */ s16 txw;
    /* 0x1BE */ s16 txh;
    /* streaks: 32 */
    /* 0x1C0 */ s32 sprog[32];
    /* 0x240 */ s32 srate;
    /* 0x244 */ s32 slen;             /* progress between the two points of a streak */
    /* 0x248 */ f32 ssize;
    /* 0x24C */ f32 swsize;
    /* 0x250 */ f32 sheight;
    /* 0x254 */ f32 srad;
    /* 0x258 */ f32 swob;
    /* 0x25C */ u8 sc[4];
    /* 0x260 */ s16 stex_w;
    /* 0x262 */ s16 stex_h;
    /* 0x264 */ s16 stx;
    /* 0x266 */ s16 sty;
    /* 0x268 */ s16 stxw;
    /* 0x26A */ s16 stxh;
    /* 0x26C */ u8 pad26c[0x288 - 0x26C];
} FxHealWork; /* size 0x288; FxDual256Work follows */

typedef struct FxHealScratch {
    /* 0x000 */ Vec disc[5][33];
    /* 0x7BC */ u8 da[2];
    /* 0x7BE */ u8 pad7be[2];
    /* 0x7C0 */ Vec ring[17];
    /* 0x88C */ f32 h[3];
    /* 0x898 */ u8 wa[2];
    /* 0x89A */ u8 pad89a[2];
    /* 0x89C */ Vec mpos[48];
    /* 0xADC */ f32 msz[48];
    /* 0xB9C */ u8 ma[48];
    /* 0xBCC */ Vec spos[32][2];
    /* 0xECC */ f32 ssz[32];
    /* 0xF4C */ u8 sa[32];
    /* 0xF6C */ u8 padf6c[4];
} FxHealScratch; /* size 0xF70 (the update frame: sc at 0xE0, int-to-float temporaries from 0x1050) */

static s32 fx_heal_init(FxSupCtl* ctl, s32 cmd, FxHealWork* w);
static void fx_heal_update(void* arg, s32 cmd, FxHealWork* w);
static void fx_heal_disc_place(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s);
static void fx_heal_disc_draw(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s);
static void fx_heal_wall_place(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s);
static void fx_heal_wall_draw(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s);
static void fx_heal_motes_place(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s);
static void fx_heal_motes_draw(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s);
static void fx_heal_streaks_place(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s);
static void fx_heal_streaks_draw(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s);

#endif /* EFFECT_LIB_FXHEAL_H */
