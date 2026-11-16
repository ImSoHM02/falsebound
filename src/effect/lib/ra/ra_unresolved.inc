/*
 * The effect function of The Winged Dragon of Ra's special attacks (z164, z182; the two modules differ only in the
 * bodies' constants): the controller (FxOrb64Ctl, 0x30C bytes) is followed by the path funnel (FxFnPWork_z164, 0x228
 * bytes), the second part (FxFnUpd2Work_ra, +0x228, 0x14DC bytes) and the 256 sparks (FxRaSparkWork, +0x1704). The
 * start collects the targets and starts the three parts (each only while the previous ones succeeded). Each frame
 * takes the first target's attachment points (0 as the source, 1 for the second part's second origin, 1..5 for the
 * sparks) and the second mask's points as the funnel's path, runs the funnel, the sparks and the second part, and
 * pushes the stages with the frame number (the second part restarts at frame 0x94). It stops after 0x118 frames or
 * when the funnel is over.
 */
/* The starts follow _unresolved in .init: no prototype above the module's .init pragma (it would put them in .text). */
static s32 fx_fnp_init_ra(FxOrb64Ctl* ctl, s32 cmd, struct FxFnPInitWork_ra* w);
static s32 fx_fn_init2_ra(void* unused0, s32 unused1, struct FxFnInit2Work_ra* w);

s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec zero = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxFnPWork_z164* fw = (FxFnPWork_z164*)(ctl + 1);
    FxFnUpd2Work_ra* bw = (FxFnUpd2Work_ra*)((u8*)fw + 0x228);
    FxRaSparkWork* cw = (FxRaSparkWork*)((u8*)bw + 0x14DC);
    Vec dir;
    s32 i;
    s32 j;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_collect_targets_2_z164(arg, cmd);
        if (ret == 0) {
            ret = fx_fnp_init_ra(ctl, cmd, (struct FxFnPInitWork_ra*)fw);
        }
        if (ret == 0) {
            ret = fx_fn_init2_ra(ctl, cmd, (struct FxFnInit2Work_ra*)bw);
        }
        if (ret == 0) {
            ret = fx_ra_sparks_init((FxWaveCtl*)ctl, cmd, cw);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
    model_get_attach_pos(ctl->a[0], 1, &bw->src2);
    for (i = 0; i < 5; i++) {
        model_get_attach_pos(ctl->a[0], i + 1, &cw->pts5[i]);
    }
    for (j = 0; j < ctl->nb; j++) {
        model_get_attach_pos(ctl->b[j], 0, &fw->path[j]);
    }
    PSVECSubtract(&ctl->p2, &ctl->src, &ctl->dir);
    if (ctl->frame == 0) {
        ctl->src0 = ctl->src;
        ctl->p20 = ctl->p2;
        ctl->dir0 = ctl->dir;
    }
    dir = ctl->dir;
    ctl->dirs.x = dir.x * (f32)ctl->t / 65536.0f;
    ctl->dirs.y = dir.y * (f32)ctl->t / 65536.0f;
    ctl->dirs.z = dir.z * (f32)ctl->t / 65536.0f;
    if (ctl->frame >= 0) {
        fx_fnp_update_z164(ctl, cmd, fw);
    }
    ctl->p20 = fw->b;
    if (ctl->frame >= 0) {
        fx_ra_sparks_update((FxWaveCtl*)ctl, cmd, cw);
    }
    if (ctl->frame >= 0) {
        fx_fn_update2_ra((FxWaveCtl*)ctl, cmd, bw);
    }
    if (ctl->frame >= 0x1E && bw->stage < 1) {
        bw->stage = 1;
    }
    if (ctl->frame >= 0x28 && fw->stage < 2) {
        fw->stage = 2;
    }
    if (ctl->frame >= 0x8C && fw->stage < 4) {
        fw->stage = 4;
    }
    if (ctl->frame >= 0x94 && bw->stage < 2) {
        fx_fn_init2_ra(ctl, cmd, (struct FxFnInit2Work_ra*)bw);
        bw->stage = 2;
    }
    if (ctl->frame >= 0xA0 && fw->moving == 0) {
        fw->moving = 1;
    }
    if (ctl->frame >= 0xE6 && fw->stage < FX_STAGE_CLOSE_EARLY) {
        fw->stage = FX_STAGE_CLOSE_EARLY;
        cw->stage = FX_STAGE_END;
    }
    if (ctl->frame >= 0xF0 && fw->stage < FX_STAGE_CLOSE) {
        fw->stage = FX_STAGE_CLOSE;
    }
    if (ctl->frame >= 0xFA && fw->stage < FX_STAGE_END) {
        fw->stage = FX_STAGE_END;
    }
    if (ctl->frame >= 0x104 && bw->stage < FX_STAGE_END) {
        bw->stage = FX_STAGE_END;
    }
    if (ctl->frame >= 0x10E) {
        ctl->running = 0;
    }
    if (fw->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame > 0x118) {
        return EFFECT_RESULT_DONE;
    }
    if (ctl->running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (ctl->done != FX_STAGE_DONE) {
        ret = 0;
    }
    return ret;
}
