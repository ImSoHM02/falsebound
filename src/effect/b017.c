/* Effect module b017 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

/*
 * b017's two work areas (after the controller at +0x30C): B017Fx (0x13C) drives the guide line, the two bands, the
 * two helices and the halo of the first part (fx_b017_init_a / fx_b017_update_a); B017Fx2 (0xC0, at +0x448) the dome
 * and the two ring sets of the second part (fx_b017_init_b / fx_b017_update_b). The trail work area follows at +0x508.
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

/* The scratch of fx_b017_update_a (the placers and draws see it through their own views). */
typedef struct B017Sc {
    /* 0x000 */ Vec src;
    /* 0x00C */ Vec dst;            /* the target, its height at most 16 */
    /* 0x018 */ Vec dir;
    /* 0x024 */ f32 len;            /* |dir| */
    /* 0x028 */ u8 pad28[0x34 - 0x28];
    /* 0x034 */ Vec line[17];       /* guide line (fx_b017_line_place), moved to view space by fx_b017_line_draw */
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
    /* 0x58 */ s32 prog_a[5];       /* ring pairs (fx_b017_rings_a_place) */
    /* 0x6C */ s32 rate_a;
    /* 0x70 */ f32 kr_a;
    /* 0x74 */ f32 kh_a;
    /* 0x78 */ B017Band ba;
    /* 0x84 */ u8 c1_a[4];
    /* 0x88 */ u8 c2_a[4];
    /* 0x8C */ s32 prog_b[5];       /* ring triples (fx_b017_rings_b_place) */
    /* 0xA0 */ s32 rate_b;
    /* 0xA4 */ f32 kr_b;
    /* 0xA8 */ f32 kh_b;
    /* 0xAC */ B017Band bb;
    /* 0xB8 */ u8 c1_b[4];
    /* 0xBC */ u8 c2_b[4];
} B017Fx2;

/* The scratch of fx_b017_update_b. */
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
struct FxHalo33PlaceR1Work;
struct FxHalo33PlaceR1Scratch;
struct FxHalo33DrawN4Work;
struct FxHalo33DrawN4Scratch;
struct FxRiteBDrawR1Work;
struct FxRiteBDrawR1Scratch;
struct FxRiteWDrawR1Work;
struct FxRiteWDrawR1Scratch;
static void fx_b017_line_place(void* unused, struct B017LPlaceWork* w, struct B017LPlaceScratch* s);
static void fx_b017_line_draw(FxWaveHost230* host, B017Fx* w, B017Sc* s);
static void fx_b017_band_place(void* unused, struct B017BPlaceWork* w, struct B017BPlaceScratch* s);
static void fx_rite_b_draw_r1(FxWaveHost230* host, struct FxRiteBDrawR1Work* w, struct FxRiteBDrawR1Scratch* s);
static void fx_b017_helix_place(void* unused, struct B017WPlaceWork* w, struct B017WPlaceScratch* s);
static void fx_rite_w_draw_r1(FxWaveHost230* host, struct FxRiteWDrawR1Work* w, struct FxRiteWDrawR1Scratch* s);
static void fx_halo33_place_r1(void* unused, struct FxHalo33PlaceR1Work* w, struct FxHalo33PlaceR1Scratch* s);
static void fx_halo33_draw_n4(FxWaveHost230* host, struct FxHalo33DrawN4Work* w, struct FxHalo33DrawN4Scratch* s);
static void fx_trails2p_step(FxTrailHost* host, s32 unused, FxTrailWork* w);
static void fx_b017_update_b(FxWaveCtl* ctl, s32 unused, B017Fx2* w);
static void fx_b017_dome_place(FxWaveCtl* ctl, B017Fx2* w, B017Sc2* s);
static void fx_b017_dome_draw(FxWaveHost230* host, B017Fx2* w, B017Sc2* s);
static void fx_b017_rings_a_place(void* unused, struct B017R1Work* w, struct B017R1Scratch* s);
static void fx_b017_rings_a_draw(FxWaveHost230* host, B017Fx2* w, B017Sc2* s);
static void fx_b017_rings_b_place(void* unused, struct B017R2Work* w, struct B017R2Scratch* s);
static void fx_b017_rings_b_draw(FxWaveHost230* host, B017Fx2* w, B017Sc2* s);


#include "effect/lib/pool_prefix.inc"
#include "effect/lib/rite/fx_b017_init_dead.inc"

#include "effect/lib/line/fx_line_quads.inc" /* @text 0xB9C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xFA0 */
/* @text 0x1200 */
/*
 * One frame of b017's first part: the rite update with the guide line, the two bands,
 * the two helices and the halo. The parts are centred on the source point (the target's height clamped to 16); the
 * effect centre still slides to the target while closing. Stage 0 grows the first band, 1 the first helix, 2 the
 * halo, 4 the line and both bands, 5 the second helix. With `autop` negative the stage follows the frame counter.
 */
