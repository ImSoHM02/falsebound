/*
 * Start state of part B of the b007 family (fxbeam_rings.h): loads the three textures (the result is 5 when one is missing),
 * resets the controller's scale, and gives the five groups their start progress: the sprite clusters
 * -i * 0x6000 / 10, the five rings of a group -m * 0x1800, the strip pairs -i * 0x4000 / 5. Then the rates, sizes and
 * colours of the three kinds and the point light.
 */
static s32 fx_b7_b_init(FxWaveCtl* ctl, s32 cmd, FxB7BWork* w)
{
    s32 ret;
    int i;
    int m;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 7);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x26);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->k28 = 0;
    for (i = 0; i < 5; i++) {
        w->active[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        w->prog_a[i] = (i * -0x6000) / 10;
        w->done_a[i] = 0;
    }
    w->rate_a = 0x280;
    w->spin_a = 0x50;
    w->spin_b = 0x80;
    w->sphere_amp = 20.0f;
    w->sphere_r = 4.0f;
    w->cluster_ratio = 0.8f;
    w->size_grow = 16.0f;
    w->size_base = 4.0f;
    w->col_a[0] = 0x80;
    w->col_a[1] = 0x40;
    w->col_a[2] = 0x20;
    w->col_a[3] = 0x40;
    w->col_b[0] = 0x18;
    w->col_b[1] = 0x20;
    w->col_b[2] = 0x20;
    w->col_b[3] = 0x80;
    for (i = 0; i < 5; i++) {
        for (m = 0; m < 5; m++) {
            w->prog_b[i][m] = m * -0x1800;
            w->done_b[i][m] = 0;
        }
    }
    w->rate_b = 0x400;
    w->rad_b = 80.0f;
    w->wid_b = 10.0f;
    w->col_r1[0] = 0x80;
    w->col_r1[1] = 0x50;
    w->col_r1[2] = 0x40;
    w->col_r2[0] = 0xFF;
    w->col_r2[1] = 0x40;
    w->col_r2[2] = 0x20;
    w->amax_r = 0x40;
    for (i = 0; i < 5; i++) {
        w->prog_c[i] = (i * -0x4000) / 5;
        w->done_c[i] = 0;
    }
    w->rate_c = 0x380;
    w->arc_r = 32.0f;
    w->arc_amp = 32.0f;
    w->width_c = 2.0f;
    w->lag_c = 2560.0f;
    w->lift_c = 8.0f;
    w->col_c1[0] = 0xFF;
    w->col_c1[1] = 0x40;
    w->col_c1[2] = 0;
    w->col_c2[0] = 0xFF;
    w->col_c2[1] = 0x20;
    w->col_c2[2] = 0;
    w->amax_c = 0xFF;
    w->light_mode = 0;
    w->light_lv = 0;
    w->light_slot = 4;
    w->light_flags = 4;
    w->light_rgb[0] = 0xFF;
    w->light_rgb[1] = 0x20;
    w->light_rgb[2] = 0;
    return ret;
}
