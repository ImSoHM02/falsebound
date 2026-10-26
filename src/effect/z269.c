/*
 * Effect module z269. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxosb17.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (below) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x878 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xA14 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xC74 */
#include "effect/lib/osb17/fx_osb17_init.inc" /* @text 0xFF0 */
#include "effect/lib/osb17/fx_osb17_update.inc" /* @text 0x1734 */
#include "effect/lib/funnel/fx_orbit24_place_r1.inc" /* @text 0x1E50 */
#include "effect/lib/funnel/fx_orbit64_draw_r4.inc" /* @text 0x21EC */
#include "effect/lib/ring/fx_band2b_place_r4.inc" /* @text 0x25A8 */
#include "effect/lib/scr/fx_scrband2_draw_r1.inc" /* @text 0x26F8 */
#include "effect/lib/osb17/fx_osb17_sphere_place.inc" /* @text 0x2AE4 */
#include "effect/lib/osb17/fx_osb17_sphere_draw.inc" /* @text 0x2CB4 */
#include "effect/lib/ring/fx_cyls16_place_n1.inc" /* @text 0x311C */
#include "effect/lib/ring/fx_cyls16_draw_r1.inc" /* @text 0x33C0 */
#include "effect/lib/ring/fx_pairs160_place_r1.inc" /* @text 0x3670 */
#include "effect/lib/osb17/fx_osb17_pairs_draw.inc" /* @text 0x3820 */
#include "effect/lib/flare/fx_flare_init_dead.inc"
#include "effect/lib/flare/fx_flare_draw_n1.inc" /* @text 0x3CF8 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

/* The module's own start (at 0x680) is compiled after _unresolved: its literal 0.05 ends the pool. */
#include <effect/lib/fxten.h>
static s32 fx_ten_init(void* unused0, s32 unused1, FxTenWork* w);

/*
 * The effect function of z269: z257's (osb/osb_unresolved.inc) with this module's burst (+0x30C, fx_osb17_*), the
 * flares behind it at +0x614 started by fx_ten_init, and later stage frames for the burst: stage 1 at frame 0x46,
 * 0xFFFE at 0x8C, 0xFFFF at 0x96 (the flares keep z257's frames 0x19 and 0x64).
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxOsb17Work* ow;
    FxFlareWorkC* fl;
    FxFlareScratch sc;
    Vec dir;
    s32 a;
    s32 i;
    s32 p;
    s32 ret;

    ow = (FxOsb17Work*)(ctl + 1);
    fl = (FxFlareWorkC*)((u8*)ow + 0x614);
    if (cmd >= 0) {
        ret = fx_collect_targets(arg);
        if (ret == 0) {
            ret = fx_ten_init(arg, cmd, (FxTenWork*)fl);
        }
        if (ret == 0) {
            ret = fx_osb17_init(arg, cmd, ow);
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
    if (ctl->frame >= 0 && ow->stage < 0x10000) {
        fx_osb17_update(arg, cmd, ow);
    }
    if (ctl->frame >= 0x19 && fl->stage < 0x10000) {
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
        for (i = 0; i < 5; i++) {
            p = fl->prog[i * 2];
            if (p < 0) {
                p = 0;
            } else if (p > 0x4000) {
                p = 0x4000;
            }
            if (p < 0x3000) {
                sc.alpha[i * 2] = fl->alpha;
            } else {
                sc.alpha[i * 2] = (fl->alpha * (0x4000 - p)) / 4096;
            }
            p = fl->prog[i * 2 + 1];
            if (p < 0) {
                p = 0;
            } else if (p > 0x4000) {
                p = 0x4000;
            }
            if (p < 0x3000) {
                sc.alpha[i * 2 + 1] = fl->alpha;
            } else {
                sc.alpha[i * 2 + 1] = (fl->alpha * (0x4000 - p)) / 4096;
            }
        }
        fx_flare_draw_n1(arg, fl, &sc);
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
    if (ctl->frame >= 0x64 && fl->stage < 0xFFFF) {
        fl->stage = 0xFFFF;
    }
    if (ctl->frame >= 0x46 && ow->stage < 1) {
        ow->stage = 1;
    }
    if (ctl->frame >= 0x8C && ow->stage < 0xFFFE) {
        ow->stage = 0xFFFE;
    }
    if (ctl->frame >= 0x96 && ow->stage < 0xFFFF) {
        ow->stage = 0xFFFF;
    }
    if (ow->stage == 0x10000 && fl->stage == 0x10000) {
        ctl->done = 0x10000;
        ctl->running = 0;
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

#include "effect/lib/init/fx_ten_init.inc" /* @text 0x680 */
