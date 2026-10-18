/*
 * Parameters of the motes burst modules: MB_FLARE_INIT (the module's flare init body) and the frames MB_T_FLRUN and MB_T_RUN (first frame of the flares' and the burst's update), MB_T_MC, MB_T_FL (the
 * third part's and the flares' fade-out), MB_T1, MB_T2, MB_T3, MB_T5, MB_T6, MB_TB (stage pushes 1, 2, 3, 5, 6 and 0xFFFF) and MB_TEND.
 */
/*
 * The effect function of the motes burst modules (b096, b151; a motes burst with ten flares, see fxmb.h and fxflare.h): the controller with the two end
 * points, the burst work area at +0x30C (FxMbWork), the flare work area behind it (+0x27AC) and the third part (+0x2860).
 * The start runs the three inits and always reports success (an original quirk: a missing texture is ignored). Each
 * frame it updates the end points, takes the first target's second and third attachment points for the third part,
 * runs the flares from frame 0, moves the controller's source to the middle of those two points (raised by 5) and
 * runs the burst, and pushes the stages at 0x14, 0x2D, 0x32, 0x50, 0x7D (which also starts the flares' fade-out)
 * and 0xA0 (which ends the effect).
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxMbWork* w = (FxMbWork*)((u8*)ctl + 0x30C);
    FxFlareWork* fl = (FxFlareWork*)((u8*)w + 0x27AC);
    FxMcWork* mc = (FxMcWork*)((u8*)fl + 0xB4);
    FxFlareScratch sc;
    Vec va;
    Vec dir;
    Vec vb[2];
    s32 a;
    s32 b;
    s32 a0;
    s32 b0;
    s32 ret;
    s32 k;
    s32 p;

    if (cmd >= 0) {
        ret = MB_INIT(ctl, cmd, w);
        if (ret == 0) {
            ret = MB_FLARE_INIT(ctl, cmd, fl);
        }
        if (ret == 0) {
            fx_mc_init(ctl, cmd, mc);
        }
        ctl->done = 0;
        ctl->running = 0;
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
        fn_800ACEB0(a0, 0, 4);
        fn_800ACEB0(a0, 1, 0x15);
        fn_800ACEB0(a0, 2, 0x3C);
        fn_800ACEB0(b0, 0, 1);
        return 0;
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
    if (ctl->frame >= 10 && mc->stage < 0x10000) {
        fn_800ACE40(a, 1, &mc->p1);
        fn_800ACE40(a, 2, &mc->p2);
    }
    if (ctl->frame >= MB_T_FLRUN && fl->stage < 0x10000) {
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
    if (ctl->frame >= MB_T_RUN && w->stage < 0x10000) {
        fn_800ACE40(a, 1, &va);
        fn_800ACE40(a, 2, &vb[0]);
        PSVECAdd(&va, &vb[0], &ctl->src);
        ctl->src.x = ctl->src.x * 0.5f;
        ctl->src.y = ctl->src.y * 0.5f;
        ctl->src.z = ctl->src.z * 0.5f;
        ctl->src.y = ctl->src.y + 5.0f;
        fx_mb_update(ctl, cmd, w);
    }
    if (ctl->frame >= MB_T_MC && mc->stage < 0xFFFF) {
        mc->stage = 0xFFFF;
    }
    if (ctl->frame >= MB_T_FL && fl->stage < 0xFFFF) {
        fl->stage = 0xFFFF;
    }
    if (ctl->frame >= MB_T1 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= MB_T2 && w->stage < 2) {
        w->stage = 2;
    }
    if (ctl->frame >= MB_T3 && w->stage < 3) {
        w->stage = 3;
    }
    if (ctl->frame >= MB_T5 && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= MB_T6 && w->stage < 6) {
        w->stage = 6;
    }
    if (ctl->frame >= MB_TB && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
    }
    if (ctl->frame >= MB_TEND) {
        ctl->done = 0x10000;
        ctl->running = 0;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 0x15E) {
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
