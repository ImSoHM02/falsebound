/*
 * Effect module b085 (slot 85 of B_MODULE.MRG, REL header id 100): a relative of b084/b119 that keeps its bodies local.
 * 64 glowing particles fly from the source model's attachment point towards the target on wobbling spheres. When a
 * particle has arrived (state 1) and the effect lets it go on (state 2, from frame 0x64) it fades out on its second
 * counter and restarts at the source, and the first time it does so it sheds two bursts at its position: 10 rings
 * (burst A) and 10 two-point sparks that rise on a sine (burst B). Protocol and naming: effect/effect.h.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* The effect's work area (+0x30C of the controller). */
typedef struct B085Fx {
    /* 0x0000 */ GameTexBuf* tex[3];       /* particle (odd), particle (even), burst A ring */
    /* 0x000C */ s32 stage;                /* 0xFFFF fade-out, 0x10000 over */
    /* 0x0010 */ s32 w10;
    /* 0x0014 */ s32 frame;
    /* 0x0018 */ Vec src;                  /* the controller's source point of this frame */
    /* 0x0024 */ Vec start[64];            /* where each particle (re)started */
    /* 0x0324 */ s32 prog_a[64];           /* flight progress */
    /* 0x0424 */ s32 prog_b[64];           /* progress along the line to the target and of the fade-out */
    /* 0x0524 */ s16 state[64];            /* 0 flying, 1 arrived, 2 let go, 3 over */
    /* 0x05A4 */ f32 f5a4;
    /* 0x05A8 */ s32 rate_a;
    /* 0x05AC */ s32 rate_b;
    /* 0x05B0 */ s32 k5b0;
    /* 0x05B4 */ s32 spin;
    /* 0x05B8 */ f32 r_a;                  /* sphere radius over the flight */
    /* 0x05BC */ f32 w_a;                  /* its wobble */
    /* 0x05C0 */ f32 r_b;                  /* sphere radius over the second counter */
    /* 0x05C4 */ f32 w_b;
    /* 0x05C8 */ f32 k5c8;
    /* 0x05CC */ f32 size;
    /* 0x05D0 */ f32 size_w;
    /* 0x05D4 */ u8 col[4];
    /* 0x05D8 */ f32 tex_w;
    /* 0x05DC */ f32 tex_h;
    /* 0x05E0 */ s16 cell[4];
    /* burst A: 10 rings per particle */
    /* 0x05E8 */ Vec aorg[64];
    /* 0x08E8 */ s32 aprog[64][10];
    /* 0x12E8 */ s16 astate[64];          /* 0 ready, 1 running, 2 over */
    /* 0x1368 */ s32 arate;
    /* 0x136C */ s32 a136c;
    /* 0x1370 */ s32 aspin;
    /* 0x1374 */ f32 ar0;                  /* radius */
    /* 0x1378 */ f32 ar1;                  /* size */
    /* 0x137C */ f32 ar2;
    /* 0x1380 */ f32 ar3;                  /* size wobble */
    /* 0x1384 */ u8 acol[4];
    /* burst B: 10 two-point sparks per particle */
    /* 0x1388 */ Vec borg[64];
    /* 0x1688 */ s32 bprog[64][10];
    /* 0x2088 */ s16 bstate[64];
    /* 0x2108 */ s32 bstep;                /* progress distance between the two points of a spark */
    /* 0x210C */ s32 brate;
    /* 0x2110 */ s32 b2110;
    /* 0x2114 */ s32 bspin;
    /* 0x2118 */ f32 br0;                  /* radius */
    /* 0x211C */ f32 br1;                  /* rise */
    /* 0x2120 */ f32 br2;                  /* size */
    /* 0x2124 */ f32 br3;
    /* 0x2128 */ f32 br4;                  /* size wobble */
    /* 0x212C */ f32 btex_w;
    /* 0x2130 */ f32 btex_h;
    /* 0x2134 */ s16 bcell[4];
    /* 0x213C */ u8 bcol[4];
} B085Fx; /* size 0x2140 */

