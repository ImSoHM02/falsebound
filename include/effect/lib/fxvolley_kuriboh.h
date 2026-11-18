/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The volley-kuri family (z094; src/effect/lib/volley_kuriboh): the volley effect (fxvolley.h: 12 shots with discs and trails, the
 * shared fx_volley_*_r1 bodies) aimed at several targets in turn (shot i flies to target i % the controller's target
 * count), with the Kuriboh finale's impact (fxkuriboh.h): 128 spark pairs and 64 two-layer motes placed round the origin
 * and drawn once per target, each target with its own matrix, plus the volley's point light. FxVkWork is the effect's
 * work area (+0x30C of the controller), FxVkScratch the step's scratch. Member names follow FxVolleyWork for the shots
 * and FxKuriWork for the impact, so the copied bodies read like their sources.
 */
#ifndef EFFECT_LIB_FXVOLLEY_KURIBOH_H
#define EFFECT_LIB_FXVOLLEY_KURIBOH_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxVkWork {
    /* 0x0000 */ GameTexBuf* tex[5];  /* trail sprite, disc sprite, spark strip, orb, orb glow */
    /* 0x0014 */ Vec cam[4];          /* unused here (the volley's camera copies) */
    /* 0x0044 */ Vec pos[12];         /* start point of each shot */
    /* 0x00D4 */ Vec dir;             /* dst - pos[i] of the last shot aimed */
    /* 0x00E0 */ Mtx smtx[12];        /* aim matrix of each shot */
    /* 0x0320 */ Vec bpos[6];         /* the target points (taken on the first frame) */
    /* 0x0368 */ Vec dst;             /* the target point of the last shot aimed */
    /* 0x0374 */ s32 cur;             /* the target whose matrix the per-target draws use */
    /* 0x0378 */ s32 w378;
    /* 0x037C */ s32 w37c;
    /* 0x0380 */ s32 w380;
    /* 0x0384 */ s32 w384;
    /* 0x0388 */ s32 w388;
    /* 0x038C */ s32 w38c;
    /* 0x0390 */ s32 frame;
    /* 0x0394 */ s32 stage;           /* 5 once the shots have hit (the impact runs), 0xFFFF fade-out, 0x10000 over */
    /* 0x0398 */ s32 count;           /* number of shots (12) */
    /* 0x039C */ s32 hit[12];         /* progress of each shot: 0..0x4000 flight, 0x4000..0x8000 impact */
    /* 0x03CC */ s32 rate_fly;
    /* 0x03D0 */ s32 rate_hit;
    /* 0x03D4 */ f32 arc_r;
    /* 0x03D8 */ f32 arc_h;
    /* 0x03DC */ u8 col3dc[4];
    /* 0x03E0 */ u8 pad3e0[0x470 - 0x3E0];
    /* 0x0470 */ f32 size0;
    /* 0x0474 */ f32 size1;
    /* 0x0478 */ f32 grow;
    /* 0x047C */ f32 flicker;
    /* 0x0480 */ u8 col_in[4];
    /* 0x0484 */ u8 col_mid[4];
    /* 0x0488 */ u8 col_out[4];
    /* trail: 32 sprites per shot */
    /* 0x048C */ Vec org[12][32];
    /* 0x168C */ s32 prog_t[12][32];
    /* 0x1C8C */ s32 rate_t;
    /* 0x1C90 */ s32 spin_t;
    /* 0x1C94 */ f32 t0;
    /* 0x1C98 */ f32 t1;
    /* 0x1C9C */ f32 t2;
    /* 0x1CA0 */ f32 t3;
    /* 0x1CA4 */ f32 t4;
    /* 0x1CA8 */ u8 col_t[4];
    /* the 128 spark pairs */
    /* 0x1CAC */ s32 prog2[128];
    /* 0x1EAC */ s16 lap2[128];
    /* 0x1FAC */ f32 flick2;
    /* 0x1FB0 */ s32 rate2;
    /* 0x1FB4 */ s32 step2;
    /* 0x1FB8 */ s32 g1fb8;
    /* 0x1FBC */ s32 g1fbc;
    /* 0x1FC0 */ f32 r2;              /* sphere radius */
    /* 0x1FC4 */ f32 size2;
    /* 0x1FC8 */ f32 size_swing2;
    /* 0x1FCC */ f32 size_wobble2;
    /* 0x1FD0 */ u8 col2[4];          /* the fourth byte is the largest alpha */
    /* 0x1FD4 */ f32 tw2;
    /* 0x1FD8 */ f32 th2;
    /* 0x1FDC */ s16 cx2;
    /* 0x1FDE */ s16 cy2;
    /* 0x1FE0 */ s16 cw2;
    /* 0x1FE2 */ s16 ch2;
    /* 0x1FE4 */ Mtx mtx[3];          /* per target */
    /* the 64 two-layer motes */
    /* 0x2074 */ s32 prog3[64];
    /* 0x2174 */ s16 lap3[64];
    /* 0x21F4 */ s32 rate3;
    /* 0x21F8 */ s32 step3;
    /* 0x21FC */ s32 g21fc;
    /* 0x2200 */ s32 spin3;
    /* 0x2204 */ f32 r3;
    /* 0x2208 */ f32 size3;
    /* 0x220C */ f32 size_swing3;
    /* 0x2210 */ f32 size_wobble3;
    /* 0x2214 */ u8 col3[8];          /* layer 1 colour and alpha, layer 2 colour and largest alpha */
    /* the light */
    /* 0x221C */ s32 light_ph;        /* 0 off, 1 rising, 2 falling */
    /* 0x2220 */ s32 light_lv;
    /* 0x2224 */ s32 light_slot;
    /* 0x2228 */ s32 light_flags;
    /* 0x222C */ u8 lcol[3];
    /* 0x222F */ u8 pad222f;
    /* 0x2230 */ Vec light_pos;
} FxVkWork; /* size 0x223C */

typedef struct FxVkScratch {
    /* 0x0000 */ f32 len[12];         /* distance from each shot's start to its target */
    /* 0x0030 */ Vec pos[12];         /* disc centre of each shot, in the shot's frame */
    /* 0x00C0 */ f32 size[12][2];
    /* 0x0120 */ u8 alpha_in[12][2];
    /* 0x0138 */ u8 alpha_rim[12][2];
    /* 0x0150 */ Vec pos_t[12][32];
    /* 0x1350 */ f32 size_t[12][32];
    /* 0x1950 */ f32 alpha_t[12][32];
    /* 0x1F50 */ Vec pair[128][2];    /* spark pairs (relative to the target) */
    /* 0x2B50 */ f32 pair_size[128];
    /* 0x2D50 */ u8 pair_alpha[128];
    /* 0x2DD0 */ Vec mote[64];        /* two-layer motes (relative to the target) */
    /* 0x30D0 */ Vec mote2[64];
    /* 0x33D0 */ f32 mote_size[64];
    /* 0x34D0 */ u8 mote_a1[64];
    /* 0x3510 */ u8 mote_a2[64];
} FxVkScratch; /* size 0x3550 */

#endif /* EFFECT_LIB_FXVOLLEY_KURIBOH_H */
