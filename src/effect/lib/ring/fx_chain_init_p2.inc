/* Patched from fx_chain_init: same layout, other start values. */
/*
 * Start state of the b001 family's chain effect (two chains of four rings, the 4 x 96 mote grid, the 128 + 128
 * motes of the finale and the light): loads six textures (the result is 5 when one is missing, else 0), clears
 * the chain states and fills every progress table with its start values (the parts follow each other: part k of
 * a group of n starts at -k * 0x4000 / n, or -k * 0x1000 / 16 for the chain bands), the ramps of the fade and
 * colour tables, then the constants of each part (rates, sizes, colours, texture cells) and the light.
 */
typedef struct FxChainTop {
    /* 0x0000 */ GameTexBuf* tex[6];
    /* 0x0018 */ Vec cam[4];
    /* 0x0048 */ s32 w48;
    /* 0x004C */ s32 tick;
    /* 0x0050 */ s32 stage;
    /* 0x0054 */ s32 count;
    /* 0x0058 */ Vec org[4];
    /* 0x0088 */ Vec dst;
    /* 0x0094 */ Vec dir;
    /* 0x00A0 */ s32 on[4];
    /* 0x00B0 */ s32 grow[4];
    /* 0x00C0 */ s32 rate_c;
    /* 0x00C4 */ s32 prog_c[4][16];
    /* 0x01C4 */ u8 pad1c4[0x1F4 - 0x1C4];
    /* 0x01F4 */ f32 f1f4;
    /* 0x01F8 */ f32 f1f8;
    /* 0x01FC */ f32 fade[16];
    /* 0x023C */ f32 f23c;
    /* 0x0240 */ u8 col[19][3];
    /* 0x0279 */ u8 pad279[3];
    /* 0x027C */ Vec start[4][96];
    /* 0x147C */ s32 prog[4][96];
    /* 0x1A7C */ s16 lap[4][96];
    /* 0x1D7C */ s32 rate_g;
    /* 0x1D80 */ s32 g1d80;
    /* 0x1D84 */ s32 spin;
    /* 0x1D88 */ f32 grid_radius_base;
    /* 0x1D8C */ f32 grid_radius_swing;
    /* 0x1D90 */ f32 grid_radius_wobble;
    /* 0x1D94 */ f32 grid_size_base;
    /* 0x1D98 */ f32 grid_size_swing;
    /* 0x1D9C */ f32 grid_size_wobble;
    /* 0x1DA0 */ u8 col_g[4];
    /* 0x1DA4 */ s32 cells;
    /* 0x1DA8 */ f32 tex_w;
    /* 0x1DAC */ f32 tex_h;
    /* 0x1DB0 */ s16 tx[4];
    /* 0x1DB8 */ s16 ty[4];
    /* 0x1DC0 */ s16 tw[4];
    /* 0x1DC8 */ s16 th[4];
    /* 0x1DD0 */ Vec start2[128];
    /* 0x23D0 */ s32 prog2[128];
    /* 0x25D0 */ s16 lap2[128];
    /* 0x26D0 */ f32 pair_flicker;
    /* 0x26D4 */ s32 rate2;
    /* 0x26D8 */ s32 step2;
    /* 0x26DC */ s32 g26dc;
    /* 0x26E0 */ s32 g26e0;
    /* 0x26E4 */ f32 pair_radius;
    /* 0x26E8 */ f32 pair_size_base;
    /* 0x26EC */ f32 pair_size_swing;
    /* 0x26F0 */ f32 pair_size_wobble;
    /* 0x26F4 */ u8 col2[4];
    /* 0x26F8 */ f32 pair_tex_w;
    /* 0x26FC */ f32 pair_tex_h;
    /* 0x2700 */ s16 h2700[4];
    /* 0x2708 */ s32 prog3[128];
    /* 0x2908 */ s16 lap3[128];
    /* 0x2A08 */ s32 rate3;
    /* 0x2A0C */ s32 step3;
    /* 0x2A10 */ s32 g2a10;
    /* 0x2A14 */ s32 g2a14;
    /* 0x2A18 */ f32 mote_radius;
    /* 0x2A1C */ f32 mote_size_base;
    /* 0x2A20 */ f32 mote_size_swing;
    /* 0x2A24 */ f32 mote_size_wobble;
    /* 0x2A28 */ u8 col3[8];
    /* 0x2A30 */ s32 light_ph;
    /* 0x2A34 */ s32 light_lv;
    /* 0x2A38 */ s32 light_slot;
    /* 0x2A3C */ s32 light_flags;
    /* 0x2A40 */ u8 light_r;
    /* 0x2A41 */ u8 light_g;
    /* 0x2A42 */ u8 light_b;
    /* 0x2A43 */ u8 pad2a43;
    /* 0x2A44 */ Vec light_pos;
} FxChainTop;

