/*
 * Effect module z182. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxra.h>

/* z182's constants of the Ra bodies (z164's are the defaults) */
#define RA_O40_KR 300.0f
#define RA_O40_KW 60.0f
#define RA_O40_KH1 100.0f
#define RA_O40_KH0 60.0f
#define RA_OB_KR0 80.0f
#define RA_OB_KR1 300.0f
#define RA_OB_KH0 4.0f
#define RA_OB_H(x) (8.0f + 4.0f * (x))
#define RA_OP_K 1280.0f
#define RA_OD_W0 8.0f
#define RA_OD_W1 2.4f
#define RA_FA_F104 30.0f
#define RA_FA_F108 60.0f
#define RA_FA_F10C 30.0f
#define RA_FA_F110 60.0f
#define RA_FA_F184 400.0f
#define RA_FA_F188 20.0f
#define RA_FA_F18C 20.0f
#define RA_FA_SAME_HELIX
#define RA_FI_K78 256.0f
#define RA_FI_R0 500.0f
#define RA_FI_RD 200.0f

#include "effect/lib/pool_prefix.inc"
#include "effect/lib/funnel/fx_fnp_dead_a.inc"

#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x10A0 */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x123C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x14D0 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1730 */
#include "effect/lib/funnel/fx_fnp_update_z164.inc" /* @text 0x1AAC */
#include "effect/lib/ring/fx_rings2_place.inc" /* @text 0x2520 */
#include "effect/lib/funnel/fx_rings2_draw_z164.inc" /* @text 0x274C */
#include "effect/lib/funnel/fx_grid9_place.inc" /* @text 0x2B68 */
#include "effect/lib/funnel/fx_fnband_draw_r1.inc" /* @text 0x2D34 */
#include "effect/lib/prim/fx_line9_place.inc" /* @text 0x32E0 */
#include "effect/lib/funnel/fx_fnline_draw_n3.inc" /* @text 0x3538 */
#include "effect/lib/funnel/fx_funnel_helix2_r1.inc" /* @text 0x38BC */
#include "effect/lib/funnel/fx_fnhelix_draw_r1.inc" /* @text 0x3ACC */
#include "effect/lib/ring/fx_lattice5_place.inc" /* @text 0x3E6C */
#include "effect/lib/ring/fx_bands5_draw.inc" /* @text 0x408C */
/* The second part's library start, uncalled (stripped) in front of its update: its literals 256, 1.3, 0.7 sit here in
 * the pool. Its ring radii are z164's (64 + 20 * ring, both already in the pool): z182's own 500 and 200 come only
 * with the module's start (fx_fn_init2_ra, compiled into .init after _unresolved). */
#undef RA_FI_R0
#undef RA_FI_RD
#define RA_FI_R0 64.0f
#define RA_FI_RD 20.0f
#define fx_fn_init2_ra fx_fn_init2_ra_lib
#include "effect/lib/funnel/fx_fn_init2_ra.inc"
#undef fx_fn_init2_ra
#undef RA_FI_R0
#undef RA_FI_RD
#define RA_FI_R0 500.0f
#define RA_FI_RD 200.0f
#include "effect/lib/funnel/fx_fn_update2_ra.inc" /* @text 0x43B8 */
#include "effect/lib/funnel/fx_fnmodel8_mtx_ra.inc" /* @text 0x49E8 */
#include "effect/lib/funnel/fx_fnscreen_draw_ra.inc" /* @text 0x4D70 */
#include "effect/lib/funnel/fx_funnel_orbs40_ra.inc" /* @text 0x5084 */
#include "effect/lib/funnel/fx_swarm40_draw_ra.inc" /* @text 0x5368 */
#include "effect/lib/funnel/fx_orbit64_place_ra.inc" /* @text 0x5858 */
#include "effect/lib/funnel/fx_orbit64_draw_ra.inc" /* @text 0x5BE0 */
#include "effect/lib/funnel/fx_funnel_orbs_ra.inc" /* @text 0x5F94 */
#include "effect/lib/funnel/fx_swarm128f_draw_ra.inc" /* @text 0x6210 */
#include "effect/lib/ra/fx_ra_sparks_init.inc" /* @text 0x6540 */
#include "effect/lib/ra/fx_ra_sparks_update.inc" /* @text 0x6738 */
#include "effect/lib/ra/fx_ra_sparks_place.inc" /* @text 0x68D0 */
#include "effect/lib/ra/fx_ra_sparks_draw.inc" /* @text 0x6AA0 */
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
