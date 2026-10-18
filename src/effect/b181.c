/*
 * Effect module b181. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/funnel/fx_fn_init1.inc" /* the library's default start state: not called (its literals start the pool) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x1964 */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x1B00 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1D94 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1FF4 */
#include "effect/lib/funnel/fx_fn_update.inc" /* @text 0x2370 */
#include "effect/lib/funnel/fx_funnel_rings2.inc" /* @text 0x2C50 */
#include "effect/lib/funnel/fx_rings2_draw.inc" /* @text 0x2E7C */
#include "effect/lib/funnel/fx_funnel_mesh.inc" /* @text 0x3298 */
#include "effect/lib/funnel/fx_fn_dead_b.inc"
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
#define FNU_INIT1 fx_fn_init1_p5
#define FNU_INIT2 fx_fn_init2e_p1
#define FNU_INIT2B fx_fn_init2d_p1

struct FxFnInit1Work;
struct FxFnInit2Work;
static s32 fx_fn_init1_p5(FxWaveCtl* ctl, s32 unused1, struct FxFnInit1Work* w);
static s32 fx_fn_init2e_p1(void* unused0, s32 unused1, struct FxFnInit2Work* w);
static s32 fx_fn_init2d_p1(void* unused0, s32 unused1, struct FxFnInit2Work* w);

#include "effect/lib/funnel/fn_unresolved.inc"
#include "effect/lib/funnel/fx_fn_init2e_p1.inc" /* @text 0x440 */
#include "effect/lib/funnel/fx_fn_init2d_p1.inc" /* @text 0xD1C */
#include "effect/lib/funnel/fx_fn_init1_p5.inc" /* @text 0x1548 */
