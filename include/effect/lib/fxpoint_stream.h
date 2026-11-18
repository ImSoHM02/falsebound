/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * b031's stream (src/effect/lib/point_stream): the path stream of fxpath2.h without the path. Ring A is the 128-mote spray of
 * fx_motes128f_place (between the host's two points), ring B 20 sprites round the second point, ring C eight sprites
 * trailing off each ring B sprite and ring D a glint on every ring C sprite. FxPb31Work is FxPath3Work with the path
 * members (corners, current end, segment counters) taken out and the two points kept in their place; its head is the
 * same as FxMotes128fWork's. FxPb31Scratch is FxPath2Scratch cut to one segment of 20 and 8 instead of 3 x 18 and 6.
 */
#ifndef EFFECT_LIB_FXPOINT_STREAM_H
#define EFFECT_LIB_FXPOINT_STREAM_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxPb31Work {
    /* 0x0000 */ GameTexBuf* tex[4]; /* ring A sprite, ring B/C atlas sprite, glint sprite, unused */
    /* 0x0010 */ s32 flags;
    /* 0x0014 */ s32 frame;
    /* 0x0018 */ s32 stage;          /* grows to 0xFFFF while the effect runs, 0x10000 when it is over */
    /* 0x001C */ s32 sub;            /* 0: ring A starting, 1: B and C run, 2: A has ended, 3: B has ended */
    /* 0x0020 */ Vec src;            /* the host's first point (copied every frame) */
    /* 0x002C */ Vec dst;            /* the host's second point: the centre of ring B */
    /* 0x0038 */ s32 blend_a;        /* blend mode of ring A, -1 = none */
    /* 0x003C */ s32 w3c;
    /* 0x0040 */ s32 w40;
    /* ring A: 128 motes */
    /* 0x0044 */ Vec start[128];
    /* 0x0644 */ Vec end[128];
    /* 0x0C44 */ s32 prog_a[128];
    /* 0x0E44 */ s16 live_a[128];
    /* 0x0F44 */ s32 rate_a;
    /* 0x0F48 */ f32 r0;
    /* 0x0F4C */ f32 r1;
    /* 0x0F50 */ f32 r2;
    /* 0x0F54 */ f32 s0;
    /* 0x0F58 */ f32 s1;
    /* 0x0F5C */ f32 s2;
    /* 0x0F60 */ f32 f60;
    /* 0x0F64 */ s16 atlas_a[6];     /* width, height, first cell u, v, cell width, height (texels) */
    /* 0x0F70 */ u8 col_a[4];
    /* 0x0F74 */ s32 blend_b;        /* blend mode of ring C, -1 = none */
    /* ring B: 20 sprites round the second point */
    /* 0x0F78 */ s32 prog_b[20];
    /* 0x0FC8 */ s32 rate_b;
    /* 0x0FCC */ f32 b0;
    /* 0x0FD0 */ f32 b1;
    /* 0x0FD4 */ f32 b2;
    /* 0x0FD8 */ f32 b3;
    /* 0x0FDC */ u8 col_b[4];
    /* ring C: eight sprites trailing off each ring B sprite */
    /* 0x0FE0 */ Vec org_c[20][8];
    /* 0x1760 */ s16 live_c[20][8];
    /* 0x18A0 */ s32 prog_c[20][8];
    /* 0x1B20 */ s32 rate_c;
    /* 0x1B24 */ f32 c0;
    /* 0x1B28 */ f32 c1;
    /* 0x1B2C */ f32 c2;
    /* 0x1B30 */ f32 c3;
    /* 0x1B34 */ u8 col_c[4];
    /* 0x1B38 */ s16 atlas_c[6];
    /* 0x1B44 */ f32 d0;             /* glint size */
    /* 0x1B48 */ f32 d1;
    /* 0x1B4C */ u8 col_d[4];
} FxPb31Work; /* size 0x1B50; the dual orb rings (FxDual128Work) follow */

typedef struct FxPb31Scratch {
    /* 0x0000 */ Vec pts_a[128];
    /* 0x0600 */ f32 size_a[128];
    /* 0x0800 */ u8 alpha_a[128];
    /* 0x0880 */ Vec pos_b[20];
    /* 0x0970 */ f32 size_b[20];
    /* 0x09C0 */ u8 alpha_b[20];
    /* 0x09D4 */ Vec pos_c[20][8];
    /* 0x1154 */ f32 size_c[20][8];
    /* 0x13D4 */ u8 alpha_c[20][8];
    /* 0x1474 */ Vec pos_d[20][8];
    /* 0x1BF4 */ f32 size_d[20][8];
    /* 0x1E74 */ u8 alpha_d[20][8];
} FxPb31Scratch; /* size 0x1F14 */

struct FxMotes128fWork;
struct FxMotes128fScratch;

/* fx_pb31_init: declared in b031.c (the module's start is compiled after _unresolved, in .init). */
static void fx_pb31_update(FxOrb64Ctl* ctl, s32 cmd, FxPb31Work* w);
static void fx_motes128f_place(void* unused, struct FxMotes128fWork* w, struct FxMotes128fScratch* s);
static void fx_pb31_draw_a(FxOrb64Ctl* ctl, FxPb31Work* w, FxPb31Scratch* sc);
static void fx_pb31_place_bc(FxOrb64Ctl* ctl, FxPb31Work* w, FxPb31Scratch* sc);
static void fx_pb31_draw_bc(FxOrb64Ctl* ctl, FxPb31Work* w, FxPb31Scratch* sc);

#endif /* EFFECT_LIB_FXPOINT_STREAM_H */
