/*
 * Effect module b100. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x40C fn_110_40C (size 0x864) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xC70 */
/* @text 0xED0 fn_110_ED0 (size 0xFDC) */
#include "effect/lib/funnel/fx_orbit64c_place_r2.inc" /* @text 0x1EAC */
#include "effect/lib/funnel/fx_orbit64c_draw_r3.inc" /* @text 0x22A0 */
#include "effect/lib/ring/fx_band2c_place.inc" /* @text 0x2624 */
#include "effect/lib/ring/fx_band2_draw_r1.inc" /* @text 0x27E4 */
/* @text 0x2C04 fn_110_2C04 (size 0x428) */
/* @text 0x302C fn_110_302C (size 0x554) */
#include "effect/lib/ring/fx_sphere64_place.inc" /* @text 0x3580 */
#include "effect/lib/orb/fx_helix64b_draw_r3.inc" /* @text 0x37D4 */
#include "effect/lib/ring/fx_halo33b_place.inc" /* @text 0x3AE8 */
#include "effect/lib/ring/fx_halo33_draw_r3.inc" /* @text 0x3CAC */
/* @text 0x3FB8 fn_110_3FB8 (size 0x464) */
#include "effect/lib/trail/fx_streams80_draw.inc" /* @text 0x441C */
#include "effect/lib/ring/fx_rings16x2_place.inc" /* @text 0x47BC */
#include "effect/lib/ring/fx_discs16_draw_r1.inc" /* @text 0x4A5C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3DC) */
