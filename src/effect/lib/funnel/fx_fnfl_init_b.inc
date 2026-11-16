/* Patched from fx_fnfl_init: same layout, other start values (b130: two path points, other texture and colours). */
/*
 * Start state of the funnel-and-flare effect (b149, b157, b130): loads three textures (the result is 5 when one is
 * missing, else 0), sets the scale of the controller, the stage of the two helices (the n/fade/colour columns
 * [0] and [1], the second one scaled by outer_scale), the 5 x 7 colour table of the sparks and the progress tables of the
 * 40 streams and the 128 motes (point u starts at -u * 0x4000 / n). The flare part's own start (fx_flare_init_p*)
 * is a separate function.
 */
static s32 fx_fnfl_init_b(FxWaveCtl* ctl, s32 unused1, FxFnFlWork* w)
{
    int part;
    s32 k;
    s32 ret;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x31);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 2);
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
    w->k58 = -1;
    w->idx = 0;
    w->npts = 2;
    w->outer_scale = 1.5f;
    w->sweep_end = 0;
    w->sweep_end_rate = 0x800;
    w->sweep_start = 0;
    w->sweep_start_rate = 0x800;
    w->fnline_flicker_scale = 1.1f;
    w->ring_grow0 = 0;
    w->k[0][0] = 5.0f;
    w->k[0][1] = 10.0f;
    w->ring_grow1 = 0;
    w->k[1][0] = 10.0f;
    w->k[1][1] = 20.0f;
    w->ring_grow_rate = 0x300;
    w->ring_fade = 0x4000;
    w->ring_fade_rate = 0x400;
    w->ca[0] = 0xFF;
    w->ca[1] = 0xC0;
    w->ca[2] = 0xA0;
    w->ca[3] = 0xFF;
    w->cb[0] = 0xFF;
    w->cb[1] = 0x20;
    w->cb[2] = 0;
    w->cb[3] = 0x80;
    w->kd8 = 0x80;
    w->kdc = 128.0f;
    w->ke0 = 4.0f;
    w->ke4 = w->ke0;
    w->he8[0] = 1;
    w->he8[1] = 0x10;
    w->he8[2] = 0x80;
    w->he8[3] = 0x80;
    w->he8[4] = (s16)((w->he8[2] / 8) * 2);
    w->he8[5] = (s16)((w->he8[3] / 8) * 2);
    w->cf4[0] = 0x80;
    w->cf4[1] = 0x30;
    w->cf4[2] = 0x10;
    w->cf4[3] = 0x80;
    w->cf4[4] = 0x80;
    w->cf4[5] = 0x30;
    w->cf4[6] = 0x10;
    w->cf4[7] = 0x80;
    w->kfc = 2.0f;
    w->fnline_width = w->kfc;
    w->fnline_edge_scale = 3.0f;
    w->h108[0] = 1;
    w->h108[1] = 0x10;
    w->h108[2] = 0x80;
    w->h108[3] = 0x80;
    w->h108[4] = 0;
    w->h108[5] = 0;
    w->fnline_core_color[0] = 0x80;
    w->fnline_core_color[1] = 0x60;
    w->fnline_core_color[2] = 0x40;
    w->fnline_core_color[3] = 0x80;
    w->fnline_core_color[4] = 0x80;
    w->fnline_core_color[5] = 0x10;
    w->fnline_core_color[6] = 0;
    w->fnline_core_color[7] = 0x80;
    w->k138 = 40.0f;
    w->k13c = 1.0f;
    w->k140 = 2.0f;
    for (part = 0; part < 2; part++) {
        w->fade[part] = 0x4000;
        w->n[part] = 0;
        if (part == 0) {
            w->kx[part] = w->k138;
            w->ky[part] = w->k13c;
            w->kz[part] = w->k140;
        } else {
            w->kx[part] = w->k138 * w->outer_scale;
            w->ky[part] = w->k13c * w->outer_scale;
            w->kz[part] = w->k140 * w->outer_scale;
        }
        w->cw[0][part] = 0x80;
        w->cw[1][part] = 0x70;
        w->cw[2][part] = 0x60;
        w->cw[3][part] = 0x80;
        w->cw[4][part] = 0x20;
        w->cw[5][part] = 0;
    }
    w->k169 = 0x80;
    w->amax = w->k169;
    w->helix_grow_rate = 0x1000;
    w->helix_fade_rate = 0x400;
    w->seed = 0x200;
    w->h16a[0] = 0x80;
    w->h16a[1] = 0x80;
    w->h16a[2] = 0;
    w->h16a[3] = 0;
    w->h16a[4] = 0x20;
    w->h16a[5] = 0x20;
    for (k = 0; k < 5; k++) {
        w->lattice_prog[k] = 0;
        w->cs[0][k] = 0x80;
        w->cs[1][k] = 0x60;
        w->cs[2][k] = 0x40;
        w->cs[3][k] = 0xFF;
        w->cs[4][k] = 0x30;
        w->cs[5][k] = 0;
        w->cs[6][k] = 0x80;
    }
    w->funnellatticer2_radius = 64.0f;
    w->funnellatticer2_width = 10.0f;
    w->funnellatticer2_phase = 0x555;
    w->lattice_rate = 0x300;
    for (part = 0; part < 40; part++) {
        w->prog40[part] = ((s32)(part * -0x4000)) / 40;
    }
    w->k440 = 0.0f;
    w->c460[0] = 0x80;
    w->c460[1] = 0x60;
    w->c460[2] = 0x40;
    w->c460[3] = 0x28;
    w->c460[4] = 0x10;
    w->c460[5] = 0x18;
    w->c460[6] = 0x20;
    w->c460[7] = 0x80;
    w->rate40 = 0x280;
    w->k448 = 0x152;
    w->k44c = 0x50;
    w->k450 = 32.0f;
    w->k454 = 8.0f;
    w->k458 = 10.0f;
    w->k45c = 3.0f;
    w->k46c = 128.0f;
    w->k470 = 64.0f;
    w->k468 = 4;
    w->h474[0] = 0;
    w->h474[4] = 0x20;
    w->h474[8] = 0x20;
    w->h474[12] = 0x20;
    w->h474[1] = 0x20;
    w->h474[5] = 0x20;
    w->h474[9] = 0x20;
    w->h474[13] = 0x20;
    w->h474[2] = 0x40;
    w->h474[6] = 0x20;
    w->h474[10] = 0x20;
    w->h474[14] = 0x20;
    w->h474[3] = 0x60;
    w->h474[7] = 0x20;
    w->h474[11] = 0x20;
    w->h474[15] = 0x20;
    for (part = 0; part < 128; part++) {
        w->prog128[part] = ((s32)(part * -0x4000)) / 128;
    }
    w->kd94 = 1.0f;
    w->cdbc[0] = 0x80;
    w->cdbc[1] = 0x80;
    w->cdbc[2] = 0x80;
    w->cdbc[3] = 0x80;
    w->rate128 = 0x487;
    w->kd9c = 0x152;
    w->kda0 = 0x100;
    w->kda4 = 8.0f;
    w->kda8 = 48.0f;
    w->kdac = 8.0f;
    w->kdb0 = 1.0f;
    w->kdb4 = 0.5f;
    w->kdb8 = 1.0f;
    w->kdc0 = 1;
    w->kdc4 = 128.0f;
    w->kdc8 = 64.0f;
    w->hdcc[0] = 0x20;
    w->hdcc[4] = 0x20;
    w->hdcc[8] = 0x20;
    w->hdcc[12] = 0x20;
    w->hdcc[1] = 0x20;
    w->hdcc[5] = 0x20;
    w->hdcc[9] = 0x20;
    w->hdcc[13] = 0x20;
    w->hdcc[2] = 0x40;
    w->hdcc[6] = 0;
    w->hdcc[10] = 0x20;
    w->hdcc[14] = 0x20;
    w->hdcc[3] = 0;
    w->hdcc[7] = 0x20;
    w->hdcc[11] = 0x20;
    w->hdcc[15] = 0x20;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->light_rgb[0] = 0xFF;
    w->light_rgb[1] = 0x40;
    w->light_rgb[2] = 0;
    return ret;
}
