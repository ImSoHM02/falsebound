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
    /* 0x07C */ s32 sweep_end;      /* end progress of the sweep */
    /* 0x080 */ u8 pad80[4];
    /* 0x084 */ s32 sweep_start;      /* start progress of the sweep */
    /* 0x088 */ u8 pad88[0xC4 - 0x88];
    /* 0x0C4 */ f32 mesh_radius;      /* radius of the mesh */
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
    /* 0x7C */ s32 sweep_end;
    /* 0x80 */ u8 pad80[4];
    /* 0x84 */ s32 sweep_start;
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
    /* 0x60 */ Vec a;
    /* 0x6C */ u8 pad6c[0x7C - 0x6C];
    /* 0x7C */ s32 sweep_end;
    /* 0x80 */ u8 pad80[4];
    /* 0x84 */ s32 sweep_start;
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

typedef struct FxRings2DrawWork {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ Mtx view;
    /* 0x44 */ u8 pad44[0x98 - 0x44];
    /* 0x98 */ f32 k[2][2];
    /* 0xA8 */ u8 ca[3];
    /* 0xAB */ u8 padab;
    /* 0xAC */ u8 cb[3];
} FxRings2DrawWork;

typedef struct FxFnLineDrawWork {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ s32 frame;
    /* 0x054 */ u8 pad54[0x5C - 0x54];
    /* 0x05C */ f32 width_scale;
    /* 0x060 */ u8 pad60[0xE0 - 0x60];
    /* 0x0E0 */ f32 width;
    /* 0x0E4 */ f32 edge_scale;
    /* 0x0E8 */ u8 pade8[0xF4 - 0xE8];
    /* 0x0F4 */ u8 cl1[4];
    /* 0x0F8 */ u8 cl2[4];
} FxFnLineDrawWork;

typedef struct FxFnBandDrawWork {
    /* 0x00 */ GameTexBuf* tex0;
    /* 0x04 */ u8 pad4[0x10];
    /* 0x14 */ Mtx view;
    /* 0x44 */ u8 pad44[0x50 - 0x44];
    /* 0x50 */ s32 frame;
    /* 0x54 */ u8 pad54[0xC8 - 0x54];
    /* 0xC8 */ s16 su;
    /* 0xCA */ s16 sv;
    /* 0xCC */ s16 tw;
    /* 0xCE */ s16 th;
    /* 0xD0 */ s16 du;
    /* 0xD2 */ s16 dv;
    /* 0xD4 */ u8 c1[4];
    /* 0xD8 */ u8 c2[4];
} FxFnBandDrawWork;

typedef struct FxFnHelixDrawWork {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ u8 pad8[0xFC - 0x8];
    /* 0x0FC */ s32 n[2];
    /* 0x104 */ u8 pad104[4];
    /* 0x108 */ s32 fade[2];
    /* 0x110 */ u8 pad110[0x12C - 0x110];
    /* 0x12C */ f32 width_a[2];
    /* 0x134 */ f32 width_b[2];
    /* 0x13C */ u8 cw[6][2];
} FxFnHelixDrawWork;

typedef struct FxLat5DrawWork {
    /* 0x000 */ u8 pad0[0x160];
    /* 0x160 */ u8 c1[5];
    /* 0x165 */ u8 c2[5];
    /* 0x16A */ u8 c3[5];
    /* 0x16F */ u8 c4[5];
    /* 0x174 */ u8 c5[5];
    /* 0x179 */ u8 c6[5];
    /* 0x17E */ u8 pad17e[0x188 - 0x17E];
    /* 0x188 */ s32 prog[5];
} FxLat5DrawWork;

typedef struct FxOrbit64Work {
    /* 0x000 */ u8 pad0[0xC4];
    /* 0x0C4 */ s32 prog[64];
    /* 0x1C4 */ s32 laps[64];
    /* 0x2C4 */ u8 pad2c4[4];
    /* 0x2C8 */ s32 rate;
    /* 0x2CC */ f32 orbit_r;
    /* 0x2D0 */ u8 pad2d0[0x2D7 - 0x2D0];
    /* 0x2D7 */ u8 amax;
} FxOrbit64Work;


