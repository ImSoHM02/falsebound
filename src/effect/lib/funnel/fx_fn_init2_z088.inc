/*
 * z088's copy of b002's fx_fn_init2_r1 (fn_24_6D0): the start of the funnel's second part, with other settings for the
 * 40 orbs and 128 motes in mode 0 (rate 0x280, radius 32, colours 0x28/0x20/0x18, the motes at rate 0x487 and sizes
 * 8/48/8) and b002's otherwise. The mode is a fourth parameter: _unresolved passes 0 at the start and 1 when it
 * restarts the part at frame 0x37.
 */
/*
 * Start state of the second part of the funnel effect (b000, b172, b173; the part fx_fn_update2 runs): loads five
 * textures (the result is 5 when one is missing, else 0), sets the stage, the sizes, rates and colours of the
 * sparks, the orbiting streams and the model shells, and fills the progress tables: 64 sparks (point k starts
 * at -k * 0x4000 / 64), two rings of 25 points (radius 64 and 84; the second table pair is 1.3 and 0.7 times
 * larger), eight shells, 40 streams and 128 motes.
 */
typedef struct FxFnInit2Work_z088 {
    /* 0x000 */ GameTexBuf* tex[5];
    /* 0x014 */ u8 pad14[0x4C];
    /* 0x060 */ s32 k38;
    /* 0x064 */ s32 k3c;
    /* 0x068 */ s32 k40;
    /* 0x06C */ u8 pad6C[0xC];
    /* 0x078 */ s32 k50;
    /* 0x07C */ s32 k54;
    /* 0x080 */ f32 k58;
    /* 0x084 */ f32 k5c;
    /* 0x088 */ u8 pad88[0xC];
    /* 0x094 */ f32 k6c;
    /* 0x098 */ f32 k70;
    /* 0x09C */ s32 k74;
    /* 0x0A0 */ f32 k78;
    /* 0x0A4 */ s32 k7c;
    /* 0x0A8 */ s32 k80;
    /* 0x0AC */ u8 c84[8];
    /* 0x0B4 */ s32 k8c;
    /* 0x0B8 */ s32 k90;
    /* 0x0BC */ s16 k94;
    /* 0x0BE */ u8 padBE[0x2];
    /* 0x0C0 */ s32 k98;
    /* 0x0C4 */ s32 k9c;
    /* 0x0C8 */ f32 ka0;
    /* 0x0CC */ f32 ka4;
    /* 0x0D0 */ f32 ka8;
    /* 0x0D4 */ f32 kac;
    /* 0x0D8 */ s16 hb0[6];
    /* 0x0E4 */ u8 cbc[8];
    /* 0x0EC */ s32 prog64[64];
    /* 0x1EC */ s32 lap64[64];
    /* 0x2EC */ s32 k2c4;
    /* 0x2F0 */ s32 k2c8;
    /* 0x2F4 */ f32 k2cc;
    /* 0x2F8 */ f32 k2d0;
    /* 0x2FC */ u8 c2d4[4];
    /* 0x300 */ s32 k2d8;
    /* 0x304 */ u8 pad304[0x1E0];
    /* 0x4E4 */ Vec tb1[2][25];
    /* 0x73C */ Vec tb2[2][25];
    /* 0x994 */ s32 k96c;
    /* 0x998 */ s32 k970;
    /* 0x99C */ s32 k974;
    /* 0x9A0 */ s32 k978;
    /* 0x9A4 */ s32 k97c;
    /* 0x9A8 */ s32 k980;
    /* 0x9AC */ s32 k984;
    /* 0x9B0 */ s32 k988;
    /* 0x9B4 */ s32 k98c;
    /* 0x9B8 */ u8 c990[8];
    /* 0x9C0 */ u8 pad9C0[0x1E0];
    /* 0xBA0 */ s32 prog40[40];
    /* 0xC40 */ f32 kc18;
    /* 0xC44 */ s32 kc1c;
    /* 0xC48 */ s32 kc20;
    /* 0xC4C */ s32 kc24;
    /* 0xC50 */ f32 kc28;
    /* 0xC54 */ f32 kc2c;
    /* 0xC58 */ f32 kc30;
    /* 0xC5C */ f32 kc34;
    /* 0xC60 */ u8 cc38[8];
    /* 0xC68 */ s32 kc40;
    /* 0xC6C */ f32 kc44;
    /* 0xC70 */ f32 kc48;
    /* 0xC74 */ s16 hc4c[16];
    /* 0xC94 */ u8 padC94[0x600];
    /* 0x1294 */ s32 prog128[128];
    /* 0x1494 */ u8 pad1494[0x100];
    /* 0x1594 */ f32 k156c;
    /* 0x1598 */ s32 k1570;
    /* 0x159C */ s32 k1574;
    /* 0x15A0 */ s32 k1578;
    /* 0x15A4 */ f32 k157c;
    /* 0x15A8 */ f32 k1580;
    /* 0x15AC */ f32 k1584;
    /* 0x15B0 */ f32 k1588;
    /* 0x15B4 */ f32 k158c;
    /* 0x15B8 */ f32 k1590;
    /* 0x15BC */ u8 c1594[4];
    /* 0x15C0 */ s32 k1598;
    /* 0x15C4 */ f32 k159c;
    /* 0x15C8 */ f32 k15a0;
    /* 0x15CC */ s16 h15a4[16];
    /* 0x15EC */ s32 k15c4;
    /* 0x15F0 */ s32 k15c8;
    /* 0x15F4 */ s32 k15cc;
    /* 0x15F8 */ s32 k15d0;
    /* 0x15FC */ u8 c15d4[3];
} FxFnInit2Work_z088;

