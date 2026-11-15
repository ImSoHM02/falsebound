/* Patched from fx_chain8_init: same layout, other start values. */
/*
 * Start state of the chain effect of b006 and b013 (the b001 family's chain with eight chains of eight rings and a
 * 8 x 4 x 8 mote grid): loads six textures (the result is 5 when one is missing, else 0), clears the chain states and
 * fills every progress table with its start values (chain k of the eight starts at -k * 0x1000, ring j of a chain
 * a further -j * 0x800 / 8 behind), the fade and colour ramps, then the constants of each part (rates, sizes,
 * colours, texture cells) for the grid, the 128 + 128 motes of the finale and the light.
 */
#ifndef FX_CHAIN8_TOP_DEFINED
#define FX_CHAIN8_TOP_DEFINED
typedef struct FxChain8Top {
    /* 0x0000 */ GameTexBuf* tex[6];
    /* 0x0018 */ s32 w18;
    /* 0x001C */ s32 tick;
    /* 0x0020 */ s32 stage;
    /* 0x0024 */ s32 count;
    /* 0x0028 */ Vec org[8];
    /* 0x0088 */ Vec dst;
    /* 0x0094 */ Vec dir;
    /* 0x00A0 */ s32 on[8];
    /* 0x00C0 */ s32 grow[8];
    /* 0x00E0 */ s32 rate_c;
    /* 0x00E4 */ s32 prog_c[8][8];
    /* 0x01E4 */ s32 ring_step;
    /* 0x01E8 */ u8 pad1e8[0x248 - 0x1E8];
    /* 0x0248 */ f32 f248;
    /* 0x024C */ f32 f24c;
    /* 0x0250 */ f32 fade[8];
    /* 0x0270 */ f32 f270;
    /* 0x0274 */ u8 col[11][3];
    /* 0x0295 */ u8 pad295[0x298 - 0x295];
    /* 0x0298 */ Vec start[8][32];
    /* 0x0E98 */ s32 prog[8][32];
    /* 0x1298 */ s16 lap[8][32];
    /* 0x1498 */ s32 rate_g;
    /* 0x149C */ s32 g149c;
    /* 0x14A0 */ s32 spin;
    /* 0x14A4 */ f32 k14a4;
    /* 0x14A8 */ f32 k14a8;
    /* 0x14AC */ f32 k14ac;
    /* 0x14B0 */ f32 k14b0;
    /* 0x14B4 */ f32 k14b4;
    /* 0x14B8 */ f32 k14b8;
    /* 0x14BC */ u8 col_g[4];
    /* 0x14C0 */ s32 cells;
    /* 0x14C4 */ f32 tex_w;
    /* 0x14C8 */ f32 tex_h;
    /* 0x14CC */ s16 tx[4];
    /* 0x14D4 */ s16 ty[4];
    /* 0x14DC */ s16 tw[4];
    /* 0x14E4 */ s16 th[4];
    /* 0x14EC */ Vec start2[128];
    /* 0x1AEC */ s32 prog2[128];
    /* 0x1CEC */ s16 lap2[128];
    /* 0x1DEC */ f32 f1dec;
    /* 0x1DF0 */ s32 rate2;
    /* 0x1DF4 */ s32 step2;
    /* 0x1DF8 */ s32 g1df8;
    /* 0x1DFC */ s32 g1dfc;
    /* 0x1E00 */ f32 k1e00;
    /* 0x1E04 */ f32 k1e04;
    /* 0x1E08 */ f32 k1e08;
    /* 0x1E0C */ f32 k1e0c;
    /* 0x1E10 */ u8 col2[4];
    /* 0x1E14 */ f32 k1e14;
    /* 0x1E18 */ f32 k1e18;
    /* 0x1E1C */ s16 h1e1c[4];
    /* 0x1E24 */ s32 prog3[128];
    /* 0x2024 */ s16 lap3[128];
    /* 0x2124 */ s32 rate3;
    /* 0x2128 */ s32 step3;
    /* 0x212C */ s32 g212c;
    /* 0x2130 */ s32 g2130;
    /* 0x2134 */ f32 k2134;
    /* 0x2138 */ f32 k2138;
    /* 0x213C */ f32 k213c;
    /* 0x2140 */ f32 k2140;
    /* 0x2144 */ u8 col3[8];
    /* 0x214C */ s32 light_ph;
    /* 0x2150 */ s32 light_lv;
    /* 0x2154 */ s32 light_slot;
    /* 0x2158 */ s32 light_flags;
    /* 0x215C */ u8 lr;
    /* 0x215D */ u8 lg;
    /* 0x215E */ u8 lb;
    /* 0x215F */ u8 pad215f;
    /* 0x2160 */ Vec light_pos;
} FxChain8Top;
#endif