/* The start of the work area (the effect controller, as in b084). */
typedef struct B085Work {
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
    /* 0x30C */ B085Fx fx;
} B085Work;

/* Per-frame scratch of the step: the positions the draw functions project. */
typedef struct B085Scratch {
    /* 0x0000 */ Vec pos[64];
    /* 0x0300 */ f32 size[64];
    /* 0x0400 */ f32 unused400[64];
    /* 0x0500 */ u8 alpha[64];
    /* 0x0540 */ Vec apos[64][10];
    /* 0x2340 */ f32 asize[64][10];
    /* 0x2D40 */ u8 aalpha[64][10];
    /* 0x2FC0 */ Vec bpos[64][10][2];
    /* 0x6BC0 */ f32 bsize[64][10];
    /* 0x75C0 */ u8 balpha[64][10];
} B085Scratch; /* size 0x7840 */

/* The prims the draw functions build on the stack. */
typedef struct B085Line { /* two coloured vertices (set up and never submitted here) */
    GfxPrim hdr;
    GXColor c0;
    Vec p0;
    GXColor c1;
    Vec p1;
    u8 tail[0x8];
} B085Line; /* tag 0x38: 56 bytes */

typedef struct B085Quad { /* a textured quad */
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
} B085Quad;

static int fx_tr48_init_b085(B085Work* w, int cmd, B085Fx* fx);
static void fx_tr48_step_b085(B085Work* w, int cmd, B085Fx* fx);
static void fx_tr48_trail_place_b085(B085Work* w, B085Fx* fx, B085Scratch* s);
static void fx_tr48_trail_draw_b085(B085Work* w, B085Fx* fx, B085Scratch* s);
static void fx_tr48_rings_place_b085(B085Work* w, B085Fx* fx, B085Scratch* s);
static void fx_tr48_rings_draw_b085(B085Work* w, B085Fx* fx, B085Scratch* s);
static void fx_tr48_sparks_place_b085(B085Work* w, B085Fx* fx, B085Scratch* s);
static void fx_tr48_sparks_draw_b085(B085Work* w, B085Fx* fx, B085Scratch* s);

/* Start state: the three textures (5 when one is missing), the particles staggered over half a flight. */
static int fx_tr48_init_b085(B085Work* w, int cmd, B085Fx* fx)
{
    int ret;
    int i;
    int j;

    fx->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x16);
    fx->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x17);
    fx->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    if (fx->tex[0] != NULL && fx->tex[1] != NULL && fx->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->unk218[0] = 1.0f;
    w->unk218[1] = 1.0f;
    w->unk218[2] = 1.0f;
    fx->stage = 0;
    fx->w10 = 0;
    fx->frame = 0;
    for (i = 0; i < 64; i++) {
        fx->prog_b[i] = fx->prog_a[i] = (i * -0x8000) / 64;
        fx->state[i] = 0;
    }
    fx->f5a4 = 0.0f;
    fx->col[0] = 0x80;
    fx->col[1] = 0x80;
    fx->col[2] = 0x80;
    fx->col[3] = 0x80;
    fx->rate_a = 0x380;
    fx->rate_b = 0x330;
    fx->k5b0 = 0x152;
    fx->spin = 0x200;
    fx->r_a = 20.0f;
    fx->w_a = 8.0f;
    fx->r_b = 10.0f;
    fx->w_b = 10.0f;
    fx->k5c8 = 0.0f;
    fx->size = 5.0f;
    fx->size_w = 2.0f;
    fx->tex_w = 128.0f;
    fx->tex_h = 64.0f;
    fx->cell[0] = 0x20;
    fx->cell[1] = 0x20;
    fx->cell[2] = 0x20;
    fx->cell[3] = 0x20;
    for (j = 0; j < 64; j++) {
        fx->astate[j] = 0;
        for (i = 0; i < 10; i++) {
            fx->aprog[j][i] = 0;
        }
    }
    fx->acol[0] = 0x80;
    fx->acol[1] = 0x80;
    fx->acol[2] = 0x40;
    fx->acol[3] = 0x18;
    fx->arate = 0x400;
    fx->a136c = 0x152;
    fx->aspin = 0;
    fx->ar0 = 12.0f;
    fx->ar1 = 4.0f;
    fx->ar2 = 8.0f;
    fx->ar3 = 3.0f;
    for (j = 0; j < 64; j++) {
        fx->bstate[j] = 0;
        for (i = 0; i < 10; i++) {
            fx->bprog[j][i] = 0;
        }
    }
    fx->bstep = 0x800;
    fx->bcol[0] = 0x80;
    fx->bcol[1] = 0x80;
    fx->bcol[2] = 0x80;
    fx->bcol[3] = 0x80;
    fx->brate = 0x400;
    fx->b2110 = 0x152;
    fx->bspin = 0;
    fx->br0 = 24.0f;
    fx->br1 = 4.0f;
    fx->br2 = 1.0f;
    fx->br3 = 1.0f;
    fx->br4 = 1.0f;
    fx->btex_w = 128.0f;
    fx->btex_h = 64.0f;
    fx->bcell[0] = 0x60;
    fx->bcell[1] = 0;
    fx->bcell[2] = 0x20;
    fx->bcell[3] = 0x20;
    return ret;
}

