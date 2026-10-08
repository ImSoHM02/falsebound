/*
 * Effect module b165. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xE28 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x2038 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x26A0 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x2C14 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3300 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x3B2C */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x40A4 */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x46C0 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xDF8) */
