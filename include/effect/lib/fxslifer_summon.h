/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * Module b178 (src/effect/b178.c, src/effect/lib/slifer_summon/): one work area at +0x30C of the controller with
 *  - a 30 x 30 field of pulsing sprites on a plane round the target (fx_b178_field_step / _draw), dropped to
 *    y = -1200 at frame 0x1D;
 *  - 192 sparks that rise from the second target and spiral out (fx_b178_sparks_place / _draw);
 *  - 40 orbiting streams round points that circle the target (fx_b178_orbit_place, fx_orbit64_draw_n1).
 * Many words are set by the start and stepped by the step but read by nothing in the module (named kXXXX).
 * Not a file image (built by the start).
 */
#ifndef EFFECT_LIB_FXSLIFER_SUMMON_H
#define EFFECT_LIB_FXSLIFER_SUMMON_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct B178Work {
    /* 0x0000 */ GameTexBuf* tex[6];      /* bank 4: 0x25, 0x12, 0x3A (sparks), 0x2D, 0x24 (streams), 1 (field) */
    /* 0x0018 */ u8 pad18[4];
    /* 0x001C */ Vec src;                 /* the controller's second end point, every frame (the sparks' origin) */
    /* 0x0028 */ Vec dst;                 /* the controller's target point, every frame */
    /* 0x0034 */ Vec src2;
    /* 0x0040 */ u8 pad40[0xC];
    /* 0x004C */ s32 k4c;
    /* 0x0050 */ s32 frame;
    /* 0x0054 */ s32 stage;               /* 0..; 10 from frame 0x3F, 0x10000 when done */
    /* 0x0058 */ Vec src3;
    /* 0x0064 */ s32 k64;
    /* 0x0068 */ s32 k68;
    /* 0x006C */ f32 k6c;
    /* 0x0070 */ f32 k70;
    /* 0x0074 */ s32 k74;
    /* 0x0078 */ s32 k78;
    /* 0x007C */ u8 pad7C[0xC];
    /* 0x0088 */ s32 target;              /* the second target (effect_get_arg_b), written every frame */
    /* 0x008C */ u8 pad8C[0xC];
    /* 0x0098 */ s32 turn_rate;                 /* added to turn_angle every frame from stage 10 */
    /* 0x009C */ u8 pad9C[0xC];
    /* 0x00A8 */ f32 kA8[8];
    /* 0x00C8 */ f32 kC8;
    /* 0x00CC */ f32 kCC;
    /* 0x00D0 */ s32 level_rate;                 /* rate of level */
    /* 0x00D4 */ f32 kD4;
    /* 0x00D8 */ f32 kD8;
    /* 0x00DC */ s32 kDC[8];
    /* 0x00FC */ f32 kFC;
    /* 0x0100 */ f32 k100;
    /* 0x0104 */ s32 turn_angle;
    /* 0x0108 */ u8 k108[4];
    /* 0x010C */ u8 k10c;
    /* 0x010D */ u8 pad10D[3];
    /* 0x0110 */ s32 level;                /* 0..0x4000 from stage 10; back to 0 at stage 0xFFFF, then stage 0x10000 */
    /* 0x0114 */ Vec field[30][30];       /* field sprite positions (relative to the target) */
    /* 0x2B44 */ f32 fsize[30][30];
    /* 0x3954 */ s32 fphase[30][30];
    /* 0x4764 */ s32 fprog;               /* field fade-in progress */
    /* 0x4768 */ s32 frate;
    /* 0x476C */ u8 fcol[3];
    /* 0x476F */ s8 famax;                /* read signed by the step */
    /* 0x4770 */ s32 k4770;
    /* 0x4774 */ u8 pad4774[0x47A4 - 0x4774];
    /* 0x47A4 */ s32 fhold;
    /* 0x47A8 */ s32 fhold_rate;
    /* 0x47AC */ s32 ffade;
    /* 0x47B0 */ s32 ffade_rate;
    /* 0x47B4 */ s32 fgrow;
    /* 0x47B8 */ s32 fgrow_rate;
    /* 0x47BC */ u8 pad47BC[0x68BC - 0x47BC];
    /* 0x68BC */ s32 k68bc;
    /* 0x68C0 */ f32 k68c0;
    /* 0x68C4 */ f32 k68c4;
    /* 0x68C8 */ s32 k68c8;
    /* 0x68CC */ s32 k68cc;
    /* 0x68D0 */ s32 k68d0;
    /* 0x68D4 */ s32 k68d4;
    /* 0x68D8 */ s32 k68d8;
    /* 0x68DC */ s32 k68dc;
    /* 0x68E0 */ s32 k68e0;
    /* 0x68E4 */ u8 k68e4[4];
    /* 0x68E8 */ u8 ramp[17];             /* [3] of k68e4 for 8 entries, then down to 0 in eighths */
    /* 0x68F9 */ u8 pad68F9[3];
    /* 0x68FC */ s32 oprog[40];           /* orbiting streams */
    /* 0x699C */ s32 olaps[40];
    /* 0x6A3C */ s32 orate;
    /* 0x6A40 */ s32 olag;
    /* 0x6A44 */ f32 orad;
    /* 0x6A48 */ f32 owidth;
    /* 0x6A4C */ u8 ocol[4];
    /* 0x6A50 */ Vec spos[192];           /* spark origins (the source while the spark's progress is 0) */
    /* 0x7350 */ s32 sprog[192];
    /* 0x7650 */ s16 sflag[192];          /* non-zero: the spiral radius is scaled by srad3 */
    /* 0x77D0 */ f32 k77d0;
    /* 0x77D4 */ s32 k77d4;
    /* 0x77D8 */ s32 srate;
    /* 0x77DC */ s32 k77dc;
    /* 0x77E0 */ s32 sturn;               /* spiral turn per frame */
    /* 0x77E4 */ s32 sspin;               /* sprite turn per frame */
    /* 0x77E8 */ f32 srad0;
    /* 0x77EC */ f32 srad1;
    /* 0x77F0 */ f32 srad3;
    /* 0x77F4 */ f32 ssize0;
    /* 0x77F8 */ f32 ssize1;
    /* 0x77FC */ f32 ssize2;
    /* 0x7800 */ u8 scol[4];              /* [3]: alpha */
    /* 0x7804 */ s32 sfade;               /* adds (0x80 - alpha) * sfade / 0x4000 to the alpha */
    /* 0x7808 */ s32 sfrate;
    /* 0x780C */ s32 k780c;
    /* 0x7810 */ f32 k7810;
    /* 0x7814 */ f32 k7814;
    /* 0x7818 */ s16 k7818[4][4];
    /* 0x7838 */ s32 burst_prog;
    /* 0x783C */ s32 burst_rate;
    /* 0x7840 */ s16 burst_full;
    /* 0x7842 */ u8 pad7842[2];
    /* 0x7844 */ s32 k7844;
    /* 0x7848 */ s32 k7848;
    /* 0x784C */ f32 k784c;
    /* 0x7850 */ f32 k7850;
    /* 0x7854 */ f32 k7854;
    /* 0x7858 */ f32 k7858;
    /* 0x785C */ s16 k785c[6];
    /* 0x7868 */ u8 k7868[8];
    /* 0x7870 */ s32 k7870;
    /* 0x7874 */ s32 k7874;
    /* 0x7878 */ s32 k7878;
    /* 0x787C */ s32 k787c;
    /* 0x7880 */ u8 k7880[3];
} B178Work;

