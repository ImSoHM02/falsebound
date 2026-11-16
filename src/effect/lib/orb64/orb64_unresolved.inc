/*
 * The effect function of the double orb ring modules z276 and z278. The start loads the textures (the halo state
 * first, then the rings). Each frame it takes the first attachment point of the first target mask and the mean of
 * the attachment points of the second one (taken on the first frame), turns them into the direction scaled by
 * t / 65536, and runs the update; from frame 0x1E the effect is allowed to end (the rings stop restarting) and it
 * finishes after 0x38 frames, or when the stage reaches 0x10000.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "Swirl family pool and polishing"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxOrb64Work* w = (FxOrb64Work*)(ctl + 1);
    FxOrb64Tex* tex = (FxOrb64Tex*)(w + 1);
    Vec dir;
    s32 a;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_collect_targets_v((FxTargets*)ctl);
        if (ret == 0) {
            ret = fx_init_tex23(ctl, cmd, (FxTexInit*)tex);
        }
        if (ret == 0) {
            ret = fx_orbs64_init(ctl, cmd, w);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    a = effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
    if (ctl->frame == 0) {
        for (i = 0; i < ctl->nb; i++) {
            model_get_attach_pos(ctl->b[i], 0, &w->bpos[i]);
        }
    }
    ctl->p2.x = 0.0f;
    ctl->p2.y = 0.0f;
    ctl->p2.z = 0.0f;
    for (i = 0; i < ctl->nb; i++) {
        PSVECAdd(&w->bpos[i], &ctl->p2, &ctl->p2);
    }
    ctl->p2.x = ctl->p2.x / (f32)ctl->nb;
    ctl->p2.y = ctl->p2.y / (f32)ctl->nb;
    ctl->p2.z = ctl->p2.z / (f32)ctl->nb;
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
    dbg_overlay_set(1);
    if (ctl->frame >= 0 && tex->v1c < 0x10000) {
        tex->target = a;
    }
    if (ctl->frame >= 0 && w->stage < FX_STAGE_DONE) {
        fx_orbs64_update(ctl, cmd, w);
    }
    if (ctl->frame >= 0x1E && w->stage < FX_STAGE_END) {
        w->stage = FX_STAGE_END;
    }
    if (w->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 0x39) {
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
