/* Effect module z020 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxslifer.h>

/*
 * Effect module z020 (the special attack of Dark Magician, model 0x22, also used by Magician of Black Chaos and Dark
 * Magician #2; each needs Dark Magician Girl on its side): Dark Magician Girl (model 0x306) and one or two partners
 * (model 0x22, 0x2D1 or 0x371, the casters) are posed on stage; a picture of the two is taken at the start and slid
 * onto the screen in two halves, then two beams of sparks, streams and rings run from the two mages' hands to the
 * targets, with a burst of rays, a shell and eight model shells at the target point.
 *
 * The work area (FxZ020Work, +0x30C of the controller FxSlfCtl) and the update's scratch (FxZ020Scratch) are built at
 * run time (not file images). Only the fields the module's own bodies use are named; the shared bodies (the *_z020
 * copies, fx_model8_mtx_r5, fx_rings2_pair_place, fx_sphere32_place_r2) see the same areas through their own views.
 */
typedef struct FxZ020Work {
    /* 0x0000 */ s32 h[3];             /* model slots: Dark Magician Girl, the first and the second partner */
    /* 0x000C */ s32 id[3];            /* their model ids */
    /* 0x0018 */ Vec pos[3];           /* their positions at the start (put back at the end) */
    /* 0x003C */ GameTexBuf* tex[8];   /* 0x2D, 0x28, 0x3A, 0x25, 0x24, 0x12, (the picture), 0x3E */
    /* 0x005C */ f32 depth;            /* view depth of the source point when nearer than the target point, else 0 */
    /* 0x0060 */ Vec hand[2][2];       /* attachment points 0 and 1 of Dark Magician Girl, then of the first partner */
    /* 0x0090 */ u8 pad90[0xA8 - 0x90];
    /* 0x00A8 */ Vec mid;              /* mean of Dark Magician Girl's point 1 and the partner's point 2, 10 higher */
    /* 0x00B4 */ s32 side;             /* side of Dark Magician Girl */
    /* 0x00B8 */ Vec bsrc;             /* the beam's start (mid) */
    /* 0x00C4 */ Vec bdst;             /* the beam's end (the first-frame target point) */
    /* 0x00D0 */ u8 padd0[0xDC - 0xD0];
    /* 0x00DC */ Vec bdir;             /* bdst - bsrc */
    /* 0x00E8 */ s32 beam;             /* the beam being placed and drawn (0, 1) */
    /* 0x00EC */ s32 bstage[2];        /* stage of each beam */
    /* 0x00F4 */ s32 kf4;
    /* 0x00F8 */ Vec path[6];          /* the target points (first frame) */
    /* 0x0140 */ s32 k140;
    /* 0x0144 */ s32 frame;
    /* 0x0148 */ s32 stage;            /* 0: the picture slides in, 1..5 the attack, 0xFFFE/0xFFFF the end */
    /* 0x014C */ f32 near_depth;             /* the nearest depth of the model shells */
    /* 0x0150 */ u8 pad150[0x15C - 0x150];
    /* 0x015C */ s32 k15c;
    /* 0x0160 */ s32 k160;
    /* 0x0164 */ f32 k164;
    /* 0x0168 */ f32 k168;
    /* 0x016C */ Vec corner[2][4];     /* the two halves of the picture */
    /* 0x01CC */ s32 slide[2];         /* how far each half still has to slide (from 0x4000 to 0) */
    /* 0x01D4 */ s32 pic_alpha;
    /* 0x01D8 */ s32 pic_level;
    /* 0x01DC */ f32 scr_w;
    /* 0x01E0 */ f32 scr_h;
    /* 0x01E4 */ s16 rect[4][2];       /* the two halves as left, top, right, bottom (written, never read) */
    /* 0x01F4 */ s32 flash_alpha;
    /* 0x01F8 */ s32 flash_level;      /* the white flash before the attack */
    /* 0x01FC */ Vec ring_org;         /* fx_rings2_pair_place, fx_rings2_draw_z020 */
    /* 0x0208 */ f32 ring_k;
    /* 0x020C */ f32 ring_k2;
    /* 0x0210 */ s32 ring_odd_base;
    /* 0x0214 */ f32 ring_odd_mul;
    /* 0x0218 */ s32 ring_grow[2];
    /* 0x0220 */ s32 ring_rate;
    /* 0x0224 */ u8 ring_ca[4][2];     /* per component, per beam */
    /* 0x022C */ u8 ring_cb[4][2];
    /* 0x0234 */ u8 pad234[0x2E4 - 0x234];
    /* 0x02E4 */ s32 laps1[2][32];     /* a stream set that only the start fills */
    /* 0x03E4 */ s32 prog1[2][32];
    /* 0x04E4 */ s32 rate1;
    /* 0x04E8 */ s32 lag1;
    /* 0x04EC */ f32 k4ec;
    /* 0x04F0 */ f32 k4f0;
    /* 0x04F4 */ u8 col1[4];
    /* 0x04F8 */ s32 k4f8;
    /* 0x04FC */ Mtx mtx;              /* the beam's matrix */
    /* 0x052C */ s32 head[2];          /* the trail head of each beam (0 to 0x4000 along the beam) */
    /* 0x0534 */ s32 head_rate[2];
    /* 0x053C */ s32 mb_fade;
    /* 0x0540 */ s32 mb_fade_rate;
    /* 0x0544 */ f32 ta[16][33];       /* the shell's tables (fx_mb_place_z020) */
    /* 0x0D84 */ f32 tb[16][33];
    /* 0x15C4 */ f32 tc[16][33];
    /* 0x1E04 */ f32 td[16][33];
    /* 0x2644 */ s32 mb_spin;
    /* 0x2648 */ f32 mb_r0;
    /* 0x264C */ f32 mb_r1;
    /* 0x2650 */ s32 grow[2];          /* per beam */
    /* 0x2658 */ s32 grow_rate[2];
    /* 0x2660 */ u8 shell_col[4];
    /* 0x2664 */ u8 ramp[17];
    /* 0x2675 */ u8 pad2675[0x2678 - 0x2675];
    /* 0x2678 */ s32 prog2[2][32];     /* the orbiting streams (fx_scr80_orbit_place_z020) */
    /* 0x2778 */ s32 laps2[2][32];
    /* 0x2878 */ s32 rate2;
    /* 0x287C */ s32 lag2;
    /* 0x2880 */ f32 orbit_radius;
    /* 0x2884 */ f32 orbit_width;
    /* 0x2888 */ u8 col2[4];
    /* 0x288C */ s32 shell_blend;            /* blend of the shell textures */
    /* 0x2890 */ Mtx mmtx[8];          /* the model shells (fx_model8_mtx_r5) */
    /* 0x2A10 */ Vec morg[8];
    /* 0x2A70 */ Vec inner[2][25];
    /* 0x2CC8 */ Vec outer[2][25];
    /* 0x2F20 */ s32 mprog[8];
    /* 0x2F40 */ s32 mrate;
    /* 0x2F44 */ u8 mcol[4][2];
    /* 0x2F4C */ Vec orga[2][80];      /* the hand sparks of each beam (fx_hand_sparks_place_z020) */
    /* 0x36CC */ s32 proga[2][80];
    /* 0x394C */ s16 flaga[2][80];
    /* 0x3A8C */ f32 flick_a;
    /* 0x3A90 */ s32 k3a90;
    /* 0x3A94 */ s32 ratea;
    /* 0x3A98 */ s32 k3a98;
    /* 0x3A9C */ s32 k3a9c;
    /* 0x3AA0 */ s32 spina;
    /* 0x3AA4 */ f32 ka[6];
    /* 0x3ABC */ u8 cola[4];
    /* 0x3AC0 */ s32 k3ac0;
    /* 0x3AC4 */ f32 k3ac4;
    /* 0x3AC8 */ f32 k3ac8;
    /* 0x3ACC */ u8 pad3acc[0x3AEC - 0x3ACC];
    /* 0x3AEC */ s32 sphere_prog;
    /* 0x3AF0 */ s32 sphere_rate;
    /* 0x3AF4 */ s16 sphere_done;
    /* 0x3AF6 */ u8 pad3af6[2];
    /* 0x3AF8 */ s32 sphere_left;
    /* 0x3AFC */ s32 sphere_seed;
    /* 0x3B00 */ f32 sph_rad_start;
    /* 0x3B04 */ f32 sph_size_a;
    /* 0x3B08 */ f32 sph_size_b;
    /* 0x3B0C */ f32 sph_rad;
    /* 0x3B10 */ s16 h3b10[6];
    /* 0x3B1C */ u8 ray_col[3];
    /* 0x3B1F */ u8 c3b1f[3];
    /* 0x3B22 */ u8 sph_alpha;
    /* 0x3B23 */ u8 sph_amax;
    /* 0x3B24 */ Vec orgb[96];         /* the sparks at the target (fx_scr80_swarm_place_z020a, fx_dst_sparks_draw_z020) */
    /* 0x3FA4 */ s32 progb[96];
    /* 0x4124 */ s16 flagb[96];
    /* 0x41E4 */ f32 flick_b;
    /* 0x41E8 */ s32 k41e8;
    /* 0x41EC */ s32 rateb;
    /* 0x41F0 */ s32 k41f0;
    /* 0x41F4 */ s32 k41f4;
    /* 0x41F8 */ s32 spinb;
    /* 0x41FC */ f32 kb[6];
    /* 0x4214 */ u8 colb[4];
    /* 0x4218 */ s32 k4218;
    /* 0x421C */ f32 k421c;
    /* 0x4220 */ f32 k4220;
    /* 0x4224 */ u8 pad4224[0x4244 - 0x4224];
    /* 0x4244 */ s32 light_state;      /* 0 off, 1 brightening, 2 fading */
    /* 0x4248 */ s32 light_level;
    /* 0x424C */ s32 light_slot;
    /* 0x4250 */ s32 light_type;
    /* 0x4254 */ u8 light_rgb[4];
    /* 0x4258 */ Vec light_pos;
} FxZ020Work; /* size 0x4264 */

/* The update's scratch (at +0x140 of its stack frame): the beam length and the trail head, then the parts' own
 * areas. */
typedef struct FxZ020Scratch {
    /* 0x0000 */ f32 len;
    /* 0x0004 */ Vec head;
    /* 0x0010 */ u8 pad10[0x1A30 - 0x10];
    /* 0x1A30 */ f32 ring_zr;          /* fx_rings2_pair_place */
    /* 0x1A34 */ f32 ring_x[34];
    /* 0x1ABC */ f32 ring_y[34];
    /* 0x1B44 */ u8 pad1b44[0x1CE0 - 0x1B44]; /* the sphere (fx_sphere32_place_r2) */
    /* 0x1CE0 */ Vec mb_org;
    /* 0x1CEC */ u8 pad1cec[0x1D00 - 0x1CEC];
    /* 0x1D00 */ Vec ptsa[80];         /* fx_hand_sparks_place_z020 */
    /* 0x20C0 */ f32 sizea[80];
    /* 0x2200 */ u8 alphaa[80];
    /* 0x2250 */ Vec ptsb[96];         /* fx_scr80_swarm_place_z020a */
    /* 0x26D0 */ Vec ptsb2[96];
    /* 0x2B50 */ f32 sizeb[96];
    /* 0x2CD0 */ u8 alphab[96];
    /* 0x2D30 */ Vec pts2[32][9];      /* fx_scr80_orbit_place_z020 */
    /* 0x3AB0 */ f32 size2[32][9];
    /* 0x3F30 */ u8 alpha2[32];
    /* 0x3F50 */ u8 malpha[8][2];      /* fx_model8_mtx_r5 */
} FxZ020Scratch;