typedef struct FxOrbit64Scratch {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ Vec center;
    /* 0x0010 */ u8 pad10[0x1088 - 0x10];
    /* 0x1088 */ Vec pts[64][7];
    /* 0x2588 */ f32 size[64][7];
    /* 0x2C88 */ u8 alpha[64];
} FxOrbit64Scratch;


typedef struct FxFnModel8Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ Vec src;
    /* 0x02C */ u8 pad2c[0x2DC - 0x2C];
    /* 0x2DC */ Mtx mtx[8];
    /* 0x45C */ Vec org[8];
    /* 0x4BC */ u8 pad4bc[0x96C - 0x4BC];
    /* 0x96C */ s32 prog[8];
    /* 0x98C */ u8 pad98c[0x996 - 0x98C];
    /* 0x996 */ u8 amax0;
    /* 0x997 */ u8 amax1;
} FxFnModel8Work;

typedef struct FxFnModel8Scratch {
    /* 0x0000 */ u8 pad0[0x2CC8];
    /* 0x2CC8 */ u8 alpha[8][2];
} FxFnModel8Scratch;

typedef struct FxFnScreenDrawWork {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x2D8 - 0x8];
    /* 0x2D8 */ s32 flag;
    /* 0x2DC */ Mtx mtx[8];
    /* 0x45C */ u8 pad45c[0x4BC - 0x45C];
    /* 0x4BC */ Vec inner[2][25];
    /* 0x714 */ Vec outer[2][25];
    /* 0x96C */ s32 prog[8];
    /* 0x98C */ u8 pad98c[4];
    /* 0x990 */ u8 col[3][2];
} FxFnScreenDrawWork;


typedef struct FxFnScreenScratch {
    /* 0x0000 */ u8 pad0[0x2CC8];
    /* 0x2CC8 */ u8 alpha[8][2];
} FxFnScreenScratch;


typedef struct FxSwarm40DrawWork {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x3C - 0x8];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0xB78 - 0x40];
    /* 0xB78 */ s32 prog[40];
    /* 0xC18 */ u8 padc18[0xC24 - 0xC18];
    /* 0xC24 */ s32 spin;
    /* 0xC28 */ u8 padc28[0xC38 - 0xC28];
    /* 0xC38 */ u8 ca[3];
    /* 0xC3B */ u8 amax;
    /* 0xC3C */ u8 cb[3];
} FxSwarm40DrawWork;

typedef struct FxSwarm128fWork {
    /* 0x0000 */ u8 pad0[0xC];
    /* 0x000C */ GameTexBuf* tex;
    /* 0x0010 */ u8 pad10[0x3C - 0x10];
    /* 0x003C */ s32 frame;
    /* 0x0040 */ u8 pad40[0x126C - 0x40];
    /* 0x126C */ s32 prog[128];
    /* 0x146C */ u8 pad146c[0x1578 - 0x146C];
    /* 0x1578 */ s32 spin;
    /* 0x157C */ u8 pad157c[0x1594 - 0x157C];
    /* 0x1594 */ u8 col[3];
    /* 0x1597 */ u8 pad1597;
    /* 0x1598 */ s32 ncell;
    /* 0x159C */ f32 tw;
    /* 0x15A0 */ f32 th;
    /* 0x15A4 */ s16 cx[8];
    /* 0x15B4 */ s16 cw[8];
} FxSwarm128fWork;

typedef struct FxSwarm128fScratch {
    /* 0x0000 */ u8 pad0[0x808];
    /* 0x0808 */ Vec pts[128];
    /* 0x0E08 */ f32 size[128];
    /* 0x1008 */ u8 alpha[128];
} FxSwarm128fScratch;

typedef struct FxOrbit64DrawWork {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ GameTexBuf* tex;
    /* 0x014 */ u8 pad14[0x3C - 0x14];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x2D0 - 0x40];
    /* 0x2D0 */ f32 width;
    /* 0x2D4 */ u8 col[3];
} FxOrbit64DrawWork;

#endif /* EFFECT_LIB_FXFUNNEL_H */
