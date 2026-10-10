/*
 * Effect module b043. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/init/fx_grid_init_p3.inc" /* @text 0x3B4 */
#include "effect/lib/init/fx_dual128_init_p6.inc" /* @text 0x970 */
#include "effect/lib/grid/fx_grid_step.inc" /* @text 0xCE8 */
#include "effect/lib/ring/fx_motes64_place.inc" /* @text 0x1268 */
#include "effect/lib/sprite/fx_sprites64_draw.inc" /* @text 0x15F8 */
#include "effect/lib/grid/fx_grid24_place.inc" /* @text 0x199C */
#include "effect/lib/grid/fx_grid24_draw.inc" /* @text 0x1E30 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x384) */
