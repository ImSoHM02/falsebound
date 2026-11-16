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
    /* 0x004 */ GameTexBuf* tex1;
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padc[0x14 - 0xC];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;           /* frame counter */
    /* 0x024 */ s32 stage;         /* 4: rings, 5: all, 0xFFFF: closing, 0x10000: done */
    /* 0x028 */ s32 autop;         /* < 0: the stage follows the frame counter */
    /* 0x02C */ f32 k2c;
    /* 0x030 */ s32 fade;
    /* 0x034 */ f32 zmin;          /* quads nearer than this are not drawn */
    /* 0x038 */ f32 zmax;         /* the largest depth drawn by the cylinders */
    /* 0x03C */ f32 zoff;
    /* 0x040 */ s32 phase;
    /* 0x044 */ s32 rate_cyl;
    /* 0x048 */ f32 k48;
    /* 0x04C */ f32 cr;            /* radius of the cylinders */
    /* 0x050 */ f32 wob;           /* wobble of the radius */
    /* 0x054 */ f32 k54;
    /* 0x058 */ s32 scroll_rate;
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
    /* 0x0F4 */ s32 rate_b;
    /* 0x0F8 */ f32 kb[4];
    /* 0x108 */ s16 tb[6];
    /* 0x114 */ u8 colB[4];
    /* 0x118 */ s32 progC[16];
    /* 0x158 */ s32 doneC[16];
    /* 0x198 */ s32 rate_c;
    /* 0x19C */ f32 kc[6];
    /* 0x1B4 */ s16 tc[6];
    /* 0x1C0 */ u8 colC[3];
    /* 0x1C3 */ u8 amaxC;
    /* 0x1C4 */ f32 zoffA;
    /* 0x1C8 */ s32 progA[48];
    /* 0x288 */ s32 rate_a;
    /* 0x28C */ f32 ka[4];
    /* 0x29C */ f32 f29c;
    /* 0x2A0 */ f32 f2a0;
    /* 0x2A4 */ s16 ts[6];
    /* 0x2B0 */ u8 colA[4];
    /* 0x2B4 */ s32 light_lv;
    /* 0x2B8 */ s32 light_slot;
    /* 0x2BC */ s32 light_flags;
    /* 0x2C0 */ u8 lr;
    /* 0x2C1 */ u8 lg;
    /* 0x2C2 */ u8 lb;
    /* 0x2C3 */ u8 pad2c3;
    /* 0x2C4 */ Vec light_pos;
} FxSwirlWork;

/*
 * The swirl work area of b117's variant: the b037 family's FxSwirlWork with one more float (`kx`) at 0x48, so that
 * everything behind it sits 4 bytes higher (the bodies of b117 are the family's with this type).
 */
typedef struct FxSwirl4Work {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ GameTexBuf* tex1;
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padc[0x14 - 0xC];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;           /* frame counter */
    /* 0x024 */ s32 stage;         /* 4: rings, 5: all, 0xFFFF: closing, 0x10000: done */
    /* 0x028 */ s32 autop;         /* < 0: the stage follows the frame counter */
    /* 0x02C */ f32 k2c;
    /* 0x030 */ s32 fade;
    /* 0x034 */ f32 zmin;          /* quads nearer than this are not drawn */
    /* 0x038 */ f32 zmax;         /* the largest depth drawn by the cylinders */
    /* 0x03C */ f32 zoff;
    /* 0x040 */ s32 phase;
    /* 0x044 */ s32 rate_cyl;
    /* 0x048 */ f32 kx;
    /* 0x04C */ f32 k48;
    /* 0x050 */ f32 cr;            /* radius of the cylinders */
    /* 0x054 */ f32 wob;           /* wobble of the radius */
    /* 0x058 */ f32 k54;
    /* 0x05C */ s32 scroll_rate;
    /* 0x060 */ s16 su;           /* texture scroll of the cylinders per frame (u, v) */
    /* 0x062 */ s16 sv;
    /* 0x064 */ s16 tw;           /* texture size */
    /* 0x066 */ s16 th;
    /* 0x068 */ s16 du;           /* texture step per quad */
    /* 0x06A */ s16 dv;
    /* 0x06C */ u8 cA[4];         /* cylinder colours: A (top), B (bottom) */
    /* 0x070 */ u8 cB[4];
    /* 0x074 */ f32 zoff2;
    /* 0x078 */ s32 progB[32];
    /* 0x0F8 */ s32 rate_b;
    /* 0x0FC */ f32 kb[4];
    /* 0x10C */ s16 tb[6];
    /* 0x118 */ u8 colB[4];
    /* 0x11C */ s32 progC[16];
    /* 0x15C */ s32 doneC[16];
    /* 0x19C */ s32 rate_c;
    /* 0x1A0 */ f32 kc[6];
    /* 0x1B8 */ s16 tc[6];
    /* 0x1C4 */ u8 colC[3];
    /* 0x1C7 */ u8 amaxC;
    /* 0x1C8 */ f32 zoffA;
    /* 0x1CC */ s32 progA[48];
    /* 0x28C */ s32 rate_a;
    /* 0x290 */ f32 ka[4];
    /* 0x2A0 */ f32 f29c;
    /* 0x2A4 */ f32 f2a0;
    /* 0x2A8 */ s16 ts[6];
    /* 0x2B4 */ u8 colA[4];
    /* 0x2B8 */ s32 light_lv;
    /* 0x2BC */ s32 light_slot;
    /* 0x2C0 */ s32 light_flags;
    /* 0x2C4 */ u8 lr;
    /* 0x2C5 */ u8 lg;
    /* 0x2C6 */ u8 lb;
    /* 0x2C7 */ u8 pad2c3;
    /* 0x2C8 */ Vec light_pos;
} FxSwirl4Work;

