/*
 * Start state of the b019 family's clock effect (b019): loads five effect textures and the digit texture of bank 0
 * (the result is 5 when one is missing, else 0), resets the controller's scale and fills the work area: the clock
 * starts at 23:45:00, runs 20 seconds per frame towards 24:00:00 with all three hands jumping in twelve steps, shows
 * the plate with the minutes left and no second hand; the 128 streams, the 96 orbit points and the other parts follow
 * each other (part k of n starts at -k * 0x4000 / n) with the effect's own rates, sizes and colours.
 */
static s32 fx_b19_init(FxWaveCtl* ctl, s32 unused, FxB19Work* w)
{
    u32 u;
    s32 i;
    s32 ret;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x3D);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x3C);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[5] = (GameTexBuf*)asset_get_image(0, 0, 6);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL &&
        w->tex[5] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->k2c = -1;
    w->k38 = 0;
    w->size = 2.5f;
    w->k34 = 0;
    w->sec_hand = 0;
    w->plate = 1;
    w->step_h = 5;
    w->step_m = 5;
    w->step_s = 5;
    w->hour = 0x17;
    w->min = 0x2D;
    w->sec = 0;
    w->time = w->hour * 3600 + w->min * 60 + w->sec;
    w->time_rate = 0x14;
    w->hand[0] = 0;
    w->hand[1] = 0;
    w->hand[2] = 0;
    w->hand[3] = 0;
    w->alpha_prog = 0;
    w->alpha_rate = 0x200;
    w->spin = 0;
    w->kc4 = 0;
    w->count = 0;
    w->end_h = 0x18;
    w->end_m = 0;
    w->end_s = 0;
    w->end_time = w->end_h * 3600 + w->end_m * 60 + w->end_s;
    w->width[0] = 6.0f;
    w->len[0] = 6.0f;
    w->width[1] = 3.0f;
    w->len[1] = 16.0f;
    w->width[2] = 4.0f;
    w->len[2] = 10.0f;
    w->width[3] = 1.0f;
    w->len[3] = 18.0f;
    w->col[0] = 0x80;
    w->col[1] = 0x80;
    w->col[2] = 0x80;
    w->col[3] = 0x80;
    w->tex_w = 240.0f;
    w->tex_h = 552.0f;
    w->dig_u = 0;
    w->dig_v = 0x1F8;
    w->dig_w = 0x18;
    w->dig_h = 0x18;
    w->prog = 0;
    w->prog_rate = 0x200;
    w->k114 = 20.0f;
    w->amp2 = 3.0f;
    w->seed = 0;
    w->seed_rate = 0x1835;
    w->wave = 0;
    w->shake_angle = 0;
    w->fade_rate = 0x200;
    w->amp = 64.0f;
    w->spin2 = 0;
    w->spin2_rate = 0x1163;
    w->mode = 0;
    w->hx = 24.0f;
    w->hy = 24.0f;
    w->gcol[0] = 0x80;
    w->gcol[1] = 0x80;
    w->gcol[2] = 0x80;
    w->gcol[3] = 0x80;
    w->gcol2[0] = 0x80;
    w->gcol2[1] = 0x80;
    w->gcol2[2] = 0x80;
    w->gcol2[3] = w->gcol[3];
    w->kda8 = 0x300;
    for (u = 0; u < 96; u++) {
        w->oprog[u] = ((s32)(u * -0x4000)) / 96;
        w->olap[u] = 0;
    }
    w->orate = 0x480;
    w->kdac = 35.0f;
    w->kdb0 = 0.6f;
    w->ocol[0] = 0x80;
    w->ocol[1] = 0x80;
    w->ocol[2] = 0x30;
    w->ocol[3] = 0x60;
    w->rprog = 0;
    w->rprog2 = 0;
    w->rrate = 0x1000;
    w->rrad[0] = 6.0f;
    w->rrad[1] = 12.0f;
    w->rrad[2] = 2.0f;
    w->rcol_a[0] = 0xFF;
    w->rcol_a[1] = 0xEF;
    w->rcol_a[2] = 0xDF;
    w->rcol_a[3] = 0x80;
    w->rcol_b[0] = 0xFF;
    w->rcol_b[1] = 0xFF;
    w->rcol_b[2] = 0x40;
    w->rcol_b[3] = 0x80;
    w->kddc = 0x800;
    w->kde0 = 1.05f;
    w->ke50 = 0x350;
    w->ke44 = 0;
    w->ke48 = 0;
    w->ke4c = 0x480;
    w->ke54 = 16.0f;
    w->ke58 = 1.0f;
    w->hcol[0] = 0x80;
    w->hcol[1] = 0x80;
    w->hcol[2] = 0x30;
    w->hcol[3] = 0x60;
    w->hrad_max = 20.0f;
    w->helix64b_width_a = 0.5f;
    w->helix64b_width_b = 1.0f;
    w->hprog = 0;
    w->hdone = 0;
    w->hprog2 = 0;
    for (i = 0; i < 1; i++) {
        if (i == 0) {
            w->hrad[i] = w->hrad_max;
        } else {
            w->hrad[i] = w->hrad_max * w->size;
        }
    }
    w->hcol_a[0] = 0x80;
    w->hcol_a[1] = 0x80;
    w->hcol_a[2] = 0x70;
    w->hcol_a[3] = 0xFF;
    w->hcol_b[0] = 0xFF;
    w->hcol_b[1] = 0x40;
    w->hcol_b[3] = 0xFF;
    w->hcol_b[2] = w->hcol_b[3];
    w->hrate = 0x1000;
    w->helix64b_spin = 0x200;
    w->hcell[0] = 0x80;
    w->hcell[1] = 0x80;
    w->hcell[2] = 0;
    w->hcell[3] = 0;
    w->hcell[4] = 0x20;
    w->hcell[5] = 0x20;
    w->wprog = 0;
    w->wcol_a[0] = 0x80;
    w->wcol_a[1] = 0x80;
    w->wcol_a[2] = 0x60;
    w->wcol_a[3] = 0x80;
    w->wcol_b[0] = 0x80;
    w->wcol_b[1] = 0x30;
    w->wcol_b[2] = 0x80;
    w->halo33_radius = 80.0f;
    w->halo33_width = 8.0f;
    w->kea8 = 0x400;
    w->wrate = 0x200;
    for (u = 0; u < 128; u++) {
        w->sprog[u] = ((s32)(u * -0x4000)) / 128;
        w->slap[u] = 0;
    }
    w->swarm128_flick = 1.0f;
    w->stop = 0;
    w->scol[0] = 0x80;
    w->scol[1] = 0x80;
    w->scol[2] = 0x80;
    w->scol[3] = 0x80;
    w->srate = 0x487;
    w->sacc = 0;
    w->ka54 = 0x152;
    w->swarm128_spin = 0;
    w->swarm128_radius_base[0] = 4.0f;
    w->swarm128_radius_base[1] = 8.0f;
    w->swarm128_radius_base[2] = 4.0f;
    w->swarm128_size_base[0] = 1.0f;
    w->swarm128_size_base[1] = 1.0f;
    w->swarm128_size_base[2] = 1.0f;
    w->swarm128_ncell = 4;
    w->swarm128_tw = 128.0f;
    w->swarm128_th = 64.0f;
    w->cells[0][0] = 0x60;
    w->cells[1][0] = 0;
    w->cells[2][0] = 0x20;
    w->cells[3][0] = 0x20;
    w->cells[0][1] = 0x20;
    w->cells[1][1] = 0x20;
    w->cells[2][1] = 0x20;
    w->cells[3][1] = 0x20;
    w->cells[0][2] = 0;
    w->cells[1][2] = 0x20;
    w->cells[2][2] = 0x20;
    w->cells[3][2] = 0x20;
    w->cells[0][3] = 0;
    w->cells[1][3] = 0x20;
    w->cells[2][3] = 0x20;
    w->cells[3][3] = 0x20;
    w->keb4 = 0;
    w->keb8 = 3;
    w->kebc = 4;
    w->kec0[0] = 0xFF;
    w->kec0[1] = 0xFF;
    w->kec0[2] = 0x20;
    return ret;
}
