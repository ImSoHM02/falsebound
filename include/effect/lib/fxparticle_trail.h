/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The 48-particle trail of b084 and b119 (src/effect/lib/particle_trail): 48 glowing particles follow a path between two
 * attachment points of the battle model, shedding rings (8 points per particle) and sparks (16 short segments per
 * particle). The two modules share every body; they differ in the joints, the frames and the colours of the start.
 */
#ifndef EFFECT_LIB_FXPARTICLE_TRAIL_H
#define EFFECT_LIB_FXPARTICLE_TRAIL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Particles in the trail; each one owns 8 ring points and 16 sparks. */
#define FX_TR48_N 0x30

/*
 * The state of the effect, at +0x30C of the work area. Progress values are
 * fixed point, 0x4000 = 1.0; the angles passed to math_sin use 0x10000 per
 * turn.
 */
typedef struct FxTr48Fx {
    /* 0x000 */ GameTexBuf* tex[3];                /* images: tex[0] trail, tex[1] ring, tex[2] unused here */
    /* 0x00C */ Vec joint[8];                  /* attachment points of the source model, refreshed every frame */
    /* 0x06C */ Vec end;                       /* end of the path (work.b) */
    /* 0x078 */ u8 pad_78[0x18];
    /* 0x090 */ u32 flags;
    /* 0x094 */ s32 time;                      /* frames since the effect started to run */
    /* 0x098 */ s32 progress;                  /* 0x10000 when the particles stop being replaced */
    /* 0x09C */ Vec target[FX_TR48_N];            /* where each particle is headed (one of the joints) */
    /* 0x2DC */ s16 state[FX_TR48_N];             /* 0 idle, 1 started, 2..0xB running, 0xA restarted */
    /* 0x33C */ s32 joint_count;
    /* 0x340 */ s32 prog[FX_TR48_N];              /* trail progress, 0x4000 = done */
    /* 0x400 */ s32 speed;
    /* 0x404 */ s32 step;                      /* progress distance between the two points of a trail segment */
    /* 0x408 */ f32 radius;
    /* 0x40C */ u8 color[4];
    /* 0x410 */ Vec origin[FX_TR48_N];            /* where each particle's rings and sparks hang */
    /* 0x650 */ s32 ring_prog[FX_TR48_N][8];
    /* 0xC50 */ s16 ring_state[FX_TR48_N];        /* 0 idle, 1 running, 2 finished */
    /* 0xCB0 */ s32 ring_speed;
    /* 0xCB4 */ s32 ring_accel;
    /* 0xCB8 */ s32 ring_c;
    /* 0xCBC */ s32 ring_spin;
    /* 0xCC0 */ f32 ring_r0;
    /* 0xCC4 */ f32 ring_r1;
    /* 0xCC8 */ f32 ring_r2;
    /* 0xCCC */ u8 ring_color[4];
    /* 0xCD0 */ u8 pad_cd0[0x240];
    /* 0xF10 */ s32 spark_prog[FX_TR48_N][16];
    /* 0x1B10 */ s16 spark_state[FX_TR48_N];
    /* 0x1B70 */ s32 spark_step;
    /* 0x1B74 */ s32 spark_speed;
    /* 0x1B78 */ s32 spark_accel;
    /* 0x1B7C */ s32 spark_c;
    /* 0x1B80 */ s32 spark_spin;
    /* 0x1B84 */ f32 spark_r0;
    /* 0x1B88 */ f32 spark_r1;
    /* 0x1B8C */ f32 spark_r2;
    /* 0x1B90 */ f32 tex_w;
    /* 0x1B94 */ f32 tex_h;
    /* 0x1B98 */ s16 tex_u0;
    /* 0x1B9A */ s16 tex_v0;
    /* 0x1B9C */ s16 tex_u1;
    /* 0x1B9E */ s16 tex_v1;
    /* 0x1BA0 */ u8 spark_color[4];
} FxTr48Fx; /* size 0x1BA4 */

