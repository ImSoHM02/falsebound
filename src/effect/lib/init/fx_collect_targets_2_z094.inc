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
    model_set_attach_joint(w->a[0], 0, 0x3B);
    model_set_attach_joint(w->a[0], 1, 0x44);
    model_set_attach_joint(w->a[0], 2, 0x3C);
    model_set_attach_joint(w->a[0], 3, 0x45);
    model_set_attach_joint(w->a[0], 4, 0x3D);
    model_set_attach_joint(w->a[0], 5, 0x46);
    model_set_attach_joint(w->a[0], 6, 0x3F);
    model_set_attach_joint(w->a[0], 7, 0x47);
    model_set_attach_joint(w->a[0], 8, 0x40);
    model_set_attach_joint(w->a[0], 9, 0x39);
    model_set_attach_joint(w->a[0], 10, 0x41);
    model_set_attach_joint(w->a[0], 11, 0x3A);
    for (j = 0; j < w->nb; j++) {
        model_set_attach_joint(w->b[j], 0, 1);
    }
    return 0;
}
