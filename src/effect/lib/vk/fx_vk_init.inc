/*
 * Start state of z094 (fx_volley_init with the target bookkeeping and the Kuriboh-style impact): loads the five
 * textures (5 when one is missing), staggers the 12 shots over 1.5 flights, the trail sprites over 1/32 of a cycle, the
 * 128 spark pairs over 1/128 and the 64 motes over 1/64, and sets the rates, sizes and colours.
 */
static s32 fx_vk_init(FxWaveCtl* ctl, s32 cmd, FxVkWork* w)
{
    s32 ret;
    int i;
    int j;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x16);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->w38c = 0;
    w->frame = 0;
    w->stage = 0;
    w->count = 12;
    /* The stagger of _unresolved with the shot count as the target count (every hit is 0 here; _unresolved sets them
     * again on the first frame). */
    for (i = 0; i < w->count; i++) {
        if (w->count) {
            w->hit[i] = FX_DIV(FX_DIV(i, w->count) * -0x6000, FX_DIV(w->count, w->count));
        } else {
            w->hit[i] = FX_DIV(i * -0x6000, w->count);
        }
    }
    w->rate_fly = 0x150;
    w->rate_hit = 0x800;
    w->arc_r = 24.0f;
    w->arc_h = 16.0f;
    w->cur = 0;
    w->w378 = 0;
    w->w37c = 0;
    w->w380 = 0;
    w->w388 = 0x200;
    w->w384 = 0;
    w->col3dc[0] = 0x80;
    w->col3dc[1] = 0x80;
    w->col3dc[2] = 0x80;
    w->col3dc[3] = 0x80;
    w->size0 = 2.0f;
    w->size1 = 10.0f;
    w->grow = 6.0f;
    w->flicker = 1.15f;
    w->col_in[0] = 0x80;
    w->col_in[1] = 0x80;
    w->col_in[2] = 0x80;
    w->col_in[3] = 0xFF;
    w->col_mid[0] = 0;
    w->col_mid[1] = 0x80;
    w->col_mid[2] = 0x20;
    w->col_mid[3] = 0x80;
    w->col_out[0] = 0;
    w->col_out[1] = 0x40;
    w->col_out[2] = 0;
    w->col_out[3] = 0;
    for (i = 0; i < w->count; i++) {
        for (j = 0; j < 32; j++) {
            w->prog_t[i][j] = (j * -0x4000) / 32;
        }
    }
    w->rate_t = 0x279;
    w->spin_t = 0x118;
    w->t0 = 1.0f;
    w->t1 = 2.5f;
    w->t2 = 4.0f;
    w->t3 = 8.0f;
    w->t4 = 1.0f;
    w->col_t[0] = 0x30;
    w->col_t[1] = 0x80;
    w->col_t[2] = 0x30;
    w->col_t[3] = 0x20;
    for (i = 0; i < 128; i++) {
        w->prog2[i] = (i * -0x4000) / 128;
        w->lap2[i] = 0;
    }
    w->flick2 = 0.0f;
    w->col2[0] = 0x80;
    w->col2[1] = 0xFF;
    w->col2[2] = 0x80;
    w->col2[3] = 0xFF;
    w->rate2 = 0x413;
    w->step2 = 0;
    w->g1fb8 = 0x152;
    w->g1fbc = 0x200;
    w->r2 = 48.0f;
    w->size2 = 0.5f;
    w->size_swing2 = 1.5f;
    w->size_wobble2 = 0.2f;
    w->tw2 = 128.0f;
    w->th2 = 64.0f;
    w->cx2 = 0x10;
    w->cy2 = 0;
    w->cw2 = 0x10;
    w->ch2 = 0x10;
    for (i = 0; i < 64; i++) {
        w->prog3[i] = (i * -0x4000) / 64;
        w->lap3[i] = 0;
    }
    w->col3[0] = 0x60;
    w->col3[1] = 0xFF;
    w->col3[2] = 0x30;
    w->col3[3] = 0x40;
    w->col3[4] = 0x20;
    w->col3[5] = 0x30;
    w->col3[6] = 0x20;
    w->col3[7] = 0x80;
    w->rate3 = 0x200;
    w->step3 = 0;
    w->g21fc = 0x152;
    w->spin3 = 0;
    w->r3 = 32.0f;
    w->size3 = 6.0f;
    w->size_swing3 = 10.0f;
    w->size_wobble3 = 4.0f;
    w->light_ph = 0;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lcol[0] = 0;
    w->lcol[1] = 0xFF;
    w->lcol[2] = 0x20;
    return ret;
}
