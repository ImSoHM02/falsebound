/* _unresolved of the 48-particle trail: the module #defines TR48_JOINT0..7 (joints of the source model the particles
 * head for) and TR48_FRAME_RUN/TR48_FRAME_END (first frame of the step, frame that stops new particles). */
int _unresolved(FxTr48Work* w, int cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxTr48Fx* fx = &w->fx;
    s32 h0;
    int i;
    s32 h1;
    int ret;
    Vec t;

    if (cmd >= 0) {
        fx_tr48_init(w, cmd, fx);
        w->finished = 0;
        w->running = 0;
        w->frame = 0;
        w->spread = 0;
        w->unk218[0] = 1.0f;
        w->unk218[1] = 1.0f;
        w->unk218[2] = 1.0f;
        w->unk224[0] = 0;
        w->unk224[1] = 0;
        w->unk224[2] = 0;
        fx_tr48_set_joints(TR48_JOINT0, TR48_JOINT1, TR48_JOINT2, TR48_JOINT3, TR48_JOINT4, TR48_JOINT5, TR48_JOINT6,
                           TR48_JOINT7, 1);
        return 0;
    }
    w->running = 0;
    cam_copy_view_mtx(w->view);
    cam_get_billboard_mtx(w->facing);
    h0 = effect_get_arg_c();
    h1 = effect_get_arg_b();
    battle_model_attach_pos(h0, 0, &w->a);
    battle_model_attach_pos(h1, 0, &w->b);
    PSVECSubtract(&w->b, &w->a, &w->d);
    if (w->frame == 0) {
        w->a0 = w->a;
        w->b0 = w->b;
        w->d0 = w->d;
    }
    t = w->d;
    w->e.x = t.x * w->spread / 65536.0f;
    w->e.y = t.y * w->spread / 65536.0f;
    w->e.z = t.z * w->spread / 65536.0f;
    for (i = 0; i < 8; i++) {
        battle_model_attach_pos(h0, i, &fx->joint[i]);
    }
    if (w->frame >= TR48_FRAME_RUN && fx->progress < 0x10000) {
        fx_tr48_step(w, cmd, fx);
    }
    if (w->frame >= TR48_FRAME_END && fx->progress < 0xFFFF) {
        fx->progress = 0xFFFF;
    }
    if (fx->progress == 0x10000) {
        w->finished = 0x10000;
    }
    w->frame = w->frame + 1;
    w->frame = w->frame % 0x1000000;
    if (w->frame >= 0x12C) {
        return EFFECT_RESULT_DONE;
    }
    if (w->running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (w->finished != 0x10000) {
        ret = 0;
    }
    return ret;
}
