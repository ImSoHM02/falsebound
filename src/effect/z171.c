/*
 * Effect module z171. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 *
 * Gemini Elf's attack (monsters 170, 171). The two elves (models 0x36A and 0x36B, the third party member is moved
 * out of the way) are drawn into the two halves of the screen on the first frame (fn_37_1DD8), the halves slide
 * apart over a grey fade (fn_37_5210), then each elf fires a scr80-like beam from the middle of its two attachment
 * points at the mean of the targets (fn_37_2068 runs the beam parts once per elf), ending in a sphere burst and the
 * eight falling model shells of the scr80 family.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

/* The controller as this module sees it (FxOrb64Ctl's target lists plus FxWaveCtl's transform). */
typedef struct Z171Ctl {
    /* 0x000 */ s32 frame;
    /* 0x004 */ s32 a[6]; /* model slots of the first target mask */
    /* 0x01C */ s32 b[6]; /* model slots of the second target mask */
    /* 0x034 */ s32 nb;
    /* 0x038 */ Vec src;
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
} Z171Ctl;

/*
 * The work area (+0x30C of the controller). Arrays of two are per elf (index `cur` while the step runs the beam
 * parts for that elf). Member names follow FxScr80Top where the role is the same.
 */
typedef struct Z171Work {
    /* 0x0000 */ s32 slot[3];      /* model slots: elf 0x36A, elf 0x36B, the third party member */
    /* 0x000C */ s32 id[3];        /* their model ids */
    /* 0x0018 */ Vec home[3];      /* their positions at the start (restored at the end) */
    /* 0x003C */ GameTexBuf* tex[6];
    /* 0x0054 */ GameTexBuf* cap; /* the screen copy of the two pictures (fn_37_1DD8) */
    /* 0x0058 */ GameTexBuf* tex_scr;
    /* 0x005C */ f32 depth;        /* sort depth of the beam passes */
    /* 0x0060 */ s32 side;         /* side of the attacker (mirrors the elves' places) */
    /* 0x0064 */ Vec mid[2];       /* middle of attachment points 0 and 1 of each elf */
    /* 0x007C */ Vec lsrc;         /* the current elf's beam: from mid[cur] */
    /* 0x0088 */ Vec ldst;         /* to the targets */
    /* 0x0094 */ u8 pad94[0xA0 - 0x94];
    /* 0x00A0 */ Vec ldir;
    /* 0x00AC */ s32 cur;
    /* 0x00B0 */ s32 tstage[2];    /* stage of each elf's beam parts */
    /* 0x00B8 */ s32 kb8;
    /* 0x00BC */ Vec bpos[6];      /* attachment points of the b slots */
    /* 0x0104 */ s32 w104;
    /* 0x0108 */ s32 tick;
    /* 0x010C */ s32 stage;
    /* 0x0110 */ f32 f110;
    /* 0x0114 */ u8 pad114[0x120 - 0x114];
    /* 0x0120 */ s32 k54;
    /* 0x0124 */ s32 k58;
    /* 0x0128 */ f32 k5c;
    /* 0x012C */ f32 k60;
    /* 0x0130 */ Vec quad[2][4];   /* corners of the two picture halves (screen units) */
    /* 0x0190 */ s32 slide[2];     /* 0x4000 at the start, down to 0: how far each half has slid in */
    /* 0x0198 */ s32 pic_a;        /* alpha of the pictures */
    /* 0x019C */ s32 pic_lv;       /* their level */
    /* 0x01A0 */ f32 scr_w;
    /* 0x01A4 */ f32 scr_h;
    /* 0x01A8 */ s16 rect[4][2];   /* x, y, width, height of each half */
    /* 0x01B8 */ s32 fade_a;       /* alpha of the grey fade */
    /* 0x01BC */ s32 fade_lv;
    /* 0x01C0 */ Vec rorg;         /* the disc (fx_rings2_pair_place_r1, fn_37_4840) */
    /* 0x01CC */ f32 rka;
    /* 0x01D0 */ f32 rkb;
    /* 0x01D4 */ s32 r_odd;
    /* 0x01D8 */ f32 r_oddmul;
    /* 0x01DC */ s32 rprog[2];
    /* 0x01E4 */ s32 rrate;
    /* 0x01E8 */ u8 dca[4][2];     /* disc colours (centre, rim) per elf */
    /* 0x01F0 */ u8 dcb[4][2];
    /* 0x01F8 */ u8 pad1f8[0x2A8 - 0x1F8];
    /* 0x02A8 */ s32 lap2a8[2][32];
    /* 0x03A8 */ s32 p3a8[2][32];
    /* 0x04A8 */ s32 rate4a8;
    /* 0x04AC */ s32 span4ac;
    /* 0x04B0 */ f32 f4b0;
    /* 0x04B4 */ f32 f4b4;
    /* 0x04B8 */ u8 c4b8[4];
    /* 0x04BC */ s32 k4bc;
    /* 0x04C0 */ Mtx mtx;
    /* 0x04F0 */ s32 mprog[2];     /* how far each elf's trail head has run along the beam */
    /* 0x04F8 */ s32 mrate[2];
    /* 0x0500 */ s32 a500;
    /* 0x0504 */ s32 r504;
    /* 0x0508 */ f32 g[4][16][33]; /* grid tables (fn_37_3094, fx_scrgrid_draw_r3) */
    /* 0x2608 */ s32 spin;
    /* 0x260C */ f32 gra;
    /* 0x2610 */ f32 grb;
    /* 0x2614 */ s32 grow[2];
    /* 0x261C */ s32 grate[2];
    /* 0x2624 */ u8 rgb[4];
    /* 0x2628 */ u8 alpha[17];
    /* 0x2639 */ u8 pad2639[0x263C - 0x2639];
    /* 0x263C */ s32 po[2][32];    /* orbit streams (fn_37_3F7C, fn_37_4348) */
    /* 0x273C */ s32 lapo[2][32];
    /* 0x283C */ s32 rate_o;
    /* 0x2840 */ s32 span_o;
    /* 0x2844 */ f32 k2454;
    /* 0x2848 */ f32 k2458;
    /* 0x284C */ u8 c245c[4];
    /* 0x2850 */ s32 flag;
    /* 0x2854 */ Mtx mtx8[8];      /* the model shells (fx_model8_mtx_r7) */
    /* 0x29D4 */ Vec posd[8];
    /* 0x2A34 */ Vec tb1[2][25];
    /* 0x2C8C */ Vec tb2[2][25];
    /* 0x2EE4 */ s32 pd[8];
    /* 0x2F04 */ s32 rate_d;
    /* 0x2F08 */ u8 cd[8];
    /* 0x2F10 */ s32 sph_prog;     /* the sphere burst (fx_sphere32_place_r3, fn_37_6294) */
    /* 0x2F14 */ s32 sph_rate;
    /* 0x2F18 */ s16 sph_done;
    /* 0x2F1A */ u8 pad2f1a[2];
    /* 0x2F1C */ s32 sph_left;
    /* 0x2F20 */ s32 seed;
    /* 0x2F24 */ f32 f2f24;
    /* 0x2F28 */ f32 f2f28;
    /* 0x2F2C */ f32 f2f2c;
    /* 0x2F30 */ f32 f2f30;
    /* 0x2F34 */ s16 h2f34[6];
    /* 0x2F40 */ u8 c2f40[8];
    /* 0x2F48 */ Vec trail[2][80]; /* sparks rising round each elf (fn_37_4BCC, fn_37_4E9C) */
    /* 0x36C8 */ s32 ptr[2][80];
    /* 0x3948 */ s16 laptr[2][80];
    /* 0x3A88 */ f32 flag_tr;
    /* 0x3A8C */ s32 k3a8c;
    /* 0x3A90 */ s32 rate_tr;
    /* 0x3A94 */ s32 k3a94;
    /* 0x3A98 */ s32 k3a98;
    /* 0x3A9C */ s32 spin_tr;
    /* 0x3AA0 */ f32 tr_r0;
    /* 0x3AA4 */ f32 tr_r1;
    /* 0x3AA8 */ f32 tr_r2;
    /* 0x3AAC */ f32 tr_s0;
    /* 0x3AB0 */ f32 tr_s1;
    /* 0x3AB4 */ f32 tr_s2;
    /* 0x3AB8 */ u8 ctr[4];
    /* 0x3ABC */ s32 k3abc;
    /* 0x3AC0 */ f32 f3ac0;
    /* 0x3AC4 */ f32 f3ac4;
    /* 0x3AC8 */ s16 htr[16];
    /* 0x3AE8 */ Vec pose[100];    /* sparks at the target point (fn_37_5944, fn_37_5C20) */
    /* 0x3F98 */ s32 pe[100];
    /* 0x4128 */ s16 lape[100];
    /* 0x41F0 */ f32 flag_e;
    /* 0x41F4 */ s32 k41f4;
    /* 0x41F8 */ s32 rate_e;
    /* 0x41FC */ s32 k41fc;
    /* 0x4200 */ s32 k4200;
    /* 0x4204 */ s32 spin_e;
    /* 0x4208 */ f32 e_r0;
    /* 0x420C */ f32 e_r1;
    /* 0x4210 */ f32 e_r2;
    /* 0x4214 */ f32 e_s0;
    /* 0x4218 */ f32 e_s1;
    /* 0x421C */ f32 e_s2;
    /* 0x4220 */ u8 ce[4];
    /* 0x4224 */ s32 k4224;
    /* 0x4228 */ f32 f4228;
    /* 0x422C */ f32 f422c;
    /* 0x4230 */ s16 he[16];
    /* 0x4250 */ s32 light_ph;
    /* 0x4254 */ s32 light_lv;
    /* 0x4258 */ s32 light_slot;
    /* 0x425C */ s32 light_flags;
    /* 0x4260 */ u8 lcol[4];
    /* 0x4264 */ Vec light_pos;
} Z171Work; /* size 0x4270 */

