/*
 * Effect module z132 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset.
 *
 * Skull Knight's special attack. Two parts after the controller: the beam (Z132Beam, a relative of the scr80
 * family's screen effect with 32 bands and two strand lines per target set instead of the swarms) and a short
 * column at the attacker (Z132Col: 16 orbiting streams and two strand lines between two of its attachment points).
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

/* The controller as this module sees it (FxOrb64Ctl's target lists plus FxWaveCtl's transform). */
typedef struct Z132Ctl {
    /* 0x000 */ s32 frame;
    /* 0x004 */ s32 a[6]; /* model slots of the first target mask */
    /* 0x01C */ s32 b[6]; /* model slots of the second target mask */
    /* 0x034 */ s32 nb;
    /* 0x038 */ Vec src;  /* attachment point 0 of a[0] */
    /* 0x044 */ Vec p2;   /* mean of the attachment points of the b slots (first frame) */
    /* 0x050 */ Vec dir;
    /* 0x05C */ Vec dirs;
    /* 0x068 */ Vec src0;
    /* 0x074 */ Vec dst;  /* first-frame copy of p2 */
    /* 0x080 */ Vec dir0;
    /* 0x08C */ u8 pad8c[0x20C - 0x8C];
    /* 0x20C */ Vec pos;
    /* 0x218 */ Vec scale;
    /* 0x224 */ s32 rx;
    /* 0x228 */ s32 ry;
    /* 0x22C */ s32 rz;
    /* 0x230 */ Mtx view;
    /* 0x260 */ Mtx base;
    /* 0x290 */ Mtx full;
    /* 0x2C0 */ s32 t;
    /* 0x2C4 */ u32 flags;
    /* 0x2C8 */ s32 done;
    /* 0x2CC */ s32 running;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
} Z132Ctl;

/*
 * The beam (+0x30C of the controller): the scr80 layout with 32 bands, a strand line pair (one line per frame of
 * the loop in the step: la/lb/ld/llen/lmtx), the disc tables, 32 orbiting streams, the eight finale points, 128
 * trail points and the point light at the destination. Member names follow FxScr80Top where the role is the same.
 */
typedef struct Z132Beam {
    /* 0x0000 */ GameTexBuf* tex[6];
    /* 0x0018 */ Vec src;
    /* 0x0024 */ Vec dst;
    /* 0x0030 */ Vec lsrc;      /* far end of the current strand line */
    /* 0x003C */ Vec dir;
    /* 0x0048 */ s32 line;      /* the strand line being placed and drawn (0 or 1) */
    /* 0x004C */ Vec bpos[3];   /* attachment points of the b slots */
    /* 0x0070 */ u8 pad70[0x94 - 0x70];
    /* 0x0094 */ s32 w94;
    /* 0x0098 */ s32 tick;
    /* 0x009C */ s32 stage;
    /* 0x00A0 */ Vec src0;      /* the host's source while the stage is below 4 */
    /* 0x00AC */ s32 k54;
    /* 0x00B0 */ s32 k58;
    /* 0x00B4 */ f32 k5c;
    /* 0x00B8 */ f32 k60;
    /* 0x00BC */ u8 padbc[0xC8 - 0xBC];
    /* 0x00C8 */ f32 band_radius;
    /* 0x00CC */ f32 band_outer_scale;
    /* 0x00D0 */ s32 band_phase;
    /* 0x00D4 */ f32 band_amp;
    /* 0x00D8 */ s32 band_grow;
    /* 0x00DC */ s32 band_rate;
    /* 0x00E0 */ u8 ca[4];
    /* 0x00E4 */ u8 cb[4];
    /* 0x00E8 */ Mtx lmtx[2];   /* frame of each strand line */
    /* 0x0148 */ Vec la[2];
    /* 0x0160 */ Vec lb[2];
    /* 0x0178 */ Vec ld[2];
    /* 0x0190 */ f32 llen[2];
    /* 0x0198 */ s32 pb[32];    /* strand progress */
    /* 0x0218 */ s32 lapb[32];
    /* 0x0298 */ s32 rate_b;
    /* 0x029C */ s32 span_b;    /* strand step (the progress wraps at span_b * 32 + 0x4000) */
    /* 0x02A0 */ f32 strand_radius;      /* strand radius */
    /* 0x02A4 */ f32 strand_width;      /* strand width */
    /* 0x02A8 */ u8 cs[4];      /* strand colour */
    /* 0x02AC */ s32 kc8;
    /* 0x02B0 */ Mtx mtx;
    /* 0x02E0 */ s32 fc;
    /* 0x02E4 */ s32 rfc;
    /* 0x02E8 */ s32 disc_fade;
    /* 0x02EC */ s32 disc_fade_rate;
    /* 0x02F0 */ f32 tab[4][16][33]; /* the disc tables (fx_disc_tables_place_r2) */
    /* 0x23F0 */ s32 disc_spin;
    /* 0x23F4 */ f32 disc_rad_a;
    /* 0x23F8 */ f32 disc_rad_b;
    /* 0x23FC */ s32 disc_prog;
    /* 0x2400 */ s32 disc_lim1;
    /* 0x2404 */ s32 disc_lim2;
    /* 0x2408 */ s32 disc_prog_max;
    /* 0x240C */ s32 disc_rate1;
    /* 0x2410 */ s32 disc_rate2;
    /* 0x2414 */ s32 k2230;
    /* 0x2418 */ u8 rgb[4];
    /* 0x241C */ u8 alpha[17];
    /* 0x242D */ u8 pad242d[0x2430 - 0x242D];
    /* 0x2430 */ s32 po[32];    /* orbit stream progress */
    /* 0x24B0 */ s32 lapo[32];
    /* 0x2530 */ s32 rate_o;
    /* 0x2534 */ s32 trail_step;
    /* 0x2538 */ f32 orbit_radius;
    /* 0x253C */ f32 orbit_width;
    /* 0x2540 */ u8 orbit_col[4];
    /* 0x2544 */ s32 flag;
    /* 0x2548 */ u8 pad2548[0x26C8 - 0x2548];
    /* 0x26C8 */ Vec posd[8];
    /* 0x2728 */ Vec tb1[2][25];
    /* 0x2980 */ Vec tb2[2][25];
    /* 0x2BD8 */ s32 pd[8];
    /* 0x2BF8 */ s32 rate_d;
    /* 0x2BFC */ u8 cd[8];
    /* 0x2C04 */ Vec posc[128];
    /* 0x3204 */ s32 pc[128];
    /* 0x3404 */ s16 lapc[128];
    /* 0x3504 */ f32 f3da8;
    /* 0x3508 */ s32 flag_c;
    /* 0x350C */ s32 rate_c;
    /* 0x3510 */ s32 step_c;
    /* 0x3514 */ s32 k3db8;
    /* 0x3518 */ s32 k3dbc;
    /* 0x351C */ f32 f3dc0;
    /* 0x3520 */ f32 f3dc4;
    /* 0x3524 */ f32 f3dc8;
    /* 0x3528 */ f32 f3dcc;
    /* 0x352C */ f32 f3dd0;
    /* 0x3530 */ f32 f3dd4;
    /* 0x3534 */ u8 c3dd8[4];
    /* 0x3538 */ s32 k3ddc;
    /* 0x353C */ f32 f3de0;
    /* 0x3540 */ f32 f3de4;
    /* 0x3544 */ s16 h3de8[16];
    /* 0x3564 */ s32 light_ph;
    /* 0x3568 */ s32 light_lv;
    /* 0x356C */ s32 light_slot;
    /* 0x3570 */ s32 light_flags;
    /* 0x3574 */ u8 lcol[4];
    /* 0x3578 */ Vec light_pos;
} Z132Beam; /* size 0x3584 */

