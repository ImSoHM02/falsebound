/*
 * Effect module b031. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxpb31.h>

#include "effect/lib/pool_prefix.inc"

/* The stripped library start of the path stream family at its pool place: fx_path3_init (z071) carries exactly
 * its literals; nothing calls it here (the linker strips it). The module's own start is defined after _unresolved. */
#include <effect/lib/fxpath2.h>
#define fx_path3_init fx_path3_init_lib
#include "effect/lib/path3/fx_path3_init.inc"
#undef fx_path3_init
#include "effect/lib/pb31/fx_pb31_update.inc" /* @text 0xC94 */
#include "effect/lib/ring/fx_motes128f_place.inc" /* @text 0x10DC */
#include "effect/lib/pb31/fx_pb31_draw_a.inc" /* @text 0x1410 */
#include "effect/lib/pb31/fx_pb31_place_bc.inc" /* @text 0x18C4 */
#include "effect/lib/pb31/fx_pb31_draw_bc.inc" /* @text 0x1D08 */
/* The library copy of the orb ring start (z071's values) at its pool place (nothing calls it; the linker strips it). */
#define fx_dual128_init_p1 fx_dual128_init_p1_lib
#include "effect/lib/init/fx_dual128_init_p1.inc"
#undef fx_dual128_init_p1
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x2570 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x27A0 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2948 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x2CE0 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x2E5C */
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

/* The controller, the stream's work area (+0x30C) and the dual orb rings that follow it. */
typedef struct FxB031Work {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x2D0 */ u8 pad2d0[0x30C - 0x2D0];
    /* 0x30C */ FxPb31Work s;
} FxB031Work;

/* The module's own starts are defined after _unresolved (their new literals end the pool). */
static s32 fx_pb31_init(FxOrb64Ctl* ctl, s32 cmd, FxPb31Work* w);
static s32 fx_dual128_init_p2(FxWaveCtl* ctl, s32 unused, FxDual128Work* w);

/*
 * The effect function of b031: the start sets attachment points 0x33 and 0x7B of the first target and 1 of the second,
 * then runs the stream's init and, when it works, the orb rings' init. Each frame it takes both targets' first
 * attachment points, turns them into the direction scaled by t / 65536, runs the orb rings from frame 10 (from the
 * first target's point 0) and the stream from frame 0x3C (from its point 1); the stages are pushed on at fixed frames
 * and the effect finishes at frame 0x12C or when the stream's stage reaches 0x10000.
 */
s32 _unresolved(FxB031Work* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxPb31Work* s = &w->s;
    FxOrbSet* o = (FxOrbSet*)(s + 1);
    Vec dir;
    s32 t0;
    s32 t1;
    s32 ret;

    if (cmd >= 0) {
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
        fx_set_target_joints2(0x33, 0x7B, 1);
        ret = fx_pb31_init((FxOrb64Ctl*)w, cmd, s);
        if (ret == 0) {
            ret = fx_dual128_init_p2(&w->ctl, cmd, (FxDual128Work*)o);
        }
        return ret;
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
    if (w->ctl.frame >= 0xA && o->mode < 0x10000) {
        battle_model_attach_pos(t0, 0, &w->ctl.src);
        fx_orbs_step((FxOrbView*)w, cmd, o);
    }
    if (w->ctl.frame >= 0x3C && s->stage < 0x10000) {
        battle_model_attach_pos(t0, 1, &w->ctl.src);
        fx_pb31_update((FxOrb64Ctl*)w, cmd, s);
    }
    if (w->ctl.frame >= 0x6E && o->mode < 0xFFFF) {
        o->mode = 0xFFFF;
    }
    if (w->ctl.frame >= 0x6E && s->stage < 0xFFFE) {
        s->stage = 0xFFFE;
    }
    if (w->ctl.frame >= 0x82 && s->stage < 0xFFFF) {
        s->stage = 0xFFFF;
    }
    if (s->stage == 0x10000) {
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
#include "effect/lib/init/fx_dual128_init_p2.inc" /* @text 0x3CC */
#include "effect/lib/pb31/fx_pb31_init.inc" /* @text 0x74C */
