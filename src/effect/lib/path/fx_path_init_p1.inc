/* Patched from fx_path_init: other textures, blend modes and colours. */
/*
 * Start state of a path stream: loads three sprite textures (the result is 5 when one is missing, else 0), takes
 * the target's start and end points, and fills the rings: the progress of mote i of ring A is -i * 0x4000 / 128,
 * of sprite k of ring B -k * 0x4000 / 24 and of sprite m of ring C -m * 0x4000 / 10 (they follow each other); the
 * rest are the effect's own constants (rates, radii, sprite sizes, colours).
 */
static s32 fx_path_init_p1(FxOrb64Ctl* ctl, s32 cmd, FxPathWork* w)
{
    s32 ret;
    u32 i;
    u32 k;
    s32 n;
    s32 j;

    w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex1 = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 1);
    if (w->tex0 != NULL && w->tex1 != NULL && w->tex2 != NULL) {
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
        w->prog_a[i] = ((s32)(i * -16384)) / 128;
        w->live_a[i] = 0;
        w->start[i] = ctl->src;
        w->end[i] = ctl->p2;
    }
    w->wb0 = 0;
    w->rate_a = 0x300;
    w->r0 = 1.0f;
    w->r1 = 8.0f;
    w->r2 = 4.0f;
    w->s0 = 2.0f;
    w->s1 = 16.0f;
    w->s2 = 4.0f;
    w->fd4 = 16.0f;
    w->cell[0] = 0x80;
    w->cell[1] = 0x40;
    w->cell[2] = 0;
    w->cell[3] = 0;
    w->cell[4] = 0x20;
    w->cell[5] = 0x40;
    w->col_a[0] = 0x30;
    w->col_a[1] = 0x60;
    w->col_a[2] = 0x80;
    w->col_a[3] = 0x20;
    for (j = 0; j < 3; j++) {
        for (n = 0; n < 24; n++) {
            w->prog_b[j][n] = ((s32)(n * -16384)) / 24;
            for (k = 0; k < 10; k++) {
                w->live_c[j][n][k] = 0;
                w->prog_c[j][n][k] = ((s32)(k * -16384)) / 10;
            }
        }
    }
    w->blend_b = 1;
    w->rate_b = 0x280;
    w->b0 = 32.0f;
    w->b1 = 32.0f;
    w->b2 = 4.0f;
    w->b3 = 6.0f;
    w->col_b[0] = 0x30;
    w->col_b[1] = 0x60;
    w->col_b[2] = 0x80;
    w->col_b[3] = 8;
    w->rate_c = 0x280;
    w->c0 = 1.0f;
    w->c1 = 2.5f;
    w->c2 = 2.0f;
    w->c3 = 12.0f;
    w->col_c[0] = 0x30;
    w->col_c[1] = 0x60;
    w->col_c[2] = 0x80;
    w->col_c[3] = 0x10;
    return ret;
}
