/*
 * Start state of the vgrid family (template; the module's wrapper defines VG_INIT, VG_WORK and the VG_I_* constants,
 * and VG_SPARKS for b107's sparks). Loads the five textures (5 when one is missing), sets the shot count, staggers the
 * trail sprites' progress over one cycle (1/32 and 1/64 apart), the grid rows over 1/24 and the grid points 1/16 behind
 * their row, and sets the rates, sizes and colours.
 */
static s32 VG_INIT(FxWaveCtl* ctl, s32 cmd, VG_WORK* w)
{
    s32 ret;
    int i;
    int j;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, VG_I_TEX1);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, VG_I_TEX3);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->w11c = 0;
    w->frame = 0;
    w->stage = 0;
    w->count = VG_I_COUNT;
    for (i = 0; i < w->count; i++) {
        w->hit[i] = 0;
        w->go[i] = 0;
    }
    w->rate_fly = VG_I_RATE_FLY;
    w->rate_hit = 0x800;
    w->arc_r = 24.0f;
    w->arc_h = VG_I_ARC_H;
    for (i = 0; i < w->count; i++) {
        for (j = 0; j < 32; j++) {
            w->prog1[i][j] = (j * -0x4000) / 32;
        }
    }
    w->rate1 = 0x479;
    w->spin1 = 0x118;
    w->u0 = 1.0f;
    w->u1 = 3.0f;
    w->u2 = VG_I_U2;
    w->u3 = VG_I_U3;
    w->u4 = VG_I_U4;
    w->col1[0] = 0x80;
    w->col1[1] = VG_I_COL1;
    w->col1[2] = 0x30;
    w->col1[3] = VG_I_COL3;
    for (i = 0; i < w->count; i++) {
        for (j = 0; j < 64; j++) {
            w->prog2[i][j] = (j * -0x4000) / 64;
        }
    }
    w->rate2 = VG_I_RATE2;
    w->spin2 = 0x20;
    w->v0 = 2.0f;
    w->v1 = 3.0f;
    w->v2 = 6.0f;
    w->v3 = VG_I_V3;
    w->v4 = 2.0f;
    w->col2[0] = 0x80;
    w->col2[1] = VG_I_COL1;
    w->col2[2] = 0x30;
    w->col2[3] = VG_I_COL3;
    for (i = 0; i < 24; i++) {
        w->row_prog[i] = ((s32)(i * -0x4000)) / 24;
        for (j = 0; j < 16; j++) {
            w->prog_a[i][j] = 0;
            w->prog_b[i][j] = w->row_prog[i] - ((s32)(j << 14)) / 16;
        }
    }
    w->row_rate = VG_I_ROW_RATE;
    w->g_rate = VG_I_G_RATE;
    w->row_k = VG_I_ROW_K;
    w->row_m = VG_I_ROW_K;
    w->row_y = VG_I_ROW_Y;
    w->row_dy = 4.0f;
    w->row_col[0] = 0x80;
    w->row_col[1] = VG_I_COL1;
    w->row_col[2] = 0x30;
    w->row_col[3] = VG_I_ROW_A;
    w->g_r = 12.0f;
    w->g_y = 4.0f;
    w->g_col[0] = 0x80;
    w->g_col[1] = VG_I_COL1;
    w->g_col[2] = 0x30;
    w->g_col[3] = VG_I_COL3;
#ifdef VG_SPARKS
    for (i = 0; i < 128; i++) {
        w->sp_prog[i] = (i * -0x4000) / 128;
        w->sp_lap[i] = 0;
    }
    w->sp_mode = 0;
    w->sp_frame = 0;
    w->sp_col[0] = 0x80;
    w->sp_col[1] = 0x80;
    w->sp_col[2] = 0x80;
    w->sp_col[3] = 0x10;
    w->sp_rate = 0x280;
    w->sp_acc = 0x50;
    w->sp_1ac4 = 0x152;
    w->sp_spin = 0;
    w->sp_r = 12.0f;
    w->sp_s0 = 8.0f;
    w->sp_s1 = 3.0f;
#endif
    w->light_ph = 0;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lcol[0] = 0xFF;
    w->lcol[1] = 0x20;
    w->lcol[2] = 0;
    return ret;
}
