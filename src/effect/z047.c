/*
 * Effect module z047. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x170 _unresolved */
#include "effect/lib/path3/fx_path3_init_p1.inc" /* @text 0x8B0 */
#include "effect/lib/path3/fx_path3_update.inc" /* @text 0xEA0 */
#include "effect/lib/path3/fx_path3_place_a.inc" /* @text 0x14EC */
#include "effect/lib/path3/fx_path3_draw_a.inc" /* @text 0x1820 */
#include "effect/lib/path3/fx_path3_place_bc.inc" /* @text 0x1CD4 */
#include "effect/lib/path3/fx_path3_draw_bc.inc" /* @text 0x2210 */
/* The library copy of the orb ring start at its pool place (nothing calls it; the linker strips it); the module's own
 * copy is defined after _unresolved. */
#define fx_dual128_init_p1 fx_dual128_init_p1_lib
#include "effect/lib/init/fx_dual128_init_p1.inc"
#undef fx_dual128_init_p1
#include "effect/lib/orb/fx_orbs_step_r1.inc" /* @text 0x2BB8 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x2DE8 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2F90 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x3328 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x34A4 */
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
#include "effect/lib/init/fx_collect_targets_2_r3.inc" /* @text 0x30 */

#define PTH_WORK FxPath3Work
#define PTH_ORBS fx_orbs_step_r1
#define PTH_SRC_MEAN
#define PTH_COLLECT fx_collect_targets_2_r3
#define PTH_INIT fx_path3_init_p1
#define PTH_DUAL fx_dual128_init_p1
#define PTH_UPDATE fx_path3_update
#define PTH_T_ORB 0
#define PTH_T_PATH 0x43
#define PTH_T_ORBEND 0x28
#define PTH_T_MOVE 0x5A
#define PTH_T_MOVE2 0x64
#define PTH_T_S1 0xB4
#define PTH_T_S2 0xC8
static s32 fx_dual128_init_p1(FxWaveCtl* ctl, s32 unused, FxDual128Work* w);
#include "effect/lib/path2/path2_unresolved.inc"
#include "effect/lib/init/fx_dual128_init_p1.inc" /* @text 0x530 */
