/* Patched from fx_b7_a_init: same layout, other start values. */
/*
 * Start state of part A of the b007 family (fxbeam_rings.h): loads the four textures (the result is 5 when one is missing),
 * takes the controller's source point and direction, clears the ten beams (disc radii 2 and 6), sets the disc colours,
 * gives every point of the burst rings its start progress (-j * 0x4000 / 24: the points follow each other), sets the
 * three rings (rates 4, 3 and 2 times the beam rate), the band and the point light.
 */
static s32 fx_b7_a_init_p1(FxWaveCtl* ctl, s32 cmd, FxB7AWork* w)
{
    s32 ret;
    int i;
    int j;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x16);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->flags |= 0x10;
    w->stage = 0;
    w->frame = 0;
    w->src = ctl->src;
    w->dir = ctl->dir;
    for (i = 0; i < 10; i++) {
        w->state[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        w->prog[i] = 0;
        w->r1[i] = 2.0f;
        w->r2[i] = 6.0f;
        w->k1b0[i] = 0;
        w->sub[i] = 0;
    }
    w->rate = 0x200;
    w->k194 = 10.0f;
    w->k198 = 24.0f;
    w->dc0.c[0] = 0xFF;
    w->dc0.c[1] = 0xEF;
    w->dc0.c[2] = 0xDF;
    w->dc0.amax = 0xFF;
    w->dc0.c[3] = w->dc0.amax;
    w->dc1.c[0] = 0x80;
    w->dc1.c[1] = 0x20;
    w->dc1.c[2] = 0;
    w->dc1.amax = 0x80;
    w->dc1.c[3] = w->dc1.amax;
    w->dspin = 0x800;
    w->dwob = 1.2f;
    w->k1d8 = 0x200;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 24; j++) {
            w->prog2[i][j] = (j * -0x4000) / 24;
            w->phase2[i][j] = 0;
        }
    }
    w->ring[0].rate = w->rate * 4;
    w->ring[0].amp = 3.0f;
    w->ring[0].base = 3.0f;
    w->ring[0].spin = 16.0f;
    w->ring[0].amp2 = 10.0f;
    w->ring[0].base2 = 5.0f;
    w->ring[0].col[0] = 0x80;
    w->ring[0].col[1] = 0x40;
    w->ring[0].col[2] = 0x20;
    w->ring[0].col[3] = 0x30;
    w->ring[1].rate = w->rate * 3;
    w->ring[1].amp = 2.0f;
    w->ring[1].base = 1.0f;
    w->ring[1].spin = 16.0f;
    w->ring[1].amp2 = 8.0f;
    w->ring[1].base2 = 2.0f;
    w->ring[1].col[0] = 0x80;
    w->ring[1].col[1] = 0x40;
    w->ring[1].col[2] = 0x20;
    w->ring[1].col[3] = 0x40;
    w->ring[2].rate = w->rate * 2;
    w->ring[2].amp = 5.0f;
    w->ring[2].base = 3.0f;
    w->ring[2].spin = 0.0f;
    w->ring[2].amp2 = 8.0f;
    w->ring[2].base2 = 2.0f;
    w->ring[2].col[0] = 0x20;
    w->ring[2].col[1] = 0x20;
    w->ring[2].col[2] = 0x20;
    w->ring[2].col[3] = 0x80;
    for (i = 0; i < 10; i++) {
        w->prog3[i] = 0;
    }
    w->rate3 = 0x300;
    w->rad3 = 32.0f;
    w->row_off1 = 0.2f;
    w->row_off2 = 2.0f;
    w->bc0.c[0] = 0xFF;
    w->bc0.c[1] = 0x80;
    w->bc0.c[2] = 0x80;
    w->bc0.amax = 0x80;
    w->bc0.c[3] = w->bc0.amax;
    w->bc1.c[0] = 0x80;
    w->bc1.c[1] = 0x20;
    w->bc1.c[2] = 0;
    w->bc1.amax = 0x80;
    w->bc1.c[3] = w->bc1.amax;
    w->bspin = 0x400;
    w->bwob = 1.2f;
    w->light_mode = 0;
    w->light_lv = 0;
    w->light_slot = 4;
    w->light_flags = 4;
    w->light_rgb[0] = 0xFF;
    w->light_rgb[1] = 0x50;
    w->light_rgb[2] = 0;
    return ret;
}
