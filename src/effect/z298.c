/*
 * Effect module z298. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxorb64.h>
#include <effect/lib/fxz298.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x504 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x6A0 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x900 */
#include "effect/lib/z298/fx_z298_init.inc" /* @text 0xC7C */
#include "effect/lib/z298/fx_z298_step.inc" /* @text 0xFD8 */
#include "effect/lib/z298/fx_z298_swirl_place.inc" /* @text 0x1390 */
#include "effect/lib/z298/fx_z298_swirl_draw.inc" /* @text 0x1544 */
#include "effect/lib/z298/fx_z298_ball_place.inc" /* @text 0x1974 */
#include "effect/lib/z298/fx_z298_ball_draw.inc" /* @text 0x1BA0 */
#include "effect/lib/z298/fx_z298_disc_place.inc" /* @text 0x1E78 */
#include "effect/lib/z298/fx_z298_disc_draw.inc" /* @text 0x1FD0 */
#include "effect/lib/z298/fx_z298_sparks_place.inc" /* @text 0x2348 */
#include "effect/lib/z298/fx_z298_sparks_draw.inc" /* @text 0x25A0 */
#include "effect/lib/z298/fx_z298_fade_draw.inc" /* @text 0x29AC */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_v.inc" /* @text 0x38 */
/* @text 0x168 _unresolved */

/*
 * The effect function of z298 (Polymerization): the start collects the targets and runs the init. Each frame it takes
 * the first attachment point of the first target and the mean of the second targets' attachment points (taken on the
 * first frame), turns them into the direction scaled by t / 65536 and runs the step; the stage goes to 4 at frame 0xA,
 * and at frame 0x32 the effect closes (the parts stop and the fade runs out). A call with cmd -2 does not advance the
 * frame; the effect ends after 0x12C frames, or when the stage reaches 0x10000.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block before this function's own literals
     * (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxZ298Work* w = (FxZ298Work*)(ctl + 1);
    Vec dir;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_collect_targets_v((FxTargets*)ctl);
        if (ret == 0) {
            return fx_z298_init((FxWaveCtl*)ctl, cmd, w);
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
    dbg_overlay_set(1);
    if (ctl->frame >= 0 && w->stage < 0x10000) {
        fx_z298_step((FxWaveCtl*)ctl, cmd, w);
    }
    if (ctl->frame >= 0xA && w->stage < 4) {
        w->stage = 4;
    }
    if (ctl->frame >= 0x32 && w->stage < 0xFFFF) {
        w->closing = 1;
        w->stage = 0xFFFF;
    }
    if (w->stage == 0x10000) {
        ctl->done = 0x10000;
    }
    if (cmd != -2) {
        ctl->frame++;
        ctl->frame = ctl->frame % 0x1000000;
    }
    if (ctl->frame >= 0x12C) {
        return 5;
    }
    if (ctl->running != 0) {
        return 1;
    }
    ret = 5;
    if (ctl->done != 0x10000) {
        ret = 0;
    }
    return ret;
}
