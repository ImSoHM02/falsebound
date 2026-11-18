/*
 * Resets the effect's burst phase (level, flag and fade-out counter 0) and sets its size: the base size, or the
 * base size times the controller-wide factor at 0x2C when the phase is on.
 */
static inline void fx_z110_burst_reset(FxZ110Work* w)
{
    s32 zero = 0;

    w->burst_prog = zero;
    w->burst_full = zero;
    w->burst_fade = zero;
    if (zero == 0) {
        w->burst_size = w->burst_base_size;
    } else {
        w->burst_size = w->burst_base_size * w->size;
    }
}

/*
 * Start state of z110 (fn_27_7C4): fx_slf_init (fxslifer.h) for z110's sets: textures 1, 0x25, 0x24, 0x17 (the result is 5
 * when one is missing, else 0). Progress i * -(lag * 0x4000 / 32 + 0x4000) / 32 for the 32 orbiting sprites and the
 * 32 strands, -i * 0x4000 / 48 for the streams and / 10 for the discs. Blue ring and disc colours, the light off in
 * slot 3, type 4.
 */
static s32 fx_z110_init(FxSlfCtl* ctl, s32 cmd, FxZ110Work* w)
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
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->w28 = -1;
    w->w38 = 0;
    w->size = 2.5f;
    w->fade = 0;
    w->rate_end = 0x300;
    w->lag_o = 0x300;
    for (i = 0; i < 32; i++) {
        w->prog_o[i] = (s32)(i * -(w->lag_o * 32 + 0x4000)) / 32;
        w->laps_o[i] = 0;
    }
    w->rate_o = 0x480;
    w->k_o = 60.0f;
    w->width_o = 0.6f;
    w->col_o[0] = 0x80;
    w->col_o[1] = 0x80;
    w->col_o[2] = 0x80;
    w->col_o[3] = 0x60;
    w->lag_s = 0x350;
    for (i = 0; i < 48; i++) {
        w->prog_s[i] = ((s32)(i * -0x4000)) / 48;
        w->laps_s[i] = 0;
    }
    w->rate_s = 0x480;
    w->k_s = 20.0f;
    w->width_s = 0.3f;
    w->col_s[0] = 0x80;
    w->col_s[1] = 0x80;
    w->col_s[2] = 0x80;
    w->col_s[3] = 0x60;
    w->grow_r1 = 0;
    w->grow_r2 = 0;
    w->rate_r = 0x200;
    w->radius = 6.0f;
    w->w468 = 12.0f;
    w->outer_scale = 2.0f;
    w->col_ra[0] = 0xDF;
    w->col_ra[1] = 0xEF;
    w->col_ra[2] = 0xFF;
    w->col_ra[3] = 0x80;
    w->col_rb[0] = 0;
    w->col_rb[1] = 0x20;
    w->col_rb[2] = 0xFF;
    w->col_rb[3] = 0x80;
    w->odd_base = 0x800;
    w->odd_mul = 1.05f;
    for (j = 0; j < 10; j++) {
        w->prog_d[j] = ((s32)(j * -0x4000)) / 10;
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
    for (i = 0; i < 32; i++) {
        w->prog_i[i] = (s32)(i * -(w->lag_i * 32 + 0x4000)) / 32;
        w->laps_i[i] = 0;
    }
    w->rate_i = 0x450;
    w->k_i = 32.0f;
    w->width_i = 4.0f;
    w->col_i[0] = 0x80;
    w->col_i[1] = 0x80;
    w->col_i[2] = 0x80;
    w->col_i[3] = 0x60;
    w->burst_base_size = 30.0f;
    w->width_a = 0.5f;
    w->width_b = 1.0f;
    fx_z110_burst_reset(w);
    w->col_a[0] = 0x70;
    w->col_a[1] = 0x78;
    w->col_a[2] = 0x80;
    w->col_a[3] = 0x10;
    w->w78c[0] = 0x40;
    w->w78c[1] = 0xFF;
    w->w78c[3] = 0xFF;
    w->w78c[2] = w->w78c[3];
    w->burst_rate = 0x1000;
    w->helix_spin = 0x200;
    w->w77c[0] = 0x80;
    w->w77c[1] = 0x80;
    w->w77c[2] = 0;
    w->w77c[3] = 0;
    w->w77c[4] = 0x20;
    w->w77c[5] = 0x20;
    w->stage3_prog = 0;
    w->w798[0] = 0x60;
    w->w798[1] = 0x70;
    w->w798[2] = 0x80;
    w->w798[3] = 0x10;
    w->w79c[0] = 0x40;
    w->w79c[1] = 0x80;
    w->w79c[2] = 0x80;
    w->w790 = 80.0f;
    w->w794 = 8.0f;
    w->phase2 = 0x800;
    w->stage3_rate = 0x200;
    w->light_level = 0;
    w->light_t = 0;
    w->light_slot = 3;
    w->light_type = 4;
    w->light_rgb[0] = 0x20;
    w->light_rgb[1] = 0x40;
    w->light_rgb[2] = 0xFF;
    return ret;
}