/* The views of the shared bodies (defined in their .inc files). */
struct FxModel8MtxR5Work;
struct FxModel8MtxR5Scratch;
struct FxModel8DrawR3Z020Work;
struct FxModel8DrawR3Z020Scratch;
struct FxScr80OrbitDrawZ020Work;
struct FxOrbit64bPlaceR2Scr80Scratch;
struct FxRings2PairWork;
struct FxRings2PairScratch;
struct FxScr80SwarmPlaceZ020aWork;
struct FxScr80SwarmPlaceZ020aScratch;
struct FxSphere32PlaceR2Work;
struct FxSphere32PlaceR2Scratch;
struct FxCh125RaysDrawZ020Work;
struct FxCh125RaysDrawZ020Scratch;

static s32 fx_scr80_init_z020(FxSlfCtl* ctl, s32 cmd, FxZ020Work* w);
static void fx_hrp_portrait_draw_z020(FxSlfCtl* ctl, s32 cmd, FxZ020Work* w);
static void fx_scr80_step_z020(FxSlfCtl* ctl, s32 cmd, FxZ020Work* w);
static void fx_mb_place_z020(FxSlfCtl* ctl, FxZ020Work* w, FxZ020Scratch* s);
static void fx_mb_draw_z020(FxSlfCtl* ctl, FxZ020Work* w, FxZ020Scratch* s);
static void fx_model8_mtx_r5(FxWaveCtl* ctl, struct FxModel8MtxR5Work* w, struct FxModel8MtxR5Scratch* s);
static void fx_model8_draw_z020(void* unused, struct FxModel8DrawR3Z020Work* w,
                                struct FxModel8DrawR3Z020Scratch* s);
static void fx_scr80_orbit_place_z020(FxSlfCtl* ctl, FxZ020Work* w, FxZ020Scratch* s);
static void fx_scr80_orbit_draw_z020(FxWaveHost230* host, struct FxScr80OrbitDrawZ020Work* w,
                                     struct FxOrbit64bPlaceR2Scr80Scratch* s);
static void fx_rings2_pair_place(void* unused, struct FxRings2PairWork* w, struct FxRings2PairScratch* s);
static void fx_rings2_draw_z020(FxSlfCtl* ctl, FxZ020Work* w, FxZ020Scratch* s);
static void fx_hand_sparks_place_z020(FxSlfCtl* ctl, FxZ020Work* w, FxZ020Scratch* s);
static void fx_hand_sparks_draw_z020(FxSlfCtl* ctl, FxZ020Work* w, FxZ020Scratch* s);
static void fx_picture_halves_draw_z020(FxSlfCtl* ctl, FxZ020Work* w, FxZ020Scratch* s);
static void fx_scr80_swarm_place_z020a(void* unused, struct FxScr80SwarmPlaceZ020aWork* w,
                                       struct FxScr80SwarmPlaceZ020aScratch* s);
static void fx_dst_sparks_draw_z020(FxSlfCtl* ctl, FxZ020Work* w, FxZ020Scratch* s);
static void fx_sphere32_place_r2(void* unused, struct FxSphere32PlaceR2Work* w,
                                 struct FxSphere32PlaceR2Scratch* s);
static void fx_ch125_rays_draw_z020(FxWaveCtl* host, struct FxCh125RaysDrawZ020Work* w,
                                    struct FxCh125RaysDrawZ020Scratch* s);

#include "effect/lib/pool_prefix.inc"

/* @text 0x2EC _unresolved: defined at the end of the file */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x980 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xB1C */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xD7C */
/* @text 0x10F8 */
/*
 * Start state of z020 (needs only the work area): textures 0x3E, 0x2D, 0x28, 0x3A, 0x25, 0x24, 0x12 (the result is 5
 * when one of the six checked is missing, else 0), the picture halves at full slide, the stream, shell, ring, model and
 * spark sets with their progress spread over a lap, the light off in slot 3, type 4.
 */
static s32 fx_scr80_init_z020(FxSlfCtl* ctl, s32 cmd, FxZ020Work* w)
{
    int t;
    u32 u;
    s32 i;
    s32 j;
    s32 ret;
    f32 ring_r;
    s32 ang;
    int k;

    w->tex[7] = (GameTexBuf*)asset_get_image(4, 0, 0x3E);
    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL &&
        w->tex[5] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->k140 = 0;
    w->frame = 0;
    w->stage = 0;
    w->near_depth = 0.0f;
    w->k15c = 0x150;
    w->k160 = 0x800;
    w->k164 = 24.0f;
    w->k168 = 16.0f;
    w->beam = 0;
    w->bstage[0] = 0;
    w->bstage[1] = 0;
    w->slide[0] = 0x4000;
    w->rect[0][0] = 0;
    w->rect[1][0] = 0;
    w->rect[2][0] = 0x280;
    w->rect[3][0] = 0xF0;
    w->slide[1] = 0x4000;
    w->rect[0][1] = 0;
    w->rect[1][1] = 0xF0;
    w->rect[2][1] = 0x280;
    w->rect[3][1] = 0xF0;
    w->scr_w = 640.0f;
    w->scr_h = 480.0f;
    w->pic_alpha = 0x80;
    w->pic_level = 0x4000;
    w->flash_alpha = 0x80;
    w->flash_level = 0;
    w->kf4 = 0;
    w->lag1 = 0x380;
    for (t = 0; t < 2; t++) {
        for (u = 0; u < 32; u++) {
            w->prog1[t][u] = ((s32)(u * -((w->lag1 << 5) + 0x4000))) / 32;
            w->laps1[t][u] = 0;
        }
    }
    w->rate1 = 0x480;
    w->k4ec = 10.0f;
    w->k4f0 = 3.5f;
    w->col1[0] = 0x80;
    w->col1[1] = 0x80;
    w->col1[2] = 0x80;
    w->col1[3] = 0x60;
    w->ring_grow[0] = 0;
    w->ring_grow[1] = 0;
    w->ring_rate = 0x200;
    w->ring_k = 4.0f;
    w->ring_k2 = 2.0f;
    w->ring_ca[0][0] = 0x80;
    w->ring_ca[1][0] = 0x80;
    w->ring_ca[2][0] = 0x80;
    w->ring_ca[3][0] = 0x80;
    w->ring_cb[0][0] = 0x20;
    w->ring_cb[1][0] = 0x40;
    w->ring_cb[2][0] = 0x20;
    w->ring_cb[3][0] = 0x80;
    w->ring_ca[0][1] = 0xB0;
    w->ring_ca[1][1] = 0x80;
    w->ring_ca[2][1] = 0xFF;
    w->ring_ca[3][1] = 0x80;
    w->ring_cb[0][1] = 0x80;
    w->ring_cb[1][1] = 0;
    w->ring_cb[2][1] = 0xFF;
    w->ring_cb[3][1] = 0x80;
    w->ring_odd_base = 0x800;
    w->ring_odd_mul = 1.05f;
    w->sph_rad_start = 80.0f;
    w->sph_size_a = 2.0f;
    w->sph_size_b = 8.0f;
    w->sphere_prog = 0;
    w->sphere_done = 0;
    w->sphere_left = 0;
    w->sph_rad = w->sph_rad_start;
    w->ray_col[0] = 0x80;
    w->ray_col[1] = 0x60;
    w->ray_col[2] = 0x40;
    w->c3b1f[0] = 0x60;
    w->c3b1f[1] = 0x40;
    w->c3b1f[2] = 0x20;
    w->sph_amax = 0x80;
    w->sph_alpha = w->sph_amax;
    w->sphere_rate = 0x800;
    w->sphere_seed = 0x285;
    w->h3b10[0] = 0x80;
    w->h3b10[1] = 0x80;
    w->h3b10[2] = 0;
    w->h3b10[3] = 0;
    w->h3b10[4] = 0x20;
    w->h3b10[5] = 0x20;
    w->k4f8 = 1;
    w->head[0] = 0;
    w->head[1] = 0;
    w->head_rate[0] = 0x400;
    w->head_rate[1] = 0x400;
    w->mb_fade = 0;
    w->mb_fade_rate = 0x200;
    w->mb_spin = 0x400;
    w->mb_r0 = 10.0f;
    w->mb_r1 = 10.0f;
    w->grow[0] = 0;
    w->grow[1] = 0;
    w->grow_rate[0] = 0x400;
    w->grow_rate[1] = 0x180;
    w->shell_col[0] = 0x80;
    w->shell_col[1] = 0x80;
    w->shell_col[2] = 0x80;
    w->shell_col[3] = 0x60;
    for (i = 0; i < 17; i++) {
        if (i < 8) {
            w->ramp[i] = w->shell_col[3];
        } else {
            u8 shell_alpha = w->shell_col[3];
            w->ramp[i] = shell_alpha - (shell_alpha * (i - 8)) / 8;
        }
    }
    w->lag2 = 0x300;
    for (t = 0; t < 2; t++) {
        for (u = 0; u < 32; u++) {
            w->prog2[t][u] = ((s32)(u * -((w->lag2 * 8) + 0x4000))) / 32;
            w->laps2[t][u] = 0;
        }
    }
    w->rate2 = 0x600;
    w->orbit_radius = 40.0f;
    w->orbit_width = 0.5f;
    w->col2[0] = 0x80;
    w->col2[1] = 0x80;
    w->col2[2] = 0xFF;
    w->col2[3] = 0x80;
    for (i = 0; i < 2; i++) {
        ring_r = 96.0f + 20.0f * (f32)i;
        for (j = 0; j <= 24; j++) {
            ang = (j << 16) / 24;
            w->inner[i][j].x = ring_r * math_sin(ang);
            w->inner[i][j].y = 0.0f;
            w->inner[i][j].z = ring_r * math_sin(ang + 0x4000);
            if (i == 0) {
                w->outer[i][j].x = 1.2f * (ring_r * math_sin(ang));
                w->outer[i][j].y = 0.0f;
                w->outer[i][j].z = 1.2f * (ring_r * math_sin(ang + 0x4000));
            } else {
                w->outer[i][j].x = 0.8f * (ring_r * math_sin(ang));
                w->outer[i][j].y = 0.0f;
                w->outer[i][j].z = 0.8f * (ring_r * math_sin(ang + 0x4000));
            }
        }
    }
    w->mprog[0] = 0;
    w->mprog[1] = -0x800;
    w->mprog[2] = -0x1000;
    w->mprog[3] = -0x1800;
    w->mprog[4] = -0x2000;
    w->mprog[5] = -0x2800;
    w->mprog[6] = -0x3000;
    w->mprog[7] = -0x3800;
    w->mrate = 0x450;
    w->shell_blend = 0;
    w->mcol[0][0] = 0xD0;
    w->mcol[1][0] = 0x80;
    w->mcol[2][0] = 0x80;
    w->mcol[3][0] = 0;
    w->mcol[0][1] = 0xFF;
    w->mcol[1][1] = 0xD0;
    w->mcol[2][1] = 0xD0;
    w->mcol[3][1] = 0xFF;
    for (t = 0; t < 2; t++) {
        for (k = 0; k < 80; k++) {
            w->proga[t][k] = (k * -0x4000) / 80;
            w->flaga[t][k] = 0;
        }
    }
    w->flick_a = 0.0f;
    w->k3a90 = 0;
    w->cola[0] = 0;
    w->cola[1] = 0x60;
    w->cola[2] = 0x80;
    w->cola[3] = 0x80;
    w->ratea = 0x287;
    w->k3a98 = 0;
    w->k3a9c = 0x152;
    w->spina = 0;
    w->ka[0] = 4.0f;
    w->ka[1] = 8.0f;
    w->ka[2] = 6.0f;
    w->ka[3] = 2.0f;
    w->ka[4] = 4.0f;
    w->ka[5] = 2.0f;
    w->k3ac0 = 1;
    w->k3ac4 = 128.0f;
    w->k3ac8 = 64.0f;
    for (t = 0; t < 96; t++) {
        w->progb[t] = (t * -0x4000) / 96;
        w->flagb[t] = 0;
    }
    w->flick_b = 0.0f;
    w->k41e8 = 0;
    w->colb[0] = 0x80;
    w->colb[1] = 0x50;
    w->colb[2] = 0x20;
    w->colb[3] = 0x30;
    w->rateb = 0x427;
    w->k41f0 = 0;
    w->k41f4 = 0x152;
    w->spinb = 0;
    w->kb[0] = 8.0f;
    w->kb[1] = 40.0f;
    w->kb[2] = 6.0f;
    w->kb[3] = 4.0f;
    w->kb[4] = 24.0f;
    w->kb[5] = 8.0f;
    w->k4218 = 1;
    w->k421c = 128.0f;
    w->k4220 = 64.0f;
    w->light_state = 0;
    w->light_level = 0;
    w->light_slot = 3;
    w->light_type = 4;
    w->light_rgb[0] = 0xFF;
    w->light_rgb[1] = 0x20;
    w->light_rgb[2] = 0xFF;
    return ret;
}
/* @text 0x1D5C */
/*
 * The picture taken on the first frame: Dark Magician Girl and the first partner are each drawn once with their own
 * camera into one half of the screen (Dark Magician Girl the left, a partner the right), lit by a white point light at
 * the eye and posed at a fixed frame of animation set 0. Then the screen is copied into texture slot 3 and cleared. A
 * model id other than the three cases keeps the previous camera (on the first model: undefined values, as in the
 * original).
 */
