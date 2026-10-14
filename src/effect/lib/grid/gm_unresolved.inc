/*
 * The effect function of the grid modules that run a 256-mote group before the grid (b036, b038): the controller
 * with the two end points, the grid effect's work area (FxGridInitWork, 0x1404 bytes at +0x30C) and the work area
 * of the motes that follows it. `done` is the phase: 0 while the motes run, 1 once the grid takes over, 0x10000
 * when the effect is over. The module defines GM_GRID_INIT and GM_MOTES_INIT (its two init bodies), GM_TEX (the
 * model texture slot asked for), GM_INIT_RUNNING (set to 1 when the start also clears `running`), GM_MSTEP (the
 * statement that steps the motes, or nothing), GM_MEND (the statement that stops them, or nothing), GM_SWITCH
 * (the statement that starts the grid phase) and GM_G_END (the frame at which the grid is told to stop).
 */
#ifndef GM_MSTEP
#define GM_MSTEP
#endif
#ifndef GM_MEND
#define GM_MEND
#endif

typedef struct FxGmWork {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
    /* 0x30C */ FxGridInitWork grid;
} FxGmWork;

s32 _unresolved(FxGmWork* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxGridInitWork* g = &w->grid;
    FxMotes256Work* m = (FxMotes256Work*)(g + 1);
    Vec dir;
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        GM_GRID_INIT(&w->ctl, cmd, g);
        GM_MOTES_INIT(&w->ctl, cmd, m);
        w->ctl.done = 0;
#ifdef GM_INIT_RUNNING
        w->ctl.running = 0;
#endif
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
        fn_800ACEB0(t0, 0, GM_TEX);
        fn_800ACEB0(t1, 0, 1);
        return 0;
    }
    w->ctl.running = 0;
    fn_80093340(w->ctl.view);
    fn_800930D8(w->ctl.base);
    t0 = fn_800A8684();
    t1 = fn_800A86A4();
    fn_800ACE40(t0, 0, &w->ctl.src);
    fn_800ACE40(t1, 0, &w->ctl.p2);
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
    GM_MSTEP
    if (w->ctl.done >= 1) {
        fx_grid_step((FxGridTop*)w, cmd, (FxGridWork*)g);
    }
    GM_MEND
    GM_SWITCH
    if (w->ctl.frame >= GM_G_END && g->mode < 0xFFFF) {
        g->mode = 0xFFFF;
    }
    if (g->mode == 0x10000) {
        w->ctl.done = 0x10000;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.running != 0) {
        return 3;
    }
    ret = 5;
    if (w->ctl.done != 0x10000) {
        ret = 0;
    }
    return ret;
}
