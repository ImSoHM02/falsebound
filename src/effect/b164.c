/*
 * Effect module b164. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/orb/fx_vortex_init_dead.inc"
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xF60 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x10FC */
#include "effect/lib/orb/fx_vortex_update.inc" /* @text 0x1478 */
#include "effect/lib/orb/fx_band32_place.inc" /* @text 0x1EE4 */
#include "effect/lib/orb/fx_band32_draw.inc" /* @text 0x2294 */
#include "effect/lib/orb/fx_orbrings16_place.inc" /* @text 0x2910 */
#include "effect/lib/orb/fx_orbrings16_draw.inc" /* @text 0x2BDC */
#include "effect/lib/ring/fx_cyls16_place.inc" /* @text 0x2F6C */
#include "effect/lib/ring/fx_cyls16_draw.inc" /* @text 0x320C */
#include "effect/lib/ring/fx_pairs160_place.inc" /* @text 0x34BC */
#include "effect/lib/ring/fx_pairs160_draw.inc" /* @text 0x366C */
#include "effect/lib/orb/fx_orbrings10_place.inc" /* @text 0x3BA4 */
#include "effect/lib/orb/fx_orbs100_draw.inc" /* @text 0x3E8C */
#include "effect/lib/flare/fx_flare_init_dead.inc"
#include "effect/lib/flare/fx_flare_draw.inc" /* @text 0x41D4 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x4FC) */
/* The module's own inits are defined after _unresolved (their new literals end the pool). */
static s32 fx_vortex_init_p2(FxWaveCtl* ctl, s32 unused, FxVortexWork* w);
static s32 fx_flare_init_p8(FxWaveCtl* ctl, s32 cmd, FxFlareWork* w);

/*
 * The effect function of b164 (the vortex with ten flares on the first target, see fxvortex.h and fxflare.h): the
 * controller with the two end points, the flare work area at +0x30C (FxFlareWork) and the vortex behind it (+0x3C0).
 * The start runs the flare init, then (when it succeeds) the vortex init, and always reports success. Each frame it
 * updates the end points, runs the flares from frame 0x1E (their alphas: the fade times the quad's alpha, dimmed over
 * the last quarter of its progress) and the vortex from frame 0x23; the vortex travels and starts its rings at frame
 * 0x46, both fade out from frame 0x82; the effect ends after 0xB4 frames.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block before this function's own literals
     * (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxFlareWork* fl = (FxFlareWork*)((u8*)ctl + 0x30C);
    FxVortexWork* w = (FxVortexWork*)((u8*)fl + 0xB4);
    s32 b;
    Vec dir;
    s32 a;
    s32 p;
    s32 ret;
    FxFlareScratch sc;
    s32 k;

    if (cmd >= 0) {
        if (fx_flare_init_p8(ctl, cmd, fl) == 0) {
            fx_vortex_init_p2(ctl, cmd, w);
        }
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
        fx_set_target_joints(1, 1);
        return 0;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    a = effect_get_arg_c();
    b = effect_get_arg_b();
    fn_800ACE40(a, 0, &ctl->src);
    fn_800ACE40(b, 0, &ctl->p2);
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
    if (ctl->frame >= 0x1E && fl->stage < 0x10000) {
        fl->mask = a;
        fn_800A1998();
        sc.pos = ctl->src;
        k = fl->fade;
        if (k < 0) {
            k = 0;
        } else if (k > 0x4000) {
            k = 0x4000;
        }
        fl->alpha = (fl->alpha_max * k) / 16384;
        for (k = 0; k < 10; k++) {
            p = fl->prog[k];
            if (p < 0) {
                p = 0;
            } else if (p > 0x4000) {
                p = 0x4000;
            }
            if (p < 0x3000) {
                sc.alpha[k] = fl->alpha;
            } else {
                sc.alpha[k] = (fl->alpha * (0x4000 - p)) / 4096;
            }
        }
        fx_flare_draw((FxWaveHost230*)ctl, fl, &sc);
        fl->phase = fl->phase + fl->phase_rate;
        if (fl->stage < 0xFFFF) {
            fl->fade = fl->fade + fl->fade_rate;
            if (fl->fade >= 0x4000) {
                fl->fade = 0x4000;
            }
        } else {
            fl->fade = fl->fade - fl->fade_rate;
            if (fl->fade <= 0) {
                fl->fade = 0;
                fl->stage = 0x10000;
            }
        }
        fl->frame = fl->frame + 1;
    }
    if (ctl->frame >= 0x23 && w->stage < 0x10000) {
        fx_vortex_update(ctl, cmd, w);
    }
    if (ctl->frame >= 0x46 && w->stage1 < 1) {
        w->stage1 = 1;
    }
    if (ctl->frame >= 0x46 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 0x82 && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
    }
    if (ctl->frame >= 0x82 && fl->stage < 0xFFFF) {
        fl->stage = 0xFFFF;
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
#include "effect/lib/orb/fx_vortex_init_p2.inc" /* @text 0x52C */
#include "effect/lib/flare/fx_flare_init_p8.inc" /* @text 0xD80 */
