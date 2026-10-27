/*
 * Effect module b017. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

/*
 * b017's two work areas (after the controller at +0x30C): B017Fx (0x13C) drives the guide line, the two bands, the
 * two helices and the halo of the first part (fn_67_644 / fn_67_1200); B017Fx2 (0xC0, at +0x448) the dome and the
 * two ring sets of the second part (fn_67_968 / fn_67_3B5C). The trail work area follows at +0x508.
 */
typedef struct B017Fx {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ GameTexBuf* tex2;
    /* 0x00C */ u8 padc[0x14 - 0xC];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ s32 stage;          /* 0xFFFF: closing, 0x10000: done */
    /* 0x028 */ s32 autop;
    /* 0x02C */ f32 size;
    /* 0x030 */ s32 fade;
    /* 0x034 */ f32 sag;            /* sag of the guide line */
    /* 0x038 */ s32 prog_l;         /* progress of the guide line */
    /* 0x03C */ s32 rate_l;
    /* 0x040 */ f32 wlmax;
    /* 0x044 */ f32 wl;             /* width of the guide line */
    /* 0x048 */ f32 kl;             /* outer band factor */
    /* 0x04C */ s16 s4c[6];
    /* 0x058 */ u8 cl1[4];
    /* 0x05C */ u8 cl2[4];
    /* 0x060 */ Vec org[2];
    /* 0x078 */ f32 ra[2];
    /* 0x080 */ f32 rb[2];
    /* 0x088 */ f32 ra_max;
    /* 0x08C */ f32 rb_max;
    /* 0x090 */ u8 cb1[4];
    /* 0x094 */ u8 cb1_max;
    /* 0x095 */ u8 cb2[4];
    /* 0x099 */ u8 cb2_max;
    /* 0x09A */ u8 pad9a[2];
    /* 0x09C */ s32 ph;
    /* 0x0A0 */ f32 amp;
    /* 0x0A4 */ s32 prog_b;
    /* 0x0A8 */ s32 wa8;
    /* 0x0AC */ s32 rate_b;
    /* 0x0B0 */ s32 prog_w[2];
    /* 0x0B8 */ s32 rate_w;
    /* 0x0BC */ s16 done_w[2];
    /* 0x0C0 */ s32 spin_w;
    /* 0x0C4 */ f32 rmax_w;
    /* 0x0C8 */ f32 wamax_w;
    /* 0x0CC */ f32 wbmax_w;
    /* 0x0D0 */ f32 rad_w[2];
    /* 0x0D8 */ f32 wa_w[2];
    /* 0x0E0 */ f32 wb_w[2];
    /* 0x0E8 */ s16 se8[6];
    /* 0x0F4 */ u8 cw[6][2];
    /* 0x100 */ u8 amax_w;
    /* 0x101 */ u8 amax_w_max;
    /* 0x102 */ u8 pad102[2];
    /* 0x104 */ f32 ka;             /* halo radii (fx_halo33_place_r1) */
    /* 0x108 */ f32 kb;
    /* 0x10C */ u8 c1[3];
    /* 0x10F */ u8 c2[3];
    /* 0x112 */ u8 amax;
    /* 0x113 */ u8 pad113;
    /* 0x114 */ s32 ph_h;
    /* 0x118 */ s32 prog_h;         /* halo progress */
    /* 0x11C */ s32 rate_h;
    /* 0x120 */ s32 light_lv;
    /* 0x124 */ s32 light_slot;
    /* 0x128 */ s32 light_flags;
    /* 0x12C */ u8 lr;
    /* 0x12D */ u8 lg;
    /* 0x12E */ u8 lb;
    /* 0x12F */ u8 pad12f;
    /* 0x130 */ Vec light_pos;
} B017Fx;

/* The scratch of fn_67_1200 (the placers and draws see it through their own views). */
typedef struct B017Sc {
    /* 0x000 */ Vec src;
    /* 0x00C */ Vec dst;            /* the target, its height at most 16 */
    /* 0x018 */ Vec dir;
    /* 0x024 */ f32 k24;
    /* 0x028 */ u8 pad28[0x34 - 0x28];
    /* 0x034 */ Vec line[17];       /* guide line (fn_67_1D68), moved to view space by fn_67_1EA8 */
    /* 0x100 */ s32 live_l[17];
    /* 0x144 */ u8 pad144[0xB28 - 0x144];
} B017Sc;

/* One textured band's scroll and colours (three of them in B017Fx2). */
typedef struct B017Band {
    /* 0x00 */ s16 su;              /* texture scroll per frame */
    /* 0x02 */ s16 sv;
    /* 0x04 */ s16 tw;              /* texture size */
    /* 0x06 */ s16 th;
    /* 0x08 */ s16 du;              /* step per quad */
    /* 0x0A */ s16 dv;
} B017Band;

typedef struct B017Fx2 {
    /* 0x00 */ GameTexBuf* tex0;
    /* 0x04 */ GameTexBuf* tex;
    /* 0x08 */ GameTexBuf* tex2;
    /* 0x0C */ u8 padc[0x14 - 0xC];
    /* 0x14 */ Vec center;
    /* 0x20 */ s32 frame;
    /* 0x24 */ s32 stage;           /* 0xFFFF: closing, 0x10000: done */
    /* 0x28 */ s32 w28;
    /* 0x2C */ s32 w2c;
    /* 0x30 */ s32 prog;            /* dome progress */
    /* 0x34 */ s32 rate;
    /* 0x38 */ f32 rmax;            /* dome radius */
    /* 0x3C */ f32 hmax;            /* dome height */
    /* 0x40 */ B017Band bd;
    /* 0x4C */ s16 ou;              /* scroll offset of the second (mirrored) pass */
    /* 0x4E */ s16 ov;
    /* 0x50 */ u8 c1[4];
    /* 0x54 */ u8 c2[4];
    /* 0x58 */ s32 prog_a[5];       /* ring pairs (fn_67_470C) */
    /* 0x6C */ s32 rate_a;
    /* 0x70 */ f32 kr_a;
    /* 0x74 */ f32 kh_a;
    /* 0x78 */ B017Band ba;
    /* 0x84 */ u8 c1_a[4];
    /* 0x88 */ u8 c2_a[4];
    /* 0x8C */ s32 prog_b[5];       /* ring triples (fn_67_4EFC) */
    /* 0xA0 */ s32 rate_b;
    /* 0xA4 */ f32 kr_b;
    /* 0xA8 */ f32 kh_b;
    /* 0xAC */ B017Band bb;
    /* 0xB8 */ u8 c1_b[4];
    /* 0xBC */ u8 c2_b[4];
} B017Fx2;

