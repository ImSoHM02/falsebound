/*
 * Effect module b181. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/funnel/fx_fn_init2e_p1.inc" /* @text 0x440 */
#include "effect/lib/funnel/fx_fn_init2d_p1.inc" /* @text 0xD1C */
#include "effect/lib/funnel/fx_fn_init1_p5.inc" /* @text 0x1548 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x1964 */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x1B00 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1D94 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1FF4 */
#include "effect/lib/funnel/fx_fn_update.inc" /* @text 0x2370 */
#include "effect/lib/funnel/fx_funnel_rings2.inc" /* @text 0x2C50 */
#include "effect/lib/funnel/fx_rings2_draw.inc" /* @text 0x2E7C */
#include "effect/lib/funnel/fx_funnel_mesh.inc" /* @text 0x3298 */
#include "effect/lib/funnel/fx_fnband_draw.inc" /* @text 0x3464 */
#include "effect/lib/funnel/fx_funnel_line.inc" /* @text 0x3A10 */
#include "effect/lib/funnel/fx_fnline_draw.inc" /* @text 0x3C68 */
#include "effect/lib/funnel/fx_funnel_helix2.inc" /* @text 0x3FD0 */
#include "effect/lib/funnel/fx_fnhelix_draw.inc" /* @text 0x41E0 */
#include "effect/lib/funnel/fx_funnel_lattice.inc" /* @text 0x4580 */
#include "effect/lib/funnel/fx_lattice5_draw.inc" /* @text 0x47A0 */
#include "effect/lib/funnel/fx_fn_update2.inc" /* @text 0x4ACC */
#include "effect/lib/funnel/fx_fnmodel8_mtx.inc" /* @text 0x510C */
#include "effect/lib/funnel/fx_fnscreen_draw.inc" /* @text 0x5434 */
#include "effect/lib/funnel/fx_funnel_orbs40.inc" /* @text 0x579C */
#include "effect/lib/funnel/fx_swarm40_draw.inc" /* @text 0x5A58 */
#include "effect/lib/funnel/fx_orbit64_place.inc" /* @text 0x5F6C */
#include "effect/lib/funnel/fx_orbit64_draw.inc" /* @text 0x62FC */
#include "effect/lib/funnel/fx_funnel_orbs.inc" /* @text 0x66B8 */
#include "effect/lib/funnel/fx_swarm128f_draw.inc" /* @text 0x691C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x410) */
