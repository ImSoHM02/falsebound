/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Declarations for effect z271 (the skill cards Raimei and Raigeki): the Slifer skeleton (fxslifer.h) without the screen
 * halo draw and with other sets: O = 32 orbiting streams of 7 points, S = 32 (stepped by the update, drawn by nothing),
 * the ring block (no rings drawn), D = 12 discs (disc 0 at the target point itself), I = 64 strands of 11 points. Both
 * beams of a target run from the target point up by 150 down to the point. The work area is laid out by the module
 * itself (no file image). File-scope tags so the prototypes name the same types as the definitions.
 */
#ifndef EFFECT_LIB_FXSLF271_H
#define EFFECT_LIB_FXSLF271_H

#include <dolphin/types.h>
#include <effect/lib/fxslifer.h>

/* The update's scratch area on the stack (0x5990 bytes: the frame's scratch; the strands views reach 0x5514). */
#define FX_SLF271_SCRATCH 0x5990

/* Views of the main part and of the update's scratch, as the placing and drawing bodies use them. */
typedef struct FxSlf271OrbitWork {
    /* 0x000 */ GameTexBuf* tex[3];
    /* 0x00C */ u8 padc[0x3C - 0xC];
    /* 0x03C */ Vec path[6];
    /* 0x084 */ u8 pad84[0x2C4 - 0x84];
    /* 0x2C4 */ s32 prog[32];
    /* 0x344 */ s32 laps[32];
    /* 0x3C4 */ s32 speed;
    /* 0x3C8 */ s32 rate;
    /* 0x3CC */ f32 radius_max;
    /* 0x3D0 */ f32 width;
    /* 0x3D4 */ u8 col[4];
} FxSlf271OrbitWork;

typedef struct FxSlf271OrbitScratch {
    /* 0x0000 */ u8 pad0[0xE4];
    /* 0x00E4 */ Vec pts[32][7];
    /* 0x0B64 */ f32 size[32][7];
    /* 0x0EE4 */ u8 alpha[32];
} FxSlf271OrbitScratch;

typedef struct FxSlf271StrandsWork {
    /* 0x000 */ GameTexBuf* tex[3];
    /* 0x00C */ u8 padc[0x84 - 0xC];
    /* 0x084 */ Mtx mtx[2][6]; /* per beam, per target */
    /* 0x2C4 */ u8 pad2c4[0x714 - 0x2C4];
    /* 0x714 */ s32 prog_i[64];
    /* 0x814 */ s32 laps_i[64];
    /* 0x914 */ s32 speed_i;
    /* 0x918 */ s32 rate_i;
    /* 0x91C */ f32 strand_r;
    /* 0x920 */ f32 width_i;
    /* 0x924 */ u8 col_i[4];
} FxSlf271StrandsWork;

typedef struct FxSlf271StrandsScratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir[2][6];
    /* 0x00A8 */ f32 mag[2][6];
    /* 0x00D8 */ u8 padd8[0x28D4 - 0xD8];
    /* 0x28D4 */ Vec pts_i[64][11];
    /* 0x49D4 */ f32 size_i[64][11];
    /* 0x54D4 */ u8 alpha_i[64];
} FxSlf271StrandsScratch;

typedef struct FxSlf271DiscsWork {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x3C - 0x24];
    /* 0x03C */ Vec path[6];
    /* 0x084 */ u8 pad84[0x52C - 0x84];
    /* 0x52C */ Vec org[12];
    /* 0x5BC */ f32 r[12];
    /* 0x5EC */ f32 disc_scale;
    /* 0x5F0 */ s32 ph;
    /* 0x5F4 */ f32 amp;
    /* 0x5F8 */ s32 prog[12];
    /* 0x628 */ s32 speed;
    /* 0x62C */ s32 laps[12];
    /* 0x65C */ u8 col_a[4];
    /* 0x660 */ u8 col_b[4];
} FxSlf271DiscsWork;

typedef struct FxSlf271DiscsScratch {
    /* 0x0000 */ u8 pad0[0x1ECC];
    /* 0x1ECC */ f32 zr[12];
    /* 0x1EFC */ f32 sin_t[12][2][13];
    /* 0x23DC */ f32 cos_t[12][2][13];
    /* 0x28BC */ u8 alpha_a[12];
    /* 0x28C8 */ u8 alpha_b[12];
} FxSlf271DiscsScratch;

/*
 * The main part of z271 (+0x30C of the controller, 0x99C bytes; the fx_init_tex23_p1 state follows it, of which the
 * effect function only sets the target mask). FxSlfWork's fields at other offsets; the names follow fxslifer.h.
 */
