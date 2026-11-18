/* Effect module b179 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

/*
 * b179's work area (0x438C bytes at +0x30C of the controller; the fade work of fx_fade_init follows). It is the b178 /
 * b125 family (src/effect/lib/slifer_summon, src/effect/lib/chain_burst) laid out again: 192 sparks that rise from the source on a
 * spiral (fx_b179_sparks_place / fx_b179_sparks_draw), a screen-copy shell of 16 x 33 points round the source
 * (fx_b179_shell_place / fx_b179_shell_draw), eight screen-copy glow quads (fx_b179_glow_place / fx_b179_glow_draw), a
 * sphere of 32 rays from stage 5 (fx_sphere32_place_r1 / fx_b179_rays_draw) and a dark full-screen layer drawn every
 * frame. The orbit streams (+0x229C), the second spark pool (+0x3910), the two point rings (+0x3E78, +0x40D0) and the
 * light are set by the start but no function of the module reads them (the bodies that did were not linked into the
 * module). Not a file image.
 */
typedef struct B179Fx {
    /* 0x0000 */ GameTexBuf* tex[5];          /* bank 4: 0x25 (rays), 0x12 (shell), 0x3A (sparks), 0x2D, 0x24 */
    /* 0x0014 */ GameTexBuf* cap;             /* the screen copy of the glow (fx_tex_slot_get(3)) */
    /* 0x0018 */ Vec center;                  /* the target (the source from stage 10), every frame */
    /* 0x0024 */ Vec anchor;                     /* the same */
    /* 0x0030 */ Vec start;                   /* the same (the sphere's and the glow's origin) */
    /* 0x003C */ Vec anchor_offset;
    /* 0x0048 */ s32 k48;
    /* 0x004C */ s32 frame;
    /* 0x0050 */ s32 stage;                   /* 2, 4, 5, 10 by frame; 0x10000 when done */
    /* 0x0054 */ Vec p54;                     /* the same as center */
    /* 0x0060 */ s32 k60;
    /* 0x0064 */ s32 k64;
    /* 0x0068 */ f32 k68;
    /* 0x006C */ f32 k6c;
    /* 0x0070 */ s32 k70;
    /* 0x0074 */ s32 k74;
    /* 0x0078 */ u8 pad78[0x84 - 0x78];
    /* 0x0084 */ s32 target;                  /* the second target (effect_get_arg_b), written every frame */
    /* 0x0088 */ u8 pad88[0x94 - 0x88];
    /* 0x0094 */ s32 phase_rate;              /* added to phase every frame once the shell is gone */
    /* 0x0098 */ u8 pad98[0xA4 - 0x98];
    /* 0x00A4 */ f32 kA4[8];
    /* 0x00C4 */ f32 gw;                      /* glow quad half size */
    /* 0x00C8 */ f32 gh;
    /* 0x00CC */ s32 grate;                   /* rate of glv */
    /* 0x00D0 */ f32 ggx;                     /* growth of the glow quads with their progress */
    /* 0x00D4 */ f32 ggy;
    /* 0x00D8 */ s32 gprog[8];
    /* 0x00F8 */ f32 wob_x;                   /* wobble of the glow quads */
    /* 0x00FC */ f32 wob_y;
    /* 0x0100 */ s32 phase;
    /* 0x0104 */ u8 gcol[4];                  /* [3]: alpha, gamax * glv */
    /* 0x0108 */ u8 gamax;
    /* 0x0109 */ u8 pad109[3];
    /* 0x010C */ s32 glv;                     /* 0..0x4000 once the shell is gone; back to 0 at stage 0xFFFF, then done */
    /* 0x0110 */ s32 k110;
    /* 0x0114 */ u8 pad114[0x144 - 0x114];
    /* 0x0144 */ s32 hold;                    /* falls by hold_rate from stage 4; the shell fades once it is 0 */
    /* 0x0148 */ s32 hold_rate;
    /* 0x014C */ s32 shell_on;                /* the shell is placed and drawn while non-zero; falls by shell_fade */
    /* 0x0150 */ s32 shell_fade;
    /* 0x0154 */ s32 shell_lv;                /* the shell's colour level, rises by shell_rate from stage 2 */
    /* 0x0158 */ s32 shell_rate;
    /* 0x015C */ f32 ta[16][33];              /* the shell's tables (fx_b179_shell_place) */
    /* 0x099C */ f32 tb[16][33];
    /* 0x11DC */ f32 tc[16][33];
    /* 0x1A1C */ f32 td[16][33];
    /* 0x225C */ s32 spin;
    /* 0x2260 */ f32 mb_r0;
    /* 0x2264 */ f32 mb_r1;
    /* 0x2268 */ s32 grow;
    /* 0x226C */ s32 k226c;
    /* 0x2270 */ s32 k2270;
    /* 0x2274 */ s32 k2274;
    /* 0x2278 */ s32 k2278;
    /* 0x227C */ s32 k227c;
    /* 0x2280 */ s32 k2280;
    /* 0x2284 */ u8 shell_col[4];
    /* 0x2288 */ u8 ramp[17];
    /* 0x2299 */ u8 pad2299[3];
    /* 0x229C */ s32 oprog[64];               /* orbit streams (unused) */
    /* 0x239C */ s32 olaps[64];
    /* 0x249C */ s32 orate;
    /* 0x24A0 */ s32 olag;
    /* 0x24A4 */ f32 orad;
    /* 0x24A8 */ f32 owidth;
    /* 0x24AC */ u8 ocol[4];
    /* 0x24B0 */ Vec spos[192];               /* spark origins (the centre while the spark's progress is 0) */
    /* 0x2DB0 */ s32 sprog[192];
    /* 0x30B0 */ s16 sflag[192];              /* non-zero: the spiral radius is scaled by srad3 */
    /* 0x3230 */ f32 k3230;
    /* 0x3234 */ s32 k3234;
    /* 0x3238 */ s32 srate;
    /* 0x323C */ s32 k323c;
    /* 0x3240 */ s32 sturn;                   /* spiral turn per frame */
    /* 0x3244 */ s32 sspin;                   /* sprite turn per frame */
    /* 0x3248 */ f32 srad0;
    /* 0x324C */ f32 srad1;
    /* 0x3250 */ f32 srad3;
    /* 0x3254 */ f32 ssize0;
    /* 0x3258 */ f32 ssize1;
    /* 0x325C */ f32 ssize2;
    /* 0x3260 */ u8 scol[4];                  /* [3]: alpha */
    /* 0x3264 */ s32 sfade;                   /* adds (0x80 - alpha) * sfade / 0x4000 to the alpha */
    /* 0x3268 */ s32 sfrate;
    /* 0x326C */ s32 k326c;
    /* 0x3270 */ f32 k3270;
    /* 0x3274 */ f32 k3274;
    /* 0x3278 */ s16 k3278[4][4];
    /* 0x3298 */ s32 k3298;
    /* 0x329C */ f32 k329c;
    /* 0x32A0 */ f32 k32a0;
    /* 0x32A4 */ f32 k32a4;
    /* 0x32A8 */ f32 k32a8;
    /* 0x32AC */ u8 c32ac[4][2];
    /* 0x32B4 */ s16 h32b4[6];
    /* 0x32C0 */ s32 sphere_prog;
    /* 0x32C4 */ s32 sphere_rate;
    /* 0x32C8 */ s16 sphere_done;
    /* 0x32CA */ u8 pad32ca[2];
    /* 0x32CC */ s32 left;
    /* 0x32D0 */ s32 seed;
    /* 0x32D4 */ f32 sph_rad_start;
    /* 0x32D8 */ f32 sph_size_a;
    /* 0x32DC */ f32 sph_size_b;
    /* 0x32E0 */ f32 sph_rad;
    /* 0x32E4 */ s16 h32e4[6];
    /* 0x32F0 */ u8 ray_col[3];
    /* 0x32F3 */ u8 c32f3[3];
    /* 0x32F6 */ u8 sph_alpha;
    /* 0x32F7 */ u8 sph_amax;
    /* 0x32F8 */ u8 pad32f8[0x3910 - 0x32F8];
    /* 0x3910 */ s32 prog2[128];              /* second spark pool (unused) */
    /* 0x3B10 */ s16 laps2[128];
    /* 0x3C10 */ f32 k3c10;
    /* 0x3C14 */ s32 k3c14;
    /* 0x3C18 */ s32 rate2;
    /* 0x3C1C */ s32 k3c1c;
    /* 0x3C20 */ s32 k3c20;
    /* 0x3C24 */ s32 k3c24;
    /* 0x3C28 */ f32 k3c28;
    /* 0x3C2C */ f32 k3c2c;
    /* 0x3C30 */ f32 k3c30;
    /* 0x3C34 */ f32 k3c34;
    /* 0x3C38 */ u8 col2[4];
    /* 0x3C3C */ s32 k3c3c;
    /* 0x3C40 */ f32 k3c40;
    /* 0x3C44 */ f32 k3c44;
    /* 0x3C48 */ s16 k3c48[4][4];
    /* 0x3C68 */ u8 pad3c68[0x3C74 - 0x3C68];
    /* 0x3C74 */ f32 k3c74;
    /* 0x3C78 */ f32 k3c78;
    /* 0x3C7C */ s32 k3c7c;
    /* 0x3C80 */ f32 k3c80;
    /* 0x3C84 */ s32 k3c84;
    /* 0x3C88 */ s32 k3c88;
    /* 0x3C8C */ u8 c3c8c[4];
    /* 0x3C90 */ u8 c3c90[4];
    /* 0x3C94 */ s32 k3c94;
    /* 0x3C98 */ u8 pad3c98[0x3E78 - 0x3C98];
    /* 0x3E78 */ Vec ring_a[2][25];           /* two point rings (unused) */
    /* 0x40D0 */ Vec ring_b[2][25];
    /* 0x4328 */ s32 rprog[8];
    /* 0x4348 */ s32 rrate;
    /* 0x434C */ u8 c434c[4][2];
    /* 0x4354 */ s32 k4354;
    /* 0x4358 */ s32 k4358;
    /* 0x435C */ s32 k435c;
    /* 0x4360 */ s32 k4360;
    /* 0x4364 */ u8 c4364[4];
    /* 0x4368 */ u8 c4368[4];
    /* 0x436C */ s32 light_lv;
    /* 0x4370 */ s32 k4370;
    /* 0x4374 */ s32 light_slot;
    /* 0x4378 */ s32 light_flags;
    /* 0x437C */ u8 lr;
    /* 0x437D */ u8 lg;
    /* 0x437E */ u8 lb;
    /* 0x437F */ u8 pad437f;
    /* 0x4380 */ Vec light_pos;
} B179Fx;

