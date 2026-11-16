/*
 * The effect function of the grid modules (b012, b033, b042, b043, b139): the controller with the two end points,
 * the grid effect's work area (FxGridInitWork, 0x1404 bytes at +0x30C) and the work area of the orb rings that
 * follows it. The module defines GRU_GRID_INIT and GRU_ORB_INIT (its two init bodies), GRU_TEX (the model
 * texture slot asked for), GRU_O_START/GRU_G_START (first frame of the orb and grid steps), GRU_O_END/GRU_G_END
 * (frames at which the orb and grid steps are told to stop) and GRU_END (the frame at which the effect ends).
 * Each module's constants differ, the code is the same. Optional: GRU_TEXS (the statements that ask for the
 * model textures, default one call with GRU_TEX), GRU_POS (statements that move the source point after the
 * direction is derived, default none), GRU_LOCALS (their extra locals, declared before the rest)
 * and GRU_NO_OSTEP (the module never steps its orb rings, only the grid).
 */
#ifndef GRU_JOINTS
#define GRU_JOINTS fx_set_target_joints(GRU_TEX, 1);
#endif
#ifndef GRU_POS
#define GRU_POS
#endif
#ifndef GRU_LOCALS
#define GRU_LOCALS
#endif
typedef struct FxGrWork {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x30C */ FxGridInitWork grid;
} FxGrWork;

s32 _unresolved(FxGrWork* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxGridInitWork* g = &w->grid;
    FxOrbSet* o = (FxOrbSet*)(g + 1);
    GRU_LOCALS
    Vec dir;
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        GRU_GRID_INIT(&w->ctl, cmd, g);
        GRU_ORB_INIT(&w->ctl, cmd, (void*)o);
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
        GRU_JOINTS
        return 0;
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
    battle_model_attach_pos(t0, 0, &w->ctl.src);
    battle_model_attach_pos(t1, 0, &w->ctl.p2);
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
    GRU_POS
#ifndef GRU_NO_OSTEP
    if (w->ctl.frame >= GRU_O_START && o->mode < 0x10000) {
        fx_orbs_step((FxOrbView*)w, cmd, o);
    }
#endif
    if (w->ctl.frame >= GRU_G_START && g->mode < 0x10000) {
        fx_grid_step((FxGridTop*)w, cmd, (FxGridWork*)g);
    }
    if (w->ctl.frame >= GRU_O_END && o->mode < 0xFFFF) {
        o->mode = 0xFFFF;
    }
    if (w->ctl.frame >= GRU_G_END && g->mode < 0xFFFF) {
        g->mode = 0xFFFF;
    }
    if (g->mode == 0x10000) {
        w->ctl.done = FX_STAGE_DONE;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame >= GRU_END) {
        return EFFECT_RESULT_DONE;
    }
    if (w->ctl.running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (w->ctl.done != FX_STAGE_DONE) {
        ret = 0;
    }
    return ret;
}