/*
 * One frame: place and draw everything, then run the particles (a let-go particle that finishes its second counter
 * restarts at the source and, the first time, starts its two bursts at its position) and the bursts (a burst runs
 * until its last ring is over, then becomes ready again, or over for good once its particle is). When every burst of
 * both kinds is over the stage becomes 0x10000.
 */
static void fx_tr48_step_b085(B085Work* w, int cmd, B085Fx* fx)
{
    B085Scratch s;
    int i;
    int j;
    int k;
    int n;
    int fin;
    fin = 0;
    fx->src = w->a;
    fx_tr48_trail_place_b085(w, fx, &s);
    fx_tr48_rings_place_b085(w, fx, &s);
    fx_tr48_sparks_place_b085(w, fx, &s);
    fx_tr48_trail_draw_b085(w, fx, &s);
    fx_tr48_rings_draw_b085(w, fx, &s);
    fx_tr48_sparks_draw_b085(w, fx, &s);
    for (i = 0; i < 64; i++) {
        if (fx->state[i] == 0) {
            if (FX_STAGE_END <= fx->stage && fx->prog_a[i] < 0) {
                fx->prog_a[i] = 0x4000;
            } else {
                fx->prog_a[i] += fx->rate_a;
            }
            if (fx->prog_a[i] >= 0x4000) {
                fx->state[i] = 1;
                fx->prog_a[i] = 0x4000;
            }
        } else if (fx->state[i] == 2) {
            if (FX_STAGE_END <= fx->stage && fx->prog_b[i] < 0) {
                fx->prog_b[i] = 0x4000;
            } else {
                fx->prog_b[i] += fx->rate_b;
            }
            if (fx->prog_b[i] >= 0x4000) {
                if (fx->stage < FX_STAGE_END) {
                    fx->prog_b[i] -= 0x4000;
                    fx->prog_a[i] -= 0x4000;
                    fx->state[i] = 0;
                    fx->start[i] = fx->src;
                } else {
                    fx->prog_b[i] = 0x4000;
                    fx->state[i] = 3;
                    fx->astate[i] = 1;
                    fx->bstate[i] = 1;
                }
                if (fx->astate[i] == 0) {
                    fx->aorg[i] = s.pos[i];
                    fx->astate[i] = 1;
                }
                if (fx->bstate[i] == 0) {
                    fx->borg[i] = s.pos[i];
                    fx->bstate[i] = 1;
                }
            }
        }
    }
    n = 0;
    for (k = 0; k < 64; k++) {
        if (fx->astate[k] == 1) {
            w->running = 1;
            for (j = 0; j < 10; j++) {
                if (FX_STAGE_END <= fx->stage && fx->aprog[k][j] < 0) {
                    fx->aprog[k][j] = 0x4000;
                } else {
                    fx->aprog[k][j] += fx->arate;
                }
                if (fx->aprog[k][j] >= 0x4000) {
                    fx->aprog[k][j] = 0x4000;
                    if (j + 1 == 10) {
                        if (fx->state[k] == 3) {
                            fx->astate[k] = 2;
                        } else {
                            fx->astate[k] = 0;
                        }
                        for (i = 0; i < 10; i++) {
                            fx->aprog[k][i] = 0;
                        }
                    }
                }
            }
        }
        if (fx->astate[k] == 2) {
            n++;
        }
    }
    if (n >= 0x40) {
        fin = 1;
    }
    n = 0;
    for (j = 0; j < 64; j++) {
        if (fx->bstate[j] == 1) {
            for (k = 0; k < 10; k++) {
                if (FX_STAGE_END <= fx->stage && fx->bprog[j][k] < 0) {
                    fx->bprog[j][k] = 0x4000;
                } else {
                    fx->bprog[j][k] += fx->brate;
                }
                if (fx->bprog[j][k] >= 0x4000) {
                    fx->bprog[j][k] = 0x4000;
                    if (k + 1 == 10) {
                        if (fx->state[j] == 3) {
                            fx->bstate[j] = 2;
                        } else {
                            fx->bstate[j] = 0;
                        }
                        for (i = 0; i < 10; i++) {
                            fx->bprog[j][i] = 0;
                        }
                    }
                }
            }
        }
        if (fx->bstate[j] == 2) {
            n++;
        }
    }
    if (n == 0x40) {
        fin++;
    }
    fx->frame++;
    if (fin == 2) {
        fx->stage = FX_STAGE_DONE;
        w->running = 0;
    }
}