static void fx_hrp_portrait_draw_z020(FxSlfCtl* ctl, s32 cmd, FxZ020Work* w)
{
    ModelXform xform = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } };
    static const Vec eye_a = { 0.5f, 19.4f, 4.5f };
    static const Vec int_a = { 1.7f, 20.3f, -8.8f };
    static const Scissor sc_a = { 0, 0x140, 0, 0x1E0 };
    static const HSD_RectS16 vp_a = { 0, 0x280, 0, 0x1E0 };
    static const Vec eye_b = { 3.4f, 21.8f, 0.2f };
    static const Vec int_b = { -56.3f, 21.8f, 11.6f };
    static const Scissor sc_b = { 0x140, 0x280, 0, 0x1E0 };
    static const HSD_RectS16 vp_b = { 0, 0x280, 0, 0x1E0 };
    static const Vec eye_c = { 3.4f, 24.1f, 3.3f };
    static const Vec int_c = { -157.0f, 22.0f, -1.5f };
    static const Scissor sc_c = { 0x140, 0x280, 0, 0x1E0 };
    static const HSD_RectS16 vp_c = { 0, 0x280, 0, 0x1E0 };
    static const GXColor c_white = { 0xFF, 0xFF, 0xFF, 0xFF };
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    ModelAnim anim;
    Vec interest;
    Vec eye;
    HSD_LightPointDesc desc;
    Scissor scissor;
    HSD_RectS16 viewport;
    GXColor col;
    f32 frame;
    s32 i;
    s32 set;

#ifdef TARGET_PC
    /* The original leaves these undefined for a model id outside the three cases. */
    eye = eye_a;
    interest = int_a;
    scissor = sc_a;
    viewport = vp_a;
    set = 0;
    frame = 21.0f;
#endif
    for (i = 0; i < 2; i++) {
        if (w->id[i] == 0x306) {
            set = 0;
            eye = eye_a;
            frame = 21.0f;
            interest = int_a;
            scissor = sc_a;
            viewport = vp_a;
        } else if (w->id[i] == 0x22 || w->id[i] == 0x371) {
            set = 0;
            eye = eye_b;
            frame = 28.0f;
            interest = int_b;
            scissor = sc_b;
            viewport = vp_b;
        } else if (w->id[i] == 0x2D1) {
            set = 0;
            eye = eye_c;
            frame = 76.0f;
            interest = int_c;
            scissor = sc_c;
            viewport = vp_c;
        }
        if (cam_push(&eye, &interest, &scissor, &viewport) != 0) {
            light_end(-1);
            col = c_white;
            desc = desc_tpl;
            light_set_point(3, 4, &col, &eye, &desc);
            light_begin(3);
            model_anim_init(&anim);
            anim.set[0] = set;
            anim.chan[0].frame = frame;
#ifdef TARGET_PC
            /* PC: the slot is a 32-bit handle; the console parks the draw result there until the screen copy. */
            if (model_capture(w->h[i], &anim, &xform, 4, NULL, NULL, NULL, NULL, 0) != NULL) {
                model_capture_end();
            }
#else
            w->tex[6] = (GameTexBuf*)model_capture(w->h[i], &anim, &xform, 4, NULL, NULL, NULL, NULL, 0);
            if (w->tex[6] != NULL) {
                model_capture_end();
            }
#endif
            cam_pop();
        }
    }
    w->tex[6] = (GameTexBuf*)fx_tex_slot_get(3);
    efb_tex_capture(w->tex[6], 0, 1);
    gfx_cmd_color_update(1);
    gfx_cmd_alpha_update(1);
    gfx_set_z_mode(3);
    gfx_fill_backdrop();
    gfx_set_z_mode(-1);
    gfx_cmd_alpha_update(-1);
    gfx_cmd_color_update(-1);
}
/* @text 0x2058 */
/*
 * One frame of z020: the view depth of the source point (kept when it is nearer than the target point), then for each
 * of the two beams: the beam from `mid` to the target point, the effect transform aimed along it and moved to the trail
 * head (written out as in fx_beam_aim / fx_beam_mtx), copied to the work area, and the place and draw calls (the hand
 * sparks for both beams, everything else for the first). Then the light at the trail head, the picture and flash
 * stages, and the progress of every set. The model shells count the shells that reached their end, but the effect only
 * ends itself when that count is 2 while the variable is only ever set to 1 (as in the original), so the effect
 * function's frame limit ends it.
 */
