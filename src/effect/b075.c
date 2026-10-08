/*
 * Effect module b075. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0x7FC */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x1A0C */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x20F8 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x2924 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x2E9C */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x34B8 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x7CC) */
