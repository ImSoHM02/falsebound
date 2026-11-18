/* Effect module z042 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxslifer.h>

/*
 * Effect module z042 (the special attack of Aqua Madoor, Kairyu-Shin and Octoberser): the camera is moved to a fixed
 * place beside the field (mirrored when the source stands on the negative z side), a water surface and a sloping sheet
 * of water rise, sprays of drops circle on the sheet, and at stage 5 a screen-space wall of water with rising drops
 * flashes over the screen. The camera goes back when the effect ends.
 *
 * The work area (FxZ042Work, +0x30C of the controller FxSlfCtl) and the update's scratch (FxZ042Scratch) are built at
 * run time (not file images). Only the fields the module's own bodies use are named; the shared body
 * fx_vz069_water_draw_z042 sees the same areas through its own view.
 */
typedef struct FxZ042Work {
    /* 0x000 */ GameTexBuf* tex[6];    /* 0x15, 0x2C, 0x15, 0x15, 0x12, 0x28 */
    /* 0x018 */ f32 depth;             /* the nearest depth of the sheet (reset every frame) */
    /* 0x01C */ Vec int0;              /* the camera's interest and eye at the start (put back at the end) */
    /* 0x028 */ Vec interest;
    /* 0x034 */ Vec eye0;
    /* 0x040 */ Vec eye;
    /* 0x04C */ Vec path[6];           /* the target points (first frame) */
    /* 0x094 */ u8 pad94[0xA0 - 0x94];
    /* 0x0A0 */ s32 frame;
    /* 0x0A4 */ s32 fade;              /* the wall's level (stage 5..7), then the closing (stage 0xFFFF, to 0x8000) */
    /* 0x0A8 */ s32 stage;             /* 1 water, 5 wall, 6/7 wall up, 0xFFFF closing, 0x10000 over */
    /* 0x0AC */ s32 kac;
    /* 0x0B0 */ f32 kb0;
    /* 0x0B4 */ s32 rise;              /* grows by 0x100 a frame from stage 1 */
    /* 0x0B8 */ f32 base_y;
    /* 0x0BC */ s32 wseed_x;
    /* 0x0C0 */ s32 wseed_z;
    /* 0x0C4 */ u8 wcol[3];            /* the water surface (fx_vz069_water_draw_z042) */
    /* 0x0C7 */ u8 wlv[2];             /* its alpha and wave amplitude */
    /* 0x0C9 */ u8 wcol2[3];           /* the screen-copy layer */
    /* 0x0CC */ u8 wlv2[2];
    /* 0x0CE */ u8 padce[2];
    /* 0x0D0 */ f32 kd0;
    /* 0x0D4 */ s32 wfade;             /* the water's level (up to stage 5, then down) */
    /* 0x0D8 */ s32 drop;              /* how far the sheet's top edge has fallen */
    /* 0x0DC */ s32 col0;              /* the sheet: flat up to column col0, sloping to col1, then curling */
    /* 0x0E0 */ s32 col1;
    /* 0x0E4 */ s32 curl;
    /* 0x0E8 */ s32 seed_rate;
    /* 0x0EC */ f32 lift;
    /* 0x0F0 */ f32 bend;
    /* 0x0F4 */ s32 seed_row;
    /* 0x0F8 */ s32 seed_pt;
    /* 0x0FC */ s32 kfc;
    /* 0x100 */ u8 ca[5];              /* the sheet's colours (rgb, alpha, alpha amplitude): flat part A and B layer, */
    /* 0x105 */ u8 cb[5];              /* then the colours the first row blends to across the slope */
    /* 0x10A */ u8 ca1[5];
    /* 0x10F */ u8 cb1[5];
    /* 0x114 */ s16 tex_w;
    /* 0x116 */ s16 tex_h;
    /* 0x118 */ f32 u0;                /* the sheet texture's scroll: origin, size and speed per frame */
    /* 0x11C */ f32 v0;
    /* 0x120 */ f32 du;
    /* 0x124 */ f32 dv;
    /* 0x128 */ f32 su;
    /* 0x12C */ f32 sv;
    /* 0x130 */ f32 k130;
    /* 0x134 */ s32 rprog[16];         /* the drop rings on the sheet (fx_z042_drop_rings_place) */
    /* 0x174 */ s32 rrate;
    /* 0x178 */ f32 rr_amp;
    /* 0x17C */ f32 rr_base;
    /* 0x180 */ f32 rs_amp;
    /* 0x184 */ f32 rs_base;
    /* 0x188 */ f32 k188;
    /* 0x18C */ f32 k18c;
    /* 0x190 */ s16 h190[6];
    /* 0x19C */ u8 rcol[3];
    /* 0x19F */ u8 ramax;
    /* 0x1A0 */ s32 gseed_x;           /* the wall's grid wobble per frame */
    /* 0x1A4 */ s32 gseed_y;
    /* 0x1A8 */ u8 gcol_a[3];          /* the wall (fx_z042_wall_draw) */
    /* 0x1AB */ u8 galpha;
    /* 0x1AC */ u8 gamax;
    /* 0x1AD */ u8 c1ad;
    /* 0x1AE */ u8 gcol_b[3];
    /* 0x1B1 */ u8 pad1b1[3];
    /* 0x1B4 */ f32 k1b4;
    /* 0x1B8 */ s32 mprog[80];         /* the rising drops of the wall (fx_z042_rise_place) */
    /* 0x2F8 */ s32 mrate;
    /* 0x2FC */ f32 mr_amp;
    /* 0x300 */ f32 mr_base;
    /* 0x304 */ f32 ms_amp;
    /* 0x308 */ f32 ms_base;
    /* 0x30C */ u8 mcol[3];
    /* 0x30F */ u8 malpha;
    /* 0x310 */ u8 mamax;
    /* 0x311 */ u8 c311;
} FxZ042Work; /* size 0x314 */

/* The update's scratch (at +0x10 of its stack frame). */
typedef struct FxZ042Scratch {
    /* 0x0000 */ Vec grid[17][17];     /* the water surface (fx_vz069_water_place_z042) */
    /* 0x0D8C */ Vec grid2[17][17];
    /* 0x1B18 */ u8 galpha[17][17];
    /* 0x1C39 */ u8 galpha2[17][17];
    /* 0x1D5A */ u8 lv[4];             /* wlv and wlv2 times the water's level */
    /* 0x1D5E */ u8 pad1d5e[2];
    /* 0x1D60 */ Vec sheet[17][17];    /* the sloping sheet (fx_z042_sheet_place) */
    /* 0x2AEC */ Vec sheet2[17][17];
    /* 0x3878 */ u8 sa[17][17];
    /* 0x3999 */ u8 sb[17][17];
    /* 0x3ABA */ u8 slv[4];            /* ca[3], ca[4], cb[3], cb[4] faded in by rise */
    /* 0x3ABE */ u8 scol_a[3][17];     /* per column */
    /* 0x3AF1 */ u8 pad3af1[17];
    /* 0x3B02 */ u8 scol_b[3][17];
    /* 0x3B35 */ u8 pad3b35[0x3C38 - 0x3B35];
    /* 0x3C38 */ Vec rpts[17][16];     /* the drop rings (fx_z042_drop_rings_place) */
    /* 0x48F8 */ Vec rpts2[17][16];
    /* 0x55B8 */ f32 rsize[17][16];
    /* 0x59F8 */ u8 pad59f8[0x5B08 - 0x59F8];
    /* 0x5B08 */ u8 ralpha;
    /* 0x5B09 */ u8 pad5b09[3];
    /* 0x5B0C */ Vec wall[17][17];     /* the wall on the screen plane (fx_z042_wall_place) */
    /* 0x6898 */ Vec wall2[17][17];
    /* 0x7624 */ u8 pad7624[4];
    /* 0x7628 */ Vec mpts[80];         /* the rising drops (fx_z042_rise_place) */
    /* 0x79E8 */ f32 msize[80];
    /* 0x7B28 */ u8 pad7b28[0x7B88 - 0x7B28];
} FxZ042Scratch;

