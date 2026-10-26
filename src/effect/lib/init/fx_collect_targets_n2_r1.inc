/* Retargeted from fx_collect_targets_n2 (same code at other offsets and constants). */
/*
 * Create-time setup of the effects that animate battle models: clears the
 * frame counter and the effect's scalars (three scales of 1.0), then lists
 * the model slots of the two target masks the effect was started with (the
 * arguments published by effect_get_arg_c / effect_get_arg_b) and tells each of them
 * to use the joint set 0 (model_set_attach_joint with value 1). Returns 0. This variant does not clear the running flag, and the
 * first model starts with another value. `cmd` is unused (z154's call passes it: the start keeps r4 live).
 */
static s32 fx_collect_targets_n2_r1(void* arg, s32 cmd)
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
    while (battle_mask_pop(&mask_a, &side, &mon) != 0) {
        w->a[i] = battle_mon_model_slot(side, mon);
        i++;
    }
    j = 0;
    while (battle_mask_pop(&mask_b, &side, &mon) != 0) {
        w->b[j] = battle_mon_model_slot(side, mon);
        j++;
    }
    w->nb = j;
    model_set_attach_joint(w->a[0], 0, 0x37);
    model_set_attach_joint(w->a[0], 1, 0x38);
    for (j = 0; j < w->nb; j++) {
        model_set_attach_joint(w->b[j], 0, 1);
    }
    return 0;
}
