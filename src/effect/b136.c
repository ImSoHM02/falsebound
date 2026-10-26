/*
 * Effect module b136. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/grid128/fx_grid128_init_dead.inc"
#include "effect/lib/grid128/fx_grid_step_n1.inc" /* @text 0xB34 */
#include "effect/lib/grid128/fx_motes128n_place.inc" /* @text 0x10B4 */
#include "effect/lib/grid128/fx_sprites128_draw.inc" /* @text 0x145C */
#include "effect/lib/grid/fx_grid24_place_r2.inc" /* @text 0x181C */
#include "effect/lib/grid128/fx_grid24_draw_n1.inc" /* @text 0x1CB0 */
#include "effect/lib/init/fx_motes256_init_dead.inc"
#include "effect/lib/ring/fx_motes256_step.inc" /* @text 0x21A0 */
#include "effect/lib/ring/fx_motes256b_place.inc" /* @text 0x2788 */
#include "effect/lib/part/fx_part_draw_r1.inc" /* @text 0x2A14 */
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
/*
 * The effect function of b136: the controller with the two end points, the 128-mote grid effect's work area
 * (FxGrid128Work, 0x1B04 bytes at +0x30C) and the work area of the 256 motes that follows it. The motes run from
 * the start, the grid joins them at frame 0x41; both are told to stop later (frames 0x19 and 0x6E). The effect is
 * over when the grid is.
 */
/* The module's own inits are defined after _unresolved (the cloud init's new literal 30 ends the pool; the grid init
 * adds none). */
#include "effect/lib/init/fx_motes256_work.inc"
static s32 fx_grid_init_p7(FxWaveCtl* ctl, s32 unused, FxGrid128Work* w);
static s32 fx_motes256_init_p3(FxWaveCtl* ctl, s32 unused, FxMotes256Work* w);

typedef struct FxG128Work {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
    /* 0x30C */ FxGrid128Work grid;
} FxG128Work;

s32 _unresolved(FxG128Work* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxGrid128Work* g = &w->grid;
    FxMotes256Work* m = (FxMotes256Work*)(g + 1);
    Vec dir;
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        fx_grid_init_p7(&w->ctl, cmd, g);
        fx_motes256_init_p3(&w->ctl, cmd, m);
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
        fx_set_target_joints(4, 1);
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
    if (w->ctl.frame >= 0 && m->w1210 < 0x10000) {
        fx_motes256_step(&w->ctl, cmd, (FxMotes256bWork*)m);
    }
    if (w->ctl.frame >= 0x41 && g->mode < 0x10000) {
        fx_grid_step_n1((FxGridTop*)w, cmd, g);
    }
    if (w->ctl.frame >= 0x19 && m->w1210 < 0xFFFF) {
        m->w1210 = 0xFFFF;
    }
    if (w->ctl.frame >= 0x6E && g->mode < 0xFFFF) {
        g->mode = 0xFFFF;
    }
    if (g->mode == 0x10000) {
        w->ctl.done = 0x10000;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.running != 0) {
        return 3;
    }
    ret = 5;
    if (w->ctl.done != 0x10000) {
        ret = 0;
    }
    return ret;
}

#include "effect/lib/grid128/fx_grid_init_p7.inc" /* @text 0x358 */
#include "effect/lib/init/fx_motes256_init_p3.inc" /* @text 0x914 */
