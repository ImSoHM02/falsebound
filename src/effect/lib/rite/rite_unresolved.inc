/*
 * The effect function of the rite modules (b046, b087, b089, b121, b175): the controller with the two end
 * points, the rite effect's work area (FxRiteWork, 0x1F8 bytes at +0x30C) and the trail work area that follows
 * it. The module defines RU_RITE_INIT and RU_TRAIL_INIT (its two init bodies), RU_TEX (the model texture slot
 * asked for), RU_TR_GATE (the condition under which the trails are stepped, as text: `w->ctl.frame >= 0x14 &&`
 * or nothing), RU_TR_LT (the mode below which they are stepped, 0x10000), RU_RT_COND (the condition of the rite
 * update), RU_TR_END, RU_S4 and RU_S5 (the frames at which the trails are told to stop, the rite jumps to stage
 * 4 and then starts to close). Optional: RU_TEXS (the statements that ask for the model textures, default one
 * call with RU_TEX), RU_SRC (the statements that find the source point, default the first attachment point),
 * RU_LOCALS (their locals). Each module's constants differ, the code is the same.
 */
#ifndef RU_JOINTS
#define RU_JOINTS fx_set_target_joints(RU_TEX, 1);
#endif
#ifndef RU_SRC
#define RU_SRC battle_model_attach_pos(t0, 0, &w->ctl.src);
#endif
#ifndef RU_LOCALS
#define RU_LOCALS
#endif
#ifndef RU_TR_GATE
#define RU_TR_GATE
#endif
#ifndef RU_TR_LT
#define RU_TR_LT 0x10000
#endif

typedef struct FxRuWork {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x30C */ FxRiteWork rite;
} FxRuWork;

s32 _unresolved(FxRuWork* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxRiteWork* rt = &w->rite;
    FxTrailWork* tr = (FxTrailWork*)(rt + 1);
    Vec dir;
    RU_LOCALS
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        RU_RITE_INIT(&w->ctl, cmd, rt);
        RU_TRAIL_INIT(w, cmd, tr);
        w->ctl.done = 0;
        w->ctl.frame = 0;
        w->ctl.t = 0;
        w->ctl.scale.x = 1.0f;
        w->ctl.scale.y = 1.0f;
        w->ctl.scale.z = 1.0f;
        w->ctl.rx = 0;
        w->ctl.ry = 0;
        w->ctl.rz = 0;
        RU_JOINTS
        return 0;
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
    RU_SRC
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
    if (RU_TR_GATE tr->mode < RU_TR_LT) {
        fx_trails_step((FxTrailHost*)w, cmd, tr);
    }
    if (RU_RT_COND) {
        fx_rite_update(&w->ctl, cmd, rt);
    }
    if (w->ctl.frame >= RU_TR_END && tr->mode < 0xFFFF) {
        tr->mode = 0xFFFF;
    }
    if (w->ctl.frame >= RU_S4 && rt->stage < 4) {
        rt->stage = 4;
    }
    if (w->ctl.frame >= RU_S5 && rt->stage < FX_STAGE_END) {
        rt->stage = FX_STAGE_END;
    }
    if (rt->stage == FX_STAGE_END) {
        if (rt->fade < 0x4000) {
            rt->fade += 0x600;
        } else {
            rt->fade += 0x300;
        }
        if (0x8000 <= rt->fade) {
            rt->fade = 0x8000;
        }
    }
    if (rt->stage == FX_STAGE_DONE) {
        w->ctl.done = FX_STAGE_DONE;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (w->ctl.done != FX_STAGE_DONE) {
        ret = 0;
    }
    return ret;
}
