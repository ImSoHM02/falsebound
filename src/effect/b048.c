/* Effect module b048: see effect/effect.h and docs/effect-lib.md. Each @text line is the function at that .text offset. */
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
#include "effect/lib/flare/fx_flare_step.inc"
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
/* The two starts are defined after _unresolved; declared here so that they go into .init with the entry points
 * (their retail places are right after _unresolved, before the library bodies). */
static s32 fx_streams_init_p2(FxWaveCtl* ctl, s32 cmd, FxStreamsWork* w);
static s32 fx_flare_init(FxWaveCtl* ctl, s32 cmd, FxFlareWork* w);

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
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxStreamsWork* w = (FxStreamsWork*)(ctl + 1);
    FxFlareWork* flare = (FxFlareWork*)((u8*)w + 0xA20);
    FxFlareScratch sc;
    Vec dir;
    Vec pt[3]; /* the midpoint pair; the third Vec is unused (the frame has room for it, as in b028/b032/b092) */
    s32 tgt_model;
    s32 src_model;
    s32 ret;

    if (cmd >= 0) {
        ret = fx_flare_init(ctl, cmd, flare);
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
            fx_set_target_joints3(1, 0x38, 0x3F, 1);
            ret = 0;
        }
        return ret;
    }
    ctl->running = 0;
    cam_copy_view_mtx(ctl->view);
    cam_get_billboard_mtx(ctl->base);
    tgt_model = effect_get_arg_c();
    src_model = effect_get_arg_b();
    battle_model_attach_pos(tgt_model, 0, &ctl->src);
    battle_model_attach_pos(src_model, 0, &ctl->p2);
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
    battle_model_attach_pos(tgt_model, 0, &ctl->src);
    if (ctl->frame >= 10 && flare->stage < FX_STAGE_DONE) {
        fx_flare_step(ctl, flare, &sc, tgt_model);
    }
    battle_model_attach_pos(tgt_model, 1, &pt[0]);
    battle_model_attach_pos(tgt_model, 2, &pt[1]);
    PSVECAdd(&pt[0], &pt[1], &ctl->src);
    ctl->src.x = ctl->src.x / 2.0f;
    ctl->src.y = ctl->src.y / 2.0f;
    ctl->src.z = ctl->src.z / 2.0f;
    w->org_s = ctl->src;
    if (ctl->frame >= 20 && w->stage < FX_STAGE_DONE) {
        fx_streams_update(ctl, cmd, w);
    }
    if (ctl->frame >= 0x82 && flare->stage < FX_STAGE_END) {
        flare->stage = FX_STAGE_END;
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
    if (ctl->frame >= 0x82 && w->stage < FX_STAGE_CLOSE) {
        w->stage = FX_STAGE_CLOSE;
    }
    if (ctl->frame >= 0x96 && w->stage < FX_STAGE_END) {
        w->stage = FX_STAGE_END;
    }
    if (ctl->frame >= 0xB4 && w->stage < FX_STAGE_DONE) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
    if (w->stage == FX_STAGE_DONE) {
        ctl->done = FX_STAGE_DONE;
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

#include "effect/lib/streams/fx_streams_init_p2.inc" /* @text 0x694 */
#include "effect/lib/flare/fx_flare_init.inc" /* @text 0xEF4 */
