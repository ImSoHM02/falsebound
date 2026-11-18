/*
 * Start state of b150's grid effect (FxGB150Work): as fx_grid_init_p6 (64 motes, 24 columns of 16 cells), other start
 * values and a longer header: loads three textures (the result is 5 when one is missing, else 0), copies the
 * controller's end points and direction, and sets the effect's constants.
 */
static s32 fx_grid_init_p8(FxWaveCtl* ctl, s32 unused, FxGB150Work* w)
{
    u32 mote;
    u32 k;
    s32 row;
    s32 ret;

    w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex1 = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 0x29);
    if (w->tex0 != NULL && w->tex1 != NULL && w->tex2 != NULL) {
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
    w->n = 0x40;
    if (w->n > 0x40) {
        w->n = 0x40;
    }
    for (mote = 0; mote < 64; mote++) {
        w->prog[mote] = ((s32)(mote * -0x4000)) / 64;
        w->a[mote] = ctl->src;
        w->b[mote] = ctl->p2;
    }
    w->pmode = 3;
    w->second_glow = 1;
    w->mote_rate = 0x197;
    w->grow_size = 16.0f;
    w->base_size = 8.0f;
    w->spread = 16.0f;
    w->h764 = 0x80;
    w->h766 = 0x40;
    w->h768 = 0;
    w->h76a = 0;
    w->h76c = 0x20;
    w->h76e = 0x40;
    w->col_r = 0x80;
    w->col_g = 0x70;
    w->col_b = 0x20;
    w->amax1 = 0x40;
    w->col2_r = 0x80;
    w->col2_g = 0x70;
    w->col2_b = 0x20;
    w->amax2 = 4;
    w->f778 = 16.0f;
    for (row = 0; row < 24; row++) {
        w->start[row] = (row * -0x4000) / 24;
        for (k = 0; k < 16; k++) {
            w->lap[row][k] = 0;
            w->cell[row][k] = w->start[row] - ((s32)(k << 14)) / 16;
        }
    }
    w->row_rate = 0x180;
    w->grid_rate = 0x200;
    w->f7e0 = 48.0f;
    w->f7e4 = 32.0f;
    w->f7e8 = 16.0f;
    w->f7ec = 10.0f;
    w->row_color[0] = 0x80;
    w->row_color[1] = 0x70;
    w->row_color[2] = 0x20;
    w->row_color[3] = 0x80;
    w->f13f8 = 12.0f;
    w->f13fc = 4.0f;
    w->g_color[0] = 0x80;
    w->g_color[1] = 0x70;
    w->g_color[2] = 0x20;
    w->g_color[3] = 0x80;
    return ret;
}
