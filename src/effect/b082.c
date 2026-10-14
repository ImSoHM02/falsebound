/*
 * Effect module b082. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/streams/fx_streams_init.inc" /* @text 0x458 */
/* @text 0xCBC fn_98_CBC (size 0x3E0) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x109C */
/* @text 0x12FC fn_98_12FC (size 0x3A4) */
#include "effect/lib/streams/fx_streams_update.inc" /* @text 0x16A0 */
#include "effect/lib/funnel/fx_orbit64c_place_r2.inc" /* @text 0x267C */
#include "effect/lib/funnel/fx_orbit64c_draw_r3.inc" /* @text 0x2A70 */
#include "effect/lib/ring/fx_band2c_place.inc" /* @text 0x2DF4 */
#include "effect/lib/ring/fx_band2_draw_r1.inc" /* @text 0x2FB4 */
#include "effect/lib/streams/fx_streams32_place.inc" /* @text 0x33D4 */
#include "effect/lib/streams/fx_streams32_draw.inc" /* @text 0x37FC */
#include "effect/lib/ring/fx_sphere64_place.inc" /* @text 0x3D50 */
#include "effect/lib/orb/fx_helix64b_draw_r3.inc" /* @text 0x3FA4 */
#include "effect/lib/ring/fx_halo33b_place.inc" /* @text 0x42B8 */
#include "effect/lib/ring/fx_halo33_draw_r3.inc" /* @text 0x447C */
#include "effect/lib/streams/fx_streams80_place.inc" /* @text 0x4788 */
#include "effect/lib/trail/fx_streams80_draw.inc" /* @text 0x4BEC */
#include "effect/lib/ring/fx_rings16x2_place.inc" /* @text 0x4F8C */
#include "effect/lib/ring/fx_discs16_draw_r1.inc" /* @text 0x522C */
/* @text 0x5650 fn_98_5650 (size 0x5EC) */
/* @text 0x5C3C fn_98_5C3C (size 0x298) */
/* @text 0x5ED4 fn_98_5ED4 (size 0x784) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x428) */
