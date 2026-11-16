/*
 * Start state of the healing aura (z273, fn_46_838): loads four textures (the result is 5 when one is missing, else 0)
 * and sets every part's start values. The start argument `cmd` (the module's fx_arg, 0-2) picks the second colour of
 * the disc and the colours of the wall (0 blue, 1 yellow, 2 red, anything else violet) and the sparkle's cell in the
 * atlas.
 */
static s32 fx_heal_init(FxSupCtl* ctl, s32 cmd, FxHealWork* w)
{
    s32 ret;
    int i;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 7);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->stage = 0;
    w->k70 = 0;
    w->frame = 0;
    w->level = 0x4000;
    w->fade = 0x300;
    w->size = 0.0f;
    w->grow = 0;
    w->grow_rate = 0x200;
    w->radius = 10.0f;
    w->step = 4.0f;
    if (cmd == 0) {
        w->dc0[0] = 0x80;
        w->dc0[1] = 0x80;
        w->dc0[2] = 0x80;
        w->dc0[3] = 0x60;
        w->dc1[0] = 0;
        w->dc1[1] = 0x40;
        w->dc1[2] = 0x80;
        w->dc1[3] = 0x60;
    } else if (cmd == 1) {
        w->dc0[0] = 0x80;
        w->dc0[1] = 0x80;
        w->dc0[2] = 0x80;
        w->dc0[3] = 0x60;
        w->dc1[0] = 0x80;
        w->dc1[1] = 0x80;
        w->dc1[2] = 0;
        w->dc1[3] = 0x60;
    } else if (cmd == 2) {
        w->dc0[0] = 0x80;
        w->dc0[1] = 0x80;
        w->dc0[2] = 0x80;
        w->dc0[3] = 0x60;
        w->dc1[0] = 0x80;
        w->dc1[1] = 0;
        w->dc1[2] = 0;
        w->dc1[3] = 0x60;
    } else {
        w->dc0[0] = 0x80;
        w->dc0[1] = 0x80;
        w->dc0[2] = 0x80;
        w->dc0[3] = 0x60;
        w->dc1[0] = 0x60;
        w->dc1[1] = 0;
        w->dc1[2] = 0x80;
        w->dc1[3] = 0x60;
    }
    w->wall = 0;
    w->wall_rate = 0x200;
    w->kA0 = 0x50;
    w->wall_h = 70.0f;
    w->wall_r = w->radius;
    w->kAC = 0.0f;
    w->kB0 = 0.0f;
    if (cmd == 0) {
        w->cr[0] = 0x20;
        w->cg[0] = 0x80;
        w->cb[0] = 0x80;
        w->ca[0] = 0x80;
        w->cr[1] = 0x20;
        w->cg[1] = 0x40;
        w->cb[1] = 0x80;
        w->ca[1] = 0x80;
    } else if (cmd == 1) {
        w->cr[0] = 0x80;
        w->cg[0] = 0x80;
        w->cb[0] = 0x20;
        w->ca[0] = 0x80;
        w->cr[1] = 0x80;
        w->cg[1] = 0x80;
        w->cb[1] = 0x20;
        w->ca[1] = 0x80;
    } else if (cmd == 2) {
        w->cr[0] = 0x80;
        w->cg[0] = 0x20;
        w->cb[0] = 0x20;
        w->ca[0] = 0x80;
        w->cr[1] = 0x80;
        w->cg[1] = 0x20;
        w->cb[1] = 0x20;
        w->ca[1] = 0x80;
    } else {
        w->cr[0] = 0x80;
        w->cg[0] = 0x20;
        w->cb[0] = 0x60;
        w->ca[0] = 0x80;
        w->cr[1] = 0x60;
        w->cg[1] = 0x20;
        w->cb[1] = 0x80;
        w->ca[1] = 0x80;
    }
    w->tw = 0x40;
    w->th = 0x40;
    w->u0 = 0;
    w->v0 = 0;
    w->du = w->tw / 16;
    w->dv = w->th / 2;
    for (i = 0; i < 48; i++) {
        w->mprog[i] = (i * -0x4000) / 48;
    }
    w->mrate = 0x200;
    w->mspin = 0x200;
    w->mwob = 0x300;
    w->mturn = 0x300;
    w->mheight = w->wall_h;
    w->mrad = w->radius - 2.0f;
    w->mrad2 = 2.0f;
    w->msize = 2.5f;
    w->mgrow = 0.5f;
    w->mwsize = 2.0f;
    w->mc[0] = 0x80;
    w->mc[1] = 0x80;
    w->mc[2] = 0x80;
    w->mc[3] = 0x80;
    if (cmd == 0) {
        w->tx = 0x20;
        w->ty = 0x20;
    } else if (cmd == 1) {
        w->tx = 0x40;
        w->ty = 0;
    } else if (cmd == 2) {
        w->tx = 0;
        w->ty = 0x20;
    } else {
        w->tx = 0x60;
        w->ty = 0x20;
    }
    w->tex_w = 0x80;
    w->tex_h = 0x40;
    w->txw = 0x20;
    w->txh = 0x20;
    for (i = 0; i < 32; i++) {
        w->sprog[i] = (i * -0x4000) / 32;
    }
    w->srate = 0x400;
    w->slen = 0x1000;
    w->sheight = w->wall_h;
    w->srad = w->radius - 2.0f;
    w->swob = 2.0f;
    w->ssize = 0.5f;
    w->swsize = 0.5f;
    w->sc[0] = 0x80;
    w->sc[1] = 0x80;
    w->sc[2] = 0x80;
    w->sc[3] = 0x80;
    w->stex_w = 0x80;
    w->stex_h = 0x40;
    w->stx = 0x10;
    w->sty = 0x10;
    w->stxw = 0x10;
    w->stxh = 0x10;
    return ret;
}
