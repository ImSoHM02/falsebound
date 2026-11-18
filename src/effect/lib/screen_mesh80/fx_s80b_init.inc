/*
 * Start state of b027's second part (FxS80BWork): loads four textures (the result is 5 when one is missing, else 0),
 * sets flag 0x10, the 12 x 20 ring B timers (angle base + span / 20 * i / 12 + span * j / 20, progress
 * -i * 0x1800 / 12 - j * rate * n / 20), the 16 x 10 ring C sprites (-j * 0x4000 / 10) and the constants of rings
 * B, C and D.
 */
static s32 fx_s80b_init(FxWaveCtl* ctl, s32 cmd, FxS80BWork* w)
{
    s32 ret;
    int j;
    s32 i;
    s32 ang_ofs;
    s32 start_prog;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 1);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->flags |= 0x10;
    w->stage = 0;
    w->sub = 0;
    w->frame = 0;
    w->n_b = 4;
    w->base_b = 0x1000;
    w->span_b = 0x6000;
    w->rate_b = 0x180;
    for (i = 0; i < 12; i++) {
        ang_ofs = ((w->span_b / 20) * i) / 12;
        start_prog = (i * -0x1800) / 12;
        for (j = 0; j < 20; j++) {
            w->ang_b[i][j] = w->base_b + ang_ofs + (w->span_b * j) / 20;
            w->prog_b[i][j] = start_prog - (j * (w->rate_b * w->n_b)) / 20;
            w->live_b[i][j] = 0;
            w->b1c7c[i][j] = 0;
        }
    }
    w->b0 = 1.0f;
    w->b1 = 6.0f;
    w->b2 = 4.0f;
    w->b3 = 20.0f;
    w->col_b[0] = 0x80;
    w->col_b[1] = 0x50;
    w->col_b[2] = 0x80;
    w->col_b[3] = 0x80;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 10; j++) {
            w->live_c[i][j] = 0;
            w->prog_c[i][j] = (j * -0x4000) / 10;
        }
    }
    w->blend_c = 1;
    w->rise = 0;
    w->rise_rate = 0x400;
    w->f2420 = 1.0f;
    w->f2424 = 1.0f;
    w->f2428 = 2.0f;
    w->f242c = 8.0f;
    w->rate_c = 0x400;
    w->c0 = 0.5f;
    w->c1 = 1.0f;
    w->c2 = 4.0f;
    w->c3 = 4.0f;
    w->col_c[0] = 0x80;
    w->col_c[1] = 0x50;
    w->col_c[2] = 0x80;
    w->col_c[3] = 0x20;
    w->atlas_c[0] = 0x80;
    w->atlas_c[1] = 0x40;
    w->atlas_c[2] = 0;
    w->atlas_c[3] = 0;
    w->atlas_c[4] = 0x20;
    w->atlas_c[5] = 0x40;
    w->d0 = 4.0f;
    w->d1 = 4.0f;
    w->col_d[0] = 0xFF;
    w->col_d[1] = 0x40;
    w->col_d[2] = 0x20;
    w->col_d[3] = 0xFF;
    return ret;
}