/*
 * Places the particles: particle i sits on the line from its start to the target (at its second counter's fraction)
 * plus a point on a sphere whose radius is the flight's sine times a wobbling radius, plus the second counter's sine
 * times another (after the flight: a linear blend of the two radii). Its alpha is the full colour alpha (a fade-out
 * value is computed and then overwritten, as in the original).
 */
static void fx_tr48_trail_place_b085(B085Work* w, B085Fx* fx, B085Scratch* s)
{
    Vec offset;
    Vec along;
    Vec to_end;
    int i;
    int travel;
    int progress;
    int tilt = 0x5863;
    int turn = 0x2356;
    int wob_angle = 0x5423;
    f32 radius;
    f32 pt_y;
    f32 pt_xz;

    for (i = 0; i < 64; i++) {
        progress = fx->prog_a[i];
        travel = fx->prog_b[i];
        if (progress <= 0) {
            progress = 0x4000;
            fx->start[i] = fx->src;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        if (travel <= 0) {
            travel = 0;
        } else if (travel > 0x4000) {
            travel = 0x4000;
        }
        PSVECSubtract(&w->b0, &fx->start[i], &to_end);
        along.x = (to_end.x * (f32)travel) / 16384.0f;
        along.y = (to_end.y * (f32)travel) / 16384.0f;
        along.z = (to_end.z * (f32)travel) / 16384.0f;
        if (progress < 0x4000) {
            radius = math_sin(progress) * (fx->r_a + (f32)fx_fabs(fx->w_a * math_sin(wob_angle))) + math_sin(travel) * (fx->r_b + (f32)fx_fabs(fx->w_b * math_sin(wob_angle)));
        } else {
            radius = ((f32)(0x4000 - travel) * (fx->r_a + (f32)fx_fabs(fx->w_a * math_sin(wob_angle)))) / 16384.0f
                + ((f32)travel * (fx->r_b + (f32)fx_fabs(fx->w_b * math_sin(wob_angle)))) / 16384.0f;
        }
        pt_y = radius * math_sin(tilt + 0x4000);
        pt_xz = radius * math_sin(tilt);
        offset.x = pt_xz * math_sin(turn);
        offset.y = pt_y;
        offset.z = pt_xz * math_sin(turn + 0x4000);
        PSVECAdd(&along, &offset, &s->pos[i]);
        PSVECAdd(&fx->start[i], &s->pos[i], &s->pos[i]);
        s->size[i] = fx->size + (f32)fx_fabs(fx->size_w * math_sin(wob_angle));
        if (travel < 0x2000) {
            s->alpha[i] = fx->col[3];
        } else {
            s->alpha[i] = (fx->col[3] * (0x4000 - travel)) / 8192;
        }
        s->alpha[i] = fx->col[3];
        wob_angle += 0x5853;
        tilt += 0x2358;
        turn += 0x5358;
    }
}

/*
 * Draws the particles that are still on their way (flight started, second counter below 0x4000) as turned squares,
 * alternating tex[0] (odd) and tex[1] (even), sorted by depth.
 */
static void fx_tr48_trail_draw_b085(B085Work* w, B085Fx* fx, B085Scratch* s)
{
    GfxOT* ot = gfx_get_ot();
    B085Quad q;
    FxPrim1 pt;
    Vec center;
    f32 depth;
    int i;
    int spin = fx->spin * fx->frame;

    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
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
    prim_set_blend_mode(&q.hdr, 0);
    prim_set_flag_bits(&q.hdr, 0x40000);
    pt.hdr.flags = GFX_PRIM_POINTS;
    pt.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    pt.hdr.count_m1 = 0;
    pt.hdr.tex_layers = 0;
    pt.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    pt.hdr.next = NULL;
    prim_set_mtx(&pt.hdr, 1);
    for (i = 0; i < 64; i++) {
        if (fx->prog_a[i] > 0 && fx->prog_b[i] < 0x4000) {
            int ang;
            f32 pt_size;
            f32 corner_dy;
            f32 corner_dx;
            u8 cr;
            u8 cg;
            u8 cb;
            u8 ca;

            if (i % 2 != 0) {
                prim_set_tex_keep_mode(&q.hdr, fx->tex[0], 0);
                q.uv0.u = 0.0f;
                q.uv0.v = 0.0f;
                q.uv1.u = 1.0f;
                q.uv1.v = 0.0f;
                q.uv2.u = 1.0f;
                q.uv2.v = 1.0f;
                q.uv3.u = 0.0f;
                q.uv3.v = 1.0f;
                prim_set_blend_mode(&q.hdr, 0);
            } else {
                prim_set_tex_keep_mode(&q.hdr, fx->tex[1], 0);
                q.uv0.u = 0.0f;
                q.uv0.v = 0.0f;
                q.uv1.u = 1.0f;
                q.uv1.v = 0.0f;
                q.uv2.u = 1.0f;
                q.uv2.v = 1.0f;
                q.uv3.u = 0.0f;
                q.uv3.v = 1.0f;
                prim_set_blend_mode(&q.hdr, 0);
            }
            ang = i * 0x1850 + (i % 3) * 0x850 + spin;
            cr = fx->col[0];
            cg = fx->col[1];
            cb = fx->col[2];
            ca = s->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->pos[i], w->view, &pt.pos, &depth);
            center = pt.pos;
            pt_size = s->size[i];
            corner_dx = pt_size * math_sin(ang - 0x2000);
            corner_dy = pt_size * math_sin(ang + 0x2000);
            q.p0 = center;
            q.p1 = center;
            q.p2 = center;
            q.p3 = center;
            q.p0.x += corner_dx;
            q.p0.y += corner_dy;
            q.p1.x -= corner_dy;
            q.p1.y += corner_dx;
            q.p2.x -= corner_dx;
            q.p2.y -= corner_dy;
            q.p3.x += corner_dy;
            q.p3.y -= corner_dx;
            gfx_submit(&q.hdr, ot, 4.0f * depth);
        }
    }
}