struct FxVz069WaterDrawZ042Work;
struct FxVz069WaterDrawZ042Scratch;

static s32 fx_z042_init(FxSlfCtl* ctl, s32 cmd, FxZ042Work* w);
static void fx_z042_step(FxSlfCtl* ctl, s32 cmd, FxZ042Work* w);
static void fx_z042_sheet_place(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s);
static void fx_z042_sheet_draw(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s);
static void fx_z042_drop_rings_place(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s);
static void fx_z042_drop_rings_draw(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s);
static void fx_z042_wall_place(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s);
static void fx_z042_wall_draw(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s);
static void fx_z042_rise_place(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s);
static void fx_z042_rise_draw(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s);
static void fx_vz069_water_place_z042(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s);
static void fx_vz069_water_draw_z042(FxOrbView* view3d, struct FxVz069WaterDrawZ042Work* w,
                                     struct FxVz069WaterDrawZ042Scratch* s);

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved: defined at the end of the file */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x5D4 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x770 */
#include "effect/lib/prim/fx_quad_screen_uv2.inc" /* @text 0xAEC */
/* @text 0xE74 */
/*
 * Start state of z042: textures 0x15, 0x2C, 0x15, 0x15, 0x12, 0x28 (the result is 5 when one is missing, else 0), the
 * camera place, the water, sheet, ring, wall and drop settings, the ring and drop progress spread over a lap.
 */
static s32 fx_z042_init(FxSlfCtl* ctl, s32 cmd, FxZ042Work* w)
{
    int i;
    s32 ret;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x15);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x2C);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x15);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x15);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL &&
        w->tex[5] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->eye.x = 60.0f;
    w->eye.y = 30.3f;
    w->eye.z = 147.4f;
    w->interest.x = -9.7f;
    w->interest.y = 15.0f;
    w->interest.z = 4.2f;
    w->stage = 0;
    w->frame = 0;
    w->fade = 0;
    w->kac = -1;
    w->kb0 = 20.0f;
    w->rise = 0;
    w->base_y = 10.0f;
    w->wseed_x = 0x7586;
    w->wseed_z = 0x9232;
    w->kd0 = 4.0f;
    w->wcol[0] = 0x40;
    w->wcol[1] = 0x60;
    w->wcol[2] = 0x80;
    w->wlv[0] = 0x60;
    w->wlv[1] = 0x30;
    w->wcol2[0] = 0x40;
    w->wcol2[1] = 0xA0;
    w->wcol2[2] = 0xFF;
    w->wlv2[0] = 0x70;
    w->wlv2[1] = 0x40;
    w->wfade = 0;
    w->drop = 0;
    w->col0 = 0;
    w->col1 = 8;
    w->curl = 0;
    w->seed_rate = 0x5DC;
    w->lift = 100.0f;
    w->bend = 75.0f;
    w->seed_row = 0x1886;
    w->seed_pt = 0x2562;
    w->kfc = 0x30;
    w->ca[0] = 0x20;
    w->ca[1] = 0x60;
    w->ca[2] = 0x80;
    w->ca[3] = 0x30;
    w->ca[4] = 0x20;
    w->ca1[0] = 0;
    w->ca1[1] = 0;
    w->ca1[2] = 0x80;
    w->ca1[3] = 0x30;
    w->ca1[4] = 0x20;
    w->cb[0] = 0x10;
    w->cb[1] = 0x80;
    w->cb[2] = 0xFF;
    w->cb[3] = 0x70;
    w->cb[4] = 0x40;
    w->cb1[0] = 0x10;
    w->cb1[1] = 0x40;
    w->cb1[2] = 0x80;
    w->cb1[3] = 0x20;
    w->cb1[4] = 0;
    w->tex_w = 0x80;
    w->tex_h = 0x80;
    w->u0 = 0.0f;
    w->v0 = 0.0f;
    w->du = 1.0f;
    w->dv = 1.0f;
    w->su = 1.0f / (f32)w->tex_w;
    w->sv = 20.0f / (f32)w->tex_h;
    w->k130 = 40.0f;
    for (i = 0; i < 16; i++) {
        w->rprog[i] = (i * -0x4000) / 16;
    }
    w->rrate = 0x586;
    w->rr_base = 30.0f;
    w->rr_amp = 30.0f;
    w->rs_base = 16.0f;
    w->rs_amp = 16.0f;
    w->k188 = 48.0f;
    w->k18c = 32.0f;
    w->h190[0] = 0x80;
    w->h190[1] = 0x20;
    w->h190[2] = 0x60;
    w->h190[3] = 0;
    w->h190[4] = 0x20;
    w->h190[5] = 0x20;
    w->rcol[0] = 0xFF;
    w->rcol[1] = 0xFF;
    w->rcol[2] = 0xFF;
    w->ramax = 0x80;
    w->gseed_x = 0xD58;
    w->gseed_y = 0x865;
    w->gcol_a[0] = 0x20;
    w->gcol_a[1] = 0x40;
    w->gcol_a[2] = 0xFF;
    w->gcol_b[0] = 0x10;
    w->gcol_b[1] = 0x20;
    w->gcol_b[2] = 0x80;
    w->galpha = 0;
    w->gamax = 0xFF;
    w->c1ad = 0xFF;
    for (i = 0; i < 80; i++) {
        w->mprog[i] = (i * -0x4000) / 80;
    }
    w->k1b4 = 10.0f;
    w->mrate = 0x200;
    w->mr_base = 140.0f;
    w->mr_amp = 40.0f;
    w->ms_base = 64.0f;
    w->ms_amp = 10.0f;
    w->mcol[0] = 0x60;
    w->mcol[1] = 0x70;
    w->mcol[2] = 0x80;
    w->malpha = 0;
    w->mamax = 0x40;
    w->c311 = 0x30;
    return ret;
}
/* @text 0x1434 */
/*
 * One frame of z042: the nearest depth is reset and the sort slot 3 marked. In stage 5..6 the wall and the drops fade
 * in (stage 6 at half, 7 at full; the effect counts as running), at 0xFFFF out again as the closing level grows. The
 * sheet's alphas fade in with rise (and out again with the wall), the drop rings' alpha in after rise 0x1000, the
 * water's levels follow wfade. Then the place and draw calls, and the progress of the sheet, the rings and the drops.
 * The closing ends the effect (stage 0x10000) when its level reaches 0x8000.
 */
