/*
 * The effect function of Kuriboh's special attack (z034): the controller (FxSlfCtl) is followed by the chain part
 * (FxKuriWork, 0x1DDC bytes) and the screen fade (FxFadeWork). The start sets up the chain part, then the fade, then
 * collects the targets (each only while the previous ones succeeded). Each frame the source is the midpoint of the
 * first target's attachment points 0 and 1, the second mask's points are taken on the first frame; the fade runs
 * from frame 0 (stage 1 at once, 0xFFFF at frame 0xAA), the chains from frame 0x4A (stage 5 at 0x5A, 0xFFFE at
 * 0x6E, 0xFFFF at 0x96). The effect is done when both parts are over and stops after 0x12C frames.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "Swirl family pool and polishing"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxSlfCtl* ctl = (FxSlfCtl*)arg;
    FxKuriWork* w = (FxKuriWork*)(ctl + 1);
    FxFadeWork* fade = (FxFadeWork*)(w + 1);
    Vec pt[3];
    Vec dir;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_kuri_init(ctl, cmd, w);
        if (ret == 0) {
            ret = fx_fade_init_p1(ctl, cmd, fade);
        }
        if (ret == 0) {
            ret = fx_collect_targets_2_r1(ctl, cmd);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &pt[0]);
    model_get_attach_pos(ctl->a[0], 1, &pt[1]);
    PSVECAdd(&pt[0], &pt[1], &ctl->src);
    ctl->src.x *= 0.5f;
    ctl->src.y *= 0.5f;
    ctl->src.z *= 0.5f;
    if (ctl->frame == 0) {
        for (i = 0; i < ctl->nb; i++) {
            model_get_attach_pos(ctl->b[i], 0, &w->bpos[i]);
        }
    }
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
    if (ctl->frame >= 0 && fade->stage < FX_STAGE_DONE) {
        fx_kuri_fade_update(ctl, cmd, fade);
    }
    if (ctl->frame >= 0x4A && w->stage < FX_STAGE_DONE) {
        fx_kuri_step(arg, cmd, w);
    }
    if (ctl->frame >= 0 && fade->stage < 1) {
        fade->stage = 1;
    }
    if (ctl->frame >= 0xAA && fade->stage < FX_STAGE_END) {
        fade->stage = FX_STAGE_END;
    }
    if (ctl->frame >= 0x5A && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= 0x6E && w->stage < FX_STAGE_CLOSE) {
        w->stage = FX_STAGE_CLOSE;
    }
    if (ctl->frame >= 0x96 && w->stage < FX_STAGE_END) {
        w->stage = FX_STAGE_END;
    }
    if (w->stage == FX_STAGE_DONE && fade->stage == FX_STAGE_DONE) {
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
