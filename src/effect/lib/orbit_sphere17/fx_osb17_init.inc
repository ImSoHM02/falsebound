/*
 * Start state of z269's orbit-and-sphere burst (fn_43_FF0; fx_osb_init with other counts): six textures, 32 orbiting
 * streams spread over a lap of rate2 * 16 + 0x4000, the 17 x 17 sphere (texture 128 x 128 in 8 x 8 cells), 64 streams
 * of the second kind, the band ring, ten cylinders, 96 spark pairs and a point light (slot 3).
 */
static s32 fx_osb17_init(FxOrb64Ctl* ctl, s32 cmd, FxOsb17Work* w)
{
    s32 ret;
    u32 slot;
    int i;
    s32 lim;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x31);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x2B);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL &&
        w->tex[5] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->w48 = 0;
    w->frame = 0;
    w->stage = 0;
    w->w60 = 0x150;
    w->w64 = 0x800;
    w->f68 = 24.0f;
    w->f6c = 16.0f;
    w->fade = 0x4000;
    w->fade_rate = 0x300;
    w->rate2 = 0x400;
    lim = w->rate2 * 16 + 0x4000;
    for (slot = 0; slot < 32; slot++) {
        w->prog32[slot] = (s32)(-lim * slot) / 32;
        w->laps32[slot] = 0;
    }
    w->rate1 = 0x300;
    w->ksc32 = 50.0f;
    w->ksz32 = 10.0f;
    w->kw32 = 0.8f;
    w->col32[0] = 0x40;
    w->col32[1] = 0;
    w->col32[2] = 0x40;
    w->amax32 = 0x80;
    w->blend32 = 0;
    w->sph_prog = 0;
    w->sph_rate = 0x400;
    w->w19c = 0x50;
    w->sph_kh = 40.0f;
    w->sph_kr = 40.0f;
    w->f1a8 = 0.0f;
    w->f1ac = 0.0f;
    w->sph_kf = 1.02f;
    w->sph_cr[0] = 0x80;
    w->sph_cg[0] = 0x80;
    w->sph_cb[0] = 0x80;
    w->sph_ca[0] = 0x40;
    w->sph_cr[1] = 0x80;
    w->sph_cg[1] = 0x80;
    w->sph_cb[1] = 0x80;
    w->sph_ca[1] = 0x40;
    w->sph_blend = 1;
    w->sph_tw = 0x80;
    w->sph_th = 0x80;
    w->sph_u0 = 0;
    w->sph_v0 = 0;
    w->sph_nu = 8;
    w->sph_nv = 8;
    w->rate64b = 0x400;
    for (slot = 0; slot < 64; slot++) {
        w->prog64[slot] = (s32)(slot * -0x4000) / 64;
        w->laps64[slot] = 0;
    }
    w->rate64 = 0x480;
    w->ksc64 = 80.0f;
    w->width64 = 1.5f;
    w->col64[0] = 0x80;
    w->col64[1] = 0x80;
    w->col64[2] = 0x80;
    w->amax64 = 0x60;
    w->band_prog = 0;
    w->band_rate = 0x400;
    w->band_radius = 16.0f;
    w->band_outer_scale = 16.0f;
    w->band_outer_scale = 2.0f;
    w->sc_a[0] = 0xB0;
    w->sc_a[1] = 0xB0;
    w->sc_a[2] = 0xFF;
    w->sc_a[3] = 0x80;
    w->sc_b[0] = 0;
    w->sc_b[1] = 0x40;
    w->sc_b[2] = 0xFF;
    w->sc_b[3] = 0x80;
    w->band_phase = 0x800;
    w->band_amp = 1.05f;
    for (i = 0; i < 10; i++) {
        w->prog10[i] = (i * -0x4000) / 10;
    }
    w->rate10 = 0x300;
    w->cyl_spin = 0x600;
    w->cyl_r = 64.0f;
    w->cyl_h = 32.0f;
    w->cyl_col[0] = 0x20;
    w->cyl_col[1] = 0x60;
    w->cyl_col[2] = 0x80;
    w->cyl_amax = 0x40;
    for (slot = 0; slot < 96; slot++) {
        w->prog96[slot] = (s32)(slot * -0x4000) / 96;
    }
    w->rate96 = 0x300;
    w->spin96 = 0x200;
    w->radius_base = 1.0f;
    w->radius_swing = 64.0f;
    w->k5dc = 4.0f;
    w->size_base = 10.0f;
    w->size_swing = 8.0f;
    w->k5e8 = 0.0f;
    w->c1[0] = 0x70;
    w->c1[1] = 0x80;
    w->c1[2] = 0xFF;
    w->c1[3] = 0x40;
    w->c2[0] = 0x70;
    w->c2[1] = 0x80;
    w->c2[2] = 0xFF;
    w->c2[3] = 0x80;
    w->light_mode = 0;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lcol[0] = 0;
    w->lcol[1] = 0x20;
    w->lcol[2] = 0xFF;
    return ret;
}
