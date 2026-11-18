/*
 * Parameters (z030's are the defaults): Z30_INIT_A / Z30_INIT_B / Z30_COLLECT the module's start bodies. The effect
 * function of the z030 modules: the controller (FxOrb64Ctl, 0x30C bytes) is followed by the first effect's work
 * area (FxZ30UpdWork, 0x3F4 bytes), the second effect's (FxZ30UpdBWork, 0x1350 bytes) and the two 128-orb rings. The
 * start runs the inits (each only while the previous ones succeeded), then collects the targets. Each frame takes the
 * mean of the first two attachment points of the first target mask as the source, the mean of the attachment points of
 * the second mask (taken on the first frame, y cleared) as the second point, runs the rings and both effects, pushes
 * their stages with the frame number and stops after 0x12C frames or when its time is up.
 */
#ifndef Z30_INIT_A
#define Z30_INIT_A fx_z30_init_a
#endif
#ifndef Z30_INIT_B
#define Z30_INIT_B fx_z30_init_b
#endif
#ifndef Z30_COLLECT
#define Z30_COLLECT fx_collect_targets_n2_r2
#endif
#ifndef Z30_F_ORBS
/* frames: the 128-orb rings start (ORBS), the first effect (UA) and the second (UB) start updating, the rings'
 * stage gate (DUAL), the first effect's stage (A4), the second effect's (B), the end of running (END). Z30_NOMEAN: the
 * source point is the first attachment point of the first mask (z075, z150). */
#define Z30_F_ORBS 8
#define Z30_F_UA 0x28
#define Z30_F_UB 0x46
#define Z30_F_DUAL 0x1E
#define Z30_F_A4 0x37
#define Z30_F_B 0x6E
#define Z30_F_END 0x8C
#endif

/* The orb start is defined after _unresolved; declared here (not in fxorb_rings.h) so that a linked module's copy follows
 * the .init pragma. */
struct FxDual128Work;
static s32 fx_dual128_init(FxWaveCtl* ctl, s32 unused, struct FxDual128Work* w);

s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec zero = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxZ30UpdWork* fw = (FxZ30UpdWork*)(ctl + 1);
    FxZ30UpdBWork* w2 = (FxZ30UpdBWork*)((u8*)fw + 0x3F4);
    FxOrbSet* dw = (FxOrbSet*)((u8*)w2 + 0x1350);
    Vec pt[2];
    Vec dir;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
        ret = Z30_INIT_A((FxWaveCtl*)ctl, cmd, (struct FxZ30InitAWork*)fw);
        if (ret == 0) {
            ret = Z30_INIT_B((FxWaveCtl*)ctl, cmd, (struct FxZ30InitBWork*)w2);
        }
        if (ret == 0) {
            ret = fx_dual128_init((FxWaveCtl*)ctl, cmd, (struct FxDual128Work*)dw);
        }
        return Z30_COLLECT((FxTargets*)ctl, cmd);
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    effect_get_arg_c();
    effect_get_arg_b();
#ifdef Z30_NOMEAN
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
#else
    model_get_attach_pos(ctl->a[0], 0, &pt[0]);
    model_get_attach_pos(ctl->a[0], 1, &pt[1]);
    PSVECAdd(&pt[0], &pt[1], &ctl->src);
    ctl->src.x = ctl->src.x / 2.0f;
    ctl->src.y = ctl->src.y / 2.0f;
    ctl->src.z = ctl->src.z / 2.0f;
#endif
    if (ctl->frame == 0) {
        pt[0].x = 0.0f;
        pt[0].y = 0.0f;
        pt[0].z = 0.0f;
        for (i = 0; i < ctl->nb; i++) {
            model_get_attach_pos(ctl->b[i], 0, &w2->bpos[i]);
            PSVECAdd(&pt[0], &w2->bpos[i], &pt[0]);
        }
        ctl->p2 = pt[0];
        ctl->p2.x = ctl->p2.x / (f32)ctl->nb;
        ctl->p2.y = 0.0f;
        ctl->p2.z = ctl->p2.z / (f32)ctl->nb;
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
    if (ctl->frame >= Z30_F_ORBS && dw->mode < 0x10000) {
        fx_orbs_step((FxOrbView*)ctl, cmd, dw);
    }
    if (ctl->frame >= Z30_F_UA && fw->stage < FX_STAGE_DONE) {
        fx_z30_update_a((FxWaveCtl*)ctl, cmd, fw);
    }
    if (ctl->frame >= Z30_F_UB && w2->stage < FX_STAGE_DONE) {
        fx_z30_update_b(ctl, cmd, w2);
    }
    if (ctl->frame >= Z30_F_DUAL && dw->mode < 0xFFFF) {
        dw->mode = 0xFFFF;
    }
    if (ctl->frame >= Z30_F_A4 && fw->stage < 4) {
        fw->stage = FX_STAGE_CLOSE;
    }
    if (ctl->frame >= Z30_F_B && w2->stage < FX_STAGE_CLOSE) {
        w2->stage = FX_STAGE_CLOSE;
    }
    if (ctl->frame == Z30_F_END) {
        ctl->done = FX_STAGE_DONE;
        ctl->running = 0;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame > 0x12C) {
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
