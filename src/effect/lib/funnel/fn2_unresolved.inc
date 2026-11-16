/*
 * The effect function of b002: the funnel of b000 (fn_unresolved.inc) with the first part following a path of three
 * points. The start sets three attachment points of the first target (0x30, 0x38, 0x42) and one of the second, then
 * runs the two inits. Each frame re-asks the target for the three path points (for the first part until stage
 * 0xFFFE, for the second part while the first part's stage is below it) before the two updates run (only while
 * their stage is below 0x10000). The stage steps come at frames 0x14, 0x1E, 0x31, 0x37 (second init), 0x8C,
 * 0x96, 0xA0, 0xAA; the effect closes at 0xAF and ends after 0xC8 frames.
 */
/* The module's own inits are defined after _unresolved (their new literals end the pool). */
struct FxFnInit2R1Work;
struct FxFnInit2bR1Work;
static s32 fx_fn_init2_r1(void* unused0, s32 unused1, struct FxFnInit2R1Work* w);
static s32 fx_fn_init2b_r1(void* unused0, s32 unused1, struct FxFnInit2bR1Work* w);

typedef struct FxFn2MainWork {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x30C */ FxFnUpdbWork top1;
} FxFn2MainWork;

s32 _unresolved(FxFn2MainWork* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxFnUpdbWork* t1 = &w->top1;
    FxFnUpd2bWork* t2 = (FxFnUpd2bWork*)(t1 + 1);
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
        fx_set_target_joints3(0x30, 0x38, 0x42, 1);
        ret = fx_fn_init1_r1(&w->ctl, cmd, (FxFnInit1R1Work*)t1);
        if (ret == 0) {
            return fx_fn_init2_r1(&w->ctl, cmd, (struct FxFnInit2R1Work*)t2);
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
    if (w->ctl.frame >= 0 && t1->stage < FX_STAGE_DONE) {
        if (t1->stage < FX_STAGE_CLOSE) {
            battle_model_attach_pos(src_model, 0, &t1->pts[0]);
            battle_model_attach_pos(src_model, 1, &t1->pts[1]);
            battle_model_attach_pos(src_model, 2, &t1->pts[2]);
        }
        fx_fn_update_r1(&w->ctl, cmd, t1);
    }
    if (w->ctl.frame >= 0 && t2->stage < FX_STAGE_DONE) {
        if (t1->stage < FX_STAGE_CLOSE) {
            battle_model_attach_pos(src_model, 0, &t2->pt[0]);
            battle_model_attach_pos(src_model, 1, &t2->pt[1]);
            battle_model_attach_pos(src_model, 2, &t2->pt[2]);
        }
        fx_fn_update2_r1(&w->ctl, cmd, t2);
    }
    if (w->ctl.frame >= 0x14 && t2->stage < 1) {
        t2->stage = 1;
    }
    if (w->ctl.frame >= 0x1E && t1->stage < 2) {
        t1->stage = 2;
    }
    if (w->ctl.frame >= 0x31 && t1->stage < 4) {
        t1->stage = 4;
    }
    if (w->ctl.frame >= 0x37 && t2->stage < 2) {
        fx_fn_init2b_r1(&w->ctl, cmd, (struct FxFnInit2bR1Work*)t2);
        t2->stage = 2;
    }
    if (w->ctl.frame >= 0x8C && t1->stage < FX_STAGE_CLOSE_EARLY) {
        t1->stage = FX_STAGE_CLOSE_EARLY;
    }
    if (w->ctl.frame >= 0x96 && t1->stage < FX_STAGE_CLOSE) {
        t1->stage = FX_STAGE_CLOSE;
    }
    if (w->ctl.frame >= 0xA0 && t1->stage < FX_STAGE_END) {
        t1->stage = FX_STAGE_END;
    }
    if (w->ctl.frame >= 0xAA && t2->stage < FX_STAGE_END) {
        t2->stage = FX_STAGE_END;
    }
    if (w->ctl.frame >= 0xAF) {
        w->ctl.running = 0;
    }
    if (t1->stage == FX_STAGE_DONE) {
        w->ctl.done = FX_STAGE_DONE;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame > 0xC8) {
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
