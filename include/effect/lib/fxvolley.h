/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The volley family (b128, b123; src/effect/lib/volley): up to 12 shots that fly from attachment points of the first
 * target to the second target, one after the other. Each shot has its own aim matrix (the controller's matrix built
 * from the shot's start point and the angles of the line to the target), a glowing two-ring disc that rises on an arc
 * and widens when it lands, and a trail of 32 sprites drawn in the shot's own frame; the impact adds a burst of 128
 * spark pairs, 96 two-layer orbs (the shared fx_pairs128_draw, fx_motes96_place and fx_orbs3_draw bodies) and a
 * point light. FxVolleyWork is the effect's work area (+0x30C of the controller), FxVolleyScratch the per-frame
 * scratch of fx_volley_step.
 */
#ifndef EFFECT_LIB_FXVOLLEY_H
#define EFFECT_LIB_FXVOLLEY_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxVolleyWork {
    /* 0x0000 */ GameTexBuf* tex[5];  /* trail sprite, disc sprite, spark strip, orb, orb glow */
    /* 0x0014 */ Vec cam[4];          /* camera eye and interest at the start, and the shaken copies */
    /* 0x0044 */ Vec pos[12];         /* start point of each shot (attachment point i of the first target) */
    /* 0x00D4 */ Vec dst;             /* the target point (the controller's dst) */
    /* 0x00E0 */ Vec dir;             /* dst - pos[i] of the last shot aimed */
    /* 0x00EC */ Mtx mtx[12];         /* aim matrix of each shot */
    /* 0x032C */ s32 w32c;
    /* 0x0330 */ s32 frame;
    /* 0x0334 */ s32 stage;           /* 5 once the shots have hit (the impact runs), 0xFFFF fade-out, 0x10000 over */
    /* 0x0338 */ s32 count;           /* number of shots (12) */
    /* 0x033C */ s32 hit[12];         /* progress of each shot: 0..0x4000 flight, 0x4000..0x8000 impact */
    /* 0x036C */ s32 rate_fly;
    /* 0x0370 */ s32 rate_hit;
    /* 0x0374 */ f32 arc_r;           /* sideways swing of the flight */
    /* 0x0378 */ f32 arc_h;           /* rise of the flight */
    /* 0x037C */ u8 col37c[4];
    /* 0x0380 */ u8 pad380[0x410 - 0x380];
    /* 0x0410 */ f32 size0;           /* inner and outer radius of the disc */
    /* 0x0414 */ f32 size1;
    /* 0x0418 */ f32 grow;            /* how much the disc widens over the impact */
    /* 0x041C */ f32 flicker;         /* size factor on odd frames */
    /* 0x0420 */ u8 col_in[4];        /* disc centre colour; its alpha is the disc's alpha */
    /* 0x0424 */ u8 col_mid[4];       /* ring 0 rim colour (alpha: the rim's alpha) */
    /* 0x0428 */ u8 col_out[4];       /* ring 1 outer rim colour */
    /* trail: 32 sprites per shot */
    /* 0x042C */ Vec org[12][32];
    /* 0x162C */ s32 prog_t[12][32];
    /* 0x1C2C */ s32 rate_t;
    /* 0x1C30 */ s32 spin_t;
    /* 0x1C34 */ f32 t0;
    /* 0x1C38 */ f32 t1;
    /* 0x1C3C */ f32 t2;
    /* 0x1C40 */ f32 t3;
    /* 0x1C44 */ f32 t4;
    /* 0x1C48 */ u8 col_t[4];
    /* sparks: 128 pairs */
    /* 0x1C4C */ Vec start_m[128];
    /* 0x224C */ s32 prog_m[128];
    /* 0x244C */ s16 lap_m[128];
    /* 0x254C */ f32 f254c;
    /* 0x2550 */ s32 rate_m;
    /* 0x2554 */ s32 acc_m;
    /* 0x2558 */ s32 m2558;
    /* 0x255C */ s32 m255c;
    /* 0x2560 */ f32 m2560;
    /* 0x2564 */ f32 m2564;
    /* 0x2568 */ f32 m2568;
    /* 0x256C */ f32 m256c;
    /* 0x2570 */ u8 col_m[4];
    /* 0x2574 */ f32 tex_w;
    /* 0x2578 */ f32 tex_h;
    /* 0x257C */ s16 cell[4];
    /* orbs: 96 */
    /* 0x2584 */ Vec start_o[96];
    /* 0x2A04 */ s32 prog_o[96];
    /* 0x2B84 */ s16 lap_o[96];
    /* 0x2C44 */ s32 rate_o;
    /* 0x2C48 */ s32 acc_o;
    /* 0x2C4C */ s32 o2c4c;
    /* 0x2C50 */ s32 spin_o;
    /* 0x2C54 */ f32 o2c54;
    /* 0x2C58 */ f32 o2c58;
    /* 0x2C5C */ f32 o2c5c;
    /* 0x2C60 */ f32 o2c60;
    /* 0x2C64 */ u8 col_o1[4];
    /* 0x2C68 */ u8 col_o2[4];
    /* the light */
    /* 0x2C6C */ s32 light_ph;       /* 0 off, 1 rising, 2 falling */
    /* 0x2C70 */ s32 light_lv;
    /* 0x2C74 */ s32 light_slot;
    /* 0x2C78 */ s32 light_flags;
    /* 0x2C7C */ u8 lcol[3];
    /* 0x2C7F */ u8 pad2c7f;
    /* 0x2C80 */ Vec light_pos;
} FxVolleyWork; /* size 0x2C8C */

