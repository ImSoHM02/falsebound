/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The "rite" effect family (src/effect/lib/rite, b046 and four other modules): a magic circle built of nine
 * stacked rings, a lattice of eight columns, two spiralling bands and five glowing helices. FxRiteWork is the
 * effect's work area (only the parts the bodies read are named), FxRiteScratch the per-frame scratch with the
 * placed points and the sine tables.
 */
#ifndef EFFECT_LIB_FXRITE_H
#define EFFECT_LIB_FXRITE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

typedef struct FxRiteWork {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ GameTexBuf* tex2;
    /* 0x00C */ u8 padc[0x14 - 0xC];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ s32 stage;          /* 0xFFFF: closing, 0x10000: done */
    /* 0x028 */ s32 autop;
    /* 0x02C */ f32 size;
    /* 0x030 */ s32 fade;
    /* 0x034 */ s32 prog_u;         /* progress of the nine rings (fx_rite_u_place) */
    /* 0x038 */ s32 rate_u;
    /* 0x03C */ f32 rmax_u;
    /* 0x040 */ f32 radius_u;
    /* 0x044 */ s16 su;             /* texture scroll per frame (u, v), size, step per quad (u, v) of the ring band */
    /* 0x046 */ s16 sv;
    /* 0x048 */ s16 tw;
    /* 0x04A */ s16 th;
    /* 0x04C */ s16 du;
    /* 0x04E */ s16 dv;
    /* 0x050 */ u8 cu1[4];
    /* 0x054 */ u8 cu2[4];
    /* 0x058 */ s32 prog_l;         /* progress of the line */
    /* 0x05C */ s32 rate_l;
    /* 0x060 */ f32 wlmax;
    /* 0x064 */ f32 wl;             /* width of the ribbon lines */
    /* 0x068 */ f32 kl;             /* outer band factor */
    /* 0x06C */ s16 s6c[6];
    /* 0x078 */ u8 cl1[4];
    /* 0x07C */ u8 cl2[4];
    /* 0x080 */ Vec org[2];
    /* 0x098 */ f32 ra[2];
    /* 0x0A0 */ f32 rb[2];
    /* 0x0A8 */ f32 ra_max;
    /* 0x0AC */ f32 rb_max;
    /* 0x0B0 */ u8 cb1[4];
    /* 0x0B4 */ u8 cb1_max;
    /* 0x0B5 */ u8 cb2[4];
    /* 0x0B9 */ u8 cb2_max;
    /* 0x0BA */ u8 padBA[2];
    /* 0x0BC */ s32 ph;
    /* 0x0C0 */ f32 amp;
    /* 0x0C4 */ s32 prog_b;
    /* 0x0C8 */ s32 wc8;
    /* 0x0CC */ s32 rate_b;
    /* 0x0D0 */ s32 prog_v[8];
    /* 0x0F0 */ s32 rate_v;
    /* 0x0F4 */ f32 rad_v0;
    /* 0x0F8 */ f32 rad_v[8];
    /* 0x118 */ f32 dvmax0;
    /* 0x11C */ f32 dvmax1;
    /* 0x120 */ f32 dv0;
    /* 0x124 */ f32 dv1;
    /* 0x128 */ u8 cv1[5];
    /* 0x12D */ u8 cv2[5];
    /* 0x132 */ u8 pad132[2];
    /* 0x134 */ s32 ph_v;
    /* 0x138 */ s32 w138;
    /* 0x13C */ s32 w13c;
    /* 0x140 */ s32 prog_w[2];
    /* 0x148 */ s32 rate_w;
    /* 0x14C */ s16 wave0_full;
    /* 0x14E */ s16 wave1_full;
    /* 0x150 */ s32 spin_w;
    /* 0x154 */ f32 rmax_w;
    /* 0x158 */ f32 wamax_w;
    /* 0x15C */ f32 wbmax_w;
    /* 0x160 */ f32 rad_w[2];
    /* 0x168 */ f32 wa_w[2];
    /* 0x170 */ f32 wb_w[2];
    /* 0x178 */ s16 s178[6];
    /* 0x184 */ u8 cw[6][2];
    /* 0x190 */ u8 amax_w;
    /* 0x191 */ u8 amax_w_max;
    /* 0x192 */ u8 pad192[2];
    /* 0x194 */ f32 kh0;
    /* 0x198 */ f32 kh1;
    /* 0x19C */ u8 ch1[5];
    /* 0x1A1 */ u8 ch2[5];
    /* 0x1A6 */ u8 ch3[5];
    /* 0x1AB */ u8 ch4[5];
    /* 0x1B0 */ u8 ch5[5];
    /* 0x1B5 */ u8 ch6[5];
    /* 0x1BA */ u8 amax_h[5];
    /* 0x1BF */ u8 pad1bf;
    /* 0x1C0 */ s32 ph_h;
    /* 0x1C4 */ s32 prog_h[5];
    /* 0x1D8 */ s32 rate_h;
    /* 0x1DC */ s32 light_lv;
    /* 0x1E0 */ s32 light_slot;
    /* 0x1E4 */ s32 light_flags;
    /* 0x1E8 */ u8 lr;
    /* 0x1E9 */ u8 lg;
    /* 0x1EA */ u8 lb;
    /* 0x1EB */ u8 pad1eb;
    /* 0x1EC */ Vec light_pos;
} FxRiteWork;

typedef struct FxRiteScratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir;
    /* 0x0024 */ f32 height;
    /* 0x0028 */ f32 k28;
    /* 0x002C */ u8 pad2c[0x34 - 0x2C];
    /* 0x0034 */ Vec ring_u[9][17];
    /* 0x0760 */ Vec line_l[9];
    /* 0x07CC */ Vec org_w[2];
    /* 0x07E4 */ Vec helix_w[2][64];
    /* 0x0DE4 */ s32 live_w[2];
    /* 0x0DEC */ u8 alpha_w[2];
    /* 0x0DEE */ u8 pad0dee[2];
    /* 0x0DF0 */ f32 sin_b[2][2][17];
    /* 0x0F00 */ f32 cos_b[2][2][17];
    /* 0x1010 */ Vec ring_v[8][6][17];
    /* 0x3650 */ Vec cen_h[5];
    /* 0x368C */ f32 x_h[5][3][25];
    /* 0x3C68 */ f32 y_h[5][3][25];
    /* 0x4244 */ u8 alpha_h[5];
} FxRiteScratch;

#endif /* EFFECT_LIB_FXRITE_H */
