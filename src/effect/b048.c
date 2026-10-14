/*
 * Effect module b048. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/streams/fx_streams_init_p2.inc" /* @text 0x694 */
#include "effect/lib/flare/fx_flare_init.inc" /* @text 0xEF4 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x10D8 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1274 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x14D4 */
#include "effect/lib/streams/fx_streams_update.inc" /* @text 0x1850 */
#include "effect/lib/funnel/fx_orbit64c_place_r2.inc" /* @text 0x282C */
#include "effect/lib/funnel/fx_orbit64c_draw_r3.inc" /* @text 0x2C20 */
#include "effect/lib/ring/fx_band2c_place.inc" /* @text 0x2FA4 */
#include "effect/lib/ring/fx_band2_draw_r1.inc" /* @text 0x3164 */
#include "effect/lib/streams/fx_streams32_place.inc" /* @text 0x3584 */
#include "effect/lib/streams/fx_streams32_draw.inc" /* @text 0x39AC */
#include "effect/lib/ring/fx_sphere64_place.inc" /* @text 0x3F00 */
#include "effect/lib/orb/fx_helix64b_draw_r3.inc" /* @text 0x4154 */
#include "effect/lib/ring/fx_halo33b_place.inc" /* @text 0x4468 */
#include "effect/lib/ring/fx_halo33_draw_r3.inc" /* @text 0x462C */
#include "effect/lib/streams/fx_streams80_place.inc" /* @text 0x4938 */
#include "effect/lib/trail/fx_streams80_draw.inc" /* @text 0x4D9C */
#include "effect/lib/ring/fx_rings16x2_place.inc" /* @text 0x513C */
#include "effect/lib/ring/fx_discs16_draw_r1.inc" /* @text 0x53DC */
#include "effect/lib/flare/fx_flare_draw.inc" /* @text 0x5800 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x664) */
