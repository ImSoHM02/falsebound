/* Patched from fx_dual128_init: same layout, other start values. */
/*
 * Start state of an effect with two 128-part groups (z030 family): loads two textures (the result is 5 when one is
 * missing, else 0), resets the scale of the controller and fills both groups with their start values: the
 * progress of part i is -i * 0x4000 / 128 (the parts follow each other), the lap counters are 0, and the group
 * constants (rates, sizes, colours) are the effect's own.
 */
#ifndef FX_DUAL128_WORK_DEFINED
#define FX_DUAL128_WORK_DEFINED
typedef struct FxDual128Work {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ GameTexBuf* tex1;
    /* 0x008 */ u8 pad8[4];
    /* 0x00C */ s32 mode;
    /* 0x010 */ s32 w10;
    /* 0x014 */ s32 frame;
    /* 0x018 */ u8 pad18[0xC];
    /* 0x024 */ s32 prog1[128];
    /* 0x224 */ s16 laps1[128];
    /* 0x324 */ s32 base1;
    /* 0x328 */ s32 rate1;
    /* 0x32C */ s32 a32c;
    /* 0x330 */ s32 spin1;
    /* 0x334 */ f32 radius1;
    /* 0x338 */ f32 wobble1;
    /* 0x33C */ f32 height1;
    /* 0x340 */ u8 col0[4];
    /* 0x344 */ f32 tex_w1;
    /* 0x348 */ f32 tex_h1;
    /* 0x34C */ s16 tx1;
    /* 0x34E */ s16 ty1;
    /* 0x350 */ s16 tw1;
    /* 0x352 */ s16 th1;
    /* 0x354 */ s32 prog2[128];
    /* 0x554 */ s16 laps2[128];
    /* 0x654 */ s32 base2;
    /* 0x658 */ s32 rate2;
    /* 0x65C */ s32 b65c;
    /* 0x660 */ s32 spin2;
    /* 0x664 */ f32 radius2;
    /* 0x668 */ f32 wobble2;
    /* 0x66C */ f32 height2;
    /* 0x670 */ u8 col1[4];
} FxDual128Work;
#endif

static s32 fx_dual128_init_p11(FxWaveCtl* ctl, s32 unused, FxDual128Work* w)
{
    u32 part;
    s32 ret;

    w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x2D);
    w->tex1 = (GameTexBuf*)asset_get_image(4, 0, 0x28);
    if (w->tex0 != NULL && w->tex1 != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->mode = 0;
    w->w10 = 0;
    w->frame = 0;
    for (part = 0; part < 128; part++) {
        w->prog1[part] = ((s32)(part * -0x4000)) / 128;
        w->laps1[part] = 0;
    }
    w->col0[0] = 0x80;
    w->col0[1] = 0x80;
    w->col0[2] = 0x80;
    w->col0[3] = 0x80;
    w->base1 = 0x200;
    w->rate1 = 0x1E;
    w->a32c = 0x152;
    w->spin1 = 0x200;
    w->radius1 = 24.0f;
    w->wobble1 = 0.400000006f;
    w->height1 = 0.800000012f;
    w->tex_w1 = 128.0f;
    w->tex_h1 = 64.0f;
    w->tx1 = 0x20;
    w->ty1 = 0x10;
    w->tw1 = 0x10;
    w->th1 = 0x10;
    for (part = 0; part < 128; part++) {
        w->prog2[part] = ((s32)(part * -0x4000)) / 128;
        w->laps2[part] = 0;
    }
    w->col1[0] = 0x60;
    w->col1[1] = 0x50;
    w->col1[2] = 0x40;
    w->col1[3] = 0x10;
    w->base2 = 0x200;
    w->rate2 = 0x1E;
    w->b65c = 0x152;
    w->spin2 = 0;
    w->radius2 = 12.0f;
    w->height2 = 8.0f;
    w->wobble2 = 3.0f;
    return ret;
}
