/* Patched from fx_spire_init: same layout, other start values. */
/*
 * Start state of the spire effects (b025 family): loads four textures (the result is 5 when one is missing, else 0),
 * resets the controller's scale and sets the constants of the parts: the 128 glow sprites, the tip sprites, the 96
 * orbiting sparks (progress -i * 0x4000 / 96), the two rings, the 32 wavy bolts (-i * 0x4000 / 32), the helix, the
 * disc and the halo, each with its colours. The light fields at the end are set but this effect never lights.
 */
static s32 fx_spire_init_p1(FxWaveCtl* ctl, s32 unused, FxSpire* w)
{
    s32 ret;
    u32 u;
    s32 flag;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x39);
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
    w->k28 = -1;
    w->k34 = 0;
    w->k2C = 2.5f;
    w->k30 = 0;
    w->seed = 0x100;
    w->prog_a = 0;
    w->rate_a = 0x300;
    w->motes128c_radius = 20.0f;
    w->motes128c_wobble_radius = 16.0f;
    w->motes128c_size1_base = 16.0f;
    w->motes128c_size1_wobble = 4.0f;
    w->motes128c_size2_base = 5.0f;
    w->motes128c_size2_wobble = 3.0f;
    w->col_a[0] = 0x14;
    w->col_a[1] = 0x10;
    w->col_a[2] = 0x18;
    w->amax_a = 0x14;
    w->prog_b = 0;
    w->rate_b = 0x300;
    w->kA8 = 20.0f;
    w->kAC = 16.0f;
    w->kB0 = 32.0f;
    w->tip_drop = 16.0f;
    w->col_b1[0] = 0x80;
    w->col_b1[1] = 0x80;
    w->col_b1[2] = 0x80;
    w->amax_b1 = 0x80;
    w->col_b2[0] = 0x80;
    w->col_b2[1] = 0x80;
    w->col_b2[2] = 0x80;
    w->amax_b2 = w->amax_b1;
    w->rate = 0x300;
    for (u = 0; u < 96; u++) {
        w->prog96[u] = ((s32)(u * -0x4000)) / 96;
        w->lap96[u] = 0;
    }
    w->rate96 = 0x480;
    w->shell_radius = 30.0f;
    w->width = 0.600000024f;
    w->col96[0] = 0x80;
    w->col96[1] = 0x80;
    w->col96[2] = 0x30;
    w->amax96 = 0x60;
    w->prog_c = 0;
    w->prog_d = 0;
    w->rate_cd = 0x1000;
    w->ka[0] = 6.0f;
    w->ka[1] = 10.0f;
    w->outer_scale = 2.0f;
    w->col_ca[0] = 0xFF;
    w->col_ca[1] = 0xEF;
    w->col_ca[2] = 0xDF;
    w->col_ca[3] = 0x80;
    w->col_cb[0] = 0xFF;
    w->col_cb[1] = 0xFF;
    w->col_cb[2] = 0x40;
    w->col_cb[3] = 0x80;
    w->odd_base = 0x800;
    w->odd_mul = 1.05f;
    w->step32 = 0x350;
    for (u = 0; u < 32; u++) {
        w->prog32[u] = ((s32)(u * -0x4000)) / 32;
        w->lap32[u] = 0;
    }
    w->rate32 = 0x480;
    w->bolt_wobble = 16.0f;
    w->wd = 1.0f;
    w->col32[0] = 0x80;
    w->col32[1] = 0x80;
    w->col32[2] = 0x30;
    w->amax32 = 0x60;
    w->k588 = 20.0f;
    w->width_a = 0.5f;
    w->width_b = 1.0f;
    w->prog_e = 0;
    w->flag_e = 0;
    w->prog_f = 0;
    flag = 0;
    if (flag == 0) {
        w->amp = w->k588;
    } else {
        w->amp = w->k588 * w->k2C;
    }
    w->cA[0] = 0x80;
    w->cA[1] = 0x80;
    w->cA[2] = 0x70;
    w->cB[0] = 0xFF;
    w->cB[1] = 0xFF;
    w->cB[2] = 0x40;
    w->alphaB = 0xFF;
    w->alphaA = w->alphaB;
    w->rate_e = 0x1000;
    w->spin = 0x200;
    w->atlas[0] = 0x80;
    w->atlas[1] = 0x80;
    w->atlas[2] = 0;
    w->atlas[3] = 0;
    w->atlas[4] = 0x20;
    w->atlas[5] = 0x20;
    w->prog_g = 0;
    w->c1[0] = 0x60;
    w->c1[1] = 0x60;
    w->c1[2] = 0x40;
    w->c2[0] = 0x60;
    w->c2[1] = 0x60;
    w->c2[2] = 0x20;
    w->amax_g = 0x80;
    w->disc33_radius = 60.0f;
    w->disc33_rim_width = 8.0f;
    w->odd_base_g = 0x400;
    w->rate_g = 0x200;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lcol[0] = 0xFF;
    w->lcol[1] = 0xFF;
    w->lcol[2] = 0x20;
    return ret;
}
