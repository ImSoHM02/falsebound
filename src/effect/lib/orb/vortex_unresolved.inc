/*
 * Parameters (the defaults are b078's): VXU_INIT the start of the vortex, VXU_T1..VXU_T3 the frames of its stage steps.
 */
#ifndef VXU_INIT
#define VXU_INIT fx_vortex_init
#endif
#ifndef VXU_T1
#define VXU_T1 0x14
#define VXU_T2 0x32
#define VXU_T3 0x96
#endif

/*
 * The effect function of the vortex modules: the controller with the two end points, the vortex (fx_vortex_update,
 * work area at +0x30C) and a second part (the funnel's fx_fn_init2 start state at +0x870) that is started and
 * restarted but never drawn. The vortex runs from frame 0x14. Its travel starts at frame VXU_T1, its rings at VXU_T2,
 * it fades out from VXU_T3. The effect ends after 0x190 frames or when the vortex is done.
 */
typedef struct FxVortexMainWork {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x30C */ FxVortexWork vortex;
    /* 0x870 */ FxFnInit2Work funnel;
} FxVortexMainWork;

s32 _unresolved(FxVortexMainWork* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block before this function's own literals
     * (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxVortexWork* t1 = &w->vortex;
    FxFnInit2Work* t2 = (FxFnInit2Work*)(t1 + 1);
    Vec dir;
    s32 a;
    s32 b;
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
        fx_set_target_joints(1, 1);
        ret = VXU_INIT(&w->ctl, cmd, t1);
        if (ret == 0) {
            return fx_fn_init2(&w->ctl, cmd, t2);
        }
        return ret;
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
    if (w->ctl.frame >= 0x14) {
        fx_vortex_update(&w->ctl, cmd, t1);
    }
    if (w->ctl.frame >= VXU_T1 && t1->stage1 < 1) {
        t1->stage1 = 1;
    }
    if (w->ctl.frame >= VXU_T2 && t1->stage < 1) {
        t1->stage = 1;
    }
    if (w->ctl.frame >= VXU_T3 && t1->stage < FX_STAGE_END) {
        t1->stage = FX_STAGE_END;
    }
    if (w->ctl.frame >= 0x14 && t2->stage < 1) {
        t2->stage = 1;
    }
    if (w->ctl.frame >= 0x37 && t2->stage < 2) {
        fx_fn_init2b(&w->ctl, cmd, t2);
        t2->stage = 2;
    }
    if (w->ctl.frame >= 0x8C && t2->stage < FX_STAGE_END) {
        t2->stage = FX_STAGE_END;
    }
    if (t1->stage == FX_STAGE_DONE) {
        w->ctl.done = FX_STAGE_DONE;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame > 0x190) {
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
