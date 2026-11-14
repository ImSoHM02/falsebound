/*
 * Start state of b031's stream: loads four textures (the result is 5 when one is missing, else 0) and fills the rings
 * like fx_path3_init without the path: the 128 motes of ring A start at the host's two points with the progress
 * -i * 0x4400 / 128, sprite i of ring B at -i * 0x4000 / 20 and sprite k of ring C at -k * 0x4000 / 8; the rest are
 * the effect's own constants (rates, radii, sprite sizes, texture windows, colours).
 */
static s32 fx_pb31_init(FxOrb64Ctl* ctl, s32 cmd, FxPb31Work* w)
{
    s32 ret;
    u32 i;
    u32 k;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 1);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->flags = w->flags | 0x10;
    w->stage = 0;
    w->sub = 0;
    w->frame = 0;
    w->blend_a = 1;
    w->w40 = 0x80;
    if (w->w40 > 0x80) {
        w->w40 = 0x80;
    }
    for (i = 0; i < 128; i++) {
        w->prog_a[i] = ((s32)(i * -17408)) / 128;
        w->live_a[i] = 0;
        w->start[i] = ctl->src;
        w->end[i] = ctl->p2;
    }
    w->w3c = 0;
    w->rate_a = 0x283;
    w->r0 = 0.5f;
    w->r1 = 4.0f;
    w->r2 = 2.0f;
    w->s0 = 2.0f;
    w->s1 = 16.0f;
    w->s2 = 4.0f;
    w->f60 = 16.0f;
    w->atlas_a[0] = 0x80;
    w->atlas_a[1] = 0x40;
    w->atlas_a[2] = 0;
    w->atlas_a[3] = 0;
    w->atlas_a[4] = 0x20;
    w->atlas_a[5] = 0x40;
    w->col_a[0] = 0x80;
    w->col_a[1] = 0x40;
    w->col_a[2] = 0x80;
    w->col_a[3] = 0x50;
    for (i = 0; i < 20; i++) {
        w->prog_b[i] = ((s32)(i * -16384)) / 20;
        for (k = 0; k < 8; k++) {
            w->live_c[i][k] = 0;
            w->prog_c[i][k] = ((s32)(k * -16384)) / 8;
        }
    }
    w->blend_b = 1;
    w->rate_b = 0x200;
    w->b0 = 32.0f;
    w->b1 = 32.0f;
    w->b2 = 2.0f;
    w->b3 = 8.0f;
    w->col_b[0] = 0xFF;
    w->col_b[1] = 0x40;
    w->col_b[2] = 0x20;
    w->col_b[3] = 0xFF;
    w->rate_c = 0x200;
    w->c0 = 2.0f;
    w->c1 = 6.0f;
    w->c2 = 4.0f;
    w->c3 = 10.0f;
    w->col_c[0] = 0x80;
    w->col_c[1] = 0x50;
    w->col_c[2] = 0x80;
    w->col_c[3] = 0x60;
    w->atlas_c[0] = 0x80;
    w->atlas_c[1] = 0x40;
    w->atlas_c[2] = 0;
    w->atlas_c[3] = 0;
    w->atlas_c[4] = 0x20;
    w->atlas_c[5] = 0x40;
    w->d0 = 0.0f;
    w->d1 = 20.0f;
    w->col_d[0] = 0xFF;
    w->col_d[1] = 0x40;
    w->col_d[2] = 0x20;
    w->col_d[3] = 0xFF;
    return ret;
}