static void fx_z042_step(FxSlfCtl* ctl, s32 cmd, FxZ042Work* w)
{
    FxZ042Scratch sc;
    FxZ042Scratch* sc_ptr;
    GfxOT* ot;
    s32 level;
    s32 rise_lv;
    s32 level_full;
    s32 tmp;
    s32 i;

    sc_ptr = &sc;
    ot = gfx_get_ot();
    w->depth = 0.0f;
    gfx_queue_tex_capture(3, ot, -1);
    tmp = w->stage;
    if (tmp >= 5 && tmp <= 6) {
        level = w->fade;
        ctl->running = 1;
        level_full = level;
        if (level > 0x4000) {
            level_full = 0x4000;
        }
        if (level >= 0x2000) {
            level = 0x2000;
            w->stage = 6;
        }
        w->galpha = (w->gamax * level) / 8192;
        w->malpha = (w->mamax * level_full) / 16384;
        w->fade += 0x400;
        if (w->fade >= 0x4000) {
            w->fade = 0x4000;
            w->stage = 7;
        }
    } else if (0xFFFF <= tmp) {
        level = 0x4000 - (w->fade - 0x4000);
        w->galpha = (w->gamax * level) / 16384;
        w->malpha = (w->mamax * level) / 16384;
    }
    if (w->rise < 0x1000) {
        rise_lv = w->rise;
        if (rise_lv > 0x1000) {
            rise_lv = 0x1000;
        }
        sc_ptr->slv[0] = (w->ca[3] * rise_lv) / 4096;
        sc_ptr->slv[1] = (w->ca[4] * rise_lv) / 4096;
        sc_ptr->slv[2] = (w->cb[3] * rise_lv) / 4096;
        sc_ptr->slv[3] = (w->cb[4] * rise_lv) / 4096;
    } else if (w->stage >= 5 && w->stage < 6) {
        level = 0x2000 - w->fade;
        if (level > 0x2000) {
            level = 0x2000;
        } else if (level < 0) {
            level = 0;
        }
        sc_ptr->slv[0] = (w->ca[3] * level) / 8192;
        sc_ptr->slv[1] = (w->ca[4] * level) / 8192;
        sc_ptr->slv[2] = (w->cb[3] * level) / 8192;
        sc_ptr->slv[3] = (w->cb[4] * level) / 8192;
    } else {
        sc_ptr->slv[0] = w->ca[3];
        sc_ptr->slv[1] = w->ca[4];
        sc_ptr->slv[2] = w->cb[3];
        sc_ptr->slv[3] = w->cb[4];
    }
    if (w->rise < 0x1000) {
        sc_ptr->ralpha = 0;
    } else if (w->rise < 0x2000) {
        level = w->rise - 0x1000;
        if (level > 0x1000) {
            level = 0x1000;
        }
        sc_ptr->ralpha = (w->ramax * level) / 4096;
    } else {
        sc_ptr->ralpha = w->ramax;
    }
    sc_ptr->lv[0] = (w->wlv[0] * (tmp = w->wfade)) / 16384;
    sc_ptr->lv[1] = (w->wlv[1] * tmp) / 16384;
    sc_ptr->lv[2] = (w->wlv2[0] * tmp) / 16384;
    sc_ptr->lv[3] = (w->wlv2[1] * tmp) / 16384;
    if (w->stage >= 5) {
        fx_z042_rise_place(ctl, w, &sc);
        fx_z042_wall_place(ctl, w, &sc);
    }
    fx_z042_sheet_place(ctl, w, &sc);
    fx_vz069_water_place_z042(ctl, w, sc_ptr);
    fx_z042_drop_rings_place(ctl, w, &sc);
    if (w->stage >= 5) {
        fx_z042_rise_draw(ctl, w, &sc);
        fx_z042_wall_draw(ctl, w, &sc);
    }
    if (w->stage < 6) {
        fx_vz069_water_draw_z042((FxOrbView*)ctl, (struct FxVz069WaterDrawZ042Work*)w,
                                 (struct FxVz069WaterDrawZ042Scratch*)sc_ptr);
        fx_z042_drop_rings_draw(ctl, w, &sc);
        fx_z042_sheet_draw(ctl, w, &sc);
    }
    gfx_queue_tex_capture(3, ot, 0);
    if (w->stage < 5) {
        w->wfade += 0x400;
        if (w->wfade >= 0x4000) {
            w->wfade = 0x4000;
        }
    } else {
        w->wfade -= 0x400;
        if (w->wfade <= 0) {
            w->wfade = 0;
        }
    }
    if (w->stage >= 1) {
        w->rise += 0x100;
        if (w->rise > 0x1000) {
            level = w->rise - 0x1000;
            if (level > 0x4000) {
                level = 0x4000;
            }
            w->curl = (s32)(16384.0f * math_sin(level));
        }
        if (w->rise > 0x4000) {
            level = w->rise - 0x4000;
            if (level > 0x4000) {
                level = 0x4000;
            }
            w->drop = (s32)(16384.0f * (1.0f - math_sin(level + 0x4000)));
        }
        for (i = 0; i < 16; i++) {
            w->rprog[i] += w->rrate;
            if (w->rprog[i] > 0x4000) {
                w->rprog[i] -= 0x4000;
            }
        }
        for (i = 0; i < 80; i++) {
            w->mprog[i] += w->mrate;
            if (w->mprog[i] > 0x4000) {
                w->mprog[i] -= 0x4000;
            }
        }
    }
    if (w->stage == FX_STAGE_END) {
        if (w->fade < 0x8000) {
            w->fade += 0x200;
            if (0x8000 <= w->fade) {
                w->fade = 0x8000;
                w->stage = FX_STAGE_DONE;
            }
        }
    }
    w->frame++;
}
/* @text 0x1AE4 */
/*
 * Places the sloping sheet: 17 rows (x from -500 to 500) of 17 points (z from 600 - 1200 * drop / 16384 on): flat
 * at base_y up to column col0, then rising by lift * sin and bending by bend * sin over the slope up to col1 (its level
 * runs from curl - 0x4000 to curl along the slope), then curling back over the last columns. The second layer is the
 * same moved by a wave of seeds (frame * seed_rate, plus seed_pt per point and seed_row per row). Both are mirrored
 * in z when the source stands on the negative z side. The colours per column (flat colours, blended across the slope
 * in the first row) and the alphas per point (slv sums, falling across the slope) go into the scratch.
 */
