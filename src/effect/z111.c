/* Effect module z111 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x170 _unresolved */
#include "effect/lib/double_path/fx_dpath_init.inc" /* @text 0x8A0 */
#include "effect/lib/double_path/fx_dpath_step.inc" /* @text 0xEF8 */
#include "effect/lib/double_path/fx_dpath_place_a.inc" /* @text 0x15F4 */
#include "effect/lib/double_path/fx_dpath_draw_a.inc" /* @text 0x1900 */
#include "effect/lib/ring/fx_motes128d_place_r1.inc" /* @text 0x1CA4 */
#include "effect/lib/orb/fx_orbs256_draw_n4.inc" /* @text 0x1E98 */
#include "effect/lib/double_path/fx_dpath_swarm_place.inc" /* @text 0x2240 */
#include "effect/lib/orb/fx_orbs_draw_a_r2.inc" /* @text 0x23E4 */
/* The cloud library's start state: not called (stripped), its literals stay. */
#define fx_dual256_init_p1 fx_dual256_init_lib
#include "effect/lib/twin_clouds/fx_dual256_init_p1.inc"
#undef fx_dual256_init_p1
#include "effect/lib/twin_clouds/fx_dual256_step.inc" /* @text 0x26E8 */
#include "effect/lib/ring/fx_motes256_place.inc" /* @text 0x297C */
#include "effect/lib/orb/fx_orbs256_draw.inc" /* @text 0x2B94 */
#include "effect/lib/particle_swarm/fx_swarm256_place.inc" /* @text 0x2F3C */
#include "effect/lib/orb/fx_orbs_draw_a_r1.inc" /* @text 0x30D8 */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_2_r4.inc" /* @text 0x30 */

/* The cloud start is defined after _unresolved. */
static s32 fx_dual256_init(FxOrb64Ctl* ctl, s32 cmd, FxDual256Work* w);

/*
 * The effect function of z111 (the double path): the controller, the double path's work area (+0x30C) and the double
 * 256 cloud's (fx_dual256_step) behind it. The start runs the path init, the cloud init and the collect (whose result
 * is the result). Each frame it takes the first target's two attachment points (their mean is the start point) and the
 * second mask's positions, turns start and end into the direction scaled by t / 65536, runs the cloud from frame 0 and
 * the path from frame 0x23. The stages are pushed on at fixed frames and the effect finishes when the path stage
 * reaches 0x10000.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block of the pool (docs/effect-lib.md,
     * "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxDPathWork* w;
    FxDual256Work* dual;
    Vec dir;
    s32 i;
    s32 ret;

    w = (FxDPathWork*)(ctl + 1);
    dual = (FxDual256Work*)(w + 1);
    if (cmd >= 0) {
        ret = fx_dpath_init(ctl, cmd, w);
        if (ret == 0) {
            ret = fx_dual256_init(ctl, cmd, dual);
        }
        if (ret == 0) {
            ret = fx_collect_targets_2_r4((FxTargets*)ctl, cmd);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &dual->src[0]);
    model_get_attach_pos(ctl->a[0], 1, &dual->src[1]);
    PSVECAdd(&dual->src[0], &dual->src[1], &ctl->src);
    ctl->src.x = ctl->src.x / 2.0f;
    ctl->src.y = ctl->src.y / 2.0f;
    ctl->src.z = ctl->src.z / 2.0f;
    for (i = 0; i < ctl->nb; i++) {
        model_get_attach_pos(ctl->b[i], 0, &w->bpos[i]);
    }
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
    if (ctl->frame >= 0 && dual->stage < FX_STAGE_DONE) {
        fx_dual256_step(ctl, cmd, dual);
    }
    if (ctl->frame >= 0x23 && w->stage < FX_STAGE_DONE) {
        fx_dpath_step(ctl, cmd, w);
    }
    if (ctl->frame >= 0x5A && dual->stage < FX_STAGE_END) {
        dual->stage = FX_STAGE_END;
    }
    if (ctl->frame >= 0x2D && w->moving_a == 0) {
        w->moving_a = 1;
    }
    if (ctl->frame >= 0x46 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 0x50 && w->moving_b == 0) {
        w->moving_b = 1;
    }
    if (ctl->frame >= 0x5A && w->stage < FX_STAGE_END) {
        w->stage = FX_STAGE_END;
    }
    if (w->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 0xFA) {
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

#include "effect/lib/twin_clouds/fx_dual256_init.inc" /* @text 0x528 */
