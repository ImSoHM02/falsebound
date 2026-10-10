/*
 * Effect module b171. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x408 fn_157_408 (size 0x9B8) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xDC0 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xF5C */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x11BC */
#include "effect/lib/scr/fx_scrmesh_step.inc" /* @text 0x1538 */
#include "effect/lib/orb/fx_disc_tables_place.inc" /* @text 0x20C0 */
#include "effect/lib/scr/fx_scrgrid_draw.inc" /* @text 0x239C */
#include "effect/lib/orb/fx_model8_mtx.inc" /* @text 0x2944 */
#include "effect/lib/orb/fx_model8_draw.inc" /* @text 0x2C6C */
#include "effect/lib/part/fx_swarm128_place.inc" /* @text 0x2FDC */
#include "effect/lib/part/fx_swarm128_draw.inc" /* @text 0x3224 */
#include "effect/lib/funnel/fx_orbit64b_place.inc" /* @text 0x3650 */
#include "effect/lib/funnel/fx_orbit64b_draw.inc" /* @text 0x3AA4 */
#include "effect/lib/orb/fx_helix64_place.inc" /* @text 0x3E60 */
#include "effect/lib/orb/fx_helix64_draw.inc" /* @text 0x406C */
#include "effect/lib/wave/fx_wave_pair.inc" /* @text 0x4380 */
#include "effect/lib/scr/fx_scrband_draw.inc" /* @text 0x44D0 */
#include "effect/lib/part/fx_swarm128b_place.inc" /* @text 0x4890 */
#include "effect/lib/part/fx_swarm128_draw_r3.inc" /* @text 0x4AFC */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3D8) */
