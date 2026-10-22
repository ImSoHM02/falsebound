/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The surge of z151 (src/effect/lib/surge16/): the b123 family's surge (fxsurge.h) with a longer head (the camera copies,
 * the attachment points of the second mask as a path, a point that walks along that path) and 16 bursts instead of 12.
 * From `start` on the work area is FxSurgeWork's moved by 0x78, the burst arrays grown to 16.
 */
#ifndef EFFECT_LIB_FXSURGE16_H
#define EFFECT_LIB_FXSURGE16_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxSurge16Work {
    /* 0x0000 */ GameTexBuf* tex[3];  /* sprite glow, ring glow, strip */
    /* 0x000C */ s32 stage;
    /* 0x0010 */ s32 k10;
    /* 0x0014 */ s32 frame;
    /* 0x0018 */ Vec cam_eye;         /* camera saved at the start (cam_get_eye) */
    /* 0x0024 */ Vec cam_at;          /* (cam_get_interest) */
    /* 0x0030 */ Vec shake_eye;       /* shaken copies written back while the camera bobs */
    /* 0x003C */ Vec shake_at;
    /* 0x0048 */ Vec path[6];         /* attachment point 0 of each model of the second mask */
    /* 0x0090 */ Vec dst;             /* the point walking along the path */
    /* 0x009C */ s32 seg_n;           /* path points reached by the slow walker */
    /* 0x00A0 */ s32 seg_prog;
    /* 0x00A4 */ s32 walk;            /* progress inside the current path segment */
    /* 0x00A8 */ s32 moving;          /* set by the module from frame 0x50 */
    /* 0x00AC */ s32 seg;             /* current path segment */
    /* 0x00B0 */ s32 walk_rate;
    /* 0x00B4 */ Vec src2;            /* source point (copy) */
    /* 0x00C0 */ Vec dir;             /* the controller's direction at the start */
    /* 0x00CC */ Vec src;
    /* 0x00D8 */ Vec sa;              /* streak end points (attachment points 1 and 0 of the first target) */
    /* 0x00E4 */ Vec sb;
    /* 0x00F0 */ u8 padF0[0x108 - 0xF0];
    /* 0x0108 */ f32 k90;             /* streak sprite size */
    /* 0x010C */ f32 k94;             /* streak length factor */
    /* 0x0110 */ f32 k98;             /* streak strip width */
    /* 0x0114 */ f32 k9C;             /* factor on odd frames */
    /* 0x0118 */ s32 spinA0;
    /* 0x011C */ u8 colA4[4];
    /* 0x0120 */ Vec start[128];
    /* 0x0720 */ s32 prog[128];
    /* 0x0920 */ s16 kind[128];
    /* 0x0A20 */ s32 rate;
    /* 0x0A24 */ s32 rate_f;          /* progress += rate + rate_f * frame for the first kind */
    /* 0x0A28 */ s32 k9B0;
    /* 0x0A2C */ s32 spin;
    /* 0x0A30 */ f32 rad1;
    /* 0x0A34 */ f32 wob1;
    /* 0x0A38 */ f32 size0;
    /* 0x0A3C */ f32 size1;
    /* 0x0A40 */ u8 col1[3];
    /* 0x0A43 */ u8 amax1;
    /* 0x0A44 */ s32 k9CC;
    /* 0x0A48 */ s32 k9D0;
    /* 0x0A4C */ s32 k9D4;
    /* 0x0A50 */ f32 rise2;
    /* 0x0A54 */ f32 rad2;
    /* 0x0A58 */ f32 wob2;
    /* 0x0A5C */ f32 size2;
    /* 0x0A60 */ u8 col2[3];
    /* 0x0A63 */ u8 amax2;
    /* 0x0A64 */ Vec ctr[16];         /* burst centres */
    /* 0x0B24 */ s32 seed[16];
    /* 0x0B64 */ s32 rprog[16][16];
    /* 0x0F64 */ s32 rrate;
    /* 0x0F68 */ s32 kDB0;
    /* 0x0F6C */ s32 rspin;
    /* 0x0F70 */ f32 rrad;
    /* 0x0F74 */ f32 rrad2;
    /* 0x0F78 */ f32 rwob;
    /* 0x0F7C */ f32 rsize;
    /* 0x0F80 */ u8 rcol[3];
    /* 0x0F83 */ u8 ramax;
    /* 0x0F84 */ u8 rcol2[3];
    /* 0x0F87 */ u8 ramax2;
    /* 0x0F88 */ s32 gprog[16][96];
    /* 0x2788 */ s32 grate;
    /* 0x278C */ s32 k1FD4;
    /* 0x2790 */ s32 k1FD8;
    /* 0x2794 */ s32 glag;            /* progress lag of a strip's second point */
    /* 0x2798 */ f32 grad;
    /* 0x279C */ f32 gwob;
    /* 0x27A0 */ f32 gsize;
    /* 0x27A4 */ u8 gcol[3];
    /* 0x27A7 */ u8 gamax;
    /* 0x27A8 */ s16 pprog[4];
    /* 0x27B0 */ Vec pstart[4];
    /* 0x27E0 */ Vec pend[4];
    /* 0x2810 */ s16 pflag;
    /* 0x2812 */ u8 pad2812[2];
    /* 0x2814 */ f32 pw0;             /* pulse strip widths */
    /* 0x2818 */ f32 pw1;
    /* 0x281C */ f32 pk;
    /* 0x2820 */ s16 prate;
    /* 0x2822 */ s16 plap;
    /* 0x2824 */ u8 pad2824[0x282C - 0x2824];
    /* 0x282C */ s32 light_state;     /* 1 rising, 2 falling */
    /* 0x2830 */ s32 light_lv;
    /* 0x2834 */ s32 light_slot;
    /* 0x2838 */ s32 light_flags;
    /* 0x283C */ u8 lcol[3];
    /* 0x283F */ u8 pad283F;
    /* 0x2840 */ Vec light_pos;
} FxSurge16Work; /* size 0x284C */

