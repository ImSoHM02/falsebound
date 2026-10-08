/*
 * Effect module b014. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xECC */
#include "effect/lib/prim/fx_blur_step.inc" /* @text 0x20DC */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x27D0 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x2FFC */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x3574 */
#include "effect/lib/ring/fx_coils_step.inc" /* @text 0x3B90 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x4140 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xE9C) */
