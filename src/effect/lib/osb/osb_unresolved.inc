/*
 * Parameters (z257's are the defaults): OSB_FLINIT the start body of the flare part.
 */
#ifndef OSB_FLINIT
#define OSB_FLINIT fx_ten_init_p1
#endif

/*
 * The effect function of z257 and z269: the controller (FxOrb64Ctl), the orbit-and-sphere burst (+0x30C, fx_osb_*) and
 * the flares of fx_flare_draw_n1 behind it (+0x568, FxFlareWorkC). The start collects the targets, runs the flare init
 * and the orbit-and-sphere init. Each frame takes the first target attachment point and the attachment point of the
 * second mask, scales their difference by t / 65536, runs the orbit-and-sphere burst from the start and the flares
 * from frame 0x19 (their alphas: the fade times the quad alpha, dimmed over the last quarter of its progress), and
 * pushes the stages of both at fixed frames. It finishes when both stages reach 0x10000 and gives up after 300 frames.
 */
#include "effect/lib/flare/fx_flare_step_n1.inc"

s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxOsbWork* ow;
    FxFlareWorkC* fl;
    FxFlareScratch sc;
    Vec dir;
    s32 a;
    s32 i;
    s32 ret;

    ow = (FxOsbWork*)(ctl + 1);
    fl = (FxFlareWorkC*)((u8*)ow + 0x25C);
    if (cmd >= 0) {
        ret = fx_collect_targets(arg);
        if (ret == 0) {
            ret = OSB_FLINIT(arg, cmd, (FxTenWork*)fl);
        }
        if (ret == 0) {
            ret = fx_osb_init(arg, cmd, ow);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    a = effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
    for (i = 0; i < ctl->nb; i++) {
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
    if (ctl->frame >= 0 && ow->stage < FX_STAGE_DONE) {
        fx_osb_update(arg, cmd, ow);
    }
    if (ctl->frame >= 0x19 && fl->stage < FX_STAGE_DONE) {
        fx_flare_step_n1(arg, fl, &sc, a);
    }
    if (ctl->frame >= 0x64 && fl->stage < FX_STAGE_END) {
        fl->stage = FX_STAGE_END;
    }
    if (ctl->frame >= 0x19 && ow->stage < 1) {
        ow->stage = 1;
    }
    if (ctl->frame >= 0x50 && ow->stage < FX_STAGE_CLOSE) {
        ow->stage = FX_STAGE_CLOSE;
    }
    if (ctl->frame >= 0x64 && ow->stage < FX_STAGE_END) {
        ow->stage = FX_STAGE_END;
    }
    if (ow->stage == FX_STAGE_DONE && fl->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
        ctl->running = 0;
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