/* The step's stack scratch: FxSurgeScratch with 16 bursts. */
typedef struct FxSurge16Scratch {
    /* 0x0000 */ Vec sp;              /* streak (fx_streak1_place_r1) */
    /* 0x000C */ Vec sv;
    /* 0x0018 */ Vec pts[128];
    /* 0x0618 */ f32 size[128];
    /* 0x0818 */ u8 pad818[0x200];
    /* 0x0A18 */ u8 alpha[128];
    /* 0x0A98 */ Vec rpts[16][16];
    /* 0x1698 */ f32 rsize[16][16];
    /* 0x1A98 */ u8 ralpha[16][16];
    /* 0x1B98 */ u8 ralpha2[16][16];
    /* 0x1C98 */ Vec gpts[16][96][2];
    /* 0xAC98 */ f32 gsize[16][96];
    /* 0xC498 */ u8 galpha[16][96];
} FxSurge16Scratch; /* size 0xCA98 */

/* Bodies the step calls that sit after it in the module (file-scope tags: see fxosb.h). */
struct FxSurgeWork_fxsurgesparksplacer1;
struct FxStreak1Work_fxstreak1placer1;
struct FxStreak1Scratch_fxstreak1placer1;
struct FxSurgeWork_fxsurgestreakdrawr1;
struct FxPulses4Work_fxpulses4stepr1;
struct FxSurgeWork_fxsurgepulsesdrawr1;
static void fx_surge_sparks_place_r1(FxWaveCtl* ctl, struct FxSurgeWork_fxsurgesparksplacer1* w, FxSurgeScratch* s);
static void fx_streak1_place_r1(void* unused, struct FxStreak1Work_fxstreak1placer1* w, struct FxStreak1Scratch_fxstreak1placer1* s);
static void fx_surge_streak_draw_r1(FxWaveHost230* host, struct FxSurgeWork_fxsurgestreakdrawr1* w, FxSurgeScratch* s);
static void fx_pulses4_step_r1(void* unused, struct FxPulses4Work_fxpulses4stepr1* w, void* scratch);
static void fx_surge_pulses_draw_r1(FxWaveHost230* host, struct FxSurgeWork_fxsurgepulsesdrawr1* w, FxSurgeScratch* s);
static void fx_surge16_sparks_draw(FxWaveHost230* host, FxSurge16Work* w, FxSurge16Scratch* s);
static void fx_surge16_bursts_place(FxWaveCtl* ctl, FxSurge16Work* w, FxSurge16Scratch* s);
static void fx_surge16_bursts_draw(FxWaveHost230* host, FxSurge16Work* w, FxSurge16Scratch* s);

#endif /* EFFECT_LIB_FXSURGE16_H */
