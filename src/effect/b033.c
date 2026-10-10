/*
 * Effect module b033. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/init/fx_grid_init_p1.inc" /* @text 0x36C */
#include "effect/lib/init/fx_dual128_init_p3.inc" /* @text 0x938 */
#include "effect/lib/grid/fx_grid_step.inc" /* @text 0xCB8 */
#include "effect/lib/ring/fx_motes64_place.inc" /* @text 0x1238 */
#include "effect/lib/sprite/fx_sprites64_draw.inc" /* @text 0x15C8 */
#include "effect/lib/grid/fx_grid24_place.inc" /* @text 0x196C */
#include "effect/lib/grid/fx_grid24_draw.inc" /* @text 0x1E00 */
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x22B8 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x24E8 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2690 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x2A28 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x2BA4 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x33C) */

#define GRU_GRID_INIT fx_grid_init_p1
#define GRU_ORB_INIT fx_dual128_init_p3
#define GRU_TEX 0x45
#define GRU_O_START 0
#define GRU_G_START 0x48
#define GRU_O_END 0x28
#define GRU_G_END 0x6E
#define GRU_END 0xC1
#include "effect/lib/grid/gr_unresolved.inc"
