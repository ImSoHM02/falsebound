/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The 192-spark / 24 x 16 grid effect of b015 (and z039; src/effect/lib/gi24): a stream of 192 glow sprites flying from
 * a few path points towards the target with a wobble (like fx_motes64_place, but three times as many and with a
 * stage machine), and the 24 x 16 grid of the b036 family (fx_grid24_place_r1 / fx_grid24_draw_r1 see the same
 * area through their own views). FxGi24Work is that part's work area (at +0x30C of the controller; the 256-mote
 * whirl of fx_motes256_step follows its 0x2214 bytes, at +0x2520 of the controller).
 */
#ifndef EFFECT_LIB_FXGI24_H
#define EFFECT_LIB_FXGI24_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxGi24Work {
    /* 0x0000 */ GameTexBuf* tex[3];
    /* 0x000C */ Vec path[3];   /* [2] is the point the sparks fly away from */
    /* 0x0030 */ Vec dirv;
    /* 0x003C */ Vec center;
    /* 0x0048 */ s32 flags;
    /* 0x004C */ s32 frame;
    /* 0x0050 */ s32 stage;     /* 0xFFFF starts the fade-out, 0x10000 means over */
    /* 0x0054 */ s32 k54;       /* 1 and up: the grid runs */
    /* 0x0058 */ s32 npts;      /* number of path points in use */
    /* 0x005C */ s32 mode;      /* profile of the sparks' size and wobble (0: 1 - cos, 1: sin, else linear) */
    /* 0x0060 */ s32 nspark;
    /* 0x0064 */ Vec start[192];
    /* 0x0964 */ Vec end[192];
    /* 0x1264 */ s32 prog[192];
    /* 0x1564 */ s32 rate;
    /* 0x1568 */ f32 kA;
    /* 0x156C */ f32 kB;
    /* 0x1570 */ f32 kC;
    /* 0x1574 */ s16 h1574[6];
    /* 0x1580 */ u8 col[3];
    /* 0x1583 */ u8 amax1;
    /* 0x1584 */ u8 c1584[3];
    /* 0x1587 */ u8 amax2;
    /* 0x1588 */ f32 k1588;
    /* 0x158C */ s32 row_prog[24];
    /* 0x15EC */ s32 row_rate;
    /* 0x15F0 */ f32 row_k;
    /* 0x15F4 */ f32 row_m;
    /* 0x15F8 */ f32 row_y;
    /* 0x15FC */ f32 row_dy;
    /* 0x1600 */ u8 row_col[3];
    /* 0x1603 */ u8 row_alpha;
    /* 0x1604 */ s32 prog_a[24][16];
    /* 0x1C04 */ s32 prog_b[24][16];
    /* 0x2204 */ s32 grid_rate;
    /* 0x2208 */ f32 g_r;
    /* 0x220C */ f32 g_y;
    /* 0x2210 */ u8 g_col[3];
    /* 0x2213 */ u8 g_alpha;
} FxGi24Work; /* size 0x2214 */

/* The scratch of the update (the same 0x2898 bytes the grid's place and draw view as FxGridScratch_*). */
typedef struct FxGi24Scratch {
    /* 0x000 */ Vec pts[192];
    /* 0x900 */ f32 size[192];
    /* 0xC00 */ u8 alpha1[192];
    /* 0xCC0 */ u8 alpha2[192];
    /* 0xD80 */ u8 pad_d80[0x2898 - 0xD80];
} FxGi24Scratch;

/* Callees of the update, defined after it. */
struct FxSprites64Work_fxsprites64drawr1;
struct FxSprites64Scratch_fxsprites64drawr1;
struct FxGridWork_fxgrid24placer1;
struct FxGridScratch_fxgrid24placer1;
struct FxGridWork_fxgrid24drawr1;
struct FxGridScratch_fxgrid24drawr1;
static void fx_gi24_place(FxWaveCtl* ctl, FxGi24Work* w, FxGi24Scratch* s);
static void fx_sprites64_draw_r1(FxWaveHost230* host, struct FxSprites64Work_fxsprites64drawr1* w, struct FxSprites64Scratch_fxsprites64drawr1* s);
static void fx_grid24_place_r1(FxGridTop* top, struct FxGridWork_fxgrid24placer1* w, struct FxGridScratch_fxgrid24placer1* s);
static void fx_grid24_draw_r1(struct FxOrbView* view3d, struct FxGridWork_fxgrid24drawr1* w, struct FxGridScratch_fxgrid24drawr1* s);

#endif /* EFFECT_LIB_FXGI24_H */
