/*
 * Start state of the third part of the motes burst modules (FxMcWork): loads two effect textures (the result is 5 when
 * one of the three texture slots is empty; the third is never loaded), sets the scale of the controller, clears the stage
 * and fills the 256 motes (progress of mote i is -i * 0x4000 / 256) and their sprite cells.
 */
static s32 fx_mc_init(FxWaveCtl* ctl, s32 cmd, FxMcWork* w)
{
    s32 ret;
    u32 i;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->stage = 0;
    w->w10 = 0;
    w->w14 = 0;
    w->n84 = 2;
    for (i = 0; i < 256; i++) {
        w->prog[i] = ((s32)(i * -16384)) / 256;
        w->lap[i] = 0;
    }
    w->f1288 = 0.0f;
    w->col[0] = 0x80;
    w->col[1] = 0x80;
    w->col[2] = 0x80;
    w->col[3] = 0x20;
    w->n128c = 0x300;
    w->n1290 = 0;
    w->n1294 = 0x152;
    w->n1298 = 0x10;
    w->f129c = 4.0f;
    w->f12a4 = 2.0f;
    w->f12a0 = 1.0f;
    w->f12b0 = 64.0f;
    w->f12b4 = 64.0f;
    w->cx[0] = 0;
    w->cx[4] = 0;
    w->cw[0] = 0x40;
    w->cw[4] = 0x40;
    w->cx[1] = 0;
    w->cx[5] = 0;
    w->cw[1] = 0x40;
    w->cw[5] = 0x40;
    w->cx[2] = 0;
    w->cx[6] = 0;
    w->cw[2] = 0x40;
    w->cw[6] = 0x40;
    w->cx[3] = 0;
    w->cx[7] = 0;
    w->cw[3] = 0x40;
    w->cw[7] = 0x40;
    w->n12ac = 1;
    return ret;
}
