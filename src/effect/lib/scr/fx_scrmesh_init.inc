/*
 * Start state of the b032 family's screen-space effect: loads five textures (the result is 5 when one is
 * missing, else 0), sets the stage and the constants of the ribbon, the grid and the swarms (sizes, colours,
 * rates), the alpha ramp of the grid rows (flat for the first eight, then falling to zero), the progress tables of
 * the bands, the 128 + 128 trail points (point k of a group of n starts at -k * 0x4000 / n), the two rings of 25
 * points (radius 64 and 84, the second pair of tables 1.3 and 0.7 times larger) and the finale's timers.
 */
#ifndef FX_SCRMESH_K2454
#define FX_SCRMESH_K2454 35.0f
#define FX_SCRMESH_K2458 0.4f
#endif
static s32 fx_scrmesh_init(void* unused0, s32 unused1, FxScrMeshTop* w)
{
    u32 u;
    s32 i;
    s32 j;
    s32 ret;
    f32 ring_r;
    f32 zero;
    s32 angle;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->w3c = 0;
    w->tick = 0;
    w->stage = 0;
    w->k54 = 0x150;
    w->k58 = 0x800;
    w->k5c = 24.0f;
    w->k60 = 16.0f;
    w->ramp = 0;
    w->ramp_rate = 0x400;
    w->k70 = 3.0f;
    w->rscale = 3.0f;
    w->rscale = 2.0f;
    w->ca[0] = 0xFF;
    w->ca[1] = 0xFF;
    w->ca[2] = 0xB0;
    w->ca[3] = 0x60;
    w->cb[0] = 0xFF;
    w->cb[1] = 0xFF;
    w->cb[2] = 0x30;
    w->cb[3] = 0x60;
    w->phase = 0x800;
    w->amp = 1.05f;
    w->burst_base_size = 40.0f;
    w->ka8 = 1.0f;
    w->kac = 2.0f;
    w->burst_prog = 0;
    w->burst_full = 0;
    w->burst_fade = 0;
    w->burst_size = w->burst_base_size;
    w->cc0[0] = 0x80;
    w->cc0[1] = 0x80;
    w->cc0[2] = 0x70;
    w->cc0[3] = 0xFF;
    w->cc0[4] = 0xFF;
    w->cc0[5] = 0x40;
    w->cc0[7] = 0x60;
    w->cc0[6] = w->cc0[7];
    w->burst_rate = 0x1000;
    w->helix_spin = 0x200;
    w->hb4[0] = 0x80;
    w->hb4[1] = 0x80;
    w->hb4[2] = 0;
    w->hb4[3] = 0;
    w->hb4[4] = 0x20;
    w->hb4[5] = 0x20;
    w->kc8 = 1;
    w->head_prog = 0;
    w->head_rate = 0x300;
    w->fade = 0;
    w->fade_rate = 0x200;
    w->k220c = 0x400;
    w->k2210 = 18.0f;
    w->k2214 = 16.0f;
    w->grow = 0;
    w->grow_max = 0x4000;
    w->grow_rate = 0x400;
    w->grow_max2 = 0x8000;
    w->grow_rate2 = 0x2000;
    w->orbit64b_scale_den = w->grow_max2;
    w->k2230 = w->grow_max2;
    w->rgb[0] = 0x80;
    w->rgb[1] = 0x80;
    w->rgb[2] = 0x30;
    w->rgb[3] = 0x60;
    for (i = 0; i < 17; i++) {
        if (i < 8) {
            w->alpha[i] = w->rgb[3];
        } else {
            u8 a = w->rgb[3];

            w->alpha[i] = a - (s32)(a * (i - 8)) / 8;
        }
    }
    w->orbit64b_rate = 0x300;
    for (u = 0; u < 64; u++) {
        w->pb[u] = ((s32)(u * -0x4000)) / 64;
        w->lapb[u] = 0;
    }
    w->rate_b = 0x400;
    w->orbit64b_shell_radius = FX_SCRMESH_K2454;
    zero = 0.0f;
    w->orbit64b_width = FX_SCRMESH_K2458;
    w->orbit64b_col[0] = 0x80;
    w->orbit64b_col[1] = 0x80;
    w->orbit64b_col[2] = 0;
    w->orbit64b_col[3] = 0x60;
    for (i = 0; i < 2; i++) {
        ring_r = 64.0f + 20.0f * (f32)i;
        for (j = 0; j <= 24; j++) {
            angle = (j << 16) / 24;
            w->tb1[i][j].x = ring_r * math_sin(angle);
            w->tb1[i][j].y = zero;
            w->tb1[i][j].z = ring_r * math_sin(angle + 0x4000);
            if (i == 0) {
                w->tb2[i][j].x = 1.3f * (ring_r * math_sin(angle));
                w->tb2[i][j].y = 0.0f;
                w->tb2[i][j].z = 1.3f * (ring_r * math_sin(angle + 0x4000));
            } else {
                w->tb2[i][j].x = 0.7f * (ring_r * math_sin(angle));
                w->tb2[i][j].y = 0.0f;
                w->tb2[i][j].z = 0.7f * (ring_r * math_sin(angle + 0x4000));
            }
        }
    }
    w->pd[0] = 0;
    w->pd[1] = -0x800;
    w->pd[2] = -0x1000;
    w->pd[3] = -0x1800;
    w->pd[4] = -0x2000;
    w->pd[5] = -0x2800;
    w->pd[6] = -0x3000;
    w->pd[7] = -0x3800;
    w->rate_d = 0x280;
    w->flag = 0;
    w->cd[0] = 0xD0;
    w->cd[2] = 0xD0;
    w->cd[4] = 0x30;
    w->cd[6] = 0;
    w->cd[1] = 0xFF;
    w->cd[3] = 0xFF;
    w->cd[5] = 0xD0;
    w->cd[7] = 0xFF;
    w->k2b20 = 0xD58;
    w->k2b24 = 0xA65;
    w->k2b28 = 0;
    w->k2b2c = 0x400;
    w->ce[0] = 0xB0;
    w->ce[1] = 0x50;
    w->ce[2] = 0;
    w->ce[3] = 0x50;
    w->ce[4] = 0xFF;
    w->ce[5] = 0x40;
    w->ce[6] = 0x20;
    w->ce[7] = 0xFF;
    for (u = 0; u < 128; u++) {
        w->pa[u] = ((s32)(u * -0x4000)) / 128;
        w->lapa[u] = 0;
    }
    w->swarm128_flick = 1.0f;
    w->flag_a = 0;
    w->swarm128_col[0] = 0x80;
    w->swarm128_col[1] = 0x80;
    w->swarm128_col[2] = 0x80;
    w->swarm128_col[3] = 0x80;
    w->rate_a = 0x487;
    w->step_a = 0;
    w->k3460 = 0x152;
    w->swarm128_spin = 0;
    w->swarm128_radius_grow = 8.0f;
    w->swarm128_size_base = 0.5f;
    w->swarm128_size_grow = 1.0f;
    w->swarm128_size_wobble = 1.0f;
    w->swarm128_tw = 128.0f;
    w->swarm128_th = 64.0f;
    w->swarm128_ncell = 2;
    w->h3488[0] = 0x60;
    w->h3488[4] = 0x20;
    w->h3488[8] = 0x20;
    w->h3488[12] = 0x20;
    w->h3488[1] = 0;
    w->h3488[5] = 0x20;
    w->h3488[9] = 0x20;
    w->h3488[13] = 0x20;
    w->h3488[2] = 0x40;
    w->h3488[6] = 0x20;
    w->h3488[10] = 0x20;
    w->h3488[14] = 0x20;
    w->h3488[3] = 0x60;
    w->h3488[7] = 0x20;
    w->h3488[11] = 0x20;
    w->h3488[15] = 0x20;
    for (u = 0; u < 128; u++) {
        w->pc[u] = ((s32)(u * -0x4000)) / 128;
        w->lapc[u] = 0;
    }
    w->swarm128b_flick = 1.0f;
    w->flag_c = 0;
    w->swarm128b_col[0] = 0x80;
    w->swarm128b_col[1] = 0x80;
    w->swarm128b_col[2] = 0x80;
    w->swarm128b_col[3] = 0x80;
    w->rate_c = 0x487;
    w->step_c = 0;
    w->k3db8 = 0x152;
    w->swarm128b_spin = 0;
    w->swarm128b_radius_base = 4.0f;
    w->swarm128b_radius_grow = 8.0f;
    w->swarm128b_flag_scale = 4.0f;
    w->swarm128b_size_base = 1.0f;
    w->swarm128b_size_grow = 1.0f;
    w->swarm128b_size_wobble = 1.0f;
    w->swarm128b_ncell = 2;
    w->swarm128b_tw = 128.0f;
    w->swarm128b_th = 64.0f;
    w->h3de8[0] = 0x40;
    w->h3de8[4] = 0;
    w->h3de8[8] = 0x20;
    w->h3de8[12] = 0x20;
    w->h3de8[1] = 0x60;
    w->h3de8[5] = 0;
    w->h3de8[9] = 0x20;
    w->h3de8[13] = 0x20;
    w->h3de8[2] = 0x40;
    w->h3de8[6] = 0;
    w->h3de8[10] = 0x20;
    w->h3de8[14] = 0x20;
    w->h3de8[3] = 0;
    w->h3de8[7] = 0x20;
    w->h3de8[11] = 0x20;
    w->h3de8[15] = 0x20;
    w->k3e08 = 0;
    w->k3e0c = 0;
    w->k3e10 = 3;
    w->k3e14 = 4;
    w->c3e18[0] = 0xFF;
    w->c3e18[1] = 0x20;
    w->c3e18[2] = 0;
    return ret;
}
