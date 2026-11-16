/*
 * Parameters of the screen-ribbon modules (b009, b079): SC9_INIT (the init body), SC9_INIT_CHECK (defined: the start
 * fails when the init does, else its result is ignored), SC9_JOINT (the id of the first attachment point of the first
 * target), SC9_CLOSE_STOPS (defined: the end of the effect also stops it), SC9_T_STEP (the frame at which the step
 * starts), SC9_T1 .. SC9_T4 (the frames at which the stage is pushed to 1, 2, 3 and 0xFFFF), SC9_END (the frame count
 * at which the effect ends).
 */
#ifndef SC9_T_STEP
#define SC9_INIT fx_scr9_init
#define SC9_INIT_CHECK
#define SC9_JOINT 1
#define SC9_CLOSE_STOPS
#define SC9_T_STEP 0xA
#define SC9_T1 0x4B
#define SC9_T2 0x5C
#define SC9_T3 0x87
#define SC9_T4 0x96
#define SC9_END 0x12C
#endif

/*
 * The effect function of the screen-ribbon modules: the controller with the two end points and the work area of
 * fx_scr9_step at +0x30C. The start runs the init and, when it succeeds, sets the controller up and asks the first
 * target for two attachment points (both id 1) and the second for one. Each frame takes both end points, aims the
 * controller's line, runs the step from frame SC9_T_STEP on while the effect is not over, pushes the stage on at
 * fixed frames and closes the effect when the step has finished; it ends at frame SC9_END.
 */
typedef struct FxScr9Main {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x30C */ FxScr9Work top;
} FxScr9Main;

s32 _unresolved(FxScr9Main* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxScr9Work* t = &w->top;
    Vec dir;
    s32 a;
    s32 b;
    s32 ret;

    if (cmd >= 0) {
#ifdef SC9_INIT_CHECK
        ret = SC9_INIT(&w->ctl, cmd, t);
        if (ret == 0) {
#else
        SC9_INIT(&w->ctl, cmd, t);
        {
#endif
            w->ctl.done = 0;
            w->ctl.running = 0;
            w->ctl.frame = 0;
            w->ctl.t = 0;
            w->ctl.scale.x = 1.0f;
            w->ctl.scale.y = 1.0f;
            w->ctl.scale.z = 1.0f;
            w->ctl.rx = 0;
            w->ctl.ry = 0;
            w->ctl.rz = 0;
            fx_set_target_joints2(SC9_JOINT, 1, 1);
#ifdef SC9_INIT_CHECK
            ret = 0;
#else
            return 0;
#endif
        }
#ifdef SC9_INIT_CHECK
        return ret;
#endif
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    a = effect_get_arg_c();
    b = effect_get_arg_b();
    battle_model_attach_pos(a, 0, &w->ctl.src);
    battle_model_attach_pos(b, 0, &w->ctl.p2);
    PSVECSubtract(&w->ctl.p2, &w->ctl.src, &w->ctl.dir);
    if (w->ctl.frame == 0) {
        w->ctl.mid0 = w->ctl.src;
        w->ctl.dst = w->ctl.p2;
        w->ctl.dir0 = w->ctl.dir;
    }
    dir = w->ctl.dir;
    w->ctl.dirs.x = dir.x * (f32)w->ctl.t / 65536.0f;
    w->ctl.dirs.y = dir.y * (f32)w->ctl.t / 65536.0f;
    w->ctl.dirs.z = dir.z * (f32)w->ctl.t / 65536.0f;
    if (w->ctl.frame >= SC9_T_STEP && t->stage < FX_STAGE_DONE) {
        fx_scr9_step(&w->ctl, cmd, t);
    }
    if (w->ctl.frame >= SC9_T1 && t->stage < 1) {
        t->stage = 1;
    }
    if (w->ctl.frame >= SC9_T2 && t->stage < 2) {
        t->stage = 2;
    }
    if (w->ctl.frame >= SC9_T3 && t->stage < 3) {
        t->stage = 3;
    }
    if (w->ctl.frame >= SC9_T4 && t->stage < FX_STAGE_END) {
        t->stage = FX_STAGE_END;
    }
    if (t->stage == FX_STAGE_DONE) {
        w->ctl.done = FX_STAGE_DONE;
#ifdef SC9_CLOSE_STOPS
        w->ctl.running = 0;
#endif
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame >= SC9_END) {
        return EFFECT_RESULT_DONE;
    }
    if (w->ctl.running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (w->ctl.done != FX_STAGE_DONE) {
        ret = 0;
    }
    return ret;
}
