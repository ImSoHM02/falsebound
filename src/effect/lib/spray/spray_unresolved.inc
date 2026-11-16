/*
 * Parameters of the spray modules (b004 family): SPR_ATT3 (defined: the source point is the mean of three attachment
 * points, ids SPR_ATT_A to SPR_ATT_A + 2), SPR_CHAIN (defined: a failed init ends the start with its result),
 * SPR_SRC_UP (defined: the source point is lifted by 4 units every frame), SPR_INIT_A and SPR_INIT_B (the module's two init bodies), SPR_UPD_B
 * (part B's update body), SPR_ATT_A (attachment id of the first target mask), SPR_DBG (defined: the effect sets the
 * debug level to 1 every frame), SPR_T_A and SPR_T_B (first frames of the two parts), SPR_T_S0, SPR_T_S1, SPR_T_S2 and
 * SPR_T_S3 (the frames at which part A's stage is pushed to 1, 2, 0xFFFE and 0xFFFF), SPR_T_BEND (the frame at which
 * part B's stage is pushed to 0xFFFF) and SPR_T_END (the last frame).
 */
/*
 * The effect function of the spray modules: the controller with the two end points, part A (FxSprayA, +0x30C) and part
 * B (FxSprayB, +0x152C). The start runs both inits (their results are ignored: a missing texture only hides that
 * part). Each frame updates the end points, runs part A and part B from their first frames and pushes the stages on
 * at fixed frames; it ends when both parts are done, or after SPR_T_END frames at the latest.
 */
static s32 SPR_INIT_A(FxWaveCtl* ctl, s32 unused, FxSprayA* w);
static s32 SPR_INIT_B(FxWaveCtl* ctl, s32 unused, FxSprayB* w);

s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block before this function's own literals
     * (docs/effect-lib.md, "Float literals are pooled when a function is compiled"), as in the burst modules. */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxSprayA* a = (FxSprayA*)(ctl + 1);
    FxSprayB* b = (FxSprayB*)((u8*)a + 0x1220);
#ifdef SPR_ATT3
    Vec v[3];
#endif
    Vec dir;
    s32 ha;
    s32 hb;
    s32 ret;

    if (cmd >= 0) {
#ifdef SPR_CHAIN
        ret = SPR_INIT_A(ctl, cmd, a);
        if (ret == 0) {
            ret = SPR_INIT_B(ctl, cmd, b);
        }
        if (ret == 0)
#else
        SPR_INIT_A(ctl, cmd, a);
        SPR_INIT_B(ctl, cmd, b);
#endif
        {
            ctl->done = 0;
            ctl->frame = 0;
            ctl->t = 0;
            ctl->scale.x = 1.0f;
            ctl->scale.y = 1.0f;
            ctl->scale.z = 1.0f;
            ctl->rx = 0;
            ctl->ry = 0;
            ctl->rz = 0;
#ifdef SPR_ATT3
            fx_set_target_joints3(SPR_ATT_A, SPR_ATT_A + 1, SPR_ATT_A + 2, 1);
#else
            fx_set_target_joints(SPR_ATT_A, 1);
#endif
            return 0;
        }
    } else {
        ctl->running = 0;
        cam_copy_view_mtx(ctl->view);
        cam_get_billboard_mtx(ctl->base);
        ha = effect_get_arg_c();
        hb = effect_get_arg_b();
        battle_model_attach_pos(ha, 0, &ctl->src);
        battle_model_attach_pos(hb, 0, &ctl->p2);
#ifdef SPR_SRC_UP
        ctl->src.y += 4.0f;
#endif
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
#ifdef SPR_ATT3
        battle_model_attach_pos(ha, 0, &v[0]);
        battle_model_attach_pos(ha, 1, &v[1]);
        battle_model_attach_pos(ha, 2, &v[2]);
        PSVECAdd(&v[0], &v[1], &ctl->src);
        PSVECAdd(&v[2], &ctl->src, &ctl->src);
        ctl->src.x = ctl->src.x / 3.0f;
        ctl->src.y = ctl->src.y / 3.0f;
        ctl->src.z = ctl->src.z / 3.0f;
#endif
        if (ctl->frame >= SPR_T_A && a->stage < FX_STAGE_DONE) {
            fx_spray_a_update(ctl, cmd, a);
        }
        if (ctl->frame >= SPR_T_B && b->stage < FX_STAGE_DONE) {
            SPR_UPD_B(ctl, cmd, b);
        }
#ifdef SPR_DBG
        dbg_overlay_set(1);
#endif
        if (ctl->frame >= SPR_T_S0 && a->stage == 0) {
            a->stage = 1;
        }
        if (ctl->frame >= SPR_T_S1 && a->stage < 2) {
            a->stage = 2;
        }
        if (ctl->frame >= SPR_T_S2 && a->stage < FX_STAGE_CLOSE) {
            a->stage = FX_STAGE_CLOSE;
        }
        if (ctl->frame >= SPR_T_S3 && a->stage < FX_STAGE_END) {
            a->stage = FX_STAGE_END;
        }
        if (ctl->frame >= SPR_T_BEND && b->stage < FX_STAGE_END) {
            b->stage = FX_STAGE_END;
        }
        if (a->stage == FX_STAGE_DONE && b->stage == FX_STAGE_DONE) {
            ctl->done = FX_STAGE_DONE;
        }
        ctl->frame++;
        ctl->frame = ctl->frame % 0x1000000;
        if (ctl->frame > SPR_T_END) {
            return EFFECT_RESULT_DONE;
        }
        if (ctl->running != 0) {
            return EFFECT_RESULT_HIT_HOLD;
        }
        ret = EFFECT_RESULT_DONE;
        if (ctl->done != FX_STAGE_DONE) {
            ret = 0;
        }
    }
    return ret;
}
