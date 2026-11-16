/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "arc" part of the stream burst modules b082 and b137 (src/effect/lib/arc): six textured lightning ribbons
 * between the two targets. Each ribbon is a polyline of 25 points (the straight line between its two end points, which
 * are attachment points of the targets, plus two sine wobbles of different frequencies) drawn as 24 flat segments
 * (fx_line_quads3) with a scrolling texture. FxArcWork is the part's work area (at +0xD2C of the burst's controller),
 * FxArcScratch the per-frame scratch that the step builds on its stack.
 */
#ifndef EFFECT_LIB_FXARC_H
#define EFFECT_LIB_FXARC_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxArcWork {
    /* 0x000 */ GameTexBuf* tex[3];  /* 0x31, 0x25, 0x11; the third is the ribbon texture */
    /* 0x00C */ Vec p0;              /* the source point of this frame */
    /* 0x018 */ s32 frame;
    /* 0x01C */ s32 stage;           /* 0xFFFF starts the end, 0x10000 means over */
    /* 0x020 */ s32 w20;
    /* 0x024 */ f32 w24;
    /* 0x028 */ s32 fade;            /* grows to 0x4000 while the effect ends */
    /* 0x02C */ s32 w2c;
    /* 0x030 */ s32 nids;            /* number of id pairs */
    /* 0x034 */ s32 ids[21][2];      /* effect ids that the battle model is asked for, in a shuffled order */
    /* 0x0DC */ u8 pad_dc[0x134 - 0xDC];
    /* 0x134 */ Vec a[6];            /* start of ribbon j: the attachment points 1, 3, 5 ... of the first target */
    /* 0x17C */ Vec b[6];            /* end of ribbon j: the attachment points 2, 4, 6 ... */
    /* 0x1C4 */ s32 lap[6];
    /* 0x1DC */ s32 prog[6];
    /* 0x1F4 */ s32 rate;
    /* 0x1F8 */ s32 n1f8;
    /* 0x1FC */ f32 width_max;
    /* 0x200 */ f32 width;           /* half width of the ribbon bands; shrinks at the end */
    /* 0x204 */ f32 outer_k;         /* outer band factor of fx_line_quads3 */
    /* 0x208 */ f32 w208;
    /* 0x20C */ f32 w20c;
    /* 0x210 */ f32 w210;
    /* 0x214 */ s16 w214;
    /* 0x216 */ s16 w216;
    /* 0x218 */ s16 w218;
    /* 0x21A */ s16 w21a;
    /* 0x21C */ s16 w21c;
    /* 0x21E */ s16 w21e;
    /* 0x220 */ u8 col0[4];          /* colour of the inner vertices */
    /* 0x224 */ u8 col1[4];          /* colour of the outer vertices */
    /* 0x228 */ s16 tex_w;
    /* 0x22A */ s16 tex_cells;
    /* 0x22C */ s16 scroll;
    /* 0x22E */ u8 pad22e[2];
    /* 0x230 */ s32 light_lv;
    /* 0x234 */ s32 light_slot;
    /* 0x238 */ s32 light_flags;
    /* 0x23C */ u8 light_rgb[4];
    /* 0x240 */ Vec light_pos;
} FxArcWork; /* size 0x24C */

typedef struct FxArcScratch {
    /* 0x000 */ Vec src;
    /* 0x00C */ Vec dst;
    /* 0x018 */ Vec dir;
    /* 0x024 */ f32 len;
    /* 0x028 */ u8 pad28[0x394 - 0x28];
    /* 0x394 */ Vec pts[6][25];      /* the ribbon points, then in screen space */
    /* 0xA9C */ u8 pada9c[4];
} FxArcScratch; /* size 0xAA0 */

/* fx_arc_init is declared in b082.c after the .init pragma (CodeWarrior puts a function in the section current at its
 * first declaration). */
static void fx_arc_place(FxWaveCtl* ctl, FxArcWork* w, FxArcScratch* s);
static void fx_arc_draw(FxWaveHost230* host, FxArcWork* w, FxArcScratch* s);
static void fx_arc_step(FxWaveCtl* ctl, s32 unused, FxArcWork* w);

#endif /* EFFECT_LIB_FXARC_H */
