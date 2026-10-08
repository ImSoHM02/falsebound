/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "funnel" effect family (src/effect/lib/funnel, b000 and the six modules that share its library): a
 * lathe-shaped mesh swept by sine tables. FxFnWork is the effect's work area, FxFnScratch the per-frame
 * scratch; both are only partly known (the bodies in src/effect/lib/funnel say what each field is).
 */
#ifndef EFFECT_LIB_FXFUNNEL_H
#define EFFECT_LIB_FXFUNNEL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxFnWork {
    /* 0x000 */ u8 pad0[0x3C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ s32 mode;     /* 0, 1: progress counts down, 2 and up: up */
    /* 0x044 */ u8 pad44[0x7C - 0x44];
    /* 0x07C */ s32 t7c;      /* end progress of the sweep */
    /* 0x080 */ u8 pad80[4];
    /* 0x084 */ s32 t84;      /* start progress of the sweep */
    /* 0x088 */ u8 pad88[0xC4 - 0x88];
    /* 0x0C4 */ f32 rc4;      /* radius of the mesh */
    /* 0x0C8 */ u8 padc8[0xC6C - 0xC8];
    /* 0xC6C */ Vec pos[128]; /* orb origins (fx_funnel_orbs) */
    /* 0x126C */ s32 prog[128];
    /* 0x146C */ u8 pad146c[0x156C - 0x146C];
    /* 0x156C */ f32 flicker; /* non-zero: odd frames shrink the orbs */
    /* 0x1570 */ u8 pad1570[0x157C - 0x1570];
    /* 0x157C */ f32 kr0;
    /* 0x1580 */ f32 kr1;
    /* 0x1584 */ u8 pad1584[4];
    /* 0x1588 */ f32 kh0;
    /* 0x158C */ f32 kh1;
    /* 0x1590 */ f32 kh2;
    /* 0x1594 */ u8 pad1594[3];
    /* 0x1597 */ u8 alpha;
    /* 0x1598 */ u8 pad1598[0x2000 - 0x1598];
} FxFnWork;

typedef struct FxFnScratch {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ Vec origin;
    /* 0x010 */ u8 pad10[0x258 - 0x10];
    /* 0x258 */ Vec grid[9][9];
    /* 0x624 */ u8 pad624[0x808 - 0x624];
    /* 0x808 */ Vec pos2[128];
    /* 0xE08 */ f32 scale[128];
    /* 0x1008 */ u8 alpha[128];
    /* 0x1088 */ u8 pad1088[0x1000];
} FxFnScratch;

typedef struct FxFnRingsWork {
    /* 0x00 */ u8 pad0[0x50];
    /* 0x50 */ s32 frame;
    /* 0x54 */ u8 pad54[0x5C - 0x54];
    /* 0x5C */ f32 kodd;
    /* 0x60 */ u8 pad60[0x7C - 0x60];
    /* 0x7C */ s32 t7c;
    /* 0x80 */ u8 pad80[4];
    /* 0x84 */ s32 t84;
    /* 0x88 */ u8 pad88[4];
    /* 0x8C */ s32 m[2];
    /* 0x94 */ u8 pad94[4];
    /* 0x98 */ f32 k[2][2];
    /* 0xA8 */ u8 pada8[3];
    /* 0xAB */ u8 alpha_a;
    /* 0xAC */ u8 padac[3];
    /* 0xAF */ u8 alpha_b;
    /* 0xB0 */ s32 fade;
    /* 0xB4 */ u8 padb4[4];
    /* 0xB8 */ s32 phase;
} FxFnRingsWork;

typedef struct FxFnRingsScratch {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ f32 unit;
    /* 0x010 */ u8 pad10[0x1C - 0x10];
    /* 0x01C */ Vec stage[2];
    /* 0x034 */ f32 sin_tab[2][2][17];
    /* 0x144 */ f32 cos_tab[2][2][17];
    /* 0x254 */ u8 alpha[2][2];
} FxFnRingsScratch;


