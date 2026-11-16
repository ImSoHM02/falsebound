/*
 * Start state of the vortex effect of b164 (fx_vortex_init with other values: the centre starts at the target): loads
 * five textures (the result is 5 when one is missing, else 0), resets the effect scale and sets the constants of the
 * parts. The progress counters of every ring set start spread over one cycle behind 0 (-i * 0x4000 / count), so the
 * rings appear one after another.
 */
static s32 fx_vortex_init_p2(FxWaveCtl* ctl, s32 unused, FxVortexWork* w)
{
    int i;
    int j;
    s32 ret;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x3B);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->k68 = -1;
    w->blend = 1;
    w->k8C = 1.5f;
    w->k90 = 0;
    w->k94 = 0x800;
    w->level = 0x4000;
    w->level_rate = 0x200;
    w->k70 = 1.1f;
    w->phase = 0x8000;
    w->stage1 = 0;
    w->phase_rate = 0x500;
    w->wobble = 0.0f;
    w->twist = 0;
    w->twist_rate = 0x8000;
    w->twist_max = 0x10000;
    w->drift_ang = 0;
    w->drift_spin = 0x300;
    w->drift_r = 2.0f;
    w->drift_prog = 0;
    w->drift_rate = 0x600;
    w->kC0 = 0;
    w->rC4 = 0x400;
    w->band_r0 = 18.0f;
    w->band_r_grow = 2.0f;
    for (i = 0; i < 32; i++) {
        w->band[i] = (i * -0x4000) / 32;
    }
    w->band_rate = 0x400;
    w->rise = 150.0f;
    w->band_wrapped = 0;
    w->sa = 4.0f;
    w->sb = 8.0f;
    w->sd = 2.0f;
    w->sc = 4.0f;
    w->tw = 0x40;
    w->th = 0x80;
    w->du = (w->tw / 16) * 2;
    w->dv = (w->th / 32) * 2;
    w->band_c1[0] = 0x80;
    w->band_c1[1] = 0x80;
    w->band_c1[2] = 0x80;
    w->band_c1[3] = 0x30;
    w->band_c2[0] = 0x80;
    w->band_c2[1] = 0x80;
    w->band_c2[2] = 0x80;
    w->band_c2[3] = 0x30;
    for (i = 0; i < 16; i++) {
        w->rings16[i] = (i * -0x4000) / 16;
    }
    w->rings16_rate = w->band_rate;
    w->spin16 = 0xA80;
    w->radius_base16[0] = 20.0f;
    w->radius_base16[1] = 1.0f;
    w->radius_base16[2] = 1.0f;
    w->s16k[0] = 10.0f;
    w->s16k[1] = 2.0f;
    w->s16k[2] = 6.0f;
    w->col16[0] = 0xFF;
    w->col16[1] = 0x40;
    w->col16[2] = 0x20;
    w->col16[3] = 0x24;
    for (i = 0; i < 10; i++) {
        w->rings10[i] = (i * -0x4000) / 10;
    }
    w->rings10_rate = w->band_rate;
    w->spin10 = 0xD80;
    w->radius_base10[0] = 24.0f;
    w->radius_base10[1] = 1.0f;
    w->radius_base10[2] = 1.0f;
    w->s10k[0] = 16.0f;
    w->s10k[1] = 4.0f;
    w->s10k[2] = 4.0f;
    w->col10[0] = 0xFF;
    w->col10[1] = 0x60;
    w->col10[2] = 0x10;
    w->col10[3] = 0x60;
    for (j = 0; j < 16; j++) {
        w->cyls[j] = (j * -0x4000) / 16;
    }
    w->cyls_rate = 0x300;
    w->cyl_spin = 0x600;
    w->cyl_r = 64.0f;
    w->cyl_h = 30.0f;
    w->cyl_col[0] = 0xFF;
    w->cyl_col[1] = 0x40;
    w->cyl_col[2] = 0x20;
    w->cyl_col[3] = 0x40;
    for (i = 0; i < 160; i++) {
        w->sparks[i] = (i * -0x4000) / 160;
    }
    w->sparks_rate = 0x300;
    w->spark_spin = 0x200;
    w->radius_base = 1.0f;
    w->radius_swing = 64.0f;
    w->k514 = 4.0f;
    w->size_base = 10.0f;
    w->size_swing = 8.0f;
    w->k520 = 0.0f;
    w->spark_c1[0] = 0xFF;
    w->spark_c1[1] = 0x40;
    w->spark_c1[2] = 0x20;
    w->spark_c1[3] = 0x40;
    w->spark_c2[0] = 0xFF;
    w->spark_c2[1] = 0x40;
    w->spark_c2[2] = 0x20;
    w->spark_c2[3] = 0x40;
    w->k540 = 0;
    w->c534[0] = 0x40;
    w->c534[1] = 0x60;
    w->c534[2] = 0x80;
    w->c534[3] = 0;
    w->c538[0] = 0x10;
    w->c538[1] = 0xFF;
    w->c538[2] = 0x80;
    w->k52C = 64.0f;
    w->k530 = 10.0f;
    w->k53C = 0x2000;
    w->k544 = 0x300;
    w->k548 = 0;
    w->k54C = 3;
    w->k550 = 4;
    w->c554[0] = 0;
    w->c554[1] = 0x40;
    w->c554[2] = 0xFF;
    return ret;
}
