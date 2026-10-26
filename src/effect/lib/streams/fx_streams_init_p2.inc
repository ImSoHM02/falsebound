/*
 * Resets the effect's burst phase (level, flag and fade-out counter 0) and sets its size: the base size, or the
 * base size times the controller-wide factor at 0x2C when the phase is on. Inlined: the zero is a frontend temp, so
 * the compare reuses the zero register of the store loop before it.
 */
static inline void fx_streams_burst_reset_p2(FxStreamsWork* w)
{
    s32 zero = 0;

    w->w9ac = zero;
    w->w9b4 = zero;
    w->w9b8 = zero;
    if (zero == 0) {
        w->w9cc = w->w9c0;
    } else {
        w->w9cc = w->w9c0 * w->w2c;
    }
}

/* Patched from fx_streams_init: same layout, other start values. */
/*
 * Start state of a stream burst: loads four textures (the result is 5 when one is missing, else 0), sets the scale of
 * the controller and fills the stream sets: the progress of stream i of a set of n is -i * 0x4000 / n (the streams
 * follow each other; set I wraps at 0x8000), the lap counters are 0, and the rest are the effect's own constants
 * (rates, sizes, colours, texture windows) and the light (off, slot 3, type 4).
 */
static s32 fx_streams_init_p2(FxWaveCtl* ctl, s32 cmd, FxStreamsWork* w)
{
    s32 ret;
    u32 i;
    u32 j;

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
    w->w38 = 0;
    w->w2c = 2.5f;
    w->fade = 0;
    w->rate_end = 0x400;
    w->lag_g = 0x300;
    for (i = 0; i < 100; i++) {
        w->prog_g[i] = ((s32)(i * -16384)) / 100;
        w->laps_g[i] = 0;
    }
    w->rate_g = 0x480;
    w->k_g = 60.0f;
    w->w368 = 0.6f;
    w->col_g[0] = 0x80;
    w->col_g[1] = 0x80;
    w->col_g[2] = 0x80;
    w->col_g[3] = 0x60;
    w->lag_s = 0x350;
    for (i = 0; i < 80; i++) {
        w->prog_s[i] = ((s32)(i * -16384)) / 80;
        w->laps_s[i] = 0;
    }
    w->rate_s = 0x480;
    w->k_s = 40.0f;
    w->width_s = 0.3f;
    w->col_s[0] = 0x80;
    w->col_s[1] = 0x80;
    w->col_s[2] = 0x80;
    w->col_s[3] = 0x60;
    w->w63c = 0;
    w->w640 = 0;
    w->rate_w = 0x400;
    w->w628 = 10.0f;
    w->w62c = 20.0f;
    w->w630 = 3.0f;
    w->w648[0] = 0xDF;
    w->w648[1] = 0xEF;
    w->w648[2] = 0xFF;
    w->w648[3] = 0x80;
    w->w648[4] = 0;
    w->w648[5] = 0x20;
    w->w648[6] = 0xFF;
    w->w648[7] = 0x80;
    w->w634 = 0x800;
    w->w638 = 1.05f;
    for (j = 0; j < 16; j++) {
        w->prog_h[j] = ((s32)(j * -16384)) / 16;
        w->w710[j] = 16.0f;
        w->laps_h[j] = 0;
    }
    w->rate_h = 0x600;
    w->w750 = 2.0f;
    w->w7e0[0] = 0xDF;
    w->w7e0[1] = 0xEF;
    w->w7e0[2] = 0xFF;
    w->w7e0[3] = 0x80;
    w->w7e0[4] = 0;
    w->w7e0[5] = 0x20;
    w->w7e0[6] = 0xFF;
    w->w7e0[7] = 0x80;
    w->w754 = 0x800;
    w->w758 = 1.05f;
    w->lag_i = 0x480;
    for (i = 0; i < 32; i++) {
        w->prog_i[i] = ((s32)(i * -32768)) / 32;
        w->laps_i[i] = 0;
    }
    w->rate_i = 0x580;
    w->k_i = 32.0f;
    w->width_i = 4.0f;
    w->col_i[0] = 0x80;
    w->col_i[1] = 0x80;
    w->col_i[2] = 0x80;
    w->col_i[3] = 0x60;
    w->w9c0 = 48.0f;
    w->w9c4 = 1.0f;
    w->w9c8 = 4.0f;
    fx_streams_burst_reset_p2(w);
    w->w9dc[0] = 0x70;
    w->w9dc[1] = 0x78;
    w->w9dc[2] = 0x80;
    w->w9dc[3] = 0x10;
    w->w9e0[0] = 0x40;
    w->w9e0[1] = 0xFF;
    w->w9e0[3] = 0xFF;
    w->w9e0[2] = w->w9e0[3];
    w->w9b0 = 0x1000;
    w->w9bc = 0x200;
    w->w9d0[0] = 0x80;
    w->w9d0[1] = 0x80;
    w->w9d0[2] = 0;
    w->w9d0[3] = 0;
    w->w9d0[4] = 0x20;
    w->w9d0[5] = 0x20;
    w->w9f8 = 0;
    w->w9ec[0] = 0x60;
    w->w9ec[1] = 0x70;
    w->w9ec[2] = 0x80;
    w->w9ec[3] = 0x10;
    w->w9f0[0] = 0x40;
    w->w9f0[1] = 0x80;
    w->w9f0[2] = 0x80;
    w->w9e4 = 80.0f;
    w->w9e8 = 8.0f;
    w->w9f4 = 0x400;
    w->w9fc = 0x200;
    w->light_level = 0;
    w->wa04 = 0;
    w->light_slot = 3;
    w->light_type = 4;
    w->light_rgb[0] = 0x20;
    w->light_rgb[1] = 0x40;
    w->light_rgb[2] = 0xFF;
    return ret;
}