/* The step's scratch: the beam length and the trail head, then the parts' own areas. */
typedef struct Z171Scratch {
    /* 0x0000 */ f32 len;
    /* 0x0004 */ Vec head;
    /* 0x0010 */ u8 pad10[0x1A30 - 0x10];
    /* 0x1A30 */ f32 rad;          /* fx_rings2_pair_place_r1 */
    /* 0x1A34 */ f32 rx[2][17];
    /* 0x1ABC */ f32 rz[2][17];
    /* 0x1B44 */ Vec gpt;          /* fx_scrgrid_draw_r3 */
    /* 0x1B50 */ u8 pad1b50[0x1B64 - 0x1B50];
    /* 0x1B64 */ Vec trpts[80];
    /* 0x1F24 */ f32 trsize[80];
    /* 0x2064 */ u8 tralpha[80];
    /* 0x20B4 */ Vec epts[100];
    /* 0x2564 */ Vec epts2[100];
    /* 0x2A14 */ f32 esize[100];
    /* 0x2BA4 */ u8 ealpha[100];
    /* 0x2C08 */ Vec opts[32][9];
    /* 0x3988 */ f32 osize[32][9];
    /* 0x3E08 */ u8 oalpha[32];
    /* 0x3E28 */ Vec sph_org;      /* fx_sphere32_place_r3 */
    /* 0x3E34 */ Vec sph_pts[32];
    /* 0x3FB4 */ u8 pad3fb4[4];
    /* 0x3FB8 */ u8 sph_alpha;
    /* 0x3FB9 */ u8 pad3fb9[3];
    /* 0x3FBC */ f32 size_a;
    /* 0x3FC0 */ f32 size_b;
    /* 0x3FC4 */ u8 m8alpha[8][2]; /* fx_model8_mtx_r7 */
    /* 0x3FD4 */ u8 rest[0x3FD8 - 0x3FD4];
} Z171Scratch;

/* fx_beam_mtx written out (the inline helper inside a loop makes MWCC hoist the field addresses; docs/effect-notes.md). */
#define Z171_BEAM_MTX(ctl, m1, m2, m3, m4, rot)                                              \
    if ((ctl)->flags & 1) {                                                                  \
        PSMTXCopy((ctl)->base, m1);                                                          \
        if ((ctl)->flags & 2) {                                                              \
            math_mtx_scale_apply(m1, &(ctl)->scale);                                                  \
        }                                                                                    \
        math_mtx_translate_apply(m1, &(ctl)->pos);                                                        \
        PSMTXConcat((ctl)->view, m1, (ctl)->full);                                           \
        if ((ctl)->flags & 4) {                                                              \
            MTXRotRad(m2, 'z', 3.1415927f * (f32)(ctl)->rz / 32768.0f);                      \
            PSMTXConcat((ctl)->full, m2, (ctl)->full);                                       \
        }                                                                                    \
    } else {                                                                                 \
        PSMTXCopy((ctl)->view, m3);                                                          \
        rot.x = 3.1415927f * (f32)(ctl)->rx / 32768.0f;                                      \
        rot.y = 3.1415927f * (f32)(ctl)->ry / 32768.0f;                                      \
        rot.z = 3.1415927f * (f32)(ctl)->rz / 32768.0f;                                      \
        math_build_srt(m4, &(ctl)->scale, &rot, &(ctl)->pos);                                   \
        PSMTXConcat(m3, m4, (ctl)->full);                                                    \
    }                                                                                        \
    (ctl)->flags = 0

struct FxScrGridWork_fxscrgriddrawr3;
struct FxScrGridScratch_fxscrgriddrawr3;
struct FxModel8Work_fxmodel8mtxr7;
struct FxModel8Scratch_fxmodel8mtxr7;
struct FxModel8DrawWork_fxmodel8drawr3;
struct FxModel8Scratch_fxmodel8drawr3;
struct FxRings2PairWork_fxrings2pairplacer1;
struct FxRings2PairScratch_fxrings2pairplacer1;
struct FxSphere32Work_fxsphere32placer3;
struct FxSphere32Scratch_fxsphere32placer3;
static void fx_scrgrid_draw_r3(void* unused, struct FxScrGridWork_fxscrgriddrawr3* w, struct FxScrGridScratch_fxscrgriddrawr3* s);
static void fx_model8_mtx_r7(FxWaveCtl* ctl, struct FxModel8Work_fxmodel8mtxr7* w, struct FxModel8Scratch_fxmodel8mtxr7* s);
static void fx_model8_draw_r3(void* unused, struct FxModel8DrawWork_fxmodel8drawr3* w, struct FxModel8Scratch_fxmodel8drawr3* s);
static void fx_rings2_pair_place_r1(void* unused, struct FxRings2PairWork_fxrings2pairplacer1* w,
                                    struct FxRings2PairScratch_fxrings2pairplacer1* s);
static void fx_sphere32_place_r3(void* unused, struct FxSphere32Work_fxsphere32placer3* w,
                                 struct FxSphere32Scratch_fxsphere32placer3* s);
static void fn_37_3094(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s);
static void fn_37_3F7C(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s);
static void fn_37_4348(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s);
static void fn_37_4840(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s);
static void fn_37_4BCC(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s);
static void fn_37_4E9C(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s);
static void fn_37_5210(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s);
static void fn_37_5944(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s);
static void fn_37_5C20(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s);
static void fn_37_6294(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s);
static s32 fn_37_48(void* arg, s32 cmd);

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x8F0 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xA8C */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xCEC */

/* @text 0x1068 */
/*
 * Start state (scr80_init.inc with a second elf): the screen texture and six textures (5 when one of the six is
 * missing, else 0), the picture halves, the per-elf disc, strands and orbit streams, the grid and its alpha ramp,
 * the sphere, the two rings of 25 points, the finale timers, the 2 x 80 rising sparks, the 100 target sparks and the
 * light.
 */
