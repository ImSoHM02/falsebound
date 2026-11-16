/*
 * Parameters of the stream burst modules: STR_INIT (the module's init body), STR_TEX (the effect id that is asked
 * of the model of the first target) and STR_T3, STR_T4, STR_T5, STR_TA, STR_TB, STR_TEND (the frames at which the
 * stage is pushed to 3, 4, 5, 0xFFFE, 0xFFFF and 0x10000).
 */
#ifndef STR_INIT
#define STR_INIT fx_streams_init
#define STR_TEX 0x59
#define STR_T3 0x26
#define STR_T4 0x28
#define STR_T5 0x41
#define STR_TA 0x64
#define STR_TB 0x87
#define STR_TEND 0xAA
#endif

/*
 * The effect function of the stream burst modules (b099, b100 and their library mates): the controller with the two
 * end points (taken from the attachment points of the two targets) and the effect's work area at +0x30C. The
 * start runs the init and, when it works, clears the controller and asks the first target's model for its effect
 * (STR_TEX) and the second for effect 1. Each frame it updates the end points and their difference, takes the
 * third attachment point of the first target for the streams S, runs the update from frame 10 and pushes the stage on
 * at fixed frames; the effect ends at frame 0x12C, or when the stage reaches 0x10000.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxStreamsWork* w = (FxStreamsWork*)(ctl + 1);
    Vec dir;
    s32 a;
    s32 b;
    s32 ret;

    if (cmd >= 0) {
        ret = STR_INIT(ctl, cmd, w);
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
            fx_set_target_joints3(STR_TEX, STR_TEX, 1, 1);
            /* a literal 0 on this path (not the saved result), while a failed init returns
               its own value through the shared epilogue */
            ret = 0;
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    a = effect_get_arg_c();
    b = effect_get_arg_b();
    battle_model_attach_pos(a, 0, &ctl->src);
    battle_model_attach_pos(b, 0, &ctl->p2);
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
    battle_model_attach_pos(a, 2, &w->org_s);
    if (ctl->frame >= 10 && w->stage < FX_STAGE_DONE) {
        fx_streams_update(ctl, cmd, w);
    }
    if (ctl->frame >= 10 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= STR_T3 && w->stage < 3) {
        w->stage = 3;
    }
    if (ctl->frame >= STR_T4 && w->stage < 4) {
        w->stage = 4;
    }
    if (ctl->frame >= STR_T5 && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= STR_TA && w->stage < FX_STAGE_CLOSE) {
        w->stage = FX_STAGE_CLOSE;
    }
    if (ctl->frame >= STR_TB && w->stage < FX_STAGE_END) {
        w->stage = FX_STAGE_END;
    }
    if (ctl->frame >= STR_TEND && w->stage < FX_STAGE_DONE) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
    if (w->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 0x12C) {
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
