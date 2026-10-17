/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * z088's path funnel (the first part of its work area, +0x30C of the controller, 0x254 bytes; src/effect/lib/funnel/
 * fx_fnp_init_z088.inc): the z068 family's funnel (FxFnPInitWork in fx_fnp_init_p1.inc) with another head: the frame and
 * stage counters sit at +0x44, the second mask's attachment points at +0x54, three of the first target's attachment
 * points at +0xEC, and everything from the band settings on is 0x2C further on. Only the fields the start writes are
 * named so far (the update, fn_24_21A8, has no C yet).
 */
#ifndef EFFECT_LIB_FXFNP88_H
#define EFFECT_LIB_FXFNP88_H

#include <dolphin/types.h>

typedef struct FxFnPWork_z088 {
    /* 0x000 */ GameTexBuf* tex[3];
    /* 0x00C */ u8 padC[0x44 - 0xC];
    /* 0x044 */ s32 frame;
    /* 0x048 */ s32 stage;
    /* 0x04C */ s32 k4c;
    /* 0x050 */ f32 k50;
    /* 0x054 */ Vec path[6];
    /* 0x09C */ Vec b;
    /* 0x0A8 */ s32 cnt;
    /* 0x0AC */ s32 cnt2;
    /* 0x0B0 */ s32 t;
    /* 0x0B4 */ s32 moving;
    /* 0x0B8 */ s32 seg;
    /* 0x0BC */ s32 rate;
    /* 0x0C0 */ u8 padC0[0xCC - 0xC0];
    /* 0x0CC */ Vec dir;
    /* 0x0D8 */ Vec src;
    /* 0x0E4 */ s32 ke4;
    /* 0x0E8 */ s32 ke8;
    /* 0x0EC */ Vec att[3];
    /* 0x110 */ f32 fE4;
    /* 0x114 */ s32 nE8;
    /* 0x118 */ s32 nEC;
    /* 0x11C */ s32 nF0;
    /* 0x120 */ s32 nF4;
    /* 0x124 */ s32 nF8;
    /* 0x128 */ s32 nFC;
    /* 0x12C */ s32 n100;
    /* 0x130 */ f32 f104;
    /* 0x134 */ f32 f108;
    /* 0x138 */ f32 f10C;
    /* 0x13C */ f32 f110;
    /* 0x140 */ u8 c114[8];
    /* 0x148 */ s32 n11C;
    /* 0x14C */ s32 n120;
    /* 0x150 */ s32 n124;
    /* 0x154 */ f32 f128;
    /* 0x158 */ f32 f12C;
    /* 0x15C */ f32 f130;
    /* 0x160 */ s16 h134[6];
    /* 0x16C */ u8 c140[8];
    /* 0x174 */ f32 f148;
    /* 0x178 */ f32 f14C;
    /* 0x17C */ f32 f150;
    /* 0x180 */ s16 h154[6];
    /* 0x18C */ u8 c160[8];
    /* 0x194 */ s32 n168[2];
    /* 0x19C */ s32 n170;
    /* 0x1A0 */ s32 n174[2];
    /* 0x1A8 */ s32 n17C;
    /* 0x1AC */ s32 n180;
    /* 0x1B0 */ f32 f184;
    /* 0x1B4 */ f32 f188;
    /* 0x1B8 */ f32 f18C;
    /* 0x1BC */ f32 f190[2];
    /* 0x1C4 */ f32 f198[2];
    /* 0x1CC */ f32 f1A0[2];
    /* 0x1D4 */ u8 cc[6][2];
    /* 0x1E0 */ u8 b1B4;
    /* 0x1E1 */ u8 b1B5;
    /* 0x1E2 */ s16 h1B6[6];
    /* 0x1EE */ u8 pad1EE[2];
    /* 0x1F0 */ f32 f1C4;
    /* 0x1F4 */ f32 f1C8;
    /* 0x1F8 */ u8 c1CC[7][5];       /* seven colour rows of five */
    /* 0x21B */ u8 pad21B;
    /* 0x21C */ s32 n1F0;
    /* 0x220 */ s32 n1F4[5];
    /* 0x234 */ s32 n208;
    /* 0x238 */ s32 n20C;
    /* 0x23C */ s32 n210;
    /* 0x240 */ s32 n214;
    /* 0x244 */ u8 lcol[3];
    /* 0x247 */ u8 pad247;
    /* 0x248 */ Vec light_pos;
} FxFnPWork_z088; /* size 0x254 */

#endif /* EFFECT_LIB_FXFNP88_H */
