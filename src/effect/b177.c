/*
 * Effect module b177. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxb177.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x232C */
#include "effect/lib/debris/fx_kites_step.inc" /* @text 0x2B58 */
#include "effect/lib/b177/fx_b177_tiles_step.inc" /* @text 0x315C */
#include "effect/lib/b177/fx_b177_zoom_step.inc" /* @text 0x3650 */
#include "effect/lib/b177/fx_b177_shells_step.inc" /* @text 0x39D8 */
#include "effect/lib/debris/fx_tumble_step.inc" /* @text 0x4204 */
#include "effect/lib/b177/fx_b177_squares_step.inc" /* @text 0x47BC */
#include "effect/lib/prim/fx_flash_step.inc" /* @text 0x4C6C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3_cam.inc" /* @text 0x4 */
/* @text 0x34 _unresolved (size 0x22F8) */