/* The scratch of fn_67_3B5C. */
typedef struct B017Sc2 {
    /* 0x0000 */ Vec dome[17][17];
    /* 0x0D8C */ Vec ring_a[5][2][9];
    /* 0x11C4 */ u8 alpha_a[5][2];
    /* 0x11CE */ u8 pad11ce[2];
    /* 0x11D0 */ Vec ring_b[5][3][17];
    /* 0x1DC4 */ u8 alpha_b[5][2];
    /* 0x1DCE */ u8 pad1dce[0x1DD8 - 0x1DCE];
} B017Sc2;

typedef struct B017Host {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
    /* 0x30C */ B017Fx fx;
} B017Host;

struct B017LPlaceWork;
struct B017LPlaceScratch;
struct B017BPlaceWork;
struct B017BPlaceScratch;
struct B017WPlaceWork;
struct B017WPlaceScratch;
struct B017R1Work;
struct B017R1Scratch;
struct B017R2Work;
struct B017R2Scratch;
struct FxHalo33Work_fxhalo33placer1;
struct FxHalo33Scratch_fxhalo33placer1;
struct FxHalo33DrawWork_fxhalo33drawn4;
struct FxHalo33Scratch_fxhalo33drawn4;
struct FxRiteWork_fxritebdrawr1;
struct FxRiteScratch_fxritebdrawr1;
struct FxRiteWork_fxritewdrawr1;
struct FxRiteScratch_fxritewdrawr1;
static void fn_67_1D68(void* unused, struct B017LPlaceWork* w, struct B017LPlaceScratch* s);
static void fn_67_1EA8(FxWaveHost230* host, B017Fx* w, B017Sc* s);
static void fn_67_22C4(void* unused, struct B017BPlaceWork* w, struct B017BPlaceScratch* s);
static void fx_rite_b_draw_r1(FxWaveHost230* host, struct FxRiteWork_fxritebdrawr1* w, struct FxRiteScratch_fxritebdrawr1* s);
static void fn_67_283C(void* unused, struct B017WPlaceWork* w, struct B017WPlaceScratch* s);
static void fx_rite_w_draw_r1(FxWaveHost230* host, struct FxRiteWork_fxritewdrawr1* w, struct FxRiteScratch_fxritewdrawr1* s);
static void fx_halo33_place_r1(void* unused, struct FxHalo33Work_fxhalo33placer1* w, struct FxHalo33Scratch_fxhalo33placer1* s);
static void fx_halo33_draw_n4(FxWaveHost230* host, struct FxHalo33DrawWork_fxhalo33drawn4* w, struct FxHalo33Scratch_fxhalo33drawn4* s);
static void fn_67_3298(FxTrailHost* host, s32 unused, FxTrailWork* w);
static void fn_67_3B5C(FxWaveCtl* ctl, s32 unused, B017Fx2* w);
static void fn_67_3FB4(FxWaveCtl* ctl, B017Fx2* w, B017Sc2* s);
static void fn_67_4174(FxWaveHost230* host, B017Fx2* w, B017Sc2* s);
static void fn_67_470C(void* unused, struct B017R1Work* w, struct B017R1Scratch* s);
static void fn_67_4934(FxWaveHost230* host, B017Fx2* w, B017Sc2* s);
static void fn_67_4EFC(void* unused, struct B017R2Work* w, struct B017R2Scratch* s);
static void fn_67_5130(FxWaveHost230* host, B017Fx2* w, B017Sc2* s);


#include "effect/lib/pool_prefix.inc"
#include "effect/lib/rite/fx_b017_init_dead.inc"

#include "effect/lib/line/fx_line_quads.inc" /* @text 0xB9C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xFA0 */
/* @text 0x1200 */
/*
 * One frame of b017's first part (proposed name fx_b017_update_a): the rite update with the guide line, the two bands,
 * the two helices and the halo. The parts are centred on the source point (the target's height clamped to 16); the
 * effect centre still slides to the target while closing. Stage 0 grows the first band, 1 the first helix, 2 the
 * halo, 4 the line and both bands, 5 the second helix; with `autop` negative the stage follows the frame counter.
 */
