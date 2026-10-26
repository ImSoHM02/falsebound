/*
 * Effect module b126. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxduet.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/duet/fx_duet_init_lib.inc"
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xC4C */
#include "effect/lib/duet/fx_duet_step_r1.inc" /* @text 0xEAC */
#include "effect/lib/duet/fx_duet_place.inc" /* @text 0x19D0 */
#include "effect/lib/volley/fx_volley_disc_draw_r2.inc" /* @text 0x1C54 */
#include "effect/lib/duet/fx_duet_rings_place.inc" /* @text 0x21A8 */
#include "effect/lib/ring/fx_pairs128_place_r2.inc" /* @text 0x23EC */
#include "effect/lib/ring/fx_pairs128_draw_r7.inc" /* @text 0x2674 */
#include "effect/lib/ring/fx_motes96_place.inc" /* @text 0x2A3C */
#include "effect/lib/orb/fx_orbs3_draw_r2.inc" /* @text 0x2C5C */
#include "effect/lib/duet/fx_duet_motes_place.inc" /* @text 0x3340 */
#include "effect/lib/duet/fx_duet_motes_draw.inc" /* @text 0x3640 */
#include "effect/lib/misc/fx_streaks_place.inc" /* @text 0x3990 */
#include "effect/lib/duet/fx_duet_streaks_draw.inc" /* @text 0x3AC4 */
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
static s32 fx_duet_init_p2(FxWaveCtl* ctl, s32 cmd, FxDuetWork* w);
/* The start's attachment points (an inline helper in the original, as in b123 and b128: its values are temporaries). */
static inline void fx_b126_attach_points(void)
{
    s32 t0;
    s32 t1;

    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
    battle_model_set_attach_joint(t0, 0, 0x28);
    battle_model_set_attach_joint(t0, 1, 0x29);
    battle_model_set_attach_joint(t0, 2, 0x2D);
    battle_model_set_attach_joint(t0, 3, 0x2E);
    battle_model_set_attach_joint(t0, 4, 0x22);
    battle_model_set_attach_joint(t0, 5, 0x23);
    battle_model_set_attach_joint(t1, 0, 1);
}

/*
 * The effect function of b126: three shots from attachment points 0x28, 0x2D and 0x22 of the first target (the streaks
 * follow the lines 0x29-0x28, 0x2E-0x2D and 0x23-0x22) at attachment point 1 of the second, without a camera shake.
 * The start call returns 0 at once (no frame runs on it). The third streak grows from frame 0x4D, the first from 0x55,
 * the second from 0x68; the duet runs from frame 0x32, its impact from 0x52, the streaks end and the fade-out starts
 * at 0x78; the effect ends at frame 0x12C.
 */
s32 _unresolved(FxDuetTop* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxDuetWork* d = &w->d;
    Vec dir;
    s32 t0;
    s32 t1;
    s32 f;
    s32 ret;

    if (cmd >= 0) {
        fx_duet_init_p2(&w->ctl, cmd, d);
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
        fx_b126_attach_points();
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
    battle_model_attach_pos(t0, 0, &d->b[0]);
    battle_model_attach_pos(t0, 1, &d->a[0]);
    battle_model_attach_pos(t0, 2, &d->b[1]);
    battle_model_attach_pos(t0, 3, &d->a[1]);
    battle_model_attach_pos(t0, 4, &d->b[2]);
    battle_model_attach_pos(t0, 5, &d->a[2]);
    battle_model_attach_pos(t0, 0, &d->pos[0]);
    battle_model_attach_pos(t0, 2, &d->pos[1]);
    battle_model_attach_pos(t0, 4, &d->pos[2]);
    if (w->ctl.frame >= 0x4D && d->on[2] < 13) {
        d->on[2]++;
    }
    if (w->ctl.frame >= 0x55 && d->on[0] < 13) {
        d->on[0]++;
    }
    if (w->ctl.frame >= 0x68 && d->on[1] < 13) {
        d->on[1]++;
    }
    if (w->ctl.frame >= 0x32 && d->stage < 0x10000) {
        fx_duet_step_r1(&w->ctl, cmd, d);
    }
    if (w->ctl.frame >= 0x52 && d->stage < 5) {
        d->stage = 5;
    }
    if (w->ctl.frame >= 0x78 && d->stage < 0xFFFE) {
        d->stage = 0xFFFE;
    }
    if (w->ctl.frame >= 0x78 && d->stage < 0xFFFF) {
        d->stage = 0xFFFF;
    }
    if (d->stage == 0x10000) {
        w->ctl.done = 0x10000;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame >= 0x12C) {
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
#include "effect/lib/duet/fx_duet_init_p2.inc" /* @text 0x48C */
