/*
 * Effect module z088. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxfnp88.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x17C _unresolved (size 0x554) */
#include "effect/lib/funnel/fx_fn_init2_z088.inc" /* @text 0x6D0 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x1324 */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x14C0 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1754 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x19B4 */
#include "effect/lib/funnel/fx_fnp_init_z088.inc" /* @text 0x1D30 */
/* @text 0x21A8 fn_24_21A8 (size 0xB0C) */
#include "effect/lib/funnel/fx_funnel_rings2_r3.inc" /* @text 0x2CB4 */
#include "effect/lib/funnel/fx_fnfl_rings_draw_n1.inc" /* @text 0x2EE0 */
#include "effect/lib/funnel/fx_funnel_mesh_r2.inc" /* @text 0x3370 */
#include "effect/lib/funnel/fx_fnband_draw_n4.inc" /* @text 0x353C */
#include "effect/lib/funnel/fx_funnel_line_r3.inc" /* @text 0x3ACC */
#include "effect/lib/funnel/fx_fnline_draw_n5.inc" /* @text 0x3D24 */
#include "effect/lib/ring/fx_shells2_place_r3.inc" /* @text 0x4070 */
#include "effect/lib/funnel/fx_fnhelix_draw_n3.inc" /* @text 0x42A0 */
#include "effect/lib/funnel/fx_funnel_lattice_r4.inc" /* @text 0x466C */
#include "effect/lib/funnel/fx_lattice5_draw_r4.inc" /* @text 0x488C */
#include "effect/lib/funnel/fx_fn_update2_r1.inc" /* @text 0x4BB8 */
#include "effect/lib/orb/fx_model8_mtx_r1.inc" /* @text 0x52C4 */
#include "effect/lib/funnel/fx_fnscreen_draw_r1.inc" /* @text 0x55EC */
#include "effect/lib/funnel/fx_funnel_orbs40_r1.inc" /* @text 0x5954 */
#include "effect/lib/funnel/fx_swarm40_draw_r1.inc" /* @text 0x5C10 */
#include "effect/lib/funnel/fx_orbit64_place_r1.inc" /* @text 0x6124 */
#include "effect/lib/funnel/fx_orbit64_draw_r1.inc" /* @text 0x64B4 */
#include "effect/lib/funnel/fx_funnel_orbs_r1.inc" /* @text 0x6870 */
#include "effect/lib/funnel/fx_swarm128f_draw_r1.inc" /* @text 0x6AD4 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_z088.inc" /* @text 0x30 */
