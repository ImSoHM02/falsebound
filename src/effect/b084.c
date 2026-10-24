/*
 * Effect module b084 (slot 84 of B_MODULE.MRG, REL header id 99): b119's code
 * (same bodies, other joints, timing and spark colour; written as a copy of
 * src/effect/b119.c because that module keeps its bodies local). A trail
 * of 48 glowing particles that follows a path between two attachment points
 * of the battle model, shedding rings (8 points per particle) and sparks (16
 * short segments per particle). Protocol and naming: effect/effect.h.
 */
#include <effect/effect.h>
#include <effect/imports.h>
#include <effect/lib/fxdiv.h>
#include <game/asset_path.h>
#include <game/camera.h>
#include <game/gxstate.h>
#include <game/light.h>
#include <game/math.h>
#include <game/unit_800A99F4.h>
#include <dolphin/mtx.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* Particles in the trail; each one owns 8 ring points and 16 sparks. */
#define B084_N 0x30

/*
 * The state of the effect, at +0x30C of the work area. Progress values are
 * fixed point, 0x4000 = 1.0; the angles passed to fn_800A99F4 use 0x10000 per
 * turn.
 */
typedef struct B084Fx {
    /* 0x000 */ GameTexBuf* tex[3];                /* images: tex[0] trail, tex[1] ring, tex[2] unused here */
    /* 0x00C */ Vec joint[8];                  /* attachment points of the source model, refreshed every frame */
    /* 0x06C */ Vec end;                       /* end of the path (work.b) */
    /* 0x078 */ u8 pad_78[0x18];
    /* 0x090 */ u32 flags;
    /* 0x094 */ s32 time;                      /* frames since the effect started to run */
    /* 0x098 */ s32 progress;                  /* 0x10000 when the particles stop being replaced */
    /* 0x09C */ Vec target[B084_N];            /* where each particle is headed (one of the joints) */
    /* 0x2DC */ s16 state[B084_N];             /* 0 idle, 1 started, 2..0xB running, 0xA restarted */
    /* 0x33C */ s32 joint_count;
    /* 0x340 */ s32 prog[B084_N];              /* trail progress, 0x4000 = done */
    /* 0x400 */ s32 speed;
    /* 0x404 */ s32 step;                      /* progress distance between the two points of a trail segment */
    /* 0x408 */ f32 radius;
    /* 0x40C */ u8 color[4];
    /* 0x410 */ Vec origin[B084_N];            /* where each particle's rings and sparks hang */
    /* 0x650 */ s32 ring_prog[B084_N][8];
    /* 0xC50 */ s16 ring_state[B084_N];        /* 0 idle, 1 running, 2 finished */
    /* 0xCB0 */ s32 ring_speed;
    /* 0xCB4 */ s32 ring_accel;
    /* 0xCB8 */ s32 ring_c;
    /* 0xCBC */ s32 ring_spin;
    /* 0xCC0 */ f32 ring_r0;
    /* 0xCC4 */ f32 ring_r1;
    /* 0xCC8 */ f32 ring_r2;
    /* 0xCCC */ u8 ring_color[4];
    /* 0xCD0 */ u8 pad_cd0[0x240];
    /* 0xF10 */ s32 spark_prog[B084_N][16];
    /* 0x1B10 */ s16 spark_state[B084_N];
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
} B084Fx;

/* The start of the work area. */
typedef struct B084Work {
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
    /* 0x30C */ B084Fx fx;
} B084Work;

/* Per-frame scratch of fn_99_818: the positions the draw functions project. */
typedef struct B084Scratch {
    /* 0x0000 */ Vec trail[B084_N][2];
    /* 0x0480 */ u8 trail_alpha[B084_N];
    /* 0x04B0 */ Vec ring_pos[B084_N][8];
    /* 0x16B0 */ f32 ring_scale[B084_N][8];
    /* 0x1CB0 */ u8 ring_alpha[B084_N][8];
    /* 0x1E30 */ Vec spark_pos[B084_N][16][2];
    /* 0x6630 */ f32 spark_scale[B084_N][16];
    /* 0x7230 */ u8 spark_alpha[B084_N][16];
} B084Scratch;

/* The prims the draw functions build on the stack. */
typedef struct B084Point { /* a point prim that is set up and never submitted (tag 0x28) */
    GfxPrim hdr;
    GXColor c0;
} B084Point;

