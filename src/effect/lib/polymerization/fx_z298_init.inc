/*
 * The start of z298 (Polymerization): four textures, the disc (radius 50; the ring scale is written as 100 and then
 * overwritten with 2, as in the original), the ball, the 128 sparks spread over one turn of progress and their four
 * 32 x 32 texture cells, of which only the first is used (ncells 1).
 */
static s32 fx_z298_init(FxWaveCtl* ctl, s32 cmd, FxZ298Work* w)
{
    s32 ret;
    int i;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x17);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL) {
        i = 0;
    } else {
        i = 5;
    }
    ret = i;
    w->stage = 0;
    w->frame = 0;
    w->twist = 0;
    w->k80 = 0;
    w->k84 = 0;
    w->famax = 0x80;
    w->fade = 0;
    w->closing = 0;
    w->dprog = 0;
    w->drate = 0x300;
    w->drad = 50.0f;
    w->dscale = 100.0f;
    w->dscale = 2.0f;
    w->dcol0[0] = 0xB0;
    w->dcol0[1] = 0xB0;
    w->dcol0[2] = 0xFF;
    w->dcol0[3] = 0x60;
    w->dcol1[0] = 0x40;
    w->dcol1[1] = 0x40;
    w->dcol1[2] = 0xFF;
    w->dcol1[3] = 0x60;
    w->dphase = 0x800;
    w->dwob = 1.05f;
    w->kC8 = 256.0f;
    w->bw1 = 16.0f;
    w->bw2 = 16.0f;
    w->bprog = 0;
    w->bdone = 0;
    w->bfade = 0;
    w->brad = w->kC8;
    w->bcol0[0] = 0x70;
    w->bcol0[1] = 0x70;
    w->bcol0[2] = 0x80;
    w->bcol1[0] = 0x40;
    w->bcol1[1] = 0x40;
    w->bcol1[2] = 0xFF;
    w->kEB = 0x60;
    w->balpha = w->kEB;
    w->brate = 0x400;
    w->bspin = 0x200;
    w->kD8[0] = 0x80;
    w->kD8[1] = 0x80;
    w->kD8[2] = 0;
    w->kD8[3] = 0;
    w->kD8[4] = 0x20;
    w->kD8[5] = 0x20;
    for (i = 0; i < 128; i++) {
        w->sprog[i] = (i * -0x4000) / 128;
    }
    w->sflicker = 1.0f;
    w->scol[0] = 0x80;
    w->scol[1] = 0x80;
    w->scol[2] = 0x80;
    w->scol[3] = 0x80;
    w->srate = 0x487;
    w->k9f4 = 0x152;
    w->sspin = 0x100;
    w->srad0 = 8.0f;
    w->srad1 = 400.0f;
    w->kA04 = 1.0f;
    w->ssize0 = 8.0f;
    w->ssize1 = 16.0f;
    w->ssize2 = 8.0f;
    w->ncells = 1;
    w->texw = 128.0f;
    w->texh = 64.0f;
    w->cu[0] = 0x20;
    w->cv[0] = 0x20;
    w->cw[0] = 0x20;
    w->ch[0] = 0x20;
    w->cu[1] = 0x20;
    w->cv[1] = 0x20;
    w->cw[1] = 0x20;
    w->ch[1] = 0x20;
    w->cu[2] = 0x40;
    w->cv[2] = 0;
    w->cw[2] = 0x20;
    w->ch[2] = 0x20;
    w->cu[3] = 0;
    w->cv[3] = 0x20;
    w->cw[3] = 0x20;
    w->ch[3] = 0x20;
    return ret;
}
