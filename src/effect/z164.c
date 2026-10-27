/*
 * Effect module z164. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxra.h>

#include "effect/lib/pool_prefix.inc"
#include "effect/lib/funnel/fx_fnp_dead_a.inc"

#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x10EC */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x1288 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x151C */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x177C */
#include "effect/lib/funnel/fx_fnp_update_z164.inc" /* @text 0x1AF8 */
#include "effect/lib/ring/fx_rings2_place.inc" /* @text 0x256C */
#include "effect/lib/funnel/fx_rings2_draw_z164.inc" /* @text 0x2798 */
#include "effect/lib/funnel/fx_grid9_place.inc" /* @text 0x2BB4 */
#include "effect/lib/funnel/fx_fnband_draw_r1.inc" /* @text 0x2D80 */
#include "effect/lib/prim/fx_line9_place.inc" /* @text 0x332C */
#include "effect/lib/funnel/fx_fnline_draw_n3.inc" /* @text 0x3584 */
#include "effect/lib/funnel/fx_funnel_helix2_r1.inc" /* @text 0x3908 */
#include "effect/lib/funnel/fx_fnhelix_draw_r1.inc" /* @text 0x3B18 */
#include "effect/lib/ring/fx_lattice5_place.inc" /* @text 0x3EB8 */
#include "effect/lib/ring/fx_bands5_draw.inc" /* @text 0x40D8 */
/* The second part's library start, uncalled (stripped) in front of its update: its literals 180, 1.3, 0.7 sit here in
 * the pool; the module's own start (fx_fn_init2_ra, compiled into .init after _unresolved) reuses them. */
#define fx_fn_init2_ra fx_fn_init2_ra_lib
#include "effect/lib/funnel/fx_fn_init2_ra.inc"
#undef fx_fn_init2_ra
#include "effect/lib/funnel/fx_fn_update2_ra.inc" /* @text 0x4404 */
#include "effect/lib/funnel/fx_fnmodel8_mtx_ra.inc" /* @text 0x4A34 */
#include "effect/lib/funnel/fx_fnscreen_draw_ra.inc" /* @text 0x4DBC */
#include "effect/lib/funnel/fx_funnel_orbs40_ra.inc" /* @text 0x50D0 */
#include "effect/lib/funnel/fx_swarm40_draw_ra.inc" /* @text 0x53C8 */
#include "effect/lib/funnel/fx_orbit64_place_ra.inc" /* @text 0x58B8 */
#include "effect/lib/funnel/fx_orbit64_draw_ra.inc" /* @text 0x5C40 */
#include "effect/lib/funnel/fx_funnel_orbs_ra.inc" /* @text 0x5FF4 */
#include "effect/lib/funnel/fx_swarm128f_draw_ra.inc" /* @text 0x626C */
#include "effect/lib/ra/fx_ra_sparks_init.inc" /* @text 0x659C */
#include "effect/lib/ra/fx_ra_sparks_update.inc" /* @text 0x6794 */
#include "effect/lib/ra/fx_ra_sparks_place.inc" /* @text 0x692C */
#include "effect/lib/ra/fx_ra_sparks_draw.inc" /* @text 0x6AFC */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_2_z164.inc" /* @text 0x38 */
/* @text 0x1B4 _unresolved (size 0x488) */
#include "effect/lib/ra/ra_unresolved.inc"
#include "effect/lib/funnel/fx_fn_init2_ra.inc" /* @text 0x63C */
#include "effect/lib/funnel/fx_fnp_init_ra.inc" /* @text 0xC5C */
