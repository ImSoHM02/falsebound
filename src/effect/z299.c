/* Effect module z299 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x400) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x560 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x6FC */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x95C */
#include "effect/lib/orbit_sphere/fx_osb_init.inc" /* @text 0xCD8 */
#include "effect/lib/orbit_sphere/fx_osb_update.inc" /* @text 0x11C0 */
#include "effect/lib/funnel/fx_orbit24_place.inc" /* @text 0x15B8 */
#include "effect/lib/funnel/fx_orbit64_draw_r3.inc" /* @text 0x1954 */
#include "effect/lib/ring/fx_band2b_place_r3.inc" /* @text 0x1D10 */
#include "effect/lib/screen_mesh/fx_scrband2_draw.inc" /* @text 0x1E74 */
#include "effect/lib/funnel/fx_orbit16_place.inc" /* @text 0x2260 */
#include "effect/lib/funnel/fx_orbit16_draw.inc" /* @text 0x2654 */
#include "effect/lib/funnel/fx_sphere13_place.inc" /* @text 0x2E64 */
#include "effect/lib/funnel/fx_sphere13_draw.inc" /* @text 0x304C */
#include "effect/lib/motes_burst_multi/fx_mz_init.inc" /* @text 0x34B8 */
#include "effect/lib/motes_burst_multi/fx_mz_update.inc" /* @text 0x3B00 */
#include "effect/lib/motes_burst_multi/fx_mz_place.inc" /* @text 0x4180 */
#include "effect/lib/motes_burst_multi/fx_mz_draw.inc" /* @text 0x43F8 */
#include "effect/lib/ring/fx_motes128e_place_r1.inc" /* @text 0x4990 */
#include "effect/lib/funnel/fx_swarm128f_draw_r4.inc" /* @text 0x4BD0 */
#include "effect/lib/funnel/fx_orbit64b_place_r5.inc" /* @text 0x4FF8 */
#include "effect/lib/funnel/fx_orbit64_draw_r5.inc" /* @text 0x53DC */
#include "effect/lib/ring/fx_band2b_place_r2.inc" /* @text 0x5794 */
#include "effect/lib/ring/fx_disc_draw_n1.inc" /* @text 0x58F8 */
#include "effect/lib/flare/fx_flare_init_dead.inc"
#include "effect/lib/flare/fx_flare_draw.inc" /* dead here (z270's flares): only its literals are in the pool */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

/*
 * The effect function of z299 (and, with other values, z257): the controller (FxOrb64Ctl), the orbit-and-sphere burst
 * (+0x30C, fx_osb_*) and the motes burst of z270 behind it (+0x568, fx_mz_*). The start collects the targets and runs
 * the motes burst init and the orbit-and-sphere init. Each frame takes the first target attachment point, the
 * attachment points of the second mask and the first of them as the second point, scales their difference by
 * t / 65536, runs the motes burst from frame 10 and the orbit-and-sphere burst from the start, and pushes the stages of
 * both at fixed frames. It finishes when the motes stage reaches 0x10000 and gives up after 180 frames.
 */
s32 _unresolved(void* arg, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxOrb64Ctl* ctl = (FxOrb64Ctl*)arg;
    FxOsbWork* osb;
    FxMzWork* w;
    Vec dir;
    s32 i;
    s32 ret;

    osb = (FxOsbWork*)(ctl + 1);
    w = (FxMzWork*)((u8*)osb + 0x25C);
    if (cmd >= 0) {
        ret = fx_collect_targets((FxTargets*)ctl);
        if (ret == 0) {
            ret = fx_mz_init(ctl, cmd, w);
        }
        if (ret == 0) {
            ret = fx_osb_init(ctl, cmd, osb);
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
        model_get_attach_pos(ctl->b[i], 0, &w->tgt[i]);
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
    if (ctl->frame >= 10 && w->stage < FX_STAGE_DONE) {
        fx_mz_update((FxWaveCtl*)ctl, cmd, w);
    }
    if (ctl->frame >= 0 && osb->stage < FX_STAGE_DONE) {
        fx_osb_update(ctl, cmd, osb);
    }
    if (ctl->frame >= 0x14 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 0x2D && w->stage < 2) {
        w->stage = 2;
    }
    if (ctl->frame >= 0x2D && w->stage < 3) {
        w->stage = 3;
    }
    if (ctl->frame >= 0x32 && w->stage < 5) {
        w->stage = 5;
    }
    if (ctl->frame >= 0x50 && w->stage < 6) {
        w->stage = 6;
    }
    if (ctl->frame >= 0x78 && w->stage < FX_STAGE_END) {
        w->stage = FX_STAGE_END;
    }
    if (ctl->frame >= 0x19 && osb->stage < 1) {
        osb->stage = 1;
    }
    if (ctl->frame >= 0x50 && osb->stage < FX_STAGE_CLOSE) {
        osb->stage = FX_STAGE_CLOSE;
    }
    if (ctl->frame >= 0x64 && osb->stage < FX_STAGE_END) {
        osb->stage = FX_STAGE_END;
    }
    if (w->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
    }
    ctl->frame++;
    ctl->frame = ctl->frame % 0x1000000;
    if (ctl->frame >= 180) {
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

/* z270's start (its flare part), uncalled here: compiled after _unresolved, its literals 15 and 0.2 end the pool
 * as in z270. */
#include "effect/lib/flare/fx_flare_init_p7.inc"
