/*
 * Effect module b162. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/funnel/fx_fn_init1.inc" /* the library's default start state: not called (its literals start the pool) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x1968 */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x1B04 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1D98 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1FF8 */
#include "effect/lib/funnel/fx_fn_update.inc" /* @text 0x2374 */
#include "effect/lib/funnel/fx_funnel_rings2.inc" /* @text 0x2C54 */
#include "effect/lib/funnel/fx_rings2_draw.inc" /* @text 0x2E80 */
#include "effect/lib/funnel/fx_funnel_mesh.inc" /* @text 0x329C */
#include "effect/lib/funnel/fx_fn_dead_b.inc"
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

#define FNU_SND 0xE
#define FNU_T1 0x46
#define FNU_T2 0x50
#define FNU_T3 0x64
#define FNU_T4 0x69
#define FNU_T5 0xAA
#define FNU_T6 0xB4
#define FNU_T7 0xBE
#define FNU_T8 0xC8
#define FNU_T9 0xDC
#define FNU_END 0xF0
#define FNU_INIT1 fx_fn_init1_p3
#define FNU_INIT2 fx_fn_init2_p3
#define FNU_INIT2B fx_fn_init2c

struct FxFnInit1Work;
struct FxFnInit2Work;
static s32 fx_fn_init1_p3(FxWaveCtl* ctl, s32 unused1, struct FxFnInit1Work* w);
static s32 fx_fn_init2_p3(void* unused0, s32 unused1, struct FxFnInit2Work* w);
static s32 fx_fn_init2c(void* unused0, s32 unused1, struct FxFnInit2Work* w);

#include "effect/lib/funnel/fn_unresolved.inc"
#include "effect/lib/funnel/fx_fn_init2_p3.inc" /* @text 0x440 */
#include "effect/lib/funnel/fx_fn_init2c.inc" /* @text 0xD20 */
#include "effect/lib/funnel/fx_fn_init1_p3.inc" /* @text 0x1544 */
