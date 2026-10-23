/*
 * Effect module z068. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"
#include "effect/lib/funnel/fx_fnp_dead_a.inc"


#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x12BC */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1550 */
#include "effect/lib/funnel/fx_fnp_update.inc" /* @text 0x17B0 */
#include "effect/lib/ring/fx_rings2_place.inc" /* @text 0x2224 */
#include "effect/lib/funnel/fx_rings2_draw_r1.inc" /* @text 0x2450 */
#include "effect/lib/funnel/fx_grid9_place.inc" /* @text 0x28B0 */
#include "effect/lib/funnel/fx_fnband_draw_n2.inc" /* @text 0x2A7C */
#include "effect/lib/prim/fx_line9_place.inc" /* @text 0x300C */
#include "effect/lib/funnel/fx_fnline_draw_n2.inc" /* @text 0x3264 */
#include "effect/lib/ring/fx_shells2_place_r2.inc" /* @text 0x35B0 */
#include "effect/lib/funnel/fx_fnp_dead_b.inc"
/* The orb library's start state at its pool place: not called (stripped), its literals stay; the called copy follows
 * _unresolved. */
#define fx_dual128_init fx_dual128_init_lib
#include "effect/lib/init/fx_dual128_init.inc"
#undef fx_dual128_init
#include "effect/lib/funnel/fx_fnhelix_draw_r1.inc" /* @text 0x37E0 */
#include "effect/lib/ring/fx_lattice5_place.inc" /* @text 0x3B80 */
#include "effect/lib/ring/fx_bands5_draw.inc" /* @text 0x3DA0 */
#include "effect/lib/orb64/fx_orbs64_update_p1.inc" /* @text 0x40CC */
#include "effect/lib/orb64/fx_orbs64_place_a_r1.inc" /* @text 0x4424 */
#include "effect/lib/funnel/fx_swarm40_draw_r2.inc" /* @text 0x46D0 */
#include "effect/lib/orb64/fx_orbs64_place_b_r1.inc" /* @text 0x4BE4 */
#include "effect/lib/funnel/fx_swarm128f_draw_t1.inc" /* @text 0x4E44 */
#include "effect/lib/orb64/fx_trail_place_p1.inc" /* @text 0x5270 */
#include "effect/lib/orb64/fx_trail_draw_p1.inc" /* @text 0x5684 */
#include "effect/lib/billboard/fx_ribbon_quads_n1.inc" /* @text 0x5974 */
#include "effect/lib/funnel/fx_fnp_dead_c.inc"
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x5C04 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x5E34 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x5FDC */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x6374 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x64F0 */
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
#include "effect/lib/init/fx_collect_targets_n_r1.inc" /* @text 0x30 */

#define FNP_INIT fx_fnp_init_p1
#define FNP_COLLECT fx_collect_targets_n_r1
#define FNP_F_ORB 0x38
#define FNP_F_DUAL 0x1E
#define FNP_F_S2 0x23
#define FNP_F_S4 0x32
#define FNP_F_MOVE 0x38
#define FNP_F_FD 0x55
#define FNP_F_FE 0x5F
#define FNP_F_FF 0x78
#define FNP_F_ORBSTOP 0x82
#define FNP_F_RUN 0x96
#define FNP_ORB_INIT fx_orbs64_init_p2
/* @text 0x15C _unresolved (size 0x454) */
static s32 fx_dual128_init(FxWaveCtl* ctl, s32 unused, FxDual128Work* w);
#include "effect/lib/funnel/fnp_unresolved.inc"
#include "effect/lib/init/fx_dual128_init.inc" /* @text 0x5B0 */

#include "effect/lib/funnel/fx_fnp_init_p1.inc" /* @text 0x928 */
#include "effect/lib/orb64/fx_orbs64_init_p2.inc" /* @text 0xD88 */
