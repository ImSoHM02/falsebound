/*
 * Start state of the path funnel of the Ra effects (z164; fx_fnp_init_p1's fields with other textures, rates, sizes and
 * colours; the second helix takes fixed sizes 64, 2, 3 instead of the first one's times fE4). Parameters (z164's are the defaults):
 * RA_FA_* (z182 gives the second helix the first one's sizes). z182's start sets the two segments' nF8/f104 in a loop
 * over i with an `i == 0` if/else (equal values there): MWCC unrolls it, keeps the first test on a loaded 0 and folds
 * the second to a branch (the target's two equal-branch tests); z164's start sets them straight.
 */
#ifndef RA_FA_F104
#define RA_FA_F104 10.0f
#define RA_FA_F108 20.0f
#define RA_FA_F10C 15.0f
#define RA_FA_F110 30.0f
#define RA_FA_F184 240.0f
#define RA_FA_F188 10.0f
#define RA_FA_F18C 10.0f
#define RA_FA_H2A 64.0f
#define RA_FA_H2B 2.0f
#define RA_FA_H2C 3.0f
#endif

typedef struct FxFnPInitWork_ra {
    /* 0x000 */ GameTexBuf* tex[3];
    /* 0x00C */ u8 padC[0x5C];
    /* 0x068 */ s32 n68;
    /* 0x06C */ s32 n6C;
    /* 0x070 */ s32 n70;
    /* 0x074 */ s32 n74;
    /* 0x078 */ s32 n78;
    /* 0x07C */ s32 n7C;
    /* 0x080 */ u8 pad80[0xC];
    /* 0x08C */ Vec b8c;
    /* 0x098 */ Vec a98;
    /* 0x0A4 */ u8 padA4[0x30];
    /* 0x0D4 */ s32 nD4;
    /* 0x0D8 */ s32 nD8;
    /* 0x0DC */ s32 nDC;
    /* 0x0E0 */ f32 fE0;
    /* 0x0E4 */ f32 fE4;
    /* 0x0E8 */ s32 nE8;
    /* 0x0EC */ s32 nEC;
    /* 0x0F0 */ s32 nF0;
    /* 0x0F4 */ s32 nF4;
    /* 0x0F8 */ s32 nF8[2];
    /* 0x100 */ s32 n100;
    /* 0x104 */ struct {
        f32 a;
        f32 b;
    } f104[2];
    /* 0x114 */ u8 b114;
    /* 0x115 */ u8 b115;
    /* 0x116 */ u8 b116;
    /* 0x117 */ u8 b117;
    /* 0x118 */ u8 b118;
    /* 0x119 */ u8 b119;
    /* 0x11A */ u8 b11A;
    /* 0x11B */ u8 b11B;
    /* 0x11C */ s32 n11C;
    /* 0x120 */ s32 n120;
    /* 0x124 */ s32 n124;
    /* 0x128 */ f32 f128;
    /* 0x12C */ f32 f12C;
    /* 0x130 */ f32 f130;
    /* 0x134 */ s16 h134;
    /* 0x136 */ s16 h136;
    /* 0x138 */ s16 h138;
    /* 0x13A */ s16 h13A;
    /* 0x13C */ s16 h13C;
    /* 0x13E */ s16 h13E;
    /* 0x140 */ u8 b140;
    /* 0x141 */ u8 b141;
    /* 0x142 */ u8 b142;
    /* 0x143 */ u8 b143;
    /* 0x144 */ u8 b144;
    /* 0x145 */ u8 b145;
    /* 0x146 */ u8 b146;
    /* 0x147 */ u8 b147;
    /* 0x148 */ f32 f148;
    /* 0x14C */ f32 f14C;
    /* 0x150 */ f32 f150;
    /* 0x154 */ s16 h154;
    /* 0x156 */ s16 h156;
    /* 0x158 */ s16 h158;
    /* 0x15A */ s16 h15A;
    /* 0x15C */ s16 h15C;
    /* 0x15E */ s16 h15E;
    /* 0x160 */ u8 b160;
    /* 0x161 */ u8 b161;
    /* 0x162 */ u8 b162;
    /* 0x163 */ u8 b163;
    /* 0x164 */ u8 b164;
    /* 0x165 */ u8 b165;
    /* 0x166 */ u8 b166;
    /* 0x167 */ u8 b167;
    /* 0x168 */ s32 n168[2];
    /* 0x170 */ s32 n170;
    /* 0x174 */ s32 n174[2];
    /* 0x17C */ s32 n17C;
    /* 0x180 */ s32 n180;
    /* 0x184 */ f32 f184;
    /* 0x188 */ f32 f188;
    /* 0x18C */ f32 f18C;
    /* 0x190 */ f32 f190[2];
    /* 0x198 */ f32 f198[2];
    /* 0x1A0 */ f32 f1A0[2];
    /* 0x1A8 */ u8 cc[6][2];
    /* 0x1B4 */ u8 b1B4;
    /* 0x1B5 */ u8 b1B5;
    /* 0x1B6 */ s16 h1B6;
    /* 0x1B8 */ s16 h1B8;
    /* 0x1BA */ s16 h1BA;
    /* 0x1BC */ s16 h1BC;
    /* 0x1BE */ s16 h1BE;
    /* 0x1C0 */ s16 h1C0;
    /* 0x1C2 */ u8 pad1C2[0x2];
    /* 0x1C4 */ f32 f1C4;
    /* 0x1C8 */ f32 f1C8;
    /* 0x1CC */ u8 b1CC;
    /* 0x1CD */ u8 b1CD;
    /* 0x1CE */ u8 b1CE;
    /* 0x1CF */ u8 b1CF;
    /* 0x1D0 */ u8 b1D0;
    /* 0x1D1 */ u8 b1D1;
    /* 0x1D2 */ u8 b1D2;
    /* 0x1D3 */ u8 b1D3;
    /* 0x1D4 */ u8 b1D4;
    /* 0x1D5 */ u8 b1D5;
    /* 0x1D6 */ u8 b1D6;
    /* 0x1D7 */ u8 b1D7;
    /* 0x1D8 */ u8 b1D8;
    /* 0x1D9 */ u8 b1D9;
    /* 0x1DA */ u8 b1DA;
    /* 0x1DB */ u8 b1DB;
    /* 0x1DC */ u8 b1DC;
    /* 0x1DD */ u8 b1DD;
    /* 0x1DE */ u8 b1DE;
    /* 0x1DF */ u8 b1DF;
    /* 0x1E0 */ u8 b1E0;
    /* 0x1E1 */ u8 b1E1;
    /* 0x1E2 */ u8 b1E2;
    /* 0x1E3 */ u8 b1E3;
    /* 0x1E4 */ u8 b1E4;
    /* 0x1E5 */ u8 b1E5;
    /* 0x1E6 */ u8 b1E6;
    /* 0x1E7 */ u8 b1E7;
    /* 0x1E8 */ u8 b1E8;
    /* 0x1E9 */ u8 b1E9;
    /* 0x1EA */ u8 b1EA;
    /* 0x1EB */ u8 b1EB;
    /* 0x1EC */ u8 b1EC;
    /* 0x1ED */ u8 b1ED;
    /* 0x1EE */ u8 b1EE;
    /* 0x1EF */ u8 pad1EF[0x1];
    /* 0x1F0 */ s32 n1F0;
    /* 0x1F4 */ s32 n1F4;
    /* 0x1F8 */ s32 n1F8;
    /* 0x1FC */ s32 n1FC;
    /* 0x200 */ s32 n200;
    /* 0x204 */ s32 n204;
    /* 0x208 */ s32 n208;
    /* 0x20C */ s32 n20C;
    /* 0x210 */ s32 n210;
    /* 0x214 */ s32 n214;
    /* 0x218 */ u8 b218;
    /* 0x219 */ u8 b219;
    /* 0x21A */ u8 b21A;
} FxFnPInitWork_ra;

