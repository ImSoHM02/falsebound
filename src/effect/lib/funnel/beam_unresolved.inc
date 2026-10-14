/*
 * The effect function of the beam modules (b008, b133, b134, b135, b156): the controller with the two end points,
 * the beam effect's work area (FxBeamTop, at +0x30C). The module defines BM_INIT (its init body), BM_STEP (its
 * step), BM_TEXS (the statements that ask for the model textures, with t0 the first target and t1 the second),
 * BM_POS (the statements that find the source point once the destination is known; the beam starts at the middle
 * of two attachment points of the first target and keeps a third one in the work area) and BM_STAGES (the
 * statements that advance the stage with the frame), optionally BM_START (the first frame of the step, 0), BM_SRCSUB
 * (the statements that find both end points and their difference) and BM_INIT_LAST (the start runs the init last). Each module's constants differ, the code is the same.
 */
#ifndef BM_TOP
#define BM_TOP FxBeamTop
#endif
typedef struct FxBmWork {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
    /* 0x30C */ BM_TOP beam;
} FxBmWork;

#ifndef BM_START
#define BM_START 0
#endif
#ifndef BM_SRCSUB
#define BM_SRCSUB     fn_800ACE40(t0, 0, &w->ctl.src);     fn_800ACE40(t1, 0, &w->ctl.p2);     PSVECSubtract(&w->ctl.p2, &w->ctl.src, &w->ctl.dir);
#endif

s32 _unresolved(FxBmWork* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    BM_TOP* b = &w->beam;
    BM_LOCALS
    Vec dir;
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
#ifdef BM_INIT_LAST
        w->ctl.done = 0;
        w->ctl.running = 0;
        w->ctl.frame = 0;
        w->ctl.t = 0;
        w->ctl.scale.x = 1.0f;
        w->ctl.scale.y = 1.0f;
        w->ctl.scale.z = 1.0f;
        w->ctl.rx = 0;
        w->ctl.ry = 0;
        w->ctl.rz = 0;
        t0 = fn_800A8684();
        t1 = fn_800A86A4();
        BM_TEXS
        fn_800ACEB0(t1, 0, 1);
        return BM_INIT(&w->ctl, cmd, b);
#endif
        ret = BM_INIT(&w->ctl, cmd, b);
        if (ret == 0) {
            w->ctl.done = 0;
            w->ctl.running = 0;
            w->ctl.frame = 0;
            w->ctl.t = 0;
            w->ctl.scale.x = 1.0f;
            w->ctl.scale.y = 1.0f;
            w->ctl.scale.z = 1.0f;
            w->ctl.rx = 0;
            w->ctl.ry = 0;
            w->ctl.rz = 0;
            t0 = fn_800A8684();
            t1 = fn_800A86A4();
            BM_TEXS
            fn_800ACEB0(t1, 0, 1);
            return 0;
        }
        return ret;
    }
    w->ctl.running = 0;
    fn_80093340(w->ctl.view);
    fn_800930D8(w->ctl.base);
    t0 = fn_800A8684();
    t1 = fn_800A86A4();
    BM_SRCSUB
    if (w->ctl.frame == 0) {
        w->ctl.mid0 = w->ctl.src;
        w->ctl.dst = w->ctl.p2;
        w->ctl.dir0 = w->ctl.dir;
    }
    dir = w->ctl.dir;
    w->ctl.dirs.x = dir.x * (f32)w->ctl.t / 65536.0f;
    w->ctl.dirs.y = dir.y * (f32)w->ctl.t / 65536.0f;
    w->ctl.dirs.z = dir.z * (f32)w->ctl.t / 65536.0f;
    BM_POS
    if (w->ctl.frame >= BM_START && b->stage < 0x10000) {
        BM_STEP(&w->ctl, cmd, b);
    }
    BM_STAGES
    if (b->stage == 0x10000) {
        w->ctl.done = 0x10000;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame >= 0x12C) {
        return 5;
    }
    if (w->ctl.running != 0) {
        return 3;
    }
    ret = 5;
    if (w->ctl.done != 0x10000) {
        ret = 0;
    }
    return ret;
}
