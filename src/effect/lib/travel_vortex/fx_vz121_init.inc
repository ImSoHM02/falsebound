/*
 * Start state of z121's vortex (fx_vortex_init with six textures and the chain counters): loads the textures (5 when
 * one is missing, else 0), resets the effect scale and sets the constants of the parts. The progress counters of
 * every ring set start spread over one cycle behind 0 (-i * 0x4000 / count).
 */
static s32 fx_vz121_init(FxWaveCtl* ctl, s32 unused, FxVz121Work* w)
{
    int i;
    int j;
    s32 ret;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2A);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 0x2A);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL &&
        w->tex[5] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->k6C = -1;
    w->blend = 0;
    w->reached = 0;
    w->prog_b = 0;
    w->prog = 0;
    w->moving = 0;
    w->seg_rate = 0x200;
    w->seg = 0;
    w->kFC = 1.5f;
    w->k100 = 0;
    w->k104 = 0x800;
    w->level = 0x4000;
    w->level_rate = 0x200;
    w->k74 = 1.1f;
    w->phase = 0;
    w->stage1 = 0;
    w->phase_rate = 0x180;
    w->wobble = 20.0f;
    w->twist = 0;
    w->twist_rate = 0x200;
    w->twist_max = 0x10000;
    w->drift_ang = 0;
    w->drift_spin = 0x300;
    w->drift_r = 8.0f;
    w->drift_prog = 0;
    w->drift_rate = 0x600;
    w->kC0 = 0;
    w->rC4 = 0x400;
    w->band_r0 = 8.0f;
    w->band_r_grow = 8.0f;
    for (i = 0; i < 16; i++) {
        w->band[i] = (i * -0x4000) / 16;
    }
    w->band_rate = 0x200;
    w->rise = 150.0f;
    w->band_wrapped = 0;
    w->sa = 4.0f;
    w->sb = 8.0f;
    w->sd = 2.0f;
    w->sc = 4.0f;
    w->tw = 0x40;
    w->th = 0x80;
    w->du = w->tw / 24;
    w->dv = w->th / 32;
    w->band_c1[0] = 0x80;
    w->band_c1[1] = 0x70;
    w->band_c1[2] = 0x50;
    w->band_c1[3] = 0x20;
    w->band_c2[0] = 0x80;
    w->band_c2[1] = 0x70;
    w->band_c2[2] = 0x50;
    w->band_c2[3] = 0x20;
    for (i = 0; i < 16; i++) {
        w->rings16[i] = (i * -0x4000) / 16;
    }
    w->rings16_rate = w->band_rate;
    w->spin16 = 0xA80;
    w->r16[0] = 8.0f;
    w->r16[1] = 8.0f;
    w->r16[2] = 1.0f;
    w->s16k[0] = 12.0f;
    w->s16k[1] = 4.0f;
    w->s16k[2] = 2.0f;
    w->col16[0] = 0x80;
    w->col16[1] = 0x70;
    w->col16[2] = 0x50;
    w->col16[3] = 0x28;
    for (i = 0; i < 10; i++) {
        w->rings10[i] = (i * -0x4000) / 10;
    }
    w->rings10_rate = w->band_rate;
    w->spin10 = 0xD80;
    w->radius_base10[0] = 20.0f;
    w->radius_base10[1] = 8.0f;
    w->radius_base10[2] = 1.0f;
    w->s10k[0] = 16.0f;
    w->s10k[1] = 4.0f;
    w->s10k[2] = 4.0f;
    w->col10[0] = 0x80;
    w->col10[1] = 0x60;
    w->col10[2] = 0x48;
    w->col10[3] = 0x30;
    for (j = 0; j < 16; j++) {
        w->cyls[j] = (j * -0x4000) / 16;
    }
    w->cyls_rate = 0x300;
    w->cyl_spin = 0x600;
    w->cyl_r = 64.0f;
    w->cyl_h = 20.0f;
    w->cyl_col[0] = 0x80;
    w->cyl_col[1] = 0x70;
    w->cyl_col[2] = 0x50;
    w->cyl_col[3] = 0x10;
    for (i = 0; i < 160; i++) {
        w->sparks[i] = (i * -0x4000) / 160;
    }
    w->sparks_rate = 0x300;
    w->spark_spin = 0x200;
    w->radius_base = 1.0f;
    w->radius_swing = 64.0f;
    w->k544 = 4.0f;
    w->size_base = 10.0f;
    w->size_swing = 8.0f;
    w->k550 = 0.0f;
    w->spark_c1[0] = 0x80;
    w->spark_c1[1] = 0x70;
    w->spark_c1[2] = 0x50;
    w->spark_c1[3] = 0x40;
    w->spark_c2[0] = 0x80;
    w->spark_c2[1] = 0x70;
    w->spark_c2[2] = 0x50;
    w->spark_c2[3] = 0x40;
    w->k570 = 0;
    w->c564[0] = 0x40;
    w->c564[1] = 0x60;
    w->c564[2] = 0x80;
    w->c564[3] = 0;
    w->c568[0] = 0x10;
    w->c568[1] = 0xFF;
    w->c568[2] = 0x80;
    w->k55C = 64.0f;
    w->k560 = 10.0f;
    w->k56C = 0x2000;
    w->k574 = 0x300;
    w->k578 = 0;
    w->k57C = 3;
    w->k580 = 4;
    w->c584[0] = 0;
    w->c584[1] = 0x40;
    w->c584[2] = 0xFF;
    return ret;
}
