/*
 * Parameters of the second kind of path stream modules: PTH_COLLECT (the module's collect body), PTH_INIT (its path
 * init body), PTH_DUAL (its orb ring init), PTH_ORBS (its orb ring step body), PTH_SRC_MEAN (defined: the first
 * target's start point is the mean of its attachment points 0 and 1), PTH_UPDATE (its path update body), PTH_T_ORB the
 * first frame of the orb rings, PTH_T_PATH the first frame of the path update, PTH_T_ORBEND the frame at which the orbs
 * are told to stop, PTH_T_MOVE and PTH_T_MOVE2 the frames at which the end of the path and then its tail start to move,
 * PTH_T_S1 and PTH_T_S2 the frames at which the stage is pushed on to 0xFFFE and 0xFFFF.
 */
/*
 * The effect function of the second kind of path stream modules (z037): the controller, the path stream's work area
 * (+0x30C) and the dual orb ring's (+0x46E8, two 128-orb rings, run by fx_orbs_step). The start runs the collect, the
 * path init and, when they work, the orb ring init. Each frame it takes the first attachment point of the first target
 * mask and the second mask's points, turns the first two into the direction scaled by t / 65536, and runs the orb rings
 * from frame 0 and the path from PTH_T_PATH; the stages are pushed on at fixed frames and the effect finishes at frame
 * 0x12C or when the path stage reaches 0x10000.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    PTH_WORK* w = (PTH_WORK*)(ctl + 1);
    FxOrbSet* o = (FxOrbSet*)(w + 1);
#ifdef PTH_SRC_MEAN
    /* Four points, two used: the frame keeps room for all four (the conversion temps start at 72), and the element
     * address &ps[1] is held across the call as array addresses are. */
    Vec ps[4];
#endif
    Vec dir;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
        ret = PTH_COLLECT((FxTargets*)ctl);
        if (ret == 0) {
            ret = PTH_INIT(ctl, cmd, w);
        }
        if (ret == 0) {
            ret = PTH_DUAL((FxWaveCtl*)ctl, cmd, (FxDual128Work*)o);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    effect_get_arg_c();
    effect_get_arg_b();
#ifdef PTH_SRC_MEAN
    model_get_attach_pos(ctl->a[0], 0, &ps[0]);
    model_get_attach_pos(ctl->a[0], 1, &ps[1]);
    PSVECAdd(&ps[0], &ps[1], &ctl->src);
    ctl->src.x = ctl->src.x / 2.0f;
    ctl->src.y = ctl->src.y / 2.0f;
    ctl->src.z = ctl->src.z / 2.0f;
#else
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
#endif
    for (i = 0; i < ctl->nb; i++) {
        model_get_attach_pos(ctl->b[i], 0, &w->bpos[i]);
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
    if (ctl->frame >= PTH_T_ORB && o->mode < 0x10000) {
        PTH_ORBS((FxOrbView*)ctl, cmd, o);
    }
    if (ctl->frame >= PTH_T_PATH && w->stage < FX_STAGE_DONE) {
        PTH_UPDATE(ctl, cmd, w);
    }
    if (ctl->frame >= PTH_T_ORBEND && o->mode < 0xFFFF) {
        o->mode = 0xFFFF;
    }
    if (ctl->frame >= PTH_T_MOVE && w->moving < 1) {
        w->moving = 1;
    }
    if (ctl->frame >= PTH_T_MOVE2 && w->moving < 2) {
        w->moving = 2;
    }
    if (ctl->frame >= PTH_T_S1 && w->stage < FX_STAGE_CLOSE) {
        w->stage = FX_STAGE_CLOSE;
    }
    if (ctl->frame >= PTH_T_S2 && w->stage < FX_STAGE_END) {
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
