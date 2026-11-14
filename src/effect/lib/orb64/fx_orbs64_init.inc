/*
 * Start state of the double orb ring: loads five textures (the result is 5 when one is missing, else 0) and fills
 * the two rings: the progress of orb i is -i * 0x4000 / 64 (the orbs follow each other), the rest are the rings'
 * own constants (rates, radii, colours, texture windows) and the light (off, slot 3, type 4).
 */
static s32 fx_orbs64_init(FxOrb64Ctl* ctl, s32 cmd, FxOrb64Work* w)
{
    s32 ret;
    u32 i;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->w8c = 0;
    w->frame = 0;
    w->stage = 0;
    w->wa4 = 0x150;
    w->wa8 = 0x800;
    w->wac = 24.0f;
    w->wb0 = 16.0f;
    for (i = 0; i < 64; i++) {
        w->prog1[i] = ((s32)(i * -16384)) / 64;
    }
    w->flick1 = 0.0f;
    w->col1[0] = 0xB0;
    w->col1[1] = 0x40;
    w->col1[2] = 0x30;
    w->col1[3] = 0x20;
    w->tint1[0] = 0x18;
    w->tint1[1] = 0x14;
    w->tint1[2] = 0x14;
    w->tint1[3] = 0x80;
    w->rate1 = 0x380;
    w->w4bc = 0x152;
    w->spin1 = 0x50;
    w->r1a = 32.0f;
    w->r1b = 12.0f;
    w->r1c = 5.0f;
    w->r1d = 8.0f;
    w->r1e = 8.0f;
    w->r1f = 4.0f;
    w->tw1 = 128.0f;
    w->th1 = 64.0f;
    w->ncell1 = 4;
    w->cells1.u[0] = 0;
    w->cells1.v[0] = 0x20;
    w->cells1.du[0] = 0x20;
    w->cells1.dv[0] = 0x20;
    w->cells1.u[1] = 0x20;
    w->cells1.v[1] = 0x20;
    w->cells1.du[1] = 0x20;
    w->cells1.dv[1] = 0x20;
    w->cells1.u[2] = 0x40;
    w->cells1.v[2] = 0x20;
    w->cells1.du[2] = 0x20;
    w->cells1.dv[2] = 0x20;
    w->cells1.u[3] = 0x60;
    w->cells1.v[3] = 0x20;
    w->cells1.du[3] = 0x20;
    w->cells1.dv[3] = 0x20;
    for (i = 0; i < 64; i++) {
        w->prog2[i] = ((s32)(i * -16384)) / 64;
    }
    w->flick2 = 0.0f;
    w->col2[0] = 0xFF;
    w->col2[1] = 0x40;
    w->col2[2] = 0x10;
    w->col2[3] = 0xFF;
    w->rate2 = 0x400;
    w->w998 = 0x152;
    w->spin2 = 0x100;
    w->r2a = 40.0f;
    w->r2b = 12.0f;
    w->r2c = 8.0f;
    w->r2d = 8.0f;
    w->r2e = 4.0f;
    w->ncell2 = 1;
    w->tw2 = 64.0f;
    w->th2 = 64.0f;
    w->cells2.u[0] = 0;
    w->cells2.v[0] = 0;
    w->cells2.du[0] = 0x40;
    w->cells2.dv[0] = 0x40;
    w->cells2.u[1] = 0x20;
    w->cells2.v[1] = 0x20;
    w->cells2.du[1] = 0x20;
    w->cells2.dv[1] = 0x20;
    w->cells2.u[2] = 0x40;
    w->cells2.v[2] = 0;
    w->cells2.du[2] = 0x20;
    w->cells2.dv[2] = 0x20;
    w->cells2.u[3] = 0;
    w->cells2.v[3] = 0x20;
    w->cells2.du[3] = 0x20;
    w->cells2.dv[3] = 0x20;
    w->wa20[0] = 0;
    w->wa20[1] = 0;
    w->wa20[2] = 0;
    w->wa20[3] = 0;
    w->wa34 = 3.0f;
    w->wa38 = 3.0f;
    w->wa3c[0] = 0xFF;
    w->wa3c[2] = 0x80;
    w->wa3c[4] = 0x80;
    w->wa3c[6] = 0x80;
    w->wa3c[1] = 0xFF;
    w->wa3c[3] = 0x20;
    w->wa3c[5] = 0x10;
    w->wa3c[7] = 0x80;
    w->light_state = 0;
    w->light_level = 0;
    w->light_slot = 3;
    w->light_type = 4;
    w->light_rgb[0] = 0xFF;
    w->light_rgb[1] = 0x20;
    w->light_rgb[2] = 0;
    return ret;
}
