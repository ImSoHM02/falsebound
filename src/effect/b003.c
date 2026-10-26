/*
 * Effect module b003. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/ring/fx_chain_init_p1.inc" /* @text 0x824 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x127C */
#include "effect/lib/ring/fx_chain_step_p1.inc" /* @text 0x14DC */
#include "effect/lib/ring/fx_chain_place.inc" /* @text 0x1C14 */
#include "effect/lib/ring/fx_chain_draw.inc" /* @text 0x1ED4 */
#include "effect/lib/ring/fx_pairs128_place.inc" /* @text 0x251C */
#include "effect/lib/ring/fx_pairs128_draw_r1.inc" /* @text 0x27A4 */
#include "effect/lib/ring/fx_motes128b_place.inc" /* @text 0x2B6C */
#include "effect/lib/orb/fx_orbs3_draw.inc" /* @text 0x2D6C */
#include "effect/lib/ring/fx_grid4x96_place.inc" /* @text 0x3450 */
#include "effect/lib/ring/fx_grid4x96_draw.inc" /* @text 0x365C */
/* The orb library's start state: not called (stripped), its literals stay. */
#define fx_dual128_init_p1 fx_dual128_init_lib
#include "effect/lib/init/fx_dual128_init_p1.inc"
#undef fx_dual128_init_p1
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x3AC4 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x3CF4 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x3E9C */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x4234 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x43B0 */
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
/* @text 0x30 _unresolved (size 0x480) */

/* The module's own orb start is defined after _unresolved. */
static s32 fx_dual128_init_p11(FxWaveCtl* ctl, s32 unused, FxDual128Work* w);

#define CH_INIT fx_chain_init_p1
#define CH_ORB_INIT fx_dual128_init_p11
#define CH_STEP fx_chain_step_p1
#define CH_TEX3 0x38, 0x39, 0x3A
#define CH_LOCALS Vec pt[3];
#define CH_POS battle_model_attach_pos(t0, 0, &pt[0]); \
    battle_model_attach_pos(t0, 1, &pt[1]); \
    battle_model_attach_pos(t0, 2, &pt[2]); \
    PSVECAdd(&pt[0], &pt[1], &w->ctl.src); \
    PSVECAdd(&pt[2], &w->ctl.src, &w->ctl.src); \
    w->ctl.src.x = w->ctl.src.x / 3.0f; \
    w->ctl.src.y = w->ctl.src.y / 3.0f; \
    w->ctl.src.z = w->ctl.src.z / 3.0f;
#define CH_O_START 0xA
#define CH_C_START 0x32
#define CH_O_END 0x3C
#define CH_ONS \
    if (w->ctl.frame >= 0x52 && c->on[0] == 0) { \
        c->on[0] = 1; \
    } \
    if (w->ctl.frame >= 0x76 && c->on[1] == 0) { \
        c->on[1] = 1; \
    } \
    if (w->ctl.frame >= 0x94 && c->on[2] == 0) { \
        c->on[2] = 1; \
    }
#define CH_S5 0x64
#define CH_SA 0xB4
#define CH_SB 0xC8
#define CH_END 0x12C
#include "effect/lib/ring/chain_unresolved.inc"

#include "effect/lib/init/fx_dual128_init_p11.inc" /* @text 0x4B0 */
