/* fx_b7_part_init of b010: the swarm's wave height k1258 is 0. */
#define K1258 0.0f
static s32 fx_b7_part_init_p1(FxWaveCtl* ctl, s32 unused, FxB7PartInitWork* w)
{
    u32 i;
    s32 ret;

    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0);
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->mode = 0;
    w->k122c = 1;
    w->tick = 0;
    w->k1234 = 0x100;
    w->base = 0x300;
    w->rate = 0x30;
    for (i = 0; i < 256; i++) {
        w->prog[i] = ((s32)(i * -0x4000)) / 256;
        w->laps[i] = 0;
        ((u8*)w)[0x1260 + i] = 0; /* w->alpha[i]; the pointer form keeps the original schedule */
    }
    w->col[0] = 0x80;
    w->col[1] = 0x80;
    ret = 5;
    w->col[2] = 0x80;
    w->amax = 0x30;
    w->radius = 20.0f;
    w->hgt = 2.0f;
    w->scale = 10.0f;
    w->k1254 = 0.0f;
    w->k1258 = K1258;
    w->spin2 = 0x458;
    w->spin = 0x153;
    if (w->tex != NULL) {
        ret = 0;
    }
    return ret;
}
#undef K1258