/* The scratch of b117's swirl update: the b037 family's with 17 cylinder rings instead of 33. */
typedef struct FxSwirl4Scratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir;
    /* 0x0024 */ f32 base_y;          /* base height */
    /* 0x0028 */ f32 span_y;          /* height span */
    /* 0x002C */ u8 pad2c[0x38 - 0x2C];
    /* 0x0038 */ Vec cylA[17][13];
    /* 0x0A94 */ Vec cylB[17][13];
    /* 0x14F0 */ Vec ringB[32][16];
    /* 0x2CF0 */ f32 sizeB[32][16];
    /* 0x34F0 */ Vec ringC[16][16];
    /* 0x40F0 */ f32 sizeC[16][16];
    /* 0x44F0 */ u8 alphaC[16];
    /* 0x4500 */ Vec ringA[2][48];
    /* 0x4980 */ f32 sizeA[2][48];
} FxSwirl4Scratch;

typedef struct FxSwirlScratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir;
    /* 0x0024 */ f32 base_y;          /* base height */
    /* 0x0028 */ f32 span_y;          /* height span */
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

/*
 * The second state of effect b118 (src/effect/lib/swirl/fx_swirl2_*.inc), right after the swirl state: 64 glowing
 * squares that fall from the source point along a sine curve. `prog` is the progress of each square (0x4000 = one
 * lap), `hit` marks the ones that have started.
 */
typedef struct FxSwirl2Work {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ GameTexBuf* tex1;
    /* 0x008 */ GameTexBuf* tex2;
    /* 0x00C */ u8 padc[0x24 - 0xC];
    /* 0x024 */ Vec b;
    /* 0x030 */ Vec a;
    /* 0x03C */ u32 flags;
    /* 0x040 */ s32 frame;
    /* 0x044 */ s32 stage;        /* 0xFFFF: closing, 0x10000: done */
    /* 0x048 */ f32 src_y;
    /* 0x04C */ Vec pos[64];      /* where each square restarts */
    /* 0x34C */ s32 prog[64];
    /* 0x44C */ s32 rate;
    /* 0x450 */ s16 hit[64];
    /* 0x4D0 */ f32 k4d0;
    /* 0x4D4 */ f32 k4d4;
    /* 0x4D8 */ f32 size_grow;
    /* 0x4DC */ f32 size_base;
    /* 0x4E0 */ f32 size_wobble;
    /* 0x4E4 */ u8 col[3];
    /* 0x4E7 */ u8 alpha;
    /* 0x4E8 */ f32 tex_w;
    /* 0x4EC */ f32 tex_h;
    /* 0x4F0 */ s16 tx;
    /* 0x4F2 */ s16 ty;
    /* 0x4F4 */ s16 tw;
    /* 0x4F6 */ s16 th;
    /* 0x4F8 */ s32 k4f8;
    /* 0x4FC */ s32 k4fc;
    /* 0x500 */ s32 k500;
    /* 0x504 */ u8 c504;
    /* 0x505 */ u8 c505;
    /* 0x506 */ u8 c506;
} FxSwirl2Work;

typedef struct FxSwirl2Scratch {
    /* 0x000 */ Vec pos[64];
    /* 0x300 */ f32 scale[64];
    /* 0x400 */ u8 alpha[64];
    /* 0x440 */ f32 k;
} FxSwirl2Scratch;

#endif /* EFFECT_LIB_FXSWIRL_H */
