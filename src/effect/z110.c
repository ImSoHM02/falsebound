/* Effect module z110 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxslifer.h>
#include <effect/lib/fxslifer_beams.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x404): after fx_collect_targets below */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x564 */
#include "effect/lib/slifer_beams/fx_z110_init.inc" /* @text 0x7C4 */
#include "effect/lib/slifer_beams/fx_z110_update.inc" /* @text 0x1024 */
#include "effect/lib/slifer/fx_orbit64e_place_z110.inc" /* @text 0x1C94 */
#include "effect/lib/slifer/fx_orbit64e_draw_z110.inc" /* @text 0x2028 */
#include "effect/lib/ring/fx_rings2x2b_place_n2.inc" /* @text 0x23F4 */
#include "effect/lib/slifer/fx_rings2x2_draw_z110.inc" /* @text 0x25B4 */
#include "effect/lib/slifer/fx_strands32_place_z110.inc" /* @text 0x2A8C */
#include "effect/lib/slifer/fx_streams32_draw_z110.inc" /* @text 0x2E8C */
#include "effect/lib/orb/fx_helix64b_place_n2.inc" /* @text 0x33FC */
#include "effect/lib/orb/fx_helix64b_draw_r4.inc" /* @text 0x3650 */
#include "effect/lib/wave/fx_wave_shape_n1_r1.inc" /* @text 0x3964 */
#include "effect/lib/ring/fx_halo33_draw_r6.inc" /* @text 0x3B28 */
#include "effect/lib/slifer/fx_streams48_place_z110.inc" /* @text 0x3E34 */
#include "effect/lib/trail/fx_streams80_draw_r1.inc" /* @text 0x4298 */
#include "effect/lib/slifer/fx_discs10_place_z110.inc" /* @text 0x4638 */
#include "effect/lib/slifer/fx_discs10_draw_z110.inc" /* @text 0x48B8 */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

/*
 * The effect function of z110: the start collects the targets and, when that works, runs the start state
 * (fx_z110_init). Each frame it takes the first target's attachment point 0 as the source, on the first frame the
 * second mask's attachment points as the target points, and every frame their mean as the second point. It runs the
 * update from the first frame and pushes the stage on at fixed frames (1 at 10, 2 at 20, 3 at 54, 4 at 60, 5 at 72,
 * 0xFFFF at 150). The effect ends at frame 250, or when the stage reaches 0x10000.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxSlfCtl* ctl = (FxSlfCtl*)arg;
    FxZ110Work* w = (FxZ110Work*)(ctl + 1);
    Vec dir;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_collect_targets((FxTargets*)ctl);
        if (ret == 0) {
            return fx_z110_init(ctl, cmd, w);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
    if (ctl->frame == 0) {
        for (i = 0; i < ctl->nb; i++) {
            model_get_attach_pos(ctl->b[i], 0, &w->path[i]);
        }
    }
    ctl->p2.x = 0.0f;
    ctl->p2.y = 0.0f;
    ctl->p2.z = 0.0f;
    for (i = 0; i < ctl->nb; i++) {
        PSVECAdd(&w->path[i], &ctl->p2, &ctl->p2);
    }
    ctl->p2.x = ctl->p2.x / (f32)ctl->nb;
    ctl->p2.y = ctl->p2.y / (f32)ctl->nb;
    ctl->p2.z = ctl->p2.z / (f32)ctl->nb;
    PSVECSubtract(&ctl->p2, &ctl->src, &ctl->dir);
    if (ctl->frame == 0) {
        ctl->src0 = ctl->src;
        ctl->p20 = ctl->p2;
        ctl->dir0 = ctl->dir;
    }
    dir = ctl->dir;
    ctl->dirs.x = dir.x * (f32)ctl->t / 65536.0f;
    ctl->dirs.y = dir.y * (f32)ctl->t / 65536.0f;
    ctl->dirs.z = dir.z * (f32)ctl->t / 65536.0f;
    if (ctl->frame >= 0 && w->stage < FX_STAGE_DONE) {
        fx_z110_update(ctl, cmd, w);
    }
    if (ctl->frame >= 10 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 20 && w->stage < 2) {
        w->stage = 2;
    }
    if (ctl->frame >= 54 && w->stage < 3) {
        w->stage = 3;
    }
    if (ctl->frame >= 60 && w->stage < 4) {
        w->stage = 4;
    }
    if (ctl->frame >= 72 && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= 150 && w->stage < FX_STAGE_END) {
        w->stage = FX_STAGE_END;
    }
    if (w->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 250) {
        return EFFECT_RESULT_DONE;
    }
    if (ctl->running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (ctl->done != FX_STAGE_DONE) {
        ret = 0;
    }
    return ret;
}
