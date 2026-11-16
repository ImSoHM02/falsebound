/* Patched from fx_dual256_init_p1: same layout, other start values. */
/* Patched from fx_dual256_init: same layout, other start values. */
/*
 * Start state of the double 256 cloud (z111 and three more modules): loads two textures (the result is 5 when one is
 * missing, else 0), resets the controller's scale and fills both clouds: the progress of mote i is -i * 0x4000 / 256
 * (they follow each other), the lap counters are 0; the rest are the clouds' own constants (rates, sizes, colours).
 */
static s32 fx_dual256_init_p2(FxOrb64Ctl* ctl, s32 cmd, FxDual256Work* w)
{
    s32 ret;
    u32 i;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    if (w->tex[0] != NULL && w->tex[1] != NULL && *(u32*)w->pad8 != 0) {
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
    w->f1288 = 0.0f;
    w->col[0] = 0x0;
    w->col[1] = 0x40;
    w->col[2] = 0x80;
    w->col[3] = 0x80;
    w->rate1 = 0x300;
    w->step1 = 0;
    w->w1294 = 0x152;
    w->orbs256_spin = 0x10;
    w->f129c = 12.0f;
    w->f12a4 = 4.0f;
    w->f12a0 = 4.0f;
    w->orbs256_tex_w = 64.0f;
    w->orbs256_tex_h = 64.0f;
    w->atlas[0] = 0x0;
    w->atlas[1] = 0;
    w->atlas[2] = 0x40;
    w->atlas[3] = 0x40;
    for (i = 0; i < 256; i++) {
        w->prog_b[i] = ((s32)(i * -16384)) / 256;
        w->live_b[i] = 0;
    }
    w->col2[0] = 0x75;
    w->col2[1] = 0x75;
    w->col2[2] = 0x80;
    w->col2[3] = 0x6;
    w->rate2 = 0x300;
    w->step2 = 0;
    w->w24c4 = 0x152;
    w->orbs_spin = 0;
    w->radius_grow = 12.0f;
    w->size_grow = 8.0f;
    w->size_wobble = 2.0f;
    return ret;
}
