/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The orbit-and-sphere burst of z269 (src/effect/lib/osb17/): the z257 family's burst (fxosb.h) with 32 streams of the
 * first kind, a 17 x 17 point sphere, 64 streams of the second kind, the band, ten cylinders, 96 spark pairs and a point
 * light. The work area sits at +0x30C of the controller (FxOrb64Ctl), the flares of fx_flare_draw_n1 behind it (+0x614).
 * Every body of the family names the fields it uses in its own view; the init and the update use this one.
 */
#ifndef EFFECT_LIB_FXOSB17_H
#define EFFECT_LIB_FXOSB17_H

#include <dolphin/types.h>

typedef struct FxOsb17Work {
    /* 0x000 */ GameTexBuf* tex[6];
    /* 0x018 */ Vec center;     /* source point until the effect closes */
    /* 0x024 */ Vec base;       /* the same at height 0 */
    /* 0x030 */ Vec p20;        /* second point of the first frame */
    /* 0x03C */ u8 pad3C[0x48 - 0x3C];
    /* 0x048 */ s32 w48;
    /* 0x04C */ s32 frame;
    /* 0x050 */ s32 stage;
    /* 0x054 */ Vec src;
    /* 0x060 */ s32 w60;
    /* 0x064 */ s32 w64;
    /* 0x068 */ f32 f68;
    /* 0x06C */ f32 f6c;
    /* 0x070 */ s32 fade;
    /* 0x074 */ s32 fade_rate;
    /* 0x078 */ s32 prog32[32];
    /* 0x0F8 */ s32 laps32[32];
    /* 0x178 */ s32 rate1;
    /* 0x17C */ s32 rate2;
    /* 0x180 */ f32 ksc32;
    /* 0x184 */ f32 ksz32;
    /* 0x188 */ f32 kw32;
    /* 0x18C */ u8 col32[3];
    /* 0x18F */ u8 amax32;
    /* 0x190 */ s32 blend32;
    /* 0x194 */ s32 sph_prog;
    /* 0x198 */ s32 sph_rate;
    /* 0x19C */ s32 w19c;
    /* 0x1A0 */ f32 sph_kr;
    /* 0x1A4 */ f32 sph_kh;
    /* 0x1A8 */ f32 f1a8;
    /* 0x1AC */ f32 f1ac;
    /* 0x1B0 */ f32 sph_kf;
    /* 0x1B4 */ u8 sph_cr[2];
    /* 0x1B6 */ u8 sph_cg[2];
    /* 0x1B8 */ u8 sph_cb[2];
    /* 0x1BA */ u8 sph_ca[2];
    /* 0x1BC */ s32 sph_blend;
    /* 0x1C0 */ s16 sph_tw;
    /* 0x1C2 */ s16 sph_th;
    /* 0x1C4 */ s16 sph_u0;
    /* 0x1C6 */ s16 sph_v0;
    /* 0x1C8 */ s16 sph_nu;     /* texture cells across and down */
    /* 0x1CA */ s16 sph_nv;
    /* 0x1CC */ s32 prog64[64];
    /* 0x2CC */ s32 laps64[64];
    /* 0x3CC */ s32 rate64;
    /* 0x3D0 */ s32 rate64b;
    /* 0x3D4 */ f32 ksc64;
    /* 0x3D8 */ f32 f3d8;
    /* 0x3DC */ u8 col64[3];
    /* 0x3DF */ u8 amax64;
    /* 0x3E0 */ Vec pt;
    /* 0x3EC */ f32 band_k6c;
    /* 0x3F0 */ f32 band_k70;
    /* 0x3F4 */ s32 band_k74;
    /* 0x3F8 */ f32 band_k78;
    /* 0x3FC */ s32 band_prog;
    /* 0x400 */ s32 band_rate;
    /* 0x404 */ u8 sc_a[4];
    /* 0x408 */ u8 sc_b[4];
    /* 0x40C */ s32 prog10[10];  /* cylinders */
    /* 0x434 */ s32 rate10;
    /* 0x438 */ s32 w438;
    /* 0x43C */ s32 cyl_spin;
    /* 0x440 */ f32 cyl_r;
    /* 0x444 */ f32 cyl_h;
    /* 0x448 */ u8 cyl_col[3];
    /* 0x44B */ u8 cyl_amax;
    /* 0x44C */ s32 prog96[96];  /* spark pairs */
    /* 0x5CC */ s32 rate96;
    /* 0x5D0 */ s32 spin96;
    /* 0x5D4 */ f32 k5d4;
    /* 0x5D8 */ f32 k5d8;
    /* 0x5DC */ f32 k5dc;
    /* 0x5E0 */ f32 k5e0;
    /* 0x5E4 */ f32 k5e4;
    /* 0x5E8 */ f32 k5e8;
    /* 0x5EC */ u8 c1[4];
    /* 0x5F0 */ u8 c2[4];
    /* 0x5F4 */ s32 light_mode;  /* 1 rises, 2 falls */
    /* 0x5F8 */ s32 light_lv;
    /* 0x5FC */ s32 light_slot;
    /* 0x600 */ s32 light_flags;
    /* 0x604 */ u8 lcol[3];
    /* 0x607 */ u8 pad607;
    /* 0x608 */ Vec light_pos;
} FxOsb17Work; /* size 0x614 */