static void fn_67_1200(FxWaveCtl* ctl, s32 unused, B017Fx* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    B017Sc sc;
    Vec delta;
    HSD_LightPointDesc desc;
    Vec b;
    Vec a;
    Vec d;
    Vec rot;
    Mtx m4;
    Mtx m3;
    Mtx m1;
    Mtx m2;
    GXColor col;
    B017Sc* sp = &sc;
    s32 t;
    s32 t2;
    s32 i;
    f32 len;

    sp->src = ctl->src;
    ctl->pos = ctl->src;
    sp->dst = ctl->dst;
    if (16.0f < sp->dst.y) {
        sp->dst.y = 16.0f;
    }
    PSVECSubtract(&ctl->dst, &ctl->src, &delta);
    if (0xFFFF <= w->stage) {
        t = w->fade;
        if (t > 0x4000) {
            t = 0x4000;
        }
        ctl->pos.x = ctl->src.x + (delta.x * (f32)t) / 16384.0f;
        ctl->pos.y = ctl->src.y + (delta.y * (f32)t) / 16384.0f;
        ctl->pos.z = ctl->src.z + (delta.z * (f32)t) / 16384.0f;
    }
    PSVECSubtract(&sp->dst, &sp->src, &sp->dir);
    w->center = sp->src;
    sp->k24 = PSVECMag(&sp->dir);
    a = sp->src;
    b = sp->dst;
    PSVECSubtract(&b, &a, &d);
    len = fx_sqrtf(d.x * d.x + d.z * d.z);
    ctl->rx = (s32)(32768.0f * fx_atan2(len, d.y) / 3.1415927f);
    ctl->ry = (s32)(32768.0f * fx_atan2(d.x, d.z) / 3.1415927f);
    ctl->rz = 0;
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
    fn_67_1D68(ctl, (struct B017LPlaceWork*)w, (struct B017LPlaceScratch*)sp);
    fn_67_22C4(ctl, (struct B017BPlaceWork*)w, (struct B017BPlaceScratch*)sp);
    fn_67_283C(ctl, (struct B017WPlaceWork*)w, (struct B017WPlaceScratch*)sp);
    fx_halo33_place_r1(ctl, (struct FxHalo33Work_fxhalo33placer1*)w, (struct FxHalo33Scratch_fxhalo33placer1*)sp);
    fn_67_1EA8((FxWaveHost230*)ctl, w, sp);
    fx_rite_b_draw_r1((FxWaveHost230*)ctl, (struct FxRiteWork_fxritebdrawr1*)w, (struct FxRiteScratch_fxritebdrawr1*)sp);
    fx_rite_w_draw_r1((FxWaveHost230*)ctl, (struct FxRiteWork_fxritewdrawr1*)w, (struct FxRiteScratch_fxritewdrawr1*)sp);
    fx_halo33_draw_n4((FxWaveHost230*)ctl, (struct FxHalo33DrawWork_fxhalo33drawn4*)w,
                      (struct FxHalo33Scratch_fxhalo33drawn4*)sp);
    if (w->stage < 0x10000) {
        desc = desc_tpl;
        w->light_pos = ctl->src;
        if (w->stage < 1) {
            if (w->light_lv < 0x1000) {
                w->light_lv += 0x400;
                if (w->light_lv > 0x1000) {
                    w->light_lv = 0x1000;
                }
            }
        } else if (w->stage < 4) {
            if (w->light_lv < 0x1800) {
                w->light_lv += 0x800;
                if (w->light_lv > 0x1800) {
                    w->light_lv = 0x1800;
                }
            }
        } else if (w->stage < 0xFFFF) {
            w->light_pos = w->org[1];
            if (w->stage < 5) {
                w->light_lv = 0x2000;
            } else {
                w->light_lv = 0x4000;
            }
        } else {
            w->light_pos = w->org[1];
            if (w->light_lv > 0) {
                w->light_lv -= 0x200;
                if (w->light_lv < 0) {
                    w->light_lv = 0;
                }
            }
        }
        col.r = (w->lr * w->light_lv) / 16384;
        col.g = (w->lg * w->light_lv) / 16384;
        col.b = (w->lb * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage == 0) {
        w->ra[0] = (w->ra_max * (f32)w->prog_b) / 16384.0f;
        w->rb[0] = (w->rb_max * (f32)w->prog_b) / 16384.0f;
        w->prog_b += w->rate_b;
        if (w->prog_b > 0x4000) {
            w->prog_b = 0x4000;
        }
    }
    if (w->stage >= 1) {
        w->prog_w[0] += w->rate_w;
        if (w->prog_w[0] > 0x4000) {
            w->prog_w[0] = 0x4000;
            w->done_w[0] = 1;
        }
    }
    if (w->stage >= 2) {
        w->prog_h += w->rate_h;
        if (w->prog_h > 0x4000) {
            w->prog_h = 0x4000;
        }
    }
    if (w->stage == 4) {
        w->ra[0] = w->ra_max;
        w->rb[0] = w->rb_max;
        w->ra[1] = w->ra_max;
        w->rb[1] = w->rb_max;
        w->prog_l += w->rate_l;
        if (w->prog_l > 0x4000) {
            w->prog_l = 0x4000;
            if (w->stage < 5) {
                w->stage = 5;
            }
        }
    }
    if (w->stage == 5) {
        w->ra[1] = w->ra_max * w->size;
        w->rb[1] = w->rb_max * w->size;
        w->prog_w[1] += w->rate_w;
        if (w->prog_w[1] > 0x4000) {
            w->prog_w[1] = 0x4000;
            w->done_w[1] = 1;
            if (w->stage < 6) {
                w->stage = 6;
            }
        }
    }
    if (0xFFFF <= w->stage) {
        t = w->fade;
        t2 = t;
        if (t >= 0x4000) {
            t2 = 0x4000;
        }
        w->prog_l += t;
        if (0x8000 < w->prog_l) {
            w->prog_l = 0x8000;
        }
        i = 0x4000 - t2;
        w->ra[0] = (w->ra_max * (f32)i) / 16384.0f;
        w->rb[0] = (w->rb_max * (f32)i) / 16384.0f;
        w->ra[1] = w->size * ((w->ra_max * (f32)(t2 + 0x4000)) / 16384.0f);
        w->rb[1] = w->size * ((w->rb_max * (f32)(t2 + 0x4000)) / 16384.0f);
        w->wa_w[0] = (w->wamax_w * (f32)i) / 16384.0f;
        w->wb_w[0] = (w->wbmax_w * (f32)i) / 16384.0f;
        w->rad_w[1] = w->size * ((w->rmax_w * (f32)(t2 + 0x4000)) / 16384.0f);
        w->wa_w[1] = w->size * ((w->wamax_w * (f32)(t2 + 0x4000)) / 16384.0f);
        w->wb_w[1] = w->size * ((w->wbmax_w * (f32)(t2 + 0x4000)) / 16384.0f);
        w->wl = (w->wlmax * (f32)i) / 16384.0f;
        if (w->fade >= 0x4000) {
            t = 0x4000 - (w->fade - 0x4000);
            w->amax_w = (w->amax_w_max * t) / 16384;
            w->cb1[3] = (w->cb1_max * t) / 16384;
            w->cb2[3] = (w->cb2_max * t) / 16384;
        }
    }
    if (w->stage >= 5 && w->stage <= 0xFFFF) {
        ctl->running = 1;
    }
    if (w->autop < 0) {
        if (w->frame >= 0x50 && w->stage < 2) {
            w->stage = 2;
        }
        if (w->frame >= 0x64 && w->stage < 3) {
            w->stage = 3;
        }
        if (w->frame >= 0x78 && w->stage < 4) {
            w->stage = 4;
        }
        if (w->frame >= 0xC8 && w->stage < 0xFFFF) {
            w->fade += 0x80;
            w->stage = 0xFFFF;
        }
        if (w->stage == 0xFFFF) {
            w->fade += 0x10;
        }
    }
    if (0x8000 <= w->fade) {
        w->fade = 0x8000;
        w->stage = 0x10000;
        ctl->running = 0;
    }
    w->frame++;
}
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
    for (j = 0; j <= 16; j++, t0 -= 0x400) {
        t = t0;
        if (t0 > 0x4000) {
            t = 0x4000;
        } else if (t0 < 0) {
            t = 0;
            s->live_l[j] = 0;
        }
        h = w->sag * math_sin(t * 2);
        s->line[j].x = (s->dir.x * (f32)t) / 16384.0f;
        s->line[j].y = (s->dir.y * (f32)t) / 16384.0f - h;
        s->line[j].z = (s->dir.z * (f32)t) / 16384.0f;
        PSVECAdd(&w->center, &s->line[j], &s->line[j]);
    }
}

/* @text 0x1EA8 */
/*
 * Draws b017's guide line (proposed name fx_b017_line_draw): the 17 points are moved to view space (in place), and
 * every segment becomes four bands (fx_line_quads, width wl, outer band factor kl) that continue the previous
 * segment's edge: the inner bands from colour 2 to colour 1, the outer ones from nothing to colour 2. The line fades
 * in over its first segment and out over its last.
 */
