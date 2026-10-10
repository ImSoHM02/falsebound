/*
 * Effect module b092. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/scr/fx_scrmesh_init_p1.inc" /* @text 0x43C */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xDEC */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xF88 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x11E8 */
#include "effect/lib/scr/fx_scrmesh_step.inc" /* @text 0x1564 */
#include "effect/lib/orb/fx_disc_tables_place.inc" /* @text 0x20EC */
#include "effect/lib/scr/fx_scrgrid_draw.inc" /* @text 0x23C8 */
#include "effect/lib/orb/fx_model8_mtx.inc" /* @text 0x2970 */
#include "effect/lib/orb/fx_model8_draw.inc" /* @text 0x2C98 */
#include "effect/lib/part/fx_swarm128_place.inc" /* @text 0x3008 */
#include "effect/lib/part/fx_swarm128_draw.inc" /* @text 0x3250 */
#include "effect/lib/funnel/fx_orbit64b_place.inc" /* @text 0x367C */
#include "effect/lib/funnel/fx_orbit64b_draw.inc" /* @text 0x3AD0 */
#include "effect/lib/orb/fx_helix64_place.inc" /* @text 0x3E8C */
#include "effect/lib/orb/fx_helix64_draw.inc" /* @text 0x4098 */
#include "effect/lib/wave/fx_wave_pair.inc" /* @text 0x43AC */
#include "effect/lib/scr/fx_scrband_draw.inc" /* @text 0x44FC */
#include "effect/lib/part/fx_swarm128b_place.inc" /* @text 0x48BC */
#include "effect/lib/part/fx_swarm128_draw_r3.inc" /* @text 0x4B28 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x40C) */
