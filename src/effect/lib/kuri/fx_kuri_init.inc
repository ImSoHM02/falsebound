/*
 * Start state of Kuriboh's chain effect (z034, fn_12_54C): fx_chain8_init_p1 for FxKuriWork (the eight chains reach
 * the targets in turn, 80 spark pairs and 80 two-layer motes instead of 128 each) with its own rates, sizes and
 * colours: loads six textures (the result is 5 when one is missing, else 0), clears the chain states and the target
 * index, fills every progress table with its start values and sets the constants of each part and the light.
 */
static s32 fx_kuri_init(FxSlfCtl* ctl, s32 cmd, FxKuriWork* w)
{
    s32 ret;
    s32 i;
    s32 k;
    s32 part;
    u32 u;
    u32 v;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 5);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x16);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL
        && w->tex[5] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->w18 = 0;
    w->tick = 0;
    w->stage = 0;
    w->count = 8;
    w->cur = 0;
    w->w10c = 0;
    w->w110 = 0;
    w->w114 = 0;
    w->w11c = 0x200;
    w->w118 = 0;
    for (i = 0; i < w->count; i++) {
        w->grow[i] = 0;
        w->on[i] = 0;
    }
    w->rate_c = 0x400;
    w->width[0] = 1.0f;
    w->width[1] = 2.0f;
    w->grow_k = 8.0f;
    w->ring_step = 0x600;
    for (i = 0; i < 8; i++) {
        u = (i * -0x8000) / 8;
        w->prog_c[i][0] = u;
        for (k = 1; k < 8; k++) {
            w->prog_c[i][k] = u + (k * -w->ring_step) / 8;
        }
    }
    for (u = 0; u < 8; u++) {
        w->taper[u] = 1.0f - 0.3f * (f32)(s32)u / 8.0f;
    }
    for (part = 0; part <= 2; part++) {
        switch (part) {
        case 0:
            cr = 0x80;
            cg = 0x80;
            cb = 0x80;
            ca = 0xFF;
            break;
        case 1:
            cr = 0xFF;
            cg = 0x20;
            cb = 0;
            ca = 0x80;
            break;
        case 2:
            cr = 0xFF;
            cg = 0x20;
            cb = 0;
            ca = 0;
            break;
        }
        w->col[0][part] = cr;
        w->col[1][part] = cg;
        w->col[2][part] = cb;
        w->col[3][part] = ca;
        for (u = 1; u < 8; u++) {
            v = ca - ((s32)(ca * u)) / 8;
            w->col[3 + u][part] = v;
        }
    }
    for (part = 0; part < 8; part++) {
        for (v = 0; v < 32; v++) {
            w->prog[part][v] = ((s32)(v * -0x4000)) / 32;
            w->lap[part][v] = 0;
        }
    }
    w->col_g[0] = 0xFF;
    w->col_g[1] = 0x50;
    w->col_g[2] = 0x10;
    w->col_g[3] = 0x80;
    w->rate_g = 0x852;
    w->g14fc = 0x152;
    w->spin = 0x80;
    w->radius_base[0] = 0.5f;
    w->radius_base[1] = 0.5f;
    w->radius_base[2] = 1.0f;
    w->radius_base[3] = 3.0f;
    w->radius_base[4] = 2.0f;
    w->radius_base[5] = 1.0f;
    w->cells = 1;
    w->tex_w = 64.0f;
    w->tex_h = 64.0f;
    w->tx[0] = 0;
    w->ty[0] = 0;
    w->tw[0] = 0x40;
    w->th[0] = 0x40;
    w->tx[1] = 0x20;
    w->ty[1] = 0x20;
    w->tw[1] = 0x20;
    w->th[1] = 0x20;
    w->tx[2] = 0x40;
    w->ty[2] = 0;
    w->tw[2] = 0x20;
    w->th[2] = 0x20;
    w->tx[3] = 0;
    w->ty[3] = 0x20;
    w->tw[3] = 0x20;
    w->th[3] = 0x20;
    for (u = 0; u < 80; u++) {
        w->prog2[u] = ((s32)(u * -0x4000)) / 80;
        w->lap2[u] = 0;
    }
    w->flick2 = 0.0f;
    w->col2[0] = 0xFF;
    w->col2[1] = 0xD0;
    w->col2[2] = 0x80;
    w->col2[3] = 0xFF;
    w->rate2 = 0x513;
    w->step2 = 0;
    w->g1af8 = 0x152;
    w->g1afc = 0x200;
    w->r2 = 48.0f;
    w->size2 = 0.8f;
    w->size_swing2 = 1.0f;
    w->size_wobble2 = 0.2f;
    w->tw2 = 128.0f;
    w->th2 = 64.0f;
    w->cx2 = 0x10;
    w->cy2 = 0;
    w->cw2 = 0x10;
    w->ch2 = 0x10;
    for (u = 0; u < 80; u++) {
        w->prog3[u] = ((s32)(u * -0x4000)) / 80;
        w->lap3[u] = 0;
    }
    w->col3[0] = 0xFF;
    w->col3[1] = 0x60;
    w->col3[2] = 0x30;
    w->col3[3] = 0x40;
    w->col3[4] = 0x10;
    w->col3[5] = 0x14;
    w->col3[6] = 0x14;
    w->col3[7] = 0x80;
    w->rate3 = 0x200;
    w->step3 = 0;
    w->g1d9c = 0x152;
    w->spin3 = 0;
    w->r3 = 32.0f;
    w->size3 = 8.0f;
    w->size_swing3 = 12.0f;
    w->size_wobble3 = 4.0f;
    w->light_ph = 0;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lr = 0xFF;
    w->lg = 0x20;
    w->lb = 0;
    return ret;
}