static s32 fn_37_1068(Z171Ctl* ctl, s32 cmd, Z171Work* w)
{
    u32 u;
    s32 t;
    s32 i;
    s32 g;
    s32 j;
    s32 ret;
    f32 r;
    f32 zero;
    s32 ang;

    w->tex_scr = (GameTexBuf*)asset_get_image(4, 0, 0x3E);
    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 0x3F);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL && w->tex[5] != NULL) {
        ret = 0;
    } else {
        ret = 5;
    }
    w->w104 = 0;
    w->tick = 0;
    w->stage = 0;
    w->f110 = 4294967296.0f;
    w->k54 = 0x150;
    w->k58 = 0x800;
    w->k5c = 24.0f;
    w->k60 = 16.0f;
    w->cur = 0;
    w->tstage[0] = 0;
    w->tstage[1] = 0;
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
    w->pic_a = 0x80;
    w->pic_lv = 0x4000;
    w->fade_a = 0x80;
    w->fade_lv = 0;
    w->kb8 = 0;
    w->span4ac = 0x380;
    for (t = 0; t < 2; t++) {
        for (u = 0; u < 32; u++) {
            w->p3a8[t][u] = ((s32)(u * -((w->span4ac << 5) + 0x4000))) / 32;
            w->lap2a8[t][u] = 0;
        }
    }
    w->rate4a8 = 0x480;
    w->f4b0 = 10.0f;
    w->f4b4 = 3.5f;
    w->c4b8[0] = 0x80;
    w->c4b8[1] = 0x80;
    w->c4b8[2] = 0x80;
    w->c4b8[3] = 0x60;
    w->rprog[0] = 0;
    w->rprog[1] = 0;
    w->rrate = 0x200;
    w->rka = 2.0f;
    w->rkb = 2.0f;
    w->dca[0][0] = 0x90;
    w->dca[1][0] = 0x80;
    w->dca[2][0] = 0xA0;
    w->dca[3][0] = 0x70;
    w->dcb[0][0] = 0xA0;
    w->dcb[1][0] = 0;
    w->dcb[2][0] = 0xFF;
    w->dcb[3][0] = 0x80;
    w->dca[0][1] = 0x80;
    w->dca[1][1] = 0x80;
    w->dca[2][1] = 0xA0;
    w->dca[3][1] = 0x70;
    w->dcb[0][1] = 0;
    w->dcb[1][1] = 0x40;
    w->dcb[2][1] = 0xFF;
    w->dcb[3][1] = 0x80;
    w->r_odd = 0x800;
    w->r_oddmul = 1.05f;
    w->k4bc = 1;
    w->mprog[0] = 0;
    w->mprog[1] = 0;
    w->mrate[0] = 0x400;
    w->mrate[1] = 0x400;
    w->a500 = 0;
    w->r504 = 0x200;
    w->spin = 0x400;
    w->gra = 3.5f;
    w->grb = 3.5f;
    w->grow[0] = 0;
    w->grow[1] = 0;
    w->grate[0] = 0x400;
    w->grate[1] = 0x180;
    w->rgb[0] = 0x80;
    w->rgb[1] = 0x80;
    w->rgb[2] = 0x80;
    w->rgb[3] = 0x60;
    for (i = 0; i < 17; i++) {
        if (i < 8) {
            w->alpha[i] = w->rgb[3];
        } else {
            u8 a = w->rgb[3];

            w->alpha[i] = a - (s32)(a * (i - 8)) / 8;
        }
    }
    w->f2f24 = 80.0f;
    w->f2f28 = 2.0f;
    w->f2f2c = 8.0f;
    w->sph_prog = 0;
    w->sph_done = 0;
    w->sph_left = 0;
    w->f2f30 = w->f2f24;
    w->c2f40[0] = 0x40;
    w->c2f40[1] = 0x40;
    w->c2f40[2] = 0xFF;
    w->c2f40[3] = 0;
    w->c2f40[4] = 0;
    w->c2f40[5] = 0xFF;
    w->c2f40[7] = 0x80;
    w->c2f40[6] = w->c2f40[7];
    w->sph_rate = 0x800;
    w->seed = 0x285;
    w->h2f34[0] = 0x80;
    w->h2f34[1] = 0x80;
    w->h2f34[2] = 0;
    w->h2f34[3] = 0;
    w->h2f34[4] = 0x20;
    w->h2f34[5] = 0x20;
    w->span_o = 0x300;
    for (t = 0; t < 2; t++) {
        for (u = 0; u < 32; u++) {
            w->po[t][u] = ((s32)(u * -(w->span_o * 8 + 0x4000))) / 32;
            w->lapo[t][u] = 0;
        }
    }
    w->rate_o = 0x600;
    w->k2454 = 40.0f;
    zero = 0.0f;
    w->k2458 = 0.3f;
    w->c245c[0] = 0x40;
    w->c245c[1] = 0x60;
    w->c245c[2] = 0xFF;
    w->c245c[3] = 0x60;
    for (g = 0; g < 2; g++) {
        r = 64.0f + 20.0f * (f32)g;
        for (j = 0; j <= 24; j++) {
            ang = (j << 16) / 24;
            w->tb1[g][j].x = r * math_sin(ang);
            w->tb1[g][j].y = zero;
            w->tb1[g][j].z = r * math_sin(ang + 0x4000);
            if (g == 0) {
                w->tb2[g][j].x = 1.3f * (r * math_sin(ang));
                w->tb2[g][j].y = 0.0f;
                w->tb2[g][j].z = 1.3f * (r * math_sin(ang + 0x4000));
            } else {
                w->tb2[g][j].x = 0.7f * (r * math_sin(ang));
                w->tb2[g][j].y = 0.0f;
                w->tb2[g][j].z = 0.7f * (r * math_sin(ang + 0x4000));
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
    w->rate_d = 0x450;
    w->flag = 0;
    w->cd[0] = 0x80;
    w->cd[2] = 0x40;
    w->cd[4] = 0x20;
    w->cd[6] = 0;
    w->cd[1] = 0xFF;
    w->cd[3] = 0xA0;
    w->cd[5] = 0x80;
    w->cd[7] = 0xFF;
    for (t = 0; t < 2; t++) {
        for (u = 0; u < 80; u++) {
            w->ptr[t][u] = ((s32)(u * -0x4000)) / 80;
            w->laptr[t][u] = 0;
        }
    }
    w->flag_tr = 1.0f;
    w->k3a8c = 0;
    w->ctr[0] = 0x80;
    w->ctr[1] = 0x80;
    w->ctr[2] = 0x80;
    w->ctr[3] = 0x80;
    w->rate_tr = 0x287;
    w->k3a94 = 0;
    w->k3a98 = 0x152;
    w->spin_tr = 0x400;
    w->tr_r0 = 4.0f;
    w->tr_r1 = 12.0f;
    w->tr_r2 = 1.0f;
    w->tr_s0 = 2.0f;
    w->tr_s1 = 2.0f;
    w->tr_s2 = 1.0f;
    w->k3abc = 1;
    w->f3ac0 = 128.0f;
    w->f3ac4 = 64.0f;
    w->htr[0] = 0x20;
    w->htr[4] = 0x20;
    w->htr[8] = 0x20;
    w->htr[12] = 0x20;
    w->htr[1] = 0x60;
    w->htr[5] = 0x20;
    w->htr[9] = 0x20;
    w->htr[13] = 0x20;
    w->htr[2] = 0x40;
    w->htr[6] = 0;
    w->htr[10] = 0x20;
    w->htr[14] = 0x20;
    w->htr[3] = 0x60;
    w->htr[7] = 0;
    w->htr[11] = 0x20;
    w->htr[15] = 0x20;
    for (u = 0; u < 100; u++) {
        w->pe[u] = ((s32)(u * -0x4000)) / 100;
        w->lape[u] = 0;
    }
    w->flag_e = 0.0f;
    w->k41f4 = 0;
    w->ce[0] = 0x10;
    w->ce[1] = 0x20;
    w->ce[2] = 0x80;
    w->ce[3] = 0x40;
    w->rate_e = 0x427;
    w->k41fc = 0;
    w->k4200 = 0x152;
    w->spin_e = 0;
    w->e_r0 = 8.0f;
    w->e_r1 = 48.0f;
    w->e_r2 = 1.0f;
    w->e_s0 = 8.0f;
    w->e_s1 = 24.0f;
    w->e_s2 = 4.0f;
    w->k4224 = 1;
    w->f4228 = 128.0f;
    w->f422c = 64.0f;
    w->he[0] = 0x20;
    w->he[4] = 0x20;
    w->he[8] = 0x20;
    w->he[12] = 0x20;
    w->he[1] = 0x60;
    w->he[5] = 0x20;
    w->he[9] = 0x20;
    w->he[13] = 0x20;
    w->he[2] = 0x40;
    w->he[6] = 0;
    w->he[10] = 0x20;
    w->he[14] = 0x20;
    w->he[3] = 0x60;
    w->he[7] = 0;
    w->he[11] = 0x20;
    w->he[15] = 0x20;
    w->light_ph = 0;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lcol[0] = 0;
    w->lcol[1] = 0x20;
    w->lcol[2] = 0xFF;
    return ret;
}

/* @text 0x1DD8 */
/*
 * The two pictures (fx_bgd_portrait_draw's pattern): each elf is drawn once with its own camera into a scissored
 * half of the screen (0x36A the left half, 0x36B the right), lit by a white point light at the eye, posed at frame 0
 * of animation set 3 (0x36A) or 4 (0x36B); then the screen is copied into texture slot 3 (kept in `cap`) and
 * cleared.
 */
static void fn_37_1DD8(Z171Ctl* ctl, s32 cmd, Z171Work* w)
{
    ModelXform xf = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } };
    static const Vec eye_a = { -1.9f, 21.0f, 4.2f };
    static const Vec int_a = { 10.6f, 22.4f, -9.7f };
    static const Scissor sc_a = { 0, 0x140, 0, 0x1E0 };
    static const HSD_RectS16 vp_a = { 0, 0x280, 0, 0x1E0 };
    static const Vec eye_b = { 1.8f, 20.2f, 7.1f };
    static const Vec int_b = { -4.9f, 19.9f, -4.1f };
    static const Scissor sc_b = { 0x140, 0x280, 0, 0x1E0 };
    static const HSD_RectS16 vp_b = { 0, 0x280, 0, 0x1E0 };
    static const GXColor c_white = { 0xFF, 0xFF, 0xFF, 0xFF };
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    ModelAnim anim;
    Vec interest;
    Vec eye;
    HSD_LightPointDesc desc;
    Scissor sc;
    HSD_RectS16 vp;
    GXColor col;
    s32 i;
    f32 frame;
    s32 set;

#ifdef TARGET_PC
    /* The original reads these uninitialised when a slot holds neither elf. */
    eye = eye_a;
    interest = int_a;
    sc = sc_a;
    vp = vp_a;
    set = 3;
    frame = 0.0f;
#endif
    for (i = 0; i < 2; i++) {
        if (w->id[i] == 0x36A) {
            eye = eye_a;
            interest = int_a;
            sc = sc_a;
            vp = vp_a;
            set = 3;
            frame = 0.0f;
        } else if (w->id[i] == 0x36B) {
            eye = eye_b;
            interest = int_b;
            sc = sc_b;
            vp = vp_b;
            set = 4;
            frame = 0.0f;
        }
        if (cam_push(&eye, &interest, &sc, &vp) != 0) {
            light_end(-1);
            col = c_white;
            desc = desc_tpl;
            light_set_point(3, 4, &col, &eye, &desc);
            light_begin(3);
            model_anim_init(&anim);
            anim.set[0] = set;
            anim.chan[0].frame = frame;
            w->cap = (GameTexBuf*)model_capture(w->slot[i], &anim, &xf, -1, NULL, NULL, NULL, NULL, 0);
            if (w->cap != NULL) {
                fn_8009784C();
            }
            cam_pop();
        }
    }
    w->cap = (GameTexBuf*)fx_tex_slot_get(3);
    efb_tex_capture(w->cap, 0, 1);
    gfx_cmd_color_update(1);
    gfx_cmd_alpha_update(1);
    gfx_set_z_mode(3);
    gfx_fill_backdrop();
    gfx_set_z_mode(-1);
    gfx_cmd_alpha_update(-1);
    gfx_cmd_color_update(-1);
}

/* @text 0x2068 */
/*
 * One frame of the beams. The sort depth is the nearer of the source's and the destination's; from stage 4 the parts
 * are drawn between two gfx_queue_tex_capture calls of slot 3. For each elf (cur = 0, 1) the beam from the middle of its two
 * attachment points to the destination is aimed with its head at mprog / 16384 of the way, and the parts are placed
 * and drawn (the picture halves, grid, model shells, sphere and target sparks only for the first elf; nothing is
 * drawn from stage 0xFFFF on). The light sits at the destination. Then: while the stage is 0 both halves slide in
 * (stage 1 when the second is in); stages 1-3 raise and lower the grey fade and hide the pictures; the sparks, sphere,
 * discs, grid growth, orbit streams, trail heads and the finale advance as in fx_scr80_step. (The final test
 * `done == 2` can never be true, as in the scr80 family.)
 */
