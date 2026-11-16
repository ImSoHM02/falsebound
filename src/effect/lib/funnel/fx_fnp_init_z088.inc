/*
 * Start state of z088's path funnel (fn_24_1D30; z068's fx_fnp_init_p1 at this work area's offsets and with its own
 * values): three textures, the source point and direction, the path walker (rate 0x200), the band, the two shells,
 * the rings and a light (slot 3, blue).
 */
static s32 fx_fnp_init_z088(FxOrb64Ctl* ctl, s32 cmd, FxFnPWork_z088* w)
{
    FxWaveCtl* wc = (FxWaveCtl*)ctl;
    s32 ret;
    s32 i;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x31);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 2);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    wc->scale.x = 1.0f;
    wc->scale.y = 1.0f;
    wc->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->k4c = -1;
    w->src = ctl->src;
    w->dir = ctl->dir;
    w->cnt = 0;
    w->cnt2 = 0;
    w->t = 0;
    w->moving = 0;
    w->rate = 0x200;
    w->seg = 0;
    w->pass = 0;
    w->pass_count = 3;
    w->outer_scale = 1.5f;
    w->sweep_end = 0;
    w->sweep_end_rate = 0x800;
    w->sweep_start = 0;
    w->sweep_start_rate = 0x800;
    w->fnline_flicker_scale = 1.10000002f;
    w->ring_grow0 = 0;
    w->f104 = 5.0f;
    w->f108 = 10.0f;
    w->ring_grow1 = 0;
    w->f10C = 10.0f;
    w->f110 = 20.0f;
    w->ring_grow_rate = 0x300;
    w->ring_fade = 0x4000;
    w->ring_fade_rate = 0x400;
    w->centre_color[0] = 0xA0;
    w->centre_color[1] = 0xC0;
    w->centre_color[2] = 0xFF;
    w->centre_color[3] = 0xFF;
    w->centre_color[4] = 0x0;
    w->centre_color[5] = 0x20;
    w->centre_color[6] = 0xFF;
    w->centre_color[7] = 0x80;
    w->funnelrings2r3_phase = 0x80;
    w->f128 = 128.0f;
    w->f12C = 4.0f;
    w->funnelmeshr2_radius = w->f12C;
    w->h134[0] = 1;
    w->h134[1] = 0x10;
    w->h134[2] = 0x80;
    w->h134[3] = 0x80;
    w->h134[4] = (((s16) w->h134[2] / 8) * 2);
    w->h134[5] = (((s16) w->h134[3] / 8) * 2);
    w->top_color[0] = 0x30;
    w->top_color[1] = 0x30;
    w->top_color[2] = 0x80;
    w->top_color[3] = 0x80;
    w->top_color[4] = 0x30;
    w->top_color[5] = 0x30;
    w->top_color[6] = 0x80;
    w->top_color[7] = 0x80;
    w->f148 = 2.0f;
    w->fnline_width = w->f148;
    w->fnline_edge_scale = 3.0f;
    w->h154[0] = 1;
    w->h154[1] = 0x10;
    w->h154[2] = 0x80;
    w->h154[3] = 0x80;
    w->h154[4] = 0;
    w->h154[5] = 0;
    w->fnline_core_color[0] = 0x50;
    w->fnline_core_color[1] = 0x50;
    w->fnline_core_color[2] = 0x60;
    w->fnline_core_color[3] = 0x80;
    w->fnline_core_color[4] = 0x0;
    w->fnline_core_color[5] = 0x0;
    w->fnline_core_color[6] = 0xFF;
    w->fnline_core_color[7] = 0x80;
    w->f184 = 40.0f;
    w->f188 = 1.0f;
    w->f18C = 2.0f;
    for (i = 0; i < 2; i++) {
        w->helix_fade[i] = 0x4000;
        w->helix_grow[i] = 0;
        if (i == 0) {
            w->f190[i] = w->f184;
            w->width_a[i] = w->f188;
            w->width_b[i] = w->f18C;
        } else {
            w->f190[i] = w->f184 * w->outer_scale;
            w->width_a[i] = w->f188 * w->outer_scale;
            w->width_b[i] = w->f18C * w->outer_scale;
        }
        w->cc[0][i] = 0x70;
        w->cc[1][i] = 0x70;
        w->cc[2][i] = 0x80;
        w->cc[3][i] = 0;
        w->cc[4][i] = 0x40;
        w->cc[5][i] = 0xFF;
    }
    w->b1B5 = 0x80;
    w->amax = w->b1B5;
    w->helix_grow_rate = 0x1000;
    w->helix_fade_rate = 0x400;
    w->seed = 0x200;
    w->h1B6[0] = 0x80;
    w->h1B6[1] = 0x80;
    w->h1B6[2] = 0;
    w->h1B6[3] = 0;
    w->h1B6[4] = 0x20;
    w->h1B6[5] = 0x20;
    w->lattice_prog[0] = 0;
    w->inner_r[0][0] = 0x40;
    w->inner_r[1][0] = 0x60;
    w->inner_r[2][0] = 0x80;
    w->inner_r[3][0] = 0x0;
    w->inner_r[4][0] = 0x10;
    w->inner_r[5][0] = 0xFF;
    w->inner_r[6][0] = 0x80;
    w->lattice_prog[1] = 0;
    w->inner_r[0][1] = 0x40;
    w->inner_r[1][1] = 0x60;
    w->inner_r[2][1] = 0x80;
    w->inner_r[3][1] = 0x0;
    w->inner_r[4][1] = 0x10;
    w->inner_r[5][1] = 0xFF;
    w->inner_r[6][1] = 0x80;
    w->lattice_prog[2] = 0;
    w->inner_r[0][2] = 0x40;
    w->inner_r[1][2] = 0x60;
    w->inner_r[2][2] = 0x80;
    w->inner_r[3][2] = 0x0;
    w->inner_r[4][2] = 0x10;
    w->inner_r[5][2] = 0xFF;
    w->inner_r[6][2] = 0x80;
    w->lattice_prog[3] = 0;
    w->inner_r[0][3] = 0x40;
    w->inner_r[1][3] = 0x60;
    w->inner_r[2][3] = 0x80;
    w->inner_r[3][3] = 0x0;
    w->inner_r[4][3] = 0x10;
    w->inner_r[5][3] = 0xFF;
    w->inner_r[6][3] = 0x80;
    w->lattice_prog[4] = 0;
    w->inner_r[0][4] = 0x40;
    w->inner_r[1][4] = 0x60;
    w->inner_r[2][4] = 0x80;
    w->inner_r[3][4] = 0x0;
    w->inner_r[4][4] = 0x10;
    w->inner_r[5][4] = 0xFF;
    w->inner_r[6][4] = 0x80;
    w->funnellatticer4_radius = 64.0f;
    w->funnellatticer4_width = 10.0f;
    w->funnellatticer4_phase = 0x555;
    w->lattice_rate = 0x300;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lcol[0] = 0;
    w->lcol[1] = 0x40;
    w->lcol[2] = 0xFF;
    return ret;
}
