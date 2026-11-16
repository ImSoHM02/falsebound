/*
 * The effect function of Slifer the Sky Dragon's special attacks (z163, z181; identical in both modules): the
 * controller (FxSlfCtl, 0x30C bytes) is followed by the main part (FxSlfWork, 0xA2C bytes) and the screen halo
 * (FxSlfHalo, the fx_init_tex23 state). The start collects the targets, loads the halo texture state and starts the
 * main part (each only while the previous ones succeeded). Each frame takes the first target's attachment point
 * and the second mask's points (on the first frame) and their mean, turns the direction into the one scaled by
 * t / 65536, draws the halo round the first target's model while its stage is below 0x10000 (its four levels grow by
 * 0x100 a frame to 0x4000 in stage 1 and fall by 0x100 in stage 2, where a level below 0 jumps back to 0x4000 (as in
 * the original)), runs the update, and pushes the stages with the frame number: the halo 1 at once and 2 at frame
 * 0xC8; the main part 1 at 0x28, 2 at 0x32, 3 and 4 at 0x78, 5 at 0xA5 and 0xFFFF at 0xC8. It stops after 0x12C
 * frames or when the main part is over.
 */
/*
 * The halo's per-frame step (its four levels grow by 0x100 to 0x4000 in stage 1, fall by 0x100 in stage 2, then the
 * frame count). An inline helper in the original.
 */
static inline void fx_slf_halo_step(FxSlfHalo* halo)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (halo->stage == 1) {
            halo->level[i] += 0x100;
            if (halo->level[i] > 0x4000) {
                halo->level[i] = 0x4000;
            }
        }
        if (halo->stage == 2) {
            halo->level[i] -= 0x100;
            if (halo->level[i] < 0) {
                halo->level[i] = 0x4000;
            }
        }
    }
    halo->frame++;
}

s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "Swirl family pool and polishing"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxSlfCtl* ctl = (FxSlfCtl*)arg;
    FxSlfWork* w = (FxSlfWork*)(ctl + 1);
    FxSlfHalo* halo = (FxSlfHalo*)(w + 1);
    FxSlfHaloScratch hs;
    Vec dir;
    s32 a;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_collect_targets_v((FxTargets*)ctl);
        if (ret == 0) {
            ret = fx_init_tex23(ctl, cmd, (FxTexInit*)halo);
        }
        if (ret == 0) {
            ret = fx_slf_init(ctl, cmd, w);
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
            model_get_attach_pos(ctl->b[i], 0, &w->path[i]);
        }
    }
    ctl->p2.x = 0.0f;
    ctl->p2.y = 0.0f;
    ctl->p2.z = 0.0f;
    for (i = 0; i < ctl->nb; i++) {
        PSVECAdd(&w->path[i], &ctl->p2, &ctl->p2);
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
    dbg_overlay_set(4);
    if (ctl->frame >= 0 && halo->stage < FX_STAGE_DONE) {
        halo->mask = a;
        gfx_get_ot();
        hs.src = ctl->src;
        fx_slf_halo_place(ctl, halo, &hs);
        fx_slf_halo_draw((FxWaveHost230*)ctl, halo, &hs);
        fx_slf_halo_step(halo);
    }
    if (ctl->frame >= 0 && w->stage < FX_STAGE_DONE) {
        fx_slf_update(ctl, cmd, w);
    }
    if (ctl->frame >= 0 && halo->stage < 1) {
        halo->stage = 1;
    }
    if (ctl->frame >= 0xC8 && halo->stage < 2) {
        halo->stage = 2;
    }
    if (ctl->frame >= 0x28 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 0x32 && w->stage < 2) {
        w->stage = 2;
    }
    if (ctl->frame >= 0x78 && w->stage < 3) {
        w->stage = 3;
    }
    if (ctl->frame >= 0x78 && w->stage < 4) {
        w->stage = 4;
    }
    if (ctl->frame >= 0xA5 && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= 0xC8 && w->stage < FX_STAGE_END) {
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
