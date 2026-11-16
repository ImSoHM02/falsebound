/*
 * The effect function of the chain modules (b001, b003, b127): the controller with the two end points, the chain
 * effect's work area (FxChainTop, 0x2A50 bytes at +0x30C) and the orb rings' work area that follows it. The
 * module defines CH_INIT and CH_ORB_INIT (its two init bodies; the orbs are only set up when the chain's loads
 * of its textures worked), CH_TEX (the model texture slot asked for), CH_O_START and CH_C_START (first frame of
 * the orb and chain steps), CH_O_END (the frame at which the orbs are told to stop), CH_ON (the frame at which
 * the first chain starts to grow), CH_S5, CH_SA and CH_SB (the frames at which the chain jumps to stage 5, 0xFFFE
 * and 0xFFFF) and CH_END (the frame at which the effect ends). Each module's constants differ, the code is the
 * same. Optional: CH_TEX3 (three slots of the first target asked for instead of CH_TEX: b003, b013),
 * CH_LOCALS and CH_POS (extra locals and the statements that move the source point once the direction is
 * derived), CH_ONS (the statements that start the chains), CH_INIT_PRE (statements before the init), CH_AFTER_STEP
 * (statements after the chain step), CH_DONE_ELSE (`else { ... }` of the test for the end stage) and CH_TOP (the
 * chain's work type, default FxChainTop; b006 and b013 have FxChain8Top and no CH_ONS).
 */
#ifndef CH_TOP
#define CH_TOP FxChainTop
#endif
#ifndef CH_LOCALS
#define CH_LOCALS
#endif
#ifndef CH_POS
#define CH_POS
#endif
#ifndef CH_INIT_PRE
#define CH_INIT_PRE
#endif
#ifndef CH_AFTER_STEP
#define CH_AFTER_STEP
#endif
#ifndef CH_DONE_ELSE
#define CH_DONE_ELSE
#endif
#ifndef CH_ONS
#define CH_ONS \
    if (w->ctl.frame >= CH_ON && c->on[0] == 0) { \
        c->on[0] = 1; \
    }
#endif

typedef struct FxChWork {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x30C */ CH_TOP chain;
} FxChWork;

s32 _unresolved(FxChWork* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    CH_TOP* c = &w->chain;
    FxOrbSet* o = (FxOrbSet*)(c + 1);
    CH_LOCALS
    Vec dir;
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        CH_INIT_PRE
        if (CH_INIT(&w->ctl, cmd, c) == 0) {
            CH_ORB_INIT(&w->ctl, cmd, (void*)o);
        }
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
#ifdef CH_TEX3
        fx_set_target_joints3(CH_TEX3, 1);
#else
        fx_set_target_joints(CH_TEX, 1);
#endif
        return 0;
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
    battle_model_attach_pos(t0, 0, &w->ctl.src);
    battle_model_attach_pos(t1, 0, &w->ctl.p2);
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
    CH_POS
    if (w->ctl.frame >= CH_O_START && o->mode < 0x10000) {
        fx_orbs_step((FxOrbView*)w, cmd, o);
    }
    if (w->ctl.frame >= CH_C_START && c->stage < FX_STAGE_DONE) {
        CH_STEP(&w->ctl, cmd, c);
    }
    CH_AFTER_STEP
    if (w->ctl.frame >= CH_O_END && o->mode < 0xFFFF) {
        o->mode = 0xFFFF;
    }
    CH_ONS
    if (w->ctl.frame >= CH_S5 && c->stage < 5) {
        c->stage = 5;
    }
    if (w->ctl.frame >= CH_SA && c->stage < FX_STAGE_CLOSE) {
        c->stage = FX_STAGE_CLOSE;
    }
    if (w->ctl.frame >= CH_SB && c->stage < FX_STAGE_END) {
        c->stage = FX_STAGE_END;
    }
    if (c->stage == FX_STAGE_DONE) {
        w->ctl.done = FX_STAGE_DONE;
    }
    CH_DONE_ELSE
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame >= CH_END) {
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
