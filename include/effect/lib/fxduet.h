/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The duet family (b124, b115, b126; src/effect/lib/duet): a relative of the volley family (fxvolley.h) with two or
 * three shots that fly from the attachment points of the first target to the second target. Each shot carries a
 * two-ring disc (fx_volley_disc_draw_r2), a trail of 64 motes and two rings that follow its disc; a glowing streak runs
 * along each of the shots' first lines; the impact adds the shared 128 spark pairs, 96 two-layer orbs and a point
 * light. FxDuetWork is the effect's work area (+0x30C of the controller), FxDuetScratch the per-frame scratch of the
 * step. The shared single parts (fx_streaks_place, fx_pairs128_*, fx_motes96_place, fx_orbs3_draw_r2,
 * fx_volley_disc_draw_r2) see the same areas through their own views.
 */
#ifndef EFFECT_LIB_FXDUET_H
#define EFFECT_LIB_FXDUET_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxDuetWork {
    /* 0x0000 */ GameTexBuf* tex[5];  /* streak, mote, ring, orb, orb glow */
    /* 0x0014 */ Vec cam[4];          /* camera eye and interest at the start, and the shaken copies */
    /* 0x0044 */ Vec pos[4];          /* start point of each shot */
    /* 0x0074 */ Vec dst;             /* the target point (the controller's dst) */
    /* 0x0080 */ Vec dir;             /* dst - pos[i] of the last shot aimed */
    /* 0x008C */ Mtx mtx[4];          /* aim matrix of each shot */
    /* 0x014C */ s32 w14c;
    /* 0x0150 */ s32 frame;
    /* 0x0154 */ s32 stage;           /* 5 impact, 0xFFFE streaks off, 0xFFFF fade-out, 0x10000 over */
    /* 0x0158 */ s32 count;           /* number of shots (2 or 3) */
    /* 0x015C */ s32 hit[4];          /* progress of each shot: 0..0x4000 flight, 0x4000..0x8000 impact */
    /* 0x016C */ s32 rate_fly;
    /* 0x0170 */ s32 rate_hit;
    /* 0x0174 */ f32 arc_r;
    /* 0x0178 */ f32 arc_h;           /* the disc dips by arc_h sin(2p) over the flight */
    /* 0x017C */ s32 on[4];           /* streak stage of each shot (counts up to 13); 0: the shot's motes are off */
    /* 0x018C */ Vec a[4];            /* streak start and end points (fx_streaks_place) */
    /* 0x01BC */ Vec b[4];
    /* 0x01EC */ u8 pad1ec[0x204 - 0x1EC];
    /* 0x0204 */ f32 strip_w;         /* width of the streak strip */
    /* 0x0208 */ f32 len_k;           /* streak length factor (fx_streaks_place) */
    /* 0x020C */ f32 glow_w;          /* size of the glow square at the streak's start */
    /* 0x0210 */ f32 grow_k;          /* both widths times grow_k from streak stage 2 on */
    /* 0x0214 */ s32 spin_s;
    /* 0x0218 */ u8 col_s[4];         /* streak colour; alpha: the streaks' full alpha */
    /* motes: 64 per shot */
    /* 0x021C */ Vec org_m[4][64];
    /* 0x0E1C */ s32 prog_m[4][64];
    /* 0x121C */ s16 kind_m[4][64];   /* 0 while the shot flies, 1 for motes restarted after it (other path) */
    /* 0x141C */ s32 rate_m;
    /* 0x1420 */ s32 acc_m;
    /* 0x1424 */ s32 m1424;
    /* 0x1428 */ s32 spin_m;
    /* 0x142C */ f32 ma_r;            /* kind 0: radius, size wobble, size base, size range */
    /* 0x1430 */ f32 ma_w;
    /* 0x1434 */ f32 m_size;
    /* 0x1438 */ f32 ma_s;
    /* 0x143C */ u8 col_m[4];         /* kind 0 colour; alpha: kind 0 full alpha */
    /* 0x1440 */ s32 m1440;
    /* 0x1444 */ s32 m1444;
    /* 0x1448 */ s32 m1448;
    /* 0x144C */ f32 mb_rise;         /* kind 1: rise, radius, size wobble, size range */
    /* 0x1450 */ f32 mb_r;
    /* 0x1454 */ f32 mb_w;
    /* 0x1458 */ f32 mb_s;
    /* 0x145C */ u8 col_mb[4];        /* alpha: kind 1 full alpha */
    /* 0x1460 */ u8 col1460[4];
    /* 0x1464 */ u8 pad1464[0x1494 - 0x1464];
    /* the discs (fx_volley_disc_draw_r2) */
    /* 0x1494 */ f32 size0;
    /* 0x1498 */ f32 size1;
    /* 0x149C */ f32 grow;
    /* 0x14A0 */ f32 flicker;
    /* 0x14A4 */ u8 col_in[4];
    /* 0x14A8 */ u8 col_mid[4];
    /* 0x14AC */ u8 col_out[4];
    /* rings: 2 per shot */
    /* 0x14B0 */ Vec org_r[4][2];
    /* 0x1510 */ s32 prog_r[4][2];
    /* 0x1530 */ s32 rate_r;
    /* 0x1534 */ s32 r1534;
    /* 0x1538 */ f32 r0;
    /* 0x153C */ f32 r1;
    /* 0x1540 */ f32 r2;
    /* 0x1544 */ f32 r3;
    /* 0x1548 */ f32 r4;
    /* 0x154C */ u8 col_r[4];
    /* sparks: 128 pairs */
    /* 0x1550 */ Vec start_p[128];
    /* 0x1B50 */ s32 prog_p[128];
    /* 0x1D50 */ s16 lap_p[128];
    /* 0x1E50 */ f32 f1e50;
    /* 0x1E54 */ s32 rate_p;
    /* 0x1E58 */ s32 acc_p;
    /* 0x1E5C */ s32 p1e5c;
    /* 0x1E60 */ s32 p1e60;
    /* 0x1E64 */ f32 p1e64;
    /* 0x1E68 */ f32 p1e68;
    /* 0x1E6C */ f32 p1e6c;
    /* 0x1E70 */ f32 p1e70;
    /* 0x1E74 */ u8 col_p[4];
    /* 0x1E78 */ f32 tex_w;
    /* 0x1E7C */ f32 tex_h;
    /* 0x1E80 */ s16 cell[4];
    /* orbs: 96 */
    /* 0x1E88 */ Vec start_o[96];
    /* 0x2308 */ s32 prog_o[96];
    /* 0x2488 */ s16 lap_o[96];
    /* 0x2548 */ s32 rate_o;
    /* 0x254C */ s32 acc_o;
    /* 0x2550 */ s32 o2550;
    /* 0x2554 */ s32 spin_o;
    /* 0x2558 */ f32 o2558;
    /* 0x255C */ f32 o255c;
    /* 0x2560 */ f32 o2560;
    /* 0x2564 */ f32 o2564;
    /* 0x2568 */ u8 col_o1[4];
    /* 0x256C */ u8 col_o2[4];
    /* the light */
    /* 0x2570 */ s32 light_ph;        /* 0 off, 1 rising, 2 falling */
    /* 0x2574 */ s32 light_lv;
    /* 0x2578 */ s32 light_slot;
    /* 0x257C */ s32 light_flags;
    /* 0x2580 */ u8 lcol[3];
    /* 0x2583 */ u8 pad2583;
    /* 0x2584 */ Vec light_pos;
} FxDuetWork; /* size 0x2590 */