/* The beam step's scratch: the line length and the trail head, the strands, then the parts' own areas. */
typedef struct Z132BeamScratch {
    /* 0x0000 */ f32 len;
    /* 0x0004 */ Vec head;
    /* 0x0010 */ Vec pts[32][9];
    /* 0x0D90 */ f32 size[32][9];
    /* 0x1210 */ u8 alpha[32];
    /* 0x1230 */ u8 rest[0x2E18 - 0x1230];
} Z132BeamScratch;

/*
 * The column at the attacker (right after Z132Beam): 16 orbiting streams (fx_orbit64c_place_r3, drawn by
 * fx_orbit64b_draw_z132b) and the strand line pair between attachment points 1 and 0 of the first target (only line 0
 * is placed and drawn). Its stage goes to 0xFFFF on frame 0x6E; then it fades for 16 frames and ends.
 */
typedef struct Z132Col {
    /* 0x000 */ GameTexBuf* tex[4];
    /* 0x010 */ u8 pad10[0x20 - 0x10];
    /* 0x020 */ s32 frame;
    /* 0x024 */ s32 stage;
    /* 0x028 */ s32 sub;
    /* 0x02C */ Vec attach1;        /* attachment point 1 of the first target */
    /* 0x038 */ Vec attach0;        /* attachment point 0 */
    /* 0x044 */ f32 f44;
    /* 0x048 */ s32 fade;
    /* 0x04C */ s32 fade_rate;
    /* 0x050 */ s32 w50;
    /* 0x054 */ s32 pa[16];     /* orbit stream progress */
    /* 0x094 */ s32 lapa[16];
    /* 0x0D4 */ s32 rate_a;
    /* 0x0D8 */ s32 trail_step;
    /* 0x0DC */ f32 orbit_radius;
    /* 0x0E0 */ f32 orbit_width;        /* orbit stream width */
    /* 0x0E4 */ u8 ca[4];       /* orbit stream colour */
    /* 0x0E8 */ Mtx lmtx[2];
    /* 0x148 */ Vec la[2];
    /* 0x160 */ Vec lb[2];
    /* 0x178 */ Vec ld[2];
    /* 0x190 */ f32 llen[2];
    /* 0x198 */ s32 pb[32];
    /* 0x218 */ s32 lapb[32];
    /* 0x298 */ s32 rate_b;
    /* 0x29C */ s32 span_b;
    /* 0x2A0 */ f32 strand_radius;
    /* 0x2A4 */ f32 strand_width;
    /* 0x2A8 */ u8 cs[4];
    /* 0x2AC */ s32 k2ac;
    /* 0x2B0 */ s32 k2b0;
    /* 0x2B4 */ s32 k2b4;
    /* 0x2B8 */ s32 k2b8;
    /* 0x2BC */ u8 c2bc[4];
} Z132Col; /* size 0x2C0 */

typedef struct Z132ColScratch {
    /* 0x0000 */ Vec a;
    /* 0x000C */ Vec b;
    /* 0x0018 */ Vec dir;
    /* 0x0024 */ f32 len;
    /* 0x0028 */ u8 pad28[0x34 - 0x28];
    /* 0x0034 */ Vec opts[16][9];   /* orbit streams (fx_orbit64c_place_r3) */
    /* 0x06F4 */ f32 osize[16][9];
    /* 0x0934 */ u8 oalpha[16];
    /* 0x0944 */ Vec pts[32][9];
    /* 0x16C4 */ f32 size[32][9];
    /* 0x1B44 */ u8 alpha[32];
    /* 0x1B64 */ u8 rest[0x1B68 - 0x1B64];
} Z132ColScratch;

struct FxOrbit64bPlaceR4Work;
struct FxOrbit64bPlaceR4Scratch;
struct FxDiscTablesPlaceR2Work;
struct FxDiscTablesPlaceR2Scratch;
struct FxBand2bPlaceR1Work;
struct FxBand2bPlaceR1Scratch;
struct FxModel8MtxR6Work;
struct FxModel8MtxR6Scratch;
struct FxDiscDrawR2Work;
struct FxDiscDrawR2Scratch;
struct FxFnscreenDrawR3Work;
struct FxFnscreenDrawR3Scratch;
struct FxMbDrawR3Work;
struct FxMbDrawR3Scratch;
struct FxOrbit64cPlaceR3Work;
struct FxOrbit64cPlaceR3Scratch;
static void fx_orbit64b_place_r4(void* unused, struct FxOrbit64bPlaceR4Work* w,
                                 struct FxOrbit64bPlaceR4Scratch* s);
static void fx_disc_tables_place_r2(void* unused, struct FxDiscTablesPlaceR2Work* w,
                                    struct FxDiscTablesPlaceR2Scratch* s);
static void fx_band2b_place_r1(void* unused, struct FxBand2bPlaceR1Work* w,
                               struct FxBand2bPlaceR1Scratch* s);
static void fx_model8_mtx_r6(FxWaveCtl* ctl, struct FxModel8MtxR6Work* w, struct FxModel8MtxR6Scratch* s);
static void fx_disc_draw_r2(FxOrbView* view3d, struct FxDiscDrawR2Work* w, void* sv);
static void fx_fnscreen_draw_r3(void* unused, struct FxFnscreenDrawR3Work* w,
                                struct FxFnscreenDrawR3Scratch* s);
static void fx_mb_draw_r3(void* unused, struct FxMbDrawR3Work* w, struct FxMbDrawR3Scratch* s);
static void fx_orbit64c_place_r3(void* unused, struct FxOrbit64cPlaceR3Work* w,
                                 struct FxOrbit64cPlaceR3Scratch* s);
static void fx_orbit64b_draw_z132(Z132Ctl* ctl, Z132Beam* w, Z132BeamScratch* s);
static void fx_strands32_place_z132(Z132Ctl* ctl, Z132Beam* w, Z132BeamScratch* s);
static void fx_streams32_draw_z132(Z132Ctl* ctl, Z132Beam* w, Z132BeamScratch* s);
static void fx_orbit64b_draw_z132b(Z132Ctl* ctl, Z132Col* w, Z132ColScratch* s);
static void fx_strands32_place_z132b(Z132Ctl* ctl, Z132Col* w, Z132ColScratch* s);
static void fx_streams32_draw_z132b(Z132Ctl* ctl, Z132Col* w, Z132ColScratch* s);

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x5D4 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x770 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x9D0 */

