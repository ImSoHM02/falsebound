/*
 * Effect module b127. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/init/fx_dual128_init_p7.inc" /* @text 0x574 */
#include "effect/lib/ring/fx_chain_init_p2.inc" /* @text 0x8EC */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1344 */
#include "effect/lib/ring/fx_chain_step_p1.inc" /* @text 0x15A4 */
#include "effect/lib/ring/fx_chain_place.inc" /* @text 0x1CDC */
#include "effect/lib/ring/fx_chain_draw.inc" /* @text 0x1F9C */
#include "effect/lib/ring/fx_pairs128_place.inc" /* @text 0x25E4 */
#include "effect/lib/ring/fx_pairs128_draw_r1.inc" /* @text 0x286C */
#include "effect/lib/ring/fx_motes128b_place.inc" /* @text 0x2C34 */
#include "effect/lib/orb/fx_orbs3_draw.inc" /* @text 0x2E34 */
#include "effect/lib/ring/fx_grid4x96_place.inc" /* @text 0x3518 */
#include "effect/lib/ring/fx_grid4x96_draw.inc" /* @text 0x3724 */
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x3B8C */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x3DBC */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x3F64 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x42FC */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x4478 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
/* @text 0x38 _unresolved (size 0x53C) */
