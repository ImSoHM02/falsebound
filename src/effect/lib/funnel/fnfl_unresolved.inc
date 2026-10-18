/*
 * Parameters (b149's are the defaults): FNFL_FLINIT / FNFL_INIT the flare and funnel start bodies of the module,
 * FNFL_A0_0 / FNFL_A0_1 / FNFL_A0_2 the effect ids set on the first target's slots 0..2 at the start (-1: none),
 * FNFL_PATH2 (1: a second path point is read from the first target's slot 2), FNFL_S1 .. FNFL_S6 the frames of the
 * funnel stage steps (1, 2, 4, 0xFFFD, 0xFFFE, 0xFFFF), FNFL_RUN the frame the effect stops running and FNFL_END
 * the last frame (returns 5 after it).
 */
#ifndef FNFL_FLINIT
#define FNFL_FLINIT fx_flare_init_p4
#define FNFL_INIT fx_fnfl_init
#define FNFL_A0_0 0x25
#define FNFL_A0_1 0x25
#define FNFL_A0_2 (-1)
#define FNFL_B0_0 1
#define FNFL_PATH2 0
#define FNFL_S1 0x1E
#define FNFL_S2 0x32
#define FNFL_S3 0x4C
#define FNFL_S4 0x82
#define FNFL_S5 0x8C
#define FNFL_S6 0x96
#define FNFL_RUN 0xA5
#define FNFL_END 0xB9
#endif

/*
 * The effect function of the funnel-and-flare modules (b149, b157, b130): the controller with the two end points, the
 * funnel part (fx_fnfl_update, work area at +0x30C) and the flare part behind it (+0x1114, FxFlareWork). The start
 * runs the flare init, then the funnel init. Each frame updates the end points, runs the flares from frame 10 (their
 * alphas: the fade times the quad's alpha, dimmed over the last quarter of its progress), the funnel from frame 10 (its
 * path point is the first target's slot 1, a second one slot 2), and pushes the funnel's stage with the frame; the
 * flares' fade-out starts at frame 0x8C.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxFnFlWork* w = (FxFnFlWork*)((u8*)ctl + 0x30C);
    FxFlareWork* fl = (FxFlareWork*)((u8*)w + 0xE08);
    FxFlareScratch sc;
    Vec dir;
    s32 a;
    s32 b;
    s32 a0;
    s32 b0;
    s32 ret;
    s32 k;
    s32 p;

    if (cmd >= 0) {
        ctl->done = 0;
        ctl->frame = 0;
        ctl->t = 0;
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        ctl->rx = 0;
        ctl->ry = 0;
        ctl->rz = 0;
        a0 = effect_get_arg_c();
        b0 = effect_get_arg_b();
        fn_800ACEB0(a0, 0, FNFL_A0_0);
        fn_800ACEB0(a0, 1, FNFL_A0_1);
#if FNFL_A0_2 >= 0
        fn_800ACEB0(a0, 2, FNFL_A0_2);
#endif
        fn_800ACEB0(b0, 0, FNFL_B0_0);
        ret = FNFL_FLINIT(ctl, cmd, fl);
        if (ret == 0) {
            return FNFL_INIT(ctl, cmd, w);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    a = effect_get_arg_c();
    b = effect_get_arg_b();
    fn_800ACE40(a, 0, &ctl->src);
    fn_800ACE40(b, 0, &ctl->p2);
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
    fn_800ACE40(a, 0, &ctl->src);
    if (ctl->frame >= 10 && fl->stage < 0x10000) {
        fl->mask = a;
        fn_800A1998();
        sc.pos = ctl->src;
        p = fl->fade;
        if (p < 0) {
            p = 0;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        fl->alpha = (fl->alpha_max * p) / 16384;
        for (k = 0; k < 5; k++) {
            p = fl->prog[k * 2];
            if (p < 0) {
                p = 0;
            } else if (p > 0x4000) {
                p = 0x4000;
            }
            if (p < 0x3000) {
                sc.alpha[k * 2] = fl->alpha;
            } else {
                sc.alpha[k * 2] = (fl->alpha * (0x4000 - p)) / 4096;
            }
            p = fl->prog[k * 2 + 1];
            if (p < 0) {
                p = 0;
            } else if (p > 0x4000) {
                p = 0x4000;
            }
            if (p < 0x3000) {
                sc.alpha[k * 2 + 1] = fl->alpha;
            } else {
                sc.alpha[k * 2 + 1] = (fl->alpha * (0x4000 - p)) / 4096;
            }
        }
        fx_flare_draw((FxWaveHost230*)ctl, fl, &sc);
        fl->phase = fl->phase + fl->phase_rate;
        if (fl->stage < 0xFFFF) {
            fl->fade = fl->fade + fl->fade_rate;
            if (fl->fade >= 0x4000) {
                fl->fade = 0x4000;
            }
        } else {
            fl->fade = fl->fade - fl->fade_rate;
            if (fl->fade <= 0) {
                fl->fade = 0;
                fl->stage = 0x10000;
            }
        }
        fl->frame = fl->frame + 1;
    }
    if (ctl->frame >= 10) {
        fn_800ACE40(a, 1, &w->path[0]);
#if FNFL_PATH2
        fn_800ACE40(a, 2, &w->path[1]);
#endif
        fx_fnfl_update(ctl, cmd, w);
    }
    if (ctl->frame >= 0x8C && fl->stage < 0xFFFF) {
        fl->stage = 0xFFFF;
    }
    if (ctl->frame >= FNFL_S1 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= FNFL_S2 && w->stage < 2) {
        w->stage = 2;
    }
    if (ctl->frame >= FNFL_S3 && w->stage < 4) {
        w->stage = 4;
    }
    if (ctl->frame >= FNFL_S4 && w->stage < 0xFFFD) {
        w->stage = 0xFFFD;
    }
    if (ctl->frame >= FNFL_S5 && w->stage < 0xFFFE) {
        w->stage = 0xFFFE;
    }
    if (ctl->frame >= FNFL_S6 && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
    }
    if (ctl->frame >= FNFL_RUN) {
        ctl->running = 0;
    }
    if (w->stage == 0x10000) {
        ctl->done = 0x10000;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame > FNFL_END) {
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
