/*
 * Effect module z273. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxheal.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/sup/fx_heal_init.inc" /* @text 0x838 */
#include "effect/lib/sup/fx_heal_update.inc" /* @text 0xE90 */
#include "effect/lib/sup/fx_heal_disc_place.inc" /* @text 0x1468 */
#include "effect/lib/sup/fx_heal_disc_draw.inc" /* @text 0x15E8 */
#include "effect/lib/sup/fx_heal_wall_place.inc" /* @text 0x18FC */
#include "effect/lib/sup/fx_heal_wall_draw.inc" /* @text 0x1A4C */
#include "effect/lib/sup/fx_heal_motes_place.inc" /* @text 0x1F28 */
#include "effect/lib/sup/fx_heal_motes_draw.inc" /* @text 0x21B8 */
#include "effect/lib/sup/fx_heal_streaks_place.inc" /* @text 0x25AC */
#include "effect/lib/sup/fx_heal_streaks_draw.inc" /* @text 0x2784 */
/* The cloud library's start state and a mote placer: not called (stripped), their literals stay. */
#define fx_dual256_init_p1 fx_dual256_init_lib
#include "effect/lib/dual256/fx_dual256_init_p1.inc"
#undef fx_dual256_init_p1
#include "effect/lib/ring/fx_motes128d_place.inc"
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
#include "effect/lib/init/fx_collect_targets_r3.inc" /* @text 0x30 */

/* @text 0x160 _unresolved */

/* The cloud start is defined after _unresolved. */
static s32 fx_dual256_init_z261(FxOrb64Ctl* ctl, s32 cmd, FxDual256Work* w);

#define SUP_WORK FxHealWork
#define SUP_INIT fx_heal_init
#define SUP_UPDATE fx_heal_update
#define SUP_CLOUD_INIT fx_dual256_init_z261
#define SUP_CLOSE 0xFFFF
#define SUP_T_END 0xA0
#include "effect/lib/sup/sup_unresolved.inc"

#include "effect/lib/dual256/fx_dual256_init_z261.inc" /* @text 0x4C0 */
