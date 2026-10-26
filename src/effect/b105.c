/*
 * Effect module b105. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxb7.h>
#include <effect/lib/fxb105.h>

#include "effect/lib/pool_prefix.inc"
#include "effect/lib/b105/fx_b105_dead.inc"

#include "effect/lib/b105/fx_b105_init.inc" /* @text 0x404 */
#include "effect/lib/b7/fx_b7_part_init_b105.inc" /* @text 0x728 */
#include "effect/lib/b105/fx_b105_step.inc" /* @text 0x944 */
#include "effect/lib/b105/fx_b105_streams_place.inc" /* @text 0xC24 */
#include "effect/lib/b105/fx_b105_streams_draw.inc" /* @text 0x1130 */
#include "effect/lib/b105/fx_b105_sparks_place.inc" /* @text 0x12A8 */
#include "effect/lib/b105/fx_b105_sparks_draw.inc" /* @text 0x1648 */
#include "effect/lib/part/fx_part_step.inc" /* @text 0x1990 */
#include "effect/lib/part/fx_part_place.inc" /* @text 0x1A94 */
#include "effect/lib/part/fx_part_draw.inc" /* @text 0x1E8C */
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
/* @text 0x30 _unresolved */

/*
 * The effect function of b105: the controller with the two end points, the main part at +0x30C and the particle swarm
 * after it. The start runs both inits (their results are ignored), clears the controller and sets attachment points
 * 0 and 1 of the first target to 0x20 and 0x1F and point 0 of the second to 1. Each frame the swarm circles round the
 * source (towards attachment points 0 and 1 of the first target) while the main part waits; from frame 0x23 the swarm
 * stops, and once all its particles stopped (from frame 0x37) the main part starts. The stage of the main part goes to
 * 1..4 at frames 0x78, 0xA0, 0xA5, 0xAA; the effect reports itself done at frame 0xE6.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block before this function's own literals
     * (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    B105Work* w = (B105Work*)((u8*)ctl + 0x30C);
    FxB7PartInitWork* c = (FxB7PartInitWork*)((u8*)w + 0xC9C);
    Vec dir;
    s32 ha;
    s32 hb;
    s32 ret;

    if (cmd >= 0) {
        fx_b105_init(ctl, cmd, w);
        fx_b7_part_init_b105(ctl, cmd, c);
        ctl->done = 0;
        ctl->frame = 0;
        ctl->t = 0;
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        ctl->rx = 0;
        ctl->ry = 0;
        ctl->rz = 0;
        fx_set_target_joints2(0x20, 0x1F, 1);
        return 0;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    ha = effect_get_arg_c();
    hb = effect_get_arg_b();
    battle_model_attach_pos(ha, 0, &ctl->src);
    battle_model_attach_pos(hb, 0, &ctl->p2);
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
    c->center = ctl->src;
    battle_model_attach_pos(ha, 0, &c->pb);
    battle_model_attach_pos(ha, 1, &c->pa);
    if (ctl->done == 0) {
        fx_part_step((FxWaveHost230*)ctl, cmd, (FxPartWork*)c);
    }
    if (ctl->done >= 1) {
        fx_b105_step(ctl, cmd, w);
    }
    if (ctl->frame >= 0x23 && c->mode < 0xFFFF) {
        c->mode = 0xFFFF;
    }
    if (ctl->frame >= 0x37 && c->mode == 0x10000 && ctl->done == 0) {
        ctl->done = 1;
    }
    if (ctl->frame >= 0x78 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 0xA0 && w->stage < 2) {
        w->stage = 2;
    }
    if (ctl->frame >= 0xA5 && w->stage < 3) {
        w->stage = 3;
    }
    if (ctl->frame >= 0xAA && w->stage < 4) {
        w->stage = 4;
    }
    if (ctl->frame >= 0xE6) {
        ctl->done = 0x10000;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->running != 0) {
        return 3;
    }
    ret = 5;
    if (ctl->done != 0x10000) {
        ret = 0;
    }
    return ret;
}
