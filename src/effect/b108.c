/*
 * Effect module b108. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0xA20 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x1088 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x15FC */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x1C60 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x248C */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x2A04 */
#include "effect/lib/tail/fx_tails2_step.inc" /* @text 0x3020 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x9F0) */