/* The controller and the duet's work area (the module's _unresolved argument). */
typedef struct FxDuetTop {
    /* 0x0000 */ FxWaveCtl ctl;
    /* 0x02D0 */ u8 pad2d0[0x30C - 0x2D0];
    /* 0x030C */ FxDuetWork d;
} FxDuetTop;

typedef struct FxDuetStreak {
    /* 0x00 */ Vec p;
    /* 0x0C */ Vec v;
} FxDuetStreak;

typedef struct FxDuetScratch {
    /* 0x0000 */ f32 len[4];          /* distance from each shot's start to the target */
    /* 0x0010 */ FxDuetStreak streak[4];
    /* 0x0070 */ u8 alpha_s[4];
    /* 0x0074 */ Vec pos_m[4][64];
    /* 0x0C74 */ f32 size_m[4][64];
    /* 0x1074 */ u8 alpha_m[4][64];
    /* 0x1174 */ Vec pos[4];          /* disc centre of each shot, in the shot's frame */
    /* 0x11A4 */ f32 size[4][2];
    /* 0x11C4 */ u8 alpha_in[4][2];
    /* 0x11CC */ u8 alpha_rim[4][2];
    /* 0x11D4 */ Vec pos_r[4][2];
    /* 0x1234 */ f32 size_r[4][2];
    /* 0x1254 */ u8 alpha_r[4][2];
    /* 0x125C */ Vec pts_p[128][2];
    /* 0x1E5C */ f32 size_p[128];
    /* 0x205C */ u8 alpha_p[128];
    /* 0x20DC */ Vec pos_o[96];
    /* 0x255C */ f32 size_o[96];
    /* 0x26DC */ u8 alpha_o1[96];
    /* 0x273C */ u8 alpha_o2[96];
} FxDuetScratch; /* size 0x279C */

