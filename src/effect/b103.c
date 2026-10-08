/*
 * Effect module b103. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xCF4 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1F04 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x256C */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2AE0 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x3144 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3830 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x405C */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x45D4 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x4DA4 */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x55A0 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xCC4) */
