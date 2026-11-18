/* Effect module b023 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxscreen_mesh_sparks.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/screen_mesh_sparks/fx_scr23_init_dead.inc"
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xD2C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xEC8 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1128 */
#include "effect/lib/screen_mesh_sparks/fx_scr23_step.inc" /* @text 0x14A4 */
#include "effect/lib/orb/fx_disc_tables_place_r1.inc" /* @text 0x2190 */
#include "effect/lib/screen_mesh/fx_scrgrid_draw_r1.inc" /* @text 0x246C */
#include "effect/lib/orb/fx_model8_mtx_r2.inc" /* @text 0x2A14 */
#include "effect/lib/orb/fx_model8_draw_r1.inc" /* @text 0x2D3C */
#include "effect/lib/screen_mesh_sparks/fx_scr23_motes_place.inc" /* @text 0x30AC */
#include "effect/lib/orb/fx_orbs256_draw_n2.inc" /* @text 0x32BC */
#include "effect/lib/screen_ribbon/fx_scr9_place_r1.inc" /* @text 0x366C */
#include "effect/lib/screen_mesh_sparks/fx_scr23_sparks_place.inc" /* @text 0x3990 */
#include "effect/lib/screen_mesh_sparks/fx_scr23_sparks_draw.inc" /* @text 0x3BD0 */
#include "effect/lib/funnel/fx_orbit64b_place_r1.inc" /* @text 0x3F78 */
#include "effect/lib/funnel/fx_orbit64b_draw_r1.inc" /* @text 0x43CC */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (below) */

/* The controller and b023's work area (+0x30C). */
typedef struct FxB023Work {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x30C */ FxScr23Top b;
} FxB023Work;

/* The module's own start (at 0x400) is compiled after _unresolved: its 32.0f ends the pool. */
static s32 fx_scr23_init(void* unused0, s32 unused1, FxScr23Top* w);

/*
 * The effect function of b023: the b032 family's (funnel/beam_unresolved.inc) with b023's work area and timing. The
 * start sets attachment points 0x35, 0x43 and 1 of the first target and 1 of the second. Each frame takes the second
 * target's point as the target, attachment points 0 and 1 of the first target as the motes' starts, and while the
 * stage is below 2 attachment point 2 of the first target, 20 units higher, as the source. Stages: 1 at frame 0x4C, 2
 * at 0x4E, 4 at 0x7F (and the motes stop restarting), 0xFFFF at 0xD2, over at 0xFB, which also ends the effect.
 */
s32 _unresolved(FxB023Work* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxScr23Top* scr = &w->b;
    Vec dir;
    s32 tgt_model;
    s32 src_model;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_scr23_init(&w->ctl, cmd, scr);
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
            fx_set_target_joints3(0x35, 0x43, 1, 1);
            ret = 0;
        }
        return ret;
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    tgt_model = effect_get_arg_c();
    src_model = effect_get_arg_b();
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
    battle_model_attach_pos(tgt_model, 0, &scr->sel[0]);
    battle_model_attach_pos(tgt_model, 1, &scr->sel[1]);
    if (scr->stage < 2) {
        battle_model_attach_pos(tgt_model, 2, &w->ctl.src);
        w->ctl.src.y += 20.0f;
    }
    if (w->ctl.frame >= 0 && scr->stage < FX_STAGE_DONE) {
        fx_scr23_step(&w->ctl, cmd, scr);
    }
    if (w->ctl.frame >= 0x4C && scr->stage < 1) {
        scr->stage = 1;
    }
    if (w->ctl.frame >= 0x4E && scr->stage < 2) {
        scr->stage = 2;
    }
    if (w->ctl.frame >= 0x7F && scr->stage < 4) {
        scr->stage = 4;
    }
    if (w->ctl.frame >= 0x7F && scr->flag_m == 0) {
        scr->flag_m = 1;
    }
    if (w->ctl.frame >= 0xD2 && scr->stage < FX_STAGE_END) {
        scr->stage = FX_STAGE_END;
    }
    if (w->ctl.frame >= 0xFB && scr->stage < FX_STAGE_DONE) {
        scr->stage = FX_STAGE_DONE;
        w->ctl.running = 0;
    }
    if (scr->stage == FX_STAGE_DONE) {
        w->ctl.done = FX_STAGE_DONE;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame >= 0xFB) {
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

#include "effect/lib/screen_mesh_sparks/fx_scr23_init.inc" /* @text 0x400 */
