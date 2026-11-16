/*
 * Parameters (all optional, the defaults are b000's): FNU_SND the sound/effect id of the first end point,
 * FNU_T1..FNU_T9 the frames of the stage steps, FNU_END the last frame, FNU_INIT1/FNU_INIT2/FNU_INIT2B the init bodies
 * of the module.
 */
#ifndef FNU_SND
#define FNU_SND 0x56
#endif
#ifndef FNU_T1
#define FNU_T1 0x14
#define FNU_T2 0x1E
#define FNU_T3 0x31
#define FNU_T4 0x37
#define FNU_T5 0x6E
#define FNU_T6 0x78
#define FNU_T7 0x82
#define FNU_T8 0x8C
#define FNU_T9 0x91
#define FNU_END 0xB4
#endif
#ifndef FNU_INIT1
#define FNU_INIT1 fx_fn_init1
#define FNU_INIT2 fx_fn_init2
#define FNU_INIT2B fx_fn_init2b
#endif

/*
 * The effect function of the funnel modules b000, b172 and b173: the controller with the two end points, the
 * first part of the effect (fx_fn_update, work area at +0x30C) and the second part (fx_fn_update2, +0x4C8). The
 * start runs the first init and, when it succeeds, the second one. Each frame takes both end points, advances the
 * two parts and their stages with the frame (the second part restarts at frame 0x37) and closes the effect at
 * frame 0x91. It ends after 0xB4 frames.
 */
typedef struct FxFnMainWork {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x30C */ FxFnUpdWork top1;
} FxFnMainWork;

s32 _unresolved(FxFnMainWork* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxFnUpdWork* t1 = &w->top1;
    FxFnUpd2Work* t2 = (FxFnUpd2Work*)(t1 + 1);
    Vec dir;
    s32 src_model;
    s32 dst_model;
    s32 ret;

    if (cmd >= 0) {
        w->ctl.done = 0;
        w->ctl.frame = 0;
        w->ctl.t = 0;
        w->ctl.scale.x = 1.0f;
        w->ctl.scale.y = 1.0f;
        w->ctl.scale.z = 1.0f;
        w->ctl.rx = 0;
        w->ctl.ry = 0;
        w->ctl.rz = 0;
        fx_set_target_joints(FNU_SND, 1);
        ret = FNU_INIT1(&w->ctl, cmd, (struct FxFnInit1Work*)t1);
        if (ret == 0) {
            return FNU_INIT2(&w->ctl, cmd, (struct FxFnInit2Work*)t2);
        }
        return ret;
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    src_model = effect_get_arg_c();
    dst_model = effect_get_arg_b();
    battle_model_attach_pos(src_model, 0, &w->ctl.src);
    battle_model_attach_pos(dst_model, 0, &w->ctl.p2);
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
    if (w->ctl.frame >= 0) {
        fx_fn_update(&w->ctl, cmd, t1);
    }
    if (w->ctl.frame >= 0) {
        fx_fn_update2(&w->ctl, cmd, t2);
    }
    if (w->ctl.frame >= FNU_T1 && t2->stage < 1) {
        t2->stage = 1;
    }
    if (w->ctl.frame >= FNU_T2 && t1->stage < 2) {
        t1->stage = 2;
    }
    if (w->ctl.frame >= FNU_T3 && t1->stage < 4) {
        t1->stage = 4;
    }
    if (w->ctl.frame >= FNU_T4 && t2->stage < 2) {
        FNU_INIT2B(&w->ctl, cmd, (struct FxFnInit2Work*)t2);
        t2->stage = 2;
    }
    if (w->ctl.frame >= FNU_T5 && t1->stage < FX_STAGE_CLOSE_EARLY) {
        t1->stage = FX_STAGE_CLOSE_EARLY;
    }
    if (w->ctl.frame >= FNU_T6 && t1->stage < FX_STAGE_CLOSE) {
        t1->stage = FX_STAGE_CLOSE;
    }
    if (w->ctl.frame >= FNU_T7 && t1->stage < FX_STAGE_END) {
        t1->stage = FX_STAGE_END;
    }
    if (w->ctl.frame >= FNU_T8 && t2->stage < FX_STAGE_END) {
        t2->stage = FX_STAGE_END;
    }
    if (w->ctl.frame >= FNU_T9) {
        w->ctl.running = 0;
    }
    if (t1->stage == FX_STAGE_DONE) {
        w->ctl.done = FX_STAGE_DONE;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame > FNU_END) {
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
