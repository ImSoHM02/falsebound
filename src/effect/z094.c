/*
 * Effect module z094. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxvolley.h>
#include <effect/lib/fxslf.h>
#include <effect/lib/fxvk.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x6E0 */
#include "effect/lib/vk/fx_vk_init.inc" /* @text 0x940 */
#include "effect/lib/vk/fx_vk_step.inc" /* @text 0xF9C */
#include "effect/lib/volley/fx_volley_place_r1.inc" /* @text 0x1AA8 */
#include "effect/lib/volley/fx_volley_disc_draw_r1.inc" /* @text 0x1D78 */
#include "effect/lib/volley/fx_volley_trail_place_r1.inc" /* @text 0x22CC */
#include "effect/lib/volley/fx_volley_trail_draw_r1.inc" /* @text 0x252C */
#include "effect/lib/vk/fx_vk_pairs_place.inc" /* @text 0x2890 */
#include "effect/lib/vk/fx_vk_pairs_draw.inc" /* @text 0x2A74 */
#include "effect/lib/vk/fx_vk_motes_place.inc" /* @text 0x2E48 */
#include "effect/lib/vk/fx_vk_orbs_draw.inc" /* @text 0x3054 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_2_z094.inc" /* @text 0x40 */
/* @text 0x21C _unresolved (size 0x4C4) */

static s32 fx_collect_targets_2_z094(void* arg, s32 cmd);

/*
 * z094: twelve shots from the first target's attachment points 0..11 (joint sets 0x39..0x47) fly to the targets in turn
 * (shot i to target i % the target count, staggered per round of targets), from frame 0x28; the impact (stage 5) from
 * frame 0x58 draws the spark pairs and motes at every target, the fade-out starts at 0xAA. The camera shakes up and down
 * from frame 0x5A to 0xB4 (amplitude 3, falling to 0 over the last 30 frames) round the pose saved at the start.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxSlfCtl* ctl = (FxSlfCtl*)arg;
    FxVkWork* w = (FxVkWork*)(ctl + 1);
    Vec dir;
    s32 i;
    s32 j;
    s32 f;
    f32 k;
    f32 amp;
    f32 zero;
    s32 ret;

    if (cmd >= 0) {
        cam_get_eye(0, &w->cam[0]);
        cam_get_interest(0, &w->cam[1]);
        ret = fx_vk_init(arg, cmd, w);
        if (ret == 0) {
            ret = fx_collect_targets_2_z094(arg, cmd);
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
        for (j = 0; j < ctl->nb; j++) {
            model_get_attach_pos(ctl->b[j], 0, &w->bpos[j]);
        }
        for (i = 0; i < w->count; i++) {
            if (ctl->nb != 0) {
                w->hit[i] = FX_DIV(FX_DIV(i, ctl->nb) * -0x6000, FX_DIV(w->count, ctl->nb));
            } else {
                w->hit[i] = FX_DIV(i * -0x6000, w->count);
            }
        }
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
    for (i = 0; i < w->count; i++) {
        if (w->hit[i] <= 0) {
            model_get_attach_pos(ctl->a[0], i, &w->pos[i]);
        }
    }
    if (ctl->frame >= 0x28 && w->stage < 0x10000) {
        fx_vk_step(arg, cmd, w);
    }
    if (ctl->frame >= 0x58 && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= 0xAA && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
    }
    if (w->stage == 0x10000) {
        ctl->done = 0x10000;
    } else {
        f = ctl->frame;
        if (f >= 0x5A && f < 0xB4) {
            if (f >= 0x96) {
                k = (3.0f * (f32)(0xB4 - f)) / 30.0f;
            } else {
                k = 3.0f;
            }
            math_sin(f << 13);
            amp = k * math_sin((ctl->frame << 14) + 0x4000);
            math_sin(ctl->frame * 0x3000 + 0x4000);
            zero = 0.0f;
            w->cam[2] = w->cam[0];
            w->cam[3] = w->cam[1];
            w->cam[2].y = w->cam[2].y + amp;
            w->cam[3].y = w->cam[3].y + amp;
            w->cam[2].x = w->cam[2].x + zero;
            w->cam[3].x = w->cam[3].x + zero;
            w->cam[2].z = w->cam[2].z + zero;
            w->cam[3].z = w->cam[3].z + zero;
            cam_set_eye(0, &w->cam[2]);
            cam_set_interest(0, &w->cam[3]);
        } else {
            cam_set_eye(0, &w->cam[0]);
            cam_set_interest(0, &w->cam[1]);
        }
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame > 0xFA) {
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
