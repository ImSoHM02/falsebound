/*
 * Start state of the duet effects (template; the module's thin wrapper defines DUET_INIT and the DUET_I_* constants):
 * loads five textures (the result is 5 when one is missing, else 0), sets the shot count, resets the shots' progress,
 * starts the 64 motes of every shot behind each other (-j * 0x4000 / 64), the two rings of every shot at 0 and -0x2000,
 * the 128 spark pairs (-i * 0x4000 / 128) and the 96 orbs (-i * 0x4000 / 96), and sets the constants of every part and
 * of the light.
 */
static s32 DUET_INIT(FxWaveCtl* ctl, s32 cmd, FxDuetWork* w)
{
    s32 ret;
    int i;
    int u;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 5);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x29);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x16);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->w14c = 0;
    w->frame = 0;
    w->stage = 0;
    w->count = DUET_I_COUNT;
    for (u = 0; u < w->count; u++) {
        w->hit[u] = 0;
    }
    w->rate_fly = DUET_I_RATE_FLY;
    w->rate_hit = 0x800;
    w->arc_h = DUET_I_ARC_H;
    w->arc_r = 24.0f;
    for (i = 0; i < w->count; i++) {
        for (u = 0; u < 64; u++) {
            w->prog_m[i][u] = ((s32)(u * -0x4000)) / 64;
            w->kind_m[i][u] = 0;
        }
    }
    w->col_m[0] = 0x80;
    w->col_m[1] = 0x70;
    w->col_m[2] = 0x60;
    w->col_m[3] = 8;
    w->rate_m = 0x280;
    w->acc_m = 0;
    w->m1424 = 0x152;
    w->spin_m = 0;
    w->ma_r = 8.0f;
    w->m_size = 0.5f;
    w->ma_s = 8.0f;
    w->ma_w = 2.0f;
    w->col_mb[0] = 0x80;
    w->col_mb[1] = 0x70;
    w->col_mb[2] = 0x60;
    w->col_mb[3] = 8;
    w->m1440 = 0x100;
    w->m1444 = 0x152;
    w->m1448 = 0;
    w->mb_rise = 15.0f;
    w->mb_r = 2.0f;
    w->mb_s = 2.5f;
    w->mb_w = 0.2f;
    for (i = 0; i < w->count; i++) {
        w->on[i] = 0;
    }
    w->strip_w = DUET_I_STRIP_W;
    w->len_k = DUET_I_LEN_K;
    w->glow_w = DUET_I_GLOW_W;
    w->grow_k = 1.5f;
    w->spin_s = 0x7387;
    w->col_s[0] = DUET_I_COL_S0;
    w->col_s[1] = DUET_I_COL_S1;
    w->col_s[2] = 0xFF;
    w->col_s[3] = 0xFF;
    w->col1460[0] = 0x80;
    w->col1460[1] = 0x80;
    w->col1460[2] = 0x80;
    w->col1460[3] = 0x80;
    w->size0 = DUET_I_SIZE0;
    w->size1 = DUET_I_SIZE1;
    w->grow = DUET_I_GROW;
    w->flicker = 1.15f;
    w->col_in[0] = 0x80;
    w->col_in[1] = 0x80;
    w->col_in[2] = 0x80;
    w->col_in[3] = 0xFF;
    w->col_mid[0] = DUET_I_COL_MID0;
    w->col_mid[1] = DUET_I_COL_MID1;
    w->col_mid[2] = 0x80;
    w->col_mid[3] = 0x80;
    w->col_out[0] = DUET_I_COL_OUT0;
    w->col_out[1] = 0;
    w->col_out[2] = 0x40;
    w->col_out[3] = 0;
    for (i = 0; i < w->count; i++) {
        w->prog_r[i][0] = 0;
        w->prog_r[i][1] = -0x2000;
    }
    w->rate_r = 0x279;
    w->r1534 = 0x118;
    w->r0 = 1.0f;
    w->r1 = 2.5f;
    w->r2 = 4.0f;
    w->r3 = 8.0f;
    w->r4 = 1.0f;
    w->col_r[0] = 0x80;
    w->col_r[1] = 0x80;
    w->col_r[2] = 0x80;
    w->col_r[3] = 0x20;
    for (u = 0; u < 128; u++) {
        w->prog_p[u] = ((s32)(u * -0x4000)) / 128;
        w->lap_p[u] = 0;
    }
    w->pairs128_flicker = 0.0f;
    w->col_p[0] = DUET_I_COL_P0;
    w->col_p[1] = DUET_I_COL_P1;
    w->col_p[2] = 0xFF;
    w->col_p[3] = 0xFF;
    w->rate_p = 0x413;
    w->acc_p = 0;
    w->p1e5c = 0x152;
    w->p1e60 = 0x200;
    w->pairs128_radius = 48.0f;
    w->pairs128_size_base = 0.5f;
    w->pairs128_size_swing = 1.5f;
    w->pairs128_size_wobble = 0.2f;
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
    w->col_o1[0] = DUET_I_COL_O10;
    w->col_o1[1] = DUET_I_COL_O11;
    w->col_o1[2] = 0xFF;
    w->col_o1[3] = 0x30;
    w->col_o2[0] = DUET_I_COL_O20;
    w->col_o2[1] = DUET_I_COL_O21;
    w->col_o2[2] = 0x20;
    w->col_o2[3] = 0x80;
    w->rate_o = 0x200;
    w->acc_o = 0;
    w->o2550 = 0x152;
    w->spin_o = 0;
    w->motes96_radius = 32.0f;
    w->motes96_size_base = 6.0f;
    w->motes96_size_swing = 20.0f;
    w->motes96_size_wobble = 2.0f;
    w->light_ph = 0;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lcol[0] = DUET_I_LCOL0;
    w->lcol[1] = DUET_I_LCOL1;
    w->lcol[2] = 0x80;
    return ret;
}
#undef DUET_INIT
#undef DUET_I_ARC_H
#undef DUET_I_COL_MID0
#undef DUET_I_COL_MID1
#undef DUET_I_COL_O10
#undef DUET_I_COL_O11
#undef DUET_I_COL_O20
#undef DUET_I_COL_O21
#undef DUET_I_COL_OUT0
#undef DUET_I_COL_P0
#undef DUET_I_COL_P1
#undef DUET_I_COL_S0
#undef DUET_I_COL_S1
#undef DUET_I_COUNT
#undef DUET_I_GLOW_W
#undef DUET_I_GROW
#undef DUET_I_LCOL0
#undef DUET_I_LCOL1
#undef DUET_I_LEN_K
#undef DUET_I_RATE_FLY
#undef DUET_I_SIZE0
#undef DUET_I_SIZE1
#undef DUET_I_STRIP_W
