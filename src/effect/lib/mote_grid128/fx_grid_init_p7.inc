/*
 * Start state of the b136 grid effect (FxGrid128Work): the b012 family's grid start (fx_grid_init) with 128 motes:
 * loads three textures (the result is 5 when one is missing, else 0), copies the controller's end points and its
 * direction, fills the 128 mote slots with the end points and their start progress (-i * 0x4000 / 128), then the 24
 * columns of 16 cells, and sets the effect's constants.
 */
static s32 fx_grid_init_p7(FxWaveCtl* ctl, s32 unused, FxGrid128Work* w)
{
    u32 mote;
    u32 k;
    s32 row;
    s32 ret;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x29);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x29);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->flags |= 0x10;
    w->mode = 0;
    w->stage = 0;
    w->frame = 0;
    w->src = ctl->src;
    w->dir = ctl->dir;
    w->n = 0x80;
    if (w->n > 0x80) {
        w->n = 0x80;
    }
    for (mote = 0; mote < 128; mote++) {
        w->mote_prog[mote] = ((s32)(mote * -0x4000)) / 128;
        w->start[mote] = ctl->src;
        w->end[mote] = ctl->p2;
    }
    w->pmode = 0;
    w->mote_rate = 0x379;
    w->kB = 16.0f;
    w->kC = 2.0f;
    w->kA = 16.0f;
    w->h[0] = 0x80;
    w->h[1] = 0x40;
    w->h[2] = 0;
    w->h[3] = 0;
    w->h[4] = 0x20;
    w->h[5] = 0x40;
    w->col[0] = 0x10;
    w->col[1] = 0x10;
    w->col[2] = 0x10;
    w->amax1 = 0x80;
    w->c2[0] = 0x20;
    w->c2[1] = 0x18;
    w->c2[2] = 8;
    w->amax2 = 0x60;
    w->f778 = 16.0f;
    for (row = 0; row < 24; row++) {
        w->row_prog[row] = (row * -0x4000) / 24;
        for (k = 0; k < 16; k++) {
            w->prog_a[row][k] = 0;
            w->prog_b[row][k] = w->row_prog[row] - ((s32)(k << 14)) / 16;
        }
    }
    w->row_rate = 0x180;
    w->grid_rate = 0x200;
    w->row_k = 48.0f;
    w->row_m = 32.0f;
    w->row_y = 16.0f;
    w->row_dy = 10.0f;
    w->row_color[0] = 0x10;
    w->row_color[1] = 0x10;
    w->row_color[2] = 0x10;
    w->row_amax = 0x80;
    w->g_r = 12.0f;
    w->g_y = 4.0f;
    w->g_color[0] = 0x50;
    w->g_color[1] = 0x60;
    w->g_color[2] = 0x80;
    w->g_amax = 0x20;
    return ret;
}
