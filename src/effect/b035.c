/*
 * Effect module b035. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/mb/fx_mc_init.inc" /* @text 0x834 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xAA4 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xC40 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xEA0 */
/* @text 0x121C fn_85_121C (size 0x554) */
#include "effect/lib/mb/fx_mb_update.inc" /* @text 0x1770 */
#include "effect/lib/mb/fx_mb_place.inc" /* @text 0x1FFC */
#include "effect/lib/mb/fx_mb_draw.inc" /* @text 0x2274 */
#include "effect/lib/ring/fx_motes128e_place.inc" /* @text 0x280C */
#include "effect/lib/funnel/fx_swarm128g_draw.inc" /* @text 0x2A4C */
#include "effect/lib/funnel/fx_orbit64b_place_r3.inc" /* @text 0x2E78 */
#include "effect/lib/funnel/fx_orbit64_draw_r2.inc" /* @text 0x32CC */
#include "effect/lib/ring/fx_band2b_place.inc" /* @text 0x3688 */
#include "effect/lib/ring/fx_disc_draw_r1.inc" /* @text 0x37D8 */
#include "effect/lib/flare/fx_flare_draw.inc" /* @text 0x3B5C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x804) */
