/* Patched from fx_fade_init: same layout, other start values. */
/*
 * Start state of the b179 family's fade effect: loads one texture (the result is 5 when it is missing, else 0) and
 * sets the fade parameters (full range 0x4000 both ways, rate 0x800, colour 0x80 grey with alpha 0x20).
 */
typedef struct FxFadeWork {
    /* 0x00 */ GameTexBuf* tex;
    /* 0x04 */ u8 pad4[0x14];
    /* 0x18 */ s32 frame;
    /* 0x1C */ s32 stage;
    /* 0x20 */ f32 grow;
    /* 0x24 */ s32 grow_prog;
    /* 0x28 */ s32 w28;
    /* 0x2C */ u8 col[4];
    /* 0x30 */ s32 level_a;
    /* 0x34 */ s32 rate;
    /* 0x38 */ s32 level_b;
    /* 0x3C */ s32 rate_b;
} FxFadeWork;

static s32 fx_fade_init_p1(void* unused0, s32 unused1, FxFadeWork* w)
{

    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0x17);
    w->stage = 0;
    w->frame = 0;
    w->grow = 0.0f;
    w->w28 = 0;
    w->grow_prog = 0x4000;
    w->level_b = 0x4000;
    w->col[0] = 0x80;
    w->col[1] = 0x80;
    w->col[2] = 0x80;
    w->col[3] = 0x50;
    w->level_a = 0;
    w->rate = 0x800;
    w->rate_b = 0;
    return fx_tex_status(w->tex);
}
