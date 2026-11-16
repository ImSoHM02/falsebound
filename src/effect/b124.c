/* Effect module b124: see effect/effect.h and docs/effect-lib.md. Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxduet.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/duet/fx_duet_init_lib.inc"
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xD38 */
#include "effect/lib/duet/fx_duet_step.inc" /* @text 0xF98 */
#include "effect/lib/duet/fx_duet_place.inc" /* @text 0x1ABC */
#include "effect/lib/volley/fx_volley_disc_draw_r2.inc" /* @text 0x1D40 */
#include "effect/lib/duet/fx_duet_rings_place.inc" /* @text 0x2294 */
#include "effect/lib/ring/fx_pairs128_place_r2.inc" /* @text 0x24D8 */
#include "effect/lib/ring/fx_pairs128_draw_r4.inc" /* @text 0x2760 */
#include "effect/lib/ring/fx_motes96_place.inc" /* @text 0x2B28 */
#include "effect/lib/orb/fx_orbs3_draw_r2.inc" /* @text 0x2D48 */
#include "effect/lib/duet/fx_duet_motes_place.inc" /* @text 0x342C */
#include "effect/lib/duet/fx_duet_motes_draw.inc" /* @text 0x372C */
#include "effect/lib/misc/fx_streaks_place.inc" /* @text 0x3A7C */
#include "effect/lib/duet/fx_duet_streaks_draw.inc" /* @text 0x3BB0 */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
static s32 fx_duet_init(FxWaveCtl* ctl, s32 cmd, FxDuetWork* w);
/* The start's attachment points (an inline helper in the original, as in b123 and b128: its values are temporaries). */
static inline void fx_b124_attach_points(void)
{
    s32 tgt_model;
    s32 src_model;

    tgt_model = effect_get_arg_c();
    src_model = effect_get_arg_b();
    battle_model_set_attach_joint(tgt_model, 0, 0x1B);
    battle_model_set_attach_joint(tgt_model, 1, 0x1A);
    battle_model_set_attach_joint(tgt_model, 2, 0x16);
    battle_model_set_attach_joint(tgt_model, 3, 0x15);
    battle_model_set_attach_joint(src_model, 0, 1);
}

/*
 * The effect function of b124: two shots from attachment points 0x1B and 0x16 of the first target (the streaks follow
 * the lines 0x1A-0x1B and 0x15-0x16) at attachment point 1 of the second. The start saves the camera's eye and
 * interest. The start call returns 0 at once (no frame runs on it). The second streak starts growing at frame 0x3E,
 * the first at 0x43; the duet runs from frame 0x32, its impact from 0x47, the streaks end at 0x5F and the fade-out
 * starts at 0x64. From frame 0x46 to 0x77 the camera bobs by (8 - 8 (f - 0x46) / 50) sin(f * 0x4000) and is put back
 * otherwise until the effect is over; it ends at frame 0x12C.
 */
s32 _unresolved(FxDuetTop* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxDuetWork* duet = &w->d;
    Vec dir;
    s32 frame_no;
    s32 tgt_model;
    s32 src_model;
    s32 ret;

    if (cmd >= 0) {
        cam_get_eye(0, &duet->cam[0]);
        cam_get_interest(0, &duet->cam[1]);
        fx_duet_init(&w->ctl, cmd, duet);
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
        fx_b124_attach_points();
        return 0;
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    tgt_model = effect_get_arg_c();
    src_model = effect_get_arg_b();
    battle_model_attach_pos(tgt_model, 0, &w->ctl.src);
    battle_model_attach_pos(src_model, 0, &w->ctl.p2);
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
    battle_model_attach_pos(tgt_model, 0, &duet->b[0]);
    battle_model_attach_pos(tgt_model, 1, &duet->a[0]);
    battle_model_attach_pos(tgt_model, 2, &duet->b[1]);
    battle_model_attach_pos(tgt_model, 3, &duet->a[1]);
    battle_model_attach_pos(tgt_model, 0, &duet->pos[0]);
    battle_model_attach_pos(tgt_model, 2, &duet->pos[1]);
    if (w->ctl.frame >= 0x3E && duet->on[1] < 13) {
        duet->on[1]++;
    }
    if (w->ctl.frame >= 0x43 && duet->on[0] < 13) {
        duet->on[0]++;
    }
    if (w->ctl.frame >= 50 && duet->stage < FX_STAGE_DONE) {
        fx_duet_step(&w->ctl, cmd, duet);
    }
    if (w->ctl.frame >= 0x47 && duet->stage < 5) {
        duet->stage = 5;
    }
    if (w->ctl.frame >= 0x5F && duet->stage < FX_STAGE_CLOSE) {
        duet->stage = FX_STAGE_CLOSE;
    }
    if (w->ctl.frame >= 0x64 && duet->stage < FX_STAGE_END) {
        duet->stage = FX_STAGE_END;
    }
    if (duet->stage == FX_STAGE_DONE) {
        w->ctl.done = FX_STAGE_DONE;
    } else {
        frame_no = w->ctl.frame;
        if (frame_no >= 0x46 && frame_no < 0x78) {
            f32 amp;
            f32 decay;
            f32 dz;
            f32 dx;

            dx = 0.0f * math_sin(frame_no << 13);
            decay = 8.0f * (f32)(frame_no - 0x46);
            amp = (8.0f - decay / 50.0f) * math_sin((w->ctl.frame << 14) + 0x4000);
            dz = 0.0f * math_sin(w->ctl.frame * 0x3000 + 0x4000);
            duet->cam[2] = duet->cam[0];
            duet->cam[3] = duet->cam[1];
            duet->cam[2].y = duet->cam[2].y + amp;
            duet->cam[3].y = duet->cam[3].y + amp;
            duet->cam[2].x = duet->cam[2].x + dx;
            duet->cam[3].x = duet->cam[3].x + dx;
            duet->cam[2].z = duet->cam[2].z + dz;
            duet->cam[3].z = duet->cam[3].z + dz;
            cam_set_eye(0, &duet->cam[2]);
            cam_set_interest(0, &duet->cam[3]);
        } else {
            cam_set_eye(0, &duet->cam[0]);
            cam_set_interest(0, &duet->cam[1]);
        }
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame >= 0x12C) {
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
#include "effect/lib/duet/fx_duet_init.inc" /* @text 0x574 */