static void fn_67_1EA8(FxWaveHost230* host, B017Fx* w, B017Sc* s)
{
    FxLineOut cur;
    FxLineOut prev;
    f32 depth[17];
    FxQuadCP q;
    FxProjSlot tmpx;
    GfxPrim dead;
    f32 dp[2];
    s32 k;
    s32 m;
    GfxOT* ot;
    u8 a1s;
    u8 a1e;
    u8 a2s;
    u8 a2e;

    ot = gfx_get_ot();
    dead.flags = 0;
    dead.tag = 0x28;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = 0x86;
    q.hdr.tag = 0x58;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9Bull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (k = 0; k <= 16; k++) {
        math_world_to_view(&s->line[k], host->view, &tmpx.pos, &depth[k]);
        s->line[k] = tmpx.pos;
    }
    for (k = 0; k < 16; k++) {
        a1s = w->cl1[3];
        a1e = w->cl1[3];
        a2s = w->cl2[3];
        a2e = w->cl2[3];
        if (k == 0) {
            a1s = 0;
            a2s = 0;
        } else if (k + 1 == 16) {
            a1e = 0;
            a2e = 0;
        }
        dp[0] = depth[k];
        dp[1] = depth[k + 1];
        fx_line_quads(cur.v, s->line[k], s->line[k + 1], dp, w->wl, w->wl, w->kl);
        for (m = 0; m < 4; m++) {
            switch (m) {
            case 0:
            case 1:
                q.v[0].color.r = w->cl2[0];
                q.v[0].color.g = w->cl2[1];
                q.v[0].color.b = w->cl2[2];
                q.v[0].color.a = a2s;
                q.v[1].color.r = w->cl1[0];
                q.v[1].color.g = w->cl1[1];
                q.v[1].color.b = w->cl1[2];
                q.v[1].color.a = a1s;
                q.v[2].color.r = w->cl1[0];
                q.v[2].color.g = w->cl1[1];
                q.v[2].color.b = w->cl1[2];
                q.v[2].color.a = a1e;
                q.v[3].color.r = w->cl2[0];
                q.v[3].color.g = w->cl2[1];
                q.v[3].color.b = w->cl2[2];
                q.v[3].color.a = a2e;
                break;
            case 2:
            case 3:
                q.v[0].color.r = 0;
                q.v[0].color.g = 0;
                q.v[0].color.b = 0;
                q.v[0].color.a = 0;
                q.v[1].color.r = w->cl2[0];
                q.v[1].color.g = w->cl2[1];
                q.v[1].color.b = w->cl2[2];
                q.v[1].color.a = a2s;
                q.v[2].color.r = w->cl2[0];
                q.v[2].color.g = w->cl2[1];
                q.v[2].color.b = w->cl2[2];
                q.v[2].color.a = a2e;
                q.v[3].color.r = 0;
                q.v[3].color.g = 0;
                q.v[3].color.b = 0;
                q.v[3].color.a = 0;
                break;
            }
            if (k == 0) {
                q.v[0].pos = cur.v[m * 4];
                q.v[1].pos = cur.v[m * 4 + 1];
                q.v[2].pos = cur.v[m * 4 + 2];
                q.v[3].pos = cur.v[m * 4 + 3];
            } else {
                q.v[0].pos = prev.v[m * 4 + 3];
                q.v[1].pos = prev.v[m * 4 + 2];
                q.v[2].pos = cur.v[m * 4 + 2];
                q.v[3].pos = cur.v[m * 4 + 3];
            }
            gfx_submit(&q.hdr, ot, (u32)(4.0f * dp[0]));
        }
        prev = cur;
    }
}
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
    s32 i;
    s32 off;
    s32 j;
    s32 k;
    s32 a;
    f32 r;
    f32 amp;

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
                s->sin_b[i][j][k] = r * math_sin(a);
                s->cos_b[i][j][k] = r * math_sin(a + 0x4000);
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
 * The fx_helix64_place form: running point counter `n` from 7 over both helices, radius computed inside the
 * point loop (hoisted by the compiler).
 */
