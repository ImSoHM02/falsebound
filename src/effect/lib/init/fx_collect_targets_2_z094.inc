/*
 * Create-time setup of z094: fx_collect_targets_2_z164 with twelve start calls for the first model (joint sets 0x3B,
 * 0x44, 0x3C, 0x45, 0x3D, 0x46, 0x3F, 0x47, 0x40, 0x39, 0x41, 0x3A: the twelve shots' start points).
 */
static s32 fx_collect_targets_2_z094(void* arg, s32 cmd)
{
    FxTargets* w = (FxTargets*)arg;
    s32 mask_a;
    s32 mask_b;
    s32 side;
    s32 mon;
    s32 i;
    s32 j;

    w->finished = 0;
    w->frame = 0;
    w->spread = 0;
    w->scale[0] = 1.0f;
    w->scale[1] = 1.0f;
    w->scale[2] = 1.0f;
    w->v224[0] = 0;
    w->v224[1] = 0;
    w->v224[2] = 0;
    mask_a = effect_get_arg_c();
    mask_b = effect_get_arg_b();
    i = 0;
    while (fn_800AE47C(&mask_a, &side, &mon) != 0) {
        w->a[i] = fn_800AE52C(side, mon);
        i++;
    }
    j = 0;
    while (fn_800AE47C(&mask_b, &side, &mon) != 0) {
        w->b[j] = fn_800AE52C(side, mon);
        j++;
    }
    w->nb = j;
    fn_80095844(w->a[0], 0, 0x3B);
    fn_80095844(w->a[0], 1, 0x44);
    fn_80095844(w->a[0], 2, 0x3C);
    fn_80095844(w->a[0], 3, 0x45);
    fn_80095844(w->a[0], 4, 0x3D);
    fn_80095844(w->a[0], 5, 0x46);
    fn_80095844(w->a[0], 6, 0x3F);
    fn_80095844(w->a[0], 7, 0x47);
    fn_80095844(w->a[0], 8, 0x40);
    fn_80095844(w->a[0], 9, 0x39);
    fn_80095844(w->a[0], 10, 0x41);
    fn_80095844(w->a[0], 11, 0x3A);
    for (j = 0; j < w->nb; j++) {
        fn_80095844(w->b[j], 0, 1);
    }
    return 0;
}
