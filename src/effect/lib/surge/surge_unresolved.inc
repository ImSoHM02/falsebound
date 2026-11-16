/*
 * Parameters: SRG_INIT (the module's init body), SRG_ATT_A and SRG_ATT_B (attachment ids of the first target's points 0
 * and 1), SRG_T_RUN, SRG_T_CLOSE, SRG_T_FADE (frames at which the effect starts running and its stage is pushed to
 * 0xFFFE and 0xFFFF), SRG_END (the last frame), SRG_CLOSE_LT (optional: the stage below which SRG_T_CLOSE pushes it to
 * 0xFFFE; default 0xFFFE).
 */
#ifndef SRG_CLOSE_LT
#define SRG_CLOSE_LT 0xFFFE
#endif
/*
 * The effect function of the surge modules (b129, b132): the controller with the two end points and one work area
 * (FxSurgeWork, +0x30C). The start saves the camera's eye and interest and runs the init. Each frame takes the end
 * points and the streak's two attachment points, runs the effect from frame SRG_T_RUN until it is over, pushes the
 * stage on at fixed frames and writes the saved camera back until the effect is over. It ends after SRG_END frames.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block before this function's own literals
     * (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxSurgeWork* w = (FxSurgeWork*)(ctl + 1);
    Vec dir;
    s32 ha;
    s32 hb;
    s32 ret;

    if (cmd >= 0) {
        cam_get_eye(0, &w->cam_eye);
        cam_get_interest(0, &w->cam_at);
        SRG_INIT(ctl, cmd, w);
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
        fx_set_target_joints2(SRG_ATT_A, SRG_ATT_B, 1);
        return 0;
    }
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
    battle_model_attach_pos(ha, 0, &w->sb);
    battle_model_attach_pos(ha, 1, &w->sa);
    if (ctl->frame >= SRG_T_RUN && w->stage < FX_STAGE_DONE) {
        fx_surge_step(ctl, cmd, w);
    }
    if (ctl->frame >= SRG_T_CLOSE && w->stage < SRG_CLOSE_LT) {
        w->stage = FX_STAGE_CLOSE;
    }
    if (ctl->frame >= SRG_T_FADE && w->stage < FX_STAGE_END) {
        w->stage = FX_STAGE_END;
    }
    if (w->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
    } else {
        cam_set_eye(0, &w->cam_eye);
        cam_set_interest(0, &w->cam_at);
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= SRG_END) {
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