/* @text 0xD4C */
/*
 * Start state of the beam (scr80_init.inc at the Z132Beam offsets): six textures (5 when one is missing, else 0),
 * the constants, the 32 strands (strand k starts at -k * (span_b * 32 + 0x4000) / 32), the disc alpha ramp, the 32
 * orbit streams, the two rings of 25 points, the finale timers, the 128 trail points and the light.
 */
static s32 fx_z132_beam_init(Z132Ctl* ctl, s32 cmd, Z132Beam* w)
{
    u32 u;
    u32 k;
    s32 i;
    s32 j;
    s32 ret;
    f32 ring_r;
    f32 zero;
    s32 ang;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL && w->tex[5] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->w94 = 0;
    w->tick = 0;
    w->stage = 0;
    w->k54 = 0x150;
    w->k58 = 0x800;
    w->k5c = 24.0f;
    w->k60 = 16.0f;
    w->line = 0;
    w->span_b = 0x380;
    for (u = 0; u < 32; u++) {
        w->pb[u] = ((s32)(u * -((w->span_b << 5) + 0x4000))) / 32;
        w->lapb[u] = 0;
    }
    w->rate_b = 0x480;
    w->strand_radius = 12.0f;
    w->strand_width = 3.5f;
    w->cs[0] = 0x80;
    w->cs[1] = 0x80;
    w->cs[2] = 0x80;
    w->cs[3] = 0x60;
    w->band_grow = 0;
    w->band_rate = 0x400;
    w->band_radius = 4.0f;
    w->band_outer_scale = 4.0f;
    w->band_outer_scale = 2.0f;
    w->ca[0] = 0xA0;
    w->ca[1] = 0xA0;
    w->ca[2] = 0xFF;
    w->ca[3] = 0x80;
    w->cb[0] = 0;
    w->cb[1] = 0x30;
    w->cb[2] = 0xFF;
    w->cb[3] = 0x80;
    w->band_phase = 0x800;
    w->band_amp = 1.05f;
    w->kc8 = 1;
    w->fc = 0;
    w->rfc = 0x400;
    w->disc_fade = 0;
    w->disc_fade_rate = 0x200;
    w->disc_spin = 0x400;
    w->disc_rad_a = 16.0f;
    w->disc_rad_b = 14.0f;
    w->disc_prog = 0;
    w->disc_lim1 = 0x4000;
    w->disc_rate1 = 0x400;
    w->disc_lim2 = 0x8000;
    w->disc_rate2 = 0x2000;
    w->disc_prog_max = w->disc_lim2;
    w->k2230 = w->disc_lim2;
    w->rgb[0] = 0x10;
    w->rgb[1] = 0x40;
    w->rgb[2] = 0x80;
    w->rgb[3] = 0x60;
    for (i = 0; i < 17; i++) {
        if (i < 8) {
            w->alpha[i] = w->rgb[3];
        } else {
            u8 shell_alpha = w->rgb[3];

            w->alpha[i] = shell_alpha - (s32)(shell_alpha * (i - 8)) / 8;
        }
    }
    w->trail_step = 0x300;
    for (u = 0; u < 32; u++) {
        w->po[u] = ((s32)(u * -0x4000)) / 32;
        w->lapo[u] = 0;
    }
    w->rate_o = 0x600;
    w->orbit_radius = 60.0f;
    zero = 0.0f;
    w->orbit_width = 0.5f;
    w->orbit_col[0] = 0x40;
    w->orbit_col[1] = 0x60;
    w->orbit_col[2] = 0xFF;
    w->orbit_col[3] = 0x60;
    for (i = 0; i < 2; i++) {
        ring_r = 64.0f + 20.0f * (f32)i;
        for (j = 0; j <= 24; j++) {
            ang = (j << 16) / 24;
            w->tb1[i][j].x = ring_r * math_sin(ang);
            w->tb1[i][j].y = zero;
            w->tb1[i][j].z = ring_r * math_sin(ang + 0x4000);
            if (i == 0) {
                w->tb2[i][j].x = 1.3f * (ring_r * math_sin(ang));
                w->tb2[i][j].y = 0.0f;
                w->tb2[i][j].z = 1.3f * (ring_r * math_sin(ang + 0x4000));
            } else {
                w->tb2[i][j].x = 0.7f * (ring_r * math_sin(ang));
                w->tb2[i][j].y = 0.0f;
                w->tb2[i][j].z = 0.7f * (ring_r * math_sin(ang + 0x4000));
            }
        }
    }
    w->pd[0] = 0;
    w->pd[1] = -0x800;
    w->pd[2] = -0x1000;
    w->pd[3] = -0x1800;
    w->pd[4] = -0x2000;
    w->pd[5] = -0x2800;
    w->pd[6] = -0x3000;
    w->pd[7] = -0x3800;
    w->rate_d = 0x280;
    w->flag = 0;
    w->cd[0] = 0x20;
    w->cd[2] = 0x60;
    w->cd[4] = 0xD0;
    w->cd[6] = 0;
    w->cd[1] = 0xE0;
    w->cd[3] = 0xE0;
    w->cd[5] = 0xFF;
    w->cd[7] = 0xFF;
    for (k = 0; k < 128; k++) {
        w->pc[k] = ((s32)(k * -0x4000)) / 128;
        w->lapc[k] = 0;
    }
    w->f3da8 = 0.0f;
    w->flag_c = 0;
    w->c3dd8[0] = 0x20;
    w->c3dd8[1] = 0x60;
    w->c3dd8[2] = 0xFF;
    w->c3dd8[3] = 0x80;
    w->rate_c = 0x287;
    w->step_c = 0;
    w->k3db8 = 0x152;
    w->k3dbc = 0;
    w->f3dc0 = 4.0f;
    w->f3dc4 = 8.0f;
    w->f3dc8 = 6.0f;
    w->f3dcc = 4.0f;
    w->f3dd0 = 8.0f;
    w->f3dd4 = 2.0f;
    w->k3ddc = 2;
    w->f3de0 = 128.0f;
    w->f3de4 = 64.0f;
    w->h3de8[0] = 0x20;
    w->h3de8[4] = 0x20;
    w->h3de8[8] = 0x20;
    w->h3de8[12] = 0x20;
    w->h3de8[1] = 0x60;
    w->h3de8[5] = 0x20;
    w->h3de8[9] = 0x20;
    w->h3de8[13] = 0x20;
    w->h3de8[2] = 0x40;
    w->h3de8[6] = 0;
    w->h3de8[10] = 0x20;
    w->h3de8[14] = 0x20;
    w->h3de8[3] = 0x60;
    w->h3de8[7] = 0x0;
    w->h3de8[11] = 0x20;
    w->h3de8[15] = 0x20;
    w->light_ph = 0;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lcol[0] = 0;
    w->lcol[1] = 0x20;
    w->lcol[2] = 0xFF;
    return ret;
}

