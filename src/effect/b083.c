/*
 * Effect module b083. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xA58 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1C68 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x22D0 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2844 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x2EA8 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3594 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x3DC0 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x4338 */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x4B34 */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x5304 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xA28) */
