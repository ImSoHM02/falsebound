/*
 * Effect module b019. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxb19.h>
#include <effect/lib/fxspire.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/b19/fx_b19_init.inc" /* @text 0x3F8 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xBA8 */
#include "effect/lib/b19/fx_b19_step.inc" /* @text 0xE08 */
#include "effect/lib/b19/fx_b19_clock_place.inc" /* @text 0x1A6C */
#include "effect/lib/b19/fx_b19_hands_draw.inc" /* @text 0x1F24 */
#include "effect/lib/b19/fx_b19_grid_place.inc" /* @text 0x263C */
#include "effect/lib/b19/fx_b19_grid_draw.inc" /* @text 0x2910 */
#include "effect/lib/b19/fx_b19_orbit_place.inc" /* @text 0x307C */
#include "effect/lib/funnel/fx_orbit64c_draw_r1.inc" /* @text 0x3468 */
#include "effect/lib/ring/fx_rings2x2b_place.inc" /* @text 0x37EC */
#include "effect/lib/b19/fx_b19_rings_draw.inc" /* @text 0x39AC */
#include "effect/lib/orb/fx_helix64b_place_r1.inc" /* @text 0x3E18 */
#include "effect/lib/orb/fx_helix64b_draw_r1.inc" /* @text 0x406C */
#include "effect/lib/ring/fx_halo33_place_r2.inc" /* @text 0x4380 */
#include "effect/lib/ring/fx_halo33_draw_r1.inc" /* @text 0x4544 */
/* Uncalled library body: only its pool literals (1.5f, 1.3f) remain, before the swarm place's. */
#include "effect/lib/spire/fx_spire_bolts_place.inc"
#include "effect/lib/b19/fx_b19_swarm_place.inc" /* @text 0x4850 */
#include "effect/lib/part/fx_swarm128_draw_r1.inc" /* @text 0x4ABC */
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
/* @text 0x30 _unresolved */

/*
 * The effect function of b019 (Time Wizard's attack): the controller with the two end points (the attachment points of
 * the two targets) and the clock's work area at +0x30C. The start runs the init and, when it works, clears the
 * controller and sets attachment points 0 and 1 of the first target to 0x15 and 1 and point 0 of the second to 1.
 * Each frame it updates the end points and their difference, takes attachment point 1 of the first target as the
 * streams' start, runs the step from frame 10, stops the streams at frame 0x8C and pushes the stage on at fixed
 * frames; the effect ends at frame 0x190, or when the stage reaches 0x10000.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxB19Work* w = (FxB19Work*)((u8*)ctl + 0x30C);
    Vec dir;
    s32 a;
    s32 b;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_b19_init(ctl, cmd, w);
        if (ret == 0) {
            ctl->done = 0;
            ctl->running = 0;
            ctl->frame = 0;
            ctl->t = 0;
            ctl->scale.x = 1.0f;
            ctl->scale.y = 1.0f;
            ctl->scale.z = 1.0f;
            ctl->rx = 0;
            ctl->ry = 0;
            ctl->rz = 0;
            fx_set_target_joints2(0x15, 1, 1);
            /* a literal 0 on this path, while a failed init returns its own value through the shared epilogue */
            ret = 0;
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    a = effect_get_arg_c();
    b = effect_get_arg_b();
    battle_model_attach_pos(a, 0, &ctl->src);
    battle_model_attach_pos(b, 0, &ctl->p2);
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
    battle_model_attach_pos(a, 1, &w->tip);
    if (ctl->frame >= 10 && w->stage < 0x10000) {
        fx_b19_step(ctl, cmd, w);
    }
    if (ctl->frame >= 0x8C && w->stop == 0) {
        w->stop = 1;
    }
    if (ctl->frame >= 0x36 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 0x46 && w->stage < 2) {
        w->stage = 2;
    }
    if (ctl->frame >= 0x78 && w->stage < 3) {
        w->stage = 3;
    }
    if (ctl->frame >= 0x82 && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= 0x96 && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
    }
    if (ctl->frame >= 0xA0 && w->stage < 0x10000) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
    if (w->stage == 0x10000) {
        ctl->done = 0x10000;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 0x190) {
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
