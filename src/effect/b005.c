/* Effect module b005 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xDDC */
#include "effect/lib/spray/fx_spray_dead_a.inc"
#include "effect/lib/spray/fx_spray_a_update.inc" /* @text 0x103C */
#include "effect/lib/ring/fx_motes128_place.inc" /* @text 0x14E0 */
#include "effect/lib/spray/fx_spray_a_draw.inc" /* @text 0x184C */
#include "effect/lib/ring/fx_motes48_place.inc" /* @text 0x1DC4 */
#include "effect/lib/spray/fx_spray_a_draw48.inc" /* @text 0x2040 */
#include "effect/lib/spray/fx_spray_dead_b.inc"
#include "effect/lib/spray/fx_spray_b_update.inc" /* @text 0x254C */
#include "effect/lib/spray/fx_spray_b_place10.inc" /* @text 0x29E4 */
#include "effect/lib/spray/fx_spray_b_draw10.inc" /* @text 0x2DCC */
#include "effect/lib/ring/fx_rings6_place.inc" /* @text 0x3330 */
#include "effect/lib/spray/fx_spray_b_draw6.inc" /* @text 0x3588 */
#include "effect/lib/particle_swarm/fx_swarm96_place.inc" /* @text 0x3A88 */
#include "effect/lib/ring/fx_strips96_draw.inc" /* @text 0x3C70 */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
#define SPR_INIT_A fx_spray_a_init_p1
#define SPR_INIT_B fx_spray_b_init_p1
#define SPR_UPD_B fx_spray_b_update
#define SPR_ATT_A 0x43
#define SPR_T_A 0xF
#define SPR_T_B 0x3C
#define SPR_T_S0 0x22
#define SPR_T_S1 0x27
#define SPR_T_S2 0x6E
#define SPR_T_S3 0x76
#define SPR_T_BEND 0x7D
#define SPR_T_END 0xC8
#include "effect/lib/spray/spray_unresolved.inc"
#include "effect/lib/spray/fx_spray_b_init_p1.inc" /* @text 0x3EC */
#include "effect/lib/spray/fx_spray_a_init_p1.inc" /* @text 0x810 */