typedef struct B084Line { /* two coloured vertices */
    GfxPrim hdr;
    GXColor c0;
    Vec p0;
    GXColor c1;
    Vec p1;
    u8 tail[0x10];
} B084Line;

typedef struct B084Quad { /* a textured quad */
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
} B084Quad;

static int fn_99_3A0(B084Work* w, int cmd, B084Fx* fx);
static void fn_99_818(B084Work* w, int cmd, B084Fx* fx);
static void fn_99_CBC(B084Work* w, B084Fx* fx, B084Scratch* s);
static void fn_99_F2C(B084Work* w, B084Fx* fx, B084Scratch* s);
static void fn_99_1080(B084Work* w, B084Fx* fx, B084Scratch* s);
static void fn_99_1234(B084Work* w, B084Fx* fx, B084Scratch* s);
static void fn_99_1568(B084Work* w, B084Fx* fx, B084Scratch* s);
static void fn_99_1758(B084Work* w, B084Fx* fx, B084Scratch* s);

void _prolog(void)
{
}

void _epilog(void)
{
    light_end(3);
    fn_800A4B94(3);
}

int _unresolved(B084Work* w, int cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    B084Fx* fx = &w->fx;
    s32 h0;
    s32 h1;
    int i;
    Vec t;

    if (cmd >= 0) {
        fn_99_3A0(w, cmd, fx);
        w->finished = 0;
        w->running = 0;
        w->frame = 0;
        w->spread = 0;
        w->unk218[0] = 1.0f;
        w->unk218[1] = 1.0f;
        w->unk218[2] = 1.0f;
        w->unk224[0] = 0;
        w->unk224[1] = 0;
        w->unk224[2] = 0;
        h0 = effect_get_arg_c();
        h1 = effect_get_arg_b();
        fn_800ACEB0(h0, 0, 0x25);
        fn_800ACEB0(h0, 1, 0x2C);
        fn_800ACEB0(h0, 2, 0x23);
        fn_800ACEB0(h0, 3, 0x4A);
        fn_800ACEB0(h0, 4, 0x17);
        fn_800ACEB0(h0, 5, 0x4D);
        fn_800ACEB0(h0, 6, 0x53);
        fn_800ACEB0(h0, 7, 0x55);
        fn_800ACEB0(h1, 0, 1);
        return 0;
    }
    w->running = 0;
    cam_copy_view_mtx(w->view);
    cam_get_billboard_mtx(w->facing);
    h0 = effect_get_arg_c();
    h1 = effect_get_arg_b();
    fn_800ACE40(h0, 0, &w->a);
    fn_800ACE40(h1, 0, &w->b);
    PSVECSubtract(&w->b, &w->a, &w->d);
    if (w->frame == 0) {
        w->a0 = w->a;
        w->b0 = w->b;
        w->d0 = w->d;
    }
    t = w->d;
    w->e.x = t.x * w->spread / 65536.0f;
    w->e.y = t.y * w->spread / 65536.0f;
    w->e.z = t.z * w->spread / 65536.0f;
    for (i = 0; i < 8; i++) {
        fn_800ACE40(h0, i, &fx->joint[i]);
    }
    if (w->frame >= 0x22 && fx->progress < 0x10000) {
        fn_99_818(w, cmd, fx);
    }
    if (w->frame >= 0x60 && fx->progress < 0xFFFF) {
        fx->progress = 0xFFFF;
    }
    if (fx->progress == 0x10000) {
        w->finished = 0x10000;
    }
    w->frame = w->frame + 1;
    w->frame = w->frame % 0x1000000;
    if (w->frame >= 0x12C) {
        return 5;
    }
    if (w->running != 0) {
        return 3;
    }
    if (w->finished == 0x10000) {
        return 5;
    }
    return 0;
}

