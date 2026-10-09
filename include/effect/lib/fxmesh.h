/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Work areas of the effect bodies written in the fourth C run (src/effect/lib, docs/effect-lib.md): lattices of
 * points that a `place` body fills every frame, and the effects built on them. Only the fields the bodies read
 * are named.
 */
#ifndef EFFECT_LIB_FXMESH_H
#define EFFECT_LIB_FXMESH_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* The caller's block of the grid effects: only the centre at +0x74 is read. */
typedef struct FxGridTop {
    /* 0x00 */ u8 pad0[0x74];
    /* 0x74 */ Vec center;
} FxGridTop;

/*
 * Work area of the 24 x 16 grid effect (b012 family): 24 rows, each with 16 points that have two progress
 * counters (`prog_a`, restarted from the row's counter while `prog_b` is negative).
 */
typedef struct FxGridWork {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x77C - 8];
    /* 0x77C */ s32 row_prog[24];
    /* 0x7DC */ u8 pad7DC[4];
    /* 0x7E0 */ f32 row_k;
    /* 0x7E4 */ f32 row_m;
    /* 0x7E8 */ f32 row_y;
    /* 0x7EC */ f32 row_dy;
    /* 0x7F0 */ u8 row_color[3];
    /* 0x7F3 */ u8 row_alpha;
    /* 0x7F4 */ s32 prog_a[24][16];
    /* 0xDF4 */ s32 prog_b[24][16];
    /* 0x13F4 */ u8 pad13F4[4];
    /* 0x13F8 */ f32 g_r;
    /* 0x13FC */ f32 g_y;
    /* 0x1400 */ u8 g_color[3];
    /* 0x1403 */ u8 g_alpha;
} FxGridWork;

typedef struct FxGridScratch {
    /* 0x000 */ u8 pad0[0x480];
    /* 0x480 */ Vec row_pos[24];
    /* 0x5A0 */ f32 row_y[24];
    /* 0x600 */ u8 row_alpha[24];
    /* 0x618 */ Vec pos[24][16];
    /* 0x1818 */ f32 y[24][16];
    /* 0x1E18 */ u8 alpha[24][16];
} FxGridScratch;

#endif /* EFFECT_LIB_FXMESH_H */
