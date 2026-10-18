/* Patched from fx_ten_init: same layout, other start values. */
/*
 * Start state of the z069 family's ten-part effect: loads one texture (the result is 5 when it is missing, else 0)
 * and sets the ten parts: part n starts at (n + 1) * 0x3800 / 10 and has the speed 10 (the first part -10), plus the
 * effect's size constants and its colour.
 */
typedef struct FxTenWork {
    /* 0x00 */ GameTexBuf* tex;
    /* 0x04 */ u8 pad4[0x18];
    /* 0x1C */ s32 w1c;
    /* 0x20 */ s32 w20;
    /* 0x24 */ u8 pad24[0x30 - 0x24];
    /* 0x30 */ s32 w30;
    /* 0x34 */ u8 pad34[4];
    /* 0x38 */ s32 w38;
    /* 0x3C */ s32 w3c;
    /* 0x40 */ f32 speed[10];
    /* 0x68 */ f32 k68;
    /* 0x6C */ f32 k6c;
    /* 0x70 */ s32 w70;
    /* 0x74 */ f32 k74;
    /* 0x78 */ f32 k78;
    /* 0x7C */ u32 start[10];
    /* 0xA4 */ f32 ka4;
    /* 0xA8 */ f32 ka8;
    /* 0xAC */ s32 wac;
    /* 0xB0 */ u8 col[3];
    /* 0xB3 */ u8 alpha_lo;
    /* 0xB4 */ u8 alpha;
    /* 0xB5 */ u8 padb5[3];
    /* 0xB8 */ s32 wb8;
} FxTenWork;

static s32 fx_ten_init_p1(void* unused0, s32 unused1, FxTenWork* w)
{
    s32 n;
    s32 ret;

    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0x17);
    w->w3c = 0;
    w->w38 = 0;
    w->k68 = 18.0f;
    w->k6c = 18.0f;
    w->w70 = 0x200;
    w->ka4 = 0.05f;
    w->ka8 = 0.05f;
    w->wac = 0;
    w->w30 = 0x382;
    for (n = 0; n < 10; n++) {
        w->start[n] = ((n + 1) * 0x3800) / 10;
        w->speed[n] = 10.0f;
        if (n < 1) {
            w->speed[n] = -10.0f;
        }
    }
    w->k74 = 4.0f;
    w->k78 = 4.0f;
    ret = 5;
    w->wb8 = 0;
    w->col[0] = 0x80;
    w->col[1] = 0x40;
    w->col[2] = 0xFF;
    w->alpha = 0xFF;
    w->alpha_lo = 0;
    w->w1c = 4;
    w->w20 = 1;
    if (w->tex != NULL) {
        ret = 0;
    }
    return ret;
}
