/*
 * Effect module b104. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x11D0 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x1838 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x1DAC */
#include "effect/lib/ring/fx_twists_step.inc" /* @text 0x2410 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x2AF0 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x331C */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x3894 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x3EB0 */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x46AC */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x11A0) */
