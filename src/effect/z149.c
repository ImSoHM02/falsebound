/*
 * Effect module z149. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/path/fx_path_init_p1.inc" /* @text 0x830 */
#include "effect/lib/path/fx_path_update.inc" /* @text 0xE40 */
#include "effect/lib/ring/fx_motes128f_place_n1.inc" /* @text 0x148C */
#include "effect/lib/path/fx_path_draw_a.inc" /* @text 0x17C0 */
#include "effect/lib/path/fx_path_place_bc.inc" /* @text 0x1B7C */
#include "effect/lib/path/fx_path_draw_bc.inc" /* @text 0x2018 */
/* The orb library's start state: not called (stripped), its literals stay. */
#define fx_dual128_init_p1 fx_dual128_init_lib
#include "effect/lib/init/fx_dual128_init_p1.inc"
#undef fx_dual128_init_p1
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x2588 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x27B8 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2960 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x2CF8 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x2E74 */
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
#include "effect/lib/init/fx_collect_targets_r2.inc" /* @text 0x30 */
/* @text 0x160 _unresolved */

/* The orb start is defined after _unresolved (declared here, after the .init pragma). */
static s32 fx_dual128_init_p1(FxWaveCtl* ctl, s32 unused, FxDual128Work* w);

#define PTH_COLLECT fx_collect_targets_r2
#define PTH_INIT fx_path_init_p1
#define PTH_UPDATE fx_path_update
#define PTH_T_PATH 0x43
#define PTH_T_ORBEND 0x28
#define PTH_T_MOVE 0x32
#include "effect/lib/path/path_unresolved.inc"

#include "effect/lib/init/fx_dual128_init_p1.inc" /* @text 0x4B0 */
