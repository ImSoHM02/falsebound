/*
 * Effect module z111. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x170 _unresolved */
#include "effect/lib/dpath/fx_dpath_init.inc" /* @text 0x8A0 */
#include "effect/lib/dpath/fx_dpath_step.inc" /* @text 0xEF8 */
#include "effect/lib/dpath/fx_dpath_place_a.inc" /* @text 0x15F4 */
#include "effect/lib/dpath/fx_dpath_draw_a.inc" /* @text 0x1900 */
#include "effect/lib/ring/fx_motes128d_place_r1.inc" /* @text 0x1CA4 */
#include "effect/lib/orb/fx_orbs256_draw_n4.inc" /* @text 0x1E98 */
#include "effect/lib/dpath/fx_dpath_swarm_place.inc" /* @text 0x2240 */
#include "effect/lib/orb/fx_orbs_draw_a_r2.inc" /* @text 0x23E4 */
/* The cloud library's start state: not called (stripped), its literals stay. */
#define fx_dual256_init_p1 fx_dual256_init_lib
#include "effect/lib/dual256/fx_dual256_init_p1.inc"
#undef fx_dual256_init_p1
#include "effect/lib/dual256/fx_dual256_step.inc" /* @text 0x26E8 */
#include "effect/lib/ring/fx_motes256_place.inc" /* @text 0x297C */
#include "effect/lib/orb/fx_orbs256_draw.inc" /* @text 0x2B94 */
#include "effect/lib/part/fx_swarm256_place.inc" /* @text 0x2F3C */
#include "effect/lib/orb/fx_orbs_draw_a_r1.inc" /* @text 0x30D8 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_2_r4.inc" /* @text 0x30 */

/* The cloud start is defined after _unresolved. */
static s32 fx_dual256_init(FxOrb64Ctl* ctl, s32 cmd, FxDual256Work* w);

/*
 * The effect function of z111 (the double path): the controller, the double path's work area (+0x30C) and the double 256
 * cloud's (fx_dual256_step) behind it. The start runs the path init, the cloud init and the collect (whose result is the
 * result). Each frame it takes the first target's two attachment points (their mean is the start point) and the second
 * mask's positions, turns start and end into the direction scaled by t / 65536, runs the cloud from frame 0 and the path
 * from frame 0x23; the stages are pushed on at fixed frames and the effect finishes when the path stage reaches 0x10000.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block of the pool (docs/effect-lib.md,
     * "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxDPathWork* w;
    FxDual256Work* o;
    Vec dir;
    s32 i;
    s32 ret;

    w = (FxDPathWork*)(ctl + 1);
    o = (FxDual256Work*)(w + 1);
    if (cmd >= 0) {
        ret = fx_dpath_init(ctl, cmd, w);
        if (ret == 0) {
            ret = fx_dual256_init(ctl, cmd, o);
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
    model_get_attach_pos(ctl->a[0], 0, &o->src[0]);
    model_get_attach_pos(ctl->a[0], 1, &o->src[1]);
    PSVECAdd(&o->src[0], &o->src[1], &ctl->src);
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
    if (ctl->frame >= 0 && o->stage < 0x10000) {
        fx_dual256_step(ctl, cmd, o);
    }
    if (ctl->frame >= 0x23 && w->stage < 0x10000) {
        fx_dpath_step(ctl, cmd, w);
    }
    if (ctl->frame >= 0x5A && o->stage < 0xFFFF) {
        o->stage = 0xFFFF;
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
    if (ctl->frame >= 0x5A && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
    }
    if (w->stage == 0x10000) {
        ctl->done = 0x10000;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 0xFA) {
        return 5;
    }
    if (ctl->running != 0) {
        return 3;
    }
    ret = 5;
    if (ctl->done != 0x10000) {
        ret = 0;
    }
    return ret;
}

#include "effect/lib/dual256/fx_dual256_init.inc" /* @text 0x528 */
