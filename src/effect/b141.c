/*
 * Effect module b141. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/dpath1/fx_dp1_init.inc" /* @text 0x71C */
#include "effect/lib/dpath1/fx_dp1_step.inc" /* @text 0xD1C */
#include "effect/lib/dpath1/fx_dp1_place_a.inc" /* @text 0x108C */
#include "effect/lib/dpath1/fx_dp1_draw_a.inc" /* @text 0x1380 */
#include "effect/lib/ring/fx_motes128d_place_r2.inc" /* @text 0x1724 */
#include "effect/lib/orb/fx_orbs256_draw_n3.inc" /* @text 0x1918 */
#include "effect/lib/dpath1/fx_dp1_swarm_place.inc" /* @text 0x1CC0 */
#include "effect/lib/orb/fx_orbs_draw_a_r4.inc" /* @text 0x1E64 */
#include "effect/lib/dpath1/fx_dp1b_init_dead.inc"
#include "effect/lib/dpath1/fx_dp1b_step.inc" /* @text 0x2168 */
#include "effect/lib/dpath1/fx_dp1b_place.inc" /* @text 0x23D8 */
#include "effect/lib/orb/fx_orbs256_draw_r1.inc" /* @text 0x25C4 */
#include "effect/lib/part/fx_swarm256_place_r1.inc" /* @text 0x296C */
#include "effect/lib/orb/fx_orbs_draw_a_r3.inc" /* @text 0x2B08 */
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

/* The module's init of the second state is defined after _unresolved (no new literal). */
static s32 fx_dp1b_init(FxWaveCtl* ctl, s32 unused, FxDP1bWork* w);

/*
 * The effect function of b141: the controller with the two end points, the single-stream double path's work area
 * (FxDP1Work, 0x2BDC bytes at +0x30C) and the second state with its two 128-mote clouds (FxDP1bWork). The second
 * state runs from the start, the double path joins at frame 0x6E; the second state is told to stop then, the double
 * path at frame 0x94 (stage 1) and 0x98 (stage 0xFFFF). The effect is over when the double path is.
 */
typedef struct FxB141Work {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
    /* 0x30C */ FxDP1Work dp;
    /* 0x2EE8 */ FxDP1bWork dpb;
} FxB141Work;

s32 _unresolved(FxB141Work* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxDP1Work* g = &w->dp;
    FxDP1bWork* m = (FxDP1bWork*)(g + 1);
    Vec dir;
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        fx_dp1_init(&w->ctl, cmd, g);
        fx_dp1b_init(&w->ctl, cmd, m);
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
        fx_set_target_joints3(0x43, 0x20, 0x31, 1);
        return 0;
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
    battle_model_attach_pos(t0, 0, &w->ctl.src);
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
    if (w->ctl.frame >= 0 && m->stage < 0x10000) {
        fx_dp1b_step((FxGridTop*)w, cmd, m);
    }
    if (w->ctl.frame >= 0x6E && g->stage < 0x10000) {
        fx_dp1_step((FxGridTop*)w, cmd, g);
    }
    if (w->ctl.frame >= 0x6E && m->stage < 0xFFFF) {
        m->stage = 0xFFFF;
    }
    if (w->ctl.frame >= 0x94 && g->stage < 1) {
        g->stage = 1;
    }
    if (w->ctl.frame >= 0x98 && g->stage < 0xFFFF) {
        g->stage = 0xFFFF;
    }
    if (g->stage == 0x10000) {
        w->ctl.done = 0x10000;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame >= 0xFA) {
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

#include "effect/lib/dpath1/fx_dp1b_init.inc" /* @text 0x3AC */
