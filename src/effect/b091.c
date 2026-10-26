/*
 * Effect module b091. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xA84 */
/* Uncalled library start of part P at its pool place (10.0 ...); the linker drops it. */
#define fx_burst_p_init_p2 fx_burst_p_init_lib
#include "effect/lib/burst/fx_burst_p_init_p2.inc"
#undef fx_burst_p_init_p2
#include "effect/lib/burst/fx_burst_p_update.inc" /* @text 0xCE4 */
#include "effect/lib/burst/fx_burst_p_place.inc" /* @text 0x1044 */
#include "effect/lib/burst/fx_burst_p_draw.inc" /* @text 0x13C4 */
#include "effect/lib/burst/fx_burst_q_init.inc" /* @text 0x1970 */
#include "effect/lib/burst/fx_burst_q_update.inc" /* @text 0x1E80 */
#include "effect/lib/ring/fx_rings12_place.inc" /* @text 0x22F8 */
#include "effect/lib/burst/fx_burst_q_rings_draw.inc" /* @text 0x2538 */
#include "effect/lib/ring/fx_pairs192_place.inc" /* @text 0x2A28 */
#include "effect/lib/burst/fx_burst_q_pairs_draw.inc" /* @text 0x2C10 */
#include "effect/lib/burst/fx_burst_dead.inc"
/* Uncalled library start of part R at its pool place (12.0, 8.0); the linker drops it. */
#define fx_dual256_init_p1 fx_dual256_init_lib
#include "effect/lib/dual256/fx_dual256_init_p1.inc"
#undef fx_dual256_init_p1
#include "effect/lib/dual256/fx_dual256_step.inc" /* @text 0x2F10 */
#include "effect/lib/ring/fx_motes256_place.inc" /* @text 0x31A4 */
#include "effect/lib/orb/fx_orbs256_draw.inc" /* @text 0x33BC */
#include "effect/lib/part/fx_swarm256_place.inc" /* @text 0x3764 */
#include "effect/lib/orb/fx_orbs_draw_a_r1.inc" /* @text 0x3900 */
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
static s32 fx_burst_p_init(FxWaveCtl* ctl, s32 unused, FxBurstP* w);
static s32 fx_dual256_init_p1(FxOrb64Ctl* ctl, s32 cmd, FxDual256Work* w);
#define BST_INIT_P fx_burst_p_init
#define BST_INIT_Q fx_burst_q_init
#define BST_INIT_R fx_dual256_init_p1
#define BST_UPD_P fx_burst_p_update
#define BST_UPD_Q fx_burst_q_update
#define BST_ATT_A 0x13
#define BST_T_R 0x9B
#define BST_T_P1 0x37
#define BST_T_P2 0x7D
#define BST_T_Q 0x8C
#include "effect/lib/burst/burst_unresolved.inc"
#include "effect/lib/burst/fx_burst_p_init.inc" /* @text 0x424 */
#include "effect/lib/dual256/fx_dual256_init_p1.inc" /* @text 0x700 */
