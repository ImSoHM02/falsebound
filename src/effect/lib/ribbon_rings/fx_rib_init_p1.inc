/* Patched from fx_rib_init: same layout, other start values. */
/*
 * Start state of the b073 family's ribbon-ring effect (b073, b146): loads five textures (the result is 5 when one is
 * missing, else 0), sets the stage and the constants of the 32 rings (sizes, rates, colours), and fills the
 * progress tables: 32 rings (ring k starts at -k * 0x8000 / 32), 256 motes (-k * 0x4000 / 256, with a lap
 * counter each) and 80 more (-k * 0x4000 / 80).
 */
static s32 fx_rib_init_p1(void* unused0, s32 unused1, FxRibTop* w)
{
    u32 i;
    s32 ret;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2E);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x29);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x16);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->k38 = 0;
    w->tick = 0;
    w->stage = 0;
    w->k44 = 0x150;
    w->k48 = 0x800;
    w->k4c = 24.0f;
    w->k50 = 16.0f;
    for (i = 0; i < 32; i++) {
        w->prog[i] = ((s32)(i * -0x8000)) / 32;
    }
    w->rate = 0x259;
    w->arc_bow = 16.0f;
    w->rad_wobble = 4.0f;
    w->inner_r = 2.0f;
    w->outer_r = 1.4f * w->inner_r;
    w->inner_grow = 8.0f;
    w->outer_grow = 1.4f * w->inner_grow;
    w->spread_grow = 3.0f;
    w->spread_r = 64.0f;
    w->col[0] = 0x80;
    w->col[1] = 0x40;
    w->col[2] = 0x80;
    w->col[3] = 0x80;
    w->col[4] = 0xDF;
    w->col[5] = 0x90;
    w->col[6] = 0xFF;
    w->col[7] = 0x80;
    w->col[8] = 0x80;
    w->col[9] = 0x20;
    w->col[10] = 0x80;
    w->col[11] = 0x30;
    for (i = 0; i < 256; i++) {
        w->progd[i] = ((s32)(i * -0x4000)) / 256;
        w->lapd[i] = 0;
    }
    w->flicker = 0.0f;
    w->color[0] = 0x80;
    w->color[1] = 0x40;
    w->color[2] = 0x80;
    w->color[3] = 0x80;
    w->rate_d = 0x387;
    w->step_d = 0;
    w->k1310 = 0x152;
    w->spin = 0x200;
    w->radius = 64.0f;
    w->size_base = 1.0f;
    w->size_swing = 1.0f;
    w->size_wobble = 0.8f;
    w->tex_w = 128.0f;
    w->tex_h = 64.0f;
    w->h1334[0] = 0x60;
    w->h1334[1] = 0x20;
    w->h1334[2] = 0x20;
    w->h1334[3] = 0x20;
    for (i = 0; i < 80; i++) {
        w->proge[i] = ((s32)(i * -0x4000)) / 80;
        w->lape[i] = 0;
    }
    w->c18fc[0] = 0xFF;
    w->c18fc[1] = 0x40;
    w->c18fc[2] = 0xFF;
    w->c18fc[3] = 0x40;
    w->c18fc[4] = 0x0;
    w->c18fc[5] = 0x20;
    w->c18fc[6] = 0x0;
    w->c18fc[7] = 0x80;
    w->k18dc = 0x200;
    w->k18e0 = 0;
    w->k18e4 = 0x152;
    w->k18e8 = 0;
    w->k18ec = 32.0f;
    w->k18f0 = 4.0f;
    w->k18f4 = 20.0f;
    w->k18f8 = 4.0f;
    w->phase = 0;
    w->k1908 = 0;
    w->k190c = 3;
    w->k1910 = 4;
    w->c1914[0] = 0xFF;
    w->c1914[1] = 0x20;
    w->c1914[2] = 0xFF;
    return ret;
}
