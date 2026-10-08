/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "swirl" effect family (src/effect/lib/swirl, b037 and five other modules): a funnel of glowing
 * quads that circle round an axis, in four parts (two cylinders, 48 point rings A, 32 point rings B,
 * 16 point rings C). FxSwirlWork is the effect's work area (only the parts the bodies read are named),
 * FxSwirlScratch the per-frame scratch with the placed points.
 */
#ifndef EFFECT_LIB_FXSWIRL_H
#define EFFECT_LIB_FXSWIRL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxSwirlWork {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ u8 pad4[4];
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padc[0x20 - 0xC];
    /* 0x020 */ s32 k20;
    /* 0x024 */ u8 pad24[0x34 - 0x24];
    /* 0x034 */ f32 zmin;          /* quads nearer than this are not drawn */
    /* 0x038 */ f32 zmax;         /* the largest depth drawn by the cylinders */
    /* 0x03C */ f32 zoff;
    /* 0x040 */ s32 phase;
    /* 0x044 */ u8 pad44[0x4C - 0x44];
    /* 0x04C */ f32 cr;            /* radius of the cylinders */
    /* 0x050 */ f32 wob;           /* wobble of the radius */
    /* 0x054 */ u8 pad54[4];
    /* 0x058 */ s32 k58;
    /* 0x05C */ s16 su;           /* texture scroll of the cylinders per frame (u, v) */
    /* 0x05E */ s16 sv;
    /* 0x060 */ s16 tw;           /* texture size */
    /* 0x062 */ s16 th;
    /* 0x064 */ s16 du;           /* texture step per quad */
    /* 0x066 */ s16 dv;
    /* 0x068 */ u8 cA[4];         /* cylinder colours: A (top), B (bottom) */
    /* 0x06C */ u8 cB[4];
    /* 0x070 */ f32 zoff2;
    /* 0x074 */ s32 progB[32];
    /* 0x0F4 */ u8 padf4[4];
    /* 0x0F8 */ f32 kb[4];
    /* 0x108 */ u8 pad108[0x114 - 0x108];
    /* 0x114 */ u8 colB[4];
    /* 0x118 */ s32 progC[16];
    /* 0x158 */ u8 pad158[0x19C - 0x158];
    /* 0x19C */ f32 kc[6];
    /* 0x1B4 */ u8 pad1b4[0x1C0 - 0x1B4];
    /* 0x1C0 */ u8 colC[3];
    /* 0x1C3 */ u8 amaxC;
    /* 0x1C4 */ f32 zoffA;
    /* 0x1C8 */ s32 progA[48];
    /* 0x288 */ u8 pad288[4];
    /* 0x28C */ f32 ka[4];
    /* 0x29C */ u8 pad29c[0x2B0 - 0x29C];
    /* 0x2B0 */ u8 colA[4];
} FxSwirlWork;

typedef struct FxSwirlScratch {
    /* 0x0000 */ u8 pad0[0x24];
    /* 0x0024 */ f32 k24;          /* base height */
    /* 0x0028 */ f32 k28;          /* height span */
    /* 0x002C */ u8 pad2c[0x38 - 0x2C];
    /* 0x0038 */ Vec cylA[33][13];
    /* 0x1454 */ Vec cylB[33][13];
    /* 0x2870 */ Vec ringB[32][16];
    /* 0x4070 */ f32 sizeB[32][16];
    /* 0x4870 */ Vec ringC[16][16];
    /* 0x5470 */ f32 sizeC[16][16];
    /* 0x5870 */ u8 alphaC[16];
    /* 0x5880 */ Vec ringA[2][48];
    /* 0x5D00 */ f32 sizeA[2][48];
} FxSwirlScratch;

#endif /* EFFECT_LIB_FXSWIRL_H */
