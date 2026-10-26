/*
 * Resets the effect's burst phase (level, flag and fade-out counter 0) and sets its size: the base size, or the
 * base size times the controller-wide factor at 0x2C when the phase is on. Inlined: the zero is a frontend temp, so
 * the compare reuses the zero register of the store loop before it.
 */
static inline void fx_slf271_burst_reset(FxSlf271Work* w)
{
    s32 zero = 0;

    w->w928 = zero;
    w->w930 = zero;
    w->w934 = zero;
    if (zero == 0) {
        w->w948 = w->w93c;
    } else {
        w->w948 = w->w93c * w->w2c;
    }
}

/*
 * Start state of effect z271 (fn_45_578; fx_slf_init with z271's sets and constants): loads four textures (1, 0x25,
 * 0x24, 0x17 of kind 4; the result is 5 when one is missing, else 0), sets the scale of the controller and fills the
 * sets: the progress of item i of a set of n is i * -(lag * k + 0x4000) / n (k = 32 for the orbiting streams, 6 for
 * set S, 64 with 0x8000 for the strands) and -i * 0x4000 / 12 for the discs; the lap counters are 0, and the rest are
 * the effect's own constants and the light (off, slot 3, type 4).
 */
static s32 fx_slf271_init(FxSlfCtl* ctl, s32 cmd, FxSlf271Work* w)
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
    w->rate_end = 0x300;
    w->lag_o = 0x487;
    for (i = 0; i < 32; i++) {
        w->prog_o[i] = (s32)(i * -(w->lag_o * 32 + 0x4000)) / 32;
        w->laps_o[i] = 0;
    }
    w->rate_o = 0x680;
    w->k_o = 50.0f;
    w->width_o = 0.5f;
    w->col_o[0] = 0x80;
    w->col_o[1] = 0x80;
    w->col_o[2] = 0xFF;
    w->col_o[3] = 0xFF;
    w->lag_s = 0x487;
    for (i = 0; i < 32; i++) {
        w->prog_s[i] = (s32)(i * -(w->lag_s * 6 + 0x4000)) / 32;
        w->laps_s[i] = 0;
    }
    w->rate_s = 0x680;
    w->k_s = 80.0f;
    w->width_s = 0.8f;
    w->col_s[0] = 0x80;
    w->col_s[1] = 0x80;
    w->col_s[2] = 0x80;
    w->col_s[3] = 0x60;
    w->grow_r1 = 0;
    w->grow_r2 = 0;
    w->rate_r = 0x200;
    w->w504 = 10.0f;
    w->w508 = 20.0f;
    w->w50c = 2.0f;
    w->col_ra[0] = 0xDF;
    w->col_ra[1] = 0xEF;
    w->col_ra[2] = 0xFF;
    w->col_ra[3] = 0x80;
    w->col_rb[0] = 0;
    w->col_rb[1] = 0x20;
    w->col_rb[2] = 0xFF;
    w->col_rb[3] = 0x80;
    w->w510 = 0xAAA;
    w->w514 = 1.05f;
    for (j = 0; j < 12; j++) {
        w->prog_d[j] = ((s32)(j * -0x4000)) / 12;
        w->r_d[j] = 10.0f;
        w->laps_d[j] = 0;
    }
    w->rate_d = 0x600;
    w->k_d = 2.0f;
    w->col_da[0] = 0xDF;
    w->col_da[1] = 0xEF;
    w->col_da[2] = 0xFF;
    w->col_da[3] = 0x80;
    w->col_db[0] = 0;
    w->col_db[1] = 0x20;
    w->col_db[2] = 0xFF;
    w->col_db[3] = 0x80;
    w->ph_d = 0xAAA;
    w->amp_d = 1.05f;
    w->lag_i = 0x380;
    for (i = 0; i < 64; i++) {
        w->prog_i[i] = (s32)(i * -(w->lag_i * 64 + 0x8000)) / 64;
        w->laps_i[i] = 0;
    }
    w->rate_i = 0x580;
    w->k_i = 16.0f;
    w->width_i = 4.0f;
    w->col_i[0] = 0x80;
    w->col_i[1] = 0x80;
    w->col_i[2] = 0xFF;
    w->col_i[3] = 0xFF;
    w->w93c = 400.0f;
    w->w940 = 10.0f;
    w->w944 = 20.0f;
    fx_slf271_burst_reset(w);
    w->w958[0] = 0x70;
    w->w958[1] = 0x78;
    w->w958[2] = 0x80;
    w->w958[3] = 0x10;
    w->w95c[0] = 0x40;
    w->w95c[1] = 0xFF;
    w->w95c[3] = 0xFF;
    w->w95c[2] = w->w95c[3];
    w->w92c = 0x1000;
    w->w938 = 0x200;
    w->w94c[0] = 0x80;
    w->w94c[1] = 0x80;
    w->w94c[2] = 0;
    w->w94c[3] = 0;
    w->w94c[4] = 0x20;
    w->w94c[5] = 0x20;
    w->w974 = 0;
    w->w968[0] = 0x60;
    w->w968[1] = 0x70;
    w->w968[2] = 0x80;
    w->w968[3] = 0;
    w->w96c[0] = 0x40;
    w->w96c[1] = 0x80;
    w->w96c[2] = 0x80;
    w->w960 = 800.0f;
    w->w964 = 80.0f;
    w->w970 = 0x400;
    w->w978 = 0x200;
    w->light_level = 0;
    w->light_t = 0;
    w->light_slot = 3;
    w->light_type = 4;
    w->light_rgb[0] = 0x20;
    w->light_rgb[1] = 0x40;
    w->light_rgb[2] = 0xFF;
    return ret;
}
