/*
 * Start state of b150's grid effect (FxGB150Work): as fx_grid_init_p6 (64 motes, 24 columns of 16 cells), other start
 * values and a longer header: loads three textures (the result is 5 when one is missing, else 0), copies the
 * controller's end points and direction, and sets the effect's constants.
 */
static s32 fx_grid_init_p8(FxWaveCtl* ctl, s32 unused, FxGB150Work* w)
{
    u32 u;
    u32 k;
    s32 g;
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
    for (u = 0; u < 64; u++) {
        w->prog[u] = ((s32)(u * -0x4000)) / 64;
        w->a[u] = ctl->src;
        w->b[u] = ctl->p2;
    }
    w->w4c = 3;
    w->w64 = 1;
    w->mote_rate = 0x197;
    w->f75c = 16.0f;
    w->f760 = 8.0f;
    w->f758 = 16.0f;
    w->h764 = 0x80;
    w->h766 = 0x40;
    w->h768 = 0;
    w->h76a = 0;
    w->h76c = 0x20;
    w->h76e = 0x40;
    w->c770 = 0x80;
    w->c771 = 0x70;
    w->c772 = 0x20;
    w->c773 = 0x40;
    w->c774 = 0x80;
    w->c775 = 0x70;
    w->c776 = 0x20;
    w->c777 = 4;
    w->f778 = 16.0f;
    for (g = 0; g < 24; g++) {
        w->start[g] = (g * -0x4000) / 24;
        for (k = 0; k < 16; k++) {
            w->lap[g][k] = 0;
            w->cell[g][k] = w->start[g] - ((s32)(k << 14)) / 16;
        }
    }
    w->row_rate = 0x180;
    w->grid_rate = 0x200;
    w->f7e0 = 48.0f;
    w->f7e4 = 32.0f;
    w->f7e8 = 16.0f;
    w->f7ec = 10.0f;
    w->c7f0[0] = 0x80;
    w->c7f0[1] = 0x70;
    w->c7f0[2] = 0x20;
    w->c7f0[3] = 0x80;
    w->f13f8 = 12.0f;
    w->f13fc = 4.0f;
    w->c1400[0] = 0x80;
    w->c1400[1] = 0x70;
    w->c1400[2] = 0x20;
    w->c1400[3] = 0x80;
    return ret;
}
