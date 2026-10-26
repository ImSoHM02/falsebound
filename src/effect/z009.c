/*
 * Effect module z009. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxfs9.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x170 _unresolved (size 0x3E4) */
#include "effect/lib/fs9/fx_fs9_init.inc" /* @text 0x554 */
#include "effect/lib/fs9/fx_fs9_update.inc" /* @text 0xCA4 */
#include "effect/lib/fs9/fx_fs9_c_place.inc" /* @text 0x128C */
#include "effect/lib/fs9/fx_fs9_c_draw.inc" /* @text 0x1658 */
#include "effect/lib/fs9/fx_fs9_a_place.inc" /* @text 0x1D38 */
#include "effect/lib/fs9/fx_fs9_a_draw.inc" /* @text 0x2160 */
#include "effect/lib/fs9/fx_fs9_b_place.inc" /* @text 0x266C */
#include "effect/lib/fs9/fx_fs9_b_draw.inc" /* @text 0x287C */
#include "effect/lib/fs9/fx_fs9_d_place.inc" /* @text 0x2DC0 */
#include "effect/lib/fs9/fx_fs9_d_draw.inc" /* @text 0x2F90 */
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
#include "effect/lib/init/fx_collect_targets_2_r5.inc" /* @text 0x30 */

/*
 * The effect function of z009: the controller (FxOrb64Ctl) and the flames (+0x30C, fx_fs9_*). The start collects the
 * targets and runs the flames' start. Each frame takes the attachment point 0 of the attacker's first model as the
 * source, its attachment points 0 and 1 for the flames, the attachment points of the second target mask (first frame
 * only) and their mean as the second point, runs the flames while they are not done and pushes their stage at frames
 * 0x1B, 0x1F, 0x36 and 0x5A; it finishes when the flames are done and gives up after 200 frames.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxFs9Work* w;
    Vec dir;
    s32 i;
    s32 ret;

    w = (FxFs9Work*)(ctl + 1);
    if (cmd >= 0) {
        ret = fx_collect_targets_2_r5((FxTargets*)ctl);
        if (ret == 0) {
            return fx_fs9_init(ctl, cmd, w);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
    model_get_attach_pos(ctl->a[0], 0, &w->p0);
    model_get_attach_pos(ctl->a[0], 1, &w->p1);
    if (ctl->frame == 0) {
        for (i = 0; i < ctl->nb; i++) {
            model_get_attach_pos(ctl->b[i], 0, &w->tgt[i]);
        }
    }
    ctl->p2.x = 0.0f;
    ctl->p2.y = 0.0f;
    ctl->p2.z = 0.0f;
    for (i = 0; i < ctl->nb; i++) {
        PSVECAdd(&w->tgt[i], &ctl->p2, &ctl->p2);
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
        fx_fs9_update(ctl, cmd, w);
    }
    if (ctl->frame >= 0x1B && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 0x1F && w->stage < 2) {
        w->stage = 2;
    }
    if (ctl->frame >= 0x36 && w->stage < 3) {
        w->stage = 3;
    }
    if (ctl->frame >= 0x5A && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
    }
    if (w->stage == 0x10000) {
        ctl->done = 0x10000;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 0xC8) {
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
