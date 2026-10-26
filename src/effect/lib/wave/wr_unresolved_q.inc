/*
 * The effect function of the wave-ring modules whose source point is the mean of two attachment points of the
 * target while the wave grows (b030, b158). The module defines WRU_INIT, WRU_TEX0 and WRU_TEX1 (the model
 * texture slots asked for), WRU_SRC_END (frames in which the source follows the mean), WRU_CALLS_IN_IF when the
 * two attachment lookups happen only in those frames, WRU_TR_START/WRU_WV_START, WRU_TR_END, WRU_S1, WRU_S2,
 * WRU_S3 (+ WRU_S3_LT) and WRU_END as in wave/wr_unresolved.inc; FXTI_NAME names its trail init.
 * WRU_PT_COUNT sizes the attachment-point array (b158's has a third, unused point: the frame's int-to-float
 * temps sit 8 bytes higher, lane SL77).
 */
#ifndef WRU_PT_COUNT
#define WRU_PT_COUNT 2
#endif
typedef struct FxWrWork {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
    /* 0x30C */ FxWaveWork wave;
} FxWrWork;

s32 _unresolved(FxWrWork* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    Vec pt[WRU_PT_COUNT];
    Vec dir;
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
    battle_model_attach_pos(effect_get_arg_b(), 0, &w->ctl.p2);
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
#ifdef WRU_CALLS_IN_IF
    if (w->ctl.frame < WRU_SRC_END) {
        battle_model_attach_pos(t0, 0, &pt[0]);
        battle_model_attach_pos(t0, 1, &pt[1]);
        PSVECAdd(&pt[0], &pt[1], &w->ctl.src);
        w->ctl.src.x = w->ctl.src.x / 2.0f;
        w->ctl.src.y = w->ctl.src.y / 2.0f;
        w->ctl.src.z = w->ctl.src.z / 2.0f;
    }
#else
    battle_model_attach_pos(t0, 0, &pt[0]);
    battle_model_attach_pos(t0, 1, &pt[1]);
    if (w->ctl.frame < WRU_SRC_END) {
        PSVECAdd(&pt[0], &pt[1], &w->ctl.src);
        w->ctl.src.x = w->ctl.src.x / 2.0f;
        w->ctl.src.y = w->ctl.src.y / 2.0f;
        w->ctl.src.z = w->ctl.src.z / 2.0f;
    }
#endif
    if (w->ctl.frame >= WRU_TR_START && tr->mode < 0x10000) {
        fx_trails_step((FxTrailHost*)w, cmd, tr);
    }
    if (w->ctl.frame >= WRU_WV_START && wv->stage < 0x10000) {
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
    if (w->ctl.frame >= WRU_S3 && wv->stage < WRU_S3_LT) {
        wv->stage = 4;
    }
    if (w->ctl.frame >= WRU_END && wv->stage < 0xFFFF) {
        wv->stage = 0xFFFF;
    }
    if (wv->stage == 0xFFFF) {
        if (wv->fade < 0x4000) {
            wv->fade += 0x600;
        } else {
            wv->fade += 0x300;
        }
        if (0x8000 <= wv->fade) {
            wv->fade = 0x8000;
        }
    }
    if (wv->stage == 0x10000) {
        w->ctl.done = 0x10000;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame == 0x12C) {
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
