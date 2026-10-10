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
    /* 0x000 */ u8 pad0[0x38];
    /* 0x038 */ Vec src;
    /* 0x044 */ Vec p2;
    /* 0x050 */ u8 pad50[0x74 - 0x50];
    /* 0x074 */ Vec center;
    /* 0x080 */ u8 pad80[0x230 - 0x80];
    /* 0x230 */ Mtx view;
    /* 0x260 */ u8 pad260[0x2CC - 0x260];
    /* 0x2CC */ s32 running;
} FxGridTop;

/*
 * Work area of the 24 x 16 grid effect (b012 family): 24 rows, each with 16 points that have two progress
 * counters (`prog_a`, restarted from the row's counter while `prog_b` is negative).
 */
typedef struct FxGridWork {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x40 - 8];
    /* 0x040 */ s32 frame;
    /* 0x044 */ s32 mode;           /* 0xFFFF: stopping at the end, 0x10000: finished */
    /* 0x048 */ s32 stage;          /* 1 once the first mote is far enough */
    /* 0x04C */ u8 pad4C[0x54 - 0x4C];
    /* 0x054 */ Vec start[64];
    /* 0x354 */ Vec end[64];
    /* 0x654 */ s32 mote_prog[64];
    /* 0x754 */ s32 mote_rate;
    /* 0x758 */ u8 pad758[0x77C - 0x758];
    /* 0x77C */ s32 row_prog[24];
    /* 0x7DC */ s32 row_rate;
    /* 0x7E0 */ f32 row_k;
    /* 0x7E4 */ f32 row_m;
    /* 0x7E8 */ f32 row_y;
    /* 0x7EC */ f32 row_dy;
    /* 0x7F0 */ u8 row_color[3];
    /* 0x7F3 */ u8 row_alpha;
    /* 0x7F4 */ s32 prog_a[24][16];
    /* 0xDF4 */ s32 prog_b[24][16];
    /* 0x13F4 */ s32 grid_rate;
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

/* b012 family: the motes' and sprites' views of the grid effect's work area (see fx_motes64_place, fx_sprites64_draw). */
typedef struct FxMotes64Host {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ Vec src;
    /* 0x44 */ Vec p2;
} FxMotes64Host;

typedef struct FxMotes64Work {
    /* 0x000 */ u8 pad0[0x4C];
    /* 0x04C */ s32 mode;
    /* 0x050 */ u8 pad50[4];
    /* 0x054 */ Vec start[64];
    /* 0x354 */ Vec end[64];
    /* 0x654 */ s32 prog[64];
    /* 0x754 */ u8 pad754[4];
    /* 0x758 */ f32 kA;
    /* 0x75C */ f32 kB;
    /* 0x760 */ f32 kC;
    /* 0x764 */ u8 pad764[0x773 - 0x764];
    /* 0x773 */ u8 amax1;
    /* 0x774 */ u8 pad774[3];
    /* 0x777 */ u8 amax2;
} FxMotes64Work;

typedef struct FxMotes64Scratch {
    /* 0x000 */ Vec pts[64];
    /* 0x300 */ f32 size[64];
    /* 0x400 */ u8 alpha1[64];
    /* 0x440 */ u8 alpha2[64];
} FxMotes64Scratch;

typedef struct FxSprites64Work {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ u8 pad4[4];
    /* 0x008 */ GameTexBuf* tex1;
    /* 0x00C */ u8 padc[0x654 - 0xC];
    /* 0x654 */ s32 prog[64];
    /* 0x754 */ u8 pad754[0x770 - 0x754];
    /* 0x770 */ u8 col[3];
} FxSprites64Work;

typedef struct FxSprites64Scratch {
    /* 0x000 */ Vec pts[64];
    /* 0x300 */ f32 size[64];
    /* 0x400 */ u8 alpha[64];
} FxSprites64Scratch;

/*
 * Work area and scratch of the 128-orb effect with two glow layers (b001 family, fx_orbs3_draw): per orb a
 * progress counter, a position, a size and two alpha values (the second layer has its own colour, scaled
 * by the alpha over a maximum).
 */
