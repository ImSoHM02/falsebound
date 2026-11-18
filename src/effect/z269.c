/* Effect module z269 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxorbit_sphere17.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (below) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x878 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xA14 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xC74 */
#include "effect/lib/orbit_sphere17/fx_osb17_init.inc" /* @text 0xFF0 */
#include "effect/lib/orbit_sphere17/fx_osb17_update.inc" /* @text 0x1734 */
#include "effect/lib/funnel/fx_orbit24_place_r1.inc" /* @text 0x1E50 */
#include "effect/lib/funnel/fx_orbit64_draw_r4.inc" /* @text 0x21EC */
#include "effect/lib/ring/fx_band2b_place_r4.inc" /* @text 0x25A8 */
#include "effect/lib/screen_mesh/fx_scrband2_draw_r1.inc" /* @text 0x26F8 */
#include "effect/lib/orbit_sphere17/fx_osb17_sphere_place.inc" /* @text 0x2AE4 */
#include "effect/lib/orbit_sphere17/fx_osb17_sphere_draw.inc" /* @text 0x2CB4 */
#include "effect/lib/ring/fx_cyls16_place_n1.inc" /* @text 0x311C */
#include "effect/lib/orbit_sphere/fx_osb_orbit_dead.inc"
#include "effect/lib/ring/fx_cyls16_draw_r1.inc" /* @text 0x33C0 */
#include "effect/lib/ring/fx_pairs160_place_r1.inc" /* @text 0x3670 */
#include "effect/lib/orbit_sphere17/fx_osb17_pairs_draw.inc" /* @text 0x3820 */
#include "effect/lib/flare/fx_flare_init_dead.inc"
#include "effect/lib/flare/fx_flare_draw_n1.inc" /* @text 0x3CF8 */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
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
#include "effect/lib/flare/fx_flare_step_n1.inc"

s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxOsb17Work* osb;
    FxFlareWorkC* flare;
    FxFlareScratch sc;
    Vec dir;
    s32 tgt_model;
    s32 i;
    s32 ret;

    osb = (FxOsb17Work*)(ctl + 1);
    flare = (FxFlareWorkC*)((u8*)osb + 0x614);
    if (cmd >= 0) {
        ret = fx_collect_targets(arg);
        if (ret == 0) {
            ret = fx_ten_init(arg, cmd, (FxTenWork*)flare);
        }
        if (ret == 0) {
            ret = fx_osb17_init(arg, cmd, osb);
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    tgt_model = effect_get_arg_c();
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
    if (ctl->frame >= 0 && osb->stage < FX_STAGE_DONE) {
        fx_osb17_update(arg, cmd, osb);
    }
    if (ctl->frame >= 0x19 && flare->stage < FX_STAGE_DONE) {
        fx_flare_step_n1(arg, flare, &sc, tgt_model);
    }
    if (ctl->frame >= 0x64 && flare->stage < FX_STAGE_END) {
        flare->stage = FX_STAGE_END;
    }
    if (ctl->frame >= 0x46 && osb->stage < 1) {
        osb->stage = 1;
    }
    if (ctl->frame >= 0x8C && osb->stage < FX_STAGE_CLOSE) {
        osb->stage = FX_STAGE_CLOSE;
    }
    if (ctl->frame >= 0x96 && osb->stage < FX_STAGE_END) {
        osb->stage = FX_STAGE_END;
    }
    if (osb->stage == FX_STAGE_DONE && flare->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
        ctl->running = 0;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 0x12C) {
        return EFFECT_RESULT_DONE;
    }
    if (ctl->running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (ctl->done != FX_STAGE_DONE) {
        ret = 0;
    }
    return ret;
}

#include "effect/lib/init/fx_ten_init.inc" /* @text 0x680 */
