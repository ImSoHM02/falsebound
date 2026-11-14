/* Patched from fx_rib_init: same layout, other start values. */
/*
 * Start state of the b073 family's ribbon-ring effect (b073, b146): loads five textures (the result is 5 when one is
 * missing, else 0), sets the stage and the constants of the 32 rings (sizes, rates, colours), and fills the
 * progress tables: 32 rings (ring k starts at -k * 0x8000 / 32), 256 motes (-k * 0x4000 / 256, with a lap
 * counter each) and 80 more (-k * 0x4000 / 80).
 */
static s32 fx_rib_init_p1(void* unused0, s32 unused1, FxRibTop* w)
{
    u32 u;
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
    for (u = 0; u < 32; u++) {
        w->prog[u] = ((s32)(u * -0x8000)) / 32;
    }
    w->rate = 0x259;
    w->kd8 = 16.0f;
    w->kdc = 4.0f;
    w->ke0 = 2.0f;
    w->ke4 = 1.4f * w->ke0;
    w->ke8 = 8.0f;
    w->kec = 1.4f * w->ke8;
    w->kf0 = 3.0f;
    w->kf4 = 64.0f;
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
    for (u = 0; u < 256; u++) {
        w->progd[u] = ((s32)(u * -0x4000)) / 256;
        w->lapd[u] = 0;
    }
    w->k1304 = 0.0f;
    w->c1328[0] = 0x80;
    w->c1328[1] = 0x40;
    w->c1328[2] = 0x80;
    w->c1328[3] = 0x80;
    w->rate_d = 0x387;
    w->step_d = 0;
    w->k1310 = 0x152;
    w->k1314 = 0x200;
    w->k1318 = 64.0f;
    w->k131c = 1.0f;
    w->k1320 = 1.0f;
    w->k1324 = 0.8f;
    w->k132c = 128.0f;
    w->k1330 = 64.0f;
    w->h1334[0] = 0x60;
    w->h1334[1] = 0x20;
    w->h1334[2] = 0x20;
    w->h1334[3] = 0x20;
    for (u = 0; u < 80; u++) {
        w->proge[u] = ((s32)(u * -0x4000)) / 80;
        w->lape[u] = 0;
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
