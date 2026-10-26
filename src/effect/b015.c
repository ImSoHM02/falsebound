/*
 * Effect module b015. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* The grid's library start state (same body as b015's own): not called (stripped), its literals stay. */
#define fx_gi24_init fx_gi24_init_lib
#include "effect/lib/gi24/fx_gi24_init.inc"
#undef fx_gi24_init
#include "effect/lib/gi24/fx_gi24_update.inc" /* @text 0xBC0 */
#include "effect/lib/gi24/fx_gi24_place.inc" /* @text 0x1060 */
#include "effect/lib/sprite/fx_sprites64_draw_r1.inc" /* @text 0x14B8 */
#include "effect/lib/grid/fx_grid24_place_r1.inc" /* @text 0x185C */
#include "effect/lib/grid/fx_grid24_draw_r1.inc" /* @text 0x1CF0 */
#include "effect/lib/init/fx_motes256_init_dead.inc"
#include "effect/lib/ring/fx_motes256_step.inc" /* @text 0x21A8 */
#include "effect/lib/ring/fx_motes256b_place.inc" /* @text 0x2790 */
#include "effect/lib/part/fx_part_draw_r1.inc" /* @text 0x2A1C */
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
/* @text 0x30 _unresolved (size 0x420) */

/* The two starts are defined after _unresolved. */
static s32 fx_gi24_init(FxWaveCtl* ctl, s32 unused, FxGi24Work* w);
struct FxMotes256Work_p2;
static s32 fx_motes256_init_p2(FxWaveCtl* ctl, s32 unused, struct FxMotes256Work_p2* w);

/*
 * The effect function of b015 (z039 has the same): the controller with the two end points, the 192-spark grid part
 * (FxGi24Work, +0x30C) and the 256-mote whirl behind it (+0x2520, fx_motes256_step). The start runs both inits (their
 * results are ignored: a missing texture only hides that part). Each frame updates the end points, runs the whirl
 * from frame 18 (its origin is the middle of the first target's slots 1 and 3), takes the first target's three
 * attachment points as the sparks' path and runs the sparks from frame 90; stage pushes: whirl fade-out at 50, grid at
 * 122, sparks' fade-out at 155; it ends after 193 frames.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxGi24Work* w = (FxGi24Work*)((u8*)ctl + 0x30C);
    FxMotes256bWork* m = (FxMotes256bWork*)((u8*)w + 0x2214);
    Vec dir;
    Vec v[3];
    s32 a;
    s32 b;
    s32 ret;

    if (cmd >= 0) {
        fx_gi24_init(ctl, cmd, w);
        fx_motes256_init_p2(ctl, cmd, (struct FxMotes256Work_p2*)m);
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
        fx_set_target_joints4(0x13, 0x14, 0xF, 0x11, 1);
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
    battle_model_attach_pos(a, 2, &ctl->v8c);
    battle_model_attach_pos(a, 3, &ctl->v14c);
    if (ctl->frame >= 0x12 && m->mode < 0x10000) {
        battle_model_attach_pos(a, 3, &v[0]);
        battle_model_attach_pos(a, 1, &v[1]);
        PSVECAdd(&v[0], &v[1], &ctl->src);
        ctl->src.x = ctl->src.x / 2.0f;
        ctl->src.y = ctl->src.y / 2.0f;
        ctl->src.z = ctl->src.z / 2.0f;
        fx_motes256_step(ctl, cmd, m);
    }
    battle_model_attach_pos(a, 2, &w->path[2]);
    battle_model_attach_pos(a, 0, &w->path[0]);
    battle_model_attach_pos(a, 1, &w->path[1]);
    if (ctl->frame >= 0x5A) {
        fx_gi24_update(ctl, cmd, w);
    }
    if (ctl->frame >= 0x32 && m->mode < 0xFFFF) {
        m->mode = 0xFFFF;
    }
    if (ctl->frame >= 0x7A && w->k54 == 0) {
        w->k54 = 1;
    }
    if (ctl->frame >= 0x9B && w->stage < 0xFFFF) {
        w->stage = 0xFFFF;
    }
    if (w->stage == 0x10000) {
        ctl->done = 0x10000;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 0xC2) {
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

#include "effect/lib/gi24/fx_gi24_init.inc" /* @text 0x450 */
#include "effect/lib/init/fx_motes256_init_p2.inc" /* @text 0x9A4 */