static int fn_99_3A0(B084Work* w, int cmd, B084Fx* fx)
{
    int i;
    int result;

    fx->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x29);
    fx->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    fx->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    if (fx->tex[0] != NULL && fx->tex[1] != NULL && fx->tex[2] != NULL) {
        result = 0;
    } else {
        result = 5;
    }
    fx->flags |= 0x10;
    fx->progress = 0;
    fx->time = 0;
    for (i = 0; i < B084_N; i++) {
        fx->prog[i] = (i * -0x4000) / 48;
        fx->state[i] = 0;
    }
    fx->joint_count = 8;
    fx->speed = 0x380;
    fx->step = 0x700;
    fx->radius = 16.0f;
    fx->color[0] = 0xFF; /* orange trails (b119 has 0x40, 0x80, 0xFF) */
    fx->color[1] = 0x60;
    fx->color[2] = 0x20;
    fx->color[3] = 0x80;
    for (i = 0; i < B084_N; i++) {
        int j;

        fx->ring_state[i] = 0;
        for (j = 0; j < 8; j++) {
            fx->ring_prog[i][j] = 0;
        }
    }
    fx->ring_color[0] = 0xFF;
    fx->ring_color[1] = 0x60;
    fx->ring_color[2] = 0x10;
    fx->ring_color[3] = 0x08;
    fx->ring_speed = 0x400;
    fx->ring_accel = 0;
    fx->ring_c = 0x152;
    fx->ring_spin = 0;
    fx->ring_r0 = 10.0f;
    fx->ring_r2 = 8.0f;
    fx->ring_r1 = 2.0f;
    for (i = 0; i < B084_N; i++) {
        int j;

        fx->spark_state[i] = 0;
        for (j = 0; j < 16; j++) {
            fx->spark_prog[i][j] = 0;
        }
    }
    fx->spark_step = 0x800;
    fx->spark_color[0] = 0xFF;
    fx->spark_color[1] = 0x40;
    fx->spark_color[2] = 0x10;
    fx->spark_color[3] = 0x80;
    fx->spark_speed = 0x400;
    fx->spark_accel = 0;
    fx->spark_c = 0x152;
    fx->spark_spin = 0;
    fx->spark_r0 = 24.0f;
    fx->spark_r2 = 0.5f;
    fx->spark_r1 = 0.0f;
    fx->tex_w = 128.0f;
    fx->tex_h = 64.0f;
    fx->tex_u0 = 0x60;
    fx->tex_v0 = 0;
    fx->tex_u1 = 0x20;
    fx->tex_v1 = 0x20;
    return result;
}

static void fn_99_818(B084Work* w, int cmd, B084Fx* fx)
{
    B084Scratch s;
    int result = 0;
    int done;
    int i;
    int j;
    int n;

    fn_800A1998();
    fx->end = w->b0;
    fn_99_CBC(w, fx, &s);
    fn_99_1080(w, fx, &s);
    fn_99_1568(w, fx, &s);
    fn_99_F2C(w, fx, &s);
    fn_99_1234(w, fx, &s);
    fn_99_1758(w, fx, &s);
    done = 0;
    for (i = 0; i < B084_N; i++) {
        if (0xFFFF <= fx->progress && fx->prog[i] < 0) {
            fx->prog[i] = 0x4000;
        } else {
            fx->prog[i] = fx->prog[i] + fx->speed;
        }
        if (fx->prog[i] >= 0x4000) {
            if (fx->state[i] == 0) {
                fx->state[i] = 1;
            }
            if (fx->ring_state[i] == 0) {
                fx->ring_state[i] = 1;
            }
            if (fx->spark_state[i] == 0) {
                fx->spark_state[i] = 1;
            }
            if (fx->progress < 0xFFFF) {
                fx->prog[i] = fx->prog[i] - 0x4000;
                fx->target[i] = fx->joint[FX_MOD(i, fx->joint_count)];
            } else {
                fx->state[i] = 0xA;
                done++;
                fx->prog[i] = 0x4000;
            }
        }
        if (fx->state[i] == 1 || fx->state[i] == 0xA) {
            fx->state[i] = fx->state[i] + 1;
            fx->origin[i] = s.trail[i][0];
        }
    }
    if (done >= B084_N) {
        result = 1;
    }
    n = 0;
    for (i = 0; i < B084_N; i++) {
        if (fx->ring_state[i] == 1) {
            w->running = 1;
            for (j = 0; j < 8; j++) {
                if (0xFFFF <= fx->progress && fx->ring_prog[i][j] < 0) {
                    fx->ring_prog[i][j] = 0x4000;
                } else {
                    fx->ring_prog[i][j] = fx->ring_speed + (fx->ring_accel * fx->time + fx->ring_prog[i][j]);
                }
                if (fx->ring_prog[i][j] >= 0x4000) {
                    fx->ring_prog[i][j] = 0x4000;
                    if (j + 1 == 8) {
                        if (fx->state[i] != 0xB) {
                            int k;

                            fx->ring_state[i] = 0;
                            for (k = 0; k < 8; k++) {
                                fx->ring_prog[i][k] = 0;
                            }
                        } else {
                            fx->ring_state[i] = 2;
                        }
                    }
                }
            }
        }
        if (fx->ring_state[i] == 2) {
            n++;
        }
    }
    if (n >= B084_N) {
        result++;
        w->running = 0;
    }
    n = 0;
    for (i = 0; i < B084_N; i++) {
        if (fx->spark_state[i] == 1) {
            for (j = 0; j < 16; j++) {
                if (0xFFFF <= fx->progress && fx->spark_prog[i][j] < 0) {
                    fx->spark_prog[i][j] = 0x4000;
                } else {
                    fx->spark_prog[i][j] = fx->spark_speed + (fx->spark_accel * fx->time + fx->spark_prog[i][j]);
                }
                if (fx->spark_prog[i][j] >= 0x4000) {
                    fx->spark_prog[i][j] = 0x4000;
                    if (j + 1 == 16) {
                        if (fx->state[i] != 0xB) {
                            int k;

                            fx->spark_state[i] = 0;
                            for (k = 0; k < 16; k++) {
                                fx->spark_prog[i][k] = 0;
                            }
                        } else {
                            fx->spark_state[i] = 2;
                        }
                    }
                }
            }
        }
        if (fx->spark_state[i] == 2) {
            n++;
        }
    }
    if (n >= B084_N) {
        result++;
    }
    fx->time = fx->time + 1;
    if (result == 3) {
        fx->progress = 0x10000;
        w->running = 0;
    }
}

