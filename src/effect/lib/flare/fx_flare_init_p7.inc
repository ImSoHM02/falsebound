/* Patched from fx_flare_init_p1: same layout, other start values. */
/* Patched from fx_flare_init: same layout, other start values. */
/*
 * Start state of the flare part (FxFlareWork): loads the effect texture 0x17 (the result is 5 when it is missing,
 * else 0) and sets the ten quads: quad i has progress (i + 1) * 0x3800 / 10, so they follow each other, and a
 * priority bias of +10 (the first two -10, drawn in front); the size, wobble, fade rate and colour are constants.
 */
static s32 fx_flare_init_p7(FxWaveCtl* ctl, s32 cmd, FxFlareWork* w)
{
    s32 ret;
    s32 i;

    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0x17);
    w->stage = 0;
    w->frame = 0;
    w->half_w = 15.0f;
    w->half_h = 15.0f;
    w->fade_rate = 0x200;
    w->wob_x = 0.2f;
    w->wob_y = 0.2f;
    w->phase = 0;
    w->phase_rate = 0x382;
    for (i = 0; i < 10; i++) {
        w->prog[i] = (i + 1) * 0x3800 / 10;
        w->bias[i] = 10.0f;
        if (i < 2) {
            w->bias[i] = -10.0f;
        }
    }
    w->grow_x = 2.0f;
    w->grow_y = 2.0f;
    w->fade = 0;
    w->col[0] = 0xFF;
    w->col[1] = 0xFF;
    w->col[2] = 0xFF;
    w->alpha_max = 0x80;
    w->alpha = 0;
    ret = 5;
    if (w->tex != NULL) {
        ret = 0;
    }
    return ret;
}
