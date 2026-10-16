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
 * the target (taken every frame from the first monster of the target mask at +0x20), the halo growth f30, four ring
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
