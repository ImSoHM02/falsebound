/*
 * Effect module z037. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved */
#include "effect/lib/path2/fx_path2_init_dead.inc"
#include "effect/lib/path2/fx_path2_update.inc" /* @text 0xE40 */
#include "effect/lib/path2/fx_path2_place_a.inc" /* @text 0x148C */
#include "effect/lib/path2/fx_path2_draw_a.inc" /* @text 0x17CC */
#include "effect/lib/path2/fx_path2_place_bc.inc" /* @text 0x1C80 */
#include "effect/lib/path2/fx_path2_draw_bc.inc" /* @text 0x21BC */
/* The library copy of the orb ring start (z071's values) at its pool place (nothing calls it; the linker strips it); the module's own
 * copy is defined after _unresolved. */
#define fx_dual128_init_p1 fx_dual128_init_p1_lib
#include "effect/lib/init/fx_dual128_init_p1.inc"
#undef fx_dual128_init_p1
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x2B64 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x2D94 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2F3C */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x32D4 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x3450 */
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
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

#define PTH_WORK FxPath2Work
#define PTH_ORBS fx_orbs_step
#define PTH_COLLECT fx_collect_targets
#define PTH_INIT fx_path2_init
#define PTH_DUAL fx_dual128_init_p8
#define PTH_UPDATE fx_path2_update
#define PTH_T_ORB 0
#define PTH_T_PATH 0x46
#define PTH_T_ORBEND 0x78
#define PTH_T_MOVE 0x50
#define PTH_T_MOVE2 0x5A
#define PTH_T_S1 0x82
#define PTH_T_S2 0xA0
static s32 fx_dual128_init_p8(FxWaveCtl* ctl, s32 unused, FxDual128Work* w);
static s32 fx_path2_init(FxOrb64Ctl* ctl, s32 cmd, FxPath2Work* w);
#include "effect/lib/path2/path2_unresolved.inc"
#include "effect/lib/init/fx_dual128_init_p8.inc" /* @text 0x4D0 */
#include "effect/lib/path2/fx_path2_init.inc" /* @text 0x848 */
