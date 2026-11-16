/*
 * Parameters of the spire modules (b025 family): SPIRE_INIT and SPIRE_UPD (the module's init and update bodies),
 * SPIRE_T_S2, SPIRE_T_S3, SPIRE_T_S4, SPIRE_T_S5, SPIRE_T_FADE and SPIRE_T_OVER (the frames at which the stage is
 * pushed to 2, 3, 4, 5, 0xFFFF and 0x10000), SPIRE_T_END (the frame at which the effect ends). The stage is pushed to 1
 * and the update starts at frame 10 in every module.
 */
/*
 * The effect function of the spire modules: the controller with the two end points and the spire's work area
 * (FxSpire, +0x30C). The start runs the init and, when it works, resets the controller and marks the first
 * attachment point (twice) of the first target mask and the first of the second. Each frame updates the end points,
 * runs the spire from frame 10 and pushes the stage on at fixed frames; at stage 0x10000 the effect ends.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxSpire* w = (FxSpire*)(ctl + 1);
    Vec dir;
    s32 ha;
    s32 hb;
    s32 ret;

    if (cmd >= 0) {
        ret = SPIRE_INIT(ctl, cmd, w);
        if (ret == 0) {
            ctl->done = 0;
            ctl->running = 0;
            ctl->frame = 0;
            ctl->t = 0;
            ctl->scale.x = 1.0f;
            ctl->scale.y = 1.0f;
            ctl->scale.z = 1.0f;
            ctl->rx = 0;
            ctl->ry = 0;
            ctl->rz = 0;
            fx_set_target_joints2(1, 1, 1);
            return 0;
        }
    } else {
        ctl->running = 0;
        cam_copy_view_mtx(ctl->view);
        cam_get_billboard_mtx(ctl->base);
        ha = effect_get_arg_c();
        hb = effect_get_arg_b();
        battle_model_attach_pos(ha, 0, &ctl->src);
        battle_model_attach_pos(hb, 0, &ctl->p2);
        PSVECSubtract(&ctl->p2, &ctl->src, &ctl->dir);
        if (ctl->frame == 0) {
            ctl->mid0 = ctl->src;
            ctl->dst = ctl->p2;
            ctl->dir0 = ctl->dir;
        }
        dir = ctl->dir;
        ctl->dirs.x = dir.x * (f32)ctl->t / 65536.0f;
        ctl->dirs.y = dir.y * (f32)ctl->t / 65536.0f;
        ctl->dirs.z = dir.z * (f32)ctl->t / 65536.0f;
        if (ctl->frame >= 10 && w->stage < FX_STAGE_DONE) {
            SPIRE_UPD(ctl, cmd, w);
        }
        if (ctl->frame >= 10 && w->stage < 1) {
            w->stage = 1;
        }
        if (ctl->frame >= SPIRE_T_S2 && w->stage < 2) {
            w->stage = 2;
        }
        if (ctl->frame >= SPIRE_T_S3 && w->stage < 3) {
            w->stage = 3;
        }
        if (ctl->frame >= SPIRE_T_S4 && w->stage < 4) {
            w->stage = 4;
        }
        if (ctl->frame >= SPIRE_T_S5 && w->stage < 5) {
            w->stage = 5;
        }
        if (ctl->frame >= SPIRE_T_FADE && w->stage < FX_STAGE_END) {
            w->stage = FX_STAGE_END;
        }
        if (ctl->frame >= SPIRE_T_OVER && w->stage < FX_STAGE_DONE) {
            w->stage = FX_STAGE_DONE;
            ctl->running = 0;
        }
        if (w->stage == FX_STAGE_DONE) {
            ctl->done = FX_STAGE_DONE;
        }
        ctl->frame++;
        ctl->frame = ctl->frame % 0x1000000;
        if (ctl->frame >= SPIRE_T_END) {
            return EFFECT_RESULT_DONE;
        }
        if (ctl->running != 0) {
            return EFFECT_RESULT_HIT_HOLD;
        }
        ret = EFFECT_RESULT_DONE;
        if (ctl->done != FX_STAGE_DONE) {
            ret = 0;
        }
    }
    return ret;
}
