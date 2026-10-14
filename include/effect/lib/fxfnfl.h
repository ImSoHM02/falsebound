/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "funnel-and-flare" effect (b149, b157, b130; src/effect/lib/funnel/fx_fnfl_*): the funnel of b000's family
 * (rings, line, lattice, helices) moved along a list of path points, with the flare part (FxFlareWork,
 * fxflare.h) drawn on top. FxFnFlWork is the funnel part's work area; the library bodies it shares with b000's
 * family see the same area through their own retargeted views (the offsets agree).
 */
#ifndef EFFECT_LIB_FXFNFL_H
#define EFFECT_LIB_FXFNFL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxFnFlWork {
    /* 0x0000 */ GameTexBuf* tex[3];
    /* 0x000C */ u8 padc[0x14 - 0xC];
    /* 0x0014 */ Mtx view;     /* the effect's view matrix (the draws project through it) */
    /* 0x0044 */ u8 pad44[0x50 - 0x44];
    /* 0x0050 */ s32 frame;
    /* 0x0054 */ s32 stage;    /* 0xFFFF starts the fade-out, 0x10000 means over */
    /* 0x0058 */ s32 k58;
    /* 0x005C */ f32 k5c;
    /* 0x0060 */ s32 idx;      /* path point being placed; the first helix is drawn alone while idx + 1 < npts */
    /* 0x0064 */ s32 npts;
    /* 0x0068 */ Vec path[2];
    /* 0x0080 */ Vec a;        /* start of the funnel (a path point until the fade-out) */
    /* 0x008C */ Vec b;        /* end of the funnel (the second end point) */
    /* 0x0098 */ f32 k98;
    /* 0x009C */ s32 t9c;
    /* 0x00A0 */ s32 ra0;
    /* 0x00A4 */ s32 ta4;
    /* 0x00A8 */ s32 ra8;
    /* 0x00AC */ s32 tac;
    /* 0x00B0 */ s32 tb0;
    /* 0x00B4 */ s32 rb4;
    /* 0x00B8 */ f32 k[2][2];
    /* 0x00C8 */ u8 ca[4];
    /* 0x00CC */ u8 cb[4];
    /* 0x00D0 */ s32 td0;
    /* 0x00D4 */ s32 rd4;
    /* 0x00D8 */ s32 kd8;
    /* 0x00DC */ f32 kdc;
    /* 0x00E0 */ f32 ke0;
    /* 0x00E4 */ f32 ke4;
    /* 0x00E8 */ s16 he8[6];
    /* 0x00F4 */ u8 cf4[8];
    /* 0x00FC */ f32 kfc;
    /* 0x0100 */ f32 k100;
    /* 0x0104 */ f32 k104;
    /* 0x0108 */ s16 h108[6];
    /* 0x0114 */ u8 c114[8];
    /* 0x011C */ s32 n[2];    /* progress of the two helices */
    /* 0x0124 */ s32 k124;
    /* 0x0128 */ s32 fade[2];
    /* 0x0130 */ s32 k130;
    /* 0x0134 */ s32 k134;
    /* 0x0138 */ f32 k138;
    /* 0x013C */ f32 k13c;
    /* 0x0140 */ f32 k140;
    /* 0x0144 */ f32 kx[2];
    /* 0x014C */ f32 ky[2];
    /* 0x0154 */ f32 kz[2];
    /* 0x015C */ u8 cw[6][2];
    /* 0x0168 */ u8 k168;
    /* 0x0169 */ u8 k169;
    /* 0x016A */ s16 h16a[6];
    /* 0x0176 */ u8 pad176[0x2];
    /* 0x0178 */ f32 k178;
    /* 0x017C */ f32 k17c;
    /* 0x0180 */ u8 cs[7][5];
    /* 0x01A3 */ u8 pad1a3[0x1];
    /* 0x01A4 */ s32 k1a4;
    /* 0x01A8 */ s32 t1a8[5];
    /* 0x01BC */ s32 k1bc;
    /* 0x01C0 */ Vec org40[40];
    /* 0x03A0 */ s32 prog40[40];
    /* 0x0440 */ f32 k440;
    /* 0x0444 */ s32 k444;
    /* 0x0448 */ s32 k448;
    /* 0x044C */ s32 k44c;
    /* 0x0450 */ f32 k450;
    /* 0x0454 */ f32 k454;
    /* 0x0458 */ f32 k458;
    /* 0x045C */ f32 k45c;
    /* 0x0460 */ u8 c460[8];
    /* 0x0468 */ s32 k468;
    /* 0x046C */ f32 k46c;
    /* 0x0470 */ f32 k470;
    /* 0x0474 */ s16 h474[16];
    /* 0x0494 */ Vec org128[128];
    /* 0x0A94 */ s32 prog128[128];
    /* 0x0C94 */ u8 padc94[0xD94 - 0xC94];
    /* 0x0D94 */ f32 kd94;
    /* 0x0D98 */ s32 kd98;
    /* 0x0D9C */ s32 kd9c;
    /* 0x0DA0 */ s32 kda0;
    /* 0x0DA4 */ f32 kda4;
    /* 0x0DA8 */ f32 kda8;
    /* 0x0DAC */ f32 kdac;
    /* 0x0DB0 */ f32 kdb0;
    /* 0x0DB4 */ f32 kdb4;
    /* 0x0DB8 */ f32 kdb8;
    /* 0x0DBC */ u8 cdbc[4];
    /* 0x0DC0 */ s32 kdc0;
    /* 0x0DC4 */ f32 kdc4;
    /* 0x0DC8 */ f32 kdc8;
    /* 0x0DCC */ s16 hdcc[16];
    /* 0x0DEC */ s32 light_lv;
    /* 0x0DF0 */ s32 light_slot;
    /* 0x0DF4 */ s32 light_flags;
    /* 0x0DF8 */ u8 light_rgb[3];
    /* 0x0DFB */ u8 padDFB;
    /* 0x0DFC */ Vec light_pos;
} FxFnFlWork;