static s32 fx_chain8_init_p1(void* unused0, s32 unused1, FxChain8Top* w)
{
    s32 ret;
    s32 i;
    s32 k;
    s32 layer;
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
    w->w18 = 0;
    w->tick = 0;
    w->stage = 0;
    w->count = 8;
    for (i = 0; i < w->count; i++) {
        w->grow[i] = 0;
        w->on[i] = 0;
    }
    w->rate_c = 0x300;
    w->f248 = 1.0f;
    w->f24c = 2.0f;
    w->f270 = 8.0f;
    w->ring_step = 0x400;
    for (i = 0; i < 8; i++) {
        u = (i * -0x8000) / 8;
        w->prog_c[i][0] = u;
        for (k = 1; k < 8; k++) {
            w->prog_c[i][k] = u + (k * -w->ring_step) / 8;
        }
    }
    for (u = 0; u < 8; u++) {
        w->fade[u] = 1.0f - 0.3f * (f32)(s32)u / 8.0f;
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
        w->col[3][layer] = ca;
        for (u = 1; u < 8; u++) {
            v = ca - ((s32)(ca * u)) / 8;
            w->col[3 + u][layer] = v;
        }
    }
    for (layer = 0; layer < 8; layer++) {
        for (v = 0; v < 32; v++) {
            w->prog[layer][v] = ((s32)(v * -0x4000)) / 32;
            w->lap[layer][v] = 0;
        }
    }
    w->col_g[0] = 0xFF;
    w->col_g[1] = 0x50;
    w->col_g[2] = 0x10;
    w->col_g[3] = 0x80;
    w->rate_g = 0x1152;
    w->g149c = 0x152;
    w->spin = 0x80;
    w->k14a4 = 0.5f;
    w->k14a8 = 0.5f;
    w->k14ac = 1.0f;
    w->k14b0 = 2.0f;
    w->k14b4 = 2.0f;
    w->k14b8 = 1.0f;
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
    w->f1dec = 0.0f;
    w->col2[0] = 0xFF;
    w->col2[1] = 0xD0;
    w->col2[2] = 0x80;
    w->col2[3] = 0xFF;
    w->rate2 = 0x413;
    w->step2 = 0;
    w->g1df8 = 0x152;
    w->g1dfc = 0x200;
    w->k1e00 = 48.0f;
    w->k1e04 = 0.5f;
    w->k1e08 = 1.5f;
    w->k1e0c = 0.2f;
    w->k1e14 = 128.0f;
    w->k1e18 = 64.0f;
    w->h1e1c[0] = 0x10;
    w->h1e1c[1] = 0;
    w->h1e1c[2] = 0x10;
    w->h1e1c[3] = 0x10;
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
    w->g212c = 0x152;
    w->g2130 = 0;
    w->k2134 = 32.0f;
    w->k2138 = 8.0f;
    w->k213c = 12.0f;
    w->k2140 = 4.0f;
    w->light_ph = 0;
    w->light_lv = 0;
    w->light_slot = 3;
    w->light_flags = 4;
    w->lr = 0xFF;
    w->lg = 0x20;
    w->lb = 0;
    return ret;
}
