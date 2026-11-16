/*
 * Start state of the orbit-and-sphere burst (z299 and z257, fn_50_CD8): five textures, 16 orbiting streams (two sets of
 * 11 points, fx_orbit16_place), 24 streams of the second kind (fx_orbit24_place), the sphere and the band ring. The
 * work area (+0x30C of the controller) is the same for all the bodies of the family. Each body names the fields it
 * touches in its own view (see fx_orbit16_place, fx_orbit24_place, fx_sphere13_place, fx_sphere13_draw,
 * fx_scrband2_draw).
 */
typedef struct FxOsbWork {
    /* 0x000 */ GameTexBuf* tex[5];
    /* 0x014 */ Vec center;
    /* 0x020 */ Vec point2;
    /* 0x02C */ u8 pad2C[0x38 - 0x2C];
    /* 0x038 */ s32 w38;
    /* 0x03C */ s32 frame;
    /* 0x040 */ s32 stage;
    /* 0x044 */ Vec src;
    /* 0x050 */ s32 w50;
    /* 0x054 */ s32 w54;
    /* 0x058 */ f32 f58;
    /* 0x05C */ f32 f5c;
    /* 0x060 */ s32 fade;
    /* 0x064 */ s32 fade_rate;
    /* 0x068 */ s32 prog16[16];
    /* 0x0A8 */ s32 laps16[16];
    /* 0x0E8 */ s32 rate1;
    /* 0x0EC */ s32 rate2;
    /* 0x0F0 */ f32 ksc16;
    /* 0x0F4 */ f32 ksz16;
    /* 0x0F8 */ f32 kw16;
    /* 0x0FC */ u8 col16[3];
    /* 0x0FF */ u8 amax16;
    /* 0x100 */ s32 blend16;
    /* 0x104 */ s32 sph_prog;
    /* 0x108 */ s32 sph_rate;
    /* 0x10C */ s32 w10c;
    /* 0x110 */ f32 sph_kr;
    /* 0x114 */ f32 sph_kh;
    /* 0x118 */ f32 f118;
    /* 0x11C */ f32 f11c;
    /* 0x120 */ f32 sph_kf;
    /* 0x124 */ u8 sph_cr[2];
    /* 0x126 */ u8 sph_cg[2];
    /* 0x128 */ u8 sph_cb[2];
    /* 0x12A */ u8 sph_ca[2];
    /* 0x12C */ s32 sph_blend;
    /* 0x130 */ s16 sph_tw;
    /* 0x132 */ s16 sph_th;
    /* 0x134 */ s16 sph_u0;
    /* 0x136 */ s16 sph_v0;
    /* 0x138 */ s16 sph_du;
    /* 0x13A */ s16 sph_dv;
    /* 0x13C */ s32 prog24[24];
    /* 0x19C */ s32 laps24[24];
    /* 0x1FC */ s32 rate24;
    /* 0x200 */ s32 rate24b;
    /* 0x204 */ f32 ksc24;
    /* 0x208 */ f32 width24;
    /* 0x20C */ u8 col24[3];
    /* 0x20F */ u8 amax24;
    /* 0x210 */ Vec pt;
    /* 0x21C */ f32 band_radius;
    /* 0x220 */ f32 band_outer_scale;
    /* 0x224 */ s32 band_phase;
    /* 0x228 */ f32 band_amp;
    /* 0x22C */ s32 band_prog;
    /* 0x230 */ s32 band_rate;
    /* 0x234 */ u8 sc_a[4];
    /* 0x238 */ u8 sc_b[4];
    /* 0x23C */ s32 w23c;
    /* 0x240 */ s32 w240;
    /* 0x244 */ s32 w244;
    /* 0x248 */ s32 w248;
    /* 0x24C */ u8 b24c;
    /* 0x24D */ u8 b24d;
    /* 0x24E */ u8 b24e;
} FxOsbWork;

static s32 fx_osb_init(FxOrb64Ctl* ctl, s32 cmd, FxOsbWork* w)
{
    s32 ret;
    int i;
    s32 lim;

    w->tex[0] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[1] = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
    w->tex[2] = (GameTexBuf*)asset_get_image(4, 0, 1);
    w->tex[3] = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex[4] = (GameTexBuf*)asset_get_image(4, 0, 0x24);
    if (w->tex[0] != NULL && w->tex[1] != NULL && w->tex[2] != NULL && w->tex[3] != NULL && w->tex[4] != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    w->w38 = 0;
    w->frame = 0;
    w->stage = 0;
    w->w50 = 0x150;
    w->w54 = 0x800;
    w->f58 = 24.0f;
    w->f5c = 16.0f;
    w->fade = 0x4000;
    w->fade_rate = 0x300;
    w->rate2 = 0x800;
    lim = w->rate2 * 10 + 0x4000;
    for (i = 0; i < 16; i++) {
        w->prog16[i] = (-lim * i) / 16;
        w->laps16[i] = 0;
    }
    w->rate1 = 0x300;
    w->ksc16 = 50.0f;
    w->ksz16 = 8.0f;
    w->kw16 = 0.8f;
    w->col16[0] = 0x40;
    w->col16[1] = 0;
    w->col16[2] = 0x40;
    w->amax16 = 0x80;
    w->blend16 = 0;
    w->sph_prog = 0;
    w->sph_rate = 0x400;
    w->w10c = 0x50;
    w->sph_kh = 24.0f;
    w->sph_kr = 24.0f;
    w->f118 = 0.0f;
    w->f11c = 0.0f;
    w->sph_kf = 1.02f;
    w->sph_cr[0] = 0x80;
    w->sph_cg[0] = 0;
    w->sph_cb[0] = 0x40;
    w->sph_ca[0] = 0x80;
    w->sph_cr[1] = 0x40;
    w->sph_cg[1] = 0;
    w->sph_cb[1] = 0x80;
    w->sph_ca[1] = 0x80;
    w->sph_blend = 0;
    w->sph_tw = 0x40;
    w->sph_th = 0x40;
    w->sph_u0 = 0;
    w->sph_v0 = 0;
    w->sph_du = w->sph_tw / 12;
    w->sph_dv = w->sph_th / 8;
    w->rate24b = 0x300;
    for (i = 0; i < 24; i++) {
        w->prog24[i] = (i * -0x4000) / 24;
        w->laps24[i] = 0;
    }
    w->rate24 = 0x400;
    w->ksc24 = 40.0f;
    w->width24 = 0.5f;
    w->col24[0] = 0x80;
    w->col24[1] = 0x80;
    w->col24[2] = 0x80;
    w->amax24 = 0x60;
    w->band_prog = 0;
    w->band_rate = 0x400;
    w->band_radius = 3.0f;
    w->band_outer_scale = 3.0f;
    w->band_outer_scale = 2.0f;
    w->sc_a[0] = 0xFF;
    w->sc_a[1] = 0xB0;
    w->sc_a[2] = 0xFF;
    w->sc_a[3] = 0x80;
    w->sc_b[0] = 0xFF;
    w->sc_b[1] = 0x40;
    w->sc_b[2] = 0xFF;
    w->sc_b[3] = 0x80;
    w->band_phase = 0xAAA;
    w->band_amp = 1.05f;
    w->w23c = 0;
    w->w240 = 0;
    w->w244 = 3;
    w->w248 = 4;
    w->b24c = 0xFF;
    w->b24d = 0x20;
    w->b24e = 0;
    return ret;
}
