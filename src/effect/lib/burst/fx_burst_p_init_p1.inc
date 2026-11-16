/* Patched from fx_burst_p_init: same layout, other start values. */
/*
 * Start state of part P of the burst effects (b091 family): loads three textures (the result is 5 when one is missing,
 * else 0), takes the controller's source point and direction, uses one line, and starts the 192 motes behind each
 * other (progress -i * 0x4000 / 192) with the constants of the flight, the glow, the colours and the light.
 */
static s32 fx_burst_p_init_p1(FxWaveCtl* ctl, s32 unused, FxBurstP* w)
{
    s32 ret;
    u32 u;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->flags |= 0x10;
    w->npts = 1;
    w->stage = 0;
    w->frame = 0;
    w->center = ctl->src;
    w->dirv = ctl->dir;
    w->lift = 0.0f;
    for (u = 0; u < 192; u++) {
        w->prog[u] = ((s32)(u * -0x4000)) / 192;
    }
    w->rate = 0x200;
    w->rate_sin = 0;
    w->wobble_radius = 0.2f;
    w->wobble_grow = 6.0f;
    w->size_base = 3.0f;
    w->size_grow = 8.0f;
    w->size_wobble = 2.0f;
    w->atlas[0] = 0x20;
    w->atlas[1] = 0x20;
    w->atlas[2] = 0;
    w->atlas[3] = 0;
    w->atlas[4] = 0x20;
    w->atlas[5] = 0x20;
    w->col[0] = 0x20;
    w->col[1] = 0x40;
    w->col[2] = 0x80;
    w->amax1 = 0x20;
    w->cb[0] = 0x20;
    w->cb[1] = 0x18;
    w->cb[2] = 8;
    w->amax2 = 0x60;
    w->k1E98 = 16.0f;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lcol[0] = 0x0;
    w->lcol[1] = 0x60;
    w->lcol[2] = 0xFF;
    return ret;
}
