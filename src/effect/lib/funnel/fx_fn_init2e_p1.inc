/* Patched from fx_fn_init2e: same layout, other start values. */
/* Patched from fx_fn_init2: same layout, other start values. */
/*
 * Start state of the second part of the funnel effect (b000, b172, b173; the part fx_fn_update2 runs): loads five
 * textures (the result is 5 when one is missing, else 0), sets the stage, the sizes, rates and colours of the
 * sparks, the orbiting streams and the model shells, and fills the progress tables: 64 sparks (point k starts
 * at -k * 0x4000 / 64), two rings of 25 points (radius 64 and 84; the second table pair is 1.3 and 0.7 times
 * larger), eight shells, 40 streams and 128 motes.
 */
typedef struct FxFnInit2Work {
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
    /* 0x0060 */ u8 pad60[0xC];
    /* 0x006C */ f32 k6c;
    /* 0x0070 */ f32 k70;
    /* 0x0074 */ s32 k74;
    /* 0x0078 */ f32 k78;
    /* 0x007C */ s32 k7c;
    /* 0x0080 */ s32 k80;
    /* 0x0084 */ u8 c84[8];
    /* 0x008C */ s32 k8c;
    /* 0x0090 */ s32 k90;
    /* 0x0094 */ s16 k94;
    /* 0x0096 */ u8 pad96[0x2];
    /* 0x0098 */ s32 k98;
    /* 0x009C */ s32 k9c;
    /* 0x00A0 */ f32 ka0;
    /* 0x00A4 */ f32 ka4;
    /* 0x00A8 */ f32 ka8;
    /* 0x00AC */ f32 kac;
    /* 0x00B0 */ s16 hb0[6];
    /* 0x00BC */ u8 cbc[8];
    /* 0x00C4 */ s32 prog64[64];
    /* 0x01C4 */ s32 lap64[64];
    /* 0x02C4 */ s32 k2c4;
    /* 0x02C8 */ s32 k2c8;
    /* 0x02CC */ f32 k2cc;
    /* 0x02D0 */ f32 k2d0;
    /* 0x02D4 */ u8 c2d4[4];
    /* 0x02D8 */ s32 k2d8;
    /* 0x02DC */ u8 pad2dc[0x4BC - 0x2DC];
    /* 0x04BC */ Vec tb1[2][25];
    /* 0x0714 */ Vec tb2[2][25];
    /* 0x096C */ s32 k96c;
    /* 0x0970 */ s32 k970;
    /* 0x0974 */ s32 k974;
    /* 0x0978 */ s32 k978;
    /* 0x097C */ s32 k97c;
    /* 0x0980 */ s32 k980;
    /* 0x0984 */ s32 k984;
    /* 0x0988 */ s32 k988;
    /* 0x098C */ s32 k98c;
    /* 0x0990 */ u8 c990[8];
    /* 0x0998 */ u8 pad998[0xB78 - 0x998];
    /* 0x0B78 */ s32 prog40[40];
    /* 0x0C18 */ f32 kc18;
    /* 0x0C1C */ s32 kc1c;
    /* 0x0C20 */ s32 kc20;
    /* 0x0C24 */ s32 kc24;
    /* 0x0C28 */ f32 kc28;
    /* 0x0C2C */ f32 kc2c;
    /* 0x0C30 */ f32 kc30;
    /* 0x0C34 */ f32 kc34;
    /* 0x0C38 */ u8 cc38[8];
    /* 0x0C40 */ s32 kc40;
    /* 0x0C44 */ f32 kc44;
    /* 0x0C48 */ f32 kc48;
    /* 0x0C4C */ s16 hc4c[16];
    /* 0x0C6C */ u8 padc6c[0x126C - 0xC6C];
    /* 0x126C */ s32 prog128[128];
    /* 0x146C */ u8 pad146c[0x156C - 0x146C];
    /* 0x156C */ f32 k156c;
    /* 0x1570 */ s32 k1570;
    /* 0x1574 */ s32 k1574;
    /* 0x1578 */ s32 k1578;
    /* 0x157C */ f32 k157c;
    /* 0x1580 */ f32 k1580;
    /* 0x1584 */ f32 k1584;
    /* 0x1588 */ f32 k1588;
    /* 0x158C */ f32 k158c;
    /* 0x1590 */ f32 k1590;
    /* 0x1594 */ u8 c1594[4];
    /* 0x1598 */ s32 k1598;
    /* 0x159C */ f32 k159c;
    /* 0x15A0 */ f32 k15a0;
    /* 0x15A4 */ s16 h15a4[16];
    /* 0x15C4 */ s32 k15c4;
    /* 0x15C8 */ s32 k15c8;
    /* 0x15CC */ s32 k15cc;
    /* 0x15D0 */ s32 k15d0;
    /* 0x15D4 */ u8 c15d4[3];
} FxFnInit2Work;

