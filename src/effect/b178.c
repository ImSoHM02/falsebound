/*
 * Effect module b178. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxb178.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x484 */
#include "effect/lib/b178/fx_b178_init.inc" /* @text 0x6E4 */
#include "effect/lib/b178/fx_b178_step.inc" /* @text 0xFC4 */
#include "effect/lib/b178/fx_b178_orbit_dead.inc"
#include "effect/lib/b178/fx_b178_orbit_place.inc" /* @text 0x1460 */
#include "effect/lib/funnel/fx_orbit64_draw_n1.inc" /* @text 0x185C */
#include "effect/lib/b178/fx_b178_sparks_place.inc" /* @text 0x1C0C */
#include "effect/lib/b178/fx_b178_sparks_draw.inc" /* @text 0x1E24 */
#include "effect/lib/b178/fx_b178_field_dead.inc"
#include "effect/lib/b178/fx_b178_field_step.inc" /* @text 0x2138 */
#include "effect/lib/b178/fx_b178_field_draw.inc" /* @text 0x2230 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg.inc" /* @text 0x4 */
/* @text 0x28 _unresolved */

/* The start's attachment points (an inline helper in the original, as in b115/b123: its values are temporaries). */
static inline void fx_b178_attach_points(void)
{
    s32 t0;
    s32 t1;

    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
    model_set_attach_joint(t0, 0, 1);
    model_set_attach_joint(t1, 0, 1);
}

/*
 * The effect function of b178: the start sets debug level 4, clears the controller, sets attachment point 0 of both
 * targets to joint 1 and returns the result of the init. Each frame it updates the end points (the attachment points
 * directly, not through the import wrappers), runs the step, drops the field to y = -1200 at frame 0x1D and pushes the
 * stage to 10 at frame 0x3F; the effect reports itself done when the step sets the stage to 0x10000 and ends after
 * frame 0x7D0.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block before this function's own literals
     * (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    B178Work* w = (B178Work*)((u8*)ctl + 0x30C);
    Vec dir;
    s32 ha;
    s32 hb;
    s32 ret;
    int i;
    int j;

    if (cmd >= 0) {
        dbg_overlay_set(4);
        ctl->done = 0;
        ctl->frame = 0;
        ctl->t = 0;
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        ctl->rx = 0;
        ctl->ry = 0;
        ctl->rz = 0;
        fx_b178_attach_points();
        return fx_b178_init(ctl, cmd, w);
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    ha = effect_get_arg_c();
    hb = effect_get_arg_b();
    model_get_attach_pos(ha, 0, &ctl->src);
    model_get_attach_pos(hb, 0, &ctl->p2);
    PSVECSubtract(&ctl->p2, &ctl->src, &ctl->dir);
    if (ctl->frame == 0) {
        ctl->mid0 = ctl->src;
        ctl->dst = ctl->p2;
        ctl->dir0 = ctl->dir;
    }
    dir = ctl->dir;
    ctl->dirs.x = dir.x * (f32)ctl->t / 65536.0f;
    ctl->dirs.y = dir.y * (f32)ctl->t / 65536.0f;
    ctl->dirs.z = dir.z * (f32)ctl->t / 65536.0f;
    if (ctl->frame >= 0) {
        w->target = hb;
        fx_b178_step(ctl, cmd, w);
    }
    if (ctl->frame == 0x1D) {
        for (i = 0; i < 30; i++) {
            for (j = 0; j < 30; j++) {
                w->field[i][j].y = -1200.0f;
            }
        }
    }
    if (ctl->frame >= 0x3F && w->stage < 10) {
        w->stage = 10;
    }
    if (w->stage == 0x10000) {
        ctl->done = 0x10000;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame > 0x7D0) {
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
