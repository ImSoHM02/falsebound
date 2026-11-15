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
    /* 0x00C */ s32 w0c;
    /* 0x010 */ s32 w10;
    /* 0x014 */ s32 w14;
    /* 0x018 */ u8 pad18[0xC];
    /* 0x024 */ s32 prog1[128];
    /* 0x224 */ s16 laps1[128];
    /* 0x324 */ s32 a324;
    /* 0x328 */ s32 a328;
    /* 0x32C */ s32 a32c;
    /* 0x330 */ s32 a330;
    /* 0x334 */ f32 f334;
    /* 0x338 */ f32 f338;
    /* 0x33C */ f32 f33c;
    /* 0x340 */ u8 col0[4];
    /* 0x344 */ f32 f344;
    /* 0x348 */ f32 f348;
    /* 0x34C */ s16 h34c;
    /* 0x34E */ s16 h34e;
    /* 0x350 */ s16 h350;
    /* 0x352 */ s16 h352;
    /* 0x354 */ s32 prog2[128];
    /* 0x554 */ s16 laps2[128];
    /* 0x654 */ s32 b654;
    /* 0x658 */ s32 b658;
    /* 0x65C */ s32 b65c;
    /* 0x660 */ s32 b660;
    /* 0x664 */ f32 f664;
    /* 0x668 */ f32 f668;
    /* 0x66C */ f32 f66c;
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
    w->w0c = 0;
    w->w10 = 0;
    w->w14 = 0;
    for (part = 0; part < 128; part++) {
        w->prog1[part] = ((s32)(part * -0x4000)) / 128;
        w->laps1[part] = 0;
    }
    w->col0[0] = 0x80;
    w->col0[1] = 0x80;
    w->col0[2] = 0x80;
    w->col0[3] = 0x80;
    w->a324 = 0x200;
    w->a328 = 0x1E;
    w->a32c = 0x152;
    w->a330 = 0x200;
    w->f334 = 24.0f;
    w->f338 = 0.400000006f;
    w->f33c = 0.800000012f;
    w->f344 = 128.0f;
    w->f348 = 64.0f;
    w->h34c = 0x20;
    w->h34e = 0x10;
    w->h350 = 0x10;
    w->h352 = 0x10;
    for (part = 0; part < 128; part++) {
        w->prog2[part] = ((s32)(part * -0x4000)) / 128;
        w->laps2[part] = 0;
    }
    w->col1[0] = 0x60;
    w->col1[1] = 0x50;
    w->col1[2] = 0x40;
    w->col1[3] = 0x10;
    w->b654 = 0x200;
    w->b658 = 0x1E;
    w->b65c = 0x152;
    w->b660 = 0;
    w->f664 = 12.0f;
    w->f66c = 8.0f;
    w->f668 = 3.0f;
    return ret;
}
