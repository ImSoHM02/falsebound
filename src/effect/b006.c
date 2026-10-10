/*
 * Effect module b006. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/init/fx_dual128_init_p1.inc" /* @text 0x3B8 */
/* @text 0x738 fn_57_738 (size 0x890) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xFC8 */
/* @text 0x1228 fn_57_1228 (size 0x92C) */
#include "effect/lib/ring/fx_chain_place_r4.inc" /* @text 0x1B54 */
#include "effect/lib/ring/fx_chain_draw_r1.inc" /* @text 0x1E14 */
#include "effect/lib/ring/fx_pairs128_place_r1.inc" /* @text 0x245C */
#include "effect/lib/ring/fx_pairs128_draw_r2.inc" /* @text 0x26E4 */
#include "effect/lib/ring/fx_motes128b_place_r1.inc" /* @text 0x2AAC */
#include "effect/lib/orb/fx_orbs3_draw_r1.inc" /* @text 0x2CAC */
#include "effect/lib/ring/fx_grid4x96_place_r1.inc" /* @text 0x3390 */
#include "effect/lib/ring/fx_grid4x96_draw_r1.inc" /* @text 0x359C */
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x3A04 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x3C34 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x3DDC */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x4174 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x42F0 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x388) */
