/*
 * Start state of the 192-spark grid effect (b015, z039): loads three textures (the result is 5 when one is missing,
 * else 0), takes the controller's source point and direction, puts every spark at the source with the start progress
 * (-i * 0x4000 / 192: they follow each other) and sets the grid's rows (progress -i * 0x4000 / 24, and a second
 * progress per point -j * 0x4000 / 16 behind its row's) and the constants of both parts.
 */
static s32 fx_gi24_init(FxWaveCtl* ctl, s32 unused, FxGi24Work* w)
{
    s32 ret;
    u32 cell;
    s32 i;
    u32 mote;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0);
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
    w->npts = 2;
    w->nspark = 0xC0;
    if (w->nspark > 0xC0) {
        w->nspark = 0xC0;
    }
    for (mote = 0; mote < 192; mote++) {
        w->prog[mote] = ((s32)(mote * -0x4000)) / 192;
        w->start[mote] = ctl->src;
    }
    w->mode = 3;
    w->rate = 0x280;
    w->kB = 16.0f;
    w->kC = 2.0f;
    w->kA = 16.0f;
    w->h1574[0] = 0x80;
    w->h1574[1] = 0x40;
    w->h1574[2] = 0;
    w->h1574[3] = 0;
    w->h1574[4] = 0x20;
    w->h1574[5] = 0x40;
    w->col[0] = 0x50;
    w->col[1] = 0x60;
    w->col[2] = 0x80;
    w->amax1 = 0xFF;
    w->c1584[0] = 0x20;
    w->c1584[1] = 0x18;
    w->c1584[2] = 8;
    w->amax2 = 0x60;
    w->k1588 = 16.0f;
    for (i = 0; i < 24; i++) {
        w->row_prog[i] = ((s32)(i * -0x4000)) / 24;
        for (cell = 0; cell < 16; cell++) {
            w->prog_a[i][cell] = 0;
            w->prog_b[i][cell] = w->row_prog[i] - ((s32)(cell << 14)) / 16;
        }
    }
    w->row_rate = 0x280;
    w->grid_rate = 0x300;
    w->row_k = 48.0f;
    w->row_m = 32.0f;
    w->row_y = 16.0f;
    w->row_dy = 10.0f;
    w->row_col[0] = 0x50;
    w->row_col[1] = 0x60;
    w->row_col[2] = 0x80;
    w->row_alpha = 0x10;
    w->g_r = 12.0f;
    w->g_y = 4.0f;
    w->g_col[0] = 0x50;
    w->g_col[1] = 0x60;
    w->g_col[2] = 0x80;
    w->g_alpha = 0x20;
    return ret;
}
