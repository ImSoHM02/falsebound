/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types and names recovered from the game's
 * own code (docs/rel-modules.md and docs/effect-lib.md list the evidence).
 *
 * Shared declarations of the effect library: the function bodies that many
 * effect REL modules carry in identical form (found by tools/module_bodies.py).
 * Each body is written once in src/effect/lib/<group>/<name>.inc and every
 * module that has it includes the file at the position where the module's
 * .text has it (the module's .rodata pool order follows the include order),
 * see docs/effect-lib.md. The bodies are `static` in each module; this header
 * declares all of them so that a module source needs no prototypes of its own
 * (a static function that is declared and not defined in a module is harmless).
 */
#ifndef EFFECT_LIB_FXLIB_H
#define EFFECT_LIB_FXLIB_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stdlib.h>
#include <effect/imports.h>
#include <effect/lib/fxdiv.h>
#include <game/battle.h>
#include <game/asset_path.h>
#include <effect/lib/fxfunnel.h>
#include <effect/lib/fxwave.h>
#include <effect/lib/fxswirl.h>
#include <effect/lib/fxrite.h>
#include <effect/lib/fxmesh.h>
#include <effect/lib/fxorb64.h>
#include <effect/lib/fxgrid2.h>
#include <effect/lib/fxdpath.h>
#include <effect/lib/fxdual256.h>
#include <effect/lib/fxpath.h>
#include <effect/lib/fxpath2.h>
#include <effect/lib/fxstreams.h>
#include <effect/lib/fxflare.h>
#include <effect/lib/fxarc.h>
#include <effect/lib/fxmb.h>
#include <effect/lib/fxmz.h>
#include <effect/lib/fxfnp.h>
#include <effect/lib/fxosb.h>
#include <effect/lib/fxz30.h>
#include <effect/lib/fxfnfl.h>
#include <effect/lib/fxgi24.h>
#include <effect/lib/fxspray.h>
#include <effect/lib/fxburst.h>
#include <effect/lib/fxspire.h>
#include <effect/lib/fxgrid128.h>
#include <effect/lib/fxdpath1.h>
#include <effect/lib/fxsurge.h>
#include <effect/lib/fxvortex.h>
#include <game/camera.h>
#include <game/gxstate.h>
#include <game/light.h>
#include <game/model.h>
#include <game/unit_8009C110.h>
#include <game/sin.h>
#include <game/math.h>

/*
 * PC: a pointer member of an effect struct stays 4 bytes wide (clang's __ptr32 __uptr), so that every view of a work area
 * has the console's layout; a 64-bit layout would move the fields behind a pointer differently in each view. Texture
 * pointers get the same through the PC build's own prelude. The pointees are in the work area, which the PC build keeps
 * in the low 4 GB. Nothing on the console.
 */
#ifdef TARGET_PC
#define FX_P32 __ptr32 __uptr
#else
#define FX_P32
#endif

/* fabs is the compiler intrinsic (fabs instruction); the PC prelude defines __fabs. */
double __fabs(double);

/* Texture atlas cells {u0, u1, v0, v1} of the sprites, strips and motes (variant 1..14; 0 is the whole texture). */
typedef struct FxAtlas {
    f32 c[15][4];
} FxAtlas;

/* fx_atlas_tbl: src/effect/lib/atlas_tbl.inc (a static const is emitted into .rodata even when unreferenced, so only
 * the bodies that read it include the file). */

/* A vertex of the textured quads that the library builds: colour, texture coordinate, position (0x18 bytes). */
typedef struct FxVtx {
    GXColor color;
    GfxUV uv;
    Vec pos;
} FxVtx;

/* Prim with four coloured, textured vertices (tag 0x70, vertex program 4 x colour/uv/pos). */
typedef struct FxQuad {
    GfxPrim hdr;
    FxVtx v[4];
} FxQuad;

/* Prim with four coloured, textured vertices and 8 bytes of tail (tag 0x78, vertex program 9D B9 DB 9D B9 DB). */
typedef struct FxQuad78 {
    GfxPrim hdr;
    FxVtx v[4];
    u8 pad[8];
} FxQuad78;

/* A vertex of the single-colour quads: texture coordinate and position (0x14 bytes). */
typedef struct FxVtxUV {
    GfxUV uv;
    Vec pos;
} FxVtxUV;

/* Prim with one colour and four textured vertices (tag 0x70, vertex program B D9 D9 D9 D9). */
typedef struct FxQuad1C {
    GfxPrim hdr;
    GXColor color;
    FxVtxUV v[4];
    u8 pad[0xC];
} FxQuad1C;

/* Rectangle prim with one colour and two textured corners (tag 0x48, count 2, vertex program 9D9DB). */
typedef struct FxRect1C {
    GfxPrim hdr;
    GXColor color;
    FxVtxUV v[2];
    u8 pad[0xC];
} FxRect1C;

/*
 * Stack slot of a projected point in the draw bodies: the original keeps a float on each side of the Vec (0x14 bytes in
 * all; the meaning of the two floats is unknown). Declaring the point as a bare Vec leaves the frame 0x10 bytes short and
 * the address of the point is not kept in a register across the loop. Only the Vec is used.
 */
typedef struct FxProjSlot {
    f32 pre;
    Vec pos;
    f32 post;
} FxProjSlot;

/* FxProjSlot with 8 bytes behind the point (the original's frame has 4 more bytes there than the 0x14-byte slot:
 * the flare draws, fx_scrgrid_draw). Also defined in fxflare.h under the same guard. */
#ifndef FX_PROJ_SLOT24_DEFINED
#define FX_PROJ_SLOT24_DEFINED
typedef struct FxProjSlot24 {
    f32 pre;
    Vec pos;
    f32 post[2];
} FxProjSlot24;
#endif

/*
 * The one-vertex "dead" prim of the draw bodies (tag 0x28: header, colour, position, uv; vertex program 0x9B). The body
 * sets up its header, hands it to prim_set_mtx and never draws it; the funnel draws project their points into its vertex
 * position. That is where the FxProjSlot pattern comes from: the "pre" float is this vertex's colour, the "post" floats
 * its uv, and the 0x10-byte header sits right below (2026-10-16, fx_fnhelix_draw and fx_fnline_draw).
 */
typedef struct FxPrim1 {
    GfxPrim hdr;
    GXColor color;
    Vec pos;
    GfxUV uv;
} FxPrim1; /* size 0x28 */

/*
 * Pool entry of the billboard sprite effects (0x28 bytes). `life` counts down to 0 (free), after
 * `delay` frames of waiting; `tint` and `alpha` are added to the per-type colour.
 */
typedef struct FxSprite {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x40: no fade-out; bits 4..5: rotation of the corners */
    /* 0x04 */ u8 type;
    /* 0x05 */ u8 spin; /* gravity: vel.y -= spin / 100 per frame */
    /* 0x06 */ u8 tint;
    /* 0x07 */ u8 alpha;
    /* 0x08 */ f32 size;
    /* 0x0C */ f32 size_rate;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec vel;
} FxSprite; /* size 0x28 */

/* FxQuad with the texture block that prim_set_tex fills in (tag 0x78). */
typedef struct FxQuadT {
    FxQuad q;
    GfxPrimTex tex;
} FxQuadT;

/*
 * Pool entry of the flat-ring effects (0x58 bytes): a textured annulus on the XZ plane round `pos`,
 * turned by `rot`; radii and transform change by their rates every frame.
 */
typedef struct FxRing {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 pad2;
    /* 0x03 */ u8 flags; /* 0x01: screen-copy flag on the prim, 0x40: no fade-out */
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ GXColor color_b; /* colour of the outer vertices */
    /* 0x0C */ GXColor color_a; /* colour of the inner vertices */
    /* 0x10 */ s32 segs;        /* quarter-circle segments, clamped to 9 */
    /* 0x14 */ f32 inner;
    /* 0x18 */ f32 outer;
    /* 0x1C */ f32 d_inner;
    /* 0x20 */ f32 d_outer;
    /* 0x24 */ f32 du;
    /* 0x28 */ Vec pos;
    /* 0x34 */ Vec dpos;
    /* 0x40 */ Vec rot;
    /* 0x4C */ Vec drot;
} FxRing; /* size 0x58 */

/*
 * Views of the work area and the per-frame scratch of the orb effects (src/effect/lib/orb): 128 orbs, each
 * with a progress value, placed on a spiral round `center`. Variant A is the ring whose state starts at
 * +0x330 of the work area, variant B the ring at +0x0.
 */
typedef struct FxOrbWorkA {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0xC];
    /* 0x014 */ s32 frame;
    /* 0x018 */ Vec center;
    /* 0x024 */ u8 pad24[0x354 - 0x24];
    /* 0x354 */ s32 prog[128];
    /* 0x554 */ u8 pad554[0x660 - 0x554];
    /* 0x660 */ s32 spin;
    /* 0x664 */ f32 radius;
    /* 0x668 */ f32 wobble;
    /* 0x66C */ f32 height;
    /* 0x670 */ u8 color[3];
    /* 0x673 */ u8 alpha;
} FxOrbWorkA;

typedef struct FxOrbScratchA {
    /* 0x000 */ u8 pad0[0xA80];
    /* 0xA80 */ Vec pos[128];
    /* 0x1080 */ f32 scale[128];
    /* 0x1280 */ u8 alpha[128];
} FxOrbScratchA;

typedef struct FxOrbWorkB {
    /* 0x000 */ GameTexBuf* tex;
    /* 0x004 */ u8 pad4[0x10];
    /* 0x014 */ s32 frame;
    /* 0x018 */ Vec center;
    /* 0x024 */ s32 prog[128];
    /* 0x224 */ u8 pad224[0x330 - 0x224];
    /* 0x330 */ s32 spin;
    /* 0x334 */ f32 radius;
    /* 0x338 */ f32 wobble;
    /* 0x33C */ f32 height;
    /* 0x340 */ u8 color[3];
    /* 0x343 */ u8 alpha;
    /* 0x344 */ f32 tex_w;
    /* 0x348 */ f32 tex_h;
    /* 0x34C */ s16 tx;
    /* 0x34E */ s16 ty;
    /* 0x350 */ s16 tw;
    /* 0x352 */ s16 th;
} FxOrbWorkB;

