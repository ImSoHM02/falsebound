/* Patched from fx_wave_init_b: same layout, other start values. */
/* Variant of fx_wave_init (wave/fx_wave_init.inc): the ring spread uses rate_life * 21 and other start values
 * (wave-ring modules b020 ...). */
/*
 * Start state of the wave effect (b018 and its nine siblings): loads the three textures (the result is 5
 * when one is missing, else 0), resets the scale of the controller and fills the work area with the start
 * values of all its parts: the rings (progress spread over the 16 rings), the helices, the disc, the table,
 * the shape and the light, with their colours, rates and sizes.
 */
static s32 fx_wave_init_b_p5(FxWaveCtl* ctl, s32 unused, FxWaveWork* w)
{
    s32 ret;
    int e;

    w->tex_a = (GameTexBuf*)asset_get_image(4, 0, 0x31);
    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex_c = (GameTexBuf*)asset_get_image(4, 0, 2);
    if (w->tex_a != NULL && w->tex != NULL && w->tex_c != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->autop = 0;
    w->mode = 3;
    w->size = 2.5f;
    w->fade = 0;
    w->step = 0x200;
    w->rate_life = 0x400;
    for (e = 0; e < 16; e++) {
        w->life16[e] = (e * -(w->rate_life * 21 + 0x4000)) / 16;
        w->active[e] = 0;
    }
    w->k240 = 0.5f;
    w->line_w = w->k240;
    w->rr = 10.0f;
    w->amp_r = 40.0f;
    w->line_k = 5.0f;
    w->h254 = 1;
    w->h256 = 0x10;
    w->h258 = 0x80;
    w->h25a = 0x80;
    w->h25c = 0;
    w->h25e = 0;
    w->col0.r = 0x80;
    w->col0.g = 0x75;
    w->col0.b = 0x70;
    w->col0.a = 0x80;
    w->col1.r = 0x80;
    w->col1.g = 0x40;
    w->col1.b = 0x10;
    w->col1.a = 0x80;
    for (e = 0; e < 16; e++) {
        w->ra16[e] = 0.0f;
        w->rb16[e] = 0.0f;
        w->prog16[e] = 0;
    }
    w->k0 = 3.0f;
    w->k2 = 6.0f;
    w->k1 = 6.0f;
    w->k3 = 12.0f;
    w->c2r = 0x80;
    w->c2g = 0x75;
    w->c2b = 0x70;
    w->pad3bc = 0xB0;
    w->al0 = w->pad3bc;
    w->c3r = 0x80;
    w->c3g = 0x40;
    w->c3b = 0x10;
    w->pad3c1[0] = 0x80;
    w->al1 = w->pad3c1[0];
    w->ph = 0x800;
    w->phamp = 1.04999995f;
    w->rate_prog = 0x300;
    for (e = 0; e != 16; e++) {
        w->field_prog[e] = 0;
        w->valid[e] = 0;
        w->cola_r[e] = 0x80;
        w->cola_g[e] = 0x70;
        w->cola_b[e] = 0x60;
        w->colb_r[e] = 0x80;
        w->colb_g[e] = 0x40;
        w->colb_b[e] = 0x10;
        w->field_alpha[e] = 0x80;
    }
    w->kx = 40.0f;
    w->ky = 6.0f;
    w->field_phase = 0x400;
    w->rate_val = 0x300;
    w->ab0 = 30.0f;
    w->ab1 = 0.0f;
    w->ab2 = 1.0f;
    for (e = 0; e < 16; e++) {
        w->n16[e] = 0;
        w->mark[e] = 0;
        if (e == 0) {
            w->amp16[e] = w->ab0;
            w->wa16[e] = w->ab1;
            w->wb16[e] = w->ab2;
        } else {
            w->amp16[e] = w->ab0 * w->size;
            w->wa16[e] = w->ab1 * w->size;
            w->wb16[e] = w->ab2 * w->size;
        }
        w->hela_r[e] = 0x80;
        w->hela_g[e] = 0x70;
        w->hela_b[e] = 0x60;
        w->helb_r[e] = 0x80;
        w->helb_g[e] = 0x40;
        w->helb_b[e] = 0x10;
    }
    w->alpha31 = 0x80;
    w->pad830 = w->alpha31;
    w->rate_n16 = 0x400;
    w->spin16 = 0x300;
    w->h7c4[0] = 0x80;
    w->h7c4[1] = 0x80;
    w->h7c4[2] = 0;
    w->h7c4[3] = 0;
    w->h7c4[4] = 0x20;
    w->h7c4[5] = 0x20;
    w->radius0 = 0.0f;
    w->radius1 = 0.0f;
    w->prog_a = 0;
    w->rbase0 = 5.0f;
    w->rbase1 = 12.0f;
    w->d0r = 0xFF;
    w->d0g = 0xE0;
    w->d0b = 0xD0;
    w->d0a_max = 0x80;
    w->d0a = w->d0a_max;
    w->d1r = 0xFF;
    w->d1g = 0x40;
    w->d1b = 0x10;
    w->d1a_max = 0x80;
    w->d1a = w->d1a_max;
    w->phase = 0x800;
    w->amp = 1.05f;
    w->rate_a = 0x200;
    w->amp2_base = 30.0f;
    w->swa0 = 0.0f;
    w->swb0 = 2.0f;
    for (e = 0; e < 1; e++) {
        w->n = 0;
        w->done_n = 0;
        if (e == 0) {
            w->amp2 = w->amp2_base;
            w->swa = w->swa0;
            w->swb = w->swb0;
        } else {
            w->amp2 = w->amp2_base * w->size;
            w->swa = w->swa0 * w->size;
            w->swb = w->swb0 * w->size;
        }
    }
    w->sar = 0x80;
    w->sag = 0x75;
    w->sab = 0x70;
    w->sbr = 0x80;
    w->sbg = 0x40;
    w->sbb = 0x10;
    w->flag_max = 0x80;
    w->flag = w->flag_max;
    w->rate_n = 0x1000;
    w->spin = 0x200;
    w->h894[0] = 0x80;
    w->h894[1] = 0x80;
    w->h894[2] = 0;
    w->h894[3] = 0;
    w->h894[4] = 0x20;
    w->h894[5] = 0x20;
    w->t = 0;
    w->ca_r = 0x80;
    w->ca_g = 0x60;
    w->ca_b = 0x60;
    w->cb_r = 0x80;
    w->cb_g = 0x40;
    w->cb_b = 0x10;
    w->alpha = 0x80;
    w->ka = 50.0f;
    w->kb = 8.0f;
    w->phase2 = 0x400;
    w->rate_t = 0x200;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lr = 0xFF;
    w->lg = 0x40;
    w->lb = 0x10;
    return ret;
}
