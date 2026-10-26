/*
 * Effect module z270. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x6F4 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x890 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xAF0 */
#include "effect/lib/mz/fx_mz_init.inc" /* @text 0xE6C */
#include "effect/lib/mz/fx_mz_update.inc" /* @text 0x14B4 */
#include "effect/lib/mz/fx_mz_place.inc" /* @text 0x1B34 */
#include "effect/lib/mz/fx_mz_draw.inc" /* @text 0x1DAC */
#include "effect/lib/ring/fx_motes128e_place_r1.inc" /* @text 0x2344 */
#include "effect/lib/funnel/fx_swarm128f_draw_r4.inc" /* @text 0x2584 */
#include "effect/lib/funnel/fx_orbit64b_place_r5.inc" /* @text 0x29AC */
#include "effect/lib/funnel/fx_orbit64_draw_r5.inc" /* @text 0x2D90 */
#include "effect/lib/ring/fx_band2b_place_r2.inc" /* @text 0x3148 */
#include "effect/lib/ring/fx_disc_draw_n1.inc" /* @text 0x32AC */
#include "effect/lib/flare/fx_flare_init_dead.inc"
#include "effect/lib/flare/fx_flare_draw.inc" /* dead in this module: only its literals are in the pool */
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

/*
 * The effect function of z270 (a motes burst played once for every target of the second mask, see fxmz.h): the
 * controller (FxOrb64Ctl), the burst's work area (+0x30C) and the flare part behind it (+0xD00), which is
 * initialised and then only gets the target mask (its draw is not in the module). The start collects the targets,
 * runs the flare init and the burst init. Each frame it takes the first target's attachment point, the attachment
 * points of the second mask's models and the first of them as the second point, turns the two into the direction
 * scaled by t / 65536, runs the burst from frame 10 and pushes its stages on at fixed frames; the effect finishes
 * when the burst stage reaches 0x10000 and gives up after 180 frames.
 */
/* After the .init pragma: the flare start follows _unresolved in .init (fxflare.h). */
static s32 fx_flare_init_p7(FxWaveCtl* ctl, s32 cmd, FxFlareWork* w);

s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxMzWork* w;
    FxFlareWork* fl;
    Vec dir;
    s32 a;
    s32 i;
    s32 ret;

    w = (FxMzWork*)(ctl + 1);
    fl = (FxFlareWork*)(w + 1);
    if (cmd >= 0) {
        ret = fx_collect_targets((FxTargets*)ctl);
        if (ret == 0) {
            ret = fx_flare_init_p7((FxWaveCtl*)ctl, cmd, fl);
        }
        if (ret == 0) {
            ret = fx_mz_init(ctl, cmd, w);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    a = effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
    for (i = 0; i < ctl->nb; i++) {
        model_get_attach_pos(ctl->b[i], 0, &w->tgt[i]);
    }
    model_get_attach_pos(ctl->b[0], 0, &ctl->p2);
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
    if (ctl->frame >= 0 && fl->stage < 0x10000) {
        fl->mask = a;
    }
    if (ctl->frame >= 10 && w->stage < 0x10000) {
        fx_mz_update((FxWaveCtl*)ctl, cmd, w);
    }
    if (ctl->frame >= 0x14 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 0x2D && w->stage < 2) {
        w->stage = 2;
    }
    if (ctl->frame >= 0x2D && w->stage < 3) {
        w->stage = 3;
    }
    if (ctl->frame >= 0x32 && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= 0x50 && w->stage < 6) {
        w->stage = 6;
    }
    if (ctl->frame >= 0x78 && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
    }
    if (ctl->frame >= 0x7D && fl->stage < 0xFFFF) {
        fl->stage = 0xFFFF;
    }
    if (w->stage == 0x10000) {
        ctl->done = 0x10000;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 0xB4) {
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

#include "effect/lib/flare/fx_flare_init_p7.inc" /* @text 0x514 */
