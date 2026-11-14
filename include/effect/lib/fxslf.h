/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Declarations for the effects of Slifer the Sky Dragon (z163, z181) and Kuriboh (z034): the screen halo that wraps the
 * first target's model (src/effect/lib/slf/fx_slf_halo_*.inc) and the bodies they share. File-scope tags so the
 * prototypes name the same types as the definitions.
 */
#ifndef EFFECT_LIB_FXSLF_H
#define EFFECT_LIB_FXSLF_H

#include <dolphin/types.h>

/*
 * The screen halo state (the fx_init_tex23 part, FxTexInit, with the fields the halo bodies use): the model texture of
 * the target (taken every frame from the first monster of the target mask at +0x20), the halo growth (+0x30), four ring
 * progress values and four alpha levels.
 */
typedef struct FxSlfHalo {
    /* 0x00 */ GameTexBuf* tex;
    /* 0x04 */ u8 pad4[0x14];
    /* 0x18 */ s32 frame;
    /* 0x1C */ s32 stage;
    /* 0x20 */ s32 mask;
    /* 0x24 */ s32 side;
    /* 0x28 */ s32 mon;
    /* 0x2C */ s32 model;
    /* 0x30 */ f32 grow;
    /* 0x34 */ s32 prog[4];
    /* 0x44 */ s32 v44;
    /* 0x48 */ GXColor color;
    /* 0x4C */ s32 level[4];
} FxSlfHalo;

/* The halo's scratch: the source point, then per ring the grown rectangle and the screen-sized one. */
typedef struct FxSlfHaloScratch {
    /* 0x000 */ Vec src;
    /* 0x00C */ Vec grown[4][4];
    /* 0x0CC */ Vec screen[4][4];
    /* 0x18C */ u8 alpha[4];
} FxSlfHaloScratch;

/*
 * Views of the Slifer main part (z163, z181; FxSlfWork at +0x30C of the controller, 0xA2C bytes) and of its scratch,
 * as the placing and drawing bodies use them. The scratch starts with the source point and the first target point,
 * then the direction (and its length) from the source to every target, for the two beams.
 */
typedef struct FxSlfStreamsWork {
    /* 0x000 */ u8 pad0[0x4D8];
    /* 0x4D8 */ s32 prog_s[48];
    /* 0x598 */ s32 laps_s[48];
    /* 0x658 */ s32 rate_s;
    /* 0x65C */ s32 lag_s;
    /* 0x660 */ f32 k_s;
    /* 0x664 */ u8 pad664[4];
    /* 0x668 */ u8 col_s[4];
} FxSlfStreamsWork;

typedef struct FxSlfStreamsScratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir;
    /* 0x0024 */ u8 pad24[0x1524 - 0x24];
    /* 0x1524 */ Vec pts_s[48][7];
    /* 0x24E4 */ f32 lag_s[48][7];
    /* 0x2A24 */ u8 alpha_s[48];
} FxSlfStreamsScratch;

typedef struct FxSlfStrandsWork {
    /* 0x000 */ GameTexBuf* tex[3];
    /* 0x00C */ u8 padc[0x84 - 0xC];
    /* 0x084 */ Mtx mtx[2][6]; /* per beam, per target */
    /* 0x2C4 */ u8 pad2c4[0x864 - 0x2C4];
    /* 0x864 */ s32 prog_i[40];
    /* 0x904 */ s32 laps_i[40];
    /* 0x9A4 */ s32 speed_i;
    /* 0x9A8 */ s32 rate_i;
    /* 0x9AC */ f32 k9ac;
    /* 0x9B0 */ f32 width_i;
    /* 0x9B4 */ u8 col_i[4];
} FxSlfStrandsWork;

typedef struct FxSlfStrandsScratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir[2][6];
    /* 0x00A8 */ f32 mag[2][6];
    /* 0x00D8 */ u8 padd8[0x34D8 - 0xD8];
    /* 0x34D8 */ Vec pts_i[40][16];
    /* 0x52D8 */ f32 size_i[40][16];
    /* 0x5CD8 */ u8 alpha_i[40];
} FxSlfStrandsScratch;

