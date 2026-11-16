/*
 * Parameters of the support and healing auras (z261, z273): SUP_WORK the work area's type, SUP_INIT / SUP_UPDATE its
 * start and frame bodies, SUP_CLOUD_INIT the start of the double 256 cloud behind it (+0x280 / +0x288), SUP_CLOSE the
 * stage the aura is pushed to at frame 0x78 (0xFFFE or 0xFFFF), SUP_T_END the frame of the push to 0xFFFF.
 */
/*
 * The effect function of the support and healing auras: the controller, the aura's work area (+0x30C) and the double
 * 256 cloud's (behind it; started, never run). The start (cmd >= 0, cmd = the module's fx_arg) runs the collect, the
 * aura's start with the argument and, when they work, the cloud's start. Each frame it takes the attachment points of
 * the first target and of every target of the second mask, the direction between the first two scaled by t / 65536,
 * keeps the cloud's source on the first target, runs the aura from frame 10, and pushes the stages on at fixed frames;
 * the effect finishes at frame 0x12C or when the aura's stage reaches 0x10000.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block of the pool (docs/effect-lib.md,
     * "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxSupCtl* ctl = (FxSupCtl*)arg;
    SUP_WORK* w = (SUP_WORK*)(ctl + 1);
    FxDual256Work* o = (FxDual256Work*)(w + 1);
    Vec dir;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_collect_targets_r3(ctl);
        if (ret == 0) {
            ret = SUP_INIT(ctl, cmd, w);
        }
        if (ret == 0) {
            ret = SUP_CLOUD_INIT((FxOrb64Ctl*)ctl, cmd, o);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
    for (i = 0; i < ctl->nb; i++) {
        model_get_attach_pos(ctl->b[i], 0, &w->bpos[i]);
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
    if (ctl->frame >= 0 && o->stage < FX_STAGE_DONE) {
        model_get_attach_pos(ctl->a[0], 0, &o->src[0]);
    }
    if (ctl->frame >= 10 && w->stage < FX_STAGE_DONE) {
        SUP_UPDATE(ctl, cmd, w);
    }
    if (ctl->frame >= 0x3C && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 0x78 && o->stage < FX_STAGE_END) {
        o->stage = FX_STAGE_END;
    }
    if (ctl->frame >= 0x78 && w->stage < SUP_CLOSE) {
        w->stage = SUP_CLOSE;
    }
    if (ctl->frame >= SUP_T_END && w->stage < FX_STAGE_END) {
        w->stage = FX_STAGE_END;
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