static void fn_37_2068(Z171Ctl* ctl, s32 unused, Z171Work* w)
{
    Z171Scratch sc;
    FxPrim1 dead;
    f32 za;
    f32 zb;
    Vec a;
    Vec b;
    Vec rot;
    Mtx m2;
    Mtx m1;
    Mtx m3;
    Mtx m4;
    GfxOT* ot;
    s32 i;
    s32 k;
    s32 fin;
    s32 done;
    s32 ts;
    s32 span;

    ot = gfx_get_ot();
    done = 0;
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    math_world_to_view(&ctl->src, ctl->view, &dead.pos, &za);
    math_world_to_view(&ctl->dst, ctl->view, &dead.pos, &zb);
    if (za < zb) {
        w->depth = za;
    } else {
        w->depth = 0.0f;
    }
    if (w->stage >= 4) {
        gfx_queue_tex_capture(3, ot, -1);
    }
    w->ldst = ctl->dst;
    for (k = 0; k < 2; k++) {
        w->cur = k;
        w->lsrc = w->mid[k];
        PSVECSubtract(&w->ldst, &w->lsrc, &w->ldir);
        sc.len = PSVECMag(&w->ldir);
        a = w->lsrc;
        b = w->ldst;
        fx_beam_aim((FxWaveCtl*)ctl, &a, &b);
        sc.head.x = w->lsrc.x + w->ldir.x * (f32)w->mprog[k] / 16384.0f;
        sc.head.y = w->lsrc.y + w->ldir.y * (f32)w->mprog[k] / 16384.0f;
        sc.head.z = w->lsrc.z + w->ldir.z * (f32)w->mprog[k] / 16384.0f;
        ctl->pos = sc.head;
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        Z171_BEAM_MTX(ctl, m1, m2, m3, m4, rot);
        PSMTXCopy(ctl->full, w->mtx);
        if (k == 0) {
            fn_37_5210(ctl, w, &sc);
        }
        fn_37_4BCC(ctl, w, &sc);
        fx_rings2_pair_place_r1(ctl, (struct FxRings2PairWork_fxrings2pairplacer1*)w, (struct FxRings2PairScratch_fxrings2pairplacer1*)&sc);
        fn_37_3F7C(ctl, w, &sc);
        if (k == 0) {
            fn_37_3094(ctl, w, &sc);
            fn_37_5944(ctl, w, &sc);
            fx_sphere32_place_r3(ctl, (struct FxSphere32Work_fxsphere32placer3*)w, (struct FxSphere32Scratch_fxsphere32placer3*)&sc);
            fx_model8_mtx_r7((FxWaveCtl*)ctl, (struct FxModel8Work_fxmodel8mtxr7*)w, (struct FxModel8Scratch_fxmodel8mtxr7*)&sc);
        }
        if (w->stage < 0xFFFF) {
            if (k == 0) {
                fn_37_5C20(ctl, w, &sc);
                fx_model8_draw_r3(ctl, (struct FxModel8DrawWork_fxmodel8drawr3*)w, (struct FxModel8Scratch_fxmodel8drawr3*)&sc);
                fn_37_6294(ctl, w, &sc);
            }
            fn_37_4840(ctl, w, &sc);
            fx_scrgrid_draw_r3(ctl, (struct FxScrGridWork_fxscrgriddrawr3*)w, (struct FxScrGridScratch_fxscrgriddrawr3*)&sc);
            fn_37_4348(ctl, w, &sc);
            fn_37_4E9C(ctl, w, &sc);
        }
    }
    if (w->stage >= 4) {
        gfx_queue_tex_capture(3, ot, (u32)(4.0f * w->depth));
    }
    if (w->stage > 0 && w->stage < 0x10000) {
        HSD_LightPointDesc desc = { 0.99f, 3.5f, 2 };
        GXColor col;

        w->light_pos = w->ldst;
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
    for (i = 0; i < 2; i++) {
        if (w->stage == 0) {
            w->slide[i] -= 0x500;
            if (w->slide[i] <= 0) {
                w->slide[i] = 0;
                if (i != 0) {
                    w->stage = 1;
                }
            }
        }
    }
    if (w->stage == 1) {
        w->fade_lv += 0x800;
        if (w->fade_lv >= 0x4000) {
            w->fade_lv = 0x4000;
            w->stage++;
        }
    } else if (w->stage == 2) {
        w->fade_lv -= 0x800;
        if (w->fade_lv < 0) {
            w->fade_lv = 0;
            w->stage++;
        }
    } else if (w->stage == 3) {
        w->pic_lv -= 0x600;
        if (w->pic_lv < 0) {
            w->pic_lv = 0;
            w->stage++;
        }
    } else if (w->stage == 0xFFFE) {
        w->fade_lv += 0x400;
        if (w->fade_lv >= 0x4000) {
            w->fade_lv = 0x4000;
        }
    } else if (0xFFFF <= w->stage) {
        w->fade_lv -= 0x400;
        if (w->fade_lv < 0) {
            w->fade_lv = 0;
        }
    }
    if (w->stage >= 4) {
        for (k = 0; k < 2; k++) {
            for (i = 0; i < 40; i++) {
                w->ptr[k][i * 2] += w->rate_tr;
                if (w->ptr[k][i * 2] >= 0x4000) {
                    if (w->tstage[k] < 4) {
                        w->ptr[k][i * 2] -= 0x4000;
                        w->trail[k][i * 2] = w->mid[k];
                    } else {
                        w->ptr[k][i * 2] = 0x4000;
                    }
                }
                w->ptr[k][i * 2 + 1] += w->rate_tr;
                if (w->ptr[k][i * 2 + 1] >= 0x4000) {
                    if (w->tstage[k] < 4) {
                        w->ptr[k][i * 2 + 1] -= 0x4000;
                        w->trail[k][i * 2 + 1] = w->mid[k];
                    } else {
                        w->ptr[k][i * 2 + 1] = 0x4000;
                    }
                }
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage < 0xFFFF) {
            w->sph_left += 0x1000;
            if (w->sph_left >= 0x4000) {
                w->sph_left = 0x4000;
            }
            w->sph_prog += w->sph_rate;
            if (w->sph_prog > 0x4000) {
                w->sph_prog = 0x4000;
                w->sph_done = 1;
            }
        } else {
            w->sph_prog = 0x4000;
            w->sph_left -= 0x500;
            if (w->sph_left < 0) {
                w->sph_left = 0;
            }
        }
    }
    if (w->stage >= 5) {
        for (i = 0; i < 50; i++) {
            w->pe[i * 2] += w->rate_e;
            if (w->pe[i * 2] >= 0x4000) {
                if (w->stage < 0xFFFE) {
                    w->pe[i * 2] -= 0x4000;
                    w->pose[i * 2] = w->ldst;
                } else {
                    w->pe[i * 2] = 0x4000;
                }
            }
            w->pe[i * 2 + 1] += w->rate_e;
            if (w->pe[i * 2 + 1] >= 0x4000) {
                if (w->stage < 0xFFFE) {
                    w->pe[i * 2 + 1] -= 0x4000;
                    w->pose[i * 2 + 1] = w->ldst;
                } else {
                    w->pe[i * 2 + 1] = 0x4000;
                }
            }
        }
    }
    for (k = 0; k < 2; k++) {
        ts = w->tstage[k];
        if (ts >= 1) {
            if (ts < 5) {
                w->rprog[k] += w->rrate;
                if (w->rprog[k] >= 0x4000) {
                    w->rprog[k] = 0x4000;
                }
            } else if (ts < 0xFFFE) {
                w->rprog[k] += w->rrate;
                if (0x8000 <= w->rprog[k]) {
                    w->rprog[k] = 0x8000;
                }
            } else if (0xFFFE <= ts) {
                w->rprog[k] -= 0x600;
                if (w->rprog[k] < 0) {
                    w->rprog[k] = 0;
                }
            }
        }
    }
    for (k = 0; k < 2; k++) {
        if (w->tstage[k] >= 1) {
            if (w->tstage[k] < 0xFFFE) {
                w->a500 += w->r504;
                if (w->a500 >= 0x4000) {
                    w->a500 = 0x4000;
                }
            } else {
                w->a500 -= 0x600;
                if (w->a500 < 0) {
                    w->a500 = 0;
                }
            }
            ts = w->tstage[k];
            if (ts < 5) {
                w->grow[k] += w->grate[k];
                if (w->grow[k] >= 0x4000) {
                    w->grow[k] = 0x4000;
                }
            } else if (ts < 0xFFFE) {
                w->grow[k] += w->grate[k];
                if (w->grow[k] >= 0x4000) {
                    w->grow[k] = 0x4000;
                }
            } else if (0xFFFE <= ts) {
                w->grow[k] -= 0x600;
                if (w->grow[k] < 0) {
                    w->grow[k] = 0;
                }
            }
        }
    }
    for (k = 0; k < 2; k++) {
        span = w->span_o * 8 + 0x4000;
        for (i = 0; i < 16; i++) {
            if (w->tstage[k] != 0) {
                w->po[k][i * 2] += w->rate_o;
                if (span < w->po[k][i * 2]) {
                    if (w->tstage[k] < 0xFFFE) {
                        w->po[k][i * 2] -= span;
                        w->lapo[k][i * 2] += 1;
                    } else {
                        w->po[k][i * 2] = span;
                    }
                }
            }
            if (w->tstage[k] != 0) {
                w->po[k][i * 2 + 1] += w->rate_o;
                if (span < w->po[k][i * 2 + 1]) {
                    if (w->tstage[k] < 0xFFFE) {
                        w->po[k][i * 2 + 1] -= span;
                        w->lapo[k][i * 2 + 1] += 1;
                    } else {
                        w->po[k][i * 2 + 1] = span;
                    }
                }
            }
        }
    }
    if (w->tstage[0] >= 4) {
        w->mprog[0] += w->mrate[0];
        if (w->mprog[0] >= 0x4000) {
            w->mprog[0] = 0x4000;
        }
    }
    if (w->tstage[1] >= 4) {
        w->mprog[1] += w->mrate[1];
        if (w->mprog[1] >= 0x4000) {
            w->mprog[1] = 0x4000;
        }
    }
    fin = 0;
    if (w->stage >= 5) {
        if (w->stage <= 0xFFFE) {
            ctl->running = 1;
        }
        for (i = 0; i < 4; i++) {
            w->pd[i * 2] += w->rate_d;
            if (w->pd[i * 2] >= 0x4000) {
                if (w->stage < 0xFFFE) {
                    w->pd[i * 2] -= 0x4000;
                    w->posd[i * 2] = ctl->p2;
                } else {
                    fin++;
                    w->pd[i * 2] = 0x4000;
                }
            }
            w->pd[i * 2 + 1] += w->rate_d;
            if (w->pd[i * 2 + 1] >= 0x4000) {
                if (w->stage < 0xFFFE) {
                    w->pd[i * 2 + 1] -= 0x4000;
                    w->posd[i * 2 + 1] = ctl->p2;
                } else {
                    fin++;
                    w->pd[i * 2 + 1] = 0x4000;
                }
            }
        }
        if (fin == 8) {
            done = 1;
        }
    }
    w->tick++;
    if (done == 2) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}

/* @text 0x3094 */
/*
 * Fills the grid tables (fx_mb_place_r2's pattern) for the current elf: 16 layers of two circles of 33 points, the
 * radii gra / grb times grow[cur] / 16384 (1.05 times that on odd frames) times (j + 1) / 16, the second circle
 * wobbling with the layer; the 17 alphas from the grid alpha scaled by a500. Clears the grid point of the scratch.
 */
static void fn_37_3094(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s)
{
    f32 r0;
    f32 r1;
    f32 ra;
    f32 rb;
    s32 k;
    s32 ph;
    s32 ang;
    s32 j;
    s32 i;
    s32 ang2;
    u8 c;
    s32 tmpph;

    tmpph = w->spin * w->tick;
    r0 = (w->gra * (f32)w->grow[w->cur]) / 16384.0f;
    r1 = (w->grb * (f32)w->grow[w->cur]) / 16384.0f;
    if (w->tick % 2 != 0) {
        r0 *= 1.05f;
        r1 *= 1.05f;
    }
    for (k = 0; k < 17; k++) {
        if (k < 8) {
            w->alpha[k] = (w->rgb[3] * w->a500) / 16384;
        } else {
            c = w->rgb[3];
            w->alpha[k] = (w->a500 * (c - (c * (k - 8)) / 8)) / 16384;
        }
    }
    for (j = 0; j < 16; j++) {
        ra = (r0 * (f32)(j + 1)) / 16.0f;
        rb = (r1 * (f32)(j + 1)) / 16.0f;
        ph = tmpph + j * 0x2453;
        for (i = 0; i <= 32; i++) {
            ang = (i << 16) / 32;
            ang2 = (s32)((f32)ang + 16384.0f * math_sin(ph));
            w->g[0][j][i] = ra * math_sin(ang + 0x4000);
            w->g[1][j][i] = ra * math_sin(ang);
            w->g[2][j][i] = rb * math_sin(ang2 + 0x4000);
            w->g[3][j][i] = rb * math_sin(ang2);
        }
    }
    s->gpt.x = 0.0f;
    s->gpt.y = 0.0f;
    s->gpt.z = 0.0f;
}

#include "effect/lib/scr/fx_scrgrid_draw_r3.inc" /* @text 0x333C */
#include "effect/lib/orb/fx_model8_mtx_r7.inc" /* @text 0x38E4 */
#include "effect/lib/orb/fx_model8_draw_r3.inc" /* @text 0x3C0C */

/* @text 0x3F7C */
/*
 * The current elf's 32 orbit streams of 9 points (fx_orbit64_place_r1 at these offsets): the shell scale is
 * k2454 * grow[cur] / 16384, centred on the trail head; the alpha fades over the last 4096 of progress.
 */
static void fn_37_3F7C(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s)
{
    s32 cur = w->cur;
    s32 i;
    s32 k;
    s32 t24;
    s32 t28;
    s32 t22;
    f32 k2cc = (w->k2454 * (f32)w->grow[cur]) / 16384.0f;
    Vec pt;
    s32 b2;
    s32 n;
    Vec cam;
    s32 ang;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 b1;
    s32 t27;
    s32 q;
    s32 v4;
    s32 t23;
    f32 f;
    f32 g;
    s32 a;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 32; i++) {
        n = w->lapo[cur][i];
        q = w->po[cur][i];
        t24 = i * 0x5863 + n * 0x7863;
        t23 = i * 0x2356 + n * 0x7956;
        t22 = i * 0x5423 + n * 0x7623;
        t28 = t24 % 0x10000;
        t27 = t24 + t23 % 0x3000;
        for (k = 0; k <= 8; k++) {
            if (q <= 0) {
                q = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            f = (k2cc * (f32)q) / 16384.0f;
            b1 = t22 + q * 6;
            v1 = (s32)(1792.0f * math_sin(b1));
            b2 = t22 + (q << 5);
            v2 = (s32)(336.0f * math_sin(b2));
            v3 = (s32)(1536.0f * math_sin(b1 + 0x4000));
            v4 = (s32)(336.0f * math_sin(b2 + 0x4000));
            if (i % 2 != 0) {
                v1 = -v1;
                v2 = -v2;
                v3 = -v3;
                v4 = -v4;
            }
            if (t28 <= 0x1000) {
                ang = t27;
            } else if (t28 > 0x7000 && t28 < 0x9000) {
                ang = t27;
            } else {
                ang = t24;
            }
            a = ang + (v1 + v2);
            g = f * math_sin(a + 0x4000);
            f = f * math_sin(a);
            a = t23 + (v3 + v4);
            pt.x = f * math_sin(a);
            pt.y = g;
            pt.z = f * math_sin(a + 0x4000);
            PSVECAdd(&s->head, &pt, &s->opts[i][k]);
            s->osize[i][k] = 4.0f;
            q -= w->span_o;
        }
        if (w->po[cur][i] < 0x3000) {
            s->oalpha[i] = w->c245c[3];
        } else {
            s->oalpha[i] = (w->c245c[3] * (0x4000 - w->po[cur][i])) / 4096;
        }
    }
}

/* @text 0x4348 */
/* fx_scr80_orbit_draw at these offsets: 32 streams of 8 segments (fn_37_3F7C), every strip sorted with key 0. */
static void fn_37_4348(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s)
{
    FxQuad1C q;
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 zr[2];
    Vec pe[2]; /* view-space ends of the segment */
    Vec a;
    Vec b;
    f32 wd;
    f32 u0;
    f32 u1;
    Vec* vp; /* out-parameter of the projections */
    f32* zp; /* depth out of the second projection */
    GfxOT* ot;
    s32 i;
    s32 k;
    s16 v;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    wd = w->k2458;
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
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
        wd = 0.3f * w->k2458;
    }
    for (i = 0; i < 32; i++) {
        cr = w->c245c[0];
        cg = w->c245c[1];
        cb = w->c245c[2];
        ca = s->oalpha[i];
        q.color.r = cr;
        q.color.g = cg;
        q.color.b = cb;
        q.color.a = ca;
        for (k = 0; k < 8; k++) {
            vp = &dead.pos;
            zp = &zr[1];
            q.v[0].uv.u = 0.0f;
            v = k * 0x20;
            u0 = (f32)v / 128.0f;
            u1 = (f32)(v + 0x20) / 128.0f;
            q.v[0].uv.v = u0;
            q.v[1].uv.u = 1.0f;
            q.v[1].uv.v = u0;
            q.v[2].uv.u = 1.0f;
            q.v[2].uv.v = u1;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = u1;
            math_world_to_view(&s->opts[i][k], ctl->view, vp, &zr[0]);
            pe[0] = *vp;
            math_world_to_view(&s->opts[i][k + 1], ctl->view, vp, zp);
            pe[1] = *vp;
            b = pe[1];
            a = pe[0];
            fx_strip_quad(out, a, b, zr, wd, wd);
            q.v[0].pos = out[0];
            q.v[1].pos = out[1];
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            gfx_submit(&q.hdr, ot, 0);
        }
    }
}

#include "effect/lib/ring/fx_rings2_pair_place_r1.inc" /* @text 0x46E4 */

/* @text 0x4840 */
/* fx_disc_draw_r1 at these offsets: the disc round rorg in the current elf's colours (dca, dcb). */
static void fn_37_4840(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s)
{
    s32 cur = w->cur;
    FxQuadCP q;
    FxPrim1 p2;
    f32 depth;
    s32 k;
    s32 m;
    GfxOT* ot;

    ot = gfx_get_ot();
    p2.hdr.flags = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.count_m1 = 0;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    prim_set_mtx(&p2.hdr, 1);
    q.hdr.flags = 0x86;
    q.hdr.tag = 0x58;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9Bull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    math_world_to_view(&w->rorg, ctl->view, &p2.pos, &depth);
    for (k = 0; k < 2; k++) {
        if (k == 0) {
            q.v[0].color.r = w->dca[0][cur];
            q.v[0].color.g = w->dca[1][cur];
            q.v[0].color.b = w->dca[2][cur];
            q.v[0].color.a = w->dca[3][cur];
            q.v[1].color.r = w->dcb[0][cur];
            q.v[1].color.g = w->dcb[1][cur];
            q.v[1].color.b = w->dcb[2][cur];
            q.v[1].color.a = w->dcb[3][cur];
            q.v[2].color.r = w->dcb[0][cur];
            q.v[2].color.g = w->dcb[1][cur];
            q.v[2].color.b = w->dcb[2][cur];
            q.v[2].color.a = w->dcb[3][cur];
            q.v[3].color.r = w->dcb[0][cur];
            q.v[3].color.g = w->dcb[1][cur];
            q.v[3].color.b = w->dcb[2][cur];
            q.v[3].color.a = w->dcb[3][cur];
            for (m = 0; m < 16; m += 2) {
                q.v[0].pos = p2.pos;
                q.v[1].pos = p2.pos;
                q.v[2].pos = p2.pos;
                q.v[3].pos = p2.pos;
                q.v[1].pos.x = q.v[1].pos.x + s->rx[0][m];
                q.v[1].pos.y = q.v[1].pos.y + s->rz[0][m];
                q.v[2].pos.x = q.v[2].pos.x + s->rx[0][m + 1];
                q.v[2].pos.y = q.v[2].pos.y + s->rz[0][m + 1];
                q.v[3].pos.x = q.v[3].pos.x + s->rx[0][m + 2];
                q.v[3].pos.y = q.v[3].pos.y + s->rz[0][m + 2];
                gfx_submit(&q.hdr, ot, 0);
            }
        } else {
            q.v[0].color.r = w->dcb[0][cur];
            q.v[0].color.g = w->dcb[1][cur];
            q.v[0].color.b = w->dcb[2][cur];
            q.v[0].color.a = w->dcb[3][cur];
            q.v[1].color.r = w->dcb[0][cur];
            q.v[1].color.g = w->dcb[1][cur];
            q.v[1].color.b = w->dcb[2][cur];
            q.v[1].color.a = w->dcb[3][cur];
            q.v[2].color.r = w->dcb[0][cur];
            q.v[2].color.g = w->dcb[1][cur];
            q.v[2].color.b = w->dcb[2][cur];
            q.v[2].color.a = 0;
            q.v[3].color.r = w->dcb[0][cur];
            q.v[3].color.g = w->dcb[1][cur];
            q.v[3].color.b = w->dcb[2][cur];
            q.v[3].color.a = 0;
            for (m = 0; m < 16; m++) {
                q.v[0].pos = p2.pos;
                q.v[1].pos = p2.pos;
                q.v[2].pos = p2.pos;
                q.v[3].pos = p2.pos;
                q.v[0].pos.x = q.v[0].pos.x + s->rx[0][m];
                q.v[0].pos.y = q.v[0].pos.y + s->rz[0][m];
                q.v[1].pos.x = q.v[1].pos.x + s->rx[0][m + 1];
                q.v[1].pos.y = q.v[1].pos.y + s->rz[0][m + 1];
                q.v[2].pos.x = q.v[2].pos.x + s->rx[1][m + 1];
                q.v[2].pos.y = q.v[2].pos.y + s->rz[1][m + 1];
                q.v[3].pos.x = q.v[3].pos.x + s->rx[1][m];
                q.v[3].pos.y = q.v[3].pos.y + s->rz[1][m];
                gfx_submit(&q.hdr, ot, 0);
            }
        }
    }
}

/* @text 0x4BCC */
/*
 * The 80 sparks rising round the current elf (fx_scr80_swarm_place's pattern): a spark whose progress is used up
 * restarts at the elf's middle; radius tr_r0 + tr_r1 * sin(progress) (times tr_r2 after its first lap), size and
 * alpha as in the swarm (1.5 times the size and half the alpha on odd frames while flag_tr is set).
 */
static void fn_37_4BCC(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s)
{
    s32 cur = w->cur;
    f32 zero = 0.0f;
    s32 i;
    s32 p;
    s32 a1;
    s32 a2;
    s32 a3;
    f32 r;
    f32 y;
    f32 x;
    f32 f1;
    f32 f2;

    a1 = 0x5863;
    a2 = 0x2356;
    a3 = 0x5423;
    for (i = 0; i < 80; i++) {
        p = w->ptr[cur][i];
        if (p > 0x4000) {
            p = 0x4000;
        } else if (p <= 0) {
            p = 0;
            w->trail[cur][i] = w->mid[cur];
        }
        if (w->laptr[cur][i] != 0) {
            f1 = w->tr_r1 * w->tr_r2 * math_sin(p);
            r = w->tr_r0 + f1;
        } else {
            f1 = w->tr_r1 * math_sin(p);
            r = w->tr_r0 + f1;
        }
        y = r * math_sin(a1 + 0x4000);
        x = r * math_sin(a1);
        if (w->laptr[cur][i] != 0) {
            f2 = w->tr_s2 * math_sin(a3);
            f2 = 2.0f * w->tr_s1 + f2;
            f1 = math_sin(p);
            f1 = f1 * f2;
            s->trsize[i] = w->tr_s0 + f1;
        } else {
            f2 = w->tr_s2 * math_sin(a3);
            f2 = w->tr_s1 + f2;
            f1 = math_sin(p);
            f1 = f1 * f2;
            s->trsize[i] = w->tr_s0 + f1;
        }
        s->trpts[i].x = x * math_sin(a2);
        s->trpts[i].y = y;
        s->trpts[i].z = x * math_sin(a2 + 0x4000);
        PSVECAdd(&w->trail[cur][i], &s->trpts[i], &s->trpts[i]);
        if (p < 0x2000) {
            s->tralpha[i] = w->ctr[3];
        } else {
            s->tralpha[i] = (w->ctr[3] * (0x4000 - p)) / 8192;
        }
        if (w->flag_tr != zero) {
            if (w->tick % 2 != 0) {
                s->trsize[i] *= 1.5f;
                s->tralpha[i] *= 0.5f;
            }
        }
        a3 += 0x5853;
        a1 += 0x2358;
        a2 += 0x5358;
    }
}

/* @text 0x4E9C */
/*
 * Draws the current elf's 80 rising sparks (fx_sparks64_draw_z267's pattern) in the view: turning squares, white on
 * odd sparks, yellow (first elf) or cyan (second elf) on even ones; sort depth 4 * (depth - size).
 */
static void fn_37_4E9C(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s)
{
    GfxOT* ot;
    FxQuad1C q;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec c;
    f32 zr;
    s32 cur;
    s32 i;
    s32 t;
    s32 base;
    f32 sn;
    f32 cs;
    f32 sz;

    ot = gfx_get_ot();
    cur = w->cur;
    base = w->spin_tr * w->tick;
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[5], 0);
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
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    for (i = 0; i < 80; i++) {
        if (w->ptr[cur][i] > 0 && w->ptr[cur][i] < 0x4000) {
            t = (i * 0x1850 + (i % 3) * 0x850) + base;
            if (cur == 0) {
                if (i % 2 != 0) {
                    cr = 0x80;
                    cg = 0x80;
                    cb = 0x80;
                } else {
                    cr = 0x80;
                    cg = 0x80;
                    cb = 0;
                }
            } else {
                if (i % 2 != 0) {
                    cr = 0x80;
                    cg = 0x80;
                    cb = 0x80;
                } else {
                    cr = 0;
                    cg = 0x80;
                    cb = 0x80;
                }
            }
            ca = s->tralpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->trpts[i], ctl->view, &dead.pos, &zr);
            c = dead.pos;
            sz = s->trsize[i];
            sn = sz * math_sin(t - 0x2000);
            cs = sz * math_sin(t + 0x2000);
            q.v[0].pos = c;
            q.v[1].pos = c;
            q.v[2].pos = c;
            q.v[3].pos = c;
            q.v[0].pos.x += sn;
            q.v[0].pos.y += cs;
            q.v[1].pos.x -= cs;
            q.v[1].pos.y += sn;
            q.v[2].pos.x -= sn;
            q.v[2].pos.y -= cs;
            q.v[3].pos.x += cs;
            q.v[3].pos.y -= sn;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * (zr - s->trsize[i])));
        }
    }
}

