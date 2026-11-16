/* Patched from fx_spray_a_init: same layout, other start values. */
/*
 * Start state of part A of the spray effects (b004 family): loads three textures (the result is 5 when one is
 * missing, else 0), takes the controller's source point and direction, starts the 128 big motes at the source
 * with the target as their end (they follow each other: progress -i * 0x4000 / 128), the 48 small ones likewise
 * (-i * 0x4000 / 48, all of the first kind) and sets the constants of both mote groups and of the light.
 */
static s32 fx_spray_a_init_p2(FxWaveCtl* ctl, s32 unused, FxSprayA* w)
{
    s32 ret;
    u32 part;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->flags |= 0x10;
    w->stage = 0;
    w->frame = 0;
    w->center = ctl->src;
    w->dirv = ctl->dir;
    w->lift = 10.0f;
    for (part = 0; part < 128; part++) {
        w->prog[part] = ((s32)(part * -0x4000)) / 128;
        w->start[part] = ctl->src;
        w->end[part] = ctl->p2;
    }
    w->near_z = 20.0f;
    w->rate = 0x279;
    w->rate_sin = 0x20;
    w->wobble_grow = 8.0f;
    w->wobble_radius = 0.100000001f;
    w->size_swing = 16.0f;
    w->size_base = 2.0f;
    w->atlas[0] = 0x80;
    w->atlas[1] = 0x40;
    w->atlas[2] = 0;
    w->atlas[3] = 0;
    w->atlas[4] = 0x20;
    w->atlas[5] = 0x40;
    w->col[0] = 0x80;
    w->col[1] = 0x40;
    w->col[2] = 0x80;
    w->amax1 = 0x40;
    w->cb[0] = 0x20;
    w->cb[1] = 0x18;
    w->cb[2] = 8;
    w->amax2 = 0x60;
    w->kE7C = 16.0f;
    for (part = 0; part < 48; part++) {
        w->prog48[part] = ((s32)(part * -0x4000)) / 48;
        w->kind[part] = 0;
    }
    w->rate48 = 0x150;
    w->k11E4 = 10.0f;
    w->k11E8 = 0.0f;
    w->k11F4 = 4.0f;
    w->k11EC = 4.0f;
    w->k11F0 = 8.0f;
    w->col48a[0] = 0x80;
    w->col48a[1] = 0x70;
    w->col48a[2] = 0x60;
    w->amax48a = 0x8;
    w->col48b[0] = 0x80;
    w->col48b[1] = 0x70;
    w->col48b[2] = 0x60;
    w->amax48b = 0x8;
    w->col48c[0] = 0xB0;
    w->col48c[1] = 0x30;
    w->col48c[2] = 0;
    w->amax48c = 0x80;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lcol[0] = 0xFF;
    w->lcol[1] = 0x20;
    w->lcol[2] = 0;
    return ret;
}
