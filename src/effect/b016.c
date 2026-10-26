/*
 * Effect module b016. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xDFC */
#include "effect/lib/spray/fx_spray_dead_a.inc"
#include "effect/lib/spray/fx_spray_a_update.inc" /* @text 0x105C */
#include "effect/lib/ring/fx_motes128_place.inc" /* @text 0x1500 */
#include "effect/lib/spray/fx_spray_a_draw.inc" /* @text 0x186C */
#include "effect/lib/ring/fx_motes48_place.inc" /* @text 0x1DE4 */
#include "effect/lib/spray/fx_spray_a_draw48.inc" /* @text 0x2060 */
#include "effect/lib/spray/fx_spray_dead_b.inc"
#include "effect/lib/spray/fx_spray_b_update.inc" /* @text 0x256C */
#include "effect/lib/spray/fx_spray_b_place10.inc" /* @text 0x2A04 */
#include "effect/lib/spray/fx_spray_b_draw10.inc" /* @text 0x2DEC */
#include "effect/lib/ring/fx_rings6_place.inc" /* @text 0x3350 */
#include "effect/lib/spray/fx_spray_b_draw6.inc" /* @text 0x35A8 */
#include "effect/lib/part/fx_swarm96_place.inc" /* @text 0x3AA8 */
#include "effect/lib/ring/fx_strips96_draw.inc" /* @text 0x3C90 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light34.inc" /* @text 0x4 */
#define SPR_INIT_A fx_spray_a_init_p2
#define SPR_INIT_B fx_spray_b_init_p3
#define SPR_UPD_B fx_spray_b_update
#define SPR_ATT_A 0x42
#define SPR_DBG
#define SPR_T_A 5
#define SPR_T_B 0x41
#define SPR_T_S0 0x2A
#define SPR_T_S1 0x2B
#define SPR_T_S2 0x62
#define SPR_T_S3 0x64
#define SPR_T_BEND 0x73
#define SPR_T_END 0xC8
#include "effect/lib/spray/spray_unresolved.inc"
#include "effect/lib/spray/fx_spray_b_init_p3.inc" /* @text 0x3FC */
#include "effect/lib/spray/fx_spray_a_init_p2.inc" /* @text 0x828 */
