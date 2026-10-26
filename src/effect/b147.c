/*
 * Effect module b147. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x484 */
#include "effect/lib/burst/fx_burst_p_init_p2.inc" /* @text 0x6E4 */
#include "effect/lib/burst/fx_burst_p_update.inc" /* @text 0x9C0 */
#include "effect/lib/burst/fx_burst_p_place.inc" /* @text 0xD20 */
#include "effect/lib/burst/fx_burst_p_draw.inc" /* @text 0x10A0 */
#include "effect/lib/burst/fx_burst_q_init.inc" /* @text 0x164C */
#include "effect/lib/burst/fx_burst_q_update.inc" /* @text 0x1B5C */
#include "effect/lib/ring/fx_rings12_place.inc" /* @text 0x1FD4 */
#include "effect/lib/burst/fx_burst_q_rings_draw.inc" /* @text 0x2214 */
#include "effect/lib/ring/fx_pairs192_place.inc" /* @text 0x2704 */
#include "effect/lib/burst/fx_burst_q_pairs_draw.inc" /* @text 0x28EC */
#include "effect/lib/burst/fx_burst_dead.inc"
#include "effect/lib/dual256/fx_dual256_init_p3.inc" /* @text 0x2BEC */
#include "effect/lib/dual256/fx_dual256_step.inc" /* @text 0x2F64 */
#include "effect/lib/ring/fx_motes256_place.inc" /* @text 0x31F8 */
#include "effect/lib/orb/fx_orbs256_draw.inc" /* @text 0x3410 */
#include "effect/lib/part/fx_swarm256_place.inc" /* @text 0x37B8 */
#include "effect/lib/orb/fx_orbs_draw_a_r1.inc" /* @text 0x3954 */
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
#define BST_ATT3
#define BST_DONE_P
#define BST_INIT_P fx_burst_p_init_p2
#define BST_INIT_Q fx_burst_q_init
#define BST_INIT_R fx_dual256_init_p3
#define BST_UPD_P fx_burst_p_update
#define BST_UPD_Q fx_burst_q_update
#define BST_ATT_A 0x14
#define BST_ATT_B 0x1E
#define BST_ATT_C 0x28
#define BST_T_R 0x9B
#define BST_T_P1 0x32
#define BST_T_P2 0x9B
#define BST_T_Q 0xAA
#include "effect/lib/burst/burst_unresolved.inc"
