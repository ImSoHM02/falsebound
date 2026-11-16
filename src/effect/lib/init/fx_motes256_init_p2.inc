/* Patched from fx_motes256_init_p1: same layout, other start values. */
/*
 * Start state of the 256-mote group that the grid modules b036 and b038 carry after the grid effect's work area:
 * loads one texture (the result is 5 when it is missing, else 0), resets the controller's scale and gives every
 * mote its start progress (-i * 0x4000 / 256: the motes follow each other), lap counter 0 and alpha 0, then sets
 * the group's constants (rates, sizes, colour).
 */
typedef struct FxMotes256InitP2Work {
    /* 0x000 */ GameTexBuf* tex;
    /* 0x004 */ u8 pad4[0xC];
    /* 0x010 */ s32 prog[256];
    /* 0x410 */ s16 laps[256];
    /* 0x610 */ u8 pad610[0x1210 - 0x610];
    /* 0x1210 */ s32 mode;
    /* 0x1214 */ s32 flag;
    /* 0x1218 */ s32 tick;
    /* 0x121C */ s32 w121c;
    /* 0x1220 */ s32 rate;
    /* 0x1224 */ s32 tick_step;
    /* 0x1228 */ s32 spin;
    /* 0x122C */ s32 spin_rate;
    /* 0x1230 */ f32 spiral_r;
    /* 0x1234 */ f32 glow_size;
    /* 0x1238 */ f32 glow_amp;
    /* 0x123C */ f32 rise_amp;
    /* 0x1240 */ f32 bob_amp;
    /* 0x1244 */ u8 col[4];
    /* 0x1248 */ u8 alpha[256];
} FxMotes256InitP2Work;

static s32 fx_motes256_init_p2(FxWaveCtl* ctl, s32 unused, FxMotes256InitP2Work* w)
{
    int i;

    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0);
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->mode = 0;
    w->flag = 0;
    w->tick = 0;
    w->w121c = 0x100;
    w->rate = 0x300;
    w->tick_step = 5;
    for (i = 0; i < 256; i++) {
        w->prog[i] = ((s32)(i * -0x4000)) / 256;
        w->laps[i] = 0;
        w->alpha[i] = 0;
    }
    w->col[0] = 0x60;
    w->col[1] = 0x80;
    w->col[2] = 0xA0;
    w->col[3] = 0x80;
    w->spiral_r = 24.0f;
    w->glow_size = 2.0f;
    w->glow_amp = 10.0f;
    w->rise_amp = 0.0f;
    w->bob_amp = 15.0f;
    w->spin_rate = 0;
    w->spin = 0x653;
    return fx_tex_status(w->tex);
}
