/*
 * Effect module z271. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxslf.h>
#include <effect/lib/fxslf271.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x168 _unresolved (size 0x410): after fx_collect_targets_v below */
/* @text 0x578 fn_45_578: fx_slf271_init, after _unresolved below */
#include "effect/lib/slf/fx_slf_init_dead.inc"
#include "effect/lib/misc/fx_init_tex23_p1.inc" /* @text 0xE38 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xEF4 */
#include "effect/lib/slf/fx_slf271_update.inc" /* @text 0x1154 */
#include "effect/lib/slf/fx_orbit32_place_slf271.inc" /* @text 0x1E80 */
#include "effect/lib/slf/fx_orbit32_draw_slf271.inc" /* @text 0x2214 */
#include "effect/lib/slf/fx_strands64_place_slf271.inc" /* @text 0x25E0 */
#include "effect/lib/slf/fx_streams64_draw_slf271.inc" /* @text 0x2A08 */
#include "effect/lib/slf/fx_discs12_place_slf271.inc" /* @text 0x2F9C */
#include "effect/lib/slf/fx_discs12_draw_slf271.inc" /* @text 0x322C */
/* The halo place of the Slifer library, uncalled in z271 (stripped): its 320/240 sit at this pool place. */
#include "effect/lib/slf/fx_slf_disc_dead.inc"
#include "effect/lib/slf/fx_slf_halo_place.inc"
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif

/* The start is defined after _unresolved; declared here so that it goes into .init with the entry points. */
static s32 fx_slf271_init(FxSlfCtl* ctl, s32 cmd, FxSlf271Work* w);

#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_v.inc" /* @text 0x38 */

/*
 * The effect function of the skill cards Raimei and Raigeki (z271): the Slifer effect function (slf/slf_unresolved.inc)
 * without the screen halo. The controller (FxSlfCtl, 0x30C bytes) is followed by the main part (FxSlf271Work, 0x99C
 * bytes) and the fx_init_tex23_p1 state. The start collects the targets, loads the texture state and starts the main
 * part (each only while the previous ones succeeded). Each frame takes the first target's attachment point and the
 * second mask's points (on the first frame) and their mean, turns the direction into the one scaled by t / 65536,
 * stores the first mask in the texture state while its stage is below 0x10000 (nothing draws it), runs the update and
 * pushes the main part's stage with the frame number: 4 at once, 5 at frame 0xA, 0xFFFE at 0x1E and 0xFFFF at 0x28.
 * It stops after 0x12C frames or when the main part is over.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "Swirl family pool and polishing"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxSlfCtl* ctl = (FxSlfCtl*)arg;
    FxSlf271Work* w = (FxSlf271Work*)(ctl + 1);
    FxSlfHalo* halo = (FxSlfHalo*)(w + 1);
    Vec dir;
    s32 a;
    s32 i;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_collect_targets_v((FxTargets*)ctl);
        if (ret == 0) {
            ret = fx_init_tex23_p1(ctl, cmd, (FxTexInit*)halo);
        }
        if (ret == 0) {
            ret = fx_slf271_init(ctl, cmd, w);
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
            model_get_attach_pos(ctl->b[i], 0, &w->path[i]);
        }
    }
    ctl->p2.x = 0.0f;
    ctl->p2.y = 0.0f;
    ctl->p2.z = 0.0f;
    for (i = 0; i < ctl->nb; i++) {
        PSVECAdd(&w->path[i], &ctl->p2, &ctl->p2);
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
    if (ctl->frame >= 0 && halo->stage < 0x10000) {
        halo->mask = a;
    }
    if (ctl->frame >= 0 && w->stage < 0x10000) {
        fx_slf271_update(ctl, cmd, w);
    }
    if (ctl->frame >= 0 && w->stage < 4) {
        w->stage = 4;
    }
    if (ctl->frame >= 0xA && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= 0x1E && w->stage < 0xFFFE) {
        w->stage = 0xFFFE;
    }
    if (ctl->frame >= 0x28 && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
    }
    if (w->stage == 0x10000) {
        ctl->done = 0x10000;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 0x12C) {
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

#include "effect/lib/slf/fx_slf271_init.inc" /* @text 0x578 */
