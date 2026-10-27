/*
 * Effect module z010. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxorb64.h>
#include <effect/lib/fxb19.h>
#include <effect/lib/fxspire.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x170 _unresolved */
#include "effect/lib/b19/fx_b19_init_p1.inc" /* @text 0x5BC */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xD60 */
#include "effect/lib/b19/fx_b19_step.inc" /* @text 0xFC0 */
#include "effect/lib/b19/fx_b19_clock_place.inc" /* @text 0x1C24 */
#include "effect/lib/b19/fx_b19_hands_draw.inc" /* @text 0x20DC */
#include "effect/lib/b19/fx_b19_grid_place.inc" /* @text 0x27F4 */
#include "effect/lib/b19/fx_b19_grid_draw.inc" /* @text 0x2AC8 */
#include "effect/lib/b19/fx_b19_orbit_place.inc" /* @text 0x3234 */
#include "effect/lib/funnel/fx_orbit64c_draw_r1.inc" /* @text 0x3620 */
#include "effect/lib/ring/fx_rings2x2b_place.inc" /* @text 0x39A4 */
#include "effect/lib/b19/fx_b19_rings_draw.inc" /* @text 0x3B64 */
#include "effect/lib/orb/fx_helix64b_place_r1.inc" /* @text 0x3FD0 */
#include "effect/lib/orb/fx_helix64b_draw_r1.inc" /* @text 0x4224 */
#include "effect/lib/ring/fx_halo33_place_r2.inc" /* @text 0x4538 */
#include "effect/lib/ring/fx_halo33_draw_r1.inc" /* @text 0x46FC */
/* Uncalled library body: only its pool literals (1.5f, 1.3f) remain, before the swarm place's. */
#include "effect/lib/spire/fx_spire_bolts_place.inc"
#include "effect/lib/b19/fx_b19_swarm_place.inc" /* @text 0x4A08 */
#include "effect/lib/part/fx_swarm128_draw_r1.inc" /* @text 0x4C74 */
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
#include "effect/lib/init/fx_collect_targets_2.inc" /* @text 0x30 */

/*
 * The effect function of z010 (Time Wizard's special attack): the b019 clock (fx_b19_init_p1: a fast clock from 18:00
 * to midnight) aimed at the mean of the second target mask's attachment points. The start runs the init and, when it
 * works, the collect (whose result is the result). Each frame it takes the first target's attachment point 0 as the
 * source and, on the first frame, the mean of the second mask's points as the second point, attachment point 1 of the
 * first target as the streams' start, runs the step from frame 10, stops the streams at frame 0x8C and pushes the stage
 * on at fixed frames; the effect ends at frame 0x190, or when the stage reaches 0x10000.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxB19Work* w = (FxB19Work*)(ctl + 1);
    Vec dir;
    Vec pts[6];
    s32 a;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_b19_init_p1((FxWaveCtl*)ctl, cmd, w);
        if (ret == 0) {
            return fx_collect_targets_2(ctl, cmd);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    a = effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
    if (ctl->frame == 0) {
        for (i = 0; i < ctl->nb; i++) {
            model_get_attach_pos(ctl->b[i], 0, &pts[i]);
        }
    }
    if (ctl->frame == 0) {
        ctl->p2.x = 0.0f;
        ctl->p2.y = 0.0f;
        ctl->p2.z = 0.0f;
        for (i = 0; i < ctl->nb; i++) {
            PSVECAdd(&pts[i], &ctl->p2, &ctl->p2);
        }
        ctl->p2.x = ctl->p2.x / (f32)ctl->nb;
        ctl->p2.y = ctl->p2.y / (f32)ctl->nb;
        ctl->p2.z = ctl->p2.z / (f32)ctl->nb;
    }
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
    battle_model_attach_pos(a, 1, &w->tip);
    if (ctl->frame >= 10 && w->stage < 0x10000) {
        fx_b19_step((FxWaveCtl*)ctl, cmd, w);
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
    if (ctl->frame >= 0x6E && w->stage < 3) {
        w->stage = 3;
    }
    if (ctl->frame >= 0x78 && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= 0x8C && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
    }
    if (ctl->frame >= 0x96 && w->stage < 0x10000) {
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
