/* Effect module b118: see effect/effect.h and docs/effect-lib.md. Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/swirl/fx_swirl_init_dead.inc"
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xC54 */
#include "effect/lib/prim/fx_quad_screen_uv2.inc" /* @text 0xDF0 */
#include "effect/lib/swirl/fx_swirl_update.inc" /* @text 0x1178 */
#include "effect/lib/swirl/fx_swirl_cyl_place.inc" /* @text 0x1C9C */
#include "effect/lib/swirl/fx_swirl_cyl_draw.inc" /* @text 0x1EB0 */
#include "effect/lib/swirl/fx_swirl_b_place.inc" /* @text 0x2654 */
#include "effect/lib/swirl/fx_swirl_b_draw.inc" /* @text 0x27F8 */
#include "effect/lib/swirl/fx_swirl_c_place.inc" /* @text 0x2C04 */
#include "effect/lib/swirl/fx_swirl_c_draw.inc" /* @text 0x2E48 */
#include "effect/lib/swirl/fx_swirl_a_place.inc" /* @text 0x3244 */
#include "effect/lib/swirl/fx_swirl_a_draw.inc" /* @text 0x33DC */
/*
 * The second swirl's library start state with rate 0x300 (b117 uses it): nothing in b118 calls it, the linker drops
 * it, but its new literals (3.0, 128.0) sit here in the pool, before _unresolved's. b118's own start state (rate
 * 0x200) is defined after fx_swirl_init_p3, in .init, where the retail code has it (0x9C4) (docs/effect-lib.md,
 * "Swirl modules linked").
 */
#include "effect/lib/swirl/fx_swirl2_init_p1.inc"
#include "effect/lib/swirl/fx_swirl2_update.inc" /* @text 0x37B4 */
#include "effect/lib/swirl/fx_swirl2_place.inc" /* @text 0x3944 */
#include "effect/lib/swirl/fx_swirl2_draw.inc" /* @text 0x3B38 */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x384) */

/*
 * The work area of effect b118 (a swirl like b114 plus 64 falling squares): the controller with the two end points
 * and the view matrices, then the swirl state and the second state. It is an image of nothing on disc: the module
 * lays it out itself.
 */
typedef struct B118Work {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x30C */ FxSwirlWork sw;
    /* 0x5DC */ FxSwirl2Work sw2;
} B118Work;

/* Defined after _unresolved, in .init with it: declared here, after the .init pragma, because a static function
 * stays in the section of its first declaration. */
static s32 fx_swirl_init_p3(FxWaveCtl* ctl, s32 unused, FxSwirlWork* w);
static s32 fx_swirl2_init(FxWaveCtl* ctl, s32 unused, FxSwirl2Work* w);

s32 _unresolved(B118Work* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    Vec dir;
    FxSwirlWork* swirl = &w->sw;
    FxSwirl2Work* swirl2 = (FxSwirl2Work*)(swirl + 1);
    s32 tgt_model;
    s32 src_model;
    s32 ret;

    if (cmd >= 0) {
        fx_swirl_init_p3(&w->ctl, cmd, swirl);
        fx_swirl2_init(&w->ctl, cmd, swirl2);
        w->ctl.done = 0;
        w->ctl.frame = 0;
        w->ctl.t = 0;
        w->ctl.scale.x = 1.0f;
        w->ctl.scale.y = 1.0f;
        w->ctl.scale.z = 1.0f;
        w->ctl.rx = 0;
        w->ctl.ry = 0;
        w->ctl.rz = 0;
        fx_set_target_joints(0x3A, 1);
        return 0;
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    tgt_model = effect_get_arg_c();
    src_model = effect_get_arg_b();
    battle_model_attach_pos(tgt_model, 0, &w->ctl.src);
    battle_model_attach_pos(src_model, 0, &w->ctl.p2);
    PSVECSubtract(&w->ctl.p2, &w->ctl.src, &w->ctl.dir);
    w->ctl.src.y += 4.0f;
    if (w->ctl.frame == 0) {
        w->ctl.mid0 = w->ctl.src;
        w->ctl.dst = w->ctl.p2;
        w->ctl.dir0 = w->ctl.dir;
    }
    dir = w->ctl.dir;
    w->ctl.dirs.x = dir.x * (f32)w->ctl.t / 65536.0f;
    w->ctl.dirs.y = dir.y * (f32)w->ctl.t / 65536.0f;
    w->ctl.dirs.z = dir.z * (f32)w->ctl.t / 65536.0f;
    if (w->ctl.frame >= 0x38 && swirl->stage < FX_STAGE_DONE) {
        fx_swirl_update(&w->ctl, cmd, swirl);
    }
    fx_swirl2_update(&w->ctl, cmd, swirl2);
    if (w->ctl.frame >= 0x3A && swirl->stage < 4) {
        swirl->stage = 4;
    }
    if (w->ctl.frame >= 0x9B && swirl->stage < FX_STAGE_END) {
        swirl->stage = FX_STAGE_END;
    }
    if (w->ctl.frame >= 0x9B && swirl2->stage < FX_STAGE_END) {
        swirl2->stage = FX_STAGE_END;
    }
    if (swirl->stage == FX_STAGE_END) {
        swirl->fade += 0x800;
        if (swirl->fade >= 0x4000) {
            swirl->fade = 0x4000;
        }
    }
    if (swirl->stage == FX_STAGE_DONE && swirl2->stage == FX_STAGE_DONE) {
        w->ctl.done = FX_STAGE_DONE;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame > 0x12C) {
        return EFFECT_RESULT_DONE;
    }
    if (w->ctl.running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (w->ctl.done != FX_STAGE_DONE) {
        ret = 0;
    }
    return ret;
}

#include "effect/lib/swirl/fx_swirl_init_p3.inc" /* @text 0x3B4 */
#include "effect/lib/swirl/fx_swirl2_init.inc" /* @text 0x9C4 */
