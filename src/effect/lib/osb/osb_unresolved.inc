/*
 * Parameters (z257's are the defaults): OSB_FLINIT the start body of the flare part.
 */
#ifndef OSB_FLINIT
#define OSB_FLINIT fx_ten_init_p1
#endif

/*
 * The effect function of z257 and z269: the controller (FxOrb64Ctl), the orbit-and-sphere burst (+0x30C, fx_osb_*) and
 * the flares of fx_flare_draw_n1 behind it (+0x568, FxFlareWorkC). The start collects the targets, runs the flare init
 * and the orbit-and-sphere init. Each frame takes the first target attachment point and the attachment point of the
 * second mask, scales their difference by t / 65536, runs the orbit-and-sphere burst from the start and the flares
 * from frame 0x19 (their alphas: the fade times the quad alpha, dimmed over the last quarter of its progress), and
 * pushes the stages of both at fixed frames; it finishes when both stages reach 0x10000 and gives up after 300 frames.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxOsbWork* ow;
    FxFlareWorkC* fl;
    FxFlareScratch sc;
    Vec dir;
    s32 a;
    s32 i;
    s32 p;
    s32 ret;

    ow = (FxOsbWork*)(ctl + 1);
    fl = (FxFlareWorkC*)((u8*)ow + 0x25C);
    if (cmd >= 0) {
        ret = fx_collect_targets((FxTargets*)ctl);
        if (ret == 0) {
            ret = OSB_FLINIT(ctl, cmd, (FxTenWork*)fl);
        }
        if (ret == 0) {
            ret = fx_osb_init(ctl, cmd, ow);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    a = effect_get_arg_c();
    effect_get_arg_b();
    fn_8009575C(ctl->a[0], 0, &ctl->src);
    for (i = 0; i < ctl->nb; i++) {
    }
    fn_8009575C(ctl->b[0], 0, &ctl->p2);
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
    if (ctl->frame >= 0 && ow->stage < 0x10000) {
        fx_osb_update(ctl, cmd, ow);
    }
    if (ctl->frame >= 0x19 && fl->stage < 0x10000) {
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
        for (i = 0; i < 5; i++) {
            p = fl->prog[i * 2];
            if (p < 0) {
                p = 0;
            } else if (p > 0x4000) {
                p = 0x4000;
            }
            if (p < 0x3000) {
                sc.alpha[i * 2] = fl->alpha;
            } else {
                sc.alpha[i * 2] = (fl->alpha * (0x4000 - p)) / 4096;
            }
            p = fl->prog[i * 2 + 1];
            if (p < 0) {
                p = 0;
            } else if (p > 0x4000) {
                p = 0x4000;
            }
            if (p < 0x3000) {
                sc.alpha[i * 2 + 1] = fl->alpha;
            } else {
                sc.alpha[i * 2 + 1] = (fl->alpha * (0x4000 - p)) / 4096;
            }
        }
        fx_flare_draw_n1((FxWaveHost230*)ctl, fl, &sc);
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
    if (ctl->frame >= 0x64 && fl->stage < 0xFFFF) {
        fl->stage = 0xFFFF;
    }
    if (ctl->frame >= 0x19 && ow->stage < 1) {
        ow->stage = 1;
    }
    if (ctl->frame >= 0x50 && ow->stage < 0xFFFE) {
        ow->stage = 0xFFFE;
    }
    if (ctl->frame >= 0x64 && ow->stage < 0xFFFF) {
        ow->stage = 0xFFFF;
    }
    if (ow->stage == 0x10000 && fl->stage == 0x10000) {
        ctl->done = 0x10000;
        ctl->running = 0;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 0x12C) {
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