static void fx_z042_sheet_place(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s)
{
    Vec p;
    Vec off;
    s32 slope_n;
    s32 curl_n;
    s32 i;
    s32 j;
    s32 m;
    s32 curl_i;
    s32 seed;
    s32 curl_lv;
    s32 level;
    s32 alpha_a;
    s32 alpha_b;
    s32 k;
    f32 row_x;
    f32 slope_len;
    f32 curl_y;
    f32 curl_dz;
    f32 base_z;
    f32 flat_len;
    f32 slope_span;
    f32 curl_span;
    f32 slope_z;
    f32 curl_z;
    f32 slope_y;

    slope_n = w->col1 - w->col0;
    curl_n = 16 - w->col1;
    curl_lv = w->curl;
    flat_len = 500.0f * (f32)w->col0 / 16.0f;
    slope_span = 500.0f * (f32)slope_n / 16.0f;
    curl_span = 500.0f * (f32)curl_n / 16.0f;
    seed = w->frame * w->seed_rate;
    base_z = 600.0f - (1200.0f * (f32)w->drop) / 16384.0f;
    slope_len = slope_span * (f32)(0x4000 - curl_lv);
    for (i = 0; i <= 16; i++) {
        row_x = 1000.0f * (f32)i;
        for (j = 0, m = 0, curl_i = 0; j <= 16; j++) {
            k = (w->seed_rate * 0x358) % 0x1536;
            if (j < w->col0) {
                alpha_a = s->slv[0] + s->slv[1];
                alpha_b = s->slv[2] + s->slv[3];
                p.x = -500.0f + row_x / 16.0f;
                p.y = w->base_y;
                p.z = base_z + 500.0f * (f32)j / 16.0f;
                s->scol_a[0][j] = w->ca[0];
                s->scol_a[1][j] = w->ca[1];
                s->scol_a[2][j] = w->ca[2];
                s->scol_b[0][j] = w->cb[0];
                s->scol_b[1][j] = w->cb[1];
                s->scol_b[2][j] = w->cb[2];
            } else if (j <= w->col1) {
                alpha_a = (s->slv[0] + s->slv[1]) - FX_DIV(s->slv[1] * m, slope_n);
                alpha_b = (s->slv[2] + s->slv[3]) - FX_DIV(s->slv[3] * m, slope_n);
                if (i == 0) {
                    s->scol_a[0][j] = FX_DIV(w->ca[0] * (slope_n - m), slope_n) + FX_DIV(w->ca1[0] * m, slope_n);
                    s->scol_a[1][j] = FX_DIV(w->ca[1] * (slope_n - m), slope_n) + FX_DIV(w->ca1[1] * m, slope_n);
                    s->scol_a[2][j] = FX_DIV(w->ca[2] * (slope_n - m), slope_n) + FX_DIV(w->ca1[2] * m, slope_n);
                    s->scol_b[0][j] = FX_DIV(w->cb[0] * (slope_n - m), slope_n) + FX_DIV(w->cb1[0] * m, slope_n);
                    s->scol_b[1][j] = FX_DIV(w->cb[1] * (slope_n - m), slope_n) + FX_DIV(w->cb1[1] * m, slope_n);
                    s->scol_b[2][j] = FX_DIV(w->cb[2] * (slope_n - m), slope_n) + FX_DIV(w->cb1[2] * m, slope_n);
                }
                level = curl_lv - FX_DIV((slope_n - m) << 14, slope_n);
                if (level < 0) {
                    level = 0;
                } else if (level > 0x4000) {
                    level = 0x4000;
                }
                slope_y = w->lift * math_sin(level);
                slope_z = w->bend * math_sin(level * 2);
                p.x = -500.0f + row_x / 16.0f;
                p.y = slope_y + w->base_y;
                p.z = flat_len + ((f32)m * (slope_len / 16384.0f)) / (f32)slope_n + (base_z + slope_z);
                m++;
            } else {
                curl_i++;
                alpha_a = s->slv[0] + s->slv[1];
                alpha_b = s->slv[2] + s->slv[3];
                s->scol_a[0][j] = w->ca[0];
                s->scol_a[1][j] = w->ca[1];
                s->scol_a[2][j] = w->ca[2];
                s->scol_b[0][j] = w->cb[0];
                s->scol_b[1][j] = w->cb[1];
                s->scol_b[2][j] = w->cb[2];
                level = curl_lv - FX_DIV(curl_i * 0x4000, curl_n);
                if (level < 0) {
                    level = 0;
                } else if (level > 0x4000) {
                    level = 0x4000;
                }
                curl_y = w->lift * math_sin(level);
                curl_dz = w->bend * math_sin(level);
                curl_z = (flat_len + slope_span * math_sin(0x4000 - level)) + (f32)curl_i * (curl_span + slope_span * math_sin(level)) / (f32)curl_n;
                p.x = -500.0f + row_x / 16.0f;
                p.y = curl_y + w->base_y;
                p.z = curl_z + (base_z + curl_dz);
            }
            s->sheet[i][j] = p;
            if (ctl->src.z < 0.0f) {
                s->sheet[i][j].z *= -1.0f;
            }
            s->sheet2[i][j] = p;
            off.x = 4.0f * math_sin((0x7523 - seed) + k);
            off.y = 6.0f * math_sin(-(seed + k));
            off.z = 4.0f * math_sin((0xD533 - seed) - k);
            PSVECAdd(&off, &s->sheet2[i][j], &s->sheet2[i][j]);
            if (ctl->src.z < 0.0f) {
                s->sheet2[i][j].z *= -1.0f;
            }
            if (alpha_a > 0x80) {
                alpha_a = 0x80;
            } else if (alpha_a < 0) {
                alpha_a = 0;
            }
            s->sa[i][j] = alpha_a;
            if (alpha_b > 0x80) {
                alpha_b = 0x80;
            } else if (alpha_b < 0) {
                alpha_b = 0;
            }
            s->sb[i][j] = alpha_b;
            seed += w->seed_pt;
        }
        seed += w->seed_row;
    }
}
/* @text 0x2258 */
/*
 * Draws the sheet: 16 x 16 quads, each first textured (tex[0], blend 1, the per-column colours and per-point alphas;
 * the first column takes the water colour wcol and the water's first alpha, as in the original), the texture scrolled
 * by su/sv per frame, then as a screen-copy quad (fx_quad_texture mode 2, colours from the B layer, the first column
 * wcol2 with the water's first second-layer alpha) whose texture coordinates come from the second layer. The nearest
 * depth is kept in w->depth.
 */
