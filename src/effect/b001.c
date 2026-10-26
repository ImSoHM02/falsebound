/*
 * Effect module b001. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x74C */
#include "effect/lib/ring/fx_chain_init.inc" /* @text 0x9AC */
#include "effect/lib/ring/fx_chain_step.inc" /* @text 0x1404 */
#include "effect/lib/ring/fx_chain_place.inc" /* @text 0x1B3C */
#include "effect/lib/ring/fx_chain_draw.inc" /* @text 0x1DFC */
#include "effect/lib/ring/fx_pairs128_place.inc" /* @text 0x2444 */
#include "effect/lib/ring/fx_pairs128_draw.inc" /* @text 0x26CC */
#include "effect/lib/ring/fx_motes128b_place.inc" /* @text 0x2A94 */
#include "effect/lib/orb/fx_orbs3_draw.inc" /* @text 0x2C94 */
#include "effect/lib/ring/fx_grid4x96_place.inc" /* @text 0x3378 */
#include "effect/lib/ring/fx_grid4x96_draw.inc" /* @text 0x3584 */
/* The orb library's start state: not called (stripped), its literals stay. */
#define fx_dual128_init_p1 fx_dual128_init_lib
#include "effect/lib/init/fx_dual128_init_p1.inc"
#undef fx_dual128_init_p1
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x39EC */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x3C1C */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x3DC4 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x415C */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x42D8 */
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
/* @text 0x30 _unresolved (size 0x3A8) */

/* The module's own orb start is defined after _unresolved. */
static s32 fx_dual128_init_p12(FxWaveCtl* ctl, s32 unused, FxDual128Work* w);

#define CH_INIT fx_chain_init
#define CH_ORB_INIT fx_dual128_init_p12
#define CH_STEP fx_chain_step
#define CH_TEX 0x4C
#define CH_O_START 0xA
#define CH_C_START 0x32
#define CH_O_END 0x28
#define CH_ON 0x42
#define CH_S5 0x58
#define CH_SA 0x78
#define CH_SB 0x78
#define CH_END 0x12C
#include "effect/lib/ring/chain_unresolved.inc"

#include "effect/lib/init/fx_dual128_init_p12.inc" /* @text 0x3D8 */
