/* Patched from fx_swirl2_init: same layout, the squares advance by 0x300 per frame (b117). */
/*
 * Start state of the second part of effect b118 (FxSwirl2Work): loads three textures (the result is 5 when one is
 * missing, else 0), copies the source point and the direction of the controller and spreads the progress of the 64
 * squares over one lap behind each other (square i starts at -i * 0x4000 / 64).
 */
static s32 fx_swirl2_init_p1(FxWaveCtl* ctl, s32 unused, FxSwirl2Work* w)
{
    s32 ret;
    u32 sq;

    w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x2C);
    w->tex1 = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 1);
    if (w->tex0 != NULL && w->tex1 != NULL && w->tex2 != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->flags |= 0x10;
    w->stage = 0;
    w->frame = 0;
    w->a = ctl->src;
    w->b = ctl->dir;
    w->src_y = 2.0f;
    for (sq = 0; sq < 64; sq++) {
        w->prog[sq] = ((s32)(sq * -0x4000)) / 64;
        w->hit[sq] = 0;
    }
    w->rate = 0x300;
    w->k4d0 = 5.0f;
    w->k4d4 = 0.0f;
    w->size_base = 3.0f;
    w->size_wobble = 2.0f;
    w->size_grow = 3.0f;
    w->col[0] = 0x40;
    w->col[1] = 0x60;
    w->col[2] = 0x80;
    w->alpha = 0x20;
    w->tex_w = 128.0f;
    w->tex_h = 32.0f;
    w->tx = 0;
    w->ty = 0;
    w->tw = 0x20;
    w->th = 0x20;
    w->k4f8 = 0;
    w->k4fc = 3;
    w->k500 = 4;
    w->c504 = 0xFF;
    w->c505 = 0x20;
    w->c506 = 0;
    return ret;
}
