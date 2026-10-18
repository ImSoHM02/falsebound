/* Patched from fx_fade_init: same layout, other start values. */
/*
 * Start state of the b179 family's fade effect: loads one texture (the result is 5 when it is missing, else 0) and
 * sets the fade parameters (full range 0x4000 both ways, rate 0x800, colour 0x80 grey with alpha 0x20).
 */
typedef struct FxFadeWork {
    /* 0x00 */ GameTexBuf* tex;
    /* 0x04 */ u8 pad4[0x14];
    /* 0x18 */ s32 w18;
    /* 0x1C */ s32 w1c;
    /* 0x20 */ f32 f20;
    /* 0x24 */ s32 w24;
    /* 0x28 */ s32 w28;
    /* 0x2C */ u8 col[4];
    /* 0x30 */ s32 w30;
    /* 0x34 */ s32 rate;
    /* 0x38 */ s32 w38;
    /* 0x3C */ s32 w3c;
} FxFadeWork;

static s32 fx_fade_init_p1(void* unused0, s32 unused1, FxFadeWork* w)
{
    s32 ret;

    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0x17);
    w->w1c = 0;
    w->w18 = 0;
    ret = 5;
    w->f20 = 0.0f;
    w->w28 = 0;
    w->w24 = 0x4000;
    w->w38 = 0x4000;
    w->col[0] = 0x80;
    w->col[1] = 0x80;
    w->col[2] = 0x80;
    w->col[3] = 0x50;
    w->w30 = 0;
    w->rate = 0x800;
    w->w3c = 0;
    if (w->tex != NULL) {
        ret = 0;
    }
    return ret;
}