/* Places burst A: 10 rings per particle on spheres round the burst's origin (b084's fx_tr48_rings_place). */
static void fx_tr48_rings_place_b085(B085Work* w, B085Fx* fx, B085Scratch* s)
{
    int i;
    int j;
    int tilt = 0x5863;
    int turn = 0x2356;
    int wob_angle = 0x5423;

    for (i = 0; i < 64; i++) {
        for (j = 0; j < 10; j++) {
            int progress = fx->aprog[i][j];
            f32 radius;
            f32 pt_y;
            f32 pt_xz;

            if (progress > 0x4000) {
                progress = 0x4000;
            } else if (progress <= 0) {
                progress = 0;
            }
            radius = fx->ar0 * math_sin(progress);
            pt_y = radius * math_sin(tilt + 0x4000);
            pt_xz = radius * math_sin(tilt);
            s->asize[i][j] = math_sin(progress) * (fx->ar2 + (fx->ar1 + fx->ar3 * math_sin(wob_angle)));
            s->apos[i][j].x = pt_xz * math_sin(turn);
            s->apos[i][j].y = pt_y;
            s->apos[i][j].z = pt_xz * math_sin(turn + 0x4000);
            PSVECAdd(&fx->aorg[i], &s->apos[i][j], &s->apos[i][j]);
            if (progress < 0x2000) {
                s->aalpha[i][j] = fx->acol[3];
            } else {
                s->aalpha[i][j] = fx->acol[3] * (0x4000 - progress) / 0x2000;
            }
            wob_angle += 0x5853;
            tilt += 0x2358;
            turn += 0x5358;
        }
    }
}