/* The update's stack scratch, shared by every place and draw (the spark pairs' views end at 0x62B4). */
typedef struct FxOsb17Scratch {
    /* 0x0000 */ u8 pad0[0x2430];
    /* 0x2430 */ Vec sph[17][17];
    /* 0x31BC */ u8 pad31BC[0x3200 - 0x31BC];
    /* 0x3200 */ u8 sph_alpha[2];
    /* 0x3202 */ u8 pad3202[0x57D4 - 0x3202];
    /* 0x57D4 */ Vec pts1[96];
    /* 0x5C54 */ f32 size[96];
    /* 0x5DD4 */ u8 alpha[96];
    /* 0x5E34 */ Vec pts2[96];
    /* 0x62B4 */ u8 pad62B4[0x62C0 - 0x62B4];
} FxOsb17Scratch;

struct FxOrbit24Work_fxorbit24placer1;
struct FxOrbit24Scratch_fxorbit24placer1;
struct FxBand2bWork_fxband2bplacer4;
struct FxBand2bScratch_fxband2bplacer4;
struct FxCyls16Work_fxcyls16placen1;
struct FxCyls16Scratch_fxcyls16placen1;
struct FxPairs160Work_fxpairs160placer1;
struct FxPairs160Scratch_fxpairs160placer1;
struct FxOrbit64DrawWork_fxorbit64drawr4;
struct FxOrbit64Scratch_fxorbit64drawr4;
struct FxScrBand2Work_fxscrband2drawr1;
struct FxScrBand2Scratch_fxscrband2drawr1;
struct FxCyls16DrawWork_fxcyls16drawr1;
struct FxCyls16Scratch_fxcyls16drawr1;
static void fx_orbit24_place_r1(void* unused, struct FxOrbit24Work_fxorbit24placer1* w, struct FxOrbit24Scratch_fxorbit24placer1* s);
static void fx_band2b_place_r4(void* unused, struct FxBand2bWork_fxband2bplacer4* w, struct FxBand2bScratch_fxband2bplacer4* s);
static void fx_cyls16_place_n1(void* unused, struct FxCyls16Work_fxcyls16placen1* w, struct FxCyls16Scratch_fxcyls16placen1* s);
static void fx_pairs160_place_r1(void* unused, struct FxPairs160Work_fxpairs160placer1* w, struct FxPairs160Scratch_fxpairs160placer1* s);
static void fx_orbit64_draw_r4(FxWaveHost230* host, struct FxOrbit64DrawWork_fxorbit64drawr4* w, struct FxOrbit64Scratch_fxorbit64drawr4* s);
static void fx_scrband2_draw_r1(FxWaveHost230* host, struct FxScrBand2Work_fxscrband2drawr1* w, struct FxScrBand2Scratch_fxscrband2drawr1* s);
static void fx_cyls16_draw_r1(FxOrbView* view3d, struct FxCyls16DrawWork_fxcyls16drawr1* w, struct FxCyls16Scratch_fxcyls16drawr1* s);
static void fx_osb17_sphere_place(void* unused, FxOsb17Work* w, FxOsb17Scratch* s);
static void fx_osb17_sphere_draw(FxWaveHost230* host, FxOsb17Work* w, FxOsb17Scratch* s);
static void fx_osb17_pairs_draw(FxOrbView* view3d, FxOsb17Work* w, FxOsb17Scratch* s);

#endif /* EFFECT_LIB_FXOSB17_H */
