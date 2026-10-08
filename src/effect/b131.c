/*
 * Effect module b131. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/ring/fx_twists_step.inc" /* @text 0xD08 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x13E8 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x1C14 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x218C */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x27A8 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xCD8) */
