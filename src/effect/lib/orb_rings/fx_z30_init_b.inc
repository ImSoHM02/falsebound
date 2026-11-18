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
    /* 0x003C */ s32 frame;
    /* 0x0040 */ s32 stage;
    /* 0x0044 */ u8 pad44[0xC];
    /* 0x0050 */ s32 k50;
    /* 0x0054 */ s32 k54;
    /* 0x0058 */ f32 k58;
    /* 0x005C */ f32 k5c;
    /* 0x0060 */ s32 sec;
    /* 0x0064 */ u8 pad64[0x288];
    /* 0x02EC */ s32 prog1[48];
    /* 0x03AC */ f32 flick1;
    /* 0x03B0 */ s32 rate1;
    /* 0x03B4 */ s32 k3b4;
    /* 0x03B8 */ s32 spin1;
    /* 0x03BC */ f32 base1;
    /* 0x03C0 */ f32 amp1;
    /* 0x03C4 */ f32 rc1;
    /* 0x03C8 */ f32 rd1;
    /* 0x03CC */ f32 re1;
    /* 0x03D0 */ u8 col1[8];
    /* 0x03D8 */ s32 ncell1;
    /* 0x03DC */ f32 tw1;
    /* 0x03E0 */ f32 th1;
    /* 0x03E4 */ s16 cells1[16];
    /* 0x0404 */ u8 pad404[0x600];
    /* 0x0A04 */ s32 prog2[64];
    /* 0x0B04 */ f32 flick2;
    /* 0x0B08 */ s32 rate2;
    /* 0x0B0C */ s32 kb0c;
    /* 0x0B10 */ s32 spin2;
    /* 0x0B14 */ f32 ra2;
    /* 0x0B18 */ f32 rb2;
    /* 0x0B1C */ f32 rd2;
    /* 0x0B20 */ f32 re2;
    /* 0x0B24 */ f32 rf2;
    /* 0x0B28 */ u8 col2[8];
    /* 0x0B30 */ s32 ncell2;
    /* 0x0B34 */ f32 tw2;
    /* 0x0B38 */ f32 th2;
    /* 0x0B3C */ s16 cells2[16];
    /* 0x0B5C */ u8 padb5c[0x600];
    /* 0x115C */ s32 prog3[64];
    /* 0x125C */ u8 pad125c[0x80];
    /* 0x12DC */ f32 flick3;
    /* 0x12E0 */ s32 rate3;
    /* 0x12E4 */ s32 k12e4;
    /* 0x12E8 */ s32 spin3;
    /* 0x12EC */ f32 ra3;
    /* 0x12F0 */ f32 rb3;
    /* 0x12F4 */ f32 rc3;
    /* 0x12F8 */ f32 rd3;
    /* 0x12FC */ f32 re3;
    /* 0x1300 */ u8 col3[4];
    /* 0x1304 */ s32 ncell3;
    /* 0x1308 */ f32 tw3;
    /* 0x130C */ f32 th3;
    /* 0x1310 */ s16 cells3[16];
    /* 0x1330 */ s32 light_mode;
    /* 0x1334 */ s32 light_lv;
    /* 0x1338 */ s32 light_slot;
    /* 0x133C */ s32 light_flags;
    /* 0x1340 */ u8 light_rgb[3];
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
    w->frame = 0;
    w->stage = 0;
    w->sec = 0;
    w->k50 = 0x150;
    w->k54 = 0x800;
    w->k58 = 24.0f;
    w->k5c = 16.0f;
    for (i = 0; i < 48; i++) {
        w->prog1[i] = ((s32)(i * -16384)) / 48;
    }
    w->flick1 = 0.0f;
    w->col1[0] = 0xFF;
    w->col1[1] = 0x60;
    w->col1[2] = 0x40;
    w->col1[3] = 0x20;
    w->col1[4] = 0x18;
    w->col1[5] = 0x14;
    w->col1[6] = 0x10;
    w->col1[7] = 0x80;
    w->rate1 = 0x680;
    w->k3b4 = 0x152;
    w->spin1 = 0x50;
    w->base1 = 4.0f;
    w->amp1 = 2.0f;
    w->rc1 = 6.0f;
    w->rd1 = 1.0f;
    w->re1 = 3.0f;
    w->tw1 = 128.0f;
    w->th1 = 64.0f;
    w->ncell1 = 4;
    w->cells1[0] = 0;
    w->cells1[4] = 0x20;
    w->cells1[8] = 0x20;
    w->cells1[12] = 0x20;
    w->cells1[1] = 0x20;
    w->cells1[5] = 0x20;
    w->cells1[9] = 0x20;
    w->cells1[13] = 0x20;
    w->cells1[2] = 0x40;
    w->cells1[6] = 0x20;
    w->cells1[10] = 0x20;
    w->cells1[14] = 0x20;
    w->cells1[3] = 0x60;
    w->cells1[7] = 0x20;
    w->cells1[11] = 0x20;
    w->cells1[15] = 0x20;
    for (i = 0; i < 64; i++) {
        w->prog2[i] = ((s32)(i * -16384)) / 64;
    }
    w->flick2 = 0.0f;
    w->col2[0] = 0x80;
    w->col2[1] = 0x50;
    w->col2[2] = 0x30;
    w->col2[3] = 0x20;
    w->col2[4] = 0x18;
    w->col2[5] = 0x14;
    w->col2[6] = 0x10;
    w->col2[7] = 0x80;
    w->rate2 = 0x380;
    w->kb0c = 0x152;
    w->spin2 = 0x50;
    w->ra2 = 32.0f;
    w->rb2 = 10.0f;
    w->rd2 = 8.0f;
    w->re2 = 10.0f;
    w->rf2 = 3.0f;
    w->tw2 = 128.0f;
    w->th2 = 64.0f;
    w->ncell2 = 4;
    w->cells2[0] = 0;
    w->cells2[4] = 0x20;
    w->cells2[8] = 0x20;
    w->cells2[12] = 0x20;
    w->cells2[1] = 0x20;
    w->cells2[5] = 0x20;
    w->cells2[9] = 0x20;
    w->cells2[13] = 0x20;
    w->cells2[2] = 0x40;
    w->cells2[6] = 0x20;
    w->cells2[10] = 0x20;
    w->cells2[14] = 0x20;
    w->cells2[3] = 0x60;
    w->cells2[7] = 0x20;
    w->cells2[11] = 0x20;
    w->cells2[15] = 0x20;
    for (i = 0; i < 64; i++) {
        w->prog3[i] = ((s32)(i * -16384)) / 64;
    }
    w->flick3 = 0.0f;
    w->col3[0] = 0xFF;
    w->col3[1] = 0x50;
    w->col3[2] = 0x30;
    w->col3[3] = 0x80;
    w->rate3 = 0x387;
    w->k12e4 = 0x152;
    w->spin3 = 0x100;
    w->ra3 = 48.0f;
    w->rb3 = 16.0f;
    w->rc3 = 8.0f;
    w->rd3 = 8.0f;
    w->re3 = 4.0f;
    w->ncell3 = 1;
    w->tw3 = 64.0f;
    w->th3 = 64.0f;
    w->cells3[0] = 0;
    w->cells3[4] = 0;
    w->cells3[8] = 0x40;
    w->cells3[12] = 0x40;
    w->cells3[1] = 0x20;
    w->cells3[5] = 0x20;
    w->cells3[9] = 0x20;
    w->cells3[13] = 0x20;
    w->cells3[2] = 0x40;
    w->cells3[6] = 0;
    w->cells3[10] = 0x20;
    w->cells3[14] = 0x20;
    w->cells3[3] = 0;
    w->cells3[7] = 0x20;
    w->cells3[11] = 0x20;
    w->cells3[15] = 0x20;
    w->light_mode = 0;
    w->light_lv = 0;
    w->light_slot = 4;
    w->light_flags = 4;
    w->light_rgb[0] = 0xFF;
    w->light_rgb[1] = 0x20;
    w->light_rgb[2] = 0;
    return ret;
}
