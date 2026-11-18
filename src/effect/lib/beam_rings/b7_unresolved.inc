/*
 * The effect function of the b007 family (fxbeam_rings.h), shared by b007, b010 and b011: part A (+0x30C) sends beams from the
 * source (lifted by 4) to the target, part B (after it) answers each hit with sprites, rings and strips at the target,
 * part C (the particle swarm, after part B) circles round attachment points of the first target from frame B7U_CRUN
 * and stops from frame B7U_CSTOP. The start runs the three inits (their results are ignored) and sets the target
 * joints. The beams leave at the frames of B7U_BEAMS; the effect reports itself done at frame B7U_DONE and ends after
 * frame 0x12C. The module defines:
 *   B7U_AINIT, B7U_BINIT, B7U_CINIT  the three part starts
 *   B7U_JOINTS                       the fx_set_target_joints* call of the start
 *   B7U_CPOINTS                      the statements that fill part C's points from the first target
 *   B7U_CRUN, B7U_CSTOP, B7U_DONE    frames
 *   B7U_DBG                          1 when the frame sets debug level 1 after the parts ran
 *   B7U_BEAMS                        the statements that start the beams
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block before this function's own literals
     * (docs/effect-lib.md, "Float literals are pooled when a function is compiled"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxB7AWork* a = (FxB7AWork*)(ctl + 1);
    FxB7BWork* b = (FxB7BWork*)((u8*)a + 0x15D8);
    FxB7PartInitWork* c = (FxB7PartInitWork*)((u8*)b + 0x1D4);
    Vec dir;
    s32 ha;
    s32 hb;
    s32 ret;

    if (cmd >= 0) {
        B7U_AINIT(ctl, cmd, a);
        B7U_BINIT(ctl, cmd, b);
        B7U_CINIT(ctl, cmd, c);
        ctl->done = 0;
        ctl->frame = 0;
        ctl->t = 0;
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        ctl->rx = 0;
        ctl->ry = 0;
        ctl->rz = 0;
        B7U_JOINTS;
        return 0;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    ha = effect_get_arg_c();
    hb = effect_get_arg_b();
    battle_model_attach_pos(ha, 0, &ctl->src);
    battle_model_attach_pos(hb, 0, &ctl->p2);
    ctl->src.y += 4.0f;
    PSVECSubtract(&ctl->p2, &ctl->src, &ctl->dir);
    if (ctl->frame == 0) {
        ctl->mid0 = ctl->src;
        ctl->dst = ctl->p2;
        ctl->dir0 = ctl->dir;
    }
    dir = ctl->dir;
    ctl->dirs.x = dir.x * (f32)ctl->t / 65536.0f;
    ctl->dirs.y = dir.y * (f32)ctl->t / 65536.0f;
    ctl->dirs.z = dir.z * (f32)ctl->t / 65536.0f;
    B7U_CPOINTS;
    if (a->stage < FX_STAGE_DONE) {
        fx_b7_a_update(ctl, cmd, a);
        fx_b7_b_step(ctl, cmd, b);
        if (ctl->frame >= B7U_CRUN && c->mode < 0x10000) {
            fx_part_step((FxWaveHost230*)ctl, cmd, (FxPartWork*)c);
        }
    }
#if B7U_DBG
    dbg_overlay_set(1);
#endif
    if (ctl->frame >= B7U_CSTOP && c->mode < 0xFFFF) {
        c->mode = 0xFFFF;
    }
    B7U_BEAMS;
    if (ctl->frame == B7U_DONE) {
        ctl->done = FX_STAGE_DONE;
        ctl->running = 0;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame > 0x12C) {
        return EFFECT_RESULT_DONE;
    }
    if (ctl->running != 0) {
        return 1;
    }
    ret = EFFECT_RESULT_DONE;
    if (ctl->done != FX_STAGE_DONE) {
        ret = 0;
    }
    return ret;
}

#undef B7U_AINIT
#undef B7U_BINIT
#undef B7U_CINIT
#undef B7U_JOINTS
#undef B7U_CPOINTS
#undef B7U_CRUN
#undef B7U_CSTOP
#undef B7U_DONE
#undef B7U_DBG
#undef B7U_BEAMS