static void fx_scr80_step_z020(FxSlfCtl* ctl, s32 cmd, FxZ020Work* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    FxZ020Scratch sc;
    FxPrim1 dead;
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx local_mtx;
    Mtx rot_mtx;
    HSD_LightPointDesc desc;
    Vec beam_b;
    Vec beam_a;
    Vec beam_dir;
    Vec rot;
    f32 depth[2];
    GfxOT* ot;
    GXColor col;
    f32 len;
    s32 b;
    s32 i;
    s32 n;
    s32 done;
    s32 lim;

    ot = gfx_get_ot();
    done = 0;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    math_world_to_view(&ctl->src, ctl->view, &dead.pos, &depth[0]);
    math_world_to_view(&ctl->p20, ctl->view, &dead.pos, &depth[1]);
    if (depth[0] < depth[1]) {
        w->depth = depth[0];
    } else {
        w->depth = 0.0f;
    }
    if (w->stage >= 4) {
        gfx_queue_tex_capture(3, ot, -1);
    }
    w->bdst = ctl->p20;
    for (b = 0; b < 2; b++) {
        w->beam = b;
        w->bsrc = w->mid;
        PSVECSubtract(&w->bdst, &w->bsrc, &w->bdir);
        sc.len = PSVECMag(&w->bdir);
        beam_a = w->bsrc;
        beam_b = w->bdst;
        PSVECSubtract(&beam_b, &beam_a, &beam_dir);
        len = fx_sqrtf(beam_dir.x * beam_dir.x + beam_dir.z * beam_dir.z);
        ctl->rx = (s32)(32768.0f * fx_atan2(len, beam_dir.y) / 3.1415927f);
        ctl->ry = (s32)(32768.0f * fx_atan2(beam_dir.x, beam_dir.z) / 3.1415927f);
        ctl->rz = 0;
        sc.head.x = w->bsrc.x + (w->bdir.x * (f32)w->head[b]) / 16384.0f;
        sc.head.y = w->bsrc.y + (w->bdir.y * (f32)w->head[b]) / 16384.0f;
        sc.head.z = w->bsrc.z + (w->bdir.z * (f32)w->head[b]) / 16384.0f;
        ctl->pos = sc.head;
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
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
        PSMTXCopy(ctl->full, w->mtx);
        if (b == 0) {
            fx_picture_halves_draw_z020(ctl, w, &sc);
        }
        fx_hand_sparks_place_z020(ctl, w, &sc);
        if (b == 0) {
            fx_scr80_swarm_place_z020a(ctl, (struct FxScr80SwarmPlaceZ020aWork*)w,
                                       (struct FxScr80SwarmPlaceZ020aScratch*)&sc);
            fx_mb_place_z020(ctl, w, &sc);
            fx_rings2_pair_place(ctl, (struct FxRings2PairWork*)w, (struct FxRings2PairScratch*)&sc);
            fx_scr80_orbit_place_z020(ctl, w, &sc);
            fx_sphere32_place_r2(ctl, (struct FxSphere32PlaceR2Work*)w,
                                 (struct FxSphere32PlaceR2Scratch*)&sc);
        }
        if (b == 0) {
            fx_model8_mtx_r5((FxWaveCtl*)ctl, (struct FxModel8MtxR5Work*)w,
                             (struct FxModel8MtxR5Scratch*)&sc);
        }
        if (w->stage < FX_STAGE_END) {
            fx_hand_sparks_draw_z020(ctl, w, &sc);
            if (b == 0) {
                fx_ch125_rays_draw_z020((FxWaveCtl*)ctl, (struct FxCh125RaysDrawZ020Work*)w,
                                        (struct FxCh125RaysDrawZ020Scratch*)&sc);
                fx_dst_sparks_draw_z020(ctl, w, &sc);
                fx_rings2_draw_z020(ctl, w, &sc);
                fx_scr80_orbit_draw_z020((FxWaveHost230*)ctl, (struct FxScr80OrbitDrawZ020Work*)w,
                                         (struct FxOrbit64bPlaceR2Scr80Scratch*)&sc);
                fx_mb_draw_z020(ctl, w, &sc);
                fx_model8_draw_z020(ctl, (struct FxModel8DrawR3Z020Work*)w,
                                    (struct FxModel8DrawR3Z020Scratch*)&sc);
            }
        }
    }
    if (w->stage >= 4) {
        gfx_queue_tex_capture(3, ot, (u32)(4.0f * w->depth));
    }
    if (w->stage > 0 && w->stage < FX_STAGE_DONE) {
        desc = desc_tpl;
        w->light_pos = sc.head;
        if (w->light_state == 1) {
            if (w->light_level <= 0x4000) {
                w->light_level += 0x1000;
                if (w->light_level >= 0x4000) {
                    w->light_level = 0x4000;
                }
            }
        } else if (w->light_state == 2) {
            if (w->light_level >= 0) {
                w->light_level -= 0x300;
                if (w->light_level <= 0) {
                    w->light_level = 0;
                    w->light_state = 0;
                }
            }
        }
        col.r = w->light_rgb[0] * w->light_level / 16384;
        col.g = w->light_rgb[1] * w->light_level / 16384;
        col.b = w->light_rgb[2] * w->light_level / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_type, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    for (b = 0; b < 2; b++) {
        if (w->stage == 0) {
            w->slide[b] -= 0x500;
            if (w->slide[b] <= 0) {
                w->slide[b] = 0;
                if (b != 0) {
                    w->stage = 1;
                }
            }
        }
    }
    if (w->stage == 1) {
        w->flash_level += 0x800;
        if (w->flash_level >= 0x4000) {
            w->flash_level = 0x4000;
            w->stage++;
        }
    } else if (w->stage == 2) {
        w->flash_level -= 0x800;
        if (w->flash_level < 0) {
            w->flash_level = 0;
            w->stage++;
        }
    } else if (w->stage == 3) {
        w->pic_level -= 0x600;
        if (w->pic_level < 0) {
            w->pic_level = 0;
            w->stage++;
        }
    } else if (w->stage == FX_STAGE_CLOSE) {
        w->flash_level += 0x400;
        if (w->flash_level >= 0x4000) {
            w->flash_level = 0x4000;
        }
    } else if (FX_STAGE_END <= w->stage) {
        w->flash_level -= 0x400;
        if (w->flash_level < 0) {
            w->flash_level = 0;
        }
    }
    if (w->stage >= 4) {
        for (b = 0; b < 2; b++) {
            for (i = 0; i < 80; i++) {
                w->proga[b][i] += w->ratea;
                if (w->proga[b][i] >= 0x4000) {
                    if (w->bstage[b] < 4) {
                        w->proga[b][i] -= 0x4000;
                        w->orga[b][i] = w->hand[b][0];
                    } else {
                        w->proga[b][i] = 0x4000;
                    }
                }
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage < FX_STAGE_END) {
            w->sphere_left += 0x1000;
            if (w->sphere_left >= 0x4000) {
                w->sphere_left = 0x4000;
            }
            w->sphere_prog += w->sphere_rate;
            if (w->sphere_prog > 0x4000) {
                w->sphere_prog = 0x4000;
                w->sphere_done = 1;
            }
        } else {
            w->sphere_prog = 0x4000;
            w->sphere_left -= 0x500;
            if (w->sphere_left < 0) {
                w->sphere_left = 0;
            }
        }
    }
    if (w->stage >= 5) {
        for (i = 0; i < 96; i++) {
            w->progb[i] += w->rateb;
            if (w->progb[i] >= 0x4000) {
                if (w->stage < FX_STAGE_CLOSE) {
                    w->progb[i] -= 0x4000;
                    w->orgb[i] = w->bdst;
                } else {
                    w->progb[i] = 0x4000;
                }
            }
        }
    }
    for (b = 0; b < 2; b++) {
        if (w->bstage[b] >= 1) {
            if (w->bstage[b] < 5) {
                w->ring_grow[b] += w->ring_rate;
                if (w->ring_grow[b] >= 0x4000) {
                    w->ring_grow[b] = 0x4000;
                }
            } else if (w->bstage[b] < 0xFFFE) {
                w->ring_grow[b] += w->ring_rate;
                if (0x8000 <= w->ring_grow[b]) {
                    w->ring_grow[b] = 0x8000;
                }
            } else if (FX_STAGE_CLOSE <= w->bstage[b]) {
                w->ring_grow[b] -= 0x600;
                if (w->ring_grow[b] < 0) {
                    w->ring_grow[b] = 0;
                }
            }
        }
    }
    for (b = 0; b < 2; b++) {
        if (w->bstage[b] >= 1) {
            if (w->bstage[b] < 0xFFFE) {
                w->mb_fade += w->mb_fade_rate;
                if (w->mb_fade >= 0x4000) {
                    w->mb_fade = 0x4000;
                }
            } else {
                w->mb_fade -= 0x600;
                if (w->mb_fade < 0) {
                    w->mb_fade = 0;
                }
            }
            if (w->bstage[b] < 5) {
                w->grow[b] += w->grow_rate[b];
                if (w->grow[b] >= 0x4000) {
                    w->grow[b] = 0x4000;
                }
            } else if (w->bstage[b] < 0xFFFE) {
                w->grow[b] += w->grow_rate[b];
                if (w->grow[b] >= 0x4000) {
                    w->grow[b] = 0x4000;
                }
            } else if (FX_STAGE_CLOSE <= w->bstage[b]) {
                w->grow[b] -= 0x600;
                if (w->grow[b] < 0) {
                    w->grow[b] = 0;
                }
            }
        }
    }
    for (b = 0; b < 2; b++) {
        lim = w->lag2 * 8 + 0x4000;
        for (i = 0; i < 32; i++) {
            if (w->bstage[b] != 0) {
                w->prog2[b][i] += w->rate2;
                if (lim < w->prog2[b][i]) {
                    if (w->bstage[b] < 0xFFFE) {
                        w->prog2[b][i] -= lim;
                        w->laps2[b][i] += 1;
                    } else {
                        w->prog2[b][i] = lim;
                    }
                }
            }
        }
    }
    for (b = 0; b < 2; b++) {
        if (w->bstage[b] >= 4) {
            w->head[b] += w->head_rate[b];
            if (w->head[b] >= 0x4000) {
                w->head[b] = 0x4000;
            }
        }
    }
    n = 0;
    if (w->stage >= 5) {
        if (w->stage <= FX_STAGE_CLOSE) {
            ctl->running = 1;
        }
        for (i = 0; i < 8; i++) {
            w->mprog[i] += w->mrate;
            if (w->mprog[i] >= 0x4000) {
                if (w->stage < FX_STAGE_CLOSE) {
                    w->mprog[i] -= 0x4000;
                    w->morg[i] = ctl->p2;
                } else {
                    n++;
                    w->mprog[i] = 0x4000;
                }
            }
        }
        if (n == 8) {
            done = 1;
        }
    }
    if (w->stage >= 4) {
        if (w->stage < FX_STAGE_END) {
            if (w->light_state == 0) {
                w->light_state = 1;
            }
        } else if (w->light_state == 1) {
            w->light_state = 2;
        }
    }
    w->frame++;
    if (done == 2) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}
/* @text 0x30CC */
/*
 * The shell tables of z020 (fx_mb_place_r2 for this work area): 16 rings of 33 points, radii mb_r0/mb_r1 scaled by the
 * beam's grow level (1.05 times on odd frames), the outer ring's angle wobbling by a phase that advances 0x2453 per
 * ring. The alpha ramp falls from the shell fade. The shell's origin in the scratch is set to 0.
 */
static void fx_mb_place_z020(FxSlfCtl* ctl, FxZ020Work* w, FxZ020Scratch* s)
{
    f32 poly_max;
    f32 tex_max;
    f32 poly_r;
    f32 tex_r;
    s32 k;
    u32 phase;
    s32 ang;
    s32 j;
    s32 i;
    s32 tex_angle;
    u8 shell_alpha;
    s32 spin_phase;

    spin_phase = w->mb_spin * w->frame;
    poly_max = (w->mb_r0 * (f32)w->grow[w->beam]) / 16384.0f;
    tex_max = (w->mb_r1 * (f32)w->grow[w->beam]) / 16384.0f;
    if (w->frame % 2 != 0) {
        poly_max *= 1.05f;
        tex_max *= 1.05f;
    }
    for (k = 0; k < 17; k++) {
        if (k < 8) {
            w->ramp[k] = (w->shell_col[3] * w->mb_fade) / 16384;
        } else {
            shell_alpha = w->shell_col[3];
            w->ramp[k] = (w->mb_fade * (shell_alpha - (shell_alpha * (k - 8)) / 8)) / 16384;
        }
    }
    phase = spin_phase;
    for (j = 0; j < 16; j++) {
        poly_r = poly_max * (f32)(j + 1) / 16.0f;
        tex_r = tex_max * (f32)(j + 1) / 16.0f;
        for (i = 0; i <= 32; i++) {
            ang = (i << 16) / 32;
            tex_angle = (s32)((f32)ang + 16384.0f * math_sin(phase));
            w->ta[j][i] = poly_r * math_sin(ang + 0x4000);
            w->tb[j][i] = poly_r * math_sin(ang);
            w->tc[j][i] = tex_r * math_sin(tex_angle + 0x4000);
            w->td[j][i] = tex_r * math_sin(tex_angle);
        }
        phase += 0x2453;
    }
    s->mb_org.x = 0.0f;
    s->mb_org.y = 0.0f;
    s->mb_org.z = 0.0f;
}
/* @text 0x3374 */
/*
 * The shell of z020 (fx_mb_draw_z267 for this work area): 16 rings of 32 segments around the scratch's shell origin,
 * projected with the beam matrix, texture tex[1] in mode 8 with the blend shell_blend, sorted by 4 times the depth.
 */
static void fx_mb_draw_z020(FxSlfCtl* ctl, FxZ020Work* w, FxZ020Scratch* s)
{
    f32 depth;
    GfxPrim dead;
    FxProjSlot24 tmp;
    Vec pts[4];
    FxQuadT q;
    u8 cg;
    u8 cb;
    s32 i;
    u8 cr;
    s32 r;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    fx_quad_texture(&q.q, w->tex[1], 8, 0, w->shell_blend, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    math_world_to_view(&s->mb_org, w->mtx, &tmp.pos, &depth);
    for (r = 0; r < 16; r++) {
        cr = w->shell_col[0];
        cg = w->shell_col[1];
        cb = w->shell_col[2];
        if (r == 0) {
            /* the centre fan: its rim vertices (1 to 3) all take the first ring's alpha */
            cr = w->shell_col[0];
            cg = w->shell_col[1];
            cb = w->shell_col[2];
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = w->ramp[r];
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = w->ramp[r + 1];
            q.q.v[2].color.r = cr;
            q.q.v[2].color.g = cg;
            q.q.v[2].color.b = cb;
            q.q.v[2].color.a = w->ramp[r + 1];
            q.q.v[3].color.r = cr;
            q.q.v[3].color.g = cg;
            q.q.v[3].color.b = cb;
            q.q.v[3].color.a = w->ramp[r + 1];
            for (i = 0; i < 32; i += 2) {
                pts[0] = tmp.pos;
                pts[1] = tmp.pos;
                pts[2] = tmp.pos;
                pts[3] = tmp.pos;
                pts[1].x += w->tc[r][i];
                pts[1].y += w->td[r][i];
                pts[2].x += w->tc[r][i + 1];
                pts[2].y += w->td[r][i + 1];
                pts[3].x += w->tc[r][i + 2];
                pts[3].y += w->td[r][i + 2];
                fx_quad_screen_uv(&q.q, pts, 1.0f);
                q.q.v[0].pos = tmp.pos;
                q.q.v[1].pos = tmp.pos;
                q.q.v[2].pos = tmp.pos;
                q.q.v[3].pos = tmp.pos;
                q.q.v[1].pos.x += w->ta[r][i];
                q.q.v[1].pos.y += w->tb[r][i];
                q.q.v[2].pos.x += w->ta[r][i + 1];
                q.q.v[2].pos.y += w->tb[r][i + 1];
                q.q.v[3].pos.x += w->ta[r][i + 2];
                q.q.v[3].pos.y += w->tb[r][i + 2];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * w->depth));
            }
        } else {
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = w->ramp[r];
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = w->ramp[r];
            q.q.v[2].color.r = cr;
            q.q.v[2].color.g = cg;
            q.q.v[2].color.b = cb;
            q.q.v[2].color.a = w->ramp[r + 1];
            q.q.v[3].color.r = cr;
            q.q.v[3].color.g = cg;
            q.q.v[3].color.b = cb;
            q.q.v[3].color.a = w->ramp[r + 1];
            for (i = 0; i < 32; i++) {
                pts[0] = tmp.pos;
                pts[1] = tmp.pos;
                pts[2] = tmp.pos;
                pts[3] = tmp.pos;
                pts[0].x += w->tc[r - 1][i];
                pts[0].y += w->td[r - 1][i];
                pts[1].x += w->tc[r - 1][i + 1];
                pts[1].y += w->td[r - 1][i + 1];
                pts[2].x += w->tc[r][i + 1];
                pts[2].y += w->td[r][i + 1];
                pts[3].x += w->tc[r][i];
                pts[3].y += w->td[r][i];
                fx_quad_screen_uv(&q.q, pts, 1.0f);
                q.q.v[0].pos = tmp.pos;
                q.q.v[1].pos = tmp.pos;
                q.q.v[2].pos = tmp.pos;
                q.q.v[3].pos = tmp.pos;
                q.q.v[0].pos.x += w->ta[r - 1][i];
                q.q.v[0].pos.y += w->tb[r - 1][i];
                q.q.v[1].pos.x += w->ta[r - 1][i + 1];
                q.q.v[1].pos.y += w->tb[r - 1][i + 1];
                q.q.v[2].pos.x += w->ta[r][i + 1];
                q.q.v[2].pos.y += w->tb[r][i + 1];
                q.q.v[3].pos.x += w->ta[r][i];
                q.q.v[3].pos.y += w->tb[r][i];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * w->depth));
            }
        }
    }
}
#include "effect/lib/orb/fx_model8_mtx_r5.inc" /* @text 0x38D4 */
#include "effect/lib/orb/fx_model8_draw_z020.inc" /* @text 0x3BFC */
/* @text 0x3F38 */
/*
 * The orbiting streams of the beam (fx_orbit64_place_r1 for this work area): 32 streams of 9 points with the beam's
 * progress and lap counts, the shell scaled by orbit_radius times the beam's grow level, around the trail head. Glow
 * size 4, the stream alpha full until 0x3000, then fading.
 */