/* The step's scratch (at +0x38 of the original stack frame; its size is what the frame leaves for it). */
typedef struct B179Sc {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ Vec origin;                  /* anchor, moved by anchor_offset * hold */
    /* 0x0010 */ u8 galpha[8];                /* glow quad alphas (fx_b179_glow_place) */
    /* 0x0018 */ u8 pad18[0x12C - 0x18];
    /* 0x012C */ Vec sph_org;                 /* fx_sphere32_place_r1 */
    /* 0x0138 */ Vec sph_pts[32];
    /* 0x02B8 */ u8 pad2b8[4];
    /* 0x02BC */ u8 sph_alpha;
    /* 0x02BD */ u8 pad2bd[3];
    /* 0x02C0 */ f32 size_a;
    /* 0x02C4 */ f32 size_b;
    /* 0x02C8 */ Vec mb_org;                  /* fx_b179_shell_place */
    /* 0x02D4 */ u8 pad2d4[0x25FC - 0x2D4];
    /* 0x25FC */ Vec spos[192];               /* fx_b179_sparks_place */
    /* 0x2EFC */ f32 ssize[192];
    /* 0x31FC */ u8 salpha[192];
    /* 0x32BC */ u8 pad32bc[0x5D00 - 0x32BC];
} B179Sc;

struct FxSphere32PlaceR1Work;
struct FxSphere32PlaceR1Scratch;
static void fx_sphere32_place_r1(void* unused, struct FxSphere32PlaceR1Work* w,
                                 struct FxSphere32PlaceR1Scratch* s);
static void fx_b179_step(FxWaveCtl* ctl, s32 unused, B179Fx* w);
static void fx_b179_shell_place(FxWaveCtl* ctl, B179Fx* w, B179Sc* s);
static void fx_b179_shell_draw(FxWaveCtl* ctl, B179Fx* w, B179Sc* s);
static void fx_b179_rays_draw(FxWaveCtl* ctl, B179Fx* w, B179Sc* s);
static void fx_b179_sparks_place(FxWaveCtl* ctl, B179Fx* w, B179Sc* s);
static void fx_b179_sparks_draw(FxWaveCtl* ctl, B179Fx* w, B179Sc* s);
static void fx_b179_glow_place(FxWaveCtl* ctl, B179Fx* w, B179Sc* s);
static void fx_b179_glow_draw(FxWaveCtl* ctl, B179Fx* w, B179Sc* s);


#include "effect/lib/pool_prefix.inc"

