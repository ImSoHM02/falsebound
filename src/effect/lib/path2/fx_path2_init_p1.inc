/*
 * Start state of a path stream of the second kind (z048): loads four textures (the result is 5 when one is missing,
 * else 0), takes the target's start and end points, and fills the rings: the progress of mote i of ring A is
 * -i * 0x4400 / 128, of sprite k of ring B -k * 0x4000 / 18 and of sprite m of ring C -m * 0x4000 / 6; the rest are
 * the effect's own constants (rates, radii, sprite sizes, texture windows, colours).
 */
static s32 fx_path2_init_p1(FxOrb64Ctl* ctl, s32 cmd, FxPath2Work* w)
{
    s32 ret;
    u32 i;
    s32 j;
    u32 k;
    u32 m;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->w9c = w->w9c | 0x10;
    w->stage = 0;
    w->sub = 0;
    w->frame = 0;
    w->v90 = ctl->src;
    w->v84 = ctl->dir;
    w->nseg = 0;
    w->tail_t = 0;
    w->t = 0;
    w->moving = 0;
    w->rate = 0x500;
    w->seg = 0;
    w->blend_a = 1;
    w->wb4 = 0x80;
    if (w->wb4 > 0x80) {
        w->wb4 = 0x80;
    }
    for (i = 0; i < 128; i++) {
        w->prog_a[i] = ((s32)(i * -17408)) / 128;
        w->live_a[i] = 0;
        w->start[i] = ctl->src;
        w->end[i] = ctl->p2;
    }
    w->wb0 = 0;
    w->rate_a = 0x283;
    w->a_lift = 12.0f;
    w->a_flat = 12.0f;
    w->a_grow = 4.0f;
    w->a_wobble = 4.0f;
    w->a_size = 10.0f;
    w->a_size_grow = 8.0f;
    w->a_size_wobble = 4.0f;
    w->fdc = 16.0f;
    w->atlas_a[0] = 0x20;
    w->atlas_a[1] = 0x20;
    w->atlas_a[2] = 0;
    w->atlas_a[3] = 0;
    w->atlas_a[4] = 0x20;
    w->atlas_a[5] = 0x20;
    w->col_a[0] = 0x80;
    w->col_a[1] = 0x60;
    w->col_a[2] = 0x40;
    w->col_a[3] = 0x20;
    for (j = 0; j < 3; j++) {
        for (m = 0; m < 18; m++) {
            w->prog_b[j][m] = ((s32)(m * -16384)) / 18;
            for (k = 0; k < 6; k++) {
                w->live_c[j][m][k] = 0;
                w->prog_c[j][m][k] = ((s32)(k * -16384)) / 6;
            }
        }
    }
    w->blend_b = 1;
    w->rate_b = 0x400;
    w->b_radius = 32.0f;
    w->b_lift = 32.0f;
    w->b_size = 2.0f;
    w->b_size_grow = 8.0f;
    w->col_b[0] = 0x80;
    w->col_b[1] = 0x60;
    w->col_b[2] = 0x40;
    w->col_b[3] = 0x10;
    w->rate_c = 0x280;
    w->c_radius = 1.0f;
    w->c_radius_grow = 2.5f;
    w->c_size = 4.0f;
    w->c_size_grow = 10.0f;
    w->col_c[0] = 0x80;
    w->col_c[1] = 0x60;
    w->col_c[2] = 0x40;
    w->col_c[3] = 0x20;
    w->atlas_c[0] = 0x20;
    w->atlas_c[1] = 0x20;
    w->atlas_c[2] = 0;
    w->atlas_c[3] = 0;
    w->atlas_c[4] = 0x20;
    w->atlas_c[5] = 0x20;
    w->glint_size = 2.0f;
    w->glint_size_grow = 14.0f;
    w->col_d[0] = 0x80;
    w->col_d[1] = 0x60;
    w->col_d[2] = 0x40;
    w->col_d[3] = 0x10;
    return ret;
}
