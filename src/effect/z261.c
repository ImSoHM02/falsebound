/* Effect module z261 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxsupport_aura.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/support_aura/fx_sup_init.inc" /* @text 0x838 */
#include "effect/lib/support_aura/fx_sup_update.inc" /* @text 0xFCC */
#include "effect/lib/support_aura/fx_sup_disc_place.inc" /* @text 0x1640 */
#include "effect/lib/support_aura/fx_sup_disc_draw.inc" /* @text 0x17C0 */
#include "effect/lib/support_aura/fx_sup_rings_place.inc" /* @text 0x1AE4 */
#include "effect/lib/support_aura/fx_sup_rings_draw.inc" /* @text 0x1CAC */
#include "effect/lib/support_aura/fx_sup_dome_place.inc" /* @text 0x1F64 */
#include "effect/lib/support_aura/fx_sup_dome_draw.inc" /* @text 0x20F4 */
#include "effect/lib/support_aura/fx_sup_motes_place.inc" /* @text 0x25E4 */
#include "effect/lib/support_aura/fx_sup_motes_draw.inc" /* @text 0x28A4 */
/* The cloud library's start state and a mote placer: not called (stripped), their literals stay. */
#define fx_dual256_init_p1 fx_dual256_init_lib
#include "effect/lib/twin_clouds/fx_dual256_init_p1.inc"
#undef fx_dual256_init_p1
#include "effect/lib/ring/fx_motes128d_place.inc"
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_r3.inc" /* @text 0x30 */

/* @text 0x160 _unresolved */

/* The cloud start is defined after _unresolved. */
static s32 fx_dual256_init_z261(FxOrb64Ctl* ctl, s32 cmd, FxDual256Work* w);

#define SUP_WORK FxSupWork
#define SUP_INIT fx_sup_init
#define SUP_UPDATE fx_sup_update
#define SUP_CLOUD_INIT fx_dual256_init_z261
#define SUP_CLOSE 0xFFFE
#define SUP_T_END 0x96
#include "effect/lib/support_aura/sup_unresolved.inc"

#include "effect/lib/twin_clouds/fx_dual256_init_z261.inc" /* @text 0x4C0 */
