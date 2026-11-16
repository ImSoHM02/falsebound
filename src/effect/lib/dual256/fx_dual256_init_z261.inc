/* Patched from fx_dual256_init: same layout, other start values. */
/*
 * Start state of the double 256 cloud (z111 and three more modules): loads two textures (the result is 5 when one is
 * missing, else 0), resets the controller's scale and fills both clouds: the progress of mote i is -i * 0x4000 / 256
 * (they follow each other), the lap counters are 0; the rest are the clouds' own constants (rates, sizes, colours).
 */
static s32 fx_dual256_init_z261(FxOrb64Ctl* ctl, s32 cmd, FxDual256Work* w)
{
    s32 ret;
    u32 i;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    if (w->tex[0] != NULL && w->tex[1] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ((FxWaveCtl*)ctl)->scale.x = 1.0f;
    ((FxWaveCtl*)ctl)->scale.y = 1.0f;
    ((FxWaveCtl*)ctl)->scale.z = 1.0f;
    w->stage = 0;
    w->prog = 0;
    w->frame = 0;
    w->nbpos = 1;
    for (i = 0; i < 256; i++) {
        w->prog_a[i] = ((s32)(i * -16384)) / 256;
        w->live_a[i] = 0;
    }
    w->f1288 = 1.0f;
    w->col[0] = 0x80;
    w->col[1] = 0x80;
    w->col[2] = 0x80;
    w->col[3] = 0x80;
    w->rate1 = 0x180;
    w->step1 = 0;
    w->w1294 = 0x152;
    w->orbs256_spin = 0x10;
    w->f129c = 5.0f;
    w->f12a4 = 1.0f;
    w->f12a0 = 0.5f;
    w->orbs256_tex_w = 128.0f;
    w->orbs256_tex_h = 64.0f;
    w->atlas[0] = 0x40;
    w->atlas[1] = 0x20;
    w->atlas[2] = 0x20;
    w->atlas[3] = 0x20;
    for (i = 0; i < 256; i++) {
        w->prog_b[i] = ((s32)(i * -16384)) / 256;
        w->live_b[i] = 0;
    }
    w->col2[0] = 0x40;
    w->col2[1] = 0xFF;
    w->col2[2] = 0x40;
    w->col2[3] = 0x80;
    w->rate2 = 0x200;
    w->step2 = 0;
    w->w24c4 = 0x152;
    w->orbs_spin = 0;
    w->radius_grow = 5.0f;
    w->size_grow = 1.0f;
    w->size_wobble = 0.5f;
    return ret;
}
