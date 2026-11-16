/*
 * Start state of part P of b110 (FxBurstP2): loads three textures (the result is 5 when one is missing, else 0),
 * takes the controller's source point and direction, starts the 128 motes behind each other (progress
 * -i * 0x4000 / 128) and the 64 spray motes (-i * 0x4000 / 64, all of the first kind), with the constants of the
 * flight, the glow, the colours and the light.
 */
static s32 fx_burst_p2_init(FxWaveCtl* ctl, s32 unused, FxBurstP2* w)
{
    s32 ret;
    u32 u;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->flags |= 0x10;
    w->stage = 0;
    w->frame = 0;
    w->center = ctl->src;
    w->dirv = ctl->dir;
    w->lift = 0.0f;
    for (u = 0; u < 128; u++) {
        w->prog[u] = ((s32)(u * -0x4000)) / 128;
    }
    w->rate = 0x200;
    w->rate_sin = 0x10;
    w->wobble_radius = 0.5f;
    w->wobble_grow = 8.0f;
    w->size_base = 3.0f;
    w->size_grow = 16.0f;
    w->atlas[0] = 0x80;
    w->atlas[1] = 0x40;
    w->atlas[2] = 0;
    w->atlas[3] = 0;
    w->atlas[4] = 0x20;
    w->atlas[5] = 0x40;
    w->col[0] = 0x80;
    w->col[1] = 0x30;
    w->col[2] = 0x80;
    w->amax1 = 0x40;
    w->cb[0] = 0x20;
    w->cb[1] = 0x18;
    w->cb[2] = 8;
    w->amax2 = 0x60;
    w->kE84 = 16.0f;
    for (u = 0; u < 64; u++) {
        w->prog64[u] = ((s32)(u * -0x4000)) / 64;
        w->kind[u] = 0;
    }
    w->rate64 = 0x150;
    w->k160C = 10.0f;
    w->k1610 = 0.0f;
    w->size_grow64a = 16.0f;
    w->size_base64 = 2.0f;
    w->size_grow64b = 4.0f;
    w->col64a[0] = 0x40;
    w->col64a[1] = 0x40;
    w->col64a[2] = 0x40;
    w->amax64 = 0x30;
    w->col64b[0] = 0x20;
    w->col64b[1] = 0x10;
    w->col64b[2] = 0x10;
    w->amax64b = 0x20;
    w->col64c[0] = 0x80;
    w->col64c[1] = 0x30;
    w->col64c[2] = 0;
    w->amax64c = 0x40;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lcol[0] = 0xFF;
    w->lcol[1] = 0x20;
    w->lcol[2] = 0;
    return ret;
}