typedef struct FxOrbs3Work {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ GameTexBuf* tex0;
    /* 0x0008 */ GameTexBuf* tex1;
    /* 0x000C */ u8 padC[0x4C - 0xC];
    /* 0x004C */ s32 step;
    /* 0x0050 */ u8 pad50[0x2708 - 0x50];
    /* 0x2708 */ s32 prog[128];
    /* 0x2908 */ u8 pad2908[0x2A14 - 0x2908];
    /* 0x2A14 */ s32 spin;
    /* 0x2A18 */ u8 pad2A18[0x2A28 - 0x2A18];
    /* 0x2A28 */ u8 col1[3];
    /* 0x2A2B */ u8 pad2A2B;
    /* 0x2A2C */ u8 col2[3];
    /* 0x2A2F */ u8 col2_max;
} FxOrbs3Work;

typedef struct FxOrbs3Scratch {
    /* 0x0000 */ u8 pad0[0x2DD0];
    /* 0x2DD0 */ Vec pos[128];
    /* 0x33D0 */ f32 size[128];
    /* 0x35D0 */ u8 alpha1[128];
    /* 0x3650 */ u8 alpha2[128];
} FxOrbs3Scratch;

/*
 * Work area and scratch of the chain effect (b001 family: up to 4 chains of 16 points that grow from a start
 * point towards a common end point; fx_chain_place fills the scratch, fx_chain_draw draws it).
 */
typedef struct FxChainWork {
    /* 0x000 */ u8 pad0[0x4C];
    /* 0x04C */ s32 step;
    /* 0x050 */ u8 pad50[4];
    /* 0x054 */ s32 count;          /* chains in use (at most 4) */
    /* 0x058 */ Vec from[4];        /* start point of each chain */
    /* 0x088 */ Vec to;             /* the common end point */
    /* 0x094 */ u8 pad94[0xC4 - 0x94];
    /* 0x0C4 */ s32 prog[4][16];    /* progress of each point; the point is placed while it grows to 0x4000 */
    /* 0x1C4 */ u8 pad1C4[0x1F4 - 0x1C4];
    /* 0x1F4 */ f32 width[2];       /* the two ribbons' base widths */
    /* 0x1FC */ f32 taper[16];      /* width factor of each point along the chain */
    /* 0x23C */ f32 grow;
    /* 0x240 */ u8 rgb[3][3];       /* colour stops: [component][centre, middle, rim] */
    /* 0x249 */ u8 col[16][3];
} FxChainWork;

typedef struct FxChainScratch {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ Vec pts[4][16];
    /* 0x310 */ f32 size[4][16][2];
    /* 0x510 */ u8 col[4][16][3];
} FxChainScratch;


typedef struct FxMotes256bHost {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ Vec src;
} FxMotes256bHost;

typedef struct FxMotes256bWork {
    /* 0x0000 */ GameTexBuf* tex;
    /* 0x0004 */ Vec center;
    /* 0x0010 */ s32 prog[256];
    /* 0x0410 */ s16 lap[256];
    /* 0x0610 */ Vec start[256];
    /* 0x1210 */ s32 mode;           /* 0xFFFF: the motes stop at the end, else they wrap; 0x10000 when all stopped */
    /* 0x1214 */ s32 flag;
    /* 0x1218 */ s32 k1218;
    /* 0x121C */ s32 k121C;
    /* 0x1220 */ s32 k1220;
    /* 0x1224 */ s32 k1224;
    /* 0x1228 */ s32 k1228;
    /* 0x122C */ s32 k122C;
    /* 0x1230 */ f32 k1230;
    /* 0x1234 */ f32 k1234;
    /* 0x1238 */ f32 k1238;
    /* 0x123C */ f32 k123C;
    /* 0x1240 */ f32 k1240;
    /* 0x1244 */ u8 pad1244[3];
    /* 0x1247 */ u8 amax;
    /* 0x1248 */ u8 alpha[256];
} FxMotes256bWork;

typedef struct FxMotes256bScratch {
    /* 0x0000 */ Vec pts[256];
    /* 0x0C00 */ f32 size[256];
    /* 0x1000 */ s32 live[256];
} FxMotes256bScratch;

#endif /* EFFECT_LIB_FXMESH_H */
