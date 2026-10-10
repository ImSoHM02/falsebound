/*
 * Effect module b003. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/init/fx_dual128_init_p11.inc" /* @text 0x4B0 */
#include "effect/lib/ring/fx_chain_init_p1.inc" /* @text 0x824 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x127C */
/* @text 0x14DC fn_54_14DC (size 0x738) */
#include "effect/lib/ring/fx_chain_place.inc" /* @text 0x1C14 */
#include "effect/lib/ring/fx_chain_draw.inc" /* @text 0x1ED4 */
#include "effect/lib/ring/fx_pairs128_place.inc" /* @text 0x251C */
#include "effect/lib/ring/fx_pairs128_draw_r1.inc" /* @text 0x27A4 */
#include "effect/lib/ring/fx_motes128b_place.inc" /* @text 0x2B6C */
#include "effect/lib/orb/fx_orbs3_draw.inc" /* @text 0x2D6C */
#include "effect/lib/ring/fx_grid4x96_place.inc" /* @text 0x3450 */
#include "effect/lib/ring/fx_grid4x96_draw.inc" /* @text 0x365C */
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x3AC4 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x3CF4 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x3E9C */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x4234 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x43B0 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x480) */
