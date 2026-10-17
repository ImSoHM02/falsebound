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
/* @text 0x1D68 */
/* Views of b017's work area and scratch for its line, band and ring placers (only the members each one uses). */
typedef struct B017LPlaceWork {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ u8 pad20[0x34 - 0x20];
    /* 0x034 */ f32 sag;
    /* 0x038 */ s32 prog_l;
} B017LPlaceWork;

typedef struct B017LPlaceScratch {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ Vec dir;
    /* 0x024 */ u8 pad24[0x34 - 0x24];
    /* 0x034 */ Vec line[17];
    /* 0x100 */ s32 live_l[17];
} B017LPlaceScratch;

/*
 * Places the 17 points of the line from the centre towards the target (proposed name fx_b017_line_place): point j
 * lags 0x400 behind the one before it; the line sags by sag * sin(2 t). A point whose progress is below 0 is marked
 * not to be drawn.
 */
static void fn_67_1D68(void* unused, B017LPlaceWork* w, B017LPlaceScratch* s)
{
    s32 j;
    s32 t0;
    s32 t;
    f32 h;

    t0 = w->prog_l;
    for (j = 0; j <= 16; j++) {
        t = t0;
        if (t0 > 0x4000) {
            t = 0x4000;
        } else if (t0 < 0) {
            t = 0;
            s->live_l[j] = 0;
        }
        h = w->sag * fn_800A99F4(t * 2);
        s->line[j].x = (s->dir.x * (f32)t) / 16384.0f;
        s->line[j].y = (s->dir.y * (f32)t) / 16384.0f - h;
        s->line[j].z = (s->dir.z * (f32)t) / 16384.0f;
        PSVECAdd(&w->center, &s->line[j], &s->line[j]);
        t0 -= 0x400;
    }
}

/* @text 0x1EA8 fn_67_1EA8 (size 0x41C) */
/* @text 0x22C4 */
typedef struct B017BPlaceWork {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x60 - 0x24];
    /* 0x060 */ Vec org[2];
    /* 0x078 */ f32 ra[2];
    /* 0x080 */ f32 rb[2];
    /* 0x088 */ u8 pad88[0x9C - 0x88];
    /* 0x09C */ s32 ph;
    /* 0x0A0 */ f32 amp;
} B017BPlaceWork;

typedef struct B017BPlaceScratch {
    /* 0x000 */ u8 pad0[0x34];
    /* 0x034 */ Vec line[17];
    /* 0x100 */ u8 pad100[0x5E8 - 0x100];
    /* 0x5E8 */ f32 sin_b[2][2][25];
    /* 0x778 */ f32 cos_b[2][2][25];
} B017BPlaceScratch;

/*
 * Places the two bands of b017 (proposed name fx_b017_band_place): band 0 at the far end of the line, band 1 at its
 * start, each with two circles of 25 points (radius ra/rb, times amp and turned by ph on odd frames).
 */
static void fn_67_22C4(void* unused, B017BPlaceWork* w, B017BPlaceScratch* s)
{
    s32 off;
    s32 i;
    s32 j;
    s32 k;
    s32 a;
    f32 amp;
    f32 r;

    amp = 1.0f;
    off = 0;
    if (w->frame % 2 != 0) {
        off = w->ph;
        amp = w->amp;
    }
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            w->org[i] = s->line[16];
        } else {
            w->org[i] = s->line[0];
        }
        for (j = 0; j < 2; j++) {
            if (j == 0) {
                r = w->ra[i] * amp;
            } else {
                r = w->rb[i] * amp;
            }
            for (k = 0; k <= 24; k++) {
                a = off + (k * 0x10000) / 24;
                s->sin_b[i][j][k] = r * fn_800A99F4(a);
                s->cos_b[i][j][k] = r * fn_800A99F4(a + 0x4000);
            }
        }
    }
}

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
    /* 0x034 */ Vec line0;            /* first and last point of the line (fn_67_1D68) */
    /* 0x040 */ u8 pad40[0xF4 - 0x40];
    /* 0x0F4 */ Vec line16;
    /* 0x100 */ u8 pad100[0x144 - 0x100];
    /* 0x144 */ Vec org_w[2];
    /* 0x15C */ Vec helix_w[2][48];
    /* 0x5DC */ s32 live_w[2];
    /* 0x5E4 */ u8 alpha_w[2];
} B017WPlaceScratch;

/*
 * Places the two helices of b017 (proposed name fx_rite_w_place_b017): 48 points each, round the far end of the line
 * (helix 0) or its start (helix 1); the second angle turns at a quarter of the spin.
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
            s->org_w[i] = s->line16;
        } else {
            s->org_w[i] = s->line0;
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
/* @text 0x470C */
typedef struct B017R1Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ u8 pad20[0x58 - 0x20];
    /* 0x058 */ s32 prog[5];
    /* 0x06C */ u8 pad6c[0x70 - 0x6C];
    /* 0x070 */ f32 kr;
    /* 0x074 */ f32 kh;
    /* 0x078 */ u8 pad78[0x87 - 0x78];
    /* 0x087 */ u8 a0;
    /* 0x088 */ u8 pad88[0x8B - 0x88];
    /* 0x08B */ u8 a1;
} B017R1Work;