typedef struct FxSlf271Work {
    /* 0x000 */ GameTexBuf* tex[4];
    /* 0x010 */ u8 pad10[4];
    /* 0x014 */ Vec src;     /* the source point of this frame */
    /* 0x020 */ s32 frame;
    /* 0x024 */ s32 stage;   /* 4..5 while the effect runs, 0xFFFE/0xFFFF while it ends, 0x10000 when it is over */
    /* 0x028 */ s32 w28;
    /* 0x02C */ f32 size;
    /* 0x030 */ s32 fade;    /* grows to 0x4000 at the end, which finishes the effect */
    /* 0x034 */ s32 rate_end;
    /* 0x038 */ s32 w38;
    /* 0x03C */ Vec path[6]; /* the target points (taken on the first frame) */
    /* 0x084 */ Mtx mtx[2][6]; /* per beam, per target */
    /* set O */
    /* 0x2C4 */ s32 prog_o[32];
    /* 0x344 */ s32 laps_o[32];
    /* 0x3C4 */ s32 rate_o;
    /* 0x3C8 */ s32 lag_o;
    /* 0x3CC */ f32 k_o;
    /* 0x3D0 */ f32 width_o;
    /* 0x3D4 */ u8 col_o[4];
    /* set S */
    /* 0x3D8 */ s32 prog_s[32];
    /* 0x458 */ s32 laps_s[32];
    /* 0x4D8 */ s32 rate_s;
    /* 0x4DC */ s32 lag_s;
    /* 0x4E0 */ f32 k_s;
    /* 0x4E4 */ f32 width_s;
    /* 0x4E8 */ u8 col_s[4];
    /* set R */
    /* 0x4EC */ Vec ctr[2];
    /* 0x504 */ f32 w504;
    /* 0x508 */ f32 w508;
    /* 0x50C */ f32 w50c;
    /* 0x510 */ s32 w510;
    /* 0x514 */ f32 w514;
    /* 0x518 */ s32 grow_r1;
    /* 0x51C */ s32 grow_r2;
    /* 0x520 */ s32 rate_r;
    /* 0x524 */ u8 col_ra[4];
    /* 0x528 */ u8 col_rb[4];
    /* set D */
    /* 0x52C */ Vec org_d[12];
    /* 0x5BC */ f32 r_d[12];
    /* 0x5EC */ f32 k_d;
    /* 0x5F0 */ s32 ph_d;
    /* 0x5F4 */ f32 amp_d;
    /* 0x5F8 */ s32 prog_d[12];
    /* 0x628 */ s32 rate_d;
    /* 0x62C */ s32 laps_d[12];
    /* 0x65C */ u8 col_da[4];
    /* 0x660 */ u8 col_db[4];
    /* 0x664 */ u8 pad664[0x6C4 - 0x664];
    /* 0x6C4 */ Vec a[2];    /* start of the two beams */
    /* 0x6DC */ Vec b[2];    /* end of the two beams */
    /* 0x6F4 */ u8 pad6f4[0x714 - 0x6F4];
    /* set I */
    /* 0x714 */ s32 prog_i[64];
    /* 0x814 */ s32 laps_i[64]; /* the update sets 1 (not a count) when a strand wraps */
    /* 0x914 */ s32 rate_i;
    /* 0x918 */ s32 lag_i;
    /* 0x91C */ f32 k_i;
    /* 0x920 */ f32 width_i;
    /* 0x924 */ u8 col_i[4];
    /* the helix and wave block (nothing draws it in z271) */
    /* 0x928 */ s32 burst_prog;
    /* 0x92C */ s32 burst_rate;
    /* 0x930 */ s16 burst_full;
    /* 0x932 */ u8 pad932[2];
    /* 0x934 */ s32 burst_fade;
    /* 0x938 */ s32 helix_spin;
    /* 0x93C */ f32 burst_base_size;
    /* 0x940 */ f32 w940;
    /* 0x944 */ f32 w944;
    /* 0x948 */ f32 burst_size;
    /* 0x94C */ s16 w94c[6];
    /* 0x958 */ u8 w958[4];
    /* 0x95C */ u8 w95c[4];
    /* 0x960 */ f32 w960;
    /* 0x964 */ f32 w964;
    /* 0x968 */ u8 w968[4];
    /* 0x96C */ u8 w96c[4];
    /* 0x970 */ s32 w970;
    /* 0x974 */ s32 stage3_prog;
    /* 0x978 */ s32 stage3_rate;
    /* the light */
    /* 0x97C */ s32 light_level;
    /* 0x980 */ s32 light_t;
    /* 0x984 */ s32 light_slot;
    /* 0x988 */ s32 light_type;
    /* 0x98C */ u8 light_rgb[4];
    /* 0x990 */ Vec light_pos;
} FxSlf271Work; /* size 0x99C */

/* The update's scratch: the source and first-frame target point, then per beam and target the direction and length. */
typedef struct FxSlf271Scratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir[2][6];
    /* 0x00A8 */ f32 mag[2][6];
    /* 0x00D8 */ u8 padd8[FX_SLF271_SCRATCH - 0xD8];
} FxSlf271Scratch;

static void fx_slf271_update(FxSlfCtl* ctl, s32 cmd, FxSlf271Work* w);
static void fx_orbit32_place_slf271(void* unused, FxSlf271OrbitWork* w, FxSlf271OrbitScratch* s);
static void fx_orbit32_draw_slf271(FxOrb64Ctl* host, FxSlf271OrbitWork* w, FxSlf271OrbitScratch* s);
static void fx_strands64_place_slf271(FxOrb64Ctl* ctl, FxSlf271StrandsWork* w, FxSlf271StrandsScratch* s);
static void fx_streams64_draw_slf271(FxOrb64Ctl* ctl, FxSlf271StrandsWork* w, FxSlf271StrandsScratch* s);
static void fx_discs12_place_slf271(void* unused, FxSlf271DiscsWork* w, FxSlf271DiscsScratch* s);
static void fx_discs12_draw_slf271(FxOrb64Ctl* host, FxSlf271DiscsWork* w, FxSlf271DiscsScratch* s);

#endif /* EFFECT_LIB_FXSLF271_H */
