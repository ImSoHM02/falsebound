/*
 * Parameters (z064's are the defaults; FNP_MEAN: the source point is the mean of slots 0 and 1 of the first target,
 * z154): FNP_INIT / FNP_ORB_INIT the funnel and double-ring start bodies, FNP_UPD the double-ring update body of the
 * module; FNP_COLLECT_CMD: the target collector also takes `cmd` (z154).
 */
#ifndef FNP_INIT
#define FNP_INIT fx_fnp_init
#endif
#ifndef FNP_ORB_INIT
#define FNP_ORB_INIT fx_orbs64_init_p1
#endif
#ifndef FNP_ORB_UPD
#define FNP_ORB_UPD fx_orbs64_update_p1
#endif
#ifndef FNP_COLLECT
#define FNP_COLLECT fx_collect_targets_n
#endif
#ifndef FNP_F_ORB
/* frames: the double ring starts updating (ORB), the 0x10000 gate of the 128-orb rings (DUAL), the funnel stages
 * (S2, S4, then moving at MOVE, then 0xFFFD, 0xFFFE, 0xFFFF), the 32-orb ring's stage (ORBSTOP), the end of running
 * (RUN) */
#define FNP_F_ORB 0x38
#define FNP_F_DUAL 0x23
#define FNP_F_S2 0x2B
#define FNP_F_S4 0x2E
#define FNP_F_MOVE 0x3E
#define FNP_F_FD 0x55
#define FNP_F_FE 0x5F
#define FNP_F_FF 0x78
#define FNP_F_ORBSTOP 0x82
#define FNP_F_RUN 0x96
#endif

/* The module's own inits are defined after _unresolved (their literals come late in the pool). */
struct FxFnPInitWork;
struct FxOrbs64InitWorkR1;
static s32 FNP_INIT(FxOrb64Ctl* ctl, s32 cmd, struct FxFnPInitWork* w);
static s32 FNP_ORB_INIT(FxOrb64Ctl* ctl, s32 cmd, struct FxOrbs64InitWorkR1* w);
static s32 fx_dual128_init(FxWaveCtl* ctl, s32 unused, struct FxDual128Work* w);

/*
 * The effect function of the path funnel modules (z064, z154, z068): the controller (FxOrb64Ctl, 0x30C bytes) is
 * followed by the funnel work area (FxFnPWork, 0x228 bytes), the 32-orb double ring (+0x228) and the two 128-orb rings
 * (+0x798). The start collects the targets, then runs the funnel, ring and double-ring inits (each only while the
 * previous ones succeeded). Each frame takes the first attachment point of the first target mask and the attachment
 * points of the second mask (taken on the first frame, y cleared) as the funnel's path, runs the rings, the funnel and
 * the double ring, and pushes the stages with the frame number. It stops after 0xB4 frames or when the funnel is over.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec zero = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxFnPWork* fw = (FxFnPWork*)(ctl + 1);
    FxOrbs64UpdWork* ow = (FxOrbs64UpdWork*)((u8*)fw + 0x228);
    FxOrbSet* dw = (FxOrbSet*)((u8*)ow + 0x798);
#ifdef FNP_MEAN
#ifdef FNP_MEAN
    Vec pt[2];
#endif
#endif
    Vec dir;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
#ifdef FNP_COLLECT_CMD
        ret = FNP_COLLECT((FxTargets*)arg, cmd);
#else
        ret = FNP_COLLECT((FxTargets*)arg);
#endif
        if (ret == 0) {
            ret = FNP_INIT(ctl, cmd, (struct FxFnPInitWork*)fw);
        }
        if (ret == 0) {
            ret = FNP_ORB_INIT(ctl, cmd, (struct FxOrbs64InitWorkR1*)ow);
        }
        if (ret == 0) {
            ret = fx_dual128_init((FxWaveCtl*)ctl, cmd, (FxDual128Work*)dw);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    effect_get_arg_c();
    effect_get_arg_b();
#ifdef FNP_MEAN
    model_get_attach_pos(ctl->a[0], 0, &pt[0]);
    model_get_attach_pos(ctl->a[0], 1, &pt[1]);
    PSVECAdd(&pt[0], &pt[1], &ctl->src);
    ctl->src.x = ctl->src.x / 2.0f;
    ctl->src.y = ctl->src.y / 2.0f;
    ctl->src.z = ctl->src.z / 2.0f;
#else
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
#endif
    if (ctl->frame == 0) {
        for (i = 0; i < ctl->nb; i++) {
            model_get_attach_pos(ctl->b[i], 0, &fw->path[i]);
            fw->path[i].y = 0.0f;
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
    if (ctl->frame >= 0 && dw->mode < 0x10000) {
        fx_orbs_step((FxOrbView*)ctl, cmd, dw);
    }
    if (ctl->frame >= 0) {
        fx_fnp_update(ctl, cmd, fw);
    }
    ctl->p20 = fw->b;
    if (ctl->frame >= FNP_F_ORB) {
        FNP_ORB_UPD(ctl, cmd, ow);
    }
    if (ctl->frame >= FNP_F_DUAL && dw->mode < 0xFFFF) {
        dw->mode = 0xFFFF;
    }
    if (ctl->frame >= FNP_F_S2 && fw->stage < 2) {
        fw->stage = 2;
    }
    if (ctl->frame >= FNP_F_S4 && fw->stage < 4) {
        fw->stage = 4;
    }
    if (ctl->frame >= FNP_F_MOVE && fw->moving == 0) {
        fw->moving = 1;
    }
    if (ctl->frame >= FNP_F_FD && fw->stage < FX_STAGE_CLOSE_EARLY) {
        fw->stage = FX_STAGE_CLOSE_EARLY;
    }
    if (ctl->frame >= FNP_F_FE && fw->stage < FX_STAGE_CLOSE) {
        fw->stage = FX_STAGE_CLOSE;
    }
    if (ctl->frame >= FNP_F_FF && fw->stage < FX_STAGE_END) {
        fw->stage = FX_STAGE_END;
    }
    if (ctl->frame >= FNP_F_ORBSTOP && ow->stage < FX_STAGE_END) {
        ow->stage = FX_STAGE_END;
    }
    if (ctl->frame >= FNP_F_RUN) {
        ctl->running = 0;
    }
    if (fw->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame > 0xB4) {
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
