/*
 * Start state of the trail work area of the wave-ring effects: 128 trails spread round the ring (the spread per
 * trail is FXTI_SPREAD / 128 of progress), with the ring constants of the module. The module defines
 * FXTI_NAME, FXTI_SPREAD, FXTI_BASE, FXTI_SPEED, FXTI_RADIUS, FXTI_WIDTH, FXTI_K32C, FXTI_STEP, FXTI_COL_A (three
 * bytes) and FXTI_COL_B before including this file (each module's constants differ, the code is the same).
 * FXTI_ALPHA (both trail alphas) defaults to 0xFF; b021 has 0x80.
 */
#ifndef FXTI_ALPHA
#define FXTI_ALPHA 0xFF
#endif
static s32 FXTI_NAME(void* unused0, s32 unused1, FxTrailWork* w)
{
    u32 u;
    s32 spread = FXTI_SPREAD;
    s32 step = -spread;
    s32 ret;

    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0x26);
    ret = w->tex ? 0 : EFFECT_RESULT_DONE;
    w->tick = 0;
    w->flag18 = 1;
    w->mode = 0;
    for (u = 0; u < 128; u++) {
        w->prog[u] = (s32)(u * step) / 128;
        w->laps[u] = 0;
    }
    w->base = FXTI_BASE;
    w->speed = FXTI_SPEED;
    w->radius = FXTI_RADIUS;
    w->width = FXTI_WIDTH;
    w->k32c = FXTI_K32C;
    w->step = FXTI_STEP;
    w->height = 0.0f;
    w->height = 0.0f;
    w->h338[0] = 0x20;
    w->h338[1] = 0x20;
    w->h338[2] = 0;
    w->h338[3] = 0;
    w->h338[4] = 0x20;
    w->h338[5] = 0x20;
    w->col_a[0] = FXTI_COL_A0;
    w->col_a[1] = FXTI_COL_A1;
    w->col_a[2] = FXTI_COL_A2;
    w->alpha = FXTI_ALPHA;
    w->col_b[0] = FXTI_COL_B0;
    w->col_b[1] = FXTI_COL_B1;
    w->col_b[2] = FXTI_COL_B2;
    w->alpha_b = FXTI_ALPHA;
    return ret;
}
#undef FXTI_ALPHA
