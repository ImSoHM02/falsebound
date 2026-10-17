/*
 * Effect module b017. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x448 fn_67_448 (size 0x1FC) */

#define FXTI_NAME fn_67_448
#define FXTI_SPREAD 0x4B00
#define FXTI_BASE 0x400
#define FXTI_SPEED 0x14
#define FXTI_RADIUS 32.0f
#define FXTI_WIDTH 0.8f
#define FXTI_K32C 0.3f
#define FXTI_STEP 0xB00
#define FXTI_COL_A0 0xFF
#define FXTI_COL_A1 0x80
#define FXTI_COL_A2 0x40
#define FXTI_COL_B0 0x80
#define FXTI_COL_B1 0x20
#define FXTI_COL_B2 0x10
#include "effect/lib/trail/fx_trail_init.inc"

/* @text 0x644 fn_67_644 (size 0x324) */
/* @text 0x968 fn_67_968 (size 0x234) */
#include "effect/lib/line/fx_line_quads.inc" /* @text 0xB9C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xFA0 */
/* @text 0x1200 fn_67_1200 (size 0xB68) */
/* @text 0x1D68 fn_67_1D68 (size 0x140) */
/* @text 0x1EA8 fn_67_1EA8 (size 0x41C) */
/* @text 0x22C4 fn_67_22C4 (size 0x170) */
#include "effect/lib/rite/fx_rite_b_draw_r1.inc" /* @text 0x2434 */
/* @text 0x283C */
/* fx_rite_w_place for b017 (views of the module's work area and scratch, only the members it uses). */
typedef struct B017WPlaceWork {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0xB0 - 0x24];
    /* 0x0B0 */ s32 prog_w[2];
    /* 0x0B8 */ u8 padb8[0xC0 - 0xB8];
    /* 0x0C0 */ s32 spin_w;
    /* 0x0C4 */ u8 padc4[0xD0 - 0xC4];
    /* 0x0D0 */ f32 rad_w[2];
    /* 0x0D8 */ u8 padd8[0x100 - 0xD8];
    /* 0x100 */ u8 amax_w;
} B017WPlaceWork;

typedef struct B017WPlaceScratch {
    /* 0x000 */ u8 pad0[0x34];
    /* 0x034 */ Vec dst;
    /* 0x040 */ u8 pad40[0xF4 - 0x40];
    /* 0x0F4 */ Vec src;
    /* 0x100 */ u8 pad100[0x144 - 0x100];
    /* 0x144 */ Vec org_w[2];
    /* 0x15C */ Vec helix_w[2][48];
    /* 0x5DC */ s32 live_w[2];
    /* 0x5E4 */ u8 alpha_w[2];
} B017WPlaceScratch;

/*
 * Places the two helices of b017 (proposed name fx_rite_w_place_b017): 48 points each, round the source (helix 0)
 * or the target (helix 1); the second angle turns at a quarter of the spin.
 */
static void fn_67_283C(void* unused, B017WPlaceWork* w, B017WPlaceScratch* s)
{
    s32 a1;
    s32 a2;
    s32 i;
    s32 k;
    s32 p;
    f32 rr;
    f32 f;
    f32 x;
    f32 y;

    a2 = (w->spin_w / 4) * w->frame + 0x407BC;
    a1 = w->spin_w * w->frame + 0x2B8A3;
    for (i = 0; i < 2; i++) {
        if (w->frame % 2 != 0) {
            rr = w->rad_w[i];
        } else {
            rr = 1.05f * w->rad_w[i];
        }
        p = w->prog_w[i];
        if (p < 0) {
            p = 0;
            s->live_w[i] = 0;
        } else {
            s->live_w[i] = 1;
        }
        if (i == 0) {
            s->org_w[i] = s->src;
        } else {
            s->org_w[i] = s->dst;
        }
        f = (rr * (f32)p) / 16384.0f;
        for (k = 0; k < 48; k++) {
            y = f * fn_800A99F4(a1);
            x = f * fn_800A99F4(a1 + 0x4000);
            s->helix_w[i][k].x = x * fn_800A99F4(a2);
            s->helix_w[i][k].y = y;
            s->helix_w[i][k].z = x * fn_800A99F4(a2 + 0x4000);
            PSVECAdd(&s->org_w[i], &s->helix_w[i][k], &s->helix_w[i][k]);
            a1 += 0x6385;
            a2 += 0x9364;
        }
        s->alpha_w[i] = w->amax_w;
    }
}
#include "effect/lib/rite/fx_rite_w_draw_r1.inc" /* @text 0x2A6C */
#include "effect/lib/ring/fx_halo33_place_r1.inc" /* @text 0x2DD0 */
#include "effect/lib/ring/fx_halo33_draw_n4.inc" /* @text 0x2F94 */
/* @text 0x3298 */
/*
 * The two-point trails of b017 (bodies local to the module): fx_trails_step with one lag step (each trail has two
 * points, so a trail ends at 0x4000 plus one step). B017TrailScratch is the scratch of the two-point place
 * (fx_trails_place_r1's view) and draw.
 */
