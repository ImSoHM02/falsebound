/*
 * Effect module z267. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxz267.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x548 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x6E4 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x944 */
#include "effect/lib/z267/fx_z267_init.inc" /* @text 0xCC0 */
#include "effect/lib/z267/fx_z267_step.inc" /* @text 0x134C */
#include "effect/lib/mb/fx_mb_place_r2.inc" /* @text 0x2004 */
#include "effect/lib/z267/fx_mb_draw_z267.inc" /* @text 0x2268 */
#include "effect/lib/orb/fx_model8_mtx_r9.inc" /* @text 0x27D4 */
#include "effect/lib/z267/fx_model12_draw_z267.inc" /* @text 0x2AB0 */
#include "effect/lib/z267/fx_motes64_place_z267.inc" /* @text 0x2DC4 */
#include "effect/lib/z267/fx_sparks64_draw_z267.inc" /* @text 0x2FA8 */
#include "effect/lib/scr9/fx_scr9_place_r2.inc" /* @text 0x32C0 */
#include "effect/lib/z267/fx_scr9_draw_z267.inc" /* @text 0x35E4 */
#include "effect/lib/z267/fx_helix32_place_z267.inc" /* @text 0x3A44 */
#include "effect/lib/orb/fx_helix64b_draw_n1.inc" /* @text 0x3C4C */
#include "effect/lib/z267/fx_rings2x2_place_z267.inc" /* @text 0x3F60 */
#include "effect/lib/ring/fx_band2_draw_r2.inc" /* @text 0x411C */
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
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

/* @text 0x160 _unresolved (size 0x3E8) */
/*
 * The effect function of z267: the controller with the source (a[0]) and up to six target slots (b), the work area of
 * fx_z267_step at +0x30C. The start collects the targets and, when it succeeds, runs the init. Each frame takes the
 * source point, the target points (only on the first frame) and their mean, aims the controller's line, runs the step
 * while the effect is not over, pushes the stage on at fixed frames and closes the effect when the step has finished;
 * it ends at frame 250.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxZ267Ctl* ctl = (FxZ267Ctl*)arg;
    FxZ267Work* w = (FxZ267Work*)(ctl + 1);
    Vec dir;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_collect_targets(ctl);
        if (ret == 0) {
            return fx_z267_init(ctl, cmd, w);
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
            model_get_attach_pos(ctl->b[i], 0, &w->bpos[i]);
        }
    }
    ctl->p2.x = 0.0f;
    ctl->p2.y = 0.0f;
    ctl->p2.z = 0.0f;
    for (i = 0; i < ctl->nb; i++) {
        PSVECAdd(&w->bpos[i], &ctl->p2, &ctl->p2);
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
    if (ctl->frame >= 0 && w->stage < 0x10000) {
        fx_z267_step(ctl, cmd, w);
    }
    if (ctl->frame >= 10 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 0x1E && w->stage < 2) {
        w->stage = 2;
    }
    if (ctl->frame >= 0x2D && w->stage < 3) {
        w->stage = 3;
    }
    if (ctl->frame >= 0x5A && w->stage < 0xFFFE) {
        w->stage = 0xFFFE;
    }
    if (ctl->frame >= 0x64 && w->stage < 0xFFFF) {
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
