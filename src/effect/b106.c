/*
 * Effect module b106. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/funnel/fx_fn_init2_work.inc"
#include "effect/lib/orb/fx_vortex_init_dead.inc"
#include "effect/lib/orb/fx_vortex_update.inc" /* @text 0x1CDC */
#include "effect/lib/orb/fx_band32_place.inc" /* @text 0x2748 */
#include "effect/lib/orb/fx_band32_draw.inc" /* @text 0x2AF8 */
#include "effect/lib/orb/fx_orbrings16_place.inc" /* @text 0x3174 */
#include "effect/lib/orb/fx_orbrings16_draw.inc" /* @text 0x3440 */
#include "effect/lib/ring/fx_cyls16_place.inc" /* @text 0x37D0 */
#include "effect/lib/ring/fx_cyls16_draw.inc" /* @text 0x3A70 */
#include "effect/lib/ring/fx_pairs160_place.inc" /* @text 0x3D20 */
#include "effect/lib/ring/fx_pairs160_draw.inc" /* @text 0x3ED0 */
#include "effect/lib/orb/fx_orbrings10_place.inc" /* @text 0x4408 */
#include "effect/lib/orb/fx_orbs100_draw.inc" /* @text 0x46F0 */
#include "effect/lib/funnel/fx_fn_init2_dead.inc"
/* The funnel part that the start sets up (+0x870) but nothing updates or draws: its bodies are not called (the
 * linker strips them); their literals stay in the pool. */
#include "effect/lib/funnel/fx_fn_update2.inc"
#include "effect/lib/funnel/fx_fnmodel8_mtx.inc"
#include "effect/lib/funnel/fx_fnscreen_draw.inc"
#include "effect/lib/funnel/fx_funnel_orbs40.inc"
#include "effect/lib/funnel/fx_swarm40_draw.inc"
#include "effect/lib/funnel/fx_orbit64_place.inc"
#include "effect/lib/funnel/fx_orbit64_draw.inc"
#include "effect/lib/funnel/fx_funnel_orbs.inc"
#include "effect/lib/funnel/fx_swarm128f_draw.inc"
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
/* @text 0x30 _unresolved (size 0x398) */
#define VXU_INIT fx_vortex_init_p1
#define VXU_T1 0x23
#define VXU_T2 0x3C
#define VXU_T3 0x12C
/* The module's own inits are defined after _unresolved (their new literals end the pool). */
static s32 fx_fn_init2(void* unused0, s32 unused1, FxFnInit2Work* w);
static s32 fx_fn_init2b(void* unused0, s32 unused1, FxFnInit2Work* w);
static s32 fx_vortex_init_p1(FxWaveCtl* ctl, s32 unused, FxVortexWork* w);
#include "effect/lib/orb/vortex_unresolved.inc"
#include "effect/lib/funnel/fx_fn_init2.inc" /* @text 0x3C8 */
#include "effect/lib/funnel/fx_fn_init2b.inc" /* @text 0xC7C */
#include "effect/lib/orb/fx_vortex_init_p1.inc" /* @text 0x1490 */