static void fx_z042_sheet_draw(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s)
{
    FxQuadT q;
    FxQuadT copy_quad;
    Vec pts[4];
    f32 tex_depth;
    f32 copy_depth;
    s32 i;
    f32 u0;
    f32 u1;
    f32 v0;
    f32 v1;
    f32 scroll_u;
    f32 scroll_v;
    s32 j;
    GfxOT* ot;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 r1;
    u8 g1;
    u8 b1;

    u0 = w->u0;
    u1 = u0 + w->du;
    v0 = w->v0;
    v1 = v0 + w->dv;
    scroll_u = w->su * (f32)w->frame;
    scroll_v = w->sv * (f32)w->frame;
    ot = gfx_get_ot();
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    copy_quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    copy_quad.q.hdr.count_m1 = 3;
    copy_quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    copy_quad.q.hdr.tex_layers = 0;
    copy_quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    copy_quad.q.hdr.next = NULL;
    prim_set_mtx(&copy_quad.q.hdr, 1);
    fx_quad_texture(&q.q, w->tex[0], 0, 0, 1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    fx_quad_texture(&copy_quad.q, w->tex[0], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            r0 = s->scol_a[0][j];
            g0 = s->scol_a[1][j];
            b0 = s->scol_a[2][j];
            r1 = s->scol_a[0][j + 1];
            g1 = s->scol_a[1][j + 1];
            b1 = s->scol_a[2][j + 1];
            if (j <= 0) {
                q.q.v[0].color.r = w->wcol[0];
                q.q.v[0].color.g = w->wcol[1];
                q.q.v[0].color.b = w->wcol[2];
                q.q.v[0].color.a = s->galpha[0][0];
                q.q.v[1].color.r = w->wcol[0];
                q.q.v[1].color.g = w->wcol[1];
                q.q.v[1].color.b = w->wcol[2];
                q.q.v[1].color.a = s->galpha[0][0];
                q.q.v[2].color.r = r1;
                q.q.v[2].color.g = g1;
                q.q.v[2].color.b = b1;
                q.q.v[2].color.a = s->sa[i + 1][j + 1];
                q.q.v[3].color.r = r1;
                q.q.v[3].color.g = g1;
                q.q.v[3].color.b = b1;
                q.q.v[3].color.a = s->sa[i][j + 1];
            } else {
                q.q.v[0].color.r = r0;
                q.q.v[0].color.g = g0;
                q.q.v[0].color.b = b0;
                q.q.v[0].color.a = s->sa[i][j];
                q.q.v[1].color.r = r0;
                q.q.v[1].color.g = g0;
                q.q.v[1].color.b = b0;
                q.q.v[1].color.a = s->sa[i + 1][j];
                q.q.v[2].color.r = r1;
                q.q.v[2].color.g = g1;
                q.q.v[2].color.b = b1;
                q.q.v[2].color.a = s->sa[i + 1][j + 1];
                q.q.v[3].color.r = r1;
                q.q.v[3].color.g = g1;
                q.q.v[3].color.b = b1;
                q.q.v[3].color.a = s->sa[i][j + 1];
            }
            pts[0] = s->sheet[i][j];
            pts[1] = s->sheet[i + 1][j];
            pts[2] = s->sheet[i + 1][j + 1];
            pts[3] = s->sheet[i][j + 1];
            math_prim_to_view(pts, ctl->view, &q.q.hdr, &tex_depth);
            if (tex_depth < w->depth) {
                w->depth = tex_depth;
            }
            q.q.v[0].uv.u = u0 + scroll_u;
            q.q.v[0].uv.v = v1 + scroll_v;
            q.q.v[1].uv.u = u1 + scroll_u;
            q.q.v[1].uv.v = v1 + scroll_v;
            q.q.v[2].uv.u = u1 + scroll_u;
            q.q.v[2].uv.v = v0 + scroll_v;
            q.q.v[3].uv.u = u0 + scroll_u;
            q.q.v[3].uv.v = v0 + scroll_v;
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * (tex_depth - 2.0f)));
            r0 = s->scol_b[0][j];
            g0 = s->scol_b[1][j];
            b0 = s->scol_b[2][j];
            r1 = s->scol_b[0][j + 1];
            g1 = s->scol_b[1][j + 1];
            b1 = s->scol_b[2][j + 1];
            if (j <= 0) {
                copy_quad.q.v[0].color.r = w->wcol2[0];
                copy_quad.q.v[0].color.g = w->wcol2[1];
                copy_quad.q.v[0].color.b = w->wcol2[2];
                copy_quad.q.v[0].color.a = s->galpha2[0][0];
                copy_quad.q.v[1].color.r = w->wcol2[0];
                copy_quad.q.v[1].color.g = w->wcol2[1];
                copy_quad.q.v[1].color.b = w->wcol2[2];
                copy_quad.q.v[1].color.a = s->galpha2[0][0];
                copy_quad.q.v[2].color.r = r0;
                copy_quad.q.v[2].color.g = g0;
                copy_quad.q.v[2].color.b = b0;
                copy_quad.q.v[2].color.a = s->sb[i + 1][j + 1];
                copy_quad.q.v[3].color.r = r1;
                copy_quad.q.v[3].color.g = g1;
                copy_quad.q.v[3].color.b = b1;
                copy_quad.q.v[3].color.a = s->sb[i][j + 1];
            } else {
                copy_quad.q.v[0].color.r = r0;
                copy_quad.q.v[0].color.g = g0;
                copy_quad.q.v[0].color.b = b0;
                copy_quad.q.v[0].color.a = s->sb[i][j];
                copy_quad.q.v[1].color.r = r0;
                copy_quad.q.v[1].color.g = g0;
                copy_quad.q.v[1].color.b = b0;
                copy_quad.q.v[1].color.a = s->sb[i + 1][j];
                copy_quad.q.v[2].color.r = r1;
                copy_quad.q.v[2].color.g = g1;
                copy_quad.q.v[2].color.b = b1;
                copy_quad.q.v[2].color.a = s->sb[i + 1][j + 1];
                copy_quad.q.v[3].color.r = r1;
                copy_quad.q.v[3].color.g = g1;
                copy_quad.q.v[3].color.b = b1;
                copy_quad.q.v[3].color.a = s->sb[i][j + 1];
            }
            pts[0] = s->sheet2[i][j];
            pts[1] = s->sheet2[i + 1][j];
            pts[2] = s->sheet2[i + 1][j + 1];
            pts[3] = s->sheet2[i][j + 1];
            math_prim_to_view(pts, ctl->view, &copy_quad.q.hdr, &copy_depth);
            fx_quad_screen_uv2(&copy_quad.q, 0, 0.0f);
            copy_quad.q.v[0].pos = q.q.v[0].pos;
            copy_quad.q.v[1].pos = q.q.v[1].pos;
            copy_quad.q.v[2].pos = q.q.v[2].pos;
            copy_quad.q.v[3].pos = q.q.v[3].pos;
            gfx_submit(&copy_quad.q.hdr, ot, (u32)(4.0f * tex_depth));
        }
    }
}
/* @text 0x2874 */
/*
 * Places the drop rings on the sheet: for each of the 17 rows, 16 drops on a flat ellipse (a quarter as high as wide,
 * z 0) around the sheet point of the row's column col1, two points per drop (angles a and a + 0x5584 / a + 0x9582),
 * the radius sin(progress) * (rr_base + |rr_amp * sin|) and the size rs_base + |rs_amp * sin|.
 */
static void fx_z042_drop_rings_place(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s)
{
    s32 r;
    s32 k;
    s32 progress;
    s32 angle;
    s32 rad_seed;
    f32 rad;

    rad_seed = 0x423;
    for (r = 0; r <= 16; r++) {
        for (k = 0; k < 16; k++, rad_seed += 0x7853) {
            progress = w->rprog[k];
            if (progress > 0x4000) {
                progress = 0x4000;
            } else if (progress < 0) {
                progress = 0;
            }
            angle = r * 0x7538 + k * 0x6983;
            s->rsize[r][k] = w->rs_base + (f32)fx_fabs(w->rs_amp * math_sin(angle));
            rad = math_sin(progress) * (w->rr_base + (f32)fx_fabs(w->rr_amp * math_sin(rad_seed)));
            s->rpts[r][k].x = rad * math_sin(angle);
            s->rpts[r][k].y = rad * math_sin(angle + 0x4000) / 4.0f;
            s->rpts[r][k].z = 0.0f;
            s->rpts2[r][k].x = rad * math_sin(angle + 0x5584);
            s->rpts2[r][k].y = rad * math_sin(angle + 0x9582) / 4.0f;
            s->rpts2[r][k].z = 0.0f;
            PSVECAdd(&s->sheet[r][w->col1], &s->rpts[r][k], &s->rpts[r][k]);
            PSVECAdd(&s->sheet[r][w->col1], &s->rpts2[r][k], &s->rpts2[r][k]);
        }
    }
}
/* @text 0x2A48 */
/*
 * Draws the drop rings: for every drop whose progress is in (0, 0x4000), a tex[1] square from one of three atlas
 * columns at the first point (colour rcol, alpha ralpha), and at the second point a tex[4] square (odd drops,
 * 0x20, 0x60, 0x80) or a tex[5] square (even drops, 0x20, 0x60, 0xFF). All blend 1, priority 0.
 */