/* The per-frame scratch of fx_b178_step (frame 0x2060). */
typedef struct B178Scratch {
    /* 0x0000 */ u8 pad0[0x10];
    /* 0x0010 */ u32 falpha;              /* field alpha */
    /* 0x0014 */ u8 pad14[0x1D8 - 0x14];
    /* 0x01D8 */ Vec spos[192];           /* sparks */
    /* 0x0AD8 */ f32 ssize[192];
    /* 0x0DD8 */ u8 salpha[192];
    /* 0x0E98 */ Vec opts[40][7];         /* orbiting streams (fx_orbit64_draw_n1's view) */
    /* 0x1BB8 */ f32 osize[40][7];
    /* 0x2018 */ u8 oalpha[40];
    /* 0x2040 */ u8 pad2040[8];
} B178Scratch;

/* The step calls its place and draw bodies before their definitions. */
static void fx_b178_field_step(FxWaveCtl* ctl, B178Work* w, B178Scratch* s);
static void fx_b178_sparks_place(FxWaveCtl* ctl, B178Work* w, B178Scratch* s);
static void fx_b178_orbit_place(FxWaveCtl* ctl, B178Work* w, B178Scratch* s);
static void fx_b178_field_draw(FxWaveCtl* ctl, B178Work* w, B178Scratch* s);
static void fx_b178_sparks_draw(FxWaveCtl* ctl, B178Work* w, B178Scratch* s);

/* The library draw of the streams (src/effect/lib/funnel/fx_orbit64_draw_n1.inc, which defines its view types). */
struct FxOrbit64DrawN1Work;
struct FxOrbit64DrawN1Scratch;
static void fx_orbit64_draw_n1(FxWaveHost230* host, struct FxOrbit64DrawN1Work* w,
                               struct FxOrbit64DrawN1Scratch* s);

#endif /* EFFECT_LIB_FXSLIFER_SUMMON_H */
