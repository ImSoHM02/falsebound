/*
 * Effect module b038. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/init/fx_grid_init_p5.inc" /* @text 0x324 */
#include "effect/lib/init/fx_motes256_init.inc" /* @text 0x8D8 */
#include "effect/lib/grid/fx_grid_step.inc" /* @text 0xAF0 */
#include "effect/lib/ring/fx_motes64_place.inc" /* @text 0x1070 */
#include "effect/lib/sprite/fx_sprites64_draw.inc" /* @text 0x1400 */
#include "effect/lib/grid/fx_grid24_place.inc" /* @text 0x17A4 */
#include "effect/lib/grid/fx_grid24_draw.inc" /* @text 0x1C38 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x2F4) */

#define GM_GRID_INIT fx_grid_init_p5
#define GM_MOTES_INIT fx_motes256_init
#define GM_TEX 1
#define GM_SWITCH if (w->ctl.frame >= 0xF && w->ctl.done == 0) { w->ctl.done = 1; }
#define GM_G_END 0x3C
#include "effect/lib/grid/gm_unresolved.inc"