static void fx_z042_drop_rings_draw(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s)
{
    FxQuad1C atlas_quad;
    FxQuad1C odd_quad;
    FxQuad1C even_quad;
    FxPrim1 dead; /* the projected points go into its vertex */
    GfxOT* ot;
    Vec atlas_pos;
    Vec odd_pos;
    Vec even_pos;
    f32 depth;
    f32 size;
    f32 dx;
    f32 dy;
    s32 r;
    s32 k;
    s32 angle;
    s16 cell_u;
    s32 row_seed;
    s32 col_seed;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    atlas_quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    atlas_quad.hdr.count_m1 = 3;
    atlas_quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    atlas_quad.hdr.tex_layers = 0;
    atlas_quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    atlas_quad.hdr.next = NULL;
    prim_set_mtx(&atlas_quad.hdr, 1);
    odd_quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    odd_quad.hdr.count_m1 = 3;
    odd_quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    odd_quad.hdr.tex_layers = 0;
    odd_quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    odd_quad.hdr.next = NULL;
    prim_set_mtx(&odd_quad.hdr, 1);
    even_quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    even_quad.hdr.count_m1 = 3;
    even_quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    even_quad.hdr.tex_layers = 0;
    even_quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    even_quad.hdr.next = NULL;
    prim_set_mtx(&even_quad.hdr, 1);
    prim_set_tex_keep_mode(&atlas_quad.hdr, w->tex[1], 0);
    atlas_quad.v[0].uv.u = 0.75f;
    atlas_quad.v[0].uv.v = 0.0f;
    atlas_quad.v[1].uv.u = 1.0f;
    atlas_quad.v[1].uv.v = 0.0f;
    atlas_quad.v[2].uv.u = 1.0f;
    atlas_quad.v[2].uv.v = 1.0f;
    atlas_quad.v[3].uv.u = 0.75f;
    atlas_quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&atlas_quad.hdr, 1);
    prim_set_tex_keep_mode(&odd_quad.hdr, w->tex[4], 0);
    odd_quad.v[0].uv.u = 0.0f;
    odd_quad.v[0].uv.v = 0.0f;
    odd_quad.v[1].uv.u = 1.0f;
    odd_quad.v[1].uv.v = 0.0f;
    odd_quad.v[2].uv.u = 1.0f;
    odd_quad.v[2].uv.v = 1.0f;
    odd_quad.v[3].uv.u = 0.0f;
    odd_quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&odd_quad.hdr, 1);
    prim_set_tex_keep_mode(&even_quad.hdr, w->tex[5], 0);
    even_quad.v[0].uv.u = 0.0f;
    even_quad.v[0].uv.v = 0.0f;
    even_quad.v[1].uv.u = 1.0f;
    even_quad.v[1].uv.v = 0.0f;
    even_quad.v[2].uv.u = 1.0f;
    even_quad.v[2].uv.v = 1.0f;
    even_quad.v[3].uv.u = 0.0f;
    even_quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&even_quad.hdr, 1);
    cr = w->rcol[0];
    cg = w->rcol[1];
    cb = w->rcol[2];
    ca = s->ralpha;
    atlas_quad.color.r = cr;
    atlas_quad.color.g = cg;
    atlas_quad.color.b = cb;
    atlas_quad.color.a = ca;
    odd_quad.color.r = 0x20;
    odd_quad.color.g = 0x60;
    odd_quad.color.b = 0x80;
    odd_quad.color.a = s->ralpha;
    even_quad.color.r = 0x20;
    even_quad.color.g = 0x60;
    even_quad.color.b = 0xFF;
    even_quad.color.a = s->ralpha;
    for (r = 0, row_seed = 7; r <= 16; r++, row_seed++) {
        for (k = 0, col_seed = 7; k < 16; k++, col_seed++) {
            if (w->rprog[k] > 0 && w->rprog[k] < 0x4000) {
                angle = (k % 3) * 0x850 + (row_seed + col_seed) * 0x4850;
                cell_u = (((row_seed + col_seed) % 3) << 5) + 0x20;
                atlas_quad.v[0].uv.v = 0.0f;
                atlas_quad.v[1].uv.v = 0.0f;
                atlas_quad.v[2].uv.v = 1.0f;
                atlas_quad.v[3].uv.v = 1.0f;
                atlas_quad.v[0].uv.u = (f32)cell_u / 128.0f;
                atlas_quad.v[1].uv.u = (f32)(cell_u + 0x20) / 128.0f;
                atlas_quad.v[2].uv.u = atlas_quad.v[1].uv.u;
                atlas_quad.v[3].uv.u = atlas_quad.v[0].uv.u;
                math_world_to_view(&s->rpts[r][k], ctl->view, &dead.pos, &depth);
                atlas_pos = dead.pos;
                size = s->rsize[r][k];
                dx = size * math_sin(angle - 0x2000);
                dy = size * math_sin(angle + 0x2000);
                atlas_quad.v[0].pos = atlas_pos;
                atlas_quad.v[1].pos = atlas_pos;
                atlas_quad.v[2].pos = atlas_pos;
                atlas_quad.v[3].pos = atlas_pos;
                atlas_quad.v[0].pos.x += dx;
                atlas_quad.v[0].pos.y += dy;
                atlas_quad.v[1].pos.x -= dy;
                atlas_quad.v[1].pos.y += dx;
                atlas_quad.v[2].pos.x -= dx;
                atlas_quad.v[2].pos.y -= dy;
                atlas_quad.v[3].pos.x += dy;
                atlas_quad.v[3].pos.y -= dx;
                gfx_submit(&atlas_quad.hdr, ot, 0);
                math_world_to_view(&s->rpts2[r][k], ctl->view, &dead.pos, &depth);
                if (k % 2 != 0) {
                    odd_pos = dead.pos;
                    size = s->rsize[r][k];
                    dx = size * math_sin(angle - 0x2000);
                    dy = size * math_sin(angle + 0x2000);
                    odd_quad.v[0].pos = odd_pos;
                    odd_quad.v[1].pos = odd_pos;
                    odd_quad.v[2].pos = odd_pos;
                    odd_quad.v[3].pos = odd_pos;
                    odd_quad.v[0].pos.x += dx;
                    odd_quad.v[0].pos.y += dy;
                    odd_quad.v[1].pos.x -= dy;
                    odd_quad.v[1].pos.y += dx;
                    odd_quad.v[2].pos.x -= dx;
                    odd_quad.v[2].pos.y -= dy;
                    odd_quad.v[3].pos.x += dy;
                    odd_quad.v[3].pos.y -= dx;
                    gfx_submit(&odd_quad.hdr, ot, 0);
                } else {
                    even_pos = dead.pos;
                    size = s->rsize[r][k];
                    dx = size * math_sin(angle - 0x2000);
                    dy = size * math_sin(angle + 0x2000);
                    even_quad.v[0].pos = even_pos;
                    even_quad.v[1].pos = even_pos;
                    even_quad.v[2].pos = even_pos;
                    even_quad.v[3].pos = even_pos;
                    even_quad.v[0].pos.x += dx;
                    even_quad.v[0].pos.y += dy;
                    even_quad.v[1].pos.x -= dy;
                    even_quad.v[1].pos.y += dx;
                    even_quad.v[2].pos.x -= dx;
                    even_quad.v[2].pos.y -= dy;
                    even_quad.v[3].pos.x += dy;
                    even_quad.v[3].pos.y -= dx;
                    gfx_submit(&even_quad.hdr, ot, 0);
                }
            }
        }
    }
}
#include "effect/lib/slifer/fx_z042_quad_dead.inc"

/* @text 0x3134 */
/*
 * Places the wall on the screen plane: a 17 x 17 grid from (-320, 240) to (320, -240) at z = -633 (the focal length),
 * and a copy wobbled by 10 * sin vertically on the left and right edge columns, 8 * sin horizontally on the top and
 * bottom rows, both inside (the seeds advance with gseed_x / gseed_y per frame).
 */
static void fx_z042_wall_place(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s)
{
    Vec wobble;
    s32 j;
    s32 i;
    s32 phase_x;
    s32 phase_y;
    s32 seed_x;
    s32 seed_y;

    phase_x = w->gseed_x * w->frame;
    seed_x = 0x3583;
    phase_y = w->gseed_y * w->frame;
    seed_y = 0x7886;
    for (i = 0; i <= 16; i++) {
        for (j = 0; j <= 16; j++) {
            if (j == 0 || j == 16) {
                wobble.x = 0.0f;
                wobble.y = 10.0f * math_sin(phase_y + seed_y);
                wobble.z = 0.0f;
            } else if (i == 0 || i == 16) {
                wobble.x = 8.0f * math_sin(phase_x + seed_x);
                wobble.y = 0.0f;
                wobble.z = 0.0f;
            } else {
                wobble.x = 8.0f * math_sin(phase_x + seed_x);
                wobble.y = 10.0f * math_sin(phase_y + seed_y);
                wobble.z = 0.0f;
            }
            s->wall[j][i].x = -320.0f + 640.0f * (f32)j / 16.0f;
            s->wall[j][i].y = 240.0f - 480.0f * (f32)i / 16.0f;
            s->wall[j][i].z = -633.0f;
            PSVECAdd(&wobble, &s->wall[j][i], &s->wall2[j][i]);
            seed_x += 0x453;
        }
        seed_y += 0x3254;
    }
}
/* @text 0x3370 */
/*
 * Draws the wall (fx_scr9_draw_z267 for this layout): 16 x 16 screen-copy quads (tex[1], mode 2) whose texture
 * coordinates come from the wobbled grid and positions from the plain one, twice: colour gcol_b with blend 1, then
 * gcol_a with blend 0, both with the alpha galpha. Priority 0, then the sort slot 3 is closed.
 */
