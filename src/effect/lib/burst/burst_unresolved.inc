/*
 * Parameters of the burst modules (b091 family): BST_INIT_P, BST_INIT_Q and BST_INIT_R (the module's three init bodies),
 * BST_UPD_P and BST_UPD_Q (the update bodies of parts P and Q), BST_ATT_A (attachment id of the first target mask),
 * BST_ATT3 (defined: the effect uses three attachment points, ids BST_ATT_A, BST_ATT_B, BST_ATT_C, and hands points 1 and
 * 2 to parts R and P), BST_T_R, BST_T_P1, BST_T_P2 and BST_T_Q (the frames at which part R's stage is pushed to 0xFFFF,
 * part P's to 2 and 0xFFFF, and part Q's to 0xFFFF), BST_DONE_P (defined: the effect is over when part P is, else when
 * part Q is).
 */
/*
 * The effect function of the burst modules: the controller with the two end points and the three parts: P (FxBurstP,
 * +0x30C), Q (FxBurstQ, after P) and R (FxDual256Work, after Q). The start runs the three inits (their results are
 * ignored). Each frame updates the end points, runs part R and part P from the start, part Q once part P has reached
 * stage 4, and pushes the stages on at fixed frames; it ends when the last part is over, or after frame 250.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block before this function's own literals
     * (docs/effect-lib.md, "Float literals are pooled when a function is compiled"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxBurstP* p = (FxBurstP*)(ctl + 1);
    FxBurstQ* q = (FxBurstQ*)((u8*)p + 0x1EB8);
    FxDual256Work* r = (FxDual256Work*)((u8*)q + 0x7F8);
    Vec dir;
    s32 ha;
    s32 hb;
    s32 ret;

    if (cmd >= 0) {
        BST_INIT_P(ctl, cmd, p);
        BST_INIT_Q(ctl, cmd, q);
        BST_INIT_R((FxOrb64Ctl*)ctl, cmd, r);
        ctl->done = 0;
        ctl->frame = 0;
        ctl->t = 0;
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        ctl->rx = 0;
        ctl->ry = 0;
        ctl->rz = 0;
#ifdef BST_ATT3
        fx_set_target_joints3(BST_ATT_A, BST_ATT_B, BST_ATT_C, 1);
#else
        fx_set_target_joints(BST_ATT_A, 1);
#endif
        return 0;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    ha = effect_get_arg_c();
    hb = effect_get_arg_b();
    battle_model_attach_pos(ha, 0, &ctl->src);
    battle_model_attach_pos(hb, 0, &ctl->p2);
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
    if (ctl->frame >= 0 && r->stage < FX_STAGE_DONE) {
        battle_model_attach_pos(ha, 0, &r->src[0]);
#ifdef BST_ATT3
        battle_model_attach_pos(ha, 1, &r->src[1]);
        battle_model_attach_pos(ha, 2, &r->src[2]);
#endif
        fx_dual256_step((FxOrb64Ctl*)ctl, cmd, r);
    }
    if (ctl->frame >= 0 && p->stage < FX_STAGE_DONE) {
        battle_model_attach_pos(ha, 0, &p->path[0]);
#ifdef BST_ATT3
        battle_model_attach_pos(ha, 1, &p->path[1]);
        battle_model_attach_pos(ha, 2, &p->path[2]);
#endif
        BST_UPD_P(ctl, cmd, p);
    }
    if (p->stage >= 4 && q->stage < FX_STAGE_DONE) {
        BST_UPD_Q(ctl, cmd, q);
    }
    if (ctl->frame >= BST_T_R && r->stage < FX_STAGE_END) {
        r->stage = FX_STAGE_END;
    }
    if (ctl->frame >= BST_T_P1 && p->stage < 2) {
        p->stage = 2;
    }
    if (ctl->frame >= BST_T_P2 && p->stage < FX_STAGE_END) {
        p->stage = FX_STAGE_END;
    }
    if (ctl->frame >= BST_T_Q && q->stage < FX_STAGE_END) {
        q->stage = FX_STAGE_END;
    }
#ifdef BST_DONE_P
    if (p->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
    }
#else
    if (q->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
    }
#endif
    if (ctl->frame > 0xFA) {
        ctl->done = FX_STAGE_DONE;
        ctl->running = 0;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (ctl->done != FX_STAGE_DONE) {
        ret = 0;
    }
    return ret;
}
