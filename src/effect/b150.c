/*
 * Effect module b150. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/grid128/fx_grid_init_p7.inc" /* not called: the grid library start state (b136's), stripped by the linker; its literals stay */
#include "effect/lib/grid150/fx_grid150_step.inc" /* @text 0xD04 */
#include "effect/lib/grid150/fx_grid150_motes_place.inc" /* @text 0x1450 */
#include "effect/lib/grid150/fx_grid150_sprites_draw.inc" /* @text 0x17E8 */
#include "effect/lib/grid/fx_grid24_place_r3.inc" /* @text 0x1CA8 */
#include "effect/lib/grid/fx_grid24_draw_r2.inc" /* @text 0x213C */
#include "effect/lib/dpath1/fx_dp1b_init_dead.inc"
#include "effect/lib/dpath1/fx_dp1b_step.inc" /* @text 0x25F4 */
#include "effect/lib/dpath1/fx_dp1b_place.inc" /* @text 0x2864 */
#include "effect/lib/orb/fx_orbs256_draw_r1.inc" /* @text 0x2A50 */
#include "effect/lib/part/fx_swarm256_place_r1.inc" /* @text 0x2DF8 */
#include "effect/lib/orb/fx_orbs_draw_a_r3.inc" /* @text 0x2F94 */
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

/* The module's own inits are defined after _unresolved (their new literals 20 and 5 end the pool). */
static s32 fx_grid_init_p8(FxWaveCtl* ctl, s32 unused, FxGB150Work* w);
static s32 fx_dp1b_init_p1(FxWaveCtl* ctl, s32 unused, FxDP1bWork* w);

/*
 * The effect function of b150: the controller with the two end points, b150's grid effect (FxGB150Work, 0x1420 bytes at
 * +0x30C) and b141's second state with its two clouds (FxDP1bWork). The clouds run from the start, the grid joins at
 * frame 0x30 (the clouds are told to stop at 0x32); the grid gets mode 1 at 0x5D and is told to stop at 0x73. The effect
 * is over when the grid is.
 */
typedef struct FxB150Work {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
    /* 0x30C */ FxGB150Work grid;
    /* 0x72C */ FxDP1bWork dpb;
} FxB150Work;

s32 _unresolved(FxB150Work* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxGB150Work* g = &w->grid;
    FxDP1bWork* m = (FxDP1bWork*)(g + 1);
    Vec dir;
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        fx_grid_init_p8(&w->ctl, cmd, g);
        fx_dp1b_init_p1(&w->ctl, cmd, m);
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
        fx_set_target_joints3(0x2A, 0x20, 0x31, 1);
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
    battle_model_attach_pos(t0, 1, &g->bpos[0]);
    battle_model_attach_pos(t0, 2, &g->bpos[1]);
    if (w->ctl.frame >= 0 && m->stage < 0x10000) {
        fx_dp1b_step((FxGridTop*)w, cmd, m);
    }
    if (w->ctl.frame >= 0x30 && g->mode < 0x10000) {
        fx_grid150_step((FxGridTop*)w, cmd, g);
    }
    if (w->ctl.frame >= 0x32 && m->stage < 0xFFFF) {
        m->stage = 0xFFFF;
    }
    if (w->ctl.frame >= 0x5D && g->mode < 1) {
        g->mode = 1;
    }
    if (w->ctl.frame >= 0x73 && g->mode < 0xFFFF) {
        g->mode = 0xFFFF;
    }
    if (g->mode == 0x10000) {
        w->ctl.done = 0x10000;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame >= 0xC8) {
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

#include "effect/lib/grid150/fx_grid_init_p8.inc" /* @text 0x3CC */

#include "effect/lib/dpath1/fx_dp1b_init_p1.inc" /* @text 0x984 */