typedef struct FxFnLineWork {
    /* 0x00 */ u8 pad0[0x60];
    /* 0x60 */ Vec p60;
    /* 0x6C */ u8 pad6c[0x7C - 0x6C];
    /* 0x7C */ s32 t7c;
    /* 0x80 */ u8 pad80[4];
    /* 0x84 */ s32 t84;
} FxFnLineWork;

typedef struct FxFnLineScratch {
    /* 0x000 */ Vec dir;
    /* 0x00C */ u8 padc[0x624 - 0xC];
    /* 0x624 */ Vec pt[9];
} FxFnLineScratch;

typedef struct FxFnHelixWork {
    /* 0x00 */ u8 pad0[0x50];
    /* 0x50 */ s32 frame;
    /* 0x54 */ u8 pad54[0x60 - 0x54];
    /* 0x60 */ Vec pos0;
    /* 0x6C */ Vec pos1;
    /* 0x78 */ u8 pad78[0xFC - 0x78];
    /* 0xFC */ s32 n[2];
    /* 0x104 */ u8 pad104[4];
    /* 0x108 */ s32 fade[2];
    /* 0x110 */ u8 pad110[4];
    /* 0x114 */ s32 spin;
    /* 0x118 */ u8 pad118[0x124 - 0x118];
    /* 0x124 */ f32 amp[2];
    /* 0x12C */ u8 pad12c[0x148 - 0x12C];
    /* 0x148 */ u8 alpha;
} FxFnHelixWork;

typedef struct FxFnHelixScratch {
    /* 0x000 */ u8 pad0[0x690];
    /* 0x690 */ Vec org[2];
    /* 0x6A8 */ Vec pts[2][64];
    /* 0xCA8 */ u8 alpha[2];
} FxFnHelixScratch;

typedef struct FxFnLatticeWork {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ s32 frame;
    /* 0x054 */ u8 pad54[0x60 - 0x54];
    /* 0x060 */ Vec pos;
    /* 0x06C */ u8 pad6c[0x158 - 0x6C];
    /* 0x158 */ f32 k0;
    /* 0x15C */ f32 k1;
    /* 0x160 */ u8 pad160[0x17E - 0x160];
    /* 0x17E */ u8 al[5];
    /* 0x183 */ u8 pad183;
    /* 0x184 */ s32 phase;
    /* 0x188 */ s32 prog[5];
} FxFnLatticeWork;

typedef struct FxFnLatticeScratch {
    /* 0x000 */ u8 pad0[0xCAC];
    /* 0xCAC */ Vec org[5];
    /* 0xCE8 */ f32 sin_tab[5][2][25]; /* [row][outer, inner][column] */
    /* 0x10D0 */ f32 cos_tab[5][2][25];
    /* 0x14B8 */ u8 alpha[5];
} FxFnLatticeScratch;

typedef struct FxFn40Work {
    /* 0x000 */ u8 pad0[0x3C];
    /* 0x03C */ s32 frame;
    /* 0x040 */ s32 mode;
    /* 0x044 */ u8 pad44[0x998 - 0x44];
    /* 0x998 */ Vec pos[40];
    /* 0xB78 */ s32 prog[40];
    /* 0xC18 */ f32 flicker;
    /* 0xC1C */ u8 padc1c[0xC28 - 0xC1C];
    /* 0xC28 */ f32 kr;
    /* 0xC2C */ f32 kh0;
    /* 0xC30 */ f32 kh1;
    /* 0xC34 */ f32 kw;
    /* 0xC38 */ u8 padc38[3];
    /* 0xC3B */ u8 alpha;
} FxFn40Work;

typedef struct FxFn40Scratch {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ Vec origin;
    /* 0x010 */ u8 pad10[0x380 - 0x10];
    /* 0x380 */ Vec pos2[40];
    /* 0x560 */ Vec pos3[40];
    /* 0x740 */ f32 scale[40];
    /* 0x7E0 */ u8 alpha[40];
} FxFn40Scratch;

#endif /* EFFECT_LIB_FXFUNNEL_H */
