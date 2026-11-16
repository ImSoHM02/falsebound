/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "path stream" effects (src/effect/lib/path, z097 and z149): a stream of glowing motes flies along a path of
 * up to three segments between the attachment points of the target models. The first 128 motes (ring A) fly from the
 * path's start to its current end, the next ones follow on top: three sets of 24 sprites round every segment (B) and
 * 24 x 10 sprites that trail off them (C). FxPathWork is the effect's work area (at +0x30C of its controller),
 * FxPathScratch the per-frame scratch of positions, sizes and alphas that the update builds on its stack.
 */
#ifndef EFFECT_LIB_FXPATH_H
#define EFFECT_LIB_FXPATH_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxPathWork {
    /* 0x0000 */ GameTexBuf* tex0; /* mote sprite (ring A) */
    /* 0x0004 */ GameTexBuf* tex1; /* sprite of rings B and C */
    /* 0x0008 */ GameTexBuf* tex2; /* second ring A sprite, set up and never drawn */
    /* 0x000C */ Vec bpos[6];      /* attachment points of the second target mask: the corners of the path */
    /* 0x0054 */ Vec cur;          /* the current end of the path */
    /* 0x0060 */ s32 nseg;         /* segments of the path that the rings B and C already run along */
    /* 0x0064 */ s32 tail_t;       /* progress of that front, 0..0x4000 */
    /* 0x0068 */ s32 t;            /* progress along the current segment, 0..0x4000 */
    /* 0x006C */ s32 moving;       /* the end of the path moves once this is set */
    /* 0x0070 */ s32 seg;          /* current segment */
    /* 0x0074 */ s32 rate;
    /* 0x0078 */ Vec origin;          /* start of the path (the first target's attachment point) */
    /* 0x0084 */ Vec v84;
    /* 0x0090 */ Vec v90;
    /* 0x009C */ s32 w9c;
    /* 0x00A0 */ s32 frame;
    /* 0x00A4 */ s32 stage;        /* grows to 0xFFFF while the effect runs, 0x10000 when it is over */
    /* 0x00A8 */ s32 sub;          /* 0: ring A starting, 1: B and C run, 2: A has ended, 3: B has ended */
    /* 0x00AC */ s32 blend_a;      /* blend mode of ring A, -1 = none */
    /* 0x00B0 */ s32 wb0;
    /* 0x00B4 */ s32 wb4;
    /* ring A: 128 motes */
    /* 0x00B8 */ Vec start[128];
    /* 0x06B8 */ Vec end[128];
    /* 0x0CB8 */ s32 prog_a[128];
    /* 0x0EB8 */ s16 live_a[128];
    /* 0x0FB8 */ s32 rate_a;
    /* 0x0FBC */ f32 r0;
    /* 0x0FC0 */ f32 r1;
    /* 0x0FC4 */ f32 r2;
    /* 0x0FC8 */ f32 s0;
    /* 0x0FCC */ f32 s1;
    /* 0x0FD0 */ f32 s2;
    /* 0x0FD4 */ f32 fd4;
    /* 0x0FD8 */ s16 cell[6];
    /* 0x0FE4 */ u8 col_a[4];      /* sprite colour; the alpha is the largest alpha of ring A */
    /* 0x0FE8 */ s32 blend_b;      /* blend mode of rings B and C, -1 = none */
    /* ring B: 24 sprites round each segment */
    /* 0x0FEC */ s32 prog_b[3][24];
    /* 0x110C */ s32 rate_b;
    /* 0x1110 */ f32 b0;
    /* 0x1114 */ f32 b1;
    /* 0x1118 */ f32 b2;
    /* 0x111C */ f32 b3;
    /* 0x1120 */ u8 col_b[4];
    /* ring C: 10 sprites trailing off each ring B sprite */
    /* 0x1124 */ Vec org_c[3][24][10];
    /* 0x32E4 */ s16 live_c[3][24][10];
    /* 0x3884 */ s32 prog_c[3][24][10];
    /* 0x43C4 */ s32 rate_c;
    /* 0x43C8 */ f32 c0;
    /* 0x43CC */ f32 c1;
    /* 0x43D0 */ f32 c2;
    /* 0x43D4 */ f32 c3;
    /* 0x43D8 */ u8 col_c[4];
} FxPathWork; /* size 0x43DC */

typedef struct FxPathScratch {
    /* 0x0000 */ Vec pts_a[128];
    /* 0x0600 */ f32 size_a[128];
    /* 0x0800 */ u8 alpha_a[128];
    /* 0x0880 */ Vec pos_b[3][24];
    /* 0x0BE0 */ f32 size_b[3][24];
    /* 0x0D00 */ u8 alpha_b[3][24];
    /* 0x0D48 */ Vec pos_c[3][24][10];
    /* 0x2F08 */ f32 size_c[3][24][10];
    /* 0x3A48 */ u8 alpha_c[3][24][10];
} FxPathScratch;

#endif /* EFFECT_LIB_FXPATH_H */
