/*
 * Effect module z154. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"
#include "effect/lib/funnel/fx_fnp_dead_a.inc"

#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x1310 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x15A4 */
#include "effect/lib/funnel/fx_fnp_update.inc" /* @text 0x1804 */
#include "effect/lib/ring/fx_rings2_place.inc" /* @text 0x2278 */
#include "effect/lib/funnel/fx_rings2_draw_r1.inc" /* @text 0x24A4 */
#include "effect/lib/funnel/fx_grid9_place.inc" /* @text 0x2904 */
#include "effect/lib/funnel/fx_fnband_draw_n2.inc" /* @text 0x2AD0 */
#include "effect/lib/prim/fx_line9_place.inc" /* @text 0x3060 */
#include "effect/lib/funnel/fx_fnline_draw_n2.inc" /* @text 0x32B8 */
#include "effect/lib/ring/fx_shells2_place_r2.inc" /* @text 0x3604 */
#include "effect/lib/funnel/fx_fnp_dead_b.inc"
/* The orb library's start state at its pool place: not called (stripped), its literals stay; the called copy follows
 * _unresolved. */
#define fx_dual128_init fx_dual128_init_lib
#include "effect/lib/init/fx_dual128_init.inc"
#undef fx_dual128_init
#include "effect/lib/funnel/fx_fnhelix_draw_r1.inc" /* @text 0x3834 */
#include "effect/lib/ring/fx_lattice5_place.inc" /* @text 0x3BD4 */
#include "effect/lib/ring/fx_bands5_draw.inc" /* @text 0x3DF4 */
#include "effect/lib/orb64/fx_orbs64_update_p1.inc" /* @text 0x4120 */
#include "effect/lib/orb64/fx_orbs64_place_a_r1.inc" /* @text 0x4478 */
#include "effect/lib/funnel/fx_swarm40_draw_r2.inc" /* @text 0x4724 */
#include "effect/lib/orb64/fx_orbs64_place_b_r1.inc" /* @text 0x4C38 */
#include "effect/lib/funnel/fx_swarm128f_draw_t1.inc" /* @text 0x4E98 */
#include "effect/lib/orb64/fx_trail_place_p1.inc" /* @text 0x52C4 */
#include "effect/lib/orb64/fx_trail_draw_p1.inc" /* @text 0x56D8 */
#include "effect/lib/billboard/fx_ribbon_quads_n1.inc" /* @text 0x59C8 */
#include "effect/lib/funnel/fx_fnp_dead_c.inc"
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x5C58 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x5E88 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x6030 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x63C8 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x6544 */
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
#include "effect/lib/init/fx_collect_targets_n2_r1.inc" /* @text 0x30 */

#define FNP_MEAN
#define FNP_INIT fx_fnp_init_p2
#define FNP_COLLECT fx_collect_targets_n2_r1
#define FNP_COLLECT_CMD
#define FNP_F_ORB 0x46
#define FNP_F_DUAL 0x2D
#define FNP_F_S2 0x3D
#define FNP_F_S4 0x3F
#define FNP_F_MOVE 0x4B
#define FNP_F_FD 0x82
#define FNP_F_FE 0x8C
#define FNP_F_FF 0x9B
#define FNP_F_ORBSTOP 0xA5
#define FNP_F_RUN 0xAF
/* @text 0x16C _unresolved (size 0x498) */
static s32 fx_dual128_init(FxWaveCtl* ctl, s32 unused, FxDual128Work* w);
#include "effect/lib/funnel/fnp_unresolved.inc"
#include "effect/lib/init/fx_dual128_init.inc" /* @text 0x604 */

#include "effect/lib/funnel/fx_fnp_init_p2.inc" /* @text 0x97C */
#include "effect/lib/orb64/fx_orbs64_init_p1.inc" /* @text 0xDDC */
