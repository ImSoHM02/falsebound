/*
 * Start state of the z030 family's second effect (the 48-orb swarm, and the two 64-orb rings): loads five textures (the
 * result is 5 when one is missing, else 0) and fills the three progress tables and the settings.
 */
#ifndef FX_Z30_INIT_B_WORK_DEFINED
#define FX_Z30_INIT_B_WORK_DEFINED
typedef struct FxZ30InitBWork {
    /* 0x0000 */ GameTexBuf* tex[5];
    /* 0x0014 */ u8 pad14[0x24];
    /* 0x0038 */ s32 k38;
    /* 0x003C */ s32 k3c;
    /* 0x0040 */ s32 k40;
    /* 0x0044 */ u8 pad44[0xC];
    /* 0x0050 */ s32 k50;
    /* 0x0054 */ s32 k54;
    /* 0x0058 */ f32 k58;
    /* 0x005C */ f32 k5c;
    /* 0x0060 */ s32 k60;
    /* 0x0064 */ u8 pad64[0x288];
    /* 0x02EC */ s32 prog1[48];
    /* 0x03AC */ f32 k3ac;
    /* 0x03B0 */ s32 k3b0;
    /* 0x03B4 */ s32 k3b4;
    /* 0x03B8 */ s32 k3b8;
    /* 0x03BC */ f32 k3bc;
    /* 0x03C0 */ f32 k3c0;
    /* 0x03C4 */ f32 k3c4;
    /* 0x03C8 */ f32 k3c8;
    /* 0x03CC */ f32 k3cc;
    /* 0x03D0 */ u8 c3d0[8];
    /* 0x03D8 */ s32 k3d8;
    /* 0x03DC */ f32 k3dc;
    /* 0x03E0 */ f32 k3e0;
    /* 0x03E4 */ s16 h3e4[16];
    /* 0x0404 */ u8 pad404[0x600];
    /* 0x0A04 */ s32 prog2[64];
    /* 0x0B04 */ f32 kb04;
    /* 0x0B08 */ s32 kb08;
    /* 0x0B0C */ s32 kb0c;
    /* 0x0B10 */ s32 kb10;
    /* 0x0B14 */ f32 kb14;
    /* 0x0B18 */ f32 kb18;
    /* 0x0B1C */ f32 kb1c;
    /* 0x0B20 */ f32 kb20;
    /* 0x0B24 */ f32 kb24;
    /* 0x0B28 */ u8 cb28[8];
    /* 0x0B30 */ s32 kb30;
    /* 0x0B34 */ f32 kb34;
    /* 0x0B38 */ f32 kb38;
    /* 0x0B3C */ s16 hb3c[16];
    /* 0x0B5C */ u8 padb5c[0x600];
    /* 0x115C */ s32 prog3[64];
    /* 0x125C */ u8 pad125c[0x80];
    /* 0x12DC */ f32 k12dc;
    /* 0x12E0 */ s32 k12e0;
    /* 0x12E4 */ s32 k12e4;
    /* 0x12E8 */ s32 k12e8;
    /* 0x12EC */ f32 k12ec;
    /* 0x12F0 */ f32 k12f0;
    /* 0x12F4 */ f32 k12f4;
    /* 0x12F8 */ f32 k12f8;
    /* 0x12FC */ f32 k12fc;
    /* 0x1300 */ u8 c1300[4];
    /* 0x1304 */ s32 k1304;
    /* 0x1308 */ f32 k1308;
    /* 0x130C */ f32 k130c;
    /* 0x1310 */ s16 h1310[16];
    /* 0x1330 */ s32 k1330;
    /* 0x1334 */ s32 k1334;
    /* 0x1338 */ s32 k1338;
    /* 0x133C */ s32 k133c;
    /* 0x1340 */ u8 c1340[3];
} FxZ30InitBWork;
#endif