static s32 fx_fnp_init_ra(FxOrb64Ctl* ctl, s32 cmd, FxFnPInitWork_ra* w)
{
    FxWaveCtl* wc = (FxWaveCtl*)ctl;
    s32 ret;
    s32 i;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x31);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 2);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = 5;
    }
    wc->scale.x = 1.0f;
    wc->scale.y = 1.0f;
    wc->scale.z = 1.0f;
    w->nD4 = 0;
    w->nD8 = 0;
    w->nDC = -1;
    w->a98 = ctl->src;
    w->b8c = ctl->dir;
    w->n68 = 0;
    w->n6C = 0;
    w->n70 = 0;
    w->n74 = 0;
    w->n7C = 0x200;
    w->n78 = 0;
    w->fE4 = 1.5f;
    w->nE8 = 0;
    w->nEC = 0x800;
    w->nF0 = 0;
    w->nF4 = 0x800;
    w->fE0 = 1.10000002f;
#ifdef RA_FA_SAME_HELIX
    for (i = 0; i < 2; i++) {
        w->nF8[i] = 0;
        if (i == 0) {
            w->f104[i].a = RA_FA_F104;
            w->f104[i].b = RA_FA_F108;
        } else {
            w->f104[i].a = RA_FA_F10C;
            w->f104[i].b = RA_FA_F110;
        }
    }
#else
    w->nF8[0] = 0;
    w->f104[0].a = RA_FA_F104;
    w->f104[0].b = RA_FA_F108;
    w->nF8[1] = 0;
    w->f104[1].a = RA_FA_F10C;
    w->f104[1].b = RA_FA_F110;
