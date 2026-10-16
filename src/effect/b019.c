/*
 * Effect module b019. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x3F8 fn_69_3F8 (size 0x7B0) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xBA8 */
/* @text 0xE08 fn_69_E08 (size 0xC64) */
/* @text 0x1A6C fn_69_1A6C (size 0x4B8) */
/* @text 0x1F24 fn_69_1F24 (size 0x718) */
#include "effect/lib/b19/fx_b19_grid_place.inc" /* @text 0x263C */
/* @text 0x2910 fn_69_2910 (size 0x76C) */
#include "effect/lib/b19/fx_b19_orbit_place.inc" /* @text 0x307C */
#include "effect/lib/funnel/fx_orbit64c_draw_r1.inc" /* @text 0x3468 */
#include "effect/lib/ring/fx_rings2x2b_place.inc" /* @text 0x37EC */
#include "effect/lib/b19/fx_b19_rings_draw.inc" /* @text 0x39AC */
#include "effect/lib/orb/fx_helix64b_place_r1.inc" /* @text 0x3E18 */
#include "effect/lib/orb/fx_helix64b_draw_r1.inc" /* @text 0x406C */
#include "effect/lib/ring/fx_halo33_place_r2.inc" /* @text 0x4380 */
#include "effect/lib/ring/fx_halo33_draw_r1.inc" /* @text 0x4544 */
#include "effect/lib/b19/fx_b19_swarm_place.inc" /* @text 0x4850 */
#include "effect/lib/part/fx_swarm128_draw_r1.inc" /* @text 0x4ABC */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3C8) */
