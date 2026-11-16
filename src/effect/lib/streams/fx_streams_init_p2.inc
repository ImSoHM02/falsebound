/*
 * Resets the effect's burst phase (level, flag and fade-out counter 0) and sets its size: the base size, or the
 * base size times the controller-wide factor at 0x2C when the phase is on.
 */
static inline void fx_streams_burst_reset_p2(FxStreamsWork* w)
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
    int i;
    int j;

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
    w->rate_end = 0x400;
    w->lag_g = 0x300;
    for (i = 0; i < 100; i++) {
        w->prog_g[i] = (i * -16384) / 100;
        w->laps_g[i] = 0;
    }
    w->rate_g = 0x480;
    w->k_g = 60.0f;
    w->orbit64c_width = 0.6f;
    w->col_g[0] = 0x80;
    w->col_g[1] = 0x80;
    w->col_g[2] = 0x80;
    w->col_g[3] = 0x60;
    w->lag_s = 0x350;
    for (i = 0; i < 80; i++) {
        w->prog_s[i] = (i * -16384) / 80;
        w->laps_s[i] = 0;
    }
    w->rate_s = 0x480;
    w->k_s = 40.0f;
    w->width_s = 0.3f;
    w->col_s[0] = 0x80;
    w->col_s[1] = 0x80;
    w->col_s[2] = 0x80;
    w->col_s[3] = 0x60;
    w->band2c_prog = 0;
    w->w640 = 0;
    w->rate_w = 0x400;
    w->w628 = 10.0f;
    w->w62c = 20.0f;
    w->band2c_outer_scale = 3.0f;
    w->band2_centre_color[0] = 0xDF;
    w->band2_centre_color[1] = 0xEF;
    w->band2_centre_color[2] = 0xFF;
    w->band2_centre_color[3] = 0x80;
    w->band2_centre_color[4] = 0;
    w->band2_centre_color[5] = 0x20;
    w->band2_centre_color[6] = 0xFF;
    w->band2_centre_color[7] = 0x80;
    w->band2c_ph = 0x800;
    w->band2c_amp = 1.05f;
    for (j = 0; j < 16; j++) {
        w->prog_h[j] = (j * -16384) / 16;
        w->rings16x2_radius[j] = 16.0f;
        w->laps_h[j] = 0;
    }
    w->rate_h = 0x600;
    w->rings16x2_outer_scale = 2.0f;
    w->discs16_centre_color[0] = 0xDF;
    w->discs16_centre_color[1] = 0xEF;
    w->discs16_centre_color[2] = 0xFF;
    w->discs16_centre_color[3] = 0x80;
    w->discs16_centre_color[4] = 0;
    w->discs16_centre_color[5] = 0x20;
    w->discs16_centre_color[6] = 0xFF;
    w->discs16_centre_color[7] = 0x80;
    w->rings16x2_odd_base = 0x800;
    w->rings16x2_odd_mul = 1.05f;
    w->lag_i = 0x480;
    for (i = 0; i < 32; i++) {
        w->prog_i[i] = (i * -32768) / 32;
        w->laps_i[i] = 0;
    }
    w->rate_i = 0x580;
    w->k_i = 32.0f;
    w->width_i = 4.0f;
    w->col_i[0] = 0x80;
    w->col_i[1] = 0x80;
    w->col_i[2] = 0x80;
    w->col_i[3] = 0x60;
    w->burst_base_size = 48.0f;
    w->size_a = 1.0f;
    w->size_b = 4.0f;
    fx_streams_burst_reset_p2(w);
    w->col_a[0] = 0x70;
    w->col_a[1] = 0x78;
    w->col_a[2] = 0x80;
    w->col_a[3] = 0x10;
    w->w9e0[0] = 0x40;
    w->w9e0[1] = 0xFF;
    w->w9e0[3] = 0xFF;
    w->w9e0[2] = w->w9e0[3];
    w->burst_rate = 0x1000;
    w->helix_spin = 0x200;
    w->w9d0[0] = 0x80;
    w->w9d0[1] = 0x80;
    w->w9d0[2] = 0;
    w->w9d0[3] = 0;
    w->w9d0[4] = 0x20;
    w->w9d0[5] = 0x20;
    w->stage3_prog = 0;
    w->w9ec[0] = 0x60;
    w->w9ec[1] = 0x70;
    w->w9ec[2] = 0x80;
    w->w9ec[3] = 0x10;
    w->w9f0[0] = 0x40;
    w->w9f0[1] = 0x80;
    w->w9f0[2] = 0x80;
    w->halo33b_radius = 80.0f;
    w->halo33b_width = 8.0f;
    w->halo33b_ph = 0x400;
    w->stage3_rate = 0x200;
    w->light_level = 0;
    w->wa04 = 0;
    w->light_slot = 3;
    w->light_type = 4;
    w->light_rgb[0] = 0x20;
    w->light_rgb[1] = 0x40;
    w->light_rgb[2] = 0xFF;
    return ret;
}
