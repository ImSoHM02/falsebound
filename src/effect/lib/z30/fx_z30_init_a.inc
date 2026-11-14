/*
 * Start state of the z030 family's effect (the 16-point three-ring part and the 16-orb ring, with the single band): loads four
 * textures (the result is 5 when one is missing, else 0), copies the controller's source point and direction and fills
 * the tables (the point progress runs from 0 down to a full turn in sixteenths, the phases start at 0).
 */
#ifndef FX_Z30_INIT_A_WORK_DEFINED
#define FX_Z30_INIT_A_WORK_DEFINED
typedef struct FxZ30InitAWork {
    /* 0x0000 */ GameTexBuf* tex[4];
    /* 0x0010 */ u8 pad10[0x1C];
    /* 0x002C */ Vec dir;
    /* 0x0038 */ Vec src;
    /* 0x0044 */ s32 k44;
    /* 0x0048 */ s32 k48;
    /* 0x004C */ s32 k4c;
    /* 0x0050 */ u8 pad50[0xC];
    /* 0x005C */ s32 k5c;
    /* 0x0060 */ s32 k60;
    /* 0x0064 */ s32 k64;
    /* 0x0068 */ s32 k68;
    /* 0x006C */ s32 k6c;
    /* 0x0070 */ f32 k70;
    /* 0x0074 */ f32 k74;
    /* 0x0078 */ f32 k78;
    /* 0x007C */ f32 k7c;
    /* 0x0080 */ u8 c80[10];
    /* 0x008A */ u8 pad8a[0x2];
    /* 0x008C */ s32 k8c;
    /* 0x0090 */ f32 k90;
    /* 0x0094 */ u8 pad94[0xC0];
    /* 0x0154 */ s32 prog[16];
    /* 0x0194 */ s32 phase[16];
    /* 0x01D4 */ s32 k1d4;
    /* 0x01D8 */ f32 k1d8;
    /* 0x01DC */ f32 k1dc;
    /* 0x01E0 */ f32 k1e0;
    /* 0x01E4 */ f32 k1e4;
    /* 0x01E8 */ f32 k1e8;
    /* 0x01EC */ u8 c1ec[4];
    /* 0x01F0 */ s32 k1f0;
    /* 0x01F4 */ f32 k1f4;
    /* 0x01F8 */ f32 k1f8;
    /* 0x01FC */ f32 k1fc;
    /* 0x0200 */ f32 k200;
    /* 0x0204 */ f32 k204;
    /* 0x0208 */ u8 c208[4];
    /* 0x020C */ s32 k20c;
    /* 0x0210 */ f32 k210;
    /* 0x0214 */ f32 k214;
    /* 0x0218 */ f32 k218;
    /* 0x021C */ f32 k21c;
    /* 0x0220 */ f32 k220;
    /* 0x0224 */ u8 c224[4];
    /* 0x0228 */ u8 pad228[0xC4];
    /* 0x02EC */ s32 prog2[16];
    /* 0x032C */ u8 pad32c[0x20];
    /* 0x034C */ f32 k34c;
    /* 0x0350 */ s32 k350;
    /* 0x0354 */ s32 k354;
    /* 0x0358 */ s32 k358;
    /* 0x035C */ f32 k35c;
    /* 0x0360 */ f32 k360;
    /* 0x0364 */ f32 k364;
    /* 0x0368 */ f32 k368;
    /* 0x036C */ f32 k36c;
    /* 0x0370 */ u8 c370[4];
    /* 0x0374 */ s32 k374;
    /* 0x0378 */ f32 k378;
    /* 0x037C */ f32 k37c;
    /* 0x0380 */ s16 h380[16];
    /* 0x03A0 */ u8 pad3a0[0xC];
    /* 0x03AC */ s32 k3ac;
    /* 0x03B0 */ s32 k3b0;
    /* 0x03B4 */ f32 k3b4;
    /* 0x03B8 */ f32 k3b8;
    /* 0x03BC */ f32 k3bc;
    /* 0x03C0 */ u8 c3c0[10];
    /* 0x03CA */ u8 pad3ca[0x2];
    /* 0x03CC */ s32 k3cc;
    /* 0x03D0 */ f32 k3d0;
    /* 0x03D4 */ s32 k3d4;
    /* 0x03D8 */ s32 k3d8;
    /* 0x03DC */ s32 k3dc;
    /* 0x03E0 */ s32 k3e0;
    /* 0x03E4 */ u8 c3e4[3];
} FxZ30InitAWork;
#endif


