/*
 * Effect module b002. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x15C4 */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x1760 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x19F4 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1C54 */
#include "effect/lib/funnel/fx_fn_init1_r1.inc" /* @text 0x1FD0 */
#include "effect/lib/funnel/fx_fn_update_r1.inc" /* @text 0x23FC */
#include "effect/lib/funnel/fx_funnel_rings2_r1.inc" /* @text 0x2D4C */
#include "effect/lib/funnel/fx_fnfl_rings_draw_r1.inc" /* @text 0x2F78 */
#include "effect/lib/funnel/fx_funnel_mesh_r1.inc" /* @text 0x3408 */
#include "effect/lib/funnel/fx_fn_dead_b.inc"
#include "effect/lib/funnel/fx_fnband_draw_n3.inc" /* @text 0x35D4 */
#include "effect/lib/funnel/fx_funnel_line_r1.inc" /* @text 0x3B64 */
#include "effect/lib/funnel/fx_fnline_draw_n4.inc" /* @text 0x3DBC */
#include "effect/lib/ring/fx_shells2_place.inc" /* @text 0x4108 */
#include "effect/lib/funnel/fx_fnhelix_draw_n5.inc" /* @text 0x4338 */
#include "effect/lib/funnel/fx_funnel_lattice_r1.inc" /* @text 0x4704 */
#include "effect/lib/funnel/fx_lattice5_draw_r1.inc" /* @text 0x4924 */
#include "effect/lib/funnel/fx_fn_update2_r1.inc" /* @text 0x4C50 */
#include "effect/lib/orb/fx_model8_mtx_r1.inc" /* @text 0x535C */
#include "effect/lib/funnel/fx_fnscreen_draw_r1.inc" /* @text 0x5684 */
#include "effect/lib/funnel/fx_funnel_orbs40_r1.inc" /* @text 0x59EC */
#include "effect/lib/funnel/fx_swarm40_draw_r1.inc" /* @text 0x5CA8 */
#include "effect/lib/funnel/fx_orbit64_place_r1.inc" /* @text 0x61BC */
#include "effect/lib/funnel/fx_orbit64_draw_r1.inc" /* @text 0x654C */
#include "effect/lib/funnel/fx_funnel_orbs_r1.inc" /* @text 0x6908 */
#include "effect/lib/funnel/fx_swarm128f_draw_r1.inc" /* @text 0x6B6C */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x4CC) */

#include "effect/lib/funnel/fn2_unresolved.inc"
#include "effect/lib/funnel/fx_fn_init2_r1.inc" /* @text 0x4FC */
#include "effect/lib/funnel/fx_fn_init2b_r1.inc" /* @text 0xDB0 */
