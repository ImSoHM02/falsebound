/* Patched from fx_beam_init: same layout, other start values. */
/*
 * Start state of the b008 family's beam effect: loads four textures (the result is 5 when one is missing, else 0),
 * resets the controller's scale and fills the work area: every part's progress follows the part before it (part
 * k of n starts at -k * 0x4000 / n), laps are 0, and the rates, sizes, colours and light of the parts are the
 * effect's own constants.
 */
static s32 fx_beam_init_p1(FxWaveCtl* ctl, s32 unused, FxBeamTop* w)
{
    u32 u;
    s32 ret;
    u32 v;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x17);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL) {
        ret = 0;
    } else {
        ret = 5;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->w28 = -1;
    w->w34 = 0;
    w->size = 2.5f;
    w->w30 = 0;
    w->w23c = 0x300;
    for (u = 0; u < 64; u++) {
        w->prog3[u] = ((s32)(u * -0x4000)) / 64;
        w->lap3[u] = 0;
    }
    w->rate3 = 0x480;
    w->f240 = 80.0f;
    w->f244 = 1.0f;
    w->c248[0] = 0x80;
    w->c248[1] = 0x80;
    w->c248[2] = 0x80;
    w->c248[3] = 0x60;
    w->w45c = 0x350;
    for (u = 0; u < 64; u++) {
        w->prog1[u] = ((s32)(u * -0x4000)) / 64;
        w->lap1[u] = 0;
    }
    w->rate1 = 0x480;
    w->f460 = 40.0f;
    w->f464 = 0.800000012f;
    w->c468[0] = 0x80;
    w->c468[1] = 0x80;
    w->c468[2] = 0x80;
    w->c468[3] = 0x60;
    w->k498 = 0;
    w->k49c = 0;
    w->k4a0 = 0x400;
    w->f484 = 6.0f;
    w->f488 = 12.0f;
    w->f48c = 2.0f;
    w->c4a4[0] = 0xDF;
    w->c4a4[1] = 0xEF;
    w->c4a4[2] = 0xFF;
    w->c4a4[3] = 0x80;
    w->c4a4[4] = 0;
    w->c4a4[5] = 0x20;
    w->c4a4[6] = 0xFF;
    w->c4a4[7] = 0x80;
    w->w490 = 0x800;
    w->f494 = 1.05f;
    for (v = 0; v < 16; v++) {
        w->prog4[v] = ((s32)(v * -0x4000)) / 16;
        w->f56c[v] = 16.0f;
        w->lap4[v] = 0;
    }
    w->rate4 = 0x500;
    w->f5ac = 2.0f;
    w->c63c[0] = 0xDF;
    w->c63c[1] = 0xEF;
    w->c63c[2] = 0xFF;
    w->c63c[3] = 0x80;
    w->c63c[4] = 0;
    w->c63c[5] = 0x20;
    w->c63c[6] = 0xFF;
    w->c63c[7] = 0x80;
    w->w5b0 = 0x800;
    w->f5b4 = 1.05f;
    w->w794 = 0x400;
    for (u = 0; u < 32; u++) {
        w->prog2[u] = ((s32)(u * -0x4000)) / 32;
        w->lap2[u] = 0;
    }
    w->rate2 = 0x420;
    w->f798 = 32.0f;
    w->f79c = 6.0f;
    w->c7a0[0] = 0x80;
    w->c7a0[1] = 0x80;
    w->c7a0[2] = 0x80;
    w->c7a0[3] = 0x60;
    w->f7b8 = 30.0f;
    w->f7bc = 2.0f;
    w->f7c0 = 2.0f;
    w->k7a4 = 0;
    w->k7ac = 0;
    w->k7b0 = 0;
    for (u = 0; u < 1; u++) {
        if (u == 0) {
            w->f7c4 = w->f7b8;
        } else {
            w->f7c4 = w->f7b8 * w->size;
        }
    }
    w->c7d4[0] = 0x70;
    w->c7d4[1] = 0x78;
    w->c7d4[2] = 0x80;
    w->c7d4[3] = 0x10;
    w->c7d4[4] = 0x40;
    w->c7d4[5] = 0xFF;
    w->c7d4[7] = 0xFF;
    w->c7d4[6] = w->c7d4[7];
    w->k7a8 = 0x1000;
    w->w7b4 = 0x200;
    w->h7c8[0] = 0x80;
    w->h7c8[1] = 0x80;
    w->h7c8[2] = 0;
    w->h7c8[3] = 0;
    w->h7c8[4] = 0x20;
    w->h7c8[5] = 0x20;
    w->k7f0 = 0;
    w->c7e4[0] = 0x60;
    w->c7e4[1] = 0x70;
    w->c7e4[2] = 0x80;
    w->c7e4[3] = 0x10;
    w->c7e4[4] = 0x40;
    w->c7e4[5] = 0x80;
    w->c7e4[6] = 0x80;
    w->f7dc = 80.0f;
    w->f7e0 = 10.0f;
    w->w7ec = 0x400;
    w->k7f4 = 0x200;
    w->light_lv = 0;
    w->k7fc = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lr = 0x20;
    w->lg = 0x40;
    w->lb = 0xFF;
    return ret;
}