/* @text 0x1650 */
/*
 * One frame of the beam: fx_scr80_step with other parts. The source follows the host's while the stage is below 4,
 * the beam is aimed from it to the destination and drawn (orbit shell, disc tables, band, model shells, disc, orbit
 * streams, screen copy, mesh band). Then, between the same two gfx_queue_tex_capture calls, two strand lines from the
 * destination are aimed at attachment points of the b slots (b1 and b2 with three or more targets, b0 and b1 with
 * two, b0 moved 32 units either way along x with one) and their strands placed and drawn. The point light sits at the
 * destination; its phase is pushed from stage 5. Then the progress of every part advances as in fx_scr80_step.
 * (The final test `done == 2` can never be true, as in the scr80 family.)
 */
static void fx_z132_beam_step(FxWaveCtl* ctl, s32 unused, Z132Beam* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    HSD_LightPointDesc desc;
    Z132BeamScratch sc;
    Vec beam_b;
    Vec beam_a;
    GfxOT* ot;
    s32 i;
    s32 k;
    s32 fin;
    s32 done;
    s32 span;

    ot = gfx_get_ot();
    done = 0;
    if (w->stage < 4) {
        w->src0 = ctl->src;
    }
    w->dst = ctl->dst;
    if (w->stage < FX_STAGE_END) {
        w->src = w->src0;
    }
    PSVECSubtract(&w->dst, &w->src, &w->dir);
    sc.len = PSVECMag(&w->dir);
    beam_a = w->src;
    beam_b = w->dst;
    fx_beam_aim(ctl, &beam_a, &beam_b);
    ctl->pos = w->src;
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    fx_beam_mtx(ctl);
    PSMTXCopy(ctl->full, w->mtx);
    sc.head.x = w->src.x + w->dir.x * (f32)w->fc / 16384.0f;
    sc.head.y = w->src.y + w->dir.y * (f32)w->fc / 16384.0f;
    sc.head.z = w->src.z + w->dir.z * (f32)w->fc / 16384.0f;
    gfx_queue_tex_capture(3, ot, -1);
    fx_orbit64b_place_r4((Z132Ctl*)ctl, (struct FxOrbit64bPlaceR4Work*)w, (struct FxOrbit64bPlaceR4Scratch*)&sc);
    fx_disc_tables_place_r2((Z132Ctl*)ctl, (struct FxDiscTablesPlaceR2Work*)w, (struct FxDiscTablesPlaceR2Scratch*)&sc);
    fx_band2b_place_r1((Z132Ctl*)ctl, (struct FxBand2bPlaceR1Work*)w, (struct FxBand2bPlaceR1Scratch*)&sc);
    fx_model8_mtx_r6(ctl, (struct FxModel8MtxR6Work*)w, (struct FxModel8MtxR6Scratch*)&sc);
    fx_disc_draw_r2((FxOrbView*)ctl, (struct FxDiscDrawR2Work*)w, (struct FxDiscDrawR2Scratch*)&sc);
    fx_orbit64b_draw_z132((Z132Ctl*)ctl, w, &sc);
    fx_fnscreen_draw_r3((Z132Ctl*)ctl, (struct FxFnscreenDrawR3Work*)w, (struct FxFnscreenDrawR3Scratch*)&sc);
    fx_mb_draw_r3((Z132Ctl*)ctl, (struct FxMbDrawR3Work*)w, (struct FxMbDrawR3Scratch*)&sc);
    w->src = ctl->dst;
    for (k = 0; k < 2; k++) {
        w->line = k;
        if (((Z132Ctl*)ctl)->nb >= 3) {
            if (k == 0) {
                w->lsrc = w->bpos[1];
            } else {
                w->lsrc = w->bpos[2];
            }
        } else if (((Z132Ctl*)ctl)->nb == 2) {
            if (k == 0) {
                w->lsrc = w->bpos[0];
            } else {
                w->lsrc = w->bpos[1];
            }
        } else {
            w->lsrc = w->bpos[0];
            if (k == 0) {
                w->lsrc.x += 32.0f;
            } else {
                w->lsrc.x = w->lsrc.x - 32.0f;
            }
        }
        w->la[k] = w->dst;
        w->lb[k] = w->lsrc;
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        ctl->pos = w->la[k];
        PSVECSubtract(&w->lb[k], &w->la[k], &w->ld[k]);
        w->llen[k] = PSVECMag(&w->ld[k]);
        {
            Vec beam_b;
            Vec beam_a;

            beam_a = w->la[k];
            beam_b = w->lb[k];
            fx_beam_aim(ctl, &beam_a, &beam_b);
        }
        fx_beam_mtx(ctl);
        PSMTXCopy(ctl->full, w->lmtx[k]);
        fx_strands32_place_z132((Z132Ctl*)ctl, w, &sc);
        fx_streams32_draw_z132((Z132Ctl*)ctl, w, &sc);
    }
    gfx_queue_tex_capture(3, ot, 0);
    if (w->stage < FX_STAGE_DONE) {
        GXColor col;

        desc = desc_tpl;
        w->light_pos = w->dst;
        if (w->light_ph == 1) {
            if (w->light_lv <= 0x4000) {
                w->light_lv += 0x1000;
                if (w->light_lv >= 0x4000) {
                    w->light_lv = 0x4000;
                }
            }
        } else if (w->light_ph == 2) {
            if (w->light_lv >= 0) {
                w->light_lv -= 0x300;
                if (w->light_lv <= 0) {
                    w->light_lv = 0;
                    w->light_ph = 0;
                }
            }
        }
        col.r = (w->lcol[0] * w->light_lv) / 16384;
        col.g = (w->lcol[1] * w->light_lv) / 16384;
        col.b = (w->lcol[2] * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage >= 5) {
        span = (w->span_b << 5) + 0x4000;
        if (w->stage < FX_STAGE_END) {
            if (w->light_ph == 0) {
                w->light_ph = 1;
            }
        } else if (w->light_ph == 1) {
            w->light_ph = 2;
        }
        for (i = 0; i < 32; i++) {
            w->pb[i] += w->rate_b;
            if (span <= w->pb[i]) {
                if (w->stage < FX_STAGE_END) {
                    w->pb[i] -= span;
                    w->lapb[i] += 1;
                } else {
                    w->pb[i] = span;
                }
            }
        }
    }
    if (w->stage >= 1) {
        if (w->stage < FX_STAGE_END) {
            w->band_grow += w->band_rate;
            if (w->band_grow >= 0x4000) {
                w->band_grow = 0x4000;
            }
            if (w->stage >= 5) {
                w->band_grow = 0x8000;
            }
        } else {
            w->band_grow -= w->band_rate;
            if (w->band_grow < 0) {
                w->band_grow = 0;
            }
        }
    }
    if (w->stage >= 1) {
        if (w->stage < 5) {
            w->disc_prog += w->disc_rate1;
            if (w->disc_lim1 <= w->disc_prog) {
                w->disc_prog = w->disc_lim1;
            }
        } else {
            w->disc_prog += w->disc_rate2;
            if (w->disc_lim2 <= w->disc_prog) {
                w->disc_prog = w->disc_lim2;
            }
        }
        if (w->stage >= 4) {
            w->fc += w->rfc;
            if (w->fc >= 0x4000) {
                w->fc = 0x4000;
                if (w->stage < 5) {
                    w->stage = 5;
                }
            }
        }
        if (w->stage < FX_STAGE_END) {
            w->disc_fade = 0x4000;
        } else {
            w->disc_fade -= w->disc_fade_rate;
            if (w->disc_fade <= 0) {
                w->disc_fade = 0;
            }
        }
    }
    if (w->stage >= 1) {
        for (i = 0; i < 32; i++) {
            w->po[i] += w->rate_o;
            if (w->po[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->po[i] -= 0x4000;
                    w->lapo[i] += 1;
                } else {
                    w->po[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 4) {
        for (i = 0; i < 128; i++) {
            if (w->flag_c != 0 && w->pc[i] < 0) {
                w->pc[i] = 0x4000;
            } else {
                w->pc[i] += w->step_c * w->tick + w->rate_c;
            }
            if (w->pc[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->pc[i] -= 0x4000;
                    w->posc[i] = sc.head;
                    if (w->stage >= 5) {
                        w->lapc[i] = 1;
                    }
                } else {
                    w->pc[i] = 0x4000;
                }
            }
        }
    }
    fin = 0;
    if (w->stage >= 5) {
        if (w->stage < FX_STAGE_END) {
            ctl->running = 1;
        }
        for (i = 0; i < 8; i++) {
            w->pd[i] += w->rate_d;
            if (w->pd[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->pd[i] -= 0x4000;
                    w->posd[i] = ctl->p2;
                } else {
                    fin++;
                    w->pd[i] = 0x4000;
                }
            }
        }
        if (fin == 8) {
            done = 1;
        }
    }
    w->tick++;
    if (done == 2) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}

#include "effect/lib/orb/fx_disc_tables_place_r2.inc" /* @text 0x2660 */
#include "effect/lib/motes_burst/fx_mb_draw_r3.inc" /* @text 0x293C */
#include "effect/lib/orb/fx_model8_mtx_r6.inc" /* @text 0x2ED4 */
#include "effect/lib/funnel/fx_fnscreen_draw_r3.inc" /* @text 0x31FC */
#include "effect/lib/funnel/fx_orbit64b_place_r4.inc" /* @text 0x3564 */

/* @text 0x39B8 */
/* fx_scr80_orbit_draw at the beam's offsets: 32 streams of 8 segments (fx_orbit64b_place_r4), every strip sorted with
 * key 0. */
static void fx_orbit64b_draw_z132(Z132Ctl* ctl, Z132Beam* w, Z132BeamScratch* sv)
{
    FxOrbit64bPlaceR4Scratch* s = (FxOrbit64bPlaceR4Scratch*)sv;
    FxQuad1C q;
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 seg_depth[2];
    Vec seg_view[2]; /* view-space ends of the segment */
    Vec end_a;
    Vec end_b;
    f32 width;
    f32 v_top;
    f32 v_bot;
    Vec* view_out; /* out-parameter of the projections */
    f32* depth_out; /* depth out of the second projection */
    GfxOT* ot;
    s32 i;
    s32 k;
    s16 v_row;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    width = w->orbit_width;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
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
    prim_set_tex_keep_mode(&q.hdr, w->tex[4], 0);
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
    if (w->tick % 2 != 0) {
        width = 0.3f * w->orbit_width;
    }
    for (i = 0; i < 32; i++) {
        cr = w->orbit_col[0];
        cg = w->orbit_col[1];
        cb = w->orbit_col[2];
        ca = s->alpha[i];
        q.color.r = cr;
        q.color.g = cg;
        q.color.b = cb;
        q.color.a = ca;
        for (k = 0; k < 8; k++) {
            view_out = &dead.pos;
            depth_out = &seg_depth[1];
            q.v[0].uv.u = 0.0f;
            v_row = k * 0x20;
            v_top = (f32)v_row / 128.0f;
            v_bot = (f32)(v_row + 0x20) / 128.0f;
            q.v[0].uv.v = v_top;
            q.v[1].uv.u = 1.0f;
            q.v[1].uv.v = v_top;
            q.v[2].uv.u = 1.0f;
            q.v[2].uv.v = v_bot;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = v_bot;
            math_world_to_view(&s->pts[i][k], ctl->view, view_out, &seg_depth[0]);
            seg_view[0] = *view_out;
            math_world_to_view(&s->pts[i][k + 1], ctl->view, view_out, depth_out);
            seg_view[1] = *view_out;
            end_b = seg_view[1];
            end_a = seg_view[0];
            fx_strip_quad(out, end_a, end_b, seg_depth, width, width);
            q.v[0].pos = out[0];
            q.v[1].pos = out[1];
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            gfx_submit(&q.hdr, ot, 0);
        }
    }
}

#include "effect/lib/particle_swarm/fx_swarm128_place_r1.inc"
#include "effect/lib/ring/fx_band2b_place_r1.inc" /* @text 0x3D54 */
#include "effect/lib/ring/fx_disc_draw_r2.inc" /* @text 0x3EA4 */

/* @text 0x4228 */
/*
 * The 32 strands of the current strand line (fx_strands32_place_z110's strands with 9 points): stripe frequencies 8
 * and 23 (amplitudes 2816 and 768), the radius strand_radius * sin(the strand's phase + 1.8 * progress), the height 2
 * times the line's length scaled by the progress, the size 4. The alpha full up to 0x3000 of progress, then fading.
 */
static void fx_strands32_place_z132(Z132Ctl* ctl, Z132Beam* w, Z132BeamScratch* s)
{
    s32 line = w->line;
    s32 lap;
    s32 turn_phase;
    s32 turn_alt;
    s32 angle;
    s32 i;
    s32 k;
    s32 turn_seed;
    s32 tilt_seed;
    s32 wave_seed;
    s32 wave_ang1;
    s32 wave_ang2;
    s32 wave_a;
    s32 wave_b;
    s32 wave_c;
    s32 turn_base;
    s32 lag_prog;
    s32 head_prog;
    s32 progress;
    f32 tmp;
    f32 spread;
    f32 pt_z;
    Vec cam;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 32; i++) {
        head_prog = w->pb[i];
        if (head_prog < 0) {
            head_prog = 0;
        } else if (head_prog > 0x4000) {
            head_prog = 0x4000;
        }
        lag_prog = w->pb[i];
        lap = w->lapb[i];
        turn_seed = i * 0x5863 + lap * 0x863;
        tilt_seed = i * 0x2356 + lap * 0x956;
        wave_seed = i * 0x5423 + lap * 0x623;
        turn_phase = turn_seed % 0x10000;
        turn_alt = turn_seed + tilt_seed % 0x3000;
        for (k = 0; k <= 8; k++) {
            progress = lag_prog;
            if (lag_prog <= 0) {
                progress = 0;
            } else if (lag_prog > 0x4000) {
                progress = 0x4000;
            }
            tmp = w->strand_radius * math_sin((s32)((f32)wave_seed + 1.8f * (f32)progress));
            wave_ang1 = progress * 8;
            wave_a = (s32)(2816.0f * math_sin(wave_seed + wave_ang1));
            wave_ang2 = progress * 0x17;
            wave_b = (s32)(768.0f * math_sin(wave_seed + wave_ang2));
            math_sin(tilt_seed + wave_ang1 + 0x4000);
            wave_c = (s32)(768.0f * math_sin(tilt_seed + wave_ang2 + 0x4000));
            if (i % 2 != 0) {
                wave_a = -wave_a;
                wave_b = -wave_b;
                wave_c = -wave_c;
            }
            if (turn_phase <= 0x1000) {
                turn_base = turn_alt;
            } else if (turn_phase > 0x7000 && turn_phase < 0x9000) {
                turn_base = turn_alt;
            } else {
                turn_base = turn_seed;
            }
            angle = turn_base + wave_a + wave_b;
            math_sin(angle + 0x4000);
            spread = tmp * math_sin(angle);
            angle = tilt_seed + wave_a;
            tmp = spread * math_sin(wave_b + angle);
            pt_z = spread * math_sin(wave_c + angle + 0x4000);
            s->pts[i][k].x = tmp;
            s->pts[i][k].y = (2.0f * w->llen[line] * (f32)progress) / 16384.0f;
            s->pts[i][k].z = pt_z;
            s->size[i][k] = 4.0f;
            lag_prog -= w->span_b;
        }
        if (head_prog < 0x3000) {
            s->alpha[i] = w->cs[3];
        } else {
            s->alpha[i] = (w->cs[3] * (0x4000 - head_prog)) / 4096;
        }
    }
}

/* @text 0x465C */
/*
 * Draws the 32 strands of the current strand line as ribbons through their 9 points in the line's frame (eight
 * textured strips, tapering at both ends as in fx_streams32_draw); width and alpha are halved on odd frames, the sort
 * depth is 4 times the depth of the strip's first point.
 */
static void fx_streams32_draw_z132(Z132Ctl* ctl, Z132Beam* w, Z132BeamScratch* s)
{
    FxQuad1C q;
    Vec out[4];
    Vec prev[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec seg_view[2]; /* view-space ends of the segment */
    f32 seg_depth[2];
    Vec* view_out; /* out-parameter of the projections */
    f32* depth_out; /* depth out of the second projection */
    GfxOT* ot;
    s32 line;
    f32 width;
    f32 v_top;
    f32 v_bot;
    s32 i;
    s32 k;
    s16 v_row;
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
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[4], 0);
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
    line = w->line;
    width = w->strand_width;
    if (w->tick % 2 != 0) {
        width *= 0.5f;
    }
    for (i = 0; i < 32; i++) {
        cr = w->cs[0];
        cg = w->cs[1];
        cb = w->cs[2];
        ca = s->alpha[i];
        if (w->tick % 2 != 0) {
            ca /= 2;
        }
        q.color.r = cr;
        q.color.g = cg;
        q.color.b = cb;
        q.color.a = ca;
        for (k = 0; k < 8; k++) {
            view_out = &dead.pos;
            depth_out = &seg_depth[1];
            q.v[0].uv.u = 0.0f;
            v_row = k * 0x20;
            v_top = (f32)v_row / 128.0f;
            v_bot = (f32)(v_row + 0x20) / 128.0f;
            q.v[0].uv.v = v_top;
            q.v[1].uv.u = 1.0f;
            q.v[1].uv.v = v_top;
            q.v[2].uv.u = 1.0f;
            q.v[2].uv.v = v_bot;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = v_bot;
            math_world_to_view(&s->pts[i][k], w->lmtx[line], view_out, &seg_depth[0]);
            seg_view[0] = *view_out;
            math_world_to_view(&s->pts[i][k + 1], w->lmtx[line], view_out, depth_out);
            seg_view[1] = *view_out;
            if (k == 0) {
                fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, 0.0f, width);
                q.v[0].pos = out[0];
                q.v[1].pos = out[1];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
            } else if (k + 1 == 8) {
                fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, width, 0.0f);
                q.v[0].pos = out[0];
                q.v[1].pos = out[1];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
            } else {
                fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, width, width);
                q.v[0].pos = prev[3];
                q.v[1].pos = prev[2];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
            }
            prev[0] = out[0];
            prev[1] = out[1];
            prev[2] = out[2];
            prev[3] = out[3];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * seg_depth[0]));
        }
    }
}