typedef struct FxSlfOrbitWork {
    /* 0x000 */ GameTexBuf* tex[3];
    /* 0x00C */ u8 padc[0x3C - 0xC];
    /* 0x03C */ Vec path[6]; /* the target points (taken on the first frame) */
    /* 0x084 */ u8 pad84[0x2C4 - 0x84];
    /* 0x2C4 */ s32 prog[64];
    /* 0x3C4 */ s32 laps[64];
    /* 0x4C4 */ s32 speed;
    /* 0x4C8 */ s32 rate;
    /* 0x4CC */ f32 ksc;
    /* 0x4D0 */ f32 width;
    /* 0x4D4 */ u8 col[4];
} FxSlfOrbitWork;

typedef struct FxSlfOrbitScratch {
    /* 0x0000 */ u8 pad0[0xE4];
    /* 0x00E4 */ Vec pts[64][5];
    /* 0x0FE4 */ f32 size[64][5];
    /* 0x14E4 */ u8 alpha[64];
} FxSlfOrbitScratch;

typedef struct FxSlfDiscsWork {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x3C - 0x24];
    /* 0x03C */ Vec path[6];
    /* 0x084 */ u8 pad84[0x6AC - 0x84];
    /* 0x6AC */ Vec org[10];
    /* 0x724 */ f32 r[10];
    /* 0x74C */ f32 k5ac;
    /* 0x750 */ s32 ph;
    /* 0x754 */ f32 amp;
    /* 0x758 */ s32 prog[10];
    /* 0x780 */ s32 speed;
    /* 0x784 */ s32 laps[10];
    /* 0x7AC */ u8 col_a[4];
    /* 0x7B0 */ u8 col_b[4];
} FxSlfDiscsWork;

typedef struct FxSlfDiscsScratch {
    /* 0x0000 */ u8 pad0[0x2C7C];
    /* 0x2C7C */ f32 zr[10];
    /* 0x2CA4 */ f32 sin_t[10][2][13];
    /* 0x30B4 */ f32 cos_t[10][2][13];
    /* 0x34C4 */ u8 alpha_a[10];
    /* 0x34CE */ u8 alpha_b[10];
} FxSlfDiscsScratch;

typedef struct FxSlfRingsWork {
    /* 0x000 */ u8 pad0[0x3C];
    /* 0x03C */ Vec path[6];
    /* 0x084 */ u8 pad84[0x66C - 0x84];
    /* 0x66C */ Vec ctr[2];
    /* 0x684 */ u8 pad684[0x6A4 - 0x684];
    /* 0x6A4 */ u8 col_a[4];
    /* 0x6A8 */ u8 col_b[4];
} FxSlfRingsWork;

typedef struct FxSlfRingsScratch {
    /* 0x0000 */ u8 pad0[0x2A54];
    /* 0x2A54 */ f32 zr[2];
    /* 0x2A5C */ f32 sin_t[2][2][17];
    /* 0x2B6C */ f32 cos_t[2][2][17];
} FxSlfRingsScratch;

/*
 * The controller of the Slifer effects (0x30C bytes) as their effect function, start and update use it: the
 * FxOrb64Ctl fields (model slots and points of the two target masks) and the FxWaveCtl transform fields.
 */
typedef struct FxSlfCtl {
    /* 0x000 */ s32 frame;
    /* 0x004 */ s32 a[6];  /* model slots of the first target mask */
    /* 0x01C */ s32 b[6];  /* model slots of the second target mask */
    /* 0x034 */ s32 nb;
    /* 0x038 */ Vec src;   /* attachment point of a[0] */
    /* 0x044 */ Vec p2;    /* the mean of the target points */
    /* 0x050 */ Vec dir;   /* p2 - src */
    /* 0x05C */ Vec dirs;  /* dir scaled by t / 65536 */
    /* 0x068 */ Vec src0;  /* first-frame copies */
    /* 0x074 */ Vec p20;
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
    /* 0x2C4 */ u32 flags;  /* 1: use base, 2: scale it, 4: turn it round z */
    /* 0x2C8 */ s32 done;
    /* 0x2CC */ s32 running;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
} FxSlfCtl;

/*
 * The main part of the Slifer effects (+0x30C of the controller, 0xA2C bytes; the screen halo FxSlfHalo follows it).
 * The placing and drawing bodies see parts of it through their own views (FxSlfStreamsWork ... FxSlfRingsWork and
 * the views of the shared bodies); these are the fields the start (fx_slf_init) and the update (fx_slf_update) use.
 * Sets: O = 64 orbiting sprites, S = 48 streams, R = two pairs of rings, D = 10 discs, I = 40 strands, then the
 * helix/wave block and the light.
 */
