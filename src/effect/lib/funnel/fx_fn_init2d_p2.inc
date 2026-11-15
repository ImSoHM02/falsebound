/* Patched from fx_fn_init2d: same layout, other start values. */
/* Patched from fx_fn_init2c: same layout, other start values. */
/* Patched from fx_fn_init2b: same layout, other start values. */
/*
 * Restart of the second part of the funnel effect (frame 0x37 of b000, b172, b173): the same fields as
 * fx_fn_init2 without the textures, with the larger sparks and the faster streams of the second phase.
 */
static s32 fx_fn_init2d_p2(void* unused0, s32 unused1, FxFnInit2Work* w)
{
    u32 stream;
    s32 ring;
    s32 j;
    s32 ang;
    f32 radius;
    f32 zero;
    s32 ret; /* never set: fx_fn_init2 without its texture loads; the original returns a leftover register value (the caller ignores it) */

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
    w->c84[1] = 0xC0;
    w->c84[2] = 0xA0;
    w->c84[3] = 0x60;
    w->c84[4] = 0xFF;
    w->c84[5] = 0xC0;
    w->c84[6] = 0x40;
    w->c84[7] = 0x60;
    w->k74 = 0x800;
    w->k78 = 1.04999995f;
    w->ka0 = 800.0f;
    w->ka4 = 10.0f;
    w->ka8 = 20.0f;
    w->k8c = 0;
    w->k94 = 0;
    w->k98 = 0;
    w->kac = w->ka0;
    w->cbc[0] = 0x80;
    w->cbc[1] = 0x70;
    w->cbc[2] = 0x50;
    w->cbc[3] = 0xFF;
    w->cbc[4] = 0xC0;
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
    w->k2cc = 1280.0f;
    w->k2d0 = 8.0f;
    w->c2d4[0] = 0xFF;
    w->c2d4[1] = 0xC0;
    w->c2d4[2] = 0x80;
    w->c2d4[3] = 0x60;
    zero = 0.0f;
    for (ring = 0; ring < 2; ring++) {
        radius = 500.0f + 200.0f * (f32)ring;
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
    w->cc38[1] = 0x50;
    w->cc38[2] = 0x30;
    w->cc38[3] = 0x20;
    w->cc38[4] = 0x10;
    w->cc38[5] = 0x14;
    w->cc38[6] = 0x18;
    w->cc38[7] = 0x80;
    w->kc1c = 0x280;
    w->kc20 = 0x152;
    w->kc24 = 0x50;
    w->kc28 = 300.0f;
    w->kc2c = 60.0f;
    w->kc30 = 100.0f;
    w->kc34 = 60.0f;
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
    w->k157c = 40.0f;
    w->k1580 = 480.0f;
    w->k1584 = 40.0f;
    w->k1588 = 5.0f;
    w->k158c = 2.5f;
    w->k1590 = 5.0f;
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
    w->c15d4[1] = 0x80;
    w->c15d4[2] = 0;
#ifdef TARGET_PC
    ret = 0;
#endif
    return ret;
}
