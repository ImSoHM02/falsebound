/*
 * Effect module b133. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/funnel/fx_beam_init_p1.inc" /* @text 0x4F8 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xC70 */
#include "effect/lib/funnel/fx_beam_step.inc" /* @text 0xED0 */
#include "effect/lib/funnel/fx_orbit64c_place.inc" /* @text 0x1D34 */
#include "effect/lib/funnel/fx_orbit64c_draw.inc" /* @text 0x2128 */
#include "effect/lib/ring/fx_band2_place.inc" /* @text 0x24AC */
#include "effect/lib/ring/fx_band2_draw.inc" /* @text 0x266C */
#include "effect/lib/funnel/fx_strands32_place.inc" /* @text 0x2A8C */
#include "effect/lib/funnel/fx_strands32_draw.inc" /* @text 0x2E38 */
#include "effect/lib/orb/fx_helix64b_place.inc" /* @text 0x3374 */
#include "effect/lib/orb/fx_helix64b_draw.inc" /* @text 0x35C8 */
#include "effect/lib/ring/fx_halo33_place.inc" /* @text 0x38DC */
#include "effect/lib/ring/fx_halo33_draw.inc" /* @text 0x3AA0 */
#include "effect/lib/funnel/fx_orbit64d_place.inc" /* @text 0x3DAC */
#include "effect/lib/funnel/fx_orbit64d_draw.inc" /* @text 0x41C0 */
#include "effect/lib/ring/fx_discs16_place.inc" /* @text 0x4544 */
#include "effect/lib/ring/fx_discs16_draw.inc" /* @text 0x47E4 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x4C8) */
