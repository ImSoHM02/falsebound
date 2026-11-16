/*
 * Start state of the support aura (z261, fn_41_838): loads four textures (the result is 5 when one is missing, else 0)
 * and sets every part's start values. The start argument `cmd` (the module's fx_arg, 0-3) picks the colours of the
 * disc, the rings and the dome (0 orange-red, 1 yellow, 2 green, anything else violet) and the sparkle's cell in the
 * atlas. Two tests are left over from removed differences: the blend mode is 1 for every argument, and the sparkle
 * colour is the same. The cell test asks for argument 1 twice (an original slip: argument 2 gets the violet cell).
 */
static s32 fx_sup_init(FxSupCtl* ctl, s32 cmd, FxSupWork* w)
{
    s32 ret;
    int i;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 4);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 7);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->stage = 0;
    w->k74 = 0;
    w->frame = 0;
    w->level = 0x4000;
    w->fade = 0x300;
    w->cur = 0;
    if (cmd == 2) {
        w->blend = 1;
    } else {
        w->blend = 1;
    }
    w->grow = 0;
    w->grow_rate = 0x200;
    w->radius = 20.0f;
    w->step = 4.0f;
    if (cmd == 0) {
        w->dc0[0] = 0x80;
        w->dc0[1] = 0x60;
        w->dc0[2] = 0x60;
        w->dc0[3] = 0x80;
        w->dc1[0] = 0x80;
        w->dc1[1] = 0x10;
        w->dc1[2] = 0;
        w->dc1[3] = 0x80;
    } else if (cmd == 1) {
        w->dc0[0] = 0x80;
        w->dc0[1] = 0x70;
        w->dc0[2] = 0x60;
        w->dc0[3] = 0x80;
        w->dc1[0] = 0x80;
        w->dc1[1] = 0x60;
        w->dc1[2] = 0;
        w->dc1[3] = 0x80;
    } else if (cmd == 2) {
        w->dc0[0] = 0x60;
        w->dc0[1] = 0x80;
        w->dc0[2] = 0x60;
        w->dc0[3] = 0x80;
        w->dc1[0] = 0;
        w->dc1[1] = 0x80;
        w->dc1[2] = 0x20;
        w->dc1[3] = 0x80;
    } else {
        w->dc0[0] = 0x70;
        w->dc0[1] = 0x60;
        w->dc0[2] = 0x80;
        w->dc0[3] = 0x80;
        w->dc1[0] = 0x60;
        w->dc1[1] = 0x10;
        w->dc1[2] = 0x80;
        w->dc1[3] = 0x80;
    }
    w->rprog[0] = 0;
    w->rprog[1] = -0x800;
    w->rprog[2] = -0x1000;
    w->rprog[3] = -0x1800;
    w->rprog[4] = -0x2000;
    w->rprog[5] = -0x2800;
    w->rprog[6] = -0x3000;
    w->rprog[7] = -0x3800;
    w->rrate = 0x180;
    w->rheight = 50.0f;
    w->rradius = w->radius;
    w->rstep = 1.2f * w->step;
    if (cmd == 0) {
        w->rc0[0] = 0x80;
        w->rc0[1] = 0x60;
        w->rc0[2] = 0x60;
        w->rc0[3] = 0x80;
        w->rc1[0] = 0x80;
        w->rc1[1] = 0x10;
        w->rc1[2] = 0;
        w->rc1[3] = 0;
    } else if (cmd == 1) {
        w->rc0[0] = 0x80;
        w->rc0[1] = 0x60;
        w->rc0[2] = 0x40;
        w->rc0[3] = 0x80;
        w->rc1[0] = 0x80;
        w->rc1[1] = 0x60;
        w->rc1[2] = 0;
        w->rc1[3] = 0;
    } else if (cmd == 2) {
        w->rc0[0] = 0x60;
        w->rc0[1] = 0x80;
        w->rc0[2] = 0x60;
        w->rc0[3] = 0x80;
        w->rc1[0] = 0;
        w->rc1[1] = 0x80;
        w->rc1[2] = 0x20;
        w->rc1[3] = 0;
    } else {
        w->rc0[0] = 0x70;
        w->rc0[1] = 0x60;
        w->rc0[2] = 0x80;
        w->rc0[3] = 0x80;
        w->rc1[0] = 0x60;
        w->rc1[1] = 0x10;
        w->rc1[2] = 0x80;
        w->rc1[3] = 0;
    }
    w->dome = 0;
    w->dome_rate = 0x200;
    w->kE0 = 0x50;
    w->dome_h = w->radius;
    w->dome_r = w->radius;
    w->kEC = 0.0f;
    w->kF0 = 0.0f;
    if (cmd == 0) {
        w->cr[0] = 0x80;
        w->cg[0] = 0x30;
        w->cb[0] = 0x10;
        w->ca[0] = 0x80;
        w->cr[1] = 0x80;
        w->cg[1] = 0x30;
        w->cb[1] = 0x10;
        w->ca[1] = 0x80;
    } else if (cmd == 1) {
        w->cr[0] = 0x80;
        w->cg[0] = 0x60;
        w->cb[0] = 0x20;
        w->ca[0] = 0x80;
        w->cr[1] = 0x80;
        w->cg[1] = 0x60;
        w->cb[1] = 0x20;
        w->ca[1] = 0x80;
    } else if (cmd == 2) {
        w->cr[0] = 0;
        w->cg[0] = 0x80;
        w->cb[0] = 0x40;
        w->ca[0] = 0x80;
        w->cr[1] = 0;
        w->cg[1] = 0x80;
        w->cb[1] = 0x20;
        w->ca[1] = 0x80;
    } else {
        w->cr[0] = 0x60;
        w->cg[0] = 0x10;
        w->cb[0] = 0x80;
        w->ca[0] = 0x80;
        w->cr[1] = 0x60;
        w->cg[1] = 0x10;
        w->cb[1] = 0x80;
        w->ca[1] = 0x80;
    }
    w->tw = 0x40;
    w->th = 0x40;
    w->u0 = 0;
    w->v0 = 0;
    w->du = w->tw / 10;
    w->dv = w->th / 2;
    for (i = 0; i < 60; i++) {
        w->mprog[i] = (i * -0x4000) / 60;
    }
    w->mrate = 0x280;
    w->mspin = 0x380;
    w->mwob = 0x300;
    w->mturn = 0x300;
    w->k208 = w->dome_h;
    w->mrad = 2.0f * w->radius;
    w->mrad2 = 8.0f;
    w->msize = 2.0f;
    w->mgrow = 3.0f;
    w->mwsize = 2.0f;
    if (cmd == 2) {
        w->mc[0] = 0x80;
        w->mc[1] = 0x80;
        w->mc[2] = 0x80;
        w->mc[3] = 0xFF;
    } else {
        w->mc[0] = 0x80;
        w->mc[1] = 0x80;
        w->mc[2] = 0x80;
        w->mc[3] = 0xFF;
    }
    w->tex_w = 0x80;
    w->tex_h = 0x40;
    if (cmd == 0) {
        w->tx = 0;
        w->ty = 0x20;
    } else if (cmd == 1) {
        w->tx = 0x40;
        w->ty = 0;
    } else if (cmd == 1) {
        w->tx = 0x40;
        w->ty = 0x20;
    } else {
        w->tx = 0x60;
        w->ty = 0x20;
    }
    w->txw = 0x20;
    w->txh = 0x20;
    w->kc[0] = 0;
    w->kc[1] = -0x2000;
    w->kc_rate = 0x400;
    w->k23C = 0x1000;
    w->k248 = w->dome_h;
    w->k24C = w->radius - 2.0f;
    w->k250 = 2.0f;
    w->k240 = 0.5f;
    w->k244 = 0.5f;
    w->k254[0] = 0x80;
    w->k254[1] = 0x80;
    w->k254[2] = 0x80;
    w->k254[3] = 0x80;
    w->k258[0] = 0x80;
    w->k258[1] = 0x40;
    w->k258[2] = 0x10;
    w->k258[3] = 0x10;
    w->k258[4] = 0x10;
    w->k258[5] = 0x10;
    return ret;
}
