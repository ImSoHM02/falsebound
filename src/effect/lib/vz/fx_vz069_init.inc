/*
 * Start state of z069's vortex (fx_vortex_init with six textures, the chain counters and the water's settings): loads the textures (5 when
 * one is missing, else 0), resets the effect scale and sets the constants of the parts; the progress counters of
 * every ring set start spread over one cycle behind 0 (-i * 0x4000 / count).
 */
static s32 fx_vz069_init(FxWaveCtl* ctl, s32 unused, FxVz069Work* w)
{
    int i;
    int j;
    s32 ret;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x15);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 0x15);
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
    w->blend = 1;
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
    w->wseed_x = 0x7586;
    w->wseed_z = 0x9232;
    w->k144 = 4.0f;
    w->wcol[0] = 0x40;
    w->wcol[1] = 0x60;
    w->wcol[2] = 0x80;
    w->wcol[3] = 0x60;
    w->wamp = 0x30;
    w->wcol2[0] = 0x40;
    w->wcol2[1] = 0xA0;
    w->wcol2[2] = 0xFF;
    w->walpha2 = 0x70;
    w->wamp2 = 0x40;
    w->wfade = 0;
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
    w->tw = 0x80;
    w->th = 0x80;
    w->du = (w->tw / 12) * 2;
    w->dv = (w->th / 16) * 2;
    w->band_c1[0] = 0x80;
    w->band_c1[1] = 0x80;
    w->band_c1[2] = 0x80;
    w->band_c1[3] = 0x40;
    w->band_c2[0] = 0x80;
    w->band_c2[1] = 0x80;
    w->band_c2[2] = 0x80;
    w->band_c2[3] = 0x40;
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
    w->col16[0] = 0x50;
    w->col16[1] = 0x70;
    w->col16[2] = 0x80;
    w->col16[3] = 0x18;
    for (i = 0; i < 8; i++) {
        w->rings8[i] = (i * -0x4000) / 8;
    }
    w->rings8_rate = w->band_rate;
    w->spin8 = 0xD80;
    w->r8[0] = 20.0f;
    w->r8[1] = 8.0f;
    w->r8[2] = 1.0f;
    w->s8k[0] = 16.0f;
    w->s8k[1] = 4.0f;
    w->s8k[2] = 4.0f;
    w->col8[0] = 0x50;
    w->col8[1] = 0x70;
    w->col8[2] = 0x80;
    w->col8[3] = 0x20;
    for (j = 0; j < 16; j++) {
        w->cyls[j] = (j * -0x4000) / 16;
    }
    w->cyls_rate = 0x300;
    w->cyl_spin = 0x600;
    w->cyl_r = 64.0f;
    w->cyl_h = 20.0f;
    w->cyl_col[0] = 0x50;
    w->cyl_col[1] = 0x60;
    w->cyl_col[2] = 0x80;
    w->cyl_col[3] = 0x60;
    for (i = 0; i < 128; i++) {
        w->sparks[i] = (i * -0x4000) / 128;
    }
    w->sparks_rate = 0x300;
    w->spark_spin = 0x200;
    w->radius_base = 1.0f;
    w->radius_swing = 64.0f;
    w->k4D8 = 4.0f;
    w->size_base = 10.0f;
    w->size_swing = 8.0f;
    w->k4E4 = 0.0f;
    w->spark_c1[0] = 0x50;
    w->spark_c1[1] = 0x60;
    w->spark_c1[2] = 0x80;
    w->spark_c1[3] = 0x60;
    w->spark_c2[0] = 0x50;
    w->spark_c2[1] = 0x60;
    w->spark_c2[2] = 0x80;
    w->spark_c2[3] = 0x60;
    w->k504 = 0;
    w->c4F8[0] = 0x40;
    w->c4F8[1] = 0x60;
    w->c4F8[2] = 0x80;
    w->c4F8[3] = 0;
    w->c4FC[0] = 0x10;
    w->c4FC[1] = 0xFF;
    w->c4FC[2] = 0x80;
    w->k4F0 = 64.0f;
    w->k4F4 = 10.0f;
    w->k500 = 0x2000;
    w->k508 = 0x300;
    w->k50C = 0;
    w->k510 = 3;
    w->k514 = 4;
    w->c518[0] = 0;
    w->c518[1] = 0x40;
    w->c518[2] = 0xFF;
    return ret;
}
