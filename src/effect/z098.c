/*
 * Effect module z098. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/debris/fx_kites_step.inc" /* @text 0x1208 */
#include "effect/lib/ring/fx_twists_step.inc" /* @text 0x180C */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x1EEC */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x2718 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x2C90 */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x32AC */
#include "effect/lib/debris/fx_halos_step.inc" /* @text 0x3AA8 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x11D8) */
