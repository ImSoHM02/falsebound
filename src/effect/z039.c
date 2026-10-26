/*
 * Effect module z039. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* The grid's library start state (same body as z039's own, as in b015): not called (stripped), its literals stay. */
#define fx_grid2_init fx_grid2_init_lib
#include "effect/lib/grid2/fx_grid2_init.inc"
#undef fx_grid2_init
#include "effect/lib/grid2/fx_grid2_step.inc" /* @text 0xD1C */
#include "effect/lib/grid2/fx_grid2_motes_place.inc" /* @text 0x11D8 */
#include "effect/lib/sprite/fx_sprites64_draw_r2.inc" /* @text 0x1630 */
#include "effect/lib/grid2/fx_grid2_place.inc" /* @text 0x19D4 */
#include "effect/lib/grid2/fx_grid2_draw.inc" /* @text 0x1E30 */
#include "effect/lib/init/fx_motes256_init_dead.inc"
#include "effect/lib/ring/fx_motes256_step.inc" /* @text 0x232C */
#include "effect/lib/ring/fx_motes256b_place.inc" /* @text 0x2914 */
#include "effect/lib/part/fx_part_draw_r1.inc" /* @text 0x2BA0 */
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
#include "effect/lib/init/fx_collect_targets_2_p1.inc" /* @text 0x30 */
/* @text 0x190 _unresolved (below) */

/* The two starts are defined after _unresolved. */
static s32 fx_grid2_init(FxOrb64Ctl* ctl, s32 cmd, FxGrid2Work* w);
struct FxMotes256Work_p2;
static s32 fx_motes256_init_p2(FxWaveCtl* ctl, s32 unused, struct FxMotes256Work_p2* w);

/*
 * The effect function of z039 (the mote grid): the controller, the grid's work area (+0x30C) and the 256-mote whirl's
 * (fx_motes256_step) behind it. The start runs the grid init, the whirl init and the collect (whose result is the
 * result). Each frame it takes the first target's attachment point and the second mask's positions (on the first
 * frame), their mean as the second point, turns the two into the direction scaled by t / 65536, runs the whirl from
 * frame 0x12 and the grid from frame 0x5A; the stages are pushed on at fixed frames and the effect finishes when the
 * grid stage reaches 0x10000.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxGrid2Work* w;
    FxMotes256bWork* o;
    Vec dir;
    s32 i;
    s32 ret;

    w = (FxGrid2Work*)(ctl + 1);
    o = (FxMotes256bWork*)(w + 1);
    if (cmd >= 0) {
        fx_grid2_init(ctl, cmd, w);
        fx_motes256_init_p2((FxWaveCtl*)ctl, cmd, (void*)o);
        return fx_collect_targets_2_p1((FxTargets*)ctl, cmd);
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
    if (ctl->frame == 0) {
        for (i = 0; i < ctl->nb; i++) {
            model_get_attach_pos(ctl->b[i], 0, &w->mpos[i]);
        }
    }
    ctl->p2.x = 0.0f;
    ctl->p2.y = 0.0f;
    ctl->p2.z = 0.0f;
    for (i = 0; i < ctl->nb; i++) {
        PSVECAdd(&w->mpos[i], &ctl->p2, &ctl->p2);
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
    model_get_attach_pos(ctl->a[0], 2, (Vec*)&ctl->pad8c[0]);
    model_get_attach_pos(ctl->a[0], 3, (Vec*)&ctl->pad8c[0xC0]);
    if (ctl->frame >= 0x12 && o->mode < 0x10000) {
        model_get_attach_pos(ctl->a[0], 3, &ctl->src);
        fx_motes256_step((FxWaveCtl*)ctl, cmd, o);
    }
    model_get_attach_pos(ctl->a[0], 2, &w->far_pos);
    model_get_attach_pos(ctl->a[0], 0, &w->bpos[0]);
    model_get_attach_pos(ctl->a[0], 1, &w->bpos[1]);
    if (ctl->frame >= 0x5A) {
        fx_grid2_step(ctl, cmd, w);
    }
    if (ctl->frame >= 0x32 && o->mode < 0xFFFF) {
        o->mode = 0xFFFF;
    }
    if (ctl->frame >= 0x7A && w->sub == 0) {
        w->sub = 1;
    }
    if (ctl->frame >= 0x9B && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
    }
    if (w->stage == 0x10000) {
        ctl->done = 0x10000;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->running != 0) {
        return 3;
    }
    ret = 5;
    if (ctl->done != 0x10000) {
        ret = 0;
    }
    return ret;
}

#include "effect/lib/grid2/fx_grid2_init.inc" /* @text 0x5AC */
#include "effect/lib/init/fx_motes256_init_p2.inc" /* @text 0xB00 */