/* @text 0x4C04 */
/*
 * Start state of the column: four textures (5 when one is missing, else 0), the host's scale 1, the 16 orbit
 * streams (stream k starts at -k * 0x4000 / 16), the 32 strands and the stage's colours.
 */
static s32 fx_z132_col_init(Z132Ctl* ctl, s32 cmd, Z132Col* w)
{
    u32 u;
    s32 ret;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x17);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->sub = -1;
    w->w50 = 0;
    w->f44 = 2.5f;
    w->fade = 0;
    w->fade_rate = 0x400;
    w->trail_step = 0x380;
    for (u = 0; u < 16; u++) {
        w->pa[u] = ((s32)(u * -0x4000)) / 16;
        w->lapa[u] = 0;
    }
    w->rate_a = 0x580;
    w->orbit_radius = 10.0f;
    w->orbit_width = 0.2f;
    w->ca[0] = 0x80;
    w->ca[1] = 0x80;
    w->ca[2] = 0x80;
    w->ca[3] = 0x60;
    w->span_b = 0x380;
    for (u = 0; u < 32; u++) {
        w->pb[u] = ((s32)(u * -((w->span_b << 5) + 0x4000))) / 32;
        w->lapb[u] = 0;
    }
    w->rate_b = 0x480;
    w->strand_radius = 2.5f;
    w->strand_width = 0.2f;
    w->cs[0] = 0x80;
    w->cs[1] = 0x80;
    w->cs[2] = 0x80;
    w->cs[3] = 0x60;
    w->k2ac = 0;
    w->k2b0 = 0;
    w->k2b4 = 3;
    w->k2b8 = 4;
    w->c2bc[0] = 0x20;
    w->c2bc[1] = 0x40;
    w->c2bc[2] = 0xFF;
    return ret;
}

