/* Retargeted from fx_motes256_init_p1 (same code at other offsets and constants). */
/* Patched from fx_motes256_init: same layout, other start values. */
/*
 * Start state of the 256-mote group that the grid modules b036 and b038 carry after the grid effect's work area:
 * loads one texture (the result is 5 when it is missing, else 0), resets the controller's scale and gives every
 * mote its start progress (-i * 0x4000 / 256: the motes follow each other), lap counter 0 and alpha 0, then sets
 * the group's constants (rates, sizes, colour).
 */
typedef struct FxMotes256Work_fxmotes256initp1n2 {
    /* 0x000 */ GameTexBuf* tex;
    /* 0x004 */ u8 pad4[0xC];
    /* 0x010 */ s32 prog[256];
    /* 0x410 */ s16 laps[256];
    /* 0x610 */ u8 pad610[0xC00];
    /* 0x1210 */ s32 w1210;
    /* 0x1214 */ s32 w1214;
    /* 0x1218 */ s32 w1218;
    /* 0x121C */ s32 w121c;
    /* 0x1220 */ s32 w1220;
    /* 0x1224 */ s32 w1224;
    /* 0x1228 */ s32 w1228;
    /* 0x122C */ s32 w122c;
    /* 0x1230 */ f32 f1230;
    /* 0x1234 */ f32 f1234;
    /* 0x1238 */ f32 f1238;
    /* 0x123C */ f32 f123c;
    /* 0x1240 */ f32 f1240;
    /* 0x1244 */ u8 col[4];
    /* 0x1248 */ u8 alpha[256];
} FxMotes256Work_fxmotes256initp1n2;

static s32 fx_motes256_init_p1_n2(FxWaveCtl* ctl, s32 unused, FxMotes256Work_fxmotes256initp1n2* w)
{
    u32 i;
    s32 ret;

    w->tex = (GameTexBuf*)fn_8008FC84(4, 0, 0);
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->w1210 = 0;
    w->w1214 = 0;
    w->w1218 = 0;
    w->w121c = 0x100;
    w->w1220 = 0x300;
    w->w1224 = 0x20;
    for (i = 0; i < 256; i++) {
        w->prog[i] = ((s32)(i * -0x4000)) / 256;
        w->laps[i] = 0;
        ((u8*)w)[0x1248 + i] = 0; /* w->alpha[i]; the pointer form keeps the original schedule */
    }
    w->col[0] = 0x60;
    w->col[1] = 0x80;
    ret = 5;
    w->col[2] = 0xA0;
    w->col[3] = 0x80;
    w->f1230 = 24.0f;
    w->f1234 = 2.0f;
    w->f1238 = 10.0f;
    w->f123c = 0.0f;
    w->f1240 = 30.0f;
    w->w122c = 0x58;
    w->w1228 = 0x653;
    if (w->tex != NULL) {
        ret = 0;
    }
    return ret;
}