static s32 fx_fn_init2_z088(void* unused0, s32 unused1, FxFnInit2Work_z088* w, s32 mode)
{
    u32 stream;
    s32 ring;
    s32 j;
    s32 ang;
    f32 radius;
    f32 zero;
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
    w->k6c = 3.0f;
    w->k70 = 3.0f;
    w->k70 = 2.0f;
    w->c84[0] = 0xFF;
    w->c84[1] = 0xB0;
    w->c84[2] = 0xB0;
    w->c84[3] = 0x60;
    w->c84[4] = 0xFF;
    w->c84[5] = 0x40;
    w->c84[6] = 0x40;
    w->c84[7] = 0x60;
    w->k74 = 0x800;
    w->k78 = 1.04999995f;
    w->ka0 = 40.0f;
    w->ka4 = 1.0f;
    w->ka8 = 2.0f;
    w->k8c = 0;
    w->k94 = 0;
    w->k98 = 0;
    w->kac = w->ka0;
    w->cbc[0] = 0x80;
    w->cbc[1] = 0x70;
    w->cbc[2] = 0x70;
    w->cbc[3] = 0xFF;
    w->cbc[4] = 0x40;
    w->cbc[5] = 0x40;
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
    w->k2cc = 60.0f;
    w->k2d0 = 0.5f;
    w->c2d4[0] = 0x80;
    w->c2d4[1] = 0x80;
    w->c2d4[2] = 0x80;
    w->c2d4[3] = 0x60;
    zero = 0.0f;
    for (ring = 0; ring < 2; ring++) {
        radius = 64.0f + 20.0f * (f32)ring;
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
    w->c990[0] = 0;
    w->c990[2] = 0x80;
    w->c990[4] = 0x80;
    w->c990[6] = 0;
    w->c990[1] = 0xC0;
    w->c990[3] = 0xD0;
    w->c990[5] = 0xFF;
    w->c990[7] = 0x80;
    if (mode == 0) {
        for (stream = 0; stream < 40; stream++) {
            w->prog40[stream] = ((s32)(stream * -0x4000)) / 40;
        }
        w->kc18 = 0.0f;
        w->cc38[0] = 0x50;
        w->cc38[1] = 0x68;
        w->cc38[2] = 0x80;
        w->cc38[3] = 0x28;
        w->cc38[4] = 0x20;
        w->cc38[5] = 0x18;
        w->cc38[6] = 0x10;
        w->cc38[7] = 0x80;
        w->kc1c = 0x280;
        w->kc20 = 0x152;
        w->kc24 = 0x50;
        w->kc28 = 32.0f;
        w->kc2c = 8.0f;
        w->kc30 = 10.0f;
        w->kc34 = 3.0f;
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
        w->k157c = 8.0f;
        w->k1580 = 48.0f;
        w->k1584 = 8.0f;
        w->k1588 = 1.0f;
        w->k158c = 0.5f;
        w->k1590 = 1.0f;
        w->k1598 = 1;
        w->k159c = 128.0f;
        w->k15a0 = 64.0f;
        w->h15a4[0] = 0x20;
        w->h15a4[4] = 0x20;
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
    } else {
        for (stream = 0; stream < 40; stream++) {
            w->prog40[stream] = ((s32)(stream * -0x4000)) / 40;
        }
        w->kc18 = 0.0f;
        w->cc38[0] = 0x50;
        w->cc38[1] = 0x68;
        w->cc38[2] = 0x80;
        w->cc38[3] = 0x10;
        w->cc38[4] = 0x10;
        w->cc38[5] = 0x10;
        w->cc38[6] = 0x10;
        w->cc38[7] = 0x80;
        w->kc1c = 0x580;
        w->kc20 = 0x152;
        w->kc24 = 0x50;
        w->kc28 = 20.0f;
        w->kc2c = 8.0f;
        w->kc30 = 8.0f;
        w->kc34 = 3.0f;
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
        w->k1570 = 0x587;
        w->k1574 = 0x152;
        w->k1578 = 0x100;
        w->k157c = 1.0f;
        w->k1580 = 30.0f;
        w->k1584 = 2.0f;
        w->k1588 = 1.0f;
        w->k158c = 0.5f;
        w->k1590 = 1.0f;
        w->k1598 = 1;
        w->k159c = 128.0f;
        w->k15a0 = 64.0f;
        w->h15a4[0] = 0x20;
        w->h15a4[4] = 0x20;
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
    }
    w->k15c4 = 0;
    w->k15c8 = 0;
    w->k15cc = 3;
    w->k15d0 = 4;
    w->c15d4[0] = 0xFF;
    w->c15d4[1] = 0x20;
    w->c15d4[2] = 0;
    return ret;
}
