/*
 * Start state of the single-stream double path effect (b141, FxDP1Work): loads three textures (the result is 5 when
 * one is missing, else 0), copies the controller's two points and its direction, fills the 256 mote slots of ring A
 * with the start point and their start progress (-i * 0x4000 / 256), the 128 of ring B (-i * 0x4000 / 128) and the 256
 * sparks of ring C (-i * 0x4000 / 256), and sets the constants of the three rings.
 */
static s32 fx_dp1_init(FxWaveCtl* ctl, s32 unused, FxDP1Work* w)
{
    u32 u;
    s32 ret;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x13);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x2C);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x13);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->flags |= 0x10;
    w->stage = 0;
    w->stage2 = 0;
    w->frame = 0;
    w->src = ctl->src;
    w->dir = ctl->dir;
    w->n = 0x100;
    if (w->n > 0x100) {
        w->n = 0x100;
    }
    for (u = 0; u < 256; u++) {
        w->prog[u] = ((s32)(u * -0x4000)) / 256;
        w->start[u] = ctl->src;
    }
    w->mode = 3;
    w->rate = 0x197;
    w->kS = 1.0f;
    w->kT = 4.0f;
    w->kU = 2.0f;
    w->kR = 12.0f;
    w->atlas[0] = 0x80;
    w->atlas[1] = 0x40;
    w->atlas[2] = 0;
    w->atlas[3] = 0;
    w->atlas[4] = 0x20;
    w->atlas[5] = 0x40;
    w->col[0] = 0x80;
    w->col[1] = 0x80;
    w->col[2] = 0x80;
    w->col[3] = 0x40;
    w->col2[0] = 0x20;
    w->col2[1] = 0x18;
    w->col2[2] = 8;
    w->col2[3] = 0x60;
    w->f107c = 16.0f;
    for (u = 0; u < 128; u++) {
        w->prog_b[u] = ((s32)(u * -0x4000)) / 128;
        w->live_b[u] = 0;
    }
    w->flicker = 0.0f;
    w->col_b[0] = 0x80;
    w->col_b[1] = 0x80;
    w->col_b[2] = 0x80;
    w->col_b[3] = 0x20;
    w->rate_b = 0x313;
    w->step_b = 0;
    w->w198c = 0x152;
    w->orbs256_spin = 0x200;
    w->radius = 32.0f;
    w->size_base = 4.0f;
    w->size_swing = 10.0f;
    w->size_wobble = 3.0f;
    w->orbs256_tex_w = 128.0f;
    w->orbs256_tex_h = 32.0f;
    w->atlas_b[0] = 0x40;
    w->atlas_b[1] = 0;
    w->atlas_b[2] = 0x20;
    w->atlas_b[3] = 0x20;
    for (u = 0; u < 256; u++) {
        w->prog_c[u] = ((s32)(u * -0x4000)) / 256;
        w->live_c[u] = 0;
    }
    w->col_c[0] = 0x80;
    w->col_c[1] = 0x80;
    w->col_c[2] = 0x80;
    w->col_c[3] = 0x40;
    w->rate_c = 0x283;
    w->step_c = 0;
    w->w2bc0 = 0x152;
    w->orbs_spin = 0;
    w->c0 = 32.0f;
    w->c1 = 2.0f;
    w->c2 = 1.0f;
    w->c3 = 1.0f;
    return ret;
}
