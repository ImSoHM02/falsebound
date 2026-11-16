/*
 * Start state of b125's second part (fn_127_3DF0): loads five textures (the result is 5 when one is missing, else 0),
 * gives the 100 sparks their start progress (-i * 0x4000 / 100) and clears their flags, sets the sparks' rates,
 * radii, sizes and colour, the shell (spin 0x600, radii 20, growth to 0x4000 at 0x800 a frame, white-pink colour and
 * its alpha ramp), the sphere (radius 80) and its rays, the two rings of 25 points of the model shells (radius 64 and
 * 84; the outer copies 1.3 and 0.7 times as large) and the eight model shells' start progress (-k * 0x800).
 */
static s32 fx_ch125_init(FxWaveCtl* ctl, s32 unused, FxCh125Work* w)
{
    s32 ret;
    int i;
    s32 k;
    s32 j;
    s32 ang;
    f32 ring_r;
    u8 shell_a;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->k48 = 0;
    w->frame = 0;
    w->stage = 0;
    w->k64 = 0x150;
    w->k68 = 0x800;
    w->k6c = 24.0f;
    w->k70 = 16.0f;
    w->k74 = 0;
    w->k78 = 0;
    for (i = 0; i < 100; i++) {
        w->sprog[i] = (i * -0x4000) / 100;
        w->sflag[i] = 0;
    }
    w->k2b24 = 1.0f;
    w->k2b28 = 0;
    w->scol[0] = 0x80;
    w->scol[1] = 0x60;
    w->scol[2] = 0x50;
    w->scol[3] = 0x10;
    w->boost = 0;
    w->boost_rate = 0x200;
    w->srate = 0x400;
    w->k2b30 = 0;
    w->place_spin = 0;
    w->draw_spin = 0x60;
    w->srad0 = 1.0f;
    w->srad1 = 16.0f;
    w->srad3 = 1.0f;
    w->ssize0 = 2.0f;
    w->ssize1 = 8.0f;
    w->ssize2 = 4.0f;
    w->k2b60 = 1;
    w->k7c = 1;
    w->kb0 = 0x4000;
    w->kb4 = 0x100;
    w->fade = 0x4000;
    w->fade_rate = 0x400;
    w->shell_lv = 0x4000;
    w->kc4 = 0;
    w->spin = 0x600;
    w->mb_r0 = 20.0f;
    w->mb_r1 = 20.0f;
    w->grow = 0;
    w->grow_max = 0x4000;
    w->grow_rate = 0x800;
    w->k21dc = 0x8000;
    w->k21e8 = 0x2000;
    w->k21e0 = w->k21dc;
    w->k21ec = w->k21dc;
    w->shell_col[0] = 0xFF;
    w->shell_col[1] = 0x80;
    w->shell_col[2] = 0x80;
    w->shell_col[3] = 0x80;
    for (k = 0; k < 17; k++) {
        if (k < 8) {
            w->ramp[k] = w->shell_col[3];
        } else {
            shell_a = w->shell_col[3];
            w->ramp[k] = shell_a - (shell_a * (k - 8)) / 8;
        }
    }
    w->k2ba0 = 80.0f;
    w->size_a = 2.0f;
    w->size_b = 8.0f;
    w->sphere_prog = 0;
    w->sphere_done = 0;
    w->left = 0;
    w->radius = w->k2ba0;
    w->ray_col[0] = 0x80;
    w->ray_col[1] = 0x60;
    w->ray_col[2] = 0x40;
    w->c2bbf[0] = 0x60;
    w->c2bbf[1] = 0x40;
    w->c2bbf[2] = 0x20;
    w->sph_amax = 0x80;
    w->sph_alpha = w->sph_amax;
    w->sphere_rate = 0x800;
    w->seed = 0x285;
    w->h2bb0[0] = 0x80;
    w->h2bb0[1] = 0x80;
    w->h2bb0[2] = 0;
    w->h2bb0[3] = 0;
    w->h2bb0[4] = 0x20;
    w->h2bb0[5] = 0x20;
    for (i = 0; i < 2; i++) {
        ring_r = 64.0f + 20.0f * (f32)i;
        for (j = 0; j <= 24; j++) {
            ang = (j << 16) / 24;
            w->inner[i][j].x = ring_r * math_sin(ang);
            w->inner[i][j].y = 0.0f;
            w->inner[i][j].z = ring_r * math_sin(ang + 0x4000);
            if (i == 0) {
                w->outer[i][j].x = 1.3f * (ring_r * math_sin(ang));
                w->outer[i][j].y = 0.0f;
                w->outer[i][j].z = 1.3f * (ring_r * math_sin(ang + 0x4000));
            } else {
                w->outer[i][j].x = 0.7f * (ring_r * math_sin(ang));
                w->outer[i][j].y = 0.0f;
                w->outer[i][j].z = 0.7f * (ring_r * math_sin(ang + 0x4000));
            }
        }
    }
    w->mprog[0] = 0;
    w->mprog[1] = -0x800;
    w->mprog[2] = -0x1000;
    w->mprog[3] = -0x1800;
    w->mprog[4] = -0x2000;
    w->mprog[5] = -0x2800;
    w->mprog[6] = -0x3000;
    w->mprog[7] = -0x3800;
    w->mrate = 0x280;
    w->tex_mode = 0;
    w->mcol[0] = 0xD0;
    w->mcol[2] = 0x80;
    w->mcol[4] = 0x80;
    w->mcol[6] = 0;
    w->mcol[1] = 0xFF;
    w->mcol[3] = 0xD0;
    w->mcol[5] = 0xD0;
    w->mcol[7] = 0xFF;
    w->k32b0 = 0;
    w->k32b4 = 0;
    w->k32b8 = 3;
    w->k32bc = 4;
    w->c32c0[0] = 0xFF;
    w->c32c0[1] = 0x20;
    w->c32c0[2] = 0;
    return ret;
}