static s32 fx_chain_init_p2(void* unused0, s32 unused1, FxChainTop* w)
{
    s32 ret;
    s32 i;
    s32 k;
    s32 layer;
    s32 a;
    u32 u;
    u32 v;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 5);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x29);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x16);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[5] = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL
        && w->tex[5] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->w48 = 0;
    w->tick = 0;
    w->stage = 0;
    w->count = 1;
    for (i = 0; i < w->count; i++) {
        w->grow[i] = 0;
        w->on[i] = 0;
    }
    w->rate_c = 0x480;
    w->f1f4 = 1.5f;
    w->f1f8 = 3.0f;
    w->f23c = 8.0f;
    for (i = 0; i < 4; i++) {
        for (u = 0; u < 16; u++) {
            a = (s32)(u * -0x1000) / 16;
            w->prog_c[i][u] = a;
        }
    }
    for (v = 0; v < 16; v++) {
        w->fade[v] = 1.0f - 0.3f * (f32)(s32)v / 16.0f;
    }
    for (layer = 0; layer <= 2; layer++) {
        switch (layer) {
        case 0:
            cr = 0x80;
            cg = 0x80;
            cb = 0x80;
            ca = 0xFF;
            break;
        case 1:
            cr = 0xFF;
            cg = 0x20;
            cb = 0;
            ca = 0x80;
            break;
        case 2:
            cr = 0xFF;
            cg = 0x20;
            cb = 0;
            ca = 0;
            break;
        }
        w->col[0][layer] = cr;
        w->col[1][layer] = cg;
        w->col[2][layer] = cb;
        for (u = 0; u < 16; u++) {
            w->col[3 + u][layer] = ca - ((s32)(ca * u)) / 16;
        }
    }
    for (a = 0; a < 4; a++) {
        for (v = 0; v < 96; v++) {
            w->prog[a][v] = ((s32)(v * -0x4000)) / 96;
            w->lap[a][v] = 0;
        }
    }
    w->col_g[0] = 0xFF;
    w->col_g[1] = 0x50;
    w->col_g[2] = 0x10;
    w->col_g[3] = 0x80;
    w->rate_g = 0x628;
    w->g1d80 = 0x152;
    w->spin = 0x80;
    w->grid_radius_base = 1.0f;
    w->grid_radius_swing = 1.0f;
    w->grid_radius_wobble = 1.0f;
    w->grid_size_base = 4.0f;
    w->grid_size_swing = 2.0f;
    w->grid_size_wobble = 2.0f;
    w->cells = 1;
    w->tex_w = 64.0f;
    w->tex_h = 64.0f;
    w->tx[0] = 0;
    w->ty[0] = 0;
    w->tw[0] = 0x40;
    w->th[0] = 0x40;
    w->tx[1] = 0x20;
    w->ty[1] = 0x20;
    w->tw[1] = 0x20;
    w->th[1] = 0x20;
    w->tx[2] = 0x40;
    w->ty[2] = 0;
    w->tw[2] = 0x20;
    w->th[2] = 0x20;
    w->tx[3] = 0;
    w->ty[3] = 0x20;
    w->tw[3] = 0x20;
    w->th[3] = 0x20;
    for (u = 0; u < 128; u++) {
        w->prog2[u] = ((s32)(u * -0x4000)) / 128;
        w->lap2[u] = 0;
    }
    w->pair_flicker = 0.0f;
    w->col2[0] = 0xFF;
    w->col2[1] = 0xD0;
    w->col2[2] = 0x80;
    w->col2[3] = 0xFF;
    w->rate2 = 0x413;
    w->step2 = 0;
    w->g26dc = 0x152;
    w->g26e0 = 0x200;
    w->pair_radius = 48.0f;
    w->pair_size_base = 0.5f;
    w->pair_size_swing = 1.5f;
    w->pair_size_wobble = 0.2f;
    w->pair_tex_w = 128.0f;
    w->pair_tex_h = 64.0f;
    w->h2700[0] = 0x10;
    w->h2700[1] = 0;
    w->h2700[2] = 0x10;
    w->h2700[3] = 0x10;
    for (u = 0; u < 128; u++) {
        w->prog3[u] = ((s32)(u * -0x4000)) / 128;
        w->lap3[u] = 0;
    }
    w->col3[0] = 0xFF;
    w->col3[1] = 0x60;
    w->col3[2] = 0x30;
    w->col3[3] = 0x20;
    w->col3[4] = 8;
    w->col3[5] = 0x10;
    w->col3[6] = 0x10;
    w->col3[7] = 0x80;
    w->rate3 = 0x200;
    w->step3 = 0;
    w->g2a10 = 0x152;
    w->g2a14 = 0;
    w->mote_radius = 32.0f;
    w->mote_size_base = 8.0f;
    w->mote_size_swing = 12.0f;
    w->mote_size_wobble = 4.0f;
    w->light_ph = 0;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->light_r = 0xFF;
    w->light_g = 0x20;
    w->light_b = 0;
    return ret;
}
