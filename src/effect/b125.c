/* Effect module b125 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxchain_burst.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x638 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x7D4 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xA34 */
#include "effect/lib/ring/fx_chain_init.inc" /* @text 0xDB0 */
#include "effect/lib/ring/fx_chain_step_b125.inc" /* @text 0x1808 */
#include "effect/lib/ring/fx_chain_place.inc" /* @text 0x1F40 */
#include "effect/lib/ring/fx_chain_draw.inc" /* @text 0x2200 */
#include "effect/lib/ring/fx_pairs128_place.inc" /* @text 0x2848 */
#include "effect/lib/ring/fx_pairs128_draw_r6.inc" /* @text 0x2AD0 */
#include "effect/lib/ring/fx_motes128b_place.inc" /* @text 0x2E98 */
#include "effect/lib/orb/fx_orbs3_draw.inc" /* @text 0x3098 */
#include "effect/lib/ring/fx_grid4x96_place.inc" /* @text 0x377C */
#include "effect/lib/ring/fx_grid4x96_draw.inc" /* @text 0x3988 */
/* The orb library's start, uncalled (the linker drops it): with the orbs' placement, also uncalled: their literals
 * 0.8 and 1.4 sit in the pool before this module's own start's, as in b001. */
#define fx_dual128_init_p1 fx_dual128_init_lib
#include "effect/lib/init/fx_dual128_init_p1.inc"
#undef fx_dual128_init_p1
#include "effect/lib/orb/fx_orbs_place_b.inc"
#include "effect/lib/chain_burst/fx_ch125_init.inc" /* @text 0x3DF0 */
/* Uncalled funnel library bodies (the linker drops them): their literals 1792, 336, 1536 and 1/128 follow the
 * start's in the pool, as in b078/b106. */
#include "effect/lib/funnel/fx_orbit64_place.inc"
#include "effect/lib/funnel/fx_orbit64_draw.inc"
#include "effect/lib/chain_burst/fx_ch125_step.inc" /* @text 0x4494 */
#include "effect/lib/chain_burst/fx_ch125_mb_place.inc" /* @text 0x4A18 */
#include "effect/lib/chain_burst/fx_ch125_shell_draw.inc" /* @text 0x4CB0 */
#include "effect/lib/orb/fx_model8_mtx_r4.inc" /* @text 0x5248 */
#include "effect/lib/orb/fx_model8_draw_r2.inc" /* @text 0x5570 */
#include "effect/lib/ring/fx_sphere32_place.inc" /* @text 0x58E0 */
#include "effect/lib/chain_burst/fx_ch125_rays_draw.inc" /* @text 0x5AD4 */
#include "effect/lib/chain_burst/fx_ch125_sparks_place.inc" /* @text 0x5E68 */
#include "effect/lib/chain_burst/fx_ch125_sparks_draw.inc" /* @text 0x613C */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
/* @text 0x40 _unresolved (size 0x5F8) */

/*
 * The start's attachment points: point 0x66 of the first target and point 1 of the second. An inline helper in the
 * original, as in b128.
 */
static inline void fx_b125_attach_points(void)
{
    s32 tgt_model;
    s32 src_model;

    tgt_model = effect_get_arg_c();
    src_model = effect_get_arg_b();
    battle_model_set_attach_joint(tgt_model, 0, 0x66);
    battle_model_set_attach_joint(src_model, 0, 1);
}

/*
 * The effect function of b125: the controller, the chain part (FxChainTop, +0x30C) and the second part (FxCh125Work,
 * +0x2D5C; its start only runs when the chain's start worked). The start resets the controller and sets one
 * attachment point of the first target (0x66) and one of the second. Each frame: the end points, the second part from
 * frame 0xF and the chain from frame 0x50 (each while its stage is below 0x10000). The second part's stage 1 at 0x32,
 * and at 0x44 stage 2 with every spark restarted (progress -i * 0x4000 / 100, flags cleared) and new spark settings
 * (orange, falling slower and smaller), then stage 3. The chain grows from 0x5D, both parts reach stage 5 at 0x74 and
 * the fade-out at 0x8C. The effect ends after 0x12C frames, or when the chain is over.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxChainTop* chain = (FxChainTop*)(ctl + 1);
    FxCh125Work* w = (FxCh125Work*)((u8*)chain + 0x2A50);
    Vec dir;
    s32 tgt_model;
    s32 src_model;
    int i;
    s32 ret;

    if (cmd >= 0) {
        if (fx_chain_init(ctl, cmd, chain) == 0) {
            fx_ch125_init(ctl, cmd, w);
        }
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
        fx_b125_attach_points();
        return 0;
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
    if (ctl->frame >= 0xF && w->stage < FX_STAGE_DONE) {
        fx_ch125_step(ctl, cmd, w);
    }
    if (ctl->frame >= 0x50 && chain->stage < FX_STAGE_DONE) {
        fx_chain_step_b125(ctl, cmd, chain);
    }
    if (ctl->frame >= 0x32 && w->stage < 1) {
        w->stage = 1;
    }
    if (ctl->frame >= 0x44 && w->stage < 2) {
        w->stage = 2;
        for (i = 0; i < 100; i++) {
            w->sprog[i] = (i * -0x4000) / 100;
            w->sflag[i] = 0;
        }
        w->scol[0] = 0x80;
        w->scol[1] = 0x60;
        w->scol[2] = 0x50;
        w->scol[3] = 0x10;
        w->boost = 0;
        w->boost_rate = 0x200;
        w->srate = 0x287;
        w->k2b30 = 0;
        w->place_spin = 0;
        w->draw_spin = 0x60;
        w->srad0 = 1.0f;
        w->srad1 = 8.0f;
        w->srad3 = 1.0f;
        w->ssize0 = 4.0f;
        w->ssize1 = 6.0f;
        w->ssize2 = 2.0f;
    }
    if (ctl->frame >= 0x44 && w->stage < 3) {
        w->stage = 3;
    }
    if (ctl->frame >= 0x5D && chain->on[0] == 0) {
        chain->on[0] = 1;
    }
    if (ctl->frame >= 0x74 && chain->stage < 5) {
        chain->stage = 5;
        w->stage = 5;
    }
    if (ctl->frame >= 0x8C && chain->stage < FX_STAGE_CLOSE) {
        chain->stage = FX_STAGE_CLOSE;
    }
    if (ctl->frame >= 0x8C && chain->stage < FX_STAGE_END) {
        chain->stage = FX_STAGE_END;
        w->stage = FX_STAGE_END;
    }
    if (chain->stage == FX_STAGE_DONE) {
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