static void fn_67_283C(void* unused, B017WPlaceWork* w, B017WPlaceScratch* s)
{
    s32 a1;
    s32 a2;
    s32 i;
    s32 k;
    s32 p;
    s32 n;
    f32 rr;
    f32 y;
    f32 x;
    f32 f;

    a2 = w->spin_w / 4 * w->frame;
    a1 = w->spin_w * w->frame;
    n = 7;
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
        for (k = 0; k < 48; k++) {
            f = (rr * (f32)p) / 16384.0f;
            y = f * math_sin(a1 + n * 0x6385);
            x = f * math_sin(a1 + n * 0x6385 + 0x4000);
            s->helix_w[i][k].x = x * math_sin(a2 + n * 0x9364);
            s->helix_w[i][k].y = y;
            s->helix_w[i][k].z = x * math_sin(a2 + n * 0x9364 + 0x4000);
            PSVECAdd(&s->org_w[i], &s->helix_w[i][k], &s->helix_w[i][k]);
            n++;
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

#include "effect/lib/trail/fx_trail_init_lib.inc"
#include "effect/lib/rite/fx_b017_init_b_dead.inc"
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
        w->prog[i] += w->tick * w->speed + w->base;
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
    FxPrim1 p0;
    Vec cp[2];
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
    f32 ta;
    f32 width;
    f32 step = 1.0f;
    u8 r0, g0, b0, a0, r1, g1, b1, a1;

    ot = gfx_get_ot();
    p0.hdr.flags = 0;
    p0.hdr.tag = 0x28;
    p0.hdr.count_m1 = 0;
    p0.hdr.tex_layers = 0;
    p0.hdr.vtx_prog = 0x9B;
    p0.hdr.next = NULL;
    prim_set_mtx(&p0.hdr, 1);
    q.hdr.flags = 0x886;
    q.hdr.tag = 0x78;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.hdr.next = NULL;
    prim_set_tex_keep_mode(&q.hdr, w->tex, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (e = 0; e < 128; e++) {
        for (k = 0; k < 1; k++) {
            if (sc->live[e][k + 1] == 0) {
                continue;
            }
            ta = step * (f32)k;
            q.v[0].uv.u = 0.0f;
            q.v[0].uv.v = ta;
            q.v[1].uv.u = 1.0f;
            q.v[1].uv.v = ta;
            q.v[2].uv.u = 1.0f;
            q.v[2].uv.v = ta + step;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = ta + step;
            r0 = w->col_a[0];
            g0 = w->col_a[1];
            b0 = w->col_a[2];
            a0 = sc->alpha[e][k];
            r1 = w->col_b[0];
            g1 = w->col_b[1];
            b1 = w->col_b[2];
            a1 = sc->alpha[e][k + 1];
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
            math_world_to_view(&sc->pos[e][k], host->view, &p0.pos, &zd[0]);
            cp[0] = sc->pos[e][k];
            math_world_to_view(&sc->pos[e][k + 1], host->view, &p0.pos, &zd[1]);
            cp[1] = sc->pos[e][k + 1];
            width = w->width;
            prev = c;
            pb = cp[1];
            pa = cp[0];
            cam_get_eye(-1, &eye);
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
            } else if (sc->live[e][k - 1] == 0) {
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
            gfx_submit(&q.hdr, ot, (u32)(4.0f * zd[0]));
        }
    }
}
/* @text 0x3B5C */
/*
 * One frame of b017's second part (proposed name fx_b017_update_b): centred on the target at ground height, it places
 * and draws the dome and the two ring sets. Until closing the dome grows and the rings run outwards, wrapping; while
 * closing the dome fades out and every ring runs to its end. When all three are done the part is done.
 */
static void fn_67_3B5C(FxWaveCtl* ctl, s32 unused, B017Fx2* w)
{
    B017Sc2 sc;
    s32 done;
    s32 n;
    s32 i;
    s32 a;
    s32 b;
    s32 nf;

    done = 0;
    nf = 0;
    w->center = ctl->dst;
    w->center.y = 0.0f;
    fn_67_3FB4(ctl, w, &sc);
    fn_67_470C(ctl, (struct B017R1Work*)w, (struct B017R1Scratch*)&sc);
    fn_67_4EFC(ctl, (struct B017R2Work*)w, (struct B017R2Scratch*)&sc);
    fn_67_4174((FxWaveHost230*)ctl, w, &sc);
    fn_67_4934((FxWaveHost230*)ctl, w, &sc);
    fn_67_5130((FxWaveHost230*)ctl, w, &sc);
    if (w->stage < 0xFFFF) {
        w->prog += w->rate;
        if (w->prog > 0x4000) {
            w->prog = 0x4000;
        }
        for (i = 0; i < 5; i++) {
            w->prog_a[i] += w->rate_a;
            if (w->prog_a[i] > 0x4000) {
                w->prog_a[i] -= 0x4000;
            }
        }
        for (i = 0; i < 5; i++) {
            w->prog_b[i] += w->rate_b;
            if (w->prog_b[i] > 0x4000) {
                w->prog_b[i] -= 0x4000;
            }
        }
    } else {
        a = w->c1[3];
        b = w->c2[3];
        a -= 4;
        if (a <= 0) {
            a = 0;
            nf = 1;
        }
        b -= 4;
        if (b <= 0) {
            b = 0;
            nf++;
        }
        w->c1[3] = a;
        w->c2[3] = b;
        if (nf == 2) {
            done = 1;
        }
        n = 0;
        for (i = 0; i < 5; i++) {
            w->prog_a[i] += w->rate_a;
            if (w->prog_a[i] >= 0x4000) {
                w->prog_a[i] = 0x4000;
                n++;
            }
        }
        if (n == 5) {
            done++;
        }
        n = 0;
        for (i = 0; i < 5; i++) {
            w->prog_b[i] += w->rate_b;
            if (w->prog_b[i] >= 0x4000) {
                w->prog_b[i] = 0x4000;
                n++;
            }
        }
        if (n == 5) {
            done++;
        }
    }
    if (done == 3) {
        w->stage = 0x10000;
    }
    w->frame++;
}
/* @text 0x3FB4 */
/*
 * Places b017's dome (proposed name fx_b017_dome_place): 17 x 17 points of a half sphere (radius rmax * t, 1.01 times
 * that on odd frames), raised by hmax * t round the centre (t the dome's progress).
 */
static void fn_67_3FB4(FxWaveCtl* ctl, B017Fx2* w, B017Sc2* s)
{
    s32 t;
    s32 j;
    s32 k;
    s32 a;
    s32 b;
    f32 cy;
    f32 sy;
    f32 r;
    f32 h;

    t = w->prog;
    if (t > 0x4000) {
        t = 0x4000;
    }
    if (t < 0) {
        t = 0;
    }
    r = (w->rmax * (f32)t) / 16384.0f;
    if (w->frame % 2 != 0) {
        r *= 1.01f;
    }
    h = (w->hmax * (f32)t) / 16384.0f;
    for (j = 0; j <= 16; j++) {
        a = (j * 0x8000) / 16;
        cy = r * math_sin(a + 0x4000);
        sy = r * math_sin(a);
        for (k = 0; k <= 16; k++) {
            b = (k * 0x10000) / 16;
            s->dome[j][k].x = sy * math_sin(b);
            s->dome[j][k].y = cy + h;
            s->dome[j][k].z = sy * math_sin(b + 0x4000);
            PSVECAdd(&w->center, &s->dome[j][k], &s->dome[j][k]);
        }
    }
}
/* @text 0x4174 */
/*
 * Draws b017's dome (proposed name fx_b017_dome_draw): 16 x 16 textured quads, colour 1 on the lower edge and colour 2
 * on the upper; each quad is drawn twice, the second time with the texture mirrored and shifted by (ou, ov).
 */
static void fn_67_4174(FxWaveHost230* host, B017Fx2* w, B017Sc2* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth[2];
    s32 j;
    s32 k;
    GfxOT* ot;
    s16 tsu;
    s16 tsv;
    s16 du;
    s16 dv;
    s16 ou;
    s16 ov;
    s16 a;
    s32 b;
    s32 d;
    s32 e;
    s32 g;
    s16 c;
    s32 x;
    s32 y;

    ot = gfx_get_ot();
    tsu = w->bd.su * w->frame;
    tsv = w->bd.sv * w->frame;
    du = w->bd.du;
    dv = w->bd.dv;
    ou = w->ou;
    ov = w->ov;
    q.q.hdr.flags = 0x886;
    q.q.hdr.tag = 0x78;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex0, 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    q.q.v[0].color.r = w->c1[0];
    q.q.v[0].color.g = w->c1[1];
    q.q.v[0].color.b = w->c1[2];
    q.q.v[0].color.a = w->c1[3];
    q.q.v[1].color.r = w->c1[0];
    q.q.v[1].color.g = w->c1[1];
    q.q.v[1].color.b = w->c1[2];
    q.q.v[1].color.a = w->c1[3];
    q.q.v[2].color.r = w->c2[0];
    q.q.v[2].color.g = w->c2[1];
    q.q.v[2].color.b = w->c2[2];
    q.q.v[2].color.a = w->c2[3];
    q.q.v[3].color.r = w->c2[0];
    q.q.v[3].color.g = w->c2[1];
    q.q.v[3].color.b = w->c2[2];
    q.q.v[3].color.a = w->c2[3];
    for (j = 0; j < 16; j++) {
        c = j * w->bd.dv - tsv;
        e = (s16)((j + 1) * w->bd.dv - tsv);
        e += ov;
        g = dv + e;
        d = c + dv;
        for (k = 0; k < 16; k++) {
            a = tsu + k * w->bd.du;
            b = a + du;
            q.q.v[0].uv.u = (f32)a / (f32)w->bd.tw;
            q.q.v[0].uv.v = (f32)c / (f32)w->bd.th;
            q.q.v[1].uv.u = (f32)b / (f32)w->bd.tw;
            q.q.v[1].uv.v = (f32)c / (f32)w->bd.th;
            q.q.v[2].uv.u = (f32)b / (f32)w->bd.tw;
            q.q.v[2].uv.v = (f32)d / (f32)w->bd.th;
            q.q.v[3].uv.u = (f32)a / (f32)w->bd.tw;
            q.q.v[3].uv.v = (f32)d / (f32)w->bd.th;
            pts[0] = s->dome[j][k];
            pts[1] = s->dome[j][k + 1];
            pts[2] = s->dome[j + 1][k + 1];
            pts[3] = s->dome[j + 1][k];
            math_prim_to_view(pts, host->view, &q.q.hdr, depth);
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
            x = (s16)(k * w->bd.du - tsu);
            x += ou;
            y = du + x;
            q.q.v[0].uv.u = (f32)x / (f32)w->bd.tw;
            q.q.v[0].uv.v = (f32)e / (f32)w->bd.th;
            q.q.v[1].uv.u = (f32)y / (f32)w->bd.tw;
            q.q.v[1].uv.v = (f32)e / (f32)w->bd.th;
            q.q.v[2].uv.u = (f32)y / (f32)w->bd.tw;
            q.q.v[2].uv.v = (f32)g / (f32)w->bd.th;
            q.q.v[3].uv.u = (f32)x / (f32)w->bd.tw;
            q.q.v[3].uv.v = (f32)g / (f32)w->bd.th;
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
}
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
    s32 j;
    s32 i;
    s32 k;
    s32 a;
    s32 d;
    s32 t;
    f32 r1;
    f32 r;
    f32 y;
    f32 r0;
    f32 h;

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
                s->ring[i][j][k].x = r * math_sin(a);
                s->ring[i][j][k].y = y;
                s->ring[i][j][k].z = r * math_sin(a + 0x4000);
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

/* @text 0x4934 */
/*
 * Draws b017's ring pairs (proposed name fx_b017_rings_a_draw): for every ring whose progress is in (0, 0x4000), the
 * band between its flat and its raised circle as 8 textured quads (colour 1 below, colour 2 above, with the ring's
 * alphas), each drawn twice, the second time with the texture mirrored.
 */
static void fn_67_4934(FxWaveHost230* host, B017Fx2* w, B017Sc2* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth[2];
    s32 kk;
    s32 i;
    s32 k;
    GfxOT* ot;
    s16 tsu;
    s16 tsv;
    s16 du;
    s16 dv;
    s16 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 g;
    u8 cg;
    u8 cr;
    u8 ca;

    ot = gfx_get_ot();
    tsu = w->ba.su * w->frame;
    tsv = w->ba.sv * w->frame;
    du = w->ba.du;
    dv = w->ba.dv;
    q.q.hdr.flags = 0x886;
    q.q.hdr.tag = 0x78;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex, 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    for (i = 0; i < 5; i++) {
        if (w->prog_a[i] > 0 && w->prog_a[i] < 0x4000) {
            c = i * w->ba.dv - tsv;
            e = (i + 1) * w->ba.dv - tsv;
            q.q.v[0].color.r = cr = w->c1_a[0];
            q.q.v[0].color.g = cg = w->c1_a[1];
            q.q.v[0].color.b = w->c1_a[2];
            q.q.v[0].color.a = ca = s->alpha_a[i][0];
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = w->c1_a[2];
            q.q.v[1].color.a = ca;
            q.q.v[2].color.r = w->c2_a[0];
            q.q.v[2].color.g = w->c2_a[1];
            q.q.v[2].color.b = w->c2_a[2];
            q.q.v[2].color.a = s->alpha_a[i][1];
            q.q.v[3].color.r = w->c2_a[0];
            q.q.v[3].color.g = w->c2_a[1];
            q.q.v[3].color.b = w->c2_a[2];
            q.q.v[3].color.a = s->alpha_a[i][1];
            d = (s16)c + dv;
            g = dv + (s16)e;
            for (k = 0; k < 8; k++) {
                kk = k + i + 1;
                a = tsu + w->ba.du * kk;
                b = a + du;
                q.q.v[0].uv.u = (f32)a / (f32)w->ba.tw;
                q.q.v[0].uv.v = (f32)(s16)c / (f32)w->ba.th;
                q.q.v[1].uv.u = (f32)b / (f32)w->ba.tw;
                q.q.v[1].uv.v = (f32)(s16)c / (f32)w->ba.th;
                q.q.v[2].uv.u = (f32)b / (f32)w->ba.tw;
                q.q.v[2].uv.v = (f32)d / (f32)w->ba.th;
                q.q.v[3].uv.u = (f32)a / (f32)w->ba.tw;
                q.q.v[3].uv.v = (f32)d / (f32)w->ba.th;
                pts[0] = s->ring_a[i][0][k];
                pts[1] = s->ring_a[i][0][k + 1];
                pts[2] = s->ring_a[i][1][k + 1];
                pts[3] = s->ring_a[i][1][k];
                math_prim_to_view(pts, host->view, &q.q.hdr, depth);
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
                a = w->ba.du * kk - tsu;
                b = du + a;
                q.q.v[0].uv.u = (f32)a / (f32)w->ba.tw;
                q.q.v[0].uv.v = (f32)(s16)e / (f32)w->ba.th;
                q.q.v[1].uv.u = (f32)b / (f32)w->ba.tw;
                q.q.v[1].uv.v = (f32)(s16)e / (f32)w->ba.th;
                q.q.v[2].uv.u = (f32)b / (f32)w->ba.tw;
                q.q.v[2].uv.v = (f32)g / (f32)w->ba.th;
                q.q.v[3].uv.u = (f32)a / (f32)w->ba.tw;
                q.q.v[3].uv.v = (f32)g / (f32)w->ba.th;
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
}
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
    s32 a;
    s32 t;
    s32 d;
    f32 r0;
    f32 r2;
    f32 rr;
    f32 y;
    f32 r;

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
                y = 0.0f;
            } else if (j == 1) {
                rr = r;
                y = 0.0f;
            } else {
                y = 0.0f;
                rr = r2;
            }
            for (k = 0; k <= 16; k++) {
                a = (k * 0x10000) / 16;
                s->ring[i][j][k].x = rr * math_sin(a);
                s->ring[i][j][k].y = y;
                s->ring[i][j][k].z = rr * math_sin(a + 0x4000);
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
/* @text 0x5130 */
/*
 * Draws b017's ring triples (proposed name fx_b017_rings_b_draw): for every ring whose progress is in (0, 0x4000), the
 * two bands between its three circles as 16 textured quads each, the inner band from colour 2 to colour 1, the outer
 * one from colour 1 to colour 2 (with the ring's alphas).
 */
static void fn_67_5130(FxWaveHost230* host, B017Fx2* w, B017Sc2* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth[2];
    s32 i;
    s32 j;
    s32 k;
    GfxOT* ot;
    s16 tsu;
    s16 tsv;
    s16 du;
    s16 dv;
    s16 a;
    s32 b;
    s16 c;
    s32 d;

    ot = gfx_get_ot();
    tsu = w->bb.su * w->frame;
    tsv = w->bb.sv * w->frame;
    du = w->bb.du;
    dv = w->bb.dv;
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex2, 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 5; i++) {
        if (w->prog_b[i] > 0 && w->prog_b[i] < 0x4000) {
            for (j = 0; j < 2; j++) {
                c = w->bb.dv * (j + i) - tsv;
                if (j == 0) {
                    q.q.v[0].color.r = w->c2_b[0];
                    q.q.v[0].color.g = w->c2_b[1];
                    q.q.v[0].color.b = w->c2_b[2];
                    q.q.v[0].color.a = s->alpha_b[i][1];
                    q.q.v[1].color.r = w->c2_b[0];
                    q.q.v[1].color.g = w->c2_b[1];
                    q.q.v[1].color.b = w->c2_b[2];
                    q.q.v[1].color.a = s->alpha_b[i][1];
                    q.q.v[2].color.r = w->c1_b[0];
                    q.q.v[2].color.g = w->c1_b[1];
                    q.q.v[2].color.b = w->c1_b[2];
                    q.q.v[2].color.a = s->alpha_b[i][0];
                    q.q.v[3].color.r = w->c1_b[0];
                    q.q.v[3].color.g = w->c1_b[1];
                    q.q.v[3].color.b = w->c1_b[2];
                    q.q.v[3].color.a = s->alpha_b[i][0];
                } else {
                    q.q.v[0].color.r = w->c1_b[0];
                    q.q.v[0].color.g = w->c1_b[1];
                    q.q.v[0].color.b = w->c1_b[2];
                    q.q.v[0].color.a = s->alpha_b[i][0];
                    q.q.v[1].color.r = w->c1_b[0];
                    q.q.v[1].color.g = w->c1_b[1];
                    q.q.v[1].color.b = w->c1_b[2];
                    q.q.v[1].color.a = s->alpha_b[i][0];
                    q.q.v[2].color.r = w->c2_b[0];
                    q.q.v[2].color.g = w->c2_b[1];
                    q.q.v[2].color.b = w->c2_b[2];
                    q.q.v[2].color.a = s->alpha_b[i][1];
                    q.q.v[3].color.r = w->c2_b[0];
                    q.q.v[3].color.g = w->c2_b[1];
                    q.q.v[3].color.b = w->c2_b[2];
                    q.q.v[3].color.a = s->alpha_b[i][1];
                }
                d = c + dv;
                for (k = 0; k < 16; k++) {
                    a = tsu + w->bb.du * (k + i + 1);
                    b = a + du;
                    q.q.v[0].uv.u = (f32)a / (f32)w->bb.tw;
                    q.q.v[0].uv.v = (f32)c / (f32)w->bb.th;
                    q.q.v[1].uv.u = (f32)b / (f32)w->bb.tw;
                    q.q.v[1].uv.v = (f32)c / (f32)w->bb.th;
                    q.q.v[2].uv.u = (f32)b / (f32)w->bb.tw;
                    q.q.v[2].uv.v = (f32)d / (f32)w->bb.th;
                    q.q.v[3].uv.u = (f32)a / (f32)w->bb.tw;
                    q.q.v[3].uv.v = (f32)d / (f32)w->bb.th;
                    pts[0] = s->ring_b[i][j][k];
                    pts[1] = s->ring_b[i][j][k + 1];
                    pts[2] = s->ring_b[i][j + 1][k + 1];
                    pts[3] = s->ring_b[i][j + 1][k];
                    math_prim_to_view(pts, host->view, &q.q.hdr, depth);
                    gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
                }
            }
        }
    }
}
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
static s32 fn_67_448(void* unused0, s32 unused1, FxTrailWork* w);
static s32 fn_67_644(FxWaveCtl* ctl, s32 unused, B017Fx* w);
static s32 fn_67_968(FxWaveCtl* ctl, s32 unused, B017Fx2* w);
/* @text 0x30 _unresolved (size 0x418) */
s32 _unresolved(B017Host* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    B017Fx* fx = &w->fx;
    B017Fx2* f2 = (B017Fx2*)(fx + 1);
    FxTrailWork* tr = (FxTrailWork*)(f2 + 1);
    Vec dir;
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        fn_67_448(w, cmd, tr);
        fn_67_644(&w->ctl, cmd, fx);
        fn_67_968(&w->ctl, cmd, f2);
        w->ctl.done = 0;
        w->ctl.frame = 0;
        w->ctl.t = 0;
        w->ctl.scale.x = 1.0f;
        w->ctl.scale.y = 1.0f;
        w->ctl.scale.z = 1.0f;
        w->ctl.rx = 0;
        w->ctl.ry = 0;
        w->ctl.rz = 0;
        fx_set_target_joints(0x4E, 1);
        return 0;
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
    battle_model_attach_pos(t0, 0, &w->ctl.src);
    battle_model_attach_pos(t1, 0, &w->ctl.p2);
    PSVECSubtract(&w->ctl.p2, &w->ctl.src, &w->ctl.dir);
    if (w->ctl.frame == 0) {
        w->ctl.mid0 = w->ctl.src;
        w->ctl.dst = w->ctl.p2;
        w->ctl.dir0 = w->ctl.dir;
    }
    dir = w->ctl.dir;
    w->ctl.dirs.x = dir.x * (f32)w->ctl.t / 65536.0f;
    w->ctl.dirs.y = dir.y * (f32)w->ctl.t / 65536.0f;
    w->ctl.dirs.z = dir.z * (f32)w->ctl.t / 65536.0f;
    if (tr->mode < 0x10000) {
        fn_67_3298((FxTrailHost*)w, cmd, tr);
    }
    if (w->ctl.done >= 0) {
        fn_67_1200(&w->ctl, cmd, fx);
    }
    if (fx->stage >= 5) {
        fn_67_3B5C(&w->ctl, cmd, f2);
    }
    if (w->ctl.frame >= 0x1E && tr->mode < 0xFFFF) {
        tr->mode = 0xFFFF;
    }
    if (w->ctl.frame >= 0x20 && fx->stage < 1) {
        fx->stage = 1;
    }
    if (w->ctl.frame >= 0x21 && fx->stage < 2) {
        fx->stage = 2;
    }
    if (w->ctl.frame >= 0x44 && fx->stage < 4) {
        fx->stage = 4;
    }
    if (w->ctl.frame >= 0xC8 && fx->stage < 0xFFFF) {
        fx->stage = 0xFFFF;
        f2->stage = 0xFFFF;
    }
    if (0xFFFF <= fx->stage) {
        if (fx->fade < 0x4000) {
            fx->fade += 0x400;
        } else {
            fx->fade += 0x300;
        }
        if (0x8000 <= fx->fade) {
            fx->fade = 0x8000;
        }
    }
    if (fx->stage == 0x10000 && f2->stage == 0x10000) {
        w->ctl.done = 0x10000;
        w->ctl.running = 0;
    }
    if (w->ctl.frame > 0x1F4) {
        w->ctl.done = 0x10000;
        w->ctl.running = 0;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.running != 0) {
        return 3;
    }
    ret = 5;
    if (w->ctl.done != 0x10000) {
        ret = 0;
    }
    return ret;
}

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

/* @text 0x644 */
/* Start state of b017's first part (proposed name fx_b017_init_a): the guide line, bands, helices, halo and light. */
static s32 fn_67_644(FxWaveCtl* ctl, s32 unused, B017Fx* w)
{
    s32 ret;
    s32 i;

    w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x31);
    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 2);
    if (w->tex0 != NULL && w->tex != NULL && w->tex2 != NULL) {
        ret = 0;
    } else {
        ret = 5;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->autop = 0;
    w->size = 2.0f;
    w->fade = 0;
    w->sag = 10.0f;
    w->prog_l = 0;
    w->rate_l = 0x600;
    w->wlmax = 4.0f;
    w->wl = w->wlmax;
    w->kl = 6.0f;
    w->s4c[0] = 1;
    w->s4c[1] = 0x10;
    w->s4c[2] = 0x80;
    w->s4c[3] = 0x80;
    w->s4c[4] = 0;
    w->s4c[5] = 0;
    w->cl1[0] = 0xFF;
    w->cl1[1] = 0x80;
    w->cl1[2] = 0x60;
    w->cl1[3] = 0x80;
    w->cl2[0] = 0x80;
    w->cl2[1] = 0x20;
    w->cl2[2] = 0x0;
    w->cl2[3] = 0x80;
    w->ra[0] = 0.0f;
    w->rb[0] = 0.0f;
    w->prog_b = 0;
    w->ra[1] = 0.0f;
    w->rb[1] = 0.0f;
    w->wa8 = 0;
    w->ra_max = 10.0f;
    w->rb_max = 24.0f;
    w->cb1[0] = 0xFF;
    w->cb1[1] = 0xD0;
    w->cb1[2] = 0xD0;
    w->cb1_max = 0xFF;
    w->cb1[3] = w->cb1_max;
    w->cb2[0] = 0xFF;
    w->cb2[1] = 0x20;
    w->cb2[2] = 0x0;
    w->cb2_max = 0x80;
    w->cb2[3] = w->cb2_max;
    w->ph = 0x555;
    w->amp = 1.05f;
    w->rate_b = 0x200;
    w->rmax_w = 48.0f;
    w->wamax_w = 1.0f;
    w->wbmax_w = 4.0f;
    for (i = 0; i < 2; i++) {
        w->prog_w[i] = 0;
        w->done_w[i] = 0;
        if (i == 0) {
            w->rad_w[i] = w->rmax_w;
            w->wa_w[i] = w->wamax_w;
            w->wb_w[i] = w->wbmax_w;
        } else {
            w->rad_w[i] = w->rmax_w * w->size;
            w->wa_w[i] = w->wamax_w * w->size;
            w->wb_w[i] = w->wbmax_w * w->size;
        }
        w->cw[0][i] = 0x80;
        w->cw[1][i] = 0x70;
        w->cw[2][i] = 0x60;
        w->cw[3][i] = 0xFF;
        w->cw[4][i] = 0x40;
        w->cw[5][i] = 0;
    }
    w->amax_w_max = 0xFF;
    w->amax_w = w->amax_w_max;
    w->rate_w = 0x1000;
    w->spin_w = 0x200;
    w->se8[0] = 0x80;
    w->se8[1] = 0x80;
    w->se8[2] = 0;
    w->se8[3] = 0;
    w->se8[4] = 0x20;
    w->se8[5] = 0x20;
    w->prog_h = 0;
    w->c1[0] = 0x80;
    w->c1[1] = 0x60;
    w->c1[2] = 0x40;
    w->c2[0] = 0xFF;
    w->c2[1] = 0x20;
    w->c2[2] = 0;
    w->amax = 0x80;
    w->ka = 64.0f;
    w->kb = 8.0f;
    w->ph_h = 0x400;
    w->rate_h = 0x300;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lr = 0;
    w->lg = 0x40;
    w->lb = 0xFF;
    return ret;
}
/* @text 0x968 */
/* Start state of b017's second part (proposed name fx_b017_init_b): the dome and the two ring sets. */
static s32 fn_67_968(FxWaveCtl* ctl, s32 unused, B017Fx2* w)
{
    s32 ret;

    w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    if (w->tex0 != NULL && w->tex != NULL && w->tex2 != NULL) {
        ret = 0;
    } else {
        ret = 5;
    }
    w->frame = 0;
    w->stage = 0;
    w->w28 = 0;
    w->w2c = 0;
    w->prog = 0;
    w->rate = 0x400;
    w->rmax = 40.0f;
    w->hmax = 16.0f;
    w->bd.su = 1;
    w->bd.sv = -2;
    w->bd.tw = 0x80;
    w->bd.th = 0x40;
    w->bd.du = w->bd.tw / 16;
    w->bd.dv = w->bd.th / 16;
    w->ou = 0x10;
    w->ov = 0x20;
    w->c1[0] = 0xFF;
    w->c1[1] = 0x40;
    w->c1[2] = 0x80;
    w->c1[3] = 0x80;
    w->c2[0] = 0x80;
    w->c2[1] = 0x40;
    w->c2[2] = 0x80;
    w->c2[3] = 0x80;
    w->prog_a[0] = 0;
    w->prog_a[1] = -0xCCC;
    w->prog_a[2] = -0x1999;
    w->prog_a[3] = -0x2666;
    w->prog_a[4] = -0x3333;
    w->rate_a = 0x200;
    w->kr_a = 64.0f;
    w->kh_a = 32.0f;
    w->ba.su = 1;
    w->ba.sv = 1;
    w->ba.tw = 0x80;
    w->ba.th = 0x40;
    w->ba.du = w->ba.tw / 8;
    w->ba.dv = w->ba.th;
    w->c1_a[0] = 0xFF;
    w->c1_a[1] = 0x40;
    w->c1_a[2] = 0;
    w->c1_a[3] = 0x80;
    w->c2_a[0] = 0x80;
    w->c2_a[1] = 0x20;
    w->c2_a[2] = 0;
    w->c2_a[3] = 0;
    w->prog_b[0] = 0;
    w->prog_b[1] = -0xCCC;
    w->prog_b[2] = -0x1999;
    w->prog_b[3] = -0x2666;
    w->prog_b[4] = -0x3333;
    w->rate_b = 0x200;
    w->kr_b = 64.0f;
    w->kh_b = 32.0f;
    w->bb.su = 1;
    w->bb.sv = 1;
    w->bb.tw = 0x80;
    w->bb.th = 0x40;
    w->bb.du = w->bb.tw / 16;
    w->bb.dv = w->bb.th;
    w->c1_b[0] = 0xFF;
    w->c1_b[1] = 0x40;
    w->c1_b[2] = 0;
    w->c1_b[3] = 0x80;
    w->c2_b[0] = 0x80;
    w->c2_b[1] = 0x20;
    w->c2_b[2] = 0;
    w->c2_b[3] = 0;
    return ret;
}