typedef struct B017R1Scratch {
    /* 0x0000 */ u8 pad0[0xD8C];
    /* 0x0D8C */ Vec ring[5][2][9];
    /* 0x11C4 */ u8 alpha[5][2];
} B017R1Scratch;

/*
 * Places five ring pairs round the centre (proposed name fx_b017_rings_a_place): ring i has a flat circle of
 * radius kr * t and a raised one of 1.2 times that radius at the height kh * t (t its progress); each circle is a
 * half turn of 9 points. The two alphas fade over the second half of the progress.
 */
static void fn_67_470C(void* unused, B017R1Work* w, B017R1Scratch* s)
{
    s32 i;
    s32 j;
    s32 k;
    s32 t;
    s32 a;
    s32 d;
    f32 r0;
    f32 r1;
    f32 h;
    f32 r;
    f32 y;

    for (i = 0; i < 5; i++) {
        t = w->prog[i];
        if (t > 0x4000) {
            t = 0x4000;
        }
        if (t < 0) {
            t = 0;
        }
        r0 = (w->kr * (f32)t) / 16384.0f;
        r1 = 1.2f * r0;
        h = (w->kh * (f32)t) / 16384.0f;
        for (j = 0; j < 2; j++) {
            if (j == 0) {
                r = r0;
                y = 0.0f;
            } else {
                y = h;
                r = r1;
            }
            for (k = 0; k <= 8; k++) {
                a = (k * 0x8000) / 8;
                s->ring[i][j][k].x = r * fn_800A99F4(a);
                s->ring[i][j][k].y = y;
                s->ring[i][j][k].z = r * fn_800A99F4(a + 0x4000);
                PSVECAdd(&w->center, &s->ring[i][j][k], &s->ring[i][j][k]);
            }
        }
        if (t < 0x2000) {
            s->alpha[i][0] = w->a0;
            s->alpha[i][1] = w->a1;
        } else {
            d = 0x4000 - t;
            s->alpha[i][0] = (w->a0 * d) / 8192;
            s->alpha[i][1] = (w->a1 * d) / 8192;
        }
    }
}

/* @text 0x4934 fn_67_4934 (size 0x5C8) */
/* @text 0x4EFC */
typedef struct B017R2Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ u8 pad20[0x8C - 0x20];
    /* 0x08C */ s32 prog[5];
    /* 0x0A0 */ u8 pada0[0xA4 - 0xA0];
    /* 0x0A4 */ f32 kr;
    /* 0x0A8 */ u8 pada8[0xBB - 0xA8];
    /* 0x0BB */ u8 a0;
    /* 0x0BC */ u8 padbc[0xBF - 0xBC];
    /* 0x0BF */ u8 a1;
} B017R2Work;

typedef struct B017R2Scratch {
    /* 0x0000 */ u8 pad0[0x11D0];
    /* 0x11D0 */ Vec ring[5][3][17];
    /* 0x1DC4 */ u8 alpha[5][2];
} B017R2Scratch;

/*
 * Places five flat ring triples round the centre (proposed name fx_b017_rings_b_place): circles of 0.6, 1 and 1.4
 * times kr * t (17 points each, t the ring's progress); the two alphas fade over the second half of the progress.
 */
static void fn_67_4EFC(void* unused, B017R2Work* w, B017R2Scratch* s)
{
    s32 i;
    s32 j;
    s32 k;
    s32 t;
    s32 a;
    s32 d;
    f32 r;
    f32 r0;
    f32 r2;
    f32 rr;

    for (i = 0; i < 5; i++) {
        t = w->prog[i];
        if (t > 0x4000) {
            t = 0x4000;
        }
        if (t < 0) {
            t = 0;
        }
        r = (w->kr * (f32)t) / 16384.0f;
        r0 = 0.6f * r;
        r2 = 1.4f * r;
        for (j = 0; j <= 2; j++) {
            if (j == 0) {
                rr = r0;
            } else if (j == 1) {
                rr = r;
            } else {
                rr = r2;
            }
            for (k = 0; k <= 16; k++) {
                a = (k * 0x10000) / 16;
                s->ring[i][j][k].x = rr * fn_800A99F4(a);
                s->ring[i][j][k].y = 0.0f;
                s->ring[i][j][k].z = rr * fn_800A99F4(a + 0x4000);
                PSVECAdd(&w->center, &s->ring[i][j][k], &s->ring[i][j][k]);
            }
        }
        if (t < 0x2000) {
            s->alpha[i][0] = w->a0;
            s->alpha[i][1] = w->a1;
        } else {
            d = 0x4000 - t;
            s->alpha[i][0] = (w->a0 * d) / 8192;
            s->alpha[i][1] = (w->a1 * d) / 8192;
        }
    }
}
/* @text 0x5130 fn_67_5130 (size 0x4BC) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x418) */
