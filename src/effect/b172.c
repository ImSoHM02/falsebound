/*
 * Effect module b172. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x1508 */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x16A4 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1938 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1B98 */
#include "effect/lib/funnel/fx_fn_init1.inc" /* @text 0x1F14 */
#include "effect/lib/funnel/fx_fn_update.inc" /* @text 0x2334 */
#include "effect/lib/funnel/fx_funnel_rings2.inc" /* @text 0x2C14 */
#include "effect/lib/funnel/fx_rings2_draw.inc" /* @text 0x2E40 */
#include "effect/lib/funnel/fx_funnel_mesh.inc" /* @text 0x325C */
#include "effect/lib/funnel/fx_fn_dead_b.inc"
#include "effect/lib/funnel/fx_fnband_draw.inc" /* @text 0x3428 */
#include "effect/lib/funnel/fx_funnel_line.inc" /* @text 0x39D4 */
#include "effect/lib/funnel/fx_fnline_draw.inc" /* @text 0x3C2C */
#include "effect/lib/funnel/fx_funnel_helix2.inc" /* @text 0x3F94 */
#include "effect/lib/funnel/fx_fnhelix_draw.inc" /* @text 0x41A4 */
#include "effect/lib/funnel/fx_funnel_lattice.inc" /* @text 0x4544 */
#include "effect/lib/funnel/fx_lattice5_draw.inc" /* @text 0x4764 */
#include "effect/lib/funnel/fx_fn_update2.inc" /* @text 0x4A90 */
#include "effect/lib/funnel/fx_fnmodel8_mtx.inc" /* @text 0x50D0 */
#include "effect/lib/funnel/fx_fnscreen_draw.inc" /* @text 0x53F8 */
#include "effect/lib/funnel/fx_funnel_orbs40.inc" /* @text 0x5760 */
#include "effect/lib/funnel/fx_swarm40_draw.inc" /* @text 0x5A1C */
#include "effect/lib/funnel/fx_orbit64_place.inc" /* @text 0x5F30 */
#include "effect/lib/funnel/fx_orbit64_draw.inc" /* @text 0x62C0 */
#include "effect/lib/funnel/fx_funnel_orbs.inc" /* @text 0x667C */
#include "effect/lib/funnel/fx_swarm128f_draw.inc" /* @text 0x68E0 */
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
/* @text 0x30 _unresolved (size 0x410) */

struct FxFnInit2Work;
static s32 fx_fn_init2(void* unused0, s32 unused1, struct FxFnInit2Work* w);
static s32 fx_fn_init2b(void* unused0, s32 unused1, struct FxFnInit2Work* w);

#include "effect/lib/funnel/fn_unresolved.inc"
#include "effect/lib/funnel/fx_fn_init2.inc" /* @text 0x440 */
#include "effect/lib/funnel/fx_fn_init2b.inc" /* @text 0xCF4 */