static void fx_scr80_orbit_place_z020(FxSlfCtl* ctl, FxZ020Work* w, FxZ020Scratch* s)
{
    s32 cur = w->beam;
    f32 k2cc = (w->orbit_radius * (f32)w->grow[cur]) / 16384.0f;
    s32 turn_phase;
    s32 turn_alt;
    s32 i;
    s32 k;
    s32 turn_seed;
    s32 tilt_seed;
    s32 wave_seed;
    s32 wave_a;
    s32 wave_b;
    s32 wave_c;
    s32 wave_ang1;
    s32 wave_ang2;
    s32 wave_d;
    s32 progress;
    s32 lap;
    s32 turn_base;
    s32 angle;
    Vec pt;
    Vec cam;
    f32 tmp;
    f32 lift;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 32; i++) {
        lap = w->laps2[cur][i];
        progress = w->prog2[cur][i];
        turn_seed = i * 0x5863 + lap * 0x7863;
        tilt_seed = i * 0x2356 + lap * 0x7956;
        wave_seed = i * 0x5423 + lap * 0x7623;
        turn_phase = turn_seed % 0x10000;
        turn_alt = turn_seed + tilt_seed % 0x3000;
        for (k = 0; k <= 8; k++) {
            if (progress <= 0) {
                progress = 0;
            } else if (progress > 0x4000) {
                progress = 0x4000;
            }
            tmp = (k2cc * (f32)progress) / 16384.0f;
            wave_ang1 = wave_seed + progress * 6;
            wave_a = (s32)(1792.0f * math_sin(wave_ang1));
            wave_ang2 = wave_seed + (progress << 5);
            wave_b = (s32)(336.0f * math_sin(wave_ang2));
            wave_c = (s32)(1536.0f * math_sin(wave_ang1 + 0x4000));
            wave_d = (s32)(336.0f * math_sin(wave_ang2 + 0x4000));
            if (i % 2 != 0) {
                wave_a = -wave_a;
                wave_b = -wave_b;
                wave_c = -wave_c;
                wave_d = -wave_d;
            }
            if (turn_phase <= 0x1000) {
                turn_base = turn_alt;
            } else if (turn_phase > 0x7000 && turn_phase < 0x9000) {
                turn_base = turn_alt;
            } else {
                turn_base = turn_seed;
            }
            angle = turn_base + wave_a + wave_b;
            lift = tmp * math_sin(angle + 0x4000);
            tmp = tmp * math_sin(angle);
            angle = tilt_seed + wave_c + wave_d;
            pt.x = tmp * math_sin(angle);
            pt.y = lift;
            pt.z = tmp * math_sin(angle + 0x4000);
            PSVECAdd(&s->head, &pt, &s->pts2[i][k]);
            s->size2[i][k] = 4.0f;
            progress -= w->lag2;
        }
        if (w->prog2[cur][i] < 0x3000) {
            s->alpha2[i] = w->col2[3];
        } else {
            s->alpha2[i] = (w->col2[3] * (0x4000 - w->prog2[cur][i])) / 4096;
        }
    }
}
#include "effect/lib/screen_mesh80/fx_scr80_orbit_draw_z020.inc" /* @text 0x4304 */
#include "effect/lib/ring/fx_rings2_pair_place.inc" /* @text 0x46A0 */
/* @text 0x47FC */
/*
 * The two rings round the ring origin (fx_scrband2_draw for this work area): two rings of 17 points from the scratch
 * (fx_rings2_pair_place), the beam's two colours with the rgb scaled by their alpha / 128; pass 0 draws 8 quads that
 * share the first corner at the origin, pass 1 draws 16 quads between the rings that fade to black at the outer ring;
 * sorted by 4 * (depth - 2 * zr).
 */
static void fx_rings2_draw_z020(FxSlfCtl* ctl, FxZ020Work* w, FxZ020Scratch* s)
{
    FxQuadCP q;
    FxPrim1 dead;
    f32 depth;
    f32 sort_depth;
    s32 cur_beam;
    s32 pass;
    s32 k;
    GfxOT* ot;
    u8 col_a_r;
    u8 col_a_g;
    u8 col_a_b;
    u8 col_b_r;
    u8 col_b_g;
    u8 col_b_b;

    cur_beam = w->beam;
    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 2);
    prim_set_flag_bits(&q.hdr, 0x40000);
    math_world_to_view(&w->ring_org, ctl->view, &dead.pos, &depth);
    sort_depth = 2.0f * s->ring_zr;
    for (pass = 0; pass < 2; pass++) {
        col_a_r = (w->ring_ca[0][cur_beam] * w->ring_ca[3][cur_beam]) / 128;
        col_a_g = (w->ring_ca[1][cur_beam] * w->ring_ca[3][cur_beam]) / 128;
        col_a_b = (w->ring_ca[2][cur_beam] * w->ring_ca[3][cur_beam]) / 128;
        col_b_r = (w->ring_cb[0][cur_beam] * w->ring_cb[3][cur_beam]) / 128;
        col_b_g = (w->ring_cb[1][cur_beam] * w->ring_cb[3][cur_beam]) / 128;
        col_b_b = (w->ring_cb[2][cur_beam] * w->ring_cb[3][cur_beam]) / 128;
        if (pass == 0) {
            q.v[0].color.r = col_a_r;
            q.v[0].color.g = col_a_g;
            q.v[0].color.b = col_a_b;
            q.v[0].color.a = w->ring_ca[3][cur_beam];
            q.v[1].color.r = col_b_r;
            q.v[1].color.g = col_b_g;
            q.v[1].color.b = col_b_b;
            q.v[1].color.a = w->ring_cb[3][cur_beam];
            q.v[2].color.r = col_b_r;
            q.v[2].color.g = col_b_g;
            q.v[2].color.b = col_b_b;
            q.v[2].color.a = w->ring_cb[3][cur_beam];
            q.v[3].color.r = col_b_r;
            q.v[3].color.g = col_b_g;
            q.v[3].color.b = col_b_b;
            q.v[3].color.a = w->ring_cb[3][cur_beam];
            for (k = 0; k < 16; k += 2) {
                q.v[0].pos = dead.pos;
                q.v[1].pos = dead.pos;
                q.v[2].pos = dead.pos;
                q.v[3].pos = dead.pos;
                q.v[1].pos.x += s->ring_x[k];
                q.v[1].pos.y += s->ring_y[k];
                q.v[2].pos.x += s->ring_x[k + 1];
                q.v[2].pos.y += s->ring_y[k + 1];
                q.v[3].pos.x += s->ring_x[k + 2];
                q.v[3].pos.y += s->ring_y[k + 2];
                gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - sort_depth)));
            }
        } else {
            q.v[0].color.r = col_b_r;
            q.v[0].color.g = col_b_g;
            q.v[0].color.b = col_b_b;
            q.v[0].color.a = w->ring_cb[3][cur_beam];
            q.v[1].color.r = col_b_r;
            q.v[1].color.g = col_b_g;
            q.v[1].color.b = col_b_b;
            q.v[1].color.a = w->ring_cb[3][cur_beam];
            q.v[2].color.r = 0;
            q.v[2].color.g = 0;
            q.v[2].color.b = 0;
            q.v[2].color.a = 0;
            q.v[3].color.r = 0;
            q.v[3].color.g = 0;
            q.v[3].color.b = 0;
            q.v[3].color.a = 0;
            for (k = 0; k < 16; k++) {
                q.v[0].pos = dead.pos;
                q.v[1].pos = dead.pos;
                q.v[2].pos = dead.pos;
                q.v[3].pos = dead.pos;
                q.v[0].pos.x += s->ring_x[k];
                q.v[0].pos.y += s->ring_y[k];
                q.v[1].pos.x += s->ring_x[k + 1];
                q.v[1].pos.y += s->ring_y[k + 1];
                q.v[2].pos.x += s->ring_x[k + 18];
                q.v[2].pos.y += s->ring_y[k + 18];
                q.v[3].pos.x += s->ring_x[k + 17];
                q.v[3].pos.y += s->ring_y[k + 17];
                gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - sort_depth)));
            }
        }
    }
}
/* @text 0x4C38 */
/*
 * The hand sparks of the beam (fx_scr80_swarm_place for this work area): 80 sparks per beam whose origins are reset to
 * the beam's hand point (attachment point 0 of Dark Magician Girl for beam 0, of the partner for beam 1); 1.5 times
 * larger and half as bright on odd frames when flick_a is set.
 */
