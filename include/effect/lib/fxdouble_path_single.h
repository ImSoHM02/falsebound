/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The single-stream variant of the double path effects (b141 and b150; src/effect/lib/double_path_single): three rings of motes
 * that fly from the controller's start point to one end point (256 motes, ring A), 128 that start at the end point
 * and 256 sparks that trail off it (like fxdouble_path.h, whose bodies they copy). FxDP1Work is the effect's work area (at
 * +0x30C of the controller; the 0x2BDC bytes are followed by a second effect state), FxDPathScratch (fxdouble_path.h) the
 * per-frame scratch of the step.
 */
#ifndef EFFECT_LIB_FXDOUBLE_PATH_SINGLE_H
#define EFFECT_LIB_FXDOUBLE_PATH_SINGLE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxDP1Work {
    /* 0x0000 */ GameTexBuf* tex[3];  /* mote sprite, spark sprite, atlas sprite */
    /* 0x000C */ u8 pad0c[0x18 - 0xC];
    /* 0x0018 */ Vec end;             /* the end point of the streams (the controller's second point, every frame) */
    /* 0x0024 */ Vec dir;
    /* 0x0030 */ Vec src;
    /* 0x003C */ s32 flags;
    /* 0x0040 */ s32 frame;
    /* 0x0044 */ s32 stage;           /* 0xFFFF: stopping, 0x10000: over */
    /* 0x0048 */ s32 stage2;
    /* 0x004C */ s32 mode;            /* radius profile of the motes, as in fx_motes64_place */
    /* 0x0050 */ s32 n;
    /* ring A: 256 motes from the start point to `end` */
    /* 0x0054 */ Vec start[256];
    /* 0x0C54 */ s32 prog[256];
    /* 0x1054 */ s32 rate;
    /* 0x1058 */ f32 kR;
    /* 0x105C */ f32 kS;
    /* 0x1060 */ f32 kT;
    /* 0x1064 */ f32 kU;
    /* 0x1068 */ s16 atlas[6];
    /* 0x1074 */ u8 col[4];
    /* 0x1078 */ u8 col2[4];
    /* 0x107C */ f32 f107c;
    /* ring B: 128 motes that start at `end` */
    /* 0x1080 */ Vec org_b[128];
    /* 0x1680 */ s32 prog_b[128];
    /* 0x1880 */ s16 live_b[128];
    /* 0x1980 */ f32 flicker;
    /* 0x1984 */ s32 rate_b;
    /* 0x1988 */ s32 step_b;
    /* 0x198C */ s32 w198c;
    /* 0x1990 */ s32 orbs256_spin;
    /* 0x1994 */ f32 radius;
    /* 0x1998 */ f32 size_base;
    /* 0x199C */ f32 size_swing;
    /* 0x19A0 */ f32 size_wobble;
    /* 0x19A4 */ u8 col_b[4];
    /* 0x19A8 */ f32 orbs256_tex_w;
    /* 0x19AC */ f32 orbs256_tex_h;
    /* 0x19B0 */ s16 atlas_b[4];
    /* ring C: 256 sparks */
    /* 0x19B8 */ Vec org_c[256];
    /* 0x25B8 */ s32 prog_c[256];
    /* 0x29B8 */ s16 live_c[256];
    /* 0x2BB8 */ s32 rate_c;
    /* 0x2BBC */ s32 step_c;
    /* 0x2BC0 */ s32 w2bc0;
    /* 0x2BC4 */ s32 orbs_spin;
    /* 0x2BC8 */ f32 c0;
    /* 0x2BCC */ f32 c1;
    /* 0x2BD0 */ f32 c2;
    /* 0x2BD4 */ f32 c3;
    /* 0x2BD8 */ u8 col_c[4];
} FxDP1Work; /* size 0x2BDC */

/*
 * The second state of b141 (a pair of 128-mote clouds, src/effect/lib/double_path_single), right after the FxDP1Work state: each
 * cloud is a progress counter, a lap counter and a start point per mote and the constants of its glow; `src` is the
 * controller's start point, copied in every frame. FxDP1bScratch is the scratch the update builds on its stack
 * (0x1500 bytes: the draws of the 256-spark part see the same area through their own views).
 */
typedef struct FxDP1bWork {
    /* 0x000 */ GameTexBuf* tex[3];   /* [2] is tested but never loaded */
    /* 0x00C */ s32 stage;            /* 0xFFFF: stopping, 0x10000: over */
    /* 0x010 */ s32 w10;
    /* 0x014 */ s32 frame;
    /* 0x018 */ Vec src;
    /* cloud D */
    /* 0x024 */ Vec org[128];
    /* 0x624 */ s32 prog[128];
    /* 0x824 */ s16 laps[128];
    /* 0x924 */ f32 flicker;          /* nonzero: every other frame the glow is 1.4 times larger */
    /* 0x928 */ s32 rate;
    /* 0x92C */ s32 step;
    /* 0x930 */ s32 w930;
    /* 0x934 */ s32 orbs256_spin;
    /* 0x938 */ f32 kA;
    /* 0x93C */ f32 kB;
    /* 0x940 */ f32 kC;
    /* 0x944 */ u8 col[4];
    /* 0x948 */ f32 orbs256_tex_w;
    /* 0x94C */ f32 orbs256_tex_h;
    /* 0x950 */ s16 atlas[4];
    /* cloud E */
    /* 0x958 */ Vec org_e[128];
    /* 0xF58 */ s32 prog_e[128];
    /* 0x1158 */ s16 laps_e[128];
    /* 0x1258 */ s32 rate_e;
    /* 0x125C */ s32 step_e;
    /* 0x1260 */ s32 w1260;
    /* 0x1264 */ s32 orbs_spin;
    /* 0x1268 */ f32 radius_grow;
    /* 0x126C */ f32 size_wobble;
    /* 0x1270 */ f32 size_grow;
    /* 0x1274 */ u8 col_e[4];
} FxDP1bWork; /* size 0x1278 */

typedef struct FxDP1bScratch {
    /* 0x000 */ Vec pts[128];
    /* 0x600 */ f32 size[128];
    /* 0x800 */ u8 pad800[0x200];
    /* 0xA00 */ u8 alpha[128];
    /* 0xA80 */ u8 pad_a80[0x1500 - 0xA80];
} FxDP1bScratch;

#endif /* EFFECT_LIB_FXDOUBLE_PATH_SINGLE_H */
