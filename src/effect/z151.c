/*
 * Effect module z151. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxvolley.h>
#include <effect/lib/fxsurge16.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x170 _unresolved (below) */
/* @text 0x59C fx_surge16_init (below) */
/* The surge library's start state (the same body as the module's own init below): not called, the linker strips it;
 * its literals start the pool. */
#define fx_surge16_init fx_surge16_init_lib
#include "effect/lib/surge16/fx_surge16_init.inc"
#undef fx_surge16_init
#include "effect/lib/surge16/fx_surge16_init_dead.inc"
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xBD0 */
#include "effect/lib/surge16/fx_surge16_step.inc" /* @text 0xE30 */
#include "effect/lib/surge/fx_surge_sparks_place_r1.inc" /* @text 0x1A34 */
#include "effect/lib/surge16/fx_surge16_sparks_draw.inc" /* @text 0x1CD8 */
#include "effect/lib/misc/fx_streak1_place_r1.inc" /* @text 0x1FE4 */
#include "effect/lib/surge/fx_surge_streak_draw_r1.inc" /* @text 0x20AC */
#include "effect/lib/surge16/fx_surge16_bursts_place.inc" /* @text 0x24AC */
#include "effect/lib/surge16/fx_surge16_bursts_draw.inc" /* @text 0x2A1C */
#include "effect/lib/prim/fx_pulses4_step_r1.inc" /* @text 0x3200 */
#include "effect/lib/surge/fx_surge_pulses_draw_r1.inc" /* @text 0x33A8 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
/* The module's own start, compiled after _unresolved: declared here so that it goes into .init too. */
static s32 fx_surge16_init(FxWaveCtl* ctl, s32 unused, FxSurge16Work* w);
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_2_r2.inc" /* @text 0x30 */

/*
 * The effect function of z151: the surge of fxsurge16.h aimed along the second mask. The start saves the camera's eye
 * and interest, runs the surge init and then lists the targets. Each frame takes attachment point 0 of the first
 * target as the source, attachment point 0 of every model of the second mask as the path, and points 0 and 1 of the
 * first target as the streak ends; the surge runs from frame 0x48, its target starts walking at 0x50, it stops
 * restarting at 0x73 and fades at 0x91. From frame 0x4E to 0x80 the camera bobs by 3 sin(f * 0x4000) and is put back
 * otherwise until the surge is over; the effect ends at frame 0x12C.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxSurge16Work* w;
    Vec dir;
    s32 i;
    s32 f;
    s32 ret;

    w = (FxSurge16Work*)(ctl + 1);
    if (cmd >= 0) {
        cam_get_eye(0, &w->cam_eye);
        cam_get_interest(0, &w->cam_at);
        ret = fx_surge16_init(arg, cmd, w);
        if (ret == 0) {
            return fx_collect_targets_2_r2(arg, cmd);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    effect_get_arg_c();
    effect_get_arg_b();
    model_get_attach_pos(ctl->a[0], 0, &ctl->src);
    for (i = 0; i < ctl->nb; i++) {
        model_get_attach_pos(ctl->b[i], 0, &w->path[i]);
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
    model_get_attach_pos(ctl->a[0], 0, &w->sb);
    model_get_attach_pos(ctl->a[0], 1, &w->sa);
    if (ctl->frame >= 0x48 && w->stage < 0x10000) {
        fx_surge16_step(arg, cmd, w);
    }
    if (ctl->frame >= 0x50 && w->moving < 1) {
        w->moving = 1;
    }
    if (ctl->frame >= 0x73 && w->stage < 0xFFFF) {
        w->stage = 0xFFFE;
    }
    if (ctl->frame >= 0x91 && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
    }
    if (w->stage == 0x10000) {
        ctl->done = 0x10000;
    } else {
        f = ctl->frame;
        if (f >= 0x4E && f < 0x81) {
            f32 amp;
            f32 zero;

            math_sin(f << 13);
            zero = 0.0f;
            amp = 3.0f * math_sin((ctl->frame << 14) + 0x4000);
            math_sin(ctl->frame * 0x3000 + 0x4000);
            w->shake_eye = w->cam_eye;
            w->shake_at = w->cam_at;
            w->shake_eye.y = w->shake_eye.y + amp;
            w->shake_at.y = w->shake_at.y + amp;
            w->shake_eye.x = w->shake_eye.x + zero;
            w->shake_at.x = w->shake_at.x + zero;
            w->shake_eye.z = w->shake_eye.z + zero;
            w->shake_at.z = w->shake_at.z + zero;
            cam_set_eye(0, &w->shake_eye);
            cam_set_interest(0, &w->shake_at);
        } else {
            cam_set_eye(0, &w->cam_eye);
            cam_set_interest(0, &w->cam_at);
        }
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

#include "effect/lib/surge16/fx_surge16_init.inc"
