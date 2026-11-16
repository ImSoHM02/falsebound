/*
 * The start of b178: six textures, the 30 x 30 field on the plane y = 400 (x from -5000, z from -7500, steps
 * 10000 / 30 and 15000 / 30) with its own pulse phase per sprite, the 192 sparks spread over one turn of progress, the
 * 40 orbiting streams spread over one turn, and many constants nothing in the module reads.
 */
static s32 fx_b178_init(FxWaveCtl* ctl, s32 cmd, B178Work* w)
{
    s32 ret;
    int i;
    int j;
    int k;
    int l;
    int m;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 1);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL &&
        w->tex[5] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->k4c = 0;
    w->frame = 0;
    w->stage = 0;
    w->k64 = 0x150;
    w->k68 = 0x800;
    w->k6c = 24.0f;
    w->k70 = 16.0f;
    w->k74 = 0;
    w->k78 = 0;
    for (i = 0; i < 30; i++) {
        for (j = 0; j < 30; j++) {
            w->field[i][j].x = -5000.0f + (f32)((i * 10000) / 30);
            w->field[i][j].y = 400.0f;
            w->field[i][j].z = -7500.0f + (f32)((j * 15000) / 30);
            w->fsize[i][j] = 0.0f;
            w->fphase[i][j] = (i * 0x3584 + j * 0x6865) % 0x10000;
        }
    }
    w->fprog = 0;
    w->frate = 0x4000;
    w->fcol[0] = 0x30;
    w->fcol[1] = 0x30;
    w->fcol[2] = 0x40;
    w->famax = 0x40;
    w->kC8 = 300.0f;
    w->kCC = 300.0f;
    w->level_rate = 0x100;
    w->kFC = 0.5f;
    w->k100 = 0.5f;
    w->turn_angle = 0;
    w->turn_rate = 0x382;
    for (k = 0; k < 8; k++) {
        w->kDC[k] = ((k + 1) * 0x3800) / 8;
        w->kA8[k] = 10.0f;
        if (k < 0) {
            w->kA8[k] = -10.0f;
        }
    }
    w->kD4 = 1.0f;
    w->kD8 = 1.0f;
    w->level = 0;
    w->k108[0] = 0x80;
    w->k108[1] = 0x60;
    w->k108[2] = 0x60;
    w->k10c = 0x20;
    w->k108[3] = 0;
    for (l = 0; l < 192; l++) {
        w->sprog[l] = (l * -0x4000) / 192;
        w->sflag[l] = 0;
    }
    w->k77d0 = 1.0f;
    w->k77d4 = 0;
    w->scol[0] = 0x70;
    w->scol[1] = 0x60;
    w->scol[2] = 0x70;
    w->scol[3] = 0x20;
    w->sfade = 0;
    w->sfrate = 0x200;
    w->srate = 0x387;
    w->k77dc = 0;
    w->sturn = 0x82;
    w->sspin = 0x20;
    w->srad0 = 4.0f;
    w->srad1 = 512.0f;
    w->srad3 = 8.0f;
    w->ssize0 = 4.0f;
    w->ssize1 = 300.0f;
    w->ssize2 = 32.0f;
    w->k780c = 1;
    w->k7810 = 128.0f;
    w->k7814 = 64.0f;
    w->k7818[0][0] = 0x60;
    w->k7818[1][0] = 0;
    w->k7818[2][0] = 0x20;
    w->k7818[3][0] = 0x20;
    w->k7818[0][1] = 0x20;
    w->k7818[1][1] = 0x20;
    w->k7818[2][1] = 0x20;
    w->k7818[3][1] = 0x20;
    w->k7818[0][2] = 0x40;
    w->k7818[1][2] = 0;
    w->k7818[2][2] = 0x20;
    w->k7818[3][2] = 0x20;
    w->k7818[0][3] = 0;
    w->k7818[1][3] = 0x20;
    w->k7818[2][3] = 0x20;
    w->k7818[3][3] = 0x20;
    w->k4770 = 1;
    w->fhold = 0x4000;
    w->fhold_rate = 0x60;
    w->ffade = 0x4000;
    w->ffade_rate = 0x400;
    w->fgrow = 0;
    w->fgrow_rate = 0x180;
    w->k68bc = 0x600;
    w->k68c0 = 120.0f;
    w->k68c4 = 120.0f;
    w->k68c8 = 0x4000;
    w->k68cc = 0x4000;
    w->k68d8 = 0x400;
    w->k68d0 = 0x8000;
    w->k68dc = 0x2000;
    w->k68d4 = w->k68d0;
    w->k68e0 = w->k68d0;
    w->k68e4[0] = 0x80;
    w->k68e4[1] = 0x80;
    w->k68e4[2] = 0x80;
    w->k68e4[3] = 0x80;
    for (i = 0; i < 17; i++) {
        if (i < 8) {
            w->ramp[i] = w->k68e4[3];
        } else {
            w->ramp[i] = w->k68e4[3] - (w->k68e4[3] * (i - 8)) / 8;
        }
    }
    w->k784c = 1500.0f;
    w->k7850 = 40.0f;
    w->k7854 = 80.0f;
    w->burst_prog = 0;
    w->burst_full = 0;
    w->k7844 = 0;
    w->k7858 = w->k784c;
    w->k7868[0] = 0xFF;
    w->k7868[1] = 0xFF;
    w->k7868[2] = 0x80;
    w->k7868[3] = 0xFF;
    w->k7868[4] = 0x80;
    w->k7868[5] = 0x40;
    w->k7868[7] = 0x80;
    w->k7868[6] = w->k7868[7];
    w->burst_rate = 0x800;
    w->k7848 = 0x285;
    w->k785c[0] = 0x80;
    w->k785c[1] = 0x80;
    w->k785c[2] = 0;
    w->k785c[3] = 0;
    w->k785c[4] = 0x20;
    w->k785c[5] = 0x20;
    w->olag = 0x300;
    for (m = 0; m < 40; m++) {
        w->oprog[m] = (m * -0x4000) / 40;
        w->olaps[m] = 0;
    }
    w->orate = 0x480;
    w->orad = 2800.0f;
    w->owidth = 15.0f;
    w->ocol[0] = 0x80;
    w->ocol[1] = 0x80;
    w->ocol[2] = 0xFF;
    w->ocol[3] = 0x60;
    w->k7870 = 0;
    w->k7874 = 0;
    w->k7878 = 3;
    w->k787c = 4;
    w->k7880[0] = 0xFF;
    w->k7880[1] = 0x20;
    w->k7880[2] = 0;
    return ret;
}
