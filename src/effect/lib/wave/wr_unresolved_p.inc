/*
 * The effect function of the wave-ring module b153: as the one of b018 (the two attachment points are looked up
 * every frame, their mean is the source in the first WRU_SRC_END frames, the effect ends with the controller). The
 * module defines WRU_INIT, WRU_TEX0, WRU_TEX1, WRU_SRC_END, WRU_TR_START, WRU_WV_START, WRU_TR_END, WRU_S1,
 * WRU_S2, WRU_S3 and WRU_END; FXTI_NAME names its trail init.
 */
typedef struct FxWrWork {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x30C */ FxWaveWork wave;
} FxWrWork;

s32 _unresolved(FxWrWork* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    Vec dir;
    Vec p0;
    Vec p1;
    FxWaveWork* wv = &w->wave;
    FxTrailWork* tr = (FxTrailWork*)(wv + 1);
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        WRU_INIT(&w->ctl, cmd, wv);
        FXTI_NAME(w, cmd, tr);
        w->ctl.done = 0;
        w->ctl.frame = 0;
        w->ctl.t = 0;
        w->ctl.scale.x = 1.0f;
        w->ctl.scale.y = 1.0f;
        w->ctl.scale.z = 1.0f;
        w->ctl.rx = 0;
        w->ctl.ry = 0;
        w->ctl.rz = 0;
        fx_set_target_joints2(WRU_TEX0, WRU_TEX1, 1);
        return 0;
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
    battle_model_attach_pos(t0, 0, &p0);
    battle_model_attach_pos(t0, 1, &p1);
    if (w->ctl.frame < WRU_SRC_END) {
        PSVECAdd(&p0, &p1, &w->ctl.src);
        w->ctl.src.x = w->ctl.src.x / 2.0f;
        w->ctl.src.y = w->ctl.src.y / 2.0f;
        w->ctl.src.z = w->ctl.src.z / 2.0f;
    }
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
    if (w->ctl.frame >= WRU_TR_START && tr->mode < 0x10000) {
        fx_trails_step((FxTrailHost*)w, cmd, tr);
    }
    if (w->ctl.frame >= WRU_WV_START && wv->stage < FX_STAGE_DONE) {
        fx_wave_update(&w->ctl, cmd, wv);
    }
    if (w->ctl.frame >= WRU_TR_END && tr->mode < 0xFFFF) {
        tr->mode = 0xFFFF;
    }
    if (w->ctl.frame >= WRU_S1 && wv->stage < 1) {
        wv->stage = 1;
    }
    if (w->ctl.frame >= WRU_S2 && wv->stage < 2) {
        wv->stage = 2;
    }
    if (w->ctl.frame >= WRU_S3 && wv->stage < 3) {
        wv->stage = 4;
    }
    if (w->ctl.frame >= WRU_END && wv->stage < FX_STAGE_END) {
        wv->stage = FX_STAGE_END;
    }
    if (wv->stage == FX_STAGE_END) {
        if (wv->fade < 0x4000) {
            wv->fade += 0x600;
        } else {
            wv->fade += 0x300;
        }
        if (0x8000 <= wv->fade) {
            wv->fade = 0x8000;
        }
    }
    if (wv->stage == FX_STAGE_DONE) {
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
