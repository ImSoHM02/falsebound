/*
 * Create-time setup of the Ra effects (z164, z182): fx_collect_targets_2_p1 without the running flag clear and with six
 * start calls for the first model (joint sets 0x23, 0x5F..0x63).
 */
static s32 fx_collect_targets_2_z164(void* arg, s32 cmd)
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
    model_set_attach_joint(w->a[0], 0, 0x23);
    model_set_attach_joint(w->a[0], 1, 0x5F);
    model_set_attach_joint(w->a[0], 2, 0x60);
    model_set_attach_joint(w->a[0], 3, 0x61);
    model_set_attach_joint(w->a[0], 4, 0x62);
    model_set_attach_joint(w->a[0], 5, 0x63);
    for (j = 0; j < w->nb; j++) {
        model_set_attach_joint(w->b[j], 0, 1);
    }
    return 0;
}
