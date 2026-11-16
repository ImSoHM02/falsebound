/* Patched from fx_spray_b_init: same layout, other start values. */
/*
 * Start state of part B of the spray effects (b004 family): loads three textures (5 when one is missing, else 0),
 * sets the controller's scale to 1 and starts the ten sprite groups (progress -i * 0x4000 / 10), the six rings
 * (0, -0xAAA, -0x1555, -0x2000, -0x2AAA, -0x3555) and the 96 sparks (-i * 0x4000 / 96), with the constants of
 * each and of the light.
 */
static s32 fx_spray_b_init_p3(FxWaveCtl* ctl, s32 unused, FxSprayB* w)
{
    s32 ret;
    int i;
    int j;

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
    w->pad28 = 0;
    for (i = 0; i < 10; i++) {
        w->prog10[i] = (i * -0x4000) / 10;
        w->lap10[i] = 0;
    }
    w->rate10 = 0x300;
    w->spin_a = 0x50;
    w->spin_b = 0x80;
    w->cen_amp = 24.0f;
    w->base_r = 10.0f;
    w->off_amp_scale = 0.8f;
    w->size_base = 8.0f;
    w->size_grow = 16.0f;
    w->col10[0] = 0x80;
    w->col10[1] = 0x58;
    w->col10[2] = 0x40;
    w->amax10a = 0x30;
    w->col10b[0] = 0x10;
    w->col10b[1] = 0x18;
    w->col10b[2] = 0x18;
    w->amax10b = 0x80;
    w->prog6[0] = 0;
    w->lap6[0] = 0;
    w->prog6[1] = -0xAAA;
    w->lap6[1] = 0;
    w->prog6[2] = -0x1555;
    w->lap6[2] = 0;
    w->prog6[3] = -0x2000;
    w->lap6[3] = 0;
    w->prog6[4] = -0x2AAA;
    w->lap6[4] = 0;
    w->prog6[5] = -0x3555;
    w->lap6[5] = 0;
    w->rate6 = 0x280;
    w->radius = 64.0f;
    w->half_width = 10.0f;
    w->col6a[0] = 0x80;
    w->col6a[1] = 0x50;
    w->col6a[2] = 0x20;
    w->col6b[0] = 0x80;
    w->col6b[1] = 0x50;
    w->col6b[2] = 0x20;
    w->amax6 = 0x40;
    for (j = 0; j < 96; j++) {
        w->prog96[j] = (j * -0x4000) / 96;
        w->lap96[j] = 0;
    }
    w->rate96 = 0x480;
    w->radius_grow = 80.0f;
    w->wd = 1.5f;
    w->ca[0] = 0x80;
    w->ca[1] = 0x40;
    w->ca[2] = 0;
    w->cb[0] = 0xFF;
    w->cb[1] = 0x40;
    w->cb[2] = 0x20;
    w->amax = 0xFF;
    w->light_lv = 0;
    w->light_slot = 4;
    w->light_flags = 4;
    w->lcol[0] = 0xFF;
    w->lcol[1] = 0x20;
    w->lcol[2] = 0;
    return ret;
}
