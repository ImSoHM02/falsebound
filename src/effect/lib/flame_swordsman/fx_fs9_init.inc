/*
 * Start state of z009's flames: loads four textures (5 when one is missing, else 0) and sets the four particle
 * sets: the flames of set A get a direction a_ang0 + (a_ang / 20) * row / 12 + a_ang * n / 20 and progress
 * counters that start a row step of -0x1800 / 12 and a flame step of a_rate * a_mul / 20 behind 0. The other sets
 * start spread over one cycle behind 0 (-n * 0x4000 / count).
 */
static s32 fx_fs9_init(void* unused0, s32 unused1, FxFs9Work* w)
{
    int j;
    int i;
    int k;
    s32 angle_off;
    s32 prog_off;
    s32 ret;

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
    w->k1C = 0;
    w->frame = 0;
    w->a_mul = 4;
    w->a_ang0 = 0x1000;
    w->a_ang = 0x6000;
    w->a_rate = 0x180;
    for (i = 0; i < 12; i++) {
        angle_off = ((w->a_ang / 20) * i) / 12;
        prog_off = (i * -0x1800) / 12;
        for (j = 0; j < 20; j++) {
            w->a_angle[i][j] = w->a_ang0 + angle_off + (w->a_ang * j) / 20;
            w->a_prog[i][j] = prog_off - (j * (w->a_rate * w->a_mul)) / 20;
            w->a_live[i][j] = 0;
            w->a_k[i][j] = 0;
        }
    }
    w->a_wob0 = 1.0f;
    w->a_wob1 = 6.0f;
    w->a_size0 = 4.0f;
    w->a_size1 = 20.0f;
    w->a_col[0] = 0x80;
    w->a_col[1] = 0x50;
    w->a_col[2] = 0x80;
    w->a_col[3] = 0x80;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 10; j++) {
            w->c_live[i][j] = 0;
            w->c_prog[i][j] = (j * -0x4000) / 10;
        }
    }
    w->blend = 1;
    w->c_grow = 0;
    w->c_grow_rate = 0x400;
    w->k246C = 1.0f;
    w->k2470 = 1.0f;
    w->k2474 = 2.0f;
    w->k2478 = 8.0f;
    w->c_rate = 0x400;
    w->c_wob0 = 0.5f;
    w->c_wob1 = 1.0f;
    w->c_size0 = 4.0f;
    w->c_size1 = 4.0f;
    w->c_col[0] = 0x80;
    w->c_col[1] = 0x50;
    w->c_col[2] = 0x80;
    w->c_col[3] = 0x20;
    w->atlas[0] = 0x80;
    w->atlas[1] = 0x40;
    w->atlas[2] = 0;
    w->atlas[3] = 0;
    w->atlas[4] = 0x20;
    w->atlas[5] = 0x40;
    w->c2_size0 = 4.0f;
    w->c2_size1 = 4.0f;
    w->c2_col[0] = 0xFF;
    w->c2_col[1] = 0x40;
    w->c2_col[2] = 0x20;
    w->c2_col[3] = 0xFF;
    for (k = 0; k < 3; k++) {
        for (j = 0; j < 80; j++) {
            w->b_prog[k][j] = (j * -0x4000) / 80;
        }
    }
    w->b_flash = 0.0f;
    w->b_col[0] = 0x80;
    w->b_col[1] = 0x50;
    w->b_col[2] = 0x80;
    w->b_col[3] = 0x80;
    w->b_rate = 0x280;
    w->b_accel = 0;
    w->k33B8 = 0x152;
    w->b_spin = 0;
    w->b_rad = 20.0f;
    w->b_size0 = 15.0f;
    w->b_size1 = 4.0f;
    w->b_tw = 64.0f;
    w->b_th = 64.0f;
    w->b_atlas[0] = 0;
    w->b_atlas[1] = 0;
    w->b_atlas[2] = 0x40;
    w->b_atlas[3] = 0x40;
    for (k = 0; k < 3; k++) {
        for (j = 0; j < 80; j++) {
            w->d_prog[k][j] = (j * -0x4000) / 80;
        }
    }
    w->d_col[0] = 0xFF;
    w->d_col[1] = 0x40;
    w->d_col[2] = 0x20;
    w->d_col[3] = 0xFF;
    w->d_rate = 0x280;
    w->d_accel = 0;
    w->k37A8 = 0x152;
    w->d_spin = 0;
    w->d_rad = 32.0f;
    w->d_size0 = 15.0f;
    w->d_size1 = 4.0f;
    return ret;
}