#include "effect/lib/scr80/fx_scr80_strands_dead.inc"
/* @text 0x5210 */
/*
 * The picture halves over a grey fade, in screen units at depth -633: while fade_lv is set, a full-screen grey quad
 * (alpha fade_a * fade_lv / 16384); while pic_lv is set, the left and right halves of texture 1 (the picture of the
 * elves) slid down / up by 480 * slide / 16384, then the same corners again with the screen texture tinted blue to
 * cyan (left) or purple (right). The corners are kept in `quad`.
 */
static void fn_37_5210(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s)
{
    Vec org = { 0.0f, 0.0f, 0.0f };
    GfxOT* ot;
    FxPrim1 dead;
    FxQuadT qa;
    FxQuadT qb;
    FxQuadCP fade;
    Vec c[4];
    f32 depth;
    s32 k;
    s32 al;
    u8 pa;
    f32 x0;
    f32 dy;
    f32 l;
    f32 tp;
    f32 bt;
    f32 z;
    u8 r0;
    u8 g0;
    u8 r1;
    u8 g1;
    f32 hw = 320.0f;
    f32 hh = 240.0f;

    ot = gfx_get_ot();
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    qa.q.hdr.flags = 0x886;
    qa.q.hdr.count_m1 = 3;
    qa.q.hdr.tag = 0x78;
    qa.q.hdr.tex_layers = 0;
    qa.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    qa.q.hdr.next = NULL;
    prim_set_mtx(&qa.q.hdr, 1);
    qb.q.hdr.flags = 0x886;
    qb.q.hdr.count_m1 = 3;
    qb.q.hdr.tag = 0x78;
    qb.q.hdr.tex_layers = 0;
    qb.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    qb.q.hdr.next = NULL;
    prim_set_mtx(&qb.q.hdr, 1);
    fade.hdr.flags = 0x86;
    fade.hdr.tag = 0x58;
    fade.hdr.count_m1 = 3;
    fade.hdr.tex_layers = 0;
    fade.hdr.vtx_prog = 0x9B9B9B9Bull;
    fade.hdr.next = NULL;
    prim_set_mtx(&fade.hdr, 1);
    fx_quad_texture(&qa.q, w->tex[1], 8, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    fx_quad_texture(&qb.q, w->tex_scr, 0, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&qa.q.hdr, 0x40000);
    prim_set_flag_bits(&qb.q.hdr, 0x40000);
    prim_set_flag_bits(&fade.hdr, 0x40000);
    prim_set_blend_mode(&fade.hdr, 1);
    math_world_to_view(&org, ctl->view, &dead.pos, &depth);
    if (w->fade_lv != 0) {
        al = (w->fade_a * w->fade_lv) / 16384;
        c[0].x = -hw;
        c[0].y = hh;
        c[0].z = -633.0f;
        c[1].x = hw;
        c[1].y = hh;
        c[1].z = -633.0f;
        c[2].x = hw;
        c[2].y = -hh;
        c[2].z = -633.0f;
        c[3].x = -hw;
        c[3].y = -hh;
        c[3].z = -633.0f;
        fade.v[0].color.r = 0x80;
        fade.v[0].color.g = 0x80;
        fade.v[0].color.b = 0x80;
        fade.v[0].color.a = al;
        fade.v[1].color.r = 0x80;
        fade.v[1].color.g = 0x80;
        fade.v[1].color.b = 0x80;
        fade.v[1].color.a = al;
        fade.v[2].color.r = 0x80;
        fade.v[2].color.g = 0x80;
        fade.v[2].color.b = 0x80;
        fade.v[2].color.a = al;
        fade.v[3].color.r = 0x80;
        fade.v[3].color.g = 0x80;
        fade.v[3].color.b = 0x80;
        fade.v[3].color.a = al;
        fade.v[0].pos = c[0];
        fade.v[1].pos = c[1];
        fade.v[2].pos = c[2];
        fade.v[3].pos = c[3];
        gfx_submit(&fade.hdr, ot, 0);
    }
    if (w->pic_lv != 0) {
        pa = (w->pic_a * w->pic_lv) / 16384;
        z = -633.0f;
        for (k = 0; k < 2; k++) {
            qa.q.v[0].color.r = 0x80;
            qa.q.v[0].color.g = 0x80;
            qa.q.v[0].color.b = 0x80;
            qa.q.v[0].color.a = pa;
            qa.q.v[1].color.r = 0x80;
            qa.q.v[1].color.g = 0x80;
            qa.q.v[1].color.b = 0x80;
            qa.q.v[1].color.a = pa;
            qa.q.v[2].color.r = 0x80;
            qa.q.v[2].color.g = 0x80;
            qa.q.v[2].color.b = 0x80;
            qa.q.v[2].color.a = pa;
            qa.q.v[3].color.r = 0x80;
            qa.q.v[3].color.g = 0x80;
            qa.q.v[3].color.b = 0x80;
            qa.q.v[3].color.a = pa;
            if (k == 0) {
                x0 = 0.0f;
                qa.q.v[0].uv.u = 0.0f;
                qa.q.v[0].uv.v = 0.0f;
                qa.q.v[1].uv.u = 0.5f;
                qa.q.v[1].uv.v = 0.0f;
                qa.q.v[2].uv.u = 0.5f;
                qa.q.v[2].uv.v = 1.0f;
                qa.q.v[3].uv.u = 0.0f;
                qa.q.v[3].uv.v = 1.0f;
                dy = (480.0f * (f32)w->slide[k]) / 16384.0f;
            } else {
                qa.q.v[0].uv.u = 0.5f;
                qa.q.v[0].uv.v = 0.0f;
                qa.q.v[1].uv.u = 1.0f;
                qa.q.v[1].uv.v = 0.0f;
                x0 = 320.0f;
                qa.q.v[2].uv.u = 1.0f;
                qa.q.v[2].uv.v = 1.0f;
                qa.q.v[3].uv.u = 0.5f;
                qa.q.v[3].uv.v = 1.0f;
                dy = (-480.0f * (f32)w->slide[k]) / 16384.0f;
            }
            l = -hw + x0;
            tp = hh + dy;
            bt = -hh + dy;
            w->quad[k][0].x = l;
            w->quad[k][0].y = tp;
            w->quad[k][0].z = z;
            w->quad[k][1].x = x0;
            w->quad[k][1].y = tp;
            w->quad[k][1].z = z;
            w->quad[k][2].x = x0;
            w->quad[k][2].y = bt;
            w->quad[k][2].z = z;
            w->quad[k][3].x = l;
            w->quad[k][3].y = bt;
            w->quad[k][3].z = z;
            qa.q.v[0].pos = w->quad[k][0];
            qa.q.v[1].pos = w->quad[k][1];
            qa.q.v[2].pos = w->quad[k][2];
            qa.q.v[3].pos = w->quad[k][3];
            gfx_submit(&qa.q.hdr, ot, 0);
            if (k == 0) {
                r1 = 0x60;
                g1 = 0;
                r0 = 0;
                g0 = 0x80;
            } else {
                r1 = 0;
                g1 = 0x80;
                r0 = 0x60;
                g0 = 0;
            }
            qb.q.v[0].color.r = r0;
            qb.q.v[0].color.g = g0;
            qb.q.v[0].color.b = 0x80;
            qb.q.v[0].color.a = pa;
            qb.q.v[1].color.r = r1;
            qb.q.v[1].color.g = g1;
            qb.q.v[1].color.b = 0x80;
            qb.q.v[1].color.a = pa;
            qb.q.v[2].color.r = r1;
            qb.q.v[2].color.g = g1;
            qb.q.v[2].color.b = 0x80;
            qb.q.v[2].color.a = pa;
            qb.q.v[3].color.r = r0;
            qb.q.v[3].color.g = g0;
            qb.q.v[3].color.b = 0x80;
            qb.q.v[3].color.a = pa;
            w->quad[k][1].x = l;
            w->quad[k][1].y = tp;
            w->quad[k][1].z = z;
            w->quad[k][2].x = x0;
            w->quad[k][2].y = tp;
            w->quad[k][2].z = z;
            w->quad[k][3].x = x0;
            w->quad[k][3].y = bt;
            w->quad[k][3].z = z;
            w->quad[k][0].x = l;
            w->quad[k][0].y = bt;
            w->quad[k][0].z = z;
            qb.q.v[0].pos = w->quad[k][0];
            qb.q.v[1].pos = w->quad[k][1];
            qb.q.v[2].pos = w->quad[k][2];
            qb.q.v[3].pos = w->quad[k][3];
            gfx_submit(&qb.q.hdr, ot, 0);
        }
    }
}

/* @text 0x5944 */
/*
 * The 100 sparks round the destination (fx_scr80_swarm_place's pattern): a spark whose progress is used up restarts
 * at the destination; each spark has a second point turned by 0x3587 (not moved to its origin). Odd frames: 1.2
 * times the size and 0.7 times the alpha while flag_e is set.
 */
static void fn_37_5944(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 p;
    s32 a1;
    s32 a2;
    s32 a3;
    f32 r;
    f32 y;
    f32 x;
    f32 f1;
    f32 f2;

    a1 = 0x5863;
    a2 = 0x2356;
    a3 = 0x5423;
    for (i = 0; i < 100; i++) {
        p = w->pe[i];
        if (p > 0x4000) {
            p = 0x4000;
        } else if (p <= 0) {
            p = 0;
            w->pose[i] = w->ldst;
        }
        if (w->lape[i] != 0) {
            f1 = w->e_r1 * w->e_r2 * math_sin(p);
            r = w->e_r0 + f1;
        } else {
            f1 = w->e_r1 * math_sin(p);
            r = w->e_r0 + f1;
        }
        y = r * math_sin(a1 + 0x4000);
        x = r * math_sin(a1);
        if (w->lape[i] != 0) {
            f2 = w->e_s2 * math_sin(a3);
            f2 = 2.0f * w->e_s1 + f2;
            f1 = math_sin(p);
            f1 = f1 * f2;
            s->esize[i] = w->e_s0 + f1;
        } else {
            f2 = w->e_s2 * math_sin(a3);
            f2 = w->e_s1 + f2;
            f1 = math_sin(p);
            f1 = f1 * f2;
            s->esize[i] = w->e_s0 + f1;
        }
        s->epts[i].x = x * math_sin(a2);
        s->epts[i].y = y;
        s->epts[i].z = x * math_sin(a2 + 0x4000);
        s->epts2[i].x = x * math_sin(a2 + 0x3587);
        s->epts2[i].y = y;
        s->epts2[i].z = x * math_sin(a2 + 0xA575);
        PSVECAdd(&w->pose[i], &s->epts[i], &s->epts[i]);
        if (p < 0x2000) {
            s->ealpha[i] = w->ce[3];
        } else {
            s->ealpha[i] = (w->ce[3] * (0x4000 - p)) / 8192;
        }
        if (w->flag_e != zero) {
            if (w->tick % 2 != 0) {
                s->esize[i] *= 1.2f;
                s->ealpha[i] *= 0.7f;
            }
        }
        a3 += 0x5853;
        a1 += 0x2358;
        a2 += 0x5358;
    }
}

/* @text 0x5C20 */
/*
 * Draws the 100 destination sparks as turning squares in colour ce (blend 1); every odd spark also draws its second
 * point with blend 2 in a colour taken from its alpha (alpha * 18, 14, 10 / the spark alpha maximum).
 */
static void fn_37_5C20(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s)
{
    GfxOT* ot;
    FxQuad1C q;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec c;
    f32 zr;
    s32 i;
    s32 t;
    s32 base;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    u8 al;
    u8 amax;
    f32 sn;
    f32 cs;
    f32 sz;
    f32 sz0;
    f32 sn2;
    f32 cs2;
    f32 sz2;

    ot = gfx_get_ot();
    base = w->spin_e * w->tick;
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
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
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    for (i = 0; i < 100; i++) {
        if (w->pe[i] > 0 && w->pe[i] < 0x4000) {
            t = (i * 0x1850 + (i % 3) * 0x850) + base;
            prim_set_blend_mode(&q.hdr, 1);
            cr = w->ce[0];
            cg = w->ce[1];
            cb = w->ce[2];
            ca = s->ealpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->epts[i], ctl->view, &dead.pos, &zr);
            c = dead.pos;
            sz = s->esize[i];
            sn = sz * math_sin(t - 0x2000);
            cs = sz * math_sin(t + 0x2000);
            q.v[0].pos = c;
            q.v[1].pos = c;
            q.v[2].pos = c;
            q.v[3].pos = c;
            q.v[0].pos.x += sn;
            q.v[0].pos.y += cs;
            q.v[1].pos.x -= cs;
            q.v[1].pos.y += sn;
            q.v[2].pos.x -= sn;
            q.v[2].pos.y -= cs;
            q.v[3].pos.x += cs;
            q.v[3].pos.y -= sn;
            sz0 = s->esize[i];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * (zr - sz0)));
            if (i % 2 != 0) {
                math_world_to_view(&s->epts2[i], ctl->view, &dead.pos, &zr);
                c = dead.pos;
                sz2 = s->esize[i];
                sn2 = sz2 * math_sin(t - 0x2000);
                cs2 = sz2 * math_sin(t + 0x2000);
                q.v[0].pos = c;
                q.v[1].pos = c;
                q.v[2].pos = c;
                q.v[3].pos = c;
                q.v[0].pos.x += sn2;
                q.v[0].pos.y += cs2;
                q.v[1].pos.x -= cs2;
                q.v[1].pos.y += sn2;
                q.v[2].pos.x -= sn2;
                q.v[2].pos.y -= cs2;
                q.v[3].pos.x += cs2;
                q.v[3].pos.y -= sn2;
                prim_set_blend_mode(&q.hdr, 2);
                al = s->ealpha[i];
                amax = w->ce[3];
                q.color.r = FX_DIV(al * 0x12, amax);
                q.color.g = FX_DIV(al * 0xE, amax);
                q.color.b = FX_DIV(al * 0xA, amax);
                q.color.a = ca;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * (zr - sz0)));
            }
        }
    }
}

