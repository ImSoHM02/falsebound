/*
 * Parameters: VZU_WORK the work type of the vortex (+0x30C), VZU_INIT / VZU_UPDATE its start and frame bodies.
 *
 * The effect function of z121 and z069: the controller (FxOrb64Ctl), the travelling vortex (+0x30C) and the
 * ten-part effect of fx_ten_init right behind it, which is started and never run. The start collects the targets,
 * runs fx_ten_init and the vortex start. Each frame takes the attachment point of the first target mask and, on the
 * first frame, of every model of the second mask (the chain the vortex walks), runs the vortex while it is not done
 * and pushes its stages at fixed frames (rings from 0x14, their spread from 0x32, the travel phase from 0x46, the
 * walk along the targets from 0x96, the closing stages at 0xDC and 0xF0); it finishes when the vortex is done and
 * gives up after 300 frames.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    VZU_WORK* w;
    FxTenWork* ten;
    Vec dir;
    s32 i;
    s32 ret;

    w = (VZU_WORK*)(ctl + 1);
    ten = (FxTenWork*)(w + 1);
    if (cmd >= 0) {
        ret = fx_collect_targets((FxTargets*)ctl);
        if (ret == 0) {
            ret = fx_ten_init(ctl, cmd, ten);
        }
        if (ret == 0) {
            ret = VZU_INIT((FxWaveCtl*)ctl, cmd, w);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
    if (ctl->frame == 0) {
        for (i = 0; i < ctl->nb; i++) {
            model_get_attach_pos(ctl->b[i], 0, &w->tgt[i]);
        }
    }
    model_get_attach_pos(ctl->b[0], 0, &ctl->p2);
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
    if (ctl->frame >= 0 && w->stage < FX_STAGE_DONE) {
        VZU_UPDATE(ctl, cmd, w);
    }
    if (ctl->frame >= 0x14 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 0x32 && w->stage < 2) {
        w->stage = 2;
    }
    if (ctl->frame >= 0x46 && w->stage1 < 1) {
        w->stage1 = 1;
    }
    if (ctl->frame >= 0x96 && w->moving < 1) {
        w->moving = 1;
    }
    if (ctl->frame >= 0xDC && w->stage < FX_STAGE_CLOSE) {
        w->stage = FX_STAGE_CLOSE;
    }
    if (ctl->frame >= 0xF0 && w->stage < FX_STAGE_END) {
        w->stage = FX_STAGE_END;
    }
    if (w->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
        ctl->running = 0;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 300) {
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
