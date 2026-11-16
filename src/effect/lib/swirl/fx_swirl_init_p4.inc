/* b117's variant of fx_swirl_init_p3 (FxSwirl4Work: one more float at 0x48; other start values). */
/*
 * Start state of the swirl effect (b037 and its family): loads the three textures (the result is 5 when one is
 * missing, else 0), resets the scale of the controller and fills the work area with the start values of its four
 * parts: the cylinders (colours, texture steps, radius, wobble), the 32 rings B, the 16 rings C and the 48 rings A
 * (their progress spread over one lap, the rates, the sizes and the colours) and the light.
 */
static s32 fx_swirl_init_p4(FxWaveCtl* ctl, s32 unused, FxSwirl4Work* w)
{
    u32 ring;
    u32 point;
    s32 ret;

    w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x31);
    w->tex1 = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0x2C);
    if (w->tex0 != NULL && w->tex1 != NULL && w->tex != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->autop = -1;
    w->zmin = 30.0f;
    w->k2c = 2.5f;
    w->fade = 0;
    w->zoff = 10.0f;
    w->phase = 0;
    w->rate_cyl = 0x752;
    w->kx = 4.0f;
    w->k48 = 3.5f;
    w->cr = w->k48;
    w->wob = 0.8f;
    w->k54 = w->k48;
    w->scroll_rate = 0x1068;
    w->su = 1;
    w->sv = 0x10;
    w->tw = 0x80;
    w->th = 0x80;
    w->du = (w->tw / 12) * 2;
    w->dv = (w->th / 16) * 2;
    w->cA[0] = 0x60;
    w->cA[1] = 0x70;
    w->cA[2] = 0x80;
    w->cA[3] = 0x30;
    w->cB[0] = 0x60;
    w->cB[1] = 0x70;
    w->cB[2] = 0x80;
    w->cB[3] = 0x30;
    w->zoff2 = 15.0f;
    for (ring = 0; ring < 32; ring++) {
        w->progB[ring] = ((s32)(ring * -0x4000)) / 32;
    }
    w->rate_b = w->rate_cyl;
    w->kb[1] = 3.0f;
    w->kb[0] = 1.5f;
    w->kb[3] = 4.0f;
    w->kb[2] = 2.0f;
    w->tb[0] = 0x80;
    w->tb[1] = 0x20;
    w->tb[2] = 0x60;
    w->tb[3] = 0;
    w->tb[4] = 0x20;
    w->tb[5] = 0x20;
    w->colB[0] = 0x40;
    w->colB[1] = 0x60;
    w->colB[2] = 0x80;
    w->colB[3] = 0x18;
    for (ring = 0; ring < 16; ring++) {
        w->progC[ring] = ((s32)(ring * -0x4000)) / 16;
        w->doneC[ring] = 0;
    }
    w->rate_c = 0x300;
    w->kc[1] = 48.0f;
    w->kc[0] = 16.0f;
    w->kc[3] = 8.0f;
    w->kc[2] = 2.0f;
    w->kc[4] = 48.0f;
    w->kc[5] = 32.0f;
    w->tc[0] = 0x80;
    w->tc[1] = 0x20;
    w->tc[2] = 0x60;
    w->tc[3] = 0;
    w->tc[4] = 0x20;
    w->tc[5] = 0x20;
    w->colC[0] = 0x60;
    w->colC[1] = 0x70;
    w->colC[2] = 0x80;
    w->amaxC = 0x40;
    w->zoffA = 20.0f;
    for (point = 0; point < 48; point++) {
        w->progA[point] = ((s32)(point * -0x4000)) / 48;
    }
    w->rate_a = 0x400;
    w->ka[1] = 4.0f;
    w->ka[0] = 1.0f;
    w->ka[3] = 3.0f;
    w->ka[2] = 2.0f;
    w->f29c = 48.0f;
    w->f2a0 = 32.0f;
    w->ts[0] = 0x80;
    w->ts[1] = 0x20;
    w->ts[2] = 0x60;
    w->ts[3] = 0;
    w->ts[4] = 0x20;
    w->ts[5] = 0x20;
    w->colA[0] = 0x60;
    w->colA[1] = 0x70;
    w->colA[2] = 0x80;
    w->colA[3] = 0x10;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lr = 0;
    w->lg = 0x40;
    w->lb = 0xFF;
    return ret;
}
