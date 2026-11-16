/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "surge" effects of the b123 family (b129, b132; b123 adds a second part; src/effect/lib/surge): one work area at
 * +0x30C of the controller that holds a single streak from the first target's attachment point 0 towards point 1
 * (fx_streak1_place), 128 sparks that spiral up from the source and turn into a second kind once the effect closes, 12
 * rings of 16 glow sprites and 12 x 96 strip pairs that burst round the target (restarted while the effect runs), four
 * travelling pulses from the source to the target (fx_pulses4_step) and a light. The camera's eye and interest are
 * saved at the start and written back every frame until the effect is over. The stage counter (+0x0C) is pushed to
 * 0xFFFE (no more restarts) and 0xFFFF (fade-out) by the module; 0x10000 means over.
 */
#ifndef EFFECT_LIB_FXSURGE_H
#define EFFECT_LIB_FXSURGE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxSurgeWork {
    /* 0x0000 */ GameTexBuf* tex[3];  /* sprite glow, ring glow, strip */
    /* 0x000C */ s32 stage;
    /* 0x0010 */ s32 k10;
    /* 0x0014 */ s32 frame;
    /* 0x0018 */ Vec src;
    /* 0x0024 */ Vec dst;
    /* 0x0030 */ Vec cam_eye;         /* camera saved at the start (cam_get_eye) */
    /* 0x003C */ Vec cam_at;          /* (cam_get_interest) */
    /* 0x0048 */ u8 pad48[0x60 - 0x48];
    /* 0x0060 */ Vec sa;              /* streak end points (attachment points 1 and 0 of the first target) */
    /* 0x006C */ Vec sb;
    /* 0x0078 */ u8 pad78[0x90 - 0x78];
    /* 0x0090 */ f32 width;             /* streak sprite size */
    /* 0x0094 */ f32 k94;             /* streak length factor */
    /* 0x0098 */ f32 glow_width;             /* streak strip width */
    /* 0x009C */ f32 flicker_scale;             /* factor on odd frames */
    /* 0x00A0 */ s32 streak_spin;
    /* 0x00A4 */ u8 streak_color[4];
    /* 0x00A8 */ Vec start[128];
    /* 0x06A8 */ s32 prog[128];
    /* 0x08A8 */ s16 kind[128];
    /* 0x09A8 */ s32 rate;
    /* 0x09AC */ s32 rate_f;          /* progress += rate + rate_f * frame for the first kind */
    /* 0x09B0 */ s32 k9B0;
    /* 0x09B4 */ s32 spin;
    /* 0x09B8 */ f32 rad1;
    /* 0x09BC */ f32 wob1;
    /* 0x09C0 */ f32 size0;
    /* 0x09C4 */ f32 size1;
    /* 0x09C8 */ u8 col1[3];
    /* 0x09CB */ u8 amax1;
    /* 0x09CC */ s32 k9CC;
    /* 0x09D0 */ s32 k9D0;
    /* 0x09D4 */ s32 k9D4;
    /* 0x09D8 */ f32 rise2;
    /* 0x09DC */ f32 rad2;
    /* 0x09E0 */ f32 wob2;
    /* 0x09E4 */ f32 size2;
    /* 0x09E8 */ u8 col2[3];
    /* 0x09EB */ u8 amax2;
    /* 0x09EC */ Vec ctr[12];         /* burst centres */
    /* 0x0A7C */ s32 seed[12];
    /* 0x0AAC */ s32 rprog[12][16];
    /* 0x0DAC */ s32 rrate;
    /* 0x0DB0 */ s32 kDB0;
    /* 0x0DB4 */ s32 rspin;
    /* 0x0DB8 */ f32 rrad;
    /* 0x0DBC */ f32 rrad2;
    /* 0x0DC0 */ f32 rwob;
    /* 0x0DC4 */ f32 rsize;
    /* 0x0DC8 */ u8 rcol[3];
    /* 0x0DCB */ u8 ramax;
    /* 0x0DCC */ u8 rcol2[3];
    /* 0x0DCF */ u8 ramax2;
    /* 0x0DD0 */ s32 gprog[12][96];
    /* 0x1FD0 */ s32 grate;
    /* 0x1FD4 */ s32 k1FD4;
    /* 0x1FD8 */ s32 k1FD8;
    /* 0x1FDC */ s32 glag;            /* progress lag of a strip's second point */
    /* 0x1FE0 */ f32 grad;
    /* 0x1FE4 */ f32 gwob;
    /* 0x1FE8 */ f32 gsize;
    /* 0x1FEC */ u8 gcol[3];
    /* 0x1FEF */ u8 gamax;
    /* 0x1FF0 */ s16 pprog[4];
    /* 0x1FF8 */ Vec pstart[4];
    /* 0x2028 */ Vec pend[4];
    /* 0x2058 */ s16 pflag;
    /* 0x205A */ u8 pad205a[2];
    /* 0x205C */ f32 pw0;             /* pulse strip widths */
    /* 0x2060 */ f32 pw1;
    /* 0x2064 */ f32 pk;
    /* 0x2068 */ s16 prate;
    /* 0x206A */ s16 plap;
    /* 0x206C */ u8 pad206c[0x2074 - 0x206C];
    /* 0x2074 */ s32 light_state;     /* 1 rising, 2 falling */
    /* 0x2078 */ s32 light_lv;
    /* 0x207C */ s32 light_slot;
    /* 0x2080 */ s32 light_flags;
    /* 0x2084 */ u8 lcol[3];
    /* 0x2087 */ u8 pad2087;
    /* 0x2088 */ Vec light_pos;
} FxSurgeWork; /* size 0x2094 */

typedef struct FxSurgeScratch {
    /* 0x0000 */ Vec sp;              /* streak (fx_streak1_place) */
    /* 0x000C */ Vec sv;
    /* 0x0018 */ Vec pts[128];
    /* 0x0618 */ f32 size[128];
    /* 0x0818 */ u8 pad818[0x200];
    /* 0x0A18 */ u8 alpha[128];
    /* 0x0A98 */ Vec rpts[12][16];
    /* 0x1398 */ f32 rsize[12][16];
    /* 0x1698 */ u8 ralpha[12][16];
    /* 0x1758 */ u8 ralpha2[12][16];
    /* 0x1818 */ Vec gpts[12][96][2];
    /* 0x8418 */ f32 gsize[12][96];
    /* 0x9618 */ u8 galpha[12][96];
} FxSurgeScratch;

#endif /* EFFECT_LIB_FXSURGE_H */