static void fn_99_CBC(B084Work* w, B084Fx* fx, B084Scratch* s)
{
    int a = 0x5863;
    int b = 0x2356;
    int i;

    for (i = 0; i < B084_N; i++) {
        int p = fx->prog[i];
        int q;
        int k;
        Vec d;
        Vec v;

        if (p >= 0x4000) {
            p = 0x4000;
        } else if (p <= 0) {
            p = 0;
            fx->target[i] = fx->joint[FX_MOD(i, fx->joint_count)];
        }
        q = p;
        for (k = 0; k < 2; k++) {
            f32 y;
            f32 r;

            if (q > 0x4000) {
                q = 0x4000;
            } else if (q <= 0) {
                q = 0;
            }
            y = fx->radius * fn_800A99F4(a + 0x4000);
            r = fx->radius * fn_800A99F4(a);
            v.x = r * fn_800A99F4(b);
            v.y = y;
            v.z = r * fn_800A99F4(b + 0x4000);
            PSVECAdd(&fx->end, &v, &v);
            PSVECSubtract(&v, &fx->target[i], &d);
            s->trail[i][k].x = d.x * q / 16384.0f;
            s->trail[i][k].y = d.y * q / 16384.0f;
            s->trail[i][k].z = d.z * q / 16384.0f;
            PSVECAdd(&fx->target[i], &s->trail[i][k], &s->trail[i][k]);
            q -= fx->step;
        }
        if (p < 0x3000) {
            s->trail_alpha[i] = fx->color[3];
        } else {
            s->trail_alpha[i] = fx->color[3] * (0x4000 - p) / 4096;
        }
        s->trail_alpha[i] = fx->color[3];
        a += 0x2358;
        b += 0x5358;
    }
}

static void fn_99_F2C(B084Work* w, B084Fx* fx, B084Scratch* s)
{
    B084Line q;
    f32 depth;
    int i;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    GfxOT* ot = fn_800A1998();

    q.hdr.flags = 0x82;
    q.hdr.tag = 0x38;
    q.hdr.count_m1 = 1;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 0);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < B084_N; i++) {
        if (fx->prog[i] > 0 && fx->prog[i] < 0x4000) {
            r = fx->color[0];
            g = fx->color[1];
            b = fx->color[2];
            a = s->trail_alpha[i];
            q.c0.r = r;
            q.c0.g = g;
            q.c0.b = b;
            q.c0.a = 0;
            q.c1.r = r;
            q.c1.g = g;
            q.c1.b = b;
            q.c1.a = a;
            math_prim_to_view(s->trail[i], w->view, &q.hdr, &depth);
            gfx_submit(&q.hdr, ot, 4.0f * depth);
        }
    }
}

