/*
 * Effect module b054. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0x958 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1B68 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x21D0 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2744 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x2DA8 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3494 */
/* @text 0x3CC0 fn_181_3CC0 (size 0x5AC) */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x426C */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x4A3C */
#include "effect/lib/ring/fx_loops_step.inc" /* @text 0x4F58 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x928) */