typedef struct FxVolleyScratch {
    /* 0x0000 */ f32 len[12];         /* distance from each shot's start to the target */
    /* 0x0030 */ Vec pos[12];         /* disc centre of each shot, in the shot's frame */
    /* 0x00C0 */ f32 size[12][2];
    /* 0x0120 */ u8 alpha_in[12][2];
    /* 0x0138 */ u8 alpha_rim[12][2];
    /* 0x0150 */ Vec pos_t[12][32];
    /* 0x1350 */ f32 size_t[12][32];
    /* 0x1950 */ f32 alpha_t[12][32];
    /* 0x1F50 */ Vec pts_m[128][2];
    /* 0x2B50 */ f32 size_m[128];
    /* 0x2D50 */ u8 alpha_m[128];
    /* 0x2DD0 */ Vec pos_o[96];
    /* 0x3250 */ f32 size_o[96];
    /* 0x33D0 */ u8 alpha_o1[96];
    /* 0x3430 */ u8 alpha_o2[96];
    /* 0x3490 */ u8 pad3490[0x3494 - 0x3490];
} FxVolleyScratch; /* size 0x3494 (the step keeps its float conversion temporaries right after it) */

struct FxMotes96Work_fxmotes96placer1;
struct FxMotes96Scratch_fxmotes96placer1;
struct FxOrbs3Work_fxorbs3drawr3;
struct FxOrbs3Scratch_fxorbs3drawr3;

static void fx_volley_place(FxWaveCtl* ctl, FxVolleyWork* w, FxVolleyScratch* sc);
static void fx_volley_disc_draw(FxWaveCtl* ctl, FxVolleyWork* w, FxVolleyScratch* sc);
static void fx_volley_trail_place(FxWaveCtl* ctl, FxVolleyWork* w, FxVolleyScratch* sc);
static void fx_volley_trail_draw(FxWaveCtl* ctl, FxVolleyWork* w, FxVolleyScratch* sc);
static void fx_volley_sparks_place(FxWaveCtl* ctl, FxVolleyWork* w, FxVolleyScratch* sc);
static void fx_motes96_place_r1(void* unused, struct FxMotes96Work_fxmotes96placer1* w, struct FxMotes96Scratch_fxmotes96placer1* s);
static void fx_orbs3_draw_r3(FxOrbView* view3d, struct FxOrbs3Work_fxorbs3drawr3* w, struct FxOrbs3Scratch_fxorbs3drawr3* s);

#endif /* EFFECT_LIB_FXVOLLEY_H */