#include "effect/lib/init/fx_fade_init.inc" /* @text 0x3B0 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x450 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x5EC */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x84C */
/* @text 0xBC8 */
/* Start state of b179 (fx_b179_init); the shape of fx_b178_init for this layout. */
static s32 fx_b179_init(FxWaveCtl* ctl, s32 cmd, B179Fx* w)
{
    s32 ret;
    int i;
    int j;
    int m;
    int k;
    f32 ring_r;
    s32 angle;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->k48 = 0;
    w->frame = 0;
    w->stage = 0;
    w->k60 = 0x150;
    w->k64 = 0x800;
    w->k68 = 24.0f;
    w->k6c = 16.0f;
    w->k70 = 0;
    w->k74 = 0;
    w->gw = 120.0f;
    w->gh = 120.0f;
    w->grate = 0x100;
    w->wob_x = 0.5f;
    w->wob_y = 0.5f;
    w->phase = 0;
    w->phase_rate = 0x382;
    for (i = 0; i < 8; i++) {
        w->gprog[i] = ((i + 1) * 0x3800) / 8;
        w->kA4[i] = 10.0f;
        if (i < 0) {
            w->kA4[i] = -10.0f;
        }
    }
    w->ggx = 60.0f;
    w->ggy = 60.0f;
    w->glv = 0;
    w->gcol[0] = 0x80;
    w->gcol[1] = 0x70;
    w->gcol[2] = 0x60;
    w->gamax = 0x18;
    w->gcol[3] = 0;
    for (k = 0; k < 192; k++) {
        w->sprog[k] = (k * -0x4000) / 192;
        w->sflag[k] = 0;
    }
    w->k3230 = 1.0f;
    w->k3234 = 0;
    w->scol[0] = 0x80;
    w->scol[1] = 0x80;
    w->scol[2] = 0x70;
    w->scol[3] = 0x10;
    w->sfade = 0;
    w->sfrate = 0x200;
    w->srate = 0x187;
    w->k323c = 0;
    w->sturn = 0x212;
    w->sspin = 0x60;
    w->srad0 = 4.0f;
    w->srad1 = 512.0f;
    w->srad3 = 8.0f;
    w->ssize0 = 4.0f;
    w->ssize1 = 300.0f;
    w->ssize2 = 32.0f;
    w->k326c = 1;
    w->k3270 = 128.0f;
    w->k3274 = 64.0f;
    w->k3278[0][0] = 0x60;
    w->k3278[1][0] = 0;
    w->k3278[2][0] = 0x20;
    w->k3278[3][0] = 0x20;
    w->k3278[0][1] = 0x20;
    w->k3278[1][1] = 0x20;
    w->k3278[2][1] = 0x20;
    w->k3278[3][1] = 0x20;
    w->k3278[0][2] = 0x40;
    w->k3278[1][2] = 0;
    w->k3278[2][2] = 0x20;
    w->k3278[3][2] = 0x20;
    w->k3278[0][3] = 0;
    w->k3278[1][3] = 0x20;
    w->k3278[2][3] = 0x20;
    w->k3278[3][3] = 0x20;
    w->k110 = 1;
    w->hold = 0x4000;
    w->hold_rate = 0x60;
    w->shell_on = 0x4000;
    w->shell_fade = 0x400;
    w->shell_lv = 0;
    w->shell_rate = 0x180;
    w->spin = 0x600;
    w->mb_r0 = 120.0f;
    w->mb_r1 = 120.0f;
    w->grow = 0x4000;
    w->k226c = 0x4000;
    w->k2278 = 0x400;
    w->k2270 = 0x8000;
    w->k227c = 0x2000;
    w->k2274 = w->k2270;
    w->k2280 = w->k2270;
    w->shell_col[0] = 0x80;
    w->shell_col[1] = 0x80;
    w->shell_col[2] = 0x80;
    w->shell_col[3] = 0x80;
    for (i = 0; i < 17; i++) {
        if (i < 8) {
            w->ramp[i] = w->shell_col[3];
        } else {
            w->ramp[i] = w->shell_col[3] - (w->shell_col[3] * (i - 8)) / 8;
        }
    }
    w->k3298 = 0x50;
    w->k32a0 = 4096.0f;
    w->k329c = 4096.0f;
    w->k32a4 = 0.0f;
    w->k32a8 = 0.0f;
    w->c32ac[0][0] = 0x80;
    w->c32ac[1][0] = 0x80;
    w->c32ac[2][0] = 0x80;
    w->c32ac[3][0] = 0x10;
    w->c32ac[0][1] = 0x80;
    w->c32ac[1][1] = 0x80;
    w->c32ac[2][1] = 0x80;
    w->c32ac[3][1] = 0x10;
    w->h32b4[0] = 0x80;
    w->h32b4[1] = 0x80;
    w->h32b4[2] = 0;
    w->h32b4[3] = 0;
    w->h32b4[4] = w->h32b4[0] / 32;
    w->h32b4[5] = w->h32b4[1] / 8;
    w->sph_rad_start = 1500.0f;
    w->sph_size_a = 40.0f;
    w->sph_size_b = 80.0f;
    w->sphere_prog = 0;
    w->sphere_done = 0;
    w->left = 0;
    w->sph_rad = w->sph_rad_start;
    w->ray_col[0] = 0x80;
    w->ray_col[1] = 0x60;
    w->ray_col[2] = 0x40;
    w->c32f3[0] = 0x60;
    w->c32f3[1] = 0x40;
    w->c32f3[2] = 0x20;
    w->sph_amax = 0x80;
    w->sph_alpha = w->sph_amax;
    w->sphere_rate = 0x800;
    w->seed = 0x285;
    w->h32e4[0] = 0x80;
    w->h32e4[1] = 0x80;
    w->h32e4[2] = 0;
    w->h32e4[3] = 0;
    w->h32e4[4] = 0x20;
    w->h32e4[5] = 0x20;
    w->k3c84 = 0;
    w->k3c88 = 0x400;
    w->k3c74 = 3.0f;
    /* The original stores k3c78 twice (3, then 2); k3c7c is set below. */
    w->k3c78 = 3.0f;
    w->k3c78 = 2.0f;
    w->c3c8c[0] = 0xFF;
    w->c3c8c[1] = 0xB0;
    w->c3c8c[2] = 0xB0;
    w->c3c8c[3] = 0x60;
    w->c3c90[0] = 0xFF;
    w->c3c90[1] = 0x40;
    w->c3c90[2] = 0x40;
    w->c3c90[3] = 0x60;
    w->k3c7c = 0x800;
    w->k3c80 = 1.05f;
    w->olag = 0x300;
    for (m = 0; m < 64; m++) {
        w->oprog[m] = (m * -0x4000) / 64;
        w->olaps[m] = 0;
    }
    w->orate = 0x480;
    w->orad = 60.0f;
    w->owidth = 0.5f;
    w->ocol[0] = 0x80;
    w->ocol[1] = 0x80;
    w->ocol[2] = 0x80;
    w->ocol[3] = 0x60;
    for (i = 0; i < 2; i++) {
        ring_r = 64.0f + 20.0f * (f32)i;
        for (j = 0; j <= 24; j++) {
            angle = (j * 0x10000) / 24;
            w->ring_a[i][j].x = ring_r * math_sin(angle);
            w->ring_a[i][j].y = 0.0f;
            w->ring_a[i][j].z = ring_r * math_sin(angle + 0x4000);
            if (i == 0) {
                w->ring_b[i][j].x = 1.3f * (ring_r * math_sin(angle));
                w->ring_b[i][j].y = 0.0f;
                w->ring_b[i][j].z = 1.3f * (ring_r * math_sin(angle + 0x4000));
            } else {
                w->ring_b[i][j].x = 0.7f * (ring_r * math_sin(angle));
                w->ring_b[i][j].y = 0.0f;
                w->ring_b[i][j].z = 0.7f * (ring_r * math_sin(angle + 0x4000));
            }
        }
    }
    w->rprog[0] = 0;
    w->rprog[1] = -0x800;
    w->rprog[2] = -0x1000;
    w->rprog[3] = -0x1800;
    w->rprog[4] = -0x2000;
    w->rprog[5] = -0x2800;
    w->rprog[6] = -0x3000;
    w->rprog[7] = -0x3800;
    w->rrate = 0x280;
    w->k3c94 = 0;
    w->c434c[0][0] = 0xD0;
    w->c434c[1][0] = 0x80;
    w->c434c[2][0] = 0x80;
    w->c434c[3][0] = 0;
    w->c434c[0][1] = 0xFF;
    w->c434c[1][1] = 0xD0;
    w->c434c[2][1] = 0xD0;
    w->c434c[3][1] = 0xFF;
    w->k4354 = 0xD58;
    w->k4358 = 0xA65;
    w->k435c = 0;
    w->k4360 = 0x400;
    w->c4364[0] = 0xB0;
    w->c4364[1] = 0x50;
    w->c4364[2] = 0;
    w->c4364[3] = 0x50;
    w->c4368[0] = 0xFF;
    w->c4368[1] = 0x40;
    w->c4368[2] = 0x20;
    w->c4368[3] = 0xFF;
    for (i = 0; i < 128; i++) {
        w->prog2[i] = (i * -0x4000) / 128;
        w->laps2[i] = 0;
    }
    w->k3c10 = 1.0f;
    w->k3c14 = 0;
    w->col2[0] = 0x80;
    w->col2[1] = 0x80;
    w->col2[2] = 0x80;
    w->col2[3] = 0x80;
    w->rate2 = 0x487;
    w->k3c1c = 0;
    w->k3c20 = 0x152;
    w->k3c24 = 0;
    w->k3c28 = 8.0f;
    w->k3c2c = 0.5f;
    w->k3c30 = 1.0f;
    w->k3c34 = 1.0f;
    w->k3c40 = 128.0f;
    w->k3c44 = 64.0f;
    w->k3c3c = 4;
    w->k3c48[0][0] = 0;
    w->k3c48[1][0] = 0x20;
    w->k3c48[2][0] = 0x20;
    w->k3c48[3][0] = 0x20;
    w->k3c48[0][1] = 0x20;
    w->k3c48[1][1] = 0x20;
    w->k3c48[2][1] = 0x20;
    w->k3c48[3][1] = 0x20;
    w->k3c48[0][2] = 0x40;
    w->k3c48[1][2] = 0x20;
    w->k3c48[2][2] = 0x20;
    w->k3c48[3][2] = 0x20;
    w->k3c48[0][3] = 0x60;
    w->k3c48[1][3] = 0x20;
    w->k3c48[2][3] = 0x20;
    w->k3c48[3][3] = 0x20;
    w->light_lv = 0;
    w->k4370 = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lr = 0xFF;
    w->lg = 0x20;
    w->lb = 0;
    return ret;
}
/* @text 0x1774 */
/*
 * One frame of b179 (fx_b179_step): the centre points follow the target (the source from stage 10);
 * the parts are placed, a dark full-screen layer is drawn in front of everything (screen-space quad of the camera's
 * aspect at the focal plane), then the parts are drawn. Then the spark boost falls, the sparks run (restarting at the
 * centre until closing), the shell grows from stage 2 and fades once hold has run down from stage 4, the sphere opens
 * from stage 5, and once the shell is gone the glow rises, and falls again at stage 0xFFFF, after which b179 is done.
 */
