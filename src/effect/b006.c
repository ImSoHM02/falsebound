/*
 * Effect module b006. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* The chain library's start state: not called (stripped), its literals stay. */
#define fx_chain8_init_p1 fx_chain8_init_lib
#include "effect/lib/ring/fx_chain8_init_p1.inc"
#undef fx_chain8_init_p1
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xFC8 */
#include "effect/lib/ring/fx_chain8_step.inc" /* @text 0x1228 */
#include "effect/lib/ring/fx_chain_place_r4.inc" /* @text 0x1B54 */
#include "effect/lib/ring/fx_chain_draw_r1.inc" /* @text 0x1E14 */
#include "effect/lib/ring/fx_pairs128_place_r1.inc" /* @text 0x245C */
#include "effect/lib/ring/fx_pairs128_draw_r2.inc" /* @text 0x26E4 */
#include "effect/lib/ring/fx_motes128b_place_r1.inc" /* @text 0x2AAC */
#include "effect/lib/orb/fx_orbs3_draw_r1.inc" /* @text 0x2CAC */
#include "effect/lib/ring/fx_grid4x96_place_r1.inc" /* @text 0x3390 */
#include "effect/lib/ring/fx_grid4x96_draw_r1.inc" /* @text 0x359C */
/* The orb library's start state: not called (stripped), its literals stay. */
#define fx_dual128_init_p1 fx_dual128_init_lib
#include "effect/lib/init/fx_dual128_init_p1.inc"
#undef fx_dual128_init_p1
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x3A04 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x3C34 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x3DDC */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x4174 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x42F0 */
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

/* The module's own starts are defined after _unresolved. */
static s32 fx_chain8_init(void* unused0, s32 unused1, FxChain8Top* w);
static s32 fx_dual128_init_p1(FxWaveCtl* ctl, s32 unused, FxDual128Work* w);

#define CH_TOP FxChain8Top
#define CH_INIT fx_chain8_init
#define CH_ORB_INIT fx_dual128_init_p1
#define CH_STEP fx_chain8_step
#define CH_TEX 0x7A
#define CH_O_START 0
#define CH_C_START 0x41
#define CH_O_END 0x34
#define CH_ONS
#define CH_S5 0x5A
#define CH_SA 0xB4
#define CH_SB 0xDC
#define CH_END 0x12C

#include "effect/lib/ring/chain_unresolved.inc"

#include "effect/lib/init/fx_dual128_init_p1.inc" /* @text 0x3B8 */
#include "effect/lib/ring/fx_chain8_init.inc" /* @text 0x738 */
