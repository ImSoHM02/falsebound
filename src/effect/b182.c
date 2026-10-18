/*
 * Effect module b182. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/funnel/fx_fn_init1.inc" /* the library's default start state: not called (its literals start the pool) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x196C */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x1B08 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1D9C */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1FFC */
#include "effect/lib/funnel/fx_fn_update.inc" /* @text 0x2378 */
#include "effect/lib/funnel/fx_funnel_rings2.inc" /* @text 0x2C58 */
#include "effect/lib/funnel/fx_rings2_draw.inc" /* @text 0x2E84 */
#include "effect/lib/funnel/fx_funnel_mesh.inc" /* @text 0x32A0 */
#include "effect/lib/funnel/fx_fn_dead_b.inc"
#include "effect/lib/funnel/fx_fnband_draw.inc" /* @text 0x346C */
#include "effect/lib/funnel/fx_funnel_line.inc" /* @text 0x3A18 */
#include "effect/lib/funnel/fx_fnline_draw.inc" /* @text 0x3C70 */
#include "effect/lib/funnel/fx_funnel_helix2.inc" /* @text 0x3FD8 */
#include "effect/lib/funnel/fx_fnhelix_draw.inc" /* @text 0x41E8 */
#include "effect/lib/funnel/fx_funnel_lattice.inc" /* @text 0x4588 */
#include "effect/lib/funnel/fx_lattice5_draw.inc" /* @text 0x47A8 */
#include "effect/lib/funnel/fx_fn_update2.inc" /* @text 0x4AD4 */
#include "effect/lib/funnel/fx_fnmodel8_mtx.inc" /* @text 0x5114 */
#include "effect/lib/funnel/fx_fnscreen_draw.inc" /* @text 0x543C */
#include "effect/lib/funnel/fx_funnel_orbs40.inc" /* @text 0x57A4 */
#include "effect/lib/funnel/fx_swarm40_draw.inc" /* @text 0x5A60 */
#include "effect/lib/funnel/fx_orbit64_place.inc" /* @text 0x5F74 */
#include "effect/lib/funnel/fx_orbit64_draw.inc" /* @text 0x6304 */
#include "effect/lib/funnel/fx_funnel_orbs.inc" /* @text 0x66C0 */
#include "effect/lib/funnel/fx_swarm128f_draw.inc" /* @text 0x6924 */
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

#define FNU_SND 0x23
#define FNU_T1 0x1E
#define FNU_T2 0x28
#define FNU_T3 0x36
#define FNU_T4 0x3F
#define FNU_T5 0x82
#define FNU_T6 0x8C
#define FNU_T7 0x96
#define FNU_T8 0xA0
#define FNU_T9 0xAA
#define FNU_END 0xB4
#define FNU_INIT1 fx_fn_init1_p6
#define FNU_INIT2 fx_fn_init2e
#define FNU_INIT2B fx_fn_init2d_p2

struct FxFnInit1Work;
struct FxFnInit2Work;
static s32 fx_fn_init1_p6(FxWaveCtl* ctl, s32 unused1, struct FxFnInit1Work* w);
static s32 fx_fn_init2e(void* unused0, s32 unused1, struct FxFnInit2Work* w);
static s32 fx_fn_init2d_p2(void* unused0, s32 unused1, struct FxFnInit2Work* w);

#include "effect/lib/funnel/fn_unresolved.inc"
#include "effect/lib/funnel/fx_fn_init2e.inc" /* @text 0x440 */
#include "effect/lib/funnel/fx_fn_init2d_p2.inc" /* @text 0xD1C */
#include "effect/lib/funnel/fx_fn_init1_p6.inc" /* @text 0x1550 */