static void fx_hand_sparks_place_z020(FxSlfCtl* ctl, FxZ020Work* w, FxZ020Scratch* s)
{
    f32 zero = 0.0f;
    Vec* start;
    s32 cur_beam;
    s32 i;
    s32 progress;
    s32 elev_angle;
    s32 turn_angle;
    s32 size_angle;
    f32 radius;
    f32 pt_y;
    f32 pt_xz;
    f32 tmp_a;
    f32 tmp_b;

    cur_beam = w->beam;
    start = &w->hand[cur_beam][0];
    elev_angle = 0x5863;
    turn_angle = 0x2356;
    size_angle = 0x5423;
    for (i = 0; i < 80; i++) {
        progress = w->proga[cur_beam][i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
            w->orga[cur_beam][i] = *start;
        }
        if (w->flaga[cur_beam][i] != 0) {
            tmp_a = w->ka[1] * w->ka[2] * math_sin(progress);
            radius = w->ka[0] + tmp_a;
        } else {
            tmp_a = w->ka[1] * math_sin(progress);
            radius = w->ka[0] + tmp_a;
        }
        pt_y = radius * math_sin(elev_angle + 0x4000);
        pt_xz = radius * math_sin(elev_angle);
        if (w->flaga[cur_beam][i] != 0) {
            tmp_b = w->ka[5] * math_sin(size_angle);
            tmp_b = 2.0f * w->ka[4] + tmp_b;
            tmp_a = math_sin(progress);
            tmp_a = tmp_a * tmp_b;
            s->sizea[i] = w->ka[3] + tmp_a;
        } else {
            tmp_b = w->ka[5] * math_sin(size_angle);
            tmp_b = w->ka[4] + tmp_b;
            tmp_a = math_sin(progress);
            tmp_a = tmp_a * tmp_b;
            s->sizea[i] = w->ka[3] + tmp_a;
        }
        s->ptsa[i].x = pt_xz * math_sin(turn_angle);
        s->ptsa[i].y = pt_y;
        s->ptsa[i].z = pt_xz * math_sin(turn_angle + 0x4000);
        PSVECAdd(&w->orga[cur_beam][i], &s->ptsa[i], &s->ptsa[i]);
        if (progress < 0x2000) {
            s->alphaa[i] = w->cola[3];
        } else {
            s->alphaa[i] = (w->cola[3] * (0x4000 - progress)) / 8192;
        }
        if (w->flick_a != zero) {
            if (w->frame % 2 != 0) {
                s->sizea[i] *= 1.5f;
                s->alphaa[i] *= 0.5f;
            }
        }
        size_angle += 0x5853;
        elev_angle += 0x2358;
        turn_angle += 0x5358;
    }
}
/* @text 0x4F08 */
/*
 * Draws the hand sparks of the beam (two passes over the 80 sparks of fx_hand_sparks_place_z020): tex[5] squares in the
 * beam's colour (beam 0 0x80, 0x60, 0x60; beam 1 0x80, 0x20, 0x80) with the spark's size and alpha, then tex[0] atlas
 * squares (one of six cells by the spark index) in grey, size 2 on odd frames and 1 on even ones. Both turned by
 * spina * frame.
 */
static void fx_hand_sparks_draw_z020(FxSlfCtl* ctl, FxZ020Work* w, FxZ020Scratch* s)
{
    FxQuad1C spark_quad;
    FxQuad1C atlas_quad;
    FxPrim1 dead; /* the projected points go into its vertex */
    GfxOT* ot;
    Vec spark_pos;
    Vec atlas_pos;
    f32 depth;
    f32 size;
    f32 dx;
    f32 dy;
    s32 cur_beam;
    s32 i;
    s32 angle;
    s32 spin_base;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    cur_beam = w->beam;
    spin_base = w->spina * w->frame;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    spark_quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    spark_quad.hdr.count_m1 = 3;
    spark_quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    spark_quad.hdr.tex_layers = 0;
    spark_quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    spark_quad.hdr.next = NULL;
    prim_set_mtx(&spark_quad.hdr, 1);
    atlas_quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    atlas_quad.hdr.count_m1 = 3;
    atlas_quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    atlas_quad.hdr.tex_layers = 0;
    atlas_quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    atlas_quad.hdr.next = NULL;
    prim_set_mtx(&atlas_quad.hdr, 1);
    prim_set_tex_keep_mode(&spark_quad.hdr, w->tex[5], 0);
    spark_quad.v[0].uv.u = 0.0f;
    spark_quad.v[0].uv.v = 0.0f;
    spark_quad.v[1].uv.u = 1.0f;
    spark_quad.v[1].uv.v = 0.0f;
    spark_quad.v[2].uv.u = 1.0f;
    spark_quad.v[2].uv.v = 1.0f;
    spark_quad.v[3].uv.u = 0.0f;
    spark_quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&spark_quad.hdr, 1);
    prim_set_tex_keep_mode(&atlas_quad.hdr, w->tex[0], 0);
    atlas_quad.v[0].uv.u = 0.0f;
    atlas_quad.v[0].uv.v = 0.0f;
    atlas_quad.v[1].uv.u = 1.0f;
    atlas_quad.v[1].uv.v = 0.0f;
    atlas_quad.v[2].uv.u = 1.0f;
    atlas_quad.v[2].uv.v = 1.0f;
    atlas_quad.v[3].uv.u = 0.0f;
    atlas_quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&atlas_quad.hdr, 1);
    prim_set_flag_bits(&spark_quad.hdr, 0x40000);
    for (i = 0; i < 80; i++) {
        if (w->proga[cur_beam][i] > 0 && w->proga[cur_beam][i] < 0x4000) {
            angle = (i * 0x1850 + (i % 3) * 0x850) + spin_base;
            if (cur_beam == 0) {
                cr = 0x80;
                cg = 0x60;
                cb = 0x60;
            } else {
                cr = 0x80;
                cg = 0x20;
                cb = 0x80;
            }
            ca = s->alphaa[i];
            spark_quad.color.r = cr;
            spark_quad.color.g = cg;
            spark_quad.color.b = cb;
            spark_quad.color.a = ca;
            math_world_to_view(&s->ptsa[i], ctl->view, &dead.pos, &depth);
            spark_pos = dead.pos;
            size = s->sizea[i];
            dx = size * math_sin(angle - 0x2000);
            dy = size * math_sin(angle + 0x2000);
            spark_quad.v[0].pos = spark_pos;
            spark_quad.v[1].pos = spark_pos;
            spark_quad.v[2].pos = spark_pos;
            spark_quad.v[3].pos = spark_pos;
            spark_quad.v[0].pos.x += dx;
            spark_quad.v[0].pos.y += dy;
            spark_quad.v[1].pos.x -= dy;
            spark_quad.v[1].pos.y += dx;
            spark_quad.v[2].pos.x -= dx;
            spark_quad.v[2].pos.y -= dy;
            spark_quad.v[3].pos.x += dy;
            spark_quad.v[3].pos.y -= dx;
            gfx_submit(&spark_quad.hdr, ot, (u32)(4.0f * (depth - s->sizea[i])));
        }
    }
    if (w->frame % 2 != 0) {
        size = 2.0f;
    } else {
        size = 1.0f;
    }
    for (i = 0; i < 80; i++) {
        if (w->proga[cur_beam][i] > 0 && w->proga[cur_beam][i] < 0x4000) {
            angle = (i * 0x1850 + (i % 3) * 0x850) + spin_base;
            if (i % 6 == 0) {
                atlas_quad.v[0].uv.u = 0.0f;
                atlas_quad.v[0].uv.v = 0.5f;
                atlas_quad.v[1].uv.u = 0.25f;
                atlas_quad.v[1].uv.v = 0.5f;
                atlas_quad.v[2].uv.u = 0.25f;
                atlas_quad.v[2].uv.v = 1.0f;
                atlas_quad.v[3].uv.u = 0.0f;
                atlas_quad.v[3].uv.v = 1.0f;
            } else if (i % 6 == 1) {
                atlas_quad.v[0].uv.u = 0.25f;
                atlas_quad.v[0].uv.v = 0.5f;
                atlas_quad.v[1].uv.u = 0.5f;
                atlas_quad.v[1].uv.v = 0.5f;
                atlas_quad.v[2].uv.u = 0.5f;
                atlas_quad.v[2].uv.v = 1.0f;
                atlas_quad.v[3].uv.u = 0.25f;
                atlas_quad.v[3].uv.v = 1.0f;
            } else if (i % 6 == 2) {
                atlas_quad.v[0].uv.u = 0.5f;
                atlas_quad.v[0].uv.v = 0.5f;
                atlas_quad.v[1].uv.u = 0.75f;
                atlas_quad.v[1].uv.v = 0.5f;
                atlas_quad.v[2].uv.u = 0.75f;
                atlas_quad.v[2].uv.v = 1.0f;
                atlas_quad.v[3].uv.u = 0.5f;
                atlas_quad.v[3].uv.v = 1.0f;
            } else if (i % 6 == 3) {
                atlas_quad.v[0].uv.u = 0.75f;
                atlas_quad.v[0].uv.v = 0.5f;
                atlas_quad.v[1].uv.u = 1.0f;
                atlas_quad.v[1].uv.v = 0.5f;
                atlas_quad.v[2].uv.u = 1.0f;
                atlas_quad.v[2].uv.v = 1.0f;
                atlas_quad.v[3].uv.u = 0.75f;
                atlas_quad.v[3].uv.v = 1.0f;
            } else if (i % 6 == 4) {
                atlas_quad.v[0].uv.u = 0.5f;
                atlas_quad.v[0].uv.v = 0.0f;
                atlas_quad.v[1].uv.u = 0.75f;
                atlas_quad.v[1].uv.v = 0.0f;
                atlas_quad.v[2].uv.u = 0.75f;
                atlas_quad.v[2].uv.v = 0.5f;
                atlas_quad.v[3].uv.u = 0.5f;
                atlas_quad.v[3].uv.v = 0.5f;
            } else if (i % 6 == 5) {
                atlas_quad.v[0].uv.u = 0.75f;
                atlas_quad.v[0].uv.v = 0.0f;
                atlas_quad.v[1].uv.u = 1.0f;
                atlas_quad.v[1].uv.v = 0.0f;
                atlas_quad.v[2].uv.u = 1.0f;
                atlas_quad.v[2].uv.v = 0.5f;
                atlas_quad.v[3].uv.u = 0.75f;
                atlas_quad.v[3].uv.v = 0.5f;
            }
            cr = 0x80;
            cg = 0x80;
            cb = 0x80;
            ca = s->alphaa[i];
            atlas_quad.color.r = cr;
            atlas_quad.color.g = cg;
            atlas_quad.color.b = cb;
            atlas_quad.color.a = ca;
            math_world_to_view(&s->ptsa[i], ctl->view, &dead.pos, &depth);
            atlas_pos = dead.pos;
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
            gfx_submit(&atlas_quad.hdr, ot, (u32)(4.0f * (depth - s->sizea[i])));
        }
    }
}

