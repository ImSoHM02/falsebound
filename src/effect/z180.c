/*
 * Effect module z180. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/prim/fx_flash_step.inc" /* @text 0xC08 */
#include "effect/lib/prim/fx_screenglow_step.inc" /* @text 0xE88 */
#include "effect/lib/prim/fx_blur_step_n1.inc" /* @text 0x14E4 */
#include "effect/lib/beam/fx_beams2_step.inc" /* @text 0x1BD4 */
#include "effect/lib/bolt/fx_streaks_step_n1.inc" /* @text 0x21F4 */
#include "effect/lib/debris/fx_tumble_step.inc" /* @text 0x2780 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3_cam.inc" /* @text 0x4 */
/* @text 0x34 _unresolved (size 0xBD4) */