#include "effect/lib/ring/fx_sphere32_place_r3.inc" /* @text 0x60A0 */

/* @text 0x6294 */
/* fx_ch125_rays_draw at these offsets: the 32 rays of the sphere burst from its projected origin, colour c2f40. */
static void fn_37_6294(Z171Ctl* ctl, Z171Work* w, Z171Scratch* s)
{
    FxQuadT q;
    FxQuadCP p3;
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 zr[2];
    Vec pp[2];
    f32 wa;
    f32 wb;
    GfxOT* ot;
    s32 k;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    p3.hdr.flags = 0x86;
    p3.hdr.tag = 0x58;
    p3.hdr.count_m1 = 3;
    p3.hdr.tex_layers = 0;
    p3.hdr.vtx_prog = 0x9B9B9B9Bull;
    p3.hdr.next = NULL;
    prim_set_mtx(&p3.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[3], 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.5f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.5f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 0.5f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 0.5f;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_blend_mode(&p3.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    if (w->sph_prog > 0) {
        wa = s->size_a;
        wb = s->size_b;
        if (w->tick % 2 != 0) {
            wa *= 1.2f;
            wb *= 1.2f;
        }
        math_world_to_view(&s->sph_org, ctl->view, &dead.pos, &zr[0]);
        pp[0] = dead.pos;
        for (k = 0; k < 32; k++) {
            cr = w->c2f40[0];
            cg = w->c2f40[1];
            cb = w->c2f40[2];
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
            math_world_to_view(&s->sph_pts[k], ctl->view, &dead.pos, &zr[1]);
            pp[1] = dead.pos;
            fx_strip_quad(out, pp[0], pp[1], zr, wa, wb);
            q.q.v[0].pos = out[0];
            q.q.v[1].pos = out[1];
            q.q.v[2].pos = out[2];
            q.q.v[3].pos = out[3];
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * zr[0]));
        }
    }
}