/* Draws burst A as turned squares of tex[2] (b084's fx_tr48_rings_draw). */
static void fx_tr48_rings_draw_b085(B085Work* w, B085Fx* fx, B085Scratch* s)
{
    GfxOT* ot = gfx_get_ot();
    B085Quad q;
    FxPrim1 pt;
    Vec center;
    f32 depth;
    int i;
    int j;
    int spin = fx->aspin * fx->frame;

    pt.hdr.flags = GFX_PRIM_POINTS;
    pt.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    pt.hdr.count_m1 = 0;
    pt.hdr.tex_layers = 0;
    pt.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    pt.hdr.next = NULL;
    prim_set_mtx(&pt.hdr, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, fx->tex[2], 0);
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
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 10; j++) {
            if (fx->aprog[i][j] > 0 && fx->aprog[i][j] < 0x4000) {
                int ang;
                f32 size;
                f32 corner_dy;
                f32 corner_dx;
                u8 cr;
                u8 cg;
                u8 cb;
                u8 ca;

                ang = j * 0x1850 + (j % 3) * 0x850 + spin;
                cr = fx->acol[0];
                cg = fx->acol[1];
                cb = fx->acol[2];
                ca = s->aalpha[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&s->apos[i][j], w->view, &pt.pos, &depth);
                center = pt.pos;
                size = s->asize[i][j];
                corner_dx = size * math_sin(ang - 0x2000);
                corner_dy = size * math_sin(ang + 0x2000);
                q.p0 = center;
                q.p1 = center;
                q.p2 = center;
                q.p3 = center;
                q.p0.x += corner_dx;
                q.p0.y += corner_dy;
                q.p1.x -= corner_dy;
                q.p1.y += corner_dx;
                q.p2.x -= corner_dx;
                q.p2.y -= corner_dy;
                q.p3.x += corner_dy;
                q.p3.y -= corner_dx;
                gfx_submit(&q.hdr, ot, 4.0f * depth);
            }
        }
    }
}

