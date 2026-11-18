/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The work area of the shell of b009's (and b079's) motes burst, as far as fx_mb_place_r1 and fx_mb_draw_r1 use it
 * (src/effect/lib/motes_burst): the shell tables of fxmotes_burst.h's FxMbWork sit 0x68 bytes lower and the origin of the shell is kept
 * in the work area. Only the fields that the two bodies use are named.
 */
#ifndef EFFECT_LIB_FXMB2_H
#define EFFECT_LIB_FXMB2_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxMbR1Work {
    /* 0x0000 */ GameTexBuf* tex[5];
    /* 0x0014 */ u8 pad14[0x3C - 0x14];
    /* 0x003C */ s32 frame;
    /* 0x0040 */ u8 pad40[4];
    /* 0x0044 */ Vec org;
    /* 0x0050 */ u8 pad50[0x60 - 0x50];
    /* 0x0060 */ s32 fade;
    /* 0x0064 */ u8 pad64[4];
    /* 0x0068 */ f32 ta[16][33];
    /* 0x08A8 */ f32 tb[16][33];
    /* 0x10E8 */ f32 tc[16][33];
    /* 0x1928 */ f32 td[16][33];
    /* 0x2168 */ s32 spin;
    /* 0x216C */ f32 shell_ra;
    /* 0x2170 */ f32 shell_rb;
    /* 0x2174 */ f32 radius_grow;
    /* 0x2178 */ s32 grow;
    /* 0x217C */ u8 pad217c[4];
    /* 0x2180 */ u8 shell_col[4];
    /* 0x2184 */ u8 ramp[17];
} FxMbR1Work;

#endif /* EFFECT_LIB_FXMB2_H */
