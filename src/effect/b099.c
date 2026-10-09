/*
 * Effect module b099. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x40C fn_109_40C (size 0x848) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xC54 */
/* @text 0xEB4 fn_109_EB4 (size 0xFDC) */
#include "effect/lib/funnel/fx_orbit64c_place_r2.inc" /* @text 0x1E90 */
#include "effect/lib/funnel/fx_orbit64c_draw_r3.inc" /* @text 0x2284 */
#include "effect/lib/ring/fx_band2c_place.inc" /* @text 0x2608 */
#include "effect/lib/ring/fx_band2_draw_r1.inc" /* @text 0x27C8 */
/* @text 0x2BE8 fn_109_2BE8 (size 0x428) */
/* @text 0x3010 fn_109_3010 (size 0x554) */
#include "effect/lib/ring/fx_sphere64_place.inc" /* @text 0x3564 */
#include "effect/lib/orb/fx_helix64b_draw_r3.inc" /* @text 0x37B8 */
#include "effect/lib/ring/fx_halo33b_place.inc" /* @text 0x3ACC */
#include "effect/lib/ring/fx_halo33_draw_r3.inc" /* @text 0x3C90 */
/* @text 0x3F9C fn_109_3F9C (size 0x464) */
#include "effect/lib/trail/fx_streams80_draw.inc" /* @text 0x4400 */
#include "effect/lib/ring/fx_rings16x2_place.inc" /* @text 0x47A0 */
#include "effect/lib/ring/fx_discs16_draw_r1.inc" /* @text 0x4A40 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3DC) */