struct FxStreaksWork;
struct FxStreaksScratch;
struct FxPairs128Work_fxpairs128placer2;
struct FxPairs128Scratch_fxpairs128placer2;
struct FxMotes96Work;
struct FxMotes96Scratch;
struct FxVolleyWork_fxvolleydiscdrawr2;
struct FxVolleyScratch_fxvolleydiscdrawr2;
struct FxPairs128DrawWork_fxpairs128drawr4;
struct FxPairs128DrawScratch_fxpairs128drawr4;
struct FxPairs128DrawWork_fxpairs128drawr7;
struct FxPairs128DrawScratch_fxpairs128drawr7;
struct FxOrbs3Work_fxorbs3drawr2;
struct FxOrbs3Scratch_fxorbs3drawr2;

static void fx_duet_place(FxWaveCtl* ctl, FxDuetWork* w, FxDuetScratch* sc);
static void fx_duet_rings_place(FxWaveCtl* ctl, FxDuetWork* w, FxDuetScratch* sc);
static void fx_duet_motes_place(FxWaveCtl* ctl, FxDuetWork* w, FxDuetScratch* sc);
static void fx_duet_motes_draw(FxWaveCtl* ctl, FxDuetWork* w, FxDuetScratch* sc);
static void fx_duet_streaks_draw(FxWaveCtl* ctl, FxDuetWork* w, FxDuetScratch* sc);
static void fx_streaks_place(void* unused, struct FxStreaksWork* w, struct FxStreaksScratch* s);
static void fx_pairs128_place_r2(void* unused, struct FxPairs128Work_fxpairs128placer2* w,
    struct FxPairs128Scratch_fxpairs128placer2* s);
static void fx_motes96_place(void* unused, struct FxMotes96Work* w, struct FxMotes96Scratch* s);
static void fx_volley_disc_draw_r2(FxWaveCtl* ctl, struct FxVolleyWork_fxvolleydiscdrawr2* w,
    struct FxVolleyScratch_fxvolleydiscdrawr2* sc);
static void fx_orbs3_draw_r2(FxOrbView* view3d, struct FxOrbs3Work_fxorbs3drawr2* w, struct FxOrbs3Scratch_fxorbs3drawr2* s);

#endif /* EFFECT_LIB_FXDUET_H */