static s32 fx_z30_init_a(FxWaveCtl* ctl, s32 cmd, FxZ30InitAWork* w)
{
    s32 ret;
    u32 i;
    u32 j;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x16);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->k44 |= 0x10;
    w->k4c = 0;
    w->k48 = 0;
    w->src = ctl->src;
    w->dir = ctl->dir;
    w->k5c = 0;
    w->k60 = 0x400;
    w->k64 = 0;
    w->k68 = 0x400;
    w->k70 = 2.0f;
    w->k74 = 6.0f;
    w->k6c = 0;
    w->k78 = 10.0f;
    w->k7c = 24.0f;
    w->c80[0] = 0xFF;
    w->c80[1] = 0xEF;
    w->c80[2] = 0xDF;
    w->c80[4] = 0xFF;
    w->c80[3] = w->c80[4];
    w->c80[5] = 0x80;
    w->c80[6] = 0x20;
    w->c80[7] = 0;
    w->c80[9] = 0x80;
    w->c80[8] = w->c80[9];
    w->k8c = 0x800;
    w->k90 = 1.2f;
    for (i = 0; i < 16; i++) {
        w->prog[i] = ((s32)(i * -16384)) / 16;
        w->phase[i] = 0;
    }
    w->k1d4 = w->k68 * 4;
    w->k1d8 = 3.0f;
    w->k1dc = 3.0f;
    w->k1e0 = 16.0f;
    w->k1e4 = 10.0f;
    w->k1e8 = 5.0f;
    w->c1ec[0] = 0x80;
    w->c1ec[1] = 0x40;
    w->c1ec[2] = 0x20;
    w->c1ec[3] = 0x30;
    w->k1f0 = w->k68 * 3;
    w->k1f4 = 2.0f;
    w->k1f8 = 1.0f;
    w->k1fc = 16.0f;
    w->k200 = 8.0f;
    w->k204 = 2.0f;
    w->c208[0] = 0x80;
    w->c208[1] = 0x40;
    w->c208[2] = 0x20;
    w->c208[3] = 0x40;
    w->k20c = w->k68 * 2;
    w->k210 = 5.0f;
    w->k214 = 3.0f;
    w->k218 = 0.0f;
    w->k21c = 8.0f;
    w->k220 = 2.0f;
    w->c224[0] = 0x20;
    w->c224[1] = 0x20;
    w->c224[2] = 0x20;
    w->c224[3] = 0x80;
    for (j = 0; j < 16; j++) {
        w->prog2[j] = ((s32)(j * -16384)) / 16;
    }
    w->k34c = 0.0f;
    w->c370[0] = 0xFF;
    w->c370[1] = 0x60;
    w->c370[2] = 0x20;
    w->c370[3] = 0x80;
    w->k350 = 0x487;
    w->k354 = 0x152;
    w->k358 = 0x100;
    w->k35c = 8.0f;
    w->k360 = 8.0f;
    w->k364 = 8.0f;
    w->k368 = 8.0f;
    w->k36c = 4.0f;
    w->k374 = 1;
    w->k378 = 64.0f;
    w->k37c = 64.0f;
    w->h380[0] = 0;
    w->h380[4] = 0;
    w->h380[8] = 0x40;
    w->h380[12] = 0x40;
    w->h380[1] = 0x20;
    w->h380[5] = 0x20;
    w->h380[9] = 0x20;
    w->h380[13] = 0x20;
    w->h380[2] = 0x40;
    w->h380[6] = 0;
    w->h380[10] = 0x20;
    w->h380[14] = 0x20;
    w->h380[3] = 0;
    w->h380[7] = 0x20;
    w->h380[11] = 0x20;
    w->h380[15] = 0x20;
    w->k3ac = 0;
    w->k3b0 = 0x300;
    w->k3b4 = 64.0f;
    w->k3b8 = 4.0f;
    w->k3bc = 3.0f;
    w->c3c0[0] = 0xFF;
    w->c3c0[1] = 0x60;
    w->c3c0[2] = 0x60;
    w->c3c0[4] = 0x80;
    w->c3c0[3] = w->c3c0[4];
    w->c3c0[5] = 0xFF;
    w->c3c0[6] = 0x20;
    w->c3c0[7] = 0;
    w->c3c0[9] = 0;
    w->c3c0[8] = w->c3c0[9];
    w->k3cc = 0x800;
    w->k3d0 = 1.2f;
    w->k3d4 = 0;
    w->k3d8 = 0;
    w->k3dc = 3;
    w->k3e0 = 4;
    w->c3e4[0] = 0xFF;
    w->c3e4[1] = 0x20;
    w->c3e4[2] = 0;
    return ret;
}
