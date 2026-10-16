/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The scr80 family (b027, b028; src/effect/lib/scr80): a relative of the b032 family's screen-space effect
 * (FxScrMeshTop in fxmesh.h) with 80 bands instead of 64 (every field after them sits 0x80 bytes further on), a sixth
 * texture where the b032 family keeps its sort depth, and a point light at the destination (its position at the end of
 * the work area). The shared single parts (fx_mb_draw_r2, fx_model8_mtx_r3, fx_fnscreen_draw_r2, fx_swarm128_*,
 * fx_orbit64b_place_r2, fx_helix64_place, fx_wave_pair, fx_disc_draw, fx_sparks128_draw, fx_disc_tables_place) see
 * the same area through their own views. Member names follow FxScrMeshTop (their numbers are its offsets).
 */
#ifndef EFFECT_LIB_FXSCR80_H
#define EFFECT_LIB_FXSCR80_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxScr80Top {
    /* 0x0000 */ GameTexBuf* tex[6];
    /* 0x0018 */ Vec src;
    /* 0x0024 */ Vec dst;
    /* 0x0030 */ Vec dir;
    /* 0x003C */ s32 w3c;
    /* 0x0040 */ s32 tick;
    /* 0x0044 */ s32 stage;
    /* 0x0048 */ Vec ctr;
    /* 0x0054 */ s32 k54;
    /* 0x0058 */ s32 k58;
    /* 0x005C */ f32 k5c;
    /* 0x0060 */ f32 k60;
    /* 0x0064 */ Vec pt;
    /* 0x0070 */ f32 k70;
    /* 0x0074 */ f32 k74;
    /* 0x0078 */ s32 k78;
    /* 0x007C */ f32 k7c;
    /* 0x0080 */ s32 a80;
    /* 0x0084 */ s32 r84;
    /* 0x0088 */ u8 ca[4];
    /* 0x008C */ u8 cb[4];
    /* 0x0090 */ s32 a90;
    /* 0x0094 */ s32 r94;
    /* 0x0098 */ s16 f98;
    /* 0x009A */ s16 k9a;
    /* 0x009C */ s32 a9c;
    /* 0x00A0 */ s32 ka0;
    /* 0x00A4 */ f32 ka4;
    /* 0x00A8 */ f32 ka8;
    /* 0x00AC */ f32 kac;
    /* 0x00B0 */ f32 kb0;
    /* 0x00B4 */ s16 hb4[6];
    /* 0x00C0 */ u8 cc0[8];
    /* 0x00C8 */ s32 kc8;
    /* 0x00CC */ Mtx mtx;
    /* 0x00FC */ s32 fc;
    /* 0x0100 */ s32 rfc;
    /* 0x0104 */ s32 a104;
    /* 0x0108 */ s32 r108;
    /* 0x010C */ u8 pad10c[0x220C - 0x10C];
    /* 0x220C */ s32 k220c;
    /* 0x2210 */ f32 k2210;
    /* 0x2214 */ f32 k2214;
    /* 0x2218 */ s32 a2218;
    /* 0x221C */ s32 lim221c;
    /* 0x2220 */ s32 lim2220;
    /* 0x2224 */ s32 k2224;
    /* 0x2228 */ s32 r2228;
    /* 0x222C */ s32 r222c;
    /* 0x2230 */ s32 k2230;
    /* 0x2234 */ u8 rgb[4];
    /* 0x2238 */ u8 alpha[17];
    /* 0x2249 */ u8 pad2249[0x224C - 0x2249];
    /* 0x224C */ s32 pb[80];
    /* 0x238C */ s32 lapb[80];
    /* 0x24CC */ s32 rate_b;
    /* 0x24D0 */ s32 k2450;
    /* 0x24D4 */ f32 k2454;
    /* 0x24D8 */ f32 k2458;
    /* 0x24DC */ u8 c245c[4];
    /* 0x24E0 */ s32 flag;
    /* 0x24E4 */ u8 pad24e4[0x2664 - 0x24E4];
    /* 0x2664 */ Vec posd[8];
    /* 0x26C4 */ Vec tb1[2][25];
    /* 0x291C */ Vec tb2[2][25];
    /* 0x2B74 */ s32 pd[8];
    /* 0x2B94 */ s32 rate_d;
    /* 0x2B98 */ u8 cd[8];
    /* 0x2BA0 */ s32 k2b20;
    /* 0x2BA4 */ s32 k2b24;
    /* 0x2BA8 */ s32 k2b28;
    /* 0x2BAC */ s32 k2b2c;
    /* 0x2BB0 */ u8 ce[8];
    /* 0x2BB8 */ Vec sel[2];
    /* 0x2BD0 */ Vec posa[128];
    /* 0x31D0 */ s32 pa[128];
    /* 0x33D0 */ s16 lapa[128];
    /* 0x34D0 */ f32 f3450;
    /* 0x34D4 */ s32 flag_a;
    /* 0x34D8 */ s32 rate_a;
    /* 0x34DC */ s32 step_a;
    /* 0x34E0 */ s32 k3460;
    /* 0x34E4 */ s32 k3464;
    /* 0x34E8 */ f32 f3468;
    /* 0x34EC */ f32 f346c;
    /* 0x34F0 */ f32 f3470;
    /* 0x34F4 */ f32 f3474;
    /* 0x34F8 */ u8 c3478[4];
    /* 0x34FC */ s32 k347c;
    /* 0x3500 */ f32 f3480;
    /* 0x3504 */ f32 f3484;
    /* 0x3508 */ s16 h3488[16];
    /* 0x3528 */ Vec posc[128];
    /* 0x3B28 */ s32 pc[128];
    /* 0x3D28 */ s16 lapc[128];
    /* 0x3E28 */ f32 f3da8;
    /* 0x3E2C */ s32 flag_c;
    /* 0x3E30 */ s32 rate_c;
    /* 0x3E34 */ s32 step_c;
    /* 0x3E38 */ s32 k3db8;
    /* 0x3E3C */ s32 k3dbc;
    /* 0x3E40 */ f32 f3dc0;
    /* 0x3E44 */ f32 f3dc4;
    /* 0x3E48 */ f32 f3dc8;
    /* 0x3E4C */ f32 f3dcc;
    /* 0x3E50 */ f32 f3dd0;
    /* 0x3E54 */ f32 f3dd4;
    /* 0x3E58 */ u8 c3dd8[4];
    /* 0x3E5C */ s32 k3ddc;
    /* 0x3E60 */ f32 f3de0;
    /* 0x3E64 */ f32 f3de4;
    /* 0x3E68 */ s16 h3de8[16];
    /* 0x3E88 */ s32 light_ph;
    /* 0x3E8C */ s32 light_lv;
    /* 0x3E90 */ s32 light_slot;
    /* 0x3E94 */ s32 light_flags;
    /* 0x3E98 */ u8 lcol[4];
    /* 0x3E9C */ Vec light_pos;
} FxScr80Top; /* size 0x3EA8 */

/* The step's scratch: the length of the line and the trail head, then the parts' own areas. */
typedef struct FxScr80Scratch {
    /* 0x0000 */ f32 len;
    /* 0x0004 */ Vec head;
    /* 0x0010 */ u8 rest[0x3FB0 - 0x10];
} FxScr80Scratch;

#endif /* EFFECT_LIB_FXSCR80_H */