#include "effect/lib/screen_mesh80/fx_scr80_strands_dead.inc"
/* @text 0x55F4 */
/*
 * The picture and the flash, on the screen plane (z = minus the focal length): while flash_level is non-zero a grey
 * full-screen quad with the alpha flash_alpha * level; while pic_level is non-zero the two halves of the picture
 * (tex[1], the left and the right half of the texture), each moved up or down by its slide level (the left half up,
 * the right half down), then a coloured overlay on each half with tex[7] (left: cyan to violet, right: violet to cyan).
 * The corners are kept in the work area. The source point is projected once (result unused).
 */
static void fx_picture_halves_draw_z020(FxSlfCtl* ctl, FxZ020Work* w, FxZ020Scratch* s)
{
    Vec corners[4];
    FxPrim1 dead;
    FxQuadT pic_quad;
    FxQuadT tint_quad;
    FxQuadCP fade_quad;
    f32 depth[2];
    u8 alpha;
    f32 half_w;
    f32 half_x;
    f32 dy;
    s32 h;
    f32 top;
    f32 left;
    f32 bottom;
    u8 ra;
    u8 ga;
    u8 ba;
    u8 rb;
    u8 gb;
    u8 bb;
    f32 focal = cam_get_focal_length(-1);
    f32 half_h = 240.0f;
    GfxOT* ot = gfx_get_ot();
    Vec org = { 0.0f, 0.0f, 0.0f };

    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    pic_quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    pic_quad.q.hdr.count_m1 = 3;
    pic_quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    pic_quad.q.hdr.tex_layers = 0;
    pic_quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    pic_quad.q.hdr.next = NULL;
    prim_set_mtx(&pic_quad.q.hdr, 1);
    tint_quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    tint_quad.q.hdr.count_m1 = 3;
    tint_quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    tint_quad.q.hdr.tex_layers = 0;
    tint_quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    tint_quad.q.hdr.next = NULL;
    prim_set_mtx(&tint_quad.q.hdr, 1);
    fade_quad.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    fade_quad.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    fade_quad.hdr.count_m1 = 3;
    fade_quad.hdr.tex_layers = 0;
    fade_quad.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    fade_quad.hdr.next = NULL;
    prim_set_mtx(&fade_quad.hdr, 1);
    fx_quad_texture(&pic_quad.q, w->tex[1], 8, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    fx_quad_texture(&tint_quad.q, w->tex[7], 0, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&pic_quad.q.hdr, 0x40000);
    prim_set_flag_bits(&tint_quad.q.hdr, 0x40000);
    prim_set_flag_bits(&fade_quad.hdr, 0x40000);
    prim_set_blend_mode(&fade_quad.hdr, 1);
    math_world_to_view(&org, ctl->view, &dead.pos, &depth[0]);
    if (w->flash_level != 0) {
        alpha = (w->flash_alpha * w->flash_level) / 16384;
        fade_quad.v[0].color.r = 0x80;
        fade_quad.v[0].color.g = 0x80;
        fade_quad.v[0].color.b = 0x80;
        fade_quad.v[0].color.a = alpha;
        fade_quad.v[1].color.r = 0x80;
        fade_quad.v[1].color.g = 0x80;
        fade_quad.v[1].color.b = 0x80;
        fade_quad.v[1].color.a = alpha;
        fade_quad.v[2].color.r = 0x80;
        fade_quad.v[2].color.g = 0x80;
        fade_quad.v[2].color.b = 0x80;
        fade_quad.v[2].color.a = alpha;
        fade_quad.v[3].color.r = 0x80;
        fade_quad.v[3].color.g = 0x80;
        fade_quad.v[3].color.b = 0x80;
        fade_quad.v[3].color.a = alpha;
        half_w = 240.0f * cam_get_aspect(-1);
        corners[0].x = -half_w;
        corners[0].y = half_h;
        corners[0].z = -focal;
        corners[1].x = half_w;
        corners[1].y = half_h;
        corners[1].z = -focal;
        corners[2].x = half_w;
        corners[2].y = -half_h;
        corners[2].z = -focal;
        corners[3].x = -half_w;
        corners[3].y = -half_h;
        corners[3].z = -focal;
        fade_quad.v[0].pos = corners[0];
        fade_quad.v[1].pos = corners[1];
        fade_quad.v[2].pos = corners[2];
        fade_quad.v[3].pos = corners[3];
        gfx_submit(&fade_quad.hdr, ot, 0);
    }
    if (w->pic_level != 0) {
        alpha = (w->pic_alpha * w->pic_level) / 16384;
        for (h = 0; h < 2; h++) {
            pic_quad.q.v[0].color.r = 0x80;
            pic_quad.q.v[0].color.g = 0x80;
            pic_quad.q.v[0].color.b = 0x80;
            pic_quad.q.v[0].color.a = alpha;
            pic_quad.q.v[1].color.r = 0x80;
            pic_quad.q.v[1].color.g = 0x80;
            pic_quad.q.v[1].color.b = 0x80;
            pic_quad.q.v[1].color.a = alpha;
            pic_quad.q.v[2].color.r = 0x80;
            pic_quad.q.v[2].color.g = 0x80;
            pic_quad.q.v[2].color.b = 0x80;
            pic_quad.q.v[2].color.a = alpha;
            pic_quad.q.v[3].color.r = 0x80;
            pic_quad.q.v[3].color.g = 0x80;
            pic_quad.q.v[3].color.b = 0x80;
            pic_quad.q.v[3].color.a = alpha;
            half_w = 240.0f * cam_get_aspect(-1);
            if (h == 0) {
                pic_quad.q.v[0].uv.u = 0.0f;
                half_x = 0.0f;
                pic_quad.q.v[0].uv.v = 0.0f;
                pic_quad.q.v[1].uv.u = 0.5f;
                pic_quad.q.v[1].uv.v = 0.0f;
                pic_quad.q.v[2].uv.u = 0.5f;
                pic_quad.q.v[2].uv.v = 1.0f;
                pic_quad.q.v[3].uv.u = 0.0f;
                pic_quad.q.v[3].uv.v = 1.0f;
                dy = (480.0f * (f32)w->slide[h]) / 16384.0f;
            } else {
                pic_quad.q.v[0].uv.u = 0.5f;
                pic_quad.q.v[0].uv.v = 0.0f;
                pic_quad.q.v[1].uv.u = 1.0f;
                pic_quad.q.v[1].uv.v = 0.0f;
                pic_quad.q.v[2].uv.u = 1.0f;
                pic_quad.q.v[2].uv.v = 1.0f;
                pic_quad.q.v[3].uv.u = 0.5f;
                pic_quad.q.v[3].uv.v = 1.0f;
                half_x = 240.0f * cam_get_aspect(-1);
                dy = (-480.0f * (f32)w->slide[h]) / 16384.0f;
            }
            left = -half_w + half_x;
            top = half_h + dy;
            w->corner[h][0].x = left;
            w->corner[h][0].y = top;
            w->corner[h][0].z = -focal;
            w->corner[h][1].x = half_x;
            w->corner[h][1].y = top;
            w->corner[h][1].z = -focal;
            bottom = -half_h + dy;
            w->corner[h][2].x = half_x;
            w->corner[h][2].y = bottom;
            w->corner[h][2].z = -focal;
            w->corner[h][3].x = left;
            w->corner[h][3].y = bottom;
            w->corner[h][3].z = -focal;
            pic_quad.q.v[0].pos = w->corner[h][0];
            pic_quad.q.v[1].pos = w->corner[h][1];
            pic_quad.q.v[2].pos = w->corner[h][2];
            pic_quad.q.v[3].pos = w->corner[h][3];
            gfx_submit(&pic_quad.q.hdr, ot, 0);
            if (h == 0) {
                ra = 0x60;
                ga = 0;
                ba = 0x80;
                rb = 0;
                gb = 0x80;
                bb = 0x80;
            } else {
                ra = 0;
                ga = 0x80;
                ba = 0x80;
                rb = 0x60;
                gb = 0;
                bb = 0x80;
            }
            tint_quad.q.v[0].color.r = rb;
            tint_quad.q.v[0].color.g = gb;
            tint_quad.q.v[0].color.b = bb;
            tint_quad.q.v[0].color.a = alpha;
            tint_quad.q.v[1].color.r = ra;
            tint_quad.q.v[1].color.g = ga;
            tint_quad.q.v[1].color.b = ba;
            tint_quad.q.v[1].color.a = alpha;
            tint_quad.q.v[2].color.r = ra;
            tint_quad.q.v[2].color.g = ga;
            tint_quad.q.v[2].color.b = ba;
            tint_quad.q.v[2].color.a = alpha;
            tint_quad.q.v[3].color.r = rb;
            tint_quad.q.v[3].color.g = gb;
            tint_quad.q.v[3].color.b = bb;
            tint_quad.q.v[3].color.a = alpha;
            w->corner[h][1].x = left;
            w->corner[h][1].y = top;
            w->corner[h][1].z = -focal;
            w->corner[h][2].x = half_x;
            w->corner[h][2].y = top;
            w->corner[h][2].z = -focal;
            w->corner[h][3].x = half_x;
            w->corner[h][3].y = bottom;
            w->corner[h][3].z = -focal;
            w->corner[h][0].x = left;
            w->corner[h][0].y = bottom;
            w->corner[h][0].z = -focal;
            tint_quad.q.v[0].pos = w->corner[h][0];
            tint_quad.q.v[1].pos = w->corner[h][1];
            tint_quad.q.v[2].pos = w->corner[h][2];
            tint_quad.q.v[3].pos = w->corner[h][3];
            gfx_submit(&tint_quad.q.hdr, ot, 0);
        }
    }
}
#include "effect/lib/screen_mesh80/fx_scr80_swarm_place_z020a.inc" /* @text 0x5D40 */
/* @text 0x602C */
/*
 * Draws the sparks at the target (the 96 of fx_scr80_swarm_place_z020a): a tex[1] square at the first point in the
 * colour colb with the spark's alpha (blend 1), then one at the second point in a dark teal (0x0E, 0x12, 0x12) with
 * the alpha scaled to 0x80 (blend 2). Both turned by spinb * frame and sorted by 4 * (depth - size).
 */
static void fx_dst_sparks_draw_z020(FxSlfCtl* ctl, FxZ020Work* w, FxZ020Scratch* s)
{
    GfxOT* ot;
    FxQuad1C q;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec center;
    f32 depth;
    s32 i;
    s32 angle;
    s32 base;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    f32 corner_dx;
    f32 corner_dy;
    f32 size;
    f32 sort_size;
    f32 corner_dx2;
    f32 corner_dy2;
    f32 size2;

    ot = gfx_get_ot();
    base = w->spinb * w->frame;
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[1], 0);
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
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    for (i = 0; i < 96; i++) {
        if (w->progb[i] > 0 && w->progb[i] < 0x4000) {
            angle = (i * 0x1850 + (i % 3) * 0x850) + base;
            prim_set_blend_mode(&q.hdr, 1);
            cr = w->colb[0];
            cg = w->colb[1];
            cb = w->colb[2];
            ca = s->alphab[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->ptsb[i], ctl->view, &dead.pos, &depth);
            center = dead.pos;
            size = s->sizeb[i];
            corner_dx = size * math_sin(angle - 0x2000);
            corner_dy = size * math_sin(angle + 0x2000);
            q.v[0].pos = center;
            q.v[1].pos = center;
            q.v[2].pos = center;
            q.v[3].pos = center;
            q.v[0].pos.x += corner_dx;
            q.v[0].pos.y += corner_dy;
            q.v[1].pos.x -= corner_dy;
            q.v[1].pos.y += corner_dx;
            q.v[2].pos.x -= corner_dx;
            q.v[2].pos.y -= corner_dy;
            q.v[3].pos.x += corner_dy;
            q.v[3].pos.y -= corner_dx;
            sort_size = s->sizeb[i];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - sort_size)));
            math_world_to_view(&s->ptsb2[i], ctl->view, &dead.pos, &depth);
            center = dead.pos;
            size2 = s->sizeb[i];
            corner_dx2 = size2 * math_sin(angle - 0x2000);
            corner_dy2 = size2 * math_sin(angle + 0x2000);
            q.v[0].pos = center;
            q.v[1].pos = center;
            q.v[2].pos = center;
            q.v[3].pos = center;
            q.v[0].pos.x += corner_dx2;
            q.v[0].pos.y += corner_dy2;
            q.v[1].pos.x -= corner_dy2;
            q.v[1].pos.y += corner_dx2;
            q.v[2].pos.x -= corner_dx2;
            q.v[2].pos.y -= corner_dy2;
            q.v[3].pos.x += corner_dy2;
            q.v[3].pos.y -= corner_dx2;
            prim_set_blend_mode(&q.hdr, 2);
            cr = 0x0E;
            cg = 0x12;
            cb = 0x12;
            ca = FX_DIV(s->alphab[i] << 7, w->colb[3]);
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - sort_size)));

        }
    }
}
#include "effect/lib/ring/fx_sphere32_place_r2.inc" /* @text 0x6490 */
#include "effect/lib/chain_burst/fx_ch125_rays_draw_z020.inc" /* @text 0x6684 */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light34.inc" /* @text 0x4 */
/* @text 0x48 */
/*
 * The start of z020's controller (in place of fx_collect_targets): resets the frame, the transform and the done flag,
 * then walks the first target mask: Dark Magician Girl (model 0x306) becomes h[0] (its side is kept), the first model
 * with id 0x22, 0x2D1 or 0x371 becomes h[1] and a second one h[2]. Every monster index of the mask that did not come up
 * is then taken from the last side as h[2] (so h[2] is the last such monster). The second mask gives the target slots.
 * Attachment points: Dark Magician Girl 0 -> joint 1, 1 -> 0x64. The first partner 0 -> 1, 1 -> 0x59, 2 -> 0x22, 3 ->
 * 0x59. Every target 0 -> 1.
 */