#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light34.inc" /* @text 0x4 */

/* @text 0x48 */
/*
 * Create-time setup (fx_collect_targets with the elves picked out): clears the frame counter and the scalars, lists
 * the model slots of the two target masks, keeps the slot, model id and position of elf 0x36A (and the attacker's
 * side), of elf 0x36B and of the party member that is not in the first mask, gives the elves their attachment joints
 * and the targets joint set 0. Returns 0.
 */
static s32 fn_37_48(void* arg, s32 cmd)
{
    Z171Ctl* ctl = (Z171Ctl*)arg;
    Z171Work* w = (Z171Work*)((u8*)ctl + 0x30C);
    s32 used[3] = { 0, 0, 0 };
    s32 mask_a;
    s32 mask_b;
    s32 side;
    s32 mon;
    s32 i;
    s32 j;
    s32 id;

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
    while (battle_mask_pop(&mask_a, &side, &mon) != 0) {
        used[mon] = 1;
        ctl->a[i] = battle_mon_model_slot(side, mon);
        id = model_get_id(ctl->a[i]);
        if (id == 0x36A) {
            w->side = side;
            w->slot[0] = ctl->a[i];
            w->id[0] = id;
            model_get_pos(w->slot[0], &w->home[0]);
        } else if (id == 0x36B) {
            w->slot[1] = ctl->a[i];
            w->id[1] = id;
            model_get_pos(w->slot[1], &w->home[1]);
        }
        i++;
    }
    for (j = 0; j < 3; j++) {
        if (used[j] == 0) {
            ctl->a[j] = battle_mon_model_slot(side, j);
            id = model_get_id(ctl->a[j]);
            w->slot[2] = ctl->a[j];
            w->id[2] = id;
            model_get_pos(w->slot[2], &w->home[2]);
        }
    }
    j = 0;
    while (battle_mask_pop(&mask_b, &side, &mon) != 0) {
        ctl->b[j] = battle_mon_model_slot(side, mon);
        j++;
    }
    ctl->nb = j;
    model_set_attach_joint(w->slot[0], 0, 0x22);
    model_set_attach_joint(w->slot[0], 1, 0x17);
    model_set_attach_joint(w->slot[1], 0, 0x21);
    model_set_attach_joint(w->slot[1], 1, 0x3D);
    for (j = 0; j < ctl->nb; j++) {
        model_set_attach_joint(ctl->b[j], 0, 1);
    }
    return 0;
}

