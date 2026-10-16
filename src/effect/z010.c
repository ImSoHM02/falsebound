/*
 * Effect module z010. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x170 _unresolved (size 0x44C) */
/* @text 0x5BC fn_9_5BC (size 0x7A4) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xD60 */
/* @text 0xFC0 fn_9_FC0 (size 0xC64) */
/* @text 0x1C24 fn_9_1C24 (size 0x4B8) */
/* @text 0x20DC fn_9_20DC (size 0x718) */
#include "effect/lib/b19/fx_b19_grid_place.inc" /* @text 0x27F4 */
/* @text 0x2AC8 fn_9_2AC8 (size 0x76C) */
#include "effect/lib/b19/fx_b19_orbit_place.inc" /* @text 0x3234 */
#include "effect/lib/funnel/fx_orbit64c_draw_r1.inc" /* @text 0x3620 */
#include "effect/lib/ring/fx_rings2x2b_place.inc" /* @text 0x39A4 */
#include "effect/lib/b19/fx_b19_rings_draw.inc" /* @text 0x3B64 */
#include "effect/lib/orb/fx_helix64b_place_r1.inc" /* @text 0x3FD0 */
#include "effect/lib/orb/fx_helix64b_draw_r1.inc" /* @text 0x4224 */
#include "effect/lib/ring/fx_halo33_place_r2.inc" /* @text 0x4538 */
#include "effect/lib/ring/fx_halo33_draw_r1.inc" /* @text 0x46FC */
#include "effect/lib/b19/fx_b19_swarm_place.inc" /* @text 0x4A08 */
#include "effect/lib/part/fx_swarm128_draw_r1.inc" /* @text 0x4C74 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_2.inc" /* @text 0x30 */