/* The work area as the orb draw functions see it: the camera's view matrix at +0x230. */
typedef struct FxOrbView {
    u8 pad0[0x38];
    Vec center; /* where the orbs gather */
    u8 pad44[0x230 - 0x44];
    Mtx view;
} FxOrbView;

/* Both orb rings of the work area seen together (fx_orbs_step): B at +0x0, A at +0x330, 128 orbs each. */
typedef struct FxOrbSet {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ s32 mode; /* 0xFFFF: the rings stop at the end, else they wrap round; 0x10000 when both are done */
    /* 0x010 */ u8 pad10[4];
    /* 0x014 */ s32 frame;
    /* 0x018 */ Vec center;
    /* 0x024 */ s32 prog_b[128];
    /* 0x224 */ s16 wrap_b[128];
    /* 0x324 */ s32 base_b;
    /* 0x328 */ s32 rate_b;
    /* 0x32C */ u8 pad32c[0x354 - 0x32C];
    /* 0x354 */ s32 prog_a[128];
    /* 0x554 */ s16 wrap_a[128];
    /* 0x654 */ s32 base_a;
    /* 0x658 */ s32 rate_a;
} FxOrbSet;

typedef struct FxOrbScratchB {
    /* 0x000 */ Vec pos[128];
    /* 0x600 */ f32 scale[128];
    /* 0x800 */ s32 live[128];
    /* 0xA00 */ u8 alpha[128];
} FxOrbScratchB;

/*
 * The trail effects (src/effect/lib/trail): 128 trails of 5 points each. FxTrailWork is the part of the work
 * area they read, FxTrailScratch the per-frame scratch.
 */
typedef struct FxTrailWork {
    /* 0x000 */ GameTexBuf* tex;
    /* 0x004 */ Vec center;
    /* 0x010 */ s32 tick;         /* frames since the start */
    /* 0x014 */ s32 mode;         /* 0xFFFF: trails stop at the end of their path, else they wrap */
    /* 0x018 */ s32 flag18;
    /* 0x01C */ s32 prog[128];    /* path progress of each trail */
    /* 0x21C */ s16 laps[128];    /* how often each trail reached the end */
    /* 0x31C */ s32 base;
    /* 0x320 */ s32 speed;
    /* 0x324 */ f32 radius;
    /* 0x328 */ f32 width;        /* ribbon half width */
    /* 0x32C */ f32 k32c;
    /* 0x330 */ s32 step;
    /* 0x334 */ f32 height;
    /* 0x338 */ s16 h338[6];
    /* 0x344 */ u8 col_a[3];      /* colour at the start of the trail */
    /* 0x347 */ u8 alpha;
    /* 0x348 */ u8 col_b[3];      /* colour at the end */
    /* 0x34B */ u8 alpha_b;
} FxTrailWork;

typedef struct FxTrailScratch {
    /* 0x0000 */ Vec pos[128][5];
    /* 0x1E00 */ u8 pad1e00[0x2800 - 0x1E00];
    /* 0x2800 */ s32 live[128][5];
    /* 0x3200 */ u8 alpha[128][5];
} FxTrailScratch;

/*
 * Pool helpers the library bodies inline (the originals were compiled with inlining on, so the early exit of
 * the search jumps past the `li r3, -1` and the bool is materialised, see docs/effect-lib.md).
 */
