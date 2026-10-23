/*
 * Effect module z150. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/z30/fx_z30_init_a.inc" /* @text 0x914 */
#include "effect/lib/z30/fx_z30_update_a.inc" /* @text 0xE74 */
#include "effect/lib/z30/fx_band2d_place.inc" /* @text 0x140C */
#include "effect/lib/z30/fx_band2f_draw.inc" /* @text 0x166C */
#include "effect/lib/z30/fx_rings3_place.inc" /* @text 0x1AA4 */
#include "effect/lib/z30/fx_rings3_draw.inc" /* @text 0x1F18 */
#include "effect/lib/z30/fx_band2e_place.inc" /* @text 0x2644 */
#include "effect/lib/z30/fx_band3_draw.inc" /* @text 0x2848 */
#include "effect/lib/z30/fx_orbs16_place.inc" /* @text 0x2C50 */
#include "effect/lib/funnel/fx_swarm128f_draw_r2.inc" /* @text 0x2E94 */
#include "effect/lib/z30/fx_z30_init_b.inc" /* @text 0x32C0 */
#include "effect/lib/z30/fx_z30_update_b.inc" /* @text 0x3944 */
#include "effect/lib/z30/fx_orbs48_place.inc" /* @text 0x3FCC */
#include "effect/lib/funnel/fx_swarm40_draw_r4.inc" /* @text 0x4328 */
#include "effect/lib/z30/fx_orbs64_place_c.inc" /* @text 0x483C */
#include "effect/lib/funnel/fx_swarm40_draw_r3.inc" /* @text 0x4AFC */
#include "effect/lib/z30/fx_orbs64_place_d.inc" /* @text 0x5010 */
#include "effect/lib/funnel/fx_swarm128f_draw_r3.inc" /* @text 0x5284 */
#include "effect/lib/funnel/fx_fnp_dead_c.inc"
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x56B0 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x58E0 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x5A88 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x5E20 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x5F9C */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_n2_r3.inc" /* @text 0x40 */

/* @text 0x17C _unresolved (size 0x420) */
#define Z30_NOMEAN
#define Z30_COLLECT fx_collect_targets_n2_r3
#define Z30_F_ORBS 0x1E
#define Z30_F_UA 0x1E
#define Z30_F_UB 0x70
#define Z30_F_DUAL 0x50
#define Z30_F_A4 0x5F
#define Z30_F_B 0x87
#define Z30_F_END 0x96
#include "effect/lib/z30/z30_unresolved.inc"
#include "effect/lib/init/fx_dual128_init.inc" /* @text 0x59C */
