/*
 * Start state of z151's surge (fn_33_59C; fx_surge_init_p1 with the longer head and 16 bursts): three textures, the
 * source point and the controller's direction, the path walker (rate 0x400, waiting), four pulses, 128 sparks, 16
 * bursts (ring and strip progress spread over a lap), the streak and a light in slot 3.
 */
static s32 fx_surge16_init(FxWaveCtl* ctl, s32 unused, FxSurge16Work* w)
{
    s32 ret;
    u32 slot;
    s32 i;
    u32 j;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 5);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->stage = 0;
    w->k10 = 0;
    w->frame = 0;
    w->src = ctl->src;
    w->dir = ctl->dir;
    w->seg_n = 0;
    w->seg_prog = 0;
    w->walk = 0;
    w->moving = 0;
    w->walk_rate = 0x400;
    w->seg = 0;
    w->pw0 = 1.2f;
    w->pw1 = 0.8f;
    w->pk = 5.0f;
    w->prate = 0x800;
    w->plap = 0x1800;
    w->pflag = 0;
    for (i = 0; i < 4; i++) {
        w->pprog[i] = (i * -(w->plap + 0x4000)) / 4;
    }
    for (slot = 0; slot < 128; slot++) {
        w->prog[slot] = ((s32)(slot * -0x4000)) / 128;
        w->kind[slot] = 0;
    }
    w->col1[0] = 0x60;
    w->col1[1] = 0x80;
    w->col1[2] = 0x60;
    w->amax1 = 0x10;
    w->rate = 0x300;
    w->rate_f = 0;
    w->k9B0 = 0x152;
    w->spin = 0;
    w->rad1 = 12.0f;
    w->size0 = 0.5f;
    w->size1 = 8.0f;
    w->wob1 = 3.0f;
    w->col2[0] = 0x60;
    w->col2[1] = 0x80;
    w->col2[2] = 0x60;
    w->amax2 = 8;
    w->k9CC = 0x100;
    w->k9D0 = 0x152;
    w->k9D4 = 0;
    w->rise2 = 15.0f;
    w->rad2 = 2.0f;
    w->size2 = 2.5f;
    w->wob2 = 0.2f;
    for (i = 0; i < 16; i++) {
        w->seed[i] = 0;
        for (slot = 0; slot < 16; slot++) {
            w->rprog[i][slot] = (s32)(i * -0x4000) / 16 + (s32)(slot * -0x1000) / 16;
        }
        for (j = 0; j < 96; j++) {
            w->gprog[i][j] = (s32)(i * -0x4000) / 16;
        }
    }
    w->rrate = 0x783;
    w->kDB0 = 0;
    w->rspin = 0;
    w->rrad = 20.0f;
    w->rrad2 = 10.0f;
    w->rwob = 2.0f;
    w->rsize = 12.0f;
    w->rcol[0] = 8;
    w->rcol[1] = 0x40;
    w->rcol[2] = 0x10;
    w->ramax = 0x80;
    w->rcol2[0] = 0x20;
    w->rcol2[1] = 0x40;
    w->rcol2[2] = 0x30;
    w->ramax2 = 0x80;
    w->grate = w->rrate;
    w->k1FD4 = 0;
    w->k1FD8 = 0;
    w->grad = 24.0f;
    w->gwob = 0.0f;
    w->gsize = 1.2f;
    w->glag = 0xD00;
    w->gcol[0] = 0x80;
    w->gcol[1] = 0xFF;
    w->gcol[2] = 0x80;
    w->gamax = 0xFF;
    w->width = 4.0f;
    w->k94 = 2.0f;
    w->glow_width = 3.0f;
    w->flicker_scale = 1.2f;
    w->streak_spin = 0x7387;
    w->streak_color[0] = 0;
    w->streak_color[1] = 0xFF;
    w->streak_color[2] = 0;
    w->streak_color[3] = 0xFF;
    w->light_state = 0;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lcol[0] = 0;
    w->lcol[1] = 0x80;
    w->lcol[2] = 0;
    return ret;
}