static void fx_z042_wall_draw(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s)
{
    FxQuadT pass1_quad;
    FxQuadT pass2_quad;
    Vec p[4];
    FxPrim1 dead; /* set up and never drawn */
    GfxOT* ot;
    s32 j;
    s32 i;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    pass1_quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    pass1_quad.q.hdr.count_m1 = 3;
    pass1_quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    pass1_quad.q.hdr.tex_layers = 0;
    pass1_quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    pass1_quad.q.hdr.next = NULL;
    prim_set_mtx(&pass1_quad.q.hdr, 1);
    pass2_quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    pass2_quad.q.hdr.count_m1 = 3;
    pass2_quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    pass2_quad.q.hdr.tex_layers = 0;
    pass2_quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    pass2_quad.q.hdr.next = NULL;
    prim_set_mtx(&pass2_quad.q.hdr, 1);
    fx_quad_texture(&pass1_quad.q, w->tex[1], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    fx_quad_texture(&pass2_quad.q, w->tex[1], 2, 0, 1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&pass1_quad.q.hdr, 0x40000);
    prim_set_flag_bits(&pass2_quad.q.hdr, 0x40000);
    for (j = 0; j < 16; j++) {
        for (i = 0; i < 16; i++) {
            cr = w->gcol_a[0];
            cg = w->gcol_a[1];
            cb = w->gcol_a[2];
            ca = w->galpha;
            pass1_quad.q.v[0].color.r = cr;
            pass1_quad.q.v[0].color.g = cg;
            pass1_quad.q.v[0].color.b = cb;
            pass1_quad.q.v[0].color.a = ca;
            pass1_quad.q.v[1].color.r = cr;
            pass1_quad.q.v[1].color.g = cg;
            pass1_quad.q.v[1].color.b = cb;
            pass1_quad.q.v[1].color.a = ca;
            pass1_quad.q.v[2].color.r = cr;
            pass1_quad.q.v[2].color.g = cg;
            pass1_quad.q.v[2].color.b = cb;
            pass1_quad.q.v[2].color.a = ca;
            pass1_quad.q.v[3].color.r = cr;
            pass1_quad.q.v[3].color.g = cg;
            pass1_quad.q.v[3].color.b = cb;
            pass1_quad.q.v[3].color.a = ca;
            cr = w->gcol_b[0];
            cg = w->gcol_b[1];
            cb = w->gcol_b[2];
            pass2_quad.q.v[0].color.r = cr;
            pass2_quad.q.v[0].color.g = cg;
            pass2_quad.q.v[0].color.b = cb;
            pass2_quad.q.v[0].color.a = ca;
            pass2_quad.q.v[1].color.r = cr;
            pass2_quad.q.v[1].color.g = cg;
            pass2_quad.q.v[1].color.b = cb;
            pass2_quad.q.v[1].color.a = ca;
            pass2_quad.q.v[2].color.r = cr;
            pass2_quad.q.v[2].color.g = cg;
            pass2_quad.q.v[2].color.b = cb;
            pass2_quad.q.v[2].color.a = ca;
            pass2_quad.q.v[3].color.r = cr;
            pass2_quad.q.v[3].color.g = cg;
            pass2_quad.q.v[3].color.b = cb;
            pass2_quad.q.v[3].color.a = ca;
            p[0] = s->wall2[j][i];
            p[1] = s->wall2[j + 1][i];
            p[2] = s->wall2[j + 1][i + 1];
            p[3] = s->wall2[j][i + 1];
            fx_quad_screen_uv(&pass1_quad.q, p, 1.0f);
            fx_quad_screen_uv(&pass2_quad.q, p, 1.0f);
            pass1_quad.q.v[0].pos = s->wall[j][i];
            pass1_quad.q.v[1].pos = s->wall[j + 1][i];
            pass1_quad.q.v[2].pos = s->wall[j + 1][i + 1];
            pass1_quad.q.v[3].pos = s->wall[j][i + 1];
            pass2_quad.q.v[0].pos = s->wall[j][i];
            pass2_quad.q.v[1].pos = s->wall[j + 1][i];
            pass2_quad.q.v[2].pos = s->wall[j + 1][i + 1];
            pass2_quad.q.v[3].pos = s->wall[j][i + 1];
            gfx_submit(&pass2_quad.q.hdr, ot, 0);
            gfx_submit(&pass1_quad.q.hdr, ot, 0);
        }
    }
    gfx_queue_tex_capture(3, ot, 0);
}
/* @text 0x376C */
/*
 * Places the 80 rising drops of the wall on the screen plane: a circle of radius sin(progress) * (mr_base +
 * |mr_amp * sin|), z rising from -633 to 0 with the progress, size ms_base + |ms_amp * sin|.
 */
static void fx_z042_rise_place(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s)
{
    s32 angle;
    s32 i;
    s32 progress;
    s32 rad_seed;
    f32 radius;

    rad_seed = 0x423;
    for (i = 0; i < 80; i++) {
        progress = w->mprog[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress < 0) {
            progress = 0;
        }
        angle = i * 0x9737;
        s->msize[i] = w->ms_base + (f32)fx_fabs(w->ms_amp * math_sin(angle));
        radius = math_sin(progress) * (w->mr_base + (f32)fx_fabs(w->mr_amp * math_sin(rad_seed)));
        s->mpts[i].x = radius * math_sin(angle);
        s->mpts[i].y = radius * math_sin(angle + 0x4000);
        s->mpts[i].z = -633.0f + (633.0f * (f32)progress) / 16384.0f;
        rad_seed += 0x1853;
    }
}
/* @text 0x38F8 */
/*
 * Draws the rising drops (already on the screen plane, not projected): tex[1] squares from one of three atlas columns,
 * colour mcol with the alpha malpha, turned by a fixed angle per drop. Blend 1, priority 0.
 */
static void fx_z042_rise_draw(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s)
{
    FxQuad1C q;
    FxPrim1 dead;
    Vec center;
    s32 angle;
    GfxOT* ot;
    s32 i;
    s32 n;
    s16 cell_u;
    f32 dx;
    f32 size;
    f32 dy;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.count_m1 = 3;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[1], 0);
    q.v[0].uv.u = 0.75f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.75f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    cr = w->mcol[0];
    cg = w->mcol[1];
    cb = w->mcol[2];
    ca = w->malpha;
    q.color.r = cr;
    q.color.g = cg;
    q.color.b = cb;
    q.color.a = ca;
    for (i = 0, n = 7; i < 80; i++, n++) {
        if (w->mprog[i] > 0 && w->mprog[i] < 0x4000) {
            q.v[0].uv.v = 0.0f;
            q.v[1].uv.v = 0.0f;
            q.v[2].uv.v = 1.0f;
            q.v[3].uv.v = 1.0f;
            cell_u = ((n % 3) << 5) + 0x20;
            q.v[0].uv.u = (f32)cell_u / 128.0f;
            q.v[1].uv.u = (f32)(cell_u + 0x20) / 128.0f;
            q.v[2].uv.u = q.v[1].uv.u;
            angle = n * 0x4850 + (i % 3) * 0x850;
            q.v[3].uv.u = q.v[0].uv.u;
            size = s->msize[i];
            center = s->mpts[i];
            dx = size * math_sin(angle - 0x2000);
            dy = size * math_sin(angle + 0x2000);
            q.v[0].pos = center;
            q.v[1].pos = center;
            q.v[2].pos = center;
            q.v[3].pos = center;
            q.v[0].pos.x += dx;
            q.v[0].pos.y += dy;
            q.v[1].pos.x -= dy;
            q.v[1].pos.y += dx;
            q.v[2].pos.x -= dx;
            q.v[2].pos.y -= dy;
            q.v[3].pos.x += dy;
            q.v[3].pos.y -= dx;
            gfx_submit(&q.hdr, ot, 0);
        }
    }
}
/* @text 0x3C54 */
/*
 * Places the water surface (fx_vz069_water_place for z042): a 17 x 17 grid 1000 wide (x) and 1200 deep (z), raised by
 * 10 + |10 sin| per row and per column, in two layers moved by waves of the running seed (frame * 1024, plus wseed_x
 * and j * 0x3453 per point, wseed_z per row). The alphas lv[0] + lv[1] sin(t) and lv[2] + lv[3] sin(-t), clamped to
 * 0..255.
 */