typedef struct B017TrailScratch {
    /* 0x0000 */ Vec pos[128][2];
    /* 0x0C00 */ u8 padc00[0x1000 - 0xC00];
    /* 0x1000 */ s32 live[128][2];
    /* 0x1400 */ u8 alpha[128][2];
} B017TrailScratch;

struct FxTrailScratch_fxtrailsplacer1;
static void fx_trails_place_r1(FxTrailHost* host, FxTrailWork* w, struct FxTrailScratch_fxtrailsplacer1* s);
static void fn_67_35E8(FxTrailHost* host, FxTrailWork* w, B017TrailScratch* sc);

/* One frame of the two-point trails (proposed name fx_trails2p_step). */
static void fn_67_3298(FxTrailHost* host, s32 unused, FxTrailWork* w)
{
    B017TrailScratch sc;
    s32 end;
    s32 done;
    s32 i;
    s32 t;

    done = 0;
    end = w->step + 0x4000;
    w->center = host->pos;
    fx_trails_place_r1(host, w, (struct FxTrailScratch_fxtrailsplacer1*)&sc);
    fn_67_35E8(host, w, &sc);
    for (i = 0; i < 128; i++) {
        w->prog[i] = (w->tick * w->speed + w->prog[i]) + w->base;
        t = w->prog[i];
        if (end < t) {
            if (w->mode == 0xFFFF) {
                w->prog[i] = end;
                done++;
                w->laps[i]++;
            } else {
                w->prog[i] = t - end;
                w->laps[i]++;
            }
        }
    }
    if (done == 128) {
        w->mode = 0x10000;
    }
    w->tick++;
}

#include "effect/lib/trail/fx_trails_place_r1.inc" /* @text 0x342C */
/* @text 0x35E8 */
/*
 * Draws the two-point trails (proposed name fx_trails2p_draw): fx_trails_draw with one ribbon quad per trail
 * (texture v from 0 to 1), from colour A with the first point's alpha to colour B with the second's.
 */