static s32 fx_z30_init_b(FxWaveCtl* ctl, s32 cmd, FxZ30InitBWork* w)
{
    s32 ret;
    u32 i;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->k38 = 0;
    w->k3c = 0;
    w->k40 = 0;
    w->k60 = 0;
    w->k50 = 0x150;
    w->k54 = 0x800;
    w->k58 = 24.0f;
    w->k5c = 16.0f;
    for (i = 0; i < 48; i++) {
        w->prog1[i] = ((s32)(i * -16384)) / 48;
    }
    w->k3ac = 0.0f;
    w->c3d0[0] = 0xFF;
    w->c3d0[1] = 0x60;
    w->c3d0[2] = 0x40;
    w->c3d0[3] = 0x20;
    w->c3d0[4] = 0x18;
    w->c3d0[5] = 0x14;
    w->c3d0[6] = 0x10;
    w->c3d0[7] = 0x80;
    w->k3b0 = 0x680;
    w->k3b4 = 0x152;
    w->k3b8 = 0x50;
    w->k3bc = 4.0f;
    w->k3c0 = 2.0f;
    w->k3c4 = 6.0f;
    w->k3c8 = 1.0f;
    w->k3cc = 3.0f;
    w->k3dc = 128.0f;
    w->k3e0 = 64.0f;
    w->k3d8 = 4;
    w->h3e4[0] = 0;
    w->h3e4[4] = 0x20;
    w->h3e4[8] = 0x20;
    w->h3e4[12] = 0x20;
    w->h3e4[1] = 0x20;
    w->h3e4[5] = 0x20;
    w->h3e4[9] = 0x20;
    w->h3e4[13] = 0x20;
    w->h3e4[2] = 0x40;
    w->h3e4[6] = 0x20;
    w->h3e4[10] = 0x20;
    w->h3e4[14] = 0x20;
    w->h3e4[3] = 0x60;
    w->h3e4[7] = 0x20;
    w->h3e4[11] = 0x20;
    w->h3e4[15] = 0x20;
    for (i = 0; i < 64; i++) {
        w->prog2[i] = ((s32)(i * -16384)) / 64;
    }
    w->kb04 = 0.0f;
    w->cb28[0] = 0x80;
    w->cb28[1] = 0x50;
    w->cb28[2] = 0x30;
    w->cb28[3] = 0x20;
    w->cb28[4] = 0x18;
    w->cb28[5] = 0x14;
    w->cb28[6] = 0x10;
    w->cb28[7] = 0x80;
    w->kb08 = 0x380;
    w->kb0c = 0x152;
    w->kb10 = 0x50;
    w->kb14 = 32.0f;
    w->kb18 = 10.0f;
    w->kb1c = 8.0f;
    w->kb20 = 10.0f;
    w->kb24 = 3.0f;
    w->kb34 = 128.0f;
    w->kb38 = 64.0f;
    w->kb30 = 4;
    w->hb3c[0] = 0;
    w->hb3c[4] = 0x20;
    w->hb3c[8] = 0x20;
    w->hb3c[12] = 0x20;
    w->hb3c[1] = 0x20;
    w->hb3c[5] = 0x20;
    w->hb3c[9] = 0x20;
    w->hb3c[13] = 0x20;
    w->hb3c[2] = 0x40;
    w->hb3c[6] = 0x20;
    w->hb3c[10] = 0x20;
    w->hb3c[14] = 0x20;
    w->hb3c[3] = 0x60;
    w->hb3c[7] = 0x20;
    w->hb3c[11] = 0x20;
    w->hb3c[15] = 0x20;
    for (i = 0; i < 64; i++) {
        w->prog3[i] = ((s32)(i * -16384)) / 64;
    }
    w->k12dc = 0.0f;
    w->c1300[0] = 0xFF;
    w->c1300[1] = 0x50;
    w->c1300[2] = 0x30;
    w->c1300[3] = 0x80;
    w->k12e0 = 0x387;
    w->k12e4 = 0x152;
    w->k12e8 = 0x100;
    w->k12ec = 48.0f;
    w->k12f0 = 16.0f;
    w->k12f4 = 8.0f;
    w->k12f8 = 8.0f;
    w->k12fc = 4.0f;
    w->k1304 = 1;
    w->k1308 = 64.0f;
    w->k130c = 64.0f;
    w->h1310[0] = 0;
    w->h1310[4] = 0;
    w->h1310[8] = 0x40;
    w->h1310[12] = 0x40;
    w->h1310[1] = 0x20;
    w->h1310[5] = 0x20;
    w->h1310[9] = 0x20;
    w->h1310[13] = 0x20;
    w->h1310[2] = 0x40;
    w->h1310[6] = 0;
    w->h1310[10] = 0x20;
    w->h1310[14] = 0x20;
    w->h1310[3] = 0;
    w->h1310[7] = 0x20;
    w->h1310[11] = 0x20;
    w->h1310[15] = 0x20;
    w->k1330 = 0;
    w->k1334 = 0;
    w->k1338 = 4;
    w->k133c = 4;
    w->c1340[0] = 0xFF;
    w->c1340[1] = 0x20;
    w->c1340[2] = 0;
    return ret;
}