static void fx_vz069_water_place_z042(FxSlfCtl* ctl, FxZ042Work* w, FxZ042Scratch* s)
{
    Vec pt;
    Vec off;
    s32 wave_b;
    s32 j;
    s32 level;
    s32 i;
    s32 seed;
    s32 k;
    f32 lift_i;
    f32 lift_j;

    seed = w->frame << 10;
    for (i = 0; i <= 16; i++) {
        lift_i = (f32)fx_fabs(10.0f * math_sin((i * 0x8000) / 16 + 0x4000));
        for (j = 0; j <= 16; j++) {
            lift_j = (f32)fx_fabs(10.0f * math_sin((j * 0x8000) / 16 + 0x4000));
            k = ((j + i) * 0x3563) % 17240;
            pt.x = -500.0f + (1000.0f * (f32)j) / 16.0f;
            pt.y = 0.0f;
            pt.z = -600.0f + (1200.0f * (f32)i) / 16.0f;
            s->grid[j][i] = pt;
            s->grid2[j][i] = pt;
            off.x = 2.0f * math_sin((seed + 0x10000 + k) - 0x4ADD);
            off.y = lift_i + (lift_j + (10.0f + 3.0f * math_sin(seed + k)));
            off.z = 2.0f * math_sin((seed + 0x9533) - k);
            PSVECAdd(&off, &s->grid[j][i], &s->grid[j][i]);
            off.x = 3.0f * math_sin((0x7523 - seed) + k);
            off.y = lift_i + (lift_j + (10.0f + 3.0f * math_sin(wave_b = -(seed + k))));
            off.z = 3.0f * math_sin((0xD533 - seed) - k);
            PSVECAdd(&off, &s->grid2[j][i], &s->grid2[j][i]);
            level = (f32)s->lv[0] + (f32)s->lv[1] * math_sin(seed + k);
            if (level > 0xFF) {
                level = 0xFF;
            } else if (level < 0) {
                level = 0;
            }
            s->galpha[j][i] = level;
            level = (f32)s->lv[2] + (f32)s->lv[3] * math_sin(wave_b);
            if (level > 0xFF) {
                level = 0xFF;
            } else if (level < 0) {
                level = 0;
            }
            s->galpha2[j][i] = level;
            seed = w->wseed_x + (j * 0x3453 + seed);
        }
        seed += w->wseed_z;
    }
}
#include "effect/lib/travel_vortex/fx_vz069_water_draw_z042.inc" /* @text 0x40A0 */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_c.inc" /* @text 0x30 */

/*
 * The effect function of z042. The start collects the targets and runs the start state, then keeps the camera's eye
 * and interest and moves the camera to the effect's place. Each frame: the camera is placed beside the field at
 * (60, 50, 147.4) looking at (-9.7, 30, 4.2), mirrored in z when the source point lies on the negative z side. The
 * first target's attachment point 0 is the source, the second mask's points (first frame) and their mean the second
 * point. The update runs while the work area runs. Stages 1 at frame 0x1E, 5 at 0x91, 0xFFFF at 0xB4. When the work
 * area is over the effect is done and the camera goes back. It gives up after 0x12C frames.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxSlfCtl* ctl = (FxSlfCtl*)arg;
    FxZ042Work* w = (FxZ042Work*)(ctl + 1);
    Vec dir;
    s32 ret;
    s32 i;

    if (cmd >= 0) {
        ret = fx_collect_targets(arg, cmd);
        if (ret == 0) {
            ret = fx_z042_init(arg, cmd, w);
        }
        cam_get_eye(0, &w->eye0);
        cam_get_interest(0, &w->int0);
        cam_set_eye(0, &w->eye);
        cam_set_interest(0, &w->interest);
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
    if (ctl->src.z < 0.0f) {
        w->eye.x = 60.0f;
        w->eye.y = 50.0f;
        w->eye.z = 147.4f;
        w->interest.x = -9.7f;
        w->interest.y = 30.0f;
        w->interest.z = 4.2f;
    } else {
        w->eye.x = 60.0f;
        w->eye.y = 50.0f;
        w->eye.z = -147.4f;
        w->interest.x = -9.7f;
        w->interest.y = 30.0f;
        w->interest.z = 4.2f;
    }
    cam_set_eye(0, &w->eye);
    cam_set_interest(0, &w->interest);
    if (ctl->frame == 0) {
        for (i = 0; i < ctl->nb; i++) {
            model_get_attach_pos(ctl->b[i], 0, &w->path[i]);
        }
    }
    ctl->p2.x = 0.0f;
    ctl->p2.y = 0.0f;
    ctl->p2.z = 0.0f;
    for (i = 0; i < ctl->nb; i++) {
        PSVECAdd(&w->path[i], &ctl->p2, &ctl->p2);
    }
    ctl->p2.x = ctl->p2.x / (f32)ctl->nb;
    ctl->p2.y = ctl->p2.y / (f32)ctl->nb;
    ctl->p2.z = ctl->p2.z / (f32)ctl->nb;
    PSVECSubtract(&ctl->p2, &ctl->src, &ctl->dir);
    if (ctl->frame == 0) {
        ctl->src0 = ctl->src;
        ctl->p20 = ctl->p2;
        ctl->dir0 = ctl->dir;
    }
    dir = ctl->dir;
    ctl->dirs.x = dir.x * (f32)ctl->t / 65536.0f;
    ctl->dirs.y = dir.y * (f32)ctl->t / 65536.0f;
    ctl->dirs.z = dir.z * (f32)ctl->t / 65536.0f;
    if (ctl->frame >= 0 && w->stage < FX_STAGE_DONE) {
        fx_z042_step(arg, cmd, w);
    }
    if (ctl->frame >= 30 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 0x91 && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= 0xB4 && w->stage < FX_STAGE_END) {
        w->stage = FX_STAGE_END;
    }
    if (w->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
        cam_set_eye(0, &w->eye0);
        cam_set_interest(0, &w->int0);
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 0x12C) {
        return EFFECT_RESULT_DONE;
    }
    if (ctl->running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (ctl->done != FX_STAGE_DONE) {
        ret = 0;
    }
    return ret;
}