#endif
    w->n100 = 0x300;
    w->n11C = 0x4000;
    w->n120 = 0x400;
    w->b114 = 0xFF;
    w->b115 = 0xA0;
    w->b116 = 0xA0;
    w->b117 = 0xFF;
    w->b118 = 0xFF;
    w->b119 = 0x40;
    w->b11A = 0;
    w->b11B = 0x80;
    w->n124 = 0x80;
    w->f128 = 128.0f;
    w->f12C = 10.0f;
    w->f130 = w->f12C;
    w->h134 = 1;
    w->h136 = 0x10;
    w->h138 = 0x80;
    w->h13A = 0x80;
    w->h13C = (((s16) w->h138 / 8) * 2);
    w->h13E = (((s16) w->h13A / 8) * 2);
    w->b140 = 0x80;
    w->b141 = 0x40;
    w->b142 = 0;
    w->b143 = 0x80;
    w->b144 = 0x80;
    w->b145 = 0x40;
    w->b146 = 0;
    w->b147 = 0x80;
    w->f148 = 6.0f;
    w->f14C = w->f148;
    w->f150 = 3.0f;
    w->h154 = 1;
    w->h156 = 0x10;
    w->h158 = 0x80;
    w->h15A = 0x80;
    w->h15C = 0;
    w->h15E = 0;
    w->b160 = 0x60;
    w->b161 = 0x50;
    w->b162 = 0x50;
    w->b163 = 0x80;
    w->b164 = 0xFF;
    w->b165 = 0x40;
    w->b166 = 0;
    w->b167 = 0x80;
    w->f184 = RA_FA_F184;
    w->f188 = RA_FA_F188;
    w->f18C = RA_FA_F18C;
    for (i = 0; i < 2; i++) {
        w->n174[i] = 0x4000;
        w->n168[i] = 0;
#ifdef RA_FA_SAME_HELIX
        w->f190[i] = w->f184;
        w->f198[i] = w->f188;
        w->f1A0[i] = w->f18C;
#else
        if (i == 0) {
            w->f190[i] = w->f184;
            w->f198[i] = w->f188;
            w->f1A0[i] = w->f18C;
        } else {
            w->f190[i] = RA_FA_H2A;
            w->f198[i] = RA_FA_H2B;
            w->f1A0[i] = RA_FA_H2C;
        }
#endif
        w->cc[0][i] = 0x80;
        w->cc[1][i] = 0x70;
        w->cc[2][i] = 0x70;
        w->cc[3][i] = 0xFF;
        w->cc[4][i] = 0x60;
        w->cc[5][i] = 0x10;
    }
    w->b1B5 = 0x80;
    w->b1B4 = w->b1B5;
    w->n170 = 0x1000;
    w->n17C = 0x400;
    w->n180 = 0x100;
    w->h1B6 = 0x80;
    w->h1B8 = 0x80;
    w->h1BA = 0;
    w->h1BC = 0;
    w->h1BE = 0x20;
    w->h1C0 = 0x20;
    w->n1F4 = 0;
    w->b1CC = 0x80;
    w->b1D1 = 0x40;
    w->b1D6 = 0x30;
    w->b1DB = 0xFF;
    w->b1E0 = 0x60;
    w->b1E5 = 0x10;
    w->b1EA = 0x80;
    w->n1F8 = 0;
    w->b1CD = 0x80;
    w->b1D2 = 0x40;
    w->b1D7 = 0x30;
    w->b1DC = 0xFF;
    w->b1E1 = 0x60;
    w->b1E6 = 0x10;
    w->b1EB = 0x80;
    w->n1FC = 0;
    w->b1CE = 0x80;
    w->b1D3 = 0x40;
    w->b1D8 = 0x30;
    w->b1DD = 0xFF;
    w->b1E2 = 0x60;
    w->b1E7 = 0x10;
    w->b1EC = 0x80;
    w->n200 = 0;
    w->b1CF = 0x80;
    w->b1D4 = 0x40;
    w->b1D9 = 0x30;
    w->b1DE = 0xFF;
    w->b1E3 = 0x60;
    w->b1E8 = 0x10;
    w->b1ED = 0x80;
    w->n204 = 0;
    w->b1D0 = 0x80;
    w->b1D5 = 0x40;
    w->b1DA = 0x30;
    w->b1DF = 0xFF;
    w->b1E4 = 0x60;
    w->b1E9 = 0x10;
    w->b1EE = 0x80;
    w->f1C4 = 400.0f;
    w->f1C8 = 40.0f;
    w->n1F0 = 0x555;
    w->n208 = 0x300;
    w->n20C = 0;
    w->n210 = 3;
    w->n214 = 4;
    w->b218 = 0xFF;
    w->b219 = 0x80;
    w->b21A = 0x10;
    return ret;
}
