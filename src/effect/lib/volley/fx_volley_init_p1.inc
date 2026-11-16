/*
 * Start state of the volley in b123: fx_volley_init (b128) with 4 shots instead of 12 and blue and white colours
 * instead of green ones. Loads five textures (the result is 5 when one is missing, else 0), sets the shots that
 * start one after the other (shot i at -i * 0x1800 / 4) and fills the progress tables of the trails
 * (-j * 0x4000 / 32), the sparks (-i * 0x4000 / 128) and the orbs (-i * 0x4000 / 96). The rest are the effect's own
 * constants (rates, radii, sizes, colours, the spark texture cell and the light).
 */
static s32 fx_volley_init_p1(FxWaveCtl* ctl, s32 cmd, FxVolleyWork* w)
{
    s32 ret;
    int i;
    int j;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x29);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x16);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->w32c = 0;
    w->frame = 0;
    w->stage = 0;
    w->count = 4;
    for (i = 0; i < w->count; i++) {
        w->hit[i] = FX_DIV(i * -0x1800, w->count);
    }
    w->rate_fly = 0x150;
    w->rate_hit = 0x800;
    w->arc_r = 24.0f;
    w->arc_h = 16.0f;
    w->col37c[0] = 0x80;
    w->col37c[1] = 0x80;
    w->col37c[2] = 0x80;
    w->col37c[3] = 0x80;
    w->size0 = 2.0f;
    w->size1 = 10.0f;
    w->grow = 6.0f;
    w->flicker = 1.15f;
    w->col_in[0] = 0x80;
    w->col_in[1] = 0x80;
    w->col_in[2] = 0x80;
    w->col_in[3] = 0xFF;
    w->col_mid[0] = 0;
    w->col_mid[1] = 0x20;
    w->col_mid[2] = 0x80;
    w->col_mid[3] = 0x80;
    w->col_out[0] = 0;
    w->col_out[1] = 0;
    w->col_out[2] = 0x80;
    w->col_out[3] = 0;
    for (i = 0; i < w->count; i++) {
        for (j = 0; j < 32; j++) {
            w->prog_t[i][j] = (j * -0x4000) / 32;
        }
    }
    w->rate_t = 0x279;
    w->spin_t = 0x118;
    w->t0 = 1.0f;
    w->t1 = 2.5f;
    w->t2 = 4.0f;
    w->t3 = 8.0f;
    w->t4 = 1.0f;
    w->col_t[0] = 0x20;
    w->col_t[1] = 0x40;
    w->col_t[2] = 0x80;
    w->col_t[3] = 0x28;
    for (i = 0; i < 128; i++) {
        w->prog_m[i] = (i * -0x4000) / 128;
        w->lap_m[i] = 0;
    }
    w->f254c = 0.0f;
    w->col_m[0] = 0x80;
    w->col_m[1] = 0xD0;
    w->col_m[2] = 0xFF;
    w->col_m[3] = 0xFF;
    w->rate_m = 0x413;
    w->acc_m = 0;
    w->m2558 = 0x152;
    w->m255c = 0x200;
    w->radius_m = 48.0f;
    w->size_base_m = 0.5f;
    w->size_swing_m = 1.5f;
    w->size_wobble_m = 0.2f;
    w->tex_w = 128.0f;
    w->tex_h = 64.0f;
    w->cell[0] = 0x10;
    w->cell[1] = 0;
    w->cell[2] = 0x10;
    w->cell[3] = 0x10;
    for (i = 0; i < 96; i++) {
        w->prog_o[i] = (i * -0x4000) / 96;
        w->lap_o[i] = 0;
    }
    w->col_o1[0] = 0x40;
    w->col_o1[1] = 0x60;
    w->col_o1[2] = 0xFF;
    w->col_o1[3] = 0x30;
    w->col_o2[0] = 0x10;
    w->col_o2[1] = 0x20;
    w->col_o2[2] = 0x30;
    w->col_o2[3] = 0x80;
    w->rate_o = 0x200;
    w->acc_o = 0;
    w->o2c4c = 0x152;
    w->spin_o = 0;
    w->radius = 32.0f;
    w->size_base = 6.0f;
    w->size_swing = 20.0f;
    w->size_wobble = 2.0f;
    w->light_ph = 0;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lcol[0] = 0;
    w->lcol[1] = 0x20;
    w->lcol[2] = 0xFF;
    return ret;
}