typedef struct FxSlfWork {
    /* 0x000 */ GameTexBuf* tex[4];
    /* 0x010 */ u8 pad10[4];
    /* 0x014 */ Vec src;     /* the source point of this frame */
    /* 0x020 */ s32 frame;
    /* 0x024 */ s32 stage;   /* 1..5 while the effect runs, 0xFFFE/0xFFFF while it ends, 0x10000 when it is over */
    /* 0x028 */ s32 w28;
    /* 0x02C */ f32 w2c;
    /* 0x030 */ s32 fade;    /* grows to 0x4000 at the end, which finishes the effect */
    /* 0x034 */ s32 rate_end;
    /* 0x038 */ s32 w38;
    /* 0x03C */ Vec path[6]; /* the target points (taken on the first frame) */
    /* 0x084 */ Mtx mtx[2][6]; /* per beam, per target */
    /* set O */
    /* 0x2C4 */ s32 prog_o[64];
    /* 0x3C4 */ s32 laps_o[64];
    /* 0x4C4 */ s32 rate_o;
    /* 0x4C8 */ s32 lag_o;
    /* 0x4CC */ f32 k_o;
    /* 0x4D0 */ f32 width_o;
    /* 0x4D4 */ u8 col_o[4];
    /* set S */
    /* 0x4D8 */ s32 prog_s[48];
    /* 0x598 */ s32 laps_s[48];
    /* 0x658 */ s32 rate_s;
    /* 0x65C */ s32 lag_s;
    /* 0x660 */ f32 k_s;
    /* 0x664 */ f32 width_s;
    /* 0x668 */ u8 col_s[4];
    /* set R */
    /* 0x66C */ Vec ctr[2];
    /* 0x684 */ f32 w684;
    /* 0x688 */ f32 w688;
    /* 0x68C */ f32 w68c;
    /* 0x690 */ s32 w690;
    /* 0x694 */ f32 w694;
    /* 0x698 */ s32 grow_r1;
    /* 0x69C */ s32 grow_r2;
    /* 0x6A0 */ s32 rate_r;
    /* 0x6A4 */ u8 col_ra[4];
    /* 0x6A8 */ u8 col_rb[4];
    /* set D */
    /* 0x6AC */ Vec org_d[10];
    /* 0x724 */ f32 r_d[10];
    /* 0x74C */ f32 k_d;
    /* 0x750 */ s32 ph_d;
    /* 0x754 */ f32 amp_d;
    /* 0x758 */ s32 prog_d[10];
    /* 0x780 */ s32 rate_d;
    /* 0x784 */ s32 laps_d[10];
    /* 0x7AC */ u8 col_da[4];
    /* 0x7B0 */ u8 col_db[4];
    /* 0x7B4 */ u8 pad7b4[0x814 - 0x7B4];
    /* 0x814 */ Vec a[2];    /* start of the two beams */
    /* 0x82C */ Vec b[2];    /* end of the two beams */
    /* 0x844 */ u8 pad844[0x864 - 0x844];
    /* set I */
    /* 0x864 */ s32 prog_i[40];
    /* 0x904 */ s32 laps_i[40];
    /* 0x9A4 */ s32 rate_i;
    /* 0x9A8 */ s32 lag_i;
    /* 0x9AC */ f32 k_i;
    /* 0x9B0 */ f32 width_i;
    /* 0x9B4 */ u8 col_i[4];
    /* the helix and wave block */
    /* 0x9B8 */ s32 w9b8;
    /* 0x9BC */ s32 w9bc;
    /* 0x9C0 */ s16 w9c0;
    /* 0x9C2 */ u8 pad9c2[2];
    /* 0x9C4 */ s32 w9c4;
    /* 0x9C8 */ s32 w9c8;
    /* 0x9CC */ f32 w9cc;
    /* 0x9D0 */ f32 w9d0;
    /* 0x9D4 */ f32 w9d4;
    /* 0x9D8 */ f32 w9d8;
    /* 0x9DC */ s16 w9dc[6];
    /* 0x9E8 */ u8 w9e8[4];
    /* 0x9EC */ u8 w9ec[4];
    /* 0x9F0 */ f32 w9f0;
    /* 0x9F4 */ f32 w9f4;
    /* 0x9F8 */ u8 w9f8[4];
    /* 0x9FC */ u8 w9fc[4];
    /* 0xA00 */ s32 wa00;
    /* 0xA04 */ s32 wa04;
    /* 0xA08 */ s32 wa08;
    /* the light */
    /* 0xA0C */ s32 light_level;
    /* 0xA10 */ s32 light_t;
    /* 0xA14 */ s32 light_slot;
    /* 0xA18 */ s32 light_type;
    /* 0xA1C */ u8 light_rgb[4];
    /* 0xA20 */ Vec light_pos;
} FxSlfWork; /* size 0xA2C */

