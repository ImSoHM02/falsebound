/* Effect module b102 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxvolley.h>
#include <effect/lib/fxvolley_grid.h>

#include "effect/lib/pool_prefix.inc"

/* The vgrid start as an uncalled library copy: its literals open the pool (the module's own start, compiled into .init
 * after _unresolved, reuses them). */
#define fx_vgrid_init_b102 fx_vgrid_init_lib
#include "effect/lib/volley_grid/fx_vgrid_init_b102.inc"
#undef fx_vgrid_init_b102

#include "effect/lib/volley_grid/fx_vgrid_step_b102.inc" /* @text 0x920 */
#include "effect/lib/grid/fx_grid24_place_n1.inc" /* @text 0x1298 */
#include "effect/lib/volley_grid/fx_vgrid_grid_draw_b102.inc" /* @text 0x1734 */
#include "effect/lib/volley_grid/fx_vgrid_place_b102.inc" /* @text 0x1C8C */
#include "effect/lib/volley_grid/fx_vgrid_trail1_draw_b102.inc" /* @text 0x1F58 */
#include "effect/lib/volley/fx_volley_trail_place_r3.inc" /* @text 0x22D0 */
#include "effect/lib/volley_grid/fx_vgrid_trail2_draw_b102.inc" /* @text 0x2530 */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x328) */

typedef struct B102Work {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x30C */ FxVgWork102 v;
} B102Work;

static s32 fx_vgrid_init_b102(FxWaveCtl* ctl, s32 cmd, FxVgWork102* w);

/*
 * b102: one shot (the work area has room for four) from the first target's attachment point 0x26 to the second
 * target, with its two trails. The step runs from frame 0x32, the shot leaves at frame 0x3C, the grid round the target
 * starts at frame 0x7B, the fade-out at 0xA5.
 */
s32 _unresolved(B102Work* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    Vec dir;
    FxVgWork102* vgrid = &w->v;
    s32 tgt_model;
    s32 src_model;
    s32 ret;

    if (cmd >= 0) {
        fx_vgrid_init_b102(&w->ctl, cmd, vgrid);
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
        fx_set_target_joints(0x26, 1);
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
    if (w->ctl.frame >= 0x3C && vgrid->go[0] == 0) {
        vgrid->go[0] = 1;
    }
    if (w->ctl.frame >= 0x32 && vgrid->stage < FX_STAGE_DONE) {
        fx_vgrid_step_b102(&w->ctl, cmd, vgrid);
    }
    if (w->ctl.frame >= 0x7B && vgrid->stage < 1) {
        vgrid->stage = 1;
    }
    if (w->ctl.frame >= 0xA5 && vgrid->stage < FX_STAGE_END) {
        vgrid->stage = FX_STAGE_END;
    }
    if (vgrid->stage == FX_STAGE_DONE) {
        w->ctl.done = FX_STAGE_DONE;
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

#include "effect/lib/volley_grid/fx_vgrid_init_b102.inc" /* @text 0x358 */
