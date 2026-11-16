/* Patched from fx_burst_q_init: same layout, other start values. */
/*
 * Start state of part Q of the burst effects (b091 family): loads three textures (5 when one is missing, else 0), sets
 * the controller's scale to 1 and starts the 32 sprite groups (progress -i * 0x4000 / 32), the 12 rings (-i * 0x4000 /
 * 12) and the 192 spark pairs (-i * 0x4000 / 192), with the constants of each and of the light.
 */
static s32 fx_burst_q_init_p1(FxWaveCtl* ctl, s32 unused, FxBurstQ* w)
{
    s32 ret;
    int i;
    int j;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x29);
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
    w->pad28 = 0;
    for (i = 0; i < 32; i++) {
        w->prog32[i] = (i * -0x4000) / 32;
        w->lap32[i] = 0;
    }
    w->rate32 = 0x200;
    w->spin_a = 0x50;
    w->spin_b = 0x80;
    w->k140 = 20.0f;
    w->k144 = 4.0f;
    w->k148 = 0.8f;
    w->k14C = 20.0f;
    w->k150 = 4.0f;
    w->col32[0] = 0x80;
    w->col32[1] = 0x38;
    w->col32[2] = 0x28;
    w->amax32a = 0x60;
    w->col32b[0] = 0x10;
    w->col32b[1] = 0x18;
    w->col32b[2] = 0x18;
    w->amax32b = 0x80;
    for (j = 0; j < 12; j++) {
        w->prog12[j] = (j * -0x4000) / 12;
        w->lap12[j] = 0;
    }
    w->rate12 = 0x300;
    w->rings12_radius = 50.0f;
    w->rings12_half_width = 16.0f;
    w->col12a[0] = 0x20;
    w->col12a[1] = 0x50;
    w->col12a[2] = 0xFF;
    w->col12b[0] = 0x20;
    w->col12b[1] = 0x60;
    w->col12b[2] = 0x80;
    w->amax12 = 0x80;
    for (i = 0; i < 192; i++) {
        w->prog192[i] = (i * -0x4000) / 192;
        w->lap192[i] = 0;
    }
    w->rate192 = 0x300;
    w->pairs192_radius = 64.0f;
    w->wd = 16.0f;
    w->ca[0] = 0x40;
    w->ca[1] = 0x60;
    w->ca[2] = 0xFF;
    w->cb[0] = 0x20;
    w->cb[1] = 0x60;
    w->cb[2] = 0x80;
    w->amax = 0xFF;
    w->light_lv = 0;
    w->light_slot = 4;
    w->light_flags = 4;
    w->lcol[0] = 0x0;
    w->lcol[1] = 0x60;
    w->lcol[2] = 0xFF;
    return ret;
}
