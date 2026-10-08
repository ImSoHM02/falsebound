/*
 * Effect module b041. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xD70 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x1F80 */
#include "effect/lib/ring/fx_twists_step.inc" /* @text 0x266C */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x2D4C */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x3578 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x3AF0 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x410C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xD40) */
