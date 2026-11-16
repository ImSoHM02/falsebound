/*
 * Start state of the multi-target motes burst (z270, z299): loads five effect textures (the result is 5 when one is
 * missing, else 0) and sets the band, the 8 rings of the shell (alpha ramp), the 40 streams and 48 motes (progress of
 * element i is -i * 0x4000 / n, so they follow each other), the texture cells of the sprites, colours and rates.
 */
static s32 fx_mz_init(FxOrb64Ctl* ctl, s32 cmd, FxMzWork* w)
{
    s32 ret;
    u32 i;
    u32 j;
    s32 k;
    u8 shell_a;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->w38 = 0;
    w->frame = 0;
    w->stage = 0;
    w->nCC = 0x150;
    w->nD0 = 0x800;
    w->fD4 = 24.0f;
    w->fD8 = 16.0f;
    w->beam_prog = 0;
    w->beam_rate = 0x200;
    w->band2b_radius = 2.0f;
    w->band2b_outer_scale = 2.0f;
    w->band2b_outer_scale = 2.0f;
    w->centre_color[0] = 0x80;
    w->centre_color[1] = 0x60;
    w->centre_color[2] = 0xFF;
    w->centre_color[3] = 0x80;
    w->rim_color[0] = 0x60;
    w->rim_color[1] = 0;
    w->rim_color[2] = 0xFF;
    w->rim_color[3] = 0x40;
    w->band2b_phase = 0xAAA;
    w->band2b_amp = 1.05f;
    w->mode = 0;
    w->band_prog = 0x500;
    w->band_rate = 0x200;
    w->shell_fade = 0;
    w->shell_fade_rate = 0x200;
    w->shell_wobble = 0;
    w->shell_wobble_max = 0x6000;
    w->shell_wobble_rate = 0x180;
    w->shell_r = 30.0f;
    w->shell_tex_r = 30.0f;
    w->shell_grow = 0x4000;
    w->shell_grow_max = 0x4000;
    w->shell_grow_rate = 0x400;
    w->shell_col[0] = 0xA0;
    w->shell_col[1] = 0x80;
    w->shell_col[2] = 0xFF;
    w->shell_col[3] = 0xFF;
    for (k = 0; k < 9; k++) {
        if (k < 0) {
            w->ramp[k] = w->shell_col[3];
        } else {
            shell_a = w->shell_col[3];
            w->ramp[k] = shell_a - (shell_a * k) / 8;
        }
    }
    w->stream_step = 0x300;
    for (i = 0; i < 40; i++) {
        w->prog40[i] = ((s32)(i * -16384)) / 40;
        w->laps40[i] = 0;
    }
    w->stream_rate = 0x480;
    w->shell_radius = 60.0f;
    w->orbit64_width = 0.5f;
    w->orbit64_col[0] = 0x80;
    w->orbit64_col[1] = 0x80;
    w->orbit64_col[2] = 0x80;
    w->orbit64_col[3] = 0x60;
    for (j = 0; j < 48; j++) {
        w->motes128e_prog48[j] = ((s32)(j * -16384)) / 48;
        w->l48[j] = 0;
    }
    w->w241c = 1;
    w->motes128e_flicker = 0.0f;
    w->swarm_flag = 0;
    w->swarm128f_col = 0x60;
    w->b2759 = 0x20;
    w->b275a = 0x80;
    w->light_max = 0x20;
    w->light = 0x20;
    w->light_rate = 1;
    w->swarm_rate = 0x100;
    w->swarm_step = 0;
    w->n2730 = 0x152;
    w->swarm128f_spin = 0;
    w->motes128e_radius = 32.0f;
    w->motes128e_size_base = 8.0f;
    w->motes128e_size_swing = 12.0f;
    w->motes128e_size_wobble = 4.0f;
    w->motes128e_size_wobble2 = 1.0f;
    w->band_bob = 4.0f;
    w->wobble_phase = 0;
    w->wobble_rate = 0x680;
    w->swarm128f_tw = 64.0f;
    w->swarm128f_th = 64.0f;
    w->swarm128f_ncell = 1;
    w->cx[0] = 0;
    w->cx[4] = 0;
    w->cw[0] = 0x40;
    w->cw[4] = 0x40;
    w->cx[1] = 0x20;
    w->cx[5] = 0x20;
    w->cw[1] = 0x20;
    w->cw[5] = 0x20;
    w->cx[2] = 0x40;
    w->cx[6] = 0x20;
    w->cw[2] = 0x20;
    w->cw[6] = 0x20;
    w->cx[3] = 0x60;
    w->cx[7] = 0x20;
    w->cw[3] = 0x20;
    w->cw[7] = 0x20;
    w->n278c = 0;
    w->n2790 = 0;
    w->n2794 = 3;
    w->n2798 = 4;
    w->b279c[0] = 0xFF;
    w->b279c[1] = 0x20;
    w->b279c[2] = 0;
    return ret;
}
