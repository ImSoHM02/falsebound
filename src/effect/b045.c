/*
 * Effect module b045. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxgr45.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/gr45/fx_gr45_init_dead.inc"
#include "effect/lib/gr45/fx_gr45_update.inc" /* @text 0xAB8 */
#include "effect/lib/gr45/fx_gr45_place.inc" /* @text 0xEB8 */
#include "effect/lib/gr45/fx_gr45_sprites_draw.inc" /* @text 0x1244 */
#include "effect/lib/gr45/fx_gr45_grid_place.inc" /* @text 0x1614 */
#include "effect/lib/gr45/fx_gr45_grid_draw.inc" /* @text 0x1B18 */
#include "effect/lib/gr45/fx_gr45_motes_dead.inc"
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
/* @text 0x30 _unresolved (size 0x388) */

/* The two starts are defined after _unresolved. */
#include "effect/lib/init/fx_motes256_work.inc"
static s32 fx_motes256_init_p4(FxWaveCtl* ctl, s32 unused, FxMotes256Work* w);
static s32 fx_gr45_init(FxWaveCtl* ctl, s32 unused, FxGr45Work* w);

/*
 * The effect function of b045: the controller, the spark grid (FxGr45Work, +0x30C) and a 256-mote group behind it
 * (+0x3A48; started and pushed to its fade-out at frame 0x23, never run). The start runs both inits (their results
 * are ignored), resets the controller and sets three attachment points of the first target (0xE, 0x11, 0x14) and one of
 * the second. Each frame takes the end points, then the first target's three points 1.5 lower as the sparks' path; the
 * grid runs from frame 0x32 while its stage is below 0x10000 and fades out from frame 0x6E; the effect closes after
 * 0xAF frames.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxGr45Work* w = (FxGr45Work*)((u8*)ctl + 0x30C);
    FxMotes256Work* m = (FxMotes256Work*)((u8*)w + 0x373C);
    Vec dir;
    s32 a;
    s32 b;
    s32 ret;

    if (cmd >= 0) {
        fx_gr45_init(ctl, cmd, w);
        fx_motes256_init_p4(ctl, cmd, m);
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
        fx_set_target_joints3(0xE, 0x11, 0x14, 1);
        return 0;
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
    battle_model_attach_pos(a, 0, &w->path[0]);
    battle_model_attach_pos(a, 1, &w->path[1]);
    battle_model_attach_pos(a, 2, &w->path[2]);
    w->path[0].y -= 1.5f;
    w->path[1].y -= 1.5f;
    w->path[2].y -= 1.5f;
    if (ctl->frame >= 0x32 && w->stage < 0x10000) {
        fx_gr45_update(ctl, cmd, w);
    }
    if (ctl->frame >= 0x23 && m->w1210 < 0xFFFF) {
        m->w1210 = 0xFFFF;
    }
    if (ctl->frame >= 0x6E && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
    }
    if (w->stage == 0x10000) {
        ctl->done = 0x10000;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 0xAF) {
        ctl->running = 0;
        ctl->done = 0x10000;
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

#include "effect/lib/init/fx_motes256_init_p4.inc" /* @text 0x3B8 */
#include "effect/lib/gr45/fx_gr45_init.inc" /* @text 0x5D8 */
