/* Retargeted from fx_collect_targets_n2_r1 (same code at other offsets and constants). */
/* Retargeted from fx_collect_targets_n2 (same code at other offsets and constants). */
/*
 * Create-time setup of the effects that animate battle models: clears the
 * frame counter and the effect's scalars (three scales of 1.0), then lists
 * the model slots of the two target masks the effect was started with (the
 * arguments published by fn_800A8684 / fn_800A86A4) and tells each of them
 * to use the joint set 0 (fn_80095844 with value 1). Returns 0. This variant does not clear the running flag, and the
 * first model starts with another value.
 */
static s32 fx_collect_targets_n2_n1(FxTargets* w)
{
    s32 mask_a;
    s32 mask_b;
    s32 side;
    s32 mon;
    s32* q;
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
    mask_a = fn_800A8684();
    mask_b = fn_800A86A4();
    q = (s32*)w;
    while (fn_800AE47C(&mask_a, &side, &mon) != 0) {
        *++q = fn_800AE52C(side, mon);
    }
    q = (s32*)w;
    j = 0;
    while (fn_800AE47C(&mask_b, &side, &mon) != 0) {
        q[7] = fn_800AE52C(side, mon);
        q++;
        j++;
    }
    w->nb = j;
    fn_80095844(w->a[0], 0, 0x30);
    fn_80095844(w->a[0], 1, 0x38);
    q = (s32*)w;
    j = 0;
    while (j < w->nb) {
        fn_80095844(q[7], 0, 1);
        q++;
        j++;
    }
    return 0;
}
