/*
 * Effect module b135. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x460 */
#include "effect/lib/funnel/fx_beam_init.inc" /* @text 0x6C0 */
#include "effect/lib/funnel/fx_beam_step.inc" /* @text 0xE3C */
#include "effect/lib/funnel/fx_orbit64c_place.inc" /* @text 0x1CA0 */
#include "effect/lib/funnel/fx_orbit64c_draw.inc" /* @text 0x2094 */
#include "effect/lib/ring/fx_band2_place.inc" /* @text 0x2418 */
#include "effect/lib/ring/fx_band2_draw.inc" /* @text 0x25D8 */
#include "effect/lib/funnel/fx_strands32_place.inc" /* @text 0x29F8 */
#include "effect/lib/funnel/fx_strands32_draw.inc" /* @text 0x2DA4 */
#include "effect/lib/orb/fx_helix64b_place.inc" /* @text 0x32E0 */
#include "effect/lib/orb/fx_helix64b_draw.inc" /* @text 0x3534 */
#include "effect/lib/ring/fx_halo33_place.inc" /* @text 0x3848 */
#include "effect/lib/ring/fx_halo33_draw.inc" /* @text 0x3A0C */
#include "effect/lib/funnel/fx_orbit64d_place.inc" /* @text 0x3D18 */
#include "effect/lib/funnel/fx_orbit64d_draw.inc" /* @text 0x412C */
#include "effect/lib/ring/fx_discs16_place.inc" /* @text 0x44B0 */
#include "effect/lib/ring/fx_discs16_draw.inc" /* @text 0x4750 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x430) */