/*
 * Places burst B: 10 two-point sparks per particle on spheres round the burst's origin, rising by br1 times the sine
 * of 1.5 times the progress; the second point bstep behind. The alpha is full up to 0x3000 and fades over the last
 * quarter (b084's fx_tr48_sparks_place with the rise).
 */
static void fx_tr48_sparks_place_b085(B085Work* w, B085Fx* fx, B085Scratch* s)
{
    int i;
    int j;
    int k;
    int progress;
    int lag_prog;
    s32 tilt = 0x5863;
    s32 turn = 0x2356;
    s32 wob_angle = 0x5423;

    for (i = 0; i < 64; i++) {
        for (j = 0; j < 10; j++) {
            progress = fx->bprog[i][j];
            if (progress > 0x4000) {
                progress = 0x4000;
            } else if (progress <= 0) {
                progress = 0;
            }
            lag_prog = progress;
            for (k = 0; k < 2; k++) {
                f32 radius;
                f32 pt_y;
                f32 pt_xz;

                radius = fx->br0 * math_sin(lag_prog);
                pt_y = radius * math_sin(tilt + 0x4000);
                pt_xz = radius * math_sin(tilt);
                s->bsize[i][j] = math_sin(lag_prog) * (fx->br3 + (fx->br2 + fx->br4 * math_sin(wob_angle)));
                s->bpos[i][j][k].x = pt_xz * math_sin(turn);
                s->bpos[i][j][k].y = pt_y + fx->br1 * math_sin((s32)(1.5f * (f32)lag_prog));
                s->bpos[i][j][k].z = pt_xz * math_sin(turn + 0x4000);
                PSVECAdd(&fx->borg[i], &s->bpos[i][j][k], &s->bpos[i][j][k]);
                if (progress < 0x3000) {
                    s->balpha[i][j] = fx->bcol[3];
                } else {
                    s->balpha[i][j] = fx->bcol[3] * (0x4000 - progress) / 0x1000;
                }
                lag_prog -= fx->bstep;
            }
            wob_angle += 0x5853;
            tilt += 0x2358;
            turn += 0x5358;
        }
    }
}

/*
 * Draws burst B as turned squares at each spark's first point, alternating tex[0] (odd) and tex[1] (even) per spark;
 * a line prim is set up but never submitted (b084 draws the spark segments with it).
 */
