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
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    FxSprayA* a = (FxSprayA*)((u8*)ctl + 0x30C);
    FxSprayB* b = (FxSprayB*)((u8*)a + 0x1220);
#ifdef SPR_ATT3
    Vec v2;
    Vec v1;
    Vec v0;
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
        if (ret != 0) {
            return ret;
        }
#else
        SPR_INIT_A(ctl, cmd, a);
        SPR_INIT_B(ctl, cmd, b);
#endif
        ctl->done = 0;
        ctl->frame = 0;
        ctl->t = 0;
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        ctl->rx = 0;
        ctl->ry = 0;
        ctl->rz = 0;
        ha = fn_800A8684();
        hb = fn_800A86A4();
        fn_800ACEB0(ha, 0, SPR_ATT_A);
#ifdef SPR_ATT3
        fn_800ACEB0(ha, 1, SPR_ATT_A + 1);
        fn_800ACEB0(ha, 2, SPR_ATT_A + 2);
#endif
        fn_800ACEB0(hb, 0, 1);
        return 0;
    }
    ctl->running = 0;
    fn_80093340(ctl->view);
    fn_800930D8(ctl->base);
    ha = fn_800A8684();
    hb = fn_800A86A4();
    fn_800ACE40(ha, 0, &ctl->src);
    fn_800ACE40(hb, 0, &ctl->p2);
#ifdef SPR_SRC_UP
    ctl->src.y = ctl->src.y + 4.0f;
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
    fn_800ACE40(ha, 0, &v0);
    fn_800ACE40(ha, 1, &v1);
    fn_800ACE40(ha, 2, &v2);
    PSVECAdd(&v0, &v1, &ctl->src);
    PSVECAdd(&v2, &ctl->src, &ctl->src);
    ctl->src.x = ctl->src.x / 3.0f;
    ctl->src.y = ctl->src.y / 3.0f;
    ctl->src.z = ctl->src.z / 3.0f;
#endif
    if (ctl->frame >= SPR_T_A && a->stage < 0x10000) {
        fx_spray_a_update(ctl, cmd, a);
    }
    if (ctl->frame >= SPR_T_B && b->stage < 0x10000) {
        SPR_UPD_B(ctl, cmd, b);
    }
#ifdef SPR_DBG
    fn_8009E1C4(1);
#endif
    if (ctl->frame >= SPR_T_S0 && a->stage == 0) {
        a->stage = 1;
    }
    if (ctl->frame >= SPR_T_S1 && a->stage < 2) {
        a->stage = 2;
    }
    if (ctl->frame >= SPR_T_S2 && a->stage < 0xFFFE) {
        a->stage = 0xFFFE;
    }
    if (ctl->frame >= SPR_T_S3 && a->stage < 0xFFFF) {
        a->stage = 0xFFFF;
    }
    if (ctl->frame >= SPR_T_BEND && b->stage < 0xFFFF) {
        b->stage = 0xFFFF;
    }
    if (a->stage == 0x10000 && b->stage == 0x10000) {
        ctl->done = 0x10000;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame > SPR_T_END) {
        return 5;
    }
    if (ctl->running != 0) {
        return 3;
    }
    ret = 5;
    if (ctl->done != 0x10000) {
        ret = 0;
    }
    return ret;
}
