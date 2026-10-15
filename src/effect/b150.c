/*
 * Effect module b150. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/grid150/fx_grid_init_p8.inc" /* @text 0x3CC */
#include "effect/lib/dpath1/fx_dp1b_init_p1.inc" /* @text 0x984 */
/* @text 0xD04 fn_146_D04 (size 0x74C) */
/* @text 0x1450 fn_146_1450 (size 0x398) */
/* @text 0x17E8 fn_146_17E8 (size 0x4C0) */
#include "effect/lib/grid/fx_grid24_place_r3.inc" /* @text 0x1CA8 */
#include "effect/lib/grid/fx_grid24_draw_r2.inc" /* @text 0x213C */
#include "effect/lib/dpath1/fx_dp1b_step.inc" /* @text 0x25F4 */
#include "effect/lib/dpath1/fx_dp1b_place.inc" /* @text 0x2864 */
#include "effect/lib/orb/fx_orbs256_draw_r1.inc" /* @text 0x2A50 */
#include "effect/lib/part/fx_swarm256_place_r1.inc" /* @text 0x2DF8 */
#include "effect/lib/orb/fx_orbs_draw_a_r3.inc" /* @text 0x2F94 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x39C) */
