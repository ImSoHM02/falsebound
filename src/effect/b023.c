/*
 * Effect module b023. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxscr23.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/scr23/fx_scr23_init_dead.inc"
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xD2C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xEC8 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1128 */
#include "effect/lib/scr23/fx_scr23_step.inc" /* @text 0x14A4 */
#include "effect/lib/orb/fx_disc_tables_place_r1.inc" /* @text 0x2190 */
#include "effect/lib/scr/fx_scrgrid_draw_r1.inc" /* @text 0x246C */
#include "effect/lib/orb/fx_model8_mtx_r2.inc" /* @text 0x2A14 */
#include "effect/lib/orb/fx_model8_draw_r1.inc" /* @text 0x2D3C */
#include "effect/lib/scr23/fx_scr23_motes_place.inc" /* @text 0x30AC */
#include "effect/lib/orb/fx_orbs256_draw_n2.inc" /* @text 0x32BC */
#include "effect/lib/scr9/fx_scr9_place_r1.inc" /* @text 0x366C */
#include "effect/lib/scr23/fx_scr23_sparks_place.inc" /* @text 0x3990 */
#include "effect/lib/scr23/fx_scr23_sparks_draw.inc" /* @text 0x3BD0 */
#include "effect/lib/funnel/fx_orbit64b_place_r1.inc" /* @text 0x3F78 */
#include "effect/lib/funnel/fx_orbit64b_draw_r1.inc" /* @text 0x43CC */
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
/* @text 0x30 _unresolved (below) */

/* The controller and b023's work area (+0x30C). */
typedef struct FxB023Work {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
    /* 0x30C */ FxScr23Top b;
} FxB023Work;

/* The module's own start (at 0x400) is compiled after _unresolved: its 32.0f ends the pool. */
static s32 fx_scr23_init(void* unused0, s32 unused1, FxScr23Top* w);

/*
 * The effect function of b023: the b032 family's (funnel/beam_unresolved.inc) with b023's work area and timing. The
 * start sets attachment points 0x35, 0x43 and 1 of the first target and 1 of the second. Each frame takes the second
 * target's point as the target, attachment points 0 and 1 of the first target as the motes' starts, and while the
 * stage is below 2 attachment point 2 of the first target, 20 units higher, as the source. Stages: 1 at frame 0x4C, 2
 * at 0x4E, 4 at 0x7F (and the motes stop restarting), 0xFFFF at 0xD2, over at 0xFB, which also ends the effect.
 */
s32 _unresolved(FxB023Work* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxScr23Top* b = &w->b;
    Vec dir;
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_scr23_init(&w->ctl, cmd, b);
        if (ret == 0) {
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
            fx_set_target_joints3(0x35, 0x43, 1, 1);
            ret = 0;
        }
        return ret;
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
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
    battle_model_attach_pos(t0, 0, &b->sel[0]);
    battle_model_attach_pos(t0, 1, &b->sel[1]);
    if (b->stage < 2) {
        battle_model_attach_pos(t0, 2, &w->ctl.src);
        w->ctl.src.y += 20.0f;
    }
    if (w->ctl.frame >= 0 && b->stage < 0x10000) {
        fx_scr23_step(&w->ctl, cmd, b);
    }
    if (w->ctl.frame >= 0x4C && b->stage < 1) {
        b->stage = 1;
    }
    if (w->ctl.frame >= 0x4E && b->stage < 2) {
        b->stage = 2;
    }
    if (w->ctl.frame >= 0x7F && b->stage < 4) {
        b->stage = 4;
    }
    if (w->ctl.frame >= 0x7F && b->flag_m == 0) {
        b->flag_m = 1;
    }
    if (w->ctl.frame >= 0xD2 && b->stage < 0xFFFF) {
        b->stage = 0xFFFF;
    }
    if (w->ctl.frame >= 0xFB && b->stage < 0x10000) {
        b->stage = 0x10000;
        w->ctl.running = 0;
    }
    if (b->stage == 0x10000) {
        w->ctl.done = 0x10000;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame >= 0xFB) {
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

#include "effect/lib/scr23/fx_scr23_init.inc" /* @text 0x400 */