/* @text 0x5000 */
/*
 * One frame of the column: aims a frame from attachment point 1 to 0 (also kept for both strand lines), places and
 * draws the orbit streams and strand line 0, advances the streams and strands while the stage is not negative, and
 * from stage 0xFFFF fades out over 16 frames, then ends (stage 0x10000).
 */
static void fx_z132_col_step(FxWaveCtl* ctl, s32 unused, Z132Col* w)
{
    Z132ColScratch sc;
    Z132ColScratch* sc_ptr;
    Vec beam_b;
    Vec beam_a;
    s32 i;
    s32 k;
    s32 span;

    sc_ptr = &sc;
    sc.a = w->attach1;
    sc.b = w->attach0;
    ctl->pos = sc.a;
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    PSVECSubtract(&sc.b, &sc.a, &sc.dir);
    sc.len = PSVECMag(&sc.dir);
    beam_a = sc.a;
    beam_b = sc.b;
    fx_beam_aim(ctl, &beam_a, &beam_b);
    fx_beam_mtx(ctl);
    for (k = 0; k < 2; k++) {
        w->la[k] = sc_ptr->a;
        w->lb[k] = sc_ptr->b;
        ctl->pos = w->la[k];
        PSVECSubtract(&w->lb[k], &w->la[k], &w->ld[k]);
        w->llen[k] = PSVECMag(&w->ld[k]);
        {
            Vec beam_b;
            Vec beam_a;

            beam_a = w->la[k];
            beam_b = w->lb[k];
            fx_beam_aim(ctl, &beam_a, &beam_b);
        }
        fx_beam_mtx(ctl);
        PSMTXCopy(ctl->full, w->lmtx[k]);
    }
    fx_orbit64c_place_r3((Z132Ctl*)ctl, (struct FxOrbit64cPlaceR3Work*)w, (struct FxOrbit64cPlaceR3Scratch*)&sc);
    fx_strands32_place_z132b((Z132Ctl*)ctl, w, &sc);
    fx_orbit64b_draw_z132b((Z132Ctl*)ctl, w, &sc);
    fx_streams32_draw_z132b((Z132Ctl*)ctl, w, &sc);
    if (w->stage >= 0) {
        for (i = 0; i < 16; i++) {
            w->pa[i] += w->rate_a;
            if (w->pa[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->pa[i] -= 0x4000;
                    w->lapa[i] += 1;
                } else {
                    w->pa[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 0) {
        span = (w->span_b << 5) + 0x4000;
        for (i = 0; i < 32; i++) {
            w->pb[i] += w->rate_b;
            if (span <= w->pb[i]) {
                if (w->stage < FX_STAGE_END) {
                    w->pb[i] -= span;
                    w->lapb[i] += 1;
                } else {
                    w->pb[i] = span;
                }
            }
        }
    }
    if (FX_STAGE_END <= w->stage) {
        w->fade += w->fade_rate;
        if (w->fade >= 0x4000) {
            w->fade = 0x4000;
            w->stage = FX_STAGE_DONE;
        }
    }
    w->frame++;
}

#include "effect/lib/funnel/fx_orbit64c_place_r3.inc" /* @text 0x5914 */

/* @text 0x5D08 */
/* The column's 16 orbit streams (fx_orbit64c_place_r3) as ribbons of 8 strips; width and alpha halved on odd frames,
 * sort depth 4 times the first point's. */
static void fx_orbit64b_draw_z132b(Z132Ctl* ctl, Z132Col* w, Z132ColScratch* s)
{
    FxQuad1C q;
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 seg_depth[2];
    Vec seg_view[2]; /* view-space ends of the segment */
    Vec end_a;
    Vec end_b;
    f32 width;
    f32 v_top;
    f32 v_bot;
    Vec* view_out; /* out-parameter of the projections */
    f32* depth_out; /* depth out of the second projection */
    GfxOT* ot;
    s32 i;
    s32 k;
    s16 v_row;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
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
    prim_set_tex_keep_mode(&q.hdr, w->tex[2], 0);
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
    width = w->orbit_width;
    if (w->frame % 2 != 0) {
        width *= 0.5f;
    }
    for (i = 0; i < 16; i++) {
        cr = w->ca[0];
        cg = w->ca[1];
        cb = w->ca[2];
        ca = s->oalpha[i];
        if (w->frame % 2 != 0) {
            ca /= 2;
        }
        q.color.r = cr;
        q.color.g = cg;
        q.color.b = cb;
        q.color.a = ca;
        for (k = 0; k < 8; k++) {
            view_out = &dead.pos;
            depth_out = &seg_depth[1];
            q.v[0].uv.u = 0.0f;
            v_row = k * 0x20;
            v_top = (f32)v_row / 128.0f;
            v_bot = (f32)(v_row + 0x20) / 128.0f;
            q.v[0].uv.v = v_top;
            q.v[1].uv.u = 1.0f;
            q.v[1].uv.v = v_top;
            q.v[2].uv.u = 1.0f;
            q.v[2].uv.v = v_bot;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = v_bot;
            math_world_to_view(&s->opts[i][k], ctl->view, view_out, &seg_depth[0]);
            seg_view[0] = *view_out;
            math_world_to_view(&s->opts[i][k + 1], ctl->view, view_out, depth_out);
            seg_view[1] = *view_out;
            end_b = seg_view[1];
            end_a = seg_view[0];
            fx_strip_quad(out, end_a, end_b, seg_depth, width, width);
            q.v[0].pos = out[0];
            q.v[1].pos = out[1];
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * seg_depth[0]));
        }
    }
}

/* @text 0x60E8 */
/* fx_strands32_place_z132 for the column: strand line 0 only, the height 1.2 times its length. */
static void fx_strands32_place_z132b(Z132Ctl* ctl, Z132Col* w, Z132ColScratch* s)
{
    s32 lap;
    s32 turn_phase;
    s32 turn_alt;
    s32 angle;
    s32 i;
    s32 k;
    s32 turn_seed;
    s32 tilt_seed;
    s32 wave_seed;
    s32 wave_ang1;
    s32 wave_ang2;
    s32 wave_a;
    s32 wave_b;
    s32 wave_c;
    s32 turn_base;
    s32 lag_prog;
    s32 head_prog;
    s32 progress;
    f32 tmp;
    f32 spread;
    f32 pt_z;
    Vec cam;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 32; i++) {
        head_prog = w->pb[i];
        if (head_prog < 0) {
            head_prog = 0;
        } else if (head_prog > 0x4000) {
            head_prog = 0x4000;
        }
        lag_prog = w->pb[i];
        lap = w->lapb[i];
        turn_seed = i * 0x5863 + lap * 0x863;
        tilt_seed = i * 0x2356 + lap * 0x956;
        wave_seed = i * 0x5423 + lap * 0x623;
        turn_phase = turn_seed % 0x10000;
        turn_alt = turn_seed + tilt_seed % 0x3000;
        for (k = 0; k <= 8; k++) {
            progress = lag_prog;
            if (lag_prog <= 0) {
                progress = 0;
            } else if (lag_prog > 0x4000) {
                progress = 0x4000;
            }
            tmp = w->strand_radius * math_sin((s32)((f32)wave_seed + 1.8f * (f32)progress));
            wave_ang1 = progress * 8;
            wave_a = (s32)(2816.0f * math_sin(wave_seed + wave_ang1));
            wave_ang2 = progress * 0x17;
            wave_b = (s32)(768.0f * math_sin(wave_seed + wave_ang2));
            math_sin(tilt_seed + wave_ang1 + 0x4000);
            wave_c = (s32)(768.0f * math_sin(tilt_seed + wave_ang2 + 0x4000));
            if (i % 2 != 0) {
                wave_a = -wave_a;
                wave_b = -wave_b;
                wave_c = -wave_c;
            }
            if (turn_phase <= 0x1000) {
                turn_base = turn_alt;
            } else if (turn_phase > 0x7000 && turn_phase < 0x9000) {
                turn_base = turn_alt;
            } else {
                turn_base = turn_seed;
            }
            angle = turn_base + wave_a + wave_b;
            math_sin(angle + 0x4000);
            spread = tmp * math_sin(angle);
            angle = tilt_seed + wave_a;
            tmp = spread * math_sin(wave_b + angle);
            pt_z = spread * math_sin(wave_c + angle + 0x4000);
            s->pts[i][k].x = tmp;
            s->pts[i][k].y = (1.2f * w->llen[0] * (f32)progress) / 16384.0f;
            s->pts[i][k].z = pt_z;
            s->size[i][k] = 4.0f;
            lag_prog -= w->span_b;
        }
        if (head_prog < 0x3000) {
            s->alpha[i] = w->cs[3];
        } else {
            s->alpha[i] = (w->cs[3] * (0x4000 - head_prog)) / 4096;
        }
    }
}

/* fx_streams32_draw_z132 for the column: strand line 0 in its frame, texture 2. */
static void fx_streams32_draw_z132b(Z132Ctl* ctl, Z132Col* w, Z132ColScratch* s)
{
    FxQuad1C q;
    Vec out[4];
    Vec prev[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec seg_view[2]; /* view-space ends of the segment */
    f32 seg_depth[2];
    Vec* view_out; /* out-parameter of the projections */
    f32* depth_out; /* depth out of the second projection */
    GfxOT* ot;
    s32 line;
    f32 width;
    f32 v_top;
    f32 v_bot;
    s32 i;
    s32 k;
    s16 v_row;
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
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[2], 0);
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
    line = 0;
    width = w->strand_width;
    if (w->frame % 2 != 0) {
        width *= 0.5f;
    }
    for (i = 0; i < 32; i++) {
        cr = w->cs[0];
        cg = w->cs[1];
        cb = w->cs[2];
        ca = s->alpha[i];
        if (w->frame % 2 != 0) {
            ca /= 2;
        }
        q.color.r = cr;
        q.color.g = cg;
        q.color.b = cb;
        q.color.a = ca;
        for (k = 0; k < 8; k++) {
            view_out = &dead.pos;
            depth_out = &seg_depth[1];
            q.v[0].uv.u = 0.0f;
            v_row = k * 0x20;
            v_top = (f32)v_row / 128.0f;
            v_bot = (f32)(v_row + 0x20) / 128.0f;
            q.v[0].uv.v = v_top;
            q.v[1].uv.u = 1.0f;
            q.v[1].uv.v = v_top;
            q.v[2].uv.u = 1.0f;
            q.v[2].uv.v = v_bot;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = v_bot;
            math_world_to_view(&s->pts[i][k], w->lmtx[line], view_out, &seg_depth[0]);
            seg_view[0] = *view_out;
            math_world_to_view(&s->pts[i][k + 1], w->lmtx[line], view_out, depth_out);
            seg_view[1] = *view_out;
            if (k == 0) {
                fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, 0.0f, width);
                q.v[0].pos = out[0];
                q.v[1].pos = out[1];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
            } else if (k + 1 == 8) {
                fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, width, 0.0f);
                q.v[0].pos = out[0];
                q.v[1].pos = out[1];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
            } else {
                fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, width, width);
                q.v[0].pos = prev[3];
                q.v[1].pos = prev[2];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
            }
            prev[0] = out[0];
            prev[1] = out[1];
            prev[2] = out[2];
            prev[3] = out[3];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * seg_depth[0]));
        }
    }
}

