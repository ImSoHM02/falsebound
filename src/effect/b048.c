/*
 * Effect module b048. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/streams/fx_streams_init_dead.inc"
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x10D8 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1274 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x14D4 */
#include "effect/lib/streams/fx_streams_update.inc" /* @text 0x1850 */
#include "effect/lib/funnel/fx_orbit64c_place_r2.inc" /* @text 0x282C */
#include "effect/lib/funnel/fx_orbit64c_draw_r3.inc" /* @text 0x2C20 */
#include "effect/lib/ring/fx_band2c_place.inc" /* @text 0x2FA4 */
#include "effect/lib/ring/fx_band2_draw_r1.inc" /* @text 0x3164 */
#include "effect/lib/streams/fx_streams32_place.inc" /* @text 0x3584 */
#include "effect/lib/streams/fx_streams32_draw.inc" /* @text 0x39AC */
#include "effect/lib/ring/fx_sphere64_place.inc" /* @text 0x3F00 */
#include "effect/lib/orb/fx_helix64b_draw_r3.inc" /* @text 0x4154 */
#include "effect/lib/ring/fx_halo33b_place.inc" /* @text 0x4468 */
#include "effect/lib/ring/fx_halo33_draw_r3.inc" /* @text 0x462C */
#include "effect/lib/streams/fx_streams80_place.inc" /* @text 0x4938 */
#include "effect/lib/trail/fx_streams80_draw.inc" /* @text 0x4D9C */
#include "effect/lib/ring/fx_rings16x2_place.inc" /* @text 0x513C */
#include "effect/lib/ring/fx_discs16_draw_r1.inc" /* @text 0x53DC */
#include "effect/lib/flare/fx_flare_init_dead.inc"
#include "effect/lib/flare/fx_flare_draw.inc" /* @text 0x5800 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */

/*
 * The effect function of b048 (a stream burst with ten flares on the first target, see fxflare.h): the controller with
 * the two end points, the stream work area at +0x30C (FxStreamsWork) and the flare work area behind it (+0xD2C).
 * The start runs the flare init, then the stream init. Each frame it updates the end points, runs the flares
 * from frame 10 (their alphas: the fade times the quad's alpha, dimmed over the last quarter of its progress), takes
 * the middle of the first target's second and third attachment points as the streams' origin and runs the streams
 * from frame 20; stage pushes at 0, 1, 0x3A, 0x41, 0x52, 0x82 (also starts the flares' fade-out), 0x96 and 0xB4.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxStreamsWork* w = (FxStreamsWork*)((u8*)ctl + 0x30C);
    FxFlareWork* fl = (FxFlareWork*)((u8*)w + 0xA20);
    FxFlareScratch sc;
    Vec va;
    Vec dir;
    Vec vb[2];
    s32 a;
    s32 b;
    s32 a0;
    s32 b0;
    s32 ret;
    s32 k;
    s32 p;

    if (cmd >= 0) {
        ret = fx_flare_init(ctl, cmd, fl);
        if (ret == 0) {
            ret = fx_streams_init_p2(ctl, cmd, w);
        }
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
            a0 = effect_get_arg_c();
            b0 = effect_get_arg_b();
            battle_model_set_attach_joint(a0, 0, 1);
            battle_model_set_attach_joint(a0, 1, 0x38);
            battle_model_set_attach_joint(a0, 2, 0x3F);
            battle_model_set_attach_joint(b0, 0, 1);
            return 0;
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
    battle_model_attach_pos(a, 0, &ctl->src);
    if (ctl->frame >= 10 && fl->stage < 0x10000) {
        fl->mask = a;
        gfx_get_ot();
        sc.pos = ctl->src;
        p = fl->fade;
        if (p < 0) {
            p = 0;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        fl->alpha = (fl->alpha_max * p) / 16384;
        for (k = 0; k < 5; k++) {
            p = fl->prog[k * 2];
            if (p < 0) {
                p = 0;
            } else if (p > 0x4000) {
                p = 0x4000;
            }
            if (p < 0x3000) {
                sc.alpha[k * 2] = fl->alpha;
            } else {
                sc.alpha[k * 2] = (fl->alpha * (0x4000 - p)) / 4096;
            }
            p = fl->prog[k * 2 + 1];
            if (p < 0) {
                p = 0;
            } else if (p > 0x4000) {
                p = 0x4000;
            }
            if (p < 0x3000) {
                sc.alpha[k * 2 + 1] = fl->alpha;
            } else {
                sc.alpha[k * 2 + 1] = (fl->alpha * (0x4000 - p)) / 4096;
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
    battle_model_attach_pos(a, 1, &va);
    battle_model_attach_pos(a, 2, &vb[0]);
    PSVECAdd(&va, &vb[0], &ctl->src);
    ctl->src.x = ctl->src.x * 0.5f;
    ctl->src.y = ctl->src.y * 0.5f;
    ctl->src.z = ctl->src.z * 0.5f;
    w->org_s = ctl->src;
    if (ctl->frame >= 20 && w->stage < 0x10000) {
        fx_streams_update(ctl, cmd, w);
    }
    if (ctl->frame >= 0x82 && fl->stage < 0xFFFF) {
        fl->stage = 0xFFFF;
    }
    if (ctl->frame >= 0 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 1 && w->stage < 2) {
        w->stage = 2;
    }
    if (ctl->frame >= 0x3A && w->stage < 3) {
        w->stage = 3;
    }
    if (ctl->frame >= 0x41 && w->stage < 4) {
        w->stage = 4;
    }
    if (ctl->frame >= 0x52 && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= 0x82 && w->stage < 0xFFFE) {
        w->stage = 0xFFFE;
    }
    if (ctl->frame >= 0x96 && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
    }
    if (ctl->frame >= 0xB4 && w->stage < 0x10000) {
        w->stage = 0x10000;
        ctl->running = 0;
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

#include "effect/lib/streams/fx_streams_init_p2.inc" /* @text 0x694 */
#include "effect/lib/flare/fx_flare_init.inc" /* @text 0xEF4 */