static void fn_99_1080(B084Work* w, B084Fx* fx, B084Scratch* s)
{
    int i;
    int j;
    int a = 0x5863;
    int b = 0x2356;
    int c = 0x5423;

    for (i = 0; i < B084_N; i++) {
        for (j = 0; j < 8; j++) {
            int p = fx->ring_prog[i][j];
            f32 r;
            f32 y;
            f32 x;

            if (p > 0x4000) {
                p = 0x4000;
            } else if (p <= 0) {
                p = 0;
            }
            r = fx->ring_r0 * fn_800A99F4(p);
            y = r * fn_800A99F4(a + 0x4000);
            x = r * fn_800A99F4(a);
            s->ring_scale[i][j] = fn_800A99F4(p) * (fx->ring_r2 + fx->ring_r1 * fn_800A99F4(c));
            s->ring_pos[i][j].x = x * fn_800A99F4(b);
            s->ring_pos[i][j].y = y;
            s->ring_pos[i][j].z = x * fn_800A99F4(b + 0x4000);
            PSVECAdd(&fx->origin[i], &s->ring_pos[i][j], &s->ring_pos[i][j]);
            if (p < 0x2000) {
                s->ring_alpha[i][j] = fx->ring_color[3];
            } else {
                s->ring_alpha[i][j] = fx->ring_color[3] * (0x4000 - p) / 0x2000;
            }
            c += 0x5853;
            a += 0x2358;
            b += 0x5358;
        }
    }
}

static void fn_99_1234(B084Work* w, B084Fx* fx, B084Scratch* s)
{
    GfxOT* ot = fn_800A1998();
    B084Quad q;
    Vec view;
    B084Point pt;
    Vec v;
    f32 depth;
    int spin = fx->ring_spin * fx->time;
    int i;
    int j;

    pt.hdr.flags = 0;
    pt.hdr.tag = 0x28;
    pt.hdr.count_m1 = 0;
    pt.hdr.tex_layers = 0;
    pt.hdr.vtx_prog = 0x9B;
    pt.hdr.next = NULL;
    prim_set_mtx(&pt.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBULL;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, fx->tex[0], 0);
    q.uv0.u = 0.0f;
    q.uv0.v = 0.0f;
    q.uv1.u = 1.0f;
    q.uv1.v = 0.0f;
    q.uv2.u = 1.0f;
    q.uv2.v = 1.0f;
    q.uv3.u = 0.0f;
    q.uv3.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < B084_N; i++) {
        for (j = 0; j < 8; j++) {
            if (fx->ring_prog[i][j] > 0 && fx->ring_prog[i][j] < 0x4000) {
                int ang;
                f32 sc;
                f32 c;
                f32 d;

                q.color.r = fx->ring_color[0];
                q.color.g = fx->ring_color[1];
                q.color.b = fx->ring_color[2];
                q.color.a = s->ring_alpha[i][j];
                ang = (j % 3) * 0x850 + spin + j * 0x1850;
                math_world_to_view(&s->ring_pos[i][j], w->view, &view, &depth);
                v = view;
                sc = s->ring_scale[i][j];
                c = sc * fn_800A99F4(ang - 0x2000);
                d = sc * fn_800A99F4(ang + 0x2000);
                q.p0 = v;
                q.p1 = v;
                q.p2 = v;
                q.p3 = v;
                q.p0.x += c;
                q.p0.y += d;
                q.p1.x -= d;
                q.p1.y += c;
                q.p2.x -= c;
                q.p2.y -= d;
                q.p3.x += d;
                q.p3.y -= c;
                gfx_submit(&q.hdr, ot, 4.0f * depth);
            }
        }
    }
}

static void fn_99_1568(B084Work* w, B084Fx* fx, B084Scratch* s)
{
    int a = 0x5863;
    int b = 0x2356;
    int c = 0x5423;
    int i;
    int j;

    for (i = 0; i < B084_N; i++) {
        for (j = 0; j < 16; j++) {
            int p = fx->spark_prog[i][j];
            int q;
            int k;

            if (p > 0x4000) {
                p = 0x4000;
            } else if (p <= 0) {
                p = 0;
            }
            q = p;
            for (k = 0; k < 2; k++) {
                f32 r;
                f32 y;
                f32 x;
                f32 t;

                r = fx->spark_r0 * fn_800A99F4(q);
                y = r * fn_800A99F4(a + 0x4000);
                x = r * fn_800A99F4(a);
                t = fx->spark_r2 + fx->spark_r1 * fn_800A99F4(c);
                s->spark_scale[i][j] = fn_800A99F4(q) * t;
                s->spark_pos[i][j][k].x = x * fn_800A99F4(b);
                s->spark_pos[i][j][k].y = y;
                s->spark_pos[i][j][k].z = x * fn_800A99F4(b + 0x4000);
                PSVECAdd(&fx->origin[i], &s->spark_pos[i][j][k], &s->spark_pos[i][j][k]);
                if (p < 0x2000) {
                    s->spark_alpha[i][j] = fx->spark_color[3];
                } else {
                    s->spark_alpha[i][j] = fx->spark_color[3] * (0x4000 - p) / 0x2000;
                }
                q -= fx->spark_step;
            }
            a += 0x2358;
            b += 0x5358;
            c += 0x5853;
        }
    }
}