static s32 fx_z020_init_models(void* arg, s32 cmd)
{
    FxSlfCtl* ctl = (FxSlfCtl*)arg;
    FxZ020Work* w = (FxZ020Work*)(ctl + 1);
    s32 used[3] = { 0, 0, 0 };
    s32 mask_a;
    s32 mask_b;
    s32 side;
    s32 mon;
    s32 model_id;
    s32 i;
    s32 n;

    ctl->done = 0;
    ctl->frame = 0;
    ctl->t = 0;
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    ctl->rx = 0;
    ctl->ry = 0;
    ctl->rz = 0;
    mask_a = effect_get_arg_c();
    mask_b = effect_get_arg_b();
    i = 0;
    n = 0;
    while (battle_mask_pop(&mask_a, &side, &mon) != 0) {
        used[mon] = 1;
        ctl->a[i] = battle_mon_model_slot(side, mon);
        model_id = model_get_id(ctl->a[i]);
        if (model_id == 0x306) {
            w->side = side;
            w->h[0] = ctl->a[i];
            w->id[0] = model_id;
            model_get_pos(w->h[0], &w->pos[0]);
        } else if (model_id == 0x22 || model_id == 0x2D1 || model_id == 0x371) {
            if (n == 0) {
                w->h[1] = ctl->a[i];
                w->id[1] = model_id;
                model_get_pos(w->h[1], &w->pos[1]);
                n++;
            } else {
                w->h[2] = ctl->a[i];
                w->id[2] = model_id;
                model_get_pos(w->h[2], &w->pos[2]);
            }
        }
        i++;
    }
    for (i = 0; i < 3; i++) {
        if (used[i] == 0) {
            ctl->a[i] = battle_mon_model_slot(side, i);
            model_id = model_get_id(ctl->a[i]);
            w->h[2] = ctl->a[i];
            w->id[2] = model_id;
            model_get_pos(w->h[2], &w->pos[2]);
        }
    }
    i = 0;
    while (battle_mask_pop(&mask_b, &side, &mon) != 0) {
        ctl->b[i] = battle_mon_model_slot(side, mon);
        i++;
    }
    ctl->nb = i;
    model_set_attach_joint(w->h[0], 0, 1);
    model_set_attach_joint(w->h[0], 1, 0x64);
    model_set_attach_joint(w->h[1], 0, 1);
    model_set_attach_joint(w->h[1], 1, 0x59);
    model_set_attach_joint(w->h[1], 2, 0x22);
    model_set_attach_joint(w->h[1], 3, 0x59);
    for (i = 0; i < ctl->nb; i++) {
        model_set_attach_joint(ctl->b[i], 0, 1);
    }
    return 0;
}

/*
 * The effect function of z020. The start runs the start state, then the controller start (fx_z020_init_models). Each
 * frame: Dark Magician Girl's attachment point 0 is the source. On the first frame the second mask's points are taken,
 * their mean is the second point, and the picture is taken (fx_hrp_portrait_draw_z020). At frame 30 the three models
 * are moved to the stage (Dark Magician Girl 20 units to the side away from her own side's x sign, the first partner to
 * x 0, the second up to y 800 out of sight), the first two start animation set 3, and the first monster of the second
 * mask's group (mask >> 16) starts its camera. From frame 1 while the work area runs it takes the hand points
 * (attachment points 0 and 1 of Dark Magician Girl, 0 and 1/2/3 of the partner by its model id), and until frame 0xB9
 * the beam start `mid` between them, then runs the update. Stages: both beams 1 at frame 0xB9 and 4 at 0x136. The work
 * area 5 at 0x145, 0xFFFE at 0x18A, 0xFFFF at 0x19A (the models go back to their places and the model camera stops);
 * the effect is done at 0x1AC and gives up after 0x1C2 frames. The screen copy (dbg_overlay_set) is on from frame 0x23
 * to 0x144.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec zero = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxSlfCtl* ctl = (FxSlfCtl*)arg;
    FxZ020Work* w = (FxZ020Work*)(ctl + 1);
    Vec p[4];
    Vec dir;
    Vec model_pos;
    s32 side;
    s32 mon;
    s32 mask;
    s32 tgt_model;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_scr80_init_z020(arg, cmd, w);
        if (ret == 0) {
            return fx_z020_init_models(arg, cmd);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    tgt_model = effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
    if (ctl->frame == 0) {
        p[0].x = 0.0f;
        p[0].y = 0.0f;
        p[0].z = 0.0f;
        for (i = 0; i < ctl->nb; i++) {
            model_get_attach_pos(ctl->b[i], 0, &w->path[i]);
            PSVECAdd(&p[0], &w->path[i], &p[0]);
        }
        ctl->p2 = p[0];
        ctl->p2.x = ctl->p2.x / (f32)ctl->nb;
        ctl->p2.y = ctl->p2.y / (f32)ctl->nb;
        ctl->p2.z = ctl->p2.z / (f32)ctl->nb;
    }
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
    if (ctl->frame == 0) {
        fx_hrp_portrait_draw_z020(arg, cmd, w);
    }
    if (ctl->frame >= 30 && ctl->frame <= 30) {
        for (i = 0; i < 3; i++) {
            model_pos = w->pos[i];
            switch (i) {
            case 0:
                if (w->side != 0) {
                    model_pos.x = -20.0f;
                } else {
                    model_pos.x = 20.0f;
                }
                break;
            case 1:
                model_pos.x = 0.0f;
                break;
            default:
                model_pos.y = 800.0f;
                break;
            }
            model_set_pos(w->h[i], &model_pos);
            if (i < 2) {
                model_play_set(w->h[i], 3);
            }
        }
    }
    if (ctl->frame >= 1 && w->stage < FX_STAGE_DONE) {
        model_get_attach_pos(w->h[0], 0, &w->hand[0][0]);
        model_get_attach_pos(w->h[0], 1, &w->hand[0][1]);
        if (w->id[1] == 0x22) {
            model_get_attach_pos(w->h[1], 0, &w->hand[1][0]);
            model_get_attach_pos(w->h[1], 1, &w->hand[1][1]);
        } else if (w->id[1] == 0x2D1) {
            model_get_attach_pos(w->h[1], 0, &w->hand[1][0]);
            model_get_attach_pos(w->h[1], 2, &w->hand[1][1]);
        } else if (w->id[1] == 0x371) {
            model_get_attach_pos(w->h[1], 0, &w->hand[1][0]);
            model_get_attach_pos(w->h[1], 3, &w->hand[1][1]);
        }
        if (ctl->frame < 0xB9) {
            PSVECAdd(&w->hand[0][1], &w->hand[1][1], &w->mid);
            w->mid.x *= 0.5f;
            w->mid.y *= 0.5f;
            w->mid.z *= 0.5f;
            w->mid.y += 10.0f;
        }
        fx_scr80_step_z020(arg, cmd, w);
    }
    if (ctl->frame >= 30 && ctl->frame <= 30 && ctl->frame == 30) {
        mask = tgt_model >> 16;
        if (battle_mask_pop(&mask, &side, &mon) != 0) {
            cam_start_model_cam(battle_mon_model_slot(side, mon), 3, 0.0f, 1.0f);
        }
    }
    if (ctl->frame >= 0xB9 && w->bstage[0] < 1) {
        w->bstage[0] = 1;
    }
    if (ctl->frame >= 0xB9 && w->bstage[1] < 1) {
        w->bstage[1] = 1;
    }
    if (ctl->frame >= 0x23 && ctl->frame < 0x145) {
        dbg_overlay_set(1);
    } else {
        dbg_overlay_set(0);
    }
    if (ctl->frame >= 0x136 && w->bstage[0] < 4) {
        w->bstage[0] = 4;
    }
    if (ctl->frame >= 0x136 && w->bstage[1] < 4) {
        w->bstage[1] = 4;
    }
    if (ctl->frame >= 0x145 && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= 0x18A && w->stage < FX_STAGE_CLOSE) {
        w->stage = FX_STAGE_CLOSE;
    }
    if (ctl->frame >= 0x19A && w->stage < FX_STAGE_END) {
        w->stage = FX_STAGE_END;
        for (i = 0; i < 3; i++) {
            model_set_pos(w->h[i], &w->pos[i]);
        }
        cam_stop_model_cam();
    }
    if (ctl->frame == 0x1AC) {
        ctl->done = FX_STAGE_DONE;
        ctl->running = 0;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame > 0x1C2) {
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
