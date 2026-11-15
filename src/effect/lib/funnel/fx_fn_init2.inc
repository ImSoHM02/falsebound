/*
 * Start state of the second part of the funnel effect (b000, b172, b173; the part fx_fn_update2 runs): loads five
 * textures (the result is 5 when one is missing, else 0), sets the stage, the sizes, rates and colours of the
 * sparks, the orbiting streams and the model shells, and fills the progress tables: 64 sparks (point k starts
 * at -k * 0x4000 / 64), two rings of 25 points (radius 64 and 84; the second table pair is 1.3 and 0.7 times
 * larger), eight shells, 40 streams and 128 motes.
 */
#include "effect/lib/funnel/fx_fn_init2_work.inc"

static s32 fx_fn_init2(void* unused0, s32 unused1, FxFnInit2Work* w)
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
    for (stream = 0; stream < 40; stream++) {
        w->prog40[stream] = ((s32)(stream * -0x4000)) / 40;
    }
    w->kc18 = 0.0f;
    w->cc38[0] = 0x50;
    w->cc38[1] = 0x68;
    w->cc38[2] = 0x80;
    w->cc38[3] = 0x10;
    w->cc38[4] = 4;
    w->cc38[5] = 4;
    w->cc38[6] = 4;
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
    w->k15c4 = 0;
    w->k15c8 = 0;
    w->k15cc = 3;
    w->k15d0 = 4;
    w->c15d4[0] = 0xFF;
    w->c15d4[1] = 0x20;
    w->c15d4[2] = 0;
    return ret;
}
