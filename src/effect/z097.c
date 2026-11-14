/* Effect module z097: see effect/effect.h and docs/effect-lib.md. Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/path/fx_path_init.inc" /* @text 0x830 */
#include "effect/lib/path/fx_path_update.inc" /* @text 0xE28 */
#include "effect/lib/ring/fx_motes128f_place_n1.inc" /* @text 0x1474 */
#include "effect/lib/path/fx_path_draw_a.inc" /* @text 0x17A8 */
#include "effect/lib/path/fx_path_place_bc.inc" /* @text 0x1B64 */
#include "effect/lib/path/fx_path_draw_bc.inc" /* @text 0x2000 */
/* The orb library's start state: not called (stripped), its literals stay. */
#define fx_dual128_init_p1 fx_dual128_init_lib
#include "effect/lib/init/fx_dual128_init_p1.inc"
#undef fx_dual128_init_p1
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x2570 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x27A0 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2948 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x2CE0 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x2E5C */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_r1.inc" /* @text 0x30 */
/* @text 0x160 _unresolved */

/* The orb start is defined after _unresolved (declared here, after the .init pragma). */
static s32 fx_dual128_init_p1(FxWaveCtl* ctl, s32 unused, FxDual128Work* w);

#define PTH_COLLECT fx_collect_targets_r1
#define PTH_INIT fx_path_init
#define PTH_UPDATE fx_path_update
#define PTH_T_PATH 0x4B
#define PTH_T_ORBEND 0x37
#define PTH_T_MOVE 0x50
#include "effect/lib/path/path_unresolved.inc"

#include "effect/lib/init/fx_dual128_init_p1.inc" /* @text 0x4B0 */