static s32 fx_fn_init2e_p1(void* unused0, s32 unused1, FxFnInit2Work* w)
{
    u32 stream;
    s32 ring;
    s32 j;
    s32 ang;
    f32 radius;
    f32 zero;
    f32 base;
    s32 ret;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->k38 = 0;
    w->k3c = 0;
    w->k40 = 0;
    w->k50 = 0x150;
    w->k54 = 0x800;
    w->k58 = 24.0f;
    w->k5c = 16.0f;
    w->k7c = 0;
    w->k80 = 0x400;
    w->k6c = 6.0f;
    w->k70 = 6.0f;
    w->k70 = 2.0f;
    w->c84[0] = 0xFF;
    w->c84[1] = 0xC0;
    w->c84[2] = 0xA0;
    w->c84[3] = 0x60;
    w->c84[4] = 0xFF;
    w->c84[5] = 0x60;
    w->c84[6] = 0x0;
    w->c84[7] = 0x60;
    w->k74 = 0x800;
    w->k78 = 1.04999995f;
    w->ka0 = 400.0f;
    w->ka4 = 20.0f;
    w->ka8 = 20.0f;
    w->k8c = 0;
    w->k94 = 0;
    w->k98 = 0;
    w->kac = w->ka0;
    w->cbc[0] = 0x80;
    w->cbc[1] = 0x70;
    w->cbc[2] = 0x50;
    w->cbc[3] = 0xFF;
    w->cbc[4] = 0x60;
    w->cbc[5] = 0x10;
    w->cbc[7] = 0x60;
    w->cbc[6] = w->cbc[7];
    w->k90 = 0x1000;
    w->k9c = 0x200;
    w->hb0[0] = 0x80;
    w->hb0[1] = 0x80;
    w->hb0[2] = 0;
    w->hb0[3] = 0;
    w->hb0[4] = 0x20;
    w->hb0[5] = 0x20;
    w->k2c8 = 0x300;
    for (stream = 0; stream < 64; stream++) {
        w->prog64[stream] = ((s32)(stream * -0x4000)) / 64;
        w->lap64[stream] = 0;
    }
    w->k2c4 = 0x480;
    base = 400.0f;
    w->k2cc = base;
    w->k2d0 = 10.0f;
    w->c2d4[0] = 0xFF;
    w->c2d4[1] = 0xC0;
    w->c2d4[2] = 0x80;
    w->c2d4[3] = 0x60;
    zero = 0.0f;
    for (ring = 0; ring < 2; ring++) {
        radius = base + 200.0f * (f32)ring;
        for (j = 0; j <= 24; j++) {
            ang = (j << 16) / 24;
            w->tb1[ring][j].x = radius * math_sin(ang);
            w->tb1[ring][j].y = zero;
            w->tb1[ring][j].z = radius * math_sin(ang + 0x4000);
            if (ring == 0) {
                w->tb2[ring][j].x = 1.3f * (radius * math_sin(ang));
                w->tb2[ring][j].y = 0.0f;
                w->tb2[ring][j].z = 1.3f * (radius * math_sin(ang + 0x4000));
            } else {
                w->tb2[ring][j].x = 0.7f * (radius * math_sin(ang));
                w->tb2[ring][j].y = 0.0f;
                w->tb2[ring][j].z = 0.7f * (radius * math_sin(ang + 0x4000));
            }
        }
    }
    w->k96c = 0;
    w->k970 = -0x800;
    w->k974 = -0x1000;
    w->k978 = -0x1800;
    w->k97c = -0x2000;
    w->k980 = -0x2800;
    w->k984 = -0x3000;
    w->k988 = -0x3800;
    w->k98c = 0x300;
    w->k2d8 = 0;
    w->c990[0] = 0x80;
    w->c990[2] = 0x70;
    w->c990[4] = 0x60;
    w->c990[6] = 0;
    w->c990[1] = 0xFF;
    w->c990[3] = 0xC0;
    w->c990[5] = 0xA0;
    w->c990[7] = 0x80;
    for (stream = 0; stream < 40; stream++) {
        w->prog40[stream] = ((s32)(stream * -0x4000)) / 40;
    }
    w->kc18 = 0.0f;
    w->cc38[0] = 0x80;
    w->cc38[1] = 0x40;
    w->cc38[2] = 0x20;
    w->cc38[3] = 0x18;
    w->cc38[4] = 8;
    w->cc38[5] = 0x10;
    w->cc38[6] = 0x14;
    w->cc38[7] = 0x80;
    w->kc1c = 0x480;
    w->kc20 = 0x152;
    w->kc24 = 0x50;
    w->kc28 = 150.0f;
    w->kc2c = 40.0f;
    w->kc30 = 80.0f;
    w->kc34 = 40.0f;
    w->kc44 = 128.0f;
    w->kc48 = 64.0f;
    w->kc40 = 4;
    w->hc4c[0] = 0;
    w->hc4c[4] = 0x20;
    w->hc4c[8] = 0x20;
    w->hc4c[12] = 0x20;
    w->hc4c[1] = 0x20;
    w->hc4c[5] = 0x20;
    w->hc4c[9] = 0x20;
    w->hc4c[13] = 0x20;
    w->hc4c[2] = 0x40;
    w->hc4c[6] = 0x20;
    w->hc4c[10] = 0x20;
    w->hc4c[14] = 0x20;
    w->hc4c[3] = 0x60;
    w->hc4c[7] = 0x20;
    w->hc4c[11] = 0x20;
    w->hc4c[15] = 0x20;
    for (stream = 0; stream < 128; stream++) {
        w->prog128[stream] = ((s32)(stream * -0x4000)) / 128;
    }
    w->k156c = 1.0f;
    w->c1594[0] = 0x80;
    w->c1594[1] = 0x80;
    w->c1594[2] = 0x80;
    w->c1594[3] = 0x80;
    w->k1570 = 0x487;
    w->k1574 = 0x152;
    w->k1578 = 0x100;
    w->k157c = 10.0f;
    w->k1580 = 200.0f;
    w->k1584 = 1.0f;
    w->k1588 = 2.0f;
    w->k158c = 4.0f;
    w->k1590 = 2.0f;
    w->k1598 = 1;
    w->k159c = 128.0f;
    w->k15a0 = 64.0f;
    w->h15a4[0] = 0x60;
    w->h15a4[4] = 0x0;
    w->h15a4[8] = 0x20;
    w->h15a4[12] = 0x20;
    w->h15a4[1] = 0x20;
    w->h15a4[5] = 0x20;
    w->h15a4[9] = 0x20;
    w->h15a4[13] = 0x20;
    w->h15a4[2] = 0x40;
    w->h15a4[6] = 0;
    w->h15a4[10] = 0x20;
    w->h15a4[14] = 0x20;
    w->h15a4[3] = 0;
    w->h15a4[7] = 0x20;
    w->h15a4[11] = 0x20;
    w->h15a4[15] = 0x20;
    w->k15c4 = 0;
    w->k15c8 = 0;
    w->k15cc = 3;
    w->k15d0 = 4;
    w->c15d4[0] = 0xFF;
    w->c15d4[1] = 0x30;
    w->c15d4[2] = 0;
    return ret;
}