/*
 * The update's scratch (0x6180 bytes on the stack, at least as big as every callee view: the wave shape and halo
 * draws reach 0x6179): the source and first-frame target point, then per beam and target the direction and its
 * length.
 */
typedef struct FxSlfScratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir[2][6];
    /* 0x00A8 */ f32 mag[2][6];
    /* 0x00D8 */ u8 padd8[0x6180 - 0xD8];
} FxSlfScratch;

struct FxRings2x2bWork_fxrings2x2bplacen1;
struct FxRings2x2bScratch_fxrings2x2bplacen1;
struct FxHelix64bWork_fxhelix64bplacen1;
struct FxHelix64bScratch_fxhelix64bplacen1;
struct FxHelix64bDrawWork_fxhelix64bdrawr5;
struct FxHelix64bScratch_fxhelix64bdrawr5;
struct FxWaveWork_fxwaveshapen1;
struct FxWaveScratch_fxwaveshapen1;
struct FxHalo33DrawWork_fxhalo33drawr7;
struct FxHalo33Scratch_fxhalo33drawr7;
struct FxStreams80Work_fxstreams80drawr2;
struct FxStreams80Scratch_fxstreams80drawr2;

static void fx_rings2x2b_place_n1(void* unused, struct FxRings2x2bWork_fxrings2x2bplacen1* w,
                                  struct FxRings2x2bScratch_fxrings2x2bplacen1* s);
static void fx_helix64b_place_n1(void* unused, struct FxHelix64bWork_fxhelix64bplacen1* w,
                                 struct FxHelix64bScratch_fxhelix64bplacen1* s);
static void fx_helix64b_draw_r5(FxWaveHost230* host, struct FxHelix64bDrawWork_fxhelix64bdrawr5* w,
                                struct FxHelix64bScratch_fxhelix64bdrawr5* s);
static void fx_wave_shape_n1(void* unused, struct FxWaveWork_fxwaveshapen1* w, struct FxWaveScratch_fxwaveshapen1* s);
static void fx_halo33_draw_r7(FxWaveHost230* host, struct FxHalo33DrawWork_fxhalo33drawr7* w,
                              struct FxHalo33Scratch_fxhalo33drawr7* s);
static void fx_streams80_draw_r2(FxWaveHost230* host, struct FxStreams80Work_fxstreams80drawr2* w,
                                 struct FxStreams80Scratch_fxstreams80drawr2* s);
/* fx_slf_init (the start) is declared in z163.c and z181.c after their .init pragma, so that it goes into .init. */
static void fx_slf_update(FxSlfCtl* ctl, s32 cmd, FxSlfWork* w);
static void fx_rings2x2_draw_slf(FxOrb64Ctl* host, FxSlfRingsWork* w, FxSlfRingsScratch* s);
static void fx_discs10_place_slf(void* unused, FxSlfDiscsWork* w, FxSlfDiscsScratch* s);
static void fx_discs10_draw_slf(FxOrb64Ctl* host, FxSlfDiscsWork* w, FxSlfDiscsScratch* s);
static void fx_orbit64e_place_slf(void* unused, FxSlfOrbitWork* w, FxSlfOrbitScratch* s);
static void fx_orbit64e_draw_slf(FxOrb64Ctl* host, FxSlfOrbitWork* w, FxSlfOrbitScratch* s);
static void fx_strands40_place_slf(FxOrb64Ctl* ctl, FxSlfStrandsWork* w, FxSlfStrandsScratch* s);
static void fx_streams40_draw_slf(FxOrb64Ctl* ctl, FxSlfStrandsWork* w, FxSlfStrandsScratch* s);
static void fx_streams48_place_slf(void* unused, FxSlfStreamsWork* w, FxSlfStreamsScratch* s);
static void fx_quad_screen_uvc(FxQuad* q, Vec* p, Vec* c, f32* cu_out, f32* cv_out, f32 t);
static void fx_slf_halo_place(void* unused, FxSlfHalo* w, FxSlfHaloScratch* s);
static void fx_slf_halo_draw(FxWaveHost230* host, FxSlfHalo* w, FxSlfHaloScratch* s);

#endif /* EFFECT_LIB_FXSLF_H */
