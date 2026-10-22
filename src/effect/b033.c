/*
 * Effect module b033. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* The grid library's start state: not called, the linker strips it; its literals stay at this place in the pool. */
#define fx_grid_init_p6 fx_grid_init_lib
#include "effect/lib/init/fx_grid_init_p6.inc"
#undef fx_grid_init_p6
#include "effect/lib/grid/fx_grid_step.inc" /* @text 0xCB8 */
#include "effect/lib/ring/fx_motes64_place.inc" /* @text 0x1238 */
#include "effect/lib/sprite/fx_sprites64_draw.inc" /* @text 0x15C8 */
#include "effect/lib/grid/fx_grid24_place.inc" /* @text 0x196C */
#include "effect/lib/grid/fx_grid24_draw.inc" /* @text 0x1E00 */
/* The orb library's start state: not called (stripped), its literals stay. */
#define fx_dual128_init_p3 fx_dual128_init_lib
#include "effect/lib/init/fx_dual128_init_p3.inc"
#undef fx_dual128_init_p3
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x22B8 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x24E8 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2690 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x2A28 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x2BA4 */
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
/* @text 0x30 _unresolved (size 0x33C) */

/* The module's own inits are defined after _unresolved (declared here, after the .init pragma). */
static s32 fx_grid_init_p1(FxWaveCtl* ctl, s32 unused, FxGridInitWork* w);
static s32 fx_dual128_init_p3(FxWaveCtl* ctl, s32 unused, FxDual128Work* w);

#define GRU_GRID_INIT fx_grid_init_p1
#define GRU_ORB_INIT fx_dual128_init_p3
#define GRU_TEX 0x45
#define GRU_O_START 0
#define GRU_G_START 0x48
#define GRU_O_END 0x28
#define GRU_G_END 0x6E
#define GRU_END 0xC1
#include "effect/lib/grid/gr_unresolved.inc"

#include "effect/lib/init/fx_grid_init_p1.inc" /* @text 0x36C */
#include "effect/lib/init/fx_dual128_init_p3.inc" /* @text 0x938 */