/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_n2.inc" /* @text 0x40 */

/* @text 0x17C _unresolved (size 0x458) */
/*
 * The effect function: the start runs the column's start and, when it succeeds, the beam's, then collects the
 * targets. Each frame takes attachment point 0 of a[0] as the source and, on the first frame, the mean of the
 * attachment points of the b slots (kept in the beam) as the second point. Runs the column from frame 0 (between
 * attachment points 1 and 0 of a[0]) and the beam from frame 0x1E. Ends the column on frame 0x6E, pushes the beam's
 * stage to 1, 4, 5 and 0xFFFF on frames 0x28, 0x3F, 0x55 and 0x96, and is done on frame 0xC8.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec zero = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    Z132Ctl* ctl = (Z132Ctl*)arg;
    Z132Beam* w = (Z132Beam*)(ctl + 1);
    Z132Col* col_work = (Z132Col*)((u8*)w + 0x3584);
    Vec pt[2];
    Vec dir;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
        if (fx_z132_col_init(ctl, cmd, col_work) == 0) {
            fx_z132_beam_init(ctl, cmd, w);
        }
        return fx_collect_targets_n2(ctl, cmd);
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
    if (ctl->frame == 0) {
        pt[0].x = 0.0f;
        pt[0].y = 0.0f;
        pt[0].z = 0.0f;
        for (i = 0; i < ctl->nb; i++) {
            model_get_attach_pos(ctl->b[i], 0, &w->bpos[i]);
            PSVECAdd(&pt[0], &w->bpos[i], &pt[0]);
        }
        ctl->p2 = pt[0];
        ctl->p2.x = ctl->p2.x / (f32)ctl->nb;
        ctl->p2.y = ctl->p2.y / (f32)ctl->nb;
        ctl->p2.z = ctl->p2.z / (f32)ctl->nb;
    }
    PSVECSubtract(&ctl->p2, &ctl->src, &ctl->dir);
    if (ctl->frame == 0) {
        ctl->src0 = ctl->src;
        ctl->dst = ctl->p2;
        ctl->dir0 = ctl->dir;
    }
    dir = ctl->dir;
    ctl->dirs.x = dir.x * (f32)ctl->t / 65536.0f;
    ctl->dirs.y = dir.y * (f32)ctl->t / 65536.0f;
    ctl->dirs.z = dir.z * (f32)ctl->t / 65536.0f;
    if (ctl->frame >= 0 && col_work->stage < FX_STAGE_DONE) {
        model_get_attach_pos(ctl->a[0], 1, &col_work->attach1);
        model_get_attach_pos(ctl->a[0], 0, &col_work->attach0);
        fx_z132_col_step((FxWaveCtl*)ctl, cmd, col_work);
    }
    if (ctl->frame >= 0x1E && w->stage < FX_STAGE_DONE) {
        model_get_attach_pos(ctl->a[0], 0, &ctl->src);
        fx_z132_beam_step((FxWaveCtl*)ctl, cmd, w);
    }
    if (ctl->frame >= 0x6E && col_work->stage < FX_STAGE_END) {
        col_work->stage = FX_STAGE_END;
    }
    if (ctl->frame >= 0x28 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 0x3F && w->stage < 4) {
        w->stage = 4;
    }
    if (ctl->frame >= 0x55 && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= 0x96 && w->stage < FX_STAGE_END) {
        w->stage = FX_STAGE_END;
    }
    if (ctl->frame == 0xC8) {
        ctl->done = FX_STAGE_DONE;
        ctl->running = 0;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame > 0x12C) {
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