static void fx_tr48_sparks_draw_b085(B085Work* w, B085Fx* fx, B085Scratch* s)
{
    GfxOT* ot = gfx_get_ot();
    FxPrim1 pt;
    B085Quad q;
    B085Line line;
    Vec center;
    f32 depth;
    int i;
    int j;
    int spin = fx->bspin * fx->frame;

    pt.hdr.flags = GFX_PRIM_POINTS;
    pt.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    pt.hdr.count_m1 = 0;
    pt.hdr.tex_layers = 0;
    pt.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    pt.hdr.next = NULL;
    prim_set_mtx(&pt.hdr, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    line.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_LINE_STRIP;
    line.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X2;
    line.hdr.count_m1 = 1;
    line.hdr.tex_layers = 0;
    line.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X2;
    line.hdr.next = NULL;
    prim_set_mtx(&line.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, fx->tex[0], 0);
    q.uv0.u = 0.0f;
    q.uv0.v = 0.0f;
    q.uv1.u = 1.0f;
    q.uv1.v = 0.0f;
    q.uv2.u = 1.0f;
    q.uv2.v = 1.0f;
    q.uv3.u = 0.0f;
    q.uv3.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 0);
    prim_set_blend_mode(&line.hdr, 0);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_blend_mode(&line.hdr, 0);
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 10; j++) {
            if (j % 2 != 0) {
                prim_set_tex_keep_mode(&q.hdr, fx->tex[0], 0);
                q.uv0.u = 0.0f;
                q.uv0.v = 0.0f;
                q.uv1.u = 1.0f;
                q.uv1.v = 0.0f;
                q.uv2.u = 1.0f;
                q.uv2.v = 1.0f;
                q.uv3.u = 0.0f;
                q.uv3.v = 1.0f;
                prim_set_blend_mode(&q.hdr, 0);
            } else {
                prim_set_tex_keep_mode(&q.hdr, fx->tex[1], 0);
                q.uv0.u = 0.0f;
                q.uv0.v = 0.0f;
                q.uv1.u = 1.0f;
                q.uv1.v = 0.0f;
                q.uv2.u = 1.0f;
                q.uv2.v = 1.0f;
                q.uv3.u = 0.0f;
                q.uv3.v = 1.0f;
                prim_set_blend_mode(&q.hdr, 0);
            }
            if (fx->bprog[i][j] > 0 && fx->bprog[i][j] < 0x4000) {
                int ang;
                f32 size;
                f32 corner_dy;
                f32 corner_dx;
                u8 cr;
                u8 cg;
                u8 cb;
                u8 ca;

                ang = j * 0x1850 + (j % 3) * 0x850 + spin;
                cr = fx->bcol[0];
                cg = fx->bcol[1];
                cb = fx->bcol[2];
                ca = s->balpha[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&s->bpos[i][j][0], w->view, &pt.pos, &depth);
                center = pt.pos;
                size = s->bsize[i][j];
                corner_dx = size * math_sin(ang - 0x2000);
                corner_dy = size * math_sin(ang + 0x2000);
                q.p0 = center;
                q.p1 = center;
                q.p2 = center;
                q.p3 = center;
                q.p0.x += corner_dx;
                q.p0.y += corner_dy;
                q.p1.x -= corner_dy;
                q.p1.y += corner_dx;
                q.p2.x -= corner_dx;
                q.p2.y -= corner_dy;
                q.p3.x += corner_dy;
                q.p3.y -= corner_dx;
                gfx_submit(&q.hdr, ot, 4.0f * depth);
            }
        }
    }
}

/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */

/*
 * The step runs from frame 0x2A; at frame 0x64 every arrived particle is let go, the fade-out starts at frame 0xA5.
 */
int _unresolved(B085Work* w, int cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    B085Fx* part = &w->fx;
    s32 tgt_model;
    s32 src_model;
    int i;
    int ret;
    Vec dir;

    if (cmd >= 0) {
        fx_tr48_init_b085(w, cmd, part);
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
        fx_set_target_joints(1, 1);
        return 0;
    }
    w->running = 0;
    cam_copy_view_mtx(w->view);
    cam_get_billboard_mtx(w->facing);
    tgt_model = effect_get_arg_c();
    src_model = effect_get_arg_b();
    battle_model_attach_pos(tgt_model, 0, &w->a);
    battle_model_attach_pos(src_model, 0, &w->b);
    PSVECSubtract(&w->b, &w->a, &w->d);
    if (w->frame == 0) {
        w->a0 = w->a;
        w->b0 = w->b;
        w->d0 = w->d;
    }
    dir = w->d;
    w->e.x = dir.x * w->spread / 65536.0f;
    w->e.y = dir.y * w->spread / 65536.0f;
    w->e.z = dir.z * w->spread / 65536.0f;
    if (w->frame >= 0x2A && part->stage < FX_STAGE_DONE) {
        fx_tr48_step_b085(w, cmd, part);
    }
    if (w->frame >= 0x64) {
        for (i = 0; i < 64; i++) {
            if (part->state[i] == 1) {
                part->state[i] = 2;
            }
        }
    }
    if (w->frame >= 0xA5 && part->stage < FX_STAGE_END) {
        part->stage = FX_STAGE_END;
    }
    if (part->stage == FX_STAGE_DONE) {
        w->finished = 0x10000;
    }
    w->frame = w->frame + 1;
    w->frame = w->frame % 0x1000000;
    if (w->frame >= 0x12C) {
        return EFFECT_RESULT_DONE;
    }
    if (w->running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (w->finished != 0x10000) {
        ret = 0;
    }
    return ret;
}