static void fx_b017_update_a(FxWaveCtl* ctl, s32 unused, B017Fx* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99000001f, 3.5f, 2 };
    B017Sc sc;
    Vec delta;
    HSD_LightPointDesc desc;
    Vec beam_b;
    Vec beam_a;
    Vec beam_dir;
    Vec rot;
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx local_mtx;
    Mtx rot_mtx;
    GXColor col;
    B017Sc* sc_ptr = &sc;
    s32 fade_c;
    s32 fade_t;
    s32 i;
    f32 len;

    sc_ptr->src = ctl->src;
    ctl->pos = ctl->src;
    sc_ptr->dst = ctl->dst;
    if (16.0f < sc_ptr->dst.y) {
        sc_ptr->dst.y = 16.0f;
    }
    PSVECSubtract(&ctl->dst, &ctl->src, &delta);
    if (FX_STAGE_END <= w->stage) {
        fade_c = w->fade;
        if (fade_c > 0x4000) {
            fade_c = 0x4000;
        }
        ctl->pos.x = ctl->src.x + (delta.x * (f32)fade_c) / 16384.0f;
        ctl->pos.y = ctl->src.y + (delta.y * (f32)fade_c) / 16384.0f;
        ctl->pos.z = ctl->src.z + (delta.z * (f32)fade_c) / 16384.0f;
    }
    PSVECSubtract(&sc_ptr->dst, &sc_ptr->src, &sc_ptr->dir);
    w->center = sc_ptr->src;
    sc_ptr->len = PSVECMag(&sc_ptr->dir);
    beam_a = sc_ptr->src;
    beam_b = sc_ptr->dst;
    PSVECSubtract(&beam_b, &beam_a, &beam_dir);
    len = fx_sqrtf(beam_dir.x * beam_dir.x + beam_dir.z * beam_dir.z);
    ctl->rx = (s32)(32768.0f * fx_atan2(len, beam_dir.y) / 3.1415927f);
    ctl->ry = (s32)(32768.0f * fx_atan2(beam_dir.x, beam_dir.z) / 3.1415927f);
    ctl->rz = 0;
    if (ctl->flags & 1) {
        PSMTXCopy(ctl->base, local_mtx);
        if (ctl->flags & 2) {
            math_mtx_scale_apply(local_mtx, &ctl->scale);
        }
        math_mtx_translate_apply(local_mtx, &ctl->pos);
        PSMTXConcat(ctl->view, local_mtx, ctl->full);
        if (ctl->flags & 4) {
            MTXRotRad(rot_mtx, 'z', 3.1415927f * (f32)ctl->rz / 32768.0f);
            PSMTXConcat(ctl->full, rot_mtx, ctl->full);
        }
    } else {
        PSMTXCopy(ctl->view, view_mtx);
        rot.x = 3.1415927f * (f32)ctl->rx / 32768.0f;
        rot.y = 3.1415927f * (f32)ctl->ry / 32768.0f;
        rot.z = 3.1415927f * (f32)ctl->rz / 32768.0f;
        math_build_srt(srt_mtx, &ctl->scale, &rot, &ctl->pos);
        PSMTXConcat(view_mtx, srt_mtx, ctl->full);
    }
    ctl->flags = 0;
    fx_b017_line_place(ctl, (struct B017LPlaceWork*)w, (struct B017LPlaceScratch*)sc_ptr);
    fx_b017_band_place(ctl, (struct B017BPlaceWork*)w, (struct B017BPlaceScratch*)sc_ptr);
    fx_b017_helix_place(ctl, (struct B017WPlaceWork*)w, (struct B017WPlaceScratch*)sc_ptr);
    fx_halo33_place_r1(ctl, (struct FxHalo33PlaceR1Work*)w, (struct FxHalo33PlaceR1Scratch*)sc_ptr);
    fx_b017_line_draw((FxWaveHost230*)ctl, w, sc_ptr);
    fx_rite_b_draw_r1((FxWaveHost230*)ctl, (struct FxRiteBDrawR1Work*)w, (struct FxRiteBDrawR1Scratch*)sc_ptr);
    fx_rite_w_draw_r1((FxWaveHost230*)ctl, (struct FxRiteWDrawR1Work*)w, (struct FxRiteWDrawR1Scratch*)sc_ptr);
    fx_halo33_draw_n4((FxWaveHost230*)ctl, (struct FxHalo33DrawN4Work*)w,
                      (struct FxHalo33DrawN4Scratch*)sc_ptr);
    if (w->stage < FX_STAGE_DONE) {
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
        } else if (w->stage < FX_STAGE_END) {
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
    if (FX_STAGE_END <= w->stage) {
        fade_c = w->fade;
        fade_t = fade_c;
        if (fade_c >= 0x4000) {
            fade_t = 0x4000;
        }
        w->prog_l += fade_c;
        if (0x8000 < w->prog_l) {
            w->prog_l = 0x8000;
        }
        i = 0x4000 - fade_t;
        w->ra[0] = (w->ra_max * (f32)i) / 16384.0f;
        w->rb[0] = (w->rb_max * (f32)i) / 16384.0f;
        w->ra[1] = w->size * ((w->ra_max * (f32)(fade_t + 0x4000)) / 16384.0f);
        w->rb[1] = w->size * ((w->rb_max * (f32)(fade_t + 0x4000)) / 16384.0f);
        w->wa_w[0] = (w->wamax_w * (f32)i) / 16384.0f;
        w->wb_w[0] = (w->wbmax_w * (f32)i) / 16384.0f;
        w->rad_w[1] = w->size * ((w->rmax_w * (f32)(fade_t + 0x4000)) / 16384.0f);
        w->wa_w[1] = w->size * ((w->wamax_w * (f32)(fade_t + 0x4000)) / 16384.0f);
        w->wb_w[1] = w->size * ((w->wbmax_w * (f32)(fade_t + 0x4000)) / 16384.0f);
        w->wl = (w->wlmax * (f32)i) / 16384.0f;
        if (w->fade >= 0x4000) {
            fade_c = 0x4000 - (w->fade - 0x4000);
            w->amax_w = (w->amax_w_max * fade_c) / 16384;
            w->cb1[3] = (w->cb1_max * fade_c) / 16384;
            w->cb2[3] = (w->cb2_max * fade_c) / 16384;
        }
    }
    if (w->stage >= 5 && w->stage <= FX_STAGE_END) {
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
        if (w->frame >= 0xC8 && w->stage < FX_STAGE_END) {
            w->fade += 0x80;
            w->stage = FX_STAGE_END;
        }
        if (w->stage == FX_STAGE_END) {
            w->fade += 0x10;
        }
    }
    if (0x8000 <= w->fade) {
        w->fade = 0x8000;
        w->stage = FX_STAGE_DONE;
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
 * Places the 17 points of the line from the centre towards the target: point j
 * lags 0x400 behind the one before it; the line sags by sag * sin(2 t). A point whose progress is below 0 is marked
 * not to be drawn.
 */
static void fx_b017_line_place(void* unused, B017LPlaceWork* w, B017LPlaceScratch* s)
{
    s32 j;
    s32 lag_prog;
    s32 progress;
    f32 sag_off;

    lag_prog = w->prog_l;
    for (j = 0; j <= 16; j++, lag_prog -= 0x400) {
        progress = lag_prog;
        if (lag_prog > 0x4000) {
            progress = 0x4000;
        } else if (lag_prog < 0) {
            progress = 0;
            s->live_l[j] = 0;
        }
        sag_off = w->sag * math_sin(progress * 2);
        s->line[j].x = (s->dir.x * (f32)progress) / 16384.0f;
        s->line[j].y = (s->dir.y * (f32)progress) / 16384.0f - sag_off;
        s->line[j].z = (s->dir.z * (f32)progress) / 16384.0f;
        PSVECAdd(&w->center, &s->line[j], &s->line[j]);
    }
}

/* @text 0x1EA8 */
/*
 * Draws b017's guide line: the 17 points are moved to view space (in place), and
 * every segment becomes four bands (fx_line_quads, width wl, outer band factor kl) that continue the previous
 * segment's edge: the inner bands from colour 2 to colour 1, the outer ones from nothing to colour 2. The line fades
 * in over its first segment and out over its last.
 */
static void fx_b017_line_draw(FxWaveHost230* host, B017Fx* w, B017Sc* s)
{
    FxLineOut cur;
    FxLineOut prev;
    f32 depth[17];
    FxQuadCP q;
    FxProjSlot tmpx;
    GfxPrim dead;
    f32 seg_depth[2];
    s32 k;
    s32 m;
    GfxOT* ot;
    u8 alpha1_start;
    u8 alpha1_end;
    u8 alpha2_start;
    u8 alpha2_end;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (k = 0; k <= 16; k++) {
        math_world_to_view(&s->line[k], host->view, &tmpx.pos, &depth[k]);
        s->line[k] = tmpx.pos;
    }
    for (k = 0; k < 16; k++) {
        alpha1_start = w->cl1[3];
        alpha1_end = w->cl1[3];
        alpha2_start = w->cl2[3];
        alpha2_end = w->cl2[3];
        if (k == 0) {
            alpha1_start = 0;
            alpha2_start = 0;
        } else if (k + 1 == 16) {
            alpha1_end = 0;
            alpha2_end = 0;
        }
        seg_depth[0] = depth[k];
        seg_depth[1] = depth[k + 1];
        fx_line_quads(cur.v, s->line[k], s->line[k + 1], seg_depth, w->wl, w->wl, w->kl);
        for (m = 0; m < 4; m++) {
            switch (m) {
            case 0:
            case 1:
                q.v[0].color.r = w->cl2[0];
                q.v[0].color.g = w->cl2[1];
                q.v[0].color.b = w->cl2[2];
                q.v[0].color.a = alpha2_start;
                q.v[1].color.r = w->cl1[0];
                q.v[1].color.g = w->cl1[1];
                q.v[1].color.b = w->cl1[2];
                q.v[1].color.a = alpha1_start;
                q.v[2].color.r = w->cl1[0];
                q.v[2].color.g = w->cl1[1];
                q.v[2].color.b = w->cl1[2];
                q.v[2].color.a = alpha1_end;
                q.v[3].color.r = w->cl2[0];
                q.v[3].color.g = w->cl2[1];
                q.v[3].color.b = w->cl2[2];
                q.v[3].color.a = alpha2_end;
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
                q.v[1].color.a = alpha2_start;
                q.v[2].color.r = w->cl2[0];
                q.v[2].color.g = w->cl2[1];
                q.v[2].color.b = w->cl2[2];
                q.v[2].color.a = alpha2_end;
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
            gfx_submit(&q.hdr, ot, (u32)(4.0f * seg_depth[0]));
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
 * Places the two bands of b017: band 0 at the far end of the line, band 1 at its
 * start, each with two circles of 25 points (radius ra/rb, times amp and turned by ph on odd frames).
 */
static void fx_b017_band_place(void* unused, B017BPlaceWork* w, B017BPlaceScratch* s)
{
    s32 i;
    s32 off;
    s32 j;
    s32 k;
    s32 angle;
    f32 radius;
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
                radius = w->ra[i] * amp;
            } else {
                radius = w->rb[i] * amp;
            }
            for (k = 0; k <= 24; k++) {
                angle = off + (k * 0x10000) / 24;
                s->sin_b[i][j][k] = radius * math_sin(angle);
                s->cos_b[i][j][k] = radius * math_sin(angle + 0x4000);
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
    /* 0x034 */ Vec line0;            /* first and last point of the line (fx_b017_line_place) */
    /* 0x040 */ u8 pad40[0xF4 - 0x40];
    /* 0x0F4 */ Vec line16;
    /* 0x100 */ u8 pad100[0x144 - 0x100];
    /* 0x144 */ Vec org_w[2];
    /* 0x15C */ Vec helix_w[2][48];
    /* 0x5DC */ s32 live_w[2];
    /* 0x5E4 */ u8 alpha_w[2];
} B017WPlaceScratch;

/*
 * Places the two helices of b017: 48 points each, round the far end of the line
 * (helix 0) or its start (helix 1). The second angle turns at a quarter of the spin.
 * The fx_helix64_place form: running point counter `pt_seed` from 7 over both helices, radius computed inside the
 * point loop.
 */
static void fx_b017_helix_place(void* unused, B017WPlaceWork* w, B017WPlaceScratch* s)
{
    s32 turn_a;
    s32 turn_b;
    s32 i;
    s32 k;
    s32 progress;
    s32 pt_seed;
    f32 radius_w;
    f32 pt_y;
    f32 pt_xz;
    f32 radius;

    turn_b = w->spin_w / 4 * w->frame;
    turn_a = w->spin_w * w->frame;
    pt_seed = 7;
    for (i = 0; i < 2; i++) {
        if (w->frame % 2 != 0) {
            radius_w = w->rad_w[i];
        } else {
            radius_w = 1.05f * w->rad_w[i];
        }
        progress = w->prog_w[i];
        if (progress < 0) {
            progress = 0;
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
            radius = (radius_w * (f32)progress) / 16384.0f;
            pt_y = radius * math_sin(turn_a + pt_seed * 0x6385);
            pt_xz = radius * math_sin(turn_a + pt_seed * 0x6385 + 0x4000);
            s->helix_w[i][k].x = pt_xz * math_sin(turn_b + pt_seed * 0x9364);
            s->helix_w[i][k].y = pt_y;
            s->helix_w[i][k].z = pt_xz * math_sin(turn_b + pt_seed * 0x9364 + 0x4000);
            PSVECAdd(&s->org_w[i], &s->helix_w[i][k], &s->helix_w[i][k]);
            pt_seed++;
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

struct FxTrailsPlaceR1Scratch;
static void fx_trails_place_r1(FxTrailHost* host, FxTrailWork* w, struct FxTrailsPlaceR1Scratch* s);
static void fx_trails2p_draw(FxTrailHost* host, FxTrailWork* w, B017TrailScratch* sc);

#include "effect/lib/trail/fx_trail_init_lib.inc"
#include "effect/lib/rite/fx_b017_init_b_dead.inc"
/* One frame of the two-point trails. */
static void fx_trails2p_step(FxTrailHost* host, s32 unused, FxTrailWork* w)
{
    B017TrailScratch sc;
    s32 lap_end;
    s32 done;
    s32 i;
    s32 progress;

    done = 0;
    lap_end = w->step + 0x4000;
    w->center = host->pos;
    fx_trails_place_r1(host, w, (struct FxTrailsPlaceR1Scratch*)&sc);
    fx_trails2p_draw(host, w, &sc);
    for (i = 0; i < 128; i++) {
        w->prog[i] += w->tick * w->speed + w->base;
        progress = w->prog[i];
        if (lap_end < progress) {
            if (w->mode == 0xFFFF) {
                w->prog[i] = lap_end;
                done++;
                w->laps[i]++;
            } else {
                w->prog[i] = progress - lap_end;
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
 * Draws the two-point trails: fx_trails_draw with one ribbon quad per trail
 * (texture v from 0 to 1), from colour A with the first point's alpha to colour B with the second's.
 */
static void fx_trails2p_draw(FxTrailHost* host, FxTrailWork* w, B017TrailScratch* sc)
{
    GfxOT* ot;
    struct {
        GfxPrim hdr;
        FxVtx v[4];
        u8 pad[8];
    } q;
    FxVec4 corners;
    FxVec4 prev_corners;
    FxPrim1 dead;
    Vec ends[2];
    Vec end_a;
    Vec end_b;
    Vec seg;
    Vec side_b;
    Vec side_a;
    Vec dir_b;
    Vec dir_a;
    Vec eye_b;
    Vec eye_a;
    Vec eye;
    f32 depth[2];
    s32 e;
    s32 k;
    f32 u_a;
    f32 width;
    f32 step = 1.0f;
    u8 r0, g0, b0, a0, r1, g1, b1, a1;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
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
            u_a = step * (f32)k;
            q.v[0].uv.u = 0.0f;
            q.v[0].uv.v = u_a;
            q.v[1].uv.u = 1.0f;
            q.v[1].uv.v = u_a;
            q.v[2].uv.u = 1.0f;
            q.v[2].uv.v = u_a + step;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = u_a + step;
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
            math_world_to_view(&sc->pos[e][k], host->view, &dead.pos, &depth[0]);
            ends[0] = sc->pos[e][k];
            math_world_to_view(&sc->pos[e][k + 1], host->view, &dead.pos, &depth[1]);
            ends[1] = sc->pos[e][k + 1];
            width = w->width;
            prev_corners = corners;
            end_b = ends[1];
            end_a = ends[0];
            cam_get_eye(-1, &eye);
            PSVECSubtract(&end_a, &eye, &eye_a);
            PSVECSubtract(&end_b, &eye, &eye_b);
            PSVECSubtract(&end_a, &end_b, &seg);
            PSVECCrossProduct(&eye_a, &seg, &dir_a);
            PSVECNormalize(&dir_a, &dir_a);
            PSVECCrossProduct(&eye_b, &seg, &dir_b);
            PSVECNormalize(&dir_b, &dir_b);
            PSVECScale(&dir_a, &side_a, width);
            PSVECScale(&dir_b, &side_b, width);
            PSVECAdd(&end_a, &side_a, &corners.v[0]);
            PSVECSubtract(&end_a, &side_a, &corners.v[1]);
            PSVECSubtract(&end_b, &side_b, &corners.v[2]);
            PSVECAdd(&end_b, &side_b, &corners.v[3]);
            if (depth[1] > depth[0]) {
                depth[0] = depth[1];
            }
            if (k == 0) {
                q.v[0].pos = corners.v[0];
                q.v[1].pos = corners.v[1];
                q.v[2].pos = corners.v[2];
                q.v[3].pos = corners.v[3];
            } else if (sc->live[e][k - 1] == 0) {
                q.v[0].pos = corners.v[0];
                q.v[1].pos = corners.v[1];
                q.v[2].pos = corners.v[2];
                q.v[3].pos = corners.v[3];
            } else {
                q.v[0].pos = prev_corners.v[3];
                q.v[1].pos = prev_corners.v[2];
                q.v[2].pos = corners.v[2];
                q.v[3].pos = corners.v[3];
            }
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
}
/* @text 0x3B5C */
/*
 * One frame of b017's second part: centred on the target at ground height, it places
 * and draws the dome and the two ring sets. Until closing the dome grows and the rings run outwards, wrapping; while
 * closing the dome fades out and every ring runs to its end. When all three are done the part is done.
 */
static void fx_b017_update_b(FxWaveCtl* ctl, s32 unused, B017Fx2* w)
{
    B017Sc2 sc;
    s32 done;
    s32 n;
    s32 i;
    s32 alpha_1;
    s32 alpha_2;
    s32 faded;

    done = 0;
    faded = 0;
    w->center = ctl->dst;
    w->center.y = 0.0f;
    fx_b017_dome_place(ctl, w, &sc);
    fx_b017_rings_a_place(ctl, (struct B017R1Work*)w, (struct B017R1Scratch*)&sc);
    fx_b017_rings_b_place(ctl, (struct B017R2Work*)w, (struct B017R2Scratch*)&sc);
    fx_b017_dome_draw((FxWaveHost230*)ctl, w, &sc);
    fx_b017_rings_a_draw((FxWaveHost230*)ctl, w, &sc);
    fx_b017_rings_b_draw((FxWaveHost230*)ctl, w, &sc);
    if (w->stage < FX_STAGE_END) {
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
        alpha_1 = w->c1[3];
        alpha_2 = w->c2[3];
        alpha_1 -= 4;
        if (alpha_1 <= 0) {
            alpha_1 = 0;
            faded = 1;
        }
        alpha_2 -= 4;
        if (alpha_2 <= 0) {
            alpha_2 = 0;
            faded++;
        }
        w->c1[3] = alpha_1;
        w->c2[3] = alpha_2;
        if (faded == 2) {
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
        w->stage = FX_STAGE_DONE;
    }
    w->frame++;
}
/* @text 0x3FB4 */
/*
 * Places b017's dome: 17 x 17 points of a half sphere (radius rmax * t, 1.01 times
 * that on odd frames), raised by hmax * t round the centre (t the dome's progress).
 */
static void fx_b017_dome_place(FxWaveCtl* ctl, B017Fx2* w, B017Sc2* s)
{
    s32 progress;
    s32 j;
    s32 k;
    s32 lat_angle;
    s32 lon_angle;
    f32 ring_y;
    f32 ring_r;
    f32 radius;
    f32 height;

    progress = w->prog;
    if (progress > 0x4000) {
        progress = 0x4000;
    }
    if (progress < 0) {
        progress = 0;
    }
    radius = (w->rmax * (f32)progress) / 16384.0f;
    if (w->frame % 2 != 0) {
        radius *= 1.01f;
    }
    height = (w->hmax * (f32)progress) / 16384.0f;
    for (j = 0; j <= 16; j++) {
        lat_angle = (j * 0x8000) / 16;
        ring_y = radius * math_sin(lat_angle + 0x4000);
        ring_r = radius * math_sin(lat_angle);
        for (k = 0; k <= 16; k++) {
            lon_angle = (k * 0x10000) / 16;
            s->dome[j][k].x = ring_r * math_sin(lon_angle);
            s->dome[j][k].y = ring_y + height;
            s->dome[j][k].z = ring_r * math_sin(lon_angle + 0x4000);
            PSVECAdd(&w->center, &s->dome[j][k], &s->dome[j][k]);
        }
    }
}
/* @text 0x4174 */
/*
 * Draws b017's dome: 16 x 16 textured quads, colour 1 on the lower edge and colour 2
 * on the upper. Each quad is drawn twice, the second time with the texture mirrored and shifted by (ou, ov).
 */
static void fx_b017_dome_draw(FxWaveHost230* host, B017Fx2* w, B017Sc2* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth[2];
    s32 j;
    s32 k;
    GfxOT* ot;
    s16 tsu;
    s16 tsv;
    s16 cell_u;
    s16 cell_v;
    s16 mirror_u;
    s16 mirror_v;
    s16 u_pos;
    s32 u_end;
    s32 v_end;
    s32 v_pos2;
    s32 v_end2;
    s16 v_pos;
    s32 u_pos2;
    s32 u_end2;

    ot = gfx_get_ot();
    tsu = w->bd.su * w->frame;
    tsv = w->bd.sv * w->frame;
    cell_u = w->bd.du;
    cell_v = w->bd.dv;
    mirror_u = w->ou;
    mirror_v = w->ov;
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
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
        v_pos = j * w->bd.dv - tsv;
        v_pos2 = (s16)((j + 1) * w->bd.dv - tsv);
        v_pos2 += mirror_v;
        v_end2 = cell_v + v_pos2;
        v_end = v_pos + cell_v;
        for (k = 0; k < 16; k++) {
            u_pos = tsu + k * w->bd.du;
            u_end = u_pos + cell_u;
            q.q.v[0].uv.u = (f32)u_pos / (f32)w->bd.tw;
            q.q.v[0].uv.v = (f32)v_pos / (f32)w->bd.th;
            q.q.v[1].uv.u = (f32)u_end / (f32)w->bd.tw;
            q.q.v[1].uv.v = (f32)v_pos / (f32)w->bd.th;
            q.q.v[2].uv.u = (f32)u_end / (f32)w->bd.tw;
            q.q.v[2].uv.v = (f32)v_end / (f32)w->bd.th;
            q.q.v[3].uv.u = (f32)u_pos / (f32)w->bd.tw;
            q.q.v[3].uv.v = (f32)v_end / (f32)w->bd.th;
            pts[0] = s->dome[j][k];
            pts[1] = s->dome[j][k + 1];
            pts[2] = s->dome[j + 1][k + 1];
            pts[3] = s->dome[j + 1][k];
            math_prim_to_view(pts, host->view, &q.q.hdr, depth);
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
            u_pos2 = (s16)(k * w->bd.du - tsu);
            u_pos2 += mirror_u;
            u_end2 = cell_u + u_pos2;
            q.q.v[0].uv.u = (f32)u_pos2 / (f32)w->bd.tw;
            q.q.v[0].uv.v = (f32)v_pos2 / (f32)w->bd.th;
            q.q.v[1].uv.u = (f32)u_end2 / (f32)w->bd.tw;
            q.q.v[1].uv.v = (f32)v_pos2 / (f32)w->bd.th;
            q.q.v[2].uv.u = (f32)u_end2 / (f32)w->bd.tw;
            q.q.v[2].uv.v = (f32)v_end2 / (f32)w->bd.th;
            q.q.v[3].uv.u = (f32)u_pos2 / (f32)w->bd.tw;
            q.q.v[3].uv.v = (f32)v_end2 / (f32)w->bd.th;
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
 * Places five ring pairs round the centre: ring i has a flat circle of
 * radius kr * t and a raised one of 1.2 times that radius at the height kh * t (t its progress). Each circle is a
 * half turn of 9 points. The two alphas fade over the second half of the progress.
 */
static void fx_b017_rings_a_place(void* unused, B017R1Work* w, B017R1Scratch* s)
{
    s32 j;
    s32 i;
    s32 k;
    s32 angle;
    s32 fade_left;
    s32 progress;
    f32 radius_1;
    f32 radius;
    f32 ring_y;
    f32 radius_0;
    f32 height;

    for (i = 0; i < 5; i++) {
        progress = w->prog[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        }
        if (progress < 0) {
            progress = 0;
        }
        radius_0 = (w->kr * (f32)progress) / 16384.0f;
        radius_1 = 1.2f * radius_0;
        height = (w->kh * (f32)progress) / 16384.0f;
        for (j = 0; j < 2; j++) {
            if (j == 0) {
                radius = radius_0;
                ring_y = 0.0f;
            } else {
                ring_y = height;
                radius = radius_1;
            }
            for (k = 0; k <= 8; k++) {
                angle = (k * 0x8000) / 8;
                s->ring[i][j][k].x = radius * math_sin(angle);
                s->ring[i][j][k].y = ring_y;
                s->ring[i][j][k].z = radius * math_sin(angle + 0x4000);
                PSVECAdd(&w->center, &s->ring[i][j][k], &s->ring[i][j][k]);
            }
        }
        if (progress < 0x2000) {
            s->alpha[i][0] = w->a0;
            s->alpha[i][1] = w->a1;
        } else {
            fade_left = 0x4000 - progress;
            s->alpha[i][0] = (w->a0 * fade_left) / 8192;
            s->alpha[i][1] = (w->a1 * fade_left) / 8192;
        }
    }
}

/* @text 0x4934 */
/*
 * Draws b017's ring pairs: for every ring whose progress is in (0, 0x4000), the
 * band between its flat and its raised circle as 8 textured quads (colour 1 below, colour 2 above, with the ring's
 * alphas), each drawn twice, the second time with the texture mirrored.
 */
static void fx_b017_rings_a_draw(FxWaveHost230* host, B017Fx2* w, B017Sc2* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth[2];
    s32 cell;
    s32 i;
    s32 k;
    GfxOT* ot;
    s16 tsu;
    s16 tsv;
    s16 cell_u;
    s16 cell_v;
    s16 u_pos;
    s32 u_end;
    s32 v_pos;
    s32 v_end;
    s32 v_pos2;
    s32 v_end2;
    u8 cg;
    u8 cr;
    u8 ca;

    ot = gfx_get_ot();
    tsu = w->ba.su * w->frame;
    tsv = w->ba.sv * w->frame;
    cell_u = w->ba.du;
    cell_v = w->ba.dv;
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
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
            v_pos = i * w->ba.dv - tsv;
            v_pos2 = (i + 1) * w->ba.dv - tsv;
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
            v_end = (s16)v_pos + cell_v;
            v_end2 = cell_v + (s16)v_pos2;
            for (k = 0; k < 8; k++) {
                cell = k + i + 1;
                u_pos = tsu + w->ba.du * cell;
                u_end = u_pos + cell_u;
                q.q.v[0].uv.u = (f32)u_pos / (f32)w->ba.tw;
                q.q.v[0].uv.v = (f32)(s16)v_pos / (f32)w->ba.th;
                q.q.v[1].uv.u = (f32)u_end / (f32)w->ba.tw;
                q.q.v[1].uv.v = (f32)(s16)v_pos / (f32)w->ba.th;
                q.q.v[2].uv.u = (f32)u_end / (f32)w->ba.tw;
                q.q.v[2].uv.v = (f32)v_end / (f32)w->ba.th;
                q.q.v[3].uv.u = (f32)u_pos / (f32)w->ba.tw;
                q.q.v[3].uv.v = (f32)v_end / (f32)w->ba.th;
                pts[0] = s->ring_a[i][0][k];
                pts[1] = s->ring_a[i][0][k + 1];
                pts[2] = s->ring_a[i][1][k + 1];
                pts[3] = s->ring_a[i][1][k];
                math_prim_to_view(pts, host->view, &q.q.hdr, depth);
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
                u_pos = w->ba.du * cell - tsu;
                u_end = cell_u + u_pos;
                q.q.v[0].uv.u = (f32)u_pos / (f32)w->ba.tw;
                q.q.v[0].uv.v = (f32)(s16)v_pos2 / (f32)w->ba.th;
                q.q.v[1].uv.u = (f32)u_end / (f32)w->ba.tw;
                q.q.v[1].uv.v = (f32)(s16)v_pos2 / (f32)w->ba.th;
                q.q.v[2].uv.u = (f32)u_end / (f32)w->ba.tw;
                q.q.v[2].uv.v = (f32)v_end2 / (f32)w->ba.th;
                q.q.v[3].uv.u = (f32)u_pos / (f32)w->ba.tw;
                q.q.v[3].uv.v = (f32)v_end2 / (f32)w->ba.th;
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
 * Places five flat ring triples round the centre: circles of 0.6, 1 and 1.4
 * times kr * t (17 points each, t the ring's progress). The two alphas fade over the second half of the progress.
 */
static void fx_b017_rings_b_place(void* unused, B017R2Work* w, B017R2Scratch* s)
{
    s32 i;
    s32 j;
    s32 k;
    s32 angle;
    s32 progress;
    s32 fade_left;
    f32 radius_in;
    f32 radius_out;
    f32 radius;
    f32 ring_y;
    f32 radius_mid;

    for (i = 0; i < 5; i++) {
        progress = w->prog[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        }
        if (progress < 0) {
            progress = 0;
        }
        radius_mid = (w->kr * (f32)progress) / 16384.0f;
        radius_in = 0.6f * radius_mid;
        radius_out = 1.4f * radius_mid;
        for (j = 0; j <= 2; j++) {
            if (j == 0) {
                radius = radius_in;
                ring_y = 0.0f;
            } else if (j == 1) {
                radius = radius_mid;
                ring_y = 0.0f;
            } else {
                ring_y = 0.0f;
                radius = radius_out;
            }
            for (k = 0; k <= 16; k++) {
                angle = (k * 0x10000) / 16;
                s->ring[i][j][k].x = radius * math_sin(angle);
                s->ring[i][j][k].y = ring_y;
                s->ring[i][j][k].z = radius * math_sin(angle + 0x4000);
                PSVECAdd(&w->center, &s->ring[i][j][k], &s->ring[i][j][k]);
            }
        }
        if (progress < 0x2000) {
            s->alpha[i][0] = w->a0;
            s->alpha[i][1] = w->a1;
        } else {
            fade_left = 0x4000 - progress;
            s->alpha[i][0] = (w->a0 * fade_left) / 8192;
            s->alpha[i][1] = (w->a1 * fade_left) / 8192;
        }
    }
}
/* @text 0x5130 */
/*
 * Draws b017's ring triples: for every ring whose progress is in (0, 0x4000), the
 * two bands between its three circles as 16 textured quads each, the inner band from colour 2 to colour 1, the outer
 * one from colour 1 to colour 2 (with the ring's alphas).
 */
static void fx_b017_rings_b_draw(FxWaveHost230* host, B017Fx2* w, B017Sc2* s)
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
    s16 cell_u;
    s16 cell_v;
    s16 u_pos;
    s32 u_end;
    s16 v_pos;
    s32 v_end;

    ot = gfx_get_ot();
    tsu = w->bb.su * w->frame;
    tsv = w->bb.sv * w->frame;
    cell_u = w->bb.du;
    cell_v = w->bb.dv;
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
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
                v_pos = w->bb.dv * (j + i) - tsv;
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
                v_end = v_pos + cell_v;
                for (k = 0; k < 16; k++) {
                    u_pos = tsu + w->bb.du * (k + i + 1);
                    u_end = u_pos + cell_u;
                    q.q.v[0].uv.u = (f32)u_pos / (f32)w->bb.tw;
                    q.q.v[0].uv.v = (f32)v_pos / (f32)w->bb.th;
                    q.q.v[1].uv.u = (f32)u_end / (f32)w->bb.tw;
                    q.q.v[1].uv.v = (f32)v_pos / (f32)w->bb.th;
                    q.q.v[2].uv.u = (f32)u_end / (f32)w->bb.tw;
                    q.q.v[2].uv.v = (f32)v_end / (f32)w->bb.th;
                    q.q.v[3].uv.u = (f32)u_pos / (f32)w->bb.tw;
                    q.q.v[3].uv.v = (f32)v_end / (f32)w->bb.th;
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
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
static s32 fx_trail_init_b017(void* unused0, s32 unused1, FxTrailWork* w);
static s32 fx_b017_init_a(FxWaveCtl* ctl, s32 unused, B017Fx* w);
static s32 fx_b017_init_b(FxWaveCtl* ctl, s32 unused, B017Fx2* w);
/* @text 0x30 _unresolved (size 0x418) */
s32 _unresolved(B017Host* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    B017Fx* part_a = &w->fx;
    B017Fx2* part_b = (B017Fx2*)(part_a + 1);
    FxTrailWork* trails = (FxTrailWork*)(part_b + 1);
    Vec dir;
    s32 tgt_model;
    s32 src_model;
    s32 ret;

    if (cmd >= 0) {
        fx_trail_init_b017(w, cmd, trails);
        fx_b017_init_a(&w->ctl, cmd, part_a);
        fx_b017_init_b(&w->ctl, cmd, part_b);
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
    tgt_model = effect_get_arg_c();
    src_model = effect_get_arg_b();
    battle_model_attach_pos(tgt_model, 0, &w->ctl.src);
    battle_model_attach_pos(src_model, 0, &w->ctl.p2);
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
    if (trails->mode < 0x10000) {
        fx_trails2p_step((FxTrailHost*)w, cmd, trails);
    }
    if (w->ctl.done >= 0) {
        fx_b017_update_a(&w->ctl, cmd, part_a);
    }
    if (part_a->stage >= 5) {
        fx_b017_update_b(&w->ctl, cmd, part_b);
    }
    if (w->ctl.frame >= 0x1E && trails->mode < 0xFFFF) {
        trails->mode = 0xFFFF;
    }
    if (w->ctl.frame >= 0x20 && part_a->stage < 1) {
        part_a->stage = 1;
    }
    if (w->ctl.frame >= 0x21 && part_a->stage < 2) {
        part_a->stage = 2;
    }
    if (w->ctl.frame >= 0x44 && part_a->stage < 4) {
        part_a->stage = 4;
    }
    if (w->ctl.frame >= 0xC8 && part_a->stage < FX_STAGE_END) {
        part_a->stage = FX_STAGE_END;
        part_b->stage = FX_STAGE_END;
    }
    if (FX_STAGE_END <= part_a->stage) {
        if (part_a->fade < 0x4000) {
            part_a->fade += 0x400;
        } else {
            part_a->fade += 0x300;
        }
        if (0x8000 <= part_a->fade) {
            part_a->fade = 0x8000;
        }
    }
    if (part_a->stage == FX_STAGE_DONE && part_b->stage == FX_STAGE_DONE) {
        w->ctl.done = FX_STAGE_DONE;
        w->ctl.running = 0;
    }
    if (w->ctl.frame > 0x1F4) {
        w->ctl.done = FX_STAGE_DONE;
        w->ctl.running = 0;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (w->ctl.done != FX_STAGE_DONE) {
        ret = 0;
    }
    return ret;
}

/* @text 0x448 fx_trail_init_b017 (size 0x1FC) */

#define FXTI_NAME fx_trail_init_b017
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
/* Start state of b017's first part: the guide line, bands, helices, halo and light. */
static s32 fx_b017_init_a(FxWaveCtl* ctl, s32 unused, B017Fx* w)
{
    s32 ret;
    s32 i;

    w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x31);
    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 2);
    if (w->tex0 != NULL && w->tex != NULL && w->tex2 != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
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
/* Start state of b017's second part: the dome and the two ring sets. */
static s32 fx_b017_init_b(FxWaveCtl* ctl, s32 unused, B017Fx2* w)
{
    s32 ret;

    w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    if (w->tex0 != NULL && w->tex != NULL && w->tex2 != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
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