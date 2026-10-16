/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Declarations for effect module z110: the Slifer effect's skeleton (z163, fxslf.h) with one beam per target, no screen
 * halo and smaller sets (32 orbit streams of 7 points, 32 strands of 11 points). File-scope tags so the prototypes name
 * the same types as the definitions.
 */
#ifndef EFFECT_LIB_FXZ110_H
#define EFFECT_LIB_FXZ110_H

#include <dolphin/types.h>

/* The strands' view of the work area (z110's FxSlfStrandsWork): one beam matrix per target. */
typedef struct FxZ110StrandsWork {
    /* 0x000 */ GameTexBuf* tex[3];
    /* 0x00C */ u8 padc[0x84 - 0xC];
    /* 0x084 */ Mtx mtx[6]; /* per target */
    /* 0x1A4 */ u8 pad1A4[0x644 - 0x1A4];
    /* 0x644 */ s32 prog_i[32];
    /* 0x6C4 */ s32 laps_i[32];
    /* 0x744 */ s32 speed_i;
    /* 0x748 */ s32 rate_i;
    /* 0x74C */ f32 k74c;
    /* 0x750 */ f32 width_i;
    /* 0x754 */ u8 col_i[4];
} FxZ110StrandsWork;

/* The strands' view of the update's scratch: per target the beam direction and length, then the strand points. */
typedef struct FxZ110StrandsScratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir[6];
    /* 0x0060 */ f32 mag[6];
    /* 0x0078 */ u8 pad78[0x2E58 - 0x78];
    /* 0x2E58 */ Vec pts_i[32][11];
    /* 0x3ED8 */ f32 size_i[32][11];
    /* 0x4458 */ u8 alpha_i[32];
} FxZ110StrandsScratch;

#endif /* EFFECT_LIB_FXZ110_H */
