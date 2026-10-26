/*
 * Effect module b125. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxch125.h>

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
#include "effect/lib/ch125/fx_ch125_init.inc" /* @text 0x3DF0 */
/* Uncalled funnel library bodies (the linker drops them): their literals 1792, 336, 1536 and 1/128 follow the
 * start's in the pool, as in b078/b106. */
#include "effect/lib/funnel/fx_orbit64_place.inc"
#include "effect/lib/funnel/fx_orbit64_draw.inc"
#include "effect/lib/ch125/fx_ch125_step.inc" /* @text 0x4494 */
#include "effect/lib/ch125/fx_ch125_mb_place.inc" /* @text 0x4A18 */
#include "effect/lib/ch125/fx_ch125_shell_draw.inc" /* @text 0x4CB0 */
#include "effect/lib/orb/fx_model8_mtx_r4.inc" /* @text 0x5248 */
#include "effect/lib/orb/fx_model8_draw_r2.inc" /* @text 0x5570 */
#include "effect/lib/ring/fx_sphere32_place.inc" /* @text 0x58E0 */
#include "effect/lib/ch125/fx_ch125_rays_draw.inc" /* @text 0x5AD4 */
#include "effect/lib/ch125/fx_ch125_sparks_place.inc" /* @text 0x5E68 */
#include "effect/lib/ch125/fx_ch125_sparks_draw.inc" /* @text 0x613C */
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
/* @text 0x40 _unresolved (size 0x5F8) */

/*
 * The start's attachment points: point 0x66 of the first target and point 1 of the second. An inline helper in the
 * original, as in b128: its two values are frontend temporaries (the arg_b result copy is coalesced into its variable),
 * while the frame part's t0/t1 are the function's named locals.
 */
static inline void fx_b125_attach_points(void)
{
    s32 t0;
    s32 t1;

    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
    battle_model_set_attach_joint(t0, 0, 0x66);
    battle_model_set_attach_joint(t1, 0, 1);
}

/*
 * The effect function of b125: the controller, the chain part (FxChainTop, +0x30C) and the second part (FxCh125Work,
 * +0x2D5C; its start only runs when the chain's start worked). The start resets the controller and sets one
 * attachment point of the first target (0x66) and one of the second. Each frame: the end points, the second part from
 * frame 0xF and the chain from frame 0x50 (each while its stage is below 0x10000); the second part's stage 1 at 0x32,
 * and at 0x44 stage 2 with every spark restarted (progress -i * 0x4000 / 100, flags cleared) and new spark settings
 * (orange, falling slower and smaller), then stage 3; the chain grows from 0x5D, both parts reach stage 5 at 0x74 and
 * the fade-out at 0x8C. The effect ends after 0x12C frames, or when the chain is over.
 */
s32 _unresolved(FxWaveCtl* ctl, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    FxChainTop* c = (FxChainTop*)((u8*)ctl + 0x30C);
    FxCh125Work* w = (FxCh125Work*)((u8*)c + 0x2A50);
    Vec dir;
    s32 t0;
    s32 t1;
    int i;
    s32 ret;

    if (cmd >= 0) {
        if (fx_chain_init(ctl, cmd, c) == 0) {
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
    t0 = effect_get_arg_c();
    t1 = effect_get_arg_b();
    battle_model_attach_pos(t0, 0, &ctl->src);
    battle_model_attach_pos(t1, 0, &ctl->p2);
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
    if (ctl->frame >= 0xF && w->stage < 0x10000) {
        fx_ch125_step(ctl, cmd, w);
    }
    if (ctl->frame >= 0x50 && c->stage < 0x10000) {
        fx_chain_step_b125(ctl, cmd, c);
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
        w->k2b3c = 1.0f;
        w->k2b40 = 8.0f;
        w->k2b44 = 1.0f;
        w->k2b48 = 4.0f;
        w->k2b4c = 6.0f;
        w->k2b50 = 2.0f;
    }
    if (ctl->frame >= 0x44 && w->stage < 3) {
        w->stage = 3;
    }
    if (ctl->frame >= 0x5D && c->on[0] == 0) {
        c->on[0] = 1;
    }
    if (ctl->frame >= 0x74 && c->stage < 5) {
        c->stage = 5;
        w->stage = 5;
    }
    if (ctl->frame >= 0x8C && c->stage < 0xFFFE) {
        c->stage = 0xFFFE;
    }
    if (ctl->frame >= 0x8C && c->stage < 0xFFFF) {
        c->stage = 0xFFFF;
        w->stage = 0xFFFF;
    }
    if (c->stage == 0x10000) {
        ctl->done = 0x10000;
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
