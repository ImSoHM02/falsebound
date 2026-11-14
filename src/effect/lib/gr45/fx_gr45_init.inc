/*
 * Start state of b045's spark grid (fn_92_5D8; fx_gi24_init with 384 sparks, three colour sets per part and the two
 * depth limits): loads three textures (the result is 5 when one is missing, else 0), takes the controller's source
 * point and direction, gives the sparks their start progress (-i * 0x4000 / 384: they follow each other) and the rows
 * and grid points theirs (-i * 0x4000 / 24, each point -u * 0x4000 / 16 behind its row), and sets the constants.
 */
static s32 fx_gr45_init(FxWaveCtl* ctl, s32 unused, FxGr45Work* w)
{
    s32 ret;
    u32 u;
    s32 i;
    u32 v;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x29);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->flags |= 0x10;
    w->stage = 0;
    w->grid_on = 0;
    w->frame = 0;
    w->center = ctl->src;
    w->dirv = ctl->dir;
    w->near_s = 20.0f;
    w->npts = 3;
    w->nspark = 0x180;
    if (w->nspark > 0x180) {
        w->nspark = 0x180;
    }
    for (v = 0; v < 384; v++) {
        w->prog[v] = ((s32)(v * -0x4000)) / 384;
    }
    w->mode = 3;
    w->rate = 0x297;
    w->kB = 12.0f;
    w->kC = 1.0f;
    w->kA = 12.0f;
    w->h2a84[0] = 0x80;
    w->h2a84[1] = 0x40;
    w->h2a84[2] = 0;
    w->h2a84[3] = 0;
    w->h2a84[4] = 0x20;
    w->h2a84[5] = 0x40;
    w->cr[0] = 0x60;
    w->cg[0] = 0x80;
    w->cb[0] = 0x20;
    w->ca[0] = 0x10;
    w->cr[1] = 0x10;
    w->cg[1] = 0x40;
    w->cb[1] = 0x80;
    w->ca[1] = 0x10;
    w->cr[2] = 0x80;
    w->cg[2] = 0x20;
    w->cb[2] = 0x60;
    w->ca[2] = 0x10;
    w->k2a9c = 16.0f;
    for (i = 0; i < 24; i++) {
        w->row_prog[i] = ((s32)(i * -0x4000)) / 24;
        for (u = 0; u < 16; u++) {
            w->prog_a[i][u] = 0;
            w->prog_b[i][u] = w->row_prog[i] - ((s32)(u << 14)) / 16;
        }
    }
    w->near_g = 20.0f;
    w->row_rate = 0x180;
    w->grid_rate = 0x200;
    w->row_k = 48.0f;
    w->row_m = 32.0f;
    w->row_y = 12.0f;
    w->row_dy = 12.0f;
    w->row_r[0] = 0x60;
    w->row_g[0] = 0x80;
    w->row_b[0] = 0x30;
    w->row_a[0] = 0x18;
    w->row_r[1] = 0x30;
    w->row_g[1] = 0x60;
    w->row_b[1] = 0x80;
    w->row_a[1] = 0x18;
    w->row_r[2] = 0x80;
    w->row_g[2] = 0x30;
    w->row_b[2] = 0x60;
    w->row_a[2] = 0x18;
    w->g_r = 12.0f;
    w->g_y = 6.0f;
    w->g_cr[0] = 0x60;
    w->g_cg[0] = 0x80;
    w->g_cb[0] = 0x30;
    w->g_ca[0] = 0x18;
    w->g_cr[1] = 0x20;
    w->g_cg[1] = 0x40;
    w->g_cb[1] = 0x80;
    w->g_ca[1] = 0x18;
    w->g_cr[2] = 0x80;
    w->g_cg[2] = 0x30;
    w->g_cb[2] = 0x60;
    w->g_ca[2] = 0x18;
    return ret;
}