static void fn_99_1758(B084Work* w, B084Fx* fx, B084Scratch* s)
{
    GfxOT* ot = fn_800A1998();
    B084Point pt;
    B084Quad q;
    B084Line ln;
    Vec v;
    Vec view;
    f32 depth;
    int spin = fx->spark_spin * fx->time;
    f32 u0;
    f32 u1;
    f32 v0;
    f32 v1;
    int i;
    int j;

    pt.hdr.flags = 0;
    pt.hdr.tag = 0x28;
    pt.hdr.count_m1 = 0;
    pt.hdr.tex_layers = 0;
    pt.hdr.vtx_prog = 0x9B;
    pt.hdr.next = NULL;
    prim_set_mtx(&pt.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBULL;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    ln.hdr.flags = 0x82;
    ln.hdr.tag = 0x38;
    ln.hdr.count_m1 = 1;
    ln.hdr.tex_layers = 0;
    ln.hdr.vtx_prog = 0x9B9B;
    ln.hdr.next = NULL;
    prim_set_mtx(&ln.hdr, 1);
    v1 = (f32)(fx->tex_v0 + (fx->tex_v1 - 1)) / fx->tex_h;
    u0 = (f32)(fx->tex_u0 + 1) / fx->tex_w;
    u1 = (f32)(fx->tex_u0 + (fx->tex_u1 - 1)) / fx->tex_w;
    v0 = (f32)(fx->tex_v0 + 1) / fx->tex_h;
    prim_set_tex_keep_mode(&q.hdr, fx->tex[1], 0);
    q.uv0.u = u0;
    q.uv0.v = v0;
    q.uv1.u = u1;
    q.uv1.v = v0;
    q.uv2.u = u1;
    q.uv2.v = v1;
    q.uv3.u = u0;
    q.uv3.v = v1;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_blend_mode(&ln.hdr, 0);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_blend_mode(&ln.hdr, 0);
    for (i = 0; i < B084_N; i++) {
        for (j = 0; j < 16; j++) {
            if (fx->spark_prog[i][j] > 0 && fx->spark_prog[i][j] < 0x4000) {
                int ang;
                f32 sc;
                f32 c;
                f32 d;

                q.color.r = fx->spark_color[0];
                q.color.g = fx->spark_color[1];
                q.color.b = fx->spark_color[2];
                q.color.a = s->spark_alpha[i][j];
                ang = (j % 3) * 0x850 + spin + j * 0x1850;
                math_world_to_view(&s->spark_pos[i][j][0], w->view, &view, &depth);
                v = view;
                sc = s->spark_scale[i][j];
                c = sc * fn_800A99F4(ang - 0x2000);
                d = sc * fn_800A99F4(ang + 0x2000);
                q.p0 = v;
                q.p1 = v;
                q.p2 = v;
                q.p3 = v;
                q.p0.x += c;
                q.p0.y += d;
                q.p1.x -= d;
                q.p1.y += c;
                q.p2.x -= c;
                q.p2.y -= d;
                q.p3.x += d;
                q.p3.y -= c;
                gfx_submit(&q.hdr, ot, 4.0f * depth);
                ln.c0.r = fx->spark_color[0];
                ln.c0.g = fx->spark_color[1];
                ln.c0.b = fx->spark_color[2];
                ln.c0.a = s->spark_alpha[i][j];
                ln.c1.r = fx->spark_color[0];
                ln.c1.g = fx->spark_color[1];
                ln.c1.b = fx->spark_color[2];
                ln.c1.a = 0;
                math_prim_to_view(s->spark_pos[i][j], w->view, &ln.hdr, &depth);
                gfx_submit(&ln.hdr, ot, 4.0f * depth);
            }
        }
    }
}