static void fx_b179_step(FxWaveCtl* ctl, s32 unused, B179Fx* w)
{
    B179Sc sc;
    struct {
        GfxPrim hdr;
        GXColor col;
        Vec v[2];
    } bg;
    GfxOT* ot;
    u8* cursor;
    f32 focal;
    f32 aspect;
    int i;

    ot = gfx_get_ot();
    if (w->stage < 10) {
        w->center = ctl->p2;
        w->start = ctl->p2;
        w->anchor = ctl->p2;
        w->p54 = ctl->p2;
    } else {
        w->center = ctl->src;
        w->start = ctl->src;
        w->anchor = ctl->src;
        w->p54 = ctl->src;
    }
    sc.origin.x = w->anchor.x + (w->anchor_offset.x * (f32)w->hold) / 16384.0f;
    sc.origin.y = w->anchor.y + (w->anchor_offset.y * (f32)w->hold) / 16384.0f;
    sc.origin.z = w->anchor.z + (w->anchor_offset.z * (f32)w->hold) / 16384.0f;
    gfx_queue_tex_capture(3, ot, -1);
    if (w->stage >= 5) {
        fx_sphere32_place_r1(ctl, (struct FxSphere32PlaceR1Work*)w, (struct FxSphere32PlaceR1Scratch*)&sc);
    }
    fx_b179_sparks_place(ctl, w, &sc);
    fx_b179_glow_place(ctl, w, &sc);
    if (w->shell_on != 0) {
        fx_b179_shell_place(ctl, w, &sc);
    }
    focal = cam_get_focal_length(-1);
    aspect = cam_get_aspect(-1);
    cursor = gfx_group_begin();
    bg.hdr.flags = GFX_PRIM_RECT;
    bg.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X2;
    bg.hdr.count_m1 = 1;
    bg.hdr.tex_layers = 0;
    bg.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_POS_X2;
    bg.hdr.next = NULL;
    prim_set_mtx(&bg.hdr, 2);
    {
        GXColor bg_col = { 0x00, 0x00, 0x00, 0x80 };

        bg.col = bg_col;
    }
    bg.v[0].x = -240.0f * aspect;
    bg.v[0].y = -240.0f;
    bg.v[0].z = focal;
    bg.v[1].x = 240.0f * aspect;
    bg.v[1].y = 240.0f;
    bg.v[1].z = focal;
    gfx_queue_color_update(0, NULL, 0);
    gfx_queue_alpha_update(1, NULL, 0);
    gfx_submit(&bg.hdr, NULL, 0);
    gfx_queue_alpha_update(-1, NULL, 0);
    gfx_queue_color_update(-1, NULL, 0);
    gfx_group_end((GfxPrim*)cursor, ot, -1);
    if (w->stage >= 5) {
        fx_b179_rays_draw(ctl, w, &sc);
    }
    fx_b179_sparks_draw(ctl, w, &sc);
    fx_b179_glow_draw(ctl, w, &sc);
    if (w->shell_on != 0) {
        fx_b179_shell_draw(ctl, w, &sc);
    }
    gfx_queue_tex_capture(3, ot, 0);
    if (w->stage >= 0) {
        w->sfade -= w->sfrate;
        if (w->sfade < 0) {
            w->sfade = 0;
        }
    }
    if (w->stage >= 0 && w->stage < 10) {
        for (i = 0; i < 192; i++) {
            w->sprog[i] += w->srate;
            if (w->sprog[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->sprog[i] -= 0x4000;
                    w->spos[i] = w->center;
                } else {
                    w->sprog[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 0) {
        if (w->stage >= 2) {
            w->shell_lv += w->shell_rate;
            if (w->shell_lv > 0x4000) {
                w->shell_lv = 0x4000;
            }
        }
        if (w->stage >= 4) {
            w->hold -= w->hold_rate;
            if (w->hold < 0) {
                w->hold = 0;
            }
        }
        if (w->hold == 0) {
            w->shell_on -= w->shell_fade;
            if (w->shell_on < 0) {
                w->shell_on = 0;
            }
        }
    }
    if (w->stage >= 5) {
        w->left += 0x50;
        if (w->left >= 0x4000) {
            w->left = 0x4000;
        }
        if (w->stage < FX_STAGE_END) {
            w->sphere_prog += w->sphere_rate;
            if (w->sphere_prog > 0x4000) {
                w->sphere_prog = 0x4000;
                w->sphere_done = 1;
            }
        } else {
            w->sphere_prog = 0x4000;
        }
    }
    if (w->stage >= 0) {
        for (i = 0; i < 64; i++) {
            w->oprog[i] += w->orate;
            if (w->oprog[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->oprog[i] -= 0x4000;
                    w->olaps[i]++;
                } else {
                    w->oprog[i] = 0x4000;
                }
            }
        }
    }
    if (w->shell_on == 0) {
        w->phase += w->phase_rate;
        if (w->stage < FX_STAGE_END) {
            w->glv += w->grate;
            if (w->glv >= 0x4000) {
                w->glv = 0x4000;
            }
        } else {
            w->glv -= w->grate;
            if (w->glv <= 0) {
                w->glv = 0;
                w->stage = FX_STAGE_DONE;
            }
        }
    }
    w->frame++;
}
/* @text 0x1E90 */
/*
 * Places b179's shell (fx_b179_shell_place; the fx_ch125_mb_place shape): radii mb_r0 / mb_r1 times the
 * growth, the wobble a phase stepped 0x1853 per ring and scaled by 1 - cos(hold) (so it fades out as hold runs down),
 * the alpha ramp the shell colour's alpha times shell_on. The origin is the centre.
 */
static void fx_b179_shell_place(FxWaveCtl* ctl, B179Fx* w, B179Sc* s)
{
    f32 poly_r;
    f32 tex_r;
    f32 poly_max;
    f32 tex_max;
    s32 ang;
    int j;
    s32 i;
    s32 tex_angle;
    s32 wob;

    ang = w->grow;
    poly_max = (w->mb_r0 * (f32)ang) / 16384.0f;
    tex_max = (w->mb_r1 * (f32)ang) / 16384.0f;
    for (j = 0; j <= 16; j++) {
        w->ramp[j] = (w->shell_col[3] * w->shell_on) / 16384;
    }
    for (j = 0; j < 16; j++) {
        poly_r = poly_max * (f32)(j + 1) / 16.0f;
        tex_r = tex_max * (f32)(j + 1) / 16.0f;
        wob = (s32)((f32)(j * 0x1853) * (1.0f - math_sin(w->hold + 0x4000)));
        for (i = 0; i <= 32; i++) {
            ang = (i << 16) / 32;
            tex_angle = (s32)((f32)ang + 16384.0f * math_sin(wob));
            w->ta[j][i] = poly_r * math_sin(ang + 0x4000);
            w->tb[j][i] = poly_r * math_sin(ang);
            w->tc[j][i] = tex_r * math_sin(tex_angle + 0x4000);
            w->td[j][i] = tex_r * math_sin(tex_angle);
        }
    }
    s->mb_org = w->center;
}
/* @text 0x21F8 */
/*
 * Draws b179's shell (fx_b179_shell_draw; the fx_mb_draw_r1 shape): 16 rings of screen-copy quads round
 * the projected origin, the texture coordinates from the inner edge (tc, td) and the corners from the outer (ta, tb);
 * the colour is the shell colour times shell_lv, the alpha the ramp.
 */
static void fx_b179_shell_draw(FxWaveCtl* ctl, B179Fx* w, B179Sc* s)
{
    f32 depth;
    GfxPrim dead;
    FxProjSlot24 tmp;
    Vec pts[4];
    FxQuadT q;
    s32 r;
    GfxOT* ot;
    s32 i;
    u8 cr;
    u8 cg;
    u8 cb;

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
    fx_quad_texture(&q.q, w->tex[1], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    math_world_to_view(&s->mb_org, ctl->view, &tmp.pos, &depth);
    cr = (w->shell_col[0] * w->shell_lv) / 16384;
    cg = (w->shell_col[1] * w->shell_lv) / 16384;
    cb = (w->shell_col[2] * w->shell_lv) / 16384;
    for (r = 0; r < 16; r++) {
        if (r == 0) {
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
                gfx_submit(&q.q.hdr, ot, 0);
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
                gfx_submit(&q.q.hdr, ot, 0);
            }
        }
    }
}
#include "effect/lib/ring/fx_sphere32_place_r1.inc" /* @text 0x2774 */
/* @text 0x2968 */
/*
 * Draws b179's sphere of rays (fx_b179_rays_draw; the fx_ch125_rays_draw shape without the blend call):
 * while the sphere has progress, a textured strip from the projected origin to each of the 32 points (sizes 1.2 times
 * larger on odd frames), in the ray colour from the sphere alpha to nothing.
 */
static void fx_b179_rays_draw(FxWaveCtl* host, B179Fx* w, B179Sc* s)
{
    FxQuadT q;
    FxQuadCP plain;
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 seg_depth[2];
    Vec seg_view[2];
    f32 width_a;
    f32 width_b;
    GfxOT* ot;
    s32 k;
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
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    plain.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    plain.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    plain.hdr.count_m1 = 3;
    plain.hdr.tex_layers = 0;
    plain.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    plain.hdr.next = NULL;
    prim_set_mtx(&plain.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[0], 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.5f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.5f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 0.5f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 0.5f;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_blend_mode(&plain.hdr, 1);
    if (w->sphere_prog > 0) {
        width_a = s->size_a;
        width_b = s->size_b;
        if (w->frame % 2 != 0) {
            width_a *= 1.2f;
            width_b *= 1.2f;
        }
        math_world_to_view(&s->sph_org, host->view, &dead.pos, &seg_depth[0]);
        seg_view[0] = dead.pos;
        for (k = 0; k < 32; k++) {
            cr = w->ray_col[0];
            cg = w->ray_col[1];
            cb = w->ray_col[2];
            ca = s->sph_alpha;
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = ca;
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = ca;
            q.q.v[2].color.r = cr;
            q.q.v[2].color.g = cg;
            q.q.v[2].color.b = cb;
            q.q.v[2].color.a = 0;
            q.q.v[3].color.r = cr;
            q.q.v[3].color.g = cg;
            q.q.v[3].color.b = cb;
            q.q.v[3].color.a = 0;
            math_world_to_view(&s->sph_pts[k], host->view, &dead.pos, &seg_depth[1]);
            seg_view[1] = dead.pos;
            fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, width_a, width_b);
            q.q.v[0].pos = out[0];
            q.q.v[1].pos = out[1];
            q.q.v[2].pos = out[2];
            q.q.v[3].pos = out[3];
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * seg_depth[0]));
        }
    }
}
/* @text 0x2CF0 */
/*
 * Places b179's 192 sparks (fx_b179_sparks_place; fx_b178_sparks_place for this layout): a spark whose
 * progress is 0 restarts at the centre. It rises on a spiral round its origin whose radius shrinks with the progress
 * and turns by `sturn` per frame. Its size follows the remaining progress, its alpha (plus the boost) holds until the
 * last 0x2000 and fades out then.
 */
/* Matching shape: docs/hard-functions.md, fn_162_orbit_dead_a. */
static void fn_162_orbit_dead_a(f32* k, u32 u)
{
    k[0] = (f32)u;
}

static void fn_162_orbit_dead_b(f32* k)
{
    k[0] = -320.0f;
    k[1] = 0.03125f;
}

/* The orbit streams' place and draw (library bodies nothing in b179 calls; the linker strips them, their literals
 * stay). */
#include "effect/lib/funnel/fx_orbit64_place.inc"
#include "effect/lib/funnel/fx_orbit64_draw.inc"
static void fx_b179_sparks_place(FxWaveCtl* ctl, B179Fx* w, B179Sc* s)
{
    int i;
    s32 tilt = 0x5863;
    s32 turn = 0x2356;
    s32 wob_angle = 0x5423;
    s32 spin;
    s32 boost;
    s32 progress;
    s32 spun_turn;
    s32 remain;
    f32 radius;
    f32 y;
    f32 flat;

    spin = w->sturn * w->frame;
    boost = ((0x80 - w->scol[3]) * w->sfade) / 16384;
    for (i = 0; i < 192; i++) {
        progress = w->sprog[i];
        if (progress <= 0) {
            progress = 0;
            w->spos[i] = w->center;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        remain = 0x4000 - progress;
        if (w->sflag[i] != 0) {
            radius = w->srad0 + w->srad1 * w->srad3 * math_sin(remain);
        } else {
            radius = w->srad0 + w->srad1 * math_sin(remain);
        }
        y = radius * math_sin(tilt + 0x4000);
        flat = radius * math_sin(tilt);
        s->ssize[i] = w->ssize0 + math_sin(remain) * (w->ssize1 + w->ssize2 * math_sin(wob_angle));
        spun_turn = turn + spin;
        s->spos[i].x = flat * math_sin(spun_turn);
        s->spos[i].y = flat * math_sin(spun_turn + 0x4000);
        s->spos[i].z = y;
        PSVECAdd(&w->spos[i], &s->spos[i], &s->spos[i]);
        if (remain < 0x2000) {
            s->salpha[i] = w->scol[3] + boost;
        } else {
            s->salpha[i] = ((0x4000 - remain) * (w->scol[3] + boost)) / 8192;
        }
        wob_angle += 0x5853;
        tilt += 0x2358;
        turn += 0x5358;
    }
}
/* @text 0x2F08 */
/*
 * Draws b179's sparks (fx_b179_sparks_draw; fx_b178_sparks_draw for this layout) as turned squares of
 * tex[2] in the spark colour with each spark's own alpha, while its progress is strictly between 0 and 0x4000.
 */
static void fx_b179_sparks_draw(FxWaveCtl* ctl, B179Fx* w, B179Sc* s)
{
    FxQuad1C q;
    FxPrim1 dead;
    Vec center;
    f32 depth;
    GfxOT* ot;
    int i;
    s32 spin;
    s32 angle;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    f32 corner_dx;
    f32 size;
    f32 corner_dy;

    ot = gfx_get_ot();
    spin = w->sspin * w->frame;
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
    for (i = 0; i < 192; i++) {
        if (w->sprog[i] > 0 && w->sprog[i] < 0x4000) {
            angle = i * 0x1850 + (i % 3) * 0x850 + spin;
            cr = w->scol[0];
            cg = w->scol[1];
            cb = w->scol[2];
            ca = s->salpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->spos[i], ctl->view, &dead.pos, &depth);
            center = dead.pos;
            size = s->ssize[i];
            corner_dx = size * math_sin(angle - 0x2000);
            corner_dy = size * math_sin(angle + 0x2000);
            q.v[0].pos = center;
            q.v[1].pos = center;
            q.v[2].pos = center;
            q.v[3].pos = center;
            q.v[0].pos.x = q.v[0].pos.x + corner_dx;
            q.v[0].pos.y = q.v[0].pos.y + corner_dy;
            q.v[1].pos.x = q.v[1].pos.x - corner_dy;
            q.v[1].pos.y = q.v[1].pos.y + corner_dx;
            q.v[2].pos.x = q.v[2].pos.x - corner_dx;
            q.v[2].pos.y = q.v[2].pos.y - corner_dy;
            q.v[3].pos.x = q.v[3].pos.x + corner_dy;
            q.v[3].pos.y = q.v[3].pos.y - corner_dx;
            gfx_submit(&q.hdr, ot, 0);
        }
    }
}
/* @text 0x3200 */
/*
 * Sets b179's glow alphas (fx_b179_glow_place): the glow alpha is gamax times the glow level. Each of
 * the eight quads has it until its progress reaches 0x3000 and fades out over the last 0x1000.
 */
static void fx_b179_glow_place(FxWaveCtl* ctl, B179Fx* w, B179Sc* s)
{
    s32 level;
    s32 progress;
    s32 i;

    level = w->glv;
    if (level < 0) {
        level = 0;
    } else if (level > 0x4000) {
        level = 0x4000;
    }
    w->gcol[3] = (w->gamax * level) / 16384;
    for (i = 0; i < 8; i++) {
        progress = w->gprog[i];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        if (progress < 0x3000) {
            s->galpha[i] = w->gcol[3];
        } else {
            s->galpha[i] = (w->gcol[3] * (0x4000 - progress)) / 4096;
        }
    }
}
/* @text 0x32FC */
/*
 * Draws b179's glow (fx_b179_glow_draw; the fx_flare_draw shape): the screen is copied (the target's
 * model texture slot is released first if it has one) and eight quads of the copy are drawn round the projected
 * start point, each grown by its progress, pushed away from the screen centre and wobbled. The texture coordinates
 * come from a rectangle of gw x gh round the point, the corners from one of 2 gw x 2 gh at twice the point's depth.
 * The original clamps the corners of the texture rectangle to the screen and then overwrites them.
 */
/* Matching shape: docs/hard-functions.md, fn_162_glow_dead. */
static void fn_162_glow_dead(Vec* out)
{
    Vec zero = { 0.0f, 0.0f, 0.0f };

    *out = zero;
}

static void fx_b179_glow_draw(FxWaveCtl* host, B179Fx* w, B179Sc* s)
{
    GfxPrim dead;
    Vec cen_view;
    Vec screen_c;
    f32 depth;
    f32 far_z;
    f32 shrink;
    Vec pts[4];
    f32 half_x;
    f32 screen_x;
    s32 i;
    FxQuadT q;
    s32 wob_phase;
    f32 screen_y;
    f32 half_y;
    FxQuadCP quad_cp;
    s32 progress;
    f32 corner_x;
    FxProjSlot24 proj;
    Vec corner_off[4];
    Vec off;
    f32 corner_y;
    GfxOT* ot;
    Vec wob;
    f32 persp;
    f32 wob_dx;
    f32 wob_dy;

    corner_x = 2.0f * w->gw;
    i = w->phase;
    corner_y = 2.0f * w->gh;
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
    quad_cp.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad_cp.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    quad_cp.hdr.count_m1 = 3;
    quad_cp.hdr.tex_layers = 0;
    quad_cp.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    quad_cp.hdr.next = NULL;
    prim_set_mtx(&quad_cp.hdr, 1);
    prim_set_blend_mode(&quad_cp.hdr, 1);
    prim_set_flag_bits(&quad_cp.hdr, 0x40000);
    w->cap = (GameTexBuf*)model_capture_simple(w->target, 0);
    if (w->cap != NULL) {
        model_capture_end();
    }
    w->cap = (GameTexBuf*)fx_tex_slot_get(3);
    efb_tex_capture(w->cap, 0, 1);
    w->cap = (GameTexBuf*)fx_tex_slot_get(3);
    fx_quad_texture(&q.q, w->cap, 0, 0, 1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    quad_cp.v[0].color.r = w->gcol[0];
    quad_cp.v[0].color.g = w->gcol[1];
    quad_cp.v[0].color.b = w->gcol[2];
    quad_cp.v[0].color.a = 0x20;
    quad_cp.v[1].color.r = w->gcol[0];
    quad_cp.v[1].color.g = w->gcol[1];
    quad_cp.v[1].color.b = w->gcol[2];
    quad_cp.v[1].color.a = 0x20;
    quad_cp.v[2].color.r = w->gcol[0];
    quad_cp.v[2].color.g = w->gcol[1];
    quad_cp.v[2].color.b = w->gcol[2];
    quad_cp.v[2].color.a = 0x20;
    quad_cp.v[3].color.r = w->gcol[0];
    quad_cp.v[3].color.g = w->gcol[1];
    quad_cp.v[3].color.b = w->gcol[2];
    quad_cp.v[3].color.a = 0x20;
    math_world_to_view(&w->start, host->view, &proj.pos, &depth);
    cen_view = proj.pos;
    persp = 633.0f / -cen_view.z;
    wob_dx = w->wob_x * persp;
    wob_dy = w->wob_y * persp;
    half_x = w->gw * persp;
    half_y = w->gh * persp;
    screen_x = cen_view.x * persp;
    screen_y = cen_view.y * persp;
    far_z = 2.0f * cen_view.z;
    screen_c.x = screen_x;
    screen_c.y = screen_y;
    screen_c.z = -633.0f;
    pts[0] = screen_c;
    pts[1] = screen_c;
    pts[2] = screen_c;
    pts[3] = screen_c;
    pts[0].x -= half_x;
    pts[0].y += half_y;
    pts[1].x += half_x;
    pts[1].y += half_y;
    pts[2].x += half_x;
    pts[2].y -= half_y;
    pts[3].x -= half_x;
    pts[3].y -= half_y;
    wob_phase = i;
    for (i = 0; i < 8; i++) {
        q.q.v[0].color.r = w->gcol[0];
        q.q.v[0].color.g = w->gcol[1];
        q.q.v[0].color.b = w->gcol[2];
        q.q.v[0].color.a = s->galpha[i];
        q.q.v[1].color.r = w->gcol[0];
        q.q.v[1].color.g = w->gcol[1];
        q.q.v[1].color.b = w->gcol[2];
        q.q.v[1].color.a = s->galpha[i];
        q.q.v[2].color.r = w->gcol[0];
        q.q.v[2].color.g = w->gcol[1];
        q.q.v[2].color.b = w->gcol[2];
        q.q.v[2].color.a = s->galpha[i];
        q.q.v[3].color.r = w->gcol[0];
        q.q.v[3].color.g = w->gcol[1];
        q.q.v[3].color.b = w->gcol[2];
        q.q.v[3].color.a = s->galpha[i];
        progress = w->gprog[i];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        off.x = ((f32)progress * (w->ggx * persp)) / 16384.0f;
        off.y = ((f32)progress * (w->ggy * persp)) / 16384.0f;
        off.z = 0.0f;
        corner_off[0].x = -off.x;
        corner_off[0].y = off.y;
        corner_off[0].z = 0.0f;
        corner_off[1].x = off.x;
        corner_off[1].y = off.y;
        corner_off[1].z = 0.0f;
        corner_off[2].x = off.x;
        corner_off[2].y = -off.y;
        corner_off[2].z = 0.0f;
        corner_off[3].x = -off.x;
        corner_off[3].y = -off.y;
        corner_off[3].z = 0.0f;
        progress = w->gprog[i];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        shrink = -(w->ggx * (f32)progress / 16384.0f);
        off.x = (shrink * screen_x) / 320.0f;
        shrink = -(w->ggy * (f32)progress / 16384.0f);
        off.y = (shrink * screen_y) / 240.0f;
        off.z = 0.0f;
        PSVECAdd(&off, &corner_off[0], &corner_off[0]);
        PSVECAdd(&off, &corner_off[1], &corner_off[1]);
        PSVECAdd(&off, &corner_off[2], &corner_off[2]);
        PSVECAdd(&off, &corner_off[3], &corner_off[3]);
        wob.x = wob_dx * math_sin(wob_phase + i * 0x3583);
        wob.y = wob_dy * math_sin(wob_phase + i * 0x5583);
        wob.z = 0.0f;
        PSVECAdd(&wob, &corner_off[0], &corner_off[0]);
        PSVECAdd(&wob, &corner_off[1], &corner_off[1]);
        PSVECAdd(&wob, &corner_off[2], &corner_off[2]);
        PSVECAdd(&wob, &corner_off[3], &corner_off[3]);
        fx_quad_screen_uv(&q.q, pts, 1.0f);
        if (q.q.v[0].pos.x < -320.0f) { q.q.v[0].pos.x = -320.0f; }
        if (q.q.v[1].pos.x < -320.0f) { q.q.v[1].pos.x = -320.0f; }
        if (q.q.v[2].pos.x < -320.0f) { q.q.v[2].pos.x = -320.0f; }
        if (q.q.v[3].pos.x < -320.0f) { q.q.v[3].pos.x = -320.0f; }
        if (320.0f < q.q.v[0].pos.x) { q.q.v[0].pos.x = 320.0f; }
        if (320.0f < q.q.v[1].pos.x) { q.q.v[1].pos.x = 320.0f; }
        if (320.0f < q.q.v[2].pos.x) { q.q.v[2].pos.x = 320.0f; }
        if (320.0f < q.q.v[3].pos.x) { q.q.v[3].pos.x = 320.0f; }
        if (q.q.v[0].pos.y < -240.0f) { q.q.v[0].pos.y = -240.0f; }
        if (q.q.v[1].pos.y < -240.0f) { q.q.v[1].pos.y = -240.0f; }
        if (q.q.v[2].pos.y < -240.0f) { q.q.v[2].pos.y = -240.0f; }
        if (q.q.v[3].pos.y < -240.0f) { q.q.v[3].pos.y = -240.0f; }
        if (240.0f < q.q.v[0].pos.y) { q.q.v[0].pos.y = 240.0f; }
        if (240.0f < q.q.v[1].pos.y) { q.q.v[1].pos.y = 240.0f; }
        if (240.0f < q.q.v[2].pos.y) { q.q.v[2].pos.y = 240.0f; }
        if (240.0f < q.q.v[3].pos.y) { q.q.v[3].pos.y = 240.0f; }
        q.q.v[0].pos = cen_view;
        q.q.v[1].pos = cen_view;
        q.q.v[2].pos = cen_view;
        q.q.v[3].pos = cen_view;
        q.q.v[0].pos.x -= corner_x;
        q.q.v[0].pos.y += corner_y;
        q.q.v[1].pos.x += corner_x;
        q.q.v[1].pos.y += corner_y;
        q.q.v[2].pos.x += corner_x;
        q.q.v[2].pos.y -= corner_y;
        q.q.v[3].pos.x -= corner_x;
        q.q.v[3].pos.y -= corner_y;
        q.q.v[0].pos.z = q.q.v[1].pos.z = q.q.v[2].pos.z = q.q.v[3].pos.z = far_z;
        q.q.v[0].pos.x += corner_off[0].x;
        q.q.v[0].pos.y += corner_off[0].y;
        q.q.v[1].pos.x += corner_off[1].x;
        q.q.v[1].pos.y += corner_off[1].y;
        q.q.v[2].pos.x += corner_off[2].x;
        q.q.v[2].pos.y += corner_off[2].y;
        q.q.v[3].pos.x += corner_off[3].x;
        q.q.v[3].pos.y += corner_off[3].y;
        gfx_submit(&q.q.hdr, ot, (u32)depth);
    }
}
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg.inc" /* @text 0x4 */
/* The start's attachment points (an inline helper in the original, as in b115/b123/b178: its values are
 * temporaries). */
static inline void fx_b179_attach_points(void)
{
    s32 tgt_model;
    s32 src_model;

    tgt_model = effect_get_arg_c();
    src_model = effect_get_arg_b();
    model_set_attach_joint(tgt_model, 0, 1);
    model_set_attach_joint(src_model, 0, 1);
}

/* @text 0x28 _unresolved (size 0x388) */
/*
 * The effect function of b179: the start sets debug level 4, clears the controller, sets attachment point 0 of both
 * targets to joint 1 and runs the fade start and then (when it succeeds) the module start. Each frame it updates the
 * end points (the attachment points directly), runs the step and moves the stage on by frame: 2 at 0x1E, 4 at 0x31,
 * 5 at 0x1D6 and 10 at 0x2E4 (the glow quads grow to 300, the sphere sizes change, the spark alpha drops to 0x10 and
 * the fade is told to start). Done when the step sets the stage to 0x10000; ends after frame 0x7D0.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block before this function's own literals
     * (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    B179Fx* w = (B179Fx*)(ctl + 1);
    FxFadeWork* fade = (FxFadeWork*)(w + 1);
    Vec dir;
    s32 tgt_model;
    s32 src_model;
    s32 ret;

    if (cmd >= 0) {
        dbg_overlay_set(4);
        ctl->done = 0;
        ctl->frame = 0;
        ctl->t = 0;
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        ctl->rx = 0;
        ctl->ry = 0;
        ctl->rz = 0;
        fx_b179_attach_points();
        ret = fx_fade_init(ctl, cmd, fade);
        if (ret == 0) {
            return fx_b179_init(ctl, cmd, w);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    tgt_model = effect_get_arg_c();
    src_model = effect_get_arg_b();
    model_get_attach_pos(tgt_model, 0, &ctl->src);
    model_get_attach_pos(src_model, 0, &ctl->p2);
    PSVECSubtract(&ctl->p2, &ctl->src, &ctl->dir);
    if (ctl->frame == 0) {
        ctl->mid0 = ctl->src;
        ctl->dst = ctl->p2;
        ctl->dir0 = ctl->dir;
    }
    dir = ctl->dir;
    ctl->dirs.x = dir.x * (f32)ctl->t / 65536.0f;
    ctl->dirs.y = dir.y * (f32)ctl->t / 65536.0f;
    ctl->dirs.z = dir.z * (f32)ctl->t / 65536.0f;
    if (ctl->frame >= 0) {
        w->target = src_model;
        fx_b179_step(ctl, cmd, w);
    }
    if (ctl->frame >= 0x1E && w->stage < 2) {
        w->stage = 2;
    }
    if (ctl->frame >= 0x31 && w->stage < 4) {
        w->stage = 4;
    }
    if (ctl->frame >= 0x1D6 && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= 0x2E4 && w->stage < 10) {
        w->stage = 10;
        w->gw = 300.0f;
        w->gh = 300.0f;
        w->sph_size_a = 20.0f;
        w->sph_size_b = 40.0f;
        w->scol[3] = 0x10;
        if (ctl->frame >= 0 && fade->stage < 1) {
            fade->stage = 1;
        }
    }
    if (w->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame > 0x7D0) {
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
