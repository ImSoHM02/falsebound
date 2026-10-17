/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Declarations for effect module z110: the Slifer effect's skeleton (z163, fxslf.h) with one beam per target, no screen
 * halo and smaller sets (32 orbit streams of 7 points, 32 strands of 11 points). File-scope tags so the prototypes name
 * the same types as the definitions.
 */
#ifndef EFFECT_LIB_FXZ110_H
#define EFFECT_LIB_FXZ110_H

#include <dolphin/types.h>

/* The update's scratch size (the original frame's scratch area; every callee view fits). */
#define FX_Z110_SCRATCH 0x47F0

/* The strands' view of the work area (z110's FxSlfStrandsWork): one beam matrix per target. */
typedef struct FxZ110StrandsWork {
    /* 0x000 */ GameTexBuf* tex[3];
    /* 0x00C */ u8 padc[0x84 - 0xC];
    /* 0x084 */ Mtx mtx[6]; /* per target */
    /* 0x1A4 */ u8 pad1A4[0x644 - 0x1A4];
    /* 0x644 */ s32 prog_i[32];
    /* 0x6C4 */ s32 laps_i[32];
    /* 0x744 */ s32 speed_i;
    /* 0x748 */ s32 rate_i;
    /* 0x74C */ f32 k74c;
    /* 0x750 */ f32 width_i;
    /* 0x754 */ u8 col_i[4];
} FxZ110StrandsWork;

/* The strands' view of the update's scratch: per target the beam direction and length, then the strand points. */
typedef struct FxZ110StrandsScratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir[6];
    /* 0x0060 */ f32 mag[6];
    /* 0x0078 */ u8 pad78[0x2E58 - 0x78];
    /* 0x2E58 */ Vec pts_i[32][11];
    /* 0x3ED8 */ f32 size_i[32][11];
    /* 0x4458 */ u8 alpha_i[32];
} FxZ110StrandsScratch;

/*
 * The main part of z110 (+0x30C of the controller, 0x7CC bytes): FxSlfWork (fxslf.h) with one beam per target and
 * smaller sets. Sets: O = 32 orbiting sprites, S = 48 streams, R = two pairs of rings, D = 10 discs, I = 32 strands,
 * then the helix/wave block and the light. These are the fields the start (fx_z110_init) and the update
 * (fx_z110_update) use.
 */
typedef struct FxZ110Work {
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
    /* 0x03C */ Vec path[6]; /* the target points */
    /* 0x084 */ Mtx mtx[6];  /* the beam of each target */
    /* set O */
    /* 0x1A4 */ s32 prog_o[32];
    /* 0x224 */ s32 laps_o[32];
    /* 0x2A4 */ s32 rate_o;
    /* 0x2A8 */ s32 lag_o;
    /* 0x2AC */ f32 k_o;
    /* 0x2B0 */ f32 width_o;
    /* 0x2B4 */ u8 col_o[4];
    /* set S */
    /* 0x2B8 */ s32 prog_s[48];
    /* 0x378 */ s32 laps_s[48];
    /* 0x438 */ s32 rate_s;
    /* 0x43C */ s32 lag_s;
    /* 0x440 */ f32 k_s;
    /* 0x444 */ f32 width_s;
    /* 0x448 */ u8 col_s[4];
    /* set R */
    /* 0x44C */ Vec ctr[2];
    /* 0x464 */ f32 w464;
    /* 0x468 */ f32 w468;
    /* 0x46C */ f32 w46c;
    /* 0x470 */ s32 w470;
    /* 0x474 */ f32 w474;
    /* 0x478 */ s32 grow_r1;
    /* 0x47C */ s32 grow_r2;
    /* 0x480 */ s32 rate_r;
    /* 0x484 */ u8 col_ra[4];
    /* 0x488 */ u8 col_rb[4];
    /* set D */
    /* 0x48C */ Vec org_d[10];
    /* 0x504 */ f32 r_d[10];
    /* 0x52C */ f32 k_d;
    /* 0x530 */ s32 ph_d;
    /* 0x534 */ f32 amp_d;
    /* 0x538 */ s32 prog_d[10];
    /* 0x560 */ s32 rate_d;
    /* 0x564 */ s32 laps_d[10];
    /* 0x58C */ u8 col_da[4];
    /* 0x590 */ u8 col_db[4];
    /* 0x594 */ u8 pad594[0x644 - 0x594];
    /* set I */
    /* 0x644 */ s32 prog_i[32];
    /* 0x6C4 */ s32 laps_i[32];
    /* 0x744 */ s32 rate_i;
    /* 0x748 */ s32 lag_i;
    /* 0x74C */ f32 k_i;
    /* 0x750 */ f32 width_i;
    /* 0x754 */ u8 col_i[4];
    /* the helix and wave block */
    /* 0x758 */ s32 w758;
    /* 0x75C */ s32 w75c;
    /* 0x760 */ s16 w760;
    /* 0x762 */ u8 pad762[2];
    /* 0x764 */ s32 w764;
    /* 0x768 */ s32 w768;
    /* 0x76C */ f32 w76c;
    /* 0x770 */ f32 w770;
    /* 0x774 */ f32 w774;
    /* 0x778 */ f32 w778;
    /* 0x77C */ s16 w77c[6];
    /* 0x788 */ u8 w788[4];
    /* 0x78C */ u8 w78c[4];
    /* 0x790 */ f32 w790;
    /* 0x794 */ f32 w794;
    /* 0x798 */ u8 w798[4];
    /* 0x79C */ u8 w79c[4];
    /* 0x7A0 */ s32 w7a0;
    /* 0x7A4 */ s32 w7a4;
    /* 0x7A8 */ s32 w7a8;
    /* the light */
    /* 0x7AC */ s32 light_level;
    /* 0x7B0 */ s32 light_t;
    /* 0x7B4 */ s32 light_slot;
    /* 0x7B8 */ s32 light_type;
    /* 0x7BC */ u8 light_rgb[4];
    /* 0x7C0 */ Vec light_pos;
} FxZ110Work; /* size 0x7CC */