static void fn_67_35E8(FxTrailHost* host, FxTrailWork* w, B017TrailScratch* sc)
{
    GfxOT* ot;
    struct {
        GfxPrim hdr;
        FxVtx v[4];
        u8 pad[8];
    } q;
    FxVec4 c;
    FxVec4 prev;
    Vec vp;
    GfxPrim p0;
    Vec bcopy;
    Vec acopy;
    Vec pa;
    Vec pb;
    Vec ab;
    Vec v2;
    Vec v1;
    Vec s2;
    Vec s1;
    Vec db;
    Vec da;
    Vec eye;
    f32 zd[2];
    s32 e;
    s32 k;
    s32* lv0;
    u8* al0;
    Vec* ps0;
    s32* lvp;
    u8* alp;
    Vec* psp;
    f32 ta;
    f32 tb;
    f32 width;
    u8 r0, g0, b0, a0, r1, g1, b1, a1;

    ot = fn_800A1998();
    p0.flags = 0;
    p0.tag = 0x28;
    p0.count_m1 = 0;
    p0.tex_layers = 0;
    p0.vtx_prog = 0x9B;
    p0.next = NULL;
    fn_8009FAD4(&p0, 1);
    q.hdr.flags = 0x886;
    q.hdr.tag = 0x78;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.hdr.next = NULL;
    fn_8009F914(&q.hdr, w->tex, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    fn_8009FA6C(&q.hdr, 1);
    fn_8009FB34(&q.hdr, 0x40000);
    lv0 = &sc->live[0][0];
    al0 = &sc->alpha[0][0];
    ps0 = &sc->pos[0][0];
    for (e = 0; e < 128; e++, lv0 += 2, al0 += 2, ps0 += 2) {
        lvp = lv0;
        alp = al0;
        psp = ps0;
        for (k = 0; k < 1; k++, lvp++, alp++, psp++) {
            if (lvp[1] == 0) {
                continue;
            }
            ta = 1.0f * (f32)k;
            tb = ta + 1.0f;
            q.v[0].uv.u = 0.0f;
            q.v[0].uv.v = ta;
            q.v[1].uv.u = 1.0f;
            q.v[1].uv.v = ta;
            q.v[2].uv.u = 1.0f;
            q.v[2].uv.v = tb;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = tb;
            r0 = w->col_a[0];
            g0 = w->col_a[1];
            b0 = w->col_a[2];
            a0 = alp[0];
            r1 = w->col_b[0];
            g1 = w->col_b[1];
            b1 = w->col_b[2];
            a1 = alp[1];
            q.v[0].color.r = r0;
            q.v[0].color.g = g0;
            q.v[0].color.b = b0;
            q.v[0].color.a = a0;
            q.v[1].color.r = r0;
            q.v[1].color.g = g0;
            q.v[1].color.b = b0;
            q.v[1].color.a = a0;
            q.v[2].color.r = r1;
            q.v[2].color.g = g1;
            q.v[2].color.b = b1;
            q.v[2].color.a = a1;
            q.v[3].color.r = r1;
            q.v[3].color.g = g1;
            q.v[3].color.b = b1;
            q.v[3].color.a = a1;
            fn_800A2768(psp, host->view, &vp, &zd[0]);
            acopy = psp[0];
            fn_800A2768(&ps0[k + 1], host->view, &vp, &zd[1]);
            bcopy = psp[1];
            width = w->width;
            prev = c;
            pb = bcopy;
            pa = acopy;
            fn_800943E8(-1, &eye);
            PSVECSubtract(&pa, &eye, &da);
            PSVECSubtract(&pb, &eye, &db);
            PSVECSubtract(&pa, &pb, &ab);
            PSVECCrossProduct(&da, &ab, &s1);
            PSVECNormalize(&s1, &s1);
            PSVECCrossProduct(&db, &ab, &s2);
            PSVECNormalize(&s2, &s2);
            PSVECScale(&s1, &v1, width);
            PSVECScale(&s2, &v2, width);
            PSVECAdd(&pa, &v1, &c.v[0]);
            PSVECSubtract(&pa, &v1, &c.v[1]);
            PSVECSubtract(&pb, &v2, &c.v[2]);
            PSVECAdd(&pb, &v2, &c.v[3]);
            if (zd[1] > zd[0]) {
                zd[0] = zd[1];
            }
            if (k == 0) {
                q.v[0].pos = c.v[0];
                q.v[1].pos = c.v[1];
                q.v[2].pos = c.v[2];
                q.v[3].pos = c.v[3];
            } else if (lvp[-1] == 0) {
                q.v[0].pos = c.v[0];
                q.v[1].pos = c.v[1];
                q.v[2].pos = c.v[2];
                q.v[3].pos = c.v[3];
            } else {
                q.v[0].pos = prev.v[3];
                q.v[1].pos = prev.v[2];
                q.v[2].pos = c.v[2];
                q.v[3].pos = c.v[3];
            }
            fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * zd[0]));
        }
    }
}
/* @text 0x3B5C fn_67_3B5C (size 0x458) */
/* @text 0x3FB4 fn_67_3FB4 (size 0x1C0) */
/* @text 0x4174 fn_67_4174 (size 0x598) */
/* @text 0x470C fn_67_470C (size 0x228) */
/* @text 0x4934 fn_67_4934 (size 0x5C8) */
/* @text 0x4EFC fn_67_4EFC (size 0x234) */
/* @text 0x5130 fn_67_5130 (size 0x4BC) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x418) */