/* The per-frame scratch of the update (+0x10C of its frame; the draws see it through their own views). */
typedef struct FxFnFlScratch {
    /* 0x00 */ Vec org;        /* where the streams and motes restart (the source point, then the end point) */
    /* 0x0C */ Vec dir;
    /* 0x18 */ f32 unit;
    /* 0x1C */ u8 pad1c[0x21D4 - 0x1C];
} FxFnFlScratch;

/* The rings draw's view of the scratch (the tables fx_funnel_rings2_r2 filled). */
typedef struct FxFnFlRingsScratch {
    /* 0x000 */ u8 pad0[0xD30];
    /* 0xD30 */ Vec stage[2];
    /* 0xD48 */ f32 sin_tab[2][2][17];
    /* 0xE58 */ f32 cos_tab[2][2][17];
    /* 0xF68 */ u8 alpha[2][2];
} FxFnFlRingsScratch;

/* File-scope tags, so the prototypes below name the same types as the definitions (a tag first seen in a parameter list would be local to it). */
struct FxFnBandDrawWork_fxfnbanddrawn1;
struct FxFnHelixDrawWork_fxfnhelixdrawn3_fxfnhelixdrawn4;
struct FxFnHelixScratch_fxfnhelixdrawn4;
struct FxFnLatticeScratch_fxfunnellatticer2;
struct FxFnLatticeScratch_fxlattice5drawr3;
struct FxFnLatticeWork_fxfunnellatticer2;
struct FxFnLineDrawWork_fxfnlinedrawn1;
struct FxFnLineScratch_fxfnlinedrawn1;
struct FxFnLineScratch_fxfunnelliner2;
struct FxFnLineWork_fxfunnelliner2;
struct FxFnRingsScratch_fxfunnelrings2r2;
struct FxFnRingsWork_fxfunnelrings2r2;
struct FxFnScratch_fxfnbanddrawn1;
struct FxLat5DrawWork_fxlattice5drawr3;
struct FxLattice9Scratch;
struct FxLattice9Work;
struct FxShells2Scratch_fxshells2placer1;
struct FxShells2Work_fxshells2placer1;

/* Callees of the update, defined after it (their views are the retargeted ones of the funnel family). */
static void fx_funnel_rings2_r2(void* unused, struct FxFnRingsWork_fxfunnelrings2r2* w, struct FxFnRingsScratch_fxfunnelrings2r2* s);
static void fx_funnel_line_r2(void* unused, struct FxFnLineWork_fxfunnelliner2* w, struct FxFnLineScratch_fxfunnelliner2* s);
static void fx_lattice9_place(void* unused, struct FxLattice9Work* w, struct FxLattice9Scratch* s);
static void fx_shells2_place_r1(void* unused, struct FxShells2Work_fxshells2placer1* w, struct FxShells2Scratch_fxshells2placer1* s);
static void fx_funnel_lattice_r2(void* unused, struct FxFnLatticeWork_fxfunnellatticer2* w, struct FxFnLatticeScratch_fxfunnellatticer2* s);
static void fx_fnfl_rings_draw(void* unused, FxFnFlWork* w, FxFnFlRingsScratch* s);
static void fx_fnline_draw_n1(FxWaveHost230* host, struct FxFnLineDrawWork_fxfnlinedrawn1* w, struct FxFnLineScratch_fxfnlinedrawn1* s);
static void fx_fnband_draw_n1(void* unused, struct FxFnBandDrawWork_fxfnbanddrawn1* w, struct FxFnScratch_fxfnbanddrawn1* s);
static void fx_fnhelix_draw_n4(FxWaveHost230* host, struct FxFnHelixDrawWork_fxfnhelixdrawn3_fxfnhelixdrawn4* w, struct FxFnHelixScratch_fxfnhelixdrawn4* s);
static void fx_lattice5_draw_r3(FxWaveHost230* host, struct FxLat5DrawWork_fxlattice5drawr3* w, struct FxFnLatticeScratch_fxlattice5drawr3* s);

#endif /* EFFECT_LIB_FXFNFL_H */