/* @text 0x290 _unresolved (size 0x660) */
/*
 * The effect function. The start runs the start state and, when it succeeds, the setup. Each frame takes attachment
 * point 0 of a[0] as the source and on the first frame the mean of the b slots as the second point; on frame 0 the
 * pictures are taken; on frame 0x1E the elves are put 8 units either side of their places (mirrored by side), the
 * third member 800 units up, the elves start animation set 3 and the attacker's model camera starts; from frame 1
 * the beams run from the middle of each elf's attachment points 0 and 1. The elves' beam stages go to 1 on frame
 * 0x4B and to 4 on frames 0xAD / 0xC9; debug level 1 from frame 0x23 to 0xB6; the stage goes to 5, 0xFFFE and 0xFFFF
 * (the models go home and the model camera stops) on frames 0xB7, 0xDE and 0xEF; done on frame 0x103.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec zero = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    Z171Ctl* ctl = (Z171Ctl*)arg;
    Z171Work* w = (Z171Work*)((u8*)ctl + 0x30C);
    Vec p[4];
    Vec dir;
    Vec pos;
    s32 mask;
    s32 side;
    s32 mon;
    s32 m;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
        ret = fn_37_1068(arg, cmd, w);
        if (ret == 0) {
            return fn_37_48(arg, cmd);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    mask = effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
    if (ctl->frame == 0) {
        p[0].x = 0.0f;
        p[0].y = 0.0f;
        p[0].z = 0.0f;
        for (i = 0; i < ctl->nb; i++) {
            model_get_attach_pos(ctl->b[i], 0, &w->bpos[i]);
            PSVECAdd(&p[0], &w->bpos[i], &p[0]);
        }
        ctl->p2 = p[0];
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
    if (ctl->frame == 0) {
        fn_37_1DD8(arg, cmd, w);
    }
    if (ctl->frame >= 0x1E && ctl->frame <= 0x1E) {
        for (i = 0; i < 3; i++) {
            pos = w->home[i];
            switch (i) {
            case 0:
                if (w->side != 0) {
                    pos.x = 8.0f;
                } else {
                    pos.x = -8.0f;
                }
                break;
            case 1:
                if (w->side != 0) {
                    pos.x = -8.0f;
                } else {
                    pos.x = 8.0f;
                }
                break;
            default:
                pos.y = 800.0f;
                break;
            }
            model_set_pos(w->slot[i], &pos);
            if (i < 2) {
                model_play_set(w->slot[i], 3);
            }
        }
        if (ctl->frame == 0x1E) {
            m = mask >> 16;
            if (battle_mask_pop(&m, &side, &mon) != 0) {
                cam_start_model_cam(battle_mon_model_slot(side, mon), 3, 0.0f, 1.0f);
            }
        }
    }
    if (ctl->frame >= 1 && w->stage < 0x10000) {
        model_get_attach_pos(w->slot[0], 0, &p[0]);
        model_get_attach_pos(w->slot[0], 1, &p[1]);
        PSVECAdd(&p[0], &p[1], &w->mid[0]);
        w->mid[0].x = w->mid[0].x / 2.0f;
        w->mid[0].y = w->mid[0].y / 2.0f;
        w->mid[0].z = w->mid[0].z / 2.0f;
        model_get_attach_pos(w->slot[1], 0, &p[0]);
        model_get_attach_pos(w->slot[1], 1, &p[1]);
        PSVECAdd(&p[0], &p[1], &w->mid[1]);
        w->mid[1].x = w->mid[1].x / 2.0f;
        w->mid[1].y = w->mid[1].y / 2.0f;
        w->mid[1].z = w->mid[1].z / 2.0f;
        fn_37_2068(arg, cmd, w);
    }
    if (ctl->frame >= 0x4B && w->tstage[1] < 1) {
        w->tstage[1] = 1;
    }
    if (ctl->frame >= 0x4B && w->tstage[0] < 1) {
        w->tstage[0] = 1;
    }
    if (ctl->frame >= 0x23 && ctl->frame < 0xB7) {
        dbg_overlay_set(1);
    } else {
        dbg_overlay_set(0);
    }
    if (ctl->frame >= 0xAD && w->tstage[1] < 4) {
        w->tstage[1] = 4;
    }
    if (ctl->frame >= 0xC9 && w->tstage[0] < 4) {
        w->tstage[0] = 4;
    }
    if (ctl->frame >= 0xB7 && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= 0xDE && w->stage < 0xFFFE) {
        w->stage = 0xFFFE;
    }
    if (ctl->frame >= 0xEF && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
        for (i = 0; i < 3; i++) {
            model_set_pos(w->slot[i], &w->home[i]);
        }
        cam_stop_model_cam();
    }
    if (ctl->frame == 0x103) {
        ctl->done = 0x10000;
        ctl->running = 0;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame > 0x12C) {
        return 5;
    }
    if (ctl->running != 0) {
        return 3;
    }
    ret = 5;
    if (ctl->done != 0x10000) {
        ret = 0;
    }
    return ret;
}