static inline s16 fx_find_free_sprite(FxSprite* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_ring(FxRing* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

extern f64 atan2(f64 y, f64 x);
extern f64 sin(f64 x);
extern f64 cos(f64 x);
/* CodeWarrior intrinsic (the frsqrte instruction). Without a prototype the host compiler assumes `int __frsqrte()`, reads the result
 * from the wrong register and fx_sqrtf returns garbage (infinity) on the PC. src/game/math.c declares it the same way. */
extern f64 __frsqrte(f64 x);

/* sqrtf with the frsqrte refinement (the libc extern inline body, instantiated where it is first used). */
static inline f32 fx_sqrtf(f32 x)
{
    static const f64 _half = .5;
    static const f64 _three = 3.0;
    volatile f32 y;
    if (x > 0.0f) {
        f64 guess = __frsqrte((f64)x);

        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

/* fabs through an inline wrapper: the call's return value is its own double temporary, so an f32 result is rounded
 * from a scratch register (`fabs f0,f0; frsp fN,f0`) instead of in place (fx_orbs64_place_a's ring height). */
static inline f64 fx_fabs(f64 x)
{
    return __fabs(x);
}

/* Start status of an effect that needs a texture: 0 when it loaded, 5 (finished) when not. An inline helper in the original: its
 * result variable is a temporary of its own, so the 0 is a copy of the caller's zero register (`mr r3,r10` in fx_init_tex23). */
static inline s32 fx_tex_status(GameTexBuf* t)
{
    s32 r = 5;
    if (t != NULL) {
        r = 0;
    }
    return r;
}

/* atan2f as the modules see it: an inline over atan2 (main.dol has a real atan2f; the modules call atan2 directly). */
static inline f32 fx_atan2f(f32 y, f32 x)
{
    return (f32)atan2(y, x);
}

/*
 * atan2(y, x) with the x == 0 case handled (+-pi/2): the body of math_atan2 (which returns atan2f(y, x)), inlined
 * into the library bodies. The nested inline's return is a copy into this one's return value that copy propagation
 * cannot remove (it is a join); the allocator coalesces it, and its node still counts as a neighbour of every value
 * live across it (fx_line_quads needs that edge).
 */
static inline f32 fx_atan2(f32 y, f32 x)
{
    if (x == 0.0f) {
        if (y >= 0.0f) {
            return 1.5707964f;
        }
        return -1.5707964f;
    }
    return fx_atan2f(y, x);
}

/*
 * Sets attachment point 0 of the first target (effect_get_arg_c) to `va` and of the second (effect_get_arg_b) to `vb`. An
 * inlined helper in the original: the swirl modules' start keeps both results in fresh registers (the second in the
 * dead work pointer's register), which locals of _unresolved itself do not give (docs/effect-lib.md, "Inline helpers").
 */
static inline void fx_set_target_joints(s32 va, s32 vb)
{
    s32 a = effect_get_arg_c();
    s32 b = effect_get_arg_b();

    battle_model_set_attach_joint(a, 0, va);
    battle_model_set_attach_joint(b, 0, vb);
}

/* The same with two attachment points of the first target (0 and 1 set to `a0` and `a1`). */
static inline void fx_set_target_joints2(s32 a0, s32 a1, s32 vb)
{
    s32 a = effect_get_arg_c();
    s32 b = effect_get_arg_b();

    battle_model_set_attach_joint(a, 0, a0);
    battle_model_set_attach_joint(a, 1, a1);
    battle_model_set_attach_joint(b, 0, vb);
}

/*
 * The same with three attachment points of the first target (0, 1, 2 set to `a0`, `a1`, `a2`): the start of the swirl
 * modules that aim at the centre of three joints (b116, b142) and of the chain modules b003 and b013.
 */
static inline void fx_set_target_joints3(s32 a0, s32 a1, s32 a2, s32 vb)
{
    s32 a = effect_get_arg_c();
    s32 b = effect_get_arg_b();

    battle_model_set_attach_joint(a, 0, a0);
    battle_model_set_attach_joint(a, 1, a1);
    battle_model_set_attach_joint(a, 2, a2);
    battle_model_set_attach_joint(b, 0, vb);
}

/* The same with four attachment points of the first target (0 to 3): the start of b015. */
static inline void fx_set_target_joints4(s32 a0, s32 a1, s32 a2, s32 a3, s32 vb)
{
    s32 a = effect_get_arg_c();
    s32 b = effect_get_arg_b();

    battle_model_set_attach_joint(a, 0, a0);
    battle_model_set_attach_joint(a, 1, a1);
    battle_model_set_attach_joint(a, 2, a2);
    battle_model_set_attach_joint(a, 3, a3);
    battle_model_set_attach_joint(b, 0, vb);
}

/* Effect variants 14 and above 16 draw nothing. */
static inline int fx_type_hidden(u8 type)
{
    if (type == 14 || type > 16) {
        return 1;
    }
    return 0;
}

/* The aim of the effect: the two angles of the line from a to b. */
static inline void fx_beam_aim(FxWaveCtl* ctl, Vec* a, Vec* b)
{
    Vec d;
    f32 len;

    PSVECSubtract(b, a, &d);
    len = fx_sqrtf(d.x * d.x + d.z * d.z);
    ctl->rx = (s32)(32768.0f * fx_atan2(len, d.y) / 3.1415927f);
    ctl->ry = (s32)(32768.0f * fx_atan2(d.x, d.z) / 3.1415927f);
    ctl->rz = 0;
}

/* The matrix of the effect from its position, angles and scale (or from the host's base matrix). */
static inline void fx_beam_mtx(FxWaveCtl* ctl)
{
    Vec rot;
    Mtx m2;
    Mtx m1;
    Mtx m3;
    Mtx m4;

    if (ctl->flags & 1) {
        PSMTXCopy(ctl->base, m1);
        if (ctl->flags & 2) {
            math_mtx_scale_apply(m1, &ctl->scale);
        }
        math_mtx_translate_apply(m1, &ctl->pos);
        PSMTXConcat(ctl->view, m1, ctl->full);
        if (ctl->flags & 4) {
            MTXRotRad(m2, 'z', 3.1415927f * (f32)ctl->rz / 32768.0f);
            PSMTXConcat(ctl->full, m2, ctl->full);
        }
    } else {
        PSMTXCopy(ctl->view, m3);
        rot.x = 3.1415927f * (f32)ctl->rx / 32768.0f;
        rot.y = 3.1415927f * (f32)ctl->ry / 32768.0f;
        rot.z = 3.1415927f * (f32)ctl->rz / 32768.0f;
        math_build_srt(m4, &ctl->scale, &rot, &ctl->pos);
        PSMTXConcat(m3, m4, ctl->full);
    }
    ctl->flags = 0;
}

/* The state of the burst effects (src/effect/lib/burst): sprite and ring pools plus up to 8 timed bursts. */
typedef struct FxBurst {
    /* 0x00 */ s32 mode;       /* low byte: sprite type; 2 = the ring variant */
    /* 0x04 */ s32 target;     /* battle target mask the bursts come from */
    /* 0x08 */ f32 side;       /* sideways speed factor */
    /* 0x0C */ s32 trigger[8]; /* frame of each burst */
    /* 0x2C */ u8 kind[8];     /* 0..3: direction and size of each burst */
    /* 0x34 */ f32 off_x;
    /* 0x38 */ f32 off_y;
    /* 0x3C */ f32 off_z;
    /* 0x40 */ FxSprite sprites[100];
    /* 0xFE0 */ FxRing rings[9];
} FxBurst;

/* Pool entry of the strip effects (0x38 bytes), see src/effect/lib/strip. */
typedef struct FxStrip {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01: no screen-copy flag, 0x40: no fade-out */
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ u8 nseg;
    /* 0x09 */ u8 seed;  /* start index into the segment table */
    /* 0x0A */ u8 pad_a;
    /* 0x0B */ u8 variant; /* 0 = whole texture, 1..14 = atlas cell */
    /* 0x0C */ u8* FX_P32 table;  /* 6 bytes per segment */
    /* 0x10 */ f32 scale_a;
    /* 0x14 */ f32 scale_b;
    /* 0x18 */ f32 half;
    /* 0x1C */ GXColor color;
    /* 0x20 */ Vec pos;
    /* 0x2C */ Vec rot;
} FxStrip; /* size 0x38 */

/* Prim with one colour and three positions: tag 0x40, vertex program B 9 9 9. */
typedef struct FxTriC {
    GfxPrim hdr;
    GXColor color;
    Vec pos[3];
    u8 pad[8];
} FxTriC;

/* Pool entry of the tumbling shard effects (0x34 bytes), see src/effect/lib/debris/fx_shards_step.inc. */
typedef struct FxShard {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x80: priority 0 */
    /* 0x04 */ u8 spin[3]; /* degrees per frame about x, y, z */
    /* 0x07 */ u8 blend;
    /* 0x08 */ f32 size;
    /* 0x0C */ GXColor color;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec vel;
    /* 0x28 */ Vec rot;
} FxShard; /* size 0x34 */

static inline s16 fx_find_free_shard(FxShard* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

/* Pool entry of the beam effects (0x44 bytes), see src/effect/lib/beam. */
typedef struct FxBeam {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01: 3-byte steps, 0x02: screen-copy flag, 0x40: no fade-out */
    /* 0x04 */ GXColor c0; /* colour of the two base vertices */
    /* 0x08 */ GXColor c1; /* colour of the tip */
    /* 0x0C */ u8 nseg;
    /* 0x0D */ u8 seed;     /* start index into the table */
    /* 0x0E */ u8 grow_end; /* the beam stops growing when life drops to this */
    /* 0x0F */ u8 pad_f;
    /* 0x10 */ u8* FX_P32 table;
    /* 0x14 */ f32 zscale;  /* 0 = none */
    /* 0x18 */ f32 scale;
    /* 0x1C */ f32 half;    /* half width of the triangles */
    /* 0x20 */ Vec pos;
    /* 0x2C */ Vec rot;
    /* 0x38 */ Vec drot;
} FxBeam; /* size 0x44 */

/* Prim with three vertices (colour, position) each: tag 0x48. */
typedef struct FxTri {
    GfxPrim hdr;
    struct {
        GXColor color;
        Vec pos;
    } v[3];
    u8 pad[8];
} FxTri;

/* Prim with four vertices of colour and position (tag 0x58). */
typedef struct FxQuadCP {
    GfxPrim hdr;
    struct {
        GXColor color;
        Vec pos;
    } v[4];
    u8 pad[8];
} FxQuadCP;

/* Prim with four positions only (tag 0x48, vertex program 0x9999B): the projected corners of a billboard cross. */
typedef struct FxQuadPos {
    GfxPrim hdr;
    u32 pad10;
    Vec pos[4];
    u32 pad44;
} FxQuadPos;

/*
 * Pool entry of the flip-book sprite effects (0x30 bytes), see src/effect/lib/debris/fx_flips_step.inc: a flat
 * sprite whose texture cell changes every frame (four cells of a 4 x 2 atlas).
 */
typedef struct FxFlip {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01 bounce, 0x02 dies on the ground, 0x04 dim on odd lives, 0x08 cosine-scaled step, 0x40 no fade, bits 4..5 corner rotation */
    /* 0x04 */ GXColor color;
    /* 0x08 */ f32 size;
    /* 0x0C */ f32 dsize;
    /* 0x10 */ f32 accel; /* added to vel.y every frame */
    /* 0x14 */ f32 wave;
    /* 0x18 */ Vec pos;
    /* 0x24 */ Vec vel;
} FxFlip; /* size 0x30 */

static inline s16 fx_find_free_flip(FxFlip* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

/*
 * Pool entry of the streak effects (0x3C bytes), see src/effect/lib/bolt/fx_streaks_step.inc: a textured ribbon
 * that follows a table of 6-byte steps (three signed byte pairs per step) from `pos`, moving with `vel`.
 */
typedef struct FxStreak {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01 full-height texture, 0x40 no fade-out */
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ GXColor c0; /* colour of the two near vertices */
    /* 0x0C */ GXColor c1; /* colour of the two far vertices */
    /* 0x10 */ u8 blend;   /* mode of prim_set_blend_mode */
    /* 0x11 */ u8 nseg;
    /* 0x12 */ u8 seed;    /* start index into the table (in bytes) */
    /* 0x13 */ u8 grow_end;
    /* 0x14 */ u8* FX_P32 table;  /* 6 bytes per step */
    /* 0x18 */ f32 scale;
    /* 0x1C */ f32 pad1c;
    /* 0x20 */ f32 half;   /* half width of the crosses */
    /* 0x24 */ Vec pos;
    /* 0x30 */ Vec vel;
} FxStreak; /* size 0x3C */

/*
 * Pool entry of the six-ray streak effects (0x38 bytes), see src/effect/lib/bolt/fx_streaks_step_n1.inc: a point in
 * space with a streak quad drawn along each of the six axis directions (turned by `rot`).
 */
typedef struct FxStreak2 {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x40 no fade-out */
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ GXColor c0; /* colour of the two near vertices (faded in all four channels) */
    /* 0x0C */ GXColor c1; /* colour of the two far vertices */
    /* 0x10 */ u8 blend;
    /* 0x11 */ u8 bias;    /* added to the age of the entry */
    /* 0x12 */ u8 pad12[2];
    /* 0x14 */ f32 speed;  /* distance covered by a ray per frame of age */
    /* 0x18 */ f32 half;   /* half width of the cross */
    /* 0x1C */ f32 vmax;   /* texture v of the far vertices */
    /* 0x20 */ Vec pos;
    /* 0x2C */ Vec rot;
} FxStreak2; /* size 0x38 */

static inline s16 fx_find_free_streak(FxStreak* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

/*
 * Pool entry of the lightning-bolt effects (0x34 bytes), see src/effect/lib/spline/fx_bolts_step.inc: a
 * jagged line of `npts` points from `start` to `end` (the end point moves along the line with the age, or
 * stays at `end` when `t` is used), optionally smoothed by a spline with `mode` samples per segment, drawn as a
 * ribbon of billboard crosses of half width `width`.
 */
typedef struct FxBolt {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x02 grow with the age, 0x04 fade both ends */
    /* 0x04 */ u8 chance; /* without flag 0x02: drawn only when a random byte is >= chance */
    /* 0x05 */ u8 npts;   /* points of the polyline, at most 8 with a spline */
    /* 0x06 */ u8 mode;   /* 0 = straight segments, else samples per spline segment */
    /* 0x07 */ u8 pad7;
    /* 0x08 */ f32 t;     /* how far the end point is along start..end (flag 0x02 off) */
    /* 0x0C */ f32 width;
    /* 0x10 */ f32 amp;   /* jitter amplitude, 0 = random 0.4..1.4 */
    /* 0x14 */ GXColor color_a; /* colour at the side of the previous point */
    /* 0x18 */ GXColor color_b;
    /* 0x1C */ Vec start;
    /* 0x28 */ Vec end;
} FxBolt; /* size 0x34 */

/*
 * Pool entry of the attached bolt effects (0x20 bytes), see src/effect/lib/bolt/fx_cbolts_step.inc: a lightning
 * bolt between two attachment points (`attach_a`, `attach_b`) of the battle model `handle`, like FxBolt but drawn
 * as a ribbon of square sections of half width `width`.
 */
typedef struct FxCBolt {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x02 fade both ends */
    /* 0x04 */ u8 chance; /* drawn only when a random byte is >= chance */
    /* 0x05 */ u8 npts;
    /* 0x06 */ u8 mode;   /* 0 = straight segments, else samples per spline segment */
    /* 0x07 */ u8 attach_a;
    /* 0x08 */ u8 attach_b;
    /* 0x09 */ u8 pad9[3];
    /* 0x0C */ f32 t;     /* how far the end point is along a..b */
    /* 0x10 */ f32 width;
    /* 0x14 */ s32 handle;
    /* 0x18 */ GXColor color_a; /* colour at the side of the previous point */
    /* 0x1C */ GXColor color_b;
} FxCBolt; /* size 0x20 */

/*
 * Pool entry of the vertical bolt bursts (0x2C bytes), see src/effect/lib/bolt/fx_vbolts_step.inc: every frame
 * `count` jagged bolts from `pos` up by `height`, drawn as a ribbon of square sections whose half width grows by
 * `dwidth` per frame.
 */
typedef struct FxVBolt {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x02 fade both ends */
    /* 0x04 */ u8 pad4;
    /* 0x05 */ u8 npts;
    /* 0x06 */ u8 mode;   /* 0 = straight segments, else samples per spline segment */
    /* 0x07 */ u8 count;  /* bolts per frame */
    /* 0x08 */ f32 amp;   /* jitter amplitude */
    /* 0x0C */ f32 width;
    /* 0x10 */ f32 dwidth;
    /* 0x14 */ f32 height;
    /* 0x18 */ GXColor color_a;
    /* 0x1C */ GXColor color_b;
    /* 0x20 */ Vec pos;
} FxVBolt; /* size 0x2C */

static inline s16 fx_find_free_cbolt(FxCBolt* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_vbolt(FxVBolt* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

/* Pool entry of the disc effects (0x40 bytes), see src/effect/lib/disc. */
typedef struct FxDisc {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01 long fade, 0x02 odd-life dimming, 0x04 two-colour fan, 0x08 flicker, 0x10 fan forward, 0x40 no fade, 0x80 priority 1 */
    /* 0x04 */ GXColor c1;
    /* 0x08 */ GXColor c2;
    /* 0x0C */ s32 nseg;
    /* 0x10 */ f32 radius;
    /* 0x14 */ f32 width;
    /* 0x18 */ f32 dradius;
    /* 0x1C */ Vec pos;
    /* 0x28 */ Vec vel;
    /* 0x34 */ Vec off;
} FxDisc; /* size 0x40 */

/*
 * The start of the work area of the effects that animate the battle models (src/effect/lib/init): the frame
 * counter, the model slots of the two target masks (up to 6 each), and the usual per-effect scalars.
 */
typedef struct FxTargets {
    /* 0x000 */ s32 frame;
    /* 0x004 */ s32 a[6];   /* model slots of the first target mask */
    /* 0x01C */ s32 b[6];   /* model slots of the second target mask */
    /* 0x034 */ s32 nb;     /* number of slots in b */
    /* 0x038 */ u8 pad38[0x218 - 0x38];
    /* 0x218 */ f32 scale[3];
    /* 0x224 */ s32 v224[3];
    /* 0x230 */ u8 pad230[0x2C0 - 0x230];
    /* 0x2C0 */ s32 spread;
    /* 0x2C4 */ s32 pad2c4;
    /* 0x2C8 */ s32 finished;
    /* 0x2CC */ s32 running;
} FxTargets;

/* Pool entry of the debris effects (0x34 bytes), see src/effect/lib/debris. */
typedef struct FxDebris {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01 bounce, 0x02 texture mode 2, 0x04 dim on odd frames, 0x08 end on the ground, 0x40 no fade, bits 4..5 corner rotation */
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ GXColor color;
    /* 0x0C */ u8 blend;
    /* 0x0D */ u8 variant; /* 0 = whole texture, 1..14 = atlas cell */
    /* 0x0E */ u8 pad_e[2];
    /* 0x10 */ f32 size;
    /* 0x14 */ f32 dsize;
    /* 0x18 */ f32 accel;  /* added to vel.y every frame */
    /* 0x1C */ Vec pos;
    /* 0x28 */ Vec vel;
} FxDebris; /* size 0x34 */

/* Small helper views (src/effect/lib/misc). */
typedef struct FxCopyWork {
    /* 0x00 */ u8 pad0[0x94];
    /* 0x94 */ Vec pos;
    /* 0xA0 */ s32 fade;
    /* 0xA4 */ u8 padA4[0xB0 - 0xA4];
    /* 0xB0 */ f32 f0;
    /* 0xB4 */ f32 f1;
    /* 0xB8 */ u8 padB8[3];
    /* 0xBB */ u8 alpha;
} FxCopyWork;

typedef struct FxCopyScratch {
    /* 0x000 */ u8 pad0[0xAB4];
    /* 0xAB4 */ Vec pos;
    /* 0xAC0 */ f32 f0;
    /* 0xAC4 */ f32 f1;
    /* 0xAC8 */ u8 alpha;
} FxCopyScratch;

typedef struct FxTexInit {
    /* 0x00 */ GameTexBuf* tex;
    /* 0x04 */ u8 pad4[0x14];
    /* 0x18 */ s32 v18;
    /* 0x1C */ s32 v1c;
    /* 0x20 */ u8 pad20[0x10];
    /* 0x30 */ f32 f30;
    /* 0x34 */ s32 ang[4];
    /* 0x44 */ s32 v44;
    /* 0x48 */ GXColor color;
    /* 0x4C */ s32 v4c;
    /* 0x50 */ s32 v50;
    /* 0x54 */ s32 v54;
    /* 0x58 */ s32 v58;
} FxTexInit;

typedef struct FxWavePairWork {
    /* 0x00 */ u8 pad0[0x40];
    /* 0x40 */ s32 frame;
    /* 0x44 */ u8 pad44[0x64 - 0x44];
    /* 0x64 */ Vec pos;
    /* 0x70 */ f32 r0;
    /* 0x74 */ f32 rscale;
    /* 0x78 */ s32 phase;
    /* 0x7C */ f32 amp;
    /* 0x80 */ s32 t;
} FxWavePairWork;

typedef struct FxWavePairScratch {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ Vec v;
    /* 0x10 */ f32 rad1;
    /* 0x14 */ f32 sin_tab[2][17];
    /* 0x9C */ f32 cos_tab[2][17];
} FxWavePairScratch;

/* Input and output of fx_spline3: up to 8 points (x, y, z arrays), m samples per segment, the sampled curve. */
typedef struct FxSpline {
    /* 0x00 */ int n;     /* 3..8 */
    /* 0x04 */ int m;     /* samples per segment, at most 6 */
    /* 0x08 */ f32 x[8];
    /* 0x28 */ f32 y[8];
    /* 0x48 */ f32 z[8];
    /* 0x68 */ Vec out[42];
} FxSpline;

/* Record of the shared history table of the ribbon effects (16 bytes, life 0 = free). */
typedef struct FxHist {
    u8 life;
    u8 zero;
    u8 life2;
    u8 pad3;
    Vec pos;
} FxHist;

static inline s16 fx_find_free_hist(FxHist* p, s32 n)
{
    s16 i;

    for (i = 0; i < n; i++) {
        if (p[i].life == 0) {
            return i;
        }
    }
    return -1;
}

/* Pool entry of the spline ribbon effects (0x48 bytes), see src/effect/lib/spline. */
typedef struct FxRibbon2 {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01: draw every quad twice */
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ FxHist* FX_P32 hist; /* shared history table (read from the first entry only) */
    /* 0x0C */ s16 ring[2][9]; /* history indices of side A and B, newest first, -1 = none */
    /* 0x30 */ u8 hist_count;
    /* 0x31 */ u8 n;           /* ring length */
    /* 0x32 */ u8 mode;        /* 1: side A is the mean of attach[0] and attach[1], B is attach[2] */
    /* 0x33 */ u8 attach[3];
    /* 0x36 */ u8 pad36[2];
    /* 0x38 */ s32 handle;
    /* 0x3C */ f32 width;
    /* 0x40 */ GXColor color_a;
    /* 0x44 */ GXColor color_b;
} FxRibbon2; /* size 0x48 */

static inline s16 fx_find_free_ribbon2(FxRibbon2* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

/* Pool entry of the oriented strip trails (0x38 bytes), see src/effect/lib/tail. */
typedef struct FxTail {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01 five-byte steps, 0x02 screen-copy flag, 0x04 texture mode 2, 0x40 no fade */
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ u8* FX_P32 table;
    /* 0x0C */ GXColor color_a; /* first three vertices */
    /* 0x10 */ GXColor color_b; /* fourth vertex */
    /* 0x14 */ u8 nseg;
    /* 0x15 */ u8 seed; /* start index into the table */
    /* 0x16 */ u8 variant; /* 0 = whole texture, 1..14 = atlas cell */
    /* 0x17 */ u8 pad17;
    /* 0x18 */ s32 fade;  /* length of the fade-in, in frames */
    /* 0x1C */ f32 zfactor; /* 0 = none */
    /* 0x20 */ f32 scale;
    /* 0x24 */ f32 length;  /* half length of a cross piece, grows by dlength */
    /* 0x28 */ f32 dlength;
    /* 0x2C */ Vec pos;
} FxTail; /* size 0x38 */

/* Pool entry of the oriented strip trails with their own rotation (0x40 bytes), see src/effect/lib/tail. */
typedef struct FxTail2 {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01 raise small z offsets, 0x02 screen-copy flag, 0x04 texture mode 2, 0x40 no fade */
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ u8* FX_P32 table;
    /* 0x0C */ GXColor color_a; /* first three vertices */
    /* 0x10 */ GXColor color_b; /* fourth vertex */
    /* 0x14 */ u8 nseg;
    /* 0x15 */ u8 seed;
    /* 0x16 */ u8 variant;
    /* 0x17 */ u8 fade;
    /* 0x18 */ f32 scale;
    /* 0x1C */ f32 zscale;
    /* 0x20 */ f32 length;
    /* 0x24 */ f32 dlength;
    /* 0x28 */ Vec pos;
    /* 0x34 */ Vec rot;
} FxTail2; /* size 0x40 */

/* Pool entry of the twirling mote effects (0x34 bytes), see src/effect/lib/debris. */
typedef struct FxMote {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x02 texture mode 2 and dim odd frames, 0x40 no fade, bits 4..5 corner rotation */
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ GXColor color;
    /* 0x0C */ u8 blend;
    /* 0x0D */ u8 variant;
    /* 0x0E */ u8 pad_e[2];
    /* 0x10 */ f32 size;
    /* 0x14 */ f32 dsize;
    /* 0x18 */ f32 spin; /* degrees per frame of age */
    /* 0x1C */ Vec pos;
    /* 0x28 */ Vec vel;
} FxMote; /* size 0x34 */

/*
 * A camera shake (0x24 bytes): for `life` frames after `delay` frames the eye and the interest point of the
 * camera are moved up and down by `amp` (the sign alternates every frame, the amplitude is scaled by `factor`
 * on every other frame); when it ends the saved eye and interest are put back.
 */
typedef struct FxCamShake {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags;
    /* 0x04 */ Vec eye;       /* saved camera eye */
    /* 0x10 */ Vec interest;  /* saved camera interest point */
    /* 0x1C */ f32 amp;
    /* 0x20 */ f32 factor;
} FxCamShake;

/*
 * Pool entry of the elliptic loop effects (0x50 bytes), see src/effect/lib/ring/fx_loops_step.inc: an ellipse
 * of radii rx, ry in the XZ plane of a frame at `pos` turned by `rot`; radii, position and rotation change by
 * their rates every frame.
 */
typedef struct FxLoop {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01: screen-copy flag on the prim, 0x40: no fade-out */
    /* 0x04 */ GXColor color_a; /* inner vertices */
    /* 0x08 */ GXColor color_b; /* outer vertices */
    /* 0x0C */ s32 nseg;        /* quarter-circle segments, clamped to 9 */
    /* 0x10 */ f32 rx;
    /* 0x14 */ f32 ry;
    /* 0x18 */ f32 drx;
    /* 0x1C */ f32 dry;
    /* 0x20 */ Vec pos;
    /* 0x2C */ Vec dpos;
    /* 0x38 */ Vec rot;
    /* 0x44 */ Vec drot;
} FxLoop; /* size 0x50 */

/*
 * Pool entry of the ribbon-loop effects (0x50 bytes), see src/effect/lib/ring/fx_tubes_step.inc: a circle of radius
 * `radius` on the XZ plane of a frame at `pos` turned by `rot`, drawn as a ribbon of width 2 * `half` whose cross
 * section is two flat quads at right angles; radius, position and rotation change by their rates every frame.
 */
typedef struct FxTube {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01: screen-copy flag on the prim, 0x40: no fade-out */
    /* 0x04 */ u8 pad4[4];
    /* 0x08 */ GXColor color_a; /* second pair of vertices */
    /* 0x0C */ GXColor color_b; /* first pair of vertices */
    /* 0x10 */ s32 nseg;        /* quarter-circle segments, clamped to 9 */
    /* 0x14 */ f32 radius;
    /* 0x18 */ f32 dradius;
    /* 0x1C */ f32 half;        /* half the width of the ribbon */
    /* 0x20 */ Vec pos;
    /* 0x2C */ Vec dpos;
    /* 0x38 */ Vec rot;
    /* 0x44 */ Vec drot;
} FxTube; /* size 0x50 */

static inline s16 fx_find_free_tube(FxTube* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

/*
 * Pool entry of the zoom-blur effects (0x14 bytes), see src/effect/lib/prim/fx_blur_step.inc: `count` layers of
 * the screen copy drawn round the screen position of the battle model `handle`.
 */
typedef struct FxBlur {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01: priority behind the model, 0x02: priority 2, 0x80: priority 0 */
    /* 0x04 */ u8 count;
    /* 0x05 */ u8 blend;
    /* 0x06 */ u8 pad6[2];
    /* 0x08 */ s32 handle; /* battle model mask */
    /* 0x0C */ f32 step;   /* texture coordinate shift per layer */
    /* 0x10 */ GXColor color;
} FxBlur; /* size 0x14 */

/*
 * Pool entry of the screen-flash effects (0x10 bytes), see src/effect/lib/prim/fx_flash_step.inc: a screen-wide
 * rectangle in one colour.
 */
typedef struct FxFlash {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01: fade the alpha out over the last 16 frames */
    /* 0x04 */ u8 blend;
    /* 0x05 */ u8 pad5[3];
    /* 0x08 */ f32 grow; /* how far the rectangle reaches past the screen border */
    /* 0x0C */ GXColor color;
} FxFlash; /* size 0x10 */

/* The same with a world position (0x20 bytes), see src/effect/lib/prim/fx_blur_step_n1.inc. */
typedef struct FxBlur2 {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x80: priority 0 */
    /* 0x04 */ u8 count;
    /* 0x05 */ u8 blend;
    /* 0x06 */ u8 pad6[2];
    /* 0x08 */ s32 handle; /* battle model mask */
    /* 0x0C */ f32 step;
    /* 0x10 */ GXColor color;
    /* 0x14 */ Vec pos;
} FxBlur2; /* size 0x20 */

/*
 * Pool entry of the screen-glow effects (0x20 bytes), see src/effect/lib/prim/fx_screenglow_step.inc: four screen
 * quads that meet in the projected screen position of `pos`, colour 1 at that position and colour 2 elsewhere.
 */
typedef struct FxScreenGlow {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01: fade the alpha out over the last 16 frames */
    /* 0x04 */ u8 blend;
    /* 0x05 */ u8 pad5[3];
    /* 0x08 */ f32 inset; /* texture coordinate shift at the screen border */
    /* 0x0C */ GXColor color1; /* vertex at the projected position */
    /* 0x10 */ GXColor color2; /* the other vertices */
    /* 0x14 */ Vec pos;
} FxScreenGlow; /* size 0x20 */

/*
 * Pool entry of the twisted band effects (0x48 bytes), see src/effect/lib/ring/fx_twists_step.inc.
 */
typedef struct FxTwist {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 pad2;
    /* 0x03 */ u8 flags; /* 0x01: screen-copy flag on the prim, 0x02: half the segments, 0x04: 4-frame fade, 0x40: no fade-out */
    /* 0x04 */ GXColor color_a;
    /* 0x08 */ GXColor color_b;
    /* 0x0C */ u8 blend;
    /* 0x0D */ u8 n;   /* segments per quarter turn */
    /* 0x0E */ u8 tex; /* texture id of asset kind 4 */
    /* 0x0F */ u8 padf;
    /* 0x10 */ f32 twist; /* degrees the far edge of a segment is turned about the Y axis */
    /* 0x14 */ f32 rx;
    /* 0x18 */ f32 ry;
    /* 0x1C */ f32 drx;
    /* 0x20 */ f32 dry;
    /* 0x24 */ f32 len;   /* texture length of the whole band */
    /* 0x28 */ f32 phase; /* degrees */
    /* 0x2C */ f32 dphase;
    /* 0x30 */ Vec pos;
    /* 0x3C */ Vec rot;
} FxTwist; /* size 0x48 */

/*
 * Pool entry of the bouncing sprite effects (0x38 bytes), see src/effect/lib/debris/fx_bounce_step.inc: an
 * FxDebris with a wave factor and a bounce counter.
 */
typedef struct FxBounce {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01 bounce damps the velocity, 0x02 cosine-scaled first step, 0x40 no fade, bits 4..5 corner rotation */
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ GXColor color;
    /* 0x0C */ u8 blend;
    /* 0x0D */ u8 bounces; /* ground hits left before the sprite dies */
    /* 0x0E */ u8 pad_e[2];
    /* 0x10 */ f32 size;
    /* 0x14 */ f32 dsize;
    /* 0x18 */ f32 accel; /* added to vel.y every frame */
    /* 0x1C */ f32 wave;
    /* 0x20 */ Vec pos;
    /* 0x2C */ Vec vel;
} FxBounce; /* size 0x38 */

/*
 * Pool entry of the tumbling sprite effects (0x28 bytes), see src/effect/lib/debris/fx_tumble_step.inc: a flat
 * sprite that flies on its velocity, optionally pulled down, and draws with one of two built-in textures.
 */
typedef struct FxTumble {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01 texture 1 (else texture 2, repeated twice), 0x02 cosine-scaled velocity, 0x04 gravity, 0x08 priority, 0x40 no fade, bits 4..5 corner rotation, 0x80 sort depth 1 */
    /* 0x04 */ GXColor color;
    /* 0x08 */ f32 size;
    /* 0x0C */ f32 dsize;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec vel;
} FxTumble; /* size 0x28 */

static inline s16 fx_find_free_tumble(FxTumble* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_bounce(FxBounce* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

/*
 * Tail generator of the trail effects (0x68 bytes), see src/effect/lib/tail/fx_tailgen_step.inc. `proto` is the
 * FxTail2 copied to every started tail; `tails` and `hist` are the shared pools the generator works in.
 */
typedef struct FxTailGen {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 pad2[2];
    /* 0x04 */ FxTail2 proto;
    /* 0x44 */ FxTail2* FX_P32 tails;
    /* 0x48 */ FxHist* FX_P32 hist;
    /* 0x4C */ s16 ring[9];   /* history indices of the last n points, newest first, -1 = none */
    /* 0x5E */ u8 hist_count; /* size of the history table */
    /* 0x5F */ u8 tail_count; /* size of the tail pool */
    /* 0x60 */ u8 n;          /* ring length */
    /* 0x61 */ u8 attach;     /* attachment point of the model */
    /* 0x62 */ u8 m;          /* spline samples per segment */
    /* 0x63 */ u8 pad63;
    /* 0x64 */ s32 handle;    /* battle model mask */
} FxTailGen; /* size 0x68 */

static inline s16 fx_find_free_loop(FxLoop* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_twist(FxTwist* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

/*
 * Pool entry of the rising cylinder effects (0x3C bytes), see src/effect/lib/ring/fx_coils_step.inc.
 */
typedef struct FxCoil {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01: screen-copy flag on the prim, 0x40: no fade-out */
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ GXColor color_a; /* upper vertices */
    /* 0x0C */ GXColor color_b; /* lower vertices */
    /* 0x10 */ u8 nseg;         /* quarter-circle segments, clamped to 9 */
    /* 0x11 */ u8 flat;         /* age at which the rise slows down */
    /* 0x12 */ u8 pad12[2];
    /* 0x14 */ f32 radius;
    /* 0x18 */ f32 vrate;       /* texture scroll per frame of age */
    /* 0x1C */ f32 len;         /* texture length of the circumference */
    /* 0x20 */ f32 rise;        /* height gained per frame */
    /* 0x24 */ Vec pos;
    /* 0x30 */ Vec rot;
} FxCoil; /* size 0x3C */

/*
 * Pool entry of the flaring cylinder effects (0x3C bytes), see src/effect/lib/ring/fx_rcoils_step.inc:
 * like FxCoil, but the radius grows with the age and the cylinder moves up by vy per frame.
 */
typedef struct FxRCoil {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x40: no fade-out */
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ GXColor color_a; /* upper vertices */
    /* 0x0C */ GXColor color_b; /* lower vertices */
    /* 0x10 */ u8 nseg;         /* quarter-circle segments, clamped to 9 */
    /* 0x11 */ u8 flat;         /* age at which the radius stops growing */
    /* 0x12 */ u8 pad12[2];
    /* 0x14 */ f32 radius;      /* final radius */
    /* 0x18 */ f32 y;           /* height of the upper rim */
    /* 0x1C */ f32 vy;          /* height gained per frame */
    /* 0x20 */ f32 len;         /* texture length of the circumference */
    /* 0x24 */ Vec pos;
    /* 0x30 */ Vec rot;
} FxRCoil; /* size 0x3C */

static inline s16 fx_find_free_coil(FxCoil* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

/*
 * Pool entry of the kite effects (0x30 bytes), see src/effect/lib/debris/fx_kites_step.inc: a turning kite
 * (corners at angle a, a + 90, a + 180, a + 270 with radii 2 * size_a, 2 * size_b, size_a, size_b), drawn as
 * four triangles from its centre to each edge.
 */
typedef struct FxKite {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01 size_b and 0x02 size_a shrink after `flat`, 0x40 no fade-out, 0x80 priority 1 */
    /* 0x04 */ GXColor color_a; /* centre vertex */
    /* 0x08 */ GXColor color_b; /* edge vertices */
    /* 0x0C */ u8 flat;         /* age up to which size_a keeps growing */
    /* 0x0D */ u8 pad0d[3];
    /* 0x10 */ f32 size_b;
    /* 0x14 */ f32 size_a;
    /* 0x18 */ f32 ang;         /* degrees */
    /* 0x1C */ f32 dsize_a;
    /* 0x20 */ f32 dang;
    /* 0x24 */ Vec pos;
} FxKite; /* size 0x30 */

static inline s16 fx_find_free_kite(FxKite* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

/*
 * Pool entry of the turning diamond effects (0x20 bytes), see src/effect/lib/debris/fx_halos_step.inc.
 */
typedef struct FxHalo {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01 additive grey, 0x02 and 0x04 tints, bits 4..5 corner rotation */
    /* 0x04 */ f32 r;
    /* 0x08 */ f32 dr;
    /* 0x0C */ f32 ang;  /* degrees */
    /* 0x10 */ f32 dang;
    /* 0x14 */ Vec pos;
} FxHalo; /* size 0x20 */

/*
 * Pool entry of the growing, turning square effects (0x24 bytes), see
 * src/effect/lib/debris/fx_spinquads_step.inc.
 */
typedef struct FxSpinQuad {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags; /* 0x01 texture repeated 2x2, 0x40 no fade, bits 4..5 corner rotation */
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ GXColor color;
    /* 0x0C */ f32 r;
    /* 0x10 */ f32 dr;
    /* 0x14 */ f32 dang; /* degrees per frame of age */
    /* 0x18 */ Vec pos;
} FxSpinQuad; /* size 0x24 */

static inline s16 fx_find_free_spinquad(FxSpinQuad* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_halo(FxHalo* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_disc(FxDisc* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_bolt(FxBolt* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

/*
 * The light every effect carries in its work area (0x24 bytes): it lives `life` frames after `delay`
 * frames, follows an attachment point when flag 0x02 is set, flickers off on odd lives with flag 0x01 and
 * fades out over its last 8 frames.
 */
typedef struct FxLight {
    /* 0x00 */ u8 life;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 life_max;
    /* 0x03 */ u8 flags;
    /* 0x04 */ GXColor color;
    /* 0x08 */ Vec pos;
    /* 0x14 */ f32 ref_br;
    /* 0x18 */ f32 ref_dist;
    /* 0x1C */ s32 attach;
    /* 0x20 */ s32 handle;
} FxLight;

/*
 * A timed afterimage the effect starts every frame in [start, end] whose number has none of the bits of
 * `mask` set (0x20 bytes): handed to battle_model_afterimage together with the two colours.
 */
typedef struct FxAfterimage {
    /* 0x00 */ s32 start;
    /* 0x04 */ s32 end;
    /* 0x08 */ s32 target;
    /* 0x0C */ s32 blend;
    /* 0x10 */ s32 flag;
    /* 0x14 */ u16 life;
    /* 0x16 */ u8 mask;
    /* 0x17 */ u8 pad17;
    /* 0x18 */ GXColor from;
    /* 0x1C */ GXColor to;
} FxAfterimage;

static inline s16 fx_find_free_tail2(FxTail2* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_beam(FxBeam* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_tail(FxTail* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_strip(FxStrip* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_debris(FxDebris* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

static inline s16 fx_find_free_mote(FxMote* p, s32 n)
{
    s16 i = 0;

    for (; i < n; p++, i++) {
        if (p->life == 0) {
            return i;
        }
    }
    return -1;
}

/* prim */
static void fx_quad_texture(FxQuad* q, GameTexBuf* tex, int mode, u32 texmode, int blend,
                            f32 u0, f32 v0, f32 u1, f32 v1, f32 u2, f32 v2, f32 u3, f32 v3);

/* The vertices' texture coordinates from the camera-space points p[0..3] (a screen-copy lookup), blended by t. */
static void fx_quad_screen_uv(FxQuad* q, Vec* p, f32 t);
static void fx_quad_screen_uv2(FxQuad* q, s32 flags, f32 t);

/* sprite */
static s32 fx_sprites_step(FxSprite* sprites, GfxOT* ot, s32 count);

/* ring */
static s32 fx_rings_step(FxRing* ring, GfxOT* ot, s32 count);

/* orb */
static void fx_orbs_place_a(void* unused, FxOrbWorkA* w, FxOrbScratchA* s);
static void fx_orbs_place_b(void* unused, FxOrbWorkB* w, FxOrbScratchB* s);
static void fx_orbs_step(FxOrbView* view3d, s32 unused, FxOrbSet* w);
static void fx_orbs_draw(FxOrbView* view3d, FxOrbWorkB* w, FxOrbScratchB* sc);
static void fx_orbs_draw_a(FxOrbView* view3d, FxOrbWorkA* w, FxOrbScratchA* sc);

/* trail */
/* The part of the effect's own work area the trail steps read: the point the trails follow (+0x38). */
typedef struct FxTrailHost {
    u8 pad0[0x38];
    Vec pos;
    u8 pad44[0x230 - 0x44];
    Mtx view;
} FxTrailHost;

/* Four points (the corners of a ribbon segment). */
typedef struct FxVec4 {
    Vec v[4];
} FxVec4;

static void fx_trails_place(FxTrailHost* host, FxTrailWork* w, FxTrailScratch* s);
static void fx_trails_draw(FxTrailHost* host, FxTrailWork* w, FxTrailScratch* s);
static void fx_trails_step(FxTrailHost* host, s32 unused, FxTrailWork* w);

/*
 * The particle swarm effects (src/effect/lib/part): 256 particles that circle round `center` while their
 * progress runs from 0 to 0x4000 (and, in wrap mode, start over). FxPartWork is the part of the work area
 * the three bodies use, FxPartScratch the per-frame scratch.
 */
typedef struct FxPartWork {
    /* 0x000 */ GameTexBuf* tex;
    /* 0x004 */ Vec center;
    /* 0x010 */ u8 pad10[0x28 - 0x10];
    /* 0x028 */ s32 prog[256];
    /* 0x428 */ s16 laps[256];
    /* 0x628 */ Vec out[256];       /* the particle positions of the last frame */
    /* 0x1228 */ s32 mode;          /* 0xFFFF: the particles stop at the end, else they wrap; 0x10000 when all stopped */
    /* 0x122C */ u8 pad122c[4];
    /* 0x1230 */ s32 tick;
    /* 0x1234 */ u8 pad1234[4];
    /* 0x1238 */ s32 base;
    /* 0x123C */ s32 rate;
    /* 0x1240 */ s32 spin;
    /* 0x1244 */ s32 spin2;
    /* 0x1248 */ f32 radius;
    /* 0x124C */ f32 hgt;
    /* 0x1250 */ f32 scale;
    /* 0x1254 */ f32 k1254;
    /* 0x1258 */ f32 k1258;
    /* 0x125C */ u8 col[3];
    /* 0x125F */ u8 amax;
    /* 0x1260 */ u8 alpha[256];
} FxPartWork;

typedef struct FxPartScratch {
    /* 0x000 */ Vec pos[256];
    /* 0xC00 */ f32 size[256];
    /* 0x1000 */ s32 live[256];
} FxPartScratch;

static void fx_part_place(void* unused, FxPartWork* w, FxPartScratch* s);
static void fx_part_draw(FxWaveHost230* host, FxPartWork* w, FxPartScratch* s);
static void fx_part_step(FxWaveHost230* host, s32 unused, FxPartWork* w);

/* swirl */
static void fx_swirl_cyl_place(void* unused, FxSwirlWork* w, FxSwirlScratch* s);
static void fx_swirl_a_place(void* unused, FxSwirlWork* w, FxSwirlScratch* s);
static void fx_swirl_b_place(void* unused, FxSwirlWork* w, FxSwirlScratch* s);
static void fx_swirl_c_place(void* unused, FxSwirlWork* w, FxSwirlScratch* s);
static void fx_swirl_a_draw(FxWaveHost* host, FxSwirlWork* w, FxSwirlScratch* s);
static void fx_swirl_update(FxWaveCtl* ctl, s32 unused, FxSwirlWork* w);
static void fx_swirl2_place(FxWaveCtl* ctl, FxSwirl2Work* w, FxSwirl2Scratch* s);
static void fx_swirl2_draw(FxWaveCtl* ctl, FxSwirl2Work* w, FxSwirl2Scratch* s);
static void fx_swirl_cyl_draw(FxWaveHost* host, FxSwirlWork* w, FxSwirlScratch* s);
static void fx_swirl_b_draw(FxWaveHost* host, FxSwirlWork* w, FxSwirlScratch* s);
static void fx_swirl_c_draw(FxWaveHost* host, FxSwirlWork* w, FxSwirlScratch* s);

/* rite */
static void fx_rite_u_place(void* unused, FxRiteWork* w, FxRiteScratch* s);
static void fx_rite_l_place(void* unused, FxRiteWork* w, FxRiteScratch* s);
static void fx_rite_b_place(void* unused, FxRiteWork* w, FxRiteScratch* s);
static void fx_rite_v_place(void* unused, FxRiteWork* w, FxRiteScratch* s);
static void fx_rite_w_place(FxWaveCtl* ctl, FxRiteWork* w, FxRiteScratch* s);
static void fx_rite_h_place(void* unused, FxRiteWork* w, FxRiteScratch* s);
static void fx_rite_u_draw(FxWaveHost* host, FxRiteWork* w, FxRiteScratch* s);
static void fx_rite_l_draw(FxWaveHost230* host, FxRiteWork* w, FxRiteScratch* s);
static void fx_rite_b_draw(FxWaveHost230* host, FxRiteWork* w, FxRiteScratch* s);
static void fx_rite_v_draw(FxWaveHost* host, FxRiteWork* w, FxRiteScratch* s);
static void fx_rite_w_draw(FxWaveHost230* host, FxRiteWork* w, FxRiteScratch* s);
static void fx_rite_h_draw(FxWaveHost230* host, FxRiteWork* w, FxRiteScratch* s);
static void fx_rite_update(FxWaveCtl* ctl, s32 unused, FxRiteWork* w);

/* funnel draws and update */
static void fx_rings2_draw(void* unused, FxRings2DrawWork* w, FxFnRingsScratch* s);
static void fx_fnline_draw(FxWaveHost230* host, FxFnLineDrawWork* w, FxFnLineScratch* s);
static void fx_fnband_draw(void* unused, FxFnBandDrawWork* w, FxFnScratch* s);
static void fx_fnhelix_draw(FxWaveHost230* host, FxFnHelixDrawWork* w, FxFnHelixScratch* s);
static void fx_lattice5_draw(FxWaveHost230* host, FxLat5DrawWork* w, FxFnLatticeScratch* s);

static void fx_orbit64_place(void* unused, FxOrbit64Work* w, FxOrbit64Scratch* s);
static void fx_fnmodel8_mtx(FxWaveCtl* ctl, FxFnModel8Work* w, FxFnModel8Scratch* s);
static void fx_fnscreen_draw(void* unused, FxFnScreenDrawWork* w, FxFnScreenScratch* s);
static void fx_swarm40_draw(FxWaveHost230* host, FxSwarm40DrawWork* w, FxFn40Scratch* s);
static void fx_swarm128f_draw(FxWaveHost230* host, FxSwarm128fWork* w, FxSwarm128fScratch* s);
static void fx_orbit64_draw(FxWaveHost230* host, FxOrbit64DrawWork* w, FxOrbit64Scratch* s);

/* wave */
static void fx_wave_table(void* unused, FxWaveWork* w, FxWaveScratch* s);
static void fx_wave_shape(void* unused, FxWaveWork* w, FxWaveScratch* s);
static void fx_wave_rings16(void* unused, FxWaveWork* w, FxWaveScratch* s);
static void fx_wave_rings16_draw(FxWaveHost* host, FxWaveWork* w, FxWaveScratch* s);
static void fx_wave_rings16_pts(void* unused, FxWaveWork* w, FxWaveScratch* s);
static void fx_wave_update(FxWaveCtl* ctl, s32 unused, FxWaveWork* w);
/* fx_wave_init (b018's own start) is declared in b018.c after the .init pragma: MWCC puts a function in the section
 * current at its first declaration. */
static void fx_wave_fields(void* unused, FxWaveWork* w, FxWaveScratch* s);
static void fx_wave_discs_draw(FxWaveHost* host, FxWaveWork* w, FxWaveScratch* s);
static void fx_wave_fields_draw(FxWaveHost* host, FxWaveWork* w, FxWaveScratch* s);
static void fx_wave_helices_draw(FxWaveHost* host, FxWaveWork* w, FxWaveScratch* s);
static void fx_wave_table_draw(FxWaveHost230* host, FxWaveWork* w, FxWaveScratch* s);
static void fx_wave_ring_draw(FxWaveHost230* host, FxWaveWork* w, FxWaveScratch* s);
static void fx_wave_shape_draw(FxWaveHost230* host, FxWaveWork* w, FxWaveScratch* s);
static void fx_wave_helices(void* unused, FxWaveWork* w, FxWaveScratch* s);
static void fx_wave_ring(FxWaveOuter* a, FxWaveWork* w, FxWaveScratch* s);

/* burst */
static s32 fx_burst_step(FxBurst* b, GfxOT* ot, s32 frame);

/* strip */
static s32 fx_strips_step(FxStrip* strip, GfxOT* ot, s32 count);

/* beam */
static s32 fx_beams_step(FxBeam* beam, GfxOT* ot, s32 count);
static s32 fx_beams2_step(FxBeam* beam, GfxOT* ot, s32 count);
static s32 fx_shards_step(FxShard* f, GfxOT* ot, s32 count);

/* streams */
struct FxOrbit64cWork_fxorbit64cplacer2;
struct FxOrbit64cScratch_fxorbit64cplacer2;
struct FxBand2cWork;
struct FxBand2cScratch;
struct FxRings16x2Work;
struct FxRings16x2Scratch;
struct FxSphere64Work;
struct FxSphere64Scratch;
struct FxHalo33bWork;
struct FxHalo33bScratch;
struct FxOrbit64cDrawWork_fxorbit64cdrawr3;
struct FxOrbit64cScratch_fxorbit64cdrawr3;
struct FxStreams80Work;
struct FxStreams80Scratch;
struct FxHalo33DrawWork_fxhalo33drawr3;
struct FxHalo33Scratch_fxhalo33drawr3;
struct FxBand2DrawWork_fxband2drawr1;
struct FxBand2Scratch_fxband2drawr1;
struct FxDiscs16DrawWork_fxdiscs16drawr1;
struct FxDiscs16Scratch_fxdiscs16drawr1;
struct FxHelix64bDrawWork_fxhelix64bdrawr3;
struct FxHelix64bScratch_fxhelix64bdrawr3;
/* File-scope tags, so the prototypes below name the same types as the definitions (a tag first seen in a parameter list would be local to it). */
struct FxBand2DrawWork_fxband2drawr1;
struct FxBand2Scratch_fxband2drawr1;
struct FxBand2cScratch;
struct FxBand2cWork;
struct FxDiscs16DrawWork_fxdiscs16drawr1;
struct FxDiscs16Scratch_fxdiscs16drawr1;
struct FxHalo33DrawWork_fxhalo33drawr3;
struct FxHalo33Scratch_fxhalo33drawr3;
struct FxHalo33bScratch;
struct FxHalo33bWork;
struct FxHelix64bDrawWork_fxhelix64bdrawr3;
struct FxHelix64bScratch_fxhelix64bdrawr3;
struct FxMotes128dScratch_fxmotes128dplacer1;
struct FxMotes128dWork_fxmotes128dplacer1;
struct FxMotes256Scratch;
struct FxMotes256Work;
struct FxOrbScratchA_fxorbsdrawar1;
struct FxOrbScratchA_fxorbsdrawar2;
struct FxOrbWorkA_fxorbsdrawar1;
struct FxOrbWorkA_fxorbsdrawar2;
struct FxOrbit64cDrawWork_fxorbit64cdrawr3;
struct FxOrbit64cScratch_fxorbit64cdrawr3;
struct FxOrbit64cScratch_fxorbit64cplacer2;
struct FxOrbit64cWork_fxorbit64cplacer2;
struct FxOrbs256Scratch;
struct FxOrbs256Scratch_fxorbs256drawn4;
struct FxOrbs256Work;
struct FxOrbs256Work_fxorbs256drawn4;
struct FxRings16x2Scratch;
struct FxRings16x2Work;
struct FxSphere64Scratch;
struct FxSphere64Work;
struct FxSprites64Scratch_fxsprites64drawr2;
struct FxSprites64Work_fxsprites64drawr2;
struct FxStreams80Scratch;
struct FxStreams80Work;
struct FxSwarm256Scratch;
struct FxSwarm256Work;

static void fx_orbit64c_place_r2(void* unused, struct FxOrbit64cWork_fxorbit64cplacer2* w, struct FxOrbit64cScratch_fxorbit64cplacer2* s);
static void fx_band2c_place(void* unused, struct FxBand2cWork* w, struct FxBand2cScratch* s);
static void fx_rings16x2_place(void* unused, struct FxRings16x2Work* w, struct FxRings16x2Scratch* s);
static void fx_sphere64_place(void* unused, struct FxSphere64Work* w, struct FxSphere64Scratch* s);
static void fx_halo33b_place(void* unused, struct FxHalo33bWork* w, struct FxHalo33bScratch* s);
static void fx_orbit64c_draw_r3(FxWaveHost230* host, struct FxOrbit64cDrawWork_fxorbit64cdrawr3* w, struct FxOrbit64cScratch_fxorbit64cdrawr3* s);
static void fx_streams80_draw(FxWaveHost230* host, struct FxStreams80Work* w, struct FxStreams80Scratch* s);
static void fx_halo33_draw_r3(FxWaveHost230* host, struct FxHalo33DrawWork_fxhalo33drawr3* w, struct FxHalo33Scratch_fxhalo33drawr3* s);
static void fx_band2_draw_r1(FxWaveHost230* host, struct FxBand2DrawWork_fxband2drawr1* w, struct FxBand2Scratch_fxband2drawr1* s);
static void fx_discs16_draw_r1(FxWaveHost230* host, struct FxDiscs16DrawWork_fxdiscs16drawr1* w, struct FxDiscs16Scratch_fxdiscs16drawr1* s);
static void fx_helix64b_draw_r3(FxWaveHost230* host, struct FxHelix64bDrawWork_fxhelix64bdrawr3* w, struct FxHelix64bScratch_fxhelix64bdrawr3* s);
/* fx_streams_init (b082's and b100's start) is declared where it is defined or used: in b082 it follows the .init
 * pragma (MWCC puts a function in the section current at its first declaration). */
static s32 fx_streams_init_p1(FxWaveCtl* ctl, s32 cmd, FxStreamsWork* w);
static void fx_streams_update(FxWaveCtl* ctl, s32 cmd, FxStreamsWork* w);
static void fx_streams80_place(void* unused, FxStreamsWork* w, FxStreamsScratch* s);
static void fx_streams32_place(void* unused, FxStreamsWork* w, FxStreamsScratch* s);
static void fx_streams32_draw(void* unused, FxStreamsWork* w, FxStreamsScratch* s);

/* path */
static void fx_motes128f_place_n1(void* unused, FxPathWork* w, FxPathScratch* s);
static s32 fx_path_init(FxOrb64Ctl* ctl, s32 cmd, FxPathWork* w);
static s32 fx_path_init_p1(FxOrb64Ctl* ctl, s32 cmd, FxPathWork* w);
static void fx_path_update(FxOrb64Ctl* ctl, s32 cmd, FxPathWork* w);
static void fx_path_place_bc(FxOrb64Ctl* ctl, FxPathWork* w, FxPathScratch* sc);
static void fx_path_draw_a(FxOrb64Ctl* ctl, FxPathWork* w, FxPathScratch* sc);
static void fx_path_draw_bc(FxOrb64Ctl* ctl, FxPathWork* w, FxPathScratch* sc);

/* dpath, dual256 */
static s32 fx_dpath_init(FxOrb64Ctl* ctl, s32 cmd, FxDPathWork* w);
static void fx_dpath_step(FxOrb64Ctl* ctl, s32 cmd, FxDPathWork* w);
static void fx_dpath_place_a(FxOrb64Ctl* host, FxDPathWork* w, FxDPathScratch* s);
static void fx_dpath_draw_a(FxOrb64Ctl* ctl, FxDPathWork* w, FxDPathScratch* sc);
static void fx_dpath_swarm_place(void* unused, FxDPathWork* w, FxDPathScratch* s);
/* fx_dual256_init: declared in z111.c after its .init pragma (a module start compiled into .init). */
static void fx_dual256_step(FxOrb64Ctl* ctl, s32 cmd, FxDual256Work* w);
static void fx_motes128d_place_r1(void* unused, struct FxMotes128dWork_fxmotes128dplacer1* w, struct FxMotes128dScratch_fxmotes128dplacer1* s);
static void fx_orbs256_draw_n4(FxOrbView* view3d, struct FxOrbs256Work_fxorbs256drawn4* w, struct FxOrbs256Scratch_fxorbs256drawn4* sc);
static void fx_orbs_draw_a_r2(FxOrbView* view3d, struct FxOrbWorkA_fxorbsdrawar2* w, struct FxOrbScratchA_fxorbsdrawar2* sc);
static void fx_motes256_place(void* unused, struct FxMotes256Work* w, struct FxMotes256Scratch* s);
static void fx_swarm256_place(void* unused, struct FxSwarm256Work* w, struct FxSwarm256Scratch* s);
static void fx_orbs256_draw(FxOrbView* view3d, struct FxOrbs256Work* w, struct FxOrbs256Scratch* sc);
static void fx_orbs_draw_a_r1(FxOrbView* view3d, struct FxOrbWorkA_fxorbsdrawar1* w, struct FxOrbScratchA_fxorbsdrawar1* sc);

/* grid2 */
/* fx_grid2_init: declared in z039.c (the module's own start is compiled after _unresolved, in .init). */
static void fx_grid2_step(FxOrb64Ctl* ctl, s32 cmd, FxGrid2Work* w);
static void fx_grid2_motes_place(FxOrb64Ctl* host, FxGrid2Work* w, FxGrid2Scratch* s);
static void fx_grid2_place(void* unused, FxGrid2Work* w, FxGrid2Scratch* s);
static void fx_grid2_draw(FxOrb64Ctl* ctl, FxGrid2Work* w, FxGrid2Scratch* sc);

/* path2 */
/* fx_path2_init: declared in z037.c (the module's own start is compiled after _unresolved, in .init). */
static void fx_path2_update(FxOrb64Ctl* ctl, s32 cmd, FxPath2Work* w);
static void fx_path2_place_a(void* unused, FxPath2Work* w, FxPath2Scratch* s);
static void fx_path2_draw_a(FxOrb64Ctl* ctl, FxPath2Work* w, FxPath2Scratch* sc);
static void fx_path2_place_bc(FxOrb64Ctl* ctl, FxPath2Work* w, FxPath2Scratch* sc);
static void fx_path2_draw_bc(FxOrb64Ctl* ctl, FxPath2Work* w, FxPath2Scratch* sc);
static s32 fx_path3_init(FxOrb64Ctl* ctl, s32 cmd, FxPath3Work* w);
static void fx_path3_update(FxOrb64Ctl* ctl, s32 cmd, FxPath3Work* w);
static void fx_path3_place_a(void* unused, FxPath3Work* w, FxPath2Scratch* s);
static void fx_path3_draw_a(FxOrb64Ctl* ctl, FxPath3Work* w, FxPath2Scratch* sc);
static void fx_path3_place_bc(FxOrb64Ctl* ctl, FxPath3Work* w, FxPath2Scratch* sc);
static void fx_path3_draw_bc(FxOrb64Ctl* ctl, FxPath3Work* w, FxPath2Scratch* sc);

/* orb64 */
static s32 fx_orbs64_init(FxOrb64Ctl* ctl, s32 cmd, FxOrb64Work* w);
static void fx_orbs64_update(FxOrb64Ctl* ctl, s32 cmd, FxOrb64Work* w);
static void fx_orbs64_place_a(void* unused, FxOrb64Work* w, FxOrb64Scratch* s);
static void fx_orbs64_place_b(void* unused, FxOrb64Work* w, FxOrb64Scratch* s);
static void fx_orbs64_draw_a(FxOrb64Ctl* ctl, FxOrb64Work* w, FxOrb64Scratch* s);
static void fx_orbs64_draw_b(FxOrb64Ctl* ctl, FxOrb64Work* w, FxOrb64Scratch* s);

/* disc */
static s32 fx_discs_step(FxDisc* disc, GfxOT* ot, s32 count);

/* blur */
static s32 fx_blur_step(FxBlur* b, GfxOT* ot, s32 count);
static s32 fx_blur_step_n1(FxBlur2* b, GfxOT* ot, s32 count);

/* screenglow */
static s32 fx_screenglow_step(FxScreenGlow* b, GfxOT* ot, s32 count);

/* flash */
static s32 fx_flash_step(FxFlash* b, GfxOT* ot, s32 count);

/* twist */
static s32 fx_twists_step(FxTwist* tw, GfxOT* ot, s32 count);

/* bounce */
static s32 fx_bounce_step(FxBounce* d, GfxOT* ot, s32 count);
static s32 fx_tumble_step(FxTumble* d, GfxOT* ot, s32 count);

/* tailgen */
static s32 fx_tailgen_step(FxTailGen* g, s32 count);

/* coil */
static s32 fx_coils_step(FxCoil* c, GfxOT* ot, s32 count);
static s32 fx_tubes_step(FxTube* t, GfxOT* ot, s32 count);
static s32 fx_rcoils_step(FxRCoil* c, GfxOT* ot, s32 count);

/* halo */
static s32 fx_halos_step(FxHalo* h, GfxOT* ot, s32 count);

/* kite */
static s32 fx_kites_step(FxKite* k, GfxOT* ot, s32 count);

/* spinquad */
static s32 fx_spinquads_step(FxSpinQuad* s, GfxOT* ot, s32 count);

/* loop */
static s32 fx_loops_step(FxLoop* lp, GfxOT* ot, s32 count);

/* init: the fx_collect_targets* bodies are defined before their callers (no prototypes here, so a linked module can
 * place them in .init; docs/effect-lib.md, "Entry points in .init"). */

/* funnel */
static void fx_funnel_mesh(void* unused, FxFnWork* w, FxFnScratch* s);
static void fx_funnel_orbs(void* unused, FxFnWork* w, FxFnScratch* s);
static void fx_funnel_rings2(void* unused, FxFnRingsWork* w, FxFnRingsScratch* s);
static void fx_funnel_line(void* unused, FxFnLineWork* w, FxFnLineScratch* s);
static void fx_funnel_helix2(void* unused, FxFnHelixWork* w, FxFnHelixScratch* s);
static void fx_funnel_orbs40(void* unused, FxFn40Work* w, FxFn40Scratch* s);
static void fx_funnel_lattice(void* unused, FxFnLatticeWork* w, FxFnLatticeScratch* s);

/* debris */
static s32 fx_debris_step(FxDebris* d, GfxOT* ot, s32 count);
static s32 fx_tails_step(FxTail* t, GfxOT* ot, s32 count);
static s32 fx_tails2_step(FxTail2* t, GfxOT* ot, s32 count);
static s32 fx_motes_step(FxMote* m, GfxOT* ot, s32 count);

/* misc */
static void fx_wave_pair(void* unused, FxWavePairWork* w, FxWavePairScratch* s);
static void fx_copy_params(FxWaveCtl* ctl, FxCopyWork* w, FxCopyScratch* s);
/* fx_init_tex23 is declared by its callers (z276/z278 declare it after their .init pragma). */

/* spline */
static s32 fx_spline3(FxSpline* sp);
static s32 fx_splines_step(FxRibbon2* rb, GfxOT* ot, s32 count);

/* billboard */
/*
 * The four corners (out[0..3], camera space) of a screen-aligned strip from a
 * to b whose width is wa at a and wb at b; *zrange (two floats, [0] the
 * running minimum, [1] the candidate) keeps the smaller value. Returns *zrange.
 */
static f32 fx_strip_quad(Vec* out, Vec a, Vec b, f32* zrange, f32 wa, f32 wb);
static f32 fx_ribbon_quads(Vec* out, Vec* a, Vec* b, f32* zr, f32 wa, f32 wb, f32 k);
static f32 fx_line_quads(Vec* out, Vec a, Vec b, f32* depth, f32 w0, f32 w1, f32 k);
static f32 fx_line_quads3(Vec* out, Vec a, Vec b, f32* depth, f32 w0, f32 w1, f32 k);

/* grid (fourth run) */
static void fx_grid24_place(FxGridTop* top, FxGridWork* w, FxGridScratch* s);
static void fx_grid24_draw(FxOrbView* view3d, FxGridWork* w, FxGridScratch* s);
static void fx_motes64_place(FxMotes64Host* host, FxMotes64Work* w, FxMotes64Scratch* s);
static void fx_sprites64_draw(FxWaveHost230* host, FxSprites64Work* w, FxSprites64Scratch* s);
static void fx_sprites64_draw_r2(FxWaveHost230* host, struct FxSprites64Work_fxsprites64drawr2* w, struct FxSprites64Scratch_fxsprites64drawr2* s);
static void fx_grid_step(FxGridTop* top, s32 unused, FxGridWork* w);

static void fx_orbs3_draw(FxOrbView* view3d, FxOrbs3Work* w, FxOrbs3Scratch* s);

static void fx_chain_place(void* unused, FxChainWork* w, FxChainScratch* s);

static void fx_chain_draw(FxOrbView* view3d, FxChainWork* w, FxChainScratch* s);

static void fx_motes256b_place(FxMotes256bHost* host, FxMotes256bWork* w, FxMotes256bScratch* s);

static s32 fx_cones_step(FxCone* e, GfxOT* ot, s32 count);

static s32 fx_prisms_step(FxPrism* e, GfxOT* ot, s32 count);

/* FxBurst cut to 2 bursts, 60 sprites and 3 rings (z175, fx_burst_step_z175). */
typedef struct FxBurst2 {
    /* 0x00 */ s32 mode;
    /* 0x04 */ s32 target;
    /* 0x08 */ f32 side;
    /* 0x0C */ s32 trigger[2];
    /* 0x14 */ u8 kind[2];
    /* 0x16 */ u8 pad16[2];
    /* 0x18 */ f32 off_x;
    /* 0x1C */ f32 off_y;
    /* 0x20 */ f32 off_z;
    /* 0x24 */ FxSprite sprites[60];
    /* 0x984 */ FxRing rings[3];
} FxBurst2;

#endif /* EFFECT_LIB_FXLIB_H */