/*
 * The update's scratch (on the stack, at least as big as every callee view): the source and first-frame target point,
 * then per target the beam direction and its length.
 */
typedef struct FxZ110Scratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir[6];
    /* 0x0060 */ f32 mag[6];
#ifdef TARGET_PC
    /* 0x0078 */ u8 pad78[0x4800 - 0x78]; /* PC: a callee's view (the wave shape draw's scratch) reaches 0x47F4; the console frame has that room */
#else
    /* 0x0078 */ u8 pad78[FX_Z110_SCRATCH - 0x78];
#endif
} FxZ110Scratch;

struct FxRings2x2bWork_fxrings2x2bplacen2;
struct FxRings2x2bScratch_fxrings2x2bplacen2;
struct FxHelix64bWork_fxhelix64bplacen2;
struct FxHelix64bScratch_fxhelix64bplacen2;
struct FxWaveWork_fxwaveshapen1_fxwaveshapen1r1;
struct FxWaveScratch_fxwaveshapen1_fxwaveshapen1r1;
struct FxStreams80Work_fxstreams80drawr1;
struct FxStreams80Scratch_fxstreams80drawr1;
struct FxHalo33DrawWork_fxhalo33drawr6;
struct FxHalo33Scratch_fxhalo33drawr6;
struct FxHelix64bDrawWork_fxhelix64bdrawr4;
struct FxHelix64bScratch_fxhelix64bdrawr4;
struct FxSlfStreamsWork_fxstreams48placez110;
struct FxSlfStreamsScratch_fxstreams48placez110;
struct FxSlfDiscsWork_fxdiscs10placez110;
struct FxSlfDiscsScratch_fxdiscs10placez110;
struct FxSlfDiscsWork_fxdiscs10drawz110;
struct FxSlfDiscsScratch_fxdiscs10drawz110;
struct FxSlfRingsWork_fxrings2x2drawz110;
struct FxSlfRingsScratch_fxrings2x2drawz110;
struct FxSlfOrbitWork_fxorbit64eplacez110;
struct FxSlfOrbitScratch_fxorbit64eplacez110;
struct FxOrbitWork_z110;
struct FxOrbitScratch_z110;

static void fx_rings2x2b_place_n2(void* unused, struct FxRings2x2bWork_fxrings2x2bplacen2* w, struct FxRings2x2bScratch_fxrings2x2bplacen2* s);
static void fx_helix64b_place_n2(void* unused, struct FxHelix64bWork_fxhelix64bplacen2* w, struct FxHelix64bScratch_fxhelix64bplacen2* s);
static void fx_wave_shape_n1_r1(void* unused, struct FxWaveWork_fxwaveshapen1_fxwaveshapen1r1* w, struct FxWaveScratch_fxwaveshapen1_fxwaveshapen1r1* s);
static void fx_streams80_draw_r1(FxWaveHost230* host, struct FxStreams80Work_fxstreams80drawr1* w, struct FxStreams80Scratch_fxstreams80drawr1* s);
static void fx_halo33_draw_r6(FxWaveHost230* host, struct FxHalo33DrawWork_fxhalo33drawr6* w, struct FxHalo33Scratch_fxhalo33drawr6* s);
static void fx_helix64b_draw_r4(FxWaveHost230* host, struct FxHelix64bDrawWork_fxhelix64bdrawr4* w, struct FxHelix64bScratch_fxhelix64bdrawr4* s);
static void fx_streams48_place_z110(void* unused, struct FxSlfStreamsWork_fxstreams48placez110* w, struct FxSlfStreamsScratch_fxstreams48placez110* s);
static void fx_discs10_place_z110(void* unused, struct FxSlfDiscsWork_fxdiscs10placez110* w, struct FxSlfDiscsScratch_fxdiscs10placez110* s);
static void fx_discs10_draw_z110(FxOrb64Ctl* host, struct FxSlfDiscsWork_fxdiscs10drawz110* w, struct FxSlfDiscsScratch_fxdiscs10drawz110* s);
static void fx_rings2x2_draw_z110(FxOrb64Ctl* host, struct FxSlfRingsWork_fxrings2x2drawz110* w, struct FxSlfRingsScratch_fxrings2x2drawz110* s);
static void fx_orbit64e_place_z110(void* unused, struct FxSlfOrbitWork_fxorbit64eplacez110* w, struct FxSlfOrbitScratch_fxorbit64eplacez110* s);
static void fx_orbit64e_draw_z110(FxOrb64Ctl* host, struct FxOrbitWork_z110* w, struct FxOrbitScratch_z110* s);
static void fx_strands32_place_z110(FxOrb64Ctl* ctl, FxZ110StrandsWork* w, FxZ110StrandsScratch* s);
static void fx_streams32_draw_z110(FxOrb64Ctl* ctl, FxZ110StrandsWork* w, FxZ110StrandsScratch* s);
static s32 fx_z110_init(FxSlfCtl* ctl, s32 cmd, FxZ110Work* w);
static void fx_z110_update(FxSlfCtl* ctl, s32 cmd, FxZ110Work* w);

#endif /* EFFECT_LIB_FXZ110_H */
