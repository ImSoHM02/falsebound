/*
 * Effect module b162. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/funnel/fx_fn_init2_p3.inc" /* @text 0x440 */
#include "effect/lib/funnel/fx_fn_init2c.inc" /* @text 0xD20 */
#include "effect/lib/funnel/fx_fn_init1_p3.inc" /* @text 0x1544 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x1968 */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x1B04 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1D98 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1FF8 */
#include "effect/lib/funnel/fx_fn_update.inc" /* @text 0x2374 */
#include "effect/lib/funnel/fx_funnel_rings2.inc" /* @text 0x2C54 */
#include "effect/lib/funnel/fx_rings2_draw.inc" /* @text 0x2E80 */
#include "effect/lib/funnel/fx_funnel_mesh.inc" /* @text 0x329C */
#include "effect/lib/funnel/fx_fnband_draw.inc" /* @text 0x3468 */
#include "effect/lib/funnel/fx_funnel_line.inc" /* @text 0x3A14 */
#include "effect/lib/funnel/fx_fnline_draw.inc" /* @text 0x3C6C */
#include "effect/lib/funnel/fx_funnel_helix2.inc" /* @text 0x3FD4 */
#include "effect/lib/funnel/fx_fnhelix_draw.inc" /* @text 0x41E4 */
#include "effect/lib/funnel/fx_funnel_lattice.inc" /* @text 0x4584 */
#include "effect/lib/funnel/fx_lattice5_draw.inc" /* @text 0x47A4 */
#include "effect/lib/funnel/fx_fn_update2.inc" /* @text 0x4AD0 */
#include "effect/lib/funnel/fx_fnmodel8_mtx.inc" /* @text 0x5110 */
#include "effect/lib/funnel/fx_fnscreen_draw.inc" /* @text 0x5438 */
#include "effect/lib/funnel/fx_funnel_orbs40.inc" /* @text 0x57A0 */
#include "effect/lib/funnel/fx_swarm40_draw.inc" /* @text 0x5A5C */
#include "effect/lib/funnel/fx_orbit64_place.inc" /* @text 0x5F70 */
#include "effect/lib/funnel/fx_orbit64_draw.inc" /* @text 0x6300 */
#include "effect/lib/funnel/fx_funnel_orbs.inc" /* @text 0x66BC */
#include "effect/lib/funnel/fx_swarm128f_draw.inc" /* @text 0x6920 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x410) */
