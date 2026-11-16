/* Patched from fx_rite_init: same layout, other start values. */
/*
 * Start state of the rite effects (the magic circle of nine rings, the lattice, the two bands and the five
 * helices): loads three textures (the result is 5 when one is missing, else 0), resets the controller's scale
 * and fills the work area with the effect's constants: start progress and rates of every part, the radii and
 * widths at full size (the second band's are scaled by the effect size), the colours of every part and the
 * light.
 */
static s32 fx_rite_init_p3(FxWaveCtl* ctl, s32 unused, FxRiteWork* w)
{
    s32 ret;
    s32 i;

    w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x31);
    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 2);
    if (w->tex0 != NULL && w->tex != NULL && w->tex2 != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->autop = 0;
    w->size = 2.5f;
    w->fade = 0;
    w->prog_u = 0;
    w->rate_u = 0x800;
    w->rmax_u = 3.0f;
    w->radius_u = w->rmax_u;
    w->su = 1;
    w->sv = 0x10;
    w->tw = 0x80;
    w->th = 0x80;
    w->du = (w->tw / 16) * 2;
    w->dv = (w->th / 8) * 2;
    w->cu1[0] = 0x60;
    w->cu1[1] = 0x30;
    w->cu1[2] = 0x80;
    w->cu1[3] = 0x80;
    w->cu2[0] = 0x60;
    w->cu2[1] = 0x30;
    w->cu2[2] = 0x80;
    w->cu2[3] = 0x80;
    w->prog_l = 0;
    w->rate_l = w->rate_u;
    w->wlmax = 2.0f;
    w->wl = w->wlmax;
    w->kl = 6.0f;
    w->s6c[0] = 1;
    w->s6c[1] = 0x10;
    w->s6c[2] = 0x80;
    w->s6c[3] = 0x80;
    w->s6c[4] = 0;
    w->s6c[5] = 0;
    w->cl1[0] = 0x75;
    w->cl1[1] = 0x70;
    w->cl1[2] = 0x80;
    w->cl1[3] = 0x80;
    w->cl2[0] = 0x60;
    w->cl2[1] = 0x20;
    w->cl2[2] = 0x80;
    w->cl2[3] = 0x80;
    w->ra[0] = 0.0f;
    w->rb[0] = 0.0f;
    w->prog_b = 0;
    w->ra[1] = 0.0f;
    w->rb[1] = 0.0f;
    w->wc8 = 0;
    w->ra_max = 5.0f;
    w->rb_max = 16.0f;
    w->cb1[0] = 0xE0;
    w->cb1[1] = 0xD0;
    w->cb1[2] = 0xFF;
    w->cb1_max = 0xFF;
    w->cb1[3] = w->cb1_max;
    w->cb2[0] = 0x80;
    w->cb2[1] = 0x20;
    w->cb2[2] = 0xFF;
    w->cb2_max = 0x80;
    w->cb2[3] = w->cb2_max;
    w->ph = 0x800;
    w->amp = 1.05f;
    w->rate_b = 0x200;
    w->rad_v0 = 6.0f;
    w->dvmax0 = 1.0f;
    w->dvmax1 = 3.0f;
    w->dv0 = w->dvmax0;
    w->dv1 = w->dvmax1;
    w->prog_v[0] = 0;
    w->rad_v[0] = w->rad_v0;
    w->prog_v[1] = -0x1000;
    w->rad_v[1] = w->rad_v0;
    w->prog_v[2] = -0x2000;
    w->rad_v[2] = w->rad_v0;
    w->prog_v[3] = -0x3000;
    w->rad_v[3] = w->rad_v0;
    w->prog_v[4] = -0x4000;
    w->rad_v[4] = w->rad_v0;
    w->prog_v[5] = -0x5000;
    w->rad_v[5] = w->rad_v0;
    w->prog_v[6] = -0x6000;
    w->rad_v[6] = w->rad_v0;
    w->prog_v[7] = -0x7000;
    w->rad_v[7] = w->rad_v0;
    w->rate_v = 0x500;
    w->w13c = 0x500;
    w->cv1[0] = 0x75;
    w->cv1[1] = 0x70;
    w->cv1[2] = 0x80;
    w->cv1[4] = 0x80;
    w->cv1[3] = w->cv1[4];
    w->cv2[0] = 0x60;
    w->cv2[1] = 0x20;
    w->cv2[2] = 0x80;
    w->cv2[4] = 0x80;
    w->cv2[3] = w->cv1[4];
    w->ph_v = 0;
    w->w138 = 0;
    w->rmax_w = 40.0f;
    w->wamax_w = 1.0f;
    w->wbmax_w = 4.0f;
    for (i = 0; i < 2; i++) {
        w->prog_w[i] = 0;
        (&w->wave0_full)[i] = 0;
        if (i == 0) {
            w->rad_w[i] = w->rmax_w;
            w->wa_w[i] = w->wamax_w;
            w->wb_w[i] = w->wbmax_w;
        } else {
            w->rad_w[i] = w->rmax_w * w->size;
            w->wa_w[i] = w->wamax_w * w->size;
            w->wb_w[i] = w->wbmax_w * w->size;
        }
        w->cw[0][i] = 0x78;
        w->cw[1][i] = 0x70;
        w->cw[2][i] = 0x80;
        w->cw[3][i] = 0x80;
        w->cw[4][i] = 0x40;
        w->cw[5][i] = 0xFF;
    }
    w->amax_w_max = 0xFF;
    w->amax_w = w->amax_w_max;
    w->rate_w = 0x1000;
    w->spin_w = 0x200;
    w->s178[0] = 0x80;
    w->s178[1] = 0x80;
    w->s178[2] = 0;
    w->s178[3] = 0;
    w->s178[4] = 0x20;
    w->s178[5] = 0x20;
    w->prog_h[0] = 0;
    w->ch1[0] = 0x70;
    w->ch2[0] = 0x60;
    w->ch3[0] = 0x80;
    w->ch4[0] = 0x80;
    w->ch5[0] = 0x10;
    w->ch6[0] = 0xFF;
    w->amax_h[0] = 0x80;
    w->prog_h[1] = 0;
    w->ch1[1] = 0x70;
    w->ch2[1] = 0x60;
    w->ch3[1] = 0x80;
    w->ch4[1] = 0x80;
    w->ch5[1] = 0x10;
    w->ch6[1] = 0xFF;
    w->amax_h[1] = 0x80;
    w->prog_h[2] = 0;
    w->ch1[2] = 0x70;
    w->ch2[2] = 0x60;
    w->ch3[2] = 0x80;
    w->ch4[2] = 0x80;
    w->ch5[2] = 0x10;
    w->ch6[2] = 0xFF;
    w->amax_h[2] = 0x80;
    w->prog_h[3] = 0;
    w->ch1[3] = 0x70;
    w->ch2[3] = 0x60;
    w->ch3[3] = 0x80;
    w->ch4[3] = 0x80;
    w->ch5[3] = 0x10;
    w->ch6[3] = 0xFF;
    w->amax_h[3] = 0x80;
    w->prog_h[4] = 0;
    w->ch1[4] = 0x70;
    w->ch2[4] = 0x60;
    w->ch3[4] = 0x80;
    w->ch4[4] = 0x80;
    w->ch5[4] = 0x10;
    w->ch6[4] = 0xFF;
    w->amax_h[4] = 0x80;
    w->kh0 = 64.0f;
    w->kh1 = 3.0f;
    w->ph_h = 0x555;
    w->rate_h = 0x400;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lr = 0x80;
    w->lg = 0x40;
    w->lb = 0xFF;
    return ret;
}
