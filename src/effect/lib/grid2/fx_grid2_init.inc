/*
 * Start state of the mote grid (z039): loads three textures (the result is 5 when one is missing, else 0), takes the
 * target's start point and direction, and fills the rings: the progress of mote i is -i * 0x4000 / 192 (they follow
 * each other), of grid row i -i * 0x4000 / 24 and of the point k of a row that counter less k * 0x4000 / 16. The rest
 * are the effect's own constants (rates, radii, colours).
 */
static s32 fx_grid2_init(FxOrb64Ctl* ctl, s32 cmd, FxGrid2Work* w)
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
    w->w94 |= 0x10;
    w->stage = 0;
    w->sub = 0;
    w->frame = 0;
    w->v88 = ctl->src;
    w->v7c = ctl->dir;
    w->nbpos = 2;
    w->wac = 0xC0;
    if (w->wac > 0xC0) {
        w->wac = 0xC0;
    }
    for (mote = 0; mote < 192; mote++) {
        w->prog[mote] = ((s32)(mote * -0x4000)) / 192;
        w->start[mote] = ctl->src;
    }
    w->mode = 3;
    w->rate_a = 0x280;
    w->kB = 16.0f;
    w->kC = 2.0f;
    w->kA = 16.0f;
    w->atlas[0] = 0x80;
    w->atlas[1] = 0x40;
    w->atlas[2] = 0;
    w->atlas[3] = 0;
    w->atlas[4] = 0x20;
    w->atlas[5] = 0x40;
    w->col[0] = 0x50;
    w->col[1] = 0x60;
    w->col[2] = 0x80;
    w->amax1 = 0xFF;
    w->col2[0] = 0x20;
    w->col2[1] = 0x18;
    w->col2[2] = 8;
    w->amax2 = 0x60;
    w->f15d4 = 16.0f;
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
    w->row_color[0] = 0x50;
    w->row_color[1] = 0x60;
    w->row_color[2] = 0x80;
    w->row_alpha = 0x10;
    w->g_r = 12.0f;
    w->g_y = 4.0f;
    w->g_color[0] = 0x50;
    w->g_color[1] = 0x60;
    w->g_color[2] = 0x80;
    w->g_alpha = 0x20;
    return ret;
}
