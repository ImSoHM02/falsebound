/*
 * The effect function of the ribbon-ring modules (b073, b146): the controller with the two end points, the ribbon
 * effect's work area (FxRibTop, at +0x30C) and the orb pair's (FxOrbSet, +0x1924 after it). The module defines
 * RIB_INIT / RIB_STEP (the ribbon's init and step), ORB_INIT (the orb pair's init), RIB_TEX (the model texture
 * slot asked for), RIB_ORB_START / RIB_START (frames at which the orbs and the ribbon start), RIB_ORB_END (frame
 * at which the orbs close), RIB_S5 and RIB_END (frames of the ribbon's stages 5 and 0xFFFF). The start never
 * reports an init failure (the original ignores the results). Each module's constants differ, the code is the
 * same.
 */
typedef struct FxRibMainWork {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
    /* 0x30C */ FxRibTop rib;
} FxRibMainWork;

s32 _unresolved(FxRibMainWork* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxRibTop* r = &w->rib;
    FxOrbSet* o = (FxOrbSet*)((u8*)r + 0x1924); /* the orb pair follows the ribbon's area (0x1924 bytes on) */
    Vec dir;
    s32 a;
    s32 b;
    s32 ret;

    if (cmd >= 0) {
        RIB_INIT(&w->ctl, cmd, r);
        ORB_INIT(&w->ctl, cmd, (FxDual128Work*)o);
        w->ctl.done = 0;
        w->ctl.frame = 0;
        w->ctl.t = 0;
        w->ctl.scale.x = 1.0f;
        w->ctl.scale.y = 1.0f;
        w->ctl.scale.z = 1.0f;
        w->ctl.rx = 0;
        w->ctl.ry = 0;
        w->ctl.rz = 0;
        a = fn_800A8684();
        b = fn_800A86A4();
        fn_800ACEB0(a, 0, RIB_TEX);
        fn_800ACEB0(b, 0, 1);
        return 0;
    }
    w->ctl.running = 0;
    fn_80093340(w->ctl.view);
    fn_800930D8(w->ctl.base);
    a = fn_800A8684();
    b = fn_800A86A4();
    fn_800ACE40(a, 0, &w->ctl.src);
    fn_800ACE40(b, 0, &w->ctl.p2);
    PSVECSubtract(&w->ctl.p2, &w->ctl.src, &w->ctl.dir);
    if (w->ctl.frame == 0) {
        w->ctl.mid0 = w->ctl.src;
        w->ctl.dst = w->ctl.p2;
        w->ctl.dir0 = w->ctl.dir;
    }
    dir = w->ctl.dir;
    w->ctl.dirs.x = dir.x * (f32)w->ctl.t / 65536.0f;
    w->ctl.dirs.y = dir.y * (f32)w->ctl.t / 65536.0f;
    w->ctl.dirs.z = dir.z * (f32)w->ctl.t / 65536.0f;
    if (w->ctl.frame >= RIB_ORB_START && o->mode < 0x10000) {
        fx_orbs_step((FxOrbView*)&w->ctl, cmd, o);
    }
    if (w->ctl.frame >= RIB_START && r->stage < 0x10000) {
        RIB_STEP(&w->ctl, cmd, r);
    }
    if (w->ctl.frame >= RIB_ORB_END && o->mode < 0xFFFF) {
        o->mode = 0xFFFF;
    }
    if (w->ctl.frame >= RIB_S5 && r->stage < 5) {
        r->stage = 5;
    }
    if (w->ctl.frame >= RIB_END && r->stage < 0xFFFF) {
        r->stage = 0xFFFF;
    }
    if (r->stage == 0x10000) {
        w->ctl.done = 0x10000;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame > 0xFA) {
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