/* The start of the work area. */
typedef struct FxTr48Work {
    /* 0x000 */ s32 frame;
    /* 0x004 */ u8 pad_4[0x34];
    /* 0x038 */ Vec a;           /* attachment point 0 of the source model */
    /* 0x044 */ Vec b;           /* attachment point 0 of the target model */
    /* 0x050 */ Vec d;           /* b - a */
    /* 0x05C */ Vec e;           /* d scaled by `spread` / 65536 */
    /* 0x068 */ Vec a0;          /* a, b and d of the first frame */
    /* 0x074 */ Vec b0;
    /* 0x080 */ Vec d0;
    /* 0x08C */ u8 pad_8c[0x218 - 0x8C];
    /* 0x218 */ f32 unk218[3];
    /* 0x224 */ s32 unk224[3];
    /* 0x230 */ Mtx view;        /* the camera's view matrix */
    /* 0x260 */ Mtx facing;      /* rotation that faces the camera */
    /* 0x290 */ u8 pad_290[0x2C0 - 0x290];
    /* 0x2C0 */ s32 spread;
    /* 0x2C4 */ u8 pad_2c4[4];
    /* 0x2C8 */ s32 finished;
    /* 0x2CC */ s32 running;
    /* 0x2D0 */ u8 pad_2d0[0x30C - 0x2D0];
    /* 0x30C */ FxTr48Fx fx;
} FxTr48Work; /* size 0x1EB0 */

/* Per-frame scratch of fx_tr48_step: the positions the draw functions project. */
typedef struct FxTr48Scratch {
    /* 0x0000 */ Vec trail[FX_TR48_N][2];
    /* 0x0480 */ u8 trail_alpha[FX_TR48_N];
    /* 0x04B0 */ Vec ring_pos[FX_TR48_N][8];
    /* 0x16B0 */ f32 ring_scale[FX_TR48_N][8];
    /* 0x1CB0 */ u8 ring_alpha[FX_TR48_N][8];
    /* 0x1E30 */ Vec spark_pos[FX_TR48_N][16][2];
    /* 0x6630 */ f32 spark_scale[FX_TR48_N][16];
    /* 0x7230 */ u8 spark_alpha[FX_TR48_N][16];
} FxTr48Scratch; /* size 0x7530 */

/*
 * The prims the draw functions build on the stack. The point prim (tag 0x28) the ring and spark draws set up and never
 * submit is an FxPrim1 (fxlib.h): its vertex position is where math_world_to_view puts the projected point.
 */

typedef struct FxTr48Line { /* two coloured vertices */
    GfxPrim hdr;
    GXColor c0;
    Vec p0;
    GXColor c1;
    Vec p1;
    u8 tail[0x8];
} FxTr48Line; /* tag 0x38: 56 bytes */

typedef struct FxTr48Quad { /* a textured quad */
    GfxPrim hdr;
    GXColor color;
    GfxUV uv0;
    Vec p0;
    GfxUV uv1;
    Vec p1;
    GfxUV uv2;
    Vec p2;
    GfxUV uv3;
    Vec p3;
    u8 tail[0xC];
} FxTr48Quad; /* tag 0x70: 112 bytes */

static void fx_tr48_step(FxTr48Work* w, int cmd, FxTr48Fx* fx);
static void fx_tr48_trail_place(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s);
static void fx_tr48_trail_draw(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s);
static void fx_tr48_rings_place(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s);
static void fx_tr48_rings_draw(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s);
static void fx_tr48_sparks_place(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s);
static void fx_tr48_sparks_draw(FxTr48Work* w, FxTr48Fx* fx, FxTr48Scratch* s);

/*
 * fx_set_target_joints (fxlib.h) with eight attachment points of the first target: the trail's particles head for
 * joints 0..7 of the source model.
 */
static inline void fx_tr48_set_joints(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 vb)
{
    s32 a = effect_get_arg_c();
    s32 b = effect_get_arg_b();

    battle_model_set_attach_joint(a, 0, a0);
    battle_model_set_attach_joint(a, 1, a1);
    battle_model_set_attach_joint(a, 2, a2);
    battle_model_set_attach_joint(a, 3, a3);
    battle_model_set_attach_joint(a, 4, a4);
    battle_model_set_attach_joint(a, 5, a5);
    battle_model_set_attach_joint(a, 6, a6);
    battle_model_set_attach_joint(a, 7, a7);
    battle_model_set_attach_joint(b, 0, vb);
}

#endif
