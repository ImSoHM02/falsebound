/*
 * Effect module b001. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/init/fx_dual128_init_p12.inc" /* @text 0x3D8 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x74C */
#include "effect/lib/ring/fx_chain_init.inc" /* @text 0x9AC */
/* @text 0x1404 fn_52_1404 (size 0x738) */
#include "effect/lib/ring/fx_chain_place.inc" /* @text 0x1B3C */
#include "effect/lib/ring/fx_chain_draw.inc" /* @text 0x1DFC */
#include "effect/lib/ring/fx_pairs128_place.inc" /* @text 0x2444 */
#include "effect/lib/ring/fx_pairs128_draw.inc" /* @text 0x26CC */
#include "effect/lib/ring/fx_motes128b_place.inc" /* @text 0x2A94 */
#include "effect/lib/orb/fx_orbs3_draw.inc" /* @text 0x2C94 */
#include "effect/lib/ring/fx_grid4x96_place.inc" /* @text 0x3378 */
#include "effect/lib/ring/fx_grid4x96_draw.inc" /* @text 0x3584 */
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x39EC */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x3C1C */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x3DC4 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x415C */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x42D8 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3A8) */
