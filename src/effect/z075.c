/* Effect module z075 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* The two start bodies at their pool places: not called (stripped), their literals stay. The called copies follow
 * _unresolved in .init, which puts them in front of the library bodies as in the retail .text. */
#define fx_z30_init_a fx_z30_init_a_lib
#include "effect/lib/orb_rings/fx_z30_init_a.inc"
#undef fx_z30_init_a
#include "effect/lib/orb_rings/fx_z30_update_a.inc" /* @text 0x14E8 */
#include "effect/lib/orb_rings/fx_band2d_place.inc" /* @text 0x1A80 */
#include "effect/lib/orb_rings/fx_band2f_draw.inc" /* @text 0x1CE0 */
#include "effect/lib/orb_rings/fx_rings3_place.inc" /* @text 0x2118 */
#include "effect/lib/orb_rings/fx_rings3_draw.inc" /* @text 0x258C */
#include "effect/lib/orb_rings/fx_band2e_place.inc" /* @text 0x2CB8 */
#include "effect/lib/orb_rings/fx_band3_draw.inc" /* @text 0x2EBC */
#include "effect/lib/orb_rings/fx_orbs16_place.inc" /* @text 0x32C4 */
#include "effect/lib/funnel/fx_swarm128f_draw_r2.inc" /* @text 0x3508 */
#define fx_z30_init_b fx_z30_init_b_lib
#include "effect/lib/orb_rings/fx_z30_init_b.inc"
#undef fx_z30_init_b
#include "effect/lib/orb_rings/fx_z30_update_b.inc" /* @text 0x3934 */
#include "effect/lib/orb_rings/fx_orbs48_place.inc" /* @text 0x3FBC */
#include "effect/lib/funnel/fx_swarm40_draw_r4.inc" /* @text 0x4318 */
#include "effect/lib/orb_rings/fx_orbs64_place_c.inc" /* @text 0x482C */
#include "effect/lib/funnel/fx_swarm40_draw_r3.inc" /* @text 0x4AEC */
#include "effect/lib/orb_rings/fx_orbs64_place_d.inc" /* @text 0x5000 */
#include "effect/lib/funnel/fx_swarm128f_draw_r3.inc" /* @text 0x5274 */
#include "effect/lib/funnel/fx_fnp_dead_c.inc"
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x56A0 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x58D0 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x5A78 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x5E10 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x5F8C */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_n_r2.inc" /* @text 0x40 */

/* @text 0x16C _unresolved (size 0x420) */
#define Z30_NOMEAN
#define Z30_COLLECT fx_collect_targets_n_r2
#define Z30_F_ORBS 8
#define Z30_F_UA 8
#define Z30_F_UB 0x4D
#define Z30_F_DUAL 0x1E
#define Z30_F_A4 0x3E
#define Z30_F_B 0x78
#define Z30_F_END 0x96
static s32 fx_z30_init_a(FxWaveCtl* ctl, s32 cmd, struct FxZ30InitAWork* w);
static s32 fx_z30_init_b(FxWaveCtl* ctl, s32 cmd, struct FxZ30InitBWork* w);
#include "effect/lib/orb_rings/z30_unresolved.inc"
#include "effect/lib/init/fx_dual128_init.inc" /* @text 0x58C */
#include "effect/lib/orb_rings/fx_z30_init_a.inc" /* @text 0x904 */
#include "effect/lib/orb_rings/fx_z30_init_b.inc" /* @text 0xE64 */
