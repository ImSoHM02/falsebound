/*
 * b150's variant of fx_dp1b_init (other start values). Start state of b141's second state (FxDP1bWork, two clouds of
 * 128 motes): loads two textures (the result is 5 when one is missing or when the third slot, which nothing ever fills,
 * is empty), resets the scale of the controller and fills both clouds: the progress of mote i is -i * 0x4000 / 128, the
 * lap counters are 0, the constants (rates, sizes, colours) are the effect's own.
 */
static s32 fx_dp1b_init_p1(FxWaveCtl* ctl, s32 unused, FxDP1bWork* w)
{
    u32 u;
    s32 ret;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->stage = 0;
    w->w10 = 0;
    w->frame = 0;
    for (u = 0; u < 128; u++) {
        w->prog[u] = ((s32)(u * -0x4000)) / 128;
        w->laps[u] = 0;
    }
    w->flicker = 0.0f;
    w->col[0] = 0x80;
    w->col[1] = 0x70;
    w->col[2] = 0x20;
    w->col[3] = 0x80;
    w->rate = 0x180;
    w->step = 0;
    w->w930 = 0x152;
    w->orbs256_spin = 0;
    w->kA = 20.0f;
    w->kB = 5.0f;
    w->kC = 10.0f;
    w->orbs256_tex_w = 64.0f;
    w->orbs256_tex_h = 64.0f;
    w->atlas[0] = 0;
    w->atlas[1] = 0;
    w->atlas[2] = 0x40;
    w->atlas[3] = 0x40;
    for (u = 0; u < 128; u++) {
        w->prog_e[u] = ((s32)(u * -0x4000)) / 128;
        w->laps_e[u] = 0;
    }
    w->col_e[0] = 0x80;
    w->col_e[1] = 0x70;
    w->col_e[2] = 0x20;
    w->col_e[3] = 0x10;
    w->rate_e = 0x180;
    w->step_e = 0;
    w->w1260 = 0x152;
    w->orbs_spin = 0;
    w->radius_grow = 16.0f;
    w->size_grow = 10.0f;
    w->size_wobble = 4.0f;
    return ret;
}